/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextconditional.cpp
// Purpose:     A tag for conditional content
// Author:      Julian Smart
// Modified by:
// Created:     2014-07-02
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtexthtml_properties.h"

#if wxUSE_RICHTEXT_ELEMENTS

#include "datautils/datautils.h"
#include "richtextutils/richtextconditional.h"
#include "richtextutils/richtextconditionaldialog.h"
#include "richtextutils/richtextodt.h"

void wxRichTextConditionalContentInfo::Init()
{
}

void wxRichTextConditionalContentInfo::Copy(const wxRichTextConditionalContentInfo& info)
{
    m_tags = info.m_tags;
    m_notes = info.m_notes;
}

void wxRichTextConditionalContentInfo::TransferFrom(const wxRichTextProperties& properties)
{
    m_tags = properties.GetPropertyString(wxT("CondTags"));
    m_notes = properties.GetPropertyString(wxT("CondNotes"));
}

void wxRichTextConditionalContentInfo::TransferTo(wxRichTextProperties& properties)
{
    properties.SetProperty(wxT("CondTags"), m_tags);
    properties.SetProperty(wxT("CondNotes"), m_notes);
}

bool wxRichTextConditionalContentInfo::operator==(const wxRichTextConditionalContentInfo& info) const
{
    return (m_tags == info.m_tags &&
            m_notes == info.m_notes
            );
}

// Match any tag, with wildcards
bool wxRichTextConditionalContentInfo::MatchesTag(const wxString& pattern) const
{
    int matchCount = 0;
    // We match against any patterns in a comma-separated list
    wxArrayString patternArr = DataUtilities::StringToArray(pattern, wxT(","));
    wxArrayString arr = DataUtilities::StringToArray(m_tags, wxT(","));
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        const wxString& tag(arr[i]);
        size_t j;
        for (j = 0; j < patternArr.GetCount(); j++)
        {
            wxString patternStr = patternArr[j];
            if (tag.Matches(patternStr))
                matchCount ++;
        }
    }
    return matchCount > 0;
}

IMPLEMENT_CLASS(wxRichTextConditionalContentTemplate, wxRichTextHTMLElementTemplate)

wxString wxRichTextConditionalContentTemplate::sm_currentAuthor;
wxString wxRichTextConditionalContentTemplate::sm_currentInitials;
bool wxRichTextConditionalContentTemplate::sm_generateSpecialCommentFormatting = true;

void wxRichTextConditionalContentTemplate::Copy(const wxRichTextConditionalContentTemplate& obj)
{
    wxRichTextHTMLElementTemplate::Copy(obj);
}

void wxRichTextConditionalContentTemplate::Init()
{
    SetName(wxT("condition"));
    SetDisplayName(wxTRANSLATE("Conditional content"));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), wxT("condition"), wxNullBitmap);

    GetFieldType()->SetCustomObjectLabel(wxT("?"));
#endif
}

bool wxRichTextConditionalContentTemplate::InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& range, wxRichTextSpecialObject& obj,
                                                  const wxRichTextAttr& attr)
{
    return wxRichTextHTMLElementTemplate::InsertImage(ctrl, range, obj, attr);
}

void wxRichTextConditionalContentTemplate::UpdateFieldLabels(wxRichTextSpecialObject& obj)
{
#if 0
    wxString value;
    wxString author = obj.GetProperty(wxT("NoteAuthor"));
    wxString initials = obj.GetProperty(wxT("NoteInitials"));
    wxString text = obj.GetProperty(wxT("NoteText"));
    if (text.Length() > 40)
    {
        text = text.Mid(0, 40);
        text += wxT("...");
    }
    if (!initials.IsEmpty())
        value = initials;
    else if (!author.IsEmpty())
        value = author;
    if (!text.IsEmpty())
    {
        if (!value.IsEmpty())
            value += wxT(": ");
        value += text;
    }
    obj.SetProperty(wxT("FieldValueLabel"), value);
#endif
}

// Gets the defaults for a tag object as a static function.
wxRichTextAttr wxRichTextConditionalContentTemplate::GetStandardConditionalContentAttributes()
{
    wxRichTextAttr attr = GetStandardAttributes();
    // Red
    attr.SetBackgroundColour(wxColour(255, 125, 125));
    return attr;
}

// Gets the default background colour for the field.
wxColour wxRichTextConditionalContentTemplate::GetDefaultColour() const
{
    // Red
    return wxColour(255, 125, 125);
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextConditionalContentTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (richTextObj->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes"))
    {
        // TODO: some kind of dialog for the end tag, or maybe go to start tag and edit that.
        return false;
    }

    if (!ctrl->IsEditable())
        return false;

    wxRichTextConditionalContentInfo info;
    info.TransferFrom(richTextObj->GetProperties());

    wxRichTextConditionalContentDialog dialog;
    dialog.SetData(info);
    dialog.Create(wxGetTopLevelParent(ctrl));
    int ans = dialog.ShowModal();
    if (ans == wxID_OK)
    {
        wxRichTextObject* newObj = richTextObj->Clone();
        
        dialog.GetData().TransferTo(newObj->GetProperties());

        wxRichTextSpecialObject obj2(this, newObj);
        UpdateFieldLabels(obj2);
        obj2.TransferTo(newObj->GetProperties());

        wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Object Properties"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), richTextObj->GetParentContainer(), ctrl);
        action->SetOldAndNewObjects(richTextObj, newObj);
        action->SetPosition(richTextObj->GetRange().GetStart());
        action->SetRange(richTextObj->GetRange());
        ctrl->GetBuffer().SubmitAction(action);
    }
    else if (ans == wxID_NO) // Delete
    {
        wxRichTextHTMLElementTemplate::DeleteTags(ctrl, wxDynamicCast(richTextObj, wxRichTextField));
    }

    return true;
}

// Returns @true if an editor can be shown for this type and object.
bool wxRichTextConditionalContentTemplate::CanEditProperties(wxRichTextObject* obj) const
{
    return true;
    //return (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"));
}

// Returns @true if a tooltip can be shown for this object.
bool wxRichTextConditionalContentTemplate::CanShowTooltip(wxRichTextObject* obj) const
{
    return (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"));
}

// Returns tooltip HTML for this object.
wxString wxRichTextConditionalContentTemplate::GetTooltipHTML(wxRichTextObject* obj, const wxColour& bgColour, const wxColour& fgColour) const
{
    wxString html;
    html << CreateTooltipHTMLHeader(bgColour, fgColour);
    
    wxString text = obj->GetProperties().GetPropertyString(wxT("CondNotes"));
    wxString tags = obj->GetProperties().GetPropertyString(wxT("CondTags"));

    if (tags.IsEmpty())
        tags << _("(no tags)");

    wxString heading;
    if (!tags.IsEmpty())
    {
        if (!heading.IsEmpty())
            heading << wxT(" | ");
        heading << tags;
    }

    if (!heading.IsEmpty())
    {
        DataUtilities::ConvertTextToHTML(heading);
        html << wxT("<b>") << heading << wxT("</b> ");
    }

    if (!text.IsEmpty())
    {
        DataUtilities::ConvertTextToHTML(text);
        html << text;
    }
    html << wxT("</body></html>");

    return html;
}

// Returns @true if we want to mark content between opening and closing tags.
bool wxRichTextConditionalContentTemplate::CanHighlightContent(wxRichTextObject* WXUNUSED(obj)) const
{
    // NB: obj may be NULL if querying general capabilities
    return true;
}

// Gets the defaults for content referenced by the tag
wxRichTextAttr wxRichTextConditionalContentTemplate::GetDefaultContentAttributes() const
{
    wxRichTextAttr attr;
    // Light pink
    attr.SetBackgroundColour(wxColour(wxT("#FFA4A4")));
    return attr;
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextConditionalContentTemplate::GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int WXUNUSED(flags)) const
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
wxString wxRichTextConditionalContentTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer*, wxRichTextHTMLAdvHandler* htmlHandler) const
{
    return wxEmptyString;
}

// Generate HTML at the end of the object
wxString wxRichTextConditionalContentTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

wxString wxRichTextConditionalContentTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer*, wxRichTextODTHandler* odtHandler) const
{
    wxString str;
    return str;
}

// Generate ODT at the end of the object
wxString wxRichTextConditionalContentTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Get bookmarks defined by this object, if any
bool wxRichTextConditionalContentTemplate::GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const
{
    wxString bookmark = obj.GetProperties().FindPropertyValueString(wxT("Bookmark"));
    if (!bookmark.IsEmpty())
    {
        bookmarks.Add(bookmark);
        return true;
    }
    else
        return false;
}

wxString wxRichTextConditionalContentTemplate::GetPropertiesMenuLabel(wxRichTextObject* obj) const
{
    wxString tagName = obj->GetProperties().GetPropertyString(wxT("Tag"));
    if (!tagName.IsEmpty())
    {
        return wxString(wxT("&")) + tagName.Mid(0, 1).Upper() + tagName.Mid(1);
    }
    else
        return _("&Condition");
}

#endif
    // wxUSE_RICHTEXT_ELEMENTS
#endif
    // wxHAVE_RICHTEXT2
