/////////////////////////////////////////////////////////////////////////////
// Name:        richtextmediapropertiespage.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/11/2013 16:28:39
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTMEDIAPROPERTIESPAGE_H_
#define _RICHTEXTMEDIAPROPERTIESPAGE_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
#include "wx/notebook.h"
#include "wx/valgen.h"
////@end includes

#include "richtextutils/richtextmediaobject.h"
#include "uiutils/uicustomization.h"
#include "wx/richtext/richtextdialogpage.h"


/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_STYLE wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_TITLE wxEmptyString
#define SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_IDNAME ID_RICHTEXTMEDIAPROPERTIESPAGE
#define SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextMediaPropertiesPage class declaration
 */

class wxRichTextMediaPropertiesPage: public wxRichTextDialogPage
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextMediaPropertiesPage )
    DECLARE_EVENT_TABLE()

public:
    DECLARE_HELP_PROVISION()

    /// Constructors
    wxRichTextMediaPropertiesPage();
    wxRichTextMediaPropertiesPage( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_SIZE, long style = SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_SIZE, long style = SYMBOL_WXRICHTEXTMEDIAPROPERTIESPAGE_STYLE );

    /// Destructor
    ~wxRichTextMediaPropertiesPage();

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

    // Not necessary, we do it dynamically
    //const wxArrayString& GetAvailableResources() const { return m_availableResources; }
    //void SetAvailableResources(const wxArrayString& names) { m_availableResources = names; }

    static wxRichTextSpecialObjectTemplates* GetTemplates() { return sm_templates; }
    static void SetTemplates(wxRichTextSpecialObjectTemplates* templates) { sm_templates = templates; }

    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();
    
    void SaveCurrentTrack();
    void ShowTrack(int track);
    void FillTracks();
    void UpdateTrackListString();

////@begin wxRichTextMediaPropertiesPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIES_MEDIA_KIND
    void OnUpdateEnableIfWritable( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LIST
    void OnRichtextmediapropertiespageTrackListSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_ADD
    void OnRichtextmediapropertiespageTrackAddClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_ADD
    void OnRichtextmediapropertiespageTrackAddUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DELETE
    void OnRichtextmediapropertiespageTrackDeleteClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DELETE
    void OnRichtextmediapropertiespageTrackDeleteUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_CLEAR
    void OnRichtextmediapropertiespageTrackClearClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_CLEAR
    void OnRichtextmediapropertiespageTrackClearUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_KIND
    void OnRichtextmediapropertiespageTrackKindSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_KIND
    void OnRichtextmediapropertiespageTrackKindUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_KIND
    void OnRichtextmediapropertiespageTrackKindUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_FILENAME
    void OnRichtextmediapropertiespageTrackFilenameSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_FILENAME
    void OnRichtextmediapropertiespageTrackFilenameUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_FILENAME
    void OnRichtextmediapropertiespageTrackFilenameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LANG
    void OnRichtextmediapropertiespageTrackLangSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LANG
    void OnRichtextmediapropertiespageTrackLangUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LANG
    void OnRichtextmediapropertiespageTrackLangUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LABEL
    void OnRichtextmediapropertiespageTrackLabelTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LABEL
    void OnRichtextmediapropertiespageTrackLabelUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DEFAULT
    void OnRichtextmediapropertiespageTrackDefaultUpdate( wxUpdateUIEvent& event );

////@end wxRichTextMediaPropertiesPage event handler declarations

////@begin wxRichTextMediaPropertiesPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextMediaPropertiesPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextMediaPropertiesPage member variables
    wxBoxSizer* m_staticTOCHeader;
    wxComboBox* m_mediaKindCtrl;
    wxComboBox* m_filesCtrl;
    wxComboBox* m_posterFileCtrl;
    wxTextCtrl* m_altTextCtrl;
    wxComboBox* m_mediaTypeCtrl;
    wxListBox* m_trackListBox;
    wxComboBox* m_trackKindCtrl;
    wxComboBox* m_trackFileCtrl;
    wxComboBox* m_trackLanguageCtrl;
    wxTextCtrl* m_trackLabelCtrl;
    wxCheckBox* m_trackDefaultCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTMEDIAPROPERTIESPAGE = 10030,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_NOTEBOOK = 10038,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_GENERAL_TAB = 10039,
        ID_RICHTEXTMEDIAPROPERTIES_MEDIA_KIND = 10031,
        ID_RICHTEXTMEDIAPROPERTIES_FILENAME = 10032,
        ID_RICHTEXTMEDIAPROPERTIES_POSTER_FILENAME = 10033,
        ID_RICHTEXTMEDIAPROPERTIES_TITLE = 10034,
        ID_RICHTEXTMEDIAPROPERTIES_ALTTEXT = 10035,
        ID_RICHTEXTMEDIAPROPERTIES_MEDIA_TYPE = 10036,
        ID_RICHTEXTMEDIAPROPERTIES_SHOW_CONTROLS = 10037,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACKS_TAB = 10040,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LIST = 10041,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_ADD = 10042,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DELETE = 10044,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_CLEAR = 10045,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_KIND = 10043,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_FILENAME = 10046,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LANG = 10047,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LABEL = 10048,
        ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DEFAULT = 10049
    };
////@end wxRichTextMediaPropertiesPage member variables

    wxRichTextMediaInfo                     m_info;
    wxRichTextMediaTracksInfo               m_tracks;
    int                                     m_currentTrack;
    //wxArrayString       m_availableResources;
    static wxRichTextSpecialObjectTemplates* sm_templates;
    bool                                    m_readOnly;
    bool                                    m_ignoreUpdate;
};

#endif
    // _RICHTEXTMEDIAPROPERTIESPAGE_H_
