/////////////////////////////////////////////////////////////////////////////
// Name:        propertyeditor.cpp
// Purpose:     Generic property editor
// Author:      Julian Smart
// Modified by:
// Created:     2004-10-16
// RCS-ID:      $Id: propertyeditor.cpp,v 1.3 2008/01/18 13:45:09 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/html/htmlwin.h"
#include "wx/filedlg.h"
//#include "wx/colordlg.h"
#include "wx/tokenzr.h"
#include "wx/valgen.h"
#include "wx/fontdlg.h"

#include "fileutils/fileutils.h"
#include "uiutils/uiutils.h"
#include "uiutils/colordlgex.h"
#include "datautils/datautils.h"
#include "propertyeditor/propertyeditor.h"
#include "wx/propgrid/props.h"

#if wbUSE_PROPERTYGRID
#include "propertyeditor/propgridextra.h"
#endif

#define GRID_VALUE_STRING wxT("singlelinestring")

#define wbID_ATTRIBUTE_EDITOR_GRID -1

// Utility functions

/// Translate the value to one which can be edited in a single-line
/// text control
static wxString wxConvertToSingleText(const wxString& value);

/// Translate back to 'real' characters, i.e. newlines are real
/// newlines.
static wxString wxConvertToMultilineText(const wxString& value);

/// Get translated choices
static wxArrayString wxGetTranslatedChoices(const wxArrayString& choices);

/// Convert from translation back to original string
static wxString wxTranslationToOriginal(const wxString& value, const wxArrayString& choices, const wxArrayString& translations);

static wxColour wxGetColourFromUserEx(wxWindow *parent, const wxColour& colInit, const wxString& caption)
{
    wxColourData data;
    data.SetChooseFull(true);
    if ( colInit.Ok() )
    {
        data.SetColour((wxColour &)colInit); // const_cast
    }

    wxColour colRet;
    wxColourDialogEx dialog(parent, &data);
    if (!caption.IsEmpty())
        dialog.SetTitle(caption);
    if ( dialog.ShowModal() == wxID_OK )
    {
        colRet = dialog.GetColourData().GetColour();
    }
    //else: leave it invalid

    return colRet;
}

bool wxPropertyEditorData::operator==(const wxPropertyEditorData& data) const
{
    return (m_properties == data.m_properties);
}

/*!
 * A container window for the property editor.
 * and attribute editor.
 */

IMPLEMENT_DYNAMIC_CLASS(wxPropertyEditorCtrlEvent, wxNotifyEvent)

#if wxCHECK_VERSION(2,9,0)
wxDEFINE_EVENT(wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED, wxPropertyEditorCtrlEvent);
wxDEFINE_EVENT(wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_SELECTED, wxPropertyEditorCtrlEvent);
#else
DEFINE_EVENT_TYPE(wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED)
DEFINE_EVENT_TYPE(wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_SELECTED)
#endif

IMPLEMENT_CLASS(wxPropertyEditorCtrl, wxPanel)

BEGIN_EVENT_TABLE(wxPropertyEditorCtrl, wxPanel)
#if wbUSE_PROPERTYGRID
    EVT_PG_CHANGED(wxID_ANY, wxPropertyEditorCtrl::OnPropertyGridChange)
    EVT_PG_SELECTED( wxID_ANY, wxPropertyEditorCtrl::OnPropertyGridSelected)
    EVT_BUTTON(wxID_ANY, wxPropertyEditorCtrl::OnPropertyGridButtonClick)
    EVT_PG_DOUBLE_CLICK(wxID_ANY, wxPropertyEditorCtrl::OnDClickProperty)
#else
    EVT_GRID_SELECT_CELL(wxPropertyEditorCtrl::OnSelectCell)
    EVT_GRID_CELL_CHANGE(wxPropertyEditorCtrl::OnChangeCell)
    EVT_GRID_CELL_LEFT_DCLICK(wxPropertyEditorCtrl::OnDClickCell)
    EVT_GRID_EDITOR_CREATED(wxPropertyEditorCtrl::OnEditorCreated)
#endif
#ifdef __WXMAC__
    EVT_IDLE(wxPropertyEditorCtrl::OnIdle)
#endif
END_EVENT_TABLE()

wxPropertyEditorCtrl::wxPropertyEditorCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

wxPropertyEditorCtrl::~wxPropertyEditorCtrl()
{
}

bool wxPropertyEditorCtrl::Create(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    wxPanel::Create(parent, id, pos, size, style);

    SetInitialSize(size);

    CreateControls(this);

    return true;
}

void wxPropertyEditorCtrl::Init()
{
    m_readOnly = false;
    m_nameColumnWidth = 120;
    m_attributeEditorGrid = NULL;
    m_normalColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
    m_darkColour = wxColour(240, 240, 240);
    m_shownStatus = 0;
}

void wxPropertyEditorCtrl::CreateControls(wxWindow* WXUNUSED(parent))
{
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

#if wbUSE_PROPERTYGRID
    int propEditorStyle =
        // wxPG_BOLD_MODIFIED |
        // wxPG_AUTO_SORT |
        //wxPG_HIDE_MARGIN|wxPG_STATIC_SPLITTER |
        //wxPG_TOOLTIPS |
        //wxPG_HIDE_CATEGORIES |
        //wxPG_LIMITED_EDITING |
        wxTAB_TRAVERSAL |
        //wxPG_TOOLBAR |
        //wxPG_DESCRIPTION |
        wxBORDER_DEFAULT ; // wxBORDER_SUNKEN;

    if (GetWindowStyle() & wxPE_NO_MARGINS)
        propEditorStyle |= wxPG_HIDE_MARGIN;

    m_attributeEditorGrid = new wxPropertyGridEx(this, wbID_ATTRIBUTE_EDITOR_GRID , wxPoint(0, 0), wxSize(50, 50),
        propEditorStyle);

#if (defined(__WXMAC__) || defined(__WXGTK__)) && wxCHECK_VERSION(3,0,0)
    // Don't use extra double-buffering on platforms that do it natively.
    m_attributeEditorGrid->SetExtraStyle(wxPG_EX_NATIVE_DOUBLE_BUFFERING);
#endif

    // Must be called *after* creation of a property grid, or standard editors won't be initialized
    wbPropertyGridExtrasInit();
#else
    m_attributeEditorGrid = new wxPropertyEditorCtrlGrid(this, wbID_ATTRIBUTE_EDITOR_GRID , wxPoint(0, 0), wxSize(-1, -1), wxBORDER_SUNKEN | wxWANTS_CHARS);
    /// Set up the grid to display properties
    m_attributeEditorGrid->RegisterDataType(GRID_VALUE_STRING,
                             new wxGridCellStringRenderer,
                             new PropertyEditorGridCellTextEditor);

    m_attributeEditorGrid->CreateGrid( 0, 2, wxGrid::wxGridSelectRows );
    m_attributeEditorGrid->SetRowLabelSize(0);
    m_attributeEditorGrid->SetColLabelSize(18);

    wxArrayString columns;
    columns.Add(_("Name"));
    columns.Add(_("Value"));

    m_attributeEditorGrid->SetColSize(0, m_nameColumnWidth);
    m_attributeEditorGrid->SetColSize(1, 80);

    m_attributeEditorGrid->SetColumnsToDisplay(columns);
    m_attributeEditorGrid->DisplayLabels();
    m_attributeEditorGrid->SetStretchableColumn(1);
    m_attributeEditorGrid->SetDefaultCellBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    m_attributeEditorGrid->SetDefaultCellTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
#endif

    item0->Add( m_attributeEditorGrid, 1, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 0 );

    this->SetAutoLayout( true );
    this->SetSizer( item0 );

    // Initial layout
    Layout();
}


void wxPropertyEditorCtrl::SetNameColumnWidth(int w)
{
    m_nameColumnWidth = w;
#if !wbUSE_PROPERTYGRID
    if (m_attributeEditorGrid)
        m_attributeEditorGrid->SetColSize(0, m_nameColumnWidth);
#endif
}

/// Clear grid editor
void wxPropertyEditorCtrl::ClearEditor()
{
#if wbUSE_PROPERTYGRID
    m_attributeEditorGrid->ClearSelection();
    // Otherwise any events generated by clearing the editor will
    // be processed too late and cause a crash.
    wxTheApp->ProcessPendingEvents();
    m_attributeEditorGrid->Clear();
    m_data = NULL;
#else
    m_attributeEditorGrid->ClearAttributes();
#endif
}

// Auto set the first column width
void wxPropertyEditorCtrl::SetSplitterLeft()
{
#if wbUSE_PROPERTYGRID
    m_attributeEditorGrid->SetSplitterLeft();
#endif
}

/// Can we edit the details of the selected property?
bool wxPropertyEditorCtrl::CanEditDetails()
{
    if (!m_data)
        return false;

#if wbUSE_PROPERTYGRID
    wxPGProperty* row;
#else
    int row;
#endif
    wbProperty* prop = FindSelectedProperty(& row);
    return CanEditDetails(prop);
}

/// Can we edit the details of the selected property?
bool wxPropertyEditorCtrl::CanEditDetails(wbProperty* prop)
{
    if (IsReadOnly())
        return false;

    if (!prop || prop->GetEditorType().IsEmpty())
        return false;

    if (m_data)
        return m_data->CanEditPropertyDetails(prop);

    // Not implemented yet
    if (prop->GetEditorType() == wxT("choice"))
        return false;
    return true;
}

/// Shows the data
void wxPropertyEditorCtrl::ShowData(wxPropertyEditorData* data)
{
#if wbUSE_PROPERTYGRID
    ClearEditor();

    if (data)
    {
        // First delete any temporary properties from the
        // data because they'll interfere with the
        // property list <-> grid rows mapping
        data->GetProperties().RemoveHiddenProperties();

        m_data = data;

        m_attributeEditorGrid->Freeze();

        if (!UsingFlatCategories() || UsingCategories())
        {
            wxObjectList::compatibility_iterator node = m_data->GetProperties().GetList().GetFirst();
            int i = 0;
            while (node)
            {
                wbProperty* prop = (wbProperty*) node->GetData();
                DisplayProperty(i, prop);

                i ++;
                node = node->GetNext();
            }
        }
        else
        {
            FindCategories();

            size_t c;
            for (c = 0; c < m_categories.GetCount(); c++)
            {
                wxString category = m_categories[c];
                // m_attributeEditorGrid->AppendCategory(category);
                m_attributeEditorGrid->Append(new wxPropertyCategory(wxGetTranslation(category)));

                wxObjectList::compatibility_iterator node = m_data->GetProperties().GetList().GetFirst();
                int i = 0;
                while (node)
                {
                    wbProperty* prop = (wbProperty*) node->GetData();
                    wxString propCategory = prop->GetParentName();
                    if ((category == wxT("Properties") && propCategory.IsEmpty()) ||
                        (category == propCategory))
                        DisplayProperty(i, prop);

                    i ++;
                    node = node->GetNext();
                }
            }
        }

        m_attributeEditorGrid->SetSplitterLeft();
        m_attributeEditorGrid->Thaw();
    }
    else
    {
        m_data = NULL;
    }
#else
    if (m_attributeEditorGrid->IsCellEditControlEnabled())
        m_attributeEditorGrid->SaveEditControlValue();

    ClearEditor();
    if (data)
    {
        // First delete any temporary properties from the
        // data because they'll interfere with the
        // property list <-> grid rows mapping
        data->GetProperties().RemoveHiddenProperties();

        m_data = data;

        m_attributeEditorGrid->AppendRows(m_data->GetProperties().GetCount());

        wxObjectList::compatibility_iterator node = m_data->GetProperties().GetList().GetFirst();
        int i = 0;
        while (node)
        {
            wbProperty* prop = (wbProperty*) node->GetData();
            DisplayProperty(i, prop);

            i ++;
            node = node->GetNext();
        }
        // Make sure scrollbars are up-to-date, etc.
        wxSizeEvent event(m_attributeEditorGrid->GetSize(), m_attributeEditorGrid->GetId());
        m_attributeEditorGrid->GetEventHandler()->ProcessEvent(event);
    }
    else
    {
        m_data = NULL;
    }
#endif
}

/// Determine background colour for this property.
void wxPropertyEditorCtrl::DeterminePropertyColour(wxPropertyEditorData* data, wbProperty* prop, wxColour& colour)
{
    colour = data->GetPropertyColour(prop->GetName());
    if (!colour.IsOk())
    {
        wxPGProperty* id = m_attributeEditorGrid->GetPropertyByName(prop->GetName());
        if (id)
        {
#if wxCHECK_VERSION(2,9,0)
            int index = id->GetIndexInParent();
#else
            int index = m_attributeEditorGrid->GetPropertyIndex(id);
#endif

            bool oddNumber = (index & 0x01) != 0;

            if (oddNumber)
                colour = m_normalColour;
            else
                colour = m_darkColour;
        }
        if (!colour.IsOk())
        {
            colour = m_normalColour;
        }
    }
}

void wxPropertyEditorCtrl::SaveCurrentValue()
{
#if wbUSE_PROPERTYGRID
    m_attributeEditorGrid->ClearSelection();
    // Otherwise any events generated by clearing the editor will
    // be processed too late and cause a crash.
    wxTheApp->ProcessPendingEvents();
#else
    if (m_attributeEditorGrid->IsCellEditControlEnabled())
        m_attributeEditorGrid->SaveEditControlValue();
#endif
}

/// Updates the data display, assuming it was already displayed.
void wxPropertyEditorCtrl::UpdateData()
{
#if wbUSE_PROPERTYGRID
    if (m_data)
    {
        size_t count = m_data->GetCount();
        size_t i;
        for (i = 0; i < count; i++)
        {
            wbProperty* prop = m_data->GetProperty(i);
            DisplayProperty(i, prop, true);
        }
#ifdef __WXMAC__
    	wxSizeEvent event(GetAttributeEditorGrid()->GetSize(), GetAttributeEditorGrid()->GetId());
        GetAttributeEditorGrid()->GetEventHandler()->ProcessEvent(event);
#endif
    }
#else
    if (m_attributeEditorGrid->IsCellEditControlEnabled())
        m_attributeEditorGrid->SaveEditControlValue();
    if (m_data)
    {
        size_t count = m_data->GetCount();
        size_t i;
        for (i = 0; i < count; i++)
        {
            wbProperty* prop = m_data->GetProperty(i);
            DisplayProperty(i, prop, true);
        }
        // Make sure scrollbars are up-to-date, etc.
        wxSizeEvent event(m_attributeEditorGrid->GetSize(), this->GetId());
        m_attributeEditorGrid->GetEventHandler()->ProcessEvent(event);
    }
#endif
}

/// Sends a size event
void wxPropertyEditorCtrl::UpdateSize()
{
    // Make sure scrollbars are up-to-date, etc.
    wxSizeEvent event(m_attributeEditorGrid->GetSize(), this->GetId());
    m_attributeEditorGrid->GetEventHandler()->ProcessEvent(event);
}

/// Do anything required for updating the size (workaround for Mac in particular)
void wxPropertyEditorCtrl::OnIdle(wxIdleEvent& event)
{
    if (m_shownStatus == 0 && m_attributeEditorGrid->IsShownOnScreen())
    {
        m_shownStatus = 1;
        UpdateSize();
    }
    event.Skip();
}

/// Display attribute at given row
bool wxPropertyEditorCtrl::DisplayProperty(int row, wbProperty* prop, bool valueOnly)
{
#if wbUSE_PROPERTYGRID
    wxUnusedVar(row);
    wxPGProperty* id = m_attributeEditorGrid->GetPropertyByName(prop->GetDisplayName());
    bool propertyExists = id != NULL; // id.IsOk();

    wxPGProperty* idParent = NULL;

    if (UsingCategories())
    {
        wxString parentName = FindDisplayNameForCategory(prop->GetParentName());
        if (parentName.IsEmpty())
        {
            if (m_categoryDisplayNames.GetCount() > 0)
                parentName = m_categoryDisplayNames[0];
            else
                parentName = wxT("Miscellaneous");
        }

        idParent = m_attributeEditorGrid->GetPropertyByName(parentName);
        if (!idParent)
        {
            idParent = m_attributeEditorGrid->Append(new wxPropertyCategory(parentName, wxPG_LABEL));

            // TODO: make collapsed state persist
            m_attributeEditorGrid->Collapse(idParent);
        }
    }
    else
        idParent = m_attributeEditorGrid->GetRoot();

    wxString displayName = prop->GetDisplayName();

    {
        // Set the value type
        if (prop->GetEditorType() == _T("choice"))
        {
            wxArrayString choices;
            wxString value;
            if (prop->GetVariant().GetType() != wxT("long"))
            {
                choices = wxGetTranslatedChoices(prop->GetChoices());
                value = wxConvertToSingleText(wxGetTranslation(prop->GetValue()));
            }
            if (!propertyExists)
                m_attributeEditorGrid->AppendIn(idParent, new wxEnumProperty(displayName, wxPG_LABEL, choices));
            else if (id)
                id->SetChoices(choices);

            if (prop->GetVariant().GetType() == wxT("long"))
                m_attributeEditorGrid->SetPropertyValue(displayName, (int) prop->GetVariant().GetLong());
            else
                m_attributeEditorGrid->SetPropertyValue(displayName, value);

            if (CanEditDetails(prop))
                m_attributeEditorGrid->SetPropertyEditor (displayName, wxPGEditor_ComboBoxAndButton);
        }
        else if (prop->GetEditorType() == _T("editablechoice") || prop->GetEditorType() == _T("editablechoicefilename")
                || prop->GetEditorType() == _T("multilinechoice"))
        {
            if (!propertyExists)
                m_attributeEditorGrid->AppendIn(idParent, new wxEditEnumProperty(displayName, wxPG_LABEL, m_data->GetChoices(prop)));
            else if (id)
                id->SetChoices(m_data->GetChoices(prop));
            m_attributeEditorGrid->SetPropertyValue(displayName, wxConvertToSingleText(prop->GetValue()));
            if (CanEditDetails(prop))
                m_attributeEditorGrid->SetPropertyEditor (displayName, wxPGEditor_ComboBoxAndButton);
        }
        else if (prop->GetEditorType() == _T("image"))
        {
            wxArrayString imageFilenames;
            m_data->EnumerateAllImages(imageFilenames);

            if (!propertyExists)
                m_attributeEditorGrid->AppendIn(idParent, new wxEditEnumProperty(displayName, wxPG_LABEL, imageFilenames));
            else if (id)
                id->SetChoices(imageFilenames);
            m_attributeEditorGrid->SetPropertyValue(displayName, wxConvertToSingleText(prop->GetValue()));
            m_attributeEditorGrid->SetPropertyEditor (displayName, wxPGEditor_ComboBoxAndButton);

        }
        else if (prop->GetEditorType() == _T("integer") || prop->GetVariant().GetType() == _T("long"))
        {
            if (!propertyExists)
                m_attributeEditorGrid->AppendIn(idParent, new wxIntProperty(displayName, wxPG_LABEL, prop->GetVariant().GetLong()));
            else
                m_attributeEditorGrid->SetPropertyValue(displayName, prop->GetVariant());
        }
        else if (prop->GetEditorType() == _T("float") || prop->GetVariant().GetType() == _T("double"))
        {
            if (!propertyExists)
                m_attributeEditorGrid->AppendIn(idParent, new wxFloatProperty(displayName, wxPG_LABEL, prop->GetVariant().GetDouble()));
            else
                m_attributeEditorGrid->SetPropertyValue(displayName, prop->GetVariant());
        }
        else if (prop->GetEditorType() == _T("bool") || prop->GetVariant().GetType() == _T("bool"))
        {
            if (!propertyExists)
                m_attributeEditorGrid->AppendIn(idParent, new wxBoolProperty(displayName, wxPG_LABEL, prop->GetVariant().GetBool()));
            else
                m_attributeEditorGrid->SetPropertyValue(displayName, prop->GetVariant());
            id = m_attributeEditorGrid->GetPropertyByName(displayName);
            m_attributeEditorGrid->SetPropertyAttribute(id, wxPG_BOOL_USE_CHECKBOX, (long)1, wxPG_RECURSE);
        }
        /*
        else if (prop->GetEditorType() == _T("stringlist"))
        {
        }
        */
        else
        {
            if (!propertyExists)
                m_attributeEditorGrid->AppendIn(idParent, new wxStringProperty(displayName, wxPG_LABEL, wxConvertToSingleText(prop->GetValue())));
            else
                m_attributeEditorGrid->SetPropertyValue(displayName, wxConvertToSingleText(prop->GetValue()));
            if (CanEditDetails(prop))
                m_attributeEditorGrid->SetPropertyEditor (displayName, wxPGEditor_TextCtrlAndButton);
        }

    }
    if (!valueOnly)
    {
        wxColour backgroundColour;
        DeterminePropertyColour(m_data, prop, backgroundColour);

        if (backgroundColour.Ok())
        {
            id = m_attributeEditorGrid->GetPropertyByName(displayName);
            m_attributeEditorGrid->SetPropertyBackgroundColour(id, backgroundColour);
        }
    }
    // Enable or disable property
    m_attributeEditorGrid->EnableProperty(displayName, m_data->CanEditProperty(prop) && !IsReadOnly());
#else
    wxColour backgroundColour;

    DeterminePropertyColour(m_data, prop, backgroundColour);

    if (!valueOnly)
    {
        m_attributeEditorGrid->SetCellBackgroundColour(row, 0, backgroundColour);
        m_attributeEditorGrid->SetCellBackgroundColour(row, 1, backgroundColour);

        m_attributeEditorGrid->SetCellValue(row, 0, prop->GetName());

        m_attributeEditorGrid->SetReadOnly(row, 0);
        // Set the alignment
        m_attributeEditorGrid->SetCellAlignment(row, 1, wxALIGN_LEFT, wxALIGN_CENTER);
    }

    if (!m_data->CanEditProperty(prop))
    {
        m_attributeEditorGrid->SetReadOnly(row, 1);

        wxColour col(wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT));
        m_attributeEditorGrid->SetCellTextColour(row, 1, col);
    }
    else
    {
        m_attributeEditorGrid->SetReadOnly(row, 1, false);
        m_attributeEditorGrid->SetCellTextColour(row, 1, wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    }

    // Set the value
    m_attributeEditorGrid->SetCellValue(row, 1, wxConvertToSingleText(prop->GetValue()));

    if (valueOnly)
        return true;

    // Set the value type
    if (prop->GetEditorType() == _T("choice"))
    {
        wxString* strArr = wbGetStringArray(prop->GetChoices());

        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellChoiceEditor(prop->GetChoices().GetCount(), strArr));

        delete[] strArr;
    }
    else if (prop->GetEditorType() == _T("editablechoice"))
    {
        wxString* strArr = wbGetStringArray(prop->GetChoices());

        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellChoiceEditor(prop->GetChoices().GetCount(), strArr, true));

        delete[] strArr;
    }
    else if (prop->GetEditorType() == _T("image"))
    {
        wxArrayString imageFilenames;
        m_data->EnumerateAllImages(imageFilenames);

        wxString* strArr = wbGetStringArray(imageFilenames);

        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellChoiceEditor(imageFilenames.GetCount(), strArr, true));

        delete[] strArr;
    }
    else if (prop->GetEditorType() == _T("integer") || prop->GetVariant().GetType() == _T("long"))
    {
        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellNumberEditor);
    }
    else if (prop->GetEditorType() == _T("float") || prop->GetVariant().GetType() == _T("double"))
    {
        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellFloatEditor);
    }
    else if (prop->GetEditorType() == _T("bool") || prop->GetVariant().GetType() == _T("bool"))
    {
        m_attributeEditorGrid->SetCellValue(row, 1, prop->GetVariant().GetBool() ? _T("1") : _T("0"));
        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellBoolEditor);
        m_attributeEditorGrid->SetCellRenderer(row, 1, new wxGridCellBoolRenderer);
    }
/*
    else if (prop->GetEditorType() == _T("stringlist"))
    {
    }
*/
    else
    {
        m_attributeEditorGrid->SetCellEditor(row, 1,
                new PropertyEditorGridCellTextEditor);
    }
#endif
    return true;
}

/// Display attribute value
bool wxPropertyEditorCtrl::DisplayProperty(wbProperty* prop)
{
    if (!m_data)
        return false;

    int index = m_data->GetIndexOfProperty(prop);
    return DisplayProperty(index, prop, true);
}

/// Edit the default property
bool wxPropertyEditorCtrl::EditDefaultProperty(wxPropertyEditorData* data)
{
    wxString defaultPropertyName = data->GetDefaultProperty();
    if (!defaultPropertyName.IsEmpty())
    {
        wbProperty* prop = data->FindProperty(defaultPropertyName);
        if (prop)
        {
            int index = data->GetIndexOfProperty(prop);
            if (index >= 0)
            {
#if wbUSE_PROPERTYGRID
                m_attributeEditorGrid->SelectProperty(prop->GetDisplayName());
#else
                this->m_attributeEditorGrid->SelectRow(index);
                this->m_attributeEditorGrid->SetGridCursor(index, 1);
#endif
                EditDetails(FindTopLevelWindow());
                return true;
            }
        }

    }
    return false;
}

/// Get top-level window suitable for parenting dialogs
wxWindow* wxPropertyEditorCtrl::FindTopLevelWindow()
{
    wxWindow* parent = this;
    while (parent && (parent->IsKindOf(CLASSINFO(wxDialog)) || parent->IsKindOf(CLASSINFO(wxFrame))))
        parent = parent->GetParent();
    return parent;
}


/// Find the selected property
#if wbUSE_PROPERTYGRID
wbProperty* wxPropertyEditorCtrl::FindSelectedProperty(wxPGProperty** row)
#else
wbProperty* wxPropertyEditorCtrl::FindSelectedProperty(int& row)
#endif
{
#if wbUSE_PROPERTYGRID
    wxPGProperty* id = m_attributeEditorGrid->GetSelection();
    if (id) // id.IsOk())
    {
        wxString name = m_attributeEditorGrid->GetPropertyName(id);
        wbProperty* prop = m_data->FindPropertyByDisplayName(name);
        *(row) = id;
        return prop;
    }
    return NULL;
#else
    if (!m_data)
        return NULL;

    int selRow = m_attributeEditorGrid->GetCursorRow();
    if (selRow > -1)
    {
        row = selRow;

        if (selRow < (int) m_data->GetCount())
        {
            wbProperty* prop = m_data->GetProperty(selRow);
            return prop;
        }
    }
    return NULL;
#endif
}

wbProperty* wxPropertyEditorCtrl::FindSelectedProperty()
{
#if wbUSE_PROPERTYGRID
    wxPGProperty* row;
#else
    int row;
#endif
    return FindSelectedProperty(&row);
}

void wxPropertyEditorCtrl::SetSelection(const wxString& name, bool setFocus)
{
#if wbUSE_PROPERTYGRID
    wxWindow* oldFocus = wxWindow::FindFocus();
    wxPGProperty* p = m_attributeEditorGrid->GetProperty(name);
    if (p)
    {
        m_attributeEditorGrid->SelectProperty(p, setFocus);
        if (!setFocus && oldFocus)
        {
            // Property grid SelectProperty implementation sets the focus to the window for some reason, so set it back
            oldFocus->SetFocus();
        }
    }
#endif
}

/// Find the property
wbProperty* wxPropertyEditorCtrl::FindProperty(int row)
{
    if (!m_data)
        return NULL;

    if (row > -1 && row < m_data->GetCount())
    {
        wbProperty* prop = m_data->GetProperty(row);
        return prop;
    }
    return NULL;
}

#if !wbUSE_PROPERTYGRID
/// Find the row for the property
int wxPropertyEditorCtrl::FindRow(wbProperty* prop)
{
    if (m_data)
    {
        return m_data->GetIndexOfProperty(prop);
    }
    return -1;
}
#endif


/// Edit the details of this cell appropriately.
bool wxPropertyEditorCtrl::EditDetails(wxWindow* parent)
{
    if (CanEditDetails())
    {
#if wbUSE_PROPERTYGRID
        wxPGProperty* row = NULL;
#else
        int row;
#endif
        wbProperty* prop = FindSelectedProperty(& row);
        if (!prop)
            return false;

        wxString type(prop->GetEditorType());
        bool hasEnumIdx = false;
        long enumIdx = -1;
#if wbUSE_PROPERTYGRID
        wxString value = m_attributeEditorGrid->GetPropertyValueAsString(prop->GetDisplayName());

        if (type == wxT("choice") && prop->GetVariant().GetType() == wxT("long"))
        {
            hasEnumIdx = true;
            enumIdx = m_attributeEditorGrid->GetPropertyValueAsInt(prop->GetDisplayName());
        }
#else
        wxString value = m_attributeEditorGrid->GetCellValue(row, 1);
#endif

        wxVariant oldValue;
        wxVariant newValue;

        if (hasEnumIdx)
            oldValue = wxVariant((long) enumIdx, prop->GetName());
        else
            oldValue = wxVariant(value, prop->GetName());

        if (m_data->EditPropertyDetails(wxGetTopLevelParent(parent), prop, oldValue, newValue))
        {
#if wbUSE_PROPERTYGRID
            if (hasEnumIdx)
                m_attributeEditorGrid->SetPropertyValue(prop->GetDisplayName(), (int) newValue.GetLong());
            else
                m_attributeEditorGrid->SetPropertyValue(prop->GetDisplayName(), newValue.GetString());
#else
            m_attributeEditorGrid->SetCellValue(row, 1, newValue.GetString());
#endif
            ApplyCellValueToProperty(prop);
            return true;
        }
        else
            return false;
    }

    return false;
}

#if !wbUSE_PROPERTYGRID

/// Intercept selection event.
void wxPropertyEditorCtrl::OnSelectCell(wxGridEvent& event)
{
    event.Skip();
}

/// Intercept cell data change event.
void wxPropertyEditorCtrl::OnChangeCell(wxGridEvent& event)
{
    int row = event.GetRow();

    wbProperty* prop = FindProperty(row);

    if (prop)
        ApplyCellValueToProperty(prop);
}

/// Intercept editor creation event. We should now
/// mark the document as modified so we can be sure
/// to save any edits which might be in progress.
void wxPropertyEditorCtrl::OnEditorCreated(wxGridEditorCreatedEvent& event)
{
    event.Skip();
}


/// Double-click to show specialised editor.
void wxPropertyEditorCtrl::OnDClickCell(wxGridEvent& event)
{
    wxWindow* parentFrame = this;
    while (parentFrame && !parentFrame->IsKindOf(CLASSINFO(wxFrame)) && !parentFrame->IsKindOf(CLASSINFO(wxDialog)))
        parentFrame = parentFrame->GetParent();

    EditDetails(parentFrame);
}
#else

/// Intercept double-click event.
void wxPropertyEditorCtrl::OnDClickProperty(wxPropertyGridEvent& WXUNUSED(event))
{
    wxWindow* parentFrame = this;
    while (parentFrame && !parentFrame->IsKindOf(CLASSINFO(wxFrame)) && !parentFrame->IsKindOf(CLASSINFO(wxDialog)))
        parentFrame = parentFrame->GetParent();

    EditDetails(parentFrame);
}

void wxPropertyEditorCtrl::OnPropertyGridButtonClick(wxCommandEvent& WXUNUSED(event))
{
    if (!m_data)
        return;

    wxWindow* parentFrame = this;
    while (parentFrame && !parentFrame->IsKindOf(CLASSINFO(wxFrame)) && !parentFrame->IsKindOf(CLASSINFO(wxDialog)))
        parentFrame = parentFrame->GetParent();

    EditDetails(parentFrame);
}

void wxPropertyEditorCtrl::OnPropertyGridChange(wxPropertyGridEvent& event)
{
    if (!m_data)
        return;

    const wxString& name = event.GetPropertyName();

    wxVariant value = event.GetPropertyValue();

    if (m_data && !name.IsEmpty())
    {
        wbProperty* prop = m_data->FindPropertyByDisplayName(name);

        if (prop)
            ApplyCellValueToProperty(prop);

        wxPropertyEditorCtrlEvent propertyEditorCtrlEvent(wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED, GetId());
        propertyEditorCtrlEvent.SetPropertyName(name);
        propertyEditorCtrlEvent.SetProperty(prop);
        GetEventHandler()->ProcessEvent(propertyEditorCtrlEvent);
    }
}

void wxPropertyEditorCtrl::OnPropertyGridSelected(wxPropertyGridEvent& event)
{
    if (!m_data || !event.GetProperty())
    {
        event.Skip();
        return;
    }

    const wxString& name = event.GetPropertyName();
    wxVariant value = event.GetPropertyValue();

    if (m_data && !name.IsEmpty())
    {
        wbProperty* prop = m_data->FindPropertyByDisplayName(name);

        wxPropertyEditorCtrlEvent propertyEditorCtrlEvent(wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_SELECTED, GetId());
        propertyEditorCtrlEvent.SetPropertyName(name);
        propertyEditorCtrlEvent.SetProperty(prop);
        if (!GetEventHandler()->ProcessEvent(propertyEditorCtrlEvent))
            event.Skip();
    }
    else
        event.Skip();
}


#endif

/// Apply the cell value to the property, and notify the
/// data object.
void wxPropertyEditorCtrl::ApplyCellValueToProperty(wbProperty* prop)
{
    static bool s_Applying = false;

    if (s_Applying)
        return;

    s_Applying = true;
    if (m_data)
    {
        long enumIdx = -1;
        bool hasEnumIdx = false;
#if wbUSE_PROPERTYGRID
        wxString value = m_attributeEditorGrid->GetPropertyValueAsString(prop->GetDisplayName());
        if (prop->GetVariant().GetType() == wxT("long") && prop->GetEditorType() == wxT("choice"))
        {
            enumIdx = m_attributeEditorGrid->GetPropertyValueAsInt(prop->GetDisplayName());
            hasEnumIdx = true;
        }
        else if (prop->GetEditorType() == wxT("choice") && prop->GetChoices().GetCount() > 0)
        {
            value = wxTranslationToOriginal(value, prop->GetChoices(), wxGetTranslatedChoices(prop->GetChoices()));
        }
#else
        int row = FindRow(prop);
        if (row < 0)
        {
            s_Applying = false;
            return;
        }
        wxString value = m_attributeEditorGrid->GetCellValue(row, 1);
#endif
        if (prop->GetEditorType() == wxT("multiline") || prop->GetEditorType() == wxT("multilinechoice") || prop->GetEditorType() == wxT("stringlist"))
            value = wxConvertToMultilineText(value);

        wxVariant variant = prop->GetVariant();

        if (prop->GetVariant().GetType() == _T("bool"))
        {
            if (value == _T("1") || value == _T("true"))
                variant = (bool) true;
            else
                variant = (bool) false;
        }
        else if (prop->GetVariant().GetType() == _T("long"))
        {
            if (hasEnumIdx)
            {
                variant = enumIdx;
            }
            else
            {
                long l;
                value.ToLong(& l);
                variant = l;
            }
        }
        else if (prop->GetVariant().GetType() == _T("double"))
        {
            double d = DataUtilities::LocaleIndependentStringToDouble(value);
            variant = d;
        }
        else
        {
            variant = value;
        }

        ApplyPropertyValue(m_data, prop, variant);

    }
    s_Applying = false;
}

/// Apply the cell value to the property, and notify the
/// data object.
void wxPropertyEditorCtrl::ApplyPropertyValue(wxPropertyEditorData* data, wbProperty* property, const wxVariant& variant)
{
    static bool s_Applying = false;

    if (s_Applying)
        return;

    s_Applying = true;

    // Save the old values
    // wbProperties* oldProperties = new wbProperties(data->GetProperties());

    wxVariant oldValue = property->GetVariant();

    // Called before the data has been changed, so the application can retrieve
    // all of the old data if needed.
    data->ApplyingProperty(property, oldValue, variant);

    // Apply the new value
    property->GetVariant() = variant;

    // Find a property that needs to be disabled because it is
    // mutually exclusive with this one.
    wbProperty* exclusiveProperty = FindMutuallyExclusiveProperty(property);
    if (exclusiveProperty)
    {
        wxVariant oldExclusiveValue = exclusiveProperty->GetVariant();

        exclusiveProperty->GetVariant() = (bool) false;

        // Don't apply a style recreating the control now, since
        // it will be recreated in the next ApplyProperty.
        data->ApplyProperty(exclusiveProperty, oldExclusiveValue, false);

        // Update the value on the editor
        //            DisplayProperty(exclusiveProperty);
    }

    wxArrayString processed;
    ProcessImpliedProperties(property, data, processed);

    data->ApplyProperty(property, oldValue, true);

    data->Modify();

    UpdateData();

    s_Applying = false;
}

/// Change any implied properties, recursively
void wxPropertyEditorCtrl::ProcessImpliedProperties(wbProperty* property, wxPropertyEditorData* data, wxArrayString& processed)
{
    if (property->GetVariant().GetType() == wxT("bool"))
    {
        processed.Add(property->GetName());

        bool thisBool = property->GetVariant().GetBool();
        size_t i;
        for (i = 0; i < property->GetImplied().GetCount(); i++)
        {
            wxString name(property->GetImplied()[i]);
            if (processed.Index(name) == wxNOT_FOUND)
            {
                wbProperty* impliedProperty = data->FindProperty(name);
                if (impliedProperty && impliedProperty->GetVariant().GetType() == wxT("bool"))
                {
                    wxVariant oldImpliedValue = impliedProperty->GetVariant();
                    impliedProperty->GetVariant() = (bool) thisBool;
                    data->ApplyProperty(impliedProperty, oldImpliedValue, false);

                    ProcessImpliedProperties(impliedProperty, data, processed);
                }
            }
        }
    }
}

/// Find a mutually exclusive property that is on and should
/// be switched off, when the given property is switched on.
wbProperty* wxPropertyEditorCtrl::FindMutuallyExclusiveProperty(wbProperty* prop)
{
    if (!m_data)
        return NULL;

    wxString exclGroupName = prop->GetExclusivityGroupName();
    if (exclGroupName.IsEmpty())
        return NULL;

    size_t count = m_data->GetCount();
    size_t i;
    for (i = 0; i < count; i++)
    {
        wbProperty* prop1 = m_data->GetProperty(i);
        if (prop1 != prop)
        {
            if (prop1->GetExclusivityGroupName() == exclGroupName)
            {
                if (prop1->GetVariant().GetType() == _T("bool") &&
                    prop1->GetVariant().GetBool())
                    return prop1;
            }

        }
    }
    return NULL;
}

void wxPropertyEditorCtrl::ClearCategories()
{
    m_categories.Clear();
    m_categoryDisplayNames.Clear();
    m_categoryExpanded.Clear();
}

#if wbUSE_PROPERTYGRID
void wxPropertyEditorCtrl::FindCategories()
{
    if (m_data)
    {
        m_categories.Clear();
        size_t count = m_data->GetCount();
        size_t i;
        for (i = 0; i < count; i++)
        {
            wbProperty* prop = m_data->GetProperty(i);
            if (!prop->GetParentName().IsEmpty())
            {
                if (m_categories.Index(prop->GetParentName()) == wxNOT_FOUND)
                    AddCategory(prop->GetParentName());
            }
        }
    }
#if 0
    if (m_categories.GetCount() == 0)
        m_categories.Add(wxT("Properties"));
#endif
}
#endif

void wxPropertyEditorCtrl::AddCategory(const wxString& name, const wxString& displayName)
{
    wxString dName(displayName);
    if (dName.IsEmpty())
        dName = name;

    m_categories.Add(name);
    m_categoryDisplayNames.Add(dName);
    m_categoryExpanded.Add(1);
}

wxString wxPropertyEditorCtrl::FindCategoryForDisplayName(const wxString& displayName) const
{
    int idx = m_categoryDisplayNames.Index(displayName);
    if (idx != -1)
        return m_categories[idx];
    else
        return displayName;
}

wxString wxPropertyEditorCtrl::FindDisplayNameForCategory(const wxString& name) const
{
    int idx = m_categories.Index(name);
    if (idx != -1)
        return m_categoryDisplayNames[idx];
    else
        return name;
}

void wxPropertyEditorCtrl::DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags)
{
    wxWindow::DoSetSize(x, y, width, height, sizeFlags);
}

#if !wbUSE_PROPERTYGRID

/*!
 * Attribute editor grid
 */

IMPLEMENT_CLASS(wxPropertyEditorCtrlGrid, wxGrid)

BEGIN_EVENT_TABLE(wxPropertyEditorCtrlGrid, wxGrid)
    EVT_SIZE(wxPropertyEditorCtrlGrid::OnSize)
END_EVENT_TABLE()

wxPropertyEditorCtrlGrid::wxPropertyEditorCtrlGrid(wxWindow* parent, wxWindowID id,
                                             const wxPoint& pos,
                                             const wxSize& sz, long style):
    wxGrid(parent, id, pos, sz, style)

{
    m_stretchableColumn = -1;
}

void wxPropertyEditorCtrlGrid::OnSize(wxSizeEvent& event)
{
#if defined(__WXGTK__) && defined(__WXDEBUG__)
    wxSize gridSz = GetSize();
    if (gridSz.x < 10)
    {
        wxPrintf(wxT("Grid width < 10\n"));
    }
#endif
    if (m_stretchableColumn != -1)
    {
        // This window's client size = the internal window's
        // client size if it has no borders
        wxSize sz = GetClientSize();

        int totalSize = 0;
        int i;
        for (i = 0; i < GetNumberCols(); i ++)
        {
            if (i != m_stretchableColumn)
            {
                totalSize += GetColSize(i);
            }
        }

        // Allow for grid lines
        // totalSize += GetNumberCols() * 1;
        totalSize += 1;
        int stretchSize = wxMax(5, sz.x - totalSize);
        SetColSize(m_stretchableColumn, stretchSize);
    }

    event.Skip();
}

/// Use m_columnsToDisplay to set the label strings
void wxPropertyEditorCtrlGrid::DisplayLabels()
{
    size_t i;
    for (i = 0; i < m_columnsToDisplay.GetCount(); i++)
    {
        SetColLabelValue(i, m_columnsToDisplay[i]);
    }
}

/// Clear attributes
bool wxPropertyEditorCtrlGrid::ClearAttributes()
{
    if (GetNumberRows() > 0)
        DeleteRows(0, GetNumberRows());
    return true;
}

/*!
 * Use a single-line text control.
 */

void PropertyEditorGridCellTextEditor::Create(wxWindow* parent, wxWindowID id,
        wxEvtHandler* evtHandler)
{
    m_control = new wxTextCtrl(parent, id, wxEmptyString,
                               wxDefaultPosition, wxDefaultSize,
                              wxTE_PROCESS_ENTER);

    wxGridCellEditor::Create(parent, id, evtHandler);
}
#endif


/// Translate the value to one which can be edited in a single-line
/// text control
static wxString wxConvertToSingleText(const wxString& value)
{
    wxString value1(value);
    if (value1.IsEmpty())
        return value1;

    value1.Replace(wxT("\n"), wxT("\\n"));
    // For Mac
    value1.Replace(wxT("\r"), wxT("\\n"));
    // value1.Replace(wxT("\t"), wxT("\\t"));
    return value1;
}

/// Translate back to 'real' characters, i.e. newlines are real
/// newlines.
static wxString wxConvertToMultilineText(const wxString& value)
{
    wxString value1(value);
    if (value1.IsEmpty())
        return value1;

    value1.Replace(wxT("\\n"), wxT("\n"));
    // value1.Replace(wxT("\\t"), wxT("\t"));
    return value1;
}

/// Get translated choices
static wxArrayString wxGetTranslatedChoices(const wxArrayString& choices)
{
    wxArrayString translations;
    size_t i;
    for (i = 0; i < choices.GetCount(); i++)
        translations.Add(wxGetTranslation(choices[i]));
    return translations;
}

/// Convert from translation back to original string
static wxString wxTranslationToOriginal(const wxString& value, const wxArrayString& choices, const wxArrayString& translations)
{
    wxASSERT(choices.GetCount() == translations.GetCount());

    int idx = translations.Index(value);
    if (idx != wxNOT_FOUND)
        return choices[idx];
    else
        return value;
}

//----------------------------------------------------------------------------
// wxMultiLineTextEditor
//----------------------------------------------------------------------------

BEGIN_EVENT_TABLE(wxMultiLineTextEditor, wxDialog)
END_EVENT_TABLE()

wxMultiLineTextEditor::wxMultiLineTextEditor( wxWindow *parent, wxWindowID id, const wxString &title,
        const wxString& msg,
        const wxString& value,
        const wxPoint& pos,
        const wxSize& size,
        long style):
    wxDialog(parent, id, title, pos, size, style)
{
    m_text = value;
    AddControls(this, msg);
    Centre();
}

bool wxMultiLineTextEditor::AddControls(wxWindow* parent, const wxString& msg)
{
    int margin = wxDLG_UNIT(parent, wxSize(3, -1)).x;

    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item2 = new wxStaticText( parent, wxID_STATIC, msg, wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item2, 0, wxALIGN_CENTER_VERTICAL|wxTOP|wxLEFT|wxRIGHT, margin );

    wxTextCtrl *item3 = new wxTextCtrl( parent, -1, wxT(""), wxDefaultPosition, wxDLG_UNIT(parent, wxSize(206,112)), wxTE_MULTILINE|wxTE_RICH );
    item1->Add( item3, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, margin );

    wxBoxSizer *item4 = new wxBoxSizer( wxHORIZONTAL );

    item4->Add( margin, margin, 1, wxALIGN_CENTRE|wxALL, margin );

    wxButton *item5 = new wxButton( parent, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->SetDefault();
    item4->Add( item5, 0, wxALIGN_CENTRE|wxALL, margin );

    wxButton *item6 = new wxButton( parent, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item4->Add( item6, 0, wxALIGN_CENTRE|wxALL, margin );

#ifdef __WXMAC__
    item4->Add( margin, margin, 0, wxALIGN_CENTRE|wxALL, margin );
#endif

    item1->Add( item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, margin );

    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, margin );

    item3->SetValue(m_text);
    item3->SetValidator(wxGenericValidator(& m_text));


    item3->SetFocus();
    ((wxButton*) FindWindow(wxID_OK))->SetDefault();

    parent->SetAutoLayout( true );
    parent->SetSizer(item0);
    item0->Fit(parent);

    return true;
}

/*!
 * The data for the property editor.
 */

IMPLEMENT_CLASS(wxPropertyEditorData, wxEvtHandler)

wxPropertyEditorData::wxPropertyEditorData()
{
}

wxPropertyEditorData::~wxPropertyEditorData()
{
}

/// Get the background colour for the named property.
wxColour wxPropertyEditorData::GetPropertyColour(const wxString& WXUNUSED(name))
{
    return wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
}

// Edit property details
bool wxPropertyEditorData::EditPropertyDetails(wxWindow* parentWindow, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue)
{
    wxString type(prop->GetEditorType());
    if (type == _T("multiline") || type == _T("multilinechoice") || type == _T("stringlist"))
    {
        wxString value = wxConvertToMultilineText(oldValue.GetString());
        wxString msg;
        wxString name(prop->GetDisplayName());
        msg.Printf(_("Edit %s:"), name.c_str());
        wxMultiLineTextEditor dialog(wxGetTopLevelParent(parentWindow),
            -1, _("Edit Text Property"), msg, value);
        if (dialog.ShowModal() == wxID_OK)
        {
            value = wxConvertToSingleText(dialog.GetText());
            
            newValue = wxVariant(value, oldValue.GetName());
            return true;
        }
        else
            return false;
    }
    else if (type == _T("filename") || type == _T("editablechoicefilename"))
    {
        wxString fullPath = oldValue.GetString();
        wxString defaultDir ;
        wxString defaultFilename = wxFileNameFromPath(fullPath);
        
        wxString msg = _("Choose a filename");
        wxFileDialog dialog(wxGetTopLevelParent(parentWindow),
            msg, defaultDir, defaultFilename, wxT("*.*"));
        if (dialog.ShowModal() == wxID_OK)
        {
            fullPath = dialog.GetPath();
            
            newValue = wxVariant(fullPath, oldValue.GetName());
            return true;
        }
        else
            return false;
    }
    else if (type == _T("path"))
    {
        wxString fullPath = oldValue.GetString();
        
        wxString msg = _("Choose a path");
        wxDirDialog dialog(wxGetTopLevelParent(parentWindow),
            msg, fullPath);
        if (dialog.ShowModal() == wxID_OK)
        {
            fullPath = dialog.GetPath();
            
            newValue = wxVariant(fullPath, oldValue.GetName());
            return true;
        }
        else
            return false;
    }
    else if (type == _T("colour"))
    {
        wxString value = oldValue.GetString();
        wxColour color ;
        if ( value.Length() == 6)
        {
            unsigned long tmp ;
            if ( wxSscanf(value.c_str(), wxT("%lX"), &tmp) == 1 )
            {
                color = wxColour((unsigned char) ((tmp & 0xFF0000) >> 16) ,
                    (unsigned char) ((tmp & 0x00FF00) >> 8),
                    (unsigned char) ((tmp & 0x0000FF)));
            }
        }
        
        wxString caption = _("Please choose a colour");
        if ( color.Ok() )
            color = wxGetColourFromUserEx(wxGetTopLevelParent(parentWindow), color, caption ) ;
        else
            color = wxGetColourFromUserEx(wxGetTopLevelParent(parentWindow), wxNullColour, caption) ;
        
        if ( color.Ok() )
        {
            value.Printf(wxT("%02X%02X%02X"),color.Red(),color.Green(),color.Blue()) ;
            
            newValue = wxVariant(value, oldValue.GetName());
            return true;
        }
        else
            return false;
    }
    else if (type == _T("font"))
    {
        wxString value = oldValue.GetString();
        wxFont font = * wxNORMAL_FONT;
        wbFontSpecToFont(value, font);
        
        wxFontData fontData;
        fontData.SetInitialFont(font);
        
        wxFontDialog fontDialog(wxGetTopLevelParent(parentWindow),
            fontData);
        if (fontDialog.ShowModal())
        {
            if (fontDialog.GetFontData().GetChosenFont().Ok())
            {
                if (wbFontToFontSpec(fontDialog.GetFontData().GetChosenFont(), value))
                {
                    newValue = wxVariant(value, oldValue.GetName());
                    
                    return true;
                }
            }
        }
    }

    return false;
}

#if wbUSE_PROPERTYGRID
IMPLEMENT_DYNAMIC_CLASS(wxPropertyGridEx, wxPropertyGrid)

bool wxPropertyGridEx::Create( wxWindow *parent, wxWindowID id,
                 const wxPoint& pos,
                 const wxSize& size,
                 long style,
                 const wxString& name)
{
    wxPropertyGrid::Create(parent, id, pos, size, style, name);

#if wxCHECK_VERSION(3,0,0)
    // This works around initial showing of the horizontal scrollbar, but it
    // doesn't fix the miscalculation of the virtual size so scrolling by trackpad is still
    // possible. However, resizing the window corrects the problem. So can we fix it by
    // recalculating after initial layout? Something changed somewhere in 3.3.1 or before, perhaps in
    // event sequences. Propgrid or scrolled window generally?
    ShowScrollbars(wxSHOW_SB_NEVER, wxSHOW_SB_DEFAULT);
#endif

    if (UIUtilities::UsingDarkTheme())
    {
        m_colCapBack = wxColour(80, 80, 80);
        m_colLine = m_colCapBack;
        m_colMargin = m_colCapBack;
    }

    return true;
}

void wxPropertyGridEx::SetScrollbars(int pixelsPerUnitX,
                                    int pixelsPerUnitY,
                                    int noUnitsX,
                                    int noUnitsY,
                                    int xPos,
                                    int yPos,
                                    bool noRefresh)
{
    // Another attempt to eliminate the horizontall scrollbar.
    // Doesn't work, but ShowScrollbars does.
#if 1
    wxPropertyGrid::SetScrollbars(pixelsPerUnitX, pixelsPerUnitY, noUnitsX, noUnitsY, xPos, yPos, noRefresh);
#else
    wxPropertyGrid::SetScrollbars(0, pixelsPerUnitY, 0, noUnitsY, 0, yPos, noRefresh);
#endif
}

void wxPropertyGridEx::DoSetVirtualSize( int x, int y )
{
#if 1
    wxPropertyGrid::DoSetVirtualSize(x, y);
#else
    wxPropertyGrid::DoSetVirtualSize(x, y);

    // Disables both scrollbars in wxWidgets 3.3.1!
    int w, h;
    GetClientSize(& w, & h);
    m_virtualSize.x = w;
#endif
}

#endif
