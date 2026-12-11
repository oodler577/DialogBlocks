/////////////////////////////////////////////////////////////////////////////
// Name:        richtextbookmarkdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     28/06/2010 17:59:06
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTBOOKMARKDIALOG_H_
#define _RICHTEXTBOOKMARKDIALOG_H_


/*!
 * Includes
 */

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

class wxOptionalDialogSettings;

////@begin forward declarations
class wxBoxSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTBOOKMARKDIALOG_STYLE wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTBOOKMARKDIALOG_TITLE _("Edit Bookmark")
#define SYMBOL_WXRICHTEXTBOOKMARKDIALOG_IDNAME ID_BOOKMARKDIALOG
#define SYMBOL_WXRICHTEXTBOOKMARKDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTBOOKMARKDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextBookmarkDialog class declaration
 */

class wxRichTextBookmarkDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextBookmarkDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextBookmarkDialog();
    wxRichTextBookmarkDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBOOKMARKDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTBOOKMARKDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTBOOKMARKDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBOOKMARKDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTBOOKMARKDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBOOKMARKDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTBOOKMARKDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTBOOKMARKDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBOOKMARKDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTBOOKMARKDIALOG_STYLE );

    /// Destructor
    ~wxRichTextBookmarkDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Set/get bookmark
    void SetBookmark(const wxString& bookmark);
    wxString GetBookmark() const;

    /// Show/hide Remove Link button
    void ShowRemoveLinkButton(bool show);

    /// Whether to suggest bookmarks
    static bool GetSuggestBookmarks() { return sm_suggestBookmarks; }
    static void SetSuggestBookmarks(bool b) { sm_suggestBookmarks = b; }

    static wxOptionalDialogSettings* GetOptionalDialogSettings() { return sm_optionalDialogSettings; }
    static void SetOptionalDialogSettings(wxOptionalDialogSettings* settings) { sm_optionalDialogSettings = settings; }

    static wxString GetShowInvalidCharacterWarningString() { return wxT("InvalidCharacterWarning"); }

////@begin wxRichTextBookmarkDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_EDITBOOKMARK_REMOVE
    void OnEditbookmarkRemoveClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

////@end wxRichTextBookmarkDialog event handler declarations

////@begin wxRichTextBookmarkDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextBookmarkDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextBookmarkDialog member variables
    wxTextCtrl* m_bookmarkNameCtrl;
    wxBoxSizer* m_extraButtonSizer;
    wxButton* m_removeBookmarkButton;
    /// Control identifiers
    enum {
        ID_BOOKMARKDIALOG = 27200,
        ID_EDITBOOKMARK_BOOKMARK = 27201,
        ID_EDITBOOKMARK_REMOVE = 27202
    };
////@end wxRichTextBookmarkDialog member variables

    static bool sm_suggestBookmarks;
    static wxOptionalDialogSettings* sm_optionalDialogSettings;
};

#endif
    // _RICHTEXTBOOKMARKDIALOG_H_
