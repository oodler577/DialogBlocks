/////////////////////////////////////////////////////////////////////////////
// Name:        richtextmediaobject.cpp
// Purpose:     Media properties implementation for wxRTC.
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
#include "wx/wfstream.h"
#include "wx/txtstrm.h"
#include "wx/sstream.h"
#include "wx/tokenzr.h"

#include "richtextutils/richtextmediaobject.h"
#include "richtextutils/richtextmediapropertiesdialog.h"
#ifdef wxHAVE_RICHTEXT2
#include "wx/richtext/richtextformatdlg.h"
#include "wx/richtext/richtextsizepage.h"
#include "richtextutils/richtextmediapropertiespage.h"
#include "richtextutils/richtextobjpropertiespage.h"
#include "richtextutils/richtextcontainer.h"
#include "richtextutils/richtextnotespage.h"
#endif
#include "richtextutils/richtexthtml_adv.h"
#include "richtextutils/richtextutils.h"
#include "datautils/datautils.h"
#include "fileutils/fileutils.h"
#include "commandeditor/mimetypedb.h"
#include "richtextutils/bitmaps/mediaicon16x16.xpm"

IMPLEMENT_CLASS(wxRichTextMediaObjectTemplate, wxRichTextSpecialObjectTemplate)

bool wxRichTextMediaObjectTemplate::sm_enableMediaObjects = true;

void wxRichTextMediaObjectTemplate::Copy(const wxRichTextMediaObjectTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextMediaObjectTemplate::Init()
{
    SetBitmap(wxBitmap(mediaicon16x16_xpm));

    AddProperty(wxT("MediaKind"), wxT("Video"), _("The media object kind - video, audio or image."));
    AddProperty(wxT("MediaType"), wxT(""), wxEmptyString);
    AddProperty(wxT("FileName"), wxT(""), _("The media object file name."));
    AddProperty(wxT("PosterFileName"), wxT(""), _("The optional media object poster file name."));
    AddProperty(wxT("ShowControls"), wxT("yes"), _("Whether to show controls."));
    AddProperty(wxT("Title"), wxT(""), _("The media object title."));
    AddProperty(wxT("Alt"), wxT(""), _("Fallback text."));
    AddProperty(wxT("Width"), wxT(""), _("Optional width for this media object, for example 90% or 400px."));
    AddProperty(wxT("Height"), wxT(""), _("Optional height for this media object, for example 90% or 400px."));
    AddProperty(wxT("Tracks"), wxT(""), wxEmptyString);

    AddProperty(wxT("URL"), wxEmptyString, _("An optional link from this media object."));

#ifdef wxHAVE_RICHTEXT2
    AddProperty(wxT("Attributes"), wxEmptyString, wxEmptyString);
#endif

    SetName(wxT("media-object"));
    SetDisplayName(wxTRANSLATE("Media object"));
    SetDescription(_("A media object - audio, video or image."));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), _("media"), GetBitmap());
#endif
}

#ifdef wxHAVE_RICHTEXT2
// wxRTC2 implementation
bool wxRichTextMediaObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!obj.IsValid())
        return false;

    wxRichTextField* mediaObj = wxDynamicCast(richTextObj, wxRichTextField);
    if (!mediaObj)
        return false;

    wxRichTextMediaInfo mediaInfoIn(obj), mediaInfoOut;
    wxRichTextObjectPropertiesData advancedPropertiesIn, advancedPropertiesOut;
    advancedPropertiesIn.SetPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));
    advancedPropertiesIn.CopyFromObject(richTextObj);

    wxRichTextProperties extraPropertiesIn, extraPropertiesOut;

    // Transfer notes from object to extraPropertiesIn
    wxRichTextNotesHelper notesHelper;
    notesHelper.GetNotesFromObject(richTextObj);
    notesHelper.SetNotesInObject(extraPropertiesIn);

    wxRichTextFormattingDialog dialog;
    wxRichTextCustomColours customColours(& dialog);

    dialog.SetAttributes(mediaInfoIn.GetAttributes()); // Attributes converted from a string property

    if (DoShowEditor(ctrl, richTextObj, mediaInfoIn, advancedPropertiesIn, extraPropertiesIn,
        mediaInfoOut, advancedPropertiesOut, extraPropertiesOut, dialog))
    {
        // Get notes from extraPropertiesOut
        wxRichTextNotesHelper notesHelper;
        notesHelper.GetNotesFromObject(extraPropertiesOut);

        // Remove the special object URL if we have it, since we are now
        // using new-style properties.
        if (wxRichTextSpecialObject::IsSpecialObject(mediaObj->GetAttributes().GetURL()))
        {
            wxString url = wxRichTextSpecialObject::GetActualURL(mediaObj->GetAttributes().GetURL());
            mediaObj->GetAttributes().SetURL(url);
            if (url.IsEmpty())
            {
                mediaObj->GetAttributes().SetFlags(mediaObj->GetAttributes().GetFlags() & ~wxTEXT_ATTR_URL);
            }
        }

        // Apply properties changed in the media tab
        if ((! (mediaInfoIn == mediaInfoOut) ) ||
            (!(advancedPropertiesIn == advancedPropertiesOut)) ||
            (!(extraPropertiesIn == extraPropertiesOut)))
        {
            wxRichTextField* newMediaObj = (wxRichTextField*) mediaObj->Clone();

            if (!(advancedPropertiesIn == advancedPropertiesOut))
                advancedPropertiesOut.CopyToObject(newMediaObj);

            if (! (mediaInfoIn == mediaInfoOut))
                wxRichTextMediaInfo::InfoToProperties(mediaInfoOut, newMediaObj->GetProperties(), newMediaObj);

            notesHelper.SetNotesInObject(newMediaObj->GetProperties());

            wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Media Object Properties"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), mediaObj->GetParentContainer(), ctrl);
            action->SetOldAndNewObjects(mediaObj, newMediaObj);
            action->SetPosition(mediaObj->GetRange().GetStart());
            action->SetRange(mediaObj->GetRange());
            ctrl->GetBuffer().SubmitAction(action);
        }

        return true;
    }
    else
        return false;
}

bool wxRichTextMediaObjectTemplate::DoShowEditor(wxRichTextCtrl* ctrl, wxRichTextObject* richTextObj,
    wxRichTextMediaInfo& mediaInfoIn, wxRichTextObjectPropertiesData& advancedPropertiesIn, wxRichTextProperties& extraPropertiesIn,
    wxRichTextMediaInfo& mediaInfoOut, wxRichTextObjectPropertiesData& advancedPropertiesOut, wxRichTextProperties& extraPropertiesOut,
    wxRichTextFormattingDialog& dialog)
{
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
    dialog.Create(wxRICHTEXT_FORMAT_NOTES|wxRICHTEXT_FORMAT_OBJECT_PROPERTIES|wxRICHTEXT_FORMAT_MEDIA|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS|wxRICHTEXT_FORMAT_BORDERS|wxRICHTEXT_FORMAT_BACKGROUND,
        wxGetTopLevelParent(ctrl), _("Media Object Properties"));
    dialog.SetObject(richTextObj);

    // Transfer notes from extraPropertiesIn to dialog
    wxRichTextNotesHelper notesHelper(& dialog);
    notesHelper.GetNotesFromObject(extraPropertiesIn);
    notesHelper.SetNotesInDialog();

    wxRichTextMediaPropertiesPage* mediaPage = wxDynamicCast(dialog.FindPage(CLASSINFO(wxRichTextMediaPropertiesPage)), wxRichTextMediaPropertiesPage);
    if (mediaPage)
    {
        mediaPage->SetInfo(mediaInfoIn);
        mediaPage->SetTemplates(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates());
        // For formatting dialog generally?
        if (ctrl)
            mediaPage->SetReadOnly(!ctrl->IsEditable());
    }

    wxRichTextObjectPropertiesPage* advancedPage = wxDynamicCast(dialog.FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (advancedPage && mediaPage)
    {
        if (richTextObj)
            advancedPage->SetProperties(richTextObj->GetProperties());
        advancedPage->SetData(advancedPropertiesIn);
        if (ctrl)
            advancedPage->SetReadOnly(!ctrl->IsEditable());
    }

    // No, we want to use attributes in mediaInfoIn
    //if (richTextObj)
    //    dialog.SetAttributes(richTextObj->GetAttributes());

    bool ok = (dialog.ShowModal() == wxID_OK);

    wxRichTextSizePage::ShowAlignmentControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(true);

    if (ok)
    {
        // Transfer notes from dialog to extraPropertiesOut
        notesHelper.GetNotesFromDialog();
        notesHelper.SetNotesInObject(extraPropertiesOut);

        if (mediaPage)
        {
            mediaInfoOut = mediaPage->GetInfo();
            mediaInfoOut.SetAttributes(dialog.GetAttributes());
        }

        if (advancedPage)
            advancedPropertiesOut = advancedPage->GetData();

        success = true;
    }
    else
        success = false;

    return success;
}

#else

// Non-wxRTC2 implementation
// Show an editor and apply any changes to the given object, possibly including deletion

bool wxRichTextMediaObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!obj.IsValid())
        return false;

    wxRichTextMediaInfo imageInfo(obj);

    wxRichTextMediaPropertiesDialog dialog(wxGetTopLevelParent(ctrl));
    if (ctrl)
        dialog.SetReadOnly(!ctrl->IsEditable());
    dialog.SetInfo(imageInfo);

    if (dialog.ShowModal() == wxID_OK && (!ctrl || ctrl->IsEditable()))
    {
        wxRichTextSpecialObject obj2(obj);
        dialog.GetInfo().CopyTo(obj2);

        // Already done in wxRichTextSpecialObjectTemplate::ShowEditor
#if 0
        if (!url.IsEmpty() && !wxRichTextSpecialObject::IsSpecialObject(url))
            obj.SetProperty(wxT("URL"), url);
#endif

        {
#ifdef wxHAVE_RICHTEXT2
            wxRichTextProperties properties;
            obj2.TransferTo(properties);
            ctrl->SetProperties(sel, properties, wxRICHTEXT_SETPROPERTIES_CHARACTERS_ONLY|wxRICHTEXT_SETPROPERTIES_WITH_UNDO);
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
}

#endif

// Prompt for a new media object
bool wxRichTextMediaObjectTemplate::PromptForNewMediaObject(wxRichTextCtrl* ctrl)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextField dummyObj;

    wxRichTextMediaInfo mediaInfoIn, mediaInfoOut;
    wxRichTextObjectPropertiesData advancedPropertiesIn, advancedPropertiesOut;
    advancedPropertiesIn.SetPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));
    advancedPropertiesIn.CopyFromObject(& dummyObj);

    wxRichTextProperties extraPropertiesIn, extraPropertiesOut;
    wxRichTextNotesHelper notesHelper;

    wxRichTextFormattingDialog dialog;
    wxRichTextCustomColours customColours(& dialog);

    if (DoShowEditor(ctrl, & dummyObj, mediaInfoIn, advancedPropertiesIn, extraPropertiesIn,
            mediaInfoOut, advancedPropertiesOut, extraPropertiesOut, dialog))
    {
        // Get notes from extraPropertiesOut
        wxRichTextNotesHelper notesHelper;
        notesHelper.GetNotesFromObject(extraPropertiesOut);

        advancedPropertiesOut.CopyToProperties(mediaInfoOut.GetProperties());

        // Set or remove the Notes property
        notesHelper.SetNotesInObject(mediaInfoOut.GetProperties());
        
        wxRichTextSpecialObject obj(this);

        // Must be in this order, or image info will override advanced properties
        mediaInfoOut.CopyTo(obj);
        obj.CopyFrom(mediaInfoOut.GetProperties());

        wxRichTextRange range(ctrl->GetInsertionPoint(), ctrl->GetInsertionPoint());
        InsertSpecialObject(ctrl, range, obj);
    }

#else
    wxRichTextMediaInfo info;

    wxRichTextMediaPropertiesDialog dialog(wxGetTopLevelParent(ctrl));
    dialog.SetInfo(info);
    dialog.SetTemplates(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates());
    dialog.SetReadOnly(!ctrl->IsEditable());

    int ans = dialog.ShowModal();
    if (ans == wxID_OK)
    {
        info = dialog.GetInfo();
        wxRichTextSpecialObject obj(this);
        info.CopyTo(obj);
        wxRichTextRange range(ctrl->GetInsertionPoint(), ctrl->GetInsertionPoint());
        InsertSpecialObject(ctrl, range, obj);
    }
#endif

    return true;
}

#if wxUSE_RICHTEXT_FIELDS
void wxRichTextMediaObjectTemplate::UpdateFieldLabels(wxRichTextSpecialObject& obj)
{
    wxString kind = obj.GetProperty(wxT("MediaKind")).Lower();
    obj.SetProperty(wxT("FieldObjectNameOverride"), kind);
    obj.SetProperty(wxT("FieldValueLabel"), wxFileNameFromPath(obj.GetProperty(wxT("FileName"))));
}
#endif

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextMediaObjectTemplate::GetParseBehaviour(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) const
{
    // For an image, there is no bracketed text following the object.
    return Parse_NoBracketedContent|Parse_IgnoreObject;
}

// Generate HTML at the start of the object
wxString wxRichTextMediaObjectTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextHTMLAdvHandler* htmlHandler) const
{
    wxString str;
    if (!GetMediaObjectsEnabled())
        return str;

    wxRichTextMediaInfo info(obj);

    if (info.GetMediaKind().Lower() != wxT("audio") && info.GetMediaKind().Lower() != wxT("video") && info.GetMediaKind().Lower() != wxT("image"))
        return str;

    wxString tag;
    if (info.GetMediaKind().Lower() == wxT("audio"))
        tag = wxT("audio");
    else if (info.GetMediaKind().Lower() == wxT("video"))
        tag = wxT("video");
    else if (info.GetMediaKind().Lower() == wxT("image"))
    {
        tag = wxT("img");
    }

    wxArrayString filenames = DataUtilities::StringToArray(info.m_filename, wxT("|"));
    wxArrayString mediaTypes = DataUtilities::StringToArray(info.m_mediaType, wxT("|"));

    wxString cssStyle;
    
    str << wxT("<") << tag;

    if ((filenames.GetCount() == 1) || (tag == wxT("image")))
        str << wxT(" src=\"") << info.GetFilename() << wxT("\"");

#ifdef wxHAVE_RICHTEXT2
    if (info.HasOldDimensions())
    {
        info.ConvertToStandardAttributes(info, info.m_attr);
    }

    wxString attrStr;
    wxString widthStr, heightStr;

    {
        wxStringOutputStream cssStream(& attrStr);
        wxTextOutputStream cssTextStream(cssStream);
        wxRichTextHTMLOptimizations optimizations;
        optimizations.m_widthIncludesPadding = false;

        htmlHandler->WriteCSSBoxAttributes(optimizations, NULL, cssTextStream, info.m_attr, wxEmptyString, 0, wxT(" "), true);
    }

    // Find the width for writing as an element attribute
    if (info.m_attr.GetTextBoxAttr().GetWidth().IsValid() /* && htmlHandler->HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) */ &&
        info.m_attr.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
    {
#if 0
        wxRichTextAttr widthAttr;
        widthAttr.GetTextBoxAttr().GetWidth() = info.m_attr.GetTextBoxAttr().GetWidth();
        widthStr = htmlHandler->GetBoxCSS(widthAttr, true);
        widthStr = widthStr.AfterFirst(wxT(':'));
        widthStr.Replace(wxT("px"), wxEmptyString);
        widthStr.Trim(true); widthStr.Trim(false);
        widthStr.Replace(wxT(";"), wxEmptyString);
        if (!widthStr.IsEmpty())
#endif
        {
            str << wxT(" width=\"") << wxString::Format(wxT("%d"), (int) info.m_attr.GetTextBoxAttr().GetWidth().GetValue()) << wxT("\"");
        }
    }

    // Find the height for writing as an element attribute
    if (info.m_attr.GetTextBoxAttr().GetHeight().IsValid() &&
        info.m_attr.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
    {
#if 0
        wxRichTextAttr heightAttr;
        heightAttr.GetTextBoxAttr().GetHeight() = info.m_attr.GetTextBoxAttr().GetHeight();
        heightStr = htmlHandler->GetBoxCSS(heightAttr, true);
        heightStr = heightStr.AfterFirst(wxT(':'));
        heightStr.Replace(wxT(";"), wxEmptyString);
        heightStr.Trim(true); heightStr.Trim(false);
        if (!heightStr.IsEmpty())
#endif
        {
            str << wxT(" height=\"") << wxString::Format(wxT("%d"), (int) info.m_attr.GetTextBoxAttr().GetHeight().GetValue()) << wxT("\"");
        }
    }

    cssStyle << attrStr;

    wxString cssExtraProperties = htmlHandler->GetCSSExtraPropertiesInline(richObj);
    if (!cssExtraProperties.IsEmpty())
        cssStyle << wxT(" ") << cssExtraProperties;
#else    
    if (!info.GetWidth().IsEmpty())
    {
        str << wxT(" width=\"") << info.GetWidth() << wxT("\"");
        cssStyle << wxT(" width:") << info.GetWidth() << wxT(";");
    }
    
    if (!info.GetHeight().IsEmpty())
    {
        str << wxT(" height=\"") << info.GetHeight() << wxT("\"");
        cssStyle << wxT(" height:") << info.GetHeight() << wxT(";");
    }
    
    if (!info.GetMaxWidth().IsEmpty())
        cssStyle << wxT(" max-width:") << info.GetMaxWidth() << wxT(";");
    
    if (!info.GetMaxHeight().IsEmpty())
        cssStyle << wxT(" max=height:") << info.GetMaxHeight() << wxT(";");

    if (!info.GetAlignment().IsEmpty() && info.GetAlignment() != wxT("none"))
        cssStyle << wxT(" float:") << info.GetAlignment() << wxT(";");
    
    if (!info.GetLeftPadding().IsEmpty())
        cssStyle << wxT(" padding-left:") << info.GetLeftPadding() << wxT(";");
    
    if (!info.GetTopPadding().IsEmpty())
        cssStyle << wxT(" padding-top:") << info.GetTopPadding() << wxT(";");
    
    if (!info.GetRightPadding().IsEmpty())
        cssStyle << wxT(" padding-right:") << info.GetRightPadding() << wxT(";");
    
    if (!info.GetBottomPadding().IsEmpty())
        cssStyle << wxT(" padding-bottom:") << info.GetBottomPadding() << wxT(";");
#endif

    if (info.GetShowControls() && info.GetMediaKind().Lower() != wxT("image"))
        str << wxT(" controls=\"controls\"");

    if (!info.GetTitle().IsEmpty())
    {
        if (info.GetMediaKind().Lower() != wxT("image"))
        {
            wxString title = info.GetTitle();
            DataUtilities::ConvertTextToHTML(title);
            str << wxT(" title=\"") << title << wxT("\"");
        }
    }

    if (info.GetMediaKind().Lower() == wxT("video"))
    {
        if (!info.GetPosterFilename().IsEmpty())
            str << wxT(" poster=\"") << info.GetPosterFilename() << wxT("\"");
    }

    cssStyle.Trim(false);
    if (!cssStyle.IsEmpty())
        str << wxT(" style=\"") << cssStyle << wxT("\"");

    // Use the Id converted from properties, now.
#if 0 // def wxHAVE_RICHTEXT2
    if (!richObj->GetId().IsEmpty())
    {
        wxString id = richObj->GetId();
        wxMakeBookmarkValid(id);
        str << wxT(" id=\"") << id << wxT("\"");
    }
    else
#else
    if (!info.GetId().IsEmpty())
    {
        wxString id = info.GetId();
        wxMakeBookmarkValid(id);
        str << wxT(" id=\"") << id << wxT("\"");
    }
#endif

    if (!info.GetClass().IsEmpty())
        str << wxT(" class=\"") << info.GetClass() << wxT("\"");

#ifdef wxHAVE_RICHTEXT2
    // Write epub:type and more
    str << htmlHandler->WriteAdditionalAttributes(richObj);
#endif

    if (info.GetMediaKind().Lower() == wxT("image"))
    {
        wxString altText = info.GetAltText();
        DataUtilities::ConvertTextToHTML(altText);
        str << wxT(" alt=\"") << altText << wxT("\"");
        str << wxT("/>");
    }
    else
    {
        str << wxT(">");

        if ((htmlHandler->GetHTMLVersion() >= 5) || (htmlHandler->GetEpubVersion() >= 300))
        {
            if ((filenames.GetCount() > 1) && (tag != wxT("image")))
            {
                // Write separate source tags
                size_t i;
                for (i = 0; i < filenames.GetCount(); i++)
                {
                    wxString filename = filenames[i];
                    wxString mediaType;
                    if (i < mediaTypes.GetCount())
                        mediaType = mediaTypes[i];

                    if (mediaType.IsEmpty() && wxMimeTypeDB::Get())
                    {
                        wxMimeTypeItem* item = wxMimeTypeDB::Get()->FindMimeTypeForExtension(FileUtilities::GetExtension(filename));
                        if (item)
                            mediaType = item->GetMimeType();
                    }

                    str << wxT("\n<source src=\"") << filename << wxT("\"");
                    if (!mediaType.IsEmpty())
                        str << wxT(" type=\"") << mediaType << wxT("\"");
                    str << wxT("/>");
                }
            }

            if (info.GetMediaKind().Lower() == wxT("video"))
            {
                wxRichTextMediaTracksInfo tracksInfo;
                tracksInfo.FromString(info.GetTracks());

                if (tracksInfo.GetCount() > 0)
                {
                    str << wxT("\n");
                    size_t i;
                    for (i = 0; i < tracksInfo.GetCount(); i++)
                    {
                        const wxRichTextMediaTrackInfo& track = tracksInfo.GetTracks()[i];
                        str << wxT("  <track kind=\"") << track.m_kind << wxT("\" src=\"");
                        str << track.m_resource << wxT("\"");
                        if (!track.m_language.IsEmpty() && track.m_language != wxT("(none)"))
                            str << wxT(" srclang=\"") << track.m_language << wxT("\"");
                        if (!track.m_label.IsEmpty())
                        {
                            wxString label = track.m_label;
                            DataUtilities::ConvertTextToHTML(label);
                            str << wxT(" label=\"") << label << wxT("\"");
                        }
                        if (track.m_default)
                            str << wxT(" default=\"default\"");
                        str << wxT("/>");
                        str << wxT("\n");
                    }
                }
            }
        }

        if (!info.GetAltText().IsEmpty())
            str << info.GetAltText();
        str << wxT("</") << tag << wxT(">");
    }

    return str;
}

/// Generate HTML at the end of the object
wxString wxRichTextMediaObjectTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

/// Generate ODT at the start of the object
wxString wxRichTextMediaObjectTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextODTHandler* odtHandler) const
{
    return wxEmptyString;
}

/// Generate ODT at the end of the object
wxString wxRichTextMediaObjectTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

IMPLEMENT_CLASS(wxRichTextMediaInfo, wxObject)

wxRichTextMediaInfo::wxRichTextMediaInfo(const wxRichTextSpecialObject& obj)
{
    CopyFrom(obj);
}

void wxRichTextMediaInfo::CopyTo(wxRichTextSpecialObject& obj) const
{
    wxRichTextImageInfo::CopyTo(obj);

    obj.SetProperty(wxT("MediaKind"), m_mediaKind);
    obj.SetProperty(wxT("MediaType"), m_mediaType);
    obj.SetProperty(wxT("FileName"), m_filename);
    obj.SetProperty(wxT("PosterFileName"), m_posterFilename);
    obj.SetProperty(wxT("ShowControls"), m_showControls ? wxT("yes") : wxT("no"));
    obj.SetProperty(wxT("Tracks"), m_tracks);

    obj.SetProperty(wxT("Title"), m_title);

#ifdef wxHAVE_RICHTEXT2
    wxString attrStr = RichTextUtilities::AttributesToHexString(m_attr);
    obj.SetProperty(wxT("Attributes"), attrStr);
#endif
}

void wxRichTextMediaInfo::CopyFrom(const wxRichTextSpecialObject& obj)
{
    wxRichTextImageInfo::CopyFrom(obj);

    m_mediaKind = obj.GetProperty(wxT("MediaKind"));
    m_mediaType = obj.GetProperty(wxT("MediaType"));
    m_filename = obj.GetProperty(wxT("FileName"));
    m_posterFilename = obj.GetProperty(wxT("PosterFileName"));
    m_showControls = obj.GetProperty(wxT("ShowControls")) == wxT("yes");
    m_title = obj.GetProperty(wxT("Title"));
    m_tracks = obj.GetProperty(wxT("Tracks"));

#ifdef wxHAVE_RICHTEXT2
    wxString attrStr = obj.GetProperty(wxT("Attributes"));
    if (!attrStr.IsEmpty())
        m_attr = RichTextUtilities::HexStringToAttributes(attrStr);
    else
    {
        // See if we have to convert from existing string values
        if (HasOldDimensions())
        {
            ConvertToStandardAttributes(*this, m_attr);
            EmptyOldDimensions();
        }
    }
#endif
}

void wxRichTextMediaInfo::Copy(const wxRichTextMediaInfo& info)
{
    wxRichTextImageInfo::Copy(info);

    m_mediaKind = info.m_mediaKind;
    m_mediaType = info.m_mediaType;
    m_filename = info.m_filename;
    m_posterFilename = info.m_posterFilename;
    m_showControls = info.m_showControls;
    m_tracks = info.m_tracks;

    m_title = info.m_title;
#ifdef wxHAVE_RICHTEXT2
    m_attr = info.m_attr;
#endif
}

bool wxRichTextMediaInfo::operator ==(const wxRichTextMediaInfo& info) const
{
    if (!(this->wxRichTextImageInfo::Eq(info)))
        return false;

    return (m_mediaKind == info.m_mediaKind &&
        m_mediaType == info.m_mediaType &&
        m_filename == info.m_filename &&
        m_posterFilename == info.m_posterFilename &&
        m_showControls == info.m_showControls &&
        m_tracks == info.m_tracks &&

        m_title == info.m_title
#ifdef wxHAVE_RICHTEXT2
        && m_attr == info.m_attr
#endif
        );
}

void wxRichTextMediaInfo::Init()
{
    m_mediaKind = wxT("Video");
    m_showControls = true;
}

#ifdef wxHAVE_RICHTEXT2
// Convert info to properties
bool wxRichTextMediaInfo::InfoToProperties(const wxRichTextMediaInfo& info, wxRichTextProperties& properties, wxRichTextObject* obj)
{
    wxRichTextImageInfo::InfoToProperties(info, properties, obj);

    properties.SetProperty(wxT("FileName"), info.m_filename);
    properties.SetProperty(wxT("MediaKind"), info.m_mediaKind);
    properties.SetProperty(wxT("MediaType"), info.m_mediaType);
    properties.SetProperty(wxT("PosterFileName"), info.m_posterFilename);
    properties.SetProperty(wxT("ShowControls"), info.m_showControls ? wxT("yes") : wxT("no"));
    properties.SetProperty(wxT("Title"), info.m_title);
    properties.SetProperty(wxT("Tracks"), info.m_tracks);
#ifdef wxHAVE_RICHTEXT2
    wxString attrStr = RichTextUtilities::AttributesToHexString(info.m_attr);
    properties.SetProperty(wxT("Attributes"), attrStr);
#endif

#if wxUSE_RICHTEXT_FIELDS
    // Update the properties for showing labels in the field
    properties.SetProperty(wxT("FieldObjectNameOverride"), info.m_mediaKind.Lower());
    properties.SetProperty(wxT("FieldValueLabel"), wxFileNameFromPath(info.m_filename));
#endif

    return true;
}

// Convert properties to info.
bool wxRichTextMediaInfo::PropertiesToInfo(const wxRichTextProperties& properties, wxRichTextMediaInfo& info, wxRichTextObject* obj)
{
    wxRichTextImageInfo::PropertiesToInfo(properties, info, obj);

    info.m_mediaKind = properties.GetPropertyString(wxT("MediaKind"));
    info.m_mediaType = properties.GetPropertyString(wxT("MediaType"));
    info.m_filename = properties.GetPropertyString(wxT("FileName"));
    info.m_posterFilename = properties.GetPropertyString(wxT("PosterFileName"));
    info.m_showControls = properties.GetPropertyString(wxT("ShowControls")) == wxT("yes");
    info.m_title = properties.GetPropertyString(wxT("Title"));
    info.m_tracks = properties.GetPropertyString(wxT("Tracks"));

#ifdef wxHAVE_RICHTEXT2
    wxString attrStr = properties.GetPropertyString(wxT("Attributes"));
    if (!attrStr.IsEmpty())
        info.m_attr = RichTextUtilities::HexStringToAttributes(attrStr);
    else
    {
        // See if we have to convert from existing string values
        if (info.HasOldDimensions())
        {
            ConvertToStandardAttributes(info, info.m_attr);
            info.EmptyOldDimensions();
        }
    }
#endif

    return true;
}
#endif

WX_DEFINE_OBJARRAY(wxRichTextMediaTrackInfoArray)

void wxRichTextMediaTracksInfo::FromString(const wxString& str)
{
    Clear();
    wxStringTokenizer strTok(str, wxT("|"));
    while (strTok.HasMoreTokens())
    {
        wxString token = strTok.GetNextToken();

        wxRichTextMediaTrackInfo info;

        wxStringTokenizer strTok2(token, wxT(";"));
        if (strTok2.HasMoreTokens())
            info.m_resource = strTok2.GetNextToken();
        if (strTok2.HasMoreTokens())
            info.m_kind = strTok2.GetNextToken();
        if (strTok2.HasMoreTokens())
            info.m_language = strTok2.GetNextToken();
        if (strTok2.HasMoreTokens())
            info.m_label = strTok2.GetNextToken();
        if (strTok2.HasMoreTokens())
            info.m_default = (strTok2.GetNextToken() == wxT("1"));

        if (info.m_resource == wxT("(none)"))
            info.m_resource = wxEmptyString;
        if (info.m_label == wxT("(none)"))
            info.m_label = wxEmptyString;
        if (info.m_language == wxT("(none)"))
            info.m_language = wxEmptyString;

        m_tracks.Add(info);
    }
}

wxString wxRichTextMediaTracksInfo::ToString() const
{
    wxString str;
    size_t i;
    for (i = 0; i < m_tracks.GetCount(); i++)
    {
        wxString track(m_tracks[i].m_resource);
        if (track.IsEmpty())
            track = wxT("(none)");
        wxString lang(m_tracks[i].m_language);
        if (lang.IsEmpty())
            lang = wxT("(none)");
        wxString kind(m_tracks[i].m_kind);
        if (kind.IsEmpty())
            kind = wxT("subtitles");
        wxString label(m_tracks[i].m_label);
        if (label.IsEmpty())
            label = wxT("(none)");
        wxString bDefault = m_tracks[i].m_default ? wxT("1") : wxT("0");

        str << track << wxT(";") << kind << wxT(";") << lang << wxT(";") << label << wxT(";") << bDefault;
        if (i < (m_tracks.GetCount()-1))
            str << wxT("|");
    }
    return str;
}
