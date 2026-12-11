/////////////////////////////////////////////////////////////////////////////
// Name:        propgridextra.h
// Purpose:     Property grid extra code
// Author:      Julian Smart
// Modified by:
// Created:     2007-03-16
// RCS-ID:      $Id: propgridextra.h,v 1.1 2008/01/14 13:43:32 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_PROPGRIDEXTRA_H_
#define _WB_PROPGRIDEXTRA_H_

#include "wx/propgrid/propgrid.h"
#include "wx/propgrid/editors.h"

#if !wxCHECK_VERSION(2,9,0)
#include "wx/propgrid/propdev.h"
#endif

// JACS
#if wxCHECK_VERSION(2,9,0)
WX_PG_DECLARE_EDITOR_WITH_DECL(ComboBoxAndButton,WXDLLIMPEXP_PROPGRID)
#else
WX_PG_DECLARE_EDITOR_WITH_DECL(ComboBoxAndButton,WXDLLIMPEXP_PG)
#endif

// JACS

#if wxCHECK_VERSION(2,9,0)
class WXDLLIMPEXP_PROPGRID wxPGComboBoxAndButtonEditor : public wxPGComboBoxEditor
#else
class WXDLLIMPEXP_PG wxPGComboBoxAndButtonEditor : public wxPGComboBoxEditor
#endif
{
#if wxCHECK_VERSION(2,9,0)
    DECLARE_DYNAMIC_CLASS(wxPGComboBoxAndButtonEditor)
#else
    WX_PG_DECLARE_EDITOR_CLASS(wxPGComboBoxAndButtonEditor)
#endif
public:
    wxPGComboBoxAndButtonEditor() {}
    virtual ~wxPGComboBoxAndButtonEditor();

#if wxCHECK_VERSION(2,9,0)
    virtual wxPGWindowList CreateControls(wxPropertyGrid* propgrid,
        wxPGProperty* property,
        const wxPoint& pos,
        const wxSize& size) const;
    virtual wxString GetName() const;
#else
    wxPG_DECLARE_CREATECONTROLS  // Macro is used for conviency due to different signature with wxPython
#endif
};

/// Initialise new features, if not already initialised
void wbPropertyGridExtrasInit();

#endif
  // _WB_PROPGRIDEXTRA_H_

