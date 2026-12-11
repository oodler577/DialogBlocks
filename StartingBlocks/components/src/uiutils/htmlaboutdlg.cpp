/////////////////////////////////////////////////////////////////////////////
// Name:        htnkaboutdlg.cpp
// Purpose:     Generic HTML About dialog
// Author:      Julian Smart
// Modified by:
// Created:     2002-10-07
// RCS-ID:      $Id: htmlaboutdlg.cpp,v 1.4 2007/11/15 06:53:28 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/html/htmlwin.h"
#include "wx/datetime.h"
#include "wx/file.h"
#include "wx/fs_mem.h"
#include "wx/mimetype.h"
#include "uiutils/uiutils.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#include "uiutils/htmlaboutdlg.h"

// The specialised HTML window
class wxAboutDialogHtmlWindow: public wxHtmlWindow
{
public:
    wxAboutDialogHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style);

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);
};

//----------------------------------------------------------------------------
// wxHtmlAboutDialog
//----------------------------------------------------------------------------

IMPLEMENT_CLASS(wxHtmlAboutDialog, wxDialog)

BEGIN_EVENT_TABLE(wxHtmlAboutDialog, wxDialog)
END_EVENT_TABLE()

bool wxHtmlAboutDialog::Create( const wxString& htmlText,  const wxString &title,
        wxWindow *parent, const wxSize& htmlSize, wxWindowID id,
        const wxPoint &position, const wxSize& size, long style )
{
    UIUtilities::SetStandardWindowVariant(this);

    wxDialog::Create( parent, id, title, position, size, style );

    m_htmlText = htmlText;
    m_htmlSize = htmlSize;

    AddControls(this);

    Centre(wxBOTH);

    return true;
}

void wxHtmlAboutDialog::Init()
{
    m_htmlWindow = NULL;
}

bool wxHtmlAboutDialog::AddControls(wxWindow* parent)
{
    // Note: in later versions of wxWin this will be fixed so wxRAISED_BORDER
    // does the right thing. Meanwhile, this is a workaround.
    long htmlStyle = 0;
#if wxCHECK_VERSION(2,9,0)
    htmlStyle = wxBORDER_THEME;
#else
#ifdef __WXMSW__
    htmlStyle = GetThemedBorderStyle();
#else
    htmlStyle = wxBORDER_SUNKEN;
#endif
#endif

    htmlStyle |= wxHW_SCROLLBAR_NEVER;

    //// Start of sizer-based control creation

    wxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxAboutDialogHtmlWindow* html = new wxAboutDialogHtmlWindow(this, -1, wxDefaultPosition, m_htmlSize, htmlStyle);
    // html -> SetBorders(0);
    html -> SetPage(m_htmlText);
    
    m_htmlWindow = html;

    wxSize actualSize = wxSize(html->GetInternalRepresentation()->GetWidth(), html->GetInternalRepresentation()->GetHeight());
    actualSize.x += 10;
    actualSize.y += 10;
#ifdef __WXGTK20__
    // Why necessary?
    // actualSize.y += 15;
#endif

    html->SetSize(actualSize);
    html->SetInitialSize(actualSize);

    wxWindow *item1 = html;

    item0->Add( item1, 0, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item2 = new wxButton( parent, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    item2->SetDefault();
    item2->SetFocus();

    item0->Add( item2, 0, wxALIGN_RIGHT|wxALL, 5 );

    parent->SetAutoLayout( TRUE );
    parent->SetSizer( item0 );
    parent->Layout();
    item0->Fit( parent );
    item0->SetSizeHints( parent );
    return TRUE;
}

// Override for better viewing capability
bool wxHtmlAboutDialog::ViewHTMLFile(const wxString& url)
{
    wxFileType *ft = wxTheMimeTypesManager->GetFileTypeFromExtension(wxT("html"));
    if ( !ft )
    {
        wxLogError(_("Impossible to determine the file type for extension html. Please edit your MIME types."));
        return false;
    }

    wxString cmd;
    bool ok = ft->GetOpenCommand(&cmd,
                                 wxFileType::MessageParameters(url, _T("")));
    delete ft;

    if (!ok)
    {
        // TODO: some kind of configuration dialog here.
        wxMessageBox(_("Could not determine the command for running the browser."),
           _("Browsing problem"), wxOK|wxICON_EXCLAMATION);
        return false;
    }

    if (cmd.Find(wxT("http://")) != -1)
        cmd.Replace(wxT("file://"), wxT(""));

    ok = (wxExecute(cmd, FALSE) != 0);

    return ok;
}

/*
 * wxAboutDialogHtmlWindow
 */

wxAboutDialogHtmlWindow::wxAboutDialogHtmlWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style):
      wxHtmlWindow(parent, id, pos, size, style)
{
    SetBorders(5);
#if wxCHECK_VERSION(2,5,3) && defined(__WXGTK20__)
    int fontSize = 11;

    SetStandardFonts(fontSize);
#endif
}

void wxAboutDialogHtmlWindow::OnLinkClicked(const wxHtmlLinkInfo& info)
{
    wxString url = info.GetHref();

    if (url.Find(wxT("http:")) != wxNOT_FOUND || url.Find(wxT("https:")) != wxNOT_FOUND || 
        url.Find(wxT("ftp:")) != wxNOT_FOUND || url.Find(wxT("mailto:")) != wxNOT_FOUND ||
        url.Find(wxT("file:")) != wxNOT_FOUND)
    {
        wxString filename = url.BeforeFirst(wxT('#'));

        ((wxHtmlAboutDialog*) GetParent())->ViewHTMLFile(filename);
    }
    else
        wxHtmlWindow::OnLinkClicked(info);
}
