/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxyframe.h
// Purpose:     Frame-related proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2003-1-22
// RCS-ID:      $Id: wbproxyframe.h,v 1.8 2007/07/02 22:39:18 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBPROXYFRAME_H_
#define _WB_WBPROXYFRAME_H_

#include "wbproxy.h"

#include "symbols.h"

class wbDialogDocument;
class pmVariantArray;
class pmDocument;
class wbProxyEvtHandler;
class wbDialogModuleClientData;
class wbSourceFile;
class wbSizerProxy;
class wbEventHandlerInfos;
class wbMenuBarProxy;

#if wbUSE_FRAME_EDITOR

class wbPreviewFrame;

/*!
 * wxFrame proxy class (in-editor).
 * Should really derive from wbTopLevelWindowProxy but
 * for now we just share using this hierarchy.
 */

class wbFrameProxy: public wbDialogProxy
{
DECLARE_DYNAMIC_CLASS(wbFrameProxy)

public:
 
    wbFrameProxy() { SetTreeTitle(wxT("wxFrame")); m_previewFrame = NULL; }
    wbFrameProxy(const wbFrameProxy& proxy): wbDialogProxy(proxy)
    {
        m_previewFrame = NULL;
    }
    ~wbFrameProxy();

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbFrameProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate new frame call
    wxString GenerateCPPCreationCode(const wxString& var, const wxString& parentVar, int codeStyle);

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Generate the contents of CreateControls().
    /// This is different from the implementation
    /// in wbWindowProxy, because we need to generate
    /// menubar last since it can generate
    /// premature size events that screw up layout.
    virtual wxString GenerateCPPCreateControls(int codeStyle);
    
    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() ;

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Preview this top-level proxy.
    virtual bool Preview(wxWindow* parent, bool prototypeMode = false);

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("frame"); }

    /// Allows a proxy class to take action after
    /// addition of a child
    virtual void OnAddChild(wbProxy* proxy) ;

    /// Allows a proxy class to take action after
    /// removal of a child
    virtual void OnRemoveChild(wbProxy* proxy, int flags);

    /// Called when updating the whole layout:
    /// different proxies have different ways
    /// of laying themselves out.
    virtual void DoLayout();

    /// Don't do normal dialog layout thing
    virtual void Layout();

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes);

    /// Generate custom #defines such as SYMBOL_MYDIALOG_STYLE
    virtual wxString GenerateCustomDefines() ;

    /// Returns the associated client window (where controls/subwindows can be created).
    virtual wxWindow* GetClientWindow() const ;

    /// Set/get preview frame
    void SetPreviewFrame(wbPreviewFrame* frame) { m_previewFrame = frame; }
    wbPreviewFrame* GetPreviewFrame() const { return m_previewFrame ; }

    /// Get the menubar proxy, if any
    wbMenuBarProxy* GetMenuBarProxy() ;

    /// Returns the top proxy for the client area
    virtual wbProxy* GetTopLevelClientProxy();

    /// Returns TRUE if this frame proxy
    /// contains a top-level sizer
    virtual bool HasTopLevelSizer();

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Are we a dynamic class?
    virtual bool IsDynamic() const ;

    /// Push event handler.
    virtual void PushMouseHandler(bool inEditor);

    /// Pop event handler.
    virtual void PopMouseHandler();

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

protected:
    wbPreviewFrame* m_previewFrame;
};

/*!
 * wxMenuBar proxy class (in-editor).
 */

class wbMenuProxy;
class wbMenuBarProxy: public wbWindowProxy
{
DECLARE_DYNAMIC_CLASS(wbMenuBarProxy)

public:
 
    wbMenuBarProxy() { SetTreeTitle(wxT("wxMenuBar")); };
    wbMenuBarProxy(const wbMenuBarProxy& proxy): wbWindowProxy(proxy)
    {
    }
    ~wbMenuBarProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbMenuBarProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() ;

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    /// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("menubar"); }

    /// Construct a menu for the given wbMenuProxy
    void GenerateCPPMenu(wbMenuProxy* menuProxy, wxString& str);

    /// Construct a menu for the given wbMenuProxy
    void GenerateCPPMenuBar(wxString& str);

    /// Construct a menu for the given wbMenuProxy
    wxMenu* CreateMenu(wbMenuProxy* menuProxy, int& id, bool inEditor);

    /// Returns the base title to be shown in the project tree.
    virtual wxString GetBaseTreeTitle() const { return wxT("wxMenuBar"); }

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Menubar"); }

protected:
};

// Find the menubar ancestor.
wbMenuBarProxy* wbFindMenuBarProxy(wbProxy* proxy);

/*!
 * Standalone menubar proxy class (in-editor).
 */

class wbStandaloneMenuBarProxy: public wbMenuBarProxy
{
DECLARE_DYNAMIC_CLASS(wbStandaloneMenuBarProxy)

public:
 
    wbStandaloneMenuBarProxy() { SetTreeTitle(wxT("wxMenuBar")); };
    wbStandaloneMenuBarProxy(const wbStandaloneMenuBarProxy& proxy): wbMenuBarProxy(proxy)
    {
    }
    ~wbStandaloneMenuBarProxy() {};

    /// Returns the title to be shown in the project tree.
//    virtual wxString GetTreeTitle() const;

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Does the deletion for this object.
    virtual void DoDestroy(bool deleteWindows = TRUE) ;

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStandaloneMenuBarProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Get the (full) header filename
    virtual wxString GetHeaderFilename() const ;

    /// Get the (full) cpp filename
    virtual wxString GetImplementationFilename() const ;

    /// Generate the whole header fragment for this element
    virtual wxString GenerateH();

    /// Generate the whole C++ fragment for this element
    virtual wxString GenerateCPP();

    /// Generate the resource function, if a resource
    virtual wxString GenerateResourceFunctionDeclaration(int codeStyle) ;

    /// Generate the resource function implementation
    virtual wxString GenerateResourceFunctionImplementation(int codeStyle) ;

    /// Is this a resource (non-window element)?
    virtual bool IsResource() const { return true; }

    /// Create a resource function name from the id name
    virtual wxString GenerateResourceFunctionName();

protected:
};

/*!
 * wxMenu proxy class (in-editor).
 */

class wbMenuProxy: public wbWindowProxy
{
DECLARE_DYNAMIC_CLASS(wbMenuProxy)

public:
 
    wbMenuProxy() { SetTreeTitle(wxT("wxMenu")); };
    wbMenuProxy(const wbMenuProxy& proxy): wbWindowProxy(proxy)
    {
    }
    ~wbMenuProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbMenuProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMenu"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    // Pure virtuals in wbProxy

    /// Get the rectangle (relative to the parent window)
    /// for this element.
    virtual wxRect GetRect() { return wxRect(); }

    /// Does the deletion for this object.
    virtual void DoDestroy(bool deleteWindows = TRUE) ;

    /// Returns the base title to be shown in the project tree.
    virtual wxString GetBaseTreeTitle() const { return wxT("wxMenu"); }

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const;

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("menu"); }

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Construct a menu for this wbMenuProxy
    wxMenu* CreateMenu(int& id, bool inEditor);

    // Construct a menu for this wbMenuProxy
    void GenerateCPPMenu(wxString& str);

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Menubar"); }

protected:
};

/*!
 * wxMenu proxy class for editing standalone
 */

class wbStandaloneMenuProxy: public wbMenuProxy
{
DECLARE_DYNAMIC_CLASS(wbStandaloneMenuProxy)

public:
 
    wbStandaloneMenuProxy() { SetTreeTitle(wxT("wxMenu")); };
    wbStandaloneMenuProxy(const wbStandaloneMenuProxy& proxy): wbMenuProxy(proxy)
    {
    }
    ~wbStandaloneMenuProxy() {};

    /// Returns the title to be shown in the project tree.
//    virtual wxString GetTreeTitle() const;

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Does the deletion for this object.
    virtual void DoDestroy(bool deleteWindows = TRUE) ;

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStandaloneMenuProxy(*this); }

    /// Get the (full) header filename
    virtual wxString GetHeaderFilename() const ;

    /// Get the (full) cpp filename
    virtual wxString GetImplementationFilename() const ;

    /// Generate the whole header fragment for this element
    virtual wxString GenerateH();

    /// Generate the whole C++ fragment for this element
    virtual wxString GenerateCPP();

    /// Generate the resource function, if a resource
    virtual wxString GenerateResourceFunctionDeclaration(int codeStyle) ;

    /// Generate the resource function implementation
    virtual wxString GenerateResourceFunctionImplementation(int codeStyle) ;

    /// Is this a resource (non-window element)?
    virtual bool IsResource() const { return true; }

    /// Create a resource function name from the id name
    virtual wxString GenerateResourceFunctionName();

};

/*!
 * wxMenu (sub-menu) proxy class.
 */

class wbSubmenuProxy: public wbMenuProxy
{
DECLARE_DYNAMIC_CLASS(wbSubmenuProxy)

public:
 
    wbSubmenuProxy() { SetTreeTitle(wxT("wxMenu")); }
    wbSubmenuProxy(const wbSubmenuProxy& proxy): wbMenuProxy(proxy)
    {
    }
    ~wbSubmenuProxy() {};

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbSubmenuProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMenu"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    // Pure virtuals in wbProxy

    /// Get the rectangle (relative to the parent window)
    /// for this element.
    virtual wxRect GetRect() { return wxRect(); }

protected:
};

/*!
 * Menu item proxy class (in-editor).
 */

class wbMenuItemProxy: public wbProxy
{
DECLARE_DYNAMIC_CLASS(wbMenuItemProxy)

public:
 
    wbMenuItemProxy() { };
    wbMenuItemProxy(const wbMenuItemProxy& proxy): wbProxy(proxy)
    {
    }
    ~wbMenuItemProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Override initialization that uses id name
    virtual wxString GetTreeTitle() const;

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbMenuItemProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMenuItem"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType) ;

    // Pure virtuals in wbProxy

    /// Get the rectangle (relative to the parent window)
    /// for this element.
    virtual wxRect GetRect() { return wxRect(); }

    /// Does the deletion for this object.
    virtual void DoDestroy(bool deleteWindows = TRUE) ;

    /// Returns the title to be shown in the project tree.
//    virtual wxString GetTreeTitle() const ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("menuitem"); }

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Menubar"); }

protected:
};

/*!
 * Menu separator proxy class (in-editor).
 */

class wbMenuSeparatorProxy: public wbMenuItemProxy
{
DECLARE_DYNAMIC_CLASS(wbMenuSeparatorProxy)

public:
 
    wbMenuSeparatorProxy() { };
    wbMenuSeparatorProxy(const wbMenuSeparatorProxy& proxy): wbMenuItemProxy(proxy)
    {
    }
    ~wbMenuSeparatorProxy() {};

    /// Do initialisation after first creation of element
    virtual void Initialize();

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbMenuSeparatorProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("separator"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const { return wxT("------------"); }

    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

protected:
};


/*!
 * wxFrame proxy class (standalone frame).
 */

class wbStandaloneFrameProxy: public wbFrameProxy
{
DECLARE_DYNAMIC_CLASS(wbStandaloneFrameProxy)

public:
 
    wbStandaloneFrameProxy() { SetTreeTitle(wxT("wxFrame")); };
    wbStandaloneFrameProxy(const wbStandaloneFrameProxy& proxy): wbFrameProxy(proxy)
    {
    }
    ~wbStandaloneFrameProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStandaloneFrameProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

protected:
};
#endif
    // wbUSE_FRAME_EDITOR

#endif
    // _WB_WBPROXYFRAME_H_

