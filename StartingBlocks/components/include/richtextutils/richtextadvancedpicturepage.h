/////////////////////////////////////////////////////////////////////////////
// Name:        richtextadvancedpicturepage.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     09/11/2013 19:30:12
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTADVANCEDPICTUREPAGE_H_
#define _RICHTEXTADVANCEDPICTUREPAGE_H_

#include "richtextutils/richtextimageobject.h"
#include "uiutils/uicustomization.h"
#include "wx/richtext/richtextdialogpage.h"

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxFlexGridSizer;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_STYLE wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_TITLE wxEmptyString
#define SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_IDNAME ID_RICHTEXTADVANCEDPICTUREPAGE
#define SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextAdvancedPicturePage class declaration
 */

class wxRichTextAdvancedPicturePage: public wxRichTextDialogPage
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextAdvancedPicturePage )
    DECLARE_EVENT_TABLE()

public:
    DECLARE_HELP_PROVISION()

    /// Constructors
    wxRichTextAdvancedPicturePage();
    wxRichTextAdvancedPicturePage( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_SIZE, long style = SYMBOL_WXRICHTEXTADVANCEDPICTUREPAGE_STYLE );

    /// Destructor
    ~wxRichTextAdvancedPicturePage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Info is stored elsewhere (in fact in wxRichTextPicturePage)
    wxRichTextImageInfo* GetInfo() const { return m_info; }
    void SetInfo(wxRichTextImageInfo* info) { m_info = info; }

    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();
    
    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool b) { m_readOnly = b; }

////@begin wxRichTextAdvancedPicturePage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTIMAGEPROPERTIES_ID
    void OnRichtextimagepropertiesEnableIfEditable( wxUpdateUIEvent& event );

////@end wxRichTextAdvancedPicturePage event handler declarations

////@begin wxRichTextAdvancedPicturePage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextAdvancedPicturePage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextAdvancedPicturePage member variables
    wxBoxSizer* m_staticTOCHeader;
    wxFlexGridSizer* m_flexGridSizer;
    wxTextCtrl* m_idCtrl;
    wxTextCtrl* m_classCtrl;
    wxTextCtrl* m_altTextCtrl;
    wxTextCtrl* m_svgCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTADVANCEDPICTUREPAGE = 10800,
        ID_RICHTEXTIMAGEPROPERTIES_ID = 10046,
        ID_RICHTEXTIMAGEPROPERTIES_CLASS = 10809,
        ID_RICHTEXTPICTUREPROPERTIES_ALTTEXT = 10801,
        ID_RICHTEXTIMAGEPROPERTIES_SVG = 10045
    };
////@end wxRichTextAdvancedPicturePage member variables

    wxRichTextImageInfo*    m_info;
    bool                    m_readOnly;
};

#endif
    // _RICHTEXTADVANCEDPICTUREPAGE_H_
