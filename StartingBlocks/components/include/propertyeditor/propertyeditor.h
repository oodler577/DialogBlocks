/////////////////////////////////////////////////////////////////////////////
// Name:        propertyeditor.cpp
// Purpose:     Property editor
// Author:      Julian Smart
// Modified by:
// Created:     2004-10-16
// RCS-ID:      $Id: propertyeditor.h,v 1.2 2008/01/18 13:11:24 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_PROPERTYEDITOR_H_
#define _WX_PROPERTYEDITOR_H_

// #include "symbols.h"

#include "propertyeditor/wbproperty.h"

class wxPropertyEditorCtrlGrid;

#ifndef wbUSE_PROPERTYGRID
#define wbUSE_PROPERTYGRID 1
#endif

// Set to 1 to use wxPropertyGrid categories, 0 to use simple ordering of categories.
#define wbUSE_PROPER_CATEGORIES 0

#if wbUSE_PROPERTYGRID
//class wxPropertyGrid;
//class wxPropertyGridEvent;
//struct wxPGId;

#include "wx/propgrid/propgrid.h"

#define wxPGIsOK(ID) wxPGIdIsOk(ID)


#else
#include "wx/grid.h"
#endif

/*!
 * The data for the property editor: using wbProperty.
 */

class wxPropertyEditorData: public wxEvtHandler
{
public:
    DECLARE_CLASS(wxPropertyEditorData)

    wxPropertyEditorData();
    ~wxPropertyEditorData();

    bool operator==(const wxPropertyEditorData& data) const;

/// Overrideables

    /// Apply the property. The property has actually been applied in the data by this point.
    virtual bool ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh) = 0;

    /// Called when the new value is about to be applied to the property. The data still has
    /// the old values.
    virtual bool ApplyingProperty(wbProperty* property, const wxVariant& oldValue, const wxVariant& newValue) { return true; }

    /// Get the property for the given position on the grid
    virtual wbProperty* GetProperty(int row) { return m_properties.GetNth(row); }

    /// Can we edit this property?
    virtual bool CanEditProperty(wbProperty* WXUNUSED(prop)) { return true; }

    /// Can we edit this property with a detailed editor?
    virtual bool CanEditPropertyDetails(wbProperty* prop) { return prop->GetEditorType() != wxT("choice") && prop->GetEditorType() != wxT("editablechoice"); }

    /// Edit property details
    virtual bool EditPropertyDetails(wxWindow* parentWindow, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue);

    /// The default property
    virtual wxString GetDefaultProperty() { return wxEmptyString; }

    /// Get the number of properties
    virtual int GetCount() const { return (int) m_properties.GetCount(); }

    /// For editing images: gets all the available image filenanes
    virtual bool EnumerateAllImages(wxArrayString& WXUNUSED(imageFilenames)) { return false; };

    /// Notification that the properties have been modified
    virtual void Modify() { }

    /// Gets the index of the given property
    int GetIndexOfProperty(wbProperty* prop)
    {
        return GetProperties().GetList().IndexOf(prop);
    }

    /// Find the named property
    virtual wbProperty* FindProperty(const wxString& name)
    {
        return GetProperties().FindProperty(name);
    }

    /// Find the named property by translated name
    virtual wbProperty* FindPropertyByDisplayName(const wxString& name)
    {
        return GetProperties().FindPropertyByDisplayName(name);
    }

    /// Get the background colour for the named property.
    virtual wxColour GetPropertyColour(const wxString& name);

    /// Gets the choices for a given property. Affords the opportunity to refresh
    /// the list of choices.
    virtual wxArrayString GetChoices(wbProperty* prop) { return prop->GetChoices(); }

    wbProperties& GetProperties() { return m_properties; }
    const wbProperties& GetProperties() const { return m_properties; }

    wbProperties    m_properties;
};

/*!
 * A container window for the property editor.
 */

// Use wxPropertyGrid true hierarchical categories
#define wxPE_CATEGORIES     0x00000010

// Hide margins
#define wxPE_NO_MARGINS     0x00000020

// Flat categories - all items at the same level but showing labels for categories.
// If we have no margin, it means we can't be using true hierarchical categories.
#define wxPE_FLAT_CATEGORIES (wxPE_CATEGORIES|wxPE_NO_MARGINS)

class wxPropertyEditorCtrl: public wxPanel
{
    DECLARE_CLASS(wxPropertyEditorCtrl)
  public:
    wxPropertyEditorCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);
    ~wxPropertyEditorCtrl();

    bool Create(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style);
    void Init();

    void SetNameColumnWidth(int w);
    int GetNameColumnWidth() const { return m_nameColumnWidth; }

// Event handlers

    /// Handles detailed editing event.
    void OnEditDetails(wxCommandEvent& event);

    /// Handles detailed editing update event.
    void OnUpdateEditDetails(wxUpdateUIEvent& event);

#if wbUSE_PROPERTYGRID
    /// Intercept property button click event.
    void OnPropertyGridChange(wxPropertyGridEvent& event);

    /// The property was selected.
    void OnPropertyGridSelected(wxPropertyGridEvent& event);

    /// Intercept property data change event.
    void OnPropertyGridButtonClick(wxCommandEvent& event);

    /// Intercept double-click event.
    void OnDClickProperty(wxPropertyGridEvent& event);
#else

    /// Intercept selection event.
    void OnSelectCell(wxGridEvent& event);

    /// Intercept cell data change event.
    void OnChangeCell(wxGridEvent& event);

    /// Double-click to show specialised editor.
    void OnDClickCell(wxGridEvent& event);

    /// Intercept editor creation event. We should now
    /// mark the document as modified so we can be sure
    /// to save any edits which might be in progress.
    void OnEditorCreated(wxGridEditorCreatedEvent& event);
#endif

// Operations

    /// Creates the controls
    void CreateControls(wxWindow* parent);

    /// Auto set the first column width
    void SetSplitterLeft();

    /// Clear grid editor
    virtual void ClearEditor();

    /// Can we edit the details of the selected property?
    virtual bool CanEditDetails();
    virtual bool CanEditDetails(wbProperty* prop);

    /// Edit the details of this cell appropriately.
    virtual bool EditDetails(wxWindow* parent);

    /// Shows the data
    virtual void ShowData(wxPropertyEditorData* data);

    /// Updates the proxy display, assuming it was already displayed.
    virtual void UpdateData();

    /// Sends a size event
    virtual void UpdateSize();

    /// Do anything required for updating the size (workaround for Mac in particular)
    void OnIdle(wxIdleEvent& event);

    /// Display attribute at given row
    virtual bool DisplayProperty(int row, wbProperty* prop, bool valueOnly = FALSE);

    /// Display attribute value
    virtual bool DisplayProperty(wbProperty* prop);

    /// Edit the default property
    virtual bool EditDefaultProperty(wxPropertyEditorData* data);

    /// Determine background colour for this property.
    virtual void DeterminePropertyColour(wxPropertyEditorData* data, wbProperty* prop, wxColour& colour);

    /// Update the title at the top of the property editor
    void UpdateTitle();

    /// Find the selected property
#if wbUSE_PROPERTYGRID
    wbProperty* FindSelectedProperty(wxPGProperty** row);
#else
    wbProperty* FindSelectedProperty(int& row);

    /// Find the row for the property
    int FindRow(wbProperty* prop);
#endif
    wbProperty* FindSelectedProperty();
    void SetSelection(const wxString& name, bool setFocus = false);

    /// Find the nth property
    wbProperty* FindProperty(int row);

    /// Apply the cell value to the property, and notify the
    /// data object.
    virtual void ApplyCellValueToProperty(wbProperty* prop);

    /// Apply the cell value to the property, and notify the
    /// data object. This will be undoable.
    virtual void ApplyPropertyValue(wxPropertyEditorData* data, wbProperty* property, const wxVariant& variant);

    /// Change any implied properties, recursively
    virtual void ProcessImpliedProperties(wbProperty* property, wxPropertyEditorData* data, wxArrayString& processed);

    /// Find a mutually exclusive property that is on and should
    /// be switched off, when the given property is switched on.
    wbProperty* FindMutuallyExclusiveProperty(wbProperty* prop);

    /// Invoke image selection dialog.
//    wxString InsertImage(wxWindow* parent, pmProject* project, const wxString& defaultValue);

    /// Get top-level window suitable for parenting dialogs
    virtual wxWindow* FindTopLevelWindow();

    /// Call this before transferring data from control, just in case still editing
    void SaveCurrentValue();

// Accessors

    // For alternate row colouring
    void SetRowNormalColour(const wxColour& col) { m_normalColour = col; }
    const wxColour& GetRowNormalColour() const { return m_normalColour; }

    void SetRowDarkColour(const wxColour& col) { m_darkColour = col; }
    const wxColour& GetRowDarkColour() const { return m_darkColour; }

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }

#if wbUSE_PROPERTYGRID
    wxPropertyGrid*         GetAttributeEditorGrid() { return m_attributeEditorGrid; }

    const wxArrayString& GetCategories() const { return m_categories; }
    void FindCategories();
    void ClearCategories();
    bool UsingCategories() const { return HasFlag(wxPE_CATEGORIES) && !HasFlag(wxPE_NO_MARGINS); }
    bool UsingFlatCategories() const { return HasFlag(wxPE_CATEGORIES) && HasFlag(wxPE_NO_MARGINS); }

    const wxArrayString& GetCategoryDisplayNames() const { return m_categoryDisplayNames; }
    void AddCategory(const wxString& name, const wxString& displayName = wxEmptyString);
    wxString FindCategoryForDisplayName(const wxString& displayName) const;
    wxString FindDisplayNameForCategory(const wxString& name) const;

#else
    //// Returns the grid used as the attribute editor
    wxPropertyEditorCtrlGrid* GetAttributeEditorGrid() { return m_attributeEditorGrid; }
#endif

    /// Returns the data
    wxPropertyEditorData* GetData() { return m_data; }

    /// Sets the data
    void SetData(wxPropertyEditorData* data) { m_data = data; }

    virtual void DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags = wxSIZE_AUTO);

DECLARE_EVENT_TABLE()

protected:
#if wbUSE_PROPERTYGRID
    wxPropertyGrid*             m_attributeEditorGrid;

    // List of top-level categories currently in use.
    wxArrayString               m_categories;

    // List of display names corresponding to the category names.
    // E.g. Class is shown as Class and Files
    wxArrayString               m_categoryDisplayNames;
    wxArrayInt                  m_categoryExpanded;

#else
    wxPropertyEditorCtrlGrid*   m_attributeEditorGrid;
#endif

    // The data object being edited
    wxPropertyEditorData*       m_data;

    // The width of the name column
    int                         m_nameColumnWidth;

    // For alternate colouring
    wxColour                    m_normalColour;
    wxColour                    m_darkColour;

    bool                        m_readOnly;

    // For working round sizing issue before the parent window has been resized.
    int                         m_shownStatus;
};

#if !wbUSE_PROPERTYGRID

/*!
 * Attribute editor grid
 */

class wxPropertyEditorCtrlGrid: public wxGrid
{
DECLARE_CLASS(wxPropertyEditorCtrlGrid)
public:
    wxPropertyEditorCtrlGrid(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition,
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

class PropertyEditorGridCellTextEditor: public wxGridCellTextEditor
{
public:
    virtual void Create(wxWindow* parent, wxWindowID id,
        wxEvtHandler* evtHandler);
};

#endif

//----------------------------------------------------------------------------
// wxMultiLineTextEditor
//----------------------------------------------------------------------------

class wxMultiLineTextEditor: public wxDialog
{
public:
    // constructors and destructors
    wxMultiLineTextEditor( wxWindow *parent, wxWindowID id, const wxString &title,
        const wxString& msg,
        const wxString& value,
        const wxPoint& pos = wxDefaultPosition,
        const wxSize& size = wxDefaultSize,
        long style = wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER );

    bool AddControls(wxWindow* parent, const wxString& msg);

    wxString GetText() const { return m_text; }
    void SetText(const wxString& text) { m_text = text; }

private:
    DECLARE_EVENT_TABLE()
    wxString m_text;
};

class wxPropertyEditorCtrlEvent : public wxNotifyEvent
{
public:
    /**
        Constructor.

        @param commandType
            The type of the event.
        @param id
            Window identifier. The value @c wxID_ANY indicates a default value.
    */
    wxPropertyEditorCtrlEvent(wxEventType commandType = wxEVT_NULL, int winid = 0)
        : wxNotifyEvent(commandType, winid), m_property(NULL), m_propertyName(wxEmptyString)
    {
    }

    /**
        Copy constructor.
    */
    wxPropertyEditorCtrlEvent(const wxPropertyEditorCtrlEvent& event)
        : wxNotifyEvent(event)
        
    {
        m_propertyName = event.m_propertyName;
        m_property = event.m_property;
    }

    /**
        Returns the property name
    */
    const wxString& GetPropertyName() const { return m_propertyName; }

    /**
        Sets the property name
    */
    void SetPropertyName(const wxString& name) { m_propertyName = name; }

    /**
        Returns the property
    */
    wbProperty* GetProperty() const { return m_property; }

    /**
        Returns the property
    */
    void SetProperty(wbProperty* prop) { m_property = prop; }

    virtual wxEvent *Clone() const { return new wxPropertyEditorCtrlEvent(*this); }

protected:
    wbProperty* m_property;
    wxString    m_propertyName;

private:
    DECLARE_DYNAMIC_CLASS_NO_ASSIGN(wxPropertyEditorCtrlEvent)
};

#if wxCHECK_VERSION(2,9,0)
wxDECLARE_EVENT(wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED, wxPropertyEditorCtrlEvent);
wxDECLARE_EVENT(wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_SELECTED, wxPropertyEditorCtrlEvent);
#else
BEGIN_DECLARE_EVENT_TYPES()
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED, 3000)
    DECLARE_EVENT_TYPE(wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_SELECTED, 3000)
END_DECLARE_EVENT_TYPES()
#endif

typedef void (wxEvtHandler::*wxPropertyEditorCtrlFunction)(wxPropertyEditorCtrlEvent&);

#ifndef wxEVENT_HANDLER_CAST
#define wxEVENT_HANDLER_CAST( functype, func ) \
    ( wxObjectEventFunction )( wxEventFunction )wxStaticCastEvent( functype, &func )
#endif

#define wxPropertyEditorCtrlEventHandler(func) \
    wxEVENT_HANDLER_CAST(wxPropertyEditorCtrlFunction, func)

#if wxCHECK_VERSION(2,9,0)
#define EVT_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED(id, fn) wxDECLARE_EVENT_TABLE_ENTRY( wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED, id, -1, wxPropertyEditorCtrlEventHandler( fn ), NULL ),
#define EVT_PROPERTY_EDITOR_CTRL_PROPERTY_SELECTED(id, fn) wxDECLARE_EVENT_TABLE_ENTRY( wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_SELECTED, id, -1, wxPropertyEditorCtrlEventHandler( fn ), NULL ),
#else
#define EVT_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_CHANGED, id, -1, wxPropertyEditorCtrlEventHandler( fn ), NULL ),
#define EVT_PROPERTY_EDITOR_CTRL_PROPERTY_SELECTED(id, fn) DECLARE_EVENT_TABLE_ENTRY( wxEVT_COMMAND_PROPERTY_EDITOR_CTRL_PROPERTY_SELECTED, id, -1, wxPropertyEditorCtrlEventHandler( fn ), NULL ),
#endif

class wxPropertyGridEx: public wxPropertyGrid
{
    DECLARE_DYNAMIC_CLASS(wxPropertyGridEx)

public:
    wxPropertyGridEx() {}

    /** The default constructor. The styles to be used are styles valid for
        the wxWindow and wxScrolledWindow.
        @sa @link wndflags Additional Window Styles@endlink
    */
    wxPropertyGridEx( wxWindow *parent, wxWindowID id = wxID_ANY,
               	    const wxPoint& pos = wxDefaultPosition,
               	    const wxSize& size = wxDefaultSize,
               	    long style = wxPG_DEFAULT_STYLE,
               	    const wxString& name = wxT("wxPropertyGrid") )
    {
        Create(parent, id, pos, size, style, name);
    }
    
    bool Create( wxWindow *parent, wxWindowID id = wxID_ANY,
                 const wxPoint& pos = wxDefaultPosition,
                 const wxSize& size = wxDefaultSize,
                 long style = wxPG_DEFAULT_STYLE,
                 const wxString& name = wxT("wxPropertyGrid") );

    virtual void SetScrollbars(int pixelsPerUnitX,
                                       int pixelsPerUnitY,
                                       int noUnitsX,
                                       int noUnitsY,
                                       int xPos,
                                       int yPos,
                                       bool noRefresh);

    virtual void DoSetVirtualSize( int x, int y );
};

#endif
  // _WX_PROPERTYEDITOR_H_
