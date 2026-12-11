/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextmultipurposefield.h
// Purpose:     General field property for date, time, variable number etc.
// Author:      Julian Smart
// Modified by:
// Created:     2014-04-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTHTML_MULTIPURPOSEFIELD_H_
#define _WX_RICHTEXTHTML_MULTIPURPOSEFIELD_H_

/*!
 * Includes
 */

#include "wx/dynarray.h"
#include "wx/richtext/richtextbuffer.h"
#include "wx/richtext/richtextstyles.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextspecial.h"
#include "propertyeditor/propertyeditor.h"

class wxRichTextMultiPurposeFieldData;

/*!
  @class wxRichTextMultiPurposeFieldTemplate

  Implements fields. This is a base class to be used by other classes that implement actual fields.
 */

class wxRichTextMultiPurposeFieldTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextMultiPurposeFieldTemplate)
public:

    wxRichTextMultiPurposeFieldTemplate() { Init(); }
    wxRichTextMultiPurposeFieldTemplate(const wxRichTextMultiPurposeFieldTemplate& obj) { Copy(obj); }

    // Flags passed GetFieldProperties
    enum { SHOW_ALL_PROPERTIES = 0x01, SHOW_IMPORTANT_PROPERTIES = 0x02 };

    // Flags returned from PropertyValueChanged
    enum { ACTION_NONE = 0x00, ACTION_REFRESH_ALL = 0x01 };

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextMultiPurposeFieldTemplate(*this); }

    void operator =(const wxRichTextMultiPurposeFieldTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextMultiPurposeFieldTemplate& obj);

    void Init();

// Override these

    /// Gets the default background colour for the field.
    virtual wxColour GetDefaultColour() const;

    /// Gets the defaults for the field.
    virtual wxRichTextAttr GetDefaultAttributes() const;

    /// Helper for inserting image and setting the URL, which may be all
    /// that some new object insertions require.
    virtual bool InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& sel, wxRichTextSpecialObject& obj, const wxRichTextAttr& attr = wxRichTextAttr());

    /// Helper for creating a field/special object
    virtual wxRichTextObject* CreateField(wxRichTextSpecialObject& obj, const wxRichTextAttr& attr = wxRichTextAttr());

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Returns @true if an editor can be shown for this type and object.
    /// NB: don't route this through wxRichTextObject::CanEditProperties or there will
    /// be a loop.
    virtual bool CanEditProperties(wxRichTextObject* obj) const;

    /// Returns @true if this object can apply attributes that have been applied to it.
    /// E.g. a page reference should take attributes, but 'em' should leave it for the object to handle.
    virtual bool CanApplyOwnAttributes(wxRichTextObject* WXUNUSED(obj)) const { return true; }

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate text at this point?
    virtual bool CanGenerateText(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Can we generate SSML at this point?
    virtual bool CanGenerateSSML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return true; }

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const;

    /// Generate SSML at the start of the object
    virtual wxString GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer) const;

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const;

    /// Generate text at the start of the object
    virtual wxString GenerateTextStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* obj) const;

    /// Get bookmarks defined by this object, if any
    virtual bool GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const;

#if 0
    /// Is this field a link (cross-reference)?
    virtual bool IsXRef(wxRichTextObject* obj);

    /// Get the link for this field
    virtual wxString GetXRef(wxRichTextObject* obj);

    /// Set the link for this field
    virtual void SetXRef(wxRichTextObject* obj, const wxString& xref);
#endif

// New functions

    /// Gets the defaults for a field object as a static function.
    static wxRichTextAttr GetStandardFieldAttributes();

    /// Gets the field types
    static bool GetFieldTypes(wxArrayString& fieldTypes);

    /// Gets the field type information
    virtual bool GetFieldTypeInfo(const wxString& fieldType, wxString& displayName, wxString& descr);

    /// Gets the properties for a given type, including any values already in the field.
    /// Add to properties, and if necessary check existingProperties since it might effect what we
    /// properties we add (e.g. bib citation type)
    virtual bool GetFieldProperties(wxRichTextObject* obj, const wxString& name, wbProperties& properties,
                                    const wxRichTextProperties& existingProperties, int flags);

    /// Updates the value and other dynamic aspects
    virtual bool UpdateFieldValues(const wxString& fieldType, wxRichTextProperties& properties);

    /// Applies the editor properties to the field object
    virtual bool ApplyFieldProperties(wxRichTextProperties& objProperties, const wbProperties& properties);

    /// A chance to alter data from the field before editing.
    virtual bool BeforeFieldEdited(wxRichTextProperties& WXUNUSED(properties)) { return true; }

    /// A chance to update the labels for the field, to change how it looks in the editor, or any other updates
    /// needed after editing field data such as sync'ing with a central repository.
    virtual bool AfterFieldEdited(wxRichTextProperties& properties);

    /// Sets the values in 'properties' from values in the object
    virtual bool SetPropertyValues(wxRichTextObject* obj, const wxString& name, const wbProperties& properties);

    /// Prompts for and inserts a new field
    static wxRichTextField* PromptForNewField(wxRichTextCtrl* ctrl, const wxString& caption = _("New Field"), const wxString& fieldType = wxEmptyString);

    /// Prompts for and inserts a new field, virtual function for a specific field type that can be overridden.
    virtual wxRichTextField* DoPromptForNewField(wxRichTextCtrl* ctrl, const wxString& caption = _("New Field"));

    /// Shows initial dialog before the main new field dialog. Return false only if the user cancelled the new field operation.
    virtual bool ShowInitialNewFieldPrompt(wxRichTextCtrl* ctrl, const wxString& caption, wxRichTextProperties& properties) { return true;  }

    /// Edits a value using a custom editor, return false if there is no appropriate custom editor
    virtual bool EditPropertyDetails(wxWindow* parentWindow, wbProperties& properties, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue);

    /// Can we edit this property with a detailed editor?
    virtual bool CanEditPropertyDetails(wbProperty* prop) { return false; }

    /// Can we show the "Show all properties" control in the field editor?
    virtual bool CanShowShowAllProperties() { return false; }

    /// Called when a property is edited. Return an action or ACTION_NONE.
    virtual int PropertyValueChanged(wxRichTextMultiPurposeFieldData* data, wbProperty* prop, const wxVariant& oldValue) { return ACTION_NONE; }

    // The default property to be edited when showing the dialog
    const wxString& GetDefaultPropertyName() const { return m_defaultPropertyName; }
    void SetDefaultPropertyName(const wxString& name) { m_defaultPropertyName = name; }

protected:

    // The default property to be edited when showing the dialog
    wxString    m_defaultPropertyName;
};

#endif
    // _WX_RICHTEXTHTML_MULTIPURPOSEFIELD_H_
