/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextnotedialog.h
// Purpose:     The editor dialog for the note/comment tag
// Author:      Julian Smart
// Modified by: 
// Created:     04/04/2014 18:17:05
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTNOTEDIALOG_H_
#define _RICHTEXTNOTEDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

#include "richtextutils/richtextnote.h"

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTNOTEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTNOTEDIALOG_TITLE _("Comment")
#define SYMBOL_WXRICHTEXTNOTEDIALOG_IDNAME ID_RICHTEXTNOTEDIALOG
#define SYMBOL_WXRICHTEXTNOTEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTNOTEDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextNoteDialog class declaration
 */

class wxRichTextNoteDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextNoteDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextNoteDialog();
    wxRichTextNoteDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTNOTEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTNOTEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTNOTEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTNOTEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTNOTEDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTNOTEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTNOTEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTNOTEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTNOTEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTNOTEDIALOG_STYLE );

    /// Destructor
    ~wxRichTextNoteDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    wxRichTextNoteInfo& GetData() { return m_data; }
    void SetData(const wxRichTextNoteInfo& data) { m_data = data; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin wxRichTextNoteDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTDIALOG_DELETE
    void OnRichtextdialogDeleteClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextNoteDialog event handler declarations

////@begin wxRichTextNoteDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextNoteDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextNoteDialog member variables
    wxTextCtrl* m_authorCtrl;
    wxTextCtrl* m_tagsCtrl;
    wxTextCtrl* m_textCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTNOTEDIALOG = 10000,
        ID_RICHTEXTDIALOG_AUTHOR = 10001,
        ID_RICHTEXTDIALOG_TAGS = 10002,
        ID_RICHTEXTDIALOG_TEXT = 10003,
        ID_RICHTEXTDIALOG_DELETE = 10004
    };
////@end wxRichTextNoteDialog member variables

    wxRichTextNoteInfo          m_data;
    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
};

#endif
    // _RICHTEXTNOTEDIALOG_H_
