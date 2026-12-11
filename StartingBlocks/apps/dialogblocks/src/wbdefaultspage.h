/////////////////////////////////////////////////////////////////////////////
// Name:        wbdefaultspage.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/07/2007 12:39:10
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBDEFAULTSPAGE_H_
#define _WBDEFAULTSPAGE_H_

/*!
 * Includes
 */

////@begin includes
////@end includes

#include "propertystore.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxPropertyEditorCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_DEFAULT_SETTINGS 14200
#define ID_DEFAULT_SETTINGS_EDITOR 14201
#define SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL|wxPE_NO_MARGINS
#define SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_TITLE _("Default Settings Page")
#define SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_IDNAME ID_DEFAULT_SETTINGS
#define SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_SIZE wxDefaultSize
#define SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wbGlobalDefaultsSettingsPage class declaration
 */

class wbGlobalDefaultsSettingsPage: public pmSettingsPage
{    
    DECLARE_DYNAMIC_CLASS( wbGlobalDefaultsSettingsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbGlobalDefaultsSettingsPage();
    wbGlobalDefaultsSettingsPage( wxWindow* parent, wxWindowID id = SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_SIZE, long style = SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_POSITION, const wxSize& size = SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_SIZE, long style = SYMBOL_WBGLOBALDEFAULTSSETTINGSPAGE_STYLE );

    /// Destructor
    ~wbGlobalDefaultsSettingsPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Transfer data to window
    virtual bool TransferDataToWindow();

    /// Transfer data from window
    virtual bool TransferDataFromWindow();

////@begin wbGlobalDefaultsSettingsPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for wxID_STATIC
    void OnStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DEFAULT_SETTINGS_EDITOR
    void OnDefaultSettingsEditorUpdate( wxUpdateUIEvent& event );

////@end wbGlobalDefaultsSettingsPage event handler declarations

////@begin wbGlobalDefaultsSettingsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbGlobalDefaultsSettingsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbGlobalDefaultsSettingsPage member variables
    wxPropertyEditorCtrl* m_editorCtrl;
////@end wbGlobalDefaultsSettingsPage member variables

    wbPropertyStore         m_properties;
    wbPropertyStoreData*    m_data;
};

#endif
    // _WBDEFAULTSPAGE_H_
