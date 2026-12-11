/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfindpresetmanagerpanel.h
// Purpose:     Find preset management
// Author:      Julian Smart
// Modified by: 
// Created:     12/17/17 20:30:28
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_H_
#define _RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_H_

/*!
 * Includes
 */

#include "richtextutils/richtextadvancedfinddialog.h"

////@begin includes
#include "wx/notebook.h"
#include "wx/htmllbox.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxNotebook;
class wxRichTextAdvancedFindPresetManagerListBox;
class wxRichTextAdvancedFindPresetManagerExceptionListBox;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_STYLE wxRESIZE_BORDER|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_TITLE wxEmptyString
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_IDNAME ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxRichTextAdvancedFindPresetManagerPanel class declaration
 */

class wxRichTextAdvancedFindPresetManagerPanel: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextAdvancedFindPresetManagerPanel )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextAdvancedFindPresetManagerPanel();
    wxRichTextAdvancedFindPresetManagerPanel( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDPRESETMANAGERPANEL_STYLE );

    /// Destructor
    ~wxRichTextAdvancedFindPresetManagerPanel();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Fills the libraries listbox
    void FillLibraries(wxRichTextAdvancedFindPresets* libraryToSelect = NULL);
    
    /// Fills the presets checklistbox
    void FillPresets();

    // Fills the exceptions listbox
    void FillExceptions();
    
    /// Find the collection and library indices for the given overall library number
    bool GetCollectionAndLibrary(int overallLibrary, int& collection, int& library) const;

    /// Find the overall listbox index for the given collection and library indices
    int GetOverallLibraryIdx(int collection, int library) const;

    /// Find the library for the given selection
    wxRichTextAdvancedFindPresets* FindLibrary(int overallLibrary) const;

    /// Mark the current library as modified, via the source object
    void MarkLibraryModified();
    
    /// Get the selected preset, if any
    wxRichTextAdvancedFindPreset* GetSelectedPreset() const;
    
    /// Data transfer
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

    /// The source object is queried in order to manipulate collections of preset libraries
    wxRichTextAdvancedFindPresetCollectionSource* GetSource() const { return m_source; }
    void SetSource(wxRichTextAdvancedFindPresetCollectionSource* source) { m_source = source; }

    wxRichTextAdvancedFindPresets* GetPresets() const { return m_presets; }
    void SetPresets(wxRichTextAdvancedFindPresets* presets) { m_presets = presets; }
    
    bool IsSelectedCollectionReadOnly() const;
    
    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool b) { m_readOnly = b; }

    bool GetEdited() const { return m_edited; }
    void SetEdited(bool b) { m_edited = b; }
    
    /// Change UI to selection of preset rather than just editing
    void SetSelectionMode(bool b) { m_selectionMode = b; }
    bool GetSelectionMode() const { return m_selectionMode; }
        
    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    // To allow initial selection
    static void SetInitialLibrary(const wxString& lib) { sm_initialLibrary = lib; }
    static void SetInitialShowExceptions(bool b) { sm_initialShowExceptions = b; }

////@begin wxRichTextAdvancedFindPresetManagerPanel event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS_LIBRARIES
    void OnRichtextadvancedfindpresetmanagerpanelPresetsLibrariesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelAddPresetsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESETS
    void OnUpdateAddPresets( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelDeletePresetsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelDeletePresetsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_RENAME_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelRenamePresetsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_RENAME_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelRenamePresetsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_LOAD_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelLoadPresetsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_LOAD_PRESETS
    void OnUpdateLoadPresets( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SAVE_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelSavePresetsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SAVE_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelSavePresetsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelPresetsSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_LISTBOX_DOUBLECLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelPresetsDoubleClicked( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESET
    void OnRichtextadvancedfindpresetmanagerpanelAddPresetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESET
    void OnRichtextadvancedfindpresetmanagerpanelAddPresetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESET
    void OnRichtextadvancedfindpresetmanagerpanelDeletePresetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESET
    void OnRichtextadvancedfindpresetmanagerpanelDeletePresetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_PRESET
    void OnRichtextadvancedfindpresetmanagerpanelEditPresetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_PRESET
    void OnRichtextadvancedfindpresetmanagerpanelEditPresetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelSortPresetsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelSortPresetsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelClearPresetsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_PRESETS
    void OnRichtextadvancedfindpresetmanagerpanelClearPresetsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_UP_PRESET
    void OnRichtextadvancedfindpresetmanagerpanelUpPresetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_UP_PRESET
    void OnRichtextadvancedfindpresetmanagerpanelUpPresetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DOWN_PRESET
    void OnRichtextadvancedfindpresetmanagerpanelDownPresetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DOWN_PRESET
    void OnRichtextadvancedfindpresetmanagerpanelDownPresetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EXCEPTIONS
    void OnRichtextadvancedfindpresetmanagerpanelExceptionsSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_LISTBOX_DOUBLECLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EXCEPTIONS
    void OnRichtextadvancedfindpresetmanagerpanelExceptionsDoubleClicked( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_EXCEPTION
    void OnRichtextadvancedfindpresetmanagerpanelAddExceptionClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_EXCEPTION
    void OnRichtextadvancedfindpresetmanagerpanelAddExceptionUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_EXCEPTION
    void OnRichtextadvancedfindpresetmanagerpanelDeleteExceptionClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_EXCEPTION
    void OnRichtextadvancedfindpresetmanagerpanelDeleteExceptionUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_EXCEPTION
    void OnRichtextadvancedfindpresetmanagerpanelEditExceptionClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_EXCEPTION
    void OnRichtextadvancedfindpresetmanagerpanelEditExceptionUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_EXCEPTION
    void OnRichtextadvancedfindpresetmanagerpanelSortExceptionClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_EXCEPTION
    void OnRichtextadvancedfindpresetmanagerpanelSortExceptionUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_EXCEPTIONS
    void OnRichtextadvancedfindpresetmanagerpanelClearExceptionsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_EXCEPTIONS
    void OnRichtextadvancedfindpresetmanagerpanelClearExceptionsUpdate( wxUpdateUIEvent& event );

////@end wxRichTextAdvancedFindPresetManagerPanel event handler declarations

////@begin wxRichTextAdvancedFindPresetManagerPanel member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextAdvancedFindPresetManagerPanel member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextAdvancedFindPresetManagerPanel member variables
    wxListBox* m_presetsLibraryListBox;
    wxNotebook* m_notebook;
    wxRichTextAdvancedFindPresetManagerListBox* m_presetsCtrl;
    wxRichTextAdvancedFindPresetManagerExceptionListBox* m_exceptionsCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL = 20000,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS_LIBRARIES = 20001,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESETS = 20002,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESETS = 20003,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_RENAME_PRESETS = 20004,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_LOAD_PRESETS = 20005,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SAVE_PRESETS = 20006,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS_UP = 20007,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS_DOWN = 20008,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_NOTEBOOK = 20016,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS_PANEL = 20017,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_PRESETS = 20009,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_PRESET = 20010,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_PRESET = 20011,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_PRESET = 20012,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_PRESETS = 20015,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_PRESETS = 20025,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_UP_PRESET = 20013,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DOWN_PRESET = 20014,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EXCEPTIONS_PANEL = 20018,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EXCEPTIONS = 20019,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_ADD_EXCEPTION = 20020,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_DELETE_EXCEPTION = 20021,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_EDIT_EXCEPTION = 20022,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_SORT_EXCEPTION = 20023,
        ID_RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_CLEAR_EXCEPTIONS = 20024
    };
////@end wxRichTextAdvancedFindPresetManagerPanel member variables

    static wxUICustomization*       sm_uiCustomization;
    wxRichTextAdvancedFindPresets*  m_presets;
    wxRichTextAdvancedFindPresetCollectionSource* m_source;
    int                             m_currentLibrary; // Across all collections
    bool                            m_readOnly;
    bool                            m_edited;
    bool                            m_disableUpdates;
    bool                            m_selectionMode;

    // To allow initial selection
    static wxString                 sm_initialLibrary;
    static bool                     sm_initialShowExceptions;
};

/*!
    @class wxRichTextAdvancedFindPresetManagerListBox

    An HTML list box for showing presets, where we supply the presets directly.
 */

class wxRichTextAdvancedFindPresetManagerListBox: public wxRichTextAdvancedFindPresetListBox
{
public:
    wxRichTextAdvancedFindPresetManagerListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);

    virtual wxRichTextAdvancedFindPresets* GetPresets() const { return m_presets; }
    void SetPresets(wxRichTextAdvancedFindPresets* presets) { m_presets = presets; }

protected:

    wxRichTextAdvancedFindPresets* m_presets;
};

/*!
    @class wxRichTextAdvancedFindPresetManagerExceptionListBox

    An HTML list box for showing exceptions, where we supply the presets directly.
 */

class wxRichTextAdvancedFindPresetManagerExceptionListBox: public wxRichTextAdvancedFindExceptionListBox
{
public:
    wxRichTextAdvancedFindPresetManagerExceptionListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);

    virtual wxRichTextAdvancedFindPresets* GetPresets() const { return m_presets; }
    void SetPresets(wxRichTextAdvancedFindPresets* presets) { m_presets = presets; }

protected:

    wxRichTextAdvancedFindPresets* m_presets;
};


#endif
    // _RICHTEXTADVANCEDFINDPRESETMANAGERPANEL_H_
