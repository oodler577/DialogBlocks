/////////////////////////////////////////////////////////////////////////////
// Name:        richtextobjpropertiespage.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     04/11/2013 10:21:39
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtextobjpropertiespage.h"
#include "richtextutils/richtexthtml_properties.h"
#include "datautils/datautils.h"
#include "uiutils/uiutils.h"
#include "wx/richtext/richtextformatdlg.h"
#include "wx/propgrid/propgrid.h"
#include "uiutils/fixedsearchctrl.h"

// Use normal variant on Mac so it doesn't clip the bitmaps
#define wxBitmapButton wxBitmapButtonEx

////@begin XPM images
#include "../../include/richtextutils/bitmaps/smallarrowleft.xpm"
#include "../../include/richtextutils/bitmaps/smallarrowright.xpm"
////@end XPM images

void wxRichTextObjectPropertiesData::CopyToProperties(wxRichTextProperties& properties)
{
   if (wxRichTextHTMLPropertyDescriptionRegistry::Get())
    {
        wxRichTextHTMLPropertyDescriptionRegistry::Get()->ApplyProperties(
                    m_htmlPropertyData.GetProperties(),
                    properties);
    }
}

void wxRichTextObjectPropertiesData::CopyFromProperties(const wxRichTextProperties& properties, int kind)
{
    if (wxRichTextHTMLPropertyDescriptionRegistry::Get())
    {
        wxRichTextHTMLPropertyDescriptionRegistry::Get()->PopulateProperties(
                    m_htmlPropertyData.GetProperties(),
                    properties,
                    kind,
                    m_propertyGroups);
    }
}    

void wxRichTextObjectPropertiesData::CopyToObject(wxRichTextObject* obj)
{
    CopyToProperties(obj->GetProperties());

#if 0
    obj->GetProperties().SetProperty(wxT("Id"), m_id);
    obj->GetProperties().SetProperty(wxT("Class"), m_class);
    obj->GetProperties().SetProperty(wxT("Epub type"), m_epubType);
#endif
}

void wxRichTextObjectPropertiesData::CopyFromObject(wxRichTextObject* obj)
{
    CopyFromProperties(obj->GetProperties());

#if 0
    m_id = obj->GetProperties().GetPropertyString(wxT("Id"));
    m_class = obj->GetProperties().GetPropertyString(wxT("Class"));
    m_epubType = obj->GetProperties().GetPropertyString(wxT("Epub type"));
#endif
}

bool wxRichTextObjectPropertiesData::operator==(const wxRichTextObjectPropertiesData& data) const
{
    return (m_htmlPropertyData.GetProperties() == data.m_htmlPropertyData.GetProperties() && m_propertyGroups == data.m_propertyGroups);
        //return (m_id == data.m_id && m_class == data.m_class && m_epubType == data.m_epubType);
}

/*
 * wxRichTextObjectPropertiesPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS(wxRichTextObjectPropertiesPage, wxRichTextDialogPage)
IMPLEMENT_HELP_PROVISION(wxRichTextObjectPropertiesPage)

wxString wxRichTextObjectPropertiesPage::sm_searchString;

/*
 * wxRichTextObjectPropertiesPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextObjectPropertiesPage, wxRichTextDialogPage )
    EVT_PG_SELECTED( wxID_ANY, wxRichTextObjectPropertiesPage::OnSelectProperty )
    EVT_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED( wxID_ANY, wxRichTextObjectPropertiesPage::OnPropertyChanged )
    EVT_MENU(wxID_FIND, wxRichTextObjectPropertiesPage::OnFind)

////@begin wxRichTextObjectPropertiesPage event table entries
    EVT_TEXT( ID_RICHTEXTOBJECTPROPERTIES_SEARCHCTRL, wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchctrlTextUpdated )
    EVT_TEXT_ENTER( ID_RICHTEXTOBJECTPROPERTIES_SEARCHCTRL, wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchctrlEnter )
    EVT_BUTTON( ID_RICHTEXTOBJECTPROPERTIES_SEARCH_PREVIOUS, wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchPreviousClick )
    EVT_UPDATE_UI( ID_RICHTEXTOBJECTPROPERTIES_SEARCH_PREVIOUS, wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchPreviousUpdate )
    EVT_BUTTON( ID_RICHTEXTOBJECTPROPERTIES_SEARCH_NEXT, wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchNextClick )
    EVT_UPDATE_UI( ID_RICHTEXTOBJECTPROPERTIES_SEARCH_NEXT, wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchNextUpdate )
////@end wxRichTextObjectPropertiesPage event table entries

END_EVENT_TABLE()

bool wxRichTextObjectPropertiesPage::sm_boldHeaders = false;

/*
 * wxRichTextObjectPropertiesPage constructors
 */

wxRichTextObjectPropertiesPage::wxRichTextObjectPropertiesPage()
{
    Init();
}

wxRichTextObjectPropertiesPage::wxRichTextObjectPropertiesPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}

/*
 * wxRichTextObjectPropertiesPage creator
 */

bool wxRichTextObjectPropertiesPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextObjectPropertiesPage creation
    wxRichTextDialogPage::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextObjectPropertiesPage creation
    return true;
}

/*
 * wxRichTextObjectPropertiesPage destructor
 */

wxRichTextObjectPropertiesPage::~wxRichTextObjectPropertiesPage()
{
////@begin wxRichTextObjectPropertiesPage destruction
////@end wxRichTextObjectPropertiesPage destruction
}

wxRichTextObject* wxRichTextObjectPropertiesPage::GetObject()
{
    if (wxRichTextFormattingDialog::GetDialog(this))
        return wxRichTextFormattingDialog::GetDialog(this)->GetObject();
    else
        return NULL;
}

/*
 * Member initialisation
 */

void wxRichTextObjectPropertiesPage::Init()
{
    m_readOnly = false;
    m_currentSearchIndex = -1;

////@begin wxRichTextObjectPropertiesPage member initialisation
    m_innerSizer = NULL;
    m_simplePropertiesLabelSizer = NULL;
    m_boldPropertiesLabelSizer = NULL;
    m_propertyEditorCtrl = NULL;
    m_propertyDescriptionCtrl = NULL;
    m_searchCtrl = NULL;
    m_searchPrevious = NULL;
    m_searchNext = NULL;
////@end wxRichTextObjectPropertiesPage member initialisation
}

/*
 * Control creation for wxRichTextObjectPropertiesPage
 */

void wxRichTextObjectPropertiesPage::CreateControls()
{    
////@begin wxRichTextObjectPropertiesPage content construction
    wxRichTextObjectPropertiesPage* itemRichTextDialogPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemRichTextDialogPage1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_simplePropertiesLabelSizer = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(m_simplePropertiesLabelSizer, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Advanced properties"), wxDefaultPosition, wxDefaultSize, 0 );
    m_simplePropertiesLabelSizer->Add(itemStaticText5, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_boldPropertiesLabelSizer = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(m_boldPropertiesLabelSizer, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Advanced properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText7->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_boldPropertiesLabelSizer->Add(itemStaticText7, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine8 = new wxStaticLine( itemRichTextDialogPage1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_boldPropertiesLabelSizer->Add(itemStaticLine8, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_propertyEditorCtrl = new wxPropertyEditorCtrl( itemRichTextDialogPage1, ID_RICHTEXTOBJECTPROPERTIES_PROPERTY_GRID, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(213, 123)), wxNO_BORDER|wxTAB_TRAVERSAL|wxPE_FLAT_CATEGORIES );
    m_innerSizer->Add(m_propertyEditorCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_propertyDescriptionCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTOBJECTPROPERTIES_PROPERTY_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 31)), wxTE_MULTILINE|wxTE_READONLY|wxTE_RICH );
    m_innerSizer->Add(m_propertyDescriptionCtrl, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer11 = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(itemBoxSizer11, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_searchCtrl = new wxFixedSearchCtrl( itemRichTextDialogPage1, ID_RICHTEXTOBJECTPROPERTIES_SEARCHCTRL, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );
    m_searchCtrl->SetHelpText(_("Searches for a property."));
    if (wxRichTextObjectPropertiesPage::ShowToolTips())
        m_searchCtrl->SetToolTip(_("Searches for a property."));
    itemBoxSizer11->Add(m_searchCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_searchPrevious = new wxBitmapButton( itemRichTextDialogPage1, ID_RICHTEXTOBJECTPROPERTIES_SEARCH_PREVIOUS, itemRichTextDialogPage1->GetBitmapResource(wxT("../../include/richtextutils/bitmaps/smallarrowleft.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    m_searchPrevious->SetHelpText(_("Shows the previous search result."));
    if (wxRichTextObjectPropertiesPage::ShowToolTips())
        m_searchPrevious->SetToolTip(_("Shows the previous search result."));
    itemBoxSizer11->Add(m_searchPrevious, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_searchNext = new wxBitmapButton( itemRichTextDialogPage1, ID_RICHTEXTOBJECTPROPERTIES_SEARCH_NEXT, itemRichTextDialogPage1->GetBitmapResource(wxT("../../include/richtextutils/bitmaps/smallarrowright.xpm")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    m_searchNext->SetHelpText(_("Shows the next search result."));
    if (wxRichTextObjectPropertiesPage::ShowToolTips())
        m_searchNext->SetToolTip(_("Shows the next search result."));
    itemBoxSizer11->Add(m_searchNext, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

////@end wxRichTextObjectPropertiesPage content construction

    if (sm_boldHeaders)
        m_innerSizer->Show(m_simplePropertiesLabelSizer, false);
    else
        m_innerSizer->Show(m_boldPropertiesLabelSizer, false);

    // Accelerators
    wxAcceleratorEntry entries[1];
    entries[0].Set(wxACCEL_CTRL, 'f', wxID_FIND);

    wxAcceleratorTable accel(1, entries);
    SetAcceleratorTable(accel);
}

/*
 * Should we show tooltips?
 */

bool wxRichTextObjectPropertiesPage::ShowToolTips()
{
    return wxRichTextFormattingDialog::ShowToolTips();
}

bool wxRichTextObjectPropertiesPage::TransferDataFromWindow()
{
    wxRichTextDialogPage::TransferDataFromWindow();
    
    m_propertyEditorCtrl->SaveCurrentValue();
 
    return true;
}

bool wxRichTextObjectPropertiesPage::TransferDataToWindow()
{
    m_propertyEditorCtrl->SetReadOnly(IsReadOnly());
    m_data.m_htmlPropertyData.SetRichTextObject(GetObject());

    m_propertyEditorCtrl->ShowData(& m_data.m_htmlPropertyData);

    wxRichTextDialogPage::TransferDataToWindow();
    
    if (!sm_searchString.IsEmpty())
    {
        m_searchCtrl->ChangeValue(sm_searchString);
        DoSearch();
        
        wxBookCtrlBase* nb = wxDynamicCast(GetParent(), wxBookCtrlBase);
        if (nb && (UIUtilities::FindNotebookPage(nb, this) == nb->GetSelection()))
        {
            if (m_searchResults.GetCount() > 0)
                SelectProperty(m_searchResults[0], true);
        }
    }
    
    return true;
}

// Do search
void wxRichTextObjectPropertiesPage::DoSearch()
{
    m_searchResults.Clear();
    m_currentSearchIndex = -1;
    wxString text = m_searchCtrl->GetValue().Lower();
    sm_searchString = text;
    if (!text.IsEmpty())
    {
        size_t i;
        for (i = 0; i < m_data.m_htmlPropertyData.GetProperties().GetCount(); i++)
        {
            wbProperty* prop = m_data.m_htmlPropertyData.GetProperties().GetNth(i);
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

// Select the given property
void wxRichTextObjectPropertiesPage::SelectProperty(const wxString& propertyName, bool setFocus)
{
    m_propertyEditorCtrl->SetSelection(propertyName, setFocus);
}

void wxRichTextObjectPropertiesPage::OnFind(wxCommandEvent& event)
{
    m_searchCtrl->SetFocus();
}

/*
 * Get bitmap resources
 */

static wxBitmap wxArtBitmap(const wxString& name, wxWindow* win)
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

#define ART_BITMAP(name) wxArtBitmap(name, this)

wxBitmap wxRichTextObjectPropertiesPage::GetBitmapResource( const wxString& name )
{
    wxBitmap bitmap;
    if (name == wxT("../../include/richtextutils/bitmaps/smallarrowleft.xpm"))
    {
        bitmap = ART_BITMAP(wxART_LEFT_ARROW);
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/smallarrowright.xpm"))
    {
        bitmap = ART_BITMAP(wxART_RIGHT_ARROW);
    }
    if (bitmap.IsOk())
        return bitmap;

    // Bitmap retrieval
////@begin wxRichTextObjectPropertiesPage bitmap retrieval
    wxUnusedVar(name);
    if (name == wxT("../../include/richtextutils/bitmaps/smallarrowleft.xpm"))
    {
        wxBitmap bitmap(smallarrowleft_xpm);
        return bitmap;
    }
    else if (name == wxT("../../include/richtextutils/bitmaps/smallarrowright.xpm"))
    {
        wxBitmap bitmap(smallarrowright_xpm);
        return bitmap;
    }
    return wxNullBitmap;
////@end wxRichTextObjectPropertiesPage bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextObjectPropertiesPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextObjectPropertiesPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextObjectPropertiesPage icon retrieval
}

void wxRichTextObjectPropertiesPage::OnSelectProperty(wxPropertyGridEvent& event)
{
    wxPGProperty* id = event.GetProperty();
    if (id)
    {
        wxString name = m_propertyEditorCtrl->GetAttributeEditorGrid()->GetPropertyName(id);
        wbProperty* prop = m_data.m_htmlPropertyData.GetProperties().FindPropertyByDisplayName(name);
        if (prop && !prop->GetDescription().IsEmpty())
            m_propertyDescriptionCtrl->SetValue(wxGetTranslation(prop->GetDescription()));
        else
            m_propertyDescriptionCtrl->SetValue(wxEmptyString);
    }
}

void wxRichTextObjectPropertiesPage::OnPropertyChanged(wxPropertyEditorCtrlEvent& event)
{
    wbProperty* prop = event.GetProperty();

    size_t i;
    for (i = 0; i < m_data.m_htmlPropertyData.GetProperties().GetCount(); i++)
    {
        wbProperty* p = m_data.m_htmlPropertyData.GetProperties().GetProperty(i);
        if (prop->GetName() != p->GetName())
        {
            // Check if any choices need to be updated. Pass both the active properties
            // being edited, and the original properties for the object not all of which
            // may be edited but which may be important in determining choices.
            wxArrayString choices;
            if (wxRichTextHTMLPropertyDescriptionRegistry::Get()->ProvidePropertyChoices(m_data.m_htmlPropertyData.GetProperties(), GetProperties(), p->GetName(), choices))
            {
                p->SetChoices(choices);
                wxPGProperty* id = m_propertyEditorCtrl->GetAttributeEditorGrid()->GetPropertyByName(p->GetDisplayName());
                if (id)
                {
                    wxString value = id->GetValueAsString();
                    id->SetChoices(choices);
                    // Reset it back because we don't want SetChoices to reinitialise the value.
                    id->SetValueFromString(value);
                }
            }
        }
    }
}

/*
 * wxEVT_COMMAND_TEXT_ENTER event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCHCTRL
 */

void wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchctrlEnter( wxCommandEvent& event )
{
    m_propertyEditorCtrl->SetFocus();
    if (m_currentSearchIndex != -1 && m_searchResults.GetCount() > 0)
        SelectProperty(m_searchResults[m_currentSearchIndex], true);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCH_PREVIOUS
 */

void wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchPreviousClick( wxCommandEvent& event )
{
    if (m_currentSearchIndex > 0)
    {
        m_currentSearchIndex --;
        SelectProperty(m_searchResults[m_currentSearchIndex], true);
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCH_NEXT
 */

void wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchNextClick( wxCommandEvent& event )
{
    if (m_currentSearchIndex < int(m_searchResults.GetCount()-1))
    {
        m_currentSearchIndex ++;
        SelectProperty(m_searchResults[m_currentSearchIndex], true);
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCH_PREVIOUS
 */

void wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchPreviousUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSearchIndex > 0);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCH_NEXT
 */

void wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchNextUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSearchIndex < int(m_searchResults.GetCount()-1));
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCHCTRL
 */

void wxRichTextObjectPropertiesPage::OnRichtextobjectpropertiesSearchctrlTextUpdated( wxCommandEvent& event )
{
    DoSearch();
}

#endif
    // wxHAVE_RICHTEXT2
