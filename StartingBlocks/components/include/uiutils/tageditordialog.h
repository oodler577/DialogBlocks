/////////////////////////////////////////////////////////////////////////////
// Name:        tageditordialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     17/05/2011 10:47:31
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _TAGEDITORDIALOG_H_
#define _TAGEDITORDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

#include "uiutils/tags.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_TAGEDITORDIALOG 10000
#define ID_TAGEDITOR_AVAILABLE_TAGS 10001
#define ID_TAGEDITOR_EDIT_TYPE 10005
#define ID_TAGEDITOR_NEW_TYPE 10002
#define ID_TAGEDITOR_DELETE_TAG 10003
#define ID_TAGEDITOR_ADD_TO_DOCUMENT 10006
#define ID_TAGEDITOR_REMOVE_FROM_DOCUMENT 10007
#define ID_TAGEDITOR_DOCUMENT_TAG_LISTBOX 10004
#define SYMBOL_WXTAGEDITORDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXTAGEDITORDIALOG_TITLE _("Tag Editor")
#define SYMBOL_WXTAGEDITORDIALOG_IDNAME ID_TAGEDITORDIALOG
#define SYMBOL_WXTAGEDITORDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXTAGEDITORDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxTagEditorDialog class declaration
 */

class wxTagEditorDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxTagEditorDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxTagEditorDialog();
    wxTagEditorDialog( const wxArrayString& tags, wxTagManager* manager, wxWindow* parent, wxWindowID id = SYMBOL_WXTAGEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXTAGEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXTAGEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXTAGEDITORDIALOG_SIZE, long style = SYMBOL_WXTAGEDITORDIALOG_STYLE );

    /// Creation
    bool Create( const wxArrayString& tags, wxTagManager* manager, wxWindow* parent, wxWindowID id = SYMBOL_WXTAGEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXTAGEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXTAGEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXTAGEDITORDIALOG_SIZE, long style = SYMBOL_WXTAGEDITORDIALOG_STYLE );

    /// Destructor
    ~wxTagEditorDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    wxTagManager* GetTagManager() const { return m_tagManager; }
    void SetTagManager(wxTagManager* manager) { m_tagManager = manager; }

    const wxArrayString& GetTags() const { return m_tags; }
    void SetTags(const wxArrayString& tags) { m_tags = tags; }
    
    bool GetTagTypesModified() const { return m_tagTypesModified; }
    
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

    void FillTagTypes();
    void FillDocumentTags();

////@begin wxTagEditorDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_DOUBLECLICKED event handler for ID_TAGEDITOR_AVAILABLE_TAGS
    void OnTageditorAvailableTagsDoubleClicked( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TAGEDITOR_EDIT_TYPE
    void OnTageditorEditTypeClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TAGEDITOR_EDIT_TYPE
    void OnTageditorEditTypeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TAGEDITOR_NEW_TYPE
    void OnTageditorNewTypeClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TAGEDITOR_DELETE_TAG
    void OnTageditorDeleteTagClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TAGEDITOR_DELETE_TAG
    void OnTageditorDeleteTagUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TAGEDITOR_ADD_TO_DOCUMENT
    void OnTageditorAddToDocumentClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TAGEDITOR_ADD_TO_DOCUMENT
    void OnTageditorAddToDocumentUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TAGEDITOR_REMOVE_FROM_DOCUMENT
    void OnTageditorRemoveFromDocumentClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TAGEDITOR_REMOVE_FROM_DOCUMENT
    void OnTageditorRemoveFromDocumentUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LISTBOX_DOUBLECLICKED event handler for ID_TAGEDITOR_DOCUMENT_TAG_LISTBOX
    void OnTageditorDocumentTagListboxDoubleClicked( wxCommandEvent& event );

////@end wxTagEditorDialog event handler declarations

////@begin wxTagEditorDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxTagEditorDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxTagEditorDialog member variables
    wxListBox* m_tagTypesListBox;
    wxListBox* m_documentTagListBox;
////@end wxTagEditorDialog member variables

    wxTagManager*   m_tagManager;
    wxArrayString    m_tags;
    bool            m_tagTypesModified;
};

#endif
    // _TAGEDITORDIALOG_H_
