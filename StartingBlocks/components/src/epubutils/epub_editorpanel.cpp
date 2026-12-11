/////////////////////////////////////////////////////////////////////////////
// Name:        mainpanel.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     21/11/2008 18:18:44
// RCS-ID:      
// Copyright:   (c) Anthemion Software Limited
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "wx/dnd.h"
#include "wx/valgen.h"
#include "wx/textfile.h"
#include "wx/ffile.h"

#include "epubutils/epub_editorpanel.h"
#include "epubutils/epub_editor.h"
#include "fileutils/fileutils.h"
#include "uiutils/uiutils.h"
//#include "uiutils/filesaveproblemdialog.h"

#include "epubutils/bitmaps/down16x16.xpm"
#include "epubutils/bitmaps/up16x16.xpm"
#include "epubutils/bitmaps/addnote.xpm"
#include "epubutils/bitmaps/deletenote.xpm"
#include "epubutils/bitmaps/reload16x16.xpm"

// Use normal variant on Mac so it doesn't clip the bitmaps
#define wxBitmapButton wxBitmapButtonEx

/*!
 * ebEditorPanel type definition
 */

IMPLEMENT_DYNAMIC_CLASS( ebEditorPanel, wxPanel )


/*!
 * ebEditorPanel event table definition
 */

BEGIN_EVENT_TABLE( ebEditorPanel, wxPanel )

    /// Popup menu event handler
    // EVT_MENU_RANGE(ID_FILE_MENU_START, ID_FILE_MENU_END, ebEditorPanel::OnCommandMenu)

////@begin ebEditorPanel event table entries
    EVT_LEFT_DOWN( ebEditorPanel::OnLeftDown )

    EVT_LISTBOX( ID_FILES_PAGE_HTML_FILES, ebEditorPanel::OnFilesPageHtmlFilesSelected )
    EVT_CHECKLISTBOX( ID_FILES_PAGE_HTML_FILES, ebEditorPanel::OnFilesPageHtmlFilesToggled )

    EVT_BUTTON( ID_FILES_PAGE_HTML_FILES_MOVE_DOWN, ebEditorPanel::OnFilesPageHtmlFilesMoveDownClick )
    EVT_UPDATE_UI( ID_FILES_PAGE_HTML_FILES_MOVE_DOWN, ebEditorPanel::OnFilesPageHtmlFilesMoveDownUpdate )

    EVT_BUTTON( ID_FILES_PAGE_HTML_FILES_MOVE_UP, ebEditorPanel::OnFilesPageHtmlFilesMoveUpClick )
    EVT_UPDATE_UI( ID_FILES_PAGE_HTML_FILES_MOVE_UP, ebEditorPanel::OnFilesPageHtmlFilesMoveUpUpdate )

    EVT_BUTTON( ID_FILES_PAGE_HTML_FILES_ADD, ebEditorPanel::OnFilesPageHtmlFilesAddClick )
    EVT_UPDATE_UI( ID_FILES_PAGE_HTML_FILES_ADD, ebEditorPanel::OnFilesPageHtmlFilesAddUpdate )

    EVT_BUTTON( ID_FILES_PAGE_HTML_FILES_DELETE, ebEditorPanel::OnFilesPageHtmlFilesDeleteClick )
    EVT_UPDATE_UI( ID_FILES_PAGE_HTML_FILES_DELETE, ebEditorPanel::OnFilesPageHtmlFilesDeleteUpdate )

    EVT_BUTTON( ID_FILES_PAGE_HTML_FILES_RELOAD, ebEditorPanel::OnFilesPageHtmlFilesReloadClick )
    EVT_UPDATE_UI( ID_FILES_PAGE_HTML_FILES_RELOAD, ebEditorPanel::OnFilesPageHtmlFilesReloadUpdate )

    EVT_BUTTON( ID_FILES_PAGE_HTML_FILES_VIEW, ebEditorPanel::OnFilesPageHtmlFilesViewClick )
    EVT_UPDATE_UI( ID_FILES_PAGE_HTML_FILES_VIEW, ebEditorPanel::OnFilesPageHtmlFilesViewUpdate )

    EVT_BUTTON( ID_FILES_PAGE_HTML_FILES_EDIT, ebEditorPanel::OnFilesPageHtmlFilesEditClick )
    EVT_UPDATE_UI( ID_FILES_PAGE_HTML_FILES_EDIT, ebEditorPanel::OnFilesPageHtmlFilesEditUpdate )

    EVT_BUTTON( ID_FILES_PAGE_HTML_FILES_IMPORT, ebEditorPanel::OnFilesPageHtmlFilesImportClick )
    EVT_UPDATE_UI( ID_FILES_PAGE_HTML_FILES_IMPORT, ebEditorPanel::OnFilesPageHtmlFilesImportUpdate )

    EVT_TEXT( ID_FILES_PAGE_TOC_TITLE, ebEditorPanel::OnFilesPageTocTitleTextUpdated )
    EVT_UPDATE_UI( ID_FILES_PAGE_TOC_TITLE, ebEditorPanel::OnFilesPageTocTitleUpdate )

    EVT_UPDATE_UI( ID_FILES_PAGE_TOC_FILENAME, ebEditorPanel::OnFilesPageTocFilenameUpdate )

    EVT_COMBOBOX( ID_FILES_PAGE_GUIDE_TYPE, ebEditorPanel::OnFilesPageGuideTypeSelected )
    EVT_UPDATE_UI( ID_FILES_PAGE_GUIDE_TYPE, ebEditorPanel::OnFilesPageGuideTypeUpdate )

    EVT_SPINCTRL( ID_FILES_PAGE_LEVEL, ebEditorPanel::OnFilesPageLevelUpdated )
    EVT_TEXT( ID_FILES_PAGE_LEVEL, ebEditorPanel::OnFilesPageLevelTextUpdated )
    EVT_UPDATE_UI( ID_FILES_PAGE_LEVEL, ebEditorPanel::OnFilesPageLevelUpdate )

    EVT_CHECKBOX( ID_FILES_PAGE_SHOW_IN_TOC, ebEditorPanel::OnFilesPageShowInTocClick )
    EVT_UPDATE_UI( ID_FILES_PAGE_SHOW_IN_TOC, ebEditorPanel::OnFilesPageShowInTocUpdate )

    EVT_CHECKBOX( ID_FILES_PAGE_SHOW_IN_NAVMAP, ebEditorPanel::OnFilesPageShowInNavmapClick )
    EVT_UPDATE_UI( ID_FILES_PAGE_SHOW_IN_NAVMAP, ebEditorPanel::OnFilesPageShowInNavmapUpdate )

    EVT_CHECKBOX( ID_FILES_PAGE_GENERATE_AUTOMATICALLY, ebEditorPanel::OnFilesPageGenerateAutomaticallyClick )
    EVT_UPDATE_UI( ID_FILES_PAGE_GENERATE_AUTOMATICALLY, ebEditorPanel::OnFilesPageGenerateAutomaticallyUpdate )

////@end ebEditorPanel event table entries

END_EVENT_TABLE()


/*!
 * ebEditorPanel constructors
 */

ebEditorPanel::ebEditorPanel()
{
    Init();
}

ebEditorPanel::ebEditorPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*!
 * ebMainPanel creator
 */

bool ebEditorPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    return true;
}


/*!
 * ebEditorPanel destructor
 */

ebEditorPanel::~ebEditorPanel()
{
////@begin ebEditorPanel destruction
////@end ebEditorPanel destruction
}


/*!
 * Member initialisation
 */

void ebEditorPanel::Init()
{
    m_lastSelection = -1;
    m_noUpdate = false;
    m_viewManager = NULL;

////@begin ebEditorPanel member initialisation
    m_htmlFiles = NULL;
    m_horizontalButtonSizer = NULL;
    m_fileControlsSizer = NULL;
    m_flexGridSizer = NULL;
    m_tocTitle = NULL;
    m_fileLabel = NULL;
    m_fileCtrl = NULL;
    m_guideType = NULL;
    m_levelCtrl = NULL;
    m_showInTOC = NULL;
    m_showInNavMap = NULL;
    m_generateAutomaticallyCtrl = NULL;
    m_contentNotebook = NULL;
    m_descriptionCtrl = NULL;
////@end ebEditorPanel member initialisation
}


/*!
 * Control creation for ebMainPanel
 */

void ebEditorPanel::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin ebEditorPanel content construction
    ebEditorPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW, 5);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer3->Add(itemBoxSizer4, 1, wxGROW, 5);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer4->Add(itemBoxSizer5, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer6, 1, wxGROW, 5);

    wxArrayString m_htmlFilesStrings;
    m_htmlFiles = new wxCheckListBox( itemPanel1, ID_FILES_PAGE_HTML_FILES, wxDefaultPosition, wxSize(100, 80), m_htmlFilesStrings, wxLB_SINGLE );
    m_htmlFiles->SetHelpText(_("Lists the content files that are not generated."));
    if (ebEditorPanel::ShowToolTips())
        m_htmlFiles->SetToolTip(_("Lists the content files that are not generated."));
    itemBoxSizer6->Add(m_htmlFiles, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer5->Add(itemBoxSizer8, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer8->Add(itemBoxSizer9, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer9->Add(itemBoxSizer10, 1, wxGROW, 5);

    m_horizontalButtonSizer = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer10->Add(m_horizontalButtonSizer, 1, wxGROW, 5);

    m_horizontalButtonSizer->Add(5, 5, 1, wxALIGN_CENTER_VERTICAL, 5);

    wxBitmapButton* itemBitmapButton13 = new wxBitmapButton( itemPanel1, ID_FILES_PAGE_HTML_FILES_MOVE_DOWN, itemPanel1->GetBitmapResource(wxT("../../include/epubutils/bitmaps/down16x16.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton13->SetHelpText(_("Moves the selected item down."));
    if (ebEditorPanel::ShowToolTips())
        itemBitmapButton13->SetToolTip(_("Moves the selected item down."));
    m_horizontalButtonSizer->Add(itemBitmapButton13, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxBitmapButton* itemBitmapButton14 = new wxBitmapButton( itemPanel1, ID_FILES_PAGE_HTML_FILES_MOVE_UP, itemPanel1->GetBitmapResource(wxT("../../include/epubutils/bitmaps/up16x16.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton14->SetHelpText(_("Moves the selected item up."));
    if (ebEditorPanel::ShowToolTips())
        itemBitmapButton14->SetToolTip(_("Moves the selected item up."));
    m_horizontalButtonSizer->Add(itemBitmapButton14, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_horizontalButtonSizer->Add(0, 0, 0, wxALIGN_CENTER_VERTICAL, 5);

    wxBitmapButton* itemBitmapButton16 = new wxBitmapButton( itemPanel1, ID_FILES_PAGE_HTML_FILES_ADD, itemPanel1->GetBitmapResource(wxT("../../include/epubutils/bitmaps/addnote.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton16->SetHelpText(_("Click to add HTML or plain text files."));
    if (ebEditorPanel::ShowToolTips())
        itemBitmapButton16->SetToolTip(_("Click to add HTML or plain text files."));
    m_horizontalButtonSizer->Add(itemBitmapButton16, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 4);

    wxBitmapButton* itemBitmapButton17 = new wxBitmapButton( itemPanel1, ID_FILES_PAGE_HTML_FILES_DELETE, itemPanel1->GetBitmapResource(wxT("../../include/epubutils/bitmaps/deletenote.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton17->SetHelpText(_("Click to delete the reference to the selected file (not the actual file)."));
    if (ebEditorPanel::ShowToolTips())
        itemBitmapButton17->SetToolTip(_("Click to delete the reference to the selected file (not the actual file)."));
    m_horizontalButtonSizer->Add(itemBitmapButton17, 0, wxALIGN_CENTER_VERTICAL|wxALL, 4);

    m_fileControlsSizer = new wxBoxSizer(wxHORIZONTAL);
    m_horizontalButtonSizer->Add(m_fileControlsSizer, 0, wxALIGN_CENTER_VERTICAL, 5);

    wxBitmapButton* itemBitmapButton19 = new wxBitmapButton( itemPanel1, ID_FILES_PAGE_HTML_FILES_RELOAD, itemPanel1->GetBitmapResource(wxT("../../include/epubutils/bitmaps/reload16x16.png")), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
    itemBitmapButton19->SetHelpText(_("Click to reload the selected file from disk."));
    if (ebEditorPanel::ShowToolTips())
        itemBitmapButton19->SetToolTip(_("Click to reload the selected file from disk."));
    m_fileControlsSizer->Add(itemBitmapButton19, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_fileControlsSizer->Add(0, 0, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton21 = new wxButton( itemPanel1, ID_FILES_PAGE_HTML_FILES_VIEW, _("&View"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton21->SetHelpText(_("Click to view the selected file."));
    if (ebEditorPanel::ShowToolTips())
        itemButton21->SetToolTip(_("Click to view the selected file."));
    m_fileControlsSizer->Add(itemButton21, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 4);

    wxButton* itemButton22 = new wxButton( itemPanel1, ID_FILES_PAGE_HTML_FILES_EDIT, _("&Edit"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton22->SetHelpText(_("Click to edit the selected file."));
    if (ebEditorPanel::ShowToolTips())
        itemButton22->SetToolTip(_("Click to edit the selected file."));
    m_fileControlsSizer->Add(itemButton22, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 4);

    wxButton* itemButton23 = new wxButton( itemPanel1, ID_FILES_PAGE_HTML_FILES_IMPORT, _("Im&port"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton23->SetHelpText(_("Click to import text files and convert to HTML immediately."));
    if (ebEditorPanel::ShowToolTips())
        itemButton23->SetToolTip(_("Click to import text files and convert to HTML immediately."));
    m_fileControlsSizer->Add(itemButton23, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_flexGridSizer = new wxFlexGridSizer(5, 2, 0, 0);
    itemBoxSizer8->Add(m_flexGridSizer, 0, wxGROW, 5);

    wxStaticText* itemStaticText25 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Title:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText25, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    m_tocTitle = new wxTextCtrl( itemPanel1, ID_FILES_PAGE_TOC_TITLE, wxEmptyString, wxDefaultPosition, wxSize(180, -1), 0 );
    m_tocTitle->SetHelpText(_("The section title."));
    if (ebEditorPanel::ShowToolTips())
        m_tocTitle->SetToolTip(_("The section title."));
    m_flexGridSizer->Add(m_tocTitle, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_fileLabel = new wxStaticText( itemPanel1, wxID_STATIC, _("Fi&le:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(m_fileLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    m_fileCtrl = new wxTextCtrl( itemPanel1, ID_FILES_PAGE_TOC_FILENAME, wxEmptyString, wxDefaultPosition, wxSize(180, -1), wxTE_READONLY );
    m_fileCtrl->SetHelpText(_("The section file name."));
    if (ebEditorPanel::ShowToolTips())
        m_fileCtrl->SetToolTip(_("The section file name."));
    m_flexGridSizer->Add(m_fileCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText29 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Guide type:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText29, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    wxArrayString m_guideTypeStrings;
    m_guideType = new wxComboBox( itemPanel1, ID_FILES_PAGE_GUIDE_TYPE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_guideTypeStrings, wxCB_DROPDOWN );
    m_guideType->SetHelpText(_("Select <none> or a guide type to add to the epub guide section."));
    if (ebEditorPanel::ShowToolTips())
        m_guideType->SetToolTip(_("Select <none> or a guide type to add to the epub guide section."));
    m_flexGridSizer->Add(m_guideType, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText31 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Level:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_flexGridSizer->Add(itemStaticText31, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, 5);

    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxHORIZONTAL);
    m_flexGridSizer->Add(itemBoxSizer32, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);

    m_levelCtrl = new wxSpinCtrl( itemPanel1, ID_FILES_PAGE_LEVEL, _T("1"), wxDefaultPosition, wxSize(65, -1), wxSP_ARROW_KEYS, 1, 100, 1 );
    m_levelCtrl->SetHelpText(_("The depth of this item in the table of contents."));
    if (ebEditorPanel::ShowToolTips())
        m_levelCtrl->SetToolTip(_("The depth of this item in the table of contents."));
    itemBoxSizer32->Add(m_levelCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText34 = new wxStaticText( itemPanel1, wxID_STATIC, _("Show in:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer32->Add(itemStaticText34, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_showInTOC = new wxCheckBox( itemPanel1, ID_FILES_PAGE_SHOW_IN_TOC, _("TOC"), wxDefaultPosition, wxDefaultSize, 0 );
    m_showInTOC->SetValue(false);
    m_showInTOC->SetHelpText(_("Check to show in the generated contents page."));
    if (ebEditorPanel::ShowToolTips())
        m_showInTOC->SetToolTip(_("Check to show in the generated contents page."));
    itemBoxSizer32->Add(m_showInTOC, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_showInNavMap = new wxCheckBox( itemPanel1, ID_FILES_PAGE_SHOW_IN_NAVMAP, _("NavMap"), wxDefaultPosition, wxDefaultSize, 0 );
    m_showInNavMap->SetValue(false);
    m_showInNavMap->SetHelpText(_("Check to include in the NCX's NavMap section."));
    if (ebEditorPanel::ShowToolTips())
        m_showInNavMap->SetToolTip(_("Check to include in the NCX's NavMap section."));
    itemBoxSizer32->Add(m_showInNavMap, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    m_flexGridSizer->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_generateAutomaticallyCtrl = new wxCheckBox( itemPanel1, ID_FILES_PAGE_GENERATE_AUTOMATICALLY, _("&Generate this section automatically"), wxDefaultPosition, wxDefaultSize, 0 );
    m_generateAutomaticallyCtrl->SetValue(false);
    m_generateAutomaticallyCtrl->SetHelpText(_("Create this section automatically, if supported."));
    if (ebEditorPanel::ShowToolTips())
        m_generateAutomaticallyCtrl->SetToolTip(_("Create this section automatically, if supported."));
    m_flexGridSizer->Add(m_generateAutomaticallyCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_flexGridSizer->AddGrowableCol(1);

    wxBoxSizer* itemBoxSizer39 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer4->Add(itemBoxSizer39, 1, wxGROW, 5);

    m_contentNotebook = new wxExternalControllerBook( itemPanel1, ID_FILES_CONTENT_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT|wxBORDER_THEME );

    itemBoxSizer39->Add(m_contentNotebook, 1, wxGROW|wxALL, 5);

    m_descriptionCtrl = new wxStaticText( itemPanel1, wxID_STATIC, _("Book Editor"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer39->Add(m_descriptionCtrl, 0, wxGROW|wxALL, 5);

////@end ebEditorPanel content construction

    if ((GetWindowStyle() & ebEDITOR_PANEL_FILE_CONTROLS) == 0)
    {
        m_horizontalButtonSizer->Show(m_fileControlsSizer, false);
        m_flexGridSizer->Show(m_fileLabel, false);
        m_flexGridSizer->Show(m_fileCtrl, false);
    }

    //m_contentNotebook->SetSelection(0);

    wxArrayString guideTypeStrings;
    guideTypeStrings.Add(wxT("<none>"));
    guideTypeStrings.Add(wxT("cover"));
    guideTypeStrings.Add(wxT("title-page"));
    guideTypeStrings.Add(wxT("toc"));
    guideTypeStrings.Add(wxT("index"));
    guideTypeStrings.Add(wxT("glossary"));
    guideTypeStrings.Add(wxT("acknowledgements"));
    guideTypeStrings.Add(wxT("bibliography"));
    guideTypeStrings.Add(wxT("colophon"));
    guideTypeStrings.Add(wxT("copyright-page"));
    guideTypeStrings.Add(wxT("dedication"));
    guideTypeStrings.Add(wxT("epigraph"));
    guideTypeStrings.Add(wxT("foreword"));
    guideTypeStrings.Add(wxT("loi"));
    guideTypeStrings.Add(wxT("lot"));
    guideTypeStrings.Add(wxT("notes"));
    guideTypeStrings.Add(wxT("preface"));
    guideTypeStrings.Add(wxT("text"));
    m_guideType->Append(guideTypeStrings);

    //m_filesPage->SetScrollbars(10, 10, 0, 0);

}


/*!
 * Should we show tooltips?
 */

bool ebEditorPanel::ShowToolTips()
{
    // TODO
    return true;
    //return wxGetApp().UsingTooltips();
}

/*!
 * Get bitmap resources
 */

wxBitmap ebEditorPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin ebEditorPanel bitmap retrieval
    wxUnusedVar(name);
    if (name == _T("../../include/epubutils/bitmaps/down16x16.png"))
    {
        wxBitmap bitmap(down16x16_xpm);
        return bitmap;
    }
    else if (name == _T("../../include/epubutils/bitmaps/up16x16.png"))
    {
        wxBitmap bitmap(up16x16_xpm);
        return bitmap;
    }
    else if (name == _T("../../include/epubutils/bitmaps/addnote.png"))
    {
        wxBitmap bitmap(addnote_xpm);
        return bitmap;
    }
    else if (name == _T("../../include/epubutils/bitmaps/deletenote.png"))
    {
        wxBitmap bitmap(deletenote_xpm);
        return bitmap;
    }
    else if (name == _T("../../include/epubutils/bitmaps/reload16x16.png"))
    {
        wxBitmap bitmap(reload16x16_xpm);
        return bitmap;
    }
    return wxNullBitmap;
////@end ebEditorPanel bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon ebEditorPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin ebEditorPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end ebEditorPanel icon retrieval
}

/// Choose a folder
void ebEditorPanel::ChooseFolder(wxTextCtrl* textCtrl)
{
    wxString msg = _("Choose a directory");
    wxWindow* parent = wxGetTopLevelParent(this);

    wxDirDialog dirDlg(parent, msg, textCtrl->GetValue(), wxDD_DEFAULT_STYLE);
    if (dirDlg.ShowModal() == wxID_OK)
    {
        textCtrl->SetValue(dirDlg.GetPath());
    }
}

ebEditorData* ebEditorPanel::GetEditorData() const
{
    if (GetViewManager())
        return GetViewManager()->GetEditorData();
    else
        return NULL;
}

ebEditorSection* ebEditorPanel::GetCurrentSection() const
{
    if (GetViewManager())
        return GetViewManager()->GetCurrentSelection();
    else
        return NULL;
}

/// Show page
void ebEditorPanel::ShowPage(int page)
{
    ebEditorData* data = GetEditorData();
    if (data)
    {
        if (page == -1)
            GetViewManager()->ShowSection(NULL);
        else
        {
            ebEditorSection* section = data->GetSections()[page];
            GetViewManager()->ShowSection(section);
        }
    }
}

/// Save text if necessary
bool ebEditorPanel::SaveTextFile(int sel)
{
    return false;
}

/// Implement document saving
bool ebEditorPanel::DoSaveTextFile(const wxString& filename, bool leaveBackup)
{
    return true;
}


bool ebEditorPanel::SaveCurrentTextFile()
{
    if (m_lastSelection != -1)
        return SaveTextFile(m_lastSelection);
    else
        return false;
}

/// Load text
bool ebEditorPanel::LoadTextFile(int sel)
{
    return false;
}

bool ebEditorPanel::LoadCurrentFile()
{
    return false;
}

// Load image
bool ebEditorPanel::LoadImageFile(int sel)
{
    return false;
}

/// Choose a file
void ebEditorPanel::ChooseFile(wxTextCtrl* textCtrl, const wxString& wildcard, const wxString& ext)
{
}

/// List all the HTML files
void ebEditorPanel::PopulateHtmlFiles(int selectItem)
{
    m_noUpdate = true;

    int sel = m_htmlFiles->GetSelection();
    if (selectItem != -1)
        sel = selectItem;

    int oldCount = m_htmlFiles->GetCount();

    m_htmlFiles->Clear();

    if (GetEditorData())
    {
        size_t i;
        for (i = 0; i < GetEditorData()->GetSections().GetCount(); i++)
        {
            ebEditorSection* section = GetEditorData()->GetSections()[i];
            const ebHtmlFile& htmlFile = section->GetFileInfo();
            wxString name(wxFileNameFromPath(htmlFile.m_tocTitle));
            m_htmlFiles->Append(ebEpubGenerator::IndentString(name, htmlFile.m_level));
            m_htmlFiles->Check(m_htmlFiles->GetCount()-1, section->IsEnabled());
        }
    }

    if (sel > -1 && sel < (int) m_htmlFiles->GetCount() && (int) m_htmlFiles->GetCount() == oldCount)
        m_htmlFiles->SetSelection(sel);

    m_noUpdate = false;
}

// Add section to list
void ebEditorPanel::AddSectionToList(ebEditorSection* section)
{
    const ebHtmlFile& htmlFile = section->GetFileInfo();
    wxString name(wxFileNameFromPath(htmlFile.m_tocTitle));
    m_htmlFiles->Append(ebEpubGenerator::IndentString(name, htmlFile.m_level));
    m_htmlFiles->Check(m_htmlFiles->GetCount()-1, section->IsEnabled());
}

/// Show HTML item
void ebEditorPanel::ShowHtmlFile(int item, bool select)
{
    m_noUpdate = true;

    if (m_guideType->GetValidator())
        m_guideType->GetValidator()->TransferFromWindow();
    if (m_tocTitle->GetValidator())
        m_tocTitle->GetValidator()->TransferFromWindow();
    if (m_showInTOC->GetValidator())
        m_showInTOC->GetValidator()->TransferFromWindow();
    if (m_showInNavMap->GetValidator())
        m_showInNavMap->GetValidator()->TransferFromWindow();
    if (m_levelCtrl->GetValidator())
        m_levelCtrl->GetValidator()->TransferFromWindow();
    if (m_fileCtrl->GetValidator())
        m_fileCtrl->GetValidator()->TransferFromWindow();

    if (m_lastSelection != -1)
        SaveTextFile(m_lastSelection);

    if (item == -1)
    {
        m_guideType->SetValidator(wxDefaultValidator);
        m_guideType->SetSelection(0);

        m_tocTitle->SetValidator(wxDefaultValidator);
        m_tocTitle->SetValue(wxEmptyString);

        m_showInTOC->SetValidator(wxDefaultValidator);
        m_showInTOC->SetValue(true);

        m_showInNavMap->SetValidator(wxDefaultValidator);
        m_showInNavMap->SetValue(true);

        m_levelCtrl->SetValidator(wxDefaultValidator);
        m_levelCtrl->SetValue(1);

        m_fileCtrl->SetValidator(wxDefaultValidator);
        m_fileCtrl->SetValue(wxEmptyString);

        m_contentNotebook->SetSelection(0);

        m_descriptionCtrl->SetLabel(wxT(" "));

        ShowPage(-1);
    }
    else
    {
        if (GetEditorData())
        {
            ebEditorSection* section = GetEditorData()->GetSections()[item];
            ebHtmlFile& htmlFile = section->GetFileInfo();
            
            if (htmlFile.m_guideType.IsEmpty())
                htmlFile.m_guideType = wxT("<none>");
            
            m_guideType->SetValidator(wxGenericValidator(& htmlFile.m_guideType));
            m_tocTitle->SetValidator(wxGenericValidator(& htmlFile.m_tocTitle));
            m_showInTOC->SetValidator(wxGenericValidator(& htmlFile.m_showInTOC));
            m_showInNavMap->SetValidator(wxGenericValidator(& htmlFile.m_showInNavMap));
            m_levelCtrl->SetValidator(wxGenericValidator(& htmlFile.m_level));
            m_fileCtrl->SetValidator(wxGenericValidator(& htmlFile.m_fileLocation));
            
            m_guideType->GetValidator()->TransferToWindow();
            m_tocTitle->GetValidator()->TransferToWindow();
            m_showInTOC->GetValidator()->TransferToWindow();
            m_showInNavMap->GetValidator()->TransferToWindow();
            m_levelCtrl->GetValidator()->TransferToWindow();
            m_fileCtrl->GetValidator()->TransferToWindow();

            if (section->GetTemplate())
                m_descriptionCtrl->SetLabel(section->GetTemplate()->GetDescription(section->GetSectionType()));
            
            ShowPage(item);
        }
    }

    m_lastSelection = item;

    if (select)
        m_htmlFiles->SetSelection(item);

    m_noUpdate = false;
}

/*!
 * wxEVT_LEFT_DOWN event handler for ID_MAINPANEL
 */

void ebEditorPanel::OnLeftDown( wxMouseEvent& event )
{
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_EDIT
 */

void ebEditorPanel::OnFilesPageHtmlFilesEditUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCurrentSection() && GetCurrentSection()->SupportsEditExternally());
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_MOVE_UP
 */

void ebEditorPanel::OnFilesPageHtmlFilesMoveUpUpdate( wxUpdateUIEvent& event )
{
    int sel = m_htmlFiles->GetSelection();
    event.Enable(GetEditorData() != NULL && sel != -1 && sel > 0);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_TOC_FILENAME
 */

void ebEditorPanel::OnFilesPageTocFilenameUpdate( wxUpdateUIEvent& event )
{
    int sel = m_htmlFiles->GetSelection();
    event.Enable(GetEditorData() != NULL && sel != -1);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_GUIDE_TYPE
 */

void ebEditorPanel::OnFilesPageGuideTypeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCurrentSection() && GetCurrentSection()->SupportsGuideType());
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_SHOW_IN_TITLE_PAGE
 */

void ebEditorPanel::OnFilesPageShowInTocUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCurrentSection() && GetCurrentSection()->SupportsShowInTOC());
}


/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_FILES_PAGE_LEVEL
 */

void ebEditorPanel::OnFilesPageLevelTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    ebEditorSection* section = GetCurrentSection();
    int sel = m_htmlFiles->GetSelection();
    if (section && section->SupportsTOCTitle() && GetEditorData() != NULL)
    {
        const ebHtmlFile& htmlFile = section->GetFileInfo();
        int level = m_levelCtrl->GetValue();

        m_htmlFiles->SetString(sel, ebEpubGenerator::IndentString(htmlFile.m_tocTitle, level));
        section->SetModified(true);
        GetEditorData()->SetModified(true);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_LEVEL
 */

void ebEditorPanel::OnFilesPageLevelUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCurrentSection() && GetCurrentSection()->SupportsLevel());
}


/*!
 * wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_FILES_PAGE_LEVEL
 */

void ebEditorPanel::OnFilesPageLevelUpdated( wxSpinEvent& WXUNUSED(event) )
{
    ebEditorSection* section = GetCurrentSection();
    int sel = m_htmlFiles->GetSelection();
    if (sel != -1 && section && section->SupportsLevel() && GetEditorData())
    {
        const ebHtmlFile& htmlFile = section->GetFileInfo();
        int level = m_levelCtrl->GetValue();

        m_htmlFiles->SetString(sel, ebEpubGenerator::IndentString(htmlFile.m_tocTitle, level));
        section->SetModified(true);
        GetEditorData()->SetModified(true);
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_MOVE_UP
 */

void ebEditorPanel::OnFilesPageHtmlFilesMoveUpClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetViewManager()->CanMoveUp(GetViewManager()->GetCurrentSelection()))
        GetViewManager()->MoveUp(GetViewManager()->GetCurrentSelection());
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_MOVE_DOWN
 */

void ebEditorPanel::OnFilesPageHtmlFilesMoveDownClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetViewManager()->CanMoveDown(GetViewManager()->GetCurrentSelection()))
        GetViewManager()->MoveDown(GetViewManager()->GetCurrentSelection());
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_ADD
 */

void ebEditorPanel::OnFilesPageHtmlFilesAddClick( wxCommandEvent& WXUNUSED(event) )
{
    GetViewManager()->AddSection(wxGetTopLevelParent(this));
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_DELETE
 */

void ebEditorPanel::OnFilesPageHtmlFilesDeleteClick( wxCommandEvent& WXUNUSED(event) )
{
    GetViewManager()->DeleteSection(GetViewManager()->GetCurrentSelection(), wxGetTopLevelParent(this));
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_DELETE
 */

void ebEditorPanel::OnFilesPageHtmlFilesDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditorData() && GetCurrentSection() && GetCurrentSection()->SupportsDeletion());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_VIEW
 */

void ebEditorPanel::OnFilesPageHtmlFilesViewClick( wxCommandEvent& WXUNUSED(event) )
{
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_EDIT
 */

void ebEditorPanel::OnFilesPageHtmlFilesEditClick( wxCommandEvent& WXUNUSED(event) )
{
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_IMPORT
 */

void ebEditorPanel::OnFilesPageHtmlFilesImportClick( wxCommandEvent& WXUNUSED(event) )
{
}


/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_FILES_PAGE_HTML_FILES
 */

void ebEditorPanel::OnFilesPageHtmlFilesSelected( wxCommandEvent& event )
{
    if (!m_noUpdate)
    {
        int i = event.GetSelection();
        if (i != -1)
        {
            ShowHtmlFile(i);
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_MOVE_DOWN
 */

void ebEditorPanel::OnFilesPageHtmlFilesMoveDownUpdate( wxUpdateUIEvent& event )
{
    int sel = m_htmlFiles->GetSelection();
    event.Enable(GetEditorData() != NULL && sel != -1 && sel < (int) (m_htmlFiles->GetCount()-1));
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_VIEW
 */

void ebEditorPanel::OnFilesPageHtmlFilesViewUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditorData() && GetCurrentSection() && GetCurrentSection()->SupportsViewExternally());
}

/// Popup menu event handler
void ebEditorPanel::OnCommandMenu(wxCommandEvent& event)
{
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_ADD
 */

void ebEditorPanel::OnFilesPageHtmlFilesAddUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditorData() != NULL);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_IMPORT
 */

void ebEditorPanel::OnFilesPageHtmlFilesImportUpdate( wxUpdateUIEvent& event )
{
    event.Enable(false);
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_FILES_PAGE_TOC_TITLE
 */

void ebEditorPanel::OnFilesPageTocTitleTextUpdated( wxCommandEvent& event )
{
    if (m_noUpdate)
        return;

    wxString str = event.GetString();
    int sel = m_htmlFiles->GetSelection();
    if (sel != -1 && GetEditorData())
    {
        ebEditorSection* section = GetEditorData()->GetSections()[sel];
        const ebHtmlFile& htmlFile = section->GetFileInfo();
        int level = m_levelCtrl->GetValue();

        if (htmlFile.m_tocTitle != str)
        {
            m_htmlFiles->SetString(sel, ebEpubGenerator::IndentString(str, level));
            
            m_tocTitle->GetValidator()->TransferFromWindow();
            
            section->SetModified(true);
            GetEditorData()->SetModified(true);
        }
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_TOC_TITLE
 */

void ebEditorPanel::OnFilesPageTocTitleUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditorData() && GetCurrentSection() && GetCurrentSection()->SupportsTOCTitle());
}


/*!
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_FILES_PAGE_SHOW_IN_NAVMAP
 */

void ebEditorPanel::OnFilesPageShowInNavmapClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCurrentSection())
        GetCurrentSection()->SetModified(true);

    if (GetEditorData())
        GetEditorData()->SetModified(true);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_SHOW_IN_NAVMAP
 */

void ebEditorPanel::OnFilesPageShowInNavmapUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditorData() && GetCurrentSection() && GetCurrentSection()->SupportsShowInNavMap());
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_FILES_PAGE_HTML_FILES_RELOAD
 */

void ebEditorPanel::OnFilesPageHtmlFilesReloadClick( wxCommandEvent& WXUNUSED(event) )
{
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_HTML_FILES_RELOAD
 */

void ebEditorPanel::OnFilesPageHtmlFilesReloadUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetEditorData() && m_htmlFiles->GetSelection() != -1);
}


/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_FILES_PAGE_GUIDE_TYPE
 */

void ebEditorPanel::OnFilesPageGuideTypeSelected( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCurrentSection())
        GetCurrentSection()->SetModified(true);
    if (GetEditorData())
        GetEditorData()->SetModified(true);
}


/*!
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_FILES_PAGE_SHOW_IN_TITLE_PAGE
 */

void ebEditorPanel::OnFilesPageShowInTocClick( wxCommandEvent& WXUNUSED(event) )
{
    if (GetCurrentSection())
        GetCurrentSection()->SetModified(true);
    if (GetEditorData())
        GetEditorData()->SetModified(true);
}

/// Returns the original file or temporary filename if there is a selection
wxString ebEditorPanel::GetFilenameForFileOrFragment(const wxString& originalFilename, wxTextCtrl* textCtrl)
{
    wxString filename(originalFilename);
    return filename;
}


/*
 * wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_FILES_PAGE_HTML_FILES
 */

void ebEditorPanel::OnFilesPageHtmlFilesToggled( wxCommandEvent& event )
{
    if (m_noUpdate)
        return;

    if (GetCurrentSection())
    {
        GetCurrentSection()->Enable(event.IsChecked());
        GetCurrentSection()->SetModified(true);
    }
    if (GetEditorData())
        GetEditorData()->SetModified(true);
}


/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_FILES_PAGE_GENERATE_AUTOMATICALLY
 */

void ebEditorPanel::OnFilesPageGenerateAutomaticallyClick( wxCommandEvent& event )
{
    if (m_noUpdate)
        return;

    if (GetCurrentSection() && GetCurrentSection()->SupportsAutoGeneration())
    {
        GetCurrentSection()->SetAutoGenerate(event.IsChecked());
        GetCurrentSection()->SetModified(true);
        if (GetEditorData())
            GetEditorData()->SetModified(true);

        if (GetViewManager()->GetCurrentSectionView())
            GetViewManager()->GetCurrentSectionView()->OnChangeAutoGenerate(event.IsChecked());
    }
}


/*
 * wxEVT_UPDATE_UI event handler for ID_FILES_PAGE_GENERATE_AUTOMATICALLY
 */

void ebEditorPanel::OnFilesPageGenerateAutomaticallyUpdate( wxUpdateUIEvent& event )
{
    event.Enable(GetCurrentSection() &&
        (GetCurrentSection()->SupportsAutoGeneration() && !GetCurrentSection()->ForceAutoGeneration()));
    event.Check(GetCurrentSection() && (GetCurrentSection()->GetAutoGenerate() || GetCurrentSection()->ForceAutoGeneration()));
}
