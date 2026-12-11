/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextrules.h
// Purpose:     A rule system for resetting field variables and other actions.
// Author:      Julian Smart
// Modified by:
// Created:     2014-04-24
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTRULES_H_
#define _WX_RICHTEXTRULES_H_

/*!
 * Includes
 */

#include "wx/dynarray.h"
#include "wx/richtext/richtextbuffer.h"
#include "wx/richtext/richtextstyles.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextspecial.h"
#include "propertyeditor/propertyeditor.h"

/*
  @class wxRichTextContentRuleTerm
 
  This class describes the condition or action of a rule.
 */

class wxRichTextContentRuleTerm: public wxObject
{
public:
    wxRichTextContentRuleTerm() { Init(); }
    wxRichTextContentRuleTerm(const wxRichTextContentRuleTerm& t) { Init(); Copy(t); }

    void Copy(const wxRichTextContentRuleTerm& t);
    void operator=(const wxRichTextContentRuleTerm& t) { Copy(t); }
    bool operator==(const wxRichTextContentRuleTerm& t) const;
    
    void Init();

    const wxString& GetType() const { return m_type; }
    void SetType(const wxString& type) { m_type = type; }

    wxRichTextProperties& GetProperties() { return m_properties; }
    const wxRichTextProperties& GetProperties() const { return m_properties; }
    void SetProperties(const wxRichTextProperties& properties) { m_properties = properties; }

public:
    
    wxString                m_type;
    wxRichTextProperties    m_properties;
};

WX_DECLARE_OBJARRAY(wxRichTextContentRuleTerm, wxRichTextContentRuleTermArray);

/*
  @class wxRichTextContentRule
 
  This class describes a rule to be applied to content to transform it in some way.
 */

class wxRichTextContentRule: public wxObject
{
public:
    wxRichTextContentRule() { Init(); }
    wxRichTextContentRule(const wxRichTextContentRule& rule) { Init(); Copy(rule); }

    void Copy(const wxRichTextContentRule& rule);
    void operator=(const wxRichTextContentRule& rule) { Copy(rule); }
    bool operator==(const wxRichTextContentRule& rule) const;
    
    void Init();

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    const wxString& GetTags() const { return m_tags; }
    void SetTags(const wxString& tags) { m_tags = tags; }

    wxRichTextContentRuleTermArray& GetConditions() { return m_conditions; }
    const wxRichTextContentRuleTermArray& GetConditions() const { return m_conditions; }
    void SetConditions(const wxRichTextContentRuleTermArray& c) { m_conditions = c; }

    wxRichTextContentRuleTermArray& GetActions() { return m_actions; }
    const wxRichTextContentRuleTermArray& GetActions() const { return m_actions; }
    void SetActions(const wxRichTextContentRuleTermArray& c) { m_actions = c; }

public:
    
    wxString                            m_name;
    wxString                            m_description;

    wxRichTextContentRuleTermArray      m_conditions;
    wxRichTextContentRuleTermArray      m_actions;

    wxString                            m_tags;
};

WX_DECLARE_OBJARRAY(wxRichTextContentRule, wxRichTextContentRuleArray);

/*
  @class wxRichTextContentRuleRegistry
 
  A registry of rules.

 */

class wxRichTextContentRuleRegistry: public wxObject
{
public:    
    wxRichTextContentRuleRegistry() { Init(); }
    wxRichTextContentRuleRegistry(const wxRichTextContentRuleRegistry& reg) { Copy(reg); }

    /// Initialize
    void Init();

    /// Copy
    void Copy(const wxRichTextContentRuleRegistry& reg);
    
    /// Add a rule
    void AddRule(const wxRichTextContentRule& rule);

    /// Find the index for a rule name
    int Find(const wxString& name) const;

    /// Find rule by name
    wxRichTextContentRule* FindRuleByName(const wxString& name) const;

    /// Returns the number of rules
    size_t GetCount() const { return m_rules.GetCount(); }
    
    /// Returns the rule array
    const wxRichTextContentRuleArray& GetRules() const { return m_rules; }
    wxRichTextContentRuleArray& GetRules() { return m_rules; }

    /// Returns a rule
    const wxRichTextContentRule& GetRule(size_t i) const { return m_rules[i]; }
    wxRichTextContentRule& GetRule(size_t i) { return m_rules[i]; }

    /// These will provide templates for editing the conditions and actions using a property editor
    static void AddFormTemplate(const wxRichTextContentRuleTerm& templ) { sm_formTemplates.Add(templ); }

    /// Find a form template for editing a condition or action
    static wxRichTextContentRuleTerm* FindFormTemplate(const wxString& formName);

public:    
    wxRichTextContentRuleArray  m_rules;

    // These will provide templates for editing the conditions and actions using a property editor
    static wxRichTextContentRuleTermArray sm_formTemplates;
};


#endif
    // _WX_RICHTEXTRULES_H_
