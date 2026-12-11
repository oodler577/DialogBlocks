/////////////////////////////////////////////////////////////////////////////
// Name:        richtextmediapropertiesdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     27/08/2010 05:26:16
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTMEDIAPROPERTIESDIALOG_H_
#define _RICHTEXTMEDIAPROPERTIESDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "richtextutils/richtextmediaobject.h"
#include "uiutils/uicustomization.h"
#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_STYLE wxCAPTION|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_TITLE _("Media Properties")
#define SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_IDNAME ID_RICHTEXTMEDIAPROPERTIESDIALOG
#define SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextMediaPropertiesDialog class declaration
 */

class wxRichTextMediaPropertiesDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextMediaPropertiesDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextMediaPropertiesDialog();
    wxRichTextMediaPropertiesDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTMEDIAPROPERTIESDIALOG_STYLE );

    /// Destructor
    ~wxRichTextMediaPropertiesDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Set/get info
    wxRichTextMediaInfo& GetInfo() { return m_info; }
    const wxRichTextMediaInfo& GetInfo() const { return m_info; }
    void SetInfo(const wxRichTextMediaInfo& info) { m_info = info; }

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    static wxRichTextSpecialObjectTemplates* GetTemplates() { return sm_templates; }
    static void SetTemplates(wxRichTextSpecialObjectTemplates* templates) { sm_templates = templates; }

////@begin wxRichTextMediaPropertiesDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIES_MEDIA_KIND
    void OnUpdateEnableIfWritable( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextMediaPropertiesDialog event handler declarations

////@begin wxRichTextMediaPropertiesDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextMediaPropertiesDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextMediaPropertiesDialog member variables
    wxComboBox* m_mediaKindCtrl;
    wxComboBox* m_filesCtrl;
    wxComboBox* m_posterFileCtrl;
    wxTextCtrl* m_altTextCtrl;
    wxTextCtrl* m_urlCtrl;
    wxChoice* m_alignmentCtrl;
    wxTextCtrl* m_leftPaddingCtrl;
    wxTextCtrl* m_rightPaddingCtrl;
    wxTextCtrl* m_topPaddingCtrl;
    wxTextCtrl* m_bottomPaddingCtrl;
    wxTextCtrl* m_widthCtrl;
    wxTextCtrl* m_heightCtrl;
    wxTextCtrl* m_maxWidthCtrl;
    wxTextCtrl* m_maxHeightCtrl;
    wxTextCtrl* m_idCtrl;
    wxTextCtrl* m_classCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTMEDIAPROPERTIESDIALOG = 10029,
        ID_RICHTEXTMEDIAPROPERTIES_MEDIA_KIND = 10031,
        ID_RICHTEXTMEDIAPROPERTIES_FILENAME = 10033,
        ID_RICHTEXTMEDIAPROPERTIES_POSTER_FILENAME = 10049,
        ID_RICHTEXTMEDIAPROPERTIES_TITLE = 10050,
        ID_RICHTEXTMEDIAPROPERTIES_ALTTEXT = 10051,
        ID_RICHTEXTMEDIAPROPERTIES_URL = 10052,
        ID_RICHTEXTMEDIAPROPERTIES_SHOW_CONTROLS = 10053,
        ID_RICHTEXTIMAGEPROPERTIES_ALIGNMENT = 10054,
        ID_RICHTEXTIMAGEPROPERTIES_LEFT_PADDING = 10055,
        ID_RICHTEXTIMAGEPROPERTIES_RIGHT_PADDING = 10056,
        ID_RICHTEXTIMAGEPROPERTIES_TOP_PADDING = 10057,
        ID_RICHTEXTIMAGEPROPERTIES_BOTTOM_PADDING = 10058,
        ID_RICHTEXTIMAGEPROPERTIES_WIDTH = 10059,
        ID_RICHTEXTIMAGEPROPERTIES_HEIGHT = 10060,
        ID_RICHTEXTIMAGEPROPERTIES_MAX_WIDTH = 10061,
        ID_RICHTEXTIMAGEPROPERTIES_MAX_HEIGHT = 10062,
        ID_RICHTEXTIMAGEPROPERTIES_ID = 10063,
        ID_RICHTEXTIMAGEPROPERTIES_CLASS = 10064
    };
////@end wxRichTextMediaPropertiesDialog member variables

    wxRichTextMediaInfo m_info;
    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;
    static wxRichTextSpecialObjectTemplates* sm_templates;
    bool m_readOnly;
};

#endif
    // _RICHTEXTMEDIAPROPERTIESDIALOG_H_
