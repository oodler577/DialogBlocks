/////////////////////////////////////////////////////////////////////////////
// Name:        wbcompilerpathdlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/10/04 20:03:18
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "symbols.h"

#if wbUSE_CONFIGURATION

#include "wbcompilerpathdlg.h"

#include "dialogblocks.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbCompilerPathDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbCompilerPathDialog, wxDialog )

/*!
 * wbCompilerPathDialog event table definition
 */

BEGIN_EVENT_TABLE( wbCompilerPathDialog, wxDialog )

////@begin wbCompilerPathDialog event table entries
    EVT_BUTTON( ID_COMPILER_PATH_BROWSE, wbCompilerPathDialog::OnCompilerPathBrowseClick )

    EVT_BUTTON( wxID_OK, wbCompilerPathDialog::OnOkClick )

    EVT_BUTTON( wxID_HELP, wbCompilerPathDialog::OnHelpClick )

////@end wbCompilerPathDialog event table entries

END_EVENT_TABLE()

/*!
 * wbCompilerPathDialog constructors
 */

wbCompilerPathDialog::wbCompilerPathDialog( )
{
    m_template = NULL;
}

wbCompilerPathDialog::wbCompilerPathDialog( wbConfigDataTemplate* templ, const wxString& currentPath, const wxString& errMsg, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(templ, currentPath, errMsg, parent, id, caption, pos, size, style);
}

/*!
 * wbCompilerPathDialog creator
 */

bool wbCompilerPathDialog::Create( wbConfigDataTemplate* templ, const wxString& currentPath, const wxString& errMsg, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_template = templ;
    m_compilerName = templ->GetDisplayName();
    m_compilerPath = currentPath;
    m_errMsg = errMsg;
    
////@begin wbCompilerPathDialog member initialisation
    m_msgStatic = NULL;
////@end wbCompilerPathDialog member initialisation

////@begin wbCompilerPathDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbCompilerPathDialog creation
    return TRUE;
}

/*!
 * Control creation for wbCompilerPathDialog
 */

void wbCompilerPathDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbCompilerPathDialog content construction
    wbCompilerPathDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    m_msgStatic = new wxStaticText( itemDialog1, ID_COMPILERPATHDLG_MSG, _("Please browse for the root path for the specified compiler. Do not\nspecify a 'bin' directory: DialogBlocks will append 'bin' to the root \npath itself. Please check that the path you have specified really is\nthe root of the compiler installation, and that it exists at that location.\n\nIf using VC++, please do not append a directory such as VC. \nDialogBlocks will search directories under the root.\n\nPress OK to confirm this path, which will be checked before being saved."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(m_msgStatic, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer6, 0, wxGROW, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("Compiler name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer6->Add(itemStaticText7, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, ID_COMPILER_PATH_DIALOG_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer6->Add(itemStaticText8, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText9 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Path:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText9, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer10, 0, wxGROW, 5);

    wxTextCtrl* itemTextCtrl11 = new wxTextCtrl( itemDialog1, ID_COMPILER_DIALOG_PATH, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    itemBoxSizer10->Add(itemTextCtrl11, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton12 = new wxButton( itemDialog1, ID_COMPILER_PATH_BROWSE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer10->Add(itemButton12, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer14 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer14, 0, wxGROW|wxALL, 5);
    wxButton* itemButton15 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton15->SetDefault();
    itemStdDialogButtonSizer14->AddButton(itemButton15);

    wxButton* itemButton16 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer14->AddButton(itemButton16);

    wxButton* itemButton17 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer14->AddButton(itemButton17);

    itemStdDialogButtonSizer14->Realize();

    // Set validators
    itemStaticText8->SetValidator( wxGenericValidator(& m_compilerName) );
    itemTextCtrl11->SetValidator( wxGenericValidator(& m_compilerPath) );
////@end wbCompilerPathDialog content construction

    if (!m_errMsg.IsEmpty())
    {
        wxString msg = m_errMsg + wxT("\n\n") + m_msgStatic->GetLabel();
        m_msgStatic->SetLabel(msg);
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbCompilerPathDialog::OnOkClick( wxCommandEvent& event )
{
    TransferDataFromWindow();

    wxString errMsg;
    if (!m_template->CheckCompilerPath(m_compilerPath, errMsg))
    {
        wxString msg;
        msg.Printf(_("Sorry, the path appears not to be correct for this compiler.\n\n%s\n\nUse anyway?"), (const wxChar*) errMsg);

        if (wxNO == wxMessageBox(msg, _("Compiler path"),
            wxYES_NO|wxICON_QUESTION, this))
            return;
    }

    EndModal(wxID_OK);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbCompilerPathDialog::OnHelpClick( wxCommandEvent& event )
{
    wxGetApp().ShowHelp(wxTRANSLATE("Compiler path dialog"), this);
}

/*!
 * Should we show tooltips?
 */

bool wbCompilerPathDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbCompilerPathDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbCompilerPathDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbCompilerPathDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbCompilerPathDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbCompilerPathDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbCompilerPathDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_COMPILER_PATH_BROWSE
 */

void wbCompilerPathDialog::OnCompilerPathBrowseClick( wxCommandEvent& event )
{
    TransferDataFromWindow();

    wxDirDialog dialog(this, _("Please choose a path for this compiler."), m_compilerPath);
    if (dialog.ShowModal() == wxID_OK)
    {
        m_compilerPath = dialog.GetPath();
        TransferDataToWindow();
    }
}

#endif
 // wbUSE_CONFIGURATION

