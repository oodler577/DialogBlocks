/////////////////////////////////////////////////////////////////////////////
// Name:        wx/richtext/richtexthtml_properties.h
// Purpose:     Advanced HTML property handling for wxRichTextCtrl.
//              Allows specification of e.g. Epub 3 markup that is out of
//              the scope of wxRTC attributes.
// Author:      Julian Smart
// Modified by:
// Created:     2013-12-27
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTHTML_PROPERTIES_H_
#define _WX_RICHTEXTHTML_PROPERTIES_H_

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

class wxRichTextHTMLPropertyCodeGenerator;
class wxOutputStream;
class wxDataOutputStream;
class wxInputStream;
class wxDataInputStream;
class wxRichTextHTMLElementTemplate;

// An implementation of XHTML elements, e.g. for tables, sidebars,
// document semantic markup, speech markup, etc.
#if wxUSE_RICHTEXT_FIELDS
#define wxUSE_RICHTEXT_ELEMENTS 1
#else
#define wxUSE_RICHTEXT_ELEMENTS 0
#endif

#ifdef __WXDEBUG__
#define wxUSE_RICHTEXT_INPUT_TAGS 1
#else
#define wxUSE_RICHTEXT_INPUT_TAGS 1
#endif

#define wxRICHTEXT_ALL_PROPERTY_GROUPS wxT("importantattributes,languageattribute,speechattributes,advancedattributes,windowevents,keyboardevents,mouseevents,formevents,speechproperties,importantproperties")

/*
  @class wxRichTextHTMLPropertyDescription
 
  This class describes an HTML(-like) attribute or CSS(-like) property; or an application-specific
  property. It is intended to incorporate all information required to generate XML attributes
  and CSS properties, mapping from Jutoh-specific names if necessary.
 
  The class is not used to stored values directly, except defaults used to eliminate unset
  properties from storage or code generation. Rather, it describes property behaviour.
  Actual properties will most likely be stored in wbProperty classes during editing, and
  wxRichTextProperties when stored with wxRTC objects. 
 */

class wxRichTextHTMLPropertyDescription: public wxObject
{
public:
    enum wxRichTextHTMLPropertyKind
        { Kind_Unknown = 0x0, Kind_XMLAttribute = 0x01, Kind_CSSProperty = 0x02, Kind_CSSCustomProperties = 0x04, Kind_Other = 0x08 };

    wxRichTextHTMLPropertyDescription(const wbProperty& prop, wxRichTextHTMLPropertyKind kind, const wxString& htmlName = wxEmptyString) { Init(); m_propertyDetails = prop; m_kind = kind; m_htmlName = htmlName; }
    wxRichTextHTMLPropertyDescription() { Init(); }
    wxRichTextHTMLPropertyDescription(const wxRichTextHTMLPropertyDescription& descr) { Init(); Copy(descr); }
    ~wxRichTextHTMLPropertyDescription() { Cleanup(); }

    void Copy(const wxRichTextHTMLPropertyDescription& descr);
    void operator=(const wxRichTextHTMLPropertyDescription& descr) { Copy(descr); }
    bool operator==(const wxRichTextHTMLPropertyDescription& descr) const;
    
    void Init();
    void Cleanup();

    /// Generates name and value, using the generator object if there is one, otherwise using the mapping,
    /// or just outputting the value.
    bool Generate(wxRichTextHTMLAdvHandler* htmlHandler, const wxRichTextProperties& properties, const wxVariant& propertyValue, wxString& name, wxString& value);    
    
    bool IsCSSProperty() const { return m_kind == Kind_CSSProperty; }
    bool IsXMLAttribute() const { return m_kind == Kind_XMLAttribute; }
    bool IsOther() const { return m_kind == Kind_Other; }

    void SetPropertyDetails(const wbProperty& prop) { m_propertyDetails = prop; }
    const wbProperty& GetPropertyDetails() const { return m_propertyDetails; }
    wbProperty& GetPropertyDetails() { return m_propertyDetails; }

    /// What kind of property it is
    wxRichTextHTMLPropertyKind GetKind() const { return m_kind; }
    void SetKind(wxRichTextHTMLPropertyKind kind) { m_kind = kind; }

    /// The CSS property or HTML attribute name to be output
    const wxString& GetHTMLName() const { return m_htmlName; }
    void SetHTMLName(const wxString& name) { m_htmlName = name; }

    /// Mapping between program values and CSS/XML values. If none, just output chosen value
    void SetValueMappingFrom(const wxArrayString& arr) { m_valueMappingFrom = arr; }
    const wxArrayString& GetValueMappingFrom() const { return m_valueMappingFrom; }

    void SetValueMappingTo(const wxArrayString& arr) { m_valueMappingTo = arr; }
    const wxArrayString& GetValueMappingTo() const { return m_valueMappingTo; }
    
    /// Adds a mapping
    void AddValueMapping(const wxString& from, const wxString& to) { m_valueMappingFrom.Add(from); m_valueMappingTo.Add(to); }
    
    /// Finds actual output value using value mapping, if any
    wxString GetValueFromMapping(const wxString& from) const;
    
    /// Gets the pointer to the code generator for this property, if any
    wxRichTextHTMLPropertyCodeGenerator* GetCodeGenerator() const { return m_codeGenerator; }
    
    /// Sets the pointer to the code generator for this property, if any, deleting the old one
    void SetCodeGenerator(wxRichTextHTMLPropertyCodeGenerator* gen);
    
#if 1
    // The minimum HTML version supporting the tag.
    // Expressed as 5 for HTML5, 4 for HTML 4
    int GetMinHTMLVersion() const { return m_minHTMLVersion; }
    void SetMinHTMLVersion(int minVer) { m_minHTMLVersion = minVer; }
#else
    // The minimum Epub version supporting the attribute or property.
    // Expressed as 200 for Epub 2, 300 for Epub 3.
    int GetMinEpubVersion() const { return m_minEpubVersion; }
    void SetMinEpubVersion(int minVer) { m_minEpubVersion = minVer; }
#endif

// Set/get basic properties

    const wxString& GetName() const { return m_propertyDetails.GetName(); }
    const wxString& GetParentName() const { return m_propertyDetails.GetParentName(); }
    wxString GetValue() const { return m_propertyDetails.GetValue(); }
    wxVariant& GetVariant() { return m_propertyDetails.GetVariant(); }
    const wxVariant& GetVariant() const { return m_propertyDetails.GetVariant(); }
    const wxString& GetEditorType() const { return m_propertyDetails.GetEditorType(); }
    const wxString& GetGroupName() const { return m_propertyDetails.GetGroupName(); }
    const wxString& GetExclusivityGroupName() const { return m_propertyDetails.GetExclusivityGroupName(); }
    const wxArrayString& GetChoices() const { return m_propertyDetails.GetChoices(); }
    const wxString& GetDescription() const { return m_propertyDetails.GetDescription(); }
    
    void SetName(const wxString& name) { m_propertyDetails.SetName(name); }
    void SetParentName(const wxString& name) { m_propertyDetails.SetParentName(name); }
    void SetValue(const wxString& value) { m_propertyDetails.SetValue(value); }
    void SetValue(const wxVariant& value) { m_propertyDetails.SetValue(value); }
    void SetEditorType(const wxString& type) { m_propertyDetails.SetEditorType(type); }
    void SetGroupName(const wxString& groupName) { m_propertyDetails.SetGroupName(groupName); }
    void SetExclusivityGroupName(const wxString& name) { m_propertyDetails.SetExclusivityGroupName(name); }
    void SetChoices(const wxArrayString& choices) { m_propertyDetails.SetChoices(choices); }
    void SetDescription(const wxString& descr) { m_propertyDetails.SetDescription(descr); }
    void Show(bool show) { m_propertyDetails.Show(show); }
    bool IsShown() const { return m_propertyDetails.IsShown(); }

    // Map false to empty string for attributes such as ARIA hidden.
    bool GetFalseIsEmpty() const { return m_falseIsEmpty; }
    void SetFalseIsEmpty(bool b) { m_falseIsEmpty = b; }

    // Implied properties - change other property
    const wxArrayString& GetImplied() const { return m_propertyDetails.GetImplied(); }
    wxArrayString& GetImplied() { return m_propertyDetails.GetImplied(); }
    void SetImplied(const wxArrayString& implied) { m_propertyDetails.SetImplied(implied); }

    // Get/set the visible translation, if any
    const wxString& GetTranslatedName() const { return m_propertyDetails.GetTranslatedName(); }
    void SetTranslatedName(const wxString& name) { m_propertyDetails.SetTranslatedName(name); }

    // Get display name - translation if available, or actual
    wxString GetDisplayName() const { return m_propertyDetails.GetDisplayName(); }
    
public:
    // Contains useful information such as default value, constraints, description, category ('parent') name and so on
    wbProperty                              m_propertyDetails;
    
    // What kind of property it is
    wxRichTextHTMLPropertyKind              m_kind;
    
    // The CSS property or HTML attribute name to be output
    wxString                                m_htmlName;

#if 1
    // The minimum HTML version supporting the tag.
    // Expressed as 5 for HTML5, 4 for HTML 4
    int                                     m_minHTMLVersion;
#else
    // The minimum Epub version supporting the attribute or property.
    // Expressed as 200 for Epub 2, 300 for Epub 3.
    int                                     m_minEpubVersion;
#endif

    // Mapping between program values and CSS/XML values. If none, just output chosen value
    wxArrayString                           m_valueMappingFrom, m_valueMappingTo;
    
    // An optional HTML export helper that can do more complex code generation
    wxRichTextHTMLPropertyCodeGenerator*    m_codeGenerator;

    // Map false to empty string for attributes such as ARIA hidden.
    bool                                    m_falseIsEmpty;
};

WX_DECLARE_OBJARRAY(wxRichTextHTMLPropertyDescription, wxRichTextHTMLPropertyDescriptionArray);

/*
    @class wxRichTextHTMLPropertyData
    The property data class for editing using wxPropertyEditorCtrl.
 */

class wxRichTextHTMLPropertyData: public wxPropertyEditorData
{
public:
    DECLARE_CLASS(wxRichTextHTMLPropertyData)

    wxRichTextHTMLPropertyData();
    wxRichTextHTMLPropertyData(const wxRichTextHTMLPropertyData& data) { Copy(data); }
    ~wxRichTextHTMLPropertyData();

/// Overrideables

    void operator= (const wxRichTextHTMLPropertyData& data) { Copy(data); }

    void Copy(const wxRichTextHTMLPropertyData& data);

    /// Apply the property.
    virtual bool ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh);

    /// Can we edit this property?
    virtual bool CanEditProperty(wbProperty* prop);

    /// The default property
    virtual wxString GetDefaultProperty();

    /// Notification that the properties have been modified
    virtual void Modify();

    /// Can we edit this property with a detailed editor?
    virtual bool CanEditPropertyDetails(wbProperty* prop);

    /// Edit property details
    virtual bool EditPropertyDetails(wxWindow* parentWindow, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue);

    /// Get the background colour for the named property.
    // virtual wxColour GetPropertyColour(const wxString& name);

/// New operations

    // Optional but useful for getting extra information such as text to be previewed
    // in speech property dialogs.
    wxRichTextObject* GetRichTextObject() const { return m_richTextObject; }
    void SetRichTextObject(wxRichTextObject* obj) { m_richTextObject = obj; }

protected:

    // Optional but useful for getting extra information such as text to be previewed
    // in speech property dialogs.
    wxRichTextObject*   m_richTextObject;
};


/*
  @class wxRichTextHTMLPropertyDescriptionRegistry
 
  A record of all available properties.

 */

class wxRichTextHTMLPropertyDescriptionRegistry: public wxObject
{
public:    
    wxRichTextHTMLPropertyDescriptionRegistry() { Init(); }
    wxRichTextHTMLPropertyDescriptionRegistry(const wxRichTextHTMLPropertyDescriptionRegistry& reg) { Copy(reg); }
    ~wxRichTextHTMLPropertyDescriptionRegistry();

    /// Initialize
    void Init();

    /// Populates standard properties
    void PopulateStandardProperties();

    /// Copy
    void Copy(const wxRichTextHTMLPropertyDescriptionRegistry& reg);
    
    /// Add a description
    void AddDescription(const wxRichTextHTMLPropertyDescription& descr);

    /// Find the index for a name
    int Find(const wxString& name) const;

    /// Find description by name
    wxRichTextHTMLPropertyDescription* FindDescriptionByName(const wxString& name) const;

    /// Returns the number of descriptions
    size_t GetCount() const { return m_descriptions.GetCount(); }
    
    /// Returns the description array
    const wxRichTextHTMLPropertyDescriptionArray& GetDescriptions() const { return m_descriptions; }
    wxRichTextHTMLPropertyDescriptionArray& GetDescriptions() { return m_descriptions; }

    /// Returns a description
    const wxRichTextHTMLPropertyDescription& GetDescription(size_t i) const { return m_descriptions[i]; }
    wxRichTextHTMLPropertyDescription& GetDescription(size_t i) { return m_descriptions[i]; }

    /// Get the global property description registry
    static wxRichTextHTMLPropertyDescriptionRegistry* Get() { return sm_registry; }
    static void Set(wxRichTextHTMLPropertyDescriptionRegistry* reg) { sm_registry = reg; }

    /// Populates a wbProperties object with all the relevant properties, ready to be edited
    /// by the user.
    /// editorProperties is the properties object that can be directly applied to a property editor,
    ///     consisting of the merged property definitions and any actual values we may have for these.
    /// sourceProperties is the array of properties that we already have; which may be empty.
    /// validKinds is a bit list of kinds.
    virtual bool PopulateProperties(wbProperties& editorProperties, const wxRichTextProperties& sourceProperties, int validKinds,
        const wxArrayString& propertyGroups);

    /// Applies the values from editorProperties to destProperties, removing any that have an empty
    /// value.
    virtual bool ApplyProperties(const wbProperties& editorProperties, wxRichTextProperties& destProperties);

    /// Override to add choices to properties for a particular tag, e.g. resources for input image.
    virtual bool ProvideEditorDetails(wbProperties& editorProperties, const wxRichTextProperties& sourceProperties);

    /// Override to provide on-the-fly choices after edits have been made.
    virtual bool ProvidePropertyChoices(wbProperties& editorProperties, const wxRichTextProperties& sourceProperties, const wxString& name, wxArrayString& choices);

    /// Override to provide a bitmap for the given resource, at the given size
    virtual wxBitmap ProvideBitmapForResource(const wxString& resourceName, const wxSize& sz);

    /// Override to provide an array of 'required' attributes that must be written even if empty
    virtual wxArrayString GetRequiredAttributes(const wxRichTextProperties& properties);

    /// Can we edit this property with a detailed editor?
    virtual bool CanEditPropertyDetails(wxRichTextHTMLPropertyData& properties, wbProperty* prop);

    /// Edit property details
    virtual bool EditPropertyDetails(wxRichTextHTMLPropertyData& properties, wxWindow* parentWindow, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue);

    /// Does this property group name match the group names? Can use wildcards in the group properties array.
    static bool MatchesGroup(const wxArrayString& groupNames, const wxString& groupName);

    /// Section epub types
    static wxArrayString GetSectionEpubTypes();

    /// Reference epub types
    static wxArrayString GetReferenceEpubTypes();

    /// Note epub types
    static wxArrayString GetNoteEpubTypes();

    /// Other epub types
    static wxArrayString GetOtherEpubTypes();

    /// All epub types
    static wxArrayString GetAllEpubTypes();

    /// Window event names and their descriptions
    static void GetWindowEvents(wxArrayString& names, wxArrayString& descr);

    /// Form event names and their descriptions
    static void GetFormEvents(wxArrayString& names, wxArrayString& descr);

    /// Keyboard event names and their descriptions
    static void GetKeyboardEvents(wxArrayString& names, wxArrayString& descr);

    /// Mouse event names and their descriptions
    static void GetMouseEvents(wxArrayString& names, wxArrayString& descr);

    /// Media event names and their descriptions
    static void GetMediaEvents(wxArrayString& names, wxArrayString& descr);

public:    
    wxRichTextHTMLPropertyDescriptionArray              m_descriptions;
    static wxRichTextHTMLPropertyDescriptionRegistry*   sm_registry;
};

/*
  @class wxRichTextHTMLPropertyCodeGenerator
 
  Derive from this class to provide any more specific code generation for a given property.

 */

class wxRichTextHTMLPropertyCodeGenerator: public wxObject
{
public:    
    wxRichTextHTMLPropertyCodeGenerator() {}
    
    /// Override this to allow cloning when copying the containing property description.
    virtual wxRichTextHTMLPropertyCodeGenerator* Clone() = 0;
    
    /// This works for both HTML attributes and CSS properties; the calling code will use the appropriate
    /// syntax (attrName="attrValue" or attrName:attrProperty;)
    virtual bool Generate(const wxRichTextHTMLPropertyDescription& propertyDescr, wxRichTextHTMLAdvHandler* htmlhandler,
        const wxRichTextProperties& properties, const wxVariant& propertyValue, wxString& name, wxString& value) = 0;
};

/*
  @class wxRichTextHTMLTagCustomisation

  This class can be used to customise object editing if set in a wxRichTextHTMLTagDescription object.
 */

class wxRichTextHTMLTagCustomisation: public wxObject
{
public:
    wxRichTextHTMLTagCustomisation() {}

    virtual wxRichTextHTMLTagCustomisation* Clone() const = 0;

    /// Is there is a specific property editor for this tag?
    virtual bool HasSpecialEditor() const = 0;

    /// Show the special editor for this tag.
    virtual bool ShowSpecialEditor(wxRichTextHTMLElementTemplate* templ, wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj) = 0;
};

/*
  @class wxRichTextHTMLTagDescription
 
  This class describes an HTML(-like) tag that can be inserted as an object into the editor.
 */

class wxRichTextHTMLTagDescription: public wxObject
{
public:
#if 0
    // No, we'll use the display modes in wxRichTextFieldTypeSpecialObject, not a new set of values.
    enum TagDisplayMode {
        TagDisplay_TagOnly =        0, // Only the tag
        TagDisplay_SetProperties =  1  // Properties that have been set
    };
#endif

    enum TagParseProperties {
        TagParse_None =        0x0000,
        TagParse_OutsidePara = 0x0001, // The tag must be outside a paragraph tag (p)
        TagParse_ForbidPara =  0x0002  // The tag forbids a paragraph tag (p) in this 'paragraph'
    };

    wxRichTextHTMLTagDescription(const wxString& htmlName, const wxString& displayName, const wxString& descr)
    { Init(); m_htmlName = htmlName; m_displayName = displayName; m_description = descr; }
    wxRichTextHTMLTagDescription() { Init(); }
    wxRichTextHTMLTagDescription(const wxRichTextHTMLTagDescription& descr) { Copy(descr); }
    ~wxRichTextHTMLTagDescription();

    void Copy(const wxRichTextHTMLTagDescription& descr);
    void operator=(const wxRichTextHTMLTagDescription& descr) { Copy(descr); }
    bool operator==(const wxRichTextHTMLTagDescription& descr) const;
    
    void Init();

    /// The HTML tag name to be output
    const wxString& GetHTMLName() const { return m_htmlName; }
    void SetHTMLName(const wxString& name) { m_htmlName = name; }

    // A fallback tag for earlier Epub versions than specified
    const wxString& GetFallbackTag() const { return m_fallbackTag; }
    void SetFallbackTag(const wxString& tag) { m_fallbackTag = tag; }
    
    /// The display name
    const wxString& GetDisplayName() const { return m_displayName; }
    void SetDisplayName(const wxString& name) { m_displayName = name; }

    /// The description
    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    /// Returns @true if this tag shouldn't be exposed to the user.
    bool IsInternalOnly() const { return m_internalOnly; }
    void SetInternalOnly(bool b) { m_internalOnly = b; }

    /// Returns @true if allowed within a span
    bool IsAllowedInSpan() const { return m_allowedInSpan; }
    void SetAllowedInSpan(bool b) { m_allowedInSpan = b; }

    /// Returns @true if can have paragraph attributes
    bool HasParagraphAttributes() const { return m_hasParagraphAttributes; }
    void SetHasParagraphAttributes(bool b) { m_hasParagraphAttributes = b; }

    /// Returns @true if this object should inherit parent alignment, and therefore
    /// should not emit "text-align: initial"
    bool GetInheritParentAlignment() const { return m_inheritParentAlignment; }
    void SetInheritParentAlignment(bool b) { m_inheritParentAlignment = b; }

    /// Returns @true if needs whitespace after the end tag, e.g. summary within caption
    bool GetNeedsWhiteSpaceAfter() const { return m_whitespaceAfter; }
    void SetNeedsWhitespaceAfter(bool b) { m_whitespaceAfter = b; }

    /// Allowed properties. If empty, assume all available properties are applicable.
    const wxArrayString& GetApplicableProperties() const { return m_applicableProperties; }
    void SetApplicableProperties(const wxArrayString& props) { m_applicableProperties = props; }

    /// Inapplicable properties. If set, the properties are removed from the applicable
    /// properties before presenting an editor.
    const wxArrayString& GetInapplicableProperties() const { return m_inapplicableProperties; }
    void SetInapplicableProperties(const wxArrayString& props) { m_inapplicableProperties = props; }

    // The property groups that apply to this tag, e.g. importantattributes, speechproperties
    const wxArrayString& GetPropertyGroups() const { return m_propertyGroups; }
    void SetPropertyGroups(const wxArrayString& groups) { m_propertyGroups = groups; }

    /// The tag visual properties (e.g. text colour, border colour) that can be
    /// edited globally.
    const wxRichTextAttr& GetTagAttributes() const { return m_tagAttributes; }
    wxRichTextAttr& GetTagAttributes() { return m_tagAttributes; }
    void SetTagAttributes(const wxRichTextAttr& attr) { m_tagAttributes = attr; }

    /// The tag display mode
    int GetDisplayMode() const { return m_displayMode; }
    void SetDisplayMode(int mode) { m_displayMode = mode; }

    // The minimum HTML version supporting the tag.
    // Expressed as 5 for HTML5, 4 for HTML 4
    int GetMinHTMLVersion() const { return m_minHTMLVersion; }
    void SetMinHTMLVersion(int minVer) { m_minHTMLVersion = minVer; }

    // The minimum HTML version if relaxing strict HTML constraints, e.g.
    // for wbr tag that works in ADE for Epub 2.
    int GetMinRelaxedHTMLVersion() const { return m_minRelaxedHTMLVersion; }
    void SetMinRelaxedHTMLVersion(int ver) { m_minRelaxedHTMLVersion = ver; }

    /// Whether the tag should be written at all if there are no applicable attributes,
    /// properties, style, or class.
    /// Actually we can't implement this at present because we don't have the
    /// appropriate properties in the end tag. So just write empty tag if necessary.
    /// Could have an application to help, e.g. don't write explicit spans, divs etc.
    bool GetIgnoreIfTagEmpty() const { return m_ignoreIfTagEmpty; }
    void SetIgnoreIfTagEmpty(bool b) { m_ignoreIfTagEmpty = b; }

    /// Whether the tag needs a corresponding end  tag
    bool GetNeedsEndTag() const { return m_needsEndTag; }
    void SetNeedsEndTag(bool b) { m_needsEndTag = b; }

    /// Whether the tag should self-close, such as wbr, rather than
    /// generating a separate end tag.
    bool GetSelfClosing() const { return m_selfClosing; }
    void SetSelfClosing(bool b) { m_selfClosing = b; }

    // Extra property pages required in the editor for this tag
    int GetExtraPropertyPages() const { return m_extraPropertyPages; }
    void SetExtraPropertyPages(int pages) { m_extraPropertyPages = pages; }

    /// Parse properties, to help HTML code generation and document checker
    /// know where the tags should be positioned
    int GetParseProperties() const { return m_parseProperties; }
    void SetParseProperties(int props) { m_parseProperties = props; }

    /// The name of the template that handles this tag, e.g "element" or "note"
    const wxString& GetTemplate() const { return m_template; }
    void SetTemplate(const wxString& name) { m_template = name; }

    /// Formats a label according to the display mode and available properties
    static wxString GetDisplayLabel(const wxString& tagName, int displayMode, const wxRichTextProperties& properties);

    wxRichTextHTMLTagCustomisation* GetCustomisation() const { return m_customisation; }
    void SetCustomisation(wxRichTextHTMLTagCustomisation* c) { m_customisation = c; }

    /// Is there is a specific property editor for this tag?
    virtual bool HasSpecialEditor() const;

    /// Is there is a specific property editor for this tag?
    virtual bool ShowSpecialEditor(wxRichTextHTMLElementTemplate* templ, wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

public:
    // true if this tag shouldn't be exposed to the user.
    bool                                    m_internalOnly;

    // true if this tag is allowed inside a span.
    bool                                    m_allowedInSpan;

    // true if this tag can have paragraph attributes.
    bool                                    m_hasParagraphAttributes;

    // true if this tag can inherit alignment instead of using initial alignment
    bool                                    m_inheritParentAlignment;

    // The tag name to be output
    wxString                                m_htmlName;
    
    // A fallback tag for earlier Epub versions than specified
    wxString                                m_fallbackTag;
    
    // The display name
    wxString                                m_displayName;

    // The description
    wxString                                m_description;

    // Allowed properties. If empty, assume all available properties are applicable.
    wxArrayString                           m_applicableProperties;

    // Inapplicable properties. If set, the properties are removed from the applicable
    // properties before presenting an editor.
    wxArrayString                           m_inapplicableProperties;

    // The property groups that apply to this tag, e.g. importantattributes, speechproperties
    wxArrayString                           m_propertyGroups;

    // The tag visual properties (e.g. text colour, border colour) that can be
    // edited globally.
    wxRichTextAttr                          m_tagAttributes;

    // The tag display mode
    int                                     m_displayMode;

    // The minimum HTML version supporting the tag.
    // Expressed as 5 for HTML5, 4 for HTML 4
    int                                     m_minHTMLVersion;

    // The minimum HTML version if relaxing strict HTML constraints, e.g.
    // for wbr tag that works in ADE for Epub 2.
    int                                     m_minRelaxedHTMLVersion;

    // Whether the tag should be written at all if there are no applicable attributes,
    // properties, style, or class
    bool                                    m_ignoreIfTagEmpty;

    // Parse properties, to help HTML code generation and document checker
    // know where the tags should be positioned
    int                                     m_parseProperties;

    // Whether the tag needs a corresponding end  tag
    bool                                    m_needsEndTag;

    // Whether the tag should be self-closing
    bool                                    m_selfClosing;

    // Whether there should be whitespace following the endtag
    bool                                    m_whitespaceAfter;

    // Extra property pages required in the editor for this tag
    int                                     m_extraPropertyPages;

    // The template that handles this tag - mostly "element"
    wxString                                m_template;

    wxRichTextHTMLTagCustomisation*         m_customisation;
};

WX_DECLARE_OBJARRAY(wxRichTextHTMLTagDescription, wxRichTextHTMLTagDescriptionArray);

/*
  @class wxRichTextHTMLTagDescriptionRegistry
 
  A record of all available tags that can be inserted into the editor.
  This is not all the tags that the editor can output, but simply the allowed
  ones that can't be generated from the usual content - in particular, tags
  that deal with semantic markup.
 */

class wxRichTextHTMLTagDescriptionRegistry: public wxObject
{
public:    
    wxRichTextHTMLTagDescriptionRegistry() { Init(); }
    wxRichTextHTMLTagDescriptionRegistry(const wxRichTextHTMLTagDescriptionRegistry& reg) { Copy(reg); }
    ~wxRichTextHTMLTagDescriptionRegistry();

    /// Initialize
    void Init();

    /// Copy
    void Copy(const wxRichTextHTMLTagDescriptionRegistry& reg);

    /// Populate standard tags
    void PopulateStandardTags();
    
    /// Add a description
    void AddDescription(const wxRichTextHTMLTagDescription& descr) { m_descriptions.Add(descr); }

    /// Find the index for a name
    int Find(const wxString& name) const;

    /// Find description by name
    wxRichTextHTMLTagDescription* FindDescriptionByName(const wxString& name) const;

    /// Load settings into the already-populated tag registry. This ensures
    /// that the latest registry implementation is used, but saved user settings are still applied.
    bool ReadSettings(const wxString& filename);
    bool ReadSettings(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Save settings
    bool WriteSettings(const wxString& filename);
    bool WriteSettings(wxOutputStream& stream, wxDataOutputStream& dataStream);

    /// Returns the number of descriptions
    size_t GetCount() const { return m_descriptions.GetCount(); }
    
    /// Returns the description array
    const wxRichTextHTMLTagDescriptionArray& GetDescriptions() const { return m_descriptions; }
    wxRichTextHTMLTagDescriptionArray& GetDescriptions() { return m_descriptions; }

    /// Returns a description
    const wxRichTextHTMLTagDescription& GetDescription(size_t i) const { return m_descriptions[i]; }
    wxRichTextHTMLTagDescription& GetDescription(size_t i) { return m_descriptions[i]; }

    /// Whether registry settings were modified and need saving
    bool IsModified() const { return m_modified; }
    void SetModified(bool mod) { m_modified = mod; }

    /// The global registry
    static wxRichTextHTMLTagDescriptionRegistry* Get() { return sm_registry; }
    static void Set(wxRichTextHTMLTagDescriptionRegistry* reg) { sm_registry = reg; }

public:    
    wxRichTextHTMLTagDescriptionArray               m_descriptions;

    // Whether registry settings were modified and need saving
    bool                                            m_modified;

    static wxRichTextHTMLTagDescriptionRegistry*    sm_registry;
};

/*
    @class wxRichTextEditorObjectRegistryItem
    
    Describes an object that can be inserted into the editor.
 */

class wxRichTextEditorObjectRegistryItem: public wxObject
{
public:
    // Object_Command: we don't explicitly model the object, e.g. table insertion.
    // Object_Special: a special object in the special object database. Only one object (not a tag).
    // Object_Tag: a tag object, with start and finish objects.
    // Object_Field: a field with a single object
    enum joEditorObjectKind { Object_Unknown, Object_Command, Object_Special, Object_Tag, Object_Field  };

    wxRichTextEditorObjectRegistryItem() { Init(); }
    wxRichTextEditorObjectRegistryItem(const wxRichTextEditorObjectRegistryItem& item) { Copy(item); }

    void Init();
    void Copy(const wxRichTextEditorObjectRegistryItem& item);
    void operator=(const wxRichTextEditorObjectRegistryItem& item) { Copy(item); }
    bool operator==(const wxRichTextEditorObjectRegistryItem& item) const;

    /// Write to a data stream
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream);

    /// Read from a data stream
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Make the description consistent, e.g. remove period at the end of the description.
    void MakeDescriptionConsistent();

    /// The kind of object
    joEditorObjectKind GetKind() const { return m_kind; }
    void SetKind(joEditorObjectKind kind) { m_kind = kind; }

    /// The name of the object. If this is a tag object, it may be a custom name (alias) but
    /// the important thing is that it's a unique name in our registry of objects.
    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    /// The tag name of the object. If this is a tag object, it is the actual tag to be used
    /// regardless of alias. The tag registry may not know about m_name, e.g. male-voice,
    /// but it will always know about m_tagName, e.g. span.
    const wxString& GetTagName() const { return m_tagName; }
    void SetTagName(const wxString& name) { m_tagName = name; }

    /// Returns true if the object is a custom tag based on another tag.
    /// If so, m_tagName will be the original tag name, and m_name the alias.
    bool IsCustomTag() const { return m_isCustomTag; }
    void SetCustomTag(bool custom) { m_isCustomTag = custom; }

    /// The description
    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    /// The command id, if any
    long GetCmdId() const { return m_cmdId; }
    void SetCmdId(long id) { m_cmdId = id; }

    /// Values initialised especially for this custom tag.
    /// Or, if editing an actual object, the properties for this object.
    const wxRichTextProperties& GetProperties() const { return m_properties; }
    wxRichTextProperties& GetProperties() { return m_properties; }
    void SetProperties(const wxRichTextProperties& properties) { m_properties = properties; }

    /// The tag visual properties (e.g. text colour, border colour) that can be
    /// edited per-project for custom tags.
    const wxRichTextAttr& GetTagAttributes() const { return m_tagAttributes; }
    wxRichTextAttr& GetTagAttributes() { return m_tagAttributes; }
    void SetTagAttributes(const wxRichTextAttr& attr) { m_tagAttributes = attr; }

    /// Only used when editing a live object. But maybe also when defining a custom tag object.
    const wxString& GetStyle() const { return m_style; }
    void SetStyle(const wxString& style) { m_style = style; }

    /// The tag display mode
    int GetDisplayMode() const { return m_displayMode; }
    void SetDisplayMode(int mode) { m_displayMode = mode; }

public:
    joEditorObjectKind      m_kind;
    wxString                m_name;
    wxString                m_tagName;
    wxString                m_description;
    wxString                m_style;
    long                    m_cmdId;
    bool                    m_isCustomTag;
    // Values initialised especially for this custom tag.
    // Or, if editing an actual object, the properties for this object.
    wxRichTextProperties    m_properties;

    // The tag visual properties (e.g. text colour, border colour).
    wxRichTextAttr          m_tagAttributes;
    int                     m_displayMode;
};

WX_DECLARE_OBJARRAY(wxRichTextEditorObjectRegistryItem, wxRichTextEditorObjectRegistryItemArray);

/*
  @class wxRichTextEditorObjectRegistry
 
  A list of all the objects available to be inserted.
 */

class wxRichTextEditorObjectRegistry: public wxObject
{
public:    
    wxRichTextEditorObjectRegistry() { Init(); }
    wxRichTextEditorObjectRegistry(const wxRichTextEditorObjectRegistry& reg) { Copy(reg); }

    /// Initialize
    void Init();

    /// Sort the objects by name
    void Sort();

    /// Compare two items
    int SortComparison(wxRichTextEditorObjectRegistryItem& item1, wxRichTextEditorObjectRegistryItem& item2);

    /// Copy
    void Copy(const wxRichTextEditorObjectRegistry& reg);

    /// Write any custom tag objects.
    bool WriteCustomObjects(wxOutputStream& stream, wxDataOutputStream& dataStream);

    /// Read any custom tag objects.
    bool ReadCustomObjects(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Merge or replace custom tag objects from the given registry
    bool CopyCustomObjects(const wxRichTextEditorObjectRegistry& registry, bool merge = true);

    /// Add an object description
    void AddObject(const wxRichTextEditorObjectRegistryItem& item) { m_items.Add(item); }

    /// Delete an object description
    void Remove(int idx) { m_items.RemoveAt(idx); }

    /// Find the index for a name
    int Find(const wxString& name) const;

    /// Find the index for a tag name
    int FindByTagName(const wxString& tagName) const;

    /// Find object by name
    wxRichTextEditorObjectRegistryItem* FindObjectByName(const wxString& name) const;

    /// Find object by tag name
    wxRichTextEditorObjectRegistryItem* FindObjectByTagName(const wxString& tagName) const;

    /// Returns the number of objects
    size_t GetCount() const { return m_items.GetCount(); }
    
    /// Returns the object array
    const wxRichTextEditorObjectRegistryItemArray& GetItems() const { return m_items; }
    wxRichTextEditorObjectRegistryItemArray& GetItems() { return m_items; }

    /// Returns an object
    const wxRichTextEditorObjectRegistryItem& GetItem(size_t i) const { return m_items[i]; }
    wxRichTextEditorObjectRegistryItem& GetItem(size_t i) { return m_items[i]; }

public:    
    wxRichTextEditorObjectRegistryItemArray m_items;
};

#if wxUSE_RICHTEXT_ELEMENTS

/*!
    @class wxRichTextHTMLElementObjectTemplate

  Provides information about elements, which are special object templates
  that handle HTML elements. Create multiple instances of these,
  one for each kind of HTML element.

  Say we only had ONE of these, that stands for all element objects.
  Then we can store information about tag properties in separately
  (that could be project-specific for custom elements); and we store
  element name and other info in the object properties.
  So everything is an "element".
  To edit an element, the template needs to call back into the application
  for which properties are relevant. How? Could indirect through the
  database of objects. If the project doesn't supply the info, then we
  can just use all possible properties as a fallback.
  Or the application can switch the global tag database when the project
  is focused (i.e. a document from the project is activated).
  E.g.
  wxRichTextHTMLElementObjectTemplate::SetCustomElementDefinitions
 */

class wxRichTextHTMLElementTemplate: public wxRichTextSpecialObjectTemplate
{
    DECLARE_CLASS(wxRichTextHTMLElementTemplate)
public:

    wxRichTextHTMLElementTemplate() { Init(); }
    wxRichTextHTMLElementTemplate(const wxRichTextHTMLElementTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextHTMLElementTemplate(*this); }

    void operator =(const wxRichTextHTMLElementTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextHTMLElementTemplate& obj);

    void Init();

// Override these

    /// Gets the default background colour for the field.
    virtual wxColour GetDefaultColour() const;

    /// Helper for inserting image and setting the URL, which may be all
    /// that some new object insertions require.
    virtual bool InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& sel, wxRichTextSpecialObject& obj, const wxRichTextAttr& attr = wxRichTextAttr());

    /// Helper for inserting image and setting the URL, which may be all
    /// that some new object insertions require.
    /// This form takes properties, which allows you to set boolean properties.
    virtual bool InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& range, wxRichTextProperties& properties,
                                                  const wxRichTextAttr& attr = wxRichTextAttr());

    /// Helper for creating a field/special object
    virtual wxRichTextObject* CreateField(wxRichTextSpecialObject& obj, const wxRichTextAttr& attr = wxRichTextAttr());

    /// Show an editor and apply any changes to the given object, possibly including deletion
    virtual bool ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Show an editor and apply any changes to the given object, possibly including deletion.
    /// Implements the generic property editor.
    static bool DoShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj);

    /// Returns @true if an editor can be shown for this type and object.
    /// NB: don't route this through wxRichTextObject::CanEditProperties or there will
    /// be a loop.
    virtual bool CanEditProperties(wxRichTextObject* obj) const;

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
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate HTML at the end of the object
    virtual wxString GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const;

    /// Generate ODT at the end of the object
    virtual wxString GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const;

    /// Generate SSML at the start of the object
    virtual wxString GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const;

    /// Get the label to show for properties editor command
    virtual wxString GetPropertiesMenuLabel(wxRichTextObject* obj) const;

    /// Get bookmarks defined by this object, if any
    virtual bool GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const;

    /// Returns @true if a tooltip can be shown for this object.
    virtual bool CanShowTooltip(wxRichTextObject* obj) const;

    /// Returns tooltip HTML for this object.
    virtual wxString GetTooltipHTML(wxRichTextObject* obj, const wxColour& bgColour, const wxColour& fgColour) const;

// New functions

    /// Helper for GenerateHTMLStart
    static wxString GenerateTagStart(wxRichTextHTMLTagDescription* descr, wxRichTextObject* richObj, const wxString& tag, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler, bool selfClosing = false);
    static wxString GenerateTagStart(wxRichTextHTMLTagDescription* descr, const wxRichTextProperties& properties, const wxRichTextAttr& attr, const wxString& tag, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler, bool selfClosing = false);

    /// Creates a start or end tag field
    wxRichTextField* CreateTagField(const wxString& tag, bool isStartTag, const wxString& tagId = wxEmptyString);

    /// Utility for GetParseBehaviour. Is this object only preceded by empty text or outside-paragraph tags?
    bool IsTagEffectivelyAtParagraphStart(wxRichTextObject* obj) const;

    /// Utility for GetParseBehaviour. Is this object only succeeded by empty text or outside-paragraph tags?
    bool IsTagEffectivelyAtParagraphEnd(wxRichTextObject* obj) const;

    /// Finds the end tag for a given start tag
    static wxRichTextField* FindEndTag(wxRichTextField* startTag);

    /// Finds the start tag for a given end tag, using a simpler method than above.
    static wxRichTextField* FindStartTag(wxRichTextField* endTag);

    /// Finds the start tag for a given end tag. Simpler but deeper and TagId-only version.
    static wxRichTextField* FindStartTagById(wxRichTextField* endTag);

    /// Finds the end tag for a given start tag. Simpler but deeper and TagId-only version.
    static wxRichTextField* FindEndTagById(wxRichTextField* startTag);

    /// Does this tag require an end tag?
    static bool RequiresEndTag(wxRichTextField* startTag);

    /// Deletes this tag and the end tag too.
    static bool DeleteTags(wxRichTextCtrl* ctrl, wxRichTextField* richTextObj);

    /// Deletes this tag and the end tag too, using a buffer and not a control
    static bool DeleteTags(wxRichTextParagraphLayoutBox* container, wxRichTextField* richTextObj);

    /// Select this tag and if possible, the corresponding end tag.
    static bool SelectTagRange(wxRichTextCtrl* ctrl, wxRichTextObject* richTextObj);

    /// Gets the defaults for a tag object as a static function.
    static wxRichTextAttr GetStandardTagAttributes();

protected:
};

/*
  @class wxRichTextPhonemePropertyCodeGenerator
 
  Handles phoneme and alphabet attributes

 */

class wxRichTextPhonemePropertyCodeGenerator: public wxRichTextHTMLPropertyCodeGenerator
{
public:    
    wxRichTextPhonemePropertyCodeGenerator() {}
    
    /// Override this to allow cloning when copying the containing property description.
    virtual wxRichTextHTMLPropertyCodeGenerator* Clone() { return new wxRichTextPhonemePropertyCodeGenerator; }
    
    /// This works for both HTML attributes and CSS properties; the calling code will use the appropriate
    /// syntax (attrName="attrValue" or attrName:attrProperty;)
    virtual bool Generate(const wxRichTextHTMLPropertyDescription& propertyDescr, wxRichTextHTMLAdvHandler* htmlhandler,
        const wxRichTextProperties& properties, const wxVariant& propertyValue, wxString& name, wxString& value);
};

#endif
    // wxUSE_RICHTEXT_ELEMENTS


#endif
    // _WX_RICHTEXTHTML_PROPERTIES_H_
