/////////////////////////////////////////////////////////////////////////////
// Name:        wbpropeditor.cpp
// Purpose:     Property editor
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-11
// RCS-ID:      $Id: wbpropeditor.cpp,v 1.33 2008/01/25 14:25:27 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/html/htmlwin.h"
#include "wx/grid.h"
#include "wx/filedlg.h"
#include "wx/colordlg.h"
#include "wx/tokenzr.h"
#include "wx/valgen.h"
#include "wx/fontdlg.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmframe.h"
#include "guide/pmimage.h"

#include "datautils/datautils.h"

#include "wbpropeditor.h"
#include "wbdocview.h"
#include "importimagedlg.h"
#include "wbmodule.h"
#include "bitmaps/ellipsis.xpm"
#include "wbutils.h"
#include "datedialog.h"
#include "wbproxyframe.h"

#if wbUSE_PROPERTYGRID
#include "wx/propgrid/propgrid.h"
#include "wx/propgrid/manager.h"

#if !wxCHECK_VERSION(2,9,0)
#include "wx/propgrid/propdev.h"
#endif

#include "propertyeditor/propgridextra.h"

#include "bitmaps/prop_page_main_16x16.xpm"
#include "bitmaps/prop_page_styles_16x16.xpm"
#include "bitmaps/prop_page_size_16x16.xpm"
#include "bitmaps/prop_page_sizers_16x16.xpm"
#include "bitmaps/prop_page_aui_16x16.xpm"
#include "bitmaps/prop_page_class_16x16.xpm"
#if wbUSE_DATA_EXCHANGE
#include "bitmaps/prop_page_data_exchange_16x16.xpm"
#endif

#endif

#include "bitmaps/vert.xpm"
#include "bitmaps/horiz.xpm"
#include "bitmaps/alignb.xpm"
#include "bitmaps/alignl.xpm"
#include "bitmaps/alignr.xpm"
#include "bitmaps/alignt.xpm"
#include "bitmaps/stretchvert.xpm"
#include "bitmaps/stretchhoriz.xpm"
#include "bitmaps/borderl.xpm"
#include "bitmaps/borderr.xpm"
#include "bitmaps/bordert.xpm"
#include "bitmaps/borderb.xpm"
#include "bitmaps/stretch.xpm"
#include "bitmaps/insertsizer.xpm"
#include "bitmaps/sizerhelp.xpm"
#include "bitmaps/helpclass.xpm"

/*!
 * A container window for the property editor.
 * and attribute editor.
 */

IMPLEMENT_CLASS(wbPropertyEditor, wxPanel)

BEGIN_EVENT_TABLE(wbPropertyEditor, wxPanel)
    EVT_BUTTON(wbID_ATTRIBUTE_EDITOR_EDIT_DETAILS, wbPropertyEditor::OnEditDetails)
#if wbUSE_PROPERTYGRID
    EVT_PG_CHANGED(wxID_ANY, wbPropertyEditor::OnPropertyGridChange)
    EVT_BUTTON(wxID_ANY, wbPropertyEditor::OnPropertyGridButtonClick)
    EVT_PG_SELECTED(wxID_ANY, wbPropertyEditor::OnSelectProperty )
    EVT_PG_DOUBLE_CLICK(wxID_ANY, wbPropertyEditor::OnDClickProperty)
    EVT_PG_ITEM_EXPANDED(wxID_ANY, wbPropertyEditor::OnExpand)
    EVT_PG_ITEM_COLLAPSED(wxID_ANY, wbPropertyEditor::OnExpand)
    EVT_IDLE(wbPropertyEditor::OnIdle)
#else
    EVT_GRID_SELECT_CELL(wbPropertyEditor::OnSelectCell)
    EVT_GRID_CELL_CHANGE(wbPropertyEditor::OnChangeCell)
    EVT_GRID_CELL_LEFT_DCLICK(wbPropertyEditor::OnDClickCell)
    EVT_GRID_CELL_LEFT_CLICK(wbPropertyEditor::OnLClickCell)
    EVT_GRID_EDITOR_CREATED(wbPropertyEditor::OnEditorCreated)
#endif
    EVT_UPDATE_UI(wbID_ATTRIBUTE_EDITOR_EDIT_DETAILS, wbPropertyEditor::OnUpdateEditDetails)
    EVT_SYS_COLOUR_CHANGED(wbPropertyEditor::OnSysChangeColour)

    EVT_MENU(wbID_INSERT_SIZER, wbPropertyEditor::OnNewSizer)
    EVT_UPDATE_UI(wbID_INSERT_SIZER, wbPropertyEditor::OnUpdateNewElement)
    //EVT_SIZE(wbPropertyEditor::OnSize)
END_EVENT_TABLE()

wxList wbPropertyEditor::sm_propertyEditors;

wbPropertyEditor::wbPropertyEditor(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style):
    wxPanel(parent, id, pos, size, style)
{
#if wbUSE_PROPERTYGRID
    m_attributeEditorGridManager = NULL;
    m_attributeEditorPropertyGrid = NULL;
#endif

    m_splitterWindow = NULL;
    m_attributeEditorPropertyGrid = NULL;
    m_propertyDescriptionWindow = NULL;
    m_elementTitleTextCtrl = NULL;
    m_sizerToolBar = NULL;
    m_sizerMenu = NULL;
    m_contentInitialized = false;

    m_tabbedMode = pmGetProjectManager().GetConfigValueBool(wxT("General/UseTabbedPropertyEditor"));

    CreateControls(this);
    SetupColours(false);

    sm_propertyEditors.Append(this);

    SetMinSize(wxSize(50, 50));
}

wbPropertyEditor::~wbPropertyEditor()
{
    if (m_sizerMenu)
        delete m_sizerMenu;
    sm_propertyEditors.DeleteObject(this);
}

#if 0
void wbPropertyEditor::OnSize(wxSizeEvent& event)
{
#if 0
    wxSize sz = GetSize();
    wxPrintf(wxT("wbPropertyEditor::OnSize: width=%d\n"), sz.x);
#endif
    event.Skip();
}
#endif

/// Create the sizer toolbar
void wbPropertyEditor::CreateSizerToolBar()
{
    m_sizerToolBar = new wxBestToolBar(this, wxID_ANY, wxDefaultPosition, wxDefaultSize);

    m_sizerToolBar->SetName(wxT("PropertyEditorToolBar"));

#if defined(__WXMSW__)
    // Find the first ancestor that's a notebook
    wxNotebook* nb = wbFindNotebookAncestor(this);
    if (nb)
    {
        // For some reason, in 2.9.1 the panel doesn't take on a notebook page colour by default, so
        // set it explicitly (better than a dark grey)
#if wxCHECK_VERSION(2,9,0)
        SetBackgroundColour(nb->GetThemeBackgroundColour());
#endif
        m_sizerToolBar->SetBackgroundColour(nb->GetThemeBackgroundColour());
    }
#endif

    wxBitmap toolBarBitmaps[40];

    toolBarBitmaps[0] = wxBitmap(alignl_xpm);
    toolBarBitmaps[1] = wxBitmap(alignr_xpm);
    toolBarBitmaps[2] = wxBitmap(alignb_xpm);
    toolBarBitmaps[3] = wxBitmap(alignt_xpm);
    toolBarBitmaps[4] = wxBitmap(vert_xpm);
    toolBarBitmaps[5] = wxBitmap(horiz_xpm);
    toolBarBitmaps[6] = wxBitmap(stretchhoriz_xpm);
    toolBarBitmaps[7] = wxBitmap(stretchvert_xpm);
    toolBarBitmaps[8] = wxBitmap(borderl_xpm);
    toolBarBitmaps[9] = wxBitmap(borderr_xpm);
    toolBarBitmaps[10] = wxBitmap(bordert_xpm);
    toolBarBitmaps[11] = wxBitmap(borderb_xpm);
    toolBarBitmaps[12] = wxBitmap(stretch_xpm);
    toolBarBitmaps[15] = wxBitmap(insertsizer_xpm);
    toolBarBitmaps[16] = wxBitmap(sizerhelp_xpm);
    toolBarBitmaps[20] = wxBitmap(helpclass_xpm);

    wxSize toolBarSize = wxDefaultSize;

#ifdef __WXMAC__
    toolBarSize = wxSize(100, 30);
#endif

    m_sizerToolBar->AddTool(wbID_INSERT_SIZER, wxEmptyString, toolBarBitmaps[15], wxNullBitmap, wxITEM_NORMAL, _("Insert a sizer"));
    m_sizerToolBar->AddSeparator();
    m_sizerToolBar->AddTool(wbID_ALIGN_LEFT, wxEmptyString, toolBarBitmaps[0], wxNullBitmap, wxITEM_CHECK, _("Align left"));
    m_sizerToolBar->AddTool(wbID_ALIGN_RIGHT, wxEmptyString, toolBarBitmaps[1], wxNullBitmap, wxITEM_CHECK, _("Align right"));
    m_sizerToolBar->AddTool(wbID_ALIGN_CENTRE_HORIZ, wxEmptyString, toolBarBitmaps[5], wxNullBitmap, wxITEM_CHECK, _("Align centre horizontally"));
    m_sizerToolBar->AddTool(wbID_ALIGN_STRETCH_HORIZ, wxEmptyString, toolBarBitmaps[6], wxNullBitmap, wxITEM_CHECK, _("Expand horizontally"));
    m_sizerToolBar->AddSeparator();
    m_sizerToolBar->AddTool(wbID_ALIGN_TOP, wxEmptyString, toolBarBitmaps[3], wxNullBitmap, wxITEM_CHECK, _("Align top"));
    m_sizerToolBar->AddTool(wbID_ALIGN_BOTTOM, wxEmptyString, toolBarBitmaps[2], wxNullBitmap, wxITEM_CHECK, _("Align bottom"));
    m_sizerToolBar->AddTool(wbID_ALIGN_CENTRE_VERT, wxEmptyString, toolBarBitmaps[4], wxNullBitmap, wxITEM_CHECK, _("Align centre vertically"));
    m_sizerToolBar->AddTool(wbID_ALIGN_STRETCH_VERT, wxEmptyString, toolBarBitmaps[7], wxNullBitmap, wxITEM_CHECK, _("Expand vertically"));
    m_sizerToolBar->AddSeparator();
    m_sizerToolBar->AddTool(wbID_BORDER_LEFT, wxEmptyString, toolBarBitmaps[8], wxNullBitmap, wxITEM_CHECK, _("Left border"));
    m_sizerToolBar->AddTool(wbID_BORDER_TOP, wxEmptyString, toolBarBitmaps[10], wxNullBitmap, wxITEM_CHECK, _("Top border"));
    m_sizerToolBar->AddTool(wbID_BORDER_RIGHT, wxEmptyString, toolBarBitmaps[9], wxNullBitmap, wxITEM_CHECK, _("Right border"));
    m_sizerToolBar->AddTool(wbID_BORDER_BOTTOM, wxEmptyString, toolBarBitmaps[11], wxNullBitmap, wxITEM_CHECK, _("Bottom border"));
    m_sizerToolBar->AddSeparator();
    m_sizerToolBar->AddTool(wbID_STRETCH_FACTOR, wxEmptyString, toolBarBitmaps[12], wxNullBitmap, wxITEM_CHECK, _("Toggle the stretch factor"));
    m_sizerToolBar->AddSeparator();
    m_sizerToolBar->AddTool(wbID_DESCRIBE_ELEMENT, wxEmptyString, toolBarBitmaps[16], wxNullBitmap, wxITEM_CHECK, _("Describe the selected item."));    
    m_sizerToolBar->AddTool(wbID_CLASS_HELP, wxEmptyString, toolBarBitmaps[20], wxNullBitmap, wxITEM_NORMAL, _("Show wxWidgets help on this class."));    
    m_sizerToolBar->Realize();
}

/// Create popup menus
void wbPropertyEditor::CreatePopupMenus()
{
    m_sizerMenu = new wxMenu;

    m_sizerMenu->Append(wbID_NEW_SIZER_BOX_HORIZ, wbPrependCtrlAccel(_T("wxBoxSizer (horizontal)\tAlt+H")));
    m_sizerMenu->Append(wbID_NEW_SIZER_BOX_VERT, wbPrependCtrlAccel(_T("wxBoxSizer (vertical)\tAlt+V")));
    m_sizerMenu->Append(wbID_NEW_SIZER_STATICBOX_HORIZ, _T("wxStaticBoxSizer (horizontal)"));
    m_sizerMenu->Append(wbID_NEW_SIZER_STATICBOX_VERT, _T("wxStaticBoxSizer (vertical)"));
    m_sizerMenu->Append(wbID_NEW_SIZER_GRID, _T("wxGridSizer"));
    m_sizerMenu->Append(wbID_NEW_SIZER_FLEX, _T("wxFlexGridSizer"));
#if wbUSE_GRID_BAG_SIZER
    // if (wxGetApp().GetShareware().IsFeatureEnabled(wbFEATURE_GRIDBAGSIZER))
        m_sizerMenu->Append(wbID_NEW_SIZER_GRID_BAG, _T("wxGridBagSizer"));
#endif
#if wbUSE_STDDIALOGBUTTONSIZER
    m_sizerMenu->Append(wbID_NEW_STDDIALOGBUTTONSIZER, _T("wxStdDialogButtonSizer"));
#endif
    m_sizerMenu->Append(wbID_NEW_SPACER, _("Spacer\tAlt+Space"));

    m_sizerMenu->AppendSeparator();
    m_sizerMenu->AppendCheckItem(wbID_ALIGN_LEFT, _("Align Left"));
    m_sizerMenu->AppendCheckItem(wbID_ALIGN_RIGHT, _("Align Right"));
    m_sizerMenu->AppendCheckItem(wbID_ALIGN_CENTRE_HORIZ, _("Align Centre Horizontally"));
    m_sizerMenu->AppendCheckItem(wbID_ALIGN_STRETCH_HORIZ, _("Expand Horizontally"));
    m_sizerMenu->AppendSeparator();
    m_sizerMenu->AppendCheckItem(wbID_ALIGN_TOP, _("Align Top"));
    m_sizerMenu->AppendCheckItem(wbID_ALIGN_BOTTOM, _("Align Bottom"));
    m_sizerMenu->AppendCheckItem(wbID_ALIGN_CENTRE_VERT, _("Align Centre Vertically"));
    m_sizerMenu->AppendCheckItem(wbID_ALIGN_STRETCH_VERT, _("Expand Vertically"));
    m_sizerMenu->AppendSeparator();
    m_sizerMenu->AppendCheckItem(wbID_BORDER_LEFT, _("Left Border"));
    m_sizerMenu->AppendCheckItem(wbID_BORDER_TOP, _("Top Border"));
    m_sizerMenu->AppendCheckItem(wbID_BORDER_RIGHT, _("Right Border"));
    m_sizerMenu->AppendCheckItem(wbID_BORDER_BOTTOM, _("Bottom Border"));
    m_sizerMenu->AppendSeparator();
    m_sizerMenu->AppendCheckItem(wbID_STRETCH_FACTOR, _("Stretch Factor"));
}

/// Show the sizer menu.
void wbPropertyEditor::OnNewSizer(wxCommandEvent& event)
{
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);
    PopupMenu(m_sizerMenu, ptClient);
}

void wbPropertyEditor::OnUpdateNewElement(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    event.Enable(doc != NULL &&
        !doc->GetProxy()->IsKindOf(CLASSINFO(wbStandaloneMenuBarProxy)) &&
        !doc->GetProxy()->IsKindOf(CLASSINFO(wbStandaloneMenuProxy)) &&
        ((doc->GetProxy() && doc->GetProxy()->IsContainer()) ||
        (doc->GetProxy() && doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsContainer())));
}

void wbPropertyEditor::CreateControls(wxWindow* parent)
{
    m_elementTitleTextCtrl = new wxTextCtrl(this, -1, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY);
    wxBitmap detailsIcon(ellipsis_xpm);

    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

#if wbUSE_TOOL_PALETTE
    if (!pmGetProjectManager().GetConfigValueBool(_T("General/UseClassicElementToolBars")))
    {
        CreatePopupMenus();
        CreateSizerToolBar();
        item0->Add( m_sizerToolBar, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP|wxBOTTOM, 5);
    }
#endif

    wxBoxSizer *item1 = new wxBoxSizer( wxHORIZONTAL );

    wxTextCtrl *item2 = m_elementTitleTextCtrl;
    item1->Add( item2, 1, /*wxGROW|*/wxALIGN_CENTER_VERTICAL|wxALL, 5 );


//    wxBitmapButton *item3a = new wxBitmapButton( parent, wbID_ATTRIBUTE_EDITOR_EDIT_DETAILS, detailsIcon, wxDefaultPosition, wxSize(-1, -1));
#if !wbUSE_GENERAL_ADVANCED_STUFF
    wxButton *item3a = new wxButton( parent, wbID_ATTRIBUTE_EDITOR_EDIT_DETAILS, _("Edit..."), wxDefaultPosition, wxSize(-1, -1));
    item1->Add( item3a, 0, wxALIGN_CENTRE|wxRIGHT|wxTOP|wxBOTTOM, 5 );
#endif

    item0->Add( item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5 );

    int sashPos = 100;
    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
    if (dialogModule)
        sashPos = dialogModule->GetPropertyEditorSplitterSize();

    m_splitterWindow = new wxSplitterWindow(parent, wbID_PROPERTY_EDITOR_SPLITTER, wxDefaultPosition, wxSize(500, 400),
        wxBORDER_NONE|wxNO_FULL_REPAINT_ON_RESIZE
#ifdef __WXMAC__
        |wxSP_LIVE_UPDATE
#endif
        );

    m_splitterWindow->SetWindowStyle(m_splitterWindow->GetWindowStyle() & ~wxTAB_TRAVERSAL);
    m_splitterWindow->SetMinimumPaneSize(10);

    m_propertyDescriptionWindow = new wxHtmlWindow(m_splitterWindow, wbID_ATTRIBUTE_EDITOR_DESCRIPTION, wxDefaultPosition, wxSize(200, 60), wbGetControlBorderStyle());

    // Need this or the splitter won't be resizeable due to the window
    // having the initial size as minimum size
    m_propertyDescriptionWindow->SetInitialSize(wxSize(100, 20));

#if defined(__WXGTK20__)
    int fontSize = 11;
    m_propertyDescriptionWindow->SetStandardFonts(fontSize);
#endif

    m_propertyDescriptionWindow->SetBorders(2);

#if wbUSE_PROPERTYGRID

    if (GetTabbedEditorMode())
    {
        int propEditorStyle =
            wxPG_HIDE_MARGIN|
            wxPG_TOOLBAR|
            wxTAB_TRAVERSAL;
        
#if 0
        int propEditorStyle =
            // wxPG_BOLD_MODIFIED |
            // wxPG_AUTO_SORT |
            wxPG_HIDE_MARGIN|
            // wxPG_STATIC_SPLITTER |
            //wxPG_TOOLTIPS |
            // wxPG_HIDE_CATEGORIES |
            //wxPG_LIMITED_EDITING |
            // wxTAB_TRAVERSAL |
            wxPG_TOOLBAR |
            //wxPG_DESCRIPTION |
            wxBORDER_SUNKEN;
#endif
        
        int extraStyles = 0;
        // JACS
        // External border looks better on Mac especially when using wxAuiToolBar for
        // manager's toolbar
#if !(defined(__WXMAC_) && wxCHECK_VERSION(2,9,0))
        // INTERNAL BORDER

        // If we have an internal border, then keep the toolbar divider above, and
        // don't draw a toolbar separator below.
#else
        // EXTERNAL BORDER
        propEditorStyle |= wbGetControlBorderStyle();
        propEditorStyle |= wxPG_NO_INTERNAL_BORDER;
        extraStyles = wxPG_EX_NO_TOOLBAR_DIVIDER|wxPG_EX_TOOLBAR_SEPARATOR;
#endif

        m_attributeEditorGridManager = new wxPropertyGridManager;
        m_attributeEditorGridManager->Create(m_splitterWindow, wbID_ATTRIBUTE_EDITOR_GRID , wxPoint(0, 0), wxSize(500, 100),
            propEditorStyle);
        m_attributeEditorGridManager->SetExtraStyle(m_attributeEditorGridManager->GetExtraStyle()|extraStyles);
        
        m_attributeEditorGridManager->AddPage(wxT("Main"), wxBitmap(prop_page_main_16x16_xpm));
#if wbUSE_CONTROLDERIVATION
        m_attributeEditorGridManager->AddPage(wxT("Class"), wxBitmap(prop_page_class_16x16_xpm));
#endif
        m_attributeEditorGridManager->AddPage(wxT("Styles"), wxBitmap(prop_page_styles_16x16_xpm));
        m_attributeEditorGridManager->AddPage(wxT("Size"), wxBitmap(prop_page_size_16x16_xpm));
        m_attributeEditorGridManager->AddPage(wxT("Sizer"), wxBitmap(prop_page_sizers_16x16_xpm));
        m_attributeEditorGridManager->AddPage(wxT("AUI"), wxBitmap(prop_page_aui_16x16_xpm));
#if wbUSE_DATA_EXCHANGE
        m_attributeEditorGridManager->AddPage(wxT("Data Transfer"), wxBitmap(prop_page_data_exchange_16x16_xpm));
#endif
    }
    else
    {
        int propEditorStyle = wxTAB_TRAVERSAL;

            // wxPG_BOLD_MODIFIED |
            // wxPG_AUTO_SORT |
            // wxPG_HIDE_MARGIN|
            // wxPG_STATIC_SPLITTER |
            //wxPG_TOOLTIPS |
            // wxPG_HIDE_CATEGORIES |
            //wxPG_LIMITED_EDITING |
            // wxTAB_TRAVERSAL |
            //wxPG_TOOLBAR |
            //wxPG_DESCRIPTION |
            // wxBORDER_NONE;
        
        // if (GetWindowStyle() & wbPE_NO_MARGINS)
        //    propEditorStyle |= wxPG_HIDE_MARGIN;
        
        m_attributeEditorPropertyGrid = new wxPropertyGrid(m_splitterWindow, wbID_ATTRIBUTE_EDITOR_GRID , wxPoint(0, 0), wxSize(100, 100),
            propEditorStyle);
    }

    // Must be called *after* creation of a property grid, or standard editors won't be initialized
    wbPropertyGridExtrasInit();        
    
#else
    m_attributeEditorPropertyGrid = new wbPropertyEditorGrid(m_splitterWindow, wbID_ATTRIBUTE_EDITOR_GRID , wxPoint(0, 0), wxSize(200, 100), wxBORDER_SUNKEN | wxWANTS_CHARS);
#endif

    m_splitterWindow->SplitHorizontally(m_propertyDescriptionWindow, GetAttributeEditorWindow(), sashPos);

    if (!wbDialogView::GetShowDescriptionWindow())
        ShowDescriptionWindow(FALSE);

    item0->Add( m_splitterWindow, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5 );

    this->SetAutoLayout( TRUE );
    this->SetSizer( item0 );

    /// Add help text
    m_elementTitleTextCtrl->SetHelpText(_("The title of the element being edited."));
    FindWindow(wbID_ATTRIBUTE_EDITOR_EDIT_DETAILS)->SetHelpText(_("Click to use an appropriate editor for the selected property (if any)."));
    FindWindow(wbID_ATTRIBUTE_EDITOR_GRID)->SetHelpText(_("Shows the properties of the selected element."));
    FindWindow(wbID_ATTRIBUTE_EDITOR_DESCRIPTION)->SetHelpText(_("Shows a description of the selected property, or a summary of the whole element."));

#if !wbUSE_PROPERTYGRID
    /// Set up the grid to display properties
    m_attributeEditorGrid->RegisterDataType(wbGRID_VALUE_STRING,
                             new wxGridCellStringRenderer,

// Why did we override it? It doesn't play well with 2.8.0
#if wxCHECK_VERSION(2,8,0)
                             new wxGridCellTextEditor);
#else
                             new wbGridCellTextEditor);
#endif

    m_attributeEditorGrid->CreateGrid( 0, 2, wxGrid::wxGridSelectRows );
    m_attributeEditorGrid->SetRowLabelSize(0);
    m_attributeEditorGrid->SetColLabelSize(18);

    wxArrayString columns;
    columns.Add(_("Name"));
    columns.Add(_("Value"));

    m_attributeEditorGrid->SetColSize(0, 140);
    m_attributeEditorGrid->SetColSize(1, 80);

    m_attributeEditorGrid->SetColumnsToDisplay(columns);
    m_attributeEditorGrid->DisplayLabels();

    m_attributeEditorGrid->SetStretchableColumn(1);

//    m_attributeEditorGrid->SetDefaultCellBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE ));
    m_attributeEditorGrid->SetDefaultCellBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    m_attributeEditorGrid->SetDefaultCellTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
#endif
}

/// Show/hide the description control
void wbPropertyEditor::ShowDescriptionWindow(bool show)
{
    if (!show)
    {
        if (m_splitterWindow->IsSplit())
            m_splitterWindow->Unsplit(m_propertyDescriptionWindow);
    }
    else
    {
        wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
        m_propertyDescriptionWindow->Show(TRUE);
        if (!m_splitterWindow->IsSplit())
        {
            m_splitterWindow->SplitHorizontally(m_propertyDescriptionWindow, GetAttributeEditorWindow(), dialogModule->GetPropertyEditorSplitterSize());
        }
    }
}

/// Set the editor focus
void wbPropertyEditor::SetEditorFocus()
{
    GetAttributeEditorGrid()->SetFocus();
}

/// Finish any edits
void wbPropertyEditor::FinishEditing()
{
#if wbUSE_PROPERTYGRID
    GetAttributeEditorGrid()->ClearSelection();

    // Otherwise any events generated by this may
    // be processed too late and cause a crash.
    wxTheApp->ProcessPendingEvents();

    wxIdleEvent event;
    OnIdle(event);
#endif
}

/// Clear grid editor
void wbPropertyEditor::ClearEditor()
{
#if wbUSE_PROPERTYGRID
    FinishEditing();

    if (GetTabbedEditorMode())
    {
        size_t i;
        for (i = 0; i < m_attributeEditorGridManager->GetPageCount(); i++)
            m_attributeEditorGridManager->ClearPage(i);
    }
    else
        m_attributeEditorPropertyGrid->Clear();

    m_proxy = NULL;

#else
    m_attributeEditorGrid->ClearAttributes();
#endif

    ShowProxyDescription(NULL);
    m_elementTitleTextCtrl->SetValue(_T(""));
}

/// Handles detailed editing event.
void wbPropertyEditor::OnEditDetails(wxCommandEvent& event)
{
    wxWindow* parentFrame = this;
    while (parentFrame && !parentFrame->IsKindOf(CLASSINFO(wxFrame)))
        parentFrame = parentFrame->GetParent();

    EditDetails(parentFrame);
}

/// Handles detailed editing update event.
void wbPropertyEditor::OnUpdateEditDetails(wxUpdateUIEvent& event)
{
    event.Enable(CanEditDetails());
}

/// Can we edit the details of the selected property?
bool wbPropertyEditor::CanEditDetails()
{
    if (!m_proxy)
        return FALSE;

#if wbUSE_PROPERTYGRID
    wxPGProperty* row;
#else
    int row;
#endif
    wbProperty* prop = FindSelectedProperty(& row);
    return CanEditDetails(prop);
}

bool wbPropertyEditor::CanEditDetails(wbProperty* prop)
{
    if (!prop || prop->GetEditorType().IsEmpty())
        return FALSE;
    // Not implemented yet
    if (prop->GetEditorType() == wxT("choice"))
        return FALSE;
    return TRUE;
}

/// Shows the proxy
void wbPropertyEditor::ShowProxy(wbProxy* proxy)
{
#if wbUSE_PROPERTYGRID

    int lastPage = -1;
    if (GetTabbedEditorMode())
    {
        lastPage = m_attributeEditorGridManager->GetSelectedPage();
    }

    bool propertyValueFocused = GetAttributeEditorGrid()->IsEditorFocused();

    ClearEditor();

    if (proxy)
    {
        // First delete any temporary properties from the
        // data because they'll interfere with the
        // property list <-> grid rows mapping
        proxy->GetProperties().RemoveHiddenProperties();
        
        m_proxy = proxy;

        UpdateTitle();
        if (wbDialogView::GetDescribeElement())
        {
            ShowProxyDescription(proxy);
        }

        // m_attributeEditorGrid->Freeze();

        // if (GetWindowStyle() & wbPE_NO_MARGINS)
        if (GetTabbedEditorMode())
        {
            wxObjectList::compatibility_iterator node = m_proxy->GetProperties().GetList().GetFirst();
            while (node)
            {
                wbProperty* prop = (wbProperty*) node->GetData();
                DisplayProperty(prop, false);
                
                node = node->GetNext();
            }

            {
                if (lastPage != -1)
                    m_attributeEditorGridManager->SelectPage(lastPage);
            }

            if (!m_lastAttribute.IsEmpty())
            {
                wxPGProperty* id = m_attributeEditorGridManager->GetPropertyByName(m_lastAttribute);
                if (id)
                {
                    if (lastPage == -1 || (m_attributeEditorGridManager->GetPageByState(id->GetParentState()) == lastPage))
                    {
                        m_attributeEditorGridManager->SelectProperty(id, propertyValueFocused);
                        m_attributeEditorGridManager->EnsureVisible(id);
                    }
                }
            }

#if 0
            wxSize sz = GetSize();
            wxPrintf(wxT("In ShowProxy, width is %d\n"), sz.x);
#endif
            // if (!m_contentInitialized)
            {
#if 0 // wxCHECK_VERSION(2,9,0)
                m_attributeEditorGridManager->SetSplitterPosition(180);
#else
                size_t i;
                for (i = 0; i < m_attributeEditorGridManager->GetPageCount(); i++)
                    m_attributeEditorGridManager->SetPageSplitterLeft(i);
#endif
            }
        }
        else
        {
            m_attributeEditorPropertyGrid->Freeze();

            FindCategories();

            size_t c;
            for (c = 0; c < m_categories.GetCount(); c++)
            {
                wxString category = m_categories[c];
                wxString categoryDisplayName = m_categoryDisplayNames[c];
                wxPGProperty* cat = new wxPropertyCategory(categoryDisplayName);
                m_attributeEditorPropertyGrid->Append(cat);

                int idx = m_categories.Index(category);
                if (idx != -1)
                {
                    bool expanded = (m_categoryExpanded[idx] == 1);
                    if (!expanded)
                        m_attributeEditorPropertyGrid->Collapse(cat);
                }
            }
            
            wxObjectList::compatibility_iterator node = m_proxy->GetProperties().GetList().GetFirst();
            while (node)
            {
                wbProperty* prop = (wbProperty*) node->GetData();
                DisplayProperty(prop, false);
                
                node = node->GetNext();
            }

            if (!m_lastAttribute.IsEmpty())
            {
                wxPGProperty* id = m_attributeEditorPropertyGrid->GetPropertyByName(m_lastAttribute);
                if (id)
                {
                    m_attributeEditorPropertyGrid->SelectProperty(id);
                    m_attributeEditorPropertyGrid->EnsureVisible(id);
                }
            }

            // if (!m_contentInitialized)
                m_attributeEditorPropertyGrid->SetSplitterLeft();

            // This is important or the grid may not be shown correctly initially
            // (height of the canvas is zero).
            m_attributeEditorPropertyGrid->Thaw();
        }

        m_contentInitialized = true;

        // m_attributeEditorGrid->Thaw();

        // TODO: select and scroll into view the last-selected attribute
    }
    else
    {
        m_proxy = NULL;
    }
    // Try to fix blank initial page in some cases
    if (m_attributeEditorGridManager)
    {
#if wxCHECK_VERSION(2,9,0)
        wxPropertyGrid* grid = m_attributeEditorGridManager->GetGrid();
#else
        wxPropertyGrid* grid = m_attributeEditorGridManager->GetPropertyGrid();
#endif
        wxSizeEvent sizeEvent(grid->GetSize(),0);

#if wxCHECK_VERSION(2,9,0)
        grid->ProcessWindowEvent(sizeEvent);
#else
        grid->ProcessEvent(sizeEvent);
#endif
    }

#else
    if (m_attributeEditorGrid->IsCellEditControlEnabled())
        m_attributeEditorGrid->SaveEditControlValue();

    ClearEditor();
    if (proxy)
    {
        // First delete any temporary properties from the
        // proxy because they'll interfere with the
        // property list <-> grid rows mapping
        proxy->GetProperties().RemoveHiddenProperties();
        
        m_proxy = proxy;

        UpdateTitle();
        if (wbDialogView::GetDescribeElement())
        {
            ShowProxyDescription(proxy);
        }

        // Save and restore last attribute since OnSelectCell
        // gets called from within AppendRows
        wxString tempLastAttribute = m_lastAttribute;

        m_attributeEditorGrid->AppendRows(m_proxy->GetProperties().GetCount());

        m_lastAttribute = tempLastAttribute ;

        wxObjectList::compatibility_iterator node = m_proxy->GetProperties().GetList().GetFirst();
        int i = 0;
        int selRow = -1;
        while (node)
        {
            wbProperty* prop = (wbProperty*) node->GetData();
            DisplayProperty(prop, false);

            if (!m_lastAttribute.IsEmpty() && prop->GetName() == m_lastAttribute)
                selRow = i;

            i ++;
            node = node->GetNext();
        }

        if (selRow > -1)
        {
            m_attributeEditorGrid->MakeCellVisible(selRow, 0);
            m_attributeEditorGrid->SelectRow(selRow, false);
            m_attributeEditorGrid->SetGridCursor(selRow, 0);
        }
        else
        {
            m_lastAttribute = wxEmptyString;
        }

        // Make sure scrollbars are up-to-date, etc.
        wxSizeEvent event(m_attributeEditorGrid->GetSize(), m_attributeEditorGrid->GetId());
        m_attributeEditorGrid->GetEventHandler()->ProcessEvent(event);
    }
    else
    {
        m_proxy = NULL;
    }
#endif
}

void wbPropertyEditor::ShowProxyDescription(wbProxy* proxy)
{
    wxString bodyString = wbGetSystemColoursBodyTag();

    if (!proxy)
    {
        wxString blankPage(wxT("<HTML>"));
        blankPage << bodyString << wxT("</BODY></HTML>");
        m_propertyDescriptionWindow->SetPage(blankPage);
        return;
    }

    wxString descr1 = proxy->GetEnglishDescriptionElement();
    wxString descr2 = proxy->GetEnglishDescriptionSizerRole();

    //wbConvertTextToHTML(descr1);
    //wbConvertTextToHTML(descr2);

    wxString str;
    str << wxT("<HTML>") << bodyString << wxT("<FONT SIZE=-1>") ;
    str << descr1;
    if (!descr1.IsEmpty() && !descr2.IsEmpty())
        str << wxT("<P>");
    if (!descr2.IsEmpty())
        str << descr2;

    str << wxT("</FONT></BODY></HTML>");

    m_propertyDescriptionWindow->SetPage(str);
}

wxColour wbPropertyEditor::sm_normalColour;
wxColour wbPropertyEditor::sm_darkColour;

#if !wbUSE_PROPERTYGRID
wxColour wbPropertyEditor::sm_sizerColour;
wxColour wbPropertyEditor::sm_styleColour;
wxColour wbPropertyEditor::sm_dataVariableColour;
wxColour wbPropertyEditor::sm_customisationColour;
wxColour wbPropertyEditor::sm_eventSourcesColour;
#endif

/// Set up colours
void wbPropertyEditor::SetupColours(bool notifyObjects)
{
    sm_normalColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
    sm_darkColour = wxColour(240, 240, 240);

    if (pmGetProjectManager().GetConfigValueBool(wxT("General/ColourProperties")))
    {
        sm_darkColour = wxColour(240, 240, 240);
#if !wbUSE_PROPERTYGRID
        sm_sizerColour = wxColour(252, 253, 147);
        sm_styleColour = wxColour(221, 222, 255);
        sm_dataVariableColour = wxColour(255, 231, 231);
        sm_customisationColour = wxColour(206, 242, 217);
        sm_eventSourcesColour = wxColour(246, 216, 216);
#endif
    }
    else
    {
        sm_darkColour = sm_normalColour;

#if !wbUSE_PROPERTYGRID
        sm_sizerColour = sm_normalColour;
        sm_styleColour = sm_normalColour;
        sm_dataVariableColour = sm_normalColour;
        sm_customisationColour = sm_normalColour;
        sm_eventSourcesColour = sm_normalColour;
#endif
    }

    if (notifyObjects)
    {
        wxObjectList::compatibility_iterator node = sm_propertyEditors.GetFirst();
        while (node)
        {
            wbPropertyEditor* editor = (wbPropertyEditor*) node->GetData();
            editor->UpdateProxy(false);

            node = node->GetNext();
        }
    }
}

/// The user changed the colour scheme
void wbPropertyEditor::OnSysChangeColour(wxSysColourChangedEvent& event)
{
    SetupColours();
    event.Skip();
}

/// Determine background colour for this property.
void wbPropertyEditor::DeterminePropertyColour(wbProperty* prop, wxColour& colour)
{
#if wbUSE_PROPERTYGRID
    const wxColour& lightColour = sm_normalColour;
    const wxColour& darkColour = sm_darkColour;

    wxPGProperty* id = GetAttributeEditorContainer()->GetPropertyByName(GetFullPropertyName(prop));
#if wxCHECK_VERSION(2,9,0)
    int index = id->GetIndexInParent();
#else
    int index = GetAttributeEditorContainer()->GetPropertyIndex(id);
#endif

    bool oddNumber = (index & 0x01) != 0;

    if (oddNumber)
        colour = lightColour;
    else
        colour = darkColour;
#else
    const wxString& name = prop->GetName();
    if (name == wxT("Width") || name == wxT("Height") ||
        name == wxT("X") || name == wxT("Y") ||
        name == wxT("Stretch factor") || name == wxT("Border") ||
        name == wxT("wxLEFT") || name == wxT("wxRIGHT") ||
        name == wxT("wxTOP") || name == wxT("wxBOTTOM") ||
        name == wxT("wxSHAPED") || name == wxT("wxADJUST_MINSIZE") || name == wxT("wxFIXED_MINSIZE") ||
        name == wxT("AlignH") || name == wxT("AlignV") ||
        name == wxT("Fit to content"))

        colour = sm_sizerColour;
    else if (prop->GetGroupName() == wxT("window-style") ||
             prop->GetGroupName() == wxT("window-style-ex") ||
             name == wxT("Custom styles"))
        colour = sm_styleColour;
    else if (name == wxT("Data variable") ||
             name == wxT("Data validator"))
        colour = sm_dataVariableColour;
    else if (name == wxT("Custom arguments") ||
             name == wxT("Custom ctor arguments"))
        colour = sm_customisationColour;
    else if (name == wxT("Event sources"))
        colour = sm_eventSourcesColour;
    else
        colour = sm_normalColour;
#endif
}

/// Update the title at the top of the property editor
void wbPropertyEditor::UpdateTitle()
{
    if (m_proxy)
    {
        wxString name;
        wxString typeName(m_proxy->GetCPPBaseClassName());
        wxString idName(m_proxy->GetPropertyString(_T("Id name")));
        if (!idName.IsEmpty())
            name = typeName + _T(": ") + idName ;
        else
            name = typeName;
        m_elementTitleTextCtrl->SetValue(name);
    }
}

/// Updates the proxy display, assuming it was already displayed.
void wbPropertyEditor::UpdateProxy(bool valueOnly)
{
#if wbUSE_PROPERTYGRID
    if (m_proxy)
    {
        size_t count = m_proxy->GetProperties().GetCount();
        size_t i;
        for (i = 0; i < count; i++)
        {
            wbProperty* prop = m_proxy->GetProperties().GetNth(i);
            DisplayProperty(prop, valueOnly);
        }

        // The English description may have changed.
        if (wbDialogView::GetDescribeElement())
            ShowProxyDescription(m_proxy);
    }
#else
    if (m_attributeEditorGrid->IsCellEditControlEnabled())
        m_attributeEditorGrid->SaveEditControlValue();
    if (m_proxy)
    {
        UpdateTitle();

        wxObjectList::compatibility_iterator node = m_proxy->GetProperties().GetList().GetFirst();
        int i = 0;
        while (node)
        {
            wbProperty* prop = (wbProperty*) node->GetData();
            DisplayProperty(prop, valueOnly);

            i ++;
            node = node->GetNext();
        }
        // Make sure scrollbars are up-to-date, etc.
        wxSizeEvent event(m_attributeEditorGrid->GetSize(), this->GetId());
        m_attributeEditorGrid->GetEventHandler()->ProcessEvent(event);
#ifdef __WXMAC__
        m_attributeEditorGrid->Refresh();
#endif

        // The English description may have changed.
        if (wbDialogView::GetDescribeElement())
            ShowProxyDescription(m_proxy);
    }
#endif
}

/// Display attribute at given row
bool wbPropertyEditor::DisplayProperty(wbProperty* prop, bool valueOnly)
{
#if wbUSE_PROPERTYGRID
    wxPGProperty* id = FindPropertyId(prop);
    bool propertyExists = id != NULL;

    //wxPGId idRoot;
    wxPGProperty* idParent = NULL;

    if (!propertyExists)
    {
        if (GetTabbedEditorMode())
        {
            wxString parentName = wxT("Main");
            if (!prop->GetParentName().IsEmpty())
                parentName = prop->GetParentName();
            
            int pageTarget = m_attributeEditorGridManager->GetPageByName(parentName);
            if (pageTarget == wxNOT_FOUND)
            {
                wxASSERT_MSG(false, wxString::Format(wxT("Page %s not found!"), parentName.c_str()));
                parentName = wxT("Main");
                pageTarget = 0;
            }
            
            //m_attributeEditorGridManager->SetTargetPage(pageTarget);
            m_attributeEditorGridManager->SelectPage(pageTarget);
            
            int pageIndex = m_attributeEditorGridManager->GetPageByName(parentName);
            if (pageIndex != -1)
                idParent = m_attributeEditorGridManager->GetPageRoot(pageIndex);
        }
        else
        {
            wxPGProperty* idRoot = m_attributeEditorPropertyGrid->GetRoot();
            wxString parentName = FindDisplayNameForCategory(prop->GetParentName());
            if (parentName.IsEmpty())
                parentName = wxT("Basic");
            
            idParent = m_attributeEditorPropertyGrid->GetPropertyByName(parentName);
            if (!idParent)
            {
                idParent = m_attributeEditorPropertyGrid->Append(new wxPropertyCategory(parentName, wxPG_LABEL));
                
                // TODO: make collapsed state persist
                m_attributeEditorPropertyGrid->Collapse(idParent);
            }
        }
    }

    // Set the value type
    if (prop->GetEditorType() == _T("choice"))
    {
        wxString val = wbConvertToSingleText(prop->GetValue());
        if (!propertyExists)
            id = AppendIn(idParent, new wxEnumProperty(prop->GetDisplayName(), wxPG_LABEL, prop->GetChoices()));
        SetPropertyValue(id, val);
    }
    else if (prop->GetEditorType() == _T("editablechoice"))
    {
        wxString val = wbConvertToSingleText(prop->GetValue());
        if (!propertyExists)
            id = AppendIn(idParent, new wxEditEnumProperty(prop->GetDisplayName(), wxPG_LABEL, prop->GetChoices(), wxArrayInt(), val));
        SetPropertyValue(id, val);
    }
    // Any id from this proxy
    else if (prop->GetEditorType() == _T("identifier"))
    {
        wxString val = wbConvertToSingleText(prop->GetValue());
        wxArrayString arrStr;
        wbProxy* topProxy = m_proxy->FindTopLevelProxy();
        if (topProxy)
        {
            topProxy->FindAllIdentifiers(arrStr);
        }
        size_t i;
        for (i = 0; i < wbProxy::GetStandardIdentifierNames().GetCount(); i++)
        {
            if (arrStr.Index(wbProxy::GetStandardIdentifierNames()[i]) == wxNOT_FOUND)
                arrStr.Add(wbProxy::GetStandardIdentifierNames()[i]);
        }
        arrStr.Sort();

        if (!propertyExists)
            id = AppendIn(idParent, new wxEditEnumProperty(prop->GetDisplayName(), wxPG_LABEL, arrStr, wxArrayInt(), val));
        SetPropertyValue(id, val);
    }
    // Any id from this project
    else if (prop->GetEditorType() == _T("identifier-global"))
    {
        wxString val = wbConvertToSingleText(prop->GetValue());
        wxArrayString arrStr;
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        dialogModule->FindAllIdentifiers(arrStr, m_proxy);
        
        size_t i;
        for (i = 0; i < wbProxy::GetStandardIdentifierNames().GetCount(); i++)
        {
            if (arrStr.Index(wbProxy::GetStandardIdentifierNames()[i]) == wxNOT_FOUND)
                arrStr.Add(wbProxy::GetStandardIdentifierNames()[i]);
        }
        arrStr.Sort();

        if (!propertyExists)
            id = AppendIn(idParent, new wxEditEnumProperty(prop->GetDisplayName(), wxPG_LABEL, arrStr, wxArrayInt(), val));
        SetPropertyValue(id, val);
    }
    // Frame, dialog or wizard identifiers only
    else if (prop->GetEditorType() == _T("identifier-toplevel"))
    {
        wxString val = wbConvertToSingleText(prop->GetValue());
        wxArrayString arrStr;
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        dialogModule->FindAllIdentifiers(arrStr, m_proxy, true);
        
        arrStr.Sort();
        
        if (!propertyExists)
            id = AppendIn(idParent, new wxEditEnumProperty(prop->GetDisplayName(), wxPG_LABEL, arrStr, wxArrayInt(), val));
        SetPropertyValue(id, val);
    }
    else if (prop->GetEditorType() == _T("variable"))
    {
        wxString val = wbConvertToSingleText(prop->GetValue());
        wxArrayString variables;
        m_proxy->FindAncestorVariableNames(variables);
        variables.Sort();
        
        if (!propertyExists)
            id = AppendIn(idParent, new wxEditEnumProperty(prop->GetDisplayName(), wxPG_LABEL, variables, wxArrayInt(), val));
        SetPropertyValue(id, val);
    }
    else if (prop->GetEditorType() == _T("image"))
    {
        wxArrayString imageFilenames;
        m_proxy->EnumerateAllImages(imageFilenames, NULL);
        imageFilenames.Sort();
        
        if (!propertyExists)
            id = AppendIn(idParent, new wxEditEnumProperty(prop->GetDisplayName(), wxPG_LABEL, imageFilenames, wxArrayInt()));
        SetPropertyValue(id, wbConvertToSingleText(prop->GetValue()));
        GetAttributeEditorContainer()->SetPropertyEditor (id, wxPGEditor_ComboBoxAndButton);
        
    }
    else if (prop->GetEditorType() == _T("integer") || prop->GetVariant().GetType() == _T("long"))
    {
        if (!propertyExists)
            id = AppendIn(idParent, new wxIntProperty(prop->GetDisplayName(), wxPG_LABEL, prop->GetVariant().GetLong()));
        else
            SetPropertyValue(id, prop->GetVariant());
    }
    else if (prop->GetEditorType() == _T("float") || prop->GetVariant().GetType() == _T("double"))
    {
        if (!propertyExists)
            id = AppendIn(idParent, new wxFloatProperty(prop->GetDisplayName(), wxPG_LABEL, prop->GetVariant().GetDouble()));
        else
            SetPropertyValue(id, prop->GetVariant());
    }
    else if (prop->GetEditorType() == _T("bool") || prop->GetVariant().GetType() == _T("bool"))
    {
        if (!propertyExists)
            id = AppendIn(idParent, new wxBoolProperty(prop->GetDisplayName(), wxPG_LABEL, prop->GetVariant().GetBool()));
        else
        {
#if 0
            if (m_attributeEditorGridManager)
                m_attributeEditorGridManager->SetPropertyValue(id, prop->GetVariant());
            else
                m_attributeEditorPropertyGrid->SetPropertyValue(id, prop->GetVariant());
#else
            SetPropertyValue(id, prop->GetVariant());
#endif
        }
        // id = m_attributeEditorGrid->GetPropertyByName(prop->GetDisplayName());
        if (m_attributeEditorGridManager)
            m_attributeEditorGridManager->SetPropertyAttribute(id, wxPG_BOOL_USE_CHECKBOX, (long)1, wxPG_RECURSE);
        else
            m_attributeEditorPropertyGrid->SetPropertyAttribute(id, wxPG_BOOL_USE_CHECKBOX, (long)1, wxPG_RECURSE);
        // GetAttributeEditorContainer()->SetPropertyAttribute(id, wxPG_BOOL_USE_CHECKBOX, (long)1, wxPG_RECURSE);
    }
    /*
    else if (prop->GetEditorType() == _T("stringlist"))
    {
    }
    */
    else
    {
        if (!propertyExists)
            id = AppendIn(idParent, new wxStringProperty(prop->GetDisplayName(), wxPG_LABEL, wbConvertToSingleText(prop->GetValue())));
        else
            SetPropertyValue(id, wbConvertToSingleText(prop->GetValue()));
        if (CanEditDetails(prop))
            GetAttributeEditorContainer()->SetPropertyEditor (id, wxPGEditor_TextCtrlAndButton);
    }

    if (!valueOnly)
    {
        wxColour backgroundColour;
        DeterminePropertyColour(prop, backgroundColour);
        
        if (backgroundColour.Ok())
        {
            GetAttributeEditorGrid()->SetPropertyBackgroundColour(id, backgroundColour);
        }
    }

    // Enable or disable property
    if (GetTabbedEditorMode())
        m_attributeEditorGridManager->EnableProperty(id, m_proxy->CanEditProperty(prop));
    else
        m_attributeEditorPropertyGrid->EnableProperty(id, m_proxy->CanEditProperty(prop));
#else

    int row = FindRow(prop);

    wxColour backgroundColour;

    DeterminePropertyColour(prop, backgroundColour);

    if (!valueOnly)
    {
        m_attributeEditorGrid->SetCellBackgroundColour(row, 0, backgroundColour);
        m_attributeEditorGrid->SetCellBackgroundColour(row, 1, backgroundColour);

        m_attributeEditorGrid->SetCellValue(row, 0, prop->GetName());

        m_attributeEditorGrid->SetReadOnly(row, 0);
        // Set the alignment
        m_attributeEditorGrid->SetCellAlignment(row, 1, wxALIGN_LEFT, wxALIGN_CENTER);
    }

    if (!m_proxy->CanEditProperty(prop))
    {
        m_attributeEditorGrid->SetReadOnly(row, 1);
  
        // TODO: how to get colour for disabled out text?
        wxColour col(wxSystemSettings::GetColour(wxSYS_COLOUR_GRAYTEXT));
        m_attributeEditorGrid->SetCellTextColour(row, 1, col);
    }
    else
    {
        m_attributeEditorGrid->SetReadOnly(row, 1, FALSE);        
//        m_attributeEditorGrid->SetCellTextColour(row, 1, * wxBLACK);
        m_attributeEditorGrid->SetCellTextColour(row, 1, wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    }

    // Set the value
    m_attributeEditorGrid->SetCellValue(row, 1, wbConvertToSingleText(prop->GetValue()));

    if (valueOnly)
        return TRUE;

    // Set the value type
    if (prop->GetEditorType() == _T("choice"))
    {
        wxString* strArr = wbGetStringArray(prop->GetChoices());

        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellChoiceEditor(prop->GetChoices().GetCount(), strArr));

        delete[] strArr;
    }
    else if (prop->GetEditorType() == _T("editablechoice"))
    {
        wxString* strArr = wbGetStringArray(prop->GetChoices());

        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellChoiceEditor(prop->GetChoices().GetCount(), strArr, TRUE));

        delete[] strArr;
    }
    // Any id from this proxy
    else if (prop->GetEditorType() == _T("identifier"))
    {
        wxArrayString arrStr;
        wbProxy* topProxy = m_proxy->FindTopLevelProxy();
        if (topProxy)
        {
            topProxy->FindAllIdentifiers(arrStr);
        }
        size_t i;
        for (i = 0; i < wbProxy::GetStandardIdentifierNames().GetCount(); i++)
        {
            if (arrStr.Index(wbProxy::GetStandardIdentifierNames()[i]) == wxNOT_FOUND)
                arrStr.Add(wbProxy::GetStandardIdentifierNames()[i]);
        }
        arrStr.Sort();
        wxString* strArr = wbGetStringArray(arrStr);
        
        m_attributeEditorGrid->SetCellEditor(row, 1,
            new wxGridCellChoiceEditor(arrStr.GetCount(), strArr, TRUE));
        
        delete[] strArr;
    }
    // Any id from this project
    else if (prop->GetEditorType() == _T("identifier-global"))
    {
        wxArrayString arrStr;
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        dialogModule->FindAllIdentifiers(arrStr, m_proxy);
        
        // topProxy->FindAllIdentifiers(arrStr);
        size_t i;
        for (i = 0; i < wbProxy::GetStandardIdentifierNames().GetCount(); i++)
        {
            if (arrStr.Index(wbProxy::GetStandardIdentifierNames()[i]) == wxNOT_FOUND)
                arrStr.Add(wbProxy::GetStandardIdentifierNames()[i]);
        }
        arrStr.Sort();
        wxString* strArr = wbGetStringArray(arrStr);
        
        m_attributeEditorGrid->SetCellEditor(row, 1,
            new wxGridCellChoiceEditor(arrStr.GetCount(), strArr, TRUE));
        
        delete[] strArr;
    }
    // Frame, dialog or wizard identifiers only
    else if (prop->GetEditorType() == _T("identifier-toplevel"))
    {
        wxArrayString arrStr;
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        dialogModule->FindAllIdentifiers(arrStr, m_proxy, true);

        arrStr.Sort();
        wxString* strArr = wbGetStringArray(arrStr);
        
        m_attributeEditorGrid->SetCellEditor(row, 1,
            new wxGridCellChoiceEditor(arrStr.GetCount(), strArr, TRUE));
        
        delete[] strArr;
    }
    else if (prop->GetEditorType() == _T("variable"))
    {
        wxArrayString variables;
        m_proxy->FindAncestorVariableNames(variables);
        variables.Sort();

        wxString* strArr = wbGetStringArray(variables);

        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellChoiceEditor(variables.GetCount(), strArr, TRUE));

        delete[] strArr;
    }
    else if (prop->GetEditorType() == _T("image"))
    {
        wxArrayString imageFilenames;
        m_proxy->EnumerateAllImages(imageFilenames, NULL);
        imageFilenames.Sort();

        wxString* strArr = wbGetStringArray(imageFilenames);

        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellChoiceEditor(imageFilenames.GetCount(), strArr, TRUE));

        delete[] strArr;
    }
    else if (prop->GetEditorType() == _T("integer") || prop->GetVariant().GetType() == _T("long"))
    {
        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellNumberEditor);
    }
    else if (prop->GetEditorType() == _T("float") || prop->GetVariant().GetType() == _T("double"))
    {
        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellFloatEditor(-1, 12));
    }
    else if (prop->GetEditorType() == _T("bool") || prop->GetVariant().GetType() == _T("bool"))
    {
        m_attributeEditorGrid->SetCellValue(row, 1, prop->GetVariant().GetBool() ? _T("1") : _T("0"));
        m_attributeEditorGrid->SetCellEditor(row, 1,
                new wxGridCellBoolEditor);
        m_attributeEditorGrid->SetCellRenderer(row, 1, new wxGridCellBoolRenderer);
    }
/*
    else if (prop->GetEditorType() == _T("stringlist"))
    {
    }
*/
    else
    {
        m_attributeEditorGrid->SetCellEditor(row, 1,
// Why did we override it? It doesn't play well with 2.8.0
#if wxCHECK_VERSION(2,8,0)
                             new wxGridCellTextEditor);
#else
                             new wbGridCellTextEditor);
#endif
    }
#endif

    return TRUE;
}

/// Edit the default property
bool wbPropertyEditor::EditDefaultProperty(wbProxy* proxy)
{
    wxString defaultPropertyName = proxy->GetDefaultProperty();
    if (!defaultPropertyName.IsEmpty())
    {
        wbProperty* prop = proxy->GetProperties().FindProperty(defaultPropertyName);
        if (!prop)
            prop = proxy->GetProperties().FindPropertyByDisplayName(defaultPropertyName);

        if (prop)
        {
            int index = proxy->GetProperties().GetList().IndexOf(prop);
            if (index >= 0)
            {
#if wbUSE_PROPERTYGRID
                if (GetTabbedEditorMode())
                {
                    m_attributeEditorGridManager->SelectProperty(GetFullPropertyName(prop));
                    m_attributeEditorGridManager->EnsureVisible(GetFullPropertyName(prop));
                }
                else
                    m_attributeEditorPropertyGrid->SelectProperty(GetFullPropertyName(prop));
#else
                this->m_attributeEditorGrid->SelectRow(index);
                this->m_attributeEditorGrid->SetGridCursor(index, 1);
#endif

                EditDetails(pmGetProjectManager().GetCurrentFrame());
                return TRUE;
            }
        }

    }
    return FALSE;
}

/// Find the selected property
#if wbUSE_PROPERTYGRID
wbProperty* wbPropertyEditor::FindSelectedProperty(wxPGProperty** row)
#else
wbProperty* wbPropertyEditor::FindSelectedProperty(int& row)
#endif
{
    if (!m_proxy)
        return NULL;

#if wbUSE_PROPERTYGRID

    wxPGProperty* id;
    if (GetTabbedEditorMode())
        id = m_attributeEditorGridManager->GetSelectedProperty();
    else
        id = m_attributeEditorPropertyGrid->GetSelection();

    if (id)
    {
        wxString name = GetAttributeEditorContainer()->GetPropertyName(id);
        wbProperty* prop = m_proxy->GetProperties().FindProperty(name);
        if (!prop)
            prop = m_proxy->GetProperties().FindPropertyByDisplayName(name);
        if (row)
            (*row) = id;
        return prop;
    }
#else
    int selRow = m_attributeEditorGrid->GetCursorRow();
    if (selRow > -1)
    {
        row = selRow;
        
        if (selRow < (int) m_proxy->GetProperties().GetCount())
        {
            wbProperty* prop = m_proxy->GetProperties().GetNth(selRow);
            return prop;
        }
    }
#endif
    return NULL;
}

wbProperty* wbPropertyEditor::FindSelectedProperty()
{
#if wbUSE_PROPERTYGRID
    wxPGProperty* row = NULL;
#else
    int row;
#endif
    return FindSelectedProperty(&row);
}

#if wbUSE_PROPERTYGRID
/// Find the id for the given property
wxPGProperty* wbPropertyEditor::FindPropertyId(wbProperty* prop)
{
    wxString name = GetFullPropertyName(prop);

    return GetAttributeEditorContainer()->GetPropertyByName(name);
}

/// Find the full property name
wxString wbPropertyEditor::GetFullPropertyName(wbProperty* prop) const
{
    wxString name = prop->GetDisplayName();
#if !wbUSE_PROPERTYGRID_PAGES
    if (!prop->GetParentName().IsEmpty())
        name = prop->GetParentName() + wxT(".") + name;
#endif
    return name;
}
#endif

#if !wbUSE_PROPERTYGRID
/// Find the property
wbProperty* wbPropertyEditor::FindProperty(int row)
{
    if (!m_proxy)
        return NULL;

    if (row > -1)
    {
        if (row < (int) m_proxy->GetProperties().GetCount())
        {
            wbProperty* prop = m_proxy->GetProperties().GetNth(row);
            return prop;
        }
    }
    return NULL;
}

/// Find the row for the property
int wbPropertyEditor::FindRow(wbProperty* prop)
{
    if (m_proxy)
    {
        return m_proxy->GetProperties().GetList().IndexOf(prop);
    }
    return -1;
}
#endif

/// Edit the details of this cell appropriately.
bool wbPropertyEditor::EditDetails(wxWindow* parent)
{
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (!project)
        return FALSE;

    if (CanEditDetails())
    {
#if wbUSE_PROPERTYGRID
        wxPGProperty* row = NULL;
#else
        int row;
#endif
        wbProperty* prop = FindSelectedProperty(& row);
        if (!prop)
            return FALSE;

        wxString type(prop->GetEditorType());
#if wbUSE_PROPERTYGRID
        wxString value = GetAttributeEditorContainer()->GetPropertyValueAsString(GetFullPropertyName(prop));
#else
        wxString value = m_attributeEditorGrid->GetCellValue(row, 1);
#endif

        if (type == _T("image"))
        {
            wxString filename = InsertImage(parent, project, value);
            if (!filename.IsEmpty())
            {
#if wbUSE_PROPERTYGRID
                SetPropertyValue(FindPropertyId(prop), filename);
#else
                m_attributeEditorGrid->SetCellValue(row, 1, filename);
#endif
                ApplyCellValueToProperty(prop);
                return TRUE;
            }
            else
                return FALSE;
        }
        
        else if (type == _T("stringlist"))
        {
            wxString msg;
            wxString name = prop->GetDisplayName();
            msg.Printf(_("Edit %s, one line per item:"), name.c_str());
            wbStringListEditor dialog(pmGetProjectManager().GetCurrentFrame(),
                -1, _("Edit String List Property"), msg, value);
            if (dialog.ShowModal() == wxID_OK)
            {
                value = dialog.GetText();
#if wbUSE_PROPERTYGRID
                SetPropertyValue(FindPropertyId(prop), value);
#else
                m_attributeEditorGrid->SetCellValue(row, 1, value);
#endif
                ApplyCellValueToProperty(prop);
                return TRUE;
            }
            else
                return FALSE;
        }
        else if (type == _T("multiline"))
        {
            value = wbConvertToMultilineText(value);
            wxString msg;
            wxString name = prop->GetDisplayName();
            msg.Printf(_("Edit %s:"), name.c_str());
            wbMultiLineTextEditor dialog(pmGetProjectManager().GetCurrentFrame(),
                -1, _("Edit Text Property"), msg, value);
            if (dialog.ShowModal() == wxID_OK)
            {
                value = wbConvertToSingleText(dialog.GetText());
#if wbUSE_PROPERTYGRID
                SetPropertyValue(FindPropertyId(prop), value);
#else
                m_attributeEditorGrid->SetCellValue(row, 1, value);
#endif
                ApplyCellValueToProperty(prop);
                return TRUE;
            }
            else
                return FALSE;
        }
        else if (type == _T("filename"))
        {
            // Everything is relative to the project folder, unless
            // it's absolute.
            // TODO: should probably be relative to a specified
            // project folder, not necessarily the DialogBlocks project.
            wxString projectPath = project->GetProjectFolder();
            wxString fullPath = value;
            wxString defaultDir ;
            wxString defaultFilename = wxFileNameFromPath(fullPath);

            if (!fullPath.IsEmpty() && !wxIsAbsolutePath(value))
            {
                fullPath = projectPath + wxFILE_SEP_PATH + fullPath;
                defaultDir = projectPath;
            }
            else
            {
                defaultDir = wxPathOnly(value);
            }

            wxString msg = _("Choose a filename");
            wxFileDialog dialog(pmGetProjectManager().GetCurrentFrame(),
                    msg, defaultDir, defaultFilename, wxT("*.*"));
            if (dialog.ShowModal() == wxID_OK)
            {
                fullPath = dialog.GetPath();
                if (!fullPath.IsEmpty() && projectPath == fullPath.Left(projectPath.Length()))
                    value = wxFileNameFromPath(fullPath);
                else
                    value = fullPath;

#if wbUSE_PROPERTYGRID
                SetPropertyValue(FindPropertyId(prop), value);
#else
                m_attributeEditorGrid->SetCellValue(row, 1, value);
#endif
                ApplyCellValueToProperty(prop);
                return TRUE;
            }
            else
                return FALSE;
        }
        else if (type == _T("url"))
        {
            // Everything is relative to the project folder, unless
            // it's absolute.
            // TODO: should probably be relative to a specified
            // project folder, not necessarily the DialogBlocks project.
            wxString projectPath = project->GetProjectFolder();
            wxString fullPath = wxFileSystem::URLToFileName(value).GetFullPath();
            wxString defaultDir ;
            wxString defaultFilename = wxFileNameFromPath(fullPath);

            if (!fullPath.IsEmpty() && !wxIsAbsolutePath(fullPath))
            {
                fullPath = projectPath + wxFILE_SEP_PATH + fullPath;
                defaultDir = projectPath;
            }
            else
            {
                defaultDir = wxPathOnly(value);
            }

            wxString msg = _("Choose a filename for the URL");
            wxFileDialog dialog(pmGetProjectManager().GetCurrentFrame(),
                    msg, defaultDir, defaultFilename, wxT("*.*"));
            if (dialog.ShowModal() == wxID_OK)
            {
                fullPath = dialog.GetPath();
                if (!fullPath.IsEmpty() && projectPath == fullPath.Left(projectPath.Length()))
                    value = wxFileNameFromPath(fullPath);
                else
                    value = fullPath;

                value = wxNativePathToURL(value);

#if wbUSE_PROPERTYGRID
                SetPropertyValue(FindPropertyId(prop), value);
#else
                m_attributeEditorGrid->SetCellValue(row, 1, value);
#endif
                ApplyCellValueToProperty(prop);
                return TRUE;
            }
            else
                return FALSE;
        }
        else if (type == _T("colour"))
        {
            wxColour color = wbGetSystemColour(value);
            if (!color.IsOk())
            {
                if ( value.Length() == 6)
                {
                    unsigned long tmp ;
                    if ( wxSscanf(value.c_str(), wxT("%lX"), &tmp) == 1 )
                    {
                        color = wxColour((unsigned char) ((tmp & 0xFF0000) >> 16) ,
                            (unsigned char) ((tmp & 0x00FF00) >> 8),
                            (unsigned char) ((tmp & 0x0000FF)));
                    }
                }
            }
			
            wxString caption = _("Please choose a colour");
			if ( color.Ok() )
				color = wxGetColourFromUserEx(pmGetProjectManager().GetCurrentFrame() , color, caption ) ;
			else
				color = wxGetColourFromUserEx(pmGetProjectManager().GetCurrentFrame(), wxNullColour, caption) ;
			
			if ( color.Ok() )
			{
				value.Printf(wxT("%02X%02X%02X"),color.Red(),color.Green(),color.Blue()) ;
#if wbUSE_PROPERTYGRID
                SetPropertyValue(FindPropertyId(prop), value);
#else
                m_attributeEditorGrid->SetCellValue(row, 1, value);
#endif
                ApplyCellValueToProperty(prop);
				return TRUE ;
			}
			else
				return FALSE ;
        }
        else if (type == _T("font"))
        {
			wxFont font = * wxNORMAL_FONT;
            wbFontSpecToFont(value, font);

            wxFontData fontData;
            fontData.SetInitialFont(font);

            wxFontDialog fontDialog(pmGetProjectManager().GetCurrentFrame(),
                fontData);
            if (fontDialog.ShowModal())
            {
                if (fontDialog.GetFontData().GetChosenFont().Ok())
                {
                    if (wbFontToFontSpec(fontDialog.GetFontData().GetChosenFont(), value))
                    {
#if wbUSE_PROPERTYGRID
                        SetPropertyValue(FindPropertyId(prop), value);
#else
                        m_attributeEditorGrid->SetCellValue(row, 1, value);
#endif
                        ApplyCellValueToProperty(prop);
                    }
                }

            }
        }
        else if (type == _T("date"))
        {
            wxDateTime dateTime;
            if (!value.IsEmpty())
                dateTime.ParseDate(value);

            if (!dateTime.IsValid())
                dateTime = wxDateTime::Now();

            wxDateChooserDialog dlg(pmGetProjectManager().GetCurrentFrame());
            dlg.SetDate(dateTime);
            if (dlg.ShowModal())
            {
                dateTime = dlg.GetDate();
                if (dateTime.IsValid())
                {
                    value = dateTime.FormatDate();
#if wbUSE_PROPERTYGRID
                    SetPropertyValue(FindPropertyId(prop), value);
#else
                    m_attributeEditorGrid->SetCellValue(row, 1, value);
#endif
                    ApplyCellValueToProperty(prop);
                }
            }
        }
    }

    return FALSE;
}

/// Invoke image selection dialog.
wxString wbPropertyEditor::InsertImage(wxWindow* parent, pmProject* project, const wxString& defaultValue)
{
    wxString defaultImageDir;
    pmGetProjectManager().GetConfig()->Read(wxT("General/LastImageDir"), & defaultImageDir);

    wxString defaultFilename = defaultValue;
    wxString projectFolder;
    
    if (project)
    {
        projectFolder = project->GetProjectFolder();
        if (!defaultFilename.IsEmpty() && !wxIsAbsolutePath(defaultFilename))
        {
            defaultFilename = projectFolder + wxFILE_SEP_PATH + defaultFilename;
        }
    }
    
    wxString msg(_("Please choose an image to embed."));
    heImportImageDialog importDialog(defaultImageDir, project, heIMAGE_BROWSER_STYLE_SINGLE_CHOICE,
        FALSE, msg, parent, _("Image Chooser"));
    
    if (importDialog.ShowModal() == wxID_OK)
    {
        defaultImageDir = importDialog.GetSelectedImageFolder();
        pmGetProjectManager().GetConfig()->Write(wxT("General/LastImageDir"), defaultImageDir);

        wxString filename = importDialog.GetSelection();
        if (!filename.IsEmpty() && wxFileExists(filename))
        {
            wxFileName f(filename);
            // Have to add dummy filename to make this work
            if (!f.MakeRelativeTo(projectFolder
                // NEED TO CHECK ON OTHER PLATFORMS
#if !wxCHECK_VERSION(2,5,3)
                + wxFILE_SEP_PATH + wxT("dummy")
#endif
                ))
            {
                if (wxYES == wxMessageBox(_("Import this image into the project?"), _("Import Image"), wxYES|wxNO, parent))
                {
                    // Find the dialog editor module.
                    wbDialogModule* mod = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
                    if (mod)
                    {
                        pmImageNoteDocument*imageDoc = mod->ImportImage(filename, project);
                        if (imageDoc)
                            filename = imageDoc->GetFilename();
                    }
                    else
                        return wxEmptyString;
                }
            }
            else
            {
                // Assign the relative path made by 'MakeRelativeTo'
                filename = f.GetFullPath();
            }
#ifdef __WXMSW__
            filename.Replace(wxT("\\"), wxT("/"));
#endif
            
            return filename;
        }
    }
    return wxEmptyString;
}

#if wbUSE_PROPERTYGRID
void wbPropertyEditor::OnPropertyGridButtonClick(wxCommandEvent& event)
{
    wxWindow* parentFrame = this;
    while (parentFrame && !parentFrame->IsKindOf(CLASSINFO(wxFrame)) && !parentFrame->IsKindOf(CLASSINFO(wxDialog)))
        parentFrame = parentFrame->GetParent();

    EditDetails(parentFrame);
}

void wbPropertyEditor::OnPropertyGridChange(wxPropertyGridEvent& event)
{
    if (!m_proxy)
        return;

    wxPGProperty* id = event.GetProperty();

    const wxString& name = event.GetPropertyName();

    if (m_proxy && !name.IsEmpty())
    {
        // Do application in idle time in case we clear the editor during a selection,
        // with ensuing recursion
        m_applyCellName = name;
        wxWakeUpIdle();
    }
}

void wbPropertyEditor::OnIdle(wxIdleEvent& event)
{
    if (m_proxy && !m_applyCellName.IsEmpty())
    {
        wbProperty* prop = m_proxy->GetProperties().FindProperty(m_applyCellName);
        if (!prop)
            prop = m_proxy->GetProperties().FindPropertyByDisplayName(m_applyCellName);
        m_applyCellName = wxEmptyString;
        
        if (prop)
            ApplyCellValueToProperty(prop);
    }
}

/// Intercept selection event.
void wbPropertyEditor::OnSelectProperty(wxPropertyGridEvent& event)
{
    if (!m_proxy)
        return;

    wxPGProperty* id = event.GetProperty();
    if ( id )
    {
        wxString name = GetAttributeEditorContainer()->GetPropertyName(id);
        if (m_proxy)
        {
            wbProperty* prop = m_proxy->GetProperties().FindProperty(name);
            if (!prop)
                prop = m_proxy->GetProperties().FindPropertyByDisplayName(name);

            if (!wbDialogView::GetDescribeElement() && prop)
            {
                wxString bodyString = wbGetSystemColoursBodyTag();

                wxString str;
                str << _T("<HTML>") << bodyString << wxT("<FONT SIZE=-1>") ;
                str << prop->GetDescription();
                str << _T("</FONT></BODY></HTML>");
                
                m_propertyDescriptionWindow->SetPage(str);
            }
            m_lastAttribute = name;
        }
    }
}

/// Intercept double-click event.
void wbPropertyEditor::OnDClickProperty(wxPropertyGridEvent& event)
{
    EditDetails(pmGetProjectManager().GetCurrentFrame());
}

/// Intercept expansion/collapse
void wbPropertyEditor::OnExpand(wxPropertyGridEvent& event)
{
    if (!GetTabbedEditorMode())
    {
        wxPropertyCategory* prop = (wxPropertyCategory*) event.GetProperty();
        bool expanded = prop->IsExpanded();
        int idx = m_categoryDisplayNames.Index(prop->GetName());
        if (idx != -1)
            m_categoryExpanded[idx] = expanded ? 1 : 0;
    }
}

void wbPropertyEditor::FindCategories()
{
    m_categories.Clear();
    m_categoryDisplayNames.Clear();
    m_categoryExpanded.Clear();
    
    AddCategory(wxT("Basic"), wxT("Basic"));
    AddCategory(wxT("Class"), wxT("Class and Files"));
    AddCategory(wxT("Styles"), wxT("Styles"));
    AddCategory(wxT("Size"), wxT("Size"));
    AddCategory(wxT("Sizer"), wxT("Size"));
    AddCategory(wxT("Data Transfer"), wxT("Data Transfer"));
    AddCategory(wxT("AUI"), wxT("AUI"));

    if (m_proxy)
    {
        size_t count = m_proxy->GetProperties().GetCount();
        size_t i;
        for (i = 0; i < count; i++)
        {
            wbProperty* prop = m_proxy->GetProperties().GetNth(i);
            if (!prop->GetParentName().IsEmpty())
            {
                if (m_categories.Index(prop->GetParentName()) == wxNOT_FOUND)
                {
                    AddCategory(prop->GetParentName(), prop->GetParentName());
                }
            }
        }
    }
    if (m_categories.GetCount() == 0)
        AddCategory(wxT("Basic"), wxT("Basic"));
}

void wbPropertyEditor::AddCategory(const wxString& name, const wxString& displayName)
{
    m_categories.Add(name);
    m_categoryDisplayNames.Add(displayName);
    m_categoryExpanded.Add(1);
}

wxString wbPropertyEditor::FindCategoryForDisplayName(const wxString& displayName) const
{
    int idx = m_categoryDisplayNames.Index(displayName);
    if (idx != -1)
        return m_categories[idx];
    else
        return displayName;
}

wxString wbPropertyEditor::FindDisplayNameForCategory(const wxString& name) const
{
    int idx = m_categories.Index(name);
    if (idx != -1)
        return m_categoryDisplayNames[idx];
    else
        return name;
}

#else

/// Intercept selection event.
void wbPropertyEditor::OnSelectCell(wxGridEvent& event)
{
    if (event.GetId() != GetAttributeEditorGrid()->GetId())
    {
        event.Skip();
        return;
    }

    int row = event.GetRow();

    if (!wbDialogView::GetDescribeElement())
    {
        wbProperty* prop = FindProperty(row);
        if (prop)
        {
            wxString bodyString = wbGetSystemColoursBodyTag();

            wxString str;
            str << _T("<HTML>") << bodyString << wxT("<FONT SIZE=-1>") ;
            str << prop->GetDescription();
            str << _T("</FONT></BODY></HTML>");
            
            m_propertyDescriptionWindow->SetPage(str);
        }
    }

    if (row > -1)
    {
        m_lastAttribute = m_attributeEditorGrid->GetCellValue(row, 0);
    }

    event.Skip();
}

/// Intercept cell data change event.
void wbPropertyEditor::OnChangeCell(wxGridEvent& event)
{
    if (event.GetId() != GetAttributeEditorGrid()->GetId())
    {
        event.Skip();
        return;
    }

    int row = event.GetRow();

    wbProperty* prop = FindProperty(row);
    if (prop)
        ApplyCellValueToProperty(prop);
}

/// Intercept editor creation event. We should now
/// mark the document as modified so we can be sure
/// to save any edits which might be in progress.
void wbPropertyEditor::OnEditorCreated(wxGridEditorCreatedEvent& event)
{
    if (event.GetId() != GetAttributeEditorGrid()->GetId())
    {
        event.Skip();
        return;
    }

	if (m_proxy && m_proxy->GetPertinentProxy()->GetDocument())
	{
		wbDialogDocument* doc = m_proxy->GetPertinentProxy()->GetDocument()->GetTopLevelDialogDocument();
		doc->SetModified(true);
		doc->GetProject()->SetModified(true);
	}
    event.Skip();
}


/// Double-click to show specialised editor.
void wbPropertyEditor::OnDClickCell(wxGridEvent& event)
{
    if (event.GetId() != GetAttributeEditorGrid()->GetId())
    {
        event.Skip();
        return;
    }

    wxWindow* parentFrame = this;
    while (parentFrame && !parentFrame->IsKindOf(CLASSINFO(wxFrame)))
        parentFrame = parentFrame->GetParent();

    EditDetails(parentFrame);
}

/// Double-click to show specialised editor.
void wbPropertyEditor::OnLClickCell(wxGridEvent& event)
{
    if (event.GetId() != GetAttributeEditorGrid()->GetId())
    {
        event.Skip();
        return;
    }

    int row = event.GetRow();
    int col = event.GetCol();

    if (col == 1 && m_proxy)
    {
        wbProperty* prop = m_proxy->GetProperties().GetNth(row);

        wxString value = m_attributeEditorGrid->GetCellValue(row, col);
        wxVariant variant = prop->GetVariant();
        if (prop->GetVariant().GetType() == _T("bool"))
        {
            m_attributeEditorGrid->ClearSelection();
            wxTheApp->ProcessPendingEvents();

            m_attributeEditorGrid->SelectRow(row);
            m_attributeEditorGrid->SetGridCursor(row, col);

            wxString newValue = value == wxT("1") ? wxT("0") : wxT("1");
            m_attributeEditorGrid->SetCellValue(row, col, newValue);

            m_attributeEditorGrid->Refresh();
            wbProperty* prop = FindProperty(row);

            if (prop)
                ApplyCellValueToProperty(prop);

            return;
        }
    }
    event.Skip();
}

#endif

/// Apply the cell value to the property, and notify the
/// proxy object.
void wbPropertyEditor::ApplyCellValueToProperty(wbProperty* prop)
{
    static bool s_Applying = FALSE;

    if (s_Applying)
        return;

    s_Applying = TRUE;
    if (m_proxy)
    {
        // TODO: set correct type
#if wbUSE_PROPERTYGRID
        wxString value = GetAttributeEditorContainer()->GetPropertyValueAsString(GetFullPropertyName(prop));
#else
        int row = FindRow(prop);
        if (row < 0)
        {
            s_Applying = FALSE;
            return;
        }
        wxString value = m_attributeEditorGrid->GetCellValue(row, 1);
#endif
        if (prop->GetEditorType() == wxT("multiline") || prop->GetEditorType() == wxT("stringlist"))
            value = wbConvertToMultilineText(value);

        wxVariant variant = prop->GetVariant();

        if (prop->GetVariant().GetType() == _T("bool"))
        {
            if (value == _T("1") || value == _T("true"))
                variant = (bool) TRUE;
            else
                variant = (bool) FALSE;
        }
        else if (prop->GetVariant().GetType() == _T("long"))
        {
            long l;
            value.ToLong(& l);
            variant = l;
        }
        else if (prop->GetVariant().GetType() == _T("double"))
        {
            double d = DataUtilities::LocaleIndependentStringToDouble(value);
            //value.ToDouble(& d);
            variant = d;
        }
        else
        {
            variant = value;
        }

        ApplyPropertyValue(m_proxy, prop, variant);

    }
    s_Applying = FALSE;
}

/// Apply the cell value to the property, and notify the
/// proxy object.
void wbPropertyEditor::ApplyPropertyValue(wbProxy* proxy, wbProperty* property, const wxVariant& variant)
{
    static bool s_Applying = FALSE;

    if (s_Applying)
        return;

    s_Applying = TRUE;

    // Save the old values
    wbProperties* oldProperties = new wbProperties(proxy->GetProperties());

    wxVariant oldValue = property->GetVariant();

    // Apply the new value
    property->GetVariant() = variant;
    
    // Find a property that needs to be disabled because it is
    // mutually exclusive with this one.
    wbProperty* exclusiveProperty = FindMutuallyExclusiveProperty(property);
    if (exclusiveProperty)
    {
        wxVariant oldExclusiveValue = exclusiveProperty->GetVariant();

        exclusiveProperty->GetVariant() = (bool) FALSE;
        
        // Don't apply a style recreating the control now, since
        // it will be recreated in the next ApplyProperty.
        proxy->ApplyProperty(exclusiveProperty, oldExclusiveValue, FALSE);
        
        // Update the value on the editor
        //            DisplayProperty(exclusiveProperty);
    }
    
    wbApplyValue success = proxy->ApplyProperty(property, oldValue, TRUE);
    
    UpdateProxy();

    if (success != wbFAIL && proxy->GetPertinentProxy()->GetDocument())
    {
        proxy->UpdateDialogLayout();
        proxy->Modify();
    
        wbDialogDocument* topDoc = wxDynamicCast(proxy->GetPertinentProxy()->GetDocument()->GetViewableDocument(), wbDialogDocument);
        wxString menuLabel(_("Change ") + property->GetDisplayName());
        
        // This won't do anything first time Do is applied,
        // since we've already done the action for this property.
        // But when we Undo or Redo, the changed properties will be applied.
        if (!topDoc->GetCommandProcessor())
        {
            wxLogError(_("The document for this element is in an inconsistent state.\nPlease check that your hierarchy is valid (no nested top-level elements,\nsuch as a dialog under an application object)."));
        }
        else
        {
            topDoc->GetCommandProcessor()->Submit(
                new wbDialogCommand(menuLabel, wbCMD_APPLY_PROPERTY,
                topDoc, proxy->GetPertinentProxy()->GetDocument(), oldProperties, TRUE));
        }
    }
    else
    {
        delete oldProperties;
    }

    s_Applying = FALSE;
}

/// Find a mutually exclusive property that is on and should
/// be switched off, when the given property is switched on.
wbProperty* wbPropertyEditor::FindMutuallyExclusiveProperty(wbProperty* prop)
{
    if (!m_proxy)
        return NULL;

    wxString exclGroupName = prop->GetExclusivityGroupName();
    if (exclGroupName.IsEmpty())
        return NULL;

    wxObjectList::compatibility_iterator node = m_proxy->GetProperties().GetList().GetFirst();
    while (node)
    {
        wbProperty* prop1 = (wbProperty*) node->GetData();
        if (prop1 != prop)
        {
            if (prop1->GetExclusivityGroupName() == exclGroupName)
            {
                if (prop1->GetVariant().GetType() == _T("bool") &&
                    prop1->GetVariant().GetBool())
                    return prop1;
            }

        }
        node = node->GetNext();
    }
    return NULL;
}

#if wbUSE_PROPERTYGRID
wxPropertyGrid* wbPropertyEditor::GetAttributeEditorGrid() const
{
    return m_attributeEditorGridManager ? m_attributeEditorGridManager->GetGrid() : m_attributeEditorPropertyGrid;
}

#if wxCHECK_VERSION(2,9,0)
wxPropertyGridInterface*
#else
wxPropertyContainerMethods*
#endif
 wbPropertyEditor::GetAttributeEditorContainer() const
{
    if (m_attributeEditorGridManager)
        return m_attributeEditorGridManager;
    else
        return m_attributeEditorPropertyGrid;
}

wxWindow* wbPropertyEditor::GetAttributeEditorWindow() const
{
    return m_attributeEditorGridManager ? (wxWindow*) m_attributeEditorGridManager : (wxWindow*) m_attributeEditorPropertyGrid;
}

wxPGProperty* wbPropertyEditor::AppendIn( wxPGProperty* id, wxPGProperty* property )
{
    if (m_attributeEditorGridManager)
        return m_attributeEditorGridManager->AppendIn(id, property);
    else
        return m_attributeEditorPropertyGrid->AppendIn(id, property);
}

/*
void wbPropertyEditor::SetPropertyValue(wxPGProperty* property, const wxString& value)
{
    if (m_attributeEditorGridManager)
        m_attributeEditorGridManager->SetPropertyValue(property, value);
    else
        m_attributeEditorPropertyGrid->SetPropertyValue(property, value);
}
*/

void wbPropertyEditor::SetPropertyValue(wxPGProperty* id, const wxString& value)
{
    if (m_attributeEditorGridManager)
        m_attributeEditorGridManager->SetPropertyValue(id, value);
    else
        m_attributeEditorPropertyGrid->SetPropertyValue(id, value);
}

void wbPropertyEditor::SetPropertyValue(wxPGProperty* id, const wxVariant& value)
{
    if (m_attributeEditorGridManager)
        m_attributeEditorGridManager->SetPropertyValue(id, (wxVariant&) value);
    else
        m_attributeEditorPropertyGrid->SetPropertyValue(id, (wxVariant&) value);
}

#endif

#if !wbUSE_PROPERTYGRID


/*!
 * Attribute editor grid
 */

IMPLEMENT_CLASS(wbPropertyEditorGrid, wxGrid)

BEGIN_EVENT_TABLE(wbPropertyEditorGrid, wxGrid)
    EVT_SIZE(wbPropertyEditorGrid::OnSize)
END_EVENT_TABLE()

wbPropertyEditorGrid::wbPropertyEditorGrid(wxWindow* parent, wxWindowID id,
                                             const wxPoint& pos,
                                             const wxSize& sz, long style):
    wxGrid(parent, id, pos, sz, style)

{
    m_stretchableColumn = -1;

#ifdef __WXMAC__
    // Smaller controls on Mac
    GetGridWindow()->SetWindowVariant(wxWINDOW_VARIANT_SMALL);
#endif
}

void wbPropertyEditorGrid::OnSize(wxSizeEvent& event)
{
#if defined(__WXGTK__) && defined(__WXDEBUG__)
    wxSize gridSz = GetSize();
    if (gridSz.x < 10)
    {
        wxPrintf(wxT("Grid width < 10\n"));
    }
#endif
    if (m_stretchableColumn != -1)
    {
        // This window's client size = the internal window's
        // client size if it has no borders
        wxSize sz = GetClientSize();

        int totalSize = 0;
        int i;
        for (i = 0; i < GetNumberCols(); i ++)
        {
            if (i != m_stretchableColumn)
            {
                totalSize += GetColSize(i);
            }
        }

        // Allow for grid lines
        // totalSize += GetNumberCols() * 1;
        totalSize += 1;
        int stretchSize = wxMax(5, sz.x - totalSize);
        SetColSize(m_stretchableColumn, stretchSize);
    }

    event.Skip();
}

/// Use m_columnsToDisplay to set the label strings
void wbPropertyEditorGrid::DisplayLabels()
{
    size_t i;
    for (i = 0; i < m_columnsToDisplay.GetCount(); i++)
    {
        SetColLabelValue(i, m_columnsToDisplay[i]);
    }
}

/// Clear attributes
bool wbPropertyEditorGrid::ClearAttributes()
{
    if (GetNumberRows() > 0)
        DeleteRows(0, GetNumberRows());
    return TRUE;
}

/*!
 * Use a single-line text control.
 */

void wbGridCellTextEditor::Create(wxWindow* parent, wxWindowID id,
        wxEvtHandler* evtHandler)
{
    m_control = new wxTextCtrl(parent, id, wxEmptyString,
                               wxDefaultPosition, wxDefaultSize
                              );

    wxGridCellEditor::Create(parent, id, evtHandler);
}

#endif

/// Translate the value to one which can be edited in a single-line
/// text control
wxString wbConvertToSingleText(const wxString& value)
{
    wxString value1(value);
    value1.Replace(wxT("\n"), wxT("\\n"));
    // For Mac
    value1.Replace(wxT("\r"), wxT("\\n"));
    // value1.Replace(wxT("\t"), wxT("\\t"));
    return value1;
}

/// Translate back to 'real' characters, i.e. newlines are real
/// newlines.
wxString wbConvertToMultilineText(const wxString& value)
{
    wxString value1(value);
    value1.Replace(wxT("\\n"), wxT("\n"));
    // value1.Replace(wxT("\\t"), wxT("\t"));
    return value1;
}

//----------------------------------------------------------------------------
// wbMultiLineTextEditor
//----------------------------------------------------------------------------

BEGIN_EVENT_TABLE(wbMultiLineTextEditor, wxDialog)
END_EVENT_TABLE()

wbMultiLineTextEditor::wbMultiLineTextEditor( wxWindow *parent, wxWindowID id, const wxString &title,
        const wxString& msg,
        const wxString& value,
        const wxPoint& pos,
        const wxSize& size,
        long style):
    wxDialog(parent, id, title, pos, size, style)
{
    Init();

    m_text = value;
    AddControls(this, msg);
    Centre();
}

void wbMultiLineTextEditor::Init()
{
    m_textCtrl = NULL;
}

bool wbMultiLineTextEditor::AddControls(wxWindow* parent, const wxString& msg)
{
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item2 = new wxStaticText( parent, wxID_STATIC, msg, wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item2, 0, wxALIGN_CENTER_VERTICAL|wxTOP|wxLEFT|wxRIGHT, 5 );

    m_textCtrl = new wxTextCtrl( parent, -1, wxT(""), wxDefaultPosition, wxSize(330,180), wxTE_MULTILINE|wxTE_RICH );
    item1->Add(m_textCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxBoxSizer *item4 = new wxBoxSizer( wxHORIZONTAL );

    item4->Add( 5, 5, 1, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item5 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->SetDefault();
    item4->Add( item5, 0, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item6 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item4->Add( item6, 0, wxALIGN_CENTRE|wxALL, 5 );

#ifdef __WXMAC__
    item4->Add( 5, 5, 0, wxALIGN_CENTRE|wxALL, 5 );
#endif

    item1->Add( item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5 );

    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    m_textCtrl->SetValue(m_text);
    m_textCtrl->SetValidator(wxGenericValidator(& m_text));

    m_textCtrl->SetFocus();
    ((wxButton*) FindWindow(wxID_OK))->SetDefault();

    parent->SetAutoLayout( TRUE );
    parent->SetSizer(item0);
    item0->Fit(parent);

    return TRUE;
}

bool wbMultiLineTextEditor::TransferDataToWindow()
{
    wxDialog::TransferDataToWindow();
    
    m_textCtrl->SelectAll();

    return true;
}

//----------------------------------------------------------------------------
// wbStringListEditor
//----------------------------------------------------------------------------

BEGIN_EVENT_TABLE(wbStringListEditor, wxDialog)
END_EVENT_TABLE()

wbStringListEditor::wbStringListEditor( wxWindow *parent, wxWindowID id, const wxString &title,
        const wxString& msg,
        const wxString& value,
        const wxPoint& pos,
        const wxSize& size,
        long style):
    wxDialog(parent, id, title, pos, size, style)
{
    SetText(value);
    AddControls(this, msg);
    Centre();
}
    
bool wbStringListEditor::AddControls(wxWindow* parent, const wxString& msg)
{
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item2 = new wxStaticText( parent, wxID_STATIC, msg, wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item2, 0, wxALIGN_CENTER_VERTICAL|wxTOP|wxLEFT|wxRIGHT, 5 );

    wxTextCtrl *item3 = new wxTextCtrl( parent, -1, wxT(""), wxDefaultPosition, wxSize(330,180), wxTE_MULTILINE|wxTE_RICH );
    item1->Add( item3, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxBoxSizer *item4 = new wxBoxSizer( wxHORIZONTAL );

    item4->Add( 5, 5, 1, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item5 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item5->SetDefault();
    item4->Add( item5, 0, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item6 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item4->Add( item6, 0, wxALIGN_CENTRE|wxALL, 5 );

#ifdef __WXMAC__
    item4->Add( 5, 5, 0, wxALIGN_CENTRE|wxALL, 5 );
#endif

    item1->Add( item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5 );

    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item3->SetValue(m_text);
    item3->SetValidator(wxGenericValidator(& m_text));


    item3->SetFocus();
    ((wxButton*) FindWindow(wxID_OK))->SetDefault();

    parent->SetAutoLayout( TRUE );
    parent->SetSizer(item0);
    item0->Fit(parent);

    return TRUE;
}

wxString wbStringListEditor::GetText() const
{
    wxString str;

    wxStringTokenizer tkz(m_text, wxT("\n"));
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        if (!token.IsEmpty())
        {
            if (!str.IsEmpty())
                str += wxT("|");
            str += token;
        }
    }
    return str;
}

void wbStringListEditor::SetText(const wxString& text)
{
    m_text = wxEmptyString;

    wxStringTokenizer tkz(text, wxT("|"));
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        m_text += token;
        if (tkz.HasMoreTokens())
            m_text += wxT("\n");
    }
}

/*
 * Special-purpose splitter window for changing sash look and
 * also saving sash width
 */

BEGIN_EVENT_TABLE(wbSplitterWindow, wxSplitterWindow)
    EVT_SPLITTER_SASH_POS_CHANGED(-1, wbSplitterWindow::OnChangeSash)
END_EVENT_TABLE()

wbSplitterWindow::wbSplitterWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style):
      wxSplitterWindow(parent, id, pos, size, style)
{
    m_updateSettings = FALSE;
    m_position = 0;
}

// Draw the sash
#if 0
void wbSplitterWindow::DrawSash(wxDC& dc)
{
    // Draw nothing
}
#endif

void wbSplitterWindow::OnChangeSash(wxSplitterEvent& event)
{
    if (!m_updateSettings)
        return;

    m_position = event.GetSashPosition();
}

