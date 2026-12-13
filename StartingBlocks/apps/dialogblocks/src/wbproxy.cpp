/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxy.cpp
// Purpose:     Dialog control proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxy.cpp,v 1.77 2008/01/18 13:11:22 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/wfstream.h>
#include <wx/variant.h>
#include <wx/tokenzr.h>
#include <wx/filename.h>
#include <wx/sstream.h>
#include <wx/filename.h>

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmimage.h"
#include "guide/xpmwriter.h"

#include "datautils/datautils.h"
#include "fileutils/fileutils.h"

#include "wbdocview.h"
#include "wbpropeditor.h"
#include "wbproxy.h"
#include "wbproxycontrols.h"
#include "wbproxybooks.h"
#include "wbproxyframe.h"
#include "wbproxytoolbar.h"
#include "wbproxyapp.h"
#include "wbutils.h"
#include "wbxrcexporter.h"
#include "wbmodule.h"
#include "sourcefile.h"
#include "eventeditor.h"
#include "wbremovefunction.h"
#include "dialogblocks.h"
#include "symbols.h"

#if wbUSE_GRID_BAG_SIZER
#include "wx/gbsizer.h"
#endif

#if wbUSE_DATA_EXCHANGE
#include "wbdataexchangeclassmanager.h"
#endif

/*
 * wbProxy
 */

IMPLEMENT_CLASS(wbProxy, wxObject)

bool wbProxy::sm_translateStrings = true;
bool wbProxy::sm_makeUnicodeStrings = true;
bool wbProxy::sm_extractStrings = false;
bool wbProxy::sm_useXRC = false;
wxArrayString wbProxy::sm_standardIdentifierNames;
wxArrayInt wbProxy::sm_standardIdentifierIds;
wxArrayString wbProxy::sm_extractedStringNames;
wxArrayString wbProxy::sm_extractedStringValues;
int wbProxy::sm_extractedStringSymbolCount = 0;
wxArrayString wbProxy::sm_forwardDeclarationExclusions;
wxArrayString wbProxy::sm_emittedEventHandlers;
wxArrayString wbProxy::sm_emittedEventHandlersPlatform;

wbProxy::wbProxy()
{
    m_parent = NULL;
    m_document = NULL;
    m_companionProxy = NULL;
}

wbProxy::~wbProxy()
{
}

wbProxy::wbProxy(const wbProxy& proxy)
{
    m_document = NULL;
    m_parent = NULL;
    m_treeTitle = proxy.m_treeTitle;
    m_properties = proxy.GetProperties();
    m_gridPosition = proxy.m_gridPosition;
    m_gridSpan = proxy.m_gridSpan;
    m_companionProxy = NULL;

    SetDocument(proxy.GetDocument());
}

/// This only copies the properties.
void wbProxy::CopyObject(const wbProxy& proxy)
{
    m_properties = proxy.GetProperties();
    m_treeTitle = proxy.m_treeTitle;
    m_gridPosition = proxy.m_gridPosition;
    m_gridSpan = proxy.m_gridSpan;
    SetDocument(proxy.GetDocument());
}

/// Recursively deletes all chidren;
void wbProxy::Destroy(bool deleteWindows)
{
    // Depth-first, so that we don't have dangling
    // pointers when children get deleted implicitly.
    wxObjectList::compatibility_iterator node = m_children.GetFirst();
    while (node)
    {
        wbProxy* proxy = (wbProxy*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();
        proxy->Destroy(deleteWindows);

        node = next;

    }
    m_children.Clear();

    DoDestroy(deleteWindows);
    delete this;
}

/// Add the property if not found
wbProperty* wbProxy::AddProperty(const wxString& descr, const wxVariant& variant,
        const wxString& editorType,
        const wxString& groupName,
        const wxString& exclusivityGroupName,
        long styleValue)
{
    if (!GetProperties().FindProperty(variant.GetName()))
    {
        wbProperty* prop = GetProperties().AddProperty(
            new wbProperty(descr, variant, editorType, groupName, exclusivityGroupName, styleValue));
        return prop;
    }
    else
        return NULL;
}

/// Returns the title to be shown in the project tree.
wxString wbProxy::GetTreeTitle() const
{
#if 0
    if (GetDocument())
        return GetDocument()->GetName() ;
    else
#endif
        return m_treeTitle;
}

/// Returns the help file for this proxy
wxString wbProxy::GetClassHelpFile()
{
    wxString className = GetWindowKind();
    if (!className.IsEmpty())
    {
        className.MakeLower();
        return wxT("wx_") + className + wxT(".html");
    }
    return wxEmptyString;
}

/// Nulls the document point recursively
void wbProxy::NullDocuments()
{
    SetDocument(NULL);

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        childProxy->NullDocuments();

        node = node->GetNext();
    }
}


/// Creates windows/sizers for all children of this proxy.
bool wbProxy::CreateElements(bool inEditor)
{
    if (!IsVisibleForPlatform())
        return true;

    CreateElement(inEditor);

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        childProxy->CreateElements(inEditor);

        node = node->GetNext();
    }
    return true;
}

/// Clears window/sizer pointers for all children of this proxy.
bool wbProxy::ResetElements()
{
    ResetElement();

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        childProxy->ResetElements();

        node = node->GetNext();
    }
    return true;
}

/// Destroys window/sizer pointers for all children of this proxy.
bool wbProxy::DestroyElements()
{
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        childProxy->DestroyElements();

        node = node->GetNext();
    }

    DestroyElement();

    return true;
}

/// Redisplays the document from scratch
void wbProxy::RedisplayDocument()
{
    if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetProject())
    {
        pmDocument* rootDoc = GetPertinentProxy()->GetDocument()->GetProject()->GetProjectRootNode();
        if (rootDoc)
        {
            pmDocument* childDoc = GetPertinentProxy()->GetDocument();
            pmDocument* doc = childDoc->GetViewableDocument();
            
            if (doc == childDoc)
                childDoc = NULL;

            wbDialogView* view = wxDynamicCast(doc->GetView(), wbDialogView);
            if (view && view->GetDialogContainerWindow()->GetPropertyEditor())
            {
                view->GetDialogContainerWindow()->GetPropertyEditor()->CancelDelayedUpdate();
            }

            pmGetProjectManager().DisplayDocument(rootDoc, true);
            pmGetProjectManager().UndisplayDocument(doc, NULL);

            pmGetProjectManager().DisplayDocument(doc, true, childDoc);
        }
    }
}

/// Recreates the element hierarchy from this point.
void wbProxy::RecreateElementHierarchy()
{
    DestroyElements();
    ResetElements();
    CreateElements(true);
    if (GetParent())
        GetParent()->OnRecreateChild(this);
}

void wbProxy::UpdateTreeItem()
{
   if (GetPertinentProxy()->GetDocument() && (GetPertinentProxy()->GetDocument()->GetProxy() != this)) // don't do this if we're a preview proxy
       return;

   if (GetPertinentProxy()->GetDocument() && IsKindOf(CLASSINFO(wbWindowProxy)))
   {
        if (!IsKindOf(CLASSINFO(wbDialogProxy)) &&
            !IsKindOf(CLASSINFO(wbWizardProxy)) &&
            !IsKindOf(CLASSINFO(wbFrameProxy)))
        {
            wxString name = GetTreeTitle();
            if (name != GetPertinentProxy()->GetDocument()->GetName())
            {
                GetPertinentProxy()->GetDocument()->SetName(name);
                GetPertinentProxy()->GetDocument()->UpdateTreeItem();
            }
        }
    }
    else if (GetPertinentProxy()->GetDocument())
    {
        wxString name = GetTreeTitle();
#if 0
        wxString name = m_treeTitle;
        if (name.IsEmpty())
            name = GetTreeTitle();
#endif
        GetPertinentProxy()->GetDocument()->SetName(name);
        GetPertinentProxy()->GetDocument()->UpdateTreeItem();
    }
}

/// Initialize the tree item label and document name
void wbProxy::InitializeTreeItem()
{
    wxASSERT(false);
}

/// Add a child
void wbProxy::AddChild(wbProxy* proxy, wbProxy* insertAt)
{
    proxy->SetParent(this);

    if (insertAt)
    {
        wxObjectList::compatibility_iterator node = m_children.Find(insertAt);
        wxASSERT_MSG( (node != (wxObjectList::compatibility_iterator) NULL), wxT("Node cannot be NULL in AddChild") );

        m_children.Insert(node, proxy);
    }
    else
        m_children.Append(proxy);

    wbCustomCtrlProxy* customCtrlProxy = wxDynamicCast(proxy, wbCustomCtrlProxy);
    if (customCtrlProxy && (customCtrlProxy->GetImplementingProxy() != customCtrlProxy))
        customCtrlProxy->GetImplementingProxy()->SetParent(this);

    OnAddChild(proxy);
}

/// Remove a child (but don't delete it)
void wbProxy::RemoveChild(wbProxy* proxy)
{
    m_children.DeleteObject(proxy);
    proxy->SetParent(NULL);

    wbCustomCtrlProxy* customCtrlProxy = wxDynamicCast(proxy, wbCustomCtrlProxy);
    if (customCtrlProxy && (customCtrlProxy->GetImplementingProxy() != customCtrlProxy))
        customCtrlProxy->GetImplementingProxy()->SetParent(NULL);

    OnRemoveChild(proxy, 0);
}

/// Loads the named bitmap property, or if not available, loads
/// the given resource from the DialogBlocks .bin file.
bool wbProxy::LoadBitmapOrResource(wxBitmap& bitmap, const wxString& filename,
                        const wxString& fallbackResourceName)
{
    wxString artId, artClient;
    wxSize size = wxDefaultSize;
    
    if (wbParseArtIds(filename, artId, artClient, & size))
    {
        bitmap = wxArtProvider::GetBitmap(wxART_MAKE_ART_ID_FROM_STR(artId), wxART_MAKE_CLIENT_ID_FROM_STR(artClient), size);
    }
    else
    {
        wxString xpmVariableName;
        wxString alias;
        wxString filename1 = wbParseImageSpecification(filename, xpmVariableName, alias);
        
        if (!filename1.IsEmpty())
        {
            wbProxy* topLevelProxy = FindTopLevelProxy();
            if (topLevelProxy && topLevelProxy->GetDocument() && topLevelProxy->GetDocument()->GetProject())
            {
                wxString path = filename1;
                if (!wxIsAbsolutePath(path))
                    path = topLevelProxy->GetDocument()->GetProject()->GetFullPath(filename1);
                if (wxFileExists(path))
                {
                    int type = heDetermineImageType(path);
                    if (type != -1)
                    {
                        if (type == wxBITMAP_TYPE_ICO)
                        {
                            wxIcon icoBitmap;
                            if (icoBitmap.LoadFile(path, (wxBitmapType) type))
                            {
                                bitmap.CopyFromIcon(icoBitmap);
                            }
                        }
                        else
                            bitmap.LoadFile(path, (wxBitmapType) type);
                    }
                }
            }
        }
    }
    if (!bitmap.Ok() && !fallbackResourceName.IsEmpty())
    {
        wxGetApp().GetAppResources().LoadBitmapResource(bitmap, fallbackResourceName, wxBITMAP_TYPE_PNG);
    }
    return bitmap.Ok();
}

/// Loads the named bitmap property, or if not available, loads
/// the given resource from the DialogBlocks .bin file.
bool wbProxy::LoadIconOrResource(wxIcon& icon, const wxString& filename,
                        const wxString& fallbackResourceName)
{
    wxString artId, artClient;
    wxSize size = wxDefaultSize;
    
    if (wbParseArtIds(filename, artId, artClient, & size))
    {
        icon = wxArtProvider::GetIcon(wxART_MAKE_ART_ID_FROM_STR(artId), wxART_MAKE_CLIENT_ID_FROM_STR(artClient), size);
    }
    else
    {
        wxString xpmVariableName;
        wxString alias;
        wxString filename1 = wbParseImageSpecification(filename, xpmVariableName, alias);
        
        if (!filename1.IsEmpty())
        {
            wbProxy* topLevelProxy = FindTopLevelProxy();
            if (topLevelProxy && topLevelProxy->GetDocument() && topLevelProxy->GetDocument()->GetProject())
            {
                wxString path = filename1;
                if (!wxIsAbsolutePath(path))
                    path = topLevelProxy->GetDocument()->GetProject()->GetFullPath(filename1);
                if (wxFileExists(path))
                {
                    int type = heDetermineImageType(path);
                    if (type != -1)
                    {
                        if (!icon.LoadFile(path, (wxBitmapType) type))
                        {
                            wxImage image;
                            if (image.LoadFile(path, (wxBitmapType) type))
                            {
                                icon.CopyFromBitmap(wxBitmap(image));
                            }
                        }
                    }
                }
            }
        }
    }
    if (!icon.Ok() && !fallbackResourceName.IsEmpty())
    {
        wxGetApp().GetAppResources().LoadIconResource(icon, fallbackResourceName, wxBITMAP_TYPE_PNG);
    }
    return icon.Ok();
}

/// Returns true if the proxy "Platform" value matches the
/// currently-set value
bool wbProxy::MatchesCurrentPlatform()
{
    wbDialogModuleClientData* clientData = GetClientData();
    if (!clientData)
        return true;
    if (clientData->GetPlatform() == wxT("<All platforms>"))
        return true;
    wxString platformSpec = GetPropertyString(wxT("Platform"));
    if (platformSpec.IsEmpty() || platformSpec == wxT("<Any platform>"))
        return true;
    if (platformSpec.Find(clientData->GetPlatform()) != wxNOT_FOUND)
        return true;
    else
        return false;
}

/// Returns true if is in a visible portion of the hierarchy,
/// i.e. no ancestor returns false from MatchesCurrentPlatform.
bool wbProxy::IsVisibleForPlatform()
{
    if (!MatchesCurrentPlatform())
        return false;

    // Don't hide top-level elements
    if (HasProperty(wxT("Hidden")) && GetPropertyBool(wxT("Hidden")) && GetParent())
        return false;

    if (!GetParent())
        return true;

    return GetParent()->IsVisibleForPlatform();
}

/// Returns the wxWidgets target version
wxString wbProxy::GetTargetVersion() const
{
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
        return clientData->GetTargetVersion();
    else
        return wxEmptyString;
}

/// Returns a string property.
wxString wbProxy::GetPropertyString(const wxString& name) const
{
    wbProperty* prop = GetProperties().FindProperty(name);
    if (prop)
        return prop->GetVariant().GetString();
    return wxEmptyString;
}

/// Returns a numeric property.
long wbProxy::GetPropertyLong(const wxString& name) const
{
    wbProperty* prop = GetProperties().FindProperty(name);
    if (prop)
        return prop->GetVariant().GetLong();
    return 0;
}

/// Returns a numeric property.
bool wbProxy::GetPropertyBool(const wxString& name) const
{
    wbProperty* prop = GetProperties().FindProperty(name);
    if (prop)
        return prop->GetVariant().GetBool();
    return false;
}

wxColour wbProxy::GetColour(const wxString& value) const
{
    wxColour colour;
    if (!value.IsEmpty())
    {
        colour = wbGetSystemColour(value);
        if (!colour.IsOk() && value.Length() == 6)
        {
            unsigned long tmp ;
            if ( wxSscanf(value.c_str(), wxT("%lX"), &tmp) == 1 )
            {
                colour = wxColour((unsigned char) ((tmp & 0xFF0000) >> 16) ,
                    (unsigned char) ((tmp & 0x00FF00) >> 8),
                    (unsigned char) ((tmp & 0x0000FF)));
            }
        }
    }
    return colour;
}

/// Returns a wxColour property
wxColour wbProxy::GetPropertyColour(const wxString& name) const
{
    return GetColour(GetPropertyString(name));
}

/// Returns a double property.
double wbProxy::GetPropertyDouble(const wxString& name) const
{
    wbProperty* prop = GetProperties().FindProperty(name);
    if (prop)
        return prop->GetVariant().GetDouble();
    return (double) 0.0;
}

/// Returns true if it has the given property
bool wbProxy::HasProperty(const wxString& name) const
{
    return (GetProperties().FindProperty(name) != NULL);
}

/// Sets a string property, updating the property view and calling ApplyProperty.
void wbProxy::SetPropertyString(const wxString& name, const wxString& value, bool notify)
{
    wbProperty* property = GetProperties().FindProperty(name);
    if (property)
    {
        wxVariant variant = property->GetVariant();
        variant = value;
        if (notify && GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetViewableDocument())
        {
            wbDialogView* view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument()->GetView(), wbDialogView);
            if (view)
            {                
                // Update the property editor view
                view->GetDialogContainerWindow()->GetPropertyEditor()->ApplyPropertyValue(this, property, variant);
            }
            else
                property->GetVariant() = variant;
        }
        else
        {
            property->GetVariant() = variant;
        }
    }
}

/// Sets a numeric property, updating the property view and calling ApplyProperty.
void wbProxy::SetPropertyLong(const wxString& name, long value, bool notify)
{
    wbProperty* property = GetProperties().FindProperty(name);
    if (property)
    {
        wxVariant variant = property->GetVariant();
        variant = value;
        if (notify && GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetViewableDocument())
        {
            wbDialogView* view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument()->GetView(), wbDialogView);
            if (view)
            {                
                // Update the property editor view
                view->GetDialogContainerWindow()->GetPropertyEditor()->ApplyPropertyValue(this, property, variant);
            }
            else
                property->GetVariant() = variant;
        }
        else
        {
            property->GetVariant() = variant;
        }
    }
}

/// Sets a double property, updating the property view and calling ApplyProperty.
void wbProxy::SetPropertyDouble(const wxString& name, double value, bool notify)
{
    wbProperty* property = GetProperties().FindProperty(name);
    if (property)
    {
        wxVariant variant = property->GetVariant();
        variant = value;
        if (notify && GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetViewableDocument())
        {
            wbDialogView* view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument()->GetView(), wbDialogView);
            if (view)
            {                
                // Update the property editor view
                view->GetDialogContainerWindow()->GetPropertyEditor()->ApplyPropertyValue(this, property, variant);
            }
            else
                property->GetVariant() = variant;
        }
        else
        {
            property->GetVariant() = variant;
        }
    }
}

/// Sets a bool property, updating the property view and calling ApplyProperty.
void wbProxy::SetPropertyBool(const wxString& name, bool value, bool notify)
{
    wbProperty* property = GetProperties().FindProperty(name);
    if (property)
    {
        wxVariant variant = property->GetVariant();
        variant = value;
        if (notify && GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetViewableDocument())
        {
            wbDialogView* view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument()->GetView(), wbDialogView);
            if (view)
            {
                
                // Update the property editor view
                view->GetDialogContainerWindow()->GetPropertyEditor()->ApplyPropertyValue(this, property, variant);
            }
            else
                property->GetVariant() = variant;
        }
        else
        {
            property->GetVariant() = variant;
        }
    }
}

/// Applies the given properties, and updates the property editor if
/// necessary
void wbProxy::ApplyProperties(const wbProperties& properties, const wxString& cmdLabel)
{
    if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetViewableDocument())
    {
        wbDialogDocument* topDoc = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument(), wbDialogDocument);
    
        if (!topDoc->GetCommandProcessor())
        {
            wxLogError(_("The document for this element is in an inconsistent state.\nPlease check that your hierarchy is valid (no nested top-level elements,\nsuch as a dialog under an application object)."));
        }
        else
        {
            topDoc->GetCommandProcessor()->Submit(
                new wbDialogCommand(cmdLabel, wbCMD_APPLY_PROPERTY,
                topDoc, GetPertinentProxy()->GetDocument(), new wbProperties(properties), false));
        }
    }   
}

/// Gets the C++ variable identifier, or member variable name if there one
wxString wbProxy::GetIdentifierOrMember() const
{
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        return memberVariableName;
    else
        return GetIdentifier();
}

/// Gets the C++ variable identifier, or member variable name if there one
wxString wbProxy::GetIdentifierOrMemberCheckIndependence() const
{
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty() && !((wbProxy*) this)->IsIndependent())
        return memberVariableName;
    else
        return GetIdentifier();
}

/// Get the C++ base class name
wxString wbProxy::GetCPPBaseClassName()
{
    wbProperty* property = GetProperties().FindProperty(wxT("Base class"));
    if (property)
        return property->GetValue();
    else
        return GetPropertyString(wxT("Class"));
}

/// Get the possibly customized C++ base class name
wxString wbProxy::GetCustomizedCPPBaseClassName()
{
    wxString str = GetPropertyString(wxT("Base class"));
    if (!str.IsEmpty())
        return str;
    else
        return GetCPPBaseClassName();
}

/// Get the C++ 'kind': "Window kind" or base class name
wxString wbProxy::GetWindowKind()
{
    wbProperty* property = GetProperties().FindProperty(wxT("Window kind"));
    if (property)
        return property->GetValue();
    else
        return GetCPPBaseClassName();
}

/// Whether the top-level proxy indicates that XRC should be used
/// Use global setting (0), Generate for C++ (1), Generate for XRC (2)

bool wbProxy::GetUseXRC() const
{
    wbDialogModuleClientData* clientData = GetClientData();
    wbProxy* topLevel = FindTopLevelProxy();
    if (clientData)
    {
        bool useXRC = (clientData->m_workingMode == wbWORKING_MODE_CPP_FOR_XRC || clientData->m_workingMode == wbWORKING_MODE_XRC);
        if (topLevel && topLevel->GetDocument())
        {
            if (topLevel->GetDocument()->GetWorkingMode() == wbWORKING_MODE_CPP_FOR_XRC || topLevel->GetDocument()->GetWorkingMode() == wbWORKING_MODE_XRC)
                useXRC = true;
            else if (topLevel->GetDocument()->GetWorkingMode() == wbWORKING_MODE_CPP)
                useXRC = false;
            // If zero, assume the global setting.
        }
        return useXRC;
    }
    else
        return false;
}

/// Initialises the standard identifier arrays
void wbProxy::InitialiseStandardIdentifiers()
{
    sm_standardIdentifierNames.Clear();
    sm_standardIdentifierIds.Clear();

    AddIdentifier(_T("wxID_OPEN"),wxID_OPEN);
    AddIdentifier(_T("wxID_CLOSE"),wxID_CLOSE);
    AddIdentifier(_T("wxID_NEW"),wxID_NEW);
    AddIdentifier(_T("wxID_SAVE"),wxID_SAVE);
    AddIdentifier(_T("wxID_SAVEAS"),wxID_SAVEAS);
    AddIdentifier(_T("wxID_REVERT"),wxID_REVERT);
    AddIdentifier(_T("wxID_EXIT"),wxID_EXIT);
    AddIdentifier(_T("wxID_UNDO"),wxID_UNDO);
    AddIdentifier(_T("wxID_REDO"),wxID_REDO);
    AddIdentifier(_T("wxID_HELP"),wxID_HELP);
    AddIdentifier(_T("wxID_PRINT"),wxID_PRINT);
    AddIdentifier(_T("wxID_PRINT_SETUP"),wxID_PRINT_SETUP);
    AddIdentifier(_T("wxID_PREVIEW"),wxID_PREVIEW);
    AddIdentifier(_T("wxID_ABOUT"),wxID_ABOUT);
    AddIdentifier(_T("wxID_HELP_CONTENTS"),wxID_HELP_CONTENTS);
    AddIdentifier(_T("wxID_HELP_COMMANDS"),wxID_HELP_COMMANDS);
    AddIdentifier(_T("wxID_HELP_PROCEDURES"),wxID_HELP_PROCEDURES);
    AddIdentifier(_T("wxID_HELP_CONTEXT"),wxID_HELP_CONTEXT);
    AddIdentifier(_T("wxID_CLOSE_ALL"),wxID_CLOSE_ALL);

    AddIdentifier(_T("wxID_CUT"),wxID_CUT);
    AddIdentifier(_T("wxID_COPY"),wxID_COPY);
    AddIdentifier(_T("wxID_PASTE"),wxID_PASTE);
    AddIdentifier(_T("wxID_CLEAR"),wxID_CLEAR);
    AddIdentifier(_T("wxID_FIND"),wxID_FIND);
    AddIdentifier(_T("wxID_DUPLICATE"),wxID_DUPLICATE);
    AddIdentifier(_T("wxID_SELECTALL"),wxID_SELECTALL);

    AddIdentifier(_T("wxID_OK"),wxID_OK);
    AddIdentifier(_T("wxID_CANCEL"),wxID_CANCEL);
    AddIdentifier(_T("wxID_APPLY"),wxID_APPLY);
    AddIdentifier(_T("wxID_YES"),wxID_YES);
    AddIdentifier(_T("wxID_NO"),wxID_NO);
    AddIdentifier(_T("wxID_STATIC"),wxID_STATIC);
    AddIdentifier(_T("wxID_FORWARD"),wxID_FORWARD);
    AddIdentifier(_T("wxID_BACKWARD"),wxID_BACKWARD);
    AddIdentifier(_T("wxID_DEFAULT"),wxID_DEFAULT);
    AddIdentifier(_T("wxID_MORE"),wxID_MORE);
    AddIdentifier(_T("wxID_SETUP"),wxID_SETUP);
    AddIdentifier(_T("wxID_RESET"),wxID_RESET);
    AddIdentifier(_T("wxID_CONTEXT_HELP"),wxID_CONTEXT_HELP);
    AddIdentifier(_T("wxID_YESTOALL"),wxID_YESTOALL);
    AddIdentifier(_T("wxID_NOTOALL"),wxID_NOTOALL);
    AddIdentifier(_T("wxID_ABORT"),wxID_ABORT);
    AddIdentifier(_T("wxID_ABORT"),wxID_ABORT);
    AddIdentifier(_T("wxID_IGNORE"),wxID_IGNORE);
    AddIdentifier(_T("wxID_ANY"),wxID_ANY);

    // 2.5.3 (or some of them are)
#if 1
    AddIdentifier(_T("wxID_PREFERENCES"),wxID_PREFERENCES);
    AddIdentifier(_T("wxID_DELETE"),wxID_DELETE);
    AddIdentifier(_T("wxID_REPLACE"),wxID_REPLACE);
    AddIdentifier(_T("wxID_REPLACE_ALL"),wxID_REPLACE_ALL);
    AddIdentifier(_T("wxID_PROPERTIES"),wxID_PROPERTIES);

    AddIdentifier(_T("wxID_ADD"),wxID_ADD);
    AddIdentifier(_T("wxID_REMOVE"),wxID_REMOVE);

    AddIdentifier(_T("wxID_UP"),wxID_UP);
    AddIdentifier(_T("wxID_DOWN"),wxID_DOWN);
    AddIdentifier(_T("wxID_HOME"),wxID_HOME);
    AddIdentifier(_T("wxID_REFRESH"),wxID_REFRESH);
    AddIdentifier(_T("wxID_STOP"),wxID_STOP);
    AddIdentifier(_T("wxID_INDEX"),wxID_INDEX);

    AddIdentifier(_T("wxID_BOLD"),wxID_BOLD);
    AddIdentifier(_T("wxID_ITALIC"),wxID_ITALIC);
    AddIdentifier(_T("wxID_JUSTIFY_CENTER"),wxID_JUSTIFY_CENTER);
    AddIdentifier(_T("wxID_JUSTIFY_FILL"),wxID_JUSTIFY_FILL);
    AddIdentifier(_T("wxID_JUSTIFY_RIGHT"),wxID_JUSTIFY_RIGHT);
    AddIdentifier(_T("wxID_JUSTIFY_LEFT"),wxID_JUSTIFY_LEFT);
    AddIdentifier(_T("wxID_UNDERLINE"),wxID_UNDERLINE);
    AddIdentifier(_T("wxID_INDENT"),wxID_INDENT);
    AddIdentifier(_T("wxID_UNINDENT"),wxID_UNINDENT);
    AddIdentifier(_T("wxID_ZOOM_100"),wxID_ZOOM_100);
    AddIdentifier(_T("wxID_ZOOM_FIT"),wxID_ZOOM_FIT);
    AddIdentifier(_T("wxID_ZOOM_IN"),wxID_ZOOM_IN);
    AddIdentifier(_T("wxID_ZOOM_OUT"),wxID_ZOOM_OUT);
    AddIdentifier(_T("wxID_UNDELETE"),wxID_UNDELETE);
    AddIdentifier(_T("wxID_REVERT_TO_SAVED"),wxID_REVERT_TO_SAVED);
#endif
}

/// Initialises the standard identifier arrays
void wbProxy::InitialiseForwardDeclarations()
{
    // Also initialise classes that don't need forward declarations
    sm_forwardDeclarationExclusions.Add(wxT("wxButton"));
    sm_forwardDeclarationExclusions.Add(wxT("wxBitmapButton"));
    sm_forwardDeclarationExclusions.Add(wxT("wxCheckBox"));
    sm_forwardDeclarationExclusions.Add(wxT("wxChoice"));
    sm_forwardDeclarationExclusions.Add(wxT("wxComboBox"));
    sm_forwardDeclarationExclusions.Add(wxT("wxGauge"));
    sm_forwardDeclarationExclusions.Add(wxT("wxListBox"));
    sm_forwardDeclarationExclusions.Add(wxT("wxRadioBox"));
    sm_forwardDeclarationExclusions.Add(wxT("wxRadioButton"));
    sm_forwardDeclarationExclusions.Add(wxT("wxSlider"));
    sm_forwardDeclarationExclusions.Add(wxT("wxTextCtrl"));
    sm_forwardDeclarationExclusions.Add(wxT("wxScrollBar"));
    sm_forwardDeclarationExclusions.Add(wxT("wxToolBar"));
    sm_forwardDeclarationExclusions.Add(wxT("wxStaticBox"));
    sm_forwardDeclarationExclusions.Add(wxT("wxStaticText"));
    sm_forwardDeclarationExclusions.Add(wxT("wxStaticBitmap"));
    sm_forwardDeclarationExclusions.Add(wxT("wxCheckListBox"));
    sm_forwardDeclarationExclusions.Add(wxT("wxGenericDirDialog"));
    sm_forwardDeclarationExclusions.Add(wxT("wxPanel"));
    sm_forwardDeclarationExclusions.Add(wxT("wxScrolledWindow"));
    sm_forwardDeclarationExclusions.Add(wxT("wxDialog"));
}

void wbProxy::CleanupStandardIdentifiers()
{
    sm_standardIdentifierNames.Clear();
    sm_standardIdentifierIds.Clear();

    // Do these while we're at it
    sm_extractedStringNames.Clear();
    sm_extractedStringValues.Clear();
    sm_extractedStringSymbolCount = 0;

    sm_forwardDeclarationExclusions.Clear();
    sm_emittedEventHandlers.Clear();
    sm_emittedEventHandlersPlatform.Clear();
}

void wbProxy::AddIdentifier(const wxString& name, int id)
{
    sm_standardIdentifierNames.Add(name);
    sm_standardIdentifierIds.Add(id);
}

int wbProxy::GetStandardIdentifierForName(const wxString& name)
{
    int index = sm_standardIdentifierNames.Index(name);
    if (index == wxNOT_FOUND)
        return -1;
    else
        return sm_standardIdentifierIds[index];
}

/// Add attributes to the index file. If you
/// override this, call the base function first.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
bool wbProxy::EnumerateAttributes(pmVariantArray& attributes)
{
    wxObjectList::compatibility_iterator node = GetProperties().GetList().GetFirst();
    while (node)
    {
        wbProperty* prop = (wbProperty*) node->GetData();

        wxVariant variant(prop->GetVariant());
        variant.SetName(wxT("proxy-") + prop->GetName());

        attributes.Add(variant);

        node = node->GetNext();
    }

    return true;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool wbProxy::RecogniseAttribute(const wxVariant& attribute)
{
    wxString name = attribute.GetName();

    if (name.Left(6) == wxT("proxy-"))
    {
        wxVariant variant(attribute);
        variant.SetName(name.Mid(6));
        wbProperty* prop = GetProperties().FindProperty(variant.GetName());
        if (prop)
        {
            prop->GetVariant() = variant;

            // COMPATIBILITY
            // Old project files won't have "Window kind"
            // correctly set.
            if (variant.GetName() == wxT("Window kind"))
            {
                wbProperty* baseClass = GetProperties().FindProperty(wxT("Base class"));
                if (baseClass)
                {
                    wxString baseClassValue = baseClass->GetValue();
                    if ((baseClassValue == wxT("wxDialog") || baseClassValue == wxT("wxPanel")) &&
                        variant.GetString() != baseClassValue)
                    {
                        prop->GetVariant() = baseClassValue;
                    }
                }
            }
            else if (variant.GetName() == wxT("Dialog units"))
            {
                if (prop && GetPertinentProxy()->GetDocument())
                {
                    GetPertinentProxy()->GetDocument()->SetDialogUnits(variant.GetBool());
                }
            }

            return true;
        }
        else if (variant.GetName() == wxT("Platforms"))
        {
            // This is now called "Platform"
            wbProperty* prop = GetProperties().FindProperty(wxT("Platform"));
            if (prop)
            {
                prop->GetVariant() = variant.GetString();
            }
            return true;
        }
        else
        {
            // prop not found

#if wbUSE_GRID_BAG_SIZER
            if (variant.GetName() == wxT("Grid x"))
            {
                stPropertyCategory category(wxTRANSLATE("Size"));
                wbProperty* prop = GetProperties().AddProperty(
                    new wbProperty(
                    wxT("The column position in the parent grid sizer."),
                    wxVariant((long) 0, wxT("Grid x"))));
                prop->GetVariant() = variant;
                return true;
            }
            else if (variant.GetName() == wxT("Grid y"))
            {
                stPropertyCategory category(wxTRANSLATE("Size"));
                wbProperty* prop = GetProperties().AddProperty(
                    new wbProperty(
                    wxT("The row position in the parent grid sizer."),
                    wxVariant((long) 0, wxT("Grid y"))));                
                prop->GetVariant() = variant;
                return true;
            }
            else if (variant.GetName() == wxT("Span x"))
            {
                stPropertyCategory category(wxTRANSLATE("Size"));
                wbProperty* prop = GetProperties().AddProperty(
                    new wbProperty(
                    wxT("The column span value for the parent grid sizer."),
                    wxVariant((long) 1, wxT("Span x"))));                
                prop->GetVariant() = variant;
                return true;
            }
            else if (variant.GetName() == wxT("Span y"))
            {
                stPropertyCategory category(wxTRANSLATE("Size"));
                wbProperty* prop = GetProperties().AddProperty(
                    new wbProperty(
                    wxT("The row span value for the parent grid sizer."),
                    wxVariant((long) 1, wxT("Span y"))));                
                prop->GetVariant() = variant;
                return true;
            }
            else
#endif
#if wbUSE_AUI_SUPPORT
            if (variant.GetName().Left(3) == wxT("AUI"))
            {
                wbWindowProxy* windowProxy = wxDynamicCast(this, wbWindowProxy);
                if (windowProxy)
                {
                    windowProxy->AddAuiChildWindowProperties();
                        
                    wbProperty* prop = GetProperties().FindProperty(variant.GetName());
                    if (prop)
                        prop->GetVariant() = variant;
                }
                return true;
            }
            else
#endif
            {
                // Add 'hidden' property since the
                // property was not found; but ought
                // to record the value in case
                // reactivated.
                wbProperty* newProp = new wbProperty(wxEmptyString, variant);
                newProp->Show(false);
                GetProperties().AddProperty(newProp);
            }
        }
    }

    return false;
}

/// Add update event handler
void wbProxy::EnumerateUpdateEventHandler(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_UPDATE_UI,
        wxT("wxEVT_UPDATE_UI"),
        wxT("EVT_UPDATE_UI( %ID%, %FUNCTION% )"),
        wxT("wxUpdateUIEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Update"),
        _("This handler is called to allow the window to update itself."));
}

/// Finds the dialog to place the element on.
wxWindow* wbProxy::FindParentWindow(bool getClient)
{
    wbProxy* parent = GetParent();
    while (parent && !parent->IsKindOf(CLASSINFO(wbWindowProxy)))
        parent = parent->GetParent();

    wbWindowProxy* windowProxy = wxDynamicCast(parent, wbWindowProxy);
    if (windowProxy)
    {
        if (getClient)
            return windowProxy->GetClientWindow();
        else
            return windowProxy->GetWindow();
    }
    else
    {
        if (GetPertinentProxy() && GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetView())
        {
            wbDialogView* view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetView(), wbDialogView);
            if (view)
                return view->GetDialogScrolledWindow();
        }
        return NULL;
    }
}

/// Finds the top-level window proxy
wbProxy* wbProxy::FindTopLevelProxy(bool windowOnly) const
{
    const wbProxy* parent = this;
//    while (parent && !parent->IsKindOf(CLASSINFO(wbDialogProxy)))
    while (parent && parent->GetParent())
        parent = parent->GetParent();

    wbWindowProxy* windowProxy = wxDynamicCast(parent, wbWindowProxy);
    return windowOnly ? windowProxy : (wbProxy*) parent;
}

/// Finds the nearest panel-or-dialog-or-frame ancestor proxy
wbProxy* wbProxy::FindPanelAncestorProxy(bool findIndependentClass)
{
    wbProxy* parent = GetParent();
    while (parent)
    {
        if (findIndependentClass && parent->IsIndependent())
            break;
        else if (!findIndependentClass && parent->IsKindOf(CLASSINFO(wbWindowProxy)) && parent->IsContainer())
            break;
        else
            parent = parent->GetParent();
    }

    wbWindowProxy* windowProxy = wxDynamicCast(parent, wbWindowProxy);
    return windowProxy;
}

/// Finds the nearest ancestor proxy that has separate files.
wbProxy* wbProxy::FindSeparateFilesAncestorProxy()
{
    wbProxy* parent = this;
    while (parent)
    {
        if (parent->HasOwnFiles())
            break;
        else
            parent = parent->GetParent();
    }
    return parent;
}

/// Returns true if this dialog/panel proxy
/// contains a top-level sizer
bool wbProxy::HasTopLevelSizer()
{
    if (GetChildren().GetCount() == 1)
    {
        wbSizerProxy* sizerProxy = wxDynamicCast(GetChildren().GetFirst()->GetData(), wbSizerProxy);
        return (sizerProxy != NULL);
    }
    return false;
}

/// Returns true if this proxy should have
/// its own independent code generated for it
bool wbProxy::IsIndependent()
{
    if (IsKindOf(CLASSINFO(wbDialogProxy)) || IsKindOf(CLASSINFO(wbAppProxy)))
        return true;

#if wbUSE_CONTROLDERIVATION
    if (IsKindOf(CLASSINFO(wbWindowProxy)))
#else
    if (IsKindOf(CLASSINFO(wbPanelProxy)))
#endif
    {
        if (!ShouldGenerateImplementation())
            return false;

        // If a custom name, derive a new class
        wxString className = GetPropertyString(wxT("Class"));
        if (!className.IsEmpty() && className != GetWindowKind())
            return true;
    }
    return false;
}

/// Returns true if is independent and the user
/// hasn't chosen not to generate the code for this
/// class.
bool wbProxy::ShouldGenerateImplementation()
{
    if (GetProperties().FindProperty(wxT("External implementation")) &&
        GetPropertyBool(wxT("External implementation")))
    {
        return false;
    }
    return true;
}

/// Finds all the proxies representing
/// dialogs or panels that should have their
/// own classes.
void wbProxy::FindAllPanels(wxList& panels)
{
    // We've found one if it's a dialog panel, or
    // a panel that has children.
    if (IsIndependent())
    {
        panels.Append(this);
    }

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        // Stop recursing down if the child has its own files
        if (!childProxy->HasOwnFiles())
            childProxy->FindAllPanels(panels);

        node = node->GetNext();
    }
}

/// Finds all the proxies that should have their own
/// files.
void wbProxy::FindAllProxiesWithSeparateFiles(wxList& panels)
{
    // We've found one if it's a dialog panel, or
    // a panel that has children.
    if (HasOwnFiles() && !panels.Find(this))
    {
        panels.Append(this);
    }
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        childProxy->FindAllProxiesWithSeparateFiles(panels);

        node = node->GetNext();
    }
}

/// Should this object have its own files?
bool wbProxy::HasOwnFiles() const
{
    if (GetClassInfo() == CLASSINFO(wbFrameProxy) ||
        GetClassInfo() == CLASSINFO(wbDialogProxy) ||
        GetClassInfo() == CLASSINFO(wbWizardProxy) ||
        GetClassInfo() == CLASSINFO(wbPropertySheetDialogProxy) ||
        GetPropertyBool(wxT("Separate files")))
        return true;
    else
        return false;
}

/// Find all the unique identifier names in the proxy and its children
void wbProxy::FindAllIdentifiers(wxArrayString& identifiers, bool topLevelWindowsOnly)
{
    if (GetClassInfo() == CLASSINFO(wbFrameProxy) ||
        GetClassInfo() == CLASSINFO(wbDialogProxy) ||
        GetClassInfo() == CLASSINFO(wbWizardProxy) ||
        GetClassInfo() == CLASSINFO(wbPropertySheetDialogProxy) ||
        !topLevelWindowsOnly)
    {
        wxString idName = GetPropertyString(wxT("Id name"));
        if (!idName.IsEmpty() && identifiers.Index(idName) == wxNOT_FOUND)
            identifiers.Add(idName);
    }

    if (!topLevelWindowsOnly)
    {
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbProxy* childProxy = (wbProxy*) node->GetData();
            
            childProxy->FindAllIdentifiers(identifiers);
            
            node = node->GetNext();
        }
    }
}

/// Finds all the proxies that have foreign or
/// unknown controls. This includes (a) wbForeignCtrlProxy
/// and (b) any other control whose base class is different
/// from the "Class" property.
/// NO: now only includes foreign controls, since XRC uses
/// "subclass"
void wbProxy::FindAllForeignWindows(wxList& windows, wbProxy* proxy)
{
    if (!proxy)
        proxy = this;

    if (proxy->IsKindOf(CLASSINFO(wbForeignCtrlProxy)))
        windows.Append(proxy);

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        FindAllForeignWindows(windows, childProxy);

        node = node->GetNext();
    }
}

/// Add scope to the given identifier name if necessary
wxString wbProxy::MakeScopedIdName(const wxString& idName, int codeStyle, bool force)
{
    wbDialogModuleClientData* clientData = GetClientData();
    if ((((codeStyle & wbCODE_XRC) == 0) && ((clientData && clientData->m_useEnums))) || force)
    {
        wxString className = GetPropertyString(wxT("Class"));
        if (!className.IsEmpty() && (GetStandardIdentifierForName(idName) == wxNOT_FOUND))
        {
            return className + wxT("::") + idName;
        }
    }
    return idName;
}

/// Add scope to the given identifier name if the window is independent, i.e.
/// for the purposes of creating a control, the creation code is outside of the scope of
/// the window in question.
wxString wbProxy::MakeScopedIdNameIfIndependent(const wxString& idName, int codeStyle)
{
    wxString s(idName);
    if (s.IsEmpty())
        s = GetPropertyString(wxT("Id name"));

    if (IsIndependent())
        return MakeScopedIdName(s, codeStyle);
    else
        return s;
}

/// Find the scope to add to an identifier of unknown origin, first searching
/// 'this' hierarchy, then globally.
wxString wbProxy::MakeScopedIdNameInProject(const wxString& idName, int codeStyle, bool force)
{
    wbDialogModuleClientData* clientData = GetClientData();
    if ((codeStyle & wbCODE_XRC) || (clientData && !clientData->m_useEnums && !force))
        return idName;

    if (GetStandardIdentifierForName(idName) != wxNOT_FOUND)
        return idName;

    wbProxy* p = FindWindowByIdName(idName);
    if (!p)
    {
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        p = dialogModule->FindWindowByIdName(GetPertinentProxy()->GetDocument()->GetProject(), idName);
    }
        
    if (p)
    {
        wxString className = p->GetPropertyString(wxT("Class"));
        if (!className.IsEmpty())
        {
            return className + wxT("::") + idName;
        }
    }
    return idName;
}

/// Get the window styles using CombineStylesString
wxString wbProxy::GetWindowStylesString(const wxString& targetVersion, const wxString& styleTag)
{
    wxString styleList = GetProperties().CombineStylesString(styleTag, targetVersion);
    return styleList;
}

/// Calls ApplyProperty, allowing recreation or not.
void wbProxy::ApplyProperties(bool recreate)
{
    wxObjectList::compatibility_iterator node = GetProperties().GetList().GetFirst();
    while (node)
    {
        wbProperty* prop = (wbProperty*) node->GetData();

        ApplyProperty(prop, prop->GetVariant(), recreate);

        node = node->GetNext();
    }
}

/// Calls ApplyProperty, but with an exception list.
void wbProxy::ApplyProperties(bool recreate, const wxArrayString& exceptions)
{
    wxObjectList::compatibility_iterator node = GetProperties().GetList().GetFirst();
    while (node)
    {
        wbProperty* prop = (wbProperty*) node->GetData();

		if (exceptions.Index(prop->GetName()) == wxNOT_FOUND)
			ApplyProperty(prop, prop->GetVariant(), recreate);

        node = node->GetNext();
    }
}

/// Updates the dialog layout.
void wbProxy::UpdateDialogLayout()
{
    if (GetPertinentProxy()->GetDocument())
        GetPertinentProxy()->GetDocument()->UpdateDialogLayout();
}

/// Recursively lays out hierarchy.
void wbProxy::RecursivelyLayout()
{
    wbWindowProxy* p = wxDynamicCast(this, wbWindowProxy);
    if (p)
        p->DoLayout();
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        // child->RecursivelyLayout();
        // Normally recursive, but give proxy a chance of
        // overriding recursion, for example
        child->Layout();
        node = node->GetNext();
    }
}

/// Recursively set all wxSashWindow sashes since they can be wrongly
/// set initially due to initial sizing behaviour
void wbProxy::SetSashPositions()
{
    wbSplitterWindowProxy* splitterProxy = wxDynamicCast(this, wbSplitterWindowProxy);
    if (splitterProxy)
    {
        wxSplitterWindow* splitterWindow = wxDynamicCast(splitterProxy->GetWindow(), wxSplitterWindow);
        int sashPos = GetPropertyLong(wxT("Sash position"));
        if (splitterWindow)
        {
            splitterWindow->SetSashPosition(sashPos);
            splitterWindow->UpdateSize();
        }
    }
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* proxy = (wbProxy*) node->GetData();
        proxy->SetSashPositions();
        node = node->GetNext();
    }    
}

/// Recursively generate code to set all wxSashWindow sashes since they can be wrongly
/// set initially due to initial sizing behaviour
void wbProxy::GenerateSetSashPositions(wxString& str, int codeStyle)
{
    wbSplitterWindowProxy* splitterProxy = wxDynamicCast(this, wbSplitterWindowProxy);
    if (splitterProxy)
    {
        int sashPos = GetPropertyLong(wxT("Sash position"));
        wxString sashPosStr = wxString::Format(wxT("%d"), sashPos);
        wxString idStr = GetPropertyString(wxT("Id name"));

        if (codeStyle & wbCODE_XRC)
            idStr = MakeXRCId(idStr);

        str << wxT("\t") << wxT("if (FindWindow(") << idStr << wxT("))\n");
        str << wxT("\t") << wxT("\t((wxSplitterWindow*) FindWindow(") << idStr << wxT("))->SetSashPosition(") << sashPosStr << wxT(");\n");
    }
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* proxy = (wbProxy*) node->GetData();
        proxy->GenerateSetSashPositions(str, codeStyle);
        node = node->GetNext();
    }    
}

/// Do we have any nested splitters?
bool wbProxy::HasNestedSplitters()
{
    int count = 0;
    return HasSeveralNestedSplitters(count);
}

bool wbProxy::HasSeveralNestedSplitters(int& count)
{
    wbSplitterWindowProxy* splitterProxy = wxDynamicCast(this, wbSplitterWindowProxy);
    if (splitterProxy)
    {
        count ++;
    }
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* proxy = (wbProxy*) node->GetData();
        proxy->HasSeveralNestedSplitters(count);
        if (count > 1)
            return true;

        node = node->GetNext();
    }    
    return (count > 1);
}


/// Notifies the document and project that something changed.
void wbProxy::Modify(bool modifyAnyReferringObjects)
{
    if (GetPertinentProxy()->GetDocument())
    {
        if (GetPertinentProxy()->GetDocument()->GetViewableDocument())
            GetPertinentProxy()->GetDocument()->GetViewableDocument()->SetModified(true);

        // Notify the nearest proxy that has separate files
        wbProxy* p = FindSeparateFilesAncestorProxy();
        if (p && p->GetPertinentProxy()->GetDocument())
            p->GetPertinentProxy()->GetDocument()->SetModified(true);
            
        if (GetPertinentProxy()->GetDocument()->GetProject())
            GetPertinentProxy()->GetDocument()->GetProject()->SetModified(true);
    }

    // Need to modify any objects that refer to this object
    // in their "Event sources" property, since changing this
    // object changes the referring object w.r.t. code generation.
    if (modifyAnyReferringObjects)
    {
        wxList referringObjects;
        FindAllEventSinks(referringObjects);

        wxObjectList::compatibility_iterator node = referringObjects.GetFirst();
        while (node)
        {
            wbProxy* p = (wbProxy*) node->GetData();
            p->Modify(false);
            node = node->GetNext();
        }
    }
}

/// Finds all proxy objects whose "Event sources" references this object
void wbProxy::FindAllEventSinks(wxList& eventSinks)
{
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData && clientData->GetDialogsRootNode())
    {
        pmDocument* rootDoc = clientData->GetDialogsRootNode();
        wxObjectList::compatibility_iterator node = rootDoc->GetChildren().GetFirst();
        while (node)
        {
            wbDialogDocument* dialogDoc = wxDynamicCast(node->GetData(), wbDialogDocument);
            if (dialogDoc && dialogDoc->GetProxy())
            {
                FindAllEventSinks(dialogDoc->GetProxy(), eventSinks);
            }
            node = node->GetNext();
        }
    }
}

/// Helper: find all event sinks within one proxy
void wbProxy::FindAllEventSinks(wbProxy* proxy, wxList& eventSinks)
{
    if (proxy->IsIndependent())
    {
        wxString otherSources = proxy->GetPropertyString(wxT("Event sources"));
        wxStringTokenizer tkz(otherSources, wxT(" ,;|"));
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        while (tkz.HasMoreTokens())
        {
            wxString token = tkz.GetNextToken();
            wbProxy* eventSource = dialogModule->FindWindowByIdName(GetPertinentProxy()->GetDocument()->GetProject(), token);
            if (eventSource && eventSource == this)
            {
                eventSinks.Append(proxy);
            }
        }        
    }
    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* p = (wbProxy*) node->GetData();
        FindAllEventSinks(p, eventSinks);
        node = node->GetNext();
    }
}

/// Divide up a pipe-separated list of strings into an array.
bool wbProxy::SplitStrings(const wxString& str, wxArrayString& strArray)
{
    wxStringTokenizer tkz(str, wxT("|"));
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        strArray.Add(token);
    }
    return true;
}

/// Convert to/from dialog units, _if_ dialog units is on.
long wbProxy::ConvertUnitX(long x, bool toPixels, wbProxy* parent)
{
    wxWindow* win = NULL;
    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(parent ? parent->FindTopLevelProxy() : FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
    {
        win = topProxy->GetWindow();
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();
    }
    if (useDialogUnits)
    {
        if (!win)
            win = wxTheApp->GetTopWindow();
        wxPoint pt = toPixels ? win->ConvertDialogToPixels(wxPoint(x, 0)) :
                                win->ConvertPixelsToDialog(wxPoint(x, 0)) ;
        return pt.x;
    }
    else
        return x;
}

/// Convert to dialog units, _if_ dialog units is on.
long wbProxy::ConvertToDialogUnitsDefaultX(wbDefaultSpacing defaultValueType, wbProxy* parent)
{
    int x = 0;
    if (defaultValueType == wbBORDER_SIZE)
        x = wxAtoi(wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Border size")));
    else if (defaultValueType == wbSPACER_SIZE)
        x = wxAtoi(wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Spacer size")));
    if (x == 0)
        x = 5;

    wxWindow* win = NULL;
    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(parent ? parent->FindTopLevelProxy() : FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
    {
        win = topProxy->GetWindow();
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();
    }
    if (useDialogUnits)
    {
        if (!win)
            win = wxTheApp->GetTopWindow();
        wxPoint pt = win->ConvertPixelsToDialog(wxPoint(x, 0));
        return pt.x;
    }
    else
        return x;
}

/// Convert to dialog units, _if_ dialog units is on.
long wbProxy::ConvertToDialogUnitsDefaultY(wbDefaultSpacing defaultValueType, wbProxy* parent)
{
    int y = 0;
    if (defaultValueType == wbBORDER_SIZE)
        y = wxAtoi(wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Border size")));
    else if (defaultValueType == wbSPACER_SIZE)
        y = wxAtoi(wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Spacer size")));
    if (y == 0)
        y = 5;

    wxWindow* win = NULL;
    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(parent ? parent->FindTopLevelProxy() : FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
    {
        win = topProxy->GetWindow();
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();
    }
    if (useDialogUnits)
    {
        if (!win)
            win = wxTheApp->GetTopWindow();
        wxPoint pt = win->ConvertPixelsToDialog(wxPoint(0, y));
        return pt.y;
    }
    else
        return y;
}

/// Convert to/from dialog units, _if_ dialog units is on.
long wbProxy::ConvertUnitY(long y, bool toPixels, wbProxy* parent)
{
    wxWindow* win = NULL;
    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(parent ? parent->FindTopLevelProxy() : FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
    {
        win = topProxy->GetWindow();
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();
    }
    if (useDialogUnits)
    {
        if (!win)
            win = wxTheApp->GetTopWindow();
        wxPoint pt = toPixels ? win->ConvertDialogToPixels(wxPoint(0, y)) :
                                win->ConvertPixelsToDialog(wxPoint(0, y)) ;
        return pt.y;
    }
    else
        return y;
}

/// Convert to/from dialog units, _if_ dialog units is on.
wxPoint wbProxy::ConvertUnit(const wxPoint& pt, bool toPixels, wbProxy* parent)
{
    wxWindow* win = NULL;
    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(parent ? parent->FindTopLevelProxy() : FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
    {
        win = topProxy->GetWindow();
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();
    }
    if (useDialogUnits)
    {
        if (!win)
            win = wxTheApp->GetTopWindow();
        wxPoint pt2 = toPixels ? win->ConvertDialogToPixels(pt) :
                                win->ConvertPixelsToDialog(pt) ;
        return pt2;
    }
    else
        return pt;
}

/// Convert to/from dialog units, _if_ dialog units is on.
wxSize wbProxy::ConvertUnit(const wxSize& sz, bool toPixels, wbProxy* parent)
{
    wxWindow* win = NULL;
    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(parent ? parent->FindTopLevelProxy() : FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
    {
        win = topProxy->GetWindow();
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();
    }
    if (useDialogUnits)
    {
        if (!win)
            win = wxTheApp->GetTopWindow();
        wxPoint pt2 = wxPoint(sz.x, sz.y);
        pt2 = toPixels ? win->ConvertDialogToPixels(pt2) :
                         win->ConvertPixelsToDialog(pt2) ;
#if 0 // def __WXDEBUG__
        {
            wxPoint pt3 = wxPoint(sz.x, sz.y);
            wxDialog dialog(NULL, wxID_ANY, wxString());
            pt3 = toPixels ? dialog.ConvertDialogToPixels(pt3) :
                             dialog.ConvertPixelsToDialog(pt3) ;
            wxASSERT(pt3.x == pt2.x);
            wxASSERT(pt3.y == pt2.y);
        }
#endif
        return wxSize(pt2.x, pt2.y);
    }
    else
        return sz;
}

/// Convert to/from dialog units, _if_ dialog units is on and not in sizer spacing compatibility mode
wxPoint wbProxy::ConvertUnitForSpacing(const wxPoint& pt, bool toPixels)
{
    if (GetUseSizerPixelCompatibility())
        return pt;
    return ConvertUnit(pt, toPixels);
}

/// Convert to/from dialog units, _if_ dialog units is on and not in sizer spacing compatibility mode
wxSize wbProxy::ConvertUnitForSpacing(const wxSize& sz, bool toPixels)
{
    if (GetUseSizerPixelCompatibility())
        return sz;
    return ConvertUnit(sz, toPixels);
}

/// Convert to/from dialog units, _if_ dialog units is on and not in sizer spacing compatibility mode
long wbProxy::ConvertUnitXForSpacing(long x, bool toPixels)
{
    if (GetUseSizerPixelCompatibility())
        return x;
    return ConvertUnitX(x, toPixels);
}

/// Convert to/from dialog units, _if_ dialog units is on and not in sizer spacing compatibility mode
long wbProxy::ConvertUnitYForSpacing(long y, bool toPixels)
{
    if (GetUseSizerPixelCompatibility())
        return y;
    return ConvertUnitY(y, toPixels);
}

// Returns true if we're not going to convert piels to dialog units for sizers,
// for compatibility with old versions of Jutoh.
// So far, per project only, but implement per proxy for future proofing.
bool wbProxy::GetUseSizerPixelCompatibility()
{
    wbWindowProxy* topProxy = wxDynamicCast(FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument() && topProxy->GetDocument()->GetProject())
    {
        wbDialogModuleClientData* clientData = wbDialogModule::GetClientData(topProxy->GetDocument()->GetProject());
        if (clientData)
            return clientData->m_sizerPixelCompatibility;
    }

    return false;
}

/// Make an appropriate wxSize string, possibly with
/// dialog units call.
wxString wbProxy::MakeSize(const wxString& parentVariable, bool defaultWidth, bool defaultHeight)
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    if (defaultWidth)
        width = -1;
    if (defaultHeight)
        height = -1;
    if (width == -1 && height == -1)
        return wxString(wxT("wxDefaultSize"));
    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
    {
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();
    }
    if (useDialogUnits && !parentVariable.IsEmpty())
    {
        wxString str;
        str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", wxSize(");
        str << width << wxT(", ") << height << wxT("))");
#if 0
        if (width == -1)
        {
            str << wxT("wxSize(-1, ") << parentVariable << wxT("->ConvertDialogToPixels(wxSize(");
            str << width << wxT(", ") << height << wxT(")).y)");
        }
        else if (height == -1)
        {
            str << wxT("wxSize(") << parentVariable << wxT("->ConvertDialogToPixels(wxSize(");
            str << width << wxT(", ") << height << wxT(")).x, ") << height << wxT(")");
        }
        else
        {
            str << parentVariable << wxT("->ConvertDialogToPixels(wxSize(");
            str << width << wxT(", ") << height << wxT("))");
        }
#endif
        return str;
    }
    else
    {
        wxString str;
        str << wxT("wxSize(") << width << wxT(", ") << height << wxT(")");
        return str;
    }
}

/// Make an appropriate wxPoint string, possibly with
/// dialog units call.
wxString wbProxy::MakePosition(const wxString& parentVariable)
{
    long x = GetPropertyLong(wxT("X"));
    long y = GetPropertyLong(wxT("Y"));
    if (x == -1 && y == -1)
        return wxString(wxT("wxDefaultPosition"));
    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
    {
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();
    }
    if (useDialogUnits && !parentVariable.IsEmpty())
    {
        wxString str;
        str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", ");
        str << wxT("wxPoint(") << x << wxT(", ") << y << wxT("))");
        return str;
    }
    else
    {
        wxString str;
        str << wxT("wxPoint(") << x << wxT(", ") << y << wxT(")");
        return str;
    }
}

/// Returns the names of all translatable properties in this proxy.
void wbProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
#if 0
    wxObjectList::compatibility_iterator node = GetProperties().GetList().GetFirst();
    while (node)
    {
        wbProperty* p = (wbProperty*) node->GetData();

        // Individual proxies will need to pick apart multiple-item
        // strings

        if (p->GetVariant().IsType(wxT("string")) &&
            p->GetEditorType() != wxT("filename") &&
            p->GetEditorType() != wxT("image"))
        {
            properties.Add(p->GetName());
        }
        node = node->GetNext();
    }
#endif
}

/// Adds translatable properties to symbol table, for just this proxy.
void wbProxy::AddTranslatableSymbols()
{
    wxArrayString properties;
    EnumerateTranslatableProperties(properties);

    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        wbProperty* prop = GetProperties().FindProperty(properties[i]);
        if (prop)
        {
            wxString value = prop->GetValue();
            
            if (prop->GetEditorType() == wxT("stringlist"))
            {
                // Pick apart the list
                wxArrayString itemsArray;
                SplitStrings(value, itemsArray);
                size_t j;
                for (j = 0; j < itemsArray.GetCount(); j++)
                {
                    wxString v = itemsArray[j];
                    wxString dummy = GenerateQuotedString(v);
                    dummy.Empty();
                }
            }
            else
            {
                // Implicitly adds to symbol table
                wxString dummy = GenerateQuotedString(value);
                dummy.Empty();
            }
        }
    }
}

/// Adds translatable properties to symbol table, for whole hierarchy.
void wbProxy::AddTranslatableSymbolsRecursively()
{
    AddTranslatableSymbols();
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        if (!child->HasOwnFiles())
            child->AddTranslatableSymbolsRecursively();
        node = node->GetNext();
    }
}

/// Add basic sizer item properties (alignment etc.)
void wbProxy::AddSizerItemProperties(wbProxy* parent)
{
    if (IsKindOf(CLASSINFO(wbWindowProxy)) || IsKindOf(CLASSINFO(wbSpacerProxy)))
    {
        stPropertyCategory category(wxTRANSLATE("Size"));

#if wbUSE_ABSOLUTE
        if (!IsKindOf(CLASSINFO(wbSpacerProxy)))
        {
            GetProperties().AddProperty(
                new wbProperty(
                wxT("The X position. -1 indicates the default position."),
                wxVariant((long) -1, wxT("X")),
                wxT("") // editor
                ));

            GetProperties().AddProperty(
                new wbProperty(
                wxT("The Y position. -1 indicates the default position."),
                wxVariant((long) -1, wxT("Y")),
                wxT("") // editor
                ));
        }
#endif
        GetProperties().AddProperty(
            new wbProperty(
            _("The item width. Set this to -1 to use the default width."),
            wxVariant((long) -1, wxT("Width"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The item height. Set this to -1 to use the default height."),
            wxVariant((long) -1, wxT("Height"))));
    }

    {
        stPropertyCategory category(wxTRANSLATE("Sizer"));
        wbProperty* prop = new wbProperty(
            _("Horizontal alignment of the item"),
            wxVariant(wxT("Centre"), wxT("AlignH")),
            wxT("choice") // editor
            );
        wxArrayString hChoices;
        hChoices.Add(wxT("Left"));
        hChoices.Add(wxT("Right"));
        hChoices.Add(wxT("Centre"));
        hChoices.Add(wxT("Expand"));
        prop->SetChoices(hChoices);
        
        GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            wxT("Vertical alignment of the item"),
            wxVariant(wxT("Centre"), wxT("AlignV")),
            wxT("choice") // editor
            );
        wxArrayString vChoices;
        vChoices.Add(wxT("Top"));
        vChoices.Add(wxT("Bottom"));
        vChoices.Add(wxT("Centre"));
        vChoices.Add(wxT("Expand"));
        prop->SetChoices(vChoices);
        
        GetProperties().AddProperty(prop);
        
        GetProperties().AddProperty(new wbProperty(
            wxT("Amount that the item can stretch in its main orientation. Zero if it cannot stretch."),
            wxVariant((long) 0, wxT("Stretch factor"))));

        GetProperties().AddProperty(new wbProperty(
            wxT("The border size."),
            //wxVariant((long) ConvertUnitX(5, false /* from pixels to dialog units */, parent), wxT("Border"))));
            wxVariant((long) ConvertToDialogUnitsDefaultX(wbBORDER_SIZE, parent), wxT("Border"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            wxT("Check to use a left border."),
            wxVariant((bool) true, wxT("wxLEFT")),
            wxT(""), // editor
            wxT("border-style"), // group name
            wxT(""), // exclusivity group name
            wxLEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            wxT("Check to use a right border."),
            wxVariant((bool) true, wxT("wxRIGHT")),
            wxT(""), // editor
            wxT("border-style"), // group name
            wxT(""), // exclusivity group name
            wxRIGHT));
        
        GetProperties().AddProperty(
            new wbProperty(
            wxT("Check to use a top border."),
            wxVariant((bool) true, wxT("wxTOP")),
            wxT(""), // editor
            wxT("border-style"), // group name
            wxT(""), // exclusivity group name
            wxTOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            wxT("Check to use a bottom border."),
            wxVariant((bool) true, wxT("wxBOTTOM")),
            wxT(""), // editor
            wxT("border-style"), // group name
            wxT(""), // exclusivity group name
            wxBOTTOM));
        
        GetProperties().AddProperty(
            new wbProperty(
            wxT("Keeps the element's aspect ratio when resizing."),
            wxVariant((bool) false, wxT("wxSHAPED")),
            wxT(""), // editor
            wxT("sizer-flag"), // group name
            wxT(""), // exclusivity group name
            wxSHAPED));
        
        wbProperty* adjustMinSizeProp = GetProperties().AddProperty(
            new wbProperty(
            wxT("Makes the minimal size of the control dynamically adjust to the value returned by its GetAdjustedBestSize() method. This allows, for example, for correct layout of a static text control even if its text is changed during run-time. This is obsolete from wxWidgets 2.5.2; dynamic adjustment now always occurs, unless you use wxFIXED_MINSIZE."),
            wxVariant((bool) false, wxT("wxADJUST_MINSIZE")),
            wxT(""), // editor
            wxT("sizer-flag"), // group name
            wxT("min-size"), // exclusivity group name
            wxADJUST_MINSIZE));
        
        adjustMinSizeProp->SetMinMaxVersion(wxT("2.3.0"), wxT("2.5.1"));
        
        /*
        #ifndef wxFIXED_MINSIZE
        #define wxFIXED_MINSIZE 0
        #endif
        */
        
        wbProperty* fixedMinSizeProp = GetProperties().AddProperty(
            new wbProperty(
            wxT("Prevents the minimal size of the control from being dynamically adjusted to the value returned by its GetAdjustedBestSize(). This is only available from wxWidgets 2.5.2 and above."),
            wxVariant((bool) false, wxT("wxFIXED_MINSIZE")),
            wxT(""), // editor
            wxT("sizer-flag"), // group name
            wxT("min-size"), // exclusivity group name
            wxFIXED_MINSIZE));

        fixedMinSizeProp->SetMinMaxVersion(wxT("2.5.2"), wxT(""));

        wbProperty* reserveSpaceEvenIfHidden = GetProperties().AddProperty(
            new wbProperty(
            wxT("Normally wxSizers don't allocate space for hidden windows or other items. This flag overrides this behavior so that sufficient space is allocated for the window even if it isn't visible. This makes it possible to dynamically show and hide controls without resizing the parent dialog, for example. This was introduced in wxWidgets 2.8.8."),
            wxVariant((bool) false, wxT("wxRESERVE_SPACE_EVEN_IF_HIDDEN")),
            wxT(""), // editor
            wxT("sizer-flag"), // group name
            wxT(""), // exclusivity group name
            wxRESERVE_SPACE_EVEN_IF_HIDDEN));
        
        reserveSpaceEvenIfHidden->SetMinMaxVersion(wxT("2.8.8"), wxT(""));
        
    }

}

void wbProxy::AddHelpProperties(bool includeTooltip)
{
    GetProperties().AddProperty(
        new wbProperty(
        wxT("Help text for context-sensitive help."),
        wxVariant(wxT(""), wxT("Help text")),
        wxT("multiline")));

    if (includeTooltip)
    {
        GetProperties().AddProperty(
            new wbProperty(
            wxT("Tooltip text."),
            wxVariant(wxT(""), wxT("Tooltip text")),
            wxT("multiline")));
    }
}

void wbProxy::AddPlatformProperties()
{
    wbProperty* prop = new wbProperty(
        wxT("Specify comma-separated symbols for this element and its descendants. The default is &lt;Any platform&gt;. Example: __WXGTK__,__WXMAC__.<P>\
Suitable tests will be inserted into generated C++ code. If you are using XRC, you can use only the symbols __WXMSW__, __UNIX__, __WXMAC__ or __WXOS2__."),
        wxVariant(wxT("<Any platform>"), wxT("Platform")),
        wxT("editablechoice") // editor
        );
    wxArrayString platformChoices;
    platformChoices.Add(wxT("<Any platform>"));
    platformChoices.Add(wxT("__WXMSW__"));
    platformChoices.Add(wxT("__WXGTK__"));
    platformChoices.Add(wxT("__WXMAC__"));
    platformChoices.Add(wxT("__WXMAC_OSX__"));
    platformChoices.Add(wxT("__WXMAC_CLASSIC__"));
    platformChoices.Add(wxT("__WXCOCOA__"));
    platformChoices.Add(wxT("__WXWINCE__"));
    platformChoices.Add(wxT("__WXMOTIF__"));
    platformChoices.Add(wxT("__WXX11__"));
    platformChoices.Add(wxT("__UNIX__"));
    platformChoices.Add(wxT("__WXOS2__"));
    prop->SetChoices(platformChoices);

    GetProperties().AddProperty(prop);
}

/// Apply generic properties.
wbApplyValue wbProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name(prop->GetName());

    if (name == wxT("AlignH") || name == wxT("AlignV") ||
        name == wxT("wxLEFT") || name == wxT("wxRIGHT") ||
        name == wxT("wxTOP") || name == wxT("wxBOTTOM") ||
        name == wxT("wxSHAPED") || name == wxT("wxADJUST_MINSIZE"))
    {
        ApplySizerStyle();
        return wbOK;
    }
    else if (name == wxT("Border"))
    {
        ApplySizerBorder();
        return wbOK;
    }
    else if (name == wxT("Stretch factor") || prop->GetGroupName() == wxT("sizer-flag"))
    {
        if (name == wxT("Stretch factor"))
        {
            if (prop->GetVariant().GetLong() < 0)
            {
                prop->GetVariant() = oldValue;
                return wbFAIL;
            }
        }
        ApplySizerOption();
        return wbOK;
    }
    else if (name == wxT("Implementation filename") || 
             name == wxT("Header filename") ||
             name == wxT("XRC filename"))
    {
        if (recreate)
        {
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            wxString msg;
            if (dialogModule->FilenameWasUsed(GetPertinentProxy()->GetDocument()->GetProject(), prop->GetValue(), this, msg))
            {
                prop->GetVariant() = oldValue;
                wxMessageBox(msg, _("Change Filename"), wxICON_EXCLAMATION|wxOK, wxTheApp->GetTopWindow());
                return wbFAIL;
            }

            // Check if the filename was used already in this proxy
            wxArrayString filenames;
            if (name != wxT("Implementation filename"))
                filenames.Add(GetPropertyString(wxT("Implementation filename")));
            if (name != wxT("Header filename"))
                filenames.Add(GetPropertyString(wxT("Header filename")));
            if (name != wxT("XRC filename"))
                filenames.Add(GetPropertyString(wxT("XRC filename")));
            if (!prop->GetValue().IsEmpty() && filenames.Index(prop->GetValue()) != wxNOT_FOUND)
            {
                prop->GetVariant() = oldValue;
                wxMessageBox(_("Sorry, that filename was already used in this element."), _("Change Filename"), wxICON_EXCLAMATION|wxOK, wxTheApp->GetTopWindow());
                return wbFAIL;
            }

            wbDialogView* view = NULL;
            if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetViewableDocument())
                view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument()->GetView(), wbDialogView);

            if (view)
            {
                if (name == wxT("Implementation filename"))
                    view->DoRenameImplementationFilename(oldValue.GetString(), prop->GetValue(), GetPertinentProxy()->GetDocument());
                else if (name != wxT("Header filename"))
                    view->DoRenameHeaderFilename(oldValue.GetString(), prop->GetValue(), GetPertinentProxy()->GetDocument());
                else if (name != wxT("XRC filename"))
                    view->DoRenameXRCFilename(oldValue.GetString(), prop->GetValue(), GetPertinentProxy()->GetDocument());
            }

            // Make all makefiles/project files dirty
            if (name != wxT("XRC filename"))
            {
                pmProject* project = GetPertinentProxy()->GetDocument()->GetProject();
                if (dialogModule && project)
                    dialogModule->SetMakefileDirty(project, NULL, true, true);
            }
        }
        return wbOK;
    }
    else if (name == wxT("Id name"))
    {
        // Use 'recreate' as a hint we're doing this as initialisation
        // and don't have to do any fancy processing due to user
        // initialisation
        if (recreate)
        {
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            pmProject* project = GetPertinentProxy()->GetDocument()->GetProject();
            if (dialogModule && project)
                dialogModule->MakeAppDirtyIfNecessary(project, this);

            wxString value = prop->GetValue();
            int id = GetStandardIdentifierForName(value);
            if (id != -1 || value == wxT("wxID_ANY"))
            {
                wbProperty* idProp = GetProperties().FindProperty(wxT("Id value"));
                if (idProp)
                {
                    idProp->GetVariant() = (long) id;
                }
                if (IsKindOf(CLASSINFO(wbButtonProxy)))
                {
                    wbButtonProxy* buttonProxy = (wbButtonProxy*) this;
                    wxButton* button = wxDynamicCast(buttonProxy->GetWindow(), wxButton);
                    wbProperty* labelProp = GetProperties().FindProperty(wxT("Label"));
                    if (labelProp && wxIsStockID(id))
                    {
                        wxString stockLabel = wxGetStockLabel(id);

                        // Correct an error in the definitions - OK and Cancel shouldn't have hotkeys
                        // according to the Microsoft standards
                        if (id == wxID_OK || id == wxID_CANCEL)
                            stockLabel.Replace(wxT("&"), wxEmptyString);

                        labelProp->GetVariant() = stockLabel;
                        if (button)
                            button->SetLabel(stockLabel);
                    }
                }
            }
            else
            {
                // Not a standard identifier. Is it an existing one?
                
                bool idExists = false;
                int existingId = -1;
                wbProxy* topProxy = FindTopLevelProxy();
                if (topProxy)
                {
                    // Temporarily change the name so we don't find it below
                    
                    prop->GetVariant() = wxT("");
                    wbProxy* otherProxy = FindWindowByIdName(value, topProxy);
                    prop->GetVariant() = value;
                    
                    if (otherProxy && otherProxy != this && otherProxy->GetProperties().FindProperty(wxT("Id name")))
                    {
                        existingId = otherProxy->GetPropertyLong(wxT("Id value"));
                        idExists = true;
                    }
                }
                
                if (idExists)
                {
                    // Note: this will presumably get overridden if we reallocate ids.
                    // We could gather all the same id names and change them in one
                    // go, perhaps. Or keep a note of all changed ids/values, and use the
                    // existing value after changing the first one.
                    wbProperty* idProp = GetProperties().FindProperty(wxT("Id value"));
                    idProp->GetVariant() = (long) existingId;
                }
                else
                {
                    if (GetStandardIdentifierForName(oldValue.GetString()) != -1 || oldValue.GetString() == wxT("wxID_ANY"))
                    {
                        // If we're going from a standard identifier
                        // to a custom one, generate a new id. If we're going
                        // from an existing (non-standard) one to a new name,
                        // assume we'll type a new value ourselves.
                        AllocateNewWindowId();
                    }
                }
            }            
            
            wbDialogView* view = NULL;
            if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetViewableDocument())
                view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument()->GetView(), wbDialogView);
            if (view)
            {                    
                // Change all the function names that haven't
                // been customized by the user, and as a side-effect,
                // add a list of changes to be made to the source code.
                if (view->GetEventEditor()->GetDocument() == GetPertinentProxy()->GetDocument())
                    view->GetEventEditor()->ChangeIdName(oldValue.GetString(), value);
            }

            if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->IsIndependent())
            {
                // An independent class should have the id name changed in its header file if necessary
                AddIdNameChange(GetPertinentProxy()->GetPropertyString(wxT("Class")), oldValue.GetString(), value);
            }

        }
        UpdateTreeItem();
        return wbOK;
    }
    else if (name == wxT("Member variable name"))
    {
        // Use recreate (i.e. can recreate the control in this context) as a hint that we're
        // doing this interactively, not at initialisation
        wxString val = prop->GetVariant().GetString();

        if (recreate && !val.IsEmpty() && pmGetProjectManager().GetConfigValueBool(wxT("CodeGeneration/UseMemberVariableForIdName")))
        {
            GenerateIdFromMember(val);
#if 0
            wxString idName = GetPropertyString(wxT("Id name"));
            int id = GetStandardIdentifierForName(idName);
            if ((id == -1) || (idName == wxT("wxID_ANY")))
            {
                wbProxy* topProxy = FindTopLevelProxy();
                wxString prefix, suffix;

                // Prepend the prefix for this dialog
                if (topProxy && topProxy->GetDocument() && topProxy->GetDocument()->GetUsingIdPrefix())
                {
                    if (!topProxy->GetDocument()->GetIdPrefix().IsEmpty())
                    {
                        if (prefix.Left(3) == wxT("ID_"))
                            prefix = prefix.Mid(3);
                        
                        wxString p = topProxy->GetDocument()->GetIdPrefix();
                        prefix = p + prefix;
                    }
                }

                // Apppend the prefix for this dialog
                if (topProxy && topProxy->GetDocument() && topProxy->GetDocument()->GetUsingIdSuffix())
                    suffix = topProxy->GetDocument()->GetIdSuffix();

                if (val.Left(2) == wxT("m_"))
                    val = val.Mid(2);

                if (!val.IsEmpty())
                {
                    val = val.Mid(0, 1).Upper() + val.Mid(1);
                    val = prefix + val + suffix;

                    if (val != idName)
                    {
                        SetPropertyString(wxT("Id name"), val, false);
                        
                        wbDialogView* view = NULL;
                        if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetViewableDocument())
                            view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument()->GetView(), wbDialogView);
                        if (view)
                        {                    
                            // Change all the function names that haven't
                            // been customized by the user, and as a side-effect,
                            // add a list of changes to be made to the source code.
                            if (view->GetEventEditor()->GetDocument() == GetPertinentProxy()->GetDocument())
                                view->GetEventEditor()->ChangeIdName(idName, val);
                        }
                        
                        UpdateTreeItem();
                    }
                }
            }
#endif
        }

        // Since sizers now display member name
        if (!((oldValue.GetString() == prop->GetValue()) && oldValue.GetString().IsEmpty()))
            UpdateTreeItem();

        return wbOK;
    }

    else if (prop->GetGroupName() == wxT("window-style"))
    {
        if (recreate && IsVisibleForPlatform())
            GetPertinentProxy()->RecreateElementHierarchy();
        return wbOK;
    }
    else if (name == wxT("Platform"))
    {
        if (recreate)
        {
            if (IsVisibleForPlatform())
                GetPertinentProxy()->RecreateElementHierarchy();
            else
            {
                GetPertinentProxy()->DestroyElements();
                GetPertinentProxy()->GetParent()->OnRemoveChild(this, wbREMOVE_CHILD_HIDING);
            }
            wbProxy* topProxy = FindTopLevelProxy();
            if (topProxy)
                topProxy->UpdateDialogLayout();
        }
        return wbOK;
    }
    else if (name == wxT("Hidden"))
    {
        // Don't hide top-level window
        if (recreate && GetParent())
        {
            if (GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))
            {
                // Special case
                GetPertinentProxy()->GetParent()->RecreateElementHierarchy();
            }
            else
            {
                if (IsVisibleForPlatform())
                    GetPertinentProxy()->RecreateElementHierarchy();
                else
                {
                    GetPertinentProxy()->DestroyElements();
                    GetPertinentProxy()->GetParent()->OnRemoveChild(this, wbREMOVE_CHILD_HIDING);
                }
            }

            wbProxy* topProxy = FindTopLevelProxy();
            if (topProxy)
                topProxy->UpdateDialogLayout();
        }
        return wbOK;
    }
#if wbUSE_GRID_BAG_SIZER
    else if (name == wxT("Grid x") || name == wxT("Grid y"))
    {
        wbGridBagSizerProxy* gridBagSizerProxy = wxDynamicCast(GetParent(), wbGridBagSizerProxy);
        wbWindowProxy* windowProxy = wxDynamicCast(this, wbWindowProxy);
        wbSizerProxy* sizerProxy = wxDynamicCast(this, wbSizerProxy);
        wbSpacerProxy* spacerProxy = wxDynamicCast(this, wbSpacerProxy);

        int value = (int) prop->GetVariant().GetLong();

        if (value < 0)
        {
            wxMessageBox(_("Cannot set grid position to this value."), _("Grid Bag Sizer Move"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());
            prop->GetVariant() = oldValue;
            return wbFAIL;
        }

        if (gridBagSizerProxy)
        {
            wxGridBagSizer* gridBagSizer = wxDynamicCast(gridBagSizerProxy->GetSizer(), wxGridBagSizer);
            if (gridBagSizer)
            {            
                long x = 0;
                long y = 0;
                if (name == wxT("Grid x"))
                {
                    x = value;
                    y = GetPropertyLong(wxT("Grid y"));
                }
                else
                {
                    x = GetPropertyLong(wxT("Grid x"));
                    y = value;
                }

                wxGBSizerItem* currentItem = NULL;
                if (spacerProxy)
                {
                    int pos = spacerProxy->FindSizerIndex();
                    if (pos < 0 || pos >= (int) gridBagSizer->GetChildren().GetCount())
                    {
                    }
                    else
                    {
                        wxGBPosition gbPos = gridBagSizer->GetItemPosition(pos);
                        currentItem = gridBagSizer->FindItemAtPosition(gbPos);
                    }
                }
                else if (windowProxy)
                    currentItem = gridBagSizer->FindItem(windowProxy->GetWindow());
                else if (sizerProxy)
                    currentItem = gridBagSizer->FindItem(sizerProxy->GetSizer());

                if (!currentItem || gridBagSizer->CheckForIntersection(wxGBPosition(y, x), currentItem->GetSpan(), currentItem))
                {
                    wxLogError(wxString::Format(_("Cannot move to this position (%d, %d)."), (int) x, (int) y));
                    prop->GetVariant() = oldValue;
                    return wbFAIL;
                }

                m_gridPosition = wxPoint(x, y);

                if (windowProxy && windowProxy->GetWindow())
                    gridBagSizer->SetItemPosition(windowProxy->GetWindow(), wxGBPosition(y, x));
                else if (sizerProxy && sizerProxy->GetSizer())
                    gridBagSizer->SetItemPosition(sizerProxy->GetSizer(), wxGBPosition(y, x));
                else if (spacerProxy)
                {
                    int pos = spacerProxy->FindSizerIndex();
                    if (pos != wxNOT_FOUND)
                        gridBagSizer->SetItemPosition(pos, wxGBPosition(y, x));
                }
            }
        }

        return wbOK;
    }
    else if (name == wxT("Span x") || name == wxT("Span y"))
    {
        wbGridBagSizerProxy* gridBagSizerProxy = wxDynamicCast(GetParent(), wbGridBagSizerProxy);
        wbWindowProxy* windowProxy = wxDynamicCast(this, wbWindowProxy);
        wbSizerProxy* sizerProxy = wxDynamicCast(this, wbSizerProxy);
        wbSpacerProxy* spacerProxy = wxDynamicCast(this, wbSpacerProxy);

        if (gridBagSizerProxy)
        {
            wxGridBagSizer* gridBagSizer = wxDynamicCast(gridBagSizerProxy->GetSizer(), wxGridBagSizer);
            if (gridBagSizer)
            {            
                long x = 0;
                long y = 0;
                if (name == wxT("Span x"))
                {
                    x = prop->GetVariant().GetLong();
                    y = GetPropertyLong(wxT("Span y"));
                    if (x < 1)
                    {
                        x = 1;
                        SetPropertyLong(wxT("Span x"), x, false);
                    }
                }
                else
                {
                    x = GetPropertyLong(wxT("Span x"));
                    y = prop->GetVariant().GetLong();
                    if (y < 1)
                    {
                        y = 1;
                        SetPropertyLong(wxT("Span y"), y, false);
                    }
                }

                wxGBPosition cellPos(GetPropertyLong(wxT("Grid y")), GetPropertyLong(wxT("Grid x")));
                wxGBSpan cellSpan(y, x);

                if (windowProxy && windowProxy->GetWindow())
                {
                    wxGBSizerItem* thisItem = gridBagSizer->FindItem(windowProxy->GetWindow());
                    if (thisItem && gridBagSizer->CheckForIntersection(cellPos, cellSpan, thisItem))
                    {
                        wxMessageBox(_("This span would overlap another item."), _("Grid bag item span"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());
                        prop->GetVariant() = oldValue;
                        return wbFAIL;
                    }
                    else
                        gridBagSizer->SetItemSpan(windowProxy->GetWindow(), cellSpan);
                }
                else if (sizerProxy && sizerProxy->GetSizer())
                {
                    wxGBSizerItem* thisItem = gridBagSizer->FindItem(sizerProxy->GetSizer());
                    if (thisItem && gridBagSizer->CheckForIntersection(cellPos, cellSpan, thisItem))
                    {
                        wxMessageBox(_("This span would overlap another item."), _("Grid bag item span"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());
                        prop->GetVariant() = oldValue;
                        return wbFAIL;
                    }
                    else
                    {
                        if (gridBagSizer->FindItem(sizerProxy->GetSizer()))
                            gridBagSizer->SetItemSpan(sizerProxy->GetSizer(), cellSpan);
                    }
                }
                else if (spacerProxy)
                {
                    wxGBSizerItem* thisItem = gridBagSizer->FindItemAtPosition(cellPos);
                    if (thisItem && gridBagSizer->CheckForIntersection(cellPos, cellSpan, thisItem))
                    {
                        wxMessageBox(_("This span would overlap another item."), _("Grid bag item span"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());
                        prop->GetVariant() = oldValue;
                        return wbFAIL;
                    }
                    else
                    {
                        int pos = spacerProxy->FindSizerIndex();
                        if (pos != wxNOT_FOUND && pos < (int) gridBagSizer->GetChildren().GetCount())
                            gridBagSizer->SetItemSpan(pos, cellSpan);
                    }
                }
                m_gridSpan = wxSize(x, y);
            }
        }

        return wbOK;
    }
#endif
    return wbUNKNOWN;
}

/// Determine whether the given property can be user-edited.
bool wbProxy::CanEditProperty(wbProperty* prop)
{
    wxString name(prop->GetName());
    if (name == wxT("AlignV") || name == wxT("AlignH"))
    {
        wbSizerProxy* parentProxy = wxDynamicCast(GetParent(), wbSizerProxy);
        if (!parentProxy)
            return false;

        // wxASSERT( parentProxy != NULL );
        if (parentProxy)
        {
            if (name == wxT("AlignV"))
            {
                return parentProxy->AllowChildOrientation(wxVERTICAL);
            }
            else if (name == wxT("AlignH"))
            {
                return parentProxy->AllowChildOrientation(wxHORIZONTAL);
            }
        }
    }
    else if (name == wxT("Id value"))
    {
        wxString nameValue = GetPropertyString(wxT("Id name"));
        int id = GetStandardIdentifierForName(nameValue);

        // Can edit the value if it's not a standard name.
        return (id == -1);
    }
    else if (name == wxT("Id name"))
    {
        // If the element has been 'locked', we don't want to edit
        // the id name (for example it's a child of a wbStdDialogButtonSizerProxy)
        if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetLocked())
            return false;
    }
    else if (name == wbDATA_EXCHANGE_CLASS_NAME || name == wbDATA_EXCHANGE_IMPLEMENTATION_FILENAME || name == wbDATA_EXCHANGE_HEADER_FILENAME || name == wbDATA_EXCHANGE_MANAGER_WINDOW || name == wbDATA_EXCHANGE_DATA_SOURCE)
    {
        return IsIndependent();
    }

    return true;
}


int wbProxy::GetSizerStyle()
{
    // Horizontal alignment applies if the parent is
    // vertical, vertical alignment applies if the parent
    // is horizontal.
    // But for grid sizer parents, both alignments apply.

    int flag = 0;

    wxString verticalAlign = GetPropertyString(wxT("AlignV"));
    wxString horizontalAlign = GetPropertyString(wxT("AlignH"));

    if (GetParent() && GetParent()->AllowChildOrientation(wxHORIZONTAL))
    {
        if (horizontalAlign == wxT("Left"))
            flag |= wxALIGN_LEFT;
        else if (horizontalAlign == wxT("Right"))
            flag |= wxALIGN_RIGHT;
        else if (horizontalAlign == wxT("Centre"))
            flag |= wxALIGN_CENTER_HORIZONTAL;
        else if (horizontalAlign == wxT("Expand"))
            flag |= wxGROW;
    }
    if (GetParent() && GetParent()->AllowChildOrientation(wxVERTICAL))
    {
        if (verticalAlign == wxT("Top"))
            flag |= wxALIGN_TOP;
        else if (verticalAlign == wxT("Bottom"))
            flag |= wxALIGN_BOTTOM;
        else if (verticalAlign == wxT("Centre"))
            flag |= wxALIGN_CENTER_VERTICAL;
        else if (verticalAlign == wxT("Expand"))
            flag |= wxGROW;
    }

    int borderStyle = GetProperties().CombineStyles(wxT("border-style"), GetTargetVersion());

    int miscFlag = GetProperties().CombineStyles(wxT("sizer-flag"), GetTargetVersion());

    // We need to do some juggling to simulate the UI behaviour depending
    // on what the current specified wxWidgets target version is.
    // In other words, when the target version doesn't support a particular
    // flag, we specify what other flag should be used (or not used)
    // to emulate the behaviour.
    // Note that this doesn't affect the values written to XRC or C++,
    // because we'll filter these out according to the version information
    // built into the properties.

    wxString targetVersion = GetTargetVersion();

    bool adjustMinSize = GetPropertyBool(wxT("wxADJUST_MINSIZE"));
#if !wxCHECK_VERSION(2,5,2)
    bool fixedMinSize = GetPropertyBool(wxT("wxFIXED_MINSIZE"));
#endif
    if (!targetVersion.IsEmpty() && targetVersion != wxT("<Any>"))
    {        
#if !wxCHECK_VERSION(2,5,2)
        // Compiled on 2.4.x, emulating 2.5.x
        if (wbVersionGe(targetVersion, wxT("2.5.2")))
        {
            // If wxFIXED_MINSIZE, that means we implement it
            // by reverting to normal non-adjusted min size
            if (fixedMinSize)
                miscFlag = miscFlag & ~wxADJUST_MINSIZE;
        }
#else
        // Compiled on 2.5.x, emulating 2.4.x
        if (wbVersionGt(wxT("2.5.2"), targetVersion))
        {
            // If wxADJUST_MINSIZE, that means we implement it
            // by reverting to normal non-fixed min size
            if (adjustMinSize)
                miscFlag = miscFlag & ~wxFIXED_MINSIZE;
        }
#endif
    }

    flag |= borderStyle;
    flag |= miscFlag;

    return flag;
}

int wbProxy::GetWindowStyle()
{
    int flags = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    return flags;
}

wxString wbProxy::GetSizerStyleString()
{
    // Horizontal alignment applies if the parent is
    // vertical, vertical alignment applies if the parent
    // is horizontal.
    // But for grid sizer parents, both alignments apply.

    wxString flag;

    wxString verticalAlign = GetPropertyString(wxT("AlignV"));
    wxString horizontalAlign = GetPropertyString(wxT("AlignH"));

    if (GetParent()->AllowChildOrientation(wxHORIZONTAL))
    {
        if (horizontalAlign == wxT("Left"))
            flag = wxT("wxALIGN_LEFT");
        else if (horizontalAlign == wxT("Right"))
            flag = wxT("wxALIGN_RIGHT");
        else if (horizontalAlign == wxT("Centre"))
            flag = wxT("wxALIGN_CENTER_HORIZONTAL");
        else if (horizontalAlign == wxT("Expand"))
            flag = wxT("wxGROW");
    }
    if (GetParent()->AllowChildOrientation(wxVERTICAL))
    {
        wxString vertAlignStr;
        if (verticalAlign == wxT("Top"))
            vertAlignStr = wxT("wxALIGN_TOP");
        else if (verticalAlign == wxT("Bottom"))
            vertAlignStr = wxT("wxALIGN_BOTTOM");
        else if (verticalAlign == wxT("Centre"))
            vertAlignStr = wxT("wxALIGN_CENTER_VERTICAL");
        else if (verticalAlign == wxT("Expand"))
        {
            if (flag.Find(wxT("wxGROW")) == wxNOT_FOUND)
                vertAlignStr = wxT("wxGROW");
        }

        if (!vertAlignStr.IsEmpty())
        {
            if (!flag.IsEmpty())
                flag << wxT("|");
            flag << vertAlignStr;
        }
    }

    wxString borderStyle = GetProperties().CombineStylesString(wxT("border-style"), GetTargetVersion());
    borderStyle.Replace(wxT("wxLEFT|wxRIGHT|wxTOP|wxBOTTOM"),wxT("wxALL")) ;
    if (!borderStyle.IsEmpty())
    {
        if (!flag.IsEmpty())
            flag << wxT("|");
        flag << borderStyle;
    }
    wxString miscFlag = GetProperties().CombineStylesString(wxT("sizer-flag"), GetTargetVersion());
    if (!miscFlag.IsEmpty())
    {
        if (!flag.IsEmpty())
            flag << wxT("|");
        flag << miscFlag;
    }
    if (flag.IsEmpty())
        flag = wxT("0");

    return flag;
}

void wbProxy::ApplySizerStyle()
{
    // Horizontal alignment applies if the parent is
    // vertical, vertical alignment applies if the parent
    // is horizontal.
    // But for grid sizer parents, both alignments apply.

    int flag = GetSizerStyle();

    wxSizerItem* sizerItem = FindSizerItem();
    if (sizerItem)
        sizerItem->SetFlag(flag);
}

/// Get the option
int wbProxy::GetSizerOption()
{
    return (int) GetPropertyLong(wxT("Stretch factor"));
}

/// Apply the generalised sizer style (flag)
void wbProxy::ApplySizerOption()
{
    int option = GetSizerOption();

    wxSizerItem* sizerItem = FindSizerItem();
    if (sizerItem)
#if wxCHECK_VERSION(2, 5, 0)
        sizerItem->SetProportion(option);
#else
        sizerItem->SetOption(option);
#endif 
}

/// Get the border
int wbProxy::GetSizerBorder(bool convertUnit)
{
    int border = (int) GetPropertyLong(wxT("Border"));
    if (convertUnit && !GetUseSizerPixelCompatibility())
        return ConvertUnit(wxSize(border, -1)).x;
    else
        return border;
}

/// Apply the generalised sizer style (flag)
void wbProxy::ApplySizerBorder()
{
    int border = GetSizerBorder();

    wxSizerItem* sizerItem = FindSizerItem();
    if (sizerItem)
        sizerItem->SetBorder(border);
}

/// Gets the top-level sizer.
wbSizerProxy* wbProxy::FindTopLevelSizerProxy() const
{
    wbProxy* topProxy = FindTopLevelProxy();
    if (topProxy)
    {
        if (topProxy->GetChildren().GetCount() > 1)
            return NULL;
        
        wxObjectList::compatibility_iterator node = topProxy->GetChildren().GetFirst();
        if (!node)
            return NULL;
        return wxDynamicCast(node->GetData(), wbSizerProxy);
    }
    return NULL;
}

/// Find the sizer item for this element.
wxSizerItem* wbProxy::FindSizerItem()
{
    wbSizerProxy* sizerProxy = wxDynamicCast(GetParent(), wbSizerProxy);
    wbWindowProxy* thisWindowProxy = wxDynamicCast(this, wbWindowProxy);
    wbSizerProxy* thisSizerProxy = wxDynamicCast(this, wbSizerProxy);
    if (sizerProxy && sizerProxy->GetSizer())
    {
#if wxCHECK_VERSION(2, 5, 0)
        wxSizerItemList& children = sizerProxy->GetSizer()->GetChildren();
        wxSizerItemList::Node* node = children.GetFirst();
#else
        wxList& children = sizerProxy->GetSizer()->GetChildren();
        wxObjectList::compatibility_iterator node = children.GetFirst();
#endif
        while (node)
        {
            wxSizerItem* item = (wxSizerItem*) node->GetData();
            if (thisWindowProxy && item->GetWindow() == thisWindowProxy->GetWindow())
                return item;
            else if (thisSizerProxy && item->GetSizer() == thisSizerProxy->GetSizer())
                return item;

            node = node->GetNext();
        }
    }
    return NULL;
}

/// Clone the whole hierarchy
wbProxy* wbProxy::DeepClone()
{
    wbProxy* newProxy = Clone();
    if (!newProxy)
        return NULL;
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        wbProxy* newChildProxy = childProxy->DeepClone();
        if (!newChildProxy)
            return NULL;

        newProxy->AddChild(newChildProxy);

        node = node->GetNext();
    }
    return newProxy;
}

/// Allocate a C++ variable identifier for each proxy object
bool wbProxy::AllocateIdentifiers(int& id, bool alwaysAllocate)
{
    wxArrayString ids;
    GetIdentifiers(ids);

    return (DoAllocateIdentifiers(id, alwaysAllocate, ids) > 0);
}

int wbProxy::DoAllocateIdentifiers(int& id, bool alwaysAllocate, const wxArrayString& existingIds)
{
    wxString className = GetCustomizedCPPBaseClassName() ;
    if (className.Left(2) == wxT("wx"))
        className = className.Mid(2);

    // Allow for C++ namespaces - just use the final part of the class
    if (className.Find(wxT(':')) != wxNOT_FOUND)
        className = className.AfterLast(wxT(':'));

    int count = 0;

    wxString idStr;
    if (GetIdentifier().IsEmpty() || alwaysAllocate)
    {
        wxString idStr;

        do
        {
            idStr = wxString::Format(wxT("item%s%d"), className.c_str(), id);
            id ++;
        }
        while (existingIds.Index(idStr) != wxNOT_FOUND);

        if (GetIdentifier() != idStr)
            count ++;

        SetIdentifier(idStr);
    }

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        count += childProxy->DoAllocateIdentifiers(id, alwaysAllocate, existingIds);

        node = node->GetNext();
    }

    return count;
}

void wbProxy::GetIdentifiers(wxArrayString& ids)
{
    if (!GetIdentifier().IsEmpty())
        ids.Add(GetIdentifier());

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        childProxy->GetIdentifiers(ids);

        node = node->GetNext();
    }
}

/// Allocate a new ID for the new proxy
void wbProxy::AllocateNewWindowId()
{
    // wbProxy* topProxy = FindTopLevelProxy();

    wxString idName = GetPropertyString(wxT("Id name"));

    // Give a standard name its standard identifier
    long standardId = GetStandardIdentifierForName(idName);
    if (standardId != -1)
    {
        GetProperties().SetProperty(wxT("Id value"), standardId);
        return;
    }

    ReallocateNewWindowNamesAndIds(wbALLOCATE_ID_VALUE|wbALLOCATE_GLOBALLY);
}

/// Recursively reallocate id names and ids (e.g. when pasting a subtree
/// of controls/sizers). Derive the ID name from the
/// class name. If is standard id, leave it alone.
/// If is already unique, also leave it alone.
void wbProxy::ReallocateNewWindowNamesAndIds(int flags)
{
    wbProxy* topProxy = FindTopLevelProxy();
    if (!topProxy)
        return;

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wxASSERT( dialogModule != NULL );
    pmProject* project = topProxy->GetDocument()->GetProject();
    wxASSERT( project != NULL );

    pmDocument* startFrom = NULL;

    // If not global, start from this proxy, not the whole project.
    if ((flags & wbALLOCATE_GLOBALLY) == 0)
        startFrom = topProxy->GetDocument();

    if (flags & wbALLOCATE_RESET_VALUES_FIRST)
    {
        topProxy->ResetIdValues();
    }
    
    // We cache all the id names and values in the project so we
    // won't have to do a silly amount of searching

    dialogModule->ClearIdentifierTables();
    dialogModule->FillIdentifierTables(project, startFrom);

    ReallocateNewWindowNamesAndIdsHelper(dialogModule, project, topProxy, flags);

    dialogModule->ClearIdentifierTables();
}

/// Reset the id values to -1 so we won't take them into account when renumbering
void wbProxy::ResetIdValues()
{
    wxString oldName = GetProperties().FindPropertyValueString(wxT("Id name"));
    
    // Don't reallocate a standard identifier
    if (!oldName.IsEmpty() && sm_standardIdentifierNames.Index(oldName) == wxNOT_FOUND)
    {
        GetProperties().SetProperty(wxT("Id value"), (long) -1);
    }
    
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        childProxy->ResetIdValues();
        
        node = node->GetNext();
    }
}

void wbProxy::ReallocateNewWindowNamesAndIdsHelper(wbDialogModule* dialogModule, pmProject* project, wbProxy* topProxy, int flags)
{
    wbWindowProxy* windowProxy = wxDynamicCast(this, wbWindowProxy);

    wxString oldName = GetProperties().FindPropertyValueString(wxT("Id name"));
    bool dontReallocate = false;
    if (windowProxy)
    {
        int nameCount = dialogModule->GetIdentifierNameUsageCount(oldName);
        if ((flags & wbALLOCATE_ONLY_IF_ID_NAME_DUPLICATE) && nameCount <= 1)
            dontReallocate = true;
    }

    if ((flags & wbALLOCATE_CLASS) && IsIndependent() && !dontReallocate)
    {
        wxString prefixName = GetPropertyString(wxT("Class"));
        if (!prefixName.IsEmpty())
        {
            AllocateNewClassName(prefixName);
        }
    }

#if wbUSE_AUI_SUPPORT
    if (windowProxy && (flags & wbALLOCATE_AUI_PANE) && !dontReallocate)
    {
        if (GetProperties().FindProperty(wxT("AUI name")))
        {
            windowProxy->AllocateAuiName(GetParent());
        }
    }
#endif

    if (GetProperties().FindProperty(wxT("Id name")))
    {
        bool renameEventHandlers = false;
        bool isStandardIdentifier = false;

        wxString currentName = oldName;

        // Don't reallocate a standard identifier
        if (sm_standardIdentifierNames.Index(oldName) != wxNOT_FOUND)
        {
            // Do nothing
            isStandardIdentifier = true;
        }

        wxString memberVariable = GetPropertyString(wxT("Member variable name"));
        bool useMemberName = !memberVariable.IsEmpty() && pmGetProjectManager().GetConfigValueBool(wxT("CodeGeneration/UseMemberVariableForIdName"));

        if ((flags & wbALLOCATE_ID_NAME) != 0)
        {
            if (isStandardIdentifier)
            {
                // Do nothing
            }
            else if ((flags & wbALLOCATE_ALWAYS_RENAME) == 0 && (!useMemberName && !dialogModule->IsIdentifierNameTaken(oldName, oldName)))
            {
                // Do nothing, we're already unique
            }
            else
            {
                if (useMemberName)
                {
                    GenerateIdFromMember(memberVariable);
                    currentName = GetPropertyString(wxT("Id name"));
                    dialogModule->AddIdentifierName(currentName);
                }
                else if (!dontReallocate)
                {
                    wxString prefix = GetPropertyString(wxT("Class"));
                    wxString suffix;
                    if (prefix.IsEmpty())
                    {
                        prefix = GetCustomizedCPPBaseClassName();
                    }
                    
                    if (!prefix.IsEmpty())
                    {
                        prefix.MakeUpper();
                        if (prefix.Left(2) == wxT("WX"))
                            prefix = prefix.Mid(2);
                    }
                    // Prepend the prefix for this dialog
                    if (topProxy && topProxy->GetDocument() && topProxy->GetDocument()->GetUsingIdPrefix())
                    {
                        if (!topProxy->GetDocument()->GetIdPrefix().IsEmpty())
                        {
                            if (prefix.Left(3) == wxT("ID_"))
                                prefix = prefix.Mid(3);
                            
                            wxString p = topProxy->GetDocument()->GetIdPrefix();
                            prefix = p + prefix;
                        }
                    }
                    else
                    {
                        if (prefix.Left(2) != wxT("ID"))
                            prefix = wxT("ID_") + prefix;
                    }
                    
                    if (prefix.IsEmpty())
                    {
                        prefix = wxT("ID_WINDOW");
                    }
                    
                    if (topProxy && topProxy->GetDocument() && topProxy->GetDocument()->GetUsingIdSuffix())
                        suffix = topProxy->GetDocument()->GetIdSuffix();
                    
                    // Remove namespace syntax
                    prefix.Replace(wxT("::"), wxT("_"));

                    wxString name = prefix;

                    int i = 0;
                    while (dialogModule->IsIdentifierNameTaken(name, oldName))
                        //            while (dialogModule->FindWindowByIdName(project, name))
                    {
                        i ++;
                        name.Printf(wxT("%s%d%s"), prefix.c_str(), i, suffix.c_str());
                    }
                    if (name != oldName)
                    {
                        // Name changed, so use different event handlers
                        if ((flags & wbALLOCATE_RENAME_EVENT_HANDLERS) != 0)
                            renameEventHandlers = true;
                        
                        currentName = name;
                        GetProperties().SetProperty(wxT("Id name"), name);
                        dialogModule->AddIdentifierName(name);

                        UpdateTreeItem();
                    }
                }
            }
        }

        if ((flags & wbALLOCATE_ID_VALUE) != 0 /* && !isStandardIdentifier */ && !dontReallocate)
        {
            wxWindowID oldId = GetPropertyLong(wxT("Id value"));

            if (isStandardIdentifier /* && (oldId == 0 || oldId == -1) */)
            {
                wxWindowID id = GetStandardIdentifierForName(currentName);
                GetProperties().SetProperty(wxT("Id value"), (long) id);
            }
            else
            {
                wxWindowID id = topProxy->GetDocument()->GetBaseId();
                // while (dialogModule->FindWindowById(project, id))
                while (dialogModule->IsIdentifierValueTaken(id, oldId))
                {
                    id ++;
                }
                if (oldId != id)
                {
                    GetProperties().SetProperty(wxT("Id value"), (long) id);
                    dialogModule->AddIdentifierValue(id);
                }
            }
        }
        
        // Now rename the event handlers if we need to, otherwise they may clash
        // with the original event handlers
        if (renameEventHandlers && GetPertinentProxy()->GetDocument())
        {
            // Don't do source code substitution if we specify not to do it (e.g.
            // when pasting new object, as opposed to renaming existing one)
            ChangeIdName(oldName, currentName, (flags & wbALLOCATE_NO_SOURCE_RENAMING) == 0);
        }
    }

    if (windowProxy && (flags & wbALLOCATE_RESET_FILENAMES) != 0 && !dontReallocate)
    {
        // Remove filenames so we don't overwrite existing files
        if (GetProperties().FindProperty(wxT("Implementation filename")))
            GetProperties().SetProperty(wxT("Implementation filename"), wxString(wxT("")));
        
        if (GetProperties().FindProperty(wxT("Header filename")))
            GetProperties().SetProperty(wxT("Header filename"), wxString(wxT("")));
        
        if (GetProperties().FindProperty(wxT("XRC filename")))
            GetProperties().SetProperty(wxT("XRC filename"), wxString(wxT("")));

        if (GetPropertyBool(wxT("Separate files")))
            SetPropertyBool(wxT("Separate files"), false, false);
    }
    
    if ((flags & wbALLOCATE_RECURSE) != 0)
    {
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbProxy* childProxy = (wbProxy*) node->GetData();
            childProxy->ReallocateNewWindowNamesAndIdsHelper(dialogModule, project, topProxy, flags);
            
            node = node->GetNext();
        }
    }
}

void wbProxy::GenerateIdFromMember(const wxString& memberVariable1)
{
    wxString memberVariable(memberVariable1);
    if (memberVariable.IsEmpty())
        memberVariable = GetPropertyString(wxT("Member variable name"));

    wxString idName = GetPropertyString(wxT("Id name"));
    int id = GetStandardIdentifierForName(idName);
    if ((id == -1) || (idName == wxT("wxID_ANY")))
    {
        wbProxy* topProxy = FindTopLevelProxy();
        if (!topProxy)
            return;

        wxString prefix, suffix;

        // Prepend the prefix for this dialog
        if (topProxy && topProxy->GetDocument() && topProxy->GetDocument()->GetUsingIdPrefix())
        {
            if (!topProxy->GetDocument()->GetIdPrefix().IsEmpty())
            {
                if (prefix.Left(3) == wxT("ID_"))
                    prefix = prefix.Mid(3);
                
                wxString p = topProxy->GetDocument()->GetIdPrefix();
                prefix = p + prefix;
            }
        }
        
        // Apppend the prefix for this dialog
        if (topProxy && topProxy->GetDocument() && topProxy->GetDocument()->GetUsingIdSuffix())
            suffix = topProxy->GetDocument()->GetIdSuffix();
        
        if (memberVariable.Left(2) == wxT("m_"))
            memberVariable = memberVariable.Mid(2);

        // Must make some change or the ID will clash with the member variable name
        if (prefix.IsEmpty() && suffix.IsEmpty())
            prefix = wxT("ID_");
        
        if (!memberVariable.IsEmpty())
        {
            memberVariable = memberVariable.Mid(0, 1).Upper() + memberVariable.Mid(1);
            memberVariable = prefix + memberVariable + suffix;
            
            if (memberVariable != idName)
            {
                SetPropertyString(wxT("Id name"), memberVariable, false);

                ChangeIdName(idName, memberVariable);
#if 0                
                wbDialogView* view = NULL;
                if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetViewableDocument())
                    view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument()->GetView(), wbDialogView);
                if (view)
                {                    
                    // Change all the function names that haven't
                    // been customized by the user, and as a side-effect,
                    // add a list of changes to be made to the source code.
                    if (view->GetEventEditor()->GetDocument() == GetPertinentProxy()->GetDocument())
                        view->GetEventEditor()->ChangeIdName(idName, memberVariable);
                }
#endif

                UpdateTreeItem();
            }
        }
    }
}

/// Change the id name and fix event names, adding code changes if necessary
void wbProxy::ChangeIdName(const wxString& oldIdName, const wxString& newIdName, bool doSourceRenaming)
{
    if (!GetPertinentProxy()->GetDocument())
        return;

    int changeCount = 0;

    wxArrayString& eventHandlers = GetPertinentProxy()->GetDocument()->GetEventHandlers();
    wbEventHandlerInfos* infos = wbEventHandlerInfos::FindOrCreateInfos(this /* GetPertinentProxy() ?? */);

    size_t i;
    for (i = 0; i < eventHandlers.GetCount(); i++)
    {
        wxString eventHandlerSpec = eventHandlers[i];
        wxString eventName, handlerFunctionName, action, actionArg, className;
        wbParseEventHandler(eventHandlerSpec, eventName, handlerFunctionName, action, actionArg, className);

        wbEventHandlerInfo* info = infos->FindInfo(eventName);
        if (info)
        {
            // Instantiate the template
            wxString oldFunctionName = info->GetFunctionNameTemplate();
            wxString newFunctionName = info->GetFunctionNameTemplate();
            wxString oldIdNameTransformed = wbMakeIdentifierName(oldIdName);
            wxString newIdNameTransformed = wbMakeIdentifierName(newIdName);
            oldFunctionName.Replace(wxT("%IDNAME%"), oldIdNameTransformed);
            newFunctionName.Replace(wxT("%IDNAME%"), newIdNameTransformed);

            // The existing function name is the same as
            // the one that was originally generated -- so this
            // means no user customisation, and we can change the
            // function to match the new Id name.
            if (oldFunctionName == handlerFunctionName)
            {
                eventHandlers[i] = eventName + wxT("|") + newFunctionName;
                eventHandlers[i] += wxT("|") + action;
                eventHandlers[i] += wxT("|") + actionArg;
                eventHandlers[i] += wxT("|") + className;

                if (doSourceRenaming)
                    AddNameChange(className, oldFunctionName, newFunctionName);

                changeCount ++;
            }
        }
    }

    // Update the variable view if appropriate
    if (changeCount > 0 && GetPertinentProxy()->GetDocument()->GetViewableDocument())
    {
        wbDialogView* view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument()->GetView(), wbDialogView);
        if (view)
        {
            if (view->GetEventEditor()->GetDocument() == GetPertinentProxy()->GetDocument())                
                view->GetEventEditor()->UpdateView();
        }
    }
}

/// Fix any pending code changes for name change
void wbProxy::AddNameChange(const wxString& className, const wxString& oldName, const wxString& newName)
{
    wbProxy* topLevel = NULL;
    if (IsIndependent())
        topLevel = this;
    else
        topLevel = FindPanelAncestorProxy(TRUE);

    if (!topLevel)
        topLevel = this;

    wbDialogDocument* doc = FindTopLevelProxy(false)->GetDocument();

    wxString className2 = className;
    wbProxy* proxyForThisClass;

    if (className2.IsEmpty())
    {
        className2 = topLevel->GetPropertyString(wxT("Class"));
        proxyForThisClass = topLevel;
    }
    else
    {
        proxyForThisClass = doc->GetProxy()->FindWindowByClassName(className2);
    }

    // First see if we already have a name change for this
    // function
    wxObjectList::compatibility_iterator node = doc->GetCodeChanges().GetFirst();
    while (node)
    {
        wbCodeChange* change = (wbCodeChange*) node->GetData();

        // The old way of saying this is a wbCodeChangeName type of change
        if (change->GetProperty().GetName() == wxT("FunctionName"))
        {
            wxString oldFunctionName = change->GetOldValue().GetString();
            wxString newFunctionName = change->GetProperty().GetValue();
            wxString oldClassName = change->GetExtraInfo();

            if (oldFunctionName == oldName && oldClassName == className2)
            {
                change->GetProperty().GetVariant() = newName;
                return;
            }

        }
        node = node->GetNext();
    }

    // Does the passed proxy have to be the one containing the class/function?

    wbCodeChange* newChange = new wbCodeChange(proxyForThisClass,
        wbProperty(wxT(""), wxVariant(newName, wxT("FunctionName"))),
        wxVariant(oldName, wxT("FunctionName")), className2);
    doc->AddCodeChange(newChange);
}

/// Add an identifier name change, fixing any pending code changes for id name change
void wbProxy::AddIdNameChange(const wxString& className, const wxString& oldIdName, const wxString& newIdName)
{
    wbProxy* topLevel = NULL;
    if (IsIndependent())
        topLevel = this;
    else
        topLevel = FindPanelAncestorProxy(TRUE);

    if (!topLevel)
        topLevel = this;

    wbDialogDocument* doc = FindTopLevelProxy(false)->GetDocument();

    wxString className2 = className;
    wbProxy* proxyForThisClass;

    if (className2.IsEmpty())
    {
        className2 = topLevel->GetPropertyString(wxT("Class"));
        proxyForThisClass = topLevel;
    }
    else
    {
        proxyForThisClass = doc->GetProxy()->FindWindowByClassName(className2);
    }

    // First see if we already have a name change for this
    // function
    wxObjectList::compatibility_iterator node = doc->GetCodeChanges().GetFirst();
    while (node)
    {
        wbCodeChange* change = (wbCodeChange*) node->GetData();

        // The old way of saying this is a wbCodeChangeName type of change
        if (change->GetProperty().GetName() == wxT("IdName"))
        {
            wxString oldIdName2 = change->GetOldValue().GetString();
            wxString newIdName2 = change->GetProperty().GetValue();
            wxString oldClassName = change->GetExtraInfo();

            if (oldIdName2 == oldIdName && oldClassName == className2)
            {
                change->GetProperty().GetVariant() = newIdName;
                return;
            }

        }
        node = node->GetNext();
    }

    // Does the passed proxy have to be the one containing the class/function?

    wbCodeChange* newChange = new wbCodeChange(proxyForThisClass,
        wbProperty(wxT(""), wxVariant(newIdName, wxT("IdName"))),
        wxVariant(oldIdName, wxT("IdName")), className2);
    doc->AddCodeChange(newChange);
}


/// Generate a new class name for the new proxy
void wbProxy::AllocateNewClassName(const wxString& prefix)
{
    wbProxy* topProxy = FindTopLevelProxy();
    
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wxASSERT( dialogModule != NULL );
    pmProject* project = topProxy->GetDocument()->GetProject();
    wxASSERT( project != NULL );
    
    GetProperties().SetProperty(wxT("Class"), wxString(wxT("")));
    wxString name = prefix;
    int i = 0;

    if (dialogModule && project)
    {
        while (dialogModule->FindWindowByClassName(project, name))
        {
            i ++;
            name.Printf(wxT("%s%d"), (const wxChar*) prefix, i);
        }
    }
    else
    {
        while (topProxy->FindWindowByClassName(name))
        {
            i ++;
            name.Printf(wxT("%s%d"), (const wxChar*) prefix, i);
        }
    }
    GetProperties().SetProperty(wxT("Class"), name);
}

/// Generate a capitalised identifier from the given name
wxString wbProxy::MakeIdentifier(const wxString& name)
{
    wxString str = name.Upper();
    return wxT("SYMBOL_") + str;
}

/// Generate C++ to allow Unicode strings in source code. Returns false if no
/// processing was done.
bool wbProxy::ConvertToSourceFriendlyUnicode(wxString& value)
{
    if (!sm_makeUnicodeStrings)
        return false;

    bool hasUnicodeChars = false;
    size_t i;
    for (i = 0; i < value.Length(); i++)
    {
        if (((int) value[i]) > 128)
        {
            hasUnicodeChars = true;
            break;
        }
    }
    if (!hasUnicodeChars)
        return false;

    /// Make into a string concatenation
    bool starting = true;

    wxString v;

    wxString currentFragment;

    wxChar hexBuf1[3];
    wxChar hexBuf2[3];

    for (i = 0; i < value.Length(); i++)
    {
        wxChar ch = value[i];
        if (((int) ch) > 128)
        {
            if (starting)
            {
                if (currentFragment.IsEmpty())
                    v = wxT("wxString()");
                else
                {
                    v = wxT("wxString(wxT(\"") + currentFragment + wxT("\"))");
                    currentFragment = wxEmptyString;
                }

                starting = false;
            }
            else if (!currentFragment.IsEmpty())
            {
                v << wxT(" + wxT(\"") + currentFragment + wxT("\")");
                currentFragment = wxEmptyString;
            }

            int byte1 = ch & 0xFF;
            int byte2 = (ch >> 8) & 0xFF;

            wxDecToHex(byte1, hexBuf1);
            hexBuf1[2] = 0;

            wxDecToHex(byte2, hexBuf2);
            hexBuf2[2] = 0;

            v << wxT(" + (wxChar) 0x") << hexBuf2 << hexBuf1;
        }
        else
            currentFragment += ch;
    }

    // Finish off
    
    if (starting)
    {
        if (currentFragment.IsEmpty())
            v = wxT("wxString()");
        else
        {
            v = wxT("wxString(wxT(\"") + currentFragment + wxT("\"))");
        }
    }
    else if (!currentFragment.IsEmpty())
    {
        v << wxT(" + wxT(\"") + currentFragment + wxT("\")");
    }

    value = v;
    

    return true;
}

/// Generate an appropriately quoted string
wxString wbProxy::GenerateQuotedString(const wxString& value, bool WXUNUSED(multiline), bool forceNoTranslate)
{
    wxString value1(value);
    // Why would we ever want to generate strings that look like "\t" when shown
    // on the screen? Even menu items should have a real \t.
    if (1) // (multiline)
    {
#if 0
        value1.Replace(wxT("\n"), wxT("\\n"));
        value1.Replace(wxT("\t"), wxT("\\t"));
        value1.Replace(wxT("\\"), wxT("\\\\"));
#endif
        {
            value1 = wxEmptyString;
            size_t i;
            size_t len = value.Length();
            for (i = 0; i < len; i++)
            {
                wxChar ch = value[i];
                wxChar nextCh = (i < len-1) ? (wxChar) value[i+1] : (wxChar) 0;
                if (ch == wxT('\\') && nextCh != wxT('t') && nextCh != wxT('n'))
                {
                    value1 += wxT("\\\\");
                }
                else if (ch == wxT('\n'))
                {
                    value1 += wxT("\\n");
                }
                // Mac uses \r
                else if (ch == wxT('\r'))
                {
                    value1 += wxT("\\n");
                }
                else if (ch == wxT('\t'))
                {
                    value1 += wxT("\\t");
                }
                else
                {
                    value1 += ch;
                }
            }
        }
    }
    else
    {
        value1.Replace(wxT("\n"), wxT("\\\\n"));
        // Mac can produce \r
        value1.Replace(wxT("\r"), wxT("\\\\n"));
        value1.Replace(wxT("\t"), wxT("\\\\t"));
    }

    wxString str;
    if (/* sm_extractStrings && */ /* !sm_useXRC && */ !value1.IsEmpty())
    {
        // Use the literal straight -- usually a symbol,
        // unless it's empty.
        // We need to separate symbol and value.
        wxString symbolName;
        
        int pos = value1.Find(wxT("="));
        bool hasEquals = (pos != -1) && pos < (int) value1.Length() && value1.Length() > 1;

        // % escapes an equals character (the first one)
        if (hasEquals && pos > 0 && value1.GetChar(pos-1) == wxT('%'))
        {
            value1 = value1.Mid(0,pos-1) + value1.Mid(pos);
            hasEquals = false;
        }
        else if (hasEquals)
        {
            // First check that all characters are alphanumeric
            // before assuming that this is an identifier
            size_t i;
            for (i = 0; i < (size_t) pos; i++)
            {
                wxChar ch = value1[i];
                if (!wxIsalpha(ch) && !wxIsdigit(ch) && ch != wxT('_'))
                {
                    pos = -1;
                    hasEquals = false;
                    break;
                }
            }
            if (pos != -1)
            {
                symbolName = value1.BeforeFirst(wxT('='));
                value1 = value1.AfterFirst(wxT('='));
            }
        }
        
        if (hasEquals || sm_extractStrings)
        {
            // If have quoted the value, get rid of the strings.
            if (!value1.IsEmpty() && value1.GetChar(0) == wxT('"'))
            {
                value1 = value1.Mid(1);
                if (!value1.IsEmpty() && value1.Last() == wxT('"'))
                    value1 = value1.Mid(0, value1.Length() - 1);
            }

            // Just write the string literal if no symbol
            // TODO: generate symbol name.
            if (symbolName.IsEmpty())
            {
                wxString v;
                if (!value1.IsEmpty() && value1.GetChar(0) == wxT('_'))
                {
                    v = value1;
                    
                    // The user is providing a macro.
                    str << v;
                }
                else
                {
                    // Escape any quotation marks within the value
                    value1.Replace(wxT("\""), wxT("\\\""));
                    
                    if (wbProxy::ConvertToSourceFriendlyUnicode(value1))
                    {
                        v = value1;
                        if (sm_translateStrings && !forceNoTranslate)
                            v = wxT("wxGetTranslation(") + v + wxT(")");
                    }
                    else
                    {
                        // Don't translate an empty string since gettext will complain
                        if (sm_translateStrings && !forceNoTranslate && !value1.IsEmpty())
                            v << wxT("_(\"") << value1 << wxT("\")");
                        else if (value1.IsEmpty())
                            v << wxT("wxEmptyString");
                        else
                            v << wxT("wxT(\"") << value1 << wxT("\")");
                    }
                    str << v;
                }
                
                // For the purposes of poEdit, generate a symbol name and output to the symbol dictionary
                if (sm_extractStrings && sm_extractedStringValues.Index(v) == wxNOT_FOUND) // look for duplicate value, not symbol
                {
                    wxString prefix;
                    wbProxy* p = FindSeparateFilesAncestorProxy(); // FindTopLevelProxy();
                    if (p)
                        prefix = p->GetPropertyString(wxT("Id name"));
                    
                    symbolName.Printf(wxT("%s_SYMBOL_%d"), (const wxChar*) prefix, sm_extractedStringSymbolCount);
                    sm_extractedStringSymbolCount ++;
                    
                    sm_extractedStringNames.Add(symbolName);
                    sm_extractedStringValues.Add(v);
                }
            }
            else
            {
                // Strip out any strange characters, in case
                // the user accidentally wrote a string literal.
                symbolName.Replace(wxT(" "), wxT("_"));
                symbolName.Replace(wxT(","), wxT(""));
                symbolName.Replace(wxT(":"), wxT(""));
                symbolName.Replace(wxT(";"), wxT(""));
                symbolName.Replace(wxT("'"), wxT(""));
                symbolName.Replace(wxT("."), wxT(""));
                symbolName.Replace(wxT("&"), wxT(""));
                
                // Add to symbol table
                if (sm_extractedStringNames.Index(symbolName) == wxNOT_FOUND)
                {
                    sm_extractedStringNames.Add(symbolName);
                    sm_extractedStringValues.Add(value1);
                }
                
                str << symbolName ;
            }
        }
        else
        {
            value1.Replace(wxT("\""), wxT("\\\""));
            if (wbProxy::ConvertToSourceFriendlyUnicode(value1))
            {
                wxString v = value1;
                if (sm_translateStrings && !forceNoTranslate)
                    v = wxT("wxGetTranslation(") + v + wxT(")");
                str << v;
            }
            else
            {
                // Don't translate an empty string since gettext will complain
                if (sm_translateStrings && !value.IsEmpty() && !forceNoTranslate)
                    str << wxT("_(\"") << value1 << wxT("\")");
                else if (value1.IsEmpty())
                    str << wxT("wxEmptyString");
                else
                    str << wxT("wxT(\"") << value1 << wxT("\")");
            }
        }
    }
    else
    {
        value1.Replace(wxT("\""), wxT("\\\""));
        if (wbProxy::ConvertToSourceFriendlyUnicode(value1))
        {
            wxString v = value1;
            if (sm_translateStrings && !forceNoTranslate)
                v = wxT("wxGetTranslation(") + v + wxT(")");
            str << v;
        }
        else
        {
            // Don't translate an empty string since gettext will complain
            if (sm_translateStrings && !value.IsEmpty() && !forceNoTranslate)
                str << wxT("_(\"") << value1 << wxT("\")");
            else if (value1.IsEmpty())
                str << wxT("wxEmptyString");
            else
                str << wxT("wxT(\"") << value1 << wxT("\")");
        }
    }
    return str;
}

/// Extract the actual label from a combined symbol/value pair.
wxString wbProxy::ExtractLabel(const wxString& value)
{
    // Have to get the settings each time for ExtractLabel
    // since it can be used outside of the generation code.
    bool extractStrings = false;
    bool useXRC = false;
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        extractStrings = clientData->m_extractStrings;
        useXRC = GetUseXRC();
    }

    wxString str;
    if (/* extractStrings && !useXRC && */ !value.IsEmpty())
    {
        wxString symbolName;
        wxString value1(value);
        // We need to separate symbol and value.
        int pos = value1.Find(wxT("="));
        bool hasEquals = (pos != -1) && pos < (int) value1.Length() && value1.Length() > 1;

        // % escapes an equals character (the first one)
        if (hasEquals && pos > 0 && value1.GetChar(pos-1) == wxT('%'))
        {
            value1 = value1.Mid(0,pos-1) + value1.Mid(pos);
            hasEquals = false;
        }
        else if (hasEquals)
        {
            // First check that all characters are alphanumeric
            // before assuming that this is an identifier
            size_t i;
            for (i = 0; i < (size_t) pos; i++)
            {
                wxChar ch = value1[i];
                if (!wxIsalpha(ch) && !wxIsdigit(ch) && ch != wxT('_'))
                {
                    pos = -1;
                    hasEquals = false;
                    break;
                }
            }
            if (pos != -1)
            {
                symbolName = value1.BeforeFirst(wxT('='));
                value1 = value1.AfterFirst(wxT('='));
            }
        }

        if (hasEquals)
        {
            // If have quoted the value, this means
            // we wish to use it as a value
            if (value1.GetChar(0) == wxT('"'))
            {
                value1 = value1.AfterFirst(wxT('"'));
                if (!value1.IsEmpty() && value1.Last() == wxT('"'))
                    value1 = value1.Mid(0, (value1.Length() - 1));
                return value1;
            }
            // TODO: maybe always allow overriding of global
            // translation setting, whether extracting strings or not.
            else if (value1.GetChar(0) == wxT('_'))
            {
                // The user is providing a macro.
                // Try to extract the string.
                if (value1.Find(wxT("\"")) != wxNOT_FOUND)
                    value1 = value1.AfterFirst(wxT('"'));
                if (value1.Find(wxT("\"")) != wxNOT_FOUND)
                    value1 = value1.BeforeLast(wxT('"'));
                return value1;
            }
            else
            {
                // If we had NO symbol name, and the value
                // wasn't quoted, assume it is simply the value.
                return value1;
            }
        }
        else
            return value1;
    }
    return value;
}

/// Generates code suitable for insertion into a constructor or other function.
/// variableInitialisation is filled with variable declarations if the value
/// is particularly complicated, such as a wxStringArray.

wxString wbProxy::GeneratePropertyValue(wbProperty* prop, const wxString& editorType, const wxString& propType, wxString& variableInitialisation, bool dontTranslateString)
{
    wxString value = prop->GetValue();
    wxString code = value;
    
    if (editorType == wxT("image") && propType != wxT("wxString"))
    {
        code = GenerateBitmapAssignment(value, this, true);
    }
    else if (editorType == wxT("image"))
    {
        code = GenerateQuotedString(value, false, true /* don't translate */);
    }
    else if (editorType == wxT("date") || propType == wxT("wxDateTime"))
    {
        wxDateTime dateTime;
        wxString dateTimeCode;
        if (value.IsEmpty() || !dateTime.ParseDate(value))
        {
            dateTimeCode = wxT("wxDateTime()");
        }
        else
        {
            int year = dateTime.GetYear();
            int month = (int) dateTime.GetMonth();
            int day = dateTime.GetDay();
            dateTimeCode << wxT("wxDateTime(") << day << wxT(", (wxDateTime::Month) ") << month << wxT(", ") << year << wxT(")");
        }
        code = dateTimeCode;
    }
    else if (editorType == wxT("colour") || propType == wxT("wxColour"))
    {
        wxColour color ;
        if ( value.Length() == 6)
        {
            unsigned long tmp ;
            if ( wxSscanf(value.c_str(), wxT("%lX"), &tmp) == 1 )
            {
                color = wxColour((unsigned char) ((tmp & 0xFF0000) >> 16) ,
                    (unsigned char) ((tmp & 0x00FF00) >> 8),
                    (unsigned char) ((tmp & 0x0000FF)));
            }
            code = wxString::Format(wxT("wxColour(%d,%d,%d)"), (int) color.Red(), (int) color.Green(), (int) color.Blue());
        }
        else
            code = wxT("wxColour()");             
    }
    else if (editorType == wxT("font") || propType == wxT("wxFont"))
    {
        if (value.IsEmpty())
            code = wxT("wxFont()");
        else
            code = wbFontSpecToCode(value);
    }
    else if (editorType == wxT("stringlist") || propType == wxT("wxArrayString"))
    {
        // Try to make unique variable name
        wxString variableName = GetIdentifierOrMember();
        if (variableName.AfterFirst(wxT('_')).Length() > 1)
            variableName = variableName.AfterFirst(wxT('_'));
        variableName += prop->GetName();
        variableName.Replace(wxT(" "), wxT(""));

        if (propType == wxT("wxArrayString") || propType.IsEmpty())
        {
            // The initialisation code will contain the construction of the wxArrayString,
            // and so the value will just be the variable name.
            variableInitialisation << GenerateStringArray(variableName, value);
        }
        else
        {
            // Custom array - don't assume they are strings
            wxArrayString itemsArray;
            SplitStrings(value, itemsArray);

            wxString str;
            str << wxT("\t") << propType << wxT(" ") << variableName << wxT(";\n");
            
            size_t i;
            for (i = 0; i < itemsArray.GetCount(); i++)
            {
                str << wxT("\t") << variableName << wxT(".Add(");
                str << itemsArray[i];
                str << wxT(");\n");
            }
            variableInitialisation << str;
        }
        code = variableName;
    }
    else if ((editorType == wxT("double") || propType == wxT("double")) ||
             (editorType == wxT("float") || propType == wxT("float")) ||
             (editorType == wxT("int") || propType == wxT("int")) ||
             (editorType == wxT("long") || propType == wxT("long")) ||
             (editorType == wxT("bool") || propType == wxT("bool")))

    {
        code = value;
    }
    // else if (prop->GetVariant().GetType() == wxT("string"))
    else if (propType == wxT("wxString") || propType.IsEmpty() || propType == wxT("string"))
        code = GenerateQuotedString(value, false, dontTranslateString);
    else
        code = value;

    return code;
}

/// Make an identifier compatible with XRC ids
/// by enclosing in XRCID _if_ is not a standard id.
wxString wbProxy::MakeXRCId(const wxString& idName)
{
    if (GetStandardIdentifierForName(idName) != -1)
        return idName;
    else
    {
        wxString str = wxT("XRCID(\"") + idName + wxT("\")");
        return str;
    }
}

// Some strings only dealt with by header generation
// have to be added to the symbol table within GenerateCPPDialog,
// before the symbol file is generated.
void wbProxy::AddHeaderStringsToSymbolTable(wbProxy* proxy)
{
    if (proxy->IsKindOf(CLASSINFO(wbDialogProxy)))
    {
        wxString title = proxy->GetPropertyString(wxT("Title"));
        // A side-effect of this function is to add a symbol
        // to the table.
        wxString dummy = GenerateQuotedString(title);
        dummy = wxEmptyString ; // Avoid compiler warnings
    }

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        AddHeaderStringsToSymbolTable(childProxy);

        node = node->GetNext();
    }
}

/// Generate all event table entries
void wbProxy::GenerateEventTableEntries(wxString& str, int level, wbProxy* targetProxy, bool force)
{
    // This test means that the search stops at the next independent element.
    // When give the user a choice of class, we need to search the whole hierarchy,
    // passing the default class to use if no class was specified (i.e., check the
    // nearest independent class against the class being generated currently).
    // I think we can have if (!targetProxy) targetProxy = this here.
#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
    if (!targetProxy)
        targetProxy = this;
#else
    if (level > 0 && IsIndependent())
        return;
#endif

    wxString str2 = GenerateEventTableEntry(targetProxy, force);
    if (!str2.IsEmpty())
    {
        wxString str3 = GeneratePlatformConditionStart();
        if (str3.IsEmpty() && (str.Find(str2) != wxNOT_FOUND))
        {
            // Do nothing if we're not in a conditional element,
            // but there's already an identical element.
        }
        else
        {
            str << str3;
            str << str2 ;
            wxString conditionEnd = GeneratePlatformConditionEnd();
            if (!conditionEnd.IsEmpty())
            {
                str << conditionEnd;
                str << wxT("\n");
            }
        }
    }

    // Hm, better check this really works with wbUSE_EVENT_EDITOR_CLASS_CHOICE
    if (!(level > 0 && IsIndependent()))
    {
        // See if there are other sources for events handlers
        wxString otherSources = GetPropertyString(wxT("Event sources"));
        wxStringTokenizer tkz(otherSources, wxT(" ,;|"));
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        while (tkz.HasMoreTokens())
        {
            wxString token = tkz.GetNextToken();
            wbProxy* eventSource = dialogModule->FindWindowByIdName(GetPertinentProxy()->GetDocument()->GetProject(), token);
            if (eventSource)
            {
                // Force all of eventSource's events to be generated for this item, since the events
                // may not have a specific class associated with them, and otherwise they
                // would be ignored.
                eventSource->GenerateEventTableEntries(str, 0, this, true);
            }
        }
    }

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        childProxy->GenerateEventTableEntries(str, level + 1, targetProxy, force);

        node = node->GetNext();
    }
}

/// Generate all event handlers
void wbProxy::GenerateEventHandlers(wxString& str, int codeStyle, bool onlyIfDoesNotExist, wbSourceFile* sourceFile, int level, wbProxy* targetProxy, bool force)
{
#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
    if (!targetProxy)
        targetProxy = this;
#else
    if (level > 0 && IsIndependent())
        return;
#endif

    // Generate event handler
    wxString str2 = GenerateEventHandler(codeStyle, false, onlyIfDoesNotExist, sourceFile, targetProxy, force);
    if (!str2.IsEmpty())
        str << str2 ;

    // Hm, better check this really works with wbUSE_EVENT_EDITOR_CLASS_CHOICE
    if (!(level > 0 && IsIndependent()))
    {
        // See if there are other sources for events handlers
        wxString otherSources = GetPropertyString(wxT("Event sources"));
        wxStringTokenizer tkz(otherSources, wxT(" ,;|"));
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        while (tkz.HasMoreTokens())
        {
            wxString token = tkz.GetNextToken();
            wbProxy* eventSource = dialogModule->FindWindowByIdName(GetPertinentProxy()->GetDocument()->GetProject(), token);
            if (eventSource)
            {
                eventSource->GenerateEventHandlers(str, codeStyle, onlyIfDoesNotExist, sourceFile, 0, this, true);
            }
        }
    }

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        childProxy->GenerateEventHandlers(str, codeStyle, onlyIfDoesNotExist, sourceFile,
            level + 1, targetProxy, force);

        node = node->GetNext();
    }
}

/// Generate all event handlers
void wbProxy::GenerateEventHandlerDeclarations(wxString& str, int level, wbProxy* targetProxy, bool force)
{
    // TODO: eventually this will need to look deeper in case there are
    // event handlers that are relevant to it, that the user has marked
    // for a higher-up class.

#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
    if (!targetProxy)
        targetProxy = this;
#else
    if (level > 0 && IsIndependent())
        return;
#endif

    // Generate event handler declarations
    wxString str2 = GenerateEventHandlerDeclaration(false, targetProxy, force);
    if (!str2.IsEmpty())
    {
        str << GeneratePlatformConditionStart();
        str << str2 ;
        str << GeneratePlatformConditionEnd();
    }

    // See if there are other sources for events handlers
    if (!(level > 0 && IsIndependent()))
    {
        wxString otherSources = GetPropertyString(wxT("Event sources"));
        wxStringTokenizer tkz(otherSources, wxT(" ,;|"));
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        while (tkz.HasMoreTokens())
        {
            wxString token = tkz.GetNextToken();
            wbProxy* eventSource = dialogModule->FindWindowByIdName(GetPertinentProxy()->GetDocument()->GetProject(), token);
            if (eventSource)
            {
                eventSource->GenerateEventHandlerDeclarations(str, 0, targetProxy, true);
            }
        }
    }
    
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        childProxy->GenerateEventHandlerDeclarations(str, level + 1, targetProxy, force);

        node = node->GetNext();
    }
}

/// Generate any Connect calls
void wbProxy::GenerateConnectCalls(wxString& str, int level, int codeStyle, wbProxy* targetProxy, bool force)
{
#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
    if (!targetProxy)
        targetProxy = this;
#else
    if (level > 0 && IsIndependent())
        return;
#endif

    // Generate event handler declarations
    wxString str2 = GenerateConnectCallsForElement(codeStyle, targetProxy, force);
    if (!str2.IsEmpty())
    {
        str << GeneratePlatformConditionStart();
        str << str2 ;
        str << GeneratePlatformConditionEnd();
    }

#if 0
    // See if there are other sources for events handlers
    wxString otherSources = GetPropertyString(wxT("Event sources"));
    wxStringTokenizer tkz(otherSources, wxT(" ,;|"));
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    while (tkz.HasMoreTokens())
    {
        wxString token = tkz.GetNextToken();
        wbProxy* eventSource = dialogModule->FindWindowByIdName(GetPertinentProxy()->GetDocument()->GetProject(), token);
        if (eventSource)
        {
            eventSource->GenerateConnectCalls(str, 0, codeStyle);
        }
    }
#endif
    
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        childProxy->GenerateConnectCalls(str, level + 1, codeStyle, targetProxy, force);

        node = node->GetNext();
    }
}

/// Generate any Disconnect calls
void wbProxy::GenerateDisconnectCalls(wxString& WXUNUSED(str), int WXUNUSED(level), int WXUNUSED(codeStyle), wbProxy* WXUNUSED(targetProxy))
{
}

/// Does the proxy contain this event?
bool wbProxy::HasEvent(int eventId, wxString& functionName, wxString& actionName, wxString& actionParameter, wxString& className)
{
    wbEventHandlerInfos* infos = wbEventHandlerInfos::FindOrCreateInfos(this);
    if (!infos)
        return false;

    wbEventHandlerInfo* info = infos->FindInfo(eventId);
    if (!info)
        return false;

    wxString eventName = info->GetEventName();
    if (eventName.IsEmpty())
        return false;

    return HasEvent(eventName, functionName, actionName, actionParameter, className);
}

/// Does the proxy contain this event?
bool wbProxy::HasEvent(const wxString& eventName, wxString& functionName, wxString& actionName, wxString& actionParameter, wxString& className)
{
    actionName = wbACTION_STR_NONE;
    actionParameter = wxEmptyString;

    if (!GetDocument())
        return FALSE;

    wxArrayString& eventHandlers = GetPertinentProxy()->GetDocument()->GetEventHandlers();
    size_t i;
    for (i = 0; i < eventHandlers.GetCount(); i++)
    {
        wxString eventHandlerSpec = eventHandlers[i];
        wxString eventName2, handlerFunctionName, action, actionArg, className2;
        wbParseEventHandler(eventHandlerSpec, eventName2, handlerFunctionName, action, actionArg, className2);
        if (eventName == eventName2)
        {
            functionName = handlerFunctionName;
            actionName = action;
            actionParameter = actionArg;
            className = className2;
            return TRUE;
        }
    }
    return FALSE;
}


// Find controls in window and assign to any member variables
void wbProxy::GenerateMemberVariableAssignmentsForXRC(wxString& str, int level)
{
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty() && level > 0 && IsKindOf(CLASSINFO(wbWindowProxy)))
    {
        wxString idName = GetPropertyString(wxT("Id name"));
        wxString className = GetPropertyString(wxT("Class"));
        if (!idName.IsEmpty())
        {
            str << GeneratePlatformConditionStart();
            str << wxT("\t") << memberVariableName << wxT(" = XRCCTRL(*this, \"") << idName << wxT("\", ") << className << wxT(");\n");
#if 0
            str << wxT("\tif (FindWindow(") << MakeXRCId(idName) << wxT("))\n");
            str << wxT("\t\t") << memberVariableName << wxT(" = ") ;
            str << wxT("wxDynamicCast(FindWindow(") << MakeXRCId(idName) << wxT("), ") << className << wxT(");\n");
#endif
            str << GeneratePlatformConditionEnd();
        }
    }

    if (level > 0 && IsIndependent())
        return;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        childProxy->GenerateMemberVariableAssignmentsForXRC(str, level + 1);

        node = node->GetNext();
    }
}


#if wbUSE_VARIABLE_EDITOR
/// Generate all custom member variable declarations
void wbProxy::GenerateCustomMemberVariablesDeclarations(wxString& str)
{
    if (!GetPertinentProxy()->GetDocument())
        return;
    size_t i;
    wxArrayString accessNames[4], accessTypes[4], comments[4];

    for (i = 0; i < GetPertinentProxy()->GetDocument()->GetMemberVariables().GetCount(); i++)
    {
        wxString var = GetPertinentProxy()->GetDocument()->GetMemberVariables()[i];
        wxString varName, varDefaultValue, varType, varRootName, comment;
        int accessType = 0;
        bool useDataClass = false;
        wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
        if (!useDataClass)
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
#if wbUSE_DATA_EXCHANGE
    if (IsIndependent())
    {
        wxString className = GetPropertyString(wbDATA_EXCHANGE_CLASS_NAME);
        wxString managerClass = GetPropertyString(wbDATA_EXCHANGE_MANAGER_WINDOW);
        wxString thisWindowClass = GetPropertyString(wxT("Class"));
        if (!className.IsEmpty() && (managerClass == wxT("<This>") || managerClass == thisWindowClass || managerClass.IsEmpty()))
        {
            str << InstantiateFunctionDeclTemplate(wxT("The data edited by this window"));
            str << wxT("\t") << className << wxT(" m_data;\n");
        }
    }
#endif
}

/// Generate all custom member variable initialisations
void wbProxy::GenerateCustomMemberVariablesInitialisations(wxString& str)
{
    if (!GetPertinentProxy()->GetDocument())
        return;
    size_t i;
    for (i = 0; i < GetPertinentProxy()->GetDocument()->GetMemberVariables().GetCount(); i++)
    {
        wxString var = GetPertinentProxy()->GetDocument()->GetMemberVariables()[i];
        wxString varName, varDefaultValue, varType, varRootName, comment;
        int accessType = 0;
        bool useDataClass = false;
        wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
        if (!useDataClass && !varDefaultValue.IsEmpty())
            str << wxT("\t") << varName << wxT(" = ") << varDefaultValue << wxT(";\n");
    }
}

/// Generate all custom member variable accessors
void wbProxy::GenerateCustomMemberVariablesAccessors(wxString& str)
{
    if (!GetPertinentProxy()->GetDocument())
        return;
    size_t i;
    for (i = 0; i < GetPertinentProxy()->GetDocument()->GetMemberVariables().GetCount(); i++)
    {
        wxString var = GetPertinentProxy()->GetDocument()->GetMemberVariables()[i];
        wxString varName, varDefaultValue, varType, varRootName, comment;
        int accessType = 0;
        bool useDataClass = false;
        wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
        if (!useDataClass && !varRootName.IsEmpty())
        {
            str << wxT("\t") << varType << wxT(" Get") << varRootName << wxT("() const { return ") << varName << wxT(" ; }\n");
            str << wxT("\tvoid Set") << varRootName << wxT("(") << varType << wxT(" value) { ") << varName << wxT(" = value ; }\n\n");
        }
    }

#if wbUSE_DATA_EXCHANGE
    if (IsIndependent())
    {
        wxString className = GetPropertyString(wbDATA_EXCHANGE_CLASS_NAME);
        wxString managerClass = GetPropertyString(wbDATA_EXCHANGE_MANAGER_WINDOW);
        wxString thisWindowClass = GetPropertyString(wxT("Class"));
        if (!className.IsEmpty() && (managerClass == wxT("<This>") || managerClass == thisWindowClass || managerClass.IsEmpty()))
        {
            str << InstantiateFunctionDeclTemplate(wxT("Data access"));
            str << wxT("\t") << className << wxT("& GetData() { return m_data; }\n");
            str << wxT("\tconst ") << className << wxT("& GetData() const { return m_data; }\n");
            str << wxT("\tvoid SetData(const ") << className << wxT("& data) { m_data = data; }\n\n");
        }

        if (!className.IsEmpty())
        {
            // Generate a function for getting the window manager class
            if (!managerClass.IsEmpty() && managerClass != wxT("<None>"))
            {
                str << InstantiateFunctionDeclTemplate(wxT("Data manager window access"));
                if (managerClass == wxT("<This>") || managerClass == thisWindowClass)
                    str << wxT("\t") << thisWindowClass << wxT("* GetDataWindow() { return this; }\n\n");
                else
                    str << wxT("\t") << managerClass << wxT("* GetDataWindow() { wxWindow* w = this; while (w && !w->IsKindOf(CLASSINFO(") << managerClass << wxT("))) { w = w->GetParent(); }; return (") << managerClass << wxT("*) w; }\n\n");
            }
        }
    }
#endif

}

/// Generate the validator construction
void wbProxy::GenerateValidators(wxString& str, int codeStyle)
{
    if (GetProperties().FindProperty(wxT("Data validator")))
    {
        wxString variable = GetPropertyString(wxT("Data variable"));
        wxString validator = GetPropertyString(wxT("Data validator"));
        if (!validator.IsEmpty())
        {
            validator.Replace(wxT("%VARIABLE%"), variable);
            str << GeneratePlatformConditionStart();
            if (codeStyle & wbCODE_XRC)
            {
                wxString idName = GetPropertyString(wxT("Id name"));
                str << wxT("\tif (FindWindow(") << MakeXRCId(idName) << wxT("))\n");
                str << wxT("\t\tFindWindow(") << MakeXRCId(idName) << wxT(")->");
                str << wxT("SetValidator( ") << validator << wxT(" );\n");
            }
            else
            {
                wxString variableName = GetIdentifierOrMember();
                str << wxT("\t") << variableName << wxT("->SetValidator( ") << validator << wxT(" );\n");
            }
            str << GeneratePlatformConditionEnd();
        }
    }
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        if (!childProxy->IsIndependent())
            childProxy->GenerateValidators(str, codeStyle);

        node = node->GetNext();
    }
}

#endif

/// Returns all the include files needed by this object.
void wbProxy::EnumerateIncludeFilesH(wxArrayString& includes)
{
    wxString validator = GetPropertyString(wxT("Data validator"));
    if (!validator.IsEmpty())
    {
        if ((validator.Find(wxT("wxGenericValidator")) > -1) && (includes.Index(wxT("wx/valgen.h")) == wxNOT_FOUND))
            includes.Add(wxT("wx/valgen.h"));
        if ((validator.Find(wxT("wxTextValidator")) > -1) && (includes.Index(wxT("wx/valtext.h")) == wxNOT_FOUND))
            includes.Add(wxT("wx/valtext.h"));
    }

#if wbUSE_DATA_EXCHANGE
    // Add data exchange class header
    if (IsIndependent() && !GetPropertyString(wbDATA_EXCHANGE_CLASS_NAME).IsEmpty())
    {
        wxString thisFile = GetHeaderFilename(false);
        wxString headerFilename = GetAbsoluteFilename(GetPropertyString(wbDATA_EXCHANGE_HEADER_FILENAME));
        if (!thisFile.IsEmpty() && !headerFilename.IsEmpty())
        {
            if (!thisFile.IsEmpty())
            {
                headerFilename = ExtractRelativeFilenameForInclusion(headerFilename, GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder(),
                    wxPathOnly(thisFile));
            }
            else
            {
                headerFilename = GetPropertyString(wbDATA_EXCHANGE_HEADER_FILENAME); /* relative */
            }
            
            if (includes.Index(headerFilename) == wxNOT_FOUND)
            {
                includes.Add(headerFilename);
            }
        }
    }
#endif

}

/// Returns all the include files needed by this object, to be written to the cpp file.
void wbProxy::EnumerateIncludeFilesCPP(wxArrayString& includes)
{
    if (GetPertinentProxy()->GetDocument())
    {
        // Specify includes relative to this filename
        wxString sourceFile = GetImplementationFilename(false /* absolute */);

        wxArrayString& eventHandlers = GetPertinentProxy()->GetDocument()->GetEventHandlers();
        size_t i;
        for (i = 0; i < eventHandlers.GetCount(); i++)
        {
            wxString eventHandlerSpec = eventHandlers[i];
            wxString eventName, handlerFunctionName, action, actionArg, className;
            wbParseEventHandler(eventHandlerSpec, eventName, handlerFunctionName, action, actionArg, className);

            if ((action == wbACTION_STR_SHOW_WINDOW || action == wbACTION_STR_SHOW_UNIQUE_WINDOW) &&
                !actionArg.IsEmpty())
            {
                wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
                pmProject* project = GetPertinentProxy()->GetDocument()->GetProject();
                wxASSERT( project != NULL );
                
                if (dialogModule && project)
                {
                    wbProxy* proxy = dialogModule->FindWindowByIdName(project, actionArg);
                    if (proxy)
                    {
                        wxString headerFilename = proxy->GetHeaderFilename(false); /* absolute */
                        if (!headerFilename.IsEmpty())
                        {
                            if (!sourceFile.IsEmpty())
                            {
                                headerFilename = ExtractRelativeFilenameForInclusion(headerFilename, GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder(),
                                    wxPathOnly(sourceFile));
                            }
                            else
                            {
                                headerFilename = proxy->GetHeaderFilename(true); /* relative */
                            }

                            if (includes.Index(headerFilename) == wxNOT_FOUND)
                            {
                                includes.Add(headerFilename);
                            }
                        }
                    }
                }
            }
        }
    }
#if wbUSE_ONLINE_HELP_SUPPORT
    // Add application class header if we're using online help - this is a heuristic
    // based on the observation that if you're telling DB to generate online help,
    // most dialogs will probably have it.
    if (IsIndependent() && GetDocument() && GetDocument()->GetProject())
    {
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wbAppProxy* appProxy = dialogModule->FindAppProxy(GetDocument()->GetProject());
        if (appProxy && !appProxy->GetPropertyString(wxT("Help filename")).IsEmpty())
        {
            wxString appHeader = appProxy->GetHeaderFilename(false);
            wxString thisFile = GetImplementationFilename(false);
            if (!thisFile.IsEmpty() && !appHeader.IsEmpty())
            {
                appHeader = ExtractRelativeFilenameForInclusion(appHeader, GetDocument()->GetProject()->GetProjectFolder(),
                    wxPathOnly(thisFile));
                
                if (includes.Index(appHeader) == wxNOT_FOUND)
                {
                    includes.Add(appHeader);
                }
            }
        }
    }
#endif

    wxString mstream(wxT("wx/mstream.h"));
    if (GetClientData() && GetClientData()->m_imageMode == wbIMAGE_MODE_CONVERT_TO_DATA && includes.Index(mstream) == wxNOT_FOUND)
    {
        includes.Add(mstream);
    }
}


/// Generate all forward declarations.
void wbProxy::GenerateForwardDeclarations(wbProxy* proxy, wxString& str, wxArrayString& soFar)
{
    wbPanelProxy* panelProxy = wxDynamicCast(proxy, wbPanelProxy);

    // Generate a forward declaration if either it's an
    // independent panel, or there's a member variable declaration
    // that isn't in wx/wx.h

    if (panelProxy && panelProxy->IsIndependent())
    {
        wxString className = panelProxy->GetPropertyString(wxT("Class"));
        if (soFar.Index(className) == wxNOT_FOUND)
        {
            //  Deal with namespace in class name. But give up if templated since I can't parse this.
            if (className.Find(wxT("::")) != wxNOT_FOUND)
            {
                if (className.Find(wxT("<")) == wxNOT_FOUND)
                {
                    wxString actualClassName = className.AfterLast(wxT(':'));
                    wxString namespaceName = className.Mid(0, className.Length()-actualClassName.Length()-2);
                    str << wxT("namespace ") << namespaceName << wxT(" { class ") << actualClassName << wxT("; }\n");
                }
            }
            else if (className.Find(wxT("<")) == wxNOT_FOUND)
            {
                str << wxT("class ") << className << wxT(";\n");
            }
            soFar.Add(className);
        }
    }
    else
    {
        wxString memberVariableName = proxy->GetPropertyString(wxT("Member variable name"));
        if (!memberVariableName.IsEmpty())
        {
            wxString className = proxy->GetPropertyString(wxT("Class"));

            // Special case: member for wbStaticBoxSizerProxy is the
            // static box, not the sizer
            if (proxy->GetClassInfo() == CLASSINFO(wbStaticBoxSizerProxy))
                className = wxT("wxStaticBox");
            else
            {
                // Can be empty if it's a sizer
                if (className.IsEmpty())
                    className = proxy->GetCustomizedCPPBaseClassName();
            }

            if (!className.IsEmpty()&& (soFar.Index(className) == wxNOT_FOUND))
            {
                if (sm_forwardDeclarationExclusions.Index(className) == wxNOT_FOUND)
                {
                    //  Deal with namespace in class name
                    if (className.Find(wxT("::")) != wxNOT_FOUND)
                    {
                        wxString actualClassName = className.AfterLast(wxT(':'));
                        wxString namespaceName = className.Mid(0, className.Length()-actualClassName.Length()-2);
                        str << wxT("namespace ") << namespaceName << wxT(" { class ") << actualClassName << wxT("; }\n");
                    }
                    else
                    {
                        str << wxT("class ") << className << wxT(";\n");
                    }
                    soFar.Add(className);
                }
            }
        }
    }
    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        childProxy->GenerateForwardDeclarations(childProxy, str, soFar);

        node = node->GetNext();
    }
}

/// Generate member variable initialisation (these are
/// the window objects with "Member variable name" specified)
void wbProxy::GenerateMemberVariableInitialisation(wbProxy* proxy, wxString& str, int level)
{
    // This allows this class's variable initialisation to be spat out for the
    // parent class, but iterating no deeper
    bool doChildren = true;
    if (level > 0 && proxy->IsIndependent())
        doChildren = false;

    if (level > 0)
    {
        wxString memberVariableName = proxy->GetPropertyString(wxT("Member variable name"));
        if (!memberVariableName.IsEmpty())
        {
            str << proxy->GeneratePlatformConditionStart();
            str << wxT("\t") << memberVariableName << wxT(" = NULL;\n");
            str << proxy->GeneratePlatformConditionEnd();
        }
        wxString sizerMemberVariableName = proxy->GetPropertyString(wxT("Sizer member variable name"));
        if (!sizerMemberVariableName.IsEmpty())
        {
            str << proxy->GeneratePlatformConditionStart();
            str << wxT("\t") << sizerMemberVariableName << wxT(" = NULL;\n");
            str << proxy->GeneratePlatformConditionEnd();
        }
    }

    if (!doChildren)
        return;

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        // JACS 2008/01/15: removing test because we should still take care of initialisation
        // of child member variables even if the child has its own files or class.
        // if (!childProxy->HasOwnFiles())
        childProxy->GenerateMemberVariableInitialisation(childProxy, str, level + 1);

        node = node->GetNext();
    }
}


/// Generate the include files code
void wbProxy::GenerateIncludesH(wxString& str)
{
    wxArrayString arrStr;
    // Add the standard ones
//    arrStr.Add(wxT("wx/wx.h"));

    if (sm_useXRC)
        arrStr.Add(wxT("wx/xrc/xmlres.h"));

    GenerateIncludesH(arrStr);

    size_t i;
    for (i = 0; i < arrStr.GetCount(); i++)
    {
        wxString incl(arrStr[i]);

        str << wxT("#include \"") << incl << wxT("\"\n");
    }
}

void wbProxy::GenerateIncludesH(wxArrayString& arrStr)
{
    EnumerateIncludeFilesH(arrStr);
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        if (!childProxy->HasOwnFiles())
        {
            childProxy->GenerateIncludesH(arrStr);
        }

        node = node->GetNext();
    }
}

/// Generate the include files code
void wbProxy::GenerateIncludesCPP(wxString& str)
{
    wxArrayString arrStr;

    // Specify includes relative to this filename
    GenerateIncludesCPP(arrStr, GetImplementationFilename(false /* absolute */));

    size_t i;
    for (i = 0; i < arrStr.GetCount(); i++)
    {
        wxString incl(arrStr[i]);
        str << wxT("#include \"") << incl << wxT("\"\n");
    }
}

void wbProxy::GenerateIncludesCPP(wxArrayString& arrStr, const wxString& sourceFile)
{
    EnumerateIncludeFilesCPP(arrStr);
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        wxString headerFilename = childProxy->GetHeaderFilename(false); /* absolute */
        if (childProxy->HasOwnFiles() || !headerFilename.IsEmpty())
        {
            if (!headerFilename.IsEmpty() && !sourceFile.IsEmpty() && GetPertinentProxy()->GetDocument())
            {
                headerFilename = ExtractRelativeFilenameForInclusion(headerFilename, GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder(),
                                    wxPathOnly(sourceFile));
            }

            if (!headerFilename.IsEmpty() && arrStr.Index(headerFilename) == wxNOT_FOUND)
                arrStr.Add(headerFilename);

            // Stop recursing here if this is now an independent file
            if (!childProxy->HasOwnFiles())
                childProxy->GenerateIncludesCPP(arrStr, sourceFile);
        }
        else
            childProxy->GenerateIncludesCPP(arrStr, sourceFile);

        node = node->GetNext();
    }
}

/// Generate all extra member functions
void wbProxy::GenerateMemberFunctions(wxString& str, bool onlyIfDoesNotExist, wbSourceFile* sourceFile, int level)
{
    if (level > 0 && IsIndependent())
        return;

    // Generate event handler
    wxString str2 = GenerateMemberFunction(onlyIfDoesNotExist, sourceFile);
    if (!str2.IsEmpty())
        str << str2 ;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        childProxy->GenerateMemberFunctions(str, onlyIfDoesNotExist, sourceFile,
            level + 1);

        node = node->GetNext();
    }
}

/// Generate all extra member function declarations
void wbProxy::GenerateMemberFunctionDeclarations(wxString& str, int level)
{
    if (level > 0 && IsIndependent())
        return;

    // Generate event handler
    wxString str2 = GenerateMemberFunctionDeclaration();
    if (!str2.IsEmpty())
        str << str2 ;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        childProxy->GenerateMemberFunctionDeclarations(str, level + 1);

        node = node->GetNext();
    }
}

/// Generate the member variable declarations.
void wbProxy::GenerateMemberVariableDeclarations(wxString& str, int level)
{
    // Generate member variable declaration
    if (level > 0)
    {
        wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
        if (!memberVariableName.IsEmpty())
        {
            wxString className = GetPropertyString(wxT("Class"));
            
            // Special case: the name refers to the box sizer, in the
            // case of wxStaticBoxSizer.
            if (this->GetClassInfo() == CLASSINFO(wbStaticBoxSizerProxy))
                className = GetPropertyString(wxT("Static box class"));
            else
            {
                // Can be empty if it's a sizer
                if (className.IsEmpty())
                    className = GetCustomizedCPPBaseClassName();
            }
            // Don't declare variable if the name references an array
            if (!className.IsEmpty() && !memberVariableName.Contains(wxT("[")))
            {
                str << GeneratePlatformConditionStart();
                str << wxT("\t") << className << wxT("* ") << memberVariableName << wxT(";\n");
                str << GeneratePlatformConditionEnd();
            }        
        }
        // For wxStaticBoxSizer, only
        wxString sizerMemberVariableName = GetPropertyString(wxT("Sizer member variable name"));
        if (!sizerMemberVariableName.IsEmpty())
        {
            wxString className = GetPropertyString(wxT("Class"));
            
            // Can be empty if it's a sizer
            if (className.IsEmpty())
                className = GetCustomizedCPPBaseClassName();
            if (!className.IsEmpty() && !memberVariableName.Contains(wxT("[")))
            {
                str << GeneratePlatformConditionStart();
                str << wxT("\t") << className << wxT("* ") << sizerMemberVariableName << wxT(";\n");
                str << GeneratePlatformConditionEnd();
            }        
        }
    }

    if (level > 0 && IsIndependent())
    {
        return;
    }

#if wbUSE_AUI_SUPPORT
    wbWindowProxy* windowProxy = wxDynamicCast(this, wbWindowProxy);
    if (windowProxy && windowProxy->IsIndependent() && windowProxy->IsAuiManager())
    {
        str << wxT("\twxAuiManager m_auiManager;\n");
    }
#endif

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        childProxy->GenerateMemberVariableDeclarations(str, level + 1);

        node = node->GetNext();
    }
}

/// Returns all the image filenames in the project.
void wbProxy::EnumerateAllImages(wxArrayString& imageFilenames, pmDocument* doc)
{
    if (!doc)
    {
        wbProxy* topProxy = FindTopLevelProxy();
        if (topProxy && topProxy->GetDocument() && topProxy->GetDocument()->GetProject())
            doc = topProxy->GetDocument()->GetProject()->GetProjectRootNode();
    }
    if (!doc)
        return;

    pmImageNoteDocument* imageDoc = wxDynamicCast(doc, pmImageNoteDocument);
    if (imageDoc)
    {
        imageFilenames.Add(imageDoc->GetFilename());
    }
    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        EnumerateAllImages(imageFilenames, child);
        node = node->GetNext();
    }
}

// Returns the project client data for the dialog module.
wbDialogModuleClientData* wbProxy::GetClientData() const
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wbProxy* topProxy = FindTopLevelProxy();
    if (!topProxy)
        topProxy = (wbProxy*) this;
    wxASSERT(dialogModule != NULL);
    if (dialogModule && topProxy && topProxy->GetDocument())
    {
        wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(topProxy->GetDocument()->GetProject());
        return clientData;
    }
    return NULL;
}

/// Returns the project for the dialog module.
pmProject* wbProxy::GetProject() const
{
    wbProxy* topLevelProxy = FindTopLevelProxy();
    if (topLevelProxy && topLevelProxy->GetDocument())
    {
        return topLevelProxy->GetDocument()->GetProject();
    }
    return NULL;
}

/// Get the string to be used as whitespace following the function return type
/// in function implementation.
wxString wbProxy::GetFunctionReturnTypeWhitespace()
{
    wxString functionTypeWhiteSpace(wxT(" "));

    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        functionTypeWhiteSpace = clientData->m_whiteSpaceAfterReturnType;
        functionTypeWhiteSpace.Replace(wxT("\\t"), wxT("\t"));
        functionTypeWhiteSpace.Replace(wxT("\\n"), wxT("\n"));
    }
    return functionTypeWhiteSpace;
}

/// Get the relative pathname if it's relative to the
/// given folder, else just return the filename
wxString wbProxy::ExtractRelativeFilename(const wxString& filename, const wxString& relativeTo) const
{
    if (!wxIsAbsolutePath(filename))
        return filename;
    wxFileName f(filename);

    // Work around a bug in MakeRelativeTo
#if defined(__WXMSW__) && !wxCHECK_VERSION(2, 4, 2)
    if (f.MakeRelativeTo(relativeTo + wxFILE_SEP_PATH + wxT("dummy") ))
#else
    if (f.MakeRelativeTo(relativeTo))
#endif
        return f.GetFullPath();
    else
        return filename;
}

/// Given a filename, which may be relative to the project path, make
/// it relative to the given file, relativeTo. This allows us to
/// compute an include relative to the location of the file it's included
/// from.
wxString wbProxy::ExtractRelativeFilenameForInclusion(const wxString& filename, const wxString& projectPath,
                                                      const wxString& relativeTo) const
{
    wxString absoluteFilename = filename;
    if (!wxIsAbsolutePath(filename))
    {
        absoluteFilename = GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder() + wxFILE_SEP_PATH + filename;
    }

    wxFileName fname(absoluteFilename);
    fname.Normalize(wxPATH_NORM_DOTS|wxPATH_NORM_ABSOLUTE);
    absoluteFilename = fname.GetFullPath();
    
    wxFileName fname2(relativeTo);
    fname2.Normalize(wxPATH_NORM_DOTS|wxPATH_NORM_ABSOLUTE);
    wxString relativeTo2(fname2.GetFullPath());
    
    // Now make it relative to relativeTo
    fname.MakeRelativeTo(relativeTo2);
    wxString relativeFilename = fname.GetFullPath();

#ifdef __WXMSW__
    relativeFilename.Replace(wxT("\\"), wxT("/"));
#endif

    return relativeFilename;
}

/// Get the (full) header filename
wxString wbProxy::GetHeaderFilename(bool relative) const
{
    // Find the .h filename. Assume just the top-level dialog
    // has a filename for now.
    wxString implementationFilename = GetPropertyString(wxT("Implementation filename"));
    wxString headerFilename = GetPropertyString(wxT("Header filename"));
    if (headerFilename.IsEmpty())
        headerFilename = implementationFilename;

    if (!headerFilename.IsEmpty())
    {
        if (!wxIsAbsolutePath(headerFilename) && !relative)
            headerFilename = GetAbsoluteFilename(headerFilename);

        wxString ext, name, path;
        wxFileName::SplitPath(headerFilename, & path, & name, & ext);
        if (ext.IsEmpty())
        {
            FileUtilities::StripExtension(headerFilename);
            headerFilename += wxT(".h");
        }
    }
    return headerFilename;
}

/// Get the full or relative filename
wxString wbProxy::GetAbsoluteFilename(const wxString& filename) const
{
    if (filename.IsEmpty())
        return wxEmptyString;

    wxString f = filename;
    if (!wxIsAbsolutePath(f))
        f = GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder() + wxFILE_SEP_PATH + f;
    return f;
}


/// Get the (full) cpp filename
wxString wbProxy::GetImplementationFilename(bool relative) const
{
    // Find the .cpp filename. Assume just the top-level dialog
    // has a filename for now.
    wxString cppFilename = GetPropertyString(wxT("Implementation filename"));
    if (!cppFilename.IsEmpty())
    {
        if (!wxIsAbsolutePath(cppFilename) && !relative)
            cppFilename = GetAbsoluteFilename(cppFilename);
        wxString ext, name, path;
        wxFileName::SplitPath(cppFilename, & path, & name, & ext);
        if (ext.IsEmpty())
        {
            FileUtilities::StripExtension(cppFilename);
            cppFilename += wxT(".cpp");
        }
    }
    return cppFilename;
}

/// Get the (full) xrc filename
wxString wbProxy::GetXRCFilename(bool relative) const
{
    // Find the .xrc filename. Assume just the top-level dialog
    // has a filename for now.
    wxString xrcFilename = GetPropertyString(wxT("XRC filename"));
    if (!xrcFilename.IsEmpty())
    {
        if (!wxIsAbsolutePath(xrcFilename) && !relative)
            xrcFilename = GetAbsoluteFilename(xrcFilename);
        FileUtilities::StripExtension(xrcFilename);
        xrcFilename += wxT(".xrc");
    }
    return xrcFilename;
}

/// Get the (full) symbol filename
wxString wbProxy::GetSymbolFilename(bool relative) const
{
    // Find the .xrc filename. Assume just the top-level dialog
    // has a filename for now.
    wxString symbolFilename = GetPropertyString(wxT("Symbols filename"));
    if (symbolFilename.IsEmpty())
    {
        symbolFilename = GetPropertyString(wxT("Implementation filename"));
        if (symbolFilename.IsEmpty())
            return wxEmptyString;
        FileUtilities::StripExtension(symbolFilename);
        symbolFilename = symbolFilename + wxT("_symbols.h");
    }
    if (!wxIsAbsolutePath(symbolFilename) && !relative)
        symbolFilename = GetAbsoluteFilename(symbolFilename);
    return symbolFilename;
}

#if wbUSE_IMAGE_FUNCTIONS
/// Generate bitmap or icon retrieval code
void wbProxy::GenerateBitmapRetrieval(wxString& str, bool isBitmap, wxArrayString* bitmapsDone)
{
    if (GetUseXRC())
        return;

    int imageMode = 0;

    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        imageMode = clientData->m_imageMode;
    }

    int imageType = 0;
    if (isBitmap)
        imageType = wbIMAGE_BITMAP;
    else
        imageType = wbIMAGE_ICON;

    wxArrayString imageFilenames;
    FindAllReferencedImageFilenames(imageFilenames, imageType|wbIMAGE_ART, false, 0);

    size_t i;
    for (i = 0; i < imageFilenames.GetCount(); i++)
    {
        wxString absoluteBitmapFilename = imageFilenames[i];

        bool doThis = true;

        if (bitmapsDone)
        {
            if (bitmapsDone->Index(absoluteBitmapFilename) == wxNOT_FOUND)
                bitmapsDone->Add(absoluteBitmapFilename);
            else
                // Don't repeat it
                doThis = false;
        }

        if (doThis)
        {        
            wxString artId, artClient;
            wxSize size = wxDefaultSize;
            
            // Probably ought to be passing size to GetBitmap/IconResource, so we can use
            // control size.
            if (wbParseArtIds(absoluteBitmapFilename, artId, artClient, & size))
            {
                if (i > 0)
                    str << wxT("\telse ");
                else
                    str << wxT("\t");
                
                str << wxT("if (name == wxT(\"") << absoluteBitmapFilename << wxT("\"))\n");
                str << wxT("\t{\n");
                
                if (isBitmap)
                    str << wxT("\t\twxBitmap bitmap = wxArtProvider::GetBitmap(");
                else
                    str << wxT("\t\twxIcon icon = wxArtProvider::GetIcon(");
                
                str << artId << wxT(", ") << artClient << wxT(", wxSize(") << size.x << wxT(", ") << size.y << wxT("));\n");
                
                if (isBitmap)
                    str << wxT("\t\treturn bitmap;\n\t}\n");
                else
                    str << wxT("\t\treturn icon;\n\t}\n");            
            }
            else
            {
                wxString xpmVariableName; // optionally specified by user within bitmap
                wxString alias;
                absoluteBitmapFilename = wbParseImageSpecification(absoluteBitmapFilename, xpmVariableName, alias);

                wxString bitmapFilename = absoluteBitmapFilename;
                // Make relative, if necessary
                if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetProject())
                {
                    bitmapFilename = ExtractRelativeFilename(bitmapFilename, GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder());
                }

                int nImageType = heDetermineImageType(bitmapFilename);
                wxString imageType = heGetImageTypeString(nImageType);

                if (i > 0)
                    str << wxT("\telse ");
                else
                    str << wxT("\t");
                wxString bf = bitmapFilename;
#ifdef __WXMSW__
                bf.Replace(wxT("\\"), wxT("/"));
#endif
                wxString nameToTest = bf;
                if (!alias.IsEmpty())
                    nameToTest = alias;
                str << wxT("if (name == wxT(\"") << nameToTest << wxT("\"))\n");
                str << wxT("\t{\n");
                
                if (nImageType == wxBITMAP_TYPE_XPM || imageMode == wbIMAGE_MODE_CONVERT_TO_XPM)
                {
                    wxString xpmName = wbConvertFilenameToXPMName(absoluteBitmapFilename);
                    if (!xpmVariableName.IsEmpty())
                        xpmName = xpmVariableName;
                    
                    if (isBitmap)
                        str << wxT("\t\twxBitmap bitmap(");
                    else
                        str << wxT("\t\twxIcon icon(");
                    str << xpmName << wxT(");\n");
                }
                else if (imageMode == wbIMAGE_MODE_CONVERT_TO_DATA)
                {
                    // Load from data

                    wxString variableName = wbConvertFilenameToCPPDataName(absoluteBitmapFilename);
                    if (!xpmVariableName.IsEmpty())
                        variableName = xpmVariableName;

                    str << wxT("\t\twxMemoryInputStream memStream(") << variableName << wxT(", sizeof(") << variableName << wxT("));\n");                    
                    str << wxT("\t\twxBitmap bitmap(wxImage(memStream, wxBITMAP_TYPE_ANY, -1), -1);\n");
                    if (!isBitmap)
                        str << wxT("\t\twxIcon icon;\n\t\ticon.CopyFromBitmap(bitmap);\n");
                }
                else
                {
                    // Load dynamically

                    if (imageType.IsEmpty())
                    {
                        if (wbGetExtension(bitmapFilename).IsEmpty())
                        {
                            if (isBitmap)
                                imageType = wxT("wxBITMAP_TYPE_BMP_RESOURCE");
                            else
                                imageType = wxT("wxBITMAP_TYPE_ICO_RESOURCE");
                        }
                    }

                    if (imageType.IsEmpty())
                    {
                        imageType = wxT("wxBITMAP_TYPE_ANY");
                    }
                    
                    if (isBitmap)
                    {
                        if (imageType == wxT("wxBITMAP_TYPE_ICO"))
                        {
                            str << wxT("\t\twxIcon icon(");
                            str << wxT("wxT(\"") << bf << wxT("\"), ") << imageType << wxT(");\n");
                            str << wxT("\t\twxBitmap bitmap;\n");
                            str << wxT("\t\tbitmap.CopyFromIcon(icon);\n");
                        }
                        else if (imageType == wxT("wxBITMAP_TYPE_XPM"))
                        {
                            wxString xpmName = wbConvertFilenameToXPMName(absoluteBitmapFilename);
                            if (!xpmVariableName.IsEmpty())
                                xpmName = xpmVariableName;

                            str << wxT("\t\twxBitmap bitmap(");
                            str << xpmName << wxT(");\n");
                        }
                        else
                        {
                            str << wxT("\t\twxBitmap bitmap(");
                            str << wxT("wxT(\"") << bf << wxT("\"), ") << imageType << wxT(");\n");
                        }
                    }
                    else
                    {
                        if (imageType == wxT("wxBITMAP_TYPE_XPM"))
                        {
                            wxString xpmName = wbConvertFilenameToXPMName(absoluteBitmapFilename);
                            if (!xpmVariableName.IsEmpty())
                                xpmName = xpmVariableName;
                            str << wxT("\t\twxIcon icon(");
                            str << xpmName << wxT(");\n");
                        }
                        else
                        {
                            str << wxT("\t\twxIcon icon(");
                            str << wxT("wxT(\"") << bf << wxT("\"), ") << imageType << wxT(");\n");
                        }
                    }
                }
                if (isBitmap)
                    str << wxT("\t\treturn bitmap;\n\t}\n");
                else
                    str << wxT("\t\treturn icon;\n\t}\n");
            }
        }
    }
}

/// Generate the code that calls GetBitmapResource or GetIconResource.
/// currentContext represents the window that's "this" in the currently
/// generated code.
wxString wbProxy::GenerateBitmapAssignment(const wxString& imageFilename, /* const wxString& parentVariable, */ wbProxy* currentContext, bool isBitmap)
{
    wxString str;
    wxString bitmapFilename = imageFilename;

    wxString xpmVariableName; // optionally specified by user within bitmap
    wxString alias;
    bitmapFilename = wbParseImageSpecification(bitmapFilename, xpmVariableName, alias);

    if (bitmapFilename.IsEmpty())
    {
        if (isBitmap)
            return wxT("wxNullBitmap");
        else
            return wxT("wxNullIcon");
    }

    // Make relative, if necessary
    if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetProject())
    {
        bitmapFilename = ExtractRelativeFilename(bitmapFilename, GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder());
    }
#ifdef __WXMSW__
//    bitmapFilename.Replace(wxT("\\"), wxT("\\\\"));
    bitmapFilename.Replace(wxT("\\"), wxT("/"));
#endif

    wxString parentVariable;

    wbProxy* p = currentContext;

    while (p && !(p->IsIndependent() && p->IsContainer()))
    {
        p = p->GetParent();
    }

    if (p)
    {
        if (p == currentContext)
            parentVariable = wxT("this");
        else
            parentVariable = p->GetIdentifier();
    }
    else
        parentVariable = wxT("this");

#if 0
    // Make sure we're using the right parent
    if (p && parent != wxT("this"))
    {
        wxString className = p->GetPropertyString(wxT("Class"));
        if (!className.IsEmpty())
            parent = wxT("((") + className + wxT("*) ") + parent + wxT(")");
    }

    if (parentVariable != wxT("this"))
        str << parentVariable << wxT("->");
#endif

    if (parentVariable != wxT("this"))
        str << parentVariable << wxT("->");

    wxString nameToTest = bitmapFilename;
    if (!alias.IsEmpty())
        nameToTest = alias;

    if (isBitmap)
        str << wxT("GetBitmapResource(wxT(\"");
    else
        str << wxT("GetIconResource(wxT(\"");
    str << nameToTest << wxT("\"))");

    return str;
}

#endif



/// Generate the main C++ implementation parts for this dialog
wxString wbProxy::GenerateCPPTemplate()
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());

    int genStyle = wbCODE_SIZER;
    if (sm_useXRC)
        genStyle |= wbCODE_XRC;
    else
        genStyle |= wbCODE_CPP;
    wbProxy* panel = (wbProxy*) this;
    
    wxString className = panel->GetPropertyString(wxT("Class"));
    wxString baseClassName = panel->GetCustomizedCPPBaseClassName();

    wxString str;
    str << wxT("\n");
    
    // Generate IMPLEMENT macros
    // str << wxT("/*!\n * ") << className << wxT(" type definition\n */\n\n");
    str << InstantiateFunctionImplTemplate(className + wxT(" type definition"), dialogModule);
    
    wxString implementClass = IsDynamic() ? wxT("IMPLEMENT_DYNAMIC_CLASS") : wxT("IMPLEMENT_CLASS");
    str << implementClass << wxT("( ") << className << wxT(", ") << baseClassName << wxT(" )\n\n");
    
    // str << wxT("/*!\n * ") << className << wxT(" event table definition\n */\n\n");
    str << InstantiateFunctionImplTemplate(className + wxT(" event table definition"), dialogModule);
    
    str << wxT("BEGIN_EVENT_TABLE( ") << className << wxT(", ") << baseClassName << wxT(" )\n\n");
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" event table entries\n");
    panel->GenerateEventTableEntries(str, 0, NULL);
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" event table entries\n\n");
    
    str << wxT("END_EVENT_TABLE()\n\n");
    
    // Generate constructor
    
    wxString str1(panel->GenerateCPPConstructor(false, genStyle));
    str << str1;
    
    // Generate destructor
    
    wxString str2(panel->GenerateCPPDestructor(false, genStyle));
    str << str2;
    
    // Generate Init() function
    // str << wxT("/*!\n * Member initialisation \n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Member initialisation"), dialogModule);

    str << wxT("void") << functionTypeWhiteSpace << className << wxT("::Init()\n");
    str << wxT("{\n");
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member initialisation\n");
    wxString strInitialisation;
    panel->GenerateCustomMemberVariablesInitialisations(str);
    panel->GenerateMemberVariableInitialisation(panel, str, 0);
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member initialisation\n");
    
    str << wxT("}\n\n");

    // str << wxT("/*!\n * Control creation for ") << className << wxT("\n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Control creation for ") + className, dialogModule);
    
    str << wxT("void") << functionTypeWhiteSpace << className << wxT("::CreateControls()\n{    \n");
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" content construction\n");
    
    // See in particular wbWindowProxy::GenerateCPPCreateControls()
    str << panel->GenerateCPPCreateControls(genStyle);
    
    if (sm_useXRC)
    {
        // Find controls in window and assign to any member variables
        panel->GenerateMemberVariableAssignmentsForXRC(str, 0);
    }
    
    wxString validators;
    panel->GenerateValidators(validators, genStyle);
    if (!validators.IsEmpty())
    {
        str << wxT("\n");
        str << wxT("\t// Set validators\n");
        str << validators;
    }
    
    wxString connectCalls;
    panel->GenerateConnectCalls(connectCalls, 0, genStyle, panel);
    if (!connectCalls.IsEmpty())
    {
        str << wxT("\n");
        str << wxT("\t// Connect events and objects\n");
        str << connectCalls;
    }
    
    str << wxT("") << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" content construction\n");
    
    if (sm_useXRC)
    {
        str << wxT("\n");
        str << wxT("\t// Create custom windows not generated automatically here.\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" content initialisation\n");
        str << panel->GenerateAttachUnknownControls();
        panel->GenerateContextHelpDisablingCode(str);
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" content initialisation\n");
    }
    
    str << wxT("}\n\n");
    
    sm_emittedEventHandlers.Clear();
    sm_emittedEventHandlersPlatform.Clear();

    panel->GenerateEventHandlers(str, genStyle, false, NULL, 0);
    
    panel->GenerateMemberFunctions(str, false, NULL, 0);
    
    // Generate a static function for determining whether to
    // use tooltips.
    // But only if we're a container.
    if (panel->IsContainer())
    {
        // str << wxT("/*!\n * Should we show tooltips?\n */\n\n");
        str << InstantiateFunctionImplTemplate(wxT("Should we show tooltips?"), dialogModule);
        str << wxT("bool") << functionTypeWhiteSpace << className << wxT("::ShowToolTips()\n");
        str << wxT("{\n\treturn true;\n}\n");
    }

    if (panel->IsAbstractClass())
    {
        str << panel->GetEssentialCPPVirtualFunctionImplementations();
    }        

    if (panel->IsContainer())
    {
#if wbUSE_IMAGE_FUNCTIONS    
        // Generate a function for loading bitmaps.
#if 1
        str << InstantiateFunctionImplTemplate(wxT("Get bitmap resources"), dialogModule);

#else
        str << wxT("\n/*!\n * Get bitmap resources\n */\n\n");
#endif
        str << wxT("wxBitmap") << functionTypeWhiteSpace << className << wxT("::GetBitmapResource( const wxString& name )\n");
        str << wxT("{\n");
        str << wxT("\t// Bitmap retrieval\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" bitmap retrieval\n");
        
        wxString targetVersion = GetTargetVersion();
        bool writeUnused = true;
        
        if (!targetVersion.IsEmpty() && targetVersion != wxT("<Any>"))
            writeUnused = wbVersionGe(targetVersion, wxT("2.5.0"));
        
        if (writeUnused)
            str << wxT("\twxUnusedVar(name);\n");
        
        panel->GenerateBitmapRetrieval(str, true); // bitmaps
        
        str << wxT("\treturn wxNullBitmap;\n");
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" bitmap retrieval\n");    
        str << wxT("}\n");
        
        // Generate a function for loading icons.
        // str << wxT("\n/*!\n * Get icon resources\n */\n\n");
        str << InstantiateFunctionImplTemplate(wxT("Get icon resources"), dialogModule);
        str << wxT("wxIcon") << functionTypeWhiteSpace << className << wxT("::GetIconResource( const wxString& name )\n");
        str << wxT("{\n");
        str << wxT("\t// Icon retrieval\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" icon retrieval\n");
        if (writeUnused)
            str << wxT("\twxUnusedVar(name);\n");
        
        panel->GenerateBitmapRetrieval(str, false); // icons
        str << wxT("\treturn wxNullIcon;\n");
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" icon retrieval\n");    
        str << wxT("}\n");
#endif
    }
    
    return str;
}

/// Generate the whole C++ fragment for this dialog
wxString wbProxy::GenerateCPP()
{
    sm_extractedStringNames.Clear();
    sm_extractedStringValues.Clear();
    sm_extractedStringSymbolCount = 0;

    bool convertToXPM = true;
    bool inlineImages = false;
    int imageMode = 0;
    wxString userName;
    wxString copyrightMessage;
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        // convertToXPM = clientData->m_convertImagesToXPM;
        inlineImages = clientData->m_inlineImages;
        imageMode = clientData->m_imageMode;
        sm_translateStrings = clientData->m_translateStrings;
        sm_makeUnicodeStrings = clientData->m_makeUnicodeStrings;
        sm_extractStrings = clientData->m_extractStrings;
        sm_useXRC = GetUseXRC();
        userName = clientData->m_userName;
        copyrightMessage = clientData->m_copyright;
    }

    wxString idName = GetPropertyString(wxT("Id name"));
    if (idName.IsEmpty())
        idName = wxT("ID_UNKNOWN");

    int id = 1;
    if (AllocateIdentifiers(id, false /* don't always allocate */))
    {
        if (GetDocument() && GetDocument()->GetProject())
            GetDocument()->GetProject()->SetModified(true);
    }
    
    wxList panels;
    FindAllPanels(panels);
    
    wxString str;
    
    // Find the .cpp filename. Assume just the top-level dialog
    // has a filename for now.
    wxString sourceFilename = GetImplementationFilename();
    wxString headerFilename = GetHeaderFilename();
    
    if (sourceFilename.IsEmpty() || !wxFileExists(sourceFilename))
    {
        
        // Generate the entire .cpp file
        
        // Generate the initial comment block
        wxString commentBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_IMPLEMENTATION_COMMENT, this, GetPertinentProxy()->GetDocument()->GetProject());
        wxString preambleBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_IMPLEMENTATION_PREAMBLE, this, GetPertinentProxy()->GetDocument()->GetProject());
        if (preambleBlock.IsEmpty())
            preambleBlock = wxT("\n");
        str << commentBlock;
        str << dialogModule->GenerateIntrusiveCodeComment(wbDIALOGBLOCKS_COMMENT_HEADER);
        str << preambleBlock;
        
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" includes\n");
        
        GenerateIncludesCPP(str);

        str << wbEND_SPECIAL_COMMENT << wxT(" includes\n\n");
        
        if (!headerFilename.IsEmpty())
            // str << wxT("#include \"") << wxFileNameFromPath(headerFilename) << wxT("\"\n\n");
            str << wxT("#include \"") << ExtractRelativeFilenameForInclusion(headerFilename, GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder(),
                                                                             wxPathOnly(sourceFilename)) << wxT("\"\n\n");
        
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" XPM images\n\n");
        
        if (/* convertToXPM && */ !sm_useXRC)
        {
            wxArrayString imageFilenames;
            
            /// Finds all image filenames that are referenced by elements.
            FindAllReferencedImageFilenames(imageFilenames, wbIMAGE_BITMAP|wbIMAGE_ICON, (convertToXPM != true) /* xpms only */);
            
            /// Generate the XPMs from the list of image documents
            GenerateXPMs(imageFilenames, str, inlineImages, imageMode);
        }
        
        str << wbEND_SPECIAL_COMMENT << wxT(" XPM images\n");
        
        wxObjectList::compatibility_iterator node1 = panels.GetFirst();
        while (node1)
        {
            wbProxy* panel = (wbProxy*) node1->GetData();
            
            str << panel->GenerateCPPTemplate();            
            
            node1 = node1->GetNext();
        }
        wbReplaceTabs(str, GetProject());

        if (!sourceFilename.IsEmpty() && !wxFileExists(sourceFilename))
        {
            if (!wbWriteText(sourceFilename, str, GetPertinentProxy()->GetDocument()->GetProject(), clientData->m_sourceEncoding, true /* check equality */))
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
        ApplyCodeChanges(sourceFile, FindTopLevelProxy());
        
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
        
        wxObjectList::compatibility_iterator node1 = panels.GetFirst();
        while (node1)
        {
            wbProxy* panel = (wbProxy*) node1->GetData();
            
            wxString className = panel->GetPropertyString(wxT("Class"));
            wxString baseClassName = panel->GetCustomizedCPPBaseClassName();
            
            wxString implementationSignature = wxT("void*") + className + wxT("::CreateControls(*");
            
            // Do we have this class in the .cpp file? If not, let's
            // insert it. We might have added a wizard page, for example.
            int line = 0;
            if (!sourceFile.FindTextInSource(implementationSignature, line))
            {
                wxString cppTemplate = panel->GenerateCPPTemplate();
                sourceFile.AppendAsLines(cppTemplate);
            }
            
#if wbUSE_IMAGE_FUNCTIONS
            // BITMAPS
            if (panel->IsContainer())
            {
                wxString bitmapResourceFunctionSignature = wxT("*wxBitmap*") + className + wxT("::GetBitmapResource(*");
                // Do we have this function in the .cpp file? If not, let's
                // insert it.
                line = 0;
                if (!sourceFile.FindTextInSource(bitmapResourceFunctionSignature, line))
                {
                    wxString bitmapResourceStr;
                    
                    // Generate a function for loading bitmaps.
                    // bitmapResourceStr << wxT("\n/*!\n * Get bitmap resources\n */\n\n");
                    bitmapResourceStr << InstantiateFunctionImplTemplate(wxT("Get bitmap resources"), dialogModule);
                    bitmapResourceStr << wxT("wxBitmap") << functionTypeWhiteSpace << className << wxT("::GetBitmapResource( const wxString& name )\n");
                    bitmapResourceStr << wxT("{\n");
                    bitmapResourceStr << wxT("\t// Bitmap retrieval\n");
                    bitmapResourceStr << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" bitmap retrieval\n");
                    bitmapResourceStr << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" bitmap retrieval\n");
                    
                    bitmapResourceStr << wxT("}\n");
                    sourceFile.AppendAsLines(bitmapResourceStr);
                }
                wxString bitmapResourceStr;
                wxString targetVersion = GetTargetVersion();
                bool writeUnused = true;
                
                if (!targetVersion.IsEmpty() && targetVersion != wxT("<Any>"))
                    writeUnused = wbVersionGe(targetVersion, wxT("2.5.0"));
                
                if (writeUnused)
                    bitmapResourceStr << wxT("\twxUnusedVar(name);\n");
                panel->GenerateBitmapRetrieval(bitmapResourceStr, true);
                bitmapResourceStr << wxT("\treturn wxNullBitmap;\n");
                sourceFile.InsertSection(className + wxT(" bitmap retrieval"), bitmapResourceStr);
                
                // ICONS
                wxString iconResourceFunctionSignature = wxT("*wxIcon*") + className + wxT("::GetIconResource(*");
                // Do we have this function in the .cpp file? If not, let's
                // insert it.
                line = 0;
                if (!sourceFile.FindTextInSource(iconResourceFunctionSignature, line))
                {
                    wxString bitmapResourceStr;
                    
                    // Generate a function for loading icons.
                    // bitmapResourceStr << wxT("\n/*!\n * Get icon resources\n */\n\n");
                    bitmapResourceStr << InstantiateFunctionImplTemplate(wxT("Get icon resources"), dialogModule);
                    bitmapResourceStr << wxT("wxIcon") << functionTypeWhiteSpace << className << wxT("::GetIconResource( const wxString& name )\n");
                    bitmapResourceStr << wxT("{\n");
                    bitmapResourceStr << wxT("\t// Icon retrieval\n");
                    bitmapResourceStr << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" icon retrieval\n");
                    bitmapResourceStr << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" icon retrieval\n");
                    
                    bitmapResourceStr << wxT("}\n");
                    sourceFile.AppendAsLines(bitmapResourceStr);
                }
                bitmapResourceStr = wxEmptyString;
                if (writeUnused)
                    bitmapResourceStr << wxT("\twxUnusedVar(name);\n");
                panel->GenerateBitmapRetrieval(bitmapResourceStr, false);
                bitmapResourceStr << wxT("\treturn wxNullIcon;\n");
                sourceFile.InsertSection(className + wxT(" icon retrieval"), bitmapResourceStr);
#endif  
            }
            
            wxString strContent /* = wxT("\n") */ ;
            
            // See in particular wbDialogProxy::GenerateCPPCode()
            int genStyle = wbCODE_SIZER;
            if (sm_useXRC)
                genStyle |= wbCODE_XRC;
            else
                genStyle |= wbCODE_CPP;
            
            strContent << panel->GenerateCPPCreateControls(genStyle);
            if (sm_useXRC)
            {
                // Find controls in window and assign to any member variables
                panel->GenerateMemberVariableAssignmentsForXRC(strContent, 0);
            }
            
            wxString validators;
            panel->GenerateValidators(validators, genStyle);
            if (!validators.IsEmpty())
            {
                strContent << wxT("\t// Set validators\n");
                strContent << validators;
            }
            
            wxString connectCalls;
            panel->GenerateConnectCalls(connectCalls, 0, genStyle, panel);
            if (!connectCalls.IsEmpty())
            {
                strContent << wxT("\t// Connect events and objects\n");
                strContent << connectCalls;
            }
            
            sourceFile.InsertSection(className + wxT(" content construction"), strContent);
            
#if wbUSE_VARIABLE_EDITOR
            wxString strInitialisation;
            panel->GenerateCustomMemberVariablesInitialisations(strInitialisation);
            panel->GenerateMemberVariableInitialisation(panel, strInitialisation, 0);
#endif
            sourceFile.InsertSection(className + wxT(" member initialisation"), strInitialisation);
            
            if (sm_useXRC)
            {
                strContent = wxT("");
                strContent << panel->GenerateAttachUnknownControls();
                panel->GenerateContextHelpDisablingCode(strContent);

                int lineFrom, lineTo;

                if ((strContent.Length() > 0) && !sourceFile.FindSection(className + wxT(" content initialisation"), lineFrom, lineTo))
                {
                    // If we didn't have the section - for example we switched from C++ to XRC - we need to insert it.
                    if (sourceFile.FindSection(className + wxT(" content construction"), lineFrom, lineTo))
                    {
                        sourceFile.InsertSection(className + wxT(" content initialisation"), wxEmptyString, true, lineTo+1);
                    }                    
                }
                
                sourceFile.InsertSection(className + wxT(" content initialisation"), strContent);
            }
            
            wxString strCreation;
            panel->GenerateCreationDetails(strCreation, genStyle);
            sourceFile.InsertSection(className + wxT(" creation"), strCreation);
            
            wxString strDestruction;
            panel->GenerateDestructionDetails(strDestruction, genStyle);
            sourceFile.InsertSection(className + wxT(" destruction"), strDestruction);
            
            sm_emittedEventHandlers.Clear();
            sm_emittedEventHandlersPlatform.Clear();
            
            wxString eventHandlers;
            panel->GenerateEventHandlers(eventHandlers, genStyle, true, & sourceFile, 0);
            if (!eventHandlers.IsEmpty())
            {
                if (sourceFile.GetLineCount() > 1 && sourceFile.GetLine(sourceFile.GetLineCount()-1).IsEmpty())
                {
                    // No need for extra blank line
                }
                else
                    eventHandlers = wxT("\n") + eventHandlers;
                sourceFile.AppendAsLines(eventHandlers, -1);
            }
            
            wxString memberFunctions;
            panel->GenerateMemberFunctions(memberFunctions, true, & sourceFile, 0);
            if (!memberFunctions.IsEmpty())
            {
                if (sourceFile.GetLineCount() > 1 && sourceFile.GetLine(sourceFile.GetLineCount()-1).IsEmpty())
                {
                    // No need for extra blank line
                }
                else
                    memberFunctions = wxT("\n") + memberFunctions;
                sourceFile.AppendAsLines(memberFunctions, -1);
            }
            
            wxString eventTableEntries;
            panel->GenerateEventTableEntries(eventTableEntries, 0, NULL);
            sourceFile.InsertSection(className + wxT(" event table entries"), eventTableEntries);
            
            node1 = node1->GetNext();
        }
            
        {
            wxLogNull logNull;
            while (!sourceFile.Write(GetPertinentProxy()->GetDocument() ? GetPertinentProxy()->GetDocument()->GetProject() : (pmProject*) NULL,
                                     wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), (const wxChar*) sourceFilename);
                if (wxGetApp().IsNonInteractive())
                {
                    wxFprintf(stderr, wxT("%s\n"), msg.c_str());
                    return wxEmptyString;
                }
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
                    return wxEmptyString;
            }
        }
        
        // Now read the whole thing into memory to return
        // to the calling app.
        wbReadText(sourceFilename, str, clientData->m_sourceEncoding);
        
        wxLogNull logNull;
        SetLastModifiedCPP(wxFileName(sourceFilename).GetModificationTime());
    }
        
    /// Make sure any symbols not normally mentioned in
    /// dialog .cpp generation, such as titles written as
    /// default values in ctors, are added to the symbol table.
    AddHeaderStringsToSymbolTable(this);

    /// Generate the symbol include file for this dialog,
    /// if any (if Extract Strings is on)

    // If we're generating for XRC, we won't have looked at all
    // the symbols, so have to recurse
    if (sm_extractStrings && sm_useXRC)
    {
        // Call GenerateQuotedString for all appropriate
        // strings, in case string extraction is required
        AddTranslatableSymbolsRecursively() ;
    }

    GenerateSymbolFile();

#if wbUSE_DATA_EXCHANGE    
    for (wxObjectList::compatibility_iterator node = panels.GetFirst(); node; node = node->GetNext())
    {
        wbProxy* panel = (wbProxy*) node->GetData();
        if (panel->IsIndependent() && !panel->GetPropertyString(wbDATA_EXCHANGE_CLASS_NAME).IsEmpty())
        {
            // Generate data class if we're not using a different window's data class
            wxString managerClass = panel->GetPropertyString(wbDATA_EXCHANGE_MANAGER_WINDOW);
            wxString thisWindowClass = panel->GetPropertyString(wxT("Class"));
            if ((managerClass == wxT("<This>") || managerClass == thisWindowClass || managerClass.IsEmpty()))
            {
                wbDataExchangeClassManager classManager(panel);
                
                classManager.RegenerateHeaderFile();
                classManager.RegenerateImplementationFile();
                classManager.CheckAddToSources();
            }
        }
    }
#endif    

    return str;
}

/// Generate the whole C++ fragment for this dialog
bool wbProxy::GenerateCPPAll()
{
    wxList proxiesWithSeparateFiles;
    FindAllProxiesWithSeparateFiles(proxiesWithSeparateFiles);

    wxObjectList::compatibility_iterator node2 = proxiesWithSeparateFiles.GetFirst();
    while (node2)
    {
        wbProxy* proxyWithSeparateFiles = (wbProxy*) node2->GetData();
        wxString str = proxyWithSeparateFiles->GenerateCPP();
        wxUnusedVar(str);

        node2 = node2->GetNext();
    }
    return true;
}

wxString wbProxy::GenerateCPPDialog(wbProxy* proxy)
{
    wxString str;
    str << proxy->GeneratePlatformConditionStart(false); // nested, so no need to generate condition for each element
    str << proxy->GenerateCPPCode(wbCODE_CPP|wbCODE_SIZER);
//    str << wxT("\n");

    // Don't go deeper if this should be
    // generated as an independent panel, or
    // if it's a window that calls generation code
    // for its children, e.g. wbSplitterWindowProxy
    if (proxy->IsIndependent() || proxy->GeneratesCPPChildCode())
    {
        // Generate any code that needs to be inserted after the child code
        str << proxy->GenerateCPPCodePost(wbCODE_CPP|wbCODE_SIZER);
        str << proxy->GeneratePlatformConditionEnd(false);
        wbAddBlankLine(str);
        return str;
    }
    wbAddBlankLine(str);

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        str << GenerateCPPDialog(child);
        node = node->GetNext();
    }
    // Generate any code that needs to be inserted after the child code
    str << proxy->GenerateCPPCodePost(wbCODE_CPP|wbCODE_SIZER);
    str << proxy->GeneratePlatformConditionEnd(false);
    wbAddBlankLine(str);
    return str;
}

/// Generate C++ code for this element, and recurse.
wxString wbProxy::GenerateCPPCodeRecursively(int codeStyle)
{
    wxString str;
    
    str << GeneratePlatformConditionStart(false);

    str << GenerateCPPCode(codeStyle);

    if (IsIndependent() || GeneratesCPPChildCode())
    {
        str << GenerateCPPCodePost(codeStyle);

        str << GeneratePlatformConditionEnd(false);
        // wbAddBlankLine(str);
        return str;
    }

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        str << child->GenerateCPPCodeRecursively(codeStyle);
        node = node->GetNext();
    }

    str << GenerateCPPCodePost(codeStyle);

    str << GeneratePlatformConditionEnd(false);
    wbAddBlankLine(str);

    return str;
}

// Finds the platform condition for this or an ancestor element.
// If there is none, or it's <Any platform>, we return an
// empty string.
wxString wbProxy::FindPlatformCondition(bool findAncestorCondition)
{
    wxString platformSpec = GetPropertyString(wxT("Platform"));

    if (findAncestorCondition)
    {
        // Find a platform spec in the hierarchy
        wbProxy* p = this;
        while (p && (platformSpec.IsEmpty() || platformSpec == wxT("<Any platform>")))
        {
            p = p->GetParent();
            if (p)
                platformSpec = p->GetPropertyString(wxT("Platform"));
        }
    }
    
    if (platformSpec.IsEmpty() || platformSpec == wxT("<Any platform>"))
        return wxEmptyString;
    else
        return platformSpec;
}

wxString wbProxy::GeneratePlatformConditionStart(bool findAncestorCondition)
{
    wxString str;
    wxString platformSpec = FindPlatformCondition(findAncestorCondition);

    if (platformSpec.IsEmpty())
        return str;

    str << wxT("#if ") ;

    wxStringTokenizer strTok(platformSpec, wxT("|,&"));
    int i = 0;
    while (strTok.HasMoreTokens())
    {
        wxString token = strTok.GetNextToken();
        if (i > 0)
            str << wxT(" || ");
        str << wxT("defined(") << token << wxT(")");

        i ++;
    }

    str << wxT("\n");
    return str;
}

wxString wbProxy::GeneratePlatformConditionEnd(bool findAncestorCondition)
{
    wxString str;
    wxString platformSpec = FindPlatformCondition(findAncestorCondition);

    if (platformSpec.IsEmpty())
        return str;

    str << wxT("#endif\n");
    return str;
}

/// Generate the symbol include file for this dialog,
/// if any (if Extract Strings is on)
void wbProxy::GenerateSymbolFile()
{
    //    bool inlineImages = false;
    wxString userName;
    wxString copyrightMessage;
    wxString date = wxDateTime::Now().Format();
    
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        sm_translateStrings = clientData->m_translateStrings;
        sm_extractStrings = clientData->m_extractStrings;
        sm_useXRC = GetUseXRC();
        sm_makeUnicodeStrings = clientData->m_makeUnicodeStrings;
        userName = clientData->m_userName;
        copyrightMessage = clientData->m_copyright;
    }
    
    if (sm_extractStrings)
    {
        wxString str;

        // Generate the initial comment block
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wxString commentBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_SYMBOLS_FILE_COMMENT, this, GetPertinentProxy()->GetDocument()->GetProject());
        str << commentBlock;
        str << dialogModule->GenerateIntrusiveCodeComment(wbDIALOGBLOCKS_COMMENT_HEADER);

        wxString symbolFilename = GetSymbolFilename();
        if (symbolFilename.IsEmpty())
            return;

        size_t i;
        for (i = 0; i < sm_extractedStringNames.GetCount(); i ++)
        {
            wxString symbolName(sm_extractedStringNames[i]);
            wxString value(sm_extractedStringValues[i]);

            str << wxT("#define ") << symbolName << wxT(" ");
            if (value.IsEmpty())
                str << wxT("wxT(\"\")");
            else if (value.GetChar(0) == wxT('_'))
            {
                // The user is providing a macro.
                str << value;
            }
            else
            {
                if (sm_translateStrings)
                    str << wxT("_(\"") << value << wxT("\")");
                else
                    str << wxT("wxT(\"") << value << wxT("\")");
            }
            str << wxT("\n");
        }
            
        wbWriteText(symbolFilename, str, GetPertinentProxy()->GetDocument()->GetProject(), clientData->m_sourceEncoding, true /* check equality */);
    }
}

/// Generate the class declaration for this dialog
wxString wbProxy::GenerateClassDeclaration()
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
    
    wxString str1(panel->GenerateCPPConstructor(true, genStyle));
    str << str1;
    
    wxString str2(panel->GenerateCPPDestructor(true, genStyle));
    str << str2;
    
    // str << wxT("\t/// Initialises member variables\n");
    str << InstantiateFunctionDeclTemplate(wxT("Initialises member variables"));
    str << wxT("\tvoid Init();\n\n");
    
    // str << wxT("\t/// Creates the controls and sizers\n");
    str << InstantiateFunctionDeclTemplate(wxT("Creates the controls and sizers"));
    str << wxT("\tvoid CreateControls();\n\n");
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" event handler declarations\n");
    panel->GenerateEventHandlerDeclarations(str, 0);
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" event handler declarations\n\n");
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member function declarations\n");
    panel->GenerateMemberFunctionDeclarations(str, 0);
#if wbUSE_VARIABLE_EDITOR
    // TODO: possibly put these accessors in a separate block
    panel->GenerateCustomMemberVariablesAccessors(str);
#endif

    if (IsContainer())
    {
#if wbUSE_IMAGE_FUNCTIONS    
        // Generate a function for retrieving bitmaps.
        // str << wxT("\t/// Retrieves bitmap resources\n");
        str << InstantiateFunctionDeclTemplate(wxT("Retrieves bitmap resources"));
        str << wxT("\twxBitmap GetBitmapResource( const wxString& name );\n");
        
        // Generate a function for retrieving icons.
        str << wxT("\n");
        // str << wxT("t/// Retrieves icon resources\n");
        str << InstantiateFunctionDeclTemplate(wxT("Retrieves icon resources"));
        str << wxT("\twxIcon GetIconResource( const wxString& name );\n");
#endif
    }    

    str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member function declarations\n\n");
    
    if (IsContainer())
    {
        // Generate a static function for determining whether to
        // use tooltips.
        // str << wxT("\t/// Should we show tooltips?\n");
        str << InstantiateFunctionDeclTemplate(wxT("Should we show tooltips?"));
        str << wxT("\tstatic bool ShowToolTips();\n\n");
    }

    if (panel->IsAbstractClass())
    {
        str << panel->GetEssentialCPPVirtualFunctionDeclarations();
    }
    
    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member variables\n");
    panel->GenerateMemberVariableDeclarations(str, 0);
#if wbUSE_VARIABLE_EDITOR
    panel->GenerateCustomMemberVariablesDeclarations(str);
#endif
    if (clientData->m_useEnums)
        str << panel->GenerateCPPDefines( sm_useXRC, true ) ;
    str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member variables\n");
    
    str << wxT("};\n\n");
    return str;
}

/// Generate the whole C++ fragment for this dialog
wxString wbProxy::GenerateH()
{
    sm_emittedEventHandlers.Clear();
    sm_emittedEventHandlersPlatform.Clear();

    wxString userName;
    wxString copyrightMessage;
    wxString date = wxDateTime::Now().Format();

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

    int id = 1;
    if (AllocateIdentifiers(id, false))
    {
        if (GetDocument() && GetDocument()->GetProject())
            GetDocument()->GetProject()->SetModified(true);
    }

    wxList panels;
    FindAllPanels(panels);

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
        wxString commentBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_HEADER_COMMENT, this, GetPertinentProxy()->GetDocument()->GetProject());
        wxString preambleBlock = dialogModule->InstantiateTemplate(wbTEMPLATE_CPP_HEADER_PREAMBLE, this, GetPertinentProxy()->GetDocument()->GetProject());
        if (preambleBlock.IsEmpty())
            preambleBlock = wxT("\n");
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

        str << wxT("/*!\n * Includes\n */\n\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" includes\n");
        if (sm_extractStrings)
        {
            wxString symbolsFilename = GetSymbolFilename();
            if (!symbolsFilename.IsEmpty())
            {
                str << wxT("#include \"") << wxFileNameFromPath(symbolsFilename) << wxT("\"\n");
            }
        }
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
        if (!clientData->m_useEnums)
            str << GenerateCPPDefines( sm_useXRC, false ) ;
        str << GenerateSymbolDefines( sm_useXRC ) ;
        str << wbEND_SPECIAL_COMMENT << wxT(" control identifiers\n");
        str << wxT("\n");

#if 0        
        str << wxT("/*!\n * Compatibility\n */\n\n");
        str << wxT("#ifndef wxCLOSE_BOX\n");
        str << wxT("#define wxCLOSE_BOX 0x1000\n");
        str << wxT("#endif\n");
#endif

/*
        str << wxT("#ifndef wxFIXED_MINSIZE\n");
        str << wxT("#define wxFIXED_MINSIZE 0\n");
        str << wxT("#endif\n");
*/

        str << wxT("\n");
        
        wxObjectList::compatibility_iterator node1 = panels.GetFirst();
        while (node1)
        {
            wbProxy* panel = (wbProxy*) node1->GetData();

            str << panel->GenerateClassDeclaration();            
            
            node1 = node1->GetNext();
        }

        // Do the end for the exclusion code
        if (!exclusionSymbol.IsEmpty())
        {
            str << wxT("#endif\n");
            str << wxT("\t// ") << exclusionSymbol << wxT("\n");
        }

        wbReplaceTabs(str, GetProject());

        if (!headerFilename.IsEmpty() && !wxFileExists(headerFilename))
        {
            if (!wbWriteText(headerFilename, str, GetPertinentProxy()->GetDocument()->GetProject(), clientData->m_sourceEncoding, true /* check equality */))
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
        ApplyCodeChanges(sourceFile, FindTopLevelProxy());

        // Insert include files
        wxString includes;
        if (sm_extractStrings)
        {
            wxString symbolsFilename = GetSymbolFilename();
            if (!symbolsFilename.IsEmpty())
            {
                includes << wxT("#include \"") << wxFileNameFromPath(symbolsFilename) << wxT("\"\n");
            }
        }
        GenerateIncludesH(includes);
        sourceFile.InsertSection(wxT("includes"), includes);

        // Insert defines
        wxString identifiers;
        if (!clientData->m_useEnums)
            identifiers << GenerateCPPDefines( sm_useXRC, false ) ;
        identifiers << GenerateSymbolDefines( sm_useXRC ) ;

        sourceFile.InsertSection(wxT("control identifiers"), identifiers);

        wxString forwardDeclarations;

        wxArrayString soFar;
        GenerateForwardDeclarations(this, forwardDeclarations, soFar);
        sourceFile.InsertSection(wxT("forward declarations"), forwardDeclarations);

        wxObjectList::compatibility_iterator node1 = panels.GetFirst();
        while (node1)
        {
            wbProxy* panel = (wbProxy*) node1->GetData();
            
            wxString className = panel->GetPropertyString(wxT("Class"));
            wxString baseClassName = panel->GetCustomizedCPPBaseClassName();

            wxString classSignature = wxT("*class*") + className + wxT("*:*public*") + baseClassName + wxT("*");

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

                wxString classDeclaration = panel->GenerateClassDeclaration();
                sourceFile.AppendAsLines(classDeclaration, line);
            }
            
            wxString eventHandlers;
            eventHandlers << wxT("\n");

            panel->GenerateEventHandlerDeclarations(eventHandlers, 0);
            sourceFile.InsertSection(className + wxT(" event handler declarations"), eventHandlers);

            wxString memberFunctions;
            memberFunctions << wxT("\n");

            panel->GenerateMemberFunctionDeclarations(memberFunctions, 0);
#if wbUSE_VARIABLE_EDITOR
            // TODO: possibly put these accessors in a separate block
            panel->GenerateCustomMemberVariablesAccessors(memberFunctions);
#endif

#if wbUSE_IMAGE_FUNCTIONS
            if (panel->IsContainer())
            {
                // Generate a function for retrieving bitmaps.
                // memberFunctions << wxT("\t/// Retrieves bitmap resources\n");
                memberFunctions << InstantiateFunctionDeclTemplate(wxT("Retrieves bitmap resources"));
                memberFunctions << wxT("\twxBitmap GetBitmapResource( const wxString& name );\n");
                
                // Generate a function for retrieving icons.
                // memberFunctions << wxT("\n\t/// Retrieves icon resources\n");
                memberFunctions << wxT("\n");
                memberFunctions << InstantiateFunctionDeclTemplate(wxT("Retrieves icon resources"));
                memberFunctions << wxT("\twxIcon GetIconResource( const wxString& name );\n");
            }
#endif

            sourceFile.InsertSection(className + wxT(" member function declarations"), memberFunctions);

            wxString memberVariables;
            panel->GenerateMemberVariableDeclarations(memberVariables, 0);
#if wbUSE_VARIABLE_EDITOR
            panel->GenerateCustomMemberVariablesDeclarations(memberVariables);
#endif
            if (clientData->m_useEnums)
                memberVariables << panel->GenerateCPPDefines( sm_useXRC, true ) ;

            sourceFile.InsertSection(className + wxT(" member variables"), memberVariables);

            node1 = node1->GetNext();
        }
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
            while (!sourceFile.Write(GetPertinentProxy()->GetDocument() ? GetPertinentProxy()->GetDocument()->GetProject() : (pmProject*) NULL,
                                     wxEmptyString, true))
            {
                wxString msg;
                msg.Printf(_("Could not save %s.\nTry again?"), (const wxChar*) headerFilename);
                if (wxGetApp().IsNonInteractive())
                {
                    wxFprintf(stderr, wxT("%s\n"), msg.c_str());
                    return wxEmptyString;
                }
                if (wxNO == wxMessageBox(msg, _("File Save Problem"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
                    return wxEmptyString;
            }
            
            // Now read the whole thing into memory to return
            // to the calling app.
            // wbReadText(headerFilename, str);
            
        }

        wxDateTime lastMod = wxFileName(headerFilename).GetModificationTime();
        SetLastModifiedH(lastMod);
#if 0
        wxLogDebug(wxT("%s last mod in GenerateH: %s"), headerFilename.c_str(), lastMod.Format());

        int ticks = (int) lastMod.GetTicks();
        wxLogDebug(wxT("Last mod H: %d"), ticks);
#endif
    }
    
    return str;
}

/// Generate the whole header fragment for this dialog
bool wbProxy::GenerateHAll()
{
    wxList proxiesWithSeparateFiles;
    FindAllProxiesWithSeparateFiles(proxiesWithSeparateFiles);

    wxObjectList::compatibility_iterator node2 = proxiesWithSeparateFiles.GetFirst();
    while (node2)
    {
        wbProxy* proxyWithSeparateFiles = (wbProxy*) node2->GetData();
        wxString str = proxyWithSeparateFiles->GenerateH();
        wxUnusedVar(str);

        node2 = node2->GetNext();
    }
    return true;
}

/// Generate C++ code for this action
wxString wbProxy::GenerateCPPActionCode(const wxString& actionName, const wxString& actionArgs, int codeStyle)
{
    wxString str;
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wbProxy* immediateAncestor = FindPanelAncestorProxy(true);
    int action = wbActionStringToInt(actionName);
    if ((action == wbACTION_SHOW_WINDOW || action == wbACTION_SHOW_UNIQUE_WINDOW) && !actionArgs.IsEmpty())
    {
        wbProxy* proxy = dialogModule->FindWindowByIdName(GetPertinentProxy()->GetDocument()->GetProject(), actionArgs);
        if (proxy)
        {
            wbProxy* topProxy = proxy->FindTopLevelProxy();
            wxString className = proxy->GetPropertyString(wxT("Class"));
            wxString idName = proxy->MakeScopedIdNameIfIndependent(proxy->GetPropertyString(wxT("Id name")), codeStyle);
            wxString label = proxy->GetPropertyString(wxT("Title"));

            if (action == wbACTION_SHOW_UNIQUE_WINDOW && (proxy->IsKindOf(CLASSINFO(wbFrameProxy)) ||
                                                          proxy->IsKindOf(CLASSINFO(wbDialogProxy))
                                                          )
                                                      && !proxy->GetPropertyBool(wxT("wxDIALOG_MODAL")))
            {
                // I don't know why I did the GetParent() thing.
                // Probably should have been if (this->FindTopLevelProxy() == proxy)
                // (if _this_ element's top proxy is the same as the referenced proxy
                if (false) // topProxy == proxy)
                {
                    wxString getParent;
                    wbProxy* p = immediateAncestor;
                    while (p && p != topProxy)
                    {
                        if (p->IsKindOf(CLASSINFO(wbWindowProxy)))
                        {
                            if (!getParent.IsEmpty())
                                getParent += wxT("->");
                            getParent += wxT("GetParent()");
                        }
                        p = p->GetParent();
                    }
                    if (getParent.IsEmpty())
                        getParent = wxT("this");
                    str << wxT("\twxWindow* oldWindow = ") << getParent << wxT(";\n");
                }
                else
                {
                    str << wxT("\twxWindow* oldWindow = wxWindow::FindWindowById( ") << idName << wxT(" );\n");
                }
                str << wxT("\tif (oldWindow)\n");
                str << wxT("\t{\n");
                str << wxT("\t\toldWindow->Show(true);\n");
                str << wxT("\t\treturn;\n");
                str << wxT("\t}\n");
            }
            
            if (proxy->IsKindOf(CLASSINFO(wbWizardProxy)))
            {
                str << wxT("\t") << className << wxT("* window = new ") << className << wxT("(this);\n");
                // str << idName << wxT(");\n");
                
                str << wxT("\twindow->Run();\n");
                str << wxT("\twindow->Destroy();\n");
            }
            else if (proxy->IsKindOf(CLASSINFO(wbFrameProxy)) ||
                     proxy->IsKindOf(CLASSINFO(wbDialogProxy))
                     )
            {
                str << wxT("\t") << className << wxT("* window = new ") << className << wxT("(this);\n");
#if 0
                str << wxT("\t") << className << wxT("* window = new ") << className << wxT("(this, ");
                str << idName << wxT(", ") << GenerateQuotedString(label) << wxT(");\n");
#endif
                if (proxy->IsKindOf(CLASSINFO(wbDialogProxy)) && proxy->GetPropertyBool(wxT("wxDIALOG_MODAL")))
                {
                    str << wxT("\tint returnValue = window->ShowModal();\n");
                    str << wxT("\twindow->Destroy();\n");
                }
                else
                    str << wxT("\twindow->Show(true);\n");
            }
        }
    }
    else if (action == wbACTION_DESTROY_WINDOW)
    {
        wbProxy* topProxy = FindTopLevelProxy();
        wbProxy* proxy = dialogModule->FindWindowByIdName(GetPertinentProxy()->GetDocument()->GetProject(), actionArgs);
        if (proxy)
        {
            wxString className = proxy->GetPropertyString(wxT("Class"));
            wxString label = proxy->GetPropertyString(wxT("Title"));
            wxString dialogIdName = proxy->MakeScopedIdNameIfIndependent(proxy->GetPropertyString(wxT("Id name")), codeStyle);
            if (codeStyle & wbCODE_XRC)
                dialogIdName = MakeXRCId(dialogIdName);

            // EndModal
            if (proxy->IsKindOf(CLASSINFO(wbDialogProxy)) && proxy->GetPropertyBool(wxT("wxDIALOG_MODAL")))
            {
                wxString idName = GetPropertyString(wxT("Id name"));
                if (idName.IsEmpty())
                    idName = wxT("wxID_OK");
                else
                    idName = MakeScopedIdNameIfIndependent(idName, codeStyle);

                if (codeStyle & wbCODE_XRC)
                    idName = MakeXRCId(idName);

                // The event handler is below the window we're wanting to close
                if (topProxy == proxy)
                {
                    // No intervening windows
                    if (immediateAncestor == topProxy)
                        str << wxT("\tEndModal(") << idName << wxT(");\n");
                    else
                    {
                        wxString getParent;
                        wbProxy* p = immediateAncestor;
                        while (p && p != topProxy)
                        {
                            if (p->IsKindOf(CLASSINFO(wbWindowProxy)))
                            {
                                if (!getParent.IsEmpty())
                                    getParent += wxT("->");
                                getParent += wxT("GetParent()");
                            }
                            p = p->GetParent();
                        }
                        if (getParent.IsEmpty())
                            getParent = wxT("this");

                        str << wxT("\twxDialog* dialog = wxDynamicCast(") << getParent << wxT(", wxDialog);\n");
                        str << wxT("\tdialog->EndModal(") << idName << wxT(");\n");
                    }
                }
                else
                {
                    str << wxT("\twxDialog* dialog = wxDynamicCast(wxWindow::FindWindowById( ") << actionArgs << wxT(", wxDialog) );\n");
                    str << wxT("\tif (dialog)\n");
                    str << wxT("\t\tdialog->EndModal(") << idName << wxT(");\n");
                }
            }
            else if ((proxy->IsKindOf(CLASSINFO(wbFrameProxy)) || proxy->IsKindOf(CLASSINFO(wbDialogProxy)))
                                                      && !proxy->GetPropertyBool(wxT("wxDIALOG_MODAL")))
            {
                // The event handler is below the window we're wanting to close
                if (topProxy == proxy)
                {
                    // No intervening windows
                    if (immediateAncestor == topProxy)
                    {
                        if (proxy->IsKindOf(CLASSINFO(wbDialogProxy)))
                            str << wxT("\tDestroy();\n");
                        else
                            str << wxT("\tClose();\n");
                    }
                    else
                    {
                        wxString getParent;
                        wbProxy* p = immediateAncestor;
                        while (p && p != topProxy)
                        {
                            if (p->IsKindOf(CLASSINFO(wbWindowProxy)))
                            {
                                if (!getParent.IsEmpty())
                                    getParent += wxT("->");
                                getParent += wxT("GetParent()");
                            }
                            p = p->GetParent();
                        }
                        if (getParent.IsEmpty())
                            getParent = wxT("this");
                        str << wxT("\twxWindow* window = ") << getParent << wxT(";\n");
                        if (proxy->IsKindOf(CLASSINFO(wbDialogProxy)))
                            str << wxT("\twindow->Destroy();\n");
                        else
                            str << wxT("\twindow->Close();\n");
                    }
                }
                else
                {
                    str << wxT("\twxWindow* window = wxWindow::FindWindowById( ") << dialogIdName << wxT(" );\n");
                    str << wxT("\tif (window)\n");
                    if (proxy->IsKindOf(CLASSINFO(wbDialogProxy)))
                        str << wxT("\t\twindow->Destroy();\n");
                    else
                        str << wxT("\t\twindow->Close();\n");
                }
            }
        }
    }
    else if (action == wbACTION_MESSAGE)
    {
        str << wxT("\twxMessageBox(_(\"") << actionArgs << wxT("\"));\n");
    }
    else if (action == wbACTION_HELP)
    {
        str << wxT("\twxGetApp().ShowHelp(_(\"") << actionArgs << wxT("\")");

        if (immediateAncestor && immediateAncestor->GetPropertyBool(wxT("wxDIALOG_MODAL")))
            str << wxT(", this");
        str << wxT(");\n");
    }
    else
    {
        str << wxT("\tevent.Skip();\n");
    }
    return str;
}

/// Generate the whole XRC fragment for this dialog
wxString wbProxy::GenerateXRC(bool useMemoryFS)
{
    sm_extractedStringNames.Clear();
    sm_extractedStringValues.Clear();
    sm_extractedStringSymbolCount = 0;

    // Cache certain options.
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        sm_translateStrings = clientData->m_translateStrings;
        sm_extractStrings = clientData->m_extractStrings;
        sm_makeUnicodeStrings = clientData->m_makeUnicodeStrings;
        sm_useXRC = GetUseXRC();
    }

    // Write out csquery.xpm if we use it in
    // the dialog. We will need it for XRC purposes.
    GenerateSpecialXPMs();

    wxString str;

    bool isTemp = false;
    wxString filename = GetXRCFilename();
    if (filename.IsEmpty())
    {
        isTemp = true;
        filename = wbCreateTempFileName(wxT("xrc"));
    }

    {
        bool useTempFilename = false;

#if wbUSE_CUSTOM_COMMANDS
        if (!wbGetIgnoreReadOnly() && wbIsReadOnly(filename))
        {
            wbCustomCommandParameters params;
            params.m_eventId = wxT("write-to-readonly-file");

            wbDialogDocument* doc = GetPertinentProxy()->GetDocument();
            pmProject* project = GetPertinentProxy()->GetDocument()->GetProject();
            
            if (project && doc)
            {
                params.m_fullProjectPath = project->GetFilename();
                params.m_projectDir = project->GetProjectFolder();
                params.m_projectName = wxFileNameFromPath(project->GetFilename());
                
                params.m_filename = filename;
                params.m_xrcFilename = filename;
                
                wxGetApp().GetCustomCommandDefinitions().ProcessEvent(params);                
            }
        }
#endif

        if (!wbGetIgnoreReadOnly() && wbIsReadOnly(filename))
        {
            wxString msg;
            msg.Printf(wxT("%s is not writeable; not writing to this file."), (const wxChar*) filename);
            wxLogError(msg);
            useTempFilename = true;
        }

        wxString xrcData;
        {
            wxStringOutputStream stream(& xrcData);
            
            // Don't do conversion to file encoding since we're writing to a string
            // and will convert when we finally write to a file.
            wbXRCExporter exporter(useMemoryFS, false /* don't do encoding conversion */ ) ;
            if (!exporter.Export(GetPertinentProxy()->GetDocument(), stream, clientData->m_xrcEncoding))
            {
                wxLogError(_("Sorry, XRC generation failed."));
                if (isTemp)
                    wxRemoveFile(filename);
                return wxEmptyString;
            }
        }

        if (useTempFilename)
        {
            isTemp = true;
            filename = wbCreateTempFileName(wxT("xrc"));
        }

        if (!wbWriteText(filename, xrcData, GetPertinentProxy()->GetDocument()->GetProject(),
                         clientData->m_sourceEncoding, true /* check equality */))
        {
            if (isTemp)
                wxRemoveFile(filename);
            return wxEmptyString;
        }
    }

    // Read from file
    wbReadText(filename, str, clientData->m_sourceEncoding);

#if 0
    {
        wxFileInputStream inputStream(filename);
        size_t sz = inputStream.GetSize();
        char* buf = new char[sz + 1];
        inputStream.Read((void*) buf, inputStream.GetSize());
        buf[sz] = 0;
        
        str = wxString::FromAscii(buf);
        
        delete[] buf;
    }
#endif

    if (isTemp)
        wxRemoveFile(filename);
    
    return str;
}

static bool wbReloadPrompt(const wxString& filename, wxDateTime& lastRecorded, bool force)
{
    if (!filename.IsEmpty() && wxFileExists(filename))
    {
        wxDateTime lastMod = wxFileName(filename).GetModificationTime();
#if 0            
        wxDateTime timeNow = wxDateTime::Now();
        wxLogDebug(wxT("%s last mod in wbReloadPrompt: %s"), filename.c_str(), lastMod.Format());
        wxLogDebug(wxT("Time now: %s"), timeNow.Format());
#endif

        wxLogNull logNull;

        if (lastRecorded.IsValid() && lastMod.IsValid())
        {
	    //int lastModTicks = (int) lastMod.GetTicks();
	    //int lastRecTicks = (int) lastRecorded.GetTicks();

            if (lastMod > lastRecorded)
            {
                if (force)
                    return true;

                lastRecorded = lastMod;
#ifdef __WXMAC__
                // Prompt can get lost on Mac when the frame isn't active, so don't prompt
                return true;
#else
                bool promptForReload = true;
                pmGetProjectManager().GetConfig()->Read(wxT("General/PromptForReload"), & promptForReload);
                if (!promptForReload)
                    return true;

                wxString f(wxFileNameFromPath(filename));
                wxString msg;
                msg.Printf(wxT("%s has been modified externally. Reload?"), (const wxChar*) f);
                wxWindow* win = pmGetProjectManager().GetCurrentFrame();
                if (!win)
                    win = wxTheApp->GetTopWindow();
                if (wxYES == wxMessageBox(msg, _("Updated file"), wxICON_QUESTION|wxYES_NO, win))
                    return true;
#endif
            }
        }
        else if (lastMod.IsValid())
        {
            lastRecorded = lastMod;
        }
    }
    return false;
}

/// Checks if files need updating, e.g. if externally edited
bool wbProxy::CheckFilesUpdated(bool force, const wxString& filename, bool suppressPromptForThisFile)
{
    wxString headerFilename = GetHeaderFilename() ;
    wxString implementationFilename = GetImplementationFilename() ;

    wbDialogView* view = NULL;
    wbDialogDocument* doc = (wbDialogDocument*) GetPertinentProxy()->GetDocument();
    if (doc && doc->GetViewableDocument() && doc->GetViewableDocument()->GetView())
        view = (wbDialogView*) doc->GetViewableDocument()->GetView();

    if (doc && view && HasOwnFiles())
    {
        if (view && view->GetCurrentDocumentWithSeparateFiles() && view->GetCurrentDocumentWithSeparateFiles()->GetProxy() == this)
        {
            if (wbReloadPrompt(headerFilename, m_lastModifiedH, force))
            {
                view->GetHeaderCodeWindow()->DoLoad(headerFilename);
            }
            if (wbReloadPrompt(implementationFilename, m_lastModifiedCPP, force))
            {
                view->GetCPPCodeWindow()->DoLoad(implementationFilename);
            }
        }
    }
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        child->CheckFilesUpdated(force, filename, suppressPromptForThisFile);
        node = node->GetNext();
    }
    return true;
}


/// Write code to disable the context help button
/// if using XRC, under platforms where it's not needed.
void wbProxy::GenerateContextHelpDisablingCode(wxString& str)
{
    wbContextHelpButtonProxy* contextHelpButton = wxDynamicCast(FindWindowById(wxID_CONTEXT_HELP), wbContextHelpButtonProxy);
    if (contextHelpButton)
    {
        wxString platformSymbols;
        wxString platforms = contextHelpButton->GetPropertyString(wxT("Platforms"));
        if (!platforms.IsEmpty())
        {
            wxStringTokenizer tokenizer(platforms, wxT(","));
            while (tokenizer.HasMoreTokens())
            {
                wxString token = tokenizer.GetNextToken();
                if (platformSymbols.IsEmpty())
                    platformSymbols << wxT("#if !(defined(") << token << wxT(")");
                else
                    platformSymbols << wxT(" || defined(") << token << wxT(")");
            }
            platformSymbols << wxT(")");
            str << platformSymbols << wxT("\n");
            str << wxT("\tif (FindWindow(wxID_CONTEXT_HELP))\n");
            str << wxT("\t{\n");
            str << wxT("\t\tFindWindow(wxID_CONTEXT_HELP)->Show(false);\n");
            str << wxT("\t\tGetSizer()->Remove(FindWindow(wxID_CONTEXT_HELP));\n");
            str << wxT("\t}\n");
            str << wxT("#endif\n");
        }
    }
}

wxString wbProxy::GenerateStringArray(const wxString& variableName, const wxArrayString& itemsArray)
{
    wxString str;
    str << wxT("\twxArrayString ") << variableName << wxT(";\n");

    size_t i;
    for (i = 0; i < itemsArray.GetCount(); i++)
    {
        str << wxT("\t") << variableName << wxT(".Add(");
        wxString s(itemsArray[i]);
        if (s.IsEmpty())
            str << wxT("wxEmptyString");
        else
            str << GenerateQuotedString(s);
        str << wxT(");\n");
    }
    return str;
}

wxString wbProxy::GetStringArrayVariable(const wxString& rootName)
{
    wxString name = rootName + wxT("Strings");
    name.Replace(wxT("["), wxEmptyString);
    name.Replace(wxT("]"), wxEmptyString);
    name.Replace(wxT("("), wxEmptyString);
    name.Replace(wxT(")"), wxEmptyString);
    name.Replace(wxT(","), wxEmptyString);
    name.Replace(wxT("."), wxEmptyString);
    name.Replace(wxT("-"), wxEmptyString);
    return name;
}

wxString wbProxy::GenerateStringArray(const wxString& variableName, const wxString& itemsStr)
{
    wxArrayString itemsArray;
    SplitStrings(itemsStr, itemsArray);
    return GenerateStringArray(variableName, itemsArray);
}

/// Generate a colour setting.
wxString wbProxy::GenerateColourSettingForProperty(const wxString& identifier, const wxString& propName, const wxString& setterName)
{
    wxString str;
    wxString colourStr = GetPropertyString(propName);

    wxColour colour = wbGetSystemColour(colourStr);

    if (colour.IsOk())
    {
        str << wxT("\t") << identifier << wxT("->") << setterName << wxT("(wxSystemSettings::GetColour(") << colourStr << wxT("));\n");
    }
    else
    {
        unsigned long tmp ;
        if ( colourStr.Length() == 6 && wxSscanf(colourStr.c_str(), wxT("%lX"), &tmp) == 1 )
        {
            int red = ((tmp & 0xFF0000) >> 16) ;
            int green = ((tmp & 0x00FF00) >> 8) ;
            int blue = ((tmp & 0x0000FF));
            
            colour = wxColour(red, green, blue);
            str << wxT("\t") << identifier << wxT("->") << setterName << wxT("(wxColour(") ;
            str << (int) colour.Red() << wxT(", ") << (int) colour.Green() << wxT(", ") << (int) colour.Blue() << wxT("));\n");

        }
    }

    return str;
}

/// Write code to set the foreground and/or background colour.
/// Also font.
wxString wbProxy::GenerateColourSetting(const wxString& identifier)
{
    wxString str;
    wxString fontStr = GetPropertyString(wxT("Font"));

    str << GenerateColourSettingForProperty(identifier, wxT("Foreground colour"), wxT("SetForegroundColour"));
    str << GenerateColourSettingForProperty(identifier, wxT("Background colour"), wxT("SetBackgroundColour"));

    if (!fontStr.IsEmpty())
    {
        wxString fontCode = wbFontSpecToCode(fontStr);
        str << wxT("\t") << identifier << wxT("->SetFont(") << fontCode << wxT(");\n");
    }
    return str;
}

/// Write code to hide the window if necessary
wxString wbProxy::GenerateHiding(const wxString& identifier)
{
    wxString str;
    if (GetPropertyBool(wxT("Hidden")))
        str << wxT("\t") << identifier << wxT("->Show(false);\n");
    if (HasProperty(wxT("Enabled")) && !GetPropertyBool(wxT("Enabled")))
        str << wxT("\t") << identifier << wxT("->Enable(false);\n");
    return str;
}

/// Hide the window if necessary
void wbProxy::HideIfNecessary(bool inEditor, wxWindow* window)
{
    if (!inEditor && GetPropertyBool(wxT("Hidden")))
        window->Show(false);
    if (!inEditor && HasProperty(wxT("Enabled")) && !GetPropertyBool(wxT("Enabled")))
        window->Enable(false);
}


/// Generate the defines for this dialog
wxString wbProxy::GenerateCPPDefines(bool onlyForIndependentWindows, bool useEnums)
{
    wxArrayString symbols;
    wxArrayInt values;
    wxString str = GenerateCPPDefines(useEnums, this, symbols, values, onlyForIndependentWindows, useEnums ? 0 : -1);

    if (useEnums && !str.IsEmpty())
    {
#if 0
        wxString label;
        label << wxT("\t/// ");
        label << _("Control identifiers");
        label << wxT("\n");
#endif
        wxString label = InstantiateFunctionDeclTemplate(wxT("Control identifiers"));

        str = label + wxT("\tenum {\n") + str + wxT("\n\t};\n");
    }

    return str;
}

wxString wbProxy::GenerateCPPDefines(bool useEnums, wbProxy* proxy, wxArrayString& symbols, wxArrayInt& values, bool onlyForIndependentWindows, int level)
{
    if (level > 0 && proxy->IsIndependent())
        return wxEmptyString;

    wxString symbolName = proxy->GetPropertyString(wxT("Id name"));
    int symbolValue = proxy->GetPropertyLong(wxT("Id value"));
    wxString str;

    if ((proxy->IsKindOf(CLASSINFO(wbWindowProxy)) ||
         proxy->IsKindOf(CLASSINFO(wbMenuItemProxy)) ||
         proxy->IsKindOf(CLASSINFO(wbMenuProxy)) ||
         proxy->IsKindOf(CLASSINFO(wbStaticBoxSizerProxy)))
         
        &&
#if wbUSE_FRAME_EDITOR
        !proxy->IsKindOf(CLASSINFO(wbMenuBarProxy)) &&
#endif
        !symbolName.IsEmpty() &&
        proxy->HasProperty(wxT("Id value")) &&
        symbols.Index(symbolName) == wxNOT_FOUND &&
        (!onlyForIndependentWindows || proxy->IsIndependent()))
    {
        symbols.Add(symbolName);
        values.Add(symbolValue);
        if (sm_standardIdentifierNames.Index(symbolName) == wxNOT_FOUND)
        {
            if (useEnums)
            {
                // Need to count the number of symbols that aren't standard ids
                size_t i, count = 0;
                for (i = 0; i < symbols.GetCount(); i++)
                {
                    if (sm_standardIdentifierNames.Index(symbols[i]) == wxNOT_FOUND)
                        count ++;

                }
                if (count > 1)
                    str << wxT(",\n");
                str << wxT("\t\t") << symbolName << wxT(" = ") << symbolValue;
            }
            else
                str << wxT("#define ") << symbolName << wxT(" ") << symbolValue << wxT("\n");
        }
        // str << proxy->GenerateCustomDefines();
    }

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        int newLevel = level;
        if (level != -1)
            newLevel ++;

        if (!child->HasOwnFiles())
            str << GenerateCPPDefines(useEnums, child, symbols, values, onlyForIndependentWindows, newLevel);
        node = node->GetNext();
    }
    return str;
}

wxString wbProxy::GenerateSymbolDefines(bool onlyForIndependentWindows)
{
    wxString symbolName = GetPropertyString(wxT("Id name"));
    wxString str;

    if ((IsKindOf(CLASSINFO(wbWindowProxy)) ||
         IsKindOf(CLASSINFO(wbMenuItemProxy)) ||
         IsKindOf(CLASSINFO(wbMenuProxy)) ||
         IsKindOf(CLASSINFO(wbStaticBoxSizerProxy)))
         
        &&
#if wbUSE_FRAME_EDITOR
        !IsKindOf(CLASSINFO(wbMenuBarProxy)) &&
#endif
        !symbolName.IsEmpty() &&
        HasProperty(wxT("Id value")) &&
        (!onlyForIndependentWindows || IsIndependent()))
    {
        str << GenerateCustomDefines();
    }

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        if (!child->HasOwnFiles())
            str << child->GenerateSymbolDefines(onlyForIndependentWindows);
        node = node->GetNext();
    }
    return str;
}

// Apply class name change to all relevant event handlers
bool wbProxy::ApplyClassNameChange(const wxString& oldClass, const wxString& newClass)
{
    bool changed = false;

    wbEventHandlerInfos* infos = wbEventHandlerInfos::FindOrCreateInfos(this);
    wxUnusedVar(infos);

    size_t eventHandlerCount = GetPertinentProxy()->GetDocument()->GetEventHandlers().GetCount();
    size_t i;
    for (i = 0; i < eventHandlerCount; i++)
    {
        wxString eventHandlerSpec = GetPertinentProxy()->GetDocument()->GetEventHandlers()[i];
        wxString eventName, handlerFunctionName, action, actionArg, className;
        wbParseEventHandler(eventHandlerSpec, eventName, handlerFunctionName, action, actionArg, className);

        if (!className.IsEmpty() && className == oldClass)
        {
            wxString newHandlerSpec = wbMakeEventHandler(eventName, handlerFunctionName, action, actionArg, newClass);
            GetPertinentProxy()->GetDocument()->GetEventHandlers()[i] = newHandlerSpec;
            GetPertinentProxy()->GetDocument()->SetModified(true);

            changed = true;
        }        
    }

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        if (child->ApplyClassNameChange(oldClass, newClass))
            changed = true;

        node = node->GetNext();
    }

    return changed;
}

/// Apply any pending code changes
/// NB we can't query the current proxy in this function,
/// because the changes can apply to descendants of this
/// (top-level) proxy.
bool wbProxy::ApplyCodeChanges(wbSourceFile& sourceFile, wbProxy* topProxy)
{
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());

    wxObjectList::compatibility_iterator node = topProxy->GetDocument()->GetCodeChanges().GetFirst();
    while (node)
    {
        wbCodeChange* change = (wbCodeChange*) node->GetData();

        // separateFilesAncestor is the nearest ancestor that has its own files.
        wbProxy* separateFilesAncestor = change->GetProxy()->FindSeparateFilesAncestorProxy();

        // Check that the change is relevant to this proxy.
        // I.e., 'this' is the proxy corresponding to a file.
        // and change->GetProxy() is the proxy that's getting changed.
        // So we want to make sure that the changed proxy is in this
        // file.
            
        if (separateFilesAncestor == this)
        {            
            if (change->GetType() == wbCodeRemoveFunction)
            {
                wxString toRemove = change->GetExtraInfo();
                int startLine, endLine;
                if (sourceFile.FindEntireMemberFunction(toRemove, startLine, endLine))
                {
                    wxString text = sourceFile.GetText(startLine, endLine);
                    wbRemoveFunctionDialog dialog(NULL, -1, wxT("Remove redundant function"));
                    dialog.SetCode(text);
                    if (dialog.ShowModal() == wxID_OK)
                    {
                        sourceFile.DeleteLines(startLine, endLine);
                    }
                }
                
                /*
                wxString toRemove = change->GetExtraInfo();
                wxString toSearch = wxT("void ") + toRemove + wxT("(");
                int line = 0;
                if (sourceFile.FindTextInSource(toSearch, line))
                {
                wbRemoveFunctionDialog dialog(NULL, -1, wxT("Remove redundant function"));
                dialog.SetCode(toRemove);
                if (dialog.ShowModal() == wxID_OK)
                {
                wxMessageBox(wxT("TODO: remove code"));
                }
                }
                */
            }
            // Change the class name
            else if (change->GetProperty().GetName() == wxT("Class"))
            {
                wxString oldClassName = change->GetOldValue().GetString();
                wxString newClassName = change->GetProperty().GetValue();
                
                // Replace class in function names
                wxString searchFor = functionTypeWhiteSpace + oldClassName + wxT("::");
                wxString replaceWith = functionTypeWhiteSpace + newClassName + wxT("::");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in constructor
                searchFor = oldClassName + wxT("::") + oldClassName;
                replaceWith = newClassName + wxT("::") + newClassName;
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in constructor comment
                searchFor = wxT(" ") + oldClassName + wxT(" constructor");
                replaceWith = wxT(" ") + newClassName + wxT(" constructor");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in destructor
                searchFor = oldClassName + wxT("::~") + oldClassName;
                replaceWith = newClassName + wxT("::~") + newClassName;
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in destructor comment
                searchFor = wxT(" ") + oldClassName + wxT(" destructor");
                replaceWith = wxT(" ") + newClassName + wxT(" destructor");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in event table or type declaration
                searchFor = wxT("( ") + oldClassName + wxT(",");          
                replaceWith = wxT("( ") + newClassName + wxT(",");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in class declaration
                searchFor = wxT("class ") + oldClassName + wxT(":");          
                replaceWith = wxT("class ") + newClassName + wxT(":");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in forward declaration
                searchFor = wxT("class ") + oldClassName + wxT(";");
                replaceWith = wxT("class ") + newClassName + wxT(";");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in constructors
                searchFor = wxT(" ") + oldClassName + wxT("(");          
                replaceWith = wxT(" ") + newClassName + wxT("(");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in denstructor
                searchFor = wxT("~") + oldClassName + wxT("(");          
                replaceWith = wxT("~") + newClassName + wxT("(");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in event type definitions
                searchFor = wxT(" ") + oldClassName + wxT(" event table definition");          
                replaceWith = wxT(" ") + newClassName + wxT(" event table definition");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in type definitions
                searchFor = wxT(" ") + oldClassName + wxT(" type definition");          
                replaceWith = wxT(" ") + newClassName + wxT(" type definition");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in class declaration
                searchFor = wxT(" ") + oldClassName + wxT(" class declaration");          
                replaceWith = wxT(" ") + newClassName + wxT(" class declaration");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in class type declaration
                searchFor = wxT("_CLASS( ") + oldClassName + wxT(" )");          
                replaceWith = wxT("_CLASS( ") + newClassName + wxT(" )");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace class in comment lines
                searchFor = wxString(wbBEGIN_SPECIAL_COMMENT) + wxT(" ") + oldClassName + wxT(" ");
                replaceWith = wxString(wbBEGIN_SPECIAL_COMMENT) + wxT(" ") + newClassName + wxT(" ");
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                searchFor = wxString(wbEND_SPECIAL_COMMENT) + wxT(" ") + oldClassName + wxT(" ");
                replaceWith = wxString(wbEND_SPECIAL_COMMENT) + wxT(" ") + newClassName + wxT(" ");
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // TODO: We should really give each relevant proxy the opportunity
                // to apply the change. For now, all changes have to be
                // processed by the same code
                wxString baseSymbolNameOld = MakeIdentifier(oldClassName);
                wxString baseSymbolNameNew = MakeIdentifier(newClassName);
                
                sourceFile.ReplaceText(baseSymbolNameOld, baseSymbolNameNew);
            }
            // Change the base class name
            else if (change->GetProperty().GetName() == wxT("Base class"))
            {
                wxString oldBaseClassName = change->GetOldValue().GetString();
                wxString newBaseClassName = change->GetProperty().GetValue();
                wxString className = change->GetExtraInfo();
                
                // Replace base class in IMPLEMENT_CLASS macro
                wxString searchFor = wxT("_CLASS( ") + className + wxT(", ") + oldBaseClassName + wxT(" )");
                wxString replaceWith = wxT("_CLASS( ") + className + wxT(", ") + newBaseClassName + wxT(" )");
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace base class in BEGIN_EVENT_TABLE macro
                searchFor = wxT("BEGIN_EVENT_TABLE( ") + className + wxT(", ") + oldBaseClassName + wxT(" )");
                replaceWith = wxT("BEGIN_EVENT_TABLE( ") + className + wxT(", ") + newBaseClassName + wxT(" )");
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Replace 'class' line in header
                searchFor = wxT("class ") + className + wxT(": public ") + oldBaseClassName;
                replaceWith = wxT("class ") + className + wxT(": public ") + newBaseClassName ;
                sourceFile.ReplaceText(searchFor, replaceWith);
                
                // Try to find 'Create' call in the constructor, if any
                int constructorPosition;
                wxString strCtor(className + wxT("::") + className + wxT("("));
                if (sourceFile.FindTextInSource(strCtor, constructorPosition))
                {
                    int createPosition;
                    wxString strCreateOld(functionTypeWhiteSpace + oldBaseClassName + wxT("::Create("));
                    wxString strCreateNew(functionTypeWhiteSpace + newBaseClassName + wxT("::Create("));
                    if (sourceFile.FindTextInSource(strCreateOld, createPosition, constructorPosition))
                    {
                        if (createPosition - constructorPosition < 4)
                        {
                            sourceFile.ReplaceLine(strCreateOld, strCreateNew, createPosition);
                        }
                    }
                }
            }
            
            // Change the function name
            else if (change->GetProperty().GetName() == wxT("FunctionName"))
            {
                wxString oldFunctionName = change->GetOldValue().GetString();
                wxString newFunctionName = change->GetProperty().GetValue();
                wxString className = change->GetExtraInfo();
                
                wxString searchFor = functionTypeWhiteSpace + className + wxT("::") + oldFunctionName + wxT("(");
                wxString replaceWith = functionTypeWhiteSpace + className + wxT("::") + newFunctionName + wxT("(");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
            }

            // Change the Id name
            else if (change->GetProperty().GetName() == wxT("IdName"))
            {
                wxString oldIdName = change->GetOldValue().GetString();
                wxString newIdName = change->GetProperty().GetValue();
                wxString className = change->GetExtraInfo();
                
                wxString searchFor = wxT("wxWindowID id = ") + oldIdName + wxT(",");
                wxString replaceWith = wxT("wxWindowID id = ") + newIdName + wxT(",");
                
                sourceFile.ReplaceText(searchFor, replaceWith);
            }
        }

        node = node->GetNext();
    }
    return true;
}


// Make an event handler function name out of the
// identifier
wxString wbProxy::MakeEventHandlerName(const wxString& name, const wxString& prefix)
{
    if (name.IsEmpty())
        return wxT("OnXXX");

    wxString str = prefix + wbMakeIdentifierName(name);
    return str;
}

/// Generate C++ for attaching unknown controls,
/// when generating C++ for XRC.
wxString wbProxy::GenerateAttachUnknownControls()
{
    wxList windows;
    FindAllForeignWindows(windows, this);

    // Filter out those for which we suppress AttachUnknownControl generation
    wxObjectList::compatibility_iterator node = windows.GetFirst();
    while (node)
    {
        wbWindowProxy* proxy = (wbWindowProxy*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();

        wbCustomCtrlProxy* customCtrl = wxDynamicCast(proxy, wbCustomCtrlProxy);
        wbCustomBookProxy* customBookCtrl = wxDynamicCast(proxy, wbCustomBookProxy);
        if ((customCtrl && customCtrl->GetDefinition() && !customCtrl->GetDefinition()->m_generateAttachUnknownControl) ||
            (customBookCtrl && customBookCtrl->GetDefinition() && !customBookCtrl->GetDefinition()->m_generateAttachUnknownControl))
        {
            // We're explicitly suppressing AttachUnknownControl generation.
            delete node;
        }
        node = next;
    }

    if (windows.GetCount() == 0)
        return wxEmptyString;

    wxString str;

    // Keep track of which parent identifiers we have
    // declared.
    wxArrayString parentIdentifiers;

    str << wxT("\twxWindow* ") << GetIdentifier() << wxT(" = this;\n");
    parentIdentifiers.Add(GetIdentifier());

    node = windows.GetFirst();
    while (node)
    {
        wbWindowProxy* proxy = (wbWindowProxy*) node->GetData();
        wxString className = proxy->GetPropertyString(wxT("Class"));
        wxString variableName = proxy->GetIdentifierOrMember();
        wxString idName = proxy->GetPropertyString(wxT("Id name"));

        if (proxy->IsKindOf(CLASSINFO(wbForeignCtrlProxy)))
        {
            str << wxT("\t// Initialise ") << variableName << wxT(" above (to NULL if providing an XRC handler).\n");
            // str << wxT("\twxASSERT ( ") << variableName << wxT(" != NULL );\n");
        }
        str << wxT("\tif (") << variableName << wxT(")\n");
        str << wxT("\t\twxXmlResource::Get()->AttachUnknownControl(wxT(\"") << idName << wxT("\"), ") << variableName << wxT(");\n\n");

        node = node->GetNext();
    }
    return str;
}


/// Finds all image documents that are referenced by elements.
void wbProxy::FindAllReferencedImageDocuments(wxList& imageDocs, int imageType, bool xpmsOnly)
{
    // Ask the proxy for any image filenames it
    // uses.
    wxArrayString filenames;
    EnumerateImageFilenames(filenames, imageType);

    // Find the corresponding image documents.
    size_t sz = filenames.GetCount();
    size_t i;
    for (i = 0; i < sz; i++)
    {
        wxString f(filenames[i]);

        wxString artId, artClient;
        if (!wbParseArtIds(f, artId, artClient) || (imageType & wbIMAGE_ART))
        {
            if (!xpmsOnly || heDetermineImageType(f) == wxBITMAP_TYPE_XPM)
            {
                pmDocument* doc = GetPertinentProxy()->GetDocument()->GetProject()->FindDocumentForFilename(f);
                if (doc && doc->IsKindOf(CLASSINFO(pmImageNoteDocument)) && !imageDocs.Member(doc))
                    imageDocs.Append(doc);
            }
        }
    }

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        child->FindAllReferencedImageDocuments(imageDocs, imageType, xpmsOnly);
        node = node->GetNext();
    }
}

/// Finds all image filenames referenced by elements.
/// These are absolute paths.
/// If level is -1, find all images.
/// If level > 0, only find the images for this window, and descendants
/// until the next 'independent' window.
void wbProxy::FindAllReferencedImageFilenames(wxArrayString& imageFilenames, int imageType, bool xpmsOnly, int level)
{
    if (level > 0 && IsIndependent())
        return;

    // Ask the proxy for any image filenames it
    // uses.
    wxArrayString filenames;
    EnumerateImageFilenames(filenames, imageType);

    // Make absolute
    size_t sz = filenames.GetCount();
    size_t i;
    for (i = 0; i < sz; i++)
    {
        wxString f(filenames[i]);

        if (!xpmsOnly || heDetermineImageType(f) == wxBITMAP_TYPE_XPM)
        {
            wxString artId, artClient;
            if (wbParseArtIds(f, artId, artClient))
            {
                if ((imageType & wbIMAGE_ART) && (imageFilenames.Index(f) == wxNOT_FOUND))
                    imageFilenames.Add(f);
            }
            else
            {
                if (!wxIsAbsolutePath(f) && GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetProject())
                {
                    wxString folder = GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder();
                    wxString absolutePath = folder + wxFILE_SEP_PATH + f;
                    if (imageFilenames.Index(absolutePath) == wxNOT_FOUND)
                        imageFilenames.Add(absolutePath);
                }
            }
        }
    }

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        int newLevel = level;
        if (newLevel != -1)
            newLevel ++;
        if (!child->HasOwnFiles())
            child->FindAllReferencedImageFilenames(imageFilenames, imageType, xpmsOnly, newLevel);
        node = node->GetNext();
    }
}

/// Finds the variable names in the nearest independent proxy ancestor
void wbProxy::FindAncestorVariableNames(wxArrayString& variableNames)
{
    wbProxy* parentProxy = this;
    while (parentProxy && !parentProxy->IsIndependent())
        parentProxy = parentProxy->GetParent();
    if (parentProxy && parentProxy->GetDocument() && parentProxy->GetProject())
    {
        wxString dataSource = parentProxy->GetPropertyString(wbDATA_EXCHANGE_DATA_SOURCE);
        size_t i;
        for (i = 0; i < parentProxy->GetDocument()->GetMemberVariables().GetCount(); i++)
        {
            wxString var = parentProxy->GetDocument()->GetMemberVariables()[i];
            wxString varName, varDefaultValue, varType, varRootName, comment;
            int accessType = 0;
            bool useDataClass = false;
            wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
            if (useDataClass)
            {
                varName = dataSource + wxT(".") + varName;
            }
            variableNames.Add(varName);
        }

        // Also find the variables for the window managing the data
        wxString managerClass = parentProxy->GetPropertyString(wbDATA_EXCHANGE_MANAGER_WINDOW);
        wxString thisWindowClass = parentProxy->GetPropertyString(wxT("Class"));
        if (!managerClass.IsEmpty() && managerClass != thisWindowClass && managerClass != wxT("<None>"))
        {
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            wbProxy* managerProxy = dialogModule->FindWindowByClassName(parentProxy->GetDocument()->GetProject(), managerClass);
            if (managerProxy && managerProxy->GetDocument())
            {
                size_t i;
                for (i = 0; i < managerProxy->GetDocument()->GetMemberVariables().GetCount(); i++)
                {
                    wxString var = managerProxy->GetDocument()->GetMemberVariables()[i];
                    wxString varName, varDefaultValue, varType, varRootName, comment;
                    int accessType = 0;
                    bool useDataClass = false;
                    wbParseMemberVariable(var, varName, varDefaultValue, varType, varRootName, accessType, useDataClass, comment);
                    if (useDataClass)
                    {
                        varName = dataSource + wxT(".") + varName;

                        // varName = wxT("GetDataWindow()->GetData().") + varName;
                        variableNames.Add(varName);
                    }
                }
            }
        }
    }
}

/// Generate the XPMs from the list of image filenames
void wbProxy::GenerateXPMs(wxArrayString& filenames, wxString& str, bool inlineImages, int imageMode)
{
    wxArrayString relativeNames;

    size_t i;
    size_t len = filenames.GetCount();
    for (i = 0; i < len; i++)
    {
        wxString fullPath = filenames[i];
        int imageType = heDetermineImageType(fullPath);

        wxString xpmVariableName; // optionally specified by user within bitmap
        wxString alias;
        fullPath = wbParseImageSpecification(fullPath, xpmVariableName, alias);

        if (!fullPath.IsEmpty() && wxFileExists(fullPath))
        {
            if (imageType == wxBITMAP_TYPE_XPM || imageMode == wbIMAGE_MODE_CONVERT_TO_XPM)
            {
                wxString xpmPath = fullPath;
                FileUtilities::StripExtension(xpmPath);
                xpmPath += wxT(".xpm");
                
                wxString xpmName(wbConvertFilenameToXPMName(fullPath));
                
                if (!xpmVariableName.IsEmpty())
                    xpmName = xpmVariableName;
                
                wxString relativeXpmName(xpmPath);
                if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetProject())
                {
                    // First get the absolute path of the current document
                    wxString docPath = GetImplementationFilename(false); // absolute
                    if (!docPath.IsEmpty())
                    {
                        docPath = wxPathOnly(docPath);
                        relativeXpmName = ExtractRelativeFilename(relativeXpmName, docPath);
                    }
                    else
                    {
                        // Make relative to project
                        relativeXpmName = ExtractRelativeFilename(relativeXpmName, GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder());
                    }
                }
                // Standardise the path separator, if any
                relativeXpmName.Replace(wxT("\\"), wxT("/"));
                
                if (imageType == wxBITMAP_TYPE_XPM)
                {
                    if (inlineImages)
                    {
                        wxFileInputStream stream(fullPath);
                        size_t sz = stream.GetSize();
                        char* buf = new char[sz + 1];
                        stream.Read((void*) buf, sz);
                        buf[sz] = 0;
                        wxString text = wxString::FromAscii(buf);
                        delete[] buf;
                        
                        str << text;
                        str << wxT("\n");
                    }
                }
                else if (imageType != -1)
                {
                    wxImage image;
                    if (imageType == wxBITMAP_TYPE_ICO)
                    {
                        wxIcon icon(fullPath, (wxBitmapType) imageType);
                        if (icon.Ok())
                        {
                            wxBitmap bitmap;
                            bitmap.CopyFromIcon(icon);
                            if (bitmap.Ok())
                                image = bitmap.ConvertToImage();
                        }
                    }
                    else
                        image.LoadFile(fullPath, (wxBitmapType) imageType);
                    if (image.Ok())
                    {
                        bool success = false;
                        wxXPMWriter xpmWriter;
                        if (inlineImages)
                        {
                            wxString xpmStr;
                            if (xpmWriter.CreateXPM(image, xpmName, xpmStr))
                            {
                                success = true;
                                str << xpmStr;
                                str << wxT("\n");
                            }
                        }
                        else
                        {
                            if (xpmWriter.WriteImage(image, xpmPath, xpmVariableName))
                                success = true;
                        }
                        
                        if (!success)
                        {
                            str << wxT("/* Sorry, could not convert ") << fullPath << wxT(" to an XPM - there may be too many colours.\n * Please switch off 'Convert images to XPM' and regenerate.\n */\n");
                        }
                    }
                }
                if (!inlineImages)
                {
                    // TODO: generate relative to SOURCE file!!

                    if (relativeNames.Index(relativeXpmName) == wxNOT_FOUND)
                    {
                        str << wxT("#include \"") << relativeXpmName << wxT("\"\n");
                        relativeNames.Add(relativeXpmName);
                    }
                }
            }
            else if (imageMode == wbIMAGE_MODE_CONVERT_TO_DATA)
            {
                wxString variableName = wbConvertFilenameToCPPDataName(fullPath);
                wxString targetName = fullPath;
                FileUtilities::StripExtension(targetName);
                targetName += wxT(".inc");

                FileUtilities::ConvertFileToCData(fullPath, targetName);

                wxString relativeName(targetName);
                if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetProject())
                {
                    // First get the absolute path of the current document
                    wxString docPath = GetImplementationFilename(false); // absolute
                    if (!docPath.IsEmpty())
                    {
                        docPath = wxPathOnly(docPath);
                        relativeName = ExtractRelativeFilename(relativeName, docPath);
                    }
                    else
                    {
                        // Make relative to project
                        relativeName = ExtractRelativeFilename(relativeName, GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder());
                    }
                }
                relativeName.Replace(wxT("\\"), wxT("/"));

                // if (!inlineImages)
                {
                    if (relativeNames.Index(relativeName) == wxNOT_FOUND)
                    {
                        str << wxT("#include \"") << relativeName << wxT("\"\n");
                        relativeNames.Add(relativeName);
                    }
                }
            }
        }
    }
}

static const char* gs_CSHelpXPM = "/* XPM */\nstatic const char * csquery_xpm[] = {\n\
\"12 11 2 1\",\n\
\"  c None\",\n\
\". c #000000\",\n\
\"            \",\n\
\"    ....    \",\n\
\"   ..  ..   \",\n\
\"   ..  ..   \",\n\
\"      ..    \",\n\
\"     ..     \",\n\
\"     ..     \",\n\
\"            \",\n\
\"     ..     \",\n\
\"     ..     \",\n\
\"            \"};\n";

/// Generate (write) special XPMs that are normally internal,
/// e.g. wxContextHelpButton
void wbProxy::GenerateSpecialXPMs()
{
    if (FindWindowById(wxID_CONTEXT_HELP) && GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetProject())
    {
        wxString xpmName = wxT("csquery.xpm");
        wxString folder = GetPertinentProxy()->GetDocument()->GetProject()->GetProjectFolder();
        wxString xpmFile = folder + wxFILE_SEP_PATH + xpmName;
        
        if (!wxFileExists(xpmFile))
        {
            wxFile file(xpmFile, wxFile::write);
            if (file.IsOpened())
            {
                wxString str(wxString::FromAscii(gs_CSHelpXPM));
                file.Write(str);
            }
        }
    }
}

/// Finds a window in this dialog with the given ID
wbProxy* wbProxy::FindWindowById(wxWindowID id, wbProxy* proxy, wbProxy* exceptThis)
{
    if (proxy == NULL)
        proxy = this;

    long idValue = proxy->GetPropertyLong(wxT("Id value"));
    if ((exceptThis != proxy) && (idValue == id))
        return proxy;

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node) 
    {
        wbProxy* child = (wbProxy*) node->GetData();
        if (true) // !child->HasOwnFiles())
        {
            wbProxy* found = FindWindowById(id, child, exceptThis);
            if (found)
                return found;
        }
        node = node->GetNext();
    }
    return NULL;
}

/// Finds a control in this dialog with the given ID name
wbProxy* wbProxy::FindWindowByIdName(const wxString& idName, wbProxy* proxy)
{
    if (proxy == NULL)
        proxy = this;

    wxString thisIdName = proxy->GetPropertyString(wxT("Id name"));
    if (thisIdName == idName)
        return proxy;

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node) 
    {
        wbProxy* child = (wbProxy*) node->GetData();
        if (true) // !child->HasOwnFiles())
        {
            wbProxy* found = FindWindowByIdName(idName, child);
            if (found)
                return found;
        }
        node = node->GetNext();
    }
    return NULL;
}

/// Finds a control in this dialog with the given ID name
wbProxy* wbProxy::FindWindowByClassName(const wxString& className, wbProxy* proxy)
{
    if (proxy == NULL)
        proxy = this;

    wxString thisClassName = proxy->GetPropertyString(wxT("Class"));
    if (thisClassName == className)
        return proxy;

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node) 
    {
        wbProxy* child = (wbProxy*) node->GetData();
        if (true) // !child->HasOwnFiles())
        {
            wbProxy* found = FindWindowByClassName(className, child);
            if (found)
                return found;
        }
        node = node->GetNext();
    }
    return NULL;
}
 
/// Make an English description of the sizer
wxString wbProxy::GetEnglishDescriptionSizerRole()
{
    if (!GetParent())
        return wxEmptyString;

    int option = GetSizerOption();
    int flag = GetSizerStyle();
    int border = GetSizerBorder();
    
    wxString str;
    str << wxT("The element");
    if ((flag & wxALL) == 0)
        str << wxT(" has no borders.");
    else
    {
        bool output = false;
        str << wxT(" has a border at the");
        if (flag & wxTOP)
        {
            str << wxT(" top");
            output  = true;
        }
        if (flag & wxBOTTOM)
        {
            if (output)
                str << wxT(",");
            str << wxT(" bottom");
            output  = true;
        }
        if (flag & wxLEFT)
        {
            if (output)
                str << wxT(",");
            str << wxT(" left");
            output  = true;
        }
        if (flag & wxRIGHT)
        {
           if (output)
                str << wxT(",");
            str << wxT(" right");
            output  = true;
        }
        str << wxT(", of size ") << border << wxT(".");
    }
    if (option > 0)
    {
        if (GetParent()->AllowChildOrientation(wxHORIZONTAL) || GetParent()->AllowChildOrientation(wxVERTICAL))
        {
            str << wxT(" The stretch factor is ") << option << wxT(" so it will stretch (proportionately with its siblings) ");
            if (GetParent()->AllowChildOrientation(wxHORIZONTAL) && GetParent()->AllowChildOrientation(wxVERTICAL))
            {
                str << wxT("both horizontally and vertically.");
            }
            else if (GetParent()->AllowChildOrientation(wxHORIZONTAL))
                str << wxT("vertically.");
            else if (GetParent()->AllowChildOrientation(wxVERTICAL))
                str << wxT("horizontally.");
        }
    }
    if (flag & wxGROW)
    {
        str << wxT(" It will grow ");
        if (GetParent()->AllowChildOrientation(wxHORIZONTAL) && GetParent()->AllowChildOrientation(wxVERTICAL))
        {
            str << wxT("both horizontally and vertically.");
        }
        else if (GetParent()->AllowChildOrientation(wxHORIZONTAL))
            str << wxT("horizontally.");
        else if (GetParent()->AllowChildOrientation(wxVERTICAL))
            str << wxT("vertically.");

    }
    else
    {
        if (GetParent()->AllowChildOrientation(wxHORIZONTAL))
        {
            if (flag & wxALIGN_RIGHT)
                str << wxT(" It will be right-aligned.");
            else if (flag & wxALIGN_CENTRE_HORIZONTAL)
                str << wxT(" It will be centred horizontally.");
            else
                str << wxT(" It will be left-aligned.");
        }
        
        if (GetParent()->AllowChildOrientation(wxVERTICAL))
        {
            if (flag & wxALIGN_BOTTOM)
                str << wxT(" It will be bottom-aligned.");
            else if (flag & wxALIGN_CENTRE_VERTICAL)
                str << wxT(" It will be centred vertically.");
            else
                str << wxT(" It will be top-aligned.");
        }
    }

    if (flag & wxSHAPED)
    {
        str << wxT(" It will retain its aspect ratio.");
    }
    if (flag & wxADJUST_MINSIZE)
    {
        str << wxT(" It will adjust to its minimum size.");
    }

    wbConvertTextToHTML(str);

    str << wxT("<P><B>Sizer Code:</B><BR>");

    wxString addToParent = GenerateCPPCodeAddToParent(wxEmptyString, true) ;
    wbConvertTextToHTML(addToParent);

    str << addToParent;

    return str;

}

/// Instantiate templates
wxString wbProxy::InstantiateTemplate(int templ, const wxString& body, wbDialogModule* dialogModule)
{
    if (!dialogModule)
        dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

    return dialogModule->InstantiateTemplate(templ, this, GetDocument() ? GetDocument()->GetProject() : (pmProject*) NULL, body);
}

wxString wbProxy::InstantiateFunctionDeclTemplate(const wxString& body, wbDialogModule* dialogModule)
{
    return InstantiateTemplate(wbTEMPLATE_CPP_FUNCTION_DECLARATION_COMMENT, body, dialogModule);
}

wxString wbProxy::InstantiateFunctionImplTemplate(const wxString& body, wbDialogModule* dialogModule)
{
    return InstantiateTemplate(wbTEMPLATE_CPP_FUNCTION_IMPLEMENTATION_COMMENT, body, dialogModule);
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
}
#endif

/// Synchronize editor and files on disk
bool wbProxy::SyncDocuments(int flags)
{
    if (GetDocument())
    {
        wbDialogDocument* topDoc = wxDynamicCast(GetDocument()->GetViewableDocument(), wbDialogDocument);
        if (topDoc)
        {
            wbDialogView* view = wxDynamicCast(topDoc->GetView(), wbDialogView);
            if (view && view->GetCurrentDocumentWithSeparateFiles() == GetDocument())
            {
                return view->SyncDocument(GetDocument(), flags);
            }
        }
    }

    return false;
}


IMPLEMENT_CLASS(wbProxyEvtHandler, wxEvtHandler)

BEGIN_EVENT_TABLE(wbProxyEvtHandler, wxEvtHandler)
    EVT_MOUSE_EVENTS(wbProxyEvtHandler::OnMouseEvent)
    EVT_CHAR(wbProxyEvtHandler::OnCharEvent)

    EVT_MENU(wbID_CONTEXT_MENU_COPY,            wbProxyEvtHandler::OnContextCopy)
    EVT_MENU(wbID_CONTEXT_MENU_CUT,             wbProxyEvtHandler::OnContextCut)
    EVT_MENU(wbID_CONTEXT_MENU_PASTE,           wbProxyEvtHandler::OnContextPaste)
    EVT_MENU(wbID_CONTEXT_MENU_DELETE,          wbProxyEvtHandler::OnContextDelete)
    EVT_MENU(wbID_CONTEXT_MENU_MOVE,            wbProxyEvtHandler::OnContextMove)
    EVT_MENU(wbID_CONTEXT_MENU_SPAN_X_INC,      wbProxyEvtHandler::OnContextSpanXInc)
    EVT_MENU(wbID_CONTEXT_MENU_SPAN_X_DEC,      wbProxyEvtHandler::OnContextSpanXDec)
    EVT_MENU(wbID_CONTEXT_MENU_SPAN_Y_INC,      wbProxyEvtHandler::OnContextSpanYInc)
    EVT_MENU(wbID_CONTEXT_MENU_SPAN_Y_DEC,      wbProxyEvtHandler::OnContextSpanYDec)
    EVT_MENU(wbID_CONTEXT_MENU_INSERT_COLUMN,   wbProxyEvtHandler::OnContextInsertColumn)
    EVT_MENU(wbID_CONTEXT_MENU_INSERT_ROW,      wbProxyEvtHandler::OnContextInsertRow)
    EVT_MENU(wbID_CONTEXT_MENU_DELETE_COLUMN,   wbProxyEvtHandler::OnContextDeleteColumn)
    EVT_MENU(wbID_CONTEXT_MENU_DELETE_ROW,      wbProxyEvtHandler::OnContextDeleteRow)
    EVT_MENU(wbID_CONTEXT_MENU_INSERT_ELEMENT,  wbProxyEvtHandler::OnContextInsertElement)

    EVT_UPDATE_UI(wbID_CONTEXT_MENU_COPY,            wbProxyEvtHandler::OnUpdateContextCopy)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_CUT,             wbProxyEvtHandler::OnUpdateContextCut)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_PASTE,           wbProxyEvtHandler::OnUpdateContextPaste)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_DELETE,          wbProxyEvtHandler::OnUpdateContextDelete)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_MOVE,            wbProxyEvtHandler::OnUpdateContextMove)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_SPAN_X_INC,      wbProxyEvtHandler::OnUpdateContextSpanXInc)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_SPAN_X_DEC,      wbProxyEvtHandler::OnUpdateContextSpanXDec)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_SPAN_Y_INC,      wbProxyEvtHandler::OnUpdateContextSpanYInc)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_SPAN_Y_DEC,      wbProxyEvtHandler::OnUpdateContextSpanYDec)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_INSERT_COLUMN,   wbProxyEvtHandler::OnUpdateContextInsertColumn)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_INSERT_ROW,      wbProxyEvtHandler::OnUpdateContextInsertRow)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_DELETE_COLUMN,   wbProxyEvtHandler::OnUpdateContextDeleteColumn)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_INSERT_ROW,      wbProxyEvtHandler::OnUpdateContextDeleteRow)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_INSERT_ELEMENT,  wbProxyEvtHandler::OnUpdateContextInsertElement)

    EVT_MENU(wbID_CONTEXT_MENU_INSERT_CELL_IN_COL, wbProxyEvtHandler::OnContextInsertInColumn)
    EVT_MENU(wbID_CONTEXT_MENU_INSERT_CELL_IN_ROW, wbProxyEvtHandler::OnContextInsertInRow)
    EVT_MENU(wbID_CONTEXT_MENU_DELETE_CELL_IN_COL, wbProxyEvtHandler::OnContextDeleteInColumn)
    EVT_MENU(wbID_CONTEXT_MENU_DELETE_CELL_IN_ROW, wbProxyEvtHandler::OnContextDeleteInRow)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_INSERT_CELL_IN_COL, wbProxyEvtHandler::OnUpdateContextInsertInColumn)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_INSERT_CELL_IN_ROW, wbProxyEvtHandler::OnUpdateContextInsertInRow)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_DELETE_CELL_IN_COL, wbProxyEvtHandler::OnUpdateContextDeleteInColumn)
    EVT_UPDATE_UI(wbID_CONTEXT_MENU_DELETE_CELL_IN_ROW, wbProxyEvtHandler::OnUpdateContextDeleteInRow)

END_EVENT_TABLE()

wbSizerProxy*   wbProxyEvtHandler::sm_sizerUnderMenu = NULL;
int             wbProxyEvtHandler::sm_dragMode = wxDRAG_MODE_NONE;
wxPoint         wbProxyEvtHandler::sm_dragOffset;
wxPoint         wbProxyEvtHandler::sm_dragStart;
wxPoint         wbProxyEvtHandler::sm_dragLast;
wbProxy*        wbProxyEvtHandler::sm_menuTarget = NULL;
wxMenu*         wbProxyEvtHandler::sm_menu = NULL;
wbWindowProxy*  wbProxyEvtHandler::sm_draggedWindow = NULL;

#if wbUSE_GRID_BAG_SIZER
wbGridBagSizerProxy*  wbProxyEvtHandler::sm_currentGridBagSizer = NULL;
#endif

// Get the nearest parent panel
wbWindowProxy* wbProxyEvtHandler::GetAncestorContainerPanel(wbProxy* proxy)
{
    if (!proxy)
        proxy = m_windowProxy;

    // TODO: deal with the case that there are nested panels
    // We need to go up the hierarchy finding the first panel that has
    // a sizer associated with it (GetSizer() != NULL) or is independent
/*

  Dialog1 <-- what if this is the clicked window in question?
    Sizer
      Notebook
         Panel1
           GridBagSizer1
              Button1 <-- we want to find panel1 as the ancestor panel
        Panel2


  We have to ask what the purpose of this function is? Should the panel
  be the one that is moved or is judged to be the container? The latter.
  Let's assume that any panel we want to move around is not a panel that
  itself contains a grid bag sizer. We should find a panel such that
  a grid bag sizer is an ancestor of 'this' and a child of the panel.

  OTOH, if we want to be general, we don't want to just look for grid
  bag sizers. So leave it to the calling code to work out what to do
  for containers with grid bag sizers versus others.

  If we're getting the ancestor for a panel that's in the gbsizer,
  we want the dialog. If we're getting it for a button in the panel
  in the gbsizer in the dialog, we want the *panel* even if it's
  not top-level. So we want to check if it's a container (but not 'this'
  since its container-ship is not relevant)

 */
    if (proxy)
    {
        wbProxy* p = proxy;
        while (p)
        {
            wbWindowProxy* panelProxy = wxDynamicCast(p, wbWindowProxy);
            if (panelProxy && (panelProxy->IsIndependent() ||
                               (panelProxy->IsContainer() /* && panelProxy != proxy */)))
            {
                return panelProxy;
            }
            p = p->GetParent();
        }
    }
    return NULL;
}

// Helper function
wbGridBagSizerProxy* wbFindGridBagSizerForPanel(wbProxy* proxy, const wxPoint& pos)
{
    // Use depth-first search so we get the inner grid bag sizer
    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        if (childProxy->IsIndependent() || childProxy->IsKindOf(CLASSINFO(wbPanelProxy)))
        {
            // Ignore if we've found an independent panel - not relevant
        }
        else
        {
            wbGridBagSizerProxy* p = wbFindGridBagSizerForPanel(childProxy, pos);
            if (p)
                return p;
        }

        node = node->GetNext();
    }
    wbGridBagSizerProxy* gbProxy = wxDynamicCast(proxy, wbGridBagSizerProxy);
    if (gbProxy && gbProxy->GetSizer() && (pos == wxDefaultPosition || wxRect(gbProxy->GetSizer()->GetPosition(), gbProxy->GetSizer()->GetSize()).Contains(pos)))
        return gbProxy;

    return NULL;    
}

// Is this item in a grid bag sizer?
bool wbProxyEvtHandler::IsInGridBagSizer(wbProxy* proxy)
{
    wbProxy* ancestor = GetAncestorContainerPanel(proxy);
    if (ancestor && wbFindGridBagSizerForPanel(ancestor, wxDefaultPosition))
        return true;
    else
        return false;
}

void wbProxyEvtHandler::DrawBoundingBox(const wxPoint& pt)
{
    if (m_windowProxy)
    {
        wxWindow* window = m_windowProxy->GetWindow();
        if (window && sm_draggedWindow) // spacer
        {
            wxRect rect = sm_draggedWindow->GetRect();
            rect.SetPosition(pt);

            wxClientDC dc(window);
            dc.SetLogicalFunction(wxINVERT);
            dc.SetPen(*wxBLACK_PEN);
            dc.SetBrush(*wxTRANSPARENT_BRUSH);
            dc.DrawRectangle(rect);
        }
        else if (window && window->GetParent())
        {
            wxClientDC dc(window->GetParent());
            dc.SetLogicalFunction(wxINVERT);
            dc.SetPen(*wxBLACK_PEN);
            dc.SetBrush(*wxTRANSPARENT_BRUSH);
            wxSize sz = window->GetSize();
            dc.DrawRectangle(pt, sz);

            // wxLogDebug(wxT("Drawing size %d, %d"), sz.x, sz.y);
        }
    }    
}

#if wbUSE_GRID_BAG_SIZER
// Find the associated grid bag sizer proxy, if any
wbGridBagSizerProxy* wbProxyEvtHandler::GetGridBagSizerProxy()
{
    if (m_windowProxy && m_windowProxy->GetParent())
    {
        wbProxy* p = m_windowProxy->GetParent();
        wbGridBagSizerProxy* gbProxy = NULL;
        while (p)
        {
            if (p->IsKindOf(CLASSINFO(wbGridBagSizerProxy)))
            {
                gbProxy = (wbGridBagSizerProxy*) p;
                break;
            }
            else if (p->IsKindOf(CLASSINFO(wbPanelProxy)))
                break;

            p = p->GetParent();
        }
        return gbProxy;
    }
    return NULL;
}

// This function gets the grid bag sizer proxy associated
// with the panel.
wbGridBagSizerProxy* wbProxyEvtHandler::GetGridBagSizerProxyForPanel(const wxPoint& position)
{
    wbWindowProxy* ancestor = GetAncestorContainerPanel();
    if (ancestor && (ancestor->IsKindOf(CLASSINFO(wbPanelProxy)) || ancestor->IsKindOf(CLASSINFO(wbDialogProxy))))
    {
        return wbFindGridBagSizerForPanel(ancestor, position);
    }
    return NULL;
}

// Move the cursor appropriately
void wbProxyEvtHandler::MoveCursor(long keyCode, wbGridBagSizerProxy* gbProxy, wxWindow* win)
{
    wxGBPosition pos = gbProxy->GetCurrentPosition();

    if (keyCode == WXK_UP)
    {
        if (pos.GetRow() > 0)
            pos.SetRow(pos.GetRow() - 1);
    }
    else if (keyCode == WXK_DOWN)
    {
        // if (pos.GetRow() < ??)
            pos.SetRow(pos.GetRow() + 1);
    }
    else if (keyCode == WXK_LEFT)
    {
        if (pos.GetCol() > 0)
            pos.SetCol(pos.GetCol() - 1);
    }
    else if (keyCode == WXK_RIGHT)
    {
        // if (pos.GetCol() < ??)
            pos.SetCol(pos.GetCol() + 1);
    }
    if (pos != gbProxy->GetCurrentPosition())
        gbProxy->SetCurrentPosition(pos, win, true);
}

#endif

// Dragging doesn't work on some platforms

#ifdef __WXMSW__
#define wbUSE_CONTROL_DRAGGING 1
#else
#define wbUSE_CONTROL_DRAGGING 0
#endif

static wbProxy* FindSizerUnderMouse(wbProxy* proxy, const wxPoint& pos)
{
    if (!proxy)
        return NULL;

    // Depth first to find deepest nested child that matches
    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        wbProxy* sz = FindSizerUnderMouse(child, pos);
        if (sz)
            return sz;

        node = node->GetNext();
    }
    
    // DO TEST
    wbSizerProxy* sizerProxy = wxDynamicCast(proxy, wbSizerProxy);
    wbSpacerProxy* spacerProxy = wxDynamicCast(proxy, wbSpacerProxy);
    if (sizerProxy || spacerProxy)
    {
        wxRect rect(proxy->GetRect());
        wxScrolledWindow* parentWindow = wxDynamicCast(proxy->FindParentWindow(true), wxScrolledWindow);
        if (parentWindow)
        {
            rect.SetPosition(parentWindow->CalcScrolledPosition(rect.GetPosition()));
        }

        if (rect.Contains(pos))
            return proxy;
    }

    return NULL;
}

// Returns a status code and further information in info
int wbProxyEvtHandler::HitTest(const wxPoint& pos, wbHitTestInfo* info)
{
    wbWindowProxy* windowProxy = m_windowProxy;

    info->m_flags = 0;
    info->m_gbSizer = NULL;
    info->m_parentWindowProxy = NULL;
    info->m_proxyUnderMouse = NULL;
    info->m_pos = wxGBPosition(-1, -1);

    // If we found, say, a tab, don't then look for sizers on this window.
    bool dontLookForSizers = false;

    // Check if we're on a notebook tab
    wbNotebookProxy* nb = wxDynamicCast(windowProxy, wbNotebookProxy);
    
    // Check if we're on a tab. TODO: delegate to wbProxy, so we can
    // do this for all book controls.
    if (nb)
    {
        wxNotebook* nbWindow = wxDynamicCast(nb->GetWindow(), wxNotebook);
        if (nbWindow)
        {
            long flags = 0;
            int tab = nbWindow->HitTest(pos, & flags);
            if (flags != wxNB_HITTEST_NOWHERE)
            {
                if (tab < (int) windowProxy->GetChildren().GetCount())
                {
                    wxObjectList::compatibility_iterator node = windowProxy->GetChildren().Item(tab);
                    if (node)
                    {
                        wbWindowProxy* childProxy = wxDynamicCast(node->GetData(), wbWindowProxy);
                        if (childProxy)
                        {
                            windowProxy = childProxy;
                            dontLookForSizers = true;
                        }
                    }
                }
            }
        }
    }

    wbPropertySheetDialogProxy* propSheet = wxDynamicCast(m_windowProxy, wbPropertySheetDialogProxy);
    
    // Check if we're on a tab. TODO: delegate to wbProxy, so we can
    // do this for all book controls.
    if (propSheet)
    {
        wxNotebook* bookCtrl = wxDynamicCast(propSheet->GetBookCtrl(), wxNotebook);
        if (bookCtrl)
        {
            long flags = 0;
            int tab = bookCtrl->HitTest(pos, & flags);
            if (flags != wxNB_HITTEST_NOWHERE)
            {
                if (tab < (int) m_windowProxy->GetChildren().GetCount())
                {
                    wxObjectList::compatibility_iterator node = m_windowProxy->GetChildren().Item(tab);
                    if (node)
                    {
                        wbWindowProxy* childProxy = wxDynamicCast(node->GetData(), wbWindowProxy);
                        if (childProxy)
                        {
                            windowProxy = childProxy;
                            dontLookForSizers = true;
                        }
                    }
                }
            }
        }
    }
    
    if (windowProxy && GetGridBagSizerProxy())
    {
        // This branch is for a control on a panel that's associated
        // with a gridbag sizer, and not the container panel.
        
        info->m_gbSizer = GetGridBagSizerProxy();
        info->m_proxyUnderMouse = windowProxy;

        if (info->m_proxyUnderMouse->GetParent())
            info->m_parentWindowProxy = GetAncestorContainerPanel(info->m_proxyUnderMouse->GetParent());

        info->m_flags = wbHITTEST_WINDOW;
        if (info->m_proxyUnderMouse->GetParent() == info->m_gbSizer)
            info->m_flags |= wbHITTEST_CHILD_OF_GRIDBAGSIZER;
        else
            info->m_flags |= wbHITTEST_DESCENDANT_OF_GRIDBAGSIZER;

        if (info->m_proxyUnderMouse->GetWindow()->GetParent())
        {
            // Let's see if this control is in a grid bag sizer cell.

            // Convert to parent coordinates
            wxPoint posOnParent = info->m_proxyUnderMouse->GetWindow()->ClientToScreen(pos);
            posOnParent = info->m_proxyUnderMouse->GetWindow()->GetParent()->ScreenToClient(posOnParent);

            wxGBPosition gbPos = info->m_gbSizer->GetCellForPosition(posOnParent, info->m_parentWindowProxy->GetWindow());
            if (gbPos != wxGBPosition(-1,-1))
            {
                info->m_pos = gbPos;
                info->m_flags |= wbHITTEST_GRIDBAGCELL;
            }
        }
    }        
    else if (!dontLookForSizers)
    {
        wbProxy* sizerUnderMouse = FindSizerUnderMouse(windowProxy, pos);

        // See if it's a spacer, i.e. we're clicking on the panel but it's where a spacer is.
        wbSpacerProxy* spacerProxy = wxDynamicCast(sizerUnderMouse, wbSpacerProxy);
        
        // See if it's a sizer
        wbSizerProxy* sizerProxy = wxDynamicCast(sizerUnderMouse, wbSizerProxy);
        
        // For now, only drag a spacer if it's the immediate parent.
        wbGridBagSizerProxy* gbProxy = sizerUnderMouse ? wxDynamicCast(sizerUnderMouse->GetParent(), wbGridBagSizerProxy) : (wbGridBagSizerProxy*) NULL;
        if (windowProxy && spacerProxy)
        {
            info->m_gbSizer = gbProxy;
            info->m_proxyUnderMouse = spacerProxy;
            info->m_parentWindowProxy = windowProxy;
            info->m_flags = wbHITTEST_SPACER;
            if (gbProxy)
                info->m_flags |= wbHITTEST_CHILD_OF_GRIDBAGSIZER;            
        }
        else if (windowProxy && sizerProxy)
        {
            info->m_gbSizer = gbProxy;
            info->m_proxyUnderMouse = sizerProxy;
            info->m_parentWindowProxy = windowProxy;
            info->m_flags = wbHITTEST_SIZER;
            if (gbProxy)
                info->m_flags |= wbHITTEST_CHILD_OF_GRIDBAGSIZER;            
        }
        else
        {
            info->m_flags = wbHITTEST_NONE;
        }

        {
            // See if we're clicking on a panel that contains a grid bag sizer proxy
            wbGridBagSizerProxy* gbProxy = GetGridBagSizerProxyForPanel(pos);
            if (gbProxy)
            {
                wxGBPosition gbPos = gbProxy->GetCellForPosition(pos, windowProxy->GetWindow());
                if (gbPos != wxGBPosition(-1,-1))
                {
                    info->m_pos = gbPos;
                    info->m_flags |= wbHITTEST_GRIDBAGCELL;

                    info->m_gbSizer = gbProxy;
                }
            }
        }
    }

    // If we've not found a proxy so far, it's just this window
    if (!info->m_proxyUnderMouse)
    {
        if (windowProxy)
        {
            info->m_proxyUnderMouse = windowProxy;
            if (info->m_proxyUnderMouse->GetParent())
                info->m_parentWindowProxy = GetAncestorContainerPanel(info->m_proxyUnderMouse->GetParent());
            
            info->m_flags = wbHITTEST_WINDOW;
        }
        else if (m_sizerProxy)
        {
            // If wxStaticBoxSizer
            info->m_proxyUnderMouse = m_sizerProxy;
            info->m_flags = wbHITTEST_SIZER;
        }
        else
        {
            info->m_flags = wbHITTEST_NONE;
        }
    }

    return info->m_flags;
}

#define wbUSE_NEWMOUSECODE 0

void wbProxyEvtHandler::OnMouseEvent(wxMouseEvent& event)
{
#if 0
    if (m_windowProxy && m_windowProxy->IsLive())
    {
        if (event.LeftDown() || /* event.LeftUp() || */ event.RightDown() || event.Dragging() || event.Moving() || event.Leaving() || event.Entering())
        {
            event.Skip();
            return;
        }
    }
#endif

#if 0 // def __WXDEBUG__
    wxString treeTitle = GetProxy()->GetTreeTitle();

    if (event.LeftDown())
    {
        wxLogDebug(wxT("LeftDown %s"), (const wxChar*) treeTitle);
    }                  
    else if (event.LeftUp())
    {
        wxLogDebug(wxT("LeftUp %s"), (const wxChar*) treeTitle);
    }
    else if (event.Dragging())
    {
        wxLogDebug(wxT("Dragging %s"), (const wxChar*) treeTitle);
    }
#endif

    if (event.LeftDown()
#ifdef __WXMAC__
        && !event.CmdDown()
#endif
        )
    {
        sm_dragMode = wxDRAG_MODE_NONE;
        sm_draggedWindow = NULL;

        wbHitTestInfo hitTestInfo;
        int flags = HitTest(event.GetPosition(), & hitTestInfo);

        if (flags & wbHITTEST_WINDOW)
        {
            if (hitTestInfo.m_gbSizer)
            {
                sm_currentGridBagSizer = hitTestInfo.m_gbSizer;
#if wbUSE_CONTROL_DRAGGING
                wxWindow* window = m_windowProxy->GetWindow();
                if (window)
                {
                    wxPoint eventPos = event.GetPosition();
                    
                    // Convert to parent coordinates
                    eventPos = window->ClientToScreen(eventPos);
                    eventPos = window->GetParent()->ScreenToClient(eventPos);
                    
                    sm_dragMode = wxDRAG_MODE_START_LEFT;
                    sm_dragStart = eventPos;
#if 1 // JUSTTESTING
                    window->CaptureMouse();
#endif
                    
                    wxPoint pos = window->GetPosition();
                    sm_dragOffset = pos - sm_dragStart;
                }
#endif
            }
        }
        else if (flags & wbHITTEST_SPACER)
        {
            wbSpacerProxy* spacerProxy = wxDynamicCast(hitTestInfo.m_proxyUnderMouse, wbSpacerProxy);
            sm_currentGridBagSizer = hitTestInfo.m_gbSizer;
            
            wxWindow* window = m_windowProxy->GetWindow();
            sm_draggedWindow = spacerProxy;
            
            sm_dragMode = wxDRAG_MODE_START_LEFT;
            sm_dragStart = event.GetPosition();
            
            window->CaptureMouse();
            
            wxPoint pos = spacerProxy->GetRect().GetPosition();
            sm_dragOffset = pos - sm_dragStart;
        }
        
        if ((flags & wbHITTEST_GRIDBAGCELL) && hitTestInfo.m_parentWindowProxy)
        {            
            sm_currentGridBagSizer = hitTestInfo.m_gbSizer;
            
            wxGBPosition gbPos = hitTestInfo.m_pos;
            
            if (gbPos != hitTestInfo.m_gbSizer->GetCurrentPosition())
            {
                hitTestInfo.m_gbSizer->SetCurrentPosition(gbPos, hitTestInfo.m_parentWindowProxy->GetWindow(), true);
            }
        }

        if (m_windowProxy && m_windowProxy->IsLive())
        {
            event.Skip();
        }
    }
    else if (event.Dragging())
    {
#if wbUSE_CONTROL_DRAGGING
        // wxLogDebug(wxString::Format(wxT("Dragging %d, %d"), event.GetPosition().x, event.GetPosition().y));

        if (m_windowProxy && sm_currentGridBagSizer)
        {
            wxWindow* window = m_windowProxy->GetWindow();
            if (window && (window->GetParent() || sm_draggedWindow))
            {
                wxPoint eventPos = event.GetPosition();

                if (sm_draggedWindow) // currently, sm_draggedWindow is only set to spacers
                {
                    // SPACERS
                }
                else
                {
                    // OTHER WINDOWS
                    // Convert to parent coordinates
                    eventPos = window->ClientToScreen(eventPos);
                    eventPos = window->GetParent()->ScreenToClient(eventPos);
                }

                if (sm_dragMode == wxDRAG_MODE_START_LEFT)
                {
                    int tolerance = 3;
                    if (abs(eventPos.x - sm_dragStart.x) > tolerance || abs(eventPos.y - sm_dragStart.y) > tolerance)
                    {
                        // wxLogDebug(wxT("Starting"));

                        sm_dragMode = wxDRAG_MODE_CONTINUE_LEFT;

                        wxPoint newPt = eventPos + sm_dragOffset;
                        DrawBoundingBox(newPt);
                        sm_dragLast = newPt;
                    }
                }
                else if (sm_dragMode == wxDRAG_MODE_CONTINUE_LEFT)
                {
                    // wxLogDebug(wxT("Continuing"));

                    wxPoint newPt = eventPos + sm_dragOffset;
                    DrawBoundingBox(sm_dragLast);
                    DrawBoundingBox(newPt);
                    sm_dragLast = newPt;
                }
            }
        }
        else
            event.Skip();
#endif
    }
    else if (event.LeftUp()
#ifdef __WXMAC__
        && !event.CmdDown()
#endif
        )
    {
        if (m_windowProxy)
        {
            // Not sure why event.Skip() isn't always called further down, but this does the trick
            if (m_windowProxy->IsLive())
                event.Skip();

            if (m_windowProxy->GetWindow() && (wxWindow::GetCapture() == m_windowProxy->GetWindow()))
                m_windowProxy->GetWindow()->ReleaseMouse();

            wbWindowProxy* panelProxy = GetAncestorContainerPanel();
            wxPoint panelEventPos = event.GetPosition();
            if (panelProxy != m_windowProxy && panelProxy && panelProxy->GetWindow() && m_windowProxy->GetWindow())
            {
                panelEventPos = m_windowProxy->GetWindow()->ClientToScreen(panelEventPos);
                panelEventPos = panelProxy->GetWindow()->ScreenToClient(panelEventPos);
            }

            if (sm_dragMode == wxDRAG_MODE_CONTINUE_LEFT)
            {
                // wxLogDebug(wxT("Finishing"));
                sm_dragMode = wxDRAG_MODE_NONE;

                DrawBoundingBox(sm_dragLast);

                wbGridBagSizerProxy* gbProxy = GetGridBagSizerProxyForPanel(panelEventPos);
                wxGridBagSizer* gridBagSizer = NULL;
                if (gbProxy)
                    gridBagSizer = wxDynamicCast(gbProxy->GetSizer(), wxGridBagSizer);

                // Drop the item
                if (gbProxy && gbProxy == sm_currentGridBagSizer && gridBagSizer)
                {
                    sm_currentGridBagSizer = NULL;

                    wxPoint eventPos = event.GetPosition();
                    wxWindow* parentWindow;
                    wxGBSizerItem* oldItem;
                    
                    // Only spacer currently uses sm_draggedWindow
                    if (sm_draggedWindow)
                    {
                        wbSpacerProxy* spacerProxy = wxDynamicCast(sm_draggedWindow, wbSpacerProxy);
                        wxASSERT( spacerProxy != NULL );

                        // If a spacer, the parent window is actually the window we're dragging on
                        parentWindow = m_windowProxy->GetWindow();
                        oldItem = (wxGBSizerItem*) spacerProxy->FindSizerItem();
                    }
                    else
                    {
                        // If a window, the parent window is the true parent window
                        parentWindow = m_windowProxy->GetWindow()->GetParent();

                        eventPos = event.GetPosition();
                        eventPos = m_windowProxy->GetWindow()->ClientToScreen(eventPos);
                        eventPos = m_windowProxy->GetWindow()->GetParent()->ScreenToClient(eventPos);
                        oldItem = gridBagSizer->FindItem(m_windowProxy->GetWindow());
                    }

                    // Now see if we can drop the item.

                    wxGBPosition gbPos = gbProxy->GetCellForPosition(eventPos, parentWindow);

                    if (oldItem && gbPos != wxGBPosition(-1, -1))
                    {
                        wxGBSizerItem* item = gridBagSizer->FindItemAtPosition(gbPos);
                        if (item && m_windowProxy->GetWindow() == item->GetWindow())
                        {
                            // Do nothing, same window
                        }
                        else if (!item && !gridBagSizer->CheckForIntersection(gbPos, oldItem->GetSpan(), oldItem))
                        {
                            wbProxy* p = sm_draggedWindow ? (wbProxy*) sm_draggedWindow : (wbProxy*) m_windowProxy;

                            wbProperties properties = p->GetProperties();
                            properties.SetProperty(wxT("Grid x"), (long) gbPos.GetCol());
                            properties.SetProperty(wxT("Grid y"), (long) gbPos.GetRow());

                            p->m_gridPosition = wxPoint(gbPos.GetCol(), gbPos.GetRow());

                            p->ApplyProperties(properties, wxT("Move Item"));
                            gbProxy->SetCurrentPosition(gbPos, panelProxy->GetWindow(), true);
                        }
                        else
                        {
                            wxMessageBox(_("Cannot move to this position."), _("Grid Bag Sizer Item Move"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());

                            sm_draggedWindow = NULL;
                            return;
                        }
#if 0
                        wxString str = wxString::Format(wxT("Dropped at row %d, col %d"), gbPos.GetRow(), gbPos.GetCol());
                        wxMessageBox(str);
#endif
                    }
                }
                sm_currentGridBagSizer = NULL;
                sm_draggedWindow = NULL;
            }
            else
            {
                sm_dragMode = wxDRAG_MODE_NONE;

                wbHitTestInfo hitTestInfo;
                int flags = HitTest(event.GetPosition(), & hitTestInfo);
                wxUnusedVar(flags);

                // Change the cell cursor position if necessary.
                wbGridBagSizerProxy* gbProxy = hitTestInfo.m_gbSizer;

                if (gbProxy && (hitTestInfo.m_flags & wbHITTEST_GRIDBAGCELL))
                {
                    if (hitTestInfo.m_pos != gbProxy->GetCurrentPosition())
                    {
                        gbProxy->SetCurrentPosition(hitTestInfo.m_pos, hitTestInfo.m_parentWindowProxy->GetWindow(), true);
                    }
                }

                wxWindow* oldWindow = m_windowProxy->GetWindow();
                // GetPertinentProxy gets the 'real' proxy in case we're looking at the
                // implementing proxy that's not really in the hierarchy and has no document.
                wbDialogDocument* thisDoc = wxDynamicCast(hitTestInfo.m_proxyUnderMouse->GetPertinentProxy()->GetDocument(), wbDialogDocument);
                wbDialogDocument* originalDoc = thisDoc;

                /* Should be done automatically by sizer hit testing */
#if 0
                if (panelProxy == m_windowProxy && gbProxy)
                {
                    // If we clicked on the background of a panel or dialog, select
                    // the grid bag sizer, and not the window
                    thisDoc = gbProxy->GetDocument();
                }
#endif

                if (thisDoc && thisDoc != pmGetProjectManager().GetSelectedDocument())
                {
                    wbDialogDocument* childDoc = thisDoc;
                    pmDocument* doc = childDoc->GetViewableDocument();
                    if (doc == childDoc)
                        childDoc = NULL;

					if (doc)
						pmGetProjectManager().ShowDocument(doc, true, childDoc);
                }

                // We may have recreated the window at this point,
                // so get the proxy again.
                if (thisDoc)
                {
                    wbWindowProxy* proxy = wxDynamicCast(originalDoc->GetProxy(), wbWindowProxy);
                    if (proxy)
                    {
                        // Don't set focus if is live, since this can mess up processing
                        if (proxy->GetWindow() && !proxy->IsLive())
                            proxy->GetWindow()->SetFocus();

                        // If the window has changed, we cannot allow
                        // event processing to continue
                        
                        // Allow the tabs (etc.) to still work
                        if (proxy->IsLive() && (oldWindow == proxy->GetWindow()))
                            event.Skip();
                        else
                            return;
                    }
                }
                else
                    event.Skip();
            }
        }
    }
    else if (event.LeftDClick())
    {
        if (m_windowProxy)
        {
            pmDocument* childDoc = m_windowProxy->GetDocument();
            if (childDoc)
            {
                wbDialogView* view = wxDynamicCast(childDoc->GetViewableDocument()->GetView(), wbDialogView);
                if (view)
                {                    
                    // Update the property editor view
                    view->GetDialogContainerWindow()->GetPropertyEditor()->EditDefaultProperty(m_windowProxy);
                }
            }
            else
                event.Skip();
        }
    }
    else if (event.RightUp())
    {
        wbHitTestInfo hitTestInfo;
        int flags = HitTest(event.GetPosition(), & hitTestInfo);
        wxUnusedVar(flags);

        // Change the cell cursor position if necessary.
        wbGridBagSizerProxy* gbProxy = hitTestInfo.m_gbSizer;
        
        if (gbProxy && (hitTestInfo.m_flags & wbHITTEST_GRIDBAGCELL))
        {
            if (hitTestInfo.m_pos != gbProxy->GetCurrentPosition())
            {
                gbProxy->SetCurrentPosition(hitTestInfo.m_pos, hitTestInfo.m_parentWindowProxy->GetWindow(), true);
            }
        }

        if (hitTestInfo.m_proxyUnderMouse)
        {            
            wbDialogDocument* thisDoc = wxDynamicCast(hitTestInfo.m_proxyUnderMouse->GetPertinentProxy()->GetDocument(), wbDialogDocument);
            
            if (thisDoc && thisDoc != pmGetProjectManager().GetSelectedDocument())
            {
                wbDialogDocument* childDoc = thisDoc;
                pmDocument* doc = childDoc->GetViewableDocument();
                if (doc == childDoc)
                    childDoc = NULL;
                
                pmGetProjectManager().ShowDocument(doc, true, childDoc);
            }
            
            if ((hitTestInfo.m_flags & wbHITTEST_WINDOW) || (hitTestInfo.m_flags & wbHITTEST_SIZER) || (hitTestInfo.m_flags & wbHITTEST_SPACER))
            {
                if (m_windowProxy)
                {
                    wxWindow* window = m_windowProxy->GetWindow();
                    if (window)
                    {
                        sm_sizerUnderMenu = hitTestInfo.m_gbSizer;
                        SetMenuTarget(hitTestInfo.m_proxyUnderMouse->GetPertinentProxy());
                        
                        int menuStyle = 0;
                        if (hitTestInfo.m_gbSizer)
                        {
                            menuStyle |= wbCONTEXT_MENU_GRIDBAGSIZER;
                            
                            // If right-clicking on an empty cell, we want to only do
                            // things relevant to an empty cell, such as pasting.
                            wbProxy* childItem = hitTestInfo.m_gbSizer->GetItemForCell(hitTestInfo.m_pos);
                            if (!childItem)
                                SetMenuTarget(NULL);
                        }
                        wxMenu* menu = CreateContextMenu(menuStyle);
                        window->GetParent()->PopupMenu(menu);
                    }
                }
            }
            else if (hitTestInfo.m_flags & wbHITTEST_GRIDBAGCELL)
            {
                // See if we're clicking on a panel that contains a grid bag sizer proxy
                wbGridBagSizerProxy* gbProxy = GetGridBagSizerProxyForPanel(event.GetPosition());
                if (gbProxy)
                {
                    wbProxy* childItem = hitTestInfo.m_gbSizer->GetItemForCell(hitTestInfo.m_pos);
                    sm_sizerUnderMenu = hitTestInfo.m_gbSizer;
                    SetMenuTarget(childItem);
                    
                    int flags = wbCONTEXT_MENU_GRIDBAGSIZER;
                    
                    wxMenu* menu = CreateContextMenu(flags);
                    m_windowProxy->GetWindow()->PopupMenu(menu);
                }
            }
        }
    }
    else
    {
#if 0 // !wbUSE_NEWMOUSECODE
        if (sm_dragMode == wxDRAG_MODE_NONE)
#endif
        // This line essential or we never release focus on multiline text control
        if (m_windowProxy && m_windowProxy->IsLive())
            event.Skip();
    }
}

/// OLD CODE
#if 0
void wbProxyEvtHandler::OnMouseEvent(wxMouseEvent& event)
{
#ifdef __WXDEBUG__
    wxString treeTitle = GetProxy()->GetTreeTitle();

    if (event.LeftDown())
    {
        wxLogDebug(wxT("LeftDown %s"), (const wxChar*) treeTitle);
    }                  
    else if (event.LeftUp())
    {
        wxLogDebug(wxT("LeftUp %s"), (const wxChar*) treeTitle);
    }
    else if (event.Dragging())
    {
        wxLogDebug(wxT("Dragging %s"), (const wxChar*) treeTitle);
    }
#endif

    // TODO: allow e.g. tabs to work on notebook, while also
    // allowing dragging. Could have LiveEditing
#if 0 // def __WXGTK__
    bool isGTKMultiLineCtrl = false;
    if (m_windowProxy && m_windowProxy->IsKindOf(CLASSINFO(wbTextCtrlProxy)) && ((wxTextCtrl*) m_windowProxy)->IsMultiLine())
        isGTKMultiLineCtrl = true;
#endif

    if (event.LeftDown())
    {
        sm_dragMode = wxDRAG_MODE_NONE;
        sm_draggedWindow = NULL;

        if (m_sizerProxy)
        {
            // Is this code ever executed?
            wbDialogDocument* thisDoc = wxDynamicCast(m_sizerProxy->GetDocument(), wbDialogDocument);
            wbDialogDocument* childDoc = thisDoc;
            pmDocument* doc = childDoc->GetViewableDocument();
            if (doc == childDoc)
                childDoc = NULL;
            pmGetProjectManager().ShowDocument(doc, true, childDoc);
            return;
        }

        if (m_windowProxy && GetGridBagSizerProxy())
        {
            // This branch is for a control on a panel that's associated
            // with a gridbag sizer, and not the container panel.

            sm_currentGridBagSizer = GetGridBagSizerProxy();

#if wbUSE_CONTROL_DRAGGING
            wxWindow* window = m_windowProxy->GetWindow();
            if (window)
            {
                wxPoint eventPos = event.GetPosition();

                // Convert to parent coordinates
                eventPos = window->ClientToScreen(eventPos);
                eventPos = window->GetParent()->ScreenToClient(eventPos);

                sm_dragMode = wxDRAG_MODE_START_LEFT;
                sm_dragStart = eventPos;

                window->CaptureMouse();

                wxPoint pos = window->GetPosition();
                sm_dragOffset = pos - sm_dragStart;
            }
#endif
        }
        else
        {
            // See if it's a spacer, i.e. we're clicking on the panel but it's where a spacer is.
            wbSpacerProxy* spacerProxy = wxDynamicCast(FindSizerUnderMouse(m_windowProxy, event.GetPosition()), wbSpacerProxy);

            // For now, only drag a spacer if it's the immediate parent.
            wbGridBagSizerProxy* gbProxy = spacerProxy ? wxDynamicCast(spacerProxy->GetParent(), wbGridBagSizerProxy) : (wbGridBagSizerProxy*) NULL;
            if (m_windowProxy && m_windowProxy->GetWindow() && spacerProxy && gbProxy)
            {
                sm_currentGridBagSizer = gbProxy;

                wxWindow* window = m_windowProxy->GetWindow();
                sm_draggedWindow = spacerProxy;

                sm_dragMode = wxDRAG_MODE_START_LEFT;
                sm_dragStart = event.GetPosition();

                window->CaptureMouse();

                wxPoint pos = spacerProxy->GetRect().GetPosition();
                sm_dragOffset = pos - sm_dragStart;
            }
            else
            {
                // See if we're clicking on a panel that contains a grid bag sizer proxy
                wbGridBagSizerProxy* gbProxy = GetGridBagSizerProxyForPanel(event.GetPosition());
                if (gbProxy)
                {
                    sm_currentGridBagSizer = gbProxy;
                    
                    wxPoint eventPos = event.GetPosition();
                    wxGBPosition gbPos = gbProxy->GetCellForPosition(eventPos, m_windowProxy->GetWindow());
                    
                    if (gbPos != gbProxy->GetCurrentPosition())
                    {
                        gbProxy->SetCurrentPosition(gbPos, m_windowProxy->GetWindow(), true);
                    }
                }
            }
        }
        if (m_windowProxy && m_windowProxy->IsLive())
        {
            event.Skip();
        }
    }
    else if (event.Dragging())
    {
#if wbUSE_CONTROL_DRAGGING
        // wxLogDebug(wxString::Format(wxT("Dragging %d, %d"), event.GetPosition().x, event.GetPosition().y));

        if (m_windowProxy && sm_currentGridBagSizer)
        {
            wxWindow* window = m_windowProxy->GetWindow();
            if (window && (window->GetParent() || sm_draggedWindow))
            {
                wxPoint eventPos = event.GetPosition();

                if (sm_draggedWindow) // currently, sm_draggedWindow is only set to spacers
                {
                    // SPACERS
                }
                else
                {
                    // OTHER WINDOWS
                    // Convert to parent coordinates
                    eventPos = window->ClientToScreen(eventPos);
                    eventPos = window->GetParent()->ScreenToClient(eventPos);
                }

                if (sm_dragMode == wxDRAG_MODE_START_LEFT)
                {
                    int tolerance = 3;
                    if (abs(eventPos.x - sm_dragStart.x) > tolerance || abs(eventPos.y - sm_dragStart.y) > tolerance)
                    {
                        // wxLogDebug(wxT("Starting"));

                        sm_dragMode = wxDRAG_MODE_CONTINUE_LEFT;

                        wxPoint newPt = eventPos + sm_dragOffset;
                        DrawBoundingBox(newPt);
                        sm_dragLast = newPt;
                    }
                }
                else if (sm_dragMode == wxDRAG_MODE_CONTINUE_LEFT)
                {
                    // wxLogDebug(wxT("Continuing"));

                    wxPoint newPt = eventPos + sm_dragOffset;
                    DrawBoundingBox(sm_dragLast);
                    DrawBoundingBox(newPt);
                    sm_dragLast = newPt;
                }
            }
        }
#endif
    }
    else
    if (event.LeftUp())
    {
        if (m_windowProxy)
        {
            if (m_windowProxy->GetWindow() && (wxWindow::GetCapture() == m_windowProxy->GetWindow()))
                m_windowProxy->GetWindow()->ReleaseMouse();

            wbWindowProxy* panelProxy = GetAncestorContainerPanel();
            wxPoint panelEventPos = event.GetPosition();
            if (panelProxy != m_windowProxy)
            {
                panelEventPos = m_windowProxy->GetWindow()->ClientToScreen(panelEventPos);
                panelEventPos = panelProxy->GetWindow()->ScreenToClient(panelEventPos);
            }

            if (sm_dragMode == wxDRAG_MODE_CONTINUE_LEFT)
            {
                // wxLogDebug(wxT("Finishing"));
                sm_dragMode = wxDRAG_MODE_NONE;

                DrawBoundingBox(sm_dragLast);

                wbGridBagSizerProxy* gbProxy = GetGridBagSizerProxyForPanel(panelEventPos);
                wxGridBagSizer* gridBagSizer = NULL;
                if (gbProxy)
                    gridBagSizer = wxDynamicCast(gbProxy->GetSizer(), wxGridBagSizer);

                // Drop the item
                if (gbProxy && gbProxy == sm_currentGridBagSizer && gridBagSizer)
                {
                    sm_currentGridBagSizer = NULL;

                    wxPoint eventPos = event.GetPosition();
                    wxWindow* parentWindow;
                    wxGBSizerItem* oldItem;

                    
                    // Only spacer currently uses sm_draggedWindow
                    if (sm_draggedWindow)
                    {
                        wbSpacerProxy* spacerProxy = wxDynamicCast(sm_draggedWindow, wbSpacerProxy);
                        wxASSERT( spacerProxy != NULL );

                        // If a spacer, the parent window is actually the window we're dragging on
                        parentWindow = m_windowProxy->GetWindow();
                        oldItem = (wxGBSizerItem*) spacerProxy->FindSizerItem();
                    }
                    else
                    {
                        // If a window, the parent window is the true parent window
                        parentWindow = m_windowProxy->GetWindow()->GetParent();

                        eventPos = event.GetPosition();
                        eventPos = m_windowProxy->GetWindow()->ClientToScreen(eventPos);
                        eventPos = m_windowProxy->GetWindow()->GetParent()->ScreenToClient(eventPos);
                        oldItem = gridBagSizer->FindItem(m_windowProxy->GetWindow());
                    }

                    // Now see if we can drop the item.

                    wxGBPosition gbPos = gbProxy->GetCellForPosition(eventPos, parentWindow);

                    if (oldItem && gbPos != wxGBPosition(-1, -1))
                    {
                        wxGBSizerItem* item = gridBagSizer->FindItemAtPosition(gbPos);
                        if (item && m_windowProxy->GetWindow() == item->GetWindow())
                        {
                            // Do nothing, same window
                        }
                        else if (!item && !gridBagSizer->CheckForIntersection(gbPos, oldItem->GetSpan(), oldItem))
                        {
                            wbProxy* p = sm_draggedWindow ? (wbProxy*) sm_draggedWindow : (wbProxy*) m_windowProxy;

                            wbProperties properties = p->GetProperties();
                            properties.SetProperty(wxT("Grid x"), (long) gbPos.GetCol());
                            properties.SetProperty(wxT("Grid y"), (long) gbPos.GetRow());

                            p->m_gridPosition = wxPoint(gbPos.GetCol(), gbPos.GetRow());

                            p->ApplyProperties(properties, wxT("Move Item"));
                            gbProxy->SetCurrentPosition(gbPos, panelProxy->GetWindow(), true);
                        }
                        else
                        {
                            wxMessageBox(_("Cannot move to this position."), _("Grid Bag Sizer Item Move"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());

                            sm_draggedWindow = NULL;
                            return;
                        }
#if 0
                        wxString str = wxString::Format(wxT("Dropped at row %d, col %d"), gbPos.GetRow(), gbPos.GetCol());
                        wxMessageBox(str);
#endif
                    }
                }
                sm_currentGridBagSizer = NULL;
                sm_draggedWindow = NULL;
            }
            else
            {
                sm_dragMode = wxDRAG_MODE_NONE;

                // Change the cell cursor position if necessary.
                wbGridBagSizerProxy* gbProxy = GetGridBagSizerProxyForPanel(panelEventPos);

                if (gbProxy)
                {
                    // We need to unscroll the event pos w.r.t. panelProxy. How
                    // do we do that? In fact any hit-test is going to have to take
                    // scrolling into account. What about a scrolled window inside a scrolled
                    // window?
                    wxGBPosition gbPos = gbProxy->GetCellForPosition(panelEventPos, panelProxy->GetWindow());

                    if (gbPos != gbProxy->GetCurrentPosition())
                    {
                        gbProxy->SetCurrentPosition(gbPos, panelProxy->GetWindow(), true);
                    }
                }

                wxWindow* oldWindow = m_windowProxy->GetWindow();
                wbDialogDocument* thisDoc = wxDynamicCast(m_windowProxy->GetDocument(), wbDialogDocument);
                wbDialogDocument* originalDoc = thisDoc;

                // At this point, do a hit-test for a sizer or spacer within
                // this window, and set to thisDoc if found.
                wbProxy* sizerProxyUnderMouse = FindSizerUnderMouse(m_windowProxy, panelEventPos);
                if (sizerProxyUnderMouse)
                    thisDoc = sizerProxyUnderMouse->GetDocument();
                else if (panelProxy == m_windowProxy && gbProxy)
                {
                    // If we clicked on the background of a panel or dialog, select
                    // the grid bag sizer, and not the window
                    thisDoc = gbProxy->GetDocument();
                }

                if (thisDoc && thisDoc != pmGetProjectManager().GetSelectedDocument())
                {
                    wbDialogDocument* childDoc = thisDoc;
                    pmDocument* doc = childDoc->GetViewableDocument();
                    if (doc == childDoc)
                        childDoc = NULL;

                    wbNotebookProxy* nb = wxDynamicCast(m_windowProxy, wbNotebookProxy);

                    // Check if we're on a tab. TODO: delegate to wbProxy, so we can
                    // do this for all book controls.
                    if (nb)
                    {
                        wxNotebook* nbWindow = wxDynamicCast(nb->GetWindow(), wxNotebook);
                        if (nbWindow)
                        {
                            long flags = 0;
                            int tab = nbWindow->HitTest(event.GetPosition(), & flags);
                            if (flags != wxNB_HITTEST_NOWHERE)
                            {
                                if (tab < (int) m_windowProxy->GetChildren().GetCount())
                                {
                                    wxObjectList::compatibility_iterator node = m_windowProxy->GetChildren().Item(tab);
                                    if (node)
                                    {
                                        wbProxy* childProxy = (wbProxy*) node->GetData();
                                        childDoc = childProxy->GetDocument();
                                    }
                                }
                            }
                        }
                    }

                    wbPropertySheetDialogProxy* propSheet = wxDynamicCast(m_windowProxy, wbPropertySheetDialogProxy);

                    // Check if we're on a tab. TODO: delegate to wbProxy, so we can
                    // do this for all book controls.
                    if (propSheet)
                    {
                        wxBookCtrlBase* bookCtrl = propSheet->GetBookCtrl();
                        if (bookCtrl)
                        {
                            long flags = 0;
                            int tab = bookCtrl->HitTest(event.GetPosition(), & flags);
                            if (flags != wxNB_HITTEST_NOWHERE)
                            {
                                if (tab < (int) m_windowProxy->GetChildren().GetCount())
                                {
                                    wxObjectList::compatibility_iterator node = m_windowProxy->GetChildren().Item(tab);
                                    if (node)
                                    {
                                        wbProxy* childProxy = (wbProxy*) node->GetData();
                                        childDoc = childProxy->GetDocument();
                                    }
                                }
                            }
                        }
                    }

                    pmGetProjectManager().ShowDocument(doc, true, childDoc);
                }

                // We may have recreated the window at this point,
                // so get the proxy again.
                if (thisDoc)
                {
                    wbWindowProxy* proxy = wxDynamicCast(originalDoc->GetProxy(), wbWindowProxy);
                    if (proxy)
                    {
                        if (proxy->GetWindow())
                            proxy->GetWindow()->SetFocus();

                        // If the window has changed, we cannot allow
                        // event processing to continue
                        
                        // Allow the tabs (etc.) to still work
                        if (proxy->IsLive() && (oldWindow == proxy->GetWindow()))
                            event.Skip();
                        else
                            return;
                    }
                }
                else
                    event.Skip();
            }
        }
    }
    else if (event.LeftDClick())
    {
        if (m_windowProxy)
        {
            pmDocument* childDoc = m_windowProxy->GetDocument();
            if (childDoc)
            {
                wbDialogView* view = wxDynamicCast(childDoc->GetViewableDocument()->GetView(), wbDialogView);
                if (view)
                {                    
                    // Update the property editor view
                    view->GetDialogContainerWindow()->GetPropertyEditor()->EditDefaultProperty(m_windowProxy);
                }
            }
            else
                event.Skip();
        }
    }
    else if (event.RightUp())
    {
        if (m_windowProxy && GetGridBagSizerProxy())
        {
            wxWindow* window = m_windowProxy->GetWindow();
            if (window)
            {
                wxPoint eventPos = event.GetPosition();

                // Convert to parent coordinates
                eventPos = window->ClientToScreen(eventPos);
                eventPos = window->GetParent()->ScreenToClient(eventPos);

                wbGridBagSizerProxy* gbProxy = GetGridBagSizerProxy();

                wxGBPosition gbPos = gbProxy->GetCellForPosition(eventPos, window->GetParent());
                if (gbPos != gbProxy->GetCurrentPosition())
                {
                    gbProxy->SetCurrentPosition(gbPos, window->GetParent(), true);
                }

                sm_sizerUnderMenu = gbProxy;
                SetMenuTarget(m_windowProxy);
                wxMenu* menu = CreateContextMenu(wbCONTEXT_MENU_GRIDBAGSIZER);
                window->GetParent()->PopupMenu(menu);
            }
        }
        else if (m_windowProxy)
        {
            // See if we're clicking on a panel that contains a grid bag sizer proxy
            wbGridBagSizerProxy* gbProxy = GetGridBagSizerProxyForPanel(event.GetPosition());
            if (gbProxy)
            {
                wxPoint eventPos = event.GetPosition();
                wxGBPosition gbPos = gbProxy->GetCellForPosition(eventPos, m_windowProxy->GetWindow());                
                if (gbPos != gbProxy->GetCurrentPosition())
                {
                    gbProxy->SetCurrentPosition(gbPos, m_windowProxy->GetWindow(), true);
                }

                wbProxy* childItem = gbProxy->GetItemForCell(gbPos);
                sm_sizerUnderMenu = gbProxy;
                SetMenuTarget(childItem);

                int flags = wbCONTEXT_MENU_GRIDBAGSIZER;
//                if (!childItem)
//                    flags |= wbCONTEXT_MENU_EMPTY_CELL;

                wxMenu* menu = CreateContextMenu(flags);
                m_windowProxy->GetWindow()->PopupMenu(menu);
            }
            else
            {
                // At this point, do a hit-test for a sizer or spacer within
                // this window, and set to thisDoc if found.
                wbProxy* sizerProxyUnderMouse = FindSizerUnderMouse(m_windowProxy, event.GetPosition());
                if (sizerProxyUnderMouse)
                {
                    wxMenu* menu = CreateContextMenu(0);
                    SetMenuTarget(sizerProxyUnderMouse);
                    
                    m_windowProxy->GetWindow()->PopupMenu(menu);
                }
                else
                {
                    wbWindowProxy* containerProxy = GetAncestorContainerPanel();
                    if (containerProxy)
                    {
                        wxMenu* menu = CreateContextMenu(0);
                        SetMenuTarget(m_windowProxy);
                        
                        m_windowProxy->GetWindow()->PopupMenu(menu);
                    }
                }
            }
        }
    }
    else
        if (sm_dragMode == wxDRAG_MODE_NONE)
        // This line essential or we never release focus on multiline text control
        if (m_windowProxy && m_windowProxy->IsLive())
            event.Skip();
}
#endif

void wbProxyEvtHandler::OnCharEvent(wxKeyEvent& event)
{
    // TODO: move the grid bag sizer cursor
#if wbUSE_GRID_BAG_SIZER
    // If we clicked on the background of a panel or dialog, select
    // the grid bag sizer, and not the window
    if (m_windowProxy && m_windowProxy->GetWindow())
    {
        wbGridBagSizerProxy* gbProxyPanel = GetGridBagSizerProxyForPanel(wxDefaultPosition);
        if (gbProxyPanel)
        {
            MoveCursor(event.GetKeyCode(), gbProxyPanel, m_windowProxy->GetWindow());
            return;
        }
    }
#endif

    event.Skip();
}

wxMenu* wbProxyEvtHandler::CreateContextMenu(int flags)
{
    if (sm_menu)
    {
        delete sm_menu;
        sm_menu = NULL;
    }

    sm_menu = new wxMenu;
    wxMenu* menu = sm_menu;

    if (1) // (flags & wbCONTEXT_MENU_EMPTY_CELL) == 0)
    {
        menu->Append(wbID_ADD_ELEMENT, wxString(_("Add &Element...")));
        menu->AppendSeparator();

        // Crashes when a window is deleted from within a mouse operation eminating from that
        // window, so only allow project outline commands for delete operations.
#if !wxOSX_USE_COCOA
        menu->Append(wbID_CONTEXT_MENU_CUT, _("Cu&t"));
#endif

        menu->Append(wbID_CONTEXT_MENU_COPY, _("&Copy"));
        menu->AppendSeparator();
        menu->Append(wbID_CONTEXT_MENU_PASTE, _("&Paste"));

        menu->Append(pmID_TREE_PASTE_BEFORE, _("Paste &Before This Document"));
        menu->Append(pmID_TREE_PASTE_AFTER, _("Paste &After This Document"));
        menu->Append(pmID_TREE_PASTE_AS_CHILD, _("Paste As &Child of This Document"));
#if !wxOSX_USE_COCOA
        menu->AppendSeparator();

        menu->Append(wbID_CONTEXT_MENU_DELETE, _("&Delete"));
#endif
    }
    if ((flags & wbCONTEXT_MENU_GRIDBAGSIZER) != 0)
    {
        menu->AppendSeparator();
        menu->Append(wbID_CONTEXT_MENU_SPAN_X_INC, _("Increase Span Width"));
        menu->Append(wbID_CONTEXT_MENU_SPAN_X_DEC, _("Decrease Span Width"));
        menu->Append(wbID_CONTEXT_MENU_SPAN_Y_INC, _("Increase Span Height"));
        menu->Append(wbID_CONTEXT_MENU_SPAN_Y_DEC, _("Decrease Span Height"));
        menu->AppendSeparator();

        wxMenu* insertMenu = new wxMenu;
        wxMenu* deleteMenu = new wxMenu;
        insertMenu->Append(wbID_CONTEXT_MENU_INSERT_COLUMN, _("Insert Column"));
        insertMenu->Append(wbID_CONTEXT_MENU_INSERT_ROW, _("Insert Row"));
        insertMenu->Append(wbID_CONTEXT_MENU_INSERT_CELL_IN_COL, _("Insert Cell in Column"));
        insertMenu->Append(wbID_CONTEXT_MENU_INSERT_CELL_IN_ROW, _("Insert Cell in Row"));
        menu->Append(wbID_CONTEXT_MENU_INSERT_SUBMENU, _("Insert"), insertMenu);

        deleteMenu->Append(wbID_CONTEXT_MENU_DELETE_COLUMN, _("Delete Column"));
        deleteMenu->Append(wbID_CONTEXT_MENU_DELETE_ROW, _("Delete Row"));
        deleteMenu->Append(wbID_CONTEXT_MENU_DELETE_CELL_IN_COL, _("Delete Cell in Column"));
        deleteMenu->Append(wbID_CONTEXT_MENU_DELETE_CELL_IN_ROW, _("Delete Cell in Row"));
        menu->Append(wbID_CONTEXT_MENU_DELETE_SUBMENU, _("Delete"), deleteMenu);
    }
    return menu;
}

void wbProxyEvtHandler::OnContextCopy(wxCommandEvent& event)
{
    if (GetMenuTarget())
    {
        wbDialogControlDocument* doc = wxDynamicCast(GetMenuTarget()->GetDocument(), wbDialogControlDocument);
        if (!doc)
            return;
        
        pmGetProjectManager().CopyNote(doc);
    }
}

void wbProxyEvtHandler::OnContextCut(wxCommandEvent& event)
{
    if (GetMenuTarget())
    {
        wbDialogControlDocument* doc = wxDynamicCast(GetMenuTarget()->GetDocument(), wbDialogControlDocument);
        if (!doc)
            return;
        
        pmGetProjectManager().CutNote(doc);
    }
}

void wbProxyEvtHandler::OnContextPaste(wxCommandEvent& event)
{
#if wbUSE_GRID_BAG_SIZER
    if (!GetMenuTarget())
    {
        wbGridBagSizerProxy* proxy = GetGridBagSizerProxyForPanel(wxDefaultPosition);

        if (proxy)
        {
            wbProxyTakeEditorValues takeValues;
            pmGetProjectManager().PasteNote(proxy->GetDocument(), NULL);
        }
    }
#endif
}

void wbProxyEvtHandler::OnContextDelete(wxCommandEvent& event)
{
    if (GetMenuTarget())
    {
        wbDialogControlDocument* doc = wxDynamicCast(GetMenuTarget()->GetDocument(), wbDialogControlDocument);
        if (!doc)
            return;
        
        wbDialogDocument* parentDoc = wxDynamicCast(doc->GetViewableDocument(), wbDialogDocument);
        wxASSERT (parentDoc != NULL);
        
        if (!parentDoc)
            return;

        wbDialogView* view = wxDynamicCast(parentDoc->GetView(), wbDialogView);
        if (view)
            view->ClosePropertyEditorControls();
        
        parentDoc->DeleteElement(doc);
    }
}

void wbProxyEvtHandler::OnContextMove(wxCommandEvent& event)
{
}

void wbProxyEvtHandler::OnContextSpanXInc(wxCommandEvent& event)
{
#if wbUSE_GRID_BAG_SIZER
    wbGridBagSizerProxy* proxy = wxDynamicCast(sm_sizerUnderMenu, wbGridBagSizerProxy);
    if (!proxy)
        proxy = GetGridBagSizerProxy();

    if (proxy)
    {
        wxGBPosition pos = proxy->GetCurrentPosition();

        if (pos != wxGBPosition(-1, -1))
        {
            wbProxy* item = proxy->GetItemForCell(pos);

            if (item)
            {
                wbProperties properties = item->GetProperties();

                long spanX = properties.FindPropertyValueLong(wxT("Span x"));
                spanX ++;
                properties.SetProperty(wxT("Span x"), (long) (spanX));

                item->m_gridSpan = wxSize(spanX, m_windowProxy->m_gridSpan.y);
                item->ApplyProperties(properties, wxT("Increment Span Width"));
            }
        }
    }
#endif
}

void wbProxyEvtHandler::OnContextSpanXDec(wxCommandEvent& event)
{
#if wbUSE_GRID_BAG_SIZER
    wbGridBagSizerProxy* proxy = wxDynamicCast(sm_sizerUnderMenu, wbGridBagSizerProxy);
    if (!proxy)
        proxy = GetGridBagSizerProxy();

    if (proxy)
    {
        wxGBPosition pos = proxy->GetCurrentPosition();

        if (pos != wxGBPosition(-1, -1))
        {
            wbProxy* item = proxy->GetItemForCell(pos);

            if (item)
            {
                wbProperties properties = item->GetProperties();

                long spanX = properties.FindPropertyValueLong(wxT("Span x"));
                if (spanX > 1)
                {
                    spanX --;
                    properties.SetProperty(wxT("Span x"), (long) (spanX));
                    
                    item->m_gridSpan = wxSize(spanX, m_windowProxy->m_gridSpan.y);
                    item->ApplyProperties(properties, wxT("Decrement Span Width"));
                }
            }
        }
    }
#endif
}

void wbProxyEvtHandler::OnContextSpanYInc(wxCommandEvent& event)
{
#if wbUSE_GRID_BAG_SIZER
    wbGridBagSizerProxy* proxy = wxDynamicCast(sm_sizerUnderMenu, wbGridBagSizerProxy);
    if (!proxy)
        proxy = GetGridBagSizerProxy();

    if (proxy)
    {
        wxGBPosition pos = proxy->GetCurrentPosition();

        if (pos != wxGBPosition(-1, -1))
        {
            wbProxy* item = proxy->GetItemForCell(pos);

            if (item)
            {
                wbProperties properties = item->GetProperties();

                long spanY = properties.FindPropertyValueLong(wxT("Span y"));
                spanY ++;
                properties.SetProperty(wxT("Span y"), (long) (spanY));

                item->m_gridSpan = wxSize(m_windowProxy->m_gridSpan.x, spanY);
                item->ApplyProperties(properties, wxT("Increment Span Height"));
            }
        }
    }
#endif
}

void wbProxyEvtHandler::OnContextSpanYDec(wxCommandEvent& event)
{
#if wbUSE_GRID_BAG_SIZER
    wbGridBagSizerProxy* proxy = wxDynamicCast(sm_sizerUnderMenu, wbGridBagSizerProxy);
    if (!proxy)
        proxy = GetGridBagSizerProxy();

    if (proxy)
    {
        wxGBPosition pos = proxy->GetCurrentPosition();

        if (pos != wxGBPosition(-1, -1))
        {
            wbProxy* item = proxy->GetItemForCell(pos);

            if (item)
            {
                wbProperties properties = item->GetProperties();

                long spanY = properties.FindPropertyValueLong(wxT("Span y"));
                if (spanY > 1)
                {
                    spanY --;
                    properties.SetProperty(wxT("Span y"), (long) (spanY));
                    
                    item->m_gridSpan = wxSize(m_windowProxy->m_gridSpan.x, spanY);
                    item->ApplyProperties(properties, wxT("Decrement Span Height"));
                }
            }
        }
    }
#endif
}

bool wbProxyEvtHandler::AddDeleteRowCol(int incRow, int incCol, bool cellOnly)
{
#if wbUSE_GRID_BAG_SIZER
    wbGridBagSizerProxy* proxy = wxDynamicCast(sm_sizerUnderMenu, wbGridBagSizerProxy);
    if (!proxy)
        proxy = GetGridBagSizerProxy();

    if (proxy)
    {
        wbDialogDocument* topDoc = wxDynamicCast(proxy->GetDocument()->GetViewableDocument(), wbDialogDocument);
        wxGBPosition pos = proxy->GetCurrentPosition();

/*
We need to iterate through rows and columns so we know
if there are spaces to put the items in.
If we're deleting a row or column, and there are elements in
this position, don't move the item. This may affect other
items in the same column or row.
*/
        if (pos != wxGBPosition(-1, -1))
        {
            wxSize rowsCols = proxy->GetRowColCount();

            bool direction = true; // forward
            bool isRow = (incRow != 0);

            if (isRow)
                direction = (incRow > 0);
            else
                direction = (incCol > 0);

            // start/end for iterating through rows or columns to move up or down
            int startPos = 0, endPos = 0, inc = 0;

            // start/end for iterating across rows or columns depending on whether
            // moving just in one column, or in one row
            int startPosRange = 0, endPosRange = 0;

            wxString cmdName;
            if (isRow)
            {
                if (direction)
                {
                    cmdName = wxT("Insert row");
                    inc = -1;
                    startPos = rowsCols.y;
                    endPos = pos.GetRow();
                }
                else
                {
                    // Deleting: start from row+1 moving up
                    cmdName = wxT("Delete row");
                    startPos = pos.GetRow()+1;
                    endPos = rowsCols.y-1;
                    inc = 1;
                }

                startPosRange = 0;
                endPosRange = rowsCols.x-1;
                if (cellOnly)
                {
                    startPosRange = endPosRange = pos.GetCol();
                }
            }
            else
            {
                if (direction)
                {
                    cmdName = wxT("Insert column");
                    startPos = rowsCols.x;
                    endPos = pos.GetCol();
                    inc = -1;
                }
                else
                {
                    cmdName = wxT("Delete column");
                    startPos = pos.GetCol()+1;
                    endPos = rowsCols.x-1;
                    inc = 1;
                }

                startPosRange = 0;
                endPosRange = rowsCols.y-1;
                if (cellOnly)
                {
                    startPosRange = endPosRange = pos.GetRow();
                }
            }

            wbDialogCommand* cmd = new wbDialogCommand(cmdName);

            // First delete any items at this column or row, if deleting.
            if (inc > 0)
            {
                if (cellOnly)
                {
                    wbProxy* child = proxy->GetItemForCell(pos);
                    if (child)
                    {
                        cmd->AddAction(new wbDialogAction(wbCMD_DELETE, topDoc, child->GetDocument(), (wbDialogDocument*) NULL));
                    }                        
                }
                else
                {
                    int j;
                    int from = isRow ? pos.GetRow() : pos.GetCol();
                    int maxInRowOrCol = isRow ? rowsCols.x : rowsCols.y;
                    
                    for (j = from; j < startPos; j++)
                    {
                        // Delete any item in this row or column
                        int i;
                        for (i = 0; i < maxInRowOrCol; i++)
                        {
                            wxGBPosition pos2;
                            if (isRow)
                                pos2 = wxGBPosition(j, i);
                            else
                                pos2 = wxGBPosition(i, j);
                            
                            wbProxy* child = proxy->GetItemForCell(pos2);
                            if (child)
                            {
                                cmd->AddAction(new wbDialogAction(wbCMD_DELETE, topDoc, child->GetDocument(), (wbDialogDocument*) NULL));
                            }                        
                        }
                    }
                }
            }            

            // Iterate along the columns (if inserting a row) or along the rows
            // (if inserting a column)
            int j;
            for (j = startPosRange; j <= endPosRange; j++)
            {
                // This does one column or row                
                int i;
                for (i = startPos; ((inc > 0) ? (i <= endPos) : (endPos <= i)); i += inc)
                {
                    int row, col;
                    
                    if (isRow)
                    {
                        row = i;
                        col = j;
                    }
                    else
                    {
                        row = j;
                        col = i;
                    }
                    
                    wbProxy* child = proxy->GetItemForCell(wxGBPosition(row, col));
                    if (child)
                    {
                        row += incRow;
                        col += incCol;
                        
                        wbProperties* properties = new wbProperties(child->GetProperties());
                        properties->SetProperty(wxT("Grid x"), (long) col);
                        properties->SetProperty(wxT("Grid y"), (long) row);
                        
                        cmd->AddAction(new wbDialogAction(wbCMD_APPLY_PROPERTY, topDoc, child->GetDocument(), properties));
                    }
                }
            }

            if (cmd->GetActions().GetCount() > 0)
            {
                if (topDoc->GetCommandProcessor())
                {
                    topDoc->GetCommandProcessor()->Submit(cmd);
                    return true;
                }
            }
            else
                delete cmd;
        }
    }
    return false;
#else
    return false;
#endif
}

void wbProxyEvtHandler::OnContextInsertColumn(wxCommandEvent& event)
{
    AddDeleteRowCol(0, 1, false /* not just the cell */);
}

void wbProxyEvtHandler::OnContextDeleteColumn(wxCommandEvent& event)
{
    AddDeleteRowCol(0, -1, false /* not just the cell */);
}

void wbProxyEvtHandler::OnContextInsertRow(wxCommandEvent& event)
{
    AddDeleteRowCol(1, 0, false /* not just the cell */);
}

void wbProxyEvtHandler::OnContextDeleteRow(wxCommandEvent& event)
{
    AddDeleteRowCol(-1, 0, false /* not just the cell */);
}

void wbProxyEvtHandler::OnContextInsertInColumn(wxCommandEvent& event)
{
    AddDeleteRowCol(1, 0, true /* just the cell */);
}

void wbProxyEvtHandler::OnContextInsertInRow(wxCommandEvent& event)
{
    AddDeleteRowCol(0, 1, true /* just the cell */);
}

void wbProxyEvtHandler::OnContextDeleteInColumn(wxCommandEvent& event)
{
    AddDeleteRowCol(-1, 0, true /* just the cell */);
}

void wbProxyEvtHandler::OnContextDeleteInRow(wxCommandEvent& event)
{
    AddDeleteRowCol(0, -1, true /* just the cell */);
}

void wbProxyEvtHandler::OnUpdateContextInsertInColumn(wxUpdateUIEvent& event)
{
}

void wbProxyEvtHandler::OnUpdateContextInsertInRow(wxUpdateUIEvent& event)
{
}

void wbProxyEvtHandler::OnUpdateContextDeleteInColumn(wxUpdateUIEvent& event)
{
}

void wbProxyEvtHandler::OnUpdateContextDeleteInRow(wxUpdateUIEvent& event)
{
}

void wbProxyEvtHandler::OnContextInsertElement(wxCommandEvent& event)
{
}

void wbProxyEvtHandler::OnUpdateContextCopy(wxUpdateUIEvent& event)
{
    event.Enable( GetMenuTarget() && pmGetProjectManager().CanCopyNote(GetMenuTarget()->GetDocument()) );
}

void wbProxyEvtHandler::OnUpdateContextCut(wxUpdateUIEvent& event)
{
    event.Enable( GetMenuTarget() && pmGetProjectManager().CanCutNote(GetMenuTarget()->GetDocument()) );
}

void wbProxyEvtHandler::OnUpdateContextPaste(wxUpdateUIEvent& event)
{
    event.Enable( !GetMenuTarget() && pmGetProjectManager().CanPasteNewNote(NULL) );
}

void wbProxyEvtHandler::OnUpdateContextDelete(wxUpdateUIEvent& event)
{
    if (!GetMenuTarget())
    {
        event.Enable(false);
        return;
    }

    wbDialogControlDocument* doc = wxDynamicCast(GetMenuTarget()->GetDocument(), wbDialogControlDocument);
    if (!doc)
    {
        event.Enable(false);
        return;
    }

    wbDialogDocument* parentDoc = wxDynamicCast(doc->GetViewableDocument(), wbDialogDocument);
    wxASSERT (parentDoc != NULL);

    if (!parentDoc)
    {
        event.Enable(false);
        return;
    }

    event.Enable(parentDoc->CanDeleteElement(doc));
}

void wbProxyEvtHandler::OnUpdateContextMove(wxUpdateUIEvent& event)
{
}

bool wbProxyEvtHandler::HasElementAtMenuPosition()
{
#if wbUSE_GRID_BAG_SIZER
    wbGridBagSizerProxy* proxy = wxDynamicCast(sm_sizerUnderMenu, wbGridBagSizerProxy);
    if (!proxy)
        proxy = GetGridBagSizerProxy();

    if (proxy)
    {
        wxGBPosition pos = proxy->GetCurrentPosition();

        if (pos != wxGBPosition(-1, -1))
        {
            wbProxy* item = proxy->GetItemForCell(pos);
            return item != NULL;
        }
    }
    return false;
#else
    return false;
#endif
}

void wbProxyEvtHandler::OnUpdateContextSpanXInc(wxUpdateUIEvent& event)
{
    event.Enable(HasElementAtMenuPosition());
}

void wbProxyEvtHandler::OnUpdateContextSpanXDec(wxUpdateUIEvent& event)
{
    event.Enable(HasElementAtMenuPosition());
}

void wbProxyEvtHandler::OnUpdateContextSpanYInc(wxUpdateUIEvent& event)
{
    event.Enable(HasElementAtMenuPosition());
}

void wbProxyEvtHandler::OnUpdateContextSpanYDec(wxUpdateUIEvent& event)
{
    event.Enable(HasElementAtMenuPosition());
}

void wbProxyEvtHandler::OnUpdateContextInsertColumn(wxUpdateUIEvent& event)
{
}

void wbProxyEvtHandler::OnUpdateContextInsertRow(wxUpdateUIEvent& event)
{
}

void wbProxyEvtHandler::OnUpdateContextDeleteColumn(wxUpdateUIEvent& event)
{
}

void wbProxyEvtHandler::OnUpdateContextDeleteRow(wxUpdateUIEvent& event)
{
}

void wbProxyEvtHandler::OnUpdateContextInsertElement(wxUpdateUIEvent& event)
{
    event.Enable(!HasElementAtMenuPosition());
}

// No, let's do this in the mouse handler instead
#if 0
void wbProxyEvtHandler::OnSelectTab(wxNotebookEvent& event)
{
    static bool s_inSelectTab = false;
    if (s_inSelectTab)
        return;

    s_inSelectTab = true;
    // TODO: what if we're deleting stuff? don't want to show documents then
    if (m_windowProxy)
    {
        wxNotebook* nb = wxDynamicCast(m_windowProxy->GetWindow(), wxNotebook);

        if (nb && (nb->GetId() == event.GetId()))
        {
            int sel = event.GetSelection();
            if (sel < (int) m_windowProxy->GetChildren().GetCount())
            {
                wxObjectList::compatibility_iterator node = m_windowProxy->GetChildren().Item(sel);
                if (node)
                {
                    wbProxy* childProxy = (wbProxy*) node->GetData();

                    pmDocument* doc = childProxy->GetDocument()->GetViewableDocument();
                    pmGetProjectManager().ShowDocument(doc, true, childProxy->GetDocument());
                }
            }
        }
    }
    s_inSelectTab = false;
    event.Skip();
}
#endif

/*!
 * Live prototype handler
 */

IMPLEMENT_CLASS(wbPrototypeEvtHandler, wxEvtHandler)

bool wbPrototypeEvtHandler::ProcessEvent(wxEvent& event)
{
    if (!m_proxy || event.GetEventType() == wxEVT_HELP)
        return wxEvtHandler::ProcessEvent(event);

	// If we don't catch this event, we'll lose events being sent to e.g.
	// wxScrolledWindow, and it won't adjust its scrollbars properly.
	if (event.GetEventType() == wxEVT_SIZE)
        return wxEvtHandler::ProcessEvent(event);

    wbWindowProxy* windowProxy = wxDynamicCast(m_proxy, wbWindowProxy);

    if (windowProxy && event.GetEventType() == wxEVT_SIZE && windowProxy->GetWindow())
        return windowProxy->GetWindow()->wxEvtHandler::ProcessEvent(event);

    // First find real proxy associated with this event
    wbProxy* topLevelProxy = m_proxy->FindTopLevelProxy();
    if (!topLevelProxy)
        return wxEvtHandler::ProcessEvent(event);

    int eventType = event.GetEventType();
    wxWindowID eventId = event.GetId();
    if (eventType == wxEVT_COMMAND_MENU_SELECTED)
    {
        int i = 0;
        i ++;
    }

    wxWindowID proxyId = m_proxy->GetPropertyLong(wxT("Id value"));
    wbProxy* proxyToUse = m_proxy;
    if (eventId != proxyId)
    {
        proxyToUse = topLevelProxy->FindWindowById(eventId);
        if (!proxyToUse)
            return wxEvtHandler::ProcessEvent(event);
    }

    if (!proxyToUse->GetPertinentProxy()->GetDocument())
        return wxEvtHandler::ProcessEvent(event);

    wxString functionName, actionName, actionParams, className;
    if (HasEvent(proxyToUse, eventType, functionName, actionName, actionParams, className))
    {
        if (ProcessAction(proxyToUse, actionName, actionParams))
            return true;
    }

    // If a command, don't pass up the hierarchy
    if (event.IsCommandEvent() && (!windowProxy || !windowProxy->IsLive()))
        return true;
    
    return wxEvtHandler::ProcessEvent(event);
}

/// Does the proxy contain this event?
bool wbPrototypeEvtHandler::HasEvent(wbProxy* proxy, int eventId, wxString& functionName,
                                    wxString& actionName, wxString& actionParameter, wxString& className)
{
    return proxy->HasEvent(eventId, functionName, actionName, actionParameter, className);

#if 0
    actionName = wbACTION_STR_NONE;
    actionParameter = wxEmptyString;

    wbEventHandlerInfos* infos = wbEventHandlerInfos::FindOrCreateInfos(proxy);
    if (!infos)
        return false;

    wbEventHandlerInfo* info = infos->FindInfo(eventId);
    if (!info)
        return false;

    wxString eventName = info->GetEventName();
    if (eventName.IsEmpty())
        return false;

    wxArrayString& eventHandlers = proxy->GetPertinentProxy()->GetDocument()->GetEventHandlers();
    size_t i;
    for (i = 0; i < eventHandlers.GetCount(); i++)
    {
        wxString eventHandlerSpec = eventHandlers[i];
        wxString eventName2, handlerFunctionName, action, actionArg, className2;
        wbParseEventHandler(eventHandlerSpec, eventName2, handlerFunctionName, action, actionArg, className2);
        if (eventName == eventName2)
        {
            functionName = handlerFunctionName;
            actionName = action;
            actionParameter = actionArg;
            className = className2;
            return true;
        }
    }
    return false;
#endif
}

/// Process this event's action
bool wbPrototypeEvtHandler::ProcessAction(wbProxy* proxy, const wxString& actionName, const wxString& actionArgs)
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    int action = wbActionStringToInt(actionName);
    if ((action == wbACTION_SHOW_WINDOW || action == wbACTION_SHOW_UNIQUE_WINDOW) && !actionArgs.IsEmpty())
    {
        wbWindowProxy* otherProxy = wxDynamicCast(dialogModule->FindWindowByIdName(proxy->GetPertinentProxy()->GetDocument()->GetProject(), actionArgs), wbWindowProxy);
        if (otherProxy)
        {
            if (action == wbACTION_SHOW_UNIQUE_WINDOW && (otherProxy->IsKindOf(CLASSINFO(wbFrameProxy)) ||
                                                          otherProxy->IsKindOf(CLASSINFO(wbDialogProxy))))
            {
                wbWindowProxy* otherPreviewProxy = wxDynamicCast(otherProxy->GetPertinentProxy()->GetDocument()->GetFirstPreviewProxy(), wbWindowProxy);
                if (otherPreviewProxy && otherPreviewProxy->GetWindow())
                {
                    otherPreviewProxy->GetWindow()->Raise();
                    return true;
                }
            }
            // Create the window
            otherProxy->Preview(NULL, true);
        }
    }
    else if (action == wbACTION_DESTROY_WINDOW)
    {
        wbWindowProxy* topLevel = wxDynamicCast(proxy->FindTopLevelProxy(), wbWindowProxy);
        wxWindow* windowToClose = NULL;
        bool isModal = false;

        wbWindowProxy* otherProxy = wxDynamicCast(dialogModule->FindWindowByIdName(proxy->GetPertinentProxy()->GetDocument()->GetProject(), actionArgs), wbWindowProxy);
        if (otherProxy)
        {
            if (otherProxy->IsKindOf(CLASSINFO(wbFrameProxy)) ||
                otherProxy->IsKindOf(CLASSINFO(wbDialogProxy)))
            {
                // Can't match pointers here since otherProxy is the original proxy,
                // and topLevel is a cloned proxy.
                if (topLevel && otherProxy->GetPropertyString(wxT("Id name")) == topLevel->GetPropertyString(wxT("Id name")))
                {
                    windowToClose = topLevel->GetWindow();
                }
                else
                {
                    wbWindowProxy* otherPreviewProxy = wxDynamicCast(otherProxy->GetPertinentProxy()->GetDocument()->GetFirstPreviewProxy(), wbWindowProxy);
                    if (otherPreviewProxy && otherPreviewProxy->GetWindow())
                    {
                        windowToClose = otherPreviewProxy->GetWindow();
                        if (otherPreviewProxy->GetPropertyBool(wxT("wxDIALOG_MODAL")))
                            isModal = true;
                    }
                }
                if (windowToClose)
                {
                    if (isModal)
                        ((wxDialog*)windowToClose)->EndModal(wxID_OK);
                    else
                        windowToClose->Close();
                    return true;
                }
            }
        }
        return false;
    }
    else if (action == wbACTION_MESSAGE)
    {
        wxMessageBox(actionArgs);
        return true;
    }
    return false;
}


/*!
 * Stores information about an event type
 */

wbEventHandlerInfo::wbEventHandlerInfo(int eventType,
        const wxString& eventName,
        const wxString& eventTableEntry,
        const wxString& eventClass,
        const wxString& defaultFunctionBody,
        const wxString& functionNameTemplate,
        const wxString& doc,
        long style,
        const wxString& multipleEvents)
{
    m_eventType = eventType;
    m_eventName = eventName;
    m_eventTableEntry = eventTableEntry;
    m_eventClass = eventClass;
    m_defaultFunctionBody = defaultFunctionBody;
    m_functionNameTemplate = functionNameTemplate;
    m_doc = doc;
    m_style = style;
    m_multipleEvents = multipleEvents;
}

/*!
 * Stores all event handler info objects for a given class of
 * window
 */

wxList   wbEventHandlerInfos::sm_cache;

wbEventHandlerInfos::~wbEventHandlerInfos()
{
    ClearEventHandlers();
}

wbEventHandlerInfos* wbEventHandlerInfos::FindOrCreateInfos(wbProxy* proxy)
{
    wbCustomCtrlProxy* customCtrlProxy = wxDynamicCast(proxy, wbCustomCtrlProxy);
    wbCustomBookProxy* customBookProxy = wxDynamicCast(proxy, wbCustomBookProxy);

    wbEventHandlerInfos* foundInfos = NULL;

    wxObjectList::compatibility_iterator node = sm_cache.GetFirst();
    while (node)
    {
        wbEventHandlerInfos* infos = (wbEventHandlerInfos*) node->GetData();

        if (infos->m_classInfo == proxy->GetClassInfo())
        {
            if (customCtrlProxy)
            {
                if (customCtrlProxy->GetCustomControlClassName() == infos->m_customControlClass)
                {
                    if (infos->m_dirty)
                    {
                        foundInfos = infos;
                        break;
                    }
                    else
                        return infos;
                }
            }
            else if (customBookProxy)
            {
                if (customBookProxy->GetCustomControlClassName() == infos->m_customControlClass)
                {
                    if (infos->m_dirty)
                    {
                        foundInfos = infos;
                        break;
                    }
                    else
                        return infos;
                }
            }
            else
                return infos;
        }

        node = node->GetNext();
    }
    wbEventHandlerInfos* infos = NULL;
    if (foundInfos && foundInfos->m_dirty)
    {
        infos = foundInfos;

        // Clear the event handlers, and also reset the control's definition
        if (customCtrlProxy)
            customCtrlProxy->InitializeFromDefinition(customCtrlProxy->GetCustomControlClassName());
        if (customBookProxy)
            customBookProxy->InitializeFromDefinition(customBookProxy->GetCustomControlClassName());

        infos->ClearEventHandlers();

        infos->m_dirty = false;
    }
    else
    {
        infos = new wbEventHandlerInfos;
        infos->m_classInfo = proxy->GetClassInfo();
        if (customCtrlProxy)
            infos->m_customControlClass = customCtrlProxy->GetCustomControlClassName();
        if (customBookProxy)
            infos->m_customControlClass = customBookProxy->GetCustomControlClassName();
        sm_cache.Append(infos);
    }

    proxy->EnumerateEventHandlers(infos);

    return infos;
}

void wbEventHandlerInfos::ClearCache()
{
    wxObjectList::compatibility_iterator node = sm_cache.GetFirst();
    while (node)
    {
        wbEventHandlerInfos* infos = (wbEventHandlerInfos*) node->GetData();
        delete infos;
        node = node->GetNext();
    }
    sm_cache.Clear();
}

wbEventHandlerInfo* wbEventHandlerInfos::FindInfo(const wxString& eventName)
{
    wxObjectList::compatibility_iterator node = m_infos.GetFirst();
    while (node)
    {
        wbEventHandlerInfo* info = (wbEventHandlerInfo*) node->GetData();
        if (info->m_eventName == eventName)
            return info;
        node = node->GetNext();
    }
    return NULL;
}

wbEventHandlerInfo* wbEventHandlerInfos::FindInfo(int eventType)
{
    wxObjectList::compatibility_iterator node = m_infos.GetFirst();
    while (node)
    {
        wbEventHandlerInfo* info = (wbEventHandlerInfo*) node->GetData();
        if (info->m_eventType == eventType)
            return info;
        node = node->GetNext();
    }
    return NULL;
}

// Finds by event table name, e.g. EVT_...
wbEventHandlerInfo* wbEventHandlerInfos::FindInfoByEventTableMacro(const wxString& eventTableMacro)
{
    wxObjectList::compatibility_iterator node = m_infos.GetFirst();
    while (node)
    {
        wbEventHandlerInfo* info = (wbEventHandlerInfo*) node->GetData();
        wxString m(info->GetEventTableEntry().BeforeFirst(wxT('(')));

        if (m == eventTableMacro)
            return info;
        node = node->GetNext();
    }
    return NULL;
}

void wbEventHandlerInfos::AddInfo(int eventType,
        const wxString& eventName,
        const wxString& eventTableEntry,
        const wxString& eventClass,
        const wxString& defaultFunctionBody,
        const wxString& functionNameTemplate, // E.g. OnUpdate%IDNAME%
        const wxString& eventDoc,
        long style,
        const wxString& multipleEvents)
{
    wbEventHandlerInfo* info = new wbEventHandlerInfo(
        eventType, eventName, eventTableEntry, eventClass, defaultFunctionBody,
        functionNameTemplate, eventDoc, style, multipleEvents);
    AddInfo(info);
}

// Remove all event handlers
void wbEventHandlerInfos::ClearEventHandlers()
{
    wxObjectList::compatibility_iterator node = m_infos.GetFirst();
    while (node)
    {
        wbEventHandlerInfo* info = (wbEventHandlerInfo*) node->GetData();
        delete info;
        node = node->GetNext();
    }
    m_infos.Clear();
}

// Marks custom controls of this type 'dirty' (event handlers need to be
// refreshed)
/* static */ void wbEventHandlerInfos::MarkDirty(const wxString& customCtrlClass)
{
    wxObjectList::compatibility_iterator node = sm_cache.GetFirst();
    while (node)
    {
        wbEventHandlerInfos* infos = (wbEventHandlerInfos*) node->GetData();

        if (infos->m_customControlClass == customCtrlClass)
            infos->m_dirty = true;

        node = node->GetNext();
    }
}

bool wbProxyTakeEditorValues::sm_takeEditorValues = false;

#if wbUSE_GRID_BAG_SIZER
// TODO
wxGBPosition wbProxyTakeEditorValues::GetCellPosition()
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        wbGridBagSizerProxy* gbProxy = wxDynamicCast(doc->GetProxy(), wbGridBagSizerProxy);
        if (!gbProxy)
        {
            wbDialogDocument* parentDoc = (wbDialogDocument*) doc->GetParent();
            gbProxy = wxDynamicCast(parentDoc->GetProxy(), wbGridBagSizerProxy);
        }
        if (gbProxy)
        {
            return gbProxy->GetCurrentPosition();
        }
    }
    return wxGBPosition(0, 0);
}
#endif

/*!
 * Stores information about a function
 */

wbFunctionInfo::wbFunctionInfo(const wxString& functionName,
        const wxString& returnType,
        const wxString& parametersDeclaration,
        const wxString& parametersImplementation,
        const wxString& constKeyword,
        const wxString& body,
        const wxString& comment)
{
    Init();

    m_functionName = functionName;
    m_returnType = returnType;
    m_paramsDecl = parametersDeclaration;
    m_paramsImpl = parametersImplementation;
    m_const = constKeyword;
    m_body = body;
    m_comment = comment;
}

void wbFunctionInfo::Copy(const wbFunctionInfo& info)
{
    m_functionName = info.m_functionName;
    m_returnType = info.m_returnType;
    m_paramsDecl = info.m_paramsDecl;
    m_paramsImpl = info.m_paramsImpl;
    m_const = info.m_const;
    m_body = info.m_body;
    m_comment = info.m_comment;
    m_isVirtual = info.m_isVirtual;
}

void wbFunctionInfo::Init()
{
    m_isVirtual = false;
}

/// Create a declaration for insertion into a header
wxString wbFunctionInfo::CreateDeclaration() const
{
    wxString decl;
    if (IsVirtual())
        decl += wxT("virtual ");
    decl += (m_returnType + wxT(" ") + m_functionName + wxT("(") + m_paramsDecl + wxT(")"));

    if (!m_const.IsEmpty())
        decl += (wxT(" ") + m_const + wxT(" "));
     decl += wxT(";");

    return decl;
}

/// Create the body for insertion into the implementation file
wxString wbFunctionInfo::CreateImplementation(const wxString& className) const
{
    wxString impl;
    impl = m_returnType + wxT(" ") + className + wxT("::") + m_functionName + wxT("(") + m_paramsImpl + wxT(")");
    if (!m_const.IsEmpty())
        impl += (wxT(" ") + m_const);
    impl += wxT("\n");
    impl += (wxT("{\n") + m_body + wxT("}\n"));
    return impl;
}

/// Create a string to match against when searching in the declaration
wxString wbFunctionInfo::CreateDeclarationMatch() const
{
    wxString decl;
    decl = wxT("*") + m_returnType + wxT("*") + m_functionName + wxT("(*)*");
    return decl;
}


/*!
 * Stores all available function information for a class of object
 */

wbFunctionInfos::~wbFunctionInfos()
{
    Clear();
}

wbFunctionInfo* wbFunctionInfos::AddInfo(const wxString& functionName,
        const wxString& returnType,
        const wxString& parametersDeclaration,
        const wxString& parametersImplementation,
        const wxString& constKeyword,
        const wxString& body,
        const wxString& comment
        )
{
    wbFunctionInfo* info = new wbFunctionInfo(functionName, returnType, parametersDeclaration, parametersImplementation,
        constKeyword, body, comment);
    return AddInfo(info);
}

// Finds by function name
wbFunctionInfo* wbFunctionInfos::FindInfo(const wxString& functionName)
{
    for (wxObjectList::compatibility_iterator node = m_infos.GetFirst(); node; node = node->GetNext())
    {
        wbFunctionInfo* info = (wbFunctionInfo*) node->GetData();
        if (info->GetFunctionName() == functionName)
            return info;
    }
    return NULL;
}

// Remove all infos
void wbFunctionInfos::Clear()
{
    m_infos.DeleteContents(true);
    m_infos.Clear();
    m_infos.DeleteContents(false);
}

