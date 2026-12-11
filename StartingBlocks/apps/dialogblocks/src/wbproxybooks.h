/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxybooks.h
// Purpose:     Book proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxybooks.h,v 1.8 2007/07/02 22:39:18 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBPROXYBOOKS_H_
#define _WB_WBPROXYBOOKS_H_

#include "wbproxy.h"

/*!
 * wxBookCtrl proxy class (base class for other book control proxies)
 */

class wbBookCtrlProxy: public wbControlProxy
{
DECLARE_CLASS(wbBookCtrlProxy)

public: 
    wbBookCtrlProxy() { SetTreeTitle(wxT("wxNotebook")); m_imageList = NULL; }
    wbBookCtrlProxy(const wbBookCtrlProxy& proxy): wbControlProxy(proxy)
    {
        m_imageList = NULL;
    }
    ~wbBookCtrlProxy() {};

    /// Destroys window/sizer pointers for all children of this proxy.
    virtual bool DestroyElements();

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Generate the contents of CreateControls()
    virtual wxString GenerateCPPCreateControls(int codeStyle) ;

    /// Helper for C++ generation (virtual from this class)
    virtual wxString GenerateCPPChildren(const wxString& parentVariable, int codeStyle) ;

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Reinitialise the notebook children, recreating
    /// children if necessary (if specified).
    virtual void Reinitialise(bool inEditor, bool createWindows = true);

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

    /// Allows special processing for removing the child's window from this parent window.
    /// The preference is for the child window not to be deleted, but if it must
    /// be deleted, the function will return true. Should return false if the window
    /// was not deleted.
    virtual bool OnRemoveChildWindowFromParent(wbProxy* childProxy);

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Adds the window to the parent sizer.
    void AddToParentSizer();

    /// Removes the Tab label property from a child if
    /// necessary.
    virtual void RemoveTabLabelProperty(wbProxy* child);

    /// Adds the Tab label property to a child if
    /// necessary.
    virtual void AddTabLabelProperty(wbProxy* child);

    /// Finds the wxImageList size from the page icons
    wxSize FindPageIconSize();
    wxSize FindPageIconSize(const wxArrayString& icons);

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("notebook"); }

    /// Make an English description of the control or sizer.
    virtual wxString GetEnglishDescriptionElement();

    /// Gets all the icon filenames for this notebook
    virtual int FindAllPageIcons(wxArrayString& icons, wxList& pages);

    /// Generates the image list, return true if one was 'created'
    bool GenerateImageList(wxString& str, const wxString& parentVariable);

    /// Creates the image list, return true if one was created
    virtual bool CreateImageList();

    /// Returns all the image filenames referenced by this object.
    virtual void EnumerateImageFilenames(wxArrayString& filenames, int imageType);

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesCPP(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesCPP(includes);
      if (includes.Index(wxT("wx/imaglist.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/imaglist.h")); };

    /// Sets the page icons
    bool SetPageIcons();

    /// Each control returns an array of strings, 1 per ctor, that can be used for both
    /// declarations and generating the implementation.
    virtual wxArrayString GetCPPConstructors()
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxBK_DEFAULT):\
%BASECLASS%(parent, id, pos, size, style)"));
    }

    /// Get the window styles using CombineStylesString. Translate some styles according to
    /// wxWidgets version
    virtual wxString GetWindowStylesString(const wxString& targetVersion, const wxString& styleTag = wxT("window-style"));

#if wbUSE_INTEGRITY_CHECKER
    /// Check for errors
    virtual void IntegrityCheck(wbIntegrityErrorInstanceArray& errors);
#endif

    /// Returns the palette page that should be selected when this proxy is selected
    virtual wxString GetPalettePageToSelect() const { return wxT("Containers"); }

protected:
    wxImageList*     m_imageList;
};


/*!
 * wxNotebook proxy class.
 */

class wbNotebookProxy: public wbBookCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbNotebookProxy)

public: 
    wbNotebookProxy() { SetTreeTitle(wxT("wxNotebook")); m_imageList = NULL; }
    wbNotebookProxy(const wbNotebookProxy& proxy): wbBookCtrlProxy(proxy)
    {
#if !wxCHECK_VERSION(2,5,2)
        m_notebookSizer = NULL;
#endif
    }
    ~wbNotebookProxy() {};

    /// Destroys the notebook, and sizer if necessary.
    virtual bool DestroyElement() ;

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbNotebookProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Helper for C++ generation
    virtual wxString GenerateCPPChildren(const wxString& parentVariable, int codeStyle) ;

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_NOTEBOOK_PAGE_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxNotebookEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxNotebook"); }

    /// We're a container.
    virtual bool IsContainer() const { return TRUE; }

    /// Adds the window to the parent sizer.
    void AddToParentSizer();

    /// Find the sizer item for this element.
    virtual wxSizerItem* FindSizerItem();

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/notebook.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/notebook.h")); };

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesCPP(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesCPP(includes);
      if (includes.Index(wxT("wx/imaglist.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/imaglist.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("notebook"); }

protected:
#if !wxCHECK_VERSION(2,5,2)
    wxNotebookSizer* m_notebookSizer;
#endif
};

/*!
 * wxListbook proxy class.
 */

class wbListbookProxy: public wbBookCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbListbookProxy)

public: 
    wbListbookProxy() { SetTreeTitle(wxT("wxListbook")); }
    wbListbookProxy(const wbListbookProxy& proxy): wbBookCtrlProxy(proxy)
    {
    }
    ~wbListbookProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbListbookProxy(*this); }

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_BOOK_PAGE_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxListbookEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxListbook"); }

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/listbook.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/listbook.h")); };

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesCPP(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesCPP(includes);
      if (includes.Index(wxT("wx/imaglist.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/imaglist.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("notebook"); }

protected:
};

/*!
 * wxChoicebook proxy class.
 */

class wbChoicebookProxy: public wbBookCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbChoicebookProxy)

public: 
    wbChoicebookProxy() { SetTreeTitle(wxT("wxChoicebook")); }
    wbChoicebookProxy(const wbChoicebookProxy& proxy): wbBookCtrlProxy(proxy)
    {
    }
    ~wbChoicebookProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbChoicebookProxy(*this); }

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_CHOICEBOOK_PAGE_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxChoicebookEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxChoicebook"); }

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/choicebk.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/choicebk.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("notebook"); }

protected:
};

#if wbUSE_TREEBOOK

/*!
 * wxTreebook proxy class.
 */

class wbTreebookProxy: public wbBookCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbTreebookProxy)

public: 
    wbTreebookProxy() { SetTreeTitle(wxT("wxTreebook")); }
    wbTreebookProxy(const wbTreebookProxy& proxy): wbBookCtrlProxy(proxy)
    {
    }
    ~wbTreebookProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbTreebookProxy(*this); }

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_TREEBOOK_PAGE_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxTreebookEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxTreebook"); }

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/treebook.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/treebook.h")); };

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesCPP(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesCPP(includes);
      if (includes.Index(wxT("wx/imaglist.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/imaglist.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("notebook"); }

    /// Reinitialise the notebook children, recreating
    /// children if necessary (if specified).
    virtual void Reinitialise(bool inEditor, bool createWindows = true);

    /// Adds the Tab label property to a child if
    /// necessary.
    virtual void AddTabLabelProperty(wbProxy* child);

    /// Removes the Tab label property from a child if
    /// necessary.
    virtual void RemoveTabLabelProperty(wbProxy* child);

    /// Helper for C++ generation (virtual from this class)
    virtual wxString GenerateCPPChildren(const wxString& parentVariable, int codeStyle) ;

protected:
};

#endif

#if wbUSE_TOOLBOOK

/*!
 * wxToolbook proxy class.
 */

class wbToolbookProxy: public wbBookCtrlProxy
{
DECLARE_DYNAMIC_CLASS(wbToolbookProxy)

public: 
    wbToolbookProxy() { SetTreeTitle(wxT("wxToolbook")); }
    wbToolbookProxy(const wbToolbookProxy& proxy): wbBookCtrlProxy(proxy)
    {
    }
    ~wbToolbookProxy() {};

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbToolbookProxy(*this); }

    /// Returns TRUE if this proxy's GenerateCPPCode generates
    //// child proxy code from within its own generator -- so don't repeat.
    virtual bool GeneratesCPPChildCode() { return TRUE; }

    /// Returns the event table macro for this element e.g. EVT_BUTTON.
    /// If returns the empty string, no event handler should be
    /// generated.
    virtual wxString GetEventTableMacro() { return wxT("EVT_TOOLBOOK_PAGE_CHANGED"); }
    virtual wxString GetEventType() { return wxT("wxToolbookEvent"); }

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName() { return wxT("wxToolbook"); }

    /// Returns TRUE if allows default event handling to
    /// occur inside editor
    virtual bool IsLive() { return TRUE; }

    /// Reinitialise the notebook children, recreating
    /// children if necessary (if specified).
    virtual void Reinitialise(bool inEditor, bool createWindows = true);

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes)
    { wbWindowProxy::EnumerateIncludeFilesH(includes);
      if (includes.Index(wxT("wx/toolbook.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/toolbook.h")); };

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

    /// Returns the icon name for this proxy
    virtual wxString GetIconName() const { return wxT("notebook"); }

protected:
};

#endif

/*!
 * wxCustomBook proxy class.
 */

class wbCustomBookProxy: public wbNotebookProxy
{
DECLARE_DYNAMIC_CLASS(wbCustomBookProxy)

public: 
    wbCustomBookProxy();
    wbCustomBookProxy(const wbCustomBookProxy& proxy);
    ~wbCustomBookProxy();

    /// Creates the window.
    virtual bool CreateElement(bool inEditor) ;

    /// Create basics
    void CreateBasic(wbProxy* parent);

    /// Adds properties.
    virtual void AddProperties(wbProxy* parent) ;

    /// Called when the user has changed a property.
    virtual wbApplyValue ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate) ;

    /// Clone the object
    virtual wbProxy* Clone() { return new wbCustomBookProxy(*this); }

    /// Generate C++ code for this element.
    virtual wxString GenerateCPPCode(int codeStyle) ;

    /// Helper for C++ generation
    virtual wxString GenerateCPPChildren(const wxString& parentVariable, int codeStyle) ;

    /// Get the C++ base class name
    virtual wxString GetCPPBaseClassName();

    /// Returns all the include files needed by this object.
    virtual void EnumerateIncludeFilesH(wxArrayString& includes);

    /// Enumerate all event handler information
    virtual void EnumerateEventHandlers(wbEventHandlerInfos* infos) ;

// Custom control-specific functions

    void InitializeFromDefinition(const wxString& defName);

    /// The custom control class
    const wxString& GetCustomControlClassName() const { return m_customControlClassName; }
    void SetCustomControlClassName(const wxString& name ) { m_customControlClassName = name; }

    /// The definition
    wbCustomControlDefinition* GetDefinition() const { return m_definition; }
protected:
    /// A copy of the custom control definition.
    /// Because it's a copy, it won't be affected by the definition
    /// being deleted.
    wbCustomControlDefinition*  m_definition;

    /// The custom control class
    wxString                    m_customControlClassName;
};

#endif
    // _WB_WBPROXYBOOKS_H_

