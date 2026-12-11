/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdropcapspage.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/4/2016 11:10:46 AM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTDROPCAPSPAGE_H_
#define _RICHTEXTDROPCAPSPAGE_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/spinctrl.h"
////@end includes

#include "wx/richtext/richtextdialogpage.h"
#include "richtextutils/richtextutils.h"

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES

/*!
 * Forward declarations
 */

class wxRichTextFormattingDialog;

////@begin forward declarations
class wxBoxSizer;
class wxSpinCtrl;
////@end forward declarations

class wxRichTextHTMLAdvHandler;

/// Class holding drop caps info, in a slightly different way to
/// wxRichTextAdvancedAttr
class wxRichTextDropCapsInfo
{
public:
    wxRichTextDropCapsInfo() { Init(); }
    wxRichTextDropCapsInfo(const wxRichTextDropCapsInfo& info) { Copy(info); }

    void Init();
    void Copy(const wxRichTextDropCapsInfo& info);
    void operator=(const wxRichTextDropCapsInfo& info) { Copy(info); }

    void CopyFrom(const wxRichTextAdvancedAttr& attr);
    void CopyTo(wxRichTextAdvancedAttr& attr);

    /// Operation to help implement drop caps for Epub/Mobi/HTML with custom CSS.
    /// cssTemplate is drop caps CSS with variables to be filled in.
    /// variables contains the variables in the form name=$CHARCOUNT$, value=whatever
    static bool ApplyCharacterStyleHTML(wxRichTextBuffer& buffer, wxRichTextParagraph* para,
        wxRichTextStyleSheet* fastStyleSheet, const wxRichTextAdvancedAttr& attr,
        const wxString& cssTemplate, wxRichTextHTMLAdvHandler& handler);

    /// Apply styles that can't be natively written, e.g. small caps mode for ODT
    static bool ApplyCharacterStyleGeneric(wxRichTextBuffer& buffer, wxRichTextParagraph* para,
        wxRichTextStyleSheet* fastStyleSheet, const wxRichTextAdvancedAttr& attr,
        const wxString& cssTemplate);

    /// Find the range specified by the attribute
    static wxRichTextRange GetDropCapsRange(wxRichTextParagraph* para,
                                const wxRichTextAdvancedAttr& attr);

    /// Parse semicolon CSS attributes into a wxRichTextVariantArray
    static bool ParseCSS(const wxString& css, wxRichTextVariantArray& arr);

    /// Check custom CSS syntax
    static bool CheckCustomCSS(const wxString& css, wxString& errMsg);

    /// Do variable substitutions
    static bool SubstituteVariables(wxRichTextVariantArray& properties, const wxRichTextVariantArray& variables);

    /// Get variables for the current drop caps properties and current HTML handler settings
    static bool GetVariables(const wxRichTextAdvancedAttr& attr, wxRichTextHTMLAdvHandler& handler, wxRichTextVariantArray& variables);
    
    bool                        m_dropCapsEnabled;
    int                         m_mode;
    int                         m_wordCount;
    int                         m_lineCount;
    int                         m_charCount;

    wxString                    m_spaceToText;
    wxString                    m_charStyle;
    wxString                    m_customCSS;
};

#define wxRICHTEXT_DROP_CAPS_TEMPLATE wxT("font-size: $FONT-SIZE$; font-variant: $FONT-VARIANT$; font-weight: $FONT-WEIGHT$; float: $FLOAT$; margin-top: $MARGIN-TOP$; margin-bottom: $MARGIN-BOTTOM$; margin-left: $MARGIN-LEFT; margin-right: $MARGIN-RIGHT$; line-height: $LINE-HEIGHT$; height: $HEIGHT$;")
#define wxRICHTEXT_DROP_CAPS_CUSTOM_CSS_CLASS_ERROR wxTRANSLATE("Custom CSS properties should not include a class name or curly brackets.")


/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTDROPCAPSPAGE_STYLE wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTDROPCAPSPAGE_TITLE wxEmptyString
#define SYMBOL_WXRICHTEXTDROPCAPSPAGE_IDNAME ID_RICHTEXTDROPCAPSSPAGE
#define SYMBOL_WXRICHTEXTDROPCAPSPAGE_SIZE wxSize(267, 277)
#define SYMBOL_WXRICHTEXTDROPCAPSPAGE_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxRichTextDropCapsPage class declaration
 */

class wxRichTextDropCapsPage: public wxRichTextDialogPage
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextDropCapsPage )
    DECLARE_EVENT_TABLE()

public:
    DECLARE_HELP_PROVISION()

    /// Constructors
    wxRichTextDropCapsPage();
    wxRichTextDropCapsPage( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTDROPCAPSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTDROPCAPSPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTDROPCAPSPAGE_SIZE, long style = SYMBOL_WXRICHTEXTDROPCAPSPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTDROPCAPSPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTDROPCAPSPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTDROPCAPSPAGE_SIZE, long style = SYMBOL_WXRICHTEXTDROPCAPSPAGE_STYLE );

    /// Destructor
    ~wxRichTextDropCapsPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }

    wxRichTextDropCapsInfo& GetInfo() { return m_info; }
    const wxRichTextDropCapsInfo& GetInfo() const { return m_info; }
    void SetInfo(const wxRichTextDropCapsInfo& info) { m_info = info; }

    static wxArrayString GetCharStyles() { return m_charStyles; }
    static void SetCharStyles(const wxArrayString& charStyles) { m_charStyles = charStyles; }
    
    /// Show a bold static text and a line if true, a simple non-bold static text if not.
    //static void ShowBoldHeaders(bool bold) { sm_boldHeaders = bold; }
    //static bool GetShowBoldHeaders() { return sm_boldHeaders; }

    bool TransferDataToWindow();
    bool TransferDataFromWindow();

////@begin wxRichTextDropCapsPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_DROPCAPS_ENABLE
    void OnDropcapsEnableUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DROPCAPS_MODE
    void OnDropcapsDropCapsIsEnabledUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DROPCAPS_LINE_COUNT
    void OnDropcapsLineCountUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DROPCAPS_CHAR_COUNT
    void OnDropcapsDropCapsCharCountUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_DROPCAPS_WORDS
    void OnDropcapsWordsClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_DROPCAPS_WORD_COUNT
    void OnDropcapsWordCountUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DROPCAPS_INSERT_DEFAULTS
    void OnDropcapsInsertDefaultsClick( wxCommandEvent& event );

////@end wxRichTextDropCapsPage event handler declarations

////@begin wxRichTextDropCapsPage member function declarations

    wxString GetNotes() const { return m_notes ; }
    void SetNotes(wxString value) { m_notes = value ; }

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextDropCapsPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextDropCapsPage member variables
    wxBoxSizer* m_innerSizer;
    wxCheckBox* m_dropCapsEnableCtrl;
    wxChoice* m_dropCapsModeCtrl;
    wxSpinCtrl* m_lineCountCtrl;
    wxCheckBox* m_wholeWordCtrl;
    wxSpinCtrl* m_wordCountCtrl;
    wxTextCtrl* m_spaceToTextCtrl;
    wxComboBox* m_charStylesCtrl;
    wxTextCtrl* m_customCSSCtrl;
public:
    wxString m_notes;
    /// Control identifiers
    enum {
        ID_RICHTEXTDROPCAPSSPAGE = 11000,
        ID_DROPCAPS_ENABLE = 11001,
        ID_DROPCAPS_MODE = 11008,
        ID_DROPCAPS_LINE_COUNT = 11003,
        ID_DROPCAPS_CHAR_COUNT = 11004,
        ID_DROPCAPS_WORDS = 11002,
        ID_DROPCAPS_WORD_COUNT = 11007,
        ID_DROPCAPS_SPACE_TO_TEXT = 11009,
        ID_DROPCAPS_CHAR_STYLE = 11010,
        ID_DROPCAPS_INSERT_DEFAULTS = 11006,
        ID_DROPCAPS_CUSTOM_CSS = 11005
    };
////@end wxRichTextDropCapsPage member variables

    bool                    m_readOnly;
    wxRichTextDropCapsInfo  m_info;
    static wxArrayString    m_charStyles;
    //static bool             sm_boldHeaders;
};

#endif
    // wxRICHTEXT_USE_ADVANCED_ATTRIBUTES

#endif
    // _RICHTEXTDROPCAPSPAGE_H_
