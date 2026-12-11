/////////////////////////////////////////////////////////////////////////////
// Name:        textanddescriptiondialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     11/03/2010 09:47:16
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _TEXTANDDESCRIPTIONDIALOG_H_
#define _TEXTANDDESCRIPTIONDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "uiutils/scrollingdialog.h"

#include "wx/textdlg.h"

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
#define ID_TEXTANDDESCRIPTIONDIALOG -1
#define SYMBOL_WXTEXTANDDESCRIPTIONDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXTEXTANDDESCRIPTIONDIALOG_TITLE _("Enter Text")
#define SYMBOL_WXTEXTANDDESCRIPTIONDIALOG_IDNAME ID_TEXTANDDESCRIPTIONDIALOG
#define SYMBOL_WXTEXTANDDESCRIPTIONDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXTEXTANDDESCRIPTIONDIALOG_POSITION wxDefaultPosition
////@end control identifiers

class wxTextAndDescriptionData: public wxObject
{
public:

    wxTextAndDescriptionData() { Init(); }
    wxTextAndDescriptionData(const wxTextAndDescriptionData& data) { Copy(data); }

    void Copy(const wxTextAndDescriptionData& data);
    void operator= (const wxTextAndDescriptionData& data) { Copy(data); }

    void Init();

    const wxString& GetNameLabel() const { return m_nameLabel; }
    void SetNameLabel(const wxString& label) { m_nameLabel = label; }

    const wxString& GetNameText() const { return m_nameText; }
    void SetNameText(const wxString& text) { m_nameText = text; }

    const wxString& GetDescriptionLabel() { return m_descriptionLabel; }
    void SetDescriptionLabel(const wxString& label) { m_descriptionLabel = label; }

    const wxString& GetDescriptionText() const { return m_descriptionText; }
    void SetDescriptionText(const wxString& text) { m_descriptionText = text; }

    const wxString& GetBaseOnLabel() const { return m_baseOnLabel; }
    void SetBaseOnLabel(const wxString& label) { m_baseOnLabel = label; }
    
    const wxArrayString& GetBaseOnChoices() const { return m_baseOnChoices; }
    void SetBaseOnChoices(const wxArrayString& choices) { m_baseOnChoices = choices; }

    const wxString& GetBaseOnSelection() const { return m_baseOnSelection; }
    void SetBaseOnSelection(const wxString& sel) { m_baseOnSelection = sel; }

    wxString    m_nameLabel;
    wxString    m_nameText;
    wxString    m_descriptionLabel;
    wxString    m_descriptionText;
    wxString    m_baseOnLabel;
    wxArrayString   m_baseOnChoices;
    wxString   m_baseOnSelection;
};


/*!
 * wxTextAndDescriptionDialog class declaration
 */

#define wxTDD_NO_DESCRIPTION 0x0020
//#define wxTDD_NO_NAME 0x0040

class wxTextAndDescriptionDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxTextAndDescriptionDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxTextAndDescriptionDialog();
    wxTextAndDescriptionDialog( const wxTextAndDescriptionData& data, wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& caption = _("Enter Text"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL );

    /// Creation
    bool Create( const wxTextAndDescriptionData& data, wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& caption = _("Enter Text"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL );

    /// Destructor
    ~wxTextAndDescriptionDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    void SetData(const wxTextAndDescriptionData& data) { m_data = data; }
    wxTextAndDescriptionData& GetData() { return m_data; }
    const wxTextAndDescriptionData& GetData() const { return m_data; }

////@begin wxTextAndDescriptionDialog event handler declarations

////@end wxTextAndDescriptionDialog event handler declarations

////@begin wxTextAndDescriptionDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxTextAndDescriptionDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxTextAndDescriptionDialog member variables
    wxBoxSizer* m_innerSizer;
    wxStaticText* m_nameLabelCtrl;
    wxTextCtrl* m_nameTextCtrl;
    wxStaticText* m_descriptionLabelCtrl;
    wxTextCtrl* m_descriptionTextCtrl;
    wxBoxSizer* m_baseOnSizer;
    wxStaticText* m_baseOnLabelCtrl;
    wxComboBox* m_baseOnComboBox;
////@end wxTextAndDescriptionDialog member variables

    wxTextAndDescriptionData m_data;
};

// Replacement for standard wxGetTextFromUser
wxString wxGetTextFromUserEnh(const wxString& message, const wxString& caption = wxGetTextFromUserPromptStr,
    const wxString& defaultValue = wxEmptyString, wxWindow* parent = NULL, int x = wxDefaultCoord, int y = wxDefaultCoord,
    bool centre = true);

#endif
    // _TEXTANDDESCRIPTIONDIALOG_H_
