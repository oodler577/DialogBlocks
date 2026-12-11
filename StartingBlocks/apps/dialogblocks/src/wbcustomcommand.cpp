/////////////////////////////////////////////////////////////////////////////
// Name:        wbcustomcommand.cpp
// Purpose:     Data structures and window classes for implementing custom
//              commands
// Author:      Julian Smart
// Modified by:
// Created:     2005-11-10
// RCS-ID:      $Id: wbcustomcommand.cpp,v 1.8 2007/12/21 08:40:41 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/file.h>
#include <wx/wfstream.h>
#include <wx/variant.h>
#include <wx/filename.h>
#include <wx/file.h>
#include <wx/fileconf.h>
#include <wx/fdrepdlg.h>

#include "symbols.h"

#if wbUSE_CUSTOM_COMMANDS

#include "dialogblocks.h"
#include "wbutils.h"
#include "wbcustomcontrol.h"
#include "wbmodule.h"
#include "guide/pmproject.h"
#include "wbdocview.h"
#include "wbsourceeditor.h"

#if wbUSE_EVENT_LOOP
#include "wx/evtloop.h"
#endif

#include "fileutils/fileutils.h"

/*!
 * wbCustomCommandEvent
 * Holds information about a single event type
 */

bool wbCustomCommandEvent::operator== (const wbCustomCommandEvent& event) const
{
    return (
        m_name == event.m_name &&
        m_id == event.m_id &&
        m_description == event.m_description
        );
}

/*!
 * wbCustomCommandEvents
 */

void wbCustomCommandEvents::InitEvents()
{
    AddEvent(
        new wbCustomCommandEvent(_("Tools menu command clicked"), wxT("tools-menu"),
            _("Called when the user clicks on the command from the Tools menu.")));

    AddEvent(
        new wbCustomCommandEvent(_("File context menu command clicked"), wxT("file-context-menu"),
            _("Called when the user clicks on the command from the context menu associated with a standalone source file (not a dialog or other element).")));

    AddEvent(
        new wbCustomCommandEvent(_("Element context menu command clicked"), wxT("element-context-menu"),
            _("Called when the user clicks on the command from the context menu associated with a dialog or other element (not a standalone source file).")));

    AddEvent(
        new wbCustomCommandEvent(_("Write to read-only file"), wxT("write-to-readonly-file"),
            _("Called when DialogBlocks needs to write to a read-only source file.")));

    AddEvent(
        new wbCustomCommandEvent(_("Before project load"), wxT("before-project-load"),
            _("Called just before a project is loaded.")));

    AddEvent(
        new wbCustomCommandEvent(_("After project load"), wxT("after-project-load"),
            _("Called just after a project is loaded.")));

    AddEvent(
        new wbCustomCommandEvent(_("Before project save"), wxT("before-project-save"),
            _("Called just before a project is saved.")));

    AddEvent(
        new wbCustomCommandEvent(_("After project save"), wxT("after-project-save"),
            _("Called just after a project is saved.")));

#if 0
    AddEvent(
        new wbCustomCommandEvent(_("After new project"), wxT("after-new-project"),
            _("Called just after a project is created.")));

    AddEvent(
        new wbCustomCommandEvent(_("Before project close"), wxT("before-project-close"),
            _("Called just before a project is closed.")));

    AddEvent(
        new wbCustomCommandEvent(_("After project close"), wxT("after-project-close"),
            _("Called just after a project is closed.")));
#endif
}

void wbCustomCommandEvents::Copy(const wbCustomCommandEvents& events)
{
    Clear();

    wxObjectList::compatibility_iterator node = events.m_events.GetFirst();
    while (node)
    {
        wbCustomCommandEvent* event = (wbCustomCommandEvent*) node->GetData();
        AddEvent(new wbCustomCommandEvent(*event));
        node = node->GetNext();
    }
}

wbCustomCommandEvent* wbCustomCommandEvents::FindEvent(const wxString& eventId) const
{
    wxObjectList::compatibility_iterator node = m_events.GetFirst();
    while (node)
    {
        wbCustomCommandEvent* event = (wbCustomCommandEvent*) node->GetData();
        if (event->m_id == eventId)
            return event;
        node = node->GetNext();
    }
    return NULL;
}

void wbCustomCommandEvents::RemoveEvent(const wxString& eventId)
{
    wbCustomCommandEvent* event = FindEvent(eventId);
    if (event)
    {
        m_events.DeleteObject(event);
        delete event;
    }
}

bool wbCustomCommandEvents::operator== (const wbCustomCommandEvents& events) const
{
    if (GetCount() != events.GetCount())
        return false;
    wxObjectList::compatibility_iterator node = m_events.GetFirst();
    while (node)
    {
        wbCustomCommandEvent* event = (wbCustomCommandEvent*) node->GetData();
        wbCustomCommandEvent* otherEvent = events.FindEvent(event->m_id);
        if (!otherEvent || !(*event == *otherEvent))
            return false;
        
        node = node->GetNext();
    }
    return true;
}

/*!
 * wbCustomCommandDefinition
 */

wbCustomCommandDefinition::wbCustomCommandDefinition(const wxString& name)
{
    m_name = name;
    m_isGUI = false;
    m_autoShowOutputWindow = false;
    m_synchronous = true;
    m_timeOutSeconds = 100;
}

void wbCustomCommandDefinition::Copy(const wbCustomCommandDefinition& def)
{
    m_name = def.m_name;
    m_description = def.m_description;

    m_events = def.m_events;
    m_command = def.m_command;
    m_arguments = def.m_arguments;
    m_workingDir = def.m_workingDir;

    m_isGUI = def.m_isGUI;
    m_autoShowOutputWindow = def.m_autoShowOutputWindow;
    m_synchronous = def.m_synchronous;

    m_timeOutSeconds = def.m_timeOutSeconds;
}

bool wbCustomCommandDefinition::operator== (const wbCustomCommandDefinition& def) const
{
    return (
    m_name == def.m_name &&
    m_description == def.m_description &&
    m_events == def.m_events &&
    m_command == def.m_command &&
    m_arguments == def.m_arguments &&
    m_workingDir == def.m_workingDir &&
    m_isGUI == def.m_isGUI &&
    m_autoShowOutputWindow == def.m_autoShowOutputWindow &&
    m_synchronous == def.m_synchronous &&
    m_timeOutSeconds == def.m_timeOutSeconds
    );
}

/*!
 * wbCustomCommandDefinitions
 */

wbCustomCommandDefinition* wbCustomCommandDefinitions::FindDefinition(const wxString& name) const
{
    wxObjectList::compatibility_iterator node = m_definitions.GetFirst();
    while (node)
    {
        wbCustomCommandDefinition* def = (wbCustomCommandDefinition*) node->GetData();
        if (def->m_name == name)
            return def;
        node = node->GetNext();
    }
    return NULL;
}

void wbCustomCommandDefinitions::Copy(const wbCustomCommandDefinitions& defs)
{
    Clear();

    wxObjectList::compatibility_iterator node = defs.m_definitions.GetFirst();
    while (node)
    {
        wbCustomCommandDefinition* def = (wbCustomCommandDefinition*) node->GetData();
        AddDefinition( new wbCustomCommandDefinition(* def) );
        node = node->GetNext();
    }
}

bool wbCustomCommandDefinitions::operator== (const wbCustomCommandDefinitions& defs)
{
    if (m_definitions.GetCount() != defs.m_definitions.GetCount())
        return false;
    wxObjectList::compatibility_iterator node1 = m_definitions.GetFirst();
    wxObjectList::compatibility_iterator node2 = defs.m_definitions.GetFirst();
    while (node1 && node2)
    {
        wbCustomCommandDefinition* def1 = (wbCustomCommandDefinition*) node1->GetData();
        wbCustomCommandDefinition* def2 = (wbCustomCommandDefinition*) node2->GetData();
        if (!(*def1 == *def2))
            return false;

        node1 = node1->GetNext();
        node2 = node2->GetNext();
    }
    return true;
}

/// Get all the names of the definitions
bool wbCustomCommandDefinitions::GetNames(wxArrayString& names)
{
    wxObjectList::compatibility_iterator node = m_definitions.GetFirst();
    while (node)
    {
        wbCustomCommandDefinition* def = (wbCustomCommandDefinition*) node->GetData();
        names.Add(def->m_name);
        node = node->GetNext();
    }
    return names.GetCount() > 0;
}

/// Load definitions from file
bool wbCustomCommandDefinitions::LoadDefinitions(const wxString& filename)
{
    if (!wxFileExists(filename))
        return false;

    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);

    Clear();

    return LoadDefinitions(config);
}


/// Load from file, merging with existing definitions
bool wbCustomCommandDefinitions::MergeDefinitions(const wxString& filename)
{
    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);

    // Don't clear: but watch out for duplicate definitions (don't add)

    return LoadDefinitions(config);
}

/// Save definitions to file
bool wbCustomCommandDefinitions::SaveDefinitions(const wxString& filename)
{
    if (wxFileExists(filename))
        wxRemoveFile(filename);

    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    return SaveDefinitions(config);
}

/// Load definitions from config
bool wbCustomCommandDefinitions::LoadDefinitions(wxConfigBase& config)
{
    config.SetExpandEnvVars(false);

    long index;
    wxString groupname;
    bool bResult = config.GetFirstGroup(groupname, index);
    while (bResult)
    {
        wxASSERT(!groupname.IsEmpty());
        config.SetPath(groupname);

        wbCustomCommandDefinition* def = new wbCustomCommandDefinition(groupname);
        m_definitions.Append(def);

        config.Read(wxT("Description"), & def->m_description);
        
        wxString strEvents;
        config.Read(wxT("Events"), & strEvents);
        wbSplitPaths(strEvents, wxT(","), def->m_events);

        config.Read(wxT("Command"), & def->m_command);
        config.Read(wxT("Arguments"), & def->m_arguments);
        config.Read(wxT("WorkingDir"), & def->m_workingDir);
        config.Read(wxT("Command"), & def->m_command);
        config.Read(wxT("IsGUI"), & def->m_isGUI);
        config.Read(wxT("IsSynchronous"), & def->m_synchronous);
        config.Read(wxT("AutoShowOutputWindow"), & def->m_autoShowOutputWindow);
        config.Read(wxT("TimeOut"), & def->m_timeOutSeconds);

        // Step out of groupname
        config.SetPath(wxT(".."));

        bResult = config.GetNextGroup(groupname, index);
    }
    return true;
}

/// Save definitions to config
bool wbCustomCommandDefinitions::SaveDefinitions(wxConfigBase& config)
{
    wxObjectList::compatibility_iterator node = m_definitions.GetFirst();
    while (node)
    {
        wbCustomCommandDefinition* def = (wbCustomCommandDefinition*) node->GetData();
        config.SetPath(def->m_name);

        config.Write(wxT("Description"), def->m_description);

        wxString strEvents;
        wbCombinePaths(def->m_events, strEvents, wxT(","));
        config.Write(wxT("Events"), strEvents);

        config.Write(wxT("Command"), def->m_command);
        config.Write(wxT("Arguments"), def->m_arguments);
        config.Write(wxT("WorkingDir"), def->m_workingDir);
        config.Write(wxT("Command"), def->m_command);
        config.Write(wxT("IsGUI"), def->m_isGUI);
        config.Write(wxT("IsSynchronous"), def->m_synchronous);
        config.Write(wxT("AutoShowOutputWindow"), def->m_autoShowOutputWindow);
        config.Write(wxT("TimeOut"), def->m_timeOutSeconds);

        // Step out of definition
        config.SetPath(wxT(".."));

        node = node->GetNext();
    }

    return true;
}

/// Execute commands that match the given specification,
/// with the given data
bool wbCustomCommandDefinitions::ProcessEvent(const wbCustomCommandParameters& params)
{
    // TODO: must freeze UI in case objects get deleted or changed

    wxObjectList::compatibility_iterator node = m_definitions.GetFirst();
    while (node)
    {
        wbCustomCommandDefinition* def = (wbCustomCommandDefinition*) node->GetData();
        if ((params.m_cmdName == def->m_name) || (def->m_events.Index(params.m_eventId) != wxNOT_FOUND))
        {
            wxString cmd = def->m_command;
            if (!cmd.IsEmpty())
            {
                wxWindowDisabler disabler;

                wxString args = def->m_arguments;
                wxString workingDir = def->m_workingDir;
                
                ReplaceKeywords(params, cmd);
                ReplaceKeywords(params, args);
                ReplaceKeywords(params, workingDir);

                bool needSync = true;
                bool needOutput = true;
                if (def->m_isGUI || !def->m_synchronous)
                    needSync = false;
                if (def->m_isGUI)
                    needOutput = false;
                
                // First wait for any other command to finish
                if (wxGetApp().IsProcessRunning() && needSync && needOutput)
                    Wait();
                
                if (!workingDir.IsEmpty() && wxDirExists(workingDir))
                    wxSetWorkingDirectory(workingDir);
                
                cmd << wxT(" ") << args;
                
                if (def->m_autoShowOutputWindow)
                {
                    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
                    dialogModule->ShowOutputWindow(true, wbOutputWindowLog);
                }

                wxGetApp().GetMainFrame()->SetStatusText(wxString(wxT("Executing ")) + def->m_name + wxT("..."));
                
                wxString msg;
                msg.Printf(wxT("----------------------- Executing %s -----------------------"), (const wxChar*) def->m_name);
                wxGetApp().GetOutputWindow()->AddLine(wxT(""));
                wxGetApp().GetOutputWindow()->AddLine(msg);
                wxGetApp().GetOutputWindow()->AddLine(cmd);
                if (!workingDir.IsEmpty())
                {
                    msg.Printf(wxT("In directory: %s"), (const wxChar*) workingDir);
                    wxGetApp().GetOutputWindow()->AddLine(msg);
                }
                
                if (needSync && needOutput)
                {
                    /* bool success = */ wxGetApp().Execute(cmd);
                    
                    if (wxGetApp().IsProcessRunning())
                        Wait(def->m_timeOutSeconds);
                }
                else
                {
                    int sync = needSync ? wxEXEC_SYNC : wxEXEC_ASYNC;
                    wxExecute(cmd, sync);
                    wxGetApp().GetOutputWindow()->AddLine(wxT("Done."));
                }

                wxGetApp().GetMainFrame()->SetStatusText(wxT(""));
            }
        }

        node = node->GetNext();
    }

    return true;
}

bool wbCustomCommandDefinitions::ProcessEvent(pmProject* project, pmDocument* doc, const wxString& cmdName, const wxString& eventName)
{
    wbCustomCommandParameters params;
    params.m_cmdName = cmdName;
    params.m_eventId = eventName;
    
    if (project)
    {
        params.m_fullProjectPath = project->GetFilename();
        params.m_projectDir = project->GetProjectFolder();
        params.m_projectName = wxFileNameFromPath(project->GetFilename());

    }
    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    wbSourceEditorDocument* sourceDoc = wxDynamicCast(doc, wbSourceEditorDocument);
        
    if (dialogDoc)
    {
        params.m_filename = dialogDoc->GetProxy()->GetImplementationFilename();
        params.m_cppFilename = dialogDoc->GetProxy()->GetImplementationFilename();
        params.m_hFilename = dialogDoc->GetProxy()->GetHeaderFilename();
        params.m_xrcFilename = dialogDoc->GetProxy()->GetXRCFilename();
    }
    else if (sourceDoc)
    {
        params.m_filename = sourceDoc->GetFullPath();
        params.m_cppFilename = sourceDoc->GetFullPath();
        params.m_hFilename = sourceDoc->GetFullPath();
        params.m_xrcFilename = sourceDoc->GetFullPath();
    }
    else if (doc)
    {
        params.m_filename = doc->GetFullPath();
    }

    // TODO: folders, so we can e.g. apply a command to multiple documents, or a whole project        
    return ProcessEvent(params);
}

// Project events
bool wbCustomCommandDefinitions::ProcessEvent(pmProject* project, const wxString& cmdName, const wxString& eventName)
{
    wbCustomCommandParameters params;
    params.m_cmdName = cmdName;
    params.m_eventId = eventName;
    
    if (project)
    {
        params.m_fullProjectPath = project->GetFilename();
        params.m_projectDir = project->GetProjectFolder();
        params.m_projectName = wxFileNameFromPath(project->GetFilename());

        params.m_filename = params.m_fullProjectPath;
    }
    return ProcessEvent(params);
}

/// Wait until current process has finished
bool wbCustomCommandDefinitions::Wait(int timeout)
{
#if !wbUSE_EVENT_LOOP
    long startTime = wxGetLocalTime();
    while ( wxGetApp().IsProcessRunning() )
    {
        if (timeout != 0 && (wxGetLocalTime() >= startTime + timeout))
        {
            wxGetApp().KillCurrentProcess(false);
            break;
        }

        wxTheApp->MacDoOneEvent() ;
        // calls process idle itself
    }
#else
    wxEventLoop eventLoop;
    wxGetApp().RegisterEventLoop(& eventLoop, timeout);
    eventLoop.Run();
#endif

    return true;
}

/// Get a list of all keywords supported
bool wbCustomCommandDefinitions::GetSupportedKeywords(wxArrayString& keywords)
{
    keywords.Add(wxT("%FILE%"));
    keywords.Add(wxT("%FILEBASE%"));
    keywords.Add(wxT("%FILEDIR%"));
    keywords.Add(wxT("%FILENAME%"));
    keywords.Add(wxT("%FILENAMEBASE%"));

    keywords.Add(wxT("%CPPFILE%"));
    keywords.Add(wxT("%CPPFILEBASE%"));
    keywords.Add(wxT("%CPPFILEDIR%"));
    keywords.Add(wxT("%CPPFILENAME%"));
    keywords.Add(wxT("%CPPFILENAMEBASE%"));

    keywords.Add(wxT("%HFILE%"));
    keywords.Add(wxT("%HFILEBASE%"));
    keywords.Add(wxT("%HFILEDIR%"));
    keywords.Add(wxT("%HFILENAME%"));
    keywords.Add(wxT("%HFILENAMEBASE%"));

    keywords.Add(wxT("%XRCFILE%"));
    keywords.Add(wxT("%XRCFILEBASE%"));
    keywords.Add(wxT("%XRCFILEDIR%"));
    keywords.Add(wxT("%XRCFILENAME%"));
    keywords.Add(wxT("%XRCFILENAMEBASE%"));

    keywords.Add(wxT("%PROJECTPATH%"));
    keywords.Add(wxT("%PROJECTPATHBASE%"));
    keywords.Add(wxT("%PROJECTDIR%"));
    keywords.Add(wxT("%PROJECTNAME%"));
    keywords.Add(wxT("%PROJECTNAMEBASE%"));

    return true;
}

static wxString wbStripExtension(const wxString& s)
{
    wxString s1(s);
    FileUtilities::StripExtension(s1);
    return s1;
}

/// Replace keywords in string
bool wbCustomCommandDefinitions::ReplaceKeywords(const wbCustomCommandParameters& params, wxString& str)
{
    str.Replace(wxT("%FILE%"), params.m_filename);
    str.Replace(wxT("%FILEBASE%"), wbStripExtension(params.m_filename));
    str.Replace(wxT("%FILEDIR%"), wxPathOnly(params.m_filename));
    str.Replace(wxT("%FILENAME%"), wxFileNameFromPath(params.m_filename));
    str.Replace(wxT("%FILENAMEBASE%"), wbStripExtension(wxFileNameFromPath(params.m_filename)));

    str.Replace(wxT("%CPPFILE%"), params.m_cppFilename);
    str.Replace(wxT("%CPPFILEBASE%"), wbStripExtension(params.m_cppFilename));
    str.Replace(wxT("%CPPFILEDIR%"), wxPathOnly(params.m_cppFilename));
    str.Replace(wxT("%CPPFILENAME%"), wxFileNameFromPath(params.m_cppFilename));
    str.Replace(wxT("%CPPFILENAMEBASE%"), wbStripExtension(wxFileNameFromPath(params.m_cppFilename)));

    str.Replace(wxT("%HFILE%"), params.m_hFilename);
    str.Replace(wxT("%HFILEBASE%"), wbStripExtension(params.m_hFilename));
    str.Replace(wxT("%HFILEDIR%"), wxPathOnly(params.m_hFilename));
    str.Replace(wxT("%HFILENAME%"), wxFileNameFromPath(params.m_hFilename));
    str.Replace(wxT("%HFILENAMEBASE%"), wbStripExtension(wxFileNameFromPath(params.m_hFilename)));

    str.Replace(wxT("%XRCFILE%"), params.m_xrcFilename);
    str.Replace(wxT("%XRCFILEBASE%"), wbStripExtension(params.m_xrcFilename));
    str.Replace(wxT("%XRCFILEDIR%"), wxPathOnly(params.m_xrcFilename));
    str.Replace(wxT("%XRCFILENAME%"), wxFileNameFromPath(params.m_xrcFilename));
    str.Replace(wxT("%XRCFILENAMEBASE%"), wbStripExtension(wxFileNameFromPath(params.m_xrcFilename)));

    str.Replace(wxT("%PROJECTPATH%"), params.m_fullProjectPath);
    str.Replace(wxT("%PROJECTPATHBASE%"), wbStripExtension(params.m_fullProjectPath));
    str.Replace(wxT("%PROJECTDIR%"), params.m_projectDir);
    str.Replace(wxT("%PROJECTNAME%"), params.m_projectName);
    str.Replace(wxT("%PROJECTNAMEBASE%"), wbStripExtension(params.m_projectName));

    return true;
}

/// (Re)create the Tools menu
bool wbCustomCommandDefinitions::CreateToolsMenu(wxMenu* menu)
{
    // Delete existing tools
    while (menu->GetMenuItemCount() > 0)
    {
        wxMenuItem* item = menu->FindItemByPosition(0);
        menu->Delete(item);
    }

    int i = 0;
    wxObjectList::compatibility_iterator node = m_definitions.GetFirst();
    while (node)
    {
        wbCustomCommandDefinition* def = (wbCustomCommandDefinition*) node->GetData();
        if (def->m_events.Index(wxT("tools-menu")) != wxNOT_FOUND)
        {
            menu->Append(wbID_TOOLS_MENU_CUSTOM_FIRST+i, def->m_name, def->m_description);
            i ++;
        }

        node = node->GetNext();
    }

    if (i > 0)
        menu->AppendSeparator();

    menu->Append(wbID_EDIT_CUSTOM_COMMANDS, _("&Edit Tools..."), _("Shows the custom command editor."));

    return true;
}


#endif
    // wbUSE_CUSTOM_COMMANDS

