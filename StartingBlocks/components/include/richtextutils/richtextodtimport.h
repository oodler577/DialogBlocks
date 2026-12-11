/////////////////////////////////////////////////////////////////////////////
// Name:        richtextodtimport.h
// Purpose:     ODT (OASIS Open Document) format file handler implementation
// Author:      Pavel Mendl
// Modified by: Julian Smart
// Created:     2009-01-02
// RCS-ID:      $Id$
// Copyright:   (c) Pavel Mendl, Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////
/**
 *  @file richtextodt.h
 *  @brief ODT (OASIS Open Document) format file handler  implementation
 */
/**
 * @mainpage
 * @section notes Several important notes:
 * - This is still the demo version, so style sheet is managed so, that any subsequent reading
 * of the style with the same name and family replaces any previous style of that name and family in the sheet.\n
 * This means, that <b> reading styles.xml and content.xml in this order should display document properly. </b>
 * - Just small part of ODT features is supported currently. Namely supported are italic, bold and underline
 * for character style and indentation and spacing before and after for paragraph styles.
 * - XML nodes are not thoroughly checked for all the attributes. Just attributes empirically deducted to be necessary
 * from sample structure observation are. Should different/new version ODF file change the structure,
 * results are unpredictable.
 * @section fontface Fontface naming and font construction
 * - So far I had to resign on multiplatform support via font family names:
 * wxFont is not passed through wxRichwxRichTextStyleSheet easily and wxFont even does not construct proper font if it gets
 * only font family name. @sa @ref caveats
 * @section caveats Various caveats in present wxRTF library
 * - The original concept of text styling was to just set any style found into wxRichTextODTImportHandler::m_styleSheet
 * and to set any paragraph and character style for wxRichText objects as appropriate.
 * When whole file is loaded, we just apply the style sheet to the topmost buffer. The idea behind is, that each
 * piece of text has names of it's styles set and applying the (both before text and after text
 * collected) styles in style sheet will thus properly style all texts.
 * This works excellent for paragraph styles, but is currently not supported for character styles
 * in wxRTF library. For this reason workaround is implemented by passing attributes as last
 * parameter in wxRichTextODTImportHandler::WriteODTChildren. Should support be added in wxRTF library,
 * this workaround should be removed as well and straighten to the above mentioned concept.
 * - It is unclear, if styles added into style sheet gets destroyed on the sheet destruction. If not, this code must be furnished
 * to prevent memory leakage due to new constructed styles.
 * - wxTextAttrAlignment wxTEXT_ALIGNMENT_JUSTIFIED is not implemented in wxRTF yet. However wxODTHandler sets this alignment where appropriate
 * what results in the (default) left alignment to be used instead of the justified one.
 * - Seems that construction of wxFont based only on the family name does not work properly. At least applying  wxFont::SetFamily(wxFONTFAMILY_ROMAN)
 * on the generic-constructed wxFont object leads to swiss font face (i.e. Serif) even if Sans based fonts are installed. Overall, font face changes
 * are not well supported through the wxRichTextStyleSheet.
 * - <wx/richtext/richtextstyledlg.h> references wxDialog class and some defines (namely wxDEFAULT_DIALOG_STYLE) from the <wx/dialog.h>
 * while not including this <wx/dialog.h> itself. If used standalone, this leads to compiler errors, while placing \#include&nbsp;<wx/dialog.h>
 * just before \#include&nbsp;<wx/richtext/richtextstyledlg.h> calms the situation.
 * - Seems there is disagree (visually) between points in Open Office and points in wxRTF. Empirically looks like n pts (OO) = n+1 pts (wxRTF).
 * So far, due to its empirical character, this correction is not implemented in the wxODT file handler though.
 */

#ifndef WXRICHTEXTODTHANDLER_H_
#define WXRICHTEXTODTHANDLER_H_

#include "wx/richtext/richtextbuffer.h"
#include "wx/richtext/richtextstyles.h"
#include "wx/variant.h"
#include "wx/hashmap.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextodt.h"
#include "datautils/stringtable.h"

class wxProgressNotifier;

#define wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS 1
class wxRichTextSpecialObjectTemplates;
class wxRichTextSpecialObjectTemplate;

// Apply style sheet at end
#define wxRICHTEXT_HANDLER_APPLY_STYLE_SHEET                0x00010000

#define wxRICHTEXT_HANDLER_CHECK_FACENAMES                  0x00020000

// Remove page breaks
#define wxRICHTEXT_HANDLER_REMOVE_PAGE_BREAKS               0x00040000

WX_DECLARE_STRING_HASH_MAP_WITH_DECL( wxString, wxODTStringToStringHashMap,
                                      class WXDLLIMPEXP_RICHTEXT );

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
double GetODTDouble(const wxString &str);

/// Helper class carying ODT attributes of graphics (image so far)
/// supported by this implementation
class wxODTGraphicsStyle;
WX_DECLARE_STRING_HASH_MAP( wxODTGraphicsStyle*, t_wxODTGraphicsStyleHash);
class wxODTGraphicsStyle: public wxObject
{
    DECLARE_DYNAMIC_CLASS(wxODTGraphicsAttr)

    // Definitions of flags member values
#define wxRICHTEXTODTGRAPHICSATTR_FLAG_TOPMARGIN        0x00000001
#define wxRICHTEXTODTGRAPHICSATTR_FLAG_BOTTOMMARGIN     0x00000002
#define wxRICHTEXTODTGRAPHICSATTR_FLAG_LEFTMARGIN       0x00000004
#define wxRICHTEXTODTGRAPHICSATTR_FLAG_RIGHTMARGIN      0x00000008
#define wxRICHTEXTODTGRAPHICSATTR_FLAG_HORIZONTALPOS    0x00000010

    // Values for horizontal position (alignment)
public:
    enum horizontal_pos
    {
        wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_LEFT,
        wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_CENTRE,
        wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_RIGHT,
        wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_FROM_LEFT,
        wxRICHTEXTODTGRAPHICSATTR_HORIZONTAL_FROM_RIGHT,
    };

public:
    /// Default constructor
    /** Just sets all flags to unused position **/
    wxODTGraphicsStyle() :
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

    // Recurrently applies attributes contained in various ODT styles (attribute sets).
    /**
     * Order is based on the GetBaseName() result.
     * Only not yet set attributes apply, already set ones are not overridden by base ones.
     * Always applies the default (named by wxEmptyString) as the last one style.
     * @param style_name = style name used in the hash map (wxString)
     * @param styles_map = actual hash map containing all the named attribute sets (styles)
     * @return True if all the named styles plus default one (named by wxEmptyString) were found,
     * false if some was not found (probably not parsed yet)
     */
    bool ApplyODTGraphicsStyleMergedWithBase(wxString style_name, t_wxODTGraphicsStyleHash styles_map);

    // Recurrently applies attributes contained in the given ODT styles (attribute set).
    /**
     * @param style = style to be applied
     * @return True if at least one attribute was changed, false otherwise.
     */
    bool ApplyODTGraphicsStyle(wxODTGraphicsStyle* style);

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
        flags |= wxRICHTEXTODTGRAPHICSATTR_FLAG_TOPMARGIN;
    }
    void SetBottomMargin(int bottom)
    {
        m_margin.bottom = bottom;
        flags |= wxRICHTEXTODTGRAPHICSATTR_FLAG_BOTTOMMARGIN;
    }
    void SetLeftMargin(int left)
    {
        m_margin.left = left;
        flags |= wxRICHTEXTODTGRAPHICSATTR_FLAG_LEFTMARGIN;
    }
    void SetRightMargin(int left)
    {
        m_margin.right = left;
        flags |= wxRICHTEXTODTGRAPHICSATTR_FLAG_RIGHTMARGIN;
    }
    void SetHorizontalPosition(enum horizontal_pos pos)
    {
        m_horizontal_pos = pos;
        flags |= wxRICHTEXTODTGRAPHICSATTR_FLAG_HORIZONTALPOS;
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
    bool operator==(const wxODTGraphicsStyle& other)
    {
        return this == &other;
    }

public:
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

#ifdef wxHAVE_RICHTEXT2
    wxRichTextAttr  m_attr;
#endif
};

/// Instance of this class converts between ODF (cm), wxRichText objects (tenthes of millimeter)
/// and wxImage (pixels) units for the given window. It offers basic image scaling as well.
class wxODTScaler
{
public:
    /// Constructor grabs scale of the window on it's construction.
    wxODTScaler(wxWindow *window);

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

    /// Converts text in ODT units (centimeters) to corresponding window pixels
    inline int ODTWidthCmToPixels(const wxString& odt) { return (int) (GetODTDouble(odt) * m_width_coef); }
    /// Converts text in ODT units (centimeters) to corresponding window pixels
    inline int ODTHeightCmToPixels(const wxString& odt) { return (int) (GetODTDouble(odt) * m_height_coef); }

    /// Converts text in ODT units (centimeters) to corresponding window pixels
    inline int ODTWidthCmToPixels(double odt) { return (int) (odt * m_width_coef); }
    /// Converts text in ODT units (centimeters) to corresponding window pixels
    inline int ODTHeightCmToPixels(double odt) { return (int) (odt * m_height_coef); }

    /// Returns image (eventually) scaled according to ODT format ("NN.XXcm") size strings
    wxImage ScaleImage(wxImage *image, wxString odt_width, wxString odt_height);

private:
    /// The reference numbers from which all the scaling is derived.
    /// Numbers are taken from the window (via wxWindowDC) in constructor.
    wxCoord m_hpix, m_hmm, m_wpix, m_wmm;

    /// Scaling factors from ODT to pixels
    double m_height_coef, m_width_coef;
};

DECLARE_VARIANT_OBJECT(wxODTGraphicsStyle)

/// Parsing result is returned as universal variable for any kind of style
typedef wxVariant wxRichTextODTParseStyleResult;

class wxXmlNode; // Just forward declaration of library classes to allow for pointer use
class wxZipEntry;
WX_DECLARE_STRING_HASH_MAP( wxRichTextImageBlock*, t_wxODTImageHashMap);

#ifdef wxHAVE_RICHTEXT2

// Stores information about references so we can
// decide what should be implemented with references and what with
// bookmarks. Used by import handlers.

class wxRichTextReferenceRecord
{
public:
    // Type
    enum { Unknown, Bookmark, Reference, Sequence };

    wxRichTextReferenceRecord() { m_startObject = NULL; m_endObject = NULL; m_usageCount = 0; m_delayingStart = false; m_delayingEnd = false; m_type = Unknown; }

    wxRichTextObject*   m_startObject;
    wxRichTextObject*   m_endObject;
    int                 m_usageCount; // used by REF fields
    wxString            m_id; // the id for matching a pair of bookmarks - not the actual bookmark name
    bool                m_delayingStart; // we need to create the start tag when processing delayed tags
    bool                m_delayingEnd; // we need to create the end tag when processing delayed tags
    int                 m_type;
};

WX_DECLARE_STRING_HASH_MAP_WITH_DECL( wxRichTextReferenceRecord*, wxRichTextStringToReferenceRecordHashMap,
                                      class WXDLLIMPEXP_RICHTEXT );

/// Utilities for importing cross-references

class wxRichTextReferenceUtilities
{
public:
    static wxRichTextReferenceRecord* FindReferenceRecord(const wxRichTextStringToReferenceRecordHashMap& references, const wxString& refName);
    static wxRichTextReferenceRecord* CreateReferenceRecord(wxRichTextStringToReferenceRecordHashMap& references, const wxString& refName);
    static wxRichTextReferenceRecord* FindOrCreateReferenceRecord(wxRichTextStringToReferenceRecordHashMap& references, const wxString& refName);
    static void DeleteReferenceRecord(wxRichTextStringToReferenceRecordHashMap& references, const wxString& refName);
    static wxRichTextObject* CreateReferenceTag(wxRichTextParagraph* parent, const wxString& refName, const wxString& tagId, bool isStart);
    static void ClearReferenceRecords(wxRichTextStringToReferenceRecordHashMap& references);
    static int ResolveBookmarksOrReferences(wxRichTextStringToReferenceRecordHashMap& references, wxRichTextBuffer& buffer);
    static int FixCrossReferences(wxRichTextStringToReferenceRecordHashMap& references, wxRichTextBuffer& buffer);
    static wxRichTextSpecialObjectTemplate* GetRefTemplate();
    static wxRichTextSpecialObjectTemplate* GetCrossRefTemplate();

    /// Deduce outline style from listified-headings (for Word only)
    static bool ConvertHeadingsToOutline(wxRichTextStyleSheet* sheet, wxRichTextBuffer& buffer, wxRichTextExtraStyles& extraStyles);
    static int ConvertHeadingsToOutlineHelper(wxRichTextStyleSheet* sheet, wxRichTextBuffer& buffer,
                const wxString& headingPattern, wxArrayInt& outlineStatus, wxRichTextExtraStyles& extraStyles);

    /// Deduce outline enabled/disabled status by whether any outline element is enabled (ODT only)
    static bool IsOutlineEnabled(wxRichTextOutlineStyle& outline);
};

#endif
    // wxHAVE_RICHTEXT2

class wxRichTextODTImportHandler: public wxRichTextFileHandler
{
    
public:

    // Whether to use font substitutions on import
    enum { FontSubstitution_None = 0, FontSubstitution_Always = 1, FontSubstitution_IfFontNotFound = 2,
        FontSubstitution_Minimal = 3, FontSubstitution_Compatibility = 4 };

    /// Constructor
    wxRichTextODTImportHandler(const wxString& name = wxEmptyString, const wxString& ext =
        wxEmptyString, int type = 0) :
    wxRichTextFileHandler(name, ext, type)
    {
        Init();
    }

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

    /// Whether to respect the image size specified in the ODT file
    bool GetRespectSpecifiedImageSize() const { return m_respectSpecifiedImageSize; }
    void SetRespectSpecifiedImageSize(bool b) { m_respectSpecifiedImageSize = b; }

    /// A scale factor for increasing the size of imported vector images
    int GetVectorImageImportScale() const { return m_vectorImageImportScale; }
    void SetVectorImageImportScale(int scale) { m_vectorImageImportScale = scale; }

    /// Load an image that has previously been extracted to a file
    bool LoadImageFromFile(const wxString& graphicName, const wxString& name, wxRichTextImageBlock& imageBlock, wxString& svgFilename, int width, int height, bool loadDirectly = false);

    /// Strip the #XYZ suffix that we used to make it unique
    static wxString GetRootImageName(const wxString& imageName);

    /// Whether to import cross-references and reference marks
    bool GetImportCrossReferences() const { return m_importCrossReferences; }
    void SetImportCrossReferences(bool b) { m_importCrossReferences = b; }

    /// Whether to move character formatting from paragraph styles to character
    /// styles to be consistent with Word, Jutoh etc.
    bool GetRemoveDirectCharacterFormattingFromParagraphStyles() const { return m_removeDirectCharacterFormattingFromParagraphStyles; }
    void SetRemoveDirectCharacterFormattingFromParagraphStyles(bool b) { m_removeDirectCharacterFormattingFromParagraphStyles = b; }


#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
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

    /// Document properties
    const wxRichTextDocumentProperties& GetDocumentProperties() const { return m_properties; }
    wxRichTextDocumentProperties& GetDocumentProperties() { return m_properties; }
    void SetDocumentProperties(const wxRichTextDocumentProperties& properties) { m_properties = properties; }

#ifdef wxHAVE_RICHTEXT2
    /// Styles not represented in wxRTC: mainly page/section related
    const wxRichTextExtraStyles& GetExtraStyles() const { return m_extraStyles; }
    wxRichTextExtraStyles& GetExtraStyles() { return m_extraStyles; }
    void SetExtraStyles(const wxRichTextExtraStyles& styles) { m_extraStyles = styles; }

    wxRichTextStringToReferenceRecordHashMap& GetReferencesHashMap() { return m_references; }
#endif

    /// Use progress notifier to notify app about progress.
    virtual bool Notify(const wxString& msg);

    /// For reducing the number of fonts created
    wxRichTextFontTable& GetFontTable() { return m_fontTable; }

    /// Sets the original filename
    void SetSourceFilename(const wxString& sourceFilename) { m_sourceFilename = sourceFilename; }
    const wxString& GetSourceFilename() const { return m_sourceFilename; }

    /// Load name -> filename map from HTML file
    bool LoadHtmlImageMapping(const wxString& sourceFilename);

    /// Do we have an HTML image mapping?
    bool HasHtmlImageMapping() const;

    /// Find the image filename for the HTML version of the file, for the given image name
    wxString GetHtmlImageForName(const wxString& name) const;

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

    /// Convert a WMF to an SVG if possible.
    bool ConvertWMFToSVG(const wxString& wmfFilename, wxString& svgFilename);

    /// Set the mode whereby the found default attributes will be applied to the stylesheet
    /// property "DefaultAttributes". Normally this is OFF.
    void SetApplyStyleSheetDefaults(bool b) { m_applyStyleSheetDefaults = b; }
    bool GetApplyStyleSheetDefaults() const { return m_applyStyleSheetDefaults; }

    /// A font substitution table
    wxStringTable* GetFontSubstitutionTable() const { return m_fontSubstitutionTable; }
    void SetFontSubstitutionTable(wxStringTable* table) { m_fontSubstitutionTable = table; }

    /// FontSubstitution_None = 0, FontSubstitution_Always = 1, FontSubstitution_IfFontNotFound = 2
    int GetFontSubstitutionMethod() const { return m_fontSubstitutionMethod; }
    void SetFontSubstitutionMethod(int method) { m_fontSubstitutionMethod = method; }

    /// Substitute font
    wxString SubstituteFont(const wxString& facename, const wxArrayString& systemFonts, wxStringTable* fallbackTable);

    /// Retain compatibility with old code that set 'essential attributes' for all paragraph styles
    //// (face name and point size) which isn't really necessary.
    bool GetEnsureEssentialParagraphAttributesSet() const { return m_ensureEssentialParagraphAttributesSet; }
    void SetEnsureEssentialParagraphAttributesSet(bool b) { m_ensureEssentialParagraphAttributesSet = b; }

#ifdef wxHAVE_RICHTEXT2
    /// Parse a table
    bool ParseTable(wxXmlNode* node, wxRichTextCompositeObject* parent);
    bool ParseTableRow(wxRichTextTable* table, wxXmlNode* rowNode, int row,
        const wxRichTextAttrArray& columnDefinitions, wxRichTextCompositeObject* parent);

    /// Splits number from units and returns a dimension in suitable units. Don't allow points
    /// by default (convert them to tenths of a mm) because the UI isn't always up to it yet.
    static wxTextAttrDimension ParseRichTextDimension(const wxString& dim, bool allowPoints = false);

    /// Parses border style
    static wxTextAttrBorder ParseBorder(const wxString& borderValue);
#endif

    /// Set the number of hard spaces to replace tabs with
    void SetTabsToSpaces(int n);

protected:
    enum result
    {
        wxODTHANDLER_RESULT_FAILURE,
            wxODTHANDLER_RESULT_POSTPONED,
            wxODTHANDLER_RESULT_DONE
    };
    
protected:
#if wxUSE_STREAMS
    /// Loads *.xml ODT internal file (e.g. content.xml) from the stream so far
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
    int CleanUpBuffer(wxRichTextBuffer* actualBuffer, wxRichTextParagraphLayoutBox* buffer,
        wxArrayString& paragraphMappingFrom,
        wxArrayString& paragraphMappingTo,
        wxArrayString& characterMappingFrom,
        wxArrayString& characterMappingTo);

    /// Searches through the whole XML tree and transcripts any valid supported styles found into wxRichTextODTImportHandler::m_styleSheet field
    /**
    * @param root = root of the XML tree containing OASIS ODF format style descriptions
    * @return number of styles actually found
    */
    int ParseStyles(wxXmlNode* root);
    
    /// Process single OASIS ODF XML node for style definition
    /**
    * If the node contains some supported style definition, it transfers its attributes into wxRichTextODTImportHandler::m_styleSheet field.
    * @param node = pointer to the OASIS ODF XML node to be processed
    * @return True if the node contained supported style definition and was thus processed, false otherwise
    */
    bool ParseNodeForStyles(wxXmlNode* node);
    
    /// Compose wxRichTextStyleDefinition out of single OASIS ODF XML style-describing node
    /**
    * @param node = pointer to the OASIS ODF XML node known to contain style definition (either named or default one)
    *
    * @return wxRichTextODTParseStyleResult built from the node's information. Returns NULL if the style type is not supported.\n
    * <b> Notice: caller is responsible for returned objects destruction. </b>
    */
    wxRichTextODTParseStyleResult ParseNodeStyle(wxXmlNode* node);
    
    /// Helper subfunction to ParseNodeStyle() parsing text oriented styles (paragraph and character ones)
    /**
    * @param node = pointer to the OASIS ODF XML node known to contain style definition (either named or default one)
    *
    * @return wxRichTextStyleDefinition* built from the node's information. Returns NULL if the style type is not supported.\n
    * <b> Notice: caller is responsible for returned objects destruction. </b>
    */
    wxRichTextODTParseStyleResult ParseNodeTextStyle(wxXmlNode* node);

    /// Parse an outline or list level specification
    bool ParseListLevel(wxXmlNode* listStyleNode, wxRichTextAttr& levelAttr, wxString& numPrefix, wxString& numSuffix,
        int& displayLevels);

#ifdef wxHAVE_RICHTEXT2    
    /// Parse a master page style
    bool ParseMasterPageStyle(wxXmlNode* masterStyleNode, wxRichTextMasterPageStyle& style);

    /// Parse a page layout style
    bool ParsePageLayoutStyle(wxXmlNode* pageLayoutNode, wxRichTextPageLayoutStyle& style);
#endif

    /// Parse paragraph styles
    void ParseParagraphStyleProperties(wxXmlNode* node, wxRichTextAttr& attr, const wxString& family
#ifdef wxHAVE_RICHTEXT2
            , wxRichTextProperties* properties = NULL
#endif
        );

    /// Helper subfunction to ParseNodeStyle() parsing graphics oriented styles (image related ones)
    /**
    * @param node = pointer to the OASIS ODF XML node known to contain style definition (either named or default one)
    *
    * @return wxODTGraphicsStyle* built from the node's information. Returns NULL if the style type is not supported.\n
    * <b> Notice: caller is responsible for returned objects destruction. </b>
    */
    wxRichTextODTParseStyleResult ParseNodeGraphicStyle(wxXmlNode* node);
    
    /// Finds the body text and writes it into control, respecting existing styles in the wxRichTextODTImportHandler::m_styleSheet field
    /** @return True if document body was found and processed, false otherwise */
    bool ParseContent(wxXmlNode* root,
        wxRichTextParagraphLayoutBox* parent = NULL);
    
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
    bool WriteODTChildren(wxXmlNode* xml,
        wxRichTextCompositeObject** parent,
        const wxRichTextAttr* original_attr = NULL,
        const wxString& currentListStyleName = wxEmptyString,
        int currentListLevel = -1,
        int currentListNumber = 0,
        int* currentListItemChildCount = NULL);

    /// Apply the specified alignment to the parent paragraph, in order to align an object.
    bool ApplyAlignmentToParentParagraph(wxRichTextParagraph* para, wxTextAttrAlignment alignment);

    void ParseMetadata(wxXmlNode* root);
    
    /// Searches for the branch of child nodes identified by their names sequence
    /**
    * @param node_names = wxArrayString containing sequence of node names to search for
    * @param root = node, with what should the branch (sequence described by the @a node_names) start
    * @return wxXmlNode* which points to the last node of the branch (or NULL, if branch does not exist)
    */
    wxXmlNode * FindXmlBranch(const wxArrayString &node_names, wxXmlNode* root);

#if 0
        /**
        * This is the overloaded version for const wxXmlNode.\n
        * @copydoc FindXmlBranch()
    */
    wxXmlNode* FindXmlBranch(const wxArrayString &node_names, wxXmlNode* root);
#endif

    /// Finds a node in the children
    wxXmlNode* FindChildNode(const wxString& name, wxXmlNode* root) const;

    /// Finds a node
    wxXmlNode* FindNode(const wxString& name, wxXmlNode* root) const;

    /// Finds an attribute value in the children
    wxString FindChildAttributeValue(const wxString& nodeName, const wxString& attrName, wxXmlNode* root) const;

    /// Finds the text for the given child, if any
    wxString GetChildText(const wxString& nodeName, wxXmlNode* root) const;
    /// Finds the text in multiple nodes of the same name, and appends using the given separator.
    wxString GetChildrenText(const wxString& nodeName, wxXmlNode* root, const wxString& sep = wxT(",")) const;
    wxString GetChildText(wxXmlNode* node) const;

    /// Take out Jutoh-invalid characters, but not identical to HTML version which is specifically
    /// to massage it for HTML.
    wxString GetValidBookmark(const wxString& bookmark, bool exceptHash = false);

    /// Take out Jutoh-invalid characters, but not identical to HTML version which is specifically
    /// to massage it for HTML.
    wxString GetValidURL(const wxString& url);

    /// Get the correct font family name with reference to the mapping (from style:font-face declarations)
    wxString GetFontFamilyName(const wxString& fontName) const;

    /// Helper method to get human readable description of wxXmlNode type
    /**
    * @param node = wxXmlNode whose type is to be described
    * @return Text identical with the name of the wxXmlNodeType constant corresponding to the node's type.
    */
    const wxString GetTypeDescription(wxXmlNode *node) const;
    
    /// Gets a readable version of the style name
    /**
    */
    static wxString GetReadableStyleName(const wxString& name);

    /// Pushes the character style onto the stack if it's not empty;
    /// returns false if empty
    bool PushCharacterStyle(const wxString& name);

    /// Pops the character style from the stack
    void PopCharacterStyle();

    /// Combines character attributes in the stack, if there are any.
    /// Returns true if there were attributes.
    bool CombineCharacterStyles(wxRichTextAttr& attr);

    /// Returns the default paragraph style name: first found/Standard/Normal.
    wxString GetDefaultParagraphStyleName();

    // Text being captured for e.g. a field
    const wxString& GetCapturedText() const { return m_capturedText; }

    // Whether to capture text to m_capturedText
    bool GetCaptureText() const { return m_captureText; }
    void SetCaptureText(bool b) { m_captureText = b; }

#ifdef wxHAVE_RICHTEXT2
    /// Add/subtract dim2 to/from dim1 if we can convert the unit. Use this to reduce width/height
    /// to correspond to CSS box model content size, since wxRTC2 width and height are external dimensions.
    bool AddDimension(wxTextAttrDimension& dim1, const wxTextAttrDimension& dim2, int sign = 1);
    bool SubtractDimension(wxTextAttrDimension& dim1, const wxTextAttrDimension& dim2);

    /// Convert from Jutoh to ODT size.
    /// Images: Jutoh size is image size, ODT size includes padding
    /// Text boxes and tables: Jutoh size is everything including margins and padding,
    ///   ODT size includes padding only.
    bool AdjustSize(wxRichTextAttr& attr, bool isImage);
    bool AdjustSize(double& widthCm, double& heightCm, const wxRichTextAttr& attr, bool isImage);
#endif

    /// Converts a bullet style from an ODT number format to wxRTC format
    static int ParseNumberFormat(const wxString& numFormat);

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
    // t_wxODTImageHashMap m_images;

    wxArrayString   m_imageFilenames;
    wxArrayString   m_imageNames;
    
    /// Hash map of various sets of graphic attributes related to the included images displaying
    t_wxODTGraphicsStyleHash m_graphicsStyleHash;
    
    /// Scaler for control associated with this buffer
    wxODTScaler* m_scaler;

    /// Error log
    wxString m_errorLog;

    /// Whether to import images
    bool m_importImages;

    /// Maximum image width
    int m_maxImageWidth;

    /// Maximum image height
    int m_maxImageHeight;

    /// Maximum image to optimize scaling for. E.g. if 800, then only
    /// images with width up to and including 800 will be doubled before shrinking.
    /// -1 or 0 switches off optimization.
    int m_maxImageWidthForOptimization;

    /// Whether to respect the specified image size (otherwise use full or max size)
    bool m_respectSpecifiedImageSize;

    /// A scale factor (percentage) for increasing the size of imported vector images
    int m_vectorImageImportScale;

    /// Whether to import cross-references and ref marks
    bool m_importCrossReferences;

    /// Whether to move character formatting from paragraph styles to character
    /// styles to be consistent with Word, Jutoh etc.
    bool m_removeDirectCharacterFormattingFromParagraphStyles;

    /// Default face name to use, if not empty
    wxString    m_defaultFaceName;

    /// Default styles
    wxRichTextAttr  m_defaultParagraphAttr;
    wxRichTextAttr  m_defaultCharacterAttr;
    wxRichTextAttr  m_defaultTableAttr;
    wxRichTextAttr  m_defaultTableRowAttr;
    wxRichTextAttr  m_defaultTableColumnAttr;
    wxRichTextAttr  m_defaultTableCellAttr;
    wxString        m_defaultPageLayoutName;

    /// Default paragraph style found in styles.xml, if any
    wxString        m_foundDefaultParagraphStyle;

    /// Current bookmarks to apply to text
    wxArrayString   m_bookmarkStackNames;
    wxArrayInt      m_bookmarkStackUsageCounts;

    /// Current index entry
    wxString    m_currentIndexEntry;

    /// Current index key1
    wxString    m_currentIndexKey1;

    /// Current index key2
    wxString    m_currentIndexKey2;

    /// Current index key3
    wxString    m_currentIndexKey3;

    /// In index entry
    bool        m_inIndexEntry;

#if wxRICHTEXT_ODT_IMPORT_HANDLER_HANDLE_SPECIAL_OBJECTS
    wxRichTextSpecialObjectTemplates*   m_specialObjectTemplates;
#endif

    // Store a note of where the page breaks come,
    // even if we delete page break information from the content.
    wxRichTextObjectList    m_pageBreaks;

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

    /// A stack of character styles, to parse nested styles.
    wxArrayString       m_characterStyleStack;

    /// Maps font names to actual family names
    wxODTStringToStringHashMap m_fontNameMapping;

    /// Maps image file names to graphic names, so we
    /// give copied images the same name.
    wxODTStringToStringHashMap  m_imageFileNameToGraphicNameMapping;

    /// Maps paragraph style name to style:list-style-name value: an empty value
    /// means "empty paragraph style name" in the outline style, and that
    /// in turn indicates that the outline style is not to be used.
    wxODTStringToStringHashMap  m_paragraphStyleNameToListStyleNameMapping;

    wxStringTable*      m_fontSubstitutionTable;
    int                 m_fontSubstitutionMethod;

    wxRichTextDocumentProperties m_properties;

    // Text being captured for e.g. a field
    wxString            m_capturedText;

    // Whether to capture text to m_capturedText
    bool                m_captureText;

    wxString            m_wmfToSVGConverter;

    bool                m_importVectorImagesAsDrawings;
    bool                m_importRelativePositions;

    bool                m_applyStyleSheetDefaults;

    bool                m_ensureEssentialParagraphAttributesSet;

    // A note of outline heading styles as we find them
    wxArrayString       m_outlineHeadingStyles;

#ifdef wxHAVE_RICHTEXT2
    /// Styles not represented in wxRTC: mainly page/section related
    wxRichTextExtraStyles   m_extraStyles;

    /// Store reference information to distinguish references from bookmarks
    /// (Jutoh bookmarks aren't powerful enough to use for cross-referencing spans of content)
    wxRichTextStringToReferenceRecordHashMap    m_references;
#endif

    /// String to replace tabs with, consisting of hard spaces
    wxString            m_tabToSpaces;
};

// What constitutes a large image?
#define wxRICHTEXT_ODT_LARGE_IMAGE_WIDTH    1000
#define wxRICHTEXT_ODT_LARGE_IMAGE_HEIGHT    1000

#endif /* WXRICHTEXTODTHANDLER_H_ */
