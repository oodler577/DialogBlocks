/////////////////////////////////////////////////////////////////////////////
// Name:        tts_programlocationdialog.h
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     21/08/2015 08:57:35
// RCS-ID:
// Copyright:   (c) Anthemion Software Limited
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _TTS_PROGRAMLOCATIONDIALOG_H_
#define _TTS_PROGRAMLOCATIONDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

#include "tts/tts.h"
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
#define SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_TITLE _("Location")
#define SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_IDNAME ID_TTSPROGRAMLOCATIONDIALOG
#define SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxTTSProgramLocationDialog class declaration
 */

class wxTTSProgramLocationDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxTTSProgramLocationDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxTTSProgramLocationDialog();
    wxTTSProgramLocationDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_SIZE, long style = SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_SIZE, long style = SYMBOL_WXTTSPROGRAMLOCATIONDIALOG_STYLE );

    /// Destructor
    ~wxTTSProgramLocationDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Set info
    void SetInfo(const wxTTSSpeechSettingsInfo& info) { m_info = info; }

    /// Get info
    const wxTTSSpeechSettingsInfo& GetInfo() const { return m_info; }

    /// Data transfer
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

////@begin wxTTSProgramLocationDialog event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ENGINE_PROGRAM_LOCATION
    void OnApplicationPreferencesEngineProgramLocationUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_APPLICATION_PREFERENCES_BROWSE_ENGINE_PROGRAM_LOCATION
    void OnApplicationPreferencesBrowseEngineProgramLocationClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_BROWSE_ENGINE_PROGRAM_LOCATION
    void OnApplicationPreferencesBrowseEngineProgramLocationUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_ENGINE_DATA_FOLDER
    void OnApplicationPreferencesEngineDataFolderUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_APPLICATION_PREFERENCES_BROWSE_ESPEAK_DATA_FOLDER
    void OnApplicationPreferencesBrowseEspeakDataFolderClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_APPLICATION_PREFERENCES_BROWSE_ESPEAK_DATA_FOLDER
    void OnApplicationPreferencesBrowseEspeakDataFolderUpdate( wxUpdateUIEvent& event );

////@end wxTTSProgramLocationDialog event handler declarations

////@begin wxTTSProgramLocationDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxTTSProgramLocationDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxTTSProgramLocationDialog member variables
    wxTextCtrl* m_engineProgramLocation;
    wxTextCtrl* m_engineDataFolder;
    /// Control identifiers
    enum {
        ID_TTSPROGRAMLOCATIONDIALOG = 10000,
        ID_APPLICATION_PREFERENCES_ENGINE_PROGRAM_LOCATION = 13004,
        ID_APPLICATION_PREFERENCES_BROWSE_ENGINE_PROGRAM_LOCATION = 13005,
        ID_APPLICATION_PREFERENCES_ENGINE_DATA_FOLDER = 13006,
        ID_APPLICATION_PREFERENCES_BROWSE_ESPEAK_DATA_FOLDER = 13007
    };
////@end wxTTSProgramLocationDialog member variables

    wxTTSSpeechSettingsInfo m_info;
};

#endif
    // _TTS_PROGRAMLOCATIONDIALOG_H_
