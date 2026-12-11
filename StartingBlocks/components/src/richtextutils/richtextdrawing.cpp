/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdrawing.cp
// Purpose:     Drawing object implementation for wxRTC.
//              An object that contain multiple kinds of image: bitmap, SVG
//              and optionally MathML.
// Author:      Julian Smart
// Modified by:
// Created:     2013-10-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef wxHAVE_RICHTEXT2

#include "wx/xml/xml.h"
#include "wx/sstream.h"
#include "wx/mstream.h"
#include "wx/wfstream.h"
#include "wx/zipstrm.h"
#include "wx/arrimpl.cpp"
#include "wx/richtext/richtextstyles.h"
#include "wx/richtext/richtextxml.h"
#include "wx/module.h"
#include "wx/textfile.h"
#include "wx/richtext/richtextformatdlg.h"
#include "wx/richtext/richtextsizepage.h"

#include "richtextutils/richtextimageobject.h"
#include "richtextutils/richtextimagefield.h"
#include "richtextutils/richtextdrawing.h"
#include "richtextutils/richtextdrawinginfo.h"
#include "richtextutils/richtextdrawingpropertiesdialog.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtexthtml_adv.h"
#include "richtextutils/richtextodt.h"
#include "richtextutils/richtextobjpropertiespage.h"
#include "richtextutils/richtextcontainer.h"
#include "richtextutils/richtextnotespage.h"
#include "richtextutils/richtextfootnotes.h"

#include "imageutils/imageblock.h"
#include "datautils/datautils.h"
#include "fileutils/fileutils.h"
#include "uiutils/uiutils.h"
#include "uiutils/messageboxex.h"
#include "commandeditor/commandeditor.h"

class wxRichTextFormattingDialogForDrawing: public wxRichTextFormattingDialog
{
DECLARE_CLASS(wxRichTextFormattingDialogForDrawing)

public:
    wxRichTextFormattingDialogForDrawing() { Init(); }

    wxRichTextFormattingDialogForDrawing(long flags, wxWindow* parent, const wxString& title = wxGetTranslation(wxT("Formatting")), wxWindowID id = wxID_ANY,
        const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE)
    {
        Init();
        Create(flags, parent, title, id, pos, sz, style);
    }

    /// Fixes a problem with the wxRTC caret being lost when the dialog closes
    void EndModal(int retCode)
    {
#ifdef __WXMSW__
        wxRichTextDrawingPropertiesPage* drawingPage = wxDynamicCast(FindPage(CLASSINFO(wxRichTextDrawingPropertiesPage)), wxRichTextDrawingPropertiesPage);
        if (drawingPage)
            drawingPage->BeforeDialogHides();
#endif
        wxRichTextFormattingDialog::EndModal(retCode);
    }
};

IMPLEMENT_CLASS(wxRichTextFormattingDialogForDrawing, wxRichTextFormattingDialog)

IMPLEMENT_CLASS(wxRichTextDrawingObjectTemplate, wxRichTextSpecialObjectTemplate)

void wxRichTextDrawingObjectTemplate::Copy(const wxRichTextDrawingObjectTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextDrawingObjectTemplate::Init()
{
    //SetBitmap(wxBitmap(indexentry16x16_xpm));

    AddProperty(wxT("Alt"), wxT(""), _("Alternative text for this image."));
    AddProperty(wxT("Tag"), wxT(""), wxEmptyString);
    AddProperty(wxT("PreserveOriginalFormat"), wxT("false"), _("Whether to preserve the original image format."));
    AddProperty(wxT("ShowImage"), wxT("false"), wxEmptyString);
    //AddProperty(wxT("SVGContent"), wxT(""), wxEmptyString); // compatibility
    AddProperty(wxT("SVGMode"), wxT("0"), wxEmptyString);
    AddProperty(wxT("SVGResource"), wxT(""), wxEmptyString);
    //AddProperty(wxT("MathMLContent"), wxT(""), wxEmptyString); // compatibility
    AddProperty(wxT("Id"), wxT(""), wxEmptyString);
    AddProperty(wxT("Class"), wxT(""), wxEmptyString);

    AddProperty(wxT("URL"), wxEmptyString, _("An optional link from this image."));
    AddProperty(wxT("Name"), wxEmptyString, _("An optional unique name for this image."));

    SetName(wxT("drawing-object"));
    SetDisplayName(wxTRANSLATE("Drawing object"));

#if wxUSE_RICHTEXT_FIELDS
    wxRichTextFieldTypeSpecialObject* fieldType = new wxRichTextFieldTypeOptionalImage(GetName(), _("drawing"));
    AddFieldType(fieldType);
#endif
}

// Helper for creating a field/special object
wxRichTextObject* wxRichTextDrawingObjectTemplate::CreateField(wxRichTextSpecialObject& obj, const wxRichTextAttr& attr)
{
    wxASSERT(obj.IsValid());

    if (!obj.IsValid())
        return NULL;

    wxASSERT(GetBitmap().IsOk());

    if (!GetBitmap().IsOk())
        return NULL;

    wxRichTextField* field = new wxRichTextImageField(GetName());
    field->GetAttributes() = attr;
    obj.TransferTo(field->GetProperties());

    // We mustn't lose the FieldType property, which links the field with
    // the field type definition.
    wxASSERT(field->GetProperties().HasProperty(wxT("FieldType")));

    return field;
}

// Show an editor and apply any changes to the given object, possibly including deletion
// This is only used by non-wxRTC2, since in wxRTC2 we use the format dialog
// with a special image properties page.

bool wxRichTextDrawingObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!obj.IsValid())
        return false;
    wxRichTextImageField* imageObj = wxDynamicCast(richTextObj, wxRichTextImageField);
    if (!imageObj)
        return false;

#if USE_DRAWING_PROPERTIES_PAGE
    wxRichTextDrawingInfo drawingInfoIn(obj, imageObj), drawingInfoOut;
    wxRichTextObjectPropertiesData advancedPropertiesIn, advancedPropertiesOut;
    advancedPropertiesIn.SetPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));
    advancedPropertiesIn.CopyFromObject(richTextObj);
    wxRichTextProperties extraPropertiesIn, extraPropertiesOut;

    // Transfer notes from object to extraPropertiesIn
    wxRichTextNotesHelper notesHelper;
    notesHelper.GetNotesFromObject(richTextObj);
    notesHelper.SetNotesInObject(extraPropertiesIn);

    wxRichTextFormattingDialogForDrawing dialog;
    wxRichTextCustomColours customColours(& dialog);

    dialog.SetAttributes(drawingInfoIn.GetAttributes()); // Attributes converted from a string property

    if (DoShowEditor(ctrl, richTextObj, drawingInfoIn, advancedPropertiesIn, extraPropertiesIn,
        drawingInfoOut, advancedPropertiesOut, extraPropertiesOut, dialog))
    {
        // Get notes from extraPropertiesOut
        wxRichTextNotesHelper notesHelper;
        notesHelper.GetNotesFromObject(extraPropertiesOut);
        
        bool createdAutoStyle = false;

        // First modify the dialog's m_attributes by finding or creating
        // a new box style, if necessary. Then ApplyStyle will pass the new name
        // to the object
        wxRichTextAttr attr = dialog.GetAttributes();
        if (RichTextUtilities::ProcessBoxStyleNameandAttributeChanges(drawingInfoIn.m_attr, attr, ctrl->GetStyleSheet()))
            createdAutoStyle = true;
        drawingInfoOut.SetAttributes(attr);

        // Apply properties changed in the drawing tab
        if ((! (drawingInfoIn == drawingInfoOut) ) ||
            (!(advancedPropertiesIn == advancedPropertiesOut)) ||
            (!(extraPropertiesIn == extraPropertiesOut)))
        {
            wxRichTextImageField* newImageObj = (wxRichTextImageField*) imageObj->Clone();

            drawingInfoOut.CopyTo(newImageObj);

            if (!(advancedPropertiesIn == advancedPropertiesOut))
                advancedPropertiesOut.CopyToObject(newImageObj);

            notesHelper.SetNotesInObject(newImageObj->GetProperties());

            wxRichTextDrawingObjectOptions options;
            options.CopyFromApplication();
            if (options.HasOnLoadActions())
                wxRichTextDrawingObjectTemplate::ProcessDrawingObjectAfterLoading(newImageObj, options);

#if 0
            if (! (drawingInfoIn == drawingInfoOut))
                wxRichTextMediaInfo::InfoToProperties(drawingInfoOut, newImageObj->GetProperties(), newImageObj);
#endif

            newImageObj->UpdateAttributesForKindOfContent();

            wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Drawing Object Properties"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), imageObj->GetParentContainer(), ctrl);
            action->SetOldAndNewObjects(imageObj, newImageObj);
            action->SetPosition(imageObj->GetRange().GetStart());
            action->SetRange(imageObj->GetRange());
            ctrl->GetBuffer().SubmitAction(action);

            if (createdAutoStyle)
            {
                // Must notify of style changes in the rich text control style sheet
                wxBusyCursor busyCursor;
                RichTextUtilities::NotifyStyleSheetChanged(ctrl);
            }
        }

        return true;
    }
    else
        return false;
#else
    wxRichTextDrawingInfo imageInfo(obj, imageObj);

    wxRichTextDrawingPropertiesDialog dialog;
    dialog.SetRichTextCtrl(ctrl);
    dialog.SetInfo(imageInfo);
    dialog.SetReadOnly(!ctrl->IsEditable());
    dialog.SetResourceNames(GetFiles());
    dialog.Create(wxGetTopLevelParent(ctrl));

    if (dialog.ShowModal() == wxID_OK && (!ctrl || ctrl->IsEditable()))
    {
        bool createdAutoStyle = false;

        // First modify the dialog's m_attributes by finding or creating
        // a new box style, if necessary. Then ApplyStyle will pass the new name
        // to the object
        wxRichTextAttr attr = dialog.GetInfo().m_attr;
        if (RichTextUtilities::ProcessBoxStyleNameandAttributeChanges(imageInfo.m_attr, attr, ctrl->GetStyleSheet()))
            createdAutoStyle = true;

        dialog.GetInfo().m_attr = attr;

        {
            wxRichTextImageField* newObj = (wxRichTextImageField*) imageObj->Clone();
            dialog.GetInfo().CopyTo(newObj);

            wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Drawing Object Properties"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), imageObj->GetParentContainer(), ctrl);
            action->SetOldAndNewObjects(imageObj, newObj);
            action->SetPosition(imageObj->GetRange().GetStart());
            action->SetRange(imageObj->GetRange());
            ctrl->GetBuffer().SubmitAction(action);

            if (createdAutoStyle)
            {
                // Must notify of style changes in the rich text control style sheet
                wxBusyCursor busyCursor;
                RichTextUtilities::NotifyStyleSheetChanged(ctrl);
            }

            return true;
        }
    }
    else
        return false;
#endif
    // USE_DRAWING_PROPERTIES_PAGE
}

// Helper function to show the formatting dialog with the drawing page.
bool wxRichTextDrawingObjectTemplate::DoShowEditor(wxRichTextCtrl* ctrl, wxRichTextObject* richTextObj,
                    wxRichTextDrawingInfo& drawingInfoIn, wxRichTextObjectPropertiesData& advancedPropertiesIn,
                    wxRichTextProperties& extraPropertiesIn,

                    wxRichTextDrawingInfo& drawingInfoOut, wxRichTextObjectPropertiesData& advancedPropertiesOut,
                    wxRichTextProperties& extraPropertiesOut,
                    wxRichTextFormattingDialog& dialog)
{
#if USE_DRAWING_PROPERTIES_PAGE
    wxRichTextSizePage::ShowAlignmentControls(true);
    wxRichTextSizePage::ShowPositionControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(false);
    wxRichTextSizePage::ShowMoveObjectControls(false);
    wxRichTextSizePage::EnablePositionAndSizeUnits(true);
    wxRichTextSizePage::EnablePositionAndSizeCheckboxes(true);
    wxRichTextObjectPropertiesPage::ShowBoldHeaders(true);

    bool success = false;

    // Show special editor, and also convert between old-style and new-style image/size properties
    dialog.Create(wxRICHTEXT_FORMAT_NOTES|wxRICHTEXT_FORMAT_OBJECT_PROPERTIES|wxRICHTEXT_FORMAT_DRAWING|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS|wxRICHTEXT_FORMAT_BORDERS|wxRICHTEXT_FORMAT_BACKGROUND,
        wxGetTopLevelParent(ctrl), _("Drawing Properties"));
    dialog.SetObject(richTextObj);

    // Transfer notes from extraPropertiesIn to dialog
    wxRichTextNotesHelper notesHelper(& dialog);
    notesHelper.GetNotesFromObject(extraPropertiesIn);
    notesHelper.SetNotesInDialog();

    wxRichTextDrawingPropertiesPage* drawingPage = wxDynamicCast(dialog.FindPage(CLASSINFO(wxRichTextDrawingPropertiesPage)), wxRichTextDrawingPropertiesPage);
    if (drawingPage)
    {
        //wxMessageBox(wxString::Format(wxT("drawingInfoIn.m_svgContent: %s"), drawingInfoIn.m_svgContent.c_str()));
        
        drawingPage->SetResourceNames(GetFiles());
        drawingPage->SetInfo(drawingInfoIn);
        drawingPage->SetRichTextCtrl(ctrl);
        if (ctrl)
            drawingPage->SetReadOnly(!ctrl->IsEditable());
    
        // Do here since ctrl may not be set within wxRichTextDrawingPropertiesPage::TransferDataToWindow
        if (ctrl)
            drawingPage->PopulateBoxStyles(ctrl->GetStyleSheet(), drawingInfoIn.m_attr.GetTextBoxAttr().GetBoxStyleName());
    }

    wxRichTextObjectPropertiesPage* advancedPage = wxDynamicCast(dialog.FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (advancedPage && drawingPage)
    {
        if (richTextObj)
            advancedPage->SetProperties(richTextObj->GetProperties());
        advancedPage->SetData(advancedPropertiesIn);
        if (ctrl)
            advancedPage->SetReadOnly(!ctrl->IsEditable());
    }

    if (drawingPage)
    {
        // Do after advanced properties page has been initialized
        drawingPage->InitializeDecorative();
    }

    bool ok = (dialog.ShowModal() == wxID_OK);

    wxRichTextSizePage::ShowAlignmentControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(true);

    if (ok)
    {
        // Transfer notes from dialog to extraPropertiesOut
        notesHelper.GetNotesFromDialog();
        notesHelper.SetNotesInObject(extraPropertiesOut);

        if (drawingPage)
        {
            drawingInfoOut = drawingPage->GetInfo();
            drawingInfoOut.SetAttributes(dialog.GetAttributes());

            //wxMessageBox(wxString::Format(wxT("drawingInfoOut.m_svgContent: %s"), drawingInfoOut.m_svgContent.c_str()));
        }

        if (advancedPage)
        {
            //advancedPage->GetData().CopyToProperties(advancedPropertiesOut);
            advancedPropertiesOut = advancedPage->GetData();
        }

        success = true;
    }
    else
        success = false;

    return success;
#endif
    return true;
}


// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextDrawingObjectTemplate::GetParseBehaviour(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) const
{
    // For an image, there is no bracketed text following the object.
    return Parse_NoBracketedContent;
}

// Generate HTML at the start of the object
wxString wxRichTextDrawingObjectTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer*, wxRichTextHTMLAdvHandler* htmlHandler) const
{
    wxRichTextImageField* imageField = wxDynamicCast(richObj, wxRichTextImageField);
    if (!imageField)
        return wxEmptyString;

    wxString str;

    wxRichTextDrawingInfo info(obj, imageField);

    bool useMathML = false;
    bool useSVG = false;
    bool useBitmap = false;

    int formatsToBeExportedCount = 0;
    int idCount = 0;

    bool useSwitch = htmlHandler->GetEpubVersion() > 0 && !htmlHandler->HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) && !htmlHandler->HasFlags(wxRICHTEXT_HANDLER_IBOOKS);
    wxString switchNameSpace, switchName, switchCaseName, switchDefaultName;
    if (useSwitch)
    {
        if (htmlHandler->GetEpubVersion() < 300)
        {
            switchNameSpace = wxT(" xmlns:ops=\"http://www.idpf.org/2007/ops\"");
            switchName = wxT("ops:switch");
            switchCaseName = wxT("ops:case");
            switchDefaultName = wxT("ops:default");
        }
        else
        {
            switchName = wxT("epub:switch");
            switchCaseName = wxT("epub:case");
            switchDefaultName = wxT("epub:default");
        }
    }

    wxString url = wxRichTextSpecialObject::GetActualURL(richObj);
    if (!url.IsEmpty())
    {
        wxStringOutputStream strStream(& str);
        wxTextOutputStream stream(strStream);        
        htmlHandler->BeginURL(richObj, url, stream, true /* remove underline */);
    }

    wxString formats = GetGlobalProperties().FindPropertyValueString(wxT("Formats"));
    // This is a globally-specified method
    wxString defaultSVGMethod = GetGlobalProperties().FindPropertyValueString(wxT("SVGMethod"));
    formats = formats.Lower();
    formats.Trim(true);
    formats.Trim(false);
    if (formats.IsEmpty() || formats == wxT("all"))
    {
        useMathML = true;
        useSVG = true;
        useBitmap = true;
    }
    else if (formats == wxT("none"))
    {
        // Nothing to do
    }
    else
    {
        wxArrayString formatArr = GetFormatsForTag(info.m_tag);
        size_t i;
        for (i = 0; i < formatArr.GetCount(); i++)
        {
            if (formatArr[i] == wxT("mathml"))
                useMathML = true;
            else if (formatArr[i] == wxT("svg"))
                useSVG = true;
            else if (formatArr[i] == wxT("bitmap"))
                useBitmap = true;
        }
    }

    if (useMathML && info.m_mathMLContent.IsEmpty() && info.m_mathMLResource.IsEmpty())
        useMathML = false;

    // MathML not yet supported by Kindle
    if (htmlHandler->HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
        useMathML = false;

    if (useSVG && info.m_svgContent.IsEmpty() && info.m_svgResource.IsEmpty())
        useSVG = false;

    if (useBitmap && !imageField->GetImageBlock().IsOk())
        useBitmap = false;

    if (useMathML)
        formatsToBeExportedCount ++;
    if (useSVG)
        formatsToBeExportedCount ++;
    if (useBitmap)
        formatsToBeExportedCount ++;

    if (useMathML && htmlHandler->GetEpubVersion() >= 300)
        htmlHandler->AddEpubProperty(wxT("mathml"));

    if (useSVG && htmlHandler->GetEpubVersion() >= 300)
        htmlHandler->AddEpubProperty(wxT("svg"));

    // Say we have a bitmap but no SVG, but we specified SVG in the configuration, then
    // assume that we want to show something at least, so show the image.
    if (formatsToBeExportedCount == 0 && imageField->GetImageBlock().IsOk())
    {
        useBitmap = true;
        formatsToBeExportedCount ++;
    }

    if (formatsToBeExportedCount == 0)
        return str;

    wxRichTextHTMLContainerData containerData;
    containerData.m_objectHasLink = !url.IsEmpty();
    wxRichTextParagraph* para = wxDynamicCast(richObj->GetParent(), wxRichTextParagraph);
    wxRichTextImageInfo inf;
    if (para && htmlHandler->HasFlags(wxRICHTEXT_HANDLER_IBOOKS) && htmlHandler->ContainsSingleImage(para, &inf))
        containerData.m_optimizedImage = richObj; // Signal to image-writing code to adjust attributes

    // TODO: a solution for fallbacks that doesn't use switch, since it is not available
    // widely enough. If you know you are targeting a specific enough reader to handle switch,
    // then you also probably know what formats it supports anyway.
    // Currently SVG/bitmap fallback only works for Kindle via media queries.

    if (formatsToBeExportedCount == 1)
        useSwitch = false;

    if (useSwitch)
    {
        // Only include this property if a switch is used.
        if (htmlHandler->GetEpubVersion() >= 300)
            htmlHandler->AddEpubProperty(wxT("switch"));

        wxString switchId;

        str << wxT("<") << switchName;
        if (!switchId.IsEmpty())
            str << wxT(" id=\"") << switchId << wxT("\"");
        str << switchNameSpace;
        str << wxT(">\n");
    }

    // Whether to use SVG as the default for ops:switch
    bool svgIsDefault = (formatsToBeExportedCount == 2) && useMathML && useSVG;

    {
        if (useMathML)
        {
            if (useSwitch)
                str << wxT("<") << switchCaseName << wxT(" required-namespace=\"http://www.w3.org/1998/Math/MathML\">\n");

            wxString content;
            if (!info.m_mathMLResource.IsEmpty())
                content = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetTextResource(info.m_mathMLResource);
            else if (!info.m_mathMLContent.IsEmpty())
                content = info.m_mathMLContent;

            if (GetGlobalProperties().FindPropertyValueBool(wxT("StripMathMLNamespacePrefixes")) && content.Find(wxT("<mathml ")) == wxNOT_FOUND)
            {
                RichTextUtilities::RemoveNamespacePrefixes(content);
            }

            content = StripXMLDirectives(content);

            str << content << wxT("\n");

            if (useSwitch)
                str << wxT("</") << switchCaseName << wxT(">\n");
        }
        
        if (useSVG && (!info.m_svgContent.IsEmpty() || !info.m_svgResource.IsEmpty()))
        {
            // img seems most widely compatible apart from code that is designed with inline use in mind.
            int svgMode = wxRichTextDrawingInfo::CodeMode_Default;
            if (defaultSVGMethod == wxT("inline"))
                svgMode = wxRichTextDrawingInfo::CodeMode_Inline;
            else if (defaultSVGMethod == wxT("img"))
                svgMode = wxRichTextDrawingInfo::CodeMode_Image;
            else if (defaultSVGMethod == wxT("object"))
                svgMode = wxRichTextDrawingInfo::CodeMode_Object;
            else if (defaultSVGMethod == wxT("embed"))
                svgMode = wxRichTextDrawingInfo::CodeMode_Embed;
            else
            {
                // Shouldn't assert, should just use locally-defined value.
                //wxASSERT(false);
            }

            if (info.m_svgMode != wxRichTextDrawingInfo::CodeMode_Default)
                svgMode = info.m_svgMode;

            // Kindle doesn't like anything but img for SVG
            if (htmlHandler->HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
            {
                if (svgMode == wxRichTextDrawingInfo::CodeMode_Inline ||
                    svgMode == wxRichTextDrawingInfo::CodeMode_Object ||
                    svgMode == wxRichTextDrawingInfo::CodeMode_Embed)
                {
                    svgMode = wxRichTextDrawingInfo::CodeMode_Image;
                }
            }

            if (useSwitch)
                svgMode = wxRichTextDrawingInfo::CodeMode_Inline;

            wxString content = info.m_svgContent;
            bool useContent = info.m_svgResource.IsEmpty();
            if (!info.m_svgResource.IsEmpty() && svgMode == wxRichTextDrawingInfo::CodeMode_Inline)
            {
                content = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetTextResource(info.m_svgResource);
                useContent = true;
            }

            if (useSwitch)
            {
                if (svgIsDefault)
                    str << wxT("<") << switchDefaultName << wxT(">\n");
                else
                    str << wxT("<") << switchCaseName << wxT(" required-namespace=\"http://www.w3.org/2000/svg\">\n");
            }

            if (svgMode == wxRichTextDrawingInfo::CodeMode_Default || svgMode == wxRichTextDrawingInfo::CodeMode_Inline)
                str << StripXMLDirectives(content) << wxT("\n");
            else if (svgMode == wxRichTextDrawingInfo::CodeMode_Object || svgMode == wxRichTextDrawingInfo::CodeMode_Embed)
            {
                wxRichTextImageInfo imageInfo;
                info.CopyTo(imageInfo);

                if (!imageInfo.GetId().IsEmpty())
                {
                    if (idCount > 0)
                        imageInfo.SetId(wxEmptyString);
                    idCount ++;
                }
                wxImage image;
                wxRichTextAttr attr = imageField->GetAttributesFromProperties();
                wxString s;
                wxString tag = wxT("object");
                if (svgMode == wxRichTextDrawingInfo::CodeMode_Embed)
                    tag = wxT("embed");

                if (htmlHandler->HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
                {
                    wxString className = imageInfo.m_class;
                    if (!className.IsEmpty())
                        className += wxT(" ");
                    className << wxT("kf8only");
                    imageInfo.m_class = className;
                }

                bool provideURL = !info.m_svgResource.IsEmpty() && !useContent;
                wxString svg = !provideURL ? content : info.m_svgResource;

                if (htmlHandler->WriteVectorImage(imageInfo, attr, svg, wxT("svg"), s, containerData, tag, provideURL))
                {
                    str << s;
                    str << wxT("</") << tag << wxT(">");
                }                
            }
            else // if (svgMode == wxRichTextDrawingInfo::CodeMode_Image)
            {
                wxRichTextImageInfo imageInfo;
                info.CopyTo(imageInfo);

                if (!imageInfo.GetId().IsEmpty())
                {
                    if (idCount > 0)
                        imageInfo.SetId(wxEmptyString);
                    idCount ++;
                }

                if (htmlHandler->HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) && useBitmap)
                {
                    wxString className = imageInfo.m_class;
                    if (!className.IsEmpty())
                        className += wxT(" ");
                    className << wxT("kf8only");
                    imageInfo.m_class = className;
                }

                bool provideURL = !info.m_svgResource.IsEmpty() && !useContent;
                wxString svg = !provideURL ? content : info.m_svgResource;

                wxRichTextAttr attr = imageField->GetAttributesFromProperties();
                wxString s;
                if (htmlHandler->WriteVectorImage(imageInfo, attr, svg, wxT("svg"), s, containerData, wxT("img"), provideURL))
                {
                    str << s;
                }
            }

            if (useSwitch)
            {
                if (svgIsDefault)
                    str << wxT("</") << switchDefaultName << wxT(">\n");
                else
                    str << wxT("</") << switchCaseName << wxT(">\n");
            }
        }
        
        if (useBitmap && imageField->GetImageBlock().IsOk())
        {
            wxRichTextImageInfo imageInfo;
            info.CopyTo(imageInfo);
            if (!imageInfo.GetId().IsEmpty())
            {
                if (idCount > 0)
                    imageInfo.SetId(wxEmptyString);
                idCount ++;
            }

            if (htmlHandler->HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) && useSVG)
            {
                wxString className = imageInfo.m_class;
                if (!className.IsEmpty())
                    className += wxT(" ");
                className << wxT("kf7only");
                imageInfo.m_class = className;
            }

            if (useSwitch)
                str << wxT("<") << switchDefaultName << wxT(">\n");

            wxImage image;
            wxRichTextAttr attr = imageField->GetAttributesFromProperties();
            wxString s;
            if (htmlHandler->WriteImage(imageInfo, attr, imageField->GetImageBlock(), image, s, NULL /* not used in wxRTC2 */, containerData))
            {
                str << s;
            }

            if (useSwitch)
                str << wxT("</") << switchDefaultName << wxT(">\n");
        }
    }

    if (useSwitch)
        str << wxT("</") << switchName << wxT(">");

    if (!url.IsEmpty())
    {
        wxStringOutputStream strStream(& str);
        wxTextOutputStream stream(strStream);        
        htmlHandler->EndURL(richObj, url, stream);
    }

    return str;

}

// Generate HTML at the end of the object
wxString wxRichTextDrawingObjectTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate ODT at the start of the object
wxString wxRichTextDrawingObjectTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const
{
    wxRichTextImageField* imageField = wxDynamicCast(richObj, wxRichTextImageField);
    if (!imageField)
        return wxEmptyString;

    wxString str;

    wxRichTextDrawingInfo info(obj, imageField);

    bool useMathML = false;
    bool useSVG = false;
    bool useBitmap = false;

    int formatsToBeExportedCount = 0;

    wxString formats = GetGlobalProperties().FindPropertyValueString(wxT("Formats"));
    wxString defaultSVGMethod = GetGlobalProperties().FindPropertyValueString(wxT("SVGMethod"));
    formats = formats.Lower();
    formats.Trim(true);
    formats.Trim(false);
    if (formats.IsEmpty() || formats == wxT("all"))
    {
        useMathML = true;
        useSVG = true;
        useBitmap = true;
    }
    else if (formats == wxT("none"))
    {
        // Nothing to do
    }
    else
    {
        wxArrayString formatArr = GetFormatsForTag(info.m_tag);
        size_t i;
        for (i = 0; i < formatArr.GetCount(); i++)
        {
            if (formatArr[i] == wxT("mathml"))
                useMathML = true;
            else if (formatArr[i] == wxT("svg"))
                useSVG = true;
            else if (formatArr[i] == wxT("bitmap"))
                useBitmap = true;
        }
    }

    if (useMathML && info.m_mathMLContent.IsEmpty())
        useMathML = false;

    // Get SVG from resource if necessary
    if (useSVG && !info.m_svgResource.IsEmpty() && info.m_svgContent.IsEmpty())
    {
        info.m_svgContent = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetTextResource(info.m_svgResource);
        info.m_svgResource = wxEmptyString;
    }

    if (useSVG && info.m_svgContent.IsEmpty() && info.m_svgResource.IsEmpty())
        useSVG = false;

    if (useBitmap && !imageField->GetImageBlock().IsOk())
        useBitmap = false;

    if (useMathML)
        formatsToBeExportedCount ++;
    if (useSVG)
        formatsToBeExportedCount ++;
    if (useBitmap)
        formatsToBeExportedCount ++;

    // Say we have a bitmap but no SVG, but we specified SVG in the configuration, then
    // assume that we want to show something at least, so show the image.
    if (formatsToBeExportedCount == 0 && imageField->GetImageBlock().IsOk())
    {
        useBitmap = true;
        formatsToBeExportedCount ++;
    }

    if (formatsToBeExportedCount == 0)
        return str;

    if (formatsToBeExportedCount == 1 && useSVG && !info.m_svgContent.IsEmpty())
    {
        wxRichTextImageInfo imageInfo;
        info.CopyTo(imageInfo);
        wxRichTextAttr attr = imageField->GetAttributesFromProperties();
        wxString imageUrl;
        wxString s;
        {
            wxStringOutputStream strStream(& s);
            wxTextOutputStream textStream(strStream);
            odtHandler->BeginURL(richObj, textStream);
            odtHandler->WriteVectorImage(textStream, buffer->GetStyleSheet(), imageInfo, attr, info.m_svgContent, wxT("svg"), imageUrl);
            odtHandler->EndURL(richObj, textStream);
        }
        
        str << s;
        return str;
    }

    wxRichTextImageInfo imageInfo;
    wxRichTextAttr attr = imageField->GetAttributesFromProperties();

    // Write MathML, if any
    if (useMathML && !info.m_mathMLContent.IsEmpty())
    {
        if (info.m_mathMLContent.Find(wxT("<mathml ")) == wxNOT_FOUND)
            RichTextUtilities::RemoveNamespacePrefixes(info.m_mathMLContent);
        imageInfo.m_mathML = odtHandler->AddEmbeddedXMLObject(info.m_mathMLContent);
    }

    // Write the image, if there is one.
    wxRichTextImageBlock nullImageBlock;
    wxRichTextImageBlock* imageBlock = NULL;
    if (useBitmap && imageField->GetImageBlock().IsOk())
    {
        info.CopyTo(imageInfo);
        imageBlock = & imageField->GetImageBlock();
    }
    else
        imageBlock = & nullImageBlock;

    // Write SVG, if any
    if (useSVG && !info.m_svgContent.IsEmpty())
    {
        wxString s;
        wxStringOutputStream strStream(& s);
        wxTextOutputStream textStream(strStream);

        wxString imageUrl;
        odtHandler->WriteVectorImage(textStream, buffer->GetStyleSheet(), imageInfo, attr, info.m_svgContent, wxT("svg"),
            imageUrl, false /* only write the image to a file */);

        // The SVG file will also be written in WriteImage
        imageInfo.m_svg = imageUrl;
    }

    wxString s;
    {
        wxStringOutputStream strStream(& s);
        wxTextOutputStream textStream(strStream);
        odtHandler->BeginURL(richObj, textStream);
        wxImage image;
        odtHandler->WriteImage(textStream, imageInfo, attr, *imageBlock, image, buffer->GetStyleSheet());
        odtHandler->EndURL(richObj, textStream);
    }

    str << s;

    return str;
}

// Generate ODT at the end of the object
wxString wxRichTextDrawingObjectTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Prompts for and inserts a new drawing object
void wxRichTextDrawingObjectTemplate::PromptForNewDrawing(wxRichTextCtrl* ctrl, const wxArrayString& resourceNames)
{
#if USE_DRAWING_PROPERTIES_PAGE
    wxRichTextImageField dummyObj;

    wxRichTextDrawingInfo drawingInfoIn, drawingInfoOut;
    wxRichTextObjectPropertiesData advancedPropertiesIn, advancedPropertiesOut;
    advancedPropertiesIn.SetPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));
    advancedPropertiesIn.CopyFromObject(& dummyObj);

    wxRichTextProperties extraPropertiesIn, extraPropertiesOut;
    wxRichTextNotesHelper notesHelper;

    wxRichTextFormattingDialogForDrawing dialog;
    wxRichTextCustomColours customColours(& dialog);

    if (DoShowEditor(ctrl, & dummyObj, drawingInfoIn, advancedPropertiesIn, extraPropertiesIn,
        drawingInfoOut, advancedPropertiesOut, extraPropertiesOut, dialog))
    {
        bool createdAutoStyle = false;

        // Get notes from extraPropertiesOut
        wxRichTextNotesHelper notesHelper;
        notesHelper.GetNotesFromObject(extraPropertiesOut);

        // First modify the dialog's m_attributes by finding or creating
        // a new box style, if necessary. Then ApplyStyle will pass the new name
        // to the object
        wxRichTextAttr attr = dialog.GetAttributes();
        if (RichTextUtilities::ProcessBoxStyleNameandAttributeChanges(drawingInfoOut.m_attr, attr, ctrl->GetStyleSheet()))
            createdAutoStyle = true;
        drawingInfoOut.SetAttributes(attr);

        // TODO: check if we need resourceNames

        wxRichTextImageField* newObj = new wxRichTextImageField;
        newObj->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
        newObj->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));

        advancedPropertiesOut.CopyToProperties(drawingInfoOut.GetProperties());
        drawingInfoOut.CopyTo(newObj);

        // Set or remove the Notes property
        notesHelper.SetNotesInObject(newObj->GetProperties());

        newObj->UpdateAttributesForKindOfContent();
        
        wxRichTextObject* obj = ctrl->GetFocusObject()->InsertObjectWithUndo(& ctrl->GetBuffer(), ctrl->GetCaretPosition()+1, newObj, ctrl, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
        wxUnusedVar(obj);
        if (createdAutoStyle)
        {
            // Must notify of style changes in the rich text control style sheet
            wxBusyCursor busyCursor;
            RichTextUtilities::NotifyStyleSheetChanged(ctrl);
        }
    }
#else
    wxRichTextDrawingInfo imageInfo;

    wxRichTextDrawingPropertiesDialog dialog;
    dialog.SetRichTextCtrl(ctrl);
    dialog.SetInfo(imageInfo);
    dialog.SetResourceNames(resourceNames);
    dialog.SetReadOnly(!ctrl->IsEditable());
    dialog.Create(wxGetTopLevelParent(ctrl));

    if (dialog.ShowModal() == wxID_OK && (!ctrl || ctrl->IsEditable()))
    {
        bool createdAutoStyle = false;

        // First modify the dialog's m_attributes by finding or creating
        // a new box style, if necessary. Then ApplyStyle will pass the new name
        // to the object
        wxRichTextAttr attr = dialog.GetInfo().m_attr;
        if (RichTextUtilities::ProcessBoxStyleNameandAttributeChanges(imageInfo.m_attr, attr, ctrl->GetStyleSheet()))
            createdAutoStyle = true;

        dialog.GetInfo().m_attr = attr;

        wxRichTextImageField* newObj = new wxRichTextImageField;
        newObj->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
        newObj->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));
        dialog.GetInfo().CopyTo(newObj);

        wxRichTextObject* obj = ctrl->GetFocusObject()->InsertObjectWithUndo(& ctrl->GetBuffer(), ctrl->GetCaretPosition()+1, newObj, ctrl, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
        if (createdAutoStyle)
        {
            // Must notify of style changes in the rich text control style sheet
            wxBusyCursor busyCursor;
            RichTextUtilities::NotifyStyleSheetChanged(ctrl);
        }
        //return wxDynamicCast(obj, wxRichTextImageField);
    }
#endif
}

// Previews SVG or XML code in a browser. Type is svg or xml.
bool wxRichTextDrawingObjectTemplate::PreviewXML(const wxRichTextDrawingInfo& info, const wxString& type, wxWindow* parent)
{
    wxString content;
    if (type == wxT("svg"))
        content = info.m_svgContent;
    else if (type == wxT("mathml"))
        content = info.m_mathMLContent;
    if (content.IsEmpty())
        return false;

    bool success = false;
    wxString tempDir = FileUtilities::GetTempDirectory();
    if (wxDirExists(tempDir))
    {
        wxString extraNamespaces;
        wxString drawingHTML;

        if (type == wxT("svg"))
        {
            int svgMode = info.m_svgMode;
            if (svgMode == wxRichTextDrawingInfo::CodeMode_Default)
                svgMode = wxRichTextDrawingInfo::CodeMode_Image;

            wxString drawingFilename = FileUtilities::AppendPaths(tempDir, wxT("drawing.svg"));
            wxString relativeFilename = wxT("drawing.svg");

            if (svgMode == wxRichTextDrawingInfo::CodeMode_Inline)
            {
                wxBusyCursor busy;
                drawingHTML = StripXMLDirectives(content);
                success = true;
            }
            else if (svgMode == wxRichTextDrawingInfo::CodeMode_Object || svgMode == wxRichTextDrawingInfo::CodeMode_Embed)
            {
                wxRichTextImageInfo imageInfo;
                info.CopyTo(imageInfo);
                wxImage image;
                wxString s;
                wxRichTextHTMLContainerData containerData;
                wxString tag = wxT("object");
                if (svgMode == wxRichTextDrawingInfo::CodeMode_Embed)
                    tag = wxT("embed");

                bool provideURL = true;
                wxRichTextHTMLAdvHandler handler;
                handler.SetFlags(wxRICHTEXT_HANDLER_XHTML|wxRICHTEXT_HANDLER_USE_CSS);
                if (handler.WriteVectorImage(imageInfo, info.m_attr, relativeFilename, wxT("svg"), drawingHTML, containerData, tag, provideURL))
                {
                    drawingHTML << s;
                    drawingHTML << wxT("</") << tag << wxT(">");
                }
            }
            else // if (svgMode == wxRichTextDrawingInfo::CodeMode_Image)
            {
                success = FileUtilities::WriteText(drawingFilename, content);

                if (success)
                {
                    wxRichTextImageInfo imageInfo;
                    info.CopyTo(imageInfo);

                    bool provideURL = true;
                    wxRichTextHTMLContainerData containerData;
                    wxRichTextHTMLAdvHandler handler;
                    handler.SetFlags(wxRICHTEXT_HANDLER_XHTML|wxRICHTEXT_HANDLER_USE_CSS);
                    success = handler.WriteVectorImage(imageInfo, info.m_attr, relativeFilename, wxT("svg"), drawingHTML, containerData, wxT("img"), provideURL);
                }
            }
        }
        else if (type == wxT("mathml"))
        {
            wxBusyCursor busy;
            drawingHTML = StripXMLDirectives(content);
            success = true;
        }

        if (success)
        {
            wxString htmlFilename = FileUtilities::AppendPaths(tempDir, wxT("test.xhtml"));

            {
                wxFileOutputStream fileStream(htmlFilename);
                wxTextOutputStream textStream(fileStream);

                textStream << wxT("<!DOCTYPE html>\n");
                textStream << wxT("<html xmlns=\"http://www.w3.org/1999/xhtml\"") << extraNamespaces << wxT(">\n");
                textStream << wxT("<head>\n");
                textStream << wxT("<meta http-equiv=\"Content-Type\" content=\"application/xhtml+xml; charset=UTF-8\" />\n");
                if (type == wxT("mathml"))
                {
                    wxString mathJaxScript = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyString(wxT("MathJaxScript"));
                    if (!mathJaxScript.IsEmpty() && mathJaxScript != wxT("(none)"))
                    {
                        textStream << wxT("<script type=\"text/javascript\" src=\"") << mathJaxScript << wxT("\">\n");
                        textStream << wxT("</script>\n");
                    }
                }

                textStream << wxT("</head>\n");
                textStream << wxT("<body>\n");
                textStream << wxT("<p>");
                textStream << drawingHTML;
                textStream << wxT("</p>");
                textStream << wxT("</body>\n</html>\n");
            }

            ShowHTMLFile(htmlFilename, parent);
        }
    }

    return success;
}

// Shows an HTML file.
bool wxRichTextDrawingObjectTemplate::ShowHTMLFile(const wxString& htmlFile, wxWindow* parent)
{
    wxString url = FileUtilities::NativePathToURL(htmlFile);

#ifdef __WXMSW__
    // On Windows, we seem to need file:/// rather than file:/
    if (url.Find(wxT("file:/")) != wxNOT_FOUND && url.Find(wxT("file:///")) == wxNOT_FOUND)
        url.Replace(wxT("file:/"), wxT("file:///"));
#endif

    if (wxEditorCommandManager::Get())
    {
        wxString viewer = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyString(wxT("HTMLPreviewCommand"));
        if (viewer.IsEmpty() || viewer == wxT("(default)"))
        {
            // Skip to fallback
        }
        else if (viewer.Find(wxT("viewer:")) == 0)
        {
            wxString rest(viewer.AfterFirst(wxT(':')));
            if (rest.Find(wxT('/')) != wxNOT_FOUND)
            {
                wxString ext(rest.BeforeFirst(wxT('/')));
                wxString cmdName = rest.AfterFirst(wxT('/'));
                wxEditorCommands* commands = wxEditorCommandManager::Get()->GetFileType(ext, wxEDITOR_COMMAND_BY_EXTENSION);
                if (commands)
                {
                    wxEditorCommand* cmd = commands->FindViewerCommand(cmdName);
                    if (cmd)
                    {
                        wxEditorCommandInfo info;
                        info.m_command = cmd;
                        info.m_commands = commands;
                        info.m_fileType = commands->GetFileTypeName();
                        info.m_commandName = cmdName;
                        info.m_filename = url;
                        info.m_editing = false;

                        return wxEditorCommandManager::Get()->LaunchFile(info);
                    }
                }
            }
        }
        else
        {
            wxString cmdString = viewer + wxT(" \"") + url + wxT("\"");
            return wxExecute(cmdString, false) != 0;
        }

        wxEditorCommandInfo info;
        wxEditorCommandGetCommandStatus status = wxEditorCommandManager::Get()->GetCommand(parent, url, wxT("HTML files"), false, & info);
        if (status == wxEDITOR_COMMAND_CANCELLED)
            return true; // The user cancelled, so don't show an error message
        else if (status == wxEDITOR_COMMAND_SUCCESS)
        {
            if (info.m_command->IsDefault() || info.m_command->IsInternal())
            {
                return UIUtilities::ViewHTMLFile(htmlFile);
            }
            else
            {
                return wxEditorCommandManager::Get()->LaunchFile(info);
            }
        }
    }
    return UIUtilities::ViewHTMLFile(htmlFile); // fallback if somehow the correct command wasn't found
}

// Edits a file, prompting the user to reload it
bool wxRichTextDrawingObjectTemplate::EditFile(const wxString& filename, const wxString& fileType, wxWindow* parent)
{
    if (wxEditorCommandManager::Get())
    {
        wxEditorCommandInfo info;
        wxEditorCommandGetCommandStatus status =
            wxEditorCommandManager::Get()->GetCommand(parent, filename, fileType, true /* editing */, & info);
        if (status == wxEDITOR_COMMAND_CANCELLED)
        {
            // The user cancelled
            wxRemoveFile(filename);
            return false;
        }
        else if (status == wxEDITOR_COMMAND_SUCCESS)
        {
#if 0
            if (info.m_command->IsDefault() || info.m_command->IsInternal())
            {
                return UIUtilities::ViewHTMLFile(htmlFile);
            }
            else
#endif
            {
                if (wxEditorCommandManager::Get()->LaunchFile(info))
                {
                    int ans = wxMessageBoxEx(_("When you have finished editing, press OK to reload the file.\nPress Cancel to discard edits."), wxTheApp->GetAppName(), wxOK|wxCANCEL, parent);
                    if (ans == wxCANCEL)
                    {
                        wxRemoveFile(filename);
                        return false;
                    }

                    if (!wxFileExists(filename))
                    {
                        wxMessageBox(_("Sorry, the temporary file seems to have disappeared."), wxTheApp->GetAppName(), wxICON_INFORMATION|wxCANCEL, parent);
                    }
                    else
                        return true;
                }
            }
        }
    }
    if (wxFileExists(filename))
        wxRemoveFile(filename);
    return false;
}

// Strips out lines that can't appear inline
wxString wxRichTextDrawingObjectTemplate::StripXMLDirectives(const wxString& xml)
{
    if (xml.Find(wxT("<?xml")) == wxNOT_FOUND)
        return xml;

    wxString xml1(xml);
    wxString text;
    wxTextFile textFile;
    while (!xml1.IsEmpty())
    {
        if (xml1.Find(wxT('\n')) == wxNOT_FOUND)
        {
            textFile.AddLine(xml1);
            xml1 = wxEmptyString;
        }
        else
        {
            wxString line = xml1.BeforeFirst(wxT('\n'));
            xml1 = xml1.AfterFirst(wxT('\n'));
            textFile.AddLine(line);
        }
    }

    size_t i;
    for (i = 0; i < textFile.GetLineCount(); i++)
    {
        if (textFile.GetLine(i).Find(wxT("<?xml")) != wxNOT_FOUND || textFile.GetLine(i).Find(wxT("<!DOCTYPE")) != wxNOT_FOUND)
        {
            textFile.RemoveLine(i);
            i --;
        }
    }
    
    for (i = 0; i < textFile.GetLineCount(); i++)
        text << textFile.GetLine(i) << wxT("\n");

    return text;
}

// Finds the formats that this particular object should output
wxArrayString wxRichTextDrawingObjectTemplate::GetFormatsForTag(const wxString& tag) const
{
    wxArrayString tags = DataUtilities::StringToArray(tag, wxT(","));
    wxArrayString formats;
    wxArrayString defaultFormats;
    wxRichTextProperties properties;
    RichTextUtilities::ParseParameters(GetGlobalProperties().FindPropertyValueString(wxT("Formats")), properties);
    if (properties.GetCount() == 1 && properties.HasProperty(wxT("value")))
        defaultFormats = DataUtilities::StringToArray(properties.GetPropertyString(wxT("value")), wxT(","));
    if (properties.HasProperty(wxT("default")))
        defaultFormats = DataUtilities::StringToArray(properties.GetPropertyString(wxT("default")), wxT(","));

    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        wxVariant prop(properties[i]);
        wxString propName(prop.GetName());
        wxString value = prop.GetString();

        if (propName != wxT("default") && propName != wxT("value"))
        {
            size_t j;
            for (j = 0; j < tags.GetCount(); j++)
            {
                const wxString& t(tags[j]);
                if (propName.Lower() == t.Lower())
                {
                    wxArrayString formats2;
                    if (value.Lower() == wxT("all"))
                        value = wxT("svg,mathml,bitmap");
                    else if (value.Lower() == wxT("none"))
                    {
                        // Nothing. What does this actually mean?
                        continue;
                    }
                    formats2 = DataUtilities::StringToArray(value, wxT(","));

                    size_t k;
                    for (k = 0; k < formats2.GetCount(); k ++)
                    {
                        const wxString& f(formats2[k]);
                        if (formats.Index(f) == wxNOT_FOUND)
                            formats.Add(f);
                    }
                }
            }
        }
    }

    if (formats.GetCount() == 0)
        formats = defaultFormats;
    return formats;
}

// Updates a buffer after loading according to the options specified.
int wxRichTextDrawingObjectTemplate::ProcessDrawingObjectsAfterLoading(wxRichTextParagraphLayoutBox& box, const wxRichTextDrawingObjectOptions& options, bool forceUpdate)
{
    int count = 0;
#ifdef wxHAVE_RICHTEXT2
    if (options.m_loadFromExternalSVG || options.m_loadFromExternalSVG ||
        options.m_saveToExternalSVG || options.m_saveToExternalBitmap ||
        options.m_dynamicallyConvertSVGToBitmap)
    {
        wxRichTextIterator it(& box, wxRichTextIterator::RECURSE);
        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextObject* obj = it.GetCurrentObject();
            if (obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("drawing-object"))
            {
                wxRichTextImageField* field = wxDynamicCast(obj, wxRichTextImageField);
                if (field)
                {
                    count += ProcessDrawingObjectAfterLoading(field, options, forceUpdate);
                }
            }
            else if (obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("footnote"))
            {
                wxRichTextSpecialObject specialObject(obj);
                wxRichTextFootnote footnote(true, specialObject);
                wxRichTextBuffer footnoteBuffer;
                footnote.CopyToBuffer(footnoteBuffer);

                int subChangeCount = ProcessDrawingObjectsAfterLoading(footnoteBuffer, options, forceUpdate);

                count += subChangeCount;

                if (subChangeCount > 0)
                {
                    footnote.CopyFromBuffer(footnoteBuffer);
                    footnote.CopyTo(specialObject);
                    specialObject.Apply(obj);
                }
            }

            it.NextObject();
        }
    }
#endif
    return count;
}

// Updates a drawing object after loading according to the options specified.
// Returns the number of changes.
// Name policy:
// We have 3 locations for possible type.
// 1. Requested type in options
// 2. Type implied by file extension
// 3. Existing bitmap type
//
// 
int wxRichTextDrawingObjectTemplate::ProcessDrawingObjectAfterLoading(wxRichTextImageField* field, const wxRichTextDrawingObjectOptions& options, bool forceUpdate)
{
    int changeCount = 0;

    wxRichTextSpecialObject specialObject(field);
    wxRichTextDrawingInfo info(specialObject, field);

    // If we are both regenerating SVGs and loading bitmaps from files, what takes
    // precedence? Compare timestamp of SVG with SVG file. If no SVG file, with bitmap file.

    wxString bitmapPath = GetFullPath(info, options, true);
    wxString svgPath = GetFullPath(info, options, false);
    wxBitmapType bitmapType = GetBitmapType(info, options);

    //bool loadedSVG = false;
    bool loadedBitmap = false;

    // Check if SVG should be read from disk.
    if (!svgPath.IsEmpty() && options.m_loadFromExternalSVG && wxFileExists(svgPath))
    {
        wxString fileTimeStamp(GetTimeStamp(svgPath));
        if (info.m_svgTimeStamp.IsEmpty() || IsLaterThan(fileTimeStamp, info.m_svgTimeStamp))
        {
            wxString text = FileUtilities::LoadTextFileIntoString(svgPath);
            // Can't currently load the SVG if stored in a project resource
            // TODO: Make a function wxRichTextSpecialObjectTemplates::SetTextResource(name, content);
            if (!text.IsEmpty() && info.m_svgResource.IsEmpty())
            {
                info.m_svgContent = text;
                info.m_svgTimeStamp = fileTimeStamp;
                //loadedSVG = true;
                changeCount ++;
            }
        }
    }

    // TODO: perhaps if we're going to generate the bitmap, don't load
    if (!bitmapPath.IsEmpty() && options.m_loadFromExternalBitmap && wxFileExists(bitmapPath))
    {
        wxString fileTimeStamp(GetTimeStamp(bitmapPath));
        if (!info.GetImageBlock().IsOk() || info.m_bitmapTimeStamp.IsEmpty() || IsLaterThan(fileTimeStamp, info.m_bitmapTimeStamp))
        {
            wxImage image;
            if (info.GetImageBlock().MakeImageBlock(bitmapPath, bitmapType, image, false))
            {
                info.m_bitmapTimeStamp = fileTimeStamp;

                info.m_showImage = true;
                loadedBitmap = true;
                changeCount ++;
            }
        }
    }

    bool createdBitmap = false;

    // May have loaded bitmap, but may still now have a more recent SVG so regenerate.
    if (/* !loadedBitmap && */ options.m_dynamicallyConvertSVGToBitmap &&
        wxRichTextEditorCustomFunctionality::Get() &&
        wxRichTextEditorCustomFunctionality::Get()->HasSVGToPNGConversionCapability() &&
        !(info.m_svgContent.IsEmpty() && info.m_svgResource.IsEmpty()))
    {
        if (forceUpdate || !info.m_imageBlock.IsOk() ||
            (!info.m_bitmapTimeStamp.IsEmpty() && !info.m_svgTimeStamp.IsEmpty() && IsLaterThan(info.m_svgTimeStamp, info.m_bitmapTimeStamp)))
        {
            if (ConvertSVGToBitmap(info, options))
            {
                info.m_showImage = true;
                changeCount ++;
                createdBitmap = true;
            }
        }
    }
    
    // Save the bitmap.
    // TODO: add to drawing object page properties when applying
    // changes to SVG or bitmap.
    if (options.m_saveToExternalBitmap && info.GetImageBlock().IsOk() &&
        !bitmapPath.IsEmpty() && (createdBitmap || !loadedBitmap))
    {
        wxString fileTimeStamp;
        bool saveFile = false;
        if (!wxFileExists(bitmapPath))
            saveFile = true;
        else if (createdBitmap)
            saveFile = true;
        else
        {
            fileTimeStamp = GetTimeStamp(bitmapPath);
            if (!info.m_bitmapTimeStamp.IsEmpty() && IsLaterThan(info.m_bitmapTimeStamp, fileTimeStamp))
                saveFile = true;
        }

        // The only point at which the timestamp won't be updated if empty here,
        // is when we don't have a file time stamp. We can't set it to Now since
        // we are then making a claim it's more recent than e.g. the SVG.
        if (info.m_bitmapTimeStamp.IsEmpty() && !fileTimeStamp.IsEmpty() && !saveFile)
        {
            info.m_bitmapTimeStamp = fileTimeStamp;
            changeCount ++;
        }

        if (saveFile)
        {
            // Ensure all subfolders are created
            FileUtilities::MkDirRecursively(wxPathOnly(bitmapPath));

            // Check extension matches actual bitmap and change type if not.
            int t = wxImageBlock::DetermineImageType(bitmapPath);
            if (t != info.GetImageBlock().GetImageType() && t != -1)
            {
                wxImage image;
                if (info.GetImageBlock().Load(image))
                {
                    image.SetOption(wxT("quality"), options.m_bitmapQuality);
                    image.SaveFile(bitmapPath, (wxBitmapType) t);
                }
            }
            else
                info.GetImageBlock().Write(bitmapPath);

            // Ensure that the bitmap's timestamp matches or exceeds the file's timestamp,
            // or we'll keep reading the file even though it's not necessary, since the file
            // will now seem to be newer than the newly-created bitmap.
            if (createdBitmap || info.m_bitmapTimeStamp.IsEmpty())
                info.m_bitmapTimeStamp = GetTimeStampNow();
        }
    }

    // Don't do this when forcing update and an SVG already exists, because the SVG on disk
    // might still be more up-to-date. Arguably.
    if (options.m_saveToExternalSVG && !svgPath.IsEmpty())
    {
        wxString fileTimeStamp;
        bool saveFile = false;
        if (!wxFileExists(svgPath))
            saveFile = true;
        else
        {
            fileTimeStamp = GetTimeStamp(svgPath);
            if (!info.m_svgTimeStamp.IsEmpty() && IsLaterThan(info.m_svgTimeStamp, fileTimeStamp))
                saveFile = true;
        }

        if (info.m_svgTimeStamp.IsEmpty() && !saveFile && !fileTimeStamp.IsEmpty())
        {
            info.m_svgTimeStamp = fileTimeStamp;
            changeCount ++;
        }

        if (saveFile)
        {
            // Ensure all subfolders are created
            FileUtilities::MkDirRecursively(wxPathOnly(svgPath));

            // Write contents or resource
            wxString content;
            if (!info.m_svgResource.IsEmpty())
                content = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetTextResource(info.m_svgResource);
            else
                content = info.m_svgContent;

            if (!content.IsEmpty())
            {
                FileUtilities::WriteText(svgPath, content);

                // Ensure that the SVG's timestamp matches or exceeds the file's timestamp,
                // or we'll keep reading the file even though it's not necessary, since the file
                // will now seem to be newer than the internal SVG.
                info.m_svgTimeStamp = GetTimeStampNow();

                changeCount ++;
            }
        }
    }

    if (changeCount > 0)
    {
        info.CopyTo(field);
        field->UpdateAttributesForKindOfContent();
    }

    return changeCount;
}


// Updates a buffer before saving according to the options specified.
int wxRichTextDrawingObjectTemplate::ProcessDrawingObjectsBeforeSaving(wxRichTextParagraphLayoutBox& box, const wxRichTextDrawingObjectOptions& options, bool forceUpdate)
{
    int count = 0;
#ifdef wxHAVE_RICHTEXT2
    if (options.m_removeBitmapFromDocument)
    {
        wxRichTextIterator it(& box);
        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextObject* obj = it.GetCurrentObject();
            if (obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("drawing-object"))
            {
                wxRichTextImageField* field = wxDynamicCast(obj, wxRichTextImageField);
                if (field)
                {
                    count += ProcessDrawingObjectBeforeSaving(field, options, forceUpdate);
                }
            }
            else if (obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("footnote"))
            {
                wxRichTextSpecialObject specialObject(obj);
                wxRichTextFootnote footnote(true, specialObject);
                wxRichTextBuffer footnoteBuffer;
                footnote.CopyToBuffer(footnoteBuffer);

                int subChangeCount = ProcessDrawingObjectsBeforeSaving(footnoteBuffer, options, forceUpdate);

                count += subChangeCount;

                if (subChangeCount > 0)
                {
                    footnote.CopyFromBuffer(footnoteBuffer);
                    footnote.CopyTo(specialObject);
                    specialObject.Apply(obj);
                }
            }

            it.NextObject();
        }
    }
#endif
    return count;
}

// Updates a drawing object before saving according to the options specified.
// Returns the number of changes.
int wxRichTextDrawingObjectTemplate::ProcessDrawingObjectBeforeSaving(wxRichTextImageField* field, const wxRichTextDrawingObjectOptions& options, bool forceUpdate)
{
    int count = 0;
    if (options.m_removeBitmapFromDocument)
    {
        if (field->GetImageBlock().IsOk())
        {
            field->ResetImageCache();
            field->GetImageBlock().Clear();
            field->GetProperties().SetProperty(wxT("ShowImage"), wxT("false"));
            field->UpdateAttributesForKindOfContent();

            count ++;
        }
    }

    return count;
}

// Get the timestamp for now
wxString wxRichTextDrawingObjectTemplate::GetTimeStampNow()
{
    return DataUtilities::FormatISODateTime(wxDateTime::Now());
}

// Get the timestamp for the given filename, or empty if file does not exist
wxString wxRichTextDrawingObjectTemplate::GetTimeStamp(const wxString& filename)
{
    wxString str;
    if (filename.IsEmpty())
        return str;
    if (!wxFileExists(filename))
        return str;

    return DataUtilities::FormatISODateTime(wxFileName(filename).GetModificationTime());
}

// Is time1 later than time2?
bool wxRichTextDrawingObjectTemplate::IsLaterThan(const wxString& time1, const wxString& time2)
{
    if (!time1.IsEmpty() && time2.IsEmpty())
        return true;
    else if (!time2.IsEmpty() && time1.IsEmpty())
        return false;
    else if (time1.IsEmpty() && time2.IsEmpty())
        return false;

    wxDateTime dateTime1;
    if (!dateTime1.ParseDateTime(time1))
        return false;
    wxDateTime dateTime2;
    if (!dateTime2.ParseDateTime(time2))
        return false;

    return dateTime1.IsLaterThan(dateTime2);
}

// Get the full path of the external file for the given drawing object
wxString wxRichTextDrawingObjectTemplate::GetFullPath(const wxRichTextDrawingInfo& info, const wxRichTextDrawingObjectOptions& options, bool isBitmap)
{
    if (info.m_name.IsEmpty())
        return wxEmptyString;

    // Should we specify file type if we don't already have a bitmap?
    // Should we take a hint from the extension in the name, if any?
    // In fact we should probably look for a file of several types:
    // PNG, JPG, JPEG, TIF, TIFF, GIF
    // OR: check the existing extension. If none, assume PNG since we want the
    // least lossy alternative. But should probably be able to customise this.
    wxString path;
    if (wxRichTextEditorCustomFunctionality::Get())
    {
        wxString projectFolder = wxPathOnly(wxRichTextEditorCustomFunctionality::Get()->GetProperty(wxT("ProjectFilename")));
        if (!options.m_externalImageFolder.IsEmpty())
        {
            if (FileUtilities::IsAbsolutePath(options.m_externalImageFolder))
                path = options.m_externalImageFolder;
            else
                path = FileUtilities::AppendPaths(projectFolder, options.m_externalImageFolder);
        }
        else
            path = projectFolder;
    }

    // Couldn't find a suitable path
    if (path.IsEmpty())
        return wxEmptyString;

    wxString name = FileUtilities::MakeValidFilename(info.m_name, true, true);
    path = FileUtilities::AppendPaths(path, name);

    if (isBitmap)
    {
        wxBitmapType bitmapType = GetBitmapType(info, options);
        wxString ext = wxImageBlock::DetermineExtension((int) bitmapType);
        if (FileUtilities::GetExtension(path) != ext)
        {
            if (!FileUtilities::GetExtension(path).IsEmpty())
                FileUtilities::StripExtension(path);
            path += wxT(".");
            path += ext;
        }
    }
    else
    {
        if (FileUtilities::GetExtension(path) != wxT("svg"))
        {
            if (!FileUtilities::GetExtension(path).IsEmpty())
                FileUtilities::StripExtension(path);

            path += wxT(".svg");
        }
    }

    return path;
}

// Get the actual bitmap type by looking at various sources
wxBitmapType wxRichTextDrawingObjectTemplate::GetBitmapType(const wxRichTextDrawingInfo& info, const wxRichTextDrawingObjectOptions& options)
{
    wxBitmapType bitmapType = (wxBitmapType) wxBITMAP_TYPE_INVALID;
    if (!info.m_name.IsEmpty())
    {
        int t = wxImageBlock::DetermineImageType(info.m_name);
        if (t != -1)
            bitmapType = (wxBitmapType) t;
    }
    // This overrides the individual image types; can set to -1 to use the original file type
    if (options.m_bitmapType != -1)
        bitmapType = (wxBitmapType) options.m_bitmapType;
    if (bitmapType == wxBITMAP_TYPE_INVALID && info.GetImageBlock().Ok())
        bitmapType = (wxBitmapType) info.GetImageBlock().GetImageType();
    if (bitmapType == wxBITMAP_TYPE_INVALID)
        bitmapType = (wxBitmapType) wxBITMAP_TYPE_PNG;

    return bitmapType;
}

// Convert SVG to bitmap
bool wxRichTextDrawingObjectTemplate::ConvertSVGToBitmap(wxRichTextDrawingInfo& info, const wxRichTextDrawingObjectOptions& options)
{
    if (!wxRichTextEditorCustomFunctionality::Get() || !wxRichTextEditorCustomFunctionality::Get()->HasSVGToPNGConversionCapability())
        return false;

    wxString content;
    if (!info.m_svgResource.IsEmpty())
        content = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetTextResource(info.m_svgResource);
    else
        content = info.m_svgContent;

    if (!content.IsEmpty())
    {
        wxString rootName;
        if (!info.GetSVGResource().IsEmpty())
        {
            rootName = info.GetSVGResource();
            if (rootName.Find(wxT("\\")) != wxNOT_FOUND || rootName.Find(wxT("/")) != wxNOT_FOUND)
                rootName = wxFileNameFromPath(rootName);
        }
        if (rootName.IsEmpty() && !info.GetName().IsEmpty())
            rootName = info.GetName();
        if (rootName.IsEmpty())
            rootName = wxT("image");
        if (rootName.Find(wxT(".")) != wxNOT_FOUND)
            FileUtilities::StripExtension(rootName);

        wxString inputFilename(rootName + wxT(".svg"));
        wxString outputFilename(rootName + wxT(".png"));

        wxString fullInputFilename(FileUtilities::AppendPaths(FileUtilities::GetTempDirectory(), inputFilename));
        wxString fullOutputFilename(FileUtilities::AppendPaths(FileUtilities::GetTempDirectory(), outputFilename));

        FileUtilities::WriteText(fullInputFilename, content);

        wxWindow* parent = wxTheApp->GetTopWindow();
        wxString err;
        bool success = wxRichTextEditorCustomFunctionality::Get()->ConvertSVGToPNG(fullInputFilename, fullOutputFilename, wxDefaultSize, parent, err);

        if (success)
        {
            // Read in the PNG file
            if (wxFileExists(fullOutputFilename))
            {
                wxBitmapType targetBitmapType = GetBitmapType(info, options);

                wxImage image;
                // Don't convert to JPEG in MakeImageBlock since we don't get a chance to set the quality.
                if (info.GetImageBlock().MakeImageBlock(fullOutputFilename, wxBITMAP_TYPE_PNG, image, false))
                {
                    if (info.GetImageBlock().IsOk())
                    {
                        info.m_bitmapTimeStamp = wxRichTextDrawingObjectTemplate::GetTimeStampNow();

                        if (targetBitmapType != wxBITMAP_TYPE_PNG)
                        {
                            if (!image.IsOk())
                                info.GetImageBlock().Load(image);
                            if (image.IsOk())
                            {
                                info.GetImageBlock().Clear();
                                if (!info.GetImageBlock().MakeImageBlock(image, targetBitmapType, options.m_bitmapQuality))
                                    success = false;
                            }
                        }
                    }
                    else
                        success = false;
                }
                else
                    success = false;
            }
        }
        else
        {
            wxLogError(_("Sorry, failed to convert the SVG image."));
        }

        if (wxFileExists(fullInputFilename))
            wxRemoveFile(fullInputFilename);
        if (wxFileExists(fullOutputFilename))
            wxRemoveFile(fullOutputFilename);

        return success;
    }
    return false;
}

#if 0

IMPLEMENT_CLASS(wxRichTextDrawingInfo, wxRichTextImageFieldInfo)

wxRichTextDrawingInfo::wxRichTextDrawingInfo(const wxRichTextSpecialObject& obj, wxRichTextImageField* imageField)
{
    CopyFrom(obj, imageField);
}

void wxRichTextDrawingInfo::CopyFrom(const wxRichTextSpecialObject& obj, wxRichTextImageField* imageField)
{
    m_altText = obj.GetProperty(wxT("Alt"));
    m_title = obj.GetProperty(wxT("Title"));
    m_url = obj.GetProperty(wxT("URL"));
    m_name = obj.GetProperty(wxT("Name"));
    //m_id = obj.GetProperty(wxT("Id"));
    //m_class = obj.GetProperty(wxT("Class"));
    m_tag = obj.GetProperty(wxT("Tag"));
    m_preserveOriginalFormat = (obj.GetProperty(wxT("PreserveOriginalFormat")) == wxT("true"));
    m_showImage = (obj.GetProperty(wxT("ShowImage")) == wxT("true"));
    m_svgResource = obj.GetProperty(wxT("SVGResource"));
    m_svgMode = wxAtoi(obj.GetProperty(wxT("SVGMode")));
    m_mathMLResource = obj.GetProperty(wxT("MathMLResource"));
    m_attr = RichTextUtilities::HexStringToAttributes(obj.GetProperty(wxT("Attributes")));

    m_bitmapTimeStamp = obj.GetProperty(wxT("BitmapTime"));
    m_svgTimeStamp = obj.GetProperty(wxT("SVGTime"));
    m_mathMLTimeStamp = obj.GetProperty(wxT("MathMLTime"));

    if (imageField)
    {
        m_imageBlock = imageField->GetImageBlock();
        m_properties = imageField->GetProperties();

        if (imageField->HasXMLType(wxT("svg")))
            m_svgContent = imageField->GetXML(wxT("svg"));
        if (imageField->HasXMLType(wxT("mathml")))
            m_mathMLContent = imageField->GetXML(wxT("mathml"));
    }
}

void wxRichTextDrawingInfo::CopyFrom(wxRichTextImageField* imageField)
{
    wxRichTextSpecialObject obj(imageField);
    CopyFrom(obj, imageField);
}

void wxRichTextDrawingInfo::CopyTo(wxRichTextSpecialObject& obj) const
{
    obj.SetProperty(wxT("Alt"), m_altText);
    obj.SetProperty(wxT("Title"), m_title);
    obj.SetProperty(wxT("URL"), m_url);
    //obj.SetProperty(wxT("Id"), m_id);
    //obj.SetProperty(wxT("Class"), m_class);
    obj.SetProperty(wxT("Tag"), m_tag);
    obj.SetProperty(wxT("PreserveOriginalFormat"), m_preserveOriginalFormat ? wxT("true") : wxT("false"));
    obj.SetProperty(wxT("ShowImage"), m_showImage ? wxT("true") : wxT("false"));
    obj.SetProperty(wxT("Name"), m_name);
    obj.SetProperty(wxT("SVGResource"), m_svgResource);
    obj.SetProperty(wxT("MathMLResource"), m_mathMLResource);
    obj.SetProperty(wxT("Attributes"), RichTextUtilities::AttributesToHexString(m_attr));
    obj.SetProperty(wxT("SVGMode"), wxString::Format(wxT("%d"), m_svgMode));

    obj.SetProperty(wxT("BitmapTime"), m_bitmapTimeStamp);
    obj.SetProperty(wxT("SVGTime"), m_svgTimeStamp);
    obj.SetProperty(wxT("MathMLTime"), m_mathMLTimeStamp);
}

void wxRichTextDrawingInfo::CopyTo(wxRichTextImageInfo& imageInfo) const
{
    imageInfo.m_name = m_name;
    imageInfo.m_url = m_url;
    //imageInfo.m_id = m_id;
    //imageInfo.m_class = m_class;
    imageInfo.m_id = GetProperties().GetPropertyString(wxT("Id"));
    imageInfo.m_class = GetProperties().GetPropertyString(wxT("Class"));
    imageInfo.m_altText = m_altText;
    imageInfo.m_title = m_title;
    imageInfo.m_preserveOriginalFormat = m_preserveOriginalFormat;
}

// Copy info to the field object
void wxRichTextDrawingInfo::CopyTo(wxRichTextField* field) const
{
    field->GetProperties().MergeProperties(GetProperties());

    wxRichTextSpecialObject obj(field, wxT("drawing-object"));
    CopyTo(obj);
    obj.Apply(field);

    wxRichTextImageField* imageField = wxDynamicCast(field, wxRichTextImageField);
    if (imageField)
    {
        imageField->GetImageBlock() = GetImageBlock();
        imageField->ResetImageCache();
        imageField->SetXML(m_svgContent, wxT("svg"));
        imageField->SetXML(m_mathMLContent, wxT("mathml"));
    }
}

void wxRichTextDrawingInfo::Copy(const wxRichTextDrawingInfo& info)
{
    m_altText = info.m_altText;
    m_title = info.m_title;
    m_url = info.m_url;
    //m_id = info.m_id;
    //m_class = info.m_class;
    m_tag = info.m_tag;

    m_name = info.m_name;
    m_svgContent = info.m_svgContent;
    m_svgResource = info.m_svgResource;
    m_mathMLContent = info.m_mathMLContent;
    m_mathMLResource = info.m_mathMLResource;

    m_attr = info.m_attr;
    m_properties = info.m_properties;

    m_preserveOriginalFormat = info.m_preserveOriginalFormat;
    m_showImage = info.m_showImage;
    m_svgMode = info.m_svgMode;

    m_imageBlock = info.m_imageBlock;

    m_bitmapTimeStamp = info.m_bitmapTimeStamp;
    m_svgTimeStamp = info.m_svgTimeStamp;
    m_mathMLTimeStamp = info.m_mathMLTimeStamp;
}

bool wxRichTextDrawingInfo::Eq(const wxRichTextDrawingInfo& info) const
{
    return (
    m_altText == info.m_altText &&
    m_title == info.m_title &&
    m_url == info.m_url &&

    m_name == info.m_name &&
    m_svgContent == info.m_svgContent &&
    m_svgResource == info.m_svgResource &&
    m_mathMLContent == info.m_mathMLContent &&
    m_mathMLResource == info.m_mathMLResource &&
    //m_id == info.m_id &&
    //m_class == info.m_class &&
    m_tag == info.m_tag &&
    m_attr == info.m_attr &&

    m_properties == info.m_properties &&

    m_showImage == info.m_showImage &&
    m_preserveOriginalFormat == info.m_preserveOriginalFormat &&

    m_svgMode == info.m_svgMode &&

    m_bitmapTimeStamp == info.m_bitmapTimeStamp &&
    m_svgTimeStamp == info.m_svgTimeStamp &&
    m_mathMLTimeStamp == info.m_mathMLTimeStamp &&

    RichTextUtilities::ImageBlockIsEq(m_imageBlock, info.m_imageBlock)

    );
}

void wxRichTextDrawingInfo::Init()
{
    m_svgContent = wxEmptyString;
    m_mathMLContent = wxEmptyString;
    //m_id = wxEmptyString;
    //m_class = wxEmptyString;

    m_preserveOriginalFormat = false;
    m_showImage = false;

    m_svgMode = CodeMode_Default;

    m_bitmapTimeStamp = wxEmptyString;
    m_svgTimeStamp = wxEmptyString;
    m_mathMLTimeStamp = wxEmptyString;
}
#endif

#if wxUSE_DATAOBJ && defined(wxHAVE_RICHTEXT2)

const wxChar *wxMathMLDataObject::ms_mathMLFormatId = wxT("MathML");

static wxMBConvUTF16 s_mbConvUTF16;

static inline wxMBConv& GetConv()
{
#ifdef __WXMSW__
    return s_mbConvUTF16;
#else
    return wxConvUTF8;
#endif
}

wxMathMLDataObject::wxMathMLDataObject(const wxString& mathML)
{
    m_mathML = mathML;
    if (!m_mathML.IsEmpty() && m_mathML.Find(wxT("<?xml ")) == wxNOT_FOUND)
        m_mathML = wxString(wxT("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n")) + m_mathML;
#ifdef __WXMSW__
    m_mathML.Replace(wxT("encoding=\"UTF-8\""), wxT("encoding=\"UTF-16\""));
#endif

    m_formatMathML.SetId(GetMathMLFormatId());

    SetFormat(m_formatMathML);
}

wxMathMLDataObject::~wxMathMLDataObject()
{
}

wxDataFormat wxMathMLDataObject::GetPreferredFormat(Direction WXUNUSED(dir)) const
{
    return m_formatMathML;
}

size_t wxMathMLDataObject::GetDataSize() const
{
    size_t outLen = 0;
    wxCharBuffer buffer = GetConv().cWC2MB(m_mathML.c_str(), m_mathML.Length()+1, & outLen);
    
    size_t sz = outLen + 1;
    // Allow terminating zero and 2 bytes for BOM
#ifdef __WXMSW__
    sz += 2;
#endif
    return sz;
}

bool wxMathMLDataObject::GetDataHere(void *pBuf) const
{
    size_t outLen = 0;
    wxCharBuffer buffer = GetConv().cWC2MB(m_mathML.c_str(), m_mathML.Length()+1, & outLen);

    unsigned char* b = (unsigned char*) pBuf;
#ifdef __WXMSW__
    // UTF16
    b[0] = 0xFF;
    b[1] = 0xFE;
    b += 2;
#endif
    memcpy((char*) b, (const char*) buffer, outLen);
    ((char*) b)[outLen] = 0;

    return true;
}

bool wxMathMLDataObject::SetData(size_t len, const void *buf)
{
    unsigned char* bOriginal = (unsigned char*) buf;
    wxMBConv* conv = & GetConv();

    unsigned char* b = new unsigned char[len+2];
    memcpy(b, bOriginal, len+2);
    b[len] = 0;
    b[len+1] = 0;

    if (b[0] == 0xFF && b[1] == 0xFE)
    {
        b += 2;
        conv = & s_mbConvUTF16;
    }
    else if (b[0] == 0xEF && b[1] == 0xBB && b[2] == 0xBF)
    {
        b += 3;
        conv = & wxConvUTF8;
    }

    m_mathML = wxString((const char*) b, *conv);

#if 0
    // Remove rubbish from end of string; maybe a bug in the UTF16 converter?
    // No longer necessary since we terminate the buffer properly.
    wxString found = wxT("</math>");
    int idx = m_mathML.Find(found);
    if (idx == wxNOT_FOUND)
    {
        found = wxT("</mml:math>");
        idx = m_mathML.Find(found);
    }
    if (idx != wxNOT_FOUND)
    {
        m_mathML = m_mathML.Mid(0, idx + found.Length());
    }
#endif

    m_mathML.Replace(wxT("encoding=\"UTF-16\""), wxT("encoding=\"UTF-8\""));

    return true;
}

const wxChar *wxSVGDataObject::ms_svgFormatId = wxT("image/svg+xml");

wxSVGDataObject::wxSVGDataObject(const wxString& svg)
{
    m_svg = svg;
    if (!m_svg.IsEmpty() && m_svg.Find(wxT("<?xml ")) == wxNOT_FOUND)
        m_svg = wxString(wxT("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n")) + m_svg;

    m_formatSVG.SetId(GetSVGFormatId());

    SetFormat(m_formatSVG);
}

wxSVGDataObject::~wxSVGDataObject()
{
}

wxDataFormat wxSVGDataObject::GetPreferredFormat(Direction WXUNUSED(dir)) const
{
    return m_formatSVG;
}

size_t wxSVGDataObject::GetDataSize() const
{
    size_t outLen = 0;
    wxCharBuffer buffer = wxConvUTF8.cWC2MB(m_svg.c_str(), m_svg.Length()+1, & outLen);
    size_t sz = outLen + 1;
    return sz;
}

bool wxSVGDataObject::GetDataHere(void *pBuf) const
{
    size_t outLen = 0;
    wxCharBuffer buffer = wxConvUTF8.cWC2MB(m_svg.c_str(), m_svg.Length()+1, & outLen);
    unsigned char* b = (unsigned char*) pBuf;
    memcpy((char*) b, (const char*) buffer, outLen);
    ((char*) b)[outLen] = 0;

    return true;
}

bool wxSVGDataObject::SetData(size_t len, const void *buf)
{
    unsigned char* bOriginal = (unsigned char*) buf;
    wxMBConv* conv = & wxConvUTF8;

    // Make a copy of the buffer in order to set terminating zero, else conversion can fail
    unsigned char* b = new unsigned char[len+2];
    memcpy(b, bOriginal, len+2);
    b[len] = 0;
    b[len+1] = 0;

    if (b[0] == 0xFF && b[1] == 0xFE)
    {
        b += 2;
        conv = & s_mbConvUTF16;
    }
    else if (b[0] == 0xEF && b[1] == 0xBB && b[2] == 0xBF)
    {
        b += 3;
        conv = & wxConvUTF8;
    }

    m_svg = wxString((const char*) b, *conv);

    delete[] b;

#if 0
    // Remove rubbish from end of string; maybe a bug in the UTF16 converter?
    // No longer necessary since we terminate the buffer properly.
    wxString found = wxT("</svg>");
    int idx = m_svg.Find(found);
    if (idx == wxNOT_FOUND)
    {
        found = wxT("</svg:svg>");
        idx = m_svg.Find(found);
    }
    if (idx != wxNOT_FOUND)
    {
        m_svg = m_svg.Mid(0, idx + found.Length());
    }
#endif

    m_svg.Replace(wxT("encoding=\"UTF-16\""), wxT("encoding=\"UTF-8\""));

    return true;
}

#if defined(__WXMAC__) && wxCHECK_VERSION(3,1,0)
const wxChar *wxPNGDataObject::ms_pngFormatId = wxT("public.png");
#else
const wxChar *wxPNGDataObject::ms_pngFormatId = wxT("PNG");
#endif

wxPNGDataObject::wxPNGDataObject()
{
    Init();
}

void wxPNGDataObject::Init()
{
    m_formatPNG.SetId(GetPNGFormatId());
    SetFormat(m_formatPNG);
}

wxPNGDataObject::wxPNGDataObject(const wxRichTextImageBlock& imageBlock)
{
    Init();
    m_imageBlock = imageBlock;
}

wxPNGDataObject::~wxPNGDataObject()
{
}

wxDataFormat wxPNGDataObject::GetPreferredFormat(Direction WXUNUSED(dir)) const
{
    return m_formatPNG;
}

size_t wxPNGDataObject::GetDataSize() const
{
    return (size_t) m_imageBlock.GetDataSize();
}

bool wxPNGDataObject::GetDataHere(void *pBuf) const
{
    if (m_imageBlock.GetData())
    {
        memcpy(pBuf, m_imageBlock.GetData(), m_imageBlock.GetDataSize());
        return true;
    }
    else
        return false;
}

bool wxPNGDataObject::SetData(size_t len, const void *buf)
{
    m_imageBlock.Clear();
    m_imageBlock.SetData(new unsigned char[len]);
    m_imageBlock.SetDataSize(len);
    memcpy(m_imageBlock.GetData(), buf, len);
    m_imageBlock.SetImageType(wxBITMAP_TYPE_PNG);
    return true;
}

void wxEmbeddedODTData::Copy(const wxEmbeddedODTData& data)
{
    Clear();
    if (data.m_size > 0)
    {
        m_data = new unsigned char[data.m_size];
        m_size = data.m_size;
        int i;
        for (i = 0; i < m_size; i++)
            m_data[i] = data.m_data[i];
    }
}

void wxEmbeddedODTData::SetData(unsigned char* data)
{
    delete[] m_data;
    m_data = data;
}

// Makes a copy
void wxEmbeddedODTData::CopyData(unsigned char* data, int size)
{
    delete[] m_data;
    m_data = new unsigned char[size];
    memcpy((void*) m_data, (void*) data, size);
    m_size = size;
}

void wxEmbeddedODTData::Clear()
{
    delete[] m_data;
    m_data = NULL;
    m_size = 0;
}

// Copies to a file
bool wxEmbeddedODTData::CopyToFile(const wxString& filename) const
{
    if (!IsOk())
        return false;

    wxFileOutputStream stream(filename);
    if (stream.IsOk())
    {
        stream.Write(m_data, m_size);
        return true;
    }
    return false;
}

// Gets the text of the named entry in the ODT data
wxString wxEmbeddedODTData::GetFileText(const wxString& entryName) const
{
    wxString text;
    if (!IsOk())
        return text;

    wxMemoryInputStream memStream((const char*) m_data, m_size);
    if (memStream.IsOk())
    {
        wxZipInputStream zipStr(memStream, wxConvUTF8);

        wxZipEntry* zipEntry = ArchiveUtilities::FindEntry(zipStr, entryName);
        if (zipEntry && ArchiveUtilities::CopyEntryToText(zipStr, text, zipEntry))
        {
            delete zipEntry;
            return text;
        }
        else if (zipEntry)
            delete zipEntry;
    }

    return text;
}

const wxChar *wxEmbeddedODTDataObject::ms_odtDataFormatId = wxT("Star Embed Source (XML)");

wxEmbeddedODTDataObject::wxEmbeddedODTDataObject()
{
    Init();
}

wxEmbeddedODTDataObject::wxEmbeddedODTDataObject(const wxEmbeddedODTData& data)
{
    Init();
    m_odtData = data;
}

void wxEmbeddedODTDataObject::Init()
{
    m_formatODTData.SetId(GetODTDataFormatId());
    SetFormat(m_formatODTData);
}

wxEmbeddedODTDataObject::~wxEmbeddedODTDataObject()
{
}

wxDataFormat wxEmbeddedODTDataObject::GetPreferredFormat(Direction WXUNUSED(dir)) const
{
    return m_formatODTData;
}

size_t wxEmbeddedODTDataObject::GetDataSize() const
{
    return (size_t) m_odtData.GetSize();
}

bool wxEmbeddedODTDataObject::GetDataHere(void *pBuf) const
{
    if (!pBuf || !m_odtData.IsOk())
        return false;

    memcpy(pBuf, (void*) m_odtData.GetData(), m_odtData.GetSize());

    return true;
}

bool wxEmbeddedODTDataObject::SetData(size_t len, const void *buf)
{
    m_odtData.CopyData((unsigned char*) buf, len);
    return true;
}

#endif
    // wxUSE_DATAOBJ

void wxRichTextDrawingObjectOptions::Init()
{
    m_externalImageFolder = wxEmptyString;
    m_loadFromExternalSVG = false;
    m_saveToExternalSVG = false;
    m_loadFromExternalBitmap = false;
    m_saveToExternalBitmap = false;
    m_dynamicallyConvertSVGToBitmap = false;
    m_removeBitmapFromDocument = false;
    m_bitmapType = wxBITMAP_TYPE_PNG;
    m_bitmapQuality = 80;
}

void wxRichTextDrawingObjectOptions::Copy(const wxRichTextDrawingObjectOptions& options)
{
    m_externalImageFolder = options.m_externalImageFolder;
    m_loadFromExternalSVG = options.m_loadFromExternalSVG;
    m_saveToExternalSVG = options.m_saveToExternalSVG;
    m_loadFromExternalBitmap = options.m_loadFromExternalBitmap;
    m_saveToExternalBitmap = options.m_saveToExternalBitmap;
    m_dynamicallyConvertSVGToBitmap = options.m_dynamicallyConvertSVGToBitmap;
    m_removeBitmapFromDocument = options.m_removeBitmapFromDocument;
    m_bitmapType = options.m_bitmapType;
    m_bitmapQuality = options.m_bitmapQuality;
}

bool wxRichTextDrawingObjectOptions::operator==(const wxRichTextDrawingObjectOptions& options) const
{
    return (
        m_externalImageFolder == options.m_externalImageFolder &&
        m_loadFromExternalSVG == options.m_loadFromExternalSVG &&
        m_saveToExternalSVG == options.m_saveToExternalSVG &&
        m_loadFromExternalBitmap == options.m_loadFromExternalBitmap &&
        m_saveToExternalBitmap == options.m_saveToExternalBitmap &&
        m_dynamicallyConvertSVGToBitmap == options.m_dynamicallyConvertSVGToBitmap &&
        m_removeBitmapFromDocument == options.m_removeBitmapFromDocument &&
        m_bitmapType == options.m_bitmapType &&
        m_bitmapQuality == options.m_bitmapQuality
        );
}

// Use variables from the current project
void wxRichTextDrawingObjectOptions::CopyFromApplication()
{
    if (wxRichTextEditorCustomFunctionality::Get())
    {
        m_externalImageFolder = wxRichTextEditorCustomFunctionality::Get()->GetPropertyString(wxT("ExternalImageFolder"));
        m_loadFromExternalSVG = wxRichTextEditorCustomFunctionality::Get()->GetPropertyBool(wxT("LoadFromExternalSVG"));
        m_saveToExternalSVG = wxRichTextEditorCustomFunctionality::Get()->GetPropertyBool(wxT("SaveToExternalSVG"));
        m_loadFromExternalBitmap = wxRichTextEditorCustomFunctionality::Get()->GetPropertyBool(wxT("LoadFromExternalBitmap"));
        m_saveToExternalBitmap = wxRichTextEditorCustomFunctionality::Get()->GetPropertyBool(wxT("SaveToExternalSVG"));
        m_dynamicallyConvertSVGToBitmap = wxRichTextEditorCustomFunctionality::Get()->GetPropertyBool(wxT("DynamicallyConvertSVGToBitmap"));
        m_removeBitmapFromDocument = wxRichTextEditorCustomFunctionality::Get()->GetPropertyBool(wxT("RemoveBitmapFromDocument"));
        m_bitmapType = wxRichTextEditorCustomFunctionality::Get()->GetPropertyInt(wxT("BitmapType"));
        m_bitmapQuality = wxRichTextEditorCustomFunctionality::Get()->GetPropertyInt(wxT("BitmapQuality"));
    }
}

bool wxRichTextDrawingObjectOptions::HasOnLoadActions() const
{
    return m_loadFromExternalSVG || m_loadFromExternalBitmap ||
           m_saveToExternalSVG || m_saveToExternalBitmap || m_dynamicallyConvertSVGToBitmap;
}

bool wxRichTextDrawingObjectOptions::HasOnSaveActions() const
{
    return m_removeBitmapFromDocument;
}

#endif
    // wxHAVE_RICHTEXT2
