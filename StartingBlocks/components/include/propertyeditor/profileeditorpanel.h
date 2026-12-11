/////////////////////////////////////////////////////////////////////////////
// Name:        propertyeditor/profileeditorpanel.h
// Purpose:     A generic editor panel for a profile.
// Author:      Julian Smart
// Modified by: 
// Created:     2015-08-12
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _PROFILEDITORPANEL_H_
#define _PROFILEDITORPANEL_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/srchctrl.h"
////@end includes

#include "uiutils/fixedsearchctrl.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxPropertyEditorCtrl;
class wxFixedSearchCtrl;
////@end forward declarations

#include "wx/event.h"
#include "propertyeditor/profileeditor.h"

class joProject;
class wxPropertyGridEvent;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_PROFILEPANEL 10000
#define ID_PROFILEPANEL_LISTBOX 10001
#define ID_PROFILEPANEL_MENU 10002
#define ID_PROFILEPANEL_ADD 10003
#define ID_PROFILEPANEL_RENAME 10005
#define ID_PROFILEPANEL_DELETE 10004
#define ID_PROFILEPANEL_LOAD 10006
#define ID_PROFILEPANEL_SAVE 10007
#define ID_PROFILEPANEL_MOVE_UP 10008
#define ID_PROFILEPANEL_MOVE_DOWN 10009
#define ID_PROFILEPANEL_PROPCTRL 10010
#define ID_PROFILEPANEL_PROPERTY_DESCRIPTION 10011
#define ID_PROFILEPANEL_PROPERTY_SEARCH 10012
#define ID_PROFILEPANEL_PROPERTY_SEARCH_PREVIOUS 10013
#define ID_PROFILEPANEL_PROPERTY_SEARCH_NEXT 10014
#define SYMBOL_WXPROFILEEDITORPANEL_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXPROFILEEDITORPANEL_TITLE wxEmptyString
#define SYMBOL_WXPROFILEEDITORPANEL_IDNAME ID_PROFILEPANEL
#define SYMBOL_WXPROFILEEDITORPANEL_SIZE wxSize(267, 185)
#define SYMBOL_WXPROFILEEDITORPANEL_POSITION wxDefaultPosition
////@end control identifiers

#define wxPROFILE_EDITOR_PANEL_NO_DESCRIPTION 0x0001
#define wxPROFILE_EDITOR_PANEL_MENU_BUTTON    0x0002

/*!
 * wxProfileEditorPanel class declaration
 */

class wxProfileEditorPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxProfileEditorPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxProfileEditorPanel();
    wxProfileEditorPanel( wxWindow* parent, wxWindowID id = SYMBOL_WXPROFILEEDITORPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXPROFILEEDITORPANEL_POSITION, const wxSize& size = SYMBOL_WXPROFILEEDITORPANEL_SIZE, long style = SYMBOL_WXPROFILEEDITORPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXPROFILEEDITORPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXPROFILEEDITORPANEL_POSITION, const wxSize& size = SYMBOL_WXPROFILEEDITORPANEL_SIZE, long style = SYMBOL_WXPROFILEEDITORPANEL_STYLE );

    /// Destructor
    ~wxProfileEditorPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

    wxProfileDocuments* GetProfileDocuments() const { return m_profiles; }
    void SetProfileDocuments(wxProfileDocuments* profiles) { m_profiles = profiles; }

    virtual bool ShowProfile(wxProfileDocument* profile, bool setFocus = true, bool isReadOnly = false);
    virtual bool ShowProfile(int i, bool setFocus = true);

    virtual void PopulateList(wxProfileDocument* initialConfig = NULL);

    /// Initialise the panel with the given profiles
    virtual void InitPanel(wxProfileDocuments* profiles, wxProfileDocument* initialProfile = NULL, const wxString& propName = wxEmptyString);

    /// Refresh the current profile, e.g. if something changed on another panel
    virtual void RefreshPanel();
    
    /// Get text for the listbox
    virtual wxString GetProfileNameForListBox(int profileIdx);

    /// Intercept property selection event.
    /// TODO: make this a wxPropertyEditorCtrl event but watch out for disabling other
    /// code that uses wxPropertyGridEvent directly (event may not reach it if interecepting
    /// in ctrl)
    void OnSelectProperty(wxPropertyGridEvent& event);

    /// Intercept property change event.
    void OnPropertyGridChange(wxPropertyEditorCtrlEvent& event);
    
    /// Do search
    void DoSearch();
    
    /// Select the given property
    void SelectProperty(const wxString& propertyName, bool setFocus = false);

    /// A property changed
    void OnPropertyChanged(wxPropertyEditorCtrlEvent& event);

    /// The profile(s) are about to be changed do an operation such as
    /// move up/down, load, add.
    virtual void BeforeOperation() {}

    /// Sets the height of the profile listbox
    void SetProfileListHeight(int height);

    /// Add custom menu commands
    virtual void AddCustomMenuCommands(wxMenu* menu) {}

    bool GetUseBitmapMenuButton() const { return m_useBitmapMenuButton; }
    void SetUseBitmapMenuButton(bool b) { m_useBitmapMenuButton = b; }

////@begin wxProfileEditorPanel event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_PROFILEPANEL_LISTBOX
    void OnProfilepanelListboxSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_LISTBOX
    void OnProfilepanelListboxUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROFILEPANEL_MENU
    void OnProfilepanelMenuClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_MENU
    void OnProfilepanelMenuUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROFILEPANEL_ADD
    void OnProfilepanelAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_ADD
    void OnUpdateEnableIfWritable( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROFILEPANEL_RENAME
    void OnProfilepanelRenameClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_RENAME
    void OnProfilepanelRenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROFILEPANEL_DELETE
    void OnProfilepanelDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_DELETE
    void OnProfilepanelDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROFILEPANEL_LOAD
    void OnProfilepanelLoadClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROFILEPANEL_SAVE
    void OnProfilepanelSaveClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_SAVE
    void OnProfilepanelSaveUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROFILEPANEL_MOVE_UP
    void OnProfilepanelMoveUpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_MOVE_UP
    void OnProfilepanelMoveUpUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROFILEPANEL_MOVE_DOWN
    void OnProfilepanelMoveDownClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_MOVE_DOWN
    void OnProfilepanelMoveDownUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_PROFILEPANEL_PROPERTY_SEARCH
    void OnProfilepanelPropertySearchTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_ENTER event handler for ID_PROFILEPANEL_PROPERTY_SEARCH
    void OnProfilepanelPropertySearchEnter( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROFILEPANEL_PROPERTY_SEARCH_PREVIOUS
    void OnProfilepanelPropertySearchPreviousClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_PROPERTY_SEARCH_PREVIOUS
    void OnProfilepanelPropertySearchPreviousUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_PROFILEPANEL_PROPERTY_SEARCH_NEXT
    void OnProfilepanelPropertySearchNextClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PROFILEPANEL_PROPERTY_SEARCH_NEXT
    void OnProfilepanelPropertySearchNextUpdate( wxUpdateUIEvent& event );

////@end wxProfileEditorPanel event handler declarations

////@begin wxProfileEditorPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxProfileEditorPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxProfileEditorPanel member variables
    wxBoxSizer* m_innerSizer;
    wxListBox* m_profileListBox;
    wxBoxSizer* m_controlsSizer;
    wxButton* m_menuCtrl;
    wxBitmapButton* m_bitmapMenuCtrl;
    wxButton* m_addCtrl;
    wxButton* m_editCtrl;
    wxButton* m_deleteCtrl;
    wxButton* m_loadCtrl;
    wxButton* m_saveCtrl;
    wxBoxSizer* m_upDownSizer;
    wxStaticText* m_configDescriptionCtrl;
    wxPropertyEditorCtrl* m_propertyEditor;
    wxTextCtrl* m_propertyDescriptionCtrl;
    wxFixedSearchCtrl* m_searchCtrl;
////@end wxProfileEditorPanel member variables

    wxProfileDocument*      m_currentProfile;
    wxProfileDocuments*     m_profiles;
    int                     m_currentSearchIndex;
    wxArrayString           m_searchResults;
    wxString                m_initialPropertyName;
    int                     m_profileListHeight;
    bool                    m_useBitmapMenuButton;
};

#endif
    // _PROFILEDITORPANEL_H_
