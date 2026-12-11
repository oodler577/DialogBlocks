/////////////////////////////////////////////////////////////////////////////
// Name:        indexentrydialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     23/08/2010 10:58:17
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _INDEXENTRYDIALOG_H_
#define _INDEXENTRYDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "richtextutils/richtextindexobject.h"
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
#define SYMBOL_WXINDEXENTRYDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXINDEXENTRYDIALOG_TITLE _("Edit Index Entry")
#define SYMBOL_WXINDEXENTRYDIALOG_IDNAME ID_INDEXENTRYDIALOG
#define SYMBOL_WXINDEXENTRYDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXINDEXENTRYDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxIndexEntryDialog class declaration
 */

class wxIndexEntryDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxIndexEntryDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxIndexEntryDialog();
    wxIndexEntryDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXINDEXENTRYDIALOG_IDNAME, const wxString& caption = SYMBOL_WXINDEXENTRYDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXINDEXENTRYDIALOG_POSITION, const wxSize& size = SYMBOL_WXINDEXENTRYDIALOG_SIZE, long style = SYMBOL_WXINDEXENTRYDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXINDEXENTRYDIALOG_IDNAME, const wxString& caption = SYMBOL_WXINDEXENTRYDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXINDEXENTRYDIALOG_POSITION, const wxSize& size = SYMBOL_WXINDEXENTRYDIALOG_SIZE, long style = SYMBOL_WXINDEXENTRYDIALOG_STYLE );

    /// Destructor
    ~wxIndexEntryDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin wxIndexEntryDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_INDEXENTRYDIALOG_SEE
    void OnIndexentrydialogSeeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxIndexEntryDialog event handler declarations

////@begin wxIndexEntryDialog member function declarations

    wxString GetEntry() const { return m_entry ; }
    void SetEntry(wxString value) { m_entry = value ; }

    wxString GetKey1() const { return m_key1 ; }
    void SetKey1(wxString value) { m_key1 = value ; }

    wxString GetKey2() const { return m_key2 ; }
    void SetKey2(wxString value) { m_key2 = value ; }

    wxString GetKey3() const { return m_key3 ; }
    void SetKey3(wxString value) { m_key3 = value ; }

    wxString GetSee() const { return m_see ; }
    void SetSee(wxString value) { m_see = value ; }

    int GetType() const { return m_type ; }
    void SetType(int value) { m_type = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxIndexEntryDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxIndexEntryDialog member variables
    wxChoice* m_typeCtrl;
    wxTextCtrl* m_entryCtrl;
    wxTextCtrl* m_key1Ctrl;
    wxTextCtrl* m_key2Ctrl;
#if defined(INDEX_USE_FOUR_LEVELS)
    wxTextCtrl* m_key3Ctrl;
#endif
    wxTextCtrl* m_seeCtrl;
    wxString m_entry;
    wxString m_key1;
    wxString m_key2;
    wxString m_key3;
    wxString m_see;
    int m_type;
    /// Control identifiers
    enum {
        ID_INDEXENTRYDIALOG = 10000,
        ID_INDEXENTRYDIALOG_TYPE = 10043,
        ID_INDEXENTRYDIALOG_ENTRY = 10001,
        ID_INDEXENTRYDIALOG_KEY1 = 10002,
        ID_INDEXENTRYDIALOG_KEY2 = 10003,
        ID_INDEXENTRYDIALOG_KEY3 = 10004,
        ID_INDEXENTRYDIALOG_SEE = 10044
    };
////@end wxIndexEntryDialog member variables

    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;
};

#endif
    // _INDEXENTRYDIALOG_H_
