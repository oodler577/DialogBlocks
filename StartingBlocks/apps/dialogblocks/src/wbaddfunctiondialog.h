/////////////////////////////////////////////////////////////////////////////
// Name:        wbaddfunctiondialog.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/07/2007 20:25:00
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBADDFUNCTIONDIALOG_H_
#define _WBADDFUNCTIONDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
#include "wx/valgen.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

#include "wbproxy.h"

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_ADDFUNCTIONDIALOG 14300
#define ID_STATICLINE 14311
#define ID_ADD_FUNCTION_COMMENT 14301
#define ID_STATICLINE1 14312
#define ID_ADD_FUNCTION_RETURN_TYPE_DECL 14302
#define ID_ADD_FUNCTION_FUNCTION_NAME_DECL 14303
#define ID_ADD_FUNCTION_DECL_PARAMETERS 14304
#define ID_ADD_FUNCTION_CONST_DECL 14309
#define ID_STATICLINE2 14313
#define ID_ADD_FUNCTION_RETURN_TYPE_IMPL 14305
#define ID_ADD_FUNCTION_FUNCTION_NAME_IMPL 14306
#define ID_ADD_FUNCTION_IMPL_DECLARATION 14307
#define ID_ADD_FUNCTION_CONST_IMPL 14310
#define ID_ADD_FUNCTION_BODY 14308
#define ID_ADD_FUNCTION_IS_VIRTUAL 14314
#define SYMBOL_WBADDFUNCTIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBADDFUNCTIONDIALOG_TITLE _("Add Function")
#define SYMBOL_WBADDFUNCTIONDIALOG_IDNAME ID_ADDFUNCTIONDIALOG
#define SYMBOL_WBADDFUNCTIONDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBADDFUNCTIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wbAddFunctionDialog class declaration
 */

class wbAddFunctionDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbAddFunctionDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbAddFunctionDialog();
    wbAddFunctionDialog( wbProxy* proxy, wbFunctionInfos* infos, wxWindow* parent, wxWindowID id = SYMBOL_WBADDFUNCTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WBADDFUNCTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBADDFUNCTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WBADDFUNCTIONDIALOG_SIZE, long style = SYMBOL_WBADDFUNCTIONDIALOG_STYLE );

    /// Creation
    bool Create( wbProxy* proxy, wbFunctionInfos* infos, wxWindow* parent, wxWindowID id = SYMBOL_WBADDFUNCTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WBADDFUNCTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBADDFUNCTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WBADDFUNCTIONDIALOG_SIZE, long style = SYMBOL_WBADDFUNCTIONDIALOG_STYLE );

    /// Destructor
    ~wbAddFunctionDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Fills in the fields from function index
    void FillFromKnownFunction(int i);
    
    /// Gets the returned function information
    const wbFunctionInfo& GetFunctionInfo() const { return m_functionInfo; }

////@begin wbAddFunctionDialog event handler declarations

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_ADD_FUNCTION_RETURN_TYPE_DECL
    void OnAddFunctionReturnTypeDeclUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_ADD_FUNCTION_FUNCTION_NAME_DECL
    void OnAddFunctionFunctionNameDeclSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_ADD_FUNCTION_FUNCTION_NAME_DECL
    void OnAddFunctionFunctionNameDeclUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_ADD_FUNCTION_CONST_DECL
    void OnAddFunctionConstDeclUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelp( wxCommandEvent& event );

////@end wbAddFunctionDialog event handler declarations

////@begin wbAddFunctionDialog member function declarations

    wxString GetBody() const { return m_body ; }
    void SetBody(wxString value) { m_body = value ; }

    wxString GetComment() const { return m_comment ; }
    void SetComment(wxString value) { m_comment = value ; }

    wxString GetConst() const { return m_const ; }
    void SetConst(wxString value) { m_const = value ; }

    wxString GetFunctionName() const { return m_functionName ; }
    void SetFunctionName(wxString value) { m_functionName = value ; }

    bool GetIsVirtual() const { return m_isVirtual ; }
    void SetIsVirtual(bool value) { m_isVirtual = value ; }

    wxString GetParamsDecl() const { return m_paramsDecl ; }
    void SetParamsDecl(wxString value) { m_paramsDecl = value ; }

    wxString GetParamsImpl() const { return m_paramsImpl ; }
    void SetParamsImpl(wxString value) { m_paramsImpl = value ; }

    wxString GetReturnType() const { return m_returnType ; }
    void SetReturnType(wxString value) { m_returnType = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbAddFunctionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbAddFunctionDialog member variables
    wxTextCtrl* m_commentCtrl;
    wxTextCtrl* m_returnTypeDeclCtrl;
    wxComboBox* m_functionNameDeclCtrl;
    wxTextCtrl* m_paramsDeclCtrl;
    wxTextCtrl* m_constDeclCtrl;
    wxTextCtrl* m_returnTypeImplCtrl;
    wxTextCtrl* m_functionNameImplCtrl;
    wxTextCtrl* m_paramsImplCtrl;
    wxTextCtrl* m_constImplCtrl;
    wxTextCtrl* m_bodyCtrl;
    wxCheckBox* m_isVirtualCtrl;
    wxString m_body;
    wxString m_comment;
    wxString m_const;
    wxString m_functionName;
    bool m_isVirtual;
    wxString m_paramsDecl;
    wxString m_paramsImpl;
    wxString m_returnType;
////@end wbAddFunctionDialog member variables

    wbFunctionInfos* m_infos;
    wbFunctionInfo   m_functionInfo;
    wbProxy*         m_proxy;
};

#endif
    // _WBADDFUNCTIONDIALOG_H_
