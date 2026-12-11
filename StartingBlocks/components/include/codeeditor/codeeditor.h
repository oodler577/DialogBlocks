/////////////////////////////////////////////////////////////////////////////
// Name:        codeeditor.h
// Purpose:     Code editor class based on wxSTC
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-26
// RCS-ID:      $Id: codeeditor.h,v 1.3 2007/01/16 01:48:13 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _CODEEDITOR_H_
#define _CODEEDITOR_H_

#include "wx/stc/stc.h"
#include "wx/confbase.h"

class wxCodeEditorGlobalEditorSettings;
class wxCodeEditorFindReplaceDialog;

#define wbUSE_EDITOR_SETTINGS 1

/*!
 * wxCodeEditorStyleInfo
 */

class wxCodeEditorStyleInfo: public wxObject
{
public:
    wxCodeEditorStyleInfo(const wxCodeEditorStyleInfo& info)
    {
        Copy(info);
    }
    wxCodeEditorStyleInfo(const wxString& name, const wxString& words)
    {
        m_name = name;
        m_words = words;
    }
    void Copy(const wxCodeEditorStyleInfo& info)
    {
        m_name = info.m_name; m_words = info.m_words;
    }
    void operator= (const wxCodeEditorStyleInfo& info)
    {
        Copy(info);
    }
    wxString    m_name;
    wxString    m_words;
};

/*!
 * wxCodeEditorStyle
 */

#define wbFONT_STYLE_NORMAL     0
#define wbFONT_STYLE_BOLD       1
#define wbFONT_STYLE_ITALIC     2
#define wbFONT_STYLE_UPPERCASE  4
#define wbFONT_STYLE_LOWERCASE  8
#define wbFONT_STYLE_UNDERLINE  16
#define wbFONT_STYLE_HIDDEN     32

class wxCodeEditorStyle: public wxObject
{
public:
    wxCodeEditorStyle()
    {
        m_fontSize = -1;
        m_fontStyle = wbFONT_STYLE_NORMAL;
    }
    wxCodeEditorStyle(const wxCodeEditorStyle& style)
    {
        Copy(style);
    }
    wxCodeEditorStyle(const wxString& name, const wxString& foreCol = wxT("BLACK"), const wxString& backCol = wxT("WHITE"),
        int fontStyle = wbFONT_STYLE_NORMAL, const wxString& faceName = wxEmptyString, int fontSize = -1)
    {
        m_faceName = faceName;
        m_foregroundColour = foreCol;
        m_backgroundColour = backCol;
        m_fontSize = fontSize;
        m_fontStyle = fontStyle;
        m_name = name;
    }
    void Copy(const wxCodeEditorStyle& style)
    {
        m_name = style.m_name;
        m_backgroundColour = style.m_backgroundColour;
        m_foregroundColour = style.m_foregroundColour;
        m_faceName = style.m_faceName;
        m_fontSize = style.m_fontSize;
        m_fontStyle = style.m_fontStyle;
    }
    void operator= (const wxCodeEditorStyle& style)
    {
        Copy(style);
    }
    bool operator== (const wxCodeEditorStyle& style);

    /// Returns a wxWidgets font based on the current attributes,
    /// using fallbacks in globalSettings
    wxFont GetFont(const wxCodeEditorGlobalEditorSettings& globalSettings) const;

    /// Apply font settings if different from current font. Returns true if
    /// something changed.
    bool ApplyFont(const wxFont& font, const wxCodeEditorGlobalEditorSettings& globalSettings);

    /// Convert a colour name or hex value to a wxColour
    wxColour GetColour(const wxString& colourName) const;

    /// Convert a colour to a hex value
    wxString GetColourHex(const wxColour& colour) const;

    /// Dump to output
    void Dump();

    wxString    m_name;
    wxString    m_backgroundColour;
    wxString    m_foregroundColour;
    wxString    m_faceName;
    int         m_fontSize;
    int         m_fontStyle;
};

/*!
 * wxCodeEditorLanguage
 */

class wxCodeEditorLanguage: public wxObject
{
public:
    wxCodeEditorLanguage();
    wxCodeEditorLanguage(const wxCodeEditorLanguage& lang)
    {
        Copy(lang);
    }

    wxCodeEditorLanguage(const wxString& name, int lexer, const wxString& filePattern, int folds = 0);

    ~wxCodeEditorLanguage()
    {
        m_styleInfo.DeleteContents(true);
        m_styleInfo.Clear();
    }

    void Init();

    void Copy(const wxCodeEditorLanguage& lang);

    bool operator== (const wxCodeEditorLanguage& lang) const;
    void operator= (const wxCodeEditorLanguage& lang)
    {
        Copy(lang);
    }

    void AddStyle(const wxString& name, const wxString& words = wxEmptyString)
    {
        m_styleInfo.Append(new wxCodeEditorStyleInfo(name, words));
    }

    size_t GetCount() const { return m_styleInfo.GetCount(); }

    wxCodeEditorStyleInfo* GetStyle(int n) const { return (wxCodeEditorStyleInfo*) m_styleInfo.Item(n)->GetData(); }

    const wxArrayString& GetKeywords() const { return m_keywords; }
    void SetKeywords(const wxArrayString& keywords) { m_keywords = keywords; }
    void SetKeywords(int i, const wxString& keywords) { m_keywords[i] = keywords; }

    wxString    m_name;
    wxString    m_filePattern;
    int         m_lexer;
    int         m_folds;
    int         m_indentSize;
    int         m_tabWidth;
    wxList      m_styleInfo;

    bool        m_wordWrap;
    bool        m_enableSyntaxHighlighting;
    bool        m_showLineNumbers;
    bool        m_showLineEndings;
    bool        m_showWhiteSpace;
    bool        m_autoIndent;
    bool        m_readOnly;
    bool        m_useTabs;
    wxString    m_faceName;
    int         m_pointSize;

    // New: put keywords in a fixed array, not with styles.
    // We need to be able to specify the keyword indices directly
    // according to how the lexer works: the positions are important.
    wxArrayString   m_keywords;
};

/*!
 * wxCodeEditorStyleSettings
 */

class wxCodeEditorStyleSettings: public wxObject
{
public:
    wxCodeEditorStyleSettings(const wxCodeEditorStyleSettings& styles)
    {
        Copy(styles);
    }
    wxCodeEditorStyleSettings()
    {
    }
    ~wxCodeEditorStyleSettings()
    {
        Clear();
    }

    /// Copy styles
    void Copy(const wxCodeEditorStyleSettings& styles);

    /// Assignment
    void operator= (const wxCodeEditorStyleSettings& styles)
    {
        Copy(styles);
    }

    /// Equality test
    bool operator== (const wxCodeEditorStyleSettings& styles);

    /// Clear styles
    void Clear()
    {
        m_styles.DeleteContents(true);
        m_styles.Clear();
        m_styles.DeleteContents(false);
    }

    /// Initialise styles
    void InitialiseStyles();

    /// Add a style
    wxCodeEditorStyle* AddStyle(const wxString& name, const wxString& foreCol = wxT("BLACK"), const wxString& backCol = wxT("WHITE"),
        int fontStyle = wbFONT_STYLE_NORMAL, const wxString& faceName = wxEmptyString, int fontSize = -1);

    void AddStyle(wxCodeEditorStyle* style)
    {
        m_styles.Append(style);
    }

    /// Return the number of styles
    size_t GetCount() const { return m_styles.GetCount(); }

    /// Find nth style
    wxCodeEditorStyle* GetStyle(int n) const { return (wxCodeEditorStyle*) m_styles.Item(n)->GetData(); }

    /// Find named style
    wxCodeEditorStyle* FindStyle(const wxString& name) const;

    /// Dump to output
    void Dump();

    wxList  m_styles;
};

/*!
 * wxCodeEditorLanguageSettings
 * A list of wxCodeEditorLanguage objects
 */

class wxCodeEditorLanguageSettings: public wxObject
{
public:
    wxCodeEditorLanguageSettings(const wxCodeEditorLanguageSettings& langs)
    {
        Copy(langs);
    }
    wxCodeEditorLanguageSettings()
    {
    }
    ~wxCodeEditorLanguageSettings()
    {
        Clear();
    }

    /// Copy styles
    void Copy(const wxCodeEditorLanguageSettings& styles);

    /// Assignment
    void operator= (const wxCodeEditorLanguageSettings& styles)
    {
        Copy(styles);
    }

    /// Equality test
    bool operator== (const wxCodeEditorLanguageSettings& styles);

    /// Clear styles
    void Clear()
    {
        m_languages.DeleteContents(true);
        m_languages.Clear();
        m_languages.DeleteContents(false);
    }

    /// Initialise languages
    void InitialiseLanguages(const wxArrayString& validLanguages);

    /// Add a language
    void AddLanguage(wxCodeEditorLanguage* lang)
    {
        m_languages.Append(lang);
    }

    /// Return the number of languages
    size_t GetCount() const { return m_languages.GetCount(); }

    /// Find nth language
    wxCodeEditorLanguage* GetLanguage(int n) const { return (wxCodeEditorLanguage*) m_languages.Item(n)->GetData(); }

    /// Find named language
    wxCodeEditorLanguage* FindLanguage(const wxString& name) const;

    /// Find language for filename
    wxCodeEditorLanguage* FindLanguageForFilename(const wxString& filename) const;

    /// Find language name for filename
    wxString FindLanguageNameForFilename(const wxString& filename) const;

protected:    
    wxList  m_languages;
};

/*!
 * wxCodeEditorGlobalEditorSettings
 */

class wxCodeEditorGlobalEditorSettings: public wxObject
{
public:
    wxCodeEditorGlobalEditorSettings(const wxCodeEditorGlobalEditorSettings& settings)
    {
        Copy(settings);
    }
    wxCodeEditorGlobalEditorSettings();

    /// Copy styles
    void Copy(const wxCodeEditorGlobalEditorSettings& settings);

    /// Assignment
    void operator= (const wxCodeEditorGlobalEditorSettings& settings)
    {
        Copy(settings);
    }

    /// Equality test
    bool operator== (const wxCodeEditorGlobalEditorSettings& settings);

    bool m_enableSyntaxHighlighting;
    bool m_enableFolding;
    bool m_enableIndent;

    bool m_initialReadOnly;
    bool m_initialOverType;
    bool m_initialWrapMode;

    bool m_enableDisplayEOL;
    bool m_enableIndentGuide;
    bool m_enableShowLineNumbers;
    bool m_enableLongLineMarkers;
    bool m_enableShowWhiteSpace;

    bool m_findWholeWords;
    bool m_findMatchCase;
    bool m_findRegularExpression;

    int         m_pointSize;
    wxString    m_faceName;
    int         m_marginWidth;
};

/*!
 * wxCodeEditorSettings
 */

class wxCodeEditorSettings: public wxObject
{
public:
    wxCodeEditorSettings();
    ~wxCodeEditorSettings()
    {
    }

    /// Initialise all settings
    void Initialise(const wxArrayString& validLanguages);

    /// Initialise styles
    void InitialiseStyles();

    /// Initialise languages
    void InitialiseLanguages(const wxArrayString& validLanguages) { m_languages.InitialiseLanguages(validLanguages); }

    /// Load styles
    bool LoadStyles(const wxString& pathPrefix, wxConfigBase& config);
    bool LoadStyles(const wxString& pathPrefix, const wxString& filename);

    /// Save styles
    bool SaveStyles(const wxString& pathPrefix, wxConfigBase& config);
    bool SaveStyles(const wxString& pathPrefix, const wxString& filename);

    void AddLanguage(wxCodeEditorLanguage* lang)
    {
        m_languages.AddLanguage(lang);
    }

    wxCodeEditorStyle* AddStyle(const wxString& name, const wxString& foreCol = wxT("BLACK"), const wxString& backCol = wxT("WHITE"),
        int fontStyle = wbFONT_STYLE_NORMAL, const wxString& faceName = wxEmptyString, int fontSize = -1)
    {
        return m_styles.AddStyle(name, foreCol, backCol, fontStyle, faceName, fontSize);
    }

    void AddStyle(wxCodeEditorStyle* style)
    {
        m_styles.AddStyle(style);
    }

    /// Returns the style settings
    wxCodeEditorStyleSettings& GetStyleSettings() { return m_styles; }

    /// Returns the language settings
    wxCodeEditorLanguageSettings& GetLanguageSettings() { return m_languages; }

    /// Returns the global settings
    wxCodeEditorGlobalEditorSettings& GetGlobalSettings() { return m_globalSettings; }
    const wxCodeEditorGlobalEditorSettings& GetGlobalSettings() const { return m_globalSettings; }

    /// Return the number of styles
    size_t GetStyleCount() const { return m_styles.GetCount(); }

    /// Return the number of languages
    size_t GetLanguageCount() const { return m_languages.GetCount(); }

    /// Find nth style
    wxCodeEditorStyle* GetStyle(int n) const { return m_styles.GetStyle(n); }

    /// Find named style
    wxCodeEditorStyle* FindStyle(const wxString& name) const { return m_styles.FindStyle(name); }

    /// Find nth language
    wxCodeEditorLanguage* GetLanguage(int n) const { return m_languages.GetLanguage(n); }

    /// Find named language
    wxCodeEditorLanguage* FindLanguage(const wxString& name) const { return m_languages.FindLanguage(name); }

    /// Find language for filename
    wxCodeEditorLanguage* FindLanguageForFilename(const wxString& filename) const { return m_languages.FindLanguageForFilename(filename); }

    /// Find language name for filename
    wxString FindLanguageNameForFilename(const wxString& filename) const { return m_languages.FindLanguageNameForFilename(filename); }

    wxCodeEditorGlobalEditorSettings    m_globalSettings;
    wxCodeEditorStyleSettings           m_styles;
    wxCodeEditorLanguageSettings        m_languages;
};

// Language symbols: now obsolete

#define wbLANG_CPP       1
#define wbLANG_HTML      2

/*!
 * wxCodeEditorData
 * Data to be passed to and from properties dialog
 */

class wxCodeEditorData: public wxObject
{
public:
    wxCodeEditorData(const wxString& filename = wxEmptyString, const wxString& lang = wxEmptyString,
        int lineCount = 0, int currentLine = 0)
    {
        m_filename = filename;
        m_language = lang;
        m_lineCount = lineCount;
        m_currentLine = currentLine;
    }

    void Copy(const wxCodeEditorData& data)
    {
        m_filename = data.m_filename;
        m_language = data.m_language;
        m_lineCount = data.m_lineCount;
        m_currentLine = data.m_currentLine;
    }
    void operator = (const wxCodeEditorData& data)
    {
        Copy(data);
    }
    bool operator == (const wxCodeEditorData& data)
    {
        return (m_filename == data.m_filename &&
                m_language == data.m_language &&
                m_lineCount == data.m_lineCount &&
                m_currentLine == data.m_currentLine);
    }

    wxString    m_filename;
    wxString    m_language;
    int         m_lineCount;
    int         m_currentLine;
};


/*!
 * wxCodeEditorCtrl
 */

class wxCodeEditorCtrl: public wxStyledTextCtrl
{
DECLARE_DYNAMIC_CLASS(wxCodeEditorCtrl)
public:
    wxCodeEditorCtrl() { Init(); }
    wxCodeEditorCtrl(
        const wxString& defaultLang,
        wxWindow* parent, wxWindowID id, const wxString& value = wxT(""),
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);
    wxCodeEditorCtrl(
        wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

    bool Create(
        const wxString& defaultLang,
        wxWindow* parent, wxWindowID id, const wxString& value = wxT(""),
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

    bool Create(
        wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);
    
    ~wxCodeEditorCtrl();

    void Init();

// Event handlers

//    void OnChar(wxKeyEvent& event);
    void OnModified(wxStyledTextEvent& event);
    void OnCharAdded (wxStyledTextEvent &event);
    void OnChar(wxKeyEvent& event);
    void OnKeyDown(wxKeyEvent& event);
    void OnScroll(wxScrollEvent& event);
    void OnScrollWin(wxScrollWinEvent& event);

    void OnCut(wxCommandEvent& event);
    void OnCopy(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);
    void OnUndo(wxCommandEvent& event);
    void OnRedo(wxCommandEvent& event);
    void OnSelectAll(wxCommandEvent& event);

    void OnUpdateCut(wxUpdateUIEvent& event);
    void OnUpdateCopy(wxUpdateUIEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);
    void OnUpdateUndo(wxUpdateUIEvent& event);
    void OnUpdateRedo(wxUpdateUIEvent& event);
    void OnUpdateSelectAll(wxUpdateUIEvent& event);

    void OnFind(wxCommandEvent& event);
    void OnFindNext(wxCommandEvent& event);
    void OnReplace(wxCommandEvent& event);
    void OnReplaceNext(wxCommandEvent& event);
    void OnGoto(wxCommandEvent& event);

    void OnUpdateFind(wxUpdateUIEvent& event);
    void OnUpdateFindNext(wxUpdateUIEvent& event);
    void OnUpdateReplace(wxUpdateUIEvent& event);
    void OnUpdateReplaceNext(wxUpdateUIEvent& event);
    void OnUpdateGoto(wxUpdateUIEvent& event);

    void OnUpdateUI(wxStyledTextEvent &event);

    // Override to detect modification
    virtual void OnModify() {}

// Operations

    int GetLongestLinePixelWidth(int top_line = -1, int bottom_line = -1);
    void AdjustHorizontalScrolling();

// Compatibility with wxTextCtrl

    /// Sets the string value.
    void SetValue(const wxString& value);

    /// Gets the string value.
    wxString GetValue() ;

    /// Sets the insertion point.
    void SetInsertionPoint(long i);

    /// Loads the file.
    bool LoadFile(const wxString& filename, const wxString& encoding = wxEmptyString);

    /// Saves the file.
    bool SaveFile(const wxString& filename, const wxString& projectFilename = wxEmptyString, const wxString& encoding = wxEmptyString);

    /// Can we cut text?
    bool CanCut();

    /// Can we copy text?
    bool CanCopy();

    /// Gets the last position in the control.
    long GetLastPosition() ;

    /// Gets the text in the given range.
    wxString GetRange(long start, long end) ;

    /// Displays content at the given position.
    void ShowPosition(long pos);

    /// Replaces text in the given range.
    void Replace(long from, long to, const wxString& value);

    /// Returns the insertion point.
    long GetInsertionPoint() ;

    /// Returns the range of the current selection.
    void GetSelection(long* from, long* to) ;

    /// Has the text been modified?
    bool IsModified() const { return m_modified; }

    /// Set the modified flag
    void Modify(bool modify = true) { m_modified = modify; }

    /// Discards edits
    void DiscardEdits();

    /// Returns the number of lines
    int GetNumberOfLines() ;

    /// Applies editor settings to this control
    bool ApplySettings(const wxCodeEditorSettings& settings);

    /// Apply settings to all instances of this class
    static bool ApplySettingsGlobally(const wxCodeEditorSettings& settings);

// Accessors
    /// Gets the current language
    const wxString& GetLanguage() const { return m_language; }

    /// Sets the current language
    bool SetLanguage(const wxString& language, bool applyStyles = false);

    static wxList& GetEditorCtrls() { return sm_editorCtrls; }

    /// Inserts the given include directive into an appropriate place
    /// in the code
    bool InsertIncludeDirective(const wxString& include);

    /// Helper for find/replace commands
    void DoFindReplace(bool findReplace);

    /// Finds text in the editor. flags are wxSTC flags.
    int FindString(const wxString &str, int flags, bool down = true);

    /// Set find/replace dialog
    static void SetFindReplaceDialog(wxCodeEditorFindReplaceDialog* dialog) { sm_findReplaceDialog = dialog; }
    static wxCodeEditorFindReplaceDialog* GetFindReplaceDialog() { return sm_findReplaceDialog ; }

    /// Override to provide storage for editor settings
    virtual wxCodeEditorSettings* GetEditorSettings() { return NULL; }

    void BeginIgnoringUpdates() { m_ignoreUpdates ++; }
    void EndIgnoringUpdates() { m_ignoreUpdates --; }

    int IgnoringUpdates() const { return m_ignoreUpdates > 0; }
protected:
    static wxList sm_editorCtrls;
    static wxCodeEditorFindReplaceDialog* sm_findReplaceDialog;

    wxString    m_language;
    bool        m_replacing;
    int         m_searchStartPos;
    bool        m_loading;
    bool        m_modified;
    int         m_ignoreUpdates;

DECLARE_EVENT_TABLE()
};

class wxCodeEditorIgnoreUpdates
{
public:
    wxCodeEditorIgnoreUpdates(wxCodeEditorCtrl* ctrl)
    {
        m_ctrl = ctrl;
        if (ctrl) ctrl->BeginIgnoringUpdates();
    }
    ~wxCodeEditorIgnoreUpdates() { if (m_ctrl) m_ctrl->EndIgnoringUpdates(); }
    
    wxCodeEditorCtrl* m_ctrl;
};

#endif
    // _CODEEDITOR_H_

