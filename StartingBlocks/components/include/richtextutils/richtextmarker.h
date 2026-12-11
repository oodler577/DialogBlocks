/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextmarker.h
// Purpose:     An invisible marker for implementing highlighting, for example
//              when speaking text.
// Author:      Julian Smart
// Modified by:
// Created:     2015-09-11
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTMARKER_H_
#define _WX_RICHTEXTMARKER_H_

/*!
 * Includes
 */

#include "richtextutils/richtexthtml_properties.h"

#if wxUSE_RICHTEXT_ELEMENTS

class wxRichTextMarkerInfo
{
public:
    wxRichTextMarkerInfo() { Init(); }

    void Init();
    void Copy(const wxRichTextMarkerInfo& info);

    void TransferFrom(const wxRichTextProperties& properties);
    void TransferTo(wxRichTextProperties& properties);

    void operator=(const wxRichTextMarkerInfo& info) { Copy(info); }
    bool operator==(const wxRichTextMarkerInfo& info) const;

    wxString        m_markerType;
    wxString        m_markerName;
    wxRichTextAttr  m_attr;
};

/*!
    @class wxRichTextMarkerTemplate
 */

class wxRichTextMarkerTemplate: public wxRichTextHTMLElementTemplate
{
    DECLARE_CLASS(wxRichTextMarkerTemplate)
public:

    wxRichTextMarkerTemplate() { Init(); }
    wxRichTextMarkerTemplate(const wxRichTextMarkerTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextMarkerTemplate(*this); }

    void operator =(const wxRichTextMarkerTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextMarkerTemplate& obj);

    void Init();

// Override these

    /// Gets the default background colour for the field.
    virtual wxColour GetDefaultColour() const;

    /// Updates labels for the tag
    virtual void UpdateFieldLabels(wxRichTextSpecialObject& obj);

    /// Helper for inserting image and setting the URL, which may be all
    /// that some new object insertions require.
    virtual bool InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& sel, wxRichTextSpecialObject& obj, const wxRichTextAttr& attr = wxRichTextAttr());

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Returns @true if an editor can be shown for this type and object.
    /// NB: don't route this through wxRichTextObject::CanEditProperties or there will
    /// be a loop.
    virtual bool CanEditProperties(wxRichTextObject* obj) const;

    /// Returns @true if an editor should be shown after initial insertion.
    virtual bool CanEditPropertiesInitially(wxRichTextObject* WXUNUSED(obj)) const { return true; }

    /// Returns @true if a tooltip can be shown for this object.
    virtual bool CanShowTooltip(wxRichTextObject* obj) const;

    /// Returns @true if we want to mark content between opening and closing tags.
    virtual bool CanHighlightContent(wxRichTextObject* obj) const;

    /// Returns the extra attributes to add to content between opening and closing tags.
    virtual wxRichTextAttr GetContentHighlightAttributes(wxRichTextObject* obj) const;

    /// Whether this object is visible
    virtual bool IsVisible(wxRichTextObject* WXUNUSED(obj)) const { return false; }

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

    /// Can we generate text at this point?
    virtual bool CanGenerateText(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

// New functions

    /// Gets the defaults for a note object as a static function.
    static wxRichTextAttr GetStandardMarkerAttributes();

protected:
};

#endif
    // wxUSE_RICHTEXT_ELEMENTS

#endif
    // _WX_RICHTEXTMARKER_H_
