/////////////////////////////////////////////////////////////////////////////
// Name:        multihelpsearch.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     16/05/2013 16:46:36
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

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

#include "multihelpsearch.h"

////@begin XPM images

////@end XPM images


/*
 * joMultiHelpCommandDescriptionPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( joMultiHelpCommandDescriptionPanel, wxPanel )


/*
 * joMultiHelpCommandDescriptionPanel event table definition
 */

BEGIN_EVENT_TABLE( joMultiHelpCommandDescriptionPanel, wxPanel )

////@begin joMultiHelpCommandDescriptionPanel event table entries
////@end joMultiHelpCommandDescriptionPanel event table entries

END_EVENT_TABLE()


/*
 * joMultiHelpCommandDescriptionPanel constructors
 */

joMultiHelpCommandDescriptionPanel::joMultiHelpCommandDescriptionPanel()
{
    Init();
}

joMultiHelpCommandDescriptionPanel::joMultiHelpCommandDescriptionPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*
 * joMultiHelpCommandDescriptionPanel creator
 */

bool joMultiHelpCommandDescriptionPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin joMultiHelpCommandDescriptionPanel creation
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end joMultiHelpCommandDescriptionPanel creation
    return true;
}


/*
 * joMultiHelpCommandDescriptionPanel destructor
 */

joMultiHelpCommandDescriptionPanel::~joMultiHelpCommandDescriptionPanel()
{
////@begin joMultiHelpCommandDescriptionPanel destruction
////@end joMultiHelpCommandDescriptionPanel destruction
}


/*
 * Member initialisation
 */

void joMultiHelpCommandDescriptionPanel::Init()
{
////@begin joMultiHelpCommandDescriptionPanel member initialisation
////@end joMultiHelpCommandDescriptionPanel member initialisation
}


/*
 * Control creation for joMultiHelpCommandDescriptionPanel
 */

void joMultiHelpCommandDescriptionPanel::CreateControls()
{    
////@begin joMultiHelpCommandDescriptionPanel content construction
    joMultiHelpCommandDescriptionPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

////@end joMultiHelpCommandDescriptionPanel content construction
}


/*
 * Should we show tooltips?
 */

bool joMultiHelpCommandDescriptionPanel::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap joMultiHelpCommandDescriptionPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin joMultiHelpCommandDescriptionPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end joMultiHelpCommandDescriptionPanel bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon joMultiHelpCommandDescriptionPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin joMultiHelpCommandDescriptionPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end joMultiHelpCommandDescriptionPanel icon retrieval
}
