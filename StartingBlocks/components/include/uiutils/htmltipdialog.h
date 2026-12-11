/////////////////////////////////////////////////////////////////////////////
// Name:        tipdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     30/08/2007 17:26:48
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _TIPDIALOG_H_
#define _TIPDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/html/htmlwin.h"
#include "wx/valgen.h"
////@end includes

#include "wx/dynarray.h"
#include "uiutils/htmlwindowenh.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxEnhancedHtmlWindow;
class wxBoxSizer;
////@end forward declarations

class wxHtmlTipProvider;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXHTMLTIPDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXHTMLTIPDIALOG_TITLE _("Tip")
#define SYMBOL_WXHTMLTIPDIALOG_IDNAME ID_TIPDIALOG
#define SYMBOL_WXHTMLTIPDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXHTMLTIPDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxHtmlTipDialog class declaration
 */

class wxHtmlTipDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxHtmlTipDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxHtmlTipDialog();
    wxHtmlTipDialog( wxHtmlTipProvider* provider, wxWindow* parent, wxWindowID id = SYMBOL_WXHTMLTIPDIALOG_IDNAME, const wxString& caption = SYMBOL_WXHTMLTIPDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXHTMLTIPDIALOG_POSITION, const wxSize& size = SYMBOL_WXHTMLTIPDIALOG_SIZE, long style = SYMBOL_WXHTMLTIPDIALOG_STYLE );

    /// Creation
    bool Create( wxHtmlTipProvider* provider, wxWindow* parent, wxWindowID id = SYMBOL_WXHTMLTIPDIALOG_IDNAME, const wxString& caption = SYMBOL_WXHTMLTIPDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXHTMLTIPDIALOG_POSITION, const wxSize& size = SYMBOL_WXHTMLTIPDIALOG_SIZE, long style = SYMBOL_WXHTMLTIPDIALOG_STYLE );

    /// Destructor
    ~wxHtmlTipDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Show a random tip
    void ShowTip();
    
    /// Sets the help files to extract the tip from
    void SetProvider(wxHtmlTipProvider* provider) { m_provider = provider; }
    wxHtmlTipProvider* GetProvider() const { return m_provider; }

////@begin wxHtmlTipDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TIPDIALOG_PREVIOUS
    void OnTipdialogPreviousClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TIPDIALOG_PREVIOUS
    void OnTipdialogPreviousUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TIPDIALOG_NEXT
    void OnTipdialogNextClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
    void OnCancelClick( wxCommandEvent& event );

////@end wxHtmlTipDialog event handler declarations

////@begin wxHtmlTipDialog member function declarations

    bool GetShowOnStartup() const { return m_showOnStartup ; }
    void SetShowOnStartup(bool value) { m_showOnStartup = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxHtmlTipDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxHtmlTipDialog member variables
    wxEnhancedHtmlWindow* m_htmlWindow;
    wxCheckBox* m_showOnStartupCtrl;
    wxBoxSizer* m_optionSizer;
    bool m_showOnStartup;
    /// Control identifiers
    enum {
        ID_TIPDIALOG = 9400,
        ID_TIPDIALOG_HTMLWINDOW = 9401,
        ID_TIPDIALOG_SHOWONSTARTUP = 9403,
        ID_TIPDIALOG_PREVIOUS = 9404,
        ID_TIPDIALOG_NEXT = 9402
    };
////@end wxHtmlTipDialog member variables

    wxHtmlTipProvider*  m_provider;
    wxArrayString       m_tipIds;
    int                 m_currentTip;
};

/*!
 * wxHtmlTipFile
 * Representation of a file from which to extract tips, and properties of the file
 */

class wxHtmlTipFile: public wxObject
{
    DECLARE_CLASS(wxHtmlTipFile)
public:
    wxHtmlTipFile(const wxHtmlTipFile& file)
    {
        Init();
        Copy(file);
    }
    wxHtmlTipFile(int id, const wxString& filename)
    {
        Init();
        m_id = id;
        m_filename = filename;
    }

    void Init();
    void Copy(const wxHtmlTipFile& file);
    void operator= (const wxHtmlTipFile& file) { Copy(file); }
    bool operator== (const wxHtmlTipFile& file) const;

    void SetFilename(const wxString& filename) { m_filename = filename; }
    const wxString& GetFilename() const { return m_filename; }

    void SetPrefix(const wxString& prefix) { m_prefix = prefix; }
    const wxString& GetPrefix() const { return m_prefix; }

    void SetLabel(const wxString& label) { m_label = label; }
    const wxString& GetLabel() const { return m_label; }

    void SetId(int id) { m_id = id; }
    int GetId() const { return m_id; }

    void SetTipCount(int count) { m_tipCount = count; }
    int GetTipCount() const { return m_tipCount; }

    void SetDigitCount(int count) { m_digitCount = count; }
    int GetDigitCount() const { return m_digitCount; }

    void SetStartFromZero(bool b) { m_startFromZero = b; }
    bool GetStartFromZero() const { return m_startFromZero; }

    void SetEnabled(bool b) { m_enabled = b; }
    bool GetEnabled() const { return m_enabled; }

    void SetLastTipIndex(int idx) { m_lastShown = idx; }
    int GetLastTipIndex() const { return m_lastShown; }

    /// Keyword of start of a section to cut from the page
    const wxString& GetCutSectionStart() const { return m_cutSectionStart; }
    void SetCutSectionStart(const wxString& keyword) { m_cutSectionStart = keyword; }

    /// Keyword of start of a section to cut from the page
    const wxString& GetCutSectionEnd() const { return m_cutSectionEnd; }
    void SetCutSectionEnd(const wxString& keyword) { m_cutSectionEnd = keyword; }

    /// Get the HTML files in the .htb file and set the tip count
    virtual bool ReadIndex();

    // Use index we read from the zip instead looking for specific filenames
    void SetUseIndex(bool useIndex) { m_useIndex = useIndex; }
    int GetUseIndex() const { return m_useIndex; }

    /// Get the index
    const wxArrayString& GetIndex() const { return m_htmlFiles; }

    /// Array of file names to exclude from loading/display, e.g. an introduction
    const wxArrayString& GetExcludeFiles() const { return m_excludeFiles;  }
    wxArrayString& GetExcludeFiles() { return m_excludeFiles;  }
    void SetExcludeFiles(const wxArrayString& files) { m_excludeFiles = files;  }
    void AddExcludeFile(const wxString& file) { m_excludeFiles.Add(file);  }

    /// Array of replacement match text
    const wxArrayString& GetReplaceText() const { return m_replaceText; }
    wxArrayString& GetReplaceText() { return m_replaceText; }
    void SetReplaceText(const wxArrayString& replace) { m_replaceText = replace; }

    /// Array of strings to replace matched text with
    const wxArrayString& GetReplaceWithText() const { return m_replaceWithText; }
    wxArrayString& GetReplaceWithText() { return m_replaceWithText; }
    void SetReplaceWithText(const wxArrayString& replaceWith) { m_replaceWithText = replaceWith; }

    /// Add replacement text
    void AddReplacement(const wxString& matchText, const wxString& replacementText)
    { m_replaceText.Add(matchText); m_replaceWithText.Add(replacementText); }

    /// Load a page from the zip/htb file
    virtual wxString LoadPage(const wxString& archive, const wxString& filename);

    /// Cut a section from the page
    virtual void CutSection(wxString& page, const wxString& startSection, const wxString& endSection);

    /// Get a random tip
    virtual wxString GetRandomTip(int* retIdx = NULL);

    /// Get the specified tip
    virtual wxString GetTip(int idx);

public:
    bool        m_enabled;          // whether enabled by the user
protected:
    wxString    m_filename;
    wxString    m_prefix;           // e.g. "tip" if tip0001.htm
    int         m_id;               // an identifier e.g. joTIPS_COOKIES
    int         m_tipCount;         // number of tips in the file
    int         m_digitCount;       // 4 if tip0001.htm
    bool        m_startFromZero;    // whether file name numbers start from 0 or 1
    int         m_lastShown;        // index of last tip, recorded to avoid the same tip being shown twice in succession
    bool        m_useIndex;         // Use index we read from the zip instead looking for specific filenames

    wxString    m_cutSectionStart;  // Keyword of start of a section to cut from the page
    wxString    m_cutSectionEnd;    // Keyword of end of a section to cut from the page
    wxArrayString   m_htmlFiles;    // Array of HTML files
    wxArrayString   m_excludeFiles; // Array of file names to exclude from display, e.g. an introduction
    wxArrayString   m_replaceText;  // Array of replacement match text
    wxArrayString   m_replaceWithText;  // Array of strings to replace matched text with
    wxString    m_label;            // Label to use in checkbox on dialog
};

WX_DECLARE_OBJARRAY(wxHtmlTipFile, wxHtmlTipFileArray);

/*!
 * wxHtmlTipProvider
 * Provider of tips
 */


class wxHtmlTipProvider: public wxObject
{
    DECLARE_CLASS(wxHtmlTipProvider)
public:
    wxHtmlTipProvider(const wxHtmlTipProvider& tips)
    {
        Init();
        Copy(tips);
    }

    wxHtmlTipProvider()
    {
    }

    void Init();
    void Copy(const wxHtmlTipProvider& tips);
    void operator =(const wxHtmlTipProvider& tips) { Copy(tips); }
    bool operator ==(const wxHtmlTipProvider& tips) const;

    void AddTipFile(const wxHtmlTipFile& file);

    wxHtmlTipFile* FindTipFile(int id) const ;

    /// Gets the number of enabled tip files
    int GetEnabledTipFileCount() const;

    /// Extracts a random tip from any enabled tip file
    wxString GetTip() { return GetTip(-1); }
    wxString GetTip(int tipFileType, wxString* tipId = NULL);

    /// Gets the specified tip, where tipId is <tip file idx>:<tip idx>
    wxString GetSpecifiedTip(const wxString& tipId);

    const wxHtmlTipFile& GetTipFile(size_t i) const { return m_tipFiles[i]; }
    wxHtmlTipFile& GetTipFile(size_t i) { return m_tipFiles[i]; }

    size_t GetCount() const { return m_tipFiles.GetCount(); }

    wxHtmlTipFileArray& GetTipFiles() { return m_tipFiles; }
    const wxHtmlTipFileArray& GetTipFiles() const { return m_tipFiles; }

protected:

    wxHtmlTipFileArray  m_tipFiles;
};

#endif
    // _TIPDIALOG_H_
