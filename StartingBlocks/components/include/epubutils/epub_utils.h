/////////////////////////////////////////////////////////////////////////////
// Name:        epub_utils.h
// Purpose:     Epub utilities
// Author:      Julian Smart
// Modified by:
// Created:     2008-11-18
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef _EPUB_UTILS_H_
#define _EPUB_UTILS_H_

#include "wx/dynarray.h"
#include "wx/variant.h"

#include "variantutils/variantutils.h"
#include "imageutils/imageblock.h"
#include "datautils/stringtable.h"
#include "xmlutils/xmlparser.h"

#include "epubutils/epub_property.h"

class ebFileLocations;
class wxProgressNotifier;
class ebBasicInfo;
class ebEpubOptions;
class ebElementTemplates;
class ebElementPtrArray;

/* Allow editing of multiple attributes and multiple instances of the same element type */
#define ebUSE_COMPLEX_ATTRIBUTES 1

#if ebUSE_COMPLEX_ATTRIBUTES

/*!
 * @class ebElementInstance
 * A single instance of an element: consists of attribute/value pairs
 */
class ebElementInstance
{
public:

    ebElementInstance() { Init(); }

    ebElementInstance(const ebElementInstance& inst) { Copy(inst); }

    void Init();
    void Clear() { m_attributes.Clear(); }

    void Copy(const ebElementInstance& inst);
    
    void operator=(const ebElementInstance& inst) { Init(); Copy(inst); }
    bool operator==(const ebElementInstance& inst) const;

    const wxVariant& operator[](size_t i) const { return GetAttribute(i); }
    wxVariant& operator[](size_t i) { return GetAttribute(i); }

    void SetAttributeValue(const wxString& name, const wxString& value, const wxArrayString& choices = wxArrayString());
    wxVariant GetAttributeValue(const wxString& name) const;
    wxString GetAttributeValueString(const wxString& name) const;

    size_t GetCount() const { return m_attributes.GetCount(); }
    const wxVariant& GetAttribute(size_t i) const { return m_attributes.GetProperty((int) i)->GetVariant(); }
    wxVariant& GetAttribute(size_t i) { return m_attributes.GetProperty((int) i)->GetVariant(); }

    void SetValue(const wxString& value) { SetAttributeValue(wxT("Value"), value); }
    wxString GetValue() const { return GetAttributeValue(wxT("Value")); }

    bool RemoveAttribute(size_t i);
    bool RemoveAttribute(const wxString& name);

    EpProperty* GetProperty(int i) const { return m_attributes.GetProperty(i); }

    wxVariant* FindAttribute(const wxString& name) const;
    wxVariant* FindOrCreateAttribute(const wxString& name);

    EpProperties& GetProperties() { return m_attributes; }
    const EpProperties& GetProperties() const { return m_attributes; }

protected:

    EpProperties    m_attributes;
};

WX_DECLARE_OBJARRAY(ebElementInstance, ebElementInstanceArray);

/*!
 * @class ebElement
 * A named element, with one or more instances
 */
class ebElement
{
public:

    ebElement(const wxString& name = wxEmptyString) { Init(); m_name = name; }

    ebElement(const ebElement& element) { Copy(element); }

    void Init();

    void operator=(const ebElement& element) { Copy(element); }
    bool operator==(const ebElement& element) const;

    /// Create at least one instance
    void InitializeInstances();

    /// Get default value (Value of first instance)
    wxString GetDefaultValue() const;

    /// Get all non-empty values
    wxArrayString GetValues() const;

    /// Get combined string value from all instances
    wxString GetCombinedValue(const wxString& separator = wxT(","), bool useAnd = true) const;

    /// Get the variant corresponding to the default value
    wxVariant* GetDefaultValueVariant();

    /// Set default value (Value of first instance)
    void SetDefaultValue(const wxString& value);

    /// Get the first attribute matching this name
    wxString GetAttributeValue(const wxString& name) const;

    /// Set the first instance's attribute
    void SetAttributeValue(const wxString& name, const wxString& value);

    /// Set all instances' attributes to the given value if the attribute is not found
    void SetAttributeValueIfNotFound(const wxString& name, const wxString& value);

    /// Rename the given attribute for all instances, if found
    void RenameAttributeName(const wxString& oldAttributeName, const wxString& newAttributeName);

    /// Remove the given attribute
    void RemoveAttribute(const wxString& attributeName);

    void Clear() { m_instances.Clear(); }

    void Copy(const ebElement& element);
    
    size_t GetCount() const { return m_instances.GetCount(); }
    const ebElementInstance& GetInstance(size_t i) const { return m_instances[i]; }
    ebElementInstance& GetInstance(size_t i) { return m_instances[i]; }

    void AddInstance(const ebElementInstance& instance);
    bool RemoveInstance(size_t i);

    /// Find an instance with an attribute matching the given value, e.g. id = "author1"
    ebElementInstance* FindInstance(const wxString& attrName, const wxString& attrValue) const;

    /// Find an instance from the given array
    static ebElementInstance* FindInstance(ebElementPtrArray& arr, const wxString& attrName, const wxString& attrValue, wxString* elementName = NULL);

    /// Actual element name
    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    /// Display name
    void SetDisplayName(const wxString& name) { m_displayName = name; }
    const wxString& GetDisplayName() const { return m_displayName; }

    bool IsEnabled() const { return m_enabled; }
    void Enable(bool enable) { m_enabled = enable; }

    bool IsEmpty() const { return m_instances.GetCount() == 0 || GetDefaultValue().IsEmpty(); }

    /// Generate XML for this element
    wxString GenerateXML(const wxString& indent, const wxString& defaultValue = wxEmptyString, ebBasicInfo* info = NULL, ebEpubOptions* options = NULL) const;

    /// Convert Epub 3 property/Value syntax to Epub 2 name/content syntax
    ebElement ConvertEpub3ToEpub2() const;

protected:

    ebElementInstanceArray  m_instances;    // always has at least Value
    wxString                m_name;         // actual element name
    wxString                m_displayName;  // display name
    bool                    m_enabled;
};

WX_DEFINE_ARRAY_PTR(ebElement*, ebElementPtrArray);

WX_DECLARE_OBJARRAY(ebElement, ebElementArray);

#endif
    // ebUSE_COMPLEX_ATTRIBUTES


/*!
   @class ebBasicInfo
 * Basic information about a book
 */

class ebBasicInfo: public wxObject
{
public:
    ebBasicInfo();
    ebBasicInfo(const ebBasicInfo& info) { Copy(info); }

    void Copy(const ebBasicInfo& info);
    void CopyExceptCustomMetadata(const ebBasicInfo& info);
    void CopyOnlyCustomMetadata(const ebBasicInfo& info);
    void operator=(const ebBasicInfo& info) { Copy(info); }
    bool operator==(const ebBasicInfo& info) const;

    virtual bool Load(wxInputStream& stream);
    virtual bool Save(wxOutputStream& stream);

    /// Check custom metadata is only accessibility data
    bool CheckCustomMetadataIsOnlyAccessibility() const;

    /// Check for presence of the given accessibility metadata
    bool HasAccessibilityAttribute(const wxString& attrName) const;

    /// Check for presence of all of the required accessibility metadata
    bool HasStandardAccessibilityAttributes() const;

    /// Get all elements
#if ebUSE_COMPLEX_ATTRIBUTES
    bool GetElements(ebElementPtrArray& elements);
#endif

#if ebUSE_COMPLEX_ATTRIBUTES
    /// Read an element
    bool ReadElement(ebElement& element, wxInputStream& stream, wxDataInputStream& dataStream);

    /// Writes an element
    bool WriteElement(const ebElement& element, wxOutputStream& stream, wxDataOutputStream& dataStream);
#endif

#if ebUSE_COMPLEX_ATTRIBUTES
    bool DoReadElement(ebElement& value, const wxString& name, const wxVariant& attr, wxInputStream& stream, wxDataInputStream& dataStream);
    bool DoWriteElement(const ebElement& value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream);
#else
    bool DoReadElement(wxString& value, const wxString& name, const wxVariant& attr, wxInputStream& stream, wxDataInputStream& dataStream);
    bool DoWriteElement(const wxString& value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream);
#endif

    /// Replace keywords if there's a string table
    wxString ReplaceKeywords(const wxString& str) const;

    wxStringTable* GetStringTable() const { return m_stringTable; }
    void SetStringTable(wxStringTable* table) { m_stringTable = table; }

    wxString GetAuthor() const;
    void SetAuthor(const wxString& author, bool clear = false);

    wxString GetTitle() const;
    void SetTitle(const wxString& value, bool clear = false);

    wxString GetId() const;
    void SetId(const wxString& value, bool clear = false);

    wxString GetPublisher() const;
    void SetPublisher(const wxString& value, bool clear = false);

    wxString GetLanguage() const;
    void SetLanguage(const wxString& value, bool clear = false);

    wxString GetDescription() const;
    void SetDescription(const wxString& value, bool clear = false);

    wxString GetContributors() const;
    void SetContributors(const wxString& value, bool clear = false);

    wxString GetUrl() const;
    void SetUrl(const wxString& value, bool clear = false);

    wxString GetSubject() const;
    void SetSubject(const wxString& value, bool clear = false);

    wxString GetDate() const;
    void SetDate(const wxString& value, bool clear = false);

    wxString GetRights() const;
    void SetRights(const wxString& value, bool clear = false);

    wxString GetCoverage() const;
    void SetCoverage(const wxString& value, bool clear = false);

    wxString GetFormat() const;
    void SetFormat(const wxString& value, bool clear = false);

    wxString GetType() const;
    void SetType(const wxString& value, bool clear = false);

    wxString GetSource() const;
    void SetSource(const wxString& value, bool clear = false);

    wxString GetRelation() const;
    void SetRelation(const wxString& value, bool clear = false);

    // New 2018-06-17
    wxString GetSeries() const;
    void SetSeries(const wxString& value, bool clear = false);

    wxString GetSeriesIndex() const;
    void SetSeriesIndex(const wxString& value, bool clear = false);

    const ebElementArray& GetCustomMetaData() const { return m_customMetaData; }
    ebElementArray& GetCustomMetaData() { return m_customMetaData; }
    void SetCustomMetaData(const ebElementArray& metaData) { m_customMetaData = metaData; }

    /// Find metadata from the custom metadata by tag, e.g. "meta"
    ebElement* FindMetadata(const wxString& tag) const;

    /// Delete metadata from the custom metadata by tag, e.g. "meta"
    bool DeleteMetadata(const wxString& tag);

    // Generic API for getting elements
    size_t GetElementCount() const;
    ebElement* GetElement(size_t i);

#if ebUSE_COMPLEX_ATTRIBUTES
    ebElement       m_title;
    ebElement       m_id;
    ebElement       m_language;
    ebElement       m_author;
    ebElement       m_contributors;
    ebElement       m_publisher;
    ebElement       m_url;
    ebElement       m_subject;
    ebElement       m_description;
    ebElement       m_date;
    ebElement       m_rights;
    ebElement       m_coverage;
    ebElement       m_type;
    ebElement       m_format;
    ebElement       m_source;
    ebElement       m_relation;

    // New 2018-06-17
    ebElement       m_series;
    ebElement       m_seriesIndex;

    ebElementArray  m_customMetaData;
#else
    wxString        m_title;
    wxString        m_id;
    wxString        m_language;
    wxString        m_author;
    wxString        m_contributors;
    wxString        m_publisher;
    wxString        m_url;
    wxString        m_subject;
    wxString        m_description;
    wxString        m_date;
    wxString        m_rights;
    wxString        m_coverage;
    wxString        m_type;
    wxString        m_format;
    wxString        m_source;
    wxString        m_relation;
    wxString        m_series;
    wxString        m_seriesIndex;
#endif

    wxStringTable*  m_stringTable;
};

/*!
    @class ebNavMapItem
    
      Represents a user-defined nav map item (if not generating from HTML files)
      TODO: must make sure that we never jump by more than 1 from the last level.
      So may need to preprocess the nav map somehow to add further items.
 */

class ebNavMapItem: public wxObject
{
DECLARE_DYNAMIC_CLASS(ebNavMapItem)

public:
 
    ebNavMapItem(int level, const wxString& title, const wxString& source, const wxString& id = wxEmptyString)
    { Init(); m_title = title; m_source = source; m_level = level; m_id = id; }

    ebNavMapItem() { Init(); }
    ebNavMapItem(const ebNavMapItem& item) { Init(); Copy(item); }

    void Copy(const ebNavMapItem& item);
    void Init();
    void operator=(const ebNavMapItem& item) { Copy(item); }
    bool operator==(const ebNavMapItem& item) const;

    wxString        m_title;
    wxString        m_id; // if empty, use generated ids
    wxString        m_source; // the URL/anchor, consisting of filename and optional #label
    wxString        m_matchedStyle; // the style against which this heading matched, in case we need this info
    int             m_level;

    bool            m_showInTOC; // Show in generated TOC
    bool            m_showInNavMap; // Show in navmap in NCX
};

WX_DECLARE_OBJARRAY(ebNavMapItem, ebNavMapItemArray);

/*!
    @class ebNavMap
    
      Represents a user-defined nav map (if not generating from HTML files)
 */

class ebNavMap: public wxObject
{
DECLARE_DYNAMIC_CLASS(ebNavMap)

public:
 
    ebNavMap() { Init(); }
    ebNavMap(const ebNavMap& map) { Init(); Copy(map); }
    ~ebNavMap() {}

    void Copy(const ebNavMap& map);
    void Clear() { m_items.Clear(); }
    void Init();
    void Sort();
    int CmpItems(ebNavMapItem** item1, ebNavMapItem** item2);
    void operator=(const ebNavMap& map) { Copy(map); }
    bool operator==(const ebNavMap& map) const;

    const ebNavMapItemArray& GetItems() const { return m_items; }
    ebNavMapItemArray& GetItems() { return m_items; }

    // An identifier, for Epub 3 tocs
    const wxString& GetId() const { return m_id; }
    void SetId(const wxString& id) { m_id = id; }

    // A type, for Epub 3 tocs
    const wxString& GetType() const { return m_type; }
    void SetType(const wxString& type) { m_type = type; }

    // A title, if specified by an Epub 3 NavMap
    const wxString& GetTitle() const { return m_title; }
    void SetTitle(const wxString& title) { m_title = title; }

    bool IsEmpty() const { return m_items.GetCount() == 0; }

    bool Load(wxInputStream& stream);
    bool Save(wxOutputStream& stream);

protected:
    ebNavMapItemArray   m_items;
    wxString            m_id;
    wxString            m_type;
    wxString            m_title;
};

// A bunch of navmaps, for example in an Epub 3 file
WX_DECLARE_OBJARRAY(ebNavMap, ebNavMapArray);

/*!
    @class ebPageMap
    
    Represents a user-defined page map
 */

class ebPageMap: public wxObject
{
DECLARE_DYNAMIC_CLASS(ebPageMap)
public:
 
    ebPageMap() { Init(); }
    ebPageMap(const ebPageMap& map) { Init(); Copy(map); }
    ~ebPageMap() {}

    void Copy(const ebPageMap& map);
    void Clear() { m_targets.Clear(); m_names.Clear(); }
    void Init();
    void operator=(const ebPageMap& map) { Copy(map); }
    bool operator==(const ebPageMap& map) const;

    const wxArrayString& GetNames() const { return m_names; }
    wxArrayString& GetNames() { return m_names; }

    const wxArrayString& GetTargets() const { return m_targets; }
    wxArrayString& GetTargets() { return m_targets; }

    wxString GetName(size_t i) { return m_names[i]; }
    wxString GetTarget(size_t i) { return m_targets[i]; }

    void Add(const wxString& name, const wxString& target) { m_names.Add(name); m_targets.Add(target); }

    bool IsEmpty() const { return m_names.GetCount() == 0; }

    size_t GetCount() const { return m_names.GetCount(); }

protected:
    wxArrayString   m_names;
    wxArrayString   m_targets;
};

/*!
 * @class ebPubOptions
 
   Epub generation options
 */

class ebEpubOptions: public wxObject
{
public:
    ebEpubOptions() { Init(); }
    ebEpubOptions(const ebEpubOptions& options) { Copy(options); }

    void Init();
    void Copy(const ebEpubOptions& options);
    void operator=(const ebEpubOptions& options) { Copy(options); }
    bool operator==(const ebEpubOptions& options) const;

    /// Returns the major Epub version, e.g. 2 or 3.
    int GetMajorEpubVersion() const;

    /// Returns the major DTB version, e.g. 2 or 3.
    int GetMajorDTBVersion() const;

    /// Is this a DTB book?
    bool IsDTB() const { return !m_dtbVersion.IsEmpty(); }

    bool Write(wxOutputStream& stream);
    bool Read(wxInputStream& stream);

    bool            m_generateEpub;

    // Generate Kindle internal syntax
    bool            m_kindleFormat;
    // Generate a .mobi file
    bool            m_generateMobiPocket;
    bool            m_generateEpubForMobiPocket; // If epub not specified, generate temporary Epub file
    bool            m_useCalibreConvert;

    bool            m_generateTitlePage; // not currently used; may be used if we eventually allow
                                         // the user to add title, author etc.
    bool            m_generateTOC;
    bool            m_generateGuide;
    bool            m_generateCoverPage;
    bool            m_generateNCX;
    bool            m_generateNavTOC; // Epub 3 navtoc.xhtml
    bool            m_generateCSS;
    bool            m_expandCoverImage;
    bool            m_allowHtmlInText;
    bool            m_takeTitleFromFirstLine;
    bool            m_includeCoverInNavMap;
    bool            m_excludeCoverFromReadingOrder;
    wxString        m_coverAltText;
    bool            m_useRTL;
    bool            m_useRTLPageProgression;
    bool            m_useDiv; // use div instead of p for generated paragraphs
    wxString        m_xmlLanguage; // To be output to XML head
    bool            m_outputXMLDirective; // whether directive should be output
    wxString        m_importEncoding; // For text files
    wxString        m_exportEncoding;
    bool            m_useRelativeDimensions; // Use em in styles where possible
    double          m_emMMScaleFactor; // mm to em scale factor
    double          m_emPointScaleFactor; // pt to em scale factor

    /// Custom PPI to use for pixel conversion
    int             m_customPPI;
    bool            m_useCustomPPI;

    wxString        m_htmlFileExtension;

    /// CSS options
    int             m_firstLineIndent; // in mm
    int             m_paragraphSpacing; // in pt

    /// iBooks options
    bool            m_iBooks;
    bool            m_iBooksGenerateDisplayOptions;
    bool            m_iBooksSpecifiedFonts;
    bool            m_fixedLayout;
    bool            m_fixedAndReflowableLayout;

    /// Page number options
    bool            m_generateAdobePageMap;
    bool            m_generatePageList; // NCX/nav list

    int             m_compressionLevel;

    wxString        m_normalParaClass;
    wxString        m_firstParaClass;
    wxString        m_sectionTitleClass;
    wxString        m_classesPrecedingFirstPara;
    wxString        m_tocHeadingClass;
    int             m_tocHeadingLevel;
    wxString        m_tocEntryClass;
    wxString        m_viewportContent; // viewport meta tag
    wxString        m_coverBackgroundColour;

    // E.g. 2 or 3. As string, in case we want to have e.g. 3.0.1, or iBooks whatever.
    wxString        m_epubVersion;

    // -1 for undefined/use Epub version, 0 for simple HTML (no CSS), 2 for simple + CSS, etc.
    int             m_htmlVersion;

    // DAISY DTB version, e.g. 3
    wxString        m_dtbVersion;

    // Whether to use XHTML or regular HTML
    //bool            m_useXHTML;

    // XHTML namespace (xmlns, xmlns:epub attribubute)
    wxString        m_namespace;

    // Epub package prefix (like a namespace)
    wxString        m_epubPackagePrefix;

    // Epub metadata namespaces
    wxString        m_epubMetadataNamespaces;

    // Orientation lock - can be portrait, landscape, empty (or "(none)")
    wxString        m_orientationLock;

    // Extra metadata for the OPF file
    wxString        m_extraMetadata;

    // Extra metadata as a comment for the OPF file, e.g. creator, date created, etc.
    wxString        m_extraMetadataComment;

    // Fixed layout width and height. Represented as strings for future compatibility
    // in case non-pixel dimensions are allowed.
    // For KF8, this is the original-resolution meta content.
    wxString        m_fixedWidth;
    wxString        m_fixedHeight;

    // The pixel size of the cover, to use for viewport in fixed layout Epubs
    wxSize          m_coverSize;

    // Book type (KF8) - children, comic
    wxString        m_bookType;

    // Optional custom HTML for the cover
    wxString        m_coverHTML;
    
    // Optional img style specification for the cover
    wxString        m_coverImageStyle;

    // Whether to specify KF8 region magnification
    bool            m_regionMagnification;

    // Optional HTML navigation header for cover
    wxString        m_coverHeader;

    // Optional HTML navigation footer for cover
    wxString        m_coverFooter;

    // Whether to synthesize spreads for whole book:
    // Default (use individual page settings)
    // None (no spreads)
    // Landscape (pages are shown joined in landscape orientation only)
    // Portrait (pages are shown joined in landscape orientation only)
    // Both (pages are shown joined in both orientations)
    wxString        m_synthesizeSpreads;
    
    // Pages per spread
    wxString        m_pagesPerSpread;

    // If true, writes any page image using background-image
    bool            m_writeImageAsBackground;

    // iBooks only: open to a full-page spread
    bool            m_openToSpread;

    // iBooks only: simulate crease in spread
    bool            m_showBinding;

    // Epub 3: narration highlighting class
    wxString        m_narrationHighlightingClass;

    // Locale to give to Kindlegen, if any
    wxString        m_kindlegenLocale;

    // Bookmark to use for NavMap links. One bookmark for all, e.g. auto_bookmark_toc_top,
    // except for generated TOC which will use tableofcontents.
    wxString        m_navMapTopBookmark;

    /// Obfuscation: empty, (none), or IDPF
    wxString        m_fontObfuscation;
};

/*!
 * @class ebHtmlFile
 
   HTML content file storage
 */

class ebHtmlFile: public wxObject
{
public:
    ebHtmlFile() { Init(); }
    ebHtmlFile(const wxString& location) { Init(); m_fileLocation = location; }
    ebHtmlFile(const ebHtmlFile& f) { Copy(f); }

    void Init();
    void Copy(const ebHtmlFile& f);
    void operator=(const ebHtmlFile& f) { Copy(f); }
    bool operator==(const ebHtmlFile& f) const;

    /// Is this a valid file?
    bool IsValidFile() const { return !m_fileLocation.IsEmpty(); }

    /// Is this an HTML file? If not, we assume it's a plain text file.
    bool IsHtmlFile() const;

    /// Is this a plain text file (extension txt)?
    bool IsTextFile() const;

    /// Is this an image file?
    bool IsImageFile() const;

    /// Is this an XPGT file?
    bool IsXPGTFile() const;

    /// Return an absolute HTML file, even if it's a text file.
    wxString GetAbsoluteHtmlFile(const ebFileLocations& locations, const ebEpubOptions& options) const;

    /// Return an absolute file
    wxString GetAbsoluteFile(const ebFileLocations& locations) const;

    /// Return a relative HTML file, even if it's a text file.
    wxString GetRelativeHtmlFile(const ebFileLocations& locations, const ebEpubOptions& options) const;

    /// Return a relative file
    wxString GetRelativeFile(const ebFileLocations& locations) const;

    /// Get the anchor
    const wxString& GetAnchor() const { return m_anchor; }

    // Set the anchor
    void SetAnchor(const wxString& anchor) { m_anchor = anchor; }

    /// Get the media (MIME) type
    const wxString& GetMediaType() const { return m_mediaType; }

    // Set the media (MIME) type
    void SetMediaType(const wxString& mediaType) { m_mediaType = mediaType; }

    /// Get the media overlay file
    const wxString& GetMediaOverlay() const { return m_mediaOverlay; }

    // Set the media overlay file
    void SetMediaOverlay(const wxString& mediaOverlay) { m_mediaOverlay = mediaOverlay; }

    /// Get the media overlay duration
    double GetMediaOverlayDuration() const { return m_mediaOverlayDuration; }

    // Set the media overlay file duration
    void SetMediaOverlayDuration(double mediaOverlayDuration) { m_mediaOverlayDuration = mediaOverlayDuration; }

    // Is external (remote) resource
    void SetExternal(bool b) { m_external = b; }
    bool GetExternal() const { return m_external; }

    wxString        m_fileLocation;
    wxString        m_guideType;
    wxString        m_manifestProperties; // for Epub 3, e.g. nav
    wxString        m_tocTitle;
    wxString        m_anchor; // Anchor within page
    wxString        m_mediaType;
    wxString        m_properties; // properties in spine espec. KF8
    wxString        m_mediaOverlay; // A reference to a media overlay file for this file
    wxString        m_id; // Id in manifest - generated if not present
    double          m_mediaOverlayDuration;
    bool            m_showInTOC; // Show in generated TOC
    bool            m_showInNavMap; // Show in navmap in NCX
    bool            m_includeInSpine; // linear = yes/no
    bool            m_scripted; // Contains code
    bool            m_usesSVG; // Contains inline SVG
    bool            m_usesMathML; // Contains MathML
    bool            m_usesRemoteResources; // Contains external references
    bool            m_fixedLayout;
    bool            m_external; // is an external (remote) resource
    int             m_level;
    bool            m_encrypted;
};

WX_DECLARE_OBJARRAY(ebHtmlFile, ebHtmlFileArray);

/*!
 * @class ebFileLocations
 
   File locations
 */

class ebFileLocations: public wxObject
{
public:
    ebFileLocations();
    ebFileLocations(const ebFileLocations& info) { Copy(info); }

    void Copy(const ebFileLocations& info, bool exceptHtmlFiles = false);
    void operator=(const ebFileLocations& info) { Copy(info); }
    bool operator==(const ebFileLocations& info) const;

    wxString GetAbsoluteLocation(const wxString& path) const;

    /// Find the index of the HTML filename
    int FindHtmlFileByFilename(const wxString& filename, const ebEpubOptions& options);

    /// Find the index of the filename
    int FindFileByFilename(const wxString& filename, bool useRawLocation = false);

    const ebHtmlFileArray& GetHtmlFiles() const { return m_htmlFiles; }
    ebHtmlFileArray& GetHtmlFiles() { return m_htmlFiles; }

    wxString        m_projectFolder;
    wxString        m_workingFolder;
    wxString        m_contentSubfolder; // subfolder such as OPS
    wxString        m_destinationFile;  // The .epub
    wxString        m_cssFile;          // Source for custom CSS file
    wxString        m_coverImageFile;   // Source for cover image file
    wxString        m_opfFile;          // The name of the OPT file, default content.opf
    ebHtmlFileArray m_htmlFiles;        // HTML content files
};

/*!
    @class ebGeneratedContentInfo
 
    Generated content information. This information isn't yet stored
    in a document (there's no place to edit it) but the class centralises the
    specification of this information.
 */

class ebGeneratedContentInfo: public wxObject
{
public:
    ebGeneratedContentInfo(const ebEpubOptions& options) { Init(options); }
    ebGeneratedContentInfo(const ebGeneratedContentInfo& content) { Copy(content); }

    void Init(const ebEpubOptions& options);
    void Copy(const ebGeneratedContentInfo& content);
    void operator=(const ebGeneratedContentInfo& content) { Copy(content); }

    wxString    m_tocFilename;
    wxString    m_tocTitle;

    wxString    m_coverPageFilename;
    wxString    m_coverPageTitle;

    wxString    m_titlePageFilename;
    wxString    m_titlePageTitle;

    wxString    m_pageMapFilename;
};


/*!
@class ebEpubGenerator

 * .epub generator
 */

#define ebEPUB_OUTPUT_ERRORS_ONLY           0
#define ebEPUB_OUTPUT_ERRORS_AND_WARNINGS   1
#define ebEPUB_OUTPUT_VERBOSE               2

class ebEpubGenerator: public wxObject
{
public:

    enum { GenerationError_Unknown, GenerationError_Success, GenerationError_MobiCreationFailed };

    ebEpubGenerator() { Init(); }
    ebEpubGenerator(const ebEpubGenerator& gen) { Copy(gen); }
    ebEpubGenerator(const ebBasicInfo& info, const ebFileLocations& locations, const ebEpubOptions& options)
    { Init(); m_basicInfo = info; m_locations = locations; m_options = options; }

    void Init();
    void operator=(const ebEpubGenerator& gen) { Copy(gen); }
    void Copy(const ebEpubGenerator& gen);

    ebFileLocations& GetFileLocations() { return m_locations; }
    const ebFileLocations& GetFileLocations() const { return m_locations; }
    void SetFileLocations(const ebFileLocations& locations) { m_locations = locations; }

    ebBasicInfo& GetBasicInfo() { return m_basicInfo; }
    const ebBasicInfo& GetBasicInfo() const { return m_basicInfo; }
    void SetBasicInfo(const ebBasicInfo& options) { m_basicInfo = options; }

    ebEpubOptions& GetOptions() { return m_options; }
    const ebEpubOptions& GetOptions() const { return m_options; }
    void SetOptions(const ebEpubOptions& options) { m_options = options; }

    // Gets the Epub filename, either the one specified generating Epub also,
    // or a temporary one based on the Mobi name.
    wxString GetEpubForMobipocketFilename() const;
    
    const ebNavMap& GetNavMap() const { return m_navMap; }
    ebNavMap& GetNavMap() { return m_navMap; }
    void SetNavMap(const ebNavMap& map) { m_navMap = map; }

    // For Epub 3 (parsing only at present)
    const ebNavMapArray& GetExtraNavMaps() const { return m_extraNavMaps; }
    void SetExtraNavMaps(const ebNavMapArray& maps) { m_extraNavMaps = maps; }

    const ebPageMap& GetPageMap() const { return m_pageMap; }
    ebPageMap& GetPageMap() { return m_pageMap; }
    void SetPageMap(const ebPageMap& map) { m_pageMap = map; }

    const wxString& GetMobigenCommand() const { return m_mobigenCommand; }
    wxString& GetMobigenCommand() { return m_mobigenCommand; }
    void SetMobigenCommand(const wxString& cmd) { m_mobigenCommand = cmd; }

    const wxString& GetCalibreConvertCommand() const { return m_calibreConvertCommand; }
    wxString& GetCalibreConvertCommand() { return m_calibreConvertCommand; }
    void SetCalibreConvertCommand(const wxString& cmd) { m_calibreConvertCommand = cmd; }

    /// Set verbosity
    void SetVerbosity(int level) { m_verbosity = level; }
    int GetVerbosity() const { return m_verbosity; }

    /// Generate the .epub
    bool GenerateEpub();

    /// Get log
    const wxString& GetLog() const { return m_log; }

    /// Get verbose log (all info, not selected info)
    const wxString& GetVerboseLog() const { return m_verboseLog; }

    /// Helper function
    bool DoGenerate();

    /// Write a log string
    void Log(const wxString& msg, int minLevel = ebEPUB_OUTPUT_ERRORS_ONLY);

    /// Clear log
    void ClearLog() { m_log = wxEmptyString; }

    /// Write a verbose log string
    void LogVerbose(const wxString& msg);

    /// Clear verbose log
    void ClearVerboseLog() { m_verboseLog = wxEmptyString; }

    /// Clear all
    void Clear();

    /// Do initial checks
    bool InitialChecks();

    /// Create MIME type file mimetype
    bool CreateMimeTypeFile();

    /// Create container file container.xml
    bool CreateContainerFile();

    /// Create content.opf
    bool CreateContentFile();

    /// Create encryption.xml
    bool CreateEncryptionFile();

    /// Create NCX table of contents
    bool CreateNCXFile();

    /// Create the Epub 3 ToC file
    bool CreateNavFile();

    /// Create the Adobe page map file for Epub 2
    bool CreateAdobePageMapFile();

    /// Helper for CreateNavFile
    bool GenerateNavMapList(ebNavMap* navMap, int& id, wxTextOutputStream& textStream, bool landmarks);

    /// Create HTML table of contents
    bool CreateHTMLTOCFile();

    /// Create title page file
    bool CreateTitlePageFile();

    /// Create cover page
    bool CreateCoverPageFile();

    /// Create CSS
    bool CreateCSSFile();

    /// Create com.apple.ibooks.display-options.xml file
    bool CreateIbooksDisplayOptionsFile();

    /// Create content HTML files, or just add to array of archive files
    bool CreateHtmlFiles(bool noCopy = false);

    /// Copy image files
    // Obsolete
    // bool CopyImageFiles();

    /// Get all image files in the project folder
    // Obsolete
    // bool GetImageFiles();

    /// Copy other files that might be relevant
    // Obsolete
    bool CopyOtherFiles();

    /// Create epub file
    bool CreateEpubFile();

    /// Create MobiPocket file
    bool CreateMobiPocketFile();

    /// Get the location to place content HTML files etc. in
    wxString GetContentFolder() const;

    /// Get the cover page filename (without the path)
    wxString GetCoverPageFilename() const;

    /// Append paths
    wxString AppendPaths(const wxString& path1, const wxString& path2) const;

    /// Create a zip file from actual filenames and corresponding archive names.
    bool CreateZipArchive(const wxString& zipArchiveName, const wxArrayString& filenames, const wxArrayString& archiveNames, int compressionLevel);

    /// Save all files that are actually plain text files as HTML
    bool ConvertTextFilesToHTML(int flags, wxMBConv& conv);

    // Get the number of files to be converted
    int GetNumberOfTextFilesToBeConverted() const;

    // Count the number of guide types in files referenced by the nav map, so we can
    // decide whether to output a landmarks toc
    int GetGuideTypeCount(ebNavMap* navMap);

    /// Can we generate a cover page?
    bool CanGenerateCoverPage() const;

    /// Convert from existing e-book, copying files to the project folder
    bool ConvertFromExistingEbook(const wxString& ebookFilename, const wxString& utilityDir, wxArrayString& msgs);

    /// Convert from an archive of images
    bool ConvertFromCBZ(const wxString& ebookFilename, const wxString& utilityDir, wxArrayString& msgs);

    /// Create a ComicInfo XML file
    bool CreateComicInfoXML(const wxString& xmlFilename);

    /// Convert from a textpack (zip of Markdown files)
    bool ConvertFromTextPack(const wxString& ebookFilename, const wxString& utilityDir, wxArrayString& msgs);

    /// Set/get string table to use
    void SetStringTable(wxStringTable* table) { m_stringTable = table; }
    wxStringTable* GetStringTable() const { return m_stringTable; }

    /// Get a string from the string table, or return itself
    wxString GetStringFromTable(const wxString& name) const;

    /// Get a pointer to the progress dialog, if any
    wxProgressNotifier* GetProgressDialog() const { return m_progressDialog; }

    /// Set a pointer to the progress dialog, if any
    void SetProgressDialog(wxProgressNotifier* dialog) { m_progressDialog = dialog; }

    /// Get the current progress step for displaying progress
    int GetCurrentProgressStep() const { return m_currentProgressStep; }

    /// Set the current progress step for displaying progress
    void SetCurrentProgressStep(int progressStep) { m_currentProgressStep = progressStep; }

    /// Get heading size (h1, h2...) for text file converted to HTML
    static int GetTextHeadingSize() ;

    /// Get heading string, e.g. h1
    static wxString GetHeadingString(int size);

    /// Find the HTML file for the given guide type
    static ebHtmlFile* GetFileForGuideType(ebFileLocations& locations, const wxString& guideType);

    /// Write HTML head
    static bool WriteHTMLHead(wxTextOutputStream& textStream, const wxString& title, const wxString& cssFilename = wxEmptyString, int flags = 0, ebEpubOptions* options = NULL, wxString* extraCSS = NULL,
        wxString* viewportContent = NULL);

    /// Convert from a text file to an HTML file

    // Always skip the first line
    #define ebHTML_CONVERSION_FIRST_LINE_IS_TITLE   0x01
    // Skip the first line if it's identical to the title passed in
    #define ebHTML_SKIP_FIRST_LINE_IF_TITLE         0x02
    #define ebHTML_CONVERSION_ALLOW_HTML_IN_TEXT    0x04
    #define ebHTML_CONVERSION_RTL                   0x08

    static bool ConvertFromTextToHTML(const wxString& textFile, const wxString& htmlFile, wxString& title, const wxString& cssFile, ebEpubOptions& options, int flags = ebHTML_CONVERSION_FIRST_LINE_IS_TITLE, wxMBConv& conv = wxConvUTF8);

    /// Get the title from the first line of the file
    static bool GetTextFileTitle(const wxString& textFile, wxString& title, wxMBConv& conv);

    /// Indent string according to level
    static wxString IndentString(const wxString& str, int level, int spacesPerLevel = 4);

    /// Copy with creation of directories if necessary
    static bool CopyFileWithDirCreation(const wxString& file1, const wxString& file2);

    /// Get all files under the given directory, excluding another dir, matching the given extensions.
    /// Pass extensions as ";ext1;ext2;"
    static bool GetFilesUnder(wxArrayString& files, const wxString& dir, const wxString& excludingDir, const wxString& exts, bool recurse = true);
    static bool GetFilesUnder(wxArrayString& files, const wxString& topDir, const wxString& dir, const wxString& excludingDir, const wxString& exts, bool recurse = true);

    /// Make suitable id from filename
    static wxString MakeIdFromFilename(const wxString& filename, const wxString& guideType = wxEmptyString);

    /// Add standard instances and attributes for creator
    static void AddCreatorAttributes(ebElement& element, bool onlyResetChoices = false);

    /// Add standard instances and attributes for contributor
    static void AddContributorAttributes(ebElement& element, bool onlyResetChoices = false);

    /// Add standard instances and attributes for identifier
    static void AddIdentifierAttributes(ebElement& element, bool onlyResetChoices = false);

    /// Add standard instances and attributes for publisher
    static void AddPublisherAttributes(ebElement& element, bool onlyResetChoices = false);

    /// Add standard instances and attributes for date
    static void AddDateAttributes(ebElement& element, bool onlyResetChoices = false);

    /// Add standard instances and attributes for language
    static void AddLanguageAttributes(ebElement& element, bool onlyResetChoices = false);

    /// If the URL has an anchor, make sure the anchor is valid for XHTML
    static wxString MakeURLAnchorValid(const wxString& url);

    /// For Epub 3, make sure the identifier has the correct syntax.
    static bool FixIdentifierURN(ebElement& id);

    /// Create a time string from a value in seconds
    static wxString CreateTimeString(double seconds);

    /// Initialize guide type arrays
    static void InitializeGuideTypes();

    /// Clean up guide type arrays
    static void ClearGuideTypes();

    /// Epub 2 guide types
    static const wxArrayString& GetValidGuideTypesEpub2() { return m_validGuideTypesEpub2; }

    /// Epub 3 guide types
    static const wxArrayString& GetValidGuideTypesEpub3() { return m_validGuideTypesEpub3; }

    /// Mapping between Epub 2 and Epub 3 guide types
    static const wxArrayString& GetEpubGuideTypesMapping2() { return m_epubGuideTypesMapping2; }
    static const wxArrayString& GetEpubGuideTypesMapping3() { return m_epubGuideTypesMapping3; }

    /// Get a valid guide type given an input and target Epub version
    static wxString GetValidEpubGuideType(const wxString& inputGuide, int epubVersion);

    /// Add Epub 2 guide type
    static void AddGuideTypeEpub2(const wxString& guideType) { m_validGuideTypesEpub2.Add(guideType); }

    /// Add Epub 3 guide type
    static void AddGuideTypeEpub3(const wxString& guideType) { m_validGuideTypesEpub3.Add(guideType); }

    /// Add a mapping between Epub versions
    static void AddEpubGuideTypeMapping(const wxString& epub2, const wxString& epub3);

    /// Map from epub:type to ARIA role
    static wxString EpubTypeToARIARole(const wxString& epubType);

    /// Get all ARIA roles
    static wxArrayString GetARIARoles();

    /// Create an optional ARIA attribute string for the Epub type, if an equivalent exists,
    /// with a space after.
    static wxString ARIARoleAttributeForEpubType(const wxString& epubType, bool spaceBefore = true);

    /// Make a file-as Surname, Forenames string out of an author name
    static wxString MakeFileAs(const wxString& name);

    /// Make a suitable command for executing
    static wxString MakeExecutableCommand(const wxString& cmd);

    /// Get an error code. Currently only for Mobi creation success/failure.
    int GetErrorCode() const { return m_errorCode; }
    void SetErrorCode(int code) { m_errorCode = code; }

    /// Create an obfuscation key from an id
    static wxString CreateObfuscationKey(const wxString& id);
    static wxString CreateObfuscationKey(const wxArrayString& ids);

    /// Obfuscate a font
    static bool ObfuscateFont(const wxString& sourceFont, const wxString& destFont, const wxString& key);

private:
    ebFileLocations m_locations;
    ebBasicInfo     m_basicInfo;
    ebEpubOptions   m_options;
    ebNavMap        m_navMap;
    ebNavMapArray   m_extraNavMaps; // For Epub 3 (parsing only at present)
    ebPageMap       m_pageMap;

    wxString        m_log;
    wxString        m_verboseLog;
    int             m_verbosity;
    int             m_errorCode;
    
    wxArrayString   m_relativeZipFiles;
    wxArrayString   m_absoluteZipFiles;

    //wxArrayString   m_imageFiles;

    wxString        m_mobigenCommand;
    wxString        m_calibreConvertCommand;
    wxStringTable*  m_stringTable;

    wxProgressNotifier* m_progressDialog;
    int             m_currentProgressStep;

    static wxArrayString    m_validGuideTypesEpub2;
    static wxArrayString    m_validGuideTypesEpub3;
    // Mapping between Epub 2 and Epub 3 guide types
    static wxArrayString    m_epubGuideTypesMapping2;
    static wxArrayString    m_epubGuideTypesMapping3;
};

/*!
    @class ebEpubParser

 * .epub parser
 */

class wxXmlNode;

class ebEpubParser: public wxXMLParser
{
public:

    ebEpubParser() { Init(); }
    void Init();

    /// Reads the basic information about a book
    bool ReadBasicInfo(const wxString& filename, ebEpubGenerator& generator, wxString& coverImageZipName);

    /// Reads advanced information about a book, including file names
    bool ReadAdvancedInfo(const wxString& filename, ebEpubGenerator& generator, wxString& opfLocation, wxString& coverImageFilename, wxString& coverPageFilename);

    /// Reads the OPF information
    //bool ReadOPF(wxInputStream& stream, ebBasicInfo& info, ebFileLocations& locations, wxString& coverImageFilename, wxString& coverPageFilename);
    //bool ReadOPF(const wxString& filename, ebBasicInfo& info, ebFileLocations& locations, wxString& coverImageFilename, wxString& coverPageFilename);
    bool ReadOPF(wxInputStream& stream, ebEpubGenerator& generator, wxString& coverImageFilename, wxString& coverPageFilename);
    bool ReadOPF(const wxString& filename, ebEpubGenerator& generator, wxString& coverImageFilename, wxString& coverPageFilename);

#if 0
    /// Reads the NCX information
    bool ReadNCX(wxInputStream& filename, ebBasicInfo& info, ebFileLocations& locations);
    bool ReadNCX(const wxString& filename, ebBasicInfo& info, ebFileLocations& locations);
    bool ReadNCXContent(wxXmlNode* node, ebBasicInfo& info, ebFileLocations& locations, int level, wxArrayString& seenFiles);
#endif

    /// New version that reads directly to a NavMap instead of to file locations
    bool ReadNCX(const wxString& ncxFilename, const wxString& opfFilename, ebNavMap& navMap);
    bool ReadNCXContent(const wxString& ncxFilename, const wxString& opfFilename, wxXmlNode* node, ebNavMap& navMap, int level);

    /// Get content from NCX
    bool DeriveTitlesFromNavMap(ebFileLocations& locations, ebNavMap& navMap, ebNavMap* pageMap = NULL);

    /// Find an item in the navmap
    static int FindNavMapItemForFilename(const ebNavMap& navMap, const wxString f);

    /// Reads the Epub 3 nav indexes
    bool ReadNavs(const wxString& navFilename, const wxString& opfFilename, ebNavMapArray& navMaps);
    bool ReadNavs(const wxString& navFilename, const wxString& opfFilename, wxXmlNode* node, ebNavMapArray& navMaps);
    bool ReadNav(const wxString& navFilename, const wxString& opfFilename, wxXmlNode* node, ebNavMap& navMap);
    bool ReadNav(const wxString& navFilename, const wxString& opfFilename, wxXmlNode* node, int level, ebNavMap& navMap);

    // Make a link relative to the given path
    static wxString MakeLinkRelativeTo(const wxString& linkToMakeRelative, const wxString& existingRelativeTo, const wxString& finalRelativeTo);

    /// Extract a file from zip archive, to the given file.
    /// If destFilename is empty, will create a temporary file.
    bool ExtractFileFromArchive(const wxString& archiveName, const wxString& matchNameOrExt, wxString& destFilename, wxString& locationInZip, bool matchExt = false);

    /// Create an image block from the image file in the given zip archive
    bool CreateImageBlockFromZipImage(const wxString& archiveName, const wxString& sourceFilename, wxImageBlock& imageBlock, wxImage& image);

    /// Read an element, potentially with multiple instances, together with all attributes
    bool ReadElement(ebElement& element, const wxString& elementName, wxXmlNode* node);

    /// Extracts the OPF spec to a file.
    bool ExtractOPFToFile(const wxString& epubFilename, wxString& opfFilename, wxString& opfLocationInZip);
};

/*!
    @class ebAttributeTemplate

    Defines defaults for a single attribute.
 */

class ebAttributeTemplate: public wxObject
{
    DECLARE_CLASS(ebAttributeTemplate)
public:

    /// Default constructor
    ebAttributeTemplate(const wxString& name, const wxString& descr, const wxString& defaultValue = wxEmptyString)
    { Init(); m_name = name; m_description = descr; m_defaultValue = defaultValue; }

    ebAttributeTemplate(const ebAttributeTemplate& templ) { Copy(templ); }

    /// Assignment
    void operator= (const ebAttributeTemplate& templ) { Copy(templ); }

    /// Copy
    void Copy(const ebAttributeTemplate& templ);

    /// Initialization
    void Init() {}

    /// Add choice/description pair
    void AddChoice(const wxString& choice, const wxString& descr) { m_choices.Add(choice); m_descriptions.Add(descr); }

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetAlias() const { return m_alias; }
    void SetAlias(const wxString& name) { m_alias = name; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescriptions(const wxString& descr) { m_description = descr; }

    const wxString& GetDefaultValue() const { return m_defaultValue; }
    void SetDefaultValue(const wxString& value) { m_defaultValue = value; }

    wxArrayString& GetChoices() { return m_choices; }
    const wxArrayString& GetChoices() const { return m_choices; }

    wxArrayString& GetDescriptions() { return m_descriptions; }
    const wxArrayString& GetDescriptions() const { return m_descriptions; }

private:
    wxString            m_name;
    wxString            m_alias; // e.g. "role" instead of "opf:role"
    wxString            m_description;
    wxString            m_defaultValue;
    wxArrayString       m_choices;
    wxArrayString       m_descriptions;
};

WX_DECLARE_OBJARRAY(ebAttributeTemplate, ebAttributeTemplateArray);

/*!
    @class ebAttributeSet

    Defines a set of attributes. For example, an ISBN element.
 */

class ebAttributeSet: public wxObject
{
    DECLARE_CLASS(ebAttributeSet)
public:

    /// Default constructor
    ebAttributeSet(const wxString& name, const wxString& descr) { Init(); m_name = name; m_description = descr; }

    ebAttributeSet(const ebAttributeSet& set) { Copy(set); }

    /// Assignment
    void operator= (const ebAttributeSet& set) { Copy(set); }

    /// Copy
    void Copy(const ebAttributeSet& set);

    /// Initialization
    void Init() {}

    /// Add attribute
    void AddAttribute(const ebAttributeTemplate& attr) { m_attributes.Add(attr); }

    /// Find attribute for an attribute name
    int Index(const wxString& name) const;

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescriptions(const wxString& descr) { m_description = descr; }

    ebAttributeTemplateArray& GetAttributes() { return m_attributes; }
    const ebAttributeTemplateArray& GetAttributes() const { return m_attributes; }

private:
    wxString            m_name;
    wxString            m_description;
    ebAttributeTemplateArray m_attributes;
};

WX_DECLARE_OBJARRAY(ebAttributeSet, ebAttributeSetArray);

/*!
    @class ebElementTemplate

    Defines a template for an element, from which we can extract choices and descriptions
    in a Metadata UI. An ebElementTemplate contains one or more attribute set,
    which is an alternative set of attributes for this element.
 */

class ebElementTemplate: public wxObject
{
    DECLARE_CLASS(ebElementTemplate)
public:

    /// Default constructor
    ebElementTemplate(const wxString& name, const wxString& descr, const wxString& defaultSet)
    { Init(); m_name = name; m_description = descr; m_defaultSet = defaultSet; }

    ebElementTemplate(const ebElementTemplate& templ) { Copy(templ); }

    /// Assignment
    void operator= (const ebElementTemplate& templ) { Copy(templ); }

    /// Copy
    void Copy(const ebElementTemplate& templ);

    /// Initialization
    void Init() {}

    /// Add attribute
    void AddSet(const ebAttributeSet& set) { m_sets.Add(set); }

    /// Get all set names
    bool GetSetNames(wxArrayString& setNames) const;

    /// Find set index for a set name
    int Index(const wxString& name) const;

    /// Find all the possible value/description pairs for the given attribute, looking through all sets.
    bool FindAllAttributeChoices(const wxString& attrName, wxArrayString& values, wxArrayString& descriptions) const;

    /// Does this template have attribute choices for the given attribute name?
    bool HasAttributeChoices(const wxString& attrName) const;

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescriptions(const wxString& descr) { m_description = descr; }

    const wxString& GetDefaultSet() const { return m_defaultSet; }
    void SetDefaultSet(const wxString& set) { m_defaultSet = set; }

    ebAttributeSetArray& GetSets() { return m_sets; }
    const ebAttributeSetArray& GetSets() const { return m_sets; }

private:
    wxString            m_name;
    wxString            m_description;
    wxString            m_defaultSet;
    ebAttributeSetArray m_sets;
};

WX_DECLARE_OBJARRAY(ebElementTemplate, ebElementTemplateArray);

/*!
    @class ebElementTemplates

    A set of element templates.
 */

class ebElementTemplates: public wxObject
{
    DECLARE_CLASS(ebElementTemplates)
public:

    /// Default constructor
    ebElementTemplates() { Init(); }

    ebElementTemplates(const ebElementTemplates& templates) { Copy(templates); }

    /// Assignment
    void operator= (const ebElementTemplates& templates) { Copy(templates); }

    /// Copy
    void Copy(const ebElementTemplates& templates);

    /// Initialization
    void Init() {}

    /// Add element template
    void AddTemplate(const ebElementTemplate& templ) { m_templates.Add(templ); }

    /// Find set index for a set name
    int Index(const wxString& name) const;

    ebElementTemplateArray& GetTemplates() { return m_templates; }

private:
    ebElementTemplateArray m_templates;
};

/*!
    @class ebEpubError

    Defines an instance of an epub checking error.
 */

class ebEpubError: public wxObject
{
    DECLARE_CLASS(ebEpubError)
public:

    enum { ErrorLevel_Unknown, ErrorLevel_Error, ErrorLevel_Warning, ErrorLevel_Detail, ErrorLevel_Custom };
    enum { ErrorSource_Unknown, ErrorSource_EpubCheck, ErrorSource_Kindlegen, ErrorSource_Application, ErrorSource_Custom };

    /// Default constructor
    ebEpubError()
    { Init(); }

    ebEpubError(const ebEpubError& err) { Copy(err); }

    /// Assignment
    void operator= (const ebEpubError& err) { Copy(err); }

    /// Copy
    void Copy(const ebEpubError& err);

    /// Initialization
    void Init();

    /// The full error message
    const wxString& GetErrorMessage() const { return m_msg; }
    void SetErrorMessage(const wxString& msg, const wxString& untranslatedMsg = wxEmptyString)
    { m_msg = msg; m_untranslatedMsg = untranslatedMsg; }

    /// Set the translated and untranslatable message in one operation, assuming
    /// there is a simple mapping (doesn't work if the message contains variables)
    void SetTranslatableErrorMessage(const wxString& msg) { m_msg = wxGetTranslation(msg); m_untranslatedMsg = msg; }

    // Optional - translated hint can be in the error, or it can be provided separately
    const wxString& GetHint() const { return m_hint; }
    void SetHint(const wxString& hint) { m_hint = hint; }

    /// The untranslated error message that could be used for matching against hints
    const wxString& GetUntranslatedErrorMessage() const { return m_untranslatedMsg; }
    void SetUntranslatedErrorMessage(const wxString& msg) { m_untranslatedMsg = msg; }

    /// The file within the epub
    const wxString& GetFilename() const { return m_filename; }
    void SetFilename(const wxString& filename) { m_filename = filename; }

    /// The project file, if any
    const wxString& GetProjectFilename() const { return m_projectFilename; }
    void SetProjectFilename(const wxString& filename) { m_projectFilename = filename; }

    /// Array of HTML containing a bunch of actions that the user can do to fix the error
    const wxArrayString& GetActions() const { return m_actions; }
    wxArrayString& GetActions() { return m_actions; }
    void SetActions(const wxArrayString& actions) { m_actions = actions; }
    void AddAction(const wxString& action) { m_actions.Add(action); }

    /// The line number
    long GetLineNumber() const { return m_lineNumber; }
    void SetLineNumber(long lineNumber) { m_lineNumber = lineNumber; }

    /// Range relative to paragraph. -1, 1, if not relevant.
    int GetRelativeRangeStart() const { return m_relativeRangeStart; }
    int GetRelativeRangeEnd() const { return m_relativeRangeEnd; }
    void SetRelativeRange(int start, int end) { m_relativeRangeStart = start; m_relativeRangeEnd = end; }

    /// If the actual paragraph is a subparagraph of the one whose line number is m_lineNumber,
    /// stores the address within the paragraph in terms of child positions.
    /// E.g. 0.2.3 means: find the first object in the paragraph, then the 3rd object in that object, then the 4th object in that object.
    void SetSubParagraphAddress(const wxString& addr) { m_subParagraphAddress = addr; }
    const wxString& GetSubParagraphAddress() const { return m_subParagraphAddress; }

    /// The type of error - warning or error
    int GetErrorLevel() const { return m_errorLevel; }
    void SetErrorLevel(int level) { m_errorLevel = level; }

    /// Where the error came from, e.g. EpubCheck or application
    int GetErrorSource() const { return m_errorSource; }
    void SetErrorSource(int source) { m_errorSource = source; }

    /// Optional location, e.g. document id
    long GetLocationId() const { return m_locationId; }
    void SetLocationId(long id) { m_locationId = id; }

    /// Optional object index, e.g. of a text shape in a document with multiple text shapes
    int GetObjectIdx() const { return m_objectIdx; }
    void SetObjectIdx(int i) { m_objectIdx = i; }

    /// Extra app-specific data
    const wxString& GetData() const { return m_data; }
    void SetData(const wxString& data) { m_data = data; }

    /// App-specific content associated with the error
    const wxString& GetContent() const { return m_content; }
    void SetContent(const wxString& content) { m_content = content; }

    /// App-specific context associated with the error, such as the paragraph text
    const wxString& GetContext() const { return m_context; }
    void SetContext(const wxString& context) { m_context = context; }

    /// Whether a mismatch between analysed content and edited content was found
    void SetContentMismatch(bool b) { m_contentMismatch = b; }
    bool GetContentMismatch() const { return m_contentMismatch; }

    /// Add warning/error/notice strings to m_msg and m_untranslatedMsg.
    /// If customLevelName is not empty, and the error type is Custom, uses
    /// the custom level name instead.
    void AddPrefix(const wxString& appName = wxEmptyString, const wxString& customLevelName = wxEmptyString);

private:
    wxString            m_msg;
    wxString            m_untranslatedMsg;
    wxString            m_hint; // optional - hint can be in the error, or it can be provided separately
    wxArrayString       m_actions; // array of HTML containing a bunch of actions that the user can do to fix the error
    wxString            m_filename;
    wxString            m_projectFilename;
    wxString            m_data; // extra app-specific data
    wxString            m_content; // extra app-specific content
    wxString            m_context; // extra app-specific context
    bool                m_contentMismatch;
    long                m_lineNumber;
    int                 m_relativeRangeStart;
    int                 m_relativeRangeEnd;
    wxString            m_subParagraphAddress;
    int                 m_errorLevel;
    int                 m_errorSource;
    long                m_locationId;
    int                 m_objectIdx;
};

WX_DECLARE_OBJARRAY(ebEpubError, ebEpubErrorArray);

/*!
    @class ebEpubHints

    Defines a set of hints that can match against errors.
 */

class ebEpubHints: public wxObject
{
    DECLARE_CLASS(ebEpubHints)
public:

    /// Default constructor
    ebEpubHints()
    { Init(); }

    ebEpubHints(const ebEpubHints& hints) { Copy(hints); }

    /// Assignment
    void operator= (const ebEpubHints& hints) { Copy(hints); }

    /// Copy
    void Copy(const ebEpubHints& hints);

    /// Clear
    void Clear() { m_hintMatches.Clear(); m_hintDescriptions.Clear(); m_hintSources.Clear(); }

    /// Initialization
    void Init() {}

    /// The array of matches (part of the error line with wildcards)
    wxArrayString& GetHintMatches() { return m_hintMatches; }
    const wxArrayString& GetHintMatches() const { return m_hintMatches; }

    /// The hint descriptions
    wxArrayString& GetHintDescriptions() { return m_hintDescriptions; }
    const wxArrayString& GetHintDescriptions() const { return m_hintDescriptions; }

    /// The sources of the hints, i.e. what does the hint apply to.
    wxArrayInt& GetHintSources() { return m_hintSources; }
    const wxArrayInt& GetHintSources() const { return m_hintSources; }

    /// Add a hint
    void AddHint(const wxString& match, const wxString& hint, int hintSource = ebEpubError::ErrorSource_EpubCheck);

    /// Find a hint for an error line
    wxString FindHint(const ebEpubError& err, int errorSource = ebEpubError::ErrorSource_Unknown) const;

    /// Find a hint for a string
    wxString FindHint(const wxString& untranslatedText, const wxString& translatedText = wxEmptyString, int errorSource = ebEpubError::ErrorSource_Unknown) const;

private:
    wxArrayString       m_hintMatches;
    wxArrayString       m_hintDescriptions;
    wxArrayInt          m_hintSources;
};

/*!
 * @class ebKindleInfo
 
   Information extracted from Kindlegen log
 */

class ebKindleInfo: public wxObject
{
public:
    ebKindleInfo() { Init(); }
    ebKindleInfo(const ebKindleInfo& info) { Copy(info); }

    void operator=(const ebKindleInfo& info) { Copy(info); }
    bool operator==(const ebKindleInfo& info) const;

    void Init() {}
    void Copy(const ebKindleInfo& info);

    bool ParseKindleInfo(const wxArrayString& log);

    wxString m_KF7Size;
    wxString m_KF8Size;
};

/*!
    @class ebEpubErrors

    Defines a set of epub check errors.
 */

class ebEpubErrors: public wxObject
{
    DECLARE_CLASS(ebEpubError)
public:

    /// Default constructor
    ebEpubErrors()
    { Init(); }

    ebEpubErrors(const ebEpubErrors& errs) { Copy(errs); }

    /// Assignment
    void operator= (const ebEpubErrors& errs) { Copy(errs); }

    /// Copy
    void Copy(const ebEpubErrors& errs);

    /// Clear
    void Clear() { m_errors.Clear(); }

    /// Append
    void operator+= (const ebEpubErrors& errs);

    /// Initialization
    void Init() {}

    /// The full epub path
    const wxString& GetEpubFilename() const { return m_filename; }
    void SetEpubFilename(const wxString& filename) { m_filename = filename; }

    /// The errors array
    ebEpubErrorArray& GetErrors() { return m_errors; }
    const ebEpubErrorArray& GetErrors() const { return m_errors; }

    /// The hints array
    ebEpubHints& GetHints() { return m_hints; }
    const ebEpubHints& GetHints() const { return m_hints; }

    /// The array of matches (part of the error line with wildcards)
    wxArrayString& GetHintMatches() { return m_hints.GetHintMatches(); }
    const wxArrayString& GetHintMatches() const { return m_hints.GetHintMatches(); }

    /// The hint descriptions
    wxArrayString& GetHintDescriptions() { return m_hints.GetHintDescriptions(); }
    const wxArrayString& GetHintDescriptions() const { return m_hints.GetHintDescriptions(); }

    /// The sources of the hints, i.e. what does the hint apply to.
    wxArrayInt& GetHintSources() { return m_hints.GetHintSources(); }
    const wxArrayInt& GetHintSources() const { return m_hints.GetHintSources(); }

    /// Add an error
    void AddError(const ebEpubError& err) { m_errors.Add(err); }

    /// Add a hint
    void AddHint(const wxString& match, const wxString& hint, int hintSource = ebEpubError::ErrorSource_EpubCheck);

    /// Find a hint for an error line
    wxString FindHint(const ebEpubError& err, int errorSource = ebEpubError::ErrorSource_Unknown) const;

    /// Clear hints
    void ClearHints() { m_hints.Clear(); }

    /// Init hints
    void InitHints();

    /// Sort alphabetically
    void SortAlphabetically();

    /// Parse an EpubCheck error line
    bool ParseEpubError(ebEpubError& err, const wxString& msg, size_t lineNo, const wxArrayString& lines);

    /// Parse EpubCheck error lines, returning the number of errors
    int ParseEpubErrors(const wxArrayString& lines, const wxString& filename, bool clearFirst = true);

    /// Parse a Kindlegen error line
    bool ParseKindlegenError(ebEpubError& err, const wxString& msg, size_t lineNo, const wxArrayString& lines);

    /// Parse Kindlegen error lines, returning the number of errors
    int ParseKindlegenErrors(const wxArrayString& lines, const wxString& filename, bool clearFirst = true);

private:
    wxString            m_filename;
    ebEpubErrorArray    m_errors;
    ebEpubHints         m_hints;
};


// Returns the string between start and end tags if found,
// setting 'str' to the remaining part.
wxString ebFindTag(const wxString& str, const wxString& tag, int* pos = NULL);
wxString ebFindTag(wxString& str, const wxString& tag, int* pos = NULL);

// Find title for HTML file
wxString ebFindTitle(const wxString& htmlFilename, bool forceFromHeading = false);

// Trim away any HTML within the string
wxString ebRemoveHTMLTags(const wxString& str);

/// Return a relative file
wxString ebMakeRelative(const wxString& filename, const wxString& relativeTo);

/// Convert text to HTML
void ebConvertTextToHTML(wxString& str);

#endif
    // _EPUB_UTILS_H_
