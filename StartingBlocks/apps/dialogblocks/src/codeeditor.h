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

#ifndef _WB_CODEEDITOR_H_
#define _WB_CODEEDITOR_H_

#include <wx/stc/stc.h>
#include <wx/confbase.h>
#include "symbols.h"

class wbGlobalEditorSettings;
class wbFindReplaceDialog;

/*!
 * wbEditorStyleInfo
 */

class wbEditorStyleInfo: public wxObject
{
public:
    wbEditorStyleInfo(const wbEditorStyleInfo& info)
    {
        Copy(info);
    }
    wbEditorStyleInfo(const wxString& name, const wxString& words)
    {
        m_name = name;
        m_words = words;
    }
    void Copy(const wbEditorStyleInfo& info)
    {
        m_name = info.m_name; m_words = info.m_words;
    }
    void operator= (const wbEditorStyleInfo& info)
    {
        Copy(info);
    }
    wxString    m_name;
    wxString    m_words;
};

/*!
 * wbEditorStyle
 */

#define wbFONT_STYLE_NORMAL     0
#define wbFONT_STYLE_BOLD       1
#define wbFONT_STYLE_ITALIC     2
#define wbFONT_STYLE_UPPERCASE  4
#define wbFONT_STYLE_LOWERCASE  8
#define wbFONT_STYLE_UNDERLINE  16
#define wbFONT_STYLE_HIDDEN     32

class wbEditorStyle: public wxObject
{
public:
    wbEditorStyle()
    {
        m_fontSize = -1;
        m_fontStyle = wbFONT_STYLE_NORMAL;
    }
    wbEditorStyle(const wbEditorStyle& style)
    {
        Copy(style);
    }
    wbEditorStyle(const wxString& name, const wxString& foreCol = wxT("BLACK"), const wxString& backCol = wxT("WHITE"),
        int fontStyle = wbFONT_STYLE_NORMAL, const wxString& faceName = wxEmptyString, int fontSize = -1)
    {
        m_faceName = faceName;
        m_foregroundColour = foreCol;
        m_backgroundColour = backCol;
        m_fontSize = fontSize;
        m_fontStyle = fontStyle;
        m_name = name;
    }
    void Copy(const wbEditorStyle& style)
    {
        m_name = style.m_name;
        m_backgroundColour = style.m_backgroundColour;
        m_foregroundColour = style.m_foregroundColour;
        m_faceName = style.m_faceName;
        m_fontSize = style.m_fontSize;
        m_fontStyle = style.m_fontStyle;
    }
    void operator= (const wbEditorStyle& style)
    {
        Copy(style);
    }
    bool operator== (const wbEditorStyle& style);

    /// Returns a wxWidgets font based on the current attributes,
    /// using fallbacks in globalSettings
    wxFont GetFont(const wbGlobalEditorSettings& globalSettings) const;

    /// Apply font settings if different from current font. Returns true if
    /// something changed.
    bool ApplyFont(const wxFont& font, const wbGlobalEditorSettings& globalSettings);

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
 * wbEditorLanguage
 */

class wbEditorLanguage: public wxObject
{
public:
    wbEditorLanguage();
    wbEditorLanguage(const wbEditorLanguage& lang)
    {
        Copy(lang);
    }

    wbEditorLanguage(const wxString& name, int lexer, const wxString& filePattern, int folds = 0);

    ~wbEditorLanguage()
    {
        m_styleInfo.DeleteContents(true);
        m_styleInfo.Clear();
    }

    void Init();

    void Copy(const wbEditorLanguage& lang);

    bool operator== (const wbEditorLanguage& lang) const;
    void operator= (const wbEditorLanguage& lang)
    {
        Copy(lang);
    }

    void AddStyle(const wxString& name, const wxString& words = wxEmptyString)
    {
        m_styleInfo.Append(new wbEditorStyleInfo(name, words));
    }

    size_t GetCount() const { return m_styleInfo.GetCount(); }

    wbEditorStyleInfo* GetStyle(int n) const { return (wbEditorStyleInfo*) m_styleInfo.Item(n)->GetData(); }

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
};

/*!
 * wbEditorStyleSettings
 */

class wbEditorStyleSettings: public wxObject
{
public:
    wbEditorStyleSettings(const wbEditorStyleSettings& styles)
    {
        Copy(styles);
    }
    wbEditorStyleSettings()
    {
    }
    ~wbEditorStyleSettings()
    {
        Clear();
    }

    /// Copy styles
    void Copy(const wbEditorStyleSettings& styles);

    /// Assignment
    void operator= (const wbEditorStyleSettings& styles)
    {
        Copy(styles);
    }

    /// Equality test
    bool operator== (const wbEditorStyleSettings& styles);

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
    wbEditorStyle* AddStyle(const wxString& name, const wxString& foreCol = wxT("BLACK"), const wxString& backCol = wxT("WHITE"),
        int fontStyle = wbFONT_STYLE_NORMAL, const wxString& faceName = wxEmptyString, int fontSize = -1);

    void AddStyle(wbEditorStyle* style)
    {
        m_styles.Append(style);
    }

    /// Return the number of styles
    size_t GetCount() const { return m_styles.GetCount(); }

    /// Find nth style
    wbEditorStyle* GetStyle(int n) const { return (wbEditorStyle*) m_styles.Item(n)->GetData(); }

    /// Find named style
    wbEditorStyle* FindStyle(const wxString& name) const;

    /// Dump to output
    void Dump();

    wxList  m_styles;
};

/*!
 * wbEditorLanguageSettings
 * A list of wbEditorLanguage objects
 */

class wbEditorLanguageSettings: public wxObject
{
public:
    wbEditorLanguageSettings(const wbEditorLanguageSettings& langs)
    {
        Copy(langs);
    }
    wbEditorLanguageSettings()
    {
    }
    ~wbEditorLanguageSettings()
    {
        Clear();
    }

    /// Copy styles
    void Copy(const wbEditorLanguageSettings& styles);

    /// Assignment
    void operator= (const wbEditorLanguageSettings& styles)
    {
        Copy(styles);
    }

    /// Equality test
    bool operator== (const wbEditorLanguageSettings& styles);

    /// Clear styles
    void Clear()
    {
        m_languages.DeleteContents(true);
        m_languages.Clear();
        m_languages.DeleteContents(false);
    }

    /// Initialise languages
    void InitialiseLanguages();

    /// Add a language
    void AddLanguage(wbEditorLanguage* lang)
    {
        m_languages.Append(lang);
    }

    /// Return the number of languages
    size_t GetCount() const { return m_languages.GetCount(); }

    /// Find nth language
    wbEditorLanguage* GetLanguage(int n) const { return (wbEditorLanguage*) m_languages.Item(n)->GetData(); }

    /// Find named language
    wbEditorLanguage* FindLanguage(const wxString& name) const;

    /// Find language for filename
    wbEditorLanguage* FindLanguageForFilename(const wxString& filename) const;

    /// Find language name for filename
    wxString FindLanguageNameForFilename(const wxString& filename) const;

protected:    
    wxList  m_languages;
};

/*!
 * wbGlobalEditorSettings
 */

class wbGlobalEditorSettings: public wxObject
{
public:
    wbGlobalEditorSettings(const wbGlobalEditorSettings& settings)
    {
        Copy(settings);
    }
    wbGlobalEditorSettings();

    /// Copy styles
    void Copy(const wbGlobalEditorSettings& settings);

    /// Assignment
    void operator= (const wbGlobalEditorSettings& settings)
    {
        Copy(settings);
    }

    /// Equality test
    bool operator== (const wbGlobalEditorSettings& settings);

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
 * wbEditorSettings
 */

class wbEditorSettings: public wxObject
{
public:
    wbEditorSettings();
    ~wbEditorSettings()
    {
    }

    /// Initialise all settings
    void Initialise();

    /// Initialise styles
    void InitialiseStyles();

    /// Initialise languages
    void InitialiseLanguages() { m_languages.InitialiseLanguages(); }

    /// Load styles
    bool LoadStyles(const wxString& pathPrefix, wxConfigBase& config);
    bool LoadStyles(const wxString& pathPrefix, const wxString& filename);

    /// Save styles
    bool SaveStyles(const wxString& pathPrefix, wxConfigBase& config);
    bool SaveStyles(const wxString& pathPrefix, const wxString& filename);

    void AddLanguage(wbEditorLanguage* lang)
    {
        m_languages.AddLanguage(lang);
    }

    wbEditorStyle* AddStyle(const wxString& name, const wxString& foreCol = wxT("BLACK"), const wxString& backCol = wxT("WHITE"),
        int fontStyle = wbFONT_STYLE_NORMAL, const wxString& faceName = wxEmptyString, int fontSize = -1)
    {
        return m_styles.AddStyle(name, foreCol, backCol, fontStyle, faceName, fontSize);
    }

    void AddStyle(wbEditorStyle* style)
    {
        m_styles.AddStyle(style);
    }

    /// Returns the style settings
    wbEditorStyleSettings& GetStyleSettings() { return m_styles; }

    /// Returns the language settings
    wbEditorLanguageSettings& GetLanguageSettings() { return m_languages; }

    /// Returns the global settings
    wbGlobalEditorSettings& GetGlobalSettings() { return m_globalSettings; }
    const wbGlobalEditorSettings& GetGlobalSettings() const { return m_globalSettings; }

    /// Return the number of styles
    size_t GetStyleCount() const { return m_styles.GetCount(); }

    /// Return the number of languages
    size_t GetLanguageCount() const { return m_languages.GetCount(); }

    /// Find nth style
    wbEditorStyle* GetStyle(int n) const { return m_styles.GetStyle(n); }

    /// Find named style
    wbEditorStyle* FindStyle(const wxString& name) const { return m_styles.FindStyle(name); }

    /// Find nth language
    wbEditorLanguage* GetLanguage(int n) const { return m_languages.GetLanguage(n); }

    /// Find named language
    wbEditorLanguage* FindLanguage(const wxString& name) const { return m_languages.FindLanguage(name); }

    /// Find language for filename
    wbEditorLanguage* FindLanguageForFilename(const wxString& filename) const { return m_languages.FindLanguageForFilename(filename); }

    /// Find language name for filename
    wxString FindLanguageNameForFilename(const wxString& filename) const { return m_languages.FindLanguageNameForFilename(filename); }

    wbGlobalEditorSettings  m_globalSettings;
    wbEditorStyleSettings   m_styles;
    wbEditorLanguageSettings m_languages;
};

// Language symbols: now obsolete

#define wbLANG_CPP       1
#define wbLANG_HTML      2

/*!
 * wbCodeEditorData
 * Data to be passed to and from properties dialog
 */

class wbCodeEditorData: public wxObject
{
public:
    wbCodeEditorData(const wxString& filename = wxEmptyString, const wxString& lang = wxEmptyString,
        int lineCount = 0, int currentLine = 0)
    {
        m_filename = filename;
        m_language = lang;
        m_lineCount = lineCount;
        m_currentLine = currentLine;
    }

    void Copy(const wbCodeEditorData& data)
    {
        m_filename = data.m_filename;
        m_language = data.m_language;
        m_lineCount = data.m_lineCount;
        m_currentLine = data.m_currentLine;
    }
    void operator = (const wbCodeEditorData& data)
    {
        Copy(data);
    }
    bool operator == (const wbCodeEditorData& data)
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
 * wbCodeEditorCtrl
 */

class wbCodeEditorCtrl: public wxStyledTextCtrl
{
DECLARE_CLASS(wbCodeEditorCtrl)
public:
    wbCodeEditorCtrl(
#if wbUSE_EDITOR_SETTINGS
        const wxString& defaultLang,
#else
        int defaultLang,
#endif
        wxWindow* parent, wxWindowID id, const wxString& value = wxT(""),
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);
    
    ~wbCodeEditorCtrl();

// Event handlers

//    void OnChar(wxKeyEvent& event);
//    void OnModified(wxStyledTextEvent& event);

    void OnCharAdded (wxStyledTextEvent &event);

    void OnCut(wxCommandEvent& event);
    void OnCopy(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);
    void OnUndo(wxCommandEvent& event);
    void OnRedo(wxCommandEvent& event);

    void OnUpdateCut(wxUpdateUIEvent& event);
    void OnUpdateCopy(wxUpdateUIEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);
    void OnUpdateUndo(wxUpdateUIEvent& event);
    void OnUpdateRedo(wxUpdateUIEvent& event);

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

    /// Sets up styles. TODO: take an argument representing
    /// language style.
    void SetupStyles(int lang);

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
    bool IsModified() ;

    /// Discards edits
    void DiscardEdits();

    /// Returns the number of lines
    int GetNumberOfLines() ;

#if wbUSE_EDITOR_SETTINGS
    /// Applies editor settings to this control
    bool ApplySettings(const wbEditorSettings& settings);

    /// Apply settings to all instances of this class
    static bool ApplySettingsGlobally(const wbEditorSettings& settings);

// Accessors
    /// Gets the current language
    const wxString& GetLanguage() const { return m_language; }

    /// Sets the current language
    bool SetLanguage(const wxString& language, bool applyStyles = false);
#endif

    static wxList& GetEditorCtrls() { return sm_editorCtrls; }

    /// Inserts the given include directive into an appropriate place
    /// in the code
    bool InsertIncludeDirective(const wxString& include);

    /// Helper for find/replace commands
    void DoFindReplace(bool findReplace);

    /// Finds text in the editor. flags are wxSTC flags.
    int FindString(const wxString &str, int flags, bool down = true);

    /// Set find/replace dialog
    static void SetFindReplaceDialog(wbFindReplaceDialog* dialog) { sm_findReplaceDialog = dialog; }
    static wbFindReplaceDialog* GetFindReplaceDialog() { return sm_findReplaceDialog ; }

#if wbUSE_SNIPPETS
    void OnInsertSnippet(wxCommandEvent& event);
    void OnUpdateInsertSnippet(wxUpdateUIEvent& event);
#endif

protected:
    static wxList sm_editorCtrls;
    static wbFindReplaceDialog* sm_findReplaceDialog;

#if wbUSE_EDITOR_SETTINGS
    wxString m_language;
#endif

    bool    m_replacing;
    int     m_searchStartPos;
    bool    m_loading;


DECLARE_EVENT_TABLE()
};

#endif
    // _WB_CODEEDITOR_H_

