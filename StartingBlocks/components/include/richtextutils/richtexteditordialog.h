/////////////////////////////////////////////////////////////////////////////
// Name:        richtexteditordialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     13/09/2010 15:02:20
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTEDITORDIALOG_H_
#define _RICHTEXTEDITORDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "richtextutils/richtextmiscobjects.h"
#include "richtextutils/richtextcontainer.h"

class wxImageCache;
class wxRichTextEditorDialog;

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxStdDialogButtonSizer;
////@end forward declarations

class wxStdDialogButtonSizerEx;
#define wxStdDialogButtonSizer wxStdDialogButtonSizerEx

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTEDITORDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTEDITORDIALOG_TITLE _("Text Editor")
#define SYMBOL_WXRICHTEXTEDITORDIALOG_IDNAME ID_RICHTEXTEDITORDIALOG
#define SYMBOL_WXRICHTEXTEDITORDIALOG_SIZE wxDefaultSize
#define SYMBOL_WXRICHTEXTEDITORDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
    @class wxRichTextEditorDialogCustomisation

    A class for adding customisation such as creating a rich text container.
    Implement Clone() so we can pass copies of it without worrying about
    ownership (i.e. always delete the object)
  */

class wxRichTextEditorDialogCustomisation
{
public:
    wxRichTextEditorDialogCustomisation() {}
    virtual ~wxRichTextEditorDialogCustomisation() {}

    /// Clone
    virtual wxRichTextEditorDialogCustomisation* Clone() const = 0;

    /// Get style sheets - local to the wxRTC, and a project-baed editable one
    virtual wxRichTextStyleSheet* GetLocalStyleSheet() const { return NULL; }
    virtual wxRichTextStyleSheet* GetEditableStyleSheet() const { return NULL; }

    /// Create a suitable container window
    virtual wxRichTextEditorContainerWindow* CreateContainerWindow(wxRichTextEditorDialog* dialog, wxWindow* parent) = 0;
    
    /// Create a suitable rich text control
    virtual wxRichTextCtrlEx* CreateRichTextCtrl(wxRichTextEditorDialog* dialog, wxWindow* parent) = 0;
};

/*!
 * wxRichTextEditorDialog class declaration
 */

class wxRichTextEditorDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextEditorDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextEditorDialog();
    wxRichTextEditorDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTEDITORDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTEDITORDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTEDITORDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTEDITORDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTEDITORDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTEDITORDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTEDITORDIALOG_STYLE );

    /// Destructor
    ~wxRichTextEditorDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    virtual void CreateControls();

    virtual bool TransferDataToWindow();

    /// Create a suitable container window
    virtual wxRichTextEditorContainerWindow* CreateContainerWindow(wxWindow* parent);
    
    /// Create a suitable rich text control
    wxRichTextCtrlEx* CreateRichTextCtrl(wxWindow* parent);

    wxImageCache* GetImageCache() const { return m_imageCache; }
    void SetImageCache(wxImageCache* cache) { m_imageCache = cache; }

    wxRichTextEditorDialogCustomisation* GetDialogCustomisation() const { return m_dialogCustomisation; }
    void SetDialogCustomisation(wxRichTextEditorDialogCustomisation* c);

#if 0
    // Optional style sheet to use for standalone editing
    const wxRichTextStyleSheet& GetStyleSheet() const { return m_styleSheet; }
    wxRichTextStyleSheet& GetStyleSheet() { return m_styleSheet; }
    void SetStyleSheet(const wxRichTextStyleSheet& sheet) { m_styleSheet = sheet; }
#endif

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    static long GetHelpId() { return sm_helpId; }
    static void SetHelpId(long id) { sm_helpId = id; }

    /// Set/get toolbar customisation info
    void SetToolBarInfo(wxToolBarCustomisationInfo* info) { m_toolBarInfo = info; }
    wxToolBarCustomisationInfo* GetToolBarInfo() const { return m_toolBarInfo; }

    /// Get the rich text control associated with the container
    wxRichTextCtrlEx* GetRichTextCtrl() const { return GetRichTextContainer()->GetRichTextCtrl(); }

    /// Get the rich text from the control.
    bool GetRichText(wxRichTextBuffer& buffer);
    
    /// Copy the rich text buffer to the control
    bool SetRichText(const wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet);

    /// Get the rich text container
    wxRichTextEditorContainerWindow* GetRichTextContainer() const { return m_containerCtrl; }

    /// Set/get a primary container window that knows how to create
    /// a secondary container for this dialog.
    wxRichTextEditorContainerWindow* GetPrimaryContainer() const { return m_primaryContainerWindow; }
    void SetPrimaryContainer(wxRichTextEditorContainerWindow* container) { m_primaryContainerWindow = container; }

    /// Set/get message
    const wxString& GetMessage() const { return m_msg; }
    void SetMessage(const wxString& msg) { m_msg = msg; }

    static wxRect GetSessionRect() { return sm_rect; }
    static void SetSessionRect(const wxRect& rect) { sm_rect = rect; }

////@begin wxRichTextEditorDialog event handler declarations

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_HELP
    void OnHelpUpdate( wxUpdateUIEvent& event );

////@end wxRichTextEditorDialog event handler declarations

////@begin wxRichTextEditorDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextEditorDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextEditorDialog member variables
    wxBoxSizer* m_customControlsSizer;
    wxStaticText* m_msgCtrl;
    wxBoxSizer* m_containerSizer;
    wxBoxSizer* m_buttonSizerParent;
    wxStdDialogButtonSizer* m_dialogButtonSizer;
    /// Control identifiers
    enum {
        ID_RICHTEXTEDITORDIALOG = 10013
    };
////@end wxRichTextEditorDialog member variables

    static wxUICustomization*   sm_uiCustomization;
    static long                 sm_helpId;

    wxRichTextEditorContainerWindow*    m_containerCtrl;
    wxImageCache*                       m_imageCache;
    wxToolBarCustomisationInfo*         m_toolBarInfo;
    wxString                            m_defaultParagraphStyle;
    wxRichTextEditorContainerWindow*    m_primaryContainerWindow;
    wxString                            m_msg;
    wxRichTextEditorDialogCustomisation* m_dialogCustomisation;
    //wxRichTextStyleSheet              m_styleSheet; // optional style sheet to use for standalone editing
    static wxRect                       sm_rect;
};

#undef wxStdDialogButtonSizer

#endif
    // _RICHTEXTEDITORDIALOG_H_
