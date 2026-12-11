/////////////////////////////////////////////////////////////////////////////
// Name:        include/wx/richtext/richtexttablepropertiesdialog.h
// Purpose:     A dialog for editing the properties of a table.
// Author:      Julian Smart
// Modified by: 
// Created:     21/09/2013 11:21:36
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTTABLEPROPERTIESDIALOG_H_
#define _RICHTEXTTABLEPROPERTIESDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/notebook.h"
#include "wx/statline.h"
#include "wx/valgen.h"
#include "wx/spinctrl.h"
////@end includes

#include "wx/dynarray.h"
#include "wx/richtext/richtextctrl.h"
#include "wx/richtext/richtexttabletemplate.h"
#include "wx/richtext/richtextuicustomization.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxNotebook;
class wxRichTextTablePropertiesTablePage;
class wxBoxSizer;
class wxRichTextTablePropertiesColumnsPage;
class wxRichTextTablePropertiesBordersPage;
class wxRichTextTableBorderPreviewCtrl;
class wxRichTextColourSwatchCtrl;
class wxRichTextTablePropertiesSpacingPage;
class wxRichTextTablePropertiesBackgroundPage;
class wxRichTextTablePropertiesDescriptionPage;
class wxRichTextTablePropertiesAdvancedPage;
////@end forward declarations

class WXDLLIMPEXP_FWD_RICHTEXT wxRichTextTableBorderPreviewCtrl;
class WXDLLIMPEXP_FWD_RICHTEXT wxRichTextTablePropertiesPageFactory;

/** @class wxRichTextTableColumnWidthData

    Stores column information for the table properties dialog.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTableColumnWidthData: public wxObject
{
public:
    wxRichTextTableColumnWidthData() { Init(); }
    wxRichTextTableColumnWidthData(const wxRichTextTableColumnWidthData& data) { Copy(data); }
    
    void Init() { m_valueCtrl = NULL; m_unitsCtrl = NULL; }
    void Copy(const wxRichTextTableColumnWidthData& data);
    void operator=(const wxRichTextTableColumnWidthData& data) { Copy(data); }
    bool operator==(const wxRichTextTableColumnWidthData& data) const;

    wxTextCtrl*         m_valueCtrl;
    wxComboBox*         m_unitsCtrl;
    wxTextAttrDimension m_width;
};

WX_DECLARE_USER_EXPORTED_OBJARRAY(wxRichTextTableColumnWidthData, wxRichTextTableColumnWidthDataArray, WXDLLIMPEXP_RICHTEXT);

/** @class wxRichTextTablePropertiesData

    Stores table properties data for the table properties dialog.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTablePropertiesData: public wxObject
{
public:
    wxRichTextTablePropertiesData() { Init(); }
    wxRichTextTablePropertiesData(const wxRichTextTablePropertiesData& data) { Copy(data); }
    
    void Init();
    void Copy(const wxRichTextTablePropertiesData& data);
    void operator=(const wxRichTextTablePropertiesData& data) { Copy(data); }
    bool operator==(const wxRichTextTablePropertiesData& data) const;
    
    /// Get properties from the table.
    bool Get(wxRichTextTable* table, const wxRichTextTableBlock& block);

    /// Set the properties in the table, using the original data to minimize the amount of
    /// work we do.
    bool Set(wxRichTextTable* table, const wxRichTextTablePropertiesData& originalData);

    /// Helper for Get, when gathering borders and dividers. If it returns
    /// false, we have found a clash and we should stop processing further
    /// borders in this direction.
    static bool GatherBorder(bool initialValue, wxTextAttrBorder& dest, const wxTextAttrBorder& source);

    /// Returns a border that's valid, if any.
    static wxTextAttrBorder ChooseBorderFromAdjacentCells(const wxTextAttrBorder& border1, const wxTextAttrBorder& border2);

    /// The full table, or a subset
    wxRichTextTableBlock                m_selectedBlock;
    //wxString                            m_name; // id, really
    //wxString                            m_class;
    wxRichTextAttr                      m_tableAttr;
    wxRichTextAttr                      m_borderAttr;
    wxRichTextAttr                      m_dividerAttr;
    wxTextAttrDimensions                m_cellPadding;
    bool                                m_collapseBorders;
    bool                                m_wrapText;
    wxColour                            m_backgroundColour;
    wxRichTextTableColumnWidthDataArray m_columnWidths;
    int                                 m_headerRows;
    int                                 m_footerRows;
    int                                 m_cellsAreHeaders; // equivalent of th in HTML. 0=none,1=all,2=indeterminate
    wxString                            m_title;
    wxString                            m_description;
    wxString                            m_notes;
};

/*!
 * Control identifiers
 */

////!!!@begin control identifiers
#define SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_TITLE wxGetTranslation(wxT("Table Properties"))
#define SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_IDNAME ID_RICHTEXTTABLEPROPERTIESDIALOG
#define SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_POSITION wxDefaultPosition
////!!!@end control identifiers

/** @class wxRichTextTablePropertiesDialog

    A dialog for editing table properties.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTablePropertiesDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextTablePropertiesDialog )
    DECLARE_EVENT_TABLE()
    DECLARE_HELP_PROVISION()

public:
    /// Constructors
    wxRichTextTablePropertiesDialog();
    wxRichTextTablePropertiesDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTTABLEPROPERTIESDIALOG_STYLE );

    /// Destructor
    ~wxRichTextTablePropertiesDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    virtual void CreateControls();
    
    /// Returns the notebook containing the pages
    wxNotebook* GetPageNotebook() const { return m_pageNotebook; }

    /// Should we show tooltips?
    static bool ShowToolTips() { return sm_showToolTips; }

    /// Determines whether tooltips will be shown
    static void SetShowToolTips(bool show) { sm_showToolTips = show; }

    /// Determines whether the button for some tips on using the borders page
    /// will be shown.
    static void SetShowBordersPageTip(bool b) { sm_showBordersPageTip = b; }

    /// Returns the setting for showing the borders tip button.
    static bool GetShowBordersPageTip() { return sm_showBordersPageTip; }

    /// Determines whether the header and footer controls will be shown.
    static void SetShowHeaderFooterControls(bool b) { sm_showHeaderFooterControls = b; }

    /// Returns the setting for showing the header and footer controls.
    static bool GetShowHeaderFooterControls() { return sm_showHeaderFooterControls; }

    /// Override to show custom help, e.g. dependent on the selected page.
    virtual void DoShowHelp();

    /// Sets the initial page
    static void SetPageSelection(int sel) { sm_pageSelection = sel; }

    /// Returns the last page selected
    static int GetPageSelection() { return sm_pageSelection; }

    /// Determines the user can edit the table properties.
    void SetEditable(bool editable) { m_editable = editable; }
    
    /// Can the user edit the table properties?
    bool GetEditable() const { return m_editable; }
    
    /// Sets the original table to be edited
    virtual void SetTable(wxRichTextTable* table, const wxRichTextTableBlock& block);
    
    /// Returns the table being edited
    wxRichTextTable* GetTable() const { return m_table; }
    
    /// Returns this dialog given a child page
    static wxRichTextTablePropertiesDialog* Get(wxWindow* child);

    /// Gets the page factory
    static wxRichTextTablePropertiesPageFactory* GetPropertiesPageFactory() { return sm_pageFactory; }
    
    /// Sets the page factory
    static void SetPropertiesPageFactory(wxRichTextTablePropertiesPageFactory* factory);
    
    /// Were any changes made?
    virtual bool HasChanges() const;
    
    /// Apply changes
    virtual bool ApplyChanges(wxRichTextCtrl* ctrl);
    
    /// Create a message indicating the scope of changes to these values.
    wxString CreateBlockScopeMessage(const wxString& context);

    /// Does this table have redundant (hidden) rows and columns?
    bool HasRedundantRowsOrColumns(wxRichTextTable* table, int& redundantRowCount, int& redundantColumnCount) const;
    
    /// Transfer data
    virtual bool TransferDataFromWindow();
    
    /// Transfer data
    virtual bool TransferDataToWindow();

    /// Find a page by class
    wxWindow* FindPage(wxClassInfo* info) const;

////@begin wxRichTextTablePropertiesDialog event handler declarations

    /// wxEVT_COMMAND_NOTEBOOK_PAGE_CHANGED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_NOTEBOOK
    void OnRichtexttablepropertiesdialogNotebookPageChanged( wxNotebookEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextTablePropertiesDialog event handler declarations

////@begin wxRichTextTablePropertiesDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextTablePropertiesDialog member function declarations

////@begin wxRichTextTablePropertiesDialog member variables
    wxNotebook* m_pageNotebook;
    wxRichTextTablePropertiesTablePage* m_tablePage;
    wxRichTextTablePropertiesColumnsPage* m_columnsPage;
    wxRichTextTablePropertiesBordersPage* m_bordersPage;
    wxRichTextTablePropertiesSpacingPage* m_spacingPage;
    wxRichTextTablePropertiesBackgroundPage* m_backgroundPage;
    wxRichTextTablePropertiesDescriptionPage* m_descriptionPage;
#if defined(__NONE__)
    wxRichTextTablePropertiesAdvancedPage* m_advancedPage;
#endif
    /// Control identifiers
    enum {
        ID_RICHTEXTTABLEPROPERTIESDIALOG = 11500,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_NOTEBOOK = 11501
    };
////@end wxRichTextTablePropertiesDialog member variables

    static bool                     sm_showToolTips;
    static bool                     sm_showBordersPageTip;
    static bool                     sm_showHeaderFooterControls;
    static int                      sm_pageSelection;
    bool                            m_editable;
    bool                            m_ignoreEvents;

    wxRichTextTable*                m_table;
    wxRichTextTablePropertiesData   m_originalData;
    wxRichTextTablePropertiesData   m_data;

    static wxRichTextTablePropertiesPageFactory*    sm_pageFactory;
};

/** @class wxRichTextTableBorderPreviewCtrl

    A control to shows the state of borders and dividers.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTableBorderPreviewCtrl: public wxWindow
{
public:
    wxRichTextTableBorderPreviewCtrl(wxWindow *parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long style = 0);

    // Sets the overall border attributes
    void SetBorderAttributes(const wxRichTextAttr& attr) { m_borderAttr = attr; }
    const wxRichTextAttr& GetBorderAttributes() const { return m_borderAttr; }

    // Sets the cell divider attributes
    void SetDividerAttributes(const wxRichTextAttr& attr) { m_dividerAttr = attr; }
    const wxRichTextAttr& GetDividerAttributes() const { return m_dividerAttr; }

    // Sets the border attributes that will be used when a border is next enabled
    void SetCurrentBorderAttributes(const wxTextAttrBorder& border) { m_currentBorderAttr = border; }

    // Returns the border attributes that will be used when a border is next enabled
    const wxTextAttrBorder& GetCurrentBorderAttributes() const { return m_currentBorderAttr; }

    void OnPaint(wxPaintEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnLeftClick(wxMouseEvent& event);
    void OnRightClick(wxMouseEvent& event);

    // Process a mouse click. Depending on the modifier key state, an existing line will
    // get the current style; otherwise it will cycle between the three possible line states.
    void ProcessClick(const wxPoint& pos, const wxMouseEvent& event);

    // Update the attributes for actual drawing, from original attributes
    // plus application of a suitable representation for indeterminate borders
    void UpdateRenderedAttributes();

    // Creates the mouse-sensitive rectangle array
    void CreateSensitiveRects();

    // Gets a pointer to the border for a given identifier
    wxTextAttrBorder* GetBorder(int id);

    // Hit-testing. 0: top, 1: right, 2: bottom, 3: left, 4: horizontal, 5: vertical, -1, none.
    int HitTest(const wxPoint& pt) const;

    // Make sure the control will reflect the settings, and refresh.
    void UpdateControl();
    
protected:
    wxRect              m_boxRect; // determines box position and size
    wxRichTextAttr      m_borderAttr; // outer table/cell block lines
    wxRichTextAttr      m_dividerAttr; // use left and top for vertical and horizontal cell border lines

    // Actual borders drawn, including representation of absent (indeterminate) borders
    wxRichTextAttr      m_renderedBorderAttr;
    wxRichTextAttr      m_renderedDividerAttr;

    // Order: top border, right border, bottom border, left border, horizontal divider, vertical divider
    wxRichTextRectArray m_sensitiveRects;

    // The border attributes that will be used when a border is next enabled
    wxTextAttrBorder    m_currentBorderAttr;

    DECLARE_EVENT_TABLE()
};

/*!
 * wxRichTextTablePropertiesTablePage class declaration
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTablePropertiesTablePage: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextTablePropertiesTablePage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextTablePropertiesTablePage();
    wxRichTextTablePropertiesTablePage(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesTablePage::ID_RICHTEXTTABLEPROPERTIESDIALOG_TABLE_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesTablePage::ID_RICHTEXTTABLEPROPERTIESDIALOG_TABLE_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Destructor
    ~wxRichTextTablePropertiesTablePage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Transfer data
    virtual bool TransferDataFromWindow();
    
    /// Transfer data
    virtual bool TransferDataToWindow();

    /// Should we show tooltips?
    bool ShowToolTips();

////@begin wxRichTextTablePropertiesTablePage event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_SET
    void OnRichtexttablepropertiesdialogBoxSetClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_SET
    void OnRichtexttablepropertiesdialogBoxSetUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_CLEAR
    void OnRichtexttablepropertiesdialogBoxClearClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_CLEAR
    void OnRichtexttablepropertiesdialogBoxClearUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_REPEAT_HEADER
    void OnRichtexttablepropertiesdialogUpdateEditable( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_STATIC_HEADER
    void OnStaticHeaderUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_HEADER_ROWS
    void OnRichtexttablepropertiesdialogHeaderRowsUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_STATIC_FOOTER
    void OnStaticFooterUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_FOOTER_ROWS
    void OnRichtexttablepropertiesdialogFooterRowsUpdate( wxUpdateUIEvent& event );

////@end wxRichTextTablePropertiesTablePage event handler declarations

////@begin wxRichTextTablePropertiesTablePage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextTablePropertiesTablePage member function declarations

////@begin wxRichTextTablePropertiesTablePage member variables
    wxBoxSizer* m_innerSizer;
    wxStaticText* m_infoCtrl;
    wxBoxSizer* m_headersAndFootersSizer;
    wxCheckBox* m_repeatHeaderCtrl;
    wxCheckBox* m_repeatFooterCtrl;
    wxCheckBox* m_headerCellsCtrl;
    wxStaticText* m_cellHeadersWillApplyToCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTTABLEPROPERTIESDIALOG_TABLE_PAGE = 11502,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_SET = 11507,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BOX_CLEAR = 11508,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_REPEAT_HEADER = 11529,
        ID_STATIC_HEADER = 11533,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_HEADER_ROWS = 11530,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_REPEAT_FOOTER = 11531,
        ID_STATIC_FOOTER = 11534,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_FOOTER_ROWS = 11532,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_HEADER_CELLS = 11542
    };
////@end wxRichTextTablePropertiesTablePage member variables

    int m_headerRows;
    int m_footerRows;
};

/*!
 * wxRichTextTablePropertiesColumnsPage class declaration
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTablePropertiesColumnsPage: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextTablePropertiesColumnsPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextTablePropertiesColumnsPage();
    wxRichTextTablePropertiesColumnsPage(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesColumnsPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_COLUMNS_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesColumnsPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_COLUMNS_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Destructor
    ~wxRichTextTablePropertiesColumnsPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Should we show tooltips?
    bool ShowToolTips();

    /// Transfer data
    virtual bool TransferDataFromWindow();
    
    /// Transfer data
    virtual bool TransferDataToWindow();

////@begin wxRichTextTablePropertiesColumnsPage event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_CLEAR_ALL_COLUMNS
    void OnRichtexttablepropertiesdialogClearAllColumnsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_CLEAR_ALL_COLUMNS
    void OnRichtexttablepropertiesdialogUpdateEditablle( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_TEXTCTRL
    void OnRichtexttablepropertiesdialogWidthTextctrlUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_UNITS
    void OnRichtextWidthUnitsUpdate( wxUpdateUIEvent& event );

////@end wxRichTextTablePropertiesColumnsPage event handler declarations

////@begin wxRichTextTablePropertiesColumnsPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextTablePropertiesColumnsPage member function declarations

////@begin wxRichTextTablePropertiesColumnsPage member variables
    wxScrolledWindow* m_columnsWindow;
    wxBoxSizer* m_columnsSizer;
    wxButton* m_clearColumnWidths;
    wxCheckBox* m_widthCheckbox;
    wxTextCtrl* m_widthText;
    wxComboBox* m_widthUnits;
    /// Control identifiers
    enum {
        ID_RICHTEXTTABLEPROPERTIESDIALOG_COLUMNS_PAGE = 11509,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_COLUMNS_WINDOW = 11510,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_CLEAR_ALL_COLUMNS = 11543,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_CHECKBOX = 11504,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_TEXTCTRL = 11505,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_WIDTH_UNITS = 11506
    };
////@end wxRichTextTablePropertiesColumnsPage member variables
};

/*!
 * wxRichTextTablePropertiesBordersPage class declaration
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTablePropertiesBordersPage: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextTablePropertiesBordersPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextTablePropertiesBordersPage();
    wxRichTextTablePropertiesBordersPage(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesBordersPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesBordersPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Destructor
    ~wxRichTextTablePropertiesBordersPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Should we show tooltips?
    bool ShowToolTips();

    /// Transfer data
    virtual bool TransferDataFromWindow();
    
    /// Transfer data
    virtual bool TransferDataToWindow();

    /// Transfer line style properties from window
    bool TransferLineStylePropertiesFromWindow();

    /// Transfer line style properties to window
    bool TransferLineStylePropertiesToWindow();

    /// Set the border controls
    static void SetBorderValue(wxTextAttrBorder& border, wxTextCtrl* widthValueCtrl, wxComboBox* widthUnitsCtrl, wxCheckBox* checkBox,
        wxComboBox* styleCtrl, wxRichTextColourSwatchCtrl* colourCtrl, const wxArrayInt& borderStyles);
    
    /// Get data from the border controls
    static void GetBorderValue(wxTextAttrBorder& border, wxTextCtrl* widthValueCtrl, wxComboBox* widthUnitsCtrl, wxCheckBox* checkBox,
        wxComboBox* styleCtrl, wxRichTextColourSwatchCtrl* colourCtrl, const wxArrayInt& borderStyles);

    /// Is this border present?
    static bool IsBorderPresent(const wxTextAttrBorder& border);

    /// Respond to line style swatch event
    void OnLineColourSwatch(wxCommandEvent& event);

    /// Respond to border control click event
    void OnBorderClick(wxCommandEvent& event);

////@begin wxRichTextTablePropertiesBordersPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_CONTROL
    void OnRichtexttablepropertiesdialogUpdateEditable( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_NONE
    void OnRichtexttablepropertiesdialogBordersNoneClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE
    void OnRichtexttablepropertiesdialogBordersOutlineClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE_HORIZONTAL
    void OnRichtexttablepropertiesdialogBordersOutlineHorizontalClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_ALL
    void OnRichtexttablepropertiesdialogBordersAllClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_RESTORE_BORDERS
    void OnRichtexttablepropertiesdialogRestoreBordersClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_WIDTH
    void OnRichtexttablepropertiesdialogLineWidthTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_UNITS
    void OnRichtexttablepropertiesdialogLineUnitsSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_STYLE
    void OnRichtexttablepropertiesdialogLineStyleSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_SET_ALL_LINE_PROPERTIES
    void OnRichtexttablepropertiesdialogSetAllLinePropertiesClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDER_TIPS
    void OnRichtexttablepropertiesdialogBorderTipsClick( wxCommandEvent& event );

////@end wxRichTextTablePropertiesBordersPage event handler declarations

////@begin wxRichTextTablePropertiesBordersPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextTablePropertiesBordersPage member function declarations

////@begin wxRichTextTablePropertiesBordersPage member variables
    wxRichTextTableBorderPreviewCtrl* m_bordersCtrl;
    wxTextCtrl* m_lineWidthCtrl;
    wxComboBox* m_lineUnitsCtrl;
    wxComboBox* m_lineStyleCtrl;
    wxRichTextColourSwatchCtrl* m_lineColourCtrl;
    wxBoxSizer* m_tipsParentSizer;
    wxButton* m_tipsButton;
    wxStaticText* m_bordersWillApplyToCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_PAGE = 11511,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_CONTROL = 11512,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_NONE = 11520,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE = 11521,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_OUTLINE_HORIZONTAL = 11522,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDERS_ALL = 11523,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_RESTORE_BORDERS = 11513,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_WIDTH = 11514,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_UNITS = 11515,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_STYLE = 11516,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_LINE_COLOUR = 11517,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_SET_ALL_LINE_PROPERTIES = 11518,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BORDER_TIPS = 11519,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_COLLAPSE_BORDERS = 11535
    };
////@end wxRichTextTablePropertiesBordersPage member variables

    bool                            m_ignoreEvents;
    wxArrayInt                      m_borderStyles;
    wxArrayString                   m_borderStyleNames;

    // The current line properties. They don't belong in the data class because
    // they are not directly applied to the table, but instead are used to
    // set other border properties.
    wxTextAttrBorder                m_lineProperties;
};

/*!
 * wxRichTextTablePropertiesSpacingPage class declaration
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTablePropertiesSpacingPage: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextTablePropertiesSpacingPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextTablePropertiesSpacingPage();
    wxRichTextTablePropertiesSpacingPage(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesSpacingPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_SPACING_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTAB_TRAVERSAL);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesSpacingPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_SPACING_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTAB_TRAVERSAL);

    /// Destructor
    ~wxRichTextTablePropertiesSpacingPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Should we show tooltips?
    bool ShowToolTips();

    /// Transfer data
    virtual bool TransferDataFromWindow();
    
    /// Transfer data
    virtual bool TransferDataToWindow();

////@begin wxRichTextTablePropertiesSpacingPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_LEFT_PADDING
    void OnRichtexttablepropertiesdialogEditableUpdate( wxUpdateUIEvent& event );

////@end wxRichTextTablePropertiesSpacingPage event handler declarations

////@begin wxRichTextTablePropertiesSpacingPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextTablePropertiesSpacingPage member function declarations

////@begin wxRichTextTablePropertiesSpacingPage member variables
#if defined(__NONE__)
    wxCheckBox* m_applySpacingCtrl;
#endif
    wxStaticText* m_leftPaddingCheckbox;
    wxTextCtrl* m_paddingLeft;
    wxComboBox* m_unitsPaddingLeft;
    wxStaticText* m_rightPaddingCheckbox;
    wxTextCtrl* m_paddingRight;
    wxComboBox* m_unitsPaddingRight;
    wxStaticText* m_topPaddingCheckbox;
    wxTextCtrl* m_paddingTop;
    wxComboBox* m_unitsPaddingTop;
    wxStaticText* m_bottomPaddingCheckbox;
    wxTextCtrl* m_paddingBottom;
    wxComboBox* m_unitsPaddingBottom;
    wxCheckBox* m_wrapTextCtrl;
    wxStaticText* m_applyChangesToCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTTABLEPROPERTIESDIALOG_SPACING_PAGE = 11524,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_APPLY_SPACING = 11525,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_LEFT_PADDING_CHECKBOX = 10763,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_LEFT_PADDING = 10764,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_LEFT_PADDING_UNITS = 10765,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_PADDING_CHECKBOX = 10766,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_RIGHT_PADDING = 10767,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_RIGHT_PADDING_UNITS = 10768,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_TOP_PADDING_CHECKBOX = 10769,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_TOP_PADDING = 10770,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_TOP_PADDING_UNITS = 10771,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BOTTOM_PADDING_CHECKBOX = 10772,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BOTTOM_PADDING = 10773,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BOTTOM_PADDING_UNITS = 10774,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_WRAP_TEXT = 11536
    };
////@end wxRichTextTablePropertiesSpacingPage member variables
};

/*!
 * wxRichTextTablePropertiesBackgroundPage class declaration
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextTablePropertiesBackgroundPage: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextTablePropertiesBackgroundPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextTablePropertiesBackgroundPage();
    wxRichTextTablePropertiesBackgroundPage(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesBackgroundPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_BACKGROUND_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTAB_TRAVERSAL);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesBackgroundPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_BACKGROUND_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTAB_TRAVERSAL);

    /// Destructor
    ~wxRichTextTablePropertiesBackgroundPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Transfer data
    virtual bool TransferDataFromWindow();
    
    /// Transfer data
    virtual bool TransferDataToWindow();

    /// Should we show tooltips?
    bool ShowToolTips();

////@begin wxRichTextTablePropertiesBackgroundPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_BACKGROUND_COLOUR
    void OnRichtexttablepropertiesdialogEditableUpdate( wxUpdateUIEvent& event );

////@end wxRichTextTablePropertiesBackgroundPage event handler declarations

////@begin wxRichTextTablePropertiesBackgroundPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextTablePropertiesBackgroundPage member function declarations

////@begin wxRichTextTablePropertiesBackgroundPage member variables
    wxRichTextColourSwatchCtrl* m_backgroundColourCtrl;
    wxCheckBox* m_clearBackgroundCtrl;
    wxStaticText* m_backgroundColourAppliesToCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BACKGROUND_PAGE = 11526,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_BACKGROUND_COLOUR = 11527,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_CLEAR_BACKGROUND = 11528
    };
////@end wxRichTextTablePropertiesBackgroundPage member variables
};

#if 0

/*!
 * wxRichTextTablePropertiesAdvancedPage class declaration
 */

class wxRichTextTablePropertiesAdvancedPage: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextTablePropertiesAdvancedPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextTablePropertiesAdvancedPage();
    wxRichTextTablePropertiesAdvancedPage(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesAdvancedPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_ADVANCED_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesAdvancedPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_ADVANCED_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Destructor
    ~wxRichTextTablePropertiesAdvancedPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin wxRichTextTablePropertiesAdvancedPage event handler declarations

#if defined(__NONE__)
    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTABLEPROPERTIESDIALOG_ID
    void OnRichtexttablepropertiesdialogEditableUpdate( wxUpdateUIEvent& event );

#endif
////@end wxRichTextTablePropertiesAdvancedPage event handler declarations

////@begin wxRichTextTablePropertiesAdvancedPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextTablePropertiesAdvancedPage member function declarations

    /// Should we show tooltips?
    bool ShowToolTips();

////@begin wxRichTextTablePropertiesAdvancedPage member variables
    /// Control identifiers
    enum {
        ID_RICHTEXTTABLEPROPERTIESDIALOG_ADVANCED_PAGE = 11537,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_ID = 11538,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_CLASS = 11539
    };
////@end wxRichTextTablePropertiesAdvancedPage member variables
};
#endif

/*
 @class wxRichTextTablePropertiesPageFactory

 Allows an application to customize the pages, for example adding an Advanced properties tab.

 */

class WXDLLIMPEXP_FWD_RICHTEXT wxRichTextTablePropertiesPageFactory: public wxObject
{    
public:
    /// Constructor
    wxRichTextTablePropertiesPageFactory() {}

    /// Override to create more pages.
    virtual bool CreateAdditionalPages(wxRichTextTablePropertiesDialog* dialog, wxNotebook* parent) = 0;

    /// Override to collect data from the table before editing.
    virtual bool Get(wxRichTextTablePropertiesDialog* dialog, wxRichTextTable* table, const wxRichTextTableBlock& block) = 0;

    /// Override to set data into the table after editing.
    virtual bool Set(wxRichTextTablePropertiesDialog* dialog, wxRichTextTable* table) = 0;

    /// Override to return any changes due to custom pages.
    virtual bool HasChanges(const wxRichTextTablePropertiesDialog* dialog, const wxRichTextTable* table) const = 0;
};

/*!
 * wxRichTextTablePropertiesDescriptionPage class declaration
 */

class wxRichTextTablePropertiesDescriptionPage: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextTablePropertiesDescriptionPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextTablePropertiesDescriptionPage();
    wxRichTextTablePropertiesDescriptionPage(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesDescriptionPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_DESCRIPTION_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Creation
    bool Create(wxWindow* parent, wxWindowID id = wxRichTextTablePropertiesDescriptionPage::ID_RICHTEXTTABLEPROPERTIESDIALOG_DESCRIPTION_PAGE, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Destructor
    ~wxRichTextTablePropertiesDescriptionPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

////@begin wxRichTextTablePropertiesDescriptionPage event handler declarations

////@end wxRichTextTablePropertiesDescriptionPage event handler declarations

////@begin wxRichTextTablePropertiesDescriptionPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextTablePropertiesDescriptionPage member function declarations

    /// Should we show tooltips?
    bool ShowToolTips();

////@begin wxRichTextTablePropertiesDescriptionPage member variables
    wxTextCtrl* m_titleCtrl;
    wxTextCtrl* m_descriptionCtrl;
    wxTextCtrl* m_notesCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTTABLEPROPERTIESDIALOG_DESCRIPTION_PAGE = 11503,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_TITLE = 11540,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_DESCRIPTION = 11541,
        ID_RICHTEXTTABLEPROPERTIESDIALOG_NOTES = 11544
    };
////@end wxRichTextTablePropertiesDescriptionPage member variables
};

#define wxART_RICHTEXT_BORDERS_ALL wxT("wxART_RICHTEXT_BORDERS_ALL")
#define wxART_RICHTEXT_BORDERS_NONE wxT("wxART_RICHTEXT_BORDERS_NONE")
#define wxART_RICHTEXT_BORDERS_OUTLINE wxT("wxART_RICHTEXT_BORDERS_OUTLINE")
#define wxART_RICHTEXT_BORDERS_OUTLINE_HORIZONTAL wxT("wxART_RICHTEXT_BORDERS_OUTLINE_HORIZONTAL")

#endif
    // _RICHTEXTTABLEPROPERTIESDIALOG_H_
