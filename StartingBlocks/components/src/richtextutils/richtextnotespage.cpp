/////////////////////////////////////////////////////////////////////////////
// Name:        richtextnotespage.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/4/2016 11:10:46 AM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "wx/richtext/richtextbuffer.h"
#include "richtextutils/richtextnotespage.h"
#include "wx/richtext/richtextformatdlg.h"

////@begin XPM images
////@end XPM images

void wxRichTextNotesHelper::GetNotesFromObject(const wxRichTextObject* obj)
{
    GetNotesFromObject(obj->GetProperties());
}

void wxRichTextNotesHelper::GetNotesFromObject(const wxRichTextProperties& properties)
{
    m_notes = properties.GetPropertyString(wxT("Notes"));
}
    
void wxRichTextNotesHelper::SetNotesInObject(wxRichTextObject* obj)
{
    SetNotesInObject(obj->GetProperties());
}

void wxRichTextNotesHelper::SetNotesInObject(wxRichTextProperties& properties)
{
    if (m_notes.IsEmpty() && (properties.Find(wxT("Notes")) != wxNOT_FOUND))
        properties.Remove(wxT("Notes"));
    else
        properties.SetProperty(wxT("Notes"), m_notes);
}

bool wxRichTextNotesHelper::IsChanged(wxRichTextObject* obj) const
{
    return IsChanged(obj->GetProperties());
}

bool wxRichTextNotesHelper::IsChanged(wxRichTextProperties& properties) const
{
    return m_notes != properties.GetPropertyString(wxT("Notes"));
}

void wxRichTextNotesHelper::GetNotesFromDialog()
{
    wxRichTextNotesPage* page = GetPage();
    if (page)
        m_notes = page->GetNotes();
}

void wxRichTextNotesHelper::SetNotesInDialog()
{
    wxRichTextNotesPage* page = GetPage();
    if (page)
        page->SetNotes(m_notes);
}

wxRichTextNotesPage* wxRichTextNotesHelper::GetPage() const
{
    if (!m_dialog)
        return NULL;
        
    wxRichTextNotesPage* page = wxDynamicCast(m_dialog->FindPage(CLASSINFO(wxRichTextNotesPage)), wxRichTextNotesPage);
    return page;
}

/*
 * wxRichTextNotesPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextNotesPage, wxRichTextDialogPage )

IMPLEMENT_HELP_PROVISION(wxRichTextNotesPage)

/*
 * wxRichTextNotesPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextNotesPage, wxRichTextDialogPage )

////@begin wxRichTextNotesPage event table entries
////@end wxRichTextNotesPage event table entries

END_EVENT_TABLE()


/*
 * wxRichTextNotesPage constructors
 */

wxRichTextNotesPage::wxRichTextNotesPage()
{
    Init();
}

wxRichTextNotesPage::wxRichTextNotesPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*
 * wxRichTextNotesPage creator
 */

bool wxRichTextNotesPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////!@begin wxRichTextNotesPage creation
    wxRichTextDialogPage::Create( parent, id, pos, size, style );

    CreateControls();
    //Centre();
////!@end wxRichTextNotesPage creation
    return true;
}


/*
 * wxRichTextNotesPage destructor
 */

wxRichTextNotesPage::~wxRichTextNotesPage()
{
////@begin wxRichTextNotesPage destruction
////@end wxRichTextNotesPage destruction
}


/*
 * Member initialisation
 */

void wxRichTextNotesPage::Init()
{
////@begin wxRichTextNotesPage member initialisation
    m_innerSizer = NULL;
    m_staticTOCHeader = NULL;
    m_notesCtrl = NULL;
////@end wxRichTextNotesPage member initialisation
}


/*
 * Control creation for wxRichTextNotesPage
 */

void wxRichTextNotesPage::CreateControls()
{    
////@begin wxRichTextNotesPage content construction
    wxRichTextNotesPage* itemRichTextDialogPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemRichTextDialogPage1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_staticTOCHeader = new wxBoxSizer(wxHORIZONTAL);
    m_innerSizer->Add(m_staticTOCHeader, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Notes"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText5->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_staticTOCHeader->Add(itemStaticText5, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine6 = new wxStaticLine( itemRichTextDialogPage1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_staticTOCHeader->Add(itemStaticLine6, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_notesCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_RICHTEXTNOTESPAGE_NOTES, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE|wxTE_RICH|wxTE_NOHIDESEL );
    m_innerSizer->Add(m_notesCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    // Set validators
    m_notesCtrl->SetValidator( wxGenericValidator(& m_notes) );
////@end wxRichTextNotesPage content construction
}

/*
 * Should we show tooltips?
 */

bool wxRichTextNotesPage::ShowToolTips()
{
    return wxRichTextFormattingDialog::ShowToolTips();
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextNotesPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextNotesPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextNotesPage bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextNotesPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextNotesPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextNotesPage icon retrieval
}
