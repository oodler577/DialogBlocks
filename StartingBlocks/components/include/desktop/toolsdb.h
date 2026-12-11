/////////////////////////////////////////////////////////////////////////////
// Name:        toolsdb.h
// Purpose:     Stores tool definitions
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-01
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _TOOLSDB_H_
#define _TOOLSDB_H_

#include "pinboard/pinboarddata.h"

class wxIconPinboardShape;
class wxClockShape;
class wxDesktopCtrl;

#define TOOLSDB_ID_TOOL_MENU_FIRST 3000

typedef enum {
    wxTOOL_LAUNCH_UNKNOWN,
    wxTOOL_LAUNCH_FAILED,
    wxTOOL_LAUNCH_INTERNAL,
    wxTOOL_LAUNCH_EXTERNAL
} wxToolLaunchType;

class wxTool;

class wxToolsDB: public wxObject
{
public:
    wxToolsDB() { Init(); }
    ~wxToolsDB();

    void Init();
    virtual void Clear();

    virtual wxToolLaunchType Launch(wxWindow* parentWindow, wxTool& tool) = 0;

    /// Load an appropriate tool image
    static bool LoadDocumentImage(const wxString& location, wxImage& image, const wxSize& iconSize);

    /// Load an icon from the application resource
    virtual bool LoadToolImage(const wxString& location, wxImage& image) = 0;

    /// Get a default icon
    virtual wxImage GetDefaultIcon() = 0;

    /// Reset the translations in the existing tools
    virtual void ResetToolTranslations() = 0;

    /// Load and initialize tools
    virtual void LoadAndInitializeTools() = 0;

    /// Adapt to light or dark mode
    virtual void AdaptToLightOrDarkMode() = 0;

    /// Clear and reinitialize tools
    virtual void ClearAndInitializeTools() = 0;

    /// Reset visual properties to factory defaults
    virtual void ResetVisualProperties() = 0;

    /// Regenerate the tool menu
    virtual void RegenerateToolMenu() = 0;

    /// Edit the tool properties
    virtual bool EditToolProperties(wxTool* tool, wxWindow* parent) = 0;

    /// Create a desktop control for placing tools on
    virtual wxDesktopCtrl* CreateDesktopCtrl(wxWindow* parent) = 0;

    int GetCount() const;
    wxTool* GetTool(int i) const;

    // Finds a tool by title
    wxTool* GetTool(const wxString& title) const;

    // Finds a tool by location or tool id
    wxTool* GetToolByLocation(const wxString& location) const;
    
    // Finds a tool by location or menu id
    wxTool* GetToolById(long id) const;

    // Move tools from the list to the actual tool DB
    bool AddToolsFromList(wxList& tools, wxWindow* win);

    virtual void FindIconTools(wxList& tools) const;
    virtual wxIconPinboardShape* FindShapeFromTool(wxTool* tool);
    virtual wxIconPinboardShape* CreateShapeForTool(const wxTool& tool, wxWindow* win);
    virtual bool RefreshShape(wxWindow* win, wxIconPinboardShape* shape);

    virtual wxClockShape* FindClock() const;

    // The standard overall icon size, which will be scaled appropriately
    // for the display DPI. This is larger than the standard image size.
    const wxSize& GetStandardIconSize() const { return m_standardIconSize; }
    void SetStandardIconSize(const wxSize& sz) { m_standardIconSize = sz; }

    // The actual overall icon size.
    const wxSize& GetIconSize() const { return m_iconSize; }
    void SetIconSize(const wxSize& sz) { m_iconSize = sz; }

    void SetBitmapScaling(double scaling) { m_bitmapScaling = scaling; }
    double GetBitmapScaling() const { return m_bitmapScaling; }

    /// Scale the icon size according to the current window DPI
    void ScaleIconSize(wxWindow* win);

    // The standard icon image size, which will be scaled appropriately
    // for the display DPI.
    const wxSize& GetStandardIconImageSize() const { return m_standardIconImageSize; }
    void SetStandardIconImageSize(const wxSize& sz) { m_standardIconImageSize = sz; }

    // The actual icon image size.
    const wxSize& GetIconImageSize() const { return m_iconImageSize; }
    void SetIconImageSize(const wxSize& sz) { m_iconImageSize = sz; }

    void AddTool(wxTool* tool, wxWindow* win);
    void RemoveTool(wxTool* tool);
    void DeleteTool(wxTool* tool);

    const wxPinboardData& GetDesktopData() const { return m_desktopData; }
    wxPinboardData& GetDesktopData() { return m_desktopData; }

    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }
    wxRichTextStyleSheet* GetScaledStyleSheet() const { return m_scaledStyleSheet; }

    wxPinboardData          m_desktopData;
    wxRichTextStyleSheet*   m_styleSheet;
    wxRichTextStyleSheet*   m_scaledStyleSheet;
    wxSize                  m_iconSize;
    wxSize                  m_iconImageSize;
    double                  m_bitmapScaling; // For Cocoa and GTK+3, may be > 1.0

    wxSize                  m_standardIconSize;
    wxSize                  m_standardIconImageSize;
};

//----------------------------------------------------------------------------
// wxTool
//----------------------------------------------------------------------------

class wxTool: public wxObject
{
public:
    // constructors and destructors
    wxTool() { Init(); }
    wxTool(const wxTool& tool) { Init(); Copy(tool); }

    void Init();
    void Copy(const wxTool& tool);
    void operator= (const wxTool& tool) { Copy(tool); }
    bool operator== (const wxTool& tool) const;

    wxString MakeHtml();
    wxToolLaunchType Launch(wxWindow* parentWindow, wxToolsDB& db);

    void SetLocation(const wxString& location);

    wxString GetUntranslatedLocation() const;
    wxString GetTranslatedLocation() const;

    static long GetToolMenuId() { return sm_toolMenuId; }
    static void SetToolMenuId(long id) { sm_toolMenuId = id; }

    /// Allocates menu id
    void AllocateId();

    /// The tool id, or location if no id
    wxString GetEffectiveId() const { return m_toolId.IsEmpty() ? m_location : m_toolId; }
 
    // If present, provides constant identifier compared with location which might change
    const wxString& GetToolId() const { return m_toolId; }
    void SetToolId(const wxString& id) { m_toolId = id; }

    wxString    m_title;
    wxString    m_description;
    wxString    m_location;
    wxString    m_untranslatedLocation;
    wxString    m_smallIconLocation;
    wxString    m_largeIconLocation;
    wxString    m_type;  // Document, Tool, ...
    wxString    m_toolId; // If present, provides constant identifier compared with location which might change
    bool        m_showInCafe;
    bool        m_showInToolBar;
    long        m_menuId;

    static long sm_toolMenuId;
};

#endif
    // _TOOLSDB_H_
