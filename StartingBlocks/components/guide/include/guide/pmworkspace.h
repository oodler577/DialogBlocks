/////////////////////////////////////////////////////////////////////////////
// Name:        pmworkspace.h
// Purpose:     Workspace Panel
// Author:      Ray Gilbert
// Modified by:
// Created:     2003-04-27
// RCS-ID:      $Id: pmworkspace.h,v 1.3 2007/06/13 15:36:24 anthemion Exp $
// Copyright:   (c) Ray Gilbert
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_WORKSPACE_H_
#define _PM_WORKSPACE_H_

#include "wx/notebook.h"
#include "guide/pmsymbols.h"

#if pmUSE_AUI
#include "wx/aui/aui.h"
#endif

class wxImageList;
class pmProjectManager;

#if pmUSE_AUI
class pmWorkspace : public wxAuiNotebook
#else
class pmWorkspace : public wxPanel
#endif
{
DECLARE_CLASS(pmWorkspace)
DECLARE_EVENT_TABLE()

public:
  pmWorkspace();
  pmWorkspace(wxWindow* parent, pmProjectManager * projectManager, wxWindowID id, int pmWorkspaceStyle, wxImageList* imageList);

    // set/get the title of a page
  bool SetPageText(int nPage, const wxString& strText);
  wxString GetPageText(int nPage) const;

  void SetProjectTabSizer(wxBoxSizer* sizer) { m_projectTabSizer = sizer; }
  wxBoxSizer* GetProjectTabSizer() const { return m_projectTabSizer; }


#if pmUSE_AUI
  pmWorkspaceNotebook* GetNotebook() { return this; }
#else
  pmWorkspaceNotebook* GetNotebook() const { return m_Notebook; }
#endif

private:
#if !pmUSE_AUI
  pmWorkspaceNotebook* m_Notebook;
  void OnSize(wxSizeEvent& event);
#endif

  wxBoxSizer* m_projectTabSizer;
};

#endif // _PM_WORKSPACE_H_

