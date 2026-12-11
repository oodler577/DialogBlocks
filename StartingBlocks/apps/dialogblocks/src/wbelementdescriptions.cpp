/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementdescriptions.cpp
// Purpose:     Element defaults and other description storage
// Author:      Julian Smart
// Modified by:
// Created:     2005-11-10
// RCS-ID:      $Id: wbelementdescriptions.cpp,v 1.20 2007/12/21 08:40:42 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <math.h>

#include <wx/fileconf.h>

#include "symbols.h"

#include "wbproxy.h"
#include "dialogblocks.h"
#include "wbmodule.h"
#include "wbdocview.h"
#include "wbutils.h"
#include "wbelementdescriptions.h"

#include "wbtoolkit_standard.h"

#if wbUSE_IPHONE
#include "wbtoolkit_iphone.h"
#endif

#include "bitmaps/button24x24.xpm"
#include "bitmaps/customctrl24x24.xpm"

/// Drop-down
#include "bitmaps/dropdown24x24.xpm"

/*!
 * wbElementDescription
 * Holds information about an element (window or sizer)
 */

wbElementDescription::wbElementDescription(const wxString& category, const wxString& name, int id)
{
    Init();
    
    m_category = category;
    m_name = name;
    m_id = id;
    m_defaultArgs = wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%");

    if (m_category != wxT("Custom") && m_category != wxT("Tasks"))
    {
        m_docTopic = name.BeforeFirst(wxT(' '));
    }
}

void wbElementDescription::Init()
{
    m_useDefaults = false;
    m_customCtrlBaseClass = false;
    m_visibleInPalette = true;
}

void wbElementDescription::Copy(const wbElementDescription& info)
{
    m_name = info.m_name;
    m_appKinds = info.m_appKinds;
    m_alternateName = info.m_alternateName;
    m_category = info.m_category;
    m_properties = info.m_properties;
    m_useDefaults = info.m_useDefaults;
    m_description = info.m_description;
    m_docTopic = info.m_docTopic;
    m_howTo = info.m_howTo;
    m_id = info.m_id;
    m_defaultArgs = info.m_defaultArgs;
    m_customCtrlBaseClass = info.m_customCtrlBaseClass;
    m_bitmap = info.m_bitmap;
    m_visibleInPalette = info.m_visibleInPalette;
    m_accel = info.m_accel;
}

bool wbElementDescription::operator== (const wbElementDescription& def) const
{
    return (
        m_name == def.m_name &&
        m_alternateName == def.m_alternateName &&
        m_accel == def.m_accel &&
        m_category == def.m_category &&
        m_description == def.m_description &&
        m_useDefaults == def.m_useDefaults &&
        m_docTopic == def.m_docTopic &&
        m_howTo == def.m_howTo &&
        m_defaultArgs == def.m_defaultArgs &&
        m_customCtrlBaseClass == def.m_customCtrlBaseClass &&
        m_id == def.m_id &&
        m_visibleInPalette == def.m_visibleInPalette
        );
}

void wbElementDescription::SetDefaultProperties()
{
    m_properties.Clear();

    m_properties.AddProperty(
        new wbProperty(
        wxT("The X position. -1 indicates the default position."),
        wxVariant((long) -1, wxT("X")),
        wxT("") // editor
        ));
    
    m_properties.AddProperty(
        new wbProperty(
        wxT("The Y position. -1 indicates the default position."),
        wxVariant((long) -1, wxT("Y")),
        wxT("") // editor
        ));
    m_properties.AddProperty(
        new wbProperty(
        _("The item width. Set this to -1 to use the default width."),
        wxVariant((long) -1, wxT("Width"))));
    
    m_properties.AddProperty(
        new wbProperty(
        _("The item height. Set this to -1 to use the default height."),
        wxVariant((long) -1, wxT("Height"))));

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
    
    m_properties.AddProperty(prop);
    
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
    
    m_properties.AddProperty(prop);
    
    m_properties.AddProperty(new wbProperty(
        wxT("Amount that the item can stretch in its main orientation. Zero if it cannot stretch."),
        wxVariant((long) 0, wxT("Stretch factor"))));
    
    m_properties.AddProperty(new wbProperty(
        wxT("The border size."),
        wxVariant((long) 5, wxT("Border"))));
    
    m_properties.AddProperty(
        new wbProperty(
        wxT("Check to use a left border."),
        wxVariant((bool) true, wxT("wxLEFT")),
        wxT(""), // editor
        wxT("border-style"), // group name
        wxT(""), // exclusivity group name
        wxLEFT));
    
    m_properties.AddProperty(
        new wbProperty(
        wxT("Check to use a right border."),
        wxVariant((bool) true, wxT("wxRIGHT")),
        wxT(""), // editor
        wxT("border-style"), // group name
        wxT(""), // exclusivity group name
        wxRIGHT));
    
    m_properties.AddProperty(
        new wbProperty(
        wxT("Check to use a top border."),
        wxVariant((bool) true, wxT("wxTOP")),
        wxT(""), // editor
        wxT("border-style"), // group name
        wxT(""), // exclusivity group name
        wxTOP));
    
    m_properties.AddProperty(
        new wbProperty(
        wxT("Check to use a bottom border."),
        wxVariant((bool) true, wxT("wxBOTTOM")),
        wxT(""), // editor
        wxT("border-style"), // group name
        wxT(""), // exclusivity group name
        wxBOTTOM));
    
    m_properties.AddProperty(
        new wbProperty(
        wxT("Keeps the element's aspect ratio when resizing."),
        wxVariant((bool) false, wxT("wxSHAPED")),
        wxT(""), // editor
        wxT("sizer-flag"), // group name
        wxT(""), // exclusivity group name
        wxSHAPED));
    
    wbProperty* adjustMinSizeProp = m_properties.AddProperty(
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
    
    wbProperty* fixedMinSizeProp = m_properties.AddProperty(
        new wbProperty(
        wxT("Prevents the minimal size of the control from being dynamically adjusted to the value returned by its GetAdjustedBestSize(). This is only available from wxWidgets 2.5.2 and above."),
        wxVariant((bool) false, wxT("wxFIXED_MINSIZE")),
        wxT(""), // editor
        wxT("sizer-flag"), // group name
        wxT("min-size"), // exclusivity group name
        wxFIXED_MINSIZE));
    
    fixedMinSizeProp->SetMinMaxVersion(wxT("2.5.2"), wxT(""));
}

/// Apply defaults to the proxy
void wbElementDescription::ApplyToProxy(wbProxy* proxy)
{
    if (m_useDefaults)
    {
        size_t i;
        for (i = 0; i < m_properties.GetCount(); i++)
        {
            wbProperty* prop = m_properties.GetNth(i);
            wbProperty* otherProp = proxy->GetProperties().FindProperty(prop->GetName());
            if (otherProp)
            {
                otherProp->GetVariant() = prop->GetVariant();
            }
        }
    }
}

bool wbElementDescription::MatchesAppKind(const wxString& name) const
{
    return (name.IsEmpty() || m_appKinds.GetCount() == 0 || m_appKinds.Index(name) != wxNOT_FOUND);
}

/// Get full HTML description
wxString wbElementDescription::GetHTMLDescription(int fontSize) const
{
    wxString html(wxString::Format(wxT("<html><body><font size=%d><b>"), fontSize));
    html += m_name;
    html += wxT("</b>");
    
    if (!m_accel.IsEmpty())
    {
        html += wxT(" (");
        html += m_accel;
        html += wxT(")");
    }

    html += wxT("<p>");
    
    // TODO: Translation
    
    wxString topic, description, howTo;
    
    if (GetCategory() == wxT("Custom") && wxGetApp().GetCustomControlDefinitions().FindDefinition(GetName()))
    {
        wbCustomControlDefinition* cDef = wxGetApp().GetCustomControlDefinitions().FindDefinition(GetName());
        description = cDef->m_description;
        howTo = _("How to work with custom controls");
    }
    else
    {
        topic = m_docTopic;
        description = m_description;
        howTo = m_howTo;
    }
    
    if (!description.IsEmpty())
        html += description + wxT("<p>");
    if (!topic.IsEmpty())
        html += wxT("<a href=\"topic:") + topic + wxT("\">Further information</a><br>");
    if (!howTo.IsEmpty())
        html += wxT("<a href=\"topic:") + howTo + wxT("\">How to work with this element</a>");
    
    html += wxT("</font></body></html>");

    return html;
}

/*!
 * wbElementDescriptions
 */

wbElementDescriptions::wbElementDescriptions()
{
}

void wbElementDescriptions::Clear()
{
    wxObjectList::compatibility_iterator node = m_descriptions.GetFirst();
    while (node)
    {
        wbElementDescription* def = (wbElementDescription*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();
        delete def;
        delete node;

        node = next;
    }

    ClearToolkitModules();
}

// Find a description by id
wbElementDescription* wbElementDescriptions::FindDescriptionById(int id) const
{
    wxObjectList::compatibility_iterator node = m_descriptions.GetFirst();
    while (node)
    {
        wbElementDescription* def = (wbElementDescription*) node->GetData();
        if (def->m_id == id)
            return def;
        node = node->GetNext();
    }
    return NULL;
}

wbElementDescription* wbElementDescriptions::FindDescription(const wxString& name) const
{
    wxObjectList::compatibility_iterator node = m_descriptions.GetFirst();
    while (node)
    {
        wbElementDescription* def = (wbElementDescription*) node->GetData();
        if (def->m_name == name  || def->m_alternateName == name)
            return def;
        node = node->GetNext();
    }
    return NULL;
}

void wbElementDescriptions::Copy(const wbElementDescriptions& defs)
{
    Clear();

    wxObjectList::compatibility_iterator node = defs.m_descriptions.GetFirst();
    while (node)
    {
        wbElementDescription* def = (wbElementDescription*) node->GetData();
        AddDescription( new wbElementDescription(* def) );
        node = node->GetNext();
    }
}

bool wbElementDescriptions::operator== (const wbElementDescriptions& defs)
{
    if (m_descriptions.GetCount() != defs.m_descriptions.GetCount())
        return false;
    wxObjectList::compatibility_iterator node1 = m_descriptions.GetFirst();
    wxObjectList::compatibility_iterator node2 = defs.m_descriptions.GetFirst();
    while (node1 && node2)
    {
        wbElementDescription* def1 = (wbElementDescription*) node1->GetData();
        wbElementDescription* def2 = (wbElementDescription*) node2->GetData();
        if (!(*def1 == *def2))
            return false;

        node1 = node1->GetNext();
        node2 = node2->GetNext();
    }
    return true;
}

void wbElementDescriptions::AddDescription(wbElementDescription* def)
{
    if (!def->GetBitmap().Ok())
        def->SetBitmap(m_defaultBitmap);

    m_descriptions.Append(def);
}

/// Adds an element
wbElementDescription& wbElementDescriptions::AddElement(const wxString& category, const wxString& elementName, int id)
{
    wbElementDescription* descr = new wbElementDescription(category, elementName, id);

    AddDescription(descr);

    return *descr;
}

/// Adds an element
wbElementDescription& wbElementDescriptions::AddElement(const wbAppKindNames& names, const wxString& category, const wxString& elementName, int id)
{
    wbElementDescription* descr = new wbElementDescription(category, elementName, id);
    descr->SetAppKinds(names.GetStrings());

    AddDescription(descr);

    return *descr;
}

/// Load definitions from file
bool wbElementDescriptions::LoadDefaults(const wxString& filename)
{
    if (!wxFileExists(filename))
        return false;

    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    config.SetPath(wxT("/"));

    return LoadDefaults(config);
}

/// Save definitions to file
bool wbElementDescriptions::SaveDefaults(const wxString& filename)
{
    if (wxFileExists(filename))
        wxRemoveFile(filename);

    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    return SaveDefaults(config);
}

/// Load definitions from config
bool wbElementDescriptions::LoadDefaults(wxConfigBase& config)
{
    config.SetExpandEnvVars(false);

    long index;
    wxString groupname;
    bool bResult = config.GetFirstGroup(groupname, index);
    while (bResult)
    {
        wxASSERT(!groupname.IsEmpty());
        config.SetPath(groupname);
        
        wxString category;
        config.Read(wxT("CategoryName"), & category);
        
        if (category != wxT("Tasks"))
        {            
            wbElementDescription* def = FindDescription(groupname);
            
            if (!def)
            {
                def = new wbElementDescription(wxEmptyString, groupname, wxID_ANY);
                if (!def->GetBitmap().Ok())
                    def->SetBitmap(m_defaultBitmap);
                m_descriptions.Append(def);
            }            
            
            if (def)
            {
                if (def->m_category.IsEmpty())
                    def->m_category = category;
                
                def->SetDefaultProperties();
                
                config.Read(wxT("UseDefaults"), & def->m_useDefaults);

                wxString moduleNames;
                config.Read(wxT("AppKinds"), & moduleNames);
                def->SetAppKinds(wbStringToArray(moduleNames));
                
                size_t i;
                for (i = 0; i < def->m_properties.GetCount(); i++)
                {
                    wbProperty* prop = def->m_properties.GetNth(i);
                    if (prop->GetVariant().IsType(wxT("string")))
                    {
                        wxString str;
                        config.Read(prop->GetVariant().GetName(), & str);
                        prop->GetVariant() = str;
                    }
                    else if (prop->GetVariant().IsType(wxT("bool")))
                    {
                        bool val = false;
                        config.Read(prop->GetVariant().GetName(), & val);
                        prop->GetVariant() = val;
                    }
                    else if (prop->GetVariant().IsType(wxT("long")))
                    {
                        long val = 0;
                        config.Read(prop->GetVariant().GetName(), & val);
                        prop->GetVariant() = val;
                    }
                    else if (prop->GetVariant().IsType(wxT("double")))
                    {
                        double val = 0.0;
                        config.Read(prop->GetVariant().GetName(), & val);
                        prop->GetVariant() = val;
                    }
                    else
                    {
                        wxString type = prop->GetVariant().GetType();
                        wxASSERT(false);
                        wxLogError(wxString::Format(wxT("Type %s was not recognised"), type.c_str()));
                    }
                }
            }
            
        }

        // Step out of groupname
        config.SetPath(wxT(".."));
        
        bResult = config.GetNextGroup(groupname, index);
    }
    return true;
}

/// Save definitions to config
bool wbElementDescriptions::SaveDefaults(wxConfigBase& config)
{
    wxObjectList::compatibility_iterator node = m_descriptions.GetFirst();
    while (node)
    {
        wbElementDescription* def = (wbElementDescription*) node->GetData();

        if (def->GetName() != wxT("Tasks"))
        {
            config.SetPath(def->m_name);
            
            config.Write(wxT("CategoryName"), def->m_category);
            config.Write(wxT("UseDefaults"), def->m_useDefaults);
            config.Write(wxT("AppKinds"), wbArrayToString(def->m_appKinds));
            
            size_t i;
            for (i = 0; i < def->m_properties.GetCount(); i++)
            {
                wbProperty* prop = def->m_properties.GetNth(i);
                if (prop->GetVariant().IsType(wxT("string")))
                {
                    config.Write(prop->GetVariant().GetName(), prop->GetVariant().GetString());
                }
                else if (prop->GetVariant().IsType(wxT("bool")))
                {
                    config.Write(prop->GetVariant().GetName(), prop->GetVariant().GetBool());
                }
                else if (prop->GetVariant().IsType(wxT("long")))
                {
                    config.Write(prop->GetVariant().GetName(), prop->GetVariant().GetLong());
                }
                else if (prop->GetVariant().IsType(wxT("double")))
                {
                    config.Write(prop->GetVariant().GetName(), prop->GetVariant().GetDouble());
                }
                else
                {
                    wxString type = prop->GetVariant().GetType();
                    wxASSERT(false);
                    wxLogError(wxString::Format(wxT("Type %s was not recognised"), type.c_str()));
                }
                
            }
            
            // Step out of definition
            config.SetPath(wxT(".."));
        }
        
        node = node->GetNext();
    }

    return true;
}

/// Get all the categories
bool wbElementDescriptions::GetCategories(wxArrayString& categories) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wbElementDescription* descr = GetDescription(i);

        if (categories.Index(descr->GetCategory()) == wxNOT_FOUND)
            categories.Add(descr->GetCategory());
    }

    return true;
}

/// Get all the descriptions for this category
bool wbElementDescriptions::GetDescriptionsForCategory(const wxString& category, wxList& descriptions, const wxString& appKind) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wbElementDescription* descr = GetDescription(i);

        if (descr->GetCategory() == category && descr->MatchesAppKind(appKind))
            descriptions.Append(descr);
    }

    return true;
}

/// Add a palette
bool wbElementDescriptions::AddPalette(const wxBitmap& dropDownBitmap, wbPaletteNotebookClass* notebook, const wxString& category, const wxString& appKind)
{
    wxList descriptions;
    GetDescriptionsForCategory(category, descriptions, appKind);
    if (descriptions.GetCount() == 0)
        return false;
    
    wxMenu* controlMenu = new wxMenu;
    
    int paletteStyle = BESTTOOLBARDEFAULTSTYLE|wxNO_BORDER;
    wbPaletteToolBar* toolBar = new wbPaletteToolBar(notebook, wxID_ANY, wxDefaultPosition, wxDefaultSize, paletteStyle);
    toolBar->SetToolBitmapSize(wxSize(24,24));
#if defined(__WXMSW__) && !wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE
    wxNotebook* nb = wxDynamicCast(notebook, wxNotebook);
    if (nb)
        toolBar->SetBackgroundColour(nb->GetThemeBackgroundColour());
#endif
    toolBar->SetName(category);
    
    toolBar->AddTool(toolBar->GetDropDownButtonId(), _("All"), dropDownBitmap, _("All"));
    
    for (wxObjectList::compatibility_iterator node = descriptions.GetFirst(); node; node = node->GetNext())
    {
        wbElementDescription* descr = (wbElementDescription*) node->GetData();
        if (descr->GetVisibleInPalette())
        {
            wxString tooltip(descr->GetName());
            if (!descr->GetAccelerator().IsEmpty())
            {
                tooltip += wxT(" (");
                tooltip += descr->GetAccelerator();
                tooltip += wxT(")");
            }
            
            toolBar->AddTool(descr->GetId(), descr->GetName(), descr->GetBitmap(), tooltip);
            controlMenu->Append(descr->GetId(), descr->GetName());
        }
    }
    
    toolBar->SetControlMenu(controlMenu);
    toolBar->Realize();
    notebook->AddPage(toolBar, category);

    return true;
}

/// Add pages to a palette notebook
bool wbElementDescriptions::AddPalettePages(wbPaletteNotebookClass* notebook, wxList& customToolBars, const wxString& appKind)
{
    wxArrayString categories;
    GetCategories(categories);

    wxBitmap dropDownBitmap(dropdown24x24_xpm);

    // Remove custom category as we'll deal with it separately
    categories.Remove(wxT("Custom"));

    // Ditto Tasks
    categories.Remove(wxT("Tasks"));

    size_t i;

    for (i = 0; i < categories.GetCount(); i++)
    {
        wxString category = categories[i];

        AddPalette(dropDownBitmap, notebook, category, appKind);
    }

    PopulateCustomToolBar(notebook, customToolBars);

    /// Now do tasks
    AddPalette(dropDownBitmap, notebook, wxT("Tasks"), wxEmptyString);

    return true;
}

bool wbElementDescriptions::PopulateCustomToolBar(wbPaletteNotebookClass* notebook, wxList& customToolBars)
{
    wxBitmap dropDownBitmap(dropdown24x24_xpm);

    int maxToolCount = 20;
    pmGetProjectManager().GetConfigValue(wxT("General/CustomPaletteToolCount"), maxToolCount);
    double customCtrlCount = (double) wxGetApp().GetCustomControlDefinitions().GetCount();
    size_t customToolBarCount = (int) ceil(((customCtrlCount + 1.0) / double(maxToolCount)));

    size_t j;
    int currentCustomTool = 0;

    for (j = 0; j < customToolBarCount; j++)
    {
        wxMenu* controlMenu;
        controlMenu = new wxMenu;

        wbPaletteToolBar* toolBar = NULL;
        bool addPage = false;
        wxString pageName;
        if (customToolBars.GetCount() > j)
        {
            toolBar = (wbPaletteToolBar*) customToolBars.Item(j)->GetData();
            toolBar->ClearTools();
        }
        else
        {
            toolBar = new wbPaletteToolBar(notebook, wxID_ANY, wxDefaultPosition, wxDefaultSize);
            toolBar->SetToolBitmapSize(wxSize(24,24));
#if defined(__WXMSW__) && !wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE
            wxNotebook* nb = wxDynamicCast(notebook, wxNotebook);
            if (nb)
                toolBar->SetBackgroundColour(nb->GetThemeBackgroundColour());
#endif
            if (customToolBarCount == 1)
                pageName = _("Custom");
            else
                pageName = wxString::Format(_("Custom %d"), (j+1));

            toolBar->SetName(pageName);

            customToolBars.Append(toolBar);

            addPage = true;
        }

        toolBar->AddTool(toolBar->GetDropDownButtonId(), _("All"), dropDownBitmap, _("All"));

        if (j == 0)
        {
            // Add foreign window
            wbElementDescription* descr = FindDescription(wxT("Foreign Window"));
            if (descr && descr->GetVisibleInPalette())
            {
                wxString tooltip(descr->GetName());
                if (!descr->GetAccelerator().IsEmpty())
                {
                    tooltip += wxT(" (");
                    tooltip += descr->GetAccelerator();
                    tooltip += wxT(")");
                }
                toolBar->AddTool(descr->GetId(), descr->GetName(), descr->GetBitmap(), tooltip);
                controlMenu->Append(descr->GetId(), descr->GetName());
            }
        }
        
        wxBitmap customCtrlBitmap(customctrl24x24_xpm);

        int noCustomCtrlsToAdd = maxToolCount;
        // Put one less on the first toolbar
        if (j == 0)
            noCustomCtrlsToAdd --;

        if ((currentCustomTool + noCustomCtrlsToAdd) > (int) wxGetApp().GetCustomControlDefinitions().GetCount())
        {
            noCustomCtrlsToAdd = wxGetApp().GetCustomControlDefinitions().GetCount() - currentCustomTool;
        }
        
        size_t i;
        for (i = currentCustomTool; i < (size_t) (currentCustomTool + noCustomCtrlsToAdd); i++)
        {
            wxBitmap bitmap;
            wbCustomControlDefinition* controlDef = wxGetApp().GetCustomControlDefinitions().GetDefinition(i);
            controlDef->LoadImage();
            
            if (controlDef->m_image.Ok())
            {
                const int toolSize = 24;
                
                wxImage image(controlDef->m_image);
                if (image.GetWidth() > toolSize && image.GetHeight() > toolSize)
                {
                    double scaleFactor = ((double) toolSize) / (double) ((wxMax(image.GetWidth(), image.GetHeight())));
                    int newW = (int) (image.GetWidth() * scaleFactor + 0.5);
                    int newH = (int) (image.GetHeight() * scaleFactor + 0.5);
                    image.Rescale(newW, newH);
                }
                
                if (image.Ok())
                {
                    wxColour transparentColour(255, 0, 255);
                    
                    {
                        wxBitmap bmp(image);
                        
                        bitmap = wxBitmap(24,24);
                        wxMemoryDC dc;
                        dc.SelectObject(bitmap);
                        dc.SetBackground(wxBrush(transparentColour));
                        dc.Clear();
                        
                        int x = (image.GetWidth() - toolSize)/2;
                        int y = (image.GetHeight() - toolSize)/2;
                        
                        dc.DrawBitmap(bmp, x, y);
                        dc.SelectObject(wxNullBitmap);
                    }
                    
                    bitmap.SetMask(new wxMask(bitmap, transparentColour));
                }
            }
            
            if (!bitmap.Ok() && controlDef->m_useExistingBaseClass && !controlDef->m_baseClass.IsEmpty())
            {
                wbElementDescription* baseDescr = FindDescription(controlDef->m_baseClass);
                if (baseDescr)
                    bitmap = baseDescr->GetBitmap();
            }
            if (!bitmap.Ok())
                bitmap = customCtrlBitmap;
            toolBar->AddTool(i + wbID_NEW_CUSTOM_CONTROL_START, controlDef->m_name, bitmap, controlDef->m_name);
            controlMenu->Append(i + wbID_NEW_CUSTOM_CONTROL_START, controlDef->m_name);
        }

        currentCustomTool = i;
        
        toolBar->SetControlMenu(controlMenu);
        toolBar->Realize();

        if (addPage)
            notebook->AddPage(toolBar, pageName);
    }

    // Clear any remaining unused toolbars
    for (j = customToolBarCount; j < customToolBars.GetCount(); j++)
    {
        wxBestToolBar* toolBar = (wxBestToolBar*) customToolBars.Item(j)->GetData();
        toolBar->ClearTools();
    }

    return true;
}

/// Populate the tasks menu
bool wbElementDescriptions::CreateTasksMenu(wxMenu* menu)
{
    wxList descriptions;
    GetDescriptionsForCategory(wxT("Tasks"), descriptions, wxEmptyString);

    for (size_t i = 0; i < descriptions.GetCount(); i++)
    {
        wbElementDescription* descr = (wbElementDescription*) descriptions.Item(i)->GetData();
        menu->Append(descr->GetId(), descr->GetName(), descr->GetDescription());
    }

    return true;
}

/// Add all known elements
void wbElementDescriptions::Initialize()
{
    Clear();

    wbToolkit* toolkit1 = new wbStandardToolkit;
    toolkit1->AddElements(this);
    AddToolkitModule(toolkit1);

#if wbUSE_IPHONE
    wbToolkit* toolkit2 = new wbIPhoneToolkit;
    toolkit2->AddElements(this);
    AddToolkitModule(toolkit2);
#endif

    m_defaultBitmap = wxBitmap(button24x24_xpm);
    
}

// Clear the proxy toolkit objects
void wbElementDescriptions::ClearToolkitModules()
{
    size_t i;
    for (i = 0; i < m_toolkits.GetCount(); i++)
    {
        wbToolkit* toolkit = m_toolkits[i];
        delete toolkit;
    }
    m_toolkits.Clear();
}

// Find the named toolkit object
wbToolkit* wbElementDescriptions::FindToolkitModule(const wxString& name)
{
    size_t i;
    for (i = 0; i < m_toolkits.GetCount(); i++)
    {
        wbToolkit* toolkit = m_toolkits[i];
        if (toolkit->GetAppKind() == name)
            return toolkit;
    }
    return NULL;
}

// Called to create a proxy given an identifier. Return the proxy in newProxy,
// and return false only if not processed.
bool wbElementDescriptions::CreateProxy(const wxString& paletteModuleName, int id, wbDialogDocument* doc, wbProxy** newProxy)
{
    wbToolkit* toolkit = FindToolkitModule(paletteModuleName);
    if (toolkit)
        return toolkit->CreateProxy(this, id, doc, newProxy);
    else
        return false;
}

// Called to create a proxy given an identifier. Return the proxy in newProxy,
// and return false only if not processed.
bool wbElementDescriptions::CreateProxy(int id, wbDialogDocument* doc, wbProxy** newProxy)
{
    // TODO: use current palette module selection
    wbToolkit* toolkit = FindToolkitModule(wbStandardPaletteModule);
    if (toolkit)
        return toolkit->CreateProxy(this, id, doc, newProxy);
    else
        return false;
}


/*!
 * Toolbar implementation for palette
 */

IMPLEMENT_CLASS(wbPaletteToolBar, wxBestToolBar)

wbPaletteToolBar::~wbPaletteToolBar()
{
    if (m_controlMenu)
        delete m_controlMenu;
}

void wbPaletteToolBar::Init()
{
    m_commandId = wxNewId();
    m_controlMenu = NULL;

    Connect(m_commandId, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(wbPaletteToolBar::OnControlDropDown));
}

void wbPaletteToolBar::SetControlMenu(wxMenu* menu)
{
    if (m_controlMenu)
        delete m_controlMenu;
    m_controlMenu = menu;
}

void wbPaletteToolBar::OnControlDropDown(wxCommandEvent& event)
{
    if (m_controlMenu)
    {
        wxPoint pt = wxGetMousePosition();
        wxPoint ptClient = ScreenToClient(pt);
        PopupMenu(m_controlMenu, ptClient);
    }
}
