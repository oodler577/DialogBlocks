/////////////////////////////////////////////////////////////////////////////
// Name:        richtextlinkstyledialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/19/2016 4:21:11 PM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTLINKSTYLEDIALOG_H_
#define _RICHTEXTLINKSTYLEDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/notebook.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "richtextutils/richtextlinkstyles.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxCheckListBoxEx;
class wxFontSelectorCtrl;
class wxColourSwatch;
class wxFlexGridSizer;
////@end forward declarations

class wxColourSwatchEvent;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_TITLE _("Link Styles")
#define SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_IDNAME ID_RICHTEXTLINKSTYLEDIALOG
#define SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextLinkStyleDialog class declaration
 */

class wxRichTextLinkStyleDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextLinkStyleDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextLinkStyleDialog();
    wxRichTextLinkStyleDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTLINKSTYLEDIALOG_STYLE );

    /// Destructor
    ~wxRichTextLinkStyleDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Fills the style list control
    void FillStyles();
    
    /// Data transfer
    bool TransferDataToWindow();
    bool TransferDataFromWindow();

    /// Data transfer for the style/selector data
    bool TransferStyleDataToWindow();
    bool TransferStyleDataFromWindow();

    /// Are we sync'ing values for all selectors?
    bool SyncSelectors() const { return m_applyToAllCtrl->GetValue(); }
    
    /// Determine whether we can sync selectors based on whether all values are
    /// currently the same.
    bool DetermineSyncSelectors(int style) const;
    
    /// Show the preview
    void ShowPreview();
    
    /// Update the default styles controls
    void UpdateDefaultStyles(bool disableUpdates);
    
    // Update a default style control
    void UpdateDefaultStyle(wxComboBox* ctrl, const wxString& defaultValue);

    void OnTextColourSwatchChanged(wxColourSwatchEvent& event);
    void OnBackgroundColourSwatchChanged(wxColourSwatchEvent& event);

#if 0
    const wxString& GetDefaultGlobalLinkStyle() const { return m_defaultGlobalLinkStyle; }
    void SetDefaultGlobalLinkStyle(const wxString& style) { m_defaultGlobalLinkStyle = style; }
#endif

    const wxString& GetDefaultDocumentLinkStyle() const { return m_defaultDocumentLinkStyle; }
    void SetDefaultDocumentLinkStyle(const wxString& style) { m_defaultDocumentLinkStyle = style; }

    wxRichTextLinkStyles* GetLinkStyles() const { return m_linkStyles; }
    void SetLinkStyles(wxRichTextLinkStyles* styles) { m_linkStyles = styles; }

    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { m_styleSheet = sheet; }
    
    bool GetCanShowGlobalSelections() const { return m_canShowGlobalSelections; }
    void SetCanShowGlobalSelections(bool b) { m_canShowGlobalSelections = b; }

    bool GetCanShowDocumentSelections() const { return m_canShowDocumentSelections; }
    void SetCanShowDocumentSelections(bool b) { m_canShowDocumentSelections = b; }

    bool IsReadOnly() const { return m_isReadOnly; }
    void SetReadOnly(bool b) { m_isReadOnly = b; }

    const wxString& GetDocumentName() const { return m_documentName; }
    void SetDocumentName(const wxString& name) { m_documentName = name; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    void OnRichtextlinkstyledialogDefaultStyleSelected( wxCommandEvent& event );
    void OnRichtextlinkstyledialogDefaultStyleUpdated( wxCommandEvent& event );
    void OnRichtextlinkstyledialogDefaultStyleUpdate( wxUpdateUIEvent& event );

////@begin wxRichTextLinkStyleDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_STYLES
    void OnRichtextlinkstyledialogStylesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_RICHTEXTLINKSTYLEDIALOG_STYLES
    void OnRichtextlinkstyledialogStylesToggled( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD
    void OnRichtextlinkstyledialogAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD
    void OnRichtextlinkstyledialogAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_DELETE
    void OnRichtextlinkstyledialogDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_DELETE
    void OnRichtextlinkstyledialogDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_RENAME
    void OnRichtextlinkstyledialogRenameClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_RENAME
    void OnRichtextlinkstyledialogRenameUpdate( wxUpdateUIEvent& event );

#if defined(__NONE__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_SHOW_CSS
    void OnRichtextlinkstyledialogShowCssClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_SHOW_CSS
    void OnRichtextlinkstyledialogShowCssUpdate( wxUpdateUIEvent& event );

#endif
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_STANDARD
    void OnRichtextlinkstyledialogStandardClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_STANDARD
    void OnRichtextlinkstyledialogStandardUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_SELECTOR
    void OnRichtextlinkstyledialogSelectorSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_SELECTOR
    void OnRichtextlinkstyledialogSelectorUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_APPLYTOALL
    void OnRichtextlinkstyledialogApplytoallUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_UNDERLINING
    void OnRichtextlinkstyledialogUnderliningSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_UNDERLINING
    void OnRichtextlinkstyledialogUnderliningUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR
    void OnRichtextlinkstyledialogTextcolourSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR
    void OnRichtextlinkstyledialogTextcolourUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_HEX
    void OnRichtextlinkstyledialogTextcolourHexTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_HEX
    void OnRichtextlinkstyledialogTextcolourHexUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_SWATCH
    void OnRichtextlinkstyledialogTextcolourSwatchUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR
    void OnRichtextlinkstyledialogBgcolourSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR
    void OnRichtextlinkstyledialogBgcolourUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_HEX
    void OnRichtextlinkstyledialogBgcolourHexTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_HEX
    void OnRichtextlinkstyledialogBgcolourHexUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_SWATCH
    void OnRichtextlinkstyledialogBgcolourSwatchUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_BOLD
    void OnRichtextlinkstyledialogBoldClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_BOLD
    void OnRichtextlinkstyledialogBoldUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_ITALIC
    void OnRichtextlinkstyledialogItalicClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_ITALIC
    void OnRichtextlinkstyledialogItalicUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_MORE
    void OnRichtextlinkstyledialogMoreClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_MORE
    void OnRichtextlinkstyledialogMoreUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADDITIONALPROPERTIES
    void OnRichtextlinkstyledialogAdditionalpropertiesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_CHARACTER_STYLES
    void OnRichtextlinkstyledialogCharacterStylesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD_CSTYLE
    void OnRichtextlinkstyledialogAddCstyleClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD_CSTYLE
    void OnRichtextlinkstyledialogAddCstyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD_PSTYLE
    void OnRichtextlinkstyledialogAddPstyleClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_ADD_PSTYLE
    void OnRichtextlinkstyledialogAddPstyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTLINKSTYLEDIALOG_DEFAULT_DOCUMENT_STYLE
    void OnRichtextlinkstyledialogDefaultDocumentStyleSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTLINKSTYLEDIALOG_DEFAULT_DOCUMENT_STYLE
    void OnRichtextlinkstyledialogDefaultDocumentStyleUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTLINKSTYLEDIALOG_DEFAULT_DOCUMENT_STYLE
    void OnRichtextlinkstyledialogDefaultDocumentStyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextLinkStyleDialog event handler declarations

////@begin wxRichTextLinkStyleDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextLinkStyleDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextLinkStyleDialog member variables
    wxPanel* m_stylesPage;
    wxCheckListBoxEx* m_stylesCtrl;
    wxFontSelectorCtrl* m_previewCtrl;
    wxComboBox* m_selectorCtrl;
    wxCheckBox* m_applyToAllCtrl;
    wxComboBox* m_underliningModeCtrl;
    wxComboBox* m_textColourModeCtrl;
    wxTextCtrl* m_textColourHexCtrl;
    wxColourSwatch* m_textColourSwatch;
    wxComboBox* m_bgColourModeCtrl;
    wxTextCtrl* m_bgColourHexCtrl;
    wxColourSwatch* m_bgColourSwatch;
    wxCheckBox* m_boldCtrl;
    wxCheckBox* m_italicCtrl;
    wxTextCtrl* m_additionalPropertiesCtrl;
    wxTextCtrl* m_characterStylesCtrl;
    wxPanel* m_defaultsPage;
    wxFlexGridSizer* m_defaultsGridSizer;
    wxComboBox* m_defaultDocumentLinkStyleCtrl;
    wxStaticText* m_documentNameCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTLINKSTYLEDIALOG = 10000,
        ID_RICHTEXTLINKSTYLEDIALOG_NOTEBOOK = 10025,
        ID_RICHTEXTLINKSTYLEDIALOG_STYLES_PANEL = 10026,
        ID_RICHTEXTLINKSTYLEDIALOG_STYLES = 10001,
        ID_RICHTEXTLINKSTYLEDIALOG_ADD = 10002,
        ID_RICHTEXTLINKSTYLEDIALOG_DELETE = 10003,
        ID_RICHTEXTLINKSTYLEDIALOG_RENAME = 10004,
        ID_RICHTEXTLINKSTYLEDIALOG_SHOW_CSS = 10005,
        ID_RICHTEXTLINKSTYLEDIALOG_STANDARD = 10006,
        ID_RICHTEXTLINKSTYLEDIALOG_PREVIEW = 10008,
        ID_RICHTEXTLINKSTYLEDIALOG_SELECTOR = 10009,
        ID_RICHTEXTLINKSTYLEDIALOG_APPLYTOALL = 10010,
        ID_RICHTEXTLINKSTYLEDIALOG_UNDERLINING = 10011,
        ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR = 10012,
        ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_HEX = 10013,
        ID_RICHTEXTLINKSTYLEDIALOG_TEXTCOLOUR_SWATCH = 10014,
        ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR = 10015,
        ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_HEX = 10016,
        ID_RICHTEXTLINKSTYLEDIALOG_BGCOLOUR_SWATCH = 10017,
        ID_RICHTEXTLINKSTYLEDIALOG_BOLD = 10020,
        ID_RICHTEXTLINKSTYLEDIALOG_ITALIC = 10021,
        ID_RICHTEXTLINKSTYLEDIALOG_MORE = 10022,
        ID_RICHTEXTLINKSTYLEDIALOG_ADDITIONALPROPERTIES = 10018,
        ID_RICHTEXTLINKSTYLEDIALOG_CHARACTER_STYLES = 10019,
        ID_RICHTEXTLINKSTYLEDIALOG_ADD_CSTYLE = 10024,
        ID_RICHTEXTLINKSTYLEDIALOG_ADD_PSTYLE = 10023,
        ID_RICHTEXTLINKSTYLEDIALOG_DEFAULTS_PANEL = 10027,
        ID_RICHTEXTLINKSTYLEDIALOG_DEFAULT_DOCUMENT_STYLE = 10007
    };
////@end wxRichTextLinkStyleDialog member variables

    wxRichTextLinkStyles*   m_linkStyles;
    wxRichTextStyleSheet*   m_styleSheet;
    bool                    m_disableUpdates;
    int                     m_currentStyle;
    int                     m_currentSelector;
    //wxString                m_defaultGlobalLinkStyle;
    wxString                m_defaultDocumentLinkStyle;
    wxString                m_documentName;
    
    bool                    m_canShowGlobalSelections;
    bool                    m_canShowDocumentSelections;
    bool                    m_isReadOnly;

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
};

#endif
    // _RICHTEXTLINKSTYLEDIALOG_H_
