/////////////////////////////////////////////////////////////////////////////
// Name:        snippetsdialog.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     27/08/2009 13:38:16
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "symbols.h"

#if wbUSE_SNIPPETS
////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "wx/tokenzr.h"

#include "wbutils.h"
#include "snippetsdialog.h"

#include "fileutils/fileutils.h"

////@begin XPM images
////@end XPM images


/*!
 * wbSnippetsDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbSnippetsDialog, wxDialog )


/*!
 * wbSnippetsDialog event table definition
 */

BEGIN_EVENT_TABLE( wbSnippetsDialog, wxDialog )

////@begin wbSnippetsDialog event table entries
    EVT_IDLE( wbSnippetsDialog::OnIdle )
    EVT_TEXT( ID_SNIPPETSDIALOG_SEARCH, wbSnippetsDialog::OnSnippetsdialogSearchTextUpdated )
    EVT_TEXT_ENTER( ID_SNIPPETSDIALOG_SEARCH, wbSnippetsDialog::OnSnippetsdialogSearchEnter )
    EVT_TREE_SEL_CHANGED( ID_SNIPPETSDIALOG_TREECTRL, wbSnippetsDialog::OnSnippetsdialogTreectrlSelChanged )
    EVT_COMBOBOX( ID_SNIPPETSDIALOG_SNIPPETFILES, wbSnippetsDialog::OnSnippetsdialogSnippetfilesSelected )
    EVT_UPDATE_UI( ID_SNIPPETSDIALOG_NAMECTRL, wbSnippetsDialog::OnSnippetsdialogNamectrlUpdate )
    EVT_BUTTON( ID_SNIPPETSDIALOG_PREVIOUS, wbSnippetsDialog::OnSnippetsdialogPreviousClick )
    EVT_UPDATE_UI( ID_SNIPPETSDIALOG_PREVIOUS, wbSnippetsDialog::OnSnippetsdialogPreviousUpdate )
    EVT_BUTTON( ID_SNIPPETSDIALOG_NEXT, wbSnippetsDialog::OnSnippetsdialogNextClick )
    EVT_UPDATE_UI( ID_SNIPPETSDIALOG_NEXT, wbSnippetsDialog::OnSnippetsdialogNextUpdate )
    EVT_UPDATE_UI( ID_SNIPPETSDIALOG_DESCRIPTIONCTRL, wbSnippetsDialog::OnSnippetsdialogDescriptionctrlUpdate )
    EVT_UPDATE_UI( ID_SNIPPETSDIALOG_CODECTRL, wbSnippetsDialog::OnSnippetsdialogCodectrlUpdate )
    EVT_UPDATE_UI( ID_SNIPPETSDIALOG_PARAMETERSCTRL, wbSnippetsDialog::OnSnippetsdialogParametersctrlUpdate )
    EVT_UPDATE_UI( ID_SNIPPETSDIALOG_INSERTINCLUDE, wbSnippetsDialog::OnSnippetsdialogInsertincludeUpdate )
    EVT_UPDATE_UI( ID_SNIPPETSDIALOG_INCLUDE_FILE, wbSnippetsDialog::OnSnippetsdialogIncludeFileUpdate )
    EVT_BUTTON( ID_SNIPPETSDIALOG_COPY_CODE, wbSnippetsDialog::OnSnippetsdialogCopyCodeClick )
    EVT_UPDATE_UI( ID_SNIPPETSDIALOG_COPY_CODE, wbSnippetsDialog::OnSnippetsdialogCopyCodeUpdate )
    EVT_BUTTON( ID_SNIPPETSDIALOG_RESET_PARAMETERS, wbSnippetsDialog::OnSnippetsdialogResetParametersClick )
    EVT_UPDATE_UI( ID_SNIPPETSDIALOG_RESET_PARAMETERS, wbSnippetsDialog::OnSnippetsdialogResetParametersUpdate )
    EVT_BUTTON( wxID_HELP, wbSnippetsDialog::OnHelpClick )
////@end wbSnippetsDialog event table entries

END_EVENT_TABLE()


/*!
 * wbSnippetsDialog constructors
 */

wbSnippetsDialog::wbSnippetsDialog()
{
    Init();
}

wbSnippetsDialog::wbSnippetsDialog( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, caption, pos, size, style);
}


/*!
 * wbSnippetsDialog creator
 */

bool wbSnippetsDialog::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wbSnippetsDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    Centre();
////@end wbSnippetsDialog creation
    return true;
}


/*!
 * wbSnippetsDialog destructor
 */

wbSnippetsDialog::~wbSnippetsDialog()
{
////@begin wbSnippetsDialog destruction
////@end wbSnippetsDialog destruction
}


/*!
 * Member initialisation
 */

void wbSnippetsDialog::Init()
{
    m_ignoreUpdates = false;
    m_currentSnippet = NULL;
    m_searchModified = false;
    m_lastModifiedSearch = 0;

    m_snippetProperties.SetDialog(this);

////@begin wbSnippetsDialog member initialisation
    m_searchCtrl = NULL;
    m_treeCtrl = NULL;
    m_snippetFilesCtrl = NULL;
    m_nameCtrl = NULL;
    m_previousCtrl = NULL;
    m_nextCtrl = NULL;
    m_descriptionCtrl = NULL;
    m_codeCtrl = NULL;
    m_parametersCtrl = NULL;
    m_insertIncludeCtrl = NULL;
    m_includeFileCtrl = NULL;
////@end wbSnippetsDialog member initialisation
}


/*!
 * Control creation for wbSnippetsDialog
 */

void wbSnippetsDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbSnippetsDialog content construction
    wbSnippetsDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxSplitterWindow* itemSplitterWindow4 = new wxSplitterWindow( itemDialog1, ID_SNIPPETSDIALOG_SPLITTERWINDOW, wxDefaultPosition, wxSize(100, 100), wxNO_BORDER );
    itemSplitterWindow4->SetMinimumPaneSize(200);

    wxPanel* itemPanel5 = new wxPanel( itemSplitterWindow4, ID_SNIPPETSDIALOG_LEFTPANEL, wxDefaultPosition, wxSize(100, -1), wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    itemPanel5->SetSizer(itemBoxSizer6);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer6->Add(itemBoxSizer7, 0, wxGROW, 5);
    m_searchCtrl = new wxSearchCtrl( itemPanel5, ID_SNIPPETSDIALOG_SEARCH, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );
    itemBoxSizer7->Add(m_searchCtrl, 1, wxALIGN_CENTER_VERTICAL, 5);

    m_treeCtrl = new wxTreeCtrl( itemPanel5, ID_SNIPPETSDIALOG_TREECTRL, wxDefaultPosition, wxSize(20, 20), wxTR_HAS_BUTTONS |wxTR_LINES_AT_ROOT|wxTR_HIDE_ROOT|wxTR_SINGLE );
    itemBoxSizer6->Add(m_treeCtrl, 1, wxGROW|wxTOP, 5);

    wxArrayString m_snippetFilesCtrlStrings;
    m_snippetFilesCtrl = new wxComboBox( itemPanel5, ID_SNIPPETSDIALOG_SNIPPETFILES, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_snippetFilesCtrlStrings, wxCB_READONLY );
    itemBoxSizer6->Add(m_snippetFilesCtrl, 0, wxGROW|wxTOP, 5);

    wxPanel* itemPanel11 = new wxPanel( itemSplitterWindow4, ID_SNIPPETSDIALOG_RIGHTPANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxVERTICAL);
    itemPanel11->SetSizer(itemBoxSizer12);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer12->Add(itemBoxSizer13, 1, wxGROW, 5);
    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer13->Add(itemBoxSizer14, 0, wxGROW, 5);
    m_nameCtrl = new wxTextCtrl( itemPanel11, ID_SNIPPETSDIALOG_NAMECTRL, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    m_nameCtrl->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    itemBoxSizer14->Add(m_nameCtrl, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    m_previousCtrl = new wxButton( itemPanel11, ID_SNIPPETSDIALOG_PREVIOUS, _("<"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_previousCtrl->Show(false);
    itemBoxSizer14->Add(m_previousCtrl, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    m_nextCtrl = new wxButton( itemPanel11, ID_SNIPPETSDIALOG_NEXT, _(">"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    m_nextCtrl->Show(false);
    itemBoxSizer14->Add(m_nextCtrl, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxBOTTOM, 5);

    wxStaticText* itemStaticText18 = new wxStaticText( itemPanel11, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer13->Add(itemStaticText18, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_descriptionCtrl = new wxHtmlWindow( itemPanel11, ID_SNIPPETSDIALOG_DESCRIPTIONCTRL, wxDefaultPosition, wxSize(-1, 100), wxHW_SCROLLBAR_AUTO|wxVSCROLL|wbGetControlBorderStyle() );
    itemBoxSizer13->Add(m_descriptionCtrl, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText20 = new wxStaticText( itemPanel11, wxID_STATIC, _("&Code:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer13->Add(itemStaticText20, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_codeCtrl = new wbSnippetCodeCtrl( itemPanel11, ID_SNIPPETSDIALOG_CODECTRL, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_MULTILINE );
    itemBoxSizer13->Add(m_codeCtrl, 3, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText22 = new wxStaticText( itemPanel11, wxID_STATIC, _("&Parameters:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer13->Add(itemStaticText22, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer23 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer13->Add(itemBoxSizer23, 2, wxGROW, 5);
    wxBoxSizer* itemBoxSizer24 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer23->Add(itemBoxSizer24, 1, wxGROW, 5);
    m_parametersCtrl = new wxPropertyEditorCtrl( itemPanel11, ID_SNIPPETSDIALOG_PARAMETERSCTRL, wxDefaultPosition, wxSize(-1, 40), wxNO_BORDER|wxTAB_TRAVERSAL|wxPE_NO_MARGINS );
    itemBoxSizer24->Add(m_parametersCtrl, 2, wxGROW|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer26 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer24->Add(itemBoxSizer26, 0, wxGROW, 5);
    m_insertIncludeCtrl = new wxCheckBox( itemPanel11, ID_SNIPPETSDIALOG_INSERTINCLUDE, _("Insert &include:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_insertIncludeCtrl->SetValue(false);
    itemBoxSizer26->Add(m_insertIncludeCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    m_includeFileCtrl = new wxTextCtrl( itemPanel11, ID_SNIPPETSDIALOG_INCLUDE_FILE, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    itemBoxSizer26->Add(m_includeFileCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer29 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer23->Add(itemBoxSizer29, 0, wxALIGN_TOP, 5);
    wxButton* itemButton30 = new wxButton( itemPanel11, ID_SNIPPETSDIALOG_COPY_CODE, _("Copy Code"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer29->Add(itemButton30, 0, wxGROW|wxALL, 5);

    wxButton* itemButton31 = new wxButton( itemPanel11, ID_SNIPPETSDIALOG_RESET_PARAMETERS, _("Reset Parameters"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer29->Add(itemButton31, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    itemSplitterWindow4->SplitVertically(itemPanel5, itemPanel11, 200);
    itemBoxSizer3->Add(itemSplitterWindow4, 1, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer32 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer32, 0, wxGROW|wxALL, 5);
    wxButton* itemButton33 = new wxButton( itemDialog1, wxID_OK, _("I&nsert"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer32->AddButton(itemButton33);

    wxButton* itemButton34 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer32->AddButton(itemButton34);

    wxButton* itemButton35 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer32->AddButton(itemButton35);

    itemStdDialogButtonSizer32->Realize();

////@end wbSnippetsDialog content construction

    UIUtilities::FixBoldHeadings(this, true);

    size_t currentFile = 0;
    size_t i;
    for (i = 0; i < wxGetApp().GetSnippets().GetSnippetFiles().GetCount(); i++)
    {
        wxString f = wxGetApp().GetSnippets().GetSnippetFiles()[i];
        wxString name = wxFileNameFromPath(f);
        FileUtilities::StripExtension(name);

        m_snippetFilesCtrl->Append(name);

        if (f == wxGetApp().GetSnippets().GetCurrentSnippetFile())
        {
            currentFile = i;

            if (wxGetApp().GetSnippets().GetCount() == 0)
                wxGetApp().GetSnippets().LoadXML(f);
        }
    }

    m_ignoreUpdates = true;
    m_snippetFilesCtrl->SetSelection(currentFile);
    m_ignoreUpdates = false;
    
    PopulateTree();
}

// Populates tree control
void wbSnippetsDialog::PopulateTree()
{
    m_ignoreUpdates = true;

    m_treeCtrl->DeleteAllItems();

    wxTreeItemId rootId = m_treeCtrl->AddRoot(_("Snippets"));

    wxString matchText = m_searchCtrl->GetValue();

    wbSnippetArray& snippets = wxGetApp().GetSnippets().GetSnippets();
    size_t i;
    for (i = 0; i < snippets.GetCount(); i++)
    {
        wbSnippet* snippet = snippets[i];

        if (snippet->Matches(matchText))
        {
            // Assume single category for now
            wxString category = snippet->GetCategories();
            
            wxArrayString categoryPath;
            wxStringTokenizer tkz(category, wxT("/"));
            while (tkz.HasMoreTokens())
            {
                wxString token = tkz.GetNextToken();
                categoryPath.Add(token);
            }
            
            wxTreeItemId parentId = rootId;
            if (categoryPath.GetCount() > 0)
            {
                size_t j;
                for (j = 0; j < categoryPath.GetCount(); j++)
                {
                    wxString nodeName = categoryPath[j];
                    
                    // Find or create this name under the current tree parent.
                    bool found = false;
                    
                    wxTreeItemIdValue cookie;
                    wxTreeItemId foundChildId;
                    wxTreeItemId childId = m_treeCtrl->GetFirstChild(parentId, cookie);
                    while (childId.IsOk())
                    {
                        wbSnippetTreeData* treeData = (wbSnippetTreeData*) m_treeCtrl->GetItemData(childId);
                        if (treeData && treeData->GetCategory() == nodeName)
                        {
                            foundChildId = childId;
                            break;
                        }
                        else
                            childId = m_treeCtrl->GetNextChild(parentId, cookie);
                    }
                    
                    if (!foundChildId)
                    {
                        wxTreeItemId nextId = m_treeCtrl->AppendItem(parentId, nodeName, -1, -1, new wbSnippetTreeData(NULL, nodeName));
                        
                        parentId = nextId;
                    }
                    else
                        parentId = foundChildId;
                }
            }
            wxTreeItemId id = m_treeCtrl->AppendItem(parentId, snippet->GetName(), -1, -1, new wbSnippetTreeData(snippet, snippet->GetName()));
            m_treeCtrl->SetItemBold(id, true);
        }
    }
    if (m_treeCtrl->GetChildrenCount(rootId) > 0)
        m_treeCtrl->ExpandAll();
        //m_treeCtrl->Expand(rootId);

    m_ignoreUpdates = false;

    wxTreeItemId firstItem = FindNextSnippet(rootId);
    if (firstItem.IsOk())
    {
        //wbSnippetTreeData* treeData = (wbSnippetTreeData*) m_treeCtrl->GetItemData(firstItem);
        //ShowSnippet(treeData->GetSnippet());
        m_treeCtrl->SelectItem(firstItem);
    }
    else
        ShowSnippet(NULL);

    m_searchCtrl->SetFocus();
}

/// Show the given snippet
void wbSnippetsDialog::ShowSnippet(wbSnippet* snippet)
{
    m_currentSnippet = snippet;
    if (m_currentSnippet)
    {
        m_nameCtrl->SetValue(snippet->GetName());
        m_descriptionCtrl->SetPage(snippet->GetHTMLDescription());
        m_includeFileCtrl->SetValue(snippet->GetIncludeFile());

        //m_codeCtrl->SetValue(snippet->GetCodeTemplate());

        m_snippetProperties.GetProperties() = m_currentSnippet->GetProperties();
        m_parametersCtrl->ShowData(& m_snippetProperties);
        m_parametersCtrl->Enable(true);
        m_parametersCtrl->Show(true);
        m_insertIncludeCtrl->SetValue(true);

        ApplyParameters();
    }
    else
    {
        m_nameCtrl->SetValue(wxEmptyString);
        m_descriptionCtrl->SetPage(wxEmptyString);
        m_codeCtrl->SetValue(wxEmptyString);
        m_includeFileCtrl->SetValue(wxEmptyString);

        m_parametersCtrl->ClearEditor();
        m_snippetProperties.GetProperties().Clear();
    }
}

wxTreeItemId wbSnippetsDialog::FindNextSibling(wxTreeItemId& id) const
{
    wxTreeItemId parent = m_treeCtrl->GetItemParent(id);
    if (!parent.IsOk())
        return wxTreeItemId();

    wxTreeItemIdValue cookie;
    wxTreeItemId child = m_treeCtrl->GetFirstChild(parent, cookie);
    while (child.IsOk())
    {
        wxTreeItemId next = m_treeCtrl->GetNextChild(parent, cookie);
        if (child == id)
            return next;
        child = next;
    }
    
    return wxTreeItemId();
}

wxTreeItemId wbSnippetsDialog::FindFirstChild(wxTreeItemId& id) const
{
    if (m_treeCtrl->GetChildrenCount(id) > 0)
    {
        wxTreeItemIdValue cookie;
        return m_treeCtrl->GetFirstChild(id, cookie);
    }
    return wxTreeItemId();
}

wxTreeItemId wbSnippetsDialog::FindNextItem(wxTreeItemId& id) const
{
    /* To find the next document:
     * - find first child
     * - if none, find next sibling
     * - if none, go to parent, find next sibling
     * - TODO: call Next again if a node with no content
     */
    wxTreeItemId next = FindFirstChild(id);
    if (!next.IsOk())
    {
        wxTreeItemId id1 = id;
        while (id1.IsOk() && !next.IsOk())
        {
            next = FindNextSibling(id1);
            id1 = m_treeCtrl->GetItemParent(id1);
        }
    }
    return next;
}

wxTreeItemId wbSnippetsDialog::FindNextSnippet(wxTreeItemId& id) const
{
    wxTreeItemId next = FindNextItem(id);
    while (true)
    {
        if (!next.IsOk())
            return wxTreeItemId();

        wbSnippetTreeData* treeData = (wbSnippetTreeData*) m_treeCtrl->GetItemData(next);
        if (treeData && treeData->GetSnippet())
            return next;

        next = FindNextItem(next);
    }

    return wxTreeItemId();
}

// Gets the code text
wxString wbSnippetsDialog::GetCodeText() const
{
    return m_codeCtrl->GetValue();
}

// Gets the include file
wxString wbSnippetsDialog::GetIncludeFile() const
{
    return m_includeFileCtrl->GetValue();
}

// Returns true if we should insert the include file
bool wbSnippetsDialog::ShouldInsertIncludeFile() const
{
    return m_insertIncludeCtrl->GetValue();
}

// Apply parameters
void wbSnippetsDialog::ApplyParameters()
{
    if (m_currentSnippet)
    {
        wxString code = m_currentSnippet->ApplyParametersToCode(m_snippetProperties.GetProperties());

        wxWindow* focusWindow = FindFocus();
        m_codeCtrl->SetValue(code);
        if (focusWindow)
            focusWindow->SetFocus();
    }
}

/*!
 * Should we show tooltips?
 */

bool wbSnippetsDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbSnippetsDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbSnippetsDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbSnippetsDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbSnippetsDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbSnippetsDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbSnippetsDialog icon retrieval
}


/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_SNIPPETSDIALOG_SEARCH
 */

void wbSnippetsDialog::OnSnippetsdialogSearchTextUpdated( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;
        
    m_searchModified = true;
    m_lastModifiedSearch = wxGetLocalTime();
    //PopulateTree();
}


/*!
 * wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_SNIPPETSDIALOG_TREECTRL
 */

void wbSnippetsDialog::OnSnippetsdialogTreectrlSelChanged( wxTreeEvent& event )
{
    if (m_ignoreUpdates)
        return;

    wbSnippetTreeData* treeData = (wbSnippetTreeData*) m_treeCtrl->GetItemData(event.GetItem());
    if (treeData && treeData->GetSnippet())
    {
        ShowSnippet(treeData->GetSnippet());
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_PREVIOUS
 */

void wbSnippetsDialog::OnSnippetsdialogPreviousClick( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_PREVIOUS in wbSnippetsDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_PREVIOUS in wbSnippetsDialog. 
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_PREVIOUS
 */

void wbSnippetsDialog::OnSnippetsdialogPreviousUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_PREVIOUS in wbSnippetsDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_PREVIOUS in wbSnippetsDialog. 
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_NEXT
 */

void wbSnippetsDialog::OnSnippetsdialogNextClick( wxCommandEvent& event )
{
////@begin wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_NEXT in wbSnippetsDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_NEXT in wbSnippetsDialog. 
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_NEXT
 */

void wbSnippetsDialog::OnSnippetsdialogNextUpdate( wxUpdateUIEvent& event )
{
////@begin wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_NEXT in wbSnippetsDialog.
    // Before editing this code, remove the block markers.
    event.Skip();
////@end wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_NEXT in wbSnippetsDialog. 
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_NAMECTRL
 */

void wbSnippetsDialog::OnSnippetsdialogNamectrlUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSnippet != NULL);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_DescriptionCtrl
 */

void wbSnippetsDialog::OnSnippetsdialogDescriptionctrlUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSnippet != NULL);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_CODECTRL
 */

void wbSnippetsDialog::OnSnippetsdialogCodectrlUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSnippet != NULL);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_PARAMETERSCTRL
 */

void wbSnippetsDialog::OnSnippetsdialogParametersctrlUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSnippet != NULL);
}

/*!
 * wxEVT_IDLE event handler for ID_SNIPPETSDIALOG
 */

void wbSnippetsDialog::OnIdle( wxIdleEvent& event )
{
    if (m_searchModified)
    {
        static long secondsUntilRegenerate = 1;
        if (wxGetLocalTime() > (m_lastModifiedSearch + secondsUntilRegenerate))
        {
            m_searchModified = false;
            PopulateTree();
        }
    }
    event.Skip();
}




/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_SNIPPETSDIALOG_SNIPPETFILES
 */

void wbSnippetsDialog::OnSnippetsdialogSnippetfilesSelected( wxCommandEvent& event )
{
    if (m_ignoreUpdates)
        return;
        
    int sel = event.GetSelection();

    wxString f = wxGetApp().GetSnippets().GetSnippetFiles()[sel];

    wxGetApp().GetSnippets().LoadXML(f);
    wxGetApp().GetSnippets().SetCurrentSnippetFile(f);

    PopulateTree();
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_COPY_CODE
 */

void wbSnippetsDialog::OnSnippetsdialogCopyCodeClick( wxCommandEvent& WXUNUSED(event) )
{
    m_codeCtrl->SelectAll();
    m_codeCtrl->Copy();
    m_codeCtrl->SetSelectionStart(-1);
    m_codeCtrl->SetSelectionEnd(-1);
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_COPY_CODE
 */

void wbSnippetsDialog::OnSnippetsdialogCopyCodeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSnippet != NULL);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SNIPPETSDIALOG_RESET_PARAMETERS
 */

void wbSnippetsDialog::OnSnippetsdialogResetParametersClick( wxCommandEvent& WXUNUSED(event) )
{
    if (m_currentSnippet)
    {
        m_parametersCtrl->SaveCurrentValue(); // cancel editing

        m_snippetProperties.GetProperties() = m_currentSnippet->GetProperties();
        m_parametersCtrl->ShowData(& m_snippetProperties);
        
        ApplyParameters();
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_RESET_PARAMETERS
 */

void wbSnippetsDialog::OnSnippetsdialogResetParametersUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSnippet != NULL);
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_INCLUDE_FILE
 */

void wbSnippetsDialog::OnSnippetsdialogIncludeFileUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSnippet != NULL);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbSnippetsDialog::OnHelpClick( wxCommandEvent& WXUNUSED(event) )
{
    // TODO
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_SNIPPETSDIALOG_INSERTINCLUDE
 */

void wbSnippetsDialog::OnSnippetsdialogInsertincludeUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_currentSnippet != NULL && !m_includeFileCtrl->GetValue().IsEmpty());
}


/*!
 * wxEVT_COMMAND_TEXT_ENTER event handler for ID_SNIPPETSDIALOG_SEARCH
 */

void wbSnippetsDialog::OnSnippetsdialogSearchEnter( wxCommandEvent& WXUNUSED(event) )
{
    m_searchModified = false;
    PopulateTree();
}

/*
 * wbSnippetTreeData
 */

wbSnippetTreeData::wbSnippetTreeData(wbSnippet* snippet, const wxString& category)
{
    m_snippet = snippet;
    m_category = category;
}

/*
 * wbSnippetProperties
 */

IMPLEMENT_CLASS(wbSnippetProperties, wxPropertyEditorData)

wbSnippetProperties::wbSnippetProperties()
{
    m_dialog = NULL;
}

wbSnippetProperties::~wbSnippetProperties()
{
}

/// Apply the property.
bool wbSnippetProperties::ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh)
{
    m_dialog->ApplyParameters();

    return true;
}

/// Can we edit this property?
bool wbSnippetProperties::CanEditProperty(wbProperty* prop)
{
    return true;
}

/// The default property
wxString wbSnippetProperties::GetDefaultProperty()
{
    return wxEmptyString;
}

/// Notification that the properties have been modified
void wbSnippetProperties::Modify()
{
}

wbSnippetCodeCtrl::wbSnippetCodeCtrl(
        wxWindow* parent, wxWindowID id, const wxString& value,
        const wxPoint& pos, const wxSize& size, long style):

        wbCodeEditorCtrl(wxT("C++"), parent, id, value, pos, size, style)
{
    SetWrapMode (wxSTC_WRAP_WORD); // wxSTC_WRAP_NONE
    SetMarginWidth (0,0);
    SetMarginWidth (1,0);
    SetMarginWidth (2,0);

#if 0
#ifdef __WXMSW__
    wxFont font(8, wxMODERN, wxNORMAL, wxNORMAL);
#else
    wxFont font(11, wxMODERN, wxNORMAL, wxNORMAL);
#endif
    StyleSetFont(wxSTC_STYLE_DEFAULT, font);
#endif
}

#endif
    // wbUSE_SNIPPETS
