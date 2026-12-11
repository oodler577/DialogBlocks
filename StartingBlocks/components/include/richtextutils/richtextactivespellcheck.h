/////////////////////////////////////////////////////////////////////////////
// Name:        richtextactivespellcheck.h
// Purpose:     Active spellchecking (check as you type).
//              Derive from wxRichTextActiveSpellcheck to implement
//              per application.
// Author:      Julian Smart
// Modified by:
// Created:     2021-09-11
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTACTIVESPELLCHECK_H_
#define _RICHTEXTACTIVESPELLCHECK_H_

class wxRichTextCtrlEx;
class wxRichTextParagraph;
class wxRichTextActiveSpellCheckHelper;

class wxRichTextActiveSpellCheck: public wxObject
{
    DECLARE_CLASS(wxRichTextActiveSpellCheck)
public:

    // Update modes - not mutually exclusive (delayed update may be needed where cursor keys moved out of typo,
    // for example)
    enum { ImmediateUpdate = 0x01, DelayedUpdate = 0x02 };

    wxRichTextActiveSpellCheck() { Init(); Set(this); }
    ~wxRichTextActiveSpellCheck() { Init(); Set(NULL); }

    void Init() { m_enabled = false; m_updateMode = ImmediateUpdate; m_updateDelay = 1000; m_maximumSuggestionCount = 10; }

    static wxRichTextActiveSpellCheck* Get() { return sm_activeSpellCheck; }
    static void Set(wxRichTextActiveSpellCheck* s) { sm_activeSpellCheck = s; }

    void Enable(bool b) { m_enabled = b; }
    bool IsEnabled() const { return m_enabled; }

    int GetMaximumSuggestionCount() const { return m_maximumSuggestionCount; }
    void SetMaximumSuggestionCount(int count) { m_maximumSuggestionCount = count; }

    void SetUpdateMode(int mode) { m_updateMode = mode; }
    int GetUpdateMode() const { return m_updateMode; }

    /// Delay in milliseconds since last edit event before update is done
    int GetUpdateDelay() const { return m_updateDelay; }
    void SetUpdateDelay(int ms) { m_updateDelay = ms; }

    /// Call this from within your OnCharacter function to check for typos.
    /// Returns true if markup changed.
    virtual bool ApplyLocalSpellCheck(wxRichTextCtrlEx* ctrl, long pos, wxChar charPressed);

    /// Call to apply the spellcheck to the whole control.
    virtual bool ApplyGlobalSpellCheck(wxRichTextCtrlEx* ctrl, long pos);

    /// Call to apply the spellcheck to the whole buffer.
    virtual bool ApplyGlobalSpellCheck(wxRichTextBuffer& buffer);

    /// Remove markup
    virtual bool RemoveMarkup(wxRichTextBuffer& buffer);

    /// Called when a word has been added, ignored or replaced from a suggestion
    /// to allow updating of the UI, e.g. an Inspector
    virtual bool UpdateForCorrection(wxRichTextCtrlEx* ctrl, const wxString& word) { return false; }

    /// Add or delete markup. If adding markup, does a spellcheck, taking into account
    /// current container and position if needed (for example to stop it marking up word being edited)
    /// Return true if anything changed; rangeChanged has the top-level range containing what changed.
    /// If rangeOfInterest is not wxRICHTEXT_NONE, then search within 'buffer' is limited to this range.
    /// Override to implement.
    virtual bool ApplyMarkup(wxRichTextParagraphLayoutBox& buffer, wxRichTextParagraphLayoutBox* currentContainer, long currentPosition, bool addMarkup, bool deleteExistingMarkup, const wxRichTextRange& rangeOfInterest, wxRichTextRange& rangeChanged) = 0;

    /// Get suggestions
    virtual wxArrayString GetSuggestions(const wxString& word) = 0;

    /// Show the spelling dialog
    virtual bool ShowDialog(wxRichTextCtrlEx* ctrl) = 0;

    /// Show the spelling options
    virtual bool ShowOptions(wxRichTextCtrlEx* ctrl) = 0;

    /// Add the word
    virtual bool AddWord(wxRichTextCtrlEx* ctrl, const wxString& word) = 0;

    /// Ignore the word
    virtual bool IgnoreWord(wxRichTextCtrlEx* ctrl, const wxString& word) = 0;

    /// Search the web for the word
    virtual bool SearchWeb(wxRichTextCtrlEx* ctrl, const wxString& word) { return false; }

    /// Create menu
    virtual wxMenu* CreateMenu(wxRichTextActiveSpellCheckHelper& helper, wxMenu* originalContextMenu);

    /// Process menu events. Return true if processed.
    virtual bool OnMenu(wxRichTextActiveSpellCheckHelper& helper, wxCommandEvent& event);
    virtual bool OnUpdateMenu(wxRichTextActiveSpellCheckHelper& helper, wxUpdateUIEvent& event);

    bool    m_enabled;
    int     m_updateMode;
    int     m_maximumSuggestionCount;
    // Delay in milliseconds since last edit event before update is done
    int     m_updateDelay;

    static wxRichTextActiveSpellCheck* sm_activeSpellCheck;
};

// Store this in wxRichTextCtrlEx to help manage updating

class wxRichTextActiveSpellCheckHelper
{
public:
    wxRichTextActiveSpellCheckHelper(wxRichTextCtrlEx* ctrl = NULL) { m_ctrl = ctrl; }

    void Init() { m_ctrl = NULL; m_pendingUpdate = 0; m_spellCheckContextObject = NULL; m_wordPosition = -1; }

    void SetControl(wxRichTextCtrlEx* ctrl) { m_ctrl = ctrl; }
    wxRichTextCtrlEx* GetControl() const { return m_ctrl; }

    /// Set when creating context menu
    void SetSuggestions(const wxArrayString& s) { m_suggestions = s; }
    const wxArrayString& GetSuggestions() const { return m_suggestions; }

    /// The word under the menu
    void SetWord(const wxString& word) { m_word = word; }
    const wxString& GetWord() const { return m_word; }

    long GetWordPosition() const { return m_wordPosition; }
    void SetWordPosition(long pos) { m_wordPosition = pos; }

    /// Inform that a character event happened
    virtual bool InformCharacter(long pos, wxChar ch);

    /// Process the menu, returning a new menu if we returned a special menu, with
    /// the old menu appended as a submenu.
    virtual wxMenu* PossiblyCreateSpellingMenu(wxMenu* originalContextMenu, const wxPoint& pt);

    wxRichTextObject* GetSpellCheckContextObject() const { return m_spellCheckContextObject; }
    void SetSpellCheckContextObject(wxRichTextObject* obj) { m_spellCheckContextObject = obj; }

    /// Call when content was updated in some other way, e.g. paste
    virtual bool InformEdit();

    /// Call from OnIdle handler
    virtual bool ProcessIdle();

    /// Call to process any pending update immediately
    virtual bool ProcessPendingUpdate();

    /// Refresh the control now.
    /// If all is false, ignore typos under the cursor.
    virtual bool Refresh(bool all = true);

    /// Is there an update pending?
    bool PendingUpdate() const { return m_pendingUpdate != 0; }

    /// Reset pending update
    void ResetPendingUpdate() { m_pendingUpdate = 0; }

    /// Process menu events
    void OnMenu(wxCommandEvent& event);
    void OnUpdateMenu(wxUpdateUIEvent& event);

    /// The local time in seconds when an edit event occurred, or
    /// zero if no update is pending.
    wxLongLong          m_pendingUpdate;
    wxRichTextObject*   m_spellCheckContextObject;
    wxRichTextCtrlEx*   m_ctrl;
    wxArrayString       m_suggestions;
    wxString            m_word;
    long                m_wordPosition;
};

#endif
    // _RICHTEXTACTIVESPELLCHECK_H_
