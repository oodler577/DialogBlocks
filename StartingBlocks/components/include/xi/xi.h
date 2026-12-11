/////////////////////////////////////////////////////////////////////////////
// Name:        xi.h
// Purpose:     XML Interpreter: a simple interpretation/evaluation system
//              to add customisation to an application.
// Author:      Julian Smart
// Modified by:
// Created:     2015-01-02
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef __XI_H__
#define __XI_H__

class wxOutputStream;
class wxDataOutputStream;
class wxInputStream;
class wxDataInputStream;
class wxXmlDocument;
class xiCommandHandler;

/**
    @class xiInterpreter
 
 */

class xiInterpreter: public wxObject
{
    DECLARE_CLASS(xiInterpreter)
public:
    enum { FAILURE, SUCCESS, FINISH };

    xiInterpreter() { Init(); }
    xiInterpreter(const xiInterpreter& info) { Copy(info); }
    virtual ~xiInterpreter();

    void Init();
    void Copy(const xiInterpreter& info);
    void operator=(const xiInterpreter& info) { Copy(info); }

    bool LoadFromFile(const wxString& filename);
    bool LoadFromString(const wxString& str);

    void Log(const wxString& str);
    const wxString& GetLog() const { return m_log; }
    void ClearLog() { m_log = wxEmptyString; }

    /// Execute the XML tree
    virtual bool Execute();
    virtual int ExecuteNode(wxXmlNode* node);
    virtual int ExecuteNodeSequence(wxXmlNode* node);

    /// Interpret a condition
    virtual wxVariant InterpretCondition(wxXmlNode* node);

    /// Variable access - override in derived class
    virtual bool HasVariable(const wxString& name);
    virtual wxVariant GetVariableValue(const wxString& name);
    virtual void SetVariableValue(const wxString& name, const wxVariant& value);

    bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream);
    bool Load(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Returns the command handlers
    static wxList& GetHandlers() { return sm_handlers; }

    /// Adds a handler to the end
    static void AddHandler(xiCommandHandler *handler);

    /// Inserts a handler at the front
    static void InsertHandler(xiCommandHandler *handler);

    /// Removes a handler
    static bool RemoveHandler(const wxString& name);

    /// Finds a handler by name
    static xiCommandHandler *FindHandler(const wxString& name);

    /// Clean up handlers
    static void CleanUpHandlers();

    /// Initialise the standard handlers
    static void InitStandardHandlers();

    /// Command handlers
    static wxList           sm_handlers;

    wxXmlDocument*  m_document;
    wxString        m_log;
};

/**
    @class xiCommandHandler
 
 */

class xiCommandHandler: public wxObject
{
public:
    xiCommandHandler(const wxString& name) { m_name = name; }
    ~xiCommandHandler() {}

    virtual int Execute(wxXmlNode* node, xiInterpreter* xi) { return xiInterpreter::FAILURE; }

    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    wxString    m_name;
};

#endif
    // __XI_H__
