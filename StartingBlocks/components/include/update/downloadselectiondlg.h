/////////////////////////////////////////////////////////////////////////////
// Name:        downloadselectiondlg.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     04/11/2007 10:50:02
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _DOWNLOADSELECTIONDLG_H_
#define _DOWNLOADSELECTIONDLG_H_

class wxDistributionArray;

/*!
 * Includes
 */

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_DOWNLOADSELECTIONDIALOG 30000
#define ID_DOWNLOADS 30001
#define ID_VIEW_RELEASE_NOTES 30002
#define SYMBOL_WXDOWNLOADSELECTIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXDOWNLOADSELECTIONDIALOG_TITLE _("Updates")
#define SYMBOL_WXDOWNLOADSELECTIONDIALOG_IDNAME ID_DOWNLOADSELECTIONDIALOG
#define SYMBOL_WXDOWNLOADSELECTIONDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WXDOWNLOADSELECTIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxDownloadSelectionDialog class declaration
 */

class wxDownloadSelectionDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxDownloadSelectionDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxDownloadSelectionDialog();
    wxDownloadSelectionDialog( wxDistributionArray* distributions, wxWindow* parent, wxWindowID id = SYMBOL_WXDOWNLOADSELECTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXDOWNLOADSELECTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXDOWNLOADSELECTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXDOWNLOADSELECTIONDIALOG_SIZE, long style = SYMBOL_WXDOWNLOADSELECTIONDIALOG_STYLE );

    /// Creation
    bool Create( wxDistributionArray* distributions, wxWindow* parent, wxWindowID id = SYMBOL_WXDOWNLOADSELECTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXDOWNLOADSELECTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXDOWNLOADSELECTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXDOWNLOADSELECTIONDIALOG_SIZE, long style = SYMBOL_WXDOWNLOADSELECTIONDIALOG_STYLE );

    /// Destructor
    ~wxDownloadSelectionDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// GetSelection
    int GetSelection() const ;

    /// View an HTML file
    static bool ViewHTMLFile(const wxString& url);

////@begin wxDownloadSelectionDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_VIEW_RELEASE_NOTES
    void OnViewReleaseNotesClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_VIEW_RELEASE_NOTES
    void OnViewReleaseNotesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_OK
    void OnOkUpdate( wxUpdateUIEvent& event );

////@end wxDownloadSelectionDialog event handler declarations

////@begin wxDownloadSelectionDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxDownloadSelectionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxDownloadSelectionDialog member variables
    wxListBox* m_distributionListBox;
////@end wxDownloadSelectionDialog member variables

    wxDistributionArray* m_distributions;
};

#endif
    // _DOWNLOADSELECTIONDLG_H_
