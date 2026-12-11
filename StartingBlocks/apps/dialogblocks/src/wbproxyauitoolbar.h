/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxytoolbar.h
// Purpose:     Toolbar proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2003-11-22
// RCS-ID:      $Id: wbproxytoolbar.h,v 1.11 2007/08/17 23:23:40 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBPROXYAUITOOLBAR_H_
#define _WB_WBPROXYAUITOOLBAR_H_

#include "wbproxy.h"
#include "wbproxytoolbar.h"

#include "symbols.h"

#define wbDEFAULT_AUI_TOOL_BITMAP_WIDTH     16
#define wbDEFAULT_AUI_TOOL_BITMAP_HEIGHT    15
#define wbDEFAULT_AUI_TOOL_MARGIN_X         5
#define wbDEFAULT_AUI_TOOL_MARGIN_Y         5
#define wbDEFAULT_AUI_TOOL_PACKING          1
#define wbDEFAULT_AUI_TOOL_SEPARATION       5

class wbDialogDocument;
class pmVariantArray;
class pmDocument;
class wbProxyEvtHandler;
class wbDialogModuleClientData;
class wbSourceFile;
class wbSizerProxy;
class wbEventHandlerInfos;
class wbAuiToolBarButtonProxy;

#if wbUSE_AUI_TOOLBAR
/*!
 * wbAuiToolBarProxy class.
 */

class wbAuiToolBarProxy: public wbToolBarProxy
{
DECLARE_DYNAMIC_CLASS(wbAuiToolBarProxy)

public: 
    wbAuiToolBarProxy() { SetTreeTitle(wxT("wxAuiToolBar")); }
    wbAuiToolBarProxy(const wbAuiToolBarProxy& proxy): wbToolBarProxy(proxy)
    {
    }
    ~wbAuiToolBarProxy() {};

    /// Destroys the notebook, and sizer if necessary.
    virtual bool DestroyElement() ;

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbAuiToolBarProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    /// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxAuiToolBar"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Reinitialise the toolbar children, recreating
    /// children if necessary (if specified).
    void Reinitialise(bool createWindows, bool inEditor);

    /// Allows a proxy class to take action after
    /// addition of a child
    virtual void OnAddChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// removal of a child
    virtual void OnRemoveChild(wbProxy* proxy, int flags);

    /// Allows a proxy class to take action after
    /// a child has been shown in the editor
    virtual void OnShowChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// recreation of a child
    virtual void OnRecreateChild(wbProxy* proxy);

    /// Allows special processing for removing the child's window from this parent window.
    /// The preference is for the child window not to be deleted, but if it must
    /// be deleted, the function will return true. Should return false if the window
    /// was not deleted.
    virtual bool OnRemoveChildWindowFromParent(wbProxy* childProxy);

    /// Called when updating the whole layout:
    /// different proxies have different ways
    /// of laying themselves out.
    virtual void DoLayout();

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return FALSE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/aui/auibar.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/aui/auibar.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("auitoolbar"); }

#if wbUSE_AUI_SUPPORT
    /// Update the pane best size in case we changed the size of the window,
    /// e.g. added or removed a tool on a toolbar
    virtual void UpdateAuiBestSize();

    /// Switch this window to or from AUI manager status
    virtual bool SwitchAuiManagerStatus(bool isAuiManager);

    /// Switch this window to or from AUI managed status
    virtual bool SwitchAuiManagedStatus(bool isAuiManaged);
#endif

    /// Finds the tool item proxy based on id
    virtual wbToolBarButtonProxy* FindToolBarButtonProxy(wxWindowID id);

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Toolbar"); }

protected:
};

/*!
 * Toolbar button class.
 */

class wbAuiToolBarButtonProxy: public wbToolBarButtonProxy
{
DECLARE_DYNAMIC_CLASS(wbAuiToolBarButtonProxy)

public:
 
    wbAuiToolBarButtonProxy() { m_toolId = -1; };
    wbAuiToolBarButtonProxy(const wbAuiToolBarButtonProxy& proxy): wbToolBarButtonProxy(proxy)
    {
        m_toolId = -1;
    }
    ~wbAuiToolBarButtonProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbAuiToolBarButtonProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("tool"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("menuitem"); }

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const ;

    /// Add this tool to the toolbar.
    bool AddToToolBar(wxWindow* toolBar, bool inEditor);

    /// Returns all the image filenames referenced by this object.
    void EnumerateImageFilenames(wxArrayString& filenames, int imageType);

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Toolbar"); }

    wxWindowID  m_toolId;
};

/*!
 * Toolbar separator class.
 */

class wbAuiToolBarSeparatorProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbAuiToolBarSeparatorProxy)

public:
 
    wbAuiToolBarSeparatorProxy() { };
    wbAuiToolBarSeparatorProxy(const wbAuiToolBarSeparatorProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbAuiToolBarSeparatorProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbAuiToolBarSeparatorProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("separator"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("menuitem"); }

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const ;

    /// Add this tool to the toolbar.
    virtual bool AddToToolBar(wxWindow* toolBar, bool inEditor) ;

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Toolbar"); }
protected:
};

/*!
 * Toolbar label class.
 */

class wbAuiToolBarLabelProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbAuiToolBarLabelProxy)

public:
 
    wbAuiToolBarLabelProxy() { m_toolId = -1; };
    wbAuiToolBarLabelProxy(const wbAuiToolBarLabelProxy& proxy): wbControlProxy(proxy)
    {
        m_toolId = -1;
    }
    ~wbAuiToolBarLabelProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbAuiToolBarLabelProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("label"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("statictext"); }

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const ;

    /// Add this tool to the toolbar.
    bool AddToToolBar(wxWindow* toolBar, bool inEditor);

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Toolbar"); }

    wxWindowID  m_toolId;
};

/*!
 * Toolbar spacer class.
 */

class wbAuiToolBarSpacerProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbAuiToolBarSpacerProxy)

public:
 
    wbAuiToolBarSpacerProxy() { };
    wbAuiToolBarSpacerProxy(const wbAuiToolBarSpacerProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbAuiToolBarSpacerProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbAuiToolBarSpacerProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("spacer"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("spacer"); }

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const ;

    /// Add this tool to the toolbar.
    bool AddToToolBar(wxWindow* toolBar, bool inEditor);

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Toolbar"); }
};


#endif
    // wbUSE_AUI_TOOLBAR

#endif
    // _WB_WBPROXYAUITOOLBAR_H_

