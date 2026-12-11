/////////////////////////////////////////////////////////////////////////////
// Name:        wbtoolkit_iphone.h
// Purpose:     A class that knows how to create proxies for iPhone
//              elements.
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-09
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBTOOLKIT_IPHONE_H_
#define _WB_WBTOOLKIT_IPHONE_H_

#include "symbols.h"

#include "wbtoolkit.h"

/*
    @class wbIPhoneToolkit

    iPhone toolkit module.
  */

class wbIPhoneToolkit: public wbToolkit
{
public:
    wbIPhoneToolkit();

    /// Called to create a proxy given an identifier. Return the proxy in newProxy,
    /// and return false only if not processed.
    virtual bool CreateProxy(wbElementDescriptions* descriptions, int id, wbDialogDocument* doc, wbProxy** newProxy);

    /// Implement to add elements to the descriptions object.
    virtual bool AddElements(wbElementDescriptions* elements);

    /// Implement to provide base classes for the New Dialog dialog.
    virtual wxArrayString GetBaseClassesForNewElement(wbElementDescriptions* elements, int id);

    /// Implement to provide the id of the app class to create for this toolkit/app kind.
    virtual int GetAppId();
};

#endif
    // _WB_WBTOOLKIT_IPHONE_H_

