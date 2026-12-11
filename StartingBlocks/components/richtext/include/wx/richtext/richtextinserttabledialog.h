/////////////////////////////////////////////////////////////////////////////
// Name:        include/wx/richtext/richtextinserttabledialog.h
// Purpose:     A dialog for inserting a table into a rich text control.
// Author:      Julian Smart
// Modified by: 
// Created:     04/09/2013 10:23:54
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTINSERTTABLEDIALOG_H_
#define _RICHTEXTINSERTTABLEDIALOG_H_

#include "wx/dialog.h"
#include "wx/richtext/richtexttabletemplate.h"
#include "wx/richtext/richtextuicustomization.h"
#include "../../include/uiutils/scrollingdialog.h"

class wxStdDialogButtonSizerEx;
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/spinctrl.h"
#include "wx/statline.h"
////@end includes

class WXDLLIMPEXP_RICHTEXT wxRichTextInsertTableDialogData: public wxObject
{
public:
    wxRichTextInsertTableDialogData() { Init(); }
    wxRichTextInsertTableDialogData(const wxRichTextInsertTableDialogData& data) { Init(); Copy(data); }

    void Init();
    void Copy(const wxRichTextInsertTableDialogData& data);
    void operator=(const wxRichTextInsertTableDialogData& data) { Copy(data); }
    bool operator==(const wxRichTextInsertTableDialogData& data) const;

    /// Sets the style sheet used for rendering the preview.
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { m_styleSheet = sheet; }

    /// Returns the style sheet used for rendering the preview.
    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }
    
    wxString                        m_name;
    int                             m_rows, m_cols;
    wxRichTextTableTemplate         m_template;
    wxRichTextTableTemplateFilter   m_filter;
    wxRichTextStyleSheet*           m_styleSheet;
    wxString                        m_data;
    wxString                        m_separator;
    bool                            m_breakAtNewLine;
    bool                            m_addBorders;
};

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxFlexGridSizer;
class wxBoxSizer;
class wxStdDialogButtonSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////!!!@begin control identifiers
#define SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_TITLE wxGetTranslation(wxT("Insert Table"))
#define SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_IDNAME ID_WXRICHTEXTINSERTTABLEDIALOG
#define SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_POSITION wxDefaultPosition
////!!!@end control identifiers

/*!
 * wxRichTextInsertTableDialog class declaration
 */

class wxRichTextInsertTableDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextInsertTableDialog )
    DECLARE_EVENT_TABLE()
    DECLARE_HELP_PROVISION()

public:
    /// Constructors
    wxRichTextInsertTableDialog();
    wxRichTextInsertTableDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTINSERTTABLEDIALOG_STYLE );

    /// Destructor
    ~wxRichTextInsertTableDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Set/get data
    void SetData(const wxRichTextInsertTableDialogData& data) { m_data = data; }
    const wxRichTextInsertTableDialogData& GetData() const { return m_data; }
    wxRichTextInsertTableDialogData& GetData() { return m_data; }

    /// Can the user edit the templates in the gallery, add and delete, etc.?
    void SetGalleryEditable(bool editable) { m_galleryEditable = editable; }
    bool GetGalleryEditable() const { return m_galleryEditable; }

    /// Set/get template manager for showing the gallery
    void SetTemplateManager(wxRichTextTableTemplateManager* manager) { m_templateManager = manager; }
    wxRichTextTableTemplateManager* GetTemplateManager() const { return m_templateManager; }

    /// Should we show tooltips?
    static bool ShowToolTips() { return sm_showToolTips; }

    /// Determines whether tooltips will be shown
    static void SetShowToolTips(bool show) { sm_showToolTips = show; }
    
    /// Fill the template control
    void FillTemplates();

////@begin wxRichTextInsertTableDialog event handler declarations

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTINSERTTABLEDIALOG_TEMPLATES
    void OnRichtextinserttabledialogTemplatesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTINSERTTABLEDIALOG_GALLERY
    void OnRichtextinserttabledialogGalleryClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTINSERTTABLEDIALOG_GALLERY
    void OnRichtextinserttabledialogGalleryUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextInsertTableDialog event handler declarations

////@begin wxRichTextInsertTableDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextInsertTableDialog member function declarations

////@begin wxRichTextInsertTableDialog member variables
    wxFlexGridSizer* m_flexGridSizer;
    wxTextCtrl* m_labelCtrl;
    wxStaticText* m_tableTemplateLabel;
    wxBoxSizer* m_gallerySizer;
    wxComboBox* m_templatesCtrl;
    wxTextCtrl* m_dataCtrl;
    wxComboBox* m_separatorCtrl;
    wxStdDialogButtonSizer* m_stdButtonSizer;
    /// Control identifiers
    enum {
        ID_WXRICHTEXTINSERTTABLEDIALOG = 10020,
        ID_RICHTEXTINSERTTABLEDIALOG_TABLE_LABEL = 10021,
        ID_RICHTEXTINSERTTABLEDIALOG_COLS = 10022,
        ID_RICHTEXTINSERTTABLEDIALOG_ROWS = 10023,
        ID_RICHTEXTINSERTTABLEDIALOG_BORDER = 10024,
        ID_RICHTEXTINSERTTABLEDIALOG_TEMPLATES = 10002,
        ID_RICHTEXTINSERTTABLEDIALOG_GALLERY = 10025,
        ID_RICHTEXTINSERTTABLEDIALOG_DATA_CTRL = 10001,
        ID_RICHTEXTINSERTTABLEDIALOG_SEPARATOR = 10000,
        ID_RICHTEXTINSERTTABLEDIALOG_BREAK_ROW_AT_LINELINE = 10003
    };
////@end wxRichTextInsertTableDialog member variables

    wxRichTextInsertTableDialogData m_data;
    wxRichTextTableTemplateManager* m_templateManager;
    bool                            m_galleryEditable;
    bool                            m_templateIsCustom;
    bool                            m_ignoreEvents;
    static bool                     sm_showToolTips;
};

#undef wxStdDialogButtonSizer

#endif
    // _RICHTEXTINSERTTABLEDIALOG_H_
