/////////////////////////////////////////////////////////////////////////////
// Name:        include/wx/richtext/richtexttabletemplatedialog.h
// Purpose:     A dialog for editing a table template.
// Author:      Julian Smart
// Modified by: 
// Created:     12/09/2013 16:05:30
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTTABLETEMPLATEDIALOG_H_
#define _RICHTEXTTABLETEMPLATEDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/richtext/richtextctrl.h"
#include "wx/notebook.h"
#include "wx/valgen.h"
#include "wx/spinctrl.h"
#include "wx/statline.h"
////@end includes

#include "wx/dialog.h"
#include "wx/richtext/richtexttabletemplate.h"
#include "wx/richtext/richtextuicustomization.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxRichTextCtrl;
class wxStdDialogButtonSizer;
////@end forward declarations

class wxStdDialogButtonSizerEx;
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

/*!
 * Control identifiers
 */

////!!!@begin control identifiers
#define SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_TITLE wxGetTranslation(wxT("Table Template Editor"))
#define SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_IDNAME ID_RICHTEXTTABLETEMPLATEEDITOR
#define SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_SIZE wxSize(400, 300)
#define SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_POSITION wxDefaultPosition
////!!!@end control identifiers

/*!
 * wxRichTextTableTemplateEditor class declaration
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTableTemplateEditor: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextTableTemplateEditor )
    DECLARE_EVENT_TABLE()
    DECLARE_HELP_PROVISION()

public:
    /// Constructors
    wxRichTextTableTemplateEditor();
    wxRichTextTableTemplateEditor( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_SIZE, long style = SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_SIZE, long style = SYMBOL_WXRICHTEXTTABLETEMPLATEEDITOR_STYLE );

    /// Destructor
    ~wxRichTextTableTemplateEditor();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Fills the formatting command list
    void FillCommandList();
    
    /// Shows a preview
    void ShowPreview(bool transferData = true);
    
    /// Shows the given formatting command, saving the old data if relevant
    void ShowCommand(int cmd);

    /// Should we show tooltips?
    static bool ShowToolTips() { return sm_showToolTips; }

    /// Determines whether tooltips will be shown
    static void SetShowToolTips(bool show) { sm_showToolTips = show; }

    /// Can the user edit the template?
    void SetEditable(bool editable) { m_editable = editable; }
    bool GetEditable() const { return m_editable; }
    
    /// Gets the table template
    const wxRichTextTableTemplate& GetTemplate() const { return m_template; }
    wxRichTextTableTemplate& GetTemplate() { return m_template; }

    /// Sets the table template
    void SetTemplate(const wxRichTextTableTemplate& templ) { m_template = templ; }
    
    /// Set the template manager, which we use when checking for template name uniqueness.
    void SetTemplateManager(wxRichTextTableTemplateManager* manager) { m_templateManager = manager; }

    /// Returns the template manager.
    wxRichTextTableTemplateManager* GetTemplateManager() const { return m_templateManager; }

    /// Shows the attribute editing dialog and sets the attribute if successful
    bool ShowAttributeEditor(wxRichTextAttr* attr, bool forParagraphAttributes);

    /// Shows a text description of the attribute
    void ShowAttrDescription(const wxRichTextAttr& attr, wxTextCtrl* textCtrl, bool forParagraphAttributes);
    
    /// Transfer data to window
    virtual bool TransferDataToWindow();

    /// Transfer data from window
    virtual bool TransferDataFromWindow();

    /// Gets the current command index
    int GetCurrentCmd() const { return m_currentCmd; }
    
    /// Sets the current command index
    void SetCurrentCmd(int idx) { m_currentCmd = idx; }

    /// Sets the style sheet used for rendering the preview.
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { m_styleSheet = sheet; }

    /// Returns the style sheet used for rendering the preview.
    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }
    
////@begin wxRichTextTableTemplateEditor event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_COMMANDS
    void OnRichtexttabletemplateeditorCommandsSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ADD
    void OnRichtexttabletemplateeditorAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ADD
    void OnRichtexttabletemplateeditorAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_DELETE
    void OnRichtexttabletemplateeditorDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_DELETE
    void OnRichtexttabletemplateeditorDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_RENAME
    void OnRichtexttabletemplateeditorRenameClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_RENAME
    void OnRichtexttabletemplateeditorRenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEUP
    void OnRichtexttabletemplateeditorMoveupClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEUP
    void OnRichtexttabletemplateeditorMoveupUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEDOWN
    void OnRichtexttabletemplateeditorMovedownClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEDOWN
    void OnRichtexttabletemplateeditorMovedownUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_PREVIEW_COMMAND_ONLY
    void OnRichtexttabletemplateeditorPreviewCommandOnlyClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_NAME
    void OnRichtexttabletemplateeditorNameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_DESCRIPTION
    void OnRichtexttabletemplateeditorDescriptionUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_DEFAULT_CELL_ATTR
    void OnRichtexttabletemplateeditorSetDefaultCellAttrClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_DEFAULT_CELL_ATTR
    void OnRichtexttabletemplateeditorSetDefaultCellAttrUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_DEFAULT_CELL_ATTR
    void OnRichtexttabletemplateeditorClearDefaultCellAttrClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_DEFAULT_CELL_ATTR
    void OnRichtexttabletemplateeditorClearDefaultCellAttrUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_COLLAPSE_BORDERS
    void OnRichtexttabletemplateeditorCollapseBordersClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_COLLAPSE_BORDERS
    void OnRichtexttabletemplateeditorCollapseBordersUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_COL_COUNT
    void OnRichtexttabletemplateeditorSampleColCountUpdated( wxSpinEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_COL_COUNT
    void OnRichtexttabletemplateeditorSampleColCountTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_COL_COUNT
    void OnRichtexttabletemplateeditorSampleColCountUIUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_ROW_COUNT
    void OnRichtexttabletemplateeditorSampleRowCountUpdated( wxSpinEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_ROW_COUNT
    void OnRichtexttabletemplateeditorSampleRowCountTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_ROW_COUNT
    void OnRichtexttabletemplateeditorSampleRowCountUIUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_TEXT
    void OnRichtexttabletemplateeditorSampleTextTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_TEXT
    void OnRichtexttabletemplateeditorSampleTextUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_COL
    void OnRichtexttabletemplateeditorFromColSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_COL
    void OnRichtexttabletemplateeditorFromColUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_COL
    void OnRichtexttabletemplateeditorFromColUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_COL
    void OnRichtexttabletemplateeditorToColSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_COL
    void OnRichtexttabletemplateeditorToColUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_COL
    void OnRichtexttabletemplateeditorToColUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_COLUMNS
    void OnRichtexttabletemplateeditorAllColumnsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_COLUMNS
    void OnRichtexttabletemplateeditorAllColumnsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_ROW
    void OnRichtexttabletemplateeditorFromRowSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_ROW
    void OnRichtexttabletemplateeditorFromRowUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_ROW
    void OnRichtexttabletemplateeditorFromRowUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_ROW
    void OnRichtexttabletemplateeditorToRowSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_ROW
    void OnRichtexttabletemplateeditorToRowUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_TO_ROW
    void OnRichtexttabletemplateeditorToRowUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_ROWS
    void OnRichtexttabletemplateeditorAllRowsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_ROWS
    void OnRichtexttabletemplateeditorAllRowsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FORMAT_MODE
    void OnRichtexttabletemplateeditorFormatModeSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_FORMAT_MODE
    void OnRichtexttabletemplateeditorFormatModeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_BORDER_MODE
    void OnRichtexttabletemplateeditorBorderModeSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_BORDER_MODE
    void OnRichtexttabletemplateeditorBorderModeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_CELL_ATTR
    void OnRichtexttabletemplateeditorSetCellAttrClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_CELL_ATTR
    void OnRichtexttabletemplateeditorSetCellAttrUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_CELL_ATTR
    void OnRichtexttabletemplateeditorClearCellAttrClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_CELL_ATTR
    void OnRichtexttabletemplateeditorClearCellAttrUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_TEXTCTRLID_RICHTEXTTABLETEMPLATEEDITOR_PARA_STYLE_NAME
    void OnTextctrlidRichtexttabletemplateeditorParaStyleNameSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_TEXTCTRLID_RICHTEXTTABLETEMPLATEEDITOR_PARA_STYLE_NAME
    void OnTextctrlidRichtexttabletemplateeditorParaStyleNameTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TEXTCTRLID_RICHTEXTTABLETEMPLATEEDITOR_PARA_STYLE_NAME
    void OnTextctrlidRichtexttabletemplateeditorParaStyleNameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_PARA_ATTR
    void OnRichtexttabletemplateeditorSetParaAttrClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_SET_PARA_ATTR
    void OnRichtexttabletemplateeditorSetParaAttrUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_PARA_ATTR
    void OnRichtexttabletemplateeditorClearParaAttrClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_PARA_ATTR
    void OnRichtexttabletemplateeditorClearParaAttrUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_OK
    void OnOkUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextTableTemplateEditor event handler declarations

////@begin wxRichTextTableTemplateEditor member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextTableTemplateEditor member function declarations

////@begin wxRichTextTableTemplateEditor member variables
    wxListBox* m_commandListBox;
    wxButton* m_addButton;
    wxRichTextCtrl* m_previewCtrl;
    wxCheckBox* m_previewSelectionOnly;
    wxTextCtrl* m_tableAttrDescrCtrl;
    wxCheckBox* m_collapseBordersCtrl;
    wxTextCtrl* m_statusCtrl;
    wxTextCtrl* m_sampleTextCtrl;
    wxPanel* m_commandPanel;
    wxComboBox* m_fromColCtrl;
    wxComboBox* m_toColCtrl;
    wxComboBox* m_fromRowCtrl;
    wxComboBox* m_toRowCtrl;
    wxChoice* m_formatModeCtrl;
    wxChoice* m_borderModeCtrl;
    wxTextCtrl* m_cellAttrDescrCtrl;
    wxComboBox* m_cmdParagraphStyleNameCtrl;
    wxTextCtrl* m_paraAttrDescrCtrl;
    wxStdDialogButtonSizer* m_stdButtonSizer;
    /// Control identifiers
    enum {
        ID_RICHTEXTTABLETEMPLATEEDITOR = 11000,
        ID_RICHTEXTTABLETEMPLATEEDITOR_COMMANDS = 11001,
        ID_RICHTEXTTABLETEMPLATEEDITOR_ADD = 11002,
        ID_RICHTEXTTABLETEMPLATEEDITOR_DELETE = 11003,
        ID_RICHTEXTTABLETEMPLATEEDITOR_RENAME = 11004,
        ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEUP = 11005,
        ID_RICHTEXTTABLETEMPLATEEDITOR_MOVEDOWN = 11006,
        ID_RICHTEXTTABLETEMPLATEEDITOR_PREVIEW = 11007,
        ID_RICHTEXTTABLETEMPLATEEDITOR_PREVIEW_COMMAND_ONLY = 11008,
        ID_RICHTEXTTABLETEMPLATEEDITOR_NOTEBOOK = 11009,
        ID_RICHTEXTTABLETEMPLATEEDITOR_TEMPLATE_PANEL = 11010,
        ID_RICHTEXTTABLETEMPLATEEDITOR_NAME = 11011,
        ID_RICHTEXTTABLETEMPLATEEDITOR_DESCRIPTION = 11012,
        ID_RICHTEXTTABLETEMPLATEEDITOR_SET_DEFAULT_CELL_ATTR = 11013,
        ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_DEFAULT_CELL_ATTR = 11014,
        ID_RICHTEXTTABLETEMPLATEEDITOR_TABLE_ATTRIBUTES_DESCR = 11015,
        ID_RICHTEXTTABLETEMPLATEEDITOR_COLLAPSE_BORDERS = 11016,
        ID_RICHTEXTTABLETEMPLATEEDITOR_STATUS = 11019,
        ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_PANEL = 11020,
        ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_COL_COUNT = 11021,
        ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_ROW_COUNT = 11022,
        ID_RICHTEXTTABLETEMPLATEEDITOR_SAMPLE_TEXT = 11023,
        ID_RICHTEXTTABLETEMPLATEEDITOR_COMMAND_PANEL = 11024,
        ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_COL = 11025,
        ID_RICHTEXTTABLETEMPLATEEDITOR_TO_COL = 11026,
        ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_COLUMNS = 11027,
        ID_RICHTEXTTABLETEMPLATEEDITOR_FROM_ROW = 11028,
        ID_RICHTEXTTABLETEMPLATEEDITOR_TO_ROW = 11029,
        ID_RICHTEXTTABLETEMPLATEEDITOR_ALL_ROWS = 11030,
        ID_RICHTEXTTABLETEMPLATEEDITOR_FORMAT_MODE = 11031,
        ID_RICHTEXTTABLETEMPLATEEDITOR_BORDER_MODE = 11032,
        ID_RICHTEXTTABLETEMPLATEEDITOR_SET_CELL_ATTR = 11033,
        ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_CELL_ATTR = 11034,
        ID_RICHTEXTTABLETEMPLATEEDITOR_CELL_ATTRIBUTES_DESCR = 11035,
        ID_TEXTCTRLID_RICHTEXTTABLETEMPLATEEDITOR_PARA_STYLE_NAME = 11036,
        ID_RICHTEXTTABLETEMPLATEEDITOR_SET_PARA_ATTR = 11037,
        ID_RICHTEXTTABLETEMPLATEEDITOR_CLEAR_PARA_ATTR = 11038,
        ID_RICHTEXTTABLETEMPLATEEDITOR_PARA_ATTRIBUTES_DESCR = 11039
    };
////@end wxRichTextTableTemplateEditor member variables
    static bool                     sm_showToolTips;
    bool                            m_editable;
    bool                            m_ignoreEvents;
    wxRichTextTableTemplate         m_template;
    wxRichTextTableTemplateManager* m_templateManager;
    wxRichTextStyleSheet*           m_styleSheet;
    int                             m_currentCmd;
    wxString                        m_originalName;
};

#undef wxStdDialogButtonSizer

#endif
    // _RICHTEXTTABLETEMPLATEDIALOG_H_
