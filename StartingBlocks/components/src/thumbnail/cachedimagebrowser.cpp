/////////////////////////////////////////////////////////////////////////////
// Name:        cachedimagebrowser.cpp
// Purpose:     A dialog for browsing images, with cacheing
// Author:      Julian Smart
// Modified by:
// Created:     2006-05-11
// RCS-ID:      $$
// Copyright:   (c) Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/dir.h"
#include "wx/image.h"
#include "wx/splitter.h"
#include "wx/dirctrl.h"

#include "thumbnail/cachedimagebrowser.h"
#include "uiutils/uiutils.h"

#define wxBROWSER_TIMER_INTERVAL 10

#define wxBROWSER_FIRST_PHASE_IS_TIMED 0

// Use advanced thumbnail loading for JPEGs
#define wxBROWSER_ADVANCED_THUMBNAIL_LOADING 1

#if wxBROWSER_ADVANCED_THUMBNAIL_LOADING
#include "imageutils/imageutils.h"
#endif

/*!
 * wxCachedImageBrowserDialog type definition
 */

IMPLEMENT_CLASS( wxCachedImageBrowserDialog, wxDialog )

/*!
 * wxCachedImageBrowserDialog event table definition
 */

BEGIN_EVENT_TABLE( wxCachedImageBrowserDialog, wxDialog )
    // The correct control is actually the tree control, not the dir control.
    EVT_TREE_SEL_CHANGED( wxID_TREECTRL, wxCachedImageBrowserDialog::OnImageBrowserDirctrlSelChanged )

    EVT_THUMBNAIL_LEFT_CLICK(ID_IMAGE_BROWSER_BROWSER, wxCachedImageBrowserDialog::OnLeftClick)
    EVT_THUMBNAIL_LEFT_DCLICK(ID_IMAGE_BROWSER_BROWSER, wxCachedImageBrowserDialog::OnLeftDClick)

    EVT_TREE_SEL_CHANGED( ID_IMAGE_BROWSER_DIRCTRL, wxCachedImageBrowserDialog::OnImageBrowserDirctrlSelChanged )
    EVT_BUTTON(wxID_OK, wxCachedImageBrowserDialog::OnOK)
    EVT_BUTTON(wxID_CANCEL, wxCachedImageBrowserDialog::OnCancel)
    EVT_CLOSE(wxCachedImageBrowserDialog::OnCloseWindow)
    EVT_TIMER(-1, wxCachedImageBrowserDialog::OnTimer)
    EVT_BUTTON(ID_IMAGE_BROWSER_HOME, wxCachedImageBrowserDialog::OnGoHome)

    EVT_BUTTON(ID_IMAGE_BROWSER_BROWSE, wxCachedImageBrowserDialog::OnBrowse)
END_EVENT_TABLE()

#ifdef __WXMSW__
wxString wxCachedImageBrowserDialog::sm_treeForegroundColour;
#endif

/*!
 * wxCachedImageBrowserDialog constructors
 */

wxCachedImageBrowserDialog::wxCachedImageBrowserDialog( )
{
    Init();
}

wxCachedImageBrowserDialog::wxCachedImageBrowserDialog( wxImageCache* imageCache, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();

    Create(imageCache, parent, id, caption, pos, size, style);
}

wxCachedImageBrowserDialog::~wxCachedImageBrowserDialog()
{
    m_timer.Stop();
    if (m_imageCache)
        m_imageCache->UpdateCache();
}

/*!
 * wxCachedImageBrowserDialog creator
 */

bool wxCachedImageBrowserDialog::Create( wxImageCache* imageCache, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_imageCache = imageCache;

    wxSize sz = size;
    if (sz == wxDefaultSize)
        sz = HiDPI::Scale(wxSize(500, 400), parent);

    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, sz, style );

    UIUtilities::SetStandardWindowVariant(this);

    CreateControls();

    if (pos == wxDefaultPosition)
        Centre();

    // Make the splitter update its sizes now instead of in idle time
    // to reduce on-screen changes
    Layout();
    m_splitterWindow->UpdateSize();

    //wxRect rect = GetRect();

    SetSizeHints( HiDPI::Scale(400, this), HiDPI::Scale(300, this), -1, -1);

    if (!m_initialSelection.IsEmpty())
        SetSelection(m_initialSelection);
        
    return true;
}

bool wxCachedImageBrowserDialog::Create( wxImageBrowserSettings& settings, wxWindow* parent, wxWindowID id, const wxString& caption, long style)
{
    m_imageCache = settings.GetImageCache();
    if (!settings.GetImageDir().IsEmpty())
        m_initialSelection = settings.GetImageDir();

    wxSize sz = settings.GetImageBrowserRect().GetSize();
    if (sz == wxDefaultSize)
        sz = HiDPI::Scale(wxSize(500, 400), parent);
    wxPoint pos = settings.GetImageBrowserRect().GetPosition();

    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, sz, style );

    UIUtilities::SetStandardWindowVariant(this);

    CreateControls();

    if (pos == wxDefaultPosition)
        Centre();

    // Make the splitter update its sizes now instead of in idle time
    // to reduce on-screen changes
    Layout();
    m_splitterWindow->UpdateSize();

    SetSizeHints( HiDPI::Scale(400, this), HiDPI::Scale(300, this), -1, -1);

    if (!m_initialSelection.IsEmpty())
        SetSelection(m_initialSelection);
        
    return true;
}

wxSize wxCachedImageBrowserDialog::sm_thumbnailSize = wxDefaultSize;

void wxCachedImageBrowserDialog::Init()
{
    m_disableHandlers = false;
    m_selectionCount = -1;
    m_dirCtrl = NULL;
    m_splitterWindow = NULL;
    m_sashSize = HiDPI::Scale(180, NULL);
    m_infoCtrl = NULL;
    m_imageBrowser = NULL;
    m_imageCache = NULL;
    m_busy = false;
    m_filesPtr = -1;
    m_timer.SetOwner(this);
    m_currentPhase = wxCachedImageBrowserDialogNoPhase;
    m_useFastThumbnails = true;
}

/*!
 * Control creation for wxCachedImageBrowserDialog
 */

void wxCachedImageBrowserDialog::CreateControls()
{
#define EXTRA_STYLES wxTH_TEXT_LABEL|wxTH_IMAGE_LABEL|wxTH_EXTENSION_LABEL|wxTH_MULTIPLE_SELECT

    wxCachedImageBrowserDialog* item1 = this;

    wxSize splitterSize(HiDPI::Scale(wxSize(200, 100), this));
    wxSize dirSize(HiDPI::Scale(wxSize(50, 50), this));
    wxSize thumbnailCtrlSize(HiDPI::Scale(wxSize(50, 50), this));

    int scaledSpacing = HiDPI::Scale(5, this);

    wxBoxSizer* item2 = new wxBoxSizer(wxVERTICAL);
    item1->SetSizer(item2);
    item1->SetAutoLayout(TRUE);

    wxBoxSizer* item3 = new wxBoxSizer(wxVERTICAL);
    item2->Add(item3, 1, wxGROW|wxALL, scaledSpacing);


#ifdef __WXMSW__
    wxBorder controlBorderStyle = wxBORDER_THEME;
#elif defined(__WXMAC__)
    wxBorder controlBorderStyle = wxBORDER_SIMPLE;
#else
    wxBorder controlBorderStyle = wxBORDER_SUNKEN;
#endif

    //wxSplitterWindow* item4 = new wxSplitterWindow( item1, ID_IMAGE_BROWSER_SPLITTER, wxDefaultPosition, splitterSize, wxSP_3DBORDER|wxSP_3DSASH|wxNO_BORDER|wxCLIP_CHILDREN|wxSP_LIVE_UPDATE  );
    wxSplitterWindow* item4 = new wxSplitterWindow( item1, ID_IMAGE_BROWSER_SPLITTER, wxDefaultPosition, splitterSize, wxNO_BORDER|wxSP_LIVE_UPDATE  );
    m_splitterWindow = item4;

    wxGenericDirCtrl* item5 = new wxGenericDirCtrl( item4, ID_IMAGE_BROWSER_DIRCTRL, _T(""), wxDefaultPosition, dirSize, wxDIRCTRL_DIR_ONLY|controlBorderStyle, _T("All files (*.*)|*.*"), 0 );
    m_dirCtrl = item5;
    wxThumbnailCtrl* item6 = new wxThumbnailCtrl( item4, ID_IMAGE_BROWSER_BROWSER, wxDefaultPosition, thumbnailCtrlSize, controlBorderStyle|wxHSCROLL|wxVSCROLL|wxTH_TEXT_LABEL|wxTH_IMAGE_LABEL|wxTH_EXTENSION_LABEL|wxTH_MULTIPLE_SELECT );
    m_imageBrowser = item6;
    item4->SplitVertically(item5, item6, m_sashSize);
    item3->Add(item4, 1, wxGROW|wxALL, scaledSpacing);

    m_infoCtrl = new wxStaticText(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize, wxALIGN_RIGHT|wxST_NO_AUTORESIZE);

    item3->Add(m_infoCtrl, 0, wxGROW|wxALL, scaledSpacing);

    wxBoxSizer* item7 = new wxBoxSizer(wxHORIZONTAL);
    item3->Add(item7, 0, wxGROW, scaledSpacing);

    if (!m_homeFolderName.IsEmpty() && !m_homeFolderLocation.IsEmpty() && wxDirExists(m_homeFolderLocation))
    {
        wxString homeFolderLabel(wxString::Format(_("&Go to %s"), m_homeFolderName.c_str()));
        wxButton* homeFolderButton = new wxButton(this, ID_IMAGE_BROWSER_HOME, homeFolderLabel, wxDefaultPosition, wxDefaultSize);
        item7->Add(homeFolderButton, 0, wxALL, scaledSpacing);
    }

    // TODO: make optional
    wxButton* browseButton = new wxButton( item1, ID_IMAGE_BROWSER_BROWSE, _("&Browse"), wxDefaultPosition, wxDefaultSize, 0 );
    item7->Add(browseButton, 0, wxALIGN_CENTER_VERTICAL|wxALL, scaledSpacing);

    item7->Add(scaledSpacing, scaledSpacing, 1, wxALIGN_CENTER_VERTICAL|wxALL, scaledSpacing);

    wxButton* item9 = new wxButton( item1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    item9->SetDefault();
    item7->Add(item9, 0, wxALIGN_CENTER_VERTICAL|wxALL, scaledSpacing);
    wxButton* item11 = new wxButton( item1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    item7->Add(item11, 0, wxALIGN_CENTER_VERTICAL|wxALL, scaledSpacing);
#if 0
    wxButton* item10 = new wxButton( item1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item7->Add(item10, 0, wxALIGN_CENTER_VERTICAL|wxALL, scaledSpacing);
#endif

    // No, we don't want to do this, it's confusing and on Vista/Windows 7, we
    // show old-style folders.
    // 2011-05-11 Unfortunately, we have to show hidden directories or we can't
    // show the Backgrounds folder. So enabling it again.
    item5->ShowHidden(true);

    m_imageBrowser->SetVisualStyle(wxTHUMBNAIL_STYLE_MODERN);
    m_imageBrowser->SetSpacing(0);

    wxFont imageBrowserFont(m_imageBrowser->GetFont());
    imageBrowserFont.SetPointSize(imageBrowserFont.GetPointSize()-1);
    m_imageBrowser->SetFont(imageBrowserFont);

    if (sm_thumbnailSize != wxDefaultSize)
        // Scale from logical pixels, so our settings can remain constant despite monitor changes
        m_imageBrowser->SetThumbnailImageSize(HiDPI::Scale(sm_thumbnailSize, this));

#ifdef __WXMSW__
    bool isSet = false;
    if (!sm_treeForegroundColour.IsEmpty())
    {
        wxString colour(sm_treeForegroundColour);
        if (colour[0] != wxT('#'))
            colour = wxString(wxT("#")) + colour;
        wxColour col(colour);
        if (col.IsOk())
        {
            m_dirCtrl->GetTreeCtrl()->SetForegroundColour(col);
            isSet = true;
        }
    }
    if (!isSet)
    {
        wxColour col(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
        m_dirCtrl->GetTreeCtrl()->SetForegroundColour(col);
    }
#endif
}

void wxCachedImageBrowserDialog::StoreSettings(wxImageBrowserSettings& settings)
{
    settings.SetImageDir(GetDir());
    settings.SetImageBrowserRect(GetRect());
    settings.SetImageBrowserSashSize(GetSashSize());
}

/*!
 * Should we show tooltips?
 */

bool wxCachedImageBrowserDialog::ShowToolTips()
{
    return true;
}

/*!
 * wxEVT_COMMAND_TREE_SEL_CHANGED event handler for ID_IMAGE_BROWSER_DIRCTRL
 */

void wxCachedImageBrowserDialog::OnImageBrowserDirctrlSelChanged( wxTreeEvent& event )
{
    if (!m_dirCtrl || !m_imageBrowser || m_disableHandlers)
        return;

    wxDirItemData* data = NULL;
    wxTreeItemId id = event.GetItem();
    if (id)
    {
        data = (wxDirItemData*) m_dirCtrl->GetTreeCtrl()->GetItemData(id);
    }

    // Necessary since we get two selection notifications :-(
    if (data && data->m_path == m_currentFolder)
        return;

    if (GetBusy())
    {
        EndPopulating();
        //wxYield();
    }

    m_infoCtrl->SetLabel(wxEmptyString);
        
    m_selectionCount ++;

    if (m_selectionCount > 1)
    {
        m_selectionCount --;
        return;
    }

    if (data && data->m_isDir && !data->m_path.IsEmpty())
        ShowFolder(data->m_path);

    m_selectionCount --;
}

/// Shows the images in the given dir
void wxCachedImageBrowserDialog::ShowFolder(const wxString& path)
{
    if (path == m_currentFolder)
        return;

    if (GetBusy())
        EndPopulating();

    wxBusyCursor busy;

    if (m_imageCache && m_imageCache->IsEnabled())
    {
        m_imageCache->LoadFolderCache(path);
        m_imageCache->PurgeCache(m_imageBrowser->GetThumbnailImageSize());
    }

    m_imageBrowser->Clear();

    m_files.Empty();
    m_currentFolder = path;
    
    wxDir dir;
    if (dir.Open(path))
    {
        wxString filename;
        
        bool cont = dir.GetFirst(&filename, wxT("*.*"), wxDIR_FILES);
        while ( cont )
        {
            wxString file = path;
            if (file.Last() != wxFILE_SEP_PATH)
                file += wxFILE_SEP_PATH;
            file += filename;

            if (wxFileExists(file) && wxImageBlock::DetermineImageType(file) != -1)
            {
                m_files.Add(filename);
            }
            
            cont = dir.GetNext(&filename);
        }                
    }

    m_files.Sort();

    if (m_files.GetCount() > 0)
    {
        m_imageBrowser->Freeze();

        // Make a list of the first images that have cached images,
        // display them, then populate the rest.
        // DisplayCachedImages(m_files);

#if !wxBROWSER_FIRST_PHASE_IS_TIMED
        // Populate whole thing first
        size_t i;
        for (i = 0; i < m_files.GetCount(); i++)
        {
            wxString filename(m_files[i]);
            /* wxImageThumbnailItem* item = */ AddImage(filename, false /* don't cache */);
        }

        // Work out where we need to start loading images
        m_filesPtr = -1;
        for (i = 0; i < (size_t) m_imageBrowser->GetCount(); i++)
        {
            wxImageThumbnailItem* item = wxDynamicCast(m_imageBrowser->GetItem(i), wxImageThumbnailItem);
            if (item && !item->GetCachedBitmap().Ok())
            {
                m_filesPtr = i;
                break;
            }
        }
        m_files.Clear();
        m_currentPhase = wxCachedImageBrowserDialogPhase2;
#endif

        m_imageBrowser->Thaw();

        // Still have some uncached files to display?
#if wxBROWSER_FIRST_PHASE_IS_TIMED
        if (m_files.GetCount())
            StartPopulating();
#else
        if (m_filesPtr != -1)
            StartPopulating();
        else
            m_currentPhase = wxCachedImageBrowserDialogNoPhase;
#endif
    }
}

/// Display all cached images and remove from timer-displayed list
void wxCachedImageBrowserDialog::DisplayCachedImages(wxArrayString& files)
{
    wxArrayString tempList;

    size_t i;
    for (i = 0; i < files.GetCount(); i++)
    {
        wxString filename(files[i]);
        
        // Get the cached bitmap if any.
        wxImageCacheItem* cacheItem = m_imageCache ? m_imageCache->FindCacheItem(filename) : (wxImageCacheItem*) NULL;
        if (cacheItem)
            tempList.Add(filename);
        else
        {
            // Just do the first contiguous block of files
            break;
        }
    }

#if wxBROWSER_FIRST_PHASE_IS_TIMED
    if (tempList.GetCount() > 0)
        m_imageBrowser->Freeze();
#endif

    for (i = 0; i < tempList.GetCount(); i++)
    {
        wxString filename(tempList[i]);

        files.Remove(filename);
        
        wxString file = m_currentFolder;
        if (file.Last() != wxFILE_SEP_PATH)
            file += wxFILE_SEP_PATH;
        file += filename;
        
        wxImageThumbnailItem* item = new wxImageThumbnailItem(file);
        
        // Get the cached bitmap if any.
        wxImageCacheItem* cacheItem = m_imageCache ? m_imageCache->FindCacheItem(filename) : (wxImageCacheItem*) NULL;
        
        if (cacheItem)
        {
            wxImage image;
            cacheItem->m_imageBlock.Load(image);
            
            if (image.Ok())
            {
                wxBitmap bitmap = image;
                item->GetCachedBitmap() = bitmap;
            }
            m_imageBrowser->Append(item);
        }
    }

#if wxBROWSER_FIRST_PHASE_IS_TIMED
    if (tempList.GetCount() > 0)
        m_imageBrowser->Thaw();
#endif
}

/// Custom event handlers
void wxCachedImageBrowserDialog::OnLeftClick(wxThumbnailEvent& event)
{
    int index = event.GetIndex();
    wxImageThumbnailItem* item = wxDynamicCast(m_imageBrowser->GetItem(index), wxImageThumbnailItem);
    if (item && !item->GetCachedBitmap().Ok())
    {
        LoadImage(index, item);
    }

    if (item)
    {
        m_infoCtrl->SetLabel(item->GetFilename());
    }

    if (event.GetFlags() & wxTHUMBNAIL_ALT_DOWN)
    {
        m_imageBrowser->Tag(index, !m_imageBrowser->IsTagged(index));
    }
}

void wxCachedImageBrowserDialog::OnLeftDClick(wxThumbnailEvent& WXUNUSED(event))
{
    if (GetBusy())
        EndPopulating();

    EndModal(wxID_OK);
}

void wxCachedImageBrowserDialog::SetSelection(const wxString& filename)
{
    if (!m_imageBrowser)
    {
        m_initialSelection = filename;
        return;
    }
    
    m_selectionCount = 0;

    if (wxDirExists(filename))
    {
        //m_disableHandlers = true;
        m_dirCtrl->SetPath(filename);
        //m_disableHandlers = false;
        return;
    }
    
    wxString path = wxPathOnly(filename);
    wxString file = wxFileNameFromPath(filename);

    //m_disableHandlers = true;
    m_dirCtrl->SetPath(path);
    //m_disableHandlers = true;

    m_selectionCount = -1;

    int index = m_imageBrowser->FindItemForFilename(filename);
    if (index > -1)
    {
        m_imageBrowser->Select(index);
        m_imageBrowser->EnsureVisible(index);
        m_infoCtrl->SetLabel(filename);
    }
}

wxString wxCachedImageBrowserDialog::GetSelection() const
{
    int sel = m_imageBrowser->GetSelection();
    if (sel > -1)
    {
        wxThumbnailItem* item = m_imageBrowser->GetItem(sel);
        if (item)
        {
            return item->GetFilename();
        }
    }
    return wxEmptyString;
}

wxArrayString wxCachedImageBrowserDialog::GetSelections() const
{
    wxArrayString arr;
    wxArrayInt selections = m_imageBrowser->GetSelections();
    size_t i;
    for (i = 0; i < selections.GetCount(); i++)
    {
        wxThumbnailItem* item = m_imageBrowser->GetItem(selections[i]);
        if (item)
            arr.Add(item->GetFilename());
    }
    return arr;
}

/// Get the selected folder
wxString wxCachedImageBrowserDialog::GetDir() const
{
    wxString path = m_dirCtrl->GetPath();
    if (wxFileExists(path))
        path = wxPathOnly(path);
    return path;
}


void wxCachedImageBrowserDialog::OnOK(wxCommandEvent& event)
{
    if (GetBusy())
        EndPopulating();

    event.Skip();
}

void wxCachedImageBrowserDialog::OnCancel(wxCommandEvent& event)
{
    if (GetBusy())
        EndPopulating();

    event.Skip();
}

void wxCachedImageBrowserDialog::OnCloseWindow(wxCloseEvent& event)
{
    if (GetBusy())
        EndPopulating();

    event.Skip();
}

void wxCachedImageBrowserDialog::OnGoHome(wxCommandEvent& WXUNUSED(event))
{
    //ShowFolder(m_homeFolderLocation);
    if (m_currentFolder != m_homeFolderLocation)
        m_dirCtrl->SetPath(m_homeFolderLocation);
}

void wxCachedImageBrowserDialog::OnBrowse(wxCommandEvent& WXUNUSED(event))
{
    wxString path = GetSelection();

    wxString filter = _("Image Files|*.png;*.gif;*.jpeg;*.jpg;*.tif;*.tiff;*.bmp;*.xpm|All Files|*.*");
    wxFileDialog dialog(this,
        _("Browse for Image"),
        wxPathOnly(path),
        wxFileNameFromPath(path),
        filter,
        wxFD_OPEN);
    
    if (dialog.ShowModal() == wxID_OK)
    {
        path = dialog.GetPath();
        m_imageBrowser->ClearSelections();
        SetSelection(path);
    }
}

void wxCachedImageBrowserDialog::OnTimer(wxTimerEvent& event)
{
    if (event.GetId() != m_timer.GetId())
    {
        event.Skip();
        return;
    }

#if wxBROWSER_FIRST_PHASE_IS_TIMED
    if (m_currentPhase == wxCachedImageBrowserDialogPhase1)
    {
        if (m_filesPtr != -1 && m_filesPtr < (int) m_files.GetCount())
        {
            wxString filename(m_files[m_filesPtr]);
            AddImage(filename);
            
            m_filesPtr ++;
            
            if (m_filesPtr < (int) m_files.GetCount())
            {
            }
            else
            {
                m_filesPtr = 0;
                m_currentPhase = wxCachedImageBrowserDialogPhase2;
            }
            m_timer.Start(wxBROWSER_TIMER_INTERVAL /*, true */);
        }
    }
    else if (m_currentPhase == wxCachedImageBrowserDialogPhase2)
#endif
    {
        if (m_filesPtr != -1 && m_filesPtr < m_imageBrowser->GetCount())
        {
            wxImageThumbnailItem* item = wxDynamicCast(m_imageBrowser->GetItem(m_filesPtr), wxImageThumbnailItem);
            if (item)
            {
                if (!item->GetCachedBitmap().Ok())
                {
                    LoadImage(m_filesPtr, item);
                }
            }

            m_filesPtr ++;

            // m_timer.Start(wxBROWSER_TIMER_INTERVAL, true);
        }
        else
        {
            m_filesPtr = -1;
            m_currentPhase = wxCachedImageBrowserDialogNoPhase;
            EndPopulating();
        }
    }
}

/// Start timer and populate folder
void wxCachedImageBrowserDialog::StartPopulating()
{
    m_currentPhase = wxCachedImageBrowserDialogPhase1;
    m_busy = true;
    m_timer.Start(wxBROWSER_TIMER_INTERVAL /*, true */);
#if wxBROWSER_FIRST_PHASE_IS_TIMED
    m_filesPtr = 0;
#endif
}

/// Stop timer
void wxCachedImageBrowserDialog::EndPopulating()
{
    m_currentPhase = wxCachedImageBrowserDialogNoPhase;
    m_filesPtr = -1;
    m_files.Empty();
    m_busy = false;
    m_timer.Stop();
}

/// Add one image
wxImageThumbnailItem* wxCachedImageBrowserDialog::AddImage(const wxString& filename, bool loadCache)
{
    wxString file = m_currentFolder;
    if (file.Last() != wxFILE_SEP_PATH)
        file += wxFILE_SEP_PATH;
    file += filename;

    wxImageThumbnailItem* item = new wxImageThumbnailItem(file);
    
    // Get the cached bitmap if any.
    wxImageCacheItem* cacheItem = NULL;
    if (m_imageCache && m_imageCache->IsEnabled())
        cacheItem = m_imageCache->FindCacheItem(filename);

    //  If cached, load immediately, but don't display
    if (cacheItem && loadCache)
        LoadImage(m_imageBrowser->GetCount(), item, false);
    else
    {
        // Don't load the image otherwise, we'll do it later
    }

    m_imageBrowser->Append(item, false /* don't immediately load image */);

    // Don't do this or will scroll like mad.
    // m_imageBrowser->EnsureVisible(m_imageBrowser->GetCount()-1);
#if wxBROWSER_FIRST_PHASE_IS_TIMED
    m_imageBrowser->Update();
#endif

    return item;
}

/// Load an image
void wxCachedImageBrowserDialog::LoadImage(int n, wxImageThumbnailItem* item, bool refresh)
{
    wxString filename = wxFileNameFromPath(item->GetFilename());
    
    // Get the cached bitmap if any.
    wxImageCacheItem* cacheItem = NULL;
    if (m_imageCache && m_imageCache->IsEnabled())
        cacheItem = m_imageCache->FindCacheItem(filename);
    
    if (cacheItem)
    {
        wxImage image;

        cacheItem->m_imageBlock.Load(image);
        if (image.Ok())
        {
            wxBitmap bitmap = image;
            item->GetCachedBitmap() = bitmap;
        }
    }
    else
    {
        wxImage image;
        wxString filename(item->GetFilename());

        bool failed = false;

#if wxBROWSER_ADVANCED_THUMBNAIL_LOADING
        bool isJpeg = wxBITMAP_TYPE_JPEG == wxImageBlock::DetermineImageType(filename);

        if (isJpeg && GetUseFastThumbnails())
        {
            gaLoadJpegThumbnailImage(filename, m_imageBrowser->GetThumbnailImageSize(), image);
            if (image.Ok())
            {
                wxBitmap cachedBitmap = wxBitmap(image);
                item->GetCachedBitmap() = cachedBitmap;
            }
            else
            {
                failed = true;
                // Actually, this file may be loaded by later code so the error message could be a false positive.
                // wxLogError(wxString::Format(_("%s failed to load; it may be corrupt."), filename.c_str()));
            }
        }
#endif

        if (failed)
        {
            // If we already failed, we probably already gave an error.
            wxLogNull logNull;
            if (!image.Ok())
                item->Load(m_imageBrowser, false);
        }
        else
        {
            if (!image.Ok())
            {
                bool success = false;
                {
                    wxLogNull logNull;
                    success = item->Load(m_imageBrowser, false);
                }
                if (!success)
                    wxLogError(wxString::Format(_("%s failed to load; it may be corrupt."), filename.c_str()));
            }
        }

        if (item->GetCachedBitmap().Ok() && !image.Ok())
            image = wxImage(item->GetCachedBitmap().ConvertToImage());

        if (image.Ok() && m_imageCache && m_imageCache->IsEnabled())
            m_imageCache->AddCacheItem(image, filename, m_imageBrowser->GetThumbnailImageSize());
    }

    if (refresh && item->GetCachedBitmap().Ok())
    {
        wxRect rect;
        m_imageBrowser->GetItemRect(n, rect);
        m_imageBrowser->RefreshRect(rect);
        m_imageBrowser->Update();
    }
}

/// Set sash size
void wxCachedImageBrowserDialog::SetSashSize(int sashSize)
{
    m_sashSize = sashSize;
    if (m_splitterWindow)
        m_splitterWindow->SetSashPosition(sashSize);
}

int wxCachedImageBrowserDialog::GetSashSize() const
{
    if (m_splitterWindow)
        return m_splitterWindow->GetSashPosition();
    else
        return m_sashSize;
}

/*!
 * Class for saving/getting persistent image browser settings from app
 */

void wxImageBrowserSettings::Init()
{
    m_imageBrowserRect = wxRect(0, 0, HiDPI::Scale(500, NULL), HiDPI::Scale(400, NULL));
    m_imageBrowserDir = wxEmptyString;
    m_imageBrowserSashSize = HiDPI::Scale(180, NULL);
    m_imageCache = NULL;
    m_useImageBrowser = true;
}

/// Set/get image browser size and position
void wxImageBrowserSettings::SetImageBrowserRect(const wxRect& rect)
{
    m_imageBrowserRect = rect;
}

wxRect wxImageBrowserSettings::GetImageBrowserRect() const
{
    return m_imageBrowserRect;
}

/// Set/get directory for image browsing
void wxImageBrowserSettings::SetImageDir(const wxString& dir)
{
    m_imageBrowserDir = dir;
}

wxString wxImageBrowserSettings::GetImageDir() const
{
    return m_imageBrowserDir;
}

/// Set/get sash size for image browsing
void wxImageBrowserSettings::SetImageBrowserSashSize(int sashSize)
{
    m_imageBrowserSashSize = sashSize;
}

int wxImageBrowserSettings::GetImageBrowserSashSize() const
{
    return m_imageBrowserSashSize;
}

/// Set/get image cache
void wxImageBrowserSettings::SetImageCache(wxImageCache* imageCache)
{
    m_imageCache = imageCache;
}

void wxImageBrowserSettings::SetHomeFolder(const wxString& folder)
{
    m_homeFolder = folder;
}
