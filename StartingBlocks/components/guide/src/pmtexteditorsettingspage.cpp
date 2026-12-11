/////////////////////////////////////////////////////////////////////////////
// Name:        pmtexteditorsettingspage.cpp
// Purpose:     Text editor settings Interface.
// Author:      Hans Van Leemputten
// Modified by:
// Created:     2003-03-20
// RCS-ID:      $Id: pmtexteditorsettingspage.cpp,v 1.1 2005/12/01 06:51:04 anthemion Exp $
// Copyright:   (c) CodeDragon team.
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifdef __GNUG__
#pragma implementation "pmtexteditorsettingspage.h"
#endif

// Includes other headers for precompiled compilation
#include "wx/wx.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/stc/stc.h"
#include "guide/pmsettings.h"
#include "guide/pmutils.h"

#include "guide/pmtexteditorsettings.h"
#include "guide/pmtexteditorsettingspage.h"

#include "wx/tokenzr.h"
#include "wx/colordlg.h"

#define pmCASE_UNDEF -1
#define pmCASE_MIXED  0
#define pmCASE_UPPER  1
#define pmCASE_LOWER  2


/*!
 * pmFontPreviewer is a helper class (Based on wxFontPreviewer!)
 */
class pmFontPreviewer : public wxWindow
{
public:
    pmFontPreviewer(wxWindow *parent, const wxString &value)
        :wxWindow(parent, -1, wxDefaultPosition, wxSize(1, 25)),
         m_strValue(value),
         m_caseValue(pmCASE_UNDEF),
         m_bUseBackground(FALSE)
    {}

    /// Get/Set the case style setting.
    void SetCase(int newCase) { m_caseValue = newCase; }
    int GetCase() { return m_caseValue; }
    /// Set/Get state of the background...
    void SetUseBackGround(bool back) { m_bUseBackground = back; }
    bool GetUseBackGround() { return m_bUseBackground; }

protected:
    wxString m_strValue;
    int      m_caseValue;
    bool     m_bUseBackground;
private:
    void OnPaint(wxPaintEvent& event);
    DECLARE_EVENT_TABLE()
};

BEGIN_EVENT_TABLE(pmFontPreviewer, wxWindow)
    EVT_PAINT(pmFontPreviewer::OnPaint)
END_EVENT_TABLE()

void pmFontPreviewer::OnPaint(wxPaintEvent& WXUNUSED(event))
{
    wxPaintDC dc(this);

    wxSize size = GetSize();
    wxFont font = GetFont();

    dc.SetPen(*wxBLACK_PEN);
    dc.SetBrush(*wxWHITE_BRUSH);
    dc.DrawRectangle(0, 0, size.x, size.y);

    if ( font.Ok() )
    {
        dc.SetFont(font);
        // Calculate vertical centre
        long w, h;
        dc.GetTextExtent( wxT("X"), &w, &h);
        dc.SetTextForeground(GetForegroundColour());
        if (m_bUseBackground)
        {
            dc.SetBackgroundMode(wxSOLID);
            dc.SetTextBackground(GetBackgroundColour());
        }
        dc.SetClippingRegion(2, 2, size.x-4, size.y-4);

        wxString changeCase(m_strValue);
        switch(m_caseValue)
        {
        case pmCASE_UNDEF:
        case pmCASE_MIXED:
            break;
        case pmCASE_UPPER:
            changeCase.MakeUpper();
            break;
        case pmCASE_LOWER:
            changeCase.MakeLower();
            break;
        }
        dc.DrawText(changeCase, 10, size.y/2 - h/2);
        dc.DestroyClippingRegion();
    }
}

/*!
 * pmFileExtTextCtrl is a helper class that check for duplicated file extensions.
 */
class pmFileExtTextCtrl : public wxTextCtrl
{
public:
    pmFileExtTextCtrl(wxWindow *parent, wxWindowID id, pmTextEditorStyleSettings *info)
        :wxTextCtrl(parent, id),
         m_pInfo(info),
         m_bVeto(FALSE)
    {
    }

    bool VetoClose() { return m_bVeto; }

    void OnKillFocus(wxFocusEvent& event);

protected:
    pmTextEditorStyleSettings *m_pInfo;
    bool                   m_bVeto;

private:
    DECLARE_EVENT_TABLE()
};

BEGIN_EVENT_TABLE(pmFileExtTextCtrl, wxTextCtrl)
    EVT_KILL_FOCUS(pmFileExtTextCtrl::OnKillFocus)
END_EVENT_TABLE()

void pmFileExtTextCtrl::OnKillFocus(wxFocusEvent& event)
{
    pmTextEditorStyleSettingsPage* page = wxDynamicCast(GetParent(), pmTextEditorStyleSettingsPage);
    wxASSERT (page != NULL);

    if (page)
    {
        pmTextEditorSettings* settings = page->GetSettings();
        wxStringTokenizer tkz(GetValue(), wxT(":;,"));
        while (tkz.HasMoreTokens())
        {
            wxString token = tkz.GetNextToken();

            if (settings->FindStyleForFileExt(token, m_pInfo) != NULL)
            {
                m_bVeto = TRUE;
                wxMessageBox(_("File extension '") + token + _("' is already used by another style!"), _("File Extension Error"), wxICON_EXCLAMATION|wxOK|wxCENTRE);
                return;
            }
        }

        m_bVeto = FALSE;
    }
}


/*!
 * Text editor settings page.
 */

IMPLEMENT_CLASS(pmTextEditorSettingsPage, pmSettingsPage)

BEGIN_EVENT_TABLE(pmTextEditorSettingsPage, pmSettingsPage)
    EVT_COMBOBOX(ID_SRCEDITOR_SETTINGS_POINT_SIZE_COMBOBOX, pmTextEditorSettingsPage::OnFontChange)
    EVT_COMBOBOX(ID_SRCEDITOR_SETTINGS_FACENAME_COMBOBOX, pmTextEditorSettingsPage::OnFontChange)
END_EVENT_TABLE()

pmTextEditorSettingsPage::pmTextEditorSettingsPage(pmTextEditorSettings* settings, wxWindow *parent, wxWindowID id,
                                                 const wxPoint& pos, const wxSize& size,
                                                 long style)
    :pmSettingsPage(parent, id, pos, size, style),
     m_pSettings(settings)
{
    CreateControls();
}

void pmTextEditorSettingsPage::CreateControls()
{
    wxWindow* parent = this;

    m_EditorFont = m_pSettings->m_EditorFont;

    // Get the available facenames
    pmFontEnumerator enumerator;
    enumerator.EnumerateFacenames();
    wxStringList faceNames = enumerator.GetFacenames();
    faceNames.Sort();
    int maxPointSize = 30;

    // Layout the controls.
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );
    wxBoxSizer *item1 = new wxBoxSizer( wxVERTICAL );

    wxStaticBox *fontoptions_sbox = new wxStaticBox( parent, -1, _("Font options") );
    wxStaticBoxSizer *fontoptions_sizer = new wxStaticBoxSizer( fontoptions_sbox, wxVERTICAL );

    wxBoxSizer *item4 = new wxBoxSizer( wxHORIZONTAL );

    // Setup the font face (name) selection.
    item4->Add(new wxStaticText(parent, -1, _("Font name:")), 0, wxALIGN_CENTRE_VERTICAL, 5);
    item4->Add(0, 0, 0, wxGROW | wxALL, 4); // spacer
    m_pFacenameComboBox = new wxComboBox(parent, ID_SRCEDITOR_SETTINGS_FACENAME_COMBOBOX,
                                         wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, (wxString*) NULL, wxCB_SORT|wxCB_READONLY);
    {
        int i;
        for (i = 0; i < faceNames.Number(); i++)
        {
            const wxString &faceName = faceNames[i];
            m_pFacenameComboBox->Append(faceName);

            if (m_EditorFont.GetFaceName() == faceName)
                m_pFacenameComboBox->SetSelection(i);
        }
    }
    // Fixme!!! the next if shouldn't be needed!!!
    //wxASSERT_MSG(m_pFacenameComboBox->GetSelection() != -1, wxT("Current Face name was not found!!!"));
    if (m_pFacenameComboBox->GetSelection() == -1)
        m_pFacenameComboBox->SetSelection(0);

    item4->Add(m_pFacenameComboBox, 1, wxALIGN_CENTER_HORIZONTAL, 5);
    item4->Add(5, 5, 0, wxGROW | wxALL, 5); // spacer

    // Setup the font size selection.
    item4->Add(new wxStaticText(parent, -1, _("Size :")), 0, wxALIGN_CENTRE_VERTICAL, 5);
    item4->Add(0, 0, 0, wxGROW | wxALL, 4); // spacer
    m_pPointSizeComboBox = new wxComboBox(parent, ID_SRCEDITOR_SETTINGS_POINT_SIZE_COMBOBOX,
                                          wxEmptyString, wxDefaultPosition, wxSize(40, 100), 0, (wxString*) NULL, wxCB_READONLY);
    {
        int i;
        wxString str;
        const int startSize = 5;
        for (i = startSize; i <= maxPointSize; i++)
        {
            str.Printf(wxT("%d"), i);
            m_pPointSizeComboBox->Append(str);

            if (m_EditorFont.GetPointSize() == i)
                m_pPointSizeComboBox->SetSelection(i - startSize);
        }
    }
    wxASSERT_MSG(m_pPointSizeComboBox->GetSelection() != -1, wxT("Current point size was not found!!!"));

    item4->Add(m_pPointSizeComboBox, 0, wxALIGN_CENTER_HORIZONTAL, 5);

    // Add a text control to give a sample of the given font.
    m_pFontPreviewer = new pmFontPreviewer(parent, wxT("ABCDEFGHIJKLMNOPQRSTUVWXYZ abcdefghijklmnopqrstuvwxyz"));
    m_pFontPreviewer->SetFont(m_EditorFont);
    m_pFontPreviewer->Refresh();

    fontoptions_sizer->Add(item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);
    fontoptions_sizer->Add(m_pFontPreviewer, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    item1->Add(fontoptions_sizer, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);
    // sizer space...
    item1->Add(10, 10, 0, wxALIGN_CENTRE, 5);

    /*
     * Extra editor style options.
     */
    wxStaticBox *styleoptions_sbox = new wxStaticBox( parent, -1, _("Style options") );
    wxStaticBoxSizer *styleoptions_sizer = new wxStaticBoxSizer( styleoptions_sbox, wxHORIZONTAL );

    // Add tab/indent style options.
    wxStaticBox *tabindent_sbox = new wxStaticBox(parent, -1, _("Tab/Indent options"));
    wxStaticBoxSizer *tabindent_sizer = new wxStaticBoxSizer(tabindent_sbox, wxHORIZONTAL);
    wxFlexGridSizer *tabindent_gridsizer = new wxFlexGridSizer(3, 2, 2);
    tabindent_gridsizer->AddGrowableCol(0);
    tabindent_gridsizer->AddGrowableCol(1);
    tabindent_gridsizer->AddGrowableCol(2);

    wxTextCtrl *tab_text = new wxTextCtrl(parent, ID_SRCEDITOR_SETTINGS_TABSIZE_TEXTBOX, wxEmptyString, wxDefaultPosition, wxSize(30, -1));
    wxTextCtrl *indent_text = new wxTextCtrl(parent, ID_SRCEDITOR_SETTINGS_INDENTSIZE_TEXTBOX, wxEmptyString, wxDefaultPosition, wxSize(30, -1));
    tab_text->SetMaxLength(2);
    indent_text->SetMaxLength(2);
    wxRadioButton *space_rbtn = new wxRadioButton(parent, ID_SRCEDITOR_SETTINGS_SPACETAB_RADIOBTN, wxT("Use spaces"));
    wxRadioButton *tab_rbtn = new wxRadioButton(parent, ID_SRCEDITOR_SETTINGS_SPACETAB_RADIOBTN, wxT("Use tab"));

    tabindent_gridsizer->Add(new wxStaticText(parent, -1, wxT("Tab size:")), 1, wxGROW|wxALIGN_CENTRE|wxALL, 0);
    tabindent_gridsizer->Add(tab_text, 0, wxALIGN_CENTRE|wxALL, 0);
    tabindent_gridsizer->Add(space_rbtn, 1, wxGROW|wxALIGN_CENTRE|wxLEFT, 4);
    tabindent_gridsizer->Add(new wxStaticText(parent, -1, wxT("Indent size:")), 1, wxGROW|wxALIGN_CENTRE|wxALL, 0);
    tabindent_gridsizer->Add(indent_text, 0, wxALIGN_CENTRE|wxALL, 0);
    tabindent_gridsizer->Add(tab_rbtn, 1, wxGROW|wxALIGN_CENTRE|wxLEFT, 4);

    tabindent_sizer->Add(tabindent_gridsizer, 1, wxGROW|wxALIGN_CENTRE|wxALL, 3);
    styleoptions_sizer->Add(tabindent_sizer, 0, wxGROW|wxALIGN_CENTRE|wxALL, 5);

    // Other editor options
    wxCheckBox *linenum_checkbox = new wxCheckBox( parent, ID_SRCEDITOR_SETTINGS_LINENUM_CHECKBOX, _("Line Numbering"), wxDefaultPosition, wxDefaultSize, 0 );
    styleoptions_sizer->Add( linenum_checkbox, 0, wxALIGN_CENTRE|wxALL, 5 );
    wxCheckBox *folding_checkbox = new wxCheckBox( parent, ID_SRCEDITOR_SETTINGS_FOLDING_CHECKBOX, _("Folding"), wxDefaultPosition, wxDefaultSize, 0 );
    styleoptions_sizer->Add( folding_checkbox, 0, wxALIGN_CENTRE|wxALL, 5 );

    // Set global sizer settings.
    item1->Add( styleoptions_sizer, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
    item0->Add( item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    // Set validators
    tab_text->SetValidator(pmIntValidator(&m_pSettings->m_nTabWidth));
    indent_text->SetValidator(pmIntValidator(&m_pSettings->m_nIndentWidth));
    space_rbtn->SetValidator(wxGenericValidator(&m_pSettings->m_bTabToSpaces));
    tab_rbtn->SetValue(!m_pSettings->m_bTabToSpaces);
    linenum_checkbox->SetValidator(wxGenericValidator(&m_pSettings->m_bUseLineNum));
    folding_checkbox->SetValidator(wxGenericValidator(&m_pSettings->m_bUseFolding));

    // Set Help info.
    FindWindow( ID_SRCEDITOR_SETTINGS_FACENAME_COMBOBOX )->SetHelpText(_("Select the font face name to use in the source editor."));
    FindWindow( ID_SRCEDITOR_SETTINGS_POINT_SIZE_COMBOBOX )->SetHelpText(_("Select the font size to use in the source editor."));
    tab_text->SetHelpText(_("Set the number of spaces used to represent a tab character."));
    indent_text->SetHelpText(_("Set the number of spaces used to represent one indent level."));
    space_rbtn->SetHelpText(_("Replace indent and tabs with spaces in the text."));
    tab_rbtn->SetHelpText(_("Don't replace indent and tabs with spaces in the text."));
    linenum_checkbox->SetHelpText(_("If checked, the editor will show line numbering."));
    folding_checkbox->SetHelpText(_("If checked, function folding feature is possible if supported by the set lexer."));

    SetHelpText(_("The Source code Editor settings dialog allows you to adjust a variety of view settings."));

    SetSizer(item0);
    SetAutoLayout( TRUE );
    item0->Fit(this);
}

void pmTextEditorSettingsPage::OnSettingsOK(pmSettingsDialog* parent)
{
    // Set the new font before updating...
    m_pSettings->m_EditorFont = m_EditorFont;

    // Notify that some settings could have changed...
    // m_pSettings->UpdateEditCtrlStyle(); ==> Done by the fake page!

    pmSettingsPage::OnSettingsOK(parent);
}

void pmTextEditorSettingsPage::OnFontChange(wxCommandEvent &event)
{
    int pointSize = wxAtoi(m_pPointSizeComboBox->GetValue());
    wxFont newFont(pointSize, wxDEFAULT, wxNORMAL, wxNORMAL, FALSE,
                    m_pFacenameComboBox->GetValue());

    if (newFont.Ok())
    {
        m_pFontPreviewer->SetFont(newFont);
        m_pFontPreviewer->Refresh();
        m_EditorFont = newFont;
    }
}

/*!
 * C/CPP style page.
 */
class pmCPPStyleSettingsPage : public pmTextEditorStyleSettingsPage
{
public:
    pmCPPStyleSettingsPage(wxWindow *parent, pmTextEditorSettings* overallSettings, pmTextEditorStyleSettings *settings)
        :pmTextEditorStyleSettingsPage(parent, overallSettings, settings, 1)
    {
        AddStyle(0, wxT("default"),             wxT("Sample Text")  );
        AddStyle(1, wxT("comment"),             wxT("/* Multi line */") );
        AddStyle(2, wxT("comment line"),        wxT("// Sigle line") );
        AddStyle(3, wxT("comment doc"),         wxT("Multi line style") );
        AddStyle(4, wxT("number"),              wxT("0123456789") );
        AddStyle(5, wxT("keyword"),             wxT("void int char") );
        AddStyle(6, wxT("string"),              wxT("\"Some text\"") );
        AddStyle(7, wxT("character"),           wxT("'a' 'A' 'b' 'B'") );
        AddStyle(8, wxT("uuid"),                wxT("???") );
        AddStyle(9, wxT("pre processor"),       wxT("#if #endif #define") );
        AddStyle(10,wxT("operator"),            wxT("= + - / *") );
        AddStyle(11,wxT("identifier"),          wxT("Code") );
        AddStyle(12,wxT("string eol"),          wxT("(EOL)") );
        AddStyle(13,wxT("verbatim"),            wxT("???") );
        AddStyle(14,wxT("regex"),               wxT("???") );
        AddStyle(15,wxT("doxy comment"),        wxT("/*! doxy comment */") );
        AddStyle(16,wxT("user keyword"),        wxT("MyKeyword") );
        AddStyle(17,wxT("doc keyword"),         wxT("@file @author") );
        AddStyle(18,wxT("doc keyword error"),   wxT("Error text") );

        // Note: ??? means that it still should get a good example text!
    }
};

/*!
 * PYTHON style page.
 */
class pmPythonStyleSettingsPage : public pmTextEditorStyleSettingsPage
{
public:
    pmPythonStyleSettingsPage(wxWindow *parent, pmTextEditorSettings* overallSettings, pmTextEditorStyleSettings *settings)
        :pmTextEditorStyleSettingsPage(parent, overallSettings, settings)
    {
        AddStyle(0, wxT("default"),      wxT("Sample Text")       );
        AddStyle(1, wxT("comment"),      wxT("# Signle line")     );
        AddStyle(2, wxT("number"),       wxT("0123456789")        );
        AddStyle(3, wxT("string"),       wxT("\"Some text\"")     );
        AddStyle(4, wxT("character"),    wxT("'a' 'A' 'b' 'B'")   );
        AddStyle(5, wxT("keyword"),      wxT("void int char")     );
        AddStyle(6, wxT("triple"),       wxT("???")     );
        AddStyle(7, wxT("triple double"),wxT("???")     );
        AddStyle(8, wxT("classname"),    wxT("Class Name")        );
        AddStyle(9, wxT("defname"),      wxT("???")     );
        AddStyle(10,wxT("operator"),     wxT("= + - / *")         );
        AddStyle(11,wxT("identifier"),   wxT("Code")              );
        AddStyle(12,wxT("commentblock"), wxT("???")     );
        AddStyle(13,wxT("stringeol"),    wxT("(EOL)")             );

        // Note: ??? means that it still should get a good example text!
    }
};

/*!
 * HTML style page.
 */
class pmHTMLStyleSettingsPage : public pmTextEditorStyleSettingsPage
{
public:
    pmHTMLStyleSettingsPage(wxWindow *parent, pmTextEditorSettings* overallSettings, pmTextEditorStyleSettings *settings)
        :pmTextEditorStyleSettingsPage(parent, overallSettings, settings)
    {
        AddStyle(0, wxT("default"),      wxT("Sample Text")       );
        AddStyle(1, wxT("tag"),          wxT("<Tag></Tag>")       );
        AddStyle(2, wxT("tag unknown"),  wxT("<UnknownTag></UnknownTag>"));
        AddStyle(3, wxT("attribute"),    wxT("Attrib=...")        );
        AddStyle(4, wxT("attribut unknown"), wxT("Unknown Attrib=..."));
        AddStyle(5, wxT("number"),       wxT("0123456789")        );
        AddStyle(6, wxT("doublestring"), wxT("=\"Value\"")        );
        AddStyle(7, wxT("singlestring"), wxT("='Value'")          );
        AddStyle(8, wxT("other"),        wxT("Other text")        );
        AddStyle(9, wxT("comment"),      wxT("<!-- Comment -->")  );
        AddStyle(10,wxT("entity"),       wxT("???")             );
        AddStyle(11,wxT("tagend"),       wxT("???")             );
        AddStyle(12,wxT("xmlstart"),     wxT("???")             );
        AddStyle(13,wxT("xmlend"),       wxT("???")             );
        AddStyle(14,wxT("script"),       wxT("???")             );
        AddStyle(15,wxT("asp"),          wxT("???")             );
        AddStyle(16,wxT("aspat"),        wxT("???")             );
        AddStyle(17, wxT("cdata"),       wxT("???")             );
        AddStyle(18, wxT("question"),    wxT("???")             );
        AddStyle(19, wxT("value"),       wxT("???")             );
        AddStyle(20, wxT("xccomment"),   wxT("???")             );
        AddStyle(21, wxT("sgml default"),    wxT("???")         );
        AddStyle(22, wxT("sgml command"),    wxT("???")         );
        AddStyle(23, wxT("sgml 1st param"),  wxT("???")         );
        AddStyle(24, wxT("sgml doublestring"), wxT("???")       );
        AddStyle(25, wxT("sgml simplestring"), wxT("???")       );
        AddStyle(26, wxT("sgml error"),  wxT("???")             );
        AddStyle(27, wxT("sgml special"),wxT("???")             );
        AddStyle(28, wxT("sgml entity"), wxT("???")             );
        AddStyle(29, wxT("sgml comment"),wxT("???")             );
        AddStyle(30, wxT("sgml param comment"), wxT("???")      );
        AddStyle(31, wxT("sgml block default"), wxT("???")      );

        // Note: ??? means that it still should get a good example text!
    }
};

/*!
 * XML style page.
 */
class pmXMLStyleSettingsPage : public pmTextEditorStyleSettingsPage
{
public:
    pmXMLStyleSettingsPage(wxWindow *parent, pmTextEditorSettings* overallSettings, pmTextEditorStyleSettings *settings)
        :pmTextEditorStyleSettingsPage(parent, overallSettings, settings)
    {
        AddStyle(0, wxT("default"),      wxT("Sample Text")       );
        AddStyle(1, wxT("tag"),          wxT("<Tag></Tag>")       );
        AddStyle(2, wxT("tag unknown"),  wxT("<UnknownTag></UnknownTag>"));
        AddStyle(3, wxT("attribute"),    wxT("Attrib=...")        );
        AddStyle(4, wxT("attribut unknown"), wxT("Unknown Attrib=..."));
        AddStyle(5, wxT("number"),       wxT("0123456789")        );
        AddStyle(6, wxT("doublestring"), wxT("=\"Value\"")        );
        AddStyle(7, wxT("singlestring"), wxT("='Value'")          );
        AddStyle(8, wxT("other"),        wxT("Other text")        );
        AddStyle(9, wxT("comment"),      wxT("<!-- Comment -->")  );
        AddStyle(10,wxT("entity"),       wxT("???")             );
        AddStyle(11,wxT("tagend"),       wxT("???")             );
        AddStyle(12,wxT("xmlstart"),     wxT("???")             );
        AddStyle(13,wxT("xmlend"),       wxT("???")             );
        AddStyle(14,wxT("script"),       wxT("???")             );
        AddStyle(15,wxT("asp"),          wxT("???")             );
        AddStyle(16,wxT("aspat"),        wxT("???")             );
        AddStyle(17, wxT("cdata"),       wxT("???")             );
        AddStyle(18, wxT("question"),    wxT("???")             );
        AddStyle(19, wxT("value"),       wxT("???")             );
        AddStyle(20, wxT("xccomment"),   wxT("???")             );
        AddStyle(21, wxT("sgml default"),    wxT("???")         );
        AddStyle(22, wxT("sgml command"),    wxT("???")         );
        AddStyle(23, wxT("sgml 1st param"),  wxT("???")         );
        AddStyle(24, wxT("sgml doublestring"), wxT("???")       );
        AddStyle(25, wxT("sgml simplestring"), wxT("???")       );
        AddStyle(26, wxT("sgml error"),  wxT("???")             );
        AddStyle(27, wxT("sgml special"),wxT("???")             );
        AddStyle(28, wxT("sgml entity"), wxT("???")             );
        AddStyle(29, wxT("sgml comment"),wxT("???")             );
        AddStyle(30, wxT("sgml param comment"), wxT("???")      );
        AddStyle(31, wxT("sgml block default"), wxT("???")      );

        // Note: ??? means that it still should get a good example text!
    }
};

/*!
 * Perl style page.
 */
class pmPerlStyleSettingsPage : public pmTextEditorStyleSettingsPage
{
public:
    pmPerlStyleSettingsPage(wxWindow *parent, pmTextEditorSettings* overallSettings, pmTextEditorStyleSettings *settings)
        :pmTextEditorStyleSettingsPage(parent, overallSettings, settings)
    {
        AddStyle(0, wxT("default"), wxT("???")      );
        AddStyle(1, wxT("error"), wxT("???")      );
        AddStyle(2, wxT("commentline (single line)"), wxT("???")      );
        AddStyle(3, wxT("pop (multi line)"), wxT("???")      );
        AddStyle(4, wxT("number"), wxT("???")      );
        AddStyle(5, wxT("word"), wxT("???")      );
        AddStyle(6, wxT("string (text)"), wxT("???")      );
        AddStyle(7, wxT("character"), wxT("???")      );
        AddStyle(8, wxT("punctuation"), wxT("???")      );
        AddStyle(9, wxT("preprocessor"), wxT("???")      );
        AddStyle(10, wxT("operator"), wxT("???")      );
        AddStyle(11, wxT("identifier"), wxT("???")      );
        AddStyle(12, wxT("scalar"), wxT("???")      );
        AddStyle(13, wxT("array"), wxT("???")      );
        AddStyle(14, wxT("hash"), wxT("???")      );
        AddStyle(15, wxT("symboltable"), wxT("???")      );
        AddStyle(17, wxT("regex"), wxT("???")      );
        AddStyle(18, wxT("regsubst"), wxT("???")      );
        AddStyle(19, wxT("longquote"), wxT("???")      );
        AddStyle(20, wxT("backticks"), wxT("???")      );
        AddStyle(21, wxT("dataselection"), wxT("???")      );
        AddStyle(22, wxT("here delim"), wxT("???")      );
        AddStyle(23, wxT("here Q"), wxT("???")      );
        AddStyle(24, wxT("here QQ"), wxT("???")      );
        AddStyle(25, wxT("here QX"), wxT("???")      );
        AddStyle(26, wxT("string Q"), wxT("???")      );
        AddStyle(27, wxT("string QQ"), wxT("???")      );
        AddStyle(28, wxT("string QX"), wxT("???")      );
        AddStyle(29, wxT("string QR"), wxT("???")      );
        AddStyle(30, wxT("string QW"), wxT("???")      );

        // Note: ??? means that it still should get a good example text!
    }
};

/*!
 * Style setting page.
 */

IMPLEMENT_CLASS(pmTextEditorStyleSettingsPage, pmSettingsPage)

BEGIN_EVENT_TABLE(pmTextEditorStyleSettingsPage, pmSettingsPage)
    EVT_LISTBOX(ID_SRCEDIT_PAGE_TYPELIST, pmTextEditorStyleSettingsPage::OnSelectType)
    EVT_COMBOBOX(ID_SRCEDIT_PAGE_FONTFACE, pmTextEditorStyleSettingsPage::OnFontName)
    EVT_COMBOBOX(ID_SRCEDIT_PAGE_FONTSIZE, pmTextEditorStyleSettingsPage::OnFontSize)
    EVT_CHECKBOX(ID_SRCEDIT_PAGE_TEXTSTYLE_BOLD, pmTextEditorStyleSettingsPage::OnStyleBold)
    EVT_CHECKBOX(ID_SRCEDIT_PAGE_TEXTSTYLE_ITALIC, pmTextEditorStyleSettingsPage::OnStyleItalic)
    EVT_CHECKBOX(ID_SRCEDIT_PAGE_TEXTSTYLE_UNDERLINE, pmTextEditorStyleSettingsPage::OnStyleUnderline)
    EVT_RADIOBOX(ID_SRCEDIT_PAGE_TEXTCASE, pmTextEditorStyleSettingsPage::OnCaseStyle)
    EVT_BUTTON(ID_SRCEDIT_PAGE_TEXTFCOLOUR, pmTextEditorStyleSettingsPage::OnFColour)
    EVT_BUTTON(ID_SRCEDIT_PAGE_TEXTBCOLOUR, pmTextEditorStyleSettingsPage::OnBColour)
END_EVENT_TABLE()

pmTextEditorStyleSettingsPage::pmTextEditorStyleSettingsPage(wxWindow *parent, pmTextEditorSettings* overallSettings, pmTextEditorStyleSettings *settings, int userIndex)
    :pmSettingsPage(parent, -1, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL),
     m_startFontSize(5),
     m_endFontSize(30),
     m_pSettings(settings),
     m_overallSettings(overallSettings),
     m_StyleSize(-1),
     m_UserKeywordIndex(userIndex),
     m_pStyle_Listbox(NULL),
     m_pPreview_Box(NULL),
     m_pDefaultPreview_Box(NULL)
{
    wxASSERT(m_pSettings != NULL);

    CreateControls();
}

pmTextEditorStyleSettingsPage::~pmTextEditorStyleSettingsPage()
{
    // Make sure we don't double delete any items, so remove it from the sizer
    // before it can be delete by some one else.
    m_pPreview_Sizer->Remove(m_pPreview_Box);
    // Delete the default fake preview item.
    delete m_pDefaultPreview_Box;
}

void pmTextEditorStyleSettingsPage::CreateControls()
{
    wxBoxSizer *item0 = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *item1 = new wxBoxSizer(wxVERTICAL);

    /*
     * Setup the Main settings area sizers
     */
    wxStaticBox *mainsettings_sbox = new wxStaticBox(this, -1, _("Main settings"));
    wxStaticBoxSizer *mainsettings_sizer = new wxStaticBoxSizer(mainsettings_sbox, wxVERTICAL);

    wxBoxSizer *main_line_sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *maininfo_sizer = new wxBoxSizer(wxHORIZONTAL);
    wxBoxSizer *fileext_sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *lexertype_sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *userkeyw_sizer = new wxBoxSizer(wxHORIZONTAL);
    mainsettings_sizer->Add(main_line_sizer, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 0);

    m_pFileExt_Text = new pmFileExtTextCtrl(this, ID_SRCEDIT_PAGE_FILEEXT, m_pSettings);
    m_pLexerType_Text = new wxTextCtrl(this, ID_SRCEDIT_PAGE_LEXERTYPE, wxT("Unknown"));
    m_pUserKeyW_Text = new wxTextCtrl(this, ID_SRCEDIT_PAGE_USERKEYW);
    wxStaticText *fileext_stext = new wxStaticText(this, -1, wxT("File extension:"));
    wxStaticText *lexertype_stext = new wxStaticText(this, -1, wxT("Lexer type:"));
    wxStaticText *userkeyw_stext = new wxStaticText(this, -1, wxT("User keywords:"));

    // Set the File ext sizer.
    fileext_sizer->Add(fileext_stext, 0, wxGROW|wxBOTTOM|wxALIGN_CENTER_VERTICAL, 2);
    fileext_sizer->Add(m_pFileExt_Text, 0, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 0);

    // Set the Lexer type sizer
    lexertype_sizer->Add(lexertype_stext, 0, wxGROW|wxBOTTOM|wxALIGN_CENTER_VERTICAL, 2);
    lexertype_sizer->Add(m_pLexerType_Text, 0, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 0);

    // Set the main info sizer
    maininfo_sizer->Add(fileext_sizer, 1, wxGROW|wxRIGHT|wxALIGN_CENTER_VERTICAL, 5);
    maininfo_sizer->Add(lexertype_sizer, 0, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 0);

    // Set the User keyword sizer.
    userkeyw_sizer->Add(userkeyw_stext, 0, wxGROW|wxRIGHT|wxALIGN_CENTER_VERTICAL, 2);
    userkeyw_sizer->Add(m_pUserKeyW_Text, 1, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 0);

    // Set the global main settings sizers.
    main_line_sizer->Add(maininfo_sizer, 0, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 5);
    main_line_sizer->Add(userkeyw_sizer, 0, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 5);

    /*
     * Setup the style settings area sizers
     */
    wxStaticBox *style_sbox = new wxStaticBox(this, -1, _("Style settings"));
    wxStaticBoxSizer *style_sizer = new wxStaticBoxSizer(style_sbox, wxVERTICAL);

    wxBoxSizer *style_line_sizer = new wxBoxSizer(wxHORIZONTAL);
    wxBoxSizer *style_list_sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *style_preview_sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *style_cs_sizer = new wxBoxSizer(wxHORIZONTAL);
    wxBoxSizer *style_font_sizer = new wxBoxSizer(wxHORIZONTAL);
    wxBoxSizer *style_size_sizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer *style_facename_sizer = new wxBoxSizer(wxVERTICAL);
    style_sizer->Add(style_line_sizer, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 0);

    m_pPreview_Sizer = new wxBoxSizer(wxHORIZONTAL); // Special sizer!

    m_pStyle_Listbox = new wxListBox(this, ID_SRCEDIT_PAGE_TYPELIST, wxDefaultPosition, wxDefaultSize, 0, NULL, wxLB_SINGLE|wxLB_HSCROLL);
    m_pDefaultPreview_Box = m_pPreview_Box = new pmFontPreviewer(this, /*ID_SRCEDIT_PAGE_PREVIEW,*/ wxT("Preview area"));
    wxStaticText *stylelist_stext = new wxStaticText(this, -1, wxT("Style list:"));
    wxStaticText *preview_stext = new wxStaticText(this, -1, wxT("Preview:"));
    wxStaticText *size_stext = new wxStaticText(this, -1, wxT("Size:"));
    wxStaticText *facename_stext = new wxStaticText(this, -1, wxT("Face Name:"));

    m_pFacenameComboBox = new wxComboBox(this, ID_SRCEDIT_PAGE_FONTFACE, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, (wxString*)NULL, wxCB_SORT|wxCB_READONLY);
    {
        // Get the available facenames
        pmFontEnumerator enumerator;
        enumerator.EnumerateFacenames();
        wxStringList faceNames = enumerator.GetFacenames();
        faceNames.Sort();

        int i;
        for (i = 0; i < faceNames.Number(); i++)
        {
            const wxString &faceName = faceNames[i];
            m_pFacenameComboBox->Append(faceName);
        }
    }
    m_pPointSizeComboBox = new wxComboBox(this, ID_SRCEDIT_PAGE_FONTSIZE, wxEmptyString, wxDefaultPosition, wxSize(40, 100), 0, (wxString*) NULL, wxCB_READONLY);
    {
        int i;
        wxString str;
        for (i = m_startFontSize; i <= m_endFontSize; i++)
        {
            str.Printf(wxT("%d"), i);
            m_pPointSizeComboBox->Append(str);
        }
    }

    wxButton *foreground_btn = new wxButton(this, ID_SRCEDIT_PAGE_TEXTFCOLOUR, wxT("Foreground Colour"));
    wxButton *background_btn = new wxButton(this, ID_SRCEDIT_PAGE_TEXTBCOLOUR, wxT("Background Colour"));

    wxString choices_case[] =
    {
        wxT("Mixed"),
        wxT("Upper"),
        wxT("Lower")
    };
    m_pCase_Radiobox = new wxRadioBox(this, ID_SRCEDIT_PAGE_TEXTCASE, wxT("Case"), wxDefaultPosition, wxDefaultSize, 3, choices_case, 0, wxRA_SPECIFY_ROWS);

    wxStaticBox *style_style_sbox = new wxStaticBox(this, -1, _("Style"));
    wxStaticBoxSizer *style_style_sizer = new wxStaticBoxSizer(style_style_sbox, wxVERTICAL);
    {
        wxBoxSizer *style_style_item_sizer = new wxBoxSizer(wxVERTICAL);
        style_style_sizer->Add(style_style_item_sizer, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM, 4);

        m_pStyle_Bold_Checkbox = new wxCheckBox(this, ID_SRCEDIT_PAGE_TEXTSTYLE_BOLD, wxT("Bold"), wxDefaultPosition, wxDefaultSize);
        m_pStyle_Italic_Checkbox = new wxCheckBox(this, ID_SRCEDIT_PAGE_TEXTSTYLE_ITALIC, wxT("Italic"), wxDefaultPosition, wxDefaultSize);
        m_pStyle_Underline_Checkbox = new wxCheckBox(this, ID_SRCEDIT_PAGE_TEXTSTYLE_UNDERLINE, wxT("Underline"), wxDefaultPosition, wxDefaultSize);

        style_style_item_sizer->Add(m_pStyle_Bold_Checkbox, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 2);
        style_style_item_sizer->Add(m_pStyle_Italic_Checkbox, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 2);
        style_style_item_sizer->Add(m_pStyle_Underline_Checkbox, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 2);
    }

    // Set the listbox site sizer correct.
    style_list_sizer->Add(stylelist_stext, 0, wxGROW|wxBOTTOM|wxALIGN_CENTER_VERTICAL, 1);
    style_list_sizer->Add(m_pStyle_Listbox, 1, wxGROW|wxBOTTOM|wxALIGN_CENTER_VERTICAL, 5);
    style_list_sizer->Add(foreground_btn, 0, wxGROW|wxBOTTOM|wxALIGN_CENTER_VERTICAL, 2);
    style_list_sizer->Add(background_btn, 0, wxGROW|wxBOTTOM|wxALIGN_CENTER_VERTICAL, 0);

    // Set Case and Style radio/checkbox sizer correct
    style_cs_sizer->Add(style_style_sizer, 1, wxGROW|wxRIGHT|wxALIGN_CENTER_VERTICAL, 2);
    style_cs_sizer->Add(m_pCase_Radiobox, 1, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 0);

    // Set Facename sizer
    style_facename_sizer->Add(facename_stext, 0, wxGROW|wxBOTTOM|wxALIGN_CENTER_VERTICAL, 2);
    style_facename_sizer->Add(m_pFacenameComboBox, 0, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 0);

    // Set font size sizer
    style_size_sizer->Add(size_stext, 0, wxGROW|wxBOTTOM|wxALIGN_CENTER_VERTICAL, 2);
    style_size_sizer->Add(m_pPointSizeComboBox, 0, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 0);

    // Set the Font size and facename sizer
    style_font_sizer->Add(style_facename_sizer, 1, wxGROW|wxRIGHT|wxALIGN_CENTER_VERTICAL, 5);
    style_font_sizer->Add(style_size_sizer, 0, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 0);

    // Set the special sizer to hold the default sizer.
    m_pPreview_Sizer->Add(m_pPreview_Box, 1, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 0);

    // Set the preview site sizer correct.
    style_preview_sizer->Add(preview_stext, 0, wxGROW|wxBOTTOM|wxALIGN_CENTER_VERTICAL, 1);
    style_preview_sizer->Add(m_pPreview_Sizer, 1, wxGROW|wxBOTTOM|wxALIGN_CENTER_VERTICAL, 2);
    style_preview_sizer->Add(style_font_sizer, 0, wxGROW|wxBOTTOM|wxALIGN_CENTER_VERTICAL, 5);
    style_preview_sizer->Add(style_cs_sizer, 0, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 0);

    // Set the global style sizer correct.
    style_line_sizer->Add(style_list_sizer, 0, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 5);
    style_line_sizer->Add(style_preview_sizer, 1, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 5);

    /*
     * Add things to the page sizers.
     */
    item1->Add(mainsettings_sizer, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);
    item1->Add(style_sizer, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);
    item0->Add(item1, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    /*
     * Performe some basic init.
     */
    m_pFileExt_Text->SetValue(m_pSettings->GetFileExtString());
    //m_pLexerType_Text->SetEditable(FALSE);
    m_pLexerType_Text->Enable(FALSE);
    if (!CanHaveUserKeywords())
        main_line_sizer->Show(userkeyw_sizer, FALSE);
    else
    {
        wxConfigBase *pConfig = m_pSettings->GetConfig();
        m_pUserKeyW_Text->SetValue(pConfig->Read(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_KEYWORDS, m_UserKeywordIndex), wxEmptyString));
    }

    // TDB: Beter text descriptions!
    //      Improve it even more by getting this value through a
    //      abstract virtual function from the actual lexer specific class.
    switch(m_pSettings->GetLexer())
    {
    case wxSTC_LEX_CONTAINER:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_CONTAINER")); break;
    case wxSTC_LEX_NULL:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_NULL")); break;
    case wxSTC_LEX_PYTHON:
        m_pLexerType_Text->SetValue(wxT("Python Lexer")); break;
    case wxSTC_LEX_CPP:
        m_pLexerType_Text->SetValue(wxT("C/C++ Lexer")); break;
    case wxSTC_LEX_HTML:
        m_pLexerType_Text->SetValue(wxT("HTML Lexer")); break;
    case wxSTC_LEX_XML:
        m_pLexerType_Text->SetValue(wxT("XML Lexer")); break;
    case wxSTC_LEX_PERL:
        m_pLexerType_Text->SetValue(wxT("Perl Lexer")); break;
    case wxSTC_LEX_SQL:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_SQL")); break;
    case wxSTC_LEX_VB:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_VB")); break;
    case wxSTC_LEX_PROPERTIES:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_PROPERTIES")); break;
    case wxSTC_LEX_ERRORLIST:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_ERRORLIST")); break;
    case wxSTC_LEX_MAKEFILE:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_MAKEFILE")); break;
    case wxSTC_LEX_BATCH:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_BATCH")); break;
    case wxSTC_LEX_XCODE:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_XCODE")); break;
    case wxSTC_LEX_LATEX:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_LATEX")); break;
    case wxSTC_LEX_LUA:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_LUA")); break;
    case wxSTC_LEX_DIFF:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_DIFF")); break;
    case wxSTC_LEX_CONF:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_CONF")); break;
    case wxSTC_LEX_PASCAL:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_PASCAL")); break;
    case wxSTC_LEX_AVE:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_AVE")); break;
    case wxSTC_LEX_ADA:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_ADA")); break;
    case wxSTC_LEX_LISP:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_LISP")); break;
    case wxSTC_LEX_RUBY:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_RUBY")); break;
    case wxSTC_LEX_EIFFEL:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_EIFFEL")); break;
    case wxSTC_LEX_EIFFELKW:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_EIFFELKW")); break;
    case wxSTC_LEX_TCL:
        m_pLexerType_Text->SetValue(wxT("TCL Lexer")); break;
    case wxSTC_LEX_NNCRONTAB:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_NNCRONTAB")); break;
    case wxSTC_LEX_BULLANT:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_BULLANT")); break;
    case wxSTC_LEX_VBSCRIPT:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_VBSCRIPT")); break;
    case wxSTC_LEX_ASP:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_ASP")); break;
    case wxSTC_LEX_PHP:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_PHP")); break;
    case wxSTC_LEX_BAAN:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_BAAN")); break;
    case wxSTC_LEX_MATLAB:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_MATLAB")); break;
    case wxSTC_LEX_SCRIPTOL:
        m_pLexerType_Text->SetValue(wxT("wxSTC_LEX_SCRIPTOL")); break;
    }

    m_pFileExt_Text->SetHelpText(_("Add/Remove file extensions these settings will be used for.\nNote: Application may need to be restarted to activate changes!"));
    m_pLexerType_Text->SetHelpText(_("Lexer type used by this style."));
    m_pUserKeyW_Text->SetHelpText(_("User highlighted keywords."));
    m_pStyle_Listbox->SetHelpText(_("Select the style to edit."));
    m_pDefaultPreview_Box->SetHelpText(_("Style preview area."));
    m_pFacenameComboBox->SetHelpText(_("Select the font face to use for the selected style."));
    m_pPointSizeComboBox->SetHelpText(_("Select the font pointsize to use for the selected style."));
    foreground_btn->SetHelpText(_("Change the foreground colour to use for the selected style."));
    background_btn->SetHelpText(_("Change the background colour to use for the selected style."));
    m_pCase_Radiobox->SetHelpText(_("Select howto display the case of the selected style."));
    m_pStyle_Bold_Checkbox->SetHelpText(_("If checked, bold font style is used"));
    m_pStyle_Italic_Checkbox->SetHelpText(_("If checked, italic font style is used."));
    m_pStyle_Underline_Checkbox->SetHelpText(_("If checked, the text is underlined for this style"));
    SetHelpText(_("Lexer specific Source code Editor settings page."));

    /*
     * Activate layout stuff!
     */
    SetSizer(item0);
    SetAutoLayout(TRUE);
    item0->Fit(this);
}


void pmTextEditorStyleSettingsPage::AddStyle(int styleIndex, const wxString &description, const wxString &word)
{
    wxASSERT(m_StyleSize < styleIndex); // you can only add a style higher then the previouse one!
    if (m_pStyle_Listbox)
    {
        wxConfigBase *pConfig = m_pSettings->GetConfig();

        // Create a preview area.
        pmFontPreviewer *pPre = new pmFontPreviewer(this, word);
        // Configure it.
        wxFont tmpFont = m_overallSettings->m_EditorFont; // Set start font.
        wxString str;
        int size;
        if (pConfig->Read(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_FACENAME, styleIndex), &str))
        {
            wxFont newFont(tmpFont.GetPointSize(), wxDEFAULT, wxNORMAL, wxNORMAL, FALSE, str);
            tmpFont = newFont;
        }
        if (pConfig->Read(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_FONTSIZE, styleIndex), &size))
            tmpFont.SetPointSize(size);
        if (pConfig->Read(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_FOREGROUND, styleIndex), &str))
            pPre->SetForegroundColour(pmStringToColour(str));
        if (pConfig->Read(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_BACKGROUND, styleIndex), &str))
        {
            pPre->SetBackgroundColour(pmStringToColour(str));
            pPre->SetUseBackGround(TRUE);
        }
        if (pConfig->Read(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_STYLE, styleIndex), &str))
        {
            wxStringTokenizer tkz(str, wxT("|:;,"));  // Needed because user is allowd to say "bold|italic" etc.
            while (tkz.HasMoreTokens())
            {
                wxString token = tkz.GetNextToken();

                if (token.CmpNoCase(pmSTC_FONTSTYLE_BOLD) == 0)
                    tmpFont.SetWeight(wxBOLD);
                if (token.CmpNoCase(pmSTC_FONTSTYLE_ITALIC)  == 0)
                    tmpFont.SetStyle(wxITALIC);
                if (token.CmpNoCase(pmSTC_FONTSTYLE_UNDERLINE)  == 0)
                    tmpFont.SetUnderlined(TRUE);
            }
        }
        if (pConfig->Read(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_CASE, styleIndex), &str))
        {
            if (str.CmpNoCase(pmSTC_FONTCASE_MIXED)  == 0)
                pPre->SetCase(pmCASE_MIXED);
            if (str.CmpNoCase(pmSTC_FONTCASE_UPPER)  == 0)
                pPre->SetCase(pmCASE_UPPER);
            if (str.CmpNoCase(pmSTC_FONTCASE_LOWER) == 0)
                pPre->SetCase(pmCASE_LOWER);
        }
        if (pConfig->Read(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_VISIBLE, styleIndex), &str))
        {
            // Fixme: What to do with this one?
        }

        pPre->SetFont(tmpFont);
        pPre->Show(FALSE);

        // Add it to the list.
        m_pStyle_Listbox->Append(wxString::Format(wxT("%02d: %s"), styleIndex, description.c_str()), (void*)pPre);
        // If this is the first item we add select it and thus init all the controls.
        if (m_StyleSize == -1)
        {
            m_pStyle_Listbox->SetSelection(0, TRUE);
            DoSetSelection(0);
        }
        m_StyleSize = styleIndex;
    }
}

void pmTextEditorStyleSettingsPage::OnSettingsOK(pmSettingsDialog* parent)
{
    wxConfigBase *pConfig = m_pSettings->GetConfig();

    // Save file ext, if no problem occured.
    if (((pmFileExtTextCtrl *)m_pFileExt_Text)->VetoClose()
        || m_pFileExt_Text->GetValue().IsEmpty())
        wxMessageBox(wxT("Due to a problem with the file extension list not all style settings will be saved."), wxT("Style error"), wxICON_EXCLAMATION|wxOK|wxCENTRE);
    else
        m_pSettings->GetFileExtString(m_pFileExt_Text->GetValue());

    // Save user keywords if any.
    if (CanHaveUserKeywords())
        pConfig->Write(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_KEYWORDS, m_UserKeywordIndex), m_pUserKeyW_Text->GetValue());
    else
        pConfig->DeleteEntry(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_KEYWORDS, m_UserKeywordIndex), TRUE);

    // Save all the different style settings.
    int i;
    for (i = 0; i < m_pStyle_Listbox->GetCount(); i++)
    {
        wxString str;
        pmFontPreviewer *pPre = (pmFontPreviewer *)m_pStyle_Listbox->GetClientData(i);

        // If we got a pointer save its data.
        if (pPre != NULL)
        {
            // Save ForeGround colour settings
            if (pPre->GetForegroundColour().Ok() && pPre->GetForegroundColour() != *wxBLACK)
            {
                str = pmColourToHexString(pPre->GetForegroundColour());
                pConfig->Write(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_FOREGROUND, i), str);
            }
            else
            {
                // Make sure no old setting is left.
                pConfig->DeleteEntry(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_FOREGROUND, i), TRUE);
            }
            // Save BackGround colour settings
            if (pPre->GetUseBackGround() && pPre->GetBackgroundColour().Ok())
            {
                str = pmColourToHexString(pPre->GetBackgroundColour());
                pConfig->Write(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_BACKGROUND, i), str);
            }
            else
            {
                // Make sure no old setting is left.
                pConfig->DeleteEntry(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_BACKGROUND, i), TRUE);
            }

            wxFont newFont = pPre->GetFont();

            // Save font style.
            str = wxEmptyString;
            if (newFont.GetWeight() == wxBOLD)
                str = pmSTC_FONTSTYLE_BOLD;
            if (newFont.GetStyle() == wxITALIC)
            {
                if (str.IsEmpty())
                    str = pmSTC_FONTSTYLE_ITALIC;
                else
                    str = str + wxT("|") + pmSTC_FONTSTYLE_ITALIC;
            }
            if (newFont.GetUnderlined())
            {
                if (str.IsEmpty())
                    str = pmSTC_FONTSTYLE_UNDERLINE;
                else
                    str = str + wxT("|") + pmSTC_FONTSTYLE_UNDERLINE;
            }
            if (!str.IsEmpty())
                pConfig->Write(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_STYLE, i), str);
            else
                pConfig->DeleteEntry(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_STYLE, i), TRUE);

            // Save the Case state.
            switch(pPre->GetCase())
            {
            case pmCASE_MIXED:
                str = pmSTC_FONTCASE_MIXED;
                break;
            case pmCASE_UPPER:
                str = pmSTC_FONTCASE_UPPER;
                break;
            case pmCASE_LOWER:
                str = pmSTC_FONTCASE_LOWER;
                break;
            default:
                str = wxEmptyString;
            }
            if (!str.IsEmpty())
                pConfig->Write(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_CASE, i), str);
            else
                pConfig->DeleteEntry(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_CASE, i), TRUE);

            // Save face name and font size.
            if (newFont.GetFaceName() != m_overallSettings->m_EditorFont.GetFaceName())
                pConfig->Write(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_FACENAME, i), newFont.GetFaceName());
            else
                pConfig->DeleteEntry(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_FACENAME, i), TRUE);
            if (newFont.GetPointSize() != m_overallSettings->m_EditorFont.GetPointSize())
                pConfig->Write(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_FONTSIZE, i), newFont.GetPointSize());
            else
                pConfig->DeleteEntry(wxString::Format(wxT("%s/%d"), pmSTC_CONFIGPATH_FONTSIZE, i), TRUE);

            // TBD More save stuff...
        }
    }

    pmSettingsPage::OnSettingsOK(parent);
}

void pmTextEditorStyleSettingsPage::OnSelectType(wxCommandEvent &event)
{
    DoSetSelection(event.GetSelection());
}
void pmTextEditorStyleSettingsPage::OnFontName(wxCommandEvent &event)
{
    wxFont font = m_pPreview_Box->GetFont();
    wxFont newFont(font.GetPointSize(), wxDEFAULT, wxNORMAL, wxNORMAL, FALSE,
                    m_pFacenameComboBox->GetValue());
    newFont.SetWeight(font.GetWeight());
    newFont.SetStyle(font.GetStyle());
    newFont.SetUnderlined(font.GetUnderlined());
    if (newFont.Ok())
    {
        m_pPreview_Box->SetFont(newFont);
        m_pPreview_Box->Refresh();
    }
}
void pmTextEditorStyleSettingsPage::OnFontSize(wxCommandEvent &event)
{
    wxFont font = m_pPreview_Box->GetFont();
    font.SetPointSize(event.GetSelection() + m_startFontSize);
    if (font.Ok())
    {
        m_pPreview_Box->SetFont(font);
        m_pPreview_Box->Refresh();
    }
}
void pmTextEditorStyleSettingsPage::OnStyleBold(wxCommandEvent &event)
{
    wxFont font = m_pPreview_Box->GetFont();
    if(event.IsChecked())
        font.SetWeight(wxBOLD);
    else
        font.SetWeight(wxNORMAL);
    m_pPreview_Box->SetFont(font);
    m_pPreview_Box->Refresh();
}
void pmTextEditorStyleSettingsPage::OnStyleItalic(wxCommandEvent &event)
{
    wxFont font = m_pPreview_Box->GetFont();
    if(event.IsChecked())
        font.SetStyle(wxITALIC);
    else
        font.SetStyle(wxNORMAL);
    m_pPreview_Box->SetFont(font);
    m_pPreview_Box->Refresh();
}
void pmTextEditorStyleSettingsPage::OnStyleUnderline(wxCommandEvent &event)
{
    wxFont font = m_pPreview_Box->GetFont();
    font.SetUnderlined(event.IsChecked());
    m_pPreview_Box->SetFont(font);
    m_pPreview_Box->Refresh();
}
void pmTextEditorStyleSettingsPage::OnCaseStyle(wxCommandEvent &event)
{
    ((pmFontPreviewer*)m_pPreview_Box)->SetCase(event.GetSelection());
    m_pPreview_Box->Refresh();
}
void pmTextEditorStyleSettingsPage::OnFColour(wxCommandEvent &WXUNUSED(event))
{
    wxColourData data;
    data.SetChooseFull(TRUE);
    for (int i = 0; i < 16; i++)
    {
        wxColour colour(i*16, i*16, i*16);
        data.SetCustomColour(i, colour);
    }
    data.SetColour(m_pPreview_Box->GetForegroundColour());

    wxColourDialog dialog(this, &data);
    if (dialog.ShowModal() == wxID_OK)
    {
        wxColourData retData = dialog.GetColourData();
        wxColour col = retData.GetColour();
        m_pPreview_Box->SetForegroundColour(col);
        m_pPreview_Box->Refresh();
    }
}
void pmTextEditorStyleSettingsPage::OnBColour(wxCommandEvent &WXUNUSED(event))
{
    wxColourData data;
    data.SetChooseFull(TRUE);
    for (int i = 0; i < 16; i++)
    {
        wxColour colour(i*16, i*16, i*16);
        data.SetCustomColour(i, colour);
    }
    data.SetColour(m_pPreview_Box->GetBackgroundColour());

    wxColourDialog dialog(this, &data);
    if (dialog.ShowModal() == wxID_OK)
    {
        wxColourData retData = dialog.GetColourData();
        wxColour col = retData.GetColour();
        m_pPreview_Box->SetBackgroundColour(col);
        ((pmFontPreviewer*)m_pPreview_Box)->SetUseBackGround(TRUE);
        m_pPreview_Box->Refresh();
    }
}

void pmTextEditorStyleSettingsPage::DoSetSelection(int index)
{
    wxWindow *prev = m_pPreview_Box;
    pmFontPreviewer *next = (pmFontPreviewer*)m_pStyle_Listbox->GetClientData(index);

    if (prev == next)
        return;

    // Replace current item with the new one
    m_pPreview_Sizer->Remove(prev);
    m_pPreview_Sizer->Add(next, 1, wxGROW|wxALL|wxALIGN_CENTER_VERTICAL, 0);
    m_pPreview_Sizer->Layout();
    next->Show(TRUE);
    prev->Show(FALSE);
    m_pPreview_Box = next;

    const wxFont font(m_pPreview_Box->GetFont());

    // Set Font face name and size.
    wxASSERT(font.GetPointSize() >= m_startFontSize);
    wxASSERT(font.GetPointSize() <= m_endFontSize);
    m_pPointSizeComboBox->SetSelection(font.GetPointSize() - m_startFontSize);

    int name_i = m_pFacenameComboBox->FindString(font.GetFaceName());
    if (name_i != -1)
        m_pFacenameComboBox->SetSelection(name_i);
    else
        m_pFacenameComboBox->SetSelection(0);

    // Set Case info
    if (next->GetCase() != pmCASE_UNDEF)
        m_pCase_Radiobox->SetSelection(next->GetCase());
    else
        m_pCase_Radiobox->SetSelection(pmCASE_MIXED);

    // Set Style info
    m_pStyle_Bold_Checkbox->SetValue(font.GetWeight() == wxBOLD);
    m_pStyle_Italic_Checkbox->SetValue(font.GetStyle() == wxITALIC);
    m_pStyle_Underline_Checkbox->SetValue(font.GetUnderlined());

    m_pStyle_Listbox->SetFocus();
}

/* static */ pmTextEditorStyleSettingsPage *pmTextEditorStyleSettingsPage::CreateStylePageForLexer(int lexer, wxWindow *parent, pmTextEditorSettings *overallSettings, pmTextEditorStyleSettings *settings)
{
    // More TBD...

    pmTextEditorStyleSettingsPage *pPage = NULL;

    switch(lexer)
    {
    case wxSTC_LEX_CONTAINER:
        break;
    case wxSTC_LEX_NULL:
        break;
    case wxSTC_LEX_PYTHON:
        pPage = new pmPythonStyleSettingsPage(parent, overallSettings, settings);
        break;
    case wxSTC_LEX_CPP:
        pPage = new pmCPPStyleSettingsPage(parent, overallSettings, settings);
        break;
    case wxSTC_LEX_HTML:
        pPage = new pmHTMLStyleSettingsPage(parent, overallSettings, settings);
        break;
    case wxSTC_LEX_XML:
        pPage = new pmXMLStyleSettingsPage(parent, overallSettings, settings);
        break;
    case wxSTC_LEX_PERL:
        pPage = new pmPerlStyleSettingsPage(parent, overallSettings, settings);
        break;
    case wxSTC_LEX_SQL:
        break;
    case wxSTC_LEX_VB:
        break;
    case wxSTC_LEX_PROPERTIES:
        break;
    case wxSTC_LEX_ERRORLIST:
        break;
    case wxSTC_LEX_MAKEFILE:
        break;
    case wxSTC_LEX_BATCH:
        break;
    case wxSTC_LEX_XCODE:
        break;
    case wxSTC_LEX_LATEX:
        break;
    case wxSTC_LEX_LUA:
        break;
    case wxSTC_LEX_DIFF:
        break;
    case wxSTC_LEX_CONF:
        break;
    case wxSTC_LEX_PASCAL:
        break;
    case wxSTC_LEX_AVE:
        break;
    case wxSTC_LEX_ADA:
        break;
    case wxSTC_LEX_LISP:
        break;
    case wxSTC_LEX_RUBY:
        break;
    case wxSTC_LEX_EIFFEL:
        break;
    case wxSTC_LEX_EIFFELKW:
        break;
    case wxSTC_LEX_TCL:
        break;
    case wxSTC_LEX_NNCRONTAB:
        break;
    case wxSTC_LEX_BULLANT:
        break;
    case wxSTC_LEX_VBSCRIPT:
        break;
    case wxSTC_LEX_ASP:
        break;
    case wxSTC_LEX_PHP:
        break;
    case wxSTC_LEX_BAAN:
        break;
    case wxSTC_LEX_MATLAB:
        break;
    case wxSTC_LEX_SCRIPTOL:
        break;
    }

    if (pPage)
        return pPage;

    wxFAIL_MSG(wxT("Unknown or unsupported Lexer specified!"));
    return NULL;
}


/*
 * Fake Srource code editor settings page.
 */

pmFakeTextEditorStyleSettingsPage::pmFakeTextEditorStyleSettingsPage(pmTextEditorSettings* overallSettings, wxWindow *parent, wxWindowID id,
                                                         const wxPoint& pos, const wxSize& size,
                                                         long style)
    :pmSettingsPage(parent, id, pos, size, style), m_overallSettings(overallSettings)
{
}

void pmFakeTextEditorStyleSettingsPage::OnSettingsOK(pmSettingsDialog* parent)
{
    // Notify that some settings could have changed...
    m_overallSettings->UpdateEditCtrlStyle();

    pmSettingsPage::OnSettingsOK(parent);
}


