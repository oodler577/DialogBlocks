/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementderivationdlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     16/02/2007 09:44:09
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "wbelementderivationdlg.h"

#include "dialogblocks.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbElementDerivationDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbElementDerivationDialog, wxDialog )

/*!
 * wbElementDerivationDialog event table definition
 */

BEGIN_EVENT_TABLE( wbElementDerivationDialog, wxDialog )

////@begin wbElementDerivationDialog event table entries
    EVT_TEXT( ID_ELEMENT_DERIVATION_CLASS_NAME, wbElementDerivationDialog::OnElementDerivationClassNameUpdated )

    EVT_UPDATE_UI( ID_ELEMENT_DERIVATION_USE_SEPARATE_FILES, wbElementDerivationDialog::OnElementDerivationUseSeparateFilesUpdate )

    EVT_UPDATE_UI( ID_ELEMENT_DERIVATION_CLASS_FILENAME, wbElementDerivationDialog::OnElementDerivationClassFilenameUpdate )

    EVT_UPDATE_UI( ID_ELEMENT_DERIVATION_HEADER_FILENAME, wbElementDerivationDialog::OnElementDerivationHeaderFilenameUpdate )

    EVT_BUTTON( wxID_OK, wbElementDerivationDialog::OnOkClick )

    EVT_BUTTON( wxID_HELP, wbElementDerivationDialog::OnHelp )

////@end wbElementDerivationDialog event table entries

END_EVENT_TABLE()

/*!
 * wbElementDerivationDialog constructors
 */

wbElementDerivationDialog::wbElementDerivationDialog()
{
    Init();
}

wbElementDerivationDialog::wbElementDerivationDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*!
 * wbElementDerivationDialog creator
 */

bool wbElementDerivationDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbElementDerivationDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbElementDerivationDialog creation
    return true;
}

/*!
 * wbElementDerivationDialog destructor
 */

wbElementDerivationDialog::~wbElementDerivationDialog()
{
////@begin wbElementDerivationDialog destruction
////@end wbElementDerivationDialog destruction
}

/*!
 * Member initialisation 
 */

void wbElementDerivationDialog::Init()
{
////@begin wbElementDerivationDialog member initialisation
    m_externalImplementation = false;
    m_useSeparateFiles = true;
    m_parentSizer = NULL;
    m_youCanChangeCtrl = NULL;
    m_baseClassCtrl = NULL;
    m_derivedClassCtrl = NULL;
    m_externalImplementationCtrl = NULL;
    m_infoCtrl1 = NULL;
    m_useSeparateFilesCtrl = NULL;
    m_infoCtrl2 = NULL;
    m_implementationFilenameCtrl = NULL;
    m_headerFilenameCtrl = NULL;
////@end wbElementDerivationDialog member initialisation
}
/*!
 * Control creation for wbElementDerivationDialog
 */

void wbElementDerivationDialog::CreateControls()
{    
////@begin wbElementDerivationDialog content construction
    wbElementDerivationDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_parentSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_parentSizer, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("A new class must be created for elements of this class. Please\nspecify a class name and (optionally) files for the class declaration\nand implementation."), wxDefaultPosition, wxDefaultSize, 0 );
    m_parentSizer->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    m_youCanChangeCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("You can change any of these settings later in the property editor."), wxDefaultPosition, wxDefaultSize, 0 );
    m_parentSizer->Add(m_youCanChangeCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    m_parentSizer->Add(0, 0, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticLine* itemStaticLine7 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_parentSizer->Add(itemStaticLine7, 0, wxGROW|wxALL, 5);

    m_parentSizer->Add(0, 0, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxFlexGridSizer* itemFlexGridSizer9 = new wxFlexGridSizer(2, 2, 0, 0);
    m_parentSizer->Add(itemFlexGridSizer9, 0, wxGROW, 5);

    wxStaticText* itemStaticText10 = new wxStaticText( itemDialog1, wxID_STATIC, _("Base class:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer9->Add(itemStaticText10, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_baseClassCtrl = new wxTextCtrl( itemDialog1, ID_ELEMENT_DERIVATION_BASE_CLASS, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    m_baseClassCtrl->SetHelpText(_("The C++ base class from which your class will be derived."));
    if (wbElementDerivationDialog::ShowToolTips())
        m_baseClassCtrl->SetToolTip(_("The C++ base class from which your class will be derived."));
    itemFlexGridSizer9->Add(m_baseClassCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText12 = new wxStaticText( itemDialog1, wxID_STATIC, _("Derived class &name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer9->Add(itemStaticText12, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5);

    m_derivedClassCtrl = new wxTextCtrl( itemDialog1, ID_ELEMENT_DERIVATION_CLASS_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_derivedClassCtrl->SetHelpText(_("The C++ class name for the new window."));
    if (wbElementDerivationDialog::ShowToolTips())
        m_derivedClassCtrl->SetToolTip(_("The C++ class name for the new window."));
    itemFlexGridSizer9->Add(m_derivedClassCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemFlexGridSizer9->AddGrowableCol(1);

    m_parentSizer->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    m_externalImplementationCtrl = new wxCheckBox( itemDialog1, ID_ELEMENT_DERIVATION_EXTERNAL, _("The &implementation is external (defined elsewhere)"), wxDefaultPosition, wxDefaultSize, 0 );
    m_externalImplementationCtrl->SetValue(false);
    m_parentSizer->Add(m_externalImplementationCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    m_infoCtrl1 = new wxStaticText( itemDialog1, wxID_STATIC, _("If this is checked, DialogBlocks will not generate a new class\nat this point since it is defined somewhere else."), wxDefaultPosition, wxDefaultSize, wxALIGN_LEFT );
    m_parentSizer->Add(m_infoCtrl1, 0, wxALIGN_LEFT|wxALL, 5);

    m_parentSizer->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    m_useSeparateFilesCtrl = new wxCheckBox( itemDialog1, ID_ELEMENT_DERIVATION_USE_SEPARATE_FILES, _("&Use separate files"), wxDefaultPosition, wxDefaultSize, 0 );
    m_useSeparateFilesCtrl->SetValue(false);
    m_parentSizer->Add(m_useSeparateFilesCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    m_infoCtrl2 = new wxStaticText( itemDialog1, wxID_STATIC, _("If this is checked, DialogBlocks will put the class implementation\ninto separate files instead of those associated with the nearest\nindependent parent class."), wxDefaultPosition, wxDefaultSize, wxALIGN_LEFT );
    m_parentSizer->Add(m_infoCtrl2, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxHORIZONTAL);
    m_parentSizer->Add(itemBoxSizer20, 0, wxGROW, 5);

    itemBoxSizer20->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer20->Add(itemBoxSizer22, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText23 = new wxStaticText( itemDialog1, wxID_STATIC, _("C++ implementation &filename (for example, mywindow.cpp):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer22->Add(itemStaticText23, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP, 5);

    m_implementationFilenameCtrl = new wxTextCtrl( itemDialog1, ID_ELEMENT_DERIVATION_CLASS_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_implementationFilenameCtrl->SetHelpText(_("The implementation filename."));
    if (wbElementDerivationDialog::ShowToolTips())
        m_implementationFilenameCtrl->SetToolTip(_("The implementation filename."));
    itemBoxSizer22->Add(m_implementationFilenameCtrl, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText25 = new wxStaticText( itemDialog1, wxID_STATIC, _("C++ &header filename (for example, mywindow.h):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer22->Add(itemStaticText25, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_headerFilenameCtrl = new wxTextCtrl( itemDialog1, ID_ELEMENT_DERIVATION_HEADER_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_headerFilenameCtrl->SetHelpText(_("The header filename."));
    if (wbElementDerivationDialog::ShowToolTips())
        m_headerFilenameCtrl->SetToolTip(_("The header filename."));
    itemBoxSizer22->Add(m_headerFilenameCtrl, 0, wxGROW|wxALL, 5);

    wxStaticLine* itemStaticLine27 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_parentSizer->Add(itemStaticLine27, 0, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer28 = new wxStdDialogButtonSizer;

    m_parentSizer->Add(itemStdDialogButtonSizer28, 0, wxGROW|wxALL, 5);
    wxButton* itemButton29 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton29->SetDefault();
    itemButton29->SetHelpText(_("Click to create the element."));
    if (wbElementDerivationDialog::ShowToolTips())
        itemButton29->SetToolTip(_("Click to create the element."));
    itemStdDialogButtonSizer28->AddButton(itemButton29);

    wxButton* itemButton30 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton30->SetHelpText(_("Click to cancel element creation."));
    if (wbElementDerivationDialog::ShowToolTips())
        itemButton30->SetToolTip(_("Click to cancel element creation."));
    itemStdDialogButtonSizer28->AddButton(itemButton30);

    wxButton* itemButton31 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton31->SetHelpText(_("Click for more help on creating a new derived class."));
    if (wbElementDerivationDialog::ShowToolTips())
        itemButton31->SetToolTip(_("Click for more help on creating a new derived class."));
    itemStdDialogButtonSizer28->AddButton(itemButton31);

    itemStdDialogButtonSizer28->Realize();

    // Set validators
    m_baseClassCtrl->SetValidator( wxGenericValidator(& m_baseClassName) );
    m_derivedClassCtrl->SetValidator( wxGenericValidator(& m_className) );
    m_externalImplementationCtrl->SetValidator( wxGenericValidator(& m_externalImplementation) );
    m_useSeparateFilesCtrl->SetValidator( wxGenericValidator(& m_useSeparateFiles) );
    m_implementationFilenameCtrl->SetValidator( wxGenericValidator(& m_implementationFilename) );
    m_headerFilenameCtrl->SetValidator( wxGenericValidator(& m_headerFilename) );
////@end wbElementDerivationDialog content construction

    if (wbHasSmallScreen())
    {
        m_parentSizer->Show(m_youCanChangeCtrl, false);
        m_parentSizer->Show(m_infoCtrl1, false);
        m_parentSizer->Show(m_infoCtrl2, false);
    }
}

/*!
 * Should we show tooltips?
 */

bool wbElementDerivationDialog::ShowToolTips()
{
    return wbUseToolTips();

}

/*!
 * Get bitmap resources
 */

wxBitmap wbElementDerivationDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbElementDerivationDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbElementDerivationDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbElementDerivationDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbElementDerivationDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbElementDerivationDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_NEW_DIALOG_CLASS_NAME
 */

void wbElementDerivationDialog::OnElementDerivationClassNameUpdated( wxCommandEvent& WXUNUSED(event) )
{
    wxString className = m_derivedClassCtrl->GetValue();
    if (className.IsEmpty())
        return;
    
    wxString cppFilename = m_implementationFilenameCtrl->GetValue();
    wxString hFilename = m_headerFilenameCtrl->GetValue();
    
    wxString cppFilenameNew = GetFilenameForClassName(className, wxT("cpp"));
    wxString hFilenameNew = GetFilenameForClassName(className, wxT("h"));
    
    m_implementationFilenameCtrl->SetValue(cppFilenameNew);
    m_headerFilenameCtrl->SetValue(hFilenameNew);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbElementDerivationDialog::OnOkClick( wxCommandEvent& event )
{
    if (m_derivedClassCtrl->GetValue().IsEmpty())
    {
        wxMessageBox(_("Please supply a class name."), _("Element Derivation"), wxICON_EXCLAMATION|wxOK, this);
        return;
    }
 
    wxString cppFilename = m_implementationFilenameCtrl->GetValue();
    wxString hFilename = m_headerFilenameCtrl->GetValue();
    if (m_useSeparateFilesCtrl->GetValue() && (cppFilename.IsEmpty() || hFilename.IsEmpty()))
    {
        wxMessageBox(_("Please supply both filenames."), _("Element Derivation"), wxICON_EXCLAMATION|wxOK, this);
        return;
    }
    
    event.Skip();
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbElementDerivationDialog::OnHelp( wxCommandEvent& WXUNUSED(event) )
{
    wxString topic(wxTRANSLATE("Element derivation dialog"));

    wxGetApp().ShowHelp(topic, this);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_ELEMENT_DERIVATION_USE_SEPARATE_FILES
 */

void wbElementDerivationDialog::OnElementDerivationUseSeparateFilesUpdate( wxUpdateUIEvent& event )
{
    event.Enable(! m_externalImplementationCtrl->GetValue());
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_ELEMENT_DERIVATION_CLASS_FILENAME
 */

void wbElementDerivationDialog::OnElementDerivationClassFilenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(! m_externalImplementationCtrl->GetValue() && m_useSeparateFilesCtrl->GetValue() );
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_ELEMENT_DERIVATION_HEADER_FILENAME
 */

void wbElementDerivationDialog::OnElementDerivationHeaderFilenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(! m_externalImplementationCtrl->GetValue() && m_useSeparateFilesCtrl->GetValue() );
}

// Construct a filename given a class name    
wxString wbElementDerivationDialog::GetFilenameForClassName(const wxString& className, const wxString& extension)
{
    if (className.IsEmpty())
        return wxEmptyString;
    wxString fileName(className);

    if (!pmGetProjectManager().GetConfigValueBool(wxT("General/PreserveFilenameCase")))
        fileName.MakeLower();

    fileName << wxT(".") << extension;
    return fileName;
}

