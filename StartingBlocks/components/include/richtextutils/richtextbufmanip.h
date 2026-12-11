/////////////////////////////////////////////////////////////////////////////
// Name:        richtextbufmanip.h
// Purpose:     Rich text buffer manipulation utilities.
// Author:      Julian Smart
// Modified by:
// Created:     2010-06-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _ANTHEMION_RICHTEXTBUFMANIP_H_
#define _ANTHEMION_RICHTEXTBUFMANIP_H_

class wxRichTextBuffer;
class wxRichTextObjectAddressArray;
class wxRichTextFootnote;
class wxRichTextFootnoteArray;

// Flags for copying specifying data
enum { wxRichTextFootnote_CopyAll = 0x01, wxRichTextFootnote_CopyMode = 0x02 };

WX_DECLARE_STRING_HASH_MAP(wxString, wxRichTextStringHashMap);

// Storage for subobjects for Find & Replace

class wxRichTextSubObject
{
public:
    wxRichTextSubObject()
    {
        m_parentIdx = -1;
    }

    wxRichTextSubObject(const wxRichTextObjectAddress& address, int parentIdx)
    {
        m_address = address;
        m_parentIdx = parentIdx;
    }

    wxRichTextSubObject(const wxRichTextSubObject& subObj)
    {
        m_address = subObj.GetAddress();
        m_parentIdx = subObj.GetParentIdx();
    }

    void operator=(const wxRichTextSubObject& subObj)
    {
        SetAddress(subObj.GetAddress());
        m_parentIdx = subObj.GetParentIdx();
    }

    virtual ~wxRichTextSubObject()
    {
    }

    const wxRichTextObjectAddress& GetAddress() const { return m_address; }
    void SetAddress(const wxRichTextObjectAddress& address) { m_address = address; }

    int GetParentIdx() const { return m_parentIdx; }
    void SetParentIdx(int idx) { m_parentIdx = idx; }

    // The object's address: a footnote or other buffer object (currently, just footnotes)
    wxRichTextObjectAddress m_address;

    // The object parent's index within the array. If the parent is the top-level buffer, then
    // this is -1.
    int m_parentIdx;
};

WX_DECLARE_OBJARRAY(wxRichTextSubObject, wxRichTextSubObjectArray);

/*
    @class wxRichTextBufferManipulation

    Class with general-purpose buffer manipulation functions.
  
*/

enum GuillemetMode { GuillemetMode_None = 0, GuillemetMode_ThinNBSpace = 1, GuillemetMode_NormalNBSpace = 2, GuillemetMode_NoSpace = 3};

class wxRichTextBufferManipulation: public wxObject
{
DECLARE_CLASS(wxRichTextBufferManipulation)

public: 
    wxRichTextBufferManipulation() { Init(); }

    void Init() {}

    /// Delete automatically generated bookmarks
    static int DeleteAutoBookmarks(wxRichTextBuffer& buffer, const wxString& bookmarkId = wxEmptyString);

    /// Find all the bookmarks in a buffer
    static bool FindBookmarks(wxRichTextBuffer& buffer, wxArrayString& bookmarks, wxArrayString& context, bool getContext = true, wxRichTextObjectList* objectList = NULL,
        int* duplicateCount = NULL, bool includeDuplicates = false);

#ifdef wxHAVE_RICHTEXT2
    /// Finds all the bookmarks in a buffer, find address and range within the containing buffer;
    // if any are in footnotes, also include the address of the footnote object and the footnote range
    /// in footnoteAddresses and footnoteRanges.
    static bool FindBookmarksWithAddresses(wxRichTextBuffer& buffer, wxArrayString& bookmarks, wxArrayString& context, bool getContext,
        wxRichTextObjectAddressArray& addresses, wxRichTextRangeArray& ranges, 
        wxRichTextObjectAddressArray& footnoteAddresses, wxRichTextRangeArray& footnoteRanges, 
        int* duplicateCount = NULL, bool includeDuplicates = false, wxRichTextObject* footnoteObj = NULL);
#endif

    /// Find all the links in a buffer
    static bool FindLinks(wxRichTextBuffer& buffer, wxArrayString& links, wxArrayString& context, bool getContext = true, wxRichTextObjectList* objectList = NULL);

#ifdef wxHAVE_RICHTEXT2
    /// Find all the links in a buffer, with addresses
    static bool FindLinksWithAddresses(wxRichTextBuffer& buffer, wxArrayString& links, wxArrayString& context, bool getContext,
        wxRichTextObjectAddressArray& addresses, wxRichTextRangeArray& ranges, 
        wxRichTextObjectAddressArray& footnoteAddresses, wxRichTextRangeArray& footnoteRanges, 
        wxRichTextObject* footnoteObj = NULL);
#endif

#if wxHAVE_RICHTEXT2
    /// Find all the fields in a buffer
    static bool FindFields(wxRichTextBuffer& buffer, wxArrayString& fields, wxArrayString& context, bool getContext, wxRichTextObjectList* objectList);

    /// Find all the fields in a buffer, with addresses
    static bool FindFieldsWithAddresses(wxRichTextBuffer& buffer, wxArrayString& fields, wxArrayString& context, bool getContext,
        wxRichTextObjectAddressArray& addresses, wxRichTextRangeArray& ranges, 
        wxRichTextObjectAddressArray& footnoteAddresses, wxRichTextRangeArray& footnoteRanges, 
        wxRichTextObject* footnoteObj = NULL);

    /// Find all the elements in a buffer
    static bool FindElements(wxRichTextBuffer& buffer, wxArrayString& elements, wxArrayString& descriptions, wxRichTextObjectList* objectList);

    /// Find all the elements in a buffer, with addresses
    static bool FindElementsWithAddresses(wxRichTextBuffer& buffer, wxArrayString& elements, wxArrayString& descriptions,
        wxRichTextObjectAddressArray& addresses, wxRichTextRangeArray& ranges, 
        wxRichTextObjectAddressArray& footnoteAddresses, wxRichTextRangeArray& footnoteRanges, 
        wxRichTextObject* footnoteObj = NULL);
#endif

    /// Find the context for an object in a paragraph
    static wxString GetContextForParagraphObject(wxRichTextParagraph* para, wxRichTextObject* obj);

    /// Add a heading to the buffer
    static bool AddHeading(const wxString& title, const wxString& headingStyle, const wxString& bookmark, wxRichTextBuffer& buffer);

    /// Add a paragraph with some text and the given style
    static wxRichTextParagraph* AddParagraph(wxRichTextBuffer& buffer, const wxString& text, const wxString& style);

    /// Convert plain text to XHTML-friendly text
    static wxString TextToXHTML(const wxString& text);

    /// Combine the attributes from the given style (if any) with the
    /// given attributes, and return the appropriate style.
    static bool GetSuitableCharacterStyle(wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet, wxRichTextAttr& attr, const wxString& styleName, bool createdNewStyle);

    /// Extract curly-bracketed text in this paragraph from this point, to a paragraph object.
    static bool ExtractBracketedArgument(const wxRichTextParagraph& sourcePara, wxRichTextParagraph& destPara,
        wxRichTextObjectList::compatibility_iterator objectNodeFrom, const wxString& openBracket = wxT("{"), const wxString& closeBracket = wxT("}"));

    /// Eat space returning the index of the character after the space
    static void EatSpace(const wxString& text, int& i);

    /// Eat text returning the index of the last non-space character
    static void EatText(const wxString& text, int& i);

    /// Same as above but periods are allowed in the text
    static void EatTextAndPeriods(const wxString& text, int& i);

    /// Apply soft hyphens to words. This obviously doesn't work if styling has split a word
    /// into multiple text objects.
    static void DoSoftHyphenation(wxString& text, wxRichTextStringHashMap* softHyphenationTable);

    /// Apply abbreviation table, inserting a non-breaking space after the abbreviation.
    /// We assume that the abbreviation and the space after is wholly contained in the string.
    static void DoAbbreviations(wxString& text, wxRichTextStringHashMap* softHyphenationTable);

    /// Process guillemets by inserting non-breaking spaces - normal or narrow.
    static void ProcessGuillemets(GuillemetMode mode, wxString& text);

    /// Subobject manipulation

    /// Find all subobjects in the top-level container. Find footnote objects too if array pointer is passed.
    static int FindSubObjects(wxRichTextParagraphLayoutBox& container, wxRichTextSubObjectArray& objects, wxRichTextFootnoteArray* footnotes = NULL);

    /// Find the subobject in the top-level container. BUT may be a nested subobject!! TODO
    static wxRichTextObject* GetSubObject(wxRichTextBuffer& tempBuffer, wxRichTextParagraphLayoutBox& container, int subObjectIdx, wxRichTextSubObjectArray& objects);

    /// Find the subobject in the top-level container.
    static wxRichTextObject* GetTopLevelSubObject(wxRichTextParagraphLayoutBox& container, int subObjectIdx, wxRichTextSubObjectArray& objects);

    /// Find the subobject in the top-level container using an address
    static wxRichTextObject* GetTopLevelSubObject(wxRichTextParagraphLayoutBox& container, const wxRichTextObjectAddress& address);

    /// Given a top-level container, get the object that is at subObjectIdx by means of the addresses, and if necessary
    /// by copying the parent of the object to the temporary buffer if it's nested.
    static wxRichTextObject* GetSubObjectByAddress(wxRichTextBuffer& tempBuffer, wxRichTextParagraphLayoutBox& container, wxRichTextSubObjectArray& objects, int subObjectIdx);

    /// Apply the source buffer and footnote info given an arrage of objects, index of the subobject and the top-level buffer.
    /// Should work whether the subobject is at the top-level or not.
    /// actualObjectToReplace can be the top-level object or it can be NULL, depending on whether
    /// you want to make changes in a copy of the content (pass the top-level object), or in the original buffer (pass NULL).
    static bool ApplySourceBufferToNestedObject(wxRichTextBuffer& sourceBuffer, wxRichTextFootnote* footnoteInfo, wxRichTextBuffer& parentBuffer, wxRichTextObject* actualObjectToReplace, wxRichTextSubObjectArray& objects, int subObjectIdx, int footnoteCopyFlags = wxRichTextFootnote_CopyAll);

    /// Pass the address array for identifying the position in the buffer hierarchy.
    static bool ApplySourceBufferToNestedObject(wxRichTextBuffer& sourceBuffer, wxRichTextFootnote* footnoteInfo, wxRichTextBuffer& parentBuffer, wxRichTextObject* actualObjectToReplace, const wxRichTextObjectAddressArray& addresses, int footnoteCopyFlags = wxRichTextFootnote_CopyAll);

    /// Apply the source buffer (actually should make it optionally whole footnote info) to footnote in hierarchy
    static bool DoApplySourceBufferToNestedObject(wxRichTextBuffer& sourceBuffer, wxRichTextFootnote* footnoteInfo, wxRichTextBuffer& parentBuffer, wxRichTextObject* actualObjectToReplace, const wxRichTextObjectAddressArray& addresses, int idx, int footnoteCopyFlags = wxRichTextFootnote_CopyAll);

#ifdef __WXDEBUG__
    static wxString GetAddressString(const wxRichTextObjectAddress& addr);
    static void LogAddresses(const wxRichTextObjectAddressArray& addresses);
    static void LogSubObjectAddresses(const wxRichTextSubObjectArray& objects);
#endif
};

#endif
    // _ANTHEMION_RICHTEXTBUFMANIP_H_

