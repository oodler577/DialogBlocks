/////////////////////////////////////////////////////////////////////////////
// Name:        basicinfopage.h
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     19/11/2008 14:45:52
// RCS-ID:      
// Copyright:   (c) Anthemion Software Limited
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _BASICINFOPAGE_H_
#define _BASICINFOPAGE_H_

/*!
 * Includes
 */

////@begin includes
////@end includes

#include "variantutils/valgenvariant.h"
#include "uiutils/uicustomization.h"
#include "epubutils/epub_utils.h"

/*!
 * Forward declarations
 */

////@begin forward declarations
class wxFlexGridSizer;
////@end forward declarations

class ebDocument;

/*!
 * Control identifiers
 */

////@begin control identifiers
#define ID_EBBASICINFOPAGE 10000
#define ID_BASICS_BOOK_NAME 10002
#define ID_BASICS_BOOK_NAME_DETAILS 10038
#define ID_BASICS_BOOK_LANGUAGE 10003
#define ID_BASICS_BOOK_LANGUAGE_DETAILS 10039
#define ID_BASICS_BOOK_IDENTIFIER 10004
#define ID_BASICS_BOOK_IDENTIFIER_DETAILS 10040
#define ID_BASICS_BOOK_AUTHOR 10005
#define ID_BASICS_BOOK_AUTHOR_DETAILS 10061
#define ID_BASICS_BOOK_DATE 10006
#define ID_BASICS_BOOK_DATE_DETAILS 10037
#define ID_BASICS_BOOK_CONTRIBUTOR 10007
#define ID_BASICS_BOOK_CONTRIBUTOR_DETAILS 10041
#define ID_BASICS_BOOK_PUBLISHER 10008
#define ID_BASICS_BOOK_PUBLISHER_DETAILS 10042
#define ID_BASICS_BOOK_WEB_SITE 10010
#define ID_BASICS_BOOK_SUBJECT 10009
#define ID_BASICS_BOOK_SUBJECT_DETAILS 10043
#define ID_BASICS_BOOK_DESCRIPTION 10011
#define ID_BASICS_BOOK_DESCRIPTION_DETAILS 10044
#define ID_BASICS_BOOK_SERIES 10001
#define ID_BASICS_BOOK_SERIES_DETAILS 10018
#define ID_BASICS_BOOK_SERIES_INDEX 10019
#define ID_BASICS_BOOK_SERIES_INDEX_DETAILS 10020
#define ID_BASICS_BOOK_RIGHTS 10012
#define ID_BASICS_BOOK_RIGHTS_DETAILS 10045
#define ID_BASICS_BOOK_COVERAGE 10013
#define ID_BASICS_BOOK_COVERAGE_DETAILS 10046
#define ID_BASICS_BOOK_TYPE 10014
#define ID_BASICS_BOOK_TYPE_DETAILS 10047
#define ID_BASICS_BOOK_FORMAT 10015
#define ID_BASICS_BOOK_FORMAT_DETAILS 10053
#define ID_BASICS_BOOK_SOURCE 10016
#define ID_BASICS_BOOK_SOURCE_DETAILS 10054
#define ID_BASICS_BOOK_RELATION 10017
#define ID_BASICS_BOOK_RELATION_DETAILS 10062
#define SYMBOL_EBBASICINFOPAGE_STYLE wxTAB_TRAVERSAL
#define SYMBOL_EBBASICINFOPAGE_TITLE wxEmptyString
#define SYMBOL_EBBASICINFOPAGE_IDNAME ID_EBBASICINFOPAGE
#define SYMBOL_EBBASICINFOPAGE_SIZE wxSize(253, 185)
#define SYMBOL_EBBASICINFOPAGE_POSITION wxDefaultPosition
////@end control identifiers


/*!
 * ebBasicInfoPage class declaration
 */

class ebBasicInfoPage: public wxPanel
{    
    DECLARE_DYNAMIC_CLASS( ebBasicInfoPage )
    DECLARE_EVENT_TABLE()

public:
    /// Constructors
    ebBasicInfoPage();
    ebBasicInfoPage(ebBasicInfo* info, wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTAB_TRAVERSAL);

    /// Creation
    bool Create(ebBasicInfo* info, wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTAB_TRAVERSAL);

    /// Destructor
    ~ebBasicInfoPage();

    /// Initialises member variables
    void Init();

    /// Creates the controls and sizers
    void CreateControls();

    /// Adds a mapping between details button and the relevant control
    void AddButtonMapping(wxWindowID elementCtrl, wxWindowID detailsButton, ebElement* element);

    /// Gets the element control for the details button
    wxWindowID GetElementCtrlForDetailsButton(wxWindowID button);

    /// Gets the element for the details button
    ebElement* GetElementForDetailsButton(wxWindowID button);

    /// Gets/sets the basic info to be edited
    ebBasicInfo* GetBasicInfo() const { return m_basicInfo; }
    void SetBasicInfo(ebBasicInfo* info) { m_basicInfo = info; }

    /// Set the validators
    void SetValidators();

    /// Gets/sets read-only status
    bool IsReadOnly() const { return m_readOnly; }
    void SetReadOnly(bool readOnly) { m_readOnly = readOnly; }

    static wxUICustomization* GetCustomization() { return sm_uiCustomization; }
    static void SetCustomization(wxUICustomization* cust) { sm_uiCustomization = cust; }

    /// Whether we should show the series and series index controls
    static bool GetShowSeriesControls() { return sm_showSeriesControls; }
    static void SetShowSeriesControls(bool show) { sm_showSeriesControls = show; }

////@begin ebBasicInfoPage event handler declarations

    /// wxEVT_COMMAND_TEXT_UPDATED event handler for ID_BASICS_BOOK_NAME
    void OnBasicsBookNameTextUpdated( wxCommandEvent& event );

    /// wxEVT_UPDATE_UI event handler for ID_BASICS_BOOK_NAME
    void OnUpdateTextCtrl( wxUpdateUIEvent& event );

    /// wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_BASICS_BOOK_NAME_DETAILS
    void OnBasicsDetailsClick( wxCommandEvent& event );

////@end ebBasicInfoPage event handler declarations

////@begin ebBasicInfoPage member function declarations

    /// Retrieves bitmap resources
    wxBitmap GetBitmapResource( const wxString& name );

    /// Retrieves icon resources
    wxIcon GetIconResource( const wxString& name );
////@end ebBasicInfoPage member function declarations

    /// Should we show tooltips?
    static bool ShowToolTips();

////@begin ebBasicInfoPage member variables
    wxFlexGridSizer* m_controlSizer;
    wxTextCtrl* m_bookNameCtrl;
    wxTextCtrl* m_languageCtrl;
    wxTextCtrl* m_bookIdentifierCtrl;
    wxTextCtrl* m_authorCtrl;
    wxTextCtrl* m_dateCtrl;
    wxTextCtrl* m_contributorCtrl;
    wxTextCtrl* m_publisherCtrl;
    wxTextCtrl* m_webSiteCtrl;
    wxTextCtrl* m_subjectCtrl;
    wxTextCtrl* m_descriptionCtrl;
    wxStaticText* m_seriesLabel;
    wxFlexGridSizer* m_seriesSizer;
    wxTextCtrl* m_seriesCtrl;
    wxTextCtrl* m_seriesIndexCtrl;
    wxTextCtrl* m_rightsCtrl;
    wxTextCtrl* m_coverageCtrl;
    wxTextCtrl* m_typeCtrl;
    wxTextCtrl* m_formatCtrl;
    wxTextCtrl* m_sourceCtrl;
    wxTextCtrl* m_relationCtrl;
////@end ebBasicInfoPage member variables

    wxArrayInt          m_idMapElementCtrls;
    wxArrayInt          m_idMapDetailsCtrls;
    ebElementPtrArray   m_idMapElements;
    ebBasicInfo*        m_basicInfo;
    bool                m_readOnly;
    static wxUICustomization*  sm_uiCustomization;
    static bool         sm_showSeriesControls;
};

#endif
    // _BASICINFOPAGE_H_
