/////////////////////////////////////////////////////////////////////////////
// Name:        richtextpagesize.h
// Purpose:     Manages page size definitions for creating fixed-layout pages.
// Author:      Julian Smart
// Modified by:
// Created:     2013-02-15
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _ANTHEMION_RICHTEXTPAGESIZE_H_
#define _ANTHEMION_RICHTEXTPAGESIZE_H_

#include "wx/dynarray.h"
#include "wx/richtext/richtextbuffer.h"
#include "wx/htmllbox.h"
#include "uiutils/uicustomization.h"
#include "imageutils/imageblock.h"
#include "thumbnail/cachedimagebrowser.h"
#include "uiutils/scrollingdialog.h"

class wxPageSizeColourSwatch;
class wxColourSwatch;

class wxDataInputStreamEx;
class wxDataStreamHelper;

/*!
    @class wxRichTextPageSizeDefinition
    Allows quick access to various page sizes.
 */

class wxRichTextPageSizeDefinition: public wxObject
{
    DECLARE_CLASS(wxRichTextPageSizeDefinition)
public:

    /// Ctors
    wxRichTextPageSizeDefinition() { Init(); }
    wxRichTextPageSizeDefinition(const wxRichTextPageSizeDefinition& def) { Copy(def); }
    wxRichTextPageSizeDefinition(const wxString& name, const wxString& width, const wxString& height,
        const wxString& descr = wxEmptyString, bool locked = false);
    
    void Init();

    void operator=(const wxRichTextPageSizeDefinition& def) { Copy(def); }
    void Copy(const wxRichTextPageSizeDefinition& def);
    bool operator==(const wxRichTextPageSizeDefinition& def) const;

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetWidth() const { return m_width; }
    void SetWidth(const wxString& width) { m_width = width; }

    const wxString& GetHeight() const { return m_height; }
    void SetHeight(const wxString& height) { m_height = height; }

    const wxString& GetMargin() const { return m_margin; }
    void SetMargin(const wxString& margin) { m_margin = margin; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& description) { m_description = description; }

    /// Whether locked for renaming/deletion. But allows changing the attribute.
    bool IsLocked() const { return m_locked; }
    void SetLocked(bool locked) { m_locked = locked; }

    bool IsEnabled() const { return m_enabled; }
    void SetEnabled(bool enabled) { m_enabled = enabled; }

    bool GetUseBackgroundImage() const { return m_useBackgroundImage; }
    void SetUseBackgroundImage(bool b) { m_useBackgroundImage = b; }

    const wxImageBlock& GetBackgroundImage() const { return m_backgroundImage; }
    void SetBackgroundImage(const wxImageBlock& image) { m_backgroundImage = image; }

public:
    wxString        m_name;
    wxString        m_width;
    wxString        m_height;
    wxString        m_margin;
    wxImageBlock    m_backgroundImage;
    bool            m_useBackgroundImage;
    wxString        m_description;
    bool            m_locked;
    bool            m_enabled;
};

WX_DECLARE_OBJARRAY(wxRichTextPageSizeDefinition, wxRichTextPageSizeDefinitionArray);

/*!
    @class wxRichTextPageSizeManager
    Manages page sizes.
 */

class wxRichTextPageSizeManager: public wxEvtHandler
{
    DECLARE_CLASS(wxRichTextPageSizeManager)
 public:
    /// Ctors
    wxRichTextPageSizeManager(const wxRichTextPageSizeManager& manager) { Init(); Copy(manager); }
    wxRichTextPageSizeManager() { Init(); }
    ~wxRichTextPageSizeManager();

    void Init();

    void Copy(const wxRichTextPageSizeManager& manager);
    void operator=(const wxRichTextPageSizeManager& manager) { Copy(manager); }

/// Overrides

//// Event handlers
    
//// Accessors

    const wxRichTextPageSizeDefinitionArray& GetPageSizeDefinitions() const { return m_definitions; }
    wxRichTextPageSizeDefinitionArray& GetPageSizeDefinitions() { return m_definitions; }

/// Operations

    /// Delete all defs
    void Clear();

    /// Add all standard definitions
    void AddStandardDefinitions();

    /// Add a def type
    void AddPageSizeDefinition(const wxRichTextPageSizeDefinition& def) { m_definitions.Add(def); }
    
    /// Remove a def type
    void RemovePageSizeDefinition(const wxString& name);

    /// Remove a def type by index
    void RemovePageSizeDefinition(int idx);
    
    /// Find a def type
    int FindPageSizeDefinition(const wxString& name) const;

    /// Get the definition for the given index
    wxRichTextPageSizeDefinition* GetPageSizeDefinition(size_t idx) { return & (m_definitions[idx]); }

    /// Get the number of definitions
    int GetCount() const { return (int) m_definitions.GetCount(); }

    /// Sort
    void Sort();

    /// Get instance of the manager, assuming only one of them at a time.
    static wxRichTextPageSizeManager* Get() { return sm_manager; }

    /// Set/get modified flag
    bool IsModified() const { return m_modified; }
    void SetModified(bool mod) { m_modified = mod; }

    /// Load def definitions
    virtual bool Load(wxInputStream& stream);
    virtual bool Load(const wxString& filename);

    /// Save def definitions
    virtual bool Save(wxOutputStream& stream);
    virtual bool Save(const wxString& filename);

//// Implementation

protected:
    wxRichTextPageSizeDefinitionArray    m_definitions;
    bool                                 m_modified;
    static wxRichTextPageSizeManager*    sm_manager;
};

#if 0

/*!
    @class wxRichTextPageSizeListBox
    Shows the symbol highlight definitions.
 */

class wxRichTextPageSizeListBox: public wxHtmlListBox
{
    DECLARE_CLASS(wxRichTextPageSizeListBox)
    DECLARE_EVENT_TABLE()

public:
    wxRichTextPageSizeListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
    ~wxRichTextPageSizeListBox();

    /// Returns the HTML for this item
    virtual wxString OnGetItem(size_t n) const;

    /// Associates the control with a list of icons
    void SetManager(wxRichTextPageSizeManager* manager) { m_manager = manager; }
    wxRichTextPageSizeManager* GetManager() const { return m_manager; }

    // Get definition for index
    wxRichTextPageSizeDefinition* GetDefinition(size_t i) const ;

    /// Updates the list, for example if the definition list changed
    void UpdateDefinitions();

    /// Detect checkbox clicks
    void OnLeftDown(wxMouseEvent& event);

private:

    wxRichTextPageSizeManager*   m_manager;
    static int                          sm_usageCount;
};

#endif

/*!
 * wxRichTextPageSizeDialog class declaration
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTPAGESIZEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTPAGESIZEDIALOG_TITLE _("Page Sizes")
#define SYMBOL_WXRICHTEXTPAGESIZEDIALOG_IDNAME ID_RICHTEXTPAGESIZEDIALOG
#define SYMBOL_WXRICHTEXTPAGESIZEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTPAGESIZEDIALOG_POSITION wxDefaultPosition
////@end control identifiers

class wxRichTextPageSizeDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextPageSizeDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextPageSizeDialog();
    wxRichTextPageSizeDialog( wxRichTextPageSizeManager* manager, wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTPAGESIZEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTPAGESIZEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTPAGESIZEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTPAGESIZEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTPAGESIZEDIALOG_STYLE );

    /// Creation
    bool Create( wxRichTextPageSizeManager* manager, wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTPAGESIZEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTPAGESIZEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTPAGESIZEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTPAGESIZEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTPAGESIZEDIALOG_STYLE );

    /// Destructor
    ~wxRichTextPageSizeDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    void SetManager(wxRichTextPageSizeManager* manager) { m_manager = manager; }
    wxRichTextPageSizeManager* GetManager() const { return m_manager; }

    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();
    
    wxRichTextPageSizeDefinition* GetSelectedDefinition() const;

    bool ShowDefinition(int i);
    bool SaveCurrentDefinition();
    void FillDefinitionList();

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    void SetImageBrowserSettings(wxImageBrowserSettings* settings) { m_imageBrowserSettings = settings; }
    wxImageBrowserSettings* GetImageBrowserSettings() const { return m_imageBrowserSettings; }
    
    void SetUseStandardFileDialog(bool b) { m_useStandardFileDialog = b; }
    bool GetUseStandardFileDialog() const { return m_useStandardFileDialog; }

    virtual wxString GetBitmapFilename(wxWindow* parent, wxColourSwatch* swatch); // override to show different image browser

////@begin wxRichTextPageSizeDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTPAGESIZEDIALOG_LISTBOX
    void OnRichtextpagesizedialogListboxSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_WIDTH
    void OnRichtextpagesizedialogWidthTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_WIDTH
    void OnRichtextpagesizedialogWidthUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_HEIGHT
    void OnRichtextpagesizedialogHeightTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_HEIGHT
    void OnRichtextpagesizedialogHeightUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_MARGIN
    void OnRichtextpagesizedialogMarginTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_MARGIN
    void OnRichtextpagesizedialogMarginUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_USE_BACKGROUND_IMAGE
    void OnRichtextpagesizedialogUseBackgroundImageUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_BACKGROUND_IMAGE
    void OnRichtextpagesizedialogBackgroundImageUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTPAGESIZEDIALOG_DESCRIPTION
    void OnRichtextpagesizedialogDescriptionTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_DESCRIPTION
    void OnRichtextpagesizedialogDescriptionUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPAGESIZEDIALOG_ADD
    void OnRichtextpagesizedialogAddClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPAGESIZEDIALOG_DELETE
    void OnRichtextpagesizedialogDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_DELETE
    void OnRichtextpagesizedialogDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTPAGESIZEDIALOG_RESET
    void OnRichtextpagesizedialogResetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTPAGESIZEDIALOG_RESET
    void OnRichtextpagesizedialogResetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextPageSizeDialog event handler declarations

////@begin wxRichTextPageSizeDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextPageSizeDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextPageSizeDialog member variables
    wxListBox* m_pageSizeList;
    wxTextCtrl* m_pageWidth;
    wxTextCtrl* m_pageHeight;
    wxTextCtrl* m_pageMargin;
    wxCheckBox* m_useBackgroundImageCtrl;
    wxPageSizeColourSwatch* m_backgroundColourSwatch;
    wxTextCtrl* m_descriptionCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTPAGESIZEDIALOG = 10068,
        ID_RICHTEXTPAGESIZEDIALOG_LISTBOX = 10069,
        ID_RICHTEXTPAGESIZEDIALOG_WIDTH = 10070,
        ID_RICHTEXTPAGESIZEDIALOG_HEIGHT = 10071,
        ID_RICHTEXTPAGESIZEDIALOG_MARGIN = 10076,
        ID_RICHTEXTPAGESIZEDIALOG_USE_BACKGROUND_IMAGE = 10082,
        ID_RICHTEXTPAGESIZEDIALOG_BACKGROUND_IMAGE = 10083,
        ID_RICHTEXTPAGESIZEDIALOG_DESCRIPTION = 10072,
        ID_RICHTEXTPAGESIZEDIALOG_ADD = 10073,
        ID_RICHTEXTPAGESIZEDIALOG_DELETE = 10074,
        ID_RICHTEXTPAGESIZEDIALOG_RESET = 10075
    };
////@end wxRichTextPageSizeDialog member variables

    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;
    wxRichTextPageSizeManager* m_manager;
    
    bool            m_ignoreUpdates;
    int             m_currentItem;

    /// Allows calling app to set different method of loading/saving settings.
    wxImageBrowserSettings* m_imageBrowserSettings;
    
    bool m_useStandardFileDialog;
};

#endif
    // _ANTHEMION_RICHTEXTPAGESIZE_H_

