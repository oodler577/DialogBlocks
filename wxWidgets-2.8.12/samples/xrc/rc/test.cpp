/////////////////////////////////////////////////////////////////////////////
// Name:        test.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/17/2016 11:33:35 PM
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

#include "test.h"

////@begin XPM images

////@end XPM images


/*
 * ImportedDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( ImportedDialog, wxDialog )


/*
 * ImportedDialog event table definition
 */

BEGIN_EVENT_TABLE( ImportedDialog, wxDialog )

////@begin ImportedDialog event table entries
////@end ImportedDialog event table entries

END_EVENT_TABLE()


/*
 * ImportedDialog constructors
 */

ImportedDialog::ImportedDialog()
{
    Init();
}

ImportedDialog::ImportedDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*
 * ImportedDialog creator
 */

bool ImportedDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin ImportedDialog creation
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end ImportedDialog creation
    return true;
}


/*
 * ImportedDialog destructor
 */

ImportedDialog::~ImportedDialog()
{
////@begin ImportedDialog destruction
////@end ImportedDialog destruction
}


/*
 * Member initialisation
 */

void ImportedDialog::Init()
{
////@begin ImportedDialog member initialisation
////@end ImportedDialog member initialisation
}


/*
 * Control creation for ImportedDialog
 */

void ImportedDialog::CreateControls()
{    
////@begin ImportedDialog content construction
    ImportedDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxTextCtrl* itemTextCtrl3 = new wxTextCtrl( itemDialog1, message_textctrl, _("This is the basic non-derived XRC dialog. It is just an instance of wxDialog, not a instance of a class derived from wxDialog that was given some added functionality.\n\nYou can put whatever controls you want on these non-derived dialogs, but the dialog won't interact with the controls, nor do anything in response to any of their events. It only has the built-in functionality of a wxDialog, and that is it. A non-derived dialog can automatically close itself when you hit either the OK or Cancel button (returning a return code of what button you pressed), and not much else.\n\nThese are useful for an About dialog, or a message dialog popup, but that's about it. For the rest you will almost certainly use a derived dialog (see next example)."), wxDefaultPosition, wxSize(500, 150), wxTE_MULTILINE );
    itemBoxSizer2->Add(itemTextCtrl3, 0, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer4 = new wxStdDialogButtonSizer;

    itemBoxSizer2->Add(itemStdDialogButtonSizer4, 0, wxGROW|wxALL, 5);
    wxButton* itemButton5 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer4->AddButton(itemButton5);

    wxButton* itemButton6 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer4->AddButton(itemButton6);

    itemStdDialogButtonSizer4->Realize();

////@end ImportedDialog content construction
}


/*
 * Should we show tooltips?
 */

bool ImportedDialog::ShowToolTips()
{
    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap ImportedDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin ImportedDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end ImportedDialog bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon ImportedDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin ImportedDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end ImportedDialog icon retrieval
}
