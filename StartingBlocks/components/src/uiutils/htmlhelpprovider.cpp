/////////////////////////////////////////////////////////////////////////////
// Name:        htmlhelpprovider.cpp
// Purpose:     HTML help provider
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-26
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/tooltip.h"
#include "wx/tipwin.h"
#include "wx/display.h"

#include "uiutils/htmlhelpprovider.h"
#include "uiutils/htmltipwindow.h"
#include "uiutils/uiutils.h"

#define USE_HTMLTIPWINDOWFORPROVIDER 1

#if USE_HTMLTIPWINDOWFORPROVIDER

class wxHtmlContextHelpToolTip: public wxHtmlToolTip
{
    DECLARE_CLASS(wxHtmlContextHelpToolTip)
public:
    wxHtmlContextHelpToolTip(wxHtmlHelpProvider* provider, wxWindow* window);
    ~wxHtmlContextHelpToolTip();

    virtual wxHtmlWindow* CreateHtmlWindow();

    wxHtmlHelpProvider* m_provider;
};

#else

/*!
 * wxHtmlContextHelpDialog class declaration
 */

class wxHtmlContextHelpDialog: public wxDialog
{
    DECLARE_DYNAMIC_CLASS( wxHtmlContextHelpDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxHtmlContextHelpDialog();
    wxHtmlContextHelpDialog( wxHtmlHelpProvider* provider, wxWindow* parent, wxWindowID id = wxID_ANY );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = wxID_ANY );

    /// Destructor
    ~wxHtmlContextHelpDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    void OnActivate(wxActivateEvent& event);
    void OnCloseWindow(wxCloseEvent& event);
    void OnChar(wxKeyEvent& event);

    void OnCancelClick( wxCommandEvent& event );

    /// Set HTML text and resize dialog
    void SetHtmlHelp(const wxString& text, wxWindow* invokedFrom, bool smallTip = false);

    wxWindow* GetWindowInvokedFrom() const { return m_invokedFrom; }

    wxHtmlWindow* m_htmlWindow;
    bool          m_closing;
    wxWindow*     m_invokedFrom;
    wxHtmlHelpProvider* m_provider;
};

#endif

/*!
 * An HTML window for the help dialog
 */

class wxHtmlContextHelpWindow: public wxHtmlWindow
{
    DECLARE_CLASS(wxHtmlContextHelpWindow)
    DECLARE_EVENT_TABLE()
public:
    wxHtmlContextHelpWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style);

    virtual void OnLinkClicked(const wxHtmlLinkInfo& info);
    void OnChar(wxKeyEvent& event);
    void OnMouseUp(wxMouseEvent& event);

protected:
};


wxWindow* wxHtmlHelpProvider::sm_helpWindow = NULL;
wxWindow* wxHtmlHelpProvider::sm_invokedFrom = NULL;

/*!
 * A help provider implementation that shows HTML help if appropriate.
 */

wxHtmlHelpProvider::wxHtmlHelpProvider()
{
}

wxHtmlHelpProvider::~wxHtmlHelpProvider()
{
    CleanUp();
}

/// Clean up dialog
void wxHtmlHelpProvider::CleanUp()
{
    if (sm_helpWindow)
    {
        sm_helpWindow->Destroy();
        sm_helpWindow = NULL;
    }
}


wxString wxHtmlHelpProvider::GetHelp(const wxWindowBase *window)
{
    if (m_helptextAtPoint != wxDefaultPosition)
    {
        wxPoint pt = m_helptextAtPoint;
        m_helptextAtPoint = wxDefaultPosition;
        wxWindow* win = UIUtilities::ChildWindowFromPoint(pt, false /* hidden */);

        while (win)
        {
            wxString help = wxSimpleHelpProvider::GetHelp(win);
            if (!help.IsEmpty())
                return help;

            if (win->IsTopLevel())
                break;
            else
                win = win->GetParent();
        }
    }

    return wxSimpleHelpProvider::GetHelp(window);
}

// This class disables tooltips temporarily to avoid having context help on top of a tooltip,
// which looks horrible.

class wxHtmlToolTipDisabler
{
public:
    wxHtmlToolTipDisabler(wxHtmlHelpProvider* provider)
    {
        m_isEnabled = provider->GetToolTipsEnabled();
        if (m_isEnabled)
        {
            wxToolTip::Enable(false);
        }
    }

    ~wxHtmlToolTipDisabler()
    {
        if (m_isEnabled)
        {
            wxToolTip::Enable(true);
        }
    }

    bool m_isEnabled;
};

bool wxHtmlHelpProvider::ShowHelp(wxWindowBase *window)
{
    wxHtmlToolTipDisabler disabler(this);

    const wxString text = GetHelp(window);
    if (text.Find(wxT("<html")) != wxNOT_FOUND)
    {
#if USE_HTMLTIPWINDOWFORPROVIDER
        wxWindow* parentWindow = (wxWindow*) window;
        if (sm_helpWindow)
        {
            if (parentWindow == sm_helpWindow)
                parentWindow = sm_helpWindow->GetParent();
            else if (parentWindow->GetParent() == sm_helpWindow)
                parentWindow = sm_helpWindow->GetParent()->GetParent();
        }

        if (sm_helpWindow)
        {
            sm_helpWindow->Destroy();
            sm_helpWindow = NULL;
        }

        wxHtmlContextHelpToolTip* tip = new wxHtmlContextHelpToolTip(this, (wxWindow*) parentWindow);

        tip->SetWidth(200);
        tip->SetTip(text);
        tip->SetAutoDestroy(true);
        tip->SetShowDuration(10000);

        sm_helpWindow = tip;

        wxPoint pt = wxGetMousePosition() - wxPoint(50, 50);

        // Make sure the window doesn't go off the bottom or right of the screen
        int displayIdx = wxDisplay::GetFromWindow(tip);

        tip->SetPosition(pt);
        if (displayIdx != wxNOT_FOUND)
        {
            wxDisplay display(displayIdx);
            wxRect clientArea(display.GetClientArea());
            wxRect dialogRect = tip->GetRect();
            wxRect originalDialogRect = dialogRect;
            if (dialogRect.GetBottom() > clientArea.GetBottom())
                dialogRect.SetTop(clientArea.GetBottom() - dialogRect.GetHeight());
            if (dialogRect.GetRight() > clientArea.GetRight())
                dialogRect.SetLeft(clientArea.GetRight() - dialogRect.GetWidth());

            if (originalDialogRect != dialogRect)
            {
                pt = dialogRect.GetPosition();
                tip->SetPosition(pt);
            }
        }

        tip->StartShowing();
#else
        if (!sm_helpWindow)
        {
            sm_helpWindow = new wxHtmlContextHelpDialog(this, NULL);
        }
        sm_helpWindow->SetHtmlHelp(text, (wxWindow*) window);

        wxPoint pt = wxGetMousePosition() - wxPoint(50, 50);

        // Make sure the window doesn't go off the bottom or right of the screen
        int displayIdx = wxDisplay::GetFromWindow(sm_helpWindow);

        sm_helpWindow->SetPosition(pt);
        if (displayIdx != wxNOT_FOUND)
        {
            wxDisplay display(displayIdx);
            wxRect clientArea(display.GetClientArea());
            wxRect dialogRect = sm_helpWindow->GetRect();
            wxRect originalDialogRect = dialogRect;
            if (dialogRect.GetBottom() > clientArea.GetBottom())
                dialogRect.SetTop(clientArea.GetBottom() - dialogRect.GetHeight());
            if (dialogRect.GetRight() > clientArea.GetRight())
                dialogRect.SetLeft(clientArea.GetRight() - dialogRect.GetWidth());

            if (originalDialogRect != dialogRect)
            {
                pt = dialogRect.GetPosition();
                sm_helpWindow->SetPosition(pt);
            }
        }

        sm_helpWindow->Show(true);
#endif

        return true;
    }
    else
    {
        if ( !text.empty() )
        {
            {
#if wxUSE_TIPWINDOW
                static wxTipWindow* s_tipWindow = NULL;

                if ( s_tipWindow )
                {
                    // Prevent s_tipWindow being nulled in OnIdle, thereby removing
                    // the chance for the window to be closed by ShowHelp
                    s_tipWindow->SetTipWindowPtr(NULL);
                    s_tipWindow->Close();
                }

                s_tipWindow = new wxTipWindow((wxWindow *)window, text,
                    150, &s_tipWindow);
#else // !wxUSE_TIPWINDOW
                // we tried wxCHMHelpController but it failed and we don't have
                // wxTipWindow to fall back on, so
                return false;
#endif // wxUSE_TIPWINDOW
            }

            return true;
        }
    }
    return false;
}

/*!
 * An HTML window for the help dialog
 */

IMPLEMENT_CLASS( wxHtmlContextHelpWindow, wxHtmlWindow)

BEGIN_EVENT_TABLE( wxHtmlContextHelpWindow, wxHtmlWindow)
    EVT_CHAR(wxHtmlContextHelpWindow::OnChar)
    // EVT_LEFT_UP(wxHtmlContextHelpWindow::OnMouseUp)
END_EVENT_TABLE()

wxHtmlContextHelpWindow::wxHtmlContextHelpWindow(wxWindow* parent, wxWindowID id,
                 const wxPoint& pos, const wxSize& size, long style):
    wxHtmlWindow(parent, id, pos, size, style)
{
#if defined(__WXGTK20__)
    int fontSize = 11;

    SetStandardFonts(fontSize);
#endif
}

void wxHtmlContextHelpWindow::OnLinkClicked(const wxHtmlLinkInfo& info)
{
#if USE_HTMLTIPWINDOWFORPROVIDER
    wxHtmlContextHelpToolTip* dialog = (wxHtmlContextHelpToolTip*) GetParent();
#else
    wxHtmlContextHelpDialog* dialog = (wxHtmlContextHelpDialog*) GetParent();
#endif

    dialog->m_provider->OnLinkClicked(dialog, info);
}

void wxHtmlContextHelpWindow::OnChar(wxKeyEvent& event)
{
    if (1) // event.GetKeyCode() == WXK_ESCAPE)
    {
#if USE_HTMLTIPWINDOWFORPROVIDER
        wxHtmlToolTip* dialog = (wxHtmlToolTip*) GetParent();
        dialog->Close();
#else
        wxHtmlContextHelpDialog* dialog = (wxHtmlContextHelpDialog*) GetParent();
        dialog->Show(false);
#endif
    }
}

// Problem: immediately closes the dialog since it gets the left-up after clicking.
void wxHtmlContextHelpWindow::OnMouseUp(wxMouseEvent& event)
{
    wxHtmlWindow::OnMouseUp(event);
#if USE_HTMLTIPWINDOWFORPROVIDER
    wxHtmlToolTip* dialog = (wxHtmlToolTip*) GetParent();
    dialog->Close();
#else
    wxHtmlContextHelpDialog* dialog = (wxHtmlContextHelpDialog*) GetParent();
    dialog->Show(false);
#endif
}

#if USE_HTMLTIPWINDOWFORPROVIDER

IMPLEMENT_CLASS(wxHtmlContextHelpToolTip, wxHtmlToolTip)

wxHtmlContextHelpToolTip::wxHtmlContextHelpToolTip(wxHtmlHelpProvider* provider, wxWindow* window)
{
    m_provider = provider;
    SetCallingWindow(window);
    CreateWindow();
    SetHtmlWindow(CreateHtmlWindow());
}

wxHtmlContextHelpToolTip::~wxHtmlContextHelpToolTip()
{
    wxHtmlHelpProvider::sm_helpWindow = NULL;
    if (m_provider)
        m_provider->SetHelpWindow(NULL);
}

wxHtmlWindow* wxHtmlContextHelpToolTip::CreateHtmlWindow()
{
    wxHtmlWindow* htmlWindow = new wxHtmlContextHelpWindow(this, wxID_ANY, wxDefaultPosition, wxSize(GetWidth(), 100), wxHW_SCROLLBAR_NEVER|wxNO_BORDER);
    htmlWindow->SetBorders(4);

    return htmlWindow;
}

#else


/*!
 * wxHtmlContextHelpDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxHtmlContextHelpDialog, wxDialog )


/*!
 * wxHtmlContextHelpDialog event table definition
 */

BEGIN_EVENT_TABLE( wxHtmlContextHelpDialog, wxDialog )
    EVT_BUTTON( wxID_CANCEL, wxHtmlContextHelpDialog::OnCancelClick )
    EVT_ACTIVATE(wxHtmlContextHelpDialog::OnActivate)
    EVT_CLOSE(wxHtmlContextHelpDialog::OnCloseWindow)
    EVT_CHAR(wxHtmlContextHelpDialog::OnChar)
END_EVENT_TABLE()


/*!
 * wxHtmlContextHelpDialog constructors
 */

wxHtmlContextHelpDialog::wxHtmlContextHelpDialog()
{
    Init();
}

wxHtmlContextHelpDialog::wxHtmlContextHelpDialog( wxHtmlHelpProvider* provider, wxWindow* parent, wxWindowID id )
{
    Init();

    m_provider = provider;

    Create(parent, id);
}


/*!
 * wxHtmlContextHelpDialog creator
 */

bool wxHtmlContextHelpDialog::Create( wxWindow* parent, wxWindowID id )
{
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxSTAY_ON_TOP);

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
    return true;
}


/*!
 * wxHtmlContextHelpDialog destructor
 */

wxHtmlContextHelpDialog::~wxHtmlContextHelpDialog()
{
////@begin wcTipDialog destruction
////@end wcTipDialog destruction
}


/*!
 * Member initialisation
 */

void wxHtmlContextHelpDialog::Init()
{
    m_invokedFrom = NULL;
    m_htmlWindow = NULL;
    m_closing = false;
    m_provider = NULL;
}


/*!
 * Control creation for wxHtmlContextHelpDialog
 */

void wxHtmlContextHelpDialog::CreateControls()
{
    wxHtmlContextHelpDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_htmlWindow = new wxHtmlContextHelpWindow( itemDialog1, wxID_ANY, wxDefaultPosition, wxSize(250, 120), wxHW_SCROLLBAR_NEVER|wxBORDER_NONE );
    itemBoxSizer2->Add(m_htmlWindow, 1, wxGROW, 0);

    wxAcceleratorEntry entries[1];

    entries[0].Set(0,   WXK_ESCAPE,             wxID_CANCEL);
    wxAcceleratorTable table(1, entries);
    SetAcceleratorTable(table);

}

/// Set HTML text and resize dialog
void wxHtmlContextHelpDialog::SetHtmlHelp(const wxString& text, wxWindow* invokedFrom, bool smallTip)
{
    wxYield();

    m_invokedFrom = invokedFrom;
    m_htmlWindow->SetPage(text);

    wxSize htmlWindowSize(250, 320);

    if (smallTip)
        htmlWindowSize.x = 100;

    m_htmlWindow->SetSize(htmlWindowSize);

    wxSize actualSize = wxSize(m_htmlWindow->GetInternalRepresentation()->GetWidth(), m_htmlWindow->GetInternalRepresentation()->GetHeight());

    // Why necessary?
    // actualSize.x += 10;
#ifdef __WXMSW__
    actualSize.y += 10;
#else
    actualSize.y += 25;
#endif

    if (actualSize.y > 500)
        actualSize.y = 500;

    m_htmlWindow->SetSize(actualSize);
    m_htmlWindow->SetInitialSize(actualSize);

    //wxSize htmlSz = m_htmlWindow->GetSize();
    //wxLogDebug(wxT("HTML Window size is %d, %d"), htmlSz.x, htmlSz.y);

    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }

    //wxSize sz = GetSize();
    //wxLogDebug(wxT("Dialog size is %d, %d"), sz.x, sz.y);

    m_htmlWindow->SetFocus();

    m_closing = false;
}

void wxHtmlContextHelpDialog::OnActivate(wxActivateEvent& event)
{
    if (!event.GetActive())
    {
        if (!m_closing)
        {
            m_closing = true;
            // EndModal(wxID_CANCEL);
            Show(false);
            // wxLogDebug(wxT("Closing."));
            m_closing = false;
        }
    }
}

void wxHtmlContextHelpDialog::OnCancelClick( wxCommandEvent& event )
{
    Show(false);
}

void wxHtmlContextHelpDialog::OnChar(wxKeyEvent& event)
{
    if (1) // event.GetKeyCode() == WXK_ESCAPE)
    {
        Show(false);
    }
}

void wxHtmlContextHelpDialog::OnCloseWindow(wxCloseEvent& WXUNUSED(event))
{
    wxLogDebug(wxT("OnCloseWindow"));
#if 0
    if (m_closing)
        return;

    if (IsModal())
    {
        m_closing = true;

        EndModal(wxID_CANCEL);
    }
#endif
}

#endif
