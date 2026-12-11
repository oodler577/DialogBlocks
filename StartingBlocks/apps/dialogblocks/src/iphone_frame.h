/////////////////////////////////////////////////////////////////////////////
// Name:        iphone_frame.h
// Purpose:     Frame-related proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-13
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_IPHONE_FRAME_H_
#define _WB_IPHONE_FRAME_H_

#include "propertyeditor/wbproperty.h"
#include "wbproxy.h"

#include "symbols.h"

class wbIPhonePreviewFrame;
class wbIPFrame;

/*!
 * wxMoFrame proxy class (in-editor).
 * Should really derive from wbTopLevelWindowProxy but
 * for now we just share using this hierarchy.
 */

class wbIPFrameProxy: public wbWindowProxy
{
DECLARE_DYNAMIC_CLASS(wbIPFrameProxy)

public:
 
    wbIPFrameProxy() { Init(); SetTreeTitle(wxT("wxMoFrame")); }
    wbIPFrameProxy(const wbIPFrameProxy& proxy): wbWindowProxy(proxy)
    {
        Init();
    }
    ~wbIPFrameProxy();

    void Init();

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Adds properties
    virtual void AddProperties(wbProxy* parent);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbIPFrameProxy(*this); }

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
    void SetPreviewFrame(wbIPhonePreviewFrame* frame) { m_previewFrame = frame; }
    wbIPhonePreviewFrame* GetPreviewFrame() const { return m_previewFrame ; }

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

    /// We're a container
    virtual bool IsContainer() const { return true; }

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

protected:
    wbIPhonePreviewFrame*   m_previewFrame;
    wbIPFrame*              m_frame;
};

/*!
 * wxMoFrame proxy class (standalone frame).
 */

class wbStandaloneIPFrameProxy: public wbIPFrameProxy
{
DECLARE_DYNAMIC_CLASS(wbStandaloneIPFrameProxy)

public:
 
    wbStandaloneIPFrameProxy() { SetTreeTitle(wxT("wxFrame")); };
    wbStandaloneIPFrameProxy(const wbStandaloneIPFrameProxy& proxy): wbIPFrameProxy(proxy)
    {
    }
    ~wbStandaloneIPFrameProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Destroys the window
    virtual bool DestroyElement();

    /// Clone the object
    virtual wbProxy* Clone() { return new wbStandaloneIPFrameProxy(*this); }

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate);

protected:
};

#endif
    // _WB_IPHONE_FRAME_H_

