/////////////////////////////////////////////////////////////////////////////
// Name:        richtextimagepropertiesdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     27/08/2010 05:26:16
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTIMAGEPROPERTIESDIALOG_H_
#define _RICHTEXTIMAGEPROPERTIESDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "richtextutils/richtextimageobject.h"
#include "uiutils/uicustomization.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_TITLE _("Image Properties")
#define SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_IDNAME ID_RICHTEXTIMAGEPROPERTIESDIALOG
#define SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxRichTextImagePropertiesDialog class declaration
 */

class wxRichTextImagePropertiesDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextImagePropertiesDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextImagePropertiesDialog();
    wxRichTextImagePropertiesDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTIMAGEPROPERTIESDIALOG_STYLE );

    /// Destructor
    ~wxRichTextImagePropertiesDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Set/get info
    wxRichTextImageInfo& GetInfo() { return m_info; }
    const wxRichTextImageInfo& GetInfo() const { return m_info; }
    void SetInfo(const wxRichTextImageInfo& info) { m_info = info; }

    void SetImageObject(wxRichTextImage* image) { m_imageObject = image; }
    wxRichTextImage* GetImageObject() const { return m_imageObject; }

    void SetRichTextCtrl(wxRichTextCtrl* ctrl) { m_richTextCtrl = ctrl; }
    wxRichTextCtrl* GetRichTextCtrl() const { return m_richTextCtrl; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    bool TransferDataToWindow();
    bool TransferDataFromWindow();

    void ShowImageInfo();

////@begin wxRichTextImagePropertiesDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_ALIGNMENT
    void OnUpdateEnableIfWritable( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTIMAGEPROPERTIES_EXPORT
    void OnRichtextimagepropertiesExportClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_EXPORT
    void OnRichtextimagepropertiesExportUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTIMAGEPROPERTIES_IMPORT
    void OnRichtextimagepropertiesImportClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_IMPORT
    void OnRichtextimagepropertiesImportUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTIMAGEPROPERTIES_UNDO
    void OnRichtextimagepropertiesUndoClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_UNDO
    void OnRichtextimagepropertiesUndoUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextImagePropertiesDialog event handler declarations

////@begin wxRichTextImagePropertiesDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextImagePropertiesDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextImagePropertiesDialog member variables
    wxChoice* m_alignmentCtrl;
    wxTextCtrl* m_leftPaddingCtrl;
    wxTextCtrl* m_rightPaddingCtrl;
    wxTextCtrl* m_topPaddingCtrl;
    wxTextCtrl* m_bottomPaddingCtrl;
    wxTextCtrl* m_widthCtrl;
    wxTextCtrl* m_heightCtrl;
    wxTextCtrl* m_maxWidthCtrl;
    wxTextCtrl* m_maxHeightCtrl;
    wxTextCtrl* m_altTextCtrl;
    wxTextCtrl* m_urlCtrl;
    wxTextCtrl* m_svgCtrl;
    wxTextCtrl* m_nameCtrl;
    wxTextCtrl* m_idCtrl;
    wxTextCtrl* m_classCtrl;
    wxStaticText* m_currentFormatCtrl;
    wxCheckBox* m_preserveFormatCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTIMAGEPROPERTIESDIALOG = 10004,
        ID_RICHTEXTIMAGEPROPERTIES_ALIGNMENT = 10001,
        ID_RICHTEXTIMAGEPROPERTIES_LEFT_PADDING = 10003,
        ID_RICHTEXTIMAGEPROPERTIES_RIGHT_PADDING = 10000,
        ID_RICHTEXTIMAGEPROPERTIES_TOP_PADDING = 10005,
        ID_RICHTEXTIMAGEPROPERTIES_BOTTOM_PADDING = 10006,
        ID_RICHTEXTIMAGEPROPERTIES_WIDTH = 10008,
        ID_RICHTEXTIMAGEPROPERTIES_HEIGHT = 10009,
        ID_RICHTEXTIMAGEPROPERTIES_MAX_WIDTH = 10010,
        ID_RICHTEXTIMAGEPROPERTIES_MAX_HEIGHT = 10011,
        ID_RICHTEXTIMAGEPROPERTIES_ALTTEXT = 10002,
        ID_RICHTEXTIMAGEPROPERTIES_URL = 10007,
        ID_RICHTEXTIMAGEPROPERTIES_SVG = 10045,
        ID_RICHTEXTIMAGEPROPERTIES_NAME = 10040,
        ID_RICHTEXTIMAGEPROPERTIES_ID = 10046,
        ID_RICHTEXTIMAGEPROPERTIES_CLASS = 10048,
        ID_RICHTEXTIMAGEPROPERTIES_CURRENT_FORMAT = 10041,
        ID_RICHTEXTIMAGEPROPERTIES_PRESERVE_FORMAT = 10042,
        ID_RICHTEXTIMAGEPROPERTIES_EXPORT = 10037,
        ID_RICHTEXTIMAGEPROPERTIES_IMPORT = 10038,
        ID_RICHTEXTIMAGEPROPERTIES_UNDO = 10039
    };
////@end wxRichTextImagePropertiesDialog member variables

    wxRichTextImage*    m_imageObject;
    wxRichTextCtrl*     m_richTextCtrl;
    wxRichTextImageInfo m_info;
    int                 m_alignment; // need to use index for language-independence
    // For Undo
    wxRichTextImageBlockArray   m_imageBlocks;
    static wxUICustomization*  sm_uiCustomization;
    static long     sm_helpId;
};

#endif
    // _RICHTEXTIMAGEPROPERTIESDIALOG_H_
