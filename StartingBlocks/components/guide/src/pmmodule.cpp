/////////////////////////////////////////////////////////////////////////////
// Name:        pmmodule.cpp
// Purpose:     A class representing a chunk of functionality.
// Author:      Julian Smart
// Modified by:
// Created:     2002-11-07
// RCS-ID:      $Id: pmmodule.cpp,v 1.2 2007/11/07 08:01:13 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/hash.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmmodule.h"

#include "wx/listimpl.cpp"

WX_DEFINE_LIST(pmModuleList);

IMPLEMENT_CLASS(pmModule, wxEvtHandler)

pmModuleList pmModule::m_modules;

pmModule::pmModule(): m_priority(pmMEDIUM_PRIORITY)
{
}

void pmModule::RegisterModule(pmModule* module)
{
	// Put in priority order
    pmModuleList::Node *node;
    for ( node = m_modules.GetFirst(); node; node = node->GetNext() )
    {
		if (module->GetPriority() >= node->GetData()->GetPriority())
		{
			m_modules.Insert(node, module);
			return;
		}
	}

    m_modules.Append(module);
}

void pmModule::UnregisterModule(pmModule* module)
{
    m_modules.DeleteObject(module);
}

// Collect up all module-derived classes, create an instance of each,
// and register them.
void pmModule::RegisterModules()
{
#if wxCHECK_VERSION(2,9,0)

    for (wxClassInfo::const_iterator it  = wxClassInfo::begin_classinfo(),
                                     end = wxClassInfo::end_classinfo();
         it != end; ++it)
    {
        const wxClassInfo* classInfo = *it;

        if ( classInfo->IsKindOf(CLASSINFO(pmModule)) &&
             (classInfo != CLASSINFO(pmModule)) )
        {
            pmModule* module = (pmModule *)classInfo->CreateObject();
            wxASSERT_MSG( module != NULL, wxT("You forgot to use IMPLEMENT_DYNAMIC_CLASS."));
            if (module)
                RegisterModule(module);
        }
    }

#else

#if wxCHECK_VERSION(2,5,3) && !wxUSE_OLD_HASH_TABLE
    wxHashTable_Node *node;
#else
    wxNode *node;
#endif
    wxClassInfo* classInfo;

    wxClassInfo::sm_classTable->BeginFind();
    node = wxClassInfo::sm_classTable->Next();
    while (node)
    {
        classInfo = (wxClassInfo *)node->GetData();
        if ( classInfo->IsKindOf(CLASSINFO(pmModule)) &&
             (classInfo != CLASSINFO(pmModule)) )
        {
            pmModule* module = (pmModule *)classInfo->CreateObject();
            wxASSERT_MSG( module != NULL, wxT("You forgot to use IMPLEMENT_DYNAMIC_CLASS."));
            if (module)
                RegisterModule(module);
        }
        node = wxClassInfo::sm_classTable->Next();
    }
#endif
}

bool pmModule::InitializeModules()
{
    // Initialize user-defined modules
    pmModuleList::Node *node;
    for ( node = m_modules.GetFirst(); node; node = node->GetNext() )
    {
        if ( !node->GetData()->Init() )
        {
            // clean up already initialized modules - process in reverse order
            pmModuleList::Node *n;
            for ( n = node->GetPrevious(); n; n = n->GetPrevious() )
            {
                n->GetData()->OnExit();
            }

            return FALSE;
        }
    }

    return TRUE;
}

void pmModule::CleanUpModules()
{
    // Cleanup user-defined modules
    pmModuleList::Node *node;
    for ( node = m_modules.GetFirst(); node; node = node->GetNext() )
    {
        node->GetData()->Exit();
    }

    m_modules.DeleteContents(TRUE);
    m_modules.Clear();
}

/// Finds the module with the given wxClassInfo
pmModule* pmModule::FindModule(wxClassInfo* info)
{
    pmModuleList::Node *node;
    for ( node = m_modules.GetFirst(); node; node = node->GetNext() )
    {
        if (node->GetData()->IsKindOf(info))
            return node->GetData();
    }
    return NULL;
}

