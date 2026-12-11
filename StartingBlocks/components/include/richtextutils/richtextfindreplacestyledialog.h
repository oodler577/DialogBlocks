/////////////////////////////////////////////////////////////////////////////
// Name:        richtextfindreplacestyledialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     25/11/2010 16:43:00
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTFINDREPLACESTYLE_H_
#define _RICHTEXTFINDREPLACESTYLE_H_


/*!
 * Includes
 */

////@begin includes
////@end includes

#include "uiutils/uicustomization.h"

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
#define SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_TITLE _("Find And Replace Styles")
#define SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_IDNAME ID_RICHTEXTFINDREPLACESTYLE
#define SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextFindReplaceStyleDialog class declaration
 */

class wxRichTextFindReplaceStyleDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextFindReplaceStyleDialog )
    DECLARE_EVENT_TABLE()

public:

    typedef enum { wxRichTextFindReplace_ParagraphStyles, wxRichTextFindReplace_CharacterStyles } wxRichTextFindReplaceStyleType ;

    /// Constructors
    wxRichTextFindReplaceStyleDialog();
    wxRichTextFindReplaceStyleDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTFINDREPLACESTYLEDIALOG_STYLE );

    /// Destructor
    ~wxRichTextFindReplaceStyleDialog();

    /// Initialises member variables
    void Init();
    
    /// Data transfer
    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Update style strings
    void PopulateStyles();
    
    /// Called when the Find button is clicked
    virtual void OnFind(const wxString& WXUNUSED(searchText)) { }

    /// Called when the Replace button is clicked
    virtual void OnReplace(const wxString& WXUNUSED(searchText), const wxString& WXUNUSED(replaceText)) { }

    /// Called when the Replace All button is clicked
    virtual void OnReplaceAll(const wxString& WXUNUSED(searchText), const wxString& WXUNUSED(replaceText)) { }
    
    /// Called when the user switches between style types
    virtual void OnSwitchStyleType(wxRichTextFindReplaceStyleType WXUNUSED(newType)) {}
    
    /// Called when user clicks on 'only in document' or the dialog
    /// initialises
    virtual wxArrayString GetStyleStrings(bool WXUNUSED(onlyInDocument)) { return wxArrayString(); }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    void HideUsedStylesOnlyControl();

    void SetFindText(const wxString& findText);
    wxString GetFindText() const;
    
    void SetReplaceText(const wxString& replaceText);
    wxString GetReplaceText() const;

    void SetStatusText(const wxString& statusText);
    void SetCurrentStyleText(const wxString& statusText);

    wxRichTextFindReplaceStyleType GetStyleType() const { return m_styleType; }
    void SetStyleType(wxRichTextFindReplaceStyleType type) { m_styleType = type; }

    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }
    bool IsReadOnly() const { return m_readOnly; }

////@begin wxRichTextFindReplaceStyleDialog event handler declarations

    /// wxEVT_COMMAND_RADIOBUTTON_SELECTED event handler for ID_RICHTEXTFINDREPLACESTYLE_PARA_STYLES
    void OnRichtextfindreplacestyleParaStylesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_RADIOBUTTON_SELECTED event handler for ID_RICHTEXTFINDREPLACESTYLE_CHAR_STYLES
    void OnRichtextfindreplacestyleCharStylesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTFINDREPLACESTYLE_ONLY_USED_STYLES_CHECKBOX
    void OnRichtextfindreplacestyleOnlyUsedStylesCheckboxClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_FIND
    void OnFindClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_FIND
    void OnFindUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_REPLACE
    void OnReplaceClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_REPLACE
    void OnReplaceUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_REPLACE_ALL
    void OnReplaceAllClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_REPLACE_ALL
    void OnReplaceAllUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
    void OnCancelClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wxRichTextFindReplaceStyleDialog event handler declarations

////@begin wxRichTextFindReplaceStyleDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextFindReplaceStyleDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextFindReplaceStyleDialog member variables
    wxBoxSizer* m_parentSizer;
    wxComboBox* m_findComboBox;
    wxComboBox* m_replaceComboBox;
    wxRadioButton* m_paraStyleCtrl;
    wxRadioButton* m_charStyleCtrl;
    wxCheckBox* m_onlyShowUsedStyles;
    wxStaticText* m_currentStyleMsg;
    wxStaticText* m_foundMsg;
    wxBoxSizer* m_buttonParentSizer;
    wxButton* m_helpButton;
    /// Control identifiers
    enum {
        ID_RICHTEXTFINDREPLACESTYLE = 10019,
        ID_RICHTEXTFINDREPLACESTYLE_FIND_CTRL = 10020,
        ID_RICHTEXTFINDREPLACESTYLE_REPLACE_CTRL = 10021,
        ID_RICHTEXTFINDREPLACESTYLE_PARA_STYLES = 10035,
        ID_RICHTEXTFINDREPLACESTYLE_CHAR_STYLES = 10036,
        ID_RICHTEXTFINDREPLACESTYLE_ONLY_USED_STYLES_CHECKBOX = 10022
    };
////@end wxRichTextFindReplaceStyleDialog member variables

    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;
    
    wxRichTextFindReplaceStyleType  m_styleType;
    static wxRichTextFindReplaceStyleType  sm_persistentStyleType; // lasts sessions
    bool                            m_ignoreUpdates;
    bool                            m_readOnly;
};

#endif
    // _RICHTEXTFINDREPLACESTYLE_H_
