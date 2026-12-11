/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementdescriptiondlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/06/2007 16:25:28
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBELEMENTDESCRIPTIONDLG_H_
#define _WBELEMENTDESCRIPTIONDLG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/html/htmlwin.h"
////@end includes

#include "wbutils.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wbHtmlWindow;
////@end forward declarations

class wbElementDescription;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_ELEMENTDESCRIPTIONDIALOG 14000
#define ID_HtmlWindow 14001
#define SYMBOL_WBELEMENTDESCRIPTIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxDIALOG_MODAL|wxTAB_TRAVERSAL
#define SYMBOL_WBELEMENTDESCRIPTIONDIALOG_TITLE _("Element Description")
#define SYMBOL_WBELEMENTDESCRIPTIONDIALOG_IDNAME ID_ELEMENTDESCRIPTIONDIALOG
#define SYMBOL_WBELEMENTDESCRIPTIONDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBELEMENTDESCRIPTIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wbElementDescriptionDialog class declaration
 */

class wbElementDescriptionDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbElementDescriptionDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbElementDescriptionDialog();
    wbElementDescriptionDialog( wbElementDescription* descr, wxWindow* parent, wxWindowID id = SYMBOL_WBELEMENTDESCRIPTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WBELEMENTDESCRIPTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBELEMENTDESCRIPTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WBELEMENTDESCRIPTIONDIALOG_SIZE, long style = SYMBOL_WBELEMENTDESCRIPTIONDIALOG_STYLE );

    /// Creation
    bool Create( wbElementDescription* descr, wxWindow* parent, wxWindowID id = SYMBOL_WBELEMENTDESCRIPTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WBELEMENTDESCRIPTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBELEMENTDESCRIPTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WBELEMENTDESCRIPTIONDIALOG_SIZE, long style = SYMBOL_WBELEMENTDESCRIPTIONDIALOG_STYLE );

    /// Destructor
    ~wbElementDescriptionDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Respond to link clicks
    void OnClickHtmlLink(wxHtmlCellEvent& event);

    /// Topic to display on close of dialog, if any
    wxString GetTopic() const { return m_topic; }

////@begin wbElementDescriptionDialog event handler declarations

////@end wbElementDescriptionDialog event handler declarations

////@begin wbElementDescriptionDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbElementDescriptionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbElementDescriptionDialog member variables
    wbHtmlWindow* m_htmlWindow;
////@end wbElementDescriptionDialog member variables

    wbElementDescription* m_descr;

    // Topic to show on close, if any
    wxString                m_topic;
};

#endif
    // _WBELEMENTDESCRIPTIONDLG_H_
