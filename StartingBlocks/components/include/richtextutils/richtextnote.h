/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextnote.h
// Purpose:     A tag for notes/comments
// Author:      Julian Smart
// Modified by:
// Created:     2014-04-04
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTNOTE_H_
#define _WX_RICHTEXTNOTE_H_

/*!
 * Includes
 */

#include "richtextutils/richtexthtml_properties.h"

#if wxUSE_RICHTEXT_ELEMENTS

class wxRichTextNoteInfo
{
public:
    wxRichTextNoteInfo() { Init(); }

    void Init();
    void Copy(const wxRichTextNoteInfo& info);

    void TransferFrom(const wxRichTextProperties& properties);
    void TransferTo(wxRichTextProperties& properties);

    void operator=(const wxRichTextNoteInfo& info) { Copy(info); }
    bool operator==(const wxRichTextNoteInfo& info) const;

    /// Returns true if 'parameters' represents a pattern that matches the
    /// note. For example:
    /// *
    /// tags:"todo";content:"*warning*";author:"JS"
    bool Matches(const wxString& parameters) const;

    /// Match any tag, with wildcards
    bool MatchesTag(const wxString& pattern) const;

    /// Matches using comma-separated patterns
    static bool MatchAny(const wxString& value, const wxString& patterns);

    /// Parses the date/time
    static wxDateTime ParseDate(const wxString& dateStr);

    /// Formats the date/time in a palatable way
    static wxString FormatDate(const wxDateTime& date);

    wxString    m_text;
    wxString    m_author;
    wxString    m_initials;
    wxString    m_tags;
    wxString    m_date;
};

/*!
    @class wxRichTextNoteTemplate
 */

class wxRichTextNoteTemplate: public wxRichTextHTMLElementTemplate
{
    DECLARE_CLASS(wxRichTextNoteTemplate)
public:

    wxRichTextNoteTemplate() { Init(); }
    wxRichTextNoteTemplate(const wxRichTextNoteTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextNoteTemplate(*this); }

    void operator =(const wxRichTextNoteTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextNoteTemplate& obj);

    void Init();

// Override these

    /// Gets the default background colour for the field.
    virtual wxColour GetDefaultColour() const;

    /// Updates labels for the tag
    virtual void UpdateFieldLabels(wxRichTextSpecialObject& obj);

    /// Helper for inserting image and setting the URL, which may be all
    /// that some new object insertions require.
    virtual bool InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& sel, wxRichTextSpecialObject& obj, const wxRichTextAttr& attr = wxRichTextAttr());

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Returns @true if an editor can be shown for this type and object.
    /// NB: don't route this through wxRichTextObject::CanEditProperties or there will
    /// be a loop.
    virtual bool CanEditProperties(wxRichTextObject* obj) const;

    /// Returns @true if an editor should be shown after initial insertion.
    virtual bool CanEditPropertiesInitially(wxRichTextObject* WXUNUSED(obj)) const { return true; }

    /// Returns @true if a tooltip can be shown for this object.
    virtual bool CanShowTooltip(wxRichTextObject* obj) const;

    /// Returns tooltip HTML for this object.
    virtual wxString GetTooltipHTML(wxRichTextObject* obj, const wxColour& bgColour, const wxColour& fgColour) const;

    /// Returns @true if we want to mark content between opening and closing tags.
    virtual bool CanHighlightContent(wxRichTextObject* obj) const;

    /// Returns the extra attributes to add to content between opening and closing tags.
    virtual wxRichTextAttr GetContentHighlightAttributes(wxRichTextObject* WXUNUSED(obj)) const { return GetContentAttr(); }

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate text at this point?
    virtual bool CanGenerateText(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const;

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const;

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* obj) const;

    /// Get bookmarks defined by this object, if any
    virtual bool GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const;

// New functions

    /// Gets the defaults for a note object as a static function.
    static wxRichTextAttr GetStandardNoteAttributes();

    /// Sets/gets current author information
    static void SetCurrentAuthor(const wxString& author) { sm_currentAuthor = author; }
    static void SetCurrentInitials(const wxString& initials) { sm_currentInitials = initials; }
    static wxString GetCurrentAuthor() { return sm_currentAuthor; }
    static wxString GetCurrentInitials() { return sm_currentInitials; }

    // @true if we're generating format-specific comments, e.g. for ODT
    static bool GetGenerateSpecialCommentFormatting() { return sm_generateSpecialCommentFormatting; }
    static void SetGenerateSpecialCommentFormatting(bool b) { sm_generateSpecialCommentFormatting = b; }

protected:
    static wxString sm_currentAuthor;
    static wxString sm_currentInitials;

    // @true if we're generating format-specific comments, e.g. for ODT
    static bool sm_generateSpecialCommentFormatting;
};

#endif
    // wxUSE_RICHTEXT_ELEMENTS

#endif
    // _WX_RICHTEXTNOTE_H_
