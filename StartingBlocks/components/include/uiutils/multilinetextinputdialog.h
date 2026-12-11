/////////////////////////////////////////////////////////////////////////////
// Name:        multilinetextinputdialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     01/01/2025 17:00:25
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _MULTILINETEXTINPUTDIALOG_H_
#define _MULTILINETEXTINPUTDIALOG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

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
#define ID_MULTILINETEXTINPUTDIALOG 10000
#define SYMBOL_WXMULTILINETEXTINPUTDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXMULTILINETEXTINPUTDIALOG_TITLE _("Enter Text")
#define SYMBOL_WXMULTILINETEXTINPUTDIALOG_IDNAME ID_MULTILINETEXTINPUTDIALOG
#define SYMBOL_WXMULTILINETEXTINPUTDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXMULTILINETEXTINPUTDIALOG_POSITION wxDefaultPosition
////@end control identifiers

class wxMultilineTextInputData: public wxObject
{
public:

    wxMultilineTextInputData() { Init(); }
    wxMultilineTextInputData(const wxMultilineTextInputData& data) { Copy(data); }

    void Copy(const wxMultilineTextInputData& data);
    void operator= (const wxMultilineTextInputData& data) { Copy(data); }

    void Init() {}

    const wxString& GetTextLabel() { return m_textLabel; }
    void SetDescriptionLabel(const wxString& label) { m_textLabel = label; }

    const wxString& GetText() const { return m_text; }
    void SetText(const wxString& text) { m_text = text; }

    wxString    m_textLabel;
    wxString    m_text;
};

/*!
 * wxMultilineTextInputDialog class declaration
 */

class wxMultilineTextInputDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxMultilineTextInputDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxMultilineTextInputDialog();
    wxMultilineTextInputDialog( const wxMultilineTextInputData& data, wxWindow* parent, wxWindowID id = SYMBOL_WXMULTILINETEXTINPUTDIALOG_IDNAME, const wxString& caption = SYMBOL_WXMULTILINETEXTINPUTDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXMULTILINETEXTINPUTDIALOG_POSITION, const wxSize& size = SYMBOL_WXMULTILINETEXTINPUTDIALOG_SIZE, long style = SYMBOL_WXMULTILINETEXTINPUTDIALOG_STYLE );

    /// Creation
    bool Create( const wxMultilineTextInputData& data, wxWindow* parent, wxWindowID id = SYMBOL_WXMULTILINETEXTINPUTDIALOG_IDNAME, const wxString& caption = SYMBOL_WXMULTILINETEXTINPUTDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXMULTILINETEXTINPUTDIALOG_POSITION, const wxSize& size = SYMBOL_WXMULTILINETEXTINPUTDIALOG_SIZE, long style = SYMBOL_WXMULTILINETEXTINPUTDIALOG_STYLE );

    /// Destructor
    ~wxMultilineTextInputDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    const wxMultilineTextInputData& GetData() const { return m_data; }
    wxMultilineTextInputData& GetData() { return m_data; }
    void SetData(const wxMultilineTextInputData& data) { m_data = data; }

////@begin wxMultilineTextInputDialog event handler declarations

////@end wxMultilineTextInputDialog event handler declarations

////@begin wxMultilineTextInputDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxMultilineTextInputDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxMultilineTextInputDialog member variables
    wxBoxSizer* m_innerSizer;
    wxStaticText* m_labelCtrl;
    wxTextCtrl* m_textCtrl;
////@end wxMultilineTextInputDialog member variables

    wxMultilineTextInputData m_data;
};

#endif
    // _MULTILINETEXTINPUTDIALOG_H_
