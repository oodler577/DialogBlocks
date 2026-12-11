/////////////////////////////////////////////////////////////////////////////
// Name:        richtextsequenceseditordialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     11/03/2015 07:20:17
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTSEQUENCESEDITORDIALOG_H_
#define _RICHTEXTSEQUENCESEDITORDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/notebook.h"
#include "wx/statline.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "richtextutils/richtextproperties.h"

#define USE_ENHANCED_CAPTION_CONTROLS 1

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_TITLE _("Sequences")
#define SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_IDNAME ID_RICHTEXTSEQUENCESEDITORDIALOG
#define SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextSequencesEditorDialog class declaration
 */

class wxRichTextSequencesEditorDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextSequencesEditorDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextSequencesEditorDialog();
    wxRichTextSequencesEditorDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTSEQUENCESEDITORDIALOG_STYLE );

    /// Destructor
    ~wxRichTextSequencesEditorDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool b) { m_readOnly = b; }

    const wxString& GetCategorySelection() const { return m_categorySelection; }
    void SetCategorySelection(const wxString& sel) { m_categorySelection = sel; }
    
    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }
    
    void SetData(const wxRichTextSequenceDefinitions& defs) { m_data = defs; }
    const wxRichTextSequenceDefinitions& GetData() const { return m_data; }
    wxRichTextSequenceDefinitions& GetData() { return m_data; }

    void SetParagraphStyles(const wxArrayString& arr) { m_paragraphStyles = arr; }
    void SetBoxStyles(const wxArrayString& arr) { m_boxStyles = arr; }

    /// NOT IMPLEMENTED
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { m_styleSheet = sheet; }
    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }
    
    /// Allow an advanced style customisation/preview dialog for captions
    /// NOT IMPLEMENTED
    void SetAdvancedStylePreview(bool adv) { m_advancedStylePreview = adv; }
    bool GetAdvancedStylePreview() const { return m_advancedStylePreview; }
    
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

    void FillSequenceList(int sel);
    void ShowSequence(int seq);
    void ShowPreview(int seq);

////@begin wxRichTextSequencesEditorDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_LISTBOX
    void OnRichtextsequenceseditordialogListboxSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_ADD
    void OnRichtextsequenceseditordialogAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_ADD
    void OnRichtextsequenceseditordialogAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_DELETE
    void OnRichtextsequenceseditordialogDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_DELETE
    void OnRichtextsequenceseditordialogDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_NUMBERING
    void OnRichtextsequenceseditordialogNumberingSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_NUMBERING
    void OnRichtextsequenceseditordialogFieldUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_SEPARATOR
    void OnRichtextsequenceseditordialogSeparatorTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_LEVEL_SEPARATOR
    void OnRichtextsequenceseditordialogLevelSeparatorTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_SHOW_LEVEL
    void OnRichtextsequenceseditordialogShowLevelClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_CATEGORY_LABEL
    void OnRichtextsequenceseditordialogCategoryLabelTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_FIGURE_PARAGRAPH_STYLE
    void OnRichtextsequenceseditordialogFigureParagraphStyleUpdate( wxUpdateUIEvent& event );

#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_IMAGE_STYLE
    void OnRichtextsequenceseditordialogImageStyleUpdate( wxUpdateUIEvent& event );

#endif
#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_INSERT_BOX
    void OnRichtextsequenceseditordialogInsertBoxUpdate( wxUpdateUIEvent& event );

#endif
#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_BOX_STYLE
    void OnRichtextsequenceseditordialogBoxStyleUpdate( wxUpdateUIEvent& event );

#endif
    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSEQUENCESEDITORDIALOG_CONTAINER_BOX_STYLE
    void OnRichtextsequenceseditordialogContainerBoxStyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextSequencesEditorDialog event handler declarations

////@begin wxRichTextSequencesEditorDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextSequencesEditorDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextSequencesEditorDialog member variables
    wxListBox* m_listBox;
    wxChoice* m_numberingStyleCtrl;
    wxChoice* m_restartLevelCtrl;
    wxTextCtrl* m_labelSeparatorCtrl;
    wxTextCtrl* m_levelSeparatorCtrl;
    wxCheckBox* m_showLevelCtrl;
    wxTextCtrl* m_labelCtrl;
    wxStaticText* m_previewCtrl;
    wxChoice* m_positionCtrl;
    wxComboBox* m_paragraphStyleCtrl;
    wxComboBox* m_figureParagraphStyleCtrl;
#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    wxComboBox* m_imageStyleCtrl;
#endif
#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    wxCheckBox* m_insertBoxCtrl;
#endif
#if defined(USE_ENHANCED_CAPTION_CONTROLS)
    wxComboBox* m_boxStyleCtrl;
#endif
    wxComboBox* m_containerBoxParagraphStyle;
    /// Control identifiers
    enum {
        ID_RICHTEXTSEQUENCESEDITORDIALOG = 10000,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_LISTBOX = 10001,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_ADD = 10002,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_DELETE = 10003,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_NOTEBOOK = 10015,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_FORMATTING_PAGE = 10016,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_NUMBERING = 10004,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_RESTART_LEVEL = 10005,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_SEPARATOR = 10006,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_LEVEL_SEPARATOR = 10009,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_SHOW_LEVEL = 10007,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_CATEGORY_LABEL = 10008,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_STYLES_PAGE = 10017,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_POSITION = 10011,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_PARAGRAPH_STYLE = 10010,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_FIGURE_PARAGRAPH_STYLE = 10018,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_IMAGE_STYLE = 10014,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_INSERT_BOX = 10013,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_BOX_STYLE = 10012,
        ID_RICHTEXTSEQUENCESEDITORDIALOG_CONTAINER_BOX_STYLE = 10019
    };
////@end wxRichTextSequencesEditorDialog member variables

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
    bool                        m_disableUpdates;
    bool                        m_readOnly;
    wxString                    m_categorySelection;
    wxArrayString               m_numberStyleNames;
    wxArrayInt                  m_numberStyleIds;
    int                         m_currentSequence;
    wxRichTextSequenceDefinitions   m_data;
    wxArrayString               m_paragraphStyles;
    wxArrayString               m_boxStyles;
    wxRichTextStyleSheet*       m_styleSheet;
    bool                        m_advancedStylePreview;
};

#endif
    // _RICHTEXTSEQUENCESEDITORDIALOG_H_
