/////////////////////////////////////////////////////////////////////////////
// Name:        pxworkspace.h
// Purpose:     Workspace Panel
// Author:      Ray Gilbert
// Modified by:
// Created:     2003-04-27
// RCS-ID:      $Id: pxworkspace.h,v 1.3 2007/06/13 15:36:24 anthemion Exp $
// Copyright:   (c) Ray Gilbert
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_WORKSPACE_H_
#define _PM_WORKSPACE_H_

#include "wx/notebook.h"
#include "pixie/pxsymbols.h"

#if pxUSE_AUI
#include "wx/aui/aui.h"
#endif

class wxImageList;
class pxProjectManager;

#if pxUSE_AUI
class pxWorkspace : public wxAuiNotebook
#else
class pxWorkspace : public wxPanel
#endif
{
DECLARE_CLASS(pxWorkspace)
DECLARE_EVENT_TABLE()

public:
  pxWorkspace();
  pxWorkspace(wxWindow* parent, pxProjectManager * projectManager, wxWindowID id, int pxWorkspaceStyle, wxImageList* imageList);

    // set/get the title of a page
  bool SetPageText(int nPage, const wxString& strText);
  wxString GetPageText(int nPage) const;

  void SetProjectTabSizer(wxBoxSizer* sizer) { m_projectTabSizer = sizer; }
  wxBoxSizer* GetProjectTabSizer() const { return m_projectTabSizer; }

  // Get the named image list
  //wxNamedImageList& GetNamedImageList() { return m_namedImageList; }


#if pxUSE_AUI
  pxWorkspaceNotebook* GetNotebook() { return this; }
#else
  pxWorkspaceNotebook* GetNotebook() const { return m_Notebook; }
#endif

private:
#if !pxUSE_AUI
  pxWorkspaceNotebook* m_Notebook;
  void OnSize(wxSizeEvent& event);
#endif

  wxBoxSizer* m_projectTabSizer;
  //wxNamedImageList m_namedImageList;
};

#endif // _PM_WORKSPACE_H_

