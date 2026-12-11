/////////////////////////////////////////////////////////////////////////////
// Name:        pxworkspace.cpp
// Purpose:     Workspace Panel
// Author:      Ray Gilbert
// Modified by:
// Created:     2003-04-27
// RCS-ID:      $Id: pxworkspace.cpp,v 1.5 2007/09/19 15:23:18 anthemion Exp $
// Copyright:   (c) Ray Gilbert
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "pixie/pxprojman.h"
#include "pixie/pxreportctrl.h"
#include "pixie/pxutils.h"
#include "pixie/pxsearch.h"

#include "pixie/pxworkspace.h"

#include "uiutils/uitheme.h"

#ifdef __WXMSW__
#include <commctrl.h>
#endif


#if pxUSE_AUI
IMPLEMENT_CLASS(pxWorkspace, wxAuiNotebook)

BEGIN_EVENT_TABLE(pxWorkspace, wxAuiNotebook)
END_EVENT_TABLE()

#else

IMPLEMENT_CLASS(pxWorkspace, wxPanel)

BEGIN_EVENT_TABLE(pxWorkspace, wxPanel)
	EVT_SIZE(pxWorkspace::OnSize)
END_EVENT_TABLE()
#endif

// Workspace Panel
pxWorkspace::pxWorkspace()
#if pxUSE_AUI
: wxAuiNotebook()
#else
: wxPanel()
#endif
{
    m_projectTabSizer = NULL;
}

pxWorkspace::pxWorkspace(wxWindow* parent, pxProjectManager * projectManager, wxWindowID id, int pxWorkspaceStyle, wxImageList* imageList)
#if !pxUSE_AUI
: wxPanel(parent, id, wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN)
#endif
{
    m_projectTabSizer = NULL;

#if pxUSE_AUI
    if (pxGetProjectManager().GetUITheme() && pxGetProjectManager().GetUITheme()->IsEnabled())
    {
        SetArtProvider(pxGetProjectManager().GetUITheme()->GetAuiTabArt());
    }

    long notebookStyle = (wxAUI_NB_TAB_EXTERNAL_MOVE|wxAUI_NB_DEFAULT_STYLE|wxNO_BORDER) &
                         ~(wxAUI_NB_CLOSE_BUTTON|wxAUI_NB_CLOSE_ON_ACTIVE_TAB|wxAUI_NB_CLOSE_ON_ALL_TABS);

    Create(parent, id, wxDefaultPosition, wxDefaultSize, notebookStyle);

    m_mgr.SetFlags(wxAUI_MGR_DEFAULT|wxAUI_MGR_LIVE_RESIZE);

#ifdef __WXMAC__
    wxFont normalFont(*wxNORMAL_FONT);
    normalFont.SetPointSize(normalFont.GetPointSize() - 2);
    SetFont(normalFont);
#endif

#else
    long notebookStyle = wxCLIP_CHILDREN;
    
    if (pxWorkspaceStyle & pxUI_WORKSPACETABS_LEFT)
        notebookStyle = wxNB_LEFT;
    else if (pxWorkspaceStyle & pxUI_WORKSPACETABS_RIGHT)
        notebookStyle = wxNB_RIGHT;
    else if (pxWorkspaceStyle & pxUI_WORKSPACETABS_BOTTOM)
        notebookStyle = wxNB_BOTTOM;
    
    m_Notebook = new pxWorkspaceNotebook(this, pxID_MAIN_NOTEBOOK, wxDefaultPosition,
        wxDefaultSize, notebookStyle);
    
    // TODO: possibly add support for image list for non-AUI mode.
    // But unlikely to do this. See pxtreectrl.h for how to handle image list.
    //m_Notebook->SetImageList(imageList);
#endif
    
    if (pxWorkspaceStyle & pxUI_PROJECT_TAB)
    {
        // A wrapper panel is required for the page to display
        // correctly under wxGTK.
        pxWrapperPanel* panel = new pxWrapperPanel(GetNotebook(), -1, wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN);

        m_projectTabSizer = new wxBoxSizer(wxVERTICAL);
        panel->SetSizer(m_projectTabSizer);

        wxASSERT_MSG(pxGetProjectManager().GetNavigator() != NULL, wxT("Must call SetNavigator in initialisation."));

        wxWindow* treeCtrl = pxGetProjectManager().GetNavigator()->CreateNavigatorWindow(panel);

        m_projectTabSizer->Add(treeCtrl, 1, wxGROW);
        
        wxString projectsName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_PROJECTS);
        projectsName[0] = wxToupper(projectsName[0]);
#if pxUSE_AUI
        GetNotebook()->AddPage(panel, projectsName, true);
#else
        m_Notebook->AddPage(panel, projectsName, true, projectManager->FindIconIndex(_T("projecttab")));
#endif
    }
    
    if (pxWorkspaceStyle & pxUI_SEARCH_TAB)
    {
        // A wrapper panel is required for the page to display
        // correctly under wxGTK. Well, we need one anyway to add
        // the search text control.
        wxPanel* panel = new wxPanel(GetNotebook(), -1, wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN);
        
        wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );
        
        pxSearchReportCtrl* listCtrl = new pxSearchReportCtrl(panel, pxID_SEARCH_LIST_CTRL, wxDefaultPosition,
            wxDefaultSize, wxLC_REPORT|wxSUNKEN_BORDER);
        wxWindow *item1 = listCtrl;
        item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL, 0 );
        
        wxBoxSizer *item2 = new wxBoxSizer( wxHORIZONTAL );
        
        pxSearchTextCtrl* searchTextCtrl = new pxSearchTextCtrl( panel, pxID_SEARCH_EDIT_CTRL, wxT(""), wxDefaultPosition, wxSize(80,-1));
        searchTextCtrl->SetHelpText(_("Type your search text and then press Enter for a One-Off Search."));
        item2->Add( searchTextCtrl, 1, wxALIGN_CENTRE, 5 );
        
        item0->Add( item2, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5 );
        
        panel->SetAutoLayout( TRUE );
        panel->SetSizer( item0 );
        
        projectManager->SetListCtrl(listCtrl);
        
#if pxUSE_AUI
        GetNotebook()->AddPage(panel, _("Search"), false);
#else
        GetNotebook()->AddPage(panel, _("Search"), false, projectManager->FindIconIndex(_T("searchtab")));
#endif
        
    }
}

#if !pxUSE_AUI
void pxWorkspace::OnSize( wxSizeEvent& WXUNUSED(event) )
{
    m_Notebook->SetSize(GetSize());
}
#endif

bool pxWorkspace::SetPageText(int nPage, const wxString& strText)
{
    return GetNotebook()->SetPageText(nPage, strText);
}

wxString pxWorkspace::GetPageText(int nPage) const
{
#if pxUSE_AUI
    return wxEmptyString;
#else
    return GetNotebook()->GetPageText(nPage);
#endif
}
