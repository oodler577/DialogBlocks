/////////////////////////////////////////////////////////////////////////////
// Name:        richtexthruledialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     12/09/2010 10:07:47
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTHRULEDIALOG_H_
#define _RICHTEXTHRULEDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
#include "wx/valgen.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "richtextutils/richtextmiscobjects.h"
#include "uiutils/scrollingdialog.h"

class wxColourSwatchEvent;

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxColourSwatch;
////@end forward declarations

class wxRichTextHRuleInfo;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTHRULEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTHRULEDIALOG_TITLE _("Horizontal Rule Properties")
#define SYMBOL_WXRICHTEXTHRULEDIALOG_IDNAME ID_RICHTEXTHRULEDIALOG
#define SYMBOL_WXRICHTEXTHRULEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTHRULEDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextHRuleDialog class declaration
 */

class wxRichTextHRuleDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextHRuleDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextHRuleDialog();
    wxRichTextHRuleDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTHRULEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTHRULEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTHRULEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTHRULEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTHRULEDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTHRULEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTHRULEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTHRULEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTHRULEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTHRULEDIALOG_STYLE );

    /// Destructor
    ~wxRichTextHRuleDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Set/get info
    wxRichTextHRuleInfo& GetInfo() { return m_info; }
    const wxRichTextHRuleInfo& GetInfo() const { return m_info; }
    void SetInfo(const wxRichTextHRuleInfo& info) { m_info = info; }

    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }
    
    void OnColourSwatchChanged(wxColourSwatchEvent& event);
    void OnBackgroundColourSwatchChanged(wxColourSwatchEvent& event);

////@begin wxRichTextHRuleDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextHRuleDialog event handler declarations

////@begin wxRichTextHRuleDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextHRuleDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextHRuleDialog member variables
    wxChoice* m_styleCtrl;
    wxChoice* m_alignmentCtrl;
    wxTextCtrl* m_widthCtrl;
    wxTextCtrl* m_heightCtrl;
    wxCheckBox* m_colourCheckBox;
    wxColourSwatch* m_colourCtrl;
    wxTextCtrl* m_boxHeightCtrl;
    wxCheckBox* m_backgroundColourCheckBox;
    wxColourSwatch* m_backgroundColourCtrl;
    wxTextCtrl* m_customCSSCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTHRULEDIALOG = 10000,
        ID_RICHTEXTHRULE_STYLE = 10001,
        ID_RICHTEXTHRULE_ALIGNMENT = 10002,
        ID_RICHTEXTHRULE_WIDTH = 10003,
        ID_RICHTEXTHRULE_HEIGHT = 10004,
        ID_RICHTEXTHRULE_COLOUR_CHECKBOX = 10005,
        ID_RICHTEXTHRULE_COLOUR = 10006,
        ID_RICHTEXTHRULE_BOX_HEIGHT = 10007,
        ID_RICHTEXTHRULE_BACKGROUND_COLOUR_CHECKBOX = 10008,
        ID_RICHTEXTHRULE_BACKGROUND_COLOUR = 10009,
        ID_RICHTEXTHRULE_CLASS = 10010,
        ID_RICHTEXTHRULE_CUSTOM_CSS = 10011
    };
////@end wxRichTextHRuleDialog member variables
    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;

    wxRichTextHRuleInfo         m_info;
};

#endif
    // _RICHTEXTHRULEDIALOG_H_
