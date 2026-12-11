/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementselectionpanel.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     16/02/2007 14:08:55
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
#pragma implementation "wbelementselectionpanel.h"
#endif

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

////@begin includes
////@end includes

#include "wbelementselectionpanel.h"

////@begin XPM images

////@end XPM images

/*!
 * wbElementSelectionPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbElementSelectionPanel, wxPanel )

/*!
 * wbElementSelectionPanel event table definition
 */

BEGIN_EVENT_TABLE( wbElementSelectionPanel, wxPanel )

////@begin wbElementSelectionPanel event table entries
////@end wbElementSelectionPanel event table entries

END_EVENT_TABLE()

/*!
 * wbElementSelectionPanel constructors
 */

wbElementSelectionPanel::wbElementSelectionPanel()
{
    Init();
}

wbElementSelectionPanel::wbElementSelectionPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}

/*!
 * wbElementSelectionPanel creator
 */

bool wbElementSelectionPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbElementSelectionPanel creation
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbElementSelectionPanel creation
    return true;
}

/*!
 * wbElementSelectionPanel destructor
 */

wbElementSelectionPanel::~wbElementSelectionPanel()
{
////@begin wbElementSelectionPanel destruction
////@end wbElementSelectionPanel destruction
}

/*!
 * Member initialisation 
 */

void wbElementSelectionPanel::Init()
{
////@begin wbElementSelectionPanel member initialisation
////@end wbElementSelectionPanel member initialisation
}
/*!
 * Control creation for wbElementSelectionPanel
 */

void wbElementSelectionPanel::CreateControls()
{    
////@begin wbElementSelectionPanel content construction
    wbElementSelectionPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

////@end wbElementSelectionPanel content construction
}

/*!
 * Should we show tooltips?
 */

bool wbElementSelectionPanel::ShowToolTips()
{
    return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap wbElementSelectionPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbElementSelectionPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbElementSelectionPanel bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbElementSelectionPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbElementSelectionPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbElementSelectionPanel icon retrieval
}
