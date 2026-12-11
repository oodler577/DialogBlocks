/////////////////////////////////////////////////////////////////////////////
// Name:        xi.cpp
// Purpose:     XML Interpreter: a simple interpretation/evaluation system
//              to add customisation to an application.
// Author:      Julian Smart
// Modified by:
// Created:     2015-01-02
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

/*

Bool terms:

<variable-set name="Type"/>
<variable-eq name="Type" value="Article"/>
<variable-eq name="Type" value="?*"/> ; Alternative way to say if not empty

Example syntax:

<?xml version="1.0" encoding="UTF-8"?>
<xi version="1.0.0.0">

    <if>
        <cond>
            <variable-eq name="Type" value="Article"/>
        </cond>
        <then>
            <write if-variable-set="Author">
               <variable name="Author"/>
               ", "
            </write>
        </then>
        <else>
            <write>
            No author
            </write>
        </else>
        <finish/>
    </if>

</xi>

*/

#include "pch/pch.h"

#include "wx/datstrm.h"
//#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"
#include "wx/sstream.h"
#include "wx/xml/xml.h"
#include "xmlutils/xmlparser.h"

#include "xi/xi.h"

#if !wxCHECK_VERSION(2,9,0)
#define GetAttribute GetPropVal
#define HasAttribute HasProp
#endif

wxList xiInterpreter::sm_handlers;

IMPLEMENT_CLASS(xiInterpreter, wxObject)

xiInterpreter::~xiInterpreter()
{
    delete m_document;
}

void xiInterpreter::Init()
{
    m_document = NULL;
}

void xiInterpreter::Copy(const xiInterpreter& info)
{
    if (m_document)
        delete m_document;
     m_document = NULL;
     
     if (info.m_document)
        m_document = new wxXmlDocument(*(info.m_document));
}

bool xiInterpreter::Save(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return true;
}

bool xiInterpreter::Load(wxInputStream& stream, wxDataInputStream& dataStream)
{
    return true;
}

bool xiInterpreter::LoadFromFile(const wxString& filename)
{
    wxFileInputStream stream(filename);
    if (m_document)
        delete m_document;
    m_document = new wxXmlDocument;
    return m_document->Load(stream);
}

bool xiInterpreter::LoadFromString(const wxString& str)
{
    wxStringInputStream stream(str);
    if (m_document)
        delete m_document;
    m_document = new wxXmlDocument;
    return m_document->Load(stream);
}

void xiInterpreter::Log(const wxString& str)
{
    if (!m_log.IsEmpty())
        m_log << wxT("\n");
    m_log << str;
}

/// Adds a handler to the end
void xiInterpreter::AddHandler(xiCommandHandler *handler)
{
    sm_handlers.Append(handler);
}

/// Inserts a handler at the front
void xiInterpreter::InsertHandler(xiCommandHandler *handler)
{
    sm_handlers.Insert( handler );
}

/// Removes a handler
bool xiInterpreter::RemoveHandler(const wxString& name)
{
    xiCommandHandler *handler = FindHandler(name);
    if (handler)
    {
        sm_handlers.DeleteObject(handler);
        delete handler;
        return true;
    }
    else
        return false;
}

/// Finds a handler by name
xiCommandHandler* xiInterpreter::FindHandler(const wxString& name)
{
    wxList::compatibility_iterator node = sm_handlers.GetFirst();
    while (node)
    {
        xiCommandHandler *handler = (xiCommandHandler*)node->GetData();
        if (handler->GetName().Lower() == name.Lower()) return handler;

        node = node->GetNext();
    }
    return NULL;
}

void xiInterpreter::InitStandardHandlers()
{
}

void xiInterpreter::CleanUpHandlers()
{
    wxList::compatibility_iterator node = sm_handlers.GetFirst();
    while (node)
    {
        xiCommandHandler* handler = (xiCommandHandler*)node->GetData();
        wxList::compatibility_iterator next = node->GetNext();
        delete handler;
        node = next;
    }

    sm_handlers.Clear();
}

// Execute the XML tree
bool xiInterpreter::Execute()
{
    if (!m_document)
    {
        Log(_("No or bad document."));
        return false;
    }

    if (m_document->GetRoot()->GetName() != wxT("xi"))
    {
        Log(_("The top-level element must be 'xi'."));
        return false;
    }

    return ExecuteNode(m_document->GetRoot()) != FAILURE;
}

int xiInterpreter::ExecuteNode(wxXmlNode* node)
{
    wxString name = node->GetName();
    bool handleChildren = true;
    if (name == wxT("xi"))
    {
    }
    else if (name == wxT("comment"))
    {
        handleChildren = false;
    }
    else if (name == wxT("if"))
    {
        handleChildren = false;
    
        wxXmlNode* condNode = wxXMLParser::FindChildNode(wxT("cond"), node);
        wxXmlNode* thenNode = wxXMLParser::FindChildNode(wxT("then"), node);
        wxXmlNode* elseNode = wxXMLParser::FindChildNode(wxT("else"), node);

        if (!condNode)
        {
            Log(_("'If' command requires a 'cond' element."));
            return FAILURE;
        }
        if (!thenNode)
        {
            Log(_("'If' command requires a 'then' element."));
            return FAILURE;
        }

        wxVariant condResult = InterpretCondition(condNode);
        if (condResult.IsNull())
            return FAILURE;

        if (condResult.GetBool())
        {
            int status = ExecuteNodeSequence(thenNode);
            if (status == FAILURE || status == FINISH)
            {
                return status;
            }
        }
        else
        {
            if (elseNode)
            {
                int status = ExecuteNodeSequence(elseNode);
                if (status == FAILURE || status == FINISH)
                {
                    return status;
                }
            }
        }
        
        handleChildren = false;
    }
    else if (name == wxT("set"))
    {
        handleChildren = false;
        if (!node->HasAttribute(wxT("name")))
        {
            Log(wxString::Format(_("Missing attribute '%s' in operator '%s'."), wxT("name"), name.c_str()));
            return FAILURE;
        }
        if (!(node->HasAttribute(wxT("value-of"))||node->HasAttribute(wxT("value"))))
        {
            Log(wxString::Format(_("Missing attribute '%s' in operator '%s'."), wxT("value/value-of"), name.c_str()));
            return FAILURE;
        }
        wxString varName = node->GetAttribute(wxT("name"), wxEmptyString);
        wxString otherVarName = node->GetAttribute(wxT("value-of"), wxEmptyString);
        wxString value = node->GetAttribute(wxT("value"), wxEmptyString);

        if (!otherVarName.IsEmpty())
            value = GetVariableValue(otherVarName).GetString();
        SetVariableValue(varName, value);
        return SUCCESS;
    }
    else if (name == wxT("finish"))
        return FINISH;
    else
    {
        xiCommandHandler* handler = FindHandler(name);
        if (handler)
        {
            int status = handler->Execute(node, this);
            if (status == FAILURE || status == FINISH)
            {
                return status;
            }
            handleChildren = false;
        }
        else
        {
            Log(wxString::Format(_("Unrecognised command '%s'."), name.c_str()));
            return FAILURE;
        }
    }

    if (handleChildren)
    {
        wxXmlNode* child = node->GetChildren();
        while (child)
        {
            int status = ExecuteNode(child);
            if (status == FAILURE || status == FINISH)
            {
                return status;
            }

            child = child->GetNext();
        }
    }
    
    return SUCCESS;
}

int xiInterpreter::ExecuteNodeSequence(wxXmlNode* node)
{
    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        int status = ExecuteNode(child);
        if (status == FAILURE || status == FINISH)
        {
            return status;
        }

        child = child->GetNext();
    }
    
    return SUCCESS;
}

// Interpret a condition
wxVariant xiInterpreter::InterpretCondition(wxXmlNode* node)
{
    wxVariant var;

    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        wxString name(child->GetName());

        if (name == wxT("and") || name == wxT("or"))
        {
            wxXmlNode* arg1 = child->GetChildren() ? child->GetChildren() : NULL;
            wxXmlNode* arg2 = arg1 ? arg1->GetNext() : NULL;
            if (!arg1 || !arg2)
            {
                Log(wxString::Format(_("Operator '%s' needs two arguments."), name.c_str()));
                return var;
            }
            wxVariant var1 = InterpretCondition(arg1);
            wxVariant var2 = InterpretCondition(arg2);
            if (var1.IsNull() || var2.IsNull())
                return FAILURE;
            if (name == wxT("and"))
                var = (bool) (var1.GetBool() && var2.GetBool());
            else
                var = (bool) (var1.GetBool() || var2.GetBool());
            return var;
        }
        else if (name == wxT("not"))
        {
            wxXmlNode* arg1 = child->GetChildren() ? child->GetChildren() : NULL;
            if (!arg1)
            {
                Log(wxString::Format(_("Operator '%s' needs one argument."), name.c_str()));
                return var;
            }
            wxVariant var1 = InterpretCondition(arg1);
            if (var1.IsNull())
                return FAILURE;
            var = (bool) (!var1.GetBool());
            return var;
        }
        else if (name == wxT("eq") || name == wxT("neq"))
        {
            wxXmlNode* arg1 = child->GetChildren() ? child->GetChildren() : NULL;
            wxXmlNode* arg2 = arg1 ? arg1->GetNext() : NULL;
            if (!arg1 || !arg2)
            {
                Log(wxString::Format(_("Operator '%s' needs two arguments."), name.c_str()));
                return var;
            }
            wxVariant var1 = InterpretCondition(arg1);
            wxVariant var2 = InterpretCondition(arg2);
            if (var1.IsNull() || var2.IsNull())
                return FAILURE;
            if (name == wxT("eq"))
                var = (bool) (var1 == var2);
            else
                var = (bool) (!(var1 == var2));
            return var;
        }
        else if (name == wxT("variable"))
        {
            if (!child->HasAttribute(wxT("name")))
            {
                Log(wxString::Format(_("Missing attribute '%s' in operator '%s'."), wxT("name"), name.c_str()));
                return var;
            }

            wxString varName = child->GetAttribute(wxT("name"), wxEmptyString);
            var = GetVariableValue(varName);
            return var;
        }
        else if (name == wxT("variable-eq") || name == wxT("variable-neq"))
        {
            if (!child->HasAttribute(wxT("name")))
            {
                Log(wxString::Format(_("Missing attribute '%s' in operator '%s'."), wxT("name"), name.c_str()));
                return var;
            }
            if (!child->HasAttribute(wxT("value")))
            {
                Log(wxString::Format(_("Missing attribute '%s' in operator '%s'."), wxT("value"), name.c_str()));
                return var;
            }

            wxString varName = child->GetAttribute(wxT("name"), wxEmptyString);
            wxVariant varValue = GetVariableValue(varName);
            if (varValue.IsNull())
                return FAILURE;

            wxString value = child->GetAttribute(wxT("value"), wxEmptyString);
            if (name == wxT("variable-eq"))
                var = (bool) (varValue.GetString().Lower() == value.Lower());
            else
                var = (bool) (varValue.GetString().Lower() != value.Lower());
            return var;
        }
        else if (child->GetType() == wxXML_TEXT_NODE)
        {
            wxString content = child->GetContent();
            var = content;
            return var;
        }
        else
        {
            Log(wxString::Format(_("Unrecognised operator '%s'."), name.c_str()));
            return var;
        }

        child = child->GetNext();
    }

    return var;
}

// Variable access - override in derived class
bool xiInterpreter::HasVariable(const wxString& WXUNUSED(name))
{
    return false;
}

wxVariant xiInterpreter::GetVariableValue(const wxString& WXUNUSED(name))
{
    return wxVariant();
}

void xiInterpreter::SetVariableValue(const wxString& WXUNUSED(name), const wxVariant& WXUNUSED(value))
{
}
