/////////////////////////////////////////////////////////////////////////////
// Name:        richtextautostyles.h
// Purpose:     Helper class for implementing automatic styles
// Author:      Julian Smart
// Modified by:
// Created:     2007-10-03
// RCS-ID:      $Id: richtextautostyles.h,v 1.4 2007/11/03 20:18:49 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTAUTOSTYLES_H_
#define _WX_RICHTEXTAUTOSTYLES_H_

#include "wx/richtext/richtextstyles.h"
#include "richtextutils/richtextutils.h"

class wxRichTextEditorContainerWindow;
class wxRichTextFastStyleSheet;
class wxRichTextFontTable;

// Extended SetStyle flags

// Removes the given URL (use in conjunction with wxRICHTEXT_SETSTYLE_RESET)
#define wxRICHTEXT_SETSTYLE_RESET_URL          0x0100

// Only applies to automatic styles
#define wxRICHTEXT_SETSTYLE_AUTO_ONLY          0x0200

// Keeps a bookmark, if present and removing a URL
#define wxRICHTEXT_SETSTYLE_KEEP_BOOKMARK      0x0400

// Keeps a link, if present and removing a bookmark
#define wxRICHTEXT_SETSTYLE_KEEP_LINK          0x0800

/*!
 * wxAutomaticStylesHelper implements a version of SetStyle that adds or removes automatic
 * styles, instead of just applying local attributes.
 */

class wxAutomaticStylesHelper
{
public:
    wxAutomaticStylesHelper(wxRichTextCtrl* richTextCtrl);
    wxAutomaticStylesHelper(wxRichTextBuffer* buffer = NULL);
    wxAutomaticStylesHelper(wxRichTextParagraphLayoutBox* box);
    virtual ~wxAutomaticStylesHelper() {}

    /// Set style, adding or removing automatic styles if necessary.
    virtual bool SetStyle(const wxRichTextRange& range, const wxRichTextAttr& style, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    /// Set style, adding or removing automatic styles if necessary.
    virtual bool SetStyle(const wxRichTextRange& range, const wxRichTextAttr& style, const wxRichTextAdvancedAttr& advancedAttr, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO);
#endif

    /// Set list style
    virtual bool SetListStyle(const wxRichTextRange& range, wxRichTextListStyleDefinition* def, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO, int startFrom = 1, int specifiedLevel = -1);
    virtual bool SetListStyle(const wxRichTextRange& range, const wxString& defName, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO, int startFrom = 1, int specifiedLevel = -1);

    /// Clear list for given range
    virtual bool ClearListStyle(const wxRichTextRange& range, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO);

    /// Number/renumber any list elements in the given range.
    /// def/defName can be NULL/empty to indicate that the existing list style should be used.
    virtual bool NumberList(const wxRichTextRange& range, wxRichTextListStyleDefinition* def = NULL, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO, int startFrom = 1, int specifiedLevel = -1);
    virtual bool NumberList(const wxRichTextRange& range, const wxString& defName, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO, int startFrom = 1, int specifiedLevel = -1);

    /// Promote the list items within the given range. promoteBy can be a positive or negative number, e.g. 1 or -1
    /// def/defName can be NULL/empty to indicate that the existing list style should be used.
    virtual bool PromoteList(int promoteBy, const wxRichTextRange& range, wxRichTextListStyleDefinition* def = NULL, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO, int specifiedLevel = -1);
    virtual bool PromoteList(int promoteBy, const wxRichTextRange& range, const wxString& defName, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO, int specifiedLevel = -1);

    /// Helper for NumberList and PromoteList, that does renumbering and promotion simultaneously
    /// def/defName can be NULL/empty to indicate that the existing list style should be used.
    virtual bool DoNumberList(const wxRichTextRange& range, const wxRichTextRange& promotionRange, int promoteBy, wxRichTextListStyleDefinition* def, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO, int startFrom = 1, int specifiedLevel = -1);

    /// Add or remove list formatting preserving bullets or numbering
    virtual bool DoListify(const wxRichTextRange& range, const wxString& bulletListName, const wxString& numberListName, int flags, bool listify);
    virtual bool Listify(const wxRichTextRange& range, const wxString& bulletListName, const wxString& numberListName, int flags, bool listify);
    /// Find or create a list style definition whose level 1 attributes match these.
    wxRichTextListStyleDefinition* FindOrCreateListStyle(wxRichTextStyleSheet* sheet, wxRichTextAttr& listAttr, bool& createdStyle);

    /// Apply style to selection or current cursor position
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    virtual bool ApplyToSelection(const wxRichTextAttr& style, int flags);
#endif
    virtual bool ApplyToSelection(const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                  const wxRichTextAdvancedAttr& advancedStyle,
#endif
                                  int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    virtual bool ApplyToSelection(const wxRichTextRange& range, const wxRichTextAttr& style, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO);
#endif
    virtual bool ApplyToSelection(const wxRichTextRange& range, const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                  const wxRichTextAdvancedAttr& advancedStyle,
#endif
                                  int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO);

#ifdef wxHAVE_RICHTEXT2
    /// Set box style. Passed range is in EXTERNAL format (as passed to wxRichTextCtrl functions).
    virtual bool SetBoxStyle(const wxRichTextRange& r, wxRichTextBoxStyleDefinition* def, int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO);
    virtual bool ApplyBoxStyle(wxRichTextBoxStyleDefinition* def);
#endif

    /// Replacement for wxRichTextCtrl's SetAndShowDefaultStyle, that uses named character styles.
    virtual bool SetAndShowDefaultStyle(const wxRichTextAttr& attr /*, bool remove = false */);

    /// If there are any styles without names (permanent or automatic), creates automatic styles for them.
    virtual bool EnsureStylesAreNamed(int flags = 0);
    /// Helper
    virtual bool EnsureStylesAreNamed(wxRichTextStyleSheet* sheet, wxRichTextParagraphLayoutBox& container,
                                                   bool& changedBuffer, bool& changedStyleSheet);

    /// Apply the style sheet to the buffer, for example if the styles have changed.
    virtual bool ApplyStyleSheet(wxRichTextStyleSheet* styleSheet);

    /// Helper
    virtual bool ApplyStyleSheet(wxRichTextStyleSheet* styleSheet,
                                 wxRichTextParagraphLayoutBox& container,
                                 wxRichTextFastStyleSheet& fastStyleSheet,
                                 wxRichTextFontTable& fontTable, int& foundCount);

    /// Filter out unused styles (general, with no special handling of automatic styles)
    static bool RemoveUnusedStyles(wxRichTextBuffer* buffer, wxRichTextStyleSheet* sheet);
    static bool RemoveUnusedStyles(wxList& buffers, wxRichTextStyleSheet* sheet);

    /// Filter out unused styles: recursive helper
    static void RemoveUnusedStylesHelper(wxRichTextParagraphLayoutBox* buffer, wxRichTextFastStyleSheet& fastSheet,
                wxArrayString& paraStyles, wxArrayInt& paraStylesCount, wxArrayString& charStyles, wxArrayInt& charStylesCount);

    /// Transfer the styles from source buffer and style sheet, to the destination.
    virtual bool TransferStyles(wxRichTextStyleSheet* destSheet);

    /// Helper
    virtual bool TransferStyles(wxRichTextParagraphLayoutBox& container,
                                             wxArrayString& mappingFromPara,
                                             wxArrayString& mappingToPara,
                                             wxArrayString& mappingFromChar,
                                             wxArrayString& mappingToChar,
                                             wxRichTextFastStyleSheet& fastSourceSheet,
                                             wxRichTextFastStyleSheet& fastDestSheet);

// Helpers

    /// Is this style an automatic style?
    static bool IsAutomaticStyle(const wxString& styleName);

    /// Send a notification that the control's style sheet has changed
    static void NotifyStyleSheetChanged(wxRichTextBuffer& buffer, wxRichTextCtrl* richTextCtrl, wxRichTextStyleSheet* styleSheet);

    /// Gets the selection or if none, the range for the paragraph at the caret position
    wxRichTextRange GetSelectionOrParagraphRange();

    /// Given a character position at which there is a list style, find the range
    /// encompassing the same list style by looking backwards and forwards.
    wxRichTextRange FindRangeForList(long pos, bool& isNumberedList);

    /// Find or create an automatic paragraph style for the given attributes and given base style
    wxRichTextParagraphStyleDefinition* FindOrCreateAutoParagraphStyle(const wxRichTextAttr& style, const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName = wxEmptyString, bool shortName = false, double fontScale = 0.0);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxRichTextParagraphStyleDefinition* FindOrCreateAutoParagraphStyle(const wxRichTextAttr& style, const wxRichTextAdvancedAttr& advancedStyle, const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName = wxEmptyString, bool shortName = false, double fontScale = 0.0);
#endif

    wxRichTextParagraphStyleDefinition* FindOrCreateAutoParagraphStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName = wxEmptyString, bool shortName = false, double fontScale = 0.0);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxRichTextParagraphStyleDefinition* FindOrCreateAutoParagraphStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxRichTextAdvancedAttr& advancedStyle, const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName = wxEmptyString, bool shortName = false, double fontScale = 0.0);
#endif

    /// Create an automatic paragraph style for the given attributes and given base style;
    /// create a unique automatic style that won't be reused by FindOrCreateAutoParagraphStyle
    /// If appendName is not empty, it will be appended separated by " + "
    wxRichTextParagraphStyleDefinition* CreateUniqueAutoParagraphStyle(
        wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxString& baseStyleName,
        const wxString& overrideName = wxEmptyString, const wxString& appendName = wxEmptyString, bool shortName = false);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxRichTextParagraphStyleDefinition* CreateUniqueAutoParagraphStyle(
        wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxRichTextAdvancedAttr& advancedStyle, const wxString& baseStyleName,
        const wxString& overrideName = wxEmptyString, const wxString& appendName = wxEmptyString, bool shortName = false);
#endif
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    /// Find or create an automatic character style for the given attributes and given base style
    wxRichTextCharacterStyleDefinition* FindOrCreateAutoCharacterStyle(const wxRichTextAttr& style, const wxString& baseStyleName,
                                                                                            bool& createdNewStyle, const wxString& overrideName = wxEmptyString, bool shortName = false);
#endif

    /// Find or create an automatic character style for the given attributes and given base style
    wxRichTextCharacterStyleDefinition* FindOrCreateAutoCharacterStyle(const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        const wxRichTextAdvancedAttr& advancedStyle,
#endif
        const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName = wxEmptyString, bool shortName = false);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxRichTextCharacterStyleDefinition* FindOrCreateAutoCharacterStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxString& baseStyleName, bool& createdNewStyle,
                const wxString& overrideName = wxEmptyString, bool shortName = false, wxRichTextProperties* properties = NULL
        );
#endif

    wxRichTextCharacterStyleDefinition* FindOrCreateAutoCharacterStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        const wxRichTextAdvancedAttr& advancedStyle,
#endif
        const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName = wxEmptyString, bool shortName = false
#ifdef wxHAVE_RICHTEXT2
                                                                                            , wxRichTextProperties* properties = NULL
#endif
        );

    /// Similar to FindOrCreateAutoCharacterStyle, but creates a non-automatic style so we can be sure
    /// that we won't rename it.
    wxRichTextCharacterStyleDefinition* FindOrCreateCharacterStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        const wxRichTextAdvancedAttr& advancedStyle,
#endif
        const wxString& baseStyleName, bool& createdNewStyle, const wxString& overrideName = wxEmptyString, bool shortName = false
#ifdef wxHAVE_RICHTEXT2
                                                                                            , wxRichTextProperties* properties = NULL, bool partialMatch = false
#endif
        );

#ifdef wxHAVE_RICHTEXT2
    /// Find or create an automatic box style for the given attributes (and optionally, properties)
    wxRichTextBoxStyleDefinition* FindOrCreateAutoBoxStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxString& rootName,
                                                                                            bool& createdNewStyle, int& counter, wxRichTextProperties* properties = NULL);
    /// This version allows for base styles and doesn't take a counter argument.
    wxRichTextBoxStyleDefinition* FindOrCreateAutoBoxStyle(wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxString& baseStyleName,
                                                                                            bool& createdNewStyle);
    /// Create a unique box style for the given attributes.
    wxRichTextBoxStyleDefinition* CreateUniqueAutoBoxStyle(
        wxRichTextStyleSheet* styleSheet, const wxRichTextAttr& style, const wxString& rootName, int& counter);
#endif

    /// Create a suitable name for an automatic style
    virtual wxString CreateAutoStyleName(const wxRichTextAttr& style, const wxString& baseStyleName, const wxString& overrideName = wxEmptyString);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    virtual wxString CreateAutoStyleName(const wxRichTextAttr& style, const wxRichTextAdvancedAttr& advancedStyle, const wxString& baseStyleName, const wxString& overrideName = wxEmptyString);
#endif

    /// Create a suitable name for an automatic style
    static wxString DoCreateAutoStyleName(const wxRichTextAttr& style, const wxString& baseStyleName, const wxString& overrideName = wxEmptyString,
        int fontSizeInc = 0);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    static wxString DoCreateAutoStyleName(const wxRichTextAttr& style, const wxRichTextAdvancedAttr& advancedStyle, const wxString& baseStyleName, const wxString& overrideName = wxEmptyString,
        int fontSizeInc = 0);
#endif

    /// Override this to determine whether this style will clash with another in the style sheet.
    /// For example, an HTML writer may check whether the converted style name will clash.
    virtual bool ParagraphStyleNameClashes(wxRichTextStyleSheet* sheet, const wxString& name);
    virtual bool CharacterStyleNameClashes(wxRichTextStyleSheet* sheet, const wxString& name);
    virtual bool BoxStyleNameClashes(wxRichTextStyleSheet* sheet, const wxString& name);

    /// Create a suitable string for attributes present (without values)
    static wxString CreateAttributesPresentString(const wxRichTextAttr& style);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    static wxString CreateAttributesPresentString(const wxRichTextAttr& style, const wxRichTextAdvancedAttr& advancedStyle);
#endif

    /// Find or create a paragraph style definition that differs from the base style as little as possible.
    wxRichTextParagraphStyleDefinition* CreateMinimalParagraphStyle(wxRichTextStyleSheet* sheet, const wxRichTextAttr& attr, const wxString& baseStyle, bool& createdNew);

    /// Get/set container window, to give hints about e.g. font scaling
    wxRichTextEditorContainerWindow* GetContainerWindow() const { return m_containerWindow; }
    void SetContainerWindow(wxRichTextEditorContainerWindow* win) { m_containerWindow = win; }

    wxRichTextCtrl* GetRichTextCtrl() const { return m_richTextCtrl; }
    wxRichTextBuffer* GetBuffer() const { return m_buffer; }
    wxRichTextParagraphLayoutBox* GetFocusObject() const;
    void SetFocusObject(wxRichTextParagraphLayoutBox* obj) { m_focusObject = obj; }

    void SetBuffer(wxRichTextBuffer* buffer) { m_buffer = buffer; }

    wxRichTextCtrl*                     m_richTextCtrl;
    wxRichTextBuffer*                   m_buffer;
    wxRichTextParagraphLayoutBox*       m_focusObject;
    wxRichTextEditorContainerWindow*    m_containerWindow; // optional
};

/*! wxAutoStyleLists
 * This helps an application keep track of the automatic styles used in parts of a document,
 * so pruning of unused styles can happen without needing to search inside all rich text buffers.
 */

class wxAutoStyleLists
{
public:
    wxAutoStyleLists(const wxAutoStyleLists& lists) { Copy(lists); }
    wxAutoStyleLists() {}

    void AddParagraphStyle(const wxString& style);
    void AddCharacterStyle(const wxString& style);
    void Clear() { m_paragraphStyles.Clear(); m_characterStyles.Clear(); }
    void Copy(const wxAutoStyleLists& lists) { m_paragraphStyles = lists.m_paragraphStyles; m_characterStyles = lists.m_characterStyles; }
    void operator=(const wxAutoStyleLists& lists) { Copy(lists); }
    bool IsEmpty() const { return m_paragraphStyles.GetCount() == 0 && m_characterStyles.GetCount() == 0; }

    /// Merge the styles from lists into this object (used to accumulate list of all
    /// auto styles actually used in a document)
    void Merge(const wxAutoStyleLists& lists);

    /// Add all auto styles to this list, having first cleared the lists
    void GetAutoStyles(wxRichTextCtrl* richTextCtrl);
    /// Helper
    void GetAutoStyles(wxRichTextParagraphLayoutBox& container);

    const wxArrayString& GetParagraphStyles() const { return m_paragraphStyles; }
    wxArrayString& GetParagraphStyles() { return m_paragraphStyles; }

    const wxArrayString& GetCharacterStyles() const { return m_characterStyles; }
    wxArrayString& GetCharacterStyles() { return m_characterStyles; }

    wxArrayString   m_paragraphStyles;
    wxArrayString   m_characterStyles;
};

/*!
 * joStoredAutomaticStyles
 * A class to help store and purge automatic styles
 */

class wxRichTextStoredAutomaticStyles
{
public:

    wxRichTextStoredAutomaticStyles() { Init(); }

    void Init() {}
    void Copy(const wxRichTextStoredAutomaticStyles& styles);
    void operator=(const wxRichTextStoredAutomaticStyles& styles) { Copy(styles); }

    /// Clear this store
    void Clear();

    /// Merge from one store into this one
    void Merge(const wxRichTextStoredAutomaticStyles& styles);

    /// Purge automatic styles not in this store
    int PurgeUnused(wxRichTextStyleSheet* sheet) const;

    /// Populate automatic styles from a buffer
    bool Populate(const wxRichTextBuffer& buffer);

    /// Populate automatic styles from a buffer, after clearing.
    bool ClearAndPopulate(const wxRichTextBuffer& buffer);

    // Record the automatic paragraph styles used by this control
    const wxArrayString& GetAutomaticParagraphStyles() const { return m_automaticParagraphStyles; }
    wxArrayString& GetAutomaticParagraphStyles() { return m_automaticParagraphStyles; }
    void SetAutomaticParagraphStyles(const wxArrayString& styles) { m_automaticParagraphStyles = styles; }

    // Record the automatic character styles used by this control
    const wxArrayString& GetAutomaticCharacterStyles() const { return m_automaticCharacterStyles; }
    wxArrayString& GetAutomaticCharacterStyles() { return m_automaticCharacterStyles; }
    void SetAutomaticCharacterStyles(const wxArrayString& styles) { m_automaticCharacterStyles = styles; }

    // Record the automatic box styles used by this control
    const wxArrayString& GetAutomaticBoxStyles() const { return m_automaticBoxStyles; }
    wxArrayString& GetAutomaticBoxStyles() { return m_automaticBoxStyles; }
    void SetAutomaticBoxStyles(const wxArrayString& styles) { m_automaticBoxStyles = styles; }

    // Record the automatic styles used by a buffer
    wxArrayString   m_automaticParagraphStyles;
    wxArrayString   m_automaticCharacterStyles;
    wxArrayString   m_automaticBoxStyles;
};


/*!
 * Utilities
 */

#endif
    // _WX_RICHTEXTAUTOSTYLES_H_
