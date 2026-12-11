/////////////////////////////////////////////////////////////////////////////
// Name:        wbpropeditor.h
// Purpose:     Property editor
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-11
// RCS-ID:      $Id: wbpropeditor.h,v 1.11 2008/01/25 14:25:27 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_PROPEDITOR_H_
#define _WB_PROPEDITOR_H_

#include "symbols.h"
#include "propertyeditor/wbproperty.h"
#include "wbproxy.h"
#include "uiutils/besttoolbar.h"

#if wbUSE_PROPERTYGRID

#include "wx/propgrid/propgrid.h"
/*
class wxPropertyGrid;
class wxPropertyGridManager;
class wxPropertyGridEvent;
class wxPropertyContainerMethods;
class wxPropertyGridState;
class wxPGId;
class wxPGProperty;
*/

#else
#include "wx/grid.h"
class wbPropertyEditorGrid;
#endif

class WXDLLEXPORT wxHtmlWindow;
class WXDLLEXPORT wxNotebookEvent;

class heTextEditorView;

#define wbPE_NO_MARGINS 0x0020

/*!
 * A container window for the property editor.
 */

class wbPropertyEditor: public wxPanel
{
    DECLARE_CLASS(wbPropertyEditor)
  public:
    wbPropertyEditor(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);
    ~wbPropertyEditor();

// Event handlers

    //void OnSize(wxSizeEvent& event);

    /// Handles detailed editing event.
    void OnEditDetails(wxCommandEvent& event);

    /// Handles detailed editing update event.
    void OnUpdateEditDetails(wxUpdateUIEvent& event);

#if wbUSE_PROPERTYGRID
    /// Intercept property button click event.
    void OnPropertyGridChange(wxPropertyGridEvent& event);

    /// Intercept property data change event.
    void OnPropertyGridButtonClick(wxCommandEvent& event);

    /// Intercept selection event.
    void OnSelectProperty(wxPropertyGridEvent& event);

    /// Intercept double-click event.
    void OnDClickProperty(wxPropertyGridEvent& event);

    /// Intercept collapse/expand
    void OnExpand(wxPropertyGridEvent& event);

    /// On idle processing
    void OnIdle(wxIdleEvent& event);
#else
    /// Intercept selection event.
    void OnSelectCell(wxGridEvent& event);

    /// Intercept cell data change event.
    void OnChangeCell(wxGridEvent& event);

    /// Double-click to show specialised editor.
    void OnDClickCell(wxGridEvent& event);

    /// Left-click
    void OnLClickCell(wxGridEvent& event);

	/// Intercept editor creation event. We should now
	/// mark the document as modified so we can be sure
	/// to save any edits which might be in progress.
	void OnEditorCreated(wxGridEditorCreatedEvent& event);
#endif

    /// The user changed the colour scheme
    void OnSysChangeColour(wxSysColourChangedEvent& event);

// Operations

    /// Creates the controls
    void CreateControls(wxWindow* parent);

    /// Clear grid editor
    void ClearEditor();

    /// Finish any edits
    void FinishEditing();

    /// Set up colours
    static void SetupColours(bool notifyObjects = true);

    /// Can we edit the details of the selected property?
    bool CanEditDetails();
    bool CanEditDetails(wbProperty* prop);

    /// Edit the details of this cell appropriately.
    bool EditDetails(wxWindow* parent);

    /// Shows the proxy
    void ShowProxy(wbProxy* proxy);

    /// Updates the proxy display, assuming it was already displayed.
    void UpdateProxy(bool valueOnly = true);

    /// Display the attribute
    bool DisplayProperty(wbProperty* prop, bool valueOnly);

    /// Display the proxy's English description
    void ShowProxyDescription(wbProxy* proxy);

    /// Display attribute value (value only)
    bool DisplayProperty(wbProperty* prop) { return DisplayProperty(prop, true); }

    /// Edit the default property
    bool EditDefaultProperty(wbProxy* proxy);

    /// Determine background colour for this property.
    void DeterminePropertyColour(wbProperty* prop, wxColour& colour);

    /// Update the title at the top of the property editor
    void UpdateTitle();

    /// Cancel any delayed value display
    void CancelDelayedUpdate() { m_applyCellName = wxEmptyString; }

#if wbUSE_PROPERTYGRID
    /// Find the selected property
    wbProperty* FindSelectedProperty(wxPGProperty** row);

    /// Find the id for the given property
    wxPGProperty* FindPropertyId(wbProperty* prop);

    /// Find the full property name
    wxString GetFullPropertyName(wbProperty* prop) const;
#else
    /// Find the selected property
    wbProperty* FindSelectedProperty(int& row);

    /// Find the row for the property
    int FindRow(wbProperty* prop);

    /// Find the nth property
    wbProperty* FindProperty(int row);
#endif
    wbProperty* FindSelectedProperty();

    /// Apply the cell value to the property, and notify the
    /// proxy object.
    void ApplyCellValueToProperty(wbProperty* prop);

    /// Apply the cell value to the property, and notify the
    /// proxy object. This will be undoable.
    void ApplyPropertyValue(wbProxy* proxy, wbProperty* property, const wxVariant& variant);

    /// Find a mutually exclusive property that is on and should
    /// be switched off, when the given property is switched on.
    wbProperty* FindMutuallyExclusiveProperty(wbProperty* prop);

    /// Invoke image selection dialog.
    wxString InsertImage(wxWindow* parent, pmProject* project, const wxString& defaultValue);

    /// Show/hide the description control
    void ShowDescriptionWindow(bool show);

    /// Set the editor focus
    void SetEditorFocus();

    /// Create the sizer toolbar
    void CreateSizerToolBar();

    /// Create popup menus
    void CreatePopupMenus();

    /// Pop up the sizer menu
    void OnNewSizer(wxCommandEvent& event);

    /// Updates the new sizer button
    void OnUpdateNewElement(wxUpdateUIEvent& event);

// Accessors

#if wbUSE_PROPERTYGRID
    //// Returns the grid used as the attribute editor
    wxPropertyGridManager* GetAttributeEditorGridManager() { return m_attributeEditorGridManager; }
    wxPropertyGrid* GetAttributeEditorPropertyGrid() { return m_attributeEditorPropertyGrid; }

    wxPropertyGrid* GetAttributeEditorGrid() const;

#if wxCHECK_VERSION(2,9,0)
    wxPropertyGridInterface*
#else
    wxPropertyContainerMethods*
#endif
        GetAttributeEditorContainer() const;

    wxWindow* GetAttributeEditorWindow() const;

    wxPGProperty* AppendIn( wxPGProperty* id, wxPGProperty* property );
    //void SetPropertyValue(wxPGProperty* property, const wxString& value);
    void SetPropertyValue( wxPGProperty* id, const wxString& value );
    void SetPropertyValue( wxPGProperty* id, const wxVariant& value );

    const wxArrayString& GetCategories() const { return m_categories; }
    const wxArrayString& GetCategoryDisplayNames() const { return m_categoryDisplayNames; }
    void FindCategories();
    void AddCategory(const wxString& name, const wxString& displayName);
    wxString FindCategoryForDisplayName(const wxString& displayName) const;
    wxString FindDisplayNameForCategory(const wxString& name) const;
#else
    wbPropertyEditorGrid* GetAttributeEditorGrid() { return m_attributeEditorGrid; }
#endif

    /// Returns the title text control
    wxTextCtrl* GetElementTitleTextCtrl() { return m_elementTitleTextCtrl; }

    // Returns the optional toolbar with sizer-related commands
    wxBestToolBar* GetSizerToolBar() const { return m_sizerToolBar; }

    /// Returns the splitter window between the property grid and
    /// the description window.
    wxSplitterWindow* GetSplitterWindow() { return m_splitterWindow; }

    /// Returns the proxy
    wbProxy* GetProxy() { return m_proxy; }

    /// Sets the proxy
    void SetProxy(wbProxy* proxy) { m_proxy = proxy; }

    void SetTabbedEditorMode(bool mode) { m_tabbedMode = mode; }
    bool GetTabbedEditorMode() const { return m_tabbedMode; }

DECLARE_EVENT_TABLE()

protected:
#if wbUSE_PROPERTYGRID

    wxPropertyGridManager*  m_attributeEditorGridManager;
    wxPropertyGrid*         m_attributeEditorPropertyGrid;

    // List of top-level categories currently in use.
    wxArrayString           m_categories;
    // List of display names corresponding to the category names.
    // E.g. Class is shown as Class and Files
    wxArrayString           m_categoryDisplayNames;
    wxArrayInt              m_categoryExpanded;
#else
    wbPropertyEditorGrid*   m_attributeEditorGrid;
#endif
    wxHtmlWindow*           m_propertyDescriptionWindow;
    wxSplitterWindow*       m_splitterWindow;

    // Displays the title of the element being edited
    wxTextCtrl*             m_elementTitleTextCtrl;

    // Optional toolbar with sizer-related commands
    wxBestToolBar*          m_sizerToolBar;

    //  Popup sizer menu
    wxMenu*                 m_sizerMenu;

    // The proxy object being edited
    wbProxy*                m_proxy;

    // The last attribute edited
    wxString                m_lastAttribute;

    // Apply the value if this is non-empty
    wxString                m_applyCellName;

    // Background colours
    static wxColour         sm_normalColour;
    static wxColour         sm_darkColour;

#if !wbUSE_PROPERTYGRID
    static wxColour         sm_sizerColour;
    static wxColour         sm_styleColour;
    static wxColour         sm_dataVariableColour;
    static wxColour         sm_customisationColour;
    static wxColour         sm_eventSourcesColour;
#endif

    // Tabbed or by-category (single list) mode
    bool                    m_tabbedMode;

    // Have we been initialized before?
    bool                    m_contentInitialized;

    // List of active property editors
    static wxList           sm_propertyEditors;
};

#define wbID_ATTRIBUTE_EDITOR_TAG_COMBOBOX  2000
#define wbID_ATTRIBUTE_EDITOR_INSERT        2001
#define wbID_ATTRIBUTE_EDITOR_GRID          2002
#define wbID_ATTRIBUTE_EDITOR_DESCRIPTION   2003
#define wbID_ATTRIBUTE_EDITOR_EDIT_DETAILS  2004

#define wbID_AUTOCOMPLETE_START             4000
#define wbID_AUTOCOMPLETE_END               4100

#if !wbUSE_PROPERTYGRID

/*!
 * Attribute editor grid
 */

class wbPropertyEditorGrid: public wxGrid
{
DECLARE_CLASS(wbPropertyEditorGrid)
public:
    wbPropertyEditorGrid(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition,
        const wxSize& sz = wxDefaultSize, long style = wxWANTS_CHARS);

    /// Intercept size event.
    void OnSize(wxSizeEvent& event);

    void SetStretchableColumn(int which) { m_stretchableColumn = which; }
    int GetStretchableColumn() const { return m_stretchableColumn; }

    /// An array denoting which columns to display,
    /// and in what order.
    void SetColumnsToDisplay(wxArrayString& columns) { m_columnsToDisplay = columns; }
    wxArrayString& GetColumnsToDisplay() { return m_columnsToDisplay; }

    /// Use m_columnsToDisplay to set the label strings
    void DisplayLabels();

    /// Clear attributes
    bool ClearAttributes();

DECLARE_EVENT_TABLE()

private:
    int             m_stretchableColumn;
    wxArrayString   m_columnsToDisplay;
};

/*!
 * Use a single-line text control.
 */

class wbGridCellTextEditor: public wxGridCellTextEditor
{
public:
    virtual void Create(wxWindow* parent, wxWindowID id,
        wxEvtHandler* evtHandler);
};

#define wbGRID_VALUE_STRING wxT("singlelinestring")

#endif

// Utility functions

/// Translate the value to one which can be edited in a single-line
/// text control
wxString wbConvertToSingleText(const wxString& value);

/// Translate back to 'real' characters, i.e. newlines are real
/// newlines.
wxString wbConvertToMultilineText(const wxString& value);

//----------------------------------------------------------------------------
// wbMultiLineTextEditor
//----------------------------------------------------------------------------

class wbMultiLineTextEditor: public wxDialog
{
public:
    // constructors and destructors
    wbMultiLineTextEditor( wxWindow *parent, wxWindowID id, const wxString &title,
        const wxString& msg,
        const wxString& value,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER );

    void Init();
    
    bool AddControls(wxWindow* parent, const wxString& msg);

    bool TransferDataToWindow();

    wxString GetText() const { return m_text; }
    void SetText(const wxString& text) { m_text = text; }

private:
    DECLARE_EVENT_TABLE()
    wxTextCtrl* m_textCtrl;
    wxString m_text;
};

//----------------------------------------------------------------------------
// wbStringListEditor
//----------------------------------------------------------------------------

class wbStringListEditor: public wxDialog
{
public:
    // constructors and destructors
    wbStringListEditor( wxWindow *parent, wxWindowID id, const wxString &title,
        const wxString& msg,
        const wxString& value,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER );
    
    bool AddControls(wxWindow* parent, const wxString& msg);

    wxString GetText() const;
    void SetText(const wxString& text);

private:
    DECLARE_EVENT_TABLE()
    wxString m_text;
};

/*
 * Special-purpose splitter window for changing sash look and
 * also saving sash width
 */
 
class wbSplitterWindow: public wxSplitterWindow
{
public:
    wbSplitterWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style);

    // Draws the sash
    //virtual void DrawSash(wxDC& dc);

    void OnChangeSash(wxSplitterEvent& event);

    void UpdateSettings(bool updateSettings) { m_updateSettings = updateSettings; }

    int GetLastPosition() const { return m_position; }
    void SetLastPosition(int pos) { m_position = pos; }

protected:
    // Don't update settings if the window is still being created,
    // since it could override the saved settings
    bool    m_updateSettings;
    int     m_position;

DECLARE_EVENT_TABLE()
};

#endif
  // _WB_PROPEDITOR_H_

