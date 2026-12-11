/////////////////////////////////////////////////////////////////////////////
// Name:        richtextoutlinestyledialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     17/05/2014 13:40:21
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTOUTLINESTYLEDIALOG_H_
#define _RICHTEXTOUTLINESTYLEDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/spinctrl.h"
#include "wx/statline.h"
////@end includes

#include "wx/richtext/richtextstyles.h"
#include "uiutils/uicustomization.h"
#include "richtextutils/richtextproperties.h"
#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxSpinCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_TITLE _("Outline Style")
#define SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_IDNAME ID_RICHTEXTOUTLINESTYLEDIALOG
#define SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextOutlineStyleDialog class declaration
 */

class wxRichTextOutlineStyleDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextOutlineStyleDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextOutlineStyleDialog();
    wxRichTextOutlineStyleDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTOUTLINESTYLEDIALOG_STYLE );

    /// Destructor
    ~wxRichTextOutlineStyleDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Set and get the outline style
    const wxRichTextOutlineStyle& GetData() { return m_data; }
    void SetData(const wxRichTextOutlineStyle& data) { m_data = data; }

    const wxRichTextStyleSheet& GetStyleSheet() const { return m_styleSheet; }
    void SetStyleSheet(const wxRichTextStyleSheet& sheet) { m_styleSheet = sheet; }

    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();
    
    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool b) { m_readOnly = b; }
    
    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin wxRichTextOutlineStyleDialog event handler declarations

    /// wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_RICHTEXTOUTLINESTYLEDIALOG_LEVEL
    void OnRichtextoutlinestyledialogLevelUpdated( wxSpinEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTOUTLINESTYLEDIALOG_NUMBER
    void OnRichtextoutlinestyledialogUpdateEditable( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTOUTLINESTYLEDIALOG_SUBLEVELS
    void OnRichtextoutlinestyledialogSublevelsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextOutlineStyleDialog event handler declarations

////@begin wxRichTextOutlineStyleDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextOutlineStyleDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextOutlineStyleDialog member variables
    wxTextCtrl* m_styleName;
    wxSpinCtrl* m_levelCtrl;
    wxChoice* m_numberStyleCtrl;
    wxComboBox* m_paragraphStyleCtrl;
    wxComboBox* m_characterStyleCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTOUTLINESTYLEDIALOG = 10000,
        ID_RICHTEXTOUTLINESTYLEDIALOG_STYLENAME = 10001,
        ID_RICHTEXTOUTLINESTYLEDIALOG_LEVEL = 10002,
        ID_RICHTEXTOUTLINESTYLEDIALOG_NUMBER = 10008,
        ID_RICHTEXTOUTLINESTYLEDIALOG_PARA_STYLE = 10003,
        ID_RICHTEXTOUTLINESTYLEDIALOG_CHAR_STYLE = 10004,
        ID_RICHTEXTOUTLINESTYLEDIALOG_SUBLEVELS = 10005,
        ID_RICHTEXTOUTLINESTYLEDIALOG_SEP_BEFORE = 10006,
        ID_RICHTEXTOUTLINESTYLEDIALOG_SEP_AFTER = 10007,
        ID_RICHTEXTOUTLINESTYLEDIALOG_STARTAT = 10009
    };
////@end wxRichTextOutlineStyleDialog member variables

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
    
    wxRichTextOutlineStyle      m_data;
    bool                        m_readOnly;
    int                         m_level;
    wxRichTextOutlineStyleItem  m_item;

    wxArrayString               m_numberStyleNames;
    wxArrayInt                  m_numberStyleIds;
    
    wxRichTextStyleSheet        m_styleSheet;
};

#endif
    // _RICHTEXTOUTLINESTYLEDIALOG_H_
