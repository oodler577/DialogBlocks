/////////////////////////////////////////////////////////////////////////////
// Name:        wbdataexchangeclassmanager.cpp
// Purpose:     Class manipulation for data exchange class
// Author:      Julian Smart
// Modified by:
// Created:     2007-06-29
// RCS-ID:      $Id: wbdataexchangeclassmanager.cpp,v 1.5 2007/10/17 09:04:37 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wbmodule.h"
#include "wbutils.h"
#include "wbdataexchangeclassmanager.h"
#include "wbproxy.h"
#include "wbdocview.h"
#include "sourcefile.h"
#include "fileutils/fileutils.h"

/*!
 * wbDataExchangeClassManager
 */

/// Constructors and destructors
wbDataExchangeClassManager::wbDataExchangeClassManager(wbProxy* proxy)
{
    Init();

    m_proxy = proxy;
    m_project = proxy->GetDocument()->GetProject();
    m_className = proxy->GetPropertyString(wbDATA_EXCHANGE_CLASS_NAME);
    m_baseClassName = wxT("wxObject");
    
    m_implementationFilenameRelative = proxy->GetPropertyString(wbDATA_EXCHANGE_IMPLEMENTATION_FILENAME);
    m_headerFilenameRelative = proxy->GetPropertyString(wbDATA_EXCHANGE_HEADER_FILENAME);

    m_implementationFilename = proxy->GetAbsoluteFilename(m_implementationFilenameRelative);
    m_headerFilename = proxy->GetAbsoluteFilename(m_headerFilenameRelative);
}

wbDataExchangeClassManager::~wbDataExchangeClassManager()
{
}

/// Initialisation
void wbDataExchangeClassManager::Init()
{
    wbClassManager::Init();

    m_proxy = NULL;
}

/// Create implementation
bool wbDataExchangeClassManager::CreateImplementationFile()
{
    wxString str;

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wbDialogModuleClientData* clientData = m_proxy->GetClientData();

    wxString functionTypeWhiteSpace(m_proxy->GetFunctionReturnTypeWhitespace());

    // Generate the initial comment block
    wxString headerFilename = wxFileNameFromPath(m_headerFilename);
    wxString sourceFilename = wxFileNameFromPath(m_implementationFilename);

    wxString commentBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_IMPLEMENTATION_COMMENT, headerFilename, sourceFilename, wxEmptyString, m_project);
    wxString preambleBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_IMPLEMENTATION_PREAMBLE, headerFilename, sourceFilename, wxEmptyString, m_project);

    str << commentBlock;
    str << dialogModule->GenerateIntrusiveCodeComment(wbDIALOGBLOCKS_COMMENT_HEADER);
    str << preambleBlock;

    str << wbBEGIN_SPECIAL_COMMENT << wxT(" includes\n");
    
    str << GenerateImplementationIncludes();
    
    str << wbEND_SPECIAL_COMMENT << wxT(" includes\n\n");

    // Generate IMPLEMENT macros
    // str << wxT("/*!\n * ") << className << wxT(" type definition\n */\n\n");
    str << m_proxy->InstantiateFunctionImplTemplate(m_className + wxT(" type definition"), dialogModule);
    
    wxString implementClass = true /* IsDynamic() */ ? wxT("IMPLEMENT_DYNAMIC_CLASS") : wxT("IMPLEMENT_CLASS");
    str << implementClass << wxT("( ") << m_className << wxT(", ") << m_baseClassName << wxT(" )\n");
    
    // Generate default constructor

    str << m_proxy->InstantiateFunctionImplTemplate(wxT("Default constructor for ") + m_className, dialogModule);
    str << m_className << wxT("::") << m_className << wxT("()\n");
    str << wxT("{\n\tInit();\n}\n");
    
    // Generate copy constructor

    str << m_proxy->InstantiateFunctionImplTemplate(wxT("Copy constructor for ") + m_className, dialogModule);
    str << m_className << wxT("::") << m_className << wxT("(const ") << m_className << wxT("& data)\n");
    str << wxT("{\n");
    str << wxT("\tInit();\n\tCopy(data);\n");
    str << wxT("}\n");
    
    // Generate destructor

    str << m_proxy->InstantiateFunctionImplTemplate(wxT("Destructor for ") + m_className, dialogModule);
    str << m_className << wxT("::~") << m_className << wxT("()\n");
    str << wxT("{\n}\n");
    
    // Generate assignment operator

    str << m_proxy->InstantiateFunctionImplTemplate(wxT("Assignment operator for ") + m_className, dialogModule);
    str << wxT("void") << functionTypeWhiteSpace << m_className << wxT("::") << wxT("operator=(const ") << m_className << wxT("& data)\n");
    str << wxT("{\n");
    str << wxT("\tCopy(data);\n");
    str << wxT("}\n");
    
    // Generate equality operator

    str << m_proxy->InstantiateFunctionImplTemplate(wxT("Equality operator for ") + m_className, dialogModule);
    str << wxT("bool") << functionTypeWhiteSpace << m_className << wxT("::") << wxT("operator==(const ") << m_className << wxT("& data) const\n");
    str << wxT("{\n");
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << m_className << wxT(" equality operator\n");
    str << GenerateEqualityOperatorContent();
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << m_className << wxT(" equality operator\n");
    str << wxT("\treturn true;\n");
    str << wxT("}\n");
    
    // Generate copy function

    str << m_proxy->InstantiateFunctionImplTemplate(wxT("Copy function for ") + m_className, dialogModule);
    str << wxT("void") << functionTypeWhiteSpace << m_className << wxT("::") << wxT("Copy(const ") << m_className << wxT("& data)\n");
    str << wxT("{\n");
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << m_className << wxT(" copy function\n");
    str << GenerateCopyFunctionContent();
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << m_className << wxT(" copy function\n");
    str << wxT("}\n");
    
    // Generate Init() function
    str << m_proxy->InstantiateFunctionImplTemplate(wxT("Member initialisation for ") + m_className, dialogModule);
    str << wxT("void") << functionTypeWhiteSpace << m_className << wxT("::") << wxT("Init()\n");
    str << wxT("{\n");
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << m_className << wxT(" member initialisation\n");
    str << GenerateInitFunctionContent();
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << m_className << wxT(" member initialisation\n");
    str << wxT("}\n");

    wbReplaceTabs(str, m_project);

    return wbWriteText(GetImplementationFilename(), str, m_project, clientData->m_sourceEncoding, true);
}

/// Regenerate implementation (fill in comment blocks)
bool wbDataExchangeClassManager::RegenerateImplementationFile()
{
    if (m_implementationFilename.IsEmpty())
        return false;

    if (!ImplementationExists())
        return CreateImplementationFile();
    else
    {
        // Read in the file, and replace what needs to be replaced

        wbDialogModuleClientData* clientData = m_proxy->GetClientData();

        wbSourceFile sourceFile(m_project, m_implementationFilename, clientData->m_sourceEncoding);
        sourceFile.SetCommentMarkers(wbBEGIN_SPECIAL_COMMENT, wbEND_SPECIAL_COMMENT);
        
        if (!sourceFile.Read())
            return false;

        wxString includes = GenerateImplementationIncludes();
        sourceFile.InsertSection(m_className + wxT(" includes"), includes);

        wxString equalityOp = GenerateEqualityOperatorContent();
        sourceFile.InsertSection(m_className + wxT(" equality operator"), equalityOp);

        wxString copyFunction = GenerateCopyFunctionContent();
        sourceFile.InsertSection(m_className + wxT(" copy function"), copyFunction);

        wxString memberInit = GenerateInitFunctionContent();
        sourceFile.InsertSection(m_className + wxT(" member initialisation"), memberInit);

        {
            wxLogNull logNull;
            while (!sourceFile.Write(m_project, wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), m_implementationFilename.c_str());
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
                    return false;
            }
        }        
    }

    return true;
}

/// Create header
bool wbDataExchangeClassManager::CreateHeaderFile()
{
    if (m_headerFilename.IsEmpty())
        return false;

    wxString str;

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wbDialogModuleClientData* clientData = m_proxy->GetClientData();

    wxString functionTypeWhiteSpace(m_proxy->GetFunctionReturnTypeWhitespace());

    // Generate the initial comment block
    wxString headerFilename = wxFileNameFromPath(m_headerFilename);
    wxString sourceFilename = wxFileNameFromPath(m_implementationFilename);

    wxString commentBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_HEADER_COMMENT, headerFilename, sourceFilename, wxEmptyString, m_project);
    wxString preambleBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_HEADER_PREAMBLE, headerFilename, sourceFilename, wxEmptyString, m_project);

    str << commentBlock;
    str << dialogModule->GenerateIntrusiveCodeComment(wbDIALOGBLOCKS_COMMENT_HEADER);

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

    str << wxT("/*!\n * ") << m_className << wxT(" class declaration\n */\n\n");
 
    if (m_baseClassName.IsEmpty())
        str << wxT("class ") << m_className;
    else
        str << wxT("class ") << m_className << wxT(": public ") << m_baseClassName;

    str << wxT("\n{    \n");

    // Generate friend
    wxString windowClassName = m_proxy->GetPropertyString(wxT("Class"));
    str << wxT("\tfriend class ") << windowClassName << wxT(";\n");

    if (true) // IsDynamic())
        str << wxT("\tDECLARE_DYNAMIC_CLASS( ") ;
    else
        str << wxT("\tDECLARE_CLASS( ") ;
    str << m_className << wxT(" )\n");
    
    str << wxT("public:\n");
    
    // Generate default constructor

    str << m_proxy->InstantiateFunctionDeclTemplate(wxT("Default constructor for ") + m_className, dialogModule);
    str << wxT("\t") << m_className << wxT("();\n\n");
    
    // Generate copy constructor

    str << m_proxy->InstantiateFunctionDeclTemplate(wxT("Copy constructor for ") + m_className, dialogModule);
    str << wxT("\t") << m_className << wxT("(const ") << m_className << wxT("& data);\n\n");
    
    // Generate destructor

    str << m_proxy->InstantiateFunctionDeclTemplate(wxT("Destructor for ") + m_className, dialogModule);
    str << wxT("\t~") << m_className << wxT("();\n\n");
    
    // Generate assignment operator

    str << m_proxy->InstantiateFunctionDeclTemplate(wxT("Assignment operator for ") + m_className, dialogModule);
    str << wxT("\tvoid operator=(const ") << m_className << wxT("& data);\n\n");
    
    // Generate equality operator

    str << m_proxy->InstantiateFunctionDeclTemplate(wxT("Equality operator for ") + m_className, dialogModule);
    str << wxT("\tbool ") << wxT("operator==(const ") << m_className << wxT("& data) const;\n\n");
    
    // Generate copy function

    str << m_proxy->InstantiateFunctionDeclTemplate(wxT("Copy function for ") + m_className, dialogModule);
    str << wxT("\tvoid ") << wxT("Copy(const ") << m_className << wxT("& data);\n\n");
    
    str << m_proxy->InstantiateFunctionDeclTemplate(wxT("Initialises member variables"));
    str << wxT("\tvoid Init();\n\n");
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << m_className << wxT(" member function declarations\n");
    str << GenerateMemberFunctionDeclarations();
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << m_className << wxT(" member function declarations\n\n");

    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << m_className << wxT(" member variables\n");
    str << GenerateMemberVariableDeclarations();
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << m_className << wxT(" member variables\n");
    
    str << wxT("};\n\n");

    // Do the end for the exclusion code
    if (!exclusionSymbol.IsEmpty())
    {
        str << wxT("#endif\n");
        str << wxT("\t// ") << exclusionSymbol << wxT("\n");
    }
    
    wbReplaceTabs(str, m_project);

    return wbWriteText(GetHeaderFilename(), str, m_project, clientData->m_sourceEncoding, true);
}

/// Regenerate header (fill in comment blocks)
bool wbDataExchangeClassManager::RegenerateHeaderFile()
{
    if (m_headerFilename.IsEmpty())
        return false;

    if (!HeaderExists())
        return CreateHeaderFile();
    else
    {
        // Read in the file, and replace what needs to be replaced

        wbDialogModuleClientData* clientData = m_proxy->GetClientData();

        wbSourceFile sourceFile(m_project, m_headerFilename, clientData->m_sourceEncoding);
        sourceFile.SetCommentMarkers(wbBEGIN_SPECIAL_COMMENT, wbEND_SPECIAL_COMMENT);
        
        if (!sourceFile.Read())
            return false;

        wxString memberFunctions = GenerateMemberFunctionDeclarations();
        sourceFile.InsertSection(m_className + wxT(" member function declarations"), memberFunctions);

        wxString memberVariables = GenerateMemberVariableDeclarations();
        sourceFile.InsertSection(m_className + wxT(" member variables"), memberVariables);

        {
            wxLogNull logNull;
            while (!sourceFile.Write(m_project, wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), m_headerFilename.c_str());
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
                    return false;
            }
        }        
    }

    return true;
}

/// Generate equality operator content
wxString wbDataExchangeClassManager::GenerateEqualityOperatorContent()
{
    if (!m_proxy->GetPertinentProxy()->GetDocument())
        return wxEmptyString;

    wxString str;

    size_t i;
    for (i = 0; i < m_proxy->GetPertinentProxy()->GetDocument()->GetMemberVariables().GetCount(); i++)
    {
        wxString var = m_proxy->GetPertinentProxy()->GetDocument()->GetMemberVariables()[i];
        wxString varName, varDefaultValue, varType, varRootName, comment;
        int accessType = 0;
        bool useDataClass = false;
        wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
        if (useDataClass)
            str << wxT("\t if (!(") << varName << wxT(" == data.") << varName << wxT(")) return false;\n");
    }

    return str;
}

/// Generate copy function operator content
wxString wbDataExchangeClassManager::GenerateCopyFunctionContent()
{
    if (!m_proxy->GetPertinentProxy()->GetDocument())
        return wxEmptyString;

    wxString str;

    size_t i;
    for (i = 0; i < m_proxy->GetPertinentProxy()->GetDocument()->GetMemberVariables().GetCount(); i++)
    {
        wxString var = m_proxy->GetPertinentProxy()->GetDocument()->GetMemberVariables()[i];
        wxString varName, varDefaultValue, varType, varRootName, comment;
        int accessType = 0;
        bool useDataClass = false;
        wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
        if (useDataClass)
            str << wxT("\t") << varName << wxT(" = data.") << varName << wxT(";\n");
    }

    return str;
}

/// Generate init function operator content
wxString wbDataExchangeClassManager::GenerateInitFunctionContent()
{
    if (!m_proxy->GetPertinentProxy()->GetDocument())
        return wxEmptyString;

    wxString str;

    size_t i;
    for (i = 0; i < m_proxy->GetPertinentProxy()->GetDocument()->GetMemberVariables().GetCount(); i++)
    {
        wxString var = m_proxy->GetPertinentProxy()->GetDocument()->GetMemberVariables()[i];
        wxString varName, varDefaultValue, varType, varRootName, comment;
        int accessType = 0;
        bool useDataClass = false;
        wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
        if (useDataClass && !varDefaultValue.IsEmpty())
            str << wxT("\t") << varName << wxT(" = ") << varDefaultValue << wxT(";\n");
    }

    return str;
}

/// Generate member function declarations
wxString wbDataExchangeClassManager::GenerateMemberFunctionDeclarations()
{
    if (!m_proxy->GetPertinentProxy()->GetDocument())
        return wxEmptyString;
    wxString str;

    size_t i;
    for (i = 0; i < m_proxy->GetPertinentProxy()->GetDocument()->GetMemberVariables().GetCount(); i++)
    {
        wxString var = m_proxy->GetPertinentProxy()->GetDocument()->GetMemberVariables()[i];
        wxString varName, varDefaultValue, varType, varRootName, comment;
        int accessType = 0;
        bool useDataClass = false;
        wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
        if (useDataClass && !varRootName.IsEmpty())
        {
            str << wxT("\t") << varType << wxT(" Get") << varRootName << wxT("() const { return ") << varName << wxT(" ; }\n");
            str << wxT("\tvoid Set") << varRootName << wxT("(") << varType << wxT(" value) { ") << varName << wxT(" = value ; }\n\n");
        }
    }

    return str;
}

/// Generate member variable declarations
wxString wbDataExchangeClassManager::GenerateMemberVariableDeclarations()
{
    if (!m_proxy->GetPertinentProxy()->GetDocument())
        return wxEmptyString;

    wxString str;

    size_t i;
    wxArrayString accessNames[4], accessTypes[4], comments[4];

    // For now we're assuming that the variables in the window proxy are the ones
    // in the data object. Later, we'll distinguish between the two kinds.

    for (i = 0; i < m_proxy->GetPertinentProxy()->GetDocument()->GetMemberVariables().GetCount(); i++)
    {
        wxString var = m_proxy->GetPertinentProxy()->GetDocument()->GetMemberVariables()[i];
        wxString varName, varDefaultValue, varType, varRootName, comment;
        int accessType = 0;
        bool useDataClass = false;
        wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
        if (useDataClass)
        {
            if (accessType < 0 || accessType > 3)
                accessType = 0;
            
            accessNames[accessType].Add(varName);
            accessTypes[accessType].Add(varType);
            comments[accessType].Add(comment);
        }
    }

    for (i = 0; i < 4; i++)
    {
        if (accessNames[i].GetCount() > 0)
        {
            wxString accessName;
            if (i == (size_t) wbVARIABLE_ACCESS_PUBLIC)
                accessName = wxT("public:");
            else if (i == (size_t) wbVARIABLE_ACCESS_PRIVATE)
                accessName = wxT("private:");
            else if (i == (size_t) wbVARIABLE_ACCESS_PROTECTED)
                accessName = wxT("protected:");

            if (!accessName.IsEmpty())
                str << accessName << wxT("\n");

            int k;
            for (k = 0; k < (int) accessNames[i].GetCount(); k++)
            {
                str << wxT("\t") << accessTypes[i][k] << wxT(" ") << accessNames[i][k] << wxT(";");
                if (!comments[i][k].IsEmpty())
                    str << wxT(" // ") << comments[i][k];
                str << wxT("\n");
            }
        }
    }

    return str;
}

/// Generate includes for implementation file
wxString wbDataExchangeClassManager::GenerateImplementationIncludes()
{
    if (!m_proxy->GetPertinentProxy()->GetDocument())
        return wxEmptyString;

    wxString str;

    str << wxT("#include \"") << m_headerFilenameRelative << wxT("\"\n\n");

    return str;
}

#if 0

/// Insert the given function into the class declaration
bool wbDataExchangeClassManager::InsertMemberFunctionIntoDeclaration(wbSourceFile& headerFile, const wxString& functionDeclaration, const wxString& comment,
                                                                     const wxString& returnType, const wxString& functionName)
{
    wxString windowClassName = m_proxy->GetPropertyString(wxT("Class"));

    if (!m_proxy)
        return false;

    int line = -1;
    if (headerFile.FindMemberFunctionInDeclaration(windowClassName, returnType, functionName, line))
    {
        return true;
    }

    int sectionStart = -1, sectionEnd = -1;
    if (headerFile.FindSection(windowClassName + wxT(" event handler declarations"), sectionStart, sectionEnd))
    {
        if (sectionStart > 0)
        {
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            wxString str;
            str << m_proxy->InstantiateFunctionDeclTemplate(comment, dialogModule);
            str << wxT("\t") << functionDeclaration << wxT("\n\n");

            return headerFile.AppendAsLines(str, sectionStart);
        }
        else
            return false;
    }
    else
        return false;
}
#endif

/// Insert the given function into the class declaration
bool wbDataExchangeClassManager::InsertTransferDataFunctions()
{
    wxString functionTypeWhiteSpace(m_proxy->GetFunctionReturnTypeWhitespace());
    wxString windowClassName = m_proxy->GetPropertyString(wxT("Class"));
    wxString windowBaseClassName = m_proxy->GetCPPBaseClassName();

    wbFunctionInfo info1;
    info1.SetFunctionName(wxT("TransferDataToWindow"));
    info1.SetReturnType(wxT("bool"));
    info1.SetParametersDeclaration(wxEmptyString);
    info1.SetParametersImpl(wxEmptyString);
    info1.SetComment(wxT("Transfer data to the window"));
    info1.SetVirtual(true);
    info1.SetBody(wxT("\treturn ") + windowBaseClassName + wxT("::TransferDataToWindow();\n"));

    wbFunctionInfo info2;
    info2.SetFunctionName(wxT("TransferDataFromWindow"));
    info2.SetReturnType(wxT("bool"));
    info2.SetParametersDeclaration(wxEmptyString);
    info2.SetParametersImpl(wxEmptyString);
    info2.SetComment(wxT("Transfer data from the window"));
    info2.SetVirtual(true);
    info2.SetBody(wxT("\treturn ") + windowBaseClassName + wxT("::TransferDataFromWindow();\n"));

    wbElementClassManager elementClassManager(m_proxy);
    wxString headerFilename = elementClassManager.GetHeaderFilename();
    wxString implementationFilename = elementClassManager.GetImplementationFilename();

    wbSourceFile sourceFileHeader;
    if (elementClassManager.ReadSourceFile(sourceFileHeader, headerFilename))
    {
        elementClassManager.InsertMemberFunctionIntoDeclaration(sourceFileHeader, info1);
        elementClassManager.InsertMemberFunctionIntoDeclaration(sourceFileHeader, info2);
        
        {
            wxLogNull logNull;
            while (!sourceFileHeader.Write(m_project, wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), headerFilename.c_str());
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
                    break;
            }
        }
    }

    wbSourceFile sourceFileImplementation;

    if (elementClassManager.ReadSourceFile(sourceFileImplementation, implementationFilename))
    {
        elementClassManager.InsertMemberFunctionIntoImplementation(sourceFileImplementation, info1);
        elementClassManager.InsertMemberFunctionIntoImplementation(sourceFileImplementation, info2);
        
        {
            wxLogNull logNull;
            while (!sourceFileImplementation.Write(m_project, wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), implementationFilename.c_str());
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
                    break;
            }
        }
    }

    return true;
}

/// Rename class
bool wbDataExchangeClassManager::RenameClass(const wxString& oldClassName, const wxString& newClassName)
{
    wbDialogModuleClientData* clientData = m_proxy->GetClientData();

    wxString functionTypeWhiteSpace(m_proxy->GetFunctionReturnTypeWhitespace());

    if (!m_headerFilename.IsEmpty() && wxFileExists(m_headerFilename))
    {
        wbSourceFile sourceFileHeader(m_project, m_headerFilename, clientData->m_sourceEncoding);
        sourceFileHeader.SetCommentMarkers(wbBEGIN_SPECIAL_COMMENT, wbEND_SPECIAL_COMMENT);
        
        if (sourceFileHeader.Read())
        {
            // Do the changes
            
            // Replace class in class declaration
            wxString searchFor = wxT("class ") + oldClassName + wxT(":");          
            wxString replaceWith = wxT("class ") + newClassName + wxT(":");
            sourceFileHeader.ReplaceText(searchFor, replaceWith);
            
            // Replace class in forward declaration
            searchFor = wxT("class ") + oldClassName + wxT(";");
            replaceWith = wxT("class ") + newClassName + wxT(";");
            sourceFileHeader.ReplaceText(searchFor, replaceWith);
            
            // Replace class in constructors
            searchFor = wxT(" ") + oldClassName + wxT("(");          
            replaceWith = wxT(" ") + newClassName + wxT("(");
            sourceFileHeader.ReplaceText(searchFor, replaceWith);
            
            // Replace class in denstructor
            searchFor = wxT("~") + oldClassName + wxT("(");          
            replaceWith = wxT("~") + newClassName + wxT("(");
            sourceFileHeader.ReplaceText(searchFor, replaceWith);
            
            // Replace class in event type definitions
            searchFor = wxT(" ") + oldClassName + wxT(" event table definition");          
            replaceWith = wxT(" ") + newClassName + wxT(" event table definition");            
            sourceFileHeader.ReplaceText(searchFor, replaceWith);
            
            // Replace class in class declaration
            searchFor = wxT(" ") + oldClassName + wxT(" class declaration");          
            replaceWith = wxT(" ") + newClassName + wxT(" class declaration");            
            sourceFileHeader.ReplaceText(searchFor, replaceWith);
            
            // Replace class in class type declaration
            searchFor = wxT("_CLASS( ") + oldClassName + wxT(" )");          
            replaceWith = wxT("_CLASS( ") + newClassName + wxT(" )");
            sourceFileHeader.ReplaceText(searchFor, replaceWith);
            
            // Replace class in parameters
            searchFor = wxT("const ") + oldClassName + wxT("&");          
            replaceWith = wxT("const ") + newClassName + wxT("&");
            sourceFileHeader.ReplaceText(searchFor, replaceWith);
            
            // Replace class in comment lines
            searchFor = wxString(wbBEGIN_SPECIAL_COMMENT) + wxT(" ") + oldClassName + wxT(" ");
            replaceWith = wxString(wbBEGIN_SPECIAL_COMMENT) + wxT(" ") + newClassName + wxT(" ");
            sourceFileHeader.ReplaceText(searchFor, replaceWith);
            
            searchFor = wxString(wbEND_SPECIAL_COMMENT) + wxT(" ") + oldClassName + wxT(" ");
            replaceWith = wxString(wbEND_SPECIAL_COMMENT) + wxT(" ") + newClassName + wxT(" ");
            sourceFileHeader.ReplaceText(searchFor, replaceWith);
            
            {
                wxLogNull logNull;
                while (!sourceFileHeader.Write(m_project, wxEmptyString, true))
                {
                    wxString msg;
                    msg.Printf(_("Could not save %s.\nTry again?"), m_headerFilename.c_str());
                    if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
                        break;
                }
            }
        }
    }

    if (!m_implementationFilename.IsEmpty() && wxFileExists(m_implementationFilename))
    {
        wbSourceFile sourceFileImplementation(m_project, m_implementationFilename, clientData->m_sourceEncoding);
        sourceFileImplementation.SetCommentMarkers(wbBEGIN_SPECIAL_COMMENT, wbEND_SPECIAL_COMMENT);
        
        if (sourceFileImplementation.Read())
        {
            // Replace class in function names
            wxString searchFor = functionTypeWhiteSpace + oldClassName + wxT("::");
            wxString replaceWith = functionTypeWhiteSpace + newClassName + wxT("::");            
            sourceFileImplementation.ReplaceText(searchFor, replaceWith);
            
            // Replace class in constructor
            searchFor = oldClassName + wxT("::") + oldClassName;
            replaceWith = newClassName + wxT("::") + newClassName;            
            sourceFileImplementation.ReplaceText(searchFor, replaceWith);

            // Replace class in destructor
            searchFor = oldClassName + wxT("::~") + oldClassName;
            replaceWith = newClassName + wxT("::~") + newClassName;            
            sourceFileImplementation.ReplaceText(searchFor, replaceWith);            
            
            // Replace class in event table or type declaration
            searchFor = wxT("( ") + oldClassName + wxT(",");          
            replaceWith = wxT("( ") + newClassName + wxT(",");            
            sourceFileImplementation.ReplaceText(searchFor, replaceWith);

            // Replace class in class type declaration
            searchFor = wxT("_CLASS( ") + oldClassName + wxT(" )");          
            replaceWith = wxT("_CLASS( ") + newClassName + wxT(" )");            
            sourceFileImplementation.ReplaceText(searchFor, replaceWith);
            
            // Replace class in parameters
            searchFor = wxT("const ") + oldClassName + wxT("&");          
            replaceWith = wxT("const ") + newClassName + wxT("&");
            sourceFileImplementation.ReplaceText(searchFor, replaceWith);
            
            // Replace class in comment lines
            searchFor = wxString(wbBEGIN_SPECIAL_COMMENT) + wxT(" ") + oldClassName + wxT(" ");
            replaceWith = wxString(wbBEGIN_SPECIAL_COMMENT) + wxT(" ") + newClassName + wxT(" ");
            sourceFileImplementation.ReplaceText(searchFor, replaceWith);
            
            searchFor = wxString(wbEND_SPECIAL_COMMENT) + wxT(" ") + oldClassName + wxT(" ");
            replaceWith = wxString(wbEND_SPECIAL_COMMENT) + wxT(" ") + newClassName + wxT(" ");
            sourceFileImplementation.ReplaceText(searchFor, replaceWith);
            

            {
                wxLogNull logNull;
                while (!sourceFileImplementation.Write(m_project, wxEmptyString, true))
                {
                    wxString msg;
                    msg.Printf(_("Could not save %s.\nTry again?"), m_implementationFilename.c_str());
                    if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
                        break;
                }
            }
        }
    }
    return true;
}

