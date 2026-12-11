/////////////////////////////////////////////////////////////////////////////
// Name:        wbcustomcontroldlg.cpp
// Purpose:
// Author:
// Modified by:
// Created:     10/28/04 12:57:11
// RCS-ID:
// Copyright:
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
#include "wx/imaglist.h"
////@end includes

#include "dialogblocks.h"
#include "wbutils.h"
#include "wbcustomcontrol.h"
#include "wbcustomcontroldlg.h"
#include "uiutils/colourswatch.h"
#include "wbdocview.h"
#include "codeeditor.h"
#include "datautils/datautils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbCustomControlDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbCustomControlDialog, wxDialog )

/*!
 * wbCustomControlDialog event table definition
 */

BEGIN_EVENT_TABLE( wbCustomControlDialog, wxDialog )

////@begin wbCustomControlDialog event table entries
    EVT_CHECKBOX( ID_CUSTOM_CONTROL_USE_ACTUAL_BASE_CONTROL, wbCustomControlDialog::OnCustomControlUseActualBaseControlClick )

    EVT_COMBOBOX( ID_CUSTOM_CONTROL_BASE_CLASS, wbCustomControlDialog::OnCustomControlBaseClassSelected )
    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_BASE_CLASS, wbCustomControlDialog::OnCustomControlBaseClassUpdate )

    EVT_BUTTON( ID_CUSTOM_CONTROL_IMAGE_BROWSE, wbCustomControlDialog::OnCustomControlImageBrowseClick )

    EVT_SPINCTRL( ID_CUSTOM_CONTROL_DEFAULT_WIDTH, wbCustomControlDialog::OnCustomControlDefaultWidthUpdated )
    EVT_SPIN_UP( ID_CUSTOM_CONTROL_DEFAULT_WIDTH, wbCustomControlDialog::OnCustomControlDefaultWidthUp )
    EVT_SPIN_DOWN( ID_CUSTOM_CONTROL_DEFAULT_WIDTH, wbCustomControlDialog::OnCustomControlDefaultWidthDown )
    EVT_TEXT( ID_CUSTOM_CONTROL_DEFAULT_WIDTH, wbCustomControlDialog::OnCustomControlDefaultWidthTextUpdated )

    EVT_SPINCTRL( ID_CUSTOM_CONTROL_DEFAULT_HEIGHT, wbCustomControlDialog::OnCustomControlDefaultHeightUpdated )
    EVT_SPIN_UP( ID_CUSTOM_CONTROL_DEFAULT_HEIGHT, wbCustomControlDialog::OnCustomControlDefaultHeightUp )
    EVT_SPIN_DOWN( ID_CUSTOM_CONTROL_DEFAULT_HEIGHT, wbCustomControlDialog::OnCustomControlDefaultHeightDown )
    EVT_TEXT( ID_CUSTOM_CONTROL_DEFAULT_HEIGHT, wbCustomControlDialog::OnCustomControlDefaultHeightTextUpdated )

    EVT_CHOICE( ID_CUSTOM_CONTROL_BORDER_STYLE, wbCustomControlDialog::OnCustomControlBorderStyleSelected )

    EVT_CHOICE( ID_CUSTOM_CONTROL_IMAGE_HALIGN, wbCustomControlDialog::OnCustomControlImageHalignSelected )

    EVT_CHOICE( ID_CUSTOM_CONTROL_IMAGE_VALIGN, wbCustomControlDialog::OnCustomControlImageValignSelected )

    EVT_CHECKBOX( ID_CUSTOM_CONTROL_TILE_IMAGE, wbCustomControlDialog::OnCustomControlTileImageClick )

    EVT_TEXT( ID_CUSTOM_CONTROL_LABEL, wbCustomControlDialog::OnCustomControlLabelUpdated )

    EVT_LISTBOX( ID_CUSTOM_CONTROL_PROPERTIES, wbCustomControlDialog::OnCustomControlPropertiesSelected )

    EVT_BUTTON( ID_CUSTOM_CONTROL_ADD_PROPERTY, wbCustomControlDialog::OnCustomControlAddPropertyClick )

    EVT_BUTTON( ID_CUSTOM_CONTROL_DELETE_PROPERTY, wbCustomControlDialog::OnCustomControlDeletePropertyClick )
    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_DELETE_PROPERTY, wbCustomControlDialog::OnCustomControlDeletePropertyUpdate )

    EVT_BUTTON( ID_CUSTOM_CONTROL_RENAME_PROPERTY, wbCustomControlDialog::OnCustomControlRenamePropertyClick )
    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_RENAME_PROPERTY, wbCustomControlDialog::OnCustomControlRenamePropertyUpdate )

#if defined(__NONE__)
    EVT_BUTTON( ID_CUSTOM_CONTROL_UP, wbCustomControlDialog::OnCustomControlUpClick )
    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_UP, wbCustomControlDialog::OnCustomControlUpUpdate )
#endif

#if defined(__NONE__)
    EVT_BUTTON( ID_CUSTOM_CONTROL_DOWN, wbCustomControlDialog::OnCustomControlDownClick )
    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_DOWN, wbCustomControlDialog::OnCustomControlDownUpdate )
#endif

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_PROP_STATIC, wbCustomControlDialog::OnCustomControlPropStaticUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_TYPE, wbCustomControlDialog::OnCustomControlTypeUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_DEFAULT_VALUE, wbCustomControlDialog::OnCustomControlDefaultValueUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_EDITOR, wbCustomControlDialog::OnCustomControlEditorUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_XRC_TAG, wbCustomControlDialog::OnCustomControlXrcTagUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_SETTER, wbCustomControlDialog::OnCustomControlSetterUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_GETTER, wbCustomControlDialog::OnCustomControlGetterUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_PROPERTY_KIND, wbCustomControlDialog::OnCustomControlPropertyKindUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_PROP_TRANSLATEABLE, wbCustomControlDialog::OnCustomControlPropTranslateableUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_PROPERTY_DESCRIPTION, wbCustomControlDialog::OnCustomControlPropertyDescriptionUpdate )

    EVT_LISTBOX( ID_CUSTOM_CONTROL_EVENT_HANDLERS, wbCustomControlDialog::OnCustomControlEventHandlersSelected )

    EVT_BUTTON( ID_CUSTOM_CONTROL_ADD_EVENT, wbCustomControlDialog::OnCustomControlAddEventClick )

    EVT_BUTTON( ID_CUSTOM_CONTROL_DELETE_EVENT, wbCustomControlDialog::OnCustomControlDeleteEventClick )
    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_DELETE_EVENT, wbCustomControlDialog::OnCustomControlDeleteEventUpdate )

    EVT_BUTTON( ID_CUSTOM_CONTROL_RENAME_EVENT, wbCustomControlDialog::OnCustomControlRenameEventClick )
    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_RENAME_EVENT, wbCustomControlDialog::OnCustomControlRenameEventUpdate )

#if defined(__NONE__)
    EVT_BUTTON( ID_CUSTOM_CONTROL_EVENT_UP, wbCustomControlDialog::OnCustomControlEventUpClick )
    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_EVENT_UP, wbCustomControlDialog::OnCustomControlEventUpUpdate )
#endif

#if defined(__NONE__)
    EVT_BUTTON( ID_CUSTOM_CONTROL_EVENT_DOWN, wbCustomControlDialog::OnCustomControlEventDownClick )
    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_EVENT_DOWN, wbCustomControlDialog::OnCustomControlEventDownUpdate )
#endif

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_EVENT_STATIC, wbCustomControlDialog::OnCustomControlEventStaticUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_EVENT_MACRO, wbCustomControlDialog::OnCustomControlEventMacroUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_EVENT_CLASS, wbCustomControlDialog::OnCustomControlEventClassUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_EVENT_FUNCTION_NAME, wbCustomControlDialog::OnCustomControlEventFunctionNameUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_DEFAULT_EVENT_CODE, wbCustomControlDialog::OnCustomControlDefaultEventCodeUpdate )

    EVT_UPDATE_UI( ID_CUSTOM_CONTROL_EVENT_HANDLER_DESCRIPTION, wbCustomControlDialog::OnCustomControlEventHandlerDescriptionUpdate )

    EVT_BUTTON( ID_CUSTOM_CONTROL_GENERATE_HANDLER, wbCustomControlDialog::OnCustomControlGenerateHandlerClick )

    EVT_BUTTON( ID_CUSTOM_CONTROL_SAVE_H, wbCustomControlDialog::OnCustomControlSaveHClick )

    EVT_BUTTON( ID_CUSTOM_CONTROL_SAVE_CPP, wbCustomControlDialog::OnCustomControlSaveCppClick )

    EVT_BUTTON( wxID_OK, wbCustomControlDialog::OnOkClick )

    EVT_BUTTON( wxID_HELP, wbCustomControlDialog::OnHelpClick )

////@end wbCustomControlDialog event table entries

    EVT_COLOUR_SWATCH_CHANGED( ID_CUSTOM_CONTROL_COLOUR, wbCustomControlDialog::OnCustomControlColourChanged)


END_EVENT_TABLE()

/*!
 * wbCustomControlDialog constructors
 */

wbCustomControlDialog::wbCustomControlDialog( )
{
}

wbCustomControlDialog::wbCustomControlDialog( wbCustomControlDefinitions* definitions, wbCustomControlDefinition* def, bool newDef, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(definitions, def, newDef, parent, id, caption, pos, size, style);
}

/*!
 * wbCustomControlDialog creator
 */

bool wbCustomControlDialog::Create( wbCustomControlDefinitions* definitions, wbCustomControlDefinition* def, bool newDef, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_definitions = definitions;
    m_definition = def;
    m_newDefinition = newDef;
    m_currentProperty = NULL;
    m_currentEvent = NULL;
    m_customCtrl = NULL;
    m_setting = false;

////@begin wbCustomControlDialog member initialisation
    m_baseOnExistingCtrl = NULL;
    m_baseClassNameCtrl = NULL;
    m_ctorArgsCtrl = NULL;
////@end wbCustomControlDialog member initialisation

////@begin wbCustomControlDialog creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbCustomControlDialog creation
    return TRUE;
}

/// Override
bool wbCustomControlDialog::TransferDataToWindow()
{
    m_setting = true;
    wxDialog::TransferDataToWindow();
    m_setting = false;
    return true;
}


/*!
 * Control creation for wbCustomControlDialog
 */

void wbCustomControlDialog::CreateControls()
{
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbCustomControlDialog content construction
    wbCustomControlDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxNotebook* itemNotebook4 = new wxNotebook( itemDialog1, ID_CUSTOM_CONTROL_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT|wxBK_TOP );

    wxPanel* itemPanel5 = new wxPanel( itemNotebook4, ID_CUSTOM_CONTROL_BASICS_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxVERTICAL);
    itemPanel5->SetSizer(itemBoxSizer6);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer6->Add(itemBoxSizer7, 1, wxGROW|wxALL, 10);
    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer8, 0, wxGROW, 5);
    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer8->Add(itemBoxSizer9, 0, wxALIGN_CENTER_VERTICAL, 5);
    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer9->Add(itemBoxSizer10, 0, wxGROW|wxBOTTOM, 5);
    wxStaticText* itemStaticText11 = new wxStaticText( itemPanel5, wxID_STATIC, _("Class &name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer10->Add(itemStaticText11, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl12 = new wxTextCtrl( itemPanel5, ID_CUSTOM_CONTROL_NAME, wxEmptyString, wxDefaultPosition, wxSize(120, -1), 0 );
    itemTextCtrl12->SetHelpText(_("The custom control class."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl12->SetToolTip(_("The custom control class."));
    itemBoxSizer10->Add(itemTextCtrl12, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer9->Add(itemBoxSizer13, 0, wxGROW, 5);
    m_baseOnExistingCtrl = new wxCheckBox( itemPanel5, ID_CUSTOM_CONTROL_USE_ACTUAL_BASE_CONTROL, _("&Base on existing control:"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    m_baseOnExistingCtrl->SetValue(false);
    m_baseOnExistingCtrl->SetHelpText(_("Use and show a DialogBlocks control as the base class."));
    if (wbCustomControlDialog::ShowToolTips())
        m_baseOnExistingCtrl->SetToolTip(_("Use and show a DialogBlocks control as the base class."));
    itemBoxSizer13->Add(m_baseOnExistingCtrl, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_baseClassNameCtrlStrings;
    m_baseClassNameCtrl = new wxComboBox( itemPanel5, ID_CUSTOM_CONTROL_BASE_CLASS, wxEmptyString, wxDefaultPosition, wxSize(120, -1), m_baseClassNameCtrlStrings, wxCB_READONLY );
    itemBoxSizer13->Add(m_baseClassNameCtrl, 0, wxGROW|wxALL, 5);

    itemBoxSizer8->Add(5, 5, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer17 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer8->Add(itemBoxSizer17, 0, wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText18 = new wxStaticText( itemPanel5, wxID_STATIC, _("Editing behaviour:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer17->Add(itemStaticText18, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer19 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer17->Add(itemBoxSizer19, 0, wxGROW, 5);
    itemBoxSizer19->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer21 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer19->Add(itemBoxSizer21, 1, wxALIGN_CENTER_VERTICAL|wxBOTTOM, 5);
    wxCheckBox* itemCheckBox22 = new wxCheckBox( itemPanel5, ID_CUSTOM_CONTROL_IS_CONTAINER, _("&Is container"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox22->SetValue(false);
    itemCheckBox22->SetHelpText(_("Check if controls of this class can contain other controls."));
    if (wbCustomControlDialog::ShowToolTips())
        itemCheckBox22->SetToolTip(_("Check if controls of this class can contain other controls."));
    itemBoxSizer21->Add(itemCheckBox22, 0, wxALIGN_LEFT|wxALL, 5);

#if defined(__NONE__)
    wxCheckBox* itemCheckBox23 = new wxCheckBox( itemPanel5, ID_CUSTOM_CONTROL_SHOW_BASE_PROPERTIES, _("&Show properties from base class"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox23->SetValue(false);
    itemCheckBox23->SetHelpText(_("Add the base class properties to the custom propertirs."));
    if (wbCustomControlDialog::ShowToolTips())
        itemCheckBox23->SetToolTip(_("Add the base class properties to the custom propertirs."));
    itemBoxSizer21->Add(itemCheckBox23, 0, wxALIGN_LEFT|wxALL, 5);
#endif

    wxStaticText* itemStaticText24 = new wxStaticText( itemPanel5, wxID_STATIC, _("XRC generation:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer17->Add(itemStaticText24, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer17->Add(itemBoxSizer25, 0, wxGROW, 5);
    itemBoxSizer25->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer27 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer25->Add(itemBoxSizer27, 1, wxALIGN_CENTER_VERTICAL, 5);
    wxCheckBox* itemCheckBox28 = new wxCheckBox( itemPanel5, ID_CUSTOM_CONTROL_GENERATE_ATTACHUNKNOWN, _("&Generate AttachUnknownControl"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox28->SetValue(false);
    itemCheckBox28->SetHelpText(_("Clear this if you provide an XRC handler for this control."));
    if (wbCustomControlDialog::ShowToolTips())
        itemCheckBox28->SetToolTip(_("Clear this if you provide an XRC handler for this control."));
    itemBoxSizer27->Add(itemCheckBox28, 0, wxALIGN_LEFT|wxALL, 5);

    wxCheckBox* itemCheckBox29 = new wxCheckBox( itemPanel5, ID_CUSTOM_CONTROL_USE_SUBCLASS, _("Generate &class from base class"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox29->SetValue(false);
    itemCheckBox29->SetHelpText(_("Check this to use the existing base class as the class in generated XRC, with your main class as XRC subclass ."));
    if (wbCustomControlDialog::ShowToolTips())
        itemCheckBox29->SetToolTip(_("Check this to use the existing base class as the class in generated XRC, with your main class as XRC subclass ."));
    itemBoxSizer27->Add(itemCheckBox29, 0, wxALIGN_LEFT|wxALL, 5);

    wxStaticText* itemStaticText30 = new wxStaticText( itemPanel5, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemStaticText30, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl31 = new wxTextCtrl( itemPanel5, ID_CUSTOM_CONTROL_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxSize(300, 40), wxTE_MULTILINE|wxTE_RICH );
    itemTextCtrl31->SetHelpText(_("The description for the class - may contain HTML."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl31->SetToolTip(_("The description for the class - may contain HTML."));
    itemBoxSizer7->Add(itemTextCtrl31, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer7->Add(itemBoxSizer32, 0, wxGROW, 5);
    wxBoxSizer* itemBoxSizer33 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer32->Add(itemBoxSizer33, 1, wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText34 = new wxStaticText( itemPanel5, wxID_STATIC, _("Ctor/Create &arguments:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer33->Add(itemStaticText34, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_ctorArgsCtrl = new wxTextCtrl( itemPanel5, ID_CUSTOM_CONTROL_ARGUMENTS, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_ctorArgsCtrl->SetHelpText(_("Optional custom arguments for constructor and Create function."));
    if (wbCustomControlDialog::ShowToolTips())
        m_ctorArgsCtrl->SetToolTip(_("Optional custom arguments for constructor and Create function."));
    itemBoxSizer33->Add(m_ctorArgsCtrl, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer36 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer32->Add(itemBoxSizer36, 1, wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText37 = new wxStaticText( itemPanel5, wxID_STATIC, _("Ctor &arguments (if different):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer36->Add(itemStaticText37, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl38 = new wxTextCtrl( itemPanel5, ID_CUSTOM_CONTROL_CTOR_ARGUMENTS, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl38->SetHelpText(_("Optional custom arguments for constructor if different from Create."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl38->SetToolTip(_("Optional custom arguments for constructor if different from Create."));
    itemBoxSizer36->Add(itemTextCtrl38, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText39 = new wxStaticText( itemPanel5, wxID_STATIC, _("Include &file:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer7->Add(itemStaticText39, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl40 = new wxTextCtrl( itemPanel5, ID_CUSTOM_CONTROL_INCLUDE_FILE, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl40->SetHelpText(_("The include file for the control's implementation."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl40->SetToolTip(_("The include file for the control's implementation."));
    itemBoxSizer7->Add(itemTextCtrl40, 0, wxGROW|wxALL, 5);

    itemNotebook4->AddPage(itemPanel5, _("Basics"));

    wxPanel* itemPanel41 = new wxPanel( itemNotebook4, ID_CUSTOM_CONTROL_APPEARANCE_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer42 = new wxBoxSizer(wxVERTICAL);
    itemPanel41->SetSizer(itemBoxSizer42);

    wxBoxSizer* itemBoxSizer43 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer42->Add(itemBoxSizer43, 1, wxGROW|wxALL, 5);
    wxBoxSizer* itemBoxSizer44 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer43->Add(itemBoxSizer44, 1, wxGROW, 5);
    wxBoxSizer* itemBoxSizer45 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer44->Add(itemBoxSizer45, 1, wxGROW|wxALL, 5);
    wxStaticText* itemStaticText46 = new wxStaticText( itemPanel41, wxID_STATIC, _("&Preview:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer45->Add(itemStaticText46, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxWindow* itemWindow47 = new wxWindow( itemPanel41, ID_CUSTOM_CONTROL_IMAGE, wxDefaultPosition, wxSize(100, 100), (int) wbGetControlBorderStyle() );
    itemWindow47->SetHelpText(_("A preview of the control's initial appearance."));
    if (wbCustomControlDialog::ShowToolTips())
        itemWindow47->SetToolTip(_("A preview of the control's initial appearance."));
    itemBoxSizer45->Add(itemWindow47, 1, wxGROW|wxALL|wxFIXED_MINSIZE, 5);

    wxStaticText* itemStaticText48 = new wxStaticText( itemPanel41, wxID_STATIC, _("Image &filename:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer45->Add(itemStaticText48, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer49 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer45->Add(itemBoxSizer49, 0, wxGROW, 5);
    wxTextCtrl* itemTextCtrl50 = new wxTextCtrl( itemPanel41, ID_CUSTOM_CONTROL_IMAGE_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl50->SetHelpText(_("The filename for the optional image."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl50->SetToolTip(_("The filename for the optional image."));
    itemBoxSizer49->Add(itemTextCtrl50, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton51 = new wxButton( itemPanel41, ID_CUSTOM_CONTROL_IMAGE_BROWSE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton51->SetHelpText(_("Click to choose an image filename."));
    if (wbCustomControlDialog::ShowToolTips())
        itemButton51->SetToolTip(_("Click to choose an image filename."));
    itemBoxSizer49->Add(itemButton51, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer52 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer44->Add(itemBoxSizer52, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);
    wxFlexGridSizer* itemFlexGridSizer53 = new wxFlexGridSizer(2, 2, 0, 0);
    itemBoxSizer52->Add(itemFlexGridSizer53, 0, wxALIGN_CENTER_HORIZONTAL, 5);
    wxBoxSizer* itemBoxSizer54 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer53->Add(itemBoxSizer54, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText55 = new wxStaticText( itemPanel41, wxID_STATIC, _("Default &width:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer54->Add(itemStaticText55, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxSpinCtrl* itemSpinCtrl56 = new wxSpinCtrl( itemPanel41, ID_CUSTOM_CONTROL_DEFAULT_WIDTH, _T("0"), wxDefaultPosition, wxSize(80, -1), wxSP_ARROW_KEYS, -1, 2000, 0 );
    itemSpinCtrl56->SetHelpText(_("The initial width."));
    if (wbCustomControlDialog::ShowToolTips())
        itemSpinCtrl56->SetToolTip(_("The initial width."));
    itemBoxSizer54->Add(itemSpinCtrl56, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer57 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer53->Add(itemBoxSizer57, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText58 = new wxStaticText( itemPanel41, wxID_STATIC, _("Default &height:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer57->Add(itemStaticText58, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxSpinCtrl* itemSpinCtrl59 = new wxSpinCtrl( itemPanel41, ID_CUSTOM_CONTROL_DEFAULT_HEIGHT, _T("0"), wxDefaultPosition, wxSize(80, -1), wxSP_ARROW_KEYS, -1, 2000, 0 );
    itemSpinCtrl59->SetHelpText(_("The initial height."));
    if (wbCustomControlDialog::ShowToolTips())
        itemSpinCtrl59->SetToolTip(_("The initial height."));
    itemBoxSizer57->Add(itemSpinCtrl59, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer60 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer53->Add(itemBoxSizer60, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText61 = new wxStaticText( itemPanel41, wxID_STATIC, _("Default &border style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer60->Add(itemStaticText61, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemChoice62Strings;
    itemChoice62Strings.Add(_("wxNO_BORDER"));
    itemChoice62Strings.Add(_("wxSIMPLE_BORDER"));
    itemChoice62Strings.Add(_("wxSUNKEN_BORDER"));
    itemChoice62Strings.Add(_("wxDOUBLE_BORDER"));
    itemChoice62Strings.Add(_("wxRAISED_BORDER"));
    wxChoice* itemChoice62 = new wxChoice( itemPanel41, ID_CUSTOM_CONTROL_BORDER_STYLE, wxDefaultPosition, wxDefaultSize, itemChoice62Strings, 0 );
    itemChoice62->SetStringSelection(_("wxSIMPLE_BORDER"));
    itemChoice62->SetHelpText(_("The initial border style."));
    if (wbCustomControlDialog::ShowToolTips())
        itemChoice62->SetToolTip(_("The initial border style."));
    itemBoxSizer60->Add(itemChoice62, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer63 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer53->Add(itemBoxSizer63, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText64 = new wxStaticText( itemPanel41, wxID_STATIC, _("&Colour:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer63->Add(itemStaticText64, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxColourSwatch* itemColourSwatch65 = new wxColourSwatch( itemPanel41, ID_CUSTOM_CONTROL_COLOUR, wxDefaultPosition, wxSize(80, 25), 0 );
    itemBoxSizer63->Add(itemColourSwatch65, 0, wxALIGN_LEFT|wxALL, 5);

    itemFlexGridSizer53->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemFlexGridSizer53->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer68 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer53->Add(itemBoxSizer68, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText69 = new wxStaticText( itemPanel41, wxID_STATIC, _("&Horiz align image:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer68->Add(itemStaticText69, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemChoice70Strings;
    itemChoice70Strings.Add(_("Left"));
    itemChoice70Strings.Add(_("Right"));
    itemChoice70Strings.Add(_("Centre"));
    itemChoice70Strings.Add(_("Stretch"));
    wxChoice* itemChoice70 = new wxChoice( itemPanel41, ID_CUSTOM_CONTROL_IMAGE_HALIGN, wxDefaultPosition, wxDefaultSize, itemChoice70Strings, 0 );
    itemChoice70->SetStringSelection(_("Centre"));
    itemChoice70->SetHelpText(_("The image horizontal alignment."));
    if (wbCustomControlDialog::ShowToolTips())
        itemChoice70->SetToolTip(_("The image horizontal alignment."));
    itemBoxSizer68->Add(itemChoice70, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer71 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer53->Add(itemBoxSizer71, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText72 = new wxStaticText( itemPanel41, wxID_STATIC, _("&Vert align image:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer71->Add(itemStaticText72, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemChoice73Strings;
    itemChoice73Strings.Add(_("Top"));
    itemChoice73Strings.Add(_("Bottom"));
    itemChoice73Strings.Add(_("Centre"));
    itemChoice73Strings.Add(_("Stretch"));
    wxChoice* itemChoice73 = new wxChoice( itemPanel41, ID_CUSTOM_CONTROL_IMAGE_VALIGN, wxDefaultPosition, wxDefaultSize, itemChoice73Strings, 0 );
    itemChoice73->SetStringSelection(_("Centre"));
    itemChoice73->SetHelpText(_("The image vertical alignment."));
    if (wbCustomControlDialog::ShowToolTips())
        itemChoice73->SetToolTip(_("The image vertical alignment."));
    itemBoxSizer71->Add(itemChoice73, 0, wxALIGN_LEFT|wxALL, 5);

    wxCheckBox* itemCheckBox74 = new wxCheckBox( itemPanel41, ID_CUSTOM_CONTROL_TILE_IMAGE, _("&Tile image"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox74->SetValue(false);
    itemCheckBox74->SetHelpText(_("Check to tile the image."));
    if (wbCustomControlDialog::ShowToolTips())
        itemCheckBox74->SetToolTip(_("Check to tile the image."));
    itemBoxSizer52->Add(itemCheckBox74, 0, wxALIGN_LEFT|wxALL, 5);

    itemBoxSizer52->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText76 = new wxStaticText( itemPanel41, wxID_STATIC, _("&Label:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer52->Add(itemStaticText76, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl77 = new wxTextCtrl( itemPanel41, ID_CUSTOM_CONTROL_LABEL, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl77->SetHelpText(_("The control's optional label - can include custom property names bracketed with %."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl77->SetToolTip(_("The control's optional label - can include custom property names bracketed with %."));
    itemBoxSizer52->Add(itemTextCtrl77, 0, wxGROW|wxALL, 5);

    itemNotebook4->AddPage(itemPanel41, _("Appearance"));

    wxPanel* itemPanel78 = new wxPanel( itemNotebook4, ID_CUSTOM_CONTROL_PROPERTIES_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer79 = new wxBoxSizer(wxVERTICAL);
    itemPanel78->SetSizer(itemBoxSizer79);

    wxBoxSizer* itemBoxSizer80 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer79->Add(itemBoxSizer80, 1, wxGROW|wxALL, 10);
    wxBoxSizer* itemBoxSizer81 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer80->Add(itemBoxSizer81, 1, wxGROW, 5);
    wxBoxSizer* itemBoxSizer82 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer81->Add(itemBoxSizer82, 1, wxGROW, 5);
    wxStaticText* itemStaticText83 = new wxStaticText( itemPanel78, wxID_STATIC, _("&Properties:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer82->Add(itemStaticText83, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemListBox84Strings;
    wxListBox* itemListBox84 = new wxListBox( itemPanel78, ID_CUSTOM_CONTROL_PROPERTIES, wxDefaultPosition, wxSize(200, -1), itemListBox84Strings, wxLB_SINGLE );
    itemListBox84->SetHelpText(_("The control's custom properties."));
    if (wbCustomControlDialog::ShowToolTips())
        itemListBox84->SetToolTip(_("The control's custom properties."));
    itemBoxSizer82->Add(itemListBox84, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer85 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer81->Add(itemBoxSizer85, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT, 5);
    wxButton* itemButton86 = new wxButton( itemPanel78, ID_CUSTOM_CONTROL_ADD_PROPERTY, _("&Add..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton86->SetHelpText(_("Click to add a new custom property."));
    if (wbCustomControlDialog::ShowToolTips())
        itemButton86->SetToolTip(_("Click to add a new custom property."));
    itemBoxSizer85->Add(itemButton86, 0, wxGROW|wxALL, 5);

    wxButton* itemButton87 = new wxButton( itemPanel78, ID_CUSTOM_CONTROL_DELETE_PROPERTY, _("&Delete..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton87->SetHelpText(_("Click to delete the selected custom property."));
    if (wbCustomControlDialog::ShowToolTips())
        itemButton87->SetToolTip(_("Click to delete the selected custom property."));
    itemBoxSizer85->Add(itemButton87, 0, wxGROW|wxALL, 5);

    wxButton* itemButton88 = new wxButton( itemPanel78, ID_CUSTOM_CONTROL_RENAME_PROPERTY, _("&Rename..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton88->SetHelpText(_("Click to rename the selected property."));
    if (wbCustomControlDialog::ShowToolTips())
        itemButton88->SetToolTip(_("Click to rename the selected property."));
    itemBoxSizer85->Add(itemButton88, 0, wxGROW|wxALL, 5);

    itemBoxSizer85->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

#if defined(__NONE__)
    wxButton* itemButton90 = new wxButton( itemPanel78, ID_CUSTOM_CONTROL_UP, _("&Up"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer85->Add(itemButton90, 0, wxGROW|wxALL, 5);
#endif

#if defined(__NONE__)
    wxButton* itemButton91 = new wxButton( itemPanel78, ID_CUSTOM_CONTROL_DOWN, _("&Down"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer85->Add(itemButton91, 0, wxGROW|wxALL, 5);
#endif

    wxBoxSizer* itemBoxSizer92 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer81->Add(itemBoxSizer92, 0, wxGROW, 5);
    wxFlexGridSizer* itemFlexGridSizer93 = new wxFlexGridSizer(2, 2, 0, 0);
    itemBoxSizer92->Add(itemFlexGridSizer93, 0, wxGROW, 5);
    wxBoxSizer* itemBoxSizer94 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer93->Add(itemBoxSizer94, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText95 = new wxStaticText( itemPanel78, ID_CUSTOM_CONTROL_PROP_STATIC, _("Value &type:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer94->Add(itemStaticText95, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemComboBox96Strings;
    itemComboBox96Strings.Add(_("wxString"));
    itemComboBox96Strings.Add(_("wxArrayString"));
    itemComboBox96Strings.Add(_("int"));
    itemComboBox96Strings.Add(_("long"));
    itemComboBox96Strings.Add(_("bool"));
    itemComboBox96Strings.Add(_("float"));
    itemComboBox96Strings.Add(_("double"));
    itemComboBox96Strings.Add(_("wxFont"));
    itemComboBox96Strings.Add(_("wxColour"));
    itemComboBox96Strings.Add(_("wxBitmap"));
    wxComboBox* itemComboBox96 = new wxComboBox( itemPanel78, ID_CUSTOM_CONTROL_TYPE, wxEmptyString, wxDefaultPosition, wxSize(100, -1), itemComboBox96Strings, wxCB_DROPDOWN );
    itemComboBox96->SetHelpText(_("The type of the property, such as wxString."));
    if (wbCustomControlDialog::ShowToolTips())
        itemComboBox96->SetToolTip(_("The type of the property, such as wxString."));
    itemBoxSizer94->Add(itemComboBox96, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer97 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer93->Add(itemBoxSizer97, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText98 = new wxStaticText( itemPanel78, ID_CUSTOM_CONTROL_PROP_STATIC, _("&Default value:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer97->Add(itemStaticText98, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl99 = new wxTextCtrl( itemPanel78, ID_CUSTOM_CONTROL_DEFAULT_VALUE, wxEmptyString, wxDefaultPosition, wxSize(100, -1), 0 );
    itemTextCtrl99->SetHelpText(_("The default value."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl99->SetToolTip(_("The default value."));
    itemBoxSizer97->Add(itemTextCtrl99, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer100 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer93->Add(itemBoxSizer100, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText101 = new wxStaticText( itemPanel78, ID_CUSTOM_CONTROL_PROP_STATIC, _("&Editor:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer100->Add(itemStaticText101, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemComboBox102Strings;
    itemComboBox102Strings.Add(_("default"));
    itemComboBox102Strings.Add(_("string"));
    itemComboBox102Strings.Add(_("multiline"));
    itemComboBox102Strings.Add(_("stringlist"));
    itemComboBox102Strings.Add(_("colour"));
    itemComboBox102Strings.Add(_("font"));
    itemComboBox102Strings.Add(_("image"));
    wxComboBox* itemComboBox102 = new wxComboBox( itemPanel78, ID_CUSTOM_CONTROL_EDITOR, wxEmptyString, wxDefaultPosition, wxSize(100, -1), itemComboBox102Strings, wxCB_READONLY );
    itemComboBox102->SetHelpText(_("The extended editor for the property."));
    if (wbCustomControlDialog::ShowToolTips())
        itemComboBox102->SetToolTip(_("The extended editor for the property."));
    itemBoxSizer100->Add(itemComboBox102, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer103 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer93->Add(itemBoxSizer103, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText104 = new wxStaticText( itemPanel78, ID_CUSTOM_CONTROL_PROP_STATIC, _("&XRC tag:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer103->Add(itemStaticText104, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl105 = new wxTextCtrl( itemPanel78, ID_CUSTOM_CONTROL_XRC_TAG, wxEmptyString, wxDefaultPosition, wxSize(100, -1), 0 );
    itemTextCtrl105->SetHelpText(_("The XRC name of the property."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl105->SetToolTip(_("The XRC name of the property."));
    itemBoxSizer103->Add(itemTextCtrl105, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer106 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer93->Add(itemBoxSizer106, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText107 = new wxStaticText( itemPanel78, ID_CUSTOM_CONTROL_PROP_STATIC, _("&Setter:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer106->Add(itemStaticText107, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl108 = new wxTextCtrl( itemPanel78, ID_CUSTOM_CONTROL_SETTER, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl108->SetHelpText(_("The optional C++ setter function name."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl108->SetToolTip(_("The optional C++ setter function name."));
    itemBoxSizer106->Add(itemTextCtrl108, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer109 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer93->Add(itemBoxSizer109, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText110 = new wxStaticText( itemPanel78, ID_CUSTOM_CONTROL_PROP_STATIC, _("&Getter:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer109->Add(itemStaticText110, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl111 = new wxTextCtrl( itemPanel78, ID_CUSTOM_CONTROL_GETTER, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl111->SetHelpText(_("The optional C++ getter function name. Unused."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl111->SetToolTip(_("The optional C++ getter function name. Unused."));
    itemBoxSizer109->Add(itemTextCtrl111, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer112 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer93->Add(itemBoxSizer112, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5);
    wxStaticText* itemStaticText113 = new wxStaticText( itemPanel78, ID_CUSTOM_CONTROL_PROP_STATIC, _("&Kind:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer112->Add(itemStaticText113, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemChoice114Strings;
    itemChoice114Strings.Add(_("Normal property"));
    itemChoice114Strings.Add(_("Window style"));
    itemChoice114Strings.Add(_("Extra window style"));
    wxChoice* itemChoice114 = new wxChoice( itemPanel78, ID_CUSTOM_CONTROL_PROPERTY_KIND, wxDefaultPosition, wxDefaultSize, itemChoice114Strings, 0 );
    itemChoice114->SetStringSelection(_("Normal property"));
    itemChoice114->SetHelpText(_("Whether a normal property, a window style, or an extra window style."));
    if (wbCustomControlDialog::ShowToolTips())
        itemChoice114->SetToolTip(_("Whether a normal property, a window style, or an extra window style."));
    itemBoxSizer112->Add(itemChoice114, 0, wxALIGN_LEFT|wxALL, 5);

    wxCheckBox* itemCheckBox115 = new wxCheckBox( itemPanel78, ID_CUSTOM_CONTROL_PROP_TRANSLATEABLE, _("Can &translate"), wxDefaultPosition, wxDefaultSize, wxCHK_2STATE );
    itemCheckBox115->SetValue(false);
    itemCheckBox115->SetHelpText(_("Check if this property can be translated (string properties only)."));
    if (wbCustomControlDialog::ShowToolTips())
        itemCheckBox115->SetToolTip(_("Check if this property can be translated (string properties only)."));
    itemFlexGridSizer93->Add(itemCheckBox115, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemFlexGridSizer93->AddGrowableCol(0);

    wxStaticText* itemStaticText116 = new wxStaticText( itemPanel78, ID_CUSTOM_CONTROL_PROP_DESCRIPTION, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer92->Add(itemStaticText116, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl117 = new wxTextCtrl( itemPanel78, ID_CUSTOM_CONTROL_PROPERTY_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxSize(-1, 50), wxTE_MULTILINE|wxTE_RICH );
    itemTextCtrl117->SetHelpText(_("The description for the property. May contain HTML."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl117->SetToolTip(_("The description for the property. May contain HTML."));
    itemBoxSizer92->Add(itemTextCtrl117, 1, wxGROW|wxALL, 5);

    itemNotebook4->AddPage(itemPanel78, _("Properties"));

    wxPanel* itemPanel118 = new wxPanel( itemNotebook4, ID_CUSTOM_CONTROL_ADVANCED_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer119 = new wxBoxSizer(wxVERTICAL);
    itemPanel118->SetSizer(itemBoxSizer119);

    wxBoxSizer* itemBoxSizer120 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer119->Add(itemBoxSizer120, 1, wxGROW|wxALL, 10);
    wxCheckBox* itemCheckBox121 = new wxCheckBox( itemPanel118, ID_CUSTOM_CONTROL_IS_BOOK, _("This control is a book (represented inside DialogBlocks as a notebook)"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox121->SetValue(false);
    itemBoxSizer120->Add(itemCheckBox121, 0, wxALIGN_LEFT|wxALL, 5);

    wxBoxSizer* itemBoxSizer122 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer120->Add(itemBoxSizer122, 0, wxGROW, 5);
    itemBoxSizer122->Add(5, 5, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText124 = new wxStaticText( itemPanel118, wxID_STATIC, _("XRC notebook class name (such as notebookpage):"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer122->Add(itemStaticText124, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxTextCtrl* itemTextCtrl125 = new wxTextCtrl( itemPanel118, ID_CUSTOM_CONTROL_ADVANCED_BOOK_XRC_OBJECT_TAG, wxEmptyString, wxDefaultPosition, wxSize(120, -1), 0 );
    itemBoxSizer122->Add(itemTextCtrl125, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemNotebook4->AddPage(itemPanel118, _("Advanced"));

    wxPanel* itemPanel126 = new wxPanel( itemNotebook4, ID_CUSTOM_CONTROL_EVENT_HANDLERS_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer127 = new wxBoxSizer(wxVERTICAL);
    itemPanel126->SetSizer(itemBoxSizer127);

    wxBoxSizer* itemBoxSizer128 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer127->Add(itemBoxSizer128, 1, wxGROW|wxALL, 10);
    wxBoxSizer* itemBoxSizer129 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer128->Add(itemBoxSizer129, 1, wxGROW, 5);
    wxBoxSizer* itemBoxSizer130 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer129->Add(itemBoxSizer130, 1, wxGROW, 5);
    wxStaticText* itemStaticText131 = new wxStaticText( itemPanel126, wxID_STATIC, _("&Event handlers:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer130->Add(itemStaticText131, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString itemListBox132Strings;
    wxListBox* itemListBox132 = new wxListBox( itemPanel126, ID_CUSTOM_CONTROL_EVENT_HANDLERS, wxDefaultPosition, wxSize(180, -1), itemListBox132Strings, wxLB_SINGLE );
    itemListBox132->SetHelpText(_("The custom event definitions."));
    if (wbCustomControlDialog::ShowToolTips())
        itemListBox132->SetToolTip(_("The custom event definitions."));
    itemBoxSizer130->Add(itemListBox132, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer133 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer129->Add(itemBoxSizer133, 0, wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT, 5);
    wxButton* itemButton134 = new wxButton( itemPanel126, ID_CUSTOM_CONTROL_ADD_EVENT, _("&Add..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton134->SetHelpText(_("Click to add an event definition."));
    if (wbCustomControlDialog::ShowToolTips())
        itemButton134->SetToolTip(_("Click to add an event definition."));
    itemBoxSizer133->Add(itemButton134, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxButton* itemButton135 = new wxButton( itemPanel126, ID_CUSTOM_CONTROL_DELETE_EVENT, _("&Delete..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton135->SetHelpText(_("Click to delete the selected event definition."));
    if (wbCustomControlDialog::ShowToolTips())
        itemButton135->SetToolTip(_("Click to delete the selected event definition."));
    itemBoxSizer133->Add(itemButton135, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxButton* itemButton136 = new wxButton( itemPanel126, ID_CUSTOM_CONTROL_RENAME_EVENT, _("&Rename..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton136->SetHelpText(_("Click to rename the selected event definition."));
    if (wbCustomControlDialog::ShowToolTips())
        itemButton136->SetToolTip(_("Click to rename the selected event definition."));
    itemBoxSizer133->Add(itemButton136, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    itemBoxSizer133->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

#if defined(__NONE__)
    wxButton* itemButton138 = new wxButton( itemPanel126, ID_CUSTOM_CONTROL_EVENT_UP, _("&Up"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer133->Add(itemButton138, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);
#endif

#if defined(__NONE__)
    wxButton* itemButton139 = new wxButton( itemPanel126, ID_CUSTOM_CONTROL_EVENT_DOWN, _("&Down"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer133->Add(itemButton139, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);
#endif

    wxBoxSizer* itemBoxSizer140 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer129->Add(itemBoxSizer140, 1, wxGROW, 5);
    wxBoxSizer* itemBoxSizer141 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer140->Add(itemBoxSizer141, 1, wxGROW|wxALL, 5);
    wxStaticText* itemStaticText142 = new wxStaticText( itemPanel126, ID_CUSTOM_CONTROL_EVENT_STATIC, _("&Event table macro:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer141->Add(itemStaticText142, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl143 = new wxTextCtrl( itemPanel126, ID_CUSTOM_CONTROL_EVENT_MACRO, wxEmptyString, wxDefaultPosition, wxSize(150, -1), 0 );
    itemTextCtrl143->SetHelpText(_("The form of the event table macro, for example EVT_MENU(%ID%, %FUNCTION%)"));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl143->SetToolTip(_("The form of the event table macro, for example EVT_MENU(%ID%, %FUNCTION%)"));
    itemBoxSizer141->Add(itemTextCtrl143, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText144 = new wxStaticText( itemPanel126, ID_CUSTOM_CONTROL_EVENT_STATIC, _("&Event class:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer141->Add(itemStaticText144, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl145 = new wxTextCtrl( itemPanel126, ID_CUSTOM_CONTROL_EVENT_CLASS, wxEmptyString, wxDefaultPosition, wxSize(150, -1), 0 );
    itemTextCtrl145->SetHelpText(_("The event class name, for example wxCommandEvent."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl145->SetToolTip(_("The event class name, for example wxCommandEvent."));
    itemBoxSizer141->Add(itemTextCtrl145, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText146 = new wxStaticText( itemPanel126, ID_CUSTOM_CONTROL_EVENT_STATIC, _("&Default function name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer141->Add(itemStaticText146, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl147 = new wxTextCtrl( itemPanel126, ID_CUSTOM_CONTROL_EVENT_FUNCTION_NAME, wxEmptyString, wxDefaultPosition, wxSize(150, -1), 0 );
    itemTextCtrl147->SetHelpText(_("The handler function name, for example On%IDNAME%Clicked."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl147->SetToolTip(_("The handler function name, for example On%IDNAME%Clicked."));
    itemBoxSizer141->Add(itemTextCtrl147, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText148 = new wxStaticText( itemPanel126, ID_CUSTOM_CONTROL_EVENT_STATIC, _("&Default code:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer141->Add(itemStaticText148, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl149 = new wxTextCtrl( itemPanel126, ID_CUSTOM_CONTROL_DEFAULT_EVENT_CODE, wxEmptyString, wxDefaultPosition, wxSize(180, 40), wxTE_MULTILINE|wxTE_RICH );
    itemTextCtrl149->SetHelpText(_("Default code to be inserted into the handler function."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl149->SetToolTip(_("Default code to be inserted into the handler function."));
    itemBoxSizer141->Add(itemTextCtrl149, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText150 = new wxStaticText( itemPanel126, ID_CUSTOM_CONTROL_EVENT_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer141->Add(itemStaticText150, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxTextCtrl* itemTextCtrl151 = new wxTextCtrl( itemPanel126, ID_CUSTOM_CONTROL_EVENT_HANDLER_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxSize(-1, 40), wxTE_MULTILINE|wxTE_RICH );
    itemTextCtrl151->SetHelpText(_("The event description. May contain HTML."));
    if (wbCustomControlDialog::ShowToolTips())
        itemTextCtrl151->SetToolTip(_("The event description. May contain HTML."));
    itemBoxSizer141->Add(itemTextCtrl151, 1, wxGROW|wxALL, 5);

    itemNotebook4->AddPage(itemPanel126, _("Events"));

    wxPanel* itemPanel152 = new wxPanel( itemNotebook4, ID_PANEL, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    wxBoxSizer* itemBoxSizer153 = new wxBoxSizer(wxVERTICAL);
    itemPanel152->SetSizer(itemBoxSizer153);

    wxBoxSizer* itemBoxSizer154 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer153->Add(itemBoxSizer154, 1, wxGROW|wxALL, 5);
    wxBoxSizer* itemBoxSizer155 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer154->Add(itemBoxSizer155, 0, wxGROW, 5);
    wxStaticText* itemStaticText156 = new wxStaticText( itemPanel152, wxID_STATIC, _("Click on Generate to generate an XRC handler for the current properties.\nSave this code into your library or application, and register with XRC using wxXrc::AddHandler."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer155->Add(itemStaticText156, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer157 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer154->Add(itemBoxSizer157, 1, wxGROW, 5);
    wxBoxSizer* itemBoxSizer158 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer157->Add(itemBoxSizer158, 1, wxGROW, 5);
    wxStaticText* itemStaticText159 = new wxStaticText( itemPanel152, wxID_STATIC, _("&Header:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer158->Add(itemStaticText159, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wbCodeEditorCtrl* itemwbCodeEditorCtrl160 = new wbCodeEditorCtrl( wxT("C++"), itemPanel152, ID_CUSTOM_CONTROL_HEADER, wxEmptyString, wxDefaultPosition, wxSize(100, 100) );
    itemBoxSizer158->Add(itemwbCodeEditorCtrl160, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText161 = new wxStaticText( itemPanel152, wxID_STATIC, _("Implementation:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer158->Add(itemStaticText161, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wbCodeEditorCtrl* itemwbCodeEditorCtrl162 = new wbCodeEditorCtrl( wxT("C++"), itemPanel152, ID_CUSTOM_CONTROL_IMPLEMENTATION, wxEmptyString, wxDefaultPosition, wxSize(100, 100) );
    itemBoxSizer158->Add(itemwbCodeEditorCtrl162, 1, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer163 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer157->Add(itemBoxSizer163, 0, wxALIGN_CENTER_VERTICAL, 5);
    wxButton* itemButton164 = new wxButton( itemPanel152, ID_CUSTOM_CONTROL_GENERATE_HANDLER, _("Generate"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer163->Add(itemButton164, 0, wxGROW|wxALL, 5);

    wxButton* itemButton165 = new wxButton( itemPanel152, ID_CUSTOM_CONTROL_SAVE_H, _("Save &h..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer163->Add(itemButton165, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    wxButton* itemButton166 = new wxButton( itemPanel152, ID_CUSTOM_CONTROL_SAVE_CPP, _("Save &cpp..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer163->Add(itemButton166, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, 5);

    itemNotebook4->AddPage(itemPanel152, _("XRC Handler"));

    itemBoxSizer3->Add(itemNotebook4, 1, wxGROW|wxALL, 5);

    wxStdDialogButtonSizer* itemStdDialogButtonSizer167 = new wxStdDialogButtonSizer;

    itemBoxSizer3->Add(itemStdDialogButtonSizer167, 0, wxGROW|wxALL, 5);
    wxButton* itemButton168 = new wxButton( itemDialog1, wxID_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton168->SetDefault();
    itemStdDialogButtonSizer167->AddButton(itemButton168);

    wxButton* itemButton169 = new wxButton( itemDialog1, wxID_CANCEL, _("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer167->AddButton(itemButton169);

    wxButton* itemButton170 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStdDialogButtonSizer167->AddButton(itemButton170);

    itemStdDialogButtonSizer167->Realize();

    // Set validators
    itemTextCtrl12->SetValidator( wxGenericValidator(& m_definition->m_name) );
    m_baseOnExistingCtrl->SetValidator( wxGenericValidator(& m_definition->m_useExistingBaseClass) );
    m_baseClassNameCtrl->SetValidator( wxGenericValidator(& m_definition->m_baseClass) );
    itemCheckBox22->SetValidator( wxGenericValidator(& m_definition->m_isContainer) );
#if defined(__NONE__)
    itemCheckBox23->SetValidator( wxGenericValidator(& m_definition->m_showInheritedProperties) );
#endif
    itemCheckBox28->SetValidator( wxGenericValidator(& m_definition->m_generateAttachUnknownControl) );
    itemCheckBox29->SetValidator( wxGenericValidator(& m_definition->m_useBaseClassInXRC) );
    itemTextCtrl31->SetValidator( wxGenericValidator(& m_definition->m_description) );
    m_ctorArgsCtrl->SetValidator( wxGenericValidator(& m_definition->m_customArguments) );
    itemTextCtrl38->SetValidator( wxGenericValidator(& m_definition->m_customCtorArguments) );
    itemTextCtrl40->SetValidator( wxGenericValidator(& m_definition->m_includeFilename) );
    itemTextCtrl50->SetValidator( wxGenericValidator(& m_definition->m_imageFilename) );
    itemSpinCtrl56->SetValidator( wxGenericValidator(& m_definition->m_defaultWidth) );
    itemSpinCtrl59->SetValidator( wxGenericValidator(& m_definition->m_defaultHeight) );
    itemChoice62->SetValidator( wxGenericValidator(& m_definition->m_borderStyle) );
    itemColourSwatch65->SetValidator( wxColourSwatchValidator(& m_definition->m_colour) );
    itemChoice70->SetValidator( wxGenericValidator(& m_definition->m_imageHAlignment) );
    itemChoice73->SetValidator( wxGenericValidator(& m_definition->m_imageVAlignment) );
    itemCheckBox74->SetValidator( wxGenericValidator(& m_definition->m_tileImage) );
    itemTextCtrl77->SetValidator( wxGenericValidator(& m_definition->m_label) );
    itemCheckBox121->SetValidator( wxGenericValidator(& m_definition->m_isBook) );
    itemTextCtrl125->SetValidator( wxGenericValidator(& m_definition->m_bookPageClassName) );
////@end wbCustomControlDialog content construction

    if (!m_newDefinition)
    {
        wxTextCtrl* nameCtrl = (wxTextCtrl*) FindWindow( ID_CUSTOM_CONTROL_NAME );
        nameCtrl->SetEditable(false);
    }

    FillProperties();
    // FillBaseClasses();
    FillEvents();

    wxWindow* previewWindow = FindWindow(ID_CUSTOM_CONTROL_IMAGE);
    previewWindow->SetBackgroundColour(*wxWHITE);

    // TODO: find out why this is necessary.
    previewWindow->SetMinSize(previewWindow->GetSize());
    RecreateCustomControlPreview(previewWindow);

    wbCodeEditorCtrl* ctrlHeader = (wbCodeEditorCtrl*) FindWindow(ID_CUSTOM_CONTROL_HEADER);
    ctrlHeader->SetMarginWidth (0, 0);
    ctrlHeader->SetMarginWidth (1, 0);
    ctrlHeader->SetMarginWidth (2, 0);

    wbCodeEditorCtrl* ctrlImplementation = (wbCodeEditorCtrl*) FindWindow(ID_CUSTOM_CONTROL_IMPLEMENTATION);
    ctrlImplementation->SetMarginWidth (0, 0);
    ctrlImplementation->SetMarginWidth (1, 0);
    ctrlImplementation->SetMarginWidth (2, 0);

    wxArrayString baseClasses;
    size_t i;
    for (i = 0; i < wxGetApp().GetElementDescriptions().GetCount(); i++)
    {
        wbElementDescription* descr = wxGetApp().GetElementDescriptions().GetDescription(i);
        if (descr->GetCustomCtrlBase() && !descr->GetCategory().IsEmpty() && descr->GetCategory() != wxT("Custom") && descr->GetCategory() != wxT("Sizers") && descr->GetCategory() != wxT("Managed Windows"))
        {
            baseClasses.Add(descr->GetName());
        }
    }
    baseClasses.Sort();
    m_baseClassNameCtrl->Append(baseClasses);
}

/// Fill property listbox
void wbCustomControlDialog::FillProperties()
{
    wxListBox* propertiesList = (wxListBox*) FindWindow( ID_CUSTOM_CONTROL_PROPERTIES );
    propertiesList->Clear();
    size_t i;
    for (i = 0; i < m_definition->GetProperties().GetCount(); i++)
    {
        wbCustomControlProperty* prop = m_definition->GetProperties().GetProperty(i);
        propertiesList->Append(prop->m_name);
    }
    if (propertiesList->GetCount() > 0)
    {
        propertiesList->SetSelection(0);
        ShowProperty(propertiesList->GetStringSelection());
    }
    else
        m_currentProperty = NULL;
}

/// Fill base classes
void wbCustomControlDialog::FillBaseClasses()
{
    wxComboBox* baseClassList = (wxComboBox*) FindWindow( ID_CUSTOM_CONTROL_BASE_CLASS );
    baseClassList->Clear();

    wxArrayString baseClasses;
    baseClasses.Add(wxT("wxWindow"));
    baseClasses.Add(wxT("wxPanel"));
    baseClasses.Add(wxT("wxScrolledWindow"));
    baseClasses.Add(wxT("wxSplitterWindow"));
    baseClasses.Add(wxT("wxNotebook"));
    baseClasses.Add(wxT("wxGrid"));
    baseClasses.Add(wxT("wxButton"));
    baseClasses.Add(wxT("wxBitmapButton"));
    baseClasses.Add(wxT("wxToggleButton"));
    baseClasses.Add(wxT("wxCheckBox"));
    baseClasses.Add(wxT("wxComboBox"));
    baseClasses.Add(wxT("wxChoice"));
    baseClasses.Add(wxT("wxTextCtrl"));
    baseClasses.Add(wxT("wxSpinButton"));
    baseClasses.Add(wxT("wxSpinCtrl"));
    baseClasses.Add(wxT("wxListBox"));
    baseClasses.Add(wxT("wxListCtrl"));
    baseClasses.Add(wxT("wxTreeCtrl"));
    baseClasses.Add(wxT("wxGauge"));
    baseClasses.Add(wxT("wxSlider"));
    baseClasses.Add(wxT("wxRadioButton"));
    baseClasses.Add(wxT("wxRadioBox"));
    baseClasses.Add(wxT("wxHtmlWindow"));
    baseClasses.Add(wxT("wxStatusBar"));
    baseClasses.Add(wxT("wxToolBar"));

    baseClasses.Add(wxT("wxStaticText"));
    baseClasses.Add(wxT("wxStaticBitmap"));
    baseClasses.Add(wxT("wxStaticLine"));
    baseClasses.Add(wxT("wxStaticBox"));
    baseClasses.Add(wxT("wxDirCtrl"));
    baseClasses.Add(wxT("wxCalendarCtrl"));
    baseClasses.Add(wxT("wxCheckListBox"));
    baseClasses.Add(wxT("wxWizardPage"));
    baseClasses.Add(wxT("wxWizardPageSimple"));


    size_t i;
    for (i = 0; i < baseClasses.GetCount(); i++)
    {
        baseClassList->Append(baseClasses[i]);
    }
}


/// Show named property
void wbCustomControlDialog::ShowProperty(const wxString& propertyName)
{
    if (m_currentProperty)
    {
        TransferCurrentPropertyFromWindow();
    }
    m_currentProperty = m_definition->GetProperties().FindProperty(propertyName);

    if (m_currentProperty)
    {
        SetWindowValidator(ID_CUSTOM_CONTROL_TYPE, wxGenericValidator(& m_currentProperty->m_type));
        SetWindowValidator(ID_CUSTOM_CONTROL_EDITOR, wxGenericValidator(& m_currentProperty->m_editor));
        SetWindowValidator(ID_CUSTOM_CONTROL_XRC_TAG, wxGenericValidator(& m_currentProperty->m_xrcTag));
        SetWindowValidator(ID_CUSTOM_CONTROL_DEFAULT_VALUE, wxGenericValidator(& m_currentProperty->m_defaultValue));
        SetWindowValidator(ID_CUSTOM_CONTROL_SETTER, wxGenericValidator(& m_currentProperty->m_setter));
        SetWindowValidator(ID_CUSTOM_CONTROL_GETTER, wxGenericValidator(& m_currentProperty->m_getter));
        SetWindowValidator(ID_CUSTOM_CONTROL_PROPERTY_DESCRIPTION, wxGenericValidator(& m_currentProperty->m_description));
        SetWindowValidator(ID_CUSTOM_CONTROL_PROPERTY_KIND, wxGenericValidator(& m_currentProperty->m_kind));
        SetWindowValidator(ID_CUSTOM_CONTROL_PROP_TRANSLATEABLE, wxGenericValidator(& m_currentProperty->m_translateable));
    }
    else
    {
        SetWindowValidator(ID_CUSTOM_CONTROL_TYPE, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_EDITOR, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_XRC_TAG, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_DEFAULT_VALUE, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_SETTER, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_GETTER, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_PROPERTY_DESCRIPTION, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_PROPERTY_KIND, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_PROP_TRANSLATEABLE, wxDefaultValidator);
    }

    TransferCurrentPropertyToWindow();
}

/// Save current property values
void wbCustomControlDialog::TransferCurrentPropertyFromWindow()
{
    if (m_currentProperty)
    {
        TransferDataFromWindow(ID_CUSTOM_CONTROL_TYPE);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_EDITOR);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_XRC_TAG);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_DEFAULT_VALUE);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_SETTER);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_GETTER);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_PROPERTY_DESCRIPTION);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_PROPERTY_KIND);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_PROP_TRANSLATEABLE);
    }
}

/// Transfer values to window
void wbCustomControlDialog::TransferCurrentPropertyToWindow()
{
    if (m_currentProperty)
    {
        TransferDataToWindow(ID_CUSTOM_CONTROL_TYPE);
        TransferDataToWindow(ID_CUSTOM_CONTROL_EDITOR);
        TransferDataToWindow(ID_CUSTOM_CONTROL_XRC_TAG);
        TransferDataToWindow(ID_CUSTOM_CONTROL_DEFAULT_VALUE);
        TransferDataToWindow(ID_CUSTOM_CONTROL_SETTER);
        TransferDataToWindow(ID_CUSTOM_CONTROL_GETTER);
        TransferDataToWindow(ID_CUSTOM_CONTROL_PROPERTY_DESCRIPTION);
        TransferDataToWindow(ID_CUSTOM_CONTROL_PROPERTY_KIND);
        TransferDataToWindow(ID_CUSTOM_CONTROL_PROP_TRANSLATEABLE);
    }
}

/// Helper: get validator for id
wxValidator* wbCustomControlDialog::GetWindowValidator(wxWindowID id)
{
    return FindWindow(id)->GetValidator();
}

/// Helper: set validator for id
void wbCustomControlDialog::SetWindowValidator(wxWindowID id, const wxValidator& validator)
{
    FindWindow(id)->SetValidator(validator);
}

/// Helper: transfer data to window using validator
void wbCustomControlDialog::TransferDataToWindow(wxWindowID id)
{
    GetWindowValidator(id)->TransferToWindow();
}

/// Helper: transfer data to window using validator
void wbCustomControlDialog::TransferDataFromWindow(wxWindowID id)
{
    GetWindowValidator(id)->TransferFromWindow();
}

/// Get selected property
wbCustomControlProperty* wbCustomControlDialog::GetSelectedProperty()
{
    wxListBox* propertiesList = (wxListBox*) FindWindow( ID_CUSTOM_CONTROL_PROPERTIES );
    if (propertiesList->GetSelection() > -1)
        return m_definition->GetProperties().FindProperty(propertiesList->GetStringSelection());
    else
        return NULL;
}

/*!
 * Should we show tooltips?
 */

bool wbCustomControlDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbCustomControlDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbCustomControlDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbCustomControlDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbCustomControlDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbCustomControlDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbCustomControlDialog icon retrieval
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbCustomControlDialog::OnOkClick( wxCommandEvent& event )
{
    wxDialog::TransferDataFromWindow();

    wxString caption;
    if (m_newDefinition)
        caption = _("New Custom Class");
    else
        caption = _("Edit Custom Class");

    if (m_definition->m_name.IsEmpty())
    {
        wxMessageBox(_("Please supply a name for this custom class."), caption, wxOK|wxICON_INFORMATION, this);
        return;
    }
#if 0
    if (m_definition->m_baseClass.IsEmpty())
    {
        wxMessageBox(_("Please supply a base class for this custom class."), caption, wxOK|wxICON_INFORMATION, this);
        return;
    }
#endif
    if (m_newDefinition && m_definitions->FindDefinition(m_definition->m_name))
    {
        wxMessageBox(_("Sorry, this class name is already in use. Please supply a unique name."), caption, wxOK|wxICON_INFORMATION, this);
        return;
    }

    // Ensure that the cached event table information is cleared
    wbEventHandlerInfos::MarkDirty(m_definition->m_name);

    EndModal(wxID_OK);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_HELP
 */

void wbCustomControlDialog::OnHelpClick( wxCommandEvent& event )
{
    wxString topic(wxTRANSLATE("Custom control definition dialog"));

    wxGetApp().ShowHelp(topic, this);
}


/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CUSTOM_CONTROL_PROPERTIES
 */

void wbCustomControlDialog::OnCustomControlPropertiesSelected( wxCommandEvent& event )
{
    ShowProperty(event.GetString());
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_ADD_PROPERTY
 */

void wbCustomControlDialog::OnCustomControlAddPropertyClick( wxCommandEvent& event )
{
    wxString name = wxGetTextFromUser(_("Enter the name of the new property:"), _("New property"),
        wxT(""), this);
    if (!name.IsEmpty())
    {
        if (m_definition->GetProperties().FindProperty(name))
        {
            wxMessageBox(_("Sorry, this name is already in use. Please choose another name"), _("New property"),
                wxOK|wxICON_EXCLAMATION, this);
            return;
        }
        wbCustomControlProperty* prop = new wbCustomControlProperty(name);
        m_definition->GetProperties().AddProperty(prop);
        wxListBox* propertiesList = (wxListBox*) FindWindow( ID_CUSTOM_CONTROL_PROPERTIES );
        int pos = propertiesList->Append(name);
        propertiesList->SetSelection(pos);
        ShowProperty(name);
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_DELETE_PROPERTY
 */

void wbCustomControlDialog::OnCustomControlDeletePropertyClick( wxCommandEvent& event )
{
    wbCustomControlProperty* prop = GetSelectedProperty();
    if (prop)
    {
        wxString msg;
        msg.Printf(_("Delete property %s?"), (const wxChar*) prop->m_name);
        if (wxYES == wxMessageBox(msg, _("Delete property"), wxYES_NO|wxICON_QUESTION, this))
        {
            m_definition->GetProperties().RemoveProperty(prop->m_name);
            m_currentProperty = NULL;
            ShowProperty(wxEmptyString);
            FillProperties();
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_DELETE_PROPERTY
 */

void wbCustomControlDialog::OnCustomControlDeletePropertyUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_RENAME_PROPERTY
 */

void wbCustomControlDialog::OnCustomControlRenamePropertyClick( wxCommandEvent& event )
{
    wbCustomControlProperty* prop = GetSelectedProperty();
    if (prop)
    {
        wxString oldName = prop->m_name;
        wxString name = wxGetTextFromUser(_("Enter the new property name:"), _("Rename property"),
            prop->m_name, this);
        if (!name.IsEmpty() && name != prop->m_name)
        {
            if (m_definition->GetProperties().FindProperty(name))
            {
                wxMessageBox(_("Sorry, this name is already in use. Please choose another name"), _("New property"),
                    wxOK|wxICON_EXCLAMATION, this);
                return;
            }
            prop->m_name = name;
            wxListBox* propertiesList = (wxListBox*) FindWindow( ID_CUSTOM_CONTROL_PROPERTIES );
            int pos = propertiesList->FindString(oldName);
            if (pos > -1)
            {
                propertiesList->SetString(pos, name);
            }
            else
            {
                TransferCurrentPropertyFromWindow();
                FillProperties();
            }
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_TYPE
 */

void wbCustomControlDialog::OnCustomControlTypeUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_DEFAULT_VALUE
 */

void wbCustomControlDialog::OnCustomControlDefaultValueUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EDITOR
 */

void wbCustomControlDialog::OnCustomControlEditorUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_XRC_TAG
 */

void wbCustomControlDialog::OnCustomControlXrcTagUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_SETTER
 */

void wbCustomControlDialog::OnCustomControlSetterUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_GETTER
 */

void wbCustomControlDialog::OnCustomControlGetterUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_PROPERTY_DESCRIPTION
 */

void wbCustomControlDialog::OnCustomControlEventHandlerDescriptionUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedEvent() != NULL );
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_STATICTEXT
 */

void wbCustomControlDialog::OnCustomControlPropStaticUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_PROPERTY_KIND
 */

void wbCustomControlDialog::OnCustomControlPropertyKindUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_PROP_TRANSLATEABLE
 */

void wbCustomControlDialog::OnCustomControlPropTranslateableUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}

void wbCustomControlDialog::OnCustomControlColourChanged(wxColourSwatchEvent& event)
{
    //wxWindow* previewWindow = FindWindow(ID_CUSTOM_CONTROL_IMAGE);
    wxColourSwatch* swatch = (wxColourSwatch*) FindWindow(ID_CUSTOM_CONTROL_COLOUR);

    if (m_customCtrl)
    {
        m_customCtrl->SetBackgroundColour(swatch->GetColour());
        m_customCtrl->Refresh();
    }
}

/// Recreate the custom control preview
void wbCustomControlDialog::RecreateCustomControlPreview(wxWindow* parent)
{
    if (m_customCtrl)
        delete m_customCtrl;
    long style = 0;

    if (m_definition->m_borderStyle == wxT("wxNO_BORDER"))
        style |= wxNO_BORDER;
    if (m_definition->m_borderStyle == wxT("wxSIMPLE_BORDER"))
        style |= wxSIMPLE_BORDER;
    if (m_definition->m_borderStyle == wxT("wxSUNKEN_BORDER"))
        style |= wxSUNKEN_BORDER;
    if (m_definition->m_borderStyle == wxT("wxDOUBLE_BORDER"))
        style |= wxDOUBLE_BORDER;
    if (m_definition->m_borderStyle == wxT("wxRAISED_BORDER"))
        style |= wxRAISED_BORDER;

    m_customCtrl = new wbCustomCtrl(parent, -1, wxDefaultPosition, wxDefaultSize, style);
    m_customCtrl->SetDefinition(m_definition);
    m_customCtrl->SetBackgroundColour(heHexStringToColour(m_definition->m_colour));

    PositionCustomControlPreview();
}

void wbCustomControlDialog::PositionCustomControlPreview()
{
    if (m_customCtrl)
    {
        wxWindow* previewWindow = FindWindow(ID_CUSTOM_CONTROL_IMAGE);
        wxSize containerSize = previewWindow->GetClientSize();
        wxSize previewSize = wxSize(m_definition->m_defaultWidth, m_definition->m_defaultHeight);
        if (previewSize.x == -1)
            previewSize.x = 100;
        if (previewSize.y == -1)
            previewSize.y = 25;

        wxPoint pos;
        pos.x = wxMax(0, (containerSize.x - previewSize.x)/2);
        pos.y = wxMax(0, (containerSize.y - previewSize.y)/2);
        m_customCtrl->SetSize(wxRect(pos, previewSize));
    }
}

/// Set the definition object from various controls
void wbCustomControlDialog::SetDefinitionData()
{
    if (m_setting)
        return;

    wxSpinCtrl* heightCtrl = (wxSpinCtrl*) FindWindow(ID_CUSTOM_CONTROL_DEFAULT_HEIGHT);
    wxSpinCtrl* widthCtrl = (wxSpinCtrl*) FindWindow(ID_CUSTOM_CONTROL_DEFAULT_WIDTH);
    wxChoice* choiceCtrl = (wxChoice*) FindWindow(ID_CUSTOM_CONTROL_BORDER_STYLE);
    wxTextCtrl* labelCtrl = (wxTextCtrl*) FindWindow(ID_CUSTOM_CONTROL_LABEL);

    m_definition->m_defaultWidth = widthCtrl->GetValue();
    m_definition->m_defaultHeight = heightCtrl->GetValue();

    m_definition->m_borderStyle = choiceCtrl->GetStringSelection();

    m_definition->m_label = labelCtrl->GetValue();

    // Should really do this for the above too
    TransferDataFromWindow(ID_CUSTOM_CONTROL_IMAGE_VALIGN);
    TransferDataFromWindow(ID_CUSTOM_CONTROL_IMAGE_HALIGN);
    TransferDataFromWindow(ID_CUSTOM_CONTROL_TILE_IMAGE);
}

/*!
 * wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_CUSTOM_CONTROL_DEFAULT_WIDTH
 */

void wbCustomControlDialog::OnCustomControlDefaultWidthUpdated( wxSpinEvent& event )
{
    SetDefinitionData();
    PositionCustomControlPreview();
}

/*!
 * wxEVT_SCROLL_LINEUP event handler for ID_CUSTOM_CONTROL_DEFAULT_WIDTH
 */

void wbCustomControlDialog::OnCustomControlDefaultWidthUp( wxSpinEvent& event )
{
    SetDefinitionData();
    PositionCustomControlPreview();
}

/*!
 * wxEVT_SCROLL_LINEDOWN event handler for ID_CUSTOM_CONTROL_DEFAULT_WIDTH
 */

void wbCustomControlDialog::OnCustomControlDefaultWidthDown( wxSpinEvent& event )
{
    SetDefinitionData();
    PositionCustomControlPreview();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_CUSTOM_CONTROL_DEFAULT_WIDTH
 */

void wbCustomControlDialog::OnCustomControlDefaultWidthTextUpdated( wxCommandEvent& event )
{
    // Prevent infinite recursion since wxSpinCtrl::GetValue causes this
    // to be called again for wxGTK
    static bool s_inFunction = false;
    if (s_inFunction)
        return;

    s_inFunction = true;
    SetDefinitionData();
    PositionCustomControlPreview();
    s_inFunction = false;
}


/*!
 * wxEVT_COMMAND_SPINCTRL_UPDATED event handler for ID_CUSTOM_CONTROL_DEFAULT_HEIGHT
 */

void wbCustomControlDialog::OnCustomControlDefaultHeightUpdated( wxSpinEvent& event )
{
    SetDefinitionData();
    PositionCustomControlPreview();
}

/*!
 * wxEVT_SCROLL_LINEUP event handler for ID_CUSTOM_CONTROL_DEFAULT_HEIGHT
 */

void wbCustomControlDialog::OnCustomControlDefaultHeightUp( wxSpinEvent& event )
{
    SetDefinitionData();
    PositionCustomControlPreview();
}

/*!
 * wxEVT_SCROLL_LINEDOWN event handler for ID_CUSTOM_CONTROL_DEFAULT_HEIGHT
 */

void wbCustomControlDialog::OnCustomControlDefaultHeightDown( wxSpinEvent& event )
{
    SetDefinitionData();
    PositionCustomControlPreview();
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_CUSTOM_CONTROL_DEFAULT_HEIGHT
 */

void wbCustomControlDialog::OnCustomControlDefaultHeightTextUpdated( wxCommandEvent& event )
{
    // Prevent infinite recursion since wxSpinCtrl::GetValue causes this
    // to be called again for wxGTK
    static bool s_inFunction = false;
    if (s_inFunction)
        return;

    s_inFunction = true;
    SetDefinitionData();
    PositionCustomControlPreview();
    s_inFunction = false;
}


/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CUSTOM_CONTROL_BORDER_STYLE
 */

void wbCustomControlDialog::OnCustomControlBorderStyleSelected( wxCommandEvent& event )
{
    SetDefinitionData();
    RecreateCustomControlPreview(FindWindow(ID_CUSTOM_CONTROL_IMAGE));
}


/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_CUSTOM_CONTROL_LABEL
 */

void wbCustomControlDialog::OnCustomControlLabelUpdated( wxCommandEvent& event )
{
    SetDefinitionData();
    if (m_customCtrl)
        m_customCtrl->Refresh();
}


//// EVENTS

/// Fill property listbox
void wbCustomControlDialog::FillEvents()
{
    wxListBox* eventsList = (wxListBox*) FindWindow( ID_CUSTOM_CONTROL_EVENT_HANDLERS );
    eventsList->Clear();
    size_t i;
    for (i = 0; i < m_definition->GetEvents().GetCount(); i++)
    {
        wbCustomControlEvent* event = m_definition->GetEvents().GetEvent(i);
        eventsList->Append(event->m_name);
    }
    if (eventsList->GetCount() > 0)
    {
        eventsList->SetSelection(0);
        ShowEvent(eventsList->GetStringSelection());
    }
    else
        m_currentEvent = NULL;
}

/// Show named property
void wbCustomControlDialog::ShowEvent(const wxString& eventName)
{
    if (m_currentEvent)
    {
        TransferCurrentEventFromWindow();
    }
    m_currentEvent = m_definition->GetEvents().FindEvent(eventName);

    if (m_currentEvent)
    {
        SetWindowValidator(ID_CUSTOM_CONTROL_EVENT_MACRO, wxGenericValidator(& m_currentEvent->m_macro));
        SetWindowValidator(ID_CUSTOM_CONTROL_EVENT_CLASS, wxGenericValidator(& m_currentEvent->m_eventClass));
        SetWindowValidator(ID_CUSTOM_CONTROL_EVENT_FUNCTION_NAME, wxGenericValidator(& m_currentEvent->m_functionName));
        SetWindowValidator(ID_CUSTOM_CONTROL_DEFAULT_EVENT_CODE, wxGenericValidator(& m_currentEvent->m_code));
        SetWindowValidator(ID_CUSTOM_CONTROL_EVENT_HANDLER_DESCRIPTION, wxGenericValidator(& m_currentEvent->m_description));
    }
    else
    {
        SetWindowValidator(ID_CUSTOM_CONTROL_EVENT_MACRO, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_EVENT_CLASS, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_EVENT_FUNCTION_NAME, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_DEFAULT_EVENT_CODE, wxDefaultValidator);
        SetWindowValidator(ID_CUSTOM_CONTROL_EVENT_HANDLER_DESCRIPTION, wxDefaultValidator);
    }

    TransferCurrentEventToWindow();
}

/// Get selected event
wbCustomControlEvent* wbCustomControlDialog::GetSelectedEvent()
{
    wxListBox* eventsList = (wxListBox*) FindWindow( ID_CUSTOM_CONTROL_EVENT_HANDLERS );
    if (eventsList->GetSelection() > -1)
        return m_definition->GetEvents().FindEvent(eventsList->GetStringSelection());
    else
        return NULL;
}

/// Save current event values
void wbCustomControlDialog::TransferCurrentEventFromWindow()
{
    if (m_currentEvent)
    {
        TransferDataFromWindow(ID_CUSTOM_CONTROL_EVENT_MACRO);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_EVENT_CLASS);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_EVENT_FUNCTION_NAME);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_DEFAULT_EVENT_CODE);
        TransferDataFromWindow(ID_CUSTOM_CONTROL_EVENT_HANDLER_DESCRIPTION);
    }
}

/// Transfer values to window
void wbCustomControlDialog::TransferCurrentEventToWindow()
{
    if (m_currentEvent)
    {
        TransferDataToWindow(ID_CUSTOM_CONTROL_EVENT_MACRO);
        TransferDataToWindow(ID_CUSTOM_CONTROL_EVENT_CLASS);
        TransferDataToWindow(ID_CUSTOM_CONTROL_EVENT_FUNCTION_NAME);
        TransferDataToWindow(ID_CUSTOM_CONTROL_DEFAULT_EVENT_CODE);
        TransferDataToWindow(ID_CUSTOM_CONTROL_EVENT_HANDLER_DESCRIPTION);
    }
}
/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_ADD_EVENT
 */

void wbCustomControlDialog::OnCustomControlAddEventClick( wxCommandEvent& event )
{
    wxString name = wxGetTextFromUser(_("Enter the name of the new event:"), _("New property"),
        wxT(""), this);
    if (!name.IsEmpty())
    {
        if (m_definition->GetEvents().FindEvent(name))
        {
            wxMessageBox(_("Sorry, this event is already in use. Please choose another name"), _("New event"),
                wxOK|wxICON_EXCLAMATION, this);
            return;
        }
        wbCustomControlEvent* def = new wbCustomControlEvent(name);
        m_definition->GetEvents().AddEvent(def);
        wxListBox* eventsList = (wxListBox*) FindWindow( ID_CUSTOM_CONTROL_EVENT_HANDLERS );
        int pos = eventsList->Append(name);
        eventsList->SetSelection(pos);
        ShowEvent(name);
    }
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_DELETE_EVENT
 */

void wbCustomControlDialog::OnCustomControlDeleteEventClick( wxCommandEvent& event )
{
    wbCustomControlEvent* def = GetSelectedEvent();
    if (def)
    {
        wxString msg;
        msg.Printf(_("Delete event %s?"), (const wxChar*) def->m_name);
        if (wxYES == wxMessageBox(msg, _("Delete event"), wxYES_NO|wxICON_QUESTION, this))
        {
            m_definition->GetEvents().RemoveEvent(def->m_name);
            m_currentEvent = NULL;
            ShowEvent(wxEmptyString);
            FillEvents();
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_DELETE_EVENT
 */

void wbCustomControlDialog::OnCustomControlDeleteEventUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedEvent() != NULL );
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_RENAME_EVENT
 */

void wbCustomControlDialog::OnCustomControlRenameEventClick( wxCommandEvent& event )
{
    wbCustomControlEvent* def = GetSelectedEvent();
    if (def)
    {
        wxString oldName = def->m_name;
        wxString name = wxGetTextFromUser(_("Enter the new event name:"), _("Rename event"),
            def->m_name, this);
        if (!name.IsEmpty() && name != def->m_name)
        {
            if (m_definition->GetEvents().FindEvent(name))
            {
                wxMessageBox(_("Sorry, this name is already in use. Please choose another name"), _("New event"),
                    wxOK|wxICON_EXCLAMATION, this);
                return;
            }
            def->m_name = name;
            wxListBox* eventsList = (wxListBox*) FindWindow( ID_CUSTOM_CONTROL_EVENT_HANDLERS );
            int pos = eventsList->FindString(oldName);
            if (pos > -1)
            {
                eventsList->SetString(pos, name);
            }
            else
            {
                TransferCurrentEventFromWindow();
                FillEvents();
            }
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_RENAME_EVENT
 */

void wbCustomControlDialog::OnCustomControlRenameEventUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedEvent() != NULL );
}

#if 0
/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_EVENT_UP
 */

void wbCustomControlDialog::OnCustomControlEventUpClick( wxCommandEvent& event )
{
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_UP
 */

void wbCustomControlDialog::OnCustomControlEventUpUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedEvent() != NULL );
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_EVENT_DOWN
 */

void wbCustomControlDialog::OnCustomControlEventDownClick( wxCommandEvent& event )
{
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_DOWN
 */

void wbCustomControlDialog::OnCustomControlEventDownUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedEvent() != NULL );
}
#endif

/*!
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_CUSTOM_CONTROL_EVENT_HANDLERS
 */

void wbCustomControlDialog::OnCustomControlEventHandlersSelected( wxCommandEvent& event )
{
    ShowEvent(event.GetString());
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_RENAME_PROPERTY
 */

void wbCustomControlDialog::OnCustomControlRenamePropertyUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}

#if 0

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_UP
 */

void wbCustomControlDialog::OnCustomControlUpClick( wxCommandEvent& event )
{
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_UP
 */

void wbCustomControlDialog::OnCustomControlUpUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_DOWN
 */

void wbCustomControlDialog::OnCustomControlDownClick( wxCommandEvent& event )
{
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_DOWN
 */

void wbCustomControlDialog::OnCustomControlDownUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}
#endif

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_PROPERTY_DESCRIPTION
 */

void wbCustomControlDialog::OnCustomControlPropertyDescriptionUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedProperty() != NULL );
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_MACRO
 */

void wbCustomControlDialog::OnCustomControlEventMacroUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedEvent() != NULL );
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_CLASS
 */

void wbCustomControlDialog::OnCustomControlEventClassUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedEvent() != NULL );
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_FUNCTION_NAME
 */

void wbCustomControlDialog::OnCustomControlEventFunctionNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedEvent() != NULL );
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_DEFAULT_EVENT_CODE
 */

void wbCustomControlDialog::OnCustomControlDefaultEventCodeUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedEvent() != NULL );
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_EVENT_STATIC
 */

void wbCustomControlDialog::OnCustomControlEventStaticUpdate( wxUpdateUIEvent& event )
{
    event.Enable( GetSelectedEvent() != NULL );
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_IMAGE_BROWSE
 */

void wbCustomControlDialog::OnCustomControlImageBrowseClick( wxCommandEvent& event )
{
    m_definition->m_couldNotLoad = false;

    wxTextCtrl* textCtrl = (wxTextCtrl*) FindWindow(ID_CUSTOM_CONTROL_IMAGE_FILENAME);

    wxString filename = textCtrl->GetValue();
    wxString defaultDir = wxPathOnly(filename);
    wxString defaultFilename = wxFileNameFromPath(filename);

    wxString msg = _("Choose an image.");
    wxFileDialog dialog(this,
        msg, defaultDir, defaultFilename, wxT("GIF files (*.gif)|*.gif|JPEG files (*.jpg)|*.jpg|PNG files (*.png)|*.png|XPM files (*.xpm)|*.xpm|All files (*.*)|*.*"));
    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();
        if (!filename.IsEmpty())
        {
            textCtrl->SetValue(filename);
            m_definition->m_imageFilename = filename;
            m_definition->LoadImage(true);
            m_customCtrl->Refresh();
        }
    }
}


/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CUSTOM_CONTROL_IMAGE_HALIGN
 */

void wbCustomControlDialog::OnCustomControlImageHalignSelected( wxCommandEvent& event )
{
    SetDefinitionData();
    m_customCtrl->Refresh();
}


/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_CUSTOM_CONTROL_IMAGE_VALIGN
 */

void wbCustomControlDialog::OnCustomControlImageValignSelected( wxCommandEvent& event )
{
    SetDefinitionData();
    m_customCtrl->Refresh();
}


/*!
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_CUSTOM_CONTROL_TILE_IMAGE
 */

void wbCustomControlDialog::OnCustomControlTileImageClick( wxCommandEvent& event )
{
    SetDefinitionData();
    m_customCtrl->Refresh();
}

/// Generate the .H code
void wbCustomControlDialog::GenerateXRCHandlerH()
{
    wxString handlerName = m_definition->m_name + wxT("XmlHandler");

    wxString str;

    str << wxT("/////////////////////////////////////////////////////////////////////////////\n");
    str << wxT("// Name:        \n");
    str << wxT("// Purpose:     XML resource handler for ") << m_definition->m_name << wxT("\n");
    str << wxT("// Author:      \n");
    str << wxT("// Created:     ") << wxDateTime::Now().FormatDate() << wxT("\n");
    str << wxT("// RCS-ID:      $Id: wbcustomcontroldlg.cpp,v 1.13 2007/11/15 06:53:22 anthemion Exp $\n");
    str << wxT("// Copyright:   \n");
    str << wxT("// Licence:     \n");
    str << wxT("/////////////////////////////////////////////////////////////////////////////\n\n");

    str << wxT("#include \"wx/xrc/xmlres.h\"\n\n");

    str << wxT("class WXDLLIMPEXP_XRC ") << handlerName << wxT(": public wxXmlResourceHandler\n");
    str << wxT("{\n");
    str << wxT("DECLARE_DYNAMIC_CLASS(") << handlerName << wxT(")\n");
    str << wxT("public:\n");
    str << wxT("    ") << handlerName << wxT("();\n");
    str << wxT("    virtual wxObject *DoCreateResource();\n");
    str << wxT("    virtual bool CanHandle(wxXmlNode *node);\n");
    str << wxT("};\n");

    wbCodeEditorCtrl* ctrl = (wbCodeEditorCtrl*) FindWindow(ID_CUSTOM_CONTROL_HEADER);
    ctrl->SetValue(str);
}

/// Generate the .CPP code
void wbCustomControlDialog::GenerateXRCHandlerCPP()
{
    wxString handlerName = m_definition->m_name + wxT("XmlHandler");

    wxString str;

    str << wxT("/////////////////////////////////////////////////////////////////////////////\n");
    str << wxT("// Name:        \n");
    str << wxT("// Purpose:     XML resource handler for ") << m_definition->m_name << wxT("\n");
    str << wxT("// Author:      \n");
    str << wxT("// Created:     ") << wxDateTime::Now().FormatDate() << wxT("\n");
    str << wxT("// Copyright:   \n");
    str << wxT("// Licence:     \n");
    str << wxT("/////////////////////////////////////////////////////////////////////////////\n\n");

    str << wxT("// For compilers that support precompilation, includes \"wx.h\".\n");
    str << wxT("#include \"wx/wxprec.h\"\n\n");

    str << wxT("#ifdef __BORLANDC__\n");
    str << wxT("    #pragma hdrstop\n");
    str << wxT("#endif\n\n");

    str << wxT("// TODO: add the correct header for this handler\n");
    str << wxT("#include \"xh_???.h\"\n");
    if (!m_definition->m_includeFilename.IsEmpty())
        str << wxT("#include \"") << m_definition->m_includeFilename << wxT("\"\n");

    str << wxT("\n");
    str << wxT("IMPLEMENT_DYNAMIC_CLASS(") << handlerName << wxT(", wxXmlResourceHandler)\n\n");

    str << handlerName << wxT("::") << handlerName << wxT("()\n");
    str << wxT(": wxXmlResourceHandler()\n");
    str << wxT("{\n");

    // Add styles

    size_t i;
    for (i = 0; i < m_definition->GetProperties().GetCount(); i++)
    {
        wbCustomControlProperty* propDefinition = m_definition->GetProperties().GetProperty(i);

        if (propDefinition->m_kind == wbCustomControlPropertyStyle || propDefinition->m_kind == wbCustomControlPropertyExtraStyle)
        {
            str << wxT("    XRC_ADD_STYLE(") << propDefinition->m_name << wxT(");\n");
        }
    }

    str << wxT("    AddWindowStyles();\n");
    str << wxT("}\n\n");

    str << wxT("wxObject *") << handlerName << wxT("::DoCreateResource()\n");
    str << wxT("{\n");
    str << wxT("    XRC_MAKE_INSTANCE(control, ") << m_definition->m_name << wxT(")\n\n");

    wxString args = wxT("%PARENT%, %ID%, %SIZE%, %POSITION%, %STYLE%, wxDefaultValidator, %IDNAME%");
    if (!m_definition->m_customArguments.IsEmpty())
        args = m_definition->m_customArguments;

    args.Replace(wxT("%PARENT%"), wxT("m_parentAsWindow"));
    args.Replace(wxT("%IDENTIFIER%"), wxT("GetID()"));
    args.Replace(wxT("%ID%"), wxT("GetID()"));
    args.Replace(wxT("%POSITION%"), wxT("GetPosition()"));
    args.Replace(wxT("%SIZE%"), wxT("GetSize()"));
    args.Replace(wxT("%STYLE%"), wxT("GetStyle()"));
    args.Replace(wxT("%IDNAME%"), wxT("GetName()"));

    str << wxT("    control->Create(") << args << wxT(");\n");

    // Add properties

    for (i = 0; i < m_definition->GetProperties().GetCount(); i++)
    {
        wbCustomControlProperty* propDefinition = m_definition->GetProperties().GetProperty(i);

        if (propDefinition->m_kind == wbCustomControlPropertyNormal && !propDefinition->m_xrcTag.IsEmpty() && !propDefinition->m_setter.IsEmpty())
        {
            wxString extractor = wxT("GetText(%NAME%)");
            if (propDefinition->m_type == wxT("bool"))
                extractor = wxT("GetBool(%NAME%)");
            else if (propDefinition->m_type == wxT("float") || propDefinition->m_type == wxT("double"))
                extractor = wxT("wxAtof(GetText(%NAME%))");
            else if (propDefinition->m_type == wxT("long") || propDefinition->m_type == wxT("int"))
                extractor = wxT("GetLong(%NAME%)");

            extractor.Replace(wxT("%NAME%"), wxString(wxT("wxT(\"")) + propDefinition->m_xrcTag + wxT("\")"));
            str << wxT("    if (HasParam(wxT(\"") << propDefinition->m_xrcTag << wxT("\")))\n");
            str << wxT("        control->") << propDefinition->m_setter << wxT("(") + extractor + wxT(");\n");
        }
    }
    str << wxT("\n");
    str << wxT("    SetupWindow(control);\n\n");

    str << wxT("    return control;\n");
    str << wxT("}\n\n");

    str << wxT("bool ") << handlerName << wxT("::CanHandle(wxXmlNode *node)\n");
    str << wxT("{\n");
    str << wxT("    return IsOfClass(node, wxT(\"") << m_definition->m_name << wxT("\"));\n");
    str << wxT("}\n");

    wbCodeEditorCtrl* ctrl = (wbCodeEditorCtrl*) FindWindow(ID_CUSTOM_CONTROL_IMPLEMENTATION);
    ctrl->SetValue(str);
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_GENERATE_HANDLER
 */

void wbCustomControlDialog::OnCustomControlGenerateHandlerClick( wxCommandEvent& event )
{
    wxDialog::TransferDataFromWindow();

    GenerateXRCHandlerH();
    GenerateXRCHandlerCPP();
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_SAVE_H
 */

void wbCustomControlDialog::OnCustomControlSaveHClick( wxCommandEvent& event )
{
    wbCodeEditorCtrl* ctrl = (wbCodeEditorCtrl*) FindWindow(ID_CUSTOM_CONTROL_HEADER);

    wxString filename = wxT("");
    wxString defaultDir = wxT("");
    wxString defaultFilename = wxFileNameFromPath(filename);

    wxString msg = _("Choose a file for the header.");
    wxFileDialog dialog(this,
        msg, defaultDir, defaultFilename, _("Header files (*.h)|*.h|All files (*.*)|*.*"),
        wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();
        if (!filename.IsEmpty())
        {
            ctrl->SaveFile(filename);
        }
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_CUSTOM_CONTROL_SAVE_CPP
 */

void wbCustomControlDialog::OnCustomControlSaveCppClick( wxCommandEvent& event )
{
    wbCodeEditorCtrl* ctrl = (wbCodeEditorCtrl*) FindWindow(ID_CUSTOM_CONTROL_IMPLEMENTATION);

    wxString filename = wxT("");
    wxString defaultDir = wxT("");
    wxString defaultFilename = wxFileNameFromPath(filename);

    wxString msg = _("Choose a file for the implementation.");
    wxFileDialog dialog(this,
        msg, defaultDir, defaultFilename, _("C++ files (*.cpp)|*.cpp|All files (*.*)|*.*"),
        wxFD_SAVE|wxFD_OVERWRITE_PROMPT);
    if (dialog.ShowModal() == wxID_OK)
    {
        filename = dialog.GetPath();
        if (!filename.IsEmpty())
        {
            ctrl->SaveFile(filename);
        }
    }
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_CUSTOM_CONTROL_BASE_CLASS
 */

void wbCustomControlDialog::OnCustomControlBaseClassUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_baseOnExistingCtrl->GetValue());
}

/*!
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_CUSTOM_CONTROL_USE_ACTUAL_BASE_CONTROL
 */

void wbCustomControlDialog::OnCustomControlUseActualBaseControlClick( wxCommandEvent& event )
{
    if (event.IsChecked())
        OnCustomControlBaseClassSelected(event);
    else
        m_ctorArgsCtrl->SetValue(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%"));
}

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_CUSTOM_CONTROL_BASE_CLASS
 */

void wbCustomControlDialog::OnCustomControlBaseClassSelected( wxCommandEvent& WXUNUSED(event) )
{
    wxString sel = m_baseClassNameCtrl->GetStringSelection();
    if (!sel.IsEmpty())
    {
        wbElementDescription* descr = wxGetApp().GetElementDescriptions().FindDescription(sel);
        if (descr)
        {
            wxString args = descr->GetDefaultArgs();
            if (!args.IsEmpty())
            {
                m_ctorArgsCtrl->SetValue(args);
            }
        }
    }
}

