/////////////////////////////////////////////////////////////////////////////
// Name:        iphone_basiccontrols.h
// Purpose:     iPhone basic control proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-17
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_IPHONE_BASICCONTROLS_H_
#define _WB_IPHONE_BASICCONTROLS_H_

#include "wbproxycontrols.h"

/*!
 * wxButton proxy class.
 */

class wbIPButtonProxy: public wbButtonProxy
{
DECLARE_DYNAMIC_CLASS(wbButtonProxy)

public: 
    wbIPButtonProxy() { SetTreeTitle(wxT("wxMoButton")); }
    wbIPButtonProxy(const wbIPButtonProxy& proxy): wbButtonProxy(proxy)
    {
    }
    ~wbIPButtonProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbButtonProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoButton"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Label"); }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
    return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& label = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, label, pos, size, style, validator)"));
    }

protected:
};

/*!
 * wxMoBitmapButton proxy class.
 */

class wbIPBitmapButtonProxy: public wbBitmapButtonProxy
{
DECLARE_DYNAMIC_CLASS(wbIPBitmapButtonProxy)

public: 
    wbIPBitmapButtonProxy() { SetTreeTitle(wxT("wxMoBitmapButton")); }
    wbIPBitmapButtonProxy(const wbIPBitmapButtonProxy& proxy): wbBitmapButtonProxy(proxy)
    {
    }
    ~wbIPBitmapButtonProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbIPBitmapButtonProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_BUTTON"); }

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoBitmapButton"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Bitmap"); }

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("bitmapbutton"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
    return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxBitmap& bitmap, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxBU_AUTODRAW, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, bitmap, pos, size, style, validator)"));
    }
protected:
};

#if 0

/*!
 * wxCheckBox proxy class.
 */

class wbCheckBoxProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbCheckBoxProxy)

public: 
    wbCheckBoxProxy() { SetTreeTitle(wxT("wxCheckBox")); }
    wbCheckBoxProxy(const wbCheckBoxProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbCheckBoxProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbCheckBoxProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_CHECKBOX"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoCheckBox"); }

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
    virtual wxString GetIconName() const { return wxT("checkbox"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& label, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, label, pos, size, style, validator)"));
    }

protected:
};

/*!
 * wxToggleButton proxy class.
 */

class wbToggleButtonProxy: public wbCheckBoxProxy
{
DECLARE_DYNAMIC_CLASS(wbToggleButtonProxy)

public: 
    wbToggleButtonProxy() { SetTreeTitle(wxT("wxToggleButton")); }
    wbToggleButtonProxy(const wbToggleButtonProxy& proxy): wbCheckBoxProxy(proxy)
    {
    }
    ~wbToggleButtonProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbToggleButtonProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_TOGGLEBUTTON"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxToggleButton"); }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("togglebutton"); }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/tglbtn.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/tglbtn.h"));
    };

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& label, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, label, pos, size, style, validator)"));
    }
protected:
};

/*!
 * wxChoice proxy class.
 */

class wbChoiceProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbChoiceProxy)

public: 
    wbChoiceProxy() { SetTreeTitle(wxT("wxChoice")); }
    wbChoiceProxy(const wbChoiceProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbChoiceProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbChoiceProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_CHOICE"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxChoice"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Strings"); }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("choice"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, const wxArrayString& choices, long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, choices, pos, size, style, validator)"));
    }
protected:
};

/*!
 * wxComboBox proxy class.
 */

class wbComboBoxProxy: public wbChoiceProxy
{
DECLARE_DYNAMIC_CLASS(wbComboBoxProxy)

public: 
    wbComboBoxProxy() { SetTreeTitle(wxT("wxComboBox")); }
    wbComboBoxProxy(const wbComboBoxProxy& proxy): wbChoiceProxy(proxy)
    {
    }
    ~wbComboBoxProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbComboBoxProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_COMBOBOX"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxComboBox"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Strings"); }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("combobox"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, const wxArrayString& choices = wxArrayString(), long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, pos, size, choices, style, validator)"));
    }

protected:
};

/*!
 * wxRadioBox proxy class.
 */

class wbRadioBoxProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbRadioBoxProxy)

public: 
    wbRadioBoxProxy() { SetTreeTitle(wxT("wxRadioBox")); }
    wbRadioBoxProxy(const wbRadioBoxProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbRadioBoxProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbRadioBoxProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_RADIOBOX"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxRadioBox"); }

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
    virtual wxString GetIconName() const { return wxT("radiobox"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& label, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, const wxArrayString& choices = wxArrayString(), int majorDimension = 0, long style = wxRA_SPECIFY_COLS, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, label, pos, size, choices, majorDimension, style, validator)"));
    }

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

protected:
};

/*!
 * wxRadioButton proxy class.
 */

class wbRadioButtonProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbRadioButtonProxy)

public: 
    wbRadioButtonProxy() { SetTreeTitle(wxT("wxRadioButton")); }
    wbRadioButtonProxy(const wbRadioButtonProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbRadioButtonProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbRadioButtonProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_RADIOBUTTON"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxRadioButton"); }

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
    virtual wxString GetIconName() const { return wxT("radiobutton"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& label = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, label, pos, size, style, validator)"));
    }

protected:
};

/*!
 * wxListBox proxy class.
 */

class wbListBoxProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbListBoxProxy)

public: 
    wbListBoxProxy() { SetTreeTitle(wxT("wxListBox")); }
    wbListBoxProxy(const wbListBoxProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbListBoxProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbListBoxProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_LISTBOX"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxListBox"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Strings"); }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("listbox"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, const wxArrayString& choices = wxArrayString(), long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, pos, size, choices, style, validator)"));
    }

protected:
};

/*!
 * wxCheckListBox proxy class.
 */

class wbCheckListBoxProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbCheckListBoxProxy)

public: 
    wbCheckListBoxProxy() { SetTreeTitle(wxT("wxMoCheckListBox")); }
    wbCheckListBoxProxy(const wbCheckListBoxProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbCheckListBoxProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbCheckListBoxProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_CHECKLISTBOX"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoCheckListBox"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Strings"); }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the names of all translatable properties in this proxy.
    virtual void EnumerateTranslatableProperties(wxArrayString& properties) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("listbox"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, const wxArrayString& choices = wxArrayString(), long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, pos, size, choices, style, validator)"));
    }

protected:
};

/*!
 * wxTextCtrl proxy class.
 */

class wbTextCtrlProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbTextCtrlProxy)

public: 
    wbTextCtrlProxy() { SetTreeTitle(wxT("wxMoTextCtrl")); }
    wbTextCtrlProxy(const wbTextCtrlProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbTextCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbTextCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_TEXT"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoTextCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Initial value"); }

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

/*!
 * wxSlider proxy class.
 */

class wbSliderProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbSliderProxy)

public: 
    wbSliderProxy() { SetTreeTitle(wxT("wxMoSlider")); }
    wbSliderProxy(const wbSliderProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbSliderProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbSliderProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Apply width and height properties.
    virtual wbApplyValue ApplySizeProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_SLIDER"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoSlider"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("slider"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, int value, int minValue, int maxValue, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxSL_HORIZONTAL, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, value, minValue, maxValue, pos, size, style, validator)"));
    }

protected:
};

/*!
 * wxGauge proxy class.
 */

class wbGaugeProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbGaugeProxy)

public: 
    wbGaugeProxy() { SetTreeTitle(wxT("wxMoGauge")); }
    wbGaugeProxy(const wbGaugeProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbGaugeProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbGaugeProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Apply width and height properties.
    virtual wbApplyValue ApplySizeProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxEmptyString; }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoGauge"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("gauge"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, int range, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxGA_HORIZONTAL, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, range, pos, size, style, validator)"));
    }

protected:
};

/*!
 * wxScrollBar proxy class.
 */

class wbScrollBarProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbScrollBarProxy)

public: 
    wbScrollBarProxy() { SetTreeTitle(wxT("wxMoScrollBar")); }
    wbScrollBarProxy(const wbScrollBarProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbScrollBarProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbScrollBarProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Apply width and height properties.
    virtual wbApplyValue ApplySizeProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_SCROLL"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoScrollBar"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/scrolbar.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/scrolbar.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("scrollbar"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxSB_HORIZONTAL, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, pos, size, style, validator)"));
    }

protected:
};

/*!
 * wxSpinCtrl proxy class.
 */

class wbSpinCtrlProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbSpinCtrlProxy)

public: 
    wbSpinCtrlProxy() { SetTreeTitle(wxT("wxMoSpinCtrl")); }
    wbSpinCtrlProxy(const wbSpinCtrlProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbSpinCtrlProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbSpinCtrlProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_SPINCTRL"); }
    virtual wxString GetEventType() { return wxT("wxSpinEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoSpinCtrl"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/spinctrl.h")) == wxNOT_FOUND)
          includes.Add(wxT("wx/spinctrl.h"));
    };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("spinctrl"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& value = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxSP_ARROW_KEYS, int minValue = 0, int maxValue = 100, int initialValue = 0):\
%BASECLASS%(parent, id, pos, size, style, minValue, maxValue, initialValue)"));
    }

protected:
};

/*!
 * wxSpinButton proxy class.
 */

class wbSpinButtonProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbSpinButtonProxy)

public: 
    wbSpinButtonProxy() { SetTreeTitle(wxT("wxMoSpinButton")); }
    wbSpinButtonProxy(const wbSpinButtonProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbSpinButtonProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbSpinButtonProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_SPIN"); }
    virtual wxString GetEventType() { return wxT("wxSpinEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoSpinButton"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/spinbutt.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/spinbutt.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("spinctrl"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxSP_HORIZONTAL):\
%BASECLASS%(parent, id, pos, size, style)"));
    }

protected:
};

/*!
 * wxStaticText proxy class.
 */

class wbStaticTextProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbStaticTextProxy)

public: 
    wbStaticTextProxy() { SetTreeTitle(wxT("wxMoStaticText")); }
    wbStaticTextProxy(const wbStaticTextProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbStaticTextProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStaticTextProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoStaticText"); }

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
    virtual wxString GetIconName() const { return wxT("statictext"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& label, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0):\
%BASECLASS%(parent, id, label, pos, size, style)"));
    }

protected:
};

/*!
 * wxStaticBitmap proxy class.
 */

class wbStaticBitmapProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbStaticBitmapProxy)

public: 
    wbStaticBitmapProxy() { SetTreeTitle(wxT("wxMoStaticBitmap")); }
    wbStaticBitmapProxy(const wbStaticBitmapProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbStaticBitmapProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStaticBitmapProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoStaticBitmap"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Get the 'default' property to indicate what should be
    /// edited when double-clicking.
    virtual wxString GetDefaultProperty() { return wxT("Bitmap"); }

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("staticbitmap"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxBitmap& label, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0):\
%BASECLASS%(parent, id, label, pos, size, style)"));
    }

protected:
};

/*!
 * wxStaticLine proxy class.
 */

class wbStaticLineProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbStaticLineProxy)

public: 
    wbStaticLineProxy() { SetTreeTitle(wxT("wxMoStaticLine")); }
    wbStaticLineProxy(const wbStaticLineProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbStaticLineProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStaticLineProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoStaticLine"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/statline.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/statline.h")); };

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("staticline"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxLI_HORIZONTAL):\
%BASECLASS%(parent, id, pos, size, style)"));
    }

protected:
};

/*!
 * wxStaticBox proxy class.
 */

class wbStaticBoxProxy: public wbControlProxy
{
DECLARE_DYNAMIC_CLASS(wbStaticBoxProxy)

public: 
    wbStaticBoxProxy() { SetTreeTitle(wxT("wxMoStaticBox")); }
    wbStaticBoxProxy(const wbStaticBoxProxy& proxy): wbControlProxy(proxy)
    {
    }
    ~wbStaticBoxProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStaticBoxProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxMoStaticBox"); }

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
    virtual wxString GetIconName() const { return wxT("staticbox"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxString& label, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxLI_HORIZONTAL):\
%BASECLASS%(parent, id, label, pos, size, style)"));
    }

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

protected:
};

#endif
    // 0

#endif
    // _WB_IPHONE_BASICCONTROLS_H_

