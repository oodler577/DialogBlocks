/////////////////////////////////////////////////////////////////////////////
// Name:        pxdocumentbehaviourdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/01/2010 19:15:48
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PXDOCUMENTBEHAVIOURDIALOG_H_
#define _PXDOCUMENTBEHAVIOURDIALOG_H_

class pxProjectTemplate;

/*!
 * Includes
 */

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_PXDOCUMENTBEHAVIOURDIALOG 11000
#define ID_DOCTYPESLISTBOX 11001
#define ID_ALWAYSCREATETAB 11002
#define ID_ALWAYSPROMPTTOSAVE 11003
#define SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_TITLE _("Edit Document Behaviour")
#define SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_IDNAME ID_PXDOCUMENTBEHAVIOURDIALOG
#define SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * pxDocumentBehaviourDialog class declaration
 */

class pxDocumentBehaviourDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( pxDocumentBehaviourDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    pxDocumentBehaviourDialog();
    pxDocumentBehaviourDialog( pxProjectTemplate* projectTemplate, wxWindow* parent, wxWindowID id = SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_IDNAME, const wxString& caption = SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_POSITION, const wxSize& size = SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_SIZE, long style = SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_STYLE );

    /// Creation
    bool Create( pxProjectTemplate* projectTemplate, wxWindow* parent, wxWindowID id = SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_IDNAME, const wxString& caption = SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_TITLE, const wxPoint& pos = SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_POSITION, const wxSize& size = SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_SIZE, long style = SYMBOL_PXDOCUMENTBEHAVIOURDIALOG_STYLE );

    /// Destructor
    ~pxDocumentBehaviourDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Sets the project template
    void SetProjectTemplate(pxProjectTemplate* templ) { m_projectTemplate = templ; }
    pxProjectTemplate* GetProjectTemplate() const { return m_projectTemplate; }
    
    /// Fills the listbox with document template names
    void FillDocumentTemplateList();
    
    /// Shows the given document template
    void ShowDocumentTemplate(int sel);
    
////@begin pxDocumentBehaviourDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_DOCTYPESLISTBOX
    void OnDoctypeslistboxSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ALWAYSCREATETAB
    void OnAlwayscreatetabUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_ALWAYSPROMPTTOSAVE
    void OnAlwaysprompttosaveUpdate( wxUpdateUIEvent& event );

////@end pxDocumentBehaviourDialog event handler declarations

////@begin pxDocumentBehaviourDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end pxDocumentBehaviourDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin pxDocumentBehaviourDialog member variables
    wxListBox* m_documentTemplateListBox;
    wxCheckBox* m_createNewTabCtrl;
    wxCheckBox* m_alwaysPromptCtrl;
////@end pxDocumentBehaviourDialog member variables

    pxProjectTemplate*  m_projectTemplate;
    wxList              m_documentTemplates;
};

#endif
    // _PXDOCUMENTBEHAVIOURDIALOG_H_
