/////////////////////////////////////////////////////////////////////////////
// Name:        wbaddfunctiondialog.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/07/2007 20:25:00
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "wbaddfunctiondialog.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images


/*!
 * wbAddFunctionDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbAddFunctionDialog, wxDialog )


/*!
 * wbAddFunctionDialog event table definition
 */

BEGIN_EVENT_TABLE( wbAddFunctionDialog, wxDialog )

////@begin wbAddFunctionDialog event table entries
    EVT_TEXT( ID_ADD_FUNCTION_RETURN_TYPE_DECL, wbAddFunctionDialog::OnAddFunctionReturnTypeDeclUpdated )

    EVT_COMBOBOX( ID_ADD_FUNCTION_FUNCTION_NAME_DECL, wbAddFunctionDialog::OnAddFunctionFunctionNameDeclSelected )
    EVT_TEXT( ID_ADD_FUNCTION_FUNCTION_NAME_DECL, wbAddFunctionDialog::OnAddFunctionFunctionNameDeclUpdated )

    EVT_TEXT( ID_ADD_FUNCTION_CONST_DECL, wbAddFunctionDialog::OnAddFunctionConstDeclUpdated )

    EVT_BUTTON( wxID_OK, wbAddFunctionDialog::OnOkClick )

    EVT_BUTTON( wxID_HELP, wbAddFunctionDialog::OnHelp )

////@end wbAddFunctionDialog event table entries

END_EVENT_TABLE()


/*!
 * wbAddFunctionDialog constructors
 */

wbAddFunctionDialog::wbAddFunctionDialog()
{
    Init();
}

wbAddFunctionDialog::wbAddFunctionDialog( wbProxy* proxy, wbFunctionInfos* infos, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(proxy, infos, parent, id, caption, pos, size, style);
}


/*!
 * wbAddFunctionDialog creator
 */

bool wbAddFunctionDialog::Create( wbProxy* proxy, wbFunctionInfos* infos, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_infos = infos;
    m_proxy = proxy;
    
////@begin wbAddFunctionDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbAddFunctionDialog creation
    return true;
}


/*!
 * wbAddFunctionDialog destructor
 */

wbAddFunctionDialog::~wbAddFunctionDialog()
{
////@begin wbAddFunctionDialog destruction
////@end wbAddFunctionDialog destruction
}


/*!
 * Member initialisation
 */

void wbAddFunctionDialog::Init()
{
    m_infos = NULL;
    m_proxy = NULL;
    
////@begin wbAddFunctionDialog member initialisation
    m_isVirtual = false;
    m_commentCtrl = NULL;
    m_returnTypeDeclCtrl = NULL;
    m_functionNameDeclCtrl = NULL;
    m_paramsDeclCtrl = NULL;
    m_constDeclCtrl = NULL;
    m_returnTypeImplCtrl = NULL;
    m_functionNameImplCtrl = NULL;
    m_paramsImplCtrl = NULL;
    m_constImplCtrl = NULL;
    m_bodyCtrl = NULL;
    m_isVirtualCtrl = NULL;
////@end wbAddFunctionDialog member initialisation
}


/*!
 * Control creation for wbAddFunctionDialog
 */

void wbAddFunctionDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbAddFunctionDialog content construction
    wbAddFunctionDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Select a standard function appropriate for this class, or choose a new function."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer6, 0, wxGROW, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itemDialog1, wxID_STATIC, _("COMMENT"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer6->Add(itemStaticText7, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticLine* itemStaticLine8 = new wxStaticLine( itemDialog1, ID_STATICLINE, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer6->Add(itemStaticLine8, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer9, 0, wxGROW, 5);

    wxStaticText* itemStaticText10 = new wxStaticText( itemDialog1, wxID_STATIC, _("//"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemStaticText10, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_commentCtrl = new wxTextCtrl( itemDialog1, ID_ADD_FUNCTION_COMMENT, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(m_commentCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer13, 0, wxGROW, 5);

    wxStaticText* itemStaticText14 = new wxStaticText( itemDialog1, wxID_STATIC, _("DECLARATION"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer13->Add(itemStaticText14, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticLine* itemStaticLine15 = new wxStaticLine( itemDialog1, ID_STATICLINE1, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer13->Add(itemStaticLine15, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxBoxSizer* itemBoxSizer17 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer17, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer17->Add(itemBoxSizer18, 0, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText19 = new wxStaticText( itemDialog1, wxID_STATIC, _("Return type:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer18->Add(itemStaticText19, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_returnTypeDeclCtrl = new wxTextCtrl( itemDialog1, ID_ADD_FUNCTION_RETURN_TYPE_DECL, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer18->Add(m_returnTypeDeclCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer21 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer17->Add(itemBoxSizer21, 2, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText22 = new wxStaticText( itemDialog1, wxID_STATIC, _("Function name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer21->Add(itemStaticText22, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_functionNameDeclCtrlStrings;
    m_functionNameDeclCtrl = new wxComboBox( itemDialog1, ID_ADD_FUNCTION_FUNCTION_NAME_DECL, wxEmptyString, wxDefaultPosition, wxSize(160, -1), m_functionNameDeclCtrlStrings, wxCB_DROPDOWN );
    itemBoxSizer21->Add(m_functionNameDeclCtrl, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer17->Add(itemBoxSizer24, 3, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText25 = new wxStaticText( itemDialog1, wxID_STATIC, _("Parameters:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer24->Add(itemStaticText25, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer26 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer24->Add(itemBoxSizer26, 0, wxGROW, 5);

    wxStaticText* itemStaticText27 = new wxStaticText( itemDialog1, wxID_STATIC, _("("), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer26->Add(itemStaticText27, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_paramsDeclCtrl = new wxTextCtrl( itemDialog1, ID_ADD_FUNCTION_DECL_PARAMETERS, wxEmptyString, wxDefaultPosition, wxSize(200, -1), 0 );
    itemBoxSizer26->Add(m_paramsDeclCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText29 = new wxStaticText( itemDialog1, wxID_STATIC, _(")"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer26->Add(itemStaticText29, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer30 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer17->Add(itemBoxSizer30, 0, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText31 = new wxStaticText( itemDialog1, wxID_STATIC, _("Const:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer30->Add(itemStaticText31, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer30->Add(itemBoxSizer32, 0, wxGROW, 5);

    m_constDeclCtrl = new wxTextCtrl( itemDialog1, ID_ADD_FUNCTION_CONST_DECL, wxEmptyString, wxDefaultPosition, wxSize(60, -1), 0 );
    itemBoxSizer32->Add(m_constDeclCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText34 = new wxStaticText( itemDialog1, wxID_STATIC, _(";"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer32->Add(itemStaticText34, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxBoxSizer* itemBoxSizer36 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer36, 0, wxGROW, 5);

    wxStaticText* itemStaticText37 = new wxStaticText( itemDialog1, wxID_STATIC, _("DEFINITION"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer36->Add(itemStaticText37, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticLine* itemStaticLine38 = new wxStaticLine( itemDialog1, ID_STATICLINE2, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer36->Add(itemStaticLine38, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    wxBoxSizer* itemBoxSizer40 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer40, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer41 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer40->Add(itemBoxSizer41, 0, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText42 = new wxStaticText( itemDialog1, wxID_STATIC, _("Return type:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer41->Add(itemStaticText42, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_returnTypeImplCtrl = new wxTextCtrl( itemDialog1, ID_ADD_FUNCTION_RETURN_TYPE_IMPL, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    itemBoxSizer41->Add(m_returnTypeImplCtrl, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer44 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer40->Add(itemBoxSizer44, 2, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText45 = new wxStaticText( itemDialog1, wxID_STATIC, _("Function name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer44->Add(itemStaticText45, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_functionNameImplCtrl = new wxTextCtrl( itemDialog1, ID_ADD_FUNCTION_FUNCTION_NAME_IMPL, wxEmptyString, wxDefaultPosition, wxSize(160, -1), wxTE_READONLY );
    itemBoxSizer44->Add(m_functionNameImplCtrl, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer47 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer40->Add(itemBoxSizer47, 3, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText48 = new wxStaticText( itemDialog1, wxID_STATIC, _("Parameters:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer47->Add(itemStaticText48, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer49 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer47->Add(itemBoxSizer49, 0, wxGROW, 5);

    wxStaticText* itemStaticText50 = new wxStaticText( itemDialog1, wxID_STATIC, _("("), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer49->Add(itemStaticText50, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_paramsImplCtrl = new wxTextCtrl( itemDialog1, ID_ADD_FUNCTION_IMPL_DECLARATION, wxEmptyString, wxDefaultPosition, wxSize(200, -1), 0 );
    itemBoxSizer49->Add(m_paramsImplCtrl, 2, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText52 = new wxStaticText( itemDialog1, wxID_STATIC, _(")"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer49->Add(itemStaticText52, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer53 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer40->Add(itemBoxSizer53, 0, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText54 = new wxStaticText( itemDialog1, wxID_STATIC, _("Const:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer53->Add(itemStaticText54, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer55 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer53->Add(itemBoxSizer55, 0, wxGROW, 5);

    m_constImplCtrl = new wxTextCtrl( itemDialog1, ID_ADD_FUNCTION_CONST_IMPL, wxEmptyString, wxDefaultPosition, wxSize(60, -1), wxTE_READONLY );
    itemBoxSizer55->Add(m_constImplCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText57 = new wxStaticText( itemDialog1, wxID_STATIC, _(" "), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer55->Add(itemStaticText57, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText58 = new wxStaticText( itemDialog1, wxID_STATIC, _("{"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText58, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT, 5);

    wxBoxSizer* itemBoxSizer59 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer59, 1, wxGROW, 5);

    itemBoxSizer59->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_bodyCtrl = new wxTextCtrl( itemDialog1, ID_ADD_FUNCTION_BODY, wxEmptyString, wxDefaultPosition, wxSize(-1, 80), wxTE_MULTILINE );
    itemBoxSizer59->Add(m_bodyCtrl, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText62 = new wxStaticText( itemDialog1, wxID_STATIC, _("}"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText62, 0, wxALIGN_LEFT|wxLEFT|wxBOTTOM, 5);

    m_isVirtualCtrl = new wxCheckBox( itemDialog1, ID_ADD_FUNCTION_IS_VIRTUAL, _("Is &virtual"), wxDefaultPosition, wxDefaultSize, 0 );
    m_isVirtualCtrl->SetValue(false);
    itemBoxSizer3->Add(m_isVirtualCtrl, 0, wxALIGN_LEFT|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer64 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer64, 0, wxGROW|wxALL, 5);
    wxButton* itemButton65 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton65->SetDefault();
    itemButton65->SetHelpText(_("Click to insert the function."));
    if (wbAddFunctionDialog::ShowToolTips())
        itemButton65->SetToolTip(_("Click to insert the function."));
    itemStdDialogButtonSizer64->AddButton(itemButton65);

    wxButton* itemButton66 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton66->SetHelpText(_("Click to cancel this operation."));
    if (wbAddFunctionDialog::ShowToolTips())
        itemButton66->SetToolTip(_("Click to cancel this operation."));
    itemStdDialogButtonSizer64->AddButton(itemButton66);

    wxButton* itemButton67 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton67->SetHelpText(_("Click for more help."));
    if (wbAddFunctionDialog::ShowToolTips())
        itemButton67->SetToolTip(_("Click for more help."));
    itemStdDialogButtonSizer64->AddButton(itemButton67);

    itemStdDialogButtonSizer64->Realize();

    // Set validators
    m_commentCtrl->SetValidator( wxGenericValidator(& m_comment) );
    m_returnTypeDeclCtrl->SetValidator( wxGenericValidator(& m_returnType) );
    m_functionNameDeclCtrl->SetValidator( wxGenericValidator(& m_functionName) );
    m_paramsDeclCtrl->SetValidator( wxGenericValidator(& m_paramsDecl) );
    m_constDeclCtrl->SetValidator( wxGenericValidator(& m_const) );
    m_returnTypeImplCtrl->SetValidator( wxGenericValidator(& m_returnType) );
    m_functionNameImplCtrl->SetValidator( wxGenericValidator(& m_functionName) );
    m_paramsImplCtrl->SetValidator( wxGenericValidator(& m_paramsImpl) );
    m_constImplCtrl->SetValidator( wxGenericValidator(& m_const) );
    m_bodyCtrl->SetValidator( wxGenericValidator(& m_body) );
    m_isVirtualCtrl->SetValidator( wxGenericValidator(& m_isVirtual) );
////@end wbAddFunctionDialog content construction

    size_t i;
    wxArrayString functions;
    functions.Add(wxT(""));
    for (i = 0; i < m_infos->GetCount(); i++)
    {
        wbFunctionInfo* info = m_infos->GetInfo(i);
        functions.Add(info->GetFunctionName());
    }
    m_functionNameDeclCtrl->Append(functions);
}


/*!
 * Should we show tooltips?
 */

bool wbAddFunctionDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbAddFunctionDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbAddFunctionDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbAddFunctionDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbAddFunctionDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbAddFunctionDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbAddFunctionDialog icon retrieval
}

/// Fills in the fields from function index
void wbAddFunctionDialog::FillFromKnownFunction(int i)
{
    wbFunctionInfo* info = m_infos->GetInfo(i);
    if (info)
    {
        m_comment = info->GetComment();
        m_functionName = info->GetFunctionName();
        m_returnType = info->GetReturnType();
        m_body = info->GetBody();
        m_paramsDecl = info->GetParametersDeclaration();
        m_paramsImpl = info->GetParametersImpl();
        m_const = info->GetConst();
        m_isVirtual = info->IsVirtual();
        
        // Do substitution
        if (m_proxy)
        {
            wxString className = m_proxy->GetPropertyString(wxT("Class"));
            wxString baseClassName = m_proxy->GetPropertyString(wxT("Base class"));
            if (!className.IsEmpty())
                m_body.Replace(wxT("%CLASS%"), className);
            if (!baseClassName.IsEmpty())
                m_body.Replace(wxT("%BASECLASS%"), baseClassName);
        }
        
        TransferDataToWindow();
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbAddFunctionDialog::OnOkClick( wxCommandEvent& WXUNUSED(event) )
{
    TransferDataFromWindow();

    if (m_functionName.IsEmpty())
    {
        wxMessageBox(_("Please specify a function name."), _("Add Function"), wxICON_EXCLAMATION|wxOK, this);
        return;
    }

    if (m_returnType.IsEmpty())
    {
        wxMessageBox(_("Please specify a return type."), _("Add Function"), wxICON_EXCLAMATION|wxOK, this);
        return;
    }

    m_functionInfo.SetFunctionName(m_functionName);
    m_functionInfo.SetReturnType(m_returnType);
    m_functionInfo.SetBody(m_body);
    m_functionInfo.SetParametersDeclaration(m_paramsDecl);
    m_functionInfo.SetParametersImpl(m_paramsImpl);
    m_functionInfo.SetConst(m_const);
    m_functionInfo.SetComment(m_comment);
    m_functionInfo.SetVirtual(m_isVirtual);

    EndModal(wxID_OK);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbAddFunctionDialog::OnHelp( wxCommandEvent& event )
{
    wxString topic(wxTRANSLATE("Add function dialog"));

    wxGetApp().ShowHelp(topic, this);
}


/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_ADD_FUNCTION_FUNCTION_NAME_DECL
 */

void wbAddFunctionDialog::OnAddFunctionFunctionNameDeclSelected( wxCommandEvent& event )
{
    if (event.GetSelection() == 0)
    {
        m_comment = wxEmptyString;
        m_functionName = wxEmptyString;
        m_returnType = wxEmptyString;
        m_body = wxEmptyString;
        m_paramsDecl = wxEmptyString;
        m_paramsImpl = wxEmptyString;
        m_const = wxEmptyString;
        m_isVirtual = false;
        TransferDataToWindow();
    }
    else
    {
        FillFromKnownFunction(event.GetSelection() - 1);
    }
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_ADD_FUNCTION_FUNCTION_NAME_DECL
 */

void wbAddFunctionDialog::OnAddFunctionFunctionNameDeclUpdated( wxCommandEvent& WXUNUSED(event) )
{
    m_functionNameImplCtrl->SetValue(m_functionNameDeclCtrl->GetValue());
}


/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_ADD_FUNCTION_RETURN_TYPE_DECL
 */

void wbAddFunctionDialog::OnAddFunctionReturnTypeDeclUpdated( wxCommandEvent& WXUNUSED(event) )
{
    m_returnTypeImplCtrl->SetValue(m_returnTypeDeclCtrl->GetValue());
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_ADD_FUNCTION_CONST_DECL
 */

void wbAddFunctionDialog::OnAddFunctionConstDeclUpdated( wxCommandEvent& event )
{
    m_constImplCtrl->SetValue(m_constDeclCtrl->GetValue());
}

