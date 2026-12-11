/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementctrl.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     21/06/2006 10:44:39
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBELEMENTCTRL_H_
#define _WBELEMENTCTRL_H_

/*!
 * Includes
 */

#include "wx/treectrl.h"

/*!
 * Forward declarations
 */

class wxTreeCtrl;

/*!
 * Styles
 */

#define wbELEMENT_SELECTOR_TOP_LEVEL        0x001
#define wbELEMENT_SELECTOR_WINDOWS          0x002
#define wbELEMENT_SELECTOR_SIZERS           0x003

#define wbELEMENT_SELECTOR_DEFAULT wbELEMENT_SELECTOR_TOP_LEVEL|wbELEMENT_SELECTOR_WINDOWS|wbELEMENT_SELECTOR_SIZERS

/*!
 * wbElementSelector class declaration
 */

class wbElementCtrl: public wxTreeCtrl
{    
    DECLARE_DYNAMIC_CLASS( wbElementCtrl )
//    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbElementCtrl( );
    wbElementCtrl( wxWindow* parent, wxWindowID id = wxID_ANY, int flags = wbELEMENT_SELECTOR_DEFAULT, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTR_HAS_BUTTONS );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = wxID_ANY, int flags = wbELEMENT_SELECTOR_DEFAULT, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTR_HAS_BUTTONS );

    /// Adds the tree content
    void AddContent(const wxString& forToolkitModule = wxEmptyString, bool force = true);

    /// Gets the selected element name
    wxString GetSelectedElementName();

    /// Gets the selected element's category name
    wxString GetSelectedElementCategory();

    /// Gets the selected element id
    int GetSelectedElementId();

    /// Is a valid element selected? (Might be intermediate node)
    bool HasValidSelection();

    /// Adds an element to the tree
    wxTreeItemId AddElement(const wxString& category, const wxString& elementName, int id);

    /// Find id for name
    int FindIdForName(const wxString& elementName);

    /// Find tree item by name
    wxTreeItemId FindItemForName(wxTreeItemId root, const wxString& sSearchFor);

    /// Set selection by name
    bool SetSelection(const wxString& name);

    /// Does this style exist?
    int HasSelectionFlag(int style) const { return (m_selectionFlags & style) != 0; }

    /// The current toolkit module that we're displaying
    const wxString& GetCurrentToolkit() const { return m_currentToolkit; }

    wxArrayString       m_elementNames;
    wxArrayInt          m_elementIds;
    int                 m_selectionFlags;
    wxString            m_currentToolkit;
};

#endif
    // _WBELEMENTCTRL_H_
