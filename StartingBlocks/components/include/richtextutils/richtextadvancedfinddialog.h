/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfinddialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     22/04/2013 11:17:06
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTADVANCEDFINDDIALOG_H_
#define _RICHTEXTADVANCEDFINDDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "wx/dynarray.h"
#include "uiutils/uicustomization.h"
#include "wx/richtext/richtextbuffer.h"
#include "wx/regex.h"
#include "richtextutils/richtextcontainer.h"
#include "richtextutils/richtextadvancedattr.h"
#include "uiutils/htmllistboxex.h"
#include "uiutils/scrollingdialog.h"

class pxRichTextDocument;
class wxRichTextAdvancedFindPreset;
class wxRichTextAdvancedFindPresets;
class wxRichTextAdvancedFindPresetCollectionSource;
class wxRichTextAdvancedFindDialog;
class wxGeneralPurposeStringHashMap;
class wxRichTextAdvancedFindDialogCustomizations;

// On Mac, need to process Enter in the Find control, otherwise
// can't use Enter to initiate the Find.
#ifdef __WXMAC__
#define FIND_CONTROL_EXTRA_STYLES wxTE_PROCESS_ENTER
#else
#define FIND_CONTROL_EXTRA_STYLES 0
#endif

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxRichTextAdvancedFindPresetLibraryChoice;
class wxRichTextAdvancedFindPresetListBox;
////@end forward declarations

/*
    @class wxRichTextAdvancedFindData

    Holds the data passed to the functions that will do the actual search and/or replace.
    
    Would we be better served with a registry of items? Advantages:
    
    * wouldn't run out of flags
    * would have description centralised
    * could have API for detecting whether the element is present, instead of ad hoc code, making it more extensible

    Also, we should probably allow the user to select individual attributes using font/paragraph dialog, for
    both search and replace.

    Also (later) regex, if the wxWidgets implementation allows us to determine the match position adequately.

    Consider using similar method of describing certain special characters as per Word.
    E.g. ^d
    But I'm not sure we need this when we can store it as a flag (or enabled registry element).
    
    Could store as an array of strings which map to registry elements.

    Or, save as individual bool values.

*/

class wxRichTextAdvancedFindData
{
public:
    typedef enum
    {
        wxRichTextFindReplace_SearchText =                      0x00000001,
        wxRichTextFindReplace_ReplaceText =                     0x00000002,

        wxRichTextFindReplace_SearchParagraphStyle =            0x00000004,
        wxRichTextFindReplace_ReplaceParagraphStyle =           0x00000008,

        wxRichTextFindReplace_SearchCharacterStyle =            0x00000010,
        wxRichTextFindReplace_ReplaceCharacterStyle =           0x00000020,

        wxRichTextFindReplace_SearchPageBreak =                 0x00000040,
        wxRichTextFindReplace_SearchNoPageBreak =               0x00000080,
        wxRichTextFindReplace_ReplacePageBreak =                0x00000100,
        wxRichTextFindReplace_ReplaceNoPageBreak =              0x00000200,

        wxRichTextFindReplace_SearchLineBreak =                 0x00000400,
        wxRichTextFindReplace_SearchNoLineBreak =               0x00000800,
        wxRichTextFindReplace_ReplaceNoLineBreak =              0x00001000,

        wxRichTextFindReplace_SearchBookmark =                  0x00002000,
        wxRichTextFindReplace_ReplaceNoBookmark =               0x00004000,

        wxRichTextFindReplace_SearchURL =                       0x00008000,
        wxRichTextFindReplace_ReplaceNoURL =                    0x00010000,

#if 0
        // Images, footnotes, etc?
        wxRichTextFindReplace_SearchImage =                     0x00020000,
        wxRichTextFindReplace_SearchFootnote =                  0x00040000,
        wxRichTextFindReplace_SearchIndexEntry =                0x00080000,
#endif
        wxRichTextFindReplace_SearchObjects =                   0x00020000,

        wxRichTextFindReplace_SearchListStyle =                 0x00040000,
        wxRichTextFindReplace_ReplaceListStyle =                0x00080000,

        wxRichTextFindReplace_SearchCharacterAttributes =       0x00100000,
        wxRichTextFindReplace_SearchParagraphAttributes =       0x00200000,
        wxRichTextFindReplace_ReplaceCharacterAttributes =      0x00400000,
        wxRichTextFindReplace_ReplaceParagraphAttributes =      0x00800000,

        wxRichTextFindReplace_RemoveCharacterAttributes =       0x01000000,
        wxRichTextFindReplace_RemoveParagraphAttributes =       0x02000000,

        wxRichTextFindReplace_SearchCharacterAttributesPresent = 0x04000000,
        wxRichTextFindReplace_SearchParagraphAttributesPresent = 0x08000000,

        wxRichTextFindReplace_SearchBoxStyle =                   0x10000000,
        wxRichTextFindReplace_ReplaceBoxStyle =                  0x20000000,

        wxRichTextFindReplace_Last =                            0x80000000
    
    } wxRichTextFindReplaceFlags ;

    typedef enum
    {
        wxRichTextFindReplace_ReplaceBuffer =                   0x00000001,

        wxRichTextFindReplaceAdvanced_Last =                    0x80000000
    
    } wxRichTextFindReplaceAdvancedFlags ;

    typedef enum
    {
        // Images, footnotes, etc?
        wxRichTextFindReplace_ObjectImage =                     0x00000001,
        wxRichTextFindReplace_ObjectFootnote =                  0x00000002,
        wxRichTextFindReplace_ObjectIndexEntry =                0x00000004,
        wxRichTextFindReplace_ObjectTable =                     0x00000008,
        wxRichTextFindReplace_ObjectBox =                       0x00000010,
        wxRichTextFindReplace_ObjectComment =                   0x00000020,
        wxRichTextFindReplace_ObjectCondition =                 0x00000040,
        wxRichTextFindReplace_ObjectMediaObject =               0x00000080,
        wxRichTextFindReplace_ObjectRule =                      0x00000100,
        wxRichTextFindReplace_ObjectLast =                      0x80000000
    
    } wxRichTextFindObjectFlags ;

    wxRichTextAdvancedFindData() { Init(); }
    wxRichTextAdvancedFindData(const wxRichTextAdvancedFindData& data) { Init(); Copy(data); }
    ~wxRichTextAdvancedFindData();

    void Init();
    void operator=(const wxRichTextAdvancedFindData& data) { Copy(data); }
    bool operator==(const wxRichTextAdvancedFindData& data) const;
    void Copy(const wxRichTextAdvancedFindData& data);
    void CopyNoHistory(const wxRichTextAdvancedFindData& data);

    // Resets the search parameters, but not search history
    void ResetSearch();

    // Returns a list of selected options that we can display
    wxString GetOptionDescription(bool replace) const;
    
    void SetFlags(long flags) { m_flags = flags; }
    bool HasFlag(long flag) const { return (m_flags & flag) != 0; }

    void SetAdvancedFlags(long flags) { m_advancedFlags = flags; }
    bool HasAdvancedFlag(long flag) const { return (m_advancedFlags & flag) != 0; }

    // Objects to search for
    long GetObjectFlags() const { return m_objectFlags; }
    void SetObjectFlags(long flags) { m_objectFlags = flags; }
    bool HasObjectFlag(long flag) const { return (m_objectFlags & flag) != 0; }

    // Are we finding text?
    bool FindingText() const;

    // Are we finding a special element such as a style, bookmark, etc?
    bool FindingSpecial() const;

    // Are we finding a style?
    bool FindingStyle() const;

    // Are we finding attributes?
    bool FindingAttributes() const;

    // Are we finding a paragraph style?
    bool FindingParagraphStyle() const { return HasFlag(wxRichTextFindReplace_SearchParagraphStyle); }

    // Are we finding a character style?
    bool FindingCharacterStyle() const { return HasFlag(wxRichTextFindReplace_SearchCharacterStyle); }

    // Are we finding a list style?
    bool FindingListStyle() const { return HasFlag(wxRichTextFindReplace_SearchListStyle); }

    // Are we finding a box style?
    bool FindingBoxStyle() const { return HasFlag(wxRichTextFindReplace_SearchBoxStyle); }

    // Are we finding paragraph attributes?
    bool FindingParagraphAttributes() const { return HasFlag(wxRichTextFindReplace_SearchParagraphAttributes); }

    // Are we finding character attributes?
    bool FindingCharacterAttributes() const  { return HasFlag(wxRichTextFindReplace_SearchCharacterAttributes); }

    // Are we finding paragraph attributes' presence?
    bool FindingParagraphAttributesPresent() const { return HasFlag(wxRichTextFindReplace_SearchParagraphAttributesPresent); }

    // Are we finding character attributes' presence?
    bool FindingCharacterAttributesPresent() const  { return HasFlag(wxRichTextFindReplace_SearchCharacterAttributesPresent); }

    // Are we finding something that needs object-by-object testing, such
    // as character style, box style, bookmark, etc.?
    bool FindingObjectCriteria() const;

    // Are we finding anything at all?
    bool FindingAnything() const;

    // Are we replacing anything at all?
    bool ReplacingAnything() const;

    // Are we replacing text?
    bool ReplacingText() const;

    // Are we replacing a special element such as a style, bookmark, etc?
    bool ReplacingSpecial() const;

    // Are we replacing a paragraph style?
    bool ReplacingParagraphStyle() const { return HasFlag(wxRichTextFindReplace_ReplaceParagraphStyle); }

    // Are we replacing a character style?
    bool ReplacingCharacterStyle() const { return HasFlag(wxRichTextFindReplace_ReplaceCharacterStyle); }

    // Are we replacing a list style?
    bool ReplacingListStyle() const { return HasFlag(wxRichTextFindReplace_ReplaceListStyle); }

    // Are we replacing a box style?
    bool ReplacingBoxStyle() const { return HasFlag(wxRichTextFindReplace_ReplaceBoxStyle); }

    // Are we replacing paragraph attributes?
    bool ReplacingParagraphAttributes() const { return HasFlag(wxRichTextFindReplace_ReplaceParagraphAttributes); }

    // Are we replacing character attributes?
    bool ReplacingCharacterAttributes() const { return HasFlag(wxRichTextFindReplace_ReplaceCharacterAttributes); }

    // Are we applying a page break?
    bool ReplacingPageBreak() const { return HasFlag(wxRichTextFindReplace_ReplacePageBreak); }

    // Are we applying no page break?
    bool ReplacingNoPageBreak() const { return HasFlag(wxRichTextFindReplace_ReplaceNoPageBreak); }

    // Are we removing paragraph attributes?
    bool RemovingParagraphAttributes() const { return HasFlag(wxRichTextFindReplace_RemoveParagraphAttributes); }

    // Are we removing character attributes?
    bool RemovingCharacterAttributes() const { return HasFlag(wxRichTextFindReplace_RemoveCharacterAttributes); }

    // Are we replacing with a buffer?
    bool ReplacingBuffer() const { return HasAdvancedFlag(wxRichTextFindReplace_ReplaceBuffer); }

    // Character search attributes.
    const wxRichTextAttr& GetCharacterSearchAttributes() const { return m_searchCharacterAttr; }
    wxRichTextAttr& GetCharacterSearchAttributes() { return m_searchCharacterAttr; }

    // Paragraph search attributes.
    const wxRichTextAttr& GetParagraphSearchAttributes() const { return m_searchParagraphAttr; }
    wxRichTextAttr& GetParagraphSearchAttributes() { return m_searchParagraphAttr; }

    // Character removal attributes.
    const wxRichTextAttr& GetCharacterRemoveAttributes() const { return m_removeCharacterAttr; }
    wxRichTextAttr& GetCharacterRemoveAttributes() { return m_removeCharacterAttr; }

    // Paragraph removal attributes.
    const wxRichTextAttr& GetParagraphRemoveAttributes() const { return m_removeParagraphAttr; }
    wxRichTextAttr& GetParagraphRemoveAttributes() { return m_removeParagraphAttr; }

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    // Advanced paragraph search attributes.
    const wxRichTextAdvancedAttr& GetParagraphSearchAdvancedAttributes() const { return m_searchParagraphAdvancedAttr; }
    wxRichTextAdvancedAttr& GetParagraphSearchAdvancedAttributes() { return m_searchParagraphAdvancedAttr; }

    // Advanced paragraph removal attributes.
    const wxRichTextAdvancedAttr& GetParagraphRemoveAdvancedAttributes() const { return m_removeParagraphAdvancedAttr; }
    wxRichTextAdvancedAttr& GetParagraphRemoveAdvancedAttributes() { return m_removeParagraphAdvancedAttr; }
#endif

#if 0
    /// When searching and replacing globally, check document tags

    const wxString& GetDocumentsToIncludeTags() const { return m_documentsToIncludeTags; }
    void SetDocumentsToIncludeTags(const wxString& tags) { m_documentsToIncludeTags = tags; }

    const wxString& GetDocumentsToExcludeTags() const { return m_documentsToExcludeTags; }
    void SetDocumentsToExcludeTags(const wxString& tags) { m_documentsToExcludeTags = tags; }
#endif

#if wxHAVE_RICHTEXT2
    // Further properties for searching for specific comment tags, bookmark names etc.
    const wxRichTextProperties& GetSearchProperties() const { return m_searchProperties; }
    wxRichTextProperties& GetSearchProperties() { return m_searchProperties; }
#endif

    wxRichTextBuffer* GetReplaceBuffer() const { return m_replaceBuffer; }

    wxRichTextStyleSheet* GetReplaceBufferStyleSheet() const { return m_replaceBufferStyleSheet; }

    // Load search/replace history
    bool LoadHistory(const wxString& filename);

    // Save search/replace history
    bool SaveHistory(const wxString& filename);

    // Clear search/replace history
    bool ClearHistory();

    // Add to search history
    bool AddToSearchHistory(const wxString& term);

    // Add to replace history
    bool AddToReplaceHistory(const wxString& term);

    // Process the search and replace text to remove symbolic representations.
    // Also set flags appropriately and compile regex if necessary.
    bool ProcessText(bool isReplace);

    // Do the translation
    wxString DoProcessText(const wxString& text, bool removeAccents);

    wxString        m_searchText;
    wxString        m_replaceText;

    // These are processed, converting symbol names to Unicode etc.
    wxString        m_processedSearchText;
    wxString        m_processedReplaceText;

    wxString        m_searchCharacterStyle;
    wxString        m_searchParagraphStyle;

    wxString        m_searchListStyle;
    wxString        m_searchBoxStyle;

    wxString        m_replaceCharacterStyle;
    wxString        m_replaceParagraphStyle;
    
    wxString        m_replaceListStyle;
    wxString        m_replaceBoxStyle;

    wxRichTextAttr  m_searchCharacterAttr;
    wxRichTextAttr  m_searchParagraphAttr;
    wxRichTextAttr  m_replaceCharacterAttr;
    wxRichTextAttr  m_replaceParagraphAttr;
    wxRichTextAttr  m_removeCharacterAttr;
    wxRichTextAttr  m_removeParagraphAttr;

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxRichTextAdvancedAttr  m_searchParagraphAdvancedAttr;
    wxRichTextAdvancedAttr  m_replaceParagraphAdvancedAttr;
    wxRichTextAdvancedAttr  m_removeParagraphAdvancedAttr;
#endif

    bool            m_matchCase;
    bool            m_matchWholeWord;
    bool            m_matchRegEx;
    bool            m_matchAccents;
    bool            m_autoFindNext; // whether to find the next match after clicking Replace
    bool            m_promptToSearchInNextDocument;
    bool            m_takeFindTextFromSelection;

    wxRegEx         m_regex;
    
    long            m_flags;
    long            m_advancedFlags;

    // Objects to search for
    long            m_objectFlags;

    wxArrayString   m_searchHistory;
    wxArrayString   m_replaceHistory;

    /// When searching and replacing globally, check document tags
    //wxString        m_documentsToIncludeTags;
    //wxString        m_documentsToExcludeTags;

    // Subexpression matches as returned by GetMatch
    wxArrayString   m_regexMatches;

#if wxHAVE_RICHTEXT2
    // Further properties for searching for specific comment tags, bookmark names etc.
    wxRichTextProperties    m_searchProperties;
#endif

    wxRichTextBuffer*       m_replaceBuffer;
    wxRichTextStyleSheet*   m_replaceBufferStyleSheet;
};

#define wxRICHTEXTADVANCED_MAX_SEARCH_HISTORY 50

#define wxRichTextFindReplace_SearchMask \
       (wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchText |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchParagraphStyle |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchCharacterStyle |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchListStyle |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchBoxStyle |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchPageBreak |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchNoPageBreak |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchLineBreak |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchNoLineBreak |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchBookmark |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchURL |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchObjects |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchCharacterAttributes |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchParagraphAttributes |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchCharacterAttributesPresent |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchParagraphAttributesPresent \
       )

#if 0
wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchImage |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchFootnote |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_SearchIndexEntry
#endif

#define wxRichTextFindReplace_ReplaceMask \
       (wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceText |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceParagraphStyle |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceCharacterStyle |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceListStyle |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceBoxStyle |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplacePageBreak |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceNoPageBreak |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceNoLineBreak |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceNoBookmark |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceNoURL |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceCharacterAttributes |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceParagraphAttributes |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_RemoveCharacterAttributes |\
        wxRichTextAdvancedFindData::wxRichTextFindReplace_RemoveParagraphAttributes \
       )

#define wxRichTextFindReplace_AdvancedReplaceMask \
       (wxRichTextAdvancedFindData::wxRichTextFindReplace_ReplaceBuffer)

/*
    @class wxRichTextAdvancedFindCustomData

    Custom user interface data such as extra symbols that can be inserted.
    
*/

class wxRichTextAdvancedFindCustomData
{
public:
    wxRichTextAdvancedFindCustomData() { Init(); }
    wxRichTextAdvancedFindCustomData(const wxRichTextAdvancedFindCustomData& data) { Copy(data); }

    void Init();
    void operator=(const wxRichTextAdvancedFindCustomData& data) { Copy(data); }
    void Copy(const wxRichTextAdvancedFindCustomData& data);

    void SetCustomSymbols(const wxArrayString& names, const wxArrayString& values) { m_customSymbolNames = names; m_customSymbolValues = values; }

    const wxArrayString& GetCustomSymbolNames() const { return m_customSymbolNames; }
    const wxArrayString& GetCustomSymbolValues() const { return m_customSymbolValues; }

    wxString GetCustomSymbolName(size_t i) const { return m_customSymbolNames[i]; }
    wxString GetCustomSymbolValue(size_t i) const { return m_customSymbolValues[i]; }

    size_t GetCustomSymbolCount() const { return m_customSymbolNames.GetCount(); }

    void AddCustomSymbol(const wxString& name, const wxString& value);

    void ClearCustomSymbols();

    wxArrayString   m_customSymbolNames;
    wxArrayString   m_customSymbolValues;
};

/*!
 * wxRichTextAdvancedFindDialogHelperBase class declaration, with
 * functionality used by dialogs that edit search options
 */

class wxRichTextAdvancedFindDialogHelperBase: public wxEvtHandler
{    
    DECLARE_CLASS( wxRichTextAdvancedFindDialogHelperBase )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextAdvancedFindDialogHelperBase() { Init(); }

    /// Destructor
    ~wxRichTextAdvancedFindDialogHelperBase();

    /// Initialises member variables
    void Init();

    /// Gets the dialog
    wxDialog* GetDialog() const { return m_dialog; }
    void SetDialog(wxDialog* dialog) { m_dialog = dialog; }

    /// Add/refresh style names from sheet
    virtual void AddStyleNames(wxRichTextStyleSheet* sheet);

    /// Called when user clicks on 'only in document' or the dialog
    /// initialises
    virtual wxArrayString GetStyleStrings(bool WXUNUSED(onlyInDocument)) { return wxArrayString(); }

    const wxArrayString& GetParagraphStyles() const { return m_paragraphStyles; }
    void SetParagraphStyles(const wxArrayString& styles) { m_paragraphStyles = styles; }

    const wxArrayString& GetCharacterStyles() const { return m_characterStyles; }
    void SetCharacterStyles(const wxArrayString& styles) { m_characterStyles = styles; }

    const wxArrayString& GetListStyles() const { return m_listStyles; }
    void SetListStyles(const wxArrayString& styles) { m_listStyles = styles; }

    const wxArrayString& GetBoxStyles() const { return m_boxStyles; }
    void SetBoxStyles(const wxArrayString& styles) { m_boxStyles = styles; }

    /// Get the find data
    virtual wxRichTextAdvancedFindData* GetData() = 0;
    
    /// Get custom find data such as extra symbols
    virtual wxRichTextAdvancedFindCustomData* GetCustomData() = 0;

    /// Describe format/special search/replace options
    virtual void DescribeFormat();

    /// Gets the search control
    virtual wxComboBox* GetSearchCtrl() = 0;

    /// Gets the replace control
    virtual wxComboBox* GetReplaceCtrl() = 0;

    /// Gets the advanced search control
    virtual wxTextCtrl* GetAdvancedSearchCtrl() = 0;

    /// Gets the advanced replace control
    virtual wxTextCtrl* GetAdvancedReplaceCtrl() = 0;

    /// Click on Add (Additional Find Critera)
    virtual void AddAdditionalFindCriteria();

    /// Click on Clear (Additional Find Critera)
    virtual void ClearAdditionalFindCriteria();

    /// Click on Add (Additional Replace Critera)
    virtual void AddAdditionalReplaceCriteria();

    /// Click on Clear (Additional Replace Critera)
    virtual void ClearAdditionalReplaceCriteria();

    // Context menu commands

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_STYLE
    void OnMenuSearchCharacterStyle(wxCommandEvent& event);
    
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_STYLE
    void OnMenuSearchParagraphStyle(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_LIST_STYLE
    void OnMenuSearchListStyle(wxCommandEvent& event);
    
    // wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX_STYLE
    void OnMenuSearchBoxStyle(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_STYLE
    void OnMenuReplaceCharacterStyle(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_STYLE
    void OnMenuReplaceParagraphStyle(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_LIST_STYLE
    void OnMenuReplaceListStyle(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_BOX_STYLE
    void OnMenuReplaceBoxStyle(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_BUFFER
    void OnMenuReplaceBuffer(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES
    void OnMenuSearchCharacterAttributes(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES
    void OnMenuSearchParagraphAttributes(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_ATTRIBUTES
    void OnMenuReplaceCharacterAttributes(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES_PRESENT
    void OnMenuSearchCharacterAttributesPresent(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES_PRESENT
    void OnMenuSearchParagraphAttributesPresent(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_ATTRIBUTES
    void OnMenuReplaceParagraphAttributes(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REMOVE_CHARACTER_ATTRIBUTES
    void OnMenuRemoveCharacterAttributes(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REMOVE_PARAGRAPH_ATTRIBUTES
    void OnMenuRemoveParagraphAttributes(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_PAGE_BREAK
    void OnMenuSearchPageBreak(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_NO_PAGE_BREAK
    void OnMenuSearchNoPageBreak(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_PAGE_BREAK
    void OnMenuReplacePageBreak(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_PAGE_BREAK
    void OnMenuReplaceNoPageBreak(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_LINE_BREAK
    void OnMenuSearchLineBreak(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_NO_LINE_BREAK
    void OnMenuSeachNoLineBreak(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_LINE_BREAK
    void OnMenuReplaceNoLineBreak(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_BOOKMARK
    void OnMenuSeachBookmark(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_BOOKMARK
    void OnMenuReplaceNoBookmark(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_URL
    void OnMenuSearchURL(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_URL
    void OnMenuReplaceNoURL(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_IMAGE
    void OnMenuSearchImage(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_FOOTNOTE
    void OnMenuSearchFootnote(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_INDEX_ENTRY
    void OnMenuSeachIndexEntry(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_TABLE
    void OnMenuSearchTable(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX
    void OnMenuSearchBox(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_CONDITION
    void OnMenuSearchCondition(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_COMMENT
    void OnMenuSearchComment(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_MEDIA_OBJECT
    void OnMenuSearchMediaObject(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_RULE
    void OnMenuSearchRule(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_SYMBOL
    void OnMenuSearchSymbol(wxCommandEvent& event);
        
    // wxID_RICHTEXTADVANCEDFIND_REPLACE_SYMBOL
    void OnMenuReplaceSymbol(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_SEARCH_SYMBOL
    void OnMenuSearchTab(wxCommandEvent& event);

    // wxID_RICHTEXTADVANCEDFIND_REPLACE_EMPTY
    void OnMenuReplaceEmpty(wxCommandEvent& event);

    // Custom
    void OnSearchCustomSymbol(wxCommandEvent& event);
    void OnReplaceCustomSymbol(wxCommandEvent& event);

    wxArrayString                   m_paragraphStyles;
    wxArrayString                   m_characterStyles;
    wxArrayString                   m_listStyles;
    wxArrayString                   m_boxStyles;

    wxDialog*                       m_dialog;
};

/*!
 * wxRichTextAdvancedFindDialogHelper implements the helper for this particular
 * find dialog.
 */
class wxRichTextAdvancedFindDialog;
class wxRichTextAdvancedFindDialogHelper: public wxRichTextAdvancedFindDialogHelperBase
{    
    DECLARE_CLASS( wxRichTextAdvancedFindDialogHelper )

public:
    /// Constructors
    wxRichTextAdvancedFindDialogHelper() { Init(); }

    /// Initialises member variables
    void Init() { m_findDialog = NULL; }

    /// Gets/sets the find dialog
    wxRichTextAdvancedFindDialog* GetFindDialog() const { return m_findDialog; }
    void SetFindDialog(wxRichTextAdvancedFindDialog* dialog);

    /// Get the find data
    virtual wxRichTextAdvancedFindData* GetData();
    
    /// Get custom find data such as extra symbols
    virtual wxRichTextAdvancedFindCustomData* GetCustomData();

    /// Gets the search control
    virtual wxComboBox* GetSearchCtrl();

    /// Gets the replace control
    virtual wxComboBox* GetReplaceCtrl();

    /// Gets the advanced search control
    virtual wxTextCtrl* GetAdvancedSearchCtrl();

    /// Gets the advanced replace control
    virtual wxTextCtrl* GetAdvancedReplaceCtrl();

    wxRichTextAdvancedFindDialog* m_findDialog;
};

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_TITLE _("Find and Replace")
#define SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_IDNAME ID_RICHTEXTADVANCEDFINDDIALOG
#define SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextAdvancedFindDialog class declaration
 */

class wxRichTextAdvancedFindDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextAdvancedFindDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextAdvancedFindDialog();
    wxRichTextAdvancedFindDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDDIALOG_STYLE );

    /// Destructor
    ~wxRichTextAdvancedFindDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Sets the internal data according to the current control state
    bool FillData(bool isReplace);
    
    /// Describe format/special search/replace options
    void DescribeFormat();

    /// Add/refresh style names from sheet
    void AddStyleNames(wxRichTextStyleSheet* sheet);

    /// Data transfer
    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

    // Do data transfer except showing presets, more, etc.
    bool DoTransferDataToWindow();

    /// Calls OnFind
    virtual void Find();

    /// Can we Find?
    virtual bool CanFind() const;

    /// Calls OnReplace
    virtual void Replace();

    /// Calls OnReplaceAll
    virtual void ReplaceAll();

    /// Called when the Find button is clicked
    virtual void OnFind(wxRichTextAdvancedFindData& WXUNUSED(data)) { }

    /// Called when the Replace button is clicked
    virtual void OnReplace(wxRichTextAdvancedFindData& WXUNUSED(data)) { }

    /// Called when the Replace All button is clicked
    virtual void OnReplaceAll(wxRichTextAdvancedFindData& WXUNUSED(data)) { }
    
    /// Called when the Further Options button is clicked
    virtual void OnFurtherOptions(wxRichTextAdvancedFindData& WXUNUSED(data)) { }

    /// Are further options supported?
    virtual bool HasFurtherOptions() const { return false; }
    
    /// Called when user clicks on 'only in document' or the dialog
    /// initialises
    virtual wxArrayString GetStyleStrings(bool WXUNUSED(onlyInDocument)) { return wxArrayString(); }

    /// Called when editing or using presets.
    wxRichTextAdvancedFindPresets* GetPresets() const;

    /// Sets and gets object that will provide information for editing presets.
    /// The find dialog will delete this in its destructor.
    wxRichTextAdvancedFindPresetCollectionSource* GetSource() const { return m_source; }
    void SetSource(wxRichTextAdvancedFindPresetCollectionSource* source) { m_source = source; }

#if 0
    /// Called after presets have been edited, so the application has a chance to save them.
    /// By default, calls the PresetsEdited function of the source object.
    virtual void OnPresetsEdited();
#endif

    /// Called to manage the presets. Has successfully edited the presets if returns true.
    virtual bool ManagePresets();

    /// Applies a preset and optionally starts finding.
    virtual bool ApplyPreset(const wxRichTextAdvancedFindPreset& preset, bool startFind);

    /// Applies a preset and starts replacing all.
    virtual bool ApplyPresetReplaceAll(const wxRichTextAdvancedFindPreset& preset);

    /// Override to go to the start of the whole project.
    virtual bool GoToProjectStart() { return false; }

    /// Override to go to start of the current document.
    virtual bool GoToDocumentStart() { return false; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    void SetFindText(const wxString& findText);
    wxString GetFindText() const;
    
    void SetReplaceText(const wxString& replaceText);
    wxString GetReplaceText() const;

    void SetStatusText(const wxString& statusText);
    void SetCurrentStyleText(const wxString& statusText);

    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }
    bool IsReadOnly() const { return m_readOnly; }

    wxRichTextAdvancedFindData& GetData() { return m_data; }
    const wxRichTextAdvancedFindData& GetData() const { return m_data; }
    void SetData(const wxRichTextAdvancedFindData& data) { m_data = data; }

    /// Set/get advanced options showing status
    bool GetShowMore() const { return m_showMore; }
    void SetShowMore(bool more) { m_showMore = more; }
    
    /// Show the advanced options panel
    void ShowMore(bool showMore);

    /// Set/get presets showing status
    bool GetShowPresets() const { return m_showPresets; }
    void SetShowPresets(bool show) { m_showPresets = show; }

    /// Update the presets display, e.g. when something in the application changes.
    void UpdatePresets();
    
    /// Show the presets panel
    void ShowPresets(bool show);

    /// Set/get menu button showing status
    bool GetShowMenuButton() const { return m_showMenuButton; }
    void SetShowMenuButton(bool show) { m_showMenuButton = show; }
    /// Show the optional menu button
    void ShowMenuButton(bool show);
    
    // A bitlist of m_advancedFlags options
    static long GetShowAdvancedOptions() { return sm_showAdvancedOptions; }
    static void SetShowAdvancedOptions(long options) { sm_showAdvancedOptions = options; }

    /// Add to search history
    bool AddToSearchHistory(const wxString& term);

    /// Add to replace history
    bool AddToReplaceHistory(const wxString& term);
    
    /// Show or hide the rich text control
    void ShowRichTextCtrl(bool show);

    /// Is the rich text control showing?
    bool IsRichTextCtrlShown() const;

    /// Hide the rich text control if this document is the one being used
    void HideRichTextCtrlForDocument(pxRichTextDocument* doc);

    /// Current object id, so we don't load it repeatedly
    const wxString& GetCurrentSubObjectId() const { return m_currentSubObjectId; }
    void SetCurrentSubObjectId(const wxString& id) { m_currentSubObjectId = id; }

    /// Create a suitable container window
    virtual wxRichTextEditorContainerWindow* CreateContainerWindow();
    
    /// Create a suitable rich text control
    wxRichTextCtrl* CreateRichTextCtrl(wxWindow* parent) const;

    /// Get the rich text control associated with the container
    wxRichTextCtrl* GetRichTextCtrl() const { return GetRichTextContainer()->GetRichTextCtrl(); }

    /// Get the rich text from the control.
    bool GetRichText(wxRichTextBuffer& buffer);
    
    /// Copy the rich text buffer to the control
    bool SetRichText(const wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet);

    /// Get the rich text container
    wxRichTextEditorContainerWindow* GetRichTextContainer() const { return m_containerCtrl; }

    /// Set/get a primary container window that knows how to create
    /// a secondary container for this dialog.
    wxRichTextEditorContainerWindow* GetPrimaryContainer() const { return m_primaryContainerWindow; }
    void SetPrimaryContainer(wxRichTextEditorContainerWindow* container) { m_primaryContainerWindow = container; }

    wxImageCache* GetImageCache() const { return m_imageCache; }
    void SetImageCache(wxImageCache* cache) { m_imageCache = cache; }

    /// Sets the label identifying the shown text
    void SetRichTextLabel(const wxString& label) { m_richTextCtrlLabel->SetLabel(label); }

    /// Get custom find data such as extra symbols
    static wxRichTextAdvancedFindCustomData& GetCustomData() { return sm_customFindData; }

    /// Set custom find data such as extra symbols
    static void SetCustomData(const wxRichTextAdvancedFindCustomData& data) { sm_customFindData = data; }

    /// Set/get customizations
    static wxRichTextAdvancedFindDialogCustomizations* GetCustomizations() { return sm_customizations; }
    static void SetCustomizations(wxRichTextAdvancedFindDialogCustomizations* customizations);

    // Are we replacing all
    bool IsWorking() const { return m_working; }
    void SetWorking(bool b) { m_working = b; }
    
    // Start working
    bool BeginWorking();
    
    // End working
    bool EndWorking();
    
    // Signal a stop
    void Stop() { m_stopping = true; }
    
    // Should we stop?
    bool IsStopping() const { return m_stopping; }
    
    // Size to the dialog, but also take into account saved/existing size
    void SetSizeHintsPreservingSize(const wxSize& savedSize, bool widthOnly);

    // "..." menu commands
    void OnMenuShowPresets(wxCommandEvent& event);
    void OnMenuManagePresets(wxCommandEvent& event);
    void OnMenuSavePreset(wxCommandEvent& event);
    void OnMenuGoToStart(wxCommandEvent& event);

    void OnPresetsSelected(wxCommandEvent& event);
    void OnPresetsDoubleClicked(wxCommandEvent& event);

    void OnPresetsApply(wxCommandEvent& event);
    void OnPresetsApplyUpdate(wxUpdateUIEvent& event);

    void OnPresetsFind(wxCommandEvent& event);
    void OnPresetsFindUpdate(wxUpdateUIEvent& event);

    void OnPresetsFindFromStart(wxCommandEvent& event);
    void OnPresetsFindFromStartUpdate(wxUpdateUIEvent& event);

    void OnPresetsReplaceAll(wxCommandEvent& event);
    void OnPresetsReplaceAllUpdate(wxUpdateUIEvent& event);

    void OnPresetsReplaceAllFromStart(wxCommandEvent& event);
    void OnPresetsReplaceAllFromStartUpdate(wxUpdateUIEvent& event);

    void OnPresetsShowDetails(wxCommandEvent& event);

    void OnPresetsEdit(wxCommandEvent& event);
    void OnPresetsEditUpdate(wxUpdateUIEvent& event);

    void OnRichtextadvancedfindFurtherOptionsClick( wxCommandEvent& event );
    void OnRichtextadvancedfindFurtherOptionsUpdate( wxUpdateUIEvent& event );

////@begin wxRichTextAdvancedFindDialog event handler declarations

    /// wxEVT_CLOSE_WINDOW event handler for ID_RICHTEXTADVANCEDFINDDIALOG
    void OnCloseWindow( wxCloseEvent& event );

    /// wxEVT_COMMAND_TEXT_ENTER event handler for ID_RICHTEXTADVANCEDFIND_FIND_CTRL
    void OnRichtextadvancedfindFindCtrlEnter( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_CTRL
    void OnRichtextadvancedfindFindCtrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_MENU_BUTTON
    void OnRichtextadvancedfindMenuButtonClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL
    void OnRichtextadvancedfindReplaceCtrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_MORE
    void OnRichtextadvancedfindMoreClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_MORE
    void OnRichtextadvancedfindMoreUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_FIND
    void OnFindClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_FIND
    void OnFindUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_REPLACE
    void OnReplaceClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_REPLACE
    void OnReplaceUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_REPLACE_ALL
    void OnReplaceAllClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_REPLACE_ALL
    void OnReplaceAllUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
    void OnCancelClick( wxCommandEvent& event );

#if defined(__WXMSW__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

#endif
#if defined(__WXGTK__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

#endif
#if defined(__WXMAC__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

#endif
    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_WHOLE_WORDS
    void OnRichtextadvancedfindWholeWordsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_FIND_STYLE
    void OnRichtextadvancedfindFindStyleClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_STYLE
    void OnRichtextadvancedfindFindStyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_FIND_RESET
    void OnRichtextadvancedfindFindResetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_RESET
    void OnRichtextadvancedfindFindResetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE
    void OnRichtextadvancedfindReplaceStyleClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE
    void OnRichtextadvancedfindReplaceStyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_RESET
    void OnRichtextadvancedfindReplaceResetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_RESET
    void OnRichtextadvancedfindReplaceResetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_RICHTEXTADVANCEDFIND_PRESET_LIBRARIES
    void OnRichtextadvancedfindPresetLibrariesSelected( wxCommandEvent& event );

    /// wxEVT_CONTEXT_MENU event handler for ID_RICHTEXTADVANCEDFIND_PRESET_LIST
    void OnPresetsContextMenu( wxContextMenuEvent& event );

////@end wxRichTextAdvancedFindDialog event handler declarations

////@begin wxRichTextAdvancedFindDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextAdvancedFindDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextAdvancedFindDialog member variables
    wxBoxSizer* m_actualTopSizer;
    wxBoxSizer* m_topSizer;
    wxBoxSizer* m_parentSizer;
    wxBoxSizer* m_menuParentSizer;
    wxComboBox* m_findComboBox;
    wxButton* m_menuButton;
    wxComboBox* m_replaceComboBox;
    wxStaticText* m_currentStyleMsg;
    wxStaticText* m_foundMsg;
    wxBoxSizer* m_buttonParentSizer;
    wxButton* m_moreButton;
    wxButton* m_replaceAllCtrl;
    wxButton* m_cancelCtrl;
#if defined(__WXMSW__)
    wxButton* m_helpButton;
#endif
#if defined(__WXGTK__)
    wxButton* m_helpButton;
#endif
#if defined(__WXMAC__)
    wxButton* m_helpButton;
#endif
    wxBoxSizer* m_moreOptionsSizer;
    wxCheckBox* m_matchCaseCtrl;
    wxCheckBox* m_matchWholeWordsCtrl;
#if defined(__NONE__)
    wxCheckBox* m_promptToSearchNextDocCtrl;
#endif
    wxCheckBox* m_matchAccentsCtrl;
    wxCheckBox* m_matchRegExCtrl;
    wxStaticText* m_findFormatLabel;
    wxTextCtrl* m_findExtraCtrl;
    wxStaticText* m_replaceFormatLabel;
    wxTextCtrl* m_replaceExtraCtrl;
    wxBoxSizer* m_richTextCtrlSizer;
    wxStaticText* m_richTextCtrlLabel;
    wxBoxSizer* m_presetSizer;
    wxRichTextAdvancedFindPresetLibraryChoice* m_presetLibrariesCtrl;
    wxRichTextAdvancedFindPresetListBox* m_presetsCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTADVANCEDFINDDIALOG = 10000,
        ID_RICHTEXTADVANCEDFIND_FIND_CTRL = 10001,
        ID_RICHTEXTADVANCEDFIND_MENU_BUTTON = 10012,
        ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL = 10004,
        ID_RICHTEXTADVANCEDFIND_MORE = 10008,
        ID_RICHTEXTADVANCEDFIND_MATCH_CASE = 10009,
        ID_RICHTEXTADVANCEDFIND_WHOLE_WORDS = 10010,
        ID_RICHTEXTADVANCEDFIND_PROMPT_NEXT_DOC = 10007,
        ID_RICHTEXTADVANCEDFIND_MATCH_ACCENTS = 10088,
        ID_RICHTEXTADVANCEDFIND_REGULAR_EXPRESSIONS = 10087,
        ID_RICHTEXTADVANCEDFIND_FIND_FORMAT_LABEL = 10002,
        ID_RICHTEXTADVANCEDFIND_FIND_EXTRA = 10003,
        ID_RICHTEXTADVANCEDFIND_FIND_STYLE = 10011,
        ID_RICHTEXTADVANCEDFIND_FIND_RESET = 10013,
        ID_RICHTEXTADVANCEDFIND_REPLACE_FORMAT_LABEL = 10005,
        ID_RICHTEXTADVANCEDFIND_REPLACE_EXTRA = 10006,
        ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE = 10014,
        ID_RICHTEXTADVANCEDFIND_REPLACE_RESET = 10016,
        ID_RICHTEXTADVANCEDFIND_PRESET_LIBRARIES = 10017,
        ID_RICHTEXTADVANCEDFIND_PRESET_LIST = 10015
    };
////@end wxRichTextAdvancedFindDialog member variables

    static wxUICustomization*  sm_uiCustomization;
    static wxRichTextAdvancedFindDialogCustomizations* sm_customizations;
    static long     sm_helpId;

    wxRichTextAdvancedFindDialogHelper  m_dialogHelper;

    bool                            m_ignoreUpdates;
    bool                            m_readOnly;

    wxRichTextAdvancedFindData      m_data;
    
    bool                            m_showMore;
    bool                            m_showPresets;
    bool                            m_showMenuButton;

    // A bitlist of m_advancedFlags options
    static long                     sm_showAdvancedOptions;

    wxString                        m_currentSubObjectId;

    wxString                        m_defaultParagraphStyle;
    wxRichTextEditorContainerWindow*  m_containerCtrl;
    wxRichTextEditorContainerWindow*  m_primaryContainerWindow;
    wxImageCache*                   m_imageCache;

    static wxRichTextAdvancedFindCustomData sm_customFindData;

    wxRichTextAdvancedFindPresetCollectionSource*   m_source;

    // Lengthy operation in progress
    bool                            m_working;
    bool                            m_stopping;

    // Saved dialog size when hiding the richtext ctrl
    static wxSize                   sm_savedDialogSize;
};

/*
    @class wxRichTextAdvancedFindDialogCustomizations

    Custom functionality such as showing a symbol dialog.
    
*/

class wxRichTextAdvancedFindDialogCustomizations
{
public:
    wxRichTextAdvancedFindDialogCustomizations() { Init(); }
    virtual ~wxRichTextAdvancedFindDialogCustomizations() {}

    void Init() {}

    virtual bool ImplementsSymbolPicker() const { return false; }
    virtual bool ShowSymbolPicker(wxWindow* parent, wxString& symbol, wxString& fontName, const wxString& normalFontName) { return false; }    
};

// Menu commands

#define wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_STYLE        10200
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_STYLE        10201
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_STYLE       10202
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_STYLE       10203

#define wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES   10204
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES   10205
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_CHARACTER_ATTRIBUTES  10206
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_PARAGRAPH_ATTRIBUTES  10207

#define wxID_RICHTEXTADVANCEDFIND_SEARCH_PAGE_BREAK             10208
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_NO_PAGE_BREAK          10209
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_PAGE_BREAK            10210
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_PAGE_BREAK         10211

#define wxID_RICHTEXTADVANCEDFIND_SEARCH_LINE_BREAK             10212
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_NO_LINE_BREAK          10213
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_LINE_BREAK         10214

#define wxID_RICHTEXTADVANCEDFIND_SEARCH_BOOKMARK               10215
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_BOOKMARK           10216
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_URL                    10217
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_NO_URL                10218
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_IMAGE                  10219
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_FOOTNOTE               10220
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_INDEX_ENTRY            10221

#define wxID_RICHTEXTADVANCEDFIND_SEARCH_COMMENT                10230
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_TABLE                  10231
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX                    10232
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_CONDITION              10233
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_MEDIA_OBJECT           10234
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_RULE                   10235

#define wxID_RICHTEXTADVANCEDFIND_SEARCH_SYMBOL                 10222
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_SYMBOL                10223

#define wxID_RICHTEXTADVANCEDFIND_SEARCH_TAB                    10224
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_EMPTY                 10225

#define wxID_RICHTEXTADVANCEDFIND_REMOVE_CHARACTER_ATTRIBUTES   10226
#define wxID_RICHTEXTADVANCEDFIND_REMOVE_PARAGRAPH_ATTRIBUTES   10227

#define wxID_RICHTEXTADVANCEDFIND_SEARCH_CHARACTER_ATTRIBUTES_PRESENT   10228
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_PARAGRAPH_ATTRIBUTES_PRESENT   10229

#define wxID_RICHTEXTADVANCEDFIND_SEARCH_LIST_STYLE             10240
#define wxID_RICHTEXTADVANCEDFIND_SEARCH_BOX_STYLE              10241
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_LIST_STYLE            10242
#define wxID_RICHTEXTADVANCEDFIND_REPLACE_BOX_STYLE             10243

#define wxID_RICHTEXTADVANCEDFIND_REPLACE_BUFFER                10244

#define wxID_RICHTEXTADVANCEDFIND_CUSTOM_SEARCH_SYMBOL_START           10500
#define wxID_RICHTEXTADVANCEDFIND_CUSTOM_SEARCH_SYMBOL_END             10599

#define wxID_RICHTEXTADVANCEDFIND_CUSTOM_REPLACE_SYMBOL_START          10600
#define wxID_RICHTEXTADVANCEDFIND_CUSTOM_REPLACE_SYMBOL_END            10699

// "..." menu
#define wxID_RICHTEXTADVANCEDFIND_SHOW_PRESETS                  11000
#define wxID_RICHTEXTADVANCEDFIND_MANAGE_PRESETS                11001
#define wxID_RICHTEXTADVANCEDFIND_SAVE_TO_PRESET                11002
#define wxID_RICHTEXTADVANCEDFIND_GO_TO_START                   11003
#define wxID_RICHTEXTADVANCEDFIND_FURTHER_OPTIONS               11004

// Presets context menu
#define wxID_RICHTEXTADVANCEDFIND_PRESETS_SHOW_DETAILS          11050
#define wxID_RICHTEXTADVANCEDFIND_PRESETS_APPLY                 11051
#define wxID_RICHTEXTADVANCEDFIND_PRESETS_FIND                  11052
#define wxID_RICHTEXTADVANCEDFIND_PRESETS_FIND_FROM_START       11053
#define wxID_RICHTEXTADVANCEDFIND_PRESETS_EDIT                  11054
#define wxID_RICHTEXTADVANCEDFIND_PRESETS_REPLACE_ALL           11055
#define wxID_RICHTEXTADVANCEDFIND_PRESETS_REPLACE_ALL_FROM_START 11056

/*!
    @class wxRichTextAdvancedFindPreset

    A find and replace preset.
 */

class wxRichTextAdvancedFindPreset: public wxObject
{
public:
    wxRichTextAdvancedFindPreset() { Init(); }
    wxRichTextAdvancedFindPreset(const wxRichTextAdvancedFindPreset& preset) { Copy(preset); }

    void Init();
    void Copy(const wxRichTextAdvancedFindPreset& preset);
    void operator=(const wxRichTextAdvancedFindPreset& preset) { Copy(preset); }
    bool operator==(const wxRichTextAdvancedFindPreset& preset) const;

    const wxRichTextAdvancedFindData& GetFindData() const { return m_findData; }
    wxRichTextAdvancedFindData& GetFindData() { return m_findData; }
    void SetFindData(const wxRichTextAdvancedFindData& data) { m_findData = data; }

    /// Get 'name' which is taken from the actual name, and the content to be found
    wxString GetEffectiveName() const;

    /// Get HTML for this item
    wxString GetHTML(bool verbose = true) const;

    bool IsEnabled() const { return m_enabled; }
    void SetEnabled(bool b) { m_enabled = b; }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    const wxString& GetFurtherDetails() const { return m_furtherDetails; }
    void SetFurtherDetails(const wxString& details) { m_furtherDetails = details; }

    const wxString& GetMessage() const { return m_message; }
    void SetMessage(const wxString& msg) { m_message = msg; }

    int GetErrorLevel() const { return m_errorLevel; }
    void SetErrorLevel(int level) { m_errorLevel = level; }
#if 0
    const wxString& GetGroups() const { return m_groups; }
    void SetGroups(const wxString& groups) { m_groups = groups; }
#endif
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    wxRichTextAdvancedFindData  m_findData;
    bool                        m_enabled;
    int                         m_errorLevel;
    wxString                    m_name;
    wxString                    m_description;
    wxString                    m_furtherDetails;
    //wxString                    m_groups;
    wxString                    m_message;
};

WX_DECLARE_OBJARRAY(wxRichTextAdvancedFindPreset, wxRichTextAdvancedFindPresetArray);

/*!
    @class wxRichTextAdvancedFindException

    An exception that filters out irrelevant matches.
 */

class wxRichTextAdvancedFindException: public wxObject
{
public:
    wxRichTextAdvancedFindException() { Init(); }
    wxRichTextAdvancedFindException(const wxRichTextAdvancedFindException& ex) { Copy(ex); }

    void Init();
    void Copy(const wxRichTextAdvancedFindException& ex);
    void operator=(const wxRichTextAdvancedFindException& ex) { Copy(ex); }
    bool operator==(const wxRichTextAdvancedFindException& ex) const;

    /// Get HTML for this item
    wxString GetHTML(bool verbose = true) const;

    /// Set/get name of the associated preset
    void SetPresetName(const wxString& name) { m_presetName = name; }
    const wxString& GetPresetName() const { return m_presetName; }

    const wxString& GetText() const { return m_text; }
    void SetText(const wxString& text) { m_text = text; }

    bool GetMatchCase() const { return m_matchCase; }
    void SetMatchCase(bool b) { m_matchCase = b; }

    bool GetWholeParagraph() const { return m_wholeParagraph; }
    void SetWholeParagraph(bool b) { m_wholeParagraph = b; }

    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    wxString                    m_presetName;
    wxString                    m_text;
    bool                        m_matchCase;
    bool                        m_wholeParagraph;
};

WX_DECLARE_OBJARRAY(wxRichTextAdvancedFindException, wxRichTextAdvancedFindExceptionArray);

/*!
    @class wxRichTextAdvancedFindPresets

    A library of find and replace presets.
 */

class wxRichTextAdvancedFindPresets
{
public:
    wxRichTextAdvancedFindPresets() { Init(); }
    wxRichTextAdvancedFindPresets(const wxRichTextAdvancedFindPresets& presets) { Copy(presets); }

    void Init();
    void Copy(const wxRichTextAdvancedFindPresets& presets);
    void operator=(const wxRichTextAdvancedFindPresets& presets) { Copy(presets); }
    bool operator==(const wxRichTextAdvancedFindPresets& presets) const;

    const wxRichTextAdvancedFindPresetArray& GetPresets() const { return m_presets; }
    wxRichTextAdvancedFindPresetArray& GetPresets() { return m_presets; }

    const wxRichTextAdvancedFindExceptionArray& GetExceptions() const { return m_exceptions; }
    wxRichTextAdvancedFindExceptionArray& GetExceptions() { return m_exceptions; }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    /// Find preset
    int FindByName(const wxString& name) const;
    int FindByEffectiveName(const wxString& name) const;

    /// Find exception by preset name
    int FindExceptionByName(const wxString& name) const;

    /// Find exception by text
    int FindExceptionByText(const wxString& text) const;

    /// Find exception
    int FindExceptionByContent(const wxRichTextAdvancedFindException& ex) const;

    /// Find all preset names (name or effective name)
    wxArrayString FindPresetNames() const;

    /// Sort the items by name
    void Sort();

    /// Sort the exceptions by name preset name/text
    void SortExceptions();

    /// Compare two preset items
    static int wxCMPFUNC_CONV SortComparison(wxRichTextAdvancedFindPreset** item1, wxRichTextAdvancedFindPreset** item2);

    /// Compare two exception items
    static int wxCMPFUNC_CONV ExceptionSortComparison(wxRichTextAdvancedFindException** item1, wxRichTextAdvancedFindException** item2);

    void Clear() { m_presets.Clear(); }

    /// Process the text for all presets, to prepare for matching.
    void ProcessText(bool isReplace);

    /// Process the text for a single preset, to prepare for matching.
    void ProcessText(wxRichTextAdvancedFindPreset& preset, bool isReplace);

    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    bool Write(const wxString& filename) const;
    bool Read(const wxString& filename);
    bool Merge(const wxString& filename);

    /// Returns true if the text matches an exception.
    static bool MatchesException(const wxString& wholeParagraphText, const wxString& fragmentText, wxRichTextAdvancedFindPresetCollectionSource& source, wxStringMatch& match, const wxRichTextAdvancedFindPreset& preset);

    wxRichTextAdvancedFindPresetArray       m_presets;
    wxRichTextAdvancedFindExceptionArray    m_exceptions;
    wxString                                m_name;
};

WX_DECLARE_OBJARRAY(wxRichTextAdvancedFindPresets, wxRichTextAdvancedFindPresetsArray);

/*!
    @class wxRichTextAdvancedFindPresetCollection

    A collection of 'wxRichTextAdvancedFindPresets' libraries
 */

class wxRichTextAdvancedFindPresetCollection
{
public:
    wxRichTextAdvancedFindPresetCollection() { Init(); }
    wxRichTextAdvancedFindPresetCollection(const wxRichTextAdvancedFindPresetCollection& coll) { Copy(coll); }

    void Init();
    void Copy(const wxRichTextAdvancedFindPresetCollection& coll);
    void operator=(const wxRichTextAdvancedFindPresetCollection& coll) { Copy(coll); }
    bool operator==(const wxRichTextAdvancedFindPresetCollection& coll) const;

    const wxRichTextAdvancedFindPresetsArray& GetPresetsCollection() const { return m_presetsCollection; }
    wxRichTextAdvancedFindPresetsArray& GetPresetsCollection() { return m_presetsCollection; }

    /// Find a library by name
    int FindByName(const wxString& name) const;

    /// Find all the library names
    wxArrayString GetLibraryNames() const;

    void Clear() { m_presetsCollection.Clear(); }

    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    bool Write(const wxString& filename) const;
    bool Read(const wxString& filename);
    bool Merge(const wxString& filename);

    wxRichTextAdvancedFindPresetsArray  m_presetsCollection;
};

/**
    @class wxRichTextAdvancedFindPresetCollectionSource

    Defines the source of one or more collections, to provide a consistent API
    to a UI that doesn't have specific knowledge of where application stores its
    presets library collections.

    A UI may present one collection at a time. So it will gather all collections,
    and display the category name of the current one, allowing switching between
    categories and therefore presets collections.
  */

class wxRichTextAdvancedFindPresetCollectionSource
{
public:
    wxRichTextAdvancedFindPresetCollectionSource() { Init(); }
    virtual ~wxRichTextAdvancedFindPresetCollectionSource() {}

    void Init() { }

    /// Returns the number of collections currently supported.
    virtual int GetCollectionCount() const { return (int) GetAvailableCategories().GetCount(); }

    /// Returns the number of libraries in the collection.
    virtual int GetLibraryCount(int coll) const;

    /// Can return NULL, if a particular source is not available. Collection will be blank.
    virtual wxRichTextAdvancedFindPresetCollection* GetCollection(int n) const = 0;

    /// Can return NULL, if a particular library is not available.
    virtual wxRichTextAdvancedFindPresets* GetLibrary(int collection, int library) const;

    /// Find all the library names
    virtual wxArrayString GetLibraryNames() const;

    /// Find library by collection category and library name, i.e. independent of position in
    /// collection.
    virtual wxRichTextAdvancedFindPresets* FindLibrary(const wxString& categoryName, const wxString& libraryName) const;

    /// Find the category for the given library
    virtual wxString FindCategory(wxRichTextAdvancedFindPresets* lib) const;

    virtual bool FindLibraryIndexes(const wxString& categoryName, const wxString& libraryName, int& collection, int& library) const;
    virtual bool FindLibraryNames(int collection, int library, wxString& categoryName, wxString& libraryName) const;
    
    /// Returns a category name for the given collection, for example "Global" or "Project"
    virtual wxString GetCollectionCategory(int n) const;

    /// Returns the currently available categories, for example "Global" or "Project"
    virtual wxArrayString GetAvailableCategories() const = 0;

    /// Is this collection read-only?
    virtual bool IsReadOnly(int n) const = 0;

    /// Returns the category/library names that are included by the given pattern.
    virtual wxArrayString FindMatchingLibraries(const wxString& pattern) const;

    /// Returns a suitable sheet sheet for editing advanced preset options
    virtual wxRichTextStyleSheet* GetStyleSheet() const = 0;

#if 0
    // Actually, in this restricted model, we can't create collections. They exist already
    // within the application, and we don't allow use of disk-based collections as we do
    // with the clip manager.

    /// Creates a collection, called from a UI. The application should then refresh the
    /// UI to take into account the changed environment.
    /// The function may show further dialogs. Returns the collection index if created,
    /// or -1 if not.
    virtual int CreateCollection(wxWindow* parent) = 0;

    /// Opens an existing collection with GUI if no file name specified, return the collection id if opened or -1 if not.
    virtual int OpenCollection(wxWindow* parent, const wxString& filename = wxEmptyString) = 0;
#endif

    /// Creates a new library in the given collection, returning the library index if created or -1 if cancelled.
    virtual int CreateLibrary(wxWindow* parent, int collection) const = 0;

    /// Deletes the library in the given collection, returning true if deleted or false 1 if cancelled.
    virtual bool DeleteLibrary(wxWindow* parent, int collection, int library) const = 0;

    /// Edits the library name and maybe other properties.
    virtual bool EditLibrary(wxWindow* parent, int collection, int library) const = 0;

    /// A library was modified
    virtual bool LibraryModified(int collection, int library) const = 0;

    /// Presets were edited, e.g. in a preset manager panel
    virtual bool PresetsModified() const = 0;

// Helpers for converting between collection and library indices and linear, overall indices
// for use in a listbox showing all libraries

    /// Find the collection and library indices for the given overall library number
    bool GetCollectionAndLibrary(int overallLibrary, int& collection, int& library) const;

    /// Find the overall listbox index for the given collection and library indices
    int GetOverallLibraryIdx(int collection, int library) const;

    /// Find the library for the given selection
    wxRichTextAdvancedFindPresets* FindLibrary(int overallLibrary) const;
    
    /// UI helper to help fill a listbox or combobox with library names
    virtual wxRichTextAdvancedFindPresets* FillLibraries(wxControl* presetLibraryCtrl, wxRichTextAdvancedFindPresets* libraryToSelect);

    /// Fill a hash map with preset names if the preset is found in exceptions.
    /// This will allow us to quickly determine whether it's worth checking a preset
    /// for exceptions.
    virtual void FillExceptionPresetHashMap(wxStringMatch& match, wxGeneralPurposeStringHashMap& hashMap);

    /// Does this preset have exceptions we should check?
    static bool HasExceptions(const wxRichTextAdvancedFindPreset& preset, const wxGeneralPurposeStringHashMap& hashMap);

    /// The global collection source, set and destroyed by the application.
    static wxRichTextAdvancedFindPresetCollectionSource* Get() { return ms_collectionSource; }
    static void Set(wxRichTextAdvancedFindPresetCollectionSource* source) { ms_collectionSource = source; }

    /// The global collection source, set and destroyed by the application.
    static wxRichTextAdvancedFindPresetCollectionSource*   ms_collectionSource;
};

/*!
    @class wxRichTextAdvancedFindPresetListBox

    An HTML list box for showing presets.
 */

class wxRichTextAdvancedFindPresetListBox: public wxHtmlListBoxEx
{
    DECLARE_CLASS(wxRichTextAdvancedFindPresetListBox)
    DECLARE_EVENT_TABLE()

public:
    wxRichTextAdvancedFindPresetListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
    ~wxRichTextAdvancedFindPresetListBox();

    /// Returns the HTML for this item
    virtual wxString OnGetItem(size_t n) const;

    virtual wxRichTextAdvancedFindPresets* GetPresets() const;
//    void SetPresets(wxRichTextAdvancedFindPresets* presets) { m_presets = presets; }

    /// The source object is queried in order to manipulate collections of preset libraries
    wxRichTextAdvancedFindPresetCollectionSource* GetSource() const { return m_source; }
    void SetSource(wxRichTextAdvancedFindPresetCollectionSource* source) { m_source = source; }

    wxRichTextAdvancedFindPresetLibraryChoice* GetLibraryChoice() const { return m_libraryChoice; }
    void SetLibraryChoice(wxRichTextAdvancedFindPresetLibraryChoice* choice) { m_libraryChoice = choice; }

    const wxString& GetCurrentCollection() const { return m_currentCollection; }
    void SetCurrentCollection(const wxString& collection) { m_currentCollection = collection; }

    const wxString& GetCurrentLibrary() const { return m_currentLibrary; }
    void SetCurrentLibrary(const wxString& library) { m_currentLibrary = library; }

    /// Verbosity
    bool GetShowDetails() const { return m_showDetails; }
    void SetShowDetails(bool b) { m_showDetails = b; }

    /// Updates the list, for example if the results changed
    virtual void UpdateView();

protected:

    wxRichTextAdvancedFindPresetCollectionSource*   m_source;
    wxRichTextAdvancedFindPresetLibraryChoice*      m_libraryChoice;

    wxString                                        m_currentCollection;
    wxString                                        m_currentLibrary; // presets library
    bool                                            m_showDetails;
};

/*!
    @class wxRichTextAdvancedFindExceptionListBox

    An HTML list box for showing exceptions.
 */

class wxRichTextAdvancedFindExceptionListBox: public wxRichTextAdvancedFindPresetListBox
{
    DECLARE_CLASS(wxRichTextAdvancedFindExceptionListBox)
    DECLARE_EVENT_TABLE()

public:
    wxRichTextAdvancedFindExceptionListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);

    /// Returns the HTML for this item
    virtual wxString OnGetItem(size_t n) const;

    /// Updates the list, for example if the results changed
    virtual void UpdateView();

protected:
};

/*!
    @class wxRichTextAdvancedFindPresetLibraryChoice

    A choice for selecting a preset library.
 */

class wxRichTextAdvancedFindPresetLibraryChoice: public wxChoice
{
    DECLARE_CLASS(wxRichTextAdvancedFindPresetLibraryChoice)

public:
    wxRichTextAdvancedFindPresetLibraryChoice(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, const wxArrayString& choices, long style = 0);
    ~wxRichTextAdvancedFindPresetLibraryChoice();

    wxRichTextAdvancedFindPresetListBox* GetPresetListBox() const { return m_presetListBox; }
    void SetPresetListBox(wxRichTextAdvancedFindPresetListBox* listBox) { m_presetListBox = listBox; }

    /// Update selection from the current library in the listbox, and possibly, fill the choices
    void UpdateView(bool fillList = false);

    /// Shows the selection
    void ShowSelection(int sel);

    wxRichTextAdvancedFindPresetListBox* m_presetListBox;
};

#endif
    // _RICHTEXTADVANCEDFINDDIALOG_H_
