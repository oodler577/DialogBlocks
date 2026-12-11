/////////////////////////////////////////////////////////////////////////////
// Name:        richtextbibliographynewrefdialog.h
// Purpose:     A prompt for creating or using a citation.
// Author:      Julian Smart
// Modified by: 
// Created:     06/01/2015 10:39:01
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_H_
#define _RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/listctrl.h"
////@end includes

#include "richtextutils/richtextbibref.h"
#include "uiutils/uicustomization.h"
#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxRichTextBibliographyEditorCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_TITLE _("Insert Citation")
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_IDNAME ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextBibliographyNewRefDialog class declaration
 */

class wxRichTextBibliographyNewRefDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextBibliographyNewRefDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextBibliographyNewRefDialog();
    wxRichTextBibliographyNewRefDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTBIBLIOGRAPHYNEWREFDIALOG_STYLE );

    /// Destructor
    ~wxRichTextBibliographyNewRefDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();
    
    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }
    
    void FillDatabases();
    void FillDatabase(int idx);
    
    wxRichTextBibInfo* GetInfo() const { return m_info; }
    void SetInfo(wxRichTextBibInfo* info) { m_info = info; }

    /// Get the properties that this returns
    wxRichTextProperties GetProperties() const;

////@begin wxRichTextBibliographyNewRefDialog event handler declarations

    /// wxEVT_COMMAND_RADIOBUTTON_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_NEW
    void OnRichtextbibliographynewrefdialogNewSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_SHORTNAME
    void OnRichtextbibliographynewrefdialogShortnameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_RADIOBUTTON_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_FROM_DOCUMENT
    void OnRichtextbibliographynewrefdialogFromDocumentSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_FROM_DOCUMENT
    void OnRichtextbibliographynewrefdialogFromDocumentUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASES
    void OnRichtextbibliographynewrefdialogDatabasesSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASES
    void OnRichtextbibliographynewrefdialogDatabasesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LIST_COL_CLICK event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASE
    void OnRichtextbibliographynewrefdialogDatabaseColLeftClick( wxListEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASE
    void OnRichtextbibliographynewrefdialogDatabaseUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

////@end wxRichTextBibliographyNewRefDialog event handler declarations

////@begin wxRichTextBibliographyNewRefDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextBibliographyNewRefDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextBibliographyNewRefDialog member variables
    wxRadioButton* m_newCitationCtrl;
    wxTextCtrl* m_shortNameCtrl;
    wxRadioButton* m_fromDocumentCtrl;
    wxChoice* m_dbChoiceCtrl;
    wxStaticText* m_dbLabelCtrl;
    wxRichTextBibliographyEditorCtrl* m_dbCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG = 10000,
        ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_NEW = 10001,
        ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_SHORTNAME = 10002,
        ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_FROM_DOCUMENT = 10003,
        ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASES = 10004,
        ID_RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_DATABASE = 10005
    };
////@end wxRichTextBibliographyNewRefDialog member variables

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
    bool                        m_disableUpdates;
    wxRichTextBibInfo*          m_info;
};

#endif
    // _RICHTEXTBIBLIOGRAPHYNEWREFDIALOG_H_
