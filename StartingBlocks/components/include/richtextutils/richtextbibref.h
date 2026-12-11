/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextbibref.h
// Purpose:     Bibliographic reference implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2014-12-09
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTBIBREF_H_
#define _WX_RICHTEXTBIBREF_H_

/*!
 * Includes
 */

#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextbufmanip.h"
#include "richtextutils/richtextmultipurposefield.h"
#include "xi/xi.h"

#include "propertyeditor/wbproperty.h"

#include "wx/dynarray.h"

class wxDataInputStream;
class wxDataOutputStream;
class wxInputStream;
class wxOutputStream;
class wxRichTextBibRef;
class wxRichTextBibRefDB;
class wxRichTextBibDBTemplate;
class wxXmlDocument;
class wxXmlNode;
class wxRichTextBibliographyFormatInterpreter;
class wxProgressNotifier;

/*!
  @class wxRichTextBibRefFieldTemplate

  Provides information about the bibref objects.
 */

class wxRichTextBibRefFieldTemplate: public wxRichTextMultiPurposeFieldTemplate
{
    DECLARE_CLASS(wxRichTextBibRefFieldTemplate)
public:
    wxRichTextBibRefFieldTemplate() { Init(); }
    wxRichTextBibRefFieldTemplate(const wxRichTextBibRefFieldTemplate& obj) { Copy(obj); }

    virtual wxRichTextSpecialObjectTemplate* Clone() const { return new wxRichTextBibRefFieldTemplate(*this); }

    void operator =(const wxRichTextBibRefFieldTemplate& obj) { Copy(obj); }

    void Copy(const wxRichTextBibRefFieldTemplate& obj);

    void Init();

// Override these

    /// Generate HTML at the start of the object
    virtual wxString GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const;

    /// Generate ODT at the start of the object
    virtual wxString GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* odtHandler) const;

    /// Determine the parsing behaviour dymamically, based on e.g. current format
    virtual int GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const;

    /// Gets the field type information
    virtual bool GetFieldTypeInfo(const wxString& fieldType, wxString& displayName, wxString& descr);

    /// Gets the properties for a given type, including any values already in the field
    virtual bool GetFieldProperties(wxRichTextObject* obj, const wxString& name, wbProperties& properties, const wxRichTextProperties& existingProperties, int flags);

    /// Updates the value and other dynamic aspects
    virtual bool UpdateFieldValues(const wxString& fieldType, wxRichTextProperties& properties);

    /// Updates the labels for the field, to change how it looks in the editor
    virtual bool AfterFieldEdited(wxRichTextProperties& properties);

    /// Is this field a link (cross-reference)?
    virtual bool IsXRef(wxRichTextObject* obj);

    /// Get the link for this field
    virtual wxString GetXRef(wxRichTextObject* obj);

    /// Set the link for this field
    virtual void SetXRef(wxRichTextObject* obj, const wxString& xref);

// Helper function

    /// Gets the properties for a given type
    static bool GetFieldProperties(const wxRichTextProperties& existingProperties, wbProperties& properties,
        wxRichTextBibDBTemplate* dbTempl, bool showAllProperties, const wxString& propertyPrefix);

};

/*!
  @class wxRichTextBibFieldTemplate

  A template describing one bibliographical reference field.
 */

class wxRichTextBibFieldTemplate
{
public:
    wxRichTextBibFieldTemplate() { Init(); }
    virtual ~wxRichTextBibFieldTemplate() {}

    wxRichTextBibFieldTemplate(const wxRichTextBibFieldTemplate& info) { Copy(info); }

    void operator =(const wxRichTextBibFieldTemplate& info) { Copy(info); }

    bool operator ==(const wxRichTextBibFieldTemplate& info) const;

    void Copy(const wxRichTextBibFieldTemplate& info);

    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper);
    virtual bool Read(wxInputStream& stream, wxDataInputStream& dataStream, wxDataStreamHelper& helper);

    void Init();

    const wxVariant& GetVariant() const { return m_variant; }
    void SetVariant(const wxVariant& variant) { m_variant = variant; }
    wxRichTextBibFieldTemplate& Variant(const wxVariant& variant) { m_variant = variant; return *this; }

    const wxString& GetName() const { return m_variant.GetName(); }
    void SetName(const wxString& name) { m_variant.SetName(name); }
    wxRichTextBibFieldTemplate& Name(const wxString& name) { m_variant.SetName(name); return *this; }

    wxString GetValue() const { return m_variant.GetString(); }
    void SetValue(const wxString& value) { m_variant = value; }
    wxRichTextBibFieldTemplate& Value(const wxString& value) { m_variant = value; return *this; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }
    wxRichTextBibFieldTemplate& Description(const wxString& descr) { m_description = descr; return *this; }

    const wxString& GetPossibleValues() const { return m_possibleValues; }
    void SetPossibleValues(const wxString& values) { m_possibleValues = values; }
    wxRichTextBibFieldTemplate& PossibleValues(const wxString& values) { m_possibleValues = values; return *this; }

    /// The Microsoft Word XML name
    const wxString& GetWordName() const { return m_wordName; }
    void SetWordName(const wxString& name) { m_wordName = name; }
    wxRichTextBibFieldTemplate& WordName(const wxString& name) { m_wordName = name; return *this; }

    /// The OpenDocument XML name
    const wxString& GetOpenDocumentName() const { return m_openDocumentName; }
    void SetOpenDocumentName(const wxString& name) { m_openDocumentName = name; }
    wxRichTextBibFieldTemplate& OpenDocumentName(const wxString& name) { m_openDocumentName = name; return *this; }

    /// The field contains person name(s)
    bool GetIsPerson() const { return m_isPerson; }
    void SetIsPerson(bool b) { m_isPerson = b; }
    wxRichTextBibFieldTemplate& IsPerson(bool b = true) { m_isPerson = b; return *this; }

public:

    wxVariant               m_variant;
    wxString                m_description;
    wxString                m_possibleValues;
    wxString                m_wordName;
    wxString                m_openDocumentName;
    bool                    m_isPerson;
};

WX_DECLARE_OBJARRAY(wxRichTextBibFieldTemplate, wxRichTextBibFieldTemplateArray);

/*!
  @class wxRichTextBibTypeDescription

  Describes a single citation type, such as Report or Book.
 */

class wxRichTextBibTypeDescription
{
public:
    wxRichTextBibTypeDescription(const wxString& name, const wxString& descr = wxEmptyString)
    {
        m_typeName = name;
        m_description = descr;
    }
    wxRichTextBibTypeDescription() { Init(); }
    virtual ~wxRichTextBibTypeDescription() {}

    wxRichTextBibTypeDescription(const wxRichTextBibTypeDescription& info) { Copy(info); }

    void operator =(const wxRichTextBibTypeDescription& info) { Copy(info); }

    bool operator ==(const wxRichTextBibTypeDescription& info) const;

    void Copy(const wxRichTextBibTypeDescription& info);

    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper);
    virtual bool Read(wxInputStream& stream, wxDataInputStream& dataStream, wxDataStreamHelper& helper);

    void Init();

    const wxString& GetTypeName() const { return m_typeName; }
    void SetTypeName(const wxString& typeName) { m_typeName = typeName; }
    wxRichTextBibTypeDescription& TypeName(const wxString& typeName) { m_typeName = typeName; return *this; }

#if 0
    const wxString& GetODTName() const { return m_odtName; }
    void SetODTName(const wxString& name) { m_odtName = name; }
    wxRichTextBibTypeDescription& ODTName(const wxString& name) { m_odtName = name; return *this; }
#endif

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }
    wxRichTextBibTypeDescription& Description(const wxString& descr) { m_description = descr; return *this; }

    const wxArrayString& GetImportantFields() const { return m_importantFields; }
    void SetImportantFields(const wxArrayString& fields) { m_importantFields = fields; }
    wxRichTextBibTypeDescription& ImportantFields(const wxArrayString& fields) { m_importantFields = fields; return *this; }
    wxRichTextBibTypeDescription& ImportantFields(const wxString& fields);

    const wxArrayString& GetOtherFields() const { return m_otherFields; }
    void SetOtherFields(const wxArrayString& fields) { m_otherFields = fields; }
    wxRichTextBibTypeDescription& OtherFields(const wxArrayString& fields) { m_otherFields = fields; return *this; }
    wxRichTextBibTypeDescription& OtherFields(const wxString& fields);

public:

    wxString                m_typeName;
    //wxString                m_odtName;
    wxString                m_description;
    wxArrayString           m_importantFields;
    wxArrayString           m_otherFields;
};

WX_DECLARE_OBJARRAY(wxRichTextBibTypeDescription, wxRichTextBibTypeDescriptionArray);

/*!
  @class wxRichTextBibTypeDescriptions

  Stores a bunch of bib type descriptions.
 */

class wxRichTextBibTypeDescriptions
{
public:
    wxRichTextBibTypeDescriptions() { Init(); }
    virtual ~wxRichTextBibTypeDescriptions() {}

    wxRichTextBibTypeDescriptions(const wxRichTextBibTypeDescriptions& info) { Copy(info); }

    void operator =(const wxRichTextBibTypeDescriptions& info) { Copy(info); }

    bool operator ==(const wxRichTextBibTypeDescriptions& info) const;

    void Copy(const wxRichTextBibTypeDescriptions& info);

    virtual bool Write(wxOutputStream& stream);
    virtual bool Read(wxInputStream& stream);

    void Init();
    void Clear() { m_descriptions.Clear(); }

    void Add(const wxString& name, const wxString& descr = wxEmptyString);

    int FindByName(const wxString& name) const;
    wxRichTextBibTypeDescription* Find(const wxString& name) const;

    wxArrayString GetTypeNames() const;

    const wxRichTextBibTypeDescriptionArray& GetTypeDescriptions() const { return m_descriptions; }
    wxRichTextBibTypeDescriptionArray& GetTypeDescriptions() { return m_descriptions; }

    wxRichTextBibTypeDescriptionArray   m_descriptions;
};

/*!
  @class wxRichTextBibDBTemplate

  Stores descriptions of a specific kind of bib database.
 */

class wxRichTextBibDBTemplate
{
public:
    wxRichTextBibDBTemplate() { Init(); }
    virtual ~wxRichTextBibDBTemplate() {}

    wxRichTextBibDBTemplate(const wxRichTextBibDBTemplate& info) { Copy(info); }

    void operator =(const wxRichTextBibDBTemplate& info) { Copy(info); }

    bool operator ==(const wxRichTextBibDBTemplate& info) const;

    void Copy(const wxRichTextBibDBTemplate& info);

    virtual bool Write(wxOutputStream& stream);
    virtual bool Read(wxInputStream& stream);

    void Init();

    int FindByName(const wxString& name);

    /// Initialise the bib ref object with suitable fields using the field templates
    void InitialiseRef(wxRichTextBibRef& ref);

    /// Adds a field description
    wxRichTextBibFieldTemplate& AddField(const wxString& name, const wxString& descr = wxEmptyString, const wxString& defaultValue = wxEmptyString);
    //wxRichTextBibFieldTemplate& AddField(const wxChar* name, const wxChar* descr = wxEmptyString, const wxChar* defaultValue = wxEmptyString) { return AddField(wxString(name), wxString(descr), wxString(defaultValue)); }
    wxRichTextBibFieldTemplate& AddField(const wxVariant& var);

    /// Adds a type description
    wxRichTextBibTypeDescription& AddType(const wxString& name, const wxString& descr = wxEmptyString);

    /// Finds a field description
    wxRichTextBibFieldTemplate* FindFieldDescription(const wxString& name) const;

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxRichTextBibFieldTemplateArray& GetFieldTemplates() const { return m_templates; }
    wxRichTextBibFieldTemplateArray& GetFieldTemplates() { return m_templates; }

    const wxRichTextBibTypeDescriptions& GetTypeDescriptions() const { return m_typeDescriptions; }
    wxRichTextBibTypeDescriptions& GetTypeDescriptions() { return m_typeDescriptions; }
    void SetTypeDescriptions(const wxRichTextBibTypeDescriptions& descr) { m_typeDescriptions = descr; }

    /// Returns true if there is no data associated with this template
    bool IsNull() const { return m_templates.GetCount() == 0 && m_typeDescriptions.GetTypeDescriptions().GetCount() == 0; }

    /// Make a standard template
    void InitStandardTemplate();

    /// Find a field for an OpenDocument tag name
    wxRichTextBibFieldTemplate* FindOpenDocumentTag(const wxString& name) const;

    /// Find a field for a Word tag name
    wxRichTextBibFieldTemplate* FindWordTag(const wxString& name) const;

    wxRichTextBibFieldTemplateArray     m_templates;
    wxRichTextBibTypeDescriptions       m_typeDescriptions;
    wxString                            m_name;
};

WX_DECLARE_OBJARRAY(wxRichTextBibDBTemplate, wxRichTextBibDBTemplateArray);

/*!
  @class wxRichTextBibFormattingTemplate

  A formatting template describing how to format each bibliography item.
 */

class wxRichTextBibFormattingTemplate
{
public:
    wxRichTextBibFormattingTemplate() { Init(); }
    virtual ~wxRichTextBibFormattingTemplate() {}

    wxRichTextBibFormattingTemplate(const wxRichTextBibFormattingTemplate& info) { Copy(info); }

    void operator =(const wxRichTextBibFormattingTemplate& info) { Copy(info); }

    bool operator ==(const wxRichTextBibFormattingTemplate& info) const;

    void Copy(const wxRichTextBibFormattingTemplate& info);

    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper);
    virtual bool Read(wxInputStream& stream, wxDataInputStream& dataStream, wxDataStreamHelper& helper);

    void Init();

    void InitDefaultTemplate();

    const wxString& GetXML() const { return m_xml; }
    void SetXML(const wxString& xml) { m_xml = xml; }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

public:

    wxString                m_name;
    wxString                m_description;
    wxString                m_xml;
};

WX_DECLARE_OBJARRAY(wxRichTextBibFormattingTemplate, wxRichTextBibFormattingTemplateArray);

/*!
  @class wxRichTextBibFormattingTemplates

  A group of formatting templates.
 */

class wxRichTextBibFormattingTemplates
{
public:
    wxRichTextBibFormattingTemplates() { Init(); }
    virtual ~wxRichTextBibFormattingTemplates() {}

    void Init();

    wxRichTextBibFormattingTemplates(const wxRichTextBibFormattingTemplates& info) { Copy(info); }

    void operator =(const wxRichTextBibFormattingTemplates& info) { Copy(info); }

    bool operator ==(const wxRichTextBibFormattingTemplates& info) const;

    void Copy(const wxRichTextBibFormattingTemplates& info);

    virtual bool Write(wxOutputStream& stream);
    virtual bool Read(wxInputStream& stream);

    int FindTemplate(const wxString& name) const;

    const wxRichTextBibFormattingTemplateArray& GetTemplates() const { return m_templates; }
    wxRichTextBibFormattingTemplateArray& GetTemplates() { return m_templates; }

    wxArrayString GetTemplateNames() const;

public:

    wxRichTextBibFormattingTemplateArray    m_templates;
};

/*!
  @class wxRichTextBibRef

  Stores information for one bibliographical reference.
 */

class wxRichTextBibRef
{
//DECLARE_CLASS(wxRichTextBibRef)

public:
    wxRichTextBibRef() { Init(); }
    virtual ~wxRichTextBibRef() {}

    wxRichTextBibRef(const wxRichTextBibRef& info) { Copy(info); }

    void operator =(const wxRichTextBibRef& info) { Copy(info); }

    bool operator ==(const wxRichTextBibRef& info) const;

    void Copy(const wxRichTextBibRef& info);
    void Merge(const wxRichTextBibRef& info);

    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper);
    virtual bool Read(wxInputStream& stream, wxDataInputStream& dataStream, wxDataStreamHelper& helper);

    void CopyTo(wxRichTextSpecialObject& obj);
    void CopyTo(wxRichTextProperties& properties);
    void CopyFrom(wxRichTextSpecialObject& obj);
    void CopyFrom(wxRichTextProperties& properties);

    /// Add Field- prefixes
    static void AddFieldPrefixes(wxRichTextProperties& fieldProps);

    void Init();

    void InitStandardFields();

    void InitTestData();

    /// Gets a mapping between wxRTC property names and ODT names for bibliographic references
    static void GetODTMapping(wxArrayString& rtcNames, wxArrayString& odtNames);

    /// Gets a mapping between wxRTC property names and DOCX names for bibliographic references
    static void GetDOCXMapping(wxArrayString& rtcNames, wxArrayString& docxNames);

    /// Gets a mapping between wxRTC property names and BibTex fields for bibliographic references
    static void GetBibtexMapping(wxArrayString& rtcNames, wxArrayString& bibNames);

    /// Gets a mapping between wxRTC bib type values and ODT type values
    static void GetODTTypeMapping(wxArrayString& rtcNames, wxArrayString& odtNames);

    /// Gets a mapping between wxRTC bib type values and DOCX type values
    static void GetDOCXTypeMapping(wxArrayString& rtcNames, wxArrayString& docxNames);

    /// Gets a mapping between wxRTC types and BibTex types
    static void GetBibtexTypeMapping(wxArrayString& rtcNames, wxArrayString& bibNames);

    void SetProperty(const wxString& name, const wxString& value = wxEmptyString);
    wxString GetProperty(const wxString& name) const { return m_properties.GetProperty(name); }

    const wxRichTextProperties& GetProperties() const { return m_properties; }
    wxRichTextProperties& GetProperties() { return m_properties; }

    void SetProperties(const wxRichTextProperties& properties) { m_properties = properties; }

    const wxString& GetCitation() const { return m_citation; }
    void SetCitation(const wxString& citation) { m_citation = citation; }

    /// A string e.g. (
    const wxString& GetCitationPrefix() const { return m_citationPrefix; }
    void SetCitationPrefix(const wxString& prefix) { m_citationPrefix = prefix; }

    /// A string e.g. )
    const wxString& GetCitationPostfix() const { return m_citationPostfix; }
    void SetCitationPostfix(const wxString& postfix) { m_citationPostfix = postfix; }

    const wxString& GetBibBookmark() const { return m_bibBookmark; }
    void SetBibBookmark(const wxString& bookmark) { m_bibBookmark = bookmark; }

    // Full URL pointing to bibliography/bookmark
    const wxString& GetURL() const { return m_url; }
    void SetURL(const wxString& url) { m_url = url; }

    const wxString& GetChapterTitle() const { return m_chapter; }
    void SetChapterTitle(const wxString& title) { m_chapter = title; }

    int GetCitationNumber() const { return m_citationNumber; }
    void SetCitationNumber(int num) { m_citationNumber = num; }

public:

    wxRichTextProperties    m_properties;
    wxString                m_citation;
    wxString                m_citationPrefix;
    wxString                m_citationPostfix;
    int                     m_citationNumber;
    wxString                m_chapter; // Chapter title so we can add groups to endnotes
    wxString                m_bibBookmark;
    wxString                m_url;
};

WX_DECLARE_OBJARRAY(wxRichTextBibRef, wxRichTextBibRefArray);

/*!
  @class wxRichTextBibRefDB

  Stores a database of multiple bibliographical references.
 */

class wxRichTextBibRefDB
{
public:
    wxRichTextBibRefDB() { Init(); }
    virtual ~wxRichTextBibRefDB() {}

    wxRichTextBibRefDB(const wxRichTextBibRefDB& info) { Copy(info); }

    void operator =(const wxRichTextBibRefDB& info) { Copy(info); }

    bool operator ==(const wxRichTextBibRefDB& info) const;

    void Copy(const wxRichTextBibRefDB& info);

    virtual bool Write(wxOutputStream& stream);
    virtual bool Read(wxInputStream& stream);

    void Init();

    int FindByShortName(const wxString& name);

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxRichTextBibRefArray& GetBibRefs() const { return m_bibrefs; }
    wxRichTextBibRefArray& GetBibRefs() { return m_bibrefs; }

    const wxRichTextBibDBTemplate& GetTemplate() const { return m_template; }
    wxRichTextBibDBTemplate& GetTemplate() { return m_template; }

    /// Parse a DOCX bibliography enclosed in b:Sources tags
    bool ParseDOCXBibliography(wxXmlDocument* doc, wxString& log);

    /// Parse a DOCX bibliography enclosed in b:Sources tags
    bool ParseDOCXSource(wxRichTextBibRef& bib, wxXmlNode* sourceNode, wxString& log);

    /// Parse a DOCX name list
    static wxString ParseDOCXNameList(wxXmlNode* doc, wxString& log);

    /// Parse a .bib BibTex bibliography
    bool ParseBibtexFile(const wxString& filename);

    /// Sort the specified database according to the specified criteria.
    void SortDatabase(const wxString& sortFields);

    /// Do the sort.
    int DoSort(wxRichTextBibRef& ref1, wxRichTextBibRef& ref2);

    wxRichTextBibRefArray   m_bibrefs;
    wxRichTextBibDBTemplate m_template;
    wxString                m_name;
};

WX_DECLARE_OBJARRAY(wxRichTextBibRefDB, wxRichTextBibRefDBArray);

/*!
  @class wxRichTextBibInfo

  Stores options and current bibliographic references for a document
 */

class wxRichTextBibInfo: public wxObject
{
DECLARE_CLASS(wxRichTextBibInfo)

public:
    // Not yet used
    enum { BibliographyStyle_GlobalNumbering, BibliographyStyle_ChapterNumbering } BibliographyNumberingStyle;
    // Now we use a formatting string with more flexibility
    //enum { ReferenceStyle_ShortName, ReferenceStyle_Number } BibliographyReferenceStyle;

    wxRichTextBibInfo() { Init(); }

    wxRichTextBibInfo(const wxRichTextBibInfo& info) { Copy(info); }

    void operator =(const wxRichTextBibInfo& info) { Copy(info); }

    bool operator ==(const wxRichTextBibInfo& info) const;

    void Copy(const wxRichTextBibInfo& info);

    bool Write(wxOutputStream& stream);
    bool Read(wxInputStream& stream);

    void Init();

    /// Add a first database if one doesn't exist
    bool EnsureInternalDatabaseExists();

    /// Make sure that there's at least one, default formatting template
    bool EnsureFormattingTemplateExists();

    /// Get the current bibliography formatting template
    wxRichTextBibFormattingTemplate* GetCurrentFormattingTemplate() const;

    /// Add the bibliography-related styles if not already there.
    bool AddDefaultStyles(wxRichTextStyleSheet* sheet, int normalTextSize);

    /// Format the bib item, setting appropriate fields
    bool FormatItem(wxRichTextBibRef& ref, wxRichTextBibRefDB* db, int itemNumber);

    /// Find a database
    int FindDatabase(const wxString& name) const;

    /// Synchronise from internal and/or source databases
    bool SyncFromDatabases(wxRichTextBibRef& bib);

    /// Synchronise to internal and/or source databases. Returns true if databases were updated.
    bool SyncToDatabases(wxRichTextBibRef& bib);

    /// Merge from sources to this database
    void MergeFromSources(wxRichTextBibRefDB& db);

    const wxString& GetBibliographyTitle() const { return m_bibliographyTitle; }
    void SetBibliographyTitle(const wxString& title) { m_bibliographyTitle = title; }

    const wxString& GetBibliographyTitleStyle() const { return m_bibliographyTitleStyle; }
    void SetBibliographyTitleStyle(const wxString& style) { m_bibliographyTitleStyle = style; }

    /// The style for the chapter group headings
    const wxString& GetBibliographyGroupStyle() const { return m_bibliographyGroupStyle; }
    void SetBibliographyGroupStyle(const wxString& style) { m_bibliographyGroupStyle = style; }

    /// The style for citations
    const wxString& GetCitationStyle() const { return m_citationStyle; }
    void SetCitationStyle(const wxString& style) { m_citationStyle = style; }

    /// A string e.g. %SHORT NAME%
    const wxString& GetCitationFormat() const { return m_citationFormat; }
    void SetCitationFormat(const wxString& format) { m_citationFormat = format; }

    /// A string e.g. (
    const wxString& GetCitationPrefix() const { return m_citationPrefix; }
    void SetCitationPrefix(const wxString& prefix) { m_citationPrefix = prefix; }

    /// A string e.g. )
    const wxString& GetCitationPostfix() const { return m_citationPostfix; }
    void SetCitationPostfix(const wxString& postfix) { m_citationPostfix = postfix; }

    /// A string to separate merged citations
    const wxString& GetMergedCitationSeparator() const { return m_mergedCitationSeparator; }
    void SetMergedCitationSeparator(const wxString& sep) { m_mergedCitationSeparator = sep; }

    /// A string to separate people in a citation
    const wxString& GetCitationPersonSeparator() const { return m_citationPersonSeparator; }
    void SetCitationPersonSeparator(const wxString& sep) { m_citationPersonSeparator = sep; }

    /// Whether to merge citations
    bool GetMergeCitations() const { return m_mergeCitations; }
    void SetMergeCitations(bool b) { m_mergeCitations = b; }

    /// A string e.g. "%SHORT NAME%: ", for the label in front of each entry in the bibliography section
    const wxString& GetEntryIdFormat() const { return m_entryIdFormat; }
    void SetEntryIdFormat(const wxString& format) { m_entryIdFormat = format; }

    /// The paragraph style for entries in the bibliography page
    const wxString& GetEntryStyle() const { return m_entryStyle; }
    void SetEntryStyle(const wxString& style) { m_entryStyle = style; }

    /// The list style for entries in the bibliography page
    const wxString& GetEntryListStyle() const { return m_entryListStyle; }
    void SetEntryListStyle(const wxString& style) { m_entryListStyle = style; }

    /// Use a list instead of straight paragraphs
    bool GetUseList() const { return m_useList; }
    void SetUseList(bool b) { m_useList = b; }

    bool GetSortItems() const { return m_sortItems; }
    void SetSortItems(bool b) { m_sortItems = b; }

    const wxString& GetSortFields() const { return m_sortFields; }
    void SetSortFields(const wxString& fields) { m_sortFields = fields; }

    bool GetIncludeAllItems() const { return m_includeAllItems; }
    void SetIncludeAllItems(bool b) { m_includeAllItems = b; }

    bool GetUseCustomCitations() const { return m_useCustomCitations; }
    void SetUseCustomCitations(bool b) { m_useCustomCitations = b; }

    /// Set/get auto-build mode
    bool GetAutoBuildBibliography() const { return m_autoBuildBibliography; }
    void SetAutoBuildBibliography(bool autoBuild) { m_autoBuildBibliography = autoBuild; }

    /// Bibliography numbering style: BibliographyStyle_GlobalNumbering, BibliographyStyle_ChapterNumbering
    int GetBibliographyNumberingStyle() const { return m_bibliographyNumberingStyle; }
    void SetBibliographyNumberingStyle(int style) { m_bibliographyNumberingStyle = style; }

    /// The id of the bibliography document
    void SetBibliographyDocId(long id) { m_bibliographyDocId = id; }
    long GetBibliographyDocId() const { return m_bibliographyDocId; }

    /// A project-wide setting for when generating bibliographys; determines whether section tags are generated.
    bool GetEpubMarkupForBibliography() const { return m_epubMarkupForBibliography; }
    void SetEpubMarkupForBibliography(bool b) { m_epubMarkupForBibliography = b; }

    /// Whether to show (linked) citations in the text, or hide them, while still
    /// collecting them for the Bibliography section.
    bool GetShowCitations() const { return m_showCitations; }
    void SetShowCitations(bool b) { m_showCitations = b; }

    /// The bibliographical databases
    wxRichTextBibRefDBArray& GetBibs() { return m_bibs; }
    const wxRichTextBibRefDBArray& GetBibs() const { return m_bibs; }
    void SetBibs(const wxRichTextBibRefDBArray& bibs) { m_bibs = bibs; }

    /// The name of the database to use for sourcing bib entries
    const wxString& GetCurrentDatabase() const { return m_currentDatabase; }
    void SetCurrentDatabase(const wxString& db) { m_currentDatabase = db; }

    const wxRichTextBibFormattingTemplates& GetFormattingTemplates() const { return m_formattingTemplates; }
    wxRichTextBibFormattingTemplates& GetFormattingTemplates() { return m_formattingTemplates; }
    void SetFormattingTemplates(const wxRichTextBibFormattingTemplates& templates) { m_formattingTemplates = templates; }

    const wxString& GetCurrentProjectFormattingTemplate() const { return m_currentProjectFormattingTemplate; }
    void SetCurrentProjectFormattingTemplate(const wxString& name) { m_currentProjectFormattingTemplate = name; }

public:

    wxString        m_bibliographyTitle;
    wxString        m_bibliographyTitleStyle;
    wxString        m_bibliographyGroupStyle;
    wxString        m_citationStyle;
    wxString        m_citationFormat; // a string e.g. %SHORT NAME%
    wxString        m_citationPrefix;
    wxString        m_citationPostfix;
    wxString        m_mergedCitationSeparator;
    wxString        m_citationPersonSeparator;
    wxString        m_entryStyle; // paragraph style for the entries
    wxString        m_entryListStyle; // list style for the entries
    wxString        m_entryIdFormat;
    wxString        m_currentDatabase; // the name of the database to use for sourcing bib entries
    wxString        m_currentProjectFormattingTemplate;
    wxString        m_sortFields;
    bool            m_autoBuildBibliography;
    bool            m_epubMarkupForBibliography; // Generate Epub 3-ready tags in bibliography
    bool            m_mergeCitations;
    bool            m_useList;
    bool            m_sortItems;
    bool            m_includeAllItems;
    bool            m_useCustomCitations;
    bool            m_showCitations;
    int             m_bibliographyNumberingStyle;
    long            m_bibliographyDocId;

    wxRichTextBibRefDBArray             m_bibs;
    wxRichTextBibFormattingTemplates    m_formattingTemplates;
};

/*
    @class wxRichTextBibliographySyncInfo

    Information about how to merge items if found to be different.  
*/

class wxRichTextBibliographySyncInfo
{
public:
    wxRichTextBibliographySyncInfo() { Init(); }
    wxRichTextBibliographySyncInfo(const wxRichTextBibliographySyncInfo& info) { Init(); Copy(info); }

    void Init()
    {
        m_syncToContentCitation = false;
        m_syncToDatabaseCitation = false;
        m_applyToAll = false;
    }
    void Copy(const wxRichTextBibliographySyncInfo& info)
    {
        m_syncToContentCitation = info.m_syncToContentCitation;
        m_syncToDatabaseCitation = info.m_syncToDatabaseCitation;
        m_applyToAll = info.m_applyToAll;
    }
    void operator=(const wxRichTextBibliographySyncInfo& info) { Copy(info); }

    bool m_syncToContentCitation;
    bool m_syncToDatabaseCitation;
    bool m_applyToAll;
};

/*
    @class wxRichTextBibliographyProcessor

    Class with index manipulation functions.
  
*/

class wxRichTextBibliographyProcessor: public wxRichTextBufferManipulation
{
DECLARE_CLASS(wxRichTextBibliographyProcessor)

public: 
    wxRichTextBibliographyProcessor() { Init(); }

    void Init() {}

    /// Find all the bibliography references in this buffer, allocating reference text ([1] or [SMART97])
    /// and returning the number of found objects.
    static int CollectBibliographyEntries(int& currentBibliographyItem, wxRichTextBuffer& buffer, const wxString& chapterTitle,
        wxRichTextBibInfo& info, wxRichTextBibRefDB& entries, long originalDocId, long bibliographysDocId, wxRichTextStyleSheet* destStyleSheet, bool interactive, wxWindow* parent, wxProgressNotifier* progress);

    static int CollectBibliographyEntries(int& currentBibliographyItem, wxRichTextBuffer& buffer, const wxString& chapterTitle,
        wxRichTextBibInfo& info, wxRichTextBibRefDB& entries, long originalDocId, long bibliographysDocId, wxRichTextStyleSheet* destStyleSheet, bool interactive, wxWindow* parent, wxProgressNotifier* progress, wxRichTextBibliographySyncInfo& syncInfo, bool doApply = true);

    /// Find and update ref from a database
    static bool UpdateRefFromDatabase(wxRichTextBibRef& ref, const wxRichTextBibInfo& info);

    /// Helper for CollectBibliographyEntries for when entries don't match
    static bool PromptToSyncEntries(wxRichTextBibRefDB& db, wxRichTextBibRef& contentEntry, wxRichTextBibRef& databaseEntry, wxRichTextBibliographySyncInfo& syncInfo, wxWindow* parent, wxProgressNotifier* progress);

    /// Add a bibliography reference to a buffer
    static bool AddBibRef(wxRichTextBuffer& buffer, wxRichTextBibInfo& info, wxRichTextBibRef& bibref, wxRichTextBibliographyFormatInterpreter& interpreter, wxRichTextSpecialObjectTemplates* specialObjectTemplates);

    static long GetSyncDialogHelpId() { return sm_syncDialogHelpId; }
    static void SetSyncDialogHelpId(long id) { sm_syncDialogHelpId = id; }

    static long sm_syncDialogHelpId;    
};

/*
    @class wxRichTextBibliographyName

    Name processing functionality.
  
*/

class wxRichTextBibliographyName
{
public:
    wxRichTextBibliographyName() {}

    /// Get all people referenced in this field, assuming they are separated by semicolons.
    static wxArrayString GetPeople(const wxString& str);

    /// Get the surnames of all people referenced in this field, assuming they are separated by semicolons.
    static wxArrayString GetPeopleSurnames(const wxString& str);

    /// Get forenames and surname
    static bool GetNames(const wxString& person, wxString& forenames, wxString& surname);

    /// Get surname of a person
    static wxString GetSurname(const wxString& person);

    /// Get name, surname last for one person
    static wxString GetNamesSurnameLast(const wxString& person);

    /// Get name, surname last for all people
    static wxArrayString GetNamesSurnameLastAll(const wxString& people);

    /// Get name, surname first followed by a comma, for one person
    static wxString GetNamesSurnameFirst(const wxString& person);

    /// Get name, surname first followed by a comma, for all people
    static wxArrayString GetNamesSurnameFirstAll(const wxString& people);
};

/**
    @class wxRichTextBibliographyFormatInterpreter
 
 */

class wxRichTextBibliographyFormatInterpreter: public xiInterpreter
{
    DECLARE_CLASS(wxRichTextBibliographyFormatInterpreter)
public:
    wxRichTextBibliographyFormatInterpreter() { Init(); }
    wxRichTextBibliographyFormatInterpreter(const wxRichTextBibliographyFormatInterpreter& info) { Copy(info); }
    virtual ~wxRichTextBibliographyFormatInterpreter();

    void Init();
    void Copy(const wxRichTextBibliographyFormatInterpreter& info);
    void operator=(const wxRichTextBibliographyFormatInterpreter& info) { Copy(info); }

    void SetProperties(const wxRichTextProperties& properties) { m_properties = properties; }
    wxRichTextProperties GetProperties() const { return m_properties; }
    wxRichTextProperties& GetProperties() { return m_properties; }

    const wxRichTextBuffer& GetBuffer() const { return m_buffer; }
    wxRichTextBuffer& GetBuffer() { return m_buffer; }
    void SetBuffer(const wxRichTextBuffer& buffer) { m_buffer = buffer; }

    wxRichTextBibInfo* GetInfo() const { return m_info; }
    void SetInfo(wxRichTextBibInfo* info) { m_info = info; }

    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { m_styleSheet = sheet; }

    /// Set some properties from the bibliography settings that may be useful
    /// for scripts
    virtual void SetExtraProperties();

    //const wxString& GetParagraphStyle() const { return m_paragraphStyle; }
    //void SetParagraphStyle(const wxString& style) { m_paragraphStyle = style; }

    /// Variable access - override in derived class
    virtual bool HasVariable(const wxString& name);
    virtual wxVariant GetVariableValue(const wxString& name);
    virtual void SetVariableValue(const wxString& name, const wxVariant& value);

    wxRichTextProperties    m_properties;
    wxRichTextBuffer        m_buffer;
    wxRichTextStyleSheet*   m_styleSheet;
    //wxString                m_paragraphStyle;
    wxRichTextBibInfo*      m_info;
};

/**
    @class xiWriteCommandHandler
 
 */

class xiWriteCommandHandler: public xiCommandHandler
{
public:
    xiWriteCommandHandler(const wxString& name): xiCommandHandler(name) {}

    virtual int Execute(wxXmlNode* node, xiInterpreter* xi);

    /// Add styling to the child
    void AddStyling(wxXmlNode* child, wxRichTextObject* obj, const wxString& overallStyle, const wxString& overallAttributes,
        wxRichTextBibliographyFormatInterpreter* bi);
    void AddStylingParagraph(wxXmlNode* child, wxRichTextParagraph* para, const wxString& overallStyle, const wxString& overallAttributes,
        wxRichTextBibliographyFormatInterpreter* bi);

    /// Determine the character style name
    void DetermineStyling(wxXmlNode* child, const wxString& overallStyle, const wxString& overallAttributes, wxRichTextBibliographyFormatInterpreter* bi, wxString& characterStyleName, wxRichTextCharacterStyleDefinition** def);

    /// Does it contain HTML? Quick and dirty test
    bool ContainsHTML(const wxString& value);

    static bool DetectAndParseHTML(wxRichTextBuffer& buffer, const wxString& text);
};

#endif
    // _WX_RICHTEXTBIBREF_H_
