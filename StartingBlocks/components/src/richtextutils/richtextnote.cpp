/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextnote.h
// Purpose:     A tag for notes/comments
// Author:      Julian Smart
// Modified by:
// Created:     2014-04-04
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
#include "richtextutils/richtextnote.h"
#include "richtextutils/richtextnotedialog.h"
#include "richtextutils/richtextodt.h"

void wxRichTextNoteInfo::Init()
{
}

void wxRichTextNoteInfo::Copy(const wxRichTextNoteInfo& info)
{
    m_text = info.m_text;
    m_author = info.m_author;
    m_initials = info.m_initials;
    m_tags = info.m_tags;
    m_date = info.m_date;
}

void wxRichTextNoteInfo::TransferFrom(const wxRichTextProperties& properties)
{
    m_text = properties.GetPropertyString(wxT("NoteText"));
    m_author = properties.GetPropertyString(wxT("NoteAuthor"));
    m_initials = properties.GetPropertyString(wxT("NoteInitials"));
    m_tags = properties.GetPropertyString(wxT("NoteTags"));
    m_date = properties.GetPropertyString(wxT("NoteDate"));
}

void wxRichTextNoteInfo::TransferTo(wxRichTextProperties& properties)
{
    properties.SetProperty(wxT("NoteText"), m_text);
    properties.SetProperty(wxT("NoteAuthor"), m_author);
    properties.SetProperty(wxT("NoteInitials"), m_initials);
    properties.SetProperty(wxT("NoteTags"), m_tags);
    properties.SetProperty(wxT("NoteDate"), m_date);
}

bool wxRichTextNoteInfo::operator==(const wxRichTextNoteInfo& info) const
{
    return (m_text == info.m_text &&
            m_author == info.m_author &&
            m_tags == info.m_tags &&
            m_date == info.m_date &&
            m_tags == info.m_tags);
}

bool wxRichTextNoteInfo::Matches(const wxString& parameters) const
{
    if (parameters == wxT("*") || parameters.Lower() == wxT("all"))
        return true;

    if (parameters.IsEmpty() || parameters.Lower() == wxT("none"))
        return false;

    wxRichTextProperties properties;
    if (RichTextUtilities::ParseParameters(parameters, properties))
    {
        if (properties.GetCount() == 1 && properties.HasProperty(wxT("value")))
        {
            // Value matches against anything in the note
            wxString value(properties.GetPropertyString(wxT("value")));
            return MatchAny(m_text, value) || MatchAny(m_author, value) || MatchAny(m_initials, value) || MatchesTag(value);
        }
        else if (properties.GetCount() > 0)
        {
            int matchCount = 0;
            if (properties.HasProperty(wxT("text")) && MatchAny(m_text, properties.GetPropertyString(wxT("text"))))
                matchCount ++;
            if (properties.HasProperty(wxT("author")) && MatchAny(m_author, properties.GetPropertyString(wxT("author"))))
                matchCount ++;
            if (properties.HasProperty(wxT("initials")) && MatchAny(m_initials, properties.GetPropertyString(wxT("initials"))))
                matchCount ++;
            if (properties.HasProperty(wxT("tags")) && MatchesTag(properties.GetPropertyString(wxT("tags"))))
                matchCount ++;

            // Assume is an 'and' relationship, e.g. author is "JS" and tags is "todo"
            return matchCount == (int) properties.GetCount();
        }
    }
    return false;
}

// Matches using comma-separated patterns
bool wxRichTextNoteInfo::MatchAny(const wxString& value, const wxString& patterns)
{
    wxArrayString patternArr = DataUtilities::StringToArray(patterns, wxT(","));
    int matchCount = 0;
    size_t j;
    for (j = 0; j < patternArr.GetCount(); j++)
    {
        wxString patternStr = patternArr[j];
        if (value.Matches(patternStr))
            matchCount ++;
    }
    return matchCount > 0;
}

// Match any tag, with wildcards
bool wxRichTextNoteInfo::MatchesTag(const wxString& pattern) const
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

// Parses the date/time
wxDateTime wxRichTextNoteInfo::ParseDate(const wxString& dateStr)
{
    wxDateTime date;
    wxString d(dateStr.BeforeFirst(wxT('T')));
    wxString t(dateStr.AfterFirst(wxT('T')).BeforeFirst(wxT('Z')));

    date.ParseDate(d);
    date.ParseTime(t);

    return date;    
}

// Formats the date/time in a palatable way
wxString wxRichTextNoteInfo::FormatDate(const wxDateTime& date)
{
    wxString str;
    if (date.IsValid())
    {
        wxDateTime today(wxDateTime::Today());
        wxDateTime yesterday(wxDateTime::Today());
        yesterday.Subtract(wxDateSpan(0, 0, 0, 1));

        if (today.IsSameDate(date))
            str << wxT("Today");
        else if (yesterday.IsSameDate(date))
            str << wxT("Yesterday");
        else
            str << date.FormatDate();
        str << wxT(", ");
        str << date.Format(wxT("%H:%M"));
    }
    return str;
}

IMPLEMENT_CLASS(wxRichTextNoteTemplate, wxRichTextHTMLElementTemplate)

wxString wxRichTextNoteTemplate::sm_currentAuthor;
wxString wxRichTextNoteTemplate::sm_currentInitials;
bool wxRichTextNoteTemplate::sm_generateSpecialCommentFormatting = true;

void wxRichTextNoteTemplate::Copy(const wxRichTextNoteTemplate& obj)
{
    wxRichTextHTMLElementTemplate::Copy(obj);
}

void wxRichTextNoteTemplate::Init()
{
    AddProperty(wxT("NoteAuthor"), wxEmptyString, wxEmptyString);
    AddProperty(wxT("NoteInitials"), wxEmptyString, wxEmptyString);
    AddProperty(wxT("NoteText"), wxEmptyString, wxEmptyString);
    AddProperty(wxT("NoteTags"), wxEmptyString, wxEmptyString);
    AddProperty(wxT("NoteDate"), wxEmptyString, wxEmptyString);

    SetName(wxT("comment"));
    SetDisplayName(wxTRANSLATE("Comment"));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), wxT("comment"), wxNullBitmap);

    GetFieldType()->SetCustomObjectLabel(wxT("!"));
#endif
}

bool wxRichTextNoteTemplate::InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& range, wxRichTextSpecialObject& obj,
                                                  const wxRichTextAttr& attr)
{
    obj.SetProperty(wxT("NoteAuthor"), GetCurrentAuthor());
    obj.SetProperty(wxT("NoteInitials"), GetCurrentInitials());

    return wxRichTextHTMLElementTemplate::InsertImage(ctrl, range, obj, attr);
}

void wxRichTextNoteTemplate::UpdateFieldLabels(wxRichTextSpecialObject& obj)
{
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
}

// Gets the defaults for a tag object as a static function.
wxRichTextAttr wxRichTextNoteTemplate::GetStandardNoteAttributes()
{
    wxRichTextAttr attr = GetStandardAttributes();
    attr.SetBackgroundColour(wxColour(253, 251, 204));
    return attr;
}

// Gets the default background colour for the field.
wxColour wxRichTextNoteTemplate::GetDefaultColour() const
{
    return wxColour(253, 251, 204);
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextNoteTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (richTextObj->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes"))
    {
        // TODO: some kind of dialog for the end tag, or maybe go to start tag and edit that.
        return false;
    }

    if (!ctrl->IsEditable())
        return false;

    wxRichTextNoteInfo info;
    info.TransferFrom(richTextObj->GetProperties());

    wxRichTextNoteDialog dialog;
    dialog.SetData(info);
    dialog.Create(wxGetTopLevelParent(ctrl));
    int ans = dialog.ShowModal();
    if (ans == wxID_OK)
    {
        wxRichTextObject* newObj = richTextObj->Clone();
        
        // Don't use UTC because we can't parse it adequately (bug in wxDateTime). Use local time.
        // BUT check what ODT will accept.
        if (dialog.GetData().m_text != info.m_text)
            dialog.GetData().m_date = DataUtilities::FormatISODateTTime(wxDateTime::Now());

        // wxDateTime::Now().FormatISODate() + wxT("T") + wxDateTime::Now().FormatISOTime();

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
bool wxRichTextNoteTemplate::CanEditProperties(wxRichTextObject* obj) const
{
    return true;
    //return (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"));
}

// Returns @true if a tooltip can be shown for this object.
bool wxRichTextNoteTemplate::CanShowTooltip(wxRichTextObject* obj) const
{
    return (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"));
}

// Returns tooltip HTML for this object.
wxString wxRichTextNoteTemplate::GetTooltipHTML(wxRichTextObject* obj, const wxColour& bgColour, const wxColour& fgColour) const
{
    wxString html;
    html << CreateTooltipHTMLHeader(bgColour, fgColour);
   
    wxString author = obj->GetProperties().GetPropertyString(wxT("NoteAuthor"));
    wxString text = obj->GetProperties().GetPropertyString(wxT("NoteText"));
    wxString tags = obj->GetProperties().GetPropertyString(wxT("NoteTags"));

    wxString heading;
    if (!author.IsEmpty())
        heading = author;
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
bool wxRichTextNoteTemplate::CanHighlightContent(wxRichTextObject* WXUNUSED(obj)) const
{
    // NB: obj may be NULL if querying general capabilities
    return true;
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextNoteTemplate::GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int WXUNUSED(flags)) const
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
wxString wxRichTextNoteTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const
{
    wxString html;
    return html;
}

// Generate HTML at the end of the object
wxString wxRichTextNoteTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

wxString wxRichTextNoteTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const
{
    wxString str;
    if (!wxRichTextNoteTemplate::GetGenerateSpecialCommentFormatting())
        return str;

    wxString tagId = richObj->GetProperties().GetPropertyString(wxT("TagId"));
    if (tagId.IsEmpty())
        tagId = wxT("__Fieldmark_1");

    // Fix a bug whereby hex characters could be wrongly generated
    size_t i;
    for (i = 0; i < tagId.Length(); i++)
    {
        wxChar ch = tagId[i];
        if (!wxIsalnum(ch))
            tagId[i] = wxT('0');
    }

    if (richObj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))
    {
        wxRichTextNoteInfo info;
        info.TransferFrom(richObj->GetProperties());

        wxString author(info.m_author);

        if (author.IsEmpty() && !info.m_initials.IsEmpty())
            author = info.m_initials;

        if (author.IsEmpty())
            author = wxT("Unknown author");

        author = wxRichTextODTHandler::NormalizeText(author);

        wxString text(info.m_text);
        text = wxRichTextODTHandler::NormalizeText(text);

        wxArrayString paragraphs(DataUtilities::StringToArray(text, wxT("\n")));

        // Don't add newlines since they can show up in the ODT file

        str << wxT("<office:annotation office:name=\"") << tagId << wxT("\">");
        str << wxT("<dc:creator>") << author << wxT("</dc:creator>");
        if (!info.m_initials.IsEmpty())
            str << wxT("<meta:creator-initials>") << wxRichTextODTHandler::NormalizeText(info.m_initials) << wxT("</meta:creator-initials>");
        str << wxT("<dc:date>") << info.m_date << wxT("</dc:date>");

        str << wxT("<text:list text:continue-numbering=\"true\" text:style-name=\"\">");

        size_t i;
        for (i = 0; i < paragraphs.GetCount(); i++)
        {
            str << wxT("<text:list-item>");
            str << wxT("<text:p>");
            str << wxT("<text:span text:style-name=\"\">") << paragraphs[i] << wxT("</text:span>");
            str << wxT("</text:p>");
            str << wxT("</text:list-item>");
        }
        str << wxT("</text:list>");
        str << wxT("</office:annotation>");
    }
    else
    {
        // Do we need this? No, causes remainder of file to be marked in blue.
        //str << wxT("<office:annotation-end office:name=\"") << tagId << wxT("\"/>");
    }
    return str;
}

// Generate ODT at the end of the object
wxString wxRichTextNoteTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Get bookmarks defined by this object, if any
bool wxRichTextNoteTemplate::GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const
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

wxString wxRichTextNoteTemplate::GetPropertiesMenuLabel(wxRichTextObject* obj) const
{
    wxString tagName = obj->GetProperties().GetPropertyString(wxT("Tag"));
    if (!tagName.IsEmpty())
    {
        return wxString(wxT("&")) + tagName.Mid(0, 1).Upper() + tagName.Mid(1);
    }
    else
        return _("&Comment");
}

#endif
    // wxUSE_RICHTEXT_ELEMENTS
#endif
    // wxHAVE_RICHTEXT2
