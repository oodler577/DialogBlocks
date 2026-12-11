/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_stcviewcontainer.h
// Purpose:     STC version of text view container
// Author:      Julian Smart
// Modified by: 
// Created:     15/12/2013
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_STCVIEWCONTAINER_H_
#define _BKP_STCVIEWCONTAINER_H_


/*!
 * Includes
 */

#include "codeeditor/codeeditor.h"
#include "wx/srchctrl.h"

/*!
 * Forward declarations
 */

class wxBookPlayerCodeEditorCtrl;
class wxSearchCtrl;

/*!
 * Control identifiers
 */

#define SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_TITLE wxEmptyString
#define SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_IDNAME ID_WXBOOKPLAYERSTCVIEWCONTAINER
#define SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_SIZE wxSize(400, 300)
#define SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_POSITION wxDefaultPosition


/*!
 * wxBookPlayerSTCViewContainer class declaration
 */

class wxBookPlayerSTCViewContainer: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxBookPlayerSTCViewContainer )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxBookPlayerSTCViewContainer();
    wxBookPlayerSTCViewContainer( wxWindow* parent, wxWindowID id = SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_IDNAME, const wxPoint& pos = SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_POSITION, const wxSize& size = SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_SIZE, long style = SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_IDNAME, const wxPoint& pos = SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_POSITION, const wxSize& size = SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_SIZE, long style = SYMBOL_WXBOOKPLAYERSTCVIEWCONTAINER_STYLE );

    /// Destructor
    ~wxBookPlayerSTCViewContainer();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Set the text
    void SetText(const wxString& text, const wxString& language);
    void DoSetText();

    /// Search for the given text
    bool Search(const wxString& text);

    // line is zero-based
    bool GoToLine(int lineNum);

    /// wxEVT_IDLE event handler for ID_WXBOOKPLAYERSTCVIEWCONTAINER
    void OnIdle( wxIdleEvent& event );

    /// wxEVT_COMMAND_SEARCHCTRL_SEARCH_BTN event handler for ID_BOOKPLAYER_TEXT_CONTAINER_SEARCH
    void OnBookplayerTextContainerSearchSearchButtonClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_BOOKPLAYER_TEXT_CONTAINER_SEARCH
    void OnBookplayerTextContainerSearchTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_ENTER event handler for ID_BOOKPLAYER_TEXT_CONTAINER_SEARCH
    void OnBookplayerTextContainerSearchEnter( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_BOOKPLAYER_TEXT_CONTAINER_SEARCH
    void OnBookplayerTextContainerSearchUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_FIND
    void OnFindClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_FIND
    void OnFindUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_BOOKPLAYER_TEXT_CONTAINER_GOTO
    void OnBookplayerTextContainerGotoClick( wxCommandEvent& event );

    void OnBookplayerTextContainerTidyXMLClick( wxCommandEvent& event );

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );

    /// Should we show tooltips?
    static bool ShowToolTips();

    wxBookPlayerCodeEditorCtrl* m_textCtrl;
    wxPanel* m_buttonBar;
    wxSearchCtrl* m_searchCtrl;
    wxButton* m_findButton;
    wxButton* m_gotoLineButton;
    wxStaticText* m_lineNumberCtrl;
    wxCheckBox* m_tidyXMLCtrl;

    /// Control identifiers
    enum {
        ID_WXBOOKPLAYERSTCVIEWCONTAINER = 31000,
        ID_BOOKPLAYER_TEXT_CONTAINER_SEARCH = 31001,
        ID_BOOKPLAYER_TEXT_CONTAINER_GOTO = 31002,
        ID_BOOKPLAYER_TEXT_CONTAINER_TIDY_XML = 31003
    };

    long        m_currentSearchPosition;
    wxString    m_searchText;
    wxString    m_originalText;
    wxString    m_language;
    bool        m_ignoreUpdates;
};

class wxBookPlayerCodeEditorCtrl: public wxCodeEditorCtrl
{
DECLARE_DYNAMIC_CLASS(wxBookPlayerCodeEditorCtrl)
public:
    wxBookPlayerCodeEditorCtrl() { Init(); }

    wxBookPlayerCodeEditorCtrl(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);

    bool Create(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    
    ~wxBookPlayerCodeEditorCtrl();

    /// Override to provide storage for editor settings
    wxCodeEditorSettings* GetEditorSettings() { return sm_settings; }

    static void SetEditorSettings(wxCodeEditorSettings* settings) { sm_settings = settings; }

    void Init();

    static wxCodeEditorSettings* sm_settings;
};

#endif
    // _BKP_TEXTVIEWCONTAINER_H_
