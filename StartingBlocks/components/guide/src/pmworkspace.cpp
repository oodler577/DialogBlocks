/////////////////////////////////////////////////////////////////////////////
// Name:        pmworkspace.cpp
// Purpose:     Workspace Panel
// Author:      Ray Gilbert
// Modified by:
// Created:     2003-04-27
// RCS-ID:      $Id: pmworkspace.cpp,v 1.5 2007/09/19 15:23:18 anthemion Exp $
// Copyright:   (c) Ray Gilbert
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "guide/pmprojman.h"
#include "guide/pmtreectrl.h"
#include "guide/pmreportctrl.h"
#include "guide/pmutils.h"
#include "guide/pmsearch.h"

#include "guide/pmworkspace.h"

#include "uiutils/uitheme.h"

#ifdef __WXMSW__
#include <commctrl.h>
#endif

#if pmUSE_AUI
IMPLEMENT_CLASS(pmWorkspace, wxAuiNotebook)

BEGIN_EVENT_TABLE(pmWorkspace, wxAuiNotebook)
END_EVENT_TABLE()

#else

IMPLEMENT_CLASS(pmWorkspace, wxPanel)

BEGIN_EVENT_TABLE(pmWorkspace, wxPanel)
	EVT_SIZE(pmWorkspace::OnSize)
END_EVENT_TABLE()
#endif

// Workspace Panel
pmWorkspace::pmWorkspace()
#if pmUSE_AUI
: wxAuiNotebook()
#else
: wxPanel()
#endif
{
    m_projectTabSizer = NULL;
}

pmWorkspace::pmWorkspace(wxWindow* parent, pmProjectManager * projectManager, wxWindowID id, int pmWorkspaceStyle, wxImageList* imageList)
#if !pmUSE_AUI
: wxPanel(parent, id, wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN)
#endif
{
    m_projectTabSizer = NULL;

#if pmUSE_AUI
    long notebookStyle = (wxAUI_NB_TAB_EXTERNAL_MOVE|wxAUI_NB_DEFAULT_STYLE|wxNO_BORDER) &
                         ~(wxAUI_NB_CLOSE_BUTTON|wxAUI_NB_CLOSE_ON_ACTIVE_TAB|wxAUI_NB_CLOSE_ON_ALL_TABS);

    Create(parent, id, wxDefaultPosition, wxDefaultSize, notebookStyle);

    m_mgr.SetFlags(wxAUI_MGR_DEFAULT|wxAUI_MGR_LIVE_RESIZE);

    if (pmGetProjectManager().GetUITheme() && pmGetProjectManager().GetUITheme()->IsEnabled())
        SetArtProvider(pmGetProjectManager().GetUITheme()->GetAuiTabArt());

#ifdef __WXMAC__
    wxFont normalFont(*wxNORMAL_FONT);
    normalFont.SetPointSize(normalFont.GetPointSize() - 2);
    SetFont(normalFont);
#endif

#else
    long notebookStyle = wxCLIP_CHILDREN;
    
    if (pmWorkspaceStyle & pmUI_WORKSPACETABS_LEFT)
        notebookStyle = wxNB_LEFT;
    else if (pmWorkspaceStyle & pmUI_WORKSPACETABS_RIGHT)
        notebookStyle = wxNB_RIGHT;
    else if (pmWorkspaceStyle & pmUI_WORKSPACETABS_BOTTOM)
        notebookStyle = wxNB_BOTTOM;
    
    m_Notebook = new pmWorkspaceNotebook(this, pmID_MAIN_NOTEBOOK, wxDefaultPosition,
        wxDefaultSize, notebookStyle);
    
    m_Notebook->SetImageList(imageList);
#endif
    
    if (pmWorkspaceStyle & pmUI_PROJECT_TAB)
    {
        // A wrapper panel is required for the page to display
        // correctly under wxGTK.
        pmWrapperPanel* panel = new pmWrapperPanel(GetNotebook(), -1, wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN);

        m_projectTabSizer = new wxBoxSizer(wxVERTICAL);
        panel->SetSizer(m_projectTabSizer);

        pmTreeCtrl* treeCtrl = new pmTreeCtrl(panel, pmID_WINDOW_PROJECT_TOOLS, wxDefaultPosition,
            wxDefaultSize,
#ifdef __WXGTK20__
            wxTR_HAS_BUTTONS|wxTR_NO_LINES|
#else
            wxTR_HAS_BUTTONS|
#endif
            /* wxTR_HIDE_ROOT| */ wxSUNKEN_BORDER|wxCLIP_CHILDREN);

        m_projectTabSizer->Add(treeCtrl, 1, wxGROW);
        
        // panel->SetChild(treeCtrl);
        
        projectManager->SetTreeCtrl(treeCtrl);
        
        wxString projectsName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_PROJECTS);
        projectsName[0] = wxToupper(projectsName[0]);
#if pmUSE_AUI
        GetNotebook()->AddPage(panel, projectsName, true);
#else
        m_Notebook->AddPage(panel, projectsName, true, projectManager->FindIconIndex(_T("projecttab")));
#endif
    }
    
    if (pmWorkspaceStyle & pmUI_SEARCH_TAB)
    {
        // A wrapper panel is required for the page to display
        // correctly under wxGTK. Well, we need one anyway to add
        // the search text control.
        wxPanel* panel = new wxPanel(GetNotebook(), -1, wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN);
        
        wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );
        
        pmSearchReportCtrl* listCtrl = new pmSearchReportCtrl(panel, pmID_SEARCH_LIST_CTRL, wxDefaultPosition,
            wxDefaultSize, wxLC_REPORT|wxSUNKEN_BORDER);
        wxWindow *item1 = listCtrl;
        item0->Add( item1, 1, wxGROW/*|wxALIGN_CENTER_VERTICAL*/, 0 );
        
        wxBoxSizer *item2 = new wxBoxSizer( wxHORIZONTAL );
        
        pmSearchTextCtrl* searchTextCtrl = new pmSearchTextCtrl( panel, pmID_SEARCH_EDIT_CTRL, wxT(""), wxDefaultPosition, wxSize(80,-1));
        searchTextCtrl->SetHelpText(_("Type your search text and then press Enter for a One-Off Search."));
        item2->Add( searchTextCtrl, 1, wxALIGN_CENTRE, 5 );
        
        item0->Add( item2, 0, wxGROW/*|wxALIGN_CENTER_VERTICAL*/, 5 );
        
        panel->SetAutoLayout( TRUE );
        panel->SetSizer( item0 );
        
        projectManager->SetListCtrl(listCtrl);
        
#if pmUSE_AUI
        GetNotebook()->AddPage(panel, _("Search"), false);
#else
        GetNotebook()->AddPage(panel, _("Search"), false, projectManager->FindIconIndex(_T("searchtab")));
#endif
        
    }
}

#if !pmUSE_AUI
void pmWorkspace::OnSize( wxSizeEvent& WXUNUSED(event) )
{
    m_Notebook->SetSize(GetSize());
}
#endif

bool pmWorkspace::SetPageText(int nPage, const wxString& strText)
{
    return GetNotebook()->SetPageText(nPage, strText);
}

wxString pmWorkspace::GetPageText(int nPage) const
{
#if pmUSE_AUI
    return wxEmptyString;
#else
    return GetNotebook()->GetPageText(nPage);
#endif
}
