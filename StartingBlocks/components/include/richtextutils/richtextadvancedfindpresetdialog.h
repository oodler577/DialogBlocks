/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfindpresetdialog.h
// Purpose:     Edits a preset for the Find dialog
// Author:      Julian Smart
// Modified by: 
// Created:     12/17/17 14:39:03
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTADVANCEDFINDPRESETDIALOG_H_
#define _RICHTEXTADVANCEDFINDPRESETDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
#include "wx/valgen.h"
////@end includes

#include "richtextutils/richtextadvancedfinddialog.h"
#include "uiutils/uicustomization.h"
#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxFlexGridSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_TITLE _("Find and Replace Preset Properties")
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_IDNAME ID_RICHTEXTADVANCEDFINDPRESETDIALOG
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxRichTextAdvancedFindDialogHelper implements the helper for the preset
 * dialog.
 */
class wxRichTextAdvancedFindPresetDialog;
class wxRichTextAdvancedFindPresetDialogHelper: public wxRichTextAdvancedFindDialogHelperBase
{    
    DECLARE_CLASS( wxRichTextAdvancedFindPresetDialogHelper )

public:
    /// Constructors
    wxRichTextAdvancedFindPresetDialogHelper() { Init(); }

    /// Initialises member variables
    void Init() { m_findDialog = NULL; }

    /// Gets/sets the find dialog
    wxRichTextAdvancedFindPresetDialog* GetFindDialog() const { return m_findDialog; }
    void SetFindDialog(wxRichTextAdvancedFindPresetDialog* dialog);

    /// Get the find data
    virtual wxRichTextAdvancedFindData* GetData();
    
    /// Get custom find data such as extra symbols
    virtual wxRichTextAdvancedFindCustomData* GetCustomData();

    /// Gets the search control
    virtual wxComboBox* GetSearchCtrl();

    /// Gets the replace control
    virtual wxComboBox* GetReplaceCtrl();

    /// Gets the advanced search control
    virtual wxTextCtrl* GetAdvancedSearchCtrl();

    /// Gets the advanced replace control
    virtual wxTextCtrl* GetAdvancedReplaceCtrl();

    wxRichTextAdvancedFindPresetDialog* m_findDialog;
};

/*!
 * wxRichTextAdvancedFindPresetDialog class declaration
 */

class wxRichTextAdvancedFindPresetDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextAdvancedFindPresetDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextAdvancedFindPresetDialog();
    wxRichTextAdvancedFindPresetDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_STYLE );
    ~wxRichTextAdvancedFindPresetDialog();

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_STYLE );

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    bool TransferDataToWindow();
    bool TransferDataFromWindow();

    const wxRichTextAdvancedFindPreset& GetPreset() const { return m_preset; }
    wxRichTextAdvancedFindPreset& GetPreset() { return m_preset; }
    void SetPreset(const wxRichTextAdvancedFindPreset& preset) { m_preset = preset; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }
    
    void ShowAdvancedProperties(bool b);
    bool GetAdvancedProperties() const { return m_showAdvancedProperties; }

    void SetFindOnly(bool b) { m_findOnly = b; }
    bool GetFindOnly() const { return m_findOnly; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    /// Initialise styles for advanced search options
    void AddStyleNames(wxRichTextStyleSheet* sheet) { m_dialogHelper.AddStyleNames(sheet); }

////@begin wxRichTextAdvancedFindPresetDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_CTRL
    void OnRichtextadvancedfindFindCtrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL
    void OnRichtextadvancedfindReplaceCtrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_WHOLE_WORDS
    void OnRichtextadvancedfindWholeWordsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_FIND_STYLE
    void OnRichtextadvancedfindFindStyleClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_STYLE
    void OnRichtextadvancedfindFindStyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_FIND_RESET
    void OnRichtextadvancedfindFindResetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_FIND_RESET
    void OnRichtextadvancedfindFindResetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE
    void OnRichtextadvancedfindReplaceStyleClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE
    void OnRichtextadvancedfindReplaceStyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_RESET
    void OnRichtextadvancedfindReplaceResetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFIND_REPLACE_RESET
    void OnRichtextadvancedfindReplaceResetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextAdvancedFindPresetDialog event handler declarations

////@begin wxRichTextAdvancedFindPresetDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextAdvancedFindPresetDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextAdvancedFindPresetDialog member variables
    wxBoxSizer* m_topSizer;
    wxStaticText* m_findAndReplaceTextLabel;
    wxFlexGridSizer* m_findReplaceSizer;
    wxComboBox* m_findComboBox;
    wxStaticText* m_replaceWithLabel;
    wxComboBox* m_replaceComboBox;
    wxBoxSizer* m_moreOptionsSizer;
    wxCheckBox* m_matchCaseCtrl;
    wxCheckBox* m_matchWholeWordsCtrl;
    wxCheckBox* m_matchAccentsCtrl;
    wxCheckBox* m_matchRegExCtrl;
    wxFlexGridSizer* m_additionalCriteriaSizer;
    wxStaticText* m_findFormatLabel;
    wxTextCtrl* m_findExtraCtrl;
    wxStaticText* m_replaceFormatLabel;
    wxBoxSizer* m_replaceWithAdditionalCriteriaSizer;
    wxTextCtrl* m_replaceExtraCtrl;
    wxBoxSizer* m_parentSizer;
    wxTextCtrl* m_nameCtrl;
    wxTextCtrl* m_messageCtrl;
    wxTextCtrl* m_detailsCtrl;
    wxChoice* m_levelCtrl;
    wxCheckBox* m_enabledCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTADVANCEDFINDPRESETDIALOG = 10000,
        ID_RICHTEXTADVANCEDFIND_FIND_CTRL = 10001,
        ID_RICHTEXTADVANCEDFIND_REPLACE_CTRL = 10004,
        ID_RICHTEXTADVANCEDFIND_MATCH_CASE = 10009,
        ID_RICHTEXTADVANCEDFIND_WHOLE_WORDS = 10010,
        ID_RICHTEXTADVANCEDFIND_MATCH_ACCENTS = 10088,
        ID_RICHTEXTADVANCEDFIND_REGULAR_EXPRESSIONS = 10087,
        ID_RICHTEXTADVANCEDFIND_FIND_FORMAT_LABEL = 10002,
        ID_RICHTEXTADVANCEDFIND_FIND_EXTRA = 10003,
        ID_RICHTEXTADVANCEDFIND_FIND_STYLE = 10011,
        ID_RICHTEXTADVANCEDFIND_FIND_RESET = 10013,
        ID_RICHTEXTADVANCEDFIND_REPLACE_FORMAT_LABEL = 10005,
        ID_RICHTEXTADVANCEDFIND_REPLACE_EXTRA = 10006,
        ID_RICHTEXTADVANCEDFIND_REPLACE_STYLE = 10014,
        ID_RICHTEXTADVANCEDFIND_REPLACE_RESET = 10016,
        ID_RICHTEXTADVANCEDFINDPRESET_NAME_CTRL = 10007,
        ID_RICHTEXTADVANCEDFINDPRESET_MESSAGE_CTRL = 10015,
        ID_RICHTEXTADVANCEDFINDPRESET_DETAILS_CTRL = 10008,
        ID_RICHTEXTADVANCEDFINDPRESET_LEVEL_CTRL = 10017,
        ID_RICHTEXTADVANCEDFINDPRESET_ENABLED_CTRL = 10012
    };
////@end wxRichTextAdvancedFindPresetDialog member variables

    static wxUICustomization*                   sm_uiCustomization;
    static long                                 sm_helpId;
    bool                                        m_showAdvancedProperties;
    bool                                        m_findOnly;

    wxRichTextAdvancedFindPreset                m_preset;
    
    wxRichTextAdvancedFindPresetDialogHelper    m_dialogHelper;
};

/*!
 * wxRichTextAdvancedFindModalDialog class declaration

 This uses wxRichTextAdvancedFindPresetDialog to provide input for a Find dialog,
 without mentioning presets.
 */

class wxRichTextAdvancedFindModalDialog: public wxRichTextAdvancedFindPresetDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextAdvancedFindModalDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextAdvancedFindModalDialog();
    wxRichTextAdvancedFindModalDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_IDNAME, const wxString& caption = _("Find"), const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_IDNAME, const wxString& caption = _("Find"), const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETDIALOG_STYLE );

    /// Initialises member variables
    void Init();

    static long GetHelpId() { return sm_helpModalId; }
    static void SetHelpId(long id) { sm_helpModalId = id; }

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

    static long                                 sm_helpModalId;
};


#endif
    // _RICHTEXTADVANCEDFINDPRESETDIALOG_H_
