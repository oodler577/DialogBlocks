/////////////////////////////////////////////////////////////////////////////
// Name:        wbcustomcontrol.cpp
// Purpose:     Data structures and window classes for implementing custom
//              controls
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-26
// RCS-ID:      $Id: wbcustomcontrol.cpp,v 1.8 2007/12/21 08:40:41 anthemion Exp $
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

#include "dialogblocks.h"
#include "wbcustomcontrol.h"
#include "wbproxy.h"
#include "datautils/datautils.h"

/*!
 * wbCustomControlProperty
 * Holds information about a single custom control property
 */

bool wbCustomControlProperty::operator== (const wbCustomControlProperty& info) const
{
    return (
        m_name == info.m_name &&
        m_type == info.m_type &&
        m_editor == info.m_editor &&
        m_defaultValue == info.m_defaultValue &&
        m_setter == info.m_setter &&
        m_getter == info.m_getter &&
        m_xrcTag == info.m_xrcTag &&
        m_description == info.m_description &&
        m_kind == info.m_kind &&
        m_translateable == info.m_translateable
        );
}

/*!
 * wbCustomControlProperties
 */

void wbCustomControlProperties::Copy(const wbCustomControlProperties& props)
{
    Clear();

    wxObjectList::compatibility_iterator node = props.m_properties.GetFirst();
    while (node)
    {
        wbCustomControlProperty* prop = (wbCustomControlProperty*) node->GetData();
        AddProperty(new wbCustomControlProperty(*prop));
        node = node->GetNext();
    }
}

wbCustomControlProperty* wbCustomControlProperties::FindProperty(const wxString& propertyName) const
{
    wxObjectList::compatibility_iterator node = m_properties.GetFirst();
    while (node)
    {
        wbCustomControlProperty* prop = (wbCustomControlProperty*) node->GetData();
        if (prop->m_name == propertyName)
            return prop;
        node = node->GetNext();
    }
    return NULL;
}

void wbCustomControlProperties::RemoveProperty(const wxString& propertyName)
{
    wbCustomControlProperty* prop = FindProperty(propertyName);
    if (prop)
    {
        m_properties.DeleteObject(prop);
        delete prop;
    }
}

bool wbCustomControlProperties::operator== (const wbCustomControlProperties& props) const
{
    if (GetCount() != props.GetCount())
        return false;
    wxObjectList::compatibility_iterator node = m_properties.GetFirst();
    while (node)
    {
        wbCustomControlProperty* prop = (wbCustomControlProperty*) node->GetData();
        wbCustomControlProperty* otherProp = props.FindProperty(prop->m_name);
        if (!otherProp || !(*prop == *otherProp))
            return false;
        
        node = node->GetNext();
    }
    return true;
}

/*!
 * wbCustomControlEvent
 * Holds information about a single event type
 */

bool wbCustomControlEvent::operator== (const wbCustomControlEvent& event) const
{
    return (
        m_name == event.m_name &&
        m_macro == event.m_macro &&
        m_eventClass == event.m_eventClass &&
        m_functionName == event.m_functionName &&
        m_code == event.m_code &&
        m_description == event.m_description
        );
}

/*!
 * wbCustomControlEvents
 */

void wbCustomControlEvents::Copy(const wbCustomControlEvents& events)
{
    Clear();

    wxObjectList::compatibility_iterator node = events.m_events.GetFirst();
    while (node)
    {
        wbCustomControlEvent* event = (wbCustomControlEvent*) node->GetData();
        AddEvent(new wbCustomControlEvent(*event));
        node = node->GetNext();
    }
}

wbCustomControlEvent* wbCustomControlEvents::FindEvent(const wxString& eventName) const
{
    wxObjectList::compatibility_iterator node = m_events.GetFirst();
    while (node)
    {
        wbCustomControlEvent* event = (wbCustomControlEvent*) node->GetData();
        if (event->m_name == eventName)
            return event;
        node = node->GetNext();
    }
    return NULL;
}

void wbCustomControlEvents::RemoveEvent(const wxString& eventName)
{
    wbCustomControlEvent* event = FindEvent(eventName);
    if (event)
    {
        m_events.DeleteObject(event);
        delete event;
    }
}

bool wbCustomControlEvents::operator== (const wbCustomControlEvents& events) const
{
    if (GetCount() != events.GetCount())
        return false;
    wxObjectList::compatibility_iterator node = m_events.GetFirst();
    while (node)
    {
        wbCustomControlEvent* event = (wbCustomControlEvent*) node->GetData();
        wbCustomControlEvent* otherEvent = events.FindEvent(event->m_name);
        if (!otherEvent || !(*event == *otherEvent))
            return false;
        
        node = node->GetNext();
    }
    return true;
}


/*!
 * wbCustomControlDefinition
 */

wbCustomControlDefinition::wbCustomControlDefinition(const wxString& name)
{
    m_name = name;
    m_defaultWidth = 100;
    m_defaultHeight = 100;
    m_tileImage = false;
    m_imageHAlignment = wbCustomControlHAlignCentre;
    m_imageVAlignment = wbCustomControlVAlignCentre;
    m_showInheritedProperties = true;
    m_isContainer = false;
    m_generateAttachUnknownControl = true;
    m_borderStyle = wxT("wxSIMPLE_BORDER");
    m_colour = wxT("FFFFFF");
    m_customArguments = wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%");
    m_customCtorArguments = wxEmptyString;
    m_couldNotLoad = false;
    m_isBook = false;
    m_useExistingBaseClass = false;
    m_useBaseClassInXRC = false;
}

void wbCustomControlDefinition::Copy(const wbCustomControlDefinition& def)
{
    m_name = def.m_name;
    m_description = def.m_description;
    m_baseClass = def.m_baseClass;
    m_includeFilename = def.m_includeFilename;
    m_imageFilename = def.m_imageFilename;
    m_tileImage = def.m_tileImage;
    m_imageHAlignment = def.m_imageHAlignment;
    m_imageVAlignment = def.m_imageVAlignment;
    m_customArguments = def.m_customArguments;
    m_customCtorArguments = def.m_customCtorArguments;
    m_styles = def.m_styles;
    m_extraStyles = def.m_extraStyles;
    m_defaultWidth = def.m_defaultWidth;
    m_defaultHeight = def.m_defaultHeight;
    m_showInheritedProperties = def.m_showInheritedProperties;
    m_isContainer = def.m_isContainer;
    m_generateAttachUnknownControl = def.m_generateAttachUnknownControl;
    m_borderStyle = def.m_borderStyle;
    m_colour = def.m_colour;
    m_label = def.m_label;
    m_couldNotLoad = false;
    m_isBook = def.m_isBook;
    m_bookPageClassName = def.m_bookPageClassName;
    m_useExistingBaseClass = def.m_useExistingBaseClass;
    m_useBaseClassInXRC = def.m_useBaseClassInXRC;

    m_properties = def.m_properties;
    m_events = def.m_events;
}

bool wbCustomControlDefinition::operator== (const wbCustomControlDefinition& def) const
{
    return (
    m_name == def.m_name &&
    m_description == def.m_description &&
    m_baseClass == def.m_baseClass &&
    m_includeFilename == def.m_includeFilename &&
    m_imageFilename == def.m_imageFilename &&
    m_tileImage == def.m_tileImage &&
    m_imageHAlignment == def.m_imageHAlignment &&
    m_imageVAlignment == def.m_imageVAlignment &&
    m_customArguments == def.m_customArguments &&
    m_customCtorArguments == def.m_customCtorArguments &&
    m_styles == def.m_styles &&
    m_extraStyles == def.m_extraStyles &&
    m_defaultWidth == def.m_defaultWidth &&
    m_defaultHeight == def.m_defaultHeight &&
    m_showInheritedProperties == def.m_showInheritedProperties &&
    m_isContainer == def.m_isContainer &&
    m_generateAttachUnknownControl == def.m_generateAttachUnknownControl &&
    m_borderStyle == def.m_borderStyle &&
    m_colour == def.m_colour &&
    m_label == def.m_label &&
    m_useExistingBaseClass == def.m_useExistingBaseClass &&
    m_useBaseClassInXRC == def.m_useBaseClassInXRC &&

    m_properties == def.m_properties &&
    m_events == def.m_events &&

    m_isBook == def.m_isBook &&
    m_bookPageClassName == def.m_bookPageClassName
    );
}

/// Loads the image from filename
bool wbCustomControlDefinition::LoadImage(bool force)
{
    if (m_couldNotLoad && !force)
        return false;
    if (m_image.Ok() && !force)
        return true;

    if (!m_imageFilename.IsEmpty() && wxFileExists(m_imageFilename))
    {
        bool success = m_image.LoadFile(m_imageFilename);
        m_couldNotLoad = !success;
        return success;
    }
    m_couldNotLoad = true;
    return false;
}

/// Add the custom properties to a proxy
bool wbCustomControlDefinition::AddCustomProperties(wbProxy* proxy)
{
    size_t i;
    for (i = 0; i < GetProperties().GetCount(); i++)
    {
        wbCustomControlProperty* propDefinition = GetProperties().GetProperty(i);
        if (propDefinition->m_kind == wbCustomControlPropertyNormal)
        {
            wxString name = propDefinition->m_name;
            wxString defValue = propDefinition->m_defaultValue;
            wxVariant var;
            if (propDefinition->m_type == wxT("int") || propDefinition->m_type == wxT("long"))
                var = wxVariant((long) wxAtoi(defValue), name);
            else if (propDefinition->m_type == wxT("float") || propDefinition->m_type == wxT("double"))
                var = wxVariant(DataUtilities::LocaleIndependentStringToDouble(defValue), name);
            else if (propDefinition->m_type == wxT("bool"))
            {
                bool val = false;
                if (defValue == wxT("true"))
                    val = true;
                else if (defValue == wxT("false"))
                    val = false;
                else
                    val = (wxAtoi(defValue) != 0) ;
                var = wxVariant((bool) val, name);
            }
            else
                var = wxVariant(defValue, name);
            
            wxString editor = wxT("");
            if (propDefinition->m_editor != wxT("default"))
                editor = propDefinition->m_editor;
            else if (propDefinition->m_type == wxT("wxArrayString")) // in case the user forgot to set the editor
                editor = wxT("stringlist");
            
            wbProperty* prop = new wbProperty(propDefinition->m_description,
                var, editor);
            proxy->GetProperties().AddProperty(prop);
        }
    }
    return true;    
}

/// Add the custom styles to a proxy
bool wbCustomControlDefinition::AddCustomStyles(wbProxy* proxy)
{
    size_t i;
    for (i = 0; i < GetProperties().GetCount(); i++)
    {
        wbCustomControlProperty* propDefinition = GetProperties().GetProperty(i);
        if (propDefinition->m_kind != wbCustomControlPropertyNormal)
        {
            wxString name = propDefinition->m_name;
            wxString defValue = propDefinition->m_defaultValue;
            wxVariant var;
            bool val = false;
            if (defValue == wxT("true"))
                val = true;
            else if (defValue == wxT("false"))
                val = false;
            else
                val = (wxAtoi(defValue) != 0) ;
            
            var = wxVariant((bool) val, name);
            
            wxString groupName;
            if (propDefinition->m_kind == wbCustomControlPropertyStyle)
                groupName = wxT("window-style");
            else if (propDefinition->m_kind == wbCustomControlPropertyExtraStyle)
                groupName = wxT("window-style-ex");
            
            wbProperty* prop = new wbProperty(propDefinition->m_description,
                var, wxEmptyString, groupName);
            proxy->GetProperties().AddProperty(prop);
        }
    }

    return true;
}

/// Generate property setting
wxString wbCustomControlDefinition::GeneratePropertySetting(wbProxy* proxy, const wxString& variableName)
{
    wxString str;

    wxString customArgs = proxy->GetPropertyString(wxT("Custom arguments"));
    wxString customCtorArgs = proxy->GetPropertyString(wxT("Custom ctor arguments"));

    size_t i;
    for (i = 0; i < GetProperties().GetCount(); i++)
    {
        wbCustomControlProperty* propDefinition = GetProperties().GetProperty(i);
        
        // Only do 'normal' properties. Style properties will be handled automatically
        // by virtue of their group name.
        if (propDefinition->m_kind == wbCustomControlPropertyNormal && !propDefinition->m_setter.IsEmpty())
        {
            wbProperty* prop = proxy->GetProperties().FindProperty(propDefinition->m_name);
            if (prop)
            {
                wxString varName = wxString(wxT("%")) + prop->GetName() + wxT("%");
                // Don't emit Set... if we already passed it to the ctor
                if ((customArgs.Find(varName) == wxNOT_FOUND) && (customCtorArgs.Find(varName) == wxNOT_FOUND))
                {
                    // TODO: cope with bool, etc.
                    wxString val = proxy->GeneratePropertyValue(prop, prop->GetEditorType(), propDefinition->m_type, str, !propDefinition->m_translateable);

                    str << wxT("\t") << variableName << wxT("->") << propDefinition->m_setter << wxT("(") << val << wxT(");\n");
                }
            }
        }
    }
    return str;
}

void wbCustomControlDefinition::EnumerateEventHandlers(wbProxy* proxy, wbEventHandlerInfos* infos)
{
    size_t i ;
    for (i = 0; i < GetEvents().GetCount(); i++)
    {
        wbCustomControlEvent* event = GetEvents().GetEvent(i);
        wxString code = event->m_code;
        if (!code.IsEmpty() && code.Last() != wxT('\n'))
            code += wxT('\n');
        
        infos->AddInfo(0, event->m_name, event->m_macro, event->m_eventClass, code, event->m_functionName,
            event->m_description);
    }
}

/// Returns the names of all translatable properties in this proxy.
void wbCustomControlDefinition::EnumerateTranslatableProperties(wbProxy* proxy, wxArrayString& properties)
{
    size_t i;
    for (i = 0; i < GetProperties().GetCount(); i++)
    {
        wbCustomControlProperty* propDefinition = GetProperties().GetProperty(i);
        
        // Only do 'normal' properties. Style properties will be handled automatically
        // by virtue of their group name.
        if (propDefinition->m_kind == wbCustomControlPropertyNormal &&
            propDefinition->m_type == wxT("wxString") &&
            propDefinition->m_editor != wxT("image") &&
            propDefinition->m_translateable &&
            properties.Index(propDefinition->m_name) == wxNOT_FOUND)
        {
            properties.Add(propDefinition->m_name);
        }
    }
}

/*!
 * wbCustomControlDefinitions
 */

wbCustomControlDefinition* wbCustomControlDefinitions::FindDefinition(const wxString& name) const
{
    wxObjectList::compatibility_iterator node = m_definitions.GetFirst();
    while (node)
    {
        wbCustomControlDefinition* def = (wbCustomControlDefinition*) node->GetData();
        if (def->m_name == name)
            return def;
        node = node->GetNext();
    }
    return NULL;
}

void wbCustomControlDefinitions::Copy(const wbCustomControlDefinitions& defs)
{
    Clear();

    wxObjectList::compatibility_iterator node = defs.m_definitions.GetFirst();
    while (node)
    {
        wbCustomControlDefinition* def = (wbCustomControlDefinition*) node->GetData();
        AddDefinition( new wbCustomControlDefinition(* def) );
        node = node->GetNext();
    }
}

bool wbCustomControlDefinitions::operator== (const wbCustomControlDefinitions& defs)
{
    if (m_definitions.GetCount() != defs.m_definitions.GetCount())
        return false;
    wxObjectList::compatibility_iterator node1 = m_definitions.GetFirst();
    wxObjectList::compatibility_iterator node2 = defs.m_definitions.GetFirst();
    while (node1 && node2)
    {
        wbCustomControlDefinition* def1 = (wbCustomControlDefinition*) node1->GetData();
        wbCustomControlDefinition* def2 = (wbCustomControlDefinition*) node2->GetData();
        if (!(*def1 == *def2))
            return false;

        node1 = node1->GetNext();
        node2 = node2->GetNext();
    }
    return true;
}

/// Get all the names of the definitions
bool wbCustomControlDefinitions::GetNames(wxArrayString& names)
{
    wxObjectList::compatibility_iterator node = m_definitions.GetFirst();
    while (node)
    {
        wbCustomControlDefinition* def = (wbCustomControlDefinition*) node->GetData();
        names.Add(def->m_name);
        node = node->GetNext();
    }
    return names.GetCount() > 0;
}

/// Load definitions from file
bool wbCustomControlDefinitions::LoadDefinitions(const wxString& filename)
{
    if (!wxFileExists(filename))
        return false;

    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);

    Clear();

    return LoadDefinitions(config);
}


/// Load from file, merging with existing definitions
bool wbCustomControlDefinitions::MergeDefinitions(const wxString& filename)
{
    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);

    // Don't clear: but watch out for duplicate definitions (don't add)

    return LoadDefinitions(config);
}

/// Save definitions to file
bool wbCustomControlDefinitions::SaveDefinitions(const wxString& filename)
{
    if (wxFileExists(filename))
        wxRemoveFile(filename);

    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    return SaveDefinitions(config);
}

/// Load definitions from config
bool wbCustomControlDefinitions::LoadDefinitions(wxConfigBase& config)
{
    config.SetExpandEnvVars(false);

    long index;
    wxString groupname;
    bool bResult = config.GetFirstGroup(groupname, index);
    while (bResult)
    {
        wxASSERT(!groupname.IsEmpty());
        config.SetPath(groupname);

        wbCustomControlDefinition* def = new wbCustomControlDefinition(groupname);
        m_definitions.Append(def);

        config.Read(wxT("Description"), & def->m_description);
        config.Read(wxT("BaseClass"), & def->m_baseClass);
        config.Read(wxT("IncludeFilename"), & def->m_includeFilename);
        config.Read(wxT("ImageFilename"), & def->m_imageFilename);
        config.Read(wxT("TileImage"), & def->m_tileImage);
        config.Read(wxT("ImageHAlignment"), & def->m_imageHAlignment);
        config.Read(wxT("ImageVAlignment"), & def->m_imageVAlignment);
        config.Read(wxT("CustomArguments"), & def->m_customArguments);
        config.Read(wxT("CustomCtorArguments"), & def->m_customCtorArguments);
        config.Read(wxT("Styles"), & def->m_styles);
        config.Read(wxT("ExtraStyles"), & def->m_extraStyles);
        config.Read(wxT("DefaultWidth"), & def->m_defaultWidth);
        config.Read(wxT("DefaultHeight"), & def->m_defaultHeight);
        config.Read(wxT("ShowInheritedProperties"), & def->m_showInheritedProperties);
        config.Read(wxT("IsContainer"), & def->m_isContainer);
        config.Read(wxT("GenerateAttachUnknownControl"), & def->m_generateAttachUnknownControl);
        config.Read(wxT("Label"), & def->m_label);
        config.Read(wxT("Colour"), & def->m_colour);
        config.Read(wxT("BorderStyle"), & def->m_borderStyle);
        config.Read(wxT("UseExistingBaseClass"), & def->m_useExistingBaseClass);
        config.Read(wxT("UseBaseClassInXRC"), & def->m_useBaseClassInXRC);

        config.Read(wxT("IsBook"), & def->m_isBook);
        config.Read(wxT("BookPageClassName"), & def->m_bookPageClassName);

        config.SetPath(wxT("Properties"));

        long index2;
        wxString propertyGroupName;
        bool bResult2 = config.GetFirstGroup(propertyGroupName, index2);
        while (bResult2)
        {
            wbCustomControlProperty* prop = new wbCustomControlProperty(propertyGroupName);
            def->GetProperties().AddProperty(prop);
            config.SetPath(propertyGroupName);
            config.Read(wxT("Type"), & prop->m_type);
            config.Read(wxT("Kind"), & prop->m_kind);
            config.Read(wxT("Editor"), & prop->m_editor);
            config.Read(wxT("DefaultValue"), & prop->m_defaultValue);
            config.Read(wxT("Setter"), & prop->m_setter);
            config.Read(wxT("Getter"), & prop->m_getter);
            config.Read(wxT("XRCTag"), & prop->m_xrcTag);
            config.Read(wxT("Description"), & prop->m_description);
            config.Read(wxT("Translateable"), & prop->m_translateable);

            config.SetPath(wxT(".."));
            bResult2 = config.GetNextGroup(propertyGroupName, index2);
        }

        // Step out of Properties group
        config.SetPath(wxT(".."));

        config.SetPath(wxT("Events"));

        wxString eventGroupName;
        bResult2 = config.GetFirstGroup(eventGroupName, index2);
        while (bResult2)
        {
            wbCustomControlEvent* event = new wbCustomControlEvent(eventGroupName);
            def->GetEvents().AddEvent(event);
            config.SetPath(eventGroupName);
            config.Read(wxT("Macro"), & event->m_macro);
            config.Read(wxT("EventClass"), & event->m_eventClass);
            config.Read(wxT("FunctionName"), & event->m_functionName);
            config.Read(wxT("Code"), & event->m_code);
            config.Read(wxT("Description"), & event->m_description);

            config.SetPath(wxT(".."));
            bResult2 = config.GetNextGroup(eventGroupName, index2);
        }

        // Step out of Events group
        config.SetPath(wxT(".."));

        // Step out of groupname
        config.SetPath(wxT(".."));
        bResult = config.GetNextGroup(groupname, index);
    }
    return true;
}

/// Save definitions to config
bool wbCustomControlDefinitions::SaveDefinitions(wxConfigBase& config)
{
    wxObjectList::compatibility_iterator node = m_definitions.GetFirst();
    while (node)
    {
        wbCustomControlDefinition* def = (wbCustomControlDefinition*) node->GetData();
        config.SetPath(def->m_name);

        config.Write(wxT("Description"), def->m_description);
        config.Write(wxT("BaseClass"), def->m_baseClass);
        config.Write(wxT("IncludeFilename"), def->m_includeFilename);
        config.Write(wxT("ImageFilename"), def->m_imageFilename);
        config.Write(wxT("TileImage"), def->m_tileImage);
        config.Write(wxT("ImageHAlignment"), def->m_imageHAlignment);
        config.Write(wxT("ImageVAlignment"), def->m_imageVAlignment);
        config.Write(wxT("CustomArguments"), def->m_customArguments);
        config.Write(wxT("CustomCtorArguments"), def->m_customCtorArguments);
        config.Write(wxT("Styles"), def->m_styles);
        config.Write(wxT("ExtraStyles"), def->m_extraStyles);
        config.Write(wxT("DefaultWidth"), def->m_defaultWidth);
        config.Write(wxT("DefaultHeight"), def->m_defaultHeight);
        config.Write(wxT("ShowInheritedProperties"), def->m_showInheritedProperties);
        config.Write(wxT("IsContainer"), def->m_isContainer);
        config.Write(wxT("GenerateAttachUnknownControl"), def->m_generateAttachUnknownControl);
        config.Write(wxT("Label"), def->m_label);
        config.Write(wxT("Colour"), def->m_colour);
        config.Write(wxT("BorderStyle"), def->m_borderStyle);
        config.Write(wxT("IsBook"), def->m_isBook);
        config.Write(wxT("BookPageClassName"), def->m_bookPageClassName);
        config.Write(wxT("UseExistingBaseClass"), def->m_useExistingBaseClass);
        config.Write(wxT("UseBaseClassInXRC"), def->m_useBaseClassInXRC);

        config.SetPath(wxT("Properties"));

        size_t i;
        for (i = 0; i < def->GetProperties().GetCount(); i++)
        {
            wbCustomControlProperty* prop = def->GetProperties().GetProperty(i);
            config.SetPath(prop->m_name);

            config.Write(wxT("Type"), prop->m_type);
            config.Write(wxT("Kind"), prop->m_kind);
            config.Write(wxT("Editor"), prop->m_editor);
            config.Write(wxT("DefaultValue"), prop->m_defaultValue);
            config.Write(wxT("Setter"), prop->m_setter);
            config.Write(wxT("Getter"), prop->m_getter);
            config.Write(wxT("XRCTag"), prop->m_xrcTag);
            config.Write(wxT("Description"), prop->m_description);
            config.Write(wxT("Translateable"), prop->m_translateable);

            config.SetPath(wxT(".."));            
        }

        // Step out of Properties group
        config.SetPath(wxT(".."));

        config.SetPath(wxT("Events"));

        for (i = 0; i < def->GetEvents().GetCount(); i++)
        {
            wbCustomControlEvent* event = def->GetEvents().GetEvent(i);
            config.SetPath(event->m_name);

            config.Write(wxT("Macro"), event->m_macro);
            config.Write(wxT("EventClass"), event->m_eventClass);
            config.Write(wxT("FunctionName"), event->m_functionName);
            config.Write(wxT("Code"), event->m_code);
            config.Write(wxT("Description"), event->m_description);

            config.SetPath(wxT(".."));            
        }

        // Step out of Events group
        config.SetPath(wxT(".."));

        // Step out of definition
        config.SetPath(wxT(".."));

        node = node->GetNext();
    }

    return true;
}

