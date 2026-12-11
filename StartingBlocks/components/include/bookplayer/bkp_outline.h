/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_outline.h
// Purpose:     Book player framework - outline class
// Author:      Julian Smart
// Modified by: 
// Created:     2009-02-27
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_OUTLINE_H_
#define _BKP_OUTLINE_H_

#include "wx/treectrl.h"
#include "wx/imaglist.h"

#include "bookplayer/bkp_book.h"
#include "bookplayer/bkp_view.h"

#include "uiutils/namedimagelist.h"

class wxBookPlayerOutlineData;

/**
    @class wxBookPlayerOutlineCtrl
    The tree view window
 */

class wxBookPlayerOutlineCtrl: public wxTreeCtrl
{
 public:

    wxBookPlayerOutlineCtrl(wxWindow *parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, const long style = wxTR_HAS_BUTTONS | wxTR_SINGLE);
    ~wxBookPlayerOutlineCtrl();

//// Event handlers

    void OnSelChanged(wxTreeEvent& event);
    void OnItemExpanded(wxTreeEvent& event);
    void OnRightDown(wxMouseEvent& event);

    void OnLeftClick(wxMouseEvent& event);
    void OnBeginDrag(wxTreeEvent& event);
    void OnEndDrag(wxTreeEvent& event);

//// Accessors
    //wxImageListManager& GetNamedImageList() { return m_namedImageList; }
    wxNamedImageList& GetNamedImageList() { return m_namedImageList; }
    wxBitmapPackStore GetImageStore() { return m_imageStore; }

    // Use DPI-appropriate size
    wxSize GetImageListSize() const;

//// Operations
    // For temporary disabling to avoid recursion and
    // other unwanted invocation of handlers
    void SetHandlersActive(bool active) { m_handlersActive = active; }
    bool GetHandlersActive() const { return m_handlersActive; }

    // Update images according to current view
    void UpdateImageList();

    // Create the menus
    void CreateMenus();

protected:
    //wxImageListManager  m_namedImageList;
    wxBitmapPackStore m_imageStore;
    wxNamedImageList    m_namedImageList;
    bool                m_handlersActive; // Don't respond to event handlers

DECLARE_EVENT_TABLE()
};

#endif
    // _BKP_OUTLINE_H_
