/////////////////////////////////////////////////////////////////////////////
// Name:        furtherfindoptionsdialog.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     28/01/2021 10:55:55
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#include "furtherfindoptionsdialog.h"

////@begin XPM images

////@end XPM images


/*
 * joFurtherFindOptionsDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( joFurtherFindOptionsDialog, wxDialog )


/*
 * joFurtherFindOptionsDialog event table definition
 */

BEGIN_EVENT_TABLE( joFurtherFindOptionsDialog, wxDialog )

////@begin joFurtherFindOptionsDialog event table entries
////@end joFurtherFindOptionsDialog event table entries

END_EVENT_TABLE()


/*
 * joFurtherFindOptionsDialog constructors
 */

joFurtherFindOptionsDialog::joFurtherFindOptionsDialog()
{
    Init();
}

joFurtherFindOptionsDialog::joFurtherFindOptionsDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * joFurtherFindOptionsDialog creator
 */

bool joFurtherFindOptionsDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin joFurtherFindOptionsDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end joFurtherFindOptionsDialog creation
    return true;
}


/*
 * joFurtherFindOptionsDialog destructor
 */

joFurtherFindOptionsDialog::~joFurtherFindOptionsDialog()
{
////@begin joFurtherFindOptionsDialog destruction
////@end joFurtherFindOptionsDialog destruction
}


/*
 * Member initialisation
 */

void joFurtherFindOptionsDialog::Init()
{
////@begin joFurtherFindOptionsDialog member initialisation
////@end joFurtherFindOptionsDialog member initialisation
}


/*
 * Control creation for joFurtherFindOptionsDialog
 */

void joFurtherFindOptionsDialog::CreateControls()
{    
////@begin joFurtherFindOptionsDialog content construction
    joFurtherFindOptionsDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

////@end joFurtherFindOptionsDialog content construction
}


/*
 * Should we show tooltips?
 */

bool joFurtherFindOptionsDialog::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap joFurtherFindOptionsDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin joFurtherFindOptionsDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end joFurtherFindOptionsDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon joFurtherFindOptionsDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin joFurtherFindOptionsDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end joFurtherFindOptionsDialog icon retrieval
}
