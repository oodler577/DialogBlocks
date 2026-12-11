/////////////////////////////////////////////////////////////////////////////
// Name:        advancedsettings.h
// Purpose:     Classes to support an "advanced" panel in Preferences, with
//              a grid of properties.
// Author:      Julian Smart
// Modified by:
// Created:     2011-04-06
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart, Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _ADVANCED_SETTINGS_H_
#define _ADVANCED_SETTINGS_H_

#include "wx/dynarray.h"
#include "wx/config.h"
#include "propertyeditor/propertyeditor.h"
#include "uiutils/fixedsearchctrl.h"

class wxAdvancedSettingsDocument;
class wxSearchCtrl;

/*!
 * The settings data
 */

class wxAdvancedSettingsData: public wxPropertyEditorData
{
public:
    DECLARE_CLASS(wxAdvancedSettingsData)

    wxAdvancedSettingsData(wxAdvancedSettingsDocument* doc = NULL);
    wxAdvancedSettingsData(const wxAdvancedSettingsData& data) { Init(); Copy(data); }
    ~wxAdvancedSettingsData();

/// Overrideables

    void Init();

    void operator= (const wxAdvancedSettingsData& data) { Copy(data); }

    void Copy(const wxAdvancedSettingsData& data);

    /// Apply the property.
    virtual bool ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh);

    /// Can we edit this property?
    virtual bool CanEditProperty(wbProperty* prop) ;

    /// The default property
    virtual wxString GetDefaultProperty() ;

    /// Notification that the properties have been modified
    virtual void Modify() ;

    /// Gets the choices for a given property. Affords the opportunity to refresh
    /// the list of choices.
    virtual wxArrayString GetChoices(wbProperty* prop);

    /// Get the background colour for the named property.
    // virtual wxColour GetPropertyColour(const wxString& name);

/// New operations

    /// Accessors

    wxAdvancedSettingsDocument* GetDocument() const { return m_document; }
    void SetDocument(wxAdvancedSettingsDocument* doc) { m_document = doc; }

protected:

    wxAdvancedSettingsDocument* m_document;
};


/*!
  @class wxAdvancedSettingsDocument

  Defines the advanced settings.

  */

class wxAdvancedSettingsDocument: public wxObject
{
    DECLARE_CLASS(wxAdvancedSettingsDocument)
public:

    wxAdvancedSettingsDocument() { Init(); }
    wxAdvancedSettingsDocument(const wxString& name, const wxString& descr) { Init(); m_name = name; m_description = descr; }
    wxAdvancedSettingsDocument(const wxAdvancedSettingsDocument& settings) { Init(); Copy(settings); }
    ~wxAdvancedSettingsDocument();

    void Init();

    void Copy(const wxAdvancedSettingsDocument& settings);
    void operator=(const wxAdvancedSettingsDocument& settings) { Copy(settings); }

    /// Save settings to file
    virtual bool Save(wxOutputStream& stream);

    /// Save settings to a configuration
    virtual bool Save(wxConfigBase& config, const wxString& groupName = wxT("AdvancedSettings"));

    /// Load settings from file
    virtual bool Load(wxInputStream& stream);

    /// Load settings from a configuration
    virtual bool Load(wxConfigBase& config, const wxString& groupName = wxT("AdvancedSettings"));

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    void SetData(const wxAdvancedSettingsData& data) { m_data = data; }
    wxAdvancedSettingsData& GetData() { return m_data; }
    const wxAdvancedSettingsData& GetData() const { return m_data; }

    /// Convenience accessor functions

    /// Overridables

    /// Apply the property.
    virtual bool ApplyProperty(wxAdvancedSettingsData& WXUNUSED(data), wbProperty* WXUNUSED(property), const wxVariant& WXUNUSED(oldValue), bool WXUNUSED(refresh))
    {
        return true;
    }

    /// Can we edit this property?
    virtual bool CanEditProperty(wxAdvancedSettingsData& WXUNUSED(data), wbProperty* WXUNUSED(prop)) { return true; }

    /// The default property
    virtual wxString GetDefaultProperty(wxAdvancedSettingsData& WXUNUSED(data)) { return wxEmptyString; }

    /// Notification that the properties have been modified
    virtual void Modify(wxAdvancedSettingsData& WXUNUSED(data)) {}

    /// Gets the choices for a given property. Affords the opportunity to refresh
    /// the list of choices.
    virtual wxArrayString GetChoices(wxAdvancedSettingsData& data, wbProperty* prop);
public:

    wxString            m_name;
    wxString            m_description;
    wxAdvancedSettingsData m_data;
};

/*!
 * Control identifiers
 */

#define SYMBOL_ADVANCEDSETTINGSPANEL_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_ADVANCEDSETTINGSPANEL_TITLE _("wxAdvancedSettingsPanel")
#define SYMBOL_ADVANCEDSETTINGSPANEL_IDNAME ID_ADVANCEDSETTINGSPANEL
#define SYMBOL_ADVANCEDSETTINGSPANEL_SIZE wxSize(400, 300)
#define SYMBOL_ADVANCEDSETTINGSPANEL_POSITION wxDefaultPosition


/*!
 * wxAdvancedSettingsPanel class declaration
 */

class wxAdvancedSettingsPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxAdvancedSettingsPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxAdvancedSettingsPanel();
    wxAdvancedSettingsPanel( wxWindow* parent, wxWindowID id = SYMBOL_ADVANCEDSETTINGSPANEL_IDNAME, const wxPoint& pos = SYMBOL_ADVANCEDSETTINGSPANEL_POSITION, const wxSize& size = SYMBOL_ADVANCEDSETTINGSPANEL_SIZE, long style = SYMBOL_ADVANCEDSETTINGSPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_ADVANCEDSETTINGSPANEL_IDNAME, const wxPoint& pos = SYMBOL_ADVANCEDSETTINGSPANEL_POSITION, const wxSize& size = SYMBOL_ADVANCEDSETTINGSPANEL_SIZE, long style = SYMBOL_ADVANCEDSETTINGSPANEL_STYLE );

    /// Destructor
    ~wxAdvancedSettingsPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

    wxAdvancedSettingsDocument* GetSettings() const { return m_currentSettings; }
    void SetSettings(wxAdvancedSettingsDocument* settings) { m_currentSettings = settings; }

    wxPropertyEditorCtrl* GetPropertyEditor() const { return m_propertyEditor; }

    bool ShowSettings(wxAdvancedSettingsDocument* settings);

    /// Initialise the panel with the given configs
    // void InitPanel(joProject* project, joBuildConfigurations* configs, joBuildConfiguration* initialConfig = NULL);

    /// Refresh the current configuration, e.g. if something changed on another panel
    void RefreshPanel();

    /// Select the given property
    void SelectProperty(const wxString& propertyName, bool setFocus = false);

    /// Do search
    void DoSearch();

    /// Get bitmap resource
    wxBitmap GetBitmapResource( const wxString& name );

    /// Intercept property selection event.
    void OnSelectProperty(wxPropertyGridEvent& event);

    /// Intercept property change event.
    void OnPropertyGridChange(wxPropertyGridEvent& event);

    void OnSearchTextUpdated( wxCommandEvent& event );

    void OnSearchEnter( wxCommandEvent& event );

    void OnSearchPreviousClick( wxCommandEvent& event );

    void OnSearchPreviousUpdate( wxUpdateUIEvent& event );

    void OnSearchNextClick( wxCommandEvent& event );

    void OnSearchNextUpdate( wxUpdateUIEvent& event );

    /// Should we show tooltips?
    static bool ShowToolTips();

    const wxString& GetInitialPropertyName() const { return m_initialPropertyName; }
    void SetInitialPropertyName(const wxString& name) { m_initialPropertyName = name; }

    wxStaticText* m_settingsDescriptionCtrl;
    wxPropertyEditorCtrl* m_propertyEditor;
    wxTextCtrl* m_propertyDescriptionCtrl;
    enum {
        ID_ADVANCEDSETTINGSPANEL = 26800,
        ID_ADVANCEDSETTINGS_PROPCTRL = 26801,
        ID_ADVANCEDSETTINGS_PROPERTY_DESCRIPTION = 26802,
        ID_ADVANCEDSETTINGS_PROPERTY_SEARCH = 26803,
        ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_PREVIOUS = 26804,
        ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_NEXT = 26805
    };

    wxAdvancedSettingsDocument*     m_currentSettings;
    wxFixedSearchCtrl*              m_searchCtrl;
    int                             m_currentSearchIndex;
    wxArrayString                   m_searchResults;
    wxString                        m_initialPropertyName;
};

#endif
    // _ADVANCED_SETTINGS_H_
