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

#ifndef _WB_WBPROXYTOOLBAR_H_
#define _WB_WBPROXYTOOLBAR_H_

#include "wbproxy.h"

#include "symbols.h"

#define wbDEFAULT_TOOL_BITMAP_WIDTH     16
#define wbDEFAULT_TOOL_BITMAP_HEIGHT    15
#define wbDEFAULT_TOOL_MARGIN_X         0
#define wbDEFAULT_TOOL_MARGIN_Y         0
#define wbDEFAULT_TOOL_PACKING          1
#define wbDEFAULT_TOOL_SEPARATION       5

class wbDialogDocument;
class pmVariantArray;
class pmDocument;
class wbProxyEvtHandler;
class wbDialogModuleClientData;
class wbSourceFile;
class wbSizerProxy;
class wbEventHandlerInfos;
class wbToolBarButtonProxy;

#if wbUSE_TOOLBAR
/*!
 * wbToolBarProxy class.
 */

class wbToolBarProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbToolBarProxy)

public: 
    wbToolBarProxy() { SetTreeTitle(wxT("wxToolBar")); }
    wbToolBarProxy(const wbToolBarProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbToolBarProxy() {};

    /// Destroys the notebook, and sizer if necessary.
    virtual bool DestroyElement() ;

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbToolBarProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate the contents of CreateControls()
    virtual wxString GenerateCPPCreateControls(int codeStyle) ;

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    /// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode();

    /// Generate the contents of CreateControls()
    wxString GenerateCreation(int codeStyle, const wxString& thisVariable);

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxToolBar"); }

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
      if (includes.Index(wxT("wx/toolbar.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/toolbar.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("toolbar"); }

#if wbUSE_AUI_SUPPORT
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

class wbToolBarButtonProxy: public wbControlProxy // wbToolBarToolBaseProxy
{
DECLARE_DYNAMIC_CLASS(wbToolBarButtonProxy)

public:
 
    wbToolBarButtonProxy() { m_toolId = -1; };
    wbToolBarButtonProxy(const wbToolBarButtonProxy& proxy): wbControlProxy(proxy)
    {
        m_toolId = -1;
    }
    ~wbToolBarButtonProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbToolBarButtonProxy(*this); }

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
    bool AddToToolBar(wxWindow* win, bool inEditor);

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

class wbToolBarSeparatorProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbToolBarSeparatorProxy)

public:
 
    wbToolBarSeparatorProxy() { };
    wbToolBarSeparatorProxy(const wbToolBarSeparatorProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbToolBarSeparatorProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbToolBarSeparatorProxy(*this); }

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
    virtual bool AddToToolBar(wxWindow* win, bool inEditor) ;

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Toolbar"); }
protected:
};


#endif
    // wbUSE_TOOLBAR

#if wbUSE_STATUSBAR

/*!
 * wbToolBarProxy class.
 */

class wbStatusBarProxy: public wbWindowProxy
{
DECLARE_DYNAMIC_CLASS(wbStatusBarProxy)

public: 
    wbStatusBarProxy() { SetTreeTitle(wxT("wxStatusBar")); }
    wbStatusBarProxy(const wbStatusBarProxy& proxy): wbWindowProxy(proxy)
    {
    }
    ~wbStatusBarProxy() {};

    /// Destroys the notebook, and sizer if necessary.
    virtual bool DestroyElement() ;

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStatusBarProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    /// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return false; }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxStatusBar"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Reinitialise the toolbar children, recreating
    /// children if necessary (if specified).
    void Reinitialise(bool createWindows = TRUE);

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
      if (includes.Index(wxT("wx/statusbr.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/statusbr.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("statusbar"); }

    /// Parses the pipe-separated fields
    bool ParseFields(const wxString& value, wxArrayString& fields);

    /// Parses the pipe-separated fields
    bool ParseFields(const wxString& value, wxArrayInt& fields);

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
    return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = wxID_ANY, long style = wxST_SIZEGRIP):\
%BASECLASS%(parent, id, style)"));
    }

protected:
};
#endif
    // wbUSE_STATUSBAR


#endif
    // _WB_WBPROXYTOOLBAR_H_

