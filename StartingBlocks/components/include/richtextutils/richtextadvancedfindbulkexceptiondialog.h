/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedfindbulkexceptiondialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/28/18 14:35:20
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_H_
#define _RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "richtextutils/richtextadvancedfinddialog.h"
#include "epubutils/epub_utils.h"
#include "uiutils/htmlchecklistbox.h"
#include "uiutils/uicustomization.h"
#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxHtmlCheckListBox;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_TITLE _("Add Exceptions")
#define SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_IDNAME ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG
#define SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxRichTextAdvancedFindBulkExceptionDialog class declaration
 */

class wxRichTextAdvancedFindBulkExceptionDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextAdvancedFindBulkExceptionDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextAdvancedFindBulkExceptionDialog();
    wxRichTextAdvancedFindBulkExceptionDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_STYLE );

    /// Destructor
    ~wxRichTextAdvancedFindBulkExceptionDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// The source object is queried in order to manipulate collections of preset libraries
    wxRichTextAdvancedFindPresetCollectionSource* GetSource() const { return m_source; }
    void SetSource(wxRichTextAdvancedFindPresetCollectionSource* source) { m_source = source; }

    wxRichTextAdvancedFindPresets* GetPresets() const { return m_presets; }
    void SetPresets(wxRichTextAdvancedFindPresets* presets) { m_presets = presets; }

    const wxString& GetCategory() const { return m_category; }
    void SetCategory(const wxString& cat) { m_category = cat; }
    
    const ebEpubErrorArray& GetErrors() const { return m_errors; }
    void SetErrors(const ebEpubErrorArray& arr) { m_errors = arr; }
    void SetCustomErrorsOnly(const ebEpubErrorArray& arr);

    /// Returns an array of in the indices o all those errors that were selected
    wxArrayInt GetSelections() const;

    bool GetMatchCase() const { return m_matchCase; }
    void SetMatchCase(bool b) { m_matchCase = b; }

    bool GetWholeParagraphText() const { return m_wholeParagraphText; }
    void SetWholeParagraphText(bool b) { m_wholeParagraphText = b; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    bool TransferDataToWindow();
    bool TransferDataFromWindow();

    void FillErrors();
    void FillLibraries(wxRichTextAdvancedFindPresets* libraryToSelect);

////@begin wxRichTextAdvancedFindBulkExceptionDialog event handler declarations

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_LIBRARYCTRL
    void OnRichtextadvancedfindbulkexceptiondialogLibraryctrlSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_CHECKALL
    void OnRichtextadvancedfindbulkexceptiondialogCheckallClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_CLEARALL
    void OnRichtextadvancedfindbulkexceptiondialogClearallClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextAdvancedFindBulkExceptionDialog event handler declarations

////@begin wxRichTextAdvancedFindBulkExceptionDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextAdvancedFindBulkExceptionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextAdvancedFindBulkExceptionDialog member variables
    wxComboBox* m_presetLibraryCtrl;
    wxHtmlCheckListBox* m_matchesCtrl;
    wxCheckBox* m_matchCaseCtrl;
    wxCheckBox* m_wholeParaCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG = 10000,
        ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_LIBRARYCTRL = 10005,
        ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_MATCHESCTRL = 10001,
        ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_CHECKALL = 10002,
        ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_CLEARALL = 10003,
        ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_MATCHCASE = 10004,
        ID_RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_WHOLEPARA = 10006
    };
////@end wxRichTextAdvancedFindBulkExceptionDialog member variables

    wxRichTextAdvancedFindPresetCollectionSource*   m_source;
    ebEpubErrorArray                                m_errors;
    bool                                            m_disableUpdates;
    wxRichTextAdvancedFindPresets*                  m_presets;
    wxString                                        m_category;

    bool                                            m_matchCase;
    bool                                            m_wholeParagraphText;

    static wxUICustomization*                   sm_uiCustomization;
    static long                                 sm_helpId;
};

#endif
    // _RICHTEXTADVANCEDFINDBULKEXCEPTIONDIALOG_H_
