/////////////////////////////////////////////////////////////////////////////
// Name:        richtextmediapropertiespage.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/11/2013 16:34:10
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
#include "wx/imaglist.h"
////@end includes

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtextmediapropertiespage.h"
#include "wx/richtext/richtextformatdlg.h"
#include "language/encodings.h"

////@begin XPM images
////@end XPM images


/*
 * wxRichTextMediaPropertiesPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextMediaPropertiesPage, wxRichTextDialogPage )

IMPLEMENT_HELP_PROVISION(wxRichTextMediaPropertiesPage)

wxRichTextSpecialObjectTemplates* wxRichTextMediaPropertiesPage::sm_templates = NULL;

/*
 * wxRichTextMediaPropertiesPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextMediaPropertiesPage, wxRichTextDialogPage )

////@begin wxRichTextMediaPropertiesPage event table entries
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_MEDIA_KIND, wxRichTextMediaPropertiesPage::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_FILENAME, wxRichTextMediaPropertiesPage::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_POSTER_FILENAME, wxRichTextMediaPropertiesPage::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_TITLE, wxRichTextMediaPropertiesPage::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_ALTTEXT, wxRichTextMediaPropertiesPage::OnUpdateEnableIfWritable )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIES_SHOW_CONTROLS, wxRichTextMediaPropertiesPage::OnUpdateEnableIfWritable )
    EVT_LISTBOX( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LIST, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackListSelected )
    EVT_BUTTON( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_ADD, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackAddClick )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_ADD, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackAddUpdate )
    EVT_BUTTON( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DELETE, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackDeleteClick )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DELETE, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackDeleteUpdate )
    EVT_BUTTON( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_CLEAR, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackClearClick )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_CLEAR, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackClearUpdate )
    EVT_COMBOBOX( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_KIND, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackKindSelected )
    EVT_TEXT( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_KIND, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackKindUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_KIND, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackKindUpdate )
    EVT_COMBOBOX( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_FILENAME, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackFilenameSelected )
    EVT_TEXT( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_FILENAME, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackFilenameUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_FILENAME, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackFilenameUpdate )
    EVT_COMBOBOX( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LANG, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackLangSelected )
    EVT_TEXT( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LANG, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackLangUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LANG, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackLangUpdate )
    EVT_TEXT( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LABEL, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackLabelTextUpdated )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LABEL, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackLabelUpdate )
    EVT_UPDATE_UI( ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DEFAULT, wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackDefaultUpdate )
////@end wxRichTextMediaPropertiesPage event table entries

END_EVENT_TABLE()


/*
 * wxRichTextMediaPropertiesPage constructors
 */

wxRichTextMediaPropertiesPage::wxRichTextMediaPropertiesPage()
{
    Init();
}

wxRichTextMediaPropertiesPage::wxRichTextMediaPropertiesPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*
 * wxRichTextMediaPropertiesPage creator
 */

bool wxRichTextMediaPropertiesPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin wxRichTextMediaPropertiesPage creation
    SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxRichTextDialogPage::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wxRichTextMediaPropertiesPage creation
    return true;
}


/*
 * wxRichTextMediaPropertiesPage destructor
 */

wxRichTextMediaPropertiesPage::~wxRichTextMediaPropertiesPage()
{
////@begin wxRichTextMediaPropertiesPage destruction
////@end wxRichTextMediaPropertiesPage destruction
}


/*
 * Member initialisation
 */

void wxRichTextMediaPropertiesPage::Init()
{
    m_readOnly = false;
    m_currentTrack = -1;

////@begin wxRichTextMediaPropertiesPage member initialisation
    m_staticTOCHeader = NULL;
    m_mediaKindCtrl = NULL;
    m_filesCtrl = NULL;
    m_posterFileCtrl = NULL;
    m_altTextCtrl = NULL;
    m_mediaTypeCtrl = NULL;
    m_trackListBox = NULL;
    m_trackKindCtrl = NULL;
    m_trackFileCtrl = NULL;
    m_trackLanguageCtrl = NULL;
    m_trackLabelCtrl = NULL;
    m_trackDefaultCtrl = NULL;
////@end wxRichTextMediaPropertiesPage member initialisation
}


/*
 * Control creation for wxRichTextMediaPropertiesPage
 */

void wxRichTextMediaPropertiesPage::CreateControls()
{    
////@begin wxRichTextMediaPropertiesPage content construction
    wxRichTextMediaPropertiesPage* itemRichTextDialogPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemRichTextDialogPage1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_staticTOCHeader = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(m_staticTOCHeader, 0, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Media properties"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText5->SetFont(wxFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetPointSize(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetFamily(), wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT).GetStyle(), wxFONTWEIGHT_BOLD, false, wxT("")));
    m_staticTOCHeader->Add(itemStaticText5, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine6 = new wxStaticLine( itemRichTextDialogPage1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_staticTOCHeader->Add(itemStaticLine6, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText7 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("These media properties will only show in some export formats and will not have an effect within the editor."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText7->Wrap(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(233, -1)).x);
    itemBoxSizer3->Add(itemStaticText7, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxNotebook* itemNotebook8 = new wxNotebook( itemRichTextDialogPage1, ID_RICHTEXTMEDIAPROPERTIESPAGE_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxBK_DEFAULT );

    wxPanel* itemPanel9 = new wxPanel( itemNotebook8, ID_RICHTEXTMEDIAPROPERTIESPAGE_GENERAL_TAB, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    itemPanel9->SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxVERTICAL);
    itemPanel9->SetSizer(itemBoxSizer10);

    wxFlexGridSizer* itemFlexGridSizer11 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer10->Add(itemFlexGridSizer11, 0, wxGROW, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);
    wxStaticText* itemStaticText12 = new wxStaticText( itemPanel9, wxID_STATIC, _("&Media kind:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText12, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    wxArrayString m_mediaKindCtrlStrings;
    m_mediaKindCtrl = new wxComboBox( itemPanel9, ID_RICHTEXTMEDIAPROPERTIES_MEDIA_KIND, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_mediaKindCtrlStrings, wxCB_READONLY );
    m_mediaKindCtrl->SetHelpText(_("The kind of media."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        m_mediaKindCtrl->SetToolTip(_("The kind of media."));
    itemFlexGridSizer11->Add(m_mediaKindCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    wxStaticText* itemStaticText14 = new wxStaticText( itemPanel9, wxID_STATIC, _("&File name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText14, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    wxArrayString m_filesCtrlStrings;
    m_filesCtrl = new wxComboBox( itemPanel9, ID_RICHTEXTMEDIAPROPERTIES_FILENAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel9, wxSize(133, -1)), m_filesCtrlStrings, wxCB_DROPDOWN );
    m_filesCtrl->SetHelpText(_("The media file name."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        m_filesCtrl->SetToolTip(_("The media file name."));
    itemFlexGridSizer11->Add(m_filesCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    wxStaticText* itemStaticText16 = new wxStaticText( itemPanel9, wxID_STATIC, _("&Poster file name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText16, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    wxArrayString m_posterFileCtrlStrings;
    m_posterFileCtrl = new wxComboBox( itemPanel9, ID_RICHTEXTMEDIAPROPERTIES_POSTER_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_posterFileCtrlStrings, wxCB_DROPDOWN );
    m_posterFileCtrl->SetHelpText(_("An optional image to show the first frame of a video."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        m_posterFileCtrl->SetToolTip(_("An optional image to show the first frame of a video."));
    itemFlexGridSizer11->Add(m_posterFileCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    wxStaticText* itemStaticText18 = new wxStaticText( itemPanel9, wxID_STATIC, _("&Title:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText18, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    wxTextCtrl* itemTextCtrl19 = new wxTextCtrl( itemPanel9, ID_RICHTEXTMEDIAPROPERTIES_TITLE, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    itemTextCtrl19->SetHelpText(_("The media object title."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        itemTextCtrl19->SetToolTip(_("The media object title."));
    itemFlexGridSizer11->Add(itemTextCtrl19, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    wxStaticText* itemStaticText20 = new wxStaticText( itemPanel9, wxID_STATIC, _("&Fallback text:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText20, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    m_altTextCtrl = new wxTextCtrl( itemPanel9, ID_RICHTEXTMEDIAPROPERTIES_ALTTEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel9, wxSize(133, -1)), 0 );
    m_altTextCtrl->SetHelpText(_("Optional fallback text for readers that do not support media."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        m_altTextCtrl->SetToolTip(_("Optional fallback text for readers that do not support media."));
    itemFlexGridSizer11->Add(m_altTextCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    wxStaticText* itemStaticText22 = new wxStaticText( itemPanel9, wxID_STATIC, _("Media &type:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer11->Add(itemStaticText22, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    wxArrayString m_mediaTypeCtrlStrings;
    m_mediaTypeCtrl = new wxComboBox( itemPanel9, ID_RICHTEXTMEDIAPROPERTIES_MEDIA_TYPE, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_mediaTypeCtrlStrings, wxCB_DROPDOWN );
    m_mediaTypeCtrl->SetHelpText(_("Identifies the file type."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        m_mediaTypeCtrl->SetToolTip(_("Identifies the file type."));
    itemFlexGridSizer11->Add(m_mediaTypeCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    itemFlexGridSizer11->Add(wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel9, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer11->Add(itemBoxSizer25, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);
    wxCheckBox* itemCheckBox26 = new wxCheckBox( itemPanel9, ID_RICHTEXTMEDIAPROPERTIES_SHOW_CONTROLS, _("Show c&ontrols"), wxDefaultPosition, wxDefaultSize, 0 );
    itemCheckBox26->SetValue(false);
    itemCheckBox26->SetHelpText(_("Check to show the media controls."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        itemCheckBox26->SetToolTip(_("Check to show the media controls."));
    itemBoxSizer25->Add(itemCheckBox26, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel9, wxSize(3, -1)).x);

    itemFlexGridSizer11->AddGrowableCol(1);

    itemNotebook8->AddPage(itemPanel9, _("General"));

    wxPanel* itemPanel27 = new wxPanel( itemNotebook8, ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACKS_TAB, wxDefaultPosition, wxDefaultSize, wxNO_BORDER|wxTAB_TRAVERSAL );
    itemPanel27->SetExtraStyle(wxWS_EX_VALIDATE_RECURSIVELY);
    wxBoxSizer* itemBoxSizer28 = new wxBoxSizer(wxVERTICAL);
    itemPanel27->SetSizer(itemBoxSizer28);

    wxStaticText* itemStaticText29 = new wxStaticText( itemPanel27, wxID_STATIC, _("&Tracks:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer28->Add(itemStaticText29, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer30 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer28->Add(itemBoxSizer30, 1, wxGROW, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);
    wxArrayString m_trackListBoxStrings;
    m_trackListBox = new wxListBox( itemPanel27, ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LIST, wxDefaultPosition, wxDefaultSize, m_trackListBoxStrings, wxLB_SINGLE );
    m_trackListBox->SetHelpText(_("The list of tracks for this media object."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        m_trackListBox->SetToolTip(_("The list of tracks for this media object."));
    itemBoxSizer30->Add(m_trackListBox, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer32 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer30->Add(itemBoxSizer32, 0, wxALIGN_TOP, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);
    wxButton* itemButton33 = new wxButton( itemPanel27, ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_ADD, _("&Add"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton33->SetHelpText(_("Adds a new item."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        itemButton33->SetToolTip(_("Adds a new item."));
    itemBoxSizer32->Add(itemButton33, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxButton* itemButton34 = new wxButton( itemPanel27, ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DELETE, _("&Delete"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton34->SetHelpText(_("Deletes the selected item."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        itemButton34->SetToolTip(_("Deletes the selected item."));
    itemBoxSizer32->Add(itemButton34, 0, wxGROW|wxLEFT|wxRIGHT|wxBOTTOM, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxButton* itemButton35 = new wxButton( itemPanel27, ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_CLEAR, _("Clea&r All"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton35->SetHelpText(_("Deletes all items."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        itemButton35->SetToolTip(_("Deletes all items."));
    itemBoxSizer32->Add(itemButton35, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer36 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer28->Add(itemFlexGridSizer36, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);
    wxStaticText* itemStaticText37 = new wxStaticText( itemPanel27, wxID_STATIC, _("&Kind:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer36->Add(itemStaticText37, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxArrayString m_trackKindCtrlStrings;
    m_trackKindCtrl = new wxComboBox( itemPanel27, ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_KIND, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_trackKindCtrlStrings, wxCB_DROPDOWN );
    m_trackKindCtrl->SetHelpText(_("The kind of track."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        m_trackKindCtrl->SetToolTip(_("The kind of track."));
    itemFlexGridSizer36->Add(m_trackKindCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxStaticText* itemStaticText39 = new wxStaticText( itemPanel27, wxID_STATIC, _("&File name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer36->Add(itemStaticText39, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxArrayString m_trackFileCtrlStrings;
    m_trackFileCtrl = new wxComboBox( itemPanel27, ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_FILENAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_trackFileCtrlStrings, wxCB_DROPDOWN );
    m_trackFileCtrl->SetHelpText(_("The track file name."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        m_trackFileCtrl->SetToolTip(_("The track file name."));
    itemFlexGridSizer36->Add(m_trackFileCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxStaticText* itemStaticText41 = new wxStaticText( itemPanel27, wxID_STATIC, _("&Language:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer36->Add(itemStaticText41, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxArrayString m_trackLanguageCtrlStrings;
    m_trackLanguageCtrl = new wxComboBox( itemPanel27, ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LANG, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_trackLanguageCtrlStrings, wxCB_DROPDOWN );
    m_trackLanguageCtrl->SetHelpText(_("The track language."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        m_trackLanguageCtrl->SetToolTip(_("The track language."));
    itemFlexGridSizer36->Add(m_trackLanguageCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    wxStaticText* itemStaticText43 = new wxStaticText( itemPanel27, wxID_STATIC, _("&Label:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer36->Add(itemStaticText43, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    m_trackLabelCtrl = new wxTextCtrl( itemPanel27, ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LABEL, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_trackLabelCtrl->SetHelpText(_("A label for the track."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        m_trackLabelCtrl->SetToolTip(_("A label for the track."));
    itemFlexGridSizer36->Add(m_trackLabelCtrl, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    itemFlexGridSizer36->Add(wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel27, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    m_trackDefaultCtrl = new wxCheckBox( itemPanel27, ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DEFAULT, _("&Default"), wxDefaultPosition, wxDefaultSize, 0 );
    m_trackDefaultCtrl->SetValue(false);
    m_trackDefaultCtrl->SetHelpText(_("Use this track as the default."));
    if (wxRichTextMediaPropertiesPage::ShowToolTips())
        m_trackDefaultCtrl->SetToolTip(_("Use this track as the default."));
    itemFlexGridSizer36->Add(m_trackDefaultCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel27, wxSize(3, -1)).x);

    itemFlexGridSizer36->AddGrowableCol(1);

    itemNotebook8->AddPage(itemPanel27, _("Tracks"));

    itemBoxSizer3->Add(itemNotebook8, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    itemBoxSizer3->Add(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    // Set validators
    m_mediaKindCtrl->SetValidator( wxGenericValidator(& m_info.m_mediaKind) );
    m_filesCtrl->SetValidator( wxGenericValidator(& m_info.m_filename) );
    m_posterFileCtrl->SetValidator( wxGenericValidator(& m_info.m_posterFilename) );
    itemTextCtrl19->SetValidator( wxGenericValidator(& m_info.m_title) );
    m_altTextCtrl->SetValidator( wxGenericValidator(& m_info.m_altText) );
    itemCheckBox26->SetValidator( wxGenericValidator(& m_info.m_showControls) );
////@end wxRichTextMediaPropertiesPage content construction

    m_mediaKindCtrl->Append(wxT("Audio"));
    m_mediaKindCtrl->Append(wxT("Video"));
    m_mediaKindCtrl->Append(wxT("Image"));
    
    m_filesCtrl->SetInitialSize(wxSize(200, -1));
    m_posterFileCtrl->SetInitialSize(wxSize(200, -1));
    
    m_mediaKindCtrl->SetFocus();
#if 0
    if (GetTemplates())
    {
        wxRichTextMediaObjectTemplate* templ = wxDynamicCast(GetTemplates()->FindObjectTemplate(wxT("media-object")), wxRichTextMediaObjectTemplate);
        if (templ)
        {
            wxArrayString files = templ->GetFiles();
            m_filesCtrl->Freeze();
            m_filesCtrl->Append(files);
            m_filesCtrl->Thaw();
            m_posterFileCtrl->Freeze();
            m_posterFileCtrl->Append(files);
            m_posterFileCtrl->Thaw();
            
            m_filesCtrl->SetInitialSize(wxSize(200, -1));
            m_posterFileCtrl->SetInitialSize(wxSize(200, -1));
        }
    }
#endif
}


/*
 * Should we show tooltips?
 */

bool wxRichTextMediaPropertiesPage::ShowToolTips()
{
    return wxRichTextFormattingDialog::ShowToolTips();
}

bool wxRichTextMediaPropertiesPage::TransferDataToWindow()
{
    m_ignoreUpdate = true;
    
    if (GetTemplates())
    {
        wxRichTextMediaObjectTemplate* templ = wxDynamicCast(GetTemplates()->FindObjectTemplate(wxT("media-object")), wxRichTextMediaObjectTemplate);
        if (templ)
        {
            wxArrayString files = templ->GetFiles();
            m_filesCtrl->Freeze();
            m_filesCtrl->Clear();
            m_filesCtrl->Append(files);
            m_filesCtrl->Thaw();

            m_posterFileCtrl->Freeze();
            m_posterFileCtrl->Clear();
            m_posterFileCtrl->Append(files);
            m_posterFileCtrl->Thaw();

            m_trackFileCtrl->Freeze();
            m_trackFileCtrl->Clear();
            m_trackFileCtrl->Append(files);
            m_trackFileCtrl->Thaw();
            
            m_trackKindCtrl->Freeze();
            m_trackKindCtrl->Append(wxT("subtitles"));
            m_trackKindCtrl->Append(wxT("captions"));
            m_trackKindCtrl->Append(wxT("descriptions"));
            m_trackKindCtrl->Append(wxT("chapters"));
            m_trackKindCtrl->Append(wxT("metadata"));
            m_trackKindCtrl->Thaw();

            wxEncodingEnumerator::Init();

            wxArrayString choices;
            size_t i;
            for (i = 0; i < wxEncodingEnumerator::GetWindowsLanguageCount(); i++)
            {
                wxString isoCode = wxEncodingEnumerator::GetWindowsLanguageISOCode(i);
                if (!isoCode.IsEmpty())
                {
                    wxString twoLetterName = isoCode.BeforeFirst(wxT('-'));
                    if (choices.Index(twoLetterName) == wxNOT_FOUND)
                        choices.Add(twoLetterName);
                    if (choices.Index(isoCode) == wxNOT_FOUND)
                        choices.Add(isoCode);
                }
            }
            choices.Sort();
            m_trackLanguageCtrl->Freeze();
            m_trackLanguageCtrl->Append(choices);
            m_trackLanguageCtrl->Thaw();

            wxArrayString mediaTypes = templ->GetMediaTypes();
            if (!m_info.m_mediaType.IsEmpty() && mediaTypes.Index(m_info.m_mediaType) == wxNOT_FOUND)
                mediaTypes.Add(m_info.m_mediaType);
            mediaTypes.Sort();

            mediaTypes.Insert(wxT("(auto)"), 0);

            m_mediaTypeCtrl->Freeze();
            m_mediaTypeCtrl->Append(mediaTypes);
            m_mediaTypeCtrl->Thaw();

            if (m_info.m_mediaType.IsEmpty())
                m_mediaTypeCtrl->SetSelection(0);
            else
                m_mediaTypeCtrl->SetStringSelection(m_info.m_mediaType);
            
            //m_filesCtrl->SetInitialSize(wxSize(200, -1));
            //m_posterFileCtrl->SetInitialSize(wxSize(200, -1));
        }
    }
    
    m_tracks.FromString(m_info.m_tracks);
    FillTracks();
    if (m_tracks.GetCount() > 0)
    {
        ShowTrack(0);
    }

    m_ignoreUpdate = false;
#if 0
    if (GetAvailableResources().GetCount() > 0)
    {
        m_filesCtrl->Freeze();
        m_filesCtrl->Clear();
        m_filesCtrl->Append(GetAvailableResources());
        m_filesCtrl->Thaw();

        m_posterFileCtrl->Freeze();
        m_posterFileCtrl->Clear();
        m_posterFileCtrl->Append(GetAvailableResources());
        m_posterFileCtrl->Thaw();
    }
#endif
    return wxPanel::TransferDataToWindow();
}

bool wxRichTextMediaPropertiesPage::TransferDataFromWindow()
{
    if (!m_readOnly)
        SaveCurrentTrack();

    if (m_mediaTypeCtrl->GetSelection() == 0 || m_mediaTypeCtrl->GetValue() == wxT("(auto)"))
        m_info.m_mediaType = wxEmptyString;
    else
        m_info.m_mediaType = m_mediaTypeCtrl->GetValue();
    
    m_info.m_tracks = m_tracks.ToString();
    
    return wxPanel::TransferDataFromWindow();
}

void wxRichTextMediaPropertiesPage::SaveCurrentTrack()
{
    if (m_currentTrack >= 0 && m_currentTrack < (int) m_tracks.GetCount())
    {
        m_tracks.GetTracks()[m_currentTrack].m_resource = m_trackFileCtrl->GetValue();
        m_tracks.GetTracks()[m_currentTrack].m_language = m_trackLanguageCtrl->GetValue();
        m_tracks.GetTracks()[m_currentTrack].m_kind = m_trackKindCtrl->GetValue();
        m_tracks.GetTracks()[m_currentTrack].m_label = m_trackLabelCtrl->GetValue();
        m_tracks.GetTracks()[m_currentTrack].m_default = m_trackDefaultCtrl->GetValue();
    }
}

void wxRichTextMediaPropertiesPage::ShowTrack(int track)
{
    if (track >= 0 && track < (int) m_tracks.GetCount())
    {
        m_ignoreUpdate = true;
        
        m_trackListBox->SetSelection(track);
        m_trackFileCtrl->SetValue(m_tracks.GetTracks()[track].m_resource);
        m_trackLanguageCtrl->SetValue(m_tracks.GetTracks()[track].m_language);
        m_trackKindCtrl->SetValue(m_tracks.GetTracks()[track].m_kind);
        m_trackLabelCtrl->SetValue(m_tracks.GetTracks()[track].m_label);
        m_trackDefaultCtrl->SetValue(m_tracks.GetTracks()[track].m_default);
        
        m_ignoreUpdate = false;
    }
    else if (track == -1)
    {
        m_ignoreUpdate = true;    
        
        m_trackFileCtrl->SetValue(wxEmptyString);
        m_trackLanguageCtrl->SetValue(wxEmptyString);
        m_trackKindCtrl->SetValue(wxEmptyString);
        m_trackLabelCtrl->SetValue(wxEmptyString);
        m_trackDefaultCtrl->SetValue(false);
                
        m_ignoreUpdate = false;
    }
    
    m_currentTrack = track;
}

void wxRichTextMediaPropertiesPage::FillTracks()
{
    m_trackListBox->Freeze();
    m_trackListBox->Clear();
    size_t i;
    for (i = 0; i < m_tracks.GetCount(); i++)
    {
        wxString str;
        str << m_tracks.GetTracks()[i].m_kind;
        if (!m_tracks.GetTracks()[i].m_label.IsEmpty())
            str << wxT(" \"") << m_tracks.GetTracks()[i].m_label << wxT("\"");
        str << wxT(": ") << m_tracks.GetTracks()[i].m_resource << wxT(" (") << m_tracks.GetTracks()[i].m_language << wxT(")");
        m_trackListBox->Append(str);
    }
    m_trackListBox->Thaw();
}

void wxRichTextMediaPropertiesPage::UpdateTrackListString()
{
    SaveCurrentTrack();
    if (m_currentTrack >= 0 && m_currentTrack < (int) m_tracks.GetCount())
    {
        wxString str;
        str << m_tracks.GetTracks()[m_currentTrack].m_kind;
        if (!m_tracks.GetTracks()[m_currentTrack].m_label.IsEmpty())
            str << wxT(" \"") << m_tracks.GetTracks()[m_currentTrack].m_label << wxT("\"");
        str << wxT(": ") << m_tracks.GetTracks()[m_currentTrack].m_resource << wxT(" (") << m_tracks.GetTracks()[m_currentTrack].m_language << wxT(")");
        m_trackListBox->SetString(m_currentTrack, str);
    }
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextMediaPropertiesPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextMediaPropertiesPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextMediaPropertiesPage bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextMediaPropertiesPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextMediaPropertiesPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextMediaPropertiesPage icon retrieval
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIES_MEDIA_KIND
 */

void wxRichTextMediaPropertiesPage::OnUpdateEnableIfWritable( wxUpdateUIEvent& event )
{
    event.Enable(!m_readOnly);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DELETE
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackDeleteUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_readOnly && m_currentTrack != -1 && m_currentTrack < (int) m_tracks.GetCount());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_CLEAR
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackClearUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_readOnly && (int) m_tracks.GetCount() > 0);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_KIND
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackKindUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_readOnly);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_FILENAME
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackFilenameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_readOnly);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LANG
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackLangUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_readOnly);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_ADD
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackAddUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_readOnly);
}

/*
 * wxEVT_COMMAND_LISTBOX_SELECTED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LIST
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackListSelected( wxCommandEvent& event )
{
    if (m_ignoreUpdate)
        return;

    ShowTrack(event.GetSelection());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_ADD
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackAddClick( wxCommandEvent& event )
{
    SaveCurrentTrack();
    m_tracks.GetTracks().Add(wxRichTextMediaTrackInfo());
    FillTracks();
    ShowTrack(((int) m_tracks.GetTracks().GetCount())-1);
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DELETE
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackDeleteClick( wxCommandEvent& event )
{
    if (m_currentTrack >= 0 && m_currentTrack < (int) m_tracks.GetCount())
    {
        if (wxYES == wxMessageBox(_("Delete this item?"), wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION, wxGetTopLevelParent(this)))
        {
            m_tracks.GetTracks().RemoveAt(m_currentTrack);
            FillTracks();
            if (m_tracks.GetCount() > 0)
                ShowTrack(0);
            else
                ShowTrack(-1);
        }
    }
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_CLEAR
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackClearClick( wxCommandEvent& event )
{
    m_tracks.GetTracks().Clear();
    FillTracks();
    ShowTrack(-1);
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_KIND
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackKindSelected( wxCommandEvent& event )
{
    if (m_ignoreUpdate)
        return;

    UpdateTrackListString();
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_KIND
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackKindUpdated( wxCommandEvent& event )
{
    if (m_ignoreUpdate)
        return;

    UpdateTrackListString();
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_FILENAME
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackFilenameSelected( wxCommandEvent& event )
{
    if (m_ignoreUpdate)
        return;

    UpdateTrackListString();
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_FILENAME
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackFilenameUpdated( wxCommandEvent& event )
{
    if (m_ignoreUpdate)
        return;

    UpdateTrackListString();
}

/*
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LANG
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackLangSelected( wxCommandEvent& event )
{
    if (m_ignoreUpdate)
        return;

    UpdateTrackListString();
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LANG
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackLangUpdated( wxCommandEvent& event )
{
    if (m_ignoreUpdate)
        return;

    UpdateTrackListString();
}

/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LABEL
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackLabelTextUpdated( wxCommandEvent& event )
{
    if (m_ignoreUpdate)
        return;

    UpdateTrackListString();
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_LABEL
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackLabelUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_readOnly);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_RICHTEXTMEDIAPROPERTIESPAGE_TRACK_DEFAULT
 */

void wxRichTextMediaPropertiesPage::OnRichtextmediapropertiespageTrackDefaultUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!m_readOnly);
}

#endif
    // wxHAVE_RICHTEXT2


