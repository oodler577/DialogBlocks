/////////////////////////////////////////////////////////////////////////////
// Name:        clipmanager/cliplibrarydialog.h
// Purpose:     A dialog for inserting/managing clips
// Author:      Julian Smart
// Modified by: 
// Created:     06/02/2015 16:43:12
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _CLIPLIBRARYDIALOG_H_
#define _CLIPLIBRARYDIALOG_H_


/*!
 * Includes
 */

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxClipLibraryCollectionWindow;
////@end forward declarations

class wxClipLibraryCollectionSource;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXCLIPLIBRARYDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXCLIPLIBRARYDIALOG_TITLE _("Clip Library")
#define SYMBOL_WXCLIPLIBRARYDIALOG_IDNAME ID_CLIPLIBRARYDIALOG
#define SYMBOL_WXCLIPLIBRARYDIALOG_SIZE wxSize(333, 308)
#define SYMBOL_WXCLIPLIBRARYDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxClipLibraryDialog class declaration
 */

class wxClipLibraryDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxClipLibraryDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxClipLibraryDialog();
    wxClipLibraryDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXCLIPLIBRARYDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCLIPLIBRARYDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCLIPLIBRARYDIALOG_POSITION, const wxSize& size = SYMBOL_WXCLIPLIBRARYDIALOG_SIZE, long style = SYMBOL_WXCLIPLIBRARYDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXCLIPLIBRARYDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCLIPLIBRARYDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCLIPLIBRARYDIALOG_POSITION, const wxSize& size = SYMBOL_WXCLIPLIBRARYDIALOG_SIZE, long style = SYMBOL_WXCLIPLIBRARYDIALOG_STYLE );

    /// Destructor
    ~wxClipLibraryDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Data transfer
    virtual bool TransferDataToWindow();

    wxClipLibraryCollectionWindow* GetClipWindow() const { return m_clipWindow; }
    
    void SetCollectionSource(wxClipLibraryCollectionSource* source);
    wxClipLibraryCollectionSource* GetCollectionSource() const { return m_collectionSource; }

////@begin wxClipLibraryDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_OK
    void OnOkUpdate( wxUpdateUIEvent& event );

////@end wxClipLibraryDialog event handler declarations

////@begin wxClipLibraryDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxClipLibraryDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxClipLibraryDialog member variables
    wxClipLibraryCollectionWindow* m_clipWindow;
    /// Control identifiers
    enum {
        ID_CLIPLIBRARYDIALOG = 10000,
        ID_CLIPLIBRARYDIALOG_CLIPWINDOW = 10001
    };
////@end wxClipLibraryDialog member variables

    wxClipLibraryCollectionSource* m_collectionSource;
};

#endif
    // _CLIPLIBRARYDIALOG_H_
