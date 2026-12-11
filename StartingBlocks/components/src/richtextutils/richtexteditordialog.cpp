/////////////////////////////////////////////////////////////////////////////
// Name:        richtexteditordialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     13/09/2010 15:02:20
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#include "richtextutils/richtexteditordialog.h"
#include "richtextutils/richtextcontainer.h"
#include "toolbarcust/toolbarcust.h"
#include "wx/aui/auibar.h"
#include "uiutils/buttonsizer_replace.h"

////@begin XPM images
////@end XPM images

/*
 * wxRichTextEditorDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextEditorDialog, wxDialog )

wxUICustomization* wxRichTextEditorDialog::sm_uiCustomization = NULL;
long               wxRichTextEditorDialog::sm_helpId = -1;
wxRect             wxRichTextEditorDialog::sm_rect = wxRect(-1, -1, -1, -1);

/*
 * wxRichTextEditorDialog event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextEditorDialog, wxDialog )

////@begin wxRichTextEditorDialog event table entries
    EVT_BUTTON( wxID_OK, wxRichTextEditorDialog::OnOkClick )
    EVT_BUTTON( wxID_HELP, wxRichTextEditorDialog::OnHelpClick )
    EVT_UPDATE_UI( wxID_HELP, wxRichTextEditorDialog::OnHelpUpdate )
////@end wxRichTextEditorDialog event table entries

END_EVENT_TABLE()

/*
 * wxRichTextEditorDialog constructors
 */

wxRichTextEditorDialog::wxRichTextEditorDialog()
{
    Init();
}

wxRichTextEditorDialog::wxRichTextEditorDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}

/*
 * wxRichTextEditorDialog creator
 */

bool wxRichTextEditorDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    wxPoint p(pos);
    wxSize s(size);
    if (s == wxDefaultSize)
    {
        if (sm_rect.GetSize() == wxDefaultSize)
        {
            sm_rect.SetSize(HiDPI::Scale(wxSize(600, 500), parent));
        }
        s = sm_rect.GetSize();
    }
    
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, p, s, style );

    CreateControls();
    Centre();

    return true;
}

/*
 * wxRichTextEditorDialog destructor
 */

wxRichTextEditorDialog::~wxRichTextEditorDialog()
{
    delete m_dialogCustomisation;

////@begin wxRichTextEditorDialog destruction
////@end wxRichTextEditorDialog destruction

    if (m_containerCtrl && m_containerCtrl->GetPrimaryContainer())
        m_containerCtrl->GetPrimaryContainer()->SetSecondaryContainer(NULL);
}

/*
 * Member initialisation
 */

void wxRichTextEditorDialog::Init()
{
    m_toolBarInfo = NULL;
    m_containerCtrl = NULL;
    m_imageCache = NULL;
    m_defaultParagraphStyle = wxT("Normal");
    m_primaryContainerWindow = NULL;
    m_msg = _("Text:");
    m_dialogCustomisation = NULL;

////@begin wxRichTextEditorDialog member initialisation
    m_customControlsSizer = NULL;
    m_msgCtrl = NULL;
    m_containerSizer = NULL;
    m_buttonSizerParent = NULL;
    m_dialogButtonSizer = NULL;
////@end wxRichTextEditorDialog member initialisation
}

/*
 * Control creation for wxRichTextEditorDialog
 */

void wxRichTextEditorDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wxRichTextEditorDialog content construction
    wxRichTextEditorDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_customControlsSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer3->Add(m_customControlsSizer, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_msgCtrl = new wxStaticText( itemDialog1, wxID_STATIC, _("Edit text here."), wxDefaultPosition, wxDefaultSize, 0 );
    m_msgCtrl->Wrap(wxDLG_UNIT(itemDialog1, wxSize(267, -1)).x);
    m_customControlsSizer->Add(m_msgCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_containerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer3->Add(m_containerSizer, 1, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine7 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine7, 0, wxGROW|wxALL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_buttonSizerParent = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(m_buttonSizerParent, 0, wxGROW, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);

    m_dialogButtonSizer = new wxStdDialogButtonSizer;

    m_buttonSizerParent->Add(m_dialogButtonSizer, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemDialog1, wxSize(3, -1)).x);
    wxButton* itemButton10 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetDefault();
    itemButton10->SetHelpText(_("Confirms your changes."));
    if (wxRichTextEditorDialog::ShowToolTips())
        itemButton10->SetToolTip(_("Confirms your changes."));
    m_dialogButtonSizer->AddButton(itemButton10);

    wxButton* itemButton11 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton11->SetHelpText(_("Cancels your changes."));
    if (wxRichTextEditorDialog::ShowToolTips())
        itemButton11->SetToolTip(_("Cancels your changes."));
    m_dialogButtonSizer->AddButton(itemButton11);

    wxButton* itemButton12 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton12->SetHelpText(_("Shows help on this dialog."));
    if (wxRichTextEditorDialog::ShowToolTips())
        itemButton12->SetToolTip(_("Shows help on this dialog."));
    m_dialogButtonSizer->AddButton(itemButton12);

    m_dialogButtonSizer->Realize();

////@end wxRichTextEditorDialog content construction

    m_msgCtrl->SetLabel(m_msg);
    m_msgCtrl->Wrap(400);

    m_containerCtrl = CreateContainerWindow(this);
    m_containerSizer->Add(m_containerCtrl, 1, wxGROW|wxALL, 5);
    
    m_containerCtrl->GetRichTextCtrl()->SetFocus();

    m_containerCtrl->BeforeSecondaryEditing(m_containerCtrl->GetRichTextCtrl());
}

bool wxRichTextEditorDialog::TransferDataToWindow()
{
    return wxDialog::TransferDataToWindow();
}

// Get a suitable container window
wxRichTextEditorContainerWindow* wxRichTextEditorDialog::CreateContainerWindow(wxWindow* parent)
{
    if (GetDialogCustomisation())
        return GetDialogCustomisation()->CreateContainerWindow(this, parent);

    if (GetPrimaryContainer())
    {
        wxRichTextEditorContainerWindow* containerCtrl = GetPrimaryContainer()->CreateSecondaryContainerWindow(this);
        if (containerCtrl->GetToolBar() && !containerCtrl->GetToolBar()->IsShown())
            containerCtrl->GetToolBar()->Show(true);
        containerCtrl->PositionWindows();
        return containerCtrl;
    }
    else
    {
        wxRichTextEditorContainerWindow* containerCtrl = new wxRichTextEditorContainerWindow(GetImageCache(), parent, wxID_ANY, wxDefaultPosition, wxSize(400, 300));
        
        containerCtrl->SetContainerExtraStyle(containerCtrl->GetContainerExtraStyle() & ~wxEDITOR_EXTRA_STYLE_RULE_UNDER_TOOLBAR_ALWAYS);
        containerCtrl->SetFullSize(true);
        
        wxRichTextCtrlEx* richTextCtrl = CreateRichTextCtrl(containerCtrl);
        
        richTextCtrl->SetDefaultParagraphStyle(wxT("Normal"));
        richTextCtrl->SetStyleSheet(new wxRichTextStyleSheet);
        
        containerCtrl->SetRichTextCtrl(richTextCtrl);
        containerCtrl->SetContentWindow(richTextCtrl);
        //containerCtrl->AddDropTarget();
        
        if (GetToolBarInfo())
        {
            int toolbarStyle = wxNO_BORDER|wxTB_FLAT|wxTB_NODIVIDER|wxTB_NOALIGN;

#if BESTCUSTOMISABLETOOLBAR_ISAUI
            toolbarStyle = wxAUI_TB_HORZ_LAYOUT;
#endif

            wxBestCustomisableToolBar* toolBar = new wxBestCustomisableToolBar(containerCtrl, wxID_ANY, wxPoint(0, 0), wxDefaultSize, toolbarStyle );
            
            //wxString name(wxT("General Purpose Text Editor"));
            //toolBar->SetCustomisationName(name);
            
            toolBar->SetToolBitmapSize(GetToolBarInfo()->DetermineToolBitmapSize(wxSize(16,16), toolBar));
            containerCtrl->CreateStandardToolBar(GetToolBarInfo(), toolBar);
        }
        containerCtrl->PositionWindows();
        return containerCtrl;
    }
}

// Create a suitable rich text control
wxRichTextCtrlEx* wxRichTextEditorDialog::CreateRichTextCtrl(wxWindow* parent)
{
    if (GetDialogCustomisation())
        return GetDialogCustomisation()->CreateRichTextCtrl(this, parent);

    wxRichTextCtrlEx* richTextCtrl = new wxRichTextCtrlEx( parent, wxID_ANY, wxEmptyString, wxDefaultPosition, wxSize(150,90), wxTE_MULTILINE|wxTE_RICH|wxTE_PROCESS_TAB|wxWANTS_CHARS|wxVSCROLL);
    return richTextCtrl;
}

// Copy the rich text buffer to the control
bool wxRichTextEditorDialog::SetRichText(const wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet)
{
    return GetRichTextContainer()->SetRichText(buffer, sheet);
}

// Get the rich text from the control.
bool wxRichTextEditorDialog::GetRichText(wxRichTextBuffer& buffer)
{
    return GetRichTextContainer()->GetRichText(buffer);
}    

void wxRichTextEditorDialog::SetDialogCustomisation(wxRichTextEditorDialogCustomisation* c)
{
    if (m_dialogCustomisation)
        delete m_dialogCustomisation;
    m_dialogCustomisation = c;
}

/*
 * Should we show tooltips?
 */

bool wxRichTextEditorDialog::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextEditorDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextEditorDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextEditorDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextEditorDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextEditorDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextEditorDialog icon retrieval
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wxRichTextEditorDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCustomization())
        GetCustomization()->ShowHelp(sm_helpId, this);
}

/*
 * wxEVT_UPDATE_UI event handler for wxID_HELP
 */

void wxRichTextEditorDialog::OnHelpUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCustomization() != NULL && sm_helpId != -1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxRichTextEditorDialog::OnOkClick( wxCommandEvent& WXUNUSED(event) )
{
    if (!TransferDataFromWindow())
        return;

    m_containerCtrl->BeforeSecondaryEditing(m_containerCtrl->GetRichTextCtrl());

    EndModal(wxID_OK);
}
