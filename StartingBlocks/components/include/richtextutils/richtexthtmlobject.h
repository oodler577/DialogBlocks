/////////////////////////////////////////////////////////////////////////////
// Name:        richtexthtmlobject.h
// Purpose:     HTML object implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2012-09-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTHTMLOBJECT_H_
#define _WX_RICHTEXTHTMLOBJECT_H_

/*!
 * Includes
 */

#include "richtextutils/richtextspecial.h"

// Current format for HTML object - can be used to determine which hex conversion to use (2 digit or 4 digit)
#define wxRICHTEXT_HTMLOBJECT_VERSION 1

/*!
    @class wxRichTextHTMLObjectTemplate

  Provides information about a particular kind of
  special object. Derive from this for each object, and
  provide Clone and other virtual functions.
 */

class wxRichTextHTMLObjectTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextHTMLObjectTemplate)
public:
    wxRichTextHTMLObjectTemplate() { Init(); }
    wxRichTextHTMLObjectTemplate(const wxRichTextHTMLObjectTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextHTMLObjectTemplate(*this); }

    void operator =(const wxRichTextHTMLObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextHTMLObjectTemplate& obj);

    void Init();

// Override these

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate text at this point?
    virtual bool CanGenerateText(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

    /// Can we generate SSML at this point?
    virtual bool CanGenerateSSML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Generate SSML at the start of the object
    virtual wxString GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const;

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Whether to show the property editor on left-click, instead of a URL dialog.
    virtual bool ShowPropertyEditorOnLeftClick(wxRichTextSpecialObject& WXUNUSED(obj)) { return false; }

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* WXUNUSED(obj)) const { return wxString(_("HTML Object")); }

#if wxUSE_RICHTEXT_FIELDS
    /// Gets the default background colour for the field.
    /// BLUE
    virtual wxColour GetDefaultColour() const { return wxColour(213, 213, 255); }
#endif

    /// Enable or disable HTNL objects
    static void SetHTMLObjectsEnabled(bool enable) { sm_enableHTMLObjects = enable; }

    /// Enable or disable HTML objects
    static bool GetHTMLObjectsEnabled() { return sm_enableHTMLObjects; }

    static wxString GetCurrentConfigurationName() { return sm_currentConfigurationName; }
    static void SetCurrentConfigurationName(const wxString& name) { sm_currentConfigurationName = name; }

protected:
    static bool         sm_enableHTMLObjects;
    static wxString     sm_currentConfigurationName;
};

/*
    @class wxRichTextHTMLInfo

    Stores image info for passing to image properties dialog.
  
*/

class wxRichTextHTMLInfo: public wxObject
{
DECLARE_CLASS(wxRichTextHTMLInfo)

public: 
    wxRichTextHTMLInfo() { Init(); }

    wxRichTextHTMLInfo(const wxRichTextHTMLInfo& info) { Copy(info); }
    wxRichTextHTMLInfo(const wxRichTextSpecialObject& obj);

    void operator =(const wxRichTextHTMLInfo& info) { Copy(info); }

    void Copy(const wxRichTextHTMLInfo& info);
    void CopyTo(wxRichTextSpecialObject& obj) const;

    void Init();

    const wxString& GetCode() const { return m_code; }
    void SetCode(const wxString& code) { m_code = code; }

    int GetVersion() const { return m_version; }
    void SetVersion(int ver) { m_version = ver; }

    const wxString& GetConfigurations() const { return m_configurations; }
    void SetConfigurations(const wxString& configs) { m_configurations = configs; }

    bool GetForceParagraphTag() const { return m_forceParagraphTag; }
    void SetForceParagraphTag(bool b) { m_forceParagraphTag = b; }

    bool AppliesToCurrentConfiguration() const;

    wxString        m_code;
    wxString        m_configurations;
    bool            m_forceParagraphTag;
    int             m_version;
};

#endif
    // _WX_RICHTEXTHTMLOBJECT_H_
