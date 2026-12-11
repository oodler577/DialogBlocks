/////////////////////////////////////////////////////////////////////////////
// Name:        richtextsymbolhighlight.h
// Purpose:     Manages definitions determining how characters/objects are
//              highlighted in an editor.
// Author:      Julian Smart
// Modified by:
// Created:     2013-01-29
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _ANTHEMION_RICHTEXTSYMBOLHIGHLIGHT_H_
#define _ANTHEMION_RICHTEXTSYMBOLHIGHLIGHT_H_

#include "wx/dynarray.h"
#include "wx/hashmap.h"
#include "wx/richtext/richtextbuffer.h"
#include "wx/htmllbox.h"
#include "uiutils/uicustomization.h"
#include "uiutils/scrollingdialog.h"

class wxDataInputStreamEx;
class wxDataStreamHelper;

/*!
    @class wxRichTextSymbolHighlightDefinition
    A symbol highlight def type: name, attributes etc.
 */

class wxRichTextSymbolHighlightDefinition: public wxObject
{
    DECLARE_CLASS(wxRichTextSymbolHighlightDefinition)
public:

    /// Ctors
    wxRichTextSymbolHighlightDefinition() { Init(); }
    wxRichTextSymbolHighlightDefinition(const wxRichTextSymbolHighlightDefinition& def) { Copy(def); }
    wxRichTextSymbolHighlightDefinition(const wxString& name, const wxString& symbol, const wxRichTextAttr& attr,
        const wxString& descr = wxEmptyString, bool locked = false);
    
    void Init();

    void operator=(const wxRichTextSymbolHighlightDefinition& def) { Copy(def); }
    void Copy(const wxRichTextSymbolHighlightDefinition& def);
    bool operator==(const wxRichTextSymbolHighlightDefinition& def) const;

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetSymbol() const { return m_symbol; }
    void SetSymbol(const wxString& symbol) { m_symbol = symbol; }

    const wxString& GetReplacementSymbol() const { return m_replacementSymbol; }
    void SetReplacementSymbol(const wxString& replacementSymbol) { m_replacementSymbol = replacementSymbol; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& description) { m_description = description; }

    const wxRichTextAttr& GetAttr() const { return m_attributes; }
    wxRichTextAttr& GetAttr() { return m_attributes; }
    void SetAttr(const wxRichTextAttr& attr) { m_attributes = attr; }

    const wxRichTextAttr& GetContentAttr() const { return m_contentAttributes; }
    wxRichTextAttr& GetContentAttr() { return m_contentAttributes; }
    void SetContentAttr(const wxRichTextAttr& attr) { m_contentAttributes = attr; }

    /// Whether locked for renaming/deletion. But allows changing the attribute.
    bool IsLocked() const { return m_locked; }
    void SetLocked(bool locked) { m_locked = locked; }

    bool IsEnabled() const { return m_enabled; }
    void SetEnabled(bool enabled) { m_enabled = enabled; }

    /// Whether this object can participate in virtual attribute modification.
    /// Special objects can't.
    bool CanModifyVirtualAttributes() const { return m_canModifyVirtualAttributes; }
    void SetCanModifyVirtualAttributes(bool b) { m_canModifyVirtualAttributes = b; }

    bool IsReplacementSymbolEnabled() const { return m_replacementSymbolEnabled; }
    void SetReplacementSymbolEnabled(bool enabled) { m_replacementSymbolEnabled = enabled; }

    bool IsContentAttrEnabled() const { return m_contentAttrEnabled; }
    void SetContentAttrEnabled(bool enabled) { m_contentAttrEnabled = enabled; }

public:
    wxString        m_name;
    wxString        m_symbol;
    wxString        m_replacementSymbol; // for when we implement virtual text
    wxString        m_description;
    bool            m_locked;
    bool            m_enabled;
    bool            m_replacementSymbolEnabled;
    bool            m_canModifyVirtualAttributes;
    wxRichTextAttr  m_attributes;
    // Attributes that may be used to highlight referenced content, e.g. for comments
    wxRichTextAttr  m_contentAttributes;
    bool            m_contentAttrEnabled;
};

WX_DECLARE_OBJARRAY(wxRichTextSymbolHighlightDefinition, wxRichTextSymbolHighlightDefinitionArray);

/*!
    @class wxRichTextSymbolHighlightManager
    Manages symbol visualisation definitions.
 */

WX_DECLARE_STRING_HASH_MAP(int, wxRichTextSymbolHighlightHashMap);

class wxRichTextSymbolHighlightManager: public wxEvtHandler
{
    DECLARE_CLASS(wxRichTextSymbolHighlightManager)
 public:
    /// Ctors
    wxRichTextSymbolHighlightManager(const wxRichTextSymbolHighlightManager& manager) { Init(); Copy(manager); }
    wxRichTextSymbolHighlightManager() { Init(); }
    ~wxRichTextSymbolHighlightManager();

    void Init();

    void Copy(const wxRichTextSymbolHighlightManager& manager);
    void operator=(const wxRichTextSymbolHighlightManager& manager) { Copy(manager); }

/// Overrides

//// Event handlers
    
//// Accessors

    const wxRichTextSymbolHighlightDefinitionArray& GetHighlightDefinitions() const { return m_definitions; }
    wxRichTextSymbolHighlightDefinitionArray& GetHighlightDefinitions() { return m_definitions; }

/// Operations

    /// Delete all defs
    void Clear();

    /// Add a def type
    void AddHighlightDefinition(const wxRichTextSymbolHighlightDefinition& highlightDefinition) { m_definitions.Add(highlightDefinition); }
    
    /// Remove a def type
    void RemoveHighlightDefinition(const wxString& name);

    /// Remove a def type by index
    void RemoveHighlightDefinition(int idx);
    
    /// Find a def type
    int FindHighlightDefinition(const wxString& name) const;

    /// Does this definitions exist?
    bool Exists(const wxString& name) const { return wxNOT_FOUND != FindHighlightDefinition(name); }

    /// Find a def type pointer by symbol.
    wxRichTextSymbolHighlightDefinition* FindHighlightDefinitionBySymbol(const wxString& symbol) const;

    /// Find a def type pointer by name.
    wxRichTextSymbolHighlightDefinition* FindHighlightDefinitionByName(const wxString& name) const;

    /// Get the definition for the given index
    wxRichTextSymbolHighlightDefinition* GetHighlightDefinition(size_t idx) { return & (m_definitions[idx]); }

    /// Get the number of definitions
    int GetCount() const { return (int) m_definitions.GetCount(); }

    /// Sort
    void Sort();

    /// Update the hash map
    void Hash();

    /// Get instance of the manager, assuming only one of them at a time.
    static wxRichTextSymbolHighlightManager* Get() { return sm_manager; }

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
    wxRichTextSymbolHighlightDefinitionArray    m_definitions;
    bool                                        m_modified;
    wxRichTextSymbolHighlightHashMap            m_hashMap;
    wxRichTextSymbolHighlightHashMap            m_hashMapNames;
    static wxRichTextSymbolHighlightManager*    sm_manager;
};

/*!
    @class wxRichTextSymbolHighlightListBox
    Shows the symbol highlight definitions.
 */

class wxRichTextSymbolHighlightListBox: public wxHtmlListBox
{
    DECLARE_CLASS(wxRichTextSymbolHighlightListBox)
    DECLARE_EVENT_TABLE()

public:
    wxRichTextSymbolHighlightListBox(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize, long style = 0);
    ~wxRichTextSymbolHighlightListBox();

    /// Returns the HTML for this item
    virtual wxString OnGetItem(size_t n) const;

    /// Associates the control with a list of icons
    void SetManager(wxRichTextSymbolHighlightManager* manager) { m_manager = manager; }
    wxRichTextSymbolHighlightManager* GetManager() const { return m_manager; }

    // Get definition for index
    wxRichTextSymbolHighlightDefinition* GetDefinition(size_t i) const ;

    /// Updates the list, for example if the definition list changed
    void UpdateDefinitions();

    /// Detect checkbox clicks
    void OnLeftDown(wxMouseEvent& event);

private:

    wxRichTextSymbolHighlightManager*   m_manager;
    static int                          sm_usageCount;
};


/*!
 * wxRichTextSymbolHighlightPropertiesDialog class declaration
 */

////@begin forward declarations
class wxFlexGridSizer;
class wxRichTextCtrl;
////@end forward declarations

////@begin control identifiers
#define SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_TITLE _("Symbol Highlight Properties")
#define SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_IDNAME ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG
#define SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_POSITION wxDefaultPosition
////@end control identifiers

class wxRichTextSymbolHighlightPropertiesDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextSymbolHighlightPropertiesDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextSymbolHighlightPropertiesDialog();
    wxRichTextSymbolHighlightPropertiesDialog( const wxRichTextSymbolHighlightDefinition& def, wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_STYLE );

    /// Creation
    bool Create( const wxRichTextSymbolHighlightDefinition& def, wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_STYLE );

    /// Destructor
    ~wxRichTextSymbolHighlightPropertiesDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    void SetDefinition(const wxRichTextSymbolHighlightDefinition& def) { m_definition = def; }
    wxRichTextSymbolHighlightDefinition& GetDefinition() { return m_definition; }
    const wxRichTextSymbolHighlightDefinition& GetDefinition() const { return m_definition; }

    virtual bool TransferDataToWindow();
    
    void UpdatePreview();

////@begin wxRichTextSymbolHighlightPropertiesDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_NAME
    void OnRichtextsymbolhighlightpropertiesdialogNameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL
    void OnRichtextsymbolhighlightpropertiesdialogSymbolTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL
    void OnRichtextsymbolhighlightpropertiesdialogSymbolUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL_SET
    void OnRichtextsymbolhighlightpropertiesdialogSymbolSetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL_SET
    void OnRichtextsymbolhighlightpropertiesdialogSymbolSetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL
    void OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL
    void OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL_SET
    void OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolSetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL_SET
    void OnRichtextsymbolhighlightpropertiesdialogReplacementSymbolSetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_ATTRIBUTES
    void OnRichtextsymbolhighlightpropertiesdialogSetAttributesClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_ATTRIBUTES
    void OnRichtextsymbolhighlightpropertiesdialogResetAttributesClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_CONTENT_ATTRIBUTES
    void OnRichtextsymbolhighlightpropertiesdialogSetContentAttributesClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_CONTENT_ATTRIBUTES
    void OnRichtextsymbolhighlightpropertiesdialogSetContentAttributesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_CONTENT_ATTRIBUTES
    void OnRichtextsymbolhighlightpropertiesdialogResetContentAttributesClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_CONTENT_ATTRIBUTES
    void OnRichtextsymbolhighlightpropertiesdialogResetContentAttributesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextSymbolHighlightPropertiesDialog event handler declarations

////@begin wxRichTextSymbolHighlightPropertiesDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextSymbolHighlightPropertiesDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextSymbolHighlightPropertiesDialog member variables
    wxTextCtrl* m_highlightNameCtrl;
    wxTextCtrl* m_symbolCtrl;
    wxTextCtrl* m_replacementSymbolCtrl;
    wxFlexGridSizer* m_styleButtonSizer;
    wxButton* m_setContentStyle;
    wxButton* m_resetContentStyle;
    wxRichTextCtrl* m_previewCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG = 1000,
        ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_NAME = 1001,
        ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL = 1005,
        ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SYMBOL_SET = 1006,
        ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL = 1002,
        ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_REPLACEMENT_SYMBOL_SET = 1007,
        ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_ATTRIBUTES = 1003,
        ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_ATTRIBUTES = 1008,
        ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_SET_CONTENT_ATTRIBUTES = 1009,
        ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_RESET_CONTENT_ATTRIBUTES = 1010,
        ID_RICHTEXTSYMBOLHIGHLIGHTPROPERTIESDIALOG_PREVIEW = 1004
    };
////@end wxRichTextSymbolHighlightPropertiesDialog member variables

    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;

    wxRichTextSymbolHighlightDefinition m_definition;
    bool                                m_ignoreUpdates;
};

#endif
    // _ANTHEMION_RICHTEXTSYMBOLHIGHLIGHT_H_

