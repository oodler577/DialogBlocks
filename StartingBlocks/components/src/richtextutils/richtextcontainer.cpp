/////////////////////////////////////////////////////////////////////////////
// Name:        richtextcontainer.cpp
// Purpose:     Manages a rich text editor.
// Author:      Julian Smart
// Modified by:
// Created:     2006-11-30
// RCS-ID:      $Id: richtextcontainer.cpp,v 1.20 2008/01/25 14:32:57 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////


/*

  Style sheet management notes
  ========================================

  Style sheets can be changed:

  1) By the user editing styles via the style manager dialog, or an app-specific dialog.
  2) By adding or removing automatic styles.
  
  Also, if the user changes the scale of the editor, the original style sheet must be
  applied with a scale factor to the actual control's style sheet (which is kept separately)
  and dimensions in the buffer must be scaled.


  Let's consider (1), editing styles using the organiser dialog:

void wxRichTextEditorContainerWindow::OnEditStyles(wxCommandEvent& event)
{
    if (GetRichTextCtrl())
    {
        wxRichTextStyleSheet* sheet = GetStyleSheetToEdit();
        if (sheet)
        {        
            int flags = wxRICHTEXT_ORGANISER_CREATE_STYLES|wxRICHTEXT_ORGANISER_EDIT_STYLES;
            
            wxRichTextStyleSheet oldSheet(* sheet);

            wxRichTextStyleOrganiserDialog dlg(flags, sheet, NULL, wxGetTopLevelParent(this), wxID_ANY, _("Style Manager"));
            dlg.ShowModal();

            if (!(oldSheet == *sheet))
            {
                OnStyleSheetChanged(sheet);

                if (m_styleComboCtrl)
                    m_styleComboCtrl->UpdateStyles();
            }
            GetRichTextCtrl()->SetFocus();
        }
    }
}

  We use the 'style sheet to edit', an app-specific sheet that may not have any auto-styles
  (pre-merged with specific document auto-styles). We notify the application that something
  changed by calling OnStyleSheetChanged().

  Taking the example of Jutoh, we have this response:

/// Override to be notified when style sheet changed
void joRichTextScrapContainerWindow::OnStyleSheetChanged(wxRichTextStyleSheet* sheet)
{
    joRichTextScrap* doc = GetDocument();
    if (doc && doc->GetProject())
    {
        // Notify all scraps, including this one
        wxArrayString sheets;
        sheets.Add(sheet->GetName());
        doc->GetWCProject()->NotifyStyleSheetChanges(sheets);
    }
}

  In other words, we notify all the documents that might be using this style sheet,
  and call DoSourceStyleSheetChanged, which calls DoStyleSheetChanged:

/// Responds to a style sheet change but doesn't do further notification of other scraps
void joRichTextScrapContainerWindow::DoStyleSheetChanged(wxRichTextStyleSheet* sheet)
{
    joRichTextScrap* doc = GetDocument();
    if (doc && doc->GetProject() && GetStyleSheetToEdit())
    {
        if (GetStyleSheetToEdit() == sheet)
        {
            doc->MergeStyleSheet(GetStyleSheetToEdit());
            doc->PurgeUnusedAutomaticStyles();
            ApplyStyleSheet(doc->GetMergedStyleSheet());

            doc->SetCurrentStyleSheetName(sheet->GetName());
        }

        doc->GetProject()->SetAllModified(true);
    }
}

  ApplyStyleSheet in turn calls
    
  wxRichTextEditorContainerWindow::ApplyStyleSheetWithRelativeScaling(styleSheet, wxT("Normal"), 1.0);

  (In Jutoh there is no dimension scaling, only font scaling.)

  Looking at case (2), when automatic styles are added or deleted,
  we have this function responding to style sheet changes and merging
  automatic styles with the document's sheet, for display in the
  style combo:

/// Respond to changes in the style sheet, for example addition of automatic styles
void joRichTextScrapContainerWindow::OnChangeStyleSheet(wxRichTextEvent& event)
{
    if (GetRichTextCtrl())
    {
        if (event.GetId() == GetRichTextCtrl()->GetId())
        {
            // The rich text control's sheet is potentially scaled, so it gets
            // unscaled in MergeAutomaticStyles.

            GetDocument()->MergeAutomaticStyles(GetRichTextCtrl()->GetStyleSheet());
            GetDocument()->PurgeUnusedAutomaticStyles();

            if (m_styleComboCtrl)
                m_styleComboCtrl->UpdateStyles();
        }
        else
            event.Skip();
    }
}


  We also respond to changes in styling (simply applying an existing style to content)
  by purging any unused automatic styles.

// Make sure we mark the document as modified if the user changes styling
void joRichTextScrapContainerWindow::OnChangeStyle(wxRichTextEvent& event)
{
    pxViewContainerWindow* viewContainer = pxGetContainerWindow(this);

    if (viewContainer && viewContainer->GetView())
    {
        joRichTextScrap* doc = wxDynamicCast(viewContainer->GetView()->GetDocument(), joRichTextScrap);
        if (doc)
        {
            doc->SetModified(true);

            if (doc->PurgeUnusedAutomaticStyles() > 0)
            {
                if (m_styleComboCtrl)
                    m_styleComboCtrl->UpdateStyles();
            }
        }
    }
}

  */

#include "pch/pch.h"

#if wxUSE_RICHTEXT
#include <ctype.h>
#include "wx/sysopt.h"
#include "wx/dnd.h"
#include "wx/sstream.h"
#include "wx/mstream.h"
#include "wx/wfstream.h"
#include "wx/zipstrm.h"
#include "wx/dataobj.h"
#include "wx/clipbrd.h"
#include "wx/textfile.h"
#include "wx/stopwatch.h"
#include "wx/numdlg.h"

#include "wx/tokenzr.h"
#include "wx/fontenum.h"
//#include "wx/colordlg.h"
#include "wx/richtext/richtextsymboldlg.h"
#include "wx/richtext/richtextstyledlg.h"
#include "wx/richtext/richtextxml.h"

#ifdef wxHAVE_RICHTEXT2
#include "wx/richtext/richtextsizepage.h"
#include "wx/richtext/richtexttabletemplate.h"
#include "richtextutils/richtextpicturepage.h"
//#include "richtextutils/richtextadvancedpicturepage.h"
#include "richtextutils/richtextobjpropertiespage.h"
#include "richtextutils/richtextboxpage.h"
#include "richtextutils/richtextsymbolhighlight.h"
#include "richtextutils/richtextodtimport.h"
#include "richtextutils/richtextdocx.h"
#endif
#include "richtextutils/richtextfootnotes.h"
#include "richtextutils/richtextformatdlgex.h"
#include "richtextutils/richtextimageobject.h"

#include "datautils/datautils.h"
#include "uiutils/uiutils.h"
#include "uiutils/htmltipwindow.h"
#include "uiutils/htmllistboxex.h"
#include "uiutils/fixedsearchctrl.h"
#include "uiutils/colordlgex.h"
#include "imageutils/imageutils.h"
#include "core/wxcompat.h"

#include "fileutils/fileutils.h"
#include "richtextutils/richtextcontainer.h"
#include "richtextutils/richtextutils.h"
#include "thumbnail/cachedimagebrowser.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/inserturldialog.h"
#include "richtextutils/richtextautoreplace.h"
#include "richtextutils/richtextspecial.h"
#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtextimagefield.h"
#include "richtextutils/richtextdrawing.h"
#include "richtextutils/richtextdrawinginfo.h"
#endif
//#include "richtextutils/richtextspecial.h"
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
#include "richtextutils/richtextdropcapspage.h"
#endif
#include "richtextutils/richtexthtml_adv.h"

#ifdef wxHAVE_RICHTEXT2
#include "shortcuts/shortcuts.h"
#endif

#include "richtextutils/bitmaps/copy_small.xpm"
#include "richtextutils/bitmaps/paste_small.xpm"
#include "richtextutils/bitmaps/cut_small.xpm"
#include "richtextutils/bitmaps/undo_small.xpm"
#include "richtextutils/bitmaps/redo_small.xpm"

#include "richtextutils/bitmaps/bold_small.xpm"
#include "richtextutils/bitmaps/italic_small.xpm"
#include "richtextutils/bitmaps/underline_small.xpm"
#include "richtextutils/bitmaps/alignleft.xpm"
#include "richtextutils/bitmaps/alignright.xpm"
#include "richtextutils/bitmaps/centre.xpm"
#include "richtextutils/bitmaps/bulletlist.xpm"
#include "richtextutils/bitmaps/numberedlist.xpm"
#include "richtextutils/bitmaps/fontsel_16x16.xpm"
#include "richtextutils/bitmaps/singlespacing_small.xpm"
#include "richtextutils/bitmaps/halfspacing_small.xpm"
#include "richtextutils/bitmaps/doublespacing_small.xpm"
#include "richtextutils/bitmaps/indentless.xpm"
#include "richtextutils/bitmaps/indentmore.xpm"
#include "richtextutils/bitmaps/justify16x16.xpm"
#include "richtextutils/bitmaps/superscript16x16.xpm"
#include "richtextutils/bitmaps/subscript16x16.xpm"
#include "richtextutils/bitmaps/caps16x16.xpm"
#include "richtextutils/bitmaps/smallcaps16x16.xpm"
#include "richtextutils/bitmaps/strikethrough16x16.xpm"
//#include "richtextutils/bitmaps/table16x16.xpm"
//#include "richtextutils/bitmaps/textbox16x16.xpm"

#include "richtextutils/bitmaps/smallarrowleft.xpm"
#include "richtextutils/bitmaps/smallarrowright.xpm"

// Use normal variant on Mac so it doesn't clip the bitmaps
#define wxBitmapButton wxBitmapButtonEx

#if 0
wxString wxRichTextEditorContainerWindow::sm_imageDir;
wxRect wxRichTextEditorContainerWindow::sm_imageBrowserRect = wxRect(-1, -1, 400, 300);
int wxRichTextEditorContainerWindow::sm_imageBrowserSashSize = 180;
#endif

wxImageBrowserSettings* wxRichTextEditorContainerWindow::sm_localImageBrowserSettings(NULL);

wxArrayString wxRichTextEditorContainerWindow::sm_facenameCache;
bool wxRichTextEditorContainerWindow::sm_removeURLOnReset = true;
wxImageBrowserSettings* wxRichTextEditorContainerWindow::sm_imageBrowserSettings = NULL;
wxToolBarCustomisationManager* wxRichTextEditorContainerWindow::sm_toolbarCustomisationManager = NULL;
wxRichTextEditorCustomisations* wxRichTextEditorContainerWindow::sm_richTextEditorCustomisations = NULL;

/*
 * Rich text control file drop target
 */

class wxRichTextFileDropTarget: public wxFileDropTarget
{
public:
    wxRichTextFileDropTarget(wxRichTextEditorContainerWindow* containerWindow)
    {
        m_containerWindow = containerWindow;
    }

    wxRichTextEditorContainerWindow* m_containerWindow;

    virtual bool OnDropFiles(wxCoord x, wxCoord y, const wxArrayString& filenames);
};

/*
 * Rich text drop target
 */

bool wxRichTextFileDropTarget::OnDropFiles(wxCoord x, wxCoord y, const wxArrayString& filenames)
{
    if (filenames.GetCount() > 0)
    {
        size_t i;
        for (i = 0; i < filenames.GetCount(); i++)
        {
            wxString filename = filenames[i];

            // TODO: insert text or picture
            if (wxImageBlock::DetermineImageType(filename) != -1)
                m_containerWindow->InsertPicture(filename);
        }

        return true;

    }
    return false;
}

/*
 * wxRichTextEditorContainerWindow implementation
 */

IMPLEMENT_CLASS(wxRichTextEditorContainerWindow, wxEditorContainerWindow)

BEGIN_EVENT_TABLE(wxRichTextEditorContainerWindow, wxEditorContainerWindow)
    EVT_MENU(wxID_RICHTEXT_BOLD,                wxRichTextEditorContainerWindow::OnBold)
    EVT_MENU(wxID_RICHTEXT_ITALIC,              wxRichTextEditorContainerWindow::OnItalic)
    EVT_MENU(wxID_RICHTEXT_UNDERLINE,           wxRichTextEditorContainerWindow::OnUnderline)
    EVT_MENU(wxID_RICHTEXT_RESET_CHARACTER_STYLE, wxRichTextEditorContainerWindow::OnResetCharacterStyle)
    EVT_MENU(wxID_RICHTEXT_CLEAR_DIRECT_FORMATTING, wxRichTextEditorContainerWindow::OnClearDirectFormatting)

    EVT_MENU(wxID_RICHTEXT_SUPERSCRIPT,         wxRichTextEditorContainerWindow::OnSuperscript)
    EVT_MENU(wxID_RICHTEXT_SUBSCRIPT,           wxRichTextEditorContainerWindow::OnSubscript)
    EVT_MENU(wxID_RICHTEXT_CAPS,                wxRichTextEditorContainerWindow::OnCaps)
    EVT_MENU(wxID_RICHTEXT_SMALL_CAPS,          wxRichTextEditorContainerWindow::OnSmallCaps)
    EVT_MENU(wxID_RICHTEXT_STRIKETHROUGH,       wxRichTextEditorContainerWindow::OnStrikethrough)

    EVT_MENU(wxID_RICHTEXT_LEFT_ALIGN,          wxRichTextEditorContainerWindow::OnAlignLeft)
    EVT_MENU(wxID_RICHTEXT_RIGHT_ALIGN,         wxRichTextEditorContainerWindow::OnAlignRight)
    EVT_MENU(wxID_RICHTEXT_CENTRE_ALIGN,        wxRichTextEditorContainerWindow::OnAlignCentre)
    EVT_MENU(wxID_RICHTEXT_JUSTIFY,             wxRichTextEditorContainerWindow::OnJustify)

    EVT_MENU(wxID_RICHTEXT_INDENT_LESS,         wxRichTextEditorContainerWindow::OnIndentLess)
    EVT_MENU(wxID_RICHTEXT_INDENT_MORE,         wxRichTextEditorContainerWindow::OnIndentMore)

    EVT_MENU(wxID_RICHTEXT_PROMOTE,             wxRichTextEditorContainerWindow::OnPromote)
    EVT_MENU(wxID_RICHTEXT_DEMOTE,              wxRichTextEditorContainerWindow::OnDemote)

    EVT_MENU(wxID_RICHTEXT_RENUMBER,            wxRichTextEditorContainerWindow::OnRenumber)

    EVT_MENU(wxID_RICHTEXT_LINESPACING_SINGLE,  wxRichTextEditorContainerWindow::OnSingleLineSpacing)
    EVT_MENU(wxID_RICHTEXT_LINESPACING_HALF,    wxRichTextEditorContainerWindow::OnHalfLineSpacing)
    EVT_MENU(wxID_RICHTEXT_LINESPACING_DOUBLE,  wxRichTextEditorContainerWindow::OnDoubleLineSpacing)

    EVT_MENU(wxID_RICHTEXT_TEXT_COLOUR,         wxRichTextEditorContainerWindow::OnTextColour)
    EVT_MENU(wxID_RICHTEXT_BACKGROUND_COLOUR,  wxRichTextEditorContainerWindow::OnBackgroundColour)
    EVT_MENU(wxID_RICHTEXT_TEXT_PROPERTIES,     wxRichTextEditorContainerWindow::OnTextProperties)
    EVT_MENU(wxID_RICHTEXT_PARAGRAPH_PROPERTIES,wxRichTextEditorContainerWindow::OnParagraphProperties)
    EVT_MENU(wxID_RICHTEXT_BULLETED_LIST,       wxRichTextEditorContainerWindow::OnBulletedList)
    EVT_MENU(wxID_RICHTEXT_NUMBERED_LIST,       wxRichTextEditorContainerWindow::OnNumberedList)
    EVT_MENU(wxID_RICHTEXT_CLEAR_LIST,          wxRichTextEditorContainerWindow::OnClearList)
    EVT_MENU(wxID_RICHTEXT_INSERT_SYMBOL,       wxRichTextEditorContainerWindow::OnInsertSymbol)
    EVT_MENU(wxID_RICHTEXT_INSERT_URL,          wxRichTextEditorContainerWindow::OnInsertURL)
    EVT_MENU(wxID_RICHTEXT_INSERT_PICTURE,      wxRichTextEditorContainerWindow::OnInsertPicture)
    EVT_MENU(wxID_RICHTEXT_BULLETS_AND_NUMBERING,wxRichTextEditorContainerWindow::OnBulletsAndNumbering)

    EVT_MENU(wxID_RICHTEXT_CHOOSE_STYLE,        wxRichTextEditorContainerWindow::OnChooseStyle)
    EVT_MENU(wxID_RICHTEXT_EDIT_STYLES,        wxRichTextEditorContainerWindow::OnEditStyles)

    EVT_MENU(wxID_COPY,                         wxRichTextEditorContainerWindow::OnRedirectCommand)
    EVT_MENU(wxID_CUT,                          wxRichTextEditorContainerWindow::OnRedirectCommand)
    EVT_MENU(wxID_PASTE,                        wxRichTextEditorContainerWindow::OnRedirectCommand)
    EVT_MENU(wxID_UNDO,                         wxRichTextEditorContainerWindow::OnRedirectCommand)
    EVT_MENU(wxID_REDO,                         wxRichTextEditorContainerWindow::OnRedirectCommand)

    EVT_MENU(wxID_RICHTEXT_INSERT_PAGE_BREAK, wxRichTextEditorContainerWindow::OnInsertPageBreak)
    EVT_UPDATE_UI(wxID_RICHTEXT_INSERT_PAGE_BREAK, wxRichTextEditorContainerWindow::OnUpdateInsertPageBreak)

    EVT_FONTNAMEBOX(wxID_RICHTEXT_TEXT_FONT,    wxRichTextEditorContainerWindow::OnSelectTextFont)
    EVT_COMBOBOX(wxID_RICHTEXT_TEXT_SIZE,       wxRichTextEditorContainerWindow::OnSelectTextSize)
    EVT_TEXT_ENTER(wxID_RICHTEXT_TEXT_SIZE,     wxRichTextEditorContainerWindow::OnTextSizeReturn)

    EVT_UPDATE_UI(wxID_RICHTEXT_BOLD,           wxRichTextEditorContainerWindow::OnUpdateBold)
    EVT_UPDATE_UI(wxID_RICHTEXT_ITALIC,         wxRichTextEditorContainerWindow::OnUpdateItalic)
    EVT_UPDATE_UI(wxID_RICHTEXT_UNDERLINE,      wxRichTextEditorContainerWindow::OnUpdateUnderline)
    EVT_UPDATE_UI(wxID_RICHTEXT_RESET_CHARACTER_STYLE, wxRichTextEditorContainerWindow::OnUpdateResetCharacterStyle)
    EVT_UPDATE_UI(wxID_RICHTEXT_CLEAR_DIRECT_FORMATTING, wxRichTextEditorContainerWindow::OnUpdateClearDirectFormatting)

    EVT_UPDATE_UI(wxID_RICHTEXT_SUPERSCRIPT,    wxRichTextEditorContainerWindow::OnUpdateSuperscript)
    EVT_UPDATE_UI(wxID_RICHTEXT_SUBSCRIPT,      wxRichTextEditorContainerWindow::OnUpdateSubscript)
    EVT_UPDATE_UI(wxID_RICHTEXT_CAPS,           wxRichTextEditorContainerWindow::OnUpdateCaps)
    EVT_UPDATE_UI(wxID_RICHTEXT_SMALL_CAPS,     wxRichTextEditorContainerWindow::OnUpdateSmallCaps)
    EVT_UPDATE_UI(wxID_RICHTEXT_STRIKETHROUGH,  wxRichTextEditorContainerWindow::OnUpdateStrikethrough)

    EVT_UPDATE_UI(wxID_RICHTEXT_LEFT_ALIGN,     wxRichTextEditorContainerWindow::OnUpdateAlignLeft)
    EVT_UPDATE_UI(wxID_RICHTEXT_RIGHT_ALIGN,    wxRichTextEditorContainerWindow::OnUpdateAlignRight)
    EVT_UPDATE_UI(wxID_RICHTEXT_CENTRE_ALIGN,   wxRichTextEditorContainerWindow::OnUpdateAlignCentre)
    EVT_UPDATE_UI(wxID_RICHTEXT_JUSTIFY,        wxRichTextEditorContainerWindow::OnUpdateJustify)

    EVT_UPDATE_UI(wxID_RICHTEXT_INDENT_LESS,    wxRichTextEditorContainerWindow::OnUpdateIndentLess)
    EVT_UPDATE_UI(wxID_RICHTEXT_INDENT_MORE,    wxRichTextEditorContainerWindow::OnUpdateIndentMore)

    EVT_UPDATE_UI(wxID_RICHTEXT_PROMOTE,        wxRichTextEditorContainerWindow::OnUpdatePromote)
    EVT_UPDATE_UI(wxID_RICHTEXT_DEMOTE,         wxRichTextEditorContainerWindow::OnUpdateDemote)
    EVT_UPDATE_UI(wxID_RICHTEXT_RENUMBER,       wxRichTextEditorContainerWindow::OnUpdateRenumber)

    EVT_UPDATE_UI(wxID_RICHTEXT_LINESPACING_SINGLE,  wxRichTextEditorContainerWindow::OnUpdateSingleLineSpacing)
    EVT_UPDATE_UI(wxID_RICHTEXT_LINESPACING_HALF,    wxRichTextEditorContainerWindow::OnUpdateHalfLineSpacing)
    EVT_UPDATE_UI(wxID_RICHTEXT_LINESPACING_DOUBLE,  wxRichTextEditorContainerWindow::OnUpdateDoubleLineSpacing)

    EVT_UPDATE_UI(wxID_RICHTEXT_TEXT_COLOUR,    wxRichTextEditorContainerWindow::OnUpdateTextColour)
    EVT_UPDATE_UI(wxID_RICHTEXT_BACKGROUND_COLOUR,    wxRichTextEditorContainerWindow::OnUpdateBackgroundColour)
    EVT_UPDATE_UI(wxID_RICHTEXT_TEXT_PROPERTIES,wxRichTextEditorContainerWindow::OnUpdateTextProperties)
    EVT_UPDATE_UI(wxID_RICHTEXT_PARAGRAPH_PROPERTIES,wxRichTextEditorContainerWindow::OnUpdateParagraphProperties)
    EVT_UPDATE_UI(wxID_RICHTEXT_BULLETED_LIST,  wxRichTextEditorContainerWindow::OnUpdateBulletedList)
    EVT_UPDATE_UI(wxID_RICHTEXT_NUMBERED_LIST,  wxRichTextEditorContainerWindow::OnUpdateNumberedList)
    EVT_UPDATE_UI(wxID_RICHTEXT_CLEAR_LIST,     wxRichTextEditorContainerWindow::OnUpdateClearList)
    EVT_UPDATE_UI(wxID_RICHTEXT_INSERT_SYMBOL,  wxRichTextEditorContainerWindow::OnUpdateInsertSymbol)
    EVT_UPDATE_UI(wxID_RICHTEXT_INSERT_URL,     wxRichTextEditorContainerWindow::OnUpdateInsertURL)
    EVT_UPDATE_UI(wxID_RICHTEXT_INSERT_PICTURE, wxRichTextEditorContainerWindow::OnUpdateInsertPicture)
    EVT_UPDATE_UI(wxID_RICHTEXT_BULLETS_AND_NUMBERING,wxRichTextEditorContainerWindow::OnUpdateBulletsAndNumbering)

    EVT_UPDATE_UI(wxID_RICHTEXT_TEXT_FONT,      wxRichTextEditorContainerWindow::OnUpdateTextFont)
    EVT_UPDATE_UI(wxID_RICHTEXT_TEXT_SIZE,      wxRichTextEditorContainerWindow::OnUpdateTextSize)
    EVT_UPDATE_UI(wxID_RICHTEXT_STYLE,          wxRichTextEditorContainerWindow::OnUpdateTextStyle)

    EVT_UPDATE_UI(wxID_COPY,                    wxRichTextEditorContainerWindow::OnUpdateRedirectCommand)
    EVT_UPDATE_UI(wxID_CUT,                     wxRichTextEditorContainerWindow::OnUpdateRedirectCommand)
    EVT_UPDATE_UI(wxID_PASTE,                   wxRichTextEditorContainerWindow::OnUpdateRedirectCommand)

    EVT_UPDATE_UI(wxID_UNDO,                    wxRichTextEditorContainerWindow::OnUpdateRedirectCommand)
    EVT_UPDATE_UI(wxID_REDO,                    wxRichTextEditorContainerWindow::OnUpdateRedirectCommand)

    EVT_UPDATE_UI(wxID_RICHTEXT_CHOOSE_STYLE,   wxRichTextEditorContainerWindow::OnUpdateChooseStyle)
    // LEAK BELOW THIS

    EVT_UPDATE_UI(wxID_RICHTEXT_EDIT_STYLES,    wxRichTextEditorContainerWindow::OnUpdateEditStyles)

    EVT_RICHTEXT_STYLESHEET_CHANGED(wxID_ANY,   wxRichTextEditorContainerWindow::OnChangeStyleSheet)

    EVT_TEXT_URL(wxID_ANY,                      wxRichTextEditorContainerWindow::OnURL)

    EVT_MENU(wxID_RICHTEXT_EDITOR_FONT_MENU,        wxRichTextEditorContainerWindow::OnOverallFontMenu)
    EVT_UPDATE_UI(wxID_RICHTEXT_EDITOR_FONT_MENU,   wxRichTextEditorContainerWindow::OnUpdateOverallFontMenu)

    EVT_MENU(wxID_RICHTEXT_EDITOR_FONT_LARGER,      wxRichTextEditorContainerWindow::OnOverallFontLarger)
    EVT_MENU(wxID_RICHTEXT_EDITOR_FONT_SMALLER,     wxRichTextEditorContainerWindow::OnOverallFontSmaller)
    EVT_MENU(wxID_RICHTEXT_EDITOR_FONT_MORE,        wxRichTextEditorContainerWindow::OnOverallFontMore)

    EVT_UPDATE_UI(wxID_RICHTEXT_EDITOR_FONT_LARGER, wxRichTextEditorContainerWindow::OnUpdateOverallFontLarger)
    EVT_UPDATE_UI(wxID_RICHTEXT_EDITOR_FONT_SMALLER, wxRichTextEditorContainerWindow::OnUpdateOverallFontSmaller)
    EVT_UPDATE_UI(wxID_RICHTEXT_EDITOR_FONT_MORE,   wxRichTextEditorContainerWindow::OnUpdateOverallFontMore)

    EVT_MENU(wxID_RICHTEXT_SPEAK_SELECTION,         wxRichTextEditorContainerWindow::OnSpeakSelection)
    EVT_UPDATE_UI(wxID_RICHTEXT_SPEAK_SELECTION,    wxRichTextEditorContainerWindow::OnUpdateSpeakSelection)

    EVT_CONTEXT_MENU(wxRichTextEditorContainerWindow::OnContextMenu)
    EVT_MENU(wxID_RICHTEXT_CONTAINER_PROPERTIES,    wxRichTextEditorContainerWindow::OnEditorSizeProperties)

#ifdef wxHAVE_RICHTEXT2
    EVT_MENU(wxID_RICHTEXT_INSERT_TEXT_BOX,         wxRichTextEditorContainerWindow::OnInsertTextBox)
    EVT_UPDATE_UI(wxID_RICHTEXT_INSERT_TEXT_BOX,    wxRichTextEditorContainerWindow::OnUpdateInsertTextBox)
#endif

    END_EVENT_TABLE()

wxRichTextEditorContainerWindow::wxRichTextEditorContainerWindow(wxImageCache* imageCache, wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style, int extraStyle)
{
    Init();
    Create(imageCache, parent, id, pos, size, style);
}

wxRichTextEditorContainerWindow::wxRichTextEditorContainerWindow(const wxString& toolbarName, wxImageCache* imageCache, wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style, int extraStyle)
{
    Init();
    SetToolBarName(toolbarName);
    Create(imageCache, parent, id, pos, size, style);
}

bool wxRichTextEditorContainerWindow::Create(wxImageCache* imageCache, wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style, int extraStyle)
{
    SetImageCache(imageCache);

    wxEditorContainerWindow::Create(parent, id, pos, size, style, extraStyle);
    
    // Accelerators
    wxAcceleratorEntry entries[10];

    entries[0].Set(wxACCEL_CMD,   (int) 'B',       wxID_RICHTEXT_BOLD);
    entries[1].Set(wxACCEL_CMD,   (int) 'U',       wxID_RICHTEXT_UNDERLINE);
    entries[2].Set(wxACCEL_CMD,   (int) 'I',       wxID_RICHTEXT_ITALIC);

    wxAcceleratorTable accel(3, entries);
    SetAcceleratorTable(accel);

    SetAppropriateContentBorderStyleAndColour();

    return true;
}

wxRichTextEditorContainerWindow::~wxRichTextEditorContainerWindow()
{
    m_toolBar = NULL;
    m_richTextCtrl = NULL;
    m_styleComboCtrl = NULL;
    m_pointSizeComboBox = NULL;
    m_facenameComboBox = NULL;
}

void wxRichTextEditorContainerWindow::Init()
{
    m_isPrimaryContainer = true;
    m_primaryContainer = NULL;
    m_secondaryContainer = NULL;
    m_toolBar = NULL;
    m_richTextCtrl = NULL;
    m_styleComboCtrl = NULL;
    m_editorEnabled = true;
    m_pointSizeComboBox = NULL;
    m_facenameComboBox = NULL;
    //m_imageCache = NULL;
    m_useAutoStyles = true;
    m_fontSizeIncrement = 0;
    m_formattingOptions = 0;
}

void wxRichTextEditorContainerWindow::AddDropTarget()
{
    if (GetRichTextCtrl() && !GetRichTextCtrl()->GetDropTarget())
    {
        GetRichTextCtrl()->SetDropTarget(new wxRichTextFileDropTarget(this));
    }
}

/// Recreate the toolbars with the current settings
void wxRichTextEditorContainerWindow::RefreshToolbar(wxToolBarCustomisationInfo* info, int toolbarStyle)
{
    CreateStandardToolBar(info, NULL, toolbarStyle);
    Update();
}

/// Show or hide the toolbar
void wxRichTextEditorContainerWindow::UpdateVisibility(wxToolBarCustomisationInfo* info)
{
    if (m_toolBar)
    {
        m_toolBar->Show(info->IsToolBarEnabled());
        Refresh();
        Update();
    }
}

/// Recreate the toolbars with the current settings
void wxRichTextEditorContainerWindow::RefreshToolbars(int toolbarStyle)
{
    wxASSERT(sm_toolbarCustomisationManager != NULL);
    if (sm_toolbarCustomisationManager)
    {
        wxToolBarCustomisationInfo* info = sm_toolbarCustomisationManager->Find(GetToolBarName());
        if (info)
            RefreshToolbar(info, toolbarStyle);
    }
}

/// Show or hide the toolbar
void wxRichTextEditorContainerWindow::UpdateVisibility()
{
    wxASSERT(sm_toolbarCustomisationManager != NULL);
    if (sm_toolbarCustomisationManager)
    {
        wxToolBarCustomisationInfo* info = sm_toolbarCustomisationManager->Find(GetToolBarName());
        if (info)
            wxRichTextEditorContainerWindow::UpdateVisibility(info);
    }
}

#if wxCHECK_VERSION(3,0,0)
#define wxTOOLBAR_ART(oldName, newName) wxBitmapPack(newName, wxBitmapPackItem::Type_Art, 24, 32, 48, 64, 128)
#else
#define wxTOOLBAR_ART(oldName, newName) wxBitmap(oldName)
#endif

/// Create standard customisation
bool wxRichTextEditorContainerWindow::CreateCustomisation(wxToolBarCustomisationInfo* info)
{
    // Clipboard commands

    info->AddButton(wxID_CUT,                       wxTRANSLATE("Cut"),        wxEmptyString, wxTOOLBAR_ART(cut_small_xpm, wxART_CUT));
    info->AddButton(wxID_COPY,                      wxTRANSLATE("Copy"),       wxEmptyString, wxTOOLBAR_ART(copy_small_xpm, wxART_COPY));
    info->AddButton(wxID_PASTE,                     wxTRANSLATE("Paste"),      wxEmptyString, wxTOOLBAR_ART(paste_small_xpm, wxART_PASTE));
    info->AddSeparator();

    // Undo/redo

    info->AddButton(wxID_UNDO,                      wxTRANSLATE("Undo"),       wxEmptyString, wxTOOLBAR_ART(undo_small_xpm, wxART_UNDO));
    info->AddButton(wxID_REDO,                      wxTRANSLATE("Redo"),       wxEmptyString, wxTOOLBAR_ART(redo_small_xpm, wxART_REDO));
    info->AddSeparator();

    // Font styling

    info->AddCheckButton(wxID_RICHTEXT_BOLD,        wxTRANSLATE("Bold"),       wxEmptyString, wxTOOLBAR_ART(bold_small_xpm, wxART_RICHTEXT_BOLD));
    info->AddCheckButton(wxID_RICHTEXT_ITALIC,      wxTRANSLATE("Italic"),     wxEmptyString, wxTOOLBAR_ART(italic_small_xpm, wxART_RICHTEXT_ITALIC));
    info->AddCheckButton(wxID_RICHTEXT_UNDERLINE,   wxTRANSLATE("Underline"),  wxEmptyString, wxTOOLBAR_ART(underline_small_xpm, wxART_RICHTEXT_UNDERLINE));
    info->AddButton(wxID_RICHTEXT_TEXT_PROPERTIES,  wxTRANSLATE("Font"),       wxEmptyString, wxTOOLBAR_ART(fontsel_16x16_xpm, wxART_RICHTEXT_TEXT_PROPERTIES));
    info->AddSeparator();

    // Superscript/subscript

    info->AddCheckButton(wxID_RICHTEXT_SUPERSCRIPT, wxTRANSLATE("Superscript"), wxEmptyString, wxTOOLBAR_ART(superscript16x16_xpm, wxART_RICHTEXT_SUPERSCRIPT)).Enable(false);
    info->AddCheckButton(wxID_RICHTEXT_SUBSCRIPT,   wxTRANSLATE("Subscript"),   wxEmptyString, wxTOOLBAR_ART(subscript16x16_xpm, wxART_RICHTEXT_SUBSCRIPT)).Enable(false);
    info->AddCheckButton(wxID_RICHTEXT_CAPS,        wxTRANSLATE("Capitals"),    wxEmptyString, wxTOOLBAR_ART(caps16x16_xpm, wxART_RICHTEXT_CAPS)).Enable(false);
    info->AddCheckButton(wxID_RICHTEXT_SMALL_CAPS,  wxTRANSLATE("Small Capitals"),wxEmptyString, wxTOOLBAR_ART(smallcaps16x16_xpm, wxART_RICHTEXT_SMALL_CAPS)).Enable(false);
    info->AddCheckButton(wxID_RICHTEXT_STRIKETHROUGH,wxTRANSLATE("Strikethrough"), wxEmptyString, wxTOOLBAR_ART(strikethrough16x16_xpm, wxART_RICHTEXT_STRIKETHROUGH)).Enable(false);

    // Paragraph formatting

    info->AddCheckButton(wxID_RICHTEXT_LEFT_ALIGN,  wxTRANSLATE("Left justify text"),wxEmptyString, wxTOOLBAR_ART(alignleft_xpm, wxART_RICHTEXT_LEFT_ALIGN));
    info->AddCheckButton(wxID_RICHTEXT_CENTRE_ALIGN,wxTRANSLATE("Centre"),      wxEmptyString, wxTOOLBAR_ART(centre_xpm, wxART_RICHTEXT_CENTRE_ALIGN));
    info->AddCheckButton(wxID_RICHTEXT_RIGHT_ALIGN, wxTRANSLATE("Right justify text"),wxEmptyString, wxTOOLBAR_ART(alignright_xpm, wxART_RICHTEXT_RIGHT_ALIGN));
    info->AddCheckButton(wxID_RICHTEXT_JUSTIFY,     wxTRANSLATE("Justify text"),wxEmptyString, wxTOOLBAR_ART(justify16x16_xpm, wxART_RICHTEXT_JUSTIFY));

    info->AddSeparator();

    info->AddCheckButton(wxID_RICHTEXT_LINESPACING_SINGLE,  wxTRANSLATE("Single line spacing"),wxEmptyString, wxTOOLBAR_ART(singlespacing_small_xpm, wxART_RICHTEXT_LINESPACING_SINGLE)).Enable(false);
    info->AddCheckButton(wxID_RICHTEXT_LINESPACING_HALF,    wxTRANSLATE("One and a half line spacing"),wxEmptyString, wxTOOLBAR_ART(halfspacing_small_xpm, wxART_RICHTEXT_LINESPACING_HALF)).Enable(false);
    info->AddCheckButton(wxID_RICHTEXT_LINESPACING_DOUBLE,  wxTRANSLATE("Double line spacing"),wxEmptyString, wxTOOLBAR_ART(doublespacing_small_xpm, wxART_RICHTEXT_LINESPACING_DOUBLE)).Enable(false);

    info->AddSeparator();

    info->AddButton(wxID_RICHTEXT_INDENT_LESS,      wxTRANSLATE("Indent less"), wxEmptyString, wxTOOLBAR_ART(indentless_xpm, wxART_RICHTEXT_INDENT_LESS));
    info->AddButton(wxID_RICHTEXT_INDENT_MORE,      wxTRANSLATE("Indent more"), wxEmptyString, wxTOOLBAR_ART(indentmore_xpm, wxART_RICHTEXT_INDENT_MORE));
    info->AddSeparator();

    // Lists

    info->AddCheckButton(wxID_RICHTEXT_BULLETED_LIST,wxTRANSLATE("Bulleted list"),wxEmptyString, wxTOOLBAR_ART(bulletlist_xpm, wxART_RICHTEXT_BULLETED_LIST));
    info->AddCheckButton(wxID_RICHTEXT_NUMBERED_LIST,wxTRANSLATE("Numbered list"),wxEmptyString, wxTOOLBAR_ART(numberedlist_xpm, wxART_RICHTEXT_NUMBERED_LIST));
    info->AddSeparator();

    info->AddControl(wxID_RICHTEXT_STYLE,            wxTRANSLATE("Style"));
    info->AddControl(wxID_RICHTEXT_TEXT_SIZE,        wxTRANSLATE("Text size"));
    info->AddControl(wxID_RICHTEXT_TEXT_FONT,        wxTRANSLATE("Font"));

    return true;
}

/// Create and add standard toolbar. If already exists, delete tools.
bool wxRichTextEditorContainerWindow::CreateStandardToolBar(wxToolBarCustomisationInfo* info, wxBestCustomisableToolBar* toolBar, int toolbarStyle)
{
    if (m_toolBar && toolBar && (m_toolBar != toolBar))
    {
        RemoveToolBar(m_toolBar);
        m_toolBar = NULL;
    }
    
    if (toolBar)
        m_toolBar = toolBar;

    if (!m_toolBar)
    {
        wxSystemOptions::SetOption(wxT("mac.toolbar.no-native"), 1);
        
#if BESTCUSTOMISABLETOOLBAR_ISAUI
        toolbarStyle = wxAUI_TB_HORZ_LAYOUT;
#endif

        wxBestCustomisableToolBar* tb = new wxBestCustomisableToolBar(this, -1, wxPoint(0, 0), wxDefaultSize, toolbarStyle);
        tb->SetCustomisationName(info->GetName());

        m_toolBar = tb;

        wxSystemOptions::SetOption(wxT("mac.toolbar.no-native"), 0);
    }
    else
    {
        m_toolBar->ClearTools();
#if BESTCUSTOMISABLETOOLBAR_ISAUI
        m_toolBar->DestroyChildren();
#endif
        m_styleComboCtrl = NULL;
        m_pointSizeComboBox = NULL;
        m_facenameComboBox = NULL;
    }

    m_toolBar->SetToolBitmapSize(info->DetermineToolBitmapSize(wxSize(16,16), m_toolBar));

    UIUtilities::SetStandardWindowVariant(m_toolBar);

    wxStopWatch sw;

    CreateTools(m_toolBar, info);
    m_toolBar->Realize();

    // IMPORTANT
    // On Mac, the style combo control is a pixel too low.
    // Our modified 2.8 toolbar.cpp has code to stop it being
    // repositioned if we've customised the y position. Need to
    // consider adding this to 2.8 and 2.9 SVN.
#ifdef __WXMAC__
    if (m_styleComboCtrl)
    {
        wxPoint pt = m_styleComboCtrl->GetPosition();
        pt.y -= 1;
        m_styleComboCtrl->Move(pt);
    }
    // After changes to wxMac combo box positioning in small variant, also need to adjust comboboxes
    if (m_pointSizeComboBox)
    {
        wxPoint pt = m_pointSizeComboBox->GetPosition();
        pt.y -= 1;
        m_pointSizeComboBox->Move(pt);
    }
    if (m_facenameComboBox)
    {
        wxPoint pt = m_facenameComboBox->GetPosition();
        pt.y -= 1;
        m_facenameComboBox->Move(pt);
    }
#endif
    //wxLogDebug(wxT("Richtext toolbar creation took %ld ms."), sw.Time());

    AddToolBar(m_toolBar);

    if (!info->IsToolBarEnabled())
        m_toolBar->Show(false);
    
    Update();

    //wxLogDebug(wxT("Richtext toolbar creation after Update took %ld ms."), sw.Time());

    return true;
}

/// Create standard toolbar items
bool wxRichTextEditorContainerWindow::CreateTools(wxBestCustomisableToolBar* toolBar, wxToolBarCustomisationInfo* info)
{
    // Iterate through the _enabled_ items in the toolbar
    info->Reset(toolBar);
    while (info->GetNextItem())
    {
        const wxToolBarCustomisationInfoItem& item = info->GetCurrentItem();
        if (item.IsButton())
        {
            info->CreateTool();
        }
        else if (item.IsControl())
        {
            CreateControl(toolBar, info, item);
        }
    }
    return true;
}

// Not used
#if 0
/// Set the style sheet and update the style combobox
void wxRichTextEditorContainerWindow::SetStyleSheet(wxRichTextStyleSheet* sheet)
{   
    if (GetRichTextCtrl())
    {
        // Do we have any occurrences where this is not true?
        wxASSERT(GetRichTextCtrl()->GetStyleSheet() == sheet);

        GetRichTextCtrl()->SetStyleSheet(sheet);
        
        if (m_styleComboCtrl)
            m_styleComboCtrl->SetStyleSheet(sheet);

        // Update the style combo, and any other style UI
        UpdateStyleUI(sheet);
    }
}
#endif

/// Update the style combobox
void wxRichTextEditorContainerWindow::UpdateStyleCombo(wxRichTextStyleSheet* sheet)
{
    UpdateStyleUI(sheet);
}

// Returns a suitable size for the given control
wxSize wxRichTextEditorContainerWindow::GetControlSize(wxWindowID id)
{
    if (sm_richTextEditorCustomisations)
        return sm_richTextEditorCustomisations->GetControlSize(this, id);
    else
    {
        if (id == wxID_RICHTEXT_STYLE)
            return wxSize(160, -1);
        else if (id == wxID_RICHTEXT_TEXT_SIZE)
#ifdef __WXGTK__
            // Fonts tend to be chunkier on Linux
            return wxSize(80, -1);
#else
        return wxSize(50, -1);
#endif
        else if (id == wxID_RICHTEXT_TEXT_FONT)
            return wxSize(170, -1);
        else
        {
            wxASSERT(false);
            return wxSize(100, -1);
        }
    }
}

/// Create a control: override to create further controls
bool wxRichTextEditorContainerWindow::CreateControl(wxBestCustomisableToolBar* toolBar, wxToolBarCustomisationInfo* info, const wxToolBarCustomisationInfoItem& item)
{
    if (item.GetId() == wxID_RICHTEXT_STYLE)
    {
#if wxRICHTEXT_USE_STYLE_COMBOBOX
        m_styleComboCtrl = new wxRichTextStyleComboBox(toolBar, wxID_RICHTEXT_STYLE, wxDefaultPosition, GetControlSize(item.GetId()),
            wxCB_READONLY);
#else
        m_styleComboCtrl = new wxRichTextStyleComboCtrl(toolBar, wxID_RICHTEXT_STYLE, wxDefaultPosition, GetControlSize(item.GetId()),
            wxCB_READONLY);
#endif
        info->CreateTool(m_styleComboCtrl);
        
        if (GetRichTextCtrl())
        {
            GetRichTextCtrl()->SetStyleSheet(GetRichTextCtrl()->GetStyleSheet());
            
            m_styleComboCtrl->SetStyleSheet(GetRichTextCtrl()->GetStyleSheet());
            m_styleComboCtrl->SetRichTextCtrl(GetRichTextCtrl());

            m_styleComboCtrl->SetToolTip(item.GetShortHelp());
            m_styleComboCtrl->SetHelpText(item.GetShortHelp());
        }

        return true;
    }
    else if (item.GetId() == wxID_RICHTEXT_TEXT_SIZE)
    {
        // Create a combobox for point size
#ifdef wxHAVE_RICHTEXT2
        m_pointSizeComboBox = new wxRichTextFontSizeComboBox(toolBar, wxID_RICHTEXT_TEXT_SIZE,
            wxPoint(-1,1), GetControlSize(item.GetId()), wxTE_PROCESS_ENTER);
        info->CreateTool(m_pointSizeComboBox);
#else
        int maxPointSize = 30;
        m_pointSizeComboBox = new wxComboBox(toolBar, wxID_RICHTEXT_TEXT_SIZE,
            wxEmptyString, wxPoint(-1,1), GetControlSize(item.GetId()), 0, (wxString*) NULL, wxCB_READONLY);
        info->CreateTool(m_pointSizeComboBox);

        m_pointSizeComboBox->Freeze();
        int i;
        wxString str;
        for (i = 5; i <= maxPointSize; i++)
        {
            str.Printf(_T("%d"), i);
            m_pointSizeComboBox->Append(str);
        }
        m_pointSizeComboBox->Thaw();
        
        m_pointSizeComboBox->SetSelection(10 - 1);
#endif

        m_pointSizeComboBox->SetToolTip(item.GetShortHelp());
        m_pointSizeComboBox->SetHelpText(item.GetShortHelp());
        return true;
    }
    else if (item.GetId() == wxID_RICHTEXT_TEXT_FONT)
    {
        // Init the facename combobox.
        // NB: the height is not used in MSW. It's not even used for the list height,
        // so there's no way of specifying that. It seems that to get a decent
        // scrolling list height, you need to create the combobox with no strings,
        // then append them.
        UpdateFacenameCache();

        wxArrayString faceNames = GetFacenameCache();

        int fontNameY = 1;

#if defined(wxHAVE_RICHTEXT2) && defined(__WXMAC__)
        fontNameY = 0;
#endif

        m_facenameComboBox = new wxRichTextFontNameComboBox(toolBar, wxID_RICHTEXT_TEXT_FONT,
            wxEmptyString, wxPoint(-1, fontNameY), GetControlSize(item.GetId()), wxArrayString(), wxCB_READONLY);
        info->CreateTool(m_facenameComboBox);

        m_facenameComboBox->Freeze();
        m_facenameComboBox->Append(faceNames);
        m_facenameComboBox->Thaw();
        m_facenameComboBox->SetSelection(0);

        m_facenameComboBox->SetToolTip(item.GetShortHelp());
        m_facenameComboBox->SetHelpText(item.GetShortHelp());

        return true;
    }    
    
    return false;
}

// Is a bulleted list selected?
bool wxRichTextEditorContainerWindow::IsSelectionBulletList() const
{
    wxRichTextRange range = GetSelectionOrParagraphRange();
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxRichTextAttr attr;
#else
    wxTextAttrEx attr;
#endif
    if (RichTextUtilities::GetFocusObject(GetRichTextCtrl())->GetStyleForRange(range.ToInternal(), attr))
    {
        if (attr.GetBulletStyle() & (wxTEXT_ATTR_BULLET_STYLE_SYMBOL |
                                     wxTEXT_ATTR_BULLET_STYLE_BITMAP |
                                     wxTEXT_ATTR_BULLET_STYLE_STANDARD))
        {
            return true;
        }
    }

    return false;
}

// Is a numbered list selected?
bool wxRichTextEditorContainerWindow::IsSelectionNumberedList() const
{
    wxRichTextRange range = GetSelectionOrParagraphRange();

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxRichTextAttr attr;
    if (GetRichTextCtrl()->GetFocusObject()->GetStyleForRange(range.ToInternal(), attr))
#else
    wxTextAttrEx attr;
    if (GetRichTextCtrl()->GetBuffer().GetStyleForRange(range.ToInternal(), attr))
#endif
    {
        if (attr.GetBulletStyle() & (wxTEXT_ATTR_BULLET_STYLE_ARABIC |
                                     wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER |
                                     wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER |
                                     wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER |
                                     wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER))
        {
            return true;
        }
    }
    return false;
}

// Is a list selected?
bool wxRichTextEditorContainerWindow::IsSelectionList() const
{
    wxRichTextRange range = GetSelectionOrParagraphRange();

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxRichTextAttr attr;
    if (GetRichTextCtrl()->GetFocusObject()->GetStyleForRange(range.ToInternal(), attr))
#else
    wxTextAttrEx attr;
    if (GetRichTextCtrl()->GetBuffer().GetStyleForRange(range.ToInternal(), attr))
#endif
    {
        // TODO: what if the list style names are different? Need to check at least one
        // paragraph in the range has a list style name.
        if (attr.HasListStyleName())
        {
            return true;
        }
    }
    wxRichTextParagraph* para = RichTextUtilities::GetParagraphAtPositionSafe(GetRichTextCtrl(), GetRichTextCtrl()->GetInsertionPoint());
    if (para && para->GetAttributes().HasListStyleName())
        return true;

    return false;
}

/// Apply style to caret position or selection

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
void wxRichTextEditorContainerWindow::ApplyStyleToSelection(const wxTextAttrEx& attr, bool removeStyle, bool forceParagraphStyle)
{
    wxRichTextAdvancedAttr advancedAttr;
    return ApplyStyleToSelection(attr, advancedAttr, removeStyle, forceParagraphStyle);
}
#endif

void wxRichTextEditorContainerWindow::ApplyStyleToSelection(const wxTextAttrEx& attr,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                                            const wxRichTextAdvancedAttr& advancedAttr,
#endif
                                                            bool removeStyle, bool forceParagraphStyle)
{
    if (!GetEditorEnabled() || !GetRichTextCtrl())
        return;

    wxRichTextAttr attr2(attr);
    if (GetUseAutomaticStyles())
    {
        // JACS: 2020-11-11
        GetRichTextCtrl()->Freeze();

        wxAutomaticStylesHelper helper(GetRichTextCtrl());

        int style = wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_OPTIMIZE;
        if (forceParagraphStyle || attr2.IsParagraphStyle())
            style |= wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY;
        else
            style |= wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY;

        if (attr2.HasParagraphStyleName() || attr2.HasListStyleName() || attr2.HasCharacterStyleName() ||
            (attr.IsDefault()
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            && advancedAttr.IsDefault()
#endif
            ))
        {
            style |= wxRICHTEXT_SETSTYLE_RESET;
        }
        
        if (removeStyle)
            style |= wxRICHTEXT_SETSTYLE_REMOVE;
        
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        helper.ApplyToSelection(attr2, advancedAttr, style);
#else
        helper.ApplyToSelection(attr2, style);
#endif
        // JACS: 2020-11-11
        GetRichTextCtrl()->Thaw();
    }
    else
    {
        wxRichTextRange range(GetRichTextCtrl()->GetInsertionPoint(), GetRichTextCtrl()->GetInsertionPoint());
        if (GetRichTextCtrl()->HasSelection())
            range = GetRichTextCtrl()->GetSelectionRange();
        
        GetRichTextCtrl()->SetStyle(range, attr2);
    }
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
void wxRichTextEditorContainerWindow::ApplyStyleToSelection(const wxRichTextRange& range, const wxTextAttrEx& attr, bool removeStyle, bool forceParagraphStyle)
{
    wxRichTextAdvancedAttr advancedAttr;
    ApplyStyleToSelection(range, attr, advancedAttr, removeStyle, forceParagraphStyle);
}
#endif

void wxRichTextEditorContainerWindow::ApplyStyleToSelection(const wxRichTextRange& range, const wxTextAttrEx& attr,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                                            const wxRichTextAdvancedAttr& advancedAttr,
#endif
                                                            bool removeStyle, bool forceParagraphStyle)
{
    wxRichTextAttr attr2(attr);

    if (GetUseAutomaticStyles())
    {
        // JACS: 2020-11-11
        GetRichTextCtrl()->Freeze();

        wxAutomaticStylesHelper helper(GetRichTextCtrl());

        int style = wxRICHTEXT_SETSTYLE_WITH_UNDO;
        if (forceParagraphStyle || attr2.IsParagraphStyle())
            style |= wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY;
        else
            style |= wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY;
        
        if (attr2.HasParagraphStyleName() || attr2.HasListStyleName() || attr2.HasCharacterStyleName())
            style |= wxRICHTEXT_SETSTYLE_RESET;

        if (removeStyle)
            style |= wxRICHTEXT_SETSTYLE_REMOVE;
        
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        helper.ApplyToSelection(range, attr2, advancedAttr, style);
#else
        helper.ApplyToSelection(range, attr2, style);
#endif

        // JACS: 2020-11-11
        GetRichTextCtrl()->Thaw();
    }
    else
    {
        GetRichTextCtrl()->SetStyle(range, attr2);
    }
}

/// Replace for wxRichTextCtrl's SetAndShowDefaultStyle, that takes into account
/// named styles
bool wxRichTextEditorContainerWindow::SetAndShowDefaultStyle(const wxRichTextAttr& attr)
{
    if (GetUseAutomaticStyles())
    {
        wxAutomaticStylesHelper helper(GetRichTextCtrl());
        
        helper.SetAndShowDefaultStyle(attr);
    }
    else
    {
        GetRichTextCtrl()->SetAndShowDefaultStyle(attr);
    }

    return true;
}

void wxRichTextEditorContainerWindow::OnBold(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        // Can't do this, unfortunately, because if underlying paragraph has the
        // style, it means we can't override it with normal.
#if 0
        wxRichTextAttr attr;
        if (GetRichTextCtrl()->IsSelectionBold())
        {
            attr.SetFontWeight(wxFONTWEIGHT_BOLD);
            ApplyStyleToSelection(attr, true /* remove */);
        }
        else if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
        {
            attr.SetFontWeight(wxFONTWEIGHT_BOLD);
            ApplyStyleToSelection(attr);
        }
        else
        {
            attr.SetFontWeight(GetRichTextCtrl()->IsSelectionBold() ? wxFONTWEIGHT_NORMAL : wxFONTWEIGHT_BOLD);
            SetAndShowDefaultStyle(attr);
        }
#else
        wxRichTextAttr attr;
        attr.SetFontWeight(GetRichTextCtrl()->IsSelectionBold() ? wxFONTWEIGHT_NORMAL : wxFONTWEIGHT_BOLD);

        if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
            ApplyStyleToSelection(attr);
        else
            SetAndShowDefaultStyle(attr);
#endif
    }
}

void wxRichTextEditorContainerWindow::OnItalic(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        // Can't do this, unfortunately, because if underlying paragraph has the
        // style, it means we can't override it with normal.
#if 0
        wxRichTextAttr attr;
        if (GetRichTextCtrl()->IsSelectionItalics())
        {
            attr.SetFontStyle(wxFONTSTYLE_ITALIC);
            ApplyStyleToSelection(attr, true /* remove */);
        }
        else if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
        {
            attr.SetFontStyle(wxFONTSTYLE_ITALIC);
            ApplyStyleToSelection(attr);
        }
        else
        {
            attr.SetFontStyle(GetRichTextCtrl()->IsSelectionItalics() ? wxFONTSTYLE_NORMAL : wxFONTSTYLE_ITALIC);
            SetAndShowDefaultStyle(attr);
        }
#else
        wxRichTextAttr attr;
        attr.SetFontStyle(GetRichTextCtrl()->IsSelectionItalics() ? wxFONTSTYLE_NORMAL : wxFONTSTYLE_ITALIC);

        if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
            ApplyStyleToSelection(attr);
        else
            SetAndShowDefaultStyle(attr);
#endif
    }
}

void wxRichTextEditorContainerWindow::OnUnderline(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        // GetRichTextCtrl()->ApplyUnderlineToSelection();
        wxRichTextAttr attr;
        attr.SetFontUnderlined(!GetRichTextCtrl()->IsSelectionUnderlined());

        if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
            ApplyStyleToSelection(attr);
        else
            SetAndShowDefaultStyle(attr);
    }
}

void wxRichTextEditorContainerWindow::OnSuperscript(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        wxRichTextAttr attr;
        attr.SetTextEffects(wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
        attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
        attr.SetFlags(wxTEXT_ATTR_EFFECTS);
        
        if (GetRichTextCtrl()->IsSelectionSuperscript())
        {
            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
                ApplyStyleToSelection(attr, true /* remove */);
            else
            {
                // We have the associated flag, but indicate that we're removing the text effect.
                attr.SetTextEffects(0);
                SetAndShowDefaultStyle(attr);
            }
        }
        else
        {
            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
            {
                if (GetRichTextCtrl()->IsSelectionSubscript())
                {
                    wxRichTextAttr attr2;
                    attr2.SetTextEffects(wxTEXT_ATTR_EFFECT_SUBSCRIPT);
                    attr2.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SUBSCRIPT);
                    attr2.SetFlags(wxTEXT_ATTR_EFFECTS);
                    ApplyStyleToSelection(attr2, true /* remove */);
                }

                ApplyStyleToSelection(attr);
            }
            else
                SetAndShowDefaultStyle(attr);
        }
    }
}

void wxRichTextEditorContainerWindow::OnSubscript(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        wxRichTextAttr attr;
        attr.SetTextEffects(wxTEXT_ATTR_EFFECT_SUBSCRIPT);
        attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SUBSCRIPT);
        attr.SetFlags(wxTEXT_ATTR_EFFECTS);

        if (GetRichTextCtrl()->IsSelectionSubscript())
        {
            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
                ApplyStyleToSelection(attr, true /* remove */);
            else
            {
                // We have the associated flag, but indicate that we're removing the text effect.
                attr.SetTextEffects(0);
                SetAndShowDefaultStyle(attr);
            }
        }
        else
        {
            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
            {
                if (GetRichTextCtrl()->IsSelectionSuperscript())
                {
                    wxRichTextAttr attr2;
                    attr2.SetTextEffects(wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
                    attr2.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
                    attr2.SetFlags(wxTEXT_ATTR_EFFECTS);
                    ApplyStyleToSelection(attr2, true /* remove */);
                }

                ApplyStyleToSelection(attr);
            }
            else
                SetAndShowDefaultStyle(attr);
        }
    }
}

void wxRichTextEditorContainerWindow::OnCaps(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        wxRichTextAttr attr;
        attr.SetTextEffects(wxTEXT_ATTR_EFFECT_CAPITALS);
        attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_CAPITALS);
        attr.SetFlags(wxTEXT_ATTR_EFFECTS);

        if (GetRichTextCtrl()->IsSelectionCaps())
        {
            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
                ApplyStyleToSelection(attr, true /* remove */);
            else
            {
                // We have the associated flag, but indicate that we're removing the text effect.
                attr.SetTextEffects(0);
                SetAndShowDefaultStyle(attr);
            }
        }
        else
        {
            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
            {
                if (GetRichTextCtrl()->IsSelectionCaps())
                {
                    wxRichTextAttr attr2;
                    attr2.SetTextEffects(wxTEXT_ATTR_EFFECT_CAPITALS);
                    attr2.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_CAPITALS);
                    attr2.SetFlags(wxTEXT_ATTR_EFFECTS);
                    ApplyStyleToSelection(attr2, true /* remove */);
                }

                ApplyStyleToSelection(attr);
            }
            else
                SetAndShowDefaultStyle(attr);
        }
    }
}

void wxRichTextEditorContainerWindow::OnSmallCaps(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        wxRichTextAttr attr;
        attr.SetTextEffects(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
        attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
        attr.SetFlags(wxTEXT_ATTR_EFFECTS);

        if (GetRichTextCtrl()->IsSelectionSmallCaps())
        {
            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
                ApplyStyleToSelection(attr, true /* remove */);
            else
            {
                // We have the associated flag, but indicate that we're removing the text effect.
                attr.SetTextEffects(0);
                SetAndShowDefaultStyle(attr);
            }
        }
        else
        {
            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
            {
                if (GetRichTextCtrl()->IsSelectionSmallCaps())
                {
                    wxRichTextAttr attr2;
                    attr2.SetTextEffects(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
                    attr2.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
                    attr2.SetFlags(wxTEXT_ATTR_EFFECTS);
                    ApplyStyleToSelection(attr2, true /* remove */);
                }

                ApplyStyleToSelection(attr);
            }
            else
                SetAndShowDefaultStyle(attr);
        }
    }
}

void wxRichTextEditorContainerWindow::OnStrikethrough(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        wxRichTextAttr attr;
        attr.SetTextEffects(wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
        attr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
        attr.SetFlags(wxTEXT_ATTR_EFFECTS);

        if (GetRichTextCtrl()->IsSelectionStrikethrough())
        {
            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
                ApplyStyleToSelection(attr, true /* remove */);
            else
            {
                // We have the associated flag, but indicate that we're removing the text effect.
                attr.SetTextEffects(0);
                SetAndShowDefaultStyle(attr);
            }
        }
        else
        {
            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
            {
                if (GetRichTextCtrl()->IsSelectionStrikethrough())
                {
                    wxRichTextAttr attr2;
                    attr2.SetTextEffects(wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
                    attr2.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
                    attr2.SetFlags(wxTEXT_ATTR_EFFECTS);
                    ApplyStyleToSelection(attr2, true /* remove */);
                }

                ApplyStyleToSelection(attr);
            }
            else
                SetAndShowDefaultStyle(attr);
        }
    }
}

void wxRichTextEditorContainerWindow::OnAlignLeft(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        wxTextAttrEx attr;
        attr.SetAlignment(wxTEXT_ALIGNMENT_LEFT);

        ApplyStyleToSelection(attr);
    }
}

void wxRichTextEditorContainerWindow::OnAlignRight(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        wxTextAttrEx attr;
        attr.SetAlignment(wxTEXT_ALIGNMENT_RIGHT);

        ApplyStyleToSelection(attr);
    }
}

void wxRichTextEditorContainerWindow::OnAlignCentre(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        wxTextAttrEx attr;
        attr.SetAlignment(wxTEXT_ALIGNMENT_CENTRE);

        ApplyStyleToSelection(attr);
    }
}

void wxRichTextEditorContainerWindow::OnJustify(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        wxTextAttrEx attr;
        attr.SetAlignment(wxTEXT_ALIGNMENT_JUSTIFIED);

        ApplyStyleToSelection(attr);
    }
}

// Determine whether this should be a promotion/demotion or a real indent.
bool wxRichTextEditorContainerWindow::IsListIndentOperation() const
{
    wxAutomaticStylesHelper helper(GetRichTextCtrl());
    wxRichTextRange range(helper.GetSelectionOrParagraphRange().ToInternal());

    int listParaCount = 0;
    int nonListParaCount = 0;
#ifdef wxHAVE_RICHTEXT2
    wxRichTextIterator it(GetRichTextCtrl()->GetFocusObject(), wxRichTextIterator::NORECURSE);
#else
    wxRichTextIterator it(& GetRichTextCtrl()->GetBuffer(), wxRichTextIterator::NORECURSE);
#endif
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();
        
        // Stop searching if we're beyond the range of interest
        if (para->GetRange().GetStart() > range.GetEnd())
            break;

        if (!para->GetRange().IsOutside(range))
        {
            if (para->GetAttributes().HasListStyleName())
                listParaCount ++;
            else
                nonListParaCount ++;
        }

        it.NextParagraph();
    }

    return (nonListParaCount == 0 && listParaCount > 0);
}

void wxRichTextEditorContainerWindow::OnIndentLess(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    // Determine whether this should be a promotion/demotion or a real indent.
    if (IsListIndentOperation())
    {
        wxAutomaticStylesHelper helper(GetRichTextCtrl());
        wxRichTextRange range(helper.GetSelectionOrParagraphRange().ToInternal());
        
        helper.PromoteList(1, range);

        // Automatically renumber list
        bool isNumberedList = false;
        wxRichTextRange numberedListRange = helper.FindRangeForList(range.GetStart(), isNumberedList);
        if (isNumberedList && numberedListRange != wxRichTextRange(-1, -1))
        {
            helper.NumberList(numberedListRange, NULL, wxRICHTEXT_SETSTYLE_RENUMBER|wxRICHTEXT_SETSTYLE_WITH_UNDO);
        }
    }
    else
    {
        wxTextAttrEx attr;
        attr.SetFlags(wxTEXT_ATTR_LEFT_INDENT|wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
        
        if (GetRichTextCtrl()->GetStyle(GetRichTextCtrl()->GetInsertionPoint(), attr))
        {
            // Try to get actual paragraph left indent instead of combined list + para indent
            int leftIndent = attr.GetLeftIndent();
            if (attr.HasParagraphStyleName())
            {
                wxRichTextParagraphStyleDefinition* def = GetRichTextCtrl()->GetBuffer().GetStyleSheet()->FindParagraphStyle(attr.GetParagraphStyleName());
                if (def)
                    leftIndent = def->GetStyleMergedWithBase(GetRichTextCtrl()->GetBuffer().GetStyleSheet()).GetLeftIndent();
            }
            if (leftIndent > 0)
            {
                wxTextAttrEx attr2;
                attr2.SetLeftIndent(wxMax(0, leftIndent - 100));
                
                ApplyStyleToSelection(attr2);
            }
        }
    }
}

void wxRichTextEditorContainerWindow::OnIndentMore(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    // Determine whether this should be a promotion/demotion or a real indent.
    if (IsListIndentOperation())
    {
        wxAutomaticStylesHelper helper(GetRichTextCtrl());
        wxRichTextRange range(helper.GetSelectionOrParagraphRange().ToInternal());
        
        helper.PromoteList(-1, range);

        // Automatically renumber list
        bool isNumberedList = false;
        wxRichTextRange numberedListRange = helper.FindRangeForList(range.GetStart(), isNumberedList);
        if (isNumberedList && numberedListRange != wxRichTextRange(-1, -1))
        {
            helper.NumberList(numberedListRange, NULL, wxRICHTEXT_SETSTYLE_RENUMBER|wxRICHTEXT_SETSTYLE_WITH_UNDO);
        }
    }
    else
    {
        wxTextAttrEx attr;
        attr.SetFlags(wxTEXT_ATTR_LEFT_INDENT);
        
        if (GetRichTextCtrl()->GetStyle(GetRichTextCtrl()->GetInsertionPoint(), attr))
        {
            // Try to get actual paragraph left indent instead of combined list + para indent
            int leftIndent = attr.GetLeftIndent();
            if (attr.HasParagraphStyleName())
            {
                wxRichTextParagraphStyleDefinition* def = GetRichTextCtrl()->GetBuffer().GetStyleSheet()->FindParagraphStyle(attr.GetParagraphStyleName());
                if (def)
                    leftIndent = def->GetStyleMergedWithBase(GetRichTextCtrl()->GetBuffer().GetStyleSheet()).GetLeftIndent();
            }
            wxTextAttrEx attr2;
            attr2.SetLeftIndent(leftIndent + 100);
            
            ApplyStyleToSelection(attr2);
        }
    }
}

void wxRichTextEditorContainerWindow::OnPromote(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    wxAutomaticStylesHelper helper(GetRichTextCtrl());
    wxRichTextRange range = helper.GetSelectionOrParagraphRange().ToInternal();
    helper.PromoteList(1, range);

    // Automatically renumber list
    bool isNumberedList = false;
    wxRichTextRange numberedListRange = helper.FindRangeForList(range.GetStart(), isNumberedList);
    if (isNumberedList && numberedListRange != wxRichTextRange(-1, -1))
    {
        helper.NumberList(numberedListRange, NULL, wxRICHTEXT_SETSTYLE_RENUMBER|wxRICHTEXT_SETSTYLE_WITH_UNDO);
    }
}

void wxRichTextEditorContainerWindow::OnDemote(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    wxAutomaticStylesHelper helper(GetRichTextCtrl());
    wxRichTextRange range = helper.GetSelectionOrParagraphRange().ToInternal();
    helper.PromoteList(-1, range);

    // Automatically renumber list
    bool isNumberedList = false;
    wxRichTextRange numberedListRange = helper.FindRangeForList(range.GetStart(), isNumberedList);
    if (isNumberedList && numberedListRange != wxRichTextRange(-1, -1))
    {
        helper.NumberList(numberedListRange, NULL, wxRICHTEXT_SETSTYLE_RENUMBER|wxRICHTEXT_SETSTYLE_WITH_UNDO);
    }
}

void wxRichTextEditorContainerWindow::OnRenumber(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

#if 0 // ndef wxHAVE_RICHTEXT2
    long startFrom = 1;
#else
    // Unfortunately, ADE and other readers don't support the start or value attributes, so don't support
    // numbering from more than 1, yet.
    // Actually, it does now work (November 2013) so enabling it.
    long startFrom = wxGetNumberFromUser(_("Enter the number of the first item."), _("Start number:"), _("Renumber List"), 1, 1, 100000, wxGetTopLevelParent(this));
    if (startFrom != -1)
#endif
    {
        wxAutomaticStylesHelper helper(GetRichTextCtrl());
        helper.NumberList(helper.GetSelectionOrParagraphRange().ToInternal(), NULL, wxRICHTEXT_SETSTYLE_RENUMBER|wxRICHTEXT_SETSTYLE_WITH_UNDO, startFrom);
    }
}

void wxRichTextEditorContainerWindow::OnUpdateRenumber(wxUpdateUIEvent& event)
{
    // TODO: check selection/current is list
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnSingleLineSpacing(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    wxTextAttrEx attr;
    attr.SetFlags(wxTEXT_ATTR_LINE_SPACING);
    attr.SetLineSpacing(10); // Can also use 10

    ApplyStyleToSelection(attr);
}

void wxRichTextEditorContainerWindow::OnHalfLineSpacing(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    wxTextAttrEx attr;
    attr.SetFlags(wxTEXT_ATTR_LINE_SPACING);

    attr.SetLineSpacing(15);

    ApplyStyleToSelection(attr);
}

void wxRichTextEditorContainerWindow::OnDoubleLineSpacing(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    wxTextAttrEx attr;
    attr.SetFlags(wxTEXT_ATTR_LINE_SPACING);

    attr.SetLineSpacing(20);

    ApplyStyleToSelection(attr);
}

static wxColourData gs_colourData;
static bool         gs_colourDataInitialized = false;

void wxRichTextEditorContainerWindow::OnTextColour(wxCommandEvent& event)
{
    // Eventually, make this a drop-down combobox
    if (GetRichTextCtrl()->HasSelection())
    {
        wxRichTextRange range = GetRichTextCtrl()->GetSelectionRange();
        if (!gs_colourDataInitialized)
        {
#ifdef wxHAVE_RICHTEXT2
            gs_colourData = wxRichTextCustomColours::GetColourData();
            gs_colourData.SetChooseFull(true);
#else
            gs_colourData.SetChooseFull(true);
            for (int i = 0; i < 16; i++)
            {
                gs_colourData.SetCustomColour(
                    i,
                    wxColour(
                    (unsigned char)(i*16),
                    (unsigned char)(i*16),
                    (unsigned char)(i*16)
                    )
                    );
            }
#endif
            gs_colourDataInitialized = true;
        }
        
        wxColour colour;
        
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
        wxRichTextAttr attr;
        GetCharacterStyleForRange(* (GetRichTextCtrl()->GetFocusObject()), range, attr);
#else
        wxTextAttrEx attr;
        GetCharacterStyleForRange(GetRichTextCtrl()->GetBuffer(), range, attr);
#endif

        if (attr.HasTextColour())
            colour = attr.GetTextColour();
            
        gs_colourData.SetColour(colour);
        
        wxColourDialogEx dialog(wxGetTopLevelParent(this), &gs_colourData);
        dialog.SetTitle(_("Choose the text colour"));
        if (dialog.ShowModal() == wxID_OK)
        {
            gs_colourData = dialog.GetColourData();
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
            wxRichTextFormattingDialog::SetColourData(gs_colourData);
            wxRichTextCustomColours::SetColourData(gs_colourData);
#endif
            colour = gs_colourData.GetColour();

            if (colour.IsOk())
            {
                wxRichTextAttr attr2;
                attr2.SetTextColour(colour);
                wxAutomaticStylesHelper helper(GetRichTextCtrl());
                int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY;
                helper.SetStyle(range, attr2, flags);
            }
        }

        // Needed on Mac for some reason
        GetRichTextCtrl()->SetFocus();
    }
}

void wxRichTextEditorContainerWindow::OnBackgroundColour(wxCommandEvent& event)
{
    // TODO
}

// Get the combined character (only) style for a range. Implemented here because
// wxRichTextParagraphLayoutBox::GetStyleForRange gets the paragraph style as well,
// and we don't want that.

// *** Note that this is not recursive, and so assumes that content inside a paragraph is not itself
// nested.

// Combines 'style' with 'currentStyle' for the purpose of summarising the attributes of a range of
// content. This version also takes account of attributes *not* being specified, which is just as important
// as collecting attributes which are both present and common to all examined objects.

#if !defined(wxHAVE_RICHTEXT2)
extern bool wxCollectStyle2(wxTextAttrEx& currentStyle, const wxTextAttrEx& style, long& multipleStyleAttributes, int& multipleTextEffectAttributes, long& absentStyleAttributes, int& absentTextEffectAttributes);
#endif

bool wxRichTextEditorContainerWindow::GetCharacterStyleForRange(wxRichTextParagraphLayoutBox& buffer, const wxRichTextRange& range1,
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
                                                                wxRichTextAttr& style
#else
                                                                wxTextAttrEx& style
#endif
                                                                )
{
    wxRichTextRange range = range1.ToInternal();

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxRichTextAttr clashingAttr, absentAttr;
    style = wxRichTextAttr();
#else
    style = wxTextAttrEx();

    // The attributes that aren't valid because of multiple styles within the range
    long multipleStyleAttributes = 0;
    int multipleTextEffectAttributes = 0;
    // long absentStyleAttributesPara = 0;
    long absentStyleAttributesChar = 0;
    // int absentTextEffectAttributesPara = 0;
    int absentTextEffectAttributesChar = 0;
#endif

    wxRichTextObjectList::compatibility_iterator node = buffer.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
        if (!(para->GetRange().GetStart() > range.GetEnd() || para->GetRange().GetEnd() < range.GetStart()))
        {
            // wxRichTextRange paraRange(para->GetRange());
            // paraRange.LimitTo(range);
            
            wxRichTextObjectList::compatibility_iterator childNode = para->GetChildren().GetFirst();
            
            while (childNode)
            {
                wxRichTextObject* child = childNode->GetData();
                if (!(child->GetRange().GetStart() > range.GetEnd() || child->GetRange().GetEnd() < range.GetStart()))
                {
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
                    buffer.CollectStyle(style, child->GetAttributes(), clashingAttr, absentAttr);
#else
                    wxTextAttrEx childStyle = child->GetAttributes();
                    
                    // Now collect character attributes only
                    childStyle.SetFlags(childStyle.GetFlags() & wxTEXT_ATTR_CHARACTER);
                    wxCollectStyle2(style, childStyle, multipleStyleAttributes, multipleTextEffectAttributes, absentStyleAttributesChar, absentTextEffectAttributesChar);
#endif
                }
                
                childNode = childNode->GetNext();
            }
        }
        node = node->GetNext();
    }
    return true;
}

bool wxRichTextEditorContainerWindow::GetParagraphStyleForRange(wxRichTextParagraphLayoutBox& buffer, const wxRichTextRange& range1,
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
                                                                wxRichTextAttr& style
#else
                                                                wxTextAttrEx& style
#endif
                                                                )
{
    wxRichTextRange range = range1.ToInternal();

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxRichTextAttr clashingAttr, absentAttr;
    style = wxRichTextAttr();
#else
    style = wxTextAttrEx();

    // The attributes that aren't valid because of multiple styles within the range
    long multipleStyleAttributes = 0;
    int multipleTextEffectAttributes = 0;
    long absentStyleAttributesPara = 0;
    int absentTextEffectAttributesPara = 0;
#endif

    wxRichTextObjectList::compatibility_iterator node = buffer.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
        if (!(para->GetRange().GetStart() > range.GetEnd() || para->GetRange().GetEnd() < range.GetStart()))
        {
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
            buffer.CollectStyle(style, para->GetAttributes(), clashingAttr, absentAttr);
#else
            wxTextAttrEx paraStyle = para->GetAttributes();
                    
            // Now collect character attributes only
            wxCollectStyle2(style, paraStyle, multipleStyleAttributes, multipleTextEffectAttributes, absentStyleAttributesPara, absentTextEffectAttributesPara);
#endif
        }
        node = node->GetNext();
    }
    return true;
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
bool wxRichTextEditorContainerWindow::GetAdvancedParagraphStyleForRange(wxRichTextParagraphLayoutBox& buffer, const wxRichTextRange& range1,
                                                                wxRichTextAdvancedAttr& style)
{
    wxRichTextRange range = range1.ToInternal();

    wxRichTextAdvancedAttr clashingAttr, absentAttr;
    style = wxRichTextAdvancedAttr();

    wxRichTextObjectList::compatibility_iterator node = buffer.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
        if (!(para->GetRange().GetStart() > range.GetEnd() || para->GetRange().GetEnd() < range.GetStart()))
        {
            wxRichTextAdvancedAttr paraAttr;
            paraAttr.CopyFrom(para);
            style.CollectCommonAttributes(paraAttr, clashingAttr, absentAttr);
        }
        node = node->GetNext();
    }
    return true;
}
#endif
    // wxRICHTEXT_USE_ADVANCED_ATTRIBUTES

void wxRichTextEditorContainerWindow::OnTextProperties(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    // If nothing selected, try to get the text object at this position.
    if (!GetRichTextCtrl()->HasSelection())
    {
        int pos = GetRichTextCtrl()->GetInsertionPoint();
        wxRichTextPlainText* plainText =
            wxDynamicCast(GetRichTextCtrl()->GetFocusObject()->GetLeafObjectAtPosition(pos), wxRichTextPlainText);
        if (plainText)
            GetRichTextCtrl()->SetSelection(plainText->GetRange().GetStart(), plainText->GetRange().GetEnd()+1);
        else
            return;
    }
#endif

    wxRichTextRange range;
    if (GetRichTextCtrl()->HasSelection())
    {
        range = GetRichTextCtrl()->GetSelectionRange();

        int pages = wxRICHTEXT_FORMAT_FONT;
        
        // Find the text object. Then set the data in the properties page.
        // Afterwards, check any changes, then apply Class property and Id member variable
        // if necessary. Need to use change object command I think.
#if defined(wxHAVE_RICHTEXT2)
        bool useObjectProperties = false;
        wxRichTextPlainText* plainText =
            wxDynamicCast(GetRichTextCtrl()->GetFocusObject()->GetLeafObjectAtPosition(range.GetStart()), wxRichTextPlainText);
        if ((GetRichTextCtrl()->HasSelection() || !GetRichTextCtrl()->HasUnfocusedSelection()) && plainText && plainText->GetRange().GetEnd() >= range.ToInternal().GetEnd())
        {
            wxRichTextObjectPropertiesPage::ShowBoldHeaders(false);

            pages |= wxRICHTEXT_FORMAT_OBJECT_PROPERTIES;
            useObjectProperties = true;
        }
#endif
        
        wxRichTextFormattingDialog formatDlg(pages, GetParentWindow(this));
        wxRichTextCustomColours customColours(& formatDlg);
#ifdef wxHAVE_RICHTEXT2
        wxRichTextObjectPropertiesData oldObjectData;
        if (plainText)
        {
            oldObjectData.SetPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));
            oldObjectData.CopyFromObject(plainText);    
            wxRichTextObjectPropertiesPage* page = wxDynamicCast(formatDlg.FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
            if (page)
            {
                page->SetProperties(plainText->GetProperties());
                page->SetData(oldObjectData);
                page->SetReadOnly(!GetRichTextCtrl()->IsEditable());
            }
        }
#endif

#ifdef wxHAVE_RICHTEXT2
        if (HasFormattingOption(RichTextFormatting_AllowPixelFontSize))
            formatDlg.SetOptions(wxRichTextFormattingDialog::Option_AllowPixelFontSize);
#endif

        // 2010-05-05: now only get the character style that's actually defined
        // in the paragraph's objects, not the paragraph or base attributes.

        // ALTERNATIVELY - extract the font information and only apply the changed attributes.
        // JACS: restoring character-only info experimentally
#if 1
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
        wxRichTextAttr attr1;
        if (GetCharacterStyleForRange(*(GetRichTextCtrl()->GetFocusObject()), range, attr1))
            formatDlg.SetStyle(attr1);
#else
        wxTextAttrEx attr1;
        if (GetCharacterStyleForRange(GetRichTextCtrl()->GetBuffer(), range, attr1))
            formatDlg.SetStyle(attr1);
#endif
#else
        formatDlg.GetStyle(GetRichTextCtrl(), range);
#endif

        wxRichTextAttr attr = formatDlg.GetAttributes();
        attr.SetFlags(attr.GetFlags() & wxTEXT_ATTR_CHARACTER);

#ifndef wxHAVE_RICHTEXT2
        if (attr.HasFontSize())
        {
            attr.SetFontSize(attr.GetFontSize() - GetFontSizeIncrement());
            formatDlg.SetAttributes(attr);
        }
#endif

        wxRichTextAttr originalAttr = attr;
        
        if (formatDlg.ShowModal() == wxID_OK)
        {
            if (GetEditorEnabled())
            {
                wxRichTextAttr attr(formatDlg.GetAttributes());
                attr.SetFlags(attr.GetFlags() & (wxTEXT_ATTR_CHARACTER & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME));
                // JACS: Experimental
#if 1
                wxRichTextAttr changedAttr = attr;
#else
                // Get just the changed attributes
                wxRichTextAttr changedAttr;
                wxRichTextApplyStyle(changedAttr, attr, & originalAttr);
#endif
                
                if (!changedAttr.IsDefault())
                {
#ifndef wxHAVE_RICHTEXT2
                    if (changedAttr.HasFontSize())
                        changedAttr.SetFontSize(changedAttr.GetFontSize() + GetFontSizeIncrement());
#endif
                    
                    ApplyStyleToSelection(changedAttr);
                }

                // JACS: 2012-08-17 new strategy. If there are any attributes that were disabled
                // in the dialog, we want to remove them, so do so.
                // Probably should do the same for paragraphs too.
                // This should work whether or not we started off with para + character attributes
                // in the dialog, but it will be easier for the user to see what attributes are
                // span-only if we don't combine para and span attributes initially.

                // Say we have bold in the original, but no bold afterwards.
                // This becomes:
                // ~ 00 & 01 = 01 & 01 = 01
                wxRichTextAttr absentAttr;
                absentAttr.SetFlags((~changedAttr.GetFlags() & (wxTEXT_ATTR_CHARACTER&~wxTEXT_ATTR_CHARACTER_STYLE_NAME)) & originalAttr.GetFlags());
                absentAttr.SetTextEffectFlags((~attr.GetTextEffectFlags() & 0xFFFF) & originalAttr.GetTextEffectFlags());
                
                // Make sure if we have text effects to remove, we have the effects attribute.
                if (absentAttr.GetTextEffectFlags() != 0)
                    absentAttr.SetFlags(absentAttr.GetFlags()|wxTEXT_ATTR_EFFECTS);

                if ((absentAttr.GetFlags() & ~ wxTEXT_ATTR_CHARACTER_STYLE_NAME)!= 0)
                {
                    ApplyStyleToSelection(absentAttr, true /* remove style */);
                }

#ifdef wxHAVE_RICHTEXT2
                if (useObjectProperties)
                {
                    wxRichTextObjectPropertiesPage* page = wxDynamicCast(formatDlg.FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
                    wxRichTextObjectPropertiesData data = page->GetData();

                    if (!(data == oldObjectData))
                    {
                        wxRichTextPlainText* existingText =
                            wxDynamicCast(GetRichTextCtrl()->GetFocusObject()->GetLeafObjectAtPosition(range.GetStart()), wxRichTextPlainText);
                        if (existingText)
                        {
                            wxRichTextPlainText* newText = (wxRichTextPlainText*) existingText->Clone();
                            data.CopyToObject(newText);

                            wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Object Properties"), wxRICHTEXT_CHANGE_OBJECT, & GetRichTextCtrl()->GetBuffer(), existingText->GetParentContainer(), GetRichTextCtrl());
                            action->SetOldAndNewObjects(existingText, newText);
                            action->SetPosition(range.GetStart());
                            action->SetRange(range);
                            GetRichTextCtrl()->GetBuffer().SubmitAction(action);
                        }
                    }
                }
#endif
            }
        }

        GetRichTextCtrl()->SetFocus();
    }
}

void wxRichTextEditorContainerWindow::SelectTextFont(wxRichTextFontNameComboBox* facenameComboBox)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;
    int sel = facenameComboBox->GetSelection();
    if (sel != -1)
    {
        wxString str = facenameComboBox->GetString(sel);
        if (str != wxEmptyString)
        {
            wxRichTextAttr attr;
            attr.SetFlags(wxTEXT_ATTR_FONT_FACE);
            attr.SetFontFaceName(str);

            //wxLogError(wxString(wxT("About to apply font ")) + str);

            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
                ApplyStyleToSelection(attr);
            else
                SetAndShowDefaultStyle(attr);
            GetRichTextCtrl()->SetFocus();
        }
    }
}

void wxRichTextEditorContainerWindow::OnSelectTextFont(wxCommandEvent& event)
{
    SelectTextFont(m_facenameComboBox);
}

void wxRichTextEditorContainerWindow::SelectTextSize(WXRICHTEXTCOMBOBOX* pointSizeComboBox)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

#ifdef wxHAVE_RICHTEXT2
    pointSizeComboBox->DoSelection(this);
#else
    int sel = pointSizeComboBox->GetSelection();
    if (sel != -1)
    {
        wxString str = pointSizeComboBox->GetString(sel);
        if (str != wxEmptyString)
        {
            int pointSize = wxAtoi((const wxChar*) str);

            wxRichTextAttr attr;
            attr.SetFontSize(pointSize
#ifndef wxHAVE_RICHTEXT2
                + GetFontSizeIncrement()
#endif
                );
            
            if (RichTextUtilities::HasAnySelection(GetRichTextCtrl()))
                ApplyStyleToSelection(attr);
            else
                SetAndShowDefaultStyle(attr);
            GetRichTextCtrl()->SetFocus();
        }
    }
#endif
}

void wxRichTextEditorContainerWindow::ChangeTextSize(WXRICHTEXTCOMBOBOX* pointSizeComboBox)
{
#ifdef wxHAVE_RICHTEXT2
    pointSizeComboBox->DoTextUpdated(this);
#endif
}

void wxRichTextEditorContainerWindow::HitReturnTextSize(WXRICHTEXTCOMBOBOX* pointSizeComboBox)
{
#ifdef wxHAVE_RICHTEXT2
    pointSizeComboBox->DoReturn(this);
#endif
}

void wxRichTextEditorContainerWindow::OnSelectTextSize(wxCommandEvent& event)
{
    SelectTextSize(m_pointSizeComboBox);
}

void wxRichTextEditorContainerWindow::OnTextSizeReturn(wxCommandEvent& event)
{
    HitReturnTextSize(m_pointSizeComboBox);
}

void wxRichTextEditorContainerWindow::OnParagraphProperties(wxCommandEvent& event)
{
    if (!GetRichTextCtrl())
        return;

    wxRichTextRange range = GetSelectionOrParagraphRange();

    // Don't allow adjustment of bullets because ad-hoc changes to these are not handled by
    // wxAutomaticStylesHelper::SetStyle
    int pages = /* wxRICHTEXT_FORMAT_FONT|*/ wxRICHTEXT_FORMAT_INDENTS_SPACING|wxRICHTEXT_FORMAT_TABS /*|wxRICHTEXT_FORMAT_BULLETS */;
#ifdef __WXDEBUG__
    pages |= wxRICHTEXT_FORMAT_BULLETS;
#endif
#ifdef wxHAVE_RICHTEXT2
    pages |= wxRICHTEXT_FORMAT_FONT;
#endif
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    pages |= wxRICHTEXT_FORMAT_DROPCAPS;
    wxArrayString charStyleNames;
    RichTextUtilities::GetCharacterStyleNames(GetRichTextCtrl()->GetStyleSheet(), charStyleNames);
    wxRichTextDropCapsPage::SetCharStyles(charStyleNames);
#endif

    // Find the paragraph. Then set the data in the properties page.
    // Afterwards, check any changes, then apply Class property and Id member variable
    // if necessary. Need to use change object command I think.
#ifdef wxHAVE_RICHTEXT2
    bool useObjectProperties = false;
    bool singleParagraphSelected = false;

    if (GetRichTextCtrl()->HasSelection())
    {
        // Is the selection within a single paragraph?
        wxRichTextParagraph* p = GetRichTextCtrl()->GetFocusObject()->GetParagraphAtPosition(range.GetStart());
        if (p && range.GetStart() >= p->GetRange().GetStart() && range.GetEnd() <= p->GetRange().GetEnd())
            singleParagraphSelected = true;
    }

    wxRichTextParagraph* para = NULL;
    if (singleParagraphSelected || (!GetRichTextCtrl()->HasSelection() && !GetRichTextCtrl()->HasUnfocusedSelection()))
    {
        para = GetRichTextCtrl()->GetFocusObject()->GetParagraphAtPosition(range.GetStart());
        if (para)
        {
            wxRichTextObjectPropertiesPage::ShowBoldHeaders(false);

            pages |= wxRICHTEXT_FORMAT_OBJECT_PROPERTIES;
            useObjectProperties = true;
        }
    }
#endif

    wxRichTextFormattingDialogEx formatDlg;
    formatDlg.SetReadOnly(!GetRichTextCtrl()->IsEditable());
    formatDlg.Create(pages, GetParentWindow(this));
    wxRichTextCustomColours customColours(& formatDlg);

#ifdef wxHAVE_RICHTEXT2
    // TODO: get paragraph attributes only!!
    // TODO: allow resetting of attributes!!
    wxRichTextAttr attr1;
    if (GetParagraphStyleForRange(* GetRichTextCtrl()->GetFocusObject(), range, attr1))
        formatDlg.SetStyle(attr1);
    wxRichTextAttr originalAttr = attr1;

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxRichTextAdvancedAttr advancedAttr1;
    if (GetAdvancedParagraphStyleForRange(* GetRichTextCtrl()->GetFocusObject(), range, advancedAttr1))
        formatDlg.SetAdvancedStyle(advancedAttr1);
    wxRichTextAdvancedAttr originalAdvancedAttr = advancedAttr1;
#endif

#else
    formatDlg.GetStyle(GetRichTextCtrl(), range);
#endif

#ifdef wxHAVE_RICHTEXT2
    wxRichTextObjectPropertiesData oldObjectData;
    if (para)
    {
#if 1
        oldObjectData.SetPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));
        oldObjectData.CopyFromObject(para);
#else
        oldObjectData.m_id = para->GetProperties().GetPropertyString(wxT("Id"));
        oldObjectData.m_class = para->GetProperties().GetPropertyString(wxT("Class"));
#endif
    
        wxRichTextObjectPropertiesPage* page = wxDynamicCast(formatDlg.FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
        if (page)
        {
            page->SetProperties(para->GetProperties());
            page->SetData(oldObjectData);
            page->SetReadOnly(!GetRichTextCtrl()->IsEditable());
        }
    }
#endif

    if (formatDlg.ShowModal() == wxID_OK)
    {
        if (GetEditorEnabled())
        {
            wxRichTextAttr attr(formatDlg.GetAttributes());
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            wxRichTextAdvancedAttr advancedAttr(formatDlg.GetAdvancedAttributes());
#endif

            // If we're using automatic styles, we can't apply both a named style and further attributes.
            if (GetUseAutomaticStyles())
            {
                attr.SetParagraphStyleName(wxEmptyString);
#ifdef wxHAVE_RICHTEXT2
                // Don't eliminate character styles in Jutoh 2
                attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
#else
                attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME & wxTEXT_ATTR_PARAGRAPH);
#endif
            }
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            ApplyStyleToSelection(attr, advancedAttr, false, true /* force it to treat it as a paragraph style */);
#else
            ApplyStyleToSelection(attr, false, true /* force it to treat it as a paragraph style */);
#endif

#ifdef wxHAVE_RICHTEXT2
            // If there are any attributes that were disabled
            // in the dialog, we want to remove them, so do so.
            // Say we have bold in the original, but no bold afterwards.
            // This becomes:
            // ~ 00 & 01 = 01 & 01 = 01
            wxRichTextAttr absentAttr;
            absentAttr.SetFlags((~attr.GetFlags() & (~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME)) & originalAttr.GetFlags());
            absentAttr.SetTextEffectFlags((~attr.GetTextEffectFlags() & 0xFFFF) & originalAttr.GetTextEffectFlags());

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            wxRichTextAdvancedAttr absentAdvancedAttr;
            absentAdvancedAttr.SetFlags((~advancedAttr.GetFlags()) & originalAdvancedAttr.GetFlags());
#endif

            if (((absentAttr.GetFlags() & ~ wxTEXT_ATTR_PARAGRAPH_STYLE_NAME) != 0)
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                 || (absentAdvancedAttr.GetFlags() != 0)
#endif
                 )
            {
                ApplyStyleToSelection(absentAttr,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                      absentAdvancedAttr,
#endif
                                      true /* remove style */, true /* para style */);
            }
#endif

#ifdef wxHAVE_RICHTEXT2
            if (useObjectProperties)
            {
                wxRichTextObjectPropertiesPage* page = wxDynamicCast(formatDlg.FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
                wxRichTextObjectPropertiesData data = page->GetData();

                if (!(data == oldObjectData))
                {
                    wxRichTextParagraph* existingPara = GetRichTextCtrl()->GetFocusObject()->GetParagraphAtPosition(range.GetStart());
                    if (existingPara)
                    {
                        wxRichTextParagraph* newPara = (wxRichTextParagraph*) existingPara->Clone();
#if 1
                        data.CopyToObject(newPara);
#else
                        newPara->GetProperties().SetProperty(wxT("Id"), data.m_id);
                        newPara->GetProperties().SetProperty(wxT("Class"), data.m_class);
#endif

                        wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Object Properties"), wxRICHTEXT_CHANGE_OBJECT, & GetRichTextCtrl()->GetBuffer(), existingPara->GetParentContainer(), GetRichTextCtrl());
                        action->SetOldAndNewObjects(existingPara, newPara);
                        action->SetPosition(range.GetStart());
                        action->SetRange(range);
                        GetRichTextCtrl()->GetBuffer().SubmitAction(action);
                    }
                }
            }
#endif
        }
    }
    GetRichTextCtrl()->SetFocus();
}

void wxRichTextEditorContainerWindow::OnBulletedList(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    wxRichTextRange range = GetSelectionOrParagraphRange();

    wxAutomaticStylesHelper helper(GetRichTextCtrl());

    if (!IsSelectionBulletList())
    {
        // SetListStyle uses external range
        helper.SetListStyle(range, wxT("Bullet List 1"), wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_RENUMBER);
    }
    else
    {
        helper.ClearListStyle(range);
    }
}

void wxRichTextEditorContainerWindow::OnNumberedList(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    wxRichTextRange range = GetSelectionOrParagraphRange();

    wxAutomaticStylesHelper helper(GetRichTextCtrl());

    if (!IsSelectionNumberedList())
    {
        // SetListStyle uses external range
        helper.SetListStyle(range, wxT("Numbered List 1"), wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_RENUMBER);
    }
    else
    {
        helper.ClearListStyle(range);
    }
}

void wxRichTextEditorContainerWindow::OnClearList(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    wxRichTextRange range = GetSelectionOrParagraphRange();

    wxAutomaticStylesHelper helper(GetRichTextCtrl());

    helper.ClearListStyle(range);
}

void wxRichTextEditorContainerWindow::OnInsertSymbol(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    wxTextAttrEx attr;
    attr.SetFlags(wxTEXT_ATTR_FONT);
    GetRichTextCtrl()->GetStyle(GetRichTextCtrl()->GetInsertionPoint(), attr);

    wxString currentFontName;
    if (attr.HasFont() && attr.GetFont().Ok())
        currentFontName = attr.GetFont().GetFaceName();

    // Don't set the initial font in the dialog (so the user is choosing
    // 'normal text', i.e. the current font) but do tell the dialog
    // what 'normal text' is.
    // Actually, now we DO use the current font, but only apply the font
    // if the new font differs from the old one.

    //wxSymbolPickerDialog dlg(wxT("*"), wxEmptyString, currentFontName, GetParentWindow(this));
    wxSymbolPickerDialog dlg(wxT("*"), currentFontName, currentFontName, GetParentWindow(this));

    if (dlg.ShowModal() == wxID_OK)
    {
        if (dlg.HasSelection())
        {
            long insertionPoint = GetRichTextCtrl()->GetInsertionPoint();

            GetRichTextCtrl()->WriteText(dlg.GetSymbol());

            if (!dlg.UseNormalFont() && dlg.GetFontName() != currentFontName)
            {
#ifdef wxHAVE_RICHTEXT2
                wxRichTextAttr fontAttr;
                fontAttr.SetFontFaceName(dlg.GetFontName());
#else
                wxTextAttrEx fontAttr;
                wxFont font(attr.GetFont());
                font.SetFaceName(dlg.GetFontName());
                fontAttr.SetFont(font);
#endif

                ApplyStyleToSelection(wxRichTextRange(insertionPoint, insertionPoint+1), fontAttr);
            }
        }
    }
    GetRichTextCtrl()->SetFocus();
}

void wxRichTextEditorContainerWindow::OnInsertURL(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxRichTextAttr style;
#else
    wxTextAttrEx style;
#endif
    wxString existingURL;
    if (GetRichTextCtrl()->HasSelection())
    {
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
        GetCharacterStyleForRange(* (GetRichTextCtrl()->GetFocusObject()), GetRichTextCtrl()->GetSelectionRange(), style);
#else
        GetCharacterStyleForRange(GetRichTextCtrl()->GetBuffer(), GetRichTextCtrl()->GetSelectionRange(), style);
#endif
    }

    wxInsertURLDialog dialog;
    dialog.Create(GetParentWindow(this));
    if (style.HasURL())
        dialog.SetURL(style.GetURL());

    if (dialog.ShowModal() == wxID_OK)
    {
        wxString url = dialog.GetURL();
        DataUtilities::RemoveBadCharacters(url);
        if (url.IsEmpty())
            return;

        // Make a style suitable for showing a URL
        // TODO: we need to make/use an automatic style for this.
        // Or create a permanent character style for it.

        wxRichTextAttr urlStyle;
        urlStyle.SetTextColour(*wxBLUE);
        urlStyle.SetFontUnderlined(true);

        if (GetRichTextCtrl()->HasSelection())
        {
            long from, to;
            GetRichTextCtrl()->GetSelection(& from, & to);

            urlStyle.SetURL(url);
            GetRichTextCtrl()->SetStyleEx(from, to, urlStyle);
        }
        else
        {
            GetRichTextCtrl()->BeginStyle(urlStyle);
            GetRichTextCtrl()->BeginURL(url);
            GetRichTextCtrl()->WriteText(url);
            GetRichTextCtrl()->EndURL();
            GetRichTextCtrl()->EndStyle();
        }
    }
    GetRichTextCtrl()->SetFocus();
}

/// Override to set/get directory for image browsing
void wxRichTextEditorContainerWindow::SetImageDir(const wxString& dir)
{
    if (sm_imageBrowserSettings)
        sm_imageBrowserSettings->SetImageDir(dir);
    else
        GetLocalImageBrowserSettings().SetImageDir(dir);
        //sm_imageDir = dir;
}

wxString wxRichTextEditorContainerWindow::GetImageDir() const
{
    if (sm_imageBrowserSettings)
        return sm_imageBrowserSettings->GetImageDir();
    else
    {
        if (GetLocalImageBrowserSettings().GetImageDir().IsEmpty())
            GetLocalImageBrowserSettings().SetImageDir(FileUtilities::GetDocumentDirectory());
        return GetLocalImageBrowserSettings().GetImageDir();
#if 0
        if (sm_imageDir.IsEmpty())
            sm_imageDir = FileUtilities::GetDocumentDirectory();
        return sm_imageDir;
#endif
    }
}

/// Override to set/get image browser size and position
void wxRichTextEditorContainerWindow::SetImageBrowserRect(const wxRect& rect)
{
    if (sm_imageBrowserSettings)
        sm_imageBrowserSettings->SetImageBrowserRect(rect);
    else
        //sm_imageBrowserRect = rect;
        GetLocalImageBrowserSettings().SetImageBrowserRect(rect);
}

wxRect wxRichTextEditorContainerWindow::GetImageBrowserRect() const
{
    if (sm_imageBrowserSettings)
        return sm_imageBrowserSettings->GetImageBrowserRect();
    else
        //return sm_imageBrowserRect;
        return GetLocalImageBrowserSettings().GetImageBrowserRect();
}

/// Override to set/get image browser sash size
void wxRichTextEditorContainerWindow::SetImageBrowserSashSize(int sashSize)
{
    if (sm_imageBrowserSettings)
        sm_imageBrowserSettings->SetImageBrowserSashSize(sashSize);
    else
        GetLocalImageBrowserSettings().SetImageBrowserSashSize(sashSize);
        //sm_imageBrowserSashSize = sashSize;
}

int wxRichTextEditorContainerWindow::GetImageBrowserSashSize() const
{
    if (sm_imageBrowserSettings)
        return sm_imageBrowserSettings->GetImageBrowserSashSize();
    else
        return GetLocalImageBrowserSettings().GetImageBrowserSashSize();

        //return sm_imageBrowserSashSize;
}

void wxRichTextEditorContainerWindow::OnInsertPicture(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    wxString browserPath = GetImageDir();

    wxCachedImageBrowserDialog dlg;
    dlg.Create(* GetImageBrowserSettings(), GetParentWindow(this), wxID_ANY, _("Insert Picture"));

    int ans = dlg.ShowModal();
    dlg.StoreSettings(* GetImageBrowserSettings());
    if (ans == wxID_OK)
    {
        wxArrayString selections = dlg.GetSelections();
        for (size_t i = 0; i < selections.GetCount(); i++)
        {
            wxString path = selections[i];

            if (wxImageBlock::DetermineImageType(path) != -1)
                InsertPicture(path);
            else
                wxLogError(wxString::Format(_("Sorry, %s was not a recognised picture type."), path.c_str()));
        }
    }
    GetRichTextCtrl()->SetFocus();
}

wxSize wxRichTextEditorContainerWindow::GetInsertedPictureSize(const wxImage& image)
{
    return DoGetInsertedPictureSize(image, this);
}

wxSize wxRichTextEditorContainerWindow::DoGetInsertedPictureSize(const wxImage& image, wxRichTextEditorContainerWindow* containerWindow)
{
    if (sm_richTextEditorCustomisations)
        return sm_richTextEditorCustomisations->GetInsertedPictureSize(containerWindow, image);
    else
    {
        if (containerWindow && image.GetWidth() > containerWindow->GetSize().x)
        {
            int maxSize = containerWindow->GetSize().x;
            double scale = (double) maxSize/image.GetWidth();
            wxSize sz((int) (scale * image.GetWidth()), (int) (scale * image.GetHeight()));
            return sz;
        }
        else
            return wxSize(image.GetWidth(), image.GetHeight());
    }
}

bool wxRichTextEditorContainerWindow::InsertPicture(const wxString& filename)
{
    if (!GetRichTextCtrl())
        return false;

    wxRichTextImageBlock imageBlock;
    wxImage image;
    wxBitmapType actualType = wxImageBlock::CheckTypeIsCorrect(filename);
    if ((actualType != wxBITMAP_TYPE_INVALID) && imageBlock.MakeImageBlock(filename, actualType, image, false) && imageBlock.Load(image))
    {
        wxSize sz = GetInsertedPictureSize(image);
        if (image.GetWidth() != sz.x)
        {
            image.Rescale(sz.x, sz.y, wxIMAGE_QUALITY_HIGH);
            imageBlock.MakeImageBlock(image, imageBlock.GetImageType(), 80);
        }
        wxRichTextImage* imageObj = GetRichTextCtrl()->WriteImageEx(imageBlock);
        if (imageObj)
        {
#ifdef wxHAVE_RICHTEXT2
            imageObj->GetProperties().SetProperty(wxT("Name"), wxFileNameFromPath(filename));
#else
            if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates())
            {
                wxRichTextImageInfo imageInfo;
                imageInfo.SetName(wxFileNameFromPath(filename));

                wxRichTextSpecialObject obj(wxT("image-properties"), wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates());
                imageInfo.CopyTo(obj);

                wxString url = obj.CreateURL();
                imageObj->GetAttributes().SetURL(url);
            }
#endif
        }
        return true;
    }
    else
        return false;

    return false;
}

#ifdef wxHAVE_RICHTEXT2
void wxRichTextEditorContainerWindow::OnInsertTextBox(wxCommandEvent& event)
{
    if (GetRichTextCtrl()->IsEditable())
    {
#if 1
        wxRichTextAttr defaultAttr = GetRichTextCtrl()->GetFocusObject()->GetBasicStyle();

        wxRichTextBox* newBoxObj = GetRichTextCtrl()->DoEditBoxProperties(NULL, defaultAttr, wxGetTopLevelParent(this));
        if (newBoxObj)
        {
            RichTextUtilities::InsertTextBox(GetRichTextCtrl(), wxEmptyString, newBoxObj, true /* use existing box attributes */);
        }
#else
        RichTextUtilities::InsertTextBox(GetRichTextCtrl());
#endif
    }
}

void wxRichTextEditorContainerWindow::OnUpdateInsertTextBox(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}
#endif
    // wxHAVE_RICHTEXT2
   
void wxRichTextEditorContainerWindow::OnBulletsAndNumbering(wxCommandEvent& event)
{
    if (!GetRichTextCtrl() || !GetEditorEnabled())
        return;

    wxRichTextStyleSheet* sheet = GetRichTextCtrl()->GetStyleSheet();

    // If we get compile errors here, it's because we haven't applied the "Remove list formatting"
    // changes to mainstream wxWidgets yet.
    int flags = wxRICHTEXT_ORGANISER_BROWSE_NUMBERING;

#ifdef wxHAVE_RICHTEXT2
    flags |= wxRICHTEXT_ORGANISER_RESET_LIST_FORMATTING;
#endif

    wxRichTextStyleOrganiserDialog dlg(flags, sheet, GetRichTextCtrl(), GetParentWindow(this), wxID_ANY, _("Bullets and Numbering"));
    if (dlg.ShowModal() == wxID_OK)
    {
#ifdef wxHAVE_RICHTEXT2
        if (dlg.GetResetListFormatting())
            dlg.ApplyStyle();
        else
#endif
        if (dlg.GetSelectedStyleDefinition())
        {
            if (GetUseAutomaticStyles())
            {
                wxRichTextListStyleDefinition* def = wxDynamicCast(dlg.GetSelectedStyleDefinition(), wxRichTextListStyleDefinition);
                if (def)
                {
                    wxAutomaticStylesHelper helper(GetRichTextCtrl());
                    wxRichTextRange range = GetRichTextCtrl()->GetSelectionRange();
                    int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO;
                    if (dlg.GetRestartNumbering())
                        flags |= wxRICHTEXT_SETSTYLE_RENUMBER;
                    // SetListStyle uses external range
                    helper.SetListStyle(range, def, wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_RENUMBER);
                }
            }
            else
                dlg.ApplyStyle();
        }
    }
    GetRichTextCtrl()->SetFocus();
}

/// Set the basic style so that there will always be a paragraph style
void wxRichTextEditorContainerWindow::SetBasicStyle(wxRichTextCtrl* richTextCtrl, const wxString& paraStyle)
{
    wxTextAttrEx basicStyle;
    basicStyle.SetFont(richTextCtrl->GetFont());
    basicStyle.SetTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    basicStyle.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
    basicStyle.SetLineSpacing(10);
    basicStyle.SetParagraphSpacingAfter(10);
    basicStyle.SetParagraphSpacingBefore(0);
    basicStyle.SetTextEffects(0);
    // Why do we do this??
    // Try not doing it.
    //basicStyle.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_STRIKETHROUGH|wxTEXT_ATTR_EFFECT_CAPITALS);
    if (!paraStyle.IsEmpty())
        basicStyle.SetParagraphStyleName(paraStyle);
    richTextCtrl->SetBasicStyle(basicStyle);
}

/// Override to get the style sheet to edit
wxRichTextStyleSheet* wxRichTextEditorContainerWindow::GetStyleSheetToEdit() const
{
    return GetRichTextCtrl()->GetStyleSheet();
}

void wxRichTextEditorContainerWindow::OnChooseStyle(wxCommandEvent& event)
{
    if (GetRichTextCtrl())
    {
        wxRichTextStyleSheet* sheet = GetRichTextCtrl()->GetStyleSheet();
        if (sheet)
        {        
            int flags = wxRICHTEXT_ORGANISER_APPLY_STYLES|wxRICHTEXT_ORGANISER_OK_CANCEL|wxRICHTEXT_ORGANISER_SHOW_ALL;
            
            wxRichTextStyleOrganiserDialog dlg(flags, sheet, GetRichTextCtrl(), wxGetTopLevelParent(this), wxID_ANY, _("Text Style"));
            if (dlg.ShowModal() == wxID_OK && GetEditorEnabled())
            {
                // This presumably wipes out automatic styles. TODO: a paragraph style should not
                // disturb any character styles, whether auto or not, but should override any auto paragraph style.
                if (dlg.GetSelectedStyleDefinition())
                    dlg.ApplyStyle();                
            }
            GetRichTextCtrl()->SetFocus();
        }
    }
}

void wxRichTextEditorContainerWindow::OnEditStyles(wxCommandEvent& WXUNUSED(event))
{
    EditStyles();
}

void wxRichTextEditorContainerWindow::EditStyles()
{
    if (GetRichTextCtrl() && GetEditorEnabled())
    {
        wxRichTextStyleSheet* sheet = GetStyleSheetToEdit();
        if (sheet)
        {        
            int flags = wxRICHTEXT_ORGANISER_CREATE_STYLES|wxRICHTEXT_ORGANISER_EDIT_STYLES;
            
            wxRichTextStyleSheet oldSheet(* sheet);

            wxRichTextStyleOrganiserDialog dlg(flags, sheet, NULL, wxGetTopLevelParent(this), wxID_ANY, _("Style Manager"));
            dlg.ShowModal();

            if (!(oldSheet == *sheet))
            {
                OnStyleSheetChanged(sheet);

                UpdateStyleUI(sheet);
            }
            GetRichTextCtrl()->SetFocus();
        }
    }
}

/// Update event handlers

void wxRichTextEditorContainerWindow::OnUpdateBold(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);

    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionBold());
}

void wxRichTextEditorContainerWindow::OnUpdateItalic(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);

    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionItalics());
}

void wxRichTextEditorContainerWindow::OnUpdateUnderline(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);

    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionUnderlined());
}

void wxRichTextEditorContainerWindow::OnUpdateSuperscript(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionSuperscript());
}

void wxRichTextEditorContainerWindow::OnUpdateSubscript(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionSubscript());
}

void wxRichTextEditorContainerWindow::OnUpdateCaps(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionCaps());
}

void wxRichTextEditorContainerWindow::OnUpdateSmallCaps(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionSmallCaps());
}

void wxRichTextEditorContainerWindow::OnUpdateStrikethrough(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionStrikethrough());
}

void wxRichTextEditorContainerWindow::OnUpdateAlignLeft(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);

    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionAligned(wxTEXT_ALIGNMENT_LEFT));
}

void wxRichTextEditorContainerWindow::OnUpdateAlignRight(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);

    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionAligned(wxTEXT_ALIGNMENT_RIGHT));
}

void wxRichTextEditorContainerWindow::OnUpdateAlignCentre(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);

    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionAligned(wxTEXT_ALIGNMENT_CENTRE));
}

void wxRichTextEditorContainerWindow::OnUpdateJustify(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);

    if (GetRichTextCtrl())
        event.Check(GetRichTextCtrl()->IsSelectionAligned(wxTEXT_ALIGNMENT_JUSTIFIED));
}

void wxRichTextEditorContainerWindow::OnUpdateIndentLess(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnUpdateIndentMore(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnUpdatePromote(wxUpdateUIEvent& event)
{
    // TODO: also check if the selection or cursor paragraph is a list item
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnUpdateDemote(wxUpdateUIEvent& event)
{
    // TODO: also check if the selection or cursor paragraph is a list item
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnUpdateSingleLineSpacing(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
    if (!GetRichTextCtrl() || !GetEditorEnabled())
    {
        event.Check(false);
        return;
    }

    wxRichTextRange range = GetSelectionOrParagraphRange();

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxRichTextAttr attr;
    if (GetRichTextCtrl()->GetFocusObject()->GetStyleForRange(range.ToInternal(), attr))
#else
    wxTextAttrEx attr;
    if (GetRichTextCtrl()->GetBuffer().GetStyleForRange(range.ToInternal(), attr))
#endif
    {
        if (attr.GetLineSpacing() == 10 || attr.GetLineSpacing() == 0)
        {
            event.Check(true);
            return;
        }
    }

    event.Check(false);
}

void wxRichTextEditorContainerWindow::OnUpdateHalfLineSpacing(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
    if (!GetRichTextCtrl() || !GetEditorEnabled())
    {
        event.Check(false);
        return;
    }

    wxRichTextRange range = GetSelectionOrParagraphRange();

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxRichTextAttr attr;
    if (GetRichTextCtrl()->GetFocusObject()->GetStyleForRange(range.ToInternal(), attr))
#else
    wxTextAttrEx attr;
    if (GetRichTextCtrl()->GetBuffer().GetStyleForRange(range.ToInternal(), attr))
#endif
    {
        if (attr.HasLineSpacing() && attr.GetLineSpacing() == 15)
        {
            event.Check(true);
            return;
        }
    }

    event.Check(false);
}

void wxRichTextEditorContainerWindow::OnUpdateDoubleLineSpacing(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
    if (!GetRichTextCtrl() || !GetEditorEnabled())
    {
        event.Check(false);
        return;
    }

    wxRichTextRange range = GetSelectionOrParagraphRange();

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxRichTextAttr attr;
    if (GetRichTextCtrl()->GetFocusObject()->GetStyleForRange(range.ToInternal(), attr))
#else
    wxTextAttrEx attr;
    if (GetRichTextCtrl()->GetBuffer().GetStyleForRange(range.ToInternal(), attr))
#endif
    {
        if (attr.HasLineSpacing() && attr.GetLineSpacing() == 20)
        {
            event.Check(true);
            return;
        }
    }

    event.Check(false);
}

void wxRichTextEditorContainerWindow::OnUpdateTextColour(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL && GetRichTextCtrl()->HasSelection());
}

void wxRichTextEditorContainerWindow::OnUpdateBackgroundColour(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL && GetRichTextCtrl()->HasSelection());
}

void wxRichTextEditorContainerWindow::OnUpdateTextProperties(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL
#ifndef wxHAVE_RICHTEXT2
        && GetRichTextCtrl()->HasSelection()
#endif
        );
}

void wxRichTextEditorContainerWindow::UpdateTextFont(wxUpdateUIEvent& event, wxRichTextFontNameComboBox* facenameComboBox)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL && facenameComboBox != NULL);

    if (GetRichTextCtrl() && facenameComboBox && IsShownOnScreen() && wxWindow::FindFocus() != facenameComboBox )
    {
#if wxCHECK_VERSION(3,0,0)
        // On Mac, the update can effectively cancel selection of a font.
        // So don't do the update if the popup is shown.
        wxRichTextFontNameComboBox* comboBox = wxDynamicCast(facenameComboBox, wxRichTextFontNameComboBox);
        if (comboBox && comboBox->InPopup())
            return;
#endif

        wxString currentValue = facenameComboBox->GetStringSelection();
        //wxLogDebug(currentValue);

        wxRichTextRange range;
        if (GetRichTextCtrl()->HasSelection())
        {
            range = GetRichTextCtrl()->GetSelectionRange();
            
            wxTextAttrEx attr;
            if (GetRichTextCtrl()->GetStyleForRange(range, attr))
            {
                if (attr.GetFlags() & wxTEXT_ATTR_FONT_FACE)
                {
                    wxString str = attr.GetFont().GetFaceName();
                    if (str != currentValue)
                    {
                        if (facenameComboBox->FindString(str) == wxNOT_FOUND)
                            facenameComboBox->Append(str);

                        if (facenameComboBox->FindString(str) != wxNOT_FOUND)
                        {
                            //wxLogError(wxString(wxT("About to set font combo to ")) + str);
                            facenameComboBox->SetStringSelection(str);
                            //wxLogError(wxString(wxT("Set font combo to ")) + str);
                        }
                        else if (facenameComboBox->GetSelection() != wxNOT_FOUND && FindFocus() != facenameComboBox)
                            facenameComboBox->SetSelection(-1);
                    }
                    return;
                }
            }
            if (FindFocus() != facenameComboBox)
                facenameComboBox->SetSelection(-1);
        }
        else
        {
            // If no selection, then we need to combine current style with default style
            // to see what the effect would be if we started typing.
            wxRichTextAttr attr;
            attr.SetFlags(wxTEXT_ATTR_FONT_FACE);
            long pos = GetRichTextCtrl()->GetAdjustedCaretPosition(GetRichTextCtrl()->GetCaretPosition());
            
            if (GetRichTextCtrl()->GetStyle(pos, attr))
            {
                if (GetRichTextCtrl()->IsDefaultStyleShowing())
                    wxRichTextApplyStyle(attr, GetRichTextCtrl()->GetDefaultStyleEx());
                if (attr.GetFlags() & wxTEXT_ATTR_FONT_FACE)
                {
                    wxString str = attr.GetFontFaceName();
                    if (str != currentValue)
                    {
                        if (facenameComboBox->FindString(str) == wxNOT_FOUND)
                            facenameComboBox->Append(str);

                        if (facenameComboBox->FindString(str) != wxNOT_FOUND)
                        {
                            //wxLogError(wxString(wxT("About to set font combo to ")) + str);
                            facenameComboBox->SetStringSelection(str);
                            //wxLogError(wxString(wxT("Set font combo to ")) + str);
                        }
                        else if (facenameComboBox->GetSelection() != wxNOT_FOUND)
                            facenameComboBox->SetSelection(-1);
                    }
                    return;
                }
            }
            if (FindFocus() != facenameComboBox)
                facenameComboBox->SetSelection(-1);
        }
    }
}


void wxRichTextEditorContainerWindow::OnUpdateTextFont(wxUpdateUIEvent& event)
{
    UpdateTextFont(event, m_facenameComboBox);
}

void wxRichTextEditorContainerWindow::UpdateTextSize(wxUpdateUIEvent& event, WXRICHTEXTCOMBOBOX* pointSizeComboBox)
{
#ifdef wxHAVE_RICHTEXT2
    if (pointSizeComboBox)
        pointSizeComboBox->DoUpdateTextSize(this, event);
#else
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL && pointSizeComboBox != NULL);
    if (GetRichTextCtrl() && pointSizeComboBox)
    {
        wxRichTextRange range;
        if (GetRichTextCtrl()->HasSelection())
        {
            range = GetRichTextCtrl()->GetSelectionRange();
            
            wxTextAttrEx attr;
            if (GetRichTextCtrl()->GetStyleForRange(range, attr))
            {
#ifdef wxHAVE_RICHTEXT2
                if (attr.GetFlags() & wxTEXT_ATTR_FONT_POINT_SIZE)
#else
                if (attr.GetFlags() & wxTEXT_ATTR_FONT_SIZE)
#endif
                {
                    int value = attr.GetFont().GetPointSize()
#ifndef wxHAVE_RICHTEXT2
                        - GetFontSizeIncrement()
#endif
                        ;
                    wxString str(wxString::Format(wxT("%d"), value));
                    if (str != pointSizeComboBox->GetStringSelection())
                    {
                        pointSizeComboBox->SetStringSelection(str);
                    }
                    return;
                }
            }
            if (FindFocus() != pointSizeComboBox)
                pointSizeComboBox->SetSelection(-1);
        }
        else
        {
            // If no selection, then we need to combine current style with default style
            // to see what the effect would be if we started typing.
            wxRichTextAttr attr;
#ifdef wxHAVE_RICHTEXT2
            attr.SetFlags(wxTEXT_ATTR_FONT_POINT_SIZE);
#else
            attr.SetFlags(wxTEXT_ATTR_FONT_SIZE);
#endif
            long pos = GetRichTextCtrl()->GetAdjustedCaretPosition(GetRichTextCtrl()->GetCaretPosition());
            
            if (GetRichTextCtrl()->GetStyle(pos, attr))
            {
                if (GetRichTextCtrl()->IsDefaultStyleShowing())
                    wxRichTextApplyStyle(attr, GetRichTextCtrl()->GetDefaultStyleEx());
#ifdef wxHAVE_RICHTEXT2
                if (attr.GetFlags() & wxTEXT_ATTR_FONT_POINT_SIZE)
#else
                if (attr.GetFlags() & wxTEXT_ATTR_FONT_SIZE)
#endif
                {
                    int value = attr.GetFontSize();
#ifndef wxHAVE_RICHTEXT2
                    value = value - GetFontSizeIncrement();
#endif
                    wxString str(wxString::Format(wxT("%d"), value));
                    wxString currentValue = pointSizeComboBox->GetStringSelection();
                    // wxLogDebug(currentValue);
                    if (str != currentValue)
                    {
                        pointSizeComboBox->SetStringSelection(str);
                    }
                    return;
                }
            }
            if (FindFocus() != pointSizeComboBox)
                pointSizeComboBox->SetSelection(-1);
        }
    }
#endif
}

void wxRichTextEditorContainerWindow::OnUpdateTextSize(wxUpdateUIEvent& event)
{
    UpdateTextSize(event, m_pointSizeComboBox);
}

void wxRichTextEditorContainerWindow::OnUpdateTextStyle(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnUpdateParagraphProperties(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnUpdateBulletedList(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);

    if (!GetRichTextCtrl())
    {
        event.Check(false);
        return;
    }

    event.Check(IsSelectionBulletList());
}

void wxRichTextEditorContainerWindow::OnUpdateNumberedList(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
    if (!GetRichTextCtrl())
    {
        event.Check(false);
        return;
    }

    event.Check(IsSelectionNumberedList());
}

void wxRichTextEditorContainerWindow::OnUpdateClearList(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL && IsSelectionList());
}

void wxRichTextEditorContainerWindow::OnUpdateInsertSymbol(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnUpdateInsertURL(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnUpdateInsertPicture(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnUpdateBulletsAndNumbering(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnUpdateChooseStyle(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnUpdateEditStyles(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnResetCharacterStyle(wxCommandEvent& event)
{
    // New, more flexible behaviour. Don't have to select text for it to find the style
    // and remove it, and if no selection and no character style at the cursor position,
    // will reset the paragraph style (remove automatic formatting).
    if (GetRichTextCtrl() && GetEditorEnabled())
        GetRichTextCtrl()->ClearFormatting(true /* favourCharacterStyleRemoval */);
}

void wxRichTextEditorContainerWindow::OnUpdateResetCharacterStyle(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

// NEW
// Clear direct formatting for both character and paragraph styles
void wxRichTextEditorContainerWindow::OnClearDirectFormatting(wxCommandEvent& event)
{
    if (GetRichTextCtrl() && GetEditorEnabled())
        GetRichTextCtrl()->ClearFormatting(false /* don't favourCharacterStyleRemoval */, true /* only auto styles */);
}

void wxRichTextEditorContainerWindow::OnUpdateClearDirectFormatting(wxUpdateUIEvent& event)
{
    event.Enable(GetEditorEnabled() && GetRichTextCtrl() != NULL);
}

void wxRichTextEditorContainerWindow::OnContextMenu(wxContextMenuEvent& event)
{
    if (sm_richTextEditorCustomisations)
    {
        wxMenu* menu = new wxMenu;
        menu->Append(wxID_RICHTEXT_CONTAINER_PROPERTIES, _("Window &Appearance..."));

        wxPoint pos = wxDefaultPosition;
        UIUtilities::EnsureMenuPositionValid(this, pos, menu);
        PopupMenu(menu, pos);
        delete menu;
    }
    else
        event.Skip();
}

void wxRichTextEditorContainerWindow::OnEditorSizeProperties(wxCommandEvent& event)
{
    if (sm_richTextEditorCustomisations)
    {
        if (!sm_richTextEditorCustomisations->ShowContainerProperties(this))
            event.Skip();
    }
    else
        event.Skip();
}

// Get a suitable top-level parent window given a subwindow
wxWindow* wxRichTextEditorContainerWindow::GetParentWindow(wxWindow* win) const
{
    wxWindow* w = win;
    while (w && !w->IsTopLevel())
        w = w->GetParent();

    if (!w)
        w = win;
    return w;
}

void wxRichTextEditorContainerWindow::OnRedirectCommand(wxCommandEvent& event)
{
    if (IsBeingDeleted())
        return;

    if (GetRichTextCtrl())
#if wxCHECK_VERSION(2,9,0)
        GetRichTextCtrl()->ProcessWindowEvent(event);
#else
        GetRichTextCtrl()->ProcessEvent(event);
#endif
}

extern bool g_AppIsClosing;

void wxRichTextEditorContainerWindow::OnUpdateRedirectCommand(wxUpdateUIEvent& event)
{
    if (GetRichTextCtrl() && GetRichTextCtrl()->IsEnabled() && GetEditorEnabled())
#if wxCHECK_VERSION(2,9,0)
        GetRichTextCtrl()->ProcessWindowEvent(event);
#else
        GetRichTextCtrl()->ProcessEvent(event);
#endif
    else
        event.Enable(false);
}

void wxRichTextEditorContainerWindow::OnUpdatePaste(wxUpdateUIEvent& event)
{
}

/// Respond to changes in the style sheet, for example addition of automatic styles
void wxRichTextEditorContainerWindow::OnChangeStyleSheet(wxRichTextEvent& event)
{
    if (GetRichTextCtrl())
    {
        if (event.GetId() == GetRichTextCtrl()->GetId())
        {
            // If sheet is NULL, just update the exising sheet
            UpdateStyleUI(GetDocumentStyleSheet());
        }
        else
            event.Skip();
    }
}

void wxRichTextEditorContainerWindow::OnURL(wxTextUrlEvent& event)
{
    wxRichTextCtrl* richTextCtrl = GetRichTextCtrl();
    if (richTextCtrl)
    {
        wxString url = event.GetString();

        if (url.Left(4) == wxT("http") || url.Left(3) == wxT("www"))
            ViewHTMLFile(url, this);
        else
        {
            if (url.Left(4) == wxT("file"))
                url = wxFileSystem::URLToFileName(url).GetPath();
            
            ExecuteFile(url, this);
        }
    }
}

/// Override to use a different function to launch a file
bool wxRichTextEditorContainerWindow::ExecuteFile(const wxString& filename, wxWindow* parentWindow)
{
    if (sm_richTextEditorCustomisations)
        return sm_richTextEditorCustomisations->ExecuteFile(filename, parentWindow);
    else
        return UIUtilities::ExecuteFile(filename);
}

/// Override to use a different function to launch an HTML file or URL
bool wxRichTextEditorContainerWindow::ViewHTMLFile(const wxString& filename, wxWindow* parentWindow)
{
    if (sm_richTextEditorCustomisations)
        return sm_richTextEditorCustomisations->ViewHTMLFile(filename, parentWindow);
    else
        return UIUtilities::ViewHTMLFile(filename);
}

/// Apply font scaling to buffer
void wxRichTextEditorContainerWindow::ScaleBuffer(wxRichTextBuffer& buffer, int fontInc)
{
    wxRichTextObjectList::compatibility_iterator node = buffer.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
        wxASSERT (para != NULL);

        if (para)
        {
            if (para->GetAttributes().HasFont() && para->GetAttributes().HasFontSize())
            {
                wxRichTextAttr attr(para->GetAttributes());
                attr.SetFontSize(attr.GetFontSize() + fontInc);
                para->GetAttributes() = attr;
            }

            wxRichTextObjectList::compatibility_iterator childNode = para->GetChildren().GetFirst();
            while (childNode)
            {
                wxRichTextObject* obj = childNode->GetData();
                if (obj->GetAttributes().HasFont() && obj->GetAttributes().HasFontSize())
                {
                    wxRichTextAttr attr(obj->GetAttributes());
                    attr.SetFontSize(attr.GetFontSize() + fontInc);
                    obj->GetAttributes() = attr;
                }

                childNode = childNode->GetNext();
            }
        }
        node = node->GetNext();
    }
}

/// Scale the font and dimension of the given style sheet
void wxRichTextEditorContainerWindow::ScaleStyleSheet(wxRichTextStyleSheet* sheet, double dimensionScale, int sizeInc)
{
#ifndef wxHAVE_RICHTEXT2
    // Scale the font sizes and dimensions
    if (sizeInc != 0 || dimensionScale != 1.0)
    {
        int i;
        for (i = 0; i < (int) sheet->GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);
            if (def->GetStyle().HasFontSize())
                def->GetStyle().SetFontSize(def->GetStyle().GetFontSize() + sizeInc);
            if (def->GetStyle().HasLeftIndent())
                def->GetStyle().SetLeftIndent((int) (dimensionScale * def->GetStyle().GetLeftIndent()),
                (int) (dimensionScale * def->GetStyle().GetLeftSubIndent()));
            if (def->GetStyle().HasRightIndent())
                def->GetStyle().SetRightIndent((int) (dimensionScale * def->GetStyle().GetRightIndent()));
        }

        // JACS 2010-05-04
        for (i = 0; i < (int) sheet->GetCharacterStyleCount(); i++)
        {
            wxRichTextCharacterStyleDefinition* def = sheet->GetCharacterStyle(i);
            if (def->GetStyle().HasFontSize())
                def->GetStyle().SetFontSize(def->GetStyle().GetFontSize() + sizeInc);
        }
        for (i = 0; i < (int) sheet->GetListStyleCount(); i++)
        {
            wxRichTextListStyleDefinition* def = sheet->GetListStyle(i);
            if (def->GetStyle().HasFontSize())
                def->GetStyle().SetFontSize(def->GetStyle().GetFontSize() + sizeInc);
            if (def->GetStyle().HasLeftIndent())
                def->GetStyle().SetLeftIndent((int) (dimensionScale * def->GetStyle().GetLeftIndent()),
                (int) (dimensionScale * def->GetStyle().GetLeftSubIndent()));
            if (def->GetStyle().HasRightIndent())
                def->GetStyle().SetRightIndent((int) (dimensionScale * def->GetStyle().GetRightIndent()));

            int j;
            for (j = 0; j < 10; j ++)
            {
                wxRichTextAttr* attr = def->GetLevelAttributes(j);
                if (attr->HasFontSize())
                    attr->SetFontSize(attr->GetFontSize() + sizeInc);
                if (attr->HasLeftIndent())
                    attr->SetLeftIndent((int) (dimensionScale * attr->GetLeftIndent()),
                    (int) (dimensionScale * attr->GetLeftSubIndent()));
                if (attr->HasRightIndent())
                    attr->SetRightIndent((int) (dimensionScale * attr->GetRightIndent()));
            }
        }
    }
#endif
}

/// Apply style sheet.
bool wxRichTextEditorContainerWindow::ApplyStyleSheet(wxRichTextStyleSheet* styleSheet)
{
    wxRichTextCtrlEx* richTextCtrl = GetRichTextCtrl();

    if (styleSheet && richTextCtrl && richTextCtrl->GetStyleSheet())
    {
        ApplyStyleSheetWithRelativeScaling(styleSheet,
            richTextCtrl->GetDefaultParagraphStyle(),
            1.0);

        return true;
    }
    return false;
}

/// Applies the style sheet to the rich text control's style sheet, scaling the fonts and dimensions
/// in the style sheet and character styles in the buffer.
bool wxRichTextEditorContainerWindow::ApplyStyleSheetWithRelativeScaling(wxRichTextStyleSheet* styleSheet, const wxString& relativeTo, double dimensionScale)
{
    wxRichTextCtrl* richTextCtrl = GetRichTextCtrl();

    // There needs to be a style sheet associated with the rich text control
    // to receive possibly scaled styles.
    wxASSERT( richTextCtrl && richTextCtrl->GetStyleSheet() );

    if (richTextCtrl && richTextCtrl->GetStyleSheet())
    {
        wxASSERT (richTextCtrl->GetStyleSheet() != styleSheet);

        // Replace the styles with the given report styles
        (*(richTextCtrl->GetStyleSheet())) = (*styleSheet);

        // Do any extra style processing specific to the window
        ApplyExtraStyleProcessing(richTextCtrl->GetStyleSheet());

        int normalSize = 12;

        // Style could be in pixels, so don't use
#ifndef wxHAVE_RICHTEXT2
        if (!relativeTo.IsEmpty())
        {
            wxRichTextParagraphStyleDefinition* normalStyle = styleSheet->FindParagraphStyle(relativeTo);
            if (normalStyle && normalStyle->GetStyle().HasFontSize())
                normalSize = normalStyle->GetStyle().GetFontSize();
        }
#endif

        int baseFontSize = 12;
#if wxCHECK_VERSION(2,9,0)
        if (!richTextCtrl->GetFont().IsUsingSizeInPixels())
#endif
            baseFontSize = richTextCtrl->GetFont().GetPointSize();

        int sizeInc = baseFontSize - normalSize;

#ifndef wxHAVE_RICHTEXT2
        // JACS: experimental. Surely should take into account the current inc?
        // No, because only the wxRTC is scaled and the source sheet remains unscaled.
        // sizeInc -= m_fontSizeIncrement;

        if (dimensionScale != 1.0 || sizeInc != 0)
            ScaleStyleSheet(richTextCtrl->GetStyleSheet(), dimensionScale, sizeInc);
#endif

        // Apply the changed style sheet to the content
        richTextCtrl->BeginSuppressUndo();
        richTextCtrl->Freeze();

        wxAutomaticStylesHelper helper(richTextCtrl);
        helper.ApplyStyleSheet(richTextCtrl->GetStyleSheet());

#ifdef wxHAVE_RICHTEXT2
        if (sizeInc != 0)
        {
            // 2026-02-23: previous calculation seems very wrong and gives a scale that's way too small.
            // We accidentally put baseFontSize as the division part when we meant normalSize.
            // To adjust our current font size for compatibility, we need to calculate the new sizeInc
            // that makes the scale factor the same.
            //
            // (2*oldSizeInc + 12) / (12 + oldSizeInc) = (newSizeInc + 12) / 12
            // newSizeInc = (((2*oldSizeInc + 12) / (12 + oldSizeInc)) * 12) - 12
            // Now adjusted in joJutohApp::LoadConfig() if we detect an older version was run.
#if 1
            double fontScale = double(baseFontSize) / double(normalSize);
#else
            // Since baseFontSize is 12 + sizeInc, this wrong calculation is effectively
            // (sizeInc + sizeInc + 12 / (12 + sizeInc)
            double fontScale = double(sizeInc + baseFontSize) / double(baseFontSize);
#endif
            richTextCtrl->SetFontScale(fontScale);
        }
#else
        SetFontSizeIncrement(sizeInc);
#endif

        richTextCtrl->GetBuffer().Invalidate();

        richTextCtrl->Thaw();
        richTextCtrl->EndSuppressUndo();

        // Update the style combo, and any other style UI
        UpdateStyleUI(styleSheet);

#ifdef wxHAVE_RICHTEXT2
        wxASSERT_MSG(richTextCtrl->GetMargins().x > 0 && richTextCtrl->GetMargins().y > 0, wxT("Margins are zero!"));
#endif

        return true;
    }

    return false;
}

// Override to implement any UI style updates in response to style changes,
// such as style lists
void wxRichTextEditorContainerWindow::UpdateStyleUI(wxRichTextStyleSheet* sheet)
{
    // Update the style combo
    if (m_styleComboCtrl)
    {
        m_styleComboCtrl->SetRichTextCtrl(GetRichTextCtrl());
        // Must allow for resetting the style sheet
        //if (sheet)
            m_styleComboCtrl->SetStyleSheet(sheet);

        // No need to update styles if they are not visible
        // Hm, but showing toolbar probably doesn't update the style list,
        // so think about this.
        // if (m_styleComboCtrl->IsShownOnScreen());
            m_styleComboCtrl->UpdateStyles();
    }
}

void wxRichTextEditorContainerWindow::SetRichTextCtrl(wxRichTextCtrlEx* richTextCtrl)
{
    m_richTextCtrl = richTextCtrl; SetContentWindow(richTextCtrl);
}

/// Gets the selection or if none, the range for the paragraph at the caret position.
/// Range is internal form.
wxRichTextRange wxRichTextEditorContainerWindow::GetSelectionOrParagraphRange() const
{
    wxRichTextRange range;
    wxRichTextCtrl* richTextCtrl = GetRichTextCtrl();
    if (richTextCtrl)
    {
        if (richTextCtrl->HasSelection())
            range = richTextCtrl->GetSelectionRange();
        else
        {
#if defined(wxHAVE_RICHTEXT2)
            wxRichTextParagraph* para = richTextCtrl->GetFocusObject()->GetParagraphAtPosition(richTextCtrl->GetCaretPosition()+1);
#else
            wxRichTextParagraph* para = richTextCtrl->GetBuffer().GetParagraphAtPosition(richTextCtrl->GetCaretPosition()+1);
#endif
            if (!para)
                return range;

            range = para->GetRange().FromInternal();
        }
    }
    return range;
}

// Updates the facename string cache if necessary
bool wxRichTextEditorContainerWindow::UpdateFacenameCache(bool force)
{
    if (force || sm_facenameCache.GetCount() == 0)
    {
        sm_facenameCache.Clear();

        wxFontEnumerator enumerator;
        enumerator.EnumerateFacenames();
        
        wxArrayString faceNamesTmp = enumerator.GetFacenames();

        // Let's remove vertical Asian fonts with @ sign
        size_t i;
        for (i = 0; i < faceNamesTmp.GetCount(); i++)
            if (faceNamesTmp[i][0] != wxT('@'))
                sm_facenameCache.Add(faceNamesTmp[i]);
        sm_facenameCache.Sort();
    }
    return true;
}

// Apply rich text to the control.
bool wxRichTextEditorContainerWindow::SetRichText(const wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet)
{
    GetRichTextCtrl()->Freeze();

    if (buffer.GetChildren().GetCount() == 0)
    {
        GetRichTextCtrl()->SetIgnoreUpdate(true);
        // Make sure the style sheet is in place before Clear so the default paragraph
        // attributes can be set appropriate within Clear.
        ApplyStyleSheet(sheet);
#ifdef wxHAVE_RICHTEXT2
        GetRichTextCtrl()->SetFocusObject(& GetRichTextCtrl()->GetBuffer());
#endif
        GetRichTextCtrl()->ClearAll();
        GetRichTextCtrl()->SetIgnoreUpdate(false);
    }
    else
    {
        GetRichTextCtrl()->SetIgnoreUpdate(true);

#ifdef wxHAVE_RICHTEXT2
        GetRichTextCtrl()->SetFocusObject(& GetRichTextCtrl()->GetBuffer());
#endif
        GetRichTextCtrl()->ClearAll();

#ifdef wxHAVE_RICHTEXT2
        int margin = GetRichTextCtrl()->GetMargins().x;
#endif

        // PROBLEM: will copy possibly wrong basic style to rich text control.

        wxRichTextAttr attr(GetRichTextCtrl()->GetBasicStyle());

        GetRichTextCtrl()->GetBuffer().wxRichTextParagraphLayoutBox::Copy(buffer);

        GetRichTextCtrl()->SetBasicStyle(attr);
        
#ifdef wxHAVE_RICHTEXT2
        GetRichTextCtrl()->SetMargins(margin, margin);
#endif

        wxASSERT(GetRichTextCtrl()->GetBuffer().GetAttributes().HasTextColour());
        
        GetRichTextCtrl()->GetBuffer().UpdateRanges();
 
        // This is required so that there are cached lines for ShowPosition to work
        GetRichTextCtrl()->Refresh();
        GetRichTextCtrl()->Update();

        GetRichTextCtrl()->SetIgnoreUpdate(false);

#ifdef wxHAVE_RICHTEXT2
        wxASSERT_MSG(GetRichTextCtrl()->GetMargins().x > 0 && GetRichTextCtrl()->GetMargins().y > 0, wxT("Margins are zero!"));
#endif

        ApplyStyleSheet(sheet);
    }

    // TESTING: don't do this, and see where the problem lies.
#if 0
    // Unfortunately when we clear a new text control, the style sheet is not yet initialised,
    // so applying the current style to the buffer doesn't work correctly (the Normal style is not
    // found). So, when initialising a new scrap, we must apply the Normal style at this point.
    // Alternatively - make sure the style sheet is initialised earlier.
#ifdef wxHAVE_RICHTEXT2
    if (GetRichTextCtrl()->GetBuffer().GetOwnRange().GetLength() == 1)
#else
    if (GetRichTextCtrl()->GetBuffer().GetRange().GetLength() == 1)
#endif
    {
        wxRichTextAttr defaultStyle;
        defaultStyle.SetParagraphStyleName(GetRichTextCtrl()->GetDefaultParagraphStyle());
        GetRichTextCtrl()->GetBuffer().SetStyle(GetRichTextCtrl()->GetBuffer().GetRange(), defaultStyle, wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY);
#if !defined(wxHAVE_RICHTEXT2) && !wxCHECK_VERSION(2,9,0)
        GetRichTextCtrl()->GetBuffer().SetDirty(true);
#endif
        GetRichTextCtrl()->GetBuffer().Invalidate(wxRICHTEXT_ALL);
    }
#endif

    GetRichTextCtrl()->Thaw();
    GetRichTextCtrl()->SetInsertionPointEnd();

    return true;
}

// Get the rich text from the control
bool wxRichTextEditorContainerWindow::GetRichText(wxRichTextBuffer& buffer)
{
    buffer.Copy(GetRichTextCtrl()->GetBuffer());
    
    return true;
}

/// Overall font properties
void wxRichTextEditorContainerWindow::OnOverallFontMenu(wxCommandEvent& event)
{
    wxWindow* parent = GetToolBar();
    if (!parent || !parent->IsShown())
        parent = wxGetTopLevelParent(this);
    if (parent)
    {
        wxMenu* menu = new wxMenu;
        menu->Append(wxID_RICHTEXT_EDITOR_FONT_LARGER, _("&Larger"));
        menu->Append(wxID_RICHTEXT_EDITOR_FONT_SMALLER, _("&Smaller"));
        menu->AppendSeparator();
        menu->Append(wxID_RICHTEXT_EDITOR_FONT_MORE, _("&More..."));
        wxPoint pos = wxDefaultPosition;
        UIUtilities::EnsureMenuPositionValid(parent, pos, menu);
        parent->PopupMenu(menu, pos);
        delete menu;
    }
}

void wxRichTextEditorContainerWindow::OnUpdateOverallFontMenu(wxUpdateUIEvent& event)
{
    event.Enable(GetRichTextCtrl() && GetRichTextCtrl()->IsEnabled());
}

void wxRichTextEditorContainerWindow::OnOverallFontLarger(wxCommandEvent& event)
{
    OnSetOverallFontProperties(1);
}

void wxRichTextEditorContainerWindow::OnOverallFontSmaller(wxCommandEvent& event)
{
    OnSetOverallFontProperties(-1);
}

void wxRichTextEditorContainerWindow::OnOverallFontMore(wxCommandEvent& event)
{
    OnSetOverallFontProperties(0);
}

void wxRichTextEditorContainerWindow::OnUpdateOverallFontLarger(wxUpdateUIEvent& event)
{
    event.Enable(GetRichTextCtrl() && GetRichTextCtrl()->IsEnabled());
}

void wxRichTextEditorContainerWindow::OnUpdateOverallFontSmaller(wxUpdateUIEvent& event)
{
    event.Enable(GetRichTextCtrl() && GetRichTextCtrl()->IsEnabled());
}

void wxRichTextEditorContainerWindow::OnUpdateOverallFontMore(wxUpdateUIEvent& event)
{
    event.Enable(GetRichTextCtrl() && GetRichTextCtrl()->IsEnabled());
}

void wxRichTextEditorContainerWindow::OnSpeakSelection(wxCommandEvent& event)
{
    if (sm_richTextEditorCustomisations)
        sm_richTextEditorCustomisations->SpeakSelection(this);
}

void wxRichTextEditorContainerWindow::OnUpdateSpeakSelection(wxUpdateUIEvent& event)
{
    if (sm_richTextEditorCustomisations)
        sm_richTextEditorCustomisations->UpdateSpeakSelection(this, event);
}

// Insert or remove a page break
void wxRichTextEditorContainerWindow::OnInsertPageBreak(wxCommandEvent& event)
{
    if (GetRichTextCtrl())
    {
        int paraPos = -1;
        if (GetRichTextCtrl()->HasSelection())
            paraPos = GetRichTextCtrl()->GetSelectionRange().GetStart();
        else
            paraPos = GetRichTextCtrl()->GetInsertionPoint();

        if (paraPos != -1)
        {
#if defined(wxHAVE_RICHTEXT2)
            wxRichTextParagraph* para = GetRichTextCtrl()->GetFocusObject()->GetParagraphAtPosition(paraPos);
#else
            wxRichTextParagraph* para = GetRichTextCtrl()->GetBuffer().GetParagraphAtPosition(paraPos);
#endif
            if (para)
            {
                wxRichTextRange range = para->GetRange().FromInternal();
                if (para->GetAttributes().HasPageBreak())
                {
                    if (!wxAutomaticStylesHelper::IsAutomaticStyle(para->GetAttributes().GetParagraphStyleName()))
                    {
                        wxString styleName = para->GetAttributes().GetParagraphStyleName();
                        wxMessageBox(wxString::Format(_("Please edit style %s to remove the page break."), styleName.c_str()), _("Keep or Remove Page Break"), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
                        return;
                    }

                    int ans = wxMessageBox(_("Remove existing page break?"), _("Keep or Remove Page Break"), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this));
                    if (ans == wxYES)
                    {
                        wxTextAttrEx attr;
                        attr.SetPageBreak();

                        wxAutomaticStylesHelper helper(GetRichTextCtrl());
                        helper.SetStyle(range, attr, wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY|wxRICHTEXT_SETSTYLE_REMOVE|wxRICHTEXT_SETSTYLE_WITH_UNDO);
                    }
                }
                else
                {
                    wxTextAttrEx attr;
                    attr.SetPageBreak();
                    wxAutomaticStylesHelper helper(GetRichTextCtrl());
                    helper.SetStyle(range, attr, wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY|wxRICHTEXT_SETSTYLE_WITH_UNDO);
                }

                //GetRichTextCtrl()->Refresh();
            }
        }
    }    
}

void wxRichTextEditorContainerWindow::OnUpdateInsertPageBreak(wxUpdateUIEvent& event)
{
    event.Enable(GetRichTextCtrl() && GetEditorEnabled());
}

// Scroll to bookmark
bool wxRichTextEditorContainerWindow::ScrollToBookmark(const wxString& bookmark)
{
    wxString bookmark1 = wxRichTextURLParser::GetBookmarkName(bookmark);

    if (GetRichTextCtrl())
    {
        RichTextUtilities::UpdateView(GetRichTextCtrl());

        {
            wxRichTextIterator it(& GetRichTextCtrl()->GetBuffer(), wxRichTextIterator::RECURSE);
            it.FirstObject();

            while (it.HasObject())
            {
                wxRichTextObject* child = it.GetCurrentObject();
#ifdef wxHAVE_RICHTEXT2
                wxRichTextParagraphLayoutBox* parent = child->GetParentContainer();
#endif
                wxString foundUrl = wxRichTextSpecialObject::GetActualURL(child);

                if (!foundUrl.IsEmpty())
                {
                    wxRichTextURLParser urlObj(foundUrl);

                    if (urlObj.GetBookmark() == bookmark1)
                    {
#ifdef wxHAVE_RICHTEXT2
                        GetRichTextCtrl()->SetFocusObject(parent);
#endif
                        GetRichTextCtrl()->SetFocus();
                        long pos = child->GetRange().GetStart();
                        GetRichTextCtrl()->ShowPosition(pos);
                        GetRichTextCtrl()->SetInsertionPoint(pos);

                        // Try to find range to highlight
                        if (child->GetAttributes().HasURL())
                        {
                            wxRichTextAttr compareWith;
                            compareWith.SetURL(child->GetAttributes().GetURL());
                            wxRichTextRange range = stGetRangeWithSameAttributes(GetRichTextCtrl(), pos, compareWith);
                            range.SetEnd(range.GetEnd()+1);
                            GetRichTextCtrl()->SetSelection(range.GetStart(), range.GetEnd());
                        }

                        return true;
                    }
                }

#ifdef wxHAVE_RICHTEXT2
                wxString idProp = child->GetProperties().GetPropertyString(wxT("Id"));
                if (!idProp.IsEmpty() && idProp == bookmark1)
                {
                    GetRichTextCtrl()->SetFocusObject(parent);
                    GetRichTextCtrl()->SetFocus();
                    long pos = child->GetRange().GetStart();
                    GetRichTextCtrl()->ShowPosition(pos);
                    GetRichTextCtrl()->SetInsertionPoint(pos);
                    return true;
                }

                // Try finding a footnote
                if (child->GetProperties().GetPropertyString(wxT("object-name")) == wxT("footnote"))
                {
                    wxRichTextSpecialObject obj(child);
                    wxRichTextFootnote footnote(true, obj);
                    if (footnote.GetBookmark1() == bookmark1)
                    {
                        GetRichTextCtrl()->SetFocusObject(parent);
                        GetRichTextCtrl()->SetFocus();
                        long pos = child->GetRange().GetStart();
                        GetRichTextCtrl()->ShowPosition(pos);
                        //GetRichTextCtrl()->SetInsertionPoint(pos);
                        GetRichTextCtrl()->SetSelection(pos, pos+1);
                        return true;
                    }
                }
#endif

                it.NextObject();
            }
        }

#ifdef wxHAVE_RICHTEXT2
        // Try paragraphs
        {

            wxRichTextIterator it(& GetRichTextCtrl()->GetBuffer(), wxRichTextIterator::RECURSE);
            it.FirstParagraph();

            while (it.HasParagraph())
            {
                wxRichTextParagraph* para = it.GetCurrentParagraph();
                wxRichTextParagraphLayoutBox* parent = para->GetParentContainer();

                wxString idProp = para->GetProperties().GetPropertyString(wxT("Id"));
                if (!idProp.IsEmpty() && idProp == bookmark1)
                {
                    GetRichTextCtrl()->SetFocusObject(parent);
                    GetRichTextCtrl()->SetFocus();
                    long pos = para->GetRange().GetStart();
                    GetRichTextCtrl()->ShowPosition(pos);
                    GetRichTextCtrl()->SetInsertionPoint(pos);
                    return true;
                }

                it.NextParagraph();
            }
        }
#endif
    }

    return false;
}

/*!
 * wxRichTextCtrlEx class declaration
 * Further functionality including overriding OnUpdatePaste to avoid
 * calling wxClipboard::IsSupported on wxGTK.
 */

IMPLEMENT_CLASS( wxRichTextCtrlEx, wxRichTextCtrl )

BEGIN_EVENT_TABLE( wxRichTextCtrlEx, wxRichTextCtrl )
    EVT_MENU(wxID_CUT,                                  wxRichTextCtrlEx::OnCut)
    EVT_MENU(wxID_PASTE,                                wxRichTextCtrlEx::OnPaste)

    EVT_UPDATE_UI(wxID_PASTE, wxRichTextCtrlEx::OnUpdatePaste)
    //EVT_MENU(wxID_PASTE, wxRichTextCtrlEx::OnPaste)

    EVT_CONTEXT_MENU(wxRichTextCtrlEx::OnContextMenu)

    EVT_MENU_RANGE(wxRICHTEXTCTRLEX_COMMAND_RANGE_START, wxRICHTEXTCTRLEX_COMMAND_RANGE_END, wxRichTextCtrlEx::OnStyle)
    EVT_MENU_RANGE(wxRICHTEXTCTRLEX_CHARSTYLE_COMMAND_RANGE_START, wxRICHTEXTCTRLEX_CHARSTYLE_COMMAND_RANGE_END, wxRichTextCtrlEx::OnCharacterStyle)
#ifdef wxHAVE_RICHTEXT2
    EVT_MENU_RANGE(wxRICHTEXTCTRLEX_BOXSTYLE_COMMAND_RANGE_START, wxRICHTEXTCTRLEX_BOXSTYLE_COMMAND_RANGE_END, wxRichTextCtrlEx::OnBoxStyle)
    EVT_RICHTEXT_LEFT_CLICK(wxID_ANY, wxRichTextCtrlEx::OnLeftClick)
    EVT_LEFT_DOWN(wxRichTextCtrlEx::OnLeftMouseClick)
    EVT_RIGHT_DOWN(wxRichTextCtrlEx::OnRightClick)
#endif
    EVT_RICHTEXT_BUFFER_RESET(wxID_ANY, wxRichTextCtrlEx::OnBufferReset)
    EVT_RICHTEXT_CHARACTER(wxID_ANY, wxRichTextCtrlEx::OnCharacter)
#ifdef wxHAVE_RICHTEXT2
    EVT_RICHTEXT_CONSUMING_CHARACTER(wxID_ANY, wxRichTextCtrlEx::OnPreprocessCharacter)
#endif

    EVT_MENU(wxID_RICHTEXT_PASTE_UNFORMATTED_TEXT,      wxRichTextCtrlEx::OnPasteUnformatted)
    EVT_UPDATE_UI(wxID_RICHTEXT_PASTE_UNFORMATTED_TEXT, wxRichTextCtrlEx::OnUpdatePasteUnformatted)

    EVT_MENU(wxID_CLEAR, wxRichTextCtrlEx::OnClear)
    EVT_UPDATE_UI(wxID_CLEAR, wxRichTextCtrlEx::OnUpdateClear)
#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
    EVT_TIMER(wxID_ANY, wxRichTextCtrlEx::OnTooltipTimer)
#endif
#if defined(wxHAVE_RICHTEXT2) && defined(__WXMSW__)
    EVT_DROP_FILES(wxRichTextCtrlEx::OnDropFiles)
#endif

    EVT_IDLE(wxRichTextCtrlEx::OnIdle)
    EVT_TEXT(-1, wxRichTextCtrlEx::OnTextUpdated)

    EVT_RICHTEXT_CHARACTER(wxID_ANY,                    wxRichTextCtrlEx::OnCharacter)
    EVT_RICHTEXT_RETURN(wxID_ANY,                       wxRichTextCtrlEx::OnReturn)

    EVT_MENU_RANGE(wxID_RICHTEXT_SPELLCHECK_SUGGESTION1, wxID_RICHTEXT_SPELLCHECK_MORE, wxRichTextCtrlEx::OnSpellingContextMenu)

END_EVENT_TABLE()

int wxRichTextCtrlEx::m_preferredBitmapType = wxBITMAP_TYPE_ANY;
int wxRichTextCtrlEx::sm_forceFastClipboardChecking = -1; // -1: has not been explicitly set
bool wxRichTextCtrlEx::sm_enableHighlighting = false;
bool wxRichTextCtrlEx::sm_enableSpecialHighlighting = false;
bool wxRichTextCtrlEx::sm_enableStyleHighlighting = true;
bool wxRichTextCtrlEx::sm_enableSymbolReplacement = true;
bool wxRichTextCtrlEx::sm_copyPNGToClipboard = true;

bool wxRichTextCtrlEx::sm_pasteHTMLEnabled = true;
bool wxRichTextCtrlEx::sm_pasteODTEnabled = true;
bool wxRichTextCtrlEx::sm_pasteDOCXEnabled = true;

#ifdef wxHAVE_RICHTEXT2
wxShortcutManager* wxRichTextCtrlEx::sm_shortcutManager = NULL;
#endif

#ifdef wxHAVE_RICHTEXT2
int wxRichTextCtrlEx::sm_globalLineHeight = 5;
#endif

wxRichTextCtrlEx::wxRichTextCtrlEx(wxWindow* parent,
                               wxWindowID id,
                               const wxString& value,
                               const wxPoint& pos,
                               const wxSize& size,
                               long style,
                               const wxValidator& validator,
                               const wxString& name)
              : wxRichTextCtrl(parent, id, value, pos, size, style, validator, name)
{
    Init();

#ifdef wxHAVE_RICHTEXT2
    SetLineHeight(GetGlobalLineHeight());
#endif

#ifdef wxHAVE_RICHTEXT2
    EnableVirtualAttributes(true);

    // Cannot be used with drop target on other platforms
#ifdef __WXMSW__
    DragAcceptFiles(true);
#endif
#endif

    SetAccelerators();

    m_contextObject = NULL;
    m_contextPosition = -1;

    // Delayed layout causes problems with positioning in a linear piece of code
    // (repositions back to an old value)
    SetDelayedLayoutThreshold(9999999);

#ifdef wxHAVE_RICHTEXT2
    if (wxSystemOptions::HasOption(wxT("rtc.caret.width")))
    {
        int caretWidth = wxSystemOptions::GetOptionInt(wxT("rtc.caret.width"));
        if (caretWidth > 1)
            SetCaretWidth(caretWidth);
    }
#endif
}

wxRichTextCtrlEx::~wxRichTextCtrlEx( )
{
    delete m_contextMenuEx;
#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
    delete m_htmlToolTip;
    m_toolTipTimer.Stop();
#endif
}

/// Initializes variables
void wxRichTextCtrlEx::Init()
{
    m_contextMenuEx = NULL;
    m_autoReplaceDatabase = NULL;
    m_contextPosition = -1;
    m_contextObject = NULL;
    m_ignoreUpdate = false;
#ifdef wxHAVE_RICHTEXT2
    m_automaticSpellChecking = false;
    m_automaticSpellCheckingHelper.SetControl(this);
#endif

#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
    m_htmlToolTip = NULL;
    m_currentTipObject = NULL;
    m_requestedTipObject = NULL;
#endif
}

// Create an accelerator using either the custom shortcuts, or default values
static void wxRichTextCtrlExSetAccelerator(wxAcceleratorEntry& entry, wxShortcutManager* manager,
    int flags, int keyCode, int cmd)
{
#ifdef wxHAVE_RICHTEXT2
    if (manager)
    {
        int idx = manager->GetShortcuts().FindByCmd(cmd);
        if (idx != wxNOT_FOUND)
        {
            wxShortcut& shortcut(manager->GetShortcuts().GetShortcuts()[idx]);
            if (shortcut.SetPrimary(entry))
                return;
        }
    }
#endif

    entry.Set(flags, keyCode, cmd);
}

// Create accelerators in case no menus are available
void wxRichTextCtrlEx::SetAccelerators()
{
    wxAcceleratorEntry entries[10];

    int entryCount = 0;

    // Original entries from wxRTC
    wxRichTextCtrlExSetAccelerator(entries[entryCount], GetShortcutManager(), wxACCEL_CMD,   (int) 'C',       wxID_COPY);
    entryCount ++;

    wxRichTextCtrlExSetAccelerator(entries[entryCount], GetShortcutManager(), wxACCEL_CMD,   (int) 'X',       wxID_CUT);
    entryCount ++;

    wxRichTextCtrlExSetAccelerator(entries[entryCount], GetShortcutManager(), wxACCEL_CMD,   (int) 'V',       wxID_PASTE);
    entryCount ++;

    wxRichTextCtrlExSetAccelerator(entries[entryCount], GetShortcutManager(), wxACCEL_CMD,   (int) 'A',       wxID_SELECTALL);
    entryCount ++;

    wxRichTextCtrlExSetAccelerator(entries[entryCount], GetShortcutManager(), wxACCEL_CMD,   (int) 'Z',       wxID_UNDO);
    entryCount ++;

    wxRichTextCtrlExSetAccelerator(entries[entryCount], GetShortcutManager(), wxACCEL_CMD,   (int) 'Y',       wxID_REDO);
    entryCount ++;

    // Extra entries
    entries[entryCount].Set(wxACCEL_CTRL,  WXK_INSERT,      wxID_COPY);
    entryCount ++;

    entries[entryCount].Set(wxACCEL_SHIFT, WXK_INSERT,      wxID_PASTE);
    entryCount ++;

    wxAcceleratorTable accel(entryCount, entries);
    SetAcceleratorTable(accel);

#ifdef wxHAVE_RICHTEXT2
    if (GetShortcutManager())
    {
        wxString undoShortcutStr = GetShortcutManager()->GetPrimaryShortcutString(wxID_UNDO);
        if (!undoShortcutStr.IsEmpty())
            GetCommandProcessor()->SetUndoAccelerator(wxString(wxT("\t")) + undoShortcutStr);
        wxString redoShortcutStr = GetShortcutManager()->GetPrimaryShortcutString(wxID_REDO);
        if (!redoShortcutStr.IsEmpty())
            GetCommandProcessor()->SetRedoAccelerator(wxString(wxT("\t")) + redoShortcutStr);
    }
#endif
}

/// Is clipboard checking fast enough to use in UI updates?
bool wxRichTextCtrlEx::IsClipboardCheckingFast()
{
#if defined(__WXMAC__) || defined(__WXOSX__)
    if (sm_forceFastClipboardChecking == -1)
    {
        // 10.7 (Lion) and above has clipboard checking that is too slow.
        // If we didn't set fast clipbaord checking explicitly,
        // then assume that on Lion, it's slow.
        int majorVer = 0, minorVer = 0;
        OSUtilities::GetOsVersion(& majorVer, & minorVer);
        if ((majorVer*10 + minorVer) > 106)
            return false;
        else
            return true;
    }
    else if (sm_forceFastClipboardChecking == 1)
        return false; // Forcing? Then assume actual operations are slow.
    else
        return true; // sm_forceFastClipboardChecking is zero, so assume it's OK

#elif defined(__WXGTK__)
    return false;
#else
    return true;
#endif
}

void wxRichTextCtrlEx::OnUpdatePaste(wxUpdateUIEvent& event)
{
    if (IsClipboardCheckingFast())
        event.Enable(CanPaste());
    else
        event.Enable(IsEditable());
}

void wxRichTextCtrlEx::OnReturn(wxRichTextEvent& event)
{
    if (event.GetId() != GetId())
    {
        event.Skip();
        return;
    }

    if (m_ignoreUpdate)
        return;

    // Eliminate any URL that was left from the previous paragraph
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    // Check next object
    wxRichTextPlainText* obj = wxDynamicCast(GetFocusObject()->GetLeafObjectAtPosition(event.GetPosition()+1), wxRichTextPlainText);
    if (obj && obj->GetAttributes().HasURL() && obj->GetText().IsEmpty())
    {
        obj->GetAttributes().SetURL(wxEmptyString);
        obj->GetAttributes().SetFlags(obj->GetAttributes().GetFlags() & ~wxTEXT_ATTR_URL);

        wxRichTextAttr defaultStyle(GetDefaultStyle());
        defaultStyle.SetURL(wxEmptyString);
        defaultStyle.SetFlags(defaultStyle.GetFlags() & ~wxTEXT_ATTR_URL);

        SetDefaultStyle(defaultStyle);
    }

    // Check previous object
    obj = wxDynamicCast(GetFocusObject()->GetLeafObjectAtPosition(event.GetPosition()), wxRichTextPlainText);
    if (obj && obj->GetAttributes().HasURL() && obj->GetText().IsEmpty())
    {
        obj->GetAttributes().SetURL(wxEmptyString);
        obj->GetAttributes().SetFlags(obj->GetAttributes().GetFlags() & ~wxTEXT_ATTR_URL);

        wxRichTextAttr defaultStyle(GetDefaultStyle());
        defaultStyle.SetURL(wxEmptyString);
        defaultStyle.SetFlags(defaultStyle.GetFlags() & ~wxTEXT_ATTR_URL);

        SetDefaultStyle(defaultStyle);
    }
#endif

    if (wxRichTextAutoReplaceDatabase::Get())
        wxRichTextAutoReplaceDatabase::Get()->ApplyAutoReplace(this, event.GetPosition(), 10);

#ifdef wxHAVE_RICHTEXT2
    if (GetAutomaticSpellChecking())
    {
        // Use current position, in case it has been changed by auto-replace
        m_automaticSpellCheckingHelper.InformCharacter(GetCaretPosition()+1, 10);
    }
#endif
}

#if 0
// Force any pending layout due to large buffer
void wxRichTextCtrlEx::ForceDelayedLayout()
{
    if (m_fullLayoutRequired)
    {
        m_fullLayoutRequired = false;
        m_fullLayoutTime = 0;
        GetBuffer().Invalidate(wxRICHTEXT_ALL);
        ShowPosition(m_fullLayoutSavedPosition);
        Refresh(false);
        Update();
    }
}
#endif

/// extended style setting operation with flags including:
/// wxRICHTEXT_SETSTYLE_WITH_UNDO, wxRICHTEXT_SETSTYLE_OPTIMIZE, wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY, wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY
/// see richtextbuffer.h for more details.
bool wxRichTextCtrlEx::SetStyleEx(long start, long end, const wxTextAttrEx& style, int flags)
{
    wxAutomaticStylesHelper helper(this);
    return helper.SetStyle(wxRichTextRange(start,end), style, flags);
}

bool wxRichTextCtrlEx::SetStyleEx(const wxRichTextRange& range, const wxTextAttrEx& style, int flags)
{
    wxAutomaticStylesHelper helper(this);
    return helper.SetStyle(range, style, flags);
}

bool wxRichTextCtrlEx::SetStyleEx(const wxRichTextRange& range, const wxRichTextAttr& style, int flags)
{
    wxAutomaticStylesHelper helper(this);
    return helper.SetStyle(range, style, flags);
}

bool wxRichTextCtrlEx::SetListStyle(const wxRichTextRange& range, wxRichTextListStyleDefinition* def, int flags, int startFrom, int specifiedLevel)
{
    wxAutomaticStylesHelper helper(this);
    return helper.SetListStyle(range, def, flags|wxRICHTEXT_SETSTYLE_RENUMBER);
}

#ifdef wxHAVE_RICHTEXT2
void wxRichTextCtrlEx::SetStyle(wxRichTextObject *obj, const wxRichTextAttr& textAttr)
{
    wxRichTextAttr newAttr(textAttr);

    wxRichTextBox* box = wxDynamicCast(obj, wxRichTextBox);
    if (box)
    {
        wxRichTextAttr oldAttr = obj->GetAttributes();
        wxString oldName = oldAttr.GetTextBoxAttr().GetBoxStyleName();
        wxString newName = textAttr.GetTextBoxAttr().GetBoxStyleName();

        // If we have the same style name but different other attributes, it means we
        // have changed the underlying attributes on an ad-hoc basis and therefore need
        // to remove the old name (and generate an automatic name when writing).
        if (oldName == newName && !oldName.IsEmpty() && !newName.IsEmpty())
        {
            wxRichTextAttr tempAttr(newAttr);
            tempAttr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
            tempAttr.GetTextBoxAttr().RemoveFlag(wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
            oldAttr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
            oldAttr.GetTextBoxAttr().RemoveFlag(wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

            if (!(tempAttr == oldAttr))
            {
                bool vetoOptimization = false;
                // Remove the style name: but only if the actual style in the style sheet is different
                // from the style being applied.
                if (GetStyleSheet())
                {
                    wxRichTextBoxStyleDefinition* def = GetStyleSheet()->FindBoxStyle(newName);
                    if (def)
                    {
                        wxRichTextAttr actualStyleInSheet = def->GetStyleMergedWithBase(GetStyleSheet());
                        actualStyleInSheet.GetTextBoxAttr().SetBoxStyleName(newName);
                        if (actualStyleInSheet == textAttr)
                            vetoOptimization = true;
                    }
                }

                if (!vetoOptimization)
                    newAttr = tempAttr;
            }
        }
    }

    wxRichTextCtrl::SetStyle(obj, newAttr);
}

/// Apply a named style to the selection
bool wxRichTextCtrlEx::ApplyStyle(wxRichTextStyleDefinition* def)
{
    // Flags are defined within each definition, so only certain
    // attributes are applied.
    wxRichTextAttr attr(GetStyleSheet() ? def->GetStyleMergedWithBase(GetStyleSheet()) : def->GetStyle());

    int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_OPTIMIZE|wxRICHTEXT_SETSTYLE_RESET;

    if (wxDynamicCast(def, wxRichTextListStyleDefinition))
    {
        flags |= wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY;

        wxRichTextRange range;

        if (HasSelection())
            range = GetSelectionRange();
        else
        {
            long pos = GetAdjustedCaretPosition(GetCaretPosition());
            range = wxRichTextRange(pos, pos+1);
        }

        return SetListStyle(range, (wxRichTextListStyleDefinition*) def, flags);
    }

    bool isPara = false;

    // Make sure the attr has the style name
    if (wxDynamicCast(def, wxRichTextParagraphStyleDefinition))
    {
        isPara = true;
        attr.SetParagraphStyleName(def->GetName());

        // If applying a paragraph style, we only want the paragraph nodes to adopt these
        // attributes, and not the leaf nodes. This will allow the content (e.g. text)
        // to change its style independently.
        flags |= wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY;
    }
    else if (wxDynamicCast(def, wxRichTextCharacterStyleDefinition))
        attr.SetCharacterStyleName(def->GetName());
    else if (wxDynamicCast(def, wxRichTextBoxStyleDefinition))
        attr.GetTextBoxAttr().SetBoxStyleName(def->GetName());

    if (wxDynamicCast(def, wxRichTextBoxStyleDefinition))
    {
        if (GetFocusObject() && (GetFocusObject() != & GetBuffer()))
        {
            SetStyle(GetFocusObject(), attr);
            return true;
        }
        else
            return false;
    }
    else if (HasSelection() || HasUnfocusedSelection())
    {
        wxAutomaticStylesHelper helper(this);
        return helper.ApplyToSelection(attr, flags);
        // return SetStyleEx(GetSelectionRange(), attr, flags);
    }
    else
    {
        wxRichTextAttr current = GetDefaultStyleEx();
        wxRichTextAttr defaultStyle(attr);
        if (isPara)
        {
            // Don't apply extra character styles since they are already implied
            // in the paragraph style
            defaultStyle.SetFlags(defaultStyle.GetFlags() & ~wxTEXT_ATTR_CHARACTER);
        }
        current.Apply(defaultStyle);
        SetAndShowDefaultStyle(current);

        // If it's a paragraph style, we want to apply the style to the
        // current paragraph even if we didn't select any text.
        if (isPara)
        {
            long pos = GetAdjustedCaretPosition(GetCaretPosition());
            wxRichTextParagraph* para = GetFocusObject()->GetParagraphAtPosition(pos);
            if (para)
            {
                return SetStyleEx(para->GetRange().FromInternal(), attr, flags);
            }
        }
        return true;
    }
}

#endif

/// Promote the list items within the given range. promoteBy can be a positive or negative number, e.g. 1 or -1
bool wxRichTextCtrlEx::PromoteList(int promoteBy, const wxRichTextRange& range, wxRichTextListStyleDefinition* def, int flags, int specifiedLevel)
{
    wxAutomaticStylesHelper helper(this);
    return helper.PromoteList(promoteBy, range.ToInternal(), def, flags, specifiedLevel);
}

bool wxRichTextCtrlEx::PromoteList(int promoteBy, const wxRichTextRange& range, const wxString& defName, int flags, int specifiedLevel)
{
    wxAutomaticStylesHelper helper(this);
    return helper.PromoteList(promoteBy, range.ToInternal(), defName, flags, specifiedLevel);
}

// Writes an image, returning the image object.
wxRichTextImage* wxRichTextCtrlEx::WriteImageEx(const wxRichTextImageBlock& imageBlock,
                            const wxRichTextAttr& textAttr)
{
#ifdef wxHAVE_RICHTEXT2
    WriteImage(imageBlock, textAttr);
#else
    WriteImage(imageBlock);
#endif
    wxRichTextImage* imageObj = wxDynamicCast(RichTextUtilities::GetFocusObject(this)->GetLeafObjectAtPosition(this->GetInsertionPoint()-1), wxRichTextImage);
    return imageObj;
}

// Clears character and automatic paragraph style formatting, with different behaviour
// depending on what's selected and what formatting exists.
// favourCharacterStyleRemoval is true, don't reset paragraph styles for selected paragraphs.
void wxRichTextCtrlEx::ClearFormatting(bool favourCharacterStyleRemoval, bool onlyDirectFormatting)
{
    if (IsEditable())
    {
        // Different cases.
        // (1) If text is selected and the range is less than the whole paragraph,
        //     just apply Reset Formatting to this range.
        // (2) If text is selected and the range is at least this whole paragraph,
        //     or across paragraph boundaries, apply character AND paragraph resetting to all.
        // (3) If there is no selection, and the cursor is on character-formatted text,
        //     find the full span and reset the character formatting.
        // (4) If there is no selection and no character formatting under the cursor,
        //     reset this paragraph's automatic styles, but no character styles.

        int adjustedCaretPos = GetAdjustedCaretPosition(GetCaretPosition());
#ifdef wxHAVE_RICHTEXT2
        wxRichTextParagraph* para = GetFocusObject()->GetParagraphAtPosition(adjustedCaretPos);
#else
        wxRichTextParagraph* para = GetBuffer().GetParagraphAtPosition(adjustedCaretPos);
#endif
        if (!para)
            return;

        wxRichTextRange paraRange = para->GetRange();
        wxAutomaticStylesHelper helper(this);

        wxTextAttrEx characterAttr;
        GetStyle(adjustedCaretPos, characterAttr);
        characterAttr.SetFlags(characterAttr.GetFlags() & wxTEXT_ATTR_CHARACTER);
        bool hasCharacterStyle = characterAttr.HasCharacterStyleName();

#ifdef wxHAVE_RICHTEXT2
        // When table cells are selected, just reset character attributes.
        if (HasUnfocusedSelection() && !HasSelection())
        {
            wxRichTextAttr attr;
            int style = wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_OPTIMIZE|
                        wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY|wxRICHTEXT_SETSTYLE_RESET;
            if (onlyDirectFormatting)
                style |= wxRICHTEXT_SETSTYLE_AUTO_ONLY;
            helper.ApplyToSelection(attr, style);
        }
        else
#endif
        if (HasSelection())
        {
            wxRichTextRange range = GetSelectionRange();
            if (range.GetEnd() == paraRange.GetEnd())
                range.SetEnd(range.GetEnd()+1);
            if (range.GetStart() >= paraRange.GetStart() && range.GetEnd() <= paraRange.GetEnd())
            {
                // Just reset this range
                int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_RESET|wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY;
                if (onlyDirectFormatting)
                    flags |= wxRICHTEXT_SETSTYLE_AUTO_ONLY;

                wxRichTextAttr attr;
                // SetStyle uses external range
                helper.SetStyle(range, attr, flags);
            }
            else
            {
                // Overlaps multiple paragraphs - apply full character and paragraph reset,
                // if specified.
                int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_RESET;
                if (onlyDirectFormatting)
                    flags |= wxRICHTEXT_SETSTYLE_AUTO_ONLY;
                if (favourCharacterStyleRemoval)
                    flags |= wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY;

                wxRichTextAttr attr;
                helper.SetStyle(range, attr, flags);
            }
        }
        else
        {
            if (hasCharacterStyle)
            {
                // Reset the found span of styled text
                wxRichTextRange range = stGetRangeWithSameAttributes(this, adjustedCaretPos, characterAttr);
                int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_RESET|wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY;
                if (onlyDirectFormatting)
                    flags |= wxRICHTEXT_SETSTYLE_AUTO_ONLY;
                wxRichTextAttr attr;
                helper.SetStyle(range.FromInternal(), attr, flags);
            }
            else
            {
                // Reset this paragraph's style, but not the character styles
                int flags = wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_RESET|wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY;
                if (onlyDirectFormatting)
                    flags |= wxRICHTEXT_SETSTYLE_AUTO_ONLY;
                wxRichTextAttr attr;
                helper.SetStyle(paraRange.FromInternal(), attr, flags);
            }
        }

        SetFocus();
    }
}

/// Enhanced context menu
void wxRichTextCtrlEx::OnContextMenu(wxContextMenuEvent& event)
{
    if (event.GetEventObject() != this)
    {
        event.Skip();
        return;
    }

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    CreateContextMenu();
    PrepareContextMenu(m_contextMenuEx, event.GetPosition()); // Adds commands

    if (GetContextMenuPropertiesInfo().GetCount() > 0)
        m_contextObject = GetContextMenuPropertiesInfo().GetObject(0);
    else
        m_contextObject = NULL;

    if (wxRichTextActiveSpellCheck::Get() && wxRichTextActiveSpellCheck::Get()->IsEnabled())
    {
        wxMenu* menu = m_automaticSpellCheckingHelper.PossiblyCreateSpellingMenu(m_contextMenuEx, event.GetPosition());
        if (menu)
            m_contextMenuEx = menu;
    }

    wxPoint pos = wxDefaultPosition;
    UIUtilities::EnsureMenuPositionValid(this, pos, m_contextMenuEx);
    PopupMenu(m_contextMenuEx, pos);
#else
    if (event.GetPosition() != wxDefaultPosition && !HasSelection())
    {
        wxPoint clientPos = ScreenToClient(event.GetPosition());

        bool caretAtLineStart = false;
        int pos = FindCaretPositionForMousePosition(clientPos, caretAtLineStart);
        if (pos > -2)
        {
            MoveCaret(pos, caretAtLineStart);
            SetDefaultStyleToCursorStyle();
        }
    }

    {
        wxClientDC dc(this);
        PrepareDC(dc);
        dc.SetFont(GetFont());
        long position = 0;
        wxPoint pt = event.GetPosition();
        wxPoint logicalPt = GetLogicalPoint(ScreenToClient(pt));
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
        wxRichTextObject* obj = NULL, *containerObj = NULL;
        int hit = GetBuffer().HitTest(dc, logicalPt, position, & obj, & containerObj);
#else
        int hit = GetBuffer().HitTest(dc, logicalPt, position);
#endif
        if (hit == wxRICHTEXT_HITTEST_ON || hit == wxRICHTEXT_HITTEST_BEFORE || hit == wxRICHTEXT_HITTEST_AFTER)
        {
            m_contextObject = GetBuffer().GetLeafObjectAtPosition(position);
            m_contextPosition = position;
        }
        else
        {
            m_contextObject = NULL;
            m_contextPosition = -1;
        }
    }

    CreateContextMenu();

    PopupMenu(m_contextMenuEx);
#endif

    m_contextObject = NULL;
    m_contextPosition = -1;
}

void wxRichTextCtrlEx::OnSpellingContextMenu(wxCommandEvent& event)
{
#ifdef wxHAVE_RICHTEXT2
    if (wxRichTextActiveSpellCheck::Get() && wxRichTextActiveSpellCheck::Get()->IsEnabled())
    {
        m_automaticSpellCheckingHelper.OnMenu(event);
    }
#endif
}

/// Find caret position for current mouse position
int wxRichTextCtrlEx::FindCaretPositionForMousePosition(const wxPoint& pos, bool caretAtLineStart)
{
    wxClientDC dc(this);
    PrepareDC(dc);
    dc.SetFont(GetFont());

    wxPoint pt(dc.DeviceToLogicalX(pos.x), dc.DeviceToLogicalY(pos.y));

    long position = 0;
    wxRichTextParagraphLayoutBox* containerObj = & GetBuffer();
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxRichTextObject* obj = NULL, *c = NULL;
    wxRichTextDrawingContext context(& GetBuffer());
    int hit = GetBuffer().HitTest(dc, context, pt, position, & obj, & c);
    containerObj = wxDynamicCast(c, wxRichTextParagraphLayoutBox);
#else
    int hit = GetBuffer().HitTest(dc, pt, position);
#endif

    if (hit != wxRICHTEXT_HITTEST_NONE && containerObj)
    {
        caretAtLineStart = false;

        if (hit & wxRICHTEXT_HITTEST_BEFORE)
        {
            // If we're at the start of a line (but not first in para)
            // then we should keep the caret showing at the start of the line
            // by showing the m_caretAtLineStart flag.
            wxRichTextParagraph* para = containerObj->GetParagraphAtPosition(position);
            wxRichTextLine* line = containerObj->GetLineAtPosition(position);

            if (line && para && line->GetAbsoluteRange().GetStart() == position && para->GetRange().GetStart() != position)
                caretAtLineStart = true;
            position --;
        }

        return position;
    }
    else
        return -2;

#if 0
    long position = 0;
    wxPoint logicalPt;
    CalcUnscrolledPosition(pos.x, pos.y, & logicalPt.x, & logicalPt.y);

    int hit = GetBuffer().HitTest(dc, logicalPt, position);
    
    if (hit != wxRICHTEXT_HITTEST_NONE)
    {
        if (hit == wxRICHTEXT_HITTEST_BEFORE)
            return position;
        else
            return position /* +1 */;
    }
    else
        return -2;
#endif
}

/// Context menu creation
void wxRichTextCtrlEx::CreateContextMenu()
{
    if (m_contextMenuEx)
        delete m_contextMenuEx;
    m_contextMenuEx = new wxMenu;

    m_contextMenuEx = new wxMenu;
    m_contextMenuEx->Append(wxID_UNDO, _("&Undo"));
    m_contextMenuEx->Append(wxID_REDO, _("&Redo"));
    m_contextMenuEx->AppendSeparator();
    m_contextMenuEx->Append(wxID_CUT, _("Cu&t"));
    m_contextMenuEx->Append(wxID_COPY, _("&Copy"));
    m_contextMenuEx->Append(wxID_PASTE, _("&Paste"));
    m_contextMenuEx->Append(wxID_CLEAR, _("&Delete"));
    m_contextMenuEx->AppendSeparator();
    m_contextMenuEx->Append(wxID_SELECTALL, _("Select &All"));
    m_contextMenuEx->AppendSeparator();
    CreateFormattingMenuItems(m_contextMenuEx);
    m_contextMenuEx->AppendSeparator();

    m_contextMenuEx->Append(wxID_RICHTEXT_INSERT_PICTURE, _("Insert &Picture..."), _("Inserts a picture"));
    m_contextMenuEx->Append(wxID_RICHTEXT_INSERT_SYMBOL, _("Insert Symb&ol..."), _("Inserts a symbol"));
    m_contextMenuEx->Append(wxID_RICHTEXT_INSERT_URL, _("Insert &URL..."), _("Inserts a web location"));

    if (GetStyleSheet())
    {
        m_paragraphStyleNames.Clear();
        m_characterStyleNames.Clear();
        m_boxStyleNames.Clear();

        wxMenu* styleMenu = new wxMenu;
        m_contextMenuEx->AppendSeparator();
        m_contextMenuEx->AppendSubMenu(styleMenu, _("&Styles"));

        wxMenu* paragraphStyleMenu = new wxMenu;
        
        size_t i;
        for (i = 0; i < GetStyleSheet()->GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* style = GetStyleSheet()->GetParagraphStyle(i);
            m_paragraphStyleNames.Add(style->GetName());
        }
        m_paragraphStyleNames.Sort();

        for (i = 0; i < m_paragraphStyleNames.GetCount(); i++)
        {
            const wxString& name = m_paragraphStyleNames[i];

            // Filter out automatic styles - NO, don't.
            // if (!wxAutomaticStylesHelper::IsAutomaticStyle(style->GetName()))
            {
                int cmd = wxRICHTEXTCTRLEX_COMMAND_RANGE_START + i;
                paragraphStyleMenu->Append(cmd, name);

                if (!IsEditable())
                    paragraphStyleMenu->Enable(cmd, false);
            }
        }
        styleMenu->AppendSubMenu(paragraphStyleMenu, _("&Paragraph Styles"));

        if (GetStyleSheet()->GetCharacterStyleCount() > 0)
        {
            wxMenu* characterStyleMenu = new wxMenu;
            size_t j;
            for (j = 0; j < GetStyleSheet()->GetCharacterStyleCount(); j++)
            {
                wxRichTextCharacterStyleDefinition* style = GetStyleSheet()->GetCharacterStyle(j);
                m_characterStyleNames.Add(style->GetName());
            }
            m_characterStyleNames.Sort();

            for (j = 0; j < m_characterStyleNames.GetCount(); j++)
            {
                const wxString& name = m_characterStyleNames[j];
                int cmd = wxRICHTEXTCTRLEX_CHARSTYLE_COMMAND_RANGE_START + j;
                characterStyleMenu->Append(cmd, name);
                if (!IsEditable())
                    characterStyleMenu->Enable(cmd, false);
            }
            styleMenu->AppendSubMenu(characterStyleMenu, _("&Character Styles"));
        }
#ifdef wxHAVE_RICHTEXT2
        // TODO: Change this test when we apply this to images and any other objects we might be on
        if (GetStyleSheet()->GetBoxStyleCount() > 0 && GetFocusObject() && GetFocusObject() != & GetBuffer())
        {
            wxMenu* boxStyleMenu = new wxMenu;
            size_t j;
            for (j = 0; j < GetStyleSheet()->GetBoxStyleCount(); j++)
            {
                wxRichTextBoxStyleDefinition* style = GetStyleSheet()->GetBoxStyle(j);
                m_boxStyleNames.Add(style->GetName());
            }
            m_boxStyleNames.Sort();

            for (j = 0; j < m_boxStyleNames.GetCount(); j++)
            {
                const wxString& name = m_boxStyleNames[j];
                int cmd = wxRICHTEXTCTRLEX_BOXSTYLE_COMMAND_RANGE_START + j;
                boxStyleMenu->Append(cmd, name);
                if (!IsEditable())
                    boxStyleMenu->Enable(cmd, false);
            }
            styleMenu->AppendSubMenu(boxStyleMenu, _("&Box Styles"));
        }
#endif
    }

    CreateCustomContentMenuItems(m_contextMenuEx);
}

/// Create formatting menu items (font, paragraph, styles, maybe table)
void wxRichTextCtrlEx::CreateFormattingMenuItems(wxMenu* menu)
{
#ifdef wxHAVE_RICHTEXT2
    menu->Append(wxID_RICHTEXT_TEXT_PROPERTIES, _("C&haracter..."));
#else
    menu->Append(wxID_RICHTEXT_TEXT_PROPERTIES, _("&Font..."));
#endif
    menu->Append(wxID_RICHTEXT_PARAGRAPH_PROPERTIES, _("&Paragraph..."));
    menu->Append(wxID_RICHTEXT_EDIT_STYLES, _("Edit St&yles..."));
}

/// Respond to style command from context menu
void wxRichTextCtrlEx::OnStyle(wxCommandEvent& event)
{
    if (!IsEditable())
        return;

    if (event.GetId() >= wxRICHTEXTCTRLEX_COMMAND_RANGE_START && event.GetId() <= wxRICHTEXTCTRLEX_COMMAND_RANGE_END)
    {
        int i = event.GetId() - wxRICHTEXTCTRLEX_COMMAND_RANGE_START;
        if (GetStyleSheet() && i >= 0 && i < (int) m_paragraphStyleNames.GetCount())
        {
            const wxString& name = m_paragraphStyleNames[i];
            wxRichTextParagraphStyleDefinition* def = GetStyleSheet()->FindParagraphStyle(name);
            if (def)
            {
                wxAutomaticStylesHelper helper(this);

                wxRichTextAttr attr;
                attr.SetParagraphStyleName(def->GetName());

                helper.ApplyToSelection(attr, wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_RESET);
            }
        }
    }
    else
        event.Skip();
}

/// Does this range have any character attributes?
static bool wxRichTextRangeHasCharacterStyle(wxRichTextParagraphLayoutBox& buffer, const wxRichTextRange& range)
{
    wxRichTextObjectList::compatibility_iterator node = buffer.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = (wxRichTextParagraph*) node->GetData();
        if (!(para->GetRange().GetStart() > range.GetEnd() || para->GetRange().GetEnd() < range.GetStart()))
        {
            wxRichTextRange paraRange(para->GetRange());
            paraRange.LimitTo(range);
            
            wxRichTextObjectList::compatibility_iterator childNode = para->GetChildren().GetFirst();
            
            while (childNode)
            {
                wxRichTextObject* child = childNode->GetData();
                if (!(child->GetRange().GetStart() > range.GetEnd() || child->GetRange().GetEnd() < range.GetStart()))
                {
                    if (child->GetAttributes().GetFlags() != 0)
                        return true;
                }
                
                childNode = childNode->GetNext();
            }
        }
        node = node->GetNext();
    }
    
    return false;
}

// Respond to character style command from context menu
void wxRichTextCtrlEx::OnCharacterStyle(wxCommandEvent& event)
{
    if (!IsEditable())
        return;

    if (event.GetId() >= wxRICHTEXTCTRLEX_CHARSTYLE_COMMAND_RANGE_START && event.GetId() <= wxRICHTEXTCTRLEX_CHARSTYLE_COMMAND_RANGE_END)
    {
        int i = event.GetId() - wxRICHTEXTCTRLEX_CHARSTYLE_COMMAND_RANGE_START;
        if (GetStyleSheet() && i >= 0 && i < (int) m_characterStyleNames.GetCount())
        {
            const wxString& name = m_characterStyleNames[i];

            wxRichTextCharacterStyleDefinition* def = GetStyleSheet()->FindCharacterStyle(name);
            if (def)
            {
                wxAutomaticStylesHelper helper(this);

                // Apply only the attributes, not the name, so it combines with any existing
                // attributes.

                // Alternative; if there are no attributes already in the selection,
                // apply the whole style. So you could clear the text and then apply
                // the style in order to apply the named style.

                wxRichTextAttr attr = def->GetStyleMergedWithBase(GetStyleSheet());
                attr.SetCharacterStyleName(def->GetName());

                // If there are no attributes, apply the complete style including name. Otherwise,
                // merge with existing by calling ApplyToSelection with no style name.
#if defined(wxHAVE_RICHTEXT2)
                wxRichTextParagraphLayoutBox* container = wxDynamicCast(GetFocusObject(), wxRichTextParagraphLayoutBox);
                if (!container)
                    return;

                if (wxRichTextRangeHasCharacterStyle(* container, GetInternalSelectionRange()))
#else
                if (wxRichTextRangeHasCharacterStyle(GetBuffer(), GetInternalSelectionRange()))
#endif
                {
                    attr.SetCharacterStyleName(wxEmptyString);
                    attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);
                }

                helper.ApplyToSelection(attr, wxRICHTEXT_SETSTYLE_WITH_UNDO/*|wxRICHTEXT_SETSTYLE_RESET*/);
            }
        }
    }
    else
        event.Skip();
}

#ifdef wxHAVE_RICHTEXT2
// Respond to box style command from context menu
void wxRichTextCtrlEx::OnBoxStyle(wxCommandEvent& event)
{
    if (!IsEditable())
        return;

    if (event.GetId() >= wxRICHTEXTCTRLEX_BOXSTYLE_COMMAND_RANGE_START && event.GetId() <= wxRICHTEXTCTRLEX_BOXSTYLE_COMMAND_RANGE_END)
    {
        int i = event.GetId() - wxRICHTEXTCTRLEX_BOXSTYLE_COMMAND_RANGE_START;
        if (GetStyleSheet() && i >= 0 && i < (int) m_boxStyleNames.GetCount())
        {
            const wxString& name = m_boxStyleNames[i];

            wxRichTextBoxStyleDefinition* def = GetStyleSheet()->FindBoxStyle(name);

            if (def && GetFocusObject() && GetFocusObject() != & GetBuffer())
            {
                wxRichTextAttr attr = def->GetStyleMergedWithBase(GetStyleSheet());
                attr.GetTextBoxAttr().SetBoxStyleName(def->GetName());
                SetStyle(GetFocusObject(), attr);
            }
        }
    }
    else
        event.Skip();
}
#endif


/// Set default paragraph style when the buffer is reset
void wxRichTextCtrlEx::OnBufferReset(wxRichTextEvent& event)
{
    if (event.GetEventObject() != this || m_defaultParagraphStyle.IsEmpty())
    {
        event.Skip();
        return;
    }
#ifdef wxHAVE_RICHTEXT2
    wxRichTextAttr attr;
    attr.SetParagraphStyleName(m_defaultParagraphStyle);
    event.GetContainer()->SetDefaultStyle(attr);
    if (event.GetContainer() != & GetBuffer())
    {
        wxRichTextAttr attributes;
        attributes.SetFont(GetFont());
        attributes.SetTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
        event.GetContainer()->SetBasicStyle(attributes);
    }
#else
    SetDefaultParagraphStyle(m_defaultParagraphStyle);
#endif
}

// Intercept key presses
void wxRichTextCtrlEx::OnCharacter(wxRichTextEvent& event)
{
    if (event.GetId() != GetId())
    {
        event.Skip();
        return;
    }

#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
    HideHtmlToolTip();
#endif

    if (m_ignoreUpdate)
        return;

    if (wxRichTextAutoReplaceDatabase::Get())
        wxRichTextAutoReplaceDatabase::Get()->ApplyAutoReplace(this, event.GetPosition(), event.GetCharacter());

#ifdef wxHAVE_RICHTEXT2
    if (GetAutomaticSpellChecking())
    {
        // Use current position, in case it has been changed by auto-replace
        m_automaticSpellCheckingHelper.InformCharacter(GetCaretPosition()+1, event.GetCharacter());
    }
#endif

    //else
    //    event.Skip();
}

#ifdef wxHAVE_RICHTEXT2

// Intercept key presses before processing by the control
void wxRichTextCtrlEx::OnPreprocessCharacter(wxRichTextEvent& event)
{
    if (event.GetId() != GetId())
    {
        event.Skip();
        return;
    }

    if (event.GetCharacter() == (wxChar) WXK_TAB && ProcessTabCharacter(event.GetFlags()))
        event.Veto();
}

bool wxRichTextCtrlEx::ProcessTabCharacter(int flags)
{
    wxRichTextCell* cell = wxDynamicCast(GetFocusObject(), wxRichTextCell);
    if (cell)
    {
        wxRichTextTable* table = wxDynamicCast(cell->GetParent(), wxRichTextTable);
        int row, col;
        if (table->GetCellRowColumnPosition(cell->GetRange().GetStart(), row, col))
        {
            int direction = 1;
            if (flags & wxRICHTEXT_SHIFT_DOWN)
                direction = -1;

            int rowCount = table->GetRowCount();
            int colCount = table->GetColumnCount();

            if (direction == 1)
            {
                do
                {
                    col ++;
                    if (col >= colCount)
                    {
                        col = 0;
                        row ++;

                    }
                }
                while ((row < rowCount) && (!table->GetCell(row, col)->IsShown()));

                if (row >= rowCount)
                {
                    // Add a row, as per Word and LibreOffice.
                    wxRichTextTable* newTable = RichTextUtilities::InsertTableRowsWithUndo(this, table, row-1, 1, false /* insertBefore */);
                    if (newTable)
                    {
                        wxRichTextCell* newCell = newTable->GetCell(row, 0);
                        if (newCell && newCell->IsShown())
                            SetFocusObject(newCell);
                    }
                }
                else if (table->GetCell(row, col)->IsShown())
                    SetFocusObject(table->GetCell(row, col));
            }
            else
            {
                do
                {
                    col --;
                    if (col == -1)
                    {
                        col = table->GetColumnCount()-1;
                        row --;
                    }
                }
                while ((row >= 0) && (!table->GetCell(row, col)->IsShown()));

                if (row >= 0 && table->GetCell(row, col)->IsShown())
                    SetFocusObject(table->GetCell(row, col));
            }
        }
        return true;
    }
    return false;
}

// Override backspace key processing. Now deletes or clears table rows and columns if selected.
bool wxRichTextCtrlEx::ProcessBackKey(wxKeyEvent& event, int flags)
{
    if (HasUnfocusedSelection() && !HasSelection() && IsEditable())
    {
        DeleteSelectedContent();
        return true;
    }

    return wxRichTextCtrl::ProcessBackKey(event, flags);
}

// Override selected content deletion to deal with table cells
bool wxRichTextCtrlEx::DeleteSelectedContent(long* newPos)
{
    int flags = 0;
    return DoDeleteSelectedContent(newPos, flags);
}

// Override selected content deletion to deal with table cells
bool wxRichTextCtrlEx::DoDeleteSelectedContent(long* newPos, int& flags)
{
    if (HasUnfocusedSelection() && !HasSelection() && IsEditable())
    {
        wxRichTextSelection selection = GetSelection();
        wxRichTextParagraphLayoutBox* container = selection.GetContainer();
        wxRichTextTable* table = wxDynamicCast(container, wxRichTextTable);

        if (table)
        {
            wxRichTextTableBlock block;
            wxRichTextTable* newTable = new wxRichTextTable(*table);
            wxString actionName;
            bool restoreFocusObject = false;
            bool deleteTable = false;
            int cellRow = -1, cellCol = -1;

            wxRichTextCell* cell = wxRichTextTableBlock::GetFocusedCell(this);
            if (cell)
                table->GetCellRowColumnPosition(cell->GetRange().GetStart(), cellRow, cellCol);

            if (block.ComputeBlockForSelection(table, this, false))
            {
                if (block.IsWholeTable(table))
                {
                    deleteTable = true;
                    actionName = _("Delete Text");
                    cellRow = -1; cellCol = -1;
                }
                else if (block.ColStart() == 0 && block.ColEnd() == table->GetColumnCount()-1)
                {
                    // Delete row(s)
                    RichTextUtilities::DeleteTableRows(newTable, block.RowStart(), block.RowEnd() - block.RowStart() + 1);
                    actionName = _("Delete Rows");
                }
                else if (block.RowStart() == 0 && block.RowEnd() == table->GetRowCount()-1)
                {
                    // Delete column(s)
                    RichTextUtilities::DeleteTableColumns(newTable, block.ColStart(), block.ColEnd() - block.ColStart() + 1);
                    actionName = _("Delete Columns");
                }
                else
                {
                    // Clear the cells
                    RichTextUtilities::DeleteTableCellContent(newTable, block);
                    actionName = _("Delete Text");
                    restoreFocusObject = true;
                }

                if (cellRow >= newTable->GetRowCount())
                {
                    if (newTable->GetRowCount() > 0)
                    {
                        cellRow = newTable->GetRowCount() - 1;
                        flags |= DeleteSelection_RowsEnd;
                    }
                    else
                        cellRow = -1;
                }

                if (cellCol >= newTable->GetColumnCount())
                {
                    if (newTable->GetColumnCount() > 0)
                    {
                        cellCol = newTable->GetColumnCount() - 1;
                        flags |= DeleteSelection_ColsEnd;
                    }
                    else
                        cellCol = -1;
                }

                if (cellRow != -1 && cellRow != -1)
                    restoreFocusObject = true;

                SelectNone();

                if (deleteTable)
                {
                    delete newTable;
                    wxRichTextParagraphLayoutBox* container = table->GetParentContainer();
                    SetFocusObject(container);
                    Delete(table->GetRange().FromInternal());
                    flags = 0;
                }
                else
                {
                    wxRichTextAction* action = new wxRichTextAction(NULL, actionName, wxRICHTEXT_CHANGE_OBJECT, & GetBuffer(), table->GetParentContainer(), this);
                    action->SetOldAndNewObjects(table, newTable);
                    action->SetPosition(table->GetRange().GetStart());
                    action->SetRange(table->GetRange());
                    GetBuffer().SubmitAction(action);

                    if (restoreFocusObject && cellRow != -1 && cellCol != -1)
                    {
                        wxRichTextCell* newCell = newTable->GetCell(cellRow, cellCol);
                        if (newCell)
                            SetFocusObject(newCell);
                    }
                }

                if (newPos)
                    (*newPos) = GetCaretPosition() + 1;
            }

            return true;
        }
    }

    return wxRichTextCtrl::DeleteSelectedContent(newPos);
}


#endif

/// Filter out special objects
bool wxRichTextCtrlEx::SetDefaultStyle(const wxTextAttrEx& style)
{
    if (style.HasURL() && style.GetURL().Find(wxT("object:")) == 0)
    {
        wxTextAttrEx attr(style);
        attr.SetURL(wxEmptyString);
        attr.SetFlags(attr.GetFlags()&~wxTEXT_ATTR_URL);
        return GetBuffer().SetDefaultStyle(attr);
    }
    else
        return GetBuffer().SetDefaultStyle(style);
}

#ifdef wxHAVE_RICHTEXT2

// Returns @true if we can edit the object's properties via a GUI.
bool wxRichTextCtrlEx::CanEditProperties(wxRichTextObject* obj) const
{
    return obj->CanEditProperties();
}

// Edits the object's properties via a GUI.
bool wxRichTextCtrlEx::EditProperties(wxRichTextObject* obj, wxWindow* parent)
{
    wxRichTextSpecialObjectTemplates* templates = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates();

    if (templates && wxRichTextSpecialObject::IsSpecialObject(obj))
    {
        wxRichTextSpecialObject specialObj(obj);
        if (specialObj.IsValid() && specialObj.GetName() != wxT("image-properties"))
        {
            wxRichTextSpecialObjectTemplate* templ = templates->FindObjectTemplate(specialObj.GetName());
            if (templ)
            {
                wxRichTextRange range;
                if (obj->IsTopLevel())
                    range = obj->GetOwnRange();
                else
                    range = obj->GetRange();

                specialObj.ApplyTemplate(templ);
                templ->ShowEditor(this, specialObj, range.FromInternal(), obj);
                
                // Needed on Mac for some reason
                SetFocus();
                
                return true;
            }
        }
    }

    wxRichTextSizePage::ShowAlignmentControls(false);
    //wxRichTextSizePage::ShowPositionModeControls(false);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(false);

    static int s_EditPropertiesNestedCount = 0;

    s_EditPropertiesNestedCount ++;

    bool success = false;

    if (obj->IsKindOf(CLASSINFO(wxRichTextImage)) && wxRichTextFormattingDialog::GetFormattingDialogFactory()->IsKindOf(CLASSINFO(wxRichTextEnhancedFormattingDialogFactory)))
    {
        success = EditImageProperties(obj, parent);
    }
    else if ((obj->GetClassInfo() == CLASSINFO(wxRichTextBox)) && wxRichTextFormattingDialog::GetFormattingDialogFactory()->IsKindOf(CLASSINFO(wxRichTextEnhancedFormattingDialogFactory)))
    {
        success = EditBoxProperties(obj, parent);
    }
    else if (obj->IsKindOf(CLASSINFO(wxRichTextCell)) && wxRichTextFormattingDialog::GetFormattingDialogFactory()->IsKindOf(CLASSINFO(wxRichTextEnhancedFormattingDialogFactory)))
    {
        success = EditCellProperties(obj, parent);
    }
    else
    {
        success = obj->EditProperties(parent, & GetBuffer());
    }

    s_EditPropertiesNestedCount --;

    if (s_EditPropertiesNestedCount == 0)
    {
        wxRichTextSizePage::ShowAlignmentControls(true);
        wxRichTextSizePage::ShowPositionModeControls(true);
        wxRichTextSizePage::ShowRightBottomPositionControls(true);
    }

    // Needed on Mac for some reason
    SetFocus();

    return success;
}

// Edits image properties via a GUI.
bool wxRichTextCtrlEx::EditImageProperties(wxRichTextObject* obj, wxWindow* parent)
{
    wxRichTextSpecialObject specialObj(obj);

    wxRichTextSpecialObjectTemplate* templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("image-properties"));
    if (templ)
        return templ->ShowEditor(this, specialObj, wxRichTextRange(), obj);
    else
        return false;
}

// Edits box properties.
bool wxRichTextCtrlEx::EditBoxProperties(wxRichTextObject* obj, wxWindow* parent)
{
    wxRichTextBox* newBoxObj = DoEditBoxProperties(obj, wxRichTextAttr(), parent);
    if (newBoxObj)
    {
        wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Box Properties"), wxRICHTEXT_CHANGE_OBJECT, & GetBuffer(), obj->GetParentContainer(), this);
        action->SetOldAndNewObjects(obj, newBoxObj);
        action->SetPosition(obj->GetRange().GetStart());
        action->SetRange(obj->GetRange());
        GetBuffer().SubmitAction(action);

        if (BatchingUndo())
            EndBatchUndo();

        return true;
    }
    else
        return false;
}

// Edits box properties.
wxRichTextBox* wxRichTextCtrlEx::DoEditBoxProperties(wxRichTextObject* obj, const wxRichTextAttr& defaultAttr, wxWindow* parent)
{
    wxRichTextSizePage::ShowAlignmentControls(true);
    wxRichTextSizePage::ShowPositionControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(false);
    wxRichTextSizePage::ShowMoveObjectControls(false);
    wxRichTextSizePage::EnablePositionAndSizeUnits(true);
    wxRichTextSizePage::EnablePositionAndSizeCheckboxes(true);

    bool success = false;

    wxRichTextBox* boxObj = wxDynamicCast(obj, wxRichTextBox);

    wxRichTextObjectPropertiesData advancedPropertiesData;
    advancedPropertiesData.SetPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));
    if (obj)
        advancedPropertiesData.CopyFromObject(obj);

    wxRichTextAttr oldAttributes = boxObj ? boxObj->GetAttributes() : defaultAttr;
    wxRichTextProperties oldProperties;
    if (boxObj)
         oldProperties = boxObj->GetProperties();

    // For wxRICHTEXT_FORMAT_OBJECT_PROPERTIES (advanced properties)
    wxRichTextObjectPropertiesPage::ShowBoldHeaders(true);

    wxRichTextFormattingDialog dialog(wxRICHTEXT_FORMAT_OBJECT_PROPERTIES|wxRICHTEXT_FORMAT_BOX|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS|wxRICHTEXT_FORMAT_BORDERS|wxRICHTEXT_FORMAT_BACKGROUND,
        wxGetTopLevelParent(parent), _("Box Properties"));
    wxRichTextCustomColours customColours(& dialog);
    dialog.SetObject(obj);

    bool oldAside = false;
    if (obj)
        oldAside = (obj->GetProperties().HasProperty(wxT("Aside")) && obj->GetProperties().GetPropertyBool(wxT("Aside")));

    wxRichTextBoxPage* boxPage = wxDynamicCast(dialog.FindPage(CLASSINFO(wxRichTextBoxPage)), wxRichTextBoxPage);
    if (boxPage)
    {
        //boxPage->SetInfo(info);
        boxPage->SetRichTextCtrl(this);
        boxPage->SetAside(oldAside);
        boxPage->PopulateBoxStyles(GetStyleSheet(), oldAttributes.GetTextBoxAttr().GetBoxStyleName());
    }

    wxRichTextObjectPropertiesPage* advancedPropertiesPage = wxDynamicCast(dialog.FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (advancedPropertiesPage)
    {
        if (obj)
            advancedPropertiesPage->SetProperties(obj->GetProperties());
        advancedPropertiesPage->SetData(advancedPropertiesData);
        advancedPropertiesPage->SetReadOnly(!IsEditable());
    }

    wxRichTextBox* newBoxObj = NULL;

    dialog.SetAttributes(oldAttributes);
    if (dialog.ShowModal() == wxID_OK)
    {
        bool createdAutoStyle = false;

        // First modify the dialog's m_attributes by finding or creating
        // a new box style, if necessary. Then ApplyStyle will pass the new name
        // to the object
        wxRichTextAttr attr = dialog.GetAttributes();
        if (RichTextUtilities::ProcessBoxStyleNameandAttributeChanges(oldAttributes, attr, GetStyleSheet()))
            createdAutoStyle = true;
        dialog.SetAttributes(attr);

        if (obj)
        {
            BeginBatchUndo(_("Change Box Properties"));

            // By passing wxRICHTEXT_SETSTYLE_RESET, indeterminate attributes set by the user will be set as
            // indeterminate in the object.
            if (obj)
                dialog.ApplyStyle(this, wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_RESET|wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY);
        }

        if (boxObj)
            newBoxObj = (wxRichTextBox*) boxObj->Clone();
        else
        {
            newBoxObj = new wxRichTextBox;
            newBoxObj->SetAttributes(dialog.GetAttributes());
        }

        // Remove the special object URL if we have it, since we are now
        // using new-style properties.
        if (boxPage && advancedPropertiesPage)
        {
            bool newAside = boxPage->GetAside();

            // Apply properties changed in the advanced properties tab
            if (!(advancedPropertiesData == advancedPropertiesPage->GetData()) || (newAside != oldAside))
            {
                advancedPropertiesPage->GetData().CopyToObject(newBoxObj);

                if (newAside != oldAside)
                    newBoxObj->GetProperties().SetProperty(wxT("Aside"), newAside);
            }
        }

        if (createdAutoStyle)
        {
            // Must notify of style changes in the rich text control style sheet
            wxBusyCursor busyCursor;
            RichTextUtilities::NotifyStyleSheetChanged(this);
        }

        success = true;
    }
    else
        success = false;

    wxRichTextSizePage::ShowAlignmentControls(true);
    wxRichTextSizePage::ShowPositionModeControls(true);
    wxRichTextSizePage::ShowRightBottomPositionControls(true);

    return newBoxObj;
}

// Edit properties via a GUI
bool wxRichTextCtrlEx::EditCellProperties(wxRichTextObject* obj, wxWindow* parent)
{
    // We need to gather common attributes for all selected cells.

    wxRichTextCell* cell = wxDynamicCast(obj, wxRichTextCell);
    if (!cell)
        return false;

    wxRichTextTable* table = wxDynamicCast(cell->GetParent(), wxRichTextTable);
    if (!table)
        return false;

    int row = 0, col = 0;
    table->GetCellRowColumnPosition(cell->GetRange().GetStart(), row, col);

    bool multipleCells = false;
    wxRichTextAttr attr;

    wxRichTextSelection sel = GetSelection();
    if (table && GetSelection().IsValid() && GetSelection().GetContainer() == cell->GetParent())
    {
        wxRichTextAttr clashingAttr, absentAttr;
        size_t i;
        int selectedCellCount = 0;
        for (i = 0; i < sel.GetCount(); i++)
        {
            const wxRichTextRange& range = sel[i];
            wxRichTextCell* c = table->GetCell(range.GetStart());
            if (c)
            {
                wxRichTextAttr cellStyle = c->GetAttributes();

                c->CollectStyle(attr, cellStyle, clashingAttr, absentAttr);

                selectedCellCount ++;
            }
        }
        multipleCells = selectedCellCount > 1;
    }
    else
    {
        attr = cell->GetAttributes();
    }

    wxRichTextObjectPropertiesData advancedPropertiesData;
    advancedPropertiesData.SetPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));
    advancedPropertiesData.CopyFromObject(obj);

    wxString caption;
    if (multipleCells)
        caption = _("Multiple Cell Properties");
    else
        caption = _("Cell Properties");

    // We don't want position and floating controls for a cell.
    wxRichTextSizePage::ShowPositionControls(false);
    wxRichTextSizePage::ShowFloatingControls(false);
    wxRichTextSizePage::ShowAlignmentControls(true);

    // For wxRICHTEXT_FORMAT_OBJECT_PROPERTIES (advanced properties)
    wxRichTextObjectPropertiesPage::ShowBoldHeaders(true);
    
    int pages = wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS|wxRICHTEXT_FORMAT_BORDERS|wxRICHTEXT_FORMAT_BACKGROUND;
    if (!multipleCells)
        pages |= wxRICHTEXT_FORMAT_OBJECT_PROPERTIES;
    
    wxRichTextFormattingDialog cellDlg(pages,
        wxGetTopLevelParent(parent), caption);
    wxRichTextCustomColours customColours(& cellDlg);
    cellDlg.SetObject(cell);

    cellDlg.SetAttributes(attr);

    wxRichTextObjectPropertiesPage* advancedPropertiesPage = wxDynamicCast(cellDlg.FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (advancedPropertiesPage)
    {
        advancedPropertiesPage->SetProperties(cell->GetProperties());
        advancedPropertiesPage->SetData(advancedPropertiesData);
        advancedPropertiesPage->SetReadOnly(!IsEditable());
    }

    bool ok = (cellDlg.ShowModal() == wxID_OK);

    wxRichTextSizePage::ShowPositionControls(true);
    wxRichTextSizePage::ShowFloatingControls(true);

    if (ok)
    {
        wxRichTextAttr newAttr = cellDlg.GetAttributes();

        bool changed = (!(newAttr == attr)) ||
                       (!multipleCells && advancedPropertiesPage && !(advancedPropertiesData == advancedPropertiesPage->GetData()));

        if (changed)
        {
            BeginBatchUndo(_("Change Cell Properties"));

            if (!(newAttr == attr))
            {
                if (multipleCells)
                {
#if 1
                    RichTextUtilities::SetCellStyleAfterEditing(*table, sel, attr, newAttr, wxRICHTEXT_SETSTYLE_WITH_UNDO);
#else
                    // Apply the style; we interpret indeterminate attributes as 'don't touch this attribute'
                    // since it may represent clashing attributes across multiple objects.
                    table->SetCellStyle(sel, newAttr);
#endif
                }
                else
                    // For a single object, indeterminate attributes set by the user should be reflected in the
                    // actual object style, so pass the wxRICHTEXT_SETSTYLE_RESET flag to assign
                    // the style directly instead of applying (which ignores indeterminate attributes,
                    // leaving them as they were).
                    cellDlg.ApplyStyle(this, wxRICHTEXT_SETSTYLE_WITH_UNDO|wxRICHTEXT_SETSTYLE_RESET);
            }

            if (!multipleCells && advancedPropertiesPage)
            {
                // Apply properties changed in the advanced properties tab
                if (/* ! (info == boxPage->GetInfo()) || */ !(advancedPropertiesData == advancedPropertiesPage->GetData()))
                {
                    wxRichTextTable* newTable = (wxRichTextTable*) table->Clone();
                    wxRichTextCell* newCell = newTable->GetCell(row, col);
                    if (newCell)
                        advancedPropertiesPage->GetData().CopyToObject(newCell);

                    wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Cell Properties"), wxRICHTEXT_CHANGE_OBJECT, & GetBuffer(), table->GetParentContainer(), this);
                    action->SetOldAndNewObjects(table, newTable);
                    action->SetPosition(table->GetRange().GetStart());
                    action->SetRange(table->GetRange());
                    GetBuffer().SubmitAction(action);
                }
            }

            EndBatchUndo();
        }
    }

    // Needed on Mac for some reason
    SetFocus();

    return ok;
}

wxString wxRichTextCtrlEx::GetPropertiesMenuLabel(wxRichTextObject* obj)
{
    wxRichTextSpecialObjectTemplates* templates = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates();
    if (templates && wxRichTextSpecialObject::IsSpecialObject(obj))
    {
        wxRichTextSpecialObject specialObj(templates, obj);
        if (specialObj.IsValid() && specialObj.GetName() != wxT("image-properties") && specialObj.GetTemplate())
        {
            return specialObj.GetTemplate()->GetPropertiesMenuLabel(obj);
        }
    }

    return obj->GetPropertiesMenuLabel();
}

bool wxRichTextCtrlEx::ProcessMouseMovement(wxRichTextParagraphLayoutBox* container, wxRichTextObject* obj, long position, const wxPoint& pos)
{
    if (obj->GetClassInfo() == CLASSINFO(wxRichTextImage))
    {
        SetCursor(m_urlCursor);
        return true;
    }

    bool needDefaultProcessing = true;
    wxRichTextSpecialObjectTemplates* templates = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates();
    if (obj && templates && wxRichTextSpecialObject::IsSpecialObject(obj))
    {
        wxRichTextSpecialObject specialObj(templates, obj);
        if (specialObj.IsValid() && specialObj.GetTemplate())
        {
            if (specialObj.GetTemplate()->CanEditProperties(obj))
            {
                // Show a hand cursor
                SetCursor(m_urlCursor);
                needDefaultProcessing = false;
            }
#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
            if (wxRichTextSpecialObjectTemplate::GetEnableTooltips() && specialObj.GetTemplate()->CanShowTooltip(obj) && (!m_htmlToolTip || !(m_htmlToolTip->IsShown() && m_currentTipObject == obj)))
            {
                m_toolTipLogicalPosition = pos;
                m_currentTipObject = obj;
                m_requestedTipObject = obj;

                int delay = 1000;
                m_toolTipTimer.SetOwner(this);
                m_toolTipTimer.Start(delay, true /* one shot */);
            }
#endif
        }
#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
        else
            CancelPendingHtmlToolTip();
#endif
    }
#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
    else
        CancelPendingHtmlToolTip();
#endif

    if (needDefaultProcessing)
        return wxRichTextCtrl::ProcessMouseMovement(container, obj, position, pos);
    else
        return true;
}

#ifdef wxHAVE_RICHTEXT2
wxRichTextObject* wxRichTextCtrlEx::GetObjectForLogicalPosition(const wxPoint& logicalPt)
{
    wxRichTextObject* hitObj = NULL;
    wxRichTextObject* contextObj = NULL;

    wxRichTextParagraphLayoutBox* container = & GetBuffer();
    wxRichTextDrawingContext context(& GetBuffer());
    wxClientDC dc(this);
    PrepareDC(dc);
    dc.SetFont(GetFont());
    int flags = 0;
    long position = 0;
    int hit = container->HitTest(dc, context, GetUnscaledPoint(logicalPt), position, & hitObj, & contextObj, flags);

    if (hit != wxRICHTEXT_HITTEST_NONE && !(hit & wxRICHTEXT_HITTEST_OUTSIDE) && hitObj)
    {
        wxRichTextParagraphLayoutBox* actualContainer = wxDynamicCast(contextObj, wxRichTextParagraphLayoutBox);
        if (actualContainer)
            return hitObj;
    }
    return NULL;
}

wxPoint wxRichTextCtrlEx::GetPhysicalPositionForObject(wxRichTextObject* obj)
{
    wxPoint pt = GetPhysicalPoint(GetScaledPoint(obj->GetPosition()));
    return pt;
}

#endif

#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
void wxRichTextCtrlEx::CancelPendingHtmlToolTip()
{
    m_toolTipTimer.Stop();
    m_requestedTipObject = NULL;
    m_currentTipObject = NULL;
}

void wxRichTextCtrlEx::HideHtmlToolTip()
{
    CancelPendingHtmlToolTip();
    if (m_htmlToolTip)
        m_htmlToolTip->HideTip();
}

// Respond to tooltip events.
void wxRichTextCtrlEx::OnTooltipTimer(wxTimerEvent& event)
{
    if (event.GetEventObject() == & m_toolTipTimer)
    {
        m_toolTipTimer.Stop();
        
        // Check that the object still exists
        wxRichTextObject* obj = GetObjectForLogicalPosition(m_toolTipLogicalPosition);
        if (obj && obj == m_requestedTipObject)
        {
            wxRichTextSpecialObjectTemplates* templates = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates();
            if (obj && templates && wxRichTextSpecialObject::IsSpecialObject(obj))
            {
                wxRichTextSpecialObject specialObj(templates, obj);
                if (wxRichTextSpecialObjectTemplate::GetEnableTooltips() && specialObj.IsValid() && specialObj.GetTemplate() && specialObj.GetTemplate()->CanShowTooltip(obj))
                {
                    m_currentTipObject = obj;

                    wxColour bgColour(wxT("#FEFFBB"));
                    wxColour fgColour(*wxBLACK);

                    wxString html = specialObj.GetTemplate()->GetTooltipHTML(obj, bgColour, fgColour);
                    if (!m_htmlToolTip)
                    {
                        m_htmlToolTip = new wxHtmlToolTip(this);
                    }
                    m_currentTipObject = obj;
                    m_htmlToolTip->SetWidth(wxMin(400, GetClientSize().x));
                    m_htmlToolTip->SetTip(html);
                    m_htmlToolTip->SetShowDuration(6000);
                    wxPoint pos2 = GetPhysicalPositionForObject(obj);

                    int minX = 0;
                    int maxX = GetClientSize().x - m_htmlToolTip->GetSize().x;
                    int x = wxMin(wxMax(minX, pos2.x), maxX);

                    wxPoint pos3 = wxPoint(x, wxMax(0, (pos2.y - m_htmlToolTip->GetSize().y - 4)));
                    wxPoint pos4 = ClientToScreen(pos3);
                    m_htmlToolTip->Move(pos4);
                    m_htmlToolTip->StartShowing();
                }
            }
        }
        m_requestedTipObject = NULL;
    }
    else
        event.Skip();
}
#endif

void wxRichTextCtrlEx::OnLeftMouseClick(wxMouseEvent& event)
{
#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
    HideHtmlToolTip();
#endif
    event.Skip();
}

void wxRichTextCtrlEx::OnLeftClick(wxRichTextEvent& event)
{
    if (event.GetEventObject() != this)
    {
        event.Skip();
        return;
    }

    wxRichTextObject* obj = GetFocusObject()->GetLeafObjectAtPosition(event.GetPosition());
    if (obj && (obj->IsKindOf(CLASSINFO(wxRichTextImage)) || wxRichTextSpecialObject::IsSpecialObject(obj)))
    {
        if (!ProcessLeftClick(obj, event))
            EditProperties(obj, this);
    }
    else
    {
        event.Skip();
    }
}

void wxRichTextCtrlEx::OnRightClick(wxMouseEvent& event)
{
#if wxUSE_RICHTEXT_EDITOR_TOOLTIP
    HideHtmlToolTip();
#endif
    event.Skip();
}

#endif

void wxRichTextCtrlEx::OnTextUpdated(wxCommandEvent& event)
{
#ifdef wxHAVE_RICHTEXT2
    if (event.GetId() == GetId())
    {
        m_automaticSpellCheckingHelper.InformEdit();
    }
#endif

    event.Skip();
}

void wxRichTextCtrlEx::OnIdle(wxIdleEvent& event)
{
#ifdef __WXDEBUG__
    wxASSERT(!wxTheClipboard->IsOpened());
#endif

#ifdef wxHAVE_RICHTEXT2
    m_automaticSpellCheckingHelper.ProcessIdle();
#endif

    event.Skip();
}

/// Set the default paragraph style for the whole control
void wxRichTextCtrlEx::SetDefaultParagraphStyle(const wxString& style)
{
    m_defaultParagraphStyle = style;

    if (!m_defaultParagraphStyle.IsEmpty())
    {
        wxRichTextAttr attr;
        attr.SetParagraphStyleName(m_defaultParagraphStyle);

        // Shouldn't set full style since if it contains character attributes, they will be
        // applied to the first text fragment.
        // Unfortunately, this means that we don't have the correct paragraph styles.
        // How to get this right?
#if 0
        if (GetStyleSheet())
        {
            wxRichTextParagraphStyleDefinition* def = GetStyleSheet()->FindParagraphStyle(m_defaultParagraphStyle);
            if (def)
                attr = def->GetStyleMergedWithBase(GetStyleSheet());
        }
#endif

        SetDefaultStyle(attr);

        // Should not be necessary, since the later add empty pararaph called by Clear()/Reset() should
        // use the default style
#if 0
        if (GetBuffer().GetRange().GetLength() == 1)
        {
            wxRichTextAttr defaultStyle;
            defaultStyle.SetParagraphStyleName(m_defaultParagraphStyle);
            GetBuffer().SetStyle(GetBuffer().GetRange(), defaultStyle, wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY);
            GetBuffer().SetDirty(true);
            GetBuffer().Invalidate(wxRICHTEXT_ALL);
        }
#endif
    }
}

/// Virtual function that can be overridden to do special processing when applying a string containing XML.
/// For example, a style sheet may be re-applied and the buffer scaled.
bool wxRichTextCtrlEx::ApplyText(const wxString& text)
{
    Freeze();

    if (text.Left(5) == wxT("<?xml"))
    {
        wxRichTextXMLHandler handler;
        handler.SetFlags(wxRICHTEXT_HANDLER_CONVERT_FACENAMES);
        wxStringInputStream stream(text);

        ClearAll();

        if (handler.LoadFile(& GetBuffer(), stream))
        {
            LayoutContent();
        }
        else
            ChangeValue(text);
    }
    else
        ChangeValue(text);
    
    Thaw();

    return true;
}

bool wxRichTextCtrlEx::CanCopy() const
{
    if (m_contextObject && m_contextObject->IsKindOf(CLASSINFO(wxRichTextImage)))
        return true;
#ifdef wxHAVE_RICHTEXT2
    if (m_contextObject && m_contextObject->IsKindOf(CLASSINFO(wxRichTextImageField)))
        return true;
#endif
#ifdef wxHAVE_RICHTEXT2
    return (HasSelection() || HasUnfocusedSelection());
#else
    return wxRichTextCtrl::CanCopy();
#endif
}

bool wxRichTextCtrlEx::CanCut() const
{
    if (m_contextObject && m_contextObject->IsKindOf(CLASSINFO(wxRichTextImage)))
        return true;
#ifdef wxHAVE_RICHTEXT2
    if (m_contextObject && m_contextObject->IsKindOf(CLASSINFO(wxRichTextImageField)))
        return true;
#endif
#ifdef wxHAVE_RICHTEXT2
    return IsEditable() && ((HasSelection() && CanDeleteRange(* GetFocusObject(), GetSelectionRange())) ||
        HasUnfocusedSelection());
#else
    return wxRichTextCtrl::CanCut();
#endif
}

bool wxRichTextCtrlEx::CanClear() const
{
    if (m_contextObject && m_contextObject->IsKindOf(CLASSINFO(wxRichTextImage)))
        return true;
#ifdef wxHAVE_RICHTEXT2
    if (m_contextObject && m_contextObject->IsKindOf(CLASSINFO(wxRichTextImageField)))
        return true;
#endif
    
    return wxRichTextCtrl::CanDeleteSelection();
}

void wxRichTextCtrlEx::OnClear(wxCommandEvent& WXUNUSED(event))
{
    DoClear();
}

void wxRichTextCtrlEx::OnUpdateClear(wxUpdateUIEvent& event)
{
    event.Enable(CanClear());
}

// the name Clear is already taken, this is for the Delete command
void wxRichTextCtrlEx::DoClear()
{
    if (CanClear())
    {
        if (HasSelection())
        {
            DeleteSelection();
        }
        else if (m_contextObject &&
            (m_contextObject->IsKindOf(CLASSINFO(wxRichTextImage))
#ifdef wxHAVE_RICHTEXT2
            || m_contextObject->IsKindOf(CLASSINFO(wxRichTextImageField))
#endif
            ))
        {
            wxRichTextRange range = m_contextObject->GetRange();
#ifdef wxHAVE_RICHTEXT2
            if (m_contextObject != GetFocusObject())
                GetFocusObject()->DeleteRangeWithUndo(range, this, & GetBuffer());
#else
            GetBuffer().DeleteRangeWithUndo(range, this);
#endif
            // TODO: move and redo caret?
            LayoutContent();
            Refresh(false);
        }
    }
}

/// Copies a bitmap data object to the clipboard
bool wxRichTextCtrlEx::CopyImageToClipboard(wxDataObjectComposite* composite, wxRichTextImage* richTextImage)
{
    wxBitmap bitmap;

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxSize imageCacheSize(richTextImage->GetImageCache().GetWidth(), richTextImage->GetImageCache().GetHeight());
    if (richTextImage->GetImageCache().IsOk() && richTextImage->GetOriginalImageSize() == wxSize(richTextImage->GetImageCache().GetWidth(), richTextImage->GetImageCache().GetHeight()))
        bitmap = richTextImage->GetImageCache();
    else
    {
        wxImage image;
        if (richTextImage->GetImageBlock().Load(image))
        {
#if 0
            // Workaround for losing alpha: http://trac.wxwidgets.org/ticket/3019
            // Doesn't fix the black image problem in this instance
            if (image.HasMask())
                image.InitAlpha();
#endif
            bitmap = wxBitmap(image);
        }
    }
#else
    if (!richTextImage->GetImage().IsOk())
        richTextImage->LoadFromBlock();
    if (richTextImage->GetImage().IsOk())
        bitmap = wxBitmap(richTextImage->GetImage());
#endif

#ifdef wxHAVE_RICHTEXT2
    if (richTextImage->GetImageBlock().GetImageType() == wxBITMAP_TYPE_PNG && GetCopyPNGToClipboard())
        composite->Add(new wxPNGDataObject(richTextImage->GetImageBlock()));
#endif

    // Seems to be OK on Linux without this.
#if defined(__WXMSW__) || defined(__WXMAC__)
    if (bitmap.GetMask() || bitmap.HasAlpha())
        ImageUtilities::DrawBitmapOnBackground(bitmap, *wxWHITE);
#endif

    if (bitmap.IsOk())
    {
        composite->Add(new wxBitmapDataObject(bitmap));
        return true;
    }

    return false;
}

#ifdef wxHAVE_RICHTEXT2
bool wxRichTextCtrlEx::CopyImageToClipboard(wxDataObjectComposite* composite, wxRichTextImageField* richTextImage)
{
    wxBitmap bitmap;

    wxSize imageCacheSize(richTextImage->GetImageCache().GetWidth(), richTextImage->GetImageCache().GetHeight());
    if (richTextImage->GetImageCache().IsOk() && richTextImage->GetOriginalImageSize() == wxSize(richTextImage->GetImageCache().GetWidth(), richTextImage->GetImageCache().GetHeight()))
        bitmap = richTextImage->GetImageCache();
    else
    {
        wxImage image;
        if (richTextImage->GetImageBlock().Load(image))
        {
            bitmap = wxBitmap(image);
        }
    }

    int copyCount = 0;

#ifdef wxHAVE_RICHTEXT2
    if (richTextImage->GetImageBlock().GetImageType() == wxBITMAP_TYPE_PNG && GetCopyPNGToClipboard())
        composite->Add(new wxPNGDataObject(richTextImage->GetImageBlock()));
#endif

    // Seems to be OK on Linux without this.
#if defined(__WXMSW__) || defined(__WXMAC__)
    if (bitmap.GetMask() || bitmap.HasAlpha())
        ImageUtilities::DrawBitmapOnBackground(bitmap, *wxWHITE);
#endif

    if (bitmap.IsOk())
    {
        composite->Add(new wxBitmapDataObject(bitmap));
        copyCount ++;
    }

    if (richTextImage->HasXMLType(wxT("svg")))
    {
        wxString svg = richTextImage->GetXML(wxT("svg"));
        if (!svg.IsEmpty())
        {
            composite->Add(new wxSVGDataObject(svg));
            copyCount ++;        
        }
    }

    // Math object doesn't seem to paste back to Word, but create an object anyway in case we paste again into Jutoh
    if (richTextImage->HasXMLType(wxT("mathml")))
    {
        wxString mathML = richTextImage->GetXML(wxT("mathml"));
        if (!mathML.IsEmpty())
        {
            composite->Add(new wxMathMLDataObject(mathML));
            if (1 == wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyLong(wxT("CopyMathMLAsText")))
                composite->Add(new wxTextDataObject(mathML));
            copyCount ++;
        }
    }

    return copyCount > 0;
}

#endif

void wxRichTextCtrlEx::Copy()
{
    DoCopy();
}

bool wxRichTextCtrlEx::DoCopy()
{
    if (CanCopy())
    {
        if (HasSelection()
#ifdef wxHAVE_RICHTEXT2
            || HasUnfocusedSelection()
#endif
            )
        {
            wxRichTextRange range = GetInternalSelectionRange();
            //GetBuffer().CopyToClipboard(range);
            return CopyToClipboard(range);
        }
        else if (m_contextObject && m_contextObject->IsKindOf(CLASSINFO(wxRichTextImage)))
        {
            if (wxRichTextSpecialObject::IsSpecialObject(m_contextObject))
            {
                wxRichTextRange range = m_contextObject->GetRange();
                return CopyToClipboard(range);
            }

            wxRichTextImage* richTextImage = wxDynamicCast(m_contextObject, wxRichTextImage);
#if wxUSE_CLIPBOARD && wxUSE_DATAOBJ
            if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
            {
                wxTheClipboard->Clear();

                bool success = false;

                wxDataObjectComposite* composite = new wxDataObjectComposite;
                success = CopyImageToClipboard(composite, richTextImage);
                if (success)
                    success = UIUtilities::AddData(wxTheClipboard, composite);
                
                if (!success)
                {
                    wxTheClipboard->Close();
                    delete composite;
                    return false;
                }
                
                wxTheClipboard->Close();
                return true;
            }
#endif
        }
#ifdef wxHAVE_RICHTEXT2
        else if (m_contextObject && m_contextObject->IsKindOf(CLASSINFO(wxRichTextImageField)))
        {
            wxRichTextImageField* richTextImage = wxDynamicCast(m_contextObject, wxRichTextImageField);
#if wxUSE_CLIPBOARD && wxUSE_DATAOBJ
            if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
            {
                wxTheClipboard->Clear();

                bool success = false;

                wxDataObjectComposite* composite = new wxDataObjectComposite;
                success = CopyImageToClipboard(composite, richTextImage);

                if (success)
                    success = UIUtilities::AddData(wxTheClipboard, composite);
                
                if (!success)
                {
                    wxTheClipboard->Close();
                    delete composite;
                    return false;
                }

                wxTheClipboard->Close();
                return true;
            }
#endif
        }
#endif
    }
    return false;
}

void wxRichTextCtrlEx::Cut()
{
    if (CanCut())
    {
        if (HasSelection()
#ifdef wxHAVE_RICHTEXT2
            || HasUnfocusedSelection()
#endif
            )
        {
            wxRichTextRange range = GetInternalSelectionRange();
            if (!CopyToClipboard(range))
                return;

            bool doneDeletion = false;
#ifdef wxHAVE_RICHTEXT2
            wxRichTextCell* cell = wxRichTextTableBlock::GetFocusedCell(this);
            if (cell)
            {
                wxRichTextTable* table = wxDynamicCast(cell->GetParent(), wxRichTextTable);
                if (table)
                {
                    wxRichTextTableBlock block;
                    if (block.ComputeBlockForSelection(table, this, true))
                    {
                        if ((((block.ColEnd() - block.ColStart()) > 0) || ((block.RowEnd() - block.RowStart()) > 0)) &&
                            (!block.IsWholeTable(table)))
                        {
                            wxRichTextTable* newTable = wxDynamicCast(table->Clone(), wxRichTextTable);
                            if ((block.ColStart() == 0) && (block.ColEnd() == (table->GetColumnCount()-1)))
                            {
                                RichTextUtilities::DeleteTableRows(newTable, block.RowStart(), block.RowEnd() - block.RowStart() + 1);
                            }
                            else if ((block.RowStart() == 0) && (block.RowEnd() == (table->GetRowCount()-1)))
                            {
                                RichTextUtilities::DeleteTableColumns(newTable, block.ColStart(), block.ColEnd() - block.ColStart() + 1);
                            }
                            else
                            {
                                RichTextUtilities::DeleteTableCellContent(newTable, block);
                            }

                            SelectNone();

                            wxRichTextAction* action = new wxRichTextAction(NULL, _("Cut Cells"), wxRICHTEXT_CHANGE_OBJECT, & GetBuffer(), table->GetParentContainer(), this);
                            action->SetOldAndNewObjects(table, newTable);
                            action->SetPosition(table->GetRange().GetStart());
                            action->SetRange(table->GetRange());
                            GetBuffer().SubmitAction(action);

                            doneDeletion = true;
                        }
                    }
                }
            }
#endif
            if (!doneDeletion)
            {
                DeleteSelectedContent();
            }
            LayoutContent();
            Refresh(false);
        }
        else if (m_contextObject && (m_contextObject->IsKindOf(CLASSINFO(wxRichTextImage))
#ifdef wxHAVE_RICHTEXT2
                                     || m_contextObject->IsKindOf(CLASSINFO(wxRichTextImageField))
#endif
                                     ))
        {
            if (!DoCopy())
                return;

            wxRichTextRange range = m_contextObject->GetRange();
#ifdef wxHAVE_RICHTEXT2
            if (m_contextObject != GetFocusObject())
                GetFocusObject()->DeleteRangeWithUndo(range, this, & GetBuffer());
#else
            GetBuffer().DeleteRangeWithUndo(range, this);
#endif
            // TODO: move and redo caret?
            LayoutContent();
            Refresh(false);
        }
    }
}

void wxRichTextCtrlEx::Paste()
{
    if (CanPaste())
    {
        BeginBatchUndo(_("Paste"));

        int flags = 0;
        long newPos = GetCaretPosition();
#ifdef wxHAVE_RICHTEXT2
        if (HasUnfocusedSelection())
            flags = DeleteSelection_TableSelected;

        DoDeleteSelectedContent(& newPos, flags);
#else
        DeleteSelectedContent(& newPos);
#endif

        PasteFromClipboard(newPos, flags);

        EndBatchUndo();
    }
}

bool wxRichTextCtrlEx::CanPaste() const
{
    if ( !IsEditable()
#ifdef wxHAVE_RICHTEXT2
        || !GetFocusObject() || !CanInsertContent(* GetFocusObject(), GetCaretPosition()+1)
#endif
        )
        return false;

    return CanPasteFromClipboard();
}

/// Can we paste from the clipboard?
bool wxRichTextCtrlEx::CanPasteFromClipboard() const
{
    bool canPaste = false;
#if wxUSE_CLIPBOARD && wxUSE_DATAOBJ
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT)
#if wxUSE_UNICODE
            || wxTheClipboard->IsSupported(wxDF_UNICODETEXT)
#endif
            || wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferDataObject::GetRichTextBufferFormatId()))
#ifdef wxHAVE_RICHTEXT2
            || wxTheClipboard->IsSupported(wxDataFormat(wxOldRichTextBufferDataObject::GetOldRichTextBufferFormatId()))
            || wxTheClipboard->IsSupported(wxDataFormat(wxEmbeddedODTDataObject::GetODTDataFormatId()))
            || wxTheClipboard->IsSupported(wxDataFormat(wxMathMLDataObject::GetMathMLFormatId()))
            || wxTheClipboard->IsSupported(wxDataFormat(wxPNGDataObject::GetPNGFormatId()))
            || wxTheClipboard->IsSupported(wxDataFormat(wxSVGDataObject::GetSVGFormatId()))
#endif
            || wxTheClipboard->IsSupported(wxDF_BITMAP)
            || wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferBinaryDataObject::GetRichTextBufferFormatId()))
#if wxUSE_HTML_CLIPBOARD
            || wxTheClipboard->IsSupported(wxDF_HTML)
#endif
#if wxUSE_NATIVE_CLIPBOARD
            || wxTheClipboard->IsSupported(wxDataFormat(wxNativeDataObject::GetNativeFormatId()))
#endif
            )
        {
            canPaste = true;
        }
        wxTheClipboard->Close();
    }
#endif
    return canPaste;
}

bool wxRichTextCtrlEx::CanPasteUnformatted() const
{
    if ( !IsEditable() )
        return false;

    bool canPaste = false;
#if wxUSE_CLIPBOARD && wxUSE_DATAOBJ
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT) || wxTheClipboard->IsSupported(wxDF_UNICODETEXT) ||
            wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferDataObject::GetRichTextBufferFormatId())) ||
#ifdef wxHAVE_RICHTEXT2
            wxTheClipboard->IsSupported(wxDataFormat(wxOldRichTextBufferDataObject::GetOldRichTextBufferFormatId())) ||
#endif
            wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferBinaryDataObject::GetRichTextBufferFormatId()))
            )
        {
            canPaste = true;
        }
        wxTheClipboard->Close();
    }
#endif
    return canPaste;
}

bool wxRichTextCtrlEx::PasteUnformatted()
{
    if (CanPaste())
    {
        BeginBatchUndo(_("Paste Unformatted"));
        
        long pos = GetCaretPosition();
        DeleteSelectedContent(& pos);
        
        wxRichTextEditorContainerWindow* containerWindow = FindContainerWindow();
        if (!containerWindow)
            return false;
        
#if wxUSE_CLIPBOARD && wxUSE_DATAOBJ
        if (GetBuffer().CanPasteFromClipboard())
        {
            if (wxTheClipboard->Open())
            {
                if (wxTheClipboard->IsSupported(wxDF_TEXT) || wxTheClipboard->IsSupported(wxDF_UNICODETEXT))
                {
                    PasteFromText(pos, 0);
                }
                else if (wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferDataObject::GetRichTextBufferFormatId())))
                {
                    wxRichTextBufferDataObject data;
                    wxTheClipboard->GetData(data);
                    wxRichTextBuffer* richTextBuffer = data.GetRichTextBuffer();
                    if (richTextBuffer)
                    {
                        richTextBuffer->UpdateRanges();
#if defined(wxHAVE_RICHTEXT2)
                        wxString text = richTextBuffer->GetTextForRange(richTextBuffer->GetOwnRange());
                        wxRichTextParagraphLayoutBox* container = wxDynamicCast(GetFocusObject(), wxRichTextParagraphLayoutBox);
                        if (container)
                            container->InsertTextWithUndo(& GetBuffer(), pos+1, text, this, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
#else
                        wxString text = richTextBuffer->GetTextForRange(richTextBuffer->GetRange());
                        GetBuffer().InsertTextWithUndo(pos+1, text, this, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
#endif
                        
                        ShowPosition(pos + text.Length());
                        delete richTextBuffer;
                    }
                }
#if defined(wxHAVE_RICHTEXT2)
                else if (wxTheClipboard->IsSupported(wxDataFormat(wxOldRichTextBufferDataObject::GetOldRichTextBufferFormatId())))
                {
                    wxOldRichTextBufferDataObject data;
                    wxTheClipboard->GetData(data);
                    wxRichTextBuffer* richTextBuffer = data.GetRichTextBuffer();
                    if (richTextBuffer)
                    {
                        richTextBuffer->UpdateRanges();
                        wxString text = richTextBuffer->GetTextForRange(richTextBuffer->GetOwnRange());
                        wxRichTextParagraphLayoutBox* container = wxDynamicCast(GetFocusObject(), wxRichTextParagraphLayoutBox);
                        if (container)
                            container->InsertTextWithUndo(& GetBuffer(), pos+1, text, this, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
                        
                        ShowPosition(pos + text.Length());
                        delete richTextBuffer;
                    }
                }
#endif
                else if (wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferBinaryDataObject::GetRichTextBufferFormatId())))
                {
                    wxRichTextBufferBinaryDataObject data;
                    wxTheClipboard->GetData(data);
                    wxRichTextBuffer* richTextBuffer = data.GetRichTextBuffer();
                    if (richTextBuffer)
                    {
                        wxRichTextStyleSheet* sheet = richTextBuffer->GetStyleSheet();

                        richTextBuffer->UpdateRanges();
#if defined(wxHAVE_RICHTEXT2)
                        wxString text = richTextBuffer->GetTextForRange(richTextBuffer->GetOwnRange());
                        wxRichTextParagraphLayoutBox* container = wxDynamicCast(GetFocusObject(), wxRichTextParagraphLayoutBox);
                        if (container)
                            container->InsertTextWithUndo(& GetBuffer(), pos+1, text, this, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
#else
                        wxString text = richTextBuffer->GetTextForRange(richTextBuffer->GetRange());
                        GetBuffer().InsertTextWithUndo(pos+1, text, this, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
#endif
                        
                        ShowPosition(pos + text.Length());
                        delete sheet;
                        richTextBuffer->SetStyleSheet(NULL);
                        delete richTextBuffer;
                    }
                }
            }
            wxTheClipboard->Close();
        }
#endif
        
        EndBatchUndo();
        
        return true;
    }
    else
        return false;
}

wxRichTextEditorContainerWindow* wxRichTextCtrlEx::FindContainerWindow() const
{
    wxRichTextEditorContainerWindow* containerWindow = NULL;
    wxWindow* p = GetParent();
    while (p && !p->IsTopLevel())
    {
        containerWindow = wxDynamicCast(p, wxRichTextEditorContainerWindow);
        if (containerWindow)
            break;
        p = p->GetParent();
    }
    return containerWindow;
}

/// Copies from a composite object to the clipboard
bool wxRichTextCtrlEx::CopyToClipboard(wxRichTextCtrl* ctrl, wxRichTextParagraphLayoutBox* richTextObj, const wxRichTextRange& range, wxRichTextEditorContainerWindow* containerWindow)
{
    //wxLogInfo(wxT("CopyToClipboard"));
    bool success = false;
#if defined(wxHAVE_RICHTEXT2)
    wxRichTextBuffer* buffer = richTextObj->GetBuffer();
#else
    wxRichTextBuffer* buffer = (wxRichTextBuffer*) richTextObj;
#endif
    wxRichTextStyleSheet* styleSheet = NULL;
    if (ctrl)
        styleSheet = ctrl->GetStyleSheet();
    else if (buffer)
        styleSheet = buffer->GetStyleSheet();

#if wxUSE_CLIPBOARD && wxUSE_DATAOBJ
    wxTheClipboard->Clear();

    wxDataObjectComposite* compositeObject = new wxDataObjectComposite();

    // Try to find an image to copy - just use the first one
    //wxBitmapDataObject* bitmapDataObject = NULL;

    // Don't test for selection, there may not be any if we right-clicked on an image.
    // if (HasSelection())

    if (range.GetLength() == 1)
    {
#if defined(wxHAVE_RICHTEXT2)
        wxRichTextIterator it(richTextObj, wxRichTextIterator::NORECURSE);
#else
        wxRichTextBuffer* buffer = (wxRichTextBuffer*) richTextObj;
        wxRichTextIterator it(buffer, wxRichTextIterator::NORECURSE);
#endif
        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextImage* richTextImage = wxDynamicCast(it.GetCurrentObject(), wxRichTextImage);
#ifdef wxHAVE_RICHTEXT2
            wxRichTextImageField* richTextImageField = wxDynamicCast(it.GetCurrentObject(), wxRichTextImageField);
#endif
            if (richTextImage && richTextImage->GetRange().IsWithin(range))
            {
                if (CopyImageToClipboard(compositeObject, richTextImage))
                    break;
            }
#ifdef wxHAVE_RICHTEXT2
            else if (richTextImageField && richTextImageField->GetRange().IsWithin(range))
            {
                if (CopyImageToClipboard(compositeObject, richTextImageField))
                    break;
            }
#endif

            it.NextObject();
        }
    }

    // if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {

        // Add composite object. NO, just add data now.

        //wxDataObjectComposite* compositeObject = new wxDataObjectComposite();

        if (!ctrl || ctrl->HasSelection())
        {
#if defined(wxHAVE_RICHTEXT2)
            wxString text = RichTextUtilities::GetTextForRange(richTextObj, range,
                false /* include footnotes */, true /* recurse */, true /* omit final newline */);
#else
            wxString text = buffer->GetTextForRange(range);
#endif

#ifdef __WXMSW__
            text = wxTextFile::Translate(text, wxTextFileType_Dos);
#endif

            compositeObject->Add(new wxTextDataObject(text), false /* not preferred */);
        }

        // Add rich text buffer data object.

#ifdef wxHAVE_RICHTEXT2
        bool processedCopy = false;
        // First see if we can copy a table or partial table
        wxRichTextCell* cell = ctrl ? wxRichTextTableBlock::GetFocusedCell(ctrl) : NULL;
        if (cell)
        {
            wxRichTextTable* table = wxDynamicCast(cell->GetParent(), wxRichTextTable);
            if (table)
            {
                wxRichTextTableBlock block;
                if (RichTextUtilities::ComputeBlockForSelectionUnlessPartialSelection(block, table, ctrl))
                {
                    wxRichTextTable* subtable = RichTextUtilities::ExtractSubTable(table, block);
                    if (subtable)
                    {
                        // Add plain text for all the cells, since we didn't add it earlier
                        // because HasSelection doesn't return true for selected cells.
                        if (!ctrl || !ctrl->HasSelection())
                        {
                            wxString plainText;
                            int i, j;
                            for (i = 0; i < subtable->GetRowCount(); i++)
                            {
                                for (j = 0; j < subtable->GetColumnCount(); j++)
                                {
                                    wxRichTextCell* c = subtable->GetCell(i, j);
                                    wxString text = c->GetTextForRange(c->GetOwnRange());
                                    plainText += text;
                                    plainText += wxT("\n");
                                }
                            }
#ifdef __WXMSW__
                            plainText = wxTextFile::Translate(plainText, wxTextFileType_Dos);
#endif
                            compositeObject->Add(new wxTextDataObject(plainText), false /* not preferred */);
                        }

                        // Don't treat it as a table if there's only one cell
                        int multipleCells = (((block.ColEnd() - block.ColStart()) > 0) || ((block.RowEnd() - block.RowStart()) > 0));
                        int subType;

                        wxRichTextBuffer* richTextBuf = new wxRichTextBuffer;
                        if (multipleCells)
                        {
                            wxRichTextParagraph* para = new wxRichTextParagraph;
                            para->GetAttributes() = table->GetParent()->GetAttributes();
                            para->AppendChild(subtable);
                            richTextBuf->AppendChild(para);
                            subType = wxRichTextBufferBinaryDataObject::wxRichTextClipboardSubTypeTable;
                        }
                        else
                        {
                            subType = wxRichTextBufferBinaryDataObject::wxRichTextClipboardSubTypeBuffer;
                            richTextBuf->wxRichTextParagraphLayoutBox::Copy(*cell);
                            delete subtable;
                        }

                        richTextBuf->UpdateRanges();

                        if (styleSheet)
                        {
                            wxRichTextStyleSheet* sheet = new wxRichTextStyleSheet(* styleSheet);
                            richTextBuf->SetStyleSheet(sheet);
                        }
                        compositeObject->Add(new wxRichTextBufferBinaryDataObject(richTextBuf,
                            subType),
                            true /* preferred */);

                        processedCopy = true;
                    }
                }
            }
        }

        if (!processedCopy && (!ctrl || ctrl->HasSelection()))
        {
            wxRichTextBuffer* richTextBuf = new wxRichTextBuffer;
            richTextObj->CopyFragment(range, *richTextBuf);

            if (styleSheet)
            {
                wxRichTextStyleSheet* sheet = new wxRichTextStyleSheet(* styleSheet);
                richTextBuf->SetStyleSheet(sheet);
            }

            //wxLogInfo(wxT("Rich text data was added!"));

            compositeObject->Add(new wxRichTextBufferBinaryDataObject(richTextBuf), true /* preferred */);

            if (containerWindow)
                containerWindow->CopyOtherFormatsToClipboard(compositeObject, * richTextBuf, styleSheet, ctrl);
        }
#else
        if (buffer->FindHandler(wxRICHTEXT_TYPE_XML) && containerWindow)
        {
            wxRichTextBuffer* richTextBuf = new wxRichTextBuffer;
            buffer->CopyFragment(range, *richTextBuf);
            // Unscale buffer if scaled
            containerWindow->ScaleBuffer(* richTextBuf, - containerWindow->GetFontSizeIncrement());

            if (wxRichTextClipboard::Get())
            {
                if (styleSheet)
                {
                    wxRichTextStyleSheet* sheet = new wxRichTextStyleSheet(*styleSheet);
                    containerWindow->ScaleStyleSheet(sheet, 1.0, - containerWindow->GetFontSizeIncrement());
                    wxRichTextClipboard::Get()->SetStyleSheet(sheet);

                    richTextBuf->SetStyleSheet(sheet);
                }
                else
                    wxRichTextClipboard::Get()->Clear();
            }

            compositeObject->Add(new wxRichTextBufferDataObject(richTextBuf), true /* preferred */);
        }
#endif

        if (UIUtilities::SetData(wxTheClipboard, compositeObject))
            success = true;
    }

#else
    wxUnusedVar(range);
#endif
    return success;
}

bool wxRichTextCtrlEx::CopyToClipboard(const wxRichTextRange& range)
{
    wxRichTextEditorContainerWindow* containerWindow = FindContainerWindow();
    if (!containerWindow /* || containerWindow->GetFontSizeIncrement() == 0 */)
        return GetBuffer().CopyToClipboard(range);

    bool success = false;

#if wxUSE_CLIPBOARD && wxUSE_DATAOBJ
    if (!wxTheClipboard->Open() || !wxTheClipboard->IsOpened())
        return false;

#ifdef wxHAVE_RICHTEXT2
    success = CopyToClipboard(this, GetFocusObject(), range, containerWindow);
#else
    success = CopyToClipboard(this, & GetBuffer(), range, containerWindow);
#endif

    if (wxTheClipboard->IsOpened())
        wxTheClipboard->Close();
#else
    wxUnusedVar(range);
#endif
    return success;
}

bool wxRichTextCtrlEx::PasteFromClipboard(int pos, int flags)
{
    wxRichTextEditorContainerWindow* containerWindow = FindContainerWindow();
    if (!containerWindow /* || containerWindow->GetFontSizeIncrement() == 0 */)
        return GetBuffer().PasteFromClipboard(pos);

    bool success = false;
    if (CanPasteFromClipboard())
    {
        if (wxTheClipboard->Open())
        {
            success = DoPasteFromClipboard(pos, flags);
        }
        wxTheClipboard->Close();
    }
    return success;
}

// Organised to drop through to further paste attempts in case
// a format turns out not to be suitable. For example, "Native" clipboard
// data might turn out not to be MS Word, so try HTML etc. instead
bool wxRichTextCtrlEx::DoPasteFromClipboard(int pos, int flags)
{
#ifndef wxHAVE_RICHTEXT2
    return GetBuffer().PasteFromClipboard(pos);
#else

#ifdef wxHAVE_RICHTEXT2
    // Binary data - quicker and includes the style sheet
    if (wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferBinaryDataObject::GetRichTextBufferFormatId())))
    {
        if (PasteFromBinaryRichText(pos, flags))
            return true;
    }
#endif

#ifdef wxHAVE_RICHTEXT2
    if (wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferDataObject::GetRichTextBufferFormatId()))
        || wxTheClipboard->IsSupported(wxDataFormat(wxOldRichTextBufferDataObject::GetOldRichTextBufferFormatId()))
        )
    {
        if (PasteFromOldRichText(pos, flags))
            return true;
    }
#endif

#ifdef wxHAVE_RICHTEXT2
    if (wxTheClipboard->IsSupported(wxDataFormat(wxEmbeddedODTDataObject::GetODTDataFormatId())) && wxRichTextCtrlEx::GetPasteODTEnabled())
    {
        if (PasteFromODT(pos, flags))
            return true;
    }
    
    if (wxTheClipboard->IsSupported(wxDataFormat(wxMathMLDataObject::GetMathMLFormatId())) &&
        wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object")))
    {
        if (PasteFromMathML(pos, flags))
            return true;
    }
    
    if (wxTheClipboard->IsSupported(wxDataFormat(wxSVGDataObject::GetSVGFormatId())) &&
        wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object")))
    {
        if (PasteFromSVG(pos, flags))
            return true;
    }
#endif

#if wxUSE_NATIVE_CLIPBOARD
    if (wxTheClipboard->IsSupported(wxDataFormat(wxNativeDataObject::GetNativeFormatId())) && wxRichTextCtrlEx::GetPasteDOCXEnabled())
    {
        if (PasteFromDOCX(pos, flags))
            return true;
    }
#endif

#if wxUSE_HTML_CLIPBOARD
    if (wxTheClipboard->IsSupported(wxDF_HTML) && wxRichTextCtrlEx::GetPasteHTMLEnabled())
    {
        if (PasteFromHTML(pos, flags))
            return true;
    }
#endif
    
    if (wxTheClipboard->IsSupported(wxDF_TEXT) || wxTheClipboard->IsSupported(wxDF_UNICODETEXT))
    {
        if (PasteFromText(pos, flags))
            return true;
    }

#ifdef wxHAVE_RICHTEXT2
    if (wxTheClipboard->IsSupported(wxDataFormat(wxPNGDataObject::GetPNGFormatId())))
    {
        if (PasteFromPNG(pos, flags))
            return true;
    }
#endif
    
    if (wxTheClipboard->IsSupported(wxDF_BITMAP))
    {
        if (PasteFromBitmap(pos, flags))
            return true;
    }
#endif
    return false;
}

#ifdef wxHAVE_RICHTEXT2
void wxRichTextCtrlEx::OnDropFiles(wxDropFilesEvent& event)
{
    wxRichTextEditorContainerWindow* containerWindow = FindContainerWindow();
    if (!containerWindow)
        return;

    int i;
    for (i = 0; i < event.GetNumberOfFiles(); i++)
    {
        wxString filename = event.GetFiles()[i];

        int bitmapType = wxImageBlock::DetermineImageType(filename);

        if (bitmapType != -1)
        {
            containerWindow->InsertPicture(filename);
        }
    }
}
#endif

// Paste from text
bool wxRichTextCtrlEx::PasteFromText(int pos, int flags)
{
    wxTextDataObject data;
    wxTheClipboard->GetData(data);
    wxString text(data.GetText());
    if (text.Length() > 0)
    {
#ifdef __WXMSW__
        wxString text2;
        text2.Alloc(text.Length()+1);
        size_t i;
        for (i = 0; i < text.Length(); i++)
        {
            wxChar ch = text[i];
            if (ch != wxT('\r'))
                text2 += ch;
        }
#else
        wxString text2 = text;
#endif
#if defined(wxHAVE_RICHTEXT2)
        if ((text2.Find(wxT("<mathml ")) == 0 || text2.Find(wxT("<mml:mathml ")) == 0) && wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object")))
        {
            // Make a new drawing object
            wxRichTextDrawingInfo drawingInfo;
            drawingInfo.m_mathMLContent =  text;
            drawingInfo.m_tag = wxT("math");

            PasteAdditionalDrawingObjectFormats(drawingInfo);

            wxRichTextImageField* newObj = new wxRichTextImageField;
            newObj->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
            newObj->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));
            drawingInfo.CopyTo(newObj);

            wxRichTextObject* obj = GetFocusObject()->InsertObjectWithUndo(& GetBuffer(), GetCaretPosition()+1, newObj, this, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
            wxUnusedVar(obj);
        }
        else
#endif
        {
#if defined(wxHAVE_RICHTEXT2)
            wxRichTextParagraphLayoutBox* container = wxDynamicCast(GetFocusObject(), wxRichTextParagraphLayoutBox);
            if (container)
                container->InsertTextWithUndo(& GetBuffer(), pos+1, text2, this, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
#else
            GetBuffer().InsertTextWithUndo(pos+1, text2, this, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
#endif

            ShowPosition(pos + text2.Length());
        }
        return true;
    }
    return false;
}

#ifdef wxHAVE_RICHTEXT2
// Paste additional bitmap for SVG or MathML pasting
bool wxRichTextCtrlEx::PasteAdditionalDrawingObjectFormats(wxRichTextDrawingInfo& drawingInfo)
{
#ifdef __WXMSW__
    if (!drawingInfo.m_imageBlock.IsOk() && wxTheClipboard->IsSupported(wxDF_ENHMETAFILE))
    {
        wxBitmap bitmap;
        if (wxMetaFileUtils::PasteToBitmap(bitmap))
        {
            wxBusyCursor busy;

            wxImage image(bitmap.ConvertToImage());                
            if (image.IsOk())
            {
                drawingInfo.m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_PNG);
                drawingInfo.m_showImage = true;
            }
        }
    }
#endif

    if (!drawingInfo.m_imageBlock.IsOk() && wxTheClipboard->IsSupported(wxDataFormat(wxPNGDataObject::GetPNGFormatId())))
    {
        wxPNGDataObject data;
        wxTheClipboard->GetData(data);
        drawingInfo.m_imageBlock = data.GetImageBlock();
        drawingInfo.m_showImage = drawingInfo.m_imageBlock.IsOk();
    }

    if (!drawingInfo.m_imageBlock.IsOk() && wxTheClipboard->IsSupported(wxDF_BITMAP))
    {
        wxBitmapDataObject data;
        wxTheClipboard->GetData(data);
        if (data.GetBitmap().IsOk())
        {
            wxImage image = data.GetBitmap().ConvertToImage();
            if (image.IsOk())
            {
                drawingInfo.m_imageBlock.MakeImageBlock(image, wxBITMAP_TYPE_PNG);
                drawingInfo.m_showImage = true;
            }
        }
    }
    return true;
}

// Convert ODT data to a buffer
bool wxRichTextCtrlEx::ODTToBuffer(const wxEmbeddedODTData& odtData, wxRichTextBuffer& buffer, wxRichTextStyleSheet& bufferStyleSheet, wxString& errorMsg, wxRichTextStyleSheet* destinationSheet)
{
    wxMemoryInputStream stream(odtData.GetData(), odtData.GetSize());
    if (stream.IsOk())
    {
        wxRichTextODTImportHandler handler;

        int flags = 0;
        if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->HasProperty(wxT("ImportRemovePageBreaks")) &&
            wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyBool(wxT("ImportRemovePageBreaks")))
            flags |= wxRICHTEXT_HANDLER_REMOVE_PAGE_BREAKS;

        handler.SetFlags(flags);
        handler.SetSpecialObjectTemplates(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates());

        if (wxSystemOptions::GetOptionInt(wxT("odt.import.ensure-essential-attributes-set")) == 1)
            handler.SetEnsureEssentialParagraphAttributesSet(true);
        else
        {
            // Check whether this style has essential attributes. If it does, we won't need to
            // set them in the base styles.
            if (destinationSheet)
            {
                wxRichTextStyleSheetDefaults sheetDefaults(destinationSheet);
                handler.SetEnsureEssentialParagraphAttributesSet(!sheetDefaults.GetDefaultAttributes().HasFontFaceName() || !sheetDefaults.GetDefaultAttributes().HasFontSize());
            }
            else
                handler.SetEnsureEssentialParagraphAttributesSet(false);
        }

        handler.SetImportImages(true);
        handler.SetRespectSpecifiedImageSize(true);

        if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->HasProperty(wxT("ApplyDefaultsToParagraphStyles")))
            handler.SetApplyStyleSheetDefaults(!wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyBool(wxT("ApplyDefaultsToParagraphStyles")));

        // TODO: some way of getting the string table
        if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->HasProperty(wxT("ImportFontSubstitutionMethod")))
        {
            handler.SetFontSubstitutionMethod((int) wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyLong(wxT("ImportFontSubstitutionMethod")));
        }

#ifdef wxHAVE_RICHTEXT2
        if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates())
        {
            if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->HasProperty(wxT("Misc/ImportCrossReferences")))
            {
                handler.SetImportCrossReferences(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyBool(wxT("Misc/ImportCrossReferences")));
            }
            if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->HasProperty(wxT("Misc/StandardiseDirectCharacterFormatting")))
            {
                handler.SetRemoveDirectCharacterFormattingFromParagraphStyles(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyBool(wxT("Misc/StandardiseDirectCharacterFormatting")));
            }
        }
#endif

#if joUSE_MATHOBJECT
        handler.SetImportVectorImagesAsDrawings(true);
        handler.SetWMFToSVGConverter(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyString(wxT("WMF2SVGCommand")));

        handler.SetMaxImageWidth(-1);
        long vectorScale = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyLong(wxT("VectorImageImportScale"));
        if (vectorScale > 0)
            handler.SetVectorImageImportScale(vectorScale);
#endif

        buffer.SetStyleSheet(& bufferStyleSheet);
        bool success = handler.LoadFile(& buffer, stream);

        //wxRemoveFile(importPath);

        if (!success)
            return false;

        if (buffer.GetStyleSheet())
        {
            wxAutomaticStylesHelper::RemoveUnusedStyles(& buffer, buffer.GetStyleSheet());

            if (!handler.GetApplyStyleSheetDefaults())
                RichTextUtilities::EnsureEssentialAttributesSet(buffer.GetStyleSheet());
        }

        buffer.UpdateRanges();

        // TODO: merge page styles and sequence definitions, somehow (project-specific data)

#if 0 // joUSE_PAGE_STYLES
        // Convert ODT page styles into Jutoh page styles, if used in the document
        data.GetPageStyles().ImportPageStyles(handler.GetExtraStyles(), data.GetBuffer());

        // Make sure there's a valid project style sheet for editing headers and footers
        if (data.GetPageStyles().GetPageStyles().GetCount() > 0 && data.GetBuffer().GetStyleSheet())
            data.GetProjectStyleSheet() = *(data.GetBuffer().GetStyleSheet());
#endif

        return success;
    }
    else
        return false;
}

// Paste formatted content from ODT data
bool wxRichTextCtrlEx::PasteFromODT(int pos, int flags)
{
    wxEmbeddedODTDataObject data;
    wxTheClipboard->GetData(data);

    if (data.GetODTData().IsOk())
    {
        wxString mimeType = data.GetODTData().GetMimeType();
        mimeType.Trim(true); mimeType.Trim(false);

        if (mimeType == wxT("application/vnd.oasis.opendocument.formula"))
        {
            wxString text = data.GetODTData().GetContentXML();

            // Make a new drawing object
            wxRichTextDrawingInfo drawingInfo;
            drawingInfo.m_mathMLContent =  text;
            drawingInfo.m_tag = wxT("math");

            PasteAdditionalDrawingObjectFormats(drawingInfo);

            wxRichTextImageField* newObj = new wxRichTextImageField;
            newObj->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
            newObj->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));
            drawingInfo.CopyTo(newObj);

            wxRichTextObject* obj = GetFocusObject()->InsertObjectWithUndo(& GetBuffer(), GetCaretPosition()+1, newObj, this, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
            wxUnusedVar(obj);

            return true;
        }
        else if (mimeType == wxT("application/vnd.oasis.opendocument.text"))
        {
            wxString errorMsg;
            return PasteFromODT(pos, data.GetODTData(), errorMsg);
        }
    }
    return false;
}

#if wxUSE_NATIVE_CLIPBOARD
// Paste DOCX from native data object
bool wxRichTextCtrlEx::PasteFromDOCX(int pos, int flags)
{
    // Check if Word format is available
    bool success = false;
    wxNativeDataObject dataObject;
    wxTheClipboard->GetData(dataObject);
    if (dataObject.GetNativeDataSize() > 0)
    {
#if 1
#if 0 // def __WXDEBUG__
        wxString filename = dataObject.WriteZipFile();
#endif

        int sz = 0;
        char* data = dataObject.FindZipFileData(sz);
        
        if (dataObject.IsMicrosoftWord())
        {
            // Can trip over excess bytes for some reason, so do our best without
            // reporting anything.
            wxLogNull logNull;
            wxMemoryInputStream memStream(data, sz);
            wxString errorMsg;
            success = PasteFromDOCX(pos, memStream, errorMsg);
        }
#else
        wxString filename = dataObject.WriteZipFile();
        if (!filename.IsEmpty() && dataObject.IsZipFile(filename) && dataObject.ZipEntryExists(filename, wxT("word/document.xml")))
        {
            wxString errorMsg;
            if (PasteFromDOCX(pos, filename, errorMsg))
                success = true;
        }
        if (!filename.IsEmpty())
            wxRemoveFile(filename);
#endif
    }
    return success;
}
#endif

// Paste from binary (wxRTC) rich text
bool wxRichTextCtrlEx::PasteFromBinaryRichText(int pos, int flags)
{
#if 0
    wxLogInfo(wxT("Rich text data was found!"));
#endif

    wxRichTextBufferBinaryDataObject data;
    wxTheClipboard->GetData(data);
    wxRichTextBuffer* richTextBuffer = data.GetRichTextBuffer();
    if (richTextBuffer)
    {
        wxRichTextEditorContainerWindow* containerWindow = FindContainerWindow();

#ifdef wxHAVE_RICHTEXT2
        RichTextUtilities::MakeTagIdsUnique(* richTextBuffer);
#endif

        richTextBuffer->UpdateRanges();

        // Must delete this sheet, if it exists
        wxRichTextStyleSheet* loadedSheet = richTextBuffer->GetStyleSheet();
        bool styleSheetChanged = false;

        // If we didn't have a style sheet, first make one up from the buffer.
        wxRichTextStyleSheet missingSheet;
        wxRichTextStyleSheet* actualSheet = loadedSheet;
        if (!actualSheet)
        {
            RichTextUtilities::RestoreMissingStyles(* richTextBuffer, & missingSheet, containerWindow->GetStyleSheetToEdit());
            actualSheet = & missingSheet;
        }

        wxRichTextStyleSheet* documentSheet = containerWindow->GetDocumentStyleSheet();
        if (actualSheet && documentSheet)
        {
            styleSheetChanged = RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles(
                actualSheet, * richTextBuffer, containerWindow->GetStyleSheetToEdit(), documentSheet);
        }

        // If pasting into a non-empty paragraph, use the current paragraph style.
        RichTextUtilities::CheckAndSetFirstParagraphStyleToCurrentParagraphStyle(* richTextBuffer, this, pos);

        // Apply scaled style sheet
        wxAutomaticStylesHelper helper(richTextBuffer);

        // Apply the document style sheet, potentially with new styles.
        // Must be the RTC sheet, since it's scaled, and the document sheet isn't.
        if (documentSheet)
            helper.ApplyStyleSheet(GetStyleSheet() /* documentSheet */);

#if defined(wxHAVE_RICHTEXT2)
        // First see if we can copy a table or partial table
        wxRichTextCell* cell = wxRichTextTableBlock::GetFocusedCell(this);
        if ((data.GetSubType() == wxRichTextBufferBinaryDataObject::wxRichTextClipboardSubTypeTable) && cell)
        {
            wxRichTextTable* table = wxDynamicCast(cell->GetParent(), wxRichTextTable);
            if (table)
            {
                wxRichTextTableBlock block;
                if (block.ComputeBlockForSelection(table, this, false))
                {
                    wxRichTextTable* newTable = NULL;
                    wxRichTextTable* tableFragment = data.GetTable(* richTextBuffer);
                    if (tableFragment)
                    {
                        // If we selected rows or columns previously, which were then deleted, it's
                        // highly likely we wanted to paste at the start of a row or column.
                        if ((flags & DeleteSelection_TableSelected) && (tableFragment->GetRowCount() == table->GetRowCount()))
                        {
                            block.RowStart() = 0;
                        }
                        if ((flags & DeleteSelection_TableSelected) && (tableFragment->GetColumnCount() == table->GetColumnCount()))
                        {
                            block.ColStart() = 0;
                        }

                        if (flags & DeleteSelection_ColsEnd)
                        {
                            // Append
                            block.ColStart() = table->GetColumnCount();
                        }

                        if (flags & DeleteSelection_RowsEnd)
                        {
                            // Append
                            block.RowStart() = table->GetRowCount();
                        }

                        if ((block.RowStart() == 0) && (tableFragment->GetRowCount() == table->GetRowCount()))
                        {
                            newTable = RichTextUtilities::InsertSubTableAsColumns(table, tableFragment, GetStyleSheet(), block.ColStart());
                        }
                        else if ((block.ColStart() == 0) && (tableFragment->GetColumnCount() == table->GetColumnCount()))
                        {
                            newTable = RichTextUtilities::InsertSubTableAsRows(table, tableFragment, GetStyleSheet(), block.RowStart());
                        }
                        else
                        {
                            newTable = RichTextUtilities::InsertSubTableMergingCells(table, tableFragment, GetStyleSheet(), block.RowStart(), block.ColStart());
                        }
                    }

                    if (newTable)
                    {
                        wxRichTextAction* action = new wxRichTextAction(NULL, _("Paste Cells"), wxRICHTEXT_CHANGE_OBJECT, & GetBuffer(), table->GetParentContainer(), this);
                        action->SetOldAndNewObjects(table, newTable);
                        action->SetPosition(table->GetRange().GetStart());
                        action->SetRange(table->GetRange());
                        GetBuffer().SubmitAction(action);
                    }
                }
            }
        }
        else
        {
            // Ensure we don't break up a bookmark or URL, if possible.
            RichTextUtilities::ApplyURLToInsertedBuffer(this, richTextBuffer);

            GetFocusObject()->InsertParagraphsWithUndo(& GetBuffer(), pos+1, *richTextBuffer, this, 0);
            ShowPosition(pos + richTextBuffer->GetOwnRange().GetEnd());
        }
#else
        GetBuffer().InsertParagraphsWithUndo(pos+1, *richTextBuffer, this, 0);
        ShowPosition(pos + richTextBuffer->GetRange().GetEnd());
#endif

        richTextBuffer->SetStyleSheet(NULL);
        delete richTextBuffer;
        if (loadedSheet)
            delete loadedSheet;

        if (styleSheetChanged)
            containerWindow->OnStyleSheetChanged(containerWindow->GetStyleSheetToEdit());

        return true;
    }
    return false;
}

// Paste from older rich text format
bool wxRichTextCtrlEx::PasteFromOldRichText(int pos, int flags)
{
    wxRichTextBufferDataObject* dataPtr = NULL;
    wxRichTextBufferDataObject data;
#ifdef wxHAVE_RICHTEXT2
    wxOldRichTextBufferDataObject oldData;
    if (wxTheClipboard->IsSupported(wxDataFormat(wxOldRichTextBufferDataObject::GetOldRichTextBufferFormatId())))
        dataPtr = & oldData;
    else
#endif
    {
        dataPtr = & data;
    }

    wxTheClipboard->GetData(* dataPtr);
    wxRichTextBuffer* richTextBuffer = dataPtr->GetRichTextBuffer();
    if (richTextBuffer)
    {
        wxRichTextEditorContainerWindow* containerWindow = FindContainerWindow();

#ifdef wxHAVE_RICHTEXT2
        RichTextUtilities::MakeTagIdsUnique(* richTextBuffer);
#endif

        wxRichTextStyleSheet pastedStyleSheet;
        if (richTextBuffer->GetStyleSheet())
        {
            pastedStyleSheet = *(richTextBuffer->GetStyleSheet());
            delete richTextBuffer->GetStyleSheet();
            richTextBuffer->SetStyleSheet(NULL);
        }
        else
        {
            richTextBuffer->SetBasicStyle(GetBasicStyle());

            // If we didn't have a style sheet, first make one up from the buffer.
            RichTextUtilities::RestoreMissingStyles(* richTextBuffer, & pastedStyleSheet, containerWindow->GetStyleSheetToEdit());
        }

        richTextBuffer->UpdateRanges();

        // Scale buffer according to current font increment
        // NOTE: this is a no-op now because scaling is done afterwards, via
        // style sheet.
        // containerWindow->ScaleBuffer(* richTextBuffer, containerWindow->GetFontSizeIncrement());

        bool styleSheetChanged = false;

        wxRichTextStyleSheet* documentSheet = containerWindow->GetDocumentStyleSheet();
        if (documentSheet)
        {
            if (wxRichTextClipboard::Get() && wxRichTextClipboard::Get()->IsOK())
            {
                styleSheetChanged = wxRichTextClipboard::Get()->UpdateStyles(* richTextBuffer, containerWindow->GetStyleSheetToEdit(), documentSheet);
            }
            else
            {
                styleSheetChanged = RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles(
                    & pastedStyleSheet, * richTextBuffer, containerWindow->GetStyleSheetToEdit(), documentSheet);
            }
        }

        // If pasting into a non-empty paragraph, use the current paragraph style.
        RichTextUtilities::CheckAndSetFirstParagraphStyleToCurrentParagraphStyle(* richTextBuffer, this, pos);

        // Apply scaled style sheet
        wxAutomaticStylesHelper helper(richTextBuffer);
        //helper.ApplyStyleSheet(GetBuffer().GetStyleSheet());

        // Apply the document style sheet, potentially with new styles.
        // Must be the RTC sheet, since it's scaled, and the document sheet isn't.
        if (documentSheet)
            helper.ApplyStyleSheet(GetStyleSheet() /* documentSheet */);

        // Ensure we don't break up a bookmark or URL, if possible.
        RichTextUtilities::ApplyURLToInsertedBuffer(this, richTextBuffer);

#if defined(wxHAVE_RICHTEXT2)
        GetFocusObject()->InsertParagraphsWithUndo(& GetBuffer(), pos+1, *richTextBuffer, this, 0);
        ShowPosition(pos + richTextBuffer->GetOwnRange().GetEnd());
#else
        GetBuffer().InsertParagraphsWithUndo(pos+1, *richTextBuffer, this, 0);
        ShowPosition(pos + richTextBuffer->GetRange().GetEnd());
#endif

        richTextBuffer->SetStyleSheet(NULL);
        delete richTextBuffer;

        if (styleSheetChanged)
            containerWindow->OnStyleSheetChanged(containerWindow->GetStyleSheetToEdit());

        return true;
    }
    return false;
}

// Paste from MathML
bool wxRichTextCtrlEx::PasteFromMathML(int pos, int flags)
{
    wxMathMLDataObject data;
    wxTheClipboard->GetData(data);

    if (!data.GetMathML().IsEmpty())
    {
        wxString text = data.GetMathML();

        // Make a new drawing object
        wxRichTextDrawingInfo drawingInfo;
        drawingInfo.m_mathMLContent =  text;
        drawingInfo.m_tag = wxT("math");

        PasteAdditionalDrawingObjectFormats(drawingInfo);

        wxRichTextImageField* newObj = new wxRichTextImageField;
        newObj->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
        newObj->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));
        drawingInfo.CopyTo(newObj);

        wxRichTextObject* obj = GetFocusObject()->InsertObjectWithUndo(& GetBuffer(), GetCaretPosition()+1, newObj, this, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
        wxUnusedVar(obj);

        return true;
    }
    return false;
}

// Paste from SVG
bool wxRichTextCtrlEx::PasteFromSVG(int pos, int flags)
{
    wxSVGDataObject data;
    wxTheClipboard->GetData(data);

    if (!data.GetSVG().IsEmpty())
    {
        wxString text = data.GetSVG();

        // Make a new drawing object
        wxRichTextDrawingInfo drawingInfo;
        drawingInfo.m_svgContent =  text;
        drawingInfo.m_tag = wxT("drawing");

        PasteAdditionalDrawingObjectFormats(drawingInfo);

        wxRichTextImageField* newObj = new wxRichTextImageField;
        newObj->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
        newObj->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));
        drawingInfo.CopyTo(newObj);

        wxRichTextObject* obj = GetFocusObject()->InsertObjectWithUndo(& GetBuffer(), GetCaretPosition()+1, newObj, this, wxRICHTEXT_INSERT_WITH_PREVIOUS_PARAGRAPH_STYLE);
        wxUnusedVar(obj);

        return true;
    }
    return false;
}

// Paste from PNG
bool wxRichTextCtrlEx::PasteFromPNG(int pos, int flags)
{
    wxPNGDataObject data;
    wxTheClipboard->GetData(data);
    if (data.GetImageBlock().IsOk())
    {
        BeginBatchUndo(_("Paste"));

        long newPos = GetCaretPosition();
        DeleteSelectedContent(& newPos);

        WriteImage(data.GetImageBlock());

        EndBatchUndo();

        return true;
    }
    return false;
}

// Paste from bitmap
bool wxRichTextCtrlEx::PasteFromBitmap(int pos, int flags)
{
    wxBitmapDataObject data;
    wxTheClipboard->GetData(data);
    wxBitmap bitmap(data.GetBitmap());
    if (bitmap.IsOk())
    {
        wxRichTextEditorContainerWindow* containerWindow = FindContainerWindow();

        wxImage image(bitmap.ConvertToImage());

        wxSize sz = containerWindow->GetInsertedPictureSize(image);

        int maxWidth = sz.x;

        if (image.GetWidth() > maxWidth)
        {
            double imageWidth = (double) image.GetWidth();
            double imageHeight = (double) image.GetHeight();

            double scale = ((double) maxWidth)/imageWidth;
            int newWidth = maxWidth;
            int newHeight = (int) (scale * imageHeight);
            image.Rescale(newWidth, newHeight, wxIMAGE_QUALITY_HIGH);
        }

        wxRichTextImageBlock imageBlock;

        int bitmapType = GetPreferredBitmapType();
        if (bitmapType == wxBITMAP_TYPE_ANY)
            bitmapType = wxBITMAP_TYPE_PNG;

        if (image.Ok() && imageBlock.MakeImageBlock(image, (wxBitmapType) bitmapType))
        {
            BeginBatchUndo(_("Paste"));

            long newPos = GetCaretPosition();
            DeleteSelectedContent(& newPos);

            WriteImage(imageBlock);

            EndBatchUndo();

            return true;
        }
    }
    return false;
}

bool wxRichTextCtrlEx::PasteFromODT(int pos, const wxEmbeddedODTData& odtData, wxString& errorMsg)
{
    wxBusyCursor busy;
    //wxLogNull logNull;
    wxRichTextBuffer buffer;
    wxRichTextStyleSheet pastedStyleSheet;
    if (ODTToBuffer(odtData, buffer, pastedStyleSheet, errorMsg, GetStyleSheet()))
    {
        if (buffer.GetStyleSheet() && (buffer.GetStyleSheet() != &pastedStyleSheet))
        {
            pastedStyleSheet = *(buffer.GetStyleSheet());
            delete buffer.GetStyleSheet();
            buffer.SetStyleSheet(NULL);
        }
        buffer.SetStyleSheet(& pastedStyleSheet);

        return DoPasteBuffer(buffer, pos);
#if 0
        bool styleSheetChanged = false;
        wxRichTextEditorContainerWindow* containerWindow = FindContainerWindow();
        wxRichTextStyleSheet pastedStyleSheet;
        if (buffer.GetStyleSheet())
        {
            pastedStyleSheet = *(buffer.GetStyleSheet());
            delete buffer.GetStyleSheet();
            buffer.SetStyleSheet(NULL);
        }
        else
        {
            buffer.SetBasicStyle(GetBasicStyle());

            // If we didn't have a style sheet, first make one up from the buffer.
            RichTextUtilities::RestoreMissingStyles(buffer, & pastedStyleSheet, containerWindow->GetStyleSheetToEdit());
        }

        wxRichTextStyleSheet* documentSheet = containerWindow->GetDocumentStyleSheet();
        if (documentSheet)
        {
            styleSheetChanged = RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles(
                & pastedStyleSheet, buffer, containerWindow->GetStyleSheetToEdit(), documentSheet);
        }

        wxAutomaticStylesHelper helper(& buffer);
        helper.ApplyStyleSheet(GetStyleSheet());

        GetFocusObject()->InsertParagraphsWithUndo(& GetBuffer(), pos+1, buffer, this, 0);
        ShowPosition(pos + buffer.GetOwnRange().GetEnd());

        buffer.SetStyleSheet(NULL);

        if (styleSheetChanged)
            containerWindow->OnStyleSheetChanged(containerWindow->GetStyleSheetToEdit());

        return true;
#endif
    }
    else
        return false;
}

#if wxUSE_NATIVE_CLIPBOARD
bool wxRichTextCtrlEx::PasteFromDOCX(int pos, const wxString& importPath, wxString& errorMsg)
{
    wxFileInputStream stream(importPath);
    return PasteFromDOCX(pos, stream, errorMsg);
}

bool wxRichTextCtrlEx::PasteFromDOCX(int pos, wxInputStream& stream, wxString& errorMsg)
{
    wxBusyCursor busy;
    //wxLogNull logNull;
    wxRichTextBuffer buffer;
    wxRichTextStyleSheet pastedStyleSheet;
    if (DOCXToBuffer(stream, buffer, pastedStyleSheet, errorMsg, GetStyleSheet()))
    {
        if (buffer.GetStyleSheet() && (buffer.GetStyleSheet() != &pastedStyleSheet))
        {
            pastedStyleSheet = *(buffer.GetStyleSheet());
            delete buffer.GetStyleSheet();
            buffer.SetStyleSheet(NULL);
        }
        buffer.SetStyleSheet(& pastedStyleSheet);

        return DoPasteBuffer(buffer, pos);
    }
    else
        return false;
}

bool wxRichTextCtrlEx::DOCXToBuffer(const wxString& importPath, wxRichTextBuffer& buffer, wxRichTextStyleSheet& bufferStyleSheet, wxString& errorMsg, wxRichTextStyleSheet* destinationSheet)
{
    wxFileInputStream stream(importPath);
    if (!DOCXToBuffer(stream, buffer, bufferStyleSheet, errorMsg, destinationSheet))
    {
        errorMsg << wxString::Format(_("Sorry, unable to read from file %s."), importPath.c_str());
        return false;
    }
    else
        return true;
}

// Convert DOCX data to a buffer
bool wxRichTextCtrlEx::DOCXToBuffer(wxInputStream& stream, wxRichTextBuffer& buffer, wxRichTextStyleSheet& bufferStyleSheet, wxString& errorMsg, wxRichTextStyleSheet* destinationSheet)
{
    {
        wxRichTextDOCXHandler handler;

        int flags = 0;
        if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->HasProperty(wxT("ImportRemovePageBreaks")) &&
            wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyBool(wxT("ImportRemovePageBreaks")))
            flags |= wxRICHTEXT_HANDLER_REMOVE_PAGE_BREAKS;

        handler.SetFlags(flags);
        handler.SetSpecialObjectTemplates(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates());

        if (wxSystemOptions::GetOptionInt(wxT("odt.import.ensure-essential-attributes-set")) == 1)
            handler.SetEnsureEssentialParagraphAttributesSet(true);
        else
        {
            // Check whether this style has essential attributes. If it does, we won't need to
            // set them in the base styles.
            if (destinationSheet)
            {
                wxRichTextStyleSheetDefaults sheetDefaults(destinationSheet);
                handler.SetEnsureEssentialParagraphAttributesSet(!sheetDefaults.GetDefaultAttributes().HasFontFaceName() || !sheetDefaults.GetDefaultAttributes().HasFontSize());
            }
            else
                handler.SetEnsureEssentialParagraphAttributesSet(false);
        }

        handler.SetImportImages(true);
        handler.SetRespectSpecifiedImageSize(true);

        if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->HasProperty(wxT("ApplyDefaultsToParagraphStyles")))
            handler.SetApplyStyleSheetDefaults(!wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyBool(wxT("ApplyDefaultsToParagraphStyles")));

        // TODO: some way of getting the string table
        if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->HasProperty(wxT("ImportFontSubstitutionMethod")))
        {
            handler.SetFontSubstitutionMethod((int) wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyLong(wxT("ImportFontSubstitutionMethod")));
        }

#ifdef wxHAVE_RICHTEXT2
        if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates())
        {
            if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->HasProperty(wxT("Misc/ImportCrossReferences")))
            {
                handler.SetImportCrossReferences(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyBool(wxT("Misc/ImportCrossReferences")));
            }
        }
#endif

#if joUSE_MATHOBJECT
        handler.SetImportVectorImagesAsDrawings(true);
        handler.SetWMFToSVGConverter(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyString(wxT("WMF2SVGCommand")));

        handler.SetMaxImageWidth(-1);
        long vectorScale = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetPropertyLong(wxT("VectorImageImportScale"));
        if (vectorScale > 0)
            handler.SetVectorImageImportScale(vectorScale);
#endif

        buffer.SetStyleSheet(& bufferStyleSheet);

        bool success = handler.LoadFile(& buffer, stream);

        if (!success)
            return false;

        if (buffer.GetStyleSheet())
        {
            wxAutomaticStylesHelper::RemoveUnusedStyles(& buffer, buffer.GetStyleSheet());

            if (!handler.GetApplyStyleSheetDefaults())
                RichTextUtilities::EnsureEssentialAttributesSet(buffer.GetStyleSheet());
        }

        buffer.UpdateRanges();

        return success;
    }

}
#endif

bool wxRichTextCtrlEx::HTMLToBuffer(HTMLDataObject& data, wxRichTextBuffer& buffer, wxRichTextStyleSheet& bufferStyleSheet, wxString& errorMsg, wxRichTextStyleSheet* destinationSheet)
{
    wxString text(data.GetHTML());
#ifdef __WXDEBUG__
    wxLogInfo(wxT("%s"), text.c_str());
#endif

    if (text.Length() > 0)
    {
        wxRichTextHTMLAdvHandler handler;
        handler.SetSpecialObjectTemplates(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates());
        handler.SetParseTables(true);

        int flags = wxRICHTEXT_HANDLER_USE_CSS|wxRICHTEXT_HANDLER_XHTML|wxRICHTEXT_HANDLER_STORE_BOOKMARKS;
        flags |= wxRICHTEXT_HANDLER_PROCESS_CSS;
        handler.SetFlags(flags);
        handler.SetEncoding(wxT("UTF-8"));

        wxStringInputStream stream(text);
        // Necessary?
        //buffer.SetBasicStyle(GetBasicStyle());

        buffer.SetStyleSheet(& bufferStyleSheet);

        if (handler.LoadFile(& buffer, stream) && buffer.GetChildCount() > 0)
        {
            return true;
        }
    }
    return false;
}

bool wxRichTextCtrlEx::PasteFromHTML(int pos, int flags)
{
    HTMLDataObject data;

#ifdef __WXMSW__
    // Get whole HTML text, not just the fragment.
    // Function added by JACS on Windows only (currently)
    data.SetProvision(HTMLDataObject::HTML);
#endif
    wxTheClipboard->GetData(data);

    wxString errorMsg;
    wxRichTextBuffer buffer;
    wxRichTextStyleSheet bufferStyleSheet;
    if (HTMLToBuffer(data, buffer, bufferStyleSheet, errorMsg, GetStyleSheet()))
    {
        return DoPasteBuffer(buffer, pos);
    }

    return false;
}

/// Paste a buffer into the control, updating UI if styles changed
bool wxRichTextCtrlEx::DoPasteBuffer(wxRichTextBuffer& buffer, int pos)
{
    wxRichTextEditorContainerWindow* containerWindow = FindContainerWindow();
    buffer.UpdateRanges();

    wxASSERT(buffer.GetStyleSheet() != NULL);

#ifdef wxHAVE_RICHTEXT2
    RichTextUtilities::MakeTagIdsUnique(buffer);
#endif

    wxRichTextStyleSheet* documentSheet = containerWindow->GetDocumentStyleSheet();

    // Fill in any empty paragraph styles with the current paragraph style
    wxString currentParaStyle;
    wxRichTextParagraph* para = RichTextUtilities::GetParagraphAtPositionSafe(this, pos, true);
    if (para)
        currentParaStyle = para->GetAttributes().GetParagraphStyleName();

    // If we didn't have a style sheet, first make one up from the buffer.
    RichTextUtilities::RestoreMissingStyles(buffer, buffer.GetStyleSheet(), containerWindow->GetStyleSheetToEdit());

    bool styleSheetChanged = false;

    // TODO: check why other paste functions use documentSheet, not wxRTC sheet.
    // NEW: go back to documentSheet, and then update the editor sheet

    if (documentSheet)
    {
        // Note: at present, in this call, only automatic styles are merged back into the last argument, not named styles.
        // Named styles are only merged back into the penultimate argument. Why??
        // We really want to do merging for project sheet, document sheet and editor sheet in one go if possible.
        // OK, now (2022-02-03) merges non-auto styles too.

        styleSheetChanged = RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles(
            buffer.GetStyleSheet(), buffer, containerWindow->GetStyleSheetToEdit(), documentSheet);
    }

    // Editor should now reflect the document (merged) sheet

    *(GetStyleSheet()) = * documentSheet;

#if 0
    // Copy new non-auto styles to document style sheet and editor style sheet, since the above didn't copy new non-auto styles
    // to the editor style sheet
    if (styleSheetChanged)
    {
        // WRONG: should only copy styles that are used in buffer. So could create a restricted sheet from buffer.GetStyleSheet(). Except need base styles!
        if (containerWindow->GetDocumentStyleSheet())
            RichTextUtilities::MergeStyleSheetsEx(buffer.GetStyleSheet(), containerWindow->GetDocumentStyleSheet(), false /* don't override existing */, false /* not automatic */, true /* merge non-auto */, true /* copy necessary base styles too */);
        RichTextUtilities::MergeStyleSheetsEx(buffer.GetStyleSheet(), GetStyleSheet(), false /* don't override existing */, false /* not automatic */, true /* merge non-auto */, true /* copy necessary base styles too */);

    }
#endif

    buffer.SetStyleSheet(GetStyleSheet());

    // Apply scaled style sheet
    wxAutomaticStylesHelper helper(& buffer);

    // Fix any missing styles
    if (!currentParaStyle.IsEmpty())
    {
        wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
        it.FirstParagraph();
        while (it.HasParagraph())
        {
            wxRichTextParagraph* para = it.GetCurrentParagraph();
            if (para->GetAttributes().GetParagraphStyleName().IsEmpty())
                para->GetAttributes().SetParagraphStyleName(currentParaStyle);
            it.NextParagraph();
        }
    }

    // If we're pasting within a non-empty paragraph, don't change the current paragraph style.
    // So set the first paragraph style to this paragraph style.
    RichTextUtilities::CheckAndSetFirstParagraphStyleToCurrentParagraphStyle(buffer, this, pos);

    // Apply the style sheet, potentially with new styles.
    // Must be the RTC sheet, since it's scaled, and the document sheet isn't.
    helper.ApplyStyleSheet(GetStyleSheet());

    // Improve automatic paragraph style names by making them relative to Normal or Standard
    int normaliseCount = RichTextUtilities::NormaliseAutomaticParagraphStyles(buffer, GetStyleSheet());
    if (normaliseCount > 0)
        styleSheetChanged = true;

    // Ensure we don't break up a bookmark or URL, if possible.
    RichTextUtilities::ApplyURLToInsertedBuffer(this, & buffer);

    // Do final, application-specific pre-paste processing such as reference resolving
    if (containerWindow)
        containerWindow->ApplyPrePasteProcessing(buffer, this);

#if defined(wxHAVE_RICHTEXT2)
    GetFocusObject()->InsertParagraphsWithUndo(& GetBuffer(), pos+1, buffer, this, 0);
    ShowPosition(pos + buffer.GetOwnRange().GetEnd());
#else
    GetBuffer().InsertParagraphsWithUndo(pos+1, buffer, this, 0);
    ShowPosition(pos + bufferGetRange().GetEnd());
#endif

    buffer.SetStyleSheet(NULL);

    // If we changed the editor's style sheet during the import,
    // reflect the changes in the document (merged) style sheet and palette
    if (styleSheetChanged)
    {
        wxAutomaticStylesHelper::NotifyStyleSheetChanged(GetBuffer(), this, GetStyleSheet());
        containerWindow->OnStyleSheetChanged(containerWindow->GetStyleSheetToEdit());
    }

    //wxLogDebug(wxT("%s"), text.c_str());
    //wxLogDebug(wxT("There were %d paragraphs. Partial paragraph: %d"), (int) buffer.GetChildCount(), (int) buffer.GetPartialParagraph());

    return true;
}

#endif

void wxRichTextCtrlEx::OnPasteUnformatted(wxCommandEvent& event)
{
    if (CanPasteUnformatted())
    {
        PasteUnformatted();
    }
}

void wxRichTextCtrlEx::OnUpdatePasteUnformatted(wxUpdateUIEvent& event)
{
    if (IsClipboardCheckingFast())
        event.Enable(CanPasteUnformatted());
    else
        event.Enable(IsEditable());
}

void wxRichTextCtrlEx::OnPaste(wxCommandEvent& event)
{
    if (CanPaste())
    {
        Paste();
        SendTextUpdatedEvent();
    }
}

void wxRichTextCtrlEx::OnCut(wxCommandEvent& event)
{
    if (CanCut() && IsEditable())
    {
        Cut();
        SendTextUpdatedEvent();
    }
}

#if !defined(wxHAVE_RICHTEXT2)
/// Does all of the selection, or the current caret position, have this wxTextAttrEffects flag(s)?
bool wxRichTextCtrlEx::DoesSelectionHaveTextEffectFlag(int flag)
{
    wxRichTextAttr attr;
    attr.SetFlags(wxTEXT_ATTR_EFFECTS);
    attr.SetTextEffectFlags(flag);
    attr.SetTextEffects(flag);

    if (HasSelection())
    {
        return HasCharacterAttributes(GetSelectionRange(), attr);
    }
    else
    {
        // If no selection, then we need to combine current style with default style
        // to see what the effect would be if we started typing.
        long pos = GetAdjustedCaretPosition(GetCaretPosition());
        if (GetStyle(pos, attr))
        {
            if (IsDefaultStyleShowing())
                wxRichTextApplyStyle(attr, GetDefaultStyleEx());
            return (attr.GetTextEffectFlags() & flag) != 0;
        }
    }
    return false;
}
#endif

bool wxRichTextCtrlEx::IsSelectionSuperscript()
{
    return DoesSelectionHaveTextEffectFlag(wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
}

bool wxRichTextCtrlEx::IsSelectionSubscript()
{
    return DoesSelectionHaveTextEffectFlag(wxTEXT_ATTR_EFFECT_SUBSCRIPT);
}

bool wxRichTextCtrlEx::IsSelectionCaps()
{
    return DoesSelectionHaveTextEffectFlag(wxTEXT_ATTR_EFFECT_CAPITALS);
}

bool wxRichTextCtrlEx::IsSelectionSmallCaps()
{
    return DoesSelectionHaveTextEffectFlag(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
}

bool wxRichTextCtrlEx::IsSelectionStrikethrough()
{
    return DoesSelectionHaveTextEffectFlag(wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
}

#if wxHAVE_RICHTEXT2
#define USE_PARAGRAPH_GUIDELINES 1
#endif

// Note that this function is not virtual in wxWidgets yet, so if adopting wxWidgets wxRTC, ensure
// the name change/virtual keyword are both included in wxRTC.
bool wxRichTextCtrlEx::DoProcessDelayedImageLoading(const wxRect& screenRect, wxRichTextParagraphLayoutBox* box, int& loadCount)
{
#ifdef wxHAVE_RICHTEXT2
    // Process drawing objects and load/convert if delayed caching is on
    wxRichTextDrawingObjectOptions options;
    options.CopyFromApplication();
    {
        wxRichTextIterator it(box, wxRichTextIterator::RECURSE);
        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextObject* obj = it.GetCurrentObject();
            if (obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("drawing-object"))
            {
                wxRichTextImageField* field = wxDynamicCast(obj, wxRichTextImageField);
                if (field && field->IsShown())
                {
                    const wxRect& rect(field->GetRect());
                    if ((rect.GetBottom() < screenRect.GetTop()) || (rect.GetTop() > screenRect.GetBottom()))
                    {
                        field->ResetImageCache();
                    }
                    else if (!field->GetImageCache().IsOk())
                    {
                        if (options.HasOnLoadActions())
                            loadCount += wxRichTextDrawingObjectTemplate::ProcessDrawingObjectAfterLoading(field, options);

                        // On-screen
                        wxRichTextDrawingContext context(& GetBuffer());
                        context.SetLayingOut(true);
                        context.EnableDelayedImageLoading(false);

                        wxRect marginRect, borderRect, contentRect, paddingRect, outlineRect;
                        marginRect = field->GetRect(); // outer rectangle, will calculate contentRect
                        if (marginRect.GetSize() != wxDefaultSize)
                        {
                            wxClientDC dc(this);
                            wxRichTextAttr attr(field->GetAttributes());
                            field->AdjustAttributes(attr, context);
                            field->GetBoxRects(dc, & GetBuffer(), attr, marginRect, borderRect, contentRect, paddingRect, outlineRect);

                            wxImage image;
                            bool changed = false;
                            if (field->LoadAndScaleImageCache(image, contentRect.GetSize(), false, changed) && changed)
                            {
                                loadCount ++;
                            }
                        }
                    }
                }
            }

            it.NextObject();
        }
    }

    int drawingObjectCount = loadCount;
#endif

#ifdef wxHAVE_RICHTEXT2
    // Now do for ordinary images
    wxRichTextCtrl::DoProcessDelayedImageLoading(screenRect, box, loadCount);

    if (box == & GetBuffer() && drawingObjectCount > 0)
    {
        GetBuffer().Invalidate();

        // Avoid invalidating images we just loaded
        bool delayed = GetDelayedImageLoading();
        EnableDelayedImageLoading(false);

        LayoutContent();

        EnableDelayedImageLoading(delayed);
    }
#endif

    return true;
}

/// Paint the background
void wxRichTextCtrlEx::PaintBackground(wxDC& dc)
{
    wxRichTextCtrl::PaintBackground(dc);

#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    // Shouldn't have to do this if we call PaintBackground after a potential Layout
    wxRect availableSpace(GetUnscaledSize(GetClientSize()));
#if 0
    if (GetBuffer().IsDirty())
    {
        wxRichTextDrawingContext context(& GetBuffer());
        
        dc.SetUserScale(GetScale(), GetScale());
        
        GetBuffer().Layout(dc, context, availableSpace, availableSpace, wxRICHTEXT_FIXED_WIDTH|wxRICHTEXT_VARIABLE_HEIGHT);

        dc.SetUserScale(1.0, 1.0);
        //SetupScrollbars();
    }
#endif

    wxRect drawingArea(GetUpdateRegion().GetBox());
    drawingArea.SetPosition(GetUnscaledPoint(GetLogicalPoint(drawingArea.GetPosition())));
#else

    // 2.8.12 RTC

    wxRect availableSpace(GetClientSize());
    if (GetBuffer().GetDirty())
    {
        GetBuffer().Layout(dc, availableSpace, wxRICHTEXT_FIXED_WIDTH|wxRICHTEXT_VARIABLE_HEIGHT);
        GetBuffer().SetDirty(false);
        SetupScrollbars();
    }

    wxRect drawingArea(GetUpdateRegion().GetBox());
    drawingArea.SetPosition(GetLogicalPoint(drawingArea.GetPosition()));
#endif
    // wxHAVE_RICHTEXT2

#if USE_PARAGRAPH_GUIDELINES
    bool useParagraphBreakGuidelines = false;
    wxPen paragraphPen;
    if (wxRichTextCtrlEx::IsCustomHighlightingEnabled())
    {
        int idx = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinition(wxT("Paragraph break"));
        if (idx != wxNOT_FOUND)
        {
            wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->GetHighlightDefinition(idx);
            if (def && def->GetAttr().GetBackgroundColour().IsOk())
            {
                useParagraphBreakGuidelines = def->IsEnabled();
                paragraphPen = wxPen(def->GetAttr().GetBackgroundColour(), 1, UIUtilities::DisplayUsesWayland() ? wxPENSTYLE_SOLID : wxPENSTYLE_DOT);
            }
        }
    }
#endif

    wxRichTextIterator it(& GetBuffer());
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* child = it.GetCurrentParagraph();
        wxASSERT (child != NULL);
        
        if (child)
        {
            wxRect childRect(child->GetPosition(), child->GetCachedSize());
            
            if (childRect.GetTop() > drawingArea.GetBottom())
            {
                // Stop drawing
                break;
            }
            else if (childRect.GetBottom() < drawingArea.GetTop())
            {
                // Skip
            }
            else
            {
                if (child->GetAttributes().HasPageBreak())
                {
                    wxPen breakPen(*wxLIGHT_GREY, 1, UIUtilities::DisplayUsesWayland() ? wxPENSTYLE_SOLID : wxPENSTYLE_DOT);
                    dc.SetPen(breakPen);
                    dc.SetLogicalFunction(wxCOPY);
                    dc.SetBackgroundMode(wxTRANSPARENT);
                    dc.DrawLine(0, childRect.y-2, availableSpace.GetRight(), childRect.y-2);
                }

#if USE_PARAGRAPH_GUIDELINES
                if (useParagraphBreakGuidelines)
                {
                    dc.SetPen(paragraphPen);
                    dc.SetLogicalFunction(wxCOPY);
                    dc.SetBackgroundMode(wxTRANSPARENT);
                    dc.DrawLine(0, childRect.GetBottom(), availableSpace.GetRight(), childRect.GetBottom());
                }
#endif
            }
        }
        
        it.NextParagraph();
    }
}

#ifdef wxHAVE_RICHTEXT2
void wxRichTextCtrlEx::DoLayoutBuffer(wxRichTextBuffer& buffer, wxDC& dc, wxRichTextDrawingContext& context, const wxRect& rect, const wxRect& parentRect, int flags)
{
    // Mark objects that are within tags that support special markup, such as note objects.
    // This has to be done before layout, since it may affect the size of objects when
    // retrieving virtual attributes.
    if (wxRichTextCtrlEx::IsCustomHighlightingEnabled() || (wxRichTextCtrlEx::IsSpecialHighlightingEnabled() && !GetSpecialHighlightAttr().IsDefault()))
        MarkupObjectsWithinTags(buffer, !wxRichTextCtrlEx::IsCustomHighlightingEnabled());

    wxRichTextCtrl::DoLayoutBuffer(buffer, dc, context, rect, parentRect, flags);
}

// Mark objects that are within special tags such as notes.
void wxRichTextCtrlEx::MarkupObjectsWithinTags(wxRichTextParagraphLayoutBox& box, bool markersOnly)
{
    wxRichTextIterator it(& box, wxRichTextIterator::NORECURSE);
    it.FirstObject();
    int tagCount = 0;
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (wxRichTextSpecialObject::IsSpecialObject(obj))
        {
            // Quick test for suitable object
            bool startTag = false, endTag = false;
            wxString objectName = obj->GetProperties().GetPropertyString(wxT("object-name"));
            if (!markersOnly || (objectName == wxT("marker")))
            {
                if (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))
                {
                    startTag = true;
                }
                else if (obj->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes"))
                {
                    endTag = true;
                }
                if (startTag||endTag)
                {
                    wxRichTextSpecialObject specialObj(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates(), obj);
                    if (specialObj.GetTemplate() && specialObj.GetTemplate()->CanHighlightContent(obj))
                    {
                        if (startTag)
                            tagCount ++;
                        else if (endTag)
                            tagCount --;
                    }
                }
            }
        }
        else if (obj->IsKindOf(CLASSINFO(wxRichTextTable)))
        {
            wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);
            int row, col;
            for (row = 0; row < table->GetRowCount(); row ++)
            {
                for (col = 0; col < table->GetColumnCount(); col ++)
                {
                    wxRichTextCell* cell = table->GetCell(row, col);
                    if (cell->IsShown())
                        MarkupObjectsWithinTags(* cell, markersOnly);
                }
            }
        }
        else if (obj->IsComposite())
        {
            wxRichTextParagraphLayoutBox* composite = wxDynamicCast(obj, wxRichTextParagraphLayoutBox);
            if (composite)
            {
                MarkupObjectsWithinTags(* composite, markersOnly);
            }
        }
        else
        {
            // Neither special nor composite, so fair game for setting attribute
            if (tagCount > 0)
                obj->GetProperties().SetProperty(wxT("HighlightWithinTags"), wxT("1"));
            else
                obj->GetProperties().Remove(wxT("HighlightWithinTags"));
        }

        it.NextObject();
    }
}

// Find the first start tag with markup ability, from this object backwards.
wxRichTextObject* wxRichTextCtrlEx::FindStartTagWithFormatting(wxRichTextObject* obj, wxRichTextSpecialObjectTemplate** templ)
{
    wxRichTextParagraph* para = wxDynamicCast(obj->GetParent(), wxRichTextParagraph);
    wxRichTextObject* o = RichTextUtilities::GetPreviousSibling(obj);
    while (para)
    {
        while (o)
        {
            if (o->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))
            {
                wxRichTextSpecialObject specialObj(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates(), o);
                if (specialObj.GetTemplate() && specialObj.GetTemplate()->CanHighlightContent(o))
                {
                    (*templ) = specialObj.GetTemplate();
                    return o;
                }
            }
            
            o = RichTextUtilities::GetPreviousSibling(o);
        }
        para = wxDynamicCast(RichTextUtilities::GetPreviousSibling(para), wxRichTextParagraph);
        if (para)
        {
            if (para->GetChildCount() > 0)
                o = para->GetChild(para->GetChildCount()-1);
        }
    }

    return NULL;
}

#endif

/*
 * Base class for text control or richtext control
 */

// Set the text and don't process the update
void wxRichTextCtrlEx::SetValueNoUpdate(const wxString& text)
{
    m_ignoreUpdate = true;
    Freeze();

    if (stIsXML(text))
    {
        wxRichTextXMLHandler handler;
        handler.SetFlags(wxRICHTEXT_HANDLER_CONVERT_FACENAMES);
        wxStringInputStream stream(text);

        ClearAll();

        if (!handler.LoadFile(& GetBuffer(), stream))
            ChangeValue(text);
    }
    else
        ChangeValue(text);
    Thaw();
    m_ignoreUpdate = false;
}

// Clear the text and don't process the update
void wxRichTextCtrlEx::ClearNoUpdate()
{
    m_ignoreUpdate = true;
    ClearAll();
    m_ignoreUpdate = false;
}

// Really need this to be implemented in wxRTC - clear everything regardless of focus object.
void wxRichTextCtrlEx::ClearAll()
{
#ifdef wxHAVE_RICHTEXT2
    SetFocusObject(& GetBuffer());
#endif
    Clear();
}

// Switches table and box guidelines on or off according to highlight settings
void wxRichTextCtrlEx::EnableGuidelines(bool enableHighlighting)
{
#ifdef wxHAVE_RICHTEXT2
    bool enableGuidelines = enableHighlighting;
    if (enableGuidelines && wxRichTextSymbolHighlightManager::Get())
    {
        int idx = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinition(wxT("Guidelines"));
        if (idx != wxNOT_FOUND)
        {
            wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->GetHighlightDefinition(idx);
            if (def)
            {
                enableGuidelines = def->IsEnabled();
            }
        }
    }
    if (enableGuidelines)
        SetExtraStyle(GetExtraStyle() & ~wxRICHTEXT_EX_NO_GUIDELINES);
    else
        SetExtraStyle(GetExtraStyle() | wxRICHTEXT_EX_NO_GUIDELINES);
#else
    wxUnusedVar(enableHighlighting);
#endif
}

#ifdef wxHAVE_RICHTEXT2
// Shows the special highlight.
bool wxRichTextCtrlEx::ShowSpecialHighlight(const wxString& id, bool hideExisting, bool refresh, bool ensureVisible)
{
    if (hideExisting && id != GetSpecialHighlightId() && !GetSpecialHighlightId().IsEmpty())
    {
        wxRichTextObject* obj = RichTextUtilities::FindObjectById(GetBuffer(), GetSpecialHighlightId());
        if (obj)
            obj->SetAttributes(wxRichTextAttr());
    }

    //wxASSERT(!GetSpecialHighlightAttr().IsDefault());

    wxRichTextObject* obj = RichTextUtilities::FindObjectById(GetBuffer(), id);
    if (obj)
        obj->SetAttributes(GetSpecialHighlightAttr());

    SetSpecialHighlightId(id);

    if (refresh)
    {
        // Only layout again if we didn't merely change some colours, which could
        // change object positioning.
        if (0 != (GetSpecialHighlightAttr().GetFlags() & ~(wxTEXT_ATTR_BACKGROUND_COLOUR|wxTEXT_ATTR_TEXT_COLOUR)))
            Invalidate();
        Refresh();
    }

    if (ensureVisible && obj)
    {
        wxRichTextParagraphLayoutBox* oldFocus = GetFocusObject();
        wxRichTextObject* o = obj;
        while (o && o->GetParentContainer() != & GetBuffer())
        {
            o = o->GetParent();
        }
        if (o)
        {
            SetFocusObject(& GetBuffer());
            ShowPosition(o->GetRange().GetStart());

            // Check the end tag is visible
            wxRichTextField* startTag = wxDynamicCast(obj, wxRichTextField);
            if (startTag)
            {
                wxRichTextField* endTag = wxRichTextHTMLElementTemplate::FindEndTagById(startTag);
                wxRichTextObject* o2 = endTag;
                while (o2 && o2->GetParentContainer() != & GetBuffer())
                {
                    o2 = o2->GetParent();
                }
                if (o2 && !IsPositionVisible(o2->GetRange().GetStart()))
                {
                    ShowPosition(o2->GetRange().GetStart());
                }
            }

            if (GetFocusObject() != oldFocus)
                SetFocusObject(oldFocus);
        }
    }

    return obj != NULL;
}

// Hides the special highlight.
bool wxRichTextCtrlEx::HideSpecialHighlight(const wxString& id, bool refresh)
{
    wxRichTextObject* obj = RichTextUtilities::FindObjectById(GetBuffer(), id);
    if (obj)
        obj->SetAttributes(wxRichTextAttr());
    if (obj && refresh)
    {
        Invalidate();
        Refresh();
    }

    return obj != NULL;
}

// Removes all markers
int wxRichTextCtrlEx::RemoveAllHighlightMarkers(bool refresh)
{
    int count = RichTextUtilities::DeleteMarkers(GetBuffer(), this);
    if (refresh && count > 0)
    {
        Invalidate();
        Refresh();
    }

    return count;
}
#endif

// Get the (enhanced) control containing the object
wxRichTextCtrlEx* wxRichTextCtrlEx::GetRichTextCtrl(wxRichTextObject* obj)
{
    wxRichTextBuffer* buf = obj->GetBuffer();
    if (buf)
        return wxDynamicCast(buf->GetRichTextCtrl(), wxRichTextCtrlEx);
    else
        return NULL;
}

IMPLEMENT_DYNAMIC_CLASS(wxRichTextFontDialog, wxDialog)

int wxRichTextFontDialog::ShowModal()
{
    wxTextAttrEx attr;
    if (m_fontData.GetInitialFont().Ok())
        attr.SetFont(m_fontData.GetInitialFont());

    if (m_fontData.GetColour().Ok())
        attr.SetTextColour(m_fontData.GetColour());

    wxRichTextFormattingDialog formatDlg(wxRICHTEXT_FORMAT_FONT, GetParent(), GetTitle());
    wxRichTextCustomColours customColours(& formatDlg);
    formatDlg.SetAttributes(attr);
    
    if (formatDlg.ShowModal() == wxID_OK)
    {
        wxTextAttrEx attr(formatDlg.GetAttributes());

        m_fontData.SetChosenFont(attr.GetFont());
        m_fontData.SetColour(attr.GetTextColour());

        return wxID_OK;
    }
    else
        return wxID_CANCEL;
}

#if 0
IMPLEMENT_CLASS(wxRichTextEditingHandler, wxEvtHandler)

void wxRichTextEditingHandler::Init()
{
}
#endif

// Override to use a different function to launch a file
bool wxRichTextEditorCustomisations::ExecuteFile(const wxString& filename, wxWindow* WXUNUSED(parentWindow))
{
    return UIUtilities::ExecuteFile(filename);
}

// Override to use a different function to launch an HTML file or URL
bool wxRichTextEditorCustomisations::ViewHTMLFile(const wxString& filename, wxWindow* WXUNUSED(parentWindow))
{
    return UIUtilities::ViewHTMLFile(filename);
}

// Returns a suitable size for the given control
wxSize wxRichTextEditorCustomisations::GetControlSize(wxRichTextEditorContainerWindow* win, wxWindowID id)
{
    if (id == wxID_RICHTEXT_STYLE)
        return wxSize(HiDPI::Scale(160, win), -1);
    else if (id == wxID_RICHTEXT_TEXT_SIZE)
#ifdef __WXGTK__
        // Fonts tend to be chunkier on Linux
        return wxSize(HiDPI::Scale(80, win), -1);
#else
    return wxSize(HiDPI::Scale(50, win), -1);
#endif
    else if (id == wxID_RICHTEXT_TEXT_FONT)
        return wxSize(HiDPI::Scale(170, win), -1);
    else
    {
        wxASSERT(false);
        return wxSize(100, -1);
    }
}

wxSize wxRichTextEditorCustomisations::GetInsertedPictureSize(wxRichTextEditorContainerWindow* win, const wxImage& image)
{
    if (win && image.GetWidth() > win->GetSize().x)
    {
        int maxSize = win->GetSize().x;
        double scale = (double) maxSize/image.GetWidth();
        wxSize sz((int) (scale * image.GetWidth()), (int) (scale * image.GetHeight()));
        return sz;
    }
    else
        return wxSize(image.GetWidth(), image.GetHeight());
}

#ifdef wxHAVE_RICHTEXT2

IMPLEMENT_CLASS(wxRichTextEnhancedFormattingDialogFactory, wxRichTextFormattingDialogFactory)

/// Create a page, given a page identifier
wxPanel* wxRichTextEnhancedFormattingDialogFactory::CreatePage(int page, wxString& title, wxRichTextFormattingDialog* dialog)
{
    if (page == wxRICHTEXT_FORMAT_PICTURE)
    {
        // We will set properties for this page after we have created the formatting dialog,
        // since it's there we have access to the rich text control, image object, etc.
        wxRichTextPicturePage* p = new wxRichTextPicturePage(dialog->GetBookCtrl(), wxID_ANY);
        title = _("Picture");
        return p;
    }
#if 0
    else if (page == wxRICHTEXT_FORMAT_ADVANCED_PICTURE)
    {
        // We will set properties for this page after we have created the formatting dialog,
        // since it's there we have access to the rich text control, image object, etc.
        wxRichTextAdvancedPicturePage* p = new wxRichTextAdvancedPicturePage(dialog->GetBookCtrl(), wxID_ANY);
        title = _("Advanced");
        return p;
    }
#endif
    else
        return wxRichTextFormattingDialogFactory::CreatePage(page, title, dialog);
}

/// Enumerate all available page identifiers
int wxRichTextEnhancedFormattingDialogFactory::GetPageId(int i) const
{
    if (i == 0)
        return wxRICHTEXT_FORMAT_PICTURE;
#if 0
    else if (i == (wxRichTextFormattingDialogFactory::GetPageIdCount()-1))
        return wxRICHTEXT_FORMAT_ADVANCED_PICTURE;
#endif
    else
        return wxRichTextFormattingDialogFactory::GetPageId(i-1);
}

/// Get the number of available page identifiers
int wxRichTextEnhancedFormattingDialogFactory::GetPageIdCount() const
{
    return wxRichTextFormattingDialogFactory::GetPageIdCount() + 1;
}

void wxSetEnhancedFormatDialogFactory()
{
    wxRichTextFormattingDialog::SetFormattingDialogFactory(new wxRichTextEnhancedFormattingDialogFactory);
}

// TODO: the ability to switch visible bookmarks on and off via the UI

class wxRichTextEnhancedDrawingHandler: public wxRichTextDrawingHandler
{
public:
    wxRichTextEnhancedDrawingHandler()
    {
        SetName(wxT("enhanceddrawing"));
        //m_bookmarkBackgroundColour = wxColour(220, 220, 220);
        //m_bookmarkVisibility = true;
    }

    /**
        Returns @true if this object has virtual attributes that we can provide.
    */
    virtual bool HasVirtualAttributes(wxRichTextObject* obj) const;

    /**
        Provides virtual attributes.
    */
    virtual bool GetVirtualAttributes(wxRichTextAttr& attr, wxRichTextObject* obj) const;

    /**
        Gets the count for mixed virtual attributes for individual positions within the object.
        For example, individual characters within a text object may require special highlighting.
    */
    virtual int GetVirtualSubobjectAttributesCount(wxRichTextObject* obj) const;

    /**
        Gets the mixed virtual attributes for individual positions within the object.
        For example, individual characters within a text object may require special highlighting.
        The function is passed the count returned by GetVirtualSubobjectAttributesCount.
    */
    virtual int GetVirtualSubobjectAttributes(wxRichTextObject* obj, wxArrayInt& positions, wxRichTextAttrArray& attributes) const;

    /**
        Do we have virtual text for this object? Virtual text allows an application
        to replace characters in an object for editing and display purposes, for example
        for highlighting special characters.
    */
    virtual bool HasVirtualText(const wxRichTextPlainText* obj) const;

    /**
        Gets the virtual text for this object.
    */
    virtual bool GetVirtualText(const wxRichTextPlainText* obj, wxString& text) const;

    // Old method, now customisable
#if 0
    void EnableBookmarkVisibility(bool b) { m_bookmarkVisibility = b; }
    bool GetBookmarkVisibility() const { return m_bookmarkVisibility; }

    wxColour    m_bookmarkBackgroundColour;
    bool        m_bookmarkVisibility;
#endif
};

bool wxRichTextEnhancedDrawingHandler::HasVirtualAttributes(wxRichTextObject* obj) const
{
    // Special highlighting (e.g. for narration) should work independently of
    // normal highlighting
    if (wxRichTextCtrlEx::IsSpecialHighlightingEnabled())
    {
        wxRichTextCtrlEx* richTextCtrl = wxRichTextCtrlEx::GetRichTextCtrl(obj);
        if (richTextCtrl && !richTextCtrl->GetSpecialHighlightAttr().IsDefault() && obj->GetProperties().GetPropertyString(wxT("HighlightWithinTags")) == wxT("1"))
            return true;
    }

    if (!wxRichTextCtrlEx::IsCustomHighlightingEnabled())
        return false;

    if ((wxSystemOptions::GetOptionInt(wxT("jutoh.highlighting.directcharacterformatting")) == 1) &&
        obj->GetAttributes().HasCharacterStyleName() &&
        wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetCharacterStyleName()))
    {
        wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionByName(wxT("Direct character formatting"));
        if (def && !def->GetAttr().IsDefault())
        {
            return true;
        }
    }

    wxString url = wxRichTextSpecialObject::GetActualURL(obj);

    if (!url.IsEmpty())
    {
        if (wxRichTextURLParser::HasBookmark(url))
        {
            if (wxRichTextSymbolHighlightManager::Get())
            {
                // Must be by name or it clashes with standalone bookmark definition which has symbol "bookmark"
                wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionByName(wxT("Bookmark"));
                if (def && !def->GetAttr().IsDefault())
                {
                    return true;
                }
            }
        }
        else
        {
            if (wxRichTextSymbolHighlightManager::Get())
            {
                wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionBySymbol(wxT("link"));
                if (def && !def->GetAttr().IsDefault())
                {
                    return true;
                }
            }
        }
    }

    if (obj->GetProperties().GetPropertyString(wxT("HighlightWithinTags")) == wxT("1"))
        return true;

    if (GetVirtualSubobjectAttributesCount(obj) > 0)
        return true;

    if (wxRichTextCtrlEx::IsStyleHighlightingEnabled())
    {
        if (obj->GetAttributes().HasCharacterStyleName())
        {
            wxRichTextBuffer* buffer = obj->GetBuffer();
            if (buffer && buffer->GetStyleSheet())
            {
                wxRichTextCharacterStyleDefinition* def = buffer->GetStyleSheet()->FindCharacterStyle(obj->GetAttributes().GetCharacterStyleName());
                if (def && wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetCharacterStyleName()) && !def->GetBaseStyle().IsEmpty())
                {
                    def = buffer->GetStyleSheet()->FindCharacterStyle(def->GetBaseStyle());
                }
                if (def && (!def->GetProperties().GetPropertyString(wxT("Text highlight colour")).IsEmpty() ||
                    !def->GetProperties().GetPropertyString(wxT("Background highlight colour")).IsEmpty()))
                {
                    return true;
                }
            }
        }
    }

#if wxUSE_RICHTEXT_FIELDS
    // There may be highlighting associated with a field, e.g. bookmark-ref
    if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates() && wxRichTextSymbolHighlightManager::Get() &&
        obj->GetProperties().HasProperty(wxT("object-name")))
    {
        wxRichTextSpecialObjectTemplate* templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(obj->GetProperties().GetPropertyString(wxT("object-name")));
        if (templ)
        {
            // Template may implement highlighting that differs according to object properties
            wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionByName(templ->GetEffectiveDisplayName(obj));
            // This shouldn't be necessary as the default implementation of GetEffectiveDisplayName is GetDisplayName, but just in case
            if (!def)
                def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionByName(templ->GetDisplayName());
            if (def && !def->GetAttr().IsDefault())
            {
                return true;
            }
        }
    }
#endif

    if (wxRichTextCtrlEx::IsCustomHighlightingEnabled() && wxRichTextActiveSpellCheck::Get() && wxRichTextActiveSpellCheck::Get()->IsEnabled())
    {
        wxRichTextCtrlEx* richTextCtrl = wxRichTextCtrlEx::GetRichTextCtrl(obj);
        if (richTextCtrl && richTextCtrl->GetAutomaticSpellChecking() && obj->GetProperties().HasProperty(wxT("_spell-markup")))
        {
            // Will always have virtual attributes
            return true;
#if 0
            wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionByName(wxT("Automatic spell checking"));
            if (def && !def->GetAttr().IsDefault())
            {
                return true;
            }
#endif
        }
    }

    return false;
}

bool wxRichTextEnhancedDrawingHandler::GetVirtualAttributes(wxRichTextAttr& attr, wxRichTextObject* obj) const
{
    // Special highlighting (e.g. for narration) should work independently of
    // normal highlighting
    bool specialHighlighting = false;
    if (wxRichTextCtrlEx::IsSpecialHighlightingEnabled())
    {
        wxRichTextCtrlEx* richTextCtrl = wxRichTextCtrlEx::GetRichTextCtrl(obj);
        if (richTextCtrl && !richTextCtrl->GetSpecialHighlightAttr().IsDefault())
            specialHighlighting = true;
    }

    if (!wxRichTextCtrlEx::IsCustomHighlightingEnabled() && !specialHighlighting)
        return false;

    bool hasAttr = false;
    if (wxRichTextCtrlEx::IsCustomHighlightingEnabled())
    {
        if ((wxSystemOptions::GetOptionInt(wxT("jutoh.highlighting.directcharacterformatting")) == 1) &&
            obj->GetAttributes().HasCharacterStyleName() && wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetCharacterStyleName()))
        {
            wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionByName(wxT("Direct character formatting"));
            if (def && !def->GetAttr().IsDefault())
            {
                hasAttr = true;
                attr = def->GetAttr();
            }
        }

        wxString url = wxRichTextSpecialObject::GetActualURL(obj);

        if (!url.IsEmpty())
        {
            if (wxRichTextURLParser::HasBookmark(url))
            {
                if (wxRichTextSymbolHighlightManager::Get())
                {
                    wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionByName(wxT("Bookmark"));
                    if (def && !def->GetAttr().IsDefault())
                    {
                        attr = def->GetAttr();
                        hasAttr = true;
                    }
                }
            }
            else
            {
                if (wxRichTextSymbolHighlightManager::Get())
                {
                    wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionBySymbol(wxT("link"));
                    if (def && !def->GetAttr().IsDefault())
                    {
                        attr = def->GetAttr();
                        hasAttr = true;
                        // No, we may need to apply further formatting
                        //return true;
                    }
                }
            }
        }
    }

    if (obj->GetProperties().GetPropertyString(wxT("HighlightWithinTags")) == wxT("1"))
    {
        wxRichTextSpecialObjectTemplate* templ = NULL;
        wxRichTextObject* startTag = wxRichTextCtrlEx::FindStartTagWithFormatting(obj, & templ);
        if (startTag && templ)
        {
            wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionByName(templ->GetDisplayName());
            // Actually this will always return NULL if disabled - see wxRichTextSymbolHighlightManager::FindHighlightDefinitionByName
            // in richtextsymbolhighlight.cpp
            if (def && def->IsEnabled())
            {
                wxRichTextAttr a = templ->GetContentHighlightAttributes(obj);
                if (!a.IsDefault())
                {
                    attr.Apply(a);
                }
            }
            // Have to return true from this function to avoid an assertion, even if we didn't
            // actually gather attributes - because we simplified HasVirtualAttributes
            hasAttr = true;
        }
    }

    if (wxRichTextCtrlEx::IsCustomHighlightingEnabled())
    {
        wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
        if (textObj)
        {
            if (wxRichTextCtrlEx::IsStyleHighlightingEnabled() && obj->GetAttributes().HasCharacterStyleName())
            {
                wxRichTextBuffer* buffer = obj->GetBuffer();
                if (buffer && buffer->GetStyleSheet())
                {
                    if (obj->GetAttributes().HasCharacterStyleName())
                    {
                        wxRichTextCharacterStyleDefinition* def = buffer->GetStyleSheet()->FindCharacterStyle(obj->GetAttributes().GetCharacterStyleName());
                        if (def && wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetCharacterStyleName()) && !def->GetBaseStyle().IsEmpty())
                        {
                            def = buffer->GetStyleSheet()->FindCharacterStyle(def->GetBaseStyle());
                        }
                        if (def)
                        {
                            wxString textHighlightColourStr = def->GetProperties().GetPropertyString(wxT("Text highlight colour"));
                            wxString bgHighlightColourStr = def->GetProperties().GetPropertyString(wxT("Background highlight colour"));

                            if (!textHighlightColourStr.IsEmpty() || !bgHighlightColourStr.IsEmpty())
                            {
                                wxRichTextAttr highlightAttr;
                                if (!textHighlightColourStr.IsEmpty())
                                    highlightAttr.SetTextColour(wxColour(textHighlightColourStr));
                                if (!bgHighlightColourStr.IsEmpty())
                                    highlightAttr.SetBackgroundColour(wxColour(bgHighlightColourStr));

                                attr.Apply(highlightAttr);
                                hasAttr = true;
                            }
                        }
                    }
                }
            }

            wxArrayInt positions;
            wxRichTextAttrArray attributes;
            int count = GetVirtualSubobjectAttributes(obj, positions, attributes);
            if (count > 0)
            {
                // Only need to apply the first one, because once splitting has been
                // done, this object will only have a single unique virtual attribute
                // for the whole thing.
                attr.Apply(attributes[0]);
                hasAttr = true;
            }
        }

#if wxUSE_RICHTEXT_FIELDS
        // There may be highlighting associated with a field, e.g. bookmark-ref
        if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates() && wxRichTextSymbolHighlightManager::Get() &&
            obj->GetProperties().HasProperty(wxT("object-name")))
        {
            wxRichTextSpecialObjectTemplate* templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(obj->GetProperties().GetPropertyString(wxT("object-name")));
            if (templ)
            {
                // Template may implement highlighting that differs according to object properties
                wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionByName(templ->GetEffectiveDisplayName(obj));
                // This shouldn't be necessary as the default implementation of GetEffectiveDisplayName is GetDisplayName, but just in case
                if (!def)
                    def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionByName(templ->GetDisplayName());
                if (def && !def->GetAttr().IsDefault())
                {
                    hasAttr = true;
                    wxRichTextAttr defAttr(def->GetAttr());
                    if (templ->GetDrawFieldAsText())
                        // Don't override font information too much if drawing as text
                        defAttr.SetFlags(defAttr.GetFlags()&~(wxTEXT_ATTR_FONT_SIZE|wxTEXT_ATTR_FONT_FACE));
                    attr.Apply(defAttr);
                }
            }
        }
#endif
    }

    if (wxRichTextCtrlEx::IsCustomHighlightingEnabled() && wxRichTextActiveSpellCheck::Get() && wxRichTextActiveSpellCheck::Get()->IsEnabled())
    {
        wxRichTextCtrlEx* richTextCtrl = wxRichTextCtrlEx::GetRichTextCtrl(obj);
        if (richTextCtrl && richTextCtrl->GetAutomaticSpellChecking() && obj->GetProperties().HasProperty(wxT("_spell-markup")))
        {
            wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionByName(wxT("Automatic spell checking"));
            if (def && !def->GetAttr().IsDefault())
            {
                attr.Apply(def->GetAttr());
            }
            attr.SetTextEffects(attr.GetTextEffects() | wxTEXT_ATTR_EFFECT_WAVY_LINE1);
            attr.SetTextEffectFlags(attr.GetTextEffectFlags() | wxTEXT_ATTR_EFFECT_WAVY_LINE1);
            hasAttr = true;
        }
    }

    return hasAttr;
}

int wxRichTextEnhancedDrawingHandler::GetVirtualSubobjectAttributesCount(wxRichTextObject* obj) const
{
    if (!wxRichTextCtrlEx::IsCustomHighlightingEnabled())
        return 0;

    wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
    if (textObj)
    {
        wxArrayInt positions;
        wxRichTextAttrArray attributes;
        return GetVirtualSubobjectAttributes(obj, positions, attributes);
    }
    return 0;
}

#define USE_BETTER_SMALL_CAPS 1

int wxRichTextEnhancedDrawingHandler::GetVirtualSubobjectAttributes(wxRichTextObject* obj,
    wxArrayInt& positions, wxRichTextAttrArray& attributes) const
{
    if (!wxRichTextCtrlEx::IsCustomHighlightingEnabled())
        return 0;

    wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
    if (textObj)
    {
        bool firstCharProcessed = false;

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        // See if we can indicate a drop caps at the first letter of the paragraph
        if (textObj->GetText().Length() > 0 && textObj->GetParent()->GetRange().GetStart() == textObj->GetRange().GetStart())
        {
            // Slightly quicker to search properties directly than use wxRichTextAdvancedAttr
            if (textObj->GetParent()->GetProperties().HasProperty(wxT("DropCapsEnabled")) && textObj->GetParent()->GetProperties().GetPropertyBool(wxT("DropCapsEnabled")))
            {
                wxRichTextAttr attr;
                attr.SetFontWeight(wxFONTWEIGHT_BOLD);
                attr.SetFontSize(22);
                positions.Add(0);
                attributes.Add(attr);
                firstCharProcessed = true;
            }
        }
#endif

        wxRichTextAttr attr;
        size_t i;
        for (i = 0; i < textObj->GetText().Length(); i++)
        {
            wxString str = textObj->GetText().Mid(i, 1);
            if (wxRichTextSymbolHighlightManager::Get())
            {
                wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionBySymbol(str);
                if (def && def->CanModifyVirtualAttributes() && !def->GetAttr().IsDefault())
                {
                    if (!((i == 0) && firstCharProcessed))
                    {
                        attr = def->GetAttr();
                        positions.Add(i);
                        attributes.Add(attr);
                    }
                }
            }
        }

#if USE_BETTER_SMALL_CAPS
        wxRichTextParagraph* para = wxDynamicCast(obj->GetParent(), wxRichTextParagraph);
        wxASSERT (para != NULL);
        if (para)
        {
            if ((obj->GetAttributes().HasTextEffects() && (obj->GetAttributes().GetTextEffects() & wxTEXT_ATTR_EFFECT_SMALL_CAPITALS)) ||
                (para->GetAttributes().HasTextEffects() && (para->GetAttributes().GetTextEffects() & wxTEXT_ATTR_EFFECT_SMALL_CAPITALS)))
            {
                wxRichTextAttr textAttr(para ? para->GetCombinedAttributes(obj->GetAttributes(), false /* no box attributes */) : obj->GetAttributes());
                wxRichTextAttr attr(obj->GetAttributes());
                if (textAttr.HasFontPointSize())
                {
                    attr.SetFontPointSize(int(((float(textAttr.GetFontSize()) * 1.33333) + 0.5)));
                    for (i = 0; i < textObj->GetText().Length(); i++)
                    {
                        wxString str = textObj->GetText().Mid(i, 1);
                        if (wxIsupper(str[0]) || !wxIsalnum(str[0]))
                        {
                            positions.Add(i);
                            attributes.Add(attr);
                        }
                    }
                }
            }
        }
#endif

        return positions.GetCount();
    }
    return 0;
}

bool wxRichTextEnhancedDrawingHandler::HasVirtualText(const wxRichTextPlainText* obj) const
{
    if (!wxRichTextCtrlEx::IsCustomHighlightingEnabled() || !wxRichTextCtrlEx::IsSymbolReplacementEnabled())
        return false;

    size_t i;
    for (i = 0; i < obj->GetText().Length(); i++)
    {
        if (wxRichTextSymbolHighlightManager::Get())
        {
            wxString str(obj->GetText().Mid(i, 1));
            wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionBySymbol(str);
            if (def && !def->GetReplacementSymbol().IsEmpty())
            {
                return true;
            }
        }
    }

    return false;
}

bool wxRichTextEnhancedDrawingHandler::GetVirtualText(const wxRichTextPlainText* obj, wxString& text) const
{
    if (!wxRichTextCtrlEx::IsCustomHighlightingEnabled())
        return false;

    if (text.Length() != obj->GetText().Length())
        text = obj->GetText();

    size_t i;
    for (i = 0; i < obj->GetText().Length(); i++)
    {
        wxString str(obj->GetText().Mid(i, 1));
        if (wxRichTextSymbolHighlightManager::Get())
        {
            wxRichTextSymbolHighlightDefinition* def = wxRichTextSymbolHighlightManager::Get()->FindHighlightDefinitionBySymbol(str);
            if (def && !def->GetReplacementSymbol().IsEmpty())
            {
                wxChar ch = def->GetReplacementSymbol()[0];
                text[i] = ch;
            }
        }
    }

    return true;
}

void wxSetEnhancedDrawingHandler()
{
    wxRichTextBuffer::AddDrawingHandler(new wxRichTextEnhancedDrawingHandler);
}

// Override to create more table properties dialog pages.
bool wxRichTextEnhancedTablePropertiesPageFactory::CreateAdditionalPages(wxRichTextTablePropertiesDialog* dialog, wxNotebook* parent)
{
    wxRichTextObjectPropertiesPage::ShowBoldHeaders(true);
    wxRichTextObjectPropertiesPage* page = new wxRichTextObjectPropertiesPage(parent);
    parent->AddPage(page, _("Advanced"));
    return true;
}

// Override to collect data from the table before editing.
bool wxRichTextEnhancedTablePropertiesPageFactory::Get(wxRichTextTablePropertiesDialog* dialog, wxRichTextTable* table, const wxRichTextTableBlock& block)
{
    wxRichTextObjectPropertiesPage* page = wxDynamicCast(dialog->FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (page)
    {
        m_oldData.Clear();
        m_oldData.SetPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));
        m_oldData.CopyFromObject(table);
        page->SetProperties(table->GetProperties());
        page->SetData(m_oldData);
        return true;
    }
    else
        return false;
}

// Override to set data into the table after editing.
bool wxRichTextEnhancedTablePropertiesPageFactory::Set(wxRichTextTablePropertiesDialog* dialog, wxRichTextTable* table)
{
    wxRichTextObjectPropertiesPage* page = wxDynamicCast(dialog->FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (page)
    {
        page->GetData().CopyToObject(table);
        return true;
    }
    else
        return false;
}

// Override to return any changes due to custom pages.
bool wxRichTextEnhancedTablePropertiesPageFactory::HasChanges(const wxRichTextTablePropertiesDialog* dialog, const wxRichTextTable* table) const
{
    wxRichTextObjectPropertiesPage* page = wxDynamicCast(dialog->FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    if (page)
    {
        return !(m_oldData == page->GetData());
    }
    else
        return false;
}

#endif

/**
 @class wxRichTextFontSizeComboBox

 A comboxbox control for editing point sizes in pt or px.
 */

IMPLEMENT_CLASS(wxRichTextFontSizeComboBox, wxComboBox)

BEGIN_EVENT_TABLE(wxRichTextFontSizeComboBox, wxComboBox)
END_EVENT_TABLE()

bool wxRichTextFontSizeComboBox::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, int style)
{
    wxComboBox::Create(parent, id, wxEmptyString, pos, size, wxArrayString(), style);

    PopulateStrings();

    return true;
}

void wxRichTextFontSizeComboBox::Init()
{
    m_unitsMode = FONT_SIZE_UNITS_PT;
    m_disableUpdates = false;
    m_lastEditedTime = 0;

    int maxPointSize = 30;
    int maxPixelSize = 200;
    int i;
    wxString str;
    for (i = 5; i <= maxPointSize; i++)
    {
        str.Printf(_T("%dpt"), i);
        m_ptStrings.Add(str);
    }
    for (i = 10; i <= maxPixelSize; i += 10)
    {
        str.Printf(_T("%dpx"), i);
        m_pxStrings.Add(str);
    }
}

/// Reacts to selection from the drop-down list
void wxRichTextFontSizeComboBox::DoSelection(wxRichTextEditorContainerWindow* richTextContainer)
{
    ApplyCurrentSize(richTextContainer);
}

/// Called when the text is changed in the value control
void wxRichTextFontSizeComboBox::DoTextUpdated(wxRichTextEditorContainerWindow* richTextContainer)
{
    m_lastEditedTime = wxGetLocalTime();
    // Actually, let's not do anything until we hit return,
    // or we'll see lots of inappropriate changes as we type.
    //ApplyCurrentSize(richTextContainer);
}

/// Called when the user presses Return
void wxRichTextFontSizeComboBox::DoReturn(wxRichTextEditorContainerWindow* richTextContainer)
{
    m_lastEditedTime = 0;
    ApplyCurrentSize(richTextContainer);
    richTextContainer->GetRichTextCtrl()->SetFocus();
}

/// Helper function that applies the current value to the content,
/// also setting the current units mode if necessary
void wxRichTextFontSizeComboBox::ApplyCurrentSize(wxRichTextEditorContainerWindow* richTextContainer)
{
    wxString strValue = GetValue();
    int value = -1;
    int units = FONT_SIZE_UNITS_UNKNOWN;
    if (Parse(strValue, value, units))
    {
        if (units != FONT_SIZE_UNITS_UNKNOWN && units != GetUnitsMode())
        {
            SetUnitsMode(units);
            PopulateStrings();
        }

        if (value > 0)
            ApplySize(richTextContainer, value);
    }
}

/// Implements UI update
void wxRichTextFontSizeComboBox::DoUpdateTextSize(wxRichTextEditorContainerWindow* richTextContainer, wxUpdateUIEvent& event)
{
    int waitAfterEditing = 3;
    if (m_lastEditedTime != 0 && (wxGetLocalTime() - m_lastEditedTime) < waitAfterEditing)
        return;

    event.Enable(richTextContainer->GetEditorEnabled() && richTextContainer->GetRichTextCtrl() != NULL);
    if (richTextContainer->GetRichTextCtrl())
    {
        wxRichTextRange range;
        if (richTextContainer->GetRichTextCtrl()->HasSelection())
        {
            range = richTextContainer->GetRichTextCtrl()->GetSelectionRange();

            wxRichTextAttr attr;
            if (richTextContainer->GetRichTextCtrl()->GetStyleForRange(range, attr))
            {
#ifdef wxHAVE_RICHTEXT2
                if (attr.GetFlags() & wxTEXT_ATTR_FONT_POINT_SIZE)
#else
                if (attr.GetFlags() & wxTEXT_ATTR_FONT_SIZE)
#endif
                {
                    if (GetUnitsMode() != FONT_SIZE_UNITS_PT)
                    {
                        SetUnitsMode(FONT_SIZE_UNITS_PT);
                        PopulateStrings();
                    }

                    int value = attr.GetFontSize()
#ifndef wxHAVE_RICHTEXT2
                        - richTextContainer->GetFontSizeIncrement()
#endif
                        ;
                    wxString str(wxString::Format(wxT("%dpt"), value));
                    if (str != GetValue())
                    {
                        m_disableUpdates = true;
                        SetValue(str);
                        m_disableUpdates = false;
                    }
                    return;
                }
#ifdef wxHAVE_RICHTEXT2
                else if (attr.GetFlags() & wxTEXT_ATTR_FONT_PIXEL_SIZE)
                {
                    if (GetUnitsMode() != FONT_SIZE_UNITS_PX)
                    {
                        SetUnitsMode(FONT_SIZE_UNITS_PX);
                        PopulateStrings();
                    }

                    int value = attr.GetFontSize();
                    wxString str(wxString::Format(wxT("%dpx"), value));
                    if (str != GetValue())
                    {
                        m_disableUpdates = true;
                        SetValue(str);
                        m_disableUpdates = false;
                    }
                    return;
                }
#endif
            }
            if (FindFocus() != this)
            {
                m_disableUpdates = true;
                SetValue(wxEmptyString);
                m_disableUpdates = false;
            }
        }
        else
        {
            // If no selection, then we need to combine current style with default style
            // to see what the effect would be if we started typing.

            wxRichTextAttr attr;
            long pos = richTextContainer->GetRichTextCtrl()->GetAdjustedCaretPosition(richTextContainer->GetRichTextCtrl()->GetCaretPosition());
            
            if (richTextContainer->GetRichTextCtrl()->GetStyle(pos, attr))
            {
                if (richTextContainer->GetRichTextCtrl()->IsDefaultStyleShowing())
                    wxRichTextApplyStyle(attr, richTextContainer->GetRichTextCtrl()->GetDefaultStyleEx());
#ifdef wxHAVE_RICHTEXT2
                if (attr.GetFlags() & wxTEXT_ATTR_FONT_POINT_SIZE)
#else
                if (attr.GetFlags() & wxTEXT_ATTR_FONT_SIZE)
#endif
                {
                    if (GetUnitsMode() != FONT_SIZE_UNITS_PT)
                    {
                        SetUnitsMode(FONT_SIZE_UNITS_PT);
                        PopulateStrings();
                    }

                    int value = attr.GetFontSize();
#ifndef wxHAVE_RICHTEXT2
                    value = value - richTextContainer->GetFontSizeIncrement();
#endif
                    wxString str(wxString::Format(wxT("%dpt"), value));
                    if (str != GetValue())
                    {
                        m_disableUpdates = true;
                        SetValue(str);
                        m_disableUpdates = false;
                    }
                    return;
                }
#ifdef wxHAVE_RICHTEXT2
                else if (attr.GetFlags() & wxTEXT_ATTR_FONT_PIXEL_SIZE)
                {
                    if (GetUnitsMode() != FONT_SIZE_UNITS_PX)
                    {
                        SetUnitsMode(FONT_SIZE_UNITS_PX);
                        PopulateStrings();
                    }

                    int value = attr.GetFontSize();
                    wxString str(wxString::Format(wxT("%dpx"), value));
                    if (str != GetValue())
                    {
                        m_disableUpdates = true;
                        SetValue(str);
                        m_disableUpdates = false;
                    }
                    return;
                }
#endif
            }
            if (FindFocus() != this)
            {
                m_disableUpdates = true;
                SetValue(wxEmptyString);
                m_disableUpdates = false;
            }
        }
    }
}

/// Parses the value entered by the user
bool wxRichTextFontSizeComboBox::Parse(const wxString& str, int& value, int& units)
{
    units = FONT_SIZE_UNITS_UNKNOWN;
    if (str.IsEmpty())
        return false;

    value = wxAtoi(str);

    if (str.Lower().Find(wxT("pt")) != wxNOT_FOUND)
        units = FONT_SIZE_UNITS_PT;
    else if (str.Lower().Find(wxT("px")) != wxNOT_FOUND)
        units = FONT_SIZE_UNITS_PX;

    return true;
}

/// Applies the size to the text
void wxRichTextFontSizeComboBox::ApplySize(wxRichTextEditorContainerWindow* richTextContainer, int value)
{
    if (!richTextContainer->GetRichTextCtrl() || !richTextContainer->GetEditorEnabled())
        return;
    if (GetUnitsMode() == FONT_SIZE_UNITS_UNKNOWN)
        return;

    if (value != -1)
    {
        wxRichTextAttr attr;
        
        if (GetUnitsMode() == FONT_SIZE_UNITS_PT)
        {
            attr.SetFontSize(value
#ifndef wxHAVE_RICHTEXT2
                + richTextContainer->GetFontSizeIncrement()
#endif
                );
        }
#ifdef wxHAVE_RICHTEXT2
        else if (GetUnitsMode() == FONT_SIZE_UNITS_PX)
        {
            attr.SetFontPixelSize(value);
        }
#endif
        
        if (RichTextUtilities::HasAnySelection(richTextContainer->GetRichTextCtrl()))
            richTextContainer->ApplyStyleToSelection(attr);
        else
            richTextContainer->SetAndShowDefaultStyle(attr);
        //richTextContainer->GetRichTextCtrl()->SetFocus();
    }
}

/// Populates the drop-down menu with strings appropriate to
/// the current units mode
void wxRichTextFontSizeComboBox::PopulateStrings()
{
    wxString value = GetValue();
    m_disableUpdates = true;
    Clear();
    //Freeze();
    if (GetUnitsMode() == FONT_SIZE_UNITS_PT)
    {
        Append(m_ptStrings);
    }
    else if (GetUnitsMode() == FONT_SIZE_UNITS_PX)
    {
        Append(m_pxStrings);
    }
    //Thaw();
    SetValue(value);
    m_disableUpdates = false;
}

/*!
 * wxRichTextStyleListBoxEnh: a listbox to display styles.
 */

IMPLEMENT_CLASS(wxRichTextStyleListBoxEnh, wxHtmlListBox)

BEGIN_EVENT_TABLE(wxRichTextStyleListBoxEnh, wxHtmlListBox)
    EVT_LEFT_DCLICK(wxRichTextStyleListBoxEnh::OnLeftDoubleClick)
    EVT_IDLE(wxRichTextStyleListBoxEnh::OnIdle)
    EVT_CHAR(wxRichTextStyleListBoxEnh::OnChar)
    EVT_LEFT_DOWN(wxRichTextStyleListBoxEnh::OnLeftDown)
END_EVENT_TABLE()

wxRichTextStyleListBoxEnh::wxRichTextStyleListBoxEnh(wxWindow* parent, wxWindowID id, const wxPoint& pos,
    const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

void wxRichTextStyleListBoxEnh::Init()
{
    m_selectedFgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);
    m_styleSheet = NULL;
    m_richTextCtrl = NULL;
    m_applyOnSelection = false;
    m_styleType = wxRICHTEXT_STYLE_PARAGRAPH;
    m_autoSetSelection = true;
}

bool wxRichTextStyleListBoxEnh::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style)
{
    wxHtmlListBox::Create(parent, id, pos, size, style);

    wxColour newBg;
    if (UIUtilities::UsingDarkTheme())
        newBg = wxColour(40, 40, 40);
    else
        newBg = wxColour(230, 230, 230);
    SetSelectionBackground(newBg);

    return true;
}

wxRichTextStyleListBoxEnh::~wxRichTextStyleListBoxEnh()
{
}

wxColour wxRichTextStyleListBoxEnh::GetSelectedTextBgColour(const wxColour& bg) const
{
    return GetSelectionBackground();
}

wxColour wxRichTextStyleListBoxEnh::GetSelectedTextColour(const wxColour& fg) const
{
    return m_selectedFgColour;
}

void wxRichTextStyleListBoxEnh::SetStyleType(wxRichTextStyleType styleType)
{
    m_styleType = styleType;

    // UpdateStyles might be overridden
    wxRichTextStyleListCtrlEnh* ctrl = wxDynamicCast(GetParent(), wxRichTextStyleListCtrlEnh);
    if (ctrl)
        ctrl->UpdateStyles();
    else
        UpdateStyles();
}

/// Returns the HTML for this item
wxString wxRichTextStyleListBoxEnh::OnGetItem(size_t n) const
{
    if (!GetStyleSheet())
        return wxEmptyString;

    wxRichTextStyleDefinition* def = GetStyle(n);
    if (def)
        return CreateHTML(def);

    return wxEmptyString;
}

void wxRichTextStyleListBoxEnh::OnLeftDoubleClick(wxMouseEvent& event)
{
    wxVListBox::OnLeftDown(event);

    m_lastMouseEvent = event;

    wxRichTextStyleListCtrlEnh* parent = wxDynamicCast(GetParent(), wxRichTextStyleListCtrlEnh);
    bool isReadOnly = false;
    if (parent && parent->IsReadOnly())
        isReadOnly = true;

    if (!isReadOnly)
    {
#if wxCHECK_VERSION(2,9,0)
        int item = VirtualHitTest(event.GetPosition().y);
#else
        int item = HitTest(event.GetPosition());
#endif
        if (item != wxNOT_FOUND && !GetApplyOnSelection())
            ApplyStyle(item);
    }
}

// Functions for dealing with clashing names for different kinds of style.
// Returns "P", "C", "L" or "B" (paragraph, character, list or box) for
// style name | type.

// Separator for storing type info
wxChar wxRichTextStyleListBoxEnh::GetTypeSeparator()
{
    return (wxChar) 8;
}

static wxString wxGetRichTextStyleType(const wxString& style)
{
    return DataUtilities::AfterLastIfPresent(style, wxRichTextStyleListBoxEnh::GetTypeSeparator());
}

static wxString wxGetRichTextStyle(const wxString& style)
{
    // Cope with e.g. F|My Style|P
    return DataUtilities::AfterFirstIfPresent(DataUtilities::BeforeLastIfPresent(style, wxRichTextStyleListBoxEnh::GetTypeSeparator()), wxRichTextStyleListBoxEnh::GetTypeSeparator());
}

// Get style string type: "C", "P", "L", "B"
wxString wxRichTextStyleListBoxEnh::GetStyleString(size_t i) const
{
    if (!GetStyleSheet())
        return wxEmptyString;

    if (i >= m_styleNames.GetCount())
        return wxEmptyString;

    return wxGetRichTextStyleType(m_styleNames[i]);
}

// Get style for index
wxRichTextStyleDefinition* wxRichTextStyleListBoxEnh::GetStyle(size_t i) const
{
    if (!GetStyleSheet())
        return NULL;

    if (i >= m_styleNames.GetCount())
        return NULL;

    wxString styleType = wxGetRichTextStyleType(m_styleNames[i]);
    wxString style = wxGetRichTextStyle(m_styleNames[i]);
    if (styleType == wxT("P"))
        return GetStyleSheet()->FindParagraphStyle(style);
    else if (styleType == wxT("C"))
        return GetStyleSheet()->FindCharacterStyle(style);
    else if (styleType == wxT("L"))
        return GetStyleSheet()->FindListStyle(style);
#ifdef wxHAVE_RICHTEXT2
    else if (styleType == wxT("B"))
        return GetStyleSheet()->FindBoxStyle(style);
#endif
    else
        return GetStyleSheet()->FindStyle(style);
}

// Get actual RTC style for index
wxRichTextStyleDefinition* wxRichTextStyleListBoxEnh::GetActualStyle(size_t i) const
{
    wxRichTextStyleDefinition* def = GetStyle(i);
    if (def && GetRichTextCtrl() && GetRichTextCtrl()->GetStyleSheet())
    {
        return GetActualStyle(def);
    }
    return def;
}

// Get actual RTC style for definition in the document style sheet
wxRichTextStyleDefinition* wxRichTextStyleListBoxEnh::GetActualStyle(wxRichTextStyleDefinition* def) const
{
    if (def && GetRichTextCtrl() && GetRichTextCtrl()->GetStyleSheet())
    {
        if (def->IsKindOf(CLASSINFO(wxRichTextListStyleDefinition)))
            return GetRichTextCtrl()->GetStyleSheet()->FindListStyle(def->GetName());
        else if (def->IsKindOf(CLASSINFO(wxRichTextParagraphStyleDefinition)))
            return GetRichTextCtrl()->GetStyleSheet()->FindParagraphStyle(def->GetName());
        else if (def->IsKindOf(CLASSINFO(wxRichTextCharacterStyleDefinition)))
            return GetRichTextCtrl()->GetStyleSheet()->FindCharacterStyle(def->GetName());
#ifdef wxHAVE_RICHTEXT2
        else if (def->IsKindOf(CLASSINFO(wxRichTextBoxStyleDefinition)))
            return GetRichTextCtrl()->GetStyleSheet()->FindBoxStyle(def->GetName());
#endif
    }
    return def;
}

// Apply the style, by index in the palette
void wxRichTextStyleListBoxEnh::ApplyStyle(int item)
{
    if ( item != wxNOT_FOUND )
    {
        wxRichTextStyleDefinition* def = GetActualStyle(item);
        if (def)
            ApplyStyle(def);
    }
}

// Apply the style by definition
void wxRichTextStyleListBoxEnh::ApplyStyle(wxRichTextStyleDefinition* def)
{
    if (def && GetRichTextCtrl())
    {
#ifdef wxHAVE_RICHTEXT2
        wxRichTextBoxStyleDefinition* boxDef = wxDynamicCast(def, wxRichTextBoxStyleDefinition);
        if (boxDef)
        {
            bool cmdDown = m_lastMouseEvent.CmdDown();
            RichTextUtilities::IntelligentlyApplyTextBoxStyle(GetRichTextCtrl(), boxDef, cmdDown);
        }
        else
#endif
        {
            // Find actual (possibly scaled) definition
            GetRichTextCtrl()->Freeze();
            GetRichTextCtrl()->ApplyStyle(def);
            GetRichTextCtrl()->Thaw();
            GetRichTextCtrl()->SetFocus();
        }
    }
}

// Apply the style by original definition in the style sheet.
// We have to find the corresponding style in the RTC and apply that,
// since the RTC style may have been manipulated, e.g. point size scaled.
void wxRichTextStyleListBoxEnh::ApplyStyleFromOriginalStyleSheet(wxRichTextStyleDefinition* def)
{
    wxRichTextStyleDefinition* def2 = GetActualStyle(def);
    if (def2)
        ApplyStyle(def2);
}

void wxRichTextStyleListBoxEnh::OnChar(wxKeyEvent& event)
{
    if (event.GetKeyCode() == WXK_RETURN)
    {
        if (GetSelection() != wxNOT_FOUND)
            ApplyStyle(GetSelection());
    }
    else if (isascii(event.GetKeyCode()) && event.GetKeyCode() != wxT('\t'))
    {
        wxRichTextStyleListCtrlEnh* panel = wxDynamicCast(GetParent(), wxRichTextStyleListCtrlEnh);
        if (panel)
        {
            wxString str;
            str += event.GetKeyCode();

            panel->GetSearchCtrl()->SetFocus();
            panel->GetSearchCtrl()->SetValue(str);
            panel->GetSearchCtrl()->SetSelection(-1, -1);
            panel->GetSearchCtrl()->SetInsertionPointEnd();
        }
    }
    else
        event.Skip();
}

// Auto-select from style under caret in idle time
void wxRichTextStyleListBoxEnh::OnIdle(wxIdleEvent& event)
{
#if 0
    if (CanAutoSetSelection() && GetRichTextCtrl() && IsShownOnScreen() && wxWindow::FindFocus() != this)
    {
        wxString styleName = GetStyleToShowInIdleTime(GetRichTextCtrl(), GetStyleType());

        int sel = GetSelection();
        if (!styleName.IsEmpty())
        {
            // Don't do the selection if it's already set
            if (sel == GetIndexForStyle(styleName))
                return;

            SetStyleSelection(styleName);
        }
        else if (sel != -1)
            SetSelection(-1);
    }
    event.Skip();
#endif
}

// Draw the outline in a less aggressive colour
void wxRichTextStyleListBoxEnh::OnDrawBackground(wxDC& dc, const wxRect& rect, size_t n) const
{
    // we need to render selected and current items differently
    const bool isSelected = IsSelected(n),
               isCurrent = IsCurrent(n);
    if ( isSelected || isCurrent )
    {
        if ( isSelected )
        {
            dc.SetBrush(wxBrush(GetSelectionBackground(), wxBRUSHSTYLE_SOLID));
        }
        else // !selected
        {
            dc.SetBrush(*wxTRANSPARENT_BRUSH);
        }

        wxPen darkPen(wxColour(200, 200, 200));

        dc.SetPen(*(isCurrent ? & darkPen : wxTRANSPARENT_PEN));

        dc.DrawRectangle(rect);
    }
    //else: do nothing for the normal items
}

/// Updates the list
void wxRichTextStyleListBoxEnh::UpdateStyles()
{
    if (GetStyleSheet())
    {
        int oldSel = GetSelection();

        SetSelection(wxNOT_FOUND);

        m_styleNames.Clear();

        size_t i;
        if (GetStyleType() == wxRICHTEXT_STYLE_ALL || GetStyleType() == wxRICHTEXT_STYLE_PARAGRAPH)
        {
            for (i = 0; i < GetStyleSheet()->GetParagraphStyleCount(); i++)
                m_styleNames.Add(GetStyleSheet()->GetParagraphStyle(i)->GetName() + wxRichTextStyleListBoxEnh::GetTypeSeparator() + wxT("P"));
        }
        if (GetStyleType() == wxRICHTEXT_STYLE_ALL || GetStyleType() == wxRICHTEXT_STYLE_CHARACTER)
        {
            for (i = 0; i < GetStyleSheet()->GetCharacterStyleCount(); i++)
                m_styleNames.Add(GetStyleSheet()->GetCharacterStyle(i)->GetName() + wxRichTextStyleListBoxEnh::GetTypeSeparator() + wxT("C"));
        }
        if (GetStyleType() == wxRICHTEXT_STYLE_ALL || GetStyleType() == wxRICHTEXT_STYLE_LIST)
        {
            for (i = 0; i < GetStyleSheet()->GetListStyleCount(); i++)
                m_styleNames.Add(GetStyleSheet()->GetListStyle(i)->GetName() + wxRichTextStyleListBoxEnh::GetTypeSeparator() + wxT("L"));
        }
#ifdef wxHAVE_RICHTEXT2
        if (GetStyleType() == wxRICHTEXT_STYLE_ALL || GetStyleType() == wxRICHTEXT_STYLE_BOX)
        {
            for (i = 0; i < GetStyleSheet()->GetBoxStyleCount(); i++)
                m_styleNames.Add(GetStyleSheet()->GetBoxStyle(i)->GetName() + wxRichTextStyleListBoxEnh::GetTypeSeparator() + wxT("B"));
        }
#endif

        m_styleNames.Sort();
        SetItemCount(m_styleNames.GetCount());

        Refresh();

        int newSel = -1;
        if (oldSel >= 0 && oldSel < (int) GetItemCount())
            newSel = oldSel;
        else if (GetItemCount() > 0)
            newSel = 0;

        if (newSel >= 0)
        {
            SetSelection(newSel);
            SendSelectedEvent();
        }
    }
    else
    {
        m_styleNames.Clear();
        SetSelection(wxNOT_FOUND);
        SetItemCount(0);
        Refresh();
    }
}

// Get index for style name
int wxRichTextStyleListBoxEnh::GetIndexForStyle(const wxString& name) const
{
    wxString s(name);
    if (GetStyleType() == wxRICHTEXT_STYLE_PARAGRAPH)
        s << wxRichTextStyleListBoxEnh::GetTypeSeparator() << wxT("P");
    else if (GetStyleType() == wxRICHTEXT_STYLE_CHARACTER)
        s << wxRichTextStyleListBoxEnh::GetTypeSeparator() << wxT("C");
    else if (GetStyleType() == wxRICHTEXT_STYLE_LIST)
        s << wxRichTextStyleListBoxEnh::GetTypeSeparator() << wxT("L");
    else if (GetStyleType() == wxRICHTEXT_STYLE_BOX)
        s << wxRichTextStyleListBoxEnh::GetTypeSeparator() << wxT("B");
    else
    {
        if (m_styleNames.Index(s + wxRichTextStyleListBoxEnh::GetTypeSeparator() + wxT("P")) != wxNOT_FOUND)
            s << wxRichTextStyleListBoxEnh::GetTypeSeparator() << wxT("P");
        else if (m_styleNames.Index(s + wxRichTextStyleListBoxEnh::GetTypeSeparator() + wxT("C")) != wxNOT_FOUND)
            s << wxRichTextStyleListBoxEnh::GetTypeSeparator() << wxT("C");
        else if (m_styleNames.Index(s + wxRichTextStyleListBoxEnh::GetTypeSeparator() + wxT("L")) != wxNOT_FOUND)
            s << wxRichTextStyleListBoxEnh::GetTypeSeparator() << wxT("L");
        else if (m_styleNames.Index(s + wxRichTextStyleListBoxEnh::GetTypeSeparator() + wxT("B")) != wxNOT_FOUND)
            s << wxRichTextStyleListBoxEnh::GetTypeSeparator() << wxT("B");
    }
    return m_styleNames.Index(s);
}

/// Set selection for string
int wxRichTextStyleListBoxEnh::SetStyleSelection(const wxString& name)
{
    int i = GetIndexForStyle(name);
    if (i > -1)
    {
        SetSelection(i);
        if (!IsVisible(i))
#if wxCHECK_VERSION(2,9,0)
            ScrollToRow(i);
#else
            ScrollToLine(i);
#endif
    }
    return i;
}

/// Creates a suitable HTML fragment for a definition
wxString wxRichTextStyleListBoxEnh::CreateHTML(wxRichTextStyleDefinition* def) const
{
    wxString str;

    bool isCentred = false;
    // JACS
    bool isRightAligned = false;

#ifdef wxHAVE_RICHTEXT2
    wxRichTextStyleSheetDefaults styleSheetDefaults(GetStyleSheet());
    wxRichTextAttr defaultAttr = styleSheetDefaults.GetDefaultAttributes();
#else
    wxRichTextAttr defaultAttr;
#endif

    wxRichTextAttr attr(defaultAttr);
    attr.Apply(def->GetStyleMergedWithBase(GetStyleSheet()));

    if (attr.HasAlignment() && attr.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
        isCentred = true;

    bool usingDarkTheme = UIUtilities::UsingDarkTheme();

    str << wxT("<html><head></head>");
    str << wxT("<body");

    if (attr.GetBackgroundColour().Ok() && !usingDarkTheme)
        str << wxT(" bgcolor=\"") << attr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");
    str << wxT(">");

    if (isCentred)
        str << wxT("<center>");

    str << wxT("<table");
    if (attr.GetBackgroundColour().Ok() && !usingDarkTheme)
        str << wxT(" bgcolor=\"") << attr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");

    str << wxT("><tr>");

    if (attr.GetLeftIndent() > 0)
    {
        wxClientDC dc((wxWindow*) this);

        str << wxT("<td width=") << wxMin(50, (ConvertTenthsMMToPixels(dc, attr.GetLeftIndent())/2)) << wxT("></td>");
    }

    if (isCentred)
        str << wxT("<td nowrap align=\"center\">");
    else if (isRightAligned)
        str << wxT("<td nowrap align=\"right\">");
    else
        str << wxT("<td nowrap>");

#ifdef __WXMSW__
    int size = 2;
#else
    int size = 3;
#endif

    // Guess a standard font size
    int stdFontSize = 0;
#ifdef wxHAVE_RICHTEXT2
    if (defaultAttr.HasFontPointSize())
#else
    if (defaultAttr.HasFontSize())
#endif
    {
        stdFontSize = defaultAttr.GetFontSize();
    }

    size_t i;
    if (stdFontSize == 0)
    {
        // First see if we have a default/normal style to base the size on
        wxString normalTranslated(_("normal"));
        wxString defaultTranslated(_("default"));
        wxString standardTranslated(_("standard"));
        for (i = 0; i < GetStyleSheet()->GetParagraphStyleCount(); i++)
        {
            wxRichTextStyleDefinition* d = GetStyleSheet()->GetParagraphStyle(i);
            wxString name = d->GetName().Lower();
            if (name.Find(wxT("normal")) != wxNOT_FOUND || name.Find(normalTranslated) != wxNOT_FOUND ||
                name.Find(wxT("standard")) != wxNOT_FOUND || name.Find(standardTranslated) != wxNOT_FOUND ||
                name.Find(wxT("default")) != wxNOT_FOUND || name.Find(defaultTranslated) != wxNOT_FOUND
                )
            {
                wxRichTextAttr attr2(d->GetStyleMergedWithBase(GetStyleSheet()));
#ifdef wxHAVE_RICHTEXT2
                if (attr2.HasFontPointSize())
#else
                if (attr2.HasFontSize())
#endif
                {
                    stdFontSize = attr2.GetFontSize();
                    break;
                }
            }
        }
    }

    if (stdFontSize == 0)
    {
        // Look at sizes up to 20 points, and see which is the most common
        wxArrayInt sizes;
        size_t maxSize = 20;
        for (i = 0; i <= maxSize; i++)
            sizes.Add(0);
        for (i = 0; i < m_styleNames.GetCount(); i++)
        {
            wxRichTextStyleDefinition* d = GetStyle(i);
            if (d)
            {
                wxRichTextAttr attr2(d->GetStyleMergedWithBase(GetStyleSheet()));
#ifdef wxHAVE_RICHTEXT2
                if (attr2.HasFontPointSize())
#else
                if (attr2.HasFontSize())
#endif
                {
                    if (attr2.GetFontSize() <= (int) maxSize)
                        sizes[attr2.GetFontSize()] ++;
                }
            }
        }
        int mostCommonSize = 0;
        for (i = 0; i <= maxSize; i++)
        {
            if (sizes[i] > mostCommonSize)
                mostCommonSize = i;
        }
        if (mostCommonSize > 0)
            stdFontSize = mostCommonSize;
    }

    if (stdFontSize == 0)
        stdFontSize = 12;

#ifdef wxHAVE_RICHTEXT2
    int thisFontSize = attr.HasFontPointSize() ? attr.GetFontSize() : stdFontSize;
#else
    int thisFontSize = attr.HasFontSize() ? attr.GetFontSize() : stdFontSize;
#endif

    if (thisFontSize < stdFontSize)
        size --;
    else if (thisFontSize > stdFontSize)
        size ++;

    str += wxT("<font");

    // For UI text size customisation
    size += wxHtmlListBoxEx::GetFontSizeIncrement();

    str << wxT(" size=") << size;

    if (attr.HasFontFaceName() && !attr.GetFontFaceName().IsEmpty())
        str << wxT(" face=\"") << attr.GetFontFaceName() << wxT("\"");

    if (usingDarkTheme)
    {
        // For some reason, the text colour doesn't default to the correct colour, so set it here.
        str << wxT(" color=\"") << UIUtilities::GetHtmlSystemTextColour() << wxT("\"");
    }
    else
    {
        wxColour bgColour, textColour;
        if (attr.HasBackgroundColour() && attr.GetBackgroundColour().Ok())
            bgColour = attr.GetBackgroundColour();
        else
            bgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);

        if (attr.HasTextColour() && attr.GetTextColour().IsOk())
            textColour = attr.GetTextColour();
        else
            textColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);

        if (bgColour == textColour)
        {
            if (textColour == *wxBLACK)
                textColour = *wxWHITE;
            else
                textColour = *wxBLACK;
        }

        str << wxT(" color=\"") << textColour.GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");

#if 0
        if (attr.HasTextColour() && attr.GetTextColour().IsOk() && attr.GetTextColour() != attr.GetBackgroundColour() && !(!attr.HasBackgroundColour() && attr.GetTextColour() == *wxWHITE))
            str << wxT(" color=\"") << attr.GetTextColour().GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");
        else
            str << wxT(" color=\"") << UIUtilities::GetHtmlSystemTextColour() << wxT("\"");
#endif
#if 0
        // Face doesn't respond to this, so is done with a table above
        if (attr.HasBackgroundColour() && attr.GetBackgroundColour().Ok())
            str << wxT(" bgcolor=\"") << attr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");
#endif
    }

    str << wxT(">");

    bool hasBold = false;
    bool hasItalic = false;
    bool hasUnderline = false;

    if (attr.GetFontWeight() == wxFONTWEIGHT_BOLD)
        hasBold = true;
    if (attr.HasFontItalic() && attr.GetFontStyle() == wxFONTSTYLE_ITALIC)
        hasItalic = true;
    if (attr.HasFontUnderlined() && attr.GetFontUnderlined())
        hasUnderline = true;

    if (hasBold)
        str << wxT("<b>");
    if (hasItalic)
        str << wxT("<i>");
    if (hasUnderline)
        str << wxT("<u>");

    // JACS
    wxString name(def->GetName());
    if (attr.HasTextEffects() && (attr.GetTextEffects() & (wxTEXT_ATTR_EFFECT_CAPITALS|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS)))
        name = name.Upper();

    // JACS
    name = AddExtraToName(name, def);

    str += DataUtilities::TextToHTML(name);

    if (hasUnderline)
        str << wxT("</u>");
    if (hasItalic)
        str << wxT("</i>");
    if (hasBold)
        str << wxT("</b>");

    if (isCentred)
        str << wxT("</centre>");

    str << wxT("</font>");

    str << wxT("</td></tr></table>");

    if (isCentred)
        str << wxT("</center>");

    str << wxT("</body></html>");
    return str;
}

// Adds extra information to style name if necessary
wxString wxRichTextStyleListBoxEnh::AddExtraToName(const wxString& name, wxRichTextStyleDefinition* def) const
{
    wxRichTextStyleListCtrlEnh* listCtrl = wxDynamicCast(GetParent(), wxRichTextStyleListCtrlEnh);
    if (listCtrl)
        return listCtrl->AddExtraToName(name, def);
    else
        return name;
}

// Convert units in tends of a millimetre to device units
int wxRichTextStyleListBoxEnh::ConvertTenthsMMToPixels(wxDC& dc, int units) const
{
    int ppi = dc.GetPPI().x;

    // There are ppi pixels in 254.1 "1/10 mm"

    double pixels = ((double) units * (double)ppi) / 254.1;

    return (int) pixels;
}

void wxRichTextStyleListBoxEnh::OnLeftDown(wxMouseEvent& event)
{
    wxVListBox::OnLeftDown(event);
#if wxCHECK_VERSION(2,9,0)
    int item = VirtualHitTest(event.GetPosition().y);
#else
    int item = HitTest(event.GetPosition());
#endif
    if (item != wxNOT_FOUND && GetApplyOnSelection())
        ApplyStyle(item);
}

/// Helper for listbox and combo control
wxString wxRichTextStyleListBoxEnh::GetStyleToShowInIdleTime(wxRichTextCtrl* ctrl, wxRichTextStyleType styleType)
{
    int adjustedCaretPos = ctrl->GetAdjustedCaretPosition(ctrl->GetCaretPosition());

    wxString styleName;

    wxRichTextAttr attr;
    RichTextUtilities::GetStyleIncludingBox(ctrl, adjustedCaretPos, attr);

    // Take into account current default style just chosen by user
    if (ctrl->IsDefaultStyleShowing())
    {
        wxRichTextApplyStyle(attr, ctrl->GetDefaultStyleEx());

        if ((styleType == wxRICHTEXT_STYLE_ALL || styleType == wxRICHTEXT_STYLE_CHARACTER) &&
                          !attr.GetCharacterStyleName().IsEmpty())
            styleName = attr.GetCharacterStyleName();
        else if ((styleType == wxRICHTEXT_STYLE_ALL || styleType == wxRICHTEXT_STYLE_PARAGRAPH) &&
                          !attr.GetParagraphStyleName().IsEmpty())
            styleName = attr.GetParagraphStyleName();
        else if ((styleType == wxRICHTEXT_STYLE_ALL || styleType == wxRICHTEXT_STYLE_LIST) &&
                          !attr.GetListStyleName().IsEmpty())
            styleName = attr.GetListStyleName();
        // TODO: when we have a concept of focused object (text box), we'll
        // use the paragraph style name of the focused object as the frame style name.
#ifdef wxHAVE_RICHTEXT2
        else if ((styleType == wxRICHTEXT_STYLE_ALL || styleType == wxRICHTEXT_STYLE_BOX) &&
                          !attr.GetTextBoxAttr().GetBoxStyleName().IsEmpty())
            styleName = attr.GetTextBoxAttr().GetBoxStyleName();
#endif
    }
    else if ((styleType == wxRICHTEXT_STYLE_ALL || styleType == wxRICHTEXT_STYLE_CHARACTER) &&
             !attr.GetCharacterStyleName().IsEmpty())
    {
        styleName = attr.GetCharacterStyleName();
    }
    else if ((styleType == wxRICHTEXT_STYLE_ALL || styleType == wxRICHTEXT_STYLE_PARAGRAPH) &&
             !attr.GetParagraphStyleName().IsEmpty())
    {
        styleName = attr.GetParagraphStyleName();
    }
    else if ((styleType == wxRICHTEXT_STYLE_ALL || styleType == wxRICHTEXT_STYLE_LIST) &&
             !attr.GetListStyleName().IsEmpty())
    {
        styleName = attr.GetListStyleName();
    }
#ifdef wxHAVE_RICHTEXT2
    else if ((styleType == wxRICHTEXT_STYLE_ALL || styleType == wxRICHTEXT_STYLE_BOX) &&
             !attr.GetTextBoxAttr().GetBoxStyleName().IsEmpty())
    {
        styleName = attr.GetTextBoxAttr().GetBoxStyleName();
    }
#endif

    return styleName;
}

/*!
 * wxRichTextStyleListCtrlEnh class: manages a listbox and a choice control to
 * switch shown style types
 */

IMPLEMENT_CLASS(wxRichTextStyleListCtrlEnh, wxPanel)

BEGIN_EVENT_TABLE(wxRichTextStyleListCtrlEnh, wxPanel)
    EVT_CHOICE(wxID_ANY, wxRichTextStyleListCtrlEnh::OnChooseType)
    EVT_SIZE(wxRichTextStyleListCtrlEnh::OnSize)
    EVT_CONTEXT_MENU(wxRichTextStyleListCtrlEnh::OnContextMenu)
    EVT_IDLE(wxRichTextStyleListCtrlEnh::OnIdle)

    EVT_TEXT(wxRICHTEXT_STYLE_CTRL_SEARCH, wxRichTextStyleListCtrlEnh::OnSearchTextUpdated)
    EVT_TEXT_ENTER(wxRICHTEXT_STYLE_CTRL_SEARCH, wxRichTextStyleListCtrlEnh::OnSearchEnter)
    EVT_BUTTON(wxRICHTEXT_STYLE_CTRL_PREVIOUS_RESULT, wxRichTextStyleListCtrlEnh::OnPreviousClick)
    EVT_UPDATE_UI(wxRICHTEXT_STYLE_CTRL_PREVIOUS_RESULT, wxRichTextStyleListCtrlEnh::OnSearchPreviousUpdate)
    EVT_BUTTON(wxRICHTEXT_STYLE_CTRL_NEXT_RESULT, wxRichTextStyleListCtrlEnh::OnSearchNextClick )
    EVT_UPDATE_UI(wxRICHTEXT_STYLE_CTRL_NEXT_RESULT, wxRichTextStyleListCtrlEnh::OnSearchNextUpdate )

END_EVENT_TABLE()

// Member initialisation
void wxRichTextStyleListCtrlEnh::Init()
{
    m_showBitmapMenuButton = false;
    m_menuLabelText = _("More");
    m_sizeAtLastDescription = wxSize(0,0);

    m_styleListBox = NULL;
    m_styleDescriptionWindow = NULL;
    m_styleChoice = NULL;
    m_dontUpdate = false;
    m_menuButton = NULL;

    m_searchCtrl = NULL;
    m_nextCtrl = NULL;
    m_previousCtrl = NULL;

    m_disableStyleSelection = false;
}

static wxBitmap wxArtBitmap(const wxString& name, wxWindow* win)
{
    if (HiDPI::GetHQArtwork())
    {
        return wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), win);
    }
    else
    {
        return wxBitmapPack(name, wxBitmapPackItem::Type_Art, wxSize(9,10)).GetBitmap(wxSize(9,10), win);
    }
}

#define ART_BITMAP(name) wxArtBitmap(name, this)

bool wxRichTextStyleListCtrlEnh::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style)
{
    if ((style & wxBORDER_MASK) == wxBORDER_DEFAULT)
    {
        style |= UIUtilities::GetControlBorderStyle();
#if 0
#if defined(__WXMSW__) && !wxCHECK_VERSION(2,9,0)
        style |= GetThemedBorderStyle();
#else
        style |= wxBORDER_SUNKEN;
#endif
#endif
    }

    wxPanel::Create(parent, id, pos, size, style);

    SetHelpText(_("Shows the available styles."));

    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
    if (size != wxDefaultSize)
        SetInitialSize(size);

    bool showSelector = ((style & wxRICHTEXTSTYLELIST_HIDE_TYPE_SELECTOR) == 0);
    bool showMenuButton = ((style & wxRICHTEXTSTYLELIST_SHOW_MENU_BUTTON) != 0);

    wxBorder listBoxStyle;
    if (showSelector)
    {
        listBoxStyle = UIUtilities::GetControlBorderStyle();
#if 0
#if defined(__WXMSW__) && !wxCHECK_VERSION(2,9,0)
        listBoxStyle = GetThemedBorderStyle();
#else
        listBoxStyle = wxBORDER_SUNKEN;
#endif
#endif
    }
    else
        listBoxStyle = wxBORDER_NONE;

    m_styleListBox = new wxRichTextStyleListBoxEnh(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, listBoxStyle);

    wxSize descriptionSize = wxDefaultSize;
    int descriptionProportion = 1;
    int stylesProportion = 3;

#if wxUSE_RICHTEXT_DYNAMIC_DESCRIPTION_SIZE
    descriptionProportion = 0;
    stylesProportion = 1;
    descriptionSize = wxSize(20, 150);
#endif

    {
        long descriptionStyle = UIUtilities::GetControlBorderStyle();

        m_styleDescriptionWindow = new wxRichTextStyleDescriptionWindow(this, wxID_ANY, wxDefaultPosition, descriptionSize, descriptionStyle);
        m_styleDescriptionWindow->Show(false);

#ifdef __WXMAC__
        m_styleDescriptionWindow->SetFontSize(1);
#else
        m_styleDescriptionWindow->SetFontSize(0);
#endif
    }

    wxBoxSizer* boxSizer = new wxBoxSizer(wxVERTICAL);

#if !wxUSE_RICHTEXT_DYNAMIC_DESCRIPTION_SIZE
    // Above the style list to be nearer the eye
    boxSizer->Add(m_styleDescriptionWindow, descriptionProportion, wxTOP|wxRIGHT|wxLEFT|wxEXPAND, wxDLG_UNIT(this, wxSize(3, -1)).x);
#endif

    int styleListBorders = wxALL;
    if (showSelector)
        styleListBorders = wxLEFT|wxTOP|wxRIGHT;
    boxSizer->Add(m_styleListBox, stylesProportion, styleListBorders|wxEXPAND, wxDLG_UNIT(this, wxSize(3, -1)).x);

#if wxUSE_RICHTEXT_DYNAMIC_DESCRIPTION_SIZE
    // Under the style list so dynamic changes don't have such an effect
    boxSizer->Add(m_styleDescriptionWindow, descriptionProportion, wxTOP|wxRIGHT|wxLEFT|wxEXPAND, wxDLG_UNIT(this, wxSize(3, -1)).x);
#endif

    if (showSelector)
    {
        wxBitmap leftArrow;
        wxBitmap rightArrow;
        leftArrow = ART_BITMAP(wxART_LEFT_ARROW);
        rightArrow = ART_BITMAP(wxART_RIGHT_ARROW);

        if (!leftArrow.IsOk())
            leftArrow = wxBitmap(smallarrowleft_xpm);
        if (!rightArrow.IsOk())
            rightArrow = wxBitmap(smallarrowright_xpm);

        wxArrayString choices;
        choices.Add(_("All styles"));
        choices.Add(_("Paragraph styles"));
        choices.Add(_("Character styles"));
        choices.Add(_("List styles"));
#ifdef wxHAVE_RICHTEXT2
        choices.Add(_("Box styles"));
#endif
        choices.Add(_("All styles"));

        wxBoxSizer* horizSizer = new wxBoxSizer(wxHORIZONTAL);
        boxSizer->Add(horizSizer, 0, wxEXPAND, 0);

        m_styleChoice = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, choices);

        horizSizer->Add(m_styleChoice, 1, wxALIGN_CENTER_VERTICAL|wxTOP|wxLEFT|wxRIGHT, wxDLG_UNIT(this, wxSize(3, -1)).x);

        if (showMenuButton)
        {
            if (m_showBitmapMenuButton)
            {
                m_menuButton = new wxBitmapButton(this, wxID_ANY, wxBitmapPack(wxART_RICHTEXT_ELLIPSIS_ICON, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(wxSize(16,16), this), wxDefaultPosition, wxDefaultSize);
            }
            else
            {
                // Although we tried to expand the button on GTK to match the large choice control,
                // this looks really silly when it's even bigger than the choice, so just have a
                // button that's a bit smaller thaan the choice.
                m_menuButton = new wxButton(this, wxID_ANY, m_menuLabelText, wxDefaultPosition, wxDefaultSize);
            }

            horizSizer->Add(m_menuButton, 0, wxALIGN_CENTER_VERTICAL|wxTOP|wxRIGHT, wxDLG_UNIT(this, wxSize(3, -1)).x);
        }

        wxBoxSizer* horizSizerSearch = new wxBoxSizer(wxHORIZONTAL);
        boxSizer->Add(horizSizerSearch, 0, wxEXPAND, 0);

        m_searchCtrl = new wxFixedSearchCtrl( this, wxRICHTEXT_STYLE_CTRL_SEARCH, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER );

        if (m_searchCtrl->FindTextCtrl())
            m_searchCtrl->FindTextCtrl()->PushEventHandler(new wxRichTextStyleListCtrlEnhSearchCtrlEventHandler(this));

        m_searchCtrl->SetHelpText(_("Searches for an object."));
        if (IsUsingTooltips())
            m_searchCtrl->SetToolTip(_("Searches for an object."));
        horizSizerSearch->Add(m_searchCtrl, 1, wxALIGN_CENTER_VERTICAL|wxLEFT|wxTOP|wxBOTTOM, wxDLG_UNIT(this, wxSize(3, -1)).x);

        m_previousCtrl = new wxBitmapButton( this, wxRICHTEXT_STYLE_CTRL_PREVIOUS_RESULT, leftArrow, wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
        m_previousCtrl->SetHelpText(_("Shows the previous search result."));
        if (IsUsingTooltips())
            m_previousCtrl->SetToolTip(_("Shows the previous search result."));
        horizSizerSearch->Add(m_previousCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(this, wxSize(3, -1)).x);

        m_nextCtrl = new wxBitmapButton( this, wxRICHTEXT_STYLE_CTRL_NEXT_RESULT, rightArrow, wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW );
        m_nextCtrl->SetHelpText(_("Shows the next search result."));
        if (IsUsingTooltips())
            m_nextCtrl->SetToolTip(_("Shows the next search result."));
        horizSizerSearch->Add(m_nextCtrl, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(this, wxSize(3, -1)).x);
    }

    SetSizer(boxSizer);
    Layout();

    m_dontUpdate = true;

    if (m_styleChoice)
    {
        int i = StyleTypeToIndex(m_styleListBox->GetStyleType());
        m_styleChoice->SetSelection(i);
    }

    m_dontUpdate = false;

    m_searchHelper.SetWindow(this);
    m_searchHelper.SetSearchCtrl(m_searchCtrl);

    return true;
}

wxRichTextStyleListCtrlEnh::~wxRichTextStyleListCtrlEnh()
{
    if (m_searchCtrl->FindTextCtrl())
        m_searchCtrl->FindTextCtrl()->PopEventHandler(true);
}

// Adds extra information to style name if necessary
wxString wxRichTextStyleListCtrlEnh::AddExtraToName(const wxString& name1, wxRichTextStyleDefinition* def) const
{
    wxString name(name1);
    if (GetStyleType() == wxRichTextStyleListBoxEnh::wxRICHTEXT_STYLE_ALL)
    {
        if (def->IsKindOf(CLASSINFO(wxRichTextCharacterStyleDefinition)))
            name = name + wxT(" [C]");
        else if (def->IsKindOf(CLASSINFO(wxRichTextListStyleDefinition)))
            name = name + wxT(" [L]");
        else if (def->IsKindOf(CLASSINFO(wxRichTextParagraphStyleDefinition)))
            name = name + wxT(" [P]");
#ifdef wxHAVE_RICHTEXT2
        else if (def->IsKindOf(CLASSINFO(wxRichTextBoxStyleDefinition)))
            name = name + wxT(" [B]");
#endif
    }
    return name;
}

/// React to style type choice
void wxRichTextStyleListCtrlEnh::OnChooseType(wxCommandEvent& event)
{
    if (event.GetEventObject() != m_styleChoice)
        event.Skip();
    else
    {
        if (m_dontUpdate)
            return;

        wxRichTextStyleListBoxEnh::wxRichTextStyleType styleType = StyleIndexToType(event.GetSelection());
        m_styleListBox->SetSelection(-1);
        m_styleListBox->SetStyleType(styleType);
    }
}

/// Lay out the controls
void wxRichTextStyleListCtrlEnh::OnSize(wxSizeEvent& WXUNUSED(event))
{
    Layout();
    if (m_styleDescriptionWindow && m_styleDescriptionWindow->IsShown())
    {
        // If the window reduces in size, we will need to resize the description window
        // to give it scrollbars if necessary. But don't bother resetting the description
        // if we're increasing in both dimensions, since there won't be a problem seeing
        // the content.
        wxSize sz = GetSize();
        if (m_sizeAtLastDescription.x > sz.x || m_sizeAtLastDescription.y > sz.y)
        {
            DoDescribeStyle(true /* force */);
        }
    }
}

/// Get the choice index for style type
int wxRichTextStyleListCtrlEnh::StyleTypeToIndex(wxRichTextStyleListBoxEnh::wxRichTextStyleType styleType)
{
    if (styleType == wxRichTextStyleListBoxEnh::wxRICHTEXT_STYLE_ALL)
    {
        return 0;
    }
    else if (styleType == wxRichTextStyleListBoxEnh::wxRICHTEXT_STYLE_PARAGRAPH)
    {
        return 1;
    }
    else if (styleType == wxRichTextStyleListBoxEnh::wxRICHTEXT_STYLE_CHARACTER)
    {
        return 2;
    }
    else if (styleType == wxRichTextStyleListBoxEnh::wxRICHTEXT_STYLE_LIST)
    {
        return 3;
    }
#ifdef wxHAVE_RICHTEXT2
    else if (styleType == wxRichTextStyleListBox::wxRICHTEXT_STYLE_BOX)
    {
        return 4;
    }
#endif
    return 0;
}

/// Get the style type for choice index
wxRichTextStyleListBoxEnh::wxRichTextStyleType wxRichTextStyleListCtrlEnh::StyleIndexToType(int i)
{
    if (i == 1)
        return wxRichTextStyleListBoxEnh::wxRICHTEXT_STYLE_PARAGRAPH;
    else if (i == 2)
        return wxRichTextStyleListBoxEnh::wxRICHTEXT_STYLE_CHARACTER;
    else if (i == 3)
        return wxRichTextStyleListBoxEnh::wxRICHTEXT_STYLE_LIST;
#ifdef wxHAVE_RICHTEXT2
    else if (i == 4)
        return wxRichTextStyleListBoxEnh::wxRICHTEXT_STYLE_BOX;
#endif

    return wxRichTextStyleListBoxEnh::wxRICHTEXT_STYLE_ALL;
}

/// Associates the control with a style manager
void wxRichTextStyleListCtrlEnh::SetStyleSheet(wxRichTextStyleSheet* styleSheet)
{
    if (m_styleListBox)
        m_styleListBox->SetStyleSheet(styleSheet);
}

wxRichTextStyleSheet* wxRichTextStyleListCtrlEnh::GetStyleSheet() const
{
    if (m_styleListBox)
        return m_styleListBox->GetStyleSheet();
    else
        return NULL;
}

/// Associates the control with a wxRichTextCtrl
void wxRichTextStyleListCtrlEnh::SetRichTextCtrl(wxRichTextCtrl* ctrl)
{
    if (m_styleListBox)
        m_styleListBox->SetRichTextCtrl(ctrl);
}

wxRichTextCtrl* wxRichTextStyleListCtrlEnh::GetRichTextCtrl() const
{
    if (m_styleListBox)
        return m_styleListBox->GetRichTextCtrl();
    else
        return NULL;
}

/// Set/get the style type to display
void wxRichTextStyleListCtrlEnh::SetStyleType(wxRichTextStyleListBoxEnh::wxRichTextStyleType styleType)
{
    if (m_styleListBox)
        m_styleListBox->SetStyleType(styleType);

    m_dontUpdate = true;

    if (m_styleChoice)
    {
        int i = StyleTypeToIndex(m_styleListBox->GetStyleType());
        m_styleChoice->SetSelection(i);
    }

    m_dontUpdate = false;
}

wxRichTextStyleListBoxEnh::wxRichTextStyleType wxRichTextStyleListCtrlEnh::GetStyleType() const
{
    if (m_styleListBox)
        return m_styleListBox->GetStyleType();
    else
        return wxRichTextStyleListBoxEnh::wxRICHTEXT_STYLE_ALL;
}

/// Updates the style list box
void wxRichTextStyleListCtrlEnh::UpdateStyles()
{
    if (m_styleListBox)
        m_styleListBox->UpdateStyles();
}

void wxRichTextStyleListCtrlEnh::OnContextMenu(wxContextMenuEvent& event)
{
    if (!ShowContextMenu(true /* show at the item position */, event.GetPosition(), this))
        event.Skip();
}

// Shows or hides the style description window
void wxRichTextStyleListCtrlEnh::ShowStyleDescriptionWindow(bool show)
{
    GetSizer()->Show(m_styleDescriptionWindow, show);
    Layout();
}

// Is the style description window shown?
bool wxRichTextStyleListCtrlEnh::IsStyleDescriptionWindowShown() const
{
    return m_styleDescriptionWindow->IsShown();
}

// Gets the HTML string describing the text under the cursor.
// If def is non-NULL, use this instead (e.g. to describe the selection
// when the list is focused)
wxString wxRichTextStyleListCtrlEnh::DescribeCurrentStyle(wxRichTextStyleDefinition* def)
{
    wxRichTextStyleSheet* sheet = GetStyleSheet();
    if (!sheet)
        return wxEmptyString;
    wxString bgColor = UIUtilities::GetHtmlSystemBackgroundColour();
    wxString textColor = UIUtilities::GetHtmlSystemTextColour();
    wxString html;

    html << wxT("<html><body ") << UIUtilities::GetHtmlSystemBodyColours() << wxT(">");

    if (wxHtmlListBoxEx::GetFontSizeIncrement() != 0)
        html << wxT("<font") << wxHtmlListBoxEx::GetFontSizeSpec() << wxT(">");

    wxString content = DescribeCurrentStyleContent(def);
    html << content;

    if (wxHtmlListBoxEx::GetFontSizeIncrement() != 0)
        html << wxT("</font>");

    html << wxT("</body></html>");

    return html;
}

wxString wxRichTextStyleListCtrlEnh::DescribeCurrentStyleContent(wxRichTextStyleDefinition* def)
{
    wxRichTextStyleSheet* sheet = GetStyleSheet();
    if (!sheet)
        return wxEmptyString;

    wxString html;

    wxRichTextParagraphStyleDefinition* paraDef = NULL;
    wxRichTextCharacterStyleDefinition* charaDef = NULL;
    wxRichTextListStyleDefinition* listDef = NULL;
#ifdef wxHAVE_RICHTEXT2
    wxRichTextBoxStyleDefinition* boxDef = NULL;
#endif
    wxRichTextAttr actualAttr;

    wxString charaName, paraName, listName, boxName;

    if (def)
    {
        if (def->IsKindOf(CLASSINFO(wxRichTextListStyleDefinition)))
            listDef = wxDynamicCast(def, wxRichTextListStyleDefinition);
        else if (def->IsKindOf(CLASSINFO(wxRichTextParagraphStyleDefinition)))
            paraDef = wxDynamicCast(def, wxRichTextParagraphStyleDefinition);
        else if (def->IsKindOf(CLASSINFO(wxRichTextCharacterStyleDefinition)))
            charaDef = wxDynamicCast(def, wxRichTextCharacterStyleDefinition);
#ifdef wxHAVE_RICHTEXT2
        else if (def->IsKindOf(CLASSINFO(wxRichTextBoxStyleDefinition)))
            boxDef = wxDynamicCast(def, wxRichTextBoxStyleDefinition);
#endif
    }
    else
    {
        // Get styles from the rich text control
        if (GetRichTextCtrl())
        {
            int adjustedCaretPos = GetRichTextCtrl()->GetAdjustedCaretPosition(GetRichTextCtrl()->GetCaretPosition());
            wxRichTextAttr attr;
            GetRichTextCtrl()->GetStyle(adjustedCaretPos, attr);
            actualAttr = attr;

            if (attr.HasParagraphStyleName())
            {
                paraDef = sheet->FindParagraphStyle(attr.GetParagraphStyleName());
                paraName = attr.GetParagraphStyleName();
            }
            if (attr.HasCharacterStyleName())
            {
                charaDef = sheet->FindCharacterStyle(attr.GetCharacterStyleName());
                charaName = attr.GetCharacterStyleName();
            }
            if (attr.HasListStyleName())
            {
                listDef = sheet->FindListStyle(attr.GetListStyleName());
                listName = attr.GetListStyleName();
            }
#ifdef wxHAVE_RICHTEXT2
            if (attr.GetTextBoxAttr().HasBoxStyleName())
            {
                boxDef = sheet->FindBoxStyle(attr.GetTextBoxAttr().GetBoxStyleName());
                boxName = attr.GetTextBoxAttr().GetBoxStyleName();
            }

            wxRichTextObject* obj = GetRichTextCtrl()->GetFocusObject()->GetLeafObjectAtPosition(GetRichTextCtrl()->GetInsertionPoint());
            if (obj && !boxDef)
            {
                wxRichTextImage* image = wxDynamicCast(obj, wxRichTextImage);
                if (image && image->GetAttributes().GetTextBoxAttr().HasBoxStyleName())
                {
                    boxDef = sheet->FindBoxStyle(image->GetAttributes().GetTextBoxAttr().GetBoxStyleName());
                    boxName = image->GetAttributes().GetTextBoxAttr().GetBoxStyleName();
                    actualAttr = image->GetAttributes();
                }
                else
                {
                    wxRichTextBox* boxObj = wxDynamicCast(obj->GetParentContainer(), wxRichTextBox);
                    if (boxObj && boxObj->GetAttributes().GetTextBoxAttr().HasBoxStyleName())
                    {
                        boxDef = sheet->FindBoxStyle(boxObj->GetAttributes().GetTextBoxAttr().GetBoxStyleName());
                        boxName = boxObj->GetAttributes().GetTextBoxAttr().GetBoxStyleName();
                        actualAttr = boxObj->GetAttributes();
                    }
                }
            }
#endif
        }
    }

    bool needBreak = false;
    if (paraDef || !paraName.IsEmpty())
    {
        wxString strPara = DescribeParagraphStyle(paraDef, paraName, & actualAttr);
        if (!strPara.IsEmpty())
            needBreak = true;
        html << strPara;
    }

    if (charaDef || !charaName.IsEmpty())
    {
        wxString strChara = DescribeCharacterStyle(charaDef, charaName, & actualAttr);
        if (!strChara.IsEmpty())
        {
            if (needBreak)
            {
                html << wxT("<p>\n");
                needBreak = true;
            }
            else
                needBreak = true;
        }
        html << strChara;
    }

    if (listDef || !listName.IsEmpty())
    {
        wxString strList = DescribeListStyle(listDef, listName, & actualAttr);
        if (!strList.IsEmpty())
        {
            if (needBreak)
            {
                html << wxT("<p>\n");
                needBreak = false;
            }
            else
                needBreak = true;
        }
        html << strList;
    }
#ifdef wxHAVE_RICHTEXT2
    if (boxDef || !boxName.IsEmpty())
    {
        wxString boxDescr = DescribeBoxStyle(boxDef, boxName, & actualAttr);
        if (!boxDescr.IsEmpty())
        {
            if (needBreak)
            {
                html << wxT("<p>\n");
                needBreak = false;
            }
            else
                needBreak = true;
        }
        html << boxDescr;
    }
#endif

    if (needBreak)
        html << wxT("<p>\n");

    return html;
}

static bool wxRichTextParseDescription(const wxString& str, wxString& customCode, wxString& description)
{
    if (str.IsEmpty())
        return false;

    if (str.Find(wxT("|")) != wxNOT_FOUND)
    {
        customCode = str.AfterFirst(wxT('|'));
        description = str.BeforeFirst(wxT('|'));
    }
    else
    {
        description = str;
    }

    return true;
}

/// Describes a paragraph style
wxString wxRichTextStyleListCtrlEnh::DescribeParagraphStyle(wxRichTextParagraphStyleDefinition* def, const wxString& paraName, wxRichTextAttr* actualAttr)
{
    wxString html;
    if (!def && !paraName.IsEmpty())
    {
        html << wxT("<b>") << DataUtilities::TextToHTML(paraName) << wxT("</b> ") << _("(missing paragraph style)");
        return html;
    }
    else
        html << wxT("<b>") << DataUtilities::TextToHTML(def->GetName()) << wxT("</b> ") << _("(paragraph style)");

    wxString description, customCode;
    if (wxRichTextParseDescription(def->GetDescription(), customCode, description))
    {
        html << wxT("<font color\"");
        if (UIUtilities::UsingDarkTheme())
            html << UIUtilities::GetWindowText2DarkTheme().GetAsString(wxC2S_HTML_SYNTAX);
        else
            html << UIUtilities::GetWindowText2().GetAsString(wxC2S_HTML_SYNTAX);
        html << wxT("\">");
        if (!description.IsEmpty())
        {
            html << wxT("<br>");
            html << DataUtilities::TextToHTML(description);
        }
        if (!customCode.IsEmpty())
        {
            html << wxT("<br>");
            html << _("Custom CSS:");
            html << wxT("<br>");
            html << DataUtilities::TextToHTML(customCode);
        }
        html << wxT("</font>");
    }

    wxString body;
    if (!def->GetBaseStyle().IsEmpty())
    {
        body << wxT("<br>");
        wxString baseName = DataUtilities::TextToHTML(def->GetBaseStyle());
        body << wxString::Format(_("Based on %s."), baseName.c_str());
        body << wxT(" ");
    }

    wxRichTextAttr a = def->GetStyle();
    if (actualAttr && actualAttr->HasOutlineLevel())
        a.SetOutlineLevel(actualAttr->GetOutlineLevel());

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxRichTextAdvancedAttr advancedAttr(RichTextUtilities::GetAdvancedAttributes(def));
#endif
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    wxString rest = DoDescribeParagraphAttributes(a, advancedAttr);
#else
    wxString rest = DoDescribeParagraphAttributes(a);
#endif
    wxString rest2 = DoDescribeCharacterAttributes(def->GetStyle());

#ifdef wxHAVE_RICHTEXT2
    wxString properties = DoDescribeProperties(def);
    if (!properties.IsEmpty())
    {
        if (!rest2.IsEmpty())
            rest2 << wxT(", ");
        rest2 << properties;
    }
#endif

    if (body.IsEmpty() && (!rest.IsEmpty() || !rest2.IsEmpty()))
        body << wxT("<br>");

    body << rest;
    if (!rest.IsEmpty() && !rest2.IsEmpty())
        body << wxT(", ");
    body << rest2;

    html << body;

    return html;
}

/// Describes paragraph attributes, for sharing descriptive code
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
wxString wxRichTextStyleListCtrlEnh::DoDescribeParagraphAttributes(const wxRichTextAttr& attr)
{
    wxRichTextAdvancedAttr advancedAttr;
    return DoDescribeParagraphAttributes(attr, advancedAttr);
}
#endif

wxString wxRichTextStyleListCtrlEnh::DoDescribeParagraphAttributes(const wxRichTextAttr& attr
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    , const wxRichTextAdvancedAttr& advancedAttr
#endif
    )
{
    wxArrayString arr;
    wxString html;

    RichTextUtilities::DescribeParagraphAttributes(attr,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        advancedAttr,
#endif
        arr);

    html = DataUtilities::TextToHTML(DataUtilities::ArrayToString(arr, wxT(", ")));
    return html;
}

/// Describes a character style
wxString wxRichTextStyleListCtrlEnh::DescribeCharacterStyle(wxRichTextCharacterStyleDefinition* def, const wxString& charaName, wxRichTextAttr* actualAttr)
{
    wxString html;
    if (!def && !charaName.IsEmpty())
    {
        html << wxT("<b>") << DataUtilities::TextToHTML(charaName) << wxT("</b> ") << _("(missing character style)");
        return html;
    }
    else
        html << wxT("<b>") << DataUtilities::TextToHTML(def->GetName()) << wxT("</b> ") << _("(character style)");

    wxString description, customCode;
    if (wxRichTextParseDescription(def->GetDescription(), customCode, description))
    {
        html << wxT("<font color=\"");
        if (UIUtilities::UsingDarkTheme())
            html << UIUtilities::GetWindowText2DarkTheme().GetAsString(wxC2S_HTML_SYNTAX);
        else
            html << UIUtilities::GetWindowText2().GetAsString(wxC2S_HTML_SYNTAX);
        html << wxT("\">");
        if (!description.IsEmpty())
        {
            html << wxT("<br>");
            html << DataUtilities::TextToHTML(description);
        }
        if (!customCode.IsEmpty())
        {
            html << wxT("<br>");
            html << _("Custom CSS:");
            html << wxT("<br>");
            html << DataUtilities::TextToHTML(customCode);
        }
        html << wxT("</font>");
    }

    wxString body;
    if (!def->GetBaseStyle().IsEmpty())
    {
        wxString baseName = DataUtilities::TextToHTML(def->GetBaseStyle());
        body << wxT("<br>");
        body << wxString::Format(_("Based on %s."), baseName.c_str());
        body << wxT(" ");
    }

    wxString rest = DoDescribeCharacterAttributes(def->GetStyle());

#ifdef wxHAVE_RICHTEXT2
    wxString properties = DoDescribeProperties(def);
    if (!properties.IsEmpty())
    {
        if (!rest.IsEmpty())
            rest << wxT(", ");
        rest << properties;
    }
#endif

    if (!rest.IsEmpty() && body.IsEmpty())
        body << wxT("<br>");
    body << rest;
    html << body;

    return html;
}

#ifdef wxHAVE_RICHTEXT2
/// Describes character attributes, for sharing descriptive code
wxString wxRichTextStyleListCtrlEnh::DoDescribeProperties(wxRichTextStyleDefinition* def)
{
    wxString rest;
    if (def->GetProperties().GetCount() > 0)
    {
        wxArrayString names, values;
        size_t i;
        for (i = 0; i < def->GetProperties().GetCount(); i++)
        {
            const wxVariant& var = def->GetProperties().GetProperties()[i];
            if (!var.GetString().IsEmpty()
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                && !wxRichTextAdvancedAttr::IsAdvancedAttrProperty(var.GetName())
#endif
                )
            {
                names.Add(var.GetName());
                values.Add(var.GetString());
            }
        }
        if (names.GetCount() > 0)
        {
            //rest << wxT("Properties: ");
            for (i = 0; i < names.GetCount(); i++)
            {
                wxString value = DataUtilities::TextToHTML(values[i]);
                rest << names[i] << wxT(": ") << value;
                if (i < (names.GetCount()-1))
                    rest << wxT(", ");
            }
        }
    }
    return rest;
}
#endif

/// Describes character attributes, for sharing descriptive code
wxString wxRichTextStyleListCtrlEnh::DoDescribeCharacterAttributes(const wxRichTextAttr& attr)
{
    wxArrayString arr;
    wxString html;

    RichTextUtilities::DescribeCharacterAttributes(attr, arr);

    html = DataUtilities::TextToHTML(DataUtilities::ArrayToString(arr, wxT(", ")));
    return html;
}

/// Describes a list style
wxString wxRichTextStyleListCtrlEnh::DescribeListStyle(wxRichTextListStyleDefinition* def, const wxString& listName, wxRichTextAttr* actualAttr)
{
    wxString html;
    if (!def && !listName.IsEmpty())
    {
        html << wxT("<b>") << DataUtilities::TextToHTML(listName) << wxT("</b> ") << _("(missing list style)");
        return html;
    }
    else
        html << wxT("<b>") << DataUtilities::TextToHTML(def->GetName()) << wxT("</b> ") << _("(list style)");

    wxString description, customCode;
    if (wxRichTextParseDescription(def->GetDescription(), customCode, description))
    {
        html << wxT("<font color\"");
        if (UIUtilities::UsingDarkTheme())
            html << UIUtilities::GetWindowText2DarkTheme().GetAsString(wxC2S_HTML_SYNTAX);
        else
            html << UIUtilities::GetWindowText2().GetAsString(wxC2S_HTML_SYNTAX);
        html << wxT("\">");
        if (!description.IsEmpty())
        {
            html << wxT("<br>");
            html << DataUtilities::TextToHTML(description);
        }
        if (!customCode.IsEmpty())
        {
            html << wxT("<br>");
            html << _("Custom CSS:");
            html << wxT("<br>");
            html << DataUtilities::TextToHTML(customCode);
        }
        html << wxT("</font>");
    }

    wxString body;
    if (!def->GetBaseStyle().IsEmpty())
    {
        body << wxT("<br>");
        wxString baseName = DataUtilities::TextToHTML(def->GetBaseStyle());
        body << wxString::Format(_("Based on %s."), baseName.c_str());
        body << wxT(" ");
    }

    wxRichTextAttr a = def->GetStyle();
    wxString rest = DoDescribeParagraphAttributes(a);
    if (!rest.IsEmpty())
    {
        body << wxT("<br>");
        body << rest;
    }
    body << wxT("<br>");
    size_t i;
    for (i = 0; i < 9; i ++)
    {
        if (def->GetLevelAttributes(i))
        {
            wxString itemPara = DoDescribeParagraphAttributes(* def->GetLevelAttributes(i));
            wxString itemChar = DoDescribeCharacterAttributes(* def->GetLevelAttributes(i));
            if (!(itemPara.IsEmpty() && itemChar.IsEmpty()))
            {
                body << wxString::Format(wxT("Level %d:"), (int) (i+1));
                body << wxT(" ");
                if (!itemPara.IsEmpty())
                    body << itemPara;
                if (!itemChar.IsEmpty() && !itemPara.IsEmpty())
                    body << wxT(", ");
                if (!itemChar.IsEmpty())
                    body << itemChar;

                body << wxT("<br>\n");
            }
        }
    }

    html << body;

    return html;
}

#ifdef wxHAVE_RICHTEXT2
// Describes a box style
wxString wxRichTextStyleListCtrlEnh::DescribeBoxStyle(wxRichTextBoxStyleDefinition* def, const wxString& boxName, wxRichTextAttr* actualAttr)
{
    wxString html;
    if (!def && !boxName.IsEmpty())
    {
        html << wxT("<b>") << DataUtilities::TextToHTML(boxName) << wxT("</b> ") << _("(missing box style)");
        return html;
    }
    else
        html << wxT("<b>") << DataUtilities::TextToHTML(def->GetName()) << wxT("</b> ") << _("(box style)");

    wxString description, customCode;
    if (wxRichTextParseDescription(def->GetDescription(), customCode, description))
    {
        html << wxT("<font color\"");
        if (UIUtilities::UsingDarkTheme())
            html << UIUtilities::GetWindowText2DarkTheme().GetAsString(wxC2S_HTML_SYNTAX);
        else
            html << UIUtilities::GetWindowText2().GetAsString(wxC2S_HTML_SYNTAX);
        html << wxT("\">");
        if (!description.IsEmpty())
        {
            html << wxT("<br>");
            html << DataUtilities::TextToHTML(description);
        }
        if (!customCode.IsEmpty())
        {
            html << wxT("<br>");
            html << _("Custom CSS:");
            html << wxT("<br>");
            html << DataUtilities::TextToHTML(customCode);
        }
        html << wxT("</font>");
    }

    wxString body;
    if (!def->GetBaseStyle().IsEmpty())
    {
        body << wxT("<br>");
        wxString baseName = DataUtilities::TextToHTML(def->GetBaseStyle());
        body << wxString::Format(_("Based on %s."), baseName.c_str());
        body << wxT(" ");
    }

    wxRichTextAttr a = def->GetStyle();

    wxString rest = DoDescribeBoxAttributes(a);
    if (body.IsEmpty() && !rest.IsEmpty())
        body << wxT("<br>");

    body << rest;
    html << body;

    return html;
}

wxString wxRichTextStyleListCtrlEnh::DoDescribeBoxAttributes(const wxRichTextAttr& attr)
{
    return wxRichTextTableTemplateManager::GetBoxAttrDescription(attr);
}

#endif

// Update the style description window
bool wxRichTextStyleListCtrlEnh::UpdateStyleDescription(wxRichTextStyleDefinition* def)
{
    wxString html = DescribeCurrentStyle(def);
    m_styleDescriptionWindow->SetPage(html);

#if wxUSE_RICHTEXT_DYNAMIC_DESCRIPTION_SIZE
    wxSize actualSize = wxSize(m_styleDescriptionWindow->GetClientSize().x, m_styleDescriptionWindow->GetInternalRepresentation()->GetHeight());

    //wxLogError(wxString::Format(wxT("Size: %d, %d"), actualSize.x, actualSize.y));

    // Convert to window size, roughly
    wxSize windowSize;
    windowSize.x = actualSize.x + 4; // for borders
    windowSize.y = actualSize.y + 4; // for borders

    wxSize originalSize = windowSize;

    // Don't make the description outsized
    if (windowSize.y > (GetSize().y/2))
        windowSize.y = GetSize().y/2;
    if (windowSize.y < 50)
        windowSize.y = 50;

    m_styleDescriptionWindow->SetSize(wxSize(-1, windowSize.y));
    m_styleDescriptionWindow->SetMinSize(wxSize(20, windowSize.y));

    // If we didn't have to limit the window, we don't need scrollbars.

    long oldStyle = m_styleDescriptionWindow->GetWindowStyle();
    long styleMask = wxHW_SCROLLBAR_NEVER|wxHW_SCROLLBAR_AUTO;
    long style = oldStyle & ~styleMask;

    // May need to force scrollbar positioning again by setting the page once more
    if (originalSize == windowSize)
        m_styleDescriptionWindow->wxWindowBase::SetWindowStyleFlag(style | wxHW_SCROLLBAR_NEVER);
    else
        m_styleDescriptionWindow->wxWindowBase::SetWindowStyleFlag(style | wxHW_SCROLLBAR_AUTO);

    if (oldStyle != m_styleDescriptionWindow->GetWindowStyle())
        m_styleDescriptionWindow->SetPage(html);

    m_sizeAtLastDescription = GetSize();

    Layout();
#endif

    return true;
}

// Shows and describes the style in the editor.
// This code knows whether we're focused on the search control and not just 'not focused on the list control'
void wxRichTextStyleListCtrlEnh::ShowStyle()
{
    if (GetRichTextCtrl())
    {
        wxString currentStyles;
        wxWindow* focusWindow = wxWindow::FindFocus();
        if (!focusWindow)
            return;

        wxTextCtrl* searchTextCtrl = m_searchCtrl ? m_searchCtrl->FindTextCtrl() : NULL;
        if (!(focusWindow == GetStyleListBox() || (searchTextCtrl && focusWindow == searchTextCtrl) ||
             focusWindow == m_previousCtrl ||
             focusWindow == m_nextCtrl ||
             focusWindow->GetParent() == this
             )
             )
        {
            wxString styleName = GetStyleListBox()->GetStyleToShowInIdleTime(GetStyleListBox()->GetRichTextCtrl(), GetStyleListBox()->GetStyleType());

            int sel = GetStyleListBox()->GetSelection();
            if (!styleName.IsEmpty())
            {
                // Don't do the selection if it's already set
                int idx = GetStyleListBox()->GetIndexForStyle(styleName);
                if (idx == -1 && sel != -1)
                    GetStyleListBox()->SetSelection(-1);
                else if (sel != idx)
                    GetStyleListBox()->SetStyleSelection(styleName);
            }
            else if (sel != -1)
                GetStyleListBox()->SetSelection(-1);
        }
    }

    if (IsShown() && IsStyleDescriptionWindowShown() && GetRichTextCtrl())
    {
        DoDescribeStyle();
    }
}

void wxRichTextStyleListCtrlEnh::OnIdle(wxIdleEvent& event)
{
    // Replace wxRichTextStyleListBox::OnIdle with code that knows whether we're focused
    // on the search control and not just 'not focused on the list control'

    if (IsShown() && GetRichTextCtrl() && !GetDisableStyleSelection())
        ShowStyle();
}

// Clear style description
void wxRichTextStyleListCtrlEnh::ClearStyleDescription()
{
    m_styleDescriptionWindow->SetPage(wxEmptyString);
}

void wxRichTextStyleListCtrlEnh::DoDescribeStyle(bool force)
{
    if (IsShown() && IsStyleDescriptionWindowShown() && GetRichTextCtrl())
    {
        wxString currentStyles;
        wxRichTextStyleDefinition* def = NULL;
        wxWindow* focusWindow = wxWindow::FindFocus();
        if (!focusWindow)
            return;
#if 0 // def __WXDEBUG__
        if (focusWindow->GetClassInfo())
        {
            wxString className(focusWindow->GetClassInfo()->GetClassName());
            wxLogDebug(wxT("Focus: %s"), className.c_str());
        }
#endif

        wxTextCtrl* searchTextCtrl = m_searchCtrl ? m_searchCtrl->FindTextCtrl() : NULL;
        if (focusWindow == GetStyleListBox() || (searchTextCtrl && focusWindow == searchTextCtrl) ||
            focusWindow == m_previousCtrl || focusWindow == m_nextCtrl)
        {
            int sel = GetStyleListBox()->GetSelection();
            if (sel != wxNOT_FOUND)
            {
                def = GetStyleListBox()->GetStyle(sel);
                if (def)
                    currentStyles = def->GetName();
            }
        }
        else
        {
#ifdef wxHAVE_RICHTEXT2
            wxRichTextAttr attr;
            int adjustedCaretPos = GetRichTextCtrl()->GetAdjustedCaretPosition(GetRichTextCtrl()->GetCaretPosition());
            RichTextUtilities::GetStyleIncludingBox(GetRichTextCtrl(), adjustedCaretPos, attr);
            currentStyles =
                attr.GetParagraphStyleName() + wxT("|") +
                attr.GetCharacterStyleName() + wxT("|") +
                attr.GetListStyleName() + wxT("|") +
                attr.GetTextBoxAttr().GetBoxStyleName() + wxT("|") +
                attr.GetURL() + wxT("|") +
                wxString::Format(wxT("%d"), attr.GetOutlineLevel());
#else
            wxTextAttrEx attr;
            int adjustedCaretPos = GetRichTextCtrl()->GetAdjustedCaretPosition(GetRichTextCtrl()->GetCaretPosition());
            GetRichTextCtrl()->GetStyle(adjustedCaretPos, attr);
            currentStyles =
                attr.GetParagraphStyleName() + wxT("|") +
                attr.GetCharacterStyleName() + wxT("|") +
                attr.GetListStyleName() + wxT("|") +
                attr.GetURL() + wxT("|") +
                wxString::Format(wxT("%d"), attr.GetOutlineLevel());
#endif
        }

        if ((currentStyles != m_lastStyles) || force)
        {
            UpdateStyleDescription(def);
        }

        m_lastStyles = currentStyles;
    }
}

#if 0
void wxRichTextStyleListCtrlEnh::ShowCurrentResult()
{
    if (m_currentResult != -1 && (m_currentResult < (int) m_searchResults.GetCount()))
    {
        int idx = m_searchResults[m_currentResult];
        if (idx >= 0 && (idx < (int) GetStyleListBox()->GetItemCount()))
            GetStyleListBox()->SetSelection(idx);
    }
}
#endif

void wxRichTextStyleListCtrlEnh::DoSearch()
{
    m_searchHelper.Search();
#if 0
    m_currentResult = -1;

    wxString searchText = m_searchCtrl->GetValue().Lower();
    m_searchResults.Clear();
    size_t i;
    for (i = 0; i < GetStyleListBox()->GetItemCount(); i++)
    {
        wxRichTextStyleDefinition* def = GetStyleListBox()->GetStyle((int) i);
        // Changed to accept any substring, not just at the start
        if (def->GetName().Lower().Find(searchText) != wxNOT_FOUND)
            m_searchResults.Add(i);
    }

    if (m_searchResults.GetCount() > 0)
    {
        m_currentResult = 0;
        ShowCurrentResult();
    }
#endif
}

wxArrayString wxRichTextStyleListCtrlEnh::PerformSearch(const wxString& text1) const
{
    wxString text(text1.Lower());
    wxArrayString arr;
    size_t i;
    for (i = 0; i < GetStyleListBox()->GetItemCount(); i++)
    {
        wxRichTextStyleDefinition* def = GetStyleListBox()->GetStyle((int) i);
        // Changed to accept any substring, not just at the start
        if (def->GetName().Lower().Find(text) != wxNOT_FOUND)
            arr.Add(wxListSearchHelper::FromInt(i));
    }
    return arr;
}

void wxRichTextStyleListCtrlEnh::OnSearchTextUpdated(wxCommandEvent& event)
{
    if (!m_dontUpdate)
    {
        m_searchHelper.OnTextUpdated(event);
        //DoSearch();
    }
}

void wxRichTextStyleListCtrlEnh::OnSearchEnter(wxCommandEvent& event)
{
    if (m_searchHelper.GetMatchCount() > 1)
        m_searchHelper.OnTextEnter(event);
    else if (GetStyleListBox()->GetSelection() != wxNOT_FOUND)
        GetStyleListBox()->ApplyStyle(GetStyleListBox()->GetSelection());
}

void wxRichTextStyleListCtrlEnh::OnPreviousClick(wxCommandEvent& event)
{
    m_searchHelper.Previous();
}

void wxRichTextStyleListCtrlEnh::OnSearchPreviousUpdate(wxUpdateUIEvent& event)
{
    m_searchHelper.OnUpdatePrevious(event);
}

void wxRichTextStyleListCtrlEnh::OnSearchNextClick(wxCommandEvent& event)
{
    m_searchHelper.Next();
}

void wxRichTextStyleListCtrlEnh::OnSearchNextUpdate(wxUpdateUIEvent& event)
{
    m_searchHelper.OnUpdateNext(event);
}

BEGIN_EVENT_TABLE(wxRichTextStyleListCtrlEnhSearchCtrlEventHandler, wxEvtHandler)
    EVT_KEY_DOWN(wxRichTextStyleListCtrlEnhSearchCtrlEventHandler::OnKeyDown)
END_EVENT_TABLE()

void wxRichTextStyleListCtrlEnhSearchCtrlEventHandler::OnKeyDown(wxKeyEvent& event)
{
    if (event.GetKeyCode() == WXK_UP)
    {
        int sel = m_panel->GetStyleListBox()->GetSelection();
        if (sel > 0)
        {
            sel --;
            m_panel->GetStyleListBox()->SetSelection(sel);
            wxRichTextStyleDefinition* def = m_panel->GetStyleListBox()->GetStyle(sel);
            if (def)
            {
                m_panel->m_dontUpdate = true;
                m_panel->GetSearchCtrl()->SetValue(def->GetName());
                m_panel->GetSearchCtrl()->SetInsertionPointEnd();
                m_panel->m_dontUpdate = false;

                // Set the search results as if only one matched, even if multiple ones
                // would in theory, so that then hitting return will apply the style.
                wxArrayString arr;
                arr.Add(wxListSearchHelper::FromInt(sel));
                m_panel->GetSearchHelper().SetSearchResults(arr, false);
            }
        }
        //m_panel->m_listBox->SetFocus();
    }
    else if (event.GetKeyCode() == WXK_DOWN)
    {
        int sel = m_panel->GetStyleListBox()->GetSelection();
        if (sel < (int)(m_panel->GetStyleListBox()->GetItemCount()-1))
        {
            sel ++;
            m_panel->GetStyleListBox()->SetSelection(sel);
            wxRichTextStyleDefinition* def = m_panel->GetStyleListBox()->GetStyle(sel);
            if (def)
            {
                m_panel->m_dontUpdate = true;
                m_panel->GetSearchCtrl()->SetValue(def->GetName());
                m_panel->GetSearchCtrl()->SetInsertionPointEnd();
                m_panel->m_dontUpdate = false;
            }
        }
        //m_panel->m_listBox->SetFocus();
    }
    else if (event.GetKeyCode() == WXK_RETURN && event.ShiftDown())
    {
        if (m_panel->GetStyleListBox()->GetSelection() != wxNOT_FOUND)
            m_panel->GetStyleListBox()->ApplyStyle(m_panel->GetStyleListBox()->GetSelection());
    }
    else
        event.Skip();
}

void wxRichTextStyleListCtrlSearchHelper::PerformSearch(wxWindow* win, const wxString& text)
{
    wxRichTextStyleListCtrlEnh* panel = wxDynamicCast(win, wxRichTextStyleListCtrlEnh);
    if (panel)
        SetSearchResults(panel->PerformSearch(text));
}

void wxRichTextStyleListCtrlSearchHelper::HighlightMatch(wxWindow* win, const wxString& match)
{
    wxRichTextStyleListCtrlEnh* panel = wxDynamicCast(win, wxRichTextStyleListCtrlEnh);
    if (panel)
        panel->GetStyleListBox()->SetSelection(ToInt(match));
}

IMPLEMENT_CLASS(wxRichTextStyleDescriptionWindow, wxEnhancedHtmlWindow)

BEGIN_EVENT_TABLE(wxRichTextStyleDescriptionWindow, wxEnhancedHtmlWindow)
    EVT_CONTEXT_MENU(wxRichTextStyleDescriptionWindow::OnContextMenu)
    EVT_RIGHT_UP(wxRichTextStyleDescriptionWindow::OnRightClick)
END_EVENT_TABLE()

wxRichTextStyleDescriptionWindow::wxRichTextStyleDescriptionWindow(wxWindow* parent, wxWindowID id,
                                                   const wxPoint& pos, const wxSize& size, long style):
    wxEnhancedHtmlWindow(parent, id, pos, size, style)
{
    SetHelpText(_("Describes the selected style."));
}

void wxRichTextStyleDescriptionWindow::OnLinkClicked(const wxHtmlLinkInfo& info)
{
    wxString url = info.GetHref();
    wxStringTokenizer tok(url, wxT(":"));
    if (tok.HasMoreTokens())
    {
        wxString tok1 = tok.GetNextToken();
        wxString tok2 = tok.GetNextToken();
        if (tok1 == wxT("http") || tok1 == wxT("externalhttp"))
        {
            wxString url(wxT("http:") + tok2);
            UIUtilities::ViewHTMLFile(url);
        }
        else
        {
            wxHtmlWindow::OnLinkClicked(info);
        }
    }
}

// Context menu
void wxRichTextStyleDescriptionWindow::OnContextMenu(wxContextMenuEvent& event)
{
    wxRichTextStyleListCtrlEnh* p = wxDynamicCast(GetParent(), wxRichTextStyleListCtrlEnh);
    if (p)
        p->ShowContextMenu(false /* don't show at the item position */, wxDefaultPosition, this);
}

void wxRichTextStyleDescriptionWindow::OnRightClick(wxMouseEvent& event)
{
    wxRichTextStyleListCtrlEnh* p = wxDynamicCast(GetParent(), wxRichTextStyleListCtrlEnh);
    if (p)
        p->ShowContextMenu(false /* don't show at the item position */, wxDefaultPosition, this);
}

#if wxUSE_DATAOBJ && defined(wxHAVE_RICHTEXT2)
/*!
 * The data object for a wxRichTextBuffer
 */

const wxChar *wxOldRichTextBufferDataObject::ms_oldRichTextBufferFormatId = wxT("wxShape");

wxOldRichTextBufferDataObject::wxOldRichTextBufferDataObject(wxRichTextBuffer* richTextBuffer): wxRichTextBufferDataObject(richTextBuffer)
{
    m_formatRichTextBuffer.SetId(GetOldRichTextBufferFormatId());

    SetFormat(m_formatRichTextBuffer);
}

#endif
    // wxUSE_DATAOBJ && defined(wxHAVE_RICHTEXT2)

#endif
    // wxUSE_RICHTEXT

#if wxRICHTEXT_USE_STYLE_COMBOBOX

/*!
 * wxRichTextStyleComboBox
 */

IMPLEMENT_CLASS(wxRichTextStyleComboBox, wxComboBox)

BEGIN_EVENT_TABLE(wxRichTextStyleComboBox, wxComboBox)
    EVT_IDLE(wxRichTextStyleComboBox::OnIdle)
    EVT_COMBOBOX(wxID_ANY, wxRichTextStyleComboBox::OnSelect)
END_EVENT_TABLE()

bool wxRichTextStyleComboBox::Create(wxWindow* parent, wxWindowID id, const wxPoint& pos,
        const wxSize& size, long style)
{
    if (!wxComboBox::Create(parent, id, wxEmptyString, pos, size, wxArrayString(), style))
        return false;

    return true;
}

// Updates the list
void wxRichTextStyleComboBox::UpdateStyles()
{
    SetIgnoreUpdates(true);
    Freeze();
    Clear();
    if (GetStyleSheet())
    {
        wxArrayString arr;
        size_t i;
        for (i = 0; i < GetStyleSheet()->GetParagraphStyleCount(); i++)
        {
            arr.Add(GetStyleSheet()->GetParagraphStyle(i)->GetName());
        }
        arr.Sort();
        Append(arr);
    }
    Thaw();
    SetIgnoreUpdates(false);
}

void wxRichTextStyleComboBox::OnSelect(wxCommandEvent& event)
{
    if (GetIgnoreUpdates())
        return;

    if (GetRichTextCtrl() && GetStyleSheet())
    {
        wxRichTextStyleDefinition* def = GetStyleSheet()->FindParagraphStyle(event.GetString());
        if (def)
        {
            GetRichTextCtrl()->Freeze();
            GetRichTextCtrl()->ApplyStyle(def);
            GetRichTextCtrl()->Thaw();
            GetRichTextCtrl()->SetFocus();
        }
    }
}

/// Auto-select from style under caret in idle time

void wxRichTextStyleComboBox::OnIdle(wxIdleEvent& event)
{
    event.Skip();

    wxRichTextCtrl * const richtext = GetRichTextCtrl();
    if ( !richtext )
        return;

    if ( IsShownOnScreen() && wxWindow::FindFocus() != this )
    {
        wxString styleName =
            wxRichTextStyleListBox::GetStyleToShowInIdleTime(richtext, wxRichTextStyleListBox::wxRICHTEXT_STYLE_PARAGRAPH);

        wxString currentValue = GetValue();
        if (!styleName.IsEmpty())
        {
            // Don't do the selection if it's already set
            if (currentValue == styleName)
                return;

            SetValue(styleName);
        }
        else if (!currentValue.IsEmpty())
            SetValue(wxEmptyString);
    }
}

#endif

wxRichTextStyleListCtrlDisabler* wxRichTextStyleListCtrlDisabler::sm_disabler = NULL;

void wxRichTextStyleListCtrlDisabler::DisableFocusRestoration()
{
    if (sm_disabler)
        sm_disabler->m_restoreFocus = false;
}

wxRichTextStyleListCtrlDisabler::~wxRichTextStyleListCtrlDisabler()
{
    // Assuming we didn't set the focus to the rich text control, we probably
    // want to restore the focus to the style list box to avoid resetting the selection
    // to a style in the editor window.
    if (wxWindow::FindFocus() != m_ctrl->GetRichTextCtrl() && m_restoreFocus)
    {
        m_ctrl->GetStyleListBox()->SetFocus();
    }

    m_ctrl->SetDisableStyleSelection(false);

    sm_disabler = NULL;
}

#if wxRICHTEXT_USE_FONT_CHOICE

IMPLEMENT_CLASS(wxRichTextFontNameComboBox, wxChoice)

void wxRichTextFontNameComboBox::DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags)
{
    // This compensates for the choice control being a pixel too low
    // in toolbars and palettes, on 64-bit Mac.
#if defined(__WXMAC__) && wxCHECK_VERSION(3,0,0)
    if (y != -1)
        y = wxMax(0, y - 1);
#endif

    wxChoice::DoSetSize(x, y, width, height, sizeFlags);
}

#else

/**
 @class wxRichTextFontNameComboBox

 A comboxbox control for editing font names.
 */

IMPLEMENT_CLASS(wxRichTextFontNameComboBox, wxComboBox)

BEGIN_EVENT_TABLE(wxRichTextFontNameComboBox, wxComboBox)
#if wxCHECK_VERSION(3,0,0)
    EVT_COMBOBOX_DROPDOWN(wxID_ANY, wxRichTextFontNameComboBox::OnDropdown)
    EVT_COMBOBOX_CLOSEUP(wxID_ANY, wxRichTextFontNameComboBox::OnCloseup)
#endif
END_EVENT_TABLE()

#if wxCHECK_VERSION(3,0,0)
void wxRichTextFontNameComboBox::OnDropdown(wxCommandEvent& event)
{
    if (event.GetId() == GetId())
    {
        m_inPopup = true;
    }
    event.Skip();
}

void wxRichTextFontNameComboBox::OnCloseup(wxCommandEvent& event)
{
    if (event.GetId() == GetId())
    {
        m_inPopup = false;
    }
    event.Skip();
}
#endif

void wxRichTextFontNameComboBox::DoSetSize(int x, int y,
                           int width, int height,
                           int sizeFlags)
{
    wxComboBox::DoSetSize(x, y, width, height, sizeFlags);
}

#endif
    // wxRICHTEXT_USE_FONT_CHOICE
