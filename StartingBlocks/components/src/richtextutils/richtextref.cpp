/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextref.cpp
// Purpose:     A reference tag spanning content, used for targets of cross-references.
// Author:      Julian Smart
// Modified by:
// Created:     2015-03-12
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtexthtml_properties.h"
#include "richtextutils/richtextbookmarkdialog.h"

#if wxUSE_RICHTEXT_ELEMENTS

#include "datautils/datautils.h"
#include "richtextutils/richtextref.h"
#include "richtextutils/richtextodt.h"

IMPLEMENT_CLASS(wxRichTextRefTemplate, wxRichTextHTMLElementTemplate)

void wxRichTextRefTemplate::Copy(const wxRichTextRefTemplate& obj)
{
    wxRichTextHTMLElementTemplate::Copy(obj);
}

void wxRichTextRefTemplate::Init()
{
    SetName(wxT("ref"));
    SetDisplayName(wxTRANSLATE("Reference mark"));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), wxT("ref"), wxNullBitmap);

    //GetFieldType()->SetCustomObjectLabel(wxT("!"));
#endif
}

bool wxRichTextRefTemplate::InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& range, wxRichTextSpecialObject& obj,
                                                  const wxRichTextAttr& attr)
{
    return wxRichTextHTMLElementTemplate::InsertImage(ctrl, range, obj, attr);
}

void wxRichTextRefTemplate::UpdateFieldLabels(wxRichTextSpecialObject& obj)
{
    wxString id = obj.GetProperty(wxT("Id"));

    if (!id.IsEmpty())
        obj.SetProperty(wxT("FieldValueLabel"), id);
}

// Updates the labels for the field, to change how it looks in the editor
bool wxRichTextRefTemplate::AfterFieldEdited(wxRichTextProperties& properties)
{
    return UpdateFieldValues(GetName(), properties);
}

// Updates the value and other dynamic aspects
bool wxRichTextRefTemplate::UpdateFieldValues(const wxString& fieldType, wxRichTextProperties& properties)
{
    wxString id = properties.GetPropertyString(wxT("Id"));

    if (!id.IsEmpty())
        properties.SetProperty(wxT("FieldValueLabel"), id);

    return true;
}

// Gets the defaults for a tag object as a static function.
wxRichTextAttr wxRichTextRefTemplate::GetStandardReferenceAttributes()
{
    wxRichTextAttr attr = GetStandardAttributes();
    attr.SetBackgroundColour(wxColour(255, 255, 168));
    return attr;
}

// Gets the default background colour for the field.
wxColour wxRichTextRefTemplate::GetDefaultColour() const
{
    // Same as for bookmark object
    return wxColour(255, 255, 168);
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextRefTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj1)
{
    wxRichTextObject* richTextObj = richTextObj1;
    if (richTextObj->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes"))
    {
        // Go to start tag and edit that.
        wxRichTextField* endTag = wxDynamicCast(richTextObj, wxRichTextField);
        if (endTag)
        {
            wxRichTextField* startTag = FindStartTag(endTag);
            if (startTag)
            {
                // Select the start tag
                richTextObj = startTag;
                wxRichTextParagraphLayoutBox* container = richTextObj->GetParentContainer();
                if (ctrl->GetFocusObject() != container)
                    ctrl->SetFocusObject(container);
                wxRichTextRange r(richTextObj->GetRange().FromInternal());
                ctrl->SetSelection(r.GetStart(), r.GetEnd());
            }
            else
                return false;
        }
        else
            return false;
    }

    wxRichTextBookmarkDialog dialog(wxGetTopLevelParent(ctrl), wxID_ANY, _("Reference Mark"));
    wxString bookmark = richTextObj->GetProperties().GetPropertyString(wxT("Id"));
    bool showRemoveButton = !bookmark.IsEmpty();
    dialog.ShowRemoveLinkButton(showRemoveButton);
    dialog.SetBookmark(bookmark);
    int ans = dialog.ShowModal();
    if (ans == wxRichTextBookmarkDialog::ID_EDITBOOKMARK_REMOVE)
    {
        wxRichTextHTMLElementTemplate::DeleteTags(ctrl, (wxRichTextField*) richTextObj);
        return false;
    }
    else if (ans == wxID_OK)
    {
        if (bookmark != dialog.GetBookmark())
        {
            wxRichTextField* endTag = FindEndTag((wxRichTextField*) richTextObj);
            bookmark = dialog.GetBookmark();
            wxRichTextObject* newObj = richTextObj->Clone();
            newObj->GetProperties().SetProperty(wxT("Id"), bookmark);

            AfterFieldEdited(newObj->GetProperties());

            ctrl->BeginBatchUndo(_("Change Object Properties"));

            wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Object Properties"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), richTextObj->GetParentContainer(), ctrl);
            action->SetOldAndNewObjects(richTextObj, newObj);
            action->SetPosition(richTextObj->GetRange().GetStart());
            action->SetRange(richTextObj->GetRange());
            ctrl->GetBuffer().SubmitAction(action);

            if (endTag)
            {
                wxRichTextObject* newEndObj = endTag->Clone();
                newEndObj->GetProperties().SetProperty(wxT("FieldValueLabel"), bookmark);

                wxRichTextAction* action2 = new wxRichTextAction(NULL, _("Change Object Properties"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), richTextObj->GetParentContainer(), ctrl);
                action2->SetOldAndNewObjects(endTag, newEndObj);
                action2->SetPosition(endTag->GetRange().GetStart());
                action2->SetRange(endTag->GetRange());
                ctrl->GetBuffer().SubmitAction(action2);
            }

            ctrl->EndBatchUndo();
        }

        return true;
    }
    else
        return false;
}

// Returns @true if an editor can be shown for this type and object.
bool wxRichTextRefTemplate::CanEditProperties(wxRichTextObject* obj) const
{
    return true;
    //return (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"));
}

// Returns @true if a tooltip can be shown for this object.
bool wxRichTextRefTemplate::CanShowTooltip(wxRichTextObject* obj) const
{
    return false;
    //return (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"));
}

// Returns tooltip HTML for this object.
wxString wxRichTextRefTemplate::GetTooltipHTML(wxRichTextObject* obj, const wxColour& bgColour, const wxColour& fgColour) const
{
    wxString html;
    return html;
}

// Returns @true if we want to mark content between opening and closing tags.
bool wxRichTextRefTemplate::CanHighlightContent(wxRichTextObject* WXUNUSED(obj)) const
{
    return false;
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextRefTemplate::GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int WXUNUSED(flags)) const
{
    // Ignore the image object since it's just a placeholder.
    int parseBehaviour = Parse_NoBracketedContent|Parse_IgnoreObject;

    // If there's only one object, don't emit the empty paragraph.
    parseBehaviour |= Parse_NoParagraph;

    wxString tag = obj.GetProperty(wxT("ActualTag"));
    wxString startTag = obj.GetProperty(wxT("StartTag"));

    wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tag);
    if (descr && (descr->GetParseProperties() & wxRichTextHTMLTagDescription::TagParse_OutsidePara))
    {
        if (startTag == wxT("yes"))
            parseBehaviour |= Parse_PhaseOneOnly;
        else
            parseBehaviour |= Parse_PhaseThreeOnly;
    }

    return parseBehaviour;
}

// Generate HTML at the start of the object
wxString wxRichTextRefTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const
{
    wxString html;
    wxString id = richObj->GetProperties().GetPropertyString(wxT("Id"));
    if (!id.IsEmpty())
    {
        wxMakeBookmarkValid(id);
        html << wxT("<a id=\"") << id << wxT("\"></a>");
    }
    return html;
}

// Generate HTML at the end of the object
wxString wxRichTextRefTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

wxString wxRichTextRefTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const
{
    wxString str;

    wxString startTag = richObj->GetProperties().GetPropertyString(wxT("StartTag"));

    if (startTag == wxT("yes"))
    {
        wxString id = richObj->GetProperties().GetPropertyString(wxT("Id"));
        wxMakeBookmarkValid(id);
        if (id.IsEmpty())
            id = wxT("unknown");

        str << wxT("<text:reference-mark-start text:name=\"") << id << wxT("\"/>");
    }
    else
    {
        wxRichTextField* endTag = wxDynamicCast(richObj, wxRichTextField);
        wxString id;
        if (endTag)
        {
            wxRichTextField* startTag = FindStartTag(endTag);
            if (startTag)
                id = startTag->GetProperties().GetPropertyString(wxT("Id"));
        }
        wxMakeBookmarkValid(id);

        str << wxT("<text:reference-mark-end");
        if (!id.IsEmpty())
            str << wxT(" text:name=\"") << id << wxT("\"");
        str << wxT("/>");
    }

    return str;
}

// Generate ODT at the end of the object
wxString wxRichTextRefTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const
{
    return wxEmptyString;
}

// Get bookmarks defined by this object, if any
bool wxRichTextRefTemplate::GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const
{
    return false;
}

wxString wxRichTextRefTemplate::GetPropertiesMenuLabel(wxRichTextObject* obj) const
{
    wxString tagName = obj->GetProperties().GetPropertyString(wxT("Tag"));
    if (!tagName.IsEmpty())
    {
        return wxString(wxT("&")) + tagName.Mid(0, 1).Upper() + tagName.Mid(1);
    }
    else
        return _("&Reference Mark");
}

#endif
    // wxUSE_RICHTEXT_ELEMENTS
#endif
    // wxHAVE_RICHTEXT2
