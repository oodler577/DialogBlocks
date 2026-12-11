/////////////////////////////////////////////////////////////////////////////
// Name:        tts_cerevoicelicencedialog.h
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     21/08/2015 18:34:39
// RCS-ID:
// Copyright:   (c) Anthemion Software Limited
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _TTS_CEREVOICELICENCEDIALOG_H_
#define _TTS_CEREVOICELICENCEDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "uiutils/scrollingdialog.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

class wxTTSCereVoiceHandlerBase;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXTTSCEREVOICELICENCEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXTTSCEREVOICELICENCEDIALOG_TITLE _("Voice")
#define SYMBOL_WXTTSCEREVOICELICENCEDIALOG_IDNAME ID_WXTTSCEREVOICELICENCEDIALOG
#define SYMBOL_WXTTSCEREVOICELICENCEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXTTSCEREVOICELICENCEDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxTTSCereVoiceLicenceDialog class declaration
 */

class wxTTSCereVoiceLicenceDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxTTSCereVoiceLicenceDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxTTSCereVoiceLicenceDialog();
    wxTTSCereVoiceLicenceDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXTTSCEREVOICELICENCEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXTTSCEREVOICELICENCEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXTTSCEREVOICELICENCEDIALOG_POSITION, const wxSize& size = SYMBOL_WXTTSCEREVOICELICENCEDIALOG_SIZE, long style = SYMBOL_WXTTSCEREVOICELICENCEDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXTTSCEREVOICELICENCEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXTTSCEREVOICELICENCEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXTTSCEREVOICELICENCEDIALOG_POSITION, const wxSize& size = SYMBOL_WXTTSCEREVOICELICENCEDIALOG_SIZE, long style = SYMBOL_WXTTSCEREVOICELICENCEDIALOG_STYLE );

    /// Destructor
    ~wxTTSCereVoiceLicenceDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    const wxString& GetVoiceName() const { return m_voiceName; }
    void SetVoiceName(const wxString& name) { m_voiceName = name; }
    
    const wxString& GetVoiceFilename() const { return m_voiceFilename; }
    void SetVoiceFilename(const wxString& filename) { m_voiceFilename = filename; }
    
    const wxString& GetVoiceLicence() const { return m_voiceLicence; }
    void SetVoiceLicence(const wxString& licence) { m_voiceLicence = licence; }
    
    void SetInfo(const wxString& info) { m_info = info; }
    const wxString& GetInfo() const { return m_info; }
    
    wxTTSCereVoiceHandlerBase* GetHandler() const { return m_handler; }
    void SetHandler(wxTTSCereVoiceHandlerBase* handler) { m_handler = handler; }

    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

    bool TryRegister();

////@begin wxTTSCereVoiceLicenceDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE_FILE
    void OnTtscerevoicepropertiesdialogBrowseFileClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE_FILE
    void OnTtscerevoicepropertiesdialogBrowseFileUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_LICENCE_BROWSE
    void OnTtscerevoicepropertiesdialogLicenceBrowseClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

////@end wxTTSCereVoiceLicenceDialog event handler declarations

////@begin wxTTSCereVoiceLicenceDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxTTSCereVoiceLicenceDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxTTSCereVoiceLicenceDialog member variables
    wxTextCtrl* m_nameCtrl;
    wxTextCtrl* m_voiceFilenameCtrl;
    wxTextCtrl* m_licenceCtrl;
    wxTextCtrl* m_propertiesCtrl;
    /// Control identifiers
    enum {
        ID_WXTTSCEREVOICELICENCEDIALOG = 10000,
        ID_TEXTCTRL = 10001,
        ID_TTSCEREVOICEPROPERTIESDIALOG_VOICE_FILE = 10004,
        ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE_FILE = 10005,
        ID_TTSCEREVOICEPROPERTIESDIALOG_LICENCE = 10006,
        ID_TTSCEREVOICEPROPERTIESDIALOG_LICENCE_BROWSE = 10003,
        ID_TTSCEREVOICEPROPERTIESDIALOG_PROPERTIES = 10002
    };
////@end wxTTSCereVoiceLicenceDialog member variables

    wxString m_voiceName;
    wxString m_voiceFilename;
    wxString m_voiceLicence;
    wxString m_info;
    wxTTSCereVoiceHandlerBase* m_handler;
};

#endif
    // _TTS_CEREVOICELICENCEDIALOG_H_
