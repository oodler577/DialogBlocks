/////////////////////////////////////////////////////////////////////////////
// Name:        wbintegritycheckerpanel.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     02/06/2007 20:25:55
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBINTEGRITYCHECKERPANEL_H_
#define _WBINTEGRITYCHECKERPANEL_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/listctrl.h"
#include "wx/html/htmlwin.h"
////@end includes

#include "wbutils.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxListCtrl;
class wbIntegrityCheckerHtmlWindow;
////@end forward declarations

// The specialised HTML window
class wbIntegrityCheckerHtmlWindow: public wbHtmlWindow
{
public:
    wbIntegrityCheckerHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style);

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);
};

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_INTEGRITYCHECKERPANEL 13900
#define ID_INTEGRITYCHECKER_CHECK_NOW 13902
#define ID_INTEGRITYCHECKER_OPTIONS 13903
#define ID_INTEGRITYCHECKER_GAUGE 13901
#define ID_INTEGRITYCHECKER_LISTCTRL 13904
#define ID_INTEGRITYCHECKER_DESCRIPTION 13905
#define SYMBOL_WBINTEGRITYCHECKERPANEL_STYLE wxRESIZE_BORDER|wxDIALOG_MODAL|wxTAB_TRAVERSAL
#define SYMBOL_WBINTEGRITYCHECKERPANEL_TITLE _("wbIntegrityCheckerPanel")
#define SYMBOL_WBINTEGRITYCHECKERPANEL_IDNAME ID_INTEGRITYCHECKERPANEL
#define SYMBOL_WBINTEGRITYCHECKERPANEL_SIZE wxSize(400, 300)
#define SYMBOL_WBINTEGRITYCHECKERPANEL_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wbIntegrityCheckerPanel class declaration
 */

class wbIntegrityCheckerPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wbIntegrityCheckerPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbIntegrityCheckerPanel();
    wbIntegrityCheckerPanel( wxWindow* parent, wxWindowID id = SYMBOL_WBINTEGRITYCHECKERPANEL_IDNAME, const wxPoint& pos = SYMBOL_WBINTEGRITYCHECKERPANEL_POSITION, const wxSize& size = SYMBOL_WBINTEGRITYCHECKERPANEL_SIZE, long style = SYMBOL_WBINTEGRITYCHECKERPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBINTEGRITYCHECKERPANEL_IDNAME, const wxPoint& pos = SYMBOL_WBINTEGRITYCHECKERPANEL_POSITION, const wxSize& size = SYMBOL_WBINTEGRITYCHECKERPANEL_SIZE, long style = SYMBOL_WBINTEGRITYCHECKERPANEL_STYLE );

    /// Destructor
    ~wbIntegrityCheckerPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    wxListCtrl* GetListCtrl() const { return m_listCtrl; }
    wbIntegrityCheckerHtmlWindow* GetDescriptionCtrl() const { return m_descriptionCtrl; }
    
    void ProgressStart(int noSteps);
    void ProgressTick(const wxString& msg = wxEmptyString);
    void ProgressEnd();

////@begin wbIntegrityCheckerPanel event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INTEGRITYCHECKER_CHECK_NOW
    void OnIntegritycheckerCheckNowClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_INTEGRITYCHECKER_CHECK_NOW
    void OnIntegritycheckerCheckNowUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INTEGRITYCHECKER_OPTIONS
    void OnIntegritycheckerOptionsClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_LIST_ITEM_SELECTED event handler for ID_INTEGRITYCHECKER_LISTCTRL
    void OnIntegritycheckerListctrlSelected( wxListEvent& event );

    /// wxEVT_COMMAND_LIST_ITEM_ACTIVATED event handler for ID_INTEGRITYCHECKER_LISTCTRL
    void OnIntegritycheckerListctrlItemActivated( wxListEvent& event );

////@end wbIntegrityCheckerPanel event handler declarations

////@begin wbIntegrityCheckerPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbIntegrityCheckerPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbIntegrityCheckerPanel member variables
    wxBoxSizer* m_toolbarSizer;
    wxStaticText* m_msg;
    wxGauge* m_gauge;
    wxListCtrl* m_listCtrl;
    wbIntegrityCheckerHtmlWindow* m_descriptionCtrl;
////@end wbIntegrityCheckerPanel member variables

    int m_stepCount;
};

#endif
    // _WBINTEGRITYCHECKERPANEL_H_
