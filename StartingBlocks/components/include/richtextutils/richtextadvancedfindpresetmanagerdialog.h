/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfindpresetmanagerdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     12/18/17 16:22:10
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_H_
#define _RICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_H_

/*!
 * Includes
 */
 
#include "richtextutils/richtextadvancedfindpresetmanagerpanel.h"
#include "uiutils/uicustomization.h"

////@begin includes
#include "wx/statline.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxRichTextAdvancedFindPresetManagerPanel;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_TITLE _("Find and Replace Presets")
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_IDNAME ID_RICHTEXTADVANCEDFINDPRESETMANAGERDIALOG
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxRichTextAdvancedFindPresetManagerDialog class declaration
 */

class wxRichTextAdvancedFindPresetManagerDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextAdvancedFindPresetManagerDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextAdvancedFindPresetManagerDialog();
    wxRichTextAdvancedFindPresetManagerDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_STYLE );

    /// Destructor
    ~wxRichTextAdvancedFindPresetManagerDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

#if 0
    wxRichTextAdvancedFindPresets* GetPresets() const { return m_presets; }
    void SetPresets(wxRichTextAdvancedFindPresets* presets) { m_presets = presets; }
#endif

    /// Change UI to selection of preset rather than just editing
    void SetSelectionMode(bool b);
    bool GetSelectionMode() const { return m_selectionMode; }
    
    /// Get the selected preset, if any
    wxRichTextAdvancedFindPreset* GetSelectedPreset() const;
    
    /// The source object is queried in order to manipulate collections of preset libraries
    wxRichTextAdvancedFindPresetCollectionSource* GetSource() const { return m_source; }
    void SetSource(wxRichTextAdvancedFindPresetCollectionSource* source) { m_source = source; }

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool b) { m_readOnly = b; }

    bool GetEdited() const { return m_panel->GetEdited(); }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin wxRichTextAdvancedFindPresetManagerDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextAdvancedFindPresetManagerDialog event handler declarations

////@begin wxRichTextAdvancedFindPresetManagerDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextAdvancedFindPresetManagerDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextAdvancedFindPresetManagerDialog member variables
    wxRichTextAdvancedFindPresetManagerPanel* m_panel;
    /// Control identifiers
    enum {
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERDIALOG = 10000,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_PANEL = 10001
    };
////@end wxRichTextAdvancedFindPresetManagerDialog member variables

    //wxRichTextAdvancedFindPresets*  m_presets;
    wxRichTextAdvancedFindPresetCollectionSource* m_source;
    bool                            m_readOnly;
    bool                            m_selectionMode;

    static wxUICustomization*      sm_uiCustomization;
    static long                    sm_helpId;
};

#endif
    // _RICHTEXTADVANCEDFINDPRESETMANAGERDIALOG_H_
