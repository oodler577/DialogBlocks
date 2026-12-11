/////////////////////////////////////////////////////////////////////////////
// Name:        filesaveproblemdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     09/07/2008 08:46:39
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _FILESAVEPROBLEMDIALOG_H_
#define _FILESAVEPROBLEMDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
////@end includes

#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

#ifndef wxDIALOG_MODAL
#define wxDIALOG_MODAL 0
#endif

////@begin control identifiers
#define SYMBOL_WXFILESAVEPROBLEMDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXFILESAVEPROBLEMDIALOG_TITLE _("File Saving Problem")
#define SYMBOL_WXFILESAVEPROBLEMDIALOG_IDNAME ID_FILESAVEPROBLEMDIALOG
#define SYMBOL_WXFILESAVEPROBLEMDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXFILESAVEPROBLEMDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxFileSaveProblemDialog class declaration
 */

class wxFileSaveProblemDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxFileSaveProblemDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxFileSaveProblemDialog();
    wxFileSaveProblemDialog( const wxString& toolTitle, const wxString& wildCard, const wxString& originalPath, wxWindow* parent, wxWindowID id = SYMBOL_WXFILESAVEPROBLEMDIALOG_IDNAME, const wxString& caption = SYMBOL_WXFILESAVEPROBLEMDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXFILESAVEPROBLEMDIALOG_POSITION, const wxSize& size = SYMBOL_WXFILESAVEPROBLEMDIALOG_SIZE, long style = SYMBOL_WXFILESAVEPROBLEMDIALOG_STYLE );

    /// Creation
    bool Create( const wxString& toolTitle, const wxString& wildCard, const wxString& originalPath, wxWindow* parent, wxWindowID id = SYMBOL_WXFILESAVEPROBLEMDIALOG_IDNAME, const wxString& caption = SYMBOL_WXFILESAVEPROBLEMDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXFILESAVEPROBLEMDIALOG_POSITION, const wxSize& size = SYMBOL_WXFILESAVEPROBLEMDIALOG_SIZE, long style = SYMBOL_WXFILESAVEPROBLEMDIALOG_STYLE );

    /// Destructor
    ~wxFileSaveProblemDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Get alternate path, if specified
    const wxString& GetAlternatePath() const { return m_alternatePath; }
    
    /// Get selected option
    int GetOption() const;
    
    /// Disable the alternate location option
    void DisableAlternateLocation();

////@begin wxFileSaveProblemDialog event handler declarations

   /// wxEVT_UPDATE_UI event handler for ID_SAVEPROBLEM_NEWFILENAME
    void OnSaveproblemNewfilenameUpdate( wxUpdateUIEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SAVEPROBLEM_BROWSE
    void OnSaveproblemBrowseClick( wxCommandEvent& event );

   /// wxEVT_UPDATE_UI event handler for ID_SAVEPROBLEM_BROWSE
    void OnSaveproblemBrowseUpdate( wxUpdateUIEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

////@end wxFileSaveProblemDialog event handler declarations

////@begin wxFileSaveProblemDialog member function declarations

   /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

   /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxFileSaveProblemDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxFileSaveProblemDialog member variables
    wxStaticText* m_dialogTitleCtrl;
    wxTextCtrl* m_originalFilenameCtrl;
    wxRadioButton* m_tryAgainCtrl;
    wxRadioButton* m_continueCtrl;
    wxRadioButton* m_cancelCtrl;
    wxRadioButton* m_differentLocationCtrl;
    wxTextCtrl* m_alternateLocationFilenameCtrl;
   /// Control identifiers
    enum {
        ID_FILESAVEPROBLEMDIALOG = 25800,
        ID_SAVEPROBLEM_ORIGINALFILE = 25801,
        ID_SAVEPROBLEM_TRYAGAIN = 25802,
        ID_SAVEPROBLEM_CONTINUE = 25803,
        ID_SAVEPROBLEM_CANCEL = 25804,
        ID_SAVEPROBLEM_NEWLOCATION = 25805,
        ID_SAVEPROBLEM_NEWFILENAME = 25806,
        ID_SAVEPROBLEM_BROWSE = 25807
    };
////@end wxFileSaveProblemDialog member variables

    wxString    m_toolTitle;
    wxString    m_wildcard;
    wxString    m_originalPath;
    wxString    m_alternatePath;
};

#endif
    // _FILESAVEPROBLEMDIALOG_H_
