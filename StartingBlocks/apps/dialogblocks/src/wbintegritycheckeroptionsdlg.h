/////////////////////////////////////////////////////////////////////////////
// Name:        wbintegritycheckeroptionsdlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     02/06/2007 23:44:26
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBINTEGRITYCHECKEROPTIONSDLG_H_
#define _WBINTEGRITYCHECKEROPTIONSDLG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/treectrl.h"
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxCheckTreeCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_INTEGRITYCHECKEROPTIONSDIALOG 13950
#define ID_INTEGRITYCHECKEROPTIONSDIALOG_ERRORSCTRL 13951
#define ID_INTEGRITYCHECKEROPTIONSDIALOG_ERRORSTREECTRL 13959
#define ID_INTEGRITYCHECKEROPTIONSDIALOG_CHECKCONFIGS 13953
#define ID_INTEGRITYCHECKEROPTIONSDIALOG_AUTOCHECK 13952
#define ID_INTEGRITYCHECKEROPTIONSDIALOG_WHOLEPROJECT 13957
#define ID_INTEGRITYCHECKEROPTIONSDIALOG_SHOWERRORS 13954
#define ID_INTEGRITYCHECKEROPTIONSDIALOG_SHOWWARNINGS 13955
#define ID_INTEGRITYCHECKEROPTIONSDIALOG_SHOWSUGGESTIONS 13956
#define ID_STATICLINE1 13958
#define SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_TITLE _("Project Analysis Options")
#define SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_IDNAME ID_INTEGRITYCHECKEROPTIONSDIALOG
#define SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_POSITION wxDefaultPosition
////@end control identifiers

#if wbUSE_TREE_FOR_ANALYSIS_OPTIONS_DIALOG

#include "uiutils/checktreectrl.h"

/*!
 * wbAnalysisOptionsTreeItemData
 * Holds the data for each tree item.
 */

class wbAnalysisOptionsTreeItemData: public wxCheckTreeItemData
{
public:
    wbAnalysisOptionsTreeItemData(wbIntegrityErrorDefinition* def) { m_def = def; m_category = wbIntegrityCategoryUnknown; }
    wbAnalysisOptionsTreeItemData(wbIntegrityErrorCategory category) { m_def = NULL; m_category = category; }

    wbIntegrityErrorDefinition* m_def;
    wbIntegrityErrorCategory    m_category;
};

#endif

/*!
 * wbIntegrityCheckerOptionsDialog class declaration
 */

class wbIntegrityCheckerOptionsDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbIntegrityCheckerOptionsDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbIntegrityCheckerOptionsDialog();
    wbIntegrityCheckerOptionsDialog( wxWindow* parent, wxWindowID id = SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_IDNAME, const wxString& caption = SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_POSITION, const wxSize& size = SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_SIZE, long style = SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_IDNAME, const wxString& caption = SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_POSITION, const wxSize& size = SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_SIZE, long style = SYMBOL_WBINTEGRITYCHECKEROPTIONSDIALOG_STYLE );

    /// Destructor
    ~wbIntegrityCheckerOptionsDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Data transfer
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

////@begin wbIntegrityCheckerOptionsDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelp( wxCommandEvent& event );

////@end wbIntegrityCheckerOptionsDialog event handler declarations

////@begin wbIntegrityCheckerOptionsDialog member function declarations

    bool GetAutoCheck() const { return m_bAutoCheck ; }
    void SetAutoCheck(bool value) { m_bAutoCheck = value ; }

    bool GetCheckConfigs() const { return m_bCheckConfigs ; }
    void SetCheckConfigs(bool value) { m_bCheckConfigs = value ; }

    bool GetShowErrors() const { return m_bShowErrors ; }
    void SetShowErrors(bool value) { m_bShowErrors = value ; }

    bool GetShowSuggestions() const { return m_bShowSuggestions ; }
    void SetShowSuggestions(bool value) { m_bShowSuggestions = value ; }

    bool GetShowWarnings() const { return m_bShowWarnings ; }
    void SetShowWarnings(bool value) { m_bShowWarnings = value ; }

    bool GetWholeProject() const { return m_bWholeProject ; }
    void SetWholeProject(bool value) { m_bWholeProject = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbIntegrityCheckerOptionsDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbIntegrityCheckerOptionsDialog member variables
#if defined(NOTHING)
    wxCheckListBox* m_errorsCtrl;
#endif
    wxCheckTreeCtrl* m_errorsTreeCtrl;
    wxCheckBox* m_checkConfigsCtrl;
    wxCheckBox* m_autoCheckCtrl;
    wxCheckBox* m_wholeProjectCtrl;
#if defined(NOTHING)
    wxCheckBox* m_showErrorsCtrl;
#endif
#if defined(NOTHING)
    wxCheckBox* m_showWarningsCtrl;
#endif
#if defined(NOTHING)
    wxCheckBox* m_showSuggestionsCtrl;
#endif
    bool m_bAutoCheck;
    bool m_bCheckConfigs;
    bool m_bShowErrors;
    bool m_bShowSuggestions;
    bool m_bShowWarnings;
    bool m_bWholeProject;
////@end wbIntegrityCheckerOptionsDialog member variables

#if wbUSE_TREE_FOR_ANALYSIS_OPTIONS_DIALOG
    wxList m_treeData;
#endif
};

#endif
    // _WBINTEGRITYCHECKEROPTIONSDLG_H_
