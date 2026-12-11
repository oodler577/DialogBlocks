/////////////////////////////////////////////////////////////////////////////
// Name:        importimagedlg.cpp
// Purpose:     Image import dialog
// Author:      Julian Smart
// Modified by:
// Created:     2002-09-20
// RCS-ID:      $Id: importimagedlg.cpp,v 1.11 2008/01/11 15:08:27 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/effects.h"
#include "wx/dir.h"
#include "wx/display.h"

#include "guide/pmutils.h"
#include "guide/pmcontain.h"
#include "guide/pmdocview.h"
#include "guide/pmprojman.h"
#include "guide/pmimage.h"
#include "guide/pmhtmldoc.h"
#include "guide/pmproject.h"
#include "guide/pmroot.h"
#include "filebrowser/browser.h"
#include "filebrowser/browseimage.h"
// #include "symbols.h"
// #include "htmleditor.h"

#include "wbutils.h"
#include "importimagedlg.h"

#if wxCHECK_VERSION(2,9,0)
#include "uiutils/uiutils.h"
#else
#include "wx/effects.h"
#endif

IMPLEMENT_DYNAMIC_CLASS(heImportImageDialog, wxDialog)

BEGIN_EVENT_TABLE(heImportImageDialog, wxDialog)
    EVT_BUTTON(wxID_OK, heImportImageDialog::OnOK)
    EVT_BUTTON(wxID_HELP, heImportImageDialog::OnHelp)

    EVT_BUTTON(heID_IMAGE_IMPORT_ADD, heImportImageDialog::OnAdd)
    EVT_BUTTON(heID_IMAGE_IMPORT_ADD_ALL, heImportImageDialog::OnAddAll)
    EVT_BUTTON(heID_IMAGE_IMPORT_REMOVE, heImportImageDialog::OnRemove)
    EVT_BUTTON(heID_IMAGE_IMPORT_REMOVE_ALL, heImportImageDialog::OnRemoveAll)

    EVT_UPDATE_UI(heID_IMAGE_IMPORT_ADD, heImportImageDialog::OnUpdateAdd)
    EVT_UPDATE_UI(heID_IMAGE_IMPORT_ADD_ALL, heImportImageDialog::OnUpdateAddAll)
    EVT_UPDATE_UI(heID_IMAGE_IMPORT_REMOVE, heImportImageDialog::OnUpdateRemove)
    EVT_UPDATE_UI(heID_IMAGE_IMPORT_REMOVE_ALL, heImportImageDialog::OnUpdateRemoveAll)
END_EVENT_TABLE()

/*
 * heImportImageDialog
 */

heImportImageDialog::heImportImageDialog()
{
    Init();
}

heImportImageDialog::heImportImageDialog(const wxString& defaultDir, pmProject* project,
        heImageBrowserStyle browserStyle,
        bool selectFileTab, const wxString& msg,
        wxWindow* parent, const wxString& title,
        const wxPoint& pos,
        const wxSize& size,
        long style)
{
    Init();

    Create(defaultDir, project, browserStyle, selectFileTab, msg,
        parent, title, pos, size, style);
}

bool heImportImageDialog::Create(const wxString& defaultDir, pmProject* project,
        heImageBrowserStyle browserStyle,
        bool selectFileTab, const wxString& msg,
        wxWindow* parent, const wxString& title,
        const wxPoint& pos,
        const wxSize& size,
        long style)
{
    m_project = project;
    m_browserStyle = browserStyle;
    m_message = msg;

    SetExtraStyle(wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);

    wxDialog::Create(parent, -1, title, pos, size, style);

    CreateControls(selectFileTab);

    if (!defaultDir.IsEmpty())
        m_fileBrowserWindow->SetDirSelection(defaultDir);

    wxSize sz(600, 550);

    if (wbHasSmallScreen())
    {
        wxSize displaySize = wxDisplay(wxDisplay::GetFromWindow(this)).GetClientArea().GetSize();
        sz = wxSize(500, 450);
        sz.x = wxMin(sz.x, displaySize.x);
        sz.y = wxMin(sz.y, displaySize.y);
    }

    SetSize(sz);
    //SetSizeHints( GetSize().x, GetSize().y, GetMaxWidth(), GetMaxHeight() );

    Centre(wxBOTH);

    return TRUE;
}

void heImportImageDialog::Init()
{
    m_createImageCopies = FALSE;
    m_fileBrowserWindow = NULL;
    m_imageBrowserWindow = NULL;
    m_notebook = NULL;
    m_project = NULL;
    m_browserStyle = heIMAGE_BROWSER_STYLE_MULTIPLE_IMPORT;
}

/// Create the controls.
void heImportImageDialog::CreateControls(bool selectFileTab)
{
    UIUtilities::SetStandardWindowVariant(this);

    long platformExtraSpace = 0;
    pmGetProjectManager().GetConfigValue(_T("General/ExtraButtonSpace"), platformExtraSpace);

#if 0
    int notebookWidth = 500;
    int notebookHeight = 375;
    if (m_browserStyle == heIMAGE_BROWSER_STYLE_MULTIPLE_IMPORT)
        notebookHeight = 280;
#else
    int notebookWidth = 300;
    int notebookHeight = 100;
#endif

    m_notebook = new wxNotebook(this, heID_IMAGE_IMPORT_NOTEBOOK, wxDefaultPosition, wxSize(notebookWidth, notebookHeight));

    m_fileBrowserWindow = new wxFileBrowserWindow(m_notebook, heID_IMAGE_IMPORT_BROWSER,
        wxPoint(0, 0), wxSize(300, 200), wxSP_3DSASH|wxSP_NO_XP_THEME, wxBR_SHOW_FILES | wxBR_SHOW_DIR_BROWSER | wxBR_MINI_PREVIEW | wxBR_NORMAL_PREVIEW,
        wxT("*.*"), 0);
#ifdef __WXMSW__
    m_fileBrowserWindow->GetDirCtrl()->ExpandPath(wxT("c:\\"));
#endif

    m_imageBrowserWindow = new heProjectImageBrowserWindow(m_project, m_browserStyle, m_notebook, -1, wxDefaultPosition, wxSize(450, 200));

    m_notebook->AddPage(m_fileBrowserWindow, _("Files"), selectFileTab);
    m_notebook->AddPage(m_imageBrowserWindow, _("Resources"), !selectFileTab);

    int sashPosition = 250;
    m_fileBrowserWindow->SetSashPosition(sashPosition);
    m_fileBrowserWindow->AddBrowserPlugin(new wxFileBrowserPluginImage);
    wxWindow* parent = this;

/// BEGIN GENERATED CODE
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    wxStaticText *item2 = new wxStaticText( parent, heID_IMAGE_IMPORT_MESSAGE, _("XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"), wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item2, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxWindow *item3 = parent->FindWindow( heID_IMAGE_IMPORT_NOTEBOOK );
    wxASSERT( item3 );
    item1->Add( item3, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    if (m_browserStyle == heIMAGE_BROWSER_STYLE_MULTIPLE_IMPORT)
    {
        wxBoxSizer *item4 = new wxBoxSizer( wxHORIZONTAL );
        
        wxBoxSizer *item5 = new wxBoxSizer( wxVERTICAL );
        
        wxStaticText *item6 = new wxStaticText( parent, wxID_STATIC, _("&Images to import:"), wxDefaultPosition, wxDefaultSize, 0 );
        item5->Add( item6, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );
        
        wxString *strs7 = (wxString*) NULL;
        wxListBox *item7 = new wxListBox( parent, heID_IMAGE_IMPORT_LISTBOX, wxDefaultPosition, wxSize(100,100), 0, strs7, wxLB_SINGLE|wxLB_HSCROLL|wxBORDER_SUNKEN );
        item5->Add( item7, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL|wxFIXED_MINSIZE, 5 );
        
        item4->Add( item5, 1, wxALIGN_CENTRE, 5 );
        
        wxBoxSizer *item8 = new wxBoxSizer( wxVERTICAL );
        
        wxButton *item9 = new wxButton( parent, heID_IMAGE_IMPORT_ADD, _("<< &Add"), wxDefaultPosition, wxDefaultSize, 0 );
        item8->Add( item9, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
        
        wxButton *item10 = new wxButton( parent, heID_IMAGE_IMPORT_ADD_ALL, _("<<< Add a&ll"), wxDefaultPosition, wxDefaultSize, 0 );
        item8->Add( item10, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
        
        wxButton *item11 = new wxButton( parent, heID_IMAGE_IMPORT_REMOVE, _("&Remove >>"), wxDefaultPosition, wxDefaultSize, 0 );
        item8->Add( item11, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
        
        wxButton *item12 = new wxButton( parent, heID_IMAGE_IMPORT_REMOVE_ALL, _("Remo&ve All >>>"), wxDefaultPosition, wxDefaultSize, 0 );
        item8->Add( item12, 0, wxALIGN_CENTRE|wxALL, 5 );
        
        item4->Add( item8, 0, wxALIGN_BOTTOM|wxALIGN_CENTER_HORIZONTAL, 5 );
        
        item1->Add( item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5 );
    }

    wxBoxSizer *item13 = new wxBoxSizer( wxHORIZONTAL );

    /// IMPORT MODE
    wxString modes[] = {
        _("Link to existing files"),
        _("Take copies") };

    wxChoice* modeChoice = new wxChoice(parent, heID_IMAGE_IMPORT_MODE, wxDefaultPosition, wxSize(150, -1), 2, modes);
    item13->Add( modeChoice, 0, wxALIGN_CENTRE|wxALL, 5 + platformExtraSpace );
    if (m_createImageCopies)
        modeChoice->SetSelection(1);
    else
        modeChoice->SetSelection(0);

#ifdef __WXMAC__
    wxButton *item16 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item16, 0, wxALIGN_CENTRE|wxALL, 5 /* + platformExtraSpace */);

    item13->Add( 0, 0, 1, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item15 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item15, 0, wxALIGN_CENTRE|wxALL, 5 /* + platformExtraSpace */);

    wxButton *item14 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item14, 0, wxALIGN_CENTRE|wxALL, 5 /* + platformExtraSpace */ );

#else
    item13->Add( 0, 0, 1, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item14 = new wxButton( parent, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item14, 0, wxALIGN_CENTRE|wxALL, 5 + platformExtraSpace );

    wxButton *item15 = new wxButton( parent, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item15, 0, wxALIGN_CENTRE|wxALL, 5 + platformExtraSpace);

    wxButton *item16 = new wxButton( parent, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item13->Add( item16, 0, wxALIGN_CENTRE|wxALL, 5 + platformExtraSpace);

    heAddContextHelpButton(parent, item13, wxALIGN_CENTRE|wxBOTTOM|wxTOP|wxRIGHT);
#endif

    item1->Add( item13, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5 );

    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
/// END GENERATED CODE

    wxStaticText* msgStatic = (wxStaticText*) FindWindow(heID_IMAGE_IMPORT_MESSAGE);
    msgStatic->SetLabel(m_message);

    FindWindow(wxID_OK)->SetHelpText(_("Confirms the choices you made in this dialog."));
    FindWindow(wxID_CANCEL)->SetHelpText(_("Cancels the operation."));
    FindWindow(wxID_HELP)->SetHelpText(_("Shows online help for this dialog."));
    FindWindow(heID_IMAGE_IMPORT_MODE)->SetHelpText(_("Choose whether to link to image(s) or create a copy."));

    /// Set help text
    if (m_browserStyle == heIMAGE_BROWSER_STYLE_MULTIPLE_IMPORT)
    {
        FindWindow(heID_IMAGE_IMPORT_ADD)->SetHelpText(_("Adds the selected image to the list."));
        FindWindow(heID_IMAGE_IMPORT_ADD_ALL)->SetHelpText(_("Adds all images in the selected folder to the list."));
        FindWindow(heID_IMAGE_IMPORT_REMOVE)->SetHelpText(_("Removes the selected image from the list."));
        FindWindow(heID_IMAGE_IMPORT_REMOVE_ALL)->SetHelpText(_("Removes all images from the list."));
        FindWindow(heID_IMAGE_IMPORT_LISTBOX)->SetHelpText(_("Shows all the images you have chosen."));
    }

    bool useTooltips = FALSE;
    pmGetProjectManager().GetConfigValue(_T("General/UseToolTips"), useTooltips);

    if (useTooltips)
    {
        FindWindow(wxID_OK)->SetToolTip(_("Confirms the choices you made in this dialog."));
        FindWindow(wxID_CANCEL)->SetToolTip(_("Cancels the operation."));
        FindWindow(wxID_HELP)->SetToolTip(_("Shows online help for this dialog."));
        FindWindow(heID_IMAGE_IMPORT_MODE)->SetToolTip(_("Choose whether to link to image(s) or create a copy."));
        
        if (m_browserStyle == heIMAGE_BROWSER_STYLE_MULTIPLE_IMPORT)
        {
            FindWindow(heID_IMAGE_IMPORT_ADD)->SetToolTip(_("Adds the selected image to the list."));
            FindWindow(heID_IMAGE_IMPORT_ADD_ALL)->SetToolTip(_("Adds all images in the selected folder to the list."));
            FindWindow(heID_IMAGE_IMPORT_REMOVE)->SetToolTip(_("Removes the selected image from the list."));
            FindWindow(heID_IMAGE_IMPORT_REMOVE_ALL)->SetToolTip(_("Removes all images from the list."));
            FindWindow(heID_IMAGE_IMPORT_LISTBOX)->SetToolTip(_("Shows all the images you have chosen."));
        }
    }

    this->SetAutoLayout( TRUE );
    this->SetSizer( item0 );
#if 0
    wxSize originalSize = wxSize(600, 500);

    item0->Fit( this );
    item0->SetSizeHints( this );

    wxSize wantedSize = wxSize(wxMax(originalSize.x, GetSize().x), wxMax(originalSize.y, GetSize().y));
    SetSize(wantedSize);
#endif
}

/// Get the filename selected in the file browser, if it's an image
wxString heImportImageDialog::GetSelectedImageFilename()
{
    wxString sel = m_fileBrowserWindow->GetSelection();
    if (sel.IsEmpty())
        return sel;

    int imageType = pmDetermineImageType(sel);
    if (imageType == -1)
        return wxEmptyString;
    else
        return sel;
}

wxString heImportImageDialog::GetSelectedImageFolder()
{
    wxString sel = m_fileBrowserWindow->GetSelection();
    if (!sel.IsEmpty())
    {
        if (wxDirExists(sel))
            return sel;

        sel = wxPathOnly(sel);
        if (wxDirExists(sel))
            return sel;
    }
    else
    {
        sel = m_fileBrowserWindow->GetDirSelection();
        if (sel.IsEmpty())
            return sel;

        if (wxDirExists(sel))
            return sel;
    }

    return wxEmptyString;
}

/// Set the current folder
void heImportImageDialog::SetDirSelection(const wxString& dir)
{
    if (m_fileBrowserWindow)
        m_fileBrowserWindow->SetDirSelection(dir);
}

/// Get single file selection, if any
wxString heImportImageDialog::GetSelection()
{
    wxASSERT_MSG (m_browserStyle == heIMAGE_BROWSER_STYLE_SINGLE_CHOICE, wxT("Wrong browser style"));

    if (m_browserStyle == heIMAGE_BROWSER_STYLE_SINGLE_CHOICE)
    {
        int sel = m_notebook->GetSelection();
        if (sel == 0)
        {
            wxString sel = GetSelectedImageFilename();
            return sel;
        }
        else
        {
            if (m_imageBrowserWindow->GetSelection() && m_imageBrowserWindow->GetSelection()->IsKindOf(CLASSINFO(pmImageNoteDocument)))
            {
                wxString filename = m_imageBrowserWindow->GetSelection()->GetFullPath();
                return filename;
            }
        }        
    }

    return wxEmptyString;
}

void heImportImageDialog::OnOK(wxCommandEvent& event)
{
    if (m_browserStyle == heIMAGE_BROWSER_STYLE_MULTIPLE_IMPORT)
    {
        wxListBox* listBox = (wxListBox*) FindWindow(heID_IMAGE_IMPORT_LISTBOX);
        if (listBox)
        {
            int i;
            for (i = 0; i < (int) listBox->GetCount(); i++)
                m_selection.Add(listBox->GetString(i));
        }
    }

    TransferDataFromWindow();
    EndModal(wxID_OK);
}

/// Create copies, or link?
bool heImportImageDialog::GetCreateImageCopies()
{
    wxChoice* choice = (wxChoice*) FindWindow(heID_IMAGE_IMPORT_MODE);
    if (choice)
    {
        int sel = choice->GetSelection();
        return (sel == 1);
    }
    else
        return TRUE;
}

/// Called when Help is pressed.
void heImportImageDialog::OnHelp(wxCommandEvent& event)
{
    wxString topic(wxTRANSLATE("Import images dialog"));

    pmGetProjectManager().OnHelp(topic, this);
}

/// Called when Add is pressed.
void heImportImageDialog::OnAdd(wxCommandEvent& event)
{
    wxListBox* listBox = (wxListBox*) FindWindow(heID_IMAGE_IMPORT_LISTBOX);
    if (!listBox)
        return;

    int sel = m_notebook->GetSelection();
    if (sel == 0)
    {
        wxString sel = GetSelectedImageFilename();
        if (!sel.IsEmpty() && listBox->FindString(sel) == -1)
        {
            listBox->Append(sel);
        }
    }
    else
    {
        if (m_imageBrowserWindow->GetSelection() && m_imageBrowserWindow->GetSelection()->IsKindOf(CLASSINFO(pmImageNoteDocument)))
        {
            wxString filename = m_imageBrowserWindow->GetSelection()->GetFullPath();
            if (!filename.IsEmpty() && listBox->FindString(filename) == -1)
            {
                listBox->Append(filename);
            }
        }
    }
}

/// Called when Add All is pressed.
void heImportImageDialog::OnAddAll(wxCommandEvent& event)
{
    wxListBox* listBox = (wxListBox*) FindWindow(heID_IMAGE_IMPORT_LISTBOX);
    if (!listBox)
        return;

    int sel = m_notebook->GetSelection();
    if (sel == 0)
    {
        wxString sel = GetSelectedImageFolder();
        if (!sel.IsEmpty())
        {
            wxDir dir(sel);
            if (dir.IsOpened())
            {
                wxString filename;
                bool cont = dir.GetFirst(& filename, wxT("*.*"), wxDIR_FILES);

                while (cont)
                {
                    wxString f(sel + wxFILE_SEP_PATH + filename);
                    int imageType = pmDetermineImageType(f);
                    if (imageType != -1 && listBox->FindString(f) == -1)
                        listBox->Append(f);

                    cont = dir.GetNext(& filename);
                }
            }
        }
    }
    else
    {
        if (m_imageBrowserWindow->GetSelection())
        {
            wxObjectList::compatibility_iterator node = m_imageBrowserWindow->GetSelection()->GetChildren().GetFirst();
            while (node)
            {
                pmImageNoteDocument* doc = wxDynamicCast(node->GetData(), pmImageNoteDocument);
                if (doc)
                {
                    if (listBox->FindString(doc->GetFullPath()) == -1)
                        listBox->Append(doc->GetFullPath());
                }

                node = node->GetNext();
            }
        }
    }
}

/// Called when Remove is pressed.
void heImportImageDialog::OnRemove(wxCommandEvent& event)
{
    wxListBox* listBox = (wxListBox*) FindWindow(heID_IMAGE_IMPORT_LISTBOX);
    if (!listBox)
        return;

    int sel = listBox->GetSelection() ;
    if (sel > -1)
    {
        listBox->Delete(sel);
    }
}

/// Called when Remove All is pressed.
void heImportImageDialog::OnRemoveAll(wxCommandEvent& event)
{
    wxListBox* listBox = (wxListBox*) FindWindow(heID_IMAGE_IMPORT_LISTBOX);
    if (!listBox)
        return;

    listBox->Clear();
}

/// Handles UI update for All.
void heImportImageDialog::OnUpdateAdd(wxUpdateUIEvent& event)
{
    int sel = m_notebook->GetSelection();
    if (sel == 0)
    {
        wxString sel = GetSelectedImageFilename();
        event.Enable(!sel.IsEmpty());
    }
    else
    {
        event.Enable(m_imageBrowserWindow->GetSelection() && m_imageBrowserWindow->GetSelection()->IsKindOf(CLASSINFO(pmImageNoteDocument)));
    }
}

/// Handles UI update for Add All.
void heImportImageDialog::OnUpdateAddAll(wxUpdateUIEvent& event)
{
    int sel = m_notebook->GetSelection();
    if (sel == 0)
    {
        wxString sel = GetSelectedImageFolder();

        event.Enable(!sel.IsEmpty());
    }
    else
    {
        bool canAddAll = (m_imageBrowserWindow->GetSelection() && m_imageBrowserWindow->GetSelection()->IsFolder());

        event.Enable(canAddAll);
    }
}

/// Handles UI update for Remove.
void heImportImageDialog::OnUpdateRemove(wxUpdateUIEvent& event)
{
    wxListBox* listBox = (wxListBox*) FindWindow(heID_IMAGE_IMPORT_LISTBOX);
    if (!listBox)
        return;

    event.Enable (listBox->GetSelection() > -1) ;
}

/// Handles UI update for Remove All.
void heImportImageDialog::OnUpdateRemoveAll(wxUpdateUIEvent& event)
{
    wxListBox* listBox = (wxListBox*) FindWindow(heID_IMAGE_IMPORT_LISTBOX);
    if (!listBox)
        return;

    event.Enable (listBox->GetCount() > 0) ;
}


/*!
 * heProjectImageBrowserWindow shows a tree control
 * and a preview, allowing the user to pick an
 * image from a loaded project.
 */
IMPLEMENT_DYNAMIC_CLASS(heProjectImageBrowserWindow, wxSplitterWindow)

BEGIN_EVENT_TABLE(heProjectImageBrowserWindow, wxSplitterWindow)
    EVT_TREE_SEL_CHANGED(-1, heProjectImageBrowserWindow::OnSelect)
END_EVENT_TABLE()

heProjectImageBrowserWindow::heProjectImageBrowserWindow(pmProject* project, heImageBrowserStyle browserStyle, wxWindow* parent, wxWindowID id,
        const wxPoint& pos,
        const wxSize& size,
        long style):
    wxSplitterWindow(parent, id, pos, size, style)
{
    m_treeCtrl = NULL;
    m_previewWindow = NULL;
    m_selection = NULL;
    m_project = project;
    m_browserStyle = browserStyle;

    CreateControls();
    FillTree();
}

/// Create the controls.
void heProjectImageBrowserWindow::CreateControls()
{
    long platformExtraSpace = 0;
    pmGetProjectManager().GetConfigValue(_T("General/ExtraButtonSpace"), platformExtraSpace);

    m_treeCtrl = new wxTreeCtrl(this, -1, wxDefaultPosition, wxDefaultSize, wxBORDER_SUNKEN|wxTR_HAS_BUTTONS|wxTR_LINES_AT_ROOT);
    m_treeCtrl->SetImageList(& pmGetProjectManager().GetImageList());

    m_previewWindow = new heImagePreviewWindow(this, -1, wxDefaultPosition, wxSize(100, 100), wxBORDER_NONE|wxFULL_REPAINT_ON_RESIZE);

    m_treeCtrl->SetHelpText(_("Select an image resource, which will be previewed in the right-hand window."));
    m_previewWindow->SetHelpText(_("Previews an image resource."));

    bool useTooltips = FALSE;
    pmGetProjectManager().GetConfigValue(_T("General/UseToolTips"), useTooltips);

    if (useTooltips)
    {
        m_treeCtrl->SetToolTip(_("Select an image resource, which will be previewed in the right-hand window."));
        m_previewWindow->SetToolTip(_("Previews an image resource."));
    }

    SplitVertically(m_treeCtrl, m_previewWindow, 200);
}
    
void heProjectImageBrowserWindow::OnSelect(wxTreeEvent& event)
{
    wxTreeItemId itemId = event.GetItem();
    if (itemId.IsOk())
    {
        heImageSelectorData* data = (heImageSelectorData*) m_treeCtrl->GetItemData(itemId);

        m_selection = data->GetDocument();
        
        if (data && data->GetDocument() && data->GetDocument()->IsKindOf(CLASSINFO(pmImageNoteDocument)))
        {
            wxString filename(data->GetDocument()->GetFullPath());
            if (wxFileExists(filename))
            {
                if (m_previewWindow->LoadFile(filename))
                    return;
            }
        }
    }
    m_previewWindow->ClearImage();
}

/// Fills the tree with image document items.
void heProjectImageBrowserWindow::FillTree()
{
    if (m_browserStyle == heIMAGE_BROWSER_STYLE_MULTIPLE_IMPORT)
    {
        wxTreeItemId rootId = m_treeCtrl->AddRoot(_("Projects"),
            pmGetProjectManager().FindIconIndex(wxT("toplevel")),
            pmGetProjectManager().FindIconIndex(wxT("toplevel")),
            new heImageSelectorData(NULL));

        wxObjectList::compatibility_iterator node = pmGetProjectManager().GetProjects().GetFirst();
        while (node)
        {
            pmProject* proj = wxDynamicCast(node->GetData(), pmProject);

            if (proj && proj != m_project)
            {               
                FillTree(rootId, proj->GetProjectRootNode());
            }

            node = node->GetNext();
        }
    }
    else
    {
        wxTreeItemId rootId;
        
        FillTree(rootId, m_project->GetProjectRootNode());
    }

    wxTreeItemId rootId = m_treeCtrl->GetRootItem();
    if (rootId.IsOk() && m_treeCtrl->GetChildrenCount(m_treeCtrl->GetRootItem()) > 0)
        m_treeCtrl->Expand(m_treeCtrl->GetRootItem());
}


/// Fills the tree with images in all loaded projects except the current one.
void heProjectImageBrowserWindow::FillTree(wxTreeItemId parentId, pmDocument* doc)
{
    if (!HasChildOfKind(doc, CLASSINFO(pmImageNoteDocument)))
        return;

    wxString name;
    if (doc->IsKindOf(CLASSINFO(pmProjectRootNode)))
        name = doc->GetProject()->GetProjectName();
    else
        name = doc->GetName();

    wxTreeItemId id;
    if (!parentId.IsOk())
    {
        id = m_treeCtrl->AddRoot(name,
            pmGetProjectManager().FindIconIndex(doc->GetIconName()),
            pmGetProjectManager().FindIconIndex(doc->GetIconName()),
            new heImageSelectorData(doc));
    }
    else
    {
        id = m_treeCtrl->AppendItem(parentId, name,
            pmGetProjectManager().FindIconIndex(doc->GetIconName()),
            pmGetProjectManager().FindIconIndex(doc->GetIconName()),
            new heImageSelectorData(doc));
    }

    parentId = id;

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        
        FillTree(parentId, child);
        node = node->GetNext();
    }
    
    if (doc->IsFolder() && (m_treeCtrl->GetChildrenCount(id) > 0))
        m_treeCtrl->Expand(id);
}

/// Returns TRUE if doc has at least one descendant document of the kind specified.
bool heProjectImageBrowserWindow::HasChildOfKind(pmDocument* doc, wxClassInfo* info)
{
    if (doc->IsKindOf(info))
        return TRUE;

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        
        if (HasChildOfKind(child, info))
            return TRUE;
        node = node->GetNext();
    }
    return FALSE;
}


/*!
 * heImagePreviewWindow shows a small preview of an image.
 */

IMPLEMENT_DYNAMIC_CLASS(heImagePreviewWindow, wxWindow)

BEGIN_EVENT_TABLE(heImagePreviewWindow, wxWindow)
    EVT_PAINT(heImagePreviewWindow::OnPaint)
END_EVENT_TABLE()

heImagePreviewWindow::heImagePreviewWindow(wxWindow* parent, wxWindowID id,
        const wxPoint& pos,
        const wxSize& size,
        long style):
    wxWindow(parent, id, pos, size, style)
{
    SetInitialSize(size);

    m_previewSize = wxSize(100, 100);

    if (parent->GetBackgroundColour().Ok())
        SetBackgroundColour(parent->GetBackgroundColour());
}

/// Load and display the given image file
bool heImagePreviewWindow::LoadFile(const wxString& filename)
{
    wxBusyCursor busy;

    int imageType = pmDetermineImageType(filename);
    if (imageType != -1)
    {
        m_previewBitmap = wxNullBitmap;
#ifdef __WXMSW__
        if (imageType == wxBITMAP_TYPE_ICO)
        {
            wxIcon icoBitmap;
            if (!icoBitmap.LoadFile(filename, (wxBitmapType) imageType /*, 16, 16 */))
                return FALSE;
            else
                m_previewBitmap = wxBitmap(icoBitmap);
           Refresh();
           return TRUE;
         }
        else
#endif
        if (m_previewBitmap.LoadFile(filename, (wxBitmapType) imageType))
        {
            // Scale if necessary
            wxRect rect(GetClientRect());

            // There are 2 pixels all the way around, to allow for a border.
            int pictureBorder = 2;
            
            // We have to calculate the actual space for the picture
            wxRect pictureRect(rect);
            pictureRect.x += pictureBorder;
            pictureRect.y += pictureBorder;
            pictureRect.width -= 2*pictureBorder;
            pictureRect.height -= 2*pictureBorder;

            int bitmapWidth = m_previewBitmap.GetWidth();
            int bitmapHeight = m_previewBitmap.GetHeight();
            
            double scaleFactor = 1.0;
            
            if (bitmapWidth > pictureRect.GetWidth() || bitmapHeight > pictureRect.GetHeight())
            {
                if (bitmapWidth > bitmapHeight)
                    scaleFactor = ((double)pictureRect.GetWidth())/((double)bitmapWidth);
                else
                    scaleFactor = ((double)pictureRect.GetHeight())/((double)bitmapHeight);
            }
            
            if (scaleFactor != 1.0)
            {
                wxImage image = m_previewBitmap.ConvertToImage();
                image.Rescale((int) (scaleFactor * bitmapWidth), (int) (scaleFactor * bitmapHeight));
                m_previewBitmap = wxBitmap(image);
            }

            Refresh();
            return TRUE;
        }
        else
            return FALSE;
    }
    return FALSE;
}

/// Clear image and refresh, if there was an image previously loaded.
void heImagePreviewWindow::ClearImage()
{
    if (m_previewBitmap.Ok())
    {
        m_previewBitmap = wxNullBitmap;
        Refresh();
    }
}

    
void heImagePreviewWindow::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);
    if (m_previewBitmap.Ok())
        RenderPreview(dc, m_previewBitmap);
}

void heImagePreviewWindow::RenderPreview(wxDC& dc, wxBitmap& bitmap)
{
    wxColour faceColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
    if (GetBackgroundColour().Ok())
        faceColour = GetBackgroundColour();

    wxPen pen(faceColour, 1, wxPENSTYLE_SOLID);
    wxBrush brush(faceColour, wxBRUSHSTYLE_SOLID);

    dc.SetLogicalFunction(wxCOPY);
    dc.SetBackground(brush);
    dc.SetPen(pen);
    dc.SetBrush(brush);
    dc.Clear();

    // There are 2 pixels all the way around, to allow for a border.
    int pictureBorder = 2;

    // We have to calculate the actual space for the picture
    wxRect pictureRect(GetClientRect());
    pictureRect.x += pictureBorder;
    pictureRect.y += pictureBorder;
    pictureRect.width -= 2*pictureBorder;
    pictureRect.height -= 2*pictureBorder;

    // Centre the image
    int x = wxMax(pictureRect.GetWidth() - bitmap.GetWidth(), 0) / 2 + pictureRect.x;
    int y = wxMax(pictureRect.GetHeight() - bitmap.GetHeight(), 0) / 2 + pictureRect.y;

    wxMemoryDC dcMem;
    dcMem.SelectObject(bitmap);
    dc.Blit(x, y, bitmap.GetWidth(), bitmap.GetHeight(), & dcMem, 0, 0, wxCOPY, true);
    dcMem.SelectObject(wxNullBitmap);

    wxRect borderRect(x-pictureBorder, y-pictureBorder, bitmap.GetWidth()+2*pictureBorder, bitmap.GetHeight()+2*pictureBorder);
    wxEffects effects;
    effects.DrawSunkenEdge(dc, borderRect);
}

