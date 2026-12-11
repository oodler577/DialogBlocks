/////////////////////////////////////////////////////////////////////////////
// Name:        richtextboxpage.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     19/10/2013 18:11:30
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"
////@begin includes
////@end includes

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtextboxpage.h"
#include "wx/richtext/richtextformatdlg.h"
#include "wx/richtext/richtextsizepage.h"
#include "wx/richtext/richtextmarginspage.h"
#include "wx/richtext/richtextborderspage.h"
#include "wx/richtext/richtextbackgroundpage.h"

////@begin XPM images
////@end XPM images

#if 0

void wxRichTextBoxInfo::InfoToProperties(wxRichTextProperties& properties) const
{
    properties.SetProperty(wxT("Class"), m_class);
    properties.SetProperty(wxT("Id"), m_id);
}

void wxRichTextBoxInfo::PropertiesToInfo(const wxRichTextProperties& properties)
{
    m_class = properties.GetPropertyString(wxT("Class"));
    m_id = properties.GetPropertyString(wxT("Id"));
}
#endif

/*
 * wxRichTextBoxPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextBoxPage, wxRichTextDialogPage )
IMPLEMENT_HELP_PROVISION(wxRichTextBoxPage)


/*
 * wxRichTextBoxPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextBoxPage, wxRichTextDialogPage )

////@begin wxRichTextBoxPage event table entries
    EVT_COMBOBOX( ID_RICHTEXTBOXPROPERTIES_BOX_STYLE, wxRichTextBoxPage::OnRichtextboxpropertiesBoxStyleSelected )
    EVT_UPDATE_UI( ID_RICHTEXTBOXPROPERTIES_BOX_STYLE, wxRichTextBoxPage::OnRichtextboxpropertiesBoxStyleUpdate )
////@end wxRichTextBoxPage event table entries

END_EVENT_TABLE()


/*
 * wxRichTextBoxPage constructors
 */

wxRichTextBoxPage::wxRichTextBoxPage()
{
    Init();
}

wxRichTextBoxPage::wxRichTextBoxPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*
 * wxRichTextBoxPage creator
 */

bool wxRichTextBoxPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextBoxPage creation
    wxRichTextDialogPage::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextBoxPage creation
    return true;
}


/*
 * wxRichTextBoxPage destructor
 */

wxRichTextBoxPage::~wxRichTextBoxPage()
{
////@begin wxRichTextBoxPage destruction
////@end wxRichTextBoxPage destruction
}


/*
 * Member initialisation
 */

void wxRichTextBoxPage::Init()
{
    m_ignoreEvents = false;
    m_richTextCtrl = NULL;
    m_isAside = false;
    
////@begin wxRichTextBoxPage member initialisation
    m_staticTOCHeader = NULL;
    m_flexGridSizer = NULL;
    m_boxStyleLabel = NULL;
    m_boxStyleCtrl = NULL;
////@end wxRichTextBoxPage member initialisation
}


/*
 * Control creation for wxRichTextBoxPage
 */

void wxRichTextBoxPage::CreateControls()
{    
////@begin wxRichTextBoxPage content construction
    wxRichTextBoxPage* itemRichTextDialogPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemRichTextDialogPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_staticTOCHeader = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(m_staticTOCHeader, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText5->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_staticTOCHeader->Add(itemStaticText5, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine6 = new wxStaticLine( itemRichTextDialogPage1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_staticTOCHeader->Add(itemStaticLine6, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_flexGridSizer = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(m_flexGridSizer, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_boxStyleLabel = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Box &style:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(m_boxStyleLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxArrayString m_boxStyleCtrlStrings;
    m_boxStyleCtrl = new wxComboBox( itemRichTextDialogPage1, ID_RICHTEXTBOXPROPERTIES_BOX_STYLE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(173, -1)), m_boxStyleCtrlStrings, wxCB_READONLY );
    m_boxStyleCtrl->SetHelpText(_("An optional box style name."));
    if (wxRichTextBoxPage::ShowToolTips())
        m_boxStyleCtrl->SetToolTip(_("An optional box style name."));
    m_flexGridSizer->Add(m_boxStyleCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_flexGridSizer->Add(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxCheckBox* itemCheckBox11 = new wxCheckBox( itemRichTextDialogPage1, ID_RICHTEXTBOXPROPERTIES_BOX_ASIDE, _("Box is an &Aside"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox11->SetValue(false);
    itemCheckBox11->SetHelpText(_("Check to generate this box using an aside tag."));
    if (wxRichTextBoxPage::ShowToolTips())
        itemCheckBox11->SetToolTip(_("Check to generate this box using an aside tag."));
    m_flexGridSizer->Add(itemCheckBox11, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_flexGridSizer->AddGrowableCol(1);

    // Set validators
    itemCheckBox11->SetValidator( wxGenericValidator(& m_isAside) );
////@end wxRichTextBoxPage content construction

    //m_idCtrl->SetFocus();
    m_boxStyleCtrl->SetFocus();
}

void wxRichTextBoxPage::PopulateBoxStyles(wxRichTextStyleSheet* sheet, const wxString& existingBoxStyleName)
{
    m_ignoreEvents = true;
    
    m_boxStyleCtrl->Freeze();
    m_boxStyleCtrl->Append(_("(none)"));
    size_t i;
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
    {
        m_boxStyleCtrl->Append(sheet->GetBoxStyle(i)->GetName());
    }
    if (existingBoxStyleName.IsEmpty())
        m_boxStyleCtrl->SetSelection(0);
    else
    {
        int found = m_boxStyleCtrl->FindString(existingBoxStyleName);
        if (found == wxNOT_FOUND)
        {
            m_boxStyleCtrl->Append(existingBoxStyleName);
            m_boxStyleCtrl->SetSelection(m_boxStyleCtrl->GetCount()-1);
        }
        else
            m_boxStyleCtrl->SetSelection(found);
    }
    m_boxStyleCtrl->Thaw();

    m_ignoreEvents = false;
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTBOXPROPERTIES_BOX_STYLE
 */

void wxRichTextBoxPage::OnRichtextboxpropertiesBoxStyleSelected( wxCommandEvent& event )
{
    if (!m_ignoreEvents)
    {
        if (GetRichTextCtrl() && GetRichTextCtrl()->GetStyleSheet())
        {
            int boxStyleCount = GetRichTextCtrl()->GetStyleSheet()->GetBoxStyleCount();
            wxRichTextSizePage* sizePage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextSizePage)), wxRichTextSizePage);
            wxRichTextBordersPage* bordersPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextBordersPage)), wxRichTextBordersPage);
            wxRichTextMarginsPage* marginsPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextMarginsPage)), wxRichTextMarginsPage);
            wxRichTextBackgroundPage* backgroundPage = wxDynamicCast(wxRichTextFormattingDialog::GetDialog(this)->FindPage(CLASSINFO(wxRichTextBackgroundPage)), wxRichTextBackgroundPage);
            if (sizePage)
                sizePage->TransferDataFromWindow();
            if (marginsPage)
                marginsPage->TransferDataFromWindow();
            if (bordersPage)
                bordersPage->TransferDataFromWindow();
            if (backgroundPage)
                backgroundPage->TransferDataFromWindow();                    
            wxRichTextAttr attr = wxRichTextFormattingDialog::GetDialog(this)->GetAttributes();
            
            // First selection is 'none'
            int sel = event.GetSelection();
            if (sel == 0)
            {
                attr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
                attr.GetTextBoxAttr().SetFlags(attr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
                wxRichTextFormattingDialog::GetDialog(this)->SetAttributes(attr);
                return;
            }
            
            // Must be a style
            sel --;
            if (sel == boxStyleCount)
            {
                // Is a style that wasn't in the sheet. Apply the name and do nothing else.
                attr.GetTextBoxAttr().SetBoxStyleName(m_boxStyleCtrl->GetString(sel));
                wxRichTextFormattingDialog::GetDialog(this)->SetAttributes(attr);
                return;                
            }
            else
            {
                wxRichTextBoxStyleDefinition* boxDef = GetRichTextCtrl()->GetStyleSheet()->GetBoxStyle(sel);
                if (boxDef)
                {
                    wxRichTextAttr boxAttr = boxDef->GetStyleMergedWithBase(GetRichTextCtrl()->GetStyleSheet());
                    boxAttr.GetTextBoxAttr().SetBoxStyleName(boxDef->GetName());
                    wxRichTextFormattingDialog::GetDialog(this)->SetAttributes(boxAttr);
                    
                    // TODO: is it OK to override size? I guess so.

                    if (sizePage)
                        sizePage->TransferDataToWindow();
                    if (marginsPage)
                        marginsPage->TransferDataToWindow();
                    if (bordersPage)
                    {
                        bordersPage->TransferDataToWindow();
                        //bordersPage->UpdateSyncControls();
                    }
                    if (backgroundPage)
                        backgroundPage->TransferDataToWindow();                    
                }
            }
        }
    }
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBOXPROPERTIES_BOX_STYLE
 */

void wxRichTextBoxPage::OnRichtextboxpropertiesBoxStyleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_richTextCtrl != NULL && m_richTextCtrl->IsEditable());
}

/*
 * Should we show tooltips?
 */

bool wxRichTextBoxPage::ShowToolTips()
{
    return wxRichTextFormattingDialog::ShowToolTips();
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextBoxPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextBoxPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextBoxPage bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextBoxPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextBoxPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextBoxPage icon retrieval
}

#if 0
/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBOXPROPERTIES_ID
 */

void wxRichTextBoxPage::OnRichtextboxpropertiesIdUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_richTextCtrl != NULL && m_richTextCtrl->IsEditable());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTBOXPROPERTIES_CLASS
 */

void wxRichTextBoxPage::OnRichtextboxpropertiesClassUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_richTextCtrl != NULL && m_richTextCtrl->IsEditable());
}
#endif

#endif
    // wxHAVE_RICHTEXT2
