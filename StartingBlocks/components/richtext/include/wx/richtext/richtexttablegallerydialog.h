/////////////////////////////////////////////////////////////////////////////
// Name:        include/wx/richtext/richtexttablegallerydialog.h
// Purpose:     Shows previews of templates to apply to a new or existing
//              table.
// Author:      Julian Smart
// Modified by: 
// Created:     04/09/2013 11:16:32
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTTABLEGALLERYDIALOG_H_
#define _RICHTEXTTABLEGALLERYDIALOG_H_

#include "wx/dialog.h"
#include "wx/richtext/richtexttabletemplate.h"
#include "wx/richtext/richtextuicustomization.h"

/*!
 * Includes
 */

////@begin includes
#include "wx/richtext/richtextctrl.h"
#include "wx/statline.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxRichTextCheckListBox;
class wxBoxSizer;
class wxRichTextCtrl;
class wxStdDialogButtonSizer;
////@end forward declarations

class wxStdDialogButtonSizerEx;
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

/*!
 * Control identifiers
 */

////!!!@begin control identifiers
#define SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_TITLE wxGetTranslation(wxT("Table Template Gallery"))
#define SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_IDNAME ID_RICHTEXTTABLEGALLERYDIALOG
#define SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_POSITION wxDefaultPosition
////!!!@end control identifiers

/*!
 * wxRichTextTableGalleryDialog class declaration
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTableGalleryDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextTableGalleryDialog )
    DECLARE_EVENT_TABLE()
    DECLARE_HELP_PROVISION()

public:
    /// Constructors
    wxRichTextTableGalleryDialog();
    wxRichTextTableGalleryDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTTABLEGALLERYDIALOG_STYLE );

    /// Destructor
    ~wxRichTextTableGalleryDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Populates the list of templates
    void PopulateTemplateList(int select = -1);

    /// Shows the given template
    bool ShowTemplate(int n, bool showCustomTemplateDetails = true);

    /// Shows the given template
    bool ShowPreview(const wxRichTextTableTemplate& templ);

    /// Shows the given template
    bool ShowCustomTemplateDetails();
    
    /// Shows the name of the current gallery
    void ShowGalleryName();

    /// Clears the preview
    bool ClearPreview(const wxRichTextTableTemplate& templ);
    
    /// Updates the filter from the UI
    bool UpdateFilter();

    /// Shows the filter settings
    bool ShowFilter();

    /// Should we show tooltips?
    static bool ShowToolTips() { return sm_showToolTips; }

    /// Determines whether tooltips will be shown
    static void SetShowToolTips(bool show) { sm_showToolTips = show; }

    /// Can the user edit the templates in the gallery, add and delete, etc.?
    void SetGalleryEditable(bool editable) { m_galleryEditable = editable; }

    /// Can the user edit the templates in the gallery, add and delete, etc.?
    bool GetGalleryEditable() const { return m_galleryEditable; }

    /// Sets the template manager for showing the gallery
    void SetTemplateManager(wxRichTextTableTemplateManager* manager) { m_templateManager = manager; }

    /// Returns the template manager for showing the gallery.
    wxRichTextTableTemplateManager* GetTemplateManager() const { return m_templateManager; }

    /// Sets the style sheet used for rendering the preview.
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { m_styleSheet = sheet; }

    /// Returns the style sheet used for rendering the preview.
    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }
    
    /// Sets the name of the initial template to be shown.
    void SetInitialTemplateName(const wxString& name) { m_initialTemplateName = name; }

    /// Returns the name of the initial template to be shown.
    const wxString& GetInitialTemplateName() const { return m_initialTemplateName; }

    /// Returns the template selection after pressing OK.
    int GetTemplateIndex() const;

    /// Returns the template selection after pressing OK.
    wxRichTextTableTemplate GetTemplateSelection() const;

    /// Returns the pointer to the template selection in the current gallery.
    wxRichTextTableTemplate* GetTemplateSelectionPtr() const;

    /// Sets the initial, custom template
    void SetInitialCustomTemplate(const wxRichTextTableTemplate& templ);

    /// Whether the user has selected a custom template
    bool IsCustomTemplateSelected() const;

    /// Returns the current filter as chosen by the user.
    const wxRichTextTableTemplateFilter& GetFilter() const { return m_filter; }

    /// Sets the current filter.
    void SetFilter(const wxRichTextTableTemplateFilter& filter) { m_filter = filter; }

    /// Save if the gallery was modified
    virtual bool DoSaveIfModified();

    /// Save, showing the dialog if specified or necessary.
    virtual bool DoSave(bool alwaysShowDialog);

    /// Shows the attribute editing dialog and sets the attribute if successful
    bool ShowAttributeEditor(wxRichTextAttr* attr, bool forParagraphAttributes);

    void OnMenuEditTemplate(wxCommandEvent& event);
    void OnMenuDeleteTemplate(wxCommandEvent& event);
    void OnMenuAddTemplate(wxCommandEvent& event);
    void OnMenuClearTemplates(wxCommandEvent& event);
    void OnMenuRestoreDefaults(wxCommandEvent& event);
    void OnMenuCloneTemplate(wxCommandEvent& event);

    void OnMenuOpenGallery(wxCommandEvent& event);
    void OnMenuSaveGallery(wxCommandEvent& event);
    void OnMenuSaveAsGallery(wxCommandEvent& event);
    void OnMenuMergeGallery(wxCommandEvent& event);

    void OnUpdateMenuEditTemplate(wxUpdateUIEvent& event);
    void OnUpdateMenuDeleteTemplate(wxUpdateUIEvent& event);
    void OnUpdateMenuAddTemplate(wxUpdateUIEvent& event);
    void OnUpdateMenuClearTemplates(wxUpdateUIEvent& event);
    void OnUpdateMenuRestoreDefaults(wxUpdateUIEvent& event);
    void OnUpdateMenuCloneTemplate(wxUpdateUIEvent& event);

    void OnUpdateMenuOpenGallery(wxUpdateUIEvent& event);
    void OnUpdateMenuSaveGallery(wxUpdateUIEvent& event);
    void OnUpdateMenuSaveAsGallery(wxUpdateUIEvent& event);
    void OnUpdateMenuMergeGallery(wxUpdateUIEvent& event);

////@begin wxRichTextTableGalleryDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_MENU
    void OnRichtexttablegallerydialogMenuClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEGALLERYDIALOG_MENU
    void OnRichtexttablegallerydialogMenuUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_TEMPLATES
    void OnRichtexttablegallerydialogTemplatesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_CUSTOMISE
    void OnRichtexttablegallerydialogCustomiseClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEGALLERYDIALOG_CUSTOMISE
    void OnRichtexttablegallerydialogCustomiseUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_FILTER_LISTBOX
    void OnRichtexttablegallerydialogFilterListboxToggled( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_BOX_FORMATTING
    void OnRichtexttablegallerydialogBoxFormattingClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEGALLERYDIALOG_BOX_FORMATTING
    void OnRichtexttablegallerydialogBoxFormattingUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_PARA_FORMATTING
    void OnRichtexttablegallerydialogParaFormattingClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEGALLERYDIALOG_PARA_FORMATTING
    void OnRichtexttablegallerydialogParaFormattingUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEGALLERYDIALOG_TABLE_BOX_FORMATTING
    void OnRichtexttablegallerydialogTableBoxFormattingClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextTableGalleryDialog event handler declarations

////@begin wxRichTextTableGalleryDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextTableGalleryDialog member function declarations

////@begin wxRichTextTableGalleryDialog member variables
    wxStaticText* m_galleryName;
    wxButton* m_menuButton;
    wxListBox* m_templateListBox;
    wxRichTextCheckListBox* m_filterListBox;
    wxBoxSizer* m_previewSizer;
    wxRichTextCtrl* m_previewCtrl;
#if defined(__NONE__)
    wxTextCtrl* m_descriptionCtrl;
#endif
    wxBoxSizer* m_customiseSizer;
    wxListBox* m_regionsListBox;
    wxStdDialogButtonSizer* m_stdButtonSizer;
    /// Control identifiers
    enum {
        ID_RICHTEXTTABLEGALLERYDIALOG = 11500,
        ID_RICHTEXTTABLEGALLERYDIALOG_MENU = 11501,
        ID_RICHTEXTTABLEGALLERYDIALOG_TEMPLATES = 11502,
        ID_RICHTEXTTABLEGALLERYDIALOG_CUSTOMISE = 11503,
        ID_RICHTEXTTABLEGALLERYDIALOG_FILTER_LISTBOX = 11504,
        ID_RICHTEXTTABLEGALLERYDIALOG_PREVIEW = 11505,
        ID_RICHTEXTTABLEGALLERYDIALOG_DESCRIPTION = 11506,
        ID_RICHTEXTTABLEGALLERYDIALOG_REGIONS = 11507,
        ID_RICHTEXTTABLEGALLERYDIALOG_BOX_FORMATTING = 11508,
        ID_RICHTEXTTABLEGALLERYDIALOG_PARA_FORMATTING = 11509,
        ID_RICHTEXTTABLEGALLERYDIALOG_TABLE_BOX_FORMATTING = 11510
    };
////@end wxRichTextTableGalleryDialog member variables

    wxRichTextTableTemplateManager* m_templateManager;
    wxRichTextStyleSheet*           m_styleSheet;
    wxRichTextTableTemplateFilter   m_filter;
    wxRichTextTableTemplate         m_customTemplate;
    wxString                        m_initialTemplateName;
    bool                            m_galleryEditable;
    bool                            m_initialCustomTemplate;
    bool                            m_ignoreEvents;
    static bool                     sm_showToolTips;
};

#undef wxStdDialogButtonSizer

#define ID_RICHTEXTTABLEGALLERYDIALOG_MENU_ADD_TEMPLATE             1500
#define ID_RICHTEXTTABLEGALLERYDIALOG_MENU_DELETE_TEMPLATE          1501
#define ID_RICHTEXTTABLEGALLERYDIALOG_MENU_EDIT_TEMPLATE            1502
#define ID_RICHTEXTTABLEGALLERYDIALOG_MENU_CLONE_TEMPLATE           1509
#define ID_RICHTEXTTABLEGALLERYDIALOG_MENU_RESTORE_DEFAULTS         1503
#define ID_RICHTEXTTABLEGALLERYDIALOG_MENU_CLEAR_TEMPLATES          1504

#define ID_RICHTEXTTABLEGALLERYDIALOG_MENU_OPEN_GALLERY             1505
#define ID_RICHTEXTTABLEGALLERYDIALOG_MENU_SAVE_GALLERY             1506
#define ID_RICHTEXTTABLEGALLERYDIALOG_MENU_SAVE_AS_GALLERY          1507
#define ID_RICHTEXTTABLEGALLERYDIALOG_MENU_MERGE_GALLERY            1508

#endif
    // _RICHTEXTTABLEGALLERYDIALOG_H_
