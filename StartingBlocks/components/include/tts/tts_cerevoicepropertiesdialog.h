/////////////////////////////////////////////////////////////////////////////
// Name:        tts_cerevoicepropertiesdialog.h
// Purpose:
// Author:      Julian Smart
// Modified by:
// Created:     21/08/2015 12:04:56
// RCS-ID:
// Copyright:   (c) Anthemion Software Limited
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _TTS_CEREVOICEPROPERTIESDIALOG_H_
#define _TTS_CEREVOICEPROPERTIESDIALOG_H_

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
class wxBoxSizer;
////@end forward declarations

class wxTTSCereVoiceHandlerBase;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_TITLE _("Properties")
#define SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_IDNAME ID_TTSCEREVOICEPROPERTIESDIALOG
#define SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxTTSCereVoicePropertiesDialog class declaration
 */

class wxTTSCereVoicePropertiesDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxTTSCereVoicePropertiesDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxTTSCereVoicePropertiesDialog();
    wxTTSCereVoicePropertiesDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_IDNAME, const wxString& caption = SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_POSITION, const wxSize& size = SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_SIZE, long style = SYMBOL_WXTTSCEREVOICEPROPERTIESDIALOG_STYLE );

    /// Destructor
    ~wxTTSCereVoicePropertiesDialog();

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
    
    void FillVoiceList();
    void ShowVoice(int idx);
    void SaveCurrentVoice();

    wxTTSCereVoiceHandlerBase* GetHandler() const { return m_handler; }
    void SetHandler(wxTTSCereVoiceHandlerBase* handler) { m_handler = handler; }

////@begin wxTTSCereVoicePropertiesDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_LISTBOX
    void OnTtscerevoicepropertiesdialogListboxSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_ADD
    void OnTtscerevoicepropertiesdialogAddClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_EDIT
    void OnTtscerevoicepropertiesdialogEditClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_EDIT
    void OnTtscerevoicepropertiesdialogEditUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_DELETE
    void OnTtscerevoicepropertiesdialogDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_DELETE
    void OnTtscerevoicepropertiesdialogDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE
    void OnTtscerevoicepropertiesdialogBrowseClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE
    void OnTtscerevoicepropertiesdialogBrowseUpdate( wxUpdateUIEvent& event );

////@end wxTTSCereVoicePropertiesDialog event handler declarations

////@begin wxTTSCereVoicePropertiesDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxTTSCereVoicePropertiesDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxTTSCereVoicePropertiesDialog member variables
    wxBoxSizer* m_innerSizer;
    wxListBox* m_listCtrl;
    wxBoxSizer* m_programLocationSizer;
    wxTextCtrl* m_engineProgramLocation;
    /// Control identifiers
    enum {
        ID_TTSCEREVOICEPROPERTIESDIALOG = 10000,
        ID_TTSCEREVOICEPROPERTIESDIALOG_LISTBOX = 10001,
        ID_TTSCEREVOICEPROPERTIESDIALOG_ADD = 10002,
        ID_TTSCEREVOICEPROPERTIESDIALOG_EDIT = 10004,
        ID_TTSCEREVOICEPROPERTIESDIALOG_DELETE = 10003,
        ID_TTSCEREVOICEPROPERTIESDIALOG_PROGRAM_LOCATION = 13004,
        ID_TTSCEREVOICEPROPERTIESDIALOG_BROWSE = 13005
    };
////@end wxTTSCereVoicePropertiesDialog member variables

    wxTTSSpeechSettingsInfo     m_info;
    int                         m_currentVoice;
    wxTTSCereVoiceHandlerBase*  m_handler;
};

#endif
    // _TTS_CEREVOICEPROPERTIESDIALOG_H_
