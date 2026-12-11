/////////////////////////////////////////////////////////////////////////////
// Name:        messageboxex.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     12/10/05 18:55:50
// RCS-ID:      
// Copyright:   (c) Julian Smart, Anthemion Software Ltd
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "uiutils/messageboxex.h"
#include "uiutils/uiutils.h"
#include "uiutils/htmlwindowenh.h"
#include "wx/artprov.h"

#if defined(__WXMSW__)
#include "uiutils/bitmaps/exclamation_msw.xpm"
#include "uiutils/bitmaps/question_msw.xpm"
#include "uiutils/bitmaps/info_msw.xpm"
#elif defined(__WXGTK__)
#include "uiutils/bitmaps/exclamation_gtk.xpm"
#include "uiutils/bitmaps/question_gtk.xpm"
#include "uiutils/bitmaps/info_gtk.xpm"
#elif defined(__WXMAC__)
#include "uiutils/bitmaps/exclamation_generic.xpm"
#include "uiutils/bitmaps/question_generic.xpm"
#include "uiutils/bitmaps/info_generic.xpm"
#endif

#if wxCHECK_VERSION(2,9,0)
#define wxADJUST_MINSIZE 0
#endif

/*!
 * wxMessageDialogEx type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxMessageDialogEx, wxDialog )

/*!
 * wxMessageDialogEx event table definition
 */

BEGIN_EVENT_TABLE( wxMessageDialogEx, wxDialog )

////@begin wxMessageDialogEx event table entries
    EVT_BUTTON( wxID_YES, wxMessageDialogEx::OnYesClick )
    EVT_BUTTON( wxID_YESTOALL, wxMessageDialogEx::OnYestoallClick )
    EVT_BUTTON( wxID_NO, wxMessageDialogEx::OnNoClick )
    EVT_BUTTON( wxID_NOTOALL, wxMessageDialogEx::OnNotoallClick )
    EVT_BUTTON( wxID_OK, wxMessageDialogEx::OnOkClick )
    EVT_BUTTON( wxID_CANCEL, wxMessageDialogEx::OnCancelClick )
////@end wxMessageDialogEx event table entries

    EVT_BUTTON( wxID_HELP, wxMessageDialogEx::OnHelpClick )
    EVT_BUTTON( wxID_MORE, wxMessageDialogEx::OnMoreClick )

END_EVENT_TABLE()

wxUICustomization* wxMessageDialogEx::sm_uiCustomization = NULL;

/*!
 * wxMessageDialogEx constructors
 */

wxMessageDialogEx::wxMessageDialogEx( )
{
    Init();
}

wxMessageDialogEx::wxMessageDialogEx( wxWindow* parent, const wxString& message, const wxString& caption, int style, const wxPoint& pos )
{
    Init();
    Create(parent, message, caption, style, pos);
}

void wxMessageDialogEx::Init()
{
    m_textWrapWidth = 460;
    m_messageDialogStyle = wxOK;
    m_displayNextTime = true;
    m_staticBitmap = NULL;
    m_defaultButton = -1;
    m_yesLabel = _("&Yes");
    m_noLabel = _("&No");
    m_cancelLabel = _("Cancel");
    m_okLabel = _("OK");
    m_yesToAllLabel = _("Yes to &All");
    m_noToAllLabel = _("No &to All");
    m_noLabel = _("&No");
    m_helpLabel = _("&Help");
    m_moreLabel = _("&More Information");
    m_applyToAllLabel = _("&Apply to all");
    m_helpId = -1;

    m_applyToAllCtrl = NULL;
    m_applyToAll = false;
    m_showApplyToAll = false;
    m_showHtmlWindow = false;
    m_htmlWindowSize = wxSize(400, 300);

    m_htmlWindow = NULL;
}

/*!
 * wxMessageBoxEx creator
 */

bool wxMessageDialogEx::Create( wxWindow* parent, const wxString& message, const wxString& caption, int style, const wxPoint& pos )
{
    m_messageDialogStyle = style;
    m_message = message;

    SetExtraStyle(GetExtraStyle()|wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, wxID_ANY, caption, pos, wxDefaultSize, wxDEFAULT_DIALOG_STYLE );

    CreateControls();
    GetSizer()->Fit(this);
    GetSizer()->SetSizeHints(this);
    Centre();

    return true;
}

/*!
 * Control creation for wxMessageBoxEx
 */

void wxMessageDialogEx::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////!!!@begin wxMessageDialogEx content construction
    wxMessageDialogEx* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, HiDPI::Scale(5, this));

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer4, 0, wxGROW, HiDPI::Scale(5, this));

    wxBitmap m_staticBitmapBitmap;
    if (m_messageDialogStyle & wxICON_QUESTION)
        m_staticBitmapBitmap = itemDialog1->GetBitmapResource(wxT("question.xpm"));
    else if (m_messageDialogStyle & (wxICON_EXCLAMATION|wxICON_ERROR))
        m_staticBitmapBitmap = itemDialog1->GetBitmapResource(wxT("exclamation.xpm"));
    else
        m_staticBitmapBitmap = itemDialog1->GetBitmapResource(wxT("info.xpm"));

    wxSize bitmapSize = wxSize(m_staticBitmapBitmap.GetWidth(), m_staticBitmapBitmap.GetHeight());

    m_staticBitmap = new wxStaticBitmap( itemDialog1, wxID_STATIC, m_staticBitmapBitmap, wxDefaultPosition, bitmapSize, 0 );
    itemBoxSizer4->Add(m_staticBitmap, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));
    itemBoxSizer4->AddSpacer(HiDPI::Scale(10, this));

    m_messageCtrl = new wxStaticText( itemDialog1, wxID_STATIC, m_message, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer4->Add(m_messageCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL|wxADJUST_MINSIZE, HiDPI::Scale(5, this));

    if (!m_message.IsEmpty())
        itemBoxSizer3->AddSpacer(HiDPI::Scale(10, this));

    if (GetShowHtmlWindow())
    {
        m_htmlWindow = new wxEnhancedHtmlWindow(this, wxID_ANY, wxDefaultPosition, wxSize(HiDPI::Scale(m_htmlWindowSize.x, this), HiDPI::Scale(m_htmlWindowSize.y, this)),
            wxHW_SCROLLBAR_AUTO | UIUtilities::GetControlBorderStyle());
        itemBoxSizer3->Add(m_htmlWindow, 1, wxALIGN_CENTER_VERTICAL|wxALL|wxEXPAND, HiDPI::Scale(5, this));

        itemBoxSizer3->AddSpacer(HiDPI::Scale(10, this));
    }

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer7, 0, wxALIGN_CENTER_HORIZONTAL, HiDPI::Scale(5, this));

    if (m_messageDialogStyle & wxDISPLAY_NEXT_TIME)
    {
        wxCheckBox* displayNextTime = new wxCheckBox( itemDialog1, wxID_ANY, _("&Display next time"), wxDefaultPosition, wxDefaultSize, 0 );
        displayNextTime->SetValidator(wxGenericValidator(& m_displayNextTime));
        itemBoxSizer7->Add(displayNextTime, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));
        itemBoxSizer7->AddStretchSpacer();
    }

    if (GetShowApplyToAll())
    {
        m_applyToAllCtrl = new wxCheckBox( itemDialog1, wxID_ANY, m_applyToAllLabel, wxDefaultPosition, wxDefaultSize, 0 );
        m_applyToAllCtrl->SetValidator(wxGenericValidator(& m_applyToAll));
        itemBoxSizer7->Add(m_applyToAllCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));
        itemBoxSizer7->AddStretchSpacer();
    }

    if (m_messageDialogStyle & wxYES)
    {
        wxButton* itemButton8 = new wxButton( itemDialog1, wxID_YES, m_yesLabel, wxDefaultPosition, wxDefaultSize, 0 );
        itemBoxSizer7->Add(itemButton8, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));
    }
    
    if (m_messageDialogStyle & wxYES_TO_ALL)
    {
        wxButton* itemButton9 = new wxButton( itemDialog1, wxID_YESTOALL, m_yesToAllLabel, wxDefaultPosition, wxDefaultSize, 0 );
        itemBoxSizer7->Add(itemButton9, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));
    }
    
    if (m_messageDialogStyle & wxNO)
    {
        wxButton* itemButton10 = new wxButton( itemDialog1, wxID_NO, m_noLabel, wxDefaultPosition, wxDefaultSize, 0 );
        itemBoxSizer7->Add(itemButton10, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));
    }
    
    if (m_messageDialogStyle & wxNO_TO_ALL)
    {
        wxButton* itemButton11 = new wxButton( itemDialog1, wxID_NOTOALL, m_noToAllLabel, wxDefaultPosition, wxDefaultSize, 0 );
        itemBoxSizer7->Add(itemButton11, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));
    }
    
    if (m_messageDialogStyle & wxOK)
    {
        wxButton* itemButton12 = new wxButton( itemDialog1, wxID_OK, m_okLabel, wxDefaultPosition, wxDefaultSize, 0 );
        itemBoxSizer7->Add(itemButton12, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));
    }
    
    if (m_messageDialogStyle & wxCANCEL)
    {
        wxButton* itemButton13 = new wxButton( itemDialog1, wxID_CANCEL, m_cancelLabel, wxDefaultPosition, wxDefaultSize, 0 );
        itemBoxSizer7->Add(itemButton13, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));
    }
    
    if (m_messageDialogStyle & wxMORE)
    {
        wxButton* itemButton13 = new wxButton( itemDialog1, wxID_MORE, m_moreLabel, wxDefaultPosition, wxDefaultSize, 0 );
        itemBoxSizer7->Add(itemButton13, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));
    }
    
    if (m_messageDialogStyle & wxHELP)
    {
        wxButton* helpButton = new wxButton( itemDialog1, wxID_HELP, m_helpLabel, wxDefaultPosition, wxDefaultSize, 0 );
        itemBoxSizer7->Add(helpButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, HiDPI::Scale(5, this));
    }
    
////!!!@end wxMessageDialogEx content construction

    if (!m_yesLabel.IsEmpty() && FindWindow(wxID_YES))
        ((wxButton*) FindWindow(wxID_YES))->SetLabel(m_yesLabel);
    if (!m_noLabel.IsEmpty() && FindWindow(wxID_NO))
        ((wxButton*) FindWindow(wxID_NO))->SetLabel(m_noLabel);

    if (m_defaultButton != -1)
        DoSetDefaultButton(m_defaultButton);

    m_messageCtrl->Wrap(HiDPI::Scale(m_textWrapWidth, this));
}

void wxMessageDialogEx::SetHtmlPage(const wxString& text)
{
    if (m_htmlWindow)
        m_htmlWindow->SetPage(text);
}

// Set the default button
void wxMessageDialogEx::DoSetDefaultButton(int def)
{
    if (def != -1)
    {
        wxButton* but = wxDynamicCast(FindWindow(def), wxButton);
        if (but)
        {
            but->SetDefault();
            but->SetFocus();
        }
    }
}

bool wxMessageDialogEx::TransferDataToWindow()
{
    if (m_defaultButton == -1)
    {
        if (FindWindow(wxID_OK))
            m_defaultButton = wxID_OK;
        else if (FindWindow(wxID_YES))
            m_defaultButton = wxID_YES;
        else if (FindWindow(wxID_YESTOALL))
            m_defaultButton = wxID_YESTOALL;

        if (m_defaultButton != -1)
            DoSetDefaultButton(m_defaultButton);
    }

    wxDialog::TransferDataToWindow();

    return true;
}

/*!
 * Should we show tooltips?
 */

bool wxMessageDialogEx::ShowToolTips()
{
    return true;
}

/*!
 * Get bitmap resources
 */

#define ART_BITMAP(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(32,32), this)

wxBitmap wxMessageDialogEx::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
    wxUnusedVar(name);
    wxBitmap bitmap;
    if (name == _T("info.xpm"))
    {
        bitmap = ART_BITMAP(wxART_INFORMATION);
    }
    else if (name == _T("question.xpm"))
    {
        bitmap = ART_BITMAP(wxART_QUESTION);
    }
    else if (name == _T("exclamation.xpm"))
    {
        bitmap = ART_BITMAP(wxART_WARNING);
    }
    if (bitmap.IsOk())
        return bitmap;

    // Fallbacks
    if (name == _T("info.xpm"))
    {
        wxBitmap bitmap(info_xpm);
        return bitmap;
    }
    else if (name == _T("question.xpm"))
    {
        wxBitmap bitmap(question_xpm);
        return bitmap;
    }
    else if (name == _T("exclamation.xpm"))
    {
        wxBitmap bitmap(exclamation_xpm);
        return bitmap;
    }
    return wxNullBitmap;
}

/*!
 * Get icon resources
 */

wxIcon wxMessageDialogEx::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxMessageDialogEx icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxMessageDialogEx icon retrieval
}
/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_YES
 */

void wxMessageDialogEx::OnYesClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();
    EndModal(wxID_YES);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_YESTOALL
 */

void wxMessageDialogEx::OnYestoallClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();
    EndModal(wxID_YESTOALL);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_NO
 */

void wxMessageDialogEx::OnNoClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();
    EndModal(wxID_NO);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_MORE
 */

void wxMessageDialogEx::OnMoreClick( wxCommandEvent& event )
{
    TransferDataFromWindow();
    EndModal(wxID_MORE);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_NOTOALL
 */

void wxMessageDialogEx::OnNotoallClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();
    EndModal(wxID_NOTOALL);
}

void wxMessageDialogEx::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetUICustomization() && GetHelpId() != -1)
    {
        GetUICustomization()->ShowHelp(GetHelpId(), this);
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wxMessageDialogEx::OnOkClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();
    EndModal(wxID_OK);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
 */

void wxMessageDialogEx::OnCancelClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();
    EndModal(wxID_CANCEL);
}

// Convenience dialog
int wxMessageBoxEx(const wxString& msg, const wxString& caption, int style, wxWindow* parent)
{
    wxMessageDialogEx dialog(parent, msg, caption, style);
    int id = dialog.ShowModal();
    if (id == wxID_YES)
        return wxYES;
    else if (id == wxID_NO)
        return wxNO;
    else if (id == wxID_YESTOALL)
        return wxYES_TO_ALL;
    else if (id == wxID_NOTOALL)
        return wxNO_TO_ALL;
    else if (id == wxID_OK)
        return wxOK;
    else if (id == wxID_CANCEL)
        return wxCANCEL;
    
    return wxCANCEL;
}
