/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxyapp.cpp
// Purpose:     App-related proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2004-09-06
// RCS-ID:      $Id: wbproxyapp.cpp,v 1.29 2007/12/21 08:40:44 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/filename.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"

#include "wbdocview.h"
#include "wbpropeditor.h"
#include "wbproxyapp.h"
#include "wbutils.h"
#include "wbmodule.h"
#include "sourcefile.h"
#include "wbproxyframe.h"
#include "dialogblocks.h"
#include "symbols.h"
#include "fileutils/fileutils.h"

IMPLEMENT_DYNAMIC_CLASS(wbAppProxy, wbProxy)

wbAppProxy::~wbAppProxy()
{
}

void wbAppProxy::Initialize()
{
    SetTreeTitle(wxT("Application"));
    if (GetDocument())
    {
        GetDocument()->SetName(wxT("Application"));
        GetDocument()->UpdateTreeItem();
    }
}

/// Creates the window.
bool wbAppProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (!dialogDoc)
        return false;
    wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
    if (!view)
        return false;

    if (inEditor)
    {
        // TODO (maybe): wbAppEditorWindow, a visual representation of the application.
#if 0
        wbFrameEmulator* frame = new wbFrameEmulator(view->GetDialogScrolledWindow(), -1, wxT("wxFrame"),
            wxPoint(0, 0), sz, wxDOUBLE_BORDER);
        frame->Show(false);
        
        m_window = frame;
        frame->GetClientWindow()->SetProxy(this);
        view->GetDialogScrolledWindow()->SetDialogPanel(frame);
        frame->SetProxy(this);
#endif
    }

    ApplyProperties(false);
    return true;
}

/// Does the deletion for this object.
void wbAppProxy::DoDestroy(bool deleteWindows)
{
    if (m_document)
    {
        m_document->SetProxy(NULL);
        m_document = NULL;
    }

    if (deleteWindows && m_window)
    {
        m_window->Destroy();
        m_window = NULL;
    }
    if (m_parent)
        m_parent->RemoveChild(this);
}

/// Destroys the window
bool wbAppProxy::DestroyElement()
{
    if (m_window)
    {
        wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
        if (!dialogDoc)
            return false;
        wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
        if (!view)
            return false;
        
        view->GetDialogScrolledWindow()->SetDialogPanel(NULL);
        delete m_window;
        m_window = NULL;
    }

    return true;
}

/// Adds properties
void wbAppProxy::AddProperties(wbProxy* parent)
{
    {
#if wbUSE_CONTROLDERIVATION
        stPropertyCategory category(wxTRANSLATE("Class"));
#endif

        GetProperties().AddProperty(
            new wbProperty(
            _("The application class name."),
            wxVariant(wxT("Application"), wxT("Class"))));
        
        wbProperty* prop = new wbProperty(
            _("The base class of the application class - normally wxApp"),
            wxVariant(wxT("wxApp"), wxT("Base class")),
            wxT("editablechoice") // editor
            );
        
        wxArrayString hChoices;
        hChoices.Add(wxT("wxApp"));
        hChoices.Add(wxT("wxAppConsole"));
        prop->SetChoices(hChoices);
        
        GetProperties().AddProperty(prop);
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The C++ implementation filename for the class, for example app.cpp."),
            wxVariant(wxT(""), wxT("Implementation filename")),
            wxT("filename")));  
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The C++ header filename for the class, for example app.h."),
            wxVariant(wxT(""), wxT("Header filename")),
            wxT("filename")));  
    }
    
    GetProperties().AddProperty(
        new wbProperty(
        _("A comma-separated list of identifier names of further event sources such as menus. The event handlers for these sources will be defined in this class."),
        wxVariant(wxT(""), wxT("Event sources"))));    

    GetProperties().AddProperty(
        new wbProperty(
        _("The main window identifier name. If you provide one, it will be used to create the main application window."),
        wxVariant(wxT(""), wxT("Main window")), wxT("identifier-toplevel")));

#if wbUSE_ONLINE_HELP_SUPPORT
    GetProperties().AddProperty(
        new wbProperty(
        _("The help file name. Can be without extension (.chm or .htb will be used according to platform) or with extension (e.g. .htb, to use wxHTML Help on all platforms)."),
        wxVariant(wxT(""), wxT("Help filename")), wxT("filename")));
#endif
}

/// Returns the names of all translatable properties in this proxy.
void wbAppProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
//    properties.Add(wxT("Title"));
}

/// Called when the user has changed a property.
wbApplyValue wbAppProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    return wbProxy::ApplyProperty(prop, oldValue, recreate);
}

/// Generate a constructor for this element
wxString wbAppProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
{
    wxString str;
    return str;
}

/// Generate e.g. call to Create() in ctor
void wbAppProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
}


/// Generate C++ code for this element.
wxString wbAppProxy::GenerateCPPCode(int codeStyle)
{
    return wxEmptyString;
}

/// Get the C++ base class name
wxString wbAppProxy::GetCPPBaseClassName()
{
    wxString baseClassName = GetPropertyString(wxT("Base class"));
    if (baseClassName.IsEmpty())
        baseClassName = wxT("wxApp");
    return baseClassName;
}

/// Make an English description of the control or sizer.
wxString wbAppProxy::GetEnglishDescriptionElement()
{
    wxString str;
    return str;
}

void wbAppProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_IDLE,
        wxT("wxEVT_IDLE"),
        wxT("EVT_IDLE( %FUNCTION% )"),
        wxT("wxIdleEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnIdle"),
        _("This handler is called periodically in idle time."));
}

/// Returns all the image filenames referenced by this object.
void wbAppProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
}

/// Returns all the include files needed by this object.
void wbAppProxy::EnumerateIncludeFilesH(wxArrayString& includes)
{
#if wbUSE_ONLINE_HELP_SUPPORT
    wxString helpFilename = GetPropertyString(wxT("Help filename"));
    if (!helpFilename.IsEmpty())
    {
        wxString includeFilename = wxT("wx/help.h");
        if (UseHTMLHelpForAllPlatforms())
            includeFilename = wxT("wx/helphtml.h");
        if (includes.Index(includeFilename) == wxNOT_FOUND)
            includes.Add(includeFilename);
    }
#endif

    includes.Add(wxT("wx/image.h"));
    if (sm_useXRC && includes.Index(wxT("wx/xrc/xmlres.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/xrc/xmlres.h"));

    // Should be relative to the current file,
    // not to the project file. All the includes we
    // get with GenerateIncludesH are relative to the
    // project file. So make both filenames absolute,
    // then make one relative to other.

    wxString thisFilename = GetHeaderFilename(false /* absolute */);

    wxString mainWindowIdName = GetPropertyString(wxT("Main window"));
    if (!mainWindowIdName.IsEmpty())
    {
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        pmProject* project = GetDocument()->GetProject();
        wxASSERT( project != NULL );

        if (dialogModule && project)
        {
            wbProxy* proxy = dialogModule->FindWindowByIdName(project, mainWindowIdName);
            if (proxy)
            {
                wxString headerFilename = proxy->GetHeaderFilename(false /* absolute */);
                if (!headerFilename.IsEmpty())
                {
                    headerFilename = ExtractRelativeFilenameForInclusion(headerFilename, GetDocument()->GetProject()->GetProjectFolder(), wxPathOnly(thisFilename));

                    if (includes.Index(headerFilename) == wxNOT_FOUND)
                    {
                        includes.Add(headerFilename);
                    }
                }
            }
        }
    }
}

/// Returns all the include files needed by this object, to be written to the cpp file.
void wbAppProxy::EnumerateIncludeFilesCPP(wxArrayString& includes)
{
    wbProxy::EnumerateIncludeFilesCPP(includes);

    if (sm_useXRC)
    {
        if (includes.Index(wxT("wx/fs_zip.h")) == wxNOT_FOUND)
            includes.Add(wxT("wx/fs_zip.h"));
    }
}


/// Generate custom #defines such as WINDOWNAME_STYLE
wxString wbAppProxy::GenerateCustomDefines()
{
    wxString str;
    return str;
}

/// Generate the class declaration for the app
wxString wbAppProxy::GenerateClassDeclaration()
{
    wbDialogModuleClientData* clientData = GetClientData();

    int genStyle = wbCODE_SIZER;
    if (sm_useXRC)
        genStyle |= wbCODE_XRC;
    else
        genStyle |= wbCODE_CPP;

    wxString str;
    wbProxy* panel = this;
    
    wxString className = panel->GetPropertyString(wxT("Class"));
    wxString baseClassName = panel->GetCustomizedCPPBaseClassName();
    
    str << wxT("/*!\n * ") << className << wxT(" class declaration\n */\n\n");
    
    str << wxT("class ") << className << wxT(": public ") << baseClassName << wxT("\n{    \n");
    if (IsDynamic())
        str << wxT("\tDECLARE_DYNAMIC_CLASS( ") ;
    else
        str << wxT("\tDECLARE_CLASS( ") ;
    str << className << wxT(" )\n");
    str << wxT("\tDECLARE_EVENT_TABLE()\n\n");
    
    str << wxT("public:\n");
    
    // str << wxT("\t/// Constructor\n");
    str << InstantiateFunctionDeclTemplate(wxT("Constructor"));
    str << wxT("\t") << className << wxT("();\n\n");
    
    // str << wxT("\t/// Initialises member variables\n");
    str << wxT("\tvoid Init();\n\n");
    
    // str << wxT("\t/// Initialises the application\n");
    str << InstantiateFunctionDeclTemplate(wxT("Initialises the application"));
    str << wxT("\tvirtual bool OnInit();\n\n");
    
    // str << wxT("\t/// Called on exit\n");
    str << InstantiateFunctionDeclTemplate(wxT("Called on exit"));
    str << wxT("\tvirtual int OnExit();\n\n");
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" event handler declarations\n");
    GenerateEventHandlerDeclarations(str, 0);
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" event handler declarations\n\n");
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member function declarations\n");
    GenerateMemberFunctionDeclarations(str, 0);

#if wbUSE_VARIABLE_EDITOR
    GenerateCustomMemberVariablesAccessors(str);
#endif

#if wbUSE_ONLINE_HELP_SUPPORT
    str << GenerateOnlineHelpFunctionDeclarations();
#endif

    str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member function declarations\n\n");

#if 0    
    // Generate a static function for determining whether to
    // use tooltips.
    str << wxT("\t/// Should we show tooltips?\n");
    str << wxT("\tstatic bool ShowToolTips();\n\n");
#endif
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member variables\n");
    panel->GenerateMemberVariableDeclarations(str, 0);
#if wbUSE_VARIABLE_EDITOR
    panel->GenerateCustomMemberVariablesDeclarations(str);
#endif
    if (clientData->m_useEnums)
        str << panel->GenerateCPPDefines( sm_useXRC, true ) ;

#if wbUSE_ONLINE_HELP_SUPPORT
    str << GenerateOnlineHelpVariableDeclarations();
#endif

    // Insert OnRun function
    if (baseClassName == wxT("wxAppConsole"))
    {
        str << wxT("\t/// Runs the application\n");
        str << wxT("\tvirtual int OnRun();\n\n");
    }

    str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member variables\n");
    
    str << wxT("};\n\n");

    return str;
}


/// Generate the whole header fragment for this element
wxString wbAppProxy::GenerateH()
{
    sm_emittedEventHandlers.Clear();
    sm_emittedEventHandlersPlatform.Clear();

    wxString userName;
    wxString copyrightMessage;
    wxString date = wxDateTime::Now().Format();

    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    
    // Cache the translate-strings option.
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        sm_translateStrings = clientData->m_translateStrings;
        sm_extractStrings = clientData->m_extractStrings;
        sm_makeUnicodeStrings = clientData->m_makeUnicodeStrings;
        sm_useXRC = GetUseXRC();
        userName = clientData->m_userName;
        copyrightMessage = clientData->m_copyright;
    }

    // Find the .h filename. Assume just the top-level dialog
    // has a filename for now.
    wxString headerFilename = GetHeaderFilename();
    wxString sourceFilename = GetImplementationFilename();

    wxString str;

    if (headerFilename.IsEmpty() || !wxFileExists(headerFilename))
    {
        // Generate the entire .h file

        // Generate the initial comment block
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wxString commentBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_HEADER_COMMENT, this, GetDocument()->GetProject());
        wxString preambleBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_HEADER_PREAMBLE, this, GetDocument()->GetProject());
        if (preambleBlock.IsEmpty())
            preambleBlock = wxT("\n");
        str << commentBlock;
        wxString exclusionSymbol ;
        // Do the exclusion code
        if (!headerFilename.IsEmpty())
        {
            exclusionSymbol = wxFileNameFromPath(headerFilename);
            FileUtilities::StripExtension(exclusionSymbol);
            exclusionSymbol.MakeUpper();
            exclusionSymbol = wxT("_") + exclusionSymbol + wxT("_H_");
            exclusionSymbol.Replace(wxT("."), wxT(""));
            exclusionSymbol.Replace(wxT(" "), wxT(""));

            str << wxT("#ifndef ") << exclusionSymbol << wxT("\n");
            str << wxT("#define ") << exclusionSymbol << wxT("\n\n");
        }

        // Don't put these inside the includes block, to allow
        // the user to change them.
        str << preambleBlock;

        str << wxT("/*!\n * Includes\n */\n\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" includes\n");
        
        // Not needed for app
#if 0
        if (sm_extractStrings)
        {
            wxString symbolsFilename = GetSymbolFilename();
            if (!symbolsFilename.IsEmpty())
            {
                str << wxT("#include \"") << wxFileNameFromPath(symbolsFilename) << wxT("\"\n");
            }
        }
#endif
        GenerateIncludesH(str);

        str << wbEND_SPECIAL_COMMENT << wxT(" includes\n");
        str << wxT("\n");
        
        str << wxT("/*!\n * Forward declarations\n */\n\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" forward declarations\n");
        wxArrayString soFar;
        GenerateForwardDeclarations(this, str, soFar);
        str << wbEND_SPECIAL_COMMENT << wxT(" forward declarations\n");
        str << wxT("\n");
        
        str << wxT("/*!\n * Control identifiers\n */\n\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" control identifiers\n");
        wxString identifiers;
        if (!clientData->m_useEnums)
            str << GenerateCPPDefines( false, sm_useXRC ) ;
        str << GenerateSymbolDefines( sm_useXRC ) ;
        str << wbEND_SPECIAL_COMMENT << wxT(" control identifiers\n");
        str << wxT("\n");
        
        str << GenerateClassDeclaration();            

        str << wxT("/*!\n * Application instance declaration \n */\n\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" declare app\n");
        str << wxT("DECLARE_APP(") << className << wxT(")\n");
        str << wbEND_SPECIAL_COMMENT << wxT(" declare app\n");
        str << wxT("\n");
        
        // Do the end for the exclusion code
        if (!exclusionSymbol.IsEmpty())
        {
            str << wxT("#endif\n");
            str << wxT("\t// ") << exclusionSymbol << wxT("\n");
        }

        wbReplaceTabs(str, GetClientData());

        if (!headerFilename.IsEmpty() && !wxFileExists(headerFilename))
        {
            if (!wbWriteText(headerFilename, str, GetDocument()->GetProject(), clientData->m_sourceEncoding, true /* check equality */))
                return wxEmptyString;
            SetLastModifiedH(wxFileName(headerFilename).GetModificationTime());
        }
    }
    else
    {
        // Read in the file, and replace what needs to be replaced
        wbSourceFile sourceFile(GetProject(), headerFilename, clientData->m_sourceEncoding);
        sourceFile.SetCommentMarkers(wbBEGIN_SPECIAL_COMMENT, wbEND_SPECIAL_COMMENT);

        if (!sourceFile.Read())
            return wxEmptyString;

        // Apply any pending code changes.
        ApplyCodeChanges(sourceFile, this);

        // Insert include files
        wxString includes;
#if 0
        if (sm_extractStrings)
        {
            wxString symbolsFilename = GetSymbolFilename();
            if (!symbolsFilename.IsEmpty())
            {
                includes << wxT("#include \"") << wxFileNameFromPath(symbolsFilename) << wxT("\"\n");
            }
        }
#endif
        GenerateIncludesH(includes);

        sourceFile.InsertSection(wxT("includes"), includes);

        // Insert defines
        wxString identifiers;
        if (!clientData->m_useEnums)
            identifiers << GenerateCPPDefines( false, sm_useXRC ) ;
        identifiers << GenerateSymbolDefines( sm_useXRC ) ;

        sourceFile.InsertSection(wxT("control identifiers"), identifiers);

        wxString forwardDeclarations;

        wxArrayString soFar;
        GenerateForwardDeclarations(this, forwardDeclarations, soFar);
        sourceFile.InsertSection(wxT("forward declarations"), forwardDeclarations);

        wxString classSignature = wxT("*class*") + className + wxT(":*public*") << baseClassName << wxT("*");
        
        // Do we have this class in the .h file? If not, let's
        // insert it. We might have added a wizard page, for example.
        int line = 0;
        if (!sourceFile.FindTextInSource(classSignature, line))
        {
            // Try to find the last #endif, not any other #endif
            int fromLine = sourceFile.GetLineCount() - 4;
            
            // Has to be done as 2 lines or VC++ seems to generate the
            // wrong code, and fromLine can end up negative
            fromLine = wxMax(0, fromLine);
            
            if (!sourceFile.FindTextInSource(wxT("#endif"), line, fromLine))
                line = sourceFile.GetLineCount() - 1;
            
            wxString classDeclaration = GenerateClassDeclaration();

            sourceFile.AppendAsLines(classDeclaration, line);
        }
        
        wxString eventHandlers;
        eventHandlers << wxT("\n");
        
        GenerateEventHandlerDeclarations(eventHandlers, 0);
        sourceFile.InsertSection(className + wxT(" event handler declarations"), eventHandlers);
        
        wxString memberFunctions;
        memberFunctions << wxT("\n");
        
        GenerateMemberFunctionDeclarations(memberFunctions, 0);
#if wbUSE_VARIABLE_EDITOR
        // TODO: possibly put these accessors in a separate block
        GenerateCustomMemberVariablesAccessors(memberFunctions);
#endif
        
#if wbUSE_ONLINE_HELP_SUPPORT
        memberFunctions << GenerateOnlineHelpFunctionDeclarations();
#endif

        if (baseClassName == wxT("wxAppConsole"))
        {
            memberFunctions << wxT("\t/// Runs the application\n");
            memberFunctions << wxT("\tvirtual int OnRun();\n\n");
        }

        sourceFile.InsertSection(className + wxT(" member function declarations"), memberFunctions);
        
        wxString memberVariables;
        GenerateMemberVariableDeclarations(memberVariables, 0);
#if wbUSE_VARIABLE_EDITOR
        GenerateCustomMemberVariablesDeclarations(memberVariables);
#endif
        if (clientData->m_useEnums)
            memberVariables << GenerateCPPDefines( sm_useXRC, true ) ;

#if wbUSE_ONLINE_HELP_SUPPORT
        memberVariables << GenerateOnlineHelpVariableDeclarations();
#endif
        sourceFile.InsertSection(className + wxT(" member variables"), memberVariables);

        wxString declareApp;
        declareApp << wxT("DECLARE_APP(") << className << wxT(")");
        sourceFile.InsertSection(wxT("declare app"), declareApp);
        
        wxString oldText;
        wbReadText(headerFilename, oldText, clientData->m_sourceEncoding);
#ifdef __WXMSW__
        oldText.Replace(wxT("\r"), wxT(""));
#endif
        str = sourceFile.GetAllText();
//        wbWriteText(wxT("c:\\temp\\oldtext.h"), oldText);
//        wbWriteText(wxT("c:\\temp\\newtext.h"), str);
        if (oldText != str)
        {
            wxLogNull logNull;
            while (!sourceFile.Write(GetDocument() ? GetDocument()->GetProject() : (pmProject*) NULL,
                                     wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), (const wxChar*) headerFilename);
                if (wxGetApp().IsNonInteractive())
                {
                    wxFprintf(stderr, wxT("%s\n"), msg.c_str());
                    return wxEmptyString;
                }
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION))
                    return wxEmptyString;
            }

            // Now read the whole thing into memory to return
            // to the calling app.
            // wbReadText(headerFilename, str);

        }
        SetLastModifiedH(wxFileName(headerFilename).GetModificationTime());
    }

    return str;
}

/// Generate the main C++ implementation parts for this dialog
wxString wbAppProxy::GenerateCPPTemplate()
{
    int genStyle = wbCODE_SIZER;
    if (sm_useXRC)
        genStyle |= wbCODE_XRC;
    else
        genStyle |= wbCODE_CPP;
    
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());

    wxString str;
    str << wxT("\n");
    
    // str << wxT("/*!\n * Application instance implementation\n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Application instance implementation"));

    str << wbBEGIN_SPECIAL_COMMENT << wxT(" implement app\n");
    if (baseClassName == wxT("wxAppConsole"))
        str << wxT("IMPLEMENT_APP_CONSOLE( ") << className << wxT(" )\n");
    else
        str << wxT("IMPLEMENT_APP( ") << className << wxT(" )\n");
    str << wbEND_SPECIAL_COMMENT << wxT(" implement app\n");
    str << wxT("\n");
    
    // Generate IMPLEMENT macros
    // str << wxT("/*!\n * ") << className << wxT(" type definition\n */\n\n");
    str << InstantiateFunctionImplTemplate(className + wxT(" type definition"));
    
    wxString implementClass = IsDynamic() ? wxT("IMPLEMENT_DYNAMIC_CLASS") : wxT("IMPLEMENT_CLASS");
    str << implementClass << wxT("( ") << className << wxT(", ") << baseClassName << wxT(" )\n\n");
    
    // str << wxT("/*!\n * ") << className << wxT(" event table definition\n */\n\n");
    str << InstantiateFunctionImplTemplate(className + wxT(" event table definition"));

    str << wxT("BEGIN_EVENT_TABLE( ") << className << wxT(", ") << baseClassName << wxT(" )\n\n");
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" event table entries\n");
    GenerateEventTableEntries(str, 0, NULL);
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" event table entries\n\n");
    
    str << wxT("END_EVENT_TABLE()\n\n");
    
    // Generate constructor

    // str << wxT("/*!\n * Constructor for ") << className << wxT("\n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Constructor for ") + className);
    str << className << wxT("::") << className << wxT("()\n{\n");

    str << wxT("\tInit();\n");

#if 0
#if wbUSE_VARIABLE_EDITOR
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member initialisation\n");
    wxString strInitialisation;
    GenerateCustomMemberVariablesInitialisations(strInitialisation);
    GenerateMemberVariableInitialisation(this, strInitialisation, 0);
    str << strInitialisation;
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member initialisation\n");
#endif
#endif

    str << wxT("}\n\n");    
    
    // Generate Init() function
    // str << wxT("/*!\n * Member initialisation \n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Member initialisation"));

    str << wxT("void") << functionTypeWhiteSpace << className << wxT("::Init()\n");
    str << wxT("{\n");
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member initialisation\n");
    wxString strInitialisation;
    GenerateCustomMemberVariablesInitialisations(str);
    GenerateMemberVariableInitialisation(this, str, 0);
#if wbUSE_ONLINE_HELP_SUPPORT
    str << GenerateOnlineHelpVariableInit();
#endif
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member initialisation\n");
    str << wxT("}\n");
    
    // str << wxT("/*!\n * Initialisation for ") << className << wxT("\n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Initialisation for ") + className);
    
    str << wxT("bool") << functionTypeWhiteSpace << className << wxT("::OnInit()\n{    \n");
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" initialisation\n");
    
    str << GenerateAppInit();

    str << wxT("") << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" initialisation\n\n");

    str << wxT("\treturn true;\n");
    
    str << wxT("}\n\n");
    
    // str << wxT("/*!\n * Cleanup for ") << className << wxT("\n */\n");
    str << InstantiateFunctionImplTemplate(wxT("Cleanup for ") + className);
    
    str << wxT("int") << functionTypeWhiteSpace << className << wxT("::OnExit()\n{    \n");
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" cleanup\n");
    
    str << GenerateAppExit();

    str << wxT("") << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" cleanup\n");
    
    str << wxT("}\n\n");

#if wbUSE_ONLINE_HELP_SUPPORT    
    str << GenerateOnlineHelpFunctionDefinitions();
#endif
    // Insert OnRun function
    if (baseClassName == wxT("wxAppConsole"))
    {
        int line = 0;
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
        
        str << InstantiateFunctionImplTemplate(wxT("Run the application"), dialogModule);
        str << wxT("int") << functionTypeWhiteSpace << className << wxT("::OnRun()\n{\n\t// Insert your console application code here\n\treturn 0;\n}\n");
    }

    sm_emittedEventHandlers.Clear();
    sm_emittedEventHandlersPlatform.Clear();

    GenerateEventHandlers(str, genStyle, false, NULL, 0);
    
    GenerateMemberFunctions(str, false, NULL, 0);
    
    return str;
}

/// Generate the whole C++ fragment for this element
wxString wbAppProxy::GenerateCPP()
{
    sm_extractedStringNames.Clear();
    sm_extractedStringValues.Clear();
    sm_extractedStringSymbolCount = 0;

    bool convertToXPM = true;
    bool inlineImages = false;
    int imageMode = 0;
    wxString userName;
    wxString copyrightMessage;

    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        // convertToXPM = clientData->m_convertImagesToXPM;
        inlineImages = clientData->m_inlineImages;
        imageMode = clientData->m_imageMode;
        sm_translateStrings = clientData->m_translateStrings;
        sm_extractStrings = clientData->m_extractStrings;
        sm_makeUnicodeStrings = clientData->m_makeUnicodeStrings;
        sm_useXRC = GetUseXRC();
        userName = clientData->m_userName;
        copyrightMessage = clientData->m_copyright;
    }

    wxString str;

    // Find the .cpp filename. Assume just the top-level dialog
    // has a filename for now.
    wxString sourceFilename = GetImplementationFilename();
    wxString headerFilename = GetHeaderFilename();

    if (sourceFilename.IsEmpty() || !wxFileExists(sourceFilename))
    {

        // Generate the entire .cpp file

        // Generate the initial comment block
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wxString commentBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_IMPLEMENTATION_COMMENT, this, GetDocument()->GetProject());
        wxString preambleBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_IMPLEMENTATION_PREAMBLE, this, GetDocument()->GetProject());
        if (preambleBlock.IsEmpty())
            preambleBlock = wxT("\n");
        str << commentBlock;
        str << preambleBlock;
        
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" includes\n");

        GenerateIncludesCPP(str);

        str << wbEND_SPECIAL_COMMENT << wxT(" includes\n\n");

        if (!headerFilename.IsEmpty())
            str << wxT("#include \"") << ExtractRelativeFilenameForInclusion(headerFilename, GetDocument()->GetProject()->GetProjectFolder(),
                                                                             wxPathOnly(sourceFilename)) << wxT("\"\n\n");

        str << wbBEGIN_SPECIAL_COMMENT << wxT(" XPM images\n\n");

        if (/* convertToXPM && */ !sm_useXRC)
        {
            wxArrayString imageFilenames;
            
            /// Finds all image filenames that are referenced by elements.
            FindAllReferencedImageFilenames(imageFilenames, wbIMAGE_BITMAP|wbIMAGE_ICON);
            
            /// Generate the XPMs from the list of image documents
            GenerateXPMs(imageFilenames, str, inlineImages, imageMode);
        }

        str << wbEND_SPECIAL_COMMENT << wxT(" XPM images\n");

        str << GenerateCPPTemplate();

        wbReplaceTabs(str, GetProject());

        if (!sourceFilename.IsEmpty() && !wxFileExists(sourceFilename))
        {
            if (!wbWriteText(sourceFilename, str, GetDocument()->GetProject(), clientData->m_sourceEncoding, true /* check equality */))
                return wxEmptyString;
            SetLastModifiedCPP(wxFileName(sourceFilename).GetModificationTime());
        }
    }
    else
    {
        // Read in the file, and replace what needs to be replaced
        wbSourceFile sourceFile(GetProject(), sourceFilename, clientData->m_sourceEncoding);
        sourceFile.SetCommentMarkers(wbBEGIN_SPECIAL_COMMENT, wbEND_SPECIAL_COMMENT);

        if (!sourceFile.Read())
            return wxEmptyString;

        // Apply any pending code changes.
        ApplyCodeChanges(sourceFile, this);

        // Generate 'includes' section listing all relevant
        // include files
        wxString strIncludes;
        GenerateIncludesCPP(strIncludes);
        sourceFile.InsertSection(wxT("includes"), strIncludes);
        
        if (/* convertToXPM && */ !sm_useXRC)
        {
            wxArrayString imageFilenames;
            
            /// Finds all image filenames that are referenced by elements.
            FindAllReferencedImageFilenames(imageFilenames, wbIMAGE_BITMAP|wbIMAGE_ICON, (convertToXPM != true) /* xpms only */);

            wxString strImages;
            
            /// Generate the XPMs from the list of image documents
            GenerateXPMs(imageFilenames, strImages, inlineImages, imageMode);
            sourceFile.InsertSection(wxT("XPM images"), strImages);
        }
        else
        {
            sourceFile.InsertSection(wxT("XPM images"), wxT(""));
        }

        wxString className = GetPropertyString(wxT("Class"));
        wxString baseClassName = GetCustomizedCPPBaseClassName();
        
        wxString implementApp;
        if (baseClassName == wxT("wxAppConsole"))
            implementApp = wxT("IMPLEMENT_APP_CONSOLE( ") + className + wxT(" )");
        else
            implementApp = wxT("IMPLEMENT_APP( ") + className + wxT(" )");
        sourceFile.InsertSection(wxT("implement app"), implementApp);
        
        // See in particular wbDialogProxy::GenerateCPPCode()
        int genStyle = wbCODE_SIZER;
        if (sm_useXRC)
            genStyle |= wbCODE_XRC;
        else
            genStyle |= wbCODE_CPP;
        
        wxString strInit = GenerateAppInit();
        sourceFile.InsertSection(className + wxT(" initialisation"), strInit);
        
        wxString strExit = GenerateAppExit();
        sourceFile.InsertSection(className + wxT(" cleanup"), strExit);
        
        wxString strInitialisation;
#if wbUSE_VARIABLE_EDITOR
        GenerateCustomMemberVariablesInitialisations(strInitialisation);
        GenerateMemberVariableInitialisation(this, strInitialisation, 0);
#endif
#if wbUSE_ONLINE_HELP_SUPPORT
        strInitialisation << GenerateOnlineHelpVariableInit();
#endif
        sourceFile.InsertSection(className + wxT(" member initialisation"), strInitialisation);

#if wbUSE_ONLINE_HELP_SUPPORT    
        InsertOnlineHelpFunctionDefinitions(sourceFile);
#endif

        // Insert OnRun function
        if (baseClassName == wxT("wxAppConsole"))
        {
            wxString onRunSignature = wxT("*int*") + className + wxT("::OnRun(*");
            // Do we have this function in the .cpp file? If not, let's
            // insert it.
            int line = 0;
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
            if (!sourceFile.FindTextInSource(onRunSignature, line))
            {
                wxString onRunStr;
                
                onRunStr << InstantiateFunctionImplTemplate(wxT("Run the application"), dialogModule);
                onRunStr << wxT("int") << functionTypeWhiteSpace << className << wxT("::OnRun()\n{\n\t// Insert your console application code here\n\treturn 0;\n}\n");
                sourceFile.AppendAsLines(onRunStr);
            }
        }

        sm_emittedEventHandlers.Clear();
        sm_emittedEventHandlersPlatform.Clear();
        
        wxString eventHandlers;
        GenerateEventHandlers(eventHandlers, genStyle, true, & sourceFile, 0);
        if (!eventHandlers.IsEmpty())
        {
            eventHandlers << wxT("\n");
            sourceFile.AppendAsLines(eventHandlers, -1);
        }
        wxString eventTableEntries;
        GenerateEventTableEntries(eventTableEntries, 0, NULL);
        sourceFile.InsertSection(className + wxT(" event table entries"), eventTableEntries);
        
        {
            wxLogNull logNull;
            while (!sourceFile.Write(GetDocument() ? GetDocument()->GetProject() : (pmProject*) NULL,
                                     wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), (const wxChar*) sourceFilename);
                if (wxGetApp().IsNonInteractive())
                {
                    wxFprintf(stderr, wxT("%s\n"), msg.c_str());
                    return wxEmptyString;
                }
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION))
                    return wxEmptyString;
            }
        }

        // Now read the whole thing into memory to return
        // to the calling app.
        wbReadText(sourceFilename, str, clientData->m_sourceEncoding);

        wxLogNull logNull;
        SetLastModifiedCPP(wxFileName(sourceFilename).GetModificationTime());
    }

    return str;
}

/// Get all the individual window XRC files
static bool wbGetXRCResourceFilenames(pmProject* project, wxArrayString& filenames, pmDocument* doc)
{
    if (!doc)
    {
        doc = project->GetProjectRootNode();
    }

    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);

    if (dialogDoc)
    {
        wbProxy* proxy = dialogDoc->GetProxy();
        if (proxy)
        {
            wxString xrcFilenameRelative = proxy->GetXRCFilename(true);
            
            if (!xrcFilenameRelative.IsEmpty())
            {
                xrcFilenameRelative.Replace(wxT("\\"), wxT("/"));
                filenames.Add(xrcFilenameRelative);
            }
        }
    }

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        wbGetXRCResourceFilenames(project, filenames, child);
        node = node->GetNext();
    }

    return true;
}


/// Generate application initialisation
wxString wbAppProxy::GenerateAppInit()
{
    wxString str;
    str << wxT("\t// Remove the comment markers above and below this block\n");
    str << wxT("\t// to make permanent changes to the code.\n\n");

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    pmProject* project = GetDocument()->GetProject();
    wxASSERT( project != NULL );
    if (!project)
        return wxEmptyString;

    int codeStyle = 0;
    if (sm_useXRC)
        codeStyle |= wbCODE_XRC;
    else
        codeStyle |= wbCODE_CPP;

    if (sm_useXRC)
    {
        str << wxT("\twxXmlResource::Get()->InitAllHandlers();\n");
        str << wxT("\twxFileSystem::AddHandler(new wxZipFSHandler);\n");

        wbDialogModuleClientData* clientData = GetClientData();

        if (!clientData->m_xrcFilename.IsEmpty())
        {
            // TODO: these filenames should be relative to the working directory.
            // Unfortunately the working directory may change according to configuration;
            // so maybe make it project-wide.

            if (clientData->m_useResourceArchive && !clientData->m_resourceArchive.IsEmpty())
            {
                str << wxT("\twxString archive = wxT(\"") << clientData->m_resourceArchive << wxT("\");\n");
                str << wxT("\twxString url = wxFileSystem::FileNameToURL(archive);\n");
                str << wxT("\twxXmlResource::Get()->Load(url);\n");
            }
            else if (clientData->m_useResourceCPP && !clientData->m_resourceCPP.IsEmpty())
            {
                str << wxT("\textern void InitXmlResource();\n");
                str << wxT("\tInitXmlResource();\n");
            }
            else
            {
                wxString filename = clientData->m_xrcFilename;
                filename.Replace(wxT("\\"), wxT("/"));
                str << wxT("\twxXmlResource::Get()->Load(wxT(\"") << filename << wxT("\"));\n");
            }
        }
        else
        {
            // Using individual XRC files
            wxArrayString xrcFilenames;
            if (wbGetXRCResourceFilenames(project, xrcFilenames, NULL))
            {
                if (clientData->m_useResourceCPP && !clientData->m_resourceCPP.IsEmpty())
                {
                    str << wxT("\textern void InitXmlResource();\n");
                    str << wxT("\tInitXmlResource();\n");
                }
                else if (clientData->m_useResourceArchive && !clientData->m_resourceArchive.IsEmpty())
                {
                    // Loads all XRC files within the archive, automatically
                    str << wxT("\twxString archive = wxT(\"") << clientData->m_resourceArchive << wxT("\");\n");
                    str << wxT("\twxString url = wxFileSystem::FileNameToURL(archive);\n");
                    str << wxT("\twxXmlResource::Get()->Load(url);\n");
                }
                else
                {
                    size_t i;
                    for (i = 0; i < xrcFilenames.GetCount(); i++)
                    {
                        wxString xrcFilename = xrcFilenames[i];
                        
                        xrcFilename.Replace(wxT("\\"), wxT("/"));
                        str << wxT("\twxXmlResource::Get()->Load(wxT(\"") << xrcFilename << wxT("\"));\n");
                    }
                }
            }
        }
        str << wxT("\n");
    }

    str << wxT("#if wxUSE_XPM\n\twxImage::AddHandler(new wxXPMHandler);\n#endif\n");
    str << wxT("#if wxUSE_LIBPNG\n\twxImage::AddHandler(new wxPNGHandler);\n#endif\n");
    str << wxT("#if wxUSE_LIBJPEG\n\twxImage::AddHandler(new wxJPEGHandler);\n#endif\n");
    str << wxT("#if wxUSE_GIF\n\twxImage::AddHandler(new wxGIFHandler);\n#endif\n");

#if wbUSE_ONLINE_HELP_SUPPORT
    str << GenerateOnlineHelpControllerInit();
#endif

    wxString mainWindowIdName = GetPropertyString(wxT("Main window"));
    if (!mainWindowIdName.IsEmpty())
    {

        if (dialogModule && project)
        {
            wbProxy* proxy = dialogModule->FindWindowByIdName(project, mainWindowIdName);
            if (proxy && (proxy->IsKindOf(CLASSINFO(wbFrameProxy)) ||
                          proxy->IsKindOf(CLASSINFO(wbDialogProxy)) ||
                          proxy->IsKindOf(CLASSINFO(wbWizardProxy))))
            {
                wxString className = proxy->GetPropertyString(wxT("Class"));
                wxString idName = proxy->MakeScopedIdNameIfIndependent(proxy->GetPropertyString(wxT("Id name")), codeStyle);
                if (codeStyle & wbCODE_XRC)
                    idName = MakeXRCId(idName);
                wxString label = proxy->GetPropertyString(wxT("Title"));

                if (proxy->IsKindOf(CLASSINFO(wbWizardProxy)))
                {
                    str << wxT("\t") << className << wxT("* mainWindow = new ") << className << wxT("(NULL);\n");
                    // str << idName << wxT(");\n");

                    str << wxT("\tmainWindow->Run();\n");
                    str << wxT("\tmainWindow->Destroy();\n");
                }
                else if (proxy->IsKindOf(CLASSINFO(wbFrameProxy)) ||
                    proxy->IsKindOf(CLASSINFO(wbDialogProxy)))
                {
                    if (proxy->IsKindOf(CLASSINFO(wbFrameProxy)))
                    {
                        wbFrameProxy* frameProxy = (wbFrameProxy*) proxy;
                        str << frameProxy->GenerateCPPCreationCode(wxT("mainWindow"), wxT("NULL"), wbCODE_CPP);
                    }
                    else
                    {
                        str << wxT("\t") << className << wxT("* mainWindow = new ") << className << wxT("(NULL);\n");
                        // str << idName << wxT(", ") << GenerateQuotedString(label) << wxT(");\n");
                    }

                    if (proxy->IsKindOf(CLASSINFO(wbDialogProxy)) && proxy->GetPropertyBool(wxT("wxDIALOG_MODAL")))
                    {
                        str << wxT("\t/* int returnValue = */ mainWindow->ShowModal();\n\n");
                        str << wxT("\tmainWindow->Destroy();\n");
                        str << wxT("\t// A modal dialog application should return false to terminate the app.\n");
                        str << wxT("\treturn false;\n");
                    }
                    else
                        str << wxT("\tmainWindow->Show(true);\n");
                }
                          
            }
        }
    }

    return str;
}

/// Generate application cleanup
wxString wbAppProxy::GenerateAppExit()
{
    wxString baseClass = GetPropertyString(wxT("Base class"));
    wxString str;
#if wbUSE_ONLINE_HELP_SUPPORT
    str << GenerateOnlineHelpVariableCleanUp();
#endif
    str << wxT("\treturn ") << baseClass << wxT("::OnExit();\n");
    return str;
}

/// Generate the whole XRC fragment for this element: i.e., nothing
wxString wbAppProxy::GenerateXRC(bool WXUNUSED(useMemoryFS))
{
    return wxEmptyString;
}

/// Preview this top-level proxy.
bool wbAppProxy::Preview(wxWindow* parent, bool WXUNUSED(prototypeMode))
{
    // Always in prototype mode
    wxString mainWindowIdName = GetPropertyString(wxT("Main window"));
    if (!mainWindowIdName.IsEmpty())
    {
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        pmProject* project = GetDocument()->GetProject();
        wxASSERT( project != NULL );

        if (dialogModule && project)
        {
            wbProxy* proxy = dialogModule->FindWindowByIdName(project, mainWindowIdName);
            if (proxy)
            {
                if (proxy && proxy->GetDocument() && proxy->GetDocument()->GetFirstPreviewProxy())
                    return false;
                proxy->Preview(parent, true);
                return true;
            }
        }
    }

    return true;
}

/// Generates help variables
wxString wbAppProxy::GenerateOnlineHelpVariableDeclarations()
{
    wxString helpFilename = GetPropertyString(wxT("Help filename"));
    if (helpFilename.IsEmpty())
        return wxEmptyString;

    wxString str;
    str << wxT("\twxHelpControllerBase* m_helpController;\n");

    return str;
}

/// Generates help variable initialisation
wxString wbAppProxy::GenerateOnlineHelpVariableInit()
{
    wxString helpFilename = GetPropertyString(wxT("Help filename"));
    if (helpFilename.IsEmpty())
        return wxEmptyString;

    wxString str;
    str << wxT("\tm_helpController = NULL;\n");

    return str;
}

/// Generates help variable initialisation
wxString wbAppProxy::GenerateOnlineHelpVariableCleanUp()
{
    wxString helpFilename = GetPropertyString(wxT("Help filename"));
    if (helpFilename.IsEmpty())
        return wxEmptyString;

    wxString str;
    str << wxT("\tdelete m_helpController;\n");

    return str;
}

/// Generates help function declarations
wxString wbAppProxy::GenerateOnlineHelpFunctionDeclarations()
{
    wxString helpFilename = GetPropertyString(wxT("Help filename"));
    if (helpFilename.IsEmpty())
        return wxEmptyString;

    wxString str;
    str << InstantiateFunctionDeclTemplate(wxT("Returns the help controller"));
    str << wxT("\twxHelpControllerBase* GetHelpController() { return m_helpController; }\n\n");

    str << InstantiateFunctionDeclTemplate(wxT("Creates the help controller"));
    str << wxT("\twxHelpControllerBase* CreateHelpController();\n\n");

    str << InstantiateFunctionDeclTemplate(wxT("Shows help"));
    str << wxT("\tbool ShowHelp(const wxString& topic, wxWindow* modalWindow = NULL);\n\n");

    str << InstantiateFunctionDeclTemplate(wxT("Gets the help filename"));
    str << wxT("\twxString GetHelpFilename();\n\n");
    return str;
}

wxString wbAppProxy::GenerateOnlineHelpFunctionDefinitions()
{
    wxString helpFilename = GetPropertyString(wxT("Help filename"));
    if (helpFilename.IsEmpty())
        return wxEmptyString;

    wxString str;

    str << GenerateOnlineHelpFunctionDefinitionCreateController(false);
    str << GenerateOnlineHelpFunctionDefinitionShowHelp(false);
    str << GenerateOnlineHelpFunctionDefinitionGetHelpFile(false);

    return str;
}

wxString wbAppProxy::GenerateOnlineHelpFunctionDefinitionCreateController(bool bodyOnly)
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString str;

    if (!bodyOnly)
    {
        str << InstantiateFunctionImplTemplate(wxT("Creates the help controller"));
        str << wxT("wxHelpControllerBase* ") << className << wxT("::CreateHelpController()\n{\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" help controller creation\n");
    }

    wxString controllerClass = wxT("wxHelpController");
    if (UseHTMLHelpForAllPlatforms())
        controllerClass = wxT("wxHtmlHelpController");

    str << wxT("\twxHelpControllerBase* helpController = new ") << controllerClass << wxT("();\n");
    str << wxT("\thelpController->Initialize(GetHelpFilename());\n");
    str << wxT("\treturn helpController;\n");
    if (!bodyOnly)
    {
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" help controller creation\n");
        str << wxT("}\n\n");
    }

    return str;
}

wxString wbAppProxy::GenerateOnlineHelpFunctionDefinitionShowHelp(bool bodyOnly)
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString str;

    if (!bodyOnly)
    {
        str << InstantiateFunctionImplTemplate(wxT("Shows help"));
        str << wxT("bool ") << className << wxT("::ShowHelp(const wxString& topicName, wxWindow* modalWindow)\n{\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" show help\n");
    }

    bool alwaysUseHtmlHelp = UseHTMLHelpForAllPlatforms();

    if (!alwaysUseHtmlHelp)
    {
        str << wxT("// Use 'modal help' only where wxHTMLHelpController is being used\n");
        str << wxT("#ifndef __WXMSW__\n");
    }

    str << wxT("\tif (modalWindow)\n");
    str << wxT("\t{\n\t\twxHtmlModalHelp modalHelp(modalWindow, topicName, GetHelpFilename());\n");
    str << wxT("\t\treturn true;\n");
    str << wxT("\t}\n");

    if (!alwaysUseHtmlHelp)
        str << wxT("#endif\n");
    str << wxT("\n");

    str << wxT("\tif (topicName.IsEmpty())\n\t\treturn GetHelpController()->DisplayContents();\n");
    str << wxT("\telse\n\t\treturn GetHelpController()->DisplaySection(topicName);\n");
    if (!bodyOnly)
    {
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" show help\n");
        str << wxT("}\n\n");
    }

    return str;
}

wxString wbAppProxy::GenerateOnlineHelpFunctionDefinitionGetHelpFile(bool bodyOnly)
{
    wxString helpFilename = GetPropertyString(wxT("Help filename"));
    wxString className = GetPropertyString(wxT("Class"));
    wxString str;

    if (!bodyOnly)
    {
        str << InstantiateFunctionImplTemplate(wxT("Returns the help filename"));
        str << wxT("wxString ") << className << wxT("::GetHelpFilename()\n{\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" get help filename\n");
    }
    // TODO: make filename easily customisable, and make attempt to get app directory.
    // First step is to have a separate function returning the help filename.

    helpFilename.Replace(wxT("\\"), wxT("/"));

    str << wxT("\treturn wxT(\"") << helpFilename << wxT("\");\n");
    if (!bodyOnly)
    {
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" get help filename\n");
        str << wxT("}\n\n");
    }

    return str;
}

/// Generates/inserts help function definitions
bool wbAppProxy::InsertOnlineHelpFunctionDefinitions(wbSourceFile& sourceFile)
{
    wxString helpFilename = GetPropertyString(wxT("Help filename"));
    if (helpFilename.IsEmpty())
        return false;

    wxString className = GetPropertyString(wxT("Class"));

    wxString createControllerSignature = wxT("*") + className + wxT("*::CreateHelpController(*");

    // Do we have this function in the .cpp file? If not, let's
    // insert it.
    int line = 0;
    if (!sourceFile.FindTextInSource(createControllerSignature, line))
    {
        wxString createControllerStr = GenerateOnlineHelpFunctionDefinitionCreateController(false);
        sourceFile.AppendAsLines(createControllerStr);
    }
    else
    {
        wxString createControllerStr = GenerateOnlineHelpFunctionDefinitionCreateController(true);
        sourceFile.InsertSection(className + wxT(" help controller creation"), createControllerStr);
    }

    wxString showHelpSignature = wxT("*") + className + wxT("*::ShowHelp(*");

    line = 0;
    if (!sourceFile.FindTextInSource(showHelpSignature, line))
    {
        wxString showHelpStr = GenerateOnlineHelpFunctionDefinitionShowHelp(false);
        sourceFile.AppendAsLines(showHelpStr);
    }
    else
    {
        wxString showHelpStr = GenerateOnlineHelpFunctionDefinitionShowHelp(true);
        sourceFile.InsertSection(className + wxT(" show help"), showHelpStr);
    }

    wxString getHelpFileSignature = wxT("*") + className + wxT("*::GetHelpFilename(*");

    line = 0;
    if (!sourceFile.FindTextInSource(getHelpFileSignature, line))
    {
        wxString getHelpFileStr = GenerateOnlineHelpFunctionDefinitionGetHelpFile(false);
        sourceFile.AppendAsLines(getHelpFileStr);
    }
    else
    {
        wxString getHelpFileStr = GenerateOnlineHelpFunctionDefinitionGetHelpFile(true);
        sourceFile.InsertSection(className + wxT(" get help filename"), getHelpFileStr);
    }

    return true;
}

/// Generates help controller initialisation code
wxString wbAppProxy::GenerateOnlineHelpControllerInit()
{
    wxString helpFilename = GetPropertyString(wxT("Help filename"));
    if (helpFilename.IsEmpty())
        return wxEmptyString;

    wxString str;
    str << wxT("\tm_helpController = CreateHelpController();\n");
    return str;
}

/// HTML Help for all platforms?
bool wbAppProxy::UseHTMLHelpForAllPlatforms()
{
    wxString helpFilename = GetPropertyString(wxT("Help filename"));
    if (helpFilename.IsEmpty())
        return false;

    wxString ext = wbGetExtension(helpFilename);
    if (ext.IsEmpty())
        return false;
    else if (ext.Lower() == wxT("htb") || ext.Lower() == wxT("zip"))
        return true;
    else
        return false;
}
