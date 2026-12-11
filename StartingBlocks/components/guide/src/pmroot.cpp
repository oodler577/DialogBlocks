/////////////////////////////////////////////////////////////////////////////
// Name:        pmroot.cpp
// Purpose:     UI framework top-level node
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmroot.cpp,v 1.4 2007/12/02 16:42:52 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/notebook.h"

#include "guide/pmprojman.h"
#include "guide/pmroot.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmwelcome.h"

/*
 * pmRootDocument
 */

#if 1
IMPLEMENT_DYNAMIC_CLASS(pmRootDocument, pmHTMLFolderDocument)
#else
IMPLEMENT_DYNAMIC_CLASS(pmRootDocument, pmDocument)
#endif

pmRootDocument::pmRootDocument():
#if 1
	pmHTMLFolderDocument(_T("Root"))
#else
	pmNodeDocument(_T("Root"))
#endif
{
    wxString projectsName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_PROJECTS);
    wxASSERT(!projectsName.IsEmpty());
    //wxLogDebug(wxT("String Length: %d"), (int) projectsName.Length());
    //wxLogDebug(wxT("First char: %c"), (wxChar) projectsName[0u]);

    projectsName[0] = wxToupper(projectsName[0]);
    
    SetName(projectsName);
    SetIconName(_T("toplevel"));
    SetTransient(TRUE);
}

pmRootDocument::~pmRootDocument()
{
}

// Creates a suitable view object for this document.
pmView* pmRootDocument::CreateViewObject() const
{
    return new pmRootView;
}

bool pmRootDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    return TRUE;
}

/*
 * pmProjectRootNode
 */

IMPLEMENT_DYNAMIC_CLASS(pmProjectRootNode, pmRootDocument)

pmProjectRootNode::pmProjectRootNode():
	pmRootDocument()
{
    SetIconName(_T("project"));
    SetTypeName(_T("root-document"));

    SetLocked(true);
}

pmProjectRootNode::~pmProjectRootNode()
{
}

// Creates a suitable view object for this document.
pmView* pmProjectRootNode::CreateViewObject() const
{
    return new pmRootView;
}

bool pmProjectRootNode::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    return TRUE;
}

/*
 * pmDataDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pmDataDocument, pmDocument)

pmDataDocument::pmDataDocument(const wxString& name):
	pmDocument(name)
{
    SetTypeName(_T("data-document"));
}

pmDataDocument::~pmDataDocument()
{
}


/*
 * pmRootView represents a simple text note
 */

#if 1
IMPLEMENT_DYNAMIC_CLASS(pmRootView, pmHTMLFolderView)
#else
IMPLEMENT_DYNAMIC_CLASS(pmRootView, pmView)
#endif

pmRootView::pmRootView():
#if 1
  pmHTMLFolderView()
#else
  pmView(_T("Root"))
#endif
{
}

pmRootView::~pmRootView()
{
}

#if 0

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pmRootView::Activate()
{
    m_window->Show(TRUE);
    return TRUE ;
}

// Deactivate the view
bool pmRootView::Deactivate(bool hideWindows)
{
    if (hideWindows)
        m_window->Show(FALSE);
    return TRUE;
}

// Create the necessary windows for this view
bool pmRootView::CreateWindows(pmContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for pmRootView"));

    // Bit of a fudge, but saves us redefining pmRootView to
    // give it a border
    wxWindow* p = container;
#if 0
    bool useBorder = FALSE;
    while (p && !p->IsTopLevel())
    {
        if (p->IsKindOf(CLASSINFO(wxNotebook)))
            useBorder = TRUE;
        p = p->GetParent();
    }
//    bool useBorder = container->GetParent()->IsKindOf(CLASSINFO(wxNotebook));
#endif
    long style = pmGetControlBorderStyle();

    m_window = new pmWelcomeWindow(container, pmID_WELCOME_WINDOW, wxDefaultPosition, wxSize(100, 100), style);
    if (pmGetProjectManager().GetLogoBitmap().Ok())
        ((pmWelcomeWindow*) m_window)->SetBitmap(pmGetProjectManager().GetLogoBitmap());

    return TRUE;
}

// Destroy the windows for this view
bool pmRootView::DestroyWindows(pmContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();

    m_window = (wxWindow*) NULL;

    return TRUE;
}
#endif


