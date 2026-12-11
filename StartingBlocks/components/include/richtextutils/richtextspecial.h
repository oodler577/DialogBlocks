/////////////////////////////////////////////////////////////////////////////
// Name:        richtextspecial.h
// Purpose:     Special object implementation for wxRTC
//              Footnotes, index entries etc. can be implemented as
//              special URLs and/or text formatted with special styles.
//              This provides a generic framework for implementing
//              special objects and their properties within a URL.
//              Ultimately, we might have reimplement them as proper
//              rich text objects with properties, in a future version
//              of wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2010-08-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTSPECIAL_H_
#define _WX_RICHTEXTSPECIAL_H_

class wxRichTextSpecialObject;
class wxRichTextHTMLAdvHandler;
class wxRichTextODTHandler;

/*!
 * Includes
 */

// TODO: should really have a more generic class for properties

#include "wx/dynarray.h"
#include "wx/hashmap.h"
#include "wx/richtext/richtextctrl.h"
#include "propertyeditor/wbproperty.h"

// Whether to use rich text fields in 2.9.4+, instead
// of images. Continue to support images.
#ifdef wxHAVE_RICHTEXT2 // wxHAVE_RICHTEXT_FIELDS
#define wxUSE_RICHTEXT_FIELDS 1
#else
#define wxUSE_RICHTEXT_FIELDS 0
#endif

class wxRichTextProperties;
class wxRichTextFieldTypeSpecialObject;
class wxRichTextSymbolHighlightManager;
class wxRichTextFieldAttributeProvider;
class wxRichTextSSMLHandler;

/*!
    @class wxRichTextSpecialObjectTemplate

  Provides information about a particular kind of
  special object. Derive from this for each object, and
  provide Clone and other virtual functions.
 */

class wxRichTextSpecialObjectTemplate: public wxObject
{
    DECLARE_CLASS(wxRichTextSpecialObjectTemplate)
public:
    
    // Parse behaviour to be returned by GetParseBehaviour
    enum {
        Parse_None =                     0x0000,
        Parse_NoBracketedContent =       0x0001,
        Parse_OutputBracketedContent =   0x0002,
        Parse_IgnoreBracketedContent =   0x0004,
        Parse_IgnoreObject =             0x0008,
        Parse_NoParagraph =              0x0010, /* If object is by itself, don't generate paragraph tag for it */
        Parse_ForbidParagraph =          0x0020, /* don't generate paragraph tag in any circumstances if this tag is present */
        Parse_ProvideBuffer =            0x0040,
        Parse_PhaseOneOnly =             0x0080, /* only process the object in Phase One - before processing the whole paragraph */
        Parse_PhaseTwoOnly =             0x0100, /* only process the object in Phase One - during processing of the paragraph */
        Parse_PhaseThreeOnly =           0x0200, /* only process the object in Phase One - after processing the whole paragraph */
        Parse_NoBufferParagraphs =       0x0400 /* whether paragraph tags are needed around the special object's buffer, if used */
    };

    // Input format flags passed to GetParseBehaviour
    enum {
        Format_None =                    0x0000,
        Format_HTML =                    0x0001,
        Format_Text =                    0x0002,
        Format_ODT =                     0x0004,
        Format_SSML =                    0x0008,
        Format_DTB =                     0x0010
    };

    // Flags to indicate how code generation should be done
    enum {
        Code_XHTML =                     0x0001,
        Code_BasicHTML =                 0x0002,
        Code_Mobipocket =                0x0004,
        Code_MobipocketOptimizations =   0x0008, // Extra optimizations e.g. bookmark position
        Code_iBooks =                    0x0010
    };

    wxRichTextSpecialObjectTemplate()
    {
        Init();
    }

    wxRichTextSpecialObjectTemplate(const wxString& name, const wxString& displayName)
    {
        Init();

        m_name = name;
        m_displayName = displayName;
    }

    virtual wxRichTextSpecialObjectTemplate* Clone() const = 0;

    wxRichTextSpecialObjectTemplate(const wxRichTextSpecialObjectTemplate& obj) { Copy(obj); }
    void operator =(const wxRichTextSpecialObjectTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextSpecialObjectTemplate& obj);

    void Init();

    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    void SetDisplayName(const wxString& name) { m_displayName = name; }
    const wxString& GetDisplayName() const { return m_displayName; }

    void SetDescription(const wxString& descr) { m_description = descr; }
    const wxString& GetDescription() const { return m_description; }

    void SetProperties(const wbProperties& props) { m_properties = props; }
    const wbProperties& GetProperties() const { return m_properties; }
    wbProperties& GetProperties() { return m_properties; }

    void SetGlobalProperties(const wbProperties& props) { m_globalProperties = props; }
    const wbProperties& GetGlobalProperties() const { return m_globalProperties; }
    wbProperties& GetGlobalProperties() { return m_globalProperties; }

    wxBitmap& GetBitmap() { return m_bitmap; }
    const wxBitmap& GetBitmap() const { return m_bitmap; }
    void SetBitmap(const wxBitmap& bitmap) { m_bitmap = bitmap; }

    /// Flags determining how the template will be parsed
    int GetFlags() const { return m_flags; }
    void SetFlags(int flags) { m_flags = flags; }

    /// Add property as part of the template for an object.
    wbProperty* AddProperty(const wxString& name, const wxString& value, const wxString& descr);

    /// Add a global property, not as a template for an individual object, but for changing e.g.
    /// code generation behaviour.
    wbProperty* AddGlobalProperty(const wxString& name, const wxString& value);

    /// Returns true if this has per-object display attributes that we query via GetEffectiveDisplayName
    virtual bool HasPerObjectAttributes() const { return false; }

    /// In case the name for finding the highlighting object is actually dependent on properties
    /// within the object, and not just the object name.
    virtual wxString GetEffectiveDisplayName(const wxRichTextObject* obj) const { return GetDisplayName(); }

    /// Helper for creating a field/special object
    virtual wxRichTextObject* CreateField(wxRichTextSpecialObject& obj, const wxRichTextAttr& attr = wxRichTextAttr());

    /// Helper for inserting image and setting the URL, which may be all
    /// that some new object insertions require.
    virtual bool InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& sel, wxRichTextSpecialObject& obj, const wxRichTextAttr& attr = wxRichTextAttr());

    /// Helper for appending a special object to a paragraph.
    virtual wxRichTextObject* AppendImage(wxRichTextCompositeObject* richTextObject, wxRichTextSpecialObject& obj, const wxRichTextAttr& attr = wxRichTextAttr());

    /// Helper for inserting a special object into a paragraph.
    virtual wxRichTextObject* InsertImage(wxRichTextCompositeObject* richTextObject, wxRichTextSpecialObject& obj, wxRichTextObject* inFrontOf = NULL, const wxRichTextAttr& attr = wxRichTextAttr());

#ifdef wxHAVE_RICHTEXT2
    /// Replaces the object with a field, inserting it in the buffer.
    virtual wxRichTextField* ConvertToField(wxRichTextObject* obj);
#endif

// Override these

    /// Create a special object of this kind at the given point in the control,
    /// applying the URL and maybe inserting other text and applying styles
    /// (e.g. applying for a footnote: insert an image with URL for this object,
    /// insert square brackets, apply a footnote source style, and position
    /// the cursor between the square brackets.
    virtual bool InsertSpecialObject(wxRichTextCtrl* ctrl, const wxRichTextRange& sel, wxRichTextSpecialObject& obj);

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj) = 0;
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxString& url, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Returns @true if an editor can be shown for this type and object.
    /// NB: don't route this through wxRichTextObject::CanEditProperties or there will
    /// be a loop.
    virtual bool CanEditProperties(wxRichTextObject* WXUNUSED(obj)) const { return true; }

    /// Returns @true if an editor should be shown after initial insertion.
    virtual bool CanEditPropertiesInitially(wxRichTextObject* WXUNUSED(obj)) const { return false; }

    /// Returns @true if a tooltip can be shown for this object.
    virtual bool CanShowTooltip(wxRichTextObject* WXUNUSED(obj)) const { return false; }

    /// Returns tooltip HTML for this object.
    virtual wxString GetTooltipHTML(wxRichTextObject* WXUNUSED(obj), const wxColour& WXUNUSED(bgColour),
        const wxColour& WXUNUSED(fgColour)) const { return wxEmptyString; }

    /// Fills in tooltip colours if not set
    virtual bool InstantiateTooltipColours(wxColour& bgColour, wxColour& fgColour) const;

    /// Creates tooltip header
    virtual wxString CreateTooltipHTMLHeader(const wxColour& bgColour, const wxColour& fgColour) const;

    /// Returns @true if we want to mark content between opening and closing tags.
    virtual bool CanHighlightContent(wxRichTextObject* WXUNUSED(obj)) const { return false; }

    /// Returns the extra attributes to add to content between opening and closing tags.
    virtual wxRichTextAttr GetContentHighlightAttributes(wxRichTextObject* WXUNUSED(obj)) const { return wxRichTextAttr(); }

    /// Whether this object is visible
    virtual bool IsVisible(wxRichTextObject* WXUNUSED(obj)) const { return true; }

    /// Returns @true if this object can apply attributes that have been applied to it.
    /// E.g. a page reference should take attributes, but 'em' should leave it for the object to handle.
    virtual bool CanApplyOwnAttributes(wxRichTextObject* WXUNUSED(obj)) const { return false; }

    /// Returns @true if this object stores a buffer (and can use wxRichTextBufferObjectInfo for generic
    /// processing of it)
    virtual bool IsBufferObject(wxRichTextObject* WXUNUSED(obj)) const { return false; }

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) const { return 0; }

    /// Can we generate HTML at this point?
    virtual bool CanGenerateHTML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

    /// Can we generate ODT at this point?
    virtual bool CanGenerateODT(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

    /// Can we generate text at this point?
    virtual bool CanGenerateText(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

    /// Can we generate SSML at this point?
    virtual bool CanGenerateSSML(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj)) const { return false; }

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags), wxRichTextBuffer* WXUNUSED(buffer), wxRichTextHTMLAdvHandler* WXUNUSED(htmlHandler)) const { return wxEmptyString; }

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) const { return wxEmptyString; }

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags), wxRichTextBuffer* WXUNUSED(buffer), wxRichTextODTHandler* WXUNUSED(odtHandler)) const { return wxEmptyString; }

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int flags) const { return wxEmptyString; }

    /// Generate text at the start of the object
    virtual wxString GenerateTextStart(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int flags) const { return wxEmptyString; }

    /// Generate text at the end of the object
    virtual wxString GenerateTextEnd(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int flags) const { return wxEmptyString; }

    /// Generate SSML at the start of the object
    virtual wxString GenerateSSMLStart(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags), wxRichTextBuffer* WXUNUSED(buffer), wxRichTextSSMLHandler* WXUNUSED(ssmlHandler)) const { return wxEmptyString; }

    /// Generate SSML at the end of the object
    virtual wxString GenerateSSMLEnd(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) const { return wxEmptyString; }

    /// Expand this object when preprocessing, inserting and deleting objects as necessary
    /// Return @true if the object or buffer was changed.
    virtual bool Expand(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) { return false; }

    /// Get bookmarks defined by this object, if any
    virtual bool GetBookmarks(wxRichTextSpecialObject& WXUNUSED(obj), wxArrayString& WXUNUSED(bookmarks)) const { return false; }

    /// Get the property names for any bookmarks or URLs defined by this object, if any,
    /// so that we can preprocess all such references in the application.
    /// Doesn't include the URL property, since it's assumed to be present in some objects
    /// anyway.
    virtual bool GetReferencePropertyNames(wxRichTextSpecialObject& WXUNUSED(obj), wxArrayString& WXUNUSED(names)) const { return false; }

    /// Whether to show the property editor on left-click, instead of a URL dialog.
    virtual bool ShowPropertyEditorOnLeftClick(wxRichTextSpecialObject& WXUNUSED(obj)) { return true; }

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* obj) const = 0;

    /// Is this field a link (cross-reference)?
    virtual bool IsXRef(wxRichTextObject* obj) { return false; }

    /// Get the link for this field
    virtual wxString GetXRef(wxRichTextObject* obj) { return wxEmptyString; }

    /// Set the link for this field
    virtual void SetXRef(wxRichTextObject* obj, const wxString& xref) {}

#if wxUSE_RICHTEXT_FIELDS
    /// Updates the value and other dynamic aspects. Used by field templates only.
    virtual bool UpdateFieldValues(const wxString& fieldType, wxRichTextProperties& properties) { return false; }

    /// Returns the field type definition associated with this object template. The field type
    /// definition specifies how the associated field will be rendered.
    wxRichTextFieldTypeSpecialObject* GetFieldType() const { return m_fieldType; }

    /// Sets the field type definition.
    void SetFieldType(wxRichTextFieldTypeSpecialObject* fieldType) { m_fieldType = fieldType; }

    /// Adds the field type definition to the global type definition database,
    /// and also records the association with this template.
    void AddFieldType(wxRichTextFieldTypeSpecialObject* fieldType);
    void AddFieldType(const wxString& objName, const wxString& fieldName, const wxBitmap& bitmap);

    /// Gets the defaults for the field.
    virtual wxRichTextAttr GetDefaultAttributes() const;

    /// Gets the default background colour for the field.
    virtual wxColour GetDefaultColour() const;

    /// Gets the defaults as a static function.
    static wxRichTextAttr GetStandardAttributes();

    /// Gets the defaults for content referenced by the tag
    virtual wxRichTextAttr GetDefaultContentAttributes() const;
    
    /// Hint to the field drawing code to draw the field as close as possibly to normal text
    virtual bool GetDrawFieldAsText() const { return false; }
#endif

    /// Should we be able to edit attributes affecting highlighting?
    virtual bool CanEditHighlighting() const { return true; }

    /// Sets the properties FieldLabel (and optionally FieldObjectNameOverride)
    /// so that wxRichTextFieldTypeSpecialObject can render the labels inside the field.
    /// Call this when the user has made edits that might affect the field label(s).
    virtual void UpdateFieldLabels(wxRichTextSpecialObject& WXUNUSED(obj)) {}

    void SetContentAttr(const wxRichTextAttr& attr) { m_contentAttr = attr; }
    wxRichTextAttr GetContentAttr() const { return m_contentAttr; }

    /// Global switch for tooltips
    static bool GetEnableTooltips() { return m_enableTooltips; }
    static void SetEnableTooltips(bool b) { m_enableTooltips = b; }

protected:

    wxString        m_name;
    wxString        m_displayName;
    wxString        m_description;
    wbProperties    m_properties;
    wbProperties    m_globalProperties;
    wxBitmap        m_bitmap;
    int             m_flags;
#if wxUSE_RICHTEXT_FIELDS
    wxRichTextFieldTypeSpecialObject*   m_fieldType;
#endif
    // Doesn't need to be saved or loaded here since is done via highlighting items.
    wxRichTextAttr  m_contentAttr;
    static bool     m_enableTooltips;
};

// WX_DECLARE_OBJARRAY(wxRichTextSpecialObjectTemplate, wxRichTextSpecialObjectTemplateArray);

WX_DEFINE_ARRAY_PTR(wxRichTextSpecialObjectTemplate*, wxRichTextSpecialObjectTemplatePtrArray);

/*!
    @class wxRichTextSpecialObjectTemplates

    A database of available special object templates.
 */

WX_DECLARE_STRING_HASH_MAP(int, wxRichTextSpecialObjectTemplatesHashMap);

class wxRichTextSpecialObjectTemplates: public wxObject
{
    DECLARE_CLASS(wxRichTextSpecialObjectTemplates)
public:
    wxRichTextSpecialObjectTemplates()
    {
        Init();
    }
    ~wxRichTextSpecialObjectTemplates();

    wxRichTextSpecialObjectTemplates(const wxRichTextSpecialObjectTemplates& objs) { Copy(objs); }
    void operator =(const wxRichTextSpecialObjectTemplates& objs) { Copy(objs); }

    /// Copy
    void Copy(const wxRichTextSpecialObjectTemplates& objs);

    /// Clear
    void Clear();

    /// Initialize
    void Init();

    /// Add an object template
    void AddObjectTemplate(wxRichTextSpecialObjectTemplate* templ) { m_objectTemplates.Add(templ); }

    /// Get the specified object template
    const wxRichTextSpecialObjectTemplate& GetObjectTemplate(size_t i) const { return *(m_objectTemplates[i]); }
    wxRichTextSpecialObjectTemplate& GetObjectTemplate(size_t i) { return *(m_objectTemplates[i]); }

    /// Find the named template
    wxRichTextSpecialObjectTemplate* FindObjectTemplate(const wxString& name) const;

    /// Create a hash map to speed up access
    void CreateHashMap();

    /// Generic object insertion
    bool InsertObject(wxRichTextCtrl* richTextCtrl, const wxString& name);

    /// Get the number of object templates
    size_t GetCount() const { return m_objectTemplates.GetCount(); }

    /// Get a string value from the application
    virtual wxString GetPropertyString(const wxString& WXUNUSED(name)) { return wxEmptyString; }

    /// Get an integer value from the application
    virtual long GetPropertyLong(const wxString& WXUNUSED(name)) { return 0; }

    /// Get a bool value from the application
    virtual bool GetPropertyBool(const wxString& WXUNUSED(name)) { return false; }

    /// Does this property exist?
    virtual bool HasProperty(const wxString& WXUNUSED(name)) { return false; }

    /// Get the content of a text resource from the application, in the current project
    virtual wxString GetTextResource(const wxString& WXUNUSED(name)) { return wxEmptyString; }

    /// Get the object templates array
    const wxRichTextSpecialObjectTemplatePtrArray & GetObjectTemplates() const { return m_objectTemplates; }
    wxRichTextSpecialObjectTemplatePtrArray & GetObjectTemplates() { return m_objectTemplates; }

    /// Get the hash map for speeding up access
    wxRichTextSpecialObjectTemplatesHashMap& GetTemplateHashMap() { return m_templateHashMap; }
    const wxRichTextSpecialObjectTemplatesHashMap& GetTemplateHashMap() const { return m_templateHashMap; }

    static void SetRichTextSpecialObjectTemplates(wxRichTextSpecialObjectTemplates* templates) { sm_templates = templates; }
    static wxRichTextSpecialObjectTemplates* GetRichTextSpecialObjectTemplates() { return sm_templates; }
protected:

    wxRichTextSpecialObjectTemplatePtrArray     m_objectTemplates;
    wxRichTextSpecialObjectTemplatesHashMap     m_templateHashMap;
    static wxRichTextSpecialObjectTemplates*    sm_templates;
};

/*!
    @class wxRichTextObjectTemplatePropertySetter

    Sets a global property for a template, optionally resetting the property in the
    destructor.
 */

class wxRichTextObjectTemplatePropertySetter
{
public:
    wxRichTextObjectTemplatePropertySetter(const wxString& objType, const wxString& propName, const wxString& propValue, bool reset = false);
    wxRichTextObjectTemplatePropertySetter(const wxString& objType, const wxString& propName, bool propValue, bool reset = false);
    ~wxRichTextObjectTemplatePropertySetter();

    bool Create(const wxString& objType, const wxVariant& propValue, bool reset = false);

protected:
    wxString    m_propName;
    wxString    m_objType;
    bool        m_reset;
};

/*!
    @class wxRichTextSpecialObject

  Parser for a special object.
 */

class wxRichTextSpecialObject: public wxObject
{
    DECLARE_CLASS(wxRichTextSpecialObject)
public:
    enum { Status_Unknown = 0, Status_Initial = 1, Status_ProcessingContent = 2 };

    wxRichTextSpecialObject()
    {
        Init();
    }

    wxRichTextSpecialObject(const wxString& templateName, wxRichTextSpecialObjectTemplates* templates)
    {
        Init();

        m_name = templateName;

        FindAndApplyTemplate(templates, templateName);
    }

    wxRichTextSpecialObject(wxRichTextSpecialObjectTemplate* templ, wxRichTextObject* obj = NULL)
    {
        Init();

        m_template = templ;

        ApplyTemplate(templ);

        if (obj)
            Parse(obj);
    }

    wxRichTextSpecialObject(const wxString& url)
    {
        Init();

        m_url = url;

        Parse();
    }

    wxRichTextSpecialObject(wxRichTextObject* obj, const wxString& name = wxEmptyString)
    {
        Init();

        m_name = name;

        Parse(obj);
    }

    wxRichTextSpecialObject(wxRichTextSpecialObjectTemplates* templates, const wxString& url)
    {
        Init();

        m_url = url;

        Parse();

        FindAndApplyTemplate(templates);
    }

    wxRichTextSpecialObject(wxRichTextSpecialObjectTemplates* templates, wxRichTextObject* obj)
    {
        Init();

        Parse(obj);

        FindAndApplyTemplate(templates);
    }

    wxRichTextSpecialObject(const wxRichTextSpecialObject& obj) { Copy(obj); }
    void operator =(const wxRichTextSpecialObject& obj) { Copy(obj); }

    void Copy(const wxRichTextSpecialObject& obj);

    void Init();

    void ClearProperties() { m_properties.Clear(); }

    // Parse the object's URL and set name, etc.
    bool Parse(const wxString& url = wxEmptyString);

    // Parse the object properties, either in the URL or (later) in the wxRTC2 properties.
    bool Parse(wxRichTextObject* obj);

    // Create URL
    wxString CreateURL();

    /// Is this object a special object?
    static bool IsSpecialObject(wxRichTextObject* obj, const wxString& objectName = wxEmptyString);

    /// Is this object a special object that stores a buffer of content?
    static bool IsBufferObject(wxRichTextObject* obj);

    /// Is this URL a special object?
    static bool IsSpecialObject(const wxString& url);

    /// Do these attribute define a special object?
    static bool IsSpecialObject(const wxRichTextAttr& attr);

#if !wxCHECK_VERSION(2,9,0)
    static bool IsSpecialObject(const wxTextAttrEx& attr);
#endif

    /// Is this an xref object?
    static bool IsXRef(wxRichTextObject* obj);

    /// Get the actual URL (e.g. page reference, http etc.)
    /// whether it's a special object or not
    static wxString GetActualURL(const wxString& url);

    /// Get the actual URL, independent of property storage method.
    static wxString GetActualURL(wxRichTextObject* obj);

    /// Set the actual URL (e.g. page reference, http etc.)
    /// whether it's a special object or not. Returns the special or
    /// actual URL, depending on what was already there.
    static wxString SetActualURL(const wxString& attrURL, const wxString& actualURL);

    /// Sets the actual URL - wxRTC version indepenent.
    static bool SetActualURL(wxRichTextObject* obj, const wxString& url);

    /// Gets a bookmark associated with this object, if any.
    static wxString GetBookmark(wxRichTextObject* obj);

    // Find and apply display name, description, unset properties
    bool FindAndApplyTemplate(wxRichTextSpecialObjectTemplates* templates, const wxString& name = wxEmptyString);

    // Apply display name, description, unset properties
    bool ApplyTemplate(wxRichTextSpecialObjectTemplate* templ);

    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    void SetDisplayName(const wxString& name) { m_displayName = name; }
    const wxString& GetDisplayName() const { return m_displayName; }

    void SetDescription(const wxString& descr) { m_description = descr; }
    const wxString& GetDescription() const { return m_description; }

    void SetProperties(const wbProperties& props) { m_properties = props; }
    const wbProperties& GetProperties() const { return m_properties; }
    wbProperties& GetProperties() { return m_properties; }

    void SetProperty(const wxString& name, const wxString& value) { m_properties.SetProperty(name, value); }
    wxString GetProperty(const wxString& name) const { return m_properties.FindPropertyValueString(name); }

    void SetProperty(const wxString& name, long value);
    long GetPropertyLong(const wxString& name) const;

    wxRichTextSpecialObjectTemplate* GetTemplate() const { return m_template; }
    void SetTemplate(wxRichTextSpecialObjectTemplate* templ) { m_template = templ; }

    bool IsValid() const { return m_isValid; }
    void SetValid(bool b) { m_isValid = b; }
    bool IsNew() const { return m_isNew; }

    void SetNew(bool b) { m_isNew = b; }

    /// For the benefit of output handlers when parsing bracketed content following a special object
    int GetProcessingStatus() const { return m_processingStatus; }
    void SetProcessingStatus(int status) { m_processingStatus = status; }

    /// For the benefit of output handlers when parsing bracketed content following a special object.
    /// The value of this member was obtained from the template and is format-dependent.
    int GetParseBehaviour() const { return m_parseBehaviour; }
    void SetParseBehaviour(int p) { m_parseBehaviour = p; }

#ifdef wxHAVE_RICHTEXT2
    void TransferTo(wxRichTextProperties& properties) const;
    void TransferFrom(const wxRichTextProperties& properties);

    // Clear properties by pattern, e.g. Field-*
    void ClearByPattern(const wxString& clearPattern, bool setToEmpty = false);

    // Clear wxRichTextProperties by pattern, e.g. Field-*
    static void ClearByPattern(const wxString& clearPattern, wxRichTextProperties& properties, bool setToEmpty = false);

    // Simple copy without clearing
    void CopyTo(wxRichTextProperties& properties) const;

    // Simple copy without clearing
    void CopyFrom(const wxRichTextProperties& properties);

    /// Gets the rich text properties that can be applied to an object, perhaps with Undo.
    wxRichTextProperties GetRichTextProperties() const;
    bool GetRichTextProperties(wxRichTextProperties& properties) const;
#endif

    /// Apply the object properties to the object; if using new properties scheme,
    /// optionally preserve an existing actual URL when resetting the old properties.
    /// Note that for some objects, we don't want to preserve the URL, such as index entries.
    /// TODO: make sure that URL for index entries (etc.) isn't interfering with generic
    /// code designed to preserve the URL. I.e. the URL for the index isn't actually
    /// a user-defined URL and we should probably change the property name.
    bool Apply(wxRichTextObject* obj, bool preserveActualURL = true);

    /// Apply the object properties to the object, with an optional actual URL, ignoring any existing URL
    /// in the object.
    bool Apply(wxRichTextObject* obj, const wxString& actualUrl);
    
    /// Clear old-style URL object, if any.
    static bool ClearOldURL(wxRichTextObject* obj, bool preserveActualURL = true);

protected:
    bool            m_isValid;
    bool            m_isNew;
    wxString        m_url;
    wxString        m_name; // the template name
    wxString        m_displayName;
    wxString        m_description;
    wbProperties    m_properties;
    wxRichTextSpecialObjectTemplate*    m_template;
    int             m_processingStatus;
    int             m_parseBehaviour;
};

WX_DECLARE_OBJARRAY(wxRichTextSpecialObject, wxRichTextSpecialObjectArray);

/*!
    @class wxRichTextURLParser

    Parser for URLs and bookmarks.
    'Container URL' is the potential combination of URL and bookmark.
 */

class wxRichTextURLParser
{
public:
    wxRichTextURLParser()
    {
        Init();
    }

    wxRichTextURLParser(const wxString& fullUrl)
    {
        Init();
        Parse(fullUrl);
    }

    // Deprecated for the more general ctor
#if 0
    wxRichTextURLParser(const wxTextAttrEx& attr)
    {
        Init();
        Parse(wxRichTextSpecialObject::GetActualURL(attr.GetURL()));
    }
#endif

    wxRichTextURLParser(wxRichTextObject* obj)
    {
        Init();
        Parse(wxRichTextSpecialObject::GetActualURL(obj));
    }

    wxRichTextURLParser(const wxRichTextURLParser& obj) { Copy(obj); }
    void operator =(const wxRichTextURLParser& obj) { Copy(obj); }

    void Copy(const wxRichTextURLParser& obj);

    void Init() {}

    void Clear();

    // Parse
    bool Parse(const wxString& containerUrl = wxEmptyString);

    // Create container URL
    wxString CreateContainerURL() const;

    // Sets the combined URL/bookmark into attribute object, whether or not special object.
    // bool Set(wxTextAttrEx& attr);

    // Sets the combined URL/bookmark into object, whether or not special object.
    bool Set(wxRichTextObject* obj);

    // Set actual URL
    void SetURL(const wxString& url) { m_url = url; }
    const wxString& GetURL() const { return m_url; }

    // Set bookmark
    void SetBookmark(const wxString& bookmark);
    const wxString& GetBookmark() const { return m_bookmark; }

    void SetEpubType(const wxString& epubType) { m_epubType = epubType; }
    const wxString& GetEpubType() const { return m_epubType; }

    void SetRole(const wxString& role) { m_role = role; }
    const wxString& GetRole() const { return m_role; }

    void SetLabel(const wxString& label) { m_label = label; }
    const wxString& GetLabel() const { return m_label; }

    void SetLinkStyle(const wxString& linkStyle) { m_linkStyle = linkStyle; }
    const wxString& GetLinkStyle() const { return m_linkStyle; }

    void SetCharacterStyle(const wxString& charStyle) { m_charStyle = charStyle; }
    const wxString& GetCharacterStyle() const { return m_charStyle; }

    bool IsValid() const { return !m_bookmark.IsEmpty() || !m_url.IsEmpty(); }

    bool HasBookmark() const { return !m_bookmark.IsEmpty(); }
    bool HasURL() const { return !m_url.IsEmpty(); }
    bool HasEpubType() const { return !m_epubType.IsEmpty(); }
    bool HasRole() const { return !m_role.IsEmpty(); }
    bool HasLabel() const { return !m_label.IsEmpty(); }
    bool HasLinkStyle() const { return !m_linkStyle.IsEmpty(); }
    bool HasCharacterStyle() const { return !m_charStyle.IsEmpty(); }

    static bool HasBookmark(const wxString& containerUrl) { return ((int) containerUrl.Index(wxT("bookmark:")) != wxNOT_FOUND); }
    // static bool HasBookmark(const wxTextAttrEx& attr) { return attr.HasURL() && ((int) wxRichTextSpecialObject::GetActualURL(attr.GetURL()).Index(wxT("bookmark:")) != wxNOT_FOUND); }
    static bool HasBookmark(wxRichTextObject* obj);

    // Get just the bookmark name, stripping the "bookmark:" part if necessary
    static wxString GetBookmarkName(const wxString& bookmarkSpec);

protected:

    wxString        m_containerUrl;
    wxString        m_url;
    wxString        m_bookmark;
    wxString        m_epubType;
    wxString        m_role;
    wxString        m_label;
    wxString        m_linkStyle;
    wxString        m_charStyle;
};

#if wxUSE_RICHTEXT_FIELDS

// If 1, use text fields. If 0, use bitmaps.
#define wxUSE_TEXT_FIELDS 1

/**
    @class wxRichTextFieldTypeSpecialObject

    A field type that can handle special objects. This is a link between the wxRTC field concept
    and the Anthemion Software special object, which is 2.8 and 2.9 compatible and handles
    extra functionality such as code generation.

    In fact, not all special objects will have a field equivalent - for example extra properties
    associated with a user-inserted image.
 */

class wxRichTextFieldTypeSpecialObject: public wxRichTextFieldTypeStandard
{
public:
    DECLARE_CLASS(wxRichTextFieldTypeSpecialObject)

    enum { DisplayMode_Icon = 0, DisplayMode_NameAndValue = 1, DisplayMode_Name = 2, DisplayMode_Value = 3, DisplayMode_Auto = 4 };

    wxRichTextFieldTypeSpecialObject(const wxString& name, const wxString& label, int displayStyle = wxRICHTEXT_FIELD_STYLE_RECTANGLE);
    wxRichTextFieldTypeSpecialObject(const wxString& name, const wxBitmap& bitmap, int displayStyle = wxRICHTEXT_FIELD_STYLE_NO_BORDER);

    void Init();

    /**
        Finds the special object template corresponding to this field type.
    */
    wxRichTextSpecialObjectTemplate* GetTemplate() const;

    /**
        Returns @true if we can edit the object's properties via a GUI.
    */
    virtual bool CanEditProperties(wxRichTextField* obj) const;

    /**
        Edits the object's properties via a GUI.
    */
    virtual bool EditProperties(wxRichTextField* obj, wxWindow* parent, wxRichTextBuffer* buffer);

    /**
        Returns the label to be used for the properties context menu item.
    */
    virtual wxString GetPropertiesMenuLabel(wxRichTextField* obj) const;

    /**
        Draw the item, within the given range. Some objects may ignore the range (for
        example paragraphs) while others must obey it (lines, to implement wrapping)
    */
    virtual bool Draw(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style);

    /**
        Draw the item like normal text.
    */
    virtual bool DrawAsText(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style);
    static bool DrawString(wxRichTextObject* obj, wxDC& dc, const wxRichTextAttr& attr, const wxRect& rect, wxString& str, wxCoord& x, wxCoord& y, bool selected);

    /**
        Lay the item out at the specified position with the given size constraint.
        Layout must set the cached size. @rect is the available space for the object,
        and @a parentRect is the container that is used to determine a relative size
        or position (for example if a text box must be 50% of the parent text box).
    */
    virtual bool Layout(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRect& rect, const wxRect& parentRect, int style);

    /**
        Lay the item out as normal text.
    */
    virtual bool LayoutAsText(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRect& rect, const wxRect& parentRect, int style);

    /**
        Returns the object size for the given range. Returns @false if the range
        is invalid for this object.
    */
    virtual bool GetRangeSize(wxRichTextField* obj, const wxRichTextRange& range, wxSize& size, int& descent, wxDC& dc, wxRichTextDrawingContext& context, int flags, const wxPoint& position = wxPoint(0,0), const wxSize& parentSize = wxDefaultSize, wxArrayInt* partialExtents = NULL) const;

    /**
        Get the range size as for normal text.
    */
    virtual bool GetRangeSizeAsText(wxRichTextField* obj, const wxRichTextRange& range, wxSize& size, int& descent, wxDC& dc, wxRichTextDrawingContext& context, int flags, const wxPoint& position = wxPoint(0,0), const wxSize& parentSize = wxDefaultSize, wxArrayInt* partialExtents = NULL) const;

    /**
        Get the size of the field, given the label, font size, and so on.
    */
    wxSize GetSize(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style) const;

    /// Get the actual label to be displayed.
    wxString GetActualLabel(wxRichTextField* obj, wxRichTextBuffer* buffer) const;

    /// Sets the field attributes from an attribute object
    void SetFieldAttributes(const wxRichTextAttr& attr);

    // May be replaced by attributes sourced elsewhere.
    const wxRichTextAttr& GetFieldAttributes()  const { return m_fieldAttributes; }
    wxRichTextAttr& GetFieldAttributes()  { return m_fieldAttributes; }

    /// Get actual field attributes, which may not be per-template, but instead influenced by
    /// properties of the field, the current project, and so on.
    virtual wxRichTextAttr GetActualFieldAttributes(wxRichTextField* obj, wxRichTextBuffer* buffer) const;

    /// Adds highlight definitions for all special objects/field types, and reset
    /// the field types to their default colours.
    static void AddHighlightDefinitions(wxRichTextSymbolHighlightManager& highlights,
        wxRichTextSpecialObjectTemplates& objTemplates);

    /// Updates the attributes for the field types from the edited highlight manager.
    static void UpdateFromHighlightDefinitions(wxRichTextSymbolHighlightManager& highlights,
        wxRichTextSpecialObjectTemplates& objTemplates);

    /// Returns the current display mode.
    static int GetDisplayMode() { return sm_displayMode; }

    /// Sets the current display mode.
    static void SetDisplayMode(int mode) { sm_displayMode = mode; }

    const wxString& GetCustomObjectLabel() const { return m_customObjectLabel; }
    void SetCustomObjectLabel(const wxString& label) { m_customObjectLabel = label; }

    // This provides a way for the field implementation to call back into the application
    // and retrieve appropriate attributes for drawing the field. This is because
    // the field type can handle many kinds of field (e.g. tags) so we can't just store the attributes
    // with the field type. It's also project-dependent, for custom tags.
    // So the application can provide a wxRichTextFieldAttributeProvider object.
    static wxRichTextFieldAttributeProvider* GetFieldAttributeProvider() { return sm_fieldAttributeProvider; }
    static void SetFieldAttributeProvider(wxRichTextFieldAttributeProvider* provider);

public:
    wxString m_customObjectLabel;
    
    // May be replaced by attributes sourced elsewhere.
    wxRichTextAttr  m_fieldAttributes;

    static int                                  sm_displayMode;
    static wxRichTextFieldAttributeProvider*    sm_fieldAttributeProvider;
};

/**
    @class wxRichTextFieldAttributeProvider

    This class provides a way for the field implementation to call back into the application
    and retrieve appropriate attributes for drawing the field. This is because
    the field type can handle many kinds of field (e.g. tags) so we can't just store the attributes
    with the field type. It's also project-dependent, for custom tags.
 */

class wxRichTextFieldAttributeProvider: public wxObject
{
public:
    wxRichTextFieldAttributeProvider() {}

    virtual wxRichTextAttr GetAttributes(const wxRichTextFieldTypeSpecialObject* fieldType, const wxRichTextField* fieldObject, const wxRichTextBuffer* buffer) const = 0;
    virtual wxString GetLabel(const wxRichTextFieldTypeSpecialObject* fieldType, const wxRichTextField* fieldObject, const wxRichTextBuffer* buffer) const = 0;
};

#endif
    // wxUSE_RICHTEXT_FIELDS

// Current format for HTML content - can be used to determine which hex conversion to use (2 digit or 4 digit)
#define wxRICHTEXT_FOOTNOTE_VERSION 1

/*
    @class wxRichTextBufferObjectInfo

    Base class for objects storing a whole buffer, such as footnote or details.
  
*/

class wxRichTextBufferObjectInfo: public wxObject
{
DECLARE_CLASS(wxRichTextBufferObjectInfo)

public: 
    wxRichTextBufferObjectInfo() { Init(); }

    wxRichTextBufferObjectInfo(const wxRichTextBufferObjectInfo& info) { Copy(info); }
    wxRichTextBufferObjectInfo(const wxRichTextSpecialObject& obj) { CopyFrom(obj); }
    wxRichTextBufferObjectInfo(wxRichTextObject* obj, wxRichTextBuffer* buffer);

    void operator =(const wxRichTextBufferObjectInfo& info) { Copy(info); }
    bool operator ==(const wxRichTextBufferObjectInfo& info) const;

    void Copy(const wxRichTextBufferObjectInfo& info);

    void CopyTo(wxRichTextSpecialObject& obj) const;
    void CopyFrom(const wxRichTextSpecialObject& obj);

    void Init();

    const wxRichTextParagraphLayoutBox& GetParagraphs() const { return m_paragraphs; }
    wxRichTextParagraphLayoutBox& GetParagraphs() { return m_paragraphs; }
    void SetParagraphs(const wxRichTextParagraphLayoutBox& paras) { m_paragraphs = paras; }

    int GetVersion() const { return m_version; }
    void SetVersion(int ver) { m_version = ver; }

    /// Copy to buffer
    bool CopyToBuffer(wxRichTextBuffer& buffer);

    /// Copy from buffer
    bool CopyFromBuffer(wxRichTextBuffer& buffer);

protected:
    /// Convert to hex
    wxString ParagraphsToHexString() const;

    /// Convert from hex
    /// 0: old, buggy implementation but must take into account for old footnotes.
    /// 1: uses correct 4-hex digits per wxChar implementation.
    bool HexStringToParagraphs(const wxString& str);

public:
    wxRichTextParagraphLayoutBox m_paragraphs;
    int                 m_version; // I/O version, e.g. for correcting bugs
};

#endif
    // _WX_RICHTEXTSPECIAL_H_
