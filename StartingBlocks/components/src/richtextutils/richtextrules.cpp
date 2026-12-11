/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextrules.h
// Purpose:     A rule system for resetting field variables and other actions.
// Author:      Julian Smart
// Modified by:
// Created:     2014-04-24
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#include "wx/arrimpl.cpp"
#include "wx/tokenzr.h"
#include "wx/hashmap.h"
#include "wx/module.h"
#include "wx/datstrm.h"
#include "language/encodings.h"

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtextrules.h"

#ifndef WX_PRECOMP
#endif

#include "wx/filename.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"

WX_DEFINE_OBJARRAY(wxRichTextContentRuleTermArray);

void wxRichTextContentRuleTerm::Copy(const wxRichTextContentRuleTerm& t)
{
    m_type = t.m_type;
    m_properties = t.m_properties;
}

bool wxRichTextContentRuleTerm::operator==(const wxRichTextContentRuleTerm& t) const
{
    return (m_type == t.m_type && m_properties == t.m_properties);
}
    
void wxRichTextContentRuleTerm::Init()
{
}

WX_DEFINE_OBJARRAY(wxRichTextContentRuleArray)

void wxRichTextContentRule::Copy(const wxRichTextContentRule& rule)
{
    m_name = rule.m_name;
    m_tags = rule.m_tags;
    m_description = rule.m_description;
    m_conditions = rule.m_conditions;
    m_actions = rule.m_actions;
}

bool wxRichTextContentRule::operator==(const wxRichTextContentRule& rule) const
{
    if (!(m_name == rule.m_name && m_description == rule.m_description && m_tags == rule.m_tags))
        return false;

    if (m_conditions.GetCount() != rule.m_conditions.GetCount())
        return false;

    if (m_actions.GetCount() != rule.m_actions.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_conditions.GetCount(); i++)
    {
        if (!(m_conditions[i] == rule.m_conditions[i]))
            return false;
    }

    for (i = 0; i < m_actions.GetCount(); i++)
    {
        if (!(m_actions[i] == rule.m_actions[i]))
            return false;
    }

    return true;
}
    
void wxRichTextContentRule::Init()
{
}

wxRichTextContentRuleTermArray wxRichTextContentRuleRegistry::sm_formTemplates;

/// Initialize
void wxRichTextContentRuleRegistry::Init()
{
}

/// Copy
void wxRichTextContentRuleRegistry::Copy(const wxRichTextContentRuleRegistry& reg)
{
    m_rules = reg.m_rules;
}

/// Add a rule
void wxRichTextContentRuleRegistry::AddRule(const wxRichTextContentRule& rule)
{
    m_rules.Add(rule);
}

/// Find the index for a rule name
int wxRichTextContentRuleRegistry::Find(const wxString& name) const
{
    int i;
    for (i = 0; i < (int) m_rules.GetCount(); i++)
    {
        if (m_rules[i].m_name == name)
            return i;
    }
    return -1;
}

/// Find rule by name
wxRichTextContentRule* wxRichTextContentRuleRegistry::FindRuleByName(const wxString& name) const
{
    int idx = Find(name);
    if (idx != wxNOT_FOUND)
        return & m_rules[idx];
    else
        return NULL;
}

// Find a form template for editing a condition or action
wxRichTextContentRuleTerm* wxRichTextContentRuleRegistry::FindFormTemplate(const wxString& formName)
{
    int i;
    for (i = 0; i < (int) sm_formTemplates.GetCount(); i++)
    {
        if (sm_formTemplates[i].m_type == formName)
            return & sm_formTemplates[i];
    }
    return NULL;
}


#endif
  // wxHAVE_RICHTEXT2

