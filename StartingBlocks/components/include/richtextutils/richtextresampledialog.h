/////////////////////////////////////////////////////////////////////////////
// Name:        richtextresampledialog.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     22/03/2013 10:11:35
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTRESAMPLEDIALOG_H_
#define _RICHTEXTRESAMPLEDIALOG_H_


/*!
 * Includes
 */

////@begin includes
#include "wx/spinctrl.h"
#include "wx/valgen.h"
#include "wx/statline.h"
////@end includes

#include "uiutils/scrollingdialog.h"

// We will deal with multiple image types
// Actually no, we'll deal with it from calling code.
class wxRichTextImageBlock;
class wxImageBlock;
class wxImage;

class wxRichTextResampleDialogInfo: public wxObject
{
public:
    wxRichTextResampleDialogInfo() { Init(); }
    wxRichTextResampleDialogInfo(const wxRichTextResampleDialogInfo& info) { Init(); Copy(info); }

    void Copy(const wxRichTextResampleDialogInfo& info);
    void Init();
    
    void operator=(const wxRichTextResampleDialogInfo& info) { Copy(info); }
    bool operator==(const wxRichTextResampleDialogInfo& info) const
    {
        return (m_width == info.m_width && m_height == info.m_height && m_imageType == info.m_imageType && m_quality == info.m_quality);
    }
    
    int                     m_width;
    int                     m_height;
    int                     m_imageType;
    int                     m_quality;
#if 0    
    wxImage*                m_image;
    wxRichTextImageBlock*   m_richTextImageBlock;
    wxImageBlock*           m_imageBlock;
#endif
};

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxSpinCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_TITLE _("Resample Image")
#define SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_IDNAME ID_RICHTEXTRESAMPLEIMAGEDIALOG
#define SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextResampleImageDialog class declaration
 */

class wxRichTextResampleImageDialog: public wxScrollingDialog
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextResampleImageDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wxRichTextResampleImageDialog();
    wxRichTextResampleImageDialog( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_IDNAME, const wxString& caption = SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_TITLE, const wxPoint& pos = SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_SIZE, long style = SYMBOL_WXRICHTEXTRESAMPLEIMAGEDIALOG_STYLE );

    /// Destructor
    ~wxRichTextResampleImageDialog();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    wxRichTextResampleDialogInfo& GetInfo() { return m_info; }
    const wxRichTextResampleDialogInfo& GetInfo() const { return m_info; }
    void SetInfo(const wxRichTextResampleDialogInfo& info) { m_info = info; }
    
    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();
    
    int GetWidthForChangedHeight(int height);
    int GetHeightForChangedWidth(int width);

////@begin wxRichTextResampleImageDialog event handler declarations

    /// wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_RICHTEXTRESAMPLEIMAGEDIALOG_WIDTH
    void OnRichtextresampleimagedialogWidthUpdated( wxSpinEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTRESAMPLEIMAGEDIALOG_WIDTH
    void OnRichtextresampleimagedialogWidthTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_RICHTEXTRESAMPLEIMAGEDIALOG_HEIGHT
    void OnRichtextresampleimagedialogHeightUpdated( wxSpinEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTRESAMPLEIMAGEDIALOG_HEIGHT
    void OnRichtextresampleimagedialogHeightTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for wxID_OK
    void OnOkUpdate( wxUpdateUIEvent& event );

////@end wxRichTextResampleImageDialog event handler declarations

////@begin wxRichTextResampleImageDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextResampleImageDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextResampleImageDialog member variables
    wxSpinCtrl* m_imageWidth;
    wxSpinCtrl* m_imageHeight;
    wxChoice* m_formatCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTRESAMPLEIMAGEDIALOG = 10077,
        ID_RICHTEXTRESAMPLEIMAGEDIALOG_WIDTH = 10078,
        ID_RICHTEXTRESAMPLEIMAGEDIALOG_HEIGHT = 10079,
        ID_RICHTEXTRESAMPLEIMAGEDIALOG_FORMAT = 10080,
        ID_RICHTEXTRESAMPLEIMAGEDIALOG_QUALITY = 10081
    };
////@end wxRichTextResampleImageDialog member variables

    wxRichTextResampleDialogInfo    m_info;
    wxArrayInt                      m_imageFormatTypes;
    wxArrayString                   m_imageFormatNames;
    bool                            m_ignoreUpdates;
};

#endif
    // _RICHTEXTRESAMPLEDIALOG_H_
