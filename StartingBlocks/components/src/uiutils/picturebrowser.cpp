/////////////////////////////////////////////////////////////////////////////
// Name:        picturebrowser.cpp
// Purpose:     Picture browser classes
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-16
// RCS-ID:      $Id: picturebrowser.cpp,v 1.4 2007/01/28 12:59:54 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/valgen.h"
#include "wx/spinctrl.h"
#include "wx/dir.h"
#include "wx/log.h"
#include "wx/dirdlg.h"
#include "wx/dcbuffer.h"
#include "wx/filename.h"
#include "wx/html/htmlwin.h"

#include "uiutils/picturebrowser.h"
#include "fileutils/fileutils.h"
#include "imageutils/imageblock.h"
#include "core/wxcompat.h"

// Convert a colour to a 6-digit hex string
static wxString ColourToHexString(const wxColour& col);

// Convert 6-digit hex string to a colour
//static wxColour HexStringToColour(const wxString& hex);


// Some 'new' statements can give internal compiler error in VC++ 6 otherwise
#ifdef new
#undef new
#endif

int wxPictureBrowser::sm_returnCode = 0;
bool wxPictureBrowser::sm_showingModal = FALSE;

BEGIN_EVENT_TABLE(wxPictureBrowser, wxFrame)
    EVT_BUTTON(wxID_CANCEL, wxPictureBrowser::OnCancel)
    EVT_BUTTON(cnID_PICTURE_BROWSER_PREVIOUS, wxPictureBrowser::OnPrevious)
    EVT_BUTTON(cnID_PICTURE_BROWSER_NEXT, wxPictureBrowser::OnNext)
    EVT_MENU(wxID_CANCEL, wxPictureBrowser::OnCancel)
    EVT_MENU(cnID_PICTURE_BROWSER_PREVIOUS, wxPictureBrowser::OnPrevious)
    EVT_MENU(cnID_PICTURE_BROWSER_NEXT, wxPictureBrowser::OnNext)
    EVT_MENU(cnID_PICTURE_BROWSER_CANCEL, wxPictureBrowser::OnCancelFullscreen)
    EVT_MENU(cnID_PICTURE_BROWSER_DIR, wxPictureBrowser::OnBrowseDir)
    EVT_MENU(cnID_PICTURE_BROWSER_GOTO_FIRST, wxPictureBrowser::OnShowFirst)
    EVT_MENU(cnID_PICTURE_BROWSER_GOTO_LAST, wxPictureBrowser::OnShowLast)
    EVT_MENU(cnID_PICTURE_BROWSER_FULLSCREEN, wxPictureBrowser::OnShowFullScreen)
    EVT_MENU(cnID_PICTURE_BROWSER_GOTO_FILE, wxPictureBrowser::OnGotoFile)
    EVT_MENU_RANGE(cnID_PICTURE_BROWSER_FILE_MENU_FIRST, cnID_PICTURE_BROWSER_FILE_MENU_FIRST+400, wxPictureBrowser::OnDoGotoFile)
    EVT_BUTTON(cnID_PICTURE_BROWSER_MORE, wxPictureBrowser::OnMore)
    EVT_UPDATE_UI(cnID_PICTURE_BROWSER_PREVIOUS, wxPictureBrowser::OnUpdatePrevious)
    EVT_UPDATE_UI(cnID_PICTURE_BROWSER_NEXT, wxPictureBrowser::OnUpdateNext)

    EVT_SIZE(wxPictureBrowser::OnSize)
    EVT_CLOSE(wxPictureBrowser::OnCloseWindow)
    EVT_IDLE(wxPictureBrowser::OnIdle)
END_EVENT_TABLE()

wxPictureBrowser::wxPictureBrowser(wxWindow *parent, wxWindowID id, const wxString &title,
        const wxPoint& pos,
        const wxSize& size,
        long style, long browserStyle)
{
    m_descriptionWindow = NULL;
    m_pictureWindow = NULL;
    m_currentImageIndex = 0;
    m_fileChoiceMenu = NULL;
    m_browserStyle = browserStyle;

    size_t i;
    for (i = 0; i < 3; i++)
    {
        m_imageCache[i] = NULL;
    }
    m_imageCacheIndex = -1;

    SetExtraStyle(wxDIALOG_EX_CONTEXTHELP);

    Create( parent, id, title, pos, size, style|wxCLIP_CHILDREN );

    SetBackgroundColour(*wxBLACK);
    wxFrame* topFrame = wxDynamicCast(wxTheApp->GetTopWindow(), wxFrame);
    if (topFrame)
        SetIcon(topFrame->GetIcon());

    CreateControls();

    ShowBlank();

    //CenterOnScreen(wxBOTH);
}

wxPictureBrowser::~wxPictureBrowser()
{
    m_menu->SetEventHandler(m_menu);
    m_fullScreenMenu->SetEventHandler(m_fullScreenMenu);
    delete m_menu;
    delete m_fullScreenMenu;
    delete m_fileChoiceMenu;
    ClearImages();
}

/// Call to initialise, load first, and show
bool wxPictureBrowser::Initialise()
{
    ClearImages();
    InitialiseImages();

    bool success = ShowFirstFile();
    Show(TRUE);

    return success;
}

/// Called by Initialise to enumerate images or similar setup
bool wxPictureBrowser::InitialiseImages()
{
    m_imageFiles.Empty();

    EnumerateFilenames(m_imageFiles);

    return true;
}

void wxPictureBrowser::ClearImages(bool showBlank)
{
    if (showBlank)
        ShowBlank();
    size_t i;
    for (i = 0; i < 3; i++)
    {
        delete m_imageCache[i] ;
        m_imageCache[i] = NULL;
    }
}

void wxPictureBrowser::CreateControls()
{
    wxPictureBrowser* parent = this;
    bool call_fit = FALSE;

    //wxSize screenSize = wxGetDisplaySize();
    wxSize browserSize = wxSize(10, 10);
#if 0
    wxSize browserSize = screenSize - wxSize(200, 200);

    if (browserSize.x > 1200)
    {
        browserSize = wxSize(1000, 800);
    }
#endif

    m_pictureWindow = new wxPictureBrowserWindow(this, cnID_PICTURE_BROWSER_IMAGE,
        wxDefaultPosition, browserSize, wxNO_BORDER|wxFULL_REPAINT_ON_RESIZE);
    if (GetBrowserStyle() & wxPICTURE_BROWSER_DESCRIPTION)
    {
        m_descriptionWindow = new wxHtmlWindow(this, cnID_PICTURE_BROWSER_HTML,
            wxDefaultPosition, wxSize(browserSize.x, 80), wxNO_BORDER);

#if wxCHECK_VERSION(2,5,3) && defined(__WXGTK20__)
        int fontSize = 11;

        m_descriptionWindow->SetStandardFonts(fontSize);
#endif
    }

    wxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxWindow *item1 = parent->FindWindow( cnID_PICTURE_BROWSER_IMAGE );
    wxASSERT( item1 );
    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxTOP, 5 );

    wxWindow *item2 = parent->FindWindow( cnID_PICTURE_BROWSER_HTML );
    if (item2)
        item0->Add( item2, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT, 5 );

    wxSizer *item3 = new wxBoxSizer( wxHORIZONTAL );

#if 0
    wxButton *item4 = new wxButton( parent, cnID_PICTURE_BROWSER_PUZZLE, _("Create Puzzle"), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( item4, 0, wxALIGN_CENTRE|wxALL, 5 );
#endif

    wxButton *item5 = new wxButton( parent, cnID_PICTURE_BROWSER_MORE, _("More..."), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( item5, 0, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item6 = new wxButton( parent, cnID_PICTURE_BROWSER_PREVIOUS, _("<<"), wxDefaultPosition, wxSize(40,-1), 0 );
    item3->Add( item6, 0, wxALIGN_CENTRE|wxLEFT|wxTOP|wxBOTTOM, 5 );

    wxButton *item7 = new wxButton( parent, cnID_PICTURE_BROWSER_NEXT, _(">>"), wxDefaultPosition, wxSize(40,-1), 0 );
    item3->Add( item7, 0, wxALIGN_CENTRE|wxRIGHT|wxTOP|wxBOTTOM, 5 );

    wxButton *item8 = new wxButton( parent, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( item8, 0, wxALIGN_CENTRE|wxALL, 5 );

    wxButton *item9 = new wxButton( parent, wxID_HELP, _("Help"), wxDefaultPosition, wxDefaultSize, 0 );
    item3->Add( item9, 0, wxALIGN_CENTRE|wxALL, 5 );

    item0->Add( item3, 0, wxALIGN_CENTRE|wxALL, 5 );

    parent->SetAutoLayout( TRUE );
    parent->SetSizer( item0 );
    parent->Layout();
    if (call_fit)
    {
        item0->Fit( parent );
        item0->SetSizeHints( parent );
    }

    // Set button colour
#if 0 // ndef __WXMAC__
    wxColour buttonColour(93, 77, 116);
    wxColour buttonForeground(255, 255, 255);
    size_t i;
    for (i = 0; i < (size_t) GetChildren().GetCount(); i++)
    {
        wxWindow* child = (wxWindow*) GetChildren().Item(i)->GetData();
        if (child->IsKindOf(CLASSINFO(wxButton)))
        {
            child->SetBackgroundColour(buttonColour);
            child->SetForegroundColour(buttonForeground);
        }
    }
#endif


    // Add help text
    FindWindow( cnID_PICTURE_BROWSER_PREVIOUS )->SetHelpText(_("Shows the previous image."));
    FindWindow( cnID_PICTURE_BROWSER_NEXT )->SetHelpText(_("Shows the next image."));
//    FindWindow( cnID_PICTURE_BROWSER_PUZZLE )->SetHelpText(_("Creates a puzzle from this image."));
    FindWindow( cnID_PICTURE_BROWSER_MORE )->SetHelpText(_("Shows a menu of further commands."));
    FindWindow( wxID_CANCEL )->SetHelpText(_("Closes the picture browser."));
    FindWindow( wxID_HELP )->SetHelpText(_("Shows the online help for this dialog."));
    if (UsingTooltips())
    {
        FindWindow( cnID_PICTURE_BROWSER_PREVIOUS )->SetToolTip(_("Shows the previous image."));
        FindWindow( cnID_PICTURE_BROWSER_NEXT )->SetToolTip(_("Shows the next image."));
//        FindWindow( cnID_PICTURE_BROWSER_PUZZLE )->SetToolTip(_("Creates a puzzle from this image."));
        FindWindow( cnID_PICTURE_BROWSER_MORE )->SetToolTip(_("Shows a menu of further commands."));
        FindWindow( wxID_CANCEL )->SetToolTip(_("Closes the picture browser."));
        FindWindow( wxID_HELP )->SetToolTip(_("Shows the online help for this dialog."));
    }

    // Menu for 'More...' button
    m_menu = new wxMenu;
    if (m_browserStyle & wxPICTURE_BROWSER_BROWSE_FOLDER)
    {
        m_menu->Append(cnID_PICTURE_BROWSER_DIR, _("&Browse for Folder..."));
        m_menu->AppendSeparator();
    }

    m_menu->Append(cnID_PICTURE_BROWSER_GOTO_FIRST, _("Go To &First"));
    m_menu->Append(cnID_PICTURE_BROWSER_GOTO_LAST, _("Go To &Last"));
    if (m_browserStyle & wxPICTURE_BROWSER_GOTO_FILE)
    {
        m_menu->Append(wxPICTURE_BROWSER_GOTO_FILE, _("&Go To File..."));
    }
#if !defined(__WXMAC__)
    m_menu->AppendSeparator();
    m_menu->Append(cnID_PICTURE_BROWSER_FULLSCREEN, _("Show F&ull Screen"));
#endif
    m_menu->SetEventHandler(this);

    // Menu for right-clicking image window in full-screen mode
    m_fullScreenMenu = new wxMenu;
    if (m_browserStyle & wxPICTURE_BROWSER_BROWSE_FOLDER)
    {
        m_fullScreenMenu->Append(cnID_PICTURE_BROWSER_DIR, _("&Browse for Folder..."));
        m_fullScreenMenu->AppendSeparator();
    }
    m_fullScreenMenu->Append(cnID_PICTURE_BROWSER_PREVIOUS, _("Go To &Previous"));
    m_fullScreenMenu->Append(cnID_PICTURE_BROWSER_NEXT, _("Go To &Next"));
    m_fullScreenMenu->Append(cnID_PICTURE_BROWSER_GOTO_FIRST, _("Go To &First"));
    m_fullScreenMenu->Append(cnID_PICTURE_BROWSER_GOTO_LAST, _("Go To &Last"));
    if (m_browserStyle & wxPICTURE_BROWSER_GOTO_FILE)
    {
        m_fullScreenMenu->Append(cnID_PICTURE_BROWSER_GOTO_FILE, _("&Go To File..."));
    }
    m_fullScreenMenu->AppendSeparator();
//  m_fullScreenMenu->Append(cnID_PICTURE_BROWSER_PUZZLE, _("Create &Puzzle"));
    m_fullScreenMenu->Append(cnID_PICTURE_BROWSER_CANCEL, _("Quit F&ull Screen"));
    m_fullScreenMenu->Append(wxID_CANCEL, _("&Quit Picture Browser"));
    m_fullScreenMenu->AppendSeparator();
    m_fullScreenMenu->Append(wxID_HELP, _("&Help"));
    m_fullScreenMenu->SetEventHandler(this);

    // Accelerators
    wxAcceleratorEntry entries[7];
    entries[0].Set(wxACCEL_NORMAL, WXK_LEFT, cnID_PICTURE_BROWSER_PREVIOUS);
    entries[1].Set(wxACCEL_NORMAL, WXK_RIGHT, cnID_PICTURE_BROWSER_NEXT);
    entries[2].Set(wxACCEL_NORMAL, WXK_SPACE, cnID_PICTURE_BROWSER_NEXT);
    entries[3].Set(wxACCEL_NORMAL, WXK_ESCAPE, cnID_PICTURE_BROWSER_CANCEL);
    entries[4].Set(wxACCEL_NORMAL, WXK_HOME, cnID_PICTURE_BROWSER_GOTO_FIRST);
    entries[5].Set(wxACCEL_NORMAL, WXK_END, cnID_PICTURE_BROWSER_GOTO_LAST);
    entries[6].Set(wxACCEL_NORMAL, WXK_ESCAPE, wxID_CANCEL);
    wxAcceleratorTable accel(7, entries);
    SetAcceleratorTable(accel);
}

int wxPictureBrowser::ShowModal()
{
    if (sm_showingModal)
        return 0;
#if 0
    if (wxTheApp->GetTopWindow())
        wxTheApp->GetTopWindow()->Enable(FALSE);
#endif
    Show(TRUE);

    wxWindowDisabler disabler(this);

    //Raise();
    sm_showingModal = TRUE;
    while (sm_showingModal)
    {
        while ( !wxTheApp->Pending() && wxTheApp->ProcessIdle() )
            ;

        wxTheApp->Dispatch();
    }
    Show(FALSE);
    if (IsFullScreen())
        ShowFullScreen(FALSE);

    //if (wxTheApp->GetTopWindow())
    //    wxTheApp->GetTopWindow()->Enable(TRUE);

    SaveWindowSize(GetRect());

    return sm_returnCode;
}

void wxPictureBrowser::HideModal(int retCode)
{
    sm_showingModal = FALSE;
    sm_returnCode = retCode;
}

void wxPictureBrowser::DoShowFullScreen(bool show, long flags)
{
    if (show && IsFullScreen())
        return;

    if (!show && !IsFullScreen())
        return;

    size_t i;
    for (i = 0; i < (size_t) GetChildren().GetCount(); i++)
    {
        wxWindow* child = (wxWindow*) GetChildren().Item(i)->GetData();
        if (child->IsKindOf(CLASSINFO(wxButton)))
        {
            child->Show(!show);
        }
    }
    if (m_descriptionWindow)
        m_descriptionWindow->Show(!show);

    ShowFullScreen(show, flags);
    m_pictureWindow->SetFocus();
}

void wxPictureBrowser::ShowBlank()
{
    if (m_descriptionWindow)
    {
        wxColour fg = * wxWHITE;
        wxColour bg = GetBackgroundColour();

        wxString backgroundColour = wxString(wxT("#")) + ColourToHexString(fg);
        wxString textColour = wxString(wxT("#")) + ColourToHexString(bg);

        wxString blankPage(wxT("<HTML><BODY BGCOLOR=\"$BACKGROUND-COLOUR$\" TEXT=\"$TEXT-COLOUR$\">\n</BODY></HTML>"));

        blankPage.Replace(wxT("$BACKGROUND-COLOUR$"), backgroundColour);
        blankPage.Replace(wxT("$TEXT-COLOUR$"), textColour);

        m_descriptionWindow->SetPage(blankPage);
        m_descriptionWindow->Update();
    }
    if (m_pictureWindow)
    {
        m_pictureWindow->Clear();
        m_pictureWindow->Refresh();
        m_pictureWindow->Update();
    }
}

void wxPictureBrowser::ScaleImage(wxImage& image)
{
    wxSize sz = m_pictureWindow->GetSize();

    double scaleFactor = 1.0;

    double scaleX = ((double)sz.x)/((double)image.GetWidth());
    double scaleY = ((double)sz.y)/((double)image.GetHeight());

    // Choose the smallest scale in order to fit the image on the window
    scaleFactor = ((scaleX < scaleY) ? scaleX : scaleY);

#if 1
    if (scaleFactor > 1.0)
        scaleFactor = 1.0;
#endif
    if (scaleFactor != 1.0)
    {
        image.Rescale((int) (scaleFactor * image.GetWidth()), (int) (scaleFactor * image.GetHeight()), wxIMAGE_QUALITY_HIGH);
    }
}

bool wxPictureBrowser::FindFiles(const wxString& dir, const wxArrayString& wildcards)
{
    m_path = dir;
    m_currentImageIndex = 0;

    if (!wxDirExists(dir))
        return FALSE;

    wxLogNull log;
    wxDir d;

    if (!d.Open(dir))
    {
        return FALSE;
    }

    wxArrayString arr(wildcards);
    if (wildcards.GetCount() == 0)
        arr.Add(wxT("*.*"));

    m_imageFiles.Clear();

    // Keep a list of names to avoid duplicates
    wxArrayString names;

    wxBusyCursor busy;
    size_t i;
    for (i = 0; i < wildcards.GetCount(); i++)
    {
        wxString filename;
        bool success = d.GetFirst(& filename, wildcards[i], wxDIR_FILES);
        while (success)
        {
            wxString f = dir + wxString(wxFILE_SEP_PATH) + filename;

            wxString f2(filename);
            FileUtilities::StripExtension(f2);

            if (names.Index(f2) == wxNOT_FOUND)
            {
                m_imageFiles.Add(f);
                names.Add(f2);
            }

            success = d.GetNext(& filename);
        }
    }

    return TRUE;
}

bool wxPictureBrowser::ShowFile(int i, int previousIndex)
{
    if (i == previousIndex)
        return FALSE;

    if (i < 0 || (i >= GetImageCount()))
        return FALSE;

    wxBusyCursor wait;

    // Move items in cache
    if (i == (previousIndex + 1))
    {
        // The current index has moved to the right,
        // so the cache items shift to the left.
        delete m_imageCache[0];
        m_imageCache[0] = m_imageCache[1];
        m_imageCache[1] = m_imageCache[2];
        m_imageCache[2] = NULL;
    }
    else if (i == (previousIndex - 1))
    {
        // The current index has moved to the left,
        // so the cache items shift to the right.
        delete m_imageCache[2];
        m_imageCache[2] = m_imageCache[1];
        m_imageCache[1] = m_imageCache[0];
        m_imageCache[0] = NULL;
    }
    else
    {
        // Clear the cache
        size_t j;
        for (j = 0; j < 3; j++)
        {
            delete m_imageCache[j];
            m_imageCache[j] = NULL;
        }
    }

    if (!m_imageCache[1])
        m_imageCache[1] = new wxPictureBrowserCacheItem;

    if (!m_imageCache[1]->m_image)
        m_imageCache[1]->m_image = new wxImage;

    bool success = TRUE;
    if (!m_imageCache[1]->m_image->Ok())
    {
        success = LoadImage(i, *(m_imageCache[1]));
        m_imageCache[1]->m_badImage = !success;
    }

    if (success)
    {
//        ScaleImage(* (m_imageCache[1]->m_image));

        ShowItem(* (m_imageCache[1]));
    }

    return success;
}

void wxPictureBrowser::ShowItem(wxPictureBrowserCacheItem& item)
{
    if (!item.m_badImage && item.m_image && item.m_image->Ok())
    {
        m_pictureWindow->SetBitmap(*(item.m_image));
        m_pictureWindow->Refresh(FALSE);
        m_pictureWindow->Update();
//        ::UpdateWindow((HWND) m_pictureWindow->GetHWND());

        // TODO: update description virtual function
#if 0
        wxColour fg = * wxWHITE;
        wxColour bg = GetBackgroundColour();

        wxString str(wxGetApp().GenerateHTMLDescription(item.m_name, item.m_description, item.m_author,
            & bg, & fg));
        m_descriptionWindow->SetPage(str);
        m_descriptionWindow->Update();
//        ::UpdateWindow((HWND) m_descriptionWindow->GetHWND());
#endif
    }
}

// Preload previous and next images into the cache

void wxPictureBrowser::OnIdle(wxIdleEvent& event)
{
    if (m_currentImageIndex == -1)
        return;

    if (GetImageCount() == 0)
        return;

    // First deal with the case that the current image isn't being displayed:
    // possibly because of a resize, which has cleared the cache
    if (m_currentImageIndex > -1 && (!m_imageCache[1] || !m_imageCache[1]->m_image->Ok()))
    {
        wxBusyCursor wait;

        if (!m_imageCache[1])
            m_imageCache[1] = new wxPictureBrowserCacheItem;

        // Don't keep trying if we know we have a bad image
        if (!m_imageCache[1]->m_badImage)
        {
            m_imageCache[1]->m_badImage = !LoadImage(m_currentImageIndex, * (m_imageCache[1]));

            if (!m_imageCache[1]->m_badImage)
            {
                // Show the image immediately
                ShowItem(*(m_imageCache[1])) ;
            }
        }
    }

    if (m_currentImageIndex > 0 && (!m_imageCache[0] || !m_imageCache[0]->m_image->Ok()))
    {
        //wxBusyCursor wait;

        if (!m_imageCache[0])
            m_imageCache[0] = new wxPictureBrowserCacheItem;

        // Don't keep trying if we know we have a bad image
        if (!m_imageCache[0]->m_badImage)
        {
            m_imageCache[0]->m_badImage = !LoadImage(m_currentImageIndex-1, * (m_imageCache[0]));
        }
    }
    if ((m_currentImageIndex < (GetImageCount() - 1)) && (!m_imageCache[2] || !m_imageCache[2]->m_image->Ok()))
    {
        //wxBusyCursor wait;

        if (!m_imageCache[2])
            m_imageCache[2] = new wxPictureBrowserCacheItem;

        // Don't keep trying if we know we have a bad image
        if (!m_imageCache[2]->m_badImage)
        {
            m_imageCache[2]->m_badImage = !LoadImage(m_currentImageIndex+1, * (m_imageCache[2]));
        }
    }
}

void wxPictureBrowser::OnSize(wxSizeEvent& event)
{
    //wxFrame::OnSize(event);

    ClearImages(FALSE);

    if (IsFullScreen())
    {
        // Do the picture window resize here and don't
        // do the normal layout
        m_pictureWindow->SetSize(GetRect());
    }
    else
      event.Skip();
}

bool wxPictureBrowser::LoadImage(int i, wxPictureBrowserCacheItem& cache)
{
    wxString filename(m_imageFiles[i]);
    cache.m_filename = filename;

    wxString name;
    wxString description;
    wxString author;

    wxString path, fname, ext;
    wxFileName::SplitPath(filename, & path, & fname, & ext);

    name = fname;

    cache.m_name = name;
    cache.m_author = author;
    cache.m_description = description;

    bool success = TRUE;

    int imageType = wxImageBlock::DetermineImageType(filename);
    if (imageType == -1)
        success = FALSE;

    if (success)
    {
        /// Override this to do any pre-loading (e.g. making sure the filename is valid)
        if (!PreLoad(filename))
            success = FALSE;
        else
        {
            if (!wxFileExists(filename))
                return FALSE;

            if (!cache.m_image->LoadFile(filename, (wxBitmapType) imageType))
            {
                success = FALSE;
            }
            else
            {
                if (cache.m_image->GetWidth() == 0 || cache.m_image->GetHeight() == 0)
                    cache.m_badImage = TRUE;
                else
                    ScaleImage(*(cache.m_image));
            }
        }
    }

    return success;
}

bool wxPictureBrowser::ShowFirstFile()
{
    m_currentImageIndex = 0;
    return ShowFile(0, -1);
}

void wxPictureBrowser::OnPrevious(wxCommandEvent& event)
{
    int previousIndex = m_currentImageIndex;
    if (m_currentImageIndex == 0)
        m_currentImageIndex = (GetImageCount() - 1) ;
    else
        m_currentImageIndex --;

    ShowFile(m_currentImageIndex, previousIndex);
}

void wxPictureBrowser::OnNext(wxCommandEvent& event)
{
    int previousIndex = m_currentImageIndex;

    // Wrap around at the end. Will only apply to keyboard shortcuts
    // since the 'Next' button will be disabled at the end
    if (m_currentImageIndex == (GetImageCount() - 1))
        m_currentImageIndex = 0;
    else
        m_currentImageIndex ++;

    ShowFile(m_currentImageIndex, previousIndex);
}

void wxPictureBrowser::OnShowFirst(wxCommandEvent& event)
{
    int previousIndex = m_currentImageIndex;
    m_currentImageIndex = 0;

    ShowFile(m_currentImageIndex, previousIndex);
}

void wxPictureBrowser::OnShowLast(wxCommandEvent& event)
{
    int previousIndex = m_currentImageIndex;
    m_currentImageIndex = GetImageCount() - 1;;

    ShowFile(m_currentImageIndex, previousIndex);
}

void wxPictureBrowser::OnGotoFile(wxCommandEvent& event)
{
    delete m_fileChoiceMenu;
    m_fileChoiceMenu = NULL;

    if (GetImageCount() > 0)
    {
        m_fileChoiceMenu = new wxMenu;
        int i;
        for (i = 0; i < GetImageCount(); i++)
        {
            wxString filename(m_imageFiles[i]);
            filename = wxFileNameFromPath(filename);
            FileUtilities::StripExtension(filename);

            m_fileChoiceMenu->Append(cnID_PICTURE_BROWSER_FILE_MENU_FIRST + i,
                filename);
        }
        wxPoint pos;

        if (0) // !IsFullScreen())
        {
            // Show the menu just under the More button
            wxWindow* moreButton = FindWindow(cnID_PICTURE_BROWSER_MORE);
            pos = moreButton->GetPosition();
            wxSize sz = moreButton->GetSize();

            pos.y += sz.y;
        }
        else
        {
            pos = ScreenToClient(wxGetMousePosition());
        }

        PopupMenu(m_fileChoiceMenu, pos);
    }
}

void wxPictureBrowser::OnDoGotoFile(wxCommandEvent& event)
{
    int i = event.GetId() - cnID_PICTURE_BROWSER_FILE_MENU_FIRST ;

    if (i < 0 || i >= GetImageCount())
        return ;

    int oldIndex = m_currentImageIndex;
    m_currentImageIndex = i;
    ShowFile(m_currentImageIndex, oldIndex);
}

void wxPictureBrowser::OnShowFullScreen(wxCommandEvent& event)
{
    if (!IsFullScreen())
    {
        DoShowFullScreen(TRUE, wxFULLSCREEN_ALL|wxFULLSCREEN_NOBORDER);
    }
}

void wxPictureBrowser::OnCancel(wxCommandEvent& event)
{
    HideModal(wxID_CANCEL);
}

void wxPictureBrowser::OnCloseWindow(wxCloseEvent& event)
{
    HideModal(wxID_CANCEL);
}

void wxPictureBrowser::OnCancelFullscreen(wxCommandEvent& event)
{
    if (IsFullScreen())
        DoShowFullScreen(FALSE);
    else
        HideModal(wxID_CANCEL);
}

void wxPictureBrowser::OnMore(wxCommandEvent& event)
{
    // Show the menu just under the More button
    wxWindow* moreButton = FindWindow(cnID_PICTURE_BROWSER_MORE);
    wxPoint pos = moreButton->GetPosition();
    wxSize sz = moreButton->GetSize();

    int x = pos.x ;
    int y = pos.y + sz.y;

    PopupMenu(m_menu, wxPoint(x, y));
}

void wxPictureBrowser::OnBrowseDir(wxCommandEvent& event)
{
    wxDirDialog dialog(this, _("Choose a folder of image files"),
        GetPath());
    if (dialog.ShowModal() != wxID_OK)
    {
        return;
    }
    SetPath(dialog.GetPath());
    if (wxDirExists(GetPath()))
    {
        ClearImages();

        wxArrayString wildcards;
        wildcards.Add(wxT("*.jpg"));
        wildcards.Add(wxT("*.jpeg"));
        wildcards.Add(wxT("*.png"));
        wildcards.Add(wxT("*.bmp"));
        wildcards.Add(wxT("*.gif"));

        FindFiles(GetPath(), wildcards);
        ShowFirstFile();
    }
}

void wxPictureBrowser::OnUpdatePrevious(wxUpdateUIEvent& event)
{
    event.Enable( m_currentImageIndex > 0 );
}

void wxPictureBrowser::OnUpdateNext(wxUpdateUIEvent& event)
{
    event.Enable( (m_currentImageIndex < (GetImageCount() - 1)) &&
                  GetImageCount() > 0);
}

wxString wxPictureBrowser::GetCurrentImageFilename() const
{
    if (m_currentImageIndex < 0)
        return wxEmptyString;

    if (m_currentImageIndex >= GetImageCount())
        return wxEmptyString;

    return m_imageFiles[(size_t) m_currentImageIndex];
}


BEGIN_EVENT_TABLE(wxPictureBrowserWindow, wxWindow)
    EVT_PAINT(wxPictureBrowserWindow::OnPaint)
    EVT_ERASE_BACKGROUND(wxPictureBrowserWindow::OnEraseBackground)
    EVT_CHAR(wxPictureBrowserWindow::OnChar)
    EVT_RIGHT_UP(wxPictureBrowserWindow::OnRightUp)
END_EVENT_TABLE()

wxPictureBrowserWindow::wxPictureBrowserWindow( wxWindow *parent, wxWindowID id,
        const wxPoint& pos,
        const wxSize& size,
        long style):
    wxWindow(parent, id, pos, size, style)
{
    SetBackgroundColour(* wxBLACK);
    SetBackgroundStyle(wxBG_STYLE_CUSTOM);
}

void wxPictureBrowserWindow::OnEraseBackground(wxEraseEvent& event)
{
}

void wxPictureBrowserWindow::OnPaint(wxPaintEvent& event)
{
    wxBufferedPaintDC dc(this);
    wxSize sz = GetClientSize();

    wxColour backCol = GetBackgroundColour();

    wxPen pen(backCol, 1, wxPENSTYLE_SOLID);
    wxBrush brush(backCol, wxBRUSHSTYLE_SOLID);
    dc.SetPen(pen);
    dc.SetBrush(brush);

    dc.DrawRectangle(0, 0, sz.x, sz.y);

    if (!m_bitmap.Ok())
    {
        dc.SetFont(* wxNORMAL_FONT);
        dc.SetTextForeground(* wxWHITE);
        dc.SetTextBackground(GetBackgroundColour());
        dc.SetBackgroundMode(wxTRANSPARENT);
        wxString msg = _("No picture to display.");
        wxCoord w, h;
        dc.GetTextExtent(msg, & w, & h);
        int x = wxMax(0, (sz.x - w)/2);
        int y = wxMax(0, (sz.y - h)/2);
        dc.DrawText(msg, x, y);
        return;
    }

    int x = wxMax(0, (sz.x - m_bitmap.GetWidth()) / 2);
    int y = wxMax(0, (sz.y - m_bitmap.GetHeight()) / 2);
#if 0
    // Blank out the parts of the window we're not filling,
    // so we don't have to erase the background (which causes
    // flicker)

    // Left side
    dc.DrawRectangle(0, 0, x, sz.y);

    // Top side
    dc.DrawRectangle(0, 0, sz.x, y);

    // Right side
    dc.DrawRectangle(x + m_bitmap.GetWidth(), 0, sz.x - (x + m_bitmap.GetWidth()), sz.y);

    // Bottom side
    dc.DrawRectangle(0, y + m_bitmap.GetHeight(), sz.x, sz.y - (y + m_bitmap.GetHeight()));
#endif

    dc.DrawBitmap(m_bitmap, x, y);
#if 0
    wxRect borderRect(x, y, m_bitmap.GetWidth(), m_bitmap.GetHeight());
    wxEffects effects;
    effects.DrawSunkenEdge(dc, borderRect);
#endif
    dc.SetPen(wxNullPen);
    dc.SetBrush(wxNullBrush);
}

void wxPictureBrowserWindow::SetBitmap(wxImage& image)
{
#if wxVERSION_NUMBER > 2302
    m_bitmap = wxBitmap(image);
#else
    m_bitmap = image.ConvertToBitmap();
#endif
}

void wxPictureBrowserWindow::Clear()
{
    m_bitmap = wxNullBitmap;
}

void wxPictureBrowserWindow::OnRightUp(wxMouseEvent& event)
{
    wxPictureBrowser* frame = (wxPictureBrowser*) GetParent();
    wxMenu* menu = NULL;
    if (frame->IsFullScreen())
        menu = frame->m_fullScreenMenu;
    else
        menu = frame->m_menu;

    PopupMenu(menu, event.GetPosition());
}

void wxPictureBrowserWindow::OnChar(wxKeyEvent& event)
{
    // Key events handled by accelerators for now, except for
    // Escape
    if (event.GetKeyCode() == WXK_ESCAPE)
    {
        wxPictureBrowser* frame = (wxPictureBrowser*) GetParent();
        wxCommandEvent cmdEvent;
        frame->OnCancelFullscreen(cmdEvent);
    }
    else
        event.Skip();
}

// Convert a colour to a 6-digit hex hering
wxString ColourToHexString(const wxColour& col)
{
    wxString hex;

    hex += wxDecToHex(col.Red());
    hex += wxDecToHex(col.Green());
    hex += wxDecToHex(col.Blue());

    return hex;
}

#if 0
// Convert 6-digit hex hering to a colour
wxColour HexStringToColour(const wxString& hex)
{
    unsigned int r = 0;
    unsigned int g = 0;
    unsigned int b = 0;
    r = wxHexToDec(hex.Mid(0, 2));
    g = wxHexToDec(hex.Mid(2, 2));
    b = wxHexToDec(hex.Mid(4, 2));

    return wxColour(r, g, b);
}
#endif
