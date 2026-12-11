/////////////////////////////////////////////////////////////////////////////
// Name:        messageboxex.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     12/11/05 13:05:56
// RCS-ID:      
// Copyright:   (c) Julian Smart, Anthemion Software Ltd
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _MESSAGEBOXEX_H_
#define _MESSAGEBOXEX_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/valgen.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "uiutils/htmlwindowenh.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXMESSAGEDIALOGEX_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXMESSAGEDIALOGEX_TITLE _("Message")
#define SYMBOL_WXMESSAGEDIALOGEX_IDNAME ID_MESSAGEDIALOGEX
#define SYMBOL_WXMESSAGEDIALOGEX_SIZE wxSize(400, 300)
#define SYMBOL_WXMESSAGEDIALOGEX_POSITION wxDefaultPosition
////@end control identifiers

#define wxYES_TO_ALL        0x00100000
#define wxNO_TO_ALL         0x00200000
#define wxDISPLAY_NEXT_TIME 0x00400000

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

/*!
 * wxMessageDialogEx class declaration
 */

class wxMessageDialogEx: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxMessageDialogEx )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxMessageDialogEx( );
    wxMessageDialogEx( wxWindow* parent, const wxString& message, const wxString& caption = _("Message"), int style = wxOK, const wxPoint& pos = wxDefaultPosition );

    /// Creation
    bool Create( wxWindow* parent, const wxString& message, const wxString& caption = _("Message"), int style = wxOK, const wxPoint& pos = wxDefaultPosition );

    /// Creates the controls and sizers
    void CreateControls();

    /// Initialisation
    void Init();

    /// Set the label for the Yes button
    void SetYesLabel(const wxString& text) { m_yesLabel = text; }
    const wxString& GetYesLabel() const { return m_yesLabel; }

    /// Set the label for the No button
    void SetNoLabel(const wxString& text) { m_noLabel = text; }
    const wxString& GetNoLabel() const { return m_noLabel; }

    /// Set the label for the OK button
    void SetOKLabel(const wxString& text) { m_okLabel = text; }
    const wxString& GetOKLabel() const { return m_okLabel; }

    /// Set the label for the Cancel button
    void SetCancelLabel(const wxString& text) { m_cancelLabel = text; }
    const wxString& GetCancelLabel() const { return m_cancelLabel; }

    /// Set the label for the Yes to All button
    void SetYesToAllLabel(const wxString& text) { m_yesToAllLabel = text; }
    const wxString& GetYesToAllLabel() const { return m_yesToAllLabel; }

    /// Set the label for the No to All button
    void SetNoToAllLabel(const wxString& text) { m_noToAllLabel = text; }
    const wxString& GetNoToAllLabel() const { return m_noToAllLabel; }

    /// Set the label for the More button
    void SetMoreLabel(const wxString& text) { m_moreLabel = text; }
    const wxString& GetMoreLabel() const { return m_moreLabel; }

    /// Set the label for the Help button
    void SetHelpLabel(const wxString& text) { m_helpLabel = text; }
    const wxString& GetHelpLabel() const { return m_helpLabel; }

    /// Set the label for Apply to all
    void GetApplyToAllLabel(const wxString& label) { m_applyToAllLabel = label; }
    const wxString& GetApplyToAllLabel() const { return m_applyToAllLabel; }

    /// Set/get the default button
    int GetDefaultButton() const { return m_defaultButton; }
    void SetDefaultButton(int def) { m_defaultButton = def; DoSetDefaultButton(def); }

    /// Set the default button
    void DoSetDefaultButton(int def);

    /// Data transfer: use to set a default button in the absence of an explicit default
    virtual bool TransferDataToWindow();

    int GetTextWrapWidth() const { return m_textWrapWidth; }
    void SetTextWrapWidth(int w) { m_textWrapWidth = w; }

    bool GetApplyToAll() const { return m_applyToAll; }
    void SetApplyToAll(bool b) { m_applyToAll = b; }

    bool GetShowApplyToAll() const { return m_showApplyToAll; }
    void SetShowApplyToAll(bool b) { m_showApplyToAll = b; }

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    static wxUICustomization* GetUICustomization() { return sm_uiCustomization; }
    static void SetUICustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    /// Not static since we are using the message box for multiple purposes.
    long GetHelpId() { return m_helpId; }
    void SetHelpId(long id) { m_helpId = id; }

    wxEnhancedHtmlWindow* GetHtmlWindow() const { return m_htmlWindow; }
    void SetShowHtmlWindow(bool b) { m_showHtmlWindow = b; }
    bool GetShowHtmlWindow() const { return m_showHtmlWindow; }

    void SetHtmlPage(const wxString& text);

    const wxSize& GetHtmlWindowSize() const { return m_htmlWindowSize; }
    void SetHtmlWindowSize(const wxSize& sz) { m_htmlWindowSize = sz; }

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_MORE
    void OnMoreClick( wxCommandEvent& event );

////@begin wxMessageDialogEx event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_YES
    void OnYesClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_YESTOALL
    void OnYestoallClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_NO
    void OnNoClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_NOTOALL
    void OnNotoallClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_CANCEL
    void OnCancelClick( wxCommandEvent& event );

////@end wxMessageDialogEx event handler declarations

////@begin wxMessageDialogEx member function declarations
    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxMessageDialogEx member function declarations

    wxString GetMessage() const { return m_message ; }
    void SetMessage(wxString value) { m_message = value ; }

    int GetMessageDialogStyle() const { return m_messageDialogStyle ; }
    void SetMessageDialogStyle(int value) { m_messageDialogStyle = value ; }

    bool GetDisplayNextTime() const { return m_displayNextTime ; }
    void SetDisplayNextTime(bool value) { m_displayNextTime = value ; }

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxMessageDialogEx member variables
    wxStaticBitmap* m_staticBitmap;
    wxString m_message;
    int m_messageDialogStyle;
    bool m_displayNextTime;
    /// Control identifiers
    enum {
        ID_MESSAGEDIALOGEX = 24900,
        ID_MESSAGEDIALOGEX_DISPLAY_NEXT_TIME = 24901
    };
////@end wxMessageDialogEx member variables
    
    wxStaticText*   m_messageCtrl;
    
    wxCheckBox*     m_applyToAllCtrl;
    bool            m_applyToAll;
    bool            m_showApplyToAll;

    wxEnhancedHtmlWindow* m_htmlWindow;
    bool            m_showHtmlWindow;
    wxSize          m_htmlWindowSize;

    wxString        m_yesLabel;
    wxString        m_noLabel;
    wxString        m_okLabel;
    wxString        m_cancelLabel;
    wxString        m_yesToAllLabel;
    wxString        m_noToAllLabel;
    wxString        m_helpLabel;
    wxString        m_moreLabel;
    wxString        m_applyToAllLabel;
    int             m_defaultButton;
    int             m_textWrapWidth;
    long            m_helpId;

    static wxUICustomization* sm_uiCustomization;
};

// Convenience dialog
int wxMessageBoxEx(const wxString& msg, const wxString& caption = _("Message"), int style = wxOK, wxWindow* parent = NULL);

#endif
    // _MESSAGEBOXEX_H_
