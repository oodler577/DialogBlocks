/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_textviewcontainer.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     11/08/2010 11:09:06
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_TEXTVIEWCONTAINER_H_
#define _BKP_TEXTVIEWCONTAINER_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/richtext/richtextctrl.h"
#include "wx/srchctrl.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxRichTextCtrl;
class wxSearchCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_TITLE wxEmptyString
#define SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_IDNAME ID_WXBOOKPLAYERTEXTVIEWCONTAINER
#define SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_SIZE wxSize(267, 185)
#define SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxBookPlayerTextViewContainer class declaration
 */

class wxBookPlayerTextViewContainer: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( wxBookPlayerTextViewContainer )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxBookPlayerTextViewContainer();
    wxBookPlayerTextViewContainer( wxWindow* parent, wxWindowID id = SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_IDNAME, const wxPoint& pos = SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_POSITION, const wxSize& size = SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_SIZE, long style = SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_IDNAME, const wxPoint& pos = SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_POSITION, const wxSize& size = SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_SIZE, long style = SYMBOL_WXBOOKPLAYERTEXTVIEWCONTAINER_STYLE );

    /// Destructor
    ~wxBookPlayerTextViewContainer();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Set the text
    void SetText(const wxString& text);

    /// Search for the given text
    bool Search(const wxString& text);

    // line is zero-based
    bool GoToLine(int lineNum);

    wxRichTextCtrl* GetTextCtrl() const { return m_textCtrl; }

////@begin wxBookPlayerTextViewContainer event handler declarations

    /// wxEVT_IDLE event handler for ID_WXBOOKPLAYERTEXTVIEWCONTAINER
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

////@end wxBookPlayerTextViewContainer event handler declarations

////@begin wxBookPlayerTextViewContainer member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxBookPlayerTextViewContainer member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxBookPlayerTextViewContainer member variables
    wxRichTextCtrl* m_textCtrl;
    wxPanel* m_buttonBar;
    wxSearchCtrl* m_searchCtrl;
    wxButton* m_findButton;
    wxButton* m_gotoLineButton;
    wxStaticText* m_lineNumberCtrl;
    /// Control identifiers
    enum {
        ID_WXBOOKPLAYERTEXTVIEWCONTAINER = 31000,
        ID_BOOKPLAYER_TEXT_CONTAINER_SEARCH = 31001,
        ID_BOOKPLAYER_TEXT_CONTAINER_GOTO = 31002
    };
////@end wxBookPlayerTextViewContainer member variables

    long        m_currentSearchPosition;
    wxString    m_searchText;
};

#endif
    // _BKP_TEXTVIEWCONTAINER_H_
