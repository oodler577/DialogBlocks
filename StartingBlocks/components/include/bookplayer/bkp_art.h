/////////////////////////////////////////////////////////////////////////////
// Name:        bkp_art.h
// Purpose:     Book player framework - art customisation classes
// Author:      Julian Smart
// Modified by: 
// Created:     2009-02-27
// RCS-ID:      
// Copyright:   (c) Julian Smart
// Licence:   	wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _BKP_ART_H_
#define _BKP_ART_H_

/*
 * Includes
 */
 
 #include "wx/bitmap.h"

/*
 * Styles, identifiers and types
 */
 
#define wxBKP_OPEN_BUTTON       wxT("wxBKP_OPEN_BUTTON")
#define wxBKP_BACK_BUTTON       wxT("wxBKP_BACK_BUTTON")
#define wxBKP_FORWARD_BUTTON    wxT("wxBKP_FORWARD_BUTTON")
#define wxBKP_BACK_BUTTON       wxT("wxBKP_BACK_BUTTON")
#define wxBKP_PREVIOUS_BUTTON   wxT("wxBKP_PREVIOUS_BUTTON")
#define wxBKP_NEXT_BUTTON       wxT("wxBKP_NEXT_BUTTON")
#define wxBKP_OPTIONS_BUTTON    wxT("wxBKP_OPTIONS_BUTTON")
#define wxBKP_PLAY_BUTTON       wxT("wxBKP_PLAY_BUTTON")
#define wxBKP_PAUSE_BUTTON      wxT("wxBKP_PAUSE_BUTTON")
#define wxBKP_STOP_BUTTON       wxT("wxBKP_STOP_BUTTON")
#define wxBKP_HOME_BUTTON       wxT("wxBKP_HOME_BUTTON")

/**
    @class wxBookPlayerArtProvider
    An art provider class to allow customisation of artwork, for example
    for the toolbar.
 */

class wxBookPlayerArtProvider: public wxObject
{
    DECLARE_DYNAMIC_CLASS(wxBookPlayerArtProvider)
public:
    wxBookPlayerArtProvider() { Init(); }
    ~wxBookPlayerArtProvider() {}

    void Init() { }
    
    /// Provide a bitmap
    virtual wxBitmap GetBitmap(const wxString& name, const wxSize& sz = wxDefaultSize);

protected:
};

#endif
    // _BKP_ART_H_
