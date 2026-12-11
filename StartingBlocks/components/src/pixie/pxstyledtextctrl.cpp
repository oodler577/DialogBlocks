/////////////////////////////////////////////////////////////////////////////
// Name:        pmstyledtextctrl.cpp
// Purpose:     Styled text control
// Author:      Hans Van Leemputten
// Modified by:
// Created:     2003-03-15
// RCS-ID:      $Id: pmstyledtextctrl.cpp,v 1.2 2006/06/02 01:55:22 anthemion Exp $
// Copyright:   (c) CodeDragon team.
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifdef __GNUG__
    #pragma implementation "pmstyledtextctrl.h"
#endif

// Includes other headers for precompiled compilation
#include <wx/wx.h>

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "guide/pmcontain.h"
#include "guide/pmframe.h"
#include "guide/pmtexteditorsettings.h"
#include "guide/pmstyledtextctrl.h"
#include "guide/pmutils.h"
#include "guide/pmsymbols.h"
#include "guide/pmprojman.h"

#include "wx/file.h"            // Needed for wxFile
#include "wx/tokenzr.h"         // Needed for wxStringTokenizer


/*
 * Helper Macros and functions for pmStyledTextCtrl.
 */

#define SetStyleInfo_Base(pConf, StyleSection, Func, Convert)\
    {\
        pConf->SetPath(StyleSection);\
        wxString strIndex;\
        long dummy;\
        bool bCont = pConf->GetFirstEntry(strIndex, dummy);\
        while (bCont)\
        {\
            if (strIndex.IsNumber())\
            {\
                wxString strValue;\
                if (pConf->Read(strIndex, &strValue))\
                    Func(wxAtoi(strIndex.c_str()), Convert(strValue));\
            }\
            bCont = pConf->GetNextEntry(strIndex, dummy);\
        }\
        pConf->SetPath(wxT(".."));\
    }

#define StringToString(String) \
    String
#define StringToColour(String) \
    pmStringToColour(String)

#define SetColourStyleInfo(pConf, StyleSection, Func)\
    SetStyleInfo_Base(pConf, StyleSection, Func, StringToColour)
#define SetStringStyleInfo(pConf, StyleSection, Func)\
    SetStyleInfo_Base(pConf, StyleSection, Func, StringToString)
#define SetIntStyleInfo(pConf, StyleSection, Func)\
    {\
        pConf->SetPath(StyleSection);\
        wxString strIndex;\
        long dummy;\
        bool bCont = pConf->GetFirstEntry(strIndex, dummy);\
        while (bCont)\
        {\
            if (strIndex.IsNumber())\
            {\
                int nValue;\
                if (pConf->Read(strIndex, &nValue))\
                    Func(wxAtoi(strIndex.c_str()), nValue);\
            }\
            bCont = pConf->GetNextEntry(strIndex, dummy);\
        }\
        pConf->SetPath(wxT(".."));\
    }

/*
 * Go To dialog, gives the user the change to specify what line the
 * current active should jump to.
 */
class wxGotoDialog: public wxDialog
{
public:
    wxGotoDialog(wxWindow *parent, int pos = 0)
        :wxDialog(parent, -1, _("Go To"), wxDefaultPosition, wxDefaultSize),
         m_pos(pos)
    {
        wxBoxSizer *sizer = new wxBoxSizer(wxVERTICAL);
        wxBoxSizer *top_sizer = new wxBoxSizer(wxHORIZONTAL);
        wxBoxSizer *input_sizer = new wxBoxSizer(wxVERTICAL);
        wxBoxSizer *button_sizer = new wxBoxSizer(wxVERTICAL);

        wxStaticText *line_stext = new wxStaticText(this, -1, _("&Line number:"));
        wxTextCtrl *goto_text = new wxTextCtrl(this, -1);
        wxButton *goto_btn = new wxButton(this, wxID_OK, _("&Go To"));
        wxButton *cancle_btn = new wxButton(this, wxID_CANCEL, _("&Cancel"));

        input_sizer->Add(1, 1, 1, wxGROW, 0);
        input_sizer->Add(line_stext, 0, wxALIGN_LEFT|wxALL, 0);
        input_sizer->Add(goto_text, 0, wxTOP|wxALIGN_LEFT|wxALL, 2);
        input_sizer->Add(1, 1, 1, wxGROW, 0);
        button_sizer->Add(goto_btn, 0, wxALIGN_RIGHT|wxALL, 0);
        button_sizer->Add(cancle_btn, 0, wxTOP|wxALIGN_RIGHT, 2);
        top_sizer->Add(input_sizer, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 4);
        top_sizer->Add(button_sizer, 0, wxALIGN_CENTER_VERTICAL|wxALL, 0);

        sizer->Add(top_sizer, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 4);

        SetSizer(sizer);
        SetAutoLayout(TRUE);
        sizer->Fit(this);

        goto_text->SetValidator(pmIntValidator(&m_pos));
        goto_btn->SetDefault();
        //goto_text->SetSelection(-1, -1);
    }

    int GetLine() { return m_pos; }
protected:
    int     m_pos;
};


/*
 * pmStyledTextCtrl
 */

IMPLEMENT_CLASS(pmStyledTextCtrl, wxStyledTextCtrl)

BEGIN_EVENT_TABLE(pmStyledTextCtrl, wxStyledTextCtrl)
    EVT_MENU(wxID_UNDO, pmStyledTextCtrl::OnUndo)
    EVT_MENU(wxID_REDO, pmStyledTextCtrl::OnRedo)
    EVT_MENU(wxID_CUT, pmStyledTextCtrl::OnCut)
    EVT_MENU(wxID_COPY, pmStyledTextCtrl::OnCopy)
    EVT_MENU(wxID_PASTE, pmStyledTextCtrl::OnPaste)
    EVT_MENU(pmID_GOTO, pmStyledTextCtrl::OnGoto)
    EVT_MENU(wxID_FIND, pmStyledTextCtrl::OnFind)
    EVT_MENU(pmID_REPLACE, pmStyledTextCtrl::OnReplace)

    EVT_UPDATE_UI(wxID_UNDO, pmStyledTextCtrl::OnUpdateUndo)
    EVT_UPDATE_UI(wxID_REDO, pmStyledTextCtrl::OnUpdateRedo)
    EVT_UPDATE_UI(wxID_CUT, pmStyledTextCtrl::OnUpdateCut)
    EVT_UPDATE_UI(wxID_COPY, pmStyledTextCtrl::OnUpdateCopy)
    EVT_UPDATE_UI(wxID_PASTE, pmStyledTextCtrl::OnUpdatePaste)
    EVT_UPDATE_UI(pmID_GOTO, pmStyledTextCtrl::OnUpdateGoto)
    EVT_UPDATE_UI(wxID_FIND, pmStyledTextCtrl::OnUpdateFind)
    EVT_UPDATE_UI(pmID_REPLACE, pmStyledTextCtrl::OnUpdateReplace)

    EVT_STC_CHANGE(-1, pmStyledTextCtrl::OnCtrlChanged)
    EVT_STC_MODIFIED(-1, pmStyledTextCtrl::OnCtrlModified)
    EVT_STC_MARGINCLICK(-1, pmStyledTextCtrl::OnCtrlMarginClick)

    EVT_FIND(-1, pmStyledTextCtrl::OnFindCmd)
    EVT_FIND_NEXT(-1, pmStyledTextCtrl::OnFindCmd)
    EVT_FIND_REPLACE(-1, pmStyledTextCtrl::OnReplaceCmd)
    EVT_FIND_REPLACE_ALL(-1, pmStyledTextCtrl::OnReplaceAllCmd)
END_EVENT_TABLE()

pmStyledTextCtrl::pmStyledTextCtrl(pmTextEditorSettings* settings, pmTextEditorStyleSettings* styleSettings, wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style)
    :wxStyledTextCtrl(parent, id, pos, size, style | wxSUNKEN_BORDER),
     m_bLinenumberMargin(FALSE),
     m_FoldingMargin(-1),
     m_HelperLineCount(0),
     m_settings(settings),
     m_styleSettings(styleSettings)
{
    m_SharedCountMargin[0] = 0; // Init Margin 1
    m_SharedCountMargin[1] = 0; // Init Margin 2

    // Init the control with this text.
    CleanSetText(value);

    // Make sure the Ctrl is like the user likes it to be
    if (m_settings)
        AssignStyleSettings(m_settings, m_styleSettings);
}

void pmStyledTextCtrl::OnUndo(wxCommandEvent& WXUNUSED(event))
{
    if (CanUndo())
        Undo();
}

void pmStyledTextCtrl::OnRedo(wxCommandEvent& WXUNUSED(event))
{
    if (CanRedo())
        Redo();
}

void pmStyledTextCtrl::OnCut(wxCommandEvent& WXUNUSED(event))
{
    if (!GetReadOnly() && !GetSelectedText().IsEmpty())
        Cut();
}

void pmStyledTextCtrl::OnCopy(wxCommandEvent& WXUNUSED(event))
{
    if (!GetSelectedText().IsEmpty())
        Copy();
}

void pmStyledTextCtrl::OnPaste(wxCommandEvent& WXUNUSED(event))
{
    if (CanPaste())
        Paste();
}

void pmStyledTextCtrl::OnGoto(wxCommandEvent& WXUNUSED(event))
{
    wxGotoDialog dlg(NULL, GetCurrentLine()+1);
    if (dlg.ShowModal() == wxID_OK)
    {
        int line = dlg.GetLine() - 1;
        EnsureVisibleEnforcePolicy(line);
        GotoLine(line);
    }
}

void pmStyledTextCtrl::OnFind(wxCommandEvent& WXUNUSED(event))
{
    wxString sel(GetSelectedText());
    if (!sel.IsEmpty())
        pmGetProjectManager().GetFindReplaceData().SetFindString(sel);

    if (pmGetProjectManager().GetCurrentFrame())
        pmGetProjectManager().GetCurrentFrame()->ActivateFindDialog();
}

void pmStyledTextCtrl::OnReplace(wxCommandEvent& WXUNUSED(event))
{
    wxString sel(GetSelectedText());
    if (!sel.IsEmpty())
        pmGetProjectManager().GetFindReplaceData().SetFindString(sel);

    if (pmGetProjectManager().GetCurrentFrame())
        pmGetProjectManager().GetCurrentFrame()->ActivateFindReplaceDialog();
}

void pmStyledTextCtrl::OnFindCmd(wxFindDialogEvent& event)
{
    bool bMultiDocSearch = FALSE;
    pmGetProjectManager().GetConfigValue(wxT("FindReplace/DocWrapFind"), bMultiDocSearch);
    if (bMultiDocSearch)
    {
        bool fromstart = (event.GetClientData() != NULL); // Check we started traveling, if yes we need all the
                                                          // documents except the original one from the start.
        if (!DoFindCmd(event.GetFindString(), event.GetFlags(), pmFIND_MSG, TRUE, fromstart))
            event.Skip();
        else
            DoShowSelection();
    }
    else
    {
        DoFindCmd(event.GetFindString(), event.GetFlags(), pmFIND_MSG, FALSE);
    }
}

void pmStyledTextCtrl::OnReplaceCmd(wxFindDialogEvent& event)
{
    wxASSERT((event.GetFlags() & wxFR_DOWN) != 0); // This was designed for a down replace only!

    if (GetReadOnly())
    {
        event.Skip();   // Can't handel this event.
        return;
    }

    // Check if something is selected.
    DoCheckAndReplace(event.GetFindString(), event.GetReplaceString(), event.GetFlags());

    // Search for the Next/First thing to replace...
    bool bMultiDocSearch = FALSE;
    pmGetProjectManager().GetConfigValue(wxT("FindReplace/DocWrapReplace"), bMultiDocSearch);
    if (bMultiDocSearch)
    {
        bool fromstart = (event.GetClientData() != NULL); // Check we started traveling, if yes we need all the
                                                          // documents except the original one from the start.
        if (!DoFindCmd(event.GetFindString(), event.GetFlags(), pmREPLACE_MSG, TRUE, fromstart))
            event.Skip();
        else
            DoShowSelection();
    }
    else
    {
        DoFindCmd(event.GetFindString(), event.GetFlags(), pmREPLACE_MSG, FALSE);
    }
}

void pmStyledTextCtrl::OnReplaceAllCmd(wxFindDialogEvent& event)
{
    wxASSERT((event.GetFlags() & wxFR_DOWN) != 0); // This was designed for a down replace only!

    if (GetReadOnly())
    {
        event.Skip(); // Can't handel this event.
        return;
    }

    wxString findtext(event.GetFindString());
    wxString replacetext(event.GetReplaceString());
    int prev = GetSelectionStart();
    int startpos = prev;
    int textdiff = replacetext.Length() - findtext.Length();
    bool bWrapped = FALSE;

    // Start collecting all action from here on as one undo action!
    BeginUndoAction();

    // Check if something is selected.
    DoCheckAndReplace(event.GetFindString(), replacetext, event.GetFlags());

    bool fromstart = (event.GetClientData() != NULL); // Check we started traveling, if yes we need all the
                                                      // documents except the original one from the start.
    // Replace the rest of the document
    while (DoFindCmd(event.GetFindString(), event.GetFlags(), pmREPLACE_ALL_MSG, TRUE, fromstart))
    {
        int start = GetTargetStart();
        int pos = GetTargetEnd();

        // Detect find function wrapping.
        if (prev > start)
            bWrapped = TRUE;

        // Check that we don't go past the start pos again!
        if (!bWrapped || (bWrapped && startpos > start))
        {
            ReplaceTarget(replacetext);
            SetSelection(pos + textdiff, pos + textdiff);
        }
        else
        {
            // We finished!
            break;
        }

        // Correct start pos if needed.
        if (bWrapped)
            startpos += textdiff;
        // Set previouse position.
        prev = start;
    }

    // Show the caret...
    EnsureVisibleEnforcePolicy(LineFromPosition(GetSelectionEnd()));

    // End the undo block.
    EndUndoAction();

    bool bMultiDocSearch = FALSE;
    pmGetProjectManager().GetConfigValue(wxT("FindReplace/DocWrapReplace"), bMultiDocSearch);
    if (bMultiDocSearch)
        event.Skip();
    else
        DoShowFindMsgBox(findtext, pmREPLACE_ALL_MSG);
}

void pmStyledTextCtrl::OnUpdateUndo(wxUpdateUIEvent& event)
{
    event.Enable(CanUndo());
}

void pmStyledTextCtrl::OnUpdateRedo(wxUpdateUIEvent& event)
{
    event.Enable(CanRedo());
}

void pmStyledTextCtrl::OnUpdateCut(wxUpdateUIEvent& event)
{
    event.Enable(!GetReadOnly() && !GetSelectedText().IsEmpty());
}

void pmStyledTextCtrl::OnUpdateCopy(wxUpdateUIEvent& event)
{
    event.Enable(!GetSelectedText().IsEmpty());
}

void pmStyledTextCtrl::OnUpdatePaste(wxUpdateUIEvent& event)
{
    event.Enable(CanPaste());
}

void pmStyledTextCtrl::OnUpdateGoto(wxUpdateUIEvent& event)
{
    event.Enable(GetLineCount() > 1);
}

void pmStyledTextCtrl::OnUpdateFind(wxUpdateUIEvent& event)
{
    event.Enable(TRUE);
}

void pmStyledTextCtrl::OnUpdateReplace(wxUpdateUIEvent& event)
{
    event.Enable(!GetReadOnly());
}

void pmStyledTextCtrl::OnCtrlChanged(wxStyledTextEvent& WXUNUSED(event))
{
    // Todo: Check if this doesn't eat to many CPU cycles!
    pmViewContainerWindow* parent = (pmViewContainerWindow*) GetParent();
    if (parent->GetView() && parent->GetView()->GetDocument())
        parent->GetView()->GetDocument()->SetModified(GetModify());
}

void pmStyledTextCtrl::OnCtrlModified(wxStyledTextEvent& event)
{
    // See if need to adjust any thing for showing line numbers ok...
    if (m_bLinenumberMargin && event.m_linesAdded != 0)
    {
        int curCount = GetLineCount();
        if (curCount != m_HelperLineCount)
        {
            const wxString &strLine = wxString::Format(wxT("%d_"), curCount);
            if (strLine.Length() != wxString::Format(wxT("%d_"), m_HelperLineCount).Length())
            {
                int width = TextWidth(wxSTC_STYLE_LINENUMBER, strLine);
                SetMarginWidth(0,width);
            }

            m_HelperLineCount = curCount;
        }
    }
}

void pmStyledTextCtrl::OnCtrlMarginClick(wxStyledTextEvent& event)
{
    if (event.GetMargin() == m_FoldingMargin)
    {
        int lineClick = LineFromPosition(event.GetPosition());
        int levelClick = GetFoldLevel(lineClick);

        if ((levelClick & wxSTC_FOLDLEVELHEADERFLAG) > 0)
        {
            // Fold or unfold the fold that was clicked on.
            ToggleFold(lineClick);
        }
    }
}

bool pmStyledTextCtrl::LoadFile(const wxString &filename)
{
    // load file and clear undo history.
    if (filename.IsEmpty())
        return FALSE;

    wxFile file (filename);
    if (!file.IsOpened())
        return FALSE;

    long lng = file.Length();
    if (lng > 0)
    {
        wxString buf;
        wxChar* buff = buf.GetWriteBuf(lng);
        file.Read(buff, lng);
        buf.UngetWriteBuf();
        file.Close();

        CleanSetText(buf);
    }
    else
    {
        ClearAll();
    }

    return TRUE;
}

void pmStyledTextCtrl::CleanSetText(const wxString &s)
{
    // Temp disable modification recording.
    int mask = GetModEventMask();
    SetModEventMask(0);

    SetText(s);
    EmptyUndoBuffer();

    // See if need to adjust any thing for showing line numbers ok...
    if (m_bLinenumberMargin)
    {
        m_HelperLineCount = GetLineCount();
        int width = TextWidth(wxSTC_STYLE_LINENUMBER, wxString::Format(wxT("%d_"), m_HelperLineCount));
        SetMarginWidth(0,width);
    }

    // Restore Mod mask.
    SetModEventMask(mask);
}

void pmStyledTextCtrl::AssignStyleSettings(pmTextEditorSettings* settings, pmTextEditorStyleSettings* styleSettings)
{
    if (!settings)
        settings = m_settings;

    if (!styleSettings)
        styleSettings = m_styleSettings;

    if (!settings)
        return;

    // Set the font to use.
    StyleSetFont(wxSTC_STYLE_DEFAULT, (wxFont&)settings->m_EditorFont);
    StyleClearAll();

#if 0
    // Set the lexer and keywords, etc...
    if (((pmViewContainerWindow *)GetParent())->GetView())
    {
        pmDocument *doc = ((pmViewContainerWindow *)GetParent())->GetView()->GetDocument();
        wxASSERT( doc != NULL );
        pmDocumentTemplate* docTempl = pmGetProjectManager().FindTemplateByType(doc->GetTypeName());
        wxASSERT( docTempl != NULL );

        pmTextEditorStyleSettings *styleSettings = settings->FindStyleForFileExt(docTempl->GetDefaultExtension());
#endif
        if (styleSettings)
        {
            SetLexer(styleSettings->GetLexer());
            wxConfigBase *pConfig = styleSettings->GetConfig();
            wxASSERT(pConfig != NULL);

            SetStringStyleInfo(pConfig, pmSTC_CONFIGPATH_KEYWORDS, SetKeyWords)

            SetStringStyleInfo(pConfig, pmSTC_CONFIGPATH_FACENAME, StyleSetFaceName)
            SetIntStyleInfo(pConfig, pmSTC_CONFIGPATH_FONTSIZE, StyleSetSize)

            SetColourStyleInfo(pConfig, pmSTC_CONFIGPATH_FOREGROUND, StyleSetForeground)
            SetColourStyleInfo(pConfig, pmSTC_CONFIGPATH_BACKGROUND, StyleSetBackground)

            SetStringStyleInfo(pConfig, pmSTC_CONFIGPATH_STYLE, pmStyleSetFontStyle)
            SetStringStyleInfo(pConfig, pmSTC_CONFIGPATH_CASE, pmStyleSetFontCase)
            SetStringStyleInfo(pConfig, pmSTC_CONFIGPATH_VISIBLE, pmStyleSetVisible)

            // TBD:: Add EOL style settings...
        }
#if 0
    }
#endif

    // Set Margin types.
    SetMarginType(0, wxSTC_MARGIN_NUMBER);
    SetMarginType(1, wxSTC_MARGIN_SYMBOL);
    SetMarginType(2, wxSTC_MARGIN_SYMBOL);

    // Show line numbering.
    if (settings->UseLineNumberMargin())
    {
        m_bLinenumberMargin = TRUE;
        m_HelperLineCount = GetLineCount();

        // Show the line count margin.
        int width = TextWidth(wxSTC_STYLE_LINENUMBER, wxString::Format(wxT("%d_"), m_HelperLineCount));
        SetMarginWidth(0,width);
    }
    else
    {
        m_bLinenumberMargin = FALSE;
        m_HelperLineCount = 0;

        // Hide the margin.
        SetMarginWidth(0,0);
    }

    // Use folding if provided under the current lexer?
    if (settings->UseCodeFolding())
    {
        m_FoldingMargin = 2; /* Fornow: For now Hard coded! */
        m_SharedCountMargin[m_FoldingMargin - 1]++;

        SetProperty(wxT("fold"), wxT("1"));
        SetProperty(wxT("fold.compact"), wxT("1"));
        SetProperty(wxT("fold.symbols"), wxT("1"));

        SetFoldFlags(16); // Draw a folding (line) marker under the fold point when not expanded.
        //SetMarginType(m_FoldingMargin, wxSTC_MARGIN_SYMBOL); // Set the folding marging type.
        SetMarginMask(m_FoldingMargin, wxSTC_MASK_FOLDERS);  // Set up mask for folding symbols
        SetMarginSensitive(m_FoldingMargin, 1 /* TRUE */);   // this is needed to make the margin mouse-aware.

        int foldStyle = 1; // TBD: Fornow...
        if (foldStyle == 0) /* Style as used by Visual MingW */
        {
            MarkerDefine(wxSTC_MARKNUM_FOLDEROPEN,    wxSTC_MARK_MINUS, *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDER,        wxSTC_MARK_PLUS,  *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDERSUB,     wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDERTAIL,    wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDEREND,     wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDEROPENMID, wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDERMIDTAIL, wxSTC_MARK_EMPTY, *wxWHITE, *wxBLACK);
        }
        else if (foldStyle == 1) /* Style as documented on http://www.pyframe.com/wxdocs/stc/margins.html */
        {
            MarkerDefine(wxSTC_MARKNUM_FOLDEREND,     wxSTC_MARK_BOXPLUSCONNECTED,  *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDEROPENMID, wxSTC_MARK_BOXMINUSCONNECTED, *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDERMIDTAIL, wxSTC_MARK_TCORNER,           *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDERTAIL,    wxSTC_MARK_LCORNER,           *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDERSUB,     wxSTC_MARK_VLINE,             *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDER,        wxSTC_MARK_BOXPLUS,           *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDEROPEN,    wxSTC_MARK_BOXMINUS,          *wxWHITE, *wxBLACK);
        }
        else if (foldStyle == 2) /* Same style as style 1, but with Circles instead of boxes */
        {
            MarkerDefine(wxSTC_MARKNUM_FOLDEREND,     wxSTC_MARK_CIRCLEPLUSCONNECTED,  *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDEROPENMID, wxSTC_MARK_CIRCLEMINUSCONNECTED, *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDERMIDTAIL, wxSTC_MARK_TCORNER,              *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDERTAIL,    wxSTC_MARK_LCORNER,              *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDERSUB,     wxSTC_MARK_VLINE,                *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDER,        wxSTC_MARK_CIRCLEPLUS,           *wxWHITE, *wxBLACK);
            MarkerDefine(wxSTC_MARKNUM_FOLDEROPEN,    wxSTC_MARK_CIRCLEMINUS,          *wxWHITE, *wxBLACK);
        }
    }
    else
    {
        // Remove folding style...
        SetProperty(wxT("fold"), wxT("0"));
        SetProperty(wxT("fold.compact"), wxT("0"));
        SetProperty(wxT("fold.symbols"), wxT("0"));

        if (m_FoldingMargin != -1)
        {
            // Make sure all is unfolded...
            ShowLines(0, GetLineCount()-1); // Fixme: this is wrong, we should expand all folds,
                                            // not just mark them as visble!!! But the problem is
                                            // that I don't know a way to do this without iterating over all lines.
                                            // And this iteration way could turn out to be very slow!
            SetFoldFlags(0);

            SetMarginMask(m_FoldingMargin, ~wxSTC_MASK_FOLDERS);

            m_SharedCountMargin[m_FoldingMargin - 1]--;
            m_FoldingMargin = -1;
        }
    }

    // Check if we need to remove a not used margin 2?
    if (m_SharedCountMargin[1] > 0)
        SetMarginWidth(2, 16); // Set the margin to 16 px wide.
    else
        SetMarginWidth(2, 0);  // Hide margin

    // Set Tabs and Indention stuff.
    SetTabWidth(settings->GetTabWidth());
    SetIndent(settings->GetIndentWidth());
    SetUseTabs(!settings->TranslateTabsInSpaces());
    SetTabIndents(TRUE);
    SetBackSpaceUnIndents(TRUE);

    // Force the lexer to refresh the visible area, this is needed when for example
    // the user activates the folding feature... if we wouldn't do this no folding
    // points would be shown in the visible area of the control.
    if (GetLineCount() > 1)
        Colourise(GetFirstVisibleLine(), GetFirstVisibleLine()+LinesOnScreen());
}

void pmStyledTextCtrl::pmStyleSetFontStyle(int index, const wxString &str)
{
    wxStringTokenizer tkz(str, wxT("|:;,"));  // Needed because user is allowd to say "bold|italic" etc.
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();

        if (token.CmpNoCase(pmSTC_FONTSTYLE_BOLD) == 0)
            StyleSetBold(index, true);
        if (token.CmpNoCase(pmSTC_FONTSTYLE_ITALIC)  == 0)
            StyleSetItalic(index, true);
        if (token.CmpNoCase(pmSTC_FONTSTYLE_UNDERLINE)  == 0)
            StyleSetUnderline(index, true);
    }
}

void pmStyledTextCtrl::pmStyleSetFontCase(int index, const wxString &str)
{
    if (str.CmpNoCase(pmSTC_FONTCASE_MIXED)  == 0)
        StyleSetCase(index, wxSTC_CASE_MIXED);
    if (str.CmpNoCase(pmSTC_FONTCASE_UPPER)  == 0)
        StyleSetCase(index, wxSTC_CASE_UPPER);
    if (str.CmpNoCase(pmSTC_FONTCASE_LOWER) == 0)
        StyleSetCase(index, wxSTC_CASE_LOWER);
}

void pmStyledTextCtrl::pmStyleSetVisible(int index, const wxString &str)
{
    if (str.CmpNoCase(wxT("false"))  == 0)
        StyleSetVisible (index, FALSE);
    if (str.CmpNoCase(wxT("true"))  == 0)
        StyleSetVisible (index, TRUE);
}

bool pmStyledTextCtrl::DoFindCmd(const wxString &findtext, const int flags, const int msg, const bool silent, const bool fromstart)
{
    if ((flags & wxFR_DOWN) == 0)
    {
        // Search in a up.
        if (fromstart)
            SetTargetStart(GetLength());
        else
            SetTargetStart(GetSelectionStart() - 1);
        SetTargetEnd(0);
    }
    else
    {
        // Search in a down.
        if (fromstart)
            SetTargetStart(0);
        else
            SetTargetStart(GetSelectionEnd());
        SetTargetEnd(GetLength());
    }

    // Set flags
    DoSetSearchFlags(flags);

    // Perform the search.
    int posFind = SearchInTarget(findtext);

    bool bWrapFind = TRUE;
    pmGetProjectManager().GetConfigValue(wxT("FindReplace/WrapFind"), bWrapFind);
    // Check if we need to continue the search in
    // the section that was not covered by the regular search.
    if (posFind == -1 && bWrapFind)
    {
        if ((flags & wxFR_DOWN) == 0)
        {
            // Search in a up.
            SetTargetEnd(GetTargetStart());
            SetTargetStart(GetLength());
        }
        else
        {
            // Search in a down.
            SetTargetEnd(GetTargetStart());
            SetTargetStart(0);
        }
        // Perform the wrap search.
        posFind = SearchInTarget(findtext);
    }

    if (!silent)
    {
        if (posFind != -1)
        {
            DoShowSelection();
            return TRUE;
        }
        else
        {
            DoShowFindMsgBox(findtext, msg);
            return FALSE;
        }
    }

    if (posFind != -1)
        return TRUE;
    else
        return FALSE;
}

bool pmStyledTextCtrl::DoCheckAndReplace(const wxString &findtext, const wxString &replacetext, const int flags)
{
    // Check if something is selected.
    int start = GetSelectionStart();
    int end = GetSelectionEnd();
    if (start != end)
    {
        // Check if the selection matches the content we search for.
        SetTargetStart(start);
        SetTargetEnd(end);
        DoSetSearchFlags(flags);
        int pos = SearchInTarget(findtext);
        if (start == pos && end == GetTargetEnd())
        {
            // Replace the selected text.
            ReplaceTarget(replacetext);
            SetSelection(pos, pos + replacetext.Length());

            return TRUE;
        }
    }

    return FALSE;
}

void pmStyledTextCtrl::DoSetSearchFlags(const int flags)
{
    int findFlags = 0;
    if ((flags & wxFR_MATCHCASE) != 0)
        findFlags |= wxSTC_FIND_MATCHCASE;
    if ((flags & wxFR_WHOLEWORD) != 0)
        findFlags |= wxSTC_FIND_WHOLEWORD;
    SetSearchFlags(findFlags);
}

void pmStyledTextCtrl::DoShowFindMsgBox(const wxString &findtext, const int msg)
{
    //wxBell();
    switch(msg)
    {
    case pmFIND_MSG:
        wxMessageBox(_("Cannot find the string \"") + findtext + wxT("\""),
            _("Find string"), wxOK | wxICON_EXCLAMATION, this);
        break;
    case pmREPLACE_MSG:
    case pmREPLACE_ALL_MSG:
        wxMessageBox(_("Finished searching for \"") + findtext + wxT("\""),
            _("Find string"), wxOK | wxICON_EXCLAMATION, this);
        break;
    }
}

void pmStyledTextCtrl::DoShowSelection()
{
    int start = GetTargetStart();
    int end = GetTargetEnd();
    {   // Next block of code make sure that the caret is visible
        // and that the code gets unfolded if needed.
        int lineStart = LineFromPosition(wxMin(start, end));
        int lineEnd = LineFromPosition(wxMax(start, end));
        int line;
        for (line = lineStart; line <= lineEnd; line++)
            EnsureVisibleEnforcePolicy(line);
    }
    SetSelection(start, end);
}


