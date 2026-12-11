/////////////////////////////////////////////////////////////////////////////
// Name:        wbcustomcommand.h
// Purpose:     Data structures and window classes for implementing custom
//              commands
// Author:      Julian Smart
// Modified by:
// Created:     2005-11-10
// RCS-ID:      $Id: wbcustomcommand.h,v 1.2 2007/01/16 01:48:16 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBCUSTOMCOMMAND_H_
#define _WB_WBCUSTOMCOMMAND_H_

#include "symbols.h"
#include "wx/image.h"

class wxConfigBase;
class pmProject;
class pmDocument;

/*

An external command can be invoked on these events:

  right-mouse over project tree, click on that command
  invoke from Tools menu
  making read-only file writeable
  before project file opened
  after project file opened
  before project file saved
  after project file saved

An external name has visible name, internal name (id for storing),
and description. Need to store these so we can show current
events and their descriptions.

An external command has these properties:

  name
  description
  list of events applicable to this command
  command
  command-line arguments
  working directory
  command-line or GUI (if command-line, shown in output window)
  auto-show output window when executed
  whether synchronous  

In future: possibly allow [wx]Lua functions to be executed.

 */

/*!
 * wbCustomCommandEvent
 * Holds information about a single event type
 */

class wbCustomCommandEvent: public wxObject
{
public:
    wbCustomCommandEvent(const wbCustomCommandEvent& info)
    {
        Copy(info);
    }
    wbCustomCommandEvent(const wxString& name, const wxString& id, const wxString& descr)
    {
        m_name = name;
        m_id = id;
        m_description = descr;
    }
    void Copy(const wbCustomCommandEvent& info)
    {
        m_name = info.m_name;
        m_id = info.m_id;
        m_description = info.m_description;
    }
    void operator= (const wbCustomCommandEvent& info)
    {
        Copy(info);
    }
    bool operator== (const wbCustomCommandEvent& info) const;

    wxString    m_name; // Visible name
    wxString    m_id;   // canonical name
    wxString    m_description;
};

/*!
 * wbCustomCommandEvents
 */

class wbCustomCommandEvents: public wxObject
{
public:
    wbCustomCommandEvents(const wbCustomCommandEvents& events)
    {
        Copy(events);
    }

    wbCustomCommandEvents()
    {
    }
    ~wbCustomCommandEvents()
    {
        Clear();
    }

    void InitEvents();

    void Clear()
    {
        m_events.DeleteContents(true);
        m_events.Clear();
        m_events.DeleteContents(false);
    }

    void Copy(const wbCustomCommandEvents& events);

    void operator= (const wbCustomCommandEvents& events)
    {
        Copy(events);
    }

    bool operator== (const wbCustomCommandEvents& events) const;

    void AddEvent(wbCustomCommandEvent* event)
    {
        m_events.Append(event);
    }

    size_t GetCount() const { return m_events.GetCount(); }

    wbCustomCommandEvent* GetEvent(int n) const { return (wbCustomCommandEvent*) m_events.Item(n)->GetData(); }

    // Find by id
    wbCustomCommandEvent* FindEvent(const wxString& eventId) const ;

    void RemoveEvent(const wxString& eventId) ;

    // Get list of events
    wxList& GetEvents() { return m_events; }

    wxList      m_events;
};

/*!
 * wbCustomCommandDefinition
 */

class wbCustomCommandDefinition: public wxObject
{
public:
    wbCustomCommandDefinition(const wxString& name = wxEmptyString);
    wbCustomCommandDefinition(const wbCustomCommandDefinition& def)
    {
        Copy(def);
    }
    ~wbCustomCommandDefinition()
    {
    }

    void Copy(const wbCustomCommandDefinition& def);

    void operator= (const wbCustomCommandDefinition& def)
    {
        Copy(def);
    }

    bool operator== (const wbCustomCommandDefinition& def) const;

public:
    wxString                    m_name;
    wxString                    m_description;
    wxArrayString               m_events;
    wxString                    m_command;
    wxString                    m_arguments;
    wxString                    m_workingDir;
    
    bool                        m_isGUI;
    bool                        m_autoShowOutputWindow;
    bool                        m_synchronous;
    int                         m_timeOutSeconds;
};

/*!
 * wbCustomCommandParameters
 * Passed to wbCustomCommandDefinitions::ProcessEvent
 */

class wbCustomCommandParameters
{
public:
    wbCustomCommandParameters(const wxString& eventId = wxEmptyString) { m_eventId = eventId; }

    wxString    m_eventId;
    wxString    m_cmdName;
    wxString    m_filename;
    wxString    m_cppFilename;
    wxString    m_hFilename;
    wxString    m_xrcFilename;
    wxString    m_fullProjectPath;
    wxString    m_projectDir;
    wxString    m_projectName;
};

/*!
 * wbCustomCommandDefinitions
 */

class wbCustomCommandDefinitions: public wxObject
{
public:
    wbCustomCommandDefinitions(const wbCustomCommandDefinitions& defs)
    {
        Copy(defs);
    }

    wbCustomCommandDefinitions() {}
    ~wbCustomCommandDefinitions()
    {
        Clear();
    }

    void Clear()
    {
        m_definitions.DeleteContents(true);
        m_definitions.Clear();
        m_definitions.DeleteContents(false);
    }

    void operator= (const wbCustomCommandDefinitions& defs)
    {
        Copy(defs);
    }

    bool operator== (const wbCustomCommandDefinitions& defs);

    void Copy(const wbCustomCommandDefinitions& defs);

    wbCustomCommandDefinition* FindDefinition(const wxString& name) const;

    /// Get all the names of the definitions
    bool GetNames(wxArrayString& names);

    void AddDefinition(wbCustomCommandDefinition* def)
    {
        m_definitions.Append(def);
    }

    void RemoveDefinition(wbCustomCommandDefinition* def)
    {
        m_definitions.DeleteObject(def);
    }

    /// Load definitions from file
    bool LoadDefinitions(const wxString& filename);

    /// Load from file, merging with existing definitions
    bool MergeDefinitions(const wxString& filename);

    /// Save definitions to file
    bool SaveDefinitions(const wxString& filename);

    /// Load definitions from config
    bool LoadDefinitions(wxConfigBase& config);

    /// Save definitions to config
    bool SaveDefinitions(wxConfigBase& config);

    wxList& GetDefinitions() { return m_definitions; }

    size_t GetCount() const { return m_definitions.GetCount(); }
    wbCustomCommandDefinition* GetDefinition(size_t i) const { return (wbCustomCommandDefinition*) m_definitions.Item(i)->GetData(); }

    /// Execute commands that match the given specification,
    /// with the given data
    bool ProcessEvent(const wbCustomCommandParameters& params);

    /// Project and document events
    bool ProcessEvent(pmProject* project, pmDocument* doc, const wxString& cmdName, const wxString& eventName = wxEmptyString);

    // Project events
    bool ProcessEvent(pmProject* project, const wxString& cmdName, const wxString& eventName);

    /// Replace keywords in string
    bool ReplaceKeywords(const wbCustomCommandParameters& params, wxString& str);

    /// Wait until current process has finished
    bool Wait(int timeout = 0);

    /// (Re)create the Tools menu
    bool CreateToolsMenu(wxMenu* menu);

    /// Get a list of all keywords supported
    bool GetSupportedKeywords(wxArrayString& keywords);

private:
    wxList      m_definitions;
};

#endif
    // _WB_WBCUSTOMCOMMAND_H_

