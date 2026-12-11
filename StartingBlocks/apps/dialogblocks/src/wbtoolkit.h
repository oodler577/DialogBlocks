/////////////////////////////////////////////////////////////////////////////
// Name:        wbtoolkit.h
// Purpose:     Base class for toolkit description - what palettes are displayed,
//              how proxies are created, how the editor is created, etc.
//              This allows for switching between different behaviours - iPhone
//              development is different from a standard app, for example.
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-13
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_WBTOOLKIT_H_
#define _WB_WBTOOLKIT_H_

#include "wx/dynarray.h"

#include "symbols.h"

class wxConfigBase;
class wbProxy;

class wbAppKindNames
{
public:
    wbAppKindNames(const wxString& name1 = wxEmptyString, const wxString& name2 = wxEmptyString,
        const wxString& name3 = wxEmptyString, const wxString& name4 = wxEmptyString);

    const wxArrayString& GetStrings() const { return m_strings; }
    wxArrayString& GetStrings() { return m_strings; }

    wxArrayString m_strings;
};

/*
    @class wbToolkit

    A class whose responsibility it is to define the behaviour for a particular
    kind of toolkit, e.g. standard or iPhone. Create proxy objects and other responsibilities.
    DialogBlocks chooses the toolkit module corresponding to the current
    palette set selection, so that different toolkit modules can
    use the same IDs in different ways .

 */

class wbElementDescriptions;
class wbDialogDocument;

class wbToolkit: public wxObject
{
public:
    wbToolkit(const wxString& appKind = wxEmptyString): m_appKind(appKind) { }

    /// Called to create a proxy given an identifier. Return the proxy in newProxy,
    /// and return false only if not processed.
    virtual bool CreateProxy(wbElementDescriptions* descriptions, int id, wbDialogDocument* doc, wbProxy** newProxy) = 0;
    
    /// Implement to add elements to the descriptions object.
    virtual bool AddElements(wbElementDescriptions* elements) = 0;

    /// Implement to provide base classes for the New Dialog dialog.
    virtual wxArrayString GetBaseClassesForNewElement(wbElementDescriptions* elements, int id) = 0;

    /// Implement to provide the id of the app class to create for this toolkit/app kind.
    virtual int GetAppId() = 0;

    /// Initializes the new proxy by calling its Create function
    static wbProxy* InitProxy(wbProxy* proxy, wbProxy* parent);

    void SetAppKind(const wxString& name) { m_appKind = name; }
    const wxString& GetAppKind() const { return m_appKind; }

    void SetDisplayName(const wxString& name) { m_displayName = name; }
    const wxString& GetDisplayName() const { return m_displayName; }

    void SetDescription(const wxString& descr) { m_description = descr; }
    const wxString& GetDescription() const { return m_description; }

    void SetDefaultWindowSize(const wxSize& sz) { m_defaultWindowSize = sz; }
    const wxSize& GetDefaultWindowSize() const { return m_defaultWindowSize; }

    wxString    m_appKind;
    wxString    m_displayName;
    wxString    m_description;

    wxSize      m_defaultWindowSize;
};

#define wbStandardPaletteModule wxT("Standard palette module")
#define wbiPhonePaletteModule wxT("iPhone palette module")
#define wbAnyPaletteModule wxEmptyString

WX_DEFINE_ARRAY_PTR(wbToolkit*, wbToolkitArray);

#endif
    // _WB_WBTOOLKIT_H_

