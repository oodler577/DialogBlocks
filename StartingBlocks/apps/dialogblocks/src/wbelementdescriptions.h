/////////////////////////////////////////////////////////////////////////////
// Name:        wbelementdescriptions.h
// Purpose:     Element defaults and other description storage
// Author:      Julian Smart
// Modified by:
// Created:     2005-11-10
// RCS-ID:      $Id: wbelementdescriptions.h,v 1.12 2007/11/05 12:51:00 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBELEMENTDESCRIPTIONS_H_
#define _WB_WBELEMENTDESCRIPTIONS_H_

#include "wx/dynarray.h"

#include "symbols.h"
#include "propertyeditor/wbproperty.h"
#include "wbtoolkit.h"
#include "uiutils/besttoolbar.h"

#if wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE

#include <wx/aui/auibook.h>

#define wbPaletteNotebookClass wbAuiNotebookPalette

#else

#define wbPaletteNotebookClass wxBookCtrlBase

#endif

/**
  @class wbPaletteNotebookInfo

  Contains the notebook and the list of 

  */

class wbPaletteNotebookClass;

class wbPaletteNotebookInfo
{
public:
    wbPaletteNotebookInfo() { m_paletteNotebook = NULL; }

    void SetPaletteNotebook(wbPaletteNotebookClass* notebook) { m_paletteNotebook = notebook; }
    wbPaletteNotebookClass* GetPaletteNotebook() { return m_paletteNotebook; }

    wbPaletteNotebookClass*     m_paletteNotebook;
    wxList                      m_customToolbars;
};

class wxConfigBase;
class wbProxy;

#define wbStandardAppKind wxT("Standard")
#define wbiPhoneAppKind wxT("iPhone")
#define wbAnyAppKind wxEmptyString

/*
 * wbElementDescription
 * Holds information about a single element
 */

class wbElementDescription: public wxObject
{
public:
    wbElementDescription(const wbElementDescription& info)
    {
        Copy(info);
    }
    wbElementDescription(const wxString& category, const wxString& name, int id);

    void Copy(const wbElementDescription& info);

    void operator= (const wbElementDescription& info)
    {
        Copy(info);
    }
    bool operator== (const wbElementDescription& info) const;

    void Init();

    /// Initialise the properties
    void SetDefaultProperties();

    /// Apply defaults to the proxy
    void ApplyToProxy(wbProxy* proxy);

    /// Get full HTML description
    wxString GetHTMLDescription(int fontSize = -1) const;

    wbElementDescription& SetName(const wxString& name) { m_name = name; return *this; }
    wbElementDescription& SetAppKinds(const wxArrayString& names) { m_appKinds = names; return *this; }
    wbElementDescription& SetAlternateName(const wxString& name) { m_alternateName = name; return *this; }
    wbElementDescription& SetAccelerator(const wxString& accel) { m_accel = accel; return *this; }
    wbElementDescription& SetCategory(const wxString& cat) { m_category = cat; return *this; }
    wbElementDescription& SetUseDefaults(bool useDef) { m_useDefaults = useDef; return *this; }
    wbElementDescription& SetDescription(const wxString& descr) { m_description = descr; return *this; }
    wbElementDescription& SetDocTopic(const wxString& topic) { m_docTopic = topic; return *this; }
    wbElementDescription& SetHowTo(const wxString& howTo) { m_howTo = howTo; return *this; }
    wbElementDescription& SetId(int id) { m_id = id; return *this; }
    wbElementDescription& SetArgs(const wxString& args) { m_defaultArgs = args; return *this; }
    wbElementDescription& SetCustomCtrlBase(bool value) { m_customCtrlBaseClass = value; return *this; }
    wbElementDescription& SetBitmap(const wxBitmap& bitmap) { m_bitmap = bitmap; return *this; }
    wbElementDescription& SetVisibleInPalette(bool visible) { m_visibleInPalette = visible; return *this; }

    const wxString& GetName() const { return m_name; }
    const wxArrayString& GetAppKinds() const { return m_appKinds; }
    const wxString& GetAlternateName() const { return m_alternateName; }
    const wxString& GetAccelerator() const { return m_accel; }
    const wxString& GetCategory() const { return m_category; }
    bool GetUseDefaults() const { return m_useDefaults; }
    const wxString& GetDescription() const { return m_description; }
    const wxString& GetDocTopic() const { return m_docTopic; }
    const wxString& GetHowTo() const { return m_howTo; }
    int GetId() const { return m_id; }
    const wxString& GetDefaultArgs() const { return m_defaultArgs; }
    bool GetCustomCtrlBase() const { return m_customCtrlBaseClass; }
    const wxBitmap& GetBitmap() const { return m_bitmap; }
    bool GetVisibleInPalette() const { return m_visibleInPalette; }
    const wbProperties& GetProperties() const { return m_properties; }
    wbProperties& GetProperties() { return m_properties; }

    bool MatchesAppKind(const wxString& name) const;

    wxString        m_category;
    wxString        m_name; // Visible name
    wxString        m_alternateName; // Alternate name, used in search
    wxArrayString   m_appKinds; // The app kind names this applies to
    wxString        m_accel; // Accelerator
    wbProperties    m_properties;
    bool            m_useDefaults; // use defaults for this kind of element
    wxString        m_description;
    wxString        m_docTopic;     // doc in wxWidgets manual
    wxString        m_howTo;        // how to work with... topic in DialogBlocks manual
    wxString        m_defaultArgs; // appropriate default arguments, e.g. %PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%
    int             m_id;
    bool            m_customCtrlBaseClass; // can be used as a base class for custom controls
    wxBitmap        m_bitmap;
    bool            m_visibleInPalette;
};

/*!
 * wbElementDescriptions
 */

class wbElementDescriptions: public wxObject
{
public:
    wbElementDescriptions(const wbElementDescriptions& defs)
    {
        Copy(defs);
    }

    wbElementDescriptions();

    ~wbElementDescriptions()
    {
        Clear();
    }

    /// Add all known elements
    void Initialize();

    void Clear();

    void operator= (const wbElementDescriptions& defs)
    {
        Copy(defs);
    }

    bool operator== (const wbElementDescriptions& defs);

    void Copy(const wbElementDescriptions& defs);

    wbElementDescription* FindDescription(const wxString& name) const;

    // Find a description by id
    wbElementDescription* FindDescriptionById(int id) const;

    /// Adds an element
    wbElementDescription& AddElement(const wxString& category, const wxString& elementName, int id);
    wbElementDescription& AddElement(const wxString& moduleName, const wxString& category, const wxString& elementName, int id)
    {
        return AddElement(wbAppKindNames(moduleName), category, elementName, id);
    }
    wbElementDescription& AddElement(const wbAppKindNames& names, const wxString& category, const wxString& elementName, int id);

    void AddDescription(wbElementDescription* def);

    void RemoveDescription(wbElementDescription* def)
    {
        m_descriptions.DeleteObject(def);
    }

    /// Load defaults from file
    bool LoadDefaults(const wxString& filename);

    /// Save Defaults to file
    bool SaveDefaults(const wxString& filename);

    /// Load Defaults from config
    bool LoadDefaults(wxConfigBase& config);

    /// Save definitions to config
    bool SaveDefaults(wxConfigBase& config);

    /// Get the descriptions
    wxList& GetDefaults() { return m_descriptions; }

    /// Get the number of descriptions
    size_t GetCount() const { return m_descriptions.GetCount(); }

    /// Get the ith description
    wbElementDescription* GetDescription(size_t i) const { return (wbElementDescription*) m_descriptions.Item(i)->GetData(); }

    /// Get the default bitmap to use
    const wxBitmap& GetDefaultBitmap() const { return m_defaultBitmap; }

    /// Get all the categories
    bool GetCategories(wxArrayString& categories) const;

    /// Get all the descriptions for this category, also matching the application kind
    bool GetDescriptionsForCategory(const wxString& category, wxList& descriptions, const wxString& appKind) const;

    /// Add pages to a palette notebook
    bool AddPalettePages(wbPaletteNotebookClass* notebook, wxList& customToolBars, const wxString& appKind);

    /// Add a palette
    bool AddPalette(const wxBitmap& dropDownBitmap, wbPaletteNotebookClass* notebook, const wxString& category, const wxString& appKind);

    /// Populate the custom toolbar
    bool PopulateCustomToolBar(wbPaletteNotebookClass* notebook, wxList& customToolBars);

    /// Populate the tasks menu
    bool CreateTasksMenu(wxMenu* menu);

    /// Returns the array of objects that can create proxy objects
    wbToolkitArray& GetToolkitModules() { return m_toolkits; }

    /// Gets a toolkit object
    wbToolkit* GetToolkitModule(int i) const { return m_toolkits[i]; }

    /// Add a proxy toolkit object
    void AddToolkitModule(wbToolkit* toolkit) { m_toolkits.Add(toolkit); }

    /// Clear the proxy toolkit objects
    void ClearToolkitModules();

    /// Find the named toolkit object
    wbToolkit* FindToolkitModule(const wxString& name);

    /// Called to create a proxy given an identifier. Return the proxy in newProxy,
    /// and return false only if not processed.
    virtual bool CreateProxy(const wxString& paletteModuleName, int id, wbDialogDocument* doc, wbProxy** newProxy);

    /// Called to create a proxy given an identifier. Return the proxy in newProxy,
    /// and return false only if not processed.
    virtual bool CreateProxy(int id, wbDialogDocument* doc, wbProxy** newProxy);

private:
    wxList      m_descriptions;
    wxBitmap    m_defaultBitmap;

    // An array of the objects that can create proxy objects
    wbToolkitArray m_toolkits;
};

/*!
 * Toolbar implementation for palette
 */

class wbPaletteToolBar: public wxBestToolBar
{
    DECLARE_CLASS(wbPaletteToolBar)
public:
    wbPaletteToolBar(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long style = wxTB_HORIZONTAL|wxNO_BORDER):
      wxBestToolBar(parent, id, pos, sz, style)
    {
        Init();
    }
    ~wbPaletteToolBar();

    void Init();

    void SetControlMenu(wxMenu* menu);

    void OnControlDropDown(wxCommandEvent& event);

    wxWindowID GetDropDownButtonId() { return m_commandId; }

protected:
    wxMenu*     m_controlMenu;
    wxWindowID  m_commandId;
};



#endif
    // _WB_WBELEMENTDESCRIPTIONS_H_

