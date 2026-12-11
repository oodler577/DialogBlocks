/////////////////////////////////////////////////////////////////////////////
// Name:        wbcustomcontroldlg.h
// Purpose:     
// Author:      
// Modified by: 
// Created:     10/28/04 12:57:11
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBCUSTOMCONTROLDLG_H_
#define _WBCUSTOMCONTROLDLG_H_

/*!
 * Includes
 */

////@begin includes
#include "wx/notebook.h"
#include "wx/valgen.h"
#include "wx/spinctrl.h"
////@end includes

/*!
 * Forward declarations
 */

////@begin forward declarations
////@end forward declarations

class wxColourSwatchEvent;
class wbCustomCtrl;
class wbCustomControlDefinitions;
class wbCustomControlDefinition;

/*!
 * Control identifiers
 */

#if 0 // For recognition by xgettext
_("Custom Control Definition")
#endif

////@begin control identifiers
#define ID_CUSTOM_CONTROL_DIALOG 4628
#define ID_CUSTOM_CONTROL_NOTEBOOK 4619
#define ID_CUSTOM_CONTROL_BASICS_PANEL 4620
#define ID_CUSTOM_CONTROL_NAME 4600
#define ID_CUSTOM_CONTROL_USE_ACTUAL_BASE_CONTROL 4673
#define ID_CUSTOM_CONTROL_BASE_CLASS 4601
#define ID_CUSTOM_CONTROL_IS_CONTAINER 4624
#define ID_CUSTOM_CONTROL_SHOW_BASE_PROPERTIES 4602
#define ID_CUSTOM_CONTROL_GENERATE_ATTACHUNKNOWN 4670
#define ID_CUSTOM_CONTROL_USE_SUBCLASS 4674
#define ID_CUSTOM_CONTROL_DESCRIPTION 4613
#define ID_CUSTOM_CONTROL_ARGUMENTS 4604
#define ID_CUSTOM_CONTROL_CTOR_ARGUMENTS 4603
#define ID_CUSTOM_CONTROL_INCLUDE_FILE 4625
#define ID_CUSTOM_CONTROL_APPEARANCE_PANEL 4606
#define ID_CUSTOM_CONTROL_IMAGE 4614
#define ID_CUSTOM_CONTROL_IMAGE_FILENAME 4615
#define ID_CUSTOM_CONTROL_IMAGE_BROWSE 4616
#define ID_CUSTOM_CONTROL_DEFAULT_WIDTH 4611
#define ID_CUSTOM_CONTROL_DEFAULT_HEIGHT 4612
#define ID_CUSTOM_CONTROL_BORDER_STYLE 4623
#define ID_CUSTOM_CONTROL_COLOUR 4626
#define ID_CUSTOM_CONTROL_IMAGE_HALIGN 4662
#define ID_CUSTOM_CONTROL_IMAGE_VALIGN 4663
#define ID_CUSTOM_CONTROL_TILE_IMAGE 4617
#define ID_CUSTOM_CONTROL_LABEL 4661
#define ID_CUSTOM_CONTROL_PROPERTIES_PANEL 4630
#define ID_CUSTOM_CONTROL_PROPERTIES 4635
#define ID_CUSTOM_CONTROL_ADD_PROPERTY 4637
#define ID_CUSTOM_CONTROL_DELETE_PROPERTY 4638
#define ID_CUSTOM_CONTROL_RENAME_PROPERTY 4639
#define ID_CUSTOM_CONTROL_UP 4640
#define ID_CUSTOM_CONTROL_DOWN 4641
#define ID_CUSTOM_CONTROL_PROP_STATIC 4642
#define ID_CUSTOM_CONTROL_TYPE 4621
#define ID_CUSTOM_CONTROL_DEFAULT_VALUE 4607
#define ID_CUSTOM_CONTROL_EDITOR 4622
#define ID_CUSTOM_CONTROL_XRC_TAG 4608
#define ID_CUSTOM_CONTROL_SETTER 4609
#define ID_CUSTOM_CONTROL_GETTER 4610
#define ID_CUSTOM_CONTROL_PROPERTY_KIND 4634
#define ID_CUSTOM_CONTROL_PROP_TRANSLATEABLE 4605
#define ID_CUSTOM_CONTROL_PROP_DESCRIPTION 4633
#define ID_CUSTOM_CONTROL_PROPERTY_DESCRIPTION 4627
#define ID_CUSTOM_CONTROL_ADVANCED_PANEL 4671
#define ID_CUSTOM_CONTROL_IS_BOOK 4672
#define ID_CUSTOM_CONTROL_ADVANCED_BOOK_XRC_OBJECT_TAG 4677
#define ID_CUSTOM_CONTROL_EVENT_HANDLERS_PANEL 4649
#define ID_CUSTOM_CONTROL_EVENT_HANDLERS 4650
#define ID_CUSTOM_CONTROL_ADD_EVENT 4651
#define ID_CUSTOM_CONTROL_DELETE_EVENT 4652
#define ID_CUSTOM_CONTROL_RENAME_EVENT 4653
#define ID_CUSTOM_CONTROL_EVENT_UP 4654
#define ID_CUSTOM_CONTROL_EVENT_DOWN 4655
#define ID_CUSTOM_CONTROL_EVENT_STATIC 4656
#define ID_CUSTOM_CONTROL_EVENT_MACRO 4618
#define ID_CUSTOM_CONTROL_EVENT_CLASS 4632
#define ID_CUSTOM_CONTROL_EVENT_FUNCTION_NAME 4631
#define ID_CUSTOM_CONTROL_DEFAULT_EVENT_CODE 4636
#define ID_CUSTOM_CONTROL_EVENT_HANDLER_DESCRIPTION 4629
#define ID_PANEL 4664
#define ID_CUSTOM_CONTROL_HEADER 4666
#define ID_CUSTOM_CONTROL_IMPLEMENTATION 4667
#define ID_CUSTOM_CONTROL_GENERATE_HANDLER 4665
#define ID_CUSTOM_CONTROL_SAVE_H 4668
#define ID_CUSTOM_CONTROL_SAVE_CPP 4669
#define SYMBOL_WBCUSTOMCONTROLDIALOG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX|wxTAB_TRAVERSAL
#define SYMBOL_WBCUSTOMCONTROLDIALOG_TITLE _("Custom Control Definition")
#define SYMBOL_WBCUSTOMCONTROLDIALOG_IDNAME ID_CUSTOM_CONTROL_DIALOG
#define SYMBOL_WBCUSTOMCONTROLDIALOG_SIZE wxSize(400, 300)
#define SYMBOL_WBCUSTOMCONTROLDIALOG_POSITION wxDefaultPosition
////@end control identifiers

/*!
 * Compatibility
 */

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif
#ifndef wxFIXED_MINSIZE
#define wxFIXED_MINSIZE 0
#endif

/*!
 * wbCustomControlDialog class declaration
 */

class wbCustomControlDialog: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( wbCustomControlDialog )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    wbCustomControlDialog( );
    wbCustomControlDialog( wbCustomControlDefinitions* definitions, wbCustomControlDefinition* def, bool newDef, wxWindow* parent, wxWindowID id = SYMBOL_WBCUSTOMCONTROLDIALOG_IDNAME, const wxString& caption = SYMBOL_WBCUSTOMCONTROLDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBCUSTOMCONTROLDIALOG_POSITION, const wxSize& size = SYMBOL_WBCUSTOMCONTROLDIALOG_SIZE, long style = SYMBOL_WBCUSTOMCONTROLDIALOG_STYLE );

    /// Creation
    bool Create( wbCustomControlDefinitions* definitions, wbCustomControlDefinition* def, bool newDef, wxWindow* parent, wxWindowID id = SYMBOL_WBCUSTOMCONTROLDIALOG_IDNAME, const wxString& caption = SYMBOL_WBCUSTOMCONTROLDIALOG_TITLE, const wxPoint& pos = SYMBOL_WBCUSTOMCONTROLDIALOG_POSITION, const wxSize& size = SYMBOL_WBCUSTOMCONTROLDIALOG_SIZE, long style = SYMBOL_WBCUSTOMCONTROLDIALOG_STYLE );

    /// Creates the controls and sizers
    void CreateControls();

    /// Fill base classes
    void FillBaseClasses();

    /// PROPERTIES

    /// Fill property listbox
    void FillProperties();

    /// Show named property
    void ShowProperty(const wxString& propertyName);

    /// Get selected property
    wbCustomControlProperty* GetSelectedProperty();

    /// Save current property values
    void TransferCurrentPropertyFromWindow();

    /// Transfer values to window
    void TransferCurrentPropertyToWindow();

    /// Helper: get validator for id
    wxValidator* GetWindowValidator(wxWindowID id);

    /// Helper: set validator for id
    void SetWindowValidator(wxWindowID id, const wxValidator& validator);

    /// Helper: transfer data to window using validator
    void TransferDataToWindow(wxWindowID id);

    /// Helper: transfer data to window using validator
    void TransferDataFromWindow(wxWindowID id);

    /// Override
    virtual bool TransferDataToWindow();

    /// EVENTS

    /// Fill property listbox
    void FillEvents();

    /// Show named property
    void ShowEvent(const wxString& eventName);

    /// Get selected event
    wbCustomControlEvent* GetSelectedEvent();

    /// Save current event values
    void TransferCurrentEventFromWindow();

    /// Transfer values to window
    void TransferCurrentEventToWindow();

    /// APPEARANCE

    /// Recreate the custom control preview
    void RecreateCustomControlPreview(wxWindow* parent);
    void PositionCustomControlPreview();

    /// Set the definition object from various controls
    void SetDefinitionData();

    /// XRC HANDLER

    /// Generate the .H code
    void GenerateXRCHandlerH();

    /// Generate the .CPP code
    void GenerateXRCHandlerCPP();

////@begin wbCustomControlDialog event handler declarations

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_CUSTOM_CONTROL_USE_ACTUAL_BASE_CONTROL
    void OnCustomControlUseActualBaseControlClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_CUSTOM_CONTROL_BASE_CLASS
    void OnCustomControlBaseClassSelected( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_BASE_CLASS
    void OnCustomControlBaseClassUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_IMAGE_BROWSE
    void OnCustomControlImageBrowseClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_CUSTOM_CONTROL_DEFAULT_WIDTH
    void OnCustomControlDefaultWidthUpdated( wxSpinEvent& event );

    /// wxEVT_SCROLL_LINEUP event handler for ID_CUSTOM_CONTROL_DEFAULT_WIDTH
    void OnCustomControlDefaultWidthUp( wxSpinEvent& event );

    /// wxEVT_SCROLL_LINEDOWN event handler for ID_CUSTOM_CONTROL_DEFAULT_WIDTH
    void OnCustomControlDefaultWidthDown( wxSpinEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_CUSTOM_CONTROL_DEFAULT_WIDTH
    void OnCustomControlDefaultWidthTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_CUSTOM_CONTROL_DEFAULT_HEIGHT
    void OnCustomControlDefaultHeightUpdated( wxSpinEvent& event );

    /// wxEVT_SCROLL_LINEUP event handler for ID_CUSTOM_CONTROL_DEFAULT_HEIGHT
    void OnCustomControlDefaultHeightUp( wxSpinEvent& event );

    /// wxEVT_SCROLL_LINEDOWN event handler for ID_CUSTOM_CONTROL_DEFAULT_HEIGHT
    void OnCustomControlDefaultHeightDown( wxSpinEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_CUSTOM_CONTROL_DEFAULT_HEIGHT
    void OnCustomControlDefaultHeightTextUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CUSTOM_CONTROL_BORDER_STYLE
    void OnCustomControlBorderStyleSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CUSTOM_CONTROL_IMAGE_HALIGN
    void OnCustomControlImageHalignSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CUSTOM_CONTROL_IMAGE_VALIGN
    void OnCustomControlImageValignSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_CUSTOM_CONTROL_TILE_IMAGE
    void OnCustomControlTileImageClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_CUSTOM_CONTROL_LABEL
    void OnCustomControlLabelUpdated( wxCommandEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CUSTOM_CONTROL_PROPERTIES
    void OnCustomControlPropertiesSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_ADD_PROPERTY
    void OnCustomControlAddPropertyClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_DELETE_PROPERTY
    void OnCustomControlDeletePropertyClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_DELETE_PROPERTY
    void OnCustomControlDeletePropertyUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_RENAME_PROPERTY
    void OnCustomControlRenamePropertyClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_RENAME_PROPERTY
    void OnCustomControlRenamePropertyUpdate( wxUpdateUIEvent& event );

#if defined(__NONE__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_UP
    void OnCustomControlUpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_UP
    void OnCustomControlUpUpdate( wxUpdateUIEvent& event );

#endif
#if defined(__NONE__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_DOWN
    void OnCustomControlDownClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_DOWN
    void OnCustomControlDownUpdate( wxUpdateUIEvent& event );

#endif
    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_PROP_STATIC
    void OnCustomControlPropStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_TYPE
    void OnCustomControlTypeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_DEFAULT_VALUE
    void OnCustomControlDefaultValueUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EDITOR
    void OnCustomControlEditorUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_XRC_TAG
    void OnCustomControlXrcTagUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_SETTER
    void OnCustomControlSetterUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_GETTER
    void OnCustomControlGetterUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_PROPERTY_KIND
    void OnCustomControlPropertyKindUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_PROP_TRANSLATEABLE
    void OnCustomControlPropTranslateableUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_PROPERTY_DESCRIPTION
    void OnCustomControlPropertyDescriptionUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CUSTOM_CONTROL_EVENT_HANDLERS
    void OnCustomControlEventHandlersSelected( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_ADD_EVENT
    void OnCustomControlAddEventClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_DELETE_EVENT
    void OnCustomControlDeleteEventClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_DELETE_EVENT
    void OnCustomControlDeleteEventUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_RENAME_EVENT
    void OnCustomControlRenameEventClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_RENAME_EVENT
    void OnCustomControlRenameEventUpdate( wxUpdateUIEvent& event );

#if defined(__NONE__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_EVENT_UP
    void OnCustomControlEventUpClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_UP
    void OnCustomControlEventUpUpdate( wxUpdateUIEvent& event );

#endif
#if defined(__NONE__)
    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_EVENT_DOWN
    void OnCustomControlEventDownClick( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_DOWN
    void OnCustomControlEventDownUpdate( wxUpdateUIEvent& event );

#endif
    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_STATIC
    void OnCustomControlEventStaticUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_MACRO
    void OnCustomControlEventMacroUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_CLASS
    void OnCustomControlEventClassUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_FUNCTION_NAME
    void OnCustomControlEventFunctionNameUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_DEFAULT_EVENT_CODE
    void OnCustomControlDefaultEventCodeUpdate( wxUpdateUIEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_HANDLER_DESCRIPTION
    void OnCustomControlEventHandlerDescriptionUpdate( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_GENERATE_HANDLER
    void OnCustomControlGenerateHandlerClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_SAVE_H
    void OnCustomControlSaveHClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_SAVE_CPP
    void OnCustomControlSaveCppClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
    void OnOkClick( wxCommandEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
    void OnHelpClick( wxCommandEvent& event );

////@end wbCustomControlDialog event handler declarations

    void OnCustomControlColourChanged(wxColourSwatchEvent& event);

////@begin wbCustomControlDialog member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end wbCustomControlDialog member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin wbCustomControlDialog member variables
    wxCheckBox* m_baseOnExistingCtrl;
    wxComboBox* m_baseClassNameCtrl;
    wxTextCtrl* m_ctorArgsCtrl;
////@end wbCustomControlDialog member variables

    wbCustomControlDefinitions* m_definitions;
    wbCustomControlDefinition* m_definition;
    wbCustomControlProperty* m_currentProperty;
    wbCustomControlEvent* m_currentEvent;
    bool m_newDefinition;
    wbCustomCtrl*           m_customCtrl; // preview control
    bool m_setting;     // Setting data into controls, so don't respond to callbacks.
};

#endif
    // _WBCUSTOMCONTROLDLG_H_
