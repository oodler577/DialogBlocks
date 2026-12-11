/////////////////////////////////////////////////////////////////////////////
// Name:        uiutils/helpwindowenh.cpp
// Purpose:     wxHtmlHelpWindowEnh
// Purpose:     wxHtmlHelpWindowEnh
// Notes:       Help window with better scaling.
// Author:      Julian Smart, Harm van der Heijden, Vaclav Slavik
// Copyright:   (c) Julian Smart, Harm van der Heijden and Vaclav Slavik
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx.h"

#include "pch/pch.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#ifndef WX_PRECOMP
    #include "wx/object.h"
    #include "wx/dynarray.h"
    #include "wx/intl.h"
    #include "wx/log.h"
    #if wxUSE_STREAMS
        #include "wx/stream.h"
    #endif

    #include "wx/sizer.h"

    #include "wx/bmpbuttn.h"
    #include "wx/statbox.h"
    #include "wx/radiobox.h"
    #include "wx/menu.h"
    #include "wx/settings.h"
    #include "wx/msgdlg.h"
    #include "wx/textctrl.h"
    #include "wx/toolbar.h"
    #include "wx/choicdlg.h"
    #include "wx/filedlg.h"
#endif // WX_PRECOMP

#include "wx/html/helpfrm.h"
#include "wx/html/helpdlg.h"
#include "wx/html/helpctrl.h"
#include "wx/notebook.h"
#include "wx/imaglist.h"
#include "wx/treectrl.h"
#include "wx/artprov.h"
#include "wx/spinctrl.h"

#include "uiutils/helpwindowenh.h"
#include "uiutils/uiutils.h"

// minimum width for content tree and index
// (we cannot let minimum size be determined from content, else long titles
//  make the help frame unusable)
//const wxCoord CONTENT_TREE_INDEX_MIN_WIDTH = 150;

wxString wxHtmlWindowColoursPreprocessor::OnSetPage(const wxString& page)
{
    if (m_bodyTagReplacement.IsEmpty())
    {
        m_bodyTagReplacement << wxT("<body text=\"") << wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT).GetAsString(wxC2S_HTML_SYNTAX) << wxT("\" ");
        m_bodyTagReplacement << wxT("bgcolor=\"") << wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW).GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");
    }

    wxString page1(page);
    page1.Replace(wxT("<body"), m_bodyTagReplacement);

    return page1;
}

//--------------------------------------------------------------------------
// wxHtmlHelpHtmlWindowEnh (private)
//--------------------------------------------------------------------------


class wxHtmlHelpHtmlWindowEnh: public wxHtmlWindow
{
public:
    wxHtmlHelpHtmlWindowEnh(wxHtmlHelpWindow *win, wxWindow *parent, wxWindowID id = wxID_ANY,
                         const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long style = wxHW_DEFAULT_STYLE)
        : wxHtmlWindow(parent, id, pos, sz, style), m_Window(win)
    {
        SetStandardFonts();
    }

    virtual bool LoadPage(const wxString& location)
    {
        if ( !wxHtmlWindow::LoadPage(location) )
            return false;

        m_Window->NotifyPageChanged();
        return true;
    }

    virtual bool SetPage(const wxString& source1)
    {
        wxString source(source1);

        // Allow preprocessing of source to e.g. set correct window and text colours.
        if (wxHtmlHelpWindowEnh::GetHtmlWindowPreprocessor())
            source = wxHtmlHelpWindowEnh::GetHtmlWindowPreprocessor()->OnSetPage(source);

        return wxHtmlWindow::SetPage(source);
    }

    // Returns full location with anchor (helper)
    static wxString GetOpenedPageWithAnchor(wxHtmlWindow *win)
    {
        if(!win)
            return wxEmptyString;

        wxString an = win->GetOpenedAnchor();
        wxString pg = win->GetOpenedPage();
        if(!an.empty())
        {
            pg << wxT("#") << an;
        }
        return pg;
    }

private:
    wxHtmlHelpWindow *m_Window;

    DECLARE_NO_COPY_CLASS(wxHtmlHelpHtmlWindowEnh);
};

//---------------------------------------------------------------------------
// wxHtmlHelpWindowEnh
//---------------------------------------------------------------------------

IMPLEMENT_DYNAMIC_CLASS(wxHtmlHelpWindowEnh, wxHtmlHelpWindow);

wxHtmlWindowPreprocessor* wxHtmlHelpWindowEnh::sm_htmlWindowPreprocessor = NULL;

wxHtmlHelpWindowEnh::wxHtmlHelpWindowEnh(wxWindow* parent, wxWindowID id,
                                    const wxPoint& pos,
                                    const wxSize& size,
                                    int style, int helpStyle, wxHtmlHelpData* data)
{
    Init(data);
    Create(parent, id, pos, size, style, helpStyle);
}

// Create: builds the GUI components.
// with the style flag it's possible to toggle the toolbar, contents, index and search
// controls.
// m_HtmlWin will *always* be created, but it's important to realize that
// m_ContentsBox, m_IndexList, m_SearchList, m_SearchButton, m_SearchText and
// m_SearchButton may be NULL.
// moreover, if no contents, index or searchpage is needed, m_Splitter and
// m_NavigPan will be NULL too (with m_HtmlWin directly connected to the frame)

bool wxHtmlHelpWindowEnh::Create(wxWindow* parent, wxWindowID id,
                             const wxPoint& pos, const wxSize& size,
                             int style, int helpStyle)
{
    m_hfStyle = helpStyle;

    // Reinitialise with scaling
    m_Cfg.w = HiDPI::Scale(700, parent);
    m_Cfg.h = HiDPI::Scale(480, parent);
    m_Cfg.sashpos = HiDPI::Scale(240, parent);

#if wxUSE_CONFIG
    // Do the config in two steps. We read the HtmlWindow customization after we
    // create the window.
    if (m_Config)
        ReadCustomization(m_Config, m_ConfigRoot);
#endif // wxUSE_CONFIG

    wxWindow::Create(parent, id, pos, size, style, wxT("wxHtmlHelp"));

    SetHelpText(_("Displays help as you browse the books on the left."));

    GetPosition(&m_Cfg.x, &m_Cfg.y);

    int notebook_page = 0;

    // The sizer for the whole top-level window.
    wxSizer *topWindowSizer = new wxBoxSizer(wxVERTICAL);
    SetSizer(topWindowSizer);
    SetAutoLayout(true);

    // toolbar?
    if (helpStyle & (wxHF_TOOLBAR | wxHF_FLAT_TOOLBAR))
    {
        wxToolBar *toolBar = new wxToolBar(this, wxID_ANY, wxDefaultPosition, wxDefaultSize,
                                           wxNO_BORDER | wxTB_HORIZONTAL |
                                           wxTB_DOCKABLE | wxTB_NODIVIDER |
                                           (helpStyle & wxHF_FLAT_TOOLBAR ? wxTB_FLAT : 0));
        toolBar->SetMargins( 2, 2 );
        AddToolbarButtons(toolBar, helpStyle);
        toolBar->Realize();
        topWindowSizer->Add(toolBar, 0, wxEXPAND);
        m_toolBar = toolBar;
    }

    wxSizer *navigSizer = NULL;

#ifdef __WXMSW__
    wxBorder htmlWindowBorder = wxBORDER_THEME;
#else
    wxBorder htmlWindowBorder = wxBORDER_SUNKEN;
#endif

    if (helpStyle & (wxHF_CONTENTS | wxHF_INDEX | wxHF_SEARCH))
    {
        // traditional help controller; splitter window with html page on the
        // right and a notebook containing various pages on the left
        long splitterStyle = wxSP_3D|wxSP_LIVE_UPDATE;
        // Drawing moving sash can cause problems on wxMac
#ifdef __WXMAC__
        splitterStyle = 0; // 3D style looks poor on Mac
#endif
        m_Splitter = new wxSplitterWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, splitterStyle);

        topWindowSizer->Add(m_Splitter, 1, wxEXPAND);

        m_HtmlWin = new wxHtmlHelpHtmlWindowEnh(this, m_Splitter, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxHW_DEFAULT_STYLE|htmlWindowBorder);
        m_NavigPan = new wxPanel(m_Splitter, wxID_ANY);
        m_NavigNotebook = new wxNotebook(m_NavigPan, wxID_HTML_NOTEBOOK,
                                         wxDefaultPosition, wxDefaultSize);
        UIUtilities::SetStandardWindowVariant(m_NavigNotebook);

        navigSizer = new wxBoxSizer(wxVERTICAL);
        navigSizer->Add(m_NavigNotebook, 1, wxEXPAND);

        m_NavigPan->SetSizer(navigSizer);
    }
    else
    {
        // only html window, no notebook with index,contents etc
        m_HtmlWin = new wxHtmlWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxHW_DEFAULT_STYLE|htmlWindowBorder);
        topWindowSizer->Add(m_HtmlWin, 1, wxEXPAND);
    }

#if wxUSE_CONFIG
    if ( m_Config )
        m_HtmlWin->ReadCustomization(m_Config, m_ConfigRoot);
#endif // wxUSE_CONFIG

    // contents tree panel?
    if ( helpStyle & wxHF_CONTENTS )
    {
        wxWindow *dummy = new wxPanel(m_NavigNotebook, wxID_HTML_INDEXPAGE);
        wxSizer *topsizer = new wxBoxSizer(wxVERTICAL);

        topsizer->Add(0, HiDPI::Scale(10, NULL));

        dummy->SetSizer(topsizer);

        if ( helpStyle & wxHF_BOOKMARKS )
        {
            long comboStyle = wxCB_READONLY;
#ifndef __WXMAC__
            // Not supported on OSX/Cocoa presently
            comboStyle |= wxCB_SORT;

#endif
            m_Bookmarks = new wxComboBox(dummy, wxID_HTML_BOOKMARKSLIST,
                                         wxEmptyString,
                                         wxDefaultPosition, wxDefaultSize,
                                         0, NULL, comboStyle);
            m_Bookmarks->Append(_("(bookmarks)"));
            for (unsigned i = 0; i < m_BookmarksNames.GetCount(); i++)
                m_Bookmarks->Append(m_BookmarksNames[i]);
            m_Bookmarks->SetSelection(0);

            wxBitmapButton *bmpbt1, *bmpbt2;
            bmpbt1 = new wxBitmapButton(dummy, wxID_HTML_BOOKMARKSADD,
                                 wxArtProvider::GetBitmap(wxART_ADD_BOOKMARK,
                                                          wxART_BUTTON));
            bmpbt2 = new wxBitmapButton(dummy, wxID_HTML_BOOKMARKSREMOVE,
                                 wxArtProvider::GetBitmap(wxART_DEL_BOOKMARK,
                                                          wxART_BUTTON));
#if wxUSE_TOOLTIPS
            bmpbt1->SetToolTip(_("Add current page to bookmarks"));
            bmpbt2->SetToolTip(_("Remove current page from bookmarks"));
#endif // wxUSE_TOOLTIPS

            wxSizer *sizer = new wxBoxSizer(wxHORIZONTAL);

            sizer->Add(m_Bookmarks, 1, wxALIGN_CENTRE_VERTICAL | wxRIGHT, HiDPI::Scale(5, parent));
            sizer->Add(bmpbt1, 0, wxALIGN_CENTRE_VERTICAL | wxRIGHT, HiDPI::Scale(2, parent));
            sizer->Add(bmpbt2, 0, wxALIGN_CENTRE_VERTICAL, 0);

            topsizer->Add(sizer, 0, wxEXPAND | wxLEFT | wxBOTTOM | wxRIGHT, HiDPI::Scale(10, parent));
        }

        m_ContentsBox = new wxTreeCtrl(dummy, wxID_HTML_TREECTRL,
                                       wxDefaultPosition, wxDefaultSize,
#if defined(__WXGTK20__) || defined(__WXMAC__)
                                       wxSUNKEN_BORDER |
                                       wxTR_HAS_BUTTONS | wxTR_HIDE_ROOT |
                                       wxTR_NO_LINES
#else
                                       wxSUNKEN_BORDER |
                                       wxTR_HAS_BUTTONS | wxTR_HIDE_ROOT |
                                       wxTR_LINES_AT_ROOT
#endif
                                       );

#if 1
        // Scale the image size, and don't specify 16,16 to GetIcon.
        // TODO: could implement in wxWidgets by getting the wxART_HELP_BOOK icon size
        // and using this (it may be scaled)
        wxBitmap icon = wxArtProvider::GetBitmap(wxART_HELP_BOOK,
                                                      wxART_HELP_BROWSER,
                                                      wxDefaultSize);

        // EXPERIMENTAL: use actual width. Seems to work on Mac.
#if 0 // wxCHECK_VERSION(3,1,0)
        wxSize iconSize = wxSize(icon.GetScaledWidth(), icon.GetScaledHeight());
#else
        wxSize iconSize = wxSize(icon.GetWidth(), icon.GetHeight());
#endif
        //wxSize iconSize = HiDPI::FindNearestStandardSize(HiDPI::Scale(wxSize(16, 16), this));
        wxImageList *ContentsImageList = new wxImageList(iconSize.x, iconSize.y);

#if defined(__WXOSX__) && wxCHECK_VERSION(3,2,9)
        ContentsImageList->SetApplicationManaged(true);
#endif

        ContentsImageList->Add(icon);
        ContentsImageList->Add(wxArtProvider::GetBitmap(wxART_HELP_FOLDER,
                                                      wxART_HELP_BROWSER,
                                                      wxDefaultSize));
        ContentsImageList->Add(wxArtProvider::GetBitmap(wxART_HELP_PAGE,
                                                      wxART_HELP_BROWSER,
                                                      wxDefaultSize));
#else
        wxImageList *ContentsImageList = new wxImageList(16, 16);
        ContentsImageList->Add(wxArtProvider::GetBitmap(wxART_HELP_BOOK,
                                                      wxART_HELP_BROWSER,
                                                      wxSize(16, 16)));
        ContentsImageList->Add(wxArtProvider::GetBitmap(wxART_HELP_FOLDER,
                                                      wxART_HELP_BROWSER,
                                                      wxSize(16, 16)));
        ContentsImageList->Add(wxArtProvider::GetBitmap(wxART_HELP_PAGE,
                                                      wxART_HELP_BROWSER,
                                                      wxSize(16, 16)));
#endif

        m_ContentsBox->AssignImageList(ContentsImageList);

        topsizer->Add(m_ContentsBox, 1,
                      wxEXPAND | wxLEFT | wxBOTTOM | wxRIGHT,
                      HiDPI::Scale(2, parent));

        m_NavigNotebook->AddPage(dummy, _("Contents"));
        m_ContentsPage = notebook_page++;
    }

    // index listbox panel?
    if ( helpStyle & wxHF_INDEX )
    {
        wxWindow *dummy = new wxPanel(m_NavigNotebook, wxID_HTML_INDEXPAGE);
        wxSizer *topsizer = new wxBoxSizer(wxVERTICAL);

        dummy->SetSizer(topsizer);

        m_IndexText = new wxTextCtrl(dummy, wxID_HTML_INDEXTEXT, wxEmptyString,
                                     wxDefaultPosition, wxDefaultSize,
                                     wxTE_PROCESS_ENTER);
        m_IndexButton = new wxButton(dummy, wxID_HTML_INDEXBUTTON, _("Find"));
        m_IndexButtonAll = new wxButton(dummy, wxID_HTML_INDEXBUTTONALL,
                                        _("Show all"));
        m_IndexCountInfo = new wxStaticText(dummy, wxID_HTML_COUNTINFO,
                                            wxEmptyString, wxDefaultPosition,
                                            wxDefaultSize,
                                            wxALIGN_RIGHT | wxST_NO_AUTORESIZE);
        m_IndexList = new wxListBox(dummy, wxID_HTML_INDEXLIST,
                                    wxDefaultPosition, wxDefaultSize,
                                    0, NULL, wxLB_SINGLE);

#if wxUSE_TOOLTIPS
        m_IndexButton->SetToolTip(_("Display all index items that contain given substring. Search is case insensitive."));
        m_IndexButtonAll->SetToolTip(_("Show all items in index"));
#endif //wxUSE_TOOLTIPS

        topsizer->Add(m_IndexText, 0, wxEXPAND | wxALL, HiDPI::Scale(10, parent));
        wxSizer *btsizer = new wxBoxSizer(wxHORIZONTAL);
        btsizer->Add(m_IndexButton, 0, wxRIGHT, HiDPI::Scale(2, parent));
        btsizer->Add(m_IndexButtonAll);
        topsizer->Add(btsizer, 0,
                      wxALIGN_RIGHT | wxLEFT | wxRIGHT | wxBOTTOM, HiDPI::Scale(10, parent));
        topsizer->Add(m_IndexCountInfo, 0, wxEXPAND | wxLEFT | wxRIGHT, HiDPI::Scale(2, parent));
        topsizer->Add(m_IndexList, 1, wxEXPAND | wxALL, HiDPI::Scale(2, parent));

        m_NavigNotebook->AddPage(dummy, _("Index"));
        m_IndexPage = notebook_page++;
    }

    // search list panel?
    if ( helpStyle & wxHF_SEARCH )
    {
        wxWindow *dummy = new wxPanel(m_NavigNotebook, wxID_HTML_INDEXPAGE);
        wxSizer *sizer = new wxBoxSizer(wxVERTICAL);

        dummy->SetSizer(sizer);

        m_SearchText = new wxTextCtrl(dummy, wxID_HTML_SEARCHTEXT,
                                      wxEmptyString,
                                      wxDefaultPosition, wxDefaultSize,
                                      wxTE_PROCESS_ENTER);
        m_SearchChoice = new wxChoice(dummy, wxID_HTML_SEARCHCHOICE,
                                      wxDefaultPosition, wxSize(HiDPI::Scale(125, parent),wxDefaultCoord));
        m_SearchCaseSensitive = new wxCheckBox(dummy, wxID_ANY, _("Case sensitive"));
        m_SearchWholeWords = new wxCheckBox(dummy, wxID_ANY, _("Whole words only"));
        m_SearchButton = new wxButton(dummy, wxID_HTML_SEARCHBUTTON, _("Search"));
#if wxUSE_TOOLTIPS
        m_SearchButton->SetToolTip(_("Search contents of help book(s) for all occurrences of the text you typed above"));
#endif //wxUSE_TOOLTIPS
        m_SearchList = new wxListBox(dummy, wxID_HTML_SEARCHLIST,
                                     wxDefaultPosition, wxDefaultSize,
                                     0, NULL, wxLB_SINGLE);

        sizer->Add(m_SearchText, 0, wxEXPAND | wxALL, HiDPI::Scale(10, parent));
        sizer->Add(m_SearchChoice, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, HiDPI::Scale(10, parent));
        sizer->Add(m_SearchCaseSensitive, 0, wxLEFT | wxRIGHT, HiDPI::Scale(10, parent));
        sizer->Add(m_SearchWholeWords, 0, wxLEFT | wxRIGHT, HiDPI::Scale(10, parent));
        sizer->Add(m_SearchButton, 0, wxALL | wxALIGN_RIGHT, HiDPI::Scale(8, parent));
        sizer->Add(m_SearchList, 1, wxALL | wxEXPAND, HiDPI::Scale(2, parent));

        m_NavigNotebook->AddPage(dummy, _("Search"));
        m_SearchPage = notebook_page;
    }

    m_HtmlWin->Show();

    RefreshLists();

    if ( navigSizer )
    {
        navigSizer->SetSizeHints(m_NavigPan);
        m_NavigPan->Layout();
    }

    // showtime
    if ( m_NavigPan && m_Splitter )
    {
        // The panel will have its own min size which the splitter
        // should respect
        //if (m_NavigPan)
        //    m_Splitter->SetMinimumPaneSize(m_NavigPan->GetBestSize().x);
        //else
        m_Splitter->SetMinimumPaneSize(HiDPI::Scale(20, parent));

        if ( m_Cfg.navig_on )
        {
            m_NavigPan->Show();
            m_Splitter->SplitVertically(m_NavigPan, m_HtmlWin, m_Cfg.sashpos);
        }
        else
        {
            m_NavigPan->Show(false);
            m_Splitter->Initialize(m_HtmlWin);
        }
    }

    // Reduce flicker by updating the splitter pane sizes before the
    // frame is shown
    wxSizeEvent sizeEvent(GetSize(), GetId());
    GetEventHandler()->ProcessEvent(sizeEvent);

    if (m_Splitter)
        m_Splitter->UpdateSize();

    return true;
}

void wxHtmlHelpWindowEnh::SetHtmlWindowPreprocessor(wxHtmlWindowPreprocessor* pre)
{
    if (sm_htmlWindowPreprocessor && (sm_htmlWindowPreprocessor != pre))
        delete sm_htmlWindowPreprocessor;
    sm_htmlWindowPreprocessor = pre;
}

wxHtmlHelpDialog* wxHtmlHelpControllerEnh::CreateHelpDialog(wxHtmlHelpData *data)
{
    wxHtmlHelpDialogEnh* dialog = new wxHtmlHelpDialogEnh(data);
    dialog->SetController(this);
    dialog->SetConfig(m_Config);
    dialog->SetTitleFormat(m_titleFormat);
    dialog->Create(this, m_parentWindow, -1, wxEmptyString, m_FrameStyle);
    m_helpDialog = dialog;
    return dialog;
}

wxHtmlHelpFrame* wxHtmlHelpControllerEnh::CreateHelpFrame(wxHtmlHelpData *data)
{
    // Not implementing this yet as we don't need it.
    return wxHtmlHelpController::CreateHelpFrame(data);
}

wxWindow* wxHtmlHelpControllerEnh::CreateHelpWindow()
{
    if (m_helpWindow)
    {
        if (m_FrameStyle & wxHF_EMBEDDED)
            return m_helpWindow;

        wxWindow* topLevelWindow = FindTopLevelWindow();
        if (topLevelWindow)
            topLevelWindow->Raise();
        return m_helpWindow;
    }

    if (m_Config == NULL)
    {
        m_Config = wxConfigBase::Get(false);
        if (m_Config != NULL)
            m_ConfigRoot = _T("wxWindows/wxHtmlHelpController");
    }

    if (m_FrameStyle & wxHF_DIALOG)
    {
        wxHtmlHelpDialog* dialog = CreateHelpDialog(&m_helpData);
        m_helpWindow = dialog->GetHelpWindow();
    }
    else if ((m_FrameStyle & wxHF_EMBEDDED) && m_parentWindow)
    {
        m_helpWindow = new wxHtmlHelpWindowEnh(m_parentWindow, -1, wxDefaultPosition, wxDefaultSize,
            wxTAB_TRAVERSAL|wxNO_BORDER, m_FrameStyle, &m_helpData);
    }
    else // wxHF_FRAME
    {
        wxHtmlHelpFrame* frame = CreateHelpFrame(&m_helpData);
        m_helpWindow = frame->GetHelpWindow();
        frame->Show(true);
    }

    if (m_requestExpandContents)
        ExpandContents();

    return m_helpWindow;
}

// Expand the contents of the first book
bool wxHtmlHelpControllerEnh::ExpandContents()
{
    wxHtmlHelpWindowEnh* helpWin = wxDynamicCast(m_helpWindow, wxHtmlHelpWindowEnh);
    if (helpWin && helpWin->GetContentsTreeCtrl())
    {
        wxTreeItemIdValue cookie;
        wxTreeItemId id = helpWin->GetContentsTreeCtrl()->GetFirstChild(helpWin->GetContentsTreeCtrl()->GetRootItem(), cookie);
        if (id.IsOk())
        {
            helpWin->GetContentsTreeCtrl()->Expand(id);
            return true;
        }
    }
    return false;
}

IMPLEMENT_DYNAMIC_CLASS(wxHtmlHelpDialogEnh, wxHtmlHelpDialog);

BEGIN_EVENT_TABLE(wxHtmlHelpDialogEnh, wxHtmlHelpDialog)
    EVT_CLOSE(wxHtmlHelpDialogEnh::OnCloseWindow)
END_EVENT_TABLE()

wxHtmlHelpDialogEnh::wxHtmlHelpDialogEnh(wxHtmlHelpControllerEnh* controller, wxWindow* parent, wxWindowID id, const wxString& title,
                                 int style, wxHtmlHelpData* data)
{
    m_config = NULL;

    Init(data);
    Create(controller, parent, id, title, style);
}

// Create: builds the GUI components.
bool wxHtmlHelpDialogEnh::Create(wxHtmlHelpControllerEnh* controller, wxWindow* parent, wxWindowID id,
                             const wxString& WXUNUSED(title), int style)
{
    wxHtmlHelpWindowEnh* helpWindowEnh = new wxHtmlHelpWindowEnh(m_Data);
    m_HtmlHelpWin = helpWindowEnh;
    helpWindowEnh->SetConfig(controller->GetConfig());

    wxDialog::Create(parent, id, _("Help"),
                    wxPoint(m_HtmlHelpWin->GetCfgData().x, m_HtmlHelpWin->GetCfgData().y),
                    wxSize(m_HtmlHelpWin->GetCfgData().w, m_HtmlHelpWin->GetCfgData().h),
                    wxDEFAULT_FRAME_STYLE|wxRESIZE_BORDER, wxT("wxHtmlHelp"));

    helpWindowEnh->Create(this, wxID_ANY, wxDefaultPosition, GetClientSize(),
        wxTAB_TRAVERSAL|wxNO_BORDER, style);

    GetPosition(& (m_HtmlHelpWin->GetCfgData().x), & (m_HtmlHelpWin->GetCfgData()).y);

    SetIcon(wxArtProvider::GetIcon(wxART_HELP, wxART_HELP_BROWSER));

    int scaledSpacing = HiDPI::Scale(5, this);

    wxWindow* item1 = this;
    wxBoxSizer* item2 = new wxBoxSizer(wxVERTICAL);
    item1->SetSizer(item2);
    item1->SetAutoLayout(true);

    wxBoxSizer* innerSizer = new wxBoxSizer(wxVERTICAL);
    item2->Add(innerSizer, 1, wxGROW|wxALL, scaledSpacing);

    wxWindow* item3 = m_HtmlHelpWin;
    innerSizer->Add(item3, 1, wxGROW|wxALL, scaledSpacing);

    wxBoxSizer* item4 = new wxBoxSizer(wxHORIZONTAL);
    innerSizer->Add(item4, 0, wxGROW, scaledSpacing);

    item4->Add(scaledSpacing, scaledSpacing, 1, wxALIGN_CENTER_VERTICAL|wxALL, scaledSpacing);

    wxButton* item6 = new wxButton(item1, wxID_OK, _("Close"), wxDefaultPosition, wxDefaultSize, 0);
    item4->Add(item6, 0, wxALIGN_CENTER_VERTICAL|wxALL, scaledSpacing);
    // Necessary still?
#if 0 // def __WXMAC__
    // Add some space for the resize handle
    item4->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL, 0);
#endif

    Layout();
    Centre();

    return true;
}

// Not calling EndModal in a timely way on Mac, so reimplement this
void wxHtmlHelpDialogEnh::OnCloseWindow(wxCloseEvent& evt)
{
    if (!IsIconized())
    {
        GetSize(& (m_HtmlHelpWin->GetCfgData().w), &(m_HtmlHelpWin->GetCfgData().h));
        GetPosition(& (m_HtmlHelpWin->GetCfgData().x), & (m_HtmlHelpWin->GetCfgData().y));
    }

    if (m_HtmlHelpWin->GetSplitterWindow() && m_HtmlHelpWin->GetCfgData().navig_on)
        m_HtmlHelpWin->GetCfgData().sashpos = m_HtmlHelpWin->GetSplitterWindow()->GetSashPosition();

    EndModal(wxID_CANCEL);

    if (m_helpController)
    {
        m_helpController->OnCloseFrame(evt);
        evt.Skip(false);
    }

    //evt.Skip();
}
