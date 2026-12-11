/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementselector.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/06/2006 10:44:39
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBELEMENTSELECTOR_H_
#define _WBELEMENTSELECTOR_H_

/*!
 * Includes
 */
 
 #include "wbelementctrl.h"

////@begin includes
#include "wx/treectrl.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wbElementCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_ELEMENTSELECTOR 13000
#define ID_ELEMENTSELECTOR_TREE 13001
#define SYMBOL_WBELEMENTSELECTOR_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBELEMENTSELECTOR_TITLE _("Element Selector")
#define SYMBOL_WBELEMENTSELECTOR_IDNAME ID_ELEMENTSELECTOR
#define SYMBOL_WBELEMENTSELECTOR_SIZE wxSize(400, 300)
#define SYMBOL_WBELEMENTSELECTOR_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbElementSelector class declaration
 */

class wbElementSelector: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbElementSelector )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbElementSelector( );
    wbElementSelector( const wxString& toolkitModule, wxWindow* parent, wxWindowID id = SYMBOL_WBELEMENTSELECTOR_IDNAME, const wxString& caption = SYMBOL_WBELEMENTSELECTOR_TITLE, int flags = wbELEMENT_SELECTOR_DEFAULT, const wxPoint& pos = SYMBOL_WBELEMENTSELECTOR_POSITION, const wxSize& size = SYMBOL_WBELEMENTSELECTOR_SIZE, long style = SYMBOL_WBELEMENTSELECTOR_STYLE );

    /// Creation
    bool Create( const wxString& toolkitModule, wxWindow* parent, wxWindowID id = SYMBOL_WBELEMENTSELECTOR_IDNAME, const wxString& caption = SYMBOL_WBELEMENTSELECTOR_TITLE, int flags = wbELEMENT_SELECTOR_DEFAULT, const wxPoint& pos = SYMBOL_WBELEMENTSELECTOR_POSITION, const wxSize& size = SYMBOL_WBELEMENTSELECTOR_SIZE, long style = SYMBOL_WBELEMENTSELECTOR_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Gets the selected element name
    wxString GetSelectedElementName();

    /// Gets the selected element id
    int GetSelectedElementId();

    /// Is a valid element selected? (Might be intermediate node)
    bool HasValidSelection();

    /// Find id for name
    int FindIdForName(const wxString& elementName);

    /// Does this style exist?
    int HasSelectionFlag(int style) const { return (m_selectionFlags & style) != 0; }

////@begin wbElementSelector event handler declarations

    /// wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_ELEMENTSELECTOR_TREE
    void OnElementselectorTreeSelChanged( wxTreeEvent& event );

    /// wxEVT_COMMAND_TREE_ITEM_ACTIVATED event handler for ID_ELEMENTSELECTOR_TREE
    void OnElementselectorTreeItemActivated( wxTreeEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_OK
    void OnOkUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbElementSelector event handler declarations

////@begin wbElementSelector member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbElementSelector member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbElementSelector member variables
    wbElementCtrl* m_elementsCtrl;
////@end wbElementSelector member variables

    wxArrayString       m_elementNames;
    wxArrayInt          m_elementIds;
    int                 m_selectionFlags;
};

#endif
    // _WBELEMENTSELECTOR_H_
