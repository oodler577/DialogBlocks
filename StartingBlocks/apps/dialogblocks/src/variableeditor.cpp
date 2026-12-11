/////////////////////////////////////////////////////////////////////////////
// Name:        variableeditor.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "variableeditor.h"
#include "wbdocview.h"
#include "wbutils.h"
#include "guide/pmproject.h"

// Make an accessor name from the variable name
static wxString wbMakeAccessorRootName(const wxString& name);

////@begin XPM images
////@end XPM images

/*!
 * wbVariableEditorPanel type definition
 */

IMPLEMENT_CLASS( wbVariableEditorPanel, wxScrolledWindow )

/*!
 * wbVariableEditorPanel event table definition
 */

BEGIN_EVENT_TABLE( wbVariableEditorPanel, wxScrolledWindow )

////@begin wbVariableEditorPanel event table entries
    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_STATIC, wbVariableEditorPanel::OnUpdateVariableEditorStatic )

    EVT_LISTBOX( ID_VARIABLE_EDITOR_VARIABLES, wbVariableEditorPanel::OnVariableEditorVariables )
    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_VARIABLES, wbVariableEditorPanel::OnUpdateVariableEditorVariables )

    EVT_BUTTON( ID_VARIABLE_EDITOR_ADD, wbVariableEditorPanel::OnVariableEditorAdd )
    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_ADD, wbVariableEditorPanel::OnUpdateVariableEditorAdd )

    EVT_BUTTON( ID_VARIABLE_EDITOR_RENAME, wbVariableEditorPanel::OnVariableEditorRename )
    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_RENAME, wbVariableEditorPanel::OnUpdateVariableEditorRename )

    EVT_BUTTON( ID_VARIABLE_EDITOR_DELETE, wbVariableEditorPanel::OnVariableEditorDelete )
    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_DELETE, wbVariableEditorPanel::OnUpdateVariableEditorDelete )

    EVT_BUTTON( wxID_PASTE, wbVariableEditorPanel::OnPasteClick )
    EVT_UPDATE_UI( wxID_PASTE, wbVariableEditorPanel::OnPasteUpdate )

    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_NAME, wbVariableEditorPanel::OnUpdateVariableEditorName )

    EVT_TEXT( ID_VARIABLE_EDITOR_ROOT_NAME, wbVariableEditorPanel::OnVariableEditorRootNameTextUpdated )
    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_ROOT_NAME, wbVariableEditorPanel::OnUpdateVariableEditorRootName )

    EVT_COMBOBOX( ID_VARIABLE_EDITOR_TYPE, wbVariableEditorPanel::OnVariableEditorTypeSelected )
    EVT_TEXT( ID_VARIABLE_EDITOR_TYPE, wbVariableEditorPanel::OnVariableEditorTypeUpdated )
    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_TYPE, wbVariableEditorPanel::OnUpdateVariableEditorType )

    EVT_COMBOBOX( ID_VARIABLE_EDITOR_ACCESS, wbVariableEditorPanel::OnVariableEditorAccessSelected )
    EVT_TEXT( ID_VARIABLE_EDITOR_ACCESS, wbVariableEditorPanel::OnVariableEditorAccessUpdated )
    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_ACCESS, wbVariableEditorPanel::OnVariableEditorAccessUpdate )

    EVT_TEXT( ID_VARIABLE_EDITOR_DEFAULT_VALUE, wbVariableEditorPanel::OnVariableEditorDefaultValueUpdated )
    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_DEFAULT_VALUE, wbVariableEditorPanel::OnUpdateVariableEditorDefaultValue )

    EVT_TEXT( ID_VARIABLE_EDITOR_COMMENT, wbVariableEditorPanel::OnVariableEditorCommentUpdated )
    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_COMMENT, wbVariableEditorPanel::OnVariableEditorCommentUpdate )

#if defined(wbDATA_EXCHANGE)
    EVT_CHECKBOX( ID_VARIABLE_EDITOR_ADD_TO_DATA_CLASS, wbVariableEditorPanel::OnVariableEditorAddToDataClassClick )
    EVT_UPDATE_UI( ID_VARIABLE_EDITOR_ADD_TO_DATA_CLASS, wbVariableEditorPanel::OnVariableEditorAddToDataClassUpdate )
#endif

////@end wbVariableEditorPanel event table entries

END_EVENT_TABLE()

/*!
 * wbVariableEditorPanel constructor
 */

wbVariableEditorPanel::wbVariableEditorPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_document = NULL;
    m_currentSelection = -1;
    m_dontUpdate = TRUE;

    wxScrolledWindow::Create( parent, id, pos, size, style );

    CreateControls();

    m_dontUpdate = FALSE;
}

/*!
 * Control creation for wbVariableEditorPanel
 */

void wbVariableEditorPanel::CreateControls()
{    
////@begin wbVariableEditorPanel content construction
    wbVariableEditorPanel* itemScrolledWindow1 = this;

    this->SetHelpText(_("Edit custom variables for your class."));
    if (ShowToolTips())
        this->SetToolTip(_("Edit custom variables for your class."));
    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemScrolledWindow1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 1, wxGROW, 5);

    m_variablesParentSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(m_variablesParentSizer, 1, wxGROW, 5);

    m_variablesLabelCtrl = new wxStaticText( itemScrolledWindow1, ID_VARIABLE_EDITOR_STATIC, _("&Variables:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_variablesParentSizer->Add(m_variablesLabelCtrl, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemListBox7Strings;
    wxListBox* itemListBox7 = new wxListBox( itemScrolledWindow1, ID_VARIABLE_EDITOR_VARIABLES, wxDefaultPosition, wxSize(-1, 100), itemListBox7Strings, wxLB_SINGLE );
    itemListBox7->SetHelpText(_("The list of variables for this class."));
    if (wbVariableEditorPanel::ShowToolTips())
        itemListBox7->SetToolTip(_("The list of variables for this class."));
    m_variablesParentSizer->Add(itemListBox7, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer8, 0, wxALIGN_BOTTOM, 5);

    wxButton* itemButton9 = new wxButton( itemScrolledWindow1, ID_VARIABLE_EDITOR_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton9->SetHelpText(_("Add a new variable"));
    if (wbVariableEditorPanel::ShowToolTips())
        itemButton9->SetToolTip(_("Add a new variable"));
    itemBoxSizer8->Add(itemButton9, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxButton* itemButton10 = new wxButton( itemScrolledWindow1, ID_VARIABLE_EDITOR_RENAME, _("&Rename"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Rename the selected variable"));
    if (wbVariableEditorPanel::ShowToolTips())
        itemButton10->SetToolTip(_("Rename the selected variable"));
    itemBoxSizer8->Add(itemButton10, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxButton* itemButton11 = new wxButton( itemScrolledWindow1, ID_VARIABLE_EDITOR_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Delete the selected variable"));
    if (wbVariableEditorPanel::ShowToolTips())
        itemButton11->SetToolTip(_("Delete the selected variable"));
    itemBoxSizer8->Add(itemButton11, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxButton* itemButton12 = new wxButton( itemScrolledWindow1, wxID_PASTE, _("&Paste"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Paste variables from copied element."));
    if (wbVariableEditorPanel::ShowToolTips())
        itemButton12->SetToolTip(_("Paste variables from copied element."));
    itemBoxSizer8->Add(itemButton12, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer13, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer13->Add(itemBoxSizer14, 1, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText15 = new wxStaticText( itemScrolledWindow1, ID_VARIABLE_EDITOR_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer14->Add(itemStaticText15, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl16 = new wxTextCtrl( itemScrolledWindow1, ID_VARIABLE_EDITOR_NAME, wxEmptyString, wxDefaultPosition, wxSize(20, -1), wxTE_READONLY );
    itemTextCtrl16->SetHelpText(_("The selected variable name."));
    if (wbVariableEditorPanel::ShowToolTips())
        itemTextCtrl16->SetToolTip(_("The selected variable name."));
    itemBoxSizer14->Add(itemTextCtrl16, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer17 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer13->Add(itemBoxSizer17, 1, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText18 = new wxStaticText( itemScrolledWindow1, ID_VARIABLE_EDITOR_STATIC, _("&Root accessor name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer17->Add(itemStaticText18, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl19 = new wxTextCtrl( itemScrolledWindow1, ID_VARIABLE_EDITOR_ROOT_NAME, wxEmptyString, wxDefaultPosition, wxSize(20, -1), 0 );
    itemTextCtrl19->SetHelpText(_("The name to which Get and Set will be prepended to generate accessors for this variable."));
    if (wbVariableEditorPanel::ShowToolTips())
        itemTextCtrl19->SetToolTip(_("The name to which Get and Set will be prepended to generate accessors for this variable."));
    itemBoxSizer17->Add(itemTextCtrl19, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer13->Add(itemBoxSizer20, 1, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText21 = new wxStaticText( itemScrolledWindow1, ID_VARIABLE_EDITOR_STATIC, _("&Type:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer20->Add(itemStaticText21, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemComboBox22Strings;
    wxComboBox* itemComboBox22 = new wxComboBox( itemScrolledWindow1, ID_VARIABLE_EDITOR_TYPE, wxEmptyString, wxDefaultPosition, wxSize(80, -1), itemComboBox22Strings, wxCB_DROPDOWN );
    itemComboBox22->SetHelpText(_("The type of this variable. Select from the list or enter your own type."));
    if (wbVariableEditorPanel::ShowToolTips())
        itemComboBox22->SetToolTip(_("The type of this variable. Select from the list or enter your own type."));
    itemBoxSizer20->Add(itemComboBox22, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer23 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer13->Add(itemBoxSizer23, 1, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText24 = new wxStaticText( itemScrolledWindow1, ID_VARIABLE_EDITOR_STATIC, _("&Access:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer23->Add(itemStaticText24, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemComboBox25Strings;
    itemComboBox25Strings.Add(_("Unspecified"));
    itemComboBox25Strings.Add(_("Public"));
    itemComboBox25Strings.Add(_("Private"));
    itemComboBox25Strings.Add(_("Protected"));
    wxComboBox* itemComboBox25 = new wxComboBox( itemScrolledWindow1, ID_VARIABLE_EDITOR_ACCESS, wxEmptyString, wxDefaultPosition, wxSize(80, -1), itemComboBox25Strings, wxCB_READONLY );
    itemComboBox25->SetHelpText(_("The access rights of this variable."));
    if (wbVariableEditorPanel::ShowToolTips())
        itemComboBox25->SetToolTip(_("The access rights of this variable."));
    itemBoxSizer23->Add(itemComboBox25, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer26 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer26, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer27 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer26->Add(itemBoxSizer27, 1, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText28 = new wxStaticText( itemScrolledWindow1, ID_VARIABLE_EDITOR_STATIC, _("&Default value:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer27->Add(itemStaticText28, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl29 = new wxTextCtrl( itemScrolledWindow1, ID_VARIABLE_EDITOR_DEFAULT_VALUE, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl29->SetHelpText(_("The default value for this variable. If a string, you should wrap it in _ or _T and quotation marks."));
    if (wbVariableEditorPanel::ShowToolTips())
        itemTextCtrl29->SetToolTip(_("The default value for this variable. If a string, you should wrap it in _ or _T and quotation marks."));
    itemBoxSizer27->Add(itemTextCtrl29, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer30 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer26->Add(itemBoxSizer30, 1, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText31 = new wxStaticText( itemScrolledWindow1, wxID_STATIC, _("C&omment:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer30->Add(itemStaticText31, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl32 = new wxTextCtrl( itemScrolledWindow1, ID_VARIABLE_EDITOR_COMMENT, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl32->SetHelpText(_("An optional comment."));
    if (wbVariableEditorPanel::ShowToolTips())
        itemTextCtrl32->SetToolTip(_("An optional comment."));
    itemBoxSizer30->Add(itemTextCtrl32, 0, wxGROW|wxALL, 5);

#if defined(wbDATA_EXCHANGE)
    m_useDataClass = new wxCheckBox( itemScrolledWindow1, ID_VARIABLE_EDITOR_ADD_TO_DATA_CLASS, _("Add to data &class"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useDataClass->SetValue(false);
    m_useDataClass->SetHelpText(_("Check to add to data class instead of window class."));
    if (wbVariableEditorPanel::ShowToolTips())
        m_useDataClass->SetToolTip(_("Check to add to data class instead of window class."));
    itemBoxSizer3->Add(m_useDataClass, 0, wxALIGN_LEFT|wxALL, 5);

#endif

////@end wbVariableEditorPanel content construction

    SetScrollRate(10, 10);

    // We need this control now we've removed the static box
#if 0
    if (wbHasSmallScreen())
    {
        m_variablesParentSizer->Show(m_variablesLabelCtrl, false);
    }
#endif

    wxComboBox* typeCombo = (wxComboBox*) FindWindow(ID_VARIABLE_EDITOR_TYPE);
    typeCombo->Append(wxT("wxString"));
    typeCombo->Append(wxT("int"));
    typeCombo->Append(wxT("long"));
    typeCombo->Append(wxT("float"));
    typeCombo->Append(wxT("double"));
    typeCombo->Append(wxT("bool"));
    SetHelpText(_("Edit custom variables here."));
}

/*!
 * Event handler for ID_VARIABLE_EDITOR_VARIABLES
 */

void wbVariableEditorPanel::OnVariableEditorVariables( wxCommandEvent& event )
{
    if (m_dontUpdate)
        return;

    TransferDataFromWindow();
    m_currentSelection = event.GetSelection();
    TransferDataToWindow();
}

/*!
 * Update event handler for ID_VARIABLE_EDITOR_VARIABLES
 */

void wbVariableEditorPanel::OnUpdateVariableEditorVariables( wxUpdateUIEvent& event )
{
    event.Enable(m_document != NULL);
}

/*!
 * Event handler for ID_VARIABLE_EDITOR_ADD
 */

void wbVariableEditorPanel::OnVariableEditorAdd( wxCommandEvent& event )
{
    wxString newVariableName = wxGetTextFromUser(_("Please enter a new variable name."), _("New Variable"));
    if (!newVariableName.IsEmpty())
    {
        wxString existingName = FindVariable(newVariableName);
        if (!existingName.IsEmpty())
        {
            wxMessageBox(_("Sorry, this name is already taken."), _("Add Variable"), wxICON_INFORMATION|wxOK);
            return;
        }
        else
        {
            TransferDataFromWindow();

            wxString rootName = wbMakeAccessorRootName(newVariableName);
            wxString combinedString = newVariableName + wxT("|wxString|") + rootName + wxT("|");
            m_document->GetMemberVariables().Add(combinedString);
            wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
            variableList->Append(newVariableName);
            variableList->SetSelection(variableList->GetCount() - 1);
            m_currentSelection = variableList->GetCount() - 1;

            SetModified();

            TransferDataToWindow();
        }
    }
}

/// Set the relevant document(s) to be modified
void wbVariableEditorPanel::SetModified()
{
    if (m_document)
    {
        m_document->SetModified(true);
        
        /// Finds the nearest ancestor proxy that has separate files.
        wbProxy* sepFilesProxy = m_document->GetProxy()->FindSeparateFilesAncestorProxy();
        if (sepFilesProxy && (sepFilesProxy != m_document->GetProxy()))
            sepFilesProxy->GetDocument()->SetModified(true);
        
        m_document->GetProject()->SetModified(true);
    }
}

/*!
 * Update event handler for ID_VARIABLE_EDITOR_ADD
 */

void wbVariableEditorPanel::OnUpdateVariableEditorAdd( wxUpdateUIEvent& event )
{
    event.Enable(m_document != NULL);
}

/*!
 * Event handler for ID_VARIABLE_EDITOR_RENAME
 */

void wbVariableEditorPanel::OnVariableEditorRename( wxCommandEvent& event )
{
    if (!m_document)
        return;

    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    if (variableList && variableList->GetSelection() > -1)
    {
        wxString sel = variableList->GetStringSelection();
        int index = 0;
        wxString var = FindVariable(sel, & index);
        if (!var.IsEmpty())
        {
            wxString newVariableName = wxGetTextFromUser(_("Please enter a new variable name."), _("Rename Variable"),
            sel);
            if (!newVariableName.IsEmpty())
            {
                int oldIndex = 0;
                wxString existingName = FindVariable(newVariableName, & oldIndex);
                if (!existingName.IsEmpty() && index != oldIndex)
                {
                    wxMessageBox(_("Sorry, this name is already taken."), _("Rename Variable"), wxICON_INFORMATION|wxOK);
                    return;
                }
                else
                {
                    wxTextCtrl* defaultValueCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_DEFAULT_VALUE);
                    wxTextCtrl* commentCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_COMMENT);
                    wxTextCtrl* rootNameCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_ROOT_NAME);
                    wxComboBox* typeCombo = (wxComboBox*) FindWindow(ID_VARIABLE_EDITOR_TYPE);
                    wxComboBox* accessCombo = (wxComboBox*) FindWindow(ID_VARIABLE_EDITOR_ACCESS);
                    int accessType = accessCombo->GetSelection();
                    wxString accessTypeStr = wxString::Format(wxT("%d"), accessType);
                    bool useDataClass = m_useDataClass->GetValue();

                    // TODO: make root accessor name out of name
                    wxString combinedString = newVariableName + wxT("|") + typeCombo->GetValue() + wxT("|") + rootNameCtrl->GetValue() + wxT("|") + defaultValueCtrl->GetValue() + wxT("|") + accessTypeStr;
                    combinedString += wxT("|");
                    if (useDataClass)
                        combinedString += wxT("1");
                    else
                        combinedString += wxT("0");
                    combinedString += wxT("|");
                    combinedString += commentCtrl->GetValue();

                    m_document->GetMemberVariables()[(size_t) index] = combinedString;
                    variableList->SetString(index, newVariableName);
                    
                    SetModified();

                    TransferDataToWindow();

                    // Find 'sel' in proxy hierarchy and rename to 'newVariableName'
                    wbProxy* topProxy = m_document->GetTopLevelProxy();
                    ReplaceDataVariableName(topProxy, sel, newVariableName);
                }
            }
        }
    }
}

void wbVariableEditorPanel::ReplaceDataVariableName(wbProxy* proxy, const wxString& oldVariableName, const wxString& newVariableName)
{
    wxString variableName = proxy->GetPropertyString(wxT("Data variable"));
    if (!variableName.IsEmpty() && variableName == oldVariableName)
        proxy->SetPropertyString(wxT("Data variable"), newVariableName);

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        ReplaceDataVariableName(child, oldVariableName, newVariableName);
        node = node->GetNext();
    }
}


/*!
 * Update event handler for ID_VARIABLE_EDITOR_RENAME
 */

void wbVariableEditorPanel::OnUpdateVariableEditorRename( wxUpdateUIEvent& event )
{
    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    event.Enable(m_document && variableList->GetSelection() > -1);
}

/*!
 * Update event handler for ID_VARIABLE_EDITOR_NAME
 */

void wbVariableEditorPanel::OnUpdateVariableEditorName( wxUpdateUIEvent& event )
{
    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    event.Enable(m_document && variableList->GetSelection() > -1);
}

/*!
 * Update event handler for ID_VARIABLE_EDITOR_DEFAULT_VALUE
 */

void wbVariableEditorPanel::OnUpdateVariableEditorDefaultValue( wxUpdateUIEvent& event )
{
    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    event.Enable(m_document && variableList->GetSelection() > -1);
}

/*!
 * Update event handler for ID_VARIABLE_EDITOR_TYPE
 */

void wbVariableEditorPanel::OnUpdateVariableEditorType( wxUpdateUIEvent& event )
{
    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    event.Enable(m_document && variableList->GetSelection() > -1);
}

/*!
 * Update event handler for ID_VARIABLE_EDITOR_ROOT_NAME
 */

void wbVariableEditorPanel::OnUpdateVariableEditorRootName( wxUpdateUIEvent& event )
{
    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    event.Enable(m_document && variableList->GetSelection() > -1);
}

/*!
 * Should we show tooltips?
 */

bool wbVariableEditorPanel::ShowToolTips()
{
    return wbUseToolTips();
}

/// Shows the variables
void wbVariableEditorPanel::UpdateView()
{
    m_dontUpdate = TRUE;

    // TODO: check if this dialog document _should_
    // have variables. E.g. a non-top-level doc
    // shouldn't.

    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    // wxButton* addButton = (wxButton*) FindWindow(ID_VARIABLE_EDITOR_ADD);
    // wxButton* renameButton = (wxButton*) FindWindow(ID_VARIABLE_EDITOR_RENAME);
    // wxButton* deleteButton = (wxButton*) FindWindow(ID_VARIABLE_EDITOR_DELETE);
    wxTextCtrl* nameCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_NAME);
    wxTextCtrl* defaultValueCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_DEFAULT_VALUE);
    wxTextCtrl* commentCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_COMMENT);
    // wxComboBox* typeCombo = (wxComboBox*) FindWindow(ID_VARIABLE_EDITOR_TYPE);
    wxTextCtrl* accessorsRootName = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_ROOT_NAME);

    variableList->Clear();
    nameCtrl->Clear();
    defaultValueCtrl->Clear();
    commentCtrl->Clear();
    accessorsRootName->Clear();
#if defined(wbDATA_EXCHANGE)
    m_useDataClass->SetValue(false);
#endif

    m_currentSelection = -1;

    if (m_document)
    {
        //m_staticBox->Enable(TRUE);
        wxString msg;
        // wxString className(m_document->GetProxy()->GetPropertyString(wxT("Class")));
        wxString title(m_document->GetProxy()->GetTreeTitle());
        msg.Printf(_("Variables for %s"), (const wxChar*) title.c_str());
        msg += wxT(":");
        m_variablesLabelCtrl->SetLabel(msg);
        //m_staticBox->SetLabel(msg);

        variableList->Enable(TRUE);
        m_document->SortMemberVariables();
        wxArrayString& vars = m_document->GetMemberVariables();
        size_t i;
        for (i = 0; i < vars.GetCount(); i++)
        {
            wxString var = vars[i];
            wxString varName, varDefaultValue, varType, varRootName, comment;
            int accessType = 0;
            bool useDataClass = false;
            wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
            variableList->Append(varName);
        }
        TransferDataToWindow();
    }
    else
    {
        //m_staticBox->Enable(FALSE);
        //m_staticBox->SetLabel(_("Variables"));
        m_variablesLabelCtrl->SetLabel(_("Variables:"));

    }
    m_dontUpdate = FALSE;
}

/// Finds a variable by name in the current document
wxString wbVariableEditorPanel::FindVariable(const wxString& name, int* index)
{
    if (!m_document)
        return wxEmptyString;

    wxArrayString& vars = m_document->GetMemberVariables();
    size_t i;
    for (i = 0; i < vars.GetCount(); i++)
    {
        wxString var = vars[i];
        wxString varName, varDefaultValue, varType, varRootName, comment;
        int accessType;
        bool useDataClass = false;
        wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
        if (varName == name)
        {
            if (index)
                *index = i;
            return var;
        }
    }
    return wxEmptyString;
}

/// Transfers data
bool wbVariableEditorPanel::TransferDataToWindow()
{
    m_dontUpdate = TRUE;

    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    wxTextCtrl* nameCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_NAME);
    wxTextCtrl* defaultValueCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_DEFAULT_VALUE);
    wxTextCtrl* commentCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_COMMENT);
    wxComboBox* typeCombo = (wxComboBox*) FindWindow(ID_VARIABLE_EDITOR_TYPE);
    wxTextCtrl* accessorsRootName = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_ROOT_NAME);
    wxComboBox* accessCombo = (wxComboBox*) FindWindow(ID_VARIABLE_EDITOR_ACCESS);

    int sel = m_currentSelection;

    if (m_document && sel > -1)
    {
        wxString name = variableList->GetString(sel);
        wxString var = FindVariable(name);

        //wxLogDebug(wxT("TransferDataToWindow: variable info %s"), (const wxChar*) var);

        wxString varName, varDefaultValue, varType, varRootName, comment;
        int accessType = 0;
        bool useDataClass = false;
        wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);

        if (!var.IsEmpty())
        {
            nameCtrl->SetValue(name);

            if (typeCombo->FindString(varType) != wxNOT_FOUND)
                typeCombo->SetStringSelection(varType);
            else
            {
                typeCombo->SetSelection(wxNOT_FOUND);
                typeCombo->SetValue(varType);
            }

            defaultValueCtrl->SetValue(varDefaultValue);
            commentCtrl->SetValue(comment);
            accessorsRootName->SetValue(varRootName);
        }
        accessCombo->SetSelection(accessType);
#if defined(wbDATA_EXCHANGE)
        m_useDataClass->SetValue(useDataClass);
#endif
    }
    else
    {
        nameCtrl->Clear();
        defaultValueCtrl->Clear();
        commentCtrl->Clear();
        typeCombo->SetValue(wxEmptyString);
        accessorsRootName->SetValue(wxEmptyString);
        accessCombo->SetSelection(-1);
#if defined(wbDATA_EXCHANGE)
        m_useDataClass->SetValue(false);
#endif
    }
    m_dontUpdate = FALSE;

    return TRUE;
}

/// Transfers data
bool wbVariableEditorPanel::TransferDataFromWindow()
{
//    wxLogDebug("TransferDataFromWindow");

    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    // wxTextCtrl* nameCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_NAME);
    wxTextCtrl* defaultValueCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_DEFAULT_VALUE);
    wxTextCtrl* commentCtrl = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_COMMENT);
    wxComboBox* typeCombo = (wxComboBox*) FindWindow(ID_VARIABLE_EDITOR_TYPE);
    wxTextCtrl* accessorsRootName = (wxTextCtrl*) FindWindow(ID_VARIABLE_EDITOR_ROOT_NAME);
    wxComboBox* accessCombo = (wxComboBox*) FindWindow(ID_VARIABLE_EDITOR_ACCESS);

    int sel = m_currentSelection;

    if (m_document && sel > -1)
    {
        wxString name = variableList->GetString(sel);
        int index = 0;
        wxString var = FindVariable(name, & index);
        if (var.IsEmpty())
        {
            // Something's wrong
            //wxLogDebug("Could not find variable name");
            return FALSE;
        }

        wxString varName, varDefaultValue, varType, varRootName, comment;
        int accessType = 0;
        bool useDataClass = false;
        wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);

        varDefaultValue = defaultValueCtrl->GetValue();
        varType = typeCombo->GetValue();
        varRootName = accessorsRootName->GetValue();
        accessType = accessCombo->GetSelection();
        wxString accessTypeStr = wxString::Format(wxT("%d"), accessType);
        useDataClass = m_useDataClass->GetValue();
        comment = commentCtrl->GetValue();

        var = varName + wxT("|") + varType + wxT("|") + varRootName + wxT("|") + varDefaultValue + wxT("|") + accessTypeStr;
        var += wxT("|");
        if (useDataClass)
            var += wxT("1");
        else
            var += wxT("0");
        var += wxT("|");
        var += comment;

        //wxLogDebug(wxT("TransferDataFromWindow: New variable info = %s"), (const wxChar*) var);
        m_document->GetMemberVariables()[(size_t) index] = var;
    }
    return TRUE;
}

/*!
 * Update event handler for ID_VARIABLE_EDITOR_STATIC
 */

void wbVariableEditorPanel::OnUpdateVariableEditorStatic( wxUpdateUIEvent& event )
{
    event.Enable(m_document != NULL);
}

/*!
 * Event handler for ID_VARIABLE_EDITOR_DELETE
 */

void wbVariableEditorPanel::OnVariableEditorDelete( wxCommandEvent& event )
{
    if (!m_document)
        return;

    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    if (variableList && variableList->GetSelection() > -1)
    {
        wxString sel = variableList->GetStringSelection();
        int index = 0;
        wxString var = FindVariable(sel, & index);
        if (!var.IsEmpty())
        {
            //wxLogDebug(wxT("Before deletion: variable info at %d is %s"), index, (const wxChar*) var);
            m_dontUpdate = true;

            m_document->GetMemberVariables().RemoveAt(index);
            variableList->Delete(index);
            m_currentSelection = -1;

            SetModified();
            
            TransferDataToWindow();

            //wxString var2 = m_document->GetMemberVariables()[index];
            //wxLogDebug(wxT("After deletion: variable info at %d is %s"), index, (const wxChar*) var2);

            m_dontUpdate = false;
        }
    }
}

/*!
 * Update event handler for ID_VARIABLE_EDITOR_DELETE
 */

void wbVariableEditorPanel::OnUpdateVariableEditorDelete( wxUpdateUIEvent& event )
{
    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    event.Enable(m_document && variableList->GetSelection() > -1);
}

// Make an accessor name from the variable name
static wxString wbMakeAccessorRootName(const wxString& name)
{
    if (name.IsEmpty())
        return wxT("");

    wxString str(name);

    // Find first underscore
    // so we can skip a short prefix
    int pos = str.Find(_T('_'));
    if (pos != wxNOT_FOUND && pos < 4)
        str = str.Mid(pos+1);

    if (!str.IsEmpty())
    {
        wxChar ch = str.GetChar(0);
        str.SetChar(0, wxToupper(ch));
    }

    // Eliminate all underscores, making the
    // letter that follows upper case.
    wxString str2;
    size_t i;
    for (i = 0; i < str.Length(); i++)
    {
        if (str[i] == wxT('_'))
        {
            // Skip this, but make the following
            // character upper case
            if (i < (str.Length() - 1))
            {
                wxChar ch = str.GetChar(i+1);
                str.SetChar(i+1, wxToupper(ch));
            }
        }
        else
            str2 += str[i];
    }

    return str2;
}
/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_VARIABLE_EDITOR_TYPE
 */

void wbVariableEditorPanel::OnVariableEditorTypeSelected( wxCommandEvent& event )
{
#if 0
    wxString selStr = ((wxComboBox*) FindWindow(ID_VARIABLE_EDITOR_TYPE))->GetValue();
    int selInt = ((wxComboBox*) FindWindow(ID_VARIABLE_EDITOR_TYPE))->GetSelection();
    // wxLogDebug("OnVariableEditorTypeSelected: %s, %d", (const wxChar*) selStr, selInt);
#endif

    if (m_dontUpdate)
    {
        return;
    }
    TransferDataFromWindow();

    SetModified();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_VARIABLE_EDITOR_TYPE
 */

void wbVariableEditorPanel::OnVariableEditorTypeUpdated( wxCommandEvent& event )
{
    if (m_dontUpdate)
        return;
    TransferDataFromWindow();

    SetModified();
}


/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_VARIABLE_EDITOR_DEFAULT_VALUE
 */

void wbVariableEditorPanel::OnVariableEditorDefaultValueUpdated( wxCommandEvent& event )
{
    if (m_dontUpdate)
        return;
    TransferDataFromWindow();

    SetModified();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbVariableEditorPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbVariableEditorPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbVariableEditorPanel bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbVariableEditorPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbVariableEditorPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbVariableEditorPanel icon retrieval
}

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_VARIABLE_EDITOR_ACCESS
 */

void wbVariableEditorPanel::OnVariableEditorAccessSelected( wxCommandEvent& event )
{
    if (m_dontUpdate)
    {
        return;
    }
    TransferDataFromWindow();

    SetModified();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_VARIABLE_EDITOR_ACCESS
 */

void wbVariableEditorPanel::OnVariableEditorAccessUpdated( wxCommandEvent& event )
{
    if (m_dontUpdate)
        return;
    TransferDataFromWindow();

    SetModified();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_ACCESS
 */

void wbVariableEditorPanel::OnVariableEditorAccessUpdate( wxUpdateUIEvent& event )
{
    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    event.Enable(m_document && variableList->GetSelection() > -1);
}



/*!
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_VARIABLE_EDITOR_ADD_TO_DATA_CLASS
 */

void wbVariableEditorPanel::OnVariableEditorAddToDataClassClick( wxCommandEvent& event )
{
    if (m_dontUpdate)
    {
        return;
    }
    TransferDataFromWindow();

    SetModified();
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_ADD_TO_DATA_CLASS
 */

void wbVariableEditorPanel::OnVariableEditorAddToDataClassUpdate( wxUpdateUIEvent& event )
{
    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    event.Enable(m_document && variableList->GetSelection() > -1);
}


/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_VARIABLE_EDITOR_COMMENT
 */

void wbVariableEditorPanel::OnVariableEditorCommentUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (m_dontUpdate)
        return;
    TransferDataFromWindow();
    SetModified();
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_VARIABLE_EDITOR_COMMENT
 */

void wbVariableEditorPanel::OnVariableEditorCommentUpdate( wxUpdateUIEvent& event )
{
    wxListBox* variableList = (wxListBox*) FindWindow(ID_VARIABLE_EDITOR_VARIABLES);
    event.Enable(m_document && variableList->GetSelection() > -1);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_PASTE
 */

void wbVariableEditorPanel::OnPasteClick( wxCommandEvent& WXUNUSED(event) )
{
    wbDialogDocument* dialogDoc = wxDynamicCast(pmGetProjectManager().GetTreeClipboard(), wbDialogDocument);
    if (m_document && dialogDoc && !dialogDoc->GetMemberVariables().IsEmpty())
    {
        TransferDataToWindow();
        size_t i;
        for (i = 0; i < dialogDoc->GetMemberVariables().GetCount(); i++)
        {
            m_document->GetMemberVariables().Add(dialogDoc->GetMemberVariables()[i]);
        }
        UpdateView();
        SetModified();
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for wxID_PASTE
 */

void wbVariableEditorPanel::OnPasteUpdate( wxUpdateUIEvent& event )
{
    wbDialogDocument* dialogDoc = wxDynamicCast(pmGetProjectManager().GetTreeClipboard(), wbDialogDocument);
    event.Enable(m_document && dialogDoc && !dialogDoc->GetMemberVariables().IsEmpty());
}


/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_VARIABLE_EDITOR_ROOT_NAME
 */

void wbVariableEditorPanel::OnVariableEditorRootNameTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    if (m_dontUpdate)
        return;
    TransferDataFromWindow();

    SetModified();
}

