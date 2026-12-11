/////////////////////////////////////////////////////////////////////////////
// Name:        epub_custommetadatadialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     20/07/2010 11:16:56
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _EPUB_CUSTOMMETADATADIALOG_H_
#define _EPUB_CUSTOMMETADATADIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "epubutils/epub_utils.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxCheckListBoxEx;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_CUSTOMMETADATADIALOG 10100
#define ID_CUSTOMMETADATADIALOG_LISTBOX 10101
#define ID_CUSTOMMETADATADIALOG_ADD 10102
#define ID_CUSTOMMETADATADIALOG_REMOVE 10103
#define ID_CUSTOMMETADATADIALOG_TAG_NAME 10104
#define ID_CUSTOMMETADATADIALOG_VALUE 10105
#define ID_CUSTOMMETADATADIALOG_EDIT_ELEMENT 10106
#define SYMBOL_EBCUSTOMMETADATADIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_EBCUSTOMMETADATADIALOG_TITLE _("Custom Meta Data")
#define SYMBOL_EBCUSTOMMETADATADIALOG_IDNAME ID_CUSTOMMETADATADIALOG
#define SYMBOL_EBCUSTOMMETADATADIALOG_SIZE wxSize(267, 185)
#define SYMBOL_EBCUSTOMMETADATADIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * ebCustomMetaDataDialog class declaration
 */

class ebCustomMetaDataDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( ebCustomMetaDataDialog )
    DECLARE_EVENT_TABLE()

public:
   /// Constructors
    ebCustomMetaDataDialog();
    ebCustomMetaDataDialog( ebBasicInfo* info, const ebElementArray& metaData, wxWindow* parent, wxWindowID id = SYMBOL_EBCUSTOMMETADATADIALOG_IDNAME, const wxString& caption = SYMBOL_EBCUSTOMMETADATADIALOG_TITLE, const wxPoint& pos = SYMBOL_EBCUSTOMMETADATADIALOG_POSITION, const wxSize& size = SYMBOL_EBCUSTOMMETADATADIALOG_SIZE, long style = SYMBOL_EBCUSTOMMETADATADIALOG_STYLE );

   /// Creation
    bool Create( ebBasicInfo* info, const ebElementArray& metaData, wxWindow* parent, wxWindowID id = SYMBOL_EBCUSTOMMETADATADIALOG_IDNAME, const wxString& caption = SYMBOL_EBCUSTOMMETADATADIALOG_TITLE, const wxPoint& pos = SYMBOL_EBCUSTOMMETADATADIALOG_POSITION, const wxSize& size = SYMBOL_EBCUSTOMMETADATADIALOG_SIZE, long style = SYMBOL_EBCUSTOMMETADATADIALOG_STYLE );

   /// Destructor
    ~ebCustomMetaDataDialog();

   /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Shows the given tag
    void ShowTag(int idx);
    
    /// Populates the tag list
    void PopulateTagList(int sel = -1);

    const ebElementArray& GetMetaData() const { return m_metaData; }
    ebElementArray& GetMetaData() { return m_metaData; }
    void SetMetaData(const ebElementArray& metaData) { m_metaData = metaData; }

    void SetReadOnly(bool b) { m_isReadOnly = b; }
    bool IsReadOnly() const { return m_isReadOnly; }
    
    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin ebCustomMetaDataDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CUSTOMMETADATADIALOG_LISTBOX
    void OnCustommetadatadialogListboxSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKLISTBOX_TOGGLED event handler for ID_CUSTOMMETADATADIALOG_LISTBOX
    void OnCustommetadatadialogListboxToggled( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_LISTBOX
    void OnCustommetadatadialogListboxUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOMMETADATADIALOG_ADD
    void OnCustommetadatadialogAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_ADD
    void OnCustommetadatadialogAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOMMETADATADIALOG_REMOVE
    void OnCustommetadatadialogRemoveClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_REMOVE
    void OnCustommetadatadialogRemoveUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_CUSTOMMETADATADIALOG_TAG_NAME
    void OnCustommetadatadialogTagNameTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_TAG_NAME
    void OnCustommetadatadialogTagNameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_CUSTOMMETADATADIALOG_VALUE
    void OnCustommetadatadialogValueTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_VALUE
    void OnCustommetadatadialogValueUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOMMETADATADIALOG_EDIT_ELEMENT
    void OnCustommetadatadialogEditElementClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOMMETADATADIALOG_EDIT_ELEMENT
    void OnCustommetadatadialogEditElementUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end ebCustomMetaDataDialog event handler declarations

////@begin ebCustomMetaDataDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end ebCustomMetaDataDialog member function declarations

   /// Should we show tooltips?
    static bool ShowToolTips();

////@begin ebCustomMetaDataDialog member variables
    wxCheckListBoxEx* m_listBox;
    wxTextCtrl* m_tagNameCtrl;
    wxTextCtrl* m_valueCtrl;
////@end ebCustomMetaDataDialog member variables

    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;
    
    ebBasicInfo*    m_info;
    ebElementArray  m_metaData;
    
    bool            m_disableUpdates;
    bool            m_isReadOnly;
    int             m_currentTag;
};

#endif
    // _EPUB_CUSTOMMETADATADIALOG_H_
