/////////////////////////////////////////////////////////////////////////////
// Name:        pxreportctrl.cpp
// Purpose:     Search report control classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxreportctrl.cpp,v 1.1 2005/12/01 06:51:03 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "pixie/pxreportctrl.h"
#include "uiutils/uiutils.h"

IMPLEMENT_CLASS(pxSearchReportCtrl, wxListCtrl)

BEGIN_EVENT_TABLE(pxSearchReportCtrl, wxListCtrl)
    EVT_LIST_ITEM_SELECTED(pxID_SEARCH_LIST_CTRL, pxSearchReportCtrl::OnSelChanged)
    EVT_LIST_COL_CLICK(pxID_SEARCH_LIST_CTRL, pxSearchReportCtrl::OnColClick)
END_EVENT_TABLE()

// Define my frame constructor
pxSearchReportCtrl::pxSearchReportCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
	long style):
  wxListCtrl(parent, id, pos, size, style)
{

    //pxGetProjectManager().GetImageListManager().FindOrCreateImageList(HiDPI::Scale(wxSize(16, 16), this));
    //SetImageList(pxGetProjectManager().GetImageList(HiDPI::Scale(wxSize(16, 16), this)), wxIMAGE_LIST_SMALL);

    pxGetProjectManager().GetImageStore().Populate(& m_namedImageList, pxGetProjectManager().GetImageStore().DetermineImageListSize(wxSize(16,16), this));
    SetImageList(m_namedImageList.GetImageList(), wxIMAGE_LIST_SMALL);

    InsertColumn(0, _("Title"), wxLIST_FORMAT_LEFT, HiDPI::Scale(100, this));
    InsertColumn(1, _("Created"), wxLIST_FORMAT_LEFT, HiDPI::Scale(100, this));
    InsertColumn(2, _("Parent"), wxLIST_FORMAT_LEFT, HiDPI::Scale(200, this));
}

pxSearchReportCtrl::~pxSearchReportCtrl()
{
    SetImageList(NULL, wxIMAGE_LIST_SMALL);
    pxGetProjectManager().SetListCtrl(NULL);
}

void pxSearchReportCtrl::OnSelChanged(wxListEvent& event)
{
    long itemId = event.m_itemIndex;

    pxSearchData* data = (pxSearchData*) GetItemData(itemId);
    if (data)
        pxGetProjectManager().DisplaySearchItem(*data);
}

// Sort function
#ifndef CALLBACK
#define CALLBACK
#endif

int CALLBACK pxSortFunc(long data1, long data2, long data)
{
    pxSearchData* searchData1 = (pxSearchData*) data1;
    pxSearchData* searchData2 = (pxSearchData*) data2;

    pxDocument* doc1 = wxDynamicCast(searchData1->m_object, pxDocument);
    pxDocument* doc2 = wxDynamicCast(searchData2->m_object, pxDocument);

    if (doc1 && doc2)
        return pxGetProjectManager().CompareItems(doc1, doc2, (int) data);
    else
        // TODO: allow custom modules to sort their items
        return wxStricmp(searchData1->m_title, searchData2->m_title);
}

void pxSearchReportCtrl::OnColClick(wxListEvent& event)
{
    wxBusyCursor busy;

    SortItems((wxListCtrlCompare) pxSortFunc, (long) event.m_col);
    ResetDocuments();
}

void pxSearchReportCtrl::SetSelection(long sel)
{
    // Deselect old item(s)
    long i = 0;
    for (i = 0; i < GetItemCount(); i++)
    {
        long state = GetItemState(i, wxLIST_STATE_SELECTED) ;
        if (state & wxLIST_STATE_SELECTED)
        {
            SetItemState(i, 0, wxLIST_STATE_SELECTED);
        }
    }
    SetItemState(sel, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
}

// After a sort has occurred, the pxDocument::m_listItems will have the wrong value.
void pxSearchReportCtrl::ResetDocuments()
{
    long i = 0;
    for (i = 0; i < GetItemCount(); i++)
    {
        pxSearchData* data = (pxSearchData*) GetItemData(i);
        pxDocument* doc = wxDynamicCast(data->m_object, pxDocument);
        if (doc)
            doc->SetListItem(i);
    }
}

