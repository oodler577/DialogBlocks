/////////////////////////////////////////////////////////////////////////////
// Name:        pxsettings.cpp
// Purpose:     UI framework project settings classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-11-19
// RCS-ID:      $Id: pxsettings.cpp,v 1.20 2008/01/11 15:08:32 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/display.h"
#include "wx/splitter.h"
#include "wx/html/htmlwin.h"
#include "wx/tokenzr.h"

#include "pixie/pxprojman.h"
#include "pixie/pxsettings.h"
#include "pixie/pxutils.h"
#include "pixie/pxmodule.h"

// Allow for caption size on wxWidgets < 2.9
#if defined(__WXGTK__) && !wxCHECK_VERSION(2,9,0)
#define wxEXTRA_DIALOG_HEIGHT 30
#else
#define wxEXTRA_DIALOG_HEIGHT 0
#endif

IMPLEMENT_CLASS(pxSettingsTreeCtrl, wxTreeCtrl)

BEGIN_EVENT_TABLE(pxSettingsTreeCtrl, wxTreeCtrl)
END_EVENT_TABLE()

pxSettingsTreeCtrl::pxSettingsTreeCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
	long style):
  wxTreeCtrl(parent, id, pos, size, style)
{
    SetHelpText(_("Click on an item to show a settings page."));
}

pxSettingsTreeCtrl::~pxSettingsTreeCtrl()
{
}

IMPLEMENT_CLASS(pxSettingsPage, wxScrolledWindow)
IMPLEMENT_CLASS(pxHtmlSettingsPage, pxSettingsPage)

BEGIN_EVENT_TABLE(pxHtmlSettingsPage, pxSettingsPage)
    EVT_SIZE(pxHtmlSettingsPage::OnSize)
END_EVENT_TABLE()

void pxHtmlSettingsPage::OnSize(wxSizeEvent& event)
{
    if (m_htmlWindow)
        m_htmlWindow->SetSize(0, 0, GetClientSize().x, GetClientSize().y);
}

IMPLEMENT_CLASS(pxSettingsContainerWindow, wxWindow)

BEGIN_EVENT_TABLE(pxSettingsContainerWindow, wxWindow)
    EVT_SIZE(pxSettingsContainerWindow::OnSize)
END_EVENT_TABLE()

void pxSettingsContainerWindow::OnSize(wxSizeEvent& event)
{
    // pxSettingsDialog* dialog = wxDynamicCast(GetParent()->GetParent(), pxSettingsDialog);
    pxSettingsDialog* dialog = wxDynamicCast(GetParent(), pxSettingsDialog);
    if (dialog && dialog->GetCurrentPage())
    {
        dialog->GetCurrentPage()->SetSize(0, 0, GetClientSize().x, GetClientSize().y);
    }
}

wxSize pxSettingsContainerWindow::DoGetBestSize() const
{
    wxSize size(100, 100);

    wxWindowListNode* node = GetChildren().GetFirst();
    while (node)
    {
        wxWindow* child = wxDynamicCast(node->GetData(), pxSettingsPage);
        if (child)
        {
            wxSize childSize = child->GetBestSize();
            if (childSize.x > size.x)
                size.x = childSize.x;
            if (childSize.y > size.y)
                size.y = childSize.y;
        }
        node = node->GetNext();
    }

    return size;
}

IMPLEMENT_CLASS(pxSettingsDialog, wxDialog)

BEGIN_EVENT_TABLE(pxSettingsDialog, wxDialog)
    EVT_BUTTON(wxID_OK, pxSettingsDialog::OnOK)
    EVT_BUTTON(wxID_CANCEL, pxSettingsDialog::OnCancel)
    EVT_BUTTON(wxID_HELP, pxSettingsDialog::OnHelp)
    EVT_TREE_SEL_CHANGED(pxID_WINDOW_SETTINGS_TREE, pxSettingsDialog::OnSelChanged)
    EVT_TREE_ITEM_EXPANDED(pxID_WINDOW_SETTINGS_TREE, pxSettingsDialog::OnItemExpandCollapse)
    EVT_TREE_ITEM_COLLAPSED(pxID_WINDOW_SETTINGS_TREE, pxSettingsDialog::OnItemExpandCollapse)
END_EVENT_TABLE()

wxString pxSettingsDialog::sm_initialPath = wxT("/");


pxSettingsDialog::pxSettingsDialog(wxWindow *parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style)
{
    m_splitterWindow = NULL;
    m_treeCtrl = NULL;
    m_htmlWindow = NULL;
    m_pageContainerWindow = NULL;
    m_currentPage = NULL;
    m_htmlPage = NULL;
    m_bControlsInited = FALSE;  // Prevent OnSelChanged() to he executed before we're ready.

    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP|wxWS_EX_VALIDATE_RECURSIVELY);

    Create(parent, id, title, pos, size, style|wxTAB_TRAVERSAL);

    CreateControls();
    m_bControlsInited = TRUE;

    ShowPath(GetInitialPath());
    
    Centre(wxBOTH);
}

pxSettingsDialog::~pxSettingsDialog()
{
}

/// Create the controls.
bool pxSettingsDialog::CreateControls()
{
    wxWindow* parent = this;

#if 0
    m_splitterWindow = new wxSplitterWindow(parent, pxID_WINDOW_SETTINGS_SPLITTER,
        wxDefaultPosition, wxSize(150, 250),
//        wxSP_3DSASH|wxSP_3DBORDER|wxTAB_TRAVERSAL
        wxSP_3DSASH|wxTAB_TRAVERSAL
#if 0 // wxCHECK_VERSION(2,5,2)
        |wxSP_NO_XP_THEME
#endif
        );
    m_splitterWindow->SetMinimumPaneSize(50);
#endif

    wxBorder treeBorder = wxSUNKEN_BORDER;
#ifdef __WXMSW__
    treeBorder = wxBORDER_THEME;
#endif

    m_treeCtrl = new pxSettingsTreeCtrl(parent, /* m_splitterWindow, */ pxID_WINDOW_SETTINGS_TREE,
        wxDefaultPosition, wxDefaultSize,
#ifdef __WXGTK20__
        wxTR_HAS_BUTTONS|wxTR_NO_LINES|
#else
        wxTR_HAS_BUTTONS|wxTR_LINES_AT_ROOT|
#endif
        treeBorder);

    m_pageContainerWindow = new pxSettingsContainerWindow(this, /* m_splitterWindow, */
        pxID_WINDOW_SETTINGS_CONTAINER, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL);

    int splitPosition = HiDPI::Scale(170, this);
#ifdef __UNIX__
    splitPosition += 20;
#endif
    
    // m_splitterWindow->SplitVertically(m_treeCtrl, m_pageContainerWindow, splitPosition);

    m_htmlPage = new pxHtmlSettingsPage(m_pageContainerWindow);
//    m_htmlPage->Show(FALSE);

    m_htmlWindow = new wxHtmlWindow(m_htmlPage, -1, wxDefaultPosition, wxSize(HiDPI::Scale(100, this), -1));
    m_htmlPage->SetHtmlWindow(m_htmlWindow);

#if wxCHECK_VERSION(2,5,3) && defined(__WXGTK20__)
    int fontSize = 11;

    m_htmlWindow->SetStandardFonts(fontSize);
#endif

/// BEGIN GENERATED CODE

    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    // Add a horizontal box sizer containing tree + page container, instead of a splitter
    wxBoxSizer* horizSizer = new wxBoxSizer( wxHORIZONTAL );
    horizSizer->Add( m_treeCtrl, 0, wxGROW|wxRIGHT, 5);
    horizSizer->Add( m_pageContainerWindow, 1, wxGROW, 5);

    item1->Add(horizSizer, 1, wxGROW, 0);

#if 0
    wxWindow *item3 = parent->FindWindow( pxID_WINDOW_SETTINGS_SPLITTER );
    wxASSERT( item3 );
    item1->Add( item3, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
#endif

    wxBoxSizer *item13 = new wxBoxSizer( wxHORIZONTAL );

    int spacing = HiDPI::Scale(5, this);

#ifdef __WXMAC__
//    pxAddContextHelpButton(parent, item13, wxALIGN_CENTRE|wxBOTTOM|wxTOP|wxRIGHT);

    wxButton *item16 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item16, 0, wxALIGN_CENTRE|wxALL, spacing /* + pxPLATFORM_EXTRA_SPACE */);

    item13->Add( 0, 0, 1, wxALIGN_CENTRE|wxALL, spacing );

    wxButton *item15 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item15, 0, wxALIGN_CENTRE|wxALL, spacing /* + pxPLATFORM_EXTRA_SPACE */);

    wxButton *item14 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item14, 0, wxALIGN_CENTRE|wxALL, spacing /* + pxPLATFORM_EXTRA_SPACE */ );
    item13->Add(spacing, spacing, 0, wxALL, 0);
#else
    item13->Add( 0, 0, 1, wxALIGN_CENTRE|wxALL, spacing );

    wxButton *item14 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item14, 0, wxALIGN_CENTRE|wxALL, spacing + pxPLATFORM_EXTRA_SPACE );

    wxButton *item15 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item15, 0, wxALIGN_CENTRE|wxALL, spacing + pxPLATFORM_EXTRA_SPACE);

    wxButton *item16 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item16, 0, wxALIGN_CENTRE|wxALL, spacing + pxPLATFORM_EXTRA_SPACE);

    pxAddContextHelpButton(parent, item13, wxALIGN_CENTRE|wxBOTTOM|wxTOP|wxRIGHT);

#endif
    item1->Add( item13, 0, wxGROW|wxALIGN_CENTER_VERTICAL, spacing );

    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, spacing );
/// END GENERATED CODE

    /// Set help text
    FindWindow(wxID_OK)->SetHelpText(_("Confirms the choices you made in this dialog."));
    FindWindow(wxID_CANCEL)->SetHelpText(_("Cancels the operation."));
    FindWindow(wxID_HELP)->SetHelpText(_("Shows online help for this dialog."));

    if (0)
    {
        FindWindow(wxID_OK)->SetToolTip(_("Confirms the choices you made in this dialog."));
        FindWindow(wxID_CANCEL)->SetToolTip(_("Cancels the operation."));
        FindWindow(wxID_HELP)->SetToolTip(_("Shows online help for this dialog."));
    }

	// Crashes in Win98 here only if pxHTMLSettingsPage is hidden above...
    ((wxButton*) FindWindow(wxID_OK))->SetDefault();

	// ...so hide it here instead.
	m_htmlPage->Show(FALSE);

    this->SetAutoLayout( TRUE );
    this->SetSizer( item0 );

    InitPages();

    m_treeCtrl->ExpandAll();
    m_treeCtrl->SetInitialSize(wxSize(GetBestTreeSize().x, HiDPI::Scale(50, this)));

    // Resize the container according to the pages within it.
    // Fit() calls DoGetBestSize for this window, which is
    // implemented to look at all pages.
    // m_pageContainerWindow->Fit();

#if 0
    // Now resize the splitter window to take the container
    // window into account.    
    // Sash position is not set to the right size at this point
    int extraW = splitPosition + /* m_splitterWindow->GetSashPosition() */ + 2*m_splitterWindow->GetBorderSize() + m_splitterWindow->GetSashSize();
    int extraH = 2*m_splitterWindow->GetBorderSize();
    wxSize newSize(m_pageContainerWindow->GetSize().x + extraW, m_pageContainerWindow->GetSize().y + extraH);
    m_splitterWindow->SetClientSize(newSize);

    // TESTING
    // item1->SetItemMinSize(m_splitterWindow, m_splitterWindow->GetSize().x, m_splitterWindow->GetSize().y);
#endif

    item0->Fit( this );

    wxSize windowSize, displaySize;
    if (MustScroll(windowSize, displaySize) != 0)
    {
        FitWithScrolling();
    }
    else
        item0->SetSizeHints( this );

#if 0 // wxCHECK_VERSION(2, 5, 2)
    // Reduce flicker by updating the splitter pane sizes before the
    // frame is shown
    wxSizeEvent sizeEvent(GetSize(), GetId());
    ProcessEvent(sizeEvent);

    m_splitterWindow->UpdateSize();
#endif

    return TRUE;
}

/// Find whether scrolling will be necessary for the dialog, returning wxVERTICAL, wxHORIZONTAL or both
int pxSettingsDialog::MustScroll(wxSize& windowSize, wxSize& displaySize)
{
    wxSize minWindowSize = GetSizer()->GetMinSize();
    windowSize = GetSize();
    windowSize = wxSize(wxMax(windowSize.x, minWindowSize.x), wxMax(windowSize.y, minWindowSize.y));
    displaySize = wxDisplay(wxDisplay::GetFromWindow(this)).GetClientArea().GetSize();

    int flags = 0;

    if (windowSize.y >= (displaySize.y - wxEXTRA_DIALOG_HEIGHT))
        flags |= wxVERTICAL;
    if (windowSize.x >= displaySize.x)
        flags |= wxHORIZONTAL;

    return flags;
}

/// Fit the pages
bool pxSettingsDialog::FitWithScrolling()
{
    wxSizer* sizer = GetSizer();
    if (!sizer)
        return false;

    sizer->SetSizeHints(this);

    wxSize windowSize, displaySize;
    int scrollFlags = MustScroll(windowSize, displaySize);
    int scrollBarSize = 20;

    if (scrollFlags)
    {
        int scrollBarExtraX = 0, scrollBarExtraY = 0;
        bool resizeHorizontally = (scrollFlags & wxHORIZONTAL) != 0;
        bool resizeVertically = (scrollFlags & wxVERTICAL) != 0;

        if (m_pageContainerWindow->GetChildren().GetCount() != 0)
        {
            // Allow extra for a scrollbar, assuming we resizing in one direction only.
            if ((resizeVertically && !resizeHorizontally) && (windowSize.x < (displaySize.x - scrollBarSize)))
                scrollBarExtraX = scrollBarSize;
            if ((resizeHorizontally && !resizeVertically) && (windowSize.y < (displaySize.y - scrollBarSize)))
                scrollBarExtraY = scrollBarSize;
        }

        wxWindowList::compatibility_iterator node = m_pageContainerWindow->GetChildren().GetFirst();
        while (node)
        {
            wxWindow *win = node->GetData();
            wxScrolledWindow* scrolledWindow = wxDynamicCast(win, wxScrolledWindow);
            if (scrolledWindow)
            {
                scrolledWindow->SetScrollRate(resizeHorizontally ? 10 : 0, resizeVertically ? 10 : 0);
                
                if (scrolledWindow->GetSizer())
                    scrolledWindow->GetSizer()->Fit(scrolledWindow);
            }
            
            node = node->GetNext();
        }

        wxSize limitTo = windowSize + wxSize(scrollBarExtraX, scrollBarExtraY);
        if (resizeVertically)
            limitTo.y = displaySize.y - wxEXTRA_DIALOG_HEIGHT;
        if (resizeHorizontally)
            limitTo.x = displaySize.x;

        SetMinSize(limitTo);
        SetSize(limitTo);

        SetSizeHints( limitTo.x, limitTo.y, GetMaxWidth(), GetMaxHeight() );
    }

    return true;
}

void pxSettingsDialog::InitPages()
{
    // Initialize the root
    pxSettingsTreeData* data = new pxSettingsTreeData(wxT("/"), NULL);
    data->SetDescription(_("Settings"));
    /* wxTreeItemId rootId = */ m_treeCtrl->AddRoot(_("Settings"), -1, -1,
        data);

    // Ask all the modules to add their pages
    pxModuleList::Node *node;
    for ( node = pxModule::GetModules().GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->AddSettingsPages(this, m_pageContainerWindow);
    }
}

/// Add a panel with the given path.
bool pxSettingsDialog::AddPanel(const wxString& path, pxSettingsPage* panel)
{
    panel->Show(FALSE);

    wxTreeItemId id = m_treeCtrl->GetRootItem();
    if (!id.IsOk())
        return FALSE;

    if (path == wxT("/"))
    {
        pxSettingsTreeData* data = (pxSettingsTreeData*) m_treeCtrl->GetItemData(id);
        if (!data)
        {
            data = new pxSettingsTreeData(path, panel);
            m_treeCtrl->SetItemData(id, data);
        }

        data->SetWindow(panel);
        return TRUE;
    }

    wxStringTokenizer tok(path, wxT("/"));

    while (tok.HasMoreTokens())
    {
        wxString token = tok.GetNextToken();
        wxTreeItemId childId = FindTreeItem(id, token);

        if (!childId.IsOk())
        {
            pxSettingsTreeData* newData = new pxSettingsTreeData(token, NULL);
            childId = m_treeCtrl->AppendItem(id, token, -1, -1, newData);

            if (!tok.HasMoreTokens())
                newData->SetWindow(panel);
        }

        // The child becomes the parent for the next iteration.
        id = childId;        
    }

    return TRUE;
}

/// Just associate a description with the node, without
/// creating an individual window.
bool pxSettingsDialog::AddNodeDescription(const wxString& path, const wxString& htmlDescription)
{
    wxTreeItemId id = m_treeCtrl->GetRootItem();
    if (!id.IsOk())
        return FALSE;

    if (path == wxT("/"))
    {
        pxSettingsTreeData* data = (pxSettingsTreeData*) m_treeCtrl->GetItemData(id);
        if (!data)
        {
            data = new pxSettingsTreeData(path, NULL);
            m_treeCtrl->SetItemData(id, data);
        }

        data->SetDescription(htmlDescription);
        return TRUE;
    }

    wxStringTokenizer tok(path, wxT("/"));

    while (tok.HasMoreTokens())
    {
        wxString token = tok.GetNextToken();
        wxTreeItemId childId = FindTreeItem(id, token);

        if (!childId.IsOk())
        {
            pxSettingsTreeData* newData = new pxSettingsTreeData(token, NULL);
            childId = m_treeCtrl->AppendItem(id, token, -1, -1, newData);

            if (!tok.HasMoreTokens())
                newData->SetDescription(htmlDescription);

            // The child becomes the parent for the next iteration.
            id = childId;
        }
    }

    return TRUE;
}

/// Show the given path.
bool pxSettingsDialog::ShowPath(const wxString& path)
{
    wxTreeItemId id = m_treeCtrl->GetRootItem();
    if (!id.IsOk())
        return FALSE;

    if (path == wxT("/"))
    {
        pxSettingsTreeData* data = (pxSettingsTreeData*) m_treeCtrl->GetItemData(id);
        if (data)
        {
            m_treeCtrl->SelectItem(id);
            m_treeCtrl->Expand(id);
            ShowPage(data);
            return TRUE;
        }
        else
            return FALSE;
    }

    wxStringTokenizer tok(path, wxT("/"));

    while (tok.HasMoreTokens())
    {
        m_treeCtrl->Expand(id);
        wxString token = tok.GetNextToken();
        wxTreeItemId childId = FindTreeItem(id, token);

        if (!childId.IsOk())
            return FALSE;

        if (!tok.HasMoreTokens())
        {
            pxSettingsTreeData* data = (pxSettingsTreeData*) m_treeCtrl->GetItemData(childId);
            if (data)
            {
                //return ShowPage(data);
                m_treeCtrl->SelectItem(childId);
                return TRUE;

            }
            else
                return FALSE;
        }

        // The child becomes the parent for the next iteration.
        id = childId;
    }

    return FALSE;
}

// Helpers

/// Calls TransferDataToWindow for each child panel.
bool pxSettingsDialog::TransferDataToWindow()
{
    wxWindowListNode* node = m_pageContainerWindow->GetChildren().GetFirst();
    while (node)
    {
        wxWindow* child = wxDynamicCast(node->GetData(), pxSettingsPage);
        if (child)
            child->TransferDataToWindow();
        node = node->GetNext();
    }
    
#ifdef __WXMAC__
    // Work around a refresh glitch on Leopard
    Refresh(true);
#endif
    return TRUE;
}

/// Calls TransferDataFromWindow for each child panel.
bool pxSettingsDialog::TransferDataFromWindow()
{
    wxWindowListNode* node = m_pageContainerWindow->GetChildren().GetFirst();
    while (node)
    {
        wxWindow* child = wxDynamicCast(node->GetData(), pxSettingsPage);
        if (child)
        {
            if (!child->TransferDataFromWindow())
                return FALSE;                
        }
        node = node->GetNext();
    }
    return TRUE;
}

/// Closes the dialog.
void pxSettingsDialog::OnCloseWindow(wxCloseEvent& event)
{
    event.Skip();
}

/// OK
void pxSettingsDialog::OnOK(wxCommandEvent& event)
{
    if (Validate() && TransferDataFromWindow())
    {
        // Notify all the setting pages that OK was pressed
        // and all data was successfully transferred
        wxWindowListNode* node = m_pageContainerWindow->GetChildren().GetFirst();
        while (node)
        {
            pxSettingsPage* child = wxDynamicCast(node->GetData(), pxSettingsPage);
            
            if (child)
                child->OnSettingsOK(this);

            node = node->GetNext();
        }
        
        // Exit the dialog.
        EndModal(wxID_OK);
    }
}

/// Cancel
void pxSettingsDialog::OnCancel(wxCommandEvent& event)
{
    EndModal(wxID_CANCEL);
}

/// Help
void pxSettingsDialog::OnHelp(wxCommandEvent& event)
{
    wxTreeItemId itemId = m_treeCtrl->GetSelection();
    if (itemId.IsOk())
    {
        pxSettingsTreeData* data = (pxSettingsTreeData*) m_treeCtrl->GetItemData(itemId);
        if (data)
        {
            pxGetProjectManager().OnHelp(data->GetName() + wxT(" ") + _("Settings"), this);
        }
    }
}

void pxSettingsDialog::OnSelChanged(wxTreeEvent& event)
{
    if (!m_bControlsInited)
        return;

    wxTreeItemId itemId = event.GetItem();
    if (!itemId.IsOk())
        return;

    pxSettingsTreeData* data = (pxSettingsTreeData*) m_treeCtrl->GetItemData(itemId);
    if (data)
    {
        ShowPage(data);
        sm_initialPath = data->GetName();
    }
}

bool pxSettingsDialog::ShowPage(pxSettingsTreeData* data)
{
    if (!data->GetWindow())
        data->SetWindow(m_htmlPage);
    
    pxSettingsPage* window = data->GetWindow();
    
    if (window == m_htmlPage)
    {
        wxString descr(data->GetDescription());
        if (descr.IsEmpty())
            descr = data->GetName();
        
        m_htmlWindow->SetPage(descr);
    }
    
    if (m_currentPage != window)
    {
        if (m_currentPage)
            m_currentPage->Show(FALSE);
        
        wxSize sz = m_pageContainerWindow->GetClientSize();
        window->SetSize(0, 0, sz.x, sz.y);
        
        window->Show(TRUE);
    }
    
    m_currentPage = window;
    
    return TRUE;
}

/// Finds a tree item matching the given path at
/// this level of the tree.
wxTreeItemId pxSettingsDialog::FindTreeItem(const wxTreeItemId& id, const wxString& name)
{
#if wxCHECK_VERSION(2, 5, 0)
    wxTreeItemIdValue cookie;
#else
    long cookie;
#endif
    wxTreeItemId child = m_treeCtrl->GetFirstChild(id, cookie);
    do
    {
        if (child.IsOk())
        {
            pxSettingsTreeData* data = (pxSettingsTreeData*) m_treeCtrl->GetItemData(child);
            if (data)
            {
                if (data->GetName().CmpNoCase(name) == 0)
                    return child;
            }
        }
        child = m_treeCtrl->GetNextChild(id, cookie);
    }
    while (child.IsOk());

    return wxTreeItemId();
}

/// Find the best size given all items
wxSize pxSettingsDialog::GetBestTreeSize() const
{
    wxSize size(0, 0);

    GetBestTreeSize(m_treeCtrl->GetRootItem(), size);

    // need some minimal size even for empty tree
    if ( !size.x || !size.y )
        size = m_treeCtrl->wxTreeCtrl::GetBestSize();

    // Add a margin to account for borders
    size.x += 20;

    return size;
}

void pxSettingsDialog::GetBestTreeSize(const wxTreeItemId& id, wxSize& size) const
{
    wxRect rect;
    
    if ( m_treeCtrl->GetBoundingRect(id, rect, true) )
    {
        if ( size.x < rect.x + rect.width )
            size.x = rect.x + rect.width;
        if ( size.y < rect.y + rect.height )
            size.y = rect.y + rect.height;
    }

    wxTreeItemIdValue cookie;
    for ( wxTreeItemId item = m_treeCtrl->GetFirstChild(id, cookie);
          item.IsOk();
          item = m_treeCtrl->GetNextChild(id, cookie) )
    {
        GetBestTreeSize(item, size);
    }
}

/// Set the sash position based on the current best size of the tree
void pxSettingsDialog::SetBestSashPosition()
{
    wxSize treeSize = GetBestTreeSize();

    // Allow for a border
    treeSize.x += 4;

    // Getting best tree size doesn't work well on Mac or Unix: debug!
#if defined(__WXMAC__) || defined(__WXGTK__)
    treeSize.x += 80;
#endif

    m_splitterWindow->SetSashPosition(treeSize.x);
}

/// Change the size when items are collapsed or expanded
void pxSettingsDialog::OnItemExpandCollapse(wxTreeEvent& event)
{
    // SetBestSashPosition();
}

