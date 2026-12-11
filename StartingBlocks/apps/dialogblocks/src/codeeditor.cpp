/////////////////////////////////////////////////////////////////////////////
// Name:        codeeditor.cpp
// Purpose:     Code editor class
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-25
// RCS-ID:      $Id: codeeditor.cpp,v 1.24 2007/12/21 08:40:39 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/file.h>
#include <wx/wfstream.h>
#include <wx/variant.h>
#include <wx/filename.h>
#include <wx/file.h>
#include <wx/fileconf.h>
#include <wx/fdrepdlg.h>
#include <wx/numdlg.h>

#include "dialogblocks.h"
#include "wbmodule.h"
#include "wbutils.h"
#include "codeeditor.h"
#include "guide/pmproject.h"

#if wbUSE_SNIPPETS
#include "snippets.h"
#include "snippetsdialog.h"
#endif

/*!
 * wbFindReplaceDialog
 */

class wbFindReplaceDialog: public wxFindReplaceDialog
{
public:
    // constructors and destructors
    wbFindReplaceDialog( wxWindow *parent, const wxString& title,
        long style = 0 );
    
    void OnFind(wxFindDialogEvent& event);
    void OnReplace(wxFindDialogEvent& event);
    void OnReplaceAll(wxFindDialogEvent& event);
    void OnClose(wxFindDialogEvent& event);

    bool IsFindReplace() const { return m_isFindReplace; }

    void SetEditorCtrl(wbCodeEditorCtrl* ctrl) { m_codeEditorCtrl = ctrl; }
    wbCodeEditorCtrl* GetEditorCtrl() const { return m_codeEditorCtrl ; }

    static wxFindReplaceData    sm_findData;

private:
    DECLARE_EVENT_TABLE()

    bool m_isFindReplace;
    wbCodeEditorCtrl* m_codeEditorCtrl;
};

/*
 * wbCodeEditorCtrl
 */

IMPLEMENT_CLASS(wbCodeEditorCtrl, wxStyledTextCtrl)
BEGIN_EVENT_TABLE(wbCodeEditorCtrl, wxStyledTextCtrl)
    EVT_STC_CHARADDED (-1, wbCodeEditorCtrl::OnCharAdded)

//    EVT_CHAR(wbCodeEditorCtrl::OnChar)
//    EVT_KEY_DOWN(wbCodeEditorCtrl::OnChar)
    EVT_MENU(wxID_CUT, wbCodeEditorCtrl::OnCut)
    EVT_MENU(wxID_PASTE, wbCodeEditorCtrl::OnPaste)
    EVT_MENU(wxID_COPY, wbCodeEditorCtrl::OnCopy)
    EVT_MENU(wxID_UNDO, wbCodeEditorCtrl::OnUndo)
    EVT_MENU(wxID_REDO, wbCodeEditorCtrl::OnRedo)

    EVT_UPDATE_UI(wxID_CUT, wbCodeEditorCtrl::OnUpdateCut)
    EVT_UPDATE_UI(wxID_COPY, wbCodeEditorCtrl::OnUpdateCopy)
    EVT_UPDATE_UI(wxID_PASTE, wbCodeEditorCtrl::OnUpdatePaste)
    EVT_UPDATE_UI(wxID_UNDO, wbCodeEditorCtrl::OnUpdateUndo)
    EVT_UPDATE_UI(wxID_REDO, wbCodeEditorCtrl::OnUpdateRedo)

    EVT_MENU(pmID_FIND, wbCodeEditorCtrl::OnFind)
    EVT_MENU(pmID_FIND_NEXT, wbCodeEditorCtrl::OnFindNext)
    EVT_MENU(pmID_REPLACE, wbCodeEditorCtrl::OnReplace)
    EVT_MENU(pmID_REPLACE_NEXT, wbCodeEditorCtrl::OnReplaceNext)
    EVT_UPDATE_UI(pmID_FIND, wbCodeEditorCtrl::OnUpdateFind)
    EVT_UPDATE_UI(pmID_FIND_NEXT, wbCodeEditorCtrl::OnUpdateFindNext)
    EVT_UPDATE_UI(pmID_REPLACE, wbCodeEditorCtrl::OnUpdateReplace)
    EVT_UPDATE_UI(pmID_REPLACE_NEXT, wbCodeEditorCtrl::OnUpdateReplaceNext)

    EVT_MENU(pmID_GOTO, wbCodeEditorCtrl::OnGoto)
    EVT_UPDATE_UI(pmID_GOTO, wbCodeEditorCtrl::OnUpdateGoto)

    EVT_STC_UPDATEUI ( wxID_ANY, wbCodeEditorCtrl::OnUpdateUI)

//    EVT_STC_MODIFIED(-1, wbCodeEditorCtrl::OnModified)

#if wbUSE_SNIPPETS
    EVT_MENU(wbID_INSERT_SNIPPET, wbCodeEditorCtrl::OnInsertSnippet)
    EVT_UPDATE_UI(wbID_INSERT_SNIPPET, wbCodeEditorCtrl::OnUpdateInsertSnippet)
#endif

END_EVENT_TABLE()

wxList wbCodeEditorCtrl::sm_editorCtrls;
wbFindReplaceDialog* wbCodeEditorCtrl::sm_findReplaceDialog = NULL;

wbCodeEditorCtrl::wbCodeEditorCtrl(
#if wbUSE_EDITOR_SETTINGS
        const wxString& lang,
#else
        int lang,
#endif
        wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style)
{
    if ((style & wxBORDER_MASK) == wxBORDER_DEFAULT)
        style |= (int) wbGetControlBorderStyle();

    wxStyledTextCtrl::Create(parent, id, pos, size, style);

    UsePopUp(true);
    
    // Far too slow for now, even on a MacBook Pro
    // SetUseAntiAliasing(true);
    
    //SendMsg(SCI_USEPOPUP, 1);

    sm_editorCtrls.Append(this);

    m_loading = false;
    m_replacing = false;
    m_searchStartPos = 0;


#if wbUSE_EDITOR_SETTINGS
    SetLanguage(lang, true);
#else

    // TODO
//    SetWrapMode(wxGetApp().GetSettings().m_wordWrap ? wxSTC_WRAP_WORD : wxSTC_WRAP_NONE);
    SetTabWidth(4);
    SetUseTabs(FALSE);

    // Put line numbers in the margin ( ie the gutter )
    SetMarginType( 0, wxSTC_MARGIN_NUMBER );    
  
    // Format the font of the line numbers, and the margin width    
#ifdef __WXMSW__
    StyleSetSpec( wxSTC_STYLE_LINENUMBER, wxT("size:7,face:Arial,fore:#666666") );
    SetMarginWidth( 0, 18 );
#else
    StyleSetSpec( wxSTC_STYLE_LINENUMBER, wxT("size:9,face:Helvetica") );
    SetMarginWidth( 0, 18 );
#endif

    SetupStyles(lang);
#endif
}

wbCodeEditorCtrl::~wbCodeEditorCtrl()
{
    sm_editorCtrls.DeleteObject(this);
    if (sm_findReplaceDialog && sm_findReplaceDialog->GetEditorCtrl() == this)
    {
        sm_findReplaceDialog->SetEditorCtrl(NULL);
        sm_findReplaceDialog->Close();
        sm_findReplaceDialog = NULL;
    }
    else
    {
        if (sm_editorCtrls.GetCount() == 0 && sm_findReplaceDialog)
        {
            sm_findReplaceDialog->Close();
            sm_findReplaceDialog = NULL;
        }
    }
}


const wxChar s_htmlKeyWords1[] = 
	wxT("a abbr acronym address applet area b base basefont \
bdo big blockquote body br button caption center \
cite code col colgroup dd del dfn dir div dl dt em \
fieldset font form frame frameset h1 h2 h3 h4 h5 h6 \
head hr html i iframe img input ins isindex kbd label \
legend li link map menu meta noframes noscript \
object ol optgroup option p param pre q s samp \
script select small span strike strong style sub sup \
table tbody td textarea tfoot th thead title tr tt u ul \
var xmlns \
abbr accept-charset accept accesskey action align alink \
alt archive axis background bgcolor border \
cellpadding cellspacing char charoff charset checked cite \
class classid clear codebase codetype color cols colspan \
compact content coords \
data datafld dataformatas datapagesize datasrc datetime \
declare defer dir disabled enctype \
face for frame frameborder \
headers height href hreflang hspace http-equiv \
id ismap label lang language link longdesc \
marginwidth marginheight maxlength media method multiple \
name nohref noresize noshade nowrap ");

const wxChar s_htmlKeyWords2[] = 

wxT("object onblur onchange onclick ondblclick onfocus \
onkeydown onkeypress onkeyup onload onmousedown \
onmousemove onmouseover onmouseout onmouseup \
onreset onselect onsubmit onunload \
profile prompt readonly rel rev rows rowspan rules \
scheme scope shape size span src standby start style \
summary tabindex target text title type usemap \
valign value valuetype version vlink vspace width \
text password checkbox radio submit reset \
file hidden image fg bg \
public !doctype xml checkable encoding \
orient orientation sashpos flag resource bitmap centered margins separation packing bitmapsize family weight underlined \
growablerows exstyle pos subclass growablecols vgap hgap usenotebooksizer tooltip \
fields widths help range platform defaultfolder filter defaultfilter htmlcode default ")
    ;

const wxChar s_cppKeyWords[] = 
                    wxT("asm auto bool break case catch char class const \
const_cast continue default delete do double \
dynamic_cast else enum explicit export extern \
false float for friend goto if inline int long \
mutable namespace new operator private protected \
public register reinterpret_cast return short signed \
sizeof static static_cast struct switch template this \
throw true try typedef typeid typename union unsigned \
using virtual void volatile wchar_t while \
BEGIN_EVENT_TABLE END_EVENT_TABLE DECLARE_CLASS IMPLEMENT_CLASS \
EVT_BUTTON EVT_UPDATE_UI EVT_CHOICE EVT_TEXT EVT_COMBOBOX \
EVT_SLIDER EVT_RADIOBOX EVT_RADIOBUTTON EVT_LISTBOX EVT_SPIN EVT_SPINCTRL \
EVT_CHECKLISTBOX EVT_CHECKBOX EVT_TOGGLEBUTTON \
EVT_TREE_SEL_CHANGED EVT_LIST_ITEM_SELECTED \
DECLARE_APP IMPLEMENT_APP EVT_IDLE");

/* THIS IS THE OLD AND OBSOLETE SETUP FUNCTION */
void wbCodeEditorCtrl::SetupStyles(int lang)
{
    
    // TODO
    //    wxFont font = wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT);
    //    wxFont font(wxGetApp().GetSettings().m_editWindowFont);
#ifdef __WXMSW__
    wxFont font(9, wxFONTFAMILY_MODERN, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL);
#else
    wxFont font(12, wxFONTFAMILY_MODERN, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL);
#endif
    
    StyleSetFont(wxSTC_STYLE_DEFAULT, font);
    
    // Clear any current styles.
    StyleClearAll();
    
    if (lang == wbLANG_CPP)
    {
        StyleSetForeground(0,  wxColour(0x80, 0x80, 0x80));
        StyleSetForeground(1,  wxColour(0x00, 0x7f, 0x00));
        //StyleSetForeground(2,  wxColour(0x00, 0x7f, 0x00));
        StyleSetForeground(3,  wxColour(0x7f, 0x7f, 0x7f));
        StyleSetForeground(4,  wxColour(0x00, 0x7f, 0x7f));
        StyleSetForeground(5,  wxColour(0x00, 0x00, 0x7f));
        StyleSetForeground(6,  wxColour(0x7f, 0x00, 0x7f));
        StyleSetForeground(7,  wxColour(0x7f, 0x00, 0x7f));
        StyleSetForeground(8,  wxColour(0x00, 0x7f, 0x7f));
        StyleSetForeground(9,  wxColour(0x7f, 0x7f, 0x7f));
        StyleSetForeground(10, wxColour(0x00, 0x00, 0x00));
        StyleSetForeground(11, wxColour(0x00, 0x00, 0x00));
        StyleSetBold(5,  TRUE);
        StyleSetBold(10, TRUE);
    }
    else
    {
        
        // The rest of these set up certain styles for HTML. See wx/stc/stc.h for the defines:   
        // wxSTC_H_DEFAULT: Normal text, not inside a <>: <tag>style</tag>style<nexttag>
        StyleSetForeground( wxSTC_H_DEFAULT, wxColour( 0x00, 0x00, 0x00 ) ); 
        
        // wxSTC_H_TAG: Tags: <style attribute="value"></style>
        StyleSetForeground( wxSTC_H_TAG,  wxColour( 0x99, 0x00, 0x99 ) );
        StyleSetBold( wxSTC_H_TAG, TRUE );
        
        // wxSTC_H_ATTRIBUTE: Attributes: <tag style="value">    
        StyleSetForeground( wxSTC_H_ATTRIBUTE, wxColour( 0xff, 0x00, 0x00 ) );
        StyleSetBold( wxSTC_H_ATTRIBUTE, TRUE );  
        
        // wxSTC_H_NUMBER: Unquoted attribute numerical values: <tag attribute=style>
        StyleSetForeground( wxSTC_H_NUMBER, wxColour( 0x00, 0x00, 0xff ) );
        
        // wxSTC_H_DOUBLESTRING: Doubled quoted attribute values: <tag attribute="style">
        StyleSetForeground( wxSTC_H_DOUBLESTRING, wxColour( 0x00, 0x00, 0xff ) );
        
        // wxSTC_H_SINGLESTRING: Single quoted attribute values: <tag attribute='style'>
        StyleSetForeground( wxSTC_H_SINGLESTRING,  wxColour( 0x00, 0x00, 0xff ) );
        
        // wxSTC_H_OTHER: Equal signs (=) between paramters and values: <tag attributestylevalue>
        StyleSetForeground( wxSTC_H_OTHER, wxColour( 0xff, 0x00, 0x00 ) );
        
        // wxSTC_H_COMMENT: HTML comments (also colors the <!--- and --->): <!--- style --->
        StyleSetForeground( wxSTC_H_COMMENT, wxColour( 0x99, 0x99, 0x99 ) );
        StyleSetItalic( wxSTC_H_COMMENT, TRUE );
        
        // wxSTC_H_ENTITY: Entities, such as &amp; or &nbsp;
        StyleSetForeground( wxSTC_H_ENTITY, wxColour( 0x00, 0x00, 0x00 ) );
        StyleSetItalic( wxSTC_H_ENTITY, TRUE );
        StyleSetBold( wxSTC_H_ENTITY, TRUE );  
    }
    
    // Set the forecolor and backcolor for text currently wiped and selected 
    // with mouse. Fits in best with OS as a whole if use the OS system colors.
    SetSelForeground( TRUE, 
        wxSystemSettings::GetColour( wxSYS_COLOUR_HIGHLIGHTTEXT ) );
    SetSelBackground( TRUE, 
        wxSystemSettings::GetColour( wxSYS_COLOUR_HIGHLIGHT ) );
    
    // Put line numbers in the margin ( ie the gutter )
    SetMarginType( 0, wxSTC_MARGIN_NUMBER );    
    
    // Format the font of the line numbers, and the margin width    
#ifdef __WXMSW__
    StyleSetSpec( wxSTC_STYLE_LINENUMBER, wxT("size:7,face:Arial,fore:#666666") );
    SetMarginWidth( 0, 18 );
#else
    StyleSetSpec( wxSTC_STYLE_LINENUMBER, wxT("size:9,face:Helvetica") );
    SetMarginWidth( 0, 18 );
#endif
    
    EmptyUndoBuffer();
    
    if (lang == wbLANG_CPP)
    {
        SetLexer(wxSTC_LEX_CPP);
        SetKeyWords(0, s_cppKeyWords);
    }
    else
    {
        SetLexer(wxSTC_LEX_HTML);
        SetKeyWords(0, wxString(s_htmlKeyWords1) + s_htmlKeyWords2);
    }
    
    
    SetHelpText(_("Edit your code here."));
}

#if wbUSE_EDITOR_SETTINGS
/// Sets the current language
bool wbCodeEditorCtrl::SetLanguage(const wxString& language, bool applyStyles)
{
    m_language = language;
    if (applyStyles)
    {
#if wbUSE_EDITOR_SETTINGS
        ApplySettings(wxGetApp().GetEditorSettings());
#endif
    }
    return true;
}

/// Applies editor settings to this control
bool wbCodeEditorCtrl::ApplySettings(const wbEditorSettings& settings)
{
    wbEditorLanguage* lang = settings.FindLanguage(m_language);

    // Global settings
    // default font for all styles
    SetViewEOL (settings.GetGlobalSettings().m_enableDisplayEOL);
    
    SetIndentationGuides (settings.GetGlobalSettings().m_enableIndentGuide);

    // Format the font of the line numbers, and the margin width    
    SetMarginType (0, wxSTC_MARGIN_NUMBER);

    SetOvertype (settings.GetGlobalSettings().m_initialOverType);
    SetEdgeMode (settings.GetGlobalSettings().m_enableLongLineMarkers ? wxSTC_EDGE_LINE: wxSTC_EDGE_NONE);

    wxString faceName = settings.GetGlobalSettings().m_faceName;
    int family = wxTELETYPE;
    int pointSize = settings.GetGlobalSettings().m_pointSize;

    if (lang)
    {
        SetViewWhiteSpace (lang->m_showWhiteSpace ? wxSTC_WS_VISIBLEALWAYS: wxSTC_WS_INVISIBLE);
        SetReadOnly (lang->m_readOnly);
        SetWrapMode (lang->m_wordWrap ? wxSTC_WRAP_WORD: wxSTC_WRAP_NONE);

        faceName = lang->m_faceName;
        pointSize = lang->m_pointSize;
    }
    else
    {
        SetViewWhiteSpace (settings.GetGlobalSettings().m_enableShowWhiteSpace? wxSTC_WS_VISIBLEALWAYS: wxSTC_WS_INVISIBLE);
        SetReadOnly (false);
        SetWrapMode (settings.GetGlobalSettings().m_initialWrapMode ? wxSTC_WRAP_WORD: wxSTC_WRAP_NONE);
    }


    if (!faceName.IsEmpty())
        family = wxDEFAULT;
    wxFont font(pointSize, (wxFontFamily) family, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, faceName);
    StyleSetFont (wxSTC_STYLE_DEFAULT, font);

    StyleSetForeground (wxSTC_STYLE_DEFAULT, wxColour (wxT("BLACK")));
    StyleSetBackground (wxSTC_STYLE_DEFAULT, wxColour (wxT("WHITE")));

    // This should be called _after_ we've set the default.
    StyleClearAll();

    bool showLineNumbers = settings.GetGlobalSettings().m_enableShowLineNumbers;
    if (lang)
        showLineNumbers = lang->m_showLineNumbers ;

    SetMarginWidth (0,
            showLineNumbers? settings.GetGlobalSettings().m_marginWidth: 0);

    SetMarginWidth (1,0);
    
    // set margin as unused
    SetMarginType (2, wxSTC_MARGIN_SYMBOL);
    SetMarginWidth (2, 4); // 4 pixels
    SetMarginSensitive (2, false);

    StyleSetForeground (wxSTC_STYLE_LINENUMBER, wxColour (wxT("GREY")));
    StyleSetForeground(wxSTC_STYLE_INDENTGUIDE, wxColour (wxT("GREY")));

    // A small white margin if no line numbers, or use the default colour otherwise.
    if (!showLineNumbers)
        StyleSetBackground (wxSTC_STYLE_LINENUMBER, wxColour (wxT("WHITE")));

    // set visibility
    SetVisiblePolicy (wxSTC_VISIBLE_STRICT|wxSTC_VISIBLE_SLOP, 1);
    SetXCaretPolicy (wxSTC_CARET_EVEN|wxSTC_VISIBLE_STRICT|wxSTC_CARET_SLOP, 1);
    SetYCaretPolicy (wxSTC_CARET_EVEN|wxSTC_VISIBLE_STRICT|wxSTC_CARET_SLOP, 1);

#if 0
    // markers
    MarkerDefine (MARKER_BOOKMARK,             wxSTC_MARK_CIRCLE,    "BLACK", "WHITE");
    MarkerDefine (wxSTC_MARKNUM_FOLDER,        wxSTC_MARK_DOTDOTDOT, "BLACK", "BLACK");
    MarkerDefine (wxSTC_MARKNUM_FOLDEROPEN,    wxSTC_MARK_ARROWDOWN, "BLACK", "BLACK");
    MarkerDefine (wxSTC_MARKNUM_FOLDERSUB,     wxSTC_MARK_EMPTY,     "BLACK", "BLACK");
    MarkerDefine (wxSTC_MARKNUM_FOLDEREND,     wxSTC_MARK_DOTDOTDOT, "BLACK", "WHITE");
    MarkerDefine (wxSTC_MARKNUM_FOLDEROPENMID, wxSTC_MARK_ARROWDOWN, "BLACK", "WHITE");
    MarkerDefine (wxSTC_MARKNUM_FOLDERMIDTAIL, wxSTC_MARK_EMPTY,     "BLACK", "BLACK");
    MarkerDefine (wxSTC_MARKNUM_FOLDERTAIL,    wxSTC_MARK_EMPTY,     "BLACK", "BLACK");
#endif

    // TODO
#if 0
    // clear wrong default keys
    CmdKeyClear (wxSTC_KEY_TAB, 0);
    CmdKeyClear (wxSTC_KEY_TAB, wxSTC_SCMOD_SHIFT);
    CmdKeyClear ('A', wxSTC_SCMOD_CTRL);
//?    CmdKeyClear ('C', wxSTC_SCMOD_CTRL);
    CmdKeyClear ('D', wxSTC_SCMOD_CTRL);
    CmdKeyClear ('D', wxSTC_SCMOD_SHIFT | wxSTC_SCMOD_CTRL);
    CmdKeyClear ('D', wxSTC_SCMOD_CTRL);
    CmdKeyClear ('D', wxSTC_SCMOD_SHIFT | wxSTC_SCMOD_CTRL);
    CmdKeyClear ('D', wxSTC_SCMOD_CTRL);
    CmdKeyClear ('D', wxSTC_SCMOD_SHIFT | wxSTC_SCMOD_CTRL);
    CmdKeyClear ('L', wxSTC_SCMOD_CTRL);
    CmdKeyClear ('L', wxSTC_SCMOD_SHIFT | wxSTC_SCMOD_CTRL);
    CmdKeyClear ('T', wxSTC_SCMOD_CTRL);
    CmdKeyClear ('T', wxSTC_SCMOD_SHIFT | wxSTC_SCMOD_CTRL);
    CmdKeyClear ('U', wxSTC_SCMOD_CTRL);
    CmdKeyClear ('U', wxSTC_SCMOD_SHIFT | wxSTC_SCMOD_CTRL);
//?    CmdKeyClear ('V', wxSTC_SCMOD_CTRL);
//?    CmdKeyClear ('X', wxSTC_SCMOD_CTRL);
    CmdKeyClear ('Y', wxSTC_SCMOD_CTRL);
//?    CmdKeyClear ('Z', wxSTC_SCMOD_CTRL);
#endif

    // miscelaneous
    SetLayoutCache (wxSTC_CACHE_PAGE);
    SetBufferedDraw (1);
    SetModEventMask (wxSTC_MOD_BEFOREDELETE |wxSTC_MOD_DELETETEXT |
                     wxSTC_MOD_INSERTTEXT | wxSTC_PERFORMED_USER |
                     wxSTC_PERFORMED_UNDO | wxSTC_PERFORMED_REDO |
                     wxSTC_MOD_CHANGESTYLE);

    if (lang)
    {
        // set language and lexer
        SetLexer (lang->m_lexer);
        if (
	    // These symbols not available on 2.7.0 apparently
#if 0
            (lang->m_lexer == wxSTC_LEX_ASP) ||
            (lang->m_lexer == wxSTC_LEX_PHP) ||
#endif
            (lang->m_lexer == wxSTC_LEX_HTML) ||
            (lang->m_lexer == wxSTC_LEX_XML))
        {
            SetStyleBits (7);
        }
        else
        {
            SetStyleBits (5);
        }

        wbEditorStyle* defaultStyle = settings.FindStyle(wxT("Default"));
        if (defaultStyle)
        {
            StyleSetForeground (wxSTC_STYLE_DEFAULT, wxColour (defaultStyle->m_foregroundColour));
            StyleSetBackground (wxSTC_STYLE_DEFAULT, wxColour (defaultStyle->m_backgroundColour));

            SetCaretForeground(wxColour (defaultStyle->m_foregroundColour));
        }

        wbEditorStyle* selectionStyle = settings.FindStyle(wxT("Selection"));
        if (selectionStyle)
        {
            SetSelForeground( TRUE, wxColour(selectionStyle->m_foregroundColour) );
            SetSelBackground( TRUE, wxColour(selectionStyle->m_backgroundColour) );
        }

        wbEditorStyle* braceHighlightStyle = settings.FindStyle(wxT("Brace highlight"));
        if (braceHighlightStyle)
        {
            StyleSetForeground (wxSTC_STYLE_BRACELIGHT, wxColour (braceHighlightStyle->m_foregroundColour));
            StyleSetBackground (wxSTC_STYLE_BRACELIGHT, wxColour (braceHighlightStyle->m_backgroundColour));
        }
        wbEditorStyle* braceBadHighlightStyle = settings.FindStyle(wxT("Brace mismatch"));
        if (braceBadHighlightStyle)
        {
            StyleSetForeground (wxSTC_STYLE_BRACEBAD, wxColour (braceBadHighlightStyle->m_foregroundColour));
            StyleSetBackground (wxSTC_STYLE_BRACEBAD, wxColour (braceBadHighlightStyle->m_backgroundColour));
        }
        wbEditorStyle* marginStyle = settings.FindStyle(wxT("Margin"));
        if (marginStyle)
        {
            StyleSetForeground (wxSTC_STYLE_LINENUMBER, wxColour (marginStyle->m_foregroundColour));
            StyleSetBackground (wxSTC_STYLE_LINENUMBER, wxColour (marginStyle->m_backgroundColour));

            if (!showLineNumbers)
                StyleSetBackground (wxSTC_STYLE_LINENUMBER, wxColour (wxT("WHITE")));
        }
        
        // initialize settings
        if (lang->m_enableSyntaxHighlighting)
        {
            // Keyword indices don't correspond to style indices:
            // they have their own numbering.
            int keywordNumber = 0;

            // Look at the list of styles relevant to this
            // language, and retrieve the style settings.
            size_t i;
            for (i = 0; i < lang->GetCount(); i++)
            {
                wbEditorStyleInfo* info = lang->GetStyle(i);
                wbEditorStyle* style = settings.FindStyle(info->m_name);

                if (style)
                {
                    wxString styleFaceName = style->m_faceName;
                    int stylePointSize = style->m_fontSize;
                    if (!styleFaceName.IsEmpty() || stylePointSize > 0)
                    {
                        if (stylePointSize <= 0)
                            stylePointSize = lang->m_pointSize;
                        if (styleFaceName.IsEmpty())
                            styleFaceName = lang->m_faceName;
                        int styleFamily = wxTELETYPE;
                        if (!styleFaceName.IsEmpty())
                            styleFamily = wxDEFAULT;

                        wxFont styleFont(stylePointSize, (wxFontFamily) styleFamily, (wxFontStyle) wxFONTSTYLE_NORMAL, (wxFontWeight) wxFONTWEIGHT_NORMAL, false, styleFaceName);
                        StyleSetFont(i, styleFont);
                    }
                    else
                        StyleSetFont(i, font); // No change: use global font

                    if (!style->m_backgroundColour.IsEmpty())
                    {
                        wxString strCol(style->m_backgroundColour);
                        wxColour col(style->GetColour(strCol));
                        if (col.Ok())
                        {
                            StyleSetBackground(i, col);
                        }
#ifdef __WXDEBUG__
                        else
                        {
                            wxLogDebug(wxT("Background colour %s not found."), (const wxChar*) strCol);
                        }
#endif
                    }
                    if (!style->m_foregroundColour.IsEmpty())
                    {
                        wxString strCol(style->m_foregroundColour);
                        wxColour col(style->GetColour(strCol));
                        if (col.Ok())
                        {
                            StyleSetForeground(i, col);
                        }
#ifdef __WXDEBUG__
                        else
                        {
                            wxLogDebug(wxT("Foreground colour %s not found."), (const wxChar*) strCol);
                        }
#endif
                    }
                    
                    StyleSetBold(i, (style->m_fontStyle & wbFONT_STYLE_BOLD) > 0);
                    StyleSetItalic(i, (style->m_fontStyle & wbFONT_STYLE_ITALIC) > 0);
                    StyleSetUnderline(i, (style->m_fontStyle & wbFONT_STYLE_UNDERLINE) > 0);
                    StyleSetVisible(i, (style->m_fontStyle & wbFONT_STYLE_HIDDEN) == 0);
                    
                    int letterCase = wxSTC_CASE_MIXED;
                    if (style->m_fontStyle & wbFONT_STYLE_UPPERCASE)
                        letterCase = wxSTC_CASE_UPPER;
                    else if (style->m_fontStyle & wbFONT_STYLE_LOWERCASE)
                        letterCase = wxSTC_CASE_LOWER;
                    StyleSetCase (i, letterCase);
                    
                    if (!info->m_words.IsEmpty())
                    {
                        SetKeyWords(keywordNumber, info->m_words);
                        keywordNumber ++;
                    }
                }
            }
        }
        else // No highlighting, but reset all colours
        {
            wbEditorStyle* defaultStyle = settings.FindStyle(wxT("Default"));
            if (defaultStyle)
            {
                StyleSetForeground (wxSTC_STYLE_DEFAULT, wxColour (defaultStyle->m_foregroundColour));
                StyleSetBackground (wxSTC_STYLE_DEFAULT, wxColour (defaultStyle->m_backgroundColour));
                
                SetCaretForeground(wxColour (defaultStyle->m_foregroundColour));
                
                size_t i;
                for (i = 0; i < lang->GetCount(); i++)
                {
                    StyleSetBackground(i, wxColour(defaultStyle->m_backgroundColour));
                    StyleSetForeground(i, wxColour(defaultStyle->m_foregroundColour));
#if 0                    
                    StyleSetBold(i, (style->m_fontStyle & wbFONT_STYLE_BOLD) > 0);
                    StyleSetItalic(i, (style->m_fontStyle & wbFONT_STYLE_ITALIC) > 0);
                    StyleSetUnderline(i, (style->m_fontStyle & wbFONT_STYLE_UNDERLINE) > 0);
                    StyleSetVisible(i, (style->m_fontStyle & wbFONT_STYLE_HIDDEN) == 0);
                    
                    int letterCase = wxSTC_CASE_MIXED;
                    if (style->m_fontStyle & wbFONT_STYLE_UPPERCASE)
                        letterCase = wxSTC_CASE_UPPER;
                    else if (style->m_fontStyle & wbFONT_STYLE_LOWERCASE)
                        letterCase = wxSTC_CASE_LOWER;
                    StyleSetCase (i, letterCase);
#endif
                }
            }
        }
#if 0        
        // set margin as unused
        SetMarginType (m_DividerID, wxSTC_MARGIN_SYMBOL);
        SetMarginWidth (m_DividerID, m_DividerMargin);
        SetMarginSensitive (m_DividerID, false);
        
        // folding
        SetMarginType (m_FoldingID, wxSTC_MARGIN_SYMBOL);
        SetMarginMask (m_FoldingID, wxSTC_MASK_FOLDERS | (1 << MARKER_BOOKMARK));
        StyleSetBackground (m_FoldingID, wxColour ("WHITE"));
        SetMarginWidth (m_FoldingID, 0);
        SetMarginSensitive (m_FoldingID, false);
        if (g_CommonPrefs.foldEnable) {
            SetMarginWidth (m_FoldingID, cur->folds != 0? m_FoldingMargin: 0);
            SetMarginSensitive (m_FoldingID, cur->folds != 0);
            SetProperty ("fold", cur->folds != 0? "1": "0");
            SetProperty ("fold.comment",
                (cur->folds & mySTC_FOLD_COMMENT) > 0? "1": "0");
            SetProperty ("fold.compact",
                (cur->folds & mySTC_FOLD_COMPACT) > 0? "1": "0");
            SetProperty ("fold.preprocessor",
                (cur->folds & mySTC_FOLD_PREPROC) > 0? "1": "0");
            SetProperty ("fold.html",
                (cur->folds & mySTC_FOLD_HTML) > 0? "1": "0");
            SetProperty ("fold.html.preprocessor",
                (cur->folds & mySTC_FOLD_HTMLPREP) > 0? "1": "0");
            SetProperty ("fold.comment.python",
                (cur->folds & mySTC_FOLD_COMMENTPY) > 0? "1": "0");
            SetProperty ("fold.quotes.python",
                (cur->folds & mySTC_FOLD_QUOTESPY) > 0? "1": "0");
        }
        SetFoldFlags (wxSTC_FOLDFLAG_LINEBEFORE_CONTRACTED |
            wxSTC_FOLDFLAG_LINEAFTER_CONTRACTED |
            m_foldLevel);
#endif

        // set spaces and indention
        SetTabWidth(lang->m_tabWidth);

        SetUseTabs (lang->m_useTabs);
        SetTabIndents (true);
        SetBackSpaceUnIndents (true);
        // SetIndent (settings.GetGlobalSettings().m_enableIndent ? lang->m_indentSize: 0);
        SetIndent (lang->m_autoIndent ? lang->m_indentSize: 0);
        
        // SetEdgeColumn (cur->longln);
        
        return true;
    }
    else
        return false;
}

/// Apply settings to all instances of this class
bool wbCodeEditorCtrl::ApplySettingsGlobally(const wbEditorSettings& settings)
{
    wxObjectList::compatibility_iterator node = GetEditorCtrls().GetFirst();
    while (node)
    {
        wbCodeEditorCtrl* ctrl = (wbCodeEditorCtrl*) node->GetData();
        ctrl->ApplySettings(settings);
        node = node->GetNext();
    }

    return true;
}

#endif

void wbCodeEditorCtrl::OnCharAdded (wxStyledTextEvent &event)
{
    bool autoIndent = wxGetApp().GetEditorSettings().GetGlobalSettings().m_enableIndent;
    bool useTabs = false;
    wbEditorLanguage* lang = wxGetApp().GetEditorSettings().FindLanguage(GetLanguage());
    if (lang)
    {
        autoIndent = lang->m_autoIndent;
        useTabs = lang->m_useTabs;
    }

    OnModify();

    if (m_loading) return; // do nothing during loading

    if (!autoIndent)
        return;

    char chr = event.GetKey();
    int currentLine = GetCurrentLine();
    // Change this if support for mac files with \r is needed
    if (chr == wxT('\n'))
    {
        int lineInd = 0;
        if (currentLine > 0) {
            lineInd = GetLineIndentation(currentLine - 1);
        }
        if (lineInd == 0) return;
        SetLineIndentation (currentLine, lineInd);

        // indentation is in spaces, don't go too far
        int inc = useTabs ? 1 : lineInd;
        GotoPos(PositionFromLine (currentLine) + inc);
    }
}


/*
void wbCodeEditorCtrl::OnChar(wxKeyEvent& event)
{
    GetView()->GetDocument()->SetModified(TRUE);

    event.Skip();
}
*/

void wbCodeEditorCtrl::OnPaste(wxCommandEvent& event)
{
    if (CanPaste())
    {
        Paste();
//        GetView()->GetDocument()->SetModified(TRUE);
    }
}

void wbCodeEditorCtrl::OnCut(wxCommandEvent& event)
{
    if (CanCut())
    {
        Cut();
//        GetView()->GetDocument()->SetModified(TRUE);
    }
}

void wbCodeEditorCtrl::OnCopy(wxCommandEvent& WXUNUSED(event))
{
    Copy();
}

void wbCodeEditorCtrl::OnUndo(wxCommandEvent& WXUNUSED(event))
{
    Undo();
}

void wbCodeEditorCtrl::OnRedo(wxCommandEvent& WXUNUSED(event))
{
    Redo();
}

void wbCodeEditorCtrl::OnUpdateCut(wxUpdateUIEvent& event)
{
    event.Enable( CanCut() );
}

void wbCodeEditorCtrl::OnUpdateCopy(wxUpdateUIEvent& event)
{
    event.Enable( CanCopy() );
}

void wbCodeEditorCtrl::OnUpdatePaste(wxUpdateUIEvent& event)
{
    // Takes too long on GTK+
#ifdef __WXGTK__
    event.Enable( true );
#else
    event.Enable( CanPaste() );
#endif
}

void wbCodeEditorCtrl::OnUpdateUndo(wxUpdateUIEvent& event)
{
    event.Enable( CanUndo() );
}

void wbCodeEditorCtrl::OnUpdateRedo(wxUpdateUIEvent& event)
{
    event.Enable( CanRedo() );
}

#if 0
void wbCodeEditorCtrl::OnModified(wxStyledTextEvent& event)
{
#if 0
    pmViewContainerWindow* parent = (pmViewContainerWindow*) GetParent();
    if (parent->GetView() && parent->GetView()->GetDocument())
        parent->GetView()->GetDocument()->SetModified(TRUE);
#endif
    event.Skip();
}
#endif

void wbCodeEditorCtrl::SetValue(const wxString& value)
{
    m_loading = true;

    ClearAll();
    AddText(value);
    EmptyUndoBuffer();

    m_loading = false;
}

wxString wbCodeEditorCtrl::GetValue()
{
    int lastPos = wxMax(0, GetLineEndPosition(GetLineCount()));
#if !wxCHECK_VERSION(3,0,0)
    // Causes garbage to be returned on wxWidgets 3+, but is necessary
    // for 2.8
    if (lastPos > 0)
        lastPos ++;
#endif

    return GetTextRange(0, lastPos);
}

void wbCodeEditorCtrl::SetInsertionPoint(long i)
{
    GotoPos(i);
}

long wbCodeEditorCtrl::GetLastPosition()
{
    return GetLineEndPosition(GetLineCount());
}

wxString wbCodeEditorCtrl::GetRange(long start, long end)
{
    return GetTextRange(start, end);
}

void wbCodeEditorCtrl::ShowPosition(long pos)
{
    int line = LineFromPosition(pos);

    // Which is right?
    EnsureVisible(line);
    // GotoLine(line);
}

void wbCodeEditorCtrl::Replace(long from, long to, const wxString& value)
{
    BeginUndoAction();
    SetSelection(from, to);
    ReplaceSelection(value);
    EndUndoAction();
}

long wbCodeEditorCtrl::GetInsertionPoint()
{
    return GetCurrentPos();
}

void wbCodeEditorCtrl::GetSelection(long* from, long* to)
{
    *from = GetSelectionStart();
    *to = GetSelectionEnd();
}

bool wbCodeEditorCtrl::LoadFile(const wxString& filename, const wxString& encoding)
{
    // give it some text to play with
    wxFile file(filename);
    if (!file.IsOpened())
        return FALSE;

    m_loading = true;

    wxString str;

	int len = file.Length();

    char* buf = new char[len + 1];
    file.Read(buf, len);
    buf[len] = 0;

	wbDoEncodingConversion(buf, len, encoding, str, filename);

    delete[] buf;

    ClearAll();
    InsertText(0, str);
    EmptyUndoBuffer();

    m_loading = false;

    return TRUE;
}

/// Saves the file.
bool wbCodeEditorCtrl::SaveFile(const wxString& filename, const wxString& WXUNUSED(projectFilename), const wxString& encoding)
{
    wxString str = GetValue();
    if (!filename.IsEmpty())
    {
        if (wbWriteText(filename, str, pmGetProjectManager().GetSelectedProject(), encoding))
        {
            SetSavePoint();
            return true;
        }
        else
            return false;
    }
    else
        return false;
}

bool wbCodeEditorCtrl::CanCut()
{
    return (GetSelectionStart() != GetSelectionEnd());
}

bool wbCodeEditorCtrl::CanCopy()
{
    return (GetSelectionStart() != GetSelectionEnd());
}

bool wbCodeEditorCtrl::IsModified() 
{
    return GetModify();
}

void wbCodeEditorCtrl::DiscardEdits()
{
    EmptyUndoBuffer();
}

int wbCodeEditorCtrl::GetNumberOfLines() 
{
    return GetLineCount();
}

void wbCodeEditorCtrl::DoFindReplace(bool findReplace)
{
    m_searchStartPos = GetCurrentPos();
    SetTargetStart(m_searchStartPos);
    SetTargetEnd(m_searchStartPos);

    wbFindReplaceDialog* dialog = sm_findReplaceDialog;
    if (dialog)
    {
        bool findReplaceExisting = dialog->IsFindReplace();
        if (findReplaceExisting != findReplace)
        {
            dialog->Destroy();
            sm_findReplaceDialog = NULL;
            dialog = NULL;
        }
        else
        {
            dialog->SetEditorCtrl(this);
            dialog->Show(true);
            dialog->Raise();
        }
    }

    if (!dialog)
    {
        int style = wxFR_NOUPDOWN;
        wxString caption(_("Find text"));
        if (findReplace)
        {
            style = wxFR_REPLACEDIALOG;
            caption = _("Find and replace text");
        }
        int flags = wxFR_DOWN;

        if (wxGetApp().GetEditorSettings().GetGlobalSettings().m_findWholeWords)
            flags|=wxFR_WHOLEWORD;
        if (wxGetApp().GetEditorSettings().GetGlobalSettings().m_findMatchCase)
            flags|=wxFR_MATCHCASE;

        wbFindReplaceDialog::sm_findData.SetFlags(flags);
        if (GetSelectionEnd()-GetSelectionStart() > 0)
            wbFindReplaceDialog::sm_findData.SetFindString (GetSelectedText());

        dialog = new wbFindReplaceDialog(wxGetApp().GetTopWindow(), caption, style);
        dialog->SetEditorCtrl(this);
        dialog->Show(TRUE);
        sm_findReplaceDialog = dialog;
    }
}

void wbCodeEditorCtrl::OnFind(wxCommandEvent& event)
{
    DoFindReplace(false);
}

void wbCodeEditorCtrl::OnFindNext(wxCommandEvent& event)
{
}

void wbCodeEditorCtrl::OnReplace(wxCommandEvent& event)
{
    DoFindReplace(true);
}

void wbCodeEditorCtrl::OnReplaceNext(wxCommandEvent& event)
{
}

void wbCodeEditorCtrl::OnUpdateFind(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void wbCodeEditorCtrl::OnUpdateFindNext(wxUpdateUIEvent& event)
{
}

void wbCodeEditorCtrl::OnUpdateReplace(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void wbCodeEditorCtrl::OnUpdateReplaceNext(wxUpdateUIEvent& event)
{
}

int wbCodeEditorCtrl::FindString (const wxString &str, int flags, bool down)
{
    bool first;
    if (down)
    {
        SetTargetStart (GetTargetEnd());
        first = m_searchStartPos <= GetTargetEnd();
        if (first)
        {
            SetTargetEnd (GetLength() - 1);
        }
        else
        {
            SetTargetEnd (m_searchStartPos);
        }
    }
    else
    {
        SetTargetStart (GetTargetStart());
        first = m_searchStartPos >= GetTargetStart();
        if (first)
        {
            SetTargetEnd (0);
        }
        else
        {
            SetTargetEnd (m_searchStartPos);
        }
    }

#if 0
    // set flags
    int findFlags = 0;
    if ((flags & myFR_MATCHCASE) > 0) findFlags |= wxSTC_FIND_MATCHCASE;
    if ((flags & myFR_WHOLEWORD) > 0) findFlags |= wxSTC_FIND_WHOLEWORD;
    if ((flags & myFR_FINDREGEX) > 0) findFlags |= wxSTC_FIND_REGEXP;
#endif
    SetSearchFlags (flags);

    // search string
    int pos = SearchInTarget (str);
    if (pos >= 0) return pos;

    // search the rest if any
    if (down && first)
    {
        SetTargetStart (0);
        SetTargetEnd (m_searchStartPos);
    }
    else if (!down && first)
    {
        SetTargetStart (GetLength() - 1);
        SetTargetEnd (m_searchStartPos);
    }
    else
    {
        return pos;
    }
    return pos = SearchInTarget (str);
}

void wbCodeEditorCtrl::OnGoto(wxCommandEvent& event)
{
    static int s_lastNumber = 1;
    wxWindow* parent = this;
    while (parent && !parent->IsKindOf(CLASSINFO(wxDialog)) && !parent->IsKindOf(CLASSINFO(wxFrame)))
        parent = parent->GetParent();

    long line = wxGetNumberFromUser(_("Please enter a line number."), _("Line: "), _("Go to line"),
        s_lastNumber, 1, 999999, parent);
    if (line > 0)
    {
        s_lastNumber = line;
        GotoLine (line - 1);
        line = GetCurrentLine() - (GetFirstVisibleLine()+2);
        if (line > 0)
            LineScroll (0, line);            
    }
}

void wbCodeEditorCtrl::OnUpdateGoto(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void wbCodeEditorCtrl::OnUpdateUI(wxStyledTextEvent &event)
{
    //wxString blah(event.GetText() );
    //wxMessageBox(blah);
    int p = GetCurrentPos();
    char brace = (char) GetCharAt(p);
    if ( (brace ==  '(') || (brace == ')') || (brace == '[') || (brace == ']') || (brace == '{') || (brace == '}')   )
    {
        wxString message;
        int pos = p;
        message << pos;
        //wxMessageBox(message);
        int match = BraceMatch(pos);
        if (match == wxSTC_INVALID_POSITION)
            BraceBadLight(pos);
        else
            BraceHighlight(pos, match);
    }
    else if (p>0){
        p--;
        brace = (char) GetCharAt(p);
        if ( (brace ==  '(') || (brace == ')') || (brace == '[') ||  (brace == ']') || (brace == '{') || (brace == '}')   )
        {
            wxString message;
            int pos = p;
            message << pos;
            //wxMessageBox(message);
            int match = BraceMatch(pos);
            if (match == wxSTC_INVALID_POSITION)
                BraceBadLight(pos);
            else
                BraceHighlight(pos, match);
        }
    }
   
}

#if wbUSE_SNIPPETS
void wbCodeEditorCtrl::OnInsertSnippet(wxCommandEvent& event)
{
    if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_SNIPPETS))
        return;

    wbSnippetsDialog dialog(wxGetTopLevelParent(this));
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString code = dialog.GetCodeText();
        pmProject* project = pmGetProjectManager().GetSelectedProject();
        if (project)
        {
            wbDialogModuleClientData* clientData = wxDynamicCast(project->GetClientData(CLASSINFO(wbDialogModule)), wbDialogModuleClientData);
            if (clientData && !clientData->m_useTabs)
            {
                wxString indent;
                indent.Pad(clientData->m_indentSize);
                code.Replace(wxT("\t"), indent);
            }
        }

        if (!code.IsEmpty())
        {
            AddText(code);

            if (dialog.ShouldInsertIncludeFile() && !dialog.GetIncludeFile().IsEmpty())
            {
                InsertIncludeDirective(dialog.GetIncludeFile());
            }
        }
    }
}

void wbCodeEditorCtrl::OnUpdateInsertSnippet(wxUpdateUIEvent& event)
{
    // TODO: make dependent on current version
    event.Enable(true);
}
#endif

// Inserts the given include directive into an appropriate place
// in the code
bool wbCodeEditorCtrl::InsertIncludeDirective(const wxString& include)
{
    wxString includeWithQuotes(include);
    includeWithQuotes.Replace(wxT("<"), wxT("\""));
    includeWithQuotes.Replace(wxT(">"), wxT("\""));

    wxString includeWithBrackets(include);
    includeWithBrackets.Replace(wxT(" \""), wxT(" <"));
    includeWithBrackets.Replace(wxT("\""), wxT(">"));

    bool canInsertInclude = true;
    long lastIncludeLine = -1;
    long lineCount = GetLineCount();
    long i;
    for (i = 0; i < lineCount; i++)
    {
        wxString line = GetLine(i);
        if (line.Find(wxT("#include")) != wxNOT_FOUND)
        {
            lastIncludeLine = i;

            if ((line.Find(includeWithQuotes) != wxNOT_FOUND) ||
                (line.Find(includeWithBrackets) != wxNOT_FOUND))
            {
                // Already there, so don't insert again.
                canInsertInclude = false;
                break;
            }
        }
    }

    if (canInsertInclude)
    {
        int currentPosition = GetCurrentPos();
        int pos = PositionFromLine(lastIncludeLine+1);
        SetCurrentPos(pos);
        AddText(include + wxT("\n"));

        if (currentPosition > pos)
            currentPosition += (include.Length()+1);
        SetSelectionStart(currentPosition); // trying to avoid selecting text from last position
        SetCurrentPos(currentPosition);
        EnsureCaretVisible();

        return true;
    }
    else
        return false;
}

/*!
 * wbEditorSettings
 */

wbEditorSettings::wbEditorSettings()
{
}

/// Initialise all
void wbEditorSettings::Initialise()
{
#if 1
    {
        // More accurately estimate the line number width
#ifdef __WXMSW__
        wxFont font(10, wxFONTFAMILY_TELETYPE, wxFONTWEIGHT_NORMAL, wxFONTWEIGHT_NORMAL, false, wxT("Courier New"));
#else
        wxFont font(10, wxFONTFAMILY_TELETYPE, wxFONTWEIGHT_NORMAL, wxFONTWEIGHT_NORMAL, false, wxT("Courier"));
#endif
        wxScreenDC dc;
        dc.SetFont(font);
        wxCoord x, y;
        dc.GetTextExtent(wxT("88888"), &x, &y);
        m_globalSettings.m_marginWidth = wxMax(42, x + 4);
    }
#endif

    InitialiseStyles();
    InitialiseLanguages();
}

/// Initialise styles
void wbEditorSettings::InitialiseStyles()
{
    m_styles.InitialiseStyles();
}

// C++
const wxChar* CppWordList1 =
    _T("asm auto bool break case catch char class const const_cast \
continue default delete do double dynamic_cast else enum explicit \
export extern false float for friend goto if inline int long \
mutable namespace new operator private protected public register \
reinterpret_cast return short signed sizeof static static_cast \
struct switch template this throw true try typedef typeid \
typename union unsigned using virtual void volatile wchar_t \
while");

const wxChar* CppWordlist2 =
    _T("");
const wxChar* CppWordlist3 =
    _T("a addindex addtogroup anchor arg attention author b brief bug c \
class code date def defgroup deprecated dontinclude e em endcode \
endhtmlonly endif endlatexonly endlink endverbatim enum example \
exception f$ f[ f] file fn hideinitializer htmlinclude \
htmlonly if image include ingroup internal invariant interface \
latexonly li line link mainpage name namespace nosubgrouping note \
overload p page par param post pre ref relates remarks return \
retval sa section see showinitializer since skip skipline struct \
subsection test throw todo typedef union until var verbatim \
verbinclude version warning weakgroup $ @ \"\" & < > # { }");
const wxChar* CppGlobalClass =
    _T("");

// HTML
const wxChar* HtmlWordlistTags =
    _T("a abbr acronym address applet area b base basefont bdo big \
blockquote body br button caption center cite code col colgroup \
dd del dfn dir div dl dt em fieldset font form frame frameset h1 \
h2 h3 h4 h5 h6 head hr html i iframe img input ins isindex kbd \
label legend li link map menu meta noframes noscript object ol \
optgroup option p param pre q s samp script select small span \
strike strong style sub sup table tbody td textarea tfoot th \
thead title tr tt u ul var xml xmlns ");

const wxChar* HtmlWordlistTagsXRC =
    _T("object ");

const wxChar* HtmlWordlistAttributes =
    _T("abbr accept-charset accept accesskey action align alink alt \
archive axis background bgcolor border cellpadding cellspacing \
char charoff charset checked cite class classid clear codebase \
codetype color cols colspan compact content coords data datafld \
dataformatas datapagesize datasrc datetime declare defer dir \
disabled enctype event face for frame frameborder headers height \
href hreflang hspace http-equiv id ismap label lang language \
leftmargin link longdesc marginwidth marginheight maxlength media \
method multiple name nohref noresize noshade nowrap object onblur \
onchange onclick ondblclick onfocus onkeydown onkeypress onkeyup \
onload onmousedown onmousemove onmouseover onmouseout onmouseup \
onreset onselect onsubmit onunload profile prompt readonly rel \
rev rows rowspan rules scheme scope selected shape size span src \
standby start style summary tabindex target text title topmargin \
type usemap valign value valuetype version vlink vspace width \
text password checkbox radio submit reset file hidden image ");

const wxChar* HtmlWordlistAttributesXRC =
    _T("checkable encoding \
orient orientation sashpos flag resource bitmap centered margins separation packing bitmapsize family weight underlined \
growablerows exstyle pos subclass growablecols vgap hgap usenotebooksizer tooltip \
fields widths help range platform defaultfolder filter defaultfilter htmlcode default ");

// Bash
const wxChar* BashWordlist1 =
    _T("alias ar asa awk banner basename bash bc bdiff break bunzip2 \
bzip2 cal calendar case cat cc cd chmod cksum clear cmp col comm \
compress continue cp cpio crypt csplit ctags cut date dc dd \
declare deroff dev df diff diff3 dircmp dirname do done du echo \
ed egrep elif else env esac eval ex exec exit expand export expr \
false fc fgrep fi file find fmt fold for function functions \
getconf getopt getopts grep gres hash head help history iconv id \
if in integer jobs join kill local lc let line ln logname look \
ls m4 mail mailx make man mkdir more mt mv newgrp nl nm nohup \
ntps od pack paste patch pathchk pax pcat perl pg pr print printf \
ps pwd read readonly red return rev rm rmdir sed select set sh \
shift size sleep sort spell split start stop strings strip stty \
sum suspend sync tail tar tee test then time times touch tr trap \
true tsort tty type typeset ulimit umask unalias uname uncompress \
unexpand uniq unpack unset until uudecode uuencode vi vim vpax \
wait wc whence which while who wpaste wstart xargs zcat");

// Batch
const wxChar* BatchWordlist1 =
    _T("rem set if exist errorlevel for in do break call chcp cd chdir \
choice cls country ctty date del erase dir echo exit goto loadfix \
loadhigh mkdir md move path pause prompt rename ren rmdir rd shift \
time type ver verify vol com con lpt nul");

// Java
const wxChar* JavaWordlist1 =
    _T("abstract assert boolean break byte case catch char class const \
continue default do double else extends final finally float for \
future generic goto if implements import inner instanceof int \
interface long native new null outer package private protected \
public rest return short static super switch synchronized this \
throw throws transient try var void volatile while");

// Javascript
const wxChar* JavascriptWordlist1 =
    _T("abstract boolean break byte case catch char class const continue \
debugger default delete do double else enum export extends final \
finally float for function goto if implements import in \
instanceof int interface long native new package private \
protected public return short static super switch synchronized \
this throw throws transient try typeof var void volatile while \
with");

// Perl
const wxChar* PerlWordlist1a =
    _T("NULL __FILE__ __LINE__ __PACKAGE__ __DATA__ __END__ AUTOLOAD \
BEGIN CORE DESTROY END EQ GE GT INIT LE LT NE CHECK abs accept \
alarm and atan2 bind binmode bless caller chdir chmod chomp chop \
chown chr chroot close closedir cmp connect continue cos crypt \
dbmclose dbmopen defined delete die do dump each else elsif \
endgrent endhostent endnetent endprotoent endpwent endservent eof \
eq eval exec exists exit exp fcntl fileno flock for foreach fork \
format formline ge getc getgrent getgrgid getgrnam gethostbyaddr \
gethostbyname gethostent getlogin getnetbyaddr getnetbyname \
getnetent getpeername getpgrp getppid getpriority getprotobyname \
getprotobynumber getprotoent getpwent getpwnam getpwuid \
getservbyname getservbyport getservent getsockname getsockopt \
glob gmtime goto grep gt hex if index int ioctl join keys kill \
last lc lcfirst le length link listen local localtime lock log");

const wxChar* PerlWordlist1b =
    _T(" lstat lt m map mkdir msgctl msgget msgrcv msgsnd my ne next no \
not oct open opendir or ord our pack package pipe pop pos print \
printf prototype push q qq qr quotemeta qu qw qx rand read \
readdir readline readlink readpipe recv redo ref rename require \
reset return reverse rewinddir rindex rmdir s scalar seek \
seekdir select semctl semget semop send setgrent sethostent \
setnetent setpgrp setpriority setprotoent setpwent setservent \
setsockopt shift shmctl shmget shmread shmwrite shutdown sin \
sleep socket socketpair sort splice split sprintf sqrt srand \
stat study sub substr symlink syscall sysopen sysread sysseek \
system syswrite tell telldir tie tied time times tr truncate uc \
ucfirst umask undef unless unlink unpack unshift untie until use \
utime values vec wait waitpid wantarray warn while write x xor \
y");

// PHP
const wxChar* PhpWordlist1 =
    _T("a abbr acronym address applet area b base basefont bdo big \
blockquote body br button caption center cite code col colgroup \
dd del dfn dir div dl dt em fieldset font form frame frameset h1 \
h2 h3 h4 h5 h6 head hr html i iframe img input ins isindex kbd \
label legend li link map menu meta noframes noscript object ol \
optgroup option p param pre q s samp script select small span \
strike strong style sub sup table tbody td textarea tfoot th \
thead title tr tt u ul var xml xmlns");
const wxChar* PhpWordlist2 =
    _T("abbr accept-charset accept accesskey action align alink alt \
archive axis background bgcolor border cellpadding cellspacing \
char charoff charset checked cite class classid clear codebase \
codetype color cols colspan compact content coords data datafld \
dataformatas datapagesize datasrc datetime declare defer dir \
disabled enctype event face for frame frameborder headers height \
href hreflang hspace http-equiv id ismap label lang language \
leftmargin link longdesc marginwidth marginheight maxlength media \
method multiple name nohref noresize noshade nowrap object onblur \
onchange onclick ondblclick onfocus onkeydown onkeypress onkeyup \
onload onmousedown onmousemove onmouseover onmouseout onmouseup \
onreset onselect onsubmit onunload profile prompt readonly rel \
rev rows rowspan rules scheme scope selected shape size span src \
standby start style summary tabindex target text title topmargin \
type usemap valign value valuetype version vlink vspace width \
text password checkbox radio submit reset file hidden image");

// Python
const wxChar* PythonWordlist1 =
    _T("and assert break class continue def del elif else except exec \
finally for from global if import in is lambda None not or pass \
print raise return try while yield");

const wxChar* PythonWordlist2 =
    _T("ACCELERATORS ALT AUTO3STATE AUTOCHECKBOX AUTORADIOBUTTON BEGIN \
BITMAP BLOCK BUTTON CAPTION CHARACTERISTICS CHECKBOX CLASS \
COMBOBOX CONTROL CTEXT CURSOR DEFPUSHBUTTON DIALOG DIALOGEX \
DISCARDABLE EDITTEXT END EXSTYLE FONT GROUPBOX ICON LANGUAGE \
LISTBOX LTEXT MENU MENUEX MENUITEM MESSAGETABLE POPUP PUSHBUTTON \
RADIOBUTTON RCDATA RTEXT SCROLLBAR SEPARATOR SHIFT STATE3 \
STRINGTABLE STYLE TEXTINCLUDE VALUE VERSION VERSIONINFO VIRTKEY");


/// Initialise languages
void wbEditorLanguageSettings::InitialiseLanguages()
{
    ////////////////////// C++ //////////////////////////////////////

    wbEditorLanguage* lang = new wbEditorLanguage(wxT("C++"), wxSTC_LEX_CPP,
        wxT("*.c;*.cc;*.cpp;*.cxx;*.cs;*.h;*.hh;*.hpp;*.hxx;*.sma"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Comment"));
    lang->AddStyle(wxT("Comment line"));
    lang->AddStyle(wxT("Comment (doc)"));
    lang->AddStyle(wxT("Number"));
    lang->AddStyle(wxT("Keyword1"), CppWordList1);
    lang->AddStyle(wxT("String"));
    lang->AddStyle(wxT("Character"));
    lang->AddStyle(wxT("UUID"));
    lang->AddStyle(wxT("Preprocessor"));
    lang->AddStyle(wxT("Operator"));
    lang->AddStyle(wxT("Identifier"));
    lang->AddStyle(wxT("String (EOL)"));
    lang->AddStyle(wxT("Script"));
    lang->AddStyle(wxT("Regular expression"));
    lang->AddStyle(wxT("Special comment"));
    lang->AddStyle(wxT("Keyword2"), CppWordlist2);
    lang->AddStyle(wxT("Keyword3"), CppWordlist3);
    lang->AddStyle(wxT("Error"));
    lang->AddStyle(wxT("Default"), CppGlobalClass); // GLOBALCLASS

    AddLanguage(lang);

    ////////////////////// HTML //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("HTML"), wxSTC_LEX_HTML,
        wxT("*.html;*.htm;*.shtml;*.htd;*.htt;*.cfm;*.tpl;*.dtd;*.hta"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Keyword1"), HtmlWordlistTags); // TAG
    lang->AddStyle(wxT("Parameter")); // TAG UNKNOWN
    lang->AddStyle(wxT("Keyword2"), HtmlWordlistAttributes); // ATTRIBUTE
    lang->AddStyle(wxT("Identifier")); // ATTRIBUTE UNKNOWN
    lang->AddStyle(wxT("Number"));
    lang->AddStyle(wxT("String")); // DOUBLE_STRING
    lang->AddStyle(wxT("Character")); // SINGLE_STRING
    lang->AddStyle(wxT("Value")); // OTHER
    lang->AddStyle(wxT("Comment"));
    lang->AddStyle(wxT("Label")); // ENTITY
    lang->AddStyle(wxT("Default")); // TAG_END
    lang->AddStyle(wxT("Identifier")); // XML_START
    lang->AddStyle(wxT("Identifier")); // XML_END
    lang->AddStyle(wxT("Script"));
    lang->AddStyle(wxT("Script")); // ASP
    lang->AddStyle(wxT("Script")); // ASP_AT
    lang->AddStyle(wxT("Parameter")); // CDATA
    lang->AddStyle(wxT("UUID")); // QUESTION
    lang->AddStyle(wxT("Value"));
    lang->AddStyle(wxT("Default")); // XC_COMMENT
    lang->AddStyle(wxT("Default")); // SGLM_DEFAULT
    lang->AddStyle(wxT("Default")); // SGLM_COMMAND
    lang->AddStyle(wxT("Default")); // SGLM_1ST_PARAM
    lang->AddStyle(wxT("Default")); // SGLM_DOUBLE_STRING
    lang->AddStyle(wxT("Default")); // SGLM_SINGLE_STRING
    lang->AddStyle(wxT("Default")); // SGLM_ERROR
    lang->AddStyle(wxT("Default")); // SGLM_SPECIAL
    lang->AddStyle(wxT("Default")); // SGLM_ENTITY
    lang->AddStyle(wxT("Default")); // SGLM_COMMENT
    lang->AddStyle(wxT("Default")); // SGLM_PARAM_COMMENT
    lang->AddStyle(wxT("Default")); // SGLM_BLOCK_DEFAULT

    AddLanguage(lang);

    ////////////////////// XRC //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("XRC"), wxSTC_LEX_HTML,
        wxT("*.xrc;*.xml"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Keyword1") /* , HtmlWordlistTagsXRC */); // TAG
    lang->AddStyle(wxT("Parameter")); // TAG UNKNOWN
    lang->AddStyle(wxT("Keyword2") /* , HtmlWordlistAttributesXRC */); // ATTRIBUTE
    lang->AddStyle(wxT("Identifier")); // ATTRIBUTE UNKNOWN
    lang->AddStyle(wxT("Number"));
    lang->AddStyle(wxT("String")); // DOUBLE_STRING
    lang->AddStyle(wxT("Character")); // SINGLE_STRING
    lang->AddStyle(wxT("Value")); // OTHER
    lang->AddStyle(wxT("Comment"));
    lang->AddStyle(wxT("Label")); // ENTITY
    lang->AddStyle(wxT("Default")); // TAG_END
    lang->AddStyle(wxT("Identifier")); // XML_START
    lang->AddStyle(wxT("Identifier")); // XML_END
    lang->AddStyle(wxT("Script"));
    lang->AddStyle(wxT("Script")); // ASP
    lang->AddStyle(wxT("Script")); // ASP_AT
    lang->AddStyle(wxT("Parameter")); // CDATA
    lang->AddStyle(wxT("UUID")); // QUESTION
    lang->AddStyle(wxT("Value"));
    lang->AddStyle(wxT("Default")); // XC_COMMENT
    lang->AddStyle(wxT("Default")); // SGLM_DEFAULT
    lang->AddStyle(wxT("Default")); // SGLM_COMMAND
    lang->AddStyle(wxT("Default")); // SGLM_1ST_PARAM
    lang->AddStyle(wxT("Default")); // SGLM_DOUBLE_STRING
    lang->AddStyle(wxT("Default")); // SGLM_SINGLE_STRING
    lang->AddStyle(wxT("Default")); // SGLM_ERROR
    lang->AddStyle(wxT("Default")); // SGLM_SPECIAL
    lang->AddStyle(wxT("Default")); // SGLM_ENTITY
    lang->AddStyle(wxT("Default")); // SGLM_COMMENT
    lang->AddStyle(wxT("Default")); // SGLM_PARAM_COMMENT
    lang->AddStyle(wxT("Default")); // SGLM_BLOCK_DEFAULT

    AddLanguage(lang);

    ////////////////////// BASH //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("Bash"), wxSTC_LEX_PERL,
        wxT("*.sh;*.bsh"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Error"));
    lang->AddStyle(wxT("Comment line"));
    lang->AddStyle(wxT("Comment")); // POD
    lang->AddStyle(wxT("Number"));
    lang->AddStyle(wxT("Keyword1"), BashWordlist1); // KEYWORDS
    lang->AddStyle(wxT("String"));
    lang->AddStyle(wxT("String"));
    lang->AddStyle(wxT("Punctuation"));
    lang->AddStyle(wxT("Preprocessor"));
    lang->AddStyle(wxT("Operator"));
    lang->AddStyle(wxT("Identifier"));
    lang->AddStyle(wxT("Default")); // SCALAR
    lang->AddStyle(wxT("Default")); // ARRAY
    lang->AddStyle(wxT("Default")); // HASH
    lang->AddStyle(wxT("Default")); // SYMBOLTABLE
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Regular expression"));
    lang->AddStyle(wxT("Default")); // REGSUBST
    lang->AddStyle(wxT("Default")); // LONGQUOTE
    lang->AddStyle(wxT("Default")); // BACKTICKS
    lang->AddStyle(wxT("Default")); // DATASELECTION
    lang->AddStyle(wxT("Default")); // HERE_Q
    lang->AddStyle(wxT("Default")); // HERE_QQ
    lang->AddStyle(wxT("Default")); // HERE_QX
    lang->AddStyle(wxT("Default")); // HERE_STRING_Q
    lang->AddStyle(wxT("Default")); // HERE_STRING_QQ
    lang->AddStyle(wxT("Default")); // HERE_STRING_QX
    lang->AddStyle(wxT("Default")); // HERE_STRING_QR
    lang->AddStyle(wxT("Default")); // HERE_STRING_QW
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));

    AddLanguage(lang);

    ////////////////////// BATCH //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("Batch"), wxSTC_LEX_BATCH,
        wxT("*.bat;*.cmd;*.nt"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Comment"));
    lang->AddStyle(wxT("Keyword1"), BatchWordlist1);
    lang->AddStyle(wxT("Label"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Command"));
    lang->AddStyle(wxT("Identifier"));
    lang->AddStyle(wxT("Operator"));

    AddLanguage(lang);

    ////////////////////// Java //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("Java"), wxSTC_LEX_CPP,
        wxT("*.java"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));

    lang->AddStyle(wxT("Comment"));
    lang->AddStyle(wxT("Comment line"));
    lang->AddStyle(wxT("Comment (doc)"));
    lang->AddStyle(wxT("Number"));
    lang->AddStyle(wxT("Keyword1"), JavaWordlist1); // KEYWORDS
    lang->AddStyle(wxT("String"));
    lang->AddStyle(wxT("Character"));
    lang->AddStyle(wxT("UUID"));
    lang->AddStyle(wxT("Preprocessor"));
    lang->AddStyle(wxT("Operator"));
    lang->AddStyle(wxT("Identifier"));
    lang->AddStyle(wxT("String (EOL)"));
    lang->AddStyle(wxT("Default")); // VERBATIM
    lang->AddStyle(wxT("Regular expression"));
    lang->AddStyle(wxT("Special comment")); // DOXY
    lang->AddStyle(wxT("Keyword2")); // EXTRA WORDS
    lang->AddStyle(wxT("Keyword3")); // DOXY KEYWORDS
    lang->AddStyle(wxT("Error")); // KEYWORDS ERROR

    AddLanguage(lang);

    ////////////////////// JavaScript //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("JavaScript"), wxSTC_LEX_CPP,
        wxT("*.js"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));

    lang->AddStyle(wxT("Comment"));
    lang->AddStyle(wxT("Comment line"));
    lang->AddStyle(wxT("Comment (doc)"));
    lang->AddStyle(wxT("Number"));
    lang->AddStyle(wxT("Keyword1"), JavascriptWordlist1); // KEYWORDS
    lang->AddStyle(wxT("String"));
    lang->AddStyle(wxT("Character"));
    lang->AddStyle(wxT("UUID"));
    lang->AddStyle(wxT("Preprocessor"));
    lang->AddStyle(wxT("Operator"));
    lang->AddStyle(wxT("Identifier"));
    lang->AddStyle(wxT("String (EOL)"));
    lang->AddStyle(wxT("Default")); // VERBATIM
    lang->AddStyle(wxT("Regular expression"));
    lang->AddStyle(wxT("Special comment")); // DOXY
    lang->AddStyle(wxT("Keyword2")); // EXTRA WORDS
    lang->AddStyle(wxT("Keyword3")); // DOXY KEYWORDS
    lang->AddStyle(wxT("Error")); // KEYWORDS ERROR

    AddLanguage(lang);

    ////////////////////// Makefile //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("Make"), wxSTC_LEX_MAKEFILE,
        wxT("Makefile;Makefile.in;makefile.*,configure.*;*.mak"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));

    lang->AddStyle(wxT("Comment"));
    lang->AddStyle(wxT("Preprocessor"));
    lang->AddStyle(wxT("Identifier"));
    lang->AddStyle(wxT("Operator"));
    lang->AddStyle(wxT("String")); // TARGET
    lang->AddStyle(wxT("String (EOL)")); // ID_EOL
    
    AddLanguage(lang);

    ////////////////////// Perl //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("Perl"), wxSTC_LEX_PERL,
        wxT("*.pl;*.pm;*.cgi;*.pod"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));

    lang->AddStyle(wxT("Error"));
    lang->AddStyle(wxT("Comment line"));
    lang->AddStyle(wxT("Comment")); // POD
    lang->AddStyle(wxT("Number"));
    lang->AddStyle(wxT("Keyword1"), wxString(PerlWordlist1a) + PerlWordlist1b); // KEYWORDS
    lang->AddStyle(wxT("String"));
    lang->AddStyle(wxT("Character"));
    lang->AddStyle(wxT("Punctuation"));
    lang->AddStyle(wxT("Preprocessor"));
    lang->AddStyle(wxT("Operator"));
    lang->AddStyle(wxT("Identifier"));
    lang->AddStyle(wxT("Default")); // SCALAR
    lang->AddStyle(wxT("Default")); // ARRAY
    lang->AddStyle(wxT("Default")); // HASH
    lang->AddStyle(wxT("Default")); // SYMBOLTABLE
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Regular expression"));
    lang->AddStyle(wxT("Default")); // REGSUBST
    lang->AddStyle(wxT("Default")); // LONGQUOTE
    lang->AddStyle(wxT("Default")); // BACKTICKS
    lang->AddStyle(wxT("Default")); // DATASELECTION
    lang->AddStyle(wxT("Default")); // HERE_Q
    lang->AddStyle(wxT("Default")); // HERE_QQ
    lang->AddStyle(wxT("Default")); // HERE_QX
    lang->AddStyle(wxT("Default")); // HERE_STRING_Q
    lang->AddStyle(wxT("Default")); // HERE_STRING_QQ
    lang->AddStyle(wxT("Default")); // HERE_STRING_QX
    lang->AddStyle(wxT("Default")); // HERE_STRING_QR
    lang->AddStyle(wxT("Default")); // HERE_STRING_QW
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));

    AddLanguage(lang);

    ////////////////////// PHP //////////////////////////////////////
#if 0
    lang = new wbEditorLanguage(wxT("PHP"), wxSTC_LEX_PHP,
        wxT("*.php3;*.phtml;*.php"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));
    
    lang->AddStyle(wxT("String")); // DOUBLE_STRING
    lang->AddStyle(wxT("Character")); // SINGLE_STRING
    lang->AddStyle(wxT("Keyword1"), PhpWordlist1);
    lang->AddStyle(wxT("Number"));
    lang->AddStyle(wxT("Value")); // VARIABLE
    lang->AddStyle(wxT("Comment"));
    lang->AddStyle(wxT("Comment line"));
    lang->AddStyle(wxT("Comment (doc)"));
    lang->AddStyle(wxT("Operator"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));

    AddLanguage(lang);
#endif

    ////////////////////// Python //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("Python"), wxSTC_LEX_PYTHON,
        wxT("*.py;*.pyw"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));

    lang->AddStyle(wxT("Comment line"));
    lang->AddStyle(wxT("Number"));
    lang->AddStyle(wxT("String"));
    lang->AddStyle(wxT("Character"));
    lang->AddStyle(wxT("Keyword1"), PythonWordlist1); // KEYWORDS
    lang->AddStyle(wxT("Default")); // TRIPLE
    lang->AddStyle(wxT("Default")); // TRIPLEDOUBLE
    lang->AddStyle(wxT("Default")); // CLASSNAME
    lang->AddStyle(wxT("Default"), PythonWordlist2); // DEFNAME
    lang->AddStyle(wxT("Operator"));
    lang->AddStyle(wxT("Identifier"));
    lang->AddStyle(wxT("Default")); // COMMENT_BLOCK
    lang->AddStyle(wxT("String (EOL)"));
    
    AddLanguage(lang);

    ////////////////////// RC //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("RC"), wxSTC_LEX_CPP,
        wxT("*.rc;*.rc2;*.dlg"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));

    lang->AddStyle(wxT("Comment"));
    lang->AddStyle(wxT("Comment line"));
    lang->AddStyle(wxT("Comment (doc)"));
    lang->AddStyle(wxT("Number"));
    lang->AddStyle(wxT("Default")); // KEYWORDS
    lang->AddStyle(wxT("String"));
    lang->AddStyle(wxT("Character"));
    lang->AddStyle(wxT("UUID"));
    lang->AddStyle(wxT("Preprocessor"));
    lang->AddStyle(wxT("Operator"));
    lang->AddStyle(wxT("Identifier"));
    lang->AddStyle(wxT("String (EOL)"));
    lang->AddStyle(wxT("Default")); // VERBATIM
    lang->AddStyle(wxT("Regular expression"));
    lang->AddStyle(wxT("Special comment")); // DOXY
    lang->AddStyle(wxT("Keyword2")); // EXTRA WORDS
    lang->AddStyle(wxT("Keyword3")); // DOXY KEYWORDS
    lang->AddStyle(wxT("Error")); // KEYWORDS ERROR
    
    AddLanguage(lang);

    ////////////////////// Text //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("Text"), wxSTC_LEX_NULL,
        wxT("*.txt;*.log;*.lst;*.doc"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));

    AddLanguage(lang);

    ////////////////////// Output //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("Output"), wxSTC_LEX_NULL,
        wxT(""));
    lang->m_readOnly = false;
    lang->m_enableSyntaxHighlighting = false;
    lang->m_autoIndent = false;
    lang->m_wordWrap = true;
    lang->m_showLineNumbers = false;
    lang->m_pointSize = 10;

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));

    AddLanguage(lang);

    ////////////////////// Debugger //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("Debugger"), wxSTC_LEX_NULL,
        wxT(""));
    lang->m_enableSyntaxHighlighting = false;
    lang->m_autoIndent = false;
    lang->m_wordWrap = true;
    lang->m_showLineNumbers = false;
    lang->m_pointSize = 10;

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));
    lang->AddStyle(wxT("Default"));

    AddLanguage(lang);

    ////////////////////// Default //////////////////////////////////////

    lang = new wbEditorLanguage(wxT("Default"), wxSTC_LEX_NULL,
        wxT("*.*"));

    // The order is important: it corresponds to the style
    // numbers used by STC for this language.

    lang->AddStyle(wxT("Default"));

    AddLanguage(lang);
}

/// Find language for filename
wbEditorLanguage* wbEditorLanguageSettings::FindLanguageForFilename(const wxString& filename) const
{
    wxString filepattern;
    wxString pattern;
    wxObjectList::compatibility_iterator node = m_languages.GetFirst();
    while (node)
    {
        wbEditorLanguage* language = (wbEditorLanguage*) node->GetData();
        filepattern = language->m_filePattern;
        filepattern.Lower();
        while (!filepattern.IsEmpty()) {
            pattern = filepattern.BeforeFirst (';');
            if ((pattern == filename) ||
                (pattern == (filename.BeforeLast ('.') + _T(".*"))) ||
                (pattern == (_T("*.") + filename.AfterLast ('.')))) {
                return language;
            }
            filepattern = filepattern.AfterFirst (';');
        }

        node = node->GetNext();
    }
    return NULL;
}

/// Find language name for filename
wxString wbEditorLanguageSettings::FindLanguageNameForFilename(const wxString& filename) const
{
    wbEditorLanguage* lang = FindLanguageForFilename(filename);
    if (lang)
        return lang->m_name;
    else
        return wxT("Default");
}

// Languages

/// Copy languages
void wbEditorLanguageSettings::Copy(const wbEditorLanguageSettings& languages)
{
    Clear();
    size_t i;
    for (i = 0; i < languages.GetCount(); i++)
    {
        wbEditorLanguage* lang = languages.GetLanguage(i);
        AddLanguage(new wbEditorLanguage(*lang));
    }
}

wbEditorLanguage* wbEditorLanguageSettings::FindLanguage(const wxString& name) const
{
    wxObjectList::compatibility_iterator node = m_languages.GetFirst();
    while (node)
    {
        wbEditorLanguage* language = (wbEditorLanguage*) node->GetData();
        if (language->m_name == name)
            return language;
        node = node->GetNext();
    }
    return NULL;
}

/// Equality test
bool wbEditorLanguageSettings::operator== (const wbEditorLanguageSettings& languages)
{
    if (GetCount() != languages.GetCount())
        return false;
    size_t i;
    for (i = 0; i < languages.GetCount(); i++)
    {
        wbEditorLanguage* lang = GetLanguage(i);
        wbEditorLanguage* otherLang = languages.GetLanguage(i);
        if (!(*lang == *otherLang))
            return false;
    }
    return true;
}

/// Load styles
bool wbEditorSettings::LoadStyles(const wxString& pathPrefix, wxConfigBase& config)
{
    wxString p = pathPrefix + wxT("/");

    config.Read(p + wxT("EnableSyntaxHighlighting"), & m_globalSettings.m_enableSyntaxHighlighting);
    config.Read(p + wxT("EnableFolding"), & m_globalSettings.m_enableFolding);
    config.Read(p + wxT("EnableIndent"), & m_globalSettings.m_enableIndent);

    config.Read(p + wxT("InitialReadOnly"), & m_globalSettings.m_initialReadOnly);
    config.Read(p + wxT("InitialOverType"), & m_globalSettings.m_initialOverType);
    config.Read(p + wxT("InitialWrapMode"), & m_globalSettings.m_initialWrapMode);

    config.Read(p + wxT("DisplayEOL"), & m_globalSettings.m_enableDisplayEOL);
    config.Read(p + wxT("EnableIndentGuide"), & m_globalSettings.m_enableIndentGuide);
    config.Read(p + wxT("ShowLineNumbers"), & m_globalSettings.m_enableShowLineNumbers);
    config.Read(p + wxT("EnableLongLineMarkers"), & m_globalSettings.m_enableLongLineMarkers);
    config.Read(p + wxT("ShowWhiteSpace"), & m_globalSettings.m_enableShowWhiteSpace);

    config.Read(p + wxT("PointSize"), & m_globalSettings.m_pointSize);
    config.Read(p + wxT("FaceName"), & m_globalSettings.m_faceName);
    config.Read(p + wxT("MarginWidth"), & m_globalSettings.m_marginWidth);

    config.Read(p + wxT("MatchWholeWords"), & m_globalSettings.m_findWholeWords);
    config.Read(p + wxT("MatchCase"), & m_globalSettings.m_findMatchCase);
    config.Read(p + wxT("MatchRegex"), & m_globalSettings.m_findRegularExpression);

    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        wbEditorStyle* style = m_styles.GetStyle(i);

        wxString key = p + wxT("Styles/") + style->m_name + wxT("/");

        config.Read(key + wxT("BackgroundColour"), & style->m_backgroundColour);
        config.Read(key + wxT("ForegroundColour"), & style->m_foregroundColour);
        config.Read(key + wxT("FaceName"), & style->m_faceName);
        config.Read(key + wxT("FontSize"), & style->m_fontSize);
        config.Read(key + wxT("FontStyle"), & style->m_fontStyle);
    }
    for (i = 0; i < GetLanguageCount(); i++)
    {
        wbEditorLanguage* lang = GetLanguage(i);

        wxString key = p + wxT("Languages/") + lang->m_name + wxT("/");

        config.Read(key + wxT("Folds"), & lang->m_folds);
        config.Read(key + wxT("IndentSize"), & lang->m_indentSize);
        config.Read(key + wxT("TabSize"), & lang->m_tabWidth);

        config.Read(key + wxT("WordWrap"), & lang->m_wordWrap);
        config.Read(key + wxT("SyntaxHighlighting"), & lang->m_enableSyntaxHighlighting);
        config.Read(key + wxT("ShowLineNumbers"), & lang->m_showLineNumbers);
        config.Read(key + wxT("ShowLineEndings"), & lang->m_showLineEndings);
        config.Read(key + wxT("ShowWhiteSpace"), & lang->m_showWhiteSpace);
        config.Read(key + wxT("AutoIndent"), & lang->m_autoIndent);
        config.Read(key + wxT("ReadOnly"), & lang->m_readOnly);
        config.Read(key + wxT("FontName"), & lang->m_faceName);
        config.Read(key + wxT("FontSize"), & lang->m_pointSize);
        config.Read(key + wxT("UseTabs"), & lang->m_useTabs);
    }

    return true;
}

/// Save styles
bool wbEditorSettings::SaveStyles(const wxString& pathPrefix, wxConfigBase& config)
{
    wxString p = pathPrefix + wxT("/");

    config.Write(p + wxT("EnableSyntaxHighlighting"), m_globalSettings.m_enableSyntaxHighlighting);
    config.Write(p + wxT("EnableFolding"), m_globalSettings.m_enableFolding);
    config.Write(p + wxT("EnableIndent"), m_globalSettings.m_enableIndent);

    config.Write(p + wxT("InitialReadOnly"), m_globalSettings.m_initialReadOnly);
    config.Write(p + wxT("InitialOverType"), m_globalSettings.m_initialOverType);
    config.Write(p + wxT("InitialWrapMode"), m_globalSettings.m_initialWrapMode);

    config.Write(p + wxT("DisplayEOL"), m_globalSettings.m_enableDisplayEOL);
    config.Write(p + wxT("EnableIndentGuide"), m_globalSettings.m_enableIndentGuide);
    config.Write(p + wxT("ShowLineNumbers"), m_globalSettings.m_enableShowLineNumbers);
    config.Write(p + wxT("EnableLongLineMarkers"), m_globalSettings.m_enableLongLineMarkers);
    config.Write(p + wxT("ShowWhiteSpace"), m_globalSettings.m_enableShowWhiteSpace);

    config.Write(p + wxT("PointSize"), m_globalSettings.m_pointSize);
    config.Write(p + wxT("FaceName"), m_globalSettings.m_faceName);
    config.Write(p + wxT("MarginWidth"), m_globalSettings.m_marginWidth);

    config.Write(p + wxT("MatchWholeWords"), m_globalSettings.m_findWholeWords);
    config.Write(p + wxT("MatchCase"), m_globalSettings.m_findMatchCase);
    config.Write(p + wxT("MatchRegex"), m_globalSettings.m_findRegularExpression);

    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        wbEditorStyle* style = m_styles.GetStyle(i);

        wxString key = p + wxT("Styles/") + style->m_name + wxT("/");

        config.Write(key + wxT("BackgroundColour"), style->m_backgroundColour);
        config.Write(key + wxT("ForegroundColour"), style->m_foregroundColour);
        config.Write(key + wxT("FaceName"), style->m_faceName);
        config.Write(key + wxT("FontSize"), style->m_fontSize);
        config.Write(key + wxT("FontStyle"), style->m_fontStyle);
    }

    for (i = 0; i < GetLanguageCount(); i++)
    {
        wbEditorLanguage* lang = GetLanguage(i);

        wxString key = p + wxT("Languages/") + lang->m_name + wxT("/");

        config.Write(key + wxT("Folds"), lang->m_folds);
        config.Write(key + wxT("IndentSize"), lang->m_indentSize);
        config.Write(key + wxT("TabSize"), lang->m_tabWidth);

        config.Write(key + wxT("WordWrap"), lang->m_wordWrap);
        config.Write(key + wxT("SyntaxHighlighting"), lang->m_enableSyntaxHighlighting);
        config.Write(key + wxT("ShowLineNumbers"), lang->m_showLineNumbers);
        config.Write(key + wxT("ShowLineEndings"), lang->m_showLineEndings);
        config.Write(key + wxT("ShowWhiteSpace"), lang->m_showWhiteSpace);
        config.Write(key + wxT("AutoIndent"), lang->m_autoIndent);
        config.Write(key + wxT("ReadOnly"), lang->m_readOnly);
        config.Write(key + wxT("FontName"), lang->m_faceName);
        config.Write(key + wxT("FontSize"), lang->m_pointSize);
        config.Write(key + wxT("UseTabs"), lang->m_useTabs);
    }

    return true;
}

/// Load styles
bool wbEditorSettings::LoadStyles(const wxString& pathPrefix, const wxString& filename)
{
    wxFileConfig fileConfig(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    return LoadStyles(pathPrefix, fileConfig);
}

/// Save styles
bool wbEditorSettings::SaveStyles(const wxString& pathPrefix, const wxString& filename)
{
    wxFileConfig fileConfig(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    return SaveStyles(pathPrefix, fileConfig);
}

bool wbEditorStyle::operator== (const wbEditorStyle& style)
{
    return
       (m_name == style.m_name &&
        m_backgroundColour == style.m_backgroundColour &&
        m_foregroundColour == style.m_foregroundColour &&
        m_fontStyle == style.m_fontStyle &&
        m_fontSize == style.m_fontSize &&
        m_faceName == style.m_faceName
        );
}

/// Returns a wxWidgets font based on the current attributes,
/// using fallbacks in globalSettings
wxFont wbEditorStyle::GetFont(const wbGlobalEditorSettings& globalSettings) const
{
    wxString faceName = m_faceName;
    //int family = wxMODERN;
    int family = wxTELETYPE;
    if (faceName.IsEmpty() && !globalSettings.m_faceName.IsEmpty())
        faceName = globalSettings.m_faceName;

    if (!faceName.IsEmpty())
        family = wxDEFAULT;

    int fontSize = m_fontSize;
    if (fontSize <= 0)
        fontSize = globalSettings.m_pointSize;

    int fontStyle = wxFONTSTYLE_NORMAL;
    int fontWeight = wxFONTWEIGHT_NORMAL;
    if (m_fontStyle & wbFONT_STYLE_ITALIC)
        fontStyle = wxFONTSTYLE_ITALIC;
    if (m_fontStyle & wbFONT_STYLE_BOLD)
        fontWeight = wxFONTWEIGHT_BOLD;

    return wxFont(fontSize, (wxFontFamily) family, (wxFontStyle) fontStyle, (wxFontWeight) fontWeight, false, faceName);
}

/// Apply font settings if different from current font. Returns true if
/// something changed.
bool wbEditorStyle::ApplyFont(const wxFont& font, const wbGlobalEditorSettings& globalSettings)
{
    wxFont originalFont = GetFont(globalSettings);
    bool changed = false;

    if (font.GetPointSize() != originalFont.GetPointSize())
    {
        m_fontSize = font.GetPointSize();
        changed = true;
    }

    if (font.GetStyle() != originalFont.GetStyle())
    {
        m_fontStyle &= ~wbFONT_STYLE_ITALIC;

        if (font.GetStyle() == wxFONTSTYLE_ITALIC)
            m_fontStyle |= wbFONT_STYLE_ITALIC;
        changed = true;
    }

    if (font.GetWeight() != originalFont.GetWeight())
    {
        m_fontStyle &= ~wbFONT_STYLE_BOLD;

        if (font.GetWeight() == wxFONTWEIGHT_BOLD)
            m_fontStyle |= wbFONT_STYLE_BOLD;
        changed = true;
    }

    if (font.GetFaceName() != originalFont.GetFaceName())
    {
        m_faceName = font.GetFaceName();
        changed = true;
    }

    return changed;
}

/// Convert a colour name or hex value to a wxColour
wxColour wbEditorStyle::GetColour(const wxString& colourName) const
{
    if (colourName.GetChar(0) == wxT('#'))
    {
        wxString col = colourName.Mid(1);
        
        unsigned long tmp ;
        if ( wxSscanf(col.c_str(), wxT("%lX"), &tmp) == 1 )
        {
            return wxColour((unsigned char) ((tmp & 0xFF0000) >> 16) ,
                (unsigned char) ((tmp & 0x00FF00) >> 8),
                (unsigned char) ((tmp & 0x0000FF)));
        }
        return wxColour();
    }
    else
        return wxTheColourDatabase->Find(colourName);
}

/// Convert a colour to a hex value
wxString wbEditorStyle::GetColourHex(const wxColour& colour) const
{
    wxString value;
    value.Printf(wxT("#%02X%02X%02X"),colour.Red(), colour.Green(), colour.Blue()) ;
    return value;
}


/// Dump to output
void wbEditorStyle::Dump()
{
    wxString msg;
    msg.Printf(wxT("Name: %s, Face: %s, Style: %d, Size: %d"),
        (const wxChar*) m_name, (const wxChar*) m_faceName, m_fontStyle, m_fontSize);
    wxLogDebug(msg);
}

wbEditorLanguage::wbEditorLanguage(const wxString& name, int lexer, const wxString& filePattern, int folds)
{
    Init();

    m_name = name;
    m_filePattern = filePattern;
    m_lexer = lexer;
    m_folds = folds;
}

void wbEditorLanguage::Init()
{
    m_lexer = 0;
    m_folds = 0;
    m_indentSize = 4;
    m_tabWidth = 4;
    m_useTabs = false;
    
    m_wordWrap = false;
    m_enableSyntaxHighlighting = true;
    m_showLineNumbers = true;
    m_showLineEndings = false;
    m_showWhiteSpace = false;
    m_autoIndent = true;
    m_readOnly = false;

    m_faceName = wxEmptyString;
    m_pointSize = 10;
}

void wbEditorLanguage::Copy(const wbEditorLanguage& lang)
{
    m_name = lang.m_name;
    m_filePattern = lang.m_filePattern;

    m_lexer = lang.m_lexer;
    m_folds = lang.m_folds;
    m_indentSize = lang.m_indentSize;
    m_tabWidth = lang.m_tabWidth;
    m_useTabs = lang.m_useTabs;
    
    m_wordWrap = lang.m_wordWrap;
    m_enableSyntaxHighlighting = lang.m_enableSyntaxHighlighting;
    m_showLineNumbers = lang.m_showLineNumbers;
    m_showLineEndings = lang.m_showLineEndings;
    m_showWhiteSpace = lang.m_showWhiteSpace;
    m_autoIndent = lang.m_autoIndent;
    m_readOnly = lang.m_readOnly;

    m_faceName = lang.m_faceName;
    m_pointSize = lang.m_pointSize;
}

bool wbEditorLanguage::operator== (const wbEditorLanguage& lang) const
{
    return (
    m_name == lang.m_name &&
    m_filePattern == lang.m_filePattern &&

    m_lexer == lang.m_lexer &&
    m_folds == lang.m_folds &&
    m_indentSize == lang.m_indentSize &&
    m_tabWidth == lang.m_tabWidth &&
    m_useTabs == lang.m_useTabs &&
    
    m_wordWrap == lang.m_wordWrap &&
    m_enableSyntaxHighlighting == lang.m_enableSyntaxHighlighting &&
    m_showLineNumbers == lang.m_showLineNumbers &&
    m_showLineEndings == lang.m_showLineEndings &&
    m_showWhiteSpace == lang.m_showWhiteSpace &&
    m_autoIndent == lang.m_autoIndent &&
    m_readOnly == lang.m_readOnly &&

    m_faceName == lang.m_faceName &&
    m_pointSize == lang.m_pointSize
    );
}

// Styles

wbEditorStyle* wbEditorStyleSettings::FindStyle(const wxString& name) const
{
    wxObjectList::compatibility_iterator node = m_styles.GetFirst();
    while (node)
    {
        wbEditorStyle* style = (wbEditorStyle*) node->GetData();
        if (style->m_name == name)
            return style;
        node = node->GetNext();
    }
    return NULL;
}

void wbEditorStyleSettings::Dump()
{
    wxObjectList::compatibility_iterator node = m_styles.GetFirst();
    while (node)
    {
        wbEditorStyle* style = (wbEditorStyle*) node->GetData();
        style->Dump();
        node = node->GetNext();
    }
}

wbEditorStyle* wbEditorStyleSettings::AddStyle(const wxString& name, const wxString& foreCol, const wxString& backCol,
        int fontStyle, const wxString& faceName, int fontSize)
{
    wbEditorStyle* style = new wbEditorStyle(name, foreCol, backCol, fontStyle, faceName, fontSize);
    AddStyle(style);
    return style;
}

/// Initialise styles
void wbEditorStyleSettings::InitialiseStyles()
{
#if 1
    AddStyle(_T("Default"), _T("BLACK"), _T("WHITE"));
#else
    AddStyle(_T("Default"),
        wxSystemSettings::GetColour( wxSYS_COLOUR_WINDOWTEXT ),
        wxSystemSettings::GetColour( wxSYS_COLOUR_WINDOW ));
#endif

    AddStyle(_T("Keyword1"), _T("BLUE"), _T("WHITE"), wbFONT_STYLE_BOLD);

    AddStyle(_T("Keyword2"), _T("NAVY"), _T("WHITE"));

    AddStyle(_T("Keyword3"), _T("CORNFLOWER BLUE"), _T("WHITE"));

    AddStyle(_T("Keyword4"), _T("CYAN"), _T("WHITE"));

    AddStyle(_T("Keyword5"), _T("DARK GREY"), _T("WHITE"));

    AddStyle(_T("Keyword6"), _T("GREY"), _T("WHITE"));

    AddStyle(_T("Comment"), _T("FOREST GREEN"), _T("WHITE"));

    AddStyle(_T("Comment (doc)"), _T("FOREST GREEN"), _T("WHITE"));

    AddStyle(_T("Comment line"), _T("FOREST GREEN"), _T("WHITE"));

    AddStyle(_T("Special comment"), _T("FOREST GREEN"), _T("WHITE"), wbFONT_STYLE_ITALIC);

    AddStyle(_T("Character"), _T("KHAKI"), _T("WHITE"));

    AddStyle(_T("Character (EOL)"), _T("KHAKI"), _T("WHITE"));

    AddStyle(_T("String"), _T("BROWN"), _T("WHITE"));

    AddStyle(_T("String (EOL)"), _T("BROWN"), _T("WHITE"));

    AddStyle(_T("Delimiter"), _T("ORANGE"), _T("WHITE"));

    AddStyle(_T("Punctuation"), _T("ORANGE"), _T("WHITE"));

    AddStyle(_T("Operator"), _T("BLACK"), _T("WHITE"), wbFONT_STYLE_BOLD);

    AddStyle(_T("Brace"), _T("VIOLET"), _T("WHITE"));

    AddStyle(_T("Command"), _T("BLUE"), _T("WHITE"));

    AddStyle(_T("Identifier"), _T("BLACK"), _T("WHITE"));

    AddStyle(_T("Label"), _T("VIOLET"), _T("WHITE"));

    AddStyle(_T("Number"), _T("SIENNA"), _T("WHITE"));

    AddStyle(_T("Parameter"), _T("VIOLET"), _T("WHITE"), wbFONT_STYLE_ITALIC);

    AddStyle(_T("Regular expression"), _T("ORCHID"), _T("WHITE"));

    AddStyle(_T("UUID"), _T("ORCHID"), _T("WHITE"));

    AddStyle(_T("Value"), _T("ORCHID"), _T("WHITE"), wbFONT_STYLE_ITALIC);

    AddStyle(_T("Preprocessor"), _T("GREY"), _T("WHITE"));

    AddStyle(_T("Script"), _T("DARK GREY"), _T("WHITE"));

    AddStyle(_T("Error"), _T("RED"), _T("WHITE"));

    AddStyle(_T("Undefined"), _T("ORANGE"), _T("WHITE"));

    wxColour highlightTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT));
    wxColour highlightColour(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT));

    wxString highlightTextColourName(highlightTextColour.GetAsString(wxC2S_HTML_SYNTAX));
    wxString highlightColourName(highlightColour.GetAsString(wxC2S_HTML_SYNTAX));

    AddStyle(_T("Selection"), highlightTextColourName, highlightColourName);

    AddStyle(_T("Brace highlight"), _("DARK GREY"), _("WHITE"));

    AddStyle(_T("Brace mismatch"), _("RED"), _("WHITE"));

    AddStyle(_T("Margin"), _("GREY"), _("#ECE9D8"));
}

/// Copy styles
void wbEditorStyleSettings::Copy(const wbEditorStyleSettings& styles)
{
    Clear();
    size_t i;
    for (i = 0; i < styles.GetCount(); i++)
    {
        wbEditorStyle* style = styles.GetStyle(i);
        AddStyle(new wbEditorStyle(*style));
    }
}

/// Equality test
bool wbEditorStyleSettings::operator== (const wbEditorStyleSettings& styles)
{
    if (GetCount() != styles.GetCount())
        return false;
    size_t i;
    for (i = 0; i < styles.GetCount(); i++)
    {
        wbEditorStyle* style = GetStyle(i);
        wbEditorStyle* otherStyle = styles.GetStyle(i);
        if (!(*style == *otherStyle))
            return false;
    }
    return true;
}


/*!
 * wbGlobalEditorSettings
 */

wbGlobalEditorSettings::wbGlobalEditorSettings()
{
    /// BEGIN OBSOLETE
    m_enableSyntaxHighlighting = true;
    m_enableFolding = false;
    m_enableIndent = true;

    m_initialReadOnly = false;
    m_initialOverType = false;
    m_initialWrapMode = false;

    m_enableDisplayEOL = false;
    m_enableIndentGuide = false;
    m_enableShowLineNumbers = true;
    m_enableLongLineMarkers = false;
    m_enableShowWhiteSpace = false;
    /// END OBSOLETE

#if __WXMSW__
    m_pointSize = 10;
    // Will be determined from wxTELETYPE font
    m_faceName = wxEmptyString;
#else
    // Under Unix, for some reason if you don't specify
    // a facename, a non-typewriter font will be chosen.
    m_pointSize = 12;
    m_faceName = wxT("courier");
#endif
    
    //m_marginWidth = 36;
    m_marginWidth = 42;

    m_findWholeWords = false;
    m_findMatchCase = false;
    m_findRegularExpression = false;
}

/// Copy styles
void wbGlobalEditorSettings::Copy(const wbGlobalEditorSettings& settings)
{
    /// BEGIN OBSOLETE
    m_enableSyntaxHighlighting = settings.m_enableSyntaxHighlighting;
    m_enableFolding = settings.m_enableFolding;
    m_enableIndent = settings.m_enableIndent;

    m_initialReadOnly = settings.m_initialReadOnly;
    m_initialOverType = settings.m_initialOverType;
    m_initialWrapMode = settings.m_initialWrapMode;

    m_enableDisplayEOL = settings.m_enableDisplayEOL;
    m_enableIndentGuide = settings.m_enableIndentGuide;
    m_enableShowLineNumbers = settings.m_enableShowLineNumbers;
    m_enableLongLineMarkers = settings.m_enableLongLineMarkers;
    m_enableShowWhiteSpace = settings.m_enableShowWhiteSpace;
    /// END OBSOLETE

    m_pointSize = settings.m_pointSize;
    m_faceName = settings.m_faceName;
    m_marginWidth = settings.m_marginWidth;

    m_findWholeWords = settings.m_findWholeWords;
    m_findMatchCase = settings.m_findMatchCase;
    m_findRegularExpression = settings.m_findRegularExpression;
}

/// Equality test
bool wbGlobalEditorSettings::operator== (const wbGlobalEditorSettings& settings)
{
    return (
    m_enableSyntaxHighlighting == settings.m_enableSyntaxHighlighting &&
    m_enableFolding == settings.m_enableFolding &&
    m_enableIndent == settings.m_enableIndent &&

    m_initialReadOnly == settings.m_initialReadOnly &&
    m_initialOverType == settings.m_initialOverType &&
    m_initialWrapMode == settings.m_initialWrapMode &&

    m_enableDisplayEOL == settings.m_enableDisplayEOL &&
    m_enableIndentGuide == settings.m_enableIndentGuide &&
    m_enableShowLineNumbers == settings.m_enableShowLineNumbers &&
    m_enableLongLineMarkers == settings.m_enableLongLineMarkers &&
    m_enableShowWhiteSpace == settings.m_enableShowWhiteSpace &&

    m_pointSize == settings.m_pointSize &&
    m_faceName == settings.m_faceName &&
    m_marginWidth == settings.m_marginWidth &&

    m_findWholeWords == settings.m_findWholeWords &&
    m_findMatchCase == settings.m_findMatchCase &&
    m_findRegularExpression == settings.m_findRegularExpression
        );
}


BEGIN_EVENT_TABLE(wbFindReplaceDialog, wxFindReplaceDialog)
    EVT_FIND(-1, wbFindReplaceDialog::OnFind)
    EVT_FIND_NEXT(-1, wbFindReplaceDialog::OnFind)
    EVT_FIND_REPLACE(-1, wbFindReplaceDialog::OnReplace)
    EVT_FIND_REPLACE_ALL(-1, wbFindReplaceDialog::OnReplaceAll)
    EVT_FIND_CLOSE(-1, wbFindReplaceDialog::OnClose)
END_EVENT_TABLE()

wxFindReplaceData wbFindReplaceDialog::sm_findData;

// stCardEditorTextCtrlType wbFindReplaceDialog::sm_currentCardInfo = stDescriptionCtrl;
// long wbFindReplaceDialog::sm_currentStartPosition = 0;
// pmDocument* wbFindReplaceDialog::sm_currentDocument = NULL;

wbFindReplaceDialog::wbFindReplaceDialog( wxWindow *parent, const wxString& title,
        long style):
    wxFindReplaceDialog( parent, & sm_findData, title, style )
{
    m_isFindReplace = ((style & wxFR_REPLACEDIALOG) != 0);
    m_codeEditorCtrl = NULL;

//    sm_currentDocument = NULL;
//    sm_currentStartPosition = 0; // offset into doc text

#if 0
    if (wxGetApp().GetMainFrame())
        wxGetApp().GetMainFrame()->SetFindReplaceDialog(this);
#endif
}

void wbFindReplaceDialog::OnFind(wxFindDialogEvent& event)
{
    wxString textToFind = event.GetFindString();
    bool matchCase = ((event.GetFlags() & wxFR_MATCHCASE) != 0);
    bool wholeWord = ((event.GetFlags() & wxFR_WHOLEWORD) != 0);
    bool down = ((event.GetFlags() & wxFR_DOWN) != 0);
    if (textToFind.IsEmpty())
    {
        wxMessageBox (_("Please enter a search string."),
                      _("Find Text"), wxOK | wxICON_INFORMATION, this);
        return;
    }

    int stcFlags = 0;
    if (matchCase)
        stcFlags |= wxSTC_FIND_MATCHCASE;
    if (wholeWord)
        stcFlags |= wxSTC_FIND_WHOLEWORD;
    if (wxGetApp().GetEditorSettings().GetGlobalSettings().m_findRegularExpression)
        stcFlags |= wxSTC_FIND_REGEXP;

    if (m_codeEditorCtrl)
    {
        int pos = m_codeEditorCtrl->FindString(textToFind, stcFlags, down);
        if (pos >= 0)
        {
            m_codeEditorCtrl->SetSelection (pos, pos + textToFind.Length());
            m_codeEditorCtrl->EnsureCaretVisible();
        }
        else
        {
            wxMessageBox (wxString::Format(_("No more matches for \"%s\""), (const wxChar*) textToFind),
                _("Find Text"), wxOK | wxICON_INFORMATION, this);
        }
        // No, this is annoying (causes accidental edits after first find)
        // m_codeEditorCtrl->SetFocus ();
    }

    wxGetApp().GetEditorSettings().GetGlobalSettings().m_findWholeWords = wholeWord;
    wxGetApp().GetEditorSettings().GetGlobalSettings().m_findMatchCase = matchCase;        
}

void wbFindReplaceDialog::OnReplace(wxFindDialogEvent& event)
{
    bool matchCase = ((event.GetFlags() & wxFR_MATCHCASE) != 0);
    bool wholeWord = ((event.GetFlags() & wxFR_WHOLEWORD) != 0);
    bool down = ((event.GetFlags() & wxFR_DOWN) != 0);
    wxString textToFind = event.GetFindString();
    wxString replaceString = event.GetReplaceString();
    if (textToFind.IsEmpty())
    {
        wxMessageBox (_("Please enter a search string."),
                      _("Find Text"), wxOK | wxICON_INFORMATION, this);
        return;
    }

    int stcFlags = 0;
    if (matchCase)
        stcFlags |= wxSTC_FIND_MATCHCASE;
    if (wholeWord)
        stcFlags |= wxSTC_FIND_WHOLEWORD;
    if (wxGetApp().GetEditorSettings().GetGlobalSettings().m_findRegularExpression)
        stcFlags |= wxSTC_FIND_REGEXP;

    if (m_codeEditorCtrl)
    {
        int pos = m_codeEditorCtrl->GetSelectionStart();
        if (m_codeEditorCtrl->GetSelectionEnd() - m_codeEditorCtrl->GetSelectionStart() > 0)
        {
            m_codeEditorCtrl->ReplaceSelection(replaceString);
            m_codeEditorCtrl->SetSelection (pos, pos + replaceString.Length());
            m_codeEditorCtrl->EnsureCaretVisible();
        }

        pos = m_codeEditorCtrl->FindString(textToFind, stcFlags, down);
        if (pos >= 0)
        {
            m_codeEditorCtrl->SetSelection (pos, pos + textToFind.Length());
            m_codeEditorCtrl->EnsureCaretVisible();
        }
        else
        {
            wxMessageBox (wxString::Format(_("No more matches for \"%s\""), (const wxChar*) textToFind),
                _("Replace Text"), wxOK | wxICON_INFORMATION, this);
        }
        // Don't cause accidental edits
        // m_codeEditorCtrl->SetFocus ();
    }

    wxGetApp().GetEditorSettings().GetGlobalSettings().m_findWholeWords = wholeWord;
    wxGetApp().GetEditorSettings().GetGlobalSettings().m_findMatchCase = matchCase;        
}

void wbFindReplaceDialog::OnReplaceAll(wxFindDialogEvent& event)
{
    bool matchCase = ((event.GetFlags() & wxFR_MATCHCASE) != 0);
    bool wholeWord = ((event.GetFlags() & wxFR_WHOLEWORD) != 0);
    bool down = ((event.GetFlags() & wxFR_DOWN) != 0);
    wxString textToFind = event.GetFindString();
    wxString replaceString = event.GetReplaceString();

    if (textToFind.IsEmpty())
    {
        wxMessageBox (_("Please enter a search string."),
                      _("Find Text"), wxOK | wxICON_INFORMATION, this);
        return;
    }

    int stcFlags = 0;
    if (matchCase)
        stcFlags |= wxSTC_FIND_MATCHCASE;
    if (wholeWord)
        stcFlags |= wxSTC_FIND_WHOLEWORD;
    if (wxGetApp().GetEditorSettings().GetGlobalSettings().m_findRegularExpression)
        stcFlags |= wxSTC_FIND_REGEXP;

    if (m_codeEditorCtrl)
    {
        int count = 0;
        m_codeEditorCtrl->BeginUndoAction();
        while (m_codeEditorCtrl->FindString(textToFind, stcFlags, down) >= 0)
        {
            count ++;
            m_codeEditorCtrl->ReplaceTarget(replaceString);
        }
        m_codeEditorCtrl->EndUndoAction();
        if (count > 0)
        {
            wxString msg;
            msg.Printf(_("All occurrences of \"%s\" have been replaced by \"%s\"."), (const wxChar*) textToFind, (const wxChar*) replaceString);
            wxMessageBox(msg, _("Replace All"), wxOK | wxICON_INFORMATION, this);
        }
        // Don't cause accidental edits
        // m_codeEditorCtrl->SetFocus ();
    }

    wxGetApp().GetEditorSettings().GetGlobalSettings().m_findWholeWords = wholeWord;
    wxGetApp().GetEditorSettings().GetGlobalSettings().m_findMatchCase = matchCase;
}

void wbFindReplaceDialog::OnClose(wxFindDialogEvent& event)
{
    //bool matchCase = ((event.GetFlags() & wxFR_MATCHCASE) != 0);
    //bool wholeWord = ((event.GetFlags() & wxFR_WHOLEWORD) != 0);
    wbCodeEditorCtrl::SetFindReplaceDialog(NULL);
    Show(false);

    if (m_codeEditorCtrl)
        m_codeEditorCtrl->SetFocus();

    this->Destroy();
#if 0
    wxGetApp().GetSettings().m_searchIgnoreCase = !matchCase;
    wxGetApp().GetSettings().m_matchWholeWord = wholeWord;

    if (wxGetApp().GetMainFrame())
    {
        this->Destroy();
        wxGetApp().GetMainFrame()->SetFindReplaceDialog(NULL);
    }
#endif
}

