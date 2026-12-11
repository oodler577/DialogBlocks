/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdocx.h
// Purpose:     DOCX import implementation header
// Author:      Julian Smart
// Modified by: Julian Smart
// Created:     2012-08-08
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef WXRICHTEXTDOCXHANDLER_H_
#define WXRICHTEXTDOCXHANDLER_H_

#include "wx/richtext/richtextbuffer.h"
#include "wx/richtext/richtextstyles.h"
#include "wx/xml/xml.h"
#include "wx/variant.h"
#include "wx/hashmap.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextproperties.h"
#ifdef wxHAVE_RICHTEXT2
#include "wx/richtext/richtexttabletemplate.h"
#endif
#include "richtextutils/richtextodtimport.h"

#ifdef wxHAVE_RICHTEXT2
class wxRichTextBibRefDB;
class wxRichTextSpecialObjectTemplate;
#endif

WX_DECLARE_STRING_HASH_MAP_WITH_DECL( wxString, wxDOCXStringToStringHashMap,
                                      class WXDLLIMPEXP_RICHTEXT );

// Has to be a pointer since copying is not done properly with wxRichTextBuffer
WX_DECLARE_STRING_HASH_MAP_WITH_DECL( wxRichTextBuffer*, wxDOCXStringToBufferHashMap,
                                      class WXDLLIMPEXP_RICHTEXT );

class wxProgressNotifier;

#define wxRICHTEXT_DOCX_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS 1
class wxRichTextSpecialObjectTemplates;

// Apply style sheet at end
#define wxRICHTEXT_HANDLER_DOCX_APPLY_STYLE_SHEET                0x00010000

#define wxRICHTEXT_HANDLER_DOCX_CHECK_FACENAMES                  0x00020000

// Remove page breaks
#define wxRICHTEXT_HANDLER_DOCX_REMOVE_PAGE_BREAKS               0x00040000

/// Retrieves double (floating point) value out of US formated (decimal dot) text,
/// regardless of locale settings of the local environment.
/**
 * Simple wxString::ToDouble() does not work in all cases as it expects locale dependent
 * decimal point character (e.g. Czech=cs locale uses comma instead of dot). For some applications
 * (e.g. OASIS ODF format) we have to deal with constant in the global (US in this case) locale format.\n
 * The method used is to print sample floating point string to retrieve decimal point character,
 * then substitute (fixed) dot character by this locale dependent one and then apply wxString::ToDouble().\n
 * Optional locale parameter to wxString::ToDouble() or at least ability to retrive decimal point character
 * out of current system settings would be (if implemented) however much better system solution :-) .
 */
double GetDOCXDouble(const wxString &str);

/// Helper class carying DOCX attributes of graphics (image so far)
/// supported by this implementation
class wxDOCXGraphicsStyle;
WX_DECLARE_STRING_HASH_MAP( wxDOCXGraphicsStyle*, t_wxDOCXGraphicsStyleHash);
class wxDOCXGraphicsStyle: public wxObject
{
    DECLARE_DYNAMIC_CLASS(wxDOCXGraphicsAttr)

    // Definitions of flags member values
#define wxRICHTEXTDOCXGRAPHICSATTR_FLAG_TOPMARGIN        0x00000001
#define wxRICHTEXTDOCXGRAPHICSATTR_FLAG_BOTTOMMARGIN     0x00000002
#define wxRICHTEXTDOCXGRAPHICSATTR_FLAG_LEFTMARGIN       0x00000004
#define wxRICHTEXTDOCXGRAPHICSATTR_FLAG_RIGHTMARGIN      0x00000008
#define wxRICHTEXTDOCXGRAPHICSATTR_FLAG_HORIZONTALPOS    0x00000010

    // Values for horizontal position (alignment)
public:
    enum horizontal_pos
    {
        wxRICHTEXTDOCXGRAPHICSATTR_HORIZONTAL_LEFT,
        wxRICHTEXTDOCXGRAPHICSATTR_HORIZONTAL_CENTRE,
        wxRICHTEXTDOCXGRAPHICSATTR_HORIZONTAL_RIGHT,
        wxRICHTEXTDOCXGRAPHICSATTR_HORIZONTAL_FROM_LEFT,
        wxRICHTEXTDOCXGRAPHICSATTR_HORIZONTAL_FROM_RIGHT,
    };

public:
    /// Default constructor
    /** Just sets all flags to unused position **/
    wxDOCXGraphicsStyle() :
        flags(0)
    {
    }

    // Members dealing with style names
    //@{
    /// Returns the name of this style (empty for default style)
    wxString GetName(void)
    {
        return m_name;
    }
    /// Returns the name of the base (parent) style (if one exists, empty if not)
    wxString GetBaseName(void)
    {
        return m_base_name;
    }
    /// Sets the name of this style
    void SetName(wxString name)
    {
        m_name = name;
    }
    /// Sets the name of the base (parent) style
    void SetBaseName(wxString name)
    {
        m_base_name = name;
    }
    //@}

    // Recurrently applies attributes contained in various DOCX styles (attribute sets).
    /**
     * Order is based on the GetBaseName() result.
     * Only not yet set attributes apply, already set ones are not overridden by base ones.
     * Always applies the default (named by wxEmptyString) as the last one style.
     * @param style_name = style name used in the hash map (wxString)
     * @param styles_map = actual hash map containing all the named attribute sets (styles)
     * @return True if all the named styles plus default one (named by wxEmptyString) were found,
     * false if some was not found (probably not parsed yet)
     */
    bool ApplyDOCXGraphicsStyleMergedWithBase(wxString style_name, t_wxDOCXGraphicsStyleHash styles_map);

    // Recurrently applies attributes contained in the given DOCX styles (attribute set).
    /**
     * @param style = style to be applied
     * @return True if at least one attribute was changed, false otherwise.
     */
    bool ApplyDOCXGraphicsStyle(wxDOCXGraphicsStyle* style);

    //@{
    /// Getter function for respective attribute aspect
    int GetTopMargin(void)
    {
        return m_margin.top;
    }
    int GetBottomMargin(void)
    {
        return m_margin.bottom;
    }
    int GetLeftMargin(void)
    {
        return m_margin.left;
    }
    int GetRightMargin(void)
    {
        return m_margin.right;
    }
    enum horizontal_pos GetHorizontalPosition(void)
    {
        return m_horizontal_pos;
    }

    //@}
    //@{
    /// Setter function for respective attribute aspect
    void SetTopMargin(int top)
    {
        m_margin.top = top;
        flags |= wxRICHTEXTDOCXGRAPHICSATTR_FLAG_TOPMARGIN;
    }
    void SetBottomMargin(int bottom)
    {
        m_margin.bottom = bottom;
        flags |= wxRICHTEXTDOCXGRAPHICSATTR_FLAG_BOTTOMMARGIN;
    }
    void SetLeftMargin(int left)
    {
        m_margin.left = left;
        flags |= wxRICHTEXTDOCXGRAPHICSATTR_FLAG_LEFTMARGIN;
    }
    void SetRightMargin(int left)
    {
        m_margin.right = left;
        flags |= wxRICHTEXTDOCXGRAPHICSATTR_FLAG_RIGHTMARGIN;
    }
    void SetHorizontalPosition(enum horizontal_pos pos)
    {
        m_horizontal_pos = pos;
        flags |= wxRICHTEXTDOCXGRAPHICSATTR_FLAG_HORIZONTALPOS;
    }
    //@}

    /// Getter function to access flags
    unsigned int GetFlags(void)
    {
        return flags;
    }

    /// Needed to make this object assignable to wxVariant
    /** So far just shallow compare is provided
     *  TODO : Ponder and eventually implement detailed comparison item by item
     **/
    bool operator==(const wxDOCXGraphicsStyle& other)
    {
        return this == &other;
    }

protected:
    /// Name of this style (empty for default style)
    wxString m_name;
    /// Name of the base (parent) style (if one exists, empty if not)
    wxString m_base_name;

    /// Flags internally carying information about what attribute features have been set
    unsigned int flags;

    /// All margins are in tenthes of millimeter
    struct
    {
        int top;
        int bottom;
        int left;
        int right;
    } m_margin;

    /// Horizontal adjustment relative to anchoring object
    enum horizontal_pos m_horizontal_pos;
};

/// Instance of this class converts between cm, wxRichText objects (tenthes of millimeter)
/// and wxImage (pixels) units for the given window. It offers basic image scaling as well.
class wxDOCXScaler
{
public:
    /// Constructor grabs scale of the window on it's construction.
    wxDOCXScaler(wxWindow *window);

    /// Returns scaling factor
    double GetPixelsPerMMWidth(void) {return static_cast<double>(m_wpix) / m_wmm;};

    /// Returns scaling factor
    double GetPixelsPerMMHeight(void) {return static_cast<double>(m_hpix) / m_hmm;}

    /// Returns the reference numbers from which all the scaling is derived
    int GetReferenceWidthPixels(void) {return m_wpix;}
    /// Returns the reference numbers from which all the scaling is derived
    int GetReferenceHeightPixels(void) {return m_hpix;}
    /// Returns the reference numbers from which all the scaling is derived
    int GetReferenceWidthMMs(void) {return m_wmm;}
    /// Returns the reference numbers from which all the scaling is derived
    int GetReferenceHeightMMs(void) {return m_hmm;}
    /// Returns the width scaling coefficient
    double GetWidthCoefficient(void) {return m_width_coef;}
    /// Returns the height scaling coefficient
    double GetHeightCoefficient(void) {return m_height_coef;}

    /// Converts text in DOCX units (centimeters) to corresponding window pixels
    inline int DOCXWidthCmToPixels(const wxString& odt) { return (int) (GetDOCXDouble(odt) * m_width_coef); }
    /// Converts text in DOCX units (centimeters) to corresponding window pixels
    inline int DOCXHeightCmToPixels(const wxString& odt) { return (int) (GetDOCXDouble(odt) * m_height_coef); }

    /// Converts text in DOCX units (centimeters) to corresponding window pixels
    inline int DOCXWidthCmToPixels(double odt) { return (int) (odt * m_width_coef); }
    /// Converts text in DOCX units (centimeters) to corresponding window pixels
    inline int DOCXHeightCmToPixels(double odt) { return (int) (odt * m_height_coef); }

    /// Scale factor from mm to em
    double GetEmMMScaleFactor() const { return m_emMMScaleFactor; }
    void SetEmMMScaleFactor(double scale) { m_emMMScaleFactor = scale; }

    /// Converts dxa (20th of a point) to tenths of a mm
    int DXAToTenthsMM(int dxa);

    /// Converts EMU to tenths of a mm
    int EMUToTenthsMM(long emu);

    /// Converts eighths of a point to tenths of a mm
    int EighthsPtToTenthsMM(int eighthsPt);

    // Converts from 100*em to 10*mm
    long EmToTenthsMM(long em);

    // Converts from 10*mm to 100*em
    long TenthsMMToEm(long value);

    /// Convert using whatever units are appropriate to the current content:
    /// supply a default for this attribute, and the actual type found (if any)
    /// out of dxa, emu, pct
    /// Convets to 10ths of mm unless isPecent returns true.
    int ConvertFromDOCX(long value, const wxString& typeName = wxEmptyString, const wxString& defaultTypeName = wxT("dxa"),
        bool* isPercent = NULL);
    int ConvertFromDOCX(const wxString& valueStr, const wxString& typeName = wxEmptyString, const wxString& defaultTypeName = wxT("dxa"),
        bool* isPercent = NULL);

    /// Returns image (eventually) scaled according to DOCX format ("NN.XXcm") size strings
    wxImage ScaleImage(wxImage *image, wxString odt_width, wxString odt_height);

private:
    /// The reference numbers from which all the scaling is derived.
    /// Numbers are taken from the window (via wxWindowDC) in constructor.
    wxCoord m_hpix, m_hmm, m_wpix, m_wmm;

    /// Scaling factors from DOCX to pixels
    double m_height_coef, m_width_coef;

    double m_emMMScaleFactor;
};

DECLARE_VARIANT_OBJECT(wxDOCXGraphicsStyle)

/// Parser/container for DOCX fields
class wxDOCXField: public wxObject
{
public:
    wxDOCXField() { Init(); }
    wxDOCXField(const wxDOCXField& field) { Copy(field); }

    void Copy(const wxDOCXField& field);
    void operator=(const wxDOCXField& field) { Copy(field); }
    void Init() {}
    void Reset();

    bool ParseField(const wxString& field);

    const wxString& GetType() const { return m_type; }
    const wxString& GetData() const { return m_data; }

    const wxArrayString& GetSwitchValues() const { return m_switchValues; }
    const wxArrayString& GetSwitchTypes() const { return m_switchTypes; }

    const wxString& GetSwitchValue(size_t i) const { return m_switchValues[i]; }
    const wxString& GetSwitchType(size_t i) const { return m_switchTypes[i]; }
    int GetSwitchCount() const { return (int) m_switchValues.GetCount(); }

    wxString FindSwitchValue(const wxString& switchType) const;
    bool HasSwitch(const wxString& switchType) const;

    wxString        m_type; // type such as XE, converted to lower case
    wxString        m_data; // initial string after type
    wxArrayString   m_switchValues;
    wxArrayString   m_switchTypes; // e.g. wxT("t") for \t
};

WX_DECLARE_OBJARRAY(wxDOCXField, wxDOCXFieldArray);

class wxXmlNode; // Just forward declaration of library classes to allow for pointer use
class wxZipEntry;

/// List processing stack. Contains the current stack of bullet numbers
/// for a given list type.
class wxDOCXListStack: public wxObject
{
public:
    wxDOCXListStack() { Init(); }
    wxDOCXListStack(const wxDOCXListStack& item) { Copy(item); }

    void Copy(const wxDOCXListStack& item);
    void operator=(const wxDOCXListStack& item) { Copy(item); }
    void Init() { m_currentListLevel = -1; }
    void ResetListLevels(int from = 0);

    wxString        m_listType;
    wxString        m_numId;
    int             m_listLevelCount[10];
    int             m_currentListLevel;
};

WX_DECLARE_OBJARRAY(wxDOCXListStack, wxDOCXListStackArray);

// Manages an array of stacks, one for each type of list.
class wxDOCXListStacks: public wxObject
{
public:
    wxDOCXListStacks() { Init(); }
    wxDOCXListStacks(const wxDOCXListStacks& stacks) { Copy(stacks); }

    void Copy(const wxDOCXListStacks& stacks);
    void operator=(const wxDOCXListStacks& stacks) { Copy(stacks); }
    void Init() {}
    void Reset();
    void Clear();

    int FindStack(const wxString& listType);
    int FindOrCreateStack(const wxString& listType, const wxString& numId);
    void ResetListLevels(const wxString& listType, const wxString& numId, int from = 0);
    void SetListLevelNumber(const wxString& listType, const wxString& numId, int level, int value);
    void IncListLevelNumber(const wxString& listType, const wxString& numId, int level);
    int GetListLevelNumber(const wxString& listType, const wxString& numId, int level);
    int GetCurrentListLevel(const wxString& listType, const wxString& numId);
    void SetCurrentListLevel(const wxString& listType, const wxString& numId, int level);
    
    wxDOCXListStackArray& GetItems() { return m_items; }

    wxDOCXListStackArray    m_items;
};

// Store numbering explicitly, in numbering.xml
class wxRichTextDOCXNumberingItem: public wxObject
{
public:
    wxRichTextDOCXNumberingItem() { Init(); }
    wxRichTextDOCXNumberingItem(const wxRichTextDOCXNumberingItem& item) { Copy(item); }

    void Init();
    void Copy(const wxRichTextDOCXNumberingItem& item);
    void operator=(const wxRichTextDOCXNumberingItem& item) { Copy(item); }

    int         m_numId;
    int         m_abstractNumId;
    wxArrayInt  m_startOverrides;
};

WX_DECLARE_HASH_MAP(long, wxRichTextDOCXNumberingItem, wxIntegerHash, wxIntegerEqual, wxRichTextDOCXNumberingItemMap);

class wxRichTextDOCXHandler: public wxRichTextFileHandler
{

public:
    // Whether to use font substitutions on import
    enum { FontSubstitution_None = 0, FontSubstitution_Always = 1, FontSubstitution_IfFontNotFound = 2,
        FontSubstitution_Minimal = 3, FontSubstitution_Compatibility = 4 };

    /// Constructor
    wxRichTextDOCXHandler(const wxString& name = wxEmptyString, const wxString& ext =
        wxEmptyString, int type = 0) : wxRichTextFileHandler(name, ext, type)
    {
        Init();
    }

    ~wxRichTextDOCXHandler();

    /// Initialize the handler object.
    void Init();

    /// Reset the variables used during loading.
    void Reset();

    // Error log
    const wxString& GetErrorLog() const { return m_errorLog; }
    wxString& GetErrorLog() { return m_errorLog; }

    bool HasErrorLog() const { return !m_errorLog.IsEmpty(); }

    void Log(const wxString& msg);
    void ClearLog() { m_errorLog.Clear(); }

    /// Default face name to use, if not empty
    wxString GetDefaultFaceName() const { return m_defaultFaceName; }
    void SetDefaultFaceName(const wxString& name) { m_defaultFaceName = name; }

    /// Maximum image width
    int GetMaxImageWidth() const { return m_maxImageWidth; }
    void SetMaxImageWidth(int width) { m_maxImageWidth = width; }

    /// Maximum image height
    int GetMaxImageHeight() const { return m_maxImageHeight; }
    void SetMaxImageHeight(int height) { m_maxImageHeight = height; }

    /// Maximum image to optimize scaling for. E.g. if 800, then only
    /// images with width up to and including 800 will be doubled before shrinking.
    /// -1 or 0 switches off optimization.
    int GetMaxImageWidthForOptimization() const { return m_maxImageWidthForOptimization; }
    void SetMaxImageWidthForOptimization(int w) { m_maxImageWidthForOptimization = w; }

    /// Whether to import images
    bool GetImportImages() const { return m_importImages; }
    void SetImportImages(bool importImages) { m_importImages = importImages; }

    /// Whether to respect the image size specified in the DOCX file
    bool GetRespectSpecifiedImageSize() const { return m_respectSpecifiedImageSize; }
    void SetRespectSpecifiedImageSize(bool b) { m_respectSpecifiedImageSize = b; }

    /// A scale factor for increasing the size of imported vector images
    int GetVectorImageImportScale() const { return m_vectorImageImportScale; }
    void SetVectorImageImportScale(int scale) { m_vectorImageImportScale = scale; }

    /// Whether to accept Asian font names (after trying non-Asian first)
    bool GetImportAsianFonts() const { return m_importAsianFonts; }
    void SetImportAsianFonts(bool asian) { m_importAsianFonts = asian; }

    /// Whether to import cross-references and reference marks
    bool GetImportCrossReferences() const { return m_importCrossReferences; }
    void SetImportCrossReferences(bool b) { m_importCrossReferences = b; }

    /// Load an image that has previously been extracted to a file.
    /// If an SVG has been converted from a WMF, it will be in svgFilename.
    bool LoadImageFromFile(const wxString& graphicName, const wxString& name, wxRichTextImageBlock& imageBlock, wxString& svgFilename, int width, int height, bool loadDirectly = false);

    /// Load a text file into a string
    wxString LoadTextFile(const wxString& filename);

#if wxRICHTEXT_DOCX_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
    /// Set/get database of special object templates which specify what to do
    /// when an "object:" URL is encountered.
    wxRichTextSpecialObjectTemplates* GetSpecialObjectTemplates() const { return m_specialObjectTemplates; }
    void SetSpecialObjectTemplates(wxRichTextSpecialObjectTemplates* templates) { m_specialObjectTemplates = templates; }
#endif

    /// Optional means of notifying the app about progress.
    wxProgressNotifier* GetProgress() const { return m_progressNotifier; }
    void SetProgress(wxProgressNotifier* prog) { m_progressNotifier = prog; }

    /// The page breaks found during import
    const wxRichTextObjectList& GetPageBreaks() const { return m_pageBreaks; }
    void SetPageBreaks(const wxRichTextObjectList& pageBreaks) { m_pageBreaks = pageBreaks; }

    /// Use progress notifier to notify app about progress.
    virtual bool Notify(const wxString& msg);

    /// For reducing the number of fonts created
    wxRichTextFontTable& GetFontTable() { return m_fontTable; }

    /// Gets the document properties parsed from the document
    const wxRichTextDocumentProperties& GetDocumentProperties() const { return m_documentProperties; }
    wxRichTextDocumentProperties& GetDocumentProperties() { return m_documentProperties; }

    /// Sets the document properties
    void SetDocumentProperties(const wxRichTextDocumentProperties& properties) { m_documentProperties = properties; }

#ifdef wxHAVE_RICHTEXT2
    wxRichTextBibRefDB* GetBibliographyDB() const { return m_bibliographyDB; }
    wxRichTextStringToReferenceRecordHashMap& GetReferencesHashMap() { return m_references; }
#endif

#ifdef wxHAVE_RICHTEXT2
    /// Styles not represented in wxRTC: mainly page/section related
    const wxRichTextExtraStyles& GetExtraStyles() const { return m_extraStyles; }
    wxRichTextExtraStyles& GetExtraStyles() { return m_extraStyles; }
    void SetExtraStyles(const wxRichTextExtraStyles& styles) { m_extraStyles = styles; }
#endif

    /// Sets the original filename
    void SetSourceFilename(const wxString& sourceFilename) { m_sourceFilename = sourceFilename; }
    const wxString& GetSourceFilename() const { return m_sourceFilename; }

    /// Load name -> filename map from HTML file
    bool LoadHtmlImageMapping(const wxString& sourceFilename);

    /// Do we have an HTML image mapping?
    bool HasHtmlImageMapping() const;

    /// Find the image filename for the HTML version of the file, for the given image name
    wxString GetHtmlImageForName(const wxString& name) const;

    /// Whether to capture text to m_capturedText
    bool GetCaptureText() const { return m_captureText; }
    void SetCaptureText(bool b) { m_captureText = b; }

    /// WMFToSVG converter, e.g. wmf2svg
    wxString GetWMFToSVGConverter() const { return m_wmfToSVGConverter; }
    void SetWMFToSVGConverter(const wxString& program) { m_wmfToSVGConverter = program; }

    /// Whether to import WMF/SVG as drawing objects. Otherwise they will be imported as images only,
    /// or not at all if WMF import is not supported.
    void SetImportVectorImagesAsDrawings(bool b) { m_importVectorImagesAsDrawings = b; }
    bool GetImportVectorImagesAsDrawings() const { return m_importVectorImagesAsDrawings; }

    /// Can we import relative positions in floating objects?
    void SetImportRelativePositions(bool b) { m_importRelativePositions = b; }
    bool GetImportRelativePositions() const { return m_importRelativePositions; }

    /// Set the mode whereby the found default attributes will be applied to the stylesheet
    /// property "DefaultAttributes". Normally this is OFF.
    void SetApplyStyleSheetDefaults(bool b) { m_applyStyleSheetDefaults = b; }
    bool GetApplyStyleSheetDefaults() const { return m_applyStyleSheetDefaults; }

    /// Convert a WMF to an SVG if possible.
    bool ConvertWMFToSVG(const wxString& wmfFilename, wxString& svgFilename);

    /// A font substitution table
    wxStringTable* GetFontSubstitutionTable() const { return m_fontSubstitutionTable; }
    void SetFontSubstitutionTable(wxStringTable* table) { m_fontSubstitutionTable = table; }

    /// FontSubstitution_None = 0, FontSubstitution_Always = 1, FontSubstitution_IfFontNotFound = 2
    int GetFontSubstitutionMethod() const { return m_fontSubstitutionMethod; }
    void SetFontSubstitutionMethod(int method) { m_fontSubstitutionMethod = method; }

    /// Retain compatibility with old code that set 'essential attributes' for all paragraph styles
    //// (face name and point size) which isn't really necessary.
    bool GetEnsureEssentialParagraphAttributesSet() const { return m_ensureEssentialParagraphAttributesSet; }
    void SetEnsureEssentialParagraphAttributesSet(bool b) { m_ensureEssentialParagraphAttributesSet = b; }

    /// Set the number of hard spaces to replace tabs with
    void SetTabsToSpaces(int n);

protected:
    enum result
    {
        wxDOCXHANDLER_RESULT_FAILURE,
            wxDOCXHANDLER_RESULT_POSTPONED,
            wxDOCXHANDLER_RESULT_DONE
    };

protected:
#if wxUSE_STREAMS
    /// Loads *.xml DOCX internal file (e.g. content.xml) from the stream so far
    virtual bool DoLoadFile(wxRichTextBuffer *buffer, wxInputStream& stream);
    /// Always returns false as saving is so far not supported.
    virtual bool DoSaveFile(wxRichTextBuffer *buffer, wxOutputStream& stream)
    {
        return false;
    }
    /// Always return \em true as loading of the file is supported.
    virtual bool CanLoad() const
    {
        return true;
    }
#else
    /// Always return \em false if not compiled with streams support
    virtual bool CanLoad() const
    {return false;}
#endif

    /// Clean up the buffer, replacing deleted style names with new style names.
    int CleanUpBuffer(wxRichTextParagraphLayoutBox* buffer,
        wxArrayString& paragraphMappingFrom,
        wxArrayString& paragraphMappingTo,
        wxArrayString& characterMappingFrom,
        wxArrayString& characterMappingTo);

    /// Searches through the whole XML tree and transcripts any valid supported styles found into wxRichTextDOCXImportHandler::m_styleSheet field
    /**
    * @param root = root of the XML tree containing OASIS ODF format style descriptions
    * @return number of styles actually found
    */
    int ParseStyles(const wxXmlNode* const root);

    /// Process single node for style definition
    /**
    * If the node contains some supported style definition, it transfers its attributes into wxRichTextDOCXImportHandler::m_styleSheet field.
    * @param node = pointer to the OASIS ODF XML node to be processed
    * @return True if the node contained supported style definition and was thus processed, false otherwise
    */
    bool ParseNodeForStyles(const wxXmlNode* const node);

    /// Compose wxRichTextStyleDefinition out of single OASIS ODF XML style-describing node
    /**
    * @param node = pointer to the OASIS ODF XML node known to contain style definition (either named or default one)
    *
    * @return wxVariant built from the node's information. Returns NULL if the style type is not supported.\n
    * <b> Notice: caller is responsible for returned objects destruction. </b>
    */
    wxVariant ParseNodeStyle(const wxXmlNode* const node
#ifdef wxHAVE_RICHTEXT2
        , wxRichTextProperties& properties
#endif
        );

    /// Helper subfunction to ParseNodeStyle() parsing text oriented styles (paragraph and character ones)
    /**
    * @param node = pointer to the OASIS ODF XML node known to contain style definition (either named or default one)
    *
    * @return wxRichTextStyleDefinition* built from the node's information. Returns NULL if the style type is not supported.\n
    * <b> Notice: caller is responsible for returned objects destruction. </b>
    */
    wxVariant ParseNodeTextStyle(const wxXmlNode* node
#ifdef wxHAVE_RICHTEXT2
        , wxRichTextProperties& properties
#endif
        );

    /// Parses character attributes for a style or run
    bool ParseCharacterAttributes(wxRichTextAttr& attr, const wxXmlNode* node
#ifdef wxHAVE_RICHTEXT2
        , wxRichTextProperties& properties
#endif
        );

    /// Parses paragraph attributes for a style
    bool ParseParagraphAttributes(wxRichTextAttr& attr, const wxXmlNode* node, wxRichTextCompositeObject* parent = NULL, wxRichTextParagraph* paragraph = NULL
#ifdef wxHAVE_RICHTEXT2
        , wxRichTextProperties* properties = NULL
#endif
        , const wxString& styleName = wxEmptyString
        );

    /// Drawing object non-visual properties
    bool ParseNonVisualObjectProperties(wxXmlNode* node
#ifdef wxHAVE_RICHTEXT2
        , wxRichTextProperties& properties
#endif
        );

#ifdef wxHAVE_RICHTEXT2
    int ParseNumberFormat(const wxString numberFormat);

    /// Parse a table
    bool ParseTable(const wxXmlNode* const node, wxRichTextCompositeObject* parent, int documentDepth);

    /// Parses table attributes for a style. For table attributes that don't fit in a wxRichTextAttr,
    /// properties are used, so that either a style definition or local property parsing can be used.
    bool ParseTableAttributes(wxRichTextAttr& attr, const wxXmlNode* node, wxRichTextProperties& properties);

    /// Border attributes. If parseBorderSpace is true, parse w:space into padding if it exists (paragraphs only)
    bool ParseTableBorderAttributes(wxTextAttrBorder& border, wxTextAttrDimension& padding,const wxXmlNode* node,
            bool parseBorderSpace);

    /// Parse a set of borders
    bool ParseTableBorders(wxRichTextAttr& attr, const wxXmlNode* node, bool parseBorderSpace);

    /// Optimize away zero-width borders
    void OptimizeBorders(wxRichTextAttr& attr);

    /// Parse margins
    bool ParseMargins(wxRichTextAttr& attr, const wxXmlNode* node);

    /// Parse conditional formatting
    bool ParseTableConditionalFormatting(const wxXmlNode* node, const wxString& styleId, wxRichTextProperties& properties);

    /// Remove conditional formatting commands not wanted for a particular table
    bool RemoveVetoedConditionalFormatting(wxRichTextProperties& properties, wxRichTextTableTemplate& templ);

    /// Parse row formatting
    bool ParseTableRowFormatting(wxRichTextAttr& attr, const wxXmlNode* node, wxRichTextProperties& properties);

    /// Parse cell formatting
    bool ParseTableCellFormatting(wxRichTextAttr& attr, const wxXmlNode* node, wxRichTextProperties& properties);

    /// Get dimension
    wxTextAttrDimension GetDimension(const wxString& value, const wxString& type = wxT("dxa"));
    wxTextAttrDimension GetDimension(const wxXmlNode* node, const wxString& attrName, const wxString& type = wxT("dxa"));

    /// Splits a single container/paragraph style and ensures the container paragraphs have correct styles.
    bool ApplyStylesToContainerParagraphs(wxRichTextParagraphLayoutBox* container, const wxRichTextAttr& allAttr,
        bool applyToContainer);
    
    /// CellMarginLeft/Top/Right/Bottom
    bool GetCellMarginsFromProperties(wxRichTextAttr& attr, const wxRichTextProperties& properties);

    /// Parse an object group, if it exists
    bool ParseObjectGroup(const wxXmlNode* drawingNode, wxRichTextCompositeObject** parentPtr);

    /// Parse a text box, returning true if it found one in the "w:drawing" node passed to it.
    bool ParseTextBox(const wxXmlNode* const node, wxRichTextCompositeObject** parent);
    
    /// Parse a single text box
    wxRichTextBox* ParseTextBoxDetails(const wxXmlNode* wspNode, wxRichTextCompositeObject** parentPtr, wxRichTextAttr& attr, wxRichTextProperties& nonVisualProperties);

    /// Parse an image within a drawing element, returning true if it found one in the "w:drawing" node passed to it.
    bool ParseImageDrawing(const wxXmlNode* const node, wxRichTextCompositeObject** parent);

    /// Parse a single image
    wxRichTextObject* ParseImageDrawingDetails(const wxXmlNode* picNode, wxRichTextCompositeObject** parentPtr, wxRichTextAttr& attr, wxRichTextProperties& nonVisualProperties);

    /// Parse attributes common to images and text boxes, sorting out floating mode, padding, alignment, etc.
    bool ParseCommonAnchorAttributes(wxXmlNode* anchorNode, wxRichTextAttr& attr, wxRichTextCompositeObject** para,
        bool& addNewParagraph);

    /// Parse a line (a:ln) element
    bool ParseLine(wxXmlNode* line, wxRichTextAttr& attr);

    /// Parse w:sectPr and add the master page and page layout styles
    bool ParseSectionProperties(wxXmlNode* node, wxString& masterPageStyle);

    /// Parse section styles and assign a master page style to the appropriate paragraph
    bool ProcessSectionProperties(wxXmlNode* node, wxRichTextCompositeObject* parent, wxRichTextParagraph* paragraph = NULL);

    /// Parse shadow, etc.
    bool ParseBoxEffects(wxXmlNode* effectLst, wxRichTextAttr& boxAttr);

    /// Reset attributes that are zero and shouldn't be
    void ResetBadAttributes(wxRichTextAttr& attr);
#endif

    /// Parse settings.xml
    bool ParseSettingsXML(wxXmlNode* rootNode);

    /// Gets the colour either from a RGB value or from a theme
    wxColour GetSolidFillColour(wxXmlNode* solidFill);

    /// Gets the shade colour either from a RGB value or from a theme
    wxColour GetShadeColour(wxXmlNode* shadeNode);

    /// Get the value of a CSS-like attribute
    static wxString GetStyleAttributeValue(const wxString& styleStr, const wxString& attrName);

#ifdef wxHAVE_RICHTEXT2
    /// Add/subtract dim2 to/from dim1 if we can convert the unit. Use this to reduce width/height
    /// to correspond to CSS box model content size, since wxRTC2 width and height are external dimensions.
    bool AddDimension(wxTextAttrDimension& dim1, const wxTextAttrDimension& dim2, int sign = 1);
    bool SubtractDimension(wxTextAttrDimension& dim1, const wxTextAttrDimension& dim2);
#endif

    /// Helper subfunction to ParseNodeStyle() parsing graphics oriented styles (image related ones)
    /**
    * @param node = pointer to the OASIS ODF XML node known to contain style definition (either named or default one)
    *
    * @return wxDOCXGraphicsStyle* built from the node's information. Returns NULL if the style type is not supported.\n
    * <b> Notice: caller is responsible for returned objects destruction. </b>
    */
    wxVariant ParseNodeGraphicStyle(const wxXmlNode* node);

    /// Finds the body text and writes it into control, respecting existing styles in the wxRichTextDOCXImportHandler::m_styleSheet field
    /** @return True if document body was found and processed, false otherwise */
    bool ParseContent(const wxXmlNode* const root, wxRichTextParagraphLayoutBox* parent = NULL);

    /// Parses a theme XML file and extracts theme colours and fonts
    bool ParseThemeFile(wxXmlNode* root);

    /// Finds and parses the comment in the raw comment document XML, returning information we need
    bool FindComment(const wxString& id, wxString& text, wxString& author, wxString& initials, wxString& date);

    /// Gets the theme accent colour
    wxColour GetThemeAccentColour(const wxString& themeName, const wxString& accentName);

    /// Loops through all the children of the given node and writes any text found properly styled
    /**
    *  @param xml = node, whose children are to be walked through (recurently)
    *  @param parent = the object into which all underlying objects should be attached
    *  and which should also be registered (in constructors) as their parent object.
    *  @param original_attr = (optional) attributes to be set to all underlying objects.
    *  This is workaround for character styles not supported by wxRichTextParagraphLayoutBox::ApplyStyleSheet().
    *  @sa section @ref caveats
    *  on main documentation page regarding character styles not supported issue
    */
    bool WriteDOCXChildren(const wxXmlNode* const xml,
        wxRichTextCompositeObject** parent,
        int documentDepth,
        const wxRichTextAttr* original_attr = NULL,
        const wxString& currentListStyleName = wxEmptyString,
        int currentListLevel = -1,
        int currentListNumber = 0,
        int* currentListItemChildCount = NULL);

    /// Searches for the branch of child nodes identified by their names sequence
    /**
    * @param node_names = wxArrayString containing sequence of node names to search for
    * @param root = node, with what should the branch (sequence described by the @a node_names) start
    * @return wxXmlNode* which points to the last node of the branch (or NULL, if branch does not exist)
    */
    wxXmlNode * FindXmlBranch(const wxArrayString &node_names,
        wxXmlNode* const root);
        /**
        * This is the overloaded version for const wxXmlNode.\n
        * @copydoc FindXmlBranch()
    */
    const wxXmlNode* FindXmlBranch(const wxArrayString &node_names,
        const wxXmlNode* const root);

    /// Finds a node in the children
    wxXmlNode* FindChildNode(const wxString& name, const wxXmlNode* root) const;

    /// Finds an attribute value in the children
    wxString FindChildAttributeValue(const wxString& nodeName, const wxString& attrName, const wxXmlNode* root) const;

    /// Returns the text under the given node
    wxString GetNodeContent(const wxXmlNode* const node);

    /// Helper method to get human readable description of wxXmlNode type
    /**
    * @param node = wxXmlNode whose type is to be described
    * @return Text identical with the name of the wxXmlNodeType constant corresponding to the node's type.
    */
    const wxString GetTypeDescription(const wxXmlNode * const node) const;

    /// Replace id with actual name
    void ReplaceIdWithName(wxRichTextStyleDefinition* def, wxRichTextFastStyleSheet& sheet, wxList& toDelete);

    /// Delete a list of styles
    void DeleteStyles(wxRichTextFastStyleSheet& sheet, wxList& toDelete);

    /// Gets a readable version of the style name
    /**
    */
    static wxString GetReadableStyleName(const wxString& name);

    /// Processes field text and adds suitable content if recognised.
    /// fieldPart can be "separate" or "end" - some fields don't have "separate".
    bool ProcessField(const wxString& fieldText, wxRichTextCompositeObject* parent, const wxString& fieldPart, const wxRichTextAttr* attr);

    /// Applies the current url/bookmark to the object
    bool ApplyCurrentURL(wxRichTextCompositeObject* parent, wxRichTextObject* obj, const wxRichTextAttr& originalAttr);

    /// Does this paragraph contain a page break?
    bool HasPageBreak(const wxXmlNode* node);

    /// Does this paragraph have significant content before and after this object?
    bool HasContentBeforeAndAfter(wxRichTextParagraph* para, wxRichTextObject* obj);

    /// Detect where in the paragraph a page break is
    bool CountContentBeforeAndAfterPageBreak(wxXmlNode* node, bool& countingBefore, bool& countingAfter, int& contentBeforeCount, int& contentAfterCount);
    bool CountContentBeforeAndAfterPageBreak(wxXmlNode* node, int& contentBeforeCount, int& contentAfterCount);

    /// Use linked styles to see if we can guess what the paragraph was intended to be,
    /// e.g. when splitting a paragraph that has a page break in it
    wxString GuessParagraphStyleFromCharacterStyle(wxRichTextParagraph* para);

    /// Clear hyperlink stack
    void ClearHyperlinks() { m_currentHyperlinkNames.Clear(); }

    /// Push hyperlink onto the stack
    void PushHyperlink(const wxString& url) { m_currentHyperlinkNames.Add(url); }

    /// Pop hyperlink from the stack, if there is one
    wxString PopHyperlink();

    /// Get most recent hyperlink
    wxString GetHyperlinkHead() const;

    /// Take out Jutoh-invalid characters, but not identical to HTML version which is specifically
    /// to massage it for HTML.
    wxString GetValidBookmark(const wxString& bookmark);

    /// Finds the Unicode character for the Wingding symbol,
    /// or returns -1 if not found or not implemented.
    int FindUnicodeForWingding(int w, wxString& missing);

    /// Create mapping from Wingdings to Unicode
    void InitWingdingUnicodeMapping();

    /// Finds the style name for the style id
    wxString FindStyleNameForStyleId(const wxString& id) const;

    /// Finds a default paragraph style name
    wxString GetDefaultParagraphStyleName() const;

    /// Gets the *actual* imported default paragraph style name, if any
    wxString GetImportedDefaultParagraphStyleName() const;

    /// Returns the imported default document attributes, if any
    const wxRichTextAttr& GetDefaultStyle() const { return m_defaultStyle; }

    /// Text being captured for e.g. a field
    const wxString& GetCapturedText() const { return m_capturedText; }

#ifdef wxHAVE_RICHTEXT2
    /// Utilities for cross-references
    wxRichTextReferenceRecord* FindReferenceRecord(const wxString& refName) const;
    wxRichTextReferenceRecord* CreateReferenceRecord(const wxString& refName);
    wxRichTextReferenceRecord* FindOrCreateReferenceRecord(const wxString& refName);
    void DeleteReferenceRecord(const wxString& refName);
    wxRichTextObject* CreateReferenceTag(wxRichTextParagraph* parent, const wxString& refName, const wxString& tagId, bool isStart);
    void ClearReferenceRecords();
    int ResolveBookmarksOrReferences(wxRichTextBuffer& buffer);
    int FixCrossReferences(wxRichTextBuffer& buffer);
    wxRichTextSpecialObjectTemplate* GetRefTemplate() const;
    wxRichTextSpecialObjectTemplate* GetCrossRefTemplate() const;

    /// Deduce outline style from listified-headings
    bool ConvertHeadingsToOutline(wxRichTextStyleSheet* sheet, wxRichTextBuffer& buffer);

    /// Fix contextual spacing: we can't represent it in Jutoh, so create extra styles
    /// with the spacing fixed.
    int FixContextualSpacing(wxRichTextParagraphLayoutBox& buffer);

    /// Reset the contextual spacing flags
    void ResetContextualSpacingFlags();
#endif

    /// Get buffer from obj or m_richTextBuffer
    wxRichTextBuffer* GetBuffer(wxRichTextObject* obj) const;

protected:

   /**
    * We will clear it and construct new objects into it
    */
    wxRichTextBuffer *m_richTextBuffer;

    /// General style sheet updated by each document read by this file handler
    // JACS: no, we'll use the style sheet associated with the buffer, so
    // the calling app has control over it.
    // static wxRichTextStyleSheet m_styleSheet;

    /// Collection of images used in the document content
    // t_wxDOCXImageHashMap m_images;

    wxArrayString   m_imageFilenames;
    wxArrayString   m_imageNames;

    // Maps style id to style name
    wxDOCXStringToStringHashMap m_styleIdToName;

    // Maps style (name) to linked style (id)
    wxDOCXStringToStringHashMap m_styleNameToLinkedStyleId;

    // Maps style (name) to w:numId because this defines the uniqueness of the list instance.
    // If content uses the same style in different places, the w:numId may be overridden in the
    // actual paragraph to make the list instance unique.
    wxDOCXStringToStringHashMap m_styleNameToListNumId;

    // Maps relation id to target (URL, image, etc.)
    wxDOCXStringToStringHashMap m_relationIdToTarget;

    // Maps w:num id to w:abstractNum id
    wxDOCXStringToStringHashMap m_numIndirection;

    // Maps footnote ids to buffers containing footnotes
    wxDOCXStringToBufferHashMap m_footnotes;

    // Maps footnote ids to buffers containing endnotes
    wxDOCXStringToBufferHashMap m_endnotes;

    // Maps themename-accentcolour combined name (e.g. "Office-accent5") to a 6-digit hex colour.
    wxDOCXStringToStringHashMap m_themeColours;

    // Maps a theme name (e.g. "Office") to a font name: headings
    wxDOCXStringToStringHashMap m_themeMajorFonts;

    // Maps a theme name (e.g. "Office") to a font name: body text
    wxDOCXStringToStringHashMap m_themeMinorFonts;

    // The last found font theme name for passing to m_themeMajorFonts, m_themeMinorFonts.
    wxString m_fontTheme;

    // Contains the names of fonts we have identified as headings via the theme information.
    wxArrayString m_headingStyles;

    // Current field text
    wxString m_fieldText;

    // Are we in a field?
    bool    m_inField;

    // For each level, the current list number
#if 0
    int m_listLevelCount[10];
    int m_currentListLevel;
    void ResetListLevels(int from = 0);
#endif
    wxDOCXListStacks    m_listStacks;

    // Numbered heading lists are treated separately, and currently
    // must be output verbatim because we can't handle list items that are far
    // apart.
    int m_headingListLevelCount[10];
    int m_currentHeadingListLevel;
    void ResetHeadingListLevels(int from = 0);

    // Default document attributes
    wxRichTextAttr m_defaultStyle;

    /// Hash map of various sets of graphic attributes related to the included images displaying
    t_wxDOCXGraphicsStyleHash m_graphicsStyleHash;

    /// Scaler for control associated with this buffer
    wxDOCXScaler* m_scaler;

    /// Error log
    wxString m_errorLog;

    /// Whether to import images
    bool m_importImages;

    /// Whether to import relative positions
    bool m_importRelativePositions;

    /// Maximum image width
    int m_maxImageWidth;

    /// Maximum image height
    int m_maxImageHeight;

    /// A scale factor (percentage) for increasing the size of imported vector images
    int m_vectorImageImportScale;

    /// Maximum image to optimize scaling for. E.g. if 800, then only
    /// images with width up to and including 800 will be doubled before shrinking.
    /// -1 or 0 switches off optimization.
    int m_maxImageWidthForOptimization;

    /// Whether to respect the specified image size (otherwise use full or max size)
    bool m_respectSpecifiedImageSize;

    /// Whether to accept Asian font names (after trying non-Asian first)
    bool m_importAsianFonts;

    /// Default face name to use, if not empty
    wxString    m_defaultFaceName;

    /// Default character style
    wxString    m_defaultCharacterStyle;

    /// Default paragraph style
    wxString    m_defaultParagraphStyle;

    /// Default table style
    wxString    m_defaultTableStyle;

    /// Default graphic style
    wxString    m_defaultGraphicStyle;

    /// Current bookmarks to apply to text
    wxArrayString   m_bookmarkStackNames;
    wxArrayString   m_bookmarkStackIds;
    wxArrayInt      m_bookmarkStackUsageCounts;

    /// Completed bookmarks may appear at the same level as a paragraph.
    /// Delay such bookmarks until the next available paragraph to avoid
    /// them being placed at the wrong position, e.g. before a page break.
    wxArrayString   m_delayedBookmarks;

    /// Stack of fields, to deal with nested fields and to cope with e.g.
    /// closing a hyperlink field
    wxDOCXFieldArray    m_fields;

    /// Current hyperlink
    wxArrayString m_currentHyperlinkNames;

    /// Current index entry
    wxString    m_currentIndexEntry;

    /// In index entry
    bool        m_inIndexEntry;

    /// Current context, e.g. document.xml, endnotes.xml
    wxString    m_currentXMLFilename;

#if wxRICHTEXT_DOCX_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
    wxRichTextSpecialObjectTemplates*   m_specialObjectTemplates;
#endif

    // Store a note of where the page breaks come,
    // even if we delete page break information from the content.
    wxRichTextObjectList    m_pageBreaks;

    // Whether this paragraph should contain a page break
    bool                m_pendingParagraphBreak;

    /// The first object after a page break, so we can check where we need
    /// to split a paragraph.
    wxRichTextObject*   m_firstObjectAfterBreak;

    wxProgressNotifier* m_progressNotifier;

#ifdef __WXDEBUG__
    static wxList  sm_visitedNodes;
#endif

    /// For reducing the number of fonts created.
    wxRichTextFontTable m_fontTable;

    /// Fast access to the style sheet during import
    wxRichTextFastStyleSheet    m_fastStyleSheet;

    /// Source filename
    wxString            m_sourceFilename;

    /// Names for image name/image filename mapping read from HTML file
    wxArrayString       m_htmlImageNames;
    wxArrayString       m_htmlImageFilenames;

    /// Mapping from Wingdings to Unicode
    wxArrayInt          m_wingdingMappingFrom;
    wxArrayInt          m_wingdingMappingTo;
    wxArrayString       m_wingdingMappingNames;

    wxRichTextDocumentProperties m_documentProperties;

    wxXmlDocument       m_commentsDocument;

#ifdef wxHAVE_RICHTEXT2
    // Used when reading in conditional formatting within table styles.
    wxRichTextTableTemplates    m_tableTemplates;
#endif
    wxArrayString       m_unrecognisedAttributes;

    wxRichTextDOCXNumberingItemMap  m_numberingMap;

    // Text being captured for e.g. a field
    wxString            m_capturedText;

    // Whether to capture text to m_capturedText
    bool                m_captureText;

    wxString            m_wmfToSVGConverter;

    bool                m_importVectorImagesAsDrawings;

    wxArrayString       m_fontLocalesToImport;

#ifdef wxHAVE_RICHTEXT2
    /// Styles not represented in wxRTC: mainly page/section related
    wxRichTextExtraStyles   m_extraStyles;
#endif

#ifdef wxHAVE_RICHTEXT2
    wxRichTextBibRefDB* m_bibliographyDB;
    wxRichTextStringToReferenceRecordHashMap    m_references;
#endif
    bool                m_importCrossReferences;
    bool                m_applyStyleSheetDefaults;

    wxStringTable*      m_fontSubstitutionTable;
    int                 m_fontSubstitutionMethod;

    bool                m_ensureEssentialParagraphAttributesSet;

    /// String to replace tabs with, consisting of hard spaces
    wxString            m_tabToSpaces;
};

// What constitutes a large image?
#define wxRICHTEXT_DOCX_LARGE_IMAGE_WIDTH    1000
#define wxRICHTEXT_DOCX_LARGE_IMAGE_HEIGHT    1000

// Try to convert a placeable metafile to normal metafile
bool wxDOCXCopyPlaceableToMetafile(const wxString& placeableFilename, wxRect& rect, int& twipsPerInch, wxString& metafilename);

#endif /* WXRICHTEXTDOCXHANDLER_H_ */
