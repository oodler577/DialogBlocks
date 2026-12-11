/////////////////////////////////////////////////////////////////////////////
// Name:        richtextimageobject.cpp
// Purpose:     Image properties implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2010-08-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/arrimpl.cpp"
#include "wx/richtext/richtextstyles.h"

#include "richtextutils/richtextimageobject.h"
#include "richtextutils/richtextimagepropertiesdialog.h"
#include "richtextutils/richtextutils.h"
#ifdef wxHAVE_RICHTEXT2
#include "wx/richtext/richtextsizepage.h"
#include "richtextutils/richtextpicturepage.h"
#include "richtextutils/richtextobjpropertiespage.h"
#include "richtextutils/richtextnotespage.h"
#endif
#include "richtextutils/richtextcontainer.h"
#include "richtextutils/richtextimagefield.h"

#include "datautils/datautils.h"

#include "wx/arrimpl.cpp"

WX_DEFINE_OBJARRAY(wxRichTextImageBlockArray)

IMPLEMENT_CLASS(wxRichTextImageObjectTemplate, wxRichTextSpecialObjectTemplate)

void wxRichTextImageObjectTemplate::Copy(const wxRichTextImageObjectTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextImageObjectTemplate::Init()
{
    //SetBitmap(wxBitmap(indexentry16x16_xpm));

    AddProperty(wxT("LeftPadding"), wxT(""), _("The padding to the left of the image."));
    AddProperty(wxT("RightPadding"), wxT(""), _("The padding to the top of the image."));
    AddProperty(wxT("TopPadding"), wxT(""), _("The padding to the right of the image."));
    AddProperty(wxT("BottomPadding"), wxT(""), _("The padding to the bottom of the image."));
    AddProperty(wxT("Alt"), wxT(""), _("Alternative text for this image."));
    AddProperty(wxT("Width"), wxT(""), _("Optional width for this image, for example 90% or 400px."));
    AddProperty(wxT("Height"), wxT(""), _("Optional height for this image, for example 90% or 400px."));
    AddProperty(wxT("MaxWidth"), wxT(""), _("Optional maximum width for this image, for example 90% or 400px."));
    AddProperty(wxT("MaxHeight"), wxT(""), _("Optional maximum height for this image, for example 90% or 400px."));
    AddProperty(wxT("PreserveOriginalFormat"), wxT("false"), _("Whether to preserve the original image format."));
    AddProperty(wxT("SVG"), wxT(""), _("An alternate vector image."));
    AddProperty(wxT("Id"), wxT(""), _("Image identifier."));
    AddProperty(wxT("Class"), wxT(""), _("Image class."));

    wbProperty* prop = AddProperty(wxT("Alignment"), wxT("none"), _("The alignment, controlling wrapping - left, right or none."));
    wxArrayString choices;
    choices.Add(wxT("none"));
    choices.Add(wxT("left"));
    choices.Add(wxT("right"));
    prop->SetChoices(choices);

    AddProperty(wxT("URL"), wxEmptyString, _("An optional link from this image."));
    AddProperty(wxT("Name"), wxEmptyString, _("An optional unique name for this image."));

    SetName(wxT("image-properties"));
    SetDisplayName(wxTRANSLATE("Image properties"));
    SetDescription(_("Enhanced properties for an image object."));
}

// Insert the special object
bool wxRichTextImageObjectTemplate::InsertSpecialObject(wxRichTextCtrl* ctrl, const wxRichTextRange& sel, wxRichTextSpecialObject& obj)
{
    wxASSERT(obj.IsValid());

    if (!obj.IsValid())
        return false;

    // TODO. We may need to have a virtual function that
    // states whether this object can be inserted at this point,
    // and can test for a specific object, such as an image in this case.
    return false;

    //return InsertImage(ctrl, sel, obj);
}

// Show an editor and apply any changes to the given object, possibly including deletion
// This is only used by non-wxRTC2, since in wxRTC2 we use the format dialog
// with a special image properties page.

bool wxRichTextImageObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    // No, isn't a real 'special' object, actually
    //if (!obj.IsValid())
    //    return false;

    wxRichTextImage* imageObj = wxDynamicCast(richTextObj, wxRichTextImage);
    if (!imageObj)
        return false;

#ifdef wxHAVE_RICHTEXT2
    wxRichTextSizePage::ShowAlignmentControls(true);
    wxRichTextSizePage::ShowPositionControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(false);
    wxRichTextSizePage::ShowMoveObjectControls(false);
    wxRichTextSizePage::EnablePositionAndSizeUnits(true);
    wxRichTextSizePage::EnablePositionAndSizeCheckboxes(true);

    bool success = false;

    bool haveSpecialObject = imageObj->GetAttributes().HasURL() && wxRichTextSpecialObject::IsSpecialObject(imageObj->GetAttributes().GetURL());
    wxString url = wxRichTextSpecialObject::GetActualURL(imageObj->GetAttributes().GetURL());

    wxRichTextImageInfo info;

    // Get standard attributes from the object (new-style attributes)
    wxRichTextImageInfo::PropertiesToInfo(imageObj->GetProperties(), info, imageObj);

    if (haveSpecialObject)
    {
        // Convert old-style properties to standard attributes
        wxRichTextSpecialObject specialObj(imageObj);
        if (specialObj.IsValid())
        {
            wxRichTextImageInfo info2(specialObj);
            info = info2;
            wxRichTextImageInfo::ConvertToStandardAttributes(info, imageObj);
            wxRichTextImageInfo::InfoToProperties(info, imageObj->GetProperties(), imageObj);

            imageObj->ResetImageCache();
            ctrl->Invalidate();
            ctrl->Refresh();
        }
    }

    wxRichTextAttr oldAttributes = imageObj->GetAttributes();

    wxRichTextObjectPropertiesData advancedPropertiesData;
    advancedPropertiesData.SetPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));
    advancedPropertiesData.CopyFromObject(imageObj);

    wxRichTextObjectPropertiesPage::ShowBoldHeaders(true);

    // Show special editor, and also convert between old-style and new-style image/size properties
    wxRichTextFormattingDialog dialog(wxRICHTEXT_FORMAT_NOTES|wxRICHTEXT_FORMAT_OBJECT_PROPERTIES|wxRICHTEXT_FORMAT_PICTURE|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS|wxRICHTEXT_FORMAT_BORDERS|wxRICHTEXT_FORMAT_BACKGROUND,
        wxGetTopLevelParent(ctrl), _("Picture Properties"));
    wxRichTextCustomColours customColours(& dialog);
    dialog.SetObject(imageObj);

    wxRichTextNotesHelper notesHelper(& dialog);
    notesHelper.GetNotesFromObject(imageObj);
    notesHelper.SetNotesInDialog();

    wxRichTextPicturePage* picturePage = wxDynamicCast(dialog.FindPage(CLASSINFO(wxRichTextPicturePage)), wxRichTextPicturePage);
    if (picturePage)
    {
        picturePage->SetRichTextCtrl(ctrl);
        picturePage->SetInfo(info);
        picturePage->PopulateBoxStyles(ctrl->GetStyleSheet(), oldAttributes.GetTextBoxAttr().GetBoxStyleName());
    }

    wxRichTextObjectPropertiesPage* advancedPropertiesPage = wxDynamicCast(dialog.FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (advancedPropertiesPage)
    {
        advancedPropertiesPage->SetProperties(imageObj->GetProperties());
        advancedPropertiesPage->SetData(advancedPropertiesData);
        advancedPropertiesPage->SetReadOnly(!ctrl->IsEditable());
    }

    if (picturePage)
    {
        // Do after advanced properties page has been initialized
        picturePage->InitializeDecorative();
    }

    dialog.SetAttributes(imageObj->GetAttributes());
    if (dialog.ShowModal() == wxID_OK)
    {
        notesHelper.GetNotesFromDialog();

        if (picturePage)
            imageObj = picturePage->GetImageObject();

        bool createdAutoStyle = false;

        // First modify the dialog's m_attributes by finding or creating
        // a new box style, if necessary. Then ApplyStyle will pass the new name
        // to the object
        wxRichTextAttr attr = dialog.GetAttributes();
        if (RichTextUtilities::ProcessBoxStyleNameandAttributeChanges(oldAttributes, attr, ctrl->GetStyleSheet()))
            createdAutoStyle = true;
        dialog.SetAttributes(attr);

        ctrl->BeginBatchUndo(_("Change Image Properties"));

        // By passing wxRICHTEXT_SETSTYLE_RESET, indeterminate attributes set by the user will be set as
        // indeterminate in the object.
        dialog.ApplyStyle(ctrl, wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_RESET|wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY);

        // Remove the special object URL if we have it, since we are now
        // using new-style properties.
        if (imageObj && picturePage)
        {
            if (haveSpecialObject)
            {
                imageObj->GetAttributes().SetURL(url);
                if (url.IsEmpty())
                {
                    imageObj->GetAttributes().SetFlags(imageObj->GetAttributes().GetFlags() & ~wxTEXT_ATTR_URL);
                }
            }

            // Apply properties changed in the picture and/or advanced properties tab
			if (picturePage->m_imageWasEdited ||
                (! (info == picturePage->GetInfo())) ||
                (advancedPropertiesPage && !(advancedPropertiesData == advancedPropertiesPage->GetData())) ||
                notesHelper.IsChanged(imageObj))
            {
                wxRichTextImage* newImageObj = (wxRichTextImage*) imageObj->Clone();

				// If we replaced the image, we should restore it in the original image so it's undoable.
				if (picturePage->m_imageWasEdited && picturePage->m_imageBlocks.GetCount() > 0)
				{
					imageObj->GetImageBlock() = picturePage->m_imageBlocks[0];
					imageObj->ResetImageCache();
				}

                wxRichTextImageInfo::InfoToProperties(picturePage->GetInfo(), newImageObj->GetProperties(), newImageObj);

                // These will override the old advanced properties we copied above.
                if (advancedPropertiesPage)
                    advancedPropertiesPage->GetData().CopyToObject(newImageObj);

                notesHelper.SetNotesInObject(newImageObj);

                wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Image Properties"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), imageObj->GetParentContainer(), ctrl);
                action->SetOldAndNewObjects(imageObj, newImageObj);
                action->SetPosition(imageObj->GetRange().GetStart());
                action->SetRange(imageObj->GetRange());
                ctrl->GetBuffer().SubmitAction(action);

                imageObj = newImageObj;
            }
        }

        // May have changed a size dimension, for example
        if (!(oldAttributes.GetTextBoxAttr() == dialog.GetAttributes().GetTextBoxAttr()))
        {
            imageObj->ResetImageCache();
            ctrl->Invalidate();
            ctrl->Refresh();
        }

        ctrl->EndBatchUndo();

        if (createdAutoStyle)
        {
            // Must notify of style changes in the rich text control style sheet
            wxBusyCursor busyCursor;
            RichTextUtilities::NotifyStyleSheetChanged(ctrl);
        }

        success = true;
    }
    else
	{
		// If we replaced the image, we should restore it if we cancelled the dialog.
		if (picturePage->m_imageWasEdited && picturePage->m_imageBlocks.GetCount() > 0)
		{
			imageObj->GetImageBlock() = picturePage->m_imageBlocks[0];
			imageObj->ResetImageCache();

			ctrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
            ctrl->SendTextUpdatedEvent();
            ctrl->Refresh();
            ctrl->Update();
		}

		success = false;
	}

    wxRichTextSizePage::ShowAlignmentControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(true);

    return success;
#else
    wxRichTextImageInfo imageInfo(obj);

    wxRichTextImagePropertiesDialog dialog(wxGetTopLevelParent(ctrl));
    dialog.SetInfo(imageInfo);
    dialog.SetRichTextCtrl(ctrl);
    dialog.SetImageObject(imageObj);

    if (dialog.ShowModal() == wxID_OK && (!ctrl || ctrl->IsEditable()))
    {
        wxRichTextSpecialObject obj2(obj);
        dialog.GetInfo().CopyTo(obj2);

        // Should already have been done in the calling function
#if 0
        if (!url.IsEmpty() && !wxRichTextSpecialObject::IsSpecialObject(url))
            obj.SetProperty(wxT("URL"), url);
#endif

        {
#ifdef wxHAVE_RICHTEXT2
            wxRichTextProperties properties;
            obj2.TransferTo(properties);
            ctrl->SetProperties(sel, properties, wxRICHTEXT_SETPROPERTIES_CHARACTERS_ONLY|wxRICHTEXT_SETPROPERTIES_WITH_UNDO);
            // TODO: reset old-style URL properties
#else
            wxString url2 = obj2.CreateURL();
            if (url2.IsEmpty())
                return false;
            
            // Assume that the range is correct
            wxRichTextAttr attr;
            attr.SetURL(url2);
            
            ctrl->SetStyleEx(sel, attr);
#endif
            return true;
        }
    }
    else
        return false;

    return true;
#endif
    // wxHAVE_RICHTEXT2
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextImageObjectTemplate::GetParseBehaviour(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) const
{
    // For an image, there is no bracketed text following the object.
    return Parse_NoBracketedContent;
}

// Generate HTML at the start of the object
wxString wxRichTextImageObjectTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextHTMLAdvHandler* WXUNUSED(htmlHandler)) const
{
    return wxEmptyString;
}

/// Generate HTML at the end of the object
wxString wxRichTextImageObjectTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

/// Generate ODT at the start of the object
wxString wxRichTextImageObjectTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextODTHandler* WXUNUSED(odtHandler)) const
{
    return wxEmptyString;
}

/// Generate ODT at the end of the object
wxString wxRichTextImageObjectTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

IMPLEMENT_CLASS(wxRichTextImageInfo, wxObject)

wxRichTextImageInfo::wxRichTextImageInfo(const wxRichTextSpecialObject& obj)
{
    CopyFrom(obj);
}

wxRichTextImageInfo::wxRichTextImageInfo(wxRichTextImage* image)
{
#ifdef wxHAVE_RICHTEXT2
    PropertiesToInfo(image->GetProperties(), image);
#else
    wxRichTextSpecialObject obj(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates(), image);
    CopyFrom(obj);
#endif
}

void wxRichTextImageInfo::CopyFrom(const wxRichTextSpecialObject& obj)
{
    m_leftPadding = obj.GetProperty(wxT("LeftPadding"));
    m_rightPadding = obj.GetProperty(wxT("RightPadding"));
    m_topPadding = obj.GetProperty(wxT("TopPadding"));
    m_bottomPadding = obj.GetProperty(wxT("BottomPadding"));
    m_altText = obj.GetProperty(wxT("Alt"));
    m_title = obj.GetProperty(wxT("Title"));
    m_alignment = obj.GetProperty(wxT("Alignment"));
    m_url = obj.GetProperty(wxT("URL"));
    m_width = obj.GetProperty(wxT("Width"));
    m_height = obj.GetProperty(wxT("Height"));
    m_maxWidth = obj.GetProperty(wxT("MaxWidth"));
    m_maxHeight = obj.GetProperty(wxT("MaxHeight"));
    m_name = obj.GetProperty(wxT("Name"));
    m_preserveOriginalFormat = (obj.GetProperty(wxT("PreserveOriginalFormat")) == wxT("true"));        
    m_svg = obj.GetProperty(wxT("SVG"));
    m_id = obj.GetProperty(wxT("Id"));
    m_class = obj.GetProperty(wxT("Class"));
}

void wxRichTextImageInfo::CopyTo(wxRichTextSpecialObject& obj) const
{
    obj.SetProperty(wxT("LeftPadding"), m_leftPadding);
    obj.SetProperty(wxT("RightPadding"), m_rightPadding);
    obj.SetProperty(wxT("TopPadding"), m_topPadding);
    obj.SetProperty(wxT("BottomPadding"), m_bottomPadding);

    obj.SetProperty(wxT("Alt"), m_altText);
    obj.SetProperty(wxT("Title"), m_title);

    obj.SetProperty(wxT("Alignment"), m_alignment);
    obj.SetProperty(wxT("URL"), m_url);
    obj.SetProperty(wxT("Id"), m_id);

    obj.SetProperty(wxT("Width"), m_width);
    obj.SetProperty(wxT("Height"), m_height);

    obj.SetProperty(wxT("MaxWidth"), m_maxWidth);
    obj.SetProperty(wxT("MaxHeight"), m_maxHeight);

    obj.SetProperty(wxT("PreserveOriginalFormat"), m_preserveOriginalFormat ? wxT("true") : wxT("false"));

    obj.SetProperty(wxT("Name"), m_name);
    obj.SetProperty(wxT("SVG"), m_svg);
    obj.SetProperty(wxT("Class"), m_class);
}

// Copy info to the image object, translating from strings if necessary
void wxRichTextImageInfo::CopyTo(wxRichTextImage* image) const
{
    wxRichTextSpecialObject obj(image, wxT("image-properties"));

#ifdef wxHAVE_RICHTEXT2
    InfoToProperties(image->GetProperties(), image);

    // Size, padding and so on
    wxRichTextImageInfo::ConvertToStandardAttributes(*this, image->GetAttributes());
#else
    CopyTo(obj);
#endif

    obj.Apply(image);
}

void wxRichTextImageInfo::Copy(const wxRichTextImageInfo& info)
{
    m_leftPadding = info.m_leftPadding;
    m_rightPadding = info.m_rightPadding;
    m_topPadding = info.m_topPadding;
    m_bottomPadding = info.m_bottomPadding;

    m_altText = info.m_altText;
    m_title = info.m_title;
    m_url = info.m_url;
    m_id = info.m_id;
    m_alignment = info.m_alignment;

    m_width = info.m_width;
    m_height = info.m_height;
    m_maxWidth = info.m_maxWidth;
    m_maxHeight = info.m_maxHeight;

    m_x = info.m_x;
    m_y = info.m_y;
    m_anchor = info.m_anchor;

    m_name = info.m_name;
    m_class = info.m_class;
    m_svg = info.m_svg;
    m_mathML = info.m_mathML; // limited to wxRichTextImageInfo only

    m_preserveOriginalFormat = info.m_preserveOriginalFormat;

#ifdef wxHAVE_RICHTEXT2
    m_properties = info.m_properties;
#endif

    m_originalPixelSize = info.m_originalPixelSize;
}

bool wxRichTextImageInfo::Eq(const wxRichTextImageInfo& info) const
{
    return (
    m_leftPadding == info.m_leftPadding &&
    m_rightPadding == info.m_rightPadding &&
    m_topPadding == info.m_topPadding &&
    m_bottomPadding == info.m_bottomPadding &&

    m_altText == info.m_altText &&
    m_title == info.m_title &&
    m_url == info.m_url &&
    m_alignment == info.m_alignment &&

    m_width == info.m_width &&
    m_height == info.m_height &&
    m_maxWidth == info.m_maxWidth &&
    m_maxHeight == info.m_maxHeight &&

    m_x == info.m_x &&
    m_y == info.m_y &&
    m_anchor == info.m_anchor &&

    m_name == info.m_name &&
    m_svg == info.m_svg &&
    m_mathML == info.m_mathML &&
    m_id == info.m_id &&
    m_class == info.m_class &&

    m_preserveOriginalFormat == info.m_preserveOriginalFormat

#ifdef wxHAVE_RICHTEXT2
    && m_properties == info.m_properties
#endif
    && m_originalPixelSize == info.m_originalPixelSize
    );
}

void wxRichTextImageInfo::Init()
{
    m_leftPadding = wxEmptyString;
    m_rightPadding = wxEmptyString;
    m_topPadding = wxEmptyString;
    m_bottomPadding = wxEmptyString;

    m_alignment = wxT("none");

    m_width = wxEmptyString;
    m_height = wxEmptyString;
    m_maxWidth = wxEmptyString;
    m_maxHeight = wxEmptyString;

    m_svg = wxEmptyString;
    m_id = wxEmptyString;
    m_class = wxEmptyString;

    m_preserveOriginalFormat = false;

    m_originalPixelSize = wxDefaultSize;
}

wxRichTextImageInfo::DimensionType wxRichTextImageInfo::ConvertStringToDimension(const wxString& str, int& value)
{
    if (str.IsEmpty())
        return Dimension_None;

    float f = (float) DataUtilities::LocaleIndependentStringToDouble(str);
    if (str.Lower().Find(wxT("mm")) != wxNOT_FOUND)
    {
        value = (int) (f * 10);
        return Dimension_TenthsMM;
    }
    else if (str.Lower().Find(wxT("cm")) != wxNOT_FOUND)
    {
        value = (int) (f * 100);
        return Dimension_TenthsMM;
    }
    else if (str.Lower().Find(wxT("in")) != wxNOT_FOUND)
    {
        value = (int) (f * 254);
        return Dimension_TenthsMM;
    }
    else if (str.Lower().Find(wxT("%")) != wxNOT_FOUND)
    {
        value = (int) f;
        return Dimension_Percentage;
    }
    else
    {
        // Assume pixels
        value = (int) f;
        return Dimension_Pixels;
    }
}

#ifdef wxHAVE_RICHTEXT2

// Has old-style dimensions
bool wxRichTextImageInfo::HasOldDimensions() const
{
    return (!m_leftPadding.IsEmpty() || !m_rightPadding.IsEmpty() || !m_topPadding.IsEmpty() || !m_bottomPadding.IsEmpty() ||
        !m_width.IsEmpty() || !m_height.IsEmpty() || !m_maxWidth.IsEmpty() || !m_maxHeight.IsEmpty());
}

// Blank out old-style dimensions
void wxRichTextImageInfo::EmptyOldDimensions()
{
    m_leftPadding = wxEmptyString;
    m_rightPadding = wxEmptyString;
    m_topPadding = wxEmptyString;
    m_bottomPadding = wxEmptyString;
    m_alignment = wxEmptyString;
    m_width = wxEmptyString;
    m_height = wxEmptyString;
    m_maxWidth = wxEmptyString;
    m_maxHeight = wxEmptyString;
}

// Convert a dimension from a string
bool wxRichTextImageInfo::ConvertDimension(const wxString& str, wxTextAttrDimension& dim)
{
    if (str.IsEmpty())
        return false;

    float f = (float) DataUtilities::LocaleIndependentStringToDouble(str);
    if (str.Lower().Find(wxT("mm")) != wxNOT_FOUND)
    {
        dim.SetValue((int) (f * 10), wxTEXT_ATTR_UNITS_TENTHS_MM);
    }
    else if (str.Lower().Find(wxT("cm")) != wxNOT_FOUND)
    {
        dim.SetValue((int) (f * 100), wxTEXT_ATTR_UNITS_TENTHS_MM);
    }
    else if (str.Lower().Find(wxT("in")) != wxNOT_FOUND)
    {
        dim.SetValue((int) (f * 254), wxTEXT_ATTR_UNITS_TENTHS_MM);
    }
    else if (str.Lower().Find(wxT("%")) != wxNOT_FOUND)
    {
        dim.SetValue((int) f, wxTEXT_ATTR_UNITS_PERCENTAGE);
    }
    else
    {
        // Assume pixels
        dim.SetValue((int) f, wxTEXT_ATTR_UNITS_PIXELS);
    }

    return true;
}

// Convert standard attributes from info-form, for translating old-style
// attributes such as dimensions to wxRTC2 attributes, which we do as a one-off
bool wxRichTextImageInfo::ConvertToStandardAttributes(const wxRichTextImageInfo& info, wxRichTextObject* obj)
{
    return ConvertToStandardAttributes(info, obj->GetAttributes());
}

bool wxRichTextImageInfo::ConvertToStandardAttributes(const wxRichTextImageInfo& info, wxRichTextAttr& attr)
{
    if (!info.m_leftPadding.IsEmpty())
        ConvertDimension(info.m_leftPadding, attr.GetTextBoxAttr().GetLeftPadding());
    if (!info.m_rightPadding.IsEmpty())
        ConvertDimension(info.m_rightPadding, attr.GetTextBoxAttr().GetRightPadding());
    if (!info.m_topPadding.IsEmpty())
        ConvertDimension(info.m_topPadding, attr.GetTextBoxAttr().GetTopPadding());
    if (!info.m_bottomPadding.IsEmpty())
        ConvertDimension(info.m_bottomPadding, attr.GetTextBoxAttr().GetBottomPadding());

    if (!info.m_width.IsEmpty())
        ConvertDimension(info.m_width, attr.GetTextBoxAttr().GetWidth());
    if (!info.m_height.IsEmpty())
        ConvertDimension(info.m_height, attr.GetTextBoxAttr().GetHeight());

    if (!info.m_maxWidth.IsEmpty())
        ConvertDimension(info.m_maxWidth, attr.GetTextBoxAttr().GetMaxSize().GetWidth());
    if (!info.m_maxHeight.IsEmpty())
        ConvertDimension(info.m_maxHeight, attr.GetTextBoxAttr().GetMaxSize().GetHeight());

    if (info.GetAlignment().Lower() == wxT("left"))
        attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_LEFT);
    else if (info.GetAlignment().Lower() == wxT("right"))
        attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_RIGHT);

    return true;
}

// TODO: we also need to convert old properties such as max size into properties.
// But we don't want to keep doing this, i.e. translating m_maxWidth etc. into
// object properties. So for these, if empty, don't do anything with them.

// Convert info to properties
bool wxRichTextImageInfo::InfoToProperties(const wxRichTextImageInfo& info, wxRichTextProperties& properties, wxRichTextObject* obj)
{
#if 0
    if (obj)
    {
        obj->SetId(info.m_id);
        properties.Remove(wxT("Id"));
    }
    else
#endif

    // There is the danger of properties that have been removed from the info object
    // leaving original properties unchanged in the object. But this kind of property
    // editing is done separately from the image info object so probably better
    // to play it safe and avoid accidentally removing all properties due to empty m_properties.
    properties.MergeProperties(info.GetProperties());

    properties.SetProperty(wxT("Id"), info.m_id);
    properties.SetProperty(wxT("Name"), info.m_name);
    properties.SetProperty(wxT("Alt"), info.m_altText);
    properties.SetProperty(wxT("Title"), info.m_title);
    properties.SetProperty(wxT("PreserveOriginalFormat"), info.m_preserveOriginalFormat);
    properties.SetProperty(wxT("SVG"), info.m_svg);
    properties.SetProperty(wxT("Class"), info.m_class);

    // URL? Set when initially converting to new-style properties
    //properties.SetProperty(wxT("URL"), info.m_url);

    return true;
}

// Convert info to properties
bool wxRichTextImageInfo::InfoToProperties(wxRichTextProperties& properties, wxRichTextObject* obj) const
{
    return wxRichTextImageInfo::InfoToProperties(*this, properties, obj);
}

// Convert properties to info. Take from object's URL if old-style properties still exist
bool wxRichTextImageInfo::PropertiesToInfo(const wxRichTextProperties& properties, wxRichTextImageInfo& info, wxRichTextObject* obj)
{
    info.m_properties = properties;

    if (properties.HasProperty(wxT("Id")))
        info.m_id = properties.GetPropertyString(wxT("Id"));
    else
        info.m_id = wxEmptyString;

    if (properties.HasProperty(wxT("Name")))
        info.m_name = properties.GetPropertyString(wxT("Name"));
    if (properties.HasProperty(wxT("Class")))
        info.m_class = properties.GetPropertyString(wxT("Class"));
    if (properties.HasProperty(wxT("Alt")))
        info.m_altText = properties.GetPropertyString(wxT("Alt"));
    if (properties.HasProperty(wxT("Title")))
        info.m_title = properties.GetPropertyString(wxT("Title"));
    if (properties.HasProperty(wxT("PreserveOriginalFormat")))
        info.m_preserveOriginalFormat = properties.GetPropertyBool(wxT("PreserveOriginalFormat"));
    if (properties.HasProperty(wxT("SVG")))
        info.m_svg = properties.GetPropertyString(wxT("SVG"));
    
    if (obj)
        info.m_url = wxRichTextSpecialObject::GetActualURL(obj);

#ifdef wxHAVE_RICHTEXT2
    wxRichTextImage* imageObj = wxDynamicCast(obj, wxRichTextImage);
    if (imageObj)
        info.m_originalPixelSize = imageObj->GetOriginalImageSize();
    else
    {
        wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
        if (imageField)
            info.m_originalPixelSize = imageField->GetOriginalImageSize();
    }
#endif

    return true;
}

// Convert properties to info. Take from object's URL if old-style properties still exist
bool wxRichTextImageInfo::PropertiesToInfo(const wxRichTextProperties& properties, wxRichTextObject* obj)
{
    return wxRichTextImageInfo::PropertiesToInfo(properties, * this, obj);
}

#endif
