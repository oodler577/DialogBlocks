/////////////////////////////////////////////////////////////////////////////
// Name:        iphone_app.h
// Purpose:     iPhone app class
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-18
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_IPHONE_APP_H_
#define _WB_IPHONE_APP_H_

#include "wbproxyapp.h"

/*!
 * App proxy class (in-editor).
 * Should really derive from wbTopLevelWindowProxy but
 * for now we just share using this hierarchy.
 */

class wbIPAppProxy: public wbAppProxy
{
DECLARE_DYNAMIC_CLASS(wbIPAppProxy)

public:
 
    wbIPAppProxy() { SetTreeTitle(wxT("wxMoApp")); }
    wbIPAppProxy(const wbIPAppProxy& proxy): wbAppProxy(proxy)
    {
    }
    ~wbIPAppProxy();

    /// Clone the object
    virtual wbProxy* Clone() { return new wbIPAppProxy(*this); }

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

protected:
};

#endif
    // _WB_IPHONE_APP_H_

