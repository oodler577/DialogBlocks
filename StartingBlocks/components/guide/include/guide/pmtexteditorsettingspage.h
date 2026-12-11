/////////////////////////////////////////////////////////////////////////////
// Name:        pmtexteditorsettingspage.h
// Purpose:     Text editor Settings Interface.
// Author:      Hans Van Leemputten
// Modified by:
// Created:     2003-03-20
// RCS-ID:      $Id: pmtexteditorsettingspage.h,v 1.1 2005/12/01 06:50:57 anthemion Exp $
// Copyright:   (c) CodeDragon team.
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _PM_PMTEXTEDITORSETTINGSPAGE_H_
#define _PM_PMTEXTEDITORSETTINGSPAGE_H_

#if defined(__GNUG__) && !defined(__APPLE__)
#pragma interface "cdsrceditor_settings.h"
#endif

class pmTextEditorSettings;

#include "guide/pmsettings.h"

#define ID_SRCEDITOR_SETTINGS_POINT_SIZE_COMBOBOX         2250
#define ID_SRCEDITOR_SETTINGS_FACENAME_COMBOBOX           2251
#define ID_SRCEDITOR_SETTINGS_LINENUM_CHECKBOX            2252
#define ID_SRCEDITOR_SETTINGS_FOLDING_CHECKBOX            2253
#define ID_SRCEDITOR_SETTINGS_TABSIZE_TEXTBOX             2254
#define ID_SRCEDITOR_SETTINGS_INDENTSIZE_TEXTBOX          2255
#define ID_SRCEDITOR_SETTINGS_SPACETAB_RADIOBTN           2256

/*!
 * Text editor settings page.
 */

class pmTextEditorSettingsPage: public pmSettingsPage
{
public:
    pmTextEditorSettingsPage(pmTextEditorSettings* settings, wxWindow *parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Helper function that actually creates all controls shown by this page
    void CreateControls();

    /// Handle a successfully end of the settings page.
    virtual void OnSettingsOK(pmSettingsDialog* parent);

    /// Event handlers.
    void OnFontChange(wxCommandEvent &event);

    /// Get the settings
    pmTextEditorSettings* GetSettings() const { return m_pSettings; }

protected:
    pmTextEditorSettings   *m_pSettings;
    wxFont                  m_EditorFont;
    wxComboBox             *m_pFacenameComboBox;
    wxComboBox             *m_pPointSizeComboBox;
    wxWindow               *m_pFontPreviewer;

protected:
    DECLARE_EVENT_TABLE()
    DECLARE_CLASS(pmTextEditorSettingsPage)
};


#define ID_SRCEDIT_PAGE_FILEEXT                 2300
#define ID_SRCEDIT_PAGE_LEXERTYPE               2301
#define ID_SRCEDIT_PAGE_USERKEYW                2302
#define ID_SRCEDIT_PAGE_TYPELIST                2303
#define ID_SRCEDIT_PAGE_PREVIEW                 2304
#define ID_SRCEDIT_PAGE_FONTSIZE                2305
#define ID_SRCEDIT_PAGE_FONTFACE                2306
#define ID_SRCEDIT_PAGE_TEXTSTYLE_BOLD          2307
#define ID_SRCEDIT_PAGE_TEXTSTYLE_ITALIC        2308
#define ID_SRCEDIT_PAGE_TEXTSTYLE_UNDERLINE     2309
#define ID_SRCEDIT_PAGE_TEXTCASE                2310
#define ID_SRCEDIT_PAGE_TEXTFCOLOUR             2311
#define ID_SRCEDIT_PAGE_TEXTBCOLOUR             2312


/*!
 * Style setting page for source code editor.
 */

class pmTextEditorStyleSettingsPage: public pmSettingsPage
{
public:
    /// Constructor.
    pmTextEditorStyleSettingsPage(wxWindow *parent, pmTextEditorSettings* overallSettings,
        pmTextEditorStyleSettings *styleSettings, int userIndex = -1);
    /// Destructor.
    ~pmTextEditorStyleSettingsPage();

    /// Helper function that actually creates all controls shown by this page
    void CreateControls();

    /// can this page handle user keywords or not?
    bool CanHaveUserKeywords() { return m_UserKeywordIndex != -1; }

    /// Add a style setting line.
    void AddStyle(int styleIndex, const wxString &description, const wxString &word);

    /// Handle a successfully end of the settings page.
    virtual void OnSettingsOK(pmSettingsDialog* parent);

    /// Static helper to create the corect style page for the given lexer.
    static pmTextEditorStyleSettingsPage *CreateStylePageForLexer(int lexer, wxWindow *parent, pmTextEditorSettings *overallSettings, pmTextEditorStyleSettings *settings);

    /// Event handlers.
    void OnSelectType(wxCommandEvent &event);
    void OnFontName(wxCommandEvent &event);
    void OnFontSize(wxCommandEvent &event);
    void OnStyleBold(wxCommandEvent &event);
    void OnStyleItalic(wxCommandEvent &event);
    void OnStyleUnderline(wxCommandEvent &event);
    void OnCaseStyle(wxCommandEvent &event);
    void OnFColour(wxCommandEvent &event);
    void OnBColour(wxCommandEvent &event);

    /// Get the settings
    pmTextEditorSettings* GetSettings() const { return m_overallSettings; }

protected:
    /// Helper funtion that gets called when a user selects a item in the list.
    virtual void DoSetSelection(int index);

private:
    int                    m_startFontSize;    // Minimal size of the font the user can select.
                                               // Default: 5
    int                    m_endFontSize;      // Maximal size of the font the user can select.
                                               // Default: 30

protected:
    pmTextEditorStyleSettings *m_pSettings;        // Settings to load from and save to.
    pmTextEditorSettings*  m_overallSettings;
    int                    m_StyleSize;        // Helper for adding different styles.
    int                    m_UserKeywordIndex; // Index of the user keyword holder
                                               // Default: -1

    // Pointers to controls used by this page.
    wxTextCtrl            *m_pFileExt_Text;
    wxTextCtrl            *m_pLexerType_Text;
    wxTextCtrl            *m_pUserKeyW_Text;
    wxListBox             *m_pStyle_Listbox;
    wxWindow              *m_pPreview_Box;
    wxWindow              *m_pDefaultPreview_Box;
    wxComboBox            *m_pFacenameComboBox;
    wxComboBox            *m_pPointSizeComboBox;
    wxRadioBox            *m_pCase_Radiobox;
    wxCheckBox            *m_pStyle_Bold_Checkbox;
    wxCheckBox            *m_pStyle_Italic_Checkbox;
    wxCheckBox            *m_pStyle_Underline_Checkbox;
    // The sizer holding the m_pPreview_Box Ctrl!
    wxBoxSizer            *m_pPreview_Sizer;
protected:
    DECLARE_EVENT_TABLE()
    DECLARE_CLASS(pmTextEditorStyleSettingsPage)
};


/*!
 * Fake source code editor settings page.
 */

class pmFakeTextEditorStyleSettingsPage: public pmSettingsPage
{
public:
    pmFakeTextEditorStyleSettingsPage(pmTextEditorSettings* overallSettings, wxWindow *parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    /// Handle a successfully end of the settings page.
    virtual void OnSettingsOK(pmSettingsDialog* parent);

private:
    pmTextEditorSettings* m_overallSettings;
};

#endif
  // _PM_PMTEXTEDITORSETTINGSPAGE_H_


