/////////////////////////////////////////////////////////////////////////////
// Name:        welcomedlg.cpp
// Purpose:     DialogBlocks Welcome dialog
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-23
// RCS-ID:      $Id: welcomedlg.cpp,v 1.13 2008/01/11 15:08:32 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/wxhtml.h"
#include "wx/datetime.h"
#include "wx/file.h"
#include "wx/fs_mem.h"
#include "wx/valgen.h"
#include "wx/mimetype.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#include "guide/valconfig.h"

#include "wbutils.h"

#include "welcomedlg.h"
#include "symbols.h"
#include "dialogblocks.h"
#include "wbmodule.h"

//----------------------------------------------------------------------------
// wbWelcomeDialog
//----------------------------------------------------------------------------

BEGIN_EVENT_TABLE(wbWelcomeDialog,wxDialog)
    EVT_BUTTON(wxID_CANCEL, wbWelcomeDialog::OnClose)
    EVT_BUTTON(wbID_WELCOME_OPEN, wbWelcomeDialog::OnOpenFile)
    EVT_BUTTON(wbID_WELCOME_LAST, wbWelcomeDialog::OnOpenLastFile)
    EVT_BUTTON(wbID_WELCOME_NEW, wbWelcomeDialog::OnNewFile)
    EVT_BUTTON(wbID_WELCOME_SAMPLE, wbWelcomeDialog::OnOpenSampleFile)
    EVT_BUTTON(wbID_WELCOME_HELP, wbWelcomeDialog::OnBrowseHelp)
    EVT_BUTTON(wbID_WELCOME_TIPS, wbWelcomeDialog::OnTips)
    EVT_BUTTON(wbID_WELCOME_SETUP_WIZARD, wbWelcomeDialog::OnRunSetupWizard)
END_EVENT_TABLE()

wbWelcomeDialog::wbWelcomeDialog( wxWindow *parent, wxWindowID id, const wxString &title,
    const wxPoint &position, const wxSize& size, long style ) :
    wxDialog( parent, id, title, position, size, style )
{
    AddControls(this);

    if (wbHasSmallScreen())
        CentreOnScreen(wxBOTH);
    else
        Centre(wxBOTH);
}

bool wbWelcomeDialog::AddControls(wxWindow* parent)
{
    UIUtilities::SetStandardWindowVariant(this);

    wxConfigBase* c = pmGetProjectManager().GetConfig();

    wxString htmlText;

    wxSetWorkingDirectory(pmGetProjectManager().GetAppDir());
    wxGetApp().GetAppResources().LoadTextResource(htmlText, wxT("welcome.htm"));

    if (htmlText.IsEmpty())
    {
        htmlText.Printf(wxT("<html><head><title>Warning</title></head><body><P>Sorry, could not find resource for Welcome dialog<P></body></html>"));
    }

    // Customize the HTML
    wxString verString;
    verString.Printf(wxT("%.2f"), dbVERSION_NUMBER);
    htmlText.Replace(wxT("$VERSION$"), verString);
    htmlText.Replace(wxT("$DATE$"), wxT(__DATE__));
    wxString registration;
    if (wxGetApp().GetShareware().IsRegistered())
    {
        registration = wxGetApp().GetShareware().GetUserName();
        if (registration.IsEmpty())
            registration = wxEmptyString;
        else
            registration = _("Registered to: ") + registration;
    }
    else
        registration = _("UNREGISTERED");
    htmlText.Replace(wxT("$REGISTRATION$"), registration);

    wxString bodyString = wbGetSystemColoursBodyTag();
    htmlText.Replace(wxT("<body>"), bodyString);

    htmlText.Replace(wxT("<img src=\"dialogblocks.bin"), wxString(wxT("<img src=\"")) + wxFileSystem::FileNameToURL(wxGetApp().GetAppResources().GetAppResourcesFilename()));

#if defined(__WXMAC__)
    wxSize htmlSize(460, 300);
#elif defined(__WXGTK__)
    wxSize htmlSize(460, 300);
#else
    wxSize htmlSize(460, 300);
#endif

#ifdef __WXMSW__
    long borderStyle = wxBORDER_THEME;
#else
    long borderStyle = wxSUNKEN_BORDER;
#endif

    wxHtmlWindow* html = new wbWelcomeHtmlWindow(this, wbID_WELCOME_HTML, wxDefaultPosition, htmlSize, borderStyle);
    html -> SetBorders(5);
    html -> SetPage(htmlText);

    if (!wbHasSmallScreen())
    {
        wxSize actualSize = wxSize(html->GetInternalRepresentation()->GetWidth(), html->GetInternalRepresentation()->GetHeight());
        actualSize.x += 10;
        actualSize.y += 20;

#ifdef __WXGTK20__
        // Why necessary?
        actualSize.y += 10;
#endif
        
        html->SetSize(actualSize);
        html->SetInitialSize(actualSize);
    }

    //// Start of sizer-based control creation

    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxHORIZONTAL );

    wxWindow *item2 = parent->FindWindow( wbID_WELCOME_HTML );
    wxASSERT( item2 );
    item1->Add( item2, 0, wxGROW|wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );

    wxBoxSizer *item3 = new wxBoxSizer( wxVERTICAL );

#if 0
    wxButton *tipItem = new wxButton( parent, wbID_WELCOME_TIPS, _("Show quick &tour"), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( tipItem, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
#endif

    wxButton *item7 = new wxButton( parent, wbID_WELCOME_SAMPLE, _("&Open Sample Project"), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( item7, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxButton *item6 = new wxButton( parent, wbID_WELCOME_NEW, _("Create &New Project..."), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( item6, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxButton *item5 = new wxButton( parent, wbID_WELCOME_LAST, _("Open Last &Project"), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( item5, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxButton *item4 = new wxButton( parent, wbID_WELCOME_OPEN, _("Open &Existing Project..."), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxButton *item8 = new wxButton( parent, wbID_WELCOME_HELP, _("&Browse Online Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( item8, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxButton *setupWizBut = new wxButton( parent, wbID_WELCOME_SETUP_WIZARD, _("Run Setup &Wizard"), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( setupWizBut, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxButton *item9 = new wxButton( parent, wxID_CANCEL, _("&Close Dialog"), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( item9, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item1->Add( item3, 0, wxALIGN_CENTRE|wxLEFT, 5 );

    item0->Add( item1, 0, wxALIGN_CENTRE|wxALL, 5 );

    wxCheckBox *item10 = new wxCheckBox( parent, wbID_WELCOME_SHOW_AGAIN, _("&Show this dialog next time"), wxDefaultPosition, wxDefaultSize, 0 );
    item0->Add( item10, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxBOTTOM, 10 );

    // Add validators
    FindWindow( wbID_WELCOME_SHOW_AGAIN )->SetValidator(
        wxConfigValidator(wxT("General/ShowWelcomeDialog"), wxVAL_BOOL, c));

    // Disable Open Last button if necessary
    if (pmGetProjectManager().GetFileHistory().GetCount() == 0)
        FindWindow(wbID_WELCOME_LAST)->Enable(FALSE);

    parent->SetAutoLayout( TRUE );
    parent->SetSizer( item0 );
    parent->Layout();
    item0->Fit( parent );
    item0->SetSizeHints( parent );
    return TRUE;
}

void wbWelcomeDialog::OnOpenFile(wxCommandEvent& event)
{
    EndModal(wbID_WELCOME_OPEN);
    TransferDataFromWindow();
    wxTheApp->GetTopWindow()->Update();
}

void wbWelcomeDialog::OnOpenLastFile(wxCommandEvent& event)
{
    EndModal(wbID_WELCOME_LAST);
    TransferDataFromWindow();
    wxTheApp->GetTopWindow()->Update();
}

void wbWelcomeDialog::OnOpenSampleFile(wxCommandEvent& event)
{
    EndModal(wbID_WELCOME_SAMPLE);
    TransferDataFromWindow();
    wxTheApp->GetTopWindow()->Update();
}

void wbWelcomeDialog::OnNewFile(wxCommandEvent& event)
{
    EndModal(wbID_WELCOME_NEW);
    TransferDataFromWindow();
    wxTheApp->GetTopWindow()->Update();
}

void wbWelcomeDialog::OnBrowseHelp(wxCommandEvent& event)
{
    wxGetApp().ShowHelp(wxEmptyString, this);
}

void wbWelcomeDialog::OnClose(wxCommandEvent& WXUNUSED(event))
{
    EndModal(wxID_CANCEL);
    TransferDataFromWindow();
    wxTheApp->GetTopWindow()->Update();
}

void wbWelcomeDialog::OnTips(wxCommandEvent& event)
{
    //EndModal(wbID_WELCOME_TIPS);

//    wxGetApp().OpeningTip();
}

void wbWelcomeDialog::OnRunSetupWizard(wxCommandEvent& WXUNUSED(event))
{
    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
    dialogModule->RunSetupWizard(this);
}

/*
 * wbWelcomeHtmlWindow
 */

wbWelcomeHtmlWindow::wbWelcomeHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style):
      wbHtmlWindow(parent, id, pos, size, style)
{
    SetBorders(5);

#if wxCHECK_VERSION(2,5,3) && defined(__WXGTK20__)
    int fontSize = 11;

    SetStandardFonts(fontSize);
#endif
}

static void wxViewHTMLFile(const wxString& url)
{
    heViewHTMLFile(url);
}

void wbWelcomeHtmlWindow::OnLinkClicked(const wxHtmlLinkInfo& info)
{
    wxString url = info.GetHref();

    wxString filename = url.BeforeFirst(wxT('#'));

    wxViewHTMLFile(filename);
}
