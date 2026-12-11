/////////////////////////////////////////////////////////////////////////////
// Name:        propgridextra.cpp
// Purpose:     Property grid extra code
// Author:      Julian Smart
// Modified by:
// Created:     2007-03-16
// RCS-ID:      $Id: propgridextra.cpp,v 1.1 2008/01/14 13:43:32 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifndef wbUSE_PROPERTYGRID
#define wbUSE_PROPERTYGRID 1
#endif

#if wbUSE_PROPERTYGRID

#include "propertyeditor/propgridextra.h"

#ifdef __WXMAC__
#define wxPG_TEXTCTRL_AND_BUTTON_SPACING        8
#else
#define wxPG_TEXTCTRL_AND_BUTTON_SPACING        2
#endif

// -----------------------------------------------------------------------
// wxPGComboBoxAndButtonEditor - by JACS
// -----------------------------------------------------------------------


// This simpler implement_editor macro doesn't define class body.
#if wxCHECK_VERSION(2,9,0)
WX_PG_IMPLEMENT_INTERNAL_EDITOR_CLASS(ComboBoxAndButton,wxPGComboBoxAndButtonEditor,wxPGComboBoxEditor)
#else
WX_PG_IMPLEMENT_EDITOR_CLASS(ComboBoxAndButton,wxPGComboBoxAndButtonEditor,wxPGComboBoxEditor)
#endif

wxPGWindowList wxPGComboBoxAndButtonEditor::CreateControls( wxPropertyGrid* propGrid,
                                                     wxPGProperty* property,
                                                     const wxPoint& pos,
                                                     const wxSize& sz
                                                     ) const
{
    // Use one two units smaller to match size of the combo's dropbutton.
    // (normally a bigger button is used because it looks better)
    int bt_wid = sz.y;
    bt_wid -= 2;
    wxSize bt_sz(bt_wid,bt_wid);

    // Position of button.
    wxPoint bt_pos(pos.x+sz.x-bt_sz.x,pos.y);

    // JACS
#ifdef __WXMAC__
    bt_pos.y -= 1;
#else
    bt_pos.y += 1;
#endif

    wxWindow* bt = propGrid->GenerateEditorButton( bt_pos, bt_sz );

    // Size of choice.
    wxSize ch_sz(sz.x-bt->GetSize().x,sz.y);

    // JACS
#ifdef __WXMAC__
    ch_sz.x -= wxPG_TEXTCTRL_AND_BUTTON_SPACING;
#endif

    wxPGWindowList windowList = wxPG_EDITOR(ComboBox)->CreateControls(propGrid,property,
                                                         pos,ch_sz);

#ifdef __WXMSW__
    bt->Show();
#endif

    windowList.SetSecondary(bt);
    return windowList;
}

wxPGComboBoxAndButtonEditor::~wxPGComboBoxAndButtonEditor() { }

/// Initialise new features, if not already initialised
void wbPropertyGridExtrasInit()
{
    static bool isInit = false;
    if (!isInit)
    {
        wxPGRegisterEditorClass( ComboBoxAndButton );
        isInit = true;
    }
}

#endif
  // wbUSE_PROPERTYGRID
