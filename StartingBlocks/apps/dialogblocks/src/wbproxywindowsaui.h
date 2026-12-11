/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxywindowsaui.h
// Purpose:     AUI-related classes
// Author:      Julian Smart
// Modified by:
// Created:     2007-01-17
// RCS-ID:      $Id: wbproxywindowsaui.h,v 1.5 2007/09/05 18:29:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBPROXYWINDOWSAUI_H_
#define _WB_WBPROXYWINDOWSAUI_H_

#include "wbproxycontrolsadv.h"
#include "wbproxybooks.h"

class wxAuiNotebook;

/*!
 * wxAuiNotebook proxy class.
 */

class wbAuiNotebookProxy: public wbNotebookProxy
{
DECLARE_DYNAMIC_CLASS(wbAuiNotebookProxy)

public: 
    wbAuiNotebookProxy() { SetTreeTitle(wxT("wxAuiNotebook")); m_imageList = NULL; }
    wbAuiNotebookProxy(const wbAuiNotebookProxy& proxy): wbNotebookProxy(proxy)
    {
    }
    ~wbAuiNotebookProxy() {};

    /// Destroys the notebook, and sizer if necessary.
    virtual bool DestroyElement() ;

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Reinitialise the children
    virtual void Reinitialise(bool inEditor, bool createWindows = true);

    /// Allows a proxy class to take action after
    /// a child has been shown in the editor
    virtual void OnShowChild(wbProxy* proxy);

    /// Allows special processing for removing the child's window from this parent window.
    /// The preference is for the child window not to be deleted, but if it must
    /// be deleted, the function will return true. Should return false if the window
    /// was not deleted.
    virtual bool OnRemoveChildWindowFromParent(wbProxy* childProxy);

    /// Clone the object
    virtual wbProxy* Clone() { return new wbAuiNotebookProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Helper for C++ generation
    virtual wxString GenerateCPPChildren(const wxString& parentVariable, int codeStyle) ;

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Returns event class
    virtual wxString GetEventType() { return wxT("wxAuiNotebookEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxAuiNotebook"); }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/aui/auibook.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/aui/auibook.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType);

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("notebook"); }

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxAUI_NB_DEFAULT_STYLE):\
%BASECLASS%(parent, id, pos, size, style)"));
    }

protected:
};

#endif
    // _WB_WBPROXYWINDOWSAUI_H_

