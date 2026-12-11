/////////////////////////////////////////////////////////////////////////////
// Name:        iphone_app.cpp
// Purpose:     App-related proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-18
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "symbols.h"

#if wbUSE_IPHONE

#include "iphone_app.h"

IMPLEMENT_DYNAMIC_CLASS(wbIPAppProxy, wbAppProxy)

wbIPAppProxy::~wbIPAppProxy()
{
}

/// Adds properties
void wbIPAppProxy::AddProperties(wbProxy* parent)
{
    wbAppProxy::AddProperties(parent);

    wbProperty* prop = GetProperties().FindProperty(wxT("Base class"));
    
    prop->SetDescription(_("The base class of the application class - normally wxMoApp"));
    prop->SetValue(wxString(wxT("wxMoApp")));

    wxArrayString hChoices;
    hChoices.Add(wxT("wxMoApp"));
    prop->SetChoices(hChoices);
}

#endif
    // wbUSE_IPHONE
