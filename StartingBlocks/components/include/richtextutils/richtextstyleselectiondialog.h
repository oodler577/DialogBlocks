/////////////////////////////////////////////////////////////////////////////
// Name:        richtextstyleselectiondialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     22/04/2013 16:43:06
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTSTYLESELECTIONDIALOG_H_
#define _RICHTEXTSTYLESELECTIONDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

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
#define SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_TITLE _("Styles")
#define SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_IDNAME ID_RICHTEXTSTYLESELECTIONDIALOG
#define SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextStyleSelectionDialog class declaration
 */

class wxRichTextStyleSelectionDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextStyleSelectionDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextStyleSelectionDialog();
    wxRichTextStyleSelectionDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTSTYLESELECTIONDIALOG_STYLE );

    /// Destructor
    ~wxRichTextStyleSelectionDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    const wxArrayString& GetStyleNames() const { return m_styleNames; }
    void SetStyleNames(const wxArrayString& names) { m_styleNames = names; }

    const wxString& GetStyleName() const { return m_styleName; }
    void SetStyleName(const wxString& name) { m_styleName = name; }
    
    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();

////@begin wxRichTextStyleSelectionDialog event handler declarations

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTSTYLESELECTIONDIALOG_STYLES
    void OnRichtextstyleselectiondialogStylesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_LISTBOX_DOUBLECLICKED event handler for ID_RICHTEXTSTYLESELECTIONDIALOG_STYLES
    void OnRichtextstyleselectiondialogStylesDoubleClicked( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_OK
    void OnOkUpdate( wxUpdateUIEvent& event );

////@end wxRichTextStyleSelectionDialog event handler declarations

////@begin wxRichTextStyleSelectionDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextStyleSelectionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextStyleSelectionDialog member variables
    wxListBox* m_stylesCtrl;
    wxTextCtrl* m_styleCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTSTYLESELECTIONDIALOG = 10084,
        ID_RICHTEXTSTYLESELECTIONDIALOG_STYLES = 10085,
        ID_RICHTEXTSTYLESELECTIONDIALOG_STYLE_TEXT = 10086
    };
////@end wxRichTextStyleSelectionDialog member variables

    wxArrayString   m_styleNames;
    wxString        m_styleName;
};

#endif
    // _RICHTEXTSTYLESELECTIONDIALOG_H_
