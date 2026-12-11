/////////////////////////////////////////////////////////////////////////////
// Name:        multiplechoicedlg.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     11/03/2008 11:22:22
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _MULTIPLECHOICEDLG_H_
#define _MULTIPLECHOICEDLG_H_


/*!
 * Includes
 */

////@begin includes
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxCheckListBoxEx;
class wxBoxSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXMULTIPLECHOICEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXMULTIPLECHOICEDIALOG_TITLE _("Multiple Item Selection")
#define SYMBOL_WXMULTIPLECHOICEDIALOG_IDNAME ID_MULTIPLECHOICEDIALOG
#define SYMBOL_WXMULTIPLECHOICEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXMULTIPLECHOICEDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxMultipleChoiceDialog class declaration
 */

class wxMultipleChoiceDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxMultipleChoiceDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxMultipleChoiceDialog();
    wxMultipleChoiceDialog( wxWindow* parent, const wxString& message, const wxString& caption, const wxArrayString& choices, long style = SYMBOL_WXMULTIPLECHOICEDIALOG_STYLE, const wxPoint& pos = SYMBOL_WXMULTIPLECHOICEDIALOG_POSITION);

    /// Creation
    bool Create( wxWindow* parent, const wxString& message, const wxString& caption, const wxArrayString& choices, long style = SYMBOL_WXMULTIPLECHOICEDIALOG_STYLE, const wxPoint& pos = SYMBOL_WXMULTIPLECHOICEDIALOG_POSITION );

    /// Destructor
    ~wxMultipleChoiceDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    virtual void CreateControls();
    
    /// Gets the selections
    wxArrayInt GetSelections() const;

    /// Sets the selections
    void SetSelections(wxArrayInt& selections);

    /// Sets all the selections
    void SelectAll(bool select = true);
    
    /// Allows customisation, adding buttons in addition to the check all/clear all buttons.
    wxBoxSizer* GetListOperationSizer() const { return m_listOperationSizer; }
    
    /// Gets the checklistbox
    wxCheckListBoxEx* GetListBox() const { return m_listBox; }

////@begin wxMultipleChoiceDialog event handler declarations

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIPLECHOICE_CHECKALL
    void OnMultiplechoiceCheckallClick( wxCommandEvent& event );

   /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_MULTIPLECHOICE_CLEARALL
    void OnMultiplechoiceClearallClick( wxCommandEvent& event );

////@end wxMultipleChoiceDialog event handler declarations

////@begin wxMultipleChoiceDialog member function declarations

   /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

   /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxMultipleChoiceDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxMultipleChoiceDialog member variables
    wxStaticText* m_promptCtrl;
    wxCheckListBoxEx* m_listBox;
    wxBoxSizer* m_listOperationSizer;
   /// Control identifiers
    enum {
        ID_MULTIPLECHOICEDIALOG = 30000,
        ID_MULTIPLECHOICE_CHECKLISTBOX = 30001,
        ID_MULTIPLECHOICE_CHECKALL = 30002,
        ID_MULTIPLECHOICE_CLEARALL = 30003
    };
////@end wxMultipleChoiceDialog member variables

    wxArrayString   m_choices;
    wxString        m_message;
};

#endif
    // _MULTIPLECHOICEDLG_H_
