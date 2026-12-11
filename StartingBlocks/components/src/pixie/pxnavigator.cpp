/////////////////////////////////////////////////////////////////////////////
// Name:        pxnavigator.cpp
// Purpose:     UI framework general project navigator base class
// Author:      Julian Smart
// Modified by:
// Created:     2009-10-23
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "pixie/pxnavigator.h"

IMPLEMENT_CLASS(pxProjectNavigator, wxObject)
IMPLEMENT_CLASS(pxNavigatorItem, wxObject)
IMPLEMENT_CLASS(pxCustomNavigatorData, wxEvtHandler)

// Select the given document
bool pxProjectNavigator::SelectDocument(pxDocument* doc)
{
    if (doc->GetNavigatorItem())
    {
        bool ret = SelectItem(doc->GetNavigatorItem());
        if (ret && doc->GetView())
        {
            doc->GetView()->PostDocumentSelection();
        }
        return ret;
    }
    else
        return false;
}

// Ensure the given document is visible in the project navigator
bool pxProjectNavigator::EnsureDocumentVisible(pxDocument* doc)
{
    if (doc->GetNavigatorItem())
        return EnsureItemVisible(doc->GetNavigatorItem());
    else
        return false;
}

// Update the text and image in the given item and all of its children
bool pxProjectNavigator::UpdateItemLabels(pxNavigatorItem* item)
{
    UpdateItemLabel(item);

    pxNavigatorItemArray children = GetChildren(item);

    size_t i;
    for (i = 0; i < children.GetCount(); i++)
    {
        pxNavigatorItem* child = children[i];
        UpdateItemLabels(child);
    }

    return true;
}

pxNavigatorItem::pxNavigatorItem(pxDocument* doc, pxCustomNavigatorData* data)
{
    Init(); m_doc = doc; m_customData = data;
}

pxNavigatorItem::~pxNavigatorItem()
{
    if (m_customData)
    {
        delete m_customData;
        m_customData = NULL;
    }
}
