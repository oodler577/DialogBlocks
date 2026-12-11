/////////////////////////////////////////////////////////////////////////////
// Name:        richtextautoreplaceeditordialog2.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/04/2020 12:19:26
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTAUTOREPLACEEDITORDIALOG2_H_
#define _RICHTEXTAUTOREPLACEEDITORDIALOG2_H_

/*!
 * Includes
 */

////@begin includes
////@end includes

#include "uiutils/uicustomization.h"
#include "richtextutils/richtextautoreplace.h"
#include "richtextutils/richtextcontainer.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxRichTextAutoReplaceEditorPanel;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_TITLE _("Auto-Replace Preferences")
#define SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_IDNAME ID_RICHTEXTAUTOREPLACEEDITORDIALOG2
#define SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * wxRichTextAutoReplaceEditorDialog2 class declaration
 */

class wxRichTextAutoReplaceEditorDialog2: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextAutoReplaceEditorDialog2 )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextAutoReplaceEditorDialog2();
    wxRichTextAutoReplaceEditorDialog2( wxRichTextAutoReplaceDatabase* autoReplaceDB, wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_SIZE, long style = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_STYLE );

    /// Creation
    bool Create( wxRichTextAutoReplaceDatabase* autoReplaceDB, wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_SIZE, long style = SYMBOL_WXRICHTEXTAUTOREPLACEEDITORDIALOG2_STYLE );

    /// Destructor
    ~wxRichTextAutoReplaceEditorDialog2();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

////@begin wxRichTextAutoReplaceEditorDialog2 event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextAutoReplaceEditorDialog2 event handler declarations

////@begin wxRichTextAutoReplaceEditorDialog2 member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextAutoReplaceEditorDialog2 member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextAutoReplaceEditorDialog2 member variables
    wxRichTextAutoReplaceEditorPanel* m_panel;
    /// Control identifiers
    enum {
        ID_RICHTEXTAUTOREPLACEEDITORDIALOG2 = 11000,
        ID_RICHTEXTAUTOREPLACEEDITORDIALOG2_PANEL = 11001
    };
////@end wxRichTextAutoReplaceEditorDialog2 member variables

    wxRichTextAutoReplaceDatabase*  m_autoReplaceDB;
    static wxUICustomization*      sm_uiCustomization;
    static long                    sm_helpId;
};

#endif
    // _RICHTEXTAUTOREPLACEEDITORDIALOG2_H_
