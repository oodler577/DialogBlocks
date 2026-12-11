/////////////////////////////////////////////////////////////////////////////
// Name:        wbintegritycheckeroptionsdlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     02/06/2007 23:44:26
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#if wbUSE_INTEGRITY_CHECKER

////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "wbintegritycheckeroptionsdlg.h"
#include "dialogblocks.h"

#include "wbutils.h"

////@begin XPM images
////@end XPM images


/*!
 * wbIntegrityCheckerOptionsDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbIntegrityCheckerOptionsDialog, wxDialog )


/*!
 * wbIntegrityCheckerOptionsDialog event table definition
 */

BEGIN_EVENT_TABLE( wbIntegrityCheckerOptionsDialog, wxDialog )

////@begin wbIntegrityCheckerOptionsDialog event table entries
    EVT_BUTTON( wxID_OK, wbIntegrityCheckerOptionsDialog::OnOkClick )

    EVT_BUTTON( wxID_HELP, wbIntegrityCheckerOptionsDialog::OnHelp )

////@end wbIntegrityCheckerOptionsDialog event table entries

END_EVENT_TABLE()


/*!
 * wbIntegrityCheckerOptionsDialog constructors
 */

wbIntegrityCheckerOptionsDialog::wbIntegrityCheckerOptionsDialog()
{
    Init();
}

wbIntegrityCheckerOptionsDialog::wbIntegrityCheckerOptionsDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * wbIntegrityCheckerOptionsDialog creator
 */

bool wbIntegrityCheckerOptionsDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbIntegrityCheckerOptionsDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbIntegrityCheckerOptionsDialog creation
    return true;
}


/*!
 * wbIntegrityCheckerOptionsDialog destructor
 */

wbIntegrityCheckerOptionsDialog::~wbIntegrityCheckerOptionsDialog()
{
////@begin wbIntegrityCheckerOptionsDialog destruction
////@end wbIntegrityCheckerOptionsDialog destruction
}


/*!
 * Member initialisation
 */

void wbIntegrityCheckerOptionsDialog::Init()
{
////@begin wbIntegrityCheckerOptionsDialog member initialisation
    m_bAutoCheck = false;
    m_bCheckConfigs = false;
    m_bShowErrors = false;
    m_bShowSuggestions = false;
    m_bShowWarnings = false;
    m_bWholeProject = false;
#if defined(NOTHING)
    m_errorsCtrl = NULL;
#endif
    m_errorsTreeCtrl = NULL;
    m_checkConfigsCtrl = NULL;
    m_autoCheckCtrl = NULL;
    m_wholeProjectCtrl = NULL;
#if defined(NOTHING)
    m_showErrorsCtrl = NULL;
#endif
#if defined(NOTHING)
    m_showWarningsCtrl = NULL;
#endif
#if defined(NOTHING)
    m_showSuggestionsCtrl = NULL;
#endif
////@end wbIntegrityCheckerOptionsDialog member initialisation
}


/*!
 * Control creation for wbIntegrityCheckerOptionsDialog
 */

void wbIntegrityCheckerOptionsDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbIntegrityCheckerOptionsDialog content construction
    wbIntegrityCheckerOptionsDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Choose the errors and categories that DialogBlocks will analyse.\nIf DialogBlocks is running slowly, choose fewer options."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxStaticText* itemStaticText6 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Errors to check:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

#if defined(NOTHING)
    wxArrayString m_errorsCtrlStrings;
    m_errorsCtrl = new wxCheckListBox( itemDialog1, ID_INTEGRITYCHECKEROPTIONSDIALOG_ERRORSCTRL, wxDefaultPosition, wxSize(-1, 200), m_errorsCtrlStrings, wxLB_SINGLE );
    itemBoxSizer3->Add(m_errorsCtrl, 1, wxGROW|wxALL, 5);

#endif

    m_errorsTreeCtrl = new wxCheckTreeCtrl( itemDialog1, ID_INTEGRITYCHECKEROPTIONSDIALOG_ERRORSTREECTRL, wxDefaultPosition, wxSize(100, 190), wxTR_HIDE_ROOT|wxTR_SINGLE );
    itemBoxSizer3->Add(m_errorsTreeCtrl, 1, wxGROW|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    m_checkConfigsCtrl = new wxCheckBox( itemDialog1, ID_INTEGRITYCHECKEROPTIONSDIALOG_CHECKCONFIGS, _("Check c&onfigurations for consistency"), wxDefaultPosition, wxDefaultSize, 0 );
    m_checkConfigsCtrl->SetValue(false);
    itemBoxSizer3->Add(m_checkConfigsCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    m_autoCheckCtrl = new wxCheckBox( itemDialog1, ID_INTEGRITYCHECKEROPTIONSDIALOG_AUTOCHECK, _("&Auto-check while editing"), wxDefaultPosition, wxDefaultSize, 0 );
    m_autoCheckCtrl->SetValue(false);
    itemBoxSizer3->Add(m_autoCheckCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    m_wholeProjectCtrl = new wxCheckBox( itemDialog1, ID_INTEGRITYCHECKEROPTIONSDIALOG_WHOLEPROJECT, _("Check the whole &project, not just the current element"), wxDefaultPosition, wxDefaultSize, 0 );
    m_wholeProjectCtrl->SetValue(false);
    itemBoxSizer3->Add(m_wholeProjectCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

#if defined(NOTHING)
    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer14, 0, wxGROW, 5);

    wxStaticText* itemStaticText15 = new wxStaticText( itemDialog1, wxID_STATIC, _("Show:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer14->Add(itemStaticText15, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_showErrorsCtrl = new wxCheckBox( itemDialog1, ID_INTEGRITYCHECKEROPTIONSDIALOG_SHOWERRORS, _("E&rrors"), wxDefaultPosition, wxDefaultSize, 0 );
    m_showErrorsCtrl->SetValue(false);
    itemBoxSizer14->Add(m_showErrorsCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_showWarningsCtrl = new wxCheckBox( itemDialog1, ID_INTEGRITYCHECKEROPTIONSDIALOG_SHOWWARNINGS, _("&Warnings"), wxDefaultPosition, wxDefaultSize, 0 );
    m_showWarningsCtrl->SetValue(false);
    itemBoxSizer14->Add(m_showWarningsCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_showSuggestionsCtrl = new wxCheckBox( itemDialog1, ID_INTEGRITYCHECKEROPTIONSDIALOG_SHOWSUGGESTIONS, _("&Suggestions"), wxDefaultPosition, wxDefaultSize, 0 );
    m_showSuggestionsCtrl->SetValue(false);
    itemBoxSizer14->Add(m_showSuggestionsCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

#endif

    wxStaticLine* itemStaticLine19 = new wxStaticLine( itemDialog1, ID_STATICLINE1, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine19, 0, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer20 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer20, 0, wxGROW|wxALL, 5);
    wxButton* itemButton21 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton21->SetDefault();
    itemButton21->SetHelpText(_("Click to confirm your selections."));
    if (wbIntegrityCheckerOptionsDialog::ShowToolTips())
        itemButton21->SetToolTip(_("Click to confirm your selections."));
    itemStdDialogButtonSizer20->AddButton(itemButton21);

    wxButton* itemButton22 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton22->SetHelpText(_("Click to cancel this operation."));
    if (wbIntegrityCheckerOptionsDialog::ShowToolTips())
        itemButton22->SetToolTip(_("Click to cancel this operation."));
    itemStdDialogButtonSizer20->AddButton(itemButton22);

    wxButton* itemButton23 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton23->SetHelpText(_("Click for more help."));
    if (wbIntegrityCheckerOptionsDialog::ShowToolTips())
        itemButton23->SetToolTip(_("Click for more help."));
    itemStdDialogButtonSizer20->AddButton(itemButton23);

    itemStdDialogButtonSizer20->Realize();

    // Set validators
    m_checkConfigsCtrl->SetValidator( wxGenericValidator(& m_bCheckConfigs) );
    m_autoCheckCtrl->SetValidator( wxGenericValidator(& m_bAutoCheck) );
    m_wholeProjectCtrl->SetValidator( wxGenericValidator(& m_bWholeProject) );
////@end wbIntegrityCheckerOptionsDialog content construction
}


/*!
 * Should we show tooltips?
 */

bool wbIntegrityCheckerOptionsDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbIntegrityCheckerOptionsDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbIntegrityCheckerOptionsDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbIntegrityCheckerOptionsDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbIntegrityCheckerOptionsDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbIntegrityCheckerOptionsDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbIntegrityCheckerOptionsDialog icon retrieval
}

/// Data transfer
bool wbIntegrityCheckerOptionsDialog::TransferDataToWindow()
{
    int options = wxGetApp().GetIntegrityChecker().GetOptions();
    m_bAutoCheck = (options & wbINTEGRITY_CHECKER_AUTOCHECK) != 0;
    m_bCheckConfigs = (options & wbINTEGRITY_CHECKER_CHECK_CONFIGURATIONS) != 0;
    m_bShowErrors = (options & wbINTEGRITY_CHECKER_CHECK_ERRORS) != 0;
    m_bShowWarnings = (options & wbINTEGRITY_CHECKER_CHECK_WARNINGS) != 0;
    m_bShowSuggestions = (options & wbINTEGRITY_CHECKER_CHECK_SUGGESTIONS) != 0;

    m_bWholeProject = (options & wbINTEGRITY_CHECKER_GLOBAL) != 0;
    
#if wbUSE_TREE_FOR_ANALYSIS_OPTIONS_DIALOG
    m_treeData.Clear();

    m_errorsTreeCtrl->DeleteAllItems();

    wxTreeItemId rootItem = m_errorsTreeCtrl->AddRoot(_("Options"));

    wbAnalysisOptionsTreeItemData* data = new wbAnalysisOptionsTreeItemData(wbIntegrityCategoryCritical);
    wxTreeItemId errorsItem = m_errorsTreeCtrl->AppendItem(rootItem, _("Errors"), -1, -1, data);
    data->SetChecked(m_bShowErrors);
    m_errorsTreeCtrl->SetIcon(errorsItem);
    m_treeData.Append((wxObject*) data);

    data = new wbAnalysisOptionsTreeItemData(wbIntegrityCategoryWarning);
    wxTreeItemId warningsItem = m_errorsTreeCtrl->AppendItem(rootItem, _("Warnings"), -1, -1, data);
    data->SetChecked(m_bShowWarnings);
    m_errorsTreeCtrl->SetIcon(warningsItem);
    m_treeData.Append((wxObject*) data);

    data = new wbAnalysisOptionsTreeItemData(wbIntegrityCategoryCritical);
    wxTreeItemId suggestionsItem = m_errorsTreeCtrl->AppendItem(rootItem, _("Suggestions"), -1, -1, data);
    data->SetChecked(m_bShowSuggestions);
    m_errorsTreeCtrl->SetIcon(suggestionsItem);
    m_treeData.Append((wxObject*) data);

    size_t i;
    for (i = 0; i < wxGetApp().GetIntegrityChecker().GetCount(); i++)
    {
        wbIntegrityErrorDefinition *def = wxGetApp().GetIntegrityChecker().GetErrorDefinition(i);

        wxTreeItemId parentId;
        if (def->GetErrorCategory() == wbIntegrityCategoryCritical)
            parentId = errorsItem;
        else if (def->GetErrorCategory() == wbIntegrityCategoryWarning)
            parentId = warningsItem;
        else if (def->GetErrorCategory() == wbIntegrityCategorySuggestion)
            parentId = suggestionsItem;

        data = new wbAnalysisOptionsTreeItemData(def);
        wxTreeItemId item = m_errorsTreeCtrl->AppendItem(parentId, def->GetName(), -1, -1, data);
        data->SetChecked(def->GetEnabled());
        m_errorsTreeCtrl->SetIcon(item);
        m_treeData.Append((wxObject*) data);
    }

    m_errorsTreeCtrl->Expand(errorsItem);
    m_errorsTreeCtrl->Expand(warningsItem);
    m_errorsTreeCtrl->Expand(suggestionsItem);

    m_errorsTreeCtrl->EnsureVisible(errorsItem);
    m_errorsTreeCtrl->Unselect();
#else
    m_errorsCtrl->Clear();
    size_t i;
    for (i = 0; i < wxGetApp().GetIntegrityChecker().GetCount(); i++)
    {
        wbIntegrityErrorDefinition *def = wxGetApp().GetIntegrityChecker().GetErrorDefinition(i);
        m_errorsCtrl->Append(def->GetName());
        m_errorsCtrl->Check(i, def->GetEnabled());
    }
#endif

    wxDialog::TransferDataToWindow();
    
    return true;
}

bool wbIntegrityCheckerOptionsDialog::TransferDataFromWindow()
{
    wxDialog::TransferDataFromWindow();
    
    int options = 0;
    
#if wbUSE_TREE_FOR_ANALYSIS_OPTIONS_DIALOG
    wxObjectList::compatibility_iterator node = m_treeData.GetFirst();
    while (node)
    {
        wbAnalysisOptionsTreeItemData* data = (wbAnalysisOptionsTreeItemData*) node->GetData();

        if (data->m_def)
        {
            data->m_def->SetEnabled(data->GetChecked());
        }
        else
        {
            if (data->m_category == wbIntegrityCategoryCritical)
                m_bShowErrors = data->GetChecked();
            else if (data->m_category == wbIntegrityCategoryWarning)
                m_bShowWarnings = data->GetChecked();
            else if (data->m_category == wbIntegrityCategorySuggestion)
                m_bShowSuggestions = data->GetChecked();
        }

        node = node->GetNext();
    }
#else
    size_t i;
    for (i = 0; i < wxGetApp().GetIntegrityChecker().GetCount(); i++)
    {
        wbIntegrityErrorDefinition *def = wxGetApp().GetIntegrityChecker().GetErrorDefinition(i);
        def->SetEnabled(m_errorsCtrl->IsChecked(i));
    }
#endif

    if (m_bAutoCheck)
        options |= wbINTEGRITY_CHECKER_AUTOCHECK;
    if (m_bCheckConfigs)
        options |= wbINTEGRITY_CHECKER_CHECK_CONFIGURATIONS;
    if (m_bShowErrors)
        options |= wbINTEGRITY_CHECKER_CHECK_ERRORS;
    if (m_bShowWarnings)
        options |= wbINTEGRITY_CHECKER_CHECK_WARNINGS;
    if (m_bShowSuggestions)
        options |= wbINTEGRITY_CHECKER_CHECK_SUGGESTIONS;
    if (m_bWholeProject)
        options |= wbINTEGRITY_CHECKER_GLOBAL;
    else
        options |= wbINTEGRITY_CHECKER_THIS_ELEMENT;
        
    wxGetApp().GetIntegrityChecker().SetOptions(options);

    wxGetApp().GetIntegrityChecker().SaveFile();
    
    return true;
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbIntegrityCheckerOptionsDialog::OnOkClick( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK in wbIntegrityCheckerOptionsDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK in wbIntegrityCheckerOptionsDialog. 
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbIntegrityCheckerOptionsDialog::OnHelp( wxCommandEvent& event )
{
    wxString topic(wxTRANSLATE("Project analysis options dialog"));

    wxGetApp().ShowHelp(topic, this);
}

#endif
    // wbUSE_INTEGRITY_CHECKER
