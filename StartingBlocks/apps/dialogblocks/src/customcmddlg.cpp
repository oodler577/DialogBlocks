/////////////////////////////////////////////////////////////////////////////
// Name:        customcmddlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/10/05 17:48:08
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "symbols.h"

#if wbUSE_CUSTOM_COMMANDS

#include "customcmddlg.h"

#include "dialogblocks.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbCustomCommandDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbCustomCommandDialog, wxDialog )

/*!
 * wbCustomCommandDialog event table definition
 */

BEGIN_EVENT_TABLE( wbCustomCommandDialog, wxDialog )

    EVT_MENU_RANGE(ID_CUSTOM_COMMAND_KEYWORD_MENU_FIRST, ID_CUSTOM_COMMAND_KEYWORD_MENU_LAST, wbCustomCommandDialog::OnKeywordMenuCommand)

////@begin wbCustomCommandDialog event table entries
    EVT_LISTBOX( ID_CUSTOM_COMMAND_EVENTS, wbCustomCommandDialog::OnCustomCommandEventsSelected )

    EVT_BUTTON( ID_CUSTOM_COMMAND_MENU_COMMAND, wbCustomCommandDialog::OnCustomCommandMenuCommandClick )

    EVT_BUTTON( ID_CUSTOM_COMMAND_MENU_ARGUMENTS, wbCustomCommandDialog::OnCustomCommandMenuArgumentsClick )

    EVT_BUTTON( ID_CUSTOM_COMMAND_MENU_WORKINGDIR, wbCustomCommandDialog::OnCustomCommandMenuWorkingdirClick )

    EVT_BUTTON( wxID_OK, wbCustomCommandDialog::OnOkClick )

    EVT_BUTTON( wxID_HELP, wbCustomCommandDialog::OnHelpClick )

////@end wbCustomCommandDialog event table entries

END_EVENT_TABLE()

/*!
 * wbCustomCommandDialog constructors
 */

wbCustomCommandDialog::wbCustomCommandDialog( )
{
}

wbCustomCommandDialog::wbCustomCommandDialog( wbCustomCommandDefinitions* definitions, wbCustomCommandDefinition* def, bool newDef, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(definitions, def, newDef, parent, id, caption, pos, size, style);
}

wbCustomCommandDialog::~wbCustomCommandDialog( )
{
    delete m_keywordMenu;
}

/*!
 * wbCustomCommandDialog creator
 */

bool wbCustomCommandDialog::Create( wbCustomCommandDefinitions* definitions, wbCustomCommandDefinition* def, bool newDef, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_definitions = definitions;
    m_definition = def;
    m_newDefinition = newDef;
    m_keywordMenu = new wxMenu;
    AddKeywordsToMenu(m_keywordMenu);

////@begin wbCustomCommandDialog member initialisation
////@end wbCustomCommandDialog member initialisation

////@begin wbCustomCommandDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbCustomCommandDialog creation
    return true;
}

/*!
 * Control creation for wbCustomCommandDialog
 */

void wbCustomCommandDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbCustomCommandDialog content construction
    wbCustomCommandDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxFlexGridSizer* itemFlexGridSizer3 = new wxFlexGridSizer(10, 2, 0, 0);
    itemBoxSizer2->Add(itemFlexGridSizer3, 1, wxGROW, 5);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer3->Add(itemBoxSizer4, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText5 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(itemStaticText5, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl6 = new wxTextCtrl( itemDialog1, ID_CUSTOM_COMMAND_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl6->SetHelpText(_("The name of the command definition."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemTextCtrl6->SetToolTip(_("The name of the command definition."));
    itemBoxSizer4->Add(itemTextCtrl6, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl8 = new wxTextCtrl( itemDialog1, ID_CUSTOM_COMMAND_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxSize(260, 80), wxTE_MULTILINE );
    itemTextCtrl8->SetHelpText(_("A short description of this command."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemTextCtrl8->SetToolTip(_("A short description of this command."));
    itemBoxSizer4->Add(itemTextCtrl8, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer3->Add(itemBoxSizer9, 1, wxGROW|wxGROW|wxALL, 5);

    wxStaticText* itemStaticText10 = new wxStaticText( itemDialog1, wxID_STATIC, _("Trigger &events:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemStaticText10, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemCheckListBox11Strings;
    wxCheckListBox* itemCheckListBox11 = new wxCheckListBox( itemDialog1, ID_CUSTOM_COMMAND_EVENTS, wxDefaultPosition, wxSize(260, 100), itemCheckListBox11Strings, wxLB_SINGLE );
    itemCheckListBox11->SetHelpText(_("Check one or more of the available events for this command."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemCheckListBox11->SetToolTip(_("Check one or more of the available events for this command."));
    itemBoxSizer9->Add(itemCheckListBox11, 1, wxGROW|wxALL, 5);

    wbHtmlWindow* itemHtmlWindow12 = new wbHtmlWindow( itemDialog1, ID_CUSTOM_COMMAND_EVENT_DESCRIPTION, wxDefaultPosition, wxSize(200, 55), wxHW_SCROLLBAR_AUTO|wxHSCROLL|wxVSCROLL );
    itemHtmlWindow12->SetHelpText(_("A description of the selected event."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemHtmlWindow12->SetToolTip(_("A description of the selected event."));
    itemBoxSizer9->Add(itemHtmlWindow12, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer3->Add(itemBoxSizer13, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText14 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Command:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer13->Add(itemStaticText14, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer15 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer13->Add(itemBoxSizer15, 0, wxGROW, 5);

    wxTextCtrl* itemTextCtrl16 = new wxTextCtrl( itemDialog1, ID_CUSTOM_COMMAND_COMMAND, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl16->SetHelpText(_("The external command."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemTextCtrl16->SetToolTip(_("The external command."));
    itemBoxSizer15->Add(itemTextCtrl16, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    wxButton* itemButton17 = new wxButton( itemDialog1, ID_CUSTOM_COMMAND_MENU_COMMAND, _(">"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton17->SetHelpText(_("Cick to insert a keyword."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemButton17->SetToolTip(_("Cick to insert a keyword."));
    itemBoxSizer15->Add(itemButton17, 0, wxALIGN_CENTER_VERTICAL|wxLEFT, 5);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer3->Add(itemBoxSizer18, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText19 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Arguments:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer18->Add(itemStaticText19, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer18->Add(itemBoxSizer20, 0, wxGROW, 5);

    wxTextCtrl* itemTextCtrl21 = new wxTextCtrl( itemDialog1, ID_CUSTOM_COMMAND_ARGUMENTS, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl21->SetHelpText(_("The arguments that will be passed to the command."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemTextCtrl21->SetToolTip(_("The arguments that will be passed to the command."));
    itemBoxSizer20->Add(itemTextCtrl21, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    wxButton* itemButton22 = new wxButton( itemDialog1, ID_CUSTOM_COMMAND_MENU_ARGUMENTS, _(">"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton22->SetHelpText(_("Click to insert a keyword."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemButton22->SetToolTip(_("Click to insert a keyword."));
    itemBoxSizer20->Add(itemButton22, 0, wxALIGN_CENTER_VERTICAL|wxLEFT, 5);

    wxBoxSizer* itemBoxSizer23 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer3->Add(itemBoxSizer23, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText24 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Working directory:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer23->Add(itemStaticText24, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer23->Add(itemBoxSizer25, 0, wxGROW, 5);

    wxTextCtrl* itemTextCtrl26 = new wxTextCtrl( itemDialog1, ID_CUSTOM_COMMAND_WORKING_DIR, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl26->SetHelpText(_("The working directory for the command."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemTextCtrl26->SetToolTip(_("The working directory for the command."));
    itemBoxSizer25->Add(itemTextCtrl26, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    wxButton* itemButton27 = new wxButton( itemDialog1, ID_CUSTOM_COMMAND_MENU_WORKINGDIR, _(">"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton27->SetHelpText(_("Click to insert a keyword."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemButton27->SetToolTip(_("Click to insert a keyword."));
    itemBoxSizer25->Add(itemButton27, 0, wxALIGN_CENTER_VERTICAL|wxLEFT, 5);

    wxBoxSizer* itemBoxSizer28 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer3->Add(itemBoxSizer28, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxFlexGridSizer* itemFlexGridSizer29 = new wxFlexGridSizer(2, 2, 0, 0);
    itemBoxSizer28->Add(itemFlexGridSizer29, 0, wxGROW|wxALL, 5);

    wxCheckBox* itemCheckBox30 = new wxCheckBox( itemDialog1, ID_CUSTOM_COMMAND_SYNCHRONOUS, _("&Synchronous"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox30->SetValue(false);
    itemCheckBox30->SetHelpText(_("Check to run the command synchronously, with output shown."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemCheckBox30->SetToolTip(_("Check to run the command synchronously, with output shown."));
    itemFlexGridSizer29->Add(itemCheckBox30, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer31 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer29->Add(itemBoxSizer31, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText32 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Time out after"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer31->Add(itemStaticText32, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    wxSpinCtrl* itemSpinCtrl33 = new wxSpinCtrl( itemDialog1, ID_CUSTOM_COMMAND_TIMEOUT, _T("0"), wxDefaultPosition, wxSize(60, -1), wxSP_ARROW_KEYS, 0, 10000, 0 );
    itemSpinCtrl33->SetHelpText(_("Maximum time before DialogBlocks cancels the command."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemSpinCtrl33->SetToolTip(_("Maximum time before DialogBlocks cancels the command."));
    itemBoxSizer31->Add(itemSpinCtrl33, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText34 = new wxStaticText( itemDialog1, wxID_STATIC, _("seconds"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer31->Add(itemStaticText34, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxCheckBox* itemCheckBox35 = new wxCheckBox( itemDialog1, ID_CUSTOM_COMMAND_IS_GUI, _("&GUI application"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox35->SetValue(false);
    itemCheckBox35->SetHelpText(_("Check if this is a GUI application."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemCheckBox35->SetToolTip(_("Check if this is a GUI application."));
    itemFlexGridSizer29->Add(itemCheckBox35, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxCheckBox* itemCheckBox36 = new wxCheckBox( itemDialog1, ID_CUSTOM_COMMAND_SHOW_OUTPUT_WINDOW, _("Show output &window"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox36->SetValue(false);
    itemCheckBox36->SetHelpText(_("Check if you want the output window to be shown automatically."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemCheckBox36->SetToolTip(_("Check if you want the output window to be shown automatically."));
    itemFlexGridSizer29->Add(itemCheckBox36, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemFlexGridSizer3->AddGrowableRow(0);
    itemFlexGridSizer3->AddGrowableCol(0);
    itemFlexGridSizer3->AddGrowableCol(1);

    wxStaticLine* itemStaticLine37 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer2->Add(itemStaticLine37, 0, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer38 = new wxStdDialogButtonSizer;

    itemBoxSizer2->Add(itemStdDialogButtonSizer38, 0, wxGROW|wxALL, 5);
    wxButton* itemButton39 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton39->SetDefault();
    itemButton39->SetHelpText(_("Confirm changes to the definition."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemButton39->SetToolTip(_("Confirm changes to the definition."));
    itemStdDialogButtonSizer38->AddButton(itemButton39);

    wxButton* itemButton40 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton40->SetHelpText(_("Cancel changes to this definition."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemButton40->SetToolTip(_("Cancel changes to this definition."));
    itemStdDialogButtonSizer38->AddButton(itemButton40);

    wxButton* itemButton41 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton41->SetHelpText(_("Help on this dialog."));
    if (wbCustomCommandDialog::ShowToolTips())
        itemButton41->SetToolTip(_("Help on this dialog."));
    itemStdDialogButtonSizer38->AddButton(itemButton41);

    itemStdDialogButtonSizer38->Realize();

    // Set validators
    itemTextCtrl6->SetValidator( wxGenericValidator(& m_definition->m_name) );
    itemTextCtrl8->SetValidator( wxGenericValidator(& m_definition->m_description) );
    itemTextCtrl16->SetValidator( wxGenericValidator(& m_definition->m_command) );
    itemTextCtrl21->SetValidator( wxGenericValidator(& m_definition->m_arguments) );
    itemTextCtrl26->SetValidator( wxGenericValidator(& m_definition->m_workingDir) );
    itemCheckBox30->SetValidator( wxGenericValidator(& m_definition->m_synchronous) );
    itemSpinCtrl33->SetValidator( wxGenericValidator(& m_definition->m_timeOutSeconds) );
    itemCheckBox35->SetValidator( wxGenericValidator(& m_definition->m_isGUI) );
    itemCheckBox36->SetValidator( wxGenericValidator(& m_definition->m_autoShowOutputWindow) );
////@end wbCustomCommandDialog content construction

    wxHtmlWindow* htmlWindow = (wxHtmlWindow*) FindWindow(ID_CUSTOM_COMMAND_EVENT_DESCRIPTION);
    htmlWindow->SetBorders(5);

#if defined(__WXGTK20__)
    int fontSize = 11;
    htmlWindow->SetStandardFonts(fontSize);
#endif

    FillEventList();
}

/// Fills the event checklistbox
void wbCustomCommandDialog::FillEventList()
{
    wxCheckListBox* eventsListBox = (wxCheckListBox*) FindWindow(ID_CUSTOM_COMMAND_EVENTS);
    eventsListBox->Clear();

    size_t count = wxGetApp().GetCustomCommandEvents().GetCount();
    for (size_t i = 0; i < count; i++)
    {
        wbCustomCommandEvent* event = wxGetApp().GetCustomCommandEvents().GetEvent(i);
        eventsListBox->Append(event->m_name);
        if (m_definition->m_events.Index(event->m_id) != wxNOT_FOUND)
            eventsListBox->Check(i, true);
    }
}

bool wbCustomCommandDialog::TransferDataToWindow()
{
    return wxDialog::TransferDataToWindow();
}

bool wbCustomCommandDialog::TransferDataFromWindow()
{
    wxCheckListBox* eventsListBox = (wxCheckListBox*) FindWindow(ID_CUSTOM_COMMAND_EVENTS);
    m_definition->m_events.Clear();

    size_t count = wxGetApp().GetCustomCommandEvents().GetCount();
    for (size_t i = 0; i < count; i++)
    {
        wbCustomCommandEvent* event = wxGetApp().GetCustomCommandEvents().GetEvent(i);
        if (eventsListBox->IsChecked(i))
            m_definition->m_events.Add(event->m_id);
    }

    return wxDialog::TransferDataFromWindow();
}

/*!
 * Should we show tooltips?
 */

bool wbCustomCommandDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbCustomCommandDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbCustomCommandDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbCustomCommandDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbCustomCommandDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbCustomCommandDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbCustomCommandDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbCustomCommandDialog::OnHelpClick( wxCommandEvent& event )
{
    wxGetApp().ShowHelp(wxTRANSLATE("Custom command definition dialog"), this);
}


/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CUSTOM_COMMAND_EVENTS
 */

void wbCustomCommandDialog::OnCustomCommandEventsSelected( wxCommandEvent& event )
{
    wxHtmlWindow* htmlWindow = (wxHtmlWindow*) FindWindow(ID_CUSTOM_COMMAND_EVENT_DESCRIPTION);

    wbCustomCommandEvent* commandEvent = wxGetApp().GetCustomCommandEvents().GetEvent(event.GetSelection());

    wxString bodyString = wbGetSystemColoursBodyTag();

    wxString html;
    html << wxT("<HTML>") << bodyString << wxT("<FONT SIZE=-1>") << commandEvent->m_description << wxT("</FONT></BODY></HTML>");
    htmlWindow->SetPage(html);
}

#endif
    // wbUSE_CUSTOM_COMMANDS

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_MENU_COMMAND
 */

void wbCustomCommandDialog::OnCustomCommandMenuCommandClick( wxCommandEvent& event )
{
    wxButton* button = wxDynamicCast(event.GetEventObject(), wxButton);
    ShowKeywordMenu(button);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_MENU_WORKINGDIR
 */

void wbCustomCommandDialog::OnCustomCommandMenuWorkingdirClick( wxCommandEvent& event )
{
    wxButton* button = wxDynamicCast(event.GetEventObject(), wxButton);
    ShowKeywordMenu(button);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_COMMAND_MENU_ARGUMENTS
 */

void wbCustomCommandDialog::OnCustomCommandMenuArgumentsClick( wxCommandEvent& event )
{
    wxButton* button = wxDynamicCast(event.GetEventObject(), wxButton);
    ShowKeywordMenu(button);
}

/// Add keywords to popup menu
void wbCustomCommandDialog::AddKeywordsToMenu(wxMenu* menu)
{
    wxArrayString keywords;
    wxGetApp().GetCustomCommandDefinitions().GetSupportedKeywords(keywords);

    size_t i;
    for (i = 0; i < keywords.GetCount(); i ++)
        menu->Append(ID_CUSTOM_COMMAND_KEYWORD_MENU_FIRST + i, keywords[i]);
}

/// Show the keyword menu for the given button
void wbCustomCommandDialog::ShowKeywordMenu(wxButton* button)
{
    m_keywordMenu->SetClientData(button);
    PopupMenu(m_keywordMenu, button->GetPosition() + wxPoint(0, button->GetSize().y));
}

/// Process keyword menu command
void wbCustomCommandDialog::OnKeywordMenuCommand(wxCommandEvent& event)
{
    wxButton* button = wxDynamicCast(m_keywordMenu->GetClientData(), wxButton);

    wxWindowID textCtrlId = 0;
    if (button->GetId() == ID_CUSTOM_COMMAND_MENU_COMMAND)
        textCtrlId = ID_CUSTOM_COMMAND_COMMAND;
    else if (button->GetId() == ID_CUSTOM_COMMAND_MENU_WORKINGDIR)
        textCtrlId = ID_CUSTOM_COMMAND_WORKING_DIR;
    else if (button->GetId() == ID_CUSTOM_COMMAND_MENU_ARGUMENTS)
        textCtrlId = ID_CUSTOM_COMMAND_ARGUMENTS;

    wxTextCtrl* textCtrl = wxDynamicCast(FindWindow(textCtrlId), wxTextCtrl);
    if (textCtrl)
    {
        wxString text = m_keywordMenu->GetLabel(event.GetId());
        textCtrl->WriteText(text);
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbCustomCommandDialog::OnOkClick( wxCommandEvent& event )
{
    if (!TransferDataFromWindow())
        return;
        
    if (m_definition->m_name.IsEmpty())
    {
        wxMessageBox(_("Please type a name for the definition."), _("Custom Command Definition"), wxOK|wxICON_EXCLAMATION, this);
        return;
    }
    
    if (m_definition->m_command.IsEmpty())
    {
        wxMessageBox(_("Please type a command for the definition."), _("Custom Command Definition"), wxOK|wxICON_EXCLAMATION, this);
        return;
    }
    
    if (m_newDefinition && m_definitions->FindDefinition(m_definition->m_name))
    {
        wxMessageBox(_("This name is already in use; please type a different name."), _("Custom Command Definition"), wxOK|wxICON_EXCLAMATION, this);
        return;
    }
    
    if (m_definition->m_events.IsEmpty())
    {
        wxMessageBox(_("Please select at least one event."), _("Custom Command Definition"), wxOK|wxICON_EXCLAMATION, this);
        return;
    }
    
    EndModal(wxID_OK);
}
