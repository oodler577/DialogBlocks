/////////////////////////////////////////////////////////////////////////////
// Name:        richtextboxpage.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     19/10/2013 18:11:30
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTBOXPAGE_H_
#define _RICHTEXTBOXPAGE_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
#include "wx/valgen.h"
////@end includes

#include "richtextutils/richtextimageobject.h"
#include "uiutils/uicustomization.h"
#include "wx/dynarray.h"
#include "wx/richtext/richtextdialogpage.h"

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
#define SYMBOL_WXRICHTEXTBOXPAGE_STYLE wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTBOXPAGE_TITLE wxEmptyString
#define SYMBOL_WXRICHTEXTBOXPAGE_IDNAME ID_RICHTEXTBOXPAGE
#define SYMBOL_WXRICHTEXTBOXPAGE_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTBOXPAGE_POSITION wxDefaultPosition
////@end control identifiers

// Not used, for now
#if 0
class wxRichTextBoxInfo
{
public:
    wxRichTextBoxInfo() { Init(); }
    wxRichTextBoxInfo(const wxRichTextBoxInfo& info) { Copy(info); }
    
    void Init() {}
    void Copy(const wxRichTextBoxInfo& info) { m_id = info.m_id; m_class = info.m_class; }
    void operator=(const wxRichTextBoxInfo& info) { Copy(info); }
    bool operator==(const wxRichTextBoxInfo& info) const { return (m_id == info.m_id && m_class == info.m_class); }

    void InfoToProperties(wxRichTextProperties& properties) const;
    void PropertiesToInfo(const wxRichTextProperties& properties);
    
    wxString    m_id;
    wxString    m_class;
};
#endif

/*!
 * wxRichTextBoxPage class declaration
 */

class wxRichTextBoxPage: public wxRichTextDialogPage
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextBoxPage )
    DECLARE_EVENT_TABLE()

public:
    DECLARE_HELP_PROVISION()

    /// Constructors
    wxRichTextBoxPage();
    wxRichTextBoxPage( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBOXPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTBOXPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBOXPAGE_SIZE, long style = SYMBOL_WXRICHTEXTBOXPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTBOXPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTBOXPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTBOXPAGE_SIZE, long style = SYMBOL_WXRICHTEXTBOXPAGE_STYLE );

    /// Destructor
    ~wxRichTextBoxPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

#if 0
    void SetInfo(const wxRichTextBoxInfo& info) { m_info = info; }
    const wxRichTextBoxInfo& GetInfo() const { return m_info; }
#endif

    void SetRichTextCtrl(wxRichTextCtrl* ctrl) { m_richTextCtrl = ctrl; }
    wxRichTextCtrl* GetRichTextCtrl() const { return m_richTextCtrl; }
    
    // Set 'aside' option
    void SetAside(bool isAside) { m_isAside = isAside; }
    bool GetAside() const { return m_isAside; }

    /// Populate box style control
    void PopulateBoxStyles(wxRichTextStyleSheet* sheet, const wxString& existingBoxStyleName);

////@begin wxRichTextBoxPage event handler declarations

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTBOXPROPERTIES_BOX_STYLE
    void OnRichtextboxpropertiesBoxStyleSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTBOXPROPERTIES_BOX_STYLE
    void OnRichtextboxpropertiesBoxStyleUpdate( wxUpdateUIEvent& event );

////@end wxRichTextBoxPage event handler declarations

////@begin wxRichTextBoxPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextBoxPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextBoxPage member variables
    wxBoxSizer* m_staticTOCHeader;
    wxFlexGridSizer* m_flexGridSizer;
    wxStaticText* m_boxStyleLabel;
    wxComboBox* m_boxStyleCtrl;
    /// Control identifiers
    enum {
        ID_RICHTEXTBOXPAGE = 10800,
        ID_RICHTEXTBOXPROPERTIES_BOX_STYLE = 10811,
        ID_RICHTEXTBOXPROPERTIES_BOX_ASIDE = 10812
    };
////@end wxRichTextBoxPage member variables

    bool                m_ignoreEvents;
    wxRichTextCtrl*     m_richTextCtrl;
    bool                m_isAside;
    //wxRichTextBoxInfo   m_info;
};

#endif
    // _RICHTEXTBOXPAGE_H_
