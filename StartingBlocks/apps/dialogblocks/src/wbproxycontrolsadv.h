/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxycontrolsadv.h
// Purpose:     Advanced control proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxycontrolsadv.h,v 1.18 2007/06/28 18:13:30 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBPROXYCONTROLSADV_H_
#define _WB_WBPROXYCONTROLSADV_H_

#include "wbproxycontrols.h"

/*!
 * wxTreeCtrl proxy class.
 */

class wbTreeCtrlProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbTreeCtrlProxy)

public: 
    wbTreeCtrlProxy() { SetTreeTitle(wxT("wxTreeCtrl")); }
    wbTreeCtrlProxy(const wbTreeCtrlProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbTreeCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbTreeCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_TREE_SEL_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxTreeEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxTreeCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/treectrl.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/treectrl.h")); };

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesCPP(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesCPP(includes);
      if (includes.Index(wxT("wx/imaglist.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/imaglist.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("treectrl"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTR_HAS_BUTTONS):\
%BASECLASS%(parent, id, pos, size, style)"));
    }

protected:
};

/*!
 * wxDirCtrl proxy class.
 */

class wbDirCtrlProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbDirCtrlProxy)

public: 
    wbDirCtrlProxy() { SetTreeTitle(wxT("wxDirCtrl")); }
    wbDirCtrlProxy(const wbDirCtrlProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbDirCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbDirCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT(""); }
    virtual wxString GetEventType() { return wxT(""); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxGenericDirCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/dirctrl.h")) == wxNOT_FOUND)
            includes.Add(wxT("wx/dirctrl.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("treectrl"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& defaultFolder = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDIRCTRL_3D_INTERNAL|wxSUNKEN_BORDER, const wxString& filter = wxEmptyString, int defaultFilter = 0):\
%BASECLASS%(parent, id, defaultFolder, pos, size, style, filter, defaultFilter)"));
    }

protected:
};

/*!
 * wxListCtrl proxy class.
 */

class wbListCtrlProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbListCtrlProxy)

public: 
    wbListCtrlProxy() { SetTreeTitle(wxT("wxListCtrl")); }
    wbListCtrlProxy(const wbListCtrlProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbListCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbListCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_LIST_ITEM_SELECTED"); }
    virtual wxString GetEventType() { return wxT("wxListEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxListCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/listctrl.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/listctrl.h")); };

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesCPP(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesCPP(includes);
      if (includes.Index(wxT("wx/imaglist.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/imaglist.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("listctrl"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxLC_ICON, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, pos, size, style, validator)"));
    }

protected:
};

/*!
 * Foreign control proxy class.
 */

class wbForeignCtrlProxy: public wbPanelProxy
{
DECLARE_DYNAMIC_CLASS(wbForeignCtrlProxy)

public: 
    wbForeignCtrlProxy() { SetTreeTitle(wxT("Foreign")); }
    wbForeignCtrlProxy(const wbForeignCtrlProxy& proxy): wbPanelProxy(proxy)
    {
    }
    ~wbForeignCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbForeignCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

     /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wxT("wxWindow"); }

    /// Get the C++ base class name
//    virtual wxString GetCPPBaseClassName() { return wxT("Foreign"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("foreign"); }

protected:
};


#if wbUSE_CUSTOM_CONTROLS
class wbCustomControlDefinition;

/*!
 * Custom control proxy class.
 */

class wbCustomCtrlProxy: public wbForeignCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbCustomCtrlProxy)

public: 
    wbCustomCtrlProxy() { m_definition = NULL; m_proxyImpl = NULL; SetTreeTitle(wxT("Custom")); }
    wbCustomCtrlProxy(const wbCustomCtrlProxy& proxy);
    ~wbCustomCtrlProxy() ;

    /// Do initialisation: calls AddProperties().
    virtual bool Create(wbProxy* parent) ;
    virtual void CreateBasic(wbProxy* parent);

    void InitializeFromDefinition(const wxString& defName);
    void InitializeFromDefinition();

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbCustomCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate the contents of CreateControls()
    virtual wxString GenerateCPPCreateControls(int codeStyle) ;

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wbWindowProxy::GetWindowKind(); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const ;

    /// We're a container.
    virtual bool IsContainer() const ;

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType);

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes) ;

    /// Returns all the cpp file includes needed by this object.
    virtual void EnumerateIncludeFilesCPP(wxArrayString& includes) ;

    /// The custom control class
    const wxString& GetCustomControlClassName() const { return m_customControlClassName; }
    void SetCustomControlClassName(const wxString& name ) { m_customControlClassName = name; }

    /// The definition
    wbCustomControlDefinition* GetDefinition() const { return m_definition; }

    /// The 'real' window's proxy
    wbWindowProxy* GetProxyImpl() const { return m_proxyImpl; }

    /// Get the proxy that really implements the behaviour. Normally it's
    /// 'this', but if we're using a custom control, it might be the implementing
    /// proxy.
    virtual wbProxy* GetImplementingProxy();

/// Functions overridden in order to divert to existing control proxy
/// or to the base class. Problem: sometimes the existing control proxy's
/// functions will expect to find a parent, especially if recreating the
/// control. One possibility: each wbProxy has a pointer to a 'companion'
/// proxy, i.e. the real one. If there is no parent, go through the companion
/// instead.

    /// Returns the properties
    virtual wbProperties& GetProperties();
    virtual const wbProperties& GetProperties() const;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty();

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors();

    /// Returns the associated client window (where controls/subwindows can be created).
    virtual wxWindow* GetClientWindow() const ;

    /// Returns the associated window
    virtual wxWindow* GetWindow() const;

    /// Resets the pointer to the element (sizer or window)
    virtual bool ResetElement();

    /// Does the deletion for this object.
    virtual void DoDestroy(bool deleteWindows = TRUE);

    /// Sets the C++ variable identifier
    virtual void SetIdentifier(const wxString& id);

    /// Gets the C++ variable identifier
    virtual const wxString& GetIdentifier() const;

    /// Returns the title to be shown in the project tree.
    virtual wxString GetTreeTitle() const ;

    /// Returns the base title (e.g. class, or name) to be prepended
    /// to rest of title
    virtual wxString GetBaseTreeTitle() const;

    /// Sets the title to be shown in the project tree.
    virtual void SetTreeTitle(const wxString& title);

    /// Sets the properties
    virtual void SetProperties(const wbProperties& prop);

    /// Allows a proxy class to take action after
    /// addition of a child
    virtual void OnAddChild(wbProxy* proxy);

    /// Allows a proxy class to take action after
    /// removal of a child
    virtual void OnRemoveChild(wbProxy* proxy, int flags);

    /// Allows a proxy class to take action after
    /// recreation of a child
    virtual void OnRecreateChild(wbProxy* proxy);

protected:
    /// A copy of the custom control definition.
    /// Because it's a copy, it won't be affected by the definition
    /// being deleted.
    wbCustomControlDefinition*  m_definition;

    /// The custom control class
    wxString                    m_customControlClassName;

    /// If this exists, then most functionality will be diverted through
    /// this object in order to inherit the class's behaviour.
    wbWindowProxy*              m_proxyImpl;
};
#endif

/*!
 * wxCalendarCtrl proxy class.
 */

class wbCalendarCtrlProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbCalendarCtrlProxy)

public: 
    wbCalendarCtrlProxy() { SetTreeTitle(wxT("wxCalendarCtrl")); }
    wbCalendarCtrlProxy(const wbCalendarCtrlProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbCalendarCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Push event handler.
    virtual void PushMouseHandler(bool inEditor);

    /// Pop event handler.
    virtual void PopMouseHandler();

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbCalendarCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_CALENDAR"); }
    virtual wxString GetEventType() { return wxT("wxCalendarEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxCalendarCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/calctrl.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/calctrl.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("calendar"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxDateTime& date = wxDefaultDateTime, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCAL_SHOW_HOLIDAYS):\
%BASECLASS%(parent, id, date, pos, size, style)"));
    }
protected:
};

/*!
 * wxGLCanvas proxy class.
 */

class wbGLCanvasProxy: public wbPanelProxy
{
DECLARE_DYNAMIC_CLASS(wbGLCanvasProxy)

public: 
    wbGLCanvasProxy() { SetTreeTitle(wxT("wxGLCanvas")); }
    wbGLCanvasProxy(const wbGLCanvasProxy& proxy): wbPanelProxy(proxy)
    {
    }
    ~wbGLCanvasProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbGLCanvasProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxEmptyString; }
    virtual wxString GetEventType() { return wxEmptyString; }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxGLCanvas"); }

    /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wbProxy::GetWindowKind(); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Are we a dynamic class? Not in this case because there is no
    /// default ctor.
    virtual bool IsDynamic() const { return FALSE; }

   /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/glcanvas.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/glcanvas.h"));
    };

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("foreign"); }

    // TODO
#if 0
    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxLC_ICON, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, pos, size, style, validator)"));
    }
#endif

protected:
};

/*!
 * wxRichTextCtrl proxy class.
 */

#if wbUSE_RICHTEXTCTRL
class wbRichTextCtrlProxy: public wbTextCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbRichTextCtrlProxy)

public: 
    wbRichTextCtrlProxy() { SetTreeTitle(wxT("wxRichTextCtrl")); }
    wbRichTextCtrlProxy(const wbRichTextCtrlProxy& proxy): wbTextCtrlProxy(proxy)
    {
    }
    ~wbRichTextCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbRichTextCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_TEXT"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxRichTextCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Initial value"); }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/richtext/richtextctrl.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/richtext/richtextctrl.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("textctrl"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& value = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxRE_MULTILINE, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, value, pos, size, style, validator)"));
    }
protected:
};
#endif

/*!
 * wxCollapsiblePane proxy class.
 */

#if wbUSE_COLLAPSIBLEPANE
class wbCollapsiblePaneProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbCollapsiblePaneProxy)

public: 
    wbCollapsiblePaneProxy() { SetTreeTitle(wxT("wxCollapsiblePane")); }
    wbCollapsiblePaneProxy(const wbCollapsiblePaneProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbCollapsiblePaneProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbCollapsiblePaneProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_COLLAPSIBLEPANE_CHANGED"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxCollapsiblePane"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Label"); }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("panel"); }

    /// We're a container.
    virtual bool IsContainer() const { return true; }

    /// Returns the associated client window (where controls/subwindows can be created).
    virtual wxWindow* GetClientWindow() const;

    /// Push event handler.
    virtual void PushMouseHandler(bool inEditor);

    /// Pop event handler.
    virtual void PopMouseHandler();

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/collpane.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/collpane.h")); };

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& label = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCP_DEFAULT_STYLE, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, label, pos, size, style, validator)"));
    }

protected:
};
#endif

/*!
 * wxAnimationCtrl proxy class.
 */

#if wbUSE_ANIMATIONCTRL
class wbAnimationCtrlProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbAnimationCtrlProxy)

public: 
    wbAnimationCtrlProxy() { SetTreeTitle(wxT("wxAnimationCtrl")); }
    wbAnimationCtrlProxy(const wbAnimationCtrlProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbAnimationCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbAnimationCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxAnimationCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Animation"); }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/animate.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/animate.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("dialogcontrol"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxAnimation& animation, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxAC_DEFAULT_STYLE):\
%BASECLASS%(parent, id, animation, pos, size, style)"));
    }

protected:
};
#endif

/*!
 * wxListBox proxy class.
 */

#if wbUSE_SIMPLEHTMLLISTBOX

class wbHtmlListBoxProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbHtmlListBoxProxy)

public: 
    wbHtmlListBoxProxy() { SetTreeTitle(wxT("wxHtmlListBox")); }
    wbHtmlListBoxProxy(const wbHtmlListBoxProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbHtmlListBoxProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbHtmlListBoxProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxHtmlListBox"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxEmptyString; }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/htmllbox.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/htmllbox.h")); };

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("listbox"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors();

    /// Override to specify that this is an abstract class and the user should be prompted
    /// to fill in some details.
    virtual bool IsAbstractClass() const { return true; }

    /// Generate essential virtual function declarations
    virtual wxString GetEssentialCPPVirtualFunctionDeclarations();

    /// Generate essential virtual function implementations
    virtual wxString GetEssentialCPPVirtualFunctionImplementations();

protected:
};

class wbSimpleHtmlListBoxProxy: public wbHtmlListBoxProxy
{
DECLARE_DYNAMIC_CLASS(wbSimpleHtmlListBoxProxy)

public: 
    wbSimpleHtmlListBoxProxy() { SetTreeTitle(wxT("wxSimpleHtmlListBox")); }
    wbSimpleHtmlListBoxProxy(const wbSimpleHtmlListBoxProxy& proxy): wbHtmlListBoxProxy(proxy)
    {
    }
    ~wbSimpleHtmlListBoxProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbSimpleHtmlListBoxProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxSimpleHtmlListBox"); }

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Strings"); }

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("listbox"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors();

    /// Override to specify that this is an abstract class and the user should be prompted
    /// to fill in some details.
    virtual bool IsAbstractClass() const { return false; }

    /// Generate essential virtual function declarations
    virtual wxString GetEssentialCPPVirtualFunctionDeclarations() { return wxEmptyString; };

    /// Generate essential virtual function implementations
    virtual wxString GetEssentialCPPVirtualFunctionImplementations() { return wxEmptyString; };

protected:
};
#endif

#if wbUSE_COMBOCTRL

/*!
 * wxComboBox proxy class.
 */

class wbComboCtrlProxy: public wbComboBoxProxy
{
DECLARE_DYNAMIC_CLASS(wbComboCtrlProxy)

public: 
    wbComboCtrlProxy() { SetTreeTitle(wxT("wxComboCtrl")); }
    wbComboCtrlProxy(const wbComboCtrlProxy& proxy): wbComboBoxProxy(proxy)
    {
    }
    ~wbComboCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbComboCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxComboCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxEmptyString; }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/combo.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/combo.h")); };

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("combobox"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors();

    /// Override to specify that this is an abstract class and the user should be prompted
    /// to fill in some details.
    virtual bool IsAbstractClass() const { return false; }

protected:
};

/*!
 * wxOwnerDrawnComboBox proxy class.
 */

class wbOwnerDrawnComboBoxProxy: public wbComboCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbOwnerDrawnComboBoxProxy)

public: 
    wbOwnerDrawnComboBoxProxy() { SetTreeTitle(wxT("wxOwnerDrawnComboBox")); }
    wbOwnerDrawnComboBoxProxy(const wbOwnerDrawnComboBoxProxy& proxy): wbComboCtrlProxy(proxy)
    {
    }
    ~wbOwnerDrawnComboBoxProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbOwnerDrawnComboBoxProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxOwnerDrawnComboBox"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Strings"); }

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/odcombo.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/odcombo.h")); };

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("combobox"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors();

    /// Override to specify that this is an abstract class and the user should be prompted
    /// to fill in some details.
    virtual bool IsAbstractClass() const { return true; }

    /// Generate essential virtual function declarations
    virtual wxString GetEssentialCPPVirtualFunctionDeclarations();

    /// Generate essential virtual function implementations
    virtual wxString GetEssentialCPPVirtualFunctionImplementations();

protected:
};

/*!
 * wxBitmapComboBox proxy class.
 */

class wbBitmapComboBoxProxy: public wbOwnerDrawnComboBoxProxy
{
DECLARE_DYNAMIC_CLASS(wbBitmapComboBoxProxy)

public: 
    wbBitmapComboBoxProxy() { SetTreeTitle(wxT("wxBitmapComboBox")); }
    wbBitmapComboBoxProxy(const wbBitmapComboBoxProxy& proxy): wbOwnerDrawnComboBoxProxy(proxy)
    {
    }
    ~wbBitmapComboBoxProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbBitmapComboBoxProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxBitmapComboBox"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Strings"); }

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/bmpcbox.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/bmpcbox.h")); };

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("combobox"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors();

    /// Override to specify that this is an abstract class and the user should be prompted
    /// to fill in some details.
    virtual bool IsAbstractClass() const { return false; }

    /// Generate essential virtual function declarations
    virtual wxString GetEssentialCPPVirtualFunctionDeclarations() { return wxEmptyString; }

    /// Generate essential virtual function implementations
    virtual wxString GetEssentialCPPVirtualFunctionImplementations() { return wxEmptyString; }

protected:
};

#endif

#if wbUSE_HYPERLINKCTRL

/*!
 * wxHyperlinkCtrl proxy class.
 */

class wbHyperlinkCtrlProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbHyperlinkCtrlProxy)

public: 
    wbHyperlinkCtrlProxy() { SetTreeTitle(wxT("wxHyperlinkCtrl")); }
    wbHyperlinkCtrlProxy(const wbHyperlinkCtrlProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbHyperlinkCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbHyperlinkCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxHyperlinkCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/hyperlink.h")) == wxNOT_FOUND)
            includes.Add(wxT("wx/hyperlink.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("dialogcontrol"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& label, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxHL_DEFAULT_STYLE):\
%BASECLASS%(parent, id, label, pos, size, style)"));
    }

protected:
};

#endif

#if wbUSE_MEDIACTRL

/*!
 * wxMediaCtrl proxy class.
 */

class wbMediaCtrlProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbMediaCtrlProxy)

public: 
    wbMediaCtrlProxy() { SetTreeTitle(wxT("wxMediaCtrl")); }
    wbMediaCtrlProxy(const wbMediaCtrlProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbMediaCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbMediaCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMediaCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/mediactrl.h")) == wxNOT_FOUND)
            includes.Add(wxT("wx/mediactrl.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("window"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& filename = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, const wxString& backend = wxEmptyString, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, fileame, pos, size, style, backend, validator)"));
    }

protected:
};

#endif

/*!
 * wxSearchCtrl proxy class.
 */

class wbSearchCtrlProxy: public wbTextCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbSearchCtrlProxy)

public: 
    wbSearchCtrlProxy() { SetTreeTitle(wxT("wxSearchCtrl")); }
    wbSearchCtrlProxy(const wbSearchCtrlProxy& proxy): wbTextCtrlProxy(proxy)
    {
    }
    ~wbSearchCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbSearchCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_TEXT"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxSearchCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Initial value"); }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/srchctrl.h")) == wxNOT_FOUND)
            includes.Add(wxT("wx/srchctrl.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("textctrl"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, value, pos, size, style, validator)"));
    }

protected:
};

#endif
    // _WB_WBPROXYCONTROLSADV_H_

