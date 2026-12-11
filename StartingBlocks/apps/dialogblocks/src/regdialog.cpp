/////////////////////////////////////////////////////////////////////////////
// Name:        regdialog.cpp
// Purpose:     Implements registration dialog
// Author:      Julian Smart
// Modified by:
// Created:     2002-10-09
// RCS-ID:      $Id: regdialog.cpp,v 1.9 2008/01/11 15:08:28 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/file.h"
#include "wx/valgen.h"
#include "wx/html/htmlwin.h"

#include "guide/pmsplitwin.h"
#include "guide/pmutils.h"
#include "guide/pmproject.h"
#include "guide/valconfig.h"

#include "dialogblocks.h"
#include "regdialog.h"
#include "wbutils.h"
#include "symbols.h"

// The specialised HTML window
class wbRegistrationDialogHtmlWindow: public wxHtmlWindow
{
public:
    wbRegistrationDialogHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style);

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);
};

/*
 * Registration dialog
 */

IMPLEMENT_CLASS(wbRegistrationDialog, wxDialog)

BEGIN_EVENT_TABLE(wbRegistrationDialog, wxDialog)
    EVT_BUTTON(wxID_OK, wbRegistrationDialog::OnOK)
    EVT_BUTTON(wxID_CANCEL, wbRegistrationDialog::OnCancel)
    EVT_BUTTON(wxID_HELP, wbRegistrationDialog::OnHelp)
    EVT_BUTTON(wbID_REG_WEBSITE, wbRegistrationDialog::OnWebSite)
END_EVENT_TABLE()

wbRegistrationDialog::wbRegistrationDialog(wxWindow* parent, const wxString& caption)
{
    SetExtraStyle(wxDIALOG_EX_CONTEXTHELP);

    Create(parent, -1, caption, wxPoint(0, 0), wxDefaultSize);

    CreateControls();

    Centre(wxBOTH);
}

void wbRegistrationDialog::CreateControls()
{
    UIUtilities::SetStandardWindowVariant(this);

    wxConfigBase* c = pmGetProjectManager().GetConfig();
    wxWindow* parent = this;

    int htmlHeight = 290;
    if (wbHasSmallScreen())
        htmlHeight = 180;

#ifdef __WXMSW__
    long borderStyle = wxBORDER_THEME;
#else
    long borderStyle = wxSUNKEN_BORDER;
#endif

    wbRegistrationDialogHtmlWindow* htmlWindow = new wbRegistrationDialogHtmlWindow(parent, -1,
        wxDefaultPosition, wxSize(500, htmlHeight),
        borderStyle);

    wxString htmlText;
    if (wxGetApp().GetAppResources().LoadTextResource(htmlText, wxT("register.htm")))
    {
    }
    if (htmlText.IsEmpty())
    {
        htmlText.Printf(wxT("<html><head><title>Warning</title></head><body><P>Sorry, could not find resource for Register dialog<P></body></html>"));
    }

    // Customize the HTML
    wxString verString;
    verString.Printf(wxT("%.2f"), dbVERSION_NUMBER);
    htmlText.Replace(wxT("$VERSION$"), verString);
    htmlText.Replace(wxT("$DATE$"), wxT(__DATE__));

    wxString currentEdition;
    wxEdition* edition = wxGetApp().GetShareware().GetEdition(wxGetApp().GetShareware().GetRegistrationLevel());
    if (edition)
    {
        currentEdition << wxT("<br><b>") << wxT("Current edition: ") << edition->GetName() << wxT("</b>\n");
    }
    htmlText.Replace(wxT("$CURRENTEDITION$"), currentEdition);

    wxString bodyString = wbGetSystemColoursBodyTag();
    htmlText.Replace(wxT("<body>"), bodyString);

    htmlText.Replace(wxT("<img src=\"dialogblocks.bin"), wxString(wxT("<img src=\"")) + wxFileSystem::FileNameToURL(wxGetApp().GetAppResources().GetAppResourcesFilename()));

    // TODO: maybe do it as an edition/feature table?? Editions along the top, features down.
    // May have to use a key to fit labels, or use abbreviation in edition definitions.
    // Also allow one to specify visible/not visible editions when describing, so
    // miss out effectively identical editions. Hm, may cause confusion to leave them out.

    wxString features(wxGetApp().GetShareware().GetHtmlFeaturesByEdition());

    wxString details;

    details << features;
    details << wxT("<hr>");

    htmlText.Replace(wxT("$EDITIONS$"), details);

    htmlWindow -> SetPage(htmlText);

    wxBoxSizer *topSizer = new wxBoxSizer( wxVERTICAL );
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxWindow *item1 = htmlWindow;
    wxASSERT( item1 );
    item0->Add( item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxStaticText *item2 = new wxStaticText( parent, wxID_STATIC, _("&Name:"), wxDefaultPosition, wxDefaultSize, 0 );
    item0->Add( item2, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item3 = new wxTextCtrl( parent, wbID_REG_USERNAME, wxT(""), wxDefaultPosition, wxSize(80,-1), 0 );
    item0->Add( item3, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxStaticText *item4 = new wxStaticText( parent, wxID_STATIC, _("&Registration key (including dashes):"), wxDefaultPosition, wxDefaultSize, 0 );
    item0->Add( item4, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxTextCtrl *item5 = new wxTextCtrl( parent, wbID_REG_KEY, wxT(""), wxDefaultPosition, wxSize(80,-1), 0 );
    item0->Add( item5, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxStaticText *tipText = new wxStaticText( parent, wxID_STATIC, 
        _("Tip: copy the key from your confirmation email with Ctrl-C, and\npaste into the registration box with Ctrl-V"),
        wxDefaultPosition, wxDefaultSize, 0 );
    item0->Add( tipText, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxBoxSizer *item6 = new wxBoxSizer( wxHORIZONTAL );

#ifdef __WXMAC__
    wxButton *item9 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item6->Add( item9, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM|wxRIGHT, 5 );

    item6->Add( 10, 10, 1, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item11 = new wxButton( parent, wbID_REG_WEBSITE, _("&Web site"), wxDefaultPosition, wxDefaultSize, 0 );
    item6->Add( item11, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item8 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item6->Add( item8, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item7 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item6->Add( item7, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

#else
    item6->Add( 10, 10, 1, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item7 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item6->Add( item7, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item8 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item6->Add( item8, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item9 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item6->Add( item9, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item11 = new wxButton( parent, wbID_REG_WEBSITE, _("&Web site"), wxDefaultPosition, wxDefaultSize, 0 );
    item6->Add( item11, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    heAddContextHelpButton(parent, item6, wxALIGN_CENTRE|wxBOTTOM|wxTOP|wxLEFT);
#endif

    item0->Add( item6, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxRIGHT, 5 );

    topSizer->Add( item0, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    FindWindow(wbID_REG_USERNAME)->SetFocus();
    ((wxButton*) FindWindow(wxID_OK))->SetDefault();

    // Add validators
    FindWindow( wbID_REG_USERNAME )->SetValidator(
        wxConfigValidator(wxT("General/UserName"), wxVAL_STRING, c));
    FindWindow( wbID_REG_KEY )->SetValidator(
        wxConfigValidator(wxT("General/RegistrationKey"), wxVAL_STRING, c));

    // Set help text
    FindWindow( wxID_OK )->SetHelpText(_("Confirms the details you entered."));
    FindWindow( wxID_CANCEL )->SetHelpText(_("Closes the dialog without trying to register DialogBlocks."));
    FindWindow( wxID_HELP )->SetHelpText(_("Shows detailed help for this dialog.")); 
    FindWindow( wbID_REG_USERNAME )->SetHelpText(_("Enter your username as it appears on the confirmation email."));
    FindWindow( wbID_REG_KEY )->SetHelpText(_("Enter your registration key as it appears on the confirmation email."));
    htmlWindow->SetHelpText(_("Displays information about registration."));
    FindWindow( wbID_REG_WEBSITE )->SetHelpText(_("Goes to the DialogBlocks web site."));

    bool useToolTips = FALSE;
    pmGetProjectManager().GetConfigValue(_T("General/UseToolTips"), useToolTips);
    if (useToolTips)
    {
        FindWindow( wxID_OK )->SetToolTip(_("Confirms the details you entered."));
        FindWindow( wxID_CANCEL )->SetToolTip(_("Closes the dialog without trying to register DialogBlocks."));
        FindWindow( wxID_HELP )->SetToolTip(_("Shows detailed help for this dialog.")); 
        FindWindow( wbID_REG_USERNAME )->SetToolTip(_("Enter your username as it appears on the confirmation email."));
        FindWindow( wbID_REG_KEY )->SetToolTip(wxT("Enter your registration key as it appears on the confirmation email."));
        htmlWindow->SetToolTip(_("Displays information about registration."));
        FindWindow( wbID_REG_WEBSITE )->SetToolTip(_("Goes to the DialogBlocks web site."));
    }

    parent->SetAutoLayout( TRUE );
    parent->SetSizer( topSizer );
    topSizer->Fit( parent );
}

void wbRegistrationDialog::OnOK(wxCommandEvent& event)
{
    TransferDataFromWindow();

    wxString userName;
    wxString regKey;

    bool success = false;

    pmGetProjectManager().GetConfigValue(_T("General/UserName"), userName);
    pmGetProjectManager().GetConfigValue(_T("General/RegistrationKey"), regKey);

#if 1
    if (wxGetApp().GetShareware().Register(userName, regKey))
    {
        success = true;
    }
#else
    if (wxGetApp().GetShareware().Register(wbREG_STRING, userName, regKey) ||
        wxGetApp().GetShareware().Register(wbREG_STRING_BUNDLE, userName, regKey))
    {
        wxGetApp().GetShareware().SetRegistrationLevel(wbREGISTRATION_STANDARD);
        success = true;
    }
    else if (wxGetApp().GetShareware().Register(wbREG_STRING_PERSONAL, userName, regKey))
    {
        wxGetApp().GetShareware().SetRegistrationLevel(wbREGISTRATION_PERSONAL);
        success = true;
    }
#endif
    
    if (!success)
    {
        wxGetApp().GetShareware().SetRegistrationLevel(wbEDITION_DEMO);
        wxString msg = _("Sorry, invalid registration key. The key should be of the form:\n\nEA0927CF-E8CF149B-416363EE\n\n(three groups of 8 characters).\nPlease also check that your specified user name is the same\nas the one under which you purchased DialogBlocks.\n\nTry again?");
        if (wxYES == wxMessageBox(msg, _("Registration problem"), wxYES_NO|wxICON_QUESTION, this))
        {
            return;
        }
    }
    else
    {
        wxMessageBox(_("Congratulations! You have successfully registered DialogBlocks.\nWe do hope you enjoy using it."), _("Successful Registration"), wxICON_INFORMATION|wxOK, this);
        pmGetProjectManager().GetConfig()->Flush();
    }

    EndModal(wxID_OK);
}

void wbRegistrationDialog::OnCancel(wxCommandEvent& event)
{
    EndModal(wxID_CANCEL);
}

void wbRegistrationDialog::OnHelp(wxCommandEvent& event)
{
    wxString helpTopic(wxTRANSLATE("Registration dialog"));
    wxGetApp().ShowHelp(helpTopic, this);
}

void wbRegistrationDialog::OnWebSite(wxCommandEvent& event)
{
    heViewHTMLFile(wbSYMBOL_WEBSITE);
}

/*
 * wbRegistrationDialogHtmlWindow
 */

wbRegistrationDialogHtmlWindow::wbRegistrationDialogHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style):
      wxHtmlWindow(parent, id, pos, size, style)
{
    SetBorders(5);
#if wxCHECK_VERSION(2,5,3) && defined(__WXGTK20__)
    int fontSize = 11;

    SetStandardFonts(fontSize);
#endif
}

void wbRegistrationDialogHtmlWindow::OnLinkClicked(const wxHtmlLinkInfo& info)
{
    wxString url = info.GetHref();

    wxString filename = url.BeforeFirst(wxT('#'));

    heViewHTMLFile(filename);
}
