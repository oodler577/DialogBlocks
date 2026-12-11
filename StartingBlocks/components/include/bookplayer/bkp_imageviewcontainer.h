/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_imageviewcontainer.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     12/08/2010 16:51:58
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_IMAGEVIEWCONTAINER_H_
#define _BKP_IMAGEVIEWCONTAINER_H_


/*!
 * Includes
 */

////@begin includes
////@end includes

#include "uiutils/imageviewer.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxImageViewer;
////@end forward declarations

/*!
 * Control identifiers
 */

#ifndef wxDIALOG_MODAL
#define wxDIALOG_MODAL 0
#endif

////@begin control identifiers
#define SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxDIALOG_MODAL|wxTAB_TRAVERSAL
#define SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_TITLE wxEmptyString
#define SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_IDNAME ID_BOOKPLAYERIMAGEVIEWCONTAINER
#define SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_SIZE wxSize(400, 300)
#define SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxBookPlayerImageViewContainer class declaration
 */

class wxBookPlayerImageViewContainer: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxBookPlayerImageViewContainer )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxBookPlayerImageViewContainer();
    wxBookPlayerImageViewContainer( wxWindow* parent, wxWindowID id = SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_IDNAME, const wxPoint& pos = SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_POSITION, const wxSize& size = SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_SIZE, long style = SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_IDNAME, const wxPoint& pos = SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_POSITION, const wxSize& size = SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_SIZE, long style = SYMBOL_WXBOOKPLAYERIMAGEVIEWCONTAINER_STYLE );

    /// Destructor
    ~wxBookPlayerImageViewContainer();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Sets the image caption
    void SetCaption(const wxString& caption);

////@begin wxBookPlayerImageViewContainer event handler declarations

    /// wxEVT_IDLE event handler for ID_BOOKPLAYERIMAGEVIEWCONTAINER
    void OnIdle( wxIdleEvent& event );

////@end wxBookPlayerImageViewContainer event handler declarations

////@begin wxBookPlayerImageViewContainer member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxBookPlayerImageViewContainer member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxBookPlayerImageViewContainer member variables
    wxImageViewer* m_imageViewer;
    /// Control identifiers
    enum {
        ID_BOOKPLAYERIMAGEVIEWCONTAINER = 31050
    };
////@end wxBookPlayerImageViewContainer member variables
};

#endif
    // _BKP_IMAGEVIEWCONTAINER_H_
