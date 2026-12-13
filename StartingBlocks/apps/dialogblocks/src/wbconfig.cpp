/////////////////////////////////////////////////////////////////////////////
// Name:        wbconfig.cpp
// Purpose:     Configuration for generating makefiles, etc.
// Author:      Julian Smart
// Modified by:
// Created:     2004-10-17
// RCS-ID:      $Id: wbconfig.cpp,v 1.58 2008/01/21 10:11:13 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/tokenzr.h"
#include "wx/file.h"
#include "wx/wfstream.h"
#include "wx/valgen.h"
#include "wx/textfile.h"
#include "wx/filename.h"
#include "wx/html/htmlwin.h"
#include "wx/textfile.h"
#include "wx/dir.h"

#include "guide/pmutils.h"
#include "guide/pmproject.h"

#include "symbols.h"

#if wbUSE_CONFIGURATION

#include "datautils/datautils.h"

#include "dialogblocks.h"
#include "wbdocview.h"
#include "propertyeditor/wbproperty.h"
#include "wbmodule.h"
#include "wbutils.h"
#include "wbconfig.h"
#include "sourcefile.h"
#include "wbproxyapp.h"

#if wbUSE_SOURCEEDITOR
#include "wbsourceeditor.h"
#endif

#include "wbversionconflictdlg.h"

#ifdef __WXMSW__
#include "wx/msw/registry.h"
#endif

#include "fileutils/fileutils.h"

/*!
 * Class for manipulating paths
 */

IMPLEMENT_CLASS(wbPaths, wxObject)

wbPaths::wbPaths()
{
}

wbPaths::~wbPaths()
{
}

/// Clear paths
void wbPaths::Clear()
{
    m_names.Clear();
    m_values.Clear();
}

/// Helper
void wbPaths::AddPathFromEnvironment(const wxString& name, bool notIfNameExists)
{
    wxString str = wxGetenv(name);

    if (HasPath(name))
    {
        if (notIfNameExists)
            return;
    }
    SetPath(name, str);
}

/// Init paths
void wbPaths::Init()
{
    // Add project dir
    wxString dbDir = wbGetDocumentDirectory();
    dbDir += wxFILE_SEP_PATH;
    dbDir += _("DialogBlocks Projects");
    if (!HasPath(wxT("DBPROJECTS")))
        SetPath(wxT("DBPROJECTS"), dbDir);

    AddPathFromEnvironment(wxT("WXWIN"));
    AddPathFromEnvironment(wxT("MSYSDIR"));
    AddPathFromEnvironment(wxT("PLATFORMSDK"));
    AddPathFromEnvironment(wxT("MSBUILDDIR"));

    // For all templates, add a dir
    wxObjectList::compatibility_iterator node = wbConfigDataTemplate::GetConfigTemplates().GetFirst();
    while (node)
    {
        wbConfigDataTemplate* templ = (wbConfigDataTemplate*) node->GetData();
        wxString path = templ->GetCompilerPathVariableName(NULL);
        if (!path.IsEmpty())
            AddPathFromEnvironment(path);

        /// Returns extra paths that the template may need
        wxArrayString arr = templ->GetExtraCompilerPathVariableNames();
        size_t i;
        for (i = 0; i < arr.GetCount(); i++)
        {
            wxString path2 = arr[i];
            SetPath(path2, wxEmptyString);
        }

        node = node->GetNext();
    }
}

/// Copy paths
void wbPaths::Copy(const wbPaths& paths)
{
    Clear();
    m_names = paths.m_names;
    m_values = paths.m_values;
}

/// Equality operator
bool wbPaths::operator== (const wbPaths& paths)
{
    return m_names == paths.m_names && m_values == paths.m_values;
}

/// Add path
bool wbPaths::AddPath(const wxString& name, const wxString& value)
{
    wxASSERT( m_names.Index(name) == wxNOT_FOUND );

    m_names.Add(name);
    m_values.Add(value);

    return true;
}

/// Remove path
bool wbPaths::RemovePath(const wxString& name)
{
    wxASSERT( m_names.Index(name) != wxNOT_FOUND );

    int pos = m_names.Index(name);
    if (pos != wxNOT_FOUND)
    {
        m_names.RemoveAt(pos);
        m_values.RemoveAt(pos);
        return true;
    }
    else
        return false;
}

/// Set path
bool wbPaths::SetPath(const wxString& name, const wxString& value)
{
    int pos = m_names.Index(name);
    if (pos != wxNOT_FOUND)
    {
        m_values[pos] = value;
        return true;
    }
    else
    {
        AddPath(name, value);
        return true;
    }
}

/// Get path for name
wxString wbPaths::GetPath(const wxString& name) const
{
    int pos = m_names.Index(name);
    if (pos != wxNOT_FOUND)
    {
        return m_values[pos];
    }
    else
    {
        return wxEmptyString;
    }
}

/// Get path value ptr for name
wxString* wbPaths::GetPathPtr(const wxString& name) const
{
    int pos = m_names.Index(name);
    if (pos == wxNOT_FOUND)
    {
        ((wbPaths*) this)->AddPath(name, wxEmptyString);
        pos = m_names.Index(name);
    }

    if (pos != wxNOT_FOUND)
    {
        return (wxString*) & m_values[pos];
    }
    else
    {
        return NULL;
    }
}


/// Has path
bool wbPaths::HasPath(const wxString& name)
{
    int pos = m_names.Index(name);
    return pos != wxNOT_FOUND;
}

/// Save paths
bool wbPaths::Save(wxConfigBase& config)
{
    // First delete existing entries
    wxArrayString existingEntries;
    wxString str;
    long idx;
    if (config.GetFirstEntry(str, idx))
    {
        existingEntries.Add(str);
        while (config.GetNextEntry(str, idx))
        {
            existingEntries.Add(str);
        }
    }
    size_t i;
    for (i = 0; i < existingEntries.GetCount(); i++)
    {
        config.DeleteEntry(existingEntries[i], false);
    }

    // Now we can save the paths
    for (i = 0; i < m_names.GetCount(); i++)
    {
        config.Write(m_names[i], m_values[i]);
    }

    return true;
}

/// Load paths
bool wbPaths::Load(wxConfigBase& config)
{
    wxString str;
    long idx;

    bool first = true;
    bool success = true;
    while (success)
    {
        if (first)
        {
            success = config.GetFirstEntry(str, idx);
            first = false;
        }
        else
            success = config.GetNextEntry(str, idx);


        if (success)
        {
            wxString val;
            config.Read(str, & val);
            
            if (str == wxT("MSVC80EXPRESSDIR") || str == wxT("MSVC90EXPRESSDIR"))
            {
                // Ignore
            }
            else
                SetPath(str, val);
        }
    }
    return true;
}

// Sort paths
bool wbPaths::Sort()
{
    wxArrayString names = m_names;
    wxArrayString values = m_values;

    names.Sort();

    size_t i;
    for (i = 0; i < names.GetCount(); i++)
    {
        int idx = m_names.Index(names[i]);
        values[i] = m_values[idx];
    }

    m_names = names;
    m_values = values;

    // Now put WXWIN at the start
    int idx = m_names.Index(wxT("WXWIN"));
    if (idx != -1)
    {
        wxString value = m_values[idx];

        m_names.RemoveAt(idx);
        m_values.RemoveAt(idx);

        m_names.Insert(wxT("WXWIN"), 0);
        m_values.Insert(value, 0);
    }

    return true;
}

/*!
 * The data for the paths property editor.
 */

IMPLEMENT_CLASS(wbPathsPropertyEditorData, wxPropertyEditorData)

wbPathsPropertyEditorData::wbPathsPropertyEditorData()
{
}

wbPathsPropertyEditorData::~wbPathsPropertyEditorData()
{
}

/// Apply the property.
bool wbPathsPropertyEditorData::ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh)
{
    return true;
}

/// Can we edit this property?
bool wbPathsPropertyEditorData::CanEditProperty(wbProperty* prop)
{
    return true;
}

/// The default property
wxString wbPathsPropertyEditorData::GetDefaultProperty()
{
    return wxEmptyString;
}

/// Notification that the properties have been modified
void wbPathsPropertyEditorData::Modify()
{
}

/// Transfer properties from document to this data
void wbPathsPropertyEditorData::TransferFromPaths(wbPaths& paths)
{
    paths.Sort();
    GetProperties().Clear();
    size_t i;
    for (i = 0; i < paths.GetCount(); i++)
    {
        GetProperties().AddProperty(new wbProperty(wxEmptyString, wxVariant(paths.GetValue(i), paths.GetName(i)),
                                                    wxT("path")
            ));
    }
}

/// Transfer properties from data to this document
void wbPathsPropertyEditorData::TransferToPaths(wbPaths& paths)
{
    paths.Clear();
    size_t i;
    for (i = 0; i < GetProperties().GetCount(); i++)
    {
        wbProperty* prop = GetProperties().GetNth(i);
        wxString path(prop->GetValue());
        // Remove any trailing backslash since it can mess up
        // makefiles
        if (!path.IsEmpty() && path.Last() == wxT('\\'))
            path = path.Mid(0, path.Length() - 1);
        paths.AddPath(prop->GetName(), path);
    }
}


/*!
 * wbConfigDataDocument
 */

IMPLEMENT_DYNAMIC_CLASS(wbConfigDataDocument, pmDataDocument)

wbConfigDataDocument::wbConfigDataDocument(const wxString& name):
  pmDataDocument(name)
{
    SetTypeName(_T("config-data-document"));
    m_dirty = true;

}

/// Add attributes to the index file. If you
/// override this, call the base function first.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
bool wbConfigDataDocument::EnumerateAttributes(pmVariantArray& attributes)
{
    pmDocument::EnumerateAttributes(attributes);

    attributes.Add(wxVariant(GetTemplateName(), wxT("template-name")));
    attributes.Add(wxVariant((bool) m_dirty, wxT("dirty")));
    attributes.Add(wxVariant(m_makefileLastWritten.IsValid() ? (long) m_makefileLastWritten.GetAsDOS() : (long) 0, wxT("makefile-last-written")));

    size_t i;
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        wbProperty* prop = m_properties.GetNth(i);

        wxVariant variant(prop->GetVariant());

        attributes.Add(variant);
    }

    attributes.Sort(pmCompareVariants);

    return TRUE;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool wbConfigDataDocument::RecogniseAttribute(const wxVariant& attribute)
{
    if (pmDocument::RecogniseAttribute(attribute))
        return TRUE;

    if (attribute.GetName() == wxT("template-name"))
    {
        m_templateName = attribute.GetString();
        return true;
    }
    
    if (attribute.GetName() == wxT("dirty"))
    {
        m_dirty = attribute.GetBool();
        return true;
    }

    if (attribute.GetName() == wxT("makefile-last-written"))
    {
        m_makefileLastWritten.SetFromDOS(attribute.GetLong());
        return true;
    }

    // Compatibility
    if (attribute.GetName() == wxT("Enable universal binaries"))
    {
        if (attribute.GetString() == wxT("Yes"))
        {
            wbProperty* prop = m_properties.FindProperty(wxT("Processor type"));
            if (prop)
            {
                // "Enable universal binaries" was below Processor type so shouldn't be overwritten again
                prop->SetValue(wxString(wxT("Mac Universal Binary")));
            }
        }
        return true;
    }
    
    // This supposes that the properties are already present at this point.
    // So creation of document must involve adding these properties. Do
    // with template.
    
    wbProperty* prop = m_properties.FindProperty(attribute.GetName());
    if (prop)
    {
        prop->GetVariant() = attribute;
        return TRUE;
    }
    return FALSE;
}

/// Set string property
void wbConfigDataDocument::SetProperty(const wxString& name, const wxString& value)
{
    wbProperty* prop = m_properties.FindProperty(name);
    if (prop)
    {
        prop->GetVariant() = value;
    }
}

/// Get string property
wxString wbConfigDataDocument::GetProperty(const wxString& name) const
{
    return m_properties.FindPropertyValueString(name);
}

/*!
 * Template to determine some behaviour for wbConfigDataDocument objects.
 */

IMPLEMENT_CLASS(wbConfigDataTemplate, pmDocumentTemplate)

wxList wbConfigDataTemplate::m_configTemplates;


wbConfigDataTemplate::wbConfigDataTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pmDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, false)
{
    m_configTemplates.Append(this);
}

wbConfigDataTemplate::~wbConfigDataTemplate()
{
    m_configTemplates.DeleteObject(this);
}

/// Creates the document from class info, and fills out the properties.
pmDocument* wbConfigDataTemplate::CreateDocument()
{
    pmDocument* doc = pmDocumentTemplate::CreateDocument();
    wbConfigDataDocument* configDoc = wxDynamicCast(doc, wbConfigDataDocument);
    if (configDoc)
    {
        configDoc->SetTemplateName(GetDisplayName());

        // Do an initial population of the properties, so that the reading
        // code has something to have values on (and we don't have to store
        // the descriptions in the project file).
        PopulateProperties(configDoc);
    }
    return doc;
}

/// Finds all C++ files to include in project
bool wbConfigDataTemplate::GetCPPFiles(pmProject* project, wxList& cppDocuments, pmDocument* doc)
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    return dialogModule->GetCPPFiles(project, cppDocuments, doc);
}

/// Finds all C++ header files to include in project
bool wbConfigDataTemplate::GetHeaderFiles(pmProject* project, wxList& headerDocuments, pmDocument* doc)
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    return dialogModule->GetHeaderFiles(project, headerDocuments, doc);
}

/// Finds .rc file to include in project
pmDocument* wbConfigDataTemplate::GetRCFile(pmProject* project, pmDocument* doc)
{
    if (!doc)
        doc = project->GetProjectRootNode();
#if wbUSE_SOURCEEDITOR
    if (doc->IsKindOf(CLASSINFO(wbSourceEditorDocument)))
    {
        wbSourceEditorDocument* sourceDoc = wxDynamicCast(doc, wbSourceEditorDocument);
        wxString filename = sourceDoc->GetFilename();
        wxString path, file, ext;
        wxFileName::SplitPath(filename, &path, &file, &ext);
        ext.MakeLower();
        if (ext == wxT("rc"))
            return doc;
    }
#endif

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        pmDocument* rcFile = GetRCFile(project, child);
        if (rcFile)
            return rcFile;
        node = node->GetNext();
    }
    return NULL;
}

/// Finds .rc file to include in project, or creates one.
/// Returns file relative to project folder
wxString wbConfigDataTemplate::FindOrCreateRCFile(pmProject* project)
{
    wxString rcFilename;
    wbSourceEditorDocument* doc = wxDynamicCast(GetRCFile(project), wbSourceEditorDocument);
    if (doc)
    {
        rcFilename = project->GetFullPath(doc->GetFilename());
        if (!rcFilename.IsEmpty() && wxFileExists(rcFilename))
            return doc->GetFilename();
    }
    
    rcFilename = CreateRCIfNecessary(project, project->GetProjectName(), rcFilename);

    wxFileName fname(rcFilename);
    fname.MakeRelativeTo(project->GetProjectFolder());
    rcFilename = fname.GetFullPath();
    return rcFilename;
}

/// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
bool wbConfigDataTemplate::GetVisibleCPPFiles(pmProject* project, wxArrayString& cppFiles)
{
    wxList files;
    GetCPPFiles(project, files);

    // Get 'implicit' files such as the resources
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    dialogModule->GetExtraSourceFiles(project, cppFiles, false);

    // Get the C++ file containing XRC data, if any
    wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(project);
    if (clientData && clientData->m_useResourceCPP && !clientData->m_resourceCPP.IsEmpty())
    {
        // Check if there are XRC filenames; if not, the file won't have been generated
        wxArrayString xrcFilenames;
        dialogModule->GetXRCFiles(project, xrcFilenames);
        if (xrcFilenames.GetCount() > 0)
        {
            wxString cppXRCFilename = dialogModule->GetGlobalXRCGeneratedCPPFilename(project, false);
            cppFiles.Add(cppXRCFilename);
        }
    }

    wxObjectList::compatibility_iterator node = files.GetFirst();
    while (node)
    {
        pmDocument* doc = (pmDocument*) node->GetData();
        wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
        if (dialogDoc)
            cppFiles.Add(dialogDoc->GetProxy()->GetPropertyString(wxT("Implementation filename")));

#if wbUSE_SOURCEEDITOR
        wbSourceEditorDocument* sourceDoc = wxDynamicCast(doc, wbSourceEditorDocument);
        if (sourceDoc)
            cppFiles.Add(sourceDoc->GetFilename());
#endif

        node = node->GetNext();
    }

    AnthemionDataUtilities::Dedupe(cppFiles);

    return true;
}

/// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
bool wbConfigDataTemplate::GetVisibleHeaderFiles(pmProject* project, wxArrayString& headerFiles)
{
    wxList files;
    GetHeaderFiles(project, files);

    wxObjectList::compatibility_iterator node = files.GetFirst();
    while (node)
    {
        pmDocument* doc = (pmDocument*) node->GetData();
        wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
        if (dialogDoc)
            headerFiles.Add(dialogDoc->GetProxy()->GetPropertyString(wxT("Header filename")));

#if wbUSE_SOURCEEDITOR
        wbSourceEditorDocument* sourceDoc = wxDynamicCast(doc, wbSourceEditorDocument);
        if (sourceDoc)
            headerFiles.Add(sourceDoc->GetFilename());
#endif

        node = node->GetNext();
    }

    AnthemionDataUtilities::Dedupe(headerFiles);

    return true;
}

/// Checks the path
bool wbConfigDataTemplate::CheckCompilerPath(const wxString& path, wxString& errMsg)
{
    bool success = !path.IsEmpty() && wxDirExists(path);
    if (!success)
    {
        if (path.IsEmpty())
            errMsg.Printf(_("The path was empty"));
        else
            errMsg.Printf(_("Could not find %s."), (const wxChar*) path);
    }
    return success;
}

/// Shows the settings dialog
bool wbConfigDataTemplate::ShowSettings(const wxString& settingsPage)
{
    wxGetApp().ShowSettings(settingsPage);

    return true;
}

/// Does further pre-build checking: can include error dialogs
bool wbConfigDataTemplate::CheckBeforeBuild(pmProject* project, wbConfigDataDocument* doc, wxList& configs)
{
    wxString wxpath = wxGetApp().GetPaths().GetPath(wxT("WXWIN"));

    wxpath = DoVariableSubstitutions(doc, wxExpandEnvVars(wxpath));

    if (wxpath.IsEmpty() || !wxDirExists(wxpath))
    {
        // Don't prompt if we're using installed wxWidgets
        if (GetExpandedVariable(doc, wxT("Use installed wxWidgets")) == wxT("Yes"))
            return true;

        wxMessageBox(_("\
Please set the WXWIN variable in the Path Settings dialog to the root of\n\
the wxWidgets source distribution before compiling.\n\n\
If you intend to use an installed binary version of wxWidgets instead of\n\
letting DialogBlocks build it from source, then set the\n\
'Use installed wxWidgets' setting to Yes in your configurations,\n\
and this prompt will not be shown."),
            _("WXWIN Path"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());

        ShowSettings();

        return false;
    }
    else
        return true;
}

/// Import global or project defaults, for example if the user generally specifies a path for
/// wx-config
bool wbConfigDataTemplate::ApplyDefaultProperties(wbConfigDataDocument* WXUNUSED(doc), int WXUNUSED(configFlags))
{
    return true;
}

// TODO: should the full build command be a property?

/// Get the command for building the project
wxString wbConfigDataTemplate::GetBuildCommand(pmProject* project, wbConfigDataDocument* doc, bool alsoClean)
{
    wxString makeCommand = GetExpandedVariable(doc, wxT("Make command"), true);
    wxString str = makeCommand + wxT(" -f ");
    str += wxFileNameFromPath(GetExpandedVariable(doc, wxT("Project makefile"), true));
    str += wxT(" CONFIG=");
    str += GetConfigurationName(doc);
    if (alsoClean)
        str += wxT(" clean");
    str += wxT(" all");

    return str;
}

/// Get the command for cleaning the project
wxString wbConfigDataTemplate::GetCleanCommand(pmProject* project, wbConfigDataDocument* doc)
{
    wxString makeCommand = GetExpandedVariable(doc, wxT("Make command"), true);
    wxString str = makeCommand + wxT(" -f ");
    str += wxFileNameFromPath(GetExpandedVariable(doc, wxT("Project makefile"), true));
    str += wxT(" CONFIG=");
    str += GetConfigurationName(doc);
    str += wxT(" clean");

    return str;
}

/// Get the command for running the project
wxString wbConfigDataTemplate::GetRunCommand(pmProject* project, wbConfigDataDocument* doc)
{
    wxString programName = GetExpandedVariable(doc, wxT("Executable name"), true) ;

#ifdef __WXMSW__
    FileUtilities::StripExtension(programName);
    programName = programName + wxT(".exe");
#endif

    wxString outputPath = GetExpandedVariable(doc, wxT("Output path"), true);
    wxString fullPath;
    if (wxIsAbsolutePath(outputPath))
        fullPath = outputPath;
    else
        fullPath = GetAbsoluteMakefilePath(project, doc) + wxFILE_SEP_PATH + outputPath;

#ifdef __WXMAC__
    fullPath = fullPath + wxFILE_SEP_PATH + programName + wxT(".app/Contents/MacOS/") + programName ;
#else
    fullPath = fullPath + wxFILE_SEP_PATH + programName ;
#endif

    wxString cmd = fullPath;
    wxString args = GetExpandedVariable(doc, wxT("Program arguments"), true) ;
    // Don't quote whole program-plus-args, quote program only
#if 1
    cmd = wxT("\"") + cmd + wxT("\"");
    if (!args.IsEmpty())
    {
        cmd += wxT(" ");
        cmd += args;
    }
#else
    args.Replace(wxT("\""), wxT("\\\""));
    if (!args.IsEmpty())
    {
        cmd += wxT(" ");
        cmd += args;
    }
    cmd = wxT("\"") + cmd + wxT("\"");
#endif

    return cmd;
}

/// Get the command for building and/or cleaning the framework
wxString wbConfigDataTemplate::GetBuildFrameworkCommand(pmProject* project, wbConfigDataDocument* doc, bool doBuild, bool doClean)
{
    wxString makeCommand;
    if (doBuild && !doClean)
        makeCommand = GetExpandedVariable(doc, wxT("wxWidgets build command"), true);
    else if (!doBuild && doClean)
        makeCommand = GetExpandedVariable(doc, wxT("wxWidgets clean command"), true);
    else
    {
        makeCommand = GetExpandedVariable(doc, wxT("wxWidgets clean command"), true) + wxT(" all");
    }

    return makeCommand;
}


/// Finds the template for this name
wbConfigDataTemplate* wbConfigDataTemplate::FindTemplate(const wxString& name)
{
    wxObjectList::compatibility_iterator node = GetConfigTemplates().GetFirst();
    while (node)
    {
        wbConfigDataTemplate* templ = (wbConfigDataTemplate*) node->GetData();
        if (templ->GetDisplayName() == name)
            return templ;
        node = node->GetNext();
    }
    return NULL;
}

// Get the names of advanced libs we should be including
wxArrayString wbConfigDataTemplate::GetAdvancedLibs(wbConfigDataDocument* doc)
{
    wxArrayString advancedLibs;
    // Order is important for gcc - xrc before html.
    if (doc->GetProperty(wxT("Use XRC")) == wxT("Yes"))
        advancedLibs.Add(wxT("xrc"));
    if (IsVersion(doc, 2, 8, 0) && doc->GetProperty(wxT("Use wxRichTextCtrl")) == wxT("Yes"))
        advancedLibs.Add(wxT("richtext"));
    if (IsVersion(doc, 2, 8, 0) && doc->GetProperty(wxT("Use wxAUI")) == wxT("Yes"))
        advancedLibs.Add(wxT("aui"));
    if (doc->GetProperty(wxT("Use wxMediaCtrl")) == wxT("Yes"))
        advancedLibs.Add(wxT("media"));
    if (doc->GetProperty(wxT("Use wxHTML")) == wxT("Yes"))
        advancedLibs.Add(wxT("html"));
    if (IsVersion(doc, 2, 9, 0) && doc->GetProperty(wxT("Use wxSTC")) == wxT("Yes"))
        advancedLibs.Add(wxT("stc"));
    if (IsVersion(doc, 2, 9, 0) && doc->GetProperty(wxT("Use wxPropertyGrid")) == wxT("Yes"))
        advancedLibs.Add(wxT("propgrid"));
    if (IsVersion(doc, 2, 9, 1) && doc->GetProperty(wxT("Use wxRibbonControl")) == wxT("Yes"))
        advancedLibs.Add(wxT("ribbon"));
    return advancedLibs;
}

/// Substitute property names in the string
wxString wbConfigDataTemplate::DoVariableSubstitutions(wbConfigDataDocument* doc, const wxString& value, bool expandMakefileVars)
{
    static int s_depth = 0;

    s_depth ++;

    wxString v = value;

    // Iteratively replace, in case there are nested variables.
    int replacementCount = 1;
    while (replacementCount > 0)
    {
        replacementCount = 0;
        size_t i;
        if (doc)
        {
            for (i = 0; i < doc->GetProperties().GetCount(); i++)
            {
                wbProperty* prop = doc->GetProperties().GetNth(i);
                wxString variableName = wxT("%") + prop->GetName() + wxT("%");
                if (v.Find(variableName) != wxNOT_FOUND)
                {                
                    // May need to expand %AUTO% value
                    wxString variableValue = prop->GetValue();
                    wxString val1 = variableValue;
                    if (s_depth < 2 && val1.Find(wxT("%AUTO%")) != wxNOT_FOUND)
                        ExpandVariable(doc, prop->GetName(), val1, variableValue);

                    replacementCount += v.Replace(variableName, variableValue);
                }
            }
            wxString programName = wxFileNameFromPath(doc->GetProject()->GetProjectName());
            wxString projectDir = doc->GetProject()->GetProjectFolder();
            FileUtilities::StripExtension(programName);
            wxString executable = programName;
#ifdef __WXMSW__
            executable += wxT(".exe");
#endif
            replacementCount += v.Replace(wxT("%EXECUTABLE%"), executable);
            replacementCount += v.Replace(wxT("%PROJECT%"), programName);
            replacementCount += v.Replace(wxT("%PROJECTDIR%"), projectDir);
            replacementCount += v.Replace(wxT("%DIALOGBLOCKSDIR%"), wxGetApp().GetAppDir());

            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(doc->GetProject());
            if (clientData)
            {
                wxString versionStr = clientData->m_targetVersion;
                if (versionStr == wxT("<Any>"))
                {
                    wxString globalVersion = pmGetProjectManager().GetConfigValueString(wxT("General/DefaultFrameworkVersion"));
                    if (!globalVersion.IsEmpty())
                        versionStr = globalVersion;
                }

                replacementCount += v.Replace(wxT("%WXVERSION%"), versionStr);
            }
        }
        
        for (i = 0; i < wxGetApp().GetPaths().GetCount(); i++)
        {
            wxString name = wxGetApp().GetPaths().GetName(i);
            wxString value = wxGetApp().GetPaths().GetValue(i);
            wxString variableName = wxT("%") + name + wxT("%");
            replacementCount += v.Replace(variableName, value);
        }

        // Also do defaults
        for (i = 0; i < wxGetApp().GetDefaultProperties().GetCount(); i++)
        {
            wxString name = wxGetApp().GetDefaultProperties().GetProperties().GetProperty(i)->GetName();
            wxString value = wxGetApp().GetDefaultProperties().GetProperties().GetProperty(i)->GetValue();
            wxString variableName = wxT("%") + name + wxT("%");
            replacementCount += v.Replace(variableName, value);
        }

        if (expandMakefileVars)
        {
            for (i = 0; i < wxGetApp().GetPaths().GetCount(); i++)
            {
                wxString name = wxGetApp().GetPaths().GetName(i);
                wxString value = wxGetApp().GetPaths().GetValue(i);
                wxString variableName = wxT("$(") + name + wxT(")");
                // Prevent infinite recursion
                if (value.Find(variableName) == wxNOT_FOUND)
                    replacementCount += v.Replace(variableName, value);
            }
        }
    }

    s_depth --;


    return v;
}

/// *FULLY* expand all variables: both %AUTO% and other variables.
wxString wbConfigDataTemplate::GetExpandedVariable(wbConfigDataDocument* doc, const wxString& name, bool expandMakefileVars)
{
    wxString val1 = doc->GetProperty(name);
    wxString val2 = doc->GetProperty(name);
    ExpandVariable(doc, name, val1, val2);

    // Pass name so we don't do infinite recursion
    return DoVariableSubstitutions(doc, val2, expandMakefileVars);
}

/// *FULLY* expand variables in the given *VALUE*
wxString wbConfigDataTemplate::GetExpandedValue(wbConfigDataDocument* doc, const wxString& value, bool expandMakefileVars)
{
    // Pass name so we don't do infinite recursion
    return DoVariableSubstitutions(doc, value, expandMakefileVars);
}

/// Split the string into space-separated parts
wxString wbConfigDataTemplate::SplitString(const wxString& str, const wxString& prefix, bool quoteFilenames) const
{
    wxString s;
    wxStringTokenizer tkz(str, wxT(",;"));
    while (tkz.HasMoreTokens())
    {
        wxString tok = tkz.GetNextToken();

		if (!tok.IsEmpty())
		{			
			if (!s.IsEmpty())
			{
				s += wxT(" ");
			}
			
			s += prefix;
			if (quoteFilenames)
				s += wxT("\"");
			s += tok;
			if (quoteFilenames)
				s += wxT("\"");
		}
    }
    return s;
}

/// Split the string into space-separated parts, appending the suffix
wxString wbConfigDataTemplate::SplitStringSuffix(const wxString& str, const wxString& suffix) const
{
    wxString s;
    wxStringTokenizer tkz(str, wxT(",;"));
    while (tkz.HasMoreTokens())
    {
        wxString tok = tkz.GetNextToken();

        if (!tok.IsEmpty())
        {        
            if (!s.IsEmpty())
                s += wxT(" ");
            
            s += wxT("\"");
            s += tok;
            s += suffix;
            s += wxT("\"");
        }
    }
    return s;
}

/// Get the first two numbers of the version, e.g. 25 from 2.5.1
wxString wbConfigDataTemplate::GetVersionPrefix(const wxString& strVersion, int format) const
{
    wxString strVersion1(strVersion);
    if (strVersion1.IsEmpty() || strVersion1 == wxT("<Any>"))
        strVersion1 = wbDEFAULT_WX_VERSION;

    long major = 2;
    long minor = 5;
    long release = 0;
    wbParseVersion(strVersion1, major, minor, release);
    wxString str;
    if (format == wbVERSION_FORMAT_XY)
        str.Printf(wxT("%d%d"), (int) major, (int) minor);
    else if (format == wbVERSION_FORMAT_XYZ)
        str.Printf(wxT("%d%d%d"), (int) major, (int) minor, (int) release);
    else
        str.Printf(wxT("%d.%d"), (int) major, (int) minor);
    return str;
}

/// Get the version as a number e.g. 25, 28
int wbConfigDataTemplate::GetMajorVersion(wbConfigDataDocument* doc)
{
    wxString prefix = GetVersionPrefix(GetExpandedVariable(doc, wxT("wxWidgets version")));
    int nPrefix = wxAtoi(prefix);
    return nPrefix;
}

/// Get the minor version as a number e.g. 1 for 2.9.1
int wbConfigDataTemplate::GetMinorVersion(wbConfigDataDocument* doc)
{
    wxString strVer = GetExpandedVariable(doc, wxT("wxWidgets version"));
    if (strVer.IsEmpty() || strVer == wxT("<Any>"))
        strVer = wbDEFAULT_WX_VERSION;

    if (strVer.Freq(wxT('.')) == 2)
    {
        int minorVer = wxAtoi(strVer.AfterLast(wxT('.')));
        return minorVer;
    }
    else
        return 0;
}

/// Is it 2.5 or greater?
bool wbConfigDataTemplate::IsVersion25(wbConfigDataDocument* doc)
{
    return IsVersion(doc, 25);
}

/// Is it 2.9 or greater?
bool wbConfigDataTemplate::IsVersion29(wbConfigDataDocument* doc)
{
    return IsVersion(doc, 29);
}

/// Is it the given version or greater?
bool wbConfigDataTemplate::IsVersion(wbConfigDataDocument* doc, int ver)
{
    wxString prefix = GetVersionPrefix(GetExpandedVariable(doc, wxT("wxWidgets version")));
    int nPrefix = wxAtoi(prefix);
    return (nPrefix >= ver);
}

/// Is the current wxWidgets version the given version or greater?
bool wbConfigDataTemplate::IsVersion(wbConfigDataDocument* doc, int ver1, int ver2, int ver3)
{
    wxString strVer = GetExpandedVariable(doc, wxT("wxWidgets version"));
    if (strVer.IsEmpty() || strVer == wxT("<Any>"))
        strVer = wbDEFAULT_WX_VERSION;

    int l1 = ver1 * 10000 + ver2 * 100 + ver3;
    if (strVer.Freq(wxT('.')) == 2)
    {
        int v1 = wxAtoi(strVer.BeforeFirst(wxT('.')));
        wxString rest = strVer.AfterFirst(wxT('.'));
        int v2 = wxAtoi(rest.BeforeFirst(wxT('.')));
        int v3 = wxAtoi(rest.AfterFirst(wxT('.')));

        // E.g. 2.8.10 = 20000 + 800 + 10 = 20810
        int l2 = v1 * 10000 + v2 * 100 + v3;

        return l2 >= l1;
    }
    else if (strVer.Freq(wxT('.')) == 1)
    {
        int v1 = wxAtoi(strVer.BeforeFirst(wxT('.')));
        int v2 = wxAtoi(strVer.AfterFirst(wxT('.')));

        int l2 = v1 * 10000 + v2 * 100;

        return l2 >= l1;
    }
    else
    {
        int v1 = wxAtoi(strVer);

        int l2 = v1 * 10000;

        return l2 >= l1;
    }
}

/// Is it shared?
bool wbConfigDataTemplate::IsShared(wbConfigDataDocument* doc)
{
    return doc->GetProperty(wxT("Shared mode")) == wxT("Shared");
}

/// Normalize the toolkit name (strip slashes etc.)
wxString wbConfigDataTemplate::NormalizeToolkit(const wxString& toolkit, bool makeLower) const
{
    wxString tkSuffix = toolkit;
    tkSuffix.Replace(wxT("wx"), wxEmptyString);
    tkSuffix.Replace(wxT("+"), wxEmptyString);
    tkSuffix.Replace(wxT("/"), wxEmptyString);
    if (makeLower)
        tkSuffix.MakeLower();
    return tkSuffix;
}

wxString wbConfigDataTemplate::FindPathContainingFile(const wxArrayString& orderedFiles, const wxString& path)
{
    wxString result;
    wxStringTokenizer tkz(path, wxT(",;"));
    while (tkz.HasMoreTokens() && result.IsEmpty())
    {
        wxString thisPath = tkz.GetNextToken();
        size_t i;
        for (i = 0; i < orderedFiles.GetCount(); i++)
        {
            wxString fullPath = thisPath + wxFILE_SEP_PATH + orderedFiles[i];
            if (wxFileExists(fullPath))
            {
                result = orderedFiles[i];
                break;
            }
        }
    }
    return result;
}

/// Create an RC file if not found
wxString wbConfigDataTemplate::CreateRCIfNecessary(pmProject* project, const wxString& programName, const wxString& rcFilename1)
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

    if (dialogModule)
    {
        wxString rcFilename;
        if (!rcFilename1.IsEmpty())
            rcFilename = rcFilename1;
        else
            rcFilename = dialogModule->GetDefaultRCFilename(project, programName);

        if (dialogModule->CreateDefaultRCFileIfNecessary(project, rcFilename))
            return rcFilename;
        else
            return wxEmptyString;
    }
    else
        return wxEmptyString;
}

// Restores any extra environment variables
bool wbConfigDataTemplate::RestoreExtraEnvironmentVariables(const wxArrayString& oldNames, const wxArrayString& oldValues)
{
    size_t i;
    for (i = 0; i < oldNames.GetCount(); i++)
    {
        wxSetEnv(oldNames[0], oldValues[0]);
    }

    return true;
}

/// Gets a suitable configuration name for use in makefiles, from the configuration name in the doc.
/// Removes spaces and other special characters.
wxString wbConfigDataTemplate::GetConfigurationName(wbConfigDataDocument* doc)
{
    wxString name = doc->GetName();

    // We don't need the template name in the config name
    if (name != doc->GetTemplateName())
        name.Replace(doc->GetTemplateName(), wxEmptyString);

    // Remove trailing and leading spaces
    name.Trim(true);
    name.Trim(false);

    name.MakeLower();
    name.Replace(wxT(" "), wxT(""));
    name.Replace(wxT("-"), wxT(""));
    name.Replace(wxT("+"), wxT(""));
    name.Replace(wxT(","), wxT(""));
    name.Replace(wxT("("), wxT(""));
    name.Replace(wxT(")"), wxT(""));
    name.Replace(wxT("["), wxT(""));
    name.Replace(wxT("]"), wxT(""));
    name.Replace(wxT("."), wxT(""));
    name.Replace(wxT(";"), wxT(""));
    name.Replace(wxT(":"), wxT(""));
    name.Replace(wxT("@"), wxT(""));
    name.Replace(wxT("\""), wxT(""));
    name.Replace(wxT("'"), wxT(""));
    name.Replace(wxT("&"), wxT(""));
    name.Replace(wxT("$"), wxT(""));
    name.Replace(wxT("*"), wxT(""));
    name.Replace(wxT("#"), wxT(""));
    name.Replace(wxT("%"), wxT(""));
    return name;
}

/// Gets a suitable object directory name for use in makefiles, from the configuration name in the doc.
/// Removes spaces and other special characters.
wxString wbConfigDataTemplate::GetObjectDirName(wbConfigDataDocument* doc)
{
    wxString name = doc->GetName();
/*
    // We don't need the template name in the config name
    if (name != doc->GetTemplateName())
        name.Replace(doc->GetTemplateName(), wxEmptyString);
*/
    // Remove trailing and leading spaces
    name.Trim(true);
    name.Trim(false);

    name.Replace(wxT(" "), wxT(""));
    name.Replace(wxT("-"), wxT(""));
    name.Replace(wxT("+"), wxT(""));
    name.Replace(wxT(","), wxT(""));
    name.Replace(wxT("("), wxT(""));
    name.Replace(wxT(")"), wxT(""));
    name.Replace(wxT("["), wxT(""));
    name.Replace(wxT("]"), wxT(""));
    name.Replace(wxT("."), wxT(""));
    name.Replace(wxT(";"), wxT(""));
    name.Replace(wxT(":"), wxT(""));
    name.Replace(wxT("@"), wxT(""));
    name.Replace(wxT("\""), wxT(""));
    name.Replace(wxT("'"), wxT(""));
    name.Replace(wxT("&"), wxT(""));
    name.Replace(wxT("$"), wxT(""));
    name.Replace(wxT("*"), wxT(""));
    name.Replace(wxT("#"), wxT(""));
    name.Replace(wxT("%"), wxT(""));
    return name;
}

bool wbConfigDataTemplate::PopulateProperties(wbConfigDataDocument* doc, int configFlags)
{
    PopulatePropertiesHighLevel(doc, configFlags);
    PopulatePropertiesLowLevel(doc, configFlags);

    return true;
}

bool wbConfigDataTemplate::PopulatePropertiesHighLevel(wbConfigDataDocument* doc, int configFlags)
{
    // Important: clear properties since they will have been filled
    // out in CreateDocument. If we're initialising for the user, we need
    // to override with the correct values for e.g. Debug or Release.
    // Later, we could have Restore Defaults in Config page so that any
    // improvements can be reflected in existing configs.

    doc->GetProperties().Clear();

    wxArrayString yesNoChoices;
    yesNoChoices.Add(wxT("No"));
    yesNoChoices.Add(wxT("Yes"));

    wbProperty* prop = NULL;

    ////// HIGH-LEVEL PROPERTIES //////

    {
        wbPropertyCategory category(wxT("Basic"));
        
        // This should be made read-only
        doc->GetProperties().AddProperty(new wbProperty(
            _("The name of the compiler. This field is not editable."),
            wxVariant(GetDisplayName(), wxT("Compiler name")),
            wxT("readonly"),
            wxT("HighLevel")));
        
        prop = new wbProperty(
            _("Debug or Release."),
            wxVariant(wxT("Debug"), wxT("Build mode")),
            wxT("choice"),
            wxT("HighLevel"));
        
        wxArrayString debugChoices;
        debugChoices.Add(wxT("Debug"));
        debugChoices.Add(wxT("Release"));
        prop->SetChoices(debugChoices);
        
        doc->GetProperties().AddProperty(prop);

        if (configFlags & wbCONFIG_PROPERTIES_DEBUG)
            doc->SetProperty(wxT("Build mode"), wxT("Debug"));
        else
            doc->SetProperty(wxT("Build mode"), wxT("Release"));        
        
        prop = new wbProperty(
            _("Unicode or ANSI."),
            wxVariant(wxT("Unicode"), wxT("Unicode mode")),
            wxT("choice"),
            wxT("HighLevel"));
        
        wxArrayString unicodeChoices;
        unicodeChoices.Add(wxT("ANSI"));
        unicodeChoices.Add(wxT("Unicode"));
        prop->SetChoices(unicodeChoices);
        
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("Shared or static."),
            wxVariant(wxT("Static"), wxT("Shared mode")),
            wxT("choice"),
            wxT("HighLevel"));
        
        wxArrayString sharedChoices;
        sharedChoices.Add(wxT("Static"));
        sharedChoices.Add(wxT("Shared"));
        prop->SetChoices(sharedChoices);
        
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("Whether wxWidgets is built as modules, or as one big library."),
            wxVariant(wxT("Modular"), wxT("Modularity")),
            wxT("choice"),
            wxT("HighLevel"));
        
        wxArrayString monoChoices;
        monoChoices.Add(wxT("Modular"));
        monoChoices.Add(wxT("Monolithic"));
        prop->SetChoices(monoChoices);
        
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("Universal, or native."),
            wxVariant(wxT("Native"), wxT("Universal mode")),
            wxT("choice"),
            wxT("HighLevel"));
        
        wxArrayString univChoices;
        univChoices.Add(wxT("Native"));
        univChoices.Add(wxT("Universal"));
        prop->SetChoices(univChoices);
        
        prop = new wbProperty(
            _("GUI or console."),
            wxVariant(wxT("GUI"), wxT("GUI mode")),
            wxT("choice"),
            wxT("HighLevel"));
        
        wxArrayString guiChoices;
        guiChoices.Add(wxT("GUI"));
        guiChoices.Add(wxT("Console"));
        guiChoices.Add(wxT("GUI with console"));
        prop->SetChoices(guiChoices);
        
        doc->GetProperties().AddProperty(prop);
        
        wxString port;
#ifdef __WXGTK__
        port = wxT("wxGTK+2");
#elif defined(__WXMOTIF__)
        port = wxT("wxMotif");
#elif defined(__WXMAC__)
        port = wxT("wxMac");
#elif defined(__WXCOCOA__)
        port = wxT("wxCocoa");
#elif defined(__WXX11__)
        port = wxT("wxX11");
#else
        port = wxT("wxMSW");
#endif
        
        prop = new wbProperty(
            _("The toolkit to use."),
            wxVariant(port, wxT("Toolkit")),
            wxT("choice"),
            wxT("HighLevel"));
        
        wxArrayString tkChoices;
        tkChoices.Add(wxT("wxMSW"));
        tkChoices.Add(wxT("wxGTK+1"));
        tkChoices.Add(wxT("wxGTK+2"));
        tkChoices.Add(wxT("wxGTK+3"));
        tkChoices.Add(wxT("wxMotif"));
        tkChoices.Add(wxT("wxMac"));
        tkChoices.Add(wxT("wxOSX/Carbon"));
        tkChoices.Add(wxT("wxOSX/Cocoa"));
        tkChoices.Add(wxT("wxCocoa"));
        tkChoices.Add(wxT("wxX11"));
        tkChoices.Add(wxT("wxMGL"));
        prop->SetChoices(tkChoices);
        
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("The target processor architecture."),
            wxVariant(wxT("Default"), wxT("Processor type")),
            wxT("choice"),
            wxT("HighLevel"));
        
        wxArrayString processorChoices;
        processorChoices.Add(wxT("Default"));
        processorChoices.Add(wxT("32-bit"));
        processorChoices.Add(wxT("32-bit i386"));
        processorChoices.Add(wxT("32-bit PowerPC"));
        processorChoices.Add(wxT("64-bit"));
        processorChoices.Add(wxT("64-bit i686"));
        processorChoices.Add(wxT("Mac Universal Binary"));
        prop->SetChoices(processorChoices);
        
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("Whether to statically or dynamically link to the runtime lib."),
            wxVariant(wxT("Dynamic"), wxT("Runtime linking")),
            wxT("choice"),
            wxT("HighLevel"));
        
        wxArrayString runtimeChoices;
        runtimeChoices.Add(wxT("Static"));
        runtimeChoices.Add(wxT("Dynamic"));
        prop->SetChoices(runtimeChoices);
        
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("Whether to use exceptions."),
            wxVariant(wxT("Yes"), wxT("Use exceptions")),
            wxT("choice"),
            wxT("HighLevel"));
        prop->SetChoices(yesNoChoices);

    }

    {
        wbPropertyCategory category(wxT("Components"));
        
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("Whether to use wxODBC."),
            wxVariant(wxT("No"), wxT("Use ODBC")),
            wxT("choice"),
            wxT("HighLevel"));    
        prop->SetChoices(yesNoChoices);
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("Whether to use XRC."),
            wxVariant(wxT("Yes"), wxT("Use XRC")),
            wxT("choice"),
            wxT("HighLevel"));
        prop->SetChoices(yesNoChoices);
        doc->GetProperties().AddProperty(prop);

        prop = new wbProperty(
            _("Whether to use OpenGL."),
            wxVariant(wxT("No"), wxT("Use OpenGL")),
            wxT("choice"),
            wxT("HighLevel"));    
        prop->SetChoices(yesNoChoices);
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("Whether to use wxMediaCtrl."),
            wxVariant(wxT("No"), wxT("Use wxMediaCtrl")),
            wxT("choice"),
            wxT("HighLevel"));    
        prop->SetChoices(yesNoChoices);
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("Whether to use wxRichTextCtrl."),
            wxVariant(wxT("Yes"), wxT("Use wxRichTextCtrl")),
            wxT("choice"),
            wxT("HighLevel"));
        prop->SetChoices(yesNoChoices);
        doc->GetProperties().AddProperty(prop);

        prop = new wbProperty(
            _("Whether to use wxHtmlWindow."),
            wxVariant(wxT("Yes"), wxT("Use wxHTML")),
            wxT("choice"),
            wxT("HighLevel"));
        prop->SetChoices(yesNoChoices);
        doc->GetProperties().AddProperty(prop);

        prop = new wbProperty(
            _("Whether to use wxPropertyGrid."),
            wxVariant(wxT("Yes"), wxT("Use wxPropertyGrid")),
            wxT("choice"),
            wxT("HighLevel"));
        prop->SetChoices(yesNoChoices);
        doc->GetProperties().AddProperty(prop);

        prop = new wbProperty(
            _("Whether to use wxAUI."),
            wxVariant(wxT("Yes"), wxT("Use wxAUI")),
            wxT("choice"),
            wxT("HighLevel"));
        prop->SetChoices(yesNoChoices);
        doc->GetProperties().AddProperty(prop);

        prop = new wbProperty(
            _("Whether to use wxSTC."),
            wxVariant(wxT("Yes"), wxT("Use wxSTC")),
            wxT("choice"),
            wxT("HighLevel"));
        prop->SetChoices(yesNoChoices);
        doc->GetProperties().AddProperty(prop);

        wxArrayString regexChoices;
        regexChoices.Add(wxT("yes"));
        regexChoices.Add(wxT("no"));
        regexChoices.Add(wxT("sys"));
        regexChoices.Add(wxT("builtin"));
        regexChoices.Add(wxT("default"));

        prop = new wbProperty(
            _("Whether to use wxRegEx."),
            wxVariant(wxT("builtin"), wxT("Use wxRegEx")),
            wxT("choice"),
            wxT("HighLevel"));
        prop->SetChoices(regexChoices);
        doc->GetProperties().AddProperty(prop);

        prop = new wbProperty(
            _("Whether to use wxRibbonControl."),
            wxVariant(wxT("Yes"), wxT("Use wxRibbonControl")),
            wxT("choice"),
            wxT("HighLevel"));
        prop->SetChoices(yesNoChoices);
        doc->GetProperties().AddProperty(prop);
    }

    return true;
}

bool wbConfigDataTemplate::PopulatePropertiesLowLevel(wbConfigDataDocument* doc, int configFlags)
{
    ////// LOW-LEVEL PROPERTIES //////

    wbProperty* prop = NULL;

    {
        wbPropertyCategory category(wxT("Project"));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Your program name."),
            wxVariant(wxT("%EXECUTABLE%"), wxT("Executable name"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Any arguments you wish to pass to the program."),
            wxVariant(wxT(""), wxT("Program arguments"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Working path for running the project."),
            wxVariant(wxT("%AUTO%"), wxT("Working path"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Output files path."),
            wxVariant(wxT("%AUTO%"), wxT("Output path"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Intermediate files path."),
            wxVariant(wxT("%AUTO%"), wxT("Objects path"))));

        doc->GetProperties().AddProperty(new wbProperty(
            _("The name of the project makefile."),
            wxVariant(wxT("%AUTO%"), wxT("Project makefile"))));
    }

    {
        wbPropertyCategory category(wxT("wxWidgets"));
        
        prop = new wbProperty(
            _("The wxWidgets version."),
            wxVariant(wxT("%WXVERSION%"), wxT("wxWidgets version")),
            wxT("editablechoice"),
            wxT(""));
        
        wxArrayString versionChoices;
        versionChoices.Add(wxT("2.6.0"));
        versionChoices.Add(wxT("2.7.0"));
        versionChoices.Add(wxT("2.8.0"));
        versionChoices.Add(wxT("2.8.12"));
        versionChoices.Add(wxT("2.9.0"));
        versionChoices.Add(wxT("%WXVERSION%"));
        prop->SetChoices(versionChoices);
        
        doc->GetProperties().AddProperty(prop);
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("The name of the wxWidgets lib makefile."),
            wxVariant(wxT("%AUTO%"), wxT("wxWidgets makefile"))));

        doc->GetProperties().AddProperty(new wbProperty(
            _("The wxWidgets source tree path."),
            wxVariant(wxT("%AUTO%"), wxT("wxWidgets location"))));       

        doc->GetProperties().AddProperty(new wbProperty(
            _("The path in which wxWidgets is built."),
            wxVariant(wxT("%AUTO%"), wxT("wxWidgets build path"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("The command used to build wxWidgets."),
            wxVariant(wxT("%AUTO%"), wxT("wxWidgets build command"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("The command used to clean wxWidgets."),
            wxVariant(wxT("%AUTO%"), wxT("wxWidgets clean command"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("An optional extra configuration name to identify a build."),
            wxVariant(wxT(""), wxT("CFG"))));

    }

    {
        wbPropertyCategory category(wxT("Tool configuration"));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("The installation path for the compiler."),
            wxVariant(wxT("%AUTO%"), wxT("Compiler location"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("The comma-separated search path for compiler executables. Not used for GCC."),
            wxVariant(wxT("%AUTO%"), wxT("Compiler bin path"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("The comma-separated compiler include path. Not used for GCC."),
            wxVariant(wxT("%AUTO%"), wxT("Compiler include path"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("The comma-separated compiler library path. Not used for GCC."),
            wxVariant(wxT("%AUTO%"), wxT("Compiler lib path"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("The value of PATH when building."),
            wxVariant(wxT("%AUTO%"), wxT("PATH variable"))));

    }
    
    {
        wbPropertyCategory category(wxT("Commands"));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("C++ command."),
            wxVariant(wxT("%AUTO%"), wxT("C++ command"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("C command."),
            wxVariant(wxT("%AUTO%"), wxT("C command"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Linker command."),
            wxVariant(wxT("%AUTO%"), wxT("Linker command"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Resource compiler command."),
            wxVariant(wxT("%AUTO%"), wxT("Resource compiler"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("The name of the make command (usually 'make')."),
            wxVariant(wxT("%AUTO%"), wxT("Make command"))));
    }

    {
        wbPropertyCategory category(wxT("Flags"));
        
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Miscellaneous C++ preprocessor flags."),
            wxVariant(wxT("%AUTO%"),
            wxT("Preprocessor flags"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Optimization flags."),
            wxVariant(wxT("%AUTO%"),
            wxT("Optimizations"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Warning flags."),
            wxVariant(wxT("%AUTO%"),
            wxT("Warnings"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Debug flags."),
            wxVariant(wxT("%AUTO%"), wxT("Debug flags"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Extra options passed unchanged to the compiler."),
            wxVariant(wxT("%AUTO%"), wxT("Extra compile flags"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Libraries."),
            wxVariant(wxT("%AUTO%"), wxT("Libraries"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Comma-separated library search path (no spaces between entries)."),
            wxVariant(wxT("%AUTO%"), wxT("Library path"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Linker flags."),
            wxVariant(wxT("%AUTO%") , wxT("Linker flags"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("C++ search path; comma-separated except for GCC."),
            wxVariant(wxT("%AUTO%"), wxT("Include path"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Resource flags."),
            wxVariant(wxT("%AUTO%"), wxT("Resource flags"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Comma-separated resource path."),
            wxVariant(wxT("%AUTO%"), wxT("Resource path"))));

        doc->GetProperties().AddProperty(new wbProperty(
            _("List of extra files that the executable depends on. Makefiles only."),
            wxVariant(wxT("%AUTO%"), wxT("Extra dependencies"))));
    }
        
    {
        wbPropertyCategory category(wxT("Options"));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Whether to suppress normal rules for creating objects from sources."),
            wxVariant(false, wxT("Suppress source rules"))));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Check to enable generation of the makefile or project file for this configuration."),
            wxVariant(true, wxT("Enable makefile generation"))));
    }

    return true;
}

/// Dynamically expand the %AUTO% variable in the given string.
/// This provides compiler-independent processing for some variables.
bool wbConfigDataTemplate::ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue)
{
    wxString val = inValue;

    // The value of %AUTO%, for each setting
    wxString autoValue ;

    if (name == wxT("Compiler location"))
    {
        // By default, get the location from the appropriate path.
        autoValue = wxGetApp().GetPaths().GetPath(GetCompilerPathVariableName(doc));
    }
    else if (name == wxT("Compiler bin path"))
        autoValue = wxT("%Compiler location%/bin");
    else if (name == wxT("Compiler include path"))
        autoValue = wxT("%Compiler location%/include");
    else if (name == wxT("Compiler lib path"))
        autoValue = wxT("%Compiler location%/lib");
    else if (name == wxT("Working path"))
        autoValue = wxT("%PROJECTDIR%");
    else if (name == wxT("Make command"))
        autoValue = wxT("make");
    else if (name == wxT("C command"))
        autoValue = GetExpandedValue(doc, wxT("C++ command"));
    else if (name == wxT("Project makefile"))
        autoValue = GetExpandedValue(doc, GetMakefileName(doc, false));
    else if (name == wxT("wxWidgets makefile"))
        autoValue = GetExpandedValue(doc, GetMakefileName(doc, true));
    else if (name == wxT("wxWidgets version"))
        autoValue = wxT("%WXVERSION%");
    else if (name == wxT("PATH variable"))
    {
        // Don't use the compiler path directly from the paths list: the template
        // may need to add e.g. /bin to it (and add other paths).
        wxString compilerPath = GetExpandedVariable(doc, wxT("Compiler bin path"), true);

#ifdef __WXMSW__
        wxString separator = wxT(";");
#else
        wxString separator = wxT(":");
#endif
        compilerPath.Replace(wxT(","), separator);
        autoValue = compilerPath + separator + wxT("$(PATH)");
    }
    else if (name == wxT("Output path") || name == wxT("Objects path"))
    {
        autoValue = GetObjectDirName(doc);
    }
    else if (name == wxT("Include path") || name == wxT("Resource path"))
    {
        // E.g. gcc_lib
        wxString libName;
        if (IsVersion25(doc))
        {
            libName = GetLibDirectoryNameWithCFG(IsShared(doc), doc);
            if (!libName.IsEmpty())
                libName = wxT("/") + libName;
        }

        autoValue = wxT("$(WXWIN)/lib") + libName + wxT("/%PORT%%UNIV%%UNICODE%%DEBUG%");

        wxString portFlag, univFlag, unicodeFlag, debugFlag;

        wxString tk = NormalizeToolkit(doc->GetProperty(wxT("Toolkit")), true);
        portFlag = tk;

        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            debugFlag = wxT("d");

        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            unicodeFlag = wxT("u");

        if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
            univFlag += wxT("univ");

        autoValue += wxT(",$(WXWIN)/include,$(WXWIN)/contrib/include");

        autoValue.Replace(wxT("%PORT%"), portFlag);
        autoValue.Replace(wxT("%UNIV%"), univFlag);
        autoValue.Replace(wxT("%UNICODE%"), unicodeFlag);
        autoValue.Replace(wxT("%DEBUG%"), debugFlag);
    }
    else if (name == wxT("Library path"))
    {
        // E.g. gcc_lib
        if (IsVersion25(doc))
        {
            wxString libName = GetLibDirectoryNameWithCFG(IsShared(doc), doc);
            autoValue = wxT("$(WXWIN)/lib/") + libName;
        }
        else
            autoValue = wxT("$(WXWIN)/lib") ;
    }
    else if (name == wxT("wxWidgets location"))
        autoValue = wxT("%WXWIN%");
    else if (name == wxT("wxWidgets build path"))
    {
#ifdef __WXMSW__
        if (IsVersion25(doc))
        {
            autoValue = wxT("%wxWidgets location%/build/msw");
        }
        else
        {
            // 2.4
            autoValue = wxT("%wxWidgets location%/src/msw");
        }
#else
        return false;
#endif
    }
    else if (name == wxT("wxWidgets build command") || name == wxT("wxWidgets clean command"))
    {
        // TODO: USE_HTML, DEBUG_INFO, MSLU, 

        wxString makeCommand = GetExpandedVariable(doc, wxT("Make command"));
        wxString makefileName = GetExpandedVariable(doc, wxT("wxWidgets makefile"));
        wxString str = makeCommand + wxT(" -f ") + makefileName;
        str += wxT(" ");

        if (IsVersion25(doc))
        {
            wxString includeDir = GetExpandedVariable(doc, wxT("Compiler include path"));
            includeDir.Replace(wxT(","), wxT(";"));

            wxString libDir = GetExpandedVariable(doc, wxT("Compiler lib path"));
            libDir.Replace(wxT(","), wxT(";"));

            // TODO: put in VC++ part
            str += wxT("INCLUDE=\"");
            str += includeDir;
            str += wxT("\" ");

            str += wxT("LIB=\"");
            str += libDir;
            str += wxT("\" ");

            str += wxT("USE_XRC=1 ");

            if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
                str += wxT("BUILD=debug ");
            else
                str += wxT("BUILD=release ");
            
            if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
                str += wxT("UNICODE=1 ");
            else
                str += wxT("UNICODE=0 ");
            
            if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
                str += wxT("WXUNIV=1 ");
            else
                str += wxT("WXUNIV=0 ");
            
            if (doc->GetProperty(wxT("Modularity")) == wxT("Modular"))
                str += wxT("MONOLITHIC=0 ");
            else
                str += wxT("MONOLITHIC=1 ");
            
            if (doc->GetProperty(wxT("Use exceptions")) == wxT("Yes"))
                str += wxT("USE_EXCEPTIONS=1 ");
            else
                str += wxT("USE_EXCEPTIONS=0 ");
            
            if (!IsVersion(doc, 2, 9, 0))
            {
                if (doc->GetProperty(wxT("Use ODBC")) == wxT("Yes"))
                    str += wxT("USE_ODBC=1 ");
                else
                    str += wxT("USE_ODBC=0 ");
            }
            
            if (doc->GetProperty(wxT("Use OpenGL")) == wxT("Yes"))
                str += wxT("USE_OPENGL=1 ");
            else
                str += wxT("USE_OPENGL=0 ");
            
            if (doc->GetProperty(wxT("Use wxMediaCtrl")) == wxT("Yes"))
                str += wxT("USE_MEDIA=1 ");
            else
                str += wxT("USE_MEDIA=0 ");
            
            if (IsVersion(doc, 2, 8, 0))
            {
                if (doc->GetProperty(wxT("Use wxRichTextCtrl")) == wxT("Yes"))
                    str += wxT("USE_RICHTEXT=1 ");
                else
                    str += wxT("USE_RICHTEXT=0 ");
            }
            
            if (doc->GetProperty(wxT("Use wxHTML")) == wxT("Yes"))
                str += wxT("USE_HTML=1 ");
            else
                str += wxT("USE_HTML=0 ");
            
            if (doc->GetProperty(wxT("Use XRC")) == wxT("Yes"))
                str += wxT("USE_XRC=1 ");
            else
                str += wxT("USE_XRC=0 ");
            
            if (IsVersion(doc, 2, 9, 1))
            {
                if (doc->GetProperty(wxT("Use wxRibbonControl")) == wxT("Yes"))
                    str += wxT("USE_RIBBON=1 ");
                else
                    str += wxT("USE_RIBBON=0 ");
            }
            
            if (IsVersion(doc, 2, 9, 0))
            {
                if (doc->GetProperty(wxT("Use wxPropertyGrid")) == wxT("Yes"))
                    str += wxT("USE_PROPGRID=1 ");
                else
                    str += wxT("USE_PROPGRID=0 ");
            }

            if (IsVersion(doc, 2, 8, 0))
            {
                if (doc->GetProperty(wxT("Use wxAUI")) == wxT("Yes"))
                    str += wxT("USE_AUI=1 ");
                else
                    str += wxT("USE_AUI=0 ");
            }
            
            if (IsVersion(doc, 2, 9, 0))
            {
                if (doc->GetProperty(wxT("Use wxSTC")) == wxT("Yes"))
                    str += wxT("USE_STC=1 ");
                else
                    str += wxT("USE_STC=0 ");
            }

            if (doc->GetProperty(wxT("GUI mode")) == wxT("GUI") || doc->GetProperty(wxT("GUI mode")) == wxT("GUI with console"))
                str += wxT("USE_GUI=1 ");
            else
                str += wxT("USE_GUI=0 ");
            
            if (doc->GetProperty(wxT("Runtime linking")) == wxT("Dynamic"))
                str += wxT("RUNTIME_LIBS=dynamic ");
            else
                str += wxT("RUNTIME_LIBS=static ");

            if (IsShared(doc))
                str += wxT("SHARED=1 ");
            else
                str += wxT("SHARED=0 ");

            if (doc->GetProperty(wxT("Processor type")).Contains(wxT("64-bit")))
            {
                if (IsVersion29(doc))
                    str += wxT("TARGET_CPU=X64 ");
                else
                    str += wxT("TARGET_CPU=AMD64 ");
            }
        }
        else
        {
            // 2.4
            str += wxT("WXWIN=\"");
            str += GetExpandedVariable(doc, wxT("wxWidgets location"));
            str += wxT("\" ");

            // TODO: put in VC++ part
            str += wxT("INCLUDE=\"");
            str += GetExpandedVariable(doc, wxT("Compiler include path"));
            str += wxT("\" ");

            if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
                str += wxT("FINAL=0 ");
            else
                str += wxT("FINAL=1 ");
            
            if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
                str += wxT("UNICODE=1 ");
            else
                str += wxT("UNICODE=0 ");
            
            if (doc->GetProperty(wxT("GUI mode")) == wxT("GUI") || doc->GetProperty(wxT("GUI mode")) == wxT("GUI with console"))
                str += wxT("wxUSE_GUI=1 ");
            else
                str += wxT("wxUSE_GUI=0 ");            
        }

        wxString cfg = GetExpandedVariable(doc, wxT("CFG"));
        if (!cfg.IsEmpty())
        {
            str += wxT("CFG=");
            str += cfg;
            str += wxT(" ");
        }

        if (name == wxT("wxWidgets build command"))
            str += wxT("all");
        else
            str += wxT("clean");

        autoValue = str;
    }
    else if (name == wxT("CFG"))
    {
        autoValue = wxEmptyString;
    }
    else
    {
        // We didn't explicitly process it, so return false
        val.Replace(wxT("%AUTO%"), autoValue);

        outValue = val;
        return false;
    }

    val.Replace(wxT("%AUTO%"), autoValue);

    outValue = val;

    return true;
}

/// Get full description, including interesting paths and commands.
wxString wbConfigDataTemplate::GetFullDescription(wbConfigDataDocument* doc)
{
    wxString bodyString = wbGetSystemColoursBodyTag();
    wxString descr = wxT("<HTML>") + bodyString;
    descr += wxT("<B>") + GetDescription() + wxT("</B>");
    descr += wxT("\n<P>\n");

    if (doc)
    {
        descr += wxT("<hr>");
        descr += wxString(wxT("<h3>")) + _("Summary:") << wxT("</h3>");
        descr += _("The project will be built with:");
        descr += wxT("<br><tt>");
        descr += wbTextToHTML(GetBuildCommand(doc->GetProject(), doc), false);
        descr += wxT("</tt>\n<P>\n");
        
        descr += _("The project will be run with:");
        descr += wxT("<br><tt>");
        descr += wbTextToHTML(GetRunCommand(doc->GetProject(), doc), false);
        descr += wxT("</tt>\n<P>\n");
        
        descr += _("wxWidgets will be built with:");
        descr += wxT("<br><tt>");
        descr += wbTextToHTML(GetBuildFrameworkCommand(doc->GetProject(), doc), false);
        descr += wxT("</tt>\n<P>\n");

        descr += _("The wxWidgets build path is:");
        descr += wxT("<br><tt>");
        descr += wbTextToHTML(GetExpandedValue(doc, wxT("%wxWidgets build path%")), false);
        descr += wxT("</tt>");

        descr += wxT("<hr>");
        descr += wxT("<h3>");
        descr += _("Details:");
        descr += wxT("</h3>");

        descr += wxT("<table border=0>\n");

        size_t i;
        for (i = 0; i < doc->GetProperties().GetCount(); i++)
        {
            wbProperty* prop = doc->GetProperties().GetNth(i);
            wxString value = GetExpandedVariable(doc, prop->GetName());
            descr += wxT("<tr><td align=right width=180 valign=top><b>");
            descr += prop->GetName();
            descr += wxT("</b></td><td align=left valign=top>");
            descr += wbTextToHTML(value, false);
            descr += wxT("</td></tr>\n");
        }
        descr += wxT("</table>\n");
    }

    descr += wxT("</BODY></HTML>");
    
    return descr;
}

// Find absolute filename for the headerFile included in (absolute) sourceFile, given that include files may be
// relative to workingDir.
wxString wbConfigDataTemplate::FindHeaderInIncludes(const wxString& projectFolder, const wxString& workingDir, const wxString& sourceFile, const wxString& headerFile, const wxArrayString& includes)
{
    // Try current source path
    wxString absoluteHeaderFile = wxPathOnly(sourceFile) + wxFILE_SEP_PATH + headerFile;
    if (wxFileExists(absoluteHeaderFile))
        return absoluteHeaderFile;

    // Try project-relative
    absoluteHeaderFile = projectFolder + wxFILE_SEP_PATH + headerFile;
    if (wxFileExists(absoluteHeaderFile))
        return absoluteHeaderFile;

    // Try includes
    size_t i;
    for (i = 0; i < includes.GetCount(); i++)
    {
        wxString includePath = includes[i];
        if (!wxIsAbsolutePath(includePath))
            includePath = workingDir + wxFILE_SEP_PATH + includePath;

        //  Now try to find the file
        wxString absoluteHeaderFile1 = includePath + wxFILE_SEP_PATH + headerFile;

        // Normalize
        wxFileName headerFilename(absoluteHeaderFile1);
        headerFilename.Normalize(wxPATH_NORM_ALL);
        absoluteHeaderFile1 = headerFilename.GetFullPath();

        if (wxFileExists(absoluteHeaderFile1))
            return absoluteHeaderFile1;
    }

    // If not found, return it relative to the project and hope for the best
    return absoluteHeaderFile;
}

/// Generate dependencies for given file
bool wbConfigDataTemplate::GenerateDependencies(pmProject* project, wxArrayString& dependencies, const wxString& filename, const wxString& workingDir, const wxArrayString& includes)
{
    wxString fullPath = filename;
    if (!wxIsAbsolutePath(fullPath))
        fullPath = project->GetProjectFolder() + wxFILE_SEP_PATH + filename;
    wxFileName fname(fullPath);
    fname.Normalize();
    fullPath = fname.GetFullPath();

    if (dependencies.Index(fullPath) == wxNOT_FOUND && wxFileExists(fullPath))
    {
        wxArrayString includeFilenames;
        
        dependencies.Add(fullPath);
        
        {            
            wxTextFile textFile(fullPath);
            textFile.Open();
            size_t i;
            for (i = 0; i < textFile.GetLineCount(); i++)
            {
                wxString line = textFile[i];
                if (line.Find(wxT("#include")) != wxNOT_FOUND)
                {
                    line.Trim(false);
                    wxStringTokenizer tkz(line, wxT(" <>\""));
                    wxString includeToken = tkz.GetNextToken();
                    wxString filenameToken = tkz.GetNextToken();
                    if (filenameToken.IsEmpty())
                        filenameToken = tkz.GetNextToken();
                    
                    if (!filenameToken.IsEmpty())
                    {
                        // The file may have been specified relative to this file, so if it doesn't
                        // exist relative to the project, make it relative to this file

                        wxString absoluteIncludeFilename = FindHeaderInIncludes(project->GetProjectFolder(), workingDir, fullPath, filenameToken, includes);
                        //wxLogDebug(wxT("Added %s"), absoluteIncludeFilename.c_str());

                        includeFilenames.Add(absoluteIncludeFilename);
                    }
                }
            }
        }
        
        // Now recurse
        size_t i;
        for (i = 0; i < includeFilenames.GetCount(); i++)
        {
            wxString f = includeFilenames[i];
            //wxLogDebug(wxT("Looking at %s"), f.c_str());
            GenerateDependencies(project, dependencies, f, workingDir, includes);
        }
    }

    return true;
}

/// Return the generated dependencies as a space-separated string
wxString wbConfigDataTemplate::FormatDependencies(pmProject* project, wbConfigDataDocument* doc, const wxString& filename, bool forwardSlashes, const wxString& makeFilename)
{
    wxString workingDir = wxPathOnly(makeFilename);
    wxArrayString includePaths;
    if (doc)
    {
        wxString includePathStrExpanded;
        wxString includePathStrUnexpanded;
        wxArrayString includePathsUnexpanded;
        wxArrayString includePathsExpanded;

        // Wrong!!!! Include path can be $(shell wx-config ...) which won't
        // be expanded here, and will cause errors within MakeRelativeTo.

        includePathStrExpanded = GetExpandedVariable(doc, wxT("Include path"), true /* expand WXWIN etc. */);
        includePathStrUnexpanded = GetExpandedVariable(doc, wxT("Include path"), false /* don't expand WXWIN etc. */);
        
        wbSplitPaths(includePathStrExpanded, wxT(",;"), includePathsExpanded);
        wbSplitPaths(includePathStrUnexpanded, wxT(",;"), includePathsUnexpanded);

        // Eliminate $(shell ...) type paths that will cause problems
        size_t i;
        for (i = 0; i < includePathsExpanded.GetCount(); i++)
        {
            wxString str = includePathsUnexpanded[i];
            if (str.Find(wxT("$(shell")) != wxNOT_FOUND)
            {
                includePathsExpanded.RemoveAt(i);
                includePathsUnexpanded.RemoveAt(i);
                i --;
            }
        }        

        // Now eliminate all the paths including wxWidgets, since we'll get far too many
        // dependencies.
        for (i = 0; i < includePathsExpanded.GetCount(); i++)
        {
            if (includePathsUnexpanded[i].Find(wxT("$(WXWIN)")) == wxNOT_FOUND)
                includePaths.Add(includePathsExpanded[i]);
        }
    }

    wxArrayString dependencies;
    GenerateDependencies(project, dependencies, filename, workingDir, includePaths);

    wxString deps;

    size_t i;
    for (i = 0; i < dependencies.GetCount(); i++)
    {
        wxString dep = dependencies[i];

        // Make relative to *makefile*, not project
        dep = MakeRelativeTo(project, dep, makeFilename);

#ifdef __WXMSW__
        if (forwardSlashes)
            dep.Replace(wxT("\\"), wxT("/"));
#endif
#if 0
        if (wxIsAbsolutePath(dep))
        {
            wxFileName fname(dep);
            fname.MakeRelativeTo(project->GetProjectFolder());
            dep = fname.GetFullPath();

        }
#endif
        if (dep.Find(wxT(" ")) != wxNOT_FOUND)
        {
            dep = wxT("\"") + dep + wxT("\"");
        }

        if (!deps.IsEmpty())
            deps += wxT(" ");
        deps += dep;
    }
    return deps;
}

/// Returns the setup.h file under the lib dir, or the main one.
/// This implementation is for Windows only (and not gcc using configure).
wxString wbConfigDataTemplate::GetSetupFilename(wbConfigDataDocument* doc, bool underLib)
{
    wxString includeFile;
    if (!underLib)
    {
        includeFile = wxT("%wxWidgets location%/include/wx/msw/setup.h");
    }
    else
    {
        includeFile = wxT("%wxWidgets location%/lib/") + GetLibDirectoryNameWithCFG(IsShared(doc), doc) + wxT("/%PORT%%UNIV%%UNICODE%%DEBUG%/wx/setup.h");
        
        wxString portFlag, univFlag, unicodeFlag, debugFlag, sharedFlag;
        portFlag = wxT("msw");
        
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            debugFlag = wxT("d");
        
        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            unicodeFlag = wxT("u");
        
        if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
            univFlag += wxT("univ");
        
        if (IsShared(doc))
            sharedFlag = wxT("??");

        includeFile.Replace(wxT("%PORT%"), portFlag);
        includeFile.Replace(wxT("%UNIV%"), univFlag);
        includeFile.Replace(wxT("%UNICODE%"), unicodeFlag);
        includeFile.Replace(wxT("%DEBUG%"), debugFlag);
        includeFile.Replace(wxT("%SHARED%"), sharedFlag);
    }

    includeFile = DoVariableSubstitutions(doc, includeFile);
    return includeFile;
}

/// Returns the full path of wx/version.h.
wxString wbConfigDataTemplate::GetVersionFilename(wbConfigDataDocument* doc)
{
    wxString versionFile = wxT("%wxWidgets location%/include/wx/version.h");
    versionFile = DoVariableSubstitutions(doc, versionFile, true);
    return versionFile;
}

/// Add the suffix of the source file to the root supplied, to
/// create e.g. $*.cpp
wxString wbConfigDataTemplate::AddSourceSuffix(const wxString& root, const wxString& sourceFile)
{
    wxString file, path, ext;
    wxFileName::SplitPath(sourceFile, & path, & file, & ext);

    wxString s = root + wxT(".") + ext;
    return s;
}

// Returns the lib path under %WXWIN%/lib where things are built, with CFG appended if present
wxString wbConfigDataTemplate::GetCPUSuffix(wbConfigDataDocument* doc)
{
    wxString processorType = doc->GetProperty(wxT("Processor type"));
    if (processorType.Contains(wxT("64-bit")))
    {
        if (IsVersion29(doc))
            return wxT("_x64");
        else
            return wxT("_amd64");
    }
    else
        return wxEmptyString;
}

/// Add subordinate WIN32 libs to lib
void wbConfigDataTemplate::AddWin32Components(wbConfigDataDocument* doc, wxString& lib, bool unixFormat)
{
    // Note that for 64-bit compilation, names are still e.g. open32.lib.

    wxString odbcLibWin32;
    if (!IsVersion(doc, 2, 9, 0))
    {
        if (doc->GetProperty(wxT("Use ODBC")) == wxT("Yes"))
        {
            if (unixFormat)
                odbcLibWin32 = wxT(" -lodbc32");
            else
                odbcLibWin32 = wxT(" odbc32.lib");
        }
    }
    
    wxString glLibWin32;
    if (doc->GetProperty(wxT("Use OpenGL")) == wxT("Yes"))
    {
        if (unixFormat)
            glLibWin32 = wxT(" -lopengl32");
        else
            glLibWin32 = wxT(" opengl32.lib");
    }
    lib += odbcLibWin32;
    lib += glLibWin32;
}

/// Makes the given source filename (which may be relative to the project path)
/// relative to the given path
wxString wbConfigDataTemplate::MakeRelativeTo(pmProject* project, const wxString& sourceFilename, const wxString& makeFilename)
{
    wxString absoluteFilename = sourceFilename;
    if (!wxIsAbsolutePath(sourceFilename))
    {
        absoluteFilename = project->GetProjectFolder() + wxT("/") + sourceFilename;
    }
    wxFileName f(absoluteFilename);
    wxString makefilePath = wxPathOnly(makeFilename);
    if (f.MakeRelativeTo(makefilePath))
        return f.GetFullPath();
    else
        return sourceFilename;
}

/// Returns an absolute path containing the makefile
wxString wbConfigDataTemplate::GetAbsoluteMakefilePath(pmProject* project, wbConfigDataDocument* doc)
{
    wxString makefile = GetExpandedVariable(doc, wxT("Project makefile"));
    if (!wxIsAbsolutePath(makefile))
    {
        makefile = project->GetProjectFolder() + wxT("/") + makefile;
    }
    wxFileName fn(makefile);
    fn.Normalize(wxPATH_NORM_LONG|wxPATH_NORM_DOTS|wxPATH_NORM_TILDE|wxPATH_NORM_ABSOLUTE);
    makefile = fn.GetFullPath();

    wxString makefilePath = wxPathOnly(makefile);
    return makefilePath;
}

/// Checks that wxWidgets setup.h settings are consistent with the configuration
bool wbConfigDataTemplate::CheckSettingsConsistent(pmProject* project, wbConfigDataDocument* doc, bool& savedSettings)
{
    // Get main setup.h
    wxString setupFilename = GetSetupFilename(doc, false);

    wbSetupChecker checker;
    if (setupFilename.IsEmpty())
    {
#ifdef __WXMSW__
#endif
    }
    else if (checker.LoadFile(setupFilename))
    {
        wxString msg ;
        // Make the changes: they'll only be saved if the user answers Yes.
        if (checker.CheckSettings(doc, msg, true))
        {
            wxString msg2 = wxString::Format(_("The setup file %s\nis not consistent with the current settings.\nThe required changes are:\n\n%s\nPress Yes to change the settings in setup.h, No to continue anyway, or Cancel to stop the build."), (const wxChar*) setupFilename, (const wxChar*) msg);
            int ans = wxMessageBox(msg2, _("wxWidgets settings inconsistency detected"), wxYES_NO|wxCANCEL, wxTheApp->GetTopWindow());

            if (ans == wxCANCEL)
                return false;
            else if (ans == wxYES)
            {
                checker.SaveFile();
                savedSettings = true;
                return true;
            }
        }
    }
    savedSettings = false;
    return true;
}

/// Write the string to the given makefile, replacing only part in comments if present.
bool wbConfigDataTemplate::WriteMakefile(pmProject* project, const wxString& filename, const wxString& content, const wxString& encoding,
        const wxString& commentStart, const wxString& commentEnd)
{
	bool success = false;

    if (wxFileExists(filename))
    {
        wbSourceFile sourceFile(project, filename, encoding, 0 /* don't replace tabs */);
        sourceFile.SetCommentMarkers(commentStart, commentEnd);
        sourceFile.Read();

        int sectionStart, sectionEnd;
        if (sourceFile.FindSection(wxT("generated body"), sectionStart, sectionEnd))
        {
            wxString content1 = content;
            sourceFile.ReplaceSection(content1, sectionStart, sectionEnd);
            success = sourceFile.Write(project, encoding);
        }
    }
	else
	{
		wxString content1 = commentStart + wxT(" generated body") + wbNEWLINE + content + commentEnd + wxT(" generated body") + wbNEWLINE;
		success = wbWriteText(filename, content1, project, encoding);
	}
	if (!success)
	{
		wxString msg;
		msg.Printf(_("Could not write to %s.\nYou may be viewing this file."), (const wxChar*) filename);
		wxLogError(msg);
	}
	return success;
}

/// Get the first doc in the list
wbConfigDataDocument* wbConfigDataTemplate::GetFirstConfigDoc(const wxList& configs)
{
    if (configs.GetCount() > 0)
        return wxDynamicCast(configs.GetFirst()->GetData(), wbConfigDataDocument);
    else
        return NULL;
}

/// Returns true if at least one configuration was enabled.
bool wbConfigDataTemplate::IsEnabled(const wxList& configs) const
{
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = (wbConfigDataDocument*) node->GetData();

        if (doc->IsEnabled())
            return true;

        node = node->GetNext();
    }

    return false;
}

/// Gets the first enabled configuration as the default configuration
wbConfigDataDocument* wbConfigDataTemplate::GetDefaultConfiguration(const wxList& configs) const
{
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = (wbConfigDataDocument*) node->GetData();

        if (doc->IsEnabled())
            return doc;

        node = node->GetNext();
    }

    return NULL;
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbConfigDataTemplate::IntegrityCheck(wbIntegrityErrorInstanceArray& errors, const wxList& configs)
{
    // TODO: this is probably an invalid check since it's permissable to have
    // multiple configurations with different toolkits
#if 0
    wxString toolkitMode;
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = (wbConfigDataDocument*) node->GetData();
        if (toolkitMode.IsEmpty())
            toolkitMode = doc->GetProperty(wxT("Toolkit"));

        if (toolkitMode != doc->GetProperty(wxT("Toolkit")))
        {
            wbIntegrityErrorInstance inst(wbIntegrityErrorInconsistentConfiguration, doc);

            wxString extraText;
            extraText.Printf(_("The Toolkit property in your configurations is not consistently set. Please set them to the same value and regenerate the project file.<p>Click <a href=\"config:%ld\">here</a> to see the configuration."), (long) doc);
            inst.SetExtraDescription(extraText);
            
            errors.Add(inst);
            break;
        }

        node = node->GetNext();
    }
#endif
}

#endif

/// Returns the lib path under %WXWIN%/lib where things are built, with CFG appended if present
wxString wbConfigDataTemplate::GetLibDirectoryNameWithCFG(bool isShared, wbConfigDataDocument* doc)
{
    wxString baseLibName = GetLibDirectoryName(doc, isShared);

    wxString cfg = GetExpandedVariable(doc, wxT("CFG"));

    return baseLibName + cfg;
}

/*!
 * The data for the property editor.
 */

IMPLEMENT_CLASS(wbConfigPropertyEditorData, wxPropertyEditorData)

wbConfigPropertyEditorData::wbConfigPropertyEditorData()
{
    m_document = NULL;
}

wbConfigPropertyEditorData::~wbConfigPropertyEditorData()
{
}

/// Apply the property.
bool wbConfigPropertyEditorData::ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh)
{
    wxList configs;
    GetConfigsToModify(configs);

    size_t i;
    for (i = 0; i < configs.GetCount(); i++)
    {
        wbConfigDataDocument* doc = wxDynamicCast(configs.Item(i)->GetData(), wbConfigDataDocument);

        if (doc)
        {
            wbProperty* prop = doc->GetProperties().FindProperty(property->GetName());
            if (prop)
            {
                prop->SetValue(property->GetVariant());
                wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
                if (dialogModule && doc->GetProject())
                {
                    dialogModule->SetMakefileDirty(doc->GetProject(), NULL, true, true);
                    doc->GetProject()->SetModified(true);
                }
            }
        }
    }

    return true;
}

/// Can we edit this property?
bool wbConfigPropertyEditorData::CanEditProperty(wbProperty* prop) 
{
    return prop->GetEditorType() != wxT("readonly");
}

/// The default property
wxString wbConfigPropertyEditorData::GetDefaultProperty()
{
    return wxEmptyString;
}

/// Notification that the properties have been modified
void wbConfigPropertyEditorData::Modify()
{
}

/// Transfer properties from document to this data
void wbConfigPropertyEditorData::TransferFromDocument(wbConfigDataDocument* doc)
{
    GetProperties() = doc->GetProperties();
}

/// Transfer properties from data to this document
void wbConfigPropertyEditorData::TransferToDocument(wbConfigDataDocument* doc)
{
    doc->GetProperties() = GetProperties();
}

/// Get the background colour for the named property.
wxColour wbConfigPropertyEditorData::GetPropertyColour(const wxString& name)
{
    // Use default alternate row colouring
    return wxColour();
#if 0
    wbProperty* prop = m_properties.FindProperty(name);
    if (prop && pmGetProjectManager().GetConfigValueBool(wxT("General/ColourProperties")))
    {
        // High-level properties
        if (prop->GetGroupName() == wxT("HighLevel"))
        {
            return wxColour(252, 253, 147);
        }
        else
        {
            return wxColour(221, 222, 255);
        }
    }
    else
        return wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
#endif
}

/// Get all the other documents to update
void wbConfigPropertyEditorData::GetConfigsToModify(wxList& configs)
{
    pmProject* currentProject = pmGetProjectManager().GetSelectedProject();
    if (m_configs.IsEmpty() || !currentProject)
        return;

    configs.Clear();
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

    if (dialogModule)
    {
        size_t i;
        for (i = 0; i < m_configs.GetCount(); i++)
        {
            wbConfigDataDocument* doc = wxDynamicCast(dialogModule->FindConfiguration(currentProject, m_configs[i]), wbConfigDataDocument);
            if (doc && (doc != m_document))
                configs.Append(doc);
        }
    }
}

#define wbGET_PROPERTY(name) (GetExpandedVariable(doc, name))

/*!
 * MinGW template
 */

IMPLEMENT_CLASS(wbConfigDataTemplateMinGW, wbConfigDataTemplate)

wbConfigDataTemplateMinGW::wbConfigDataTemplateMinGW(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
                          const wxString& typeName, const wxString& defaultExtension):
    wbConfigDataTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension)
{
// To avoid confusion with make commands, by default DialogBlocks uses its bundled make command.

    SetDescription(_("Compiles with MinGW without using configure. It uses MinGW make (not MSYS make). \
<P> \
If you are using wxWidgets 2.4.x, please use the GCC compiler template, or make wxWidgets by hand \
using instructions in docs/msw/install.txt, since DialogBlocks does not support invoking wxWidgets' makefile.g95 automatically."));
}

wbConfigDataTemplateMinGW::~wbConfigDataTemplateMinGW()
{
}

/// Checks the path
bool wbConfigDataTemplateMinGW::CheckCompilerPath(const wxString& path, wxString& errMsg)
{
    bool success = !path.IsEmpty() && wxDirExists(path) && wxDirExists(path + wxT("\\bin"));
    if (!success)
    {
        if (path.IsEmpty())
            errMsg.Printf(_("The path was empty"));
        else
            errMsg.Printf(_("Could not find %s."), (const wxChar*) path);
    }
    return success;
}

// static bool s_lastEventWasError = false;

/// Recognise a compiler warning, return true if it is one
bool wbConfigDataTemplateMinGW::RecogniseWarning(const wxString& line, bool& trueWarning)
{
    bool success =
           (line.Find(wxT(": note:")) != wxNOT_FOUND ||
            line.Find(wxT(": warning")) != wxNOT_FOUND ||
            line.Find(wxT(": attention")) != wxNOT_FOUND || // French
            line.Find(wxT("Warning:")) != wxNOT_FOUND ||
            line.Find(wxT(": WARNING:")) != wxNOT_FOUND     // configure
            );
    trueWarning = success;
    return success;
}

/// Recognise a compiler error, return true if it is one
bool wbConfigDataTemplateMinGW::RecogniseError(const wxString& line, bool& trueError)
{
    bool success = true;

    if (line.Mid(0, 12) == wxT("*** Creating"))
    {
        success = false;
        trueError = false;
    }
    else if (line.Mid(0, 19) == wxT("*** ranlib: warning"))
    {
        success = false;
        trueError = false;
    }
    else if (line.Mid(0, 11) == wxT("*** ranlib:") && line.Find(wxT("has no symbols")) != wxNOT_FOUND)
    {
        success = false;
        trueError = false;
    }
    // If it's indented, it's a continuation of a previous warning or error
    else if (line.Mid(0, 7) == wxT("***    "))
    {
        success = false;
        trueError = false;
    }
    else if (line.Find(wxT("*** In file included from")) == 0 ||
             line.Find(wxT(": In ")) != wxNOT_FOUND ||
             line.Find(wxT("Each undeclared identifier")) != wxNOT_FOUND ||
             line.Find(wxT("function it appears in")) != wxNOT_FOUND ||
             line.Find(wxT("is a directory")) != wxNOT_FOUND ||
             line.Find(wxT("At global scope:")) != wxNOT_FOUND ||
             line.Find(wxT("instantiated from ")) != wxNOT_FOUND ||
             line.Find(wxT("warning generated")) != wxNOT_FOUND ||
             line.Find(wxT("warnings generated")) != wxNOT_FOUND
             )
    {
        success = false;
        trueError = false;
    }
    else if (line.Find(wxT("undeclared (first use this function)")) != wxNOT_FOUND)
    {
        success = true;
        trueError = success;
    }
    else
    {
        bool tmp;
        if (! ((line.Mid(0, 4) == wxT("*** ")) && !RecogniseWarning(line, tmp) &&
            line.Find(wxT(": In ")) == wxNOT_FOUND))
        {
            success = false;
            trueError = success;
        }
        else
        {
            success = true;
            trueError = success;
        }
    }

    return success;
}

/// Parse the given compiler output line
bool wbConfigDataTemplateMinGW::ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column)
{
    bool tmp;
    if (!RecogniseWarning(line, tmp) && !RecogniseError(line, tmp))
        return false;

    if (line.Find(wxT(":")) == wxNOT_FOUND)
        return false;

    wxString l = line;
    if (line.Mid(0, 4) == wxT("*** "))
        l = l.Mid(4);

    sourceFile = l.BeforeFirst(wxT(':'));
    l = l.AfterFirst(wxT(':'));

    wxString strLine = l.BeforeFirst(wxT(':'));
    if (strLine.Length() > 5 || !strLine.IsNumber())
        lineNo = -1;
    else
        lineNo = wxAtoi(strLine);

    // No column
    column = -1;

    return true;
}

bool wbConfigDataTemplateMinGW::PopulateProperties(wbConfigDataDocument* doc, int configFlags)
{
    wbConfigDataTemplate::PopulateProperties(doc, configFlags);

    // Set things that won't change for this template, unless the user
    // alters it. Other properties should be determined on demand from
    // higher-level settings.
    // doc->SetProperty(wxT("C++ command"), wxT("g++.exe"));
    // doc->SetProperty(wxT("Resource compiler"), wxT("windres.exe"));
    // doc->SetProperty(wxT("Make command"), wxT("mingw32-make.exe"));

    return true;
}

/// Dynamically expand the %AUTO% variable in the given string
bool wbConfigDataTemplateMinGW::ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue)
{
    wxString val = inValue;

    // The value of %AUTO%, for each setting
    wxString autoValue ;

    if (name == wxT("Preprocessor flags"))
    {
        if (doc->GetProperty(wxT("Use exceptions")) != wxT("Yes"))
            autoValue = wxT("-fno-exceptions ");

        //autoValue += wxT("-fno-rtti -fno-pcc-struct-return -fstrict-aliasing -Wall -Wno-write-strings -D__WXMSW__ -D__GNUWIN32__ -D__WIN95__");
        // 2.9.2 needs RTTI
        autoValue += wxT("-fno-pcc-struct-return -fstrict-aliasing -Wall -Wno-write-strings -D__WXMSW__ -D__GNUWIN32__ -D__WIN95__");
        
        if (IsShared(doc))
            autoValue += wxT(" -DWXUSINGDLL");

        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            autoValue += wxT(" -DUNICODE");
        else
            autoValue += wxT(" -DwxUSE_UNICODE=0");
    }
    else if (name == wxT("Make command"))
        autoValue = wxT("mingw32-make.exe");
    else if (name == wxT("Resource compiler"))
        autoValue = wxT("windres.exe");
    else if (name == wxT("C++ command"))
        autoValue = wxT("g++.exe");
    else if (name == wxT("Linker command"))
        autoValue = wxT("g++.exe");
    else if (name == wxT("C command"))
        autoValue = wxT("gcc.exe");
    else if (name == wxT("Compiler bin path"))
    {
        // Make sure that the correct makefile is found (so bundle it with DB to make sure)
        // No, don't: use mingw32-make instead
        // autoValue = wxT("%DIALOGBLOCKSDIR%/bin;%Compiler location%/bin");
        autoValue = wxT("%Compiler location%/bin");
    }
    else if (name == wxT("Optimizations"))
    {
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            autoValue = wxT("-O0");
        else
            autoValue = wxT("-O2"); // needs to be -O2 in wxWidgets 2.9 otherwise get compile errors (ambiguity)
    }
    else if (name == wxT("Warnings"))
        autoValue = wxT("-Wall -Wno-write-strings");
    else if (name == wxT("Debug flags"))
    {
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))        
            autoValue = wxT("-D__WXDEBUG__ -ggdb");
        else
            autoValue = wxEmptyString;
    }
    else if (name == wxT("Libraries"))
    {
        wxString modularSuffix;
        wxString monolithicSuffix;
        wxString componentSuffix;

        wxString tkSuffix = NormalizeToolkit(doc->GetProperty(wxT("Toolkit")), true);

        wxString versionSuffix = GetVersionPrefix(GetExpandedVariable(doc, wxT("wxWidgets version")));
        wxString unicodeSuffix;
        wxString debugSuffix;
        wxString dllSuffix;

        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            unicodeSuffix = wxT("u");
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        {
            // TODO: needed for Windows?
#if 0
            // debug prefix not used after 2.9.0
            if (GetMajorVersion(doc, 2, 9, 1))
#endif
            debugSuffix = wxT("d");
        }
        if (IsShared(doc))
            dllSuffix = wxT(".dll");

        monolithicSuffix = tkSuffix + versionSuffix + unicodeSuffix + debugSuffix;
        modularSuffix = versionSuffix + unicodeSuffix + debugSuffix;
        componentSuffix = debugSuffix;
        
        wxString libs;

        if (doc->GetProperty(wxT("Modularity")) == wxT("Modular"))
        {
            // The order appears to be important to prevent linking errors.
            // Put advanced libs first.

            wxString odbcLib;
            if (!IsVersion(doc, 2, 9, 0))
            {
                if (doc->GetProperty(wxT("Use ODBC")) == wxT("Yes"))
                {
                    odbcLib = wxT("-lwxbase%MODSUFFIX%_odbc%DLLSUFFIX% ");
                }
            }

            wxString glLib;
            if (doc->GetProperty(wxT("Use OpenGL")) == wxT("Yes"))
            {
                glLib = wxT("-lwx%MONOSUFFIX%_gl%DLLSUFFIX% ");
            }

            wxArrayString advancedLibs = GetAdvancedLibs(doc);
            wxString extraLibs;
            size_t i;
            for (i = 0; i < advancedLibs.GetCount(); i++)
            {
                extraLibs << wxT(" ") << wxT("-lwx%MONOSUFFIX%_") << advancedLibs[i];
            }

            libs = extraLibs + wxT(" ") +
wxT("-lwx%MONOSUFFIX%_adv \
-lwx%MONOSUFFIX%_core ") + odbcLib + glLib +
wxT("-lwxbase%MODSUFFIX% \
-lwxbase%MODSUFFIX%_net \
-lwxbase%MODSUFFIX%_xml \
-lwxtiff%COMPSUFFIX% \
-lwxjpeg%COMPSUFFIX% \
-lwxpng%COMPSUFFIX% \
-lwxzlib%COMPSUFFIX% \
-lwxregex%UNICODESUFFIX%%COMPSUFFIX% \
-lwxexpat%COMPSUFFIX% \
-lkernel32 \
-luser32 \
-lgdi32 \
-lcomdlg32 \
-lwinspool \
-lwinmm \
-lshell32 \
-lcomctl32 \
-lole32 \
-loleaut32 \
-luuid \
-lrpcrt4 \
-ladvapi32 \
-lwsock32") ;
        }
        else
        {
            libs = wxT("\
-lwx%MONOSUFFIX% \
-lwxtiff%COMPSUFFIX% \
-lwxjpeg%COMPSUFFIX% \
-lwxpng%COMPSUFFIX% \
-lwxzlib%COMPSUFFIX% \
-lwxregex%UNICODESUFFIX%%COMPSUFFIX% \
-lwxexpat%COMPSUFFIX% \
-lkernel32 \
-luser32 \
-lgdi32 \
-lcomdlg32 \
-lwinspool \
-lwinmm \
-lshell32 \
-lcomctl32 \
-lole32 \
-loleaut32 \
-luuid \
-lrpcrt4 \
-ladvapi32 \
-lwsock32") ;
        }

        AddWin32Components(doc, libs, true);

        libs.Replace(wxT("%MODSUFFIX%"), modularSuffix);
        libs.Replace(wxT("%MONOSUFFIX%"), monolithicSuffix);
        libs.Replace(wxT("%COMPSUFFIX%"), componentSuffix);
        libs.Replace(wxT("%DLLSUFFIX%"), dllSuffix);
        libs.Replace(wxT("%UNICODESUFFIX%"), unicodeSuffix);
        autoValue = libs;
    }
    else if (name == wxT("Linker flags"))
    { 
        // NB: warn user that they need to add -mthreads for threaded apps.
        // Then they will need to distribute mingwm10.dll.

        // autoValue = wxT("-mthreads -Wl,--subsystem,windows -mwindows");

        if (doc->GetProperty(wxT("GUI mode")) == wxT("Console") || doc->GetProperty(wxT("GUI mode")) == wxT("GUI with console"))
            autoValue = wxT("-Wl,--subsystem,console -mconsole");
        else
            autoValue = wxT("-Wl,--subsystem,windows -mwindows");
    }
    else if (name == wxT("wxWidgets build path"))
    {
        if (IsVersion25(doc))
            autoValue = wxT("%wxWidgets location%/build/msw");
        else
            autoValue = wxT("%wxWidgets location%/src/msw");
    }
    else if (name == wxT("PATH variable"))
    {
        // Don't use the compiler path directly from the paths list: the template
        // may need to add e.g. /bin to it (and add other paths).
        wxString compilerPath = GetExpandedVariable(doc, wxT("Compiler bin path"), true);

#ifdef __WXMSW__
        wxString separator = wxT(";");
#else
        wxString separator = wxT(":");
#endif
        compilerPath.Replace(wxT(","), separator);

        // Don't add current PATH
        autoValue = compilerPath;
    }
    else
    {
        return wbConfigDataTemplate::ExpandVariable(doc, name, inValue, outValue);
    }

    val.Replace(wxT("%AUTO%"), autoValue);

    outValue = val;

    return true;
}

/// Checks that wxWidgets is built for this configuration.
bool wbConfigDataTemplateMinGW::CheckFrameworkBuilt(pmProject* project, wbConfigDataDocument* doc, wxString& diagnostics)
{
    // TODO: check lib
    if (!IsVersion25(doc))
        return true;

    wxString includeFile = wxT("%wxWidgets location%/lib/") + GetLibDirectoryNameWithCFG(IsShared(doc), doc) + wxT("/%PORT%%UNIV%%UNICODE%%DEBUG%/wx/setup.h");
    
    wxString portFlag, univFlag, unicodeFlag, debugFlag;
    portFlag = wxT("msw");
    
    if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        debugFlag = wxT("d");
    
    if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
        unicodeFlag = wxT("u");
    
    if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
        univFlag += wxT("univ");
    
    includeFile.Replace(wxT("%PORT%"), portFlag);
    includeFile.Replace(wxT("%UNIV%"), univFlag);
    includeFile.Replace(wxT("%UNICODE%"), unicodeFlag);
    includeFile.Replace(wxT("%DEBUG%"), debugFlag);

    // TODO: must also check libraries, since setup.h can be left lying around.

    includeFile = DoVariableSubstitutions(doc, includeFile);

    // Also do environment substitutions
    includeFile = wxExpandEnvVars(includeFile);

    diagnostics.Printf(_("Could not find %s."), (const wxChar*) includeFile);

    return wxFileExists(includeFile);
}

/// Returns the lib path under %WXWIN%/lib where things are built
wxString wbConfigDataTemplateMinGW::GetLibDirectoryName(wbConfigDataDocument* doc, bool isShared)
{
    wxString cpuSuffix = GetCPUSuffix(doc);
    
    return isShared ? wxString(wxT("gcc") + cpuSuffix + wxT("_dll")) : wxString(wxT("gcc") + cpuSuffix + wxT("_lib"));
}

/// (Re)generate the makefile
bool wbConfigDataTemplateMinGW::GenerateMakefile(pmProject* project, wxList& configs, const wxString& filename)
{
    wxString makeFile = wxFileNameFromPath(filename);

    // For now, just regenerate the makefile. Later, use comment blocks.
    wxString str;
    str << wxT("################################################################################") << wbNEWLINE;
    str << wxT("# Makefile generated by DialogBlocks                                           #") << wbNEWLINE;
    str << wxT("#") << wbNEWLINE;
    str << wxT("# Available configurations:") << wbNEWLINE;
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        if (doc->IsEnabled())
        {
            wxString configName = GetConfigurationName(doc);
            
            str << wxT("# ") << configName << wxT("") << wbNEWLINE;
        }
        node = node->GetNext();
    }
    str << wxT("################################################################################") << wbNEWLINE << wbNEWLINE;

    if (configs.GetCount() == 0)
    {
        wxMessageBox(_("Sorry, no configurations available for this compiler."), _("Makefile Generation"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    bool generateSourceRules = true;

    wxString defaultConfig;
    wbConfigDataDocument* defaultDoc = GetDefaultConfiguration(configs);
    if (defaultDoc)
    {
        defaultConfig = GetConfigurationName(defaultDoc);
        if (defaultDoc->GetProperties().FindPropertyValueBool(wxT("Suppress source rules")))
            generateSourceRules = false;
    }

    str << wxT("CONFIG=") << defaultConfig << wxT("") << wbNEWLINE << wbNEWLINE;

    // Find the RC file to use
    wxString rcFilename = FindOrCreateRCFile(project);
    wxString rcFilenameSrc = MakeRelativeTo(project, rcFilename, filename);
    wxString rcRootFilename = wxFileNameFromPath(rcFilename);
    FileUtilities::StripExtension(rcRootFilename);

    bool buildPathsIdentical = true;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);
        
        str << wxT("# ") << configName << wbNEWLINE;

        if (node == configs.GetFirst())
        {
            str << wxT("ifeq ($(CONFIG),") << configName << wxT(")") << wbNEWLINE;
        }
        else if (!node->GetNext())
        {
            str << wxT("else") << wbNEWLINE;
        }
        else
        {
            str << wxT("else") << wbNEWLINE << wxT("ifeq ($(CONFIG),") << configName << wxT(")") << wbNEWLINE;
        }
        
        wxString objectPath = wbGET_PROPERTY(wxT("Objects path"));
        if (objectPath.IsEmpty())
            objectPath = wxT(".");
        wxString outputPath = wbGET_PROPERTY(wxT("Output path"));
        if (outputPath.IsEmpty())
            outputPath = wxT(".");
        wxString programRootName = wbGET_PROPERTY(wxT("Executable name")) ;
        FileUtilities::StripExtension(programRootName);

        wxString programName = programRootName + wxT(".exe");
        wxString wDir = wbGET_PROPERTY(wxT("wxWidgets location"));
        wDir.Replace(wxT("\\"), wxT("/"));
        
        str << wxT("WXWIN=") << wDir << wxT("") << wbNEWLINE;
        str << wxT("GCCFLAGS=") << wbNEWLINE;
        str << wxT("CXX=") << wbGET_PROPERTY(wxT("C++ command")) << wxT("") << wbNEWLINE;
        str << wxT("LINKER=") << wbGET_PROPERTY(wxT("Linker command")) << wxT("") << wbNEWLINE;
        str << wxT("CC=") << wbGET_PROPERTY(wxT("C command")) << wxT("") << wbNEWLINE;
        str << wxT("RESCOMP=") << wbGET_PROPERTY(wxT("Resource compiler")) << wxT("") << wbNEWLINE;
        str << wxT("OUTPUTPATH=") << outputPath << wxT("") << wbNEWLINE;
        str << wxT("OBJECTPATH=") << objectPath << wxT("") << wbNEWLINE;

        if (outputPath != objectPath)
        {
            buildPathsIdentical = false;
            str << wxT("BUILDPATHS=$(OBJECTPATH) $(OUTPUTPATH)") << wbNEWLINE;
        }
        else
            str << wxT("BUILDPATHS=$(OBJECTPATH)") << wbNEWLINE;

        wxString extraFlags = wbGET_PROPERTY(wxT("Extra compile flags"));
        if (!extraFlags.IsEmpty())
            extraFlags = wxString(wxT(" ")) + extraFlags;

        str << wxT("CPPFLAGS=") << wbGET_PROPERTY(wxT("Preprocessor flags")) << extraFlags << wbNEWLINE;
        str << wxT("WARNINGFLAGS=") << wbGET_PROPERTY(wxT("Warnings")) << wbNEWLINE;
        str << wxT("OPTFLAGS=") << wbGET_PROPERTY(wxT("Optimizations")) << wbNEWLINE;
        str << wxT("DEBUGFLAGS=") << wbGET_PROPERTY(wxT("Debug flags")) << wbNEWLINE;
        str << wxT("LINKERFLAGS=") << wbGET_PROPERTY(wxT("Linker flags")) << wbNEWLINE;
        str << wxT("LIBS=") << wbGET_PROPERTY(wxT("Libraries")) << wxT("") << wbNEWLINE;
        str << wxT("CPPINC=") << SplitString(wbGET_PROPERTY(wxT("Include path")), wxT("-I")) << wbNEWLINE;
        str << wxT("LIBPATH=") << SplitString(wbGET_PROPERTY(wxT("Library path")), wxT("-L")) << wbNEWLINE;
        str << wxT("RESPATH=") << SplitString(wbGET_PROPERTY(wxT("Resource path")), wxT("--include-dir ")) << wbNEWLINE;
        str << wxT("PROGRAM=") << programName << wbNEWLINE;
        str << wxT("RCFILEOBJ=") << rcRootFilename << wxT("_rc.o") << wbNEWLINE;
        str << wxT("RCFILESRC=") << rcFilenameSrc << wbNEWLINE;
        str << wxT("EXTRADEPENDENCIES=") << wbGET_PROPERTY(wxT("Extra dependencies")) << wbNEWLINE;
        
        node = node->GetNext();

        if (!node)
        {
            size_t noEndifs = wxMax(1, (configs.GetCount() - 1));

            size_t i;
            for (i = 0; i < noEndifs; i++)
                str << wxT("endif") << wbNEWLINE;
        }
        str << wbNEWLINE;     
    }    

    wxArrayString cppFiles;
    wxArrayString objFiles;
    wxString strObjFiles;

    /// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
    GetVisibleCPPFiles(project, cppFiles);
    size_t i;
    for (i = 0; i < cppFiles.GetCount(); i++)
    {
        wxString name = cppFiles[i];
        FileUtilities::StripExtension(name);
        name += wxT(".o");

        if (!strObjFiles.IsEmpty())
            strObjFiles += wxT(" ");
        strObjFiles += wxT("$(OBJECTPATH)/");
        strObjFiles += wxFileNameFromPath(name);
    }
    str << wxT("OBJECTS=") << strObjFiles << wxT(" $(OBJECTPATH)/$(RCFILEOBJ)");
    
    
    str << wbNEWLINE;
    str << wbNEWLINE;

    str << wxT("all:\t$(BUILDPATHS) $(OUTPUTPATH)/$(PROGRAM)") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OBJECTPATH):") << wbNEWLINE wxT("\t-if not exist $(OBJECTPATH) mkdir $(OBJECTPATH)") << wbNEWLINE << wbNEWLINE ;
    if (!buildPathsIdentical)
        str << wxT("$(OUTPUTPATH):") << wbNEWLINE << wxT("\t-if not exist $(OUTPUTPATH) mkdir $(OUTPUTPATH)") << wbNEWLINE << wbNEWLINE ;

    str << wxT("clean:") << wbNEWLINE ;
    str << wxT("\t-if exist $(OBJECTPATH)\\*.o del $(OBJECTPATH)\\*.o") << wbNEWLINE ;
    str << wxT("\t-if exist $(OBJECTPATH)\\*.res del $(OBJECTPATH)\\*.res") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\$(PROGRAM) del $(OUTPUTPATH)\\$(PROGRAM)") << wbNEWLINE << wbNEWLINE ;

    // Write help target
    str << wxT("help:") << wbNEWLINE;
    str << wxT("\t@echo \"Usage: make -f ") << makeFile << wxT(" CONFIG=[");
    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);

        str << configName ;
        node = node->GetNext();

        if (node)
            str << wxT("|");
    }
    str << wxT("] [all|clean|help]\"") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OUTPUTPATH)/$(PROGRAM):\t$(OBJECTS) $(EXTRADEPENDENCIES)") << wbNEWLINE ;
    str << wxT("\t$(LINKER) -o $@ $(OBJECTS) $(LIBPATH) $(LINKERFLAGS) $(LIBS)") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OBJECTPATH)/$(RCFILEOBJ):\t$(RCFILESRC)") << wbNEWLINE ;
    str << wxT("\t$(RESCOMP) --use-temp-file -i$< -o$@ $(RESPATH) --include-dir . --define NOPCH") << wbNEWLINE << wbNEWLINE ;

    if (generateSourceRules)
    {
        for (i = 0; i < cppFiles.GetCount(); i++)
        {
            wxString name = wxFileNameFromPath(cppFiles[i]);
            wxString cppFile = MakeRelativeTo(project, cppFiles[i], filename);
            FileUtilities::StripExtension(name);
            name += wxT(".o");

            wxString compilerVariable;

            if (AnthemionFileUtilities::GetExtension(cppFiles[i]).Lower() == wxT("c"))
                compilerVariable = wxT("$(CC)");
            else
                compilerVariable = wxT("$(CXX)");
            
            str << wxT("$(OBJECTPATH)/") << name << wxT(":\t") << FormatDependencies(project, GetFirstConfigDoc(configs), cppFiles[i], true, filename) << wbNEWLINE;
            str << wxT("\t") << compilerVariable << wxT(" -c -o $@ $(CPPFLAGS) $(GCCFLAGS) $(DEBUGFLAGS) $(OPTFLAGS) $(WARNINGFLAGS) $(CPPINC) ") << cppFile << wbNEWLINE << wbNEWLINE ;
        }
    }

    str << wxT(".PHONY:\tall clean") << wbNEWLINE;

    {
        WriteMakefile(project, filename, str);
    }

    return true;
}

/*!
 * GCC template
 */

IMPLEMENT_CLASS(wbConfigDataTemplateGCC, wbConfigDataTemplate)

wbConfigDataTemplateGCC::wbConfigDataTemplateGCC(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
                          const wxString& typeName, const wxString& defaultExtension):
    wbConfigDataTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension)
{
    SetDescription(_("Compiles using GCC, assuming the use of configure on all platforms. \
<P>If <b>Use installed wxWidgets</b> is <b>No</b> (the default), the template uses a source distribution of wxWidgets, \
rather than an installed version, and builds wxWidgets under the distribution root."));
}

wbConfigDataTemplateGCC::~wbConfigDataTemplateGCC()
{
}

/// Gets a suitable object directory name, with CFG value appended if present.
wxString wbConfigDataTemplateGCC::GetObjectDirName(wbConfigDataDocument* doc)
{
    wxString objName = wbConfigDataTemplate::GetObjectDirName(doc);
    wxString cfg = GetExpandedVariable(doc, wxT("CFG"));
    if (!cfg.IsEmpty())
        objName += cfg;
    return objName;
}

/// Checks the path
bool wbConfigDataTemplateGCC::CheckCompilerPath(const wxString& path, wxString& errMsg)
{
#ifdef __WXMSW__
    bool success = !path.IsEmpty() &&
           wxDirExists(path) &&
           wxDirExists(path + wxT("\\bin"));
    if (!success)
    {
        if (path.IsEmpty())
            errMsg.Printf(_("The path was empty"));
        else
            errMsg.Printf(_("Could not find %s."), (const wxChar*) path);
    }
    return success;
#else
    // Assume on Unix that the current path contains gcc
    return true;
#endif
}

/// Does further pre-build checking: can include error dialogs
bool wbConfigDataTemplateGCC::CheckBeforeBuild(pmProject* project, wbConfigDataDocument* doc, wxList& configs)
{
    if (!wbConfigDataTemplate::CheckBeforeBuild(project, doc, configs))
        return false;

#ifdef __WXMSW__
    wxString msysPath = DoVariableSubstitutions(doc, wxGetApp().GetPaths().GetPath(wxT("MSYSDIR")));
    if (msysPath.IsEmpty() || (!wxDirExists(msysPath) && !wxDirExists(msysPath + wxT("\\") + wxT("bin"))))
    {
        wxMessageBox(_("Please set the MSYSDIR variable in the Path Settings dialog\nbefore compiling with this configuration.\nMSYS can be downloaded from www.mingw.org."),
            _("MSYSDIR Path"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        ShowSettings();

        return false;
    }
    else
        return true;
#else
#ifdef __WXMAC__
    if (doc->GetProperty(wxT("Toolkit")) == wxT("wxMac") && IsVersion(doc, 2, 9, 0))
    {
        wxMessageBox(_("The wxMac target is no longer available for wxWidgets 2.9+.\nPlease use wxOSX/Carbon or wxOSX/Cocoa instead."),
            _("Toolkit Problem"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }
#endif

    // Assume on Unix that the current path contains gcc
    return true;
#endif
}


/// Recognise a compiler warning, return true if it is one
bool wbConfigDataTemplateGCC::RecogniseWarning(const wxString& line, bool& trueWarning)
{
    bool success =
           (line.Find(wxT(": warning")) != wxNOT_FOUND ||
            line.Find(wxT(": note:")) != wxNOT_FOUND ||
            line.Find(wxT(": attention")) != wxNOT_FOUND || // French
            line.Find(wxT("Warning:")) != wxNOT_FOUND ||
            line.Find(wxT(": WARNING:")) != wxNOT_FOUND ||   // configure
            (line.Find(wxT("ranlib")) != wxNOT_FOUND && line.Find(wxT("has no symbols")) != wxNOT_FOUND)
            );
    trueWarning = success;
    return success;
}

/// Recognise a compiler error, return true if it is one
bool wbConfigDataTemplateGCC::RecogniseError(const wxString& line, bool& trueError)
{
    bool success = true;

    if (line.Mid(0, 12) == wxT("*** Creating"))
    {
        success = false;
        trueError = false;
    }
    else if (line.Mid(0, 19) == wxT("*** ranlib: warning"))
    {
        success = false;
        trueError = false;
    }
    else if (line.Mid(0, 11) == wxT("*** ranlib:") && line.Find(wxT("has no symbols")) != wxNOT_FOUND)
    {
        success = false;
        trueError = false;
    }
    // If it's indented, it's a continuation of a previous warning or error
    else if (line.Mid(0, 7) == wxT("***    "))
    {
        success = false;
        trueError = false;
    }
    else if (line.Find(wxT("*** In file included from")) == 0 ||
             line.Find(wxT(": In ")) != wxNOT_FOUND ||
             line.Find(wxT("Each undeclared identifier")) != wxNOT_FOUND ||
             line.Find(wxT("function it appears in")) != wxNOT_FOUND ||
             line.Find(wxT("is a directory")) != wxNOT_FOUND ||
             line.Find(wxT("At global scope:")) != wxNOT_FOUND ||
             line.Find(wxT("instantiated from ")) != wxNOT_FOUND ||
             line.Find(wxT("warning generated")) != wxNOT_FOUND ||
             line.Find(wxT("warnings generated")) != wxNOT_FOUND
             )
    {
        success = false;
        trueError = false;
    }
    else if (line.Find(wxT("undeclared (first use this function)")) != wxNOT_FOUND)
    {
        success = true;
        trueError = success;
    }
    else
    {
        bool tmp;
        if (! ((line.Mid(0, 4) == wxT("*** ")) && !RecogniseWarning(line, tmp) &&
            line.Find(wxT(": In ")) == wxNOT_FOUND))
        {
            success = false;
            trueError = success;
        }
        else
        {
            success = true;
            trueError = success;
        }
    }

    return success;
}

/// Parse the given compiler output line
bool wbConfigDataTemplateGCC::ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column)
{
    bool tmp;
    if (!RecogniseWarning(line, tmp) && !RecogniseError(line, tmp))
        return false;

    if (line.Find(wxT(":")) == wxNOT_FOUND)
        return false;

    wxString l = line;
    if (line.Mid(0, 4) == wxT("*** "))
        l = l.Mid(4);

#ifdef __WXMSW__
    // Turn :/ into special character so we don't confuse paths and error separators
    l.Replace(wxT(":/"), wxT("@@"));
#endif

    sourceFile = l.BeforeFirst(wxT(':'));
    l = l.AfterFirst(wxT(':'));

#ifdef __WXMSW__
    sourceFile.Replace(wxT("@@"), wxT(":/"));
#endif

    wxString strLine = l.BeforeFirst(wxT(':'));
    if (strLine.Length() > 5 || !strLine.IsNumber())
        lineNo = -1;
    else
        lineNo = wxAtoi(strLine);

    // No column
    column = -1;

    return true;
}

bool wbConfigDataTemplateGCC::PopulateProperties(wbConfigDataDocument* doc, int configFlags)
{
    wxArrayString yesNo;
    yesNo.Add(wxT("No"));
    yesNo.Add(wxT("Yes"));

    /// HIGH LEVEL
    PopulatePropertiesHighLevel(doc, configFlags);

    wbProperty* prop = NULL;

    // Set things that won't change for this template, unless the user
    // alters it. Other properties should be determined on demand from
    // higher-level settings.

    {
        wbPropertyCategory category(wxT("wxWidgets"));
        
        // Whether to use wx-config
        prop = new wbProperty(
            _("Whether to use wx-config to get flags."),
            wxVariant(wxT("Yes"), wxT("Use wx-config")),
            wxT("choice"),
            wxT("HighLevel"));
        
        prop->SetChoices(yesNo);
        
        doc->GetProperties().AddProperty(prop);
        
        // Whether to use installed wxWidgets
        prop = new wbProperty(
            _("If yes, uses the wx-config in your path."),
            wxVariant(wxT("No"), wxT("Use installed wxWidgets")),
            wxT("choice"),
            wxT("HighLevel"));
        
        prop->SetChoices(yesNo);
        
        doc->GetProperties().AddProperty(prop);
        
        // Now folded into Processor type
#if 0
        // Whether to enable universal binaries (Mac only)
        prop = new wbProperty(
            _("If yes, enables universal binaries for PPC and Intel."),
            wxVariant(wxT("No"), wxT("Enable universal binaries")),
            wxT("choice"),
            wxT("HighLevel"));
        
        prop->SetChoices(yesNo);
        
        doc->GetProperties().AddProperty(prop);
#endif
    }

    /// LOW LEVEL
    PopulatePropertiesLowLevel(doc, configFlags);

    {
        wbPropertyCategory category(wxT("wxWidgets"));
        
        // What the wx-config command should be
        prop = new wbProperty(
            _("The wx-config command."),
            wxVariant(wxT("%AUTO%"), wxT("Command for wx-config")),
            wxT(""),
            wxT(""));
        
        doc->GetProperties().AddProperty(prop);
    }
        
    {
        wbPropertyCategory category(wxT("Tool configuration"));
        
        // Libiconv to use
        prop = new wbProperty(
            _("The folder to pass to --with-libiconv-prefix, e.g. /Developer/SDKs/MacOSX10.4u.sdk/usr."),
            wxVariant(wxT("%AUTO%"), wxT("Libiconv path")),
            wxT(""),
            wxT(""));
        
        doc->GetProperties().AddProperty(prop);
        
        // Toolkit to use, for Mac
        prop = new wbProperty(
            _("The optional SDK path (Mac only)."),
            wxVariant(wxT("%AUTO%"), wxT("SDK path")),
            wxT(""),
            wxT(""));
        
        doc->GetProperties().AddProperty(prop);
        
        // Minimum OS version (Mac only)
        prop = new wbProperty(
            _("The minimum OS version, e.g. 10.4 (Mac only)."),
            wxVariant(wxT("%AUTO%"), wxT("Minimum OS version")),
            wxT(""),
            wxT(""));
        
        doc->GetProperties().AddProperty(prop);
    }

    {
        wbPropertyCategory category(wxT("Project"));
        
        // Info.plist location (Mac only)
        prop = new wbProperty(
            _("The Info.plist source location (Mac only)."),
            wxVariant(wxT("%AUTO%"), wxT("Info.plist location")),
            wxT(""),
            wxT(""));
        
        doc->GetProperties().AddProperty(prop);
        
        // Info.plist location (Mac only)
        prop = new wbProperty(
            _("The icons file source location (Mac only)."),
            wxVariant(wxT("%AUTO%"), wxT("Icns location")),
            wxT(""),
            wxT(""));
        
        doc->GetProperties().AddProperty(prop);
    }

    return true;
}

/// Import global or project defaults, for example if the user generally specifies a path for
/// wx-config
bool wbConfigDataTemplateGCC::ApplyDefaultProperties(wbConfigDataDocument* doc, int WXUNUSED(configFlags))
{
    int method = pmGetProjectManager().GetConfigValueLong(_T("General/FrameworkLocationMethod")); // 0 = specified location, 1 = wx-config, 2 = none
    wxString configLocation = pmGetProjectManager().GetConfigValueString(_T("General/WxConfigLocation"));
    bool useConfigLocation = pmGetProjectManager().GetConfigValueBool(_T("General/UseWxConfigLocation"));

    if (method == 1)
    {
        doc->SetProperty(wxT("Use wx-config"), wxT("Yes"));
        doc->SetProperty(wxT("Use installed wxWidgets"), wxT("Yes"));

        if (useConfigLocation && !configLocation.IsEmpty())
        {
            doc->SetProperty(wxT("Command for wx-config"), configLocation);
        }
    }

    return true;
}

/// Dynamically expand the %AUTO% variable in the given string
bool wbConfigDataTemplateGCC::ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue)
{
    wxString val = inValue;

    // The value of %AUTO%, for each setting
    wxString autoValue ;

    if (name == wxT("Preprocessor flags"))
    {
        autoValue = wxEmptyString;
#if 0
        if (doc->GetProperty(wxT("Use exceptions")) == wxT("Yes"))
            autoValue = wxT(" ");
        else
            autoValue = wxT("-fno-exceptions ");

        autoValue += wxT("-fno-rtti -fno-pcc-struct-return -fstrict-aliasing -Wall -Wno-write-strings -D__WXMSW__ -D__GNUWIN32__ -D__WIN95__");
        if (IsShared(doc))
            autoValue += wxT(" -DWXUSINGDLL");
#endif
    }
    else if (name == wxT("Resource compiler"))
        autoValue = wxT("windres.exe");
    else if (name == wxT("C++ command"))
    {
        wxString compilerName;
        wxString minOSVer = GetExpandedVariable(doc, wxT("Minimum OS version"));
        if (minOSVer == wxT("10.4") || minOSVer == wxT("10.3"))
            compilerName = wxT("g++-4.0");
        else
        {
#ifdef __WXMSW__
            compilerName = wxT("g++.exe");
#else
            compilerName = wxT("g++");
#endif
        }
        autoValue = compilerName;
    }
    else if (name == wxT("Linker command"))
    {
        wxString compilerName;
        wxString minOSVer = GetExpandedVariable(doc, wxT("Minimum OS version"));
        if (minOSVer == wxT("10.4") || minOSVer == wxT("10.3"))
            compilerName = wxT("g++-4.0");
        else
        {
#ifdef __WXMSW__
            compilerName = wxT("g++.exe");
#else
            compilerName = wxT("g++");
#endif
        }
        autoValue = compilerName;
    }
    else if (name == wxT("C command"))
    {
        wxString compilerName;
        wxString minOSVer = GetExpandedVariable(doc, wxT("Minimum OS version"));
        if (minOSVer == wxT("10.4") || minOSVer == wxT("10.3") || minOSVer == wxT("10.3.9"))
            compilerName = wxT("gcc-4.0");
        else
        {
#ifdef __WXMSW__
            compilerName = wxT("gcc.exe");
#else
            compilerName = wxT("gcc");
#endif
        }
        autoValue = compilerName;
    }
    else if (name == wxT("Library path"))
    {
        if (doc->GetProperty(wxT("Use wx-config")) == wxT("Yes"))
        {
            // Use values from wx-config
            autoValue = wxEmptyString;
        }
        else
        {
            wxString buildPath = GetExpandedVariable(doc, wxT("wxWidgets build path"));
            autoValue = buildPath + wxT("/lib") ;
        }
    }
    else if (name == wxT("Include path"))
    {
        if (doc->GetProperty(wxT("Use wx-config")) == wxT("Yes"))
        {
            wxString configCmd = GetExpandedVariable(doc, wxT("Command for wx-config"));
            wxString inPlace;
            if (doc->GetProperty(wxT("Use installed wxWidgets")) != wxT("Yes"))
                inPlace = wxT(" --inplace");

            // autoValue = wxT("`") + configCmd + inPlace + wxT(" --cxxflags`");
            autoValue = wxT("$(shell ") + configCmd + inPlace + wxT(" --cxxflags)");
        }
        else
        {
            wxString setupIncludeDir = GetLibIncludeDir(doc);
            autoValue = wxT("$(WXWIN)/include,$(WXWIN)/contrib/include,") + setupIncludeDir;
        }
    }
    else if (name == wxT("Resource path"))
    {
#if 0
        // This would generate the wrong flags for the resource compiler
        if (doc->GetProperty(wxT("Use wx-config")) == wxT("Yes"))
        {
            wxString configCmd = GetExpandedVariable(doc, wxT("Command for wx-config"));
            autoValue = wxT("`") + configCmd + wxT(" --inplace --cxxflags`");
        }
        else
#endif
        {
            wxString setupIncludeDir = GetLibIncludeDir(doc);
            autoValue = wxT("$(WXWIN)/include,$(WXWIN)/contrib/include,") + setupIncludeDir;
        }
    }
    else if (name == wxT("Command for wx-config"))
    {
        if (doc->GetProperty(wxT("Use installed wxWidgets")) == wxT("Yes"))
            autoValue += wxT("wx-config");
        else
        {
            autoValue += GetExpandedVariable(doc, wxT("wxWidgets build path"));
            autoValue += wxT("/wx-config");
        }
    }
    else if (name == wxT("wxWidgets build path"))
    {
        autoValue = wxT("$(WXWIN)/GCCBuild");
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            autoValue += wxT("Debug");
        else
            autoValue += wxT("Release");

        wxString tk = NormalizeToolkit(doc->GetProperty(wxT("Toolkit")));
        autoValue += tk;
        
        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            autoValue += wxT("Unicode");

        if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
            autoValue += wxT("Univ");

        if (doc->GetProperty(wxT("GUI mode")) == wxT("Console"))
            autoValue += wxT("Console");     

        if (IsShared(doc))
            autoValue += wxT("DLL");

        wxString cfg = GetExpandedVariable(doc, wxT("CFG"));
        if (!cfg.IsEmpty())
        {
            autoValue += cfg;
        }

        autoValue += GetCPUSuffix(doc);
    }
    else if (name == wxT("Optimizations"))
    {
        // Not supplied by wx-config AFAIK
        if (0) // doc->GetProperty(wxT("Use wx-config")) == wxT("Yes"))
        {
            // Use values from wx-config
            autoValue = wxEmptyString;
        }
        else
        {
            if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
                autoValue = wxT("-O0");
            else
                autoValue = wxT("-O2"); // must be -O2 when using MinGW compiler
        }
    }
    else if (name == wxT("Warnings"))
    {
        // Not supplied by wx-config AFAIK
        if (0) // doc->GetProperty(wxT("Use wx-config")) == wxT("Yes"))
        {
            // Use values from wx-config
            autoValue = wxEmptyString;
        }
        else
            autoValue = wxT("-Wall -Wno-write-strings");
    }
    else if (name == wxT("Debug flags"))
    {
        // Not fully supplied by wx-config AFAIK
        if (doc->GetProperty(wxT("Use wx-config")) == wxT("Yes"))
        {
            if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))        
                autoValue = wxT("-ggdb");
            else
                autoValue = wxEmptyString;
        }
        else
        {
            if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))        
                autoValue = wxT("-D__WXDEBUG__ -ggdb");
            else
                autoValue = wxEmptyString;
        }
    }
    else if (name == wxT("Libraries"))
    {
        if (doc->GetProperty(wxT("Use wx-config")) == wxT("Yes"))
        {
            wxString glLibFlag;
            if (doc->GetProperty(wxT("Use OpenGL")) == wxT("Yes"))
                glLibFlag = wxT(" --gl_libs");

            wxString buildPath = GetExpandedVariable(doc, wxT("wxWidgets build path"));
            wxString configCmd = GetExpandedVariable(doc, wxT("Command for wx-config"));

            // This should be enough to give the appropriate libraries
            wxString extraLibs;
            // On some systems 'all' is not recognized - don't know why.
#if 0
            if (IsVersion(doc, 2,9,0))
                extraLibs << wxT("all");
            else
#endif
                extraLibs << wxT("std");

#if 0
            if (doc->GetProperty(wxT("Use wxRichTextCtrl")) == wxT("Yes"))
            {
                wxString richTextLib = GetLibraryName(wxT("richtext"), doc);
                autoValue += (wxT(" ") + richTextLib);
            }

            if (doc->GetProperty(wxT("Use wxMediaCtrl")) == wxT("Yes"))
            {
                wxString mediaLib = GetLibraryName(wxT("media"), doc);
                autoValue += (wxT(" ") + mediaLib);
            }
#endif
            if (IsVersion(doc, 2,9,0)) // Earlier versions?
            {
                if (doc->GetProperty(wxT("Use wxSTC")) == wxT("Yes"))
                {
                    wxString stcLib = GetLibraryName(wxT("stc"), doc);
                    autoValue += (wxT(" ") + stcLib);
                }
            }

            if (doc->GetProperty(wxT("Use installed wxWidgets")) == wxT("Yes"))
            {
                configCmd = configCmd + wxT(" --libs ") + extraLibs + glLibFlag;
            }
            else
            {
                configCmd = configCmd + wxT(" --inplace --exec-prefix=\"") + buildPath + wxT("\" --libs ") + extraLibs + glLibFlag;
            }

            autoValue = wxT("$(shell ") + configCmd + wxT(" --cxxflags)");

#if 0
            if (doc->GetProperty(wxT("Use wxRichTextCtrl")) == wxT("Yes"))
            {
                wxString richTextLib = GetLibraryName(wxT("richtext"), doc);
                autoValue += (wxT(" ") + richTextLib);
            }

            if (doc->GetProperty(wxT("Use wxMediaCtrl")) == wxT("Yes"))
            {
                wxString mediaLib = GetLibraryName(wxT("media"), doc);
                autoValue += (wxT(" ") + mediaLib);
            }
#endif
        }
        else
        {
            wxString modularSuffix;
            wxString monolithicSuffix;
            wxString componentSuffix;
            wxString dllSuffix;
            
            wxString tkSuffix = NormalizeToolkit(doc->GetProperty(wxT("Toolkit")), true);
            
            int versionMode = wbVERSION_FORMAT_X_DOT_Y;
            if (!IsVersion25(doc))
                versionMode = wbVERSION_FORMAT_XYZ;
            
            wxString versionSuffix = GetVersionPrefix(GetExpandedVariable(doc, wxT("wxWidgets version")), versionMode);
            wxString unicodeSuffix;
            wxString debugSuffix;
            
            if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
                unicodeSuffix = wxT("u");
            if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
                debugSuffix = wxT("d");
            if (IsShared(doc))
                dllSuffix = wxT(".dll");
            
            monolithicSuffix = tkSuffix + unicodeSuffix + debugSuffix;
            modularSuffix = unicodeSuffix + debugSuffix;
            componentSuffix = debugSuffix;
            
            wxString libs;
            wxString win32BasicLibs = wxT("-lkernel32 \
-luser32 \
-lgdi32 \
-lcomdlg32 \
-lwinspool \
-lwinmm \
-lshell32 \
-lcomctl32 \
-lole32 \
-loleaut32 \
-luuid \
-lrpcrt4 \
-ladvapi32 \
-lwsock32");

            if (IsVersion25(doc))
            {
                if (doc->GetProperty(wxT("Modularity")) == wxT("Modular"))
                {
                    // -lwx%MONOSUFFIX%_gl
                    // The order appears to be important to prevent linking errors.
                    // Put advanced libs first.

                    wxString odbcLib;
                    if (!IsVersion(doc, 2, 9, 0))
                    {
                        if (doc->GetProperty(wxT("Use ODBC")) == wxT("Yes"))
                        {
                            odbcLib = wxT("-lwx_base%MODSUFFIX%_odbc-%VERSIONSUFFIX%%DLLSUFFIX% ");
                        }
                    }
                    
                    wxString glLib;
                    if (doc->GetProperty(wxT("Use OpenGL")) == wxT("Yes"))
                    {
                        glLib = wxT("-lwx_%MONOSUFFIX%_gl-%VERSIONSUFFIX%%DLLSUFFIX% ");
                    }

                    wxArrayString advancedLibs = GetAdvancedLibs(doc);
                    wxString extraLibs;
                    size_t i;
                    for (i = 0; i < advancedLibs.GetCount(); i++)
                    {
                        extraLibs << wxT(" ") << wxT("-lwx_%MONOSUFFIX%_") << advancedLibs[i] << wxT("-%VERSIONSUFFIX%%DLLSUFFIX%");
                    }
                    //richTextLib = wxT("-lwx_%MONOSUFFIX%_richtext-%VERSIONSUFFIX%%DLLSUFFIX% ");
                    
                    libs = extraLibs + wxT(" ") +
wxT("-lwx_%MONOSUFFIX%_adv-%VERSIONSUFFIX%%DLLSUFFIX% \
-lwx_%MONOSUFFIX%_core-%VERSIONSUFFIX%%DLLSUFFIX% ") + odbcLib + glLib +
wxT("-lwx_base%MODSUFFIX%-%VERSIONSUFFIX%%DLLSUFFIX% \
-lwx_base%MODSUFFIX%_net-%VERSIONSUFFIX%%DLLSUFFIX% \
-lwx_base%MODSUFFIX%_xml-%VERSIONSUFFIX%%DLLSUFFIX% \
-lwxtiff%COMPSUFFIX%-%VERSIONSUFFIX% \
-lwxjpeg%COMPSUFFIX%-%VERSIONSUFFIX% \
-lwxpng%COMPSUFFIX%-%VERSIONSUFFIX% \
-lwxzlib%COMPSUFFIX%-%VERSIONSUFFIX% \
-lwxregex%UNICODESUFFIX%%COMPSUFFIX%-%VERSIONSUFFIX% \
-lwxexpat%COMPSUFFIX%-%VERSIONSUFFIX% ") + win32BasicLibs ;
                }
                else
                {
                    libs = wxT("\
-lwx_%MONOSUFFIX%-%VERSIONSUFFIX%%DLLSUFFIX% \
-lwxtiff%COMPSUFFIX%-%VERSIONSUFFIX% \
-lwxjpeg%COMPSUFFIX%-%VERSIONSUFFIX% \
-lwxpng%COMPSUFFIX%-%VERSIONSUFFIX% \
-lwxzlib%COMPSUFFIX%-%VERSIONSUFFIX% \
-lwxregex%UNICODESUFFIX%%COMPSUFFIX%-%VERSIONSUFFIX% \
-lwxexpat%COMPSUFFIX%-%VERSIONSUFFIX% ") + win32BasicLibs ;
                }
            }
            else
            {
                // 2.4
                monolithicSuffix = tkSuffix + versionSuffix + unicodeSuffix + debugSuffix;
                
                libs = wxT("-lwx%MONOSUFFIX% ") + win32BasicLibs;
            }
            
            AddWin32Components(doc, libs, true);
            
            libs.Replace(wxT("%MODSUFFIX%"), modularSuffix);
            libs.Replace(wxT("%MONOSUFFIX%"), monolithicSuffix);
            libs.Replace(wxT("%COMPSUFFIX%"), componentSuffix);
            libs.Replace(wxT("%VERSIONSUFFIX%"), versionSuffix);
            libs.Replace(wxT("%DLLSUFFIX%"), dllSuffix);
            libs.Replace(wxT("%UNICODESUFFIX%"), unicodeSuffix);
            autoValue = libs;
        }
    }
    else if (name == wxT("Linker flags"))
    { 
        // NB: warn user that they need to add -mthreads for threaded apps.
        // Then they will need to distribute mingwm10.dll.
        // autoValue = wxT("-mthreads -Wl,--subsystem,windows -mwindows");

        wxString toolkit = doc->GetProperty(wxT("Toolkit"));
        if (toolkit == wxT("wxMSW"))
        {
            if (doc->GetProperty(wxT("GUI mode")) == wxT("Console") || doc->GetProperty(wxT("GUI mode")) == wxT("GUI with console"))
                autoValue = wxT("-Wl,--subsystem,console -mconsole");
            else
                autoValue = wxT("-Wl,--subsystem,windows -mwindows");
        }
        else
        {
            autoValue = wxEmptyString;
            bool isMac = (!IsKindOf(CLASSINFO(wbConfigDataTemplateCygwin)) &&
                (toolkit == wxT("wxMac") ||
                toolkit == wxT("wxCocoa") ||
                toolkit == wxT("wxOSX/Carbon") ||
                toolkit == wxT("wxOSX/Cocoa")
                ));
            
            if (isMac)
            {
                wxString gccFlags;
                wxString minVersion = wbGET_PROPERTY(wxT("Minimum OS version"));
                wxString sdkPath = wbGET_PROPERTY(wxT("SDK path"));

                if (!minVersion.IsEmpty())
                    gccFlags << wxT(" -mmacosx-version-min=") << minVersion;
                
                if (!sdkPath.IsEmpty())
                    gccFlags << wxT(" -isysroot ") << sdkPath;
                
                wxString processorType = doc->GetProperty(wxT("Processor type"));
                if (processorType == wxT("Mac Universal Binary"))
                    gccFlags += wxT(" -arch ppc -arch i386");
                else if ((processorType == wxT("32-bit")) || (processorType == wxT("32-bit i386")))
                    gccFlags += wxT(" -arch i386");
                else if ((processorType == wxT("64-bit")) || (processorType == wxT("64-bit i686")))
                    gccFlags += wxT(" -arch x86_64");
                else if (processorType == wxT("32-bit PowerPC"))
                    gccFlags += wxT(" -arch ppc");

                autoValue = gccFlags;
            }
        }
    }
    else if (name == wxT("Compiler bin path"))
    {
#ifdef __WXMSW__
        if (IsKindOf(CLASSINFO(wbConfigDataTemplateCygwin)))
            autoValue = wxT("%Compiler location%/bin");
        else
            autoValue = wxT("%MSYSDIR%;%MSYSDIR%/bin;%Compiler location%/bin");
#else
        // Just use the current PATH on Unix
        autoValue = wxEmptyString;
#endif
    }
    else if (name == wxT("wxWidgets clean command"))
    {
        autoValue = wxT("rm -f -r '%wxWidgets build path%'/* '%wxWidgets build path%/.deps' '%wxWidgets build path%/.pch'");
    }
    else if (name == wxT("wxWidgets build command"))
    {
        // TODO: USE_XRC, USE_HTML, DEBUG_INFO, MSLU, 

        wxString cmd = GetExpandedValue(doc, wxT("if test ! -f %wxWidgets build path%/Makefile ; then %wxWidgets location%/configure "));
        wxString versionStr = GetExpandedVariable(doc, wxT("wxWidgets version"));
        wxString minVersion = GetExpandedVariable(doc, wxT("Minimum OS version"));
        wxString sdkPath = GetExpandedVariable(doc, wxT("SDK path"));
        wxString libiconvPath = GetExpandedVariable(doc, wxT("Libiconv path"));
        
        wxString tkProp = doc->GetProperty(wxT("Toolkit"));
        if (tkProp == wxT("wxGTK+1"))
        {
            if (wbVersionGe(versionStr, wxT("2.6.0")))
                cmd += wxT(" --with-gtk=1");
            else
                cmd += wxT(" --with-gtk --disable-gtk2");
        }
        else if (tkProp == wxT("wxGTK+2"))
        {
            if (wbVersionGe(versionStr, wxT("2.6.0")))
                cmd += wxT(" --with-gtk=2");
            else
                cmd += wxT(" --with-gtk --enable-gtk2");
        }
        else if (tkProp == wxT("wxGTK+3"))
        {
            cmd += wxT(" --with-gtk=3");
        }
        else if (tkProp == wxT("wxMotif"))
            cmd += wxT(" --with-motif");
        else if (tkProp == wxT("wxMac"))
            cmd += wxT(" --with-mac");
        else if (tkProp == wxT("wxCocoa"))
            cmd += wxT(" --with-cocoa");
        else if (tkProp == wxT("wxOSX/Carbon"))
            cmd += wxT(" --with-osx_carbon");
        else if (tkProp == wxT("wxOSX/Cocoa"))
            cmd += wxT(" --with-osx_cocoa");
        else if (tkProp == wxT("wxX11"))
            cmd += wxT(" --with-x11");
        else if (tkProp == wxT("wxMSW"))
            cmd += wxT(" --with-msw");
        else if (tkProp == wxT("wxMGL"))
            cmd += wxT(" --with-mgl");
        
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            cmd += wxT(" --enable-debug");
        else
            cmd += wxT(" --disable-debug");
        
        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            cmd += wxT(" --enable-unicode");
        else
            cmd += wxT(" --disable-unicode");
        
        if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
            cmd += wxT(" --enable-universal");
        else
            cmd += wxT(" --disable-universal");
        
        if (doc->GetProperty(wxT("Modularity")) == wxT("Modular"))
            cmd += wxT(" --disable-monolithic");
        else
            cmd += wxT(" --enable-monolithic");
        
        if (doc->GetProperty(wxT("GUI mode")) == wxT("GUI") || doc->GetProperty(wxT("GUI mode")) == wxT("GUI with console"))
            cmd += wxT(" --enable-gui");
        else
            cmd += wxT(" --disable-gui");
        
        if (IsShared(doc))
            cmd += wxT(" --enable-shared");
        else
            cmd += wxT(" --disable-shared");

        if (IsVersion25(doc))
        {
            if (doc->GetProperty(wxT("Use exceptions")) == wxT("Yes"))
                cmd += wxT(" --enable-exceptions");
            else
                cmd += wxT(" --disable-exceptions");
        }
        else
        {
            // 2.4.x
            if (doc->GetProperty(wxT("Use exceptions")) == wxT("No"))
                cmd += wxT(" --enable-no_exceptions");
        }
        
        if (!IsVersion(doc, 2, 9, 0))
        {
            if (doc->GetProperty(wxT("Use ODBC")) == wxT("Yes"))
                cmd += wxT(" --with-odbc");
            else
                cmd += wxT(" --without-odbc");
        }
        
        if (doc->GetProperty(wxT("Use OpenGL")) == wxT("Yes"))
            cmd += wxT(" --with-opengl");
        else
            cmd += wxT(" --without-opengl");

        if (doc->GetProperty(wxT("Use XRC")) == wxT("Yes"))
            cmd += wxT(" --enable-xrc");
        else
            cmd += wxT(" --disable-xrc");
        
        if (doc->GetProperty(wxT("Use wxHTML")) == wxT("Yes"))
            cmd += wxT(" --enable-html");
        else
            cmd += wxT(" --disable-html");
        
        wxString regex = doc->GetProperty(wxT("Use wxRegEx"));
        if (regex != wxT("default"))
        {
            cmd << wxT(" --with-regex=") << regex;
        }
        
        if (IsVersion(doc, 28))
        {
            if (doc->GetProperty(wxT("Use wxRichTextCtrl")) == wxT("Yes"))
                cmd += wxT(" --enable-richtext");
            else
                cmd += wxT(" --disable-richtext");
        }
        
        if (IsVersion(doc, 28))
        {
            if (doc->GetProperty(wxT("Use wxMediaCtrl")) == wxT("Yes"))
                cmd += wxT(" --enable-mediactrl");
            else
                cmd += wxT(" --disable-mediactrl");
        }
        
        if (IsVersion(doc, 28))
        {
            if (doc->GetProperty(wxT("Use wxAUI")) == wxT("Yes"))
                cmd += wxT(" --enable-aui");
            else
                cmd += wxT(" --disable-aui");
        }

        if (IsVersion(doc, 2, 9, 1))
        {
            if (doc->GetProperty(wxT("Use wxRibbonControl")) == wxT("Yes"))
                cmd += wxT(" --enable-ribbon");
            else
                cmd += wxT(" --disable-ribbon");
        }

        if (IsVersion(doc, 2, 9, 0))
        {
            if (doc->GetProperty(wxT("Use wxPropertyGrid")) == wxT("Yes"))
                cmd += wxT(" --enable-propgrid");
            else
                cmd += wxT(" --disable-propgrid");
        }

        if (IsVersion(doc, 2, 9, 0))
        {
            if (doc->GetProperty(wxT("Use wxSTC")) == wxT("Yes"))
                cmd += wxT(" --enable-stc");
            else
                cmd += wxT(" --disable-stc");
        }

        if (tkProp == wxT("wxMac") || tkProp == wxT("wxCocoa") || tkProp.Contains(wxT("wxOSX")))
        {
            wxString processorType = doc->GetProperty(wxT("Processor type"));

            if (processorType == wxT("Mac Universal Binary"))
                cmd += wxT(" --enable-universal_binary");
            else if ((processorType == wxT("32-bit")) || (processorType == wxT("32-bit i386")))
                cmd += wxT(" CFLAGS='-arch i386' CXXFLAGS='-arch i386' LDFLAGS='-arch i386' OBJCFLAGS='-arch i386' OBJCXXFLAGS='-arch i386'");
            else if ((processorType == wxT("64-bit")) || (processorType == wxT("64-bit i686")))
                cmd += wxT(" CFLAGS='-arch x86_64' CXXFLAGS='-arch x86_64' LDFLAGS='-arch x86_64' OBJCFLAGS='-arch x86_64' OBJCXXFLAGS='-arch x86_64'");
            else if (processorType == wxT("32-bit PowerPC"))
                cmd += wxT(" CFLAGS='-arch ppc' CXXFLAGS='-arch ppc' LDFLAGS='-arch ppc' OBJCFLAGS='-arch ppc' OBJCXXFLAGS='-arch ppc'");
            
            if (!sdkPath.IsEmpty())
                cmd << wxT(" --with-macosx-sdk=") << sdkPath;
            
            if (!minVersion.IsEmpty())
                cmd << wxT(" --with-macosx-version-min=") << minVersion;
        }

        if (!libiconvPath.IsEmpty())
            cmd << wxT(" --with-libiconv-prefix=") << libiconvPath;

        // The point of this is to only explicitly specify the compiler commands if
        // we actually changed them. If we changed the min OS version, then commands will be
        // non-default; otherwise, if still %AUTO%, then they will be the default, so don't
        // pass to configure (the less we specify, the less to blame on DialogBlocks!)
        bool usingMinOSVer = !(GetExpandedVariable(doc, wxT("Minimum OS version")).IsEmpty());

        if ((doc->GetProperty(wxT("C++ command")) != wxT("%AUTO%")) || usingMinOSVer)
            cmd << wxT(" CXX=") << GetExpandedVariable(doc, wxT("C++ command"));
        
        if ((doc->GetProperty(wxT("C command")) != wxT("%AUTO%")) || usingMinOSVer)
            cmd << wxT(" CC=") << GetExpandedVariable(doc, wxT("C command"));
        
        if ((doc->GetProperty(wxT("Linker command")) != wxT("%AUTO%")) || usingMinOSVer)
            cmd << wxT(" LD=") << GetExpandedVariable(doc, wxT("Linker command"));

        // No such thing in configure(?)
        // if (doc->GetProperty(wxT("Runtime linking")) == wxT("Dynamic"))

        cmd += wxT(" ; fi ; make");

        autoValue = cmd;
    }
    else if (name == wxT("SDK path") || name == wxT("Minimum OS version"))
    {
        autoValue = wxEmptyString;
    }
    else if (name == wxT("Info.plist location"))
    {
        if (GetMajorVersion(doc) > 28)
            autoValue = wxT("$(WXWIN)/src/osx/carbon/Info.plist.in");
        else
            autoValue = wxT("$(WXWIN)/src/mac/carbon/Info.plist.in");
    }
    else if (name == wxT("Icns location"))
    {
        if (GetMajorVersion(doc) > 28)
            autoValue = wxT("$(WXWIN)/src/osx/carbon/wxmac.icns");
        else
            autoValue = wxT("$(WXWIN)/src/mac/carbon/wxmac.icns");
    }
    else
    {
        return wbConfigDataTemplate::ExpandVariable(doc, name, inValue, outValue);
    }

    val.Replace(wxT("%AUTO%"), autoValue);

    outValue = val;

    return true;
}

// Returns a suggested makefile name
wxString wbConfigDataTemplateGCC::GetMakefileName(wbConfigDataDocument* WXUNUSED(doc), bool WXUNUSED(forFramework))
{
    return wxT("Makefile");
}

// Pass root of library name, e.g. richtext
wxString wbConfigDataTemplateGCC::GetLibraryName(const wxString& libName, wbConfigDataDocument* doc)
{
    wxString modularSuffix;
    wxString monolithicSuffix;
    wxString componentSuffix;
    wxString dllSuffix;
    
    wxString tkSuffix = NormalizeToolkit(doc->GetProperty(wxT("Toolkit")), true);
    if (tkSuffix == wxT("osxcarbon"))
        tkSuffix = wxT("osx_carbon");
    else if (tkSuffix == wxT("osxcocoa"))
        tkSuffix = wxT("osx_cocoa");
    
    int versionMode = wbVERSION_FORMAT_X_DOT_Y;
    if (!IsVersion25(doc))
        versionMode = wbVERSION_FORMAT_XYZ;
    
    wxString versionSuffix = GetVersionPrefix(GetExpandedVariable(doc, wxT("wxWidgets version")), versionMode);
    wxString unicodeSuffix;
    wxString debugSuffix;
    
    if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
        unicodeSuffix = wxT("u");
    if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
    {
        // debug prefix not used after 2.9.0
        if (!IsVersion(doc, 2, 9, 1))
            debugSuffix = wxT("d");
    }
    if (IsShared(doc))
        dllSuffix = wxT(".dll");
    
    monolithicSuffix = tkSuffix + unicodeSuffix + debugSuffix;
    modularSuffix = unicodeSuffix + debugSuffix;
    componentSuffix = debugSuffix;
    
    wxString fullLib = wxT("-lwx_%MONOSUFFIX%_") + libName + wxT("-%VERSIONSUFFIX%%DLLSUFFIX% ");
    fullLib.Replace(wxT("%MODSUFFIX%"), modularSuffix);
    fullLib.Replace(wxT("%MONOSUFFIX%"), monolithicSuffix);
    fullLib.Replace(wxT("%COMPSUFFIX%"), componentSuffix);
    fullLib.Replace(wxT("%VERSIONSUFFIX%"), versionSuffix);
    fullLib.Replace(wxT("%DLLSUFFIX%"), dllSuffix);
    fullLib.Replace(wxT("%UNICODESUFFIX%"), unicodeSuffix);

    return fullLib;
}

/// Returns the setup.h file under the lib dir, or the main one.
wxString wbConfigDataTemplateGCC::GetSetupFilename(wbConfigDataDocument* doc, bool underLib)
{
    wxString includeFile;
    if (!underLib)
    {
        // No meaningful global setup file when compiling with GCC, since we use configure to
        // generate the setup.h.
        return wxEmptyString;
#if 0
        wxString tk = doc->GetProperty(wxT("Toolkit"));
        includeFile = wxT("%wxWidgets location%/include/wx/");

        if (tk == wxT("wxMSW"))
            includeFile += wxT("msw");
        else
            return wxEmptyString; // no equivalent on other platforms

        includeFile += wxT("/setup.h");
        includeFile = DoVariableSubstitutions(doc, includeFile);
        return includeFile;
#endif
    }
    else
    {
        wxString libIncludeDir = GetLibIncludeDir(doc);
        libIncludeDir += wxT("/wx/setup.h");
        return libIncludeDir;
    }
}

/// Get path used under lib dir for include files,
/// e.g. msw-ansi-debug-static-2.5
wxString wbConfigDataTemplateGCC::GetLibIncludeDir(wbConfigDataDocument* doc)
{
    wxString buildPath = GetExpandedVariable(doc, wxT("wxWidgets build path"));

    wxString versionSuffix = GetVersionPrefix(GetExpandedVariable(doc, wxT("wxWidgets version")), wbVERSION_FORMAT_X_DOT_Y);
    wxString includeDir;

    if (IsVersion25(doc))
    {
        includeDir = buildPath + wxT("/lib/wx/include/%PORT%-%UNIV%%UNICODE%-%DEBUG%%STATIC%") + versionSuffix;
        
        wxString portFlag, univFlag, unicodeFlag, debugFlag, staticFlag;
        
        portFlag = NormalizeToolkit(doc->GetProperty(wxT("Toolkit")), true);
        if (portFlag == wxT("osxcarbon"))
            portFlag = wxT("osx_carbon");
        else if (portFlag == wxT("osxcocoa"))
            portFlag = wxT("osx_cocoa");
        
        // debug/release prefix not used after 2.9.0
        if (!IsVersion(doc, 2, 9, 1))
        {
            if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
                debugFlag = wxT("debug-");
            else
                debugFlag = wxT("release-");
        }
        
        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            unicodeFlag = wxT("unicode");
        else
            unicodeFlag = wxT("ansi");
        
        if (doc->GetProperty(wxT("Shared mode")) != wxT("Shared"))
            staticFlag = wxT("static-");
        
        if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
            univFlag = wxT("univ-");
        
        includeDir.Replace(wxT("%PORT%"), portFlag);
        includeDir.Replace(wxT("%UNIV%"), univFlag);
        includeDir.Replace(wxT("%UNICODE%"), unicodeFlag);
        includeDir.Replace(wxT("%DEBUG%"), debugFlag);
        includeDir.Replace(wxT("%STATIC%"), staticFlag);
    }
    else
    {
        // 2.4
        includeDir = buildPath + wxT("/lib/wx/include/%PORT%%UNIV%%UNICODE%%DEBUG%%STATIC%-") + versionSuffix;
        
        wxString portFlag, univFlag, unicodeFlag, debugFlag, staticFlag;
        
        portFlag = NormalizeToolkit(doc->GetProperty(wxT("Toolkit")), true);
        
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            debugFlag = wxT("d");
        else
            debugFlag = wxT("");
        
        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            unicodeFlag = wxT("u");
        else
            unicodeFlag = wxT("");
        
        if (IsShared(doc))
            staticFlag = wxT(""); // ?
        else
            staticFlag = wxT(""); // ?

        if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
            univFlag = wxT("univ");
        
        includeDir.Replace(wxT("%PORT%"), portFlag);
        includeDir.Replace(wxT("%UNIV%"), univFlag);
        includeDir.Replace(wxT("%DEBUG%"), debugFlag);
        includeDir.Replace(wxT("%STATIC%"), staticFlag);
        includeDir.Replace(wxT("%UNICODE%"), unicodeFlag);
    }

    return includeDir;
}

/// Checks that wxWidgets is built for this configuration.
bool wbConfigDataTemplateGCC::CheckFrameworkBuilt(pmProject* project, wbConfigDataDocument* doc, wxString& diagnostics)
{
    // Cannot easily check that wxWidgets is built correctly if using an installed version
    if (doc->GetProperty(wxT("Use installed wxWidgets")) == wxT("Yes"))
    {
        return true;
    }

    wxString buildPath = GetExpandedVariable(doc, wxT("wxWidgets build path"), true);

    wxString includeDir = GetLibIncludeDir(doc);
    wxString includeFile = includeDir + wxT("/wx/setup.h");
    
    includeFile = DoVariableSubstitutions(doc, includeFile, true);

    // Also do environment substitutions
    includeFile = wxExpandEnvVars(includeFile);

    diagnostics.Printf(_("Could not find %s."), (const wxChar*) includeFile);
    //    printf(wxT("%s\n"), (const wxChar*) includeFile);
    return wxFileExists(includeFile);
}

/// (Re)generate the makefile
bool wbConfigDataTemplateGCC::GenerateMakefile(pmProject* project, wxList& configs, const wxString& filename)
{
    bool useWxConfig = true;
    wxString makeFile = wxFileNameFromPath(filename);

    // Find the RC file to use
    wxString rcFilename = FindOrCreateRCFile(project);
    wxString rcFilenameSrc = MakeRelativeTo(project, rcFilename, filename);
    rcFilenameSrc.Replace(wxT("\\"), wxT("/"));

    wxString rcRootFilename = wxFileNameFromPath(rcFilename);
    FileUtilities::StripExtension(rcRootFilename);

    // For now, just regenerate the makefile. Later, use comment blocks.
    wxString str;
    str << wxT("################################################################################") << wbNEWLINE;
    str << wxT("# Makefile generated by DialogBlocks") << wbNEWLINE;
    str << wxT("#") << wbNEWLINE;
    str << wxT("# Available configurations:") << wbNEWLINE;
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        if (doc->IsEnabled())
        {
            wxString configName = GetConfigurationName(doc);
            
            str << wxT("# ") << configName << wxT("") << wbNEWLINE;
        }
        node = node->GetNext();
    }
    str << wxT("################################################################################") << wbNEWLINE << wbNEWLINE;

    if (configs.GetCount() == 0)
    {
        wxMessageBox(_("Sorry, no configurations available for this compiler."), _("Makefile Generation"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    bool generateSourceRules = true;

    wxString versionStr ;
    wxString defaultConfig;

    wbConfigDataDocument* defaultDoc = GetDefaultConfiguration(configs);
    if (defaultDoc)
    {
        defaultConfig = GetConfigurationName(defaultDoc);
        useWxConfig = defaultDoc->GetProperty(wxT("Use wx-config")) == wxT("Yes");
        versionStr = GetExpandedVariable(defaultDoc, wxT("wxWidgets version"), true);
        
        if (defaultDoc->GetProperties().FindPropertyValueBool(wxT("Suppress source rules")))
            generateSourceRules = false;
    }

    wxString projectDir = project->GetProjectFolder();
    projectDir.Replace(wxT("\\"), wxT("/"));

    str << wxT("CONFIG=") << defaultConfig << wbNEWLINE << wbNEWLINE;

    bool buildPathsIdentical = true;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);
        wxString configCmd = GetExpandedVariable(doc, wxT("Command for wx-config"));

        wxString plistSourceLocation = GetExpandedVariable(doc, wxT("Info.plist location"));
        wxString icnsFileLocation = GetExpandedVariable(doc, wxT("Icns location"));
        
        str << wxT("# ") << configName << wbNEWLINE;

        if (node == configs.GetFirst())
        {
            str << wxT("ifeq ($(CONFIG),") << configName << wxT(")") << wbNEWLINE;
        }
        else if (!node->GetNext())
        {
            str << wxT("else") << wbNEWLINE;
        }
        else
        {
            str << wxT("else") << wbNEWLINE << wxT("ifeq ($(CONFIG),") << configName << wxT(")") << wbNEWLINE;
        }

        wxString tk = wbGET_PROPERTY(wxT("Toolkit"));
        
        wxString objectPath = wbGET_PROPERTY(wxT("Objects path"));
        if (objectPath.IsEmpty())
            objectPath = wxT(".");
        wxString outputPath = wbGET_PROPERTY(wxT("Output path"));
        if (outputPath.IsEmpty())
            outputPath = wxT(".");
        wxString programRootName = wbGET_PROPERTY(wxT("Executable name")) ;
        FileUtilities::StripExtension(programRootName);

        wxString programName = programRootName ;
        
        if (tk == wxT("wxMSW"))
            programName += wxT(".exe");

        wxString wDir = wbGET_PROPERTY(wxT("wxWidgets location"));
        wDir.Replace(wxT("\\"), wxT("/"));
        
        wxString buildPath = GetExpandedVariable(doc, wxT("wxWidgets build path"));
        buildPath.Replace(wxT("\\"), wxT("/"));

        wxString frameworkVersion = GetExpandedVariable(doc, wxT("wxWidgets version"));

        /// Make a string such as 'macd'
        wxString portFlag = NormalizeToolkit(tk, true);
        wxString univFlag, unicodeFlag, debugFlag;
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        {
            // debug prefix not used after 2.9.0
            if (!IsVersion(doc, 2, 9, 1))
                debugFlag = wxT("d");
        }
        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            unicodeFlag = wxT("u");

        if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
            univFlag += wxT("univ");
        wxString toolchainName = wxT("%PORT%%UNIV%%UNICODE%%DEBUG%");
        toolchainName.Replace(wxT("%PORT%"), portFlag);
        toolchainName.Replace(wxT("%UNIV%"), univFlag);
        toolchainName.Replace(wxT("%UNICODE%"), unicodeFlag);
        toolchainName.Replace(wxT("%DEBUG%"), debugFlag);

        str << wxT("WXWIN=") << wDir << wbNEWLINE;
        str << wxT("TOOLCHAINNAME=") << toolchainName << wbNEWLINE;
        str << wxT("WXVERSION:=$(shell echo `") << configCmd << wxT(" --version`)") << wbNEWLINE;
        str << wxT("CXX=") << wbGET_PROPERTY(wxT("C++ command")) << wbNEWLINE;
        str << wxT("LINKER=") << wbGET_PROPERTY(wxT("Linker command")) << wbNEWLINE;
        str << wxT("CC=") << wbGET_PROPERTY(wxT("C command")) << wbNEWLINE;
        str << wxT("RESCOMP=") << wbGET_PROPERTY(wxT("Resource compiler")) << wbNEWLINE;
        str << wxT("RCFILEOBJ=") << rcRootFilename << wxT("_rc.o") << wbNEWLINE;
        str << wxT("RCFILESRC=") << rcFilenameSrc << wbNEWLINE;
        if (tk == wxT("wxMSW"))
            str << wxT("RESOURCEOBJECT=") << wxT(" $(OBJECTPATH)/$(RCFILEOBJ)") << wbNEWLINE;
        else
            str << wxT("RESOURCEOBJECT=") << wbNEWLINE;

        str << wxT("OUTPUTPATH=") << outputPath << wbNEWLINE;
        str << wxT("OBJECTPATH=") << objectPath << wbNEWLINE;
        if (outputPath != objectPath)
        {
            buildPathsIdentical = false;
            str << wxT("BUILDPATHS=$(OBJECTPATH) $(OUTPUTPATH)") << wbNEWLINE;
        }
        else
            str << wxT("BUILDPATHS=$(OBJECTPATH)") << wbNEWLINE;
        str << wxT("EXTRADEPENDENCIES=") << wbGET_PROPERTY(wxT("Extra dependencies")) << wbNEWLINE;
        str << wxT("PROGRAM=") << programName << wbNEWLINE;

        str << wxT("LIBS=") << wbGET_PROPERTY(wxT("Libraries")) << wbNEWLINE;
        str << wxT("LINKERFLAGS=") << wbGET_PROPERTY(wxT("Linker flags")) << wbNEWLINE;
        str << wxT("WARNINGFLAGS=") << wbGET_PROPERTY(wxT("Warnings")) << wbNEWLINE;
        str << wxT("OPTFLAGS=") << wbGET_PROPERTY(wxT("Optimizations")) << wbNEWLINE;
        str << wxT("DEBUGFLAGS=") << wbGET_PROPERTY(wxT("Debug flags")) << wbNEWLINE;
        str << wxT("LIBPATH=") << SplitString(wbGET_PROPERTY(wxT("Library path")), wxT("-L")) << wbNEWLINE;

        wxString gccFlags;

        wxString minVersion = wbGET_PROPERTY(wxT("Minimum OS version"));
        wxString sdkPath = wbGET_PROPERTY(wxT("SDK path"));

        bool isMac = (!IsKindOf(CLASSINFO(wbConfigDataTemplateCygwin)) &&
            (tk == wxT("wxMac") ||
             tk == wxT("wxCocoa") ||
             tk == wxT("wxOSX/Carbon") ||
             tk == wxT("wxOSX/Cocoa")
             ));

        if (isMac)
        {
            if (!minVersion.IsEmpty())
                gccFlags << wxT(" -mmacosx-version-min=") << minVersion;

            if (!sdkPath.IsEmpty())
                gccFlags << wxT(" -isysroot ") << sdkPath;

            wxString processorType = doc->GetProperty(wxT("Processor type"));
            if (processorType == wxT("Mac Universal Binary"))
                gccFlags += wxT(" -arch ppc -arch i386");
            else if ((processorType == wxT("32-bit")) || (processorType == wxT("32-bit i386")))
                gccFlags += wxT(" -arch i386");
            else if ((processorType == wxT("64-bit")) || (processorType == wxT("64-bit i686")))
                gccFlags += wxT(" -arch x86_64");
            else if (processorType == wxT("32-bit PowerPC"))
                gccFlags += wxT(" -arch ppc");
        }

        if (!useWxConfig)
        {
            str << wxT("CPPINC=") << SplitString(wbGET_PROPERTY(wxT("Include path")), wxT("-I")) << wbNEWLINE;
            str << wxT("GCCFLAGS=");
            if (!gccFlags.IsEmpty())
                str << gccFlags;
            str << wbNEWLINE;
        }
        else
        {
            // Don't treat this as a list of paths if using wx-config: just use them as-is
            str << wxT("CPPINC:=") << wbGET_PROPERTY(wxT("Include path")) << wbNEWLINE;
            str << wxT("GCCFLAGS=");
            if (!gccFlags.IsEmpty())
                str << gccFlags;
            str << wbNEWLINE;
        }
        wxString ldFlags(wxT("$(LIBS) $(LIBPATH) $(LINKERFLAGS)"));
        if (isMac)
        {
            if (!sdkPath.IsEmpty())
                ldFlags << wxT(" -Wl,-syslibroot,") << sdkPath;
            if (!minVersion.IsEmpty())
                ldFlags << wxT(" -mmacosx-version-min=") << minVersion;
        }

        str << wxT("LDFLAGS=") << ldFlags << wbNEWLINE;
        str << wxT("CPPFLAGS=$(CPPINC) $(GCCFLAGS) $(DEBUGFLAGS) $(OPTFLAGS) $(WARNINGFLAGS)");
        
        wxString extraFlags = wbGET_PROPERTY(wxT("Extra compile flags"));
        if (!extraFlags.IsEmpty())
            str << wxT(" ") << extraFlags;
        
        str << wbNEWLINE;

        wxString libDir = wbGET_PROPERTY(wxT("wxWidgets build path")) + wxT("/lib");
        libDir.Replace(wxT("\\"), wxT("/"));
        str << wxT("LIBDIRNAME=") << libDir << wbNEWLINE;

        wxString resourcePath = wbGET_PROPERTY(wxT("Resource path"));
        resourcePath.Replace(wxT("\\"), wxT("/"));

        str << wxT("RESPATH=") << SplitString(resourcePath, wxT("--include-dir ")) << wbNEWLINE;

        if (!IsKindOf(CLASSINFO(wbConfigDataTemplateCygwin)))
        {
            if (isMac)
            {
                // str << wxT("MACRESOURCECMD=`") << configCmd << wxT(" --rezflags` $(PROGRAM) -i $(WXWIN)/include -i $(WXWIN)/samples sample.r ") << wbNEWLINE;
                str << wxT("MACPACKAGEINFO=$(OUTPUTPATH)/$(PROGRAM).app/Contents/PkgInfo") << wbNEWLINE;
                str << wxT("INFOPLISTSOURCE=") << plistSourceLocation << wbNEWLINE;
                str << wxT("ICNSSOURCE=") << icnsFileLocation << wbNEWLINE;
                str << wxT("ICNSDEST=") << wxT("$(OUTPUTPATH)/$(PROGRAM).app/Contents/Resources/") << wxFileNameFromPath(icnsFileLocation) << wbNEWLINE;
            }
            else
            {
                // str << wxT("MACRESOURCECMD=") << wbNEWLINE;
                str << wxT("MACPACKAGEINFO=") << wbNEWLINE;
            }
        }

        node = node->GetNext();

        if (!node)
        {
            size_t noEndifs = wxMax(1, (configs.GetCount() - 1));

            size_t i;
            for (i = 0; i < noEndifs; i++)
                str << wxT("endif") << wbNEWLINE;
        }

        str << wbNEWLINE;
    }    

    wxArrayString cppFiles;
    wxArrayString objFiles;
    wxString strObjFiles;

    /// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
    GetVisibleCPPFiles(project, cppFiles);
    size_t i;
    for (i = 0; i < cppFiles.GetCount(); i++)
    {
        wxString name = cppFiles[i];
        FileUtilities::StripExtension(name);
        name += wxT(".o");

        if (!strObjFiles.IsEmpty())
            strObjFiles += wxT(" ");
        strObjFiles += wxT("$(OBJECTPATH)/");
        strObjFiles += wxFileNameFromPath(name);
    }
    str << wxT("OBJECTS=") << strObjFiles ;
    str << wxT(" $(RESOURCEOBJECT)");
    
    str << wbNEWLINE;
    str << wbNEWLINE;

    str << wxT("all:\t$(BUILDPATHS) ");
    
    if (!IsKindOf(CLASSINFO(wbConfigDataTemplateCygwin)))
        str << wxT("$(MACPACKAGEINFO) ");

    str << wxT("$(OUTPUTPATH)/$(PROGRAM)") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OBJECTPATH):") << wbNEWLINE << wxT("\tmkdir -p $(OBJECTPATH)") << wbNEWLINE << wbNEWLINE ;
    if (!buildPathsIdentical)
        str << wxT("$(OUTPUTPATH):") << wbNEWLINE << wxT("\tmkdir -p $(OUTPUTPATH)") << wbNEWLINE << wbNEWLINE ;

    str << wxT("clean:") << wbNEWLINE ;
    str << wxT("\trm -f $(OBJECTPATH)/*.o") << wbNEWLINE ;
    str << wxT("\trm -f $(OBJECTPATH)/*.res") << wbNEWLINE ;
    str << wxT("\trm -fr .deps .pch") << wbNEWLINE ;
    str << wxT("\trm -fr $(PROGRAM).app") << wbNEWLINE ;
    str << wxT("\trm -f $(OUTPUTPATH)/$(PROGRAM)") << wbNEWLINE << wbNEWLINE ;

    // Write help target
    str << wxT("help:") << wbNEWLINE;
    str << wxT("\t@echo \"Usage: make -f ") << makeFile << wxT(" CONFIG=[");
    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);

        str << configName ;
        node = node->GetNext();

        if (node)
            str << wxT("|");
    }
    str << wxT("] [all|clean|help]\"") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OUTPUTPATH)/$(PROGRAM):\t$(OBJECTS) $(EXTRADEPENDENCIES)") << wbNEWLINE ;
    str << wxT("\t$(LINKER) -o $@ $(OBJECTS) $(LDFLAGS)") << wbNEWLINE ;

    str << wbNEWLINE << wbNEWLINE ;

    str << wxT("# Windows only") << wbNEWLINE ;
    str << wxT("$(OBJECTPATH)/$(RCFILEOBJ):\t$(RCFILESRC)") << wbNEWLINE ;
    str << wxT("\t$(RESCOMP) --use-temp-file -i$< -o$@ $(RESPATH) --include-dir . --define NOPCH") << wbNEWLINE << wbNEWLINE ;

    if (!IsKindOf(CLASSINFO(wbConfigDataTemplateCygwin)))
    {
        str << wxT("# Mac only") << wbNEWLINE ;
        str << wxT("$(OUTPUTPATH)/$(PROGRAM).app/Contents/PkgInfo: $(OUTPUTPATH)/$(PROGRAM) $(INFOPLISTSOURCE) ");
        
        // wxWidgets resource file not made in 2.6 and above
        if (versionStr != wxT("<Any>") && wbVersionGt(wxT("2.6.0"), versionStr))
            str << wxT("$(LIBDIRNAME)/libwx_$(TOOLCHAINNAME)-$(WXVERSION).rsrc ");
        
        // The rest of the dependency
        str << wxT("$(ICNSSOURCE)") << wbNEWLINE;
        
        str << wxT("\tmkdir -p $(OUTPUTPATH)/$(PROGRAM).app/Contents") << wbNEWLINE;
        str << wxT("\tmkdir -p $(OUTPUTPATH)/$(PROGRAM).app/Contents/MacOS") << wbNEWLINE;
        str << wxT("\tmkdir -p $(OUTPUTPATH)/$(PROGRAM).app/Contents/Resources") << wbNEWLINE;
        str << wxT("\tsed -e \"s/IDENTIFIER/$(PROGRAM)/\" \\") << wbNEWLINE;
        str << wxT("\t-e \"s/EXECUTABLE/$(PROGRAM)/\" \\") << wbNEWLINE;
        str << wxT("\t-e \"s/VERSION/$(WXVERSION)/\" \\") << wbNEWLINE;
        str << wxT("\t$(INFOPLISTSOURCE) >$(OUTPUTPATH)/$(PROGRAM).app/Contents/Info.plist") << wbNEWLINE;
        str << wxT("\techo -n \"APPL????\" >$(OUTPUTPATH)/$(PROGRAM).app/Contents/PkgInfo") << wbNEWLINE;
        str << wxT("\tln -f $(OUTPUTPATH)/$(PROGRAM) $(OUTPUTPATH)/$(PROGRAM).app/Contents/MacOS/$(PROGRAM)") << wbNEWLINE;
        
        // wxWidgets resource file not made in 2.6 and above
        if (versionStr != wxT("<Any>") && wbVersionGt(wxT("2.6.0"), versionStr))
            str << wxT("\tcp -f $(LIBDIRNAME)/libwx_$(TOOLCHAINNAME)-$(WXVERSION).rsrc $(OUTPUTPATH)/$(PROGRAM).app/Contents/Resources/$(PROGRAM).rsrc") << wbNEWLINE;
        
        str << wxT("\tcp -f $(ICNSSOURCE) $(ICNSDEST)") << wbNEWLINE << wbNEWLINE ;
    }

    if (generateSourceRules)
    {
        for (i = 0; i < cppFiles.GetCount(); i++)
        {
            wxString name = wxFileNameFromPath(cppFiles[i]);
            wxString cppFile = MakeRelativeTo(project, cppFiles[i], filename);
            FileUtilities::StripExtension(name);
            name += wxT(".o");
            
            wxString dependencies = FormatDependencies(project, GetFirstConfigDoc(configs), cppFiles[i], true, filename);
            dependencies.Replace(wxT("\\"), wxT("/"));
            cppFile.Replace(wxT("\\"), wxT("/"));

            wxString compilerVariable;

            if (AnthemionFileUtilities::GetExtension(cppFiles[i]).Lower() == wxT("c"))
                compilerVariable = wxT("$(CC)");
            else
                compilerVariable = wxT("$(CXX)");
            
            str << wxT("$(OBJECTPATH)/") << name << wxT(":\t") << dependencies << wxT("") << wbNEWLINE;
            str << wxT("\t") << compilerVariable << wxT(" -c -o $@ $(CPPFLAGS) ") << cppFile << wbNEWLINE << wbNEWLINE ;
        }
    }

    str << wxT(".PHONY:\tall clean") << wbNEWLINE;

    {
        WriteMakefile(project, filename, str);
    }

    return true;
}

/// Get the command for building and/or cleaning the framework
wxString wbConfigDataTemplateGCC::GetBuildFrameworkCommand(pmProject* project, wbConfigDataDocument* doc, bool doBuild, bool doClean)
{
    wxString cleanCmd = GetExpandedVariable(doc, wxT("wxWidgets clean command"), true);

    // Because this is a dangerous command, let's make sure the build path
    // variable is set properly first, else let's not do the clean.
        
    wxString buildPath = GetExpandedVariable(doc, wxT("wxWidgets build path"), true);
    if (buildPath.IsEmpty() || buildPath == wxT("/"))
        cleanCmd = wxT("echo Nothing to clean.");

    wxString makeCommand;
    if (doBuild && !doClean)
        makeCommand = GetExpandedVariable(doc, wxT("wxWidgets build command"), true);
    else if (!doBuild && doClean)
        makeCommand = cleanCmd;
    else
    {
        makeCommand = cleanCmd + wxT("; ") + GetExpandedVariable(doc, wxT("wxWidgets build command"), true);
    }

    makeCommand = wxT("sh -c \"") + makeCommand + wxT("\"");

#ifdef __WXMSW__
    makeCommand.Replace(wxT("\\"), wxT("/"));

    // Make paths MinGW-friendly, or sed complains during expat configure.
    size_t i;
    for (i = 0; i < 26; i++)
    {
        // Not sure if this is Unicode friendly!
        wxString s1, s2, s3;
        s1.Printf(wxT("%c:/"), (wxT('a') + i));
        s2.Printf(wxT("%c:/"), (wxT('A') + i));
        if (IsKindOf(CLASSINFO(wbConfigDataTemplateCygwin)))
            s3.Printf(wxT("/cygdrive/%c/"), (wxT('a') + i));
        else
            s3.Printf(wxT("/%c/"), (wxT('a') + i));
        makeCommand.Replace(s1, s3);
        makeCommand.Replace(s2, s3);
    }
#endif

    return makeCommand;
}

/*!
 * GCC/Cygwin template
 */

IMPLEMENT_CLASS(wbConfigDataTemplateCygwin, wbConfigDataTemplateGCC)

wbConfigDataTemplateCygwin::wbConfigDataTemplateCygwin(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
                          const wxString& typeName, const wxString& defaultExtension):
    wbConfigDataTemplateGCC(docInfo, viewInfo, displayName, typeName, defaultExtension)
{
    SetDescription(_("Compiles on Windows using Cygwin, assuming the use of configure. \
<P>If <b>Use installed wxWidgets</b> is <b>No</b> (the default), the template uses a source distribution of wxWidgets, \
rather than an installed version, and builds wxWidgets under the distribution root."));
}

wbConfigDataTemplateCygwin::~wbConfigDataTemplateCygwin()
{
}

/// Does further pre-build checking: can include error dialogs
bool wbConfigDataTemplateCygwin::CheckBeforeBuild(pmProject* project, wbConfigDataDocument* doc, wxList& configs)
{
    if (!wbConfigDataTemplate::CheckBeforeBuild(project, doc, configs))
        return false;

#ifdef __WXMSW__
    wxString path = DoVariableSubstitutions(doc, wxGetApp().GetPaths().GetPath(wxT("CYGWINDIR")));
    if (path.IsEmpty() || (!wxDirExists(path) && !wxDirExists(path + wxT("\\") + wxT("bin"))))
    {
        wxMessageBox(_("Please set the CYGWINDIR variable in the Path Settings dialog\nbefore compiling with this configuration."),
            _("CYGWINDIR Path"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        ShowSettings();

        return false;
    }
    else
        return true;
#else
    // Assume on Unix that the current path contains gcc
    return true;
#endif
}


bool wbConfigDataTemplateCygwin::PopulateProperties(wbConfigDataDocument* doc, int configFlags)
{
    return wbConfigDataTemplateGCC::PopulateProperties(doc, configFlags);
}

/*!
 * BCC template
 */

IMPLEMENT_CLASS(wbConfigDataTemplateBCC, wbConfigDataTemplate)

wbConfigDataTemplateBCC::wbConfigDataTemplateBCC(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
                          const wxString& typeName, const wxString& defaultExtension):
    wbConfigDataTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension)
{
    SetDescription(_("Compiles using BC++ 5.5. \
The resource compiler currently crashes when invoked from DialogBlocks; but you can use the command line \
to compile the resources before switching back to building with DialogBlocks."));
}

wbConfigDataTemplateBCC::~wbConfigDataTemplateBCC()
{
}

/// Checks the path
bool wbConfigDataTemplateBCC::CheckCompilerPath(const wxString& path, wxString& errMsg)
{
    bool success = !path.IsEmpty() && wxDirExists(path) && wxDirExists(path + wxT("\\bin"));
    if (!success)
    {
        if (path.IsEmpty())
            errMsg.Printf(_("The path was empty"));
        else
            errMsg.Printf(_("Could not find %s."), (const wxChar*) path);
    }
    return success;
}

/// Recognise a compiler warning, return true if it is one
bool wbConfigDataTemplateBCC::RecogniseWarning(const wxString& line, bool& trueWarning)
{
    bool success = (line.Find(wxT("Warning W")) == 0);
    trueWarning = success;
    return success;
}

/// Recognise a compiler error, return true if it is one
bool wbConfigDataTemplateBCC::RecogniseError(const wxString& line, bool& trueError)
{
    bool success = (line.Find(wxT("Error E")) == 0 || line.Find(wxT("** error ")) == 0);
    trueError = success;
    return success;
}

/// Parse the given compiler output line
bool wbConfigDataTemplateBCC::ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column)
{
    bool tmp;
    if (!RecogniseWarning(line, tmp) && !RecogniseError(line, tmp))
        return false;
    
    wxStringTokenizer tokenizer(line, wxT(" :"));
    
    wxString errorOrWarning = tokenizer.GetNextToken();
    wxString errorNumber = tokenizer.GetNextToken();
    wxString fileName = tokenizer.GetNextToken();
    wxString lineNumber = tokenizer.GetNextToken();

    lineNo = wxAtoi(lineNumber);
    sourceFile = fileName;

    // No column
    column = -1;

    return true;
}

bool wbConfigDataTemplateBCC::PopulateProperties(wbConfigDataDocument* doc, int configFlags)
{
    wbConfigDataTemplate::PopulateProperties(doc, configFlags);

    return true;
}

/// Dynamically expand the %AUTO% variable in the given string
bool wbConfigDataTemplateBCC::ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue)
{
    wxString val = inValue;

    // The value of %AUTO%, for each setting
    wxString autoValue ;
    if (name == wxT("Preprocessor flags"))
    {
        autoValue = wxT("-D__WXMSW__");
        if (IsShared(doc))
            autoValue += wxT(" -DWXUSINGDLL");
        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            autoValue += wxT(" -D_UNICODE");
        else
            autoValue += wxT(" -DwxUSE_UNICODE=0");
    }
    else if (name == wxT("Resource compiler"))
        autoValue = wxT("brcc32.exe");
    else if (name == wxT("C++ command"))
        autoValue = wxT("bcc32.exe");
    else if (name == wxT("Linker command"))
        autoValue = wxT("ilink32.exe");
    else if (name == wxT("Compiler location"))
        autoValue = wxT("%BCCDIR%");
    else if (name == wxT("Compiler lib path"))
    {
        autoValue = wxT("%Compiler location%\\lib,%Compiler location%\\lib\\psdk");
    }
    else if (name == wxT("Compiler include path"))
    {
        autoValue = wxT("%Compiler location%\\include");
    }
    else if (name == wxT("Optimizations"))
    {
        // Put the runtime flags here too
        wxString runtimeFlags;
        wxString optFlags;
        if (doc->GetProperty(wxT("Runtime linking")) == wxT("Dynamic"))
            runtimeFlags = wxT("-tWR");

        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            optFlags = wxT("-Od");
        else
            optFlags = wxT("-O2");
        autoValue = optFlags + wxT(" ") + runtimeFlags + wxT(" -tWM"); // not sure what -tWM is
    }
    else if (name == wxT("Warnings"))
        autoValue = wxT(""); // TODO: how to set warnings
    else if (name == wxT("Debug flags"))
    {
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))        
            autoValue = wxT("-D__WXDEBUG__ -v");
        else
            autoValue = wxT("-v-");
    }
    else if (name == wxT("Library path"))
    {
        // E.g. bcc_lib
        wxString libName = GetLibDirectoryNameWithCFG(IsShared(doc), doc);
        if (IsVersion25(doc))
            autoValue = wxT("$(WXWIN)\\lib\\") + libName;
        else
            autoValue = wxT("$(WXWIN)\\lib") ;
    }
    else if (name == wxT("Libraries"))
    {
        wxString modularSuffix;
        wxString monolithicSuffix;
        wxString componentSuffix;

        wxString tkSuffix = NormalizeToolkit(doc->GetProperty(wxT("Toolkit")), true);
        wxString versionSuffix = GetVersionPrefix(GetExpandedVariable(doc, wxT("wxWidgets version")));
        wxString unicodeSuffix;
        wxString debugSuffix;

        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            unicodeSuffix = wxT("u");
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        {
            debugSuffix = wxT("d");
        }

        monolithicSuffix = tkSuffix + versionSuffix + unicodeSuffix + debugSuffix;
        modularSuffix = versionSuffix + unicodeSuffix + debugSuffix;
        componentSuffix = debugSuffix;
        
        wxString libs;

        // The order appears to be important to prevent linking errors.
        // Put advanced libs first.
        if (IsVersion25(doc))
        {
            if (doc->GetProperty(wxT("Modularity")) == wxT("Modular"))
            {
                wxString odbcLib;
                if (!IsVersion(doc, 2, 9, 0))
                {
                    if (doc->GetProperty(wxT("Use ODBC")) == wxT("Yes"))
                        odbcLib = wxT("wxbase%MODSUFFIX%_odbc.lib ");
                }
                
                wxString glLib;
                if (doc->GetProperty(wxT("Use OpenGL")) == wxT("Yes"))
                    glLib = wxT("wx%MONOSUFFIX%_gl.lib ");

                //richTextLib = wxT("wx%MONOSUFFIX%_richtext.lib ");
                wxArrayString advancedLibs = GetAdvancedLibs(doc);
                wxString extraLibs;
                size_t i;
                for (i = 0; i < advancedLibs.GetCount(); i++)
                {
                    extraLibs << wxT(" ") << wxT("wx%MONOSUFFIX%_") << advancedLibs[i] << wxT(".lib");
                }
                
                // The order appears to be important to prevent linking errors.
                // Put advanced libs first.
                libs = odbcLib + glLib + extraLibs + wxT(" \
wx%MONOSUFFIX%_core.lib \
wxbase%MODSUFFIX%.lib \
wxbase%MODSUFFIX%_net.lib \
wxbase%MODSUFFIX%_xml.lib \
wx%MONOSUFFIX%_adv.lib \
wxtiff%COMPSUFFIX%.lib \
wxjpeg%COMPSUFFIX%.lib \
wxpng%COMPSUFFIX%.lib \
wxzlib%COMPSUFFIX%.lib \
wxregex%UNICODESUFFIX%%COMPSUFFIX%.lib \
wxexpat%COMPSUFFIX%.lib \
ole2w32.lib oleacc.lib import32.lib");
            }
            else
            {
            libs = wxT("\
wx%MONOSUFFIX%.lib \
wxtiff%COMPSUFFIX%.lib \
wxjpeg%COMPSUFFIX%.lib \
wxpng%COMPSUFFIX%.lib \
wxzlib%COMPSUFFIX%.lib \
wxregex%UNICODESUFFIX%%COMPSUFFIX%.lib \
wxexpat%COMPSUFFIX%.lib \
ole2w32.lib oleacc.lib import32.lib");
            }
        }
        else
        {
            // 2.4.x

            libs = wxT("\
wx24%MONOSUFFIX%_bcc.lib \
tiff.lib \
jpeg.lib \
winpng.lib \
zlib.lib \
regex.lib \
ole2w32.lib oleacc.lib import32.lib");
            monolithicSuffix = debugSuffix + wxT("s"); // for static linking
        }

        if (doc->GetProperty(wxT("Runtime linking")) == wxT("Dynamic"))
            libs += wxT(" cw32mti.lib");
        else
            libs += wxT(" cw32mt.lib");

        AddWin32Components(doc, libs, false);

        libs.Replace(wxT("%MODSUFFIX%"), modularSuffix);
        libs.Replace(wxT("%MONOSUFFIX%"), monolithicSuffix);
        libs.Replace(wxT("%COMPSUFFIX%"), componentSuffix);
        libs.Replace(wxT("%UNICODESUFFIX%"), unicodeSuffix);
        autoValue = libs;
    }
    else if (name == wxT("Linker flags"))
    { 
        autoValue = wxT("-Tpe -q");
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))        
            autoValue += wxT(" -v");
    }
    else if (name == wxT("wxWidgets build path"))
    {
        if (IsVersion25(doc))
            autoValue = wxT("%wxWidgets location%/build/msw");
        else
            autoValue = wxT("%wxWidgets location%/src/msw");
    }
    else if (name == wxT("Include path") || name == wxT("Resource path"))
    {
        // E.g. gcc_lib
        if (IsVersion25(doc))
        {
            wxString libName = GetLibDirectoryNameWithCFG(IsShared(doc), doc);
            if (!libName.IsEmpty())
                libName = wxT("/") + libName;
            
            autoValue = wxT("$(WXWIN)/include,$(WXWIN)/contrib/include");
            
            if (IsVersion25(doc))
                autoValue += wxT(",$(WXWIN)/lib") + libName + wxT("/%PORT%%UNIV%%UNICODE%%DEBUG%");
            
            wxString portFlag, univFlag, unicodeFlag, debugFlag;
            portFlag = wxT("msw");
            
            if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
                debugFlag = wxT("d");
            
            if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
                unicodeFlag = wxT("u");
            
            if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
                univFlag += wxT("univ");
            
            autoValue.Replace(wxT("%PORT%"), portFlag);
            autoValue.Replace(wxT("%UNIV%"), univFlag);
            autoValue.Replace(wxT("%UNICODE%"), unicodeFlag);
            autoValue.Replace(wxT("%DEBUG%"), debugFlag);
        }
        else
        {
            // 2.4.x
            autoValue = wxT("$(WXWIN)/include,$(WXWIN)/contrib/include,$(WXWIN)/lib/msw");
        }
    }
    else if (name == wxT("wxWidgets makefile"))
    {
        if (IsVersion25(doc))
            autoValue = GetExpandedValue(doc, GetMakefileName(doc, true));
        else
            autoValue = wxT("makefile.b32");
    }
    else
    {
        return wbConfigDataTemplate::ExpandVariable(doc, name, inValue, outValue);
    }

    val.Replace(wxT("%AUTO%"), autoValue);

    outValue = val;

    return true;
}

/// Checks that wxWidgets is built for this configuration.
bool wbConfigDataTemplateBCC::CheckFrameworkBuilt(pmProject* WXUNUSED(project), wbConfigDataDocument* doc, wxString& diagnostics)
{
    wxString includeFile = wxT("%wxWidgets location%/lib/") ;
    if (IsVersion25(doc))
    {
        includeFile += GetLibDirectoryNameWithCFG(IsShared(doc), doc) + wxT("/");
        includeFile += wxT("%PORT%%UNIV%%UNICODE%%DEBUG%/wx/setup.h");
    }
    else
    {
        // 2.4.x
        includeFile += wxT("msw/wx/setup.h");
    }
    
    wxString portFlag, univFlag, unicodeFlag, debugFlag;
    portFlag = wxT("msw");
    
    if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        debugFlag = wxT("d");
    
    if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
        unicodeFlag = wxT("u");
    
    if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
        univFlag += wxT("univ");
    
    includeFile.Replace(wxT("%PORT%"), portFlag);
    includeFile.Replace(wxT("%UNIV%"), univFlag);
    includeFile.Replace(wxT("%UNICODE%"), unicodeFlag);
    includeFile.Replace(wxT("%DEBUG%"), debugFlag);
    
    // TODO: must also check libraries, since setup.h can be left lying around.
    
    includeFile = DoVariableSubstitutions(doc, includeFile);

    // Also do environment substitutions
    includeFile = wxExpandEnvVars(includeFile);

    diagnostics.Printf(_("Could not find %s."), (const wxChar*) includeFile);
    
    return wxFileExists(includeFile);
}

// Returns the lib path under %WXWIN%/lib where things are built
wxString wbConfigDataTemplateBCC::GetLibDirectoryName(wbConfigDataDocument* doc, bool isShared)
{
    wxString cpuSuffix = GetCPUSuffix(doc);

    return isShared ? wxString(wxT("bcc") + cpuSuffix + wxT("_dll")) : wxString(wxT("bcc") + cpuSuffix + wxT("_lib"));
}

/// (Re)generate the makefile
bool wbConfigDataTemplateBCC::GenerateMakefile(pmProject* project, wxList& configs, const wxString& filename)
{
    wxString makeFile = wxFileNameFromPath(filename);

    // Find the RC file to use
    wxString rcFilename = FindOrCreateRCFile(project);
    wxString rcFilenameSrc = MakeRelativeTo(project, rcFilename, filename);
    wxString rcRootFilename = wxFileNameFromPath(rcFilename);
    FileUtilities::StripExtension(rcRootFilename);

    bool generateSourceRules = true;

    // For now, just regenerate the makefile. Later, use comment blocks.
    wxString str;
    str << wxT("################################################################################") << wbNEWLINE;
    str << wxT("# Makefile generated by DialogBlocks                                           #") << wbNEWLINE;
    str << wxT("#") << wbNEWLINE;
    str << wxT("# Available configurations:") << wbNEWLINE;
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        if (doc->IsEnabled())
        {
            wxString configName = GetConfigurationName(doc);
            
            str << wxT("# ") << configName << wxT("") << wbNEWLINE;
        }

        node = node->GetNext();
    }
    str << wxT("################################################################################") << wbNEWLINE << wbNEWLINE;


    if (configs.GetCount() == 0)
    {
        wxMessageBox(_("Sorry, no configurations available for this compiler."), _("Makefile Generation"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    wxString defaultConfig;
    wbConfigDataDocument* defaultDoc = GetDefaultConfiguration(configs);
    if (defaultDoc)
    {
        defaultConfig = GetConfigurationName(defaultDoc);
        if (defaultDoc->GetProperties().FindPropertyValueBool(wxT("Suppress source rules")))
            generateSourceRules = false;
    }

    str << wxT(".autodepend") << wbNEWLINE << wbNEWLINE;

    str << wxT("!ifndef CONFIG") << wbNEWLINE << wxT("CONFIG=") << defaultConfig << wxT("") << wbNEWLINE << wxT("!endif") << wbNEWLINE << wbNEWLINE;

    wxString rootName;

    bool buildPathsIdentical = true;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);
        
        str << wxT("# ") << configName << wbNEWLINE;

        if (node == configs.GetFirst())
        {
            str << wxT("!if \"$(CONFIG)\" == \"") << configName << wxT("\"") << wbNEWLINE << wbNEWLINE;
        }
        else if (!node->GetNext())
        {
            str  << wbNEWLINE << wxT("!else") << wbNEWLINE << wbNEWLINE ;
        }
        else
        {
            str << wbNEWLINE << wxT("!elif \"$(CONFIG)\" == \"") << configName << wxT("\"") << wbNEWLINE << wbNEWLINE;
        }        
        
        wxString objectPath = wbGET_PROPERTY(wxT("Objects path"));
        if (objectPath.IsEmpty())
            objectPath = wxT(".");
        wxString outputPath = wbGET_PROPERTY(wxT("Output path"));
        if (outputPath.IsEmpty())
            outputPath = wxT(".");
        wxString programRootName = wbGET_PROPERTY(wxT("Executable name")) ;
        FileUtilities::StripExtension(programRootName);
        rootName = programRootName;

        wxString programName = programRootName + wxT(".exe");
        wxString wDir = wbGET_PROPERTY(wxT("wxWidgets location"));
        
        str << wxT("WXWIN=") << wDir << wxT("") << wbNEWLINE;
        str << wxT("CXX=") << wbGET_PROPERTY(wxT("C++ command")) << wbNEWLINE;
        str << wxT("LINKER=") << wbGET_PROPERTY(wxT("Linker command")) << wbNEWLINE;
        str << wxT("RESCOMP=") << wbGET_PROPERTY(wxT("Resource compiler")) << wbNEWLINE;
        str << wxT("OUTPUTPATH=") << outputPath << wbNEWLINE;
        str << wxT("OBJECTPATH=") << objectPath << wbNEWLINE;
        if (outputPath != objectPath)
        {
            buildPathsIdentical = false;
            str << wxT("BUILDPATHS=$(OBJECTPATH) $(OUTPUTPATH)") << wbNEWLINE;
        }
        else
            str << wxT("BUILDPATHS=$(OBJECTPATH)") << wbNEWLINE;

        wxString extraFlags = wbGET_PROPERTY(wxT("Extra compile flags"));
        if (!extraFlags.IsEmpty())
            extraFlags = wxString(wxT(" ")) + extraFlags;

        str << wxT("CPPFLAGS=") << wbGET_PROPERTY(wxT("Preprocessor flags")) << extraFlags << wbNEWLINE;
        str << wxT("WARNINGFLAGS=") << wbGET_PROPERTY(wxT("Warnings")) << wbNEWLINE;
        str << wxT("OPTFLAGS=") << wbGET_PROPERTY(wxT("Optimizations")) << wbNEWLINE;
        str << wxT("DEBUGFLAGS=") << wbGET_PROPERTY(wxT("Debug flags")) << wbNEWLINE;
        str << wxT("LINKERFLAGS=") << wbGET_PROPERTY(wxT("Linker flags")) << wbNEWLINE;
        str << wxT("LIBS=") << wbGET_PROPERTY(wxT("Libraries")) << wxT("") << wbNEWLINE;
        str << wxT("CPPINC=") << SplitString(wbGET_PROPERTY(wxT("Include path")), wxT("-I")) << wxT(" ") << SplitString(wbGET_PROPERTY(wxT("Compiler include path")), wxT("-I")) << wbNEWLINE;
        str << wxT("LIBPATH=") << SplitString(wbGET_PROPERTY(wxT("Library path")), wxT("-L")) << wxT(" ") << SplitString(wbGET_PROPERTY(wxT("Compiler lib path")), wxT("-L")) << wbNEWLINE;
        str << wxT("RESPATH=") << SplitString(wbGET_PROPERTY(wxT("Resource path")), wxT("-i")) << wbNEWLINE;
        str << wxT("PROGRAM=") << programName << wxT("") << wbNEWLINE;
        str << wxT("RCFILEOBJ=") << rcRootFilename << wxT(".res") << wbNEWLINE;
        str << wxT("RCFILESRC=") << rcFilenameSrc << wbNEWLINE;
        str << wxT("EXTRADEPENDENCIES=") << wbGET_PROPERTY(wxT("Extra dependencies")) << wbNEWLINE;
        
        node = node->GetNext();

        if (!node)
            str << wxT("!endif") << wbNEWLINE << wbNEWLINE;

    }    

    wxArrayString cppFiles;
    wxArrayString objFiles;
    wxString strObjFiles;

    /// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
    GetVisibleCPPFiles(project, cppFiles);
    size_t i;
    for (i = 0; i < cppFiles.GetCount(); i++)
    {
        wxString name = cppFiles[i];
        FileUtilities::StripExtension(name);
        name += wxT(".obj");

        if (!strObjFiles.IsEmpty())
            strObjFiles += wxT(" ");
        strObjFiles += wxT("$(OBJECTPATH)\\");
        strObjFiles += wxFileNameFromPath(name);
    }
    str << wxT("OBJECTS=") << strObjFiles ;
    
    
    str << wbNEWLINE;
    str << wbNEWLINE;

    str << wxT("all:\t$(BUILDPATHS) $(OUTPUTPATH)\\$(PROGRAM)") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OBJECTPATH):") << wbNEWLINE << wxT("\t-if not exist $(OBJECTPATH) mkdir $(OBJECTPATH)") << wbNEWLINE << wbNEWLINE ;
    if (!buildPathsIdentical)
        str << wxT("$(OUTPUTPATH):") << wbNEWLINE << wxT("\t-if not exist $(OUTPUTPATH) mkdir $(OUTPUTPATH)") << wbNEWLINE << wbNEWLINE ;

    str << wxT("clean:") << wbNEWLINE ;
    str << wxT("\t-if exist $(OBJECTPATH)\\*.obj del $(OBJECTPATH)\\*.obj") << wbNEWLINE ;
    str << wxT("\t-if exist $(OBJECTPATH)\\*.res del $(OBJECTPATH)\\*.res") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\$(PROGRAM) del $(OUTPUTPATH)\\$(PROGRAM)") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\") << rootName << wxT(".tds") << wxT(" del $(OUTPUTPATH)\\") << rootName << wxT(".tds") << wxT("") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\") << rootName << wxT(".ilc") << wxT(" del $(OUTPUTPATH)\\") << rootName << wxT(".ilc") << wxT("") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\") << rootName << wxT(".ild") << wxT(" del $(OUTPUTPATH)\\") << rootName << wxT(".ild") << wxT("") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\") << rootName << wxT(".ilf") << wxT(" del $(OUTPUTPATH)\\") << rootName << wxT(".ilf") << wxT("") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\") << rootName << wxT(".ils") << wxT(" del $(OUTPUTPATH)\\") << rootName << wxT(".ils") << wxT("") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\") << rootName << wxT(".map") << wxT(" del $(OUTPUTPATH)\\") << rootName << wxT(".map") << wxT("") << wbNEWLINE << wbNEWLINE ;

    // Write help target
    str << wxT("help:") << wbNEWLINE;
    str << wxT("\t@echo \"Usage: make -f ") << makeFile << wxT(" CONFIG=[");
    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);

        str << configName ;
        node = node->GetNext();

        if (node)
            str << wxT("|");
    }
    str << wxT("] [all|clean|help]\"") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OUTPUTPATH)\\$(PROGRAM):\t$(OBJECTS) $(EXTRADEPENDENCIES) $(OBJECTPATH)\\$(RCFILEOBJ)") << wbNEWLINE ;
    str << wxT("\t$(LINKER) $(LINKERFLAGS) $(LIBPATH) -aa @&&|") << wbNEWLINE ;
    str << wxT("\tc0w32.obj $(OBJECTS),$@,, $(LIBS),, $(OBJECTPATH)\\$(RCFILEOBJ)") << wbNEWLINE << wxT("|") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OBJECTPATH)\\$(RCFILEOBJ):\t$(RCFILESRC)") << wbNEWLINE ;

    str << wxT("\t$(RESCOMP) -32 -r -fo$@ /d WIN32 /d __WXMSW__ /d _WINDOWS $(CPPINC) $(RESPATH) $**") << wbNEWLINE << wbNEWLINE ;

    if (generateSourceRules)
    {
        for (i = 0; i < cppFiles.GetCount(); i++)
        {
            wxString name = wxFileNameFromPath(cppFiles[i]);
            wxString cppFile = MakeRelativeTo(project, cppFiles[i], filename);
            FileUtilities::StripExtension(name);
            name += wxT(".obj");
            
            str << wxT("$(OBJECTPATH)\\") << name << wxT(":\t") << FormatDependencies(project, GetFirstConfigDoc(configs), cppFiles[i], false, filename) << wxT("") << wbNEWLINE;
            str << wxT("\t$(CXX) -q -c -P -o$@ $(CPPFLAGS) $(DEBUGFLAGS) $(OPTFLAGS) $(WARNINGFLAGS) $(CPPINC) ") << cppFile << wbNEWLINE << wbNEWLINE ;
        }
    }

    {
        WriteMakefile(project, filename, str);
    }

    return true;
}

/*!
 * VC template
 */

IMPLEMENT_CLASS(wbConfigDataTemplateVC, wbConfigDataTemplate)

wbConfigDataTemplateVC::wbConfigDataTemplateVC(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
                          const wxString& typeName, const wxString& defaultExtension):
    wbConfigDataTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension)
{
    SetDescription(_("Compiles with VC++ using makefiles."));

    // Populate all possible bin directories under the main directory.
    // If any one is present, we've verified the main path is OK.

    // VC++ 6
    m_binDirs.Add(wxT("vc98\\bin"));
    m_binDirs.Add(wxT("common\\msdev98\\bin"));
    
    m_includeDirs.Add(wxT("vc98\\include"));

    m_libDirs.Add(wxT("vc98\\lib"));

    // VC++ 7
    m_binDirs.Add(wxT("vc7\\bin"));
    m_binDirs.Add(wxT("common7\\ide"));

    m_includeDirs.Add(wxT("vc7\\include"));
    m_includeDirs.Add(wxT("vc7\\PlatformSDK\\include"));

    m_libDirs.Add(wxT("vc7\\lib"));
    m_libDirs.Add(wxT("vc7\\PlatformSDK\\lib"));

    // VC++ 8
    m_binDirs.Add(wxT("vc\\bin"));
    m_binDirs.Add(wxT("vc\\vcpackages")); // contains vcbuild.exe
    m_binDirs.Add(wxT("vc\\Common7\\IDE")); // contains VCExpress.exe
    m_includeDirs.Add(wxT("vc\\include"));
    m_includeDirs.Add(wxT("vc\\PlatformSDK\\include"));
    m_libDirs.Add(wxT("vc\\lib"));
    m_libDirs.Add(wxT("vc\\PlatformSDK\\lib"));

    // Platform SDK
    m_binDirs.Add(wxT("bin"));
    m_includeDirs.Add(wxT("include"));
    m_libDirs.Add(wxT("lib"));

    // VS 2017??
    // https://answers.unrealengine.com/questions/320877/universalcrt-includelibrary-directories-missing-on.html
    // https://blogs.msdn.microsoft.com/vcblog/2016/10/07/compiler-tools-layout-in-visual-studio-15/
    // According to the above, paths subject to change as of October-ish 2016.
    // So need to revisit how all this works. May be difficult to auto-detect compiler
    // any more since they're moving away from registry values.

    // Experimental: use global defaults
    m_binDirs.Add(wxT("VC\\Tools\\MSVC\\%VC++ tools version%\\bin"));
    m_includeDirs.Add(wxT("VC\\Tools\\MSVC\\%VC++ tools version%\\include"));
    m_libDirs.Add(wxT("VC\\Tools\\MSVC\\%VC++ tools version%\\lib"));

#if 0
    m_binDirs.Add(wxT("VC\\Tools\\MSVC\\14.10.24629\\bin"));
    m_includeDirs.Add(wxT("VC\\Tools\\MSVC\\14.10.24629\\include"));
    m_libDirs.Add(wxT("VC\\Tools\\MSVC\\14.10.24629\\lib"));
#endif

#if 0
    // VS 2017
    // No, we have our working new scheme now so don't need to hard-wire these.
    m_includeDirs.Add(wxT("..\\10\\include\\10.1.10586.15\\ucrt"));
    m_libDirs.Add(wxT("..\\10\\lib\\10.1.10586.15\\ucrt"));
    m_libDirs.Add(wxT("..\\10\\lib\\10.1.10586.15\\um"));
#endif

    // Use global defaults
    m_includeDirs.Add(wxT("include\\%Full Platform SDK version%"));
    m_libDirs.Add(wxT("lib\\%Full Platform SDK version%\\um"));
    m_libDirs.Add(wxT("lib\\%Full Platform SDK version%\\ucrt"));

#if 1
    // VS 2015
    // May need to hard-wire these when using 8.1 SDK.
    // Why are not stdio.h etc. available in 8.1 SDK??
    m_includeDirs.Add(wxT("..\\10\\include\\10.0.26100.0\\ucrt")); // VS 2026/18.0
    m_includeDirs.Add(wxT("..\\10\\include\\10.0.10240.0\\ucrt"));
    m_includeDirs.Add(wxT("..\\10\\include\\10.0.10150.0\\ucrt"));
    m_includeDirs.Add(wxT("..\\10\\include\\10.0.10056.0\\ucrt"));
    m_libDirs.Add(wxT("..\\10\\lib\\10.0.26100.0\\ucrt")); // VS 2026/18.0
    m_libDirs.Add(wxT("..\\10\\lib\\10.0.10240.0\\ucrt"));
    m_libDirs.Add(wxT("..\\10\\lib\\10.0.10150.0\\ucrt"));
    m_libDirs.Add(wxT("..\\10\\lib\\10.0.10056.0\\ucrt"));
#endif

    m_libDirs.Add(wxT("lib\\winv6.3\\um"));
}

wbConfigDataTemplateVC::~wbConfigDataTemplateVC()
{
}

/// Checks the path
bool wbConfigDataTemplateVC::CheckCompilerPath(const wxString& path, wxString& errMsg)
{
    if (path.IsEmpty())
    {
        errMsg.Printf(_("The path was empty."));
        return false;
    }
    if (!wxDirExists(path))
    {
        errMsg.Printf(_("Could not find %s."), (const wxChar*) path);
        return false;
    }

    // Can't use this check any more because the Vista SDK contains MSVC in these directories
    if ((wxDirExists(path + wxFILE_SEP_PATH + wxT("bin")) && wxDirExists(path + wxFILE_SEP_PATH + wxT("include"))) &&
         !(wxDirExists(path + wxFILE_SEP_PATH + wxT("vc\\bin")) || wxDirExists(path + wxFILE_SEP_PATH + wxT("vc7\\bin"))))
    {
        errMsg = _("The compiler path must be the ROOT of the installation,\nnot a subdirectory such as VC.");
        return false;
    }

    errMsg = _("Could not find any of these paths:\n");
    size_t i;
    for (i = 0; i < m_binDirs.GetCount(); i++)
    {
        wxString p = path + wxFILE_SEP_PATH + DoVariableSubstitutions(NULL, m_binDirs[i]);
        if (wxDirExists(p))
            return true;
        errMsg += p;
        errMsg += wxT("\n");
    }

    return false;
}

// Returns the lib path under %WXWIN%/lib where things are built
wxString wbConfigDataTemplateVC::GetLibDirectoryName(wbConfigDataDocument* doc, bool isShared)
{
    wxString cpuSuffix = GetCPUSuffix(doc);

    return isShared ? wxString(wxT("vc") + cpuSuffix + wxT("_dll")) : wxString(wxT("vc") + cpuSuffix + wxT("_lib"));
}


/// Recognise a compiler warning, return true if it is one
bool wbConfigDataTemplateVC::RecogniseWarning(const wxString& line, bool& trueWarning)
{
    bool success = (line.Find(wxT(": warning ")) != wxNOT_FOUND);
    trueWarning = success;
    return success;
}

/// Returns a name for the Paths list for storing the root directory.
wxString wbConfigDataTemplateVC::GetCompilerPathVariableName(wbConfigDataDocument* doc)
{
    wxString pathName = wxT("MSVCDIR");
    if (!doc)
        return pathName;

    wxString compilerVersion = GetExpandedVariable(doc, wxT("Compiler version"));

    // If we have a more specific value, use it.
    
    wxArrayString compilerVersions;
    wxArrayString compilerLocations;
    // Get pairs e.g. "14", MSVC140DIR
    wbToolDetector::GetVCConfigVersionsAndPaths(compilerVersions, compilerLocations);
    
    size_t i;
    for (i = 0; i < compilerVersions.GetCount(); i++)
    {
        if (compilerVersion == compilerVersions[i])
        {
            wxString value = wxGetApp().GetPaths().GetPath(compilerLocations[i]);
            if (!value.IsEmpty())
            {
                pathName = compilerLocations[i];
                break;
            }
        }
    }

    return pathName;
}

/// Recognise a compiler error, return true if it is one
bool wbConfigDataTemplateVC::RecogniseError(const wxString& line, bool& trueError)
{
    bool success = (line.Find(wxT(": error ")) != wxNOT_FOUND || line.Find(wxT("fatal error")) != wxNOT_FOUND);
    trueError = success;
    return success;
}

/// Parse the given compiler output line
bool wbConfigDataTemplateVC::ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column)
{
    bool tmp;
    if (!RecogniseWarning(line, tmp) && !RecogniseError(line, tmp))
        return false;

    if (line.Find(wxT(":")) == wxNOT_FOUND)
        return false;

    wxString l = line;
    if (line.Mid(0, 4) == wxT("*** "))
        l = l.Mid(4);

    sourceFile = l.BeforeFirst(wxT('('));
    l = l.AfterFirst(wxT('('));

    wxString strLine = l.BeforeFirst(wxT(')'));
    if (strLine.Length() > 5 || !strLine.IsNumber())
        lineNo = -1;
    else
        lineNo = wxAtoi(strLine);

    // No column
    column = -1;

    return true;
}

bool wbConfigDataTemplateVC::PopulateProperties(wbConfigDataDocument* doc, int configFlags)
{
    wbConfigDataTemplate::PopulateProperties(doc, configFlags);

    {
        wbPropertyCategory category(wxT("Flags"));
        
        wbProperty* prop = new wbProperty(
            _("System libraries to be ignored."),
            wxVariant(wxT("%AUTO%"), wxT("Ignore libraries")));
        doc->GetProperties().AddProperty(prop);
    }

    return true;
}

/// Dynamically expand the %AUTO% variable in the given string
bool wbConfigDataTemplateVC::ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue)
{
    wxString compilerVersion = doc->GetProperty(wxT("Compiler version"));
    wxString globalVersion = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("VC++ version"));
    if (!globalVersion.IsEmpty())
        compilerVersion.Replace(wxT("%AUTO%"), globalVersion);
    if (compilerVersion.IsEmpty())
        compilerVersion = globalVersion;
    if (compilerVersion.IsEmpty())
        compilerVersion = wxT("10");

    wxString val = inValue;

    // The value of %AUTO%, for each setting
    wxString autoValue ;

    if (name == wxT("Preprocessor flags"))
    {
        autoValue = wxT("/DNOPCH /DWIN32 /D__WXMSW__ /D_WINDOWS");
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))        
            autoValue += wxT(" /D__WXDEBUG__ /D_DEBUG");
        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            autoValue += wxT(" /D_UNICODE");
        else
            autoValue += wxT(" /DwxUSE_UNICODE=0");
        if (IsShared(doc))
            autoValue += wxT(" /DWXUSINGDLL");
        if (compilerVersion == wxT("8") || compilerVersion == wxT("8 (Express)"))
            autoValue += wxT(" /D_CRT_SECURE_NO_DEPRECATE");
    }
    else if (name == wxT("Resource compiler"))
        autoValue = wxT("rc.exe");
    else if (name == wxT("C++ command"))
        autoValue = wxT("cl.exe");
    else if (name == wxT("Linker command"))
        autoValue = wxT("link.exe");
    else if (name == wxT("Make command"))
        autoValue = wxT("nmake /nologo");
    else if (name == wxT("Compiler location"))
    {
        // By default, get the location from the appropriate path.
        autoValue = wxGetApp().GetPaths().GetPath(wxT("MSVCDIR"));

        // If we have a more specific value, use it.

        wxArrayString compilerVersions;
        wxArrayString compilerLocations;
        // Get pairs e.g. "14", MSVC140DIR
        wbToolDetector::GetVCConfigVersionsAndPaths(compilerVersions, compilerLocations);

        size_t i;
        for (i = 0; i < compilerVersions.GetCount(); i++)
        {
            if (compilerVersion == compilerVersions[i])
            {
                wxString value = wxGetApp().GetPaths().GetPath(compilerLocations[i]);
                if (!value.IsEmpty())
                {
                    autoValue = value;
                    break;
                }
            }
        }
    }
    else if (name == wxT("Compiler bin path"))
    {
        // Discover all possible bin directories
        bool is64bit = doc->GetProperty(wxT("Processor type")).Contains(wxT("64-bit"));
        wxString platformTarget = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Full Platform SDK version"));
        wxArrayString seen;
        size_t i;
        for (i = 0; i < m_binDirs.GetCount(); i++)
        {
            wxString p = wxString(wxT("%Compiler location%")) + wxT("\\") + DoVariableSubstitutions(doc, m_binDirs[i]);
            wxString p1 = GetExpandedVariable(doc, wxT("Compiler location")) + wxT("\\") + DoVariableSubstitutions(doc, m_binDirs[i]);

            FileUtilities::RemoveTrailingSeparator(p);
            FileUtilities::RemoveTrailingSeparator(p1);

            if (wxDirExists(p1) && (seen.Index(p1) == wxNOT_FOUND))
            {
                seen.Add(p1);

                if (!autoValue.IsEmpty())
                    autoValue += wxT(";");

                // VS 2017+. Currently assume we're hosted on a 64-bit machine.
                if (is64bit && wxDirExists(p1 + wxT("\\HostX64\\x64")))
                {
                    wxString thisPath = p + wxT("\\HostX64\\x64");
                    autoValue += thisPath;
                    autoValue += wxT(";");
                }
                else if (!is64bit && wxDirExists(p1 + wxT("\\HostX64\\x86")))
                {
                    // nmake is only in \\HostX64\\x64, so add this too
                    wxString thisPath = p + wxT("\\HostX64\\x86;") + p + wxT("\\HostX64\\x64");
                    autoValue += thisPath;
                    autoValue += wxT(";");
                }

                // VS 2019
                if (is64bit && wxDirExists(p1 + wxT("\\x64")))
                {
                    wxString thisPath = p + wxT("\\x64");
                    autoValue += thisPath;
                    autoValue += wxT(";");
                }
                else if (!is64bit && wxDirExists(p1 + wxT("\\x86")))
                {
                    // nmake is only in \\HostX64\\x64, so add this too
                    wxString thisPath = p + wxT("\\x86;") + p + wxT("\\x64");
                    autoValue += thisPath;
                    autoValue += wxT(";");
                }

                // VS 2015 and below
                if (is64bit && wxDirExists(p1 + wxT("\\amd64")))
                {
                    wxString path64 = p + wxT("\\amd64");
                    autoValue += path64;
                    autoValue += wxT(";");
                }
                else if (is64bit && wxDirExists(p1 + wxT("\\x86_amd64")))
                {
                    wxString path64 = p + wxT("\\x86_amd64");
                    autoValue += path64;
                    autoValue += wxT(";");
                }

                autoValue += p;
            }
        }
        // Try PLATFORMSDK
        wxString platformSDKDir = DoVariableSubstitutions(doc, wxGetApp().GetPaths().GetPath(wxT("PLATFORMSDK")));
        if (!platformSDKDir.IsEmpty())
        {
            wxArrayString seen;
            size_t i;
            for (i = 0; i < m_binDirs.GetCount(); i++)
            {
                wxString p = wxString(wxT("%PLATFORMSDK%")) + wxT("\\") + DoVariableSubstitutions(doc, m_binDirs[i]);
                wxString p1 = platformSDKDir + wxT("\\") + DoVariableSubstitutions(doc, m_binDirs[i]);
                
                FileUtilities::RemoveTrailingSeparator(p);
                FileUtilities::RemoveTrailingSeparator(p1);
                
                if (wxDirExists(p1) && (seen.Index(p1) == wxNOT_FOUND))
                {
                    seen.Add(p1);
                    
                    if (!autoValue.IsEmpty())
                        autoValue += wxT(";");

                    if (is64bit && wxDirExists(p1 + wxT("\\x64")))
                    {
                        wxString path64 = p + wxT("\\x64");
                        autoValue += path64;
                        autoValue += wxT(";");
                    }
                    else if (!is64bit && wxDirExists(p1 + wxT("\\x86")))
                    {
                        wxString path86 = p + wxT("\\x86");
                        autoValue += path86;
                        autoValue += wxT(";");

                        // For rc.exe
                        wxString path64 = p + wxT("\\x64");
                        autoValue += path64;
                        autoValue += wxT(";");
                    }

                    // VS 2019
                    if (!platformTarget.IsEmpty())
                    {
                        if (is64bit && wxDirExists(p1 + wxT("\\") + platformTarget + wxT("\\x86")))
                        {
                            wxString thisPath = p + wxT("\\") + platformTarget + wxT("\\x86");
                            autoValue += thisPath;
                            autoValue += wxT(";");
                        }
                        else if (!is64bit && wxDirExists(p1 + wxT("\\") + platformTarget + wxT("\\x64")))
                        {
                            wxString thisPath = p + wxT("\\") + platformTarget + wxT("\\x64");
                            autoValue += thisPath;
                            autoValue += wxT(";");
                        }
                    }

                    autoValue += p;
                }
            }
        }
        // Try MSBUILDDIR
        wxString msBuildDir = DoVariableSubstitutions(doc, wxGetApp().GetPaths().GetPath(wxT("MSBUILDDIR")));
        if (!msBuildDir.IsEmpty() && wxDirExists(msBuildDir))
        {
            if (!autoValue.IsEmpty())
                autoValue += wxT(";");
            autoValue += msBuildDir;
        }
    }
    else if (name == wxT("Compiler include path"))
    {
        // Try PLATFORMSDK first (since may be overriding regular SDK)
        wxString platformSDKDir = DoVariableSubstitutions(doc, wxGetApp().GetPaths().GetPath(wxT("PLATFORMSDK")));
        if (!platformSDKDir.IsEmpty())
        {
            wxArrayString seen;
            size_t i;
            for (i = 0; i < m_includeDirs.GetCount(); i++)
            {
                wxString p = wxString(wxT("%PLATFORMSDK%")) + wxT("\\") + DoVariableSubstitutions(doc, m_includeDirs[i]);
                wxString p1 = platformSDKDir + wxT("\\") + DoVariableSubstitutions(doc, m_includeDirs[i]);

                FileUtilities::RemoveTrailingSeparator(p);
                FileUtilities::RemoveTrailingSeparator(p1);
                
                if (wxDirExists(p1) && (seen.Index(p1) == wxNOT_FOUND))
                {
                    seen.Add(p1);
                    
                    if (!autoValue.IsEmpty())
                        autoValue += wxT(",");

                    if (wxDirExists(p1 + wxT("\\um")))
                    {
                        autoValue += p;
                        autoValue += wxT("\\um");

                        autoValue += wxT(",");
                        autoValue += p;
                        autoValue += wxT("\\shared");

                        autoValue += wxT(",");
                        autoValue += p;
                        autoValue += wxT("\\ucrt");

                        autoValue += wxT(",");
                        autoValue += p;
                        autoValue += wxT("\\winrt");
                    }
                    else
                        autoValue += p;
                }
            }
        }
        // Discover all possible include directories
        wxArrayString seen;
        size_t i;
        for (i = 0; i < m_includeDirs.GetCount(); i++)
        {
            wxString p = wxString(wxT("%Compiler location%")) + wxT("\\") + DoVariableSubstitutions(doc, m_includeDirs[i]);
            wxString p1 = GetExpandedVariable(doc, wxT("Compiler location")) + wxT("\\") + DoVariableSubstitutions(doc, m_includeDirs[i]);
            FileUtilities::RemoveTrailingSeparator(p);
            FileUtilities::RemoveTrailingSeparator(p1);

            if (wxDirExists(p1) && (seen.Index(p1) == wxNOT_FOUND))
            {
                seen.Add(p1);

                if (!autoValue.IsEmpty())
                    autoValue += wxT(",");
                autoValue += p;
            }
        }        
    }
    else if (name == wxT("Compiler lib path"))
    {
        // Try PLATFORMSDK first (since may be overriding regular SDK)
        bool is64bit = doc->GetProperty(wxT("Processor type")).Contains(wxT("64-bit"));
        wxString platformSDKDir = DoVariableSubstitutions(doc, wxGetApp().GetPaths().GetPath(wxT("PLATFORMSDK")));
        if (!platformSDKDir.IsEmpty())
        {
            wxArrayString seen;
            size_t i;
            for (i = 0; i < m_libDirs.GetCount(); i++)
            {
                wxString p = wxString(wxT("%PLATFORMSDK%")) + wxT("\\") + DoVariableSubstitutions(doc, m_libDirs[i]);
                wxString p1 = platformSDKDir + wxT("\\") + DoVariableSubstitutions(doc, m_libDirs[i]);
                FileUtilities::RemoveTrailingSeparator(p);
                FileUtilities::RemoveTrailingSeparator(p1);
                
                if (wxDirExists(p1) && (seen.Index(p1) == wxNOT_FOUND))
                {
                    seen.Add(p1);

                    if (wxDirExists(p1 + wxT("\\win8")))
                    {
                        if (!autoValue.IsEmpty())
                            autoValue += wxT(",");

                        if (is64bit)
                            autoValue += (p + wxT("\\win8\\um\\x64"));
                        else
                            autoValue += (p + wxT("\\win8\\um\\x86"));
                    }
                    else
                    {
                        if (is64bit && wxDirExists(p1 + wxT("\\x64")))
                        {
                            if (!autoValue.IsEmpty())
                                autoValue += wxT(",");

                            wxString p2 = p + wxT("\\x64");
                            autoValue += p2;
                        }
                        else if (!is64bit && wxDirExists(p1 + wxT("\\x86")))
                        {
                            if (!autoValue.IsEmpty())
                                autoValue += wxT(",");

                            wxString p2 = p + wxT("\\x86");
                            autoValue += p2;
                        }
                    }

                    if (!autoValue.IsEmpty())
                        autoValue += wxT(",");
                    autoValue += p;                    
                }
            }
        }
        // Discover all possible lib directories
        wxArrayString seen;
        size_t i;
        for (i = 0; i < m_libDirs.GetCount(); i++)
        {
            wxString p = wxString(wxT("%Compiler location%")) + wxT("\\") + DoVariableSubstitutions(doc, m_libDirs[i]);
            wxString p1 = GetExpandedVariable(doc, wxT("Compiler location")) + wxT("\\") + DoVariableSubstitutions(doc, m_libDirs[i]);
            FileUtilities::RemoveTrailingSeparator(p);
            FileUtilities::RemoveTrailingSeparator(p1);

            if (wxDirExists(p1) && (seen.Index(p1) == wxNOT_FOUND))
            {
                seen.Add(p1);

                // VS 2015 and VS 2017
                if (is64bit && wxDirExists(p1 + wxT("\\amd64")))
                {
                    if (!autoValue.IsEmpty())
                        autoValue += wxT(",");
                    wxString p2 = p + wxT("\\amd64");
                    autoValue += p2;
                }
                else if (is64bit && wxDirExists(p1 + wxT("\\x64")))
                {
                    if (!autoValue.IsEmpty())
                        autoValue += wxT(",");
                    wxString p2 = p + wxT("\\x64");
                    autoValue += p2;
                }
                else if (!is64bit && wxDirExists(p1 + wxT("\\x86")))
                {
                    if (!autoValue.IsEmpty())
                        autoValue += wxT(",");
                    wxString p2 = p + wxT("\\x86");
                    autoValue += p2;
                }

                if (!autoValue.IsEmpty())
                    autoValue += wxT(",");
                autoValue += p;
            }
        }        
    }
    else if (name == wxT("Optimizations"))
    {
        // Put the runtime flags here too
        wxString runtimeFlags;
        wxString optFlags;
        wxString exceptionsFlags;
        if (doc->GetProperty(wxT("Runtime linking")) == wxT("Static"))
            runtimeFlags = wxT("/MT");
        else
            runtimeFlags = wxT("/MD");

        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        {
            runtimeFlags += wxT("d");
            optFlags = wxT("/Od");
        }
        else
        {
            optFlags = wxT("/O2");
        }

        // Let's assume that RTTI is always used
        optFlags += wxT(" /GR");

        if (IsVersion25(doc))
        {
            if (doc->GetProperty(wxT("Use exceptions")) == wxT("Yes"))
                exceptionsFlags = wxT("/EHsc"); // wxT("/GX"); // /GX is old usage
        }
        else
        {
            // Not needed, I think
            // exceptionsFlags = wxT("/GX-");
        }

        autoValue = runtimeFlags + wxT(" ") + optFlags + wxT(" ") + exceptionsFlags;
    }
    else if (name == wxT("Warnings"))
        autoValue = wxT("/W4");
    else if (name == wxT("Debug flags"))
    {
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))        
            autoValue = wxT("/Zi");
        else
            autoValue = wxEmptyString;
    }
    else if (name == wxT("Libraries"))
    {
        wxString modularSuffix;
        wxString monolithicSuffix;
        wxString componentSuffix;

        wxString tkSuffix = NormalizeToolkit(doc->GetProperty(wxT("Toolkit")), true);
        wxString versionSuffix = GetVersionPrefix(GetExpandedVariable(doc, wxT("wxWidgets version")));
        wxString unicodeSuffix;
        wxString debugSuffix;

        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            unicodeSuffix = wxT("u");
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        {
            debugSuffix = wxT("d");
        }

        monolithicSuffix = tkSuffix + versionSuffix + unicodeSuffix + debugSuffix;
        modularSuffix = versionSuffix + unicodeSuffix + debugSuffix;
        componentSuffix = debugSuffix;

        wxString win32Libs = wxT("kernel32.lib \
user32.lib \
gdi32.lib \
comdlg32.lib \
winspool.lib \
winmm.lib \
shell32.lib \
comctl32.lib \
ole32.lib \
oleaut32.lib \
uuid.lib \
rpcrt4.lib \
advapi32.lib \
wsock32.lib");

        wxString libs;

        if (IsVersion25(doc))
        {
            if (doc->GetProperty(wxT("Modularity")) == wxT("Modular"))
            {
                // The order appears to be important to prevent linking errors.
                // Put advanced libs first.

                wxString odbcLib;
                if (!IsVersion(doc, 2, 9, 0))
                {
                    if (doc->GetProperty(wxT("Use ODBC")) == wxT("Yes"))
                        odbcLib = wxT("wxbase%MODSUFFIX%_odbc.lib ");
                }
                
                wxString glLib;
                if (doc->GetProperty(wxT("Use OpenGL")) == wxT("Yes"))
                    glLib = wxT("wx%MONOSUFFIX%_gl.lib ");

                wxArrayString advancedLibs = GetAdvancedLibs(doc);
                wxString extraLibs;
                size_t i;
                for (i = 0; i < advancedLibs.GetCount(); i++)
                {
                    extraLibs << wxT(" ") << wxT("wx%MONOSUFFIX%_") << advancedLibs[i] << wxT(".lib");
                }

                
                libs = extraLibs + wxT(" \
wx%MONOSUFFIX%_core.lib \
wxbase%MODSUFFIX%.lib \
wxtiff%COMPSUFFIX%.lib \
wxjpeg%COMPSUFFIX%.lib \
wxpng%COMPSUFFIX%.lib \
wxzlib%COMPSUFFIX%.lib \
wxregex%UNICODESUFFIX%%COMPSUFFIX%.lib \
wx%MONOSUFFIX%_adv.lib \
wx%MONOSUFFIX%_html.lib \
wx%MONOSUFFIX%_xrc.lib ") + odbcLib + glLib +
wxT("wxbase%MODSUFFIX%_net.lib \
wxbase%MODSUFFIX%_xml.lib \
wxexpat%COMPSUFFIX%.lib ") + win32Libs;
            }
            else
            {
            libs = wxT("\
wx%MONOSUFFIX%.lib \
wxtiff%COMPSUFFIX%.lib \
wxjpeg%COMPSUFFIX%.lib \
wxpng%COMPSUFFIX%.lib \
wxzlib%COMPSUFFIX%.lib \
wxregex%UNICODESUFFIX%%COMPSUFFIX%.lib \
wxexpat%COMPSUFFIX%.lib ") + win32Libs;
            }
        }
        else
        {
            // 2.4.x
            libs = wxT("\
wx%MONOSUFFIX%.lib \
tiff%COMPSUFFIX%.lib \
jpeg%COMPSUFFIX%.lib \
png%COMPSUFFIX%.lib \
zlib%COMPSUFFIX%.lib \
regex%COMPSUFFIX%.lib ") + win32Libs;

            monolithicSuffix = tkSuffix + debugSuffix;
        }
        AddWin32Components(doc, libs, false);

        libs.Replace(wxT("%MODSUFFIX%"), modularSuffix);
        libs.Replace(wxT("%MONOSUFFIX%"), monolithicSuffix);
        libs.Replace(wxT("%COMPSUFFIX%"), componentSuffix);
        libs.Replace(wxT("%UNICODESUFFIX%"), unicodeSuffix);

        autoValue = libs;
    }
    else if (name == wxT("Linker flags"))
    {
        wxString mode;
        if (doc->GetProperty(wxT("GUI mode")) == wxT("Console") || doc->GetProperty(wxT("GUI mode")) == wxT("GUI with console"))
            mode = wxT("CONSOLE");
        else
            mode = wxT("WINDOWS");

        autoValue = wxT("/nologo /SUBSYSTEM:") + mode + wxT(" ");

        if (doc->GetProperty(wxT("Processor type")).Contains(wxT("64-bit")))
            autoValue << wxT("/machine:AMD64");
        else
            autoValue << wxT("/machine:i386");

        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            autoValue += wxT(" /DEBUG");
    }
    else if (name == wxT("wxWidgets build path"))
    {
        if (IsVersion25(doc))
            autoValue = wxT("%wxWidgets location%/build/msw");
        else
            autoValue = wxT("%wxWidgets location%/src/msw");
    }
    else if (name == wxT("Ignore libraries"))
    { 
        autoValue = wxEmptyString;
    }
    else if (name == wxT("Compiler version"))
    { 
        val = compilerVersion;
    }
    else
    {
        return wbConfigDataTemplate::ExpandVariable(doc, name, inValue, outValue);
    }

    val.Replace(wxT("%AUTO%"), autoValue);

    outValue = val;

    return true;
}

/// Checks that wxWidgets is built for this configuration.
bool wbConfigDataTemplateVC::CheckFrameworkBuilt(pmProject* WXUNUSED(project), wbConfigDataDocument* doc, wxString& diagnostics)
{
    wxString includeFile = wxT("%wxWidgets location%/lib/") ;
    if (IsVersion25(doc))
        includeFile += GetLibDirectoryNameWithCFG(IsShared(doc), doc) + wxT("/");
    includeFile += wxT("%PORT%%UNIV%%UNICODE%%DEBUG%/wx/setup.h");
    
    wxString portFlag, univFlag, unicodeFlag, debugFlag;
    portFlag = wxT("msw");
    
    if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        debugFlag = wxT("d");
    
    if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
        unicodeFlag = wxT("u");
    
    if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
        univFlag += wxT("univ");
    
    includeFile.Replace(wxT("%PORT%"), portFlag);
    includeFile.Replace(wxT("%UNIV%"), univFlag);
    includeFile.Replace(wxT("%UNICODE%"), unicodeFlag);
    includeFile.Replace(wxT("%DEBUG%"), debugFlag);
    
    // TODO: must also check libraries, since setup.h can be left lying around.
    
    includeFile = DoVariableSubstitutions(doc, includeFile);

    // Also do environment substitutions
    includeFile = wxExpandEnvVars(includeFile);

    diagnostics.Printf(_("Could not find %s."), (const wxChar*) includeFile);
    
    return wxFileExists(includeFile);
}

/// (Re)generate the makefile
bool wbConfigDataTemplateVC::GenerateMakefile(pmProject* project, wxList& configs, const wxString& filename)
{
    wxString makeFile = wxFileNameFromPath(filename);

    // Find the RC file to use
    wxString rcFilename = FindOrCreateRCFile(project);
    wxString rcFilenameSrc = MakeRelativeTo(project, rcFilename, filename);
    wxString rcRootFilename = wxFileNameFromPath(rcFilename);
    FileUtilities::StripExtension(rcRootFilename);

    // For now, just regenerate the makefile. Later, use comment blocks.
    wxString str;
    str << wxT("################################################################################") << wbNEWLINE;
    str << wxT("# Makefile generated by DialogBlocks                                           #") << wbNEWLINE;
    str << wxT("#") << wbNEWLINE;
    str << wxT("# Available configurations:") << wbNEWLINE;
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        if (doc->IsEnabled())
        {
            wxString configName = GetConfigurationName(doc);
            
            str << wxT("# ") << configName << wxT("") << wbNEWLINE;
        }
        node = node->GetNext();
    }
    str << wxT("################################################################################") << wbNEWLINE << wbNEWLINE;


    if (configs.GetCount() == 0)
    {
        wxMessageBox(_("Sorry, no configurations available for this compiler."), _("Makefile Generation"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    bool generateSourceRules = true;
    wxString defaultConfig;
    wbConfigDataDocument* defaultDoc = GetDefaultConfiguration(configs);
    if (defaultDoc)
    {
        defaultConfig = GetConfigurationName(defaultDoc);
        if (defaultDoc->GetProperties().FindPropertyValueBool(wxT("Suppress source rules")))
            generateSourceRules = false;
    }

    str << wxT("CONFIG=") << defaultConfig << wxT("") << wbNEWLINE << wbNEWLINE;

    wxString rootName;

    bool buildPathsIdentical = true;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);
        
        str << wxT("# ") << configName << wbNEWLINE;

        if (node == configs.GetFirst())
        {
            str << wxT("!if \"$(CONFIG)\" == \"") << configName << wxT("\"") << wbNEWLINE << wbNEWLINE;
        }
        else if (!node->GetNext())
        {
            str << wbNEWLINE<< wxT("!else") << wbNEWLINE;
        }
        else
        {
            str << wbNEWLINE<< wxT("!elseif \"$(CONFIG)\" == \"") << configName << wxT("\"") << wbNEWLINE << wbNEWLINE;
        }        
        
        wxString objectPath = wbGET_PROPERTY(wxT("Objects path"));
        if (objectPath.IsEmpty())
            objectPath = wxT(".");
        wxString outputPath = wbGET_PROPERTY(wxT("Output path"));
        if (outputPath.IsEmpty())
            outputPath = wxT(".");
        wxString programRootName = wbGET_PROPERTY(wxT("Executable name")) ;
        FileUtilities::StripExtension(programRootName);
        rootName = programRootName;

        wxString programName = programRootName + wxT(".exe");
        wxString wDir = wbGET_PROPERTY(wxT("wxWidgets location"));
        
        str << wxT("WXWIN=") << wDir << wxT("") << wbNEWLINE;
        str << wxT("CXX=") << wbGET_PROPERTY(wxT("C++ command")) << wxT("") << wbNEWLINE;
        str << wxT("LINKER=") << wbGET_PROPERTY(wxT("Linker command")) << wxT("") << wbNEWLINE;
        str << wxT("RESCOMP=") << wbGET_PROPERTY(wxT("Resource compiler")) << wxT("") << wbNEWLINE;
        str << wxT("OUTPUTPATH=") << outputPath << wbNEWLINE;
        str << wxT("OBJECTPATH=") << objectPath << wbNEWLINE;
        if (outputPath != objectPath)
        {
            buildPathsIdentical = false;
            str << wxT("BUILDPATHS=$(OBJECTPATH) $(OUTPUTPATH)") << wbNEWLINE;
        }
        else
            str << wxT("BUILDPATHS=$(OBJECTPATH)") << wbNEWLINE;

        wxString linkerFlags = wbGET_PROPERTY(wxT("Linker flags"));
        wxString ignoreLibs = wbGET_PROPERTY(wxT("Ignore libraries"));
        if (!ignoreLibs.IsEmpty())
            linkerFlags << wxT(" /NODEFAULTLIB:\"") << ignoreLibs << wxT("\"");        

        wxString extraFlags = wbGET_PROPERTY(wxT("Extra compile flags"));
        if (!extraFlags.IsEmpty())
            extraFlags = wxString(wxT(" ")) + extraFlags;

        str << wxT("CPPFLAGS=") << wbGET_PROPERTY(wxT("Preprocessor flags")) << extraFlags << wbNEWLINE;
        str << wxT("WARNINGFLAGS=") << wbGET_PROPERTY(wxT("Warnings")) << wbNEWLINE;
        str << wxT("OPTFLAGS=") << wbGET_PROPERTY(wxT("Optimizations")) << wbNEWLINE;
        str << wxT("DEBUGFLAGS=") << wbGET_PROPERTY(wxT("Debug flags")) << wbNEWLINE;
        str << wxT("LINKERFLAGS=") << linkerFlags << wbNEWLINE;
        str << wxT("LIBS=") << wbGET_PROPERTY(wxT("Libraries")) << wbNEWLINE;
        str << wxT("CPPINC=") << SplitString(wbGET_PROPERTY(wxT("Include path")), wxT("/I")) << wxT(" ") << SplitString(wbGET_PROPERTY(wxT("Compiler include path")), wxT("/I")) << wbNEWLINE;
        str << wxT("LIBPATH=") << SplitString(wbGET_PROPERTY(wxT("Library path")), wxT("/LIBPATH:")) << wxT(" ") << SplitString(wbGET_PROPERTY(wxT("Compiler lib path")), wxT("/LIBPATH:")) << wbNEWLINE;
        str << wxT("RESPATH=") << SplitString(wbGET_PROPERTY(wxT("Resource path")), wxT("/I ")) << wxT(" ") << SplitString(wbGET_PROPERTY(wxT("Compiler include path")), wxT("/I ")) << wbNEWLINE;
        str << wxT("PROGRAM=") << programName << wbNEWLINE;
        str << wxT("RCFILEOBJ=") << rcRootFilename << wxT(".res") << wbNEWLINE;
        str << wxT("RCFILESRC=") << rcFilenameSrc << wbNEWLINE;
        str << wxT("EXTRADEPENDENCIES=") << wbGET_PROPERTY(wxT("Extra dependencies")) << wbNEWLINE;

        node = node->GetNext();

        if (!node)
            str << wxT("!endif") << wbNEWLINE << wbNEWLINE;
    }    

    wxArrayString cppFiles;
    wxArrayString objFiles;
    wxString strObjFiles;

    /// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
    GetVisibleCPPFiles(project, cppFiles);
    size_t i;
    for (i = 0; i < cppFiles.GetCount(); i++)
    {
        wxString name = cppFiles[i];
        FileUtilities::StripExtension(name);
        name += wxT(".obj");

        if (!strObjFiles.IsEmpty())
            strObjFiles += wxT(" ");
        strObjFiles += wxT("$(OBJECTPATH)\\");
        strObjFiles += wxFileNameFromPath(name);
    }
    strObjFiles += wxT(" $(OBJECTPATH)\\$(RCFILEOBJ)");
    str << wxT("OBJECTS=") << strObjFiles ;    
    
    str << wbNEWLINE;
    str << wbNEWLINE;

    str << wxT("all:\t$(BUILDPATHS) $(OUTPUTPATH)\\$(PROGRAM)") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OBJECTPATH):") << wbNEWLINE << wxT("\t-if not exist $(OBJECTPATH) mkdir $(OBJECTPATH)") << wbNEWLINE << wbNEWLINE ;
    if (!buildPathsIdentical)
        str << wxT("$(OUTPUTPATH):") << wbNEWLINE << wxT("\t-if not exist $(OUTPUTPATH) mkdir $(OUTPUTPATH)") << wbNEWLINE << wbNEWLINE ;

    str << wxT("clean:") << wbNEWLINE ;
    str << wxT("\t-if exist $(OBJECTPATH)\\*.obj del $(OBJECTPATH)\\*.obj") << wbNEWLINE ;
    str << wxT("\t-if exist $(OBJECTPATH)\\*.res del $(OBJECTPATH)\\*.res") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\$(PROGRAM) del $(OUTPUTPATH)\\$(PROGRAM)") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\") << rootName << wxT(".ilk") << wxT(" del $(OUTPUTPATH)\\") << rootName << wxT(".ilk") << wxT("") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\") << rootName << wxT(".pdb") << wxT(" del $(OUTPUTPATH)\\") << rootName << wxT(".pdb") << wxT("") << wbNEWLINE << wbNEWLINE ;

    // Write help target
    str << wxT("help:") << wbNEWLINE;
    str << wxT("\t@echo \"Usage: make -f ") << makeFile << wxT(" CONFIG=[");
    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);

        str << configName ;
        node = node->GetNext();

        if (node)
            str << wxT("|");
    }
    str << wxT("] [all|clean|help]\"") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OUTPUTPATH)\\$(PROGRAM):\t$(OBJECTS) $(EXTRADEPENDENCIES)") << wbNEWLINE ;
    str << wxT("\t@echo $(LINKER) /OUT:$@ $(LIBPATH) $(LINKERFLAGS) $(OBJECTS) $(LIBS)") << wbNEWLINE ;
    str << wxT("\t$(LINKER) /OUT:$@ $(LIBPATH) $(LINKERFLAGS) @<<") << wbNEWLINE ;
    str << wxT("\t$(OBJECTS) $(LIBS)") << wbNEWLINE << wxT("<<") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OBJECTPATH)\\$(RCFILEOBJ):\t$(RCFILESRC)") << wbNEWLINE ;
    str << wxT("\t$(RESCOMP) /fo$@ $(CPPFLAGS) $(RESPATH) $**") << wbNEWLINE << wbNEWLINE ;

    if (generateSourceRules)
    {
        for (i = 0; i < cppFiles.GetCount(); i++)
        {
            wxString name = wxFileNameFromPath(cppFiles[i]);
            wxString cppFile = MakeRelativeTo(project, cppFiles[i], filename);
            FileUtilities::StripExtension(name);
            name += wxT(".obj");
            
            str << wxT("$(OBJECTPATH)\\") << name << wxT(":\t") << FormatDependencies(project, GetFirstConfigDoc(configs), cppFiles[i], false, filename) << wxT("") << wbNEWLINE;
            str << wxT("\t$(CXX) /c /nologo /TP /Fo$@ $(CPPFLAGS) $(DEBUGFLAGS) $(OPTFLAGS) $(WARNINGFLAGS) $(CPPINC) ") << cppFile << wbNEWLINE << wbNEWLINE ;
        }
    }
        
    {
        WriteMakefile(project, filename, str);
    }

    return true;
}

/*!
 * VC Project template
 */

IMPLEMENT_CLASS(wbConfigDataTemplateVCProject, wbConfigDataTemplateVC)

wbConfigDataTemplateVCProject::wbConfigDataTemplateVCProject(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
                          const wxString& typeName, const wxString& defaultExtension):
    wbConfigDataTemplateVC(docInfo, viewInfo, displayName, typeName, defaultExtension)
{
    SetDescription(_("Compiles with VC++ 6, 7, 8 or 9, using project files. However, wxWidgets is built using \
makefiles."));
}

wbConfigDataTemplateVCProject::~wbConfigDataTemplateVCProject()
{
}

/// Does further pre-build checking: can include error dialogs
bool wbConfigDataTemplateVCProject::CheckBeforeBuild(pmProject* project, wbConfigDataDocument* d, wxList& configs)
{
    if (!wbConfigDataTemplate::CheckBeforeBuild(project, d, configs))
        return false;

    // Index compiler versions by makefile name, so we compare versions only with
    // those of individual VS project files

    wxArrayString compilerVersions;
    wxArrayString makefileNames;
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = (wbConfigDataDocument*) node->GetData();

        wxString makefileName = GetExpandedVariable(doc, wxT("Project makefile"), true);
        wxString compilerVersion = GetExpandedVariable(doc, wxT("Compiler version"));

        int idx = makefileNames.Index(makefileName);
        if (idx == wxNOT_FOUND)
        {
            makefileNames.Add(makefileName);
            compilerVersions.Add(compilerVersion);
            idx = makefileNames.GetCount()-1;
        }

        wxString foundCompilerVersion = compilerVersions[idx];
        if (foundCompilerVersion != compilerVersion)
        {
            wxMessageBox(_("The compiler version in your configurations is not consistently set.\nPlease set them to the same value and regenerate the project file."),
                _("Inconsistent Configurations"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
            return false;
        }

        node = node->GetNext();
    }

    return true;
}

/// Convert option value to suitable form for VCProj file
wxString wbConfigDataTemplateVCProject::ConvertToXML(const wxString& text)
{
    wxString value(text);
    value.Replace (wxT("&"), wxT("&amp;"));
    value.Replace (wxT("\""), wxT("&quot;"));
    return value;
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbConfigDataTemplateVCProject::IntegrityCheck(wbIntegrityErrorInstanceArray& errors, const wxList& configs)
{
    wbConfigDataTemplate::IntegrityCheck(errors, configs);

    wxArrayString compilerVersions;
    wxArrayString makefileNames;

    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = (wbConfigDataDocument*) node->GetData();

        wxString makefileName = GetExpandedVariable(doc, wxT("Project makefile"), true);
        wxString compilerVersion = GetExpandedVariable(doc, wxT("Compiler version"));

        int idx = makefileNames.Index(makefileName);
        if (idx == wxNOT_FOUND)
        {
            makefileNames.Add(makefileName);
            compilerVersions.Add(compilerVersion);
            idx = makefileNames.GetCount()-1;
        }

        wxString foundCompilerVersion = compilerVersions[idx];
        if (foundCompilerVersion != compilerVersion)
        {
            wbIntegrityErrorInstance inst(wbIntegrityErrorInconsistentConfiguration, doc);

            wxString extraText;
            extraText.Printf(_("The compiler version in your configurations is not consistently set. Please set them to the same value and regenerate the project file."), /* <p>Click <a href=\"config:%ld\">here</a> to see the configuration."), */ (long) doc);
            inst.SetExtraDescription(extraText);
            
            errors.Add(inst);
            break;
        }

        node = node->GetNext();
    }
}

#endif


/// Returns a suggested makefile name
wxString wbConfigDataTemplateVCProject::GetMakefileName(wbConfigDataDocument* doc, bool forFramework)
{
    if (forFramework)
        return wxT("makefile.vc");

    wxString compilerVersion(wxT("6"));

    if (doc)
    {
        wxString str = GetExpandedVariable(doc, wxT("Compiler version"));
        if (!str.IsEmpty())
            compilerVersion = str;
    }

    int iVersion = wxAtoi(compilerVersion);

    if (iVersion == 6)
        return wxT("%PROJECT%.dsp");
    else if (iVersion < 10)
        return wxT("%PROJECT%.vcproj");
    else if (iVersion >= 10)
        return wxT("%PROJECT%.vcxproj");
    else
        return wxT("%PROJECT%.vcproj");
}

// Sets any extra environment variables, returning the old values to reset later.
bool wbConfigDataTemplateVCProject::SetExtraEnvironmentVariables(wxList& configs, wxArrayString& oldNames, wxArrayString& oldValues)
{
    wxString visualStudioVersion;
    wxGetEnv(wxT("VisualStudioVersion"), & visualStudioVersion);
    oldNames.Add(wxT("VisualStudioVersion"));
    oldValues.Add(visualStudioVersion);

    wxString compilerVersion = GetCompilerVersion(configs);
    if (compilerVersion.Find(wxT(".")) == wxNOT_FOUND)
        compilerVersion += wxT(".0");
    wxSetEnv(wxT("VisualStudioVersion"), compilerVersion);

    return true;
}

bool wbConfigDataTemplateVCProject::PopulateProperties(wbConfigDataDocument* doc, int configFlags)
{
    wbProperty* prop = NULL;

    /// HIGH LEVEL
    PopulatePropertiesHighLevel(doc, configFlags);

    /// LOW LEVEL

    {
        wbPropertyCategory category(wxT("Tool configuration"));
        
        prop = new wbProperty(
            _("The VC++ compiler version. %AUTO% uses the version specified in global defaults."),
            wxVariant(wxT("%AUTO%"), wxT("Compiler version")),
            wxT("editablechoice"),
            wxT(""));
        
        wxArrayString versionChoices, dummy;
        
        versionChoices.Add(wxT("%AUTO%"));
        wbToolDetector::GetVCConfigVersionsAndPaths(versionChoices, dummy);

        prop->SetChoices(versionChoices);
        
        doc->GetProperties().AddProperty(prop);

        // Now we use %AUTO% for new configurations and get the value from the global default properties.
    }

    PopulatePropertiesLowLevel(doc, configFlags);

    {
        wbPropertyCategory category(wxT("Project"));
        
        prop = new wbProperty(
            _("The program used for invoking project builds."),
            wxVariant(wxT("%AUTO%"), wxT("Project make command")));
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("The full command used to build the project."),
            wxVariant(wxT("%AUTO%"), wxT("Project build command")));
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("The full command used to rebuild the project."),
            wxVariant(wxT("%AUTO%"), wxT("Project rebuild command")));
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("The full command used to clean the project."),
            wxVariant(wxT("%AUTO%"), wxT("Project clean command")));
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("The full command used to invoke the debugger."),
            wxVariant(wxT("%AUTO%"), wxT("Project debug command")));
        doc->GetProperties().AddProperty(prop);
    }


    {
        wbPropertyCategory category(wxT("Tool configuration"));
        

        prop = new wbProperty(
            _("The pre-build command."),
            wxVariant(wxT("%AUTO%"), wxT("Pre-build command")));
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("The post-build command."),
            wxVariant(wxT("%AUTO%"), wxT("Post-build command")));
        doc->GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("The pre-link command."),
            wxVariant(wxT("%AUTO%"), wxT("Pre-link command")));
        doc->GetProperties().AddProperty(prop);
    }
        
    {
        wbPropertyCategory category(wxT("Project"));
        
        prop = new wbProperty(
            _("System libraries to be ignored."),
            wxVariant(wxT("%AUTO%"), wxT("Ignore libraries")));
        doc->GetProperties().AddProperty(prop);
    }
    
    {
        wbPropertyCategory category(wxT("Options"));
        
        doc->GetProperties().AddProperty(new wbProperty(
            _("Check to enable generation of the solution file for this configuration."),
            wxVariant(true, wxT("Enable .sln generation"))));

        prop = new wbProperty(
            _("Whether to generate a manifest. The default is true."),
            wxVariant(true, wxT("Generate manifest")));
        doc->GetProperties().AddProperty(prop);

    }

    return true;
}

/// Gets a suitable configuration name for use in makefiles, from the configuration name in the doc.
/// Removes spaces and other special characters.
wxString wbConfigDataTemplateVCProject::GetConfigurationName(wbConfigDataDocument* doc)
{
    wxString compilerVersion = GetExpandedVariable(doc, wxT("Compiler version"));

    wxString name = doc->GetName();

    // We don't need the template name in the config name
    if (name != doc->GetTemplateName())
        name.Replace(doc->GetTemplateName(), wxEmptyString);

    // Remove trailing and leading spaces
    name.Trim(true);
    name.Trim(false);

    wxString processorType = doc->GetProperty(wxT("Processor type"));
    wxString processorName;
    if (processorType.Contains(wxT("64-bit")))
        processorName = wxT("x64");
    else
        processorName = wxT("Win32");

    if (compilerVersion == wxT("6"))
        name = doc->GetProject()->GetProjectName() + wxT(" - ") + processorName + wxT(" ") + name;
    else //if (compilerVersion == wxT("7") || compilerVersion == wxT("8") || compilerVersion == wxT("8 (Express)") || compilerVersion == wxT("7.1"))
        name = name + wxT("|") + processorName;
    return name;
}

/// Get the command for building the project
wxString wbConfigDataTemplateVCProject::GetBuildCommand(pmProject* project, wbConfigDataDocument* doc, bool alsoClean)
{
    wxString buildCmd;
    if (alsoClean)
        buildCmd = GetExpandedVariable(doc, wxT("Project rebuild command"), true);
    else
        buildCmd = GetExpandedVariable(doc, wxT("Project build command"), true);
    return buildCmd;
}

/// Get the command for cleaning the project
wxString wbConfigDataTemplateVCProject::GetCleanCommand(pmProject* project, wbConfigDataDocument* doc)
{
    wxString cleanCmd = GetExpandedVariable(doc, wxT("Project clean command"), true);
    return cleanCmd;
}

/// Get the command for running the debugger
wxString wbConfigDataTemplateVCProject::GetDebugCommand(pmProject* project, wbConfigDataDocument* doc)
{
    wxString compilerVersion = GetExpandedVariable(doc, wxT("Compiler version"));
    int iVersion = wxAtoi(compilerVersion);
    if (iVersion < 7)
    {
        wxMessageBox(_("Sorry, invoking the debugger is currently only supported for VS 2003 or later."), _("DialogBlocks Debug"), wxICON_INFORMATION|wxOK,
            wxTheApp->GetTopWindow());
        return wxEmptyString;
    }

    wxString debugCmd = GetExpandedVariable(doc, wxT("Project debug command"), true);
    return debugCmd;
}

/// Dynamically expand the %AUTO% variable in the given string
bool wbConfigDataTemplateVCProject::ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue)
{
    wxString compilerVersion = doc->GetProperty(wxT("Compiler version"));
    wxString globalVersion = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("VC++ version"));
    if (!globalVersion.IsEmpty())
        compilerVersion.Replace(wxT("%AUTO%"), globalVersion);
    if (compilerVersion.IsEmpty())
        compilerVersion = wxT("10");

    double dVersion = DataUtilities::LocaleIndependentStringToDouble(compilerVersion.BeforeFirst(wxT(' ')));
    wxString processorType = doc->GetProperty(wxT("Processor type"));
    wxString processorName;
    if (processorType.Contains(wxT("64-bit")))
        processorName = wxT("x64");
    else
        processorName = wxT("Win32");
    wxString val = inValue;

    // The value of %AUTO%, for each setting
    wxString autoValue ;

    if (name == wxT("Make command"))
        autoValue = wxT("nmake /nologo"); // TODO: use msdev for making wxWidgets  in future? Could be an option.
    else if (name == wxT("Project make command"))
    {
        if (dVersion >= 10.0)
            autoValue = wxT("MSBuild.exe");
        else
        {
            // Try to find the name of the VS executable
            wxArrayString executableNames;
            
            executableNames.Add(wxT("msdev.exe"));
            // executableNames.Add(wxT("VCExpress.exe"));
            executableNames.Add(wxT("vcbuild.exe"));
            executableNames.Add(wxT("devenv.com")); // Must be devenv.com, not devenv.exe, or will not see stdout
            
            wxString binPath = GetExpandedVariable(doc, wxT("Compiler bin path"));
            
            autoValue = FindPathContainingFile(executableNames, binPath);
            if (!autoValue.IsEmpty())
                autoValue = wxFileNameFromPath(autoValue);
            
            if (autoValue.IsEmpty())
            {
                autoValue = wxT("msdev.exe");
            }
        }
    }
    else if (name == wxT("Compiler version"))
    {
        val = compilerVersion;
    }
    else if (name == wxT("Optimizations") && compilerVersion != wxT("6"))
    {
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        {
            autoValue = wxT("0");
        }
        else
        {
            autoValue = wxT("1");
        }
    }
    else if (name == wxT("wxWidgets build path"))
    {
        if (IsVersion25(doc))
            autoValue = wxT("%wxWidgets location%/build/msw");
        else
            // We use makefiles to build wxWidgets
            autoValue = wxT("%wxWidgets location%/src/msw");
    }
    else if (name == wxT("Project build command"))
    {
        wxString projectMakeCmd = GetExpandedVariable(doc, wxT("Project make command"), true);
        wxString makeCommand = projectMakeCmd + wxT(" \"");
        wxString configName = GetConfigurationName(doc);
        
        makeCommand += doc->GetProject()->GetProjectFolder();
        makeCommand += wxT("\\");
        makeCommand += GetExpandedVariable(doc, wxT("Project makefile"), true);
        makeCommand += wxT("\" ");        

        if (dVersion >= 10.0)
        {
            wxString configRootName = configName.BeforeFirst(wxT('|'));
            wxString configPlatformName = configName.AfterFirst(wxT('|'));

            makeCommand << wxT(" /t:Build");
            makeCommand << wxT(" /p:Configuration=\"") << configRootName << wxT("\";");
            makeCommand << wxT("Platform=\"") << configPlatformName << wxT("\";");

            wxString compilerVersion2 = compilerVersion;
            if (compilerVersion2.Find(wxT(".")) == wxNOT_FOUND)
                compilerVersion2 += wxT(".0");
            makeCommand << wxT("VisualStudioVersion=") << compilerVersion2;
        }
        else if (compilerVersion == wxT("6"))
        {
            makeCommand << wxT("/make \"");
            makeCommand << GetConfigurationName(doc);
            makeCommand << wxT("\" /useenv");
        }
        else if (compilerVersion == wxT("7") || compilerVersion == wxT("7.1"))
        {
            // This works for 7 and 7.1
            configName.Replace(wxT("|") + processorName, wxT(""));
                        
            makeCommand << wxT("/build \"") << configName << wxT("\"");
            //makeCommand << wxT(" /useenv");
        }
        else if (compilerVersion == wxT("8") || compilerVersion == wxT("8 (Express)") || wxAtoi(compilerVersion) >= 9)
        {
            wxString buildSwitch;

            // Don't use /build if using free version
            wxString buildCmd = GetExpandedVariable(doc, wxT("Project make command"));
            if (buildCmd.Find(wxT("vcbuild.exe")) == wxNOT_FOUND)
                buildSwitch = wxT("/build ");
            // makeCommand << wxT("/build \"") << configName << wxT("\"");
            makeCommand << buildSwitch << wxT("\"") << configName << wxT("\"");
        }
        autoValue = makeCommand;
    }
    else if (name == wxT("Project rebuild command"))
    {
        wxString projectMakeCmd = GetExpandedVariable(doc, wxT("Project make command"), true);
        wxString makeCommand = projectMakeCmd + wxT(" \"");
        wxString configName = GetConfigurationName(doc);
        
        makeCommand += doc->GetProject()->GetProjectFolder();
        makeCommand += wxT("\\");
        makeCommand += GetExpandedVariable(doc, wxT("Project makefile"), true);
        makeCommand += wxT("\" ");        
        
        if (dVersion >= 10.0)
        {
            wxString configRootName = configName.BeforeFirst(wxT('|'));
            wxString configPlatformName = configName.AfterFirst(wxT('|'));

            makeCommand << wxT(" /t:Rebuild");
            makeCommand << wxT(" /p:Configuration=\"") << configRootName << wxT("\";");
            makeCommand << wxT("Platform=\"") << configPlatformName << wxT("\";");
            wxString compilerVersion2 = compilerVersion;
            if (compilerVersion2.Find(wxT(".")) == wxNOT_FOUND)
                compilerVersion2 += wxT(".0");
            makeCommand << wxT("VisualStudioVersion=") << compilerVersion2;
        }
        else if (compilerVersion == wxT("6"))
        {
            makeCommand << wxT("/make \"");
            makeCommand << GetConfigurationName(doc);
            makeCommand << wxT("\" /useenv");
            makeCommand << wxT(" /rebuild");
        }
        else if (compilerVersion == wxT("7") || compilerVersion == wxT("7.1"))
        {
            // This works for 7 and 7.1
            configName.Replace(wxT("|") + processorName, wxT(""));
            
            makeCommand << wxT("/rebuild \"") << configName << wxT("\"");
            //makeCommand << wxT(" /useenv");
        }
        else if (compilerVersion == wxT("8") || compilerVersion == wxT("8 (Express)") || wxAtoi(compilerVersion) >= 9)
        {
            makeCommand << wxT("/rebuild \"") << configName << wxT("\"");
            //makeCommand << wxT(" /useenv");
        }
        autoValue = makeCommand;
    }
    else if (name == wxT("Project clean command"))
    {
        wxString projectMakeCmd = GetExpandedVariable(doc, wxT("Project make command"), true);
        wxString makeCommand = projectMakeCmd + wxT(" \"");
        wxString configName = GetConfigurationName(doc);
        
        makeCommand += doc->GetProject()->GetProjectFolder();
        makeCommand += wxT("\\");
        makeCommand += GetExpandedVariable(doc, wxT("Project makefile"), true);
        makeCommand += wxT("\" ");
        
        if (dVersion >= 10.0)
        {
            wxString configRootName = configName.BeforeFirst(wxT('|'));
            wxString configPlatformName = configName.AfterFirst(wxT('|'));

            makeCommand << wxT(" /t:Clean");
            makeCommand << wxT(" /p:Configuration=\"") << configRootName << wxT("\";");
            makeCommand << wxT("Platform=\"") << configPlatformName << wxT("\";");
            wxString compilerVersion2 = compilerVersion;
            if (compilerVersion2.Find(wxT(".")) == wxNOT_FOUND)
                compilerVersion2 += wxT(".0");
            makeCommand << wxT("VisualStudioVersion=") << compilerVersion2;
        }
        else if (compilerVersion == wxT("6"))
        {
            makeCommand << wxT("/make \"");
            makeCommand << configName;
            makeCommand << wxT("\" /useenv /clean");
        }
        else if (compilerVersion == wxT("7") || compilerVersion == wxT("7.1"))
        {
            // This works for 7 and 7.1
            configName.Replace(wxT("|") + processorName, wxT(""));
            
            makeCommand << wxT("/clean \"");
            makeCommand << configName;
            makeCommand << wxT("\"");
            //makeCommand << wxT(" /useenv");
        }
        else if (compilerVersion == wxT("8") || compilerVersion == wxT("8 (Express)") || wxAtoi(compilerVersion) >= 9)
        {
            makeCommand << wxT("/clean \"");
            makeCommand << configName;
            makeCommand << wxT("\"");
            //makeCommand << wxT(" /useenv");
        }
        autoValue = makeCommand;
    }
    else if (name == wxT("Project debug command"))
    {
        wxString projectMakeCmd;
        
        if (dVersion >= 10.0)
        {
            // Try to find the name of the VS executable.
            // Don't use MSBuild.exe this time since we're invoking
            // the IDE.
            wxArrayString executableNames;
            
            executableNames.Add(wxT("VCExpress.exe"));
            executableNames.Add(wxT("msdev.exe"));
            executableNames.Add(wxT("vcbuild.exe"));
            executableNames.Add(wxT("devenv.com")); // Must be devenv.com, not devenv.exe, or will not see stdout
            
            wxString binPath = GetExpandedVariable(doc, wxT("Compiler bin path"));
            
            projectMakeCmd = FindPathContainingFile(executableNames, binPath);
        }
        else
        {
            projectMakeCmd = GetExpandedVariable(doc, wxT("Project make command"), true);
        }

        wxString configName = GetConfigurationName(doc);

        wxString debugCommand = projectMakeCmd + wxT(" \"");
        
        debugCommand += doc->GetProject()->GetProjectFolder();
        debugCommand += wxT("\\");
        debugCommand += GetExpandedVariable(doc, wxT("Project makefile"), true);
        debugCommand += wxT("\" ");        
        
        // find app name and open it
        wxString appFilename;
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wbAppProxy* appProxy = dialogModule->FindAppProxy(doc->GetProject());
        if (appProxy)
            appFilename = appProxy->GetPropertyString(wxT("Implementation filename"));
        
        if (dVersion >= 10.0)
        {
            wxString configRootName = configName.BeforeFirst(wxT('|'));
            wxString configPlatformName = configName.AfterFirst(wxT('|'));

            debugCommand << wxT(" /projectconfig \"") << configName << wxT("\"");
        }
        else if (compilerVersion == wxT("6"))
        {
#if TODO
            debugCommand << wxT("/make \"");
            debugCommand << configName;
#endif
            debugCommand << wxT("\" /useenv");
        }
        else if (compilerVersion == wxT("7") || compilerVersion == wxT("7.1"))
        {
            // This works for 7 and 7.1
            configName.Replace(wxT("|") + processorName, wxT(""));
                        
            debugCommand << wxT(" /projectconfig \"") << configName << wxT("\"");

            if (!appFilename.IsEmpty())
            {
                debugCommand += wxT(" /command File.Open ");
                debugCommand += appFilename;
            }

            debugCommand += wxT(" /command Debug.StepOver");
        }
        else if (compilerVersion == wxT("8") || compilerVersion == wxT("8 (Express)") || dVersion >= 9.0)
        {
            debugCommand << wxT(" /projectconfig \"") << configName << wxT("\"");

            if (!appFilename.IsEmpty())
            {
                debugCommand += wxT(" /command File.Open ");
                debugCommand += appFilename;
            }

            debugCommand += wxT(" /command Debug.StepOver");
        }
        autoValue = debugCommand;
    }
    else if (name == wxT("CFG"))
    {
        autoValue = wxT("VS") + compilerVersion;
    }
    else
    {
        return wbConfigDataTemplateVC::ExpandVariable(doc, name, inValue, outValue);
    }

    val.Replace(wxT("%AUTO%"), autoValue);

    outValue = val;

    return true;
}

// Get the compiler version number
wxString wbConfigDataTemplateVCProject::GetCompilerVersion(wxList& configs)
{
    wxString compilerVersion(wxT("6"));

    if (configs.GetCount() > 0)
    {
        wbConfigDataDocument* doc = wxDynamicCast(configs.GetFirst()->GetData(), wbConfigDataDocument);
        if (doc)
        {
            wxString str = GetExpandedVariable(doc, wxT("Compiler version"));
            if (!str.IsEmpty())
                compilerVersion = str;
        }
    }
    return compilerVersion;
}

// Get the compiler version number given a list of configs
double wbConfigDataTemplateVCProject::GetCompilerVersionNumber(wxList& configs)
{
    wxString versionStr = GetCompilerVersion(configs).BeforeFirst(wxT(' '));
    return DataUtilities::LocaleIndependentStringToDouble(versionStr);
}

/// (Re)generate the makefile
bool wbConfigDataTemplateVCProject::GenerateMakefile(pmProject* project, wxList& configs, const wxString& filename)
{
    wxString compilerVersion = GetCompilerVersion(configs);

    if (compilerVersion == wxT("6"))
    {
        return GenerateMakefileVC6(project, configs, filename);
    }
    else if (compilerVersion == wxT("7") || compilerVersion == wxT("7.1"))
    {
        return GenerateMakefileVC7(project, configs, filename);
    }
    else if (compilerVersion == wxT("8") || compilerVersion == wxT("8 (Express)") ||
             compilerVersion == wxT("9") || compilerVersion == wxT("9 (Express)"))
    {
        return GenerateMakefileVC8(project, configs, filename);
    }
    else if (compilerVersion == wxT("10") || compilerVersion == wxT("10 (Express)"))
    {
        return GenerateMakefileVC10(project, configs, filename);
    }
    else if (compilerVersion == wxT("11") || compilerVersion == wxT("11 (Express)"))
    {
        return GenerateMakefileVC10(project, configs, filename);
    }
    else if ((compilerVersion == wxT("12") || compilerVersion == wxT("12 (Express)")) || wxAtoi(compilerVersion) > 12)
    {
        return GenerateMakefileVC10(project, configs, filename);
    }
    return false;
}

/// (Re)generate the makefile
bool wbConfigDataTemplateVCProject::GenerateMakefileVC6(pmProject* project, wxList& configs, const wxString& filename)
{
    if (configs.GetCount() == 0)
    {
        wxMessageBox(_("Sorry, no configurations available for this compiler."), _("Makefile Generation"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    // Find the RC file to use
    wxString rcFilename = FindOrCreateRCFile(project);
    wxString rcFilenameSrc = MakeRelativeTo(project, rcFilename, filename);

    wxString projectName = project->GetProjectName();
    wxString defaultConfig;
    wbConfigDataDocument* defaultDoc = GetDefaultConfiguration(configs);
    if (defaultDoc)
    {
        defaultConfig = GetConfigurationName(defaultDoc);
    }

    // For now, just regenerate the makefile. Later, use comment blocks.
    wxString str;
    str << wxT("# Microsoft Developer Studio Project File - Name=\"") << projectName << wxT("\" - Package Owner=<4>") << wbNEWLINE;
    str << wxT("# Microsoft Developer Studio Generated Build File, Format Version 6.00") << wbNEWLINE;
    str << wxT("# ** DO NOT EDIT **") << wbNEWLINE;
    str << wxT("") << wbNEWLINE;
    str << wxT("# TARGTYPE \"Win32 (x86) Application\" 0x0101") << wbNEWLINE;
    str << wxT("") << wbNEWLINE;
    str << wxT("CFG=") << defaultConfig << wxT("") << wbNEWLINE;
    str << wxT("!MESSAGE This is not a valid makefile. To build this project using NMAKE,") << wbNEWLINE;
    str << wxT("!MESSAGE use the Export Makefile command and run") << wbNEWLINE;
    str << wxT("!MESSAGE ") << wbNEWLINE;
    str << wxT("!MESSAGE NMAKE /f \"") << projectName << wxT(".mak\".") << wbNEWLINE;
    str << wxT("!MESSAGE ") << wbNEWLINE;
    str << wxT("!MESSAGE You can specify a configuration when running NMAKE") << wbNEWLINE;
    str << wxT("!MESSAGE by defining the macro CFG on the command line. For example:") << wbNEWLINE;
    str << wxT("!MESSAGE ") << wbNEWLINE;
    str << wxT("!MESSAGE NMAKE /f \"") << projectName << wxT(".mak\" CFG=\"") << defaultConfig << wxT("\"") << wbNEWLINE;
    str << wxT("!MESSAGE ") << wbNEWLINE;
    str << wxT("!MESSAGE Possible choices for configuration are:") << wbNEWLINE;
    str << wxT("!MESSAGE ") << wbNEWLINE;
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);

        str << wxT("!MESSAGE \"") << configName << wxT("\" (based on \"Win32 (x86) Application\")") << wbNEWLINE;
        node = node->GetNext();
    }
    str << wxT("!MESSAGE ") << wbNEWLINE << wbNEWLINE;

    str << wxT("# Begin Project") << wbNEWLINE;
    str << wxT("# PROP AllowPerConfigDependencies 0") << wbNEWLINE;
    str << wxT("# PROP Scc_ProjName \"\"") << wbNEWLINE;
    str << wxT("# PROP Scc_LocalPath \"\"") << wbNEWLINE;
    str << wxT("CPP=cl.exe") << wbNEWLINE;
    str << wxT("MTL=midl.exe") << wbNEWLINE;
    str << wxT("RSC=rc.exe") << wbNEWLINE << wbNEWLINE;

    wxString rootName;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);

        if (node == configs.GetFirst())
            str << wxT("!IF");
        else
            str << wxT("!ELSEIF");
        str << wxT(" \"$(CFG)\" == \"") << configName << wxT("\"") << wbNEWLINE << wbNEWLINE;

        wxString objectPath = wbGET_PROPERTY(wxT("Objects path"));
        if (objectPath.IsEmpty())
            objectPath = wxT(".");
        wxString outputPath = wbGET_PROPERTY(wxT("Output path"));
        if (outputPath.IsEmpty())
            outputPath = wxT(".");
        wxString programRootName = wbGET_PROPERTY(wxT("Executable name")) ;
        FileUtilities::StripExtension(programRootName);
        rootName = programRootName;
        wxString programName = programRootName + wxT(".exe");
        wxString wDir = wbGET_PROPERTY(wxT("wxWidgets location"));
        wxString preFlags = wbGET_PROPERTY(wxT("Preprocessor flags"));
        wxString extraFlags = wbGET_PROPERTY(wxT("Extra compile flags"));
        wxString warningFlags = wbGET_PROPERTY(wxT("Warnings"));
        wxString optFlags = wbGET_PROPERTY(wxT("Optimizations"));
        wxString debugFlags = wbGET_PROPERTY(wxT("Debug flags"));
        wxString linkerFlags = wbGET_PROPERTY(wxT("Linker flags"));

        wxString ignoreLibs = wbGET_PROPERTY(wxT("Ignore libraries"));
        if (!ignoreLibs.IsEmpty())
            linkerFlags << wxT(" /NODEFAULTLIB:\"") << ignoreLibs << wxT("\"");        

        wxString libs = wbGET_PROPERTY(wxT("Libraries"));

        // VC++ doesn't like forward slashes in lib path, do others too
        wxString cppInc = SplitString(wbGET_PROPERTY(wxT("Include path")), wxT("/I ")) + wxT(" ") + SplitString(wbGET_PROPERTY(wxT("Compiler include path")), wxT("/I ")) ;
        wxString libPath = SplitString(wbGET_PROPERTY(wxT("Library path")), wxT("/libpath:")) + wxT(" ") + SplitString(wbGET_PROPERTY(wxT("Compiler lib path")), wxT("/libpath:")) ;
        wxString resPath = SplitString(wbGET_PROPERTY(wxT("Resource path")), wxT("/I ")) + wxT(" ") + SplitString(wbGET_PROPERTY(wxT("Compiler include path")), wxT("/I "));

        cppInc.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));
        libPath.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));
        resPath.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));

        wxString portFlag, univFlag, unicodeFlag, debugFlag;
        portFlag = wxT("msw");
        
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            debugFlag = wxT("1");
        else
            debugFlag = wxT("0");

        wxString cppFlags = wxT("/nologo /FD");
        cppFlags += wxT(" /Fd\"") + outputPath + wxT("\\") + projectName + wxT(".pdb\"");
        cppFlags += wxT(" ") + optFlags + wxT(" ") + warningFlags + wxT(" ") + debugFlags + wxT(" ") + preFlags + wxT(" ") + extraFlags + wxT(" ") + cppInc;        
        
        str << wxT("# PROP BASE Use_MFC 0") << wbNEWLINE;
        str << wxT("# PROP BASE Use_Debug_Libraries ") << debugFlag << wbNEWLINE;
        str << wxT("# PROP BASE Output_Dir \"") << outputPath << wxT("\"") << wbNEWLINE;
        str << wxT("# PROP BASE Intermediate_Dir \"") << objectPath << wxT("\"") << wbNEWLINE;
        str << wxT("# PROP BASE Target_Dir \"\"") << wbNEWLINE;
        str << wxT("# PROP Use_MFC 0") << wbNEWLINE;
        str << wxT("# PROP Use_Debug_Libraries ") << debugFlag << wbNEWLINE;
        str << wxT("# PROP Output_Dir \"") << outputPath << wxT("\"") << wbNEWLINE;
        str << wxT("# PROP Intermediate_Dir \"") << objectPath << wxT("\"") << wbNEWLINE;
        str << wxT("# PROP Target_Dir \"\"") << wbNEWLINE;
        str << wxT("# ADD BASE CPP ") << cppFlags << wxT(" /c") << wbNEWLINE;
        str << wxT("# ADD CPP ") << cppFlags << wxT(" /c") << wbNEWLINE;
        str << wxT("# ADD BASE MTL /nologo ") << preFlags << wxT(" /mktyplib203 /win32") << wbNEWLINE;
        str << wxT("# ADD MTL /nologo ") << preFlags << wxT(" /mktyplib203 /win32") << wbNEWLINE;
        str << wxT("# ADD BASE RSC /l 0x405 ") << preFlags << wxT(" ") << resPath << wbNEWLINE;
        str << wxT("# ADD RSC /l 0x405 ") << preFlags << wxT(" ") << resPath << wbNEWLINE;
        str << wxT("BSC32=bscmake.exe") << wbNEWLINE;
        str << wxT("# ADD BASE BSC32 /nologo") << wbNEWLINE;
        str << wxT("# ADD BSC32 /nologo") << wbNEWLINE;
        str << wxT("LINK32=link.exe") << wbNEWLINE;
        str << wxT("# ADD BASE LINK32 ") << libs << wxT(" ") << libPath << wxT(" ") << linkerFlags << wxT(" ") << wxT("/out:\"") << outputPath << wxT("\\") << programName << wxT("\"") << wbNEWLINE;
        str << wxT("# ADD LINK32 ") << libs << wxT(" ") << libPath << wxT(" ") << linkerFlags << wxT(" ") << wxT("/out:\"") << outputPath << wxT("\\") << programName << wxT("\"") << wbNEWLINE;

        wxString preLinkCommand = wbGET_PROPERTY(wxT("Pre-link command"));
        wxString postBuildCommand = wbGET_PROPERTY(wxT("Post-build command"));
        if (!preLinkCommand.IsEmpty() && !postBuildCommand.IsEmpty())
        {
            str << wxT("# Begin Special Build Tool") << wbNEWLINE;
            str << wxT("SOURCE=\"$(InputPath)\"") << wbNEWLINE;
            if (!postBuildCommand.IsEmpty())
            {
                str << wxT("PostBuild_Desc=Post-build Commands") << wbNEWLINE;
                str << wxT("PostBuild_Cmds=") << postBuildCommand << wbNEWLINE;
            }
            if (!preLinkCommand.IsEmpty())
            {
                str << wxT("PreLink_Desc=Pre-Link Commands") << wbNEWLINE;
                str << wxT("PreLink_Cmds=") << preLinkCommand << wbNEWLINE;
            }
            str << wxT("# End Special Build Tool") << wbNEWLINE;                
        }
        
        str << wxT("") << wbNEWLINE;

        if (!node->GetNext())
            str << wxT("!ENDIF") << wbNEWLINE << wbNEWLINE;
        
        node = node->GetNext();
    }    

    str << wxT("# Begin Target") << wbNEWLINE << wbNEWLINE;
    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);

        str << wxT("# Name \"") << configName << wxT("\"") << wbNEWLINE;
        node = node->GetNext();
    }

    wxArrayString cppFiles;
    wxArrayString headerFiles;
    wxArrayString objFiles;
    wxString strObjFiles;

    /// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
    GetVisibleCPPFiles(project, cppFiles);
    GetVisibleHeaderFiles(project, headerFiles);

    str << wxT("# Begin Group \"Source Files\"") << wbNEWLINE << wbNEWLINE;
    str << wxT("# PROP Default_Filter \"\"") << wbNEWLINE;

    size_t i;
    for (i = 0; i < cppFiles.GetCount(); i++)
    {
        wxString name = MakeRelativeTo(project, cppFiles[i], filename);
        name.Replace(wxT("/"), wxT("\\"));

        str << wxT("# Begin Source File") << wbNEWLINE << wbNEWLINE;
        str << wxT("SOURCE=\"") << name << wxT("\"") << wbNEWLINE;
        str << wxT("# End Source File") << wbNEWLINE;
    }
    // Resource filename
    rcFilenameSrc.Replace(wxT("/"), wxT("\\"));
    str << wxT("# Begin Source File") << wbNEWLINE << wbNEWLINE;
    str << wxT("SOURCE=\"") << rcFilenameSrc << wxT("\"") << wbNEWLINE;
    str << wxT("# End Source File") << wbNEWLINE;    
    
    str << wxT("") << wbNEWLINE;


    str << wxT("# End Group") << wbNEWLINE;

    str << wxT("# Begin Group \"Header Files\"") << wbNEWLINE << wbNEWLINE;
    str << wxT("# PROP Default_Filter \"\"") << wbNEWLINE;

    for (i = 0; i < headerFiles.GetCount(); i++)
    {
        wxString name = MakeRelativeTo(project, headerFiles[i], filename);
        name.Replace(wxT("/"), wxT("\\"));
        str << wxT("# Begin Source File") << wbNEWLINE << wbNEWLINE;
        str << wxT("SOURCE=\"") << name << wxT("\"") << wbNEWLINE;
        str << wxT("# End Source File") << wbNEWLINE;
    }
    str << wxT("") << wbNEWLINE;

    str << wxT("# End Group") << wbNEWLINE;

    
    str << wxT("# End Target") << wbNEWLINE;
    str << wxT("# End Project") << wbNEWLINE << wbNEWLINE;

    {
        wbWriteText(filename, str);
    }

    // Now create the .dsw
    wxString filenameDSW = filename;
    FileUtilities::StripExtension(filenameDSW);
    filenameDSW += wxT(".dsw");

    if (!wxFileExists(filenameDSW))
    {
        str = wxEmptyString;
        
        str << wxT("Microsoft Developer Studio Workspace File, Format Version 6.00") << wbNEWLINE;
        str << wxT("# WARNING: DO NOT EDIT OR DELETE THIS WORKSPACE FILE!") << wbNEWLINE << wbNEWLINE;
        
        str << wxT("###############################################################################") << wbNEWLINE;
        str << wxT("Project: \"") << projectName << wxT("\"=") << projectName << wxT(".dsp - Package Owner=<4>") << wbNEWLINE << wbNEWLINE;
        
        str << wxT("Package=<5>") << wbNEWLINE;
        str << wxT("{{{") << wbNEWLINE;
        str << wxT("}}}") << wbNEWLINE << wbNEWLINE;
        
        str << wxT("Package=<4>") << wbNEWLINE;
        str << wxT("{{{") << wbNEWLINE;
        str << wxT("}}}") << wbNEWLINE << wbNEWLINE;
        
        str << wxT("###############################################################################") << wbNEWLINE;
        
        {
            wbWriteText(filenameDSW, str);
        }
    }
    
    return true;
}

/// (Re)generate the makefile
bool wbConfigDataTemplateVCProject::GenerateMakefileVC7(pmProject* project, wxList& configs, const wxString& filename)
{
    if (configs.GetCount() == 0)
    {
        wxMessageBox(_("Sorry, no configurations available for this compiler."), _("Makefile Generation"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    // Find the RC file to use
    wxString rcFilename = FindOrCreateRCFile(project);
    wxString rcFilenameSrc = MakeRelativeTo(project, rcFilename, filename);

    wxString projectName = project->GetProjectName();
    wxString defaultConfig;
    wxString compilerVersion = GetCompilerVersion(configs);
    wbConfigDataDocument* defaultDoc = GetDefaultConfiguration(configs);
    if (defaultDoc)
    {
        defaultConfig = GetConfigurationName(defaultDoc);
    }

    wxString rootName = wxFileNameFromPath(filename);
    FileUtilities::StripExtension(rootName);

    // First generate the .sln file
    wxString str;

    wxObjectList::compatibility_iterator node;
    wxString projFormatVersion = wxT("7.00");
    wxString slnFormatVersion = wxT("7.00");
    if (compilerVersion == wxT("7.1"))
    {
        slnFormatVersion = wxT("8.00");
        projFormatVersion = wxT("7.10");
    }

    if (!defaultDoc || defaultDoc->GetProperties().FindPropertyValueBool(wxT("Enable .sln generation")))
    {
        str << wxT("Microsoft Visual Studio Solution File, Format Version ") << slnFormatVersion << wbNEWLINE;
        
        wxString idStr = wxT("{9926C1F5-D07F-43FF-959C-7CD14594951D}");
        
        // TODO: what are the correct numbers?
        str << wxT("Project(\"{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}\") = \"") << rootName << wxT("\", \"") << rootName << wxT(".vcproj\"") << wxT(", \"") << idStr << wxT("\"") << wbNEWLINE;
        
        if (compilerVersion != wxT("7"))
        {
            str << wxT("\tProjectSection(ProjectDependencies) = postProject") << wbNEWLINE;
            str << wxT("\tEndProjectSection") << wbNEWLINE;
        }
        
        str << wxT("EndProject") << wbNEWLINE;
        
        str << wxT("Global") << wbNEWLINE;
        str << wxT("\tGlobalSection(SolutionConfiguration) = preSolution") << wbNEWLINE;
        int configNo = 0;
        node = configs.GetFirst();
        while (node)
        {
            wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
            
            wxString processorType = doc->GetProperty(wxT("Processor type"));
            wxString processorName;
            if (processorType.Contains(wxT("64-bit")))
                processorName = wxT("x64");
            else
                processorName = wxT("Win32");
            
            wxString configName = GetConfigurationName(doc);
            // config name here should NOT have |Win32 in it.
            configName.Replace(wxT("|") + processorName, wxEmptyString);
            
            if (compilerVersion == wxT("7.1"))
            {
                // 7.1
                str << wxT("\t\t") << configName << wxT(" = ") << configName << wbNEWLINE;
            }
            else
            {
                // 7.0
                str << wxT("\t\t") << wxT("ConfigName.") << configNo << wxT(" = ") << configName << wbNEWLINE;
            }
            
            node = node->GetNext();
            
            configNo ++;
        }
        str << wxT("\tEndGlobalSection") << wbNEWLINE;
        
        if (compilerVersion == wxT("7"))
        {
            str << wxT("\tGlobalSection(ProjectDependencies) = postSolution") << wbNEWLINE;
            str << wxT("\tEndGlobalSection") << wbNEWLINE;
        }
        
        str << wxT("\tGlobalSection(ProjectConfiguration) = postSolution") << wbNEWLINE;
        node = configs.GetFirst();
        while (node)
        {
            wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
            wxString processorType = doc->GetProperty(wxT("Processor type"));
            wxString processorName;
            if (processorType.Contains(wxT("64-bit")))
                processorName = wxT("x64");
            else
                processorName = wxT("Win32");
            
            wxString configName = GetConfigurationName(doc);
            wxString configNameWithout = configName;
            configNameWithout.Replace(wxT("|") + processorName, wxEmptyString);
            // 2nd use of config name here should have |Win32 in it.
            str << wxT("\t\t") << idStr << wxT(".") << configNameWithout << wxT(".ActiveCfg = ") << configName << wbNEWLINE;
            str << wxT("\t\t") << idStr << wxT(".") << configNameWithout << wxT(".Build.0 = ") << configName << wbNEWLINE;
            node = node->GetNext();
        }
        str << wxT("\tEndGlobalSection") << wbNEWLINE;
        
        str << wxT("\tGlobalSection(ExtensibilityGlobals) = postSolution") << wbNEWLINE;
        str << wxT("\tEndGlobalSection") << wbNEWLINE;
        str << wxT("\tGlobalSection(ExtensibilityAddIns) = postSolution") << wbNEWLINE;
        str << wxT("\tEndGlobalSection") << wbNEWLINE;
        
        str << wxT("EndGlobal") << wbNEWLINE;
        
        wxString filenameSLN = filename;
        FileUtilities::StripExtension(filenameSLN);
        filenameSLN += wxT(".sln");
        
        wbWriteText(filenameSLN, str, project);
    }

    str.Empty();

    // Now write the .vcproj

    wxString encoding = wxLocale::GetSystemEncodingName();
    if (encoding.IsEmpty())
        encoding = wxT("ISO-8859-1");

#if wxUSE_UNICODE
    encoding = wxT("UTF-8");
#endif

    str << wxT("<?xml version=\"1.0\" encoding=\"") << encoding << wxT("\"?>") << wbNEWLINE;
    str << wxT("<VisualStudioProject") << wbNEWLINE;
    str << wxT("\tProjectType=\"Visual C++\"") << wbNEWLINE;
    str << wxT("\tVersion=\"") << projFormatVersion << wxT("\"") << wbNEWLINE;
    str << wxT("\tName=\"") << rootName << wxT("\">") << wbNEWLINE;
    str << wxT("\t<Platforms>") << wbNEWLINE;
    str << wxT("\t\t<Platform") << wbNEWLINE;
    str << wxT("\t\t\tName=\"Win32\"/>") << wbNEWLINE;
    str << wxT("\t</Platforms>") << wbNEWLINE;
	str << wxT("\t<Configurations>") << wbNEWLINE;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);

        wxString objectPath = wbGET_PROPERTY(wxT("Objects path"));
        if (objectPath.IsEmpty())
            objectPath = wxT(".");
        wxString outputPath = wbGET_PROPERTY(wxT("Output path"));
        if (outputPath.IsEmpty())
            outputPath = wxT(".");
        wxString programRootName = wbGET_PROPERTY(wxT("Executable name")) ;
        FileUtilities::StripExtension(programRootName);
        rootName = programRootName;
        wxString programName = programRootName + wxT(".exe");
        wxString wDir = wbGET_PROPERTY(wxT("wxWidgets location"));
        wxString warningFlags = wbGET_PROPERTY(wxT("Warnings"));
        wxString optFlags = wbGET_PROPERTY(wxT("Optimizations"));
        wxString debugFlags = wbGET_PROPERTY(wxT("Debug flags"));
        wxString linkerFlags = wbGET_PROPERTY(wxT("Linker flags"));
        wxString libs = wbGET_PROPERTY(wxT("Libraries"));
        wxString runtimeLinking = wbGET_PROPERTY(wxT("Runtime linking"));

        // VC++ doesn't like forward slashes in lib path, do others too
        wxString cppInc = wbGET_PROPERTY(wxT("Include path"));
        wxString libPath = wbGET_PROPERTY(wxT("Library path"));
        wxString resPath = wbGET_PROPERTY(wxT("Resource path"));

        cppInc.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));
        libPath.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));
        resPath.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));

        // Needs semicolons
        resPath.Replace(wxT(","), wxT(";"));

        // Preprocessor flags are in space-separated, /D-separated form, so replace with
        // comma-separated, no /D form
        wxString preFlags = wbGET_PROPERTY(wxT("Preprocessor flags"));
        wxString extraFlags = wbGET_PROPERTY(wxT("Extra compile flags"));

        // First replace double-spaces
        preFlags.Replace(wxT("  "), wxT(" "));
        preFlags.Replace(wxT(" "), wxT(","));
        preFlags.Replace(wxT("/D"), wxT(""));

        wxString buildMode = wbGET_PROPERTY(wxT("Build mode"));

	    str << wxT("\t\t<Configuration") << wbNEWLINE;

        str << wxT("\t\t\tName=\"") << configName << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\tOutputDirectory=\"") << outputPath << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\tIntermediateDirectory=\"") << objectPath << wxT("\"") << wbNEWLINE;
		str << wxT("\t\t\tConfigurationType=\"1\"") << wbNEWLINE;
		str << wxT("\t\t\tUseOfMFC=\"0\"") << wbNEWLINE;
		str << wxT("\t\t\tATLMinimizesCRunTimeLibraryUsage=\"FALSE\">") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCCLCompilerTool\"") << wbNEWLINE;
        
        if (optFlags.Find(wxT("/EHsc")) != wxNOT_FOUND && extraFlags.Find(wxT("/EHsc")) != wxNOT_FOUND)
            extraFlags += wxT(" /EHsc");

        str << wxT("\t\t\t\tAdditionalOptions=\"") << extraFlags << wxT("\"") << wbNEWLINE;

        wxString optimizationSwitch = optFlags;

#if 0
        if (buildMode == wxT("Debug"))
            optimizationSwitch = wxT("0");
        else
            optimizationSwitch = wxT("1"); // absent in imported file so "1" is a guess
#endif

        str << wxT("\t\t\t\tOptimization=\"") << optimizationSwitch << wxT("\"") << wbNEWLINE;

        if (buildMode == wxT("Release"))
            str << wxT("\t\t\t\tInlineFunctionExpansion=\"1\"") << wbNEWLINE;

        str << wxT("\t\t\t\tAdditionalIncludeDirectories=\"") << cppInc << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t\tPreprocessorDefinitions=\"") << preFlags << wxT("\"") << wbNEWLINE;

        if (buildMode == wxT("Release"))
            str << wxT("\t\t\t\tStringPooling=\"TRUE\"") << wbNEWLINE;

        if (buildMode == wxT("Debug"))
            str << wxT("\t\t\t\tBasicRuntimeChecks=\"3\"") << wbNEWLINE;

        // TODO

        // 0 = Multithreaded (/MT)
        // 1 = Multithreaded Debug (/MTd)
        // 2 = Multithreaded DLL (/MD)
        // 3 = Multithreaded Debug DLL (/MDd)
        // 4 = Singlethreaded (/ML)
        // 5 = Singlethreaded Debug (/MLd)

        wxString runtimeLibrarySwitch;
        if (buildMode == wxT("Debug"))
        {
            if (runtimeLinking == wxT("Dynamic"))
                runtimeLibrarySwitch = wxT("3");
            else
                runtimeLibrarySwitch = wxT("1");
        }
        else
        {
            if (runtimeLinking == wxT("Dynamic"))
                runtimeLibrarySwitch = wxT("2");
            else
                runtimeLibrarySwitch = wxT("0");
        }

        str << wxT("\t\t\t\tRuntimeLibrary=\"") << runtimeLibrarySwitch << wxT("\"") << wbNEWLINE;

        if (buildMode == wxT("Release"))
            str << wxT("\t\t\t\tEnableFunctionLevelLinking=\"TRUE\"") << wbNEWLINE;

        // TODO
        str << wxT("\t\t\t\tRuntimeTypeInfo=\"TRUE\"") << wbNEWLINE;
        
        str << wxT("\t\t\t\tPrecompiledHeaderFile=\"") << objectPath << wxT("\\") << rootName << wxT(".pch\"") << wbNEWLINE;

        // The trailing slash in AssemberListingLocation and ObjectFile are important, or not all files
        // will be compiled.
        str << wxT("\t\t\t\tAssemblerListingLocation=\"") << objectPath << wxT("/\"") << wbNEWLINE; // needs trailing slash?
        str << wxT("\t\t\t\tObjectFile=\"") << objectPath << wxT("/\"") << wbNEWLINE; // ditto
        str << wxT("\t\t\t\tProgramDataBaseFileName=\"") << objectPath << wxT("\\") << rootName << wxT(".pdb\"") << wbNEWLINE;

        // Hm. We should probably make Warnings an integer for the project.
        wxString warningLevel = wxT("4");
        if (warningFlags == wxT("/W3"))
            warningLevel = wxT("3");
        else if (warningFlags == wxT("/W2"))
            warningLevel = wxT("2");
        else if (warningFlags == wxT("/W1"))
            warningLevel = wxT("1");
        else if (warningFlags == wxT("/W0"))
            warningLevel = wxT("0");

        str << wxT("\t\t\t\tWarningLevel=\"") << warningLevel << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t\tSuppressStartupBanner=\"TRUE\"") << wbNEWLINE;

        if (buildMode == wxT("Debug"))
            str << wxT("\t\t\t\tDebugInformationFormat=\"3\"") << wbNEWLINE;

        str << wxT("\t\t\t\tCompileAs=\"0\"/>") << wbNEWLINE; // what's this?

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCCustomBuildTool\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCLinkerTool\"") << wbNEWLINE;
        str << wxT("\t\t\t\tAdditionalOptions=\"") << ConvertToXML(linkerFlags) << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t\tAdditionalDependencies=\"") << libs << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t\tOutputFile=\"") << outputPath << wxT("\\") << programName << wxT("\"") << wbNEWLINE;

        // 0=Default does not disable, it says that a 
        // reasonable configuration (YES/NO) should be used depending on other settings 
        // (ref: http://msdn2.microsoft.com/en-us/library/4khtbfyf.aspx ).  As is clearly 
        // stated, NO (value 1) disables explicitly and YES (value 2) enables explicitly.   0=default (seems to be disable it)
        wxString linkIncrementalSwitch(wxT("0"));
/*
        if (buildMode == wxT("Debug"))
            linkIncrementalSwitch = wxT("2");
        else
            linkIncrementalSwitch = wxT("1");
*/
        str << wxT("\t\t\t\tLinkIncremental=\"") << linkIncrementalSwitch << wxT("\"") << wbNEWLINE;

        str << wxT("\t\t\t\tSuppressStartupBanner=\"TRUE\"") << wbNEWLINE;
        str << wxT("\t\t\t\tAdditionalLibraryDirectories=\"") << libPath << wxT("\"") << wbNEWLINE;

        if (buildMode == wxT("Debug"))
            str << wxT("\t\t\t\tGenerateDebugInformation=\"TRUE\"") << wbNEWLINE;

        wxString ignoreLibs = wbGET_PROPERTY(wxT("Ignore libraries"));
        if (!ignoreLibs.IsEmpty())
            str << wxT("\t\t\t\tIgnoreDefaultLibraryNames=\"") << ignoreLibs << wxT("\"") << wbNEWLINE;

        str << wxT("\t\t\t\tProgramDatabaseFile=\"") << outputPath << wxT("\\") << rootName << wxT(".pdb\"") << wbNEWLINE;
        // TODO

        wxString subsystem;
        if (doc->GetProperty(wxT("GUI mode")) == wxT("Console") || doc->GetProperty(wxT("GUI mode")) == wxT("GUI with console"))
            subsystem = wxT("1"); // console
        else
            subsystem = wxT("2"); // windows

        str << wxT("\t\t\t\tSubSystem=\"") << subsystem << wxT("\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCMIDLTool\"") << wbNEWLINE;
        str << wxT("\t\t\t\tPreprocessorDefinitions=\"") << ConvertToXML(preFlags) << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t\tMkTypLibCompatible=\"TRUE\"") << wbNEWLINE;
        str << wxT("\t\t\t\tSuppressStartupBanner=\"TRUE\"") << wbNEWLINE;
        // TODO
        str << wxT("\t\t\t\tTargetEnvironment=\"1\"") << wbNEWLINE;
        str << wxT("\t\t\t\tTypeLibraryName=\"") << outputPath << wxT("\\") << rootName << wxT(".tlb\"/>") << wbNEWLINE;

        wxString preBuildCommand = wbGET_PROPERTY(wxT("Pre-build command"));
        wxString postBuildCommand = wbGET_PROPERTY(wxT("Post-build command"));
        wxString preLinkCommand = wbGET_PROPERTY(wxT("Pre-link command"));

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCPostBuildEventTool\"") << wbNEWLINE;
        if (!postBuildCommand.IsEmpty())
            str << wxT("\t\t\t\tCommandLine=\"") << ConvertToXML(postBuildCommand) << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCPreBuildEventTool\"") << wbNEWLINE;
        if (!preBuildCommand.IsEmpty())
            str << wxT("\t\t\t\tCommandLine=\"") << ConvertToXML(preBuildCommand) << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCPreLinkEventTool\"") << wbNEWLINE;
        if (!preLinkCommand.IsEmpty())
            str << wxT("\t\t\t\tCommandLine=\"") << ConvertToXML(preLinkCommand) << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCResourceCompilerTool\"") << wbNEWLINE;
        str << wxT("\t\t\t\tPreprocessorDefinitions=\"") << ConvertToXML(preFlags) << wxT("\"") << wbNEWLINE;
        // TODO 1029 in debug mode? This would appear to be a locale thing.
        str << wxT("\t\t\t\tCulture=\"1033\"") << wbNEWLINE;
        str << wxT("\t\t\t\tAdditionalIncludeDirectories=\"") << resPath << wxT("\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCWebServiceProxyGeneratorTool\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCWebDeploymentTool\"/>") << wbNEWLINE;


	    str << wxT("\t\t</Configuration>") << wbNEWLINE;
        node = node->GetNext();
    }
	
    str << wxT("\t</Configurations>") << wbNEWLINE;
    str << wxT("\t<Files>") << wbNEWLINE;

    // Now write the source files

    wxArrayString cppFiles;
    wxArrayString headerFiles;

    /// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
    GetVisibleCPPFiles(project, cppFiles);
    GetVisibleHeaderFiles(project, headerFiles);

    str << wxT("\t\t<Filter") << wbNEWLINE;
    str << wxT("\t\t\tName=\"Source Files\"") << wbNEWLINE;
    str << wxT("\t\t\tFilter=\"\">") << wbNEWLINE;

    size_t i;
    for (i = 0; i < cppFiles.GetCount(); i++)
    {
        wxString name = MakeRelativeTo(project, cppFiles[i], filename);
        name.Replace(wxT("/"), wxT("\\"));
        str << wxT("\t\t\t<File") << wbNEWLINE;
        str << wxT("\t\t\t\tRelativePath=\"") << name << wxT("\">") << wbNEWLINE;
        str << wxT("\t\t\t</File>") << wbNEWLINE;
    }

    // Resource filename
    rcFilenameSrc.Replace(wxT("/"), wxT("\\"));
    str << wxT("\t\t\t<File") << wbNEWLINE;
    str << wxT("\t\t\t\tRelativePath=\"") << rcFilenameSrc << wxT("\">") << wbNEWLINE;
    str << wxT("\t\t\t</File>") << wbNEWLINE;

    str << wxT("\t\t</Filter>") << wbNEWLINE;

    // Header files
    str << wxT("\t\t<Filter") << wbNEWLINE;
    str << wxT("\t\t\tName=\"Header Files\"") << wbNEWLINE;
    str << wxT("\t\t\tFilter=\"\">") << wbNEWLINE;

    for (i = 0; i < headerFiles.GetCount(); i++)
    {
        wxString name = MakeRelativeTo(project, headerFiles[i], filename);
        name.Replace(wxT("/"), wxT("\\"));
        str << wxT("\t\t\t<File") << wbNEWLINE;
        str << wxT("\t\t\t\tRelativePath=\"") << name << wxT("\">") << wbNEWLINE;
        str << wxT("\t\t\t</File>") << wbNEWLINE;
    }
    str << wxT("\t\t</Filter>") << wbNEWLINE;

    str << wxT("\t</Files>") << wbNEWLINE;

    str << wxT("\t<Globals>") << wbNEWLINE;
    str << wxT("\t</Globals>") << wbNEWLINE;

    str << wxT("</VisualStudioProject>") << wbNEWLINE;

    wxString filenameVCPROJ = filename;
    FileUtilities::StripExtension(filenameVCPROJ);
    filenameVCPROJ += wxT(".vcproj");

    wbWriteText(filenameVCPROJ, str, NULL, encoding);
    
    return true;
}

/// (Re)generate the makefile
bool wbConfigDataTemplateVCProject::GenerateMakefileVC8(pmProject* project, wxList& configs, const wxString& filename)
{
    if (configs.GetCount() == 0)
    {
        wxMessageBox(_("Sorry, no configurations available for this compiler."), _("Makefile Generation"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    // wxString compilerVersion = GetCompilerVersion(configs);
    double compilerVersionNumber = GetCompilerVersionNumber(configs);

    // Find the RC file to use
    wxString rcFilename = FindOrCreateRCFile(project);
    wxString rcFilenameSrc = MakeRelativeTo(project, rcFilename, filename);

    wxString projectName = project->GetProjectName();
    wxString defaultConfig;
    wbConfigDataDocument* defaultDoc = GetDefaultConfiguration(configs);
    if (defaultDoc)
    {
        defaultConfig = GetConfigurationName(defaultDoc);
    }

    wxString rootName = wxFileNameFromPath(filename);
    FileUtilities::StripExtension(rootName);

    // First generate the .sln file
    wxString str;

#if 0
    // Why is this necessary?
    str << (wxChar) 0xef << (wxChar) 0xbb << wbNEWLINE;
    
    str << wxT("Microsoft Visual Studio Solution File, Format Version 9.00") << wbNEWLINE;
    // str << wxT("# Visual Studio 2005") << wbNEWLINE;
#else
    wxString buildCmd = GetExpandedVariable(defaultDoc, wxT("Project make command"));
    wxChar VStype[16];
    if(buildCmd.Find(wxT("vcbuild.exe")) != wxNOT_FOUND)
        wxStrcpy(VStype, wxT("C++ Express"));
    else
        wxStrcpy(VStype, wxT("Studio"));
    
    wxString VSsolutionHdr;
    //    VSsolutionHdr.Printf(wxT("%c%c%c\r\nMicrosoft Visual Studio Solution File, Format Version 9.00\r\n# Visual %s 2005\r\n"),0xef,0xbb,0xbf,VStype);
    
    if (compilerVersionNumber == 10.0)
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 11.00\r\n# Visual %s 2010\r\n"), VStype);
    else if (compilerVersionNumber == 9.0)
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 10.00\r\n# Visual %s 2008\r\n"), VStype);
    else
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 9.00\r\n# Visual %s 2005\r\n"), VStype);
    str << VSsolutionHdr;
#endif
    
    // TODO: what are the correct numbers?
    str << wxT("Project(\"{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}\") = \"") << rootName << wxT("\", \"") << rootName << wxT(".vcproj\"") << wxT(", \"{9926C1F5-D07F-43FF-959C-7CD14594951D}\"") << wbNEWLINE;
    str << wxT("EndProject") << wbNEWLINE;
    
    str << wxT("Global") << wbNEWLINE;
    str << wxT("\tGlobalSection(SolutionConfiguration) = preSolution") << wbNEWLINE;
    int configNo = 0;
    
    wxArrayString platforms;
    
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        if(doc->IsEnabled())
        {
            wxString configName = GetConfigurationName(doc);
            str << wxT("\t\t") << wxT("ConfigName.") << configNo << wxT(" = ") << configName << wbNEWLINE;
            configNo ++;
            
            wxString processorType = doc->GetProperty(wxT("Processor type"));
            wxString processorName;
            if (processorType.Contains(wxT("64-bit")))
                processorName = wxT("x64");
            else
                processorName = wxT("Win32");
            
            if (platforms.Index(processorName) == wxNOT_FOUND)
                platforms.Add(processorName);
            
        }
        
        node = node->GetNext();
    }
    str << wxT("\tEndGlobalSection") << wbNEWLINE;
    str << wxT("EndGlobal") << wbNEWLINE;
    
    wxString filenameSLN = filename;
    FileUtilities::StripExtension(filenameSLN);
    filenameSLN += wxT(".sln");
    
    char fileHdr[4];
    sprintf(fileHdr, "%c%c%c",0xef,0xbb,0xbf);
    
    if (!defaultDoc || defaultDoc->GetProperties().FindPropertyValueBool(wxT("Enable .sln generation")))
    {
#if 0
        wxString filenameSLNTemp = filename;
        filenameSLNTemp += wxT(".slntmp");
        wbWriteText(filenameSLNTemp, str, project);
        
        {
            wxString tempFilename = wxFileName::CreateTempFileName(wxT("solutionheader"));
            
            {
                wxFile tempFile(tempFilename, wxFile::write);
                tempFile.Write(fileHdr, 3);
            }
            wxConcatFiles(tempFilename, filenameSLNTemp, filenameSLN);
            
            wxRemoveFile(tempFilename);
            wxRemoveFile(filenameSLNTemp);
            
            // wxMessageBox(tempFilename);
        }
#else
        // Have to do this in order to write binary characters, then the UTF-8 text
        wxFile tempFile(filenameSLN, wxFile::write);
        tempFile.Write(fileHdr, 3);
        tempFile.Write(str);
#endif
    }

    str.Empty();

    // Now write the .vcproj

    //bool freeVersion = true;

    wxString encoding;
    wxString actualEncoding;

    if (0) // (!freeVersion)
    {
        encoding = wxT("Windows-1252");
        
        actualEncoding = encoding;
        
#ifdef __UNIX__
        // Unix won't like Windows-1252, so ISO-8859-1 should be close enough.
        actualEncoding = wxT("ISO-8859-1");
#endif
    }
    else
    {
        encoding = wxLocale::GetSystemEncodingName();
        
        if (encoding.IsEmpty())
            encoding = wxT("ISO-8859-1");
        
        
#if wxUSE_UNICODE
        encoding = wxT("UTF-8");
#endif
        
        actualEncoding = encoding;
    }

    wxString ver(wxT("8.00"));
    if (compilerVersionNumber == 9.0)
        ver = wxT("9.00");
    else if (compilerVersionNumber == 10.0)
        ver = wxT("10.00");

    str << wxT("<?xml version=\"1.0\" encoding=\"") << encoding << wxT("\"?>") << wbNEWLINE;
    str << wxT("<VisualStudioProject") << wbNEWLINE;
    str << wxT("\tProjectType=\"Visual C++\"") << wbNEWLINE;
    str << wxT("\tVersion=\"") << ver << wxT("\"") << wbNEWLINE;
    str << wxT("\tName=\"") << rootName << wxT("\"") << wbNEWLINE;

    // TODO
    wxString guid = wxT("{9926C1F5-D07F-43FF-959C-7CD14594951D}");

    str << wxT("\tProjectGUID=\"") << guid << wxT("\">") << wbNEWLINE;
    str << wxT("\t<Platforms>") << wbNEWLINE;
    size_t p;
    for (p = 0; p < platforms.GetCount(); p++)
    {
        str << wxT("\t\t<Platform") << wbNEWLINE;
        str << wxT("\t\t\tName=\"") << platforms[p] << wxT("\"/>") << wbNEWLINE;
    }
    str << wxT("\t</Platforms>") << wbNEWLINE;
    str << wxT("\t<ToolFiles>") << wbNEWLINE;
    str << wxT("\t</ToolFiles>") << wbNEWLINE;
	str << wxT("\t<Configurations>") << wbNEWLINE;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);

        wxString objectPath = wbGET_PROPERTY(wxT("Objects path"));
        if (objectPath.IsEmpty())
            objectPath = wxT(".");
        wxString outputPath = wbGET_PROPERTY(wxT("Output path"));
        if (outputPath.IsEmpty())
            outputPath = wxT(".");
        wxString programRootName = wbGET_PROPERTY(wxT("Executable name")) ;
        FileUtilities::StripExtension(programRootName);
        rootName = programRootName;
        wxString programName = programRootName + wxT(".exe");
        wxString wDir = wbGET_PROPERTY(wxT("wxWidgets location"));
        wxString warningFlags = wbGET_PROPERTY(wxT("Warnings"));
        wxString optFlags = wbGET_PROPERTY(wxT("Optimizations"));
        wxString debugFlags = wbGET_PROPERTY(wxT("Debug flags"));
        wxString linkerFlags = wbGET_PROPERTY(wxT("Linker flags"));
        wxString libs = wbGET_PROPERTY(wxT("Libraries"));
        wxString runtimeLinking = wbGET_PROPERTY(wxT("Runtime linking"));

        // VC++ doesn't like forward slashes in lib path, do others too
        wxString cppInc = wbGET_PROPERTY(wxT("Include path")) + wxT(",") + wbGET_PROPERTY(wxT("Compiler include path"));
        wxString libPath = wbGET_PROPERTY(wxT("Library path")) + wxT(",") + wbGET_PROPERTY(wxT("Compiler lib path"));;
        wxString resPath = wbGET_PROPERTY(wxT("Resource path")) + wxT(",") + wbGET_PROPERTY(wxT("Compiler include path"));;

        cppInc.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));
        libPath.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));
        resPath.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));

        // Needs semicolons
        resPath.Replace(wxT(","), wxT(";"));

        // Preprocessor flags are in space-separated, /D-separated form, so replace with
        // comma-separated, no /D form
        wxString preFlags = wbGET_PROPERTY(wxT("Preprocessor flags"));
        wxString extraFlags = wbGET_PROPERTY(wxT("Extra compile flags"));

        // First replace double-spaces
        preFlags.Replace(wxT("  "), wxT(" "));
        preFlags.Replace(wxT(" "), wxT(","));
        preFlags.Replace(wxT("/D"), wxT(""));

        wxString buildMode = wbGET_PROPERTY(wxT("Build mode"));

	    str << wxT("\t\t<Configuration") << wbNEWLINE;

        str << wxT("\t\t\tName=\"") << configName << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\tOutputDirectory=\"") << outputPath << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\tIntermediateDirectory=\"") << objectPath << wxT("\"") << wbNEWLINE;
		str << wxT("\t\t\tConfigurationType=\"1\"") << wbNEWLINE;
//        str << wxT("\t\t\tInheritedPropertySheets=\"$(VCInstallDir)VCProjectDefaults\\UpgradeFromVC60.vsprops\"") << wbNEWLINE;
		str << wxT("\t\t\tUseOfMFC=\"0\"") << wbNEWLINE;
		str << wxT("\t\t\tATLMinimizesCRunTimeLibraryUsage=\"FALSE\">") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCCLCompilerTool\"") << wbNEWLINE;

        if (IsVersion25(doc) && doc->GetProperty(wxT("Use exceptions")) == wxT("Yes"))
            extraFlags += wxT(" /EHsc");

        str << wxT("\t\t\t\tAdditionalOptions=\"") << extraFlags << wxT("\"") << wbNEWLINE;

        wxString optimizationSwitch = optFlags;
#if 0
        if (buildMode == wxT("Debug"))
            optimizationSwitch = wxT("0");
        else
            optimizationSwitch = wxT("1"); // absent in imported file so "1" is a guess
#endif

        str << wxT("\t\t\t\tOptimization=\"") << optimizationSwitch << wxT("\"") << wbNEWLINE;

        if (buildMode == wxT("Release"))
            str << wxT("\t\t\t\tInlineFunctionExpansion=\"1\"") << wbNEWLINE;

        str << wxT("\t\t\t\tAdditionalIncludeDirectories=\"") << cppInc << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t\tPreprocessorDefinitions=\"") << preFlags << wxT("\"") << wbNEWLINE;

        if (buildMode == wxT("Release"))
            str << wxT("\t\t\t\tStringPooling=\"TRUE\"") << wbNEWLINE;

        if (buildMode == wxT("Debug"))
            str << wxT("\t\t\t\tBasicRuntimeChecks=\"3\"") << wbNEWLINE;

        // TODO

        // 0 = Multithreaded (/MT)
        // 1 = Multithreaded Debug (/MTd)
        // 2 = Multithreaded DLL (/MD)
        // 3 = Multithreaded Debug DLL (/MDd)
        // 4 = Singlethreaded (/ML)
        // 5 = Singlethreaded Debug (/MLd)

        wxString runtimeLibrarySwitch;
        if (buildMode == wxT("Debug"))
        {
            if (runtimeLinking == wxT("Dynamic"))
                runtimeLibrarySwitch = wxT("3");
            else
                runtimeLibrarySwitch = wxT("1");
        }
        else
        {
            if (runtimeLinking == wxT("Dynamic"))
                runtimeLibrarySwitch = wxT("2");
            else
                runtimeLibrarySwitch = wxT("0");
        }

        str << wxT("\t\t\t\tRuntimeLibrary=\"") << runtimeLibrarySwitch << wxT("\"") << wbNEWLINE;

        if (buildMode == wxT("Release"))
            str << wxT("\t\t\t\tEnableFunctionLevelLinking=\"TRUE\"") << wbNEWLINE;

        // TODO
        str << wxT("\t\t\t\tRuntimeTypeInfo=\"TRUE\"") << wbNEWLINE;
        
        str << wxT("\t\t\t\tPrecompiledHeaderFile=\"") << objectPath << wxT("\\") << rootName << wxT(".pch\"") << wbNEWLINE;

        // The trailing slash in AssemberListingLocation and ObjectFile are important, or not all files
        // will be compiled.
        str << wxT("\t\t\t\tAssemblerListingLocation=\"") << objectPath << wxT("/\"") << wbNEWLINE; // needs trailing slash?
        str << wxT("\t\t\t\tObjectFile=\"") << objectPath << wxT("/\"") << wbNEWLINE; // ditto
        str << wxT("\t\t\t\tProgramDataBaseFileName=\"") << objectPath << wxT("\\") << rootName << wxT(".pdb\"") << wbNEWLINE;

        // Hm. We should probably make Warnings an integer for the project.
        wxString warningLevel = wxT("4");
        if (warningFlags == wxT("/W3"))
            warningLevel = wxT("3");
        else if (warningFlags == wxT("/W2"))
            warningLevel = wxT("2");
        else if (warningFlags == wxT("/W1"))
            warningLevel = wxT("1");
        else if (warningFlags == wxT("/W0"))
            warningLevel = wxT("0");

        str << wxT("\t\t\t\tWarningLevel=\"") << warningLevel << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t\tSuppressStartupBanner=\"TRUE\"") << wbNEWLINE;

        if (buildMode == wxT("Debug"))
            str << wxT("\t\t\t\tDebugInformationFormat=\"3\"") << wbNEWLINE;

        str << wxT("\t\t\t\tCompileAs=\"0\"/>") << wbNEWLINE; // what's this?

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCCustomBuildTool\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCXMLDataGeneratorTool\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCManagedResourceCompilerTool\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCLinkerTool\"") << wbNEWLINE;
        str << wxT("\t\t\t\tAdditionalOptions=\"") << ConvertToXML(linkerFlags) << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t\tAdditionalDependencies=\"") << ConvertToXML(libs) << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t\tOutputFile=\"") << outputPath << wxT("\\") << programName << wxT("\"") << wbNEWLINE;

        if (!doc->GetProperties().FindPropertyValueBool(wxT("Generate manifest")))
        {
            str << wxT("\t\t\t\tGenerateManifest=\"false\"") << wbNEWLINE;
        }

        // 0=Default does not disable, it says that a 
        // reasonable configuration (YES/NO) should be used depending on other settings 
        // (ref: http://msdn2.microsoft.com/en-us/library/4khtbfyf.aspx ).  As is clearly 
        // stated, NO (value 1) disables explicitly and YES (value 2) enables explicitly.   0=default (seems to be disable it)
        wxString linkIncrementalSwitch(wxT("0"));
/*
        if (buildMode == wxT("Debug"))
            linkIncrementalSwitch = wxT("2");
        else
            linkIncrementalSwitch = wxT("1");
*/
        str << wxT("\t\t\t\tLinkIncremental=\"") << linkIncrementalSwitch << wxT("\"") << wbNEWLINE;

        str << wxT("\t\t\t\tSuppressStartupBanner=\"TRUE\"") << wbNEWLINE;
        str << wxT("\t\t\t\tAdditionalLibraryDirectories=\"") << libPath << wxT("\"") << wbNEWLINE;

        if (buildMode == wxT("Debug"))
            str << wxT("\t\t\t\tGenerateDebugInformation=\"TRUE\"") << wbNEWLINE;

        wxString ignoreLibs = wbGET_PROPERTY(wxT("Ignore libraries"));
        if (!ignoreLibs.IsEmpty())
            str << wxT("\t\t\t\tIgnoreDefaultLibraryNames=\"") << ignoreLibs << wxT("\"") << wbNEWLINE;

        str << wxT("\t\t\t\tProgramDatabaseFile=\"") << outputPath << wxT("\\") << rootName << wxT(".pdb\"") << wbNEWLINE;

        wxString subsystem;
        if (doc->GetProperty(wxT("GUI mode")) == wxT("Console") || doc->GetProperty(wxT("GUI mode")) == wxT("GUI with console"))
            subsystem = wxT("1"); // console
        else
            subsystem = wxT("2"); // windows

        str << wxT("\t\t\t\tSubSystem=\"") << subsystem << wxT("\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCMIDLTool\"") << wbNEWLINE;
        str << wxT("\t\t\t\tPreprocessorDefinitions=\"") << ConvertToXML(preFlags) << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t\tMkTypLibCompatible=\"TRUE\"") << wbNEWLINE;
        str << wxT("\t\t\t\tSuppressStartupBanner=\"TRUE\"") << wbNEWLINE;
        // TODO
        str << wxT("\t\t\t\tTargetEnvironment=\"1\"") << wbNEWLINE;
        str << wxT("\t\t\t\tTypeLibraryName=\"") << outputPath << wxT("\\") << rootName << wxT(".tlb\"/>") << wbNEWLINE;

        wxString preBuildCommand = wbGET_PROPERTY(wxT("Pre-build command"));
        wxString postBuildCommand = wbGET_PROPERTY(wxT("Post-build command"));
        wxString preLinkCommand = wbGET_PROPERTY(wxT("Pre-link command"));

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCPostBuildEventTool\"") << wbNEWLINE;
        if (!postBuildCommand.IsEmpty())
            str << wxT("\t\t\t\tCommandLine=\"") << ConvertToXML(postBuildCommand) << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCPreBuildEventTool\"") << wbNEWLINE;
        if (!preBuildCommand.IsEmpty())
            str << wxT("\t\t\t\tCommandLine=\"") << ConvertToXML(preBuildCommand) << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCPreLinkEventTool\"") << wbNEWLINE;
        if (!preLinkCommand.IsEmpty())
            str << wxT("\t\t\t\tCommandLine=\"") << ConvertToXML(preLinkCommand) << wxT("\"") << wbNEWLINE;
        str << wxT("\t\t\t/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCALinkTool\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCManifestTool\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCXDCMakeTool\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCBscMakeTool\"") << wbNEWLINE;
        str << wxT("\t\t\t\tSuppressStartupBanner=\"true\"") << wbNEWLINE;
        str << wxT("\t\t\t\tOutputFile=\"") << outputPath << wxT("\\") << rootName << wxT(".bsc") << wxT("\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCFxCopTool\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCAppVerifierTool\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCResourceCompilerTool\"") << wbNEWLINE;
        str << wxT("\t\t\t\tPreprocessorDefinitions=\"") << ConvertToXML(preFlags) << wxT("\"") << wbNEWLINE;
        // TODO 1029 in debug mode? This would appear to be a locale thing.
        str << wxT("\t\t\t\tCulture=\"1033\"") << wbNEWLINE;
        str << wxT("\t\t\t\tAdditionalIncludeDirectories=\"") << resPath << wxT("\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCWebServiceProxyGeneratorTool\"/>") << wbNEWLINE;

        str << wxT("\t\t\t<Tool") << wbNEWLINE;
        str << wxT("\t\t\t\tName=\"VCWebDeploymentTool\"/>") << wbNEWLINE;


	    str << wxT("\t\t</Configuration>") << wbNEWLINE;
        node = node->GetNext();
    }
	
    str << wxT("\t</Configurations>") << wbNEWLINE;
    str << wxT("\t<References>") << wbNEWLINE;
    str << wxT("\t</References>") << wbNEWLINE;
    str << wxT("\t<Files>") << wbNEWLINE;

    // Now write the source files

    wxArrayString cppFiles;
    wxArrayString headerFiles;

    /// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
    GetVisibleCPPFiles(project, cppFiles);
    GetVisibleHeaderFiles(project, headerFiles);

    str << wxT("\t\t<Filter") << wbNEWLINE;
    str << wxT("\t\t\tName=\"Source Files\"") << wbNEWLINE;
    str << wxT("\t\t\tFilter=\"\">") << wbNEWLINE;

    size_t i;
    for (i = 0; i < cppFiles.GetCount(); i++)
    {
        wxString name = MakeRelativeTo(project, cppFiles[i], filename);
        name.Replace(wxT("/"), wxT("\\"));
        str << wxT("\t\t\t<File") << wbNEWLINE;
        str << wxT("\t\t\t\tRelativePath=\"") << name << wxT("\">") << wbNEWLINE;
        str << wxT("\t\t\t</File>") << wbNEWLINE;
    }

    // Resource filename
    rcFilenameSrc.Replace(wxT("/"), wxT("\\"));
    str << wxT("\t\t\t<File") << wbNEWLINE;
    str << wxT("\t\t\t\tRelativePath=\"") << rcFilenameSrc << wxT("\">") << wbNEWLINE;
    str << wxT("\t\t\t</File>") << wbNEWLINE;

    str << wxT("\t\t</Filter>") << wbNEWLINE;

    // Header files
    str << wxT("\t\t<Filter") << wbNEWLINE;
    str << wxT("\t\t\tName=\"Header Files\"") << wbNEWLINE;
    str << wxT("\t\t\tFilter=\"\">") << wbNEWLINE;

    for (i = 0; i < headerFiles.GetCount(); i++)
    {
        wxString name = MakeRelativeTo(project, headerFiles[i], filename);
        name.Replace(wxT("/"), wxT("\\"));
        str << wxT("\t\t\t<File") << wbNEWLINE;
        str << wxT("\t\t\t\tRelativePath=\"") << name << wxT("\">") << wbNEWLINE;
        str << wxT("\t\t\t</File>") << wbNEWLINE;
    }
    str << wxT("\t\t</Filter>") << wbNEWLINE;

    str << wxT("\t</Files>") << wbNEWLINE;

    str << wxT("\t<Globals>") << wbNEWLINE;
    str << wxT("\t</Globals>") << wbNEWLINE;

    str << wxT("</VisualStudioProject>") << wbNEWLINE;

    wxString filenameVCPROJ = filename;
    FileUtilities::StripExtension(filenameVCPROJ);
    filenameVCPROJ += wxT(".vcproj");

    wbWriteText(filenameVCPROJ, str, NULL, actualEncoding);
    
    return true;
}

bool wbConfigDataTemplateVCProject::GenerateMakefileVC10(pmProject* project, wxList& configs, const wxString& filename)
{
    if (configs.GetCount() == 0)
    {
        wxMessageBox(_("Sorry, no configurations available for this compiler."), _("Makefile Generation"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    // wxString compilerVersion = GetCompilerVersion(configs);
    double compilerVersionNumber = GetCompilerVersionNumber(configs);

    // Find the RC file to use
    wxString rcFilename = FindOrCreateRCFile(project);
    wxString rcFilenameSrc = MakeRelativeTo(project, rcFilename, filename);

    wxString projectName = project->GetProjectName();
    wxString defaultConfig;
    wbConfigDataDocument* defaultDoc = GetDefaultConfiguration(configs);
    if (defaultDoc)
    {
        defaultConfig = GetConfigurationName(defaultDoc);
    }

    wxString rootName = wxFileNameFromPath(filename);
    FileUtilities::StripExtension(rootName);

    // First generate the .sln file
    wxString str;

    wxString buildCmd = GetExpandedVariable(defaultDoc, wxT("Project make command"));
    wxChar VStype[16];
    if(buildCmd.Find(wxT("vcbuild.exe")) != wxNOT_FOUND)
        wxStrcpy(VStype, wxT("C++ Express"));
    else
        wxStrcpy(VStype, wxT("Studio"));
    
    wxString VSsolutionHdr;
    
    if (compilerVersionNumber == 10.0)
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 11.00\r\n# Visual %s 2010\r\n"), VStype);
    else if (compilerVersionNumber == 11.0)
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 11.00\r\n# Visual %s 2012\r\n"), VStype);
    else if (compilerVersionNumber == 12.0)
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 12.00\r\n# Visual %s 2013\r\n"), VStype);
    else if (compilerVersionNumber == 14.0) // TODO: CHECK Format Version!!!
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 12.00\r\n# Visual %s 15\r\n"), VStype);
    else if (compilerVersionNumber == 15.0) // TODO: CHECK Format Version!!!
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 12.00\r\n# Visual %s 15\r\n"), VStype);
    else if (compilerVersionNumber == 16.0) // TODO: CHECK Format Version!!!
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 12.00\r\n# Visual %s 16\r\n"), VStype);
    else if (compilerVersionNumber == 17.0) // TODO: CHECK Format Version!!!
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 12.00\r\n# Visual %s 17\r\n"), VStype);
    else if (compilerVersionNumber == 18.0) // TODO: CHECK Format Version!!!
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 12.00\r\n# Visual %s 18\r\n"), VStype);
    else if (compilerVersionNumber == 19.0) // TODO: CHECK Format Version!!!
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version 12.00\r\n# Visual %s 19\r\n"), VStype);
    else
        VSsolutionHdr.Printf(wxT("\r\nMicrosoft Visual Studio Solution File, Format Version ??.00\r\n# Visual %s 14\r\n"), VStype);
    str << VSsolutionHdr;
    
    // TODO: what are the correct numbers?

    wxString projectGuid = wxT("FAE29035-75E4-4F76-BF2D-B3537B0BF9CC");

    str << wxT("Project(\"{8BC9CEB8-8B4A-11D0-8D11-00A0C91BC942}\") = \"") << rootName << wxT("\", \"") << rootName << wxT(".vcxproj\"") << wxT(", \"{") << projectGuid << wxT("}\"") << wbNEWLINE;
    str << wxT("EndProject") << wbNEWLINE;
    
    str << wxT("Global") << wbNEWLINE;
    str << wxT("\tGlobalSection(SolutionConfiguration) = preSolution") << wbNEWLINE;
    int configNo = 0;
    
    wxArrayString platforms;
    
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        if(doc->IsEnabled())
        {
            wxString configName = GetConfigurationName(doc);
            str << wxT("\t\t") << configName << wxT(" = ") << configName << wbNEWLINE;
            configNo ++;
            
            wxString processorType = doc->GetProperty(wxT("Processor type"));
            wxString processorName;
            if (processorType.Contains(wxT("64-bit")))
                processorName = wxT("x64");
            else
                processorName = wxT("Win32");
            
            if (platforms.Index(processorName) == wxNOT_FOUND)
                platforms.Add(processorName);            
        }
        
        node = node->GetNext();
    }
    // TODO: do we need to add GlobalSection(ProjectConfigurationPlatforms) = postSolution section?
    str << wxT("\tEndGlobalSection") << wbNEWLINE;
    str << wxT("EndGlobal") << wbNEWLINE;
    
    wxString filenameSLN = filename;
    FileUtilities::StripExtension(filenameSLN);
    filenameSLN += wxT(".sln");
    
    char fileHdr[4];
    sprintf(fileHdr, "%c%c%c",0xef,0xbb,0xbf);
    
    if (!defaultDoc || defaultDoc->GetProperties().FindPropertyValueBool(wxT("Enable .sln generation")))
    {
        // Have to do this in order to write binary characters, then the UTF-8 text
        wxFile tempFile(filenameSLN, wxFile::write);
        tempFile.Write(fileHdr, 3);
        tempFile.Write(str);
    }

    str.Empty();

    // Now write the .vcproj

    //bool freeVersion = true;

    wxString encoding;
    wxString actualEncoding;

    if (0) // (!freeVersion)
    {
        encoding = wxT("Windows-1252");
        
        actualEncoding = encoding;
        
#ifdef __UNIX__
        // Unix won't like Windows-1252, so ISO-8859-1 should be close enough.
        actualEncoding = wxT("ISO-8859-1");
#endif
    }
    else
    {
        encoding = wxLocale::GetSystemEncodingName();
        
        if (encoding.IsEmpty())
            encoding = wxT("ISO-8859-1");
        
        
#if wxUSE_UNICODE
        encoding = wxT("UTF-8");
#endif
        
        actualEncoding = encoding;
    }

    wxString ver(wxT("10.0"));

    wxString platformTarget = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Full Platform SDK version"));

    str << wxT("<?xml version=\"1.0\" encoding=\"") << encoding << wxT("\"?>") << wbNEWLINE;
    str << wxT("<Project");
    str << wxT(" DefaultTargets=\"Build\"");
#if 0
    // Can't be right, so commenting this out 2021.03.07
    if (compilerVersionNumber == 14.0)
        str << wxT(" ToolsVersion=\"") << wxT("14.0") << wxT("\"");
    else if (compilerVersionNumber == 15.0)
        str << wxT(" ToolsVersion=\"") << wxT("15.0") << wxT("\"");
    else
#endif
        // Is 4.0 in VS 2019
        str << wxT(" ToolsVersion=\"") << wxT("4.0") << wxT("\"");

    str << wxT(" xmlns=\"") << wxT("http://schemas.microsoft.com/developer/msbuild/2003") << wxT("\"");
    str << wxT(">");
    str << wbNEWLINE;
    
    str << wxT("\t<ItemGroup Label=\"ProjectConfigurations\">") << wbNEWLINE;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configOverall = GetConfigurationName(doc);
        wxString configName = configOverall.Before(wxT('|'));
        wxString configPlatform = configOverall.After(wxT('|'));

        str << wxT("\t\t<ProjectConfiguration Include=\"") << configOverall << wxT("\">") << wbNEWLINE;
        str << wxT("\t\t\t<Configuration>") << configName << wxT("</Configuration>") << wbNEWLINE;
        str << wxT("\t\t\t<Platform>") << configPlatform << wxT("</Platform>") << wbNEWLINE;
        str << wxT("\t\t</ProjectConfiguration>") << wbNEWLINE;
        node = node->GetNext();
    }

    str << wxT("\t</ItemGroup>") << wbNEWLINE;

    wxString projectVersion(wxString::Format(wxT("%.1f"), compilerVersionNumber));

    str << wxT("\t<PropertyGroup Label=\"Globals\">") << wbNEWLINE;
    str << wxT("\t\t<VCProjectVersion>") << projectVersion << wxT("</VCProjectVersion>") << wbNEWLINE;
    str << wxT("\t\t<ProjectGuid>{") << projectGuid << wxT("}</ProjectGuid>") << wbNEWLINE;
    str << wxT("\t\t<Keyword>Win32Proj</Keyword>") << wbNEWLINE;

    if (!ver.IsEmpty())
        str << wxT("\t\t<WindowsTargetPlatformVersion>") << ver << wxT("</WindowsTargetPlatformVersion>") << wbNEWLINE;

    str << wxT("\t</PropertyGroup>") << wbNEWLINE;

    str << wxT("\t<Import Project=\"$(VCTargetsPath)\\Microsoft.Cpp.Default.props\" />") << wbNEWLINE;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configOverall = GetConfigurationName(doc);
        wxString configName = configOverall.Before(wxT('|'));
        wxString configPlatform = configOverall.After(wxT('|'));
        wxString buildMode = wbGET_PROPERTY(wxT("Build mode"));

        str << wxT("\t<PropertyGroup Condition=\"'$(Configuration)|$(Platform)'=='") << configOverall << wxT("'\" Label=\"Configuration\">") << wbNEWLINE;
        str << wxT("\t\t<Configuration>") << configName << wxT("</Configuration>") << wbNEWLINE;
        str << wxT("\t\t<ConfigurationType>Application</ConfigurationType>") << wbNEWLINE;

        if (buildMode == wxT("Debug"))
            str << wxT("\t\t<UseDebugLibraries>true</UseDebugLibraries>") << wbNEWLINE;
        else
        {
            str << wxT("\t\t<UseDebugLibraries>false</UseDebugLibraries>") << wbNEWLINE;
            str << wxT("\t\t<WholeProgramOptimization>true</WholeProgramOptimization>") << wbNEWLINE;
        }

        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            str << wxT("\t\t<CharacterSet>Unicode</CharacterSet>") << wbNEWLINE;
        else
            str << wxT("\t\t<CharacterSet>MultiByte</CharacterSet>") << wbNEWLINE;            

        // JACS: assuming OK to move here in VS 10+
        int toolsetVersion = (int)(compilerVersionNumber * 10);
        if (compilerVersionNumber == 15.0)
            toolsetVersion = 141;
        else if (compilerVersionNumber == 16.0)
            toolsetVersion = 142;
        else if (compilerVersionNumber == 17.0)
            toolsetVersion = 143;
        else if (compilerVersionNumber == 18.0)
            toolsetVersion = 145;
        else if (compilerVersionNumber == 19.0)
            toolsetVersion = 146;

        str << wxString::Format(wxT("\t\t<PlatformToolset>v%d</PlatformToolset>"), toolsetVersion) << wbNEWLINE;

        str << wxT("\t</PropertyGroup>") << wbNEWLINE;
        node = node->GetNext();
    }

    str << wxT("\t<Import Project=\"$(VCTargetsPath)\\Microsoft.Cpp.props\" />") << wbNEWLINE;
    str << wxT("\t<ImportGroup Label=\"ExtensionSettings\">") << wbNEWLINE;
    str << wxT("\t</ImportGroup>") << wbNEWLINE;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configOverall = GetConfigurationName(doc);
        wxString configName = configOverall.Before(wxT('|'));
        wxString configPlatform = configOverall.After(wxT('|'));

        str << wxT("\t<ImportGroup Label=\"PropertySheets\" Condition=\"'$(Configuration)|$(Platform)'=='") << configOverall << wxT("'\">") << wbNEWLINE;
        str << wxT("\t\t<Import Project=\"$(UserRootDir)\\Microsoft.Cpp.$(Platform).user.props\" Condition=\"exists('$(UserRootDir)\\Microsoft.Cpp.$(Platform).user.props')\" Label=\"LocalAppDataPlatform\" />") << wbNEWLINE;
        str << wxT("\t</ImportGroup>") << wbNEWLINE;
        node = node->GetNext();
    }

    str << wxT("\t<PropertyGroup Label=\"UserMacros\" />") << wbNEWLINE;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configOverall = GetConfigurationName(doc);
        wxString configName = configOverall.Before(wxT('|'));
        wxString configPlatform = configOverall.After(wxT('|'));
        wxString buildMode = wbGET_PROPERTY(wxT("Build mode"));
        wxString objectPath = wbGET_PROPERTY(wxT("Objects path"));
        if (objectPath.IsEmpty())
            objectPath = wxT(".");
        wxString outputPath = wbGET_PROPERTY(wxT("Output path"));
        if (outputPath.IsEmpty())
            outputPath = wxT(".");

        str << wxT("\t<PropertyGroup Condition=\"'$(Configuration)|$(Platform)'=='") << configOverall << wxT("'\">") << wbNEWLINE;
        if (buildMode == wxT("Debug"))
            str << wxT("\t\t<LinkIncremental>true</LinkIncremental>") << wbNEWLINE;
        else
            str << wxT("\t\t<LinkIncremental>false</LinkIncremental>") << wbNEWLINE;
        // So as not to duplicate it since we have one in wxWidgets
        // 2013-01-07: my projects seem to default to true and the manifest should be embedded
        // rather than kept separate, so making it configurable.
        // The default is true.
        if (!doc->GetProperties().FindPropertyValueBool(wxT("Generate manifest")))
            str << wxT("\t\t<EmbedManifest>false</EmbedManifest>") << wbNEWLINE;

        //str << wxT("\t\t<OutDir>$(SolutionDir)") << outputPath << wxT("\\</OutDir>") << wbNEWLINE;
        //str << wxT("\t\t<IntDir>$(SolutionDir)") << objectPath << wxT("\\</IntDir>") << wbNEWLINE;
        
        // 2014-05-25: user reports that $(SolutionDir) creates invalid project file in VS 2013.
        // Doesn't seem to be present in VS 2010 file either.
        str << wxT("\t\t<OutDir>") << outputPath << wxT("\\</OutDir>") << wbNEWLINE;
        str << wxT("\t\t<IntDir>") << objectPath << wxT("\\</IntDir>") << wbNEWLINE;

        // JACS: moving to above
        //str << wxString::Format(wxT("\t\t<PlatformToolset>v%d</PlatformToolset>"), (int)(compilerVersionNumber * 10)) << wbNEWLINE;

        str << wxT("\t</PropertyGroup>") << wbNEWLINE;
        node = node->GetNext();
    }

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configOverall = GetConfigurationName(doc);
        wxString configName = configOverall.Before(wxT('|'));
        wxString configPlatform = configOverall.After(wxT('|'));
        wxString buildMode = wbGET_PROPERTY(wxT("Build mode"));
        wxString warningFlags = wbGET_PROPERTY(wxT("Warnings"));

        str << wxT("\t<ItemDefinitionGroup Condition=\"'$(Configuration)|$(Platform)'=='") << configOverall << wxT("'\">") << wbNEWLINE;

        str << wxT("\t\t<ClCompile>") << wbNEWLINE;

        // When we have support for PCH, use "Use" value instead of "NotUsing"
        str << wxT("\t\t\t<PrecompiledHeader>NotUsing</PrecompiledHeader>") << wbNEWLINE;

        wxString warningLevel = wxT("4");
        if (warningFlags == wxT("/W3"))
            warningLevel = wxT("3");
        else if (warningFlags == wxT("/W2"))
            warningLevel = wxT("2");
        else if (warningFlags == wxT("/W1"))
            warningLevel = wxT("1");
        else if (warningFlags == wxT("/W0"))
            warningLevel = wxT("0");

        str << wxT("\t\t\t<WarningLevel>Level") << warningLevel << wxT("</WarningLevel>") << wbNEWLINE;

        if (buildMode == wxT("Debug"))
            str << wxT("\t\t\t<Optimization>Disabled</Optimization>") << wbNEWLINE;
        else
        {
            str << wxT("\t\t\t<Optimization>MaxSpeed</Optimization>") << wbNEWLINE;
            str << wxT("\t\t\t<FunctionLevelLinking>true</FunctionLevelLinking>") << wbNEWLINE;
            str << wxT("\t\t\t<IntrinsicFunctions>true</IntrinsicFunctions>") << wbNEWLINE;
        }

        // Preprocessor flags are in space-separated, /D-separated form, so replace with
        // semicolon-separated, no /D form
        wxString preFlags = wbGET_PROPERTY(wxT("Preprocessor flags"));
        wxString extraFlags = wbGET_PROPERTY(wxT("Extra compile flags"));

        // First replace double-spaces
        preFlags.Replace(wxT("  "), wxT(" "));
        preFlags.Replace(wxT(" "), wxT(";"));
        preFlags.Replace(wxT("/D"), wxT(""));

        str << wxT("\t\t\t<PreprocessorDefinitions>") << preFlags << wxT(";%(PreprocessorDefinitions)</PreprocessorDefinitions>") << wbNEWLINE;
        str << wxT("\t\t\t<AdditionalOptions>") << extraFlags << wxT(" %(AdditionalOptions)</AdditionalOptions>") << wbNEWLINE;

        wxString cppInc = wbGET_PROPERTY(wxT("Include path")) + wxT(";") + wbGET_PROPERTY(wxT("Compiler include path"));
        cppInc.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));
        cppInc.Replace(wxT(","), wxT(";"));

        str << wxT("\t\t\t<AdditionalIncludeDirectories>") << cppInc << wxT("</AdditionalIncludeDirectories>") << wbNEWLINE;

        wxString runTimeLibrary;
        if (doc->GetProperty(wxT("Runtime linking")) == wxT("Static"))
        {
            if (buildMode == wxT("Debug"))
                runTimeLibrary = wxT("MultiThreadedDebug");
            else
                runTimeLibrary = wxT("MultiThreaded");
        }
        else
        {
            if (buildMode == wxT("Debug"))
                runTimeLibrary = wxT("MultiThreadedDebugDLL");
            else
                runTimeLibrary = wxT("MultiThreadedDLL");
        }
        if (!runTimeLibrary.IsEmpty())
        {
            str << wxT("\t\t\t<RuntimeLibrary>") << runTimeLibrary << wxT("</RuntimeLibrary>") << wbNEWLINE;
        }

        str << wxT("\t\t</ClCompile>") << wbNEWLINE;

        str << wxT("\t\t<Link>") << wbNEWLINE;

        wxString subsystem;
        if (doc->GetProperty(wxT("GUI mode")) == wxT("Console"))
            subsystem = wxT("Console");
        else
            subsystem = wxT("Windows");

        str << wxT("\t\t\t<SubSystem>") << subsystem << wxT("</SubSystem>") << wbNEWLINE;

        wxString libPath = wbGET_PROPERTY(wxT("Library path")) + wxT(";") + wbGET_PROPERTY(wxT("Compiler lib path"));;
        libPath.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));
        libPath.Replace(wxT(","), wxT(";"));

        wxString linkerFlags = wbGET_PROPERTY(wxT("Linker flags"));
        wxString libs = wbGET_PROPERTY(wxT("Libraries"));
        wxString runtimeLinking = wbGET_PROPERTY(wxT("Runtime linking"));

        libs.Replace(wxT(","), wxT(";"));
        libs.Replace(wxT(" "), wxT(";"));

        if (buildMode == wxT("Debug"))
        {
            str << wxT("\t\t\t<GenerateDebugInformation>true</GenerateDebugInformation>") << wbNEWLINE;
        }
        else
        {
            str << wxT("\t\t\t<GenerateDebugInformation>true</GenerateDebugInformation>") << wbNEWLINE;
            str << wxT("\t\t\t<EnableCOMDATFolding>true</EnableCOMDATFolding>") << wbNEWLINE;
            str << wxT("\t\t\t<OptimizeReferences>true</OptimizeReferences>") << wbNEWLINE;
        }

        str << wxT("\t\t\t<AdditionalLibraryDirectories>") << libPath << wxT("</AdditionalLibraryDirectories>") << wbNEWLINE;

        // wxString standardLibs = wxT("kernel32.lib;user32.lib;gdi32.lib;winspool.lib;comdlg32.lib;advapi32.lib;shell32.lib;ole32.lib;oleaut32.lib;uuid.lib;odbc32.lib;odbccp32.lib");
        if (!libs.IsEmpty())
            libs += wxT(";");

        str << wxT("\t\t\t<AdditionalDependencies>") << libs << wxT("%(AdditionalDependencies)</AdditionalDependencies>") << wbNEWLINE;

        // Default Target: MachineX86
        wxString targetMachine;
        if (doc->GetProperty(wxT("Processor type")).Contains(wxT("64-bit")))
            targetMachine = wxT("MachineX64");
        else
            targetMachine = wxT("MachineX86");

        str << wxT("\t\t\t<TargetMachine>") << targetMachine << wxT("</TargetMachine>") << wbNEWLINE;

        str << wxT("\t\t</Link>") << wbNEWLINE;
    
        str << wxT("\t\t<ResourceCompile>") << wbNEWLINE;

        wxString resPath = wbGET_PROPERTY(wxT("Resource path")) + wxT(",") + wbGET_PROPERTY(wxT("Compiler include path"));;
        resPath.Replace(wxT("$(WXWIN)"), GetExpandedVariable(doc, wxT("wxWidgets location")));
        resPath.Replace(wxT(","), wxT(";"));

        str << wxT("\t\t\t<AdditionalIncludeDirectories>") << resPath << wxT("</AdditionalIncludeDirectories>") << wbNEWLINE;
        str << wxT("\t\t\t<PreprocessorDefinitions>") << preFlags << wxT(";%(PreprocessorDefinitions)</PreprocessorDefinitions>") << wbNEWLINE;
        str << wxT("\t\t</ResourceCompile>") << wbNEWLINE;

        wxString preBuildCommand = wbGET_PROPERTY(wxT("Pre-build command"));
        wxString postBuildCommand = wbGET_PROPERTY(wxT("Post-build command"));
        wxString preLinkCommand = wbGET_PROPERTY(wxT("Pre-link command"));

        if (!preBuildCommand.IsEmpty())
        {
            str << wxT("\t\t<PreBuildEvent>") << wbNEWLINE;
            str << wxT("\t\t\t<Command>") << preBuildCommand << wxT("</Command>") << wbNEWLINE;
            str << wxT("\t\t</PreBuildEvent>") << wbNEWLINE;
        }
        
        if (!preLinkCommand.IsEmpty())
        {
            str << wxT("\t\t<PreLinkEvent>") << wbNEWLINE;
            str << wxT("\t\t\t<Command>") << preLinkCommand << wxT("</Command>") << wbNEWLINE;
            str << wxT("\t\t</PreLinkEvent>") << wbNEWLINE;
        }
        
        if (!postBuildCommand.IsEmpty())
        {
            str << wxT("\t\t<PostBuildEvent>") << wbNEWLINE;
            str << wxT("\t\t\t<Command>") << postBuildCommand << wxT("</Command>") << wbNEWLINE;
            str << wxT("\t\t</PostBuildEvent>") << wbNEWLINE;
        }

        str << wxT("\t</ItemDefinitionGroup>") << wbNEWLINE;
        node = node->GetNext();
    }

    // Now write the source files

    wxArrayString cppFiles;
    wxArrayString headerFiles;

    // Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
    GetVisibleCPPFiles(project, cppFiles);
    GetVisibleHeaderFiles(project, headerFiles);

    // Header files
    str << wxT("\t<ItemGroup>") << wbNEWLINE;
    size_t i;
    for (i = 0; i < headerFiles.GetCount(); i++)
    {
        wxString name = MakeRelativeTo(project, headerFiles[i], filename);
        name.Replace(wxT("/"), wxT("\\"));

        str << wxT("\t\t<ClInclude Include=\"") << name << wxT("\" />") << wbNEWLINE;
    }
    str << wxT("\t</ItemGroup>") << wbNEWLINE;

    // C++ files
    str << wxT("\t<ItemGroup>") << wbNEWLINE;
    for (i = 0; i < cppFiles.GetCount(); i++)
    {
        wxString name = MakeRelativeTo(project, cppFiles[i], filename);
        name.Replace(wxT("/"), wxT("\\"));

        str << wxT("\t\t<ClCompile Include=\"") << name << wxT("\" />") << wbNEWLINE;
    }
    str << wxT("\t</ItemGroup>") << wbNEWLINE;

    // Resource filename
    str << wxT("\t<ItemGroup>") << wbNEWLINE;
    rcFilenameSrc.Replace(wxT("/"), wxT("\\"));
    str << wxT("\t\t<ResourceCompile Include=\"") << rcFilenameSrc << wxT("\" />") << wbNEWLINE;
    str << wxT("\t</ItemGroup>") << wbNEWLINE;

    str << wxT("\t<Import Project=\"$(VCTargetsPath)\\Microsoft.Cpp.targets\" />") << wbNEWLINE;
    str << wxT("\t<ImportGroup Label=\"ExtensionTargets\">") << wbNEWLINE;
    str << wxT("\t</ImportGroup>") << wbNEWLINE;
    str << wxT("</Project>") << wbNEWLINE;

    wxString filenameVCPROJ = filename;
    FileUtilities::StripExtension(filenameVCPROJ);
    filenameVCPROJ += wxT(".vcxproj");

    wbWriteText(filenameVCPROJ, str, NULL, actualEncoding);

    return true;
}

/// Returns extra paths that the template may need
wxArrayString wbConfigDataTemplateVCProject::GetExtraCompilerPathVariableNames() const
{
    wxArrayString arr;
    arr.Add(wxT("MSVC60DIR"));
    arr.Add(wxT("MSVC70DIR"));
    arr.Add(wxT("MSVC71DIR"));
    arr.Add(wxT("MSVC80DIR"));
    // arr.Add(wxT("MSVC80EXPRESSDIR"));
    arr.Add(wxT("MSVC90DIR"));
    // arr.Add(wxT("MSVC90EXPRESSDIR"));
    arr.Add(wxT("MSVC100DIR"));
    arr.Add(wxT("MSVC110DIR"));
    arr.Add(wxT("MSVC120DIR"));
    arr.Add(wxT("MSVC140DIR"));
    arr.Add(wxT("MSVC150DIR"));
    arr.Add(wxT("MSVC160DIR"));
    arr.Add(wxT("MSVC170DIR"));
    return arr;
}

/*!
 * DMC template
 */

IMPLEMENT_CLASS(wbConfigDataTemplateDMC, wbConfigDataTemplate)

wbConfigDataTemplateDMC::wbConfigDataTemplateDMC(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
                          const wxString& typeName, const wxString& defaultExtension):
    wbConfigDataTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension)
{
    SetDescription(_("Compiles using Digital Mars C++. \
Because DMC++ make does not support conditions, each configuration has its own makefile, of the form makefile_&lt;config&gt;.dmc. \
<P>Shared libraries are not yet supported by this template."));
}

wbConfigDataTemplateDMC::~wbConfigDataTemplateDMC()
{
}

/// Checks the path
bool wbConfigDataTemplateDMC::CheckCompilerPath(const wxString& path, wxString& errMsg)
{
    bool success = !path.IsEmpty() && wxDirExists(path) && wxDirExists(path + wxT("\\bin"));
    if (!success)
    {
        if (path.IsEmpty())
            errMsg.Printf(_("The path was empty"));
        else
            errMsg.Printf(_("Could not find %s."), (const wxChar*) path);
    }
    return success;
}

/// Recognise a compiler warning, return true if it is one
bool wbConfigDataTemplateDMC::RecogniseWarning(const wxString& line, bool& trueWarning)
{
    bool success = (line.Find(wxT(": Warning:")) != wxNOT_FOUND);
    trueWarning = success;
    return success;
}

/// Recognise a compiler error, return true if it is one
bool wbConfigDataTemplateDMC::RecogniseError(const wxString& line, bool& trueError)
{
    bool success = (line.Find(wxT(": Error:")) != wxNOT_FOUND ||
            line.Find(wxT(" Error ")) == 0);
    trueError = success;
    return success;
}

/// Parse the given compiler output line
bool wbConfigDataTemplateDMC::ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column)
{
    bool tmp;
    if (!RecogniseWarning(line, tmp) && !RecogniseError(line, tmp))
        return false;

    if (line.Find(wxT(":")) == wxNOT_FOUND)
        return false;

    sourceFile = line.BeforeFirst(wxT('('));

    wxString strLine = line.AfterFirst(wxT('('));
    strLine = strLine.BeforeFirst(wxT(')'));

    lineNo = wxAtoi(strLine);

    // No column
    column = -1;

    return true;
}

bool wbConfigDataTemplateDMC::PopulateProperties(wbConfigDataDocument* doc, int configFlags)
{
    wbConfigDataTemplate::PopulateProperties(doc, configFlags);

    return true;
}

/// Dynamically expand the %AUTO% variable in the given string
bool wbConfigDataTemplateDMC::ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue)
{
    wxString val = inValue;

    // The value of %AUTO%, for each setting
    wxString autoValue ;
    if (name == wxT("Preprocessor flags"))
    {
        autoValue = wxT("-D__WXMSW__");
        if (IsShared(doc))
            autoValue += wxT(" -DWXUSINGDLL");
        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            autoValue += wxT(" -DUNICODE");
    }
    else if (name == wxT("Resource compiler"))
        autoValue = wxT("rcc.exe");
    else if (name == wxT("C++ command"))
        autoValue = wxT("dmc.exe");
    else if (name == wxT("Linker command"))
        autoValue = wxT("link.exe");
    else if (name == wxT("Compiler location"))
        autoValue = wxT("%DMCDIR%");
    else if (name == wxT("Compiler lib path"))
    {
        autoValue += wxT("%Compiler location%\\lib");
    }
    else if (name == wxT("Compiler bin path"))
    {
        autoValue = wxT("%Compiler location%;%Compiler location%\\bin");
    }
    else if (name == wxT("Project makefile"))
    {
        wxString fname = GetExpandedValue(doc, GetMakefileName(doc, false));
        wxString configName = GetConfigurationName(doc);
        FileUtilities::StripExtension(fname);
        fname += wxT("_");
        fname += configName;
        fname += wxT(".dmc");
        autoValue = fname;
    }
    else if (name == wxT("Compiler include path"))
    {
        // No compiler include path required (?)
        // autoValue = outValue + wxT("%Compiler location%\\include");        
    }
    else if (name == wxT("Optimizations"))
    {
        // Put the runtime flags here too
        wxString runtimeFlags = wxT(" -mn"); // Win32
        wxString optFlags;
        wxString rttiFlags = wxT(" -Ar"); // enable RTTI
        wxString exceptionsFlags;

#if 0
        if (doc->GetProperty(wxT("Runtime linking")) == wxT("Dynamic"))
            runtimeFlags += wxT("");
#endif
        if (doc->GetProperty(wxT("Use exceptions")) == wxT("Yes"))
            exceptionsFlags += wxT(" -Ae");

        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            optFlags = wxT(" -o+none");
        else
            optFlags = wxT("");

        autoValue = optFlags + runtimeFlags + rttiFlags + exceptionsFlags;
    }
    else if (name == wxT("Warnings"))
        autoValue = wxT("-w-");
    else if (name == wxT("Debug flags"))
    {
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))        
            autoValue = wxT("-D__WXDEBUG__ -g");
        else
            autoValue = wxT("");
    }
    else if (name == wxT("Library path"))
    {
        // E.g. bcc_lib
        wxString libName = GetLibDirectoryNameWithCFG(IsShared(doc), doc);
        if (IsVersion25(doc))
            autoValue = wxT("%wxWidgets location%\\lib\\") + libName;
        else
            autoValue = wxT("%wxWidgets location%\\lib") ;
    }
    else if (name == wxT("Libraries"))
    {
        wxString modularSuffix;
        wxString monolithicSuffix;
        wxString componentSuffix;

        wxString tkSuffix = NormalizeToolkit(doc->GetProperty(wxT("Toolkit")), true);

        wxString versionSuffix = GetVersionPrefix(GetExpandedVariable(doc, wxT("wxWidgets version")));
        wxString unicodeSuffix;
        wxString debugSuffix;

        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            unicodeSuffix = wxT("u");
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        {
            debugSuffix = wxT("d");
        }

        monolithicSuffix = tkSuffix + versionSuffix + unicodeSuffix + debugSuffix;
        modularSuffix = versionSuffix + unicodeSuffix + debugSuffix;
        componentSuffix = debugSuffix;

        wxString win32Libs = wxT("kernel32.lib \
user32.lib \
gdi32.lib \
comdlg32.lib \
winspool.lib \
winmm.lib \
shell32.lib \
comctl32.lib \
ole32.lib \
oleaut32.lib \
uuid.lib \
rpcrt4.lib \
advapi32.lib \
wsock32.lib");

        wxString libs;

        if (IsVersion25(doc))
        {
            if (doc->GetProperty(wxT("Modularity")) == wxT("Modular"))
            {
                // The order appears to be important to prevent linking errors.
                // Put advanced libs first.

                wxString odbcLib;
                if (!IsVersion(doc, 2, 9, 0))
                {
                    if (doc->GetProperty(wxT("Use ODBC")) == wxT("Yes"))
                        odbcLib = wxT("wxbase%MODSUFFIX%_odbc.lib ");
                }
                wxString glLib;
                if (doc->GetProperty(wxT("Use OpenGL")) == wxT("Yes"))
                    glLib = wxT("wx%MONOSUFFIX%_gl.lib ");
                
                wxArrayString advancedLibs = GetAdvancedLibs(doc);
                wxString extraLibs;
                size_t i;
                for (i = 0; i < advancedLibs.GetCount(); i++)
                {
                    extraLibs << wxT(" ") << wxT("wx%MONOSUFFIX%_") << advancedLibs[i] << wxT(".lib");
                }
                
                libs = extraLibs + wxT(" \
wx%MONOSUFFIX%_core.lib \
wxbase%MODSUFFIX%.lib \
wxtiff%COMPSUFFIX%.lib \
wxjpeg%COMPSUFFIX%.lib \
wxpng%COMPSUFFIX%.lib \
wxzlib%COMPSUFFIX%.lib \
wxregex%UNICODESUFFIX%%COMPSUFFIX%.lib \
wx%MONOSUFFIX%_adv.lib \
wx%MONOSUFFIX%_html.lib \
wx%MONOSUFFIX%_xrc.lib ") + odbcLib + glLib +
wxT("wxbase%MODSUFFIX%_net.lib \
wxbase%MODSUFFIX%_xml.lib \
wxexpat%COMPSUFFIX%.lib ") + win32Libs;
            }
            else
            {
            libs = wxT("\
wx%MONOSUFFIX%.lib \
wxtiff%COMPSUFFIX%.lib \
wxjpeg%COMPSUFFIX%.lib \
wxpng%COMPSUFFIX%.lib \
wxzlib%COMPSUFFIX%.lib \
wxregex%UNICODESUFFIX%%COMPSUFFIX%.lib \
wxexpat%COMPSUFFIX%.lib ") + win32Libs;
            }
        }
        else
        {
            // 2.4.x
            libs = wxT("\
wx%MONOSUFFIX%.lib \
tiff%COMPSUFFIX%.lib \
jpeg%COMPSUFFIX%.lib \
png%COMPSUFFIX%.lib \
zlib%COMPSUFFIX%.lib \
regex%COMPSUFFIX%.lib ") + win32Libs;

            monolithicSuffix = tkSuffix + debugSuffix;
        }
        AddWin32Components(doc, libs, false);

        libs.Replace(wxT("%MODSUFFIX%"), modularSuffix);
        libs.Replace(wxT("%MONOSUFFIX%"), monolithicSuffix);
        libs.Replace(wxT("%COMPSUFFIX%"), componentSuffix);
        libs.Replace(wxT("%UNICODESUFFIX%"), unicodeSuffix);

        autoValue = libs;
    }
    else if (name == wxT("Linker flags"))
    { 
        wxString mode;
        if (doc->GetProperty(wxT("GUI mode")) == wxT("Console"))
            mode = wxT("console");
        else
            mode = wxT("windows");

        autoValue = wxT("/NOLOGO /SILENT /NOI /DELEXECUTABLE /EXETYPE:NT /su:") + mode + wxT(":4.0");
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            autoValue += wxT(" /DEBUG /CODEVIEW");
    }
    else if (name == wxT("wxWidgets build path"))
    {
        if (IsVersion25(doc))
            autoValue = wxT("%wxWidgets location%/build/msw");
        else
            autoValue = wxT("%wxWidgets location%/src/msw");
    }
    else if (name == wxT("Include path") || name == wxT("Resource path"))
    {
        // E.g. gcc_lib
        if (IsVersion25(doc))
        {
            wxString libName = GetLibDirectoryNameWithCFG(IsShared(doc), doc);
            if (!libName.IsEmpty())
                libName = wxT("/") + libName;
            
            autoValue = wxT("$(WXWIN)/include,$(WXWIN)/contrib/include");
            
            if (IsVersion25(doc))
                autoValue += wxT(",$(WXWIN)/lib") + libName + wxT("/%PORT%%UNIV%%UNICODE%%DEBUG%");
            
            wxString portFlag, univFlag, unicodeFlag, debugFlag;
            portFlag = wxT("msw");
            
            if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
                debugFlag = wxT("d");
            
            if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
                unicodeFlag = wxT("u");
            
            if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
                univFlag += wxT("univ");
            
            autoValue.Replace(wxT("%PORT%"), portFlag);
            autoValue.Replace(wxT("%UNIV%"), univFlag);
            autoValue.Replace(wxT("%UNICODE%"), unicodeFlag);
            autoValue.Replace(wxT("%DEBUG%"), debugFlag);
        }
        else
        {
            // 2.4.x
            autoValue = wxT("$(WXWIN)/include,$(WXWIN)/contrib/include,$(WXWIN)/lib/msw");
        }
    }
    else if (name == wxT("wxWidgets makefile"))
    {
        autoValue = GetExpandedValue(doc, GetMakefileName(doc, true));
    }
    else if (name == wxT("PATH variable"))
    {
        // Don't use the compiler path directly from the paths list: the template
        // may need to add e.g. /bin to it (and add other paths).
        wxString compilerPath = GetExpandedVariable(doc, wxT("Compiler bin path"), true);
        autoValue = compilerPath;
    }
    else
    {
        return wbConfigDataTemplate::ExpandVariable(doc, name, inValue, outValue);
    }

    val.Replace(wxT("%AUTO%"), autoValue);

    outValue = val;

    return true;
}

/// Checks that wxWidgets is built for this configuration.
bool wbConfigDataTemplateDMC::CheckFrameworkBuilt(pmProject* WXUNUSED(project), wbConfigDataDocument* doc, wxString& diagnostics)
{
    wxString includeFile = wxT("%wxWidgets location%/lib/") ;
    if (IsVersion25(doc))
    {
        includeFile += GetLibDirectoryNameWithCFG(IsShared(doc), doc) + wxT("/");
        includeFile += wxT("%PORT%%UNIV%%UNICODE%%DEBUG%/wx/setup.h");
    }
    else
    {
        // 2.4.x
        includeFile += wxT("msw/wx/setup.h");
    }
    
    wxString portFlag, univFlag, unicodeFlag, debugFlag;
    portFlag = wxT("msw");
    
    if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        debugFlag = wxT("d");
    
    if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
        unicodeFlag = wxT("u");
    
    if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
        univFlag += wxT("univ");
    
    includeFile.Replace(wxT("%PORT%"), portFlag);
    includeFile.Replace(wxT("%UNIV%"), univFlag);
    includeFile.Replace(wxT("%UNICODE%"), unicodeFlag);
    includeFile.Replace(wxT("%DEBUG%"), debugFlag);
    
    // TODO: must also check libraries, since setup.h can be left lying around.
    
    includeFile = DoVariableSubstitutions(doc, includeFile);

    // Also do environment substitutions
    includeFile = wxExpandEnvVars(includeFile);

    diagnostics.Printf(_("Could not find %s."), (const wxChar*) includeFile);
    
    return wxFileExists(includeFile);
}

// Returns the lib path under %WXWIN%/lib where things are built
wxString wbConfigDataTemplateDMC::GetLibDirectoryName(wbConfigDataDocument* doc, bool isShared)
{
    wxString cpuSuffix = GetCPUSuffix(doc);

    return isShared ? wxString(wxT("dmc") + cpuSuffix + wxT("_dll")) : wxString(wxT("dmc") + cpuSuffix + wxT("_lib"));
}

/// (Re)generate the makefile
bool wbConfigDataTemplateDMC::GenerateMakefile(pmProject* project, wxList& configs, const wxString& filename)
{
    // DMC++'s make doesn't do conditionals, so we generate one makefile per configuration
    if (configs.GetCount() == 0)
    {
        wxMessageBox(_("Sorry, no configurations available for this compiler."), _("Makefile Generation"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }
    
    // Find the RC file to use
    wxString rcFilename = FindOrCreateRCFile(project);
    wxString rcFilenameSrc = MakeRelativeTo(project, rcFilename, filename);
    wxString rcRootFilename = wxFileNameFromPath(rcFilename);
    FileUtilities::StripExtension(rcRootFilename);

    bool generateSourceRules = true;

    bool buildPathsIdentical = true;

    wxObjectList::compatibility_iterator configNode = configs.GetFirst();
    while (configNode)
    {
        wbConfigDataDocument* doc = wxDynamicCast(configNode->GetData(), wbConfigDataDocument);
        if (doc->IsEnabled())
        {
            if (doc->GetProperties().FindPropertyValueBool(wxT("Suppress source rules")))
                generateSourceRules = false;
            
            wxString configName = GetConfigurationName(doc);
            wxString makeFile = GetExpandedVariable(doc, wxT("Project makefile"));
            wxString fname = project->GetProjectFolder() + wxFILE_SEP_PATH + makeFile;
            
            // For now, just regenerate the makefile. Later, use comment blocks.
            wxString str;
            str << wxT("################################################################################") << wbNEWLINE;
            str << wxT("# Makefile generated by DialogBlocks                                           #") << wbNEWLINE;
            str << wxT("#") << wbNEWLINE;
            str << wxT("# Available configuration:") << wbNEWLINE;
            str << wxT("# ") << configName << wxT("") << wbNEWLINE;
            str << wxT("################################################################################") << wbNEWLINE << wbNEWLINE;
            
            
            wxString rootName;
            
            str << wxT("# ") << configName << wbNEWLINE;
            
            wxString objectPath = wbGET_PROPERTY(wxT("Objects path"));
            if (objectPath.IsEmpty())
                objectPath = wxT(".");
            wxString outputPath = wbGET_PROPERTY(wxT("Output path"));
            if (outputPath.IsEmpty())
                outputPath = wxT(".");
            wxString programRootName = wbGET_PROPERTY(wxT("Executable name")) ;
            FileUtilities::StripExtension(programRootName);
            rootName = programRootName;
            
            wxString programName = programRootName + wxT(".exe");
            wxString wDir = wbGET_PROPERTY(wxT("wxWidgets location"));
            
            str << wxT("WXWIN=") << wDir << wbNEWLINE;
            str << wxT("CXX=") << wbGET_PROPERTY(wxT("C++ command")) << wbNEWLINE;
            str << wxT("LINKER=") << wbGET_PROPERTY(wxT("Linker command")) << wbNEWLINE;
            str << wxT("RESCOMP=") << wbGET_PROPERTY(wxT("Resource compiler")) << wbNEWLINE;
            str << wxT("OUTPUTPATH=") << outputPath << wbNEWLINE;
            str << wxT("OBJECTPATH=") << objectPath << wbNEWLINE;
            
            if (outputPath != objectPath)
            {
                buildPathsIdentical = false;
                str << wxT("BUILDPATHS=$(OBJECTPATH) $(OUTPUTPATH)") << wbNEWLINE;
            }
            else
                str << wxT("BUILDPATHS=$(OBJECTPATH)") << wbNEWLINE;
            
            wxString extraFlags = wbGET_PROPERTY(wxT("Extra compile flags"));
            if (!extraFlags.IsEmpty())
                extraFlags = wxString(wxT(" ")) + extraFlags;

            str << wxT("CPPFLAGS=") << wbGET_PROPERTY(wxT("Preprocessor flags")) << extraFlags << wbNEWLINE;
            str << wxT("WARNINGFLAGS=") << wbGET_PROPERTY(wxT("Warnings")) << wbNEWLINE;
            str << wxT("OPTFLAGS=") << wbGET_PROPERTY(wxT("Optimizations")) << wbNEWLINE;
            str << wxT("DEBUGFLAGS=") << wbGET_PROPERTY(wxT("Debug flags")) << wbNEWLINE;
            str << wxT("LINKERFLAGS=") << wbGET_PROPERTY(wxT("Linker flags")) << wbNEWLINE;
            str << wxT("LIBS=") << wbGET_PROPERTY(wxT("Libraries")) << wbNEWLINE;
            str << wxT("CPPINC=") << SplitString(wbGET_PROPERTY(wxT("Include path")), wxT("-I")) << wxT(" ") << SplitString(wbGET_PROPERTY(wxT("Compiler include path")), wxT("-I")) << wbNEWLINE;
            str << wxT("LIBPATH=") << SplitStringSuffix(wbGET_PROPERTY(wxT("Library path")), wxT("\\")) << wxT(" ") << SplitStringSuffix(wbGET_PROPERTY(wxT("Compiler lib path")), wxT("\\")) << wbNEWLINE;
            str << wxT("RESPATH=") << SplitString(wbGET_PROPERTY(wxT("Resource path")), wxT("-I")) << wbNEWLINE;
            str << wxT("PROGRAM=") << programName << wbNEWLINE;
            str << wxT("RCFILEOBJ=") << rcRootFilename << wxT(".res") << wbNEWLINE;
            str << wxT("RCFILESRC=") << rcFilenameSrc << wbNEWLINE;
            str << wxT("EXTRADEPENDENCIES=") << wbGET_PROPERTY(wxT("Extra dependencies")) << wbNEWLINE;
            
            wxArrayString cppFiles;
            wxArrayString objFiles;
            wxString strObjFiles;
            
            /// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
            GetVisibleCPPFiles(project, cppFiles);
            size_t i;
            for (i = 0; i < cppFiles.GetCount(); i++)
            {
                wxString name = cppFiles[i];
                FileUtilities::StripExtension(name);
                name += wxT(".obj");
                
                if (!strObjFiles.IsEmpty())
                    strObjFiles += wxT(" ");
                strObjFiles += wxT("$(OBJECTPATH)\\");
                strObjFiles += wxFileNameFromPath(name);
            }
            str << wxT("OBJECTS=") << strObjFiles ;
            
            
            str << wxT("") << wbNEWLINE;        
            str << wxT("") << wbNEWLINE;
            
            str << wxT("all:\t$(BUILDPATHS) $(OUTPUTPATH)\\$(PROGRAM)") << wbNEWLINE << wbNEWLINE ;
            
            str << wxT("$(OBJECTPATH):") << wbNEWLINE << wxT("\t-if not exist $(OBJECTPATH) mkdir $(OBJECTPATH)") << wbNEWLINE << wbNEWLINE ;
            if (!buildPathsIdentical)
                str << wxT("$(OUTPUTPATH):") << wbNEWLINE << wxT("\t-if not exist $(OUTPUTPATH) mkdir $(OUTPUTPATH)") << wbNEWLINE << wbNEWLINE ;
            
            str << wxT("clean:") << wbNEWLINE ;
            str << wxT("\t-if exist $(OBJECTPATH)\\*.obj del $(OBJECTPATH)\\*.obj") << wbNEWLINE ;
            str << wxT("\t-if exist $(OBJECTPATH)\\*.res del $(OBJECTPATH)\\*.res") << wbNEWLINE ;
            str << wxT("\t-if exist $(OUTPUTPATH)\\$(PROGRAM) del $(OUTPUTPATH)\\$(PROGRAM)") << wbNEWLINE ;
            str << wxT("\t-if exist $(OUTPUTPATH)\\") << rootName << wxT(".map") << wxT(" del $(OUTPUTPATH)\\") << rootName << wxT(".map") << wbNEWLINE ;
            str << wxT("\t-if exist $(OUTPUTPATH)\\") << rootName << wxT(".mapcnf") << wxT(" del $(OUTPUTPATH)\\") << rootName << wxT(".cnd") << wbNEWLINE << wbNEWLINE ;
            
            // Write help target
            str << wxT("help:") << wbNEWLINE;
            str << wxT("\t@echo \"Usage: make -f ") << makeFile << wxT("[all|clean|help]\"") << wbNEWLINE << wbNEWLINE ;
            
            str << wxT("$(OUTPUTPATH)\\$(PROGRAM):\t$(OBJECTS) $(EXTRADEPENDENCIES) $(OBJECTPATH)\\$(RCFILEOBJ)") << wbNEWLINE ;
            str << wxT("\techo $(LINKERFLAGS) $(OBJECTS),$@,$(OBJECTPATH)\\") << programRootName << wxT(".map, $(LIBPATH) $(LIBS),, $(OBJECTPATH)\\$(RCFILEOBJ) > ") << programRootName << wxT(".cnf") << wbNEWLINE ;
            str << wxT("\t$(LINKER) link @") << programRootName << wxT(".cnf") << wbNEWLINE << wbNEWLINE ;
            
            str << wxT("$(OBJECTPATH)\\$(RCFILEOBJ):\t$(RCFILESRC)") << wbNEWLINE ;
            
            str << wxT("\t$(RESCOMP) $** -o$@ $(CPPFLAGS) $(RESPATH) -32 -v-") << wbNEWLINE << wbNEWLINE ;
            
            if (generateSourceRules)
            {
                for (i = 0; i < cppFiles.GetCount(); i++)
                {
                    wxString name = wxFileNameFromPath(cppFiles[i]);
                    wxString cppFile = MakeRelativeTo(project, cppFiles[i], filename);
                    FileUtilities::StripExtension(name);
                    name += wxT(".obj");
                    
                    str << wxT("$(OBJECTPATH)\\") << name << wxT(":\t") << FormatDependencies(project, GetFirstConfigDoc(configs), cppFiles[i], false, filename) << wxT("") << wbNEWLINE;
                    str << wxT("\t$(CXX) -c -o$@ $(CPPFLAGS) $(DEBUGFLAGS) $(OPTFLAGS) $(WARNINGFLAGS) $(CPPINC) ") << cppFile << wbNEWLINE << wbNEWLINE ;
                }
            }
            
            {
                WriteMakefile(project, fname, str);
            }
        }

        configNode = configNode->GetNext();
    }
    
    return true;
}

/*!
 * Watcom C++ template
 */

IMPLEMENT_CLASS(wbConfigDataTemplateWatcom, wbConfigDataTemplate)

wbConfigDataTemplateWatcom::wbConfigDataTemplateWatcom(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
                          const wxString& typeName, const wxString& defaultExtension):
    wbConfigDataTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension)
{
    SetDescription(_("Compiles using Watcom C++.<P>Shared libraries are not yet supported by this template."));
}

wbConfigDataTemplateWatcom::~wbConfigDataTemplateWatcom()
{
}

/// Checks the path
bool wbConfigDataTemplateWatcom::CheckCompilerPath(const wxString& path, wxString& errMsg)
{
    bool success = !path.IsEmpty() && wxDirExists(path) && wxDirExists(path + wxT("\\binw"));
    if (success)
    {
        wxSetEnv(wxT("WATCOM"), path);
    }
    if (!success)
    {
        if (path.IsEmpty())
            errMsg.Printf(_("The path was empty"));
        else
            errMsg.Printf(_("Could not find %s."), (const wxChar*) path);
    }
    return success;
}

/// Recognise a compiler warning, return true if it is one
bool wbConfigDataTemplateWatcom::RecogniseWarning(const wxString& line, bool& trueWarning)
{
    bool success = (line.Find(wxT("Warning!")) == 0);
    trueWarning = success;
    return success;
}

/// Recognise a compiler error, return true if it is one
bool wbConfigDataTemplateWatcom::RecogniseError(const wxString& line, bool& trueError)
{
    bool success = (line.Find(wxT("*** Error(")) == 0 ||
            line.Find(wxT("Error! ")) != wxNOT_FOUND ||
            line.Find(wxT(": undefined symbol ")) != wxNOT_FOUND);
    trueError = success;
    return success;
}

/// Parse the given compiler output line
bool wbConfigDataTemplateWatcom::ParseCompilerOutput(const wxString& line, wxString& sourceFile, int& lineNo, int& column)
{
    bool tmp;
    if (!RecogniseWarning(line, tmp) && !RecogniseError(line, tmp))
        return false;
    
    wxStringTokenizer tokenizer(line, wxT(" :"));
    
    wxString errorOrWarning = tokenizer.GetNextToken();
    wxString errorNumber = tokenizer.GetNextToken();
    wxString fileName = tokenizer.GetNextToken();
    wxString lineNumber = tokenizer.GetNextToken();

    lineNo = wxAtoi(lineNumber);
    sourceFile = fileName;

    // No column
    column = -1;

    return true;
}

bool wbConfigDataTemplateWatcom::PopulateProperties(wbConfigDataDocument* doc, int configFlags)
{
    wbConfigDataTemplate::PopulateProperties(doc, configFlags);

    return true;
}

/// Dynamically expand the %AUTO% variable in the given string
bool wbConfigDataTemplateWatcom::ExpandVariable(wbConfigDataDocument* doc, const wxString& name, const wxString& inValue, wxString& outValue)
{
    wxString val = inValue;

    // The value of %AUTO%, for each setting
    wxString autoValue ;
    if (name == wxT("Preprocessor flags"))
    {
        autoValue = wxT("-d__WXMSW__ -dNOPCH");
        if (IsShared(doc))
            autoValue += wxT(" -dWXUSINGDLL");
        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            autoValue += wxT(" -DUNICODE");
    }
    else if (name == wxT("Resource compiler"))
        autoValue = wxT("wrc.exe");

    else if (name == wxT("C++ command"))
        autoValue = wxT("wpp386.exe -zq");

    else if (name == wxT("Linker command"))
        autoValue = wxT("wlink.exe");

    else if (name == wxT("Compiler location"))
        autoValue = wxT("%WATCOM%");
#if 0 // def __WXDEBUG__
    // TESTING
    else if (name == wxT("Make command"))
        autoValue = wxT("wmake.exe -h"); // suppress header
#else
    else if (name == wxT("Make command"))
        autoValue = wxT("wmake.exe -h -z"); // suppress header and prompts
#endif

    else if (name == wxT("Compiler bin path"))
        autoValue = wxT("%Compiler location%\\binnt;%Compiler location%\\binw");

    else if (name == wxT("Compiler lib path"))
        autoValue = wxT("%Compiler location%\\lib");

    else if (name == wxT("Compiler include path"))
        autoValue = wxT("%Compiler location%\\h;%Compiler location%\\h\\nt");

    else if (name == wxT("Optimizations"))
    {
        // Put the runtime flags here too
        wxString optFlags;
        wxString runtimeFlags;
        wxString exceptionsFlags;
        if (doc->GetProperty(wxT("Runtime linking")) == wxT("Dynamic"))
            runtimeFlags = wxT("-br");

        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
            optFlags = wxT("-ot -ox");
        else
            optFlags = wxT("-od");

        if (doc->GetProperty(wxT("Use exceptions")) == wxT("Yes"))
            exceptionsFlags = wxT("-xs");

        autoValue = optFlags + wxT(" ") + runtimeFlags + wxT(" ") + exceptionsFlags;

        // Multithreaded
        autoValue += wxT(" -bm");
    }
    else if (name == wxT("Warnings"))
        autoValue = wxT("-wcd=549 -wcd=656 -wcd=657");
    else if (name == wxT("Debug flags"))
    {
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))        
            autoValue = wxT("-D__WXDEBUG__ -d2");
        else
            autoValue = wxT("-d0");
    }
    else if (name == wxT("Library path"))
    {
        // E.g. bcc_lib
        wxString libName = GetLibDirectoryNameWithCFG(IsShared(doc), doc);
        if (IsVersion25(doc))
            autoValue = wxT("$(WXWIN)\\lib\\") + libName;
        else
            autoValue = wxT("$(WXWIN)\\lib") ;
    }
    else if (name == wxT("Resource flags"))
        autoValue = wxT("-q -ad -bt=nt -r");
    else if (name == wxT("Libraries"))
    {
        wxString modularSuffix;
        wxString monolithicSuffix;
        wxString componentSuffix;

        wxString tkSuffix = NormalizeToolkit(doc->GetProperty(wxT("Toolkit")), true);

        wxString versionSuffix = GetVersionPrefix(GetExpandedVariable(doc, wxT("wxWidgets version")));
        wxString unicodeSuffix;
        wxString debugSuffix;

        if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
            unicodeSuffix = wxT("u");
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        {
            debugSuffix = wxT("d");
        }

        monolithicSuffix = tkSuffix + versionSuffix + unicodeSuffix + debugSuffix;
        modularSuffix = versionSuffix + unicodeSuffix + debugSuffix;
        componentSuffix = debugSuffix;
        
        wxString libs;

        // The order appears to be important to prevent linking errors.
        // Put advanced libs first.
        if (IsVersion25(doc))
        {
            if (doc->GetProperty(wxT("Modularity")) == wxT("Modular"))
            {
                wxString odbcLib;
                if (!IsVersion(doc, 2, 9, 0))
                {
                    if (doc->GetProperty(wxT("Use ODBC")) == wxT("Yes"))
                        odbcLib = wxT("wxbase%MODSUFFIX%_odbc.lib ");
                }
                
                wxString glLib;
                if (doc->GetProperty(wxT("Use OpenGL")) == wxT("Yes"))
                    glLib = wxT("wx%MONOSUFFIX%_gl.lib ");
                
                wxArrayString advancedLibs = GetAdvancedLibs(doc);
                wxString extraLibs;
                size_t i;
                for (i = 0; i < advancedLibs.GetCount(); i++)
                {
                    extraLibs << wxT(" ") << wxT("wx%MONOSUFFIX%_") << advancedLibs[i] << wxT(".lib");
                }
                
                // The order appears to be important to prevent linking errors.
                // Put advanced libs first.
                libs = extraLibs + wxT(" ") + odbcLib + glLib + wxT("\
wx%MONOSUFFIX%_adv.lib \
wx%MONOSUFFIX%_core.lib \
wxbase%MODSUFFIX%.lib \
wxbase%MODSUFFIX%_net.lib \
wxbase%MODSUFFIX%_xml.lib \
wxtiff%COMPSUFFIX%.lib \
wxjpeg%COMPSUFFIX%.lib \
wxpng%COMPSUFFIX%.lib \
wxzlib%COMPSUFFIX%.lib \
wxregex%UNICODESUFFIX%%COMPSUFFIX%.lib \
wxexpat%COMPSUFFIX%.lib \
kernel32.lib user32.lib gdi32.lib comdlg32.lib winspool.lib winmm.lib shell32.lib comctl32.lib ole32.lib oleaut32.lib uuid.lib rpcrt4.lib advapi32.lib wsock32.lib");
            }
            else
            {
            libs = wxT("\
wx%MONOSUFFIX%.lib \
wxtiff%COMPSUFFIX%.lib \
wxjpeg%COMPSUFFIX%.lib \
wxpng%COMPSUFFIX%.lib \
wxzlib%COMPSUFFIX%.lib \
wxregex%UNICODESUFFIX%%COMPSUFFIX%.lib \
wxexpat%COMPSUFFIX%.lib \
kernel32.lib user32.lib gdi32.lib comdlg32.lib winspool.lib winmm.lib shell32.lib comctl32.lib ole32.lib oleaut32.lib uuid.lib rpcrt4.lib advapi32.lib wsock32.lib");
            }
        }
        else
        {
            // 2.4.x

            libs = wxT("\
wx24%MONOSUFFIX%_bcc.lib \
tiff.lib \
jpeg.lib \
winpng.lib \
zlib.lib \
regex.lib \
kernel32.lib user32.lib gdi32.lib comdlg32.lib winspool.lib winmm.lib shell32.lib comctl32.lib ole32.lib oleaut32.lib uuid.lib rpcrt4.lib advapi32.lib wsock32.lib");
            monolithicSuffix = debugSuffix + wxT("s"); // for static linking
        }

        AddWin32Components(doc, libs, false);

        libs.Replace(wxT("%MODSUFFIX%"), modularSuffix);
        libs.Replace(wxT("%MONOSUFFIX%"), monolithicSuffix);
        libs.Replace(wxT("%COMPSUFFIX%"), componentSuffix);
        libs.Replace(wxT("%UNICODESUFFIX%"), unicodeSuffix);
        autoValue = libs;
    }
    else if (name == wxT("Linker flags"))
    {
        if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))        
            autoValue = wxT("debug all");
        else
            autoValue = wxT("");
    }
    else if (name == wxT("wxWidgets build path"))
    {
        if (IsVersion25(doc))
            autoValue = wxT("%wxWidgets location%/build/msw");
        else
            autoValue = wxT("%wxWidgets location%/src/msw");
    }
    else if (name == wxT("Include path") || name == wxT("Resource path"))
    {
        // E.g. gcc_lib
        if (IsVersion25(doc))
        {
            wxString libName = GetLibDirectoryNameWithCFG(IsShared(doc), doc);
            if (!libName.IsEmpty())
                libName = wxT("/") + libName;
            
            autoValue = wxT("$(WXWIN)/include,$(WXWIN)/contrib/include");
            
            if (IsVersion25(doc))
                autoValue += wxT(",$(WXWIN)/lib") + libName + wxT("/%PORT%%UNIV%%UNICODE%%DEBUG%");
            
            wxString portFlag, univFlag, unicodeFlag, debugFlag;
            portFlag = wxT("msw");
            
            if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
                debugFlag = wxT("d");
            
            if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
                unicodeFlag = wxT("u");
            
            if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
                univFlag += wxT("univ");
            
            autoValue.Replace(wxT("%PORT%"), portFlag);
            autoValue.Replace(wxT("%UNIV%"), univFlag);
            autoValue.Replace(wxT("%UNICODE%"), unicodeFlag);
            autoValue.Replace(wxT("%DEBUG%"), debugFlag);
        }
        else
        {
            // 2.4.x
            autoValue = wxT("$(WXWIN)/include,$(WXWIN)/contrib/include,$(WXWIN)/lib/msw");
        }
    }
    else
    {
        return wbConfigDataTemplate::ExpandVariable(doc, name, inValue, outValue);
    }

    val.Replace(wxT("%AUTO%"), autoValue);

    outValue = val;

    return true;
}

/// Checks that wxWidgets is built for this configuration.
bool wbConfigDataTemplateWatcom::CheckFrameworkBuilt(pmProject* WXUNUSED(project), wbConfigDataDocument* doc, wxString& diagnostics)
{
    wxString includeFile = wxT("%wxWidgets location%/lib/") ;
    if (IsVersion25(doc))
    {
        includeFile += GetLibDirectoryNameWithCFG(IsShared(doc), doc) + wxT("/");
        includeFile += wxT("%PORT%%UNIV%%UNICODE%%DEBUG%/wx/setup.h");
    }
    else
    {
        // 2.4.x
        includeFile += wxT("msw/wx/setup.h");
    }
    
    wxString portFlag, univFlag, unicodeFlag, debugFlag;
    portFlag = wxT("msw");
    
    if (doc->GetProperty(wxT("Build mode")) == wxT("Debug"))
        debugFlag = wxT("d");
    
    if (doc->GetProperty(wxT("Unicode mode")) == wxT("Unicode"))
        unicodeFlag = wxT("u");
    
    if (doc->GetProperty(wxT("Universal mode")) == wxT("Universal"))
        univFlag += wxT("univ");
    
    includeFile.Replace(wxT("%PORT%"), portFlag);
    includeFile.Replace(wxT("%UNIV%"), univFlag);
    includeFile.Replace(wxT("%UNICODE%"), unicodeFlag);
    includeFile.Replace(wxT("%DEBUG%"), debugFlag);
    
    // TODO: must also check libraries, since setup.h can be left lying around.
    
    includeFile = DoVariableSubstitutions(doc, includeFile);

    // Also do environment substitutions
    includeFile = wxExpandEnvVars(includeFile);

    diagnostics.Printf(_("Could not find %s."), (const wxChar*) includeFile);
    
    return wxFileExists(includeFile);
}

// Returns the lib path under %WXWIN%/lib where things are built
wxString wbConfigDataTemplateWatcom::GetLibDirectoryName(wbConfigDataDocument* doc, bool isShared)
{
    wxString cpuSuffix = GetCPUSuffix(doc);

    return isShared ? wxString(wxT("wat") + cpuSuffix + wxT("_dll")) : wxString(wxT("wat") + cpuSuffix + wxT("_lib"));
}

/// (Re)generate the makefile
bool wbConfigDataTemplateWatcom::GenerateMakefile(pmProject* project, wxList& configs, const wxString& filename)
{
    wxString makeFile = wxFileNameFromPath(filename);

     // Find the RC file to use
    wxString rcFilename = FindOrCreateRCFile(project);
    wxString rcFilenameSrc = MakeRelativeTo(project, rcFilename, filename);
    wxString rcRootFilename = wxFileNameFromPath(rcFilename);
    FileUtilities::StripExtension(rcRootFilename);

   // For now, just regenerate the makefile. Later, use comment blocks.
    wxString str;
    str << wxT("################################################################################") << wbNEWLINE;
    str << wxT("# Makefile generated by DialogBlocks                                           #") << wbNEWLINE;
    str << wxT("#") << wbNEWLINE;
    str << wxT("# Available configurations:") << wbNEWLINE;
    wxObjectList::compatibility_iterator node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        if (doc->IsEnabled())
        {
            wxString configName = GetConfigurationName(doc);
            
            str << wxT("# ") << configName << wxT("") << wbNEWLINE;
        }

        node = node->GetNext();
    }
    str << wxT("################################################################################") << wbNEWLINE << wbNEWLINE;

    str << wxT("# Speed up compilation a bit:") << wbNEWLINE;
    str << wxT("!ifdef __LOADDLL__") << wbNEWLINE;
    str << wxT("!  loaddll wcc      wccd") << wbNEWLINE;
    str << wxT("!  loaddll wccaxp   wccdaxp") << wbNEWLINE;
    str << wxT("!  loaddll wcc386   wccd386") << wbNEWLINE;
    str << wxT("!  loaddll wpp      wppdi86") << wbNEWLINE;
    str << wxT("!  loaddll wppaxp   wppdaxp") << wbNEWLINE;
    str << wxT("!  loaddll wpp386   wppd386") << wbNEWLINE;
    str << wxT("!  loaddll wlink    wlink") << wbNEWLINE;
    str << wxT("!  loaddll wlib     wlibd") << wbNEWLINE;
    str << wxT("!endif") << wbNEWLINE << wbNEWLINE;

    if (configs.GetCount() == 0)
    {
        wxMessageBox(_("Sorry, no configurations available for this compiler."), _("Makefile Generation"), wxOK|wxICON_EXCLAMATION, wxTheApp->GetTopWindow());
        return false;
    }

    wxString defaultConfig;
    bool generateSourceRules = true;
    wbConfigDataDocument* defaultDoc = GetDefaultConfiguration(configs);
    if (defaultDoc)
    {
        defaultConfig = GetConfigurationName(defaultDoc);
        if (defaultDoc->GetProperties().FindPropertyValueBool(wxT("Suppress source rules")))
            generateSourceRules = false;
    }
    str << wxT("CONFIG=") << defaultConfig << wxT("") << wbNEWLINE << wbNEWLINE;

    wxString rootName;

    bool buildPathsIdentical = true;

    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);
        
        str << wxT("# ") << configName << wbNEWLINE;

        if (node == configs.GetFirst())
        {
            str << wxT("!if \"$(CONFIG)\" == \"") << configName << wxT("\"") << wbNEWLINE << wbNEWLINE;
        }
        else if (!node->GetNext())
        {
            str << wbNEWLINE<< wxT("!else") << wbNEWLINE;
        }
        else
        {
            str << wbNEWLINE<< wxT("!elseif \"$(CONFIG)\" == \"") << configName << wxT("\"") << wbNEWLINE << wbNEWLINE;
        }        
        
        wxString objectPath = wbGET_PROPERTY(wxT("Objects path"));
        if (objectPath.IsEmpty())
            objectPath = wxT(".");
        wxString outputPath = wbGET_PROPERTY(wxT("Output path"));
        if (outputPath.IsEmpty())
            outputPath = wxT(".");
        wxString programRootName = wbGET_PROPERTY(wxT("Executable name")) ;
        FileUtilities::StripExtension(programRootName);
        rootName = programRootName;

        wxString programName = programRootName + wxT(".exe");
        wxString wDir = wbGET_PROPERTY(wxT("wxWidgets location"));

        // Watcom doesn't like quotation marks
        wxString libPath = SplitString(wbGET_PROPERTY(wxT("Library path")), wxT(";"), false) << SplitString(wbGET_PROPERTY(wxT("Compiler lib path")), wxT(";"), false);
        if (!libPath.IsEmpty() && libPath.GetChar(0) == wxT(';'))
            libPath = libPath.Mid(1);
        
        str << wxT("WXWIN=") << wDir << wxT("") << wbNEWLINE;
        str << wxT("CXX=") << wbGET_PROPERTY(wxT("C++ command")) << wbNEWLINE;
        str << wxT("LINKER=") << wbGET_PROPERTY(wxT("Linker command")) << wbNEWLINE;
        str << wxT("RESCOMP=") << wbGET_PROPERTY(wxT("Resource compiler")) << wbNEWLINE;
        str << wxT("OUTPUTPATH=") << outputPath << wbNEWLINE;
        str << wxT("OBJECTPATH=") << objectPath << wbNEWLINE;
        if (outputPath != objectPath)
        {
            buildPathsIdentical = false;
            str << wxT("BUILDPATHS=$(OBJECTPATH) $(OUTPUTPATH)") << wbNEWLINE;
        }
        else
            str << wxT("BUILDPATHS=$(OBJECTPATH)") << wbNEWLINE;

        wxString extraFlags = wbGET_PROPERTY(wxT("Extra compile flags"));
        if (!extraFlags.IsEmpty())
            extraFlags = wxString(wxT(" ")) + extraFlags;

        str << wxT("CPPFLAGS=") << wbGET_PROPERTY(wxT("Preprocessor flags")) << extraFlags << wbNEWLINE;
        str << wxT("WARNINGFLAGS=") << wbGET_PROPERTY(wxT("Warnings")) << wbNEWLINE;
        str << wxT("OPTFLAGS=") << wbGET_PROPERTY(wxT("Optimizations")) << wbNEWLINE;
        str << wxT("DEBUGFLAGS=") << wbGET_PROPERTY(wxT("Debug flags")) << wbNEWLINE;
        str << wxT("LINKERFLAGS=") << wbGET_PROPERTY(wxT("Linker flags")) << wbNEWLINE;
        str << wxT("LIBS=") << wbGET_PROPERTY(wxT("Libraries")) << wxT("") << wbNEWLINE;
        str << wxT("CPPINC=") << SplitString(wbGET_PROPERTY(wxT("Include path")), wxT("-i=")) << wxT(" ") << SplitString(wbGET_PROPERTY(wxT("Compiler include path")), wxT("-i=")) << wxT("") << wbNEWLINE;
        str << wxT("LIBPATH=") << libPath << wbNEWLINE;
        str << wxT("RESPATH=") << GetExpandedVariable(doc, wxT("Resource flags")) + wxT(" ") + SplitString(wbGET_PROPERTY(wxT("Resource path")), wxT("-i=")) << wxT(" ") << SplitString(wbGET_PROPERTY(wxT("Compiler include path")), wxT("-i=")) << wbNEWLINE;
        str << wxT("PROGRAM=") << programName << wbNEWLINE;
        str << wxT("RCFILEOBJ=") << rcRootFilename << wxT(".res") << wbNEWLINE;
        str << wxT("RCFILESRC=") << rcFilenameSrc << wbNEWLINE;
        str << wxT("EXTRADEPENDENCIES=") << wbGET_PROPERTY(wxT("Extra dependencies")) << wbNEWLINE;
        
        node = node->GetNext();

        if (!node)
            str << wxT("!endif") << wbNEWLINE << wbNEWLINE;
    }    

    wxArrayString cppFiles;
    wxArrayString objFiles;
    wxString strObjFiles;

    /// Finds all visible C++ filenames (in the future, we might have a property to hide it from compilation)
    GetVisibleCPPFiles(project, cppFiles);
    size_t i;
    for (i = 0; i < cppFiles.GetCount(); i++)
    {
        wxString name = cppFiles[i];
        FileUtilities::StripExtension(name);
        name += wxT(".obj");

        if (!strObjFiles.IsEmpty())
            strObjFiles += wxT(" ");
        strObjFiles += wxT("$(OBJECTPATH)\\");
        strObjFiles += wxFileNameFromPath(name);
    }
    str << wxT("OBJECTS=") << strObjFiles ;
    
    
    str << wxT("") << wbNEWLINE;
    str << wxT("") << wbNEWLINE;

    str << wxT("all:\t$(BUILDPATHS) $(OUTPUTPATH)\\$(PROGRAM)") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OBJECTPATH):") << wbNEWLINE << wxT("\t-if not exist $(OBJECTPATH) mkdir $(OBJECTPATH)") << wbNEWLINE << wbNEWLINE ;
    if (!buildPathsIdentical)
        str << wxT("$(OUTPUTPATH):") << wbNEWLINE << wxT("\t-if not exist $(OUTPUTPATH) mkdir $(OUTPUTPATH)") << wbNEWLINE << wbNEWLINE ;

    str << wxT("clean: .SYMBOLIC") << wbNEWLINE ;
    str << wxT("\t-if exist $(OBJECTPATH)\\*.obj del $(OBJECTPATH)\\*.obj") << wbNEWLINE ;
    str << wxT("\t-if exist $(OBJECTPATH)\\*.res del $(OBJECTPATH)\\*.res") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\$(PROGRAM) del $(OUTPUTPATH)\\$(PROGRAM)") << wbNEWLINE ;
    str << wxT("\t-if exist $(OBJECTPATH)\\") << rootName << wxT(".lbc") << wxT(" del $(OBJECTPATH)\\") << rootName << wxT(".lbc") << wxT("") << wbNEWLINE ;
    str << wxT("\t-if exist $(OUTPUTPATH)\\") << rootName << wxT(".ilk") << wxT(" del $(OUTPUTPATH)\\") << rootName << wxT(".ilk") << wxT("") << wbNEWLINE << wbNEWLINE ;

    // Write help target
    str << wxT("help: .SYMBOLIC") << wbNEWLINE;
    str << wxT("\t@echo \"Usage: wmake -f ") << makeFile << wxT(" CONFIG=[");
    node = configs.GetFirst();
    while (node)
    {
        wbConfigDataDocument* doc = wxDynamicCast(node->GetData(), wbConfigDataDocument);
        wxString configName = GetConfigurationName(doc);

        str << configName ;
        node = node->GetNext();

        if (node)
            str << wxT("|");
    }
    str << wxT("] [all|clean|help]\"") << wbNEWLINE << wbNEWLINE ;

#if 0
    str << wxT("\tlink /OUT:$@ $(LIBPATH) $(LINKERFLAGS) @<<") << wbNEWLINE ;
    str << wxT("\t$(OBJECTS) $(LIBS)") << wbNEWLINE << wxT("<<") << wbNEWLINE << wbNEWLINE ;
#endif
    str << wxT("$(OUTPUTPATH)\\$(PROGRAM):\t$(OBJECTS) $(EXTRADEPENDENCIES) $(OBJECTPATH)\\$(RCFILEOBJ)") << wbNEWLINE ;
    str << wxT("	@%create $(OBJECTPATH)\\") << rootName << wxT(".lbc") << wbNEWLINE ;
    str << wxT("	@%append $(OBJECTPATH)\\") << rootName << wxT(".lbc option quiet") << wbNEWLINE ;
    str << wxT("	@%append $(OBJECTPATH)\\") << rootName << wxT(".lbc name $^@") << wbNEWLINE ;
    str << wxT("	@%append $(OBJECTPATH)\\") << rootName << wxT(".lbc option caseexact") << wbNEWLINE ;
    str << wxT("	@%append $(OBJECTPATH)\\") << rootName << wxT(".lbc $(LINKERFLAGS) libpath $(LIBPATH) system nt_win ref '_WinMain@16'") << wbNEWLINE ;
    str << wxT("	@for %i in ($(OBJECTS)) do @%append $(OUTPUTPATH)\\") << rootName << wxT(".lbc file %i") << wbNEWLINE ;
    str << wxT("	@for %i in ( $(LIBS) ) do @%append $(OUTPUTPATH)\\") << rootName << wxT(".lbc library %i") << wbNEWLINE ;
    str << wxT("	@%append $(OBJECTPATH)\\") << rootName << wxT(".lbc option resource=$(OBJECTPATH)\\") << rootName << wxT(".res") << wbNEWLINE ;
    str << wxT("	$(LINKER) @$(OBJECTPATH)\\") << rootName << wxT(".lbc") << wbNEWLINE << wbNEWLINE ;

    str << wxT("$(OBJECTPATH)\\$(RCFILEOBJ): .AUTODEPEND \t$(RCFILESRC)") << wbNEWLINE ;
    str << wxT("\t$(RESCOMP) -fo$^@ $(CPPFLAGS) $(RESPATH) $<") << wbNEWLINE << wbNEWLINE ;

    if (generateSourceRules)
    {
        for (i = 0; i < cppFiles.GetCount(); i++)
        {
            wxString name = wxFileNameFromPath(cppFiles[i]);
            wxString cppFile = MakeRelativeTo(project, cppFiles[i], filename);
            FileUtilities::StripExtension(name);
            name += wxT(".obj");
            
            str << wxT("$(OBJECTPATH)\\") << name << wxT(":\t .AUTODEPEND ") << FormatDependencies(project, GetFirstConfigDoc(configs), cppFiles[i], false, filename) << wbNEWLINE;
            str << wxT("\t$(CXX) -Fo$^@ $(CPPFLAGS) $(DEBUGFLAGS) $(OPTFLAGS) $(WARNINGFLAGS) $(CPPINC) ") << cppFile << wbNEWLINE << wbNEWLINE ;
        }
    }

    {
        WriteMakefile(project, filename, str);
    }

    return true;
}

/*!
 * wbConfigInfoDialog type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbConfigInfoDialog, wxDialog )

/*!
 * wbConfigInfoDialog event table definition
 */

BEGIN_EVENT_TABLE( wbConfigInfoDialog, wxDialog )
END_EVENT_TABLE()

/*!
 * wbConfigInfoDialog constructors
 */

wbConfigInfoDialog::wbConfigInfoDialog( )
{
}

wbConfigInfoDialog::wbConfigInfoDialog( wbConfigDataTemplate* templ, wbConfigDataDocument* doc, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    Create(templ, doc, parent, id, caption, pos, size, style);
}

/*!
 * wbConfigInfoDialog creator
 */

bool wbConfigInfoDialog::Create( wbConfigDataTemplate* templ, wbConfigDataDocument* doc, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_templ = templ;
    m_doc = doc;

    SetExtraStyle(GetExtraStyle()|wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    GetSizer()->Fit(this);
    GetSizer()->SetSizeHints(this);
    Centre();


    return TRUE;
}

/*!
 * Control creation for wbConfigInfoDialog
 */

void wbConfigInfoDialog::CreateControls()
{    
    wbConfigInfoDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxEXPAND|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, ID_COMPILER_INFO_LABEL, _("Information about "), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL|wxADJUST_MINSIZE, 5);

    itemBoxSizer3->Add(5, 5, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxHtmlWindow* itemHtmlWindow6 = new wxHtmlWindow( itemDialog1, ID_COMPILER_INFO_HTMLWINDOW, wxDefaultPosition, wxSize(640, 400), wxHW_SCROLLBAR_AUTO|wxSUNKEN_BORDER|wxHSCROLL|wxVSCROLL );
    itemBoxSizer3->Add(itemHtmlWindow6, 1, wxEXPAND|wxALL, 5);

    wxButton* itemButton7 = new wxButton( itemDialog1, wxID_CANCEL, _("&Close"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemButton7, 0, wxALIGN_RIGHT|wxALL, 5);

    itemHtmlWindow6->SetStandardFonts();
    itemHtmlWindow6->SetPage(m_templ->GetFullDescription(m_doc));

    wxString name;
    if (m_doc)
        name = m_doc->GetName();
    else
        name = m_templ->GetDisplayName();
    
    itemStaticText4->SetLabel(wxString(wxT("Information about ")) + name);
}

/*!
 * Should we show tooltips?
 */

bool wbConfigInfoDialog::ShowToolTips()
{
    return wbUseToolTips();
}

/*!
 * Permutations
 */

/// Apply permutation to the given config
void wbConfigPermutation::ApplyToConfiguration(wbConfigDataDocument* doc)
{
    size_t i;
    for (i = 0; i < m_settings.GetCount(); i++)
    {
        wbProperty* prop = m_settings.GetNth(i);
        wbProperty* existingProp = doc->GetProperties().FindProperty(prop->GetName());
        wxASSERT(existingProp != NULL);
        if (existingProp)
        {
            existingProp->SetValue(prop->GetValue());
        }
    }
}

/// Add standard permutations to the given list
void wbConfigPermutations::InitPermutations()
{
    wbConfigPermutation* perm = new wbConfigPermutation(wxT("Debug"), _("Debug, statically linked, ANSI."));
    AddPermutation(perm);
    perm->AddSetting(wxT("Build mode"), wxT("Debug"));
    perm->AddSetting(wxT("Shared mode"), wxT("Static"));
    perm->AddSetting(wxT("Unicode mode"), wxT("ANSI"));

    perm = new wbConfigPermutation(wxT("Release"), _("Release, statically linked, ANSI."));
    AddPermutation(perm);
    perm->AddSetting(wxT("Build mode"), wxT("Release"));
    perm->AddSetting(wxT("Shared mode"), wxT("Static"));
    perm->AddSetting(wxT("Unicode mode"), wxT("ANSI"));

    perm = new wbConfigPermutation(wxT("Unicode Debug"), _("Debug, statically linked, Unicode."));
    AddPermutation(perm);
    perm->AddSetting(wxT("Build mode"), wxT("Debug"));
    perm->AddSetting(wxT("Shared mode"), wxT("Static"));
    perm->AddSetting(wxT("Unicode mode"), wxT("Unicode"));

    perm = new wbConfigPermutation(wxT("Unicode Release"), _("Release, statically linked, Unicode."));
    AddPermutation(perm);
    perm->AddSetting(wxT("Build mode"), wxT("Release"));
    perm->AddSetting(wxT("Shared mode"), wxT("Static"));
    perm->AddSetting(wxT("Unicode mode"), wxT("Unicode"));
}


/// Find permutation
wbConfigPermutation* wbConfigPermutations::FindPermutation(const wxString& name)
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wbConfigPermutation* perm = GetPermutation(i);
        if (perm->GetName() == name)
            return perm;
    }
    return NULL;
}

/*!
 * wbTask describes a task to be done after the current process has finished.
 */

IMPLEMENT_CLASS(wbTask, wxObject)

bool wbTask::RunTask()
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

    if (m_task == wbTASK_BUILD_PROJECT)
    {
        dialogModule->BuildProject();
    }
    else if (m_task == wbTASK_RUN_PROJECT)
    {
        dialogModule->RunProject();
    }
    return true;
}

/*!
 * wbTasks keeps track of a list of tasks to be done, e.g.
 * run a project after compiling.
 */

IMPLEMENT_CLASS(wbTasks, wxObject)

/// Add a task
void wbTasks::AddTask(wbTask* task)
{
    m_tasks.Append(task);
}

/// Execute and then remove task
bool wbTasks::DoNextTask()
{
    wxObjectList::compatibility_iterator node = m_tasks.GetFirst();
    if (node)
    {
        wbTask* task = (wbTask*) node->GetData();
        task->RunTask();
        m_tasks.DeleteObject(task);
        delete task;
        return true;
    }
    return false;
}

/// Any more tasks pending?
bool wbTasks::MoreTasks()
{
    return m_tasks.GetCount() > 0 ;
}

/*!
 * wbSetupChecker allows DialogBlocks to check or change wxWidgets setup.h
 * settings.
 */

IMPLEMENT_CLASS(wbSetupChecker, wxObject)

void wbSetupChecker::Init()
{
    m_textFile = NULL;
    m_changed = false;

    // Don't need this since it is set automatically
    // AddSettingName(wxT("Unicode mode"), wxT("wxUSE_UNICODE"), wxT("Unicode"));
    
    AddSettingName(wxT("Use exceptions"), wxT("wxUSE_EXCEPTIONS"));
    AddSettingName(wxT("Use ODBC"), wxT("wxUSE_ODBC"));
    AddSettingName(wxT("Use XRC"), wxT("wxUSE_XRC"));
    AddSettingName(wxT("Use OpenGL"), wxT("wxUSE_GLCANVAS"));
    AddSettingName(wxT("Use wxMediaCtrl"), wxT("wxUSE_MEDIACTRL"));
    AddSettingName(wxT("Use wxRichTextCtrl"), wxT("wxUSE_RICHTEXT"));
    AddSettingName(wxT("Use wxHTML"), wxT("wxUSE_HTML"));
    AddSettingName(wxT("Use wxPropertyGrid"), wxT("wxUSE_PROPGRID"));
    AddSettingName(wxT("Use wxSTC"), wxT("wxUSE_STC"));
    AddSettingName(wxT("Use wxAUI"), wxT("wxUSE_AUI"));
    AddSettingName(wxT("Use wxRibbonControl"), wxT("wxUSE_RIBBON"));

    // Not yet supported by DB
#if 0
    AddSettingName(wxT("Use debug context"), wxT("wxUSE_DEBUG_CONTEXT"));
    AddSettingName(wxT("Use memory tracing"), wxT("wxUSE_MEMORY_TRACING"));
    AddSettingName(wxT("Use global new and delete"), wxT("wxUSE_GLOBAL_MEMORY_OPERATORS"));
    AddSettingName(wxT("Use debug new always"), wxT("wxUSE_DEBUG_NEW_ALWAYS"));

    // Etc.
    AddSettingName(wxT("Use "), wxT("wxUSE_"));
#endif
}

/// Clear
void wbSetupChecker::Clear()
{
    if (m_textFile)
        delete m_textFile;
    m_textFile = NULL;
}

/// Load file
bool wbSetupChecker::LoadFile(const wxString& filename)
{
    Clear();

    m_filename = filename;
    m_textFile = new wxTextFile;
    if (!wxFileExists(filename) || !m_textFile->Open(filename))
    {
        delete m_textFile;
        m_textFile = NULL;
        return false;
    }
    return true;
}

/// Save changes if necessary
bool wbSetupChecker::SaveFile()
{
    if (m_textFile && m_changed)
        return m_textFile->Write();
    else
        return false;
}

/// Check/change single setting. Returns false if the setting in setup.h is present
/// but is different from 'value'.
bool wbSetupChecker::CheckSetting(const wxString& configName, const wxString& setupName, int value, bool changeSetting)
{
    if (!m_textFile)
        return true;

    size_t i;
    for (i = 0; i < m_textFile->GetLineCount(); i++)
    {
        wxString line = (*m_textFile)[i];
        if (line.Find(wxT("#define")) != wxNOT_FOUND)
        {
            line.Trim(false);
            wxStringTokenizer tkz(line, wxT(" \t"));
            wxString defineToken = tkz.GetNextToken();
            wxString nameToken = tkz.GetNextToken();
            wxString valueToken = tkz.GetNextToken();

            if (nameToken == setupName)
            {
                int existingValue = wxAtoi(valueToken);
                if (existingValue != value)
                {
                    if (changeSetting)
                    {
                        wxString str;
                        str.Printf(wxT("#define %s %d"), (const wxChar*) nameToken, value);
                        (*m_textFile)[i] = str;
                    }
                    return false;
                }
            }
        }
    }
    return true;
}

/// Check config settings, changing if change is true
bool wbSetupChecker::CheckSettings(wbConfigDataDocument* doc, wxString& msg, bool changeSettings)
{
    size_t n = (size_t) m_configSettingNames.GetCount();
    size_t i;

    int noChanges = 0;

    for (i = 0; i < n; i++)
    {
        wxString configName = m_configSettingNames[i];
        wxString setupName = m_setupSettingNames[i];
        wxString trueValueName = m_configSettingValues[i];

        wbProperty* prop = doc->GetProperties().FindProperty(configName);
        if (prop)
        {
            wxString strValue = prop->GetValue();
            
            int value = strValue == trueValueName;
            wxString zeroOneValue ;
            zeroOneValue.Printf(wxT("%d"), value);
            
            if (!CheckSetting(configName, setupName, value, changeSettings))
            {
                // Return message indicating what setup.h setting will be changed
                // to e.g. wxUSE_ODBC = 1
                msg += setupName;
                msg += wxT(" = ");
                msg += zeroOneValue;
                msg += wxT("\n");

                noChanges ++;
            }
        }
    }

    m_changed = changeSettings && (noChanges > 0);
    
    return (noChanges > 0);
}

/// Add mapping between config name and #define name
void wbSetupChecker::AddSettingName(const wxString& configName, const wxString& setupName, const wxString& trueValue)
{
    m_configSettingNames.Add(configName);
    m_setupSettingNames.Add(setupName);
    m_configSettingValues.Add(trueValue);
}

/*!
 * wbVersionChecker allows DialogBlocks to check the wxWidgets version against
 * the given configuration.
 */

IMPLEMENT_CLASS(wbVersionChecker, wxObject)

void wbVersionChecker::Init()
{
    m_ok = false;
    m_majorVersion = 0;
    m_minorVersion = 0;
    m_releaseNumber = 0;
    m_subreleaseNumber = 0;
}

/// Clear
void wbVersionChecker::Clear()
{
}

/// Read version
bool wbVersionChecker::ReadVersion(const wxString& filename)
{
    if (wxFileExists(filename))
    {
        wxTextFile textFile;
        if (textFile.Open(filename))
        {
            size_t i;
            for (i = 0; i < textFile.GetLineCount(); i++)
            {
                wxString line = textFile[i];
                if (line.Find(wxT("#define")) != wxNOT_FOUND)
                {
                    line.Trim(false);
                    wxStringTokenizer tkz(line, wxT(" \t"));
                    wxString defineToken = tkz.GetNextToken();
                    wxString nameToken = tkz.GetNextToken();
                    wxString valueToken = tkz.GetNextToken();
                    int value = wxAtoi(valueToken);
                    
                    if (nameToken == wxT("wxMAJOR_VERSION"))
                        m_majorVersion = value;
                    if (nameToken == wxT("wxMINOR_VERSION"))
                        m_minorVersion = value;
                    if (nameToken == wxT("wxRELEASE_NUMBER"))
                        m_releaseNumber = value;
                    if (nameToken == wxT("wxSUBRELEASE_NUMBER"))
                        m_subreleaseNumber = value;
                }
            }
            if (m_majorVersion > 0)
            {
                m_ok = true;
                m_actualVersion.Printf(wxT("%d.%d.%d"), m_majorVersion, m_minorVersion, m_releaseNumber);
            }
        }
    }
    return m_ok;
}

/// Check version against configuration. If couldn't find version, silently fails. If
/// the user cancelled the build, returns false.
bool wbVersionChecker::CheckVersion(wbConfigDataTemplate* templ, wbConfigDataDocument* doc, wbDialogModuleClientData* clientData, bool& versionsMatched)
{
    if (!m_ok)
    {
        versionsMatched = false;
        return true;
    }

    wbProperty* prop = doc->GetProperties().FindProperty(wxT("wxWidgets version"));
    wxString propValue = prop->GetValue();
    bool isAuto = (propValue == wxT("%AUTO%") || propValue == wxT("%WXVERSION%"));

    wxString versionStr = templ->GetExpandedVariable(doc, wxT("wxWidgets version"), true);

    // Only check major and minor version
    // Parse the version. Should be in the form a.b.c
    long majorVersion, minorVersion, releaseNumber;
    if (versionStr.IsEmpty() || versionStr == wxT("<Any>"))
    {
        versionStr = pmGetProjectManager().GetConfigValueString(wxT("General/DefaultFrameworkVersion"));
        if (versionStr.IsEmpty() || versionStr == wxT("<Any>"))
            versionStr = wbDEFAULT_WX_VERSION;
    }

    // Initialize integers by parsing the default version, just in case
    wbParseVersion(wbDEFAULT_WX_VERSION, majorVersion, minorVersion, releaseNumber);

    wbParseVersion(versionStr, majorVersion, minorVersion, releaseNumber);

    if (majorVersion != m_majorVersion || minorVersion != m_minorVersion)
    {
        wxString msg;
        msg.Printf(_("A wxWidgets version mismatch has been detected between project settings and actual distribution.\n\n\
Project: %s      wxWidgets: %s\n\n\
DialogBlocks can change the settings to match the wxWidgets distribution you're using.\n\
Would you like to change the global wxWidgets version, as defined in the C++ Generation\n\
settings panel, or the current configuration setting?"), versionStr.c_str(), m_actualVersion.c_str());
        if (!isAuto)
        {
            msg << wxT("\n\n");
            msg << _("Recommendation: the configuration has overridden the global version, which means you probably want\nto change this configuration only.");
        }
        else
        {
            msg << wxT("\n\n");
            msg << _("Recommendation: change the global wxWidgets version setting so all projects and\nconfigurations use this version.");
        }

        msg += wxT("\n\n");
        msg += _("Press Cancel to stop the build.");

        wbVersionConflictDialog dlg(msg, wxTheApp->GetTopWindow());
        int ans = dlg.ShowModal();

        if (ans == wxID_CANCEL)
            return false;

        bool changeConfigVersion = dlg.ChangeConfigVersion();

        ChangeVersion(templ, doc, clientData, changeConfigVersion);

        versionsMatched = false;
        return true;
    }

    versionsMatched = true;
    return true;
}

/// Changes the configuration or global version setting to match the found version
bool wbVersionChecker::ChangeVersion(wbConfigDataTemplate* templ, wbConfigDataDocument* doc, wbDialogModuleClientData* clientData, bool changeConfigVersion)
{
    // If we're changing the version, we need to rebuild the makefiles
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

    if (changeConfigVersion)
    {
        wbProperty* prop = doc->GetProperties().FindProperty(wxT("wxWidgets version"));
        prop->SetValue(m_actualVersion);
        doc->SetModified(true);
        doc->GetProject()->SetModified(true);
        dialogModule->SetMakefileDirty(doc->GetProject(), doc, true, true);
    }
    else
    {
        clientData->m_targetVersion = m_actualVersion;
        doc->GetProject()->SetModified(true);

        // Make all configurations in the project dirty, not just this one or related ones.
        dialogModule->SetMakefileDirty(doc->GetProject(), NULL, true, true);
    }
    return true;
}


/*!
 * wbToolDetector helps DialogBlocks find tools such as VC++
 */

IMPLEMENT_CLASS(wbToolDetector, wxObject)

/// Find VC++ installation directory
wxString wbToolDetector::FindVCInstallationDirectory(int* compilerVersion)
{
    wxArrayInt possibleVersions;
    possibleVersions.Add(170);
    possibleVersions.Add(160);
    possibleVersions.Add(150);
    possibleVersions.Add(140);
    possibleVersions.Add(120);
    possibleVersions.Add(110);
    possibleVersions.Add(100);
    possibleVersions.Add(90);
    possibleVersions.Add(80);
    possibleVersions.Add(71);
    possibleVersions.Add(70);
    possibleVersions.Add(60);

    size_t i;
    for (i = 0; i < possibleVersions.GetCount(); i++)
    {
        wxString path = FindVCInstallationDirectoryForVersion(possibleVersions[i]);
        if (!path.IsEmpty())
        {
            *compilerVersion = possibleVersions[i];
            return path;
        }
    }

    return wxEmptyString;
}

/// Find VC++ installation directory
wxString wbToolDetector::FindVCInstallationDirectoryForVersion(int compilerVersion)
{
    wxLogNull log;
#ifdef __WXMSW__
    // Find latest installed version

    if (compilerVersion == 180) // VS 2026
    {
        // We have to guess now that there are no registry values.
        // TODO: get the correct value of program files
        wxString programFilesFolder = wxStandardPathsEx::GetProgramFilesDir();
        if (programFilesFolder.Find(wxT("x86")) == wxNOT_FOUND)
            programFilesFolder << wxT(" (x86)");
        if (wxDirExists(programFilesFolder))
        {
            wxArrayString programVariants;
            // TODO: this is guesswork so far!! Check actual folders.
            programVariants.Add(wxT("Microsoft Visual Studio\\2026\\Community"));
            programVariants.Add(wxT("Microsoft Visual Studio\\2026\\Professional"));
            programVariants.Add(wxT("Microsoft Visual Studio\\2026\\Enterprise"));

            wxString foundPath;

            size_t i;
            for (i = 0; i < programVariants.GetCount(); i++)
            {
                wxString vsPath = programFilesFolder + wxFILE_SEP_PATH + programVariants[i];
                if (wxDirExists(vsPath))
                {
                    foundPath = vsPath;
                    break;
                }
            }
            if (!foundPath.IsEmpty())
            {
                return foundPath;
            }
        }
    }
    else if (compilerVersion == 170) // VS 2022
    {
        // We have to guess now that there are no registry values.
        // TODO: get the correct value of program files
        wxString programFilesFolder = wxStandardPathsEx::GetProgramFilesDir();
        if (programFilesFolder.Find(wxT("x86")) == wxNOT_FOUND)
            programFilesFolder << wxT(" (x86)");
        if (wxDirExists(programFilesFolder))
        {
            wxArrayString programVariants;
            // TODO: this is guesswork so far!! Check actual folders.
            programVariants.Add(wxT("Microsoft Visual Studio\\2022\\Community"));
            programVariants.Add(wxT("Microsoft Visual Studio\\2022\\Professional"));
            programVariants.Add(wxT("Microsoft Visual Studio\\2022\\Enterprise"));

            wxString foundPath;

            size_t i;
            for (i = 0; i < programVariants.GetCount(); i++)
            {
                wxString vsPath = programFilesFolder + wxFILE_SEP_PATH + programVariants[i];
                if (wxDirExists(vsPath))
                {
                    foundPath = vsPath;
                    break;
                }
            }
            if (!foundPath.IsEmpty())
            {
                return foundPath;
            }
        }
    }
    else if (compilerVersion == 160) // VS 2019
    {
        // We have to guess now that there are no registry values.
        // TODO: get the correct value of program files
        wxString programFilesFolder = wxStandardPathsEx::GetProgramFilesDir();
        if (programFilesFolder.Find(wxT("x86")) == wxNOT_FOUND)
            programFilesFolder << wxT(" (x86)");
        if (wxDirExists(programFilesFolder))
        {
            wxArrayString programVariants;
            // TODO: this is guesswork so far!! Check actual folders.
            programVariants.Add(wxT("Microsoft Visual Studio\\2019\\Community"));
            programVariants.Add(wxT("Microsoft Visual Studio\\2019\\Professional"));
            programVariants.Add(wxT("Microsoft Visual Studio\\2019\\Enterprise"));

            wxString foundPath;

            size_t i;
            for (i = 0; i < programVariants.GetCount(); i++)
            {
                wxString vsPath = programFilesFolder + wxFILE_SEP_PATH + programVariants[i];
                if (wxDirExists(vsPath))
                {
                    foundPath = vsPath;
                    break;
                }
            }
            if (!foundPath.IsEmpty())
            {
                return foundPath;
            }
        }
#if 0
        // This is almost certainly wrong as VS 15 no longer uses the registry, apparently.
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\VisualStudio\\16.0\\Setup"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("Dbghelp_path"), value);

            if (!value.IsEmpty())
            {
                // Will be value like C:\Program Files\Microsoft Visual Studio 10\Common7\IDE
                value = wxPathOnly(wxPathOnly(wbStripTrailingSeparator(value)));
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
#endif
    }
    else if (compilerVersion == 150) // VS 2017
    {
        // We have to guess now that there are no registry values.
        // TODO: get the correct value of program files
        wxString programFilesFolder = wxStandardPathsEx::GetProgramFilesDir();
        if (programFilesFolder.Find(wxT("x86")) == wxNOT_FOUND)
            programFilesFolder << wxT(" (x86)");
        if (wxDirExists(programFilesFolder))
        {
            wxArrayString programVariants;
            programVariants.Add(wxT("Microsoft Visual Studio\\2017\\Community"));
            programVariants.Add(wxT("Microsoft Visual Studio\\2017\\Professional"));
            programVariants.Add(wxT("Microsoft Visual Studio\\2017\\Enterprise"));

            wxString foundPath;

            size_t i;
            for (i = 0; i < programVariants.GetCount(); i++)
            {
                wxString vsPath = programFilesFolder + wxFILE_SEP_PATH + programVariants[i];
                if (wxDirExists(vsPath))
                {
                    foundPath = vsPath;
                    break;
                }
            }
            if (!foundPath.IsEmpty())
            {
                return foundPath;
            }
        }
#if 0
        // This is almost certainly wrong as VS 15 no longer uses the registry, apparently.
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\VisualStudio\\15.0\\Setup"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("Dbghelp_path"), value);

            if (!value.IsEmpty())
            {
                // Will be value like C:\Program Files\Microsoft Visual Studio 10\Common7\IDE
                value = wxPathOnly(wxPathOnly(wbStripTrailingSeparator(value)));
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
#endif
    }
    else if (compilerVersion == 140) // VS 2015
    {
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\VisualStudio\\14.0\\Setup"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("Dbghelp_path"), value);

            if (!value.IsEmpty())
            {
                // Will be value like C:\Program Files\Microsoft Visual Studio 10\Common7\IDE
                value = wxPathOnly(wxPathOnly(wbStripTrailingSeparator(value)));
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
    }
    else
    if (compilerVersion == 120) // VS 2013
    {
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\VisualStudio\\12.0\\Setup"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("Dbghelp_path"), value);

            if (!value.IsEmpty())
            {
                // Will be value like C:\Program Files\Microsoft Visual Studio 10\Common7\IDE
                value = wxPathOnly(wxPathOnly(wbStripTrailingSeparator(value)));
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
    }
    else
    if (compilerVersion == 110) // VS 2012
    {
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\VisualStudio\\11.0\\Setup"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("Dbghelp_path"), value);

            if (!value.IsEmpty())
            {
                // Will be value like C:\Program Files\Microsoft Visual Studio 10\Common7\IDE
                value = wxPathOnly(wxPathOnly(wbStripTrailingSeparator(value)));
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
    }
    else
    if (compilerVersion == 100)
    {
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\VisualStudio\\10.0\\Setup"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("Dbghelp_path"), value);

            if (!value.IsEmpty())
            {
                // Will be value like C:\Program Files\Microsoft Visual Studio 10\Common7\IDE
                value = wxPathOnly(wxPathOnly(wbStripTrailingSeparator(value)));
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
    }
    else
    if (compilerVersion == 90)
    {
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\VisualStudio\\9.0\\Setup"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("Dbghelp_path"), value);

            if (!value.IsEmpty())
            {
                // Will be value like C:\Program Files\Microsoft Visual Studio 8\Common7\IDE
                value = wxPathOnly(wxPathOnly(wbStripTrailingSeparator(value)));
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
    }

    else if (compilerVersion == 80)
    {
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\VisualStudio\\8.0\\Setup"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("Dbghelp_path"), value);

            if (!value.IsEmpty())
            {
                // Will be value like C:\Program Files\Microsoft Visual Studio 8\Common7\IDE
                value = wxPathOnly(wxPathOnly(wbStripTrailingSeparator(value)));
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
    }

    else if (compilerVersion == 71)
    {
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\VisualStudio\\7.1"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("InstallDir"), value);

            if (!value.IsEmpty())
            {
                // Will be value like C:\Program Files\Microsoft Visual Studio .NET\Common7\IDE
                value = wxPathOnly(wxPathOnly(wbStripTrailingSeparator(value)));
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
    }

    else if (compilerVersion == 70)
    {
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\VisualStudio\\7.0"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("InstallDir"), value);

            if (!value.IsEmpty())
            {
                // Will be value like C:\Program Files\Microsoft Visual Studio .NET\Common7\IDE
                value = wxPathOnly(wxPathOnly(wbStripTrailingSeparator(value)));
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
    }

    else if (compilerVersion == 60)
    {
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\VisualStudio\\6.0\\Setup\\Microsoft Visual C++"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("ProductDir"), value);

            if (!value.IsEmpty())
            {
                // Will be value like C:\Program Files\Microsoft Visual Studio\VC98
                value = wxPathOnly(wbStripTrailingSeparator(value));
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
    }
#endif
    return wxEmptyString;
}

/// Find all VC++ installation directories available on this system.
bool wbToolDetector::FindVCInstallationDirectories(wxArrayInt& versions, wxArrayString& pathNames, wxArrayString& folders)
{
    wxArrayInt possibleVersions;
    possibleVersions.Add(60);
    possibleVersions.Add(70);
    possibleVersions.Add(71);
    possibleVersions.Add(80);
    possibleVersions.Add(90);
    possibleVersions.Add(100);
    possibleVersions.Add(110);
    possibleVersions.Add(120);
    possibleVersions.Add(140);
    possibleVersions.Add(150);
    possibleVersions.Add(160); // VS 2019
    possibleVersions.Add(170); // VS 2022
    possibleVersions.Add(180); // VS 2026

    size_t i;
    for (i = 0; i < possibleVersions.GetCount(); i++)
    {
        wxString path = FindVCInstallationDirectoryForVersion(possibleVersions[i]);
        wxString pathName = wxString::Format(wxT("MSVC%dDIR"), possibleVersions[i]);
        
        versions.Add(possibleVersions[i]);
        pathNames.Add(pathName);
        folders.Add(path);
    }

    return true;
}

// Get VC++ version combo values
wxArrayString wbToolDetector::GetVCVersionComboValues()
{
    wxArrayString versionCtrlStrings;
    versionCtrlStrings.Add(_("Version 6"));
    versionCtrlStrings.Add(_("Version 7 (2003)"));
    versionCtrlStrings.Add(_("Version 7.1 (2003)"));
    versionCtrlStrings.Add(_("Version 8 (2005)"));
    versionCtrlStrings.Add(_("Version 9 (2008)"));
    versionCtrlStrings.Add(_("Version 10 (2010)"));
    versionCtrlStrings.Add(_("Version 11 (2012)"));
    versionCtrlStrings.Add(_("Version 12 (2013)"));
    versionCtrlStrings.Add(_("Version 14 (2015)"));
    versionCtrlStrings.Add(_("Version 15 (2017)"));
    versionCtrlStrings.Add(_("Version 16 (2019)"));
    versionCtrlStrings.Add(_("Version 17 (2022)"));
    versionCtrlStrings.Add(_("Version 18 (2026)"));
    return versionCtrlStrings;
}

wxString wbToolDetector::VCVersionToConfigPropertyValue(int idx)
{
    if (idx == 71)
        return wxT("7.1");
    else if (idx > 0)
        return wxString::Format(wxT("%d"), int(idx/10));
    else
        return wxT("14");

#if 0
    wxArrayString compilerVersions;
    wxArrayInt versions;
    compilerVersions.Add(wxT("6"));     versions.Add(60);
    compilerVersions.Add(wxT("7"));     versions.Add(70);
    compilerVersions.Add(wxT("7.1"));   versions.Add(71);
    compilerVersions.Add(wxT("8"));     versions.Add(80);
    compilerVersions.Add(wxT("9"));     versions.Add(90);
    compilerVersions.Add(wxT("10"));    versions.Add(100);
    compilerVersions.Add(wxT("11"));    versions.Add(110);
    compilerVersions.Add(wxT("12"));    versions.Add(120);
    compilerVersions.Add(wxT("14"));    versions.Add(140);
    compilerVersions.Add(wxT("15"));    versions.Add(150);
    
    int i = versions.Index(idx);
    if (i != wxNOT_FOUND)
        return compilerVersions[i];
    else
        return wxT("14");
#endif
}

// Get VC config versions (e.g. 10) and corresponding MSVC...DIR paths
void wbToolDetector::GetVCConfigVersionsAndPaths(wxArrayString& compilerVersions, wxArrayString& compilerLocations)
{
    compilerVersions.Add(wxT("6"));             compilerLocations.Add(wxT("MSVC60DIR"));
    compilerVersions.Add(wxT("7"));             compilerLocations.Add(wxT("MSVC70DIR"));
    compilerVersions.Add(wxT("7.1"));           compilerLocations.Add(wxT("MSVC71DIR"));
    compilerVersions.Add(wxT("8"));             compilerLocations.Add(wxT("MSVC80DIR"));
    compilerVersions.Add(wxT("8 (Express)"));   compilerLocations.Add(wxT("MSVC80DIR"));
    compilerVersions.Add(wxT("9"));             compilerLocations.Add(wxT("MSVC90DIR"));
    compilerVersions.Add(wxT("9 (Express)"));   compilerLocations.Add(wxT("MSVC90DIR"));
    compilerVersions.Add(wxT("10"));            compilerLocations.Add(wxT("MSVC100DIR"));
    compilerVersions.Add(wxT("11"));            compilerLocations.Add(wxT("MSVC110DIR"));
    compilerVersions.Add(wxT("12"));            compilerLocations.Add(wxT("MSVC120DIR"));
    compilerVersions.Add(wxT("14"));            compilerLocations.Add(wxT("MSVC140DIR"));
    compilerVersions.Add(wxT("15"));            compilerLocations.Add(wxT("MSVC150DIR"));
    compilerVersions.Add(wxT("16"));            compilerLocations.Add(wxT("MSVC160DIR"));
    compilerVersions.Add(wxT("17"));            compilerLocations.Add(wxT("MSVC170DIR"));
    compilerVersions.Add(wxT("18"));            compilerLocations.Add(wxT("MSVC180DIR"));
}

// Combo index to normalised version
int wbToolDetector::VCComboIndexToVersion(int idx)
{
    wxArrayInt versions;
    versions.Add(60);
    versions.Add(70);
    versions.Add(71);
    versions.Add(80);
    versions.Add(90);
    versions.Add(100);
    versions.Add(110);
    versions.Add(120);
    versions.Add(140);
    versions.Add(150);
    versions.Add(160);
    versions.Add(170);
    versions.Add(180);

    if (idx >= 0 && idx < (int) versions.GetCount())
        return versions[idx];
    else
        return 60;
}

// Convert integer VS compiler version to string
wxString wbToolDetector::VCVersionIntToString(int compilerVersion)
{
    wxString strVersion;
    if (compilerVersion == 60)
    {
        strVersion = _("Version 6");
    }
    else if (compilerVersion == 70)
    {
        strVersion = _("Version 7 (2003)");
    }
    else if (compilerVersion == 71)
    {
        strVersion = _("Version 7.1 (2003)");
    }
    else if (compilerVersion == 80)
    {
        strVersion = _("Version 8 (2005)");
    }
    else if (compilerVersion == 90)
    {
        strVersion = _("Version 9 (2008)");
    }
    else if (compilerVersion == 100)
    {
        strVersion = _("Version 10 (2010)");
    }
    else if (compilerVersion == 110)
    {
        strVersion = _("Version 11 (2012)");
    }
    else if (compilerVersion == 120)
    {
        strVersion = _("Version 12 (2013)");
    }
    else if (compilerVersion == 140)
    {
        strVersion = _("Version 14 (2015)");
    }
    else if (compilerVersion == 150)
    {
        strVersion = _("Version 15 (2017)");
    }
    else if (compilerVersion == 160)
    {
        strVersion = _("Version 16 (2019)");
    }
    else if (compilerVersion == 170)
    {
        strVersion = _("Version 17 (2022)");
    }
    else if (compilerVersion == 180)
    {
        strVersion = _("Version 18 (2026)");
    }
    return strVersion;
}

// Find VC++ installation directory
wxString wbToolDetector::FindMSBuildToolsDirectory(const wxString& compilerInstallPath)
{
#ifdef __WXMSW__
    // MSbuild.exe is bundled in VS 2017+. So first try to find it under
    // the compiler folder first.

    // New method, for VS 2019
    wxString currentMSBuildFolder = compilerInstallPath + wxT("\\MSBuild\\Current\\Bin");
    if (wxDirExists(currentMSBuildFolder))
    {
        wxLogVerbose(wxT("Found build tools in %s"), currentMSBuildFolder.c_str());
        return currentMSBuildFolder;
    }

    // Older method
    {
        wxString msBuildDir = compilerInstallPath + wxT("\\MSBuild");
        if (wxDirExists(msBuildDir))
        {
            wxArrayString folders;
            FileUtilities::GetSubFolders(msBuildDir, folders, wxT("*.*"));
            size_t i = 0;
            while (i < folders.GetCount())
            {
                if (!wxIsdigit(folders[i][0]))
                    folders.RemoveAt(i);
                else
                    i ++;
            }

            folders.Sort();
            if (folders.GetCount() > 0)
            {
                wxString folder = folders[folders.GetCount()-1];
                wxString f = msBuildDir + wxFILE_SEP_PATH + folder + wxT("\\Bin");
                if (wxDirExists(f))
                {
                    wxLogVerbose(wxT("Found build tools in %s"), f.c_str());
                    return f;
                }
            }
        }
    }

    // Find latest MSBuild.exe path in .Net installation
    wxString basePath(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\MSBuild\\ToolsVersions\\"));
    wxArrayString possibleKeys;
    // TODO: VS 2017 not using registry values, bastards, so have to use some other method.
    possibleKeys.Add(wxT("19.0"));
    possibleKeys.Add(wxT("18.0"));
    possibleKeys.Add(wxT("17.0")); // For VS 2022?
    possibleKeys.Add(wxT("16.0")); // For VS 2019? Probably not, but add just in case.
    possibleKeys.Add(wxT("15.0")); // For VS 2017? Probably not, but add just in case.
    possibleKeys.Add(wxT("14.0")); // For VS 2015
    possibleKeys.Add(wxT("12.0")); // For VS 2013
    possibleKeys.Add(wxT("6.0"));
    possibleKeys.Add(wxT("5.0"));
    possibleKeys.Add(wxT("4.0"));
    possibleKeys.Add(wxT("3.5"));
    possibleKeys.Add(wxT("2.0"));
    
    size_t i;
    for (i = 0; i < possibleKeys.GetCount(); i++)
    {
        wxString key = basePath + possibleKeys[i];
        
        wxRegKey regKey(key);
        bool exists = false;
        {
            wxLogNull log;
            exists = regKey.Exists();
        }
        if (exists)
        {
            wxString value;

            {
                wxLogNull log;
                regKey.QueryValue(wxT("MSBuildToolsPath"), value);
            }
            
            if (!value.IsEmpty())
            {
                wxLogVerbose(wxT("Found build tools in %s\\MSBuildToolsPath = %s"), key.c_str(), value.c_str());
                return value;
            }
        }
    }
#endif

    return wxEmptyString;
}

// Get the versioned VC++ folder under VS 2017+, e.g.
// 14.10.24629. Assumes we pass e.g.
// C:\Program Files (x86)\Microsoft Visual Studio\2017\Community
wxString wbToolDetector::GetVCVersionedFolder(const wxString& path, wxArrayString* allFolders)
{
    wxString versionedFolder;
    if (!path.IsEmpty() && wxDirExists(path))
    {
        wxString p2(path + wxT("\\VC\\Tools\\MSVC"));
        if (wxDirExists(p2))
        {
            wxArrayString dirs;
            FileUtilities::GetSubFolders(p2, dirs, wxT("*.*.*"));
            size_t i = 0;
            while (i < dirs.GetCount())
            {
                if (!wxIsdigit(dirs[i][0]))
                    dirs.RemoveAt(i);
                else
                    i ++;
            }
            dirs.Sort();

            if (allFolders)
                (*allFolders) = dirs;

            // Return the latest one
            if (dirs.GetCount() > 0)
                versionedFolder = dirs[dirs.GetCount()-1];
        }
    }
    return versionedFolder;
}

// Get the versioned platform SDK folder.
// Assume e.g. c:\Program Files (x86)\Windows Kits\10
wxString wbToolDetector::GetPlatformVersionedFolder(const wxString& path, wxArrayString* allFolders)
{
    wxString versionedFolder;
    if (!path.IsEmpty() && wxDirExists(path))
    {
        wxString p2(path + wxT("\\Include"));
        if (wxDirExists(p2))
        {
            wxArrayString dirs;
            FileUtilities::GetSubFolders(p2, dirs, wxT("*.*.*"));
            size_t i = 0;
            while (i < dirs.GetCount())
            {
                if (!wxIsdigit(dirs[i][0]))
                    dirs.RemoveAt(i);
                else
                    i ++;
            }
            dirs.Sort();

            if (allFolders)
                (*allFolders) = dirs;

            // Return the latest one
            if (dirs.GetCount() > 0)
                versionedFolder = dirs[dirs.GetCount()-1];
        }
    }
    return versionedFolder;
}

/// Check VC++ installation directory
bool wbToolDetector::CheckVCInstallationDirectory(const wxString& path, wxWindow* parent)
{
    return false;
}

/// Find MinGW installation directory
wxString wbToolDetector::FindMinGWInstallationDirectory()
{
    wxLogNull log;
#ifdef __WXMSW__
    // Find latest installed version

    wxArrayString locations;
    locations.Add(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\TDM-GCC"));
    locations.Add(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\MinGW"));

    size_t i;
    for (i = 0; i < locations.GetCount(); i++)
    {
        wxString location = locations[i];
        wxRegKey regKey(location);
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("InstallLocation"), value);

            if (!value.IsEmpty())
            {
                value = wbStripTrailingSeparator(value);
                if (wxDirExists(value))
                {
                    return value;
                }
            }
        }
    }
#endif
    return wxEmptyString;
}

/// Find Platform SDK installation directory. ver may be -1 or the version of VS of interest,
/// e.g. 140 for 14.0 (VS 2015)
wxString wbToolDetector::FindPlatformSDKInstallationDirectory(int ver, wxArrayString* allFolders)
{
    wxString bestFolder;

#ifdef __WXMSW__
    // Two possible locations to try

    // (0) Even newer location: VS 2015+
    {
        wxLogNull log;
        wxString basePath(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\Windows Kits\\Installed Roots"));
        wxRegKey regKey(basePath);
        if (regKey.Exists())
        {
            // Problem: for VS 2017, we need the latest SDK.
            // For VS 2015, we need 8.1 + 10. So change the order
            // accordingly.
            wxArrayString possibleKeys;
            if (ver > 140)
            {
                possibleKeys.Add(wxT("KitsRoot10"));
                possibleKeys.Add(wxT("KitsRoot81")); // For VS 2015 (and VS 2013?)
                possibleKeys.Add(wxT("KitsRoot80")); // For VS 2013 (?)
                possibleKeys.Add(wxT("KitsRoot"));
            }
            else
            {
                possibleKeys.Add(wxT("KitsRoot81")); // For VS 2015 (and VS 2013?)
                possibleKeys.Add(wxT("KitsRoot80")); // For VS 2013 (?)
                possibleKeys.Add(wxT("KitsRoot10")); // Contains extra stuff for VS 2015 and not actually all we need
                possibleKeys.Add(wxT("KitsRoot"));
            }
    
            size_t i;
            for (i = 0; i < possibleKeys.GetCount(); i++)
            {
                wxString k(possibleKeys[i]);
                wxString value;
                regKey.QueryValue(k, value);
                if (!value.IsEmpty())
                {
                    value = wbStripTrailingSeparator(value);

                    if (wxDirExists(value + wxT("\\Include")))
                    {
                        if (bestFolder.IsEmpty())
                            bestFolder = value;
                        if (allFolders)
                            allFolders->Add(value);
                    }
                }
            }
        }
    }

    // (1) Even newer location
    {
        wxLogNull log;
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\Microsoft SDKs\\Windows"));
        if (regKey.Exists())
        {
            wxArrayString folders;
            wxString subkeyName;
            long l = 0;
            // Get first key
            if (regKey.GetFirstKey(subkeyName, l))
            {
                folders.Add(subkeyName);
                while (regKey.GetNextKey(subkeyName, l))
                {
                    folders.Add(subkeyName);
                }
            }

            size_t i;
            for (i = 0; i < folders.GetCount(); i++)
            {
                wxString subkeyName = folders[i];
                if (!subkeyName.IsEmpty())
                {
                    wxRegKey subkey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\Microsoft SDKs\\Windows\\") + subkeyName);
                    wxString value;
                    subkey.QueryValue(wxT("InstallationFolder"), value);
                    if (!value.IsEmpty())
                    {
                        value = wbStripTrailingSeparator(value);
                        if (wxDirExists(value + wxT("\\Include")))
                        {
                            if (bestFolder.IsEmpty())
                                bestFolder = value;
                            if (allFolders && (allFolders->Index(value) == wxNOT_FOUND))
                                allFolders->Add(value);
                        }
                    }
                }
            }
        }
    }

    // (2) Newer location
    {
        wxLogNull log;
        wxRegKey regKey(wxT("HKEY_CURRENT_USER\\Software\\Microsoft\\Microsoft SDKs\\Windows"));
        if (regKey.Exists())
        {
            wxArrayString folders;
            // Get first key
            wxString subkeyName;
            long l = 0;
            if (regKey.GetFirstKey(subkeyName, l))
            {
                folders.Add(subkeyName);
                while (regKey.GetNextKey(subkeyName, l))
                {
                    folders.Add(subkeyName);
                }
            }
            size_t i;
            for (i = 0; i < folders.GetCount(); i++)
            {
                wxString subkeyName = folders[i];
                if (!subkeyName.IsEmpty())
                {
                    wxRegKey subkey(wxT("HKEY_CURRENT_USER\\Software\\Microsoft\\Microsoft SDKs\\Windows\\") + subkeyName);
                    wxString value;
                    subkey.QueryValue(wxT("InstallationFolder"), value);
                    if (!value.IsEmpty())
                    {
                        value = wbStripTrailingSeparator(value);
                        if (wxDirExists(value + wxT("\\Include")))
                        {
                            if (bestFolder.IsEmpty())
                                bestFolder = value;
                            if (allFolders && (allFolders->Index(value) == wxNOT_FOUND))
                                allFolders->Add(value);
                        }
                    }
                }
            }
        }
    }

    // (3) Older location
    {
        wxLogNull log;
        wxRegKey regKey(wxT("HKEY_CURRENT_USER\\Software\\Microsoft\\MicrosoftSDK\\InstalledSDKs"));
        if (regKey.Exists())
        {
            wxArrayString folders;
            // Get first key
            wxString subkeyName;
            long l = 0;
            if (regKey.GetFirstKey(subkeyName, l))
            {
                folders.Add(subkeyName);
                while (regKey.GetNextKey(subkeyName, l))
                {
                    folders.Add(subkeyName);
                }
            }
            size_t i;
            for (i = 0; i < folders.GetCount(); i++)
            {
                wxString subkeyName = folders[i];
                if (!subkeyName.IsEmpty())
                {
                    wxRegKey subkey(wxT("HKEY_CURRENT_USER\\Software\\Microsoft\\MicrosoftSDK\\InstalledSDKs\\") + subkeyName);
                    wxString value;
                    subkey.QueryValue(wxT("Install Dir"), value);
                    if (!value.IsEmpty())
                    {
                        value = wbStripTrailingSeparator(value);
                        if (wxDirExists(value + wxT("\\Include")))
                        {
                            if (bestFolder.IsEmpty())
                                bestFolder = value;
                            if (allFolders && (allFolders->Index(value) == wxNOT_FOUND))
                                allFolders->Add(value);
                        }
                    }
                }
            }
        }
    }
#endif
    return bestFolder;
}

// Find OpenWatcom installation directory
wxString wbToolDetector::FindWatcomInstallationDirectory()
{
    return wxGetenv(wxT("WATCOM"));
}

// Find wxWidgets installation directory
wxString wbToolDetector::FindWXInstallationDirectory()
{
#ifdef __WXMSW__
    // Find latest installed version

    {
        wxLogNull log;
        wxRegKey regKey(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\wxWidgets_is1"));
        if (regKey.Exists())
        {
            wxString value;
            regKey.QueryValue(wxT("InstallLocation"), value);

            if (!value.IsEmpty())
            {
                value = wbStripTrailingSeparator(value);
                return value;
            }
        }
    }
#endif
    return wxEmptyString;
}

// Get wxWidgets versions for the UI
wxArrayString wbToolDetector::GetWXVersions()
{
    wxArrayString versionCtrlStrings;
    versionCtrlStrings.Add(wxT("2.8.0"));
    versionCtrlStrings.Add(wxT("2.8.3"));
    versionCtrlStrings.Add(wxT("2.8.4"));
    versionCtrlStrings.Add(wxT("2.8.5"));
    versionCtrlStrings.Add(wxT("2.8.6"));
    versionCtrlStrings.Add(wxT("2.8.7"));
    versionCtrlStrings.Add(wxT("2.8.8"));
    versionCtrlStrings.Add(wxT("2.8.9"));
    versionCtrlStrings.Add(wxT("2.8.12"));
    versionCtrlStrings.Add(wxT("2.9.0"));
    versionCtrlStrings.Add(wxT("2.9.1"));
    versionCtrlStrings.Add(wxT("2.9.2"));
    versionCtrlStrings.Add(wxT("2.9.3"));
    versionCtrlStrings.Add(wxT("2.9.4"));
    versionCtrlStrings.Add(wxT("2.9.5"));
    versionCtrlStrings.Add(wxT("3.0.0"));
    versionCtrlStrings.Add(wxT("3.1.0"));
    versionCtrlStrings.Add(wxT("3.2.0"));
    versionCtrlStrings.Add(wxT("3.3.0"));
    versionCtrlStrings.Add(wxT("3.4.0"));
    versionCtrlStrings.Add(wxT("3.5.0"));
    versionCtrlStrings.Add(wxT("3.6.0"));
    versionCtrlStrings.Add(wxT("3.7.0"));
    versionCtrlStrings.Add(wxT("3.8.0"));
    return versionCtrlStrings;
}

#endif
  /// wbUSE_CONFIGURATION
