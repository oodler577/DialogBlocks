/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementderivationdlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     16/02/2007 09:44:09
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBELEMENTDERIVATIONDLG_H_
#define _WBELEMENTDERIVATIONDLG_H_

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
class wxBoxSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_ELEMENTDERIVATIONDIALOG 13602
#define ID_ELEMENT_DERIVATION_BASE_CLASS 13603
#define ID_ELEMENT_DERIVATION_CLASS_NAME 13604
#define ID_ELEMENT_DERIVATION_EXTERNAL 13605
#define ID_ELEMENT_DERIVATION_USE_SEPARATE_FILES 13606
#define ID_ELEMENT_DERIVATION_CLASS_FILENAME 13607
#define ID_ELEMENT_DERIVATION_HEADER_FILENAME 13608
#define SYMBOL_WBELEMENTDERIVATIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBELEMENTDERIVATIONDIALOG_TITLE _("Element Derivation")
#define SYMBOL_WBELEMENTDERIVATIONDIALOG_IDNAME ID_ELEMENTDERIVATIONDIALOG
#define SYMBOL_WBELEMENTDERIVATIONDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBELEMENTDERIVATIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wbElementDerivationDialog class declaration
 */

class wbElementDerivationDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbElementDerivationDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbElementDerivationDialog();
    wbElementDerivationDialog( wxWindow* parent, wxWindowID id = SYMBOL_WBELEMENTDERIVATIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WBELEMENTDERIVATIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBELEMENTDERIVATIONDIALOG_POSITION, const wxSize& size = SYMBOL_WBELEMENTDERIVATIONDIALOG_SIZE, long style = SYMBOL_WBELEMENTDERIVATIONDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBELEMENTDERIVATIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WBELEMENTDERIVATIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBELEMENTDERIVATIONDIALOG_POSITION, const wxSize& size = SYMBOL_WBELEMENTDERIVATIONDIALOG_SIZE, long style = SYMBOL_WBELEMENTDERIVATIONDIALOG_STYLE );

    /// Destructor
    ~wbElementDerivationDialog();

    /// Construct a filename given a class name    
    wxString GetFilenameForClassName(const wxString& className, const wxString& extension);
    
    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin wbElementDerivationDialog event handler declarations

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_ELEMENT_DERIVATION_CLASS_NAME
    void OnElementDerivationClassNameUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ELEMENT_DERIVATION_USE_SEPARATE_FILES
    void OnElementDerivationUseSeparateFilesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ELEMENT_DERIVATION_CLASS_FILENAME
    void OnElementDerivationClassFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ELEMENT_DERIVATION_HEADER_FILENAME
    void OnElementDerivationHeaderFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelp( wxCommandEvent& event );

////@end wbElementDerivationDialog event handler declarations

////@begin wbElementDerivationDialog member function declarations

    wxString GetBaseClassName() const { return m_baseClassName ; }
    void SetBaseClassName(wxString value) { m_baseClassName = value ; }

    wxString GetClassName() const { return m_className ; }
    void SetClassName(wxString value) { m_className = value ; }

    bool GetExternalImplementation() const { return m_externalImplementation ; }
    void SetExternalImplementation(bool value) { m_externalImplementation = value ; }

    wxString GetHeaderFilename() const { return m_headerFilename ; }
    void SetHeaderFilename(wxString value) { m_headerFilename = value ; }

    wxString GetImplementationFilename() const { return m_implementationFilename ; }
    void SetImplementationFilename(wxString value) { m_implementationFilename = value ; }

    bool GetUseSeparateFiles() const { return m_useSeparateFiles ; }
    void SetUseSeparateFiles(bool value) { m_useSeparateFiles = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbElementDerivationDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbElementDerivationDialog member variables
    wxBoxSizer* m_parentSizer;
    wxStaticText* m_youCanChangeCtrl;
    wxTextCtrl* m_baseClassCtrl;
    wxTextCtrl* m_derivedClassCtrl;
    wxCheckBox* m_externalImplementationCtrl;
    wxStaticText* m_infoCtrl1;
    wxCheckBox* m_useSeparateFilesCtrl;
    wxStaticText* m_infoCtrl2;
    wxTextCtrl* m_implementationFilenameCtrl;
    wxTextCtrl* m_headerFilenameCtrl;
    wxString m_baseClassName;
    wxString m_className;
    bool m_externalImplementation;
    wxString m_headerFilename;
    wxString m_implementationFilename;
    bool m_useSeparateFiles;
////@end wbElementDerivationDialog member variables
};

#endif
    // _WBELEMENTDERIVATIONDLG_H_
