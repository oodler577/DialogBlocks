/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxypickers.h
// Purpose:     Picker controls
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxypickers.h,v 1.4 2007/02/20 11:26:26 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBPROXYPICKERS_H_
#define _WB_WBPROXYPICKERS_H_

#include "wbproxy.h"

/*!
 * Base proxy class.
 */

class wbPickerCtrlProxy: public wbControlProxy
{
DECLARE_CLASS(wbPickerCtrlProxy)

public: 
    wbPickerCtrlProxy() { }
    wbPickerCtrlProxy(const wbPickerCtrlProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbPickerCtrlProxy() {};

    /// Push event handler.
    virtual void PushMouseHandler(bool inEditor);

    /// Pop event handler.
    virtual void PopMouseHandler();

protected:
};

/*!
 * wxDatePickerCtrl proxy class.
 */

class wbDatePickerCtrlProxy: public wbPickerCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbDatePickerCtrlProxy)

public: 
    wbDatePickerCtrlProxy() { SetTreeTitle(wxT("wxDatePickerCtrl")); }
    wbDatePickerCtrlProxy(const wbDatePickerCtrlProxy& proxy): wbPickerCtrlProxy(proxy)
    {
    }
    ~wbDatePickerCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbDatePickerCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_DATE_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxDateEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxDatePickerCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/datectrl.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/datectrl.h"));
      if (includes.Index(wxT("wx/dateevt.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/dateevt.h"));
    };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("spinctrl"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxDateTime& date = wxDefaultDateTime, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDP_DEFAULT | wxDP_SHOWCENTURY, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, date, pos, size, style, validator)"));
    }

protected:
};

#if wbUSE_FONTPICKER

/*!
 * wxFontPickerCtrl proxy class.
 */

class wbFontPickerCtrlProxy: public wbPickerCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbFontPickerCtrlProxy)

public: 
    wbFontPickerCtrlProxy() { SetTreeTitle(wxT("wxFontPickerCtrl")); }
    wbFontPickerCtrlProxy(const wbFontPickerCtrlProxy& proxy): wbPickerCtrlProxy(proxy)
    {
    }
    ~wbFontPickerCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbFontPickerCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_FONTPICKER_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxFontPickerEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxFontPickerCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return false; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/fontpicker.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/fontpicker.h"));
    };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("dialogcontrol"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxFont& font = wxNullFont, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxFNTP_DEFAULT_STYLE, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, font, pos, size, style, validator)"));
    }

protected:
};


#endif
    // wbUSE_FONTPICKER

#if wbUSE_COLOURPICKER

/*!
 * wxColourPickerCtrl proxy class.
 */

class wbColourPickerCtrlProxy: public wbPickerCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbColourPickerCtrlProxy)

public: 
    wbColourPickerCtrlProxy() { SetTreeTitle(wxT("wxColourPickerCtrl")); }
    wbColourPickerCtrlProxy(const wbColourPickerCtrlProxy& proxy): wbPickerCtrlProxy(proxy)
    {
    }
    ~wbColourPickerCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbColourPickerCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_COLOURPICKER_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxColourPickerEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxColourPickerCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return false; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/clrpicker.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/clrpicker.h"));
    };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("dialogcontrol"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxColour& colour = *wxBLACK, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxCLRP_DEFAULT_STYLE, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, colour, pos, size, style, validator)"));
    }

protected:
};


#endif
    // wbUSE_COLOURPICKER

#if wbUSE_FILEPICKER

/*!
 * wxFilePickerCtrl proxy class.
 */

class wbFilePickerCtrlProxy: public wbPickerCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbFilePickerCtrlProxy)

public: 
    wbFilePickerCtrlProxy() { SetTreeTitle(wxT("wxFilePickerCtrl")); }
    wbFilePickerCtrlProxy(const wbFilePickerCtrlProxy& proxy): wbPickerCtrlProxy(proxy)
    {
    }
    ~wbFilePickerCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbFilePickerCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_FILEPICKER_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxFileDirPickerEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxFilePickerCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return false; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/filepicker.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/filepicker.h"));
    };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("dialogcontrol"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& path = wxEmptyString, const wxString& message = _(\"Select a file\"), const wxString& wildcard = wxT(\"*.*\"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxFLP_DEFAULT_STYLE, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, path, message, wildcard, pos, size, style, validator)"));
    }

protected:
};


#endif
    // wbUSE_FILEPICKER

#if wbUSE_DIRPICKER

/*!
 * wxDirPickerCtrl proxy class.
 */

class wbDirPickerCtrlProxy: public wbPickerCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbDirPickerCtrlProxy)

public: 
    wbDirPickerCtrlProxy() { SetTreeTitle(wxT("wxDirPickerCtrl")); }
    wbDirPickerCtrlProxy(const wbDirPickerCtrlProxy& proxy): wbPickerCtrlProxy(proxy)
    {
    }
    ~wbDirPickerCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbDirPickerCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_DIRPICKER_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxFileDirPickerEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxDirPickerCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return false; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/filepicker.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/filepicker.h"));
    };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("dialogcontrol"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& path = wxEmptyString, const wxString& message = _(\"Select a folder\"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDIRP_DEFAULT_STYLE, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, path, message, pos, size, style, validator)"));
    }

protected:
};


#endif
    // wbUSE_DIRPICKER


#endif
    // _WB_WBPROXYPICKERS_H_

