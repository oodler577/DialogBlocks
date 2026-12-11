/////////////////////////////////////////////////////////////////////////////
// Name:        richtexttagpropertiespage.h
// Purpose:     For editing the main properties of a tag object.
// Author:      Julian Smart
// Modified by: 
// Created:     09/11/2013 19:30:12
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTTAGPROPERTIESPAGE_H_
#define _RICHTEXTTAGPROPERTIESPAGE_H_

#include "richtextutils/richtexthtml_properties.h"
#include "uiutils/uicustomization.h"
#include "wx/richtext/richtextdialogpage.h"

/*!
 * Includes
 */

////@begin includes
#include "wx/statline.h"
#include "wx/valgen.h"
#include "wx/richtext/richtextctrl.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxBoxSizer;
class wxFlexGridSizer;
class wxRichTextCtrl;
////@end forward declarations

/*!
 * Control identifiers
 */

////@begin control identifiers
#define SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_STYLE wxRESIZE_BORDER|wxTAB_TRAVERSAL
#define SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_TITLE wxEmptyString
#define SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_IDNAME ID_RICHTEXTTAGPROPERTIESPAGE
#define SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_SIZE wxSize(267, 185)
#define SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * wxRichTextTagPropertiesPage class declaration
 */

class wxRichTextTagPropertiesPage: public wxRichTextDialogPage
{    
    DECLARE_DYNAMIC_CLASS( wxRichTextTagPropertiesPage )
    DECLARE_EVENT_TABLE()

public:

    enum { UI_ShowTagName =                 0x0001,
           UI_ShowDescriptionEditable =     0x0002,
           UI_ShowDescriptionReadOnly =     0x0004,
           UI_ShowStyle =                   0x0008,
           UI_ShowAttributes =              0x0010,
           UI_ShowDisplayMode =             0x0020,
           UI_ShowDeleteTag =               0x0040
          };

    DECLARE_HELP_PROVISION()

    /// Constructors
    wxRichTextTagPropertiesPage();
    wxRichTextTagPropertiesPage( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_SIZE, long style = SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_STYLE );

    /// Creation
    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_IDNAME, const wxPoint& pos = SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_POSITION, const wxSize& size = SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_SIZE, long style = SYMBOL_WXRICHTEXTTAGPROPERTIESPAGE_STYLE );

    /// Destructor
    ~wxRichTextTagPropertiesPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();
    
    /// Updates the attribute preview
    void UpdatePreview();

    /// We use this convenient object as the data to be edited.
    wxRichTextEditorObjectRegistryItem& GetData() { return m_data; }
    const wxRichTextEditorObjectRegistryItem& GetData() const { return m_data; }
    void SetData(const wxRichTextEditorObjectRegistryItem& data) { m_data = data; }

    virtual bool TransferDataToWindow();
    virtual bool TransferDataFromWindow();
    
    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool b) { m_readOnly = b; }

    /// Set this to determine UI options.
    void SetUIOptions(int options);
    int GetUIOptions() const { return m_uiOptions; }

    /// Set the style sheet for the style control
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { m_styleSheet = sheet; }
    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }

////@begin wxRichTextTagPropertiesPage event handler declarations

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTAGPROPERTIES_DESCRIPTION
    void OnRichtextTagPropertiesUpdateDescription( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTAGPROPERTIES_STYLE
    void OnRichtexttagpropertiesStyleUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTAGPROPERTIES_DISPLAY_MODE
    void OnRichtexttagpropertiesDisplayModeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTAGPROPERTIES_SET_ATTRIBUTES
    void OnRichtexttagpropertiesSetAttributesClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTAGPROPERTIES_SET_ATTRIBUTES
    void OnRichtexttagpropertiesSetAttributesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTAGPROPERTIES_CLEAR_ATTRIBUTES
    void OnRichtexttagpropertiesClearAttributesClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTAGPROPERTIES_CLEAR_ATTRIBUTES
    void OnRichtexttagpropertiesClearAttributesUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTTAGPROPERTIES_DELETE_TAG
    void OnRichtexttagpropertiesDeleteTagClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_RICHTEXTTAGPROPERTIES_DELETE_TAG
    void OnRichtexttagpropertiesDeleteTagUpdate( wxUpdateUIEvent& event );

////@end wxRichTextTagPropertiesPage event handler declarations

////@begin wxRichTextTagPropertiesPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wxRichTextTagPropertiesPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wxRichTextTagPropertiesPage member variables
    wxBoxSizer* m_staticTOCHeader;
    wxFlexGridSizer* m_flexGridSizer;
    wxTextCtrl* m_objectNameCtrl;
    wxStaticText* m_htmlTagNameLabel;
    wxTextCtrl* m_htmlTagNameCtrl;
    wxStaticText* m_descriptionLabel;
    wxTextCtrl* m_descriptionCtrl;
    wxStaticText* m_styleLabel;
    wxComboBox* m_styleCtrl;
    wxStaticText* m_displayModeLabel;
    wxChoice* m_displayModeCtrl;
    wxStaticText* m_appearanceLabel;
    wxBoxSizer* m_appearanceSizer;
    wxButton* m_setAttributesCtrl;
    wxButton* m_clearAttributesCtrl;
    wxRichTextCtrl* m_attributesPreviewCtrl;
    wxButton* m_deleteTag;
    /// Control identifiers
    enum {
        ID_RICHTEXTTAGPROPERTIESPAGE = 10800,
        ID_RICHTEXTTAGPROPERTIES_OBJECT_NAME = 10046,
        ID_RICHTEXTTAGPROPERTIES_TAG_NAME = 10046,
        ID_RICHTEXTTAGPROPERTIES_DESCRIPTION = 10801,
        ID_RICHTEXTTAGPROPERTIES_STYLE = 10802,
        ID_RICHTEXTTAGPROPERTIES_DISPLAY_MODE = 10806,
        ID_RICHTEXTTAGPROPERTIES_SET_ATTRIBUTES = 10803,
        ID_RICHTEXTTAGPROPERTIES_CLEAR_ATTRIBUTES = 10805,
        ID_RICHTEXTTAGPROPERTIES_ATTRIBUTES_PREVIEW = 10804,
        ID_RICHTEXTTAGPROPERTIES_DELETE_TAG = 10807
    };
////@end wxRichTextTagPropertiesPage member variables

    bool                                m_readOnly;
    wxRichTextEditorObjectRegistryItem  m_data;
    int                                 m_uiOptions;
    wxRichTextStyleSheet*               m_styleSheet;
};

#endif
    // _RICHTEXTTAGPROPERTIESPAGE_H_
