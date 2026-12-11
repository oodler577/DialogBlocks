/////////////////////////////////////////////////////////////////////////////
// Name:        inserturldialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/03/2008 15:39:19
// RCS-ID:      
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _INSERTURLDIALOG_H_
#define _INSERTURLDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
////@end forward declarations

class wxRichTextStyleSheet;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXINSERTURLDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXINSERTURLDIALOG_TITLE _("Insert Link")
#define SYMBOL_WXINSERTURLDIALOG_IDNAME ID_INSERTURLDIALOG
#define SYMBOL_WXINSERTURLDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXINSERTURLDIALOG_POSITION wxDefaultPosition
////@end control identifiers

#define wxEX_INSERT_URL_DIALOG_REMOVE       0x10000000
#define wxEX_INSERT_URL_DIALOG_OPEN         0x20000000
#define wxEX_INSERT_URL_DIALOG_STYLE        0x40000000

// Very unlikely to be used for a remote URL
#define USE_LINK_ROLE 0

/*!
 * wxInsertURLDialog class declaration
 */

class wxInsertURLDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxInsertURLDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxInsertURLDialog();
    wxInsertURLDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXINSERTURLDIALOG_IDNAME, const wxString& caption = SYMBOL_WXINSERTURLDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXINSERTURLDIALOG_POSITION, const wxSize& size = SYMBOL_WXINSERTURLDIALOG_SIZE, long style = SYMBOL_WXINSERTURLDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXINSERTURLDIALOG_IDNAME, const wxString& caption = SYMBOL_WXINSERTURLDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXINSERTURLDIALOG_POSITION, const wxSize& size = SYMBOL_WXINSERTURLDIALOG_SIZE, long style = SYMBOL_WXINSERTURLDIALOG_STYLE );

    /// Destructor
    ~wxInsertURLDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Gets the inserted URL
    wxString GetURL() const { return m_addressCtrl->GetValue(); }

    /// Sets the initial URL
    void SetURL(const wxString& url);

    /// Set/get the style sheet for showing alternate character styles
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { m_sheet = sheet; }
    wxRichTextStyleSheet* GetStyleSheet() const { return m_sheet; }

    /// Set/get the character style to use when applying the URL
    const wxString& GetCharacterStyle() const { return m_characterStyle; }
    void SetCharacterStyle(const wxString& style);

#if USE_LINK_ROLE
    /// Set/get the role
    const wxString& GetRole() const { return m_role; }
    void SetRole(const wxString& role) { m_role = role; }
#endif

    /// Set/get the label
    const wxString& GetAriaLabel() const { return m_ariaLabel; }
    void SetAriaLabel(const wxString& label) { m_ariaLabel = label; }

    /// Set/get the character style to use when applying the URL
    const wxString& GetLinkStyle() const { return m_linkStyle; }
    void SetLinkStyle(const wxString& style);

    /// Should we show a link style selector?
    bool GetShowLinkStyle() const { return m_showLinkStyle; }
    void SetShowLinkStyle(bool b) { m_showLinkStyle = b; }
    
    /// The available link styles
    const wxArrayString& GetLinkStyles() const { return m_linkStyles; }
    void SetLinkStyles(const wxArrayString& styles) { m_linkStyles = styles; }

////@begin wxInsertURLDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INSERTURL_BROWSE
    void OnInserturlBrowseClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INSERTURL_REMOVE
    void OnInserturlRemoveClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_INSERTURL_REMOVE
    void OnInserturlRemoveUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_INSERTURL_OPEN
    void OnInserturlOpenClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_INSERTURL_OPEN
    void OnInserturlOpenUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

////@end wxInsertURLDialog event handler declarations

////@begin wxInsertURLDialog member function declarations

    bool GetAlwaysUseSelection() const { return m_alwaysUseSelection ; }
    void SetAlwaysUseSelection(bool value) { m_alwaysUseSelection = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxInsertURLDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxInsertURLDialog member variables
    wxBoxSizer* m_innerSizer;
    wxTextCtrl* m_addressCtrl;
    wxStaticText* m_ariaLabelLabel;
    wxTextCtrl* m_labelCtrl;
    wxStaticText* m_styleLabel;
    wxBoxSizer* m_styleSizer;
    wxComboBox* m_styleCtrl;
#if defined(__NONE__)
    wxStaticText* m_roleLabel;
#endif
#if defined(__NONE)
    wxComboBox* m_roleCtrl;
#endif
    wxBoxSizer* m_buttonSizer;
    wxButton* m_removeButton;
    wxButton* m_openButton;
    bool m_alwaysUseSelection;
    /// Control identifiers
    enum {
        ID_INSERTURLDIALOG = 10023,
        ID_INSERTURL_TEXTCTRL = 10024,
        ID_INSERTURL_LABEL = 10001,
        ID_INSERTURL_STYLE = 10025,
        ID_INSERTURL_ALWAYS_USE_STYLE = 10034,
        ID_INSERTURL_ROLE = 10000,
        ID_INSERTURL_BROWSE = 10026,
        ID_INSERTURL_REMOVE = 10027,
        ID_INSERTURL_OPEN = 10028
    };
////@end wxInsertURLDialog member variables

    wxString    m_initialURL;
    wxRichTextStyleSheet* m_sheet;
    wxString    m_characterStyle;

    wxString    m_linkStyle;
#if USE_LINK_ROLE
    wxString    m_role;
#endif
    wxString    m_ariaLabel;
    wxArrayString m_linkStyles;
    bool        m_showLinkStyle;
};

#endif
    // _INSERTURLDIALOG_H_
