/////////////////////////////////////////////////////////////////////////////
// Name:        cliplibrarydetailsdialog.h
// Purpose:     A dialog for editing clip details.
// Author:      
// Modified by: 
// Created:     12/02/2015 16:55:25
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _CLIPLIBRARYDETAILSDIALOG_H_
#define _CLIPLIBRARYDETAILSDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/html/htmlwin.h"
#include "wx/statline.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxFlexGridSizer;
class wxHtmlWindow;
////@end forward declarations

class wxClipObjectEntry;

class wxClipLibraryDetailsInfo
{
public:
    wxClipLibraryDetailsInfo() { Init(); }
    wxClipLibraryDetailsInfo(const wxClipObjectEntry& entry) { Init(); CopyFrom(entry); }
    wxClipLibraryDetailsInfo(const wxClipLibraryDetailsInfo& info) { Copy(info); }
    
    void Init();
    void Copy(const wxClipLibraryDetailsInfo& info);
    void operator=(const wxClipLibraryDetailsInfo& info) { Copy(info); }
    bool operator==(const wxClipLibraryDetailsInfo& info) const;

    void CopyFrom(const wxClipObjectEntry& entry);
    void CopyTo(wxClipObjectEntry& entry);
    
public:
    wxString    m_label;
    wxString    m_description;
    wxString    m_info;
    wxString    m_tags;
    wxString    m_author;
};

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_TITLE _("Properties")
#define SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_IDNAME ID_CLIPLIBRARYDETAILSDIALOG
#define SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxClipLibraryDetailsDialog class declaration
 */

class wxClipLibraryDetailsDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxClipLibraryDetailsDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxClipLibraryDetailsDialog();
    wxClipLibraryDetailsDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_POSITION, const wxSize& size = SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_SIZE, long style = SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_IDNAME, const wxString& caption = SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_POSITION, const wxSize& size = SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_SIZE, long style = SYMBOL_WXCLIPLIBRARYDETAILSDIALOG_STYLE );

    /// Destructor
    ~wxClipLibraryDetailsDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    wxClipLibraryDetailsInfo& GetData() { return m_data; }
    const wxClipLibraryDetailsInfo& GetData() const { return m_data; }

    void SetData(const wxClipLibraryDetailsInfo& data) { m_data = data; }
    
    virtual bool TransferDataToWindow();

    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }
    bool IsReadOnly() const { return m_readOnly; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin wxClipLibraryDetailsDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxClipLibraryDetailsDialog event handler declarations

////@begin wxClipLibraryDetailsDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxClipLibraryDetailsDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxClipLibraryDetailsDialog member variables
    wxBoxSizer* m_innerSizer;
    wxFlexGridSizer* m_gridSizer;
    wxTextCtrl* m_labelCtrl;
    wxTextCtrl* m_authorCtrl;
    wxTextCtrl* m_tagsCtrl;
    wxTextCtrl* m_descrCtrl;
    wxHtmlWindow* m_infoCtrl;
    /// Control identifiers
    enum {
        ID_CLIPLIBRARYDETAILSDIALOG = 10000,
        ID_CLIPLIBRARYDETAILSDIALOG_LABEL = 10001,
        ID_CLIPLIBRARYDETAILSDIALOG_AUTHOR = 10002,
        ID_CLIPLIBRARYDETAILSDIALOG_TAGS = 10003,
        ID_CLIPLIBRARYDETAILSDIALOG_DESCR = 10004,
        ID_CLIPLIBRARYDETAILSDIALOG_INFO = 10005
    };
////@end wxClipLibraryDetailsDialog member variables

    wxClipLibraryDetailsInfo    m_data;
    bool                        m_readOnly;

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;
};

#endif
    // _CLIPLIBRARYDETAILSDIALOG_H_
