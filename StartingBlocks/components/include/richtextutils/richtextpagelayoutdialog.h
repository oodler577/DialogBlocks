/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextpagelayoutdialog.cpp
// Purpose:     An editor for page layout properties
// Author:      Julian Smart
// Modified by: 
// Created:     2014-05-14
// Copyright:   (c) Anthemion Software Ltd.
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTPAGELAYOUTDIALOG_H_
#define _RICHTEXTPAGELAYOUTDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/notebook.h"
#include "wx/statline.h"
#include "wx/valgen.h"
#include "wx/richtext/richtextctrl.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "richtextutils/richtextproperties.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxRichTextCtrl;
////@end forward declarations

class wxRichTextEditorContainerWindow;

// For editing headers and footers
class wxRichTextEditorDialogCustomisation;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_TITLE _("Page Style Properties")
#define SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_IDNAME ID_RICHTEXTPAGELAYOUTPROPERTIESDIALOG
#define SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxRichTextPageLayoutDialog class declaration
 */

class wxRichTextPageLayoutDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextPageLayoutDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextPageLayoutDialog();
    wxRichTextPageLayoutDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTPAGELAYOUTDIALOG_STYLE );

    /// Destructor
    ~wxRichTextPageLayoutDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    wxRichTextPageStyle& GetProperties() { return m_properties; }
    const wxRichTextPageStyle& GetProperties() const { return m_properties; }
    void SetProperties(const wxRichTextPageStyle& properties) { m_properties = properties; }

    // Properties to use when switching off defaults e.g. checking "Page size"
    static wxRichTextPageStyle& GetDefaultProperties() { return sm_defaultProperties; }
    static void SetDefaultProperties(const wxRichTextPageStyle& style) { sm_defaultProperties = style; }    
    
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();
    
    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool b) { m_readOnly = b; }

    const wxArrayString& GetParagraphStyleNames() const { return m_paragraphStyleNames; }
    void SetParagraphStyleNames(const wxArrayString& names) { m_paragraphStyleNames = names; }
    
#ifdef wxHAVE_RICHTEXT2
    // Transfer for cm dimensions
    bool TransferDimensionToWindow(const wxTextAttrDimension& dim, wxTextCtrl* ctrl);
    bool TransferDimensionFromWindow(wxTextAttrDimension& dim, wxTextCtrl* ctrl);
#endif
    bool ShowHeaderFooter(wxRichTextBuffer& buffer, wxRichTextStyleSheet* styleSheet, wxRichTextCtrl* ctrl);
    bool ShowSelectedHeader();
    bool ShowSelectedFooter();

    bool EditHeaderOrFooter(wxRichTextBuffer& buffer, const wxString& title, bool isHeader);
    
    // For editing footnotes
    wxRichTextEditorContainerWindow* GetPrimaryContainerWindow() const { return m_primaryContainerWindow; }
    void SetPrimaryContainerWindow(wxRichTextEditorContainerWindow* win) { m_primaryContainerWindow = win; }

    // For editing headers and footers
    wxRichTextEditorDialogCustomisation* GetDialogCustomisation() const { return m_dialogCustomisation; }
    void SetDialogCustomisation(wxRichTextEditorDialogCustomisation* c);

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin wxRichTextPageLayoutDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_STYLE_NAME
    void OnUpdateDocumentWritable( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_SIZE
    void OnTextsectionpropertiesdialogPageSizeClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_SIZE
    void OnTextsectionpropertiesdialogPageCheckModeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAPER_SIZE
    void OnTextsectionpropertiesdialogPaperSizeSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAPER_SIZE
    void OnTextsectionpropertiesdialogCheckPageSizeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_WIDTH
    void OnTextsectionpropertiesdialogCustomSizeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_PAGE_STYLE_DIALOG_REGISTER_TRUE_REFERENCE_STYLE
    void OnPageStyleDialogRegisterTrueReferenceStyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_START_NUMBER
    void OnTextsectionpropertiesdialogPageNumberUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_AUTO_FIT_HEIGHT
    void OnTextsectionpropertiesdialogPageEditHeaderUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_MORE_PROPERTIES
    void OnTextsectionpropertiesdialogPageHeaderMorePropertiesClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_HEADER_SELECTION
    void OnTextsectionpropertiesdialogHeaderSelectionSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_HEADER
    void OnTextsectionpropertiesdialogPageEditHeaderClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_AUTO_FIT_HEIGHT
    void OnTextsectionpropertiesdialogPageEditFooterUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_MORE_PROPERTIES
    void OnTextsectionpropertiesdialogPageFooterMorePropertiesClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_FOOTER_SELECTION
    void OnTextsectionpropertiesdialogFooterSelectionSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_FOOTER
    void OnTextsectionpropertiesdialogPageEditFooterClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextPageLayoutDialog event handler declarations

////@begin wxRichTextPageLayoutDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextPageLayoutDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextPageLayoutDialog member variables
    wxTextCtrl* m_styleNameCtrl;
    wxTextCtrl* m_nextStyleNameCtrl;
    wxCheckBox* m_usePageSizeCtrl;
    wxChoice* m_paperSizeCtrl;
    wxTextCtrl* m_pageWidthCtrl;
    wxTextCtrl* m_pageHeightCtrl;
    wxTextCtrl* m_pageLeftCtrl;
    wxTextCtrl* m_pageRightCtrl;
    wxTextCtrl* m_pageTopCtrl;
    wxTextCtrl* m_pageBottomCtrl;
    wxCheckBox* m_registerTrueCtrl;
    wxComboBox* m_registerTrueParagraphStyleCtrl;
    wxChoice* m_numberStyleCtrl;
    wxCheckBox* m_specifyStartNumberCtrl;
    wxPanel* m_headerPanel;
    wxCheckBox* m_enableHeaderCtrl;
    wxCheckBox* m_headerAutoFitHeight;
    wxButton* m_headerMoreProperties;
    wxChoice* m_headerSelectionCtrl;
    wxRichTextCtrl* m_headerRichTextCtrl;
    wxPanel* m_footerPanel;
    wxCheckBox* m_enableFooterCtrl;
    wxCheckBox* m_footerAutoFitHeight;
    wxButton* m_footerMoreProperties;
    wxChoice* m_footerSelectionCtrl;
    wxRichTextCtrl* m_footerRichTextCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTPAGELAYOUTPROPERTIESDIALOG = 10000,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_NOTEBOOK = 10001,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_GENERAL_PANEL = 10002,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_STYLE_NAME = 10003,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_NEXT_STYLE_NAME = 10034,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_SIZE = 10004,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAPER_SIZE = 10005,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_MIRROR_MARGINS = 10012,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_WIDTH = 10006,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEIGHT = 10007,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_LEFT_MARGIN = 10008,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_RIGHT_MARGIN = 10009,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_TOP_MARGIN = 10010,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_BOTTOM_MARGIN = 10011,
        ID_PAGE_STYLE_DIALOG_REGISTER_TRUE = 10035,
        ID_PAGE_STYLE_DIALOG_REGISTER_TRUE_REFERENCE_STYLE = 10036,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_NUMBERING_STYLE = 10013,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_START_PAGE_NUMBER = 10014,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_START_NUMBER = 10015,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_PANEL = 10016,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_USE_HEADER = 10017,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_AUTO_FIT_HEIGHT = 10018,
        ID_TEXTSECTIONPROPERTIESDIALOG_FIRST_PAGE_HEADER_SAME = 10028,
        ID_TEXTSECTIONPROPERTIESDIALOG_LEFT_RIGHT_PAGE_HEADER_SAME = 10029,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_MORE_PROPERTIES = 10019,
        ID_TEXTSECTIONPROPERTIESDIALOG_HEADER_SELECTION = 10032,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_HEADER_RICHTEXTCTRL = 10020,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_HEADER = 10021,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_PANEL = 10022,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_USE_FOOTER = 10023,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_AUTO_FIT_HEIGHT = 10024,
        ID_TEXTSECTIONPROPERTIESDIALOG_FIRST_PAGE_FOOTER_SAME = 10030,
        ID_TEXTSECTIONPROPERTIESDIALOG_LEFT_RIGHT_PAGE_FOOTER_SAME = 10031,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_MORE_PROPERTIES = 10025,
        ID_TEXTSECTIONPROPERTIESDIALOG_FOOTER_SELECTION = 10033,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_FOOTER_RICHTEXTCTRL = 10026,
        ID_TEXTSECTIONPROPERTIESDIALOG_PAGE_EDIT_FOOTER = 10027
    };
////@end wxRichTextPageLayoutDialog member variables

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
    
    wxRichTextPageStyle m_properties;

    // Properties to use when switching off defaults e.g. checking "Page size"
    static wxRichTextPageStyle sm_defaultProperties;
    
    // For editing footnotes
    wxRichTextEditorContainerWindow*    m_primaryContainerWindow;

    bool                m_readOnly;
    
    wxArrayString       m_paperSizeNames;
    wxArrayInt          m_paperSizeIds;

    wxArrayString       m_numberStyleNames;
    wxArrayInt          m_numberStyleIds;
    
    wxArrayString       m_paragraphStyleNames;

    // For editing headers and footers
    wxRichTextEditorDialogCustomisation*    m_dialogCustomisation;
};

#endif
    // _RICHTEXTPAGELAYOUTDIALOG_H_
