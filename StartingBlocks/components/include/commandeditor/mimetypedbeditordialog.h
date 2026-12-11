/////////////////////////////////////////////////////////////////////////////
// Name:        mimetypedbeditordialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     30/11/2010 12:34:50
// RCS-ID:      
// Copyright:   (c) Anthemion Software Limited
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _MIMETYPEDBEDITORDIALOG_H_
#define _MIMETYPEDBEDITORDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

#include "commandeditor/mimetypedb.h"
#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_MIMETYPEDBEDITORDIALOG 10000
#define ID_MIMETYPEDBEDITORDIALOG_EXTENSIONS 10001
#define ID_MIMETYPEDBEDITORDIALOG_ADD 10002
#define ID_MIMETYPEDBEDITORDIALOG_DELETE 10003
#define ID_MIMETYPEDBEDITORDIALOG_MIME_TYPE 10004
#define ID_MIMETYPEDBEDITORDIALOG_MEDIA_TYPE 10005
#define SYMBOL_WXMIMETYPEDBEDITORDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXMIMETYPEDBEDITORDIALOG_TITLE _("Media Types Editor")
#define SYMBOL_WXMIMETYPEDBEDITORDIALOG_IDNAME ID_MIMETYPEDBEDITORDIALOG
#define SYMBOL_WXMIMETYPEDBEDITORDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXMIMETYPEDBEDITORDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxMimeTypeDbEditorDialog class declaration
 */

class wxMimeTypeDbEditorDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxMimeTypeDbEditorDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxMimeTypeDbEditorDialog();
    wxMimeTypeDbEditorDialog( wxMimeTypeDB* db, wxWindow* parent, wxWindowID id = SYMBOL_WXMIMETYPEDBEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXMIMETYPEDBEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXMIMETYPEDBEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXMIMETYPEDBEDITORDIALOG_SIZE, long style = SYMBOL_WXMIMETYPEDBEDITORDIALOG_STYLE );

    /// Creation
    bool Create( wxMimeTypeDB* db, wxWindow* parent, wxWindowID id = SYMBOL_WXMIMETYPEDBEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXMIMETYPEDBEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXMIMETYPEDBEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXMIMETYPEDBEDITORDIALOG_SIZE, long style = SYMBOL_WXMIMETYPEDBEDITORDIALOG_STYLE );

    /// Destructor
    ~wxMimeTypeDbEditorDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Data transfer
    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();
    
    /// Show item
    void ShowItem(int idx);

    /// Fill extensions control
    void FillExtensions();

////@begin wxMimeTypeDbEditorDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_MIMETYPEDBEDITORDIALOG_EXTENSIONS
    void OnMimetypedbeditordialogExtensionsSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MIMETYPEDBEDITORDIALOG_ADD
    void OnMimetypedbeditordialogAddClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MIMETYPEDBEDITORDIALOG_DELETE
    void OnMimetypedbeditordialogDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_MIMETYPEDBEDITORDIALOG_DELETE
    void OnMimetypedbeditordialogDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_MIMETYPEDBEDITORDIALOG_MIME_TYPE
    void OnMimetypedbeditordialogMimeTypeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_MIMETYPEDBEDITORDIALOG_MEDIA_TYPE
    void OnMimetypedbeditordialogMediaTypeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
    void OnCancelClick( wxCommandEvent& event );

////@end wxMimeTypeDbEditorDialog event handler declarations

////@begin wxMimeTypeDbEditorDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxMimeTypeDbEditorDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxMimeTypeDbEditorDialog member variables
    wxListBox* m_extensionsCtrl;
    wxTextCtrl* m_mimeTypeCtrl;
    wxComboBox* m_mediaTypeCtrl;
////@end wxMimeTypeDbEditorDialog member variables

    wxMimeTypeDB*   m_db;
    bool            m_ignoreUpdate;
    int             m_currentItem;
};

#endif
    // _MIMETYPEDBEDITORDIALOG_H_
