/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementdescriptiondlg.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     11/06/2007 16:25:28
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

////@begin includes
////@end includes

#include "wbelementdescriptiondlg.h"
#include "wbelementdescriptions.h"

#include "dialogblocks.h"
#include "wbmodule.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images


/*!
 * wbElementDescriptionDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbElementDescriptionDialog, wxDialog )


/*!
 * wbElementDescriptionDialog event table definition
 */

BEGIN_EVENT_TABLE( wbElementDescriptionDialog, wxDialog )

    EVT_HTML_CELL_CLICKED(wxID_ANY, wbElementDescriptionDialog::OnClickHtmlLink)

////@begin wbElementDescriptionDialog event table entries
////@end wbElementDescriptionDialog event table entries

END_EVENT_TABLE()


/*!
 * wbElementDescriptionDialog constructors
 */

wbElementDescriptionDialog::wbElementDescriptionDialog()
{
    Init();
}

wbElementDescriptionDialog::wbElementDescriptionDialog( wbElementDescription* descr, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(descr, parent, id, caption, pos, size, style);
}


/*!
 * wbElementDescriptionDialog creator
 */

bool wbElementDescriptionDialog::Create( wbElementDescription* descr, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_descr = descr;
    
////@begin wbElementDescriptionDialog creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end wbElementDescriptionDialog creation
    return true;
}


/*!
 * wbElementDescriptionDialog destructor
 */

wbElementDescriptionDialog::~wbElementDescriptionDialog()
{
    m_descr = NULL;
    
////@begin wbElementDescriptionDialog destruction
////@end wbElementDescriptionDialog destruction
}


/*!
 * Member initialisation
 */

void wbElementDescriptionDialog::Init()
{
////@begin wbElementDescriptionDialog member initialisation
    m_htmlWindow = NULL;
////@end wbElementDescriptionDialog member initialisation
}


/*!
 * Control creation for wbElementDescriptionDialog
 */

void wbElementDescriptionDialog::CreateControls()
{    
////@begin wbElementDescriptionDialog content construction
    wbElementDescriptionDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    m_htmlWindow = new wbHtmlWindow( itemDialog1, ID_HtmlWindow, wxDefaultPosition, wxSize(300, 200), wxHW_SCROLLBAR_AUTO|wxHSCROLL|wxVSCROLL );
    itemBoxSizer3->Add(m_htmlWindow, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxBoxSizer* itemBoxSizer5 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer5, 0, wxGROW, 5);

    itemBoxSizer5->Add(5, 5, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton7 = new wxButton( itemDialog1, wxID_CANCEL, _("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton7->SetDefault();
    itemBoxSizer5->Add(itemButton7, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

////@end wbElementDescriptionDialog content construction

#ifdef __WXGTK__
    int fontSize = 11;

    m_htmlWindow->SetStandardFonts(fontSize);
#endif

    m_htmlWindow->SetPage(m_descr->GetHTMLDescription(3));

    wxSize actualSize = wxSize(m_htmlWindow->GetInternalRepresentation()->GetWidth(), m_htmlWindow->GetInternalRepresentation()->GetHeight());
    actualSize.x += 10;
    actualSize.y += 20;
#ifdef __WXGTK20__
    // Why necessary?
    // actualSize.y += 15;
#endif
    
    m_htmlWindow->SetSize(actualSize);
    m_htmlWindow->SetInitialSize(actualSize);
}

void wbElementDescriptionDialog::OnClickHtmlLink(wxHtmlCellEvent& event)
{
    wxHtmlLinkInfo* info = event.GetCell()->GetLink();
    if (info)
    {
        wxString href = info->GetHref();
        wxString refType = wxT("topic:");
        if (href.Mid(0, refType.Length()) == refType)
        {
            m_topic = href.Mid(refType.Length());

            EndModal(wxID_HELP);

            return;
        }
    }
    event.Skip();
}


/*!
 * Should we show tooltips?
 */

bool wbElementDescriptionDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Get bitmap resources
 */

wxBitmap wbElementDescriptionDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbElementDescriptionDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbElementDescriptionDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbElementDescriptionDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbElementDescriptionDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbElementDescriptionDialog icon retrieval
}
