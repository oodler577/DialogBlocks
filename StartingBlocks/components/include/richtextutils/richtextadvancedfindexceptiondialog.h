/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfindexceptiondialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/24/18 16:11:35
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_H_
#define _RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "richtextutils/richtextadvancedfinddialog.h"
#include "uiutils/uicustomization.h"
#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxFlexGridSizer;
class wxBoxSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_TITLE _("Find and Replace Exception")
#define SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_IDNAME ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG
#define SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxRichTextAdvancedFindExceptionDialog class declaration
 */

class wxRichTextAdvancedFindExceptionDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextAdvancedFindExceptionDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextAdvancedFindExceptionDialog();
    wxRichTextAdvancedFindExceptionDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDEXCEPTIONDIALOG_STYLE );

    /// Destructor
    ~wxRichTextAdvancedFindExceptionDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Set/get exception
    const wxRichTextAdvancedFindException& GetException() const { return m_exception; }
    wxRichTextAdvancedFindException& GetException() { return m_exception; }
    void SetException(const wxRichTextAdvancedFindException& ex) { m_exception = ex; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    const wxArrayString& GetPresetNames() const { return m_presetNames; }
    void SetPresetNames(const wxArrayString& names) { m_presetNames = names; }

    bool GetShowLibrary() const { return m_showLibrary; }
    void SetShowLibrary(bool b) { m_showLibrary = b; }

    bool GetFillContentAutomatically() const { return m_fillContentAutomatically; }
    void SetFillContentAutomatically(bool b) { m_fillContentAutomatically = b; }

    const wxString& GetOriginalMatchText() const { return m_originalMatchText; }
    void SetOriginalMatchText(const wxString& text) { m_originalMatchText = text; }

    const wxString& GetOriginalWholeParagraphText() const { return m_originalWholeParagraphText; }
    void SetOriginalWholeParagraphText(const wxString& text) { m_originalWholeParagraphText = text; }
    
    wxRichTextAdvancedFindPresetCollectionSource* GetSource() const { return m_source; }
    void SetSource(wxRichTextAdvancedFindPresetCollectionSource* source) { m_source = source; }
    
    wxRichTextAdvancedFindPresets* GetLibrary() const;

    static void SetCategoryName(const wxString& cat) { sm_categoryName = cat; }
    static wxString GetCategoryName() { return sm_categoryName; }

    static void SetLibraryName(const wxString& lib) { sm_libraryName = lib; }
    static wxString GetLibraryName() { return sm_libraryName; }

    // Optional note under the text.
    const wxString& GetTextNote() const { return m_textNote; }
    void SetTextNote(const wxString& text) { m_textNote = text; }

    bool TransferDataToWindow();
    bool TransferDataFromWindow();

////@begin wxRichTextAdvancedFindExceptionDialog event handler declarations

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_LIBRARY
    void OnRichtextadvancedfindexceptiondialogLibrarySelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_WHOLE_PARA
    void OnRichtextadvancedfindexceptiondialogWholeParaClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextAdvancedFindExceptionDialog event handler declarations

////@begin wxRichTextAdvancedFindExceptionDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextAdvancedFindExceptionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextAdvancedFindExceptionDialog member variables
    wxFlexGridSizer* m_gridSizer;
    wxStaticText* m_libraryLabelCtrl;
    wxComboBox* m_libraryCtrl;
    wxComboBox* m_presetNameCtrl;
    wxBoxSizer* m_textSizer;
    wxTextCtrl* m_exceptionTextCtrl;
    wxStaticText* m_textNoteCtrl;
    wxCheckBox* m_wholeParaCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG = 10000,
        ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_LIBRARY = 10005,
        ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_PRESET_NAME = 10001,
        ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_TEXT = 10002,
        ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_MATCH_CASE = 10003,
        ID_RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_WHOLE_PARA = 10004
    };
////@end wxRichTextAdvancedFindExceptionDialog member variables

    static wxUICustomization*                   sm_uiCustomization;
    static long                                 sm_helpId;

    wxRichTextAdvancedFindException             m_exception;
    wxArrayString                               m_presetNames;
    bool                                        m_showLibrary;
    wxRichTextAdvancedFindPresetCollectionSource* m_source;
    bool                                        m_ignoreUpdates;
    bool                                        m_fillContentAutomatically;
    wxString                                    m_originalMatchText;
    wxString                                    m_originalWholeParagraphText;
    wxString                                    m_textNote;
    static wxString                             sm_categoryName;
    static wxString                             sm_libraryName;
};

#endif
    // _RICHTEXTADVANCEDFINDEXCEPTIONDIALOG_H_
