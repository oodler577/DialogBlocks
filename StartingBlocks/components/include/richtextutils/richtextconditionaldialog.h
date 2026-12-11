/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextconditionaldialog.h
// Purpose:     The editor dialog for the conditional content tag
// Author:      Julian Smart
// Modified by: 
// Created:     04/04/2014 18:17:05
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTCONDITIONALDIALOG_H_
#define _RICHTEXTCONDITIONALDIALOG_H_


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

#include "richtextutils/richtextconditional.h"

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_TITLE _("Conditional Content")
#define SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_IDNAME ID_RICHTEXTNOTEDIALOG
#define SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextConditionalContentDialog class declaration
 */

class wxRichTextConditionalContentDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextConditionalContentDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextConditionalContentDialog();
    wxRichTextConditionalContentDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTCONDITIONALCONTENTDIALOG_STYLE );

    /// Destructor
    ~wxRichTextConditionalContentDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    wxRichTextConditionalContentInfo& GetData() { return m_data; }
    void SetData(const wxRichTextConditionalContentInfo& data) { m_data = data; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin wxRichTextConditionalContentDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTDIALOG_DELETE
    void OnRichtextdialogDeleteClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextConditionalContentDialog event handler declarations

////@begin wxRichTextConditionalContentDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextConditionalContentDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextConditionalContentDialog member variables
    wxTextCtrl* m_tagsCtrl;
    wxTextCtrl* m_textCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTNOTEDIALOG = 10000,
        ID_RICHTEXTDIALOG_TAGS = 10002,
        ID_RICHTEXTDIALOG_TEXT = 10003,
        ID_RICHTEXTDIALOG_DELETE = 10004
    };
////@end wxRichTextConditionalContentDialog member variables

    wxRichTextConditionalContentInfo    m_data;
    static wxUICustomization*           sm_uiCustomization;
    static long                         sm_helpId;
};

#endif
    // _RICHTEXTCONDITIONALDIALOG_H_
