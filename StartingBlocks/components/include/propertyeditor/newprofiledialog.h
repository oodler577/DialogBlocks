/////////////////////////////////////////////////////////////////////////////
// Name:        propertyeditor/newprofiledialog.h
// Purpose:     A dialog for creating a new or cloned profile.
// Author:      Julian Smart
// Modified by: 
// Created:     2015-08-12
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _NEWPROFILEDIALOG_H_
#define _NEWPROFILEDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "uiutils/uicustomization.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_NEWPROFILEDIALOG -1
#define ID_NEWPROFILEDIALOG_DEFAULTS 10218
#define ID_NEWPROFILEDIALOG_FORMAT_COMBO 10220
#define ID_NEWPROFILEDIALOG_EXISTING 10219
#define ID_NEWPROFILEDIALOG_EXISTING_COMBO 10221
#define SYMBOL_WXNEWPROFILEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXNEWPROFILEDIALOG_TITLE _("New Profile")
#define SYMBOL_WXNEWPROFILEDIALOG_IDNAME ID_NEWPROFILEDIALOG
#define SYMBOL_WXNEWPROFILEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXNEWPROFILEDIALOG_POSITION wxDefaultPosition
////@end control identifiers

class wxNewProfileData: public wxObject
{
public:

    wxNewProfileData() { Init(); }
    wxNewProfileData(const wxNewProfileData& data) { Copy(data); }

    void Copy(const wxNewProfileData& data);
    void operator= (const wxNewProfileData& data) { Copy(data); }

    void Init();

    const wxString& GetNameText() const { return m_nameText; }
    void SetNameText(const wxString& text) { m_nameText = text; }

    const wxString& GetDescriptionText() const { return m_descriptionText; }
    void SetDescriptionText(const wxString& text) { m_descriptionText = text; }

    const wxArrayString& GetBaseOnChoices() const { return m_baseOnChoices; }
    void SetBaseOnChoices(const wxArrayString& choices) { m_baseOnChoices = choices; }

    const wxArrayString& GetFormats() const { return m_formats; }
    void SetFormats(const wxArrayString& formats) { m_formats = formats; }

    const wxString& GetBaseOnSelection() const { return m_baseOnSelection; }
    void SetBaseOnSelection(const wxString& sel) { m_baseOnSelection = sel; }

    const wxString& GetFormatSelection() const { return m_formatSelection; }
    void SetFormatSelection(const wxString& sel) { m_formatSelection = sel; }

    bool GetUseExisting() const { return m_useExisting; }
    void SetUseExisting(bool b) { m_useExisting = b; }

    bool GetUseFormat() const { return m_useFormat; }
    void SetUseFormat(bool b) { m_useFormat = b; }

    wxString    m_nameText;
    wxString    m_descriptionText;
    wxArrayString   m_baseOnChoices;
    wxArrayString   m_formats;
    wxString   m_baseOnSelection;
    wxString   m_formatSelection;
    bool       m_useExisting;
    bool       m_useFormat;
};

/*!
 * wxNewProfileDialog class declaration
 */

class wxNewProfileDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxNewProfileDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxNewProfileDialog();
    wxNewProfileDialog( const wxNewProfileData& data, wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& caption = _("Enter Text"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL );

    /// Creation
    bool Create( const wxNewProfileData& data, wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& caption = _("Enter Text"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL );

    /// Destructor
    ~wxNewProfileDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    void SetData(const wxNewProfileData& data) { m_data = data; }
    wxNewProfileData& GetData() { return m_data; }
    const wxNewProfileData& GetData() const { return m_data; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }
    
////@begin wxNewProfileDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_NEWPROFILEDIALOG_FORMAT_COMBO
    void OnNewprofiledialogFormatComboUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_NEWPROFILEDIALOG_EXISTING_COMBO
    void OnNewprofiledialogExistingComboUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxNewProfileDialog event handler declarations

////@begin wxNewProfileDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxNewProfileDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxNewProfileDialog member variables
    wxBoxSizer* m_innerSizer;
    wxStaticText* m_nameLabelCtrl;
    wxTextCtrl* m_nameTextCtrl;
    wxStaticText* m_descriptionLabelCtrl;
    wxTextCtrl* m_descriptionTextCtrl;
    wxRadioButton* m_useFormatCtrl;
    wxComboBox* m_formatComboBox;
    wxRadioButton* m_useExistingCtrl;
    wxComboBox* m_baseOnComboBox;
////@end wxNewProfileDialog member variables

    wxNewProfileData m_data;

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
};

#endif
    // _NEWPROFILEDIALOG_H_
