/////////////////////////////////////////////////////////////////////////////
// Name:        basicinfopage.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     19/11/2008 14:45:52
// RCS-ID:      
// Copyright:   (c) Anthemion Software Limited
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "epubutils/epub_basicbookpanel.h"
#include "epubutils/epub_elementeditordialog.h"
#include "uiutils/uiutils.h"

////@begin XPM images
////@end XPM images


/*!
 * ebBasicInfoPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( ebBasicInfoPage, wxPanel )

wxUICustomization* ebBasicInfoPage::sm_uiCustomization = NULL;
bool ebBasicInfoPage::sm_showSeriesControls = false;

/*!
 * ebBasicInfoPage event table definition
 */

BEGIN_EVENT_TABLE( ebBasicInfoPage, wxPanel )

////@begin ebBasicInfoPage event table entries
    EVT_TEXT( ID_BASICS_BOOK_NAME, ebBasicInfoPage::OnBasicsBookNameTextUpdated )
    EVT_UPDATE_UI( ID_BASICS_BOOK_NAME, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_NAME_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_LANGUAGE, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_LANGUAGE_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_IDENTIFIER, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_IDENTIFIER_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_AUTHOR, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_AUTHOR_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_DATE, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_DATE_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_CONTRIBUTOR, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_CONTRIBUTOR_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_PUBLISHER, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_PUBLISHER_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_WEB_SITE, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_UPDATE_UI( ID_BASICS_BOOK_SUBJECT, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_SUBJECT_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_DESCRIPTION, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_DESCRIPTION_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_SERIES, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_SERIES_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_SERIES_INDEX, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_SERIES_INDEX_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_RIGHTS, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_RIGHTS_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_COVERAGE, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_COVERAGE_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_TYPE, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_TYPE_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_FORMAT, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_FORMAT_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_SOURCE, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_SOURCE_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
    EVT_UPDATE_UI( ID_BASICS_BOOK_RELATION, ebBasicInfoPage::OnUpdateTextCtrl )
    EVT_BUTTON( ID_BASICS_BOOK_RELATION_DETAILS, ebBasicInfoPage::OnBasicsDetailsClick )
////@end ebBasicInfoPage event table entries

END_EVENT_TABLE()


/*!
 * ebBasicInfoPage constructors
 */

ebBasicInfoPage::ebBasicInfoPage()
{
    Init();
}

ebBasicInfoPage::ebBasicInfoPage(ebBasicInfo* info, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(info, parent, id, pos, size, style);
}


/*!
 * ebBasicInfoPage creator
 */

bool ebBasicInfoPage::Create(ebBasicInfo* info, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style)
{
    m_basicInfo = info;

////@begin ebBasicInfoPage creation
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end ebBasicInfoPage creation
    return true;
}


/*!
 * ebBasicInfoPage destructor
 */

ebBasicInfoPage::~ebBasicInfoPage()
{
////@begin ebBasicInfoPage destruction
////@end ebBasicInfoPage destruction
}


/*!
 * Member initialisation
 */

void ebBasicInfoPage::Init()
{
    m_readOnly = false;

////@begin ebBasicInfoPage member initialisation
    m_controlSizer = NULL;
    m_bookNameCtrl = NULL;
    m_languageCtrl = NULL;
    m_bookIdentifierCtrl = NULL;
    m_authorCtrl = NULL;
    m_dateCtrl = NULL;
    m_contributorCtrl = NULL;
    m_publisherCtrl = NULL;
    m_webSiteCtrl = NULL;
    m_subjectCtrl = NULL;
    m_descriptionCtrl = NULL;
    m_seriesLabel = NULL;
    m_seriesSizer = NULL;
    m_seriesCtrl = NULL;
    m_seriesIndexCtrl = NULL;
    m_rightsCtrl = NULL;
    m_coverageCtrl = NULL;
    m_typeCtrl = NULL;
    m_formatCtrl = NULL;
    m_sourceCtrl = NULL;
    m_relationCtrl = NULL;
////@end ebBasicInfoPage member initialisation
}


/*!
 * Control creation for ebBasicInfoPage
 */

void ebBasicInfoPage::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin ebBasicInfoPage content construction
    ebBasicInfoPage* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_controlSizer = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer3->Add(m_controlSizer, 1, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText5 = new wxStaticText( itemPanel1, wxID_STATIC, _("Book &title:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(itemStaticText5, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer6 = new wxBoxSizer(wxHORIZONTAL);
    m_controlSizer->Add(itemBoxSizer6, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_bookNameCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_NAME, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(127, -1)), 0 );
    m_bookNameCtrl->SetHelpText(_("The book's title."));
    if (ebBasicInfoPage::ShowToolTips())
        m_bookNameCtrl->SetToolTip(_("The book's title."));
    itemBoxSizer6->Add(m_bookNameCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton8 = new wxButton( itemPanel1, ID_BASICS_BOOK_NAME_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton8->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton8->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer6->Add(itemButton8, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxStaticText* itemStaticText9 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Language:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(itemStaticText9, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer10 = new wxBoxSizer(wxHORIZONTAL);
    m_controlSizer->Add(itemBoxSizer10, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_languageCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_LANGUAGE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(127, -1)), 0 );
    m_languageCtrl->SetHelpText(_("The book's language, such as 'en' for English."));
    if (ebBasicInfoPage::ShowToolTips())
        m_languageCtrl->SetToolTip(_("The book's language, such as 'en' for English."));
    itemBoxSizer10->Add(m_languageCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton12 = new wxButton( itemPanel1, ID_BASICS_BOOK_LANGUAGE_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton12->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton12->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer10->Add(itemButton12, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxStaticText* itemStaticText13 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Identifier:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(itemStaticText13, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer14 = new wxBoxSizer(wxHORIZONTAL);
    m_controlSizer->Add(itemBoxSizer14, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_bookIdentifierCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_IDENTIFIER, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(127, -1)), 0 );
    m_bookIdentifierCtrl->SetHelpText(_("A unique identifier for the book such as an ISBN."));
    if (ebBasicInfoPage::ShowToolTips())
        m_bookIdentifierCtrl->SetToolTip(_("A unique identifier for the book such as an ISBN."));
    itemBoxSizer14->Add(m_bookIdentifierCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton16 = new wxButton( itemPanel1, ID_BASICS_BOOK_IDENTIFIER_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton16->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton16->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer14->Add(itemButton16, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Author:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(itemStaticText17, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxHORIZONTAL);
    m_controlSizer->Add(itemBoxSizer18, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_authorCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_AUTHOR, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(80, -1)), 0 );
    m_authorCtrl->SetHelpText(_("The book's author."));
    if (ebBasicInfoPage::ShowToolTips())
        m_authorCtrl->SetToolTip(_("The book's author."));
    itemBoxSizer18->Add(m_authorCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton20 = new wxButton( itemPanel1, ID_BASICS_BOOK_AUTHOR_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton20->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton20->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer18->Add(itemButton20, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    itemBoxSizer18->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText22 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Date:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer18->Add(itemStaticText22, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    m_dateCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_DATE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(60, -1)), 0 );
    m_dateCtrl->SetHelpText(_("The book's publication date."));
    if (ebBasicInfoPage::ShowToolTips())
        m_dateCtrl->SetToolTip(_("The book's publication date."));
    itemBoxSizer18->Add(m_dateCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton24 = new wxButton( itemPanel1, ID_BASICS_BOOK_DATE_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton24->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton24->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer18->Add(itemButton24, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxStaticText* itemStaticText25 = new wxStaticText( itemPanel1, wxID_STATIC, _("C&ontributor(s):"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(itemStaticText25, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer26 = new wxBoxSizer(wxHORIZONTAL);
    m_controlSizer->Add(itemBoxSizer26, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_contributorCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_CONTRIBUTOR, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(127, -1)), 0 );
    m_contributorCtrl->SetHelpText(_("Book contributors, if any."));
    if (ebBasicInfoPage::ShowToolTips())
        m_contributorCtrl->SetToolTip(_("Book contributors, if any."));
    itemBoxSizer26->Add(m_contributorCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton28 = new wxButton( itemPanel1, ID_BASICS_BOOK_CONTRIBUTOR_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton28->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton28->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer26->Add(itemButton28, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxStaticText* itemStaticText29 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Publisher:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(itemStaticText29, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer30 = new wxBoxSizer(wxHORIZONTAL);
    m_controlSizer->Add(itemBoxSizer30, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_publisherCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_PUBLISHER, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(80, -1)), 0 );
    m_publisherCtrl->SetHelpText(_("The book's publisher."));
    if (ebBasicInfoPage::ShowToolTips())
        m_publisherCtrl->SetToolTip(_("The book's publisher."));
    itemBoxSizer30->Add(m_publisherCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton32 = new wxButton( itemPanel1, ID_BASICS_BOOK_PUBLISHER_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton32->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton32->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer30->Add(itemButton32, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    itemBoxSizer30->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText34 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Web site:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer30->Add(itemStaticText34, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    m_webSiteCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_WEB_SITE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(87, -1)), 0 );
    m_webSiteCtrl->SetHelpText(_("The publisher's web site."));
    if (ebBasicInfoPage::ShowToolTips())
        m_webSiteCtrl->SetToolTip(_("The publisher's web site."));
    itemBoxSizer30->Add(m_webSiteCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxStaticText* itemStaticText36 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Subject:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(itemStaticText36, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer37 = new wxBoxSizer(wxHORIZONTAL);
    m_controlSizer->Add(itemBoxSizer37, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_subjectCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_SUBJECT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(127, -1)), 0 );
    m_subjectCtrl->SetHelpText(_("The book's subject, for example General Fiction."));
    if (ebBasicInfoPage::ShowToolTips())
        m_subjectCtrl->SetToolTip(_("The book's subject, for example General Fiction."));
    itemBoxSizer37->Add(m_subjectCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton39 = new wxButton( itemPanel1, ID_BASICS_BOOK_SUBJECT_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton39->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton39->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer37->Add(itemButton39, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxStaticText* itemStaticText40 = new wxStaticText( itemPanel1, wxID_STATIC, _("D&escription:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(itemStaticText40, 0, wxALIGN_RIGHT|wxALIGN_TOP|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer41 = new wxBoxSizer(wxHORIZONTAL);
    m_controlSizer->Add(itemBoxSizer41, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_descriptionCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(127, 37)), wxTE_MULTILINE|wxTE_RICH );
    m_descriptionCtrl->SetHelpText(_("A description of the book."));
    if (ebBasicInfoPage::ShowToolTips())
        m_descriptionCtrl->SetToolTip(_("A description of the book."));
    itemBoxSizer41->Add(m_descriptionCtrl, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton43 = new wxButton( itemPanel1, ID_BASICS_BOOK_DESCRIPTION_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton43->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton43->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer41->Add(itemButton43, 0, wxALIGN_TOP|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    m_seriesLabel = new wxStaticText( itemPanel1, wxID_STATIC, _("Se&ries:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(m_seriesLabel, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_seriesSizer = new wxFlexGridSizer(1, 2, 0, 0);
    m_controlSizer->Add(m_seriesSizer, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer46 = new wxBoxSizer(wxHORIZONTAL);
    m_seriesSizer->Add(itemBoxSizer46, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_seriesCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_SERIES, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(87, -1)), 0 );
    m_seriesCtrl->SetHelpText(_("An optional series name."));
    if (ebBasicInfoPage::ShowToolTips())
        m_seriesCtrl->SetToolTip(_("An optional series name."));
    itemBoxSizer46->Add(m_seriesCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton48 = new wxButton( itemPanel1, ID_BASICS_BOOK_SERIES_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton48->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton48->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer46->Add(itemButton48, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer49 = new wxBoxSizer(wxHORIZONTAL);
    m_seriesSizer->Add(itemBoxSizer49, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemBoxSizer49->Add(wxDLG_UNIT(itemPanel1, wxSize(0, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText51 = new wxStaticText( itemPanel1, wxID_STATIC, _("Series I&ndex:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer49->Add(itemStaticText51, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    m_seriesIndexCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_SERIES_INDEX, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(87, -1)), 0 );
    m_seriesIndexCtrl->SetHelpText(_("An optional series index (volume number)."));
    if (ebBasicInfoPage::ShowToolTips())
        m_seriesIndexCtrl->SetToolTip(_("An optional series index (volume number)."));
    itemBoxSizer49->Add(m_seriesIndexCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton53 = new wxButton( itemPanel1, ID_BASICS_BOOK_SERIES_INDEX_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton53->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton53->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer49->Add(itemButton53, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    m_seriesSizer->AddGrowableCol(1);

    wxStaticText* itemStaticText54 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Rights:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(itemStaticText54, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer55 = new wxFlexGridSizer(1, 2, 0, 0);
    m_controlSizer->Add(itemFlexGridSizer55, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer56 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer55->Add(itemBoxSizer56, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_rightsCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_RIGHTS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(87, -1)), 0 );
    m_rightsCtrl->SetHelpText(_("A copyright statement."));
    if (ebBasicInfoPage::ShowToolTips())
        m_rightsCtrl->SetToolTip(_("A copyright statement."));
    itemBoxSizer56->Add(m_rightsCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton58 = new wxButton( itemPanel1, ID_BASICS_BOOK_RIGHTS_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton58->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton58->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer56->Add(itemButton58, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer59 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer55->Add(itemBoxSizer59, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemBoxSizer59->Add(wxDLG_UNIT(itemPanel1, wxSize(0, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText61 = new wxStaticText( itemPanel1, wxID_STATIC, _("C&overage:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer59->Add(itemStaticText61, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    m_coverageCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_COVERAGE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(87, -1)), 0 );
    m_coverageCtrl->SetHelpText(_("The locations the book is published in."));
    if (ebBasicInfoPage::ShowToolTips())
        m_coverageCtrl->SetToolTip(_("The locations the book is published in."));
    itemBoxSizer59->Add(m_coverageCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton63 = new wxButton( itemPanel1, ID_BASICS_BOOK_COVERAGE_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton63->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton63->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer59->Add(itemButton63, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    itemFlexGridSizer55->AddGrowableCol(1);

    wxStaticText* itemStaticText64 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Type:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(itemStaticText64, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer65 = new wxFlexGridSizer(1, 2, 0, 0);
    m_controlSizer->Add(itemFlexGridSizer65, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer66 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer65->Add(itemBoxSizer66, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_typeCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_TYPE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(87, -1)), 0 );
    m_typeCtrl->SetHelpText(_("The type of publication, such as 'Book' or 'Article'."));
    if (ebBasicInfoPage::ShowToolTips())
        m_typeCtrl->SetToolTip(_("The type of publication, such as 'Book' or 'Article'."));
    itemBoxSizer66->Add(m_typeCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton68 = new wxButton( itemPanel1, ID_BASICS_BOOK_TYPE_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton68->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton68->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer66->Add(itemButton68, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer69 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer65->Add(itemBoxSizer69, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemBoxSizer69->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText71 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Format:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer69->Add(itemStaticText71, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    m_formatCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_FORMAT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(87, -1)), 0 );
    m_formatCtrl->SetHelpText(_("The data format of the book."));
    if (ebBasicInfoPage::ShowToolTips())
        m_formatCtrl->SetToolTip(_("The data format of the book."));
    itemBoxSizer69->Add(m_formatCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton73 = new wxButton( itemPanel1, ID_BASICS_BOOK_FORMAT_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton73->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton73->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer69->Add(itemButton73, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    itemFlexGridSizer65->AddGrowableCol(1);

    wxStaticText* itemStaticText74 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Source:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_controlSizer->Add(itemStaticText74, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer75 = new wxFlexGridSizer(1, 2, 0, 0);
    m_controlSizer->Add(itemFlexGridSizer75, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer76 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer75->Add(itemBoxSizer76, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_sourceCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_SOURCE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(87, -1)), 0 );
    m_sourceCtrl->SetHelpText(_("Can be used to specify a parent item."));
    if (ebBasicInfoPage::ShowToolTips())
        m_sourceCtrl->SetToolTip(_("Can be used to specify a parent item."));
    itemBoxSizer76->Add(m_sourceCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton78 = new wxButton( itemPanel1, ID_BASICS_BOOK_SOURCE_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton78->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton78->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer76->Add(itemButton78, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxBoxSizer* itemBoxSizer79 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer75->Add(itemBoxSizer79, 0, wxGROW|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    itemBoxSizer79->Add(wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x, wxDLG_UNIT(itemPanel1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText81 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Relation:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer79->Add(itemStaticText81, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    m_relationCtrl = new wxTextCtrl( itemPanel1, ID_BASICS_BOOK_RELATION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(87, -1)), 0 );
    m_relationCtrl->SetHelpText(_("Describes how this book relates to other items."));
    if (ebBasicInfoPage::ShowToolTips())
        m_relationCtrl->SetToolTip(_("Describes how this book relates to other items."));
    itemBoxSizer79->Add(m_relationCtrl, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    wxButton* itemButton83 = new wxButton( itemPanel1, ID_BASICS_BOOK_RELATION_DETAILS, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton83->SetHelpText(_("Click to edit details for this attribute."));
    if (ebBasicInfoPage::ShowToolTips())
        itemButton83->SetToolTip(_("Click to edit details for this attribute."));
    itemBoxSizer79->Add(itemButton83, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(2, -1)).x);

    itemFlexGridSizer75->AddGrowableCol(1);

    m_controlSizer->AddGrowableRow(7);
    m_controlSizer->AddGrowableCol(1);

////@end ebBasicInfoPage content construction

    SetValidators();

    if (!GetShowSeriesControls())
    {
        m_controlSizer->Show(m_seriesLabel, false);
        m_controlSizer->Show(m_seriesSizer, false);
    }
}

void ebBasicInfoPage::SetValidators()
{
    // Set validators
    m_bookNameCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_title.GetDefaultValueVariant()) );
    m_languageCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_language.GetDefaultValueVariant()) );
    m_bookIdentifierCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_id.GetDefaultValueVariant()) );
    m_authorCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_author.GetDefaultValueVariant()) );
    m_dateCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_date.GetDefaultValueVariant()) );
    m_contributorCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_contributors.GetDefaultValueVariant()) );
    m_publisherCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_publisher.GetDefaultValueVariant()) );
    m_webSiteCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_url.GetDefaultValueVariant()) );
    m_subjectCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_subject.GetDefaultValueVariant()) );
    m_descriptionCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_description.GetDefaultValueVariant()) );
    m_rightsCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_rights.GetDefaultValueVariant()) );
    m_coverageCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_coverage.GetDefaultValueVariant()) );
    m_typeCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_type.GetDefaultValueVariant()) );
    m_formatCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_format.GetDefaultValueVariant()) );
    m_sourceCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_source.GetDefaultValueVariant()) );
    m_relationCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_relation.GetDefaultValueVariant()) );

    if (GetShowSeriesControls())
    {
        m_seriesCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_series.GetDefaultValueVariant()) );
        m_seriesIndexCtrl->SetValidator( wxGenericVariantValidator(GetBasicInfo()->m_seriesIndex.GetDefaultValueVariant()) );
    }

    m_idMapElementCtrls.Clear();
    m_idMapDetailsCtrls.Clear();
    m_idMapElements.Clear();

    AddButtonMapping(ID_BASICS_BOOK_AUTHOR,         ID_BASICS_BOOK_AUTHOR_DETAILS, & GetBasicInfo()->m_author);
    AddButtonMapping(ID_BASICS_BOOK_NAME,           ID_BASICS_BOOK_NAME_DETAILS,   & GetBasicInfo()->m_title);
    AddButtonMapping(ID_BASICS_BOOK_LANGUAGE,       ID_BASICS_BOOK_LANGUAGE_DETAILS, & GetBasicInfo()->m_language);
    AddButtonMapping(ID_BASICS_BOOK_IDENTIFIER,     ID_BASICS_BOOK_IDENTIFIER_DETAILS, & GetBasicInfo()->m_id);
    AddButtonMapping(ID_BASICS_BOOK_DATE,           ID_BASICS_BOOK_DATE_DETAILS, & GetBasicInfo()->m_date);
    AddButtonMapping(ID_BASICS_BOOK_CONTRIBUTOR,    ID_BASICS_BOOK_CONTRIBUTOR_DETAILS, & GetBasicInfo()->m_contributors);
    AddButtonMapping(ID_BASICS_BOOK_PUBLISHER,      ID_BASICS_BOOK_PUBLISHER_DETAILS, & GetBasicInfo()->m_publisher);
    AddButtonMapping(ID_BASICS_BOOK_SUBJECT,        ID_BASICS_BOOK_SUBJECT_DETAILS, & GetBasicInfo()->m_subject);
    AddButtonMapping(ID_BASICS_BOOK_DESCRIPTION,    ID_BASICS_BOOK_DESCRIPTION_DETAILS, & GetBasicInfo()->m_description);
    AddButtonMapping(ID_BASICS_BOOK_RIGHTS,         ID_BASICS_BOOK_RIGHTS_DETAILS, & GetBasicInfo()->m_rights);
    AddButtonMapping(ID_BASICS_BOOK_COVERAGE,       ID_BASICS_BOOK_COVERAGE_DETAILS, & GetBasicInfo()->m_coverage);
    AddButtonMapping(ID_BASICS_BOOK_TYPE,           ID_BASICS_BOOK_TYPE_DETAILS, & GetBasicInfo()->m_type);
    AddButtonMapping(ID_BASICS_BOOK_FORMAT,         ID_BASICS_BOOK_FORMAT_DETAILS, & GetBasicInfo()->m_format);
    AddButtonMapping(ID_BASICS_BOOK_SOURCE,         ID_BASICS_BOOK_SOURCE_DETAILS, & GetBasicInfo()->m_source);
    AddButtonMapping(ID_BASICS_BOOK_RELATION,       ID_BASICS_BOOK_RELATION_DETAILS, & GetBasicInfo()->m_relation);
    
    if (GetShowSeriesControls())
    {
        AddButtonMapping(ID_BASICS_BOOK_SERIES,         ID_BASICS_BOOK_SERIES_DETAILS, & GetBasicInfo()->m_series);
        AddButtonMapping(ID_BASICS_BOOK_SERIES_INDEX,   ID_BASICS_BOOK_SERIES_INDEX_DETAILS, & GetBasicInfo()->m_seriesIndex);
    }
}

/*!
 * Should we show tooltips?
 */

bool ebBasicInfoPage::ShowToolTips()
{
    if (GetCustomization())
        return GetCustomization()->UseToolTips();
    else
        return true;
}

/*!
 * Get bitmap resources
 */

wxBitmap ebBasicInfoPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin ebBasicInfoPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end ebBasicInfoPage bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon ebBasicInfoPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin ebBasicInfoPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end ebBasicInfoPage icon retrieval
}

/// Adds a mapping between details button and the relevant control
void ebBasicInfoPage::AddButtonMapping(wxWindowID elementCtrl, wxWindowID detailsButton, ebElement* element)
{
    m_idMapElementCtrls.Add(elementCtrl);
    m_idMapDetailsCtrls.Add(detailsButton);
    m_idMapElements.Add(element);
}

/// Gets the element control for the details button
wxWindowID ebBasicInfoPage::GetElementCtrlForDetailsButton(wxWindowID button)
{
    int idx = m_idMapDetailsCtrls.Index(button);
    if (idx != -1)
        return m_idMapElementCtrls[idx];
    else
        return -1;
}

/// Gets the element control for the details button
ebElement* ebBasicInfoPage::GetElementForDetailsButton(wxWindowID button)
{
    int idx = m_idMapDetailsCtrls.Index(button);
    if (idx != -1)
        return m_idMapElements[idx];
    else
        return NULL;
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_BASICS_BOOK_AUTHOR_DETAILS
 */

void ebBasicInfoPage::OnBasicsDetailsClick( wxCommandEvent& event )
{
    wxWindowID elementCtrlId = GetElementCtrlForDetailsButton(event.GetId());
    if (elementCtrlId != -1)
    {
        wxTextCtrl* textCtrl = wxDynamicCast(FindWindowById(elementCtrlId, this), wxTextCtrl);
        ebElement* element = GetElementForDetailsButton(event.GetId());
        if (element && textCtrl)
        {
            textCtrl->GetValidator()->TransferFromWindow();
            ebElementEditorDialog dialog;
            dialog.SetReadOnly(IsReadOnly());
            dialog.Create(m_basicInfo, * element, wxGetTopLevelParent(this));
            
            if (dialog.ShowModal() == wxID_OK && !IsReadOnly())
            {
                textCtrl->SetValidator(wxDefaultValidator);

                (* element) = dialog.GetElement();
    
                textCtrl->SetValidator(wxGenericVariantValidator(element->GetDefaultValueVariant()));
                
                textCtrl->GetValidator()->TransferToWindow();
            }
        }
    }
}


/*
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_BASICS_BOOK_NAME
 */

void ebBasicInfoPage::OnBasicsBookNameTextUpdated( wxCommandEvent& WXUNUSED(event) )
{
    // m_bookIdentifierCtrl->ChangeValue(m_bookNameCtrl->GetValue());
}


/*
 * wxEVT_UPDATE_UI event handler for ID_BASICS_BOOK_NAME
 */

void ebBasicInfoPage::OnUpdateTextCtrl( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

