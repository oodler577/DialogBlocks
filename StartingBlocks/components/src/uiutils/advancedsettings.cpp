/////////////////////////////////////////////////////////////////////////////
// Name:        advancedsettings.cpp
// Purpose:     Classes to support an "advanced" panel in Preferences, with
//              a grid of properties.
// Author:      Julian Smart
// Modified by:
// Created:     2011-04-06
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart, Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/srchctrl.h"
#include "uiutils/uiutils.h"
#include "uiutils/advancedsettings.h"
#include "variantutils/variantutils.h"
#include "datautils/datautils.h"

#include "uiutils/bitmaps/smallarrowleft.xpm"
#include "uiutils/bitmaps/smallarrowright.xpm"

// Use normal variant on Mac so it doesn't clip the bitmaps
#define wxBitmapButton wxBitmapButtonEx

IMPLEMENT_CLASS(wxAdvancedSettingsDocument, wxObject)

void wxAdvancedSettingsDocument::Init()
{
    m_data.GetProperties().Clear();

    m_data.SetDocument(this);
}

wxAdvancedSettingsDocument::~wxAdvancedSettingsDocument()
{
}

void wxAdvancedSettingsDocument::Copy(const wxAdvancedSettingsDocument& settings)
{
    m_data = settings.m_data;
    m_name = settings.m_name;
    m_description = settings.m_description;
    m_data.SetDocument(this);
}

// Save settings to file
bool wxAdvancedSettingsDocument::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

#if 0    
    helper.Write(wxVariant(GetName(), wxT("name")));
    helper.Write(wxVariant(GetDescription(), wxT("description")));
#endif
    
    size_t j;
    for (j = 0; j < GetData().GetProperties().GetCount(); j++)
    {
        wbProperty* prop = GetData().GetProperties().GetNth(j);
        helper.Write(prop->GetVariant());
    }
    helper.WriteEnd();

    return true;
}

// Save settings to a configuration
bool wxAdvancedSettingsDocument::Save(wxConfigBase& config, const wxString& groupName)
{
    size_t j;
    for (j = 0; j < GetData().GetProperties().GetCount(); j++)
    {
        wbProperty* prop = GetData().GetProperties().GetNth(j);
        wxString keyName = prop->GetName();
        if (!groupName.IsEmpty())
            keyName = groupName + wxT("/") + keyName;

        if (prop->GetVariant().GetType() == wxT("string"))
            config.Write(keyName, prop->GetVariant().GetString());
        else if (prop->GetVariant().GetType() == wxT("long"))
            config.Write(keyName, prop->GetVariant().GetLong());
        else if (prop->GetVariant().GetType() == wxT("bool"))
            config.Write(keyName, prop->GetVariant().GetBool());
        else if (prop->GetVariant().GetType() == wxT("double"))
            config.Write(keyName, prop->GetVariant().GetDouble());
        else
            wxASSERT(false);
    }
    return true;
}

// Load settings from file
bool wxAdvancedSettingsDocument::Load(wxInputStream& stream)
{
    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    wxVariant variant;
    while (helper.Read(variant))
    {
#if 0
        if (variant.GetName() == wxT("name"))
            SetName(variant.GetString());
        else if (variant.GetName() == wxT("description"))
            SetDescription(variant.GetString());
        else
#endif
        {
            wbProperty* prop = GetData().GetProperties().FindProperty(variant.GetName());
            if (prop)
            {
                prop->SetValue(variant);
            }
        }
        
        variant.MakeNull();
    }

    return true;
}

// Load settings from a configuration
bool wxAdvancedSettingsDocument::Load(wxConfigBase& config, const wxString& groupName)
{
    size_t j;
    for (j = 0; j < GetData().GetProperties().GetCount(); j++)
    {
        wbProperty* prop = GetData().GetProperties().GetNth(j);
        wxString keyName = prop->GetName();
        if (!groupName.IsEmpty())
            keyName = groupName + wxT("/") + keyName;

        if (prop->GetVariant().GetType() == wxT("string"))
        {
            wxString value;
            if (config.Read(keyName, & value))
                prop->GetVariant() = value;
        }
        else if (prop->GetVariant().GetType() == wxT("long"))
        {
            long value = 0;
            if (config.Read(keyName, & value))
                prop->GetVariant() = value;
        }
        else if (prop->GetVariant().GetType() == wxT("bool"))
        {
            bool value = false;
            if (config.Read(keyName, & value))
                prop->GetVariant() = value;
        }
        else if (prop->GetVariant().GetType() == wxT("double"))
        {
            double value = 0.0;

            // We can't rely on wxConfig to read a double in any locale,
            // so we use our own code here.
            wxString strValue;
            if (config.Read(keyName, & strValue))
            {
                value = DataUtilities::LocaleIndependentStringToDouble(strValue);
                prop->GetVariant() = value;
            }
        }
        else
            wxASSERT(false);
    }
    return true;
}

wxArrayString wxAdvancedSettingsDocument::GetChoices(wxAdvancedSettingsData& WXUNUSED(data), wbProperty* prop)
{
    return prop->GetChoices();
}

/*!
 * The data for the settings
 */

IMPLEMENT_CLASS(wxAdvancedSettingsData, wxPropertyEditorData)

wxAdvancedSettingsData::wxAdvancedSettingsData(wxAdvancedSettingsDocument* doc)
{
    Init();
    m_document = doc;
}

wxAdvancedSettingsData::~wxAdvancedSettingsData()
{
}

void wxAdvancedSettingsData::Init()
{
    m_document = NULL;
}

void wxAdvancedSettingsData::Copy(const wxAdvancedSettingsData& data)
{
    m_properties = data.m_properties;
    m_document = data.m_document;
}

/// Apply the property.
bool wxAdvancedSettingsData::ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh)
{
    return m_document->ApplyProperty(*this, property, oldValue, refresh);
}

/// Can we edit this property?
bool wxAdvancedSettingsData::CanEditProperty(wbProperty* prop)
{
    return m_document->CanEditProperty(*this, prop);
}

/// The default property
wxString wxAdvancedSettingsData::GetDefaultProperty()
{
    return m_document->GetDefaultProperty(*this);
}

/// Notification that the properties have been modified
void wxAdvancedSettingsData::Modify()
{
    m_document->Modify(*this);
}

/// Gets the choices for a given property. Affords the opportunity to refresh
/// the list of choices.
wxArrayString wxAdvancedSettingsData::GetChoices(wbProperty* prop)
{
    return m_document->GetChoices(*this, prop);
}

/*!
 * wxAdvancedSettingsPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxAdvancedSettingsPanel, wxPanel )


/*!
 * wxAdvancedSettingsPanel event table definition
 */

BEGIN_EVENT_TABLE( wxAdvancedSettingsPanel, wxPanel )

    EVT_PG_SELECTED( wxID_ANY, wxAdvancedSettingsPanel::OnSelectProperty )
    EVT_PG_CHANGED(wxID_ANY, wxAdvancedSettingsPanel::OnPropertyGridChange)

    EVT_TEXT( ID_ADVANCEDSETTINGS_PROPERTY_SEARCH, wxAdvancedSettingsPanel::OnSearchTextUpdated )
    EVT_TEXT_ENTER( ID_ADVANCEDSETTINGS_PROPERTY_SEARCH, wxAdvancedSettingsPanel::OnSearchEnter )
    EVT_BUTTON( ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_PREVIOUS, wxAdvancedSettingsPanel::OnSearchPreviousClick )
    EVT_UPDATE_UI( ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_PREVIOUS, wxAdvancedSettingsPanel::OnSearchPreviousUpdate )
    EVT_BUTTON( ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_NEXT, wxAdvancedSettingsPanel::OnSearchNextClick )
    EVT_UPDATE_UI( ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_NEXT, wxAdvancedSettingsPanel::OnSearchNextUpdate )

END_EVENT_TABLE()


/*!
 * wxAdvancedSettingsPanel constructors
 */

wxAdvancedSettingsPanel::wxAdvancedSettingsPanel()
{
    Init();
}

wxAdvancedSettingsPanel::wxAdvancedSettingsPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*!
 * wxAdvancedSettingsPanel creator
 */

bool wxAdvancedSettingsPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    return true;
}


/*!
 * wxAdvancedSettingsPanel destructor
 */

wxAdvancedSettingsPanel::~wxAdvancedSettingsPanel()
{
}

/*!
 * Member initialisation
 */

void wxAdvancedSettingsPanel::Init()
{
    m_currentSettings = NULL;

    m_settingsDescriptionCtrl = NULL;
    m_propertyEditor = NULL;
    m_propertyDescriptionCtrl = NULL;
    m_currentSearchIndex = -1;
}

/*!
 * Control creation for wxAdvancedSettingsPanel
 */

void wxAdvancedSettingsPanel::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

    wxAdvancedSettingsPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    m_settingsDescriptionCtrl = new wxStaticText( itemPanel1, wxID_STATIC, _(" "), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer2->Add(m_settingsDescriptionCtrl, 0, wxGROW|wxALL, HiDPI::Scale(5, this));

    // Not used yet
    itemBoxSizer2->Show(m_settingsDescriptionCtrl, false);

    m_propertyEditor = new wxPropertyEditorCtrl( itemPanel1, ID_ADVANCEDSETTINGS_PROPCTRL, wxDefaultPosition, HiDPI::Scale(wxSize(250, 185), this), wxNO_BORDER|wxTAB_TRAVERSAL|wxPE_FLAT_CATEGORIES );
    itemBoxSizer2->Add(m_propertyEditor, 1, wxGROW|wxALL, HiDPI::Scale(5, this));

    m_propertyDescriptionCtrl = new wxTextCtrl( itemPanel1, ID_ADVANCEDSETTINGS_PROPERTY_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxSize(-1, HiDPI::Scale(50, this)), wxTE_MULTILINE|wxTE_READONLY|wxTE_RICH );
    if (wxAdvancedSettingsPanel::ShowToolTips())
        m_propertyDescriptionCtrl->SetToolTip(_("Shows a description for the selected property."));
    itemBoxSizer2->Add(m_propertyDescriptionCtrl, 0, wxGROW|wxLEFT|wxRIGHT, HiDPI::Scale(5, this));

    wxBoxSizer* itemBoxSizer23 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer2->Add(itemBoxSizer23, 0, wxGROW, HiDPI::Scale(5, this));

    m_searchCtrl = new wxFixedSearchCtrl( itemPanel1, ID_ADVANCEDSETTINGS_PROPERTY_SEARCH, wxEmptyString, wxDefaultPosition, wxSize(HiDPI::Scale(200, this), -1), wxTE_PROCESS_ENTER );
    m_searchCtrl->SetHelpText(_("Searches for a property."));
    if (ShowToolTips())
        m_searchCtrl->SetToolTip(_("Searches for a property."));
    itemBoxSizer23->Add(m_searchCtrl, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, HiDPI::Scale(5, this));

    wxBitmapButton* itemBitmapButton25 = new wxBitmapButton( itemPanel1, ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_PREVIOUS, itemPanel1->GetBitmapResource(wxT("../bitmaps/smallarrowleft.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton25->SetHelpText(_("Shows the previous search result."));
    if (ShowToolTips())
        itemBitmapButton25->SetToolTip(_("Shows the previous search result."));
    itemBoxSizer23->Add(itemBitmapButton25, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));

    wxBitmapButton* itemBitmapButton26 = new wxBitmapButton( itemPanel1, ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_NEXT, itemPanel1->GetBitmapResource(wxT("../bitmaps/smallarrowright.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton26->SetHelpText(_("Shows the next search result."));
    if (ShowToolTips())
        itemBitmapButton26->SetToolTip(_("Shows the next search result."));
    itemBoxSizer23->Add(itemBitmapButton26, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, HiDPI::Scale(5, this));
}

/*!
 * Should we show tooltips?
 */

bool wxAdvancedSettingsPanel::ShowToolTips()
{
    // TODO
    return true;
}

static wxBitmap wxArtBitmapLeftRight(const wxString& name, wxWindow* win)
{
    if (HiDPI::GetHQArtwork())
    {
        return wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), win);
    }
    else
    {
        return wxBitmapPack(name, wxBitmapPackItem::Type_Art, wxSize(9,10)).GetBitmap(wxSize(9,10), win);
    }
}

#define ART_BITMAP_LEFT_RIGHT(name) wxArtBitmapLeftRight(name, this)

wxBitmap wxAdvancedSettingsPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
    wxBitmap bitmap;
    if (name == wxT("../bitmaps/smallarrowleft.xpm"))
    {
        bitmap = ART_BITMAP_LEFT_RIGHT(wxART_LEFT_ARROW);
        if (!bitmap.IsOk())
            bitmap = wxBitmap(smallarrowleft_xpm);
    }
    else if (name == wxT("../bitmaps/smallarrowright.xpm"))
    {
        bitmap = ART_BITMAP_LEFT_RIGHT(wxART_RIGHT_ARROW);
        if (!bitmap.IsOk())
            bitmap = wxBitmap(smallarrowright_xpm);
    }
    return bitmap;
}    

bool wxAdvancedSettingsPanel::TransferDataToWindow()
{
    GetPropertyEditor()->SetSplitterLeft();

    bool success = wxPanel::TransferDataToWindow();
    if (!m_initialPropertyName.IsEmpty())
    {
        SelectProperty(m_initialPropertyName);
        m_initialPropertyName = wxEmptyString;
    }
    return success;
}

bool wxAdvancedSettingsPanel::TransferDataFromWindow()
{
    m_propertyEditor->SaveCurrentValue();

    return wxPanel::TransferDataFromWindow();
}

bool wxAdvancedSettingsPanel::ShowSettings(wxAdvancedSettingsDocument* settings)
{
    m_propertyEditor->SaveCurrentValue();
    m_propertyDescriptionCtrl->SetValue(wxEmptyString);

    if (settings)
    {
        m_currentSettings = settings;
        
        // TODO: call function to initialise property choices
        
        m_propertyEditor->ShowData(& m_currentSettings->GetData());
        m_settingsDescriptionCtrl->SetLabel(m_currentSettings->GetDescription());
        m_propertyDescriptionCtrl->SetValue(wxEmptyString);
    }
    else
    {
        m_currentSettings = NULL;
        m_propertyEditor->ShowData(NULL);
        m_settingsDescriptionCtrl->SetLabel(wxEmptyString);
        m_propertyDescriptionCtrl->SetValue(wxEmptyString);
    }
    
    return true;
}

// Refresh the current configuration, e.g. if something changed on another panel
void wxAdvancedSettingsPanel::RefreshPanel()
{
    if (m_currentSettings)
    {
        TransferDataFromWindow();
        ShowSettings(m_currentSettings);
    }
}

/// Intercept property selection event.
void wxAdvancedSettingsPanel::OnSelectProperty(wxPropertyGridEvent& event)
{
    if (m_currentSettings)
    {
        wxPGProperty* id = event.GetProperty();
        if (id)
        {
            wxString name = m_propertyEditor->GetAttributeEditorGrid()->GetPropertyName(id);
            wbProperty* prop = m_currentSettings->GetData().GetProperties().FindPropertyByDisplayName(name);
            if (prop && !prop->GetDescription().IsEmpty())
                m_propertyDescriptionCtrl->SetValue(wxGetTranslation(prop->GetDescription()));
            else
                m_propertyDescriptionCtrl->SetValue(wxEmptyString);
        }
    }
}

void wxAdvancedSettingsPanel::OnPropertyGridChange(wxPropertyGridEvent& event)
{
   // const wxString& name = event.GetPropertyName();

    event.Skip();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_ADVANCEDSETTINGS_PROPERTY_SEARCH
 */

void wxAdvancedSettingsPanel::OnSearchTextUpdated( wxCommandEvent& event )
{
    DoSearch();
}

/*!
 * wxEVT_COMMAND_TEXT_ENTER event handler for ID_ADVANCEDSETTINGS_PROPERTY_SEARCH
 */

void wxAdvancedSettingsPanel::OnSearchEnter( wxCommandEvent& event )
{
    m_propertyEditor->SetFocus();
}

/// Do search
void wxAdvancedSettingsPanel::DoSearch()
{
    m_searchResults.Clear();
    m_currentSearchIndex = -1;
    wxString text = m_searchCtrl->GetValue().Lower();
    if (!text.IsEmpty())
    {
        size_t i;
        for (i = 0; i < m_currentSettings->GetData().GetProperties().GetCount(); i++)
        {
            wbProperty* prop = m_currentSettings->GetData().GetProperties().GetNth(i);
            wxString name = prop->GetName().Lower();
            wxString translatedName = prop->GetTranslatedName().Lower();
            if (translatedName.Find(text) != -1 || DataUtilities::MatchesWild(translatedName, text))
            {
                m_searchResults.Add(prop->GetTranslatedName());
            }
        }
    }
    if (m_searchResults.GetCount() > 0)
    {
        m_currentSearchIndex = 0;
        SelectProperty(m_searchResults[0]);
    }
}
    
/// Select the given property
void wxAdvancedSettingsPanel::SelectProperty(const wxString& propertyName, bool setFocus)
{
    m_propertyEditor->SetSelection(propertyName, setFocus);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_PREVIOUS
 */

void wxAdvancedSettingsPanel::OnSearchPreviousClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_currentSearchIndex > 0)
    {
        m_currentSearchIndex --;
        SelectProperty(m_searchResults[m_currentSearchIndex], true);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_PREVIOUS
 */

void wxAdvancedSettingsPanel::OnSearchPreviousUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSearchIndex > 0);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_NEXT
 */

void wxAdvancedSettingsPanel::OnSearchNextClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_currentSearchIndex < int(m_searchResults.GetCount()-1))
    {
        m_currentSearchIndex ++;
        SelectProperty(m_searchResults[m_currentSearchIndex], true);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_ADVANCEDSETTINGS_PROPERTY_SEARCH_NEXT
 */

void wxAdvancedSettingsPanel::OnSearchNextUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSearchIndex < int(m_searchResults.GetCount()-1));
}
