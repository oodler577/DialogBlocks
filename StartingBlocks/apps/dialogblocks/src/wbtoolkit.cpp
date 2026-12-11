/////////////////////////////////////////////////////////////////////////////
// Name:        wbtoolkit.cpp
// Purpose:     Base class for toolkit description - what palettes are displayed,
//              how proxies are created, how the editor is created, etc.
//              This allows for switching between different behaviours - iPhone
//              development is different from a standard app, for example.
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-13
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wbproxy.h"
#include "wbtoolkit.h"

wbAppKindNames::wbAppKindNames(const wxString& name1, const wxString& name2,
        const wxString& name3, const wxString& name4)
{
    if (!name1.IsEmpty())
        m_strings.Add(name1);
    if (!name2.IsEmpty())
        m_strings.Add(name2);
    if (!name3.IsEmpty())
        m_strings.Add(name3);
    if (!name4.IsEmpty())
        m_strings.Add(name4);
}

// Initializes the new proxy by calling its Create function
wbProxy* wbToolkit::InitProxy(wbProxy* proxy, wbProxy* parent)
{
    if (!proxy->Create(parent))
    {
        delete proxy;
        return NULL;
    }
    else
        return proxy;
}
