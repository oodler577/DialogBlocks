/////////////////////////////////////////////////////////////////////////////
// Name:        pmreportctrl.cpp
// Purpose:     Search report control classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmreportctrl.cpp,v 1.1 2005/12/01 06:51:03 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "guide/pmreportctrl.h"

IMPLEMENT_CLASS(pmSearchReportCtrl, wxListCtrl)

BEGIN_EVENT_TABLE(pmSearchReportCtrl, wxListCtrl)
    EVT_LIST_ITEM_SELECTED(pmID_SEARCH_LIST_CTRL, pmSearchReportCtrl::OnSelChanged)
    EVT_LIST_COL_CLICK(pmID_SEARCH_LIST_CTRL, pmSearchReportCtrl::OnColClick)
END_EVENT_TABLE()

// Define my frame constructor
pmSearchReportCtrl::pmSearchReportCtrl(wxWindow *parent, wxWindowID id, const wxPoint& pos, const wxSize& size,
    long style):
  wxListCtrl(parent, id, pos, size, style)
{
    SetImageList(& pmGetProjectManager().GetImageList(), wxIMAGE_LIST_SMALL);

    InsertColumn(0, _("Title"), wxLIST_FORMAT_LEFT, 100);
    InsertColumn(1, _("Created"), wxLIST_FORMAT_LEFT, 100);
    InsertColumn(2, _("Parent"), wxLIST_FORMAT_LEFT, 200);
}

pmSearchReportCtrl::~pmSearchReportCtrl()
{
    SetImageList(NULL, wxIMAGE_LIST_SMALL);
    pmGetProjectManager().SetListCtrl(NULL);
}

void pmSearchReportCtrl::OnSelChanged(wxListEvent& event)
{
    long itemId = event.m_itemIndex;

    pmSearchData* data = (pmSearchData*) GetItemData(itemId);
    if (data)
        pmGetProjectManager().DisplaySearchItem(*data);
}

// Sort function
#ifndef CALLBACK
#define CALLBACK
#endif

int CALLBACK pmSortFunc(long data1, long data2, long data)
{
    pmSearchData* searchData1 = (pmSearchData*) data1;
    pmSearchData* searchData2 = (pmSearchData*) data2;

    pmDocument* doc1 = wxDynamicCast(searchData1->m_object, pmDocument);
    pmDocument* doc2 = wxDynamicCast(searchData2->m_object, pmDocument);

    if (doc1 && doc2)
        return pmGetProjectManager().CompareItems(doc1, doc2, (int) data);
    else
        // TODO: allow custom modules to sort their items
        return wxStricmp(searchData1->m_title, searchData2->m_title);
}

void pmSearchReportCtrl::OnColClick(wxListEvent& event)
{
    wxBusyCursor busy;

    SortItems((wxListCtrlCompare) pmSortFunc, (long) event.m_col);
    ResetDocuments();
}

void pmSearchReportCtrl::SetSelection(long sel)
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

// After a sort has occurred, the pmDocument::m_listItems will have the wrong value.
void pmSearchReportCtrl::ResetDocuments()
{
    long i = 0;
    for (i = 0; i < GetItemCount(); i++)
    {
        pmSearchData* data = (pmSearchData*) GetItemData(i);
        pmDocument* doc = wxDynamicCast(data->m_object, pmDocument);
        if (doc)
            doc->SetListItem(i);
    }
}

