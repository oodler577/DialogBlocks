/////////////////////////////////////////////////////////////////////////////
// Name:        richtextobjpropertiespage.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     04/11/2013 10:16:32
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTOBJPROPERTIESPAGE_H_
#define _RICHTEXTOBJPROPERTIESPAGE_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
#include "wx/srchctrl.h"
////@end includes

#include "uiutils/uicustomization.h"
#include "wx/richtext/richtextbuffer.h"
#include "wx/richtext/richtextdialogpage.h"
#include "richtextutils/richtexthtml_properties.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxPropertyEditorCtrl;
class wxFixedSearchCtrl;
////@end forward declarations

class wxPropertyGridEvent;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_STYLE wxRESIZE_BORDER|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_TITLE wxEmptyString
#define SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_IDNAME ID_RICHTEXTOBJECTPROPERTIESPAGE
#define SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_POSITION wxDefaultPosition
////@end control identifiers

// Properties obj
class wxRichTextObjectPropertiesData
{
public:
    wxRichTextObjectPropertiesData()
    {
        Init();
    }
    wxRichTextObjectPropertiesData(wxRichTextObject* obj)
    {
        CopyFromObject(obj);
    }
    wxRichTextObjectPropertiesData(const wxRichTextObjectPropertiesData& data)
    {
        Copy(data);
    }

    void operator=(const wxRichTextObjectPropertiesData& data) { Copy(data); }
    bool operator==(const wxRichTextObjectPropertiesData& data) const;

    void Init() {}
    void Copy(const wxRichTextObjectPropertiesData& data)
    {
        m_htmlPropertyData.GetProperties() = data.m_htmlPropertyData.GetProperties();
        m_propertyGroups = data.m_propertyGroups;
#if 0
        m_id = data.m_id;
        m_class = data.m_class;
        m_epubType = data.m_epubType;
#endif
    }
    
    void CopyToObject(wxRichTextObject* obj);
    void CopyFromObject(wxRichTextObject* obj);

    void CopyToProperties(wxRichTextProperties& properties);
    void CopyFromProperties(const wxRichTextProperties& properties, int kind =
                    wxRichTextHTMLPropertyDescription::Kind_CSSProperty|
                    wxRichTextHTMLPropertyDescription::Kind_CSSCustomProperties|
                    wxRichTextHTMLPropertyDescription::Kind_XMLAttribute|
                    wxRichTextHTMLPropertyDescription::Kind_Other);
    
    wxRichTextHTMLPropertyData& GetHtmlPropertyData() { return m_htmlPropertyData; }
    const wxRichTextHTMLPropertyData& GetHtmlPropertyData() const { return m_htmlPropertyData; }

    // The relevant groups of attributes and properties
    const wxArrayString& GetPropertyGroups() const { return m_propertyGroups; }
    void SetPropertyGroups(const wxArrayString& groups) { m_propertyGroups = groups; }

    void Clear() { m_htmlPropertyData.GetProperties().Clear(); }

    // Let's implement the advanced properties with the HTML property data
    // class, containing property values.
    wxRichTextHTMLPropertyData m_htmlPropertyData;

    // The relevant groups of attributes and properties
    wxArrayString m_propertyGroups;

#if 0
    wxString    m_id;
    wxString    m_class;
    wxString    m_epubType;
#endif
};

/*!
 * wxRichTextObjectPropertiesPage class declaration
 */

class wxRichTextObjectPropertiesPage: public wxRichTextDialogPage
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextObjectPropertiesPage )
    DECLARE_EVENT_TABLE()

public:
    DECLARE_HELP_PROVISION()

    /// Constructors
    wxRichTextObjectPropertiesPage();
    wxRichTextObjectPropertiesPage( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_SIZE, long style = SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_SIZE, long style = SYMBOL_WXRICHTEXTOBJECTPROPERTIESPAGE_STYLE );

    /// Destructor
    ~wxRichTextObjectPropertiesPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Show a bold static text and a line if true, a simple non-bold static text if not.
    static void ShowBoldHeaders(bool bold) { sm_boldHeaders = bold; }
    static bool GetShowBoldHeaders() { return sm_boldHeaders; }

    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }

    wxRichTextObject* GetObject();
    
    wxRichTextObjectPropertiesData& GetData() { return m_data; }
    const wxRichTextObjectPropertiesData& GetData() const { return m_data; }
    void SetData(wxRichTextObjectPropertiesData& data) { m_data = data; }

    /// The object's original propertes, not just the ones being edited.
    wxRichTextProperties& GetProperties() { return m_properties; }
    const wxRichTextProperties& GetProperties() const { return m_properties; }
    void SetProperties(const wxRichTextProperties& properties) { m_properties = properties; }

    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

    void OnSelectProperty(wxPropertyGridEvent& event);
    void OnPropertyChanged(wxPropertyEditorCtrlEvent& event);
    void OnFind(wxCommandEvent& event);

    /// Do search
    void DoSearch();

    /// Select the given property
    void SelectProperty(const wxString& propertyName, bool setFocus = false);

////@begin wxRichTextObjectPropertiesPage event handler declarations

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCHCTRL
    void OnRichtextobjectpropertiesSearchctrlTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_ENTER event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCHCTRL
    void OnRichtextobjectpropertiesSearchctrlEnter( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCH_PREVIOUS
    void OnRichtextobjectpropertiesSearchPreviousClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCH_PREVIOUS
    void OnRichtextobjectpropertiesSearchPreviousUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCH_NEXT
    void OnRichtextobjectpropertiesSearchNextClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTOBJECTPROPERTIES_SEARCH_NEXT
    void OnRichtextobjectpropertiesSearchNextUpdate( wxUpdateUIEvent& event );

////@end wxRichTextObjectPropertiesPage event handler declarations

////@begin wxRichTextObjectPropertiesPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextObjectPropertiesPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextObjectPropertiesPage member variables
    wxBoxSizer* m_innerSizer;
    wxBoxSizer* m_simplePropertiesLabelSizer;
    wxBoxSizer* m_boldPropertiesLabelSizer;
    wxPropertyEditorCtrl* m_propertyEditorCtrl;
    wxTextCtrl* m_propertyDescriptionCtrl;
    wxFixedSearchCtrl* m_searchCtrl;
    wxBitmapButton* m_searchPrevious;
    wxBitmapButton* m_searchNext;
    /// Control identifiers
    enum {
        ID_RICHTEXTOBJECTPROPERTIESPAGE = 10900,
        ID_RICHTEXTOBJECTPROPERTIES_PROPERTY_GRID = 10901,
        ID_RICHTEXTOBJECTPROPERTIES_PROPERTY_DESCRIPTION = 10902,
        ID_RICHTEXTOBJECTPROPERTIES_SEARCHCTRL = 10903,
        ID_RICHTEXTOBJECTPROPERTIES_SEARCH_PREVIOUS = 10904,
        ID_RICHTEXTOBJECTPROPERTIES_SEARCH_NEXT = 10905
    };
////@end wxRichTextObjectPropertiesPage member variables

    wxRichTextObjectPropertiesData  m_data;
    // The original properties, not just the ones being edited.
    wxRichTextProperties            m_properties;
    static bool                     sm_boldHeaders;
    bool                            m_readOnly;

    int                             m_currentSearchIndex;
    static wxString                 sm_searchString;
    wxArrayString                   m_searchResults;
};

#endif
    // _RICHTEXTOBJPROPERTIESPAGE_H_
