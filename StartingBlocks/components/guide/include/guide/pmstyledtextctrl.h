/////////////////////////////////////////////////////////////////////////////
// Name:        pmstyledtextctrl.h
// Purpose:     Styled text control
// Author:      Hans Van Leemputten
// Modified by:
// Created:     2003-03-24
// RCS-ID:      $Id: pmstyledtextctrl.h,v 1.1 2005/12/01 06:50:57 anthemion Exp $
// Copyright:   (c) CodeDragon team.
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMSTYLEDTEXTCTRL_H_
#define _PM_PMSTYLEDTEXTCTRL_H_

#if defined(__GNUG__) && !defined(__APPLE__)
#pragma interface "pmstyledtextctrl.h"
#endif

#include "wx/stc/stc.h"         // Needed for wxStyledTextCtrl
#include "wx/fdrepdlg.h"        // Needed for find/replace events.

#define pmFIND_MSG 1
#define pmREPLACE_MSG 2
#define pmREPLACE_ALL_MSG 3

/*!
 * pmStyledTextCtrl: a kind of wxStyledTextCtrl.
 */

class pmStyledTextCtrl: public wxStyledTextCtrl
{
public:
    pmStyledTextCtrl(pmTextEditorSettings* settings, pmTextEditorStyleSettings* styleSettings, wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString,
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);

//// Event handlers

    void OnUndo(wxCommandEvent& event);
    void OnRedo(wxCommandEvent& event);
    void OnCut(wxCommandEvent& event);
    void OnCopy(wxCommandEvent& event);
    void OnPaste(wxCommandEvent& event);
    void OnGoto(wxCommandEvent& event);
    void OnFind(wxCommandEvent& event);
    void OnReplace(wxCommandEvent& event);

    void OnFindCmd(wxFindDialogEvent& event);
    void OnReplaceCmd(wxFindDialogEvent& event);
    void OnReplaceAllCmd(wxFindDialogEvent& event);

    void OnUpdateUndo(wxUpdateUIEvent& event);
    void OnUpdateRedo(wxUpdateUIEvent& event);
    void OnUpdateCut(wxUpdateUIEvent& event);
    void OnUpdateCopy(wxUpdateUIEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);
    void OnUpdateGoto(wxUpdateUIEvent& event);
    void OnUpdateFind(wxUpdateUIEvent& event);
    void OnUpdateReplace(wxUpdateUIEvent& event);
    
    void OnCtrlChanged(wxStyledTextEvent& event);
    void OnCtrlModified(wxStyledTextEvent& event);
    void OnCtrlMarginClick(wxStyledTextEvent& event);

//// operations

    /// Load the text stored in the specified file into the control.
    bool LoadFile(const wxString &filename);

    /// Set the text value of the STC Ctrl without triggering a modify event.
    void CleanSetText(const wxString &s);

    /// Assign saved styles as known by the settings class.
    void AssignStyleSettings(pmTextEditorSettings* settings = NULL, pmTextEditorStyleSettings* styleSettings = NULL);

//// accessors
    void SetSettings(pmTextEditorSettings* settings) { m_settings = settings; }
    pmTextEditorSettings* GetSettings() const { return m_settings; }

    void SetStyleSettings(pmTextEditorStyleSettings* styleSettings) { m_styleSettings = styleSettings; }
    pmTextEditorStyleSettings* GetStyleSettings() const { return m_styleSettings; }

protected:
    /// Helper function to make it easy for loading specific font styles.
    void pmStyleSetFontStyle(int index, const wxString &str);

    /// Helper function to make it easy for loading specific font Cases.
    void pmStyleSetFontCase(int index, const wxString &str);

    /// Helper function to make it easy for loading specific visibility state of a style.
    void pmStyleSetVisible(int index, const wxString &str);

    /// Helper that helps perform a text search in the document.
    /// Param: findtext is the text to search for.
    /// Param: flags, see wxWin docs => wxFindReplaceFlags.
    /// Param: msg, indicates what message to show if needed...
    /// Param: silent, if true the caret is not made visible if found nor 
    ///                a dialog to inform the user is shown.
    /// Param: fromstart, if true it indicates the target area is the complete document.
    bool DoFindCmd(const wxString &findtext, const int flags, const int msg, const bool silent, const bool fromstart = FALSE);

    /// Check if the current selected text matches what was requested and 
    /// if it does replace it with the new text.
    bool DoCheckAndReplace(const wxString &findtext, const wxString &replacetext, const int flags);

    /// Helper to translate and set wxFindReplaceFlags style flags to STC style flags.
    void DoSetSearchFlags(const int flags);

    /// Helper that shows the appropriate end of find/replace [all] message.
    void DoShowFindMsgBox(const wxString &findtext, const int msg);

    /// Helper to translate the current target selection to a cursor selection.
    void DoShowSelection();

protected:
    int     m_SharedCountMargin[2]; // Count of user option sharing a margin 1 and 2.
                                 // Note: m_SharedCountMargin[0] == Margin 1
    bool    m_bLinenumberMargin; // Default: FALSE (= not displayed). 
                                 // Note: This is a bool value as the margin 
                                 // used for showing line numbers is always 0.
    int     m_FoldingMargin;     // Default: -1, this means no folding margine 
                                 // is set, else the margine used for folding.

private:
    int     m_HelperLineCount;   // Internal helper var for speeding line change detection.
    pmTextEditorSettings*       m_settings;
    pmTextEditorStyleSettings*  m_styleSettings;

private:
    DECLARE_CLASS(pmStyledTextCtrl)
    DECLARE_EVENT_TABLE()
};

#endif
  // _PM_PMSTYLEDTEXTCTRL_H_

