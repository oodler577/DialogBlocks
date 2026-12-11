/////////////////////////////////////////////////////////////////////////////
// Name:        iphone_containers.h
// Purpose:     iPhone containers proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-18
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_IPHONE_CONTAINERS_H_
#define _WB_IPHONE_CONTAINERS_H_

#include "wbproxy.h"

/*!
 * wxMoPanel proxy class: a subpanel that can itself
 * contain controls and even other panels.
 */

class wbIPPanelProxy: public wbPanelProxy
{
DECLARE_DYNAMIC_CLASS(wbIPPanelProxy)

public:
 
    wbIPPanelProxy() { SetTreeTitle(wxT("wxMoPanel")); };
    wbIPPanelProxy(const wbIPPanelProxy& proxy): wbPanelProxy(proxy)
    {
    }
    ~wbIPPanelProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbPanelProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate a C++ constructor for this element
    virtual wxString GenerateCPPConstructor(bool isDeclaration, int genStyle);

    /// Generate e.g. call to Create() in ctor
    virtual void GenerateCreationDetails(wxString& str, int genStyle) ;

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Generate custom #defines such as WINDOWNAME_STYLE
    virtual wxString GenerateCustomDefines() ;

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType);

    /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wxT("wxPanel"); }

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("panel"); }

    /// Are we a dynamic class?
    virtual bool IsDynamic() const { return true; }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = %ID%, const wxPoint& pos = %POSITION%, const wxSize& size = %SIZE%, long style = %STYLE%):\
%BASECLASS%(parent, id, pos, size, style)"));
    }

protected:
};

/*!
 * wxMoScrolledWindow proxy class.
 */

class wbIPScrolledWindowProxy: public wbIPPanelProxy
{
DECLARE_DYNAMIC_CLASS(wbIPScrolledWindowProxy)

public: 
    wbIPScrolledWindowProxy() { SetTreeTitle(wxT("wxMoScrolledWindow")); }
    wbIPScrolledWindowProxy(const wbIPScrolledWindowProxy& proxy): wbIPPanelProxy(proxy)
    {
    }
    ~wbIPScrolledWindowProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbIPScrolledWindowProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Generate the contents of CreateControls()
    virtual wxString GenerateCPPCreateControls(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_SCROLLWIN"); }
    virtual wxString GetEventType() { return wxT("wxScrollWinEvent"); }

     /// Get the C++ 'kind': "Window kind" or base class name
    virtual wxString GetWindowKind() { return wxT("wxMoScrolledWindow"); }

    /// Get the C++ base class name
//    virtual wxString GetCPPBaseClassName() { return wxT("wxScrolledWindow"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("scrolledwindow"); }

    /// We're a container.
    virtual bool IsContainer() const { return true; }

protected:
};

#endif
    // _WB_IPHONE_CONTAINERS_H_

