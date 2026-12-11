/////////////////////////////////////////////////////////////////////////////
// Name:        wbcustomcontrol.h
// Purpose:     Data structures and window classes for implementing custom
//              controls
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-26
// RCS-ID:      $Id: wbcustomcontrol.h,v 1.5 2007/04/04 21:58:44 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBCUSTOMCONTROL_H_
#define _WB_WBCUSTOMCONTROL_H_

#include "symbols.h"
#include "wx/image.h"

#ifdef LoadImage
#undef LoadImage
#endif

class wxConfigBase;
class wbProxy;
class wbEventHandlerInfos;

// Kind of property - normal, window style, extra window style
enum {
    wbCustomControlPropertyNormal = 0,
    wbCustomControlPropertyStyle = 1,
    wbCustomControlPropertyExtraStyle = 2
} ;

// Horizontal alignment
enum {
    wbCustomControlHAlignLeft = 0,
    wbCustomControlHAlignRight = 1,
    wbCustomControlHAlignCentre = 2,
    wbCustomControlHAlignStretch = 3
};

// Vertical alignment
enum {
    wbCustomControlVAlignTop = 0,
    wbCustomControlVAlignBottom = 1,
    wbCustomControlVAlignCentre = 2,
    wbCustomControlVAlignStretch = 3
};

/*!
 * wbCustomControlProperty
 * Holds information about a single custom control property
 */

class wbCustomControlProperty: public wxObject
{
public:
    wbCustomControlProperty(const wbCustomControlProperty& info)
    {
        Copy(info);
    }
    wbCustomControlProperty(const wxString& name)
    {
        m_name = name;
        m_editor = wxT("default");
        m_type = wxT("wxString");
        m_kind = wbCustomControlPropertyNormal;
        m_translateable = true;
    }
    void Copy(const wbCustomControlProperty& info)
    {
        m_name = info.m_name;
        m_type = info.m_type;
        m_editor = info.m_editor;
        m_defaultValue = info.m_defaultValue;
        m_setter = info.m_setter;
        m_getter = info.m_getter;
        m_xrcTag = info.m_xrcTag;
        m_description = info.m_description;
        m_kind = info.m_kind;
        m_translateable = info.m_translateable;
    }
    void operator= (const wbCustomControlProperty& info)
    {
        Copy(info);
    }
    bool operator== (const wbCustomControlProperty& info) const;

    wxString    m_name;
    wxString    m_type;
    wxString    m_editor;
    wxString    m_defaultValue;
    wxString    m_setter;
    wxString    m_getter;
    wxString    m_xrcTag;
    wxString    m_description;
    int         m_kind;
    bool        m_translateable;
};

/*!
 * wbCustomControlProperties
 */

class wbCustomControlProperties: public wxObject
{
public:
    wbCustomControlProperties(const wbCustomControlProperties& props)
    {
        Copy(props);
    }

    wbCustomControlProperties()
    {
    }
    ~wbCustomControlProperties()
    {
        Clear();
    }

    void Clear()
    {
        m_properties.DeleteContents(true);
        m_properties.Clear();
        m_properties.DeleteContents(false);
    }

    void Copy(const wbCustomControlProperties& props);

    void operator= (const wbCustomControlProperties& props)
    {
        Copy(props);
    }

    bool operator== (const wbCustomControlProperties& props) const;

    void AddProperty(wbCustomControlProperty* prop)
    {
        m_properties.Append(prop);
    }

    size_t GetCount() const { return m_properties.GetCount(); }

    wbCustomControlProperty* GetProperty(int n) const { return (wbCustomControlProperty*) m_properties.Item(n)->GetData(); }

    wbCustomControlProperty* FindProperty(const wxString& propertyName) const ;

    void RemoveProperty(const wxString& propertyName) ;

    wxList      m_properties;
};

/*!
 * wbCustomControlEvent
 * Holds information about a single event type
 */

class wbCustomControlEvent: public wxObject
{
public:
    wbCustomControlEvent(const wbCustomControlEvent& info)
    {
        Copy(info);
    }
    wbCustomControlEvent(const wxString& name)
    {
        m_name = name;
    }
    void Copy(const wbCustomControlEvent& info)
    {
        m_name = info.m_name;
        m_macro = info.m_macro;
        m_eventClass = info.m_eventClass;
        m_functionName = info.m_functionName;
        m_code = info.m_code;
        m_description = info.m_description;
    }
    void operator= (const wbCustomControlEvent& info)
    {
        Copy(info);
    }
    bool operator== (const wbCustomControlEvent& info) const;

    wxString    m_name; // E.g. wxEVT_COMMAND_BUTTON_CLICKED
    wxString    m_macro;
    wxString    m_eventClass;
    wxString    m_functionName;
    wxString    m_code;
    wxString    m_description;
};

/*!
 * wbCustomControlEvents
 */

class wbCustomControlEvents: public wxObject
{
public:
    wbCustomControlEvents(const wbCustomControlEvents& events)
    {
        Copy(events);
    }

    wbCustomControlEvents()
    {
    }
    ~wbCustomControlEvents()
    {
        Clear();
    }

    void Clear()
    {
        m_events.DeleteContents(true);
        m_events.Clear();
        m_events.DeleteContents(false);
    }

    void Copy(const wbCustomControlEvents& events);

    void operator= (const wbCustomControlEvents& events)
    {
        Copy(events);
    }

    bool operator== (const wbCustomControlEvents& events) const;

    void AddEvent(wbCustomControlEvent* event)
    {
        m_events.Append(event);
    }

    size_t GetCount() const { return m_events.GetCount(); }

    wbCustomControlEvent* GetEvent(int n) const { return (wbCustomControlEvent*) m_events.Item(n)->GetData(); }

    wbCustomControlEvent* FindEvent(const wxString& eventName) const ;

    void RemoveEvent(const wxString& eventName) ;

    wxList      m_events;
};


/*!
 * wbCustomControlDefinition
 */

class wbCustomControlDefinition: public wxObject
{
public:
    wbCustomControlDefinition(const wxString& name = wxEmptyString);
    wbCustomControlDefinition(const wbCustomControlDefinition& def)
    {
        Copy(def);
    }
    ~wbCustomControlDefinition()
    {
    }

    void Copy(const wbCustomControlDefinition& def);

    void operator= (const wbCustomControlDefinition& def)
    {
        Copy(def);
    }

    bool operator== (const wbCustomControlDefinition& def) const;

    /// Returns the property definitions
    wbCustomControlProperties& GetProperties() { return m_properties; }

    /// Returns the event definitions
    wbCustomControlEvents& GetEvents() { return m_events; }

    /// Loads the image from filename
    bool LoadImage(bool force = false);

    /// Gets the image
    wxImage& GetImage() { return m_image; }

    /// Add the custom properties to a proxy
    bool AddCustomProperties(wbProxy* proxy);

    /// Add the custom styles to a proxy
    bool AddCustomStyles(wbProxy* proxy);

    /// Generate property setting
    wxString GeneratePropertySetting(wbProxy* proxy, const wxString& variableName);

    /// Enumerate the custom event handler;
    void EnumerateEventHandlers(wbProxy* proxy, wbEventHandlerInfos* infos);

    /// Returns the names of all translatable properties in this proxy.
    void EnumerateTranslatableProperties(wbProxy* proxy, wxArrayString& properties);

public:
    wxString                    m_name;
    wxString                    m_description;
    wxString                    m_baseClass;
    wxString                    m_includeFilename;
    wxImage                     m_image;
    bool                        m_couldNotLoad; // temporary, not saved
    wxString                    m_imageFilename;
    bool                        m_tileImage;
    int                         m_imageHAlignment;
    int                         m_imageVAlignment;
    wxString                    m_customArguments;
    wxString                    m_customCtorArguments; // Ctor-only args if different from m_customArguments
    wxString                    m_label; // Can contain e.g. %My property% to insert prop values
    wxString                    m_colour;
    wxString                    m_borderStyle;

    // These two are deprecated - no longer used
    wxString                    m_styles;
    wxString                    m_extraStyles;

    int                         m_defaultWidth;
    int                         m_defaultHeight;
    bool                        m_showInheritedProperties;
    bool                        m_isContainer;
    bool                        m_generateAttachUnknownControl;
    bool                        m_useExistingBaseClass; // Use an existing DB control for the base class
    bool                        m_useBaseClassInXRC;

    bool                        m_isBook;
    wxString                    m_bookPageClassName;

    wbCustomControlProperties   m_properties;
    wbCustomControlEvents       m_events;
};

/*!
 * wbCustomControlDefinitions
 */

class wbCustomControlDefinitions: public wxObject
{
public:
    wbCustomControlDefinitions(const wbCustomControlDefinitions& defs)
    {
        Copy(defs);
    }

    wbCustomControlDefinitions() {}
    ~wbCustomControlDefinitions()
    {
        Clear();
    }

    void Clear()
    {
        m_definitions.DeleteContents(true);
        m_definitions.Clear();
        m_definitions.DeleteContents(false);
    }

    void operator= (const wbCustomControlDefinitions& defs)
    {
        Copy(defs);
    }

    bool operator== (const wbCustomControlDefinitions& defs);

    void Copy(const wbCustomControlDefinitions& defs);

    wbCustomControlDefinition* FindDefinition(const wxString& name) const;

    /// Get all the names of the definitions
    bool GetNames(wxArrayString& names);

    void AddDefinition(wbCustomControlDefinition* def)
    {
        m_definitions.Append(def);
    }

    void RemoveDefinition(wbCustomControlDefinition* def)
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
    wbCustomControlDefinition* GetDefinition(size_t i) const { return (wbCustomControlDefinition*) m_definitions.Item(i)->GetData(); }

    // void SetFilename(const wxString& filename) { m_filename = filename; }
    // const wxString& GetFilename() const { return m_filename; }

    wxList      m_definitions;
    // wxString    m_filename;
};

#endif
    // _WB_WBCUSTOMCONTROL_H_

