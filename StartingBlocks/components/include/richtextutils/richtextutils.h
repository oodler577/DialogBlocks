/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils.h
// Purpose:     Utility functions and classes in support of wxRichTextCtrl
// Author:      Julian Smart
// Modified by:
// Created:     2007-06-07
// RCS-ID:      $Id: richtextutils.h,v 1.6 2008/01/25 14:32:57 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _RICHTEXTUTILS_H_
#define _RICHTEXTUTILS_H_

#include "wx/richtext/richtextstyles.h"
#include "wx/dynarray.h"

#if wxUSE_DATAOBJ
#include "wx/dataobj.h"
#endif

#include "wx/variant.h"

#if wxCHECK_VERSION(2,9,0)
#include "wx/colourdata.h"
#endif

// If we use wxDF_HTML in wxWidgets 2.8.12, we will need to
// fix clipbrd.cpp, dataobj.cpp for wxMSW and wxGTK.
#if 1 // wxCHECK_VERSION(3,1,0) || defined(__WXMSW__)
#define wxUSE_HTML_CLIPBOARD 1
#else
#define wxUSE_HTML_CLIPBOARD 0
#endif

#if defined(__WXMSW__)
#define wxUSE_NATIVE_CLIPBOARD 1
#else
#define wxUSE_NATIVE_CLIPBOARD 0
#endif

#include "datautils/datautils.h"

// Advanced attributes that we couldn't fit in wxRichTextAttr;
// stored in an object or style's properties.
#include "richtextutils/richtextadvancedattr.h"

#if !wxCHECK_VERSION(2,9,0) && !defined(wxHAVE_RICHTEXT2)
WX_DECLARE_USER_EXPORTED_OBJARRAY(wxRichTextRange, wxRichTextRangeArray, WXDLLIMPEXP_RICHTEXT);
#endif

class wxDataInputStreamEx;
class wxDataStreamHelper;
class wxImageBlock;
class wxStringTable;
class wxRichTextSpecialObjectTemplates;
class wxXmlNode;
class wxConfigBase;
class wxRichTextFormattingDialog;
class wxRichTextFastStyleSheet;
class wxZipInputStream;

bool stWriteRichTextStyleSheet(wxRichTextStyleSheet* sheet, wxOutputStream& stream, wxDataOutputStream& dataStream);
bool stWriteRichTextStyle(wxRichTextStyleDefinition* style, wxOutputStream& stream, wxDataOutputStream& dataStream);
bool stWriteRichTextAttributes(const wxRichTextAttr& attr, wxOutputStream& stream, wxDataOutputStream& dataStream);
bool stWriteRichTextBoxAttributes(const wxRichTextAttr& attr, wxOutputStream& stream, wxDataOutputStream& dataStream);

bool stReadRichTextStyleSheet(wxRichTextStyleSheet* sheet, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, wxStringTable* fontSubstitutions = NULL);
wxRichTextStyleDefinition* stReadRichTextStyle(wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode);
bool stReadRichTextAttributes(wxRichTextAttr& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode);
bool stReadTextBoxAttributes(wxRichTextAttr& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode);

/// Add a plausible default set of styles. Pass -1 for normalTextSize if you
/// don't want the normal style size to be hard-coded. Warning: some code
/// may depend on the normal style having a specific size.
void stAddDefaultParagraphStyles(wxRichTextStyleSheet* sheet, int normalTextSize = 12);

/// Is this string XML, or plain text?
bool stIsXML(const wxString& value);

/// Append an array of paragraphs in plain text form to the XML content, returning new XML content
wxString stAppendParagraphsToRichTextXML(const wxString& content, const wxArrayString& paragraphs, const wxString& styleName,
                                         wxRichTextStyleSheet* styleSheet = NULL);

/// Returns true if attr has the same attributes as compareWith.
/// attr has potentially a range of attributes, whereas compareWith specifies one or more
/// attributes of interest.
bool stHasSameAttributes(const wxRichTextAttr& attr, const wxRichTextAttr& compareWith);

/// Returns the range of content that has the same attributes as those at position pos, taking into account
/// only the attributes in compareWith
wxRichTextRange stGetRangeWithSameAttributes(wxRichTextCtrl* richTextCtrl, long pos, const wxRichTextAttr& compareWith);

/// Replace face name with current name for platform
bool stFixFaceName(wxString& facename);

enum wxRichTextStyleType { RichTextStyle_Unknown, RichTextStyle_Character, RichTextStyle_Paragraph, RichTextStyle_List, RichTextStyle_Box } ;

// TODO: move other functions into this class
class RichTextUtilities
{
public:

    /// Gets the plain text from a wxRichTextCtrl XML string
    static wxString RichTextXMLToPlainText(const wxString& xml);

    /// Gets the plain text from a buffer
    static wxString RichTextBufferToPlainText(const wxRichTextParagraphLayoutBox& buffer, const wxRichTextRange& range = wxRichTextRange(-1, -1), bool includeFootnotes = false);

    /// Gets the plain text from a buffer, taking into account ranges and, where possible, fields.
    /// By default, this recurses so would e.g. find all the text in a box or table in the paragraph.
    /// Passing true for omitFinalNewline emulates original wxRichTextBuffer behaviour.
    static wxString GetTextForRange(wxRichTextObject* obj, const wxRichTextRange& range, bool includeFootnotes = false, bool recurse = true,
        bool omitFinalNewline = false);

    /// Gets the plain text from a buffer, taking into account ranges and, where possible, fields.
    /// This does not recurse.
    static wxString GetTextForRangeNoRecursion(wxRichTextObject* obj, const wxRichTextRange& range);

    /// Gets the plain text from the top-level of a paragraph layout box, filling embedded containers, fields, images
    /// etc. with spaces.
    static wxString GetTextForRangeTopLevel(wxRichTextParagraphLayoutBox& box, const wxRichTextRange& range);

    /// Gets the plain text from a buffer preserving wxRTC positions
    static wxString RichTextBufferToPlainTextPreservingPositions(const wxRichTextBuffer& buffer);

    /// Gets the plain text from a paragraph preserving wxRTC positions
    static wxString RichTextParagraphToPlainTextPreservingPositions(const wxRichTextParagraph& paragraph, int padWithChar = 1);

    /// Gets the plain text from a buffer recursively, one paragraph at a time
    static wxString RichTextBufferToPlainTextFlattening(const wxRichTextBuffer& buffer);

    /// Gets the container object and position for an index into flattened text
    static bool RichTextBufferFromPlainTextFlattened(const wxRichTextBuffer& buffer, long globalPos, wxRichTextObject** container, long* position);

    /// Get the text for the paragraph object, without needing ranges to be up to date.
    static wxString GetTextForParagraph(wxRichTextParagraph* para);

    /// Get the text for the object.
    static wxString GetTextForObject(wxRichTextObject* obj);

    /// Get the text before the given object.
    static wxString GetTextForParagraphBefore(wxRichTextParagraph* para, wxRichTextObject* obj, bool inclusive = false);

    /// Get the text after the given object.
    static wxString GetTextForParagraphAfter(wxRichTextParagraph* para, wxRichTextObject* obj, bool inclusive = false);

    /// Get the text between the two objects, for the whole parent and not just within a paragraph.
    static wxString GetTextBetween(wxRichTextObject* first, wxRichTextObject* last, bool inclusive = false);

    /// Gets the top-level paragraph object that contains this object
    static wxRichTextParagraph* GetTopLevelParagraph(wxRichTextObject* obj);

    /// Does this paragraph only contain whitespace?
    static bool IsOnlyWhiteSpace(wxRichTextParagraph* para);

    /// Find a style of a given type
    static wxRichTextStyleDefinition* FindStyle(wxRichTextStyleType styleType, wxRichTextStyleSheet* sheet, const wxString& name);

    /// Convert "P", "C", "B", "L" to style type
    static wxRichTextStyleType StyleTypeStringToInt(const wxString& t);

    /// Merge the styles in source sheet to destination sheet, overriding if override is true.
    static bool MergeStyleSheets(wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* destSheet,
        bool overrideExisting = true, bool automaticOnly = false, bool deleteNonAutomaticStylesFirst = false);
    
    /// Given source buffer (e.g. clipboard contents), destination buffer, a user style sheet (e.g. current project style sheet),
    /// the clipboard style sheet, and the current document style sheet, updates the source buffer style names
    /// and adds new automatic styles to the current document style sheet if necessary.
    /// Suitable for clipboard operations and more comprehensive than other Merge... functions.
    /// Can call this will multiple clipboard source buffers, and will look in each one for styles
    /// that need to be merged.
    static bool MergeStylesAndFixBufferIncludingNonAutomaticStyles(
                  wxRichTextStyleSheet* sourceSheet,
                  wxRichTextBuffer& sourceBuffer,
                  wxRichTextStyleSheet* projectStyleSheet /* no auto styles */,
                  wxRichTextStyleSheet* mergedStyleSheet /* contains project styles + auto styles */);

    // Helper for MergeStylesAndFixBufferIncludingNonAutomaticStyles: collects mappings between
    // original styles and newly pasted styles, creating styles in the destination style sheet
    // if necessary.
    static int MergeStylesAndFixBufferIncludingNonAutomaticStyles_CollectMappings(
                    wxRichTextStyleSheet* sourceSheet,
                    wxRichTextBuffer& sourceBuffer,
                    wxRichTextStyleSheet* projectStyleSheet /* no auto styles */,
                    wxRichTextStyleSheet* mergedStyleSheet /* contains project styles + auto styles */,
                    wxArrayString& mappingParaFrom, wxArrayString& mappingParaTo,
                    wxArrayString& mappingCharFrom, wxArrayString& mappingCharTo,
                    wxArrayString& mappingBoxFrom, wxArrayString& mappingBoxTo,
                    wxArrayString& mappingListFrom, wxArrayString& mappingListTo
                  );

    // Helper for MergeStylesAndFixBufferIncludingNonAutomaticStyles: applies style mappings to
    // the buffer for it to be correct in its new location.
    static int MergeStylesAndFixBufferIncludingNonAutomaticStyles_ApplyMappings(
                    wxRichTextStyleSheet* sourceSheet,
                    wxRichTextBuffer& sourceBuffer,
                    wxRichTextStyleSheet* projectStyleSheet /* no auto styles */,
                    wxRichTextStyleSheet* mergedStyleSheet /* contains project styles + auto styles */,
                    wxArrayString& mappingParaFrom, wxArrayString& mappingParaTo,
                    wxArrayString& mappingCharFrom, wxArrayString& mappingCharTo,
                    wxArrayString& mappingBoxFrom, wxArrayString& mappingBoxTo,
                    wxArrayString& mappingListFrom, wxArrayString& mappingListTo
                  );

    /// Add base styles, if any, to destination two sheets from source sheet
    static int AddParagraphBaseStyles(const wxString& immediateBaseStyle, wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* sheet1, wxRichTextStyleSheet* sheet2);

    /// Add base styles, if any, to destination two sheets from source sheet
    static int AddListBaseStyles(const wxString& immediateBaseStyle, wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* sheet1, wxRichTextStyleSheet* sheet2);

    /// Add base styles, if any, to destination two sheets from source sheet
    static int AddCharacterBaseStyles(const wxString& immediateBaseStyle, wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* sheet1, wxRichTextStyleSheet* sheet2);

#if wxHAVE_RICHTEXT2
    /// Add base styles, if any, to destination two sheets from source sheet
    static int AddBoxBaseStyles(const wxString& immediateBaseStyle, wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* sheet1, wxRichTextStyleSheet* sheet2);
#endif

    /// Creates styles where missing in the original buffer. Add styles to sheet; referenceSheet may contain
    /// a normal/default style we can use.
    static bool RestoreMissingStyles(wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet, wxRichTextStyleSheet* referenceSheet);

    /// Merge the source sheet with a current, merged sheet that contains automatic styles.
    /// Deletes the automatic styles first.
    static bool MergeStyleSheet(wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* mergedSheet);

    /// Merge the styles in source sheet to destination sheet, overriding if override is true.
    /// Can determine which kinds of styles end up in the destination.
    static bool MergeStyleSheetsEx(wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* destSheet,
        bool overrideExisting = true, bool mergeAutomatic = true, bool mergeNonAutomatic = true, bool copyBaseStyles = false);

    /// Compute a style sheet that contains the styles that are in newer but not in older.
    /// Returns true if there are any differences.
    static bool ComputeStyleSheetDifferences(wxRichTextStyleSheet* olderSheet, wxRichTextStyleSheet* newerSheet, wxRichTextStyleSheet* destSheet);

    /// If we're pasting from a different project, and non-automatic styles are missing
    /// from our destination (project) sheet, then add them from our source sheet.
    /// If overrideStyles is true, existing styles in the destination will be overridden by the styles in the source.
    static int AddStylesFromForeignBuffer(
                    wxRichTextBuffer& sourceBuffer,
                    wxRichTextStyleSheet* sourceSheet,
                    wxRichTextStyleSheet* projectStyleSheet /* no auto styles */,
                    bool overrideStyles = false);

    /// Append a buffer at the end of another buffer
    static bool AppendBuffer(const wxRichTextParagraphLayoutBox& sourceBuffer, wxRichTextParagraphLayoutBox& destBuffer);

    /// Insert a buffer in front of this object
    static bool InsertBuffer(const wxRichTextParagraphLayoutBox& sourceBuffer, wxRichTextParagraphLayoutBox& destBuffer, wxRichTextObject* insertBefore);

    /// Prepend text before a paragraph
    static bool PrependParagraphText(wxRichTextParagraph* para, const wxString& text);

    /// Append text at end of paragraph
    static bool AppendParagraphText(wxRichTextParagraph* para, const wxString& text);

    /// Append text as a whole paragraph, with optional paragraph style
    static bool AppendParagraphText(wxRichTextParagraphLayoutBox& buffer, const wxString& text, const wxString& style = wxEmptyString);

    /// Prepend a paragraph at the start of a buffer
    static bool PrependParagraph(wxRichTextParagraphLayoutBox& buffer, wxRichTextParagraph* para);

    /// Append a paragraph to a buffer
    static bool AppendParagraph(wxRichTextParagraphLayoutBox& buffer, wxRichTextParagraph* para);

    /// Find the next sibling in the buffer
    static wxRichTextObject* GetNextSibling(wxRichTextObject* obj);

    /// Find the previous sibling in the buffer
    static wxRichTextObject* GetPreviousSibling(wxRichTextObject* obj);

    /// Find the next non-empty sibling
    static wxRichTextObject* GetNextNonEmptySibling(wxRichTextObject* obj);

    /// Find the previous non-empty sibling in the buffer
    static wxRichTextObject* GetPreviousNonEmptySibling(wxRichTextObject* obj);

    /// Returns the first paragraph in the buffer
    static wxRichTextParagraph* GetFirstParagraph(wxRichTextParagraphLayoutBox& buffer);

    /// Returns the last paragraph in the buffer
    static wxRichTextParagraph* GetLastParagraph(wxRichTextParagraphLayoutBox& buffer);

    /// Returns the first leaf object in the buffer, not taking into account nesting
    static wxRichTextObject* GetFirstObject(wxRichTextParagraphLayoutBox& buffer);

    /// Returns the last leaf object in the buffer, not taking into account nesting
    static wxRichTextObject* GetLastObject(wxRichTextParagraphLayoutBox& buffer);

    /// Find the first text object in the paragraph
    static wxRichTextPlainText* GetFirstTextObject(wxRichTextParagraph* para, bool firstNonEmptyObject = false);

    /// Find the last text object in the paragraph
    static wxRichTextPlainText* GetLastTextObject(wxRichTextParagraph* para);

    /// Clear the image data in the buffer, without deleting the image objects.
    static bool ClearImageData(wxRichTextBuffer& buffer);

    /// Get the paragraph at the given position, not returning NULL (returning last para if necessary)
    static wxRichTextParagraph* GetParagraphAtPositionSafe(wxRichTextCtrl* ctrl, long pos, bool caretPosition = false);

#ifdef wxHAVE_RICHTEXT2
    /// Copy the content between two tags to the given buffer. Fails if the tags have different parent containers.
    static bool CopyContentBetweenTags(wxRichTextObject* startTag, wxRichTextObject* endTag,
        wxRichTextParagraphLayoutBox& destBuffer);

    /// Delete the content and including between tags, and any empty paragraphs it leaves.
    static bool DeleteContentBetweenTags(wxRichTextField* startTag, wxRichTextField* endTag, bool deleteWhiteSpacePara = true);

    /// Copy the buffer, taking into account the control's selection or starting at the current caret position.
    /// Preserve tags that affect the copied text.
    static bool CopySelectionPreservingTags(wxRichTextCtrl* ctrl, wxRichTextBuffer& buffer);

    /// Make a unique tag id
    static wxString MakeTagId();

    /// Make tag ids unique, for example for pasted content that should not duplicate other ids.
    static int MakeTagIdsUnique(wxRichTextBuffer& buffer);
#endif

    /// Is rich text XML?
    static bool IsRichTextXML(const wxString& text);

    /// Gets all the paragraph style names
    static bool GetParagraphStyleNames(wxRichTextStyleSheet* sheet, wxArrayString& names);

    /// Gets all the character style names
    static bool GetCharacterStyleNames(wxRichTextStyleSheet* sheet, wxArrayString& names);

    /// Gets all the list style names
    static bool GetListStyleNames(wxRichTextStyleSheet* sheet, wxArrayString& names);

#ifdef wxHAVE_RICHTEXT2
    /// Gets all the box style names
    static bool GetBoxStyleNames(wxRichTextStyleSheet* sheet, wxArrayString& names);
#endif

    /// Is this a separator, between words?
    static bool IsSeparator(const wxChar& ch);

    /// Is this punctuation?
    static bool IsPunctuation(const wxChar& ch);

    /// Is this a hyphen? (not em-dash)
    static bool IsHyphen(const wxChar& ch);

    /// Is this a Chinese character?
    static bool IsChineseCharacter(const wxChar& ch);

    /// Is it a word character?
    static bool IsWordCharacter(int ch);

    /// Is it a setence end character?
    static bool IsSentenceEnd(int ch);

    /// Count words and characters
    static int CountWords(const wxRichTextParagraphLayoutBox& buffer, const wxString& paragraphsToExclude, int& charCount, const wxRichTextRange& range = wxRichTextRange(-1, -1), bool includeFootnotes = false);

    /// Count words and characters
    static int CountWordsInText(const wxString& str, int& charCount);

    /// Divide into words or sentences, creating ranges
    static bool DivideIntoWordsOrSentences(wxRichTextRangeArray& ranges, wxRichTextParagraph* paragraph, bool words,
            const wxRichTextRange& selectionRange = wxRichTextRange(-1, -1));

#ifdef wxHAVE_RICHTEXT2
    /// Add invisible markers around sentences for TTS highlighting
    static bool AddSentenceMarkers(wxRichTextCtrl* richTextCtrl, const wxString& bookmarkPrefix = wxT("marker"));

    /// Delete marker objects. If ctrl is non-NULL, the current insertion position/selection is preserved.
    static int DeleteMarkers(wxRichTextBuffer& buffer, wxRichTextCtrl* ctrl = NULL);

    /// Find an object with the specified Id.
    static wxRichTextObject* FindObjectById(wxRichTextBuffer& buffer, const wxString& id);
#endif

    /// Split the paragraph into words, returning the number of words.
    static int SplitParagraph(const wxRichTextParagraph& para, wxArrayString& words, wxRichTextRangeArray& wordBoundaries);

    /// Remove attributes from sourceAttr that are the same in refAttr
    static bool RemoveMatchingAttributes(wxRichTextAttr& sourceAttr, const wxRichTextAttr& refAttr);

    /// Are the level attributes the same?
    static bool ListLevelsEq(wxRichTextListStyleDefinition* def1, wxRichTextListStyleDefinition* def2);

    /// Find the styles in a buffer.
    enum FindStylesType { FindStyles_All, FindStyles_Named, FindStyles_Automatic } ;

    static void FindStyles(const wxRichTextParagraphLayoutBox& paragraphs, wxArrayString& paraStyles, wxArrayString& charStyles,
        wxArrayString& boxStyles, wxArrayString& listStyles, FindStylesType findType = FindStyles_All);

    /// Find the automatic paragraph and character styles.
    static void FindAutomaticStyles(const wxRichTextParagraphLayoutBox& paragraphs, wxArrayString& paraStyles, wxArrayString& charStyles,
        wxArrayString& boxStyles);

    /// *** NB *** we also have RemoveUnusedStyles in wxAutomaticStylesHelper, which is a better function since it also
    /// takes into account base styles.

    /// Remove unused styles from a sheet, and optionally from an additional specified sheet (such as the wxRTC's sheet).
    /// Returns the number of styles deleted.
    static int PurgeUnusedStyles(wxRichTextStyleSheet* sheet, wxRichTextStyleSheet* additionalSheet,
        const wxArrayString& usedParaStyles, const wxArrayString& usedCharStyles, const wxArrayString& usedBoxStyles, bool onlyAutomatic = false);

    /// Remove unused automatic styles from a sheet, and optionally from an additional specified sheet (such as the wxRTC's sheet).
    /// Returns the number of styles deleted.
    static int PurgeUnusedAutomaticStyles(wxRichTextStyleSheet* sheet, wxRichTextStyleSheet* additionalSheet, const wxArrayString& usedAutoParaStyles, const wxArrayString& usedAutoCharStyles,
        const wxArrayString& usedAutoBoxStyles);

    /// Remove unused styles from a sheet, and optionally from an additional specified sheet (such as the wxRTC's sheet),
    /// given a buffer.
    static int PurgeUnusedStyles(wxRichTextStyleSheet* sheet, wxRichTextStyleSheet* additionalSheet, wxRichTextParagraphLayoutBox& paragraphs, bool onlyAutomatic = false);

    /// Merge the specific section's style sheet into the global merged style sheet,
    /// and also correct the buffer to refer to styles in the global merged style sheet
    /// (so we can solve style name clashes). If extraSearch is true, look for similarly named
    /// styles if the first match fails, to avoid adding huge numbers of styles.
    static bool MergeStyleSheetAndFixBuffer(wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet /* global sheet */, wxRichTextStyleSheet* sectionSheet /* the specific section sheet */,
        bool automaticStyles = true, bool extraSearch = false);

    // Merge the specific section's style sheet into the global merged style sheet,
    // and also correct the buffers to refer to styles in the global merged style sheet
    // (so we can solve style name clashes)
    static bool MergeStyleSheetAndFixBuffers(wxList& buffers, wxRichTextStyleSheet* sheet /* global sheet */, wxRichTextStyleSheet* sectionSheet /* the specific section sheet */,
        bool automaticStyles = true, bool extraSearch = false);

    /// Merge the specific section's style sheet into the global merged style sheet,
    /// collecting style rename arrays. If extraSearch is true, look for similarly named
    /// styles if the first match fails, to avoid adding huge numbers of styles.
    static bool MergeStyleSheet(wxRichTextStyleSheet* sheet /* global sheet */, wxRichTextStyleSheet* sectionSheet /* the specific section sheet */,
                                        wxArrayString& oldParagraphStyleNames,
                                        wxArrayString& newParagraphStyleNames,
                                        wxArrayString& oldCharacterStyleNames,
                                        wxArrayString& newCharacterStyleNames,
                                        wxArrayString& oldBoxStyleNames,
                                        wxArrayString& newBoxStyleNames,
                                        wxArrayString& oldListStyleNames,
                                        wxArrayString& newListStyleNames,
                                        bool automaticStyles = true,
                                        bool extraSearch = false);

    /// Fixes a buffer, replacing paragraph and character styles that had to be renamed.
    static bool FixBuffer(wxRichTextParagraphLayoutBox& box,
                                                  const wxArrayString& oldParagraphStyleNames, const wxArrayString& newParagraphStyleNames,
                                                  const wxArrayString& oldCharacterStyleNames, const wxArrayString& newCharacterStyleNames,
                                                  const wxArrayString& oldBoxStyleNames, const wxArrayString& newBoxStyleNames,
                                                  const wxArrayString& oldListStyleNames, const wxArrayString& newListStyleNames
                                                  );

    /// Finds Normal or Standard style and converts any "Current + ..." automatic paragraph styles
    /// to "Normal + ...". In some cases this will revert the styles to Normal.
    /// Returns the number of automatic styles added.
    static int NormaliseAutomaticParagraphStyles(wxRichTextBuffer& buffer, wxRichTextStyleSheet* documentSheet, const wxString& normalParagraphStyleName = wxEmptyString);

    /// Find the commonest face name in the style sheet
    static wxString GetCommonestFaceName(wxRichTextStyleSheet* sheet);

    /// Make sure face name, point size is always set in paragraph styles.
    static bool EnsureEssentialAttributesSet(wxRichTextStyleSheet* sheet, const wxString& defaultFacename = wxEmptyString, int defaultPointSize = -1);

    /// Is child a descendant of parent?
    static bool IsDescendantOf(wxRichTextObject* child, wxRichTextObject* parent);

    /// Returns true if the paragraph contains only text objects.
    static bool ContainsOnlyText(wxRichTextParagraph* para);

    /// Returns more than zero if the paragraph contains at least one image, table or media object
    static int ContainsFigure(wxRichTextParagraph* para);

    /// Returns an object that is either selected or found as a single object (only) in the paragraph.
    /// There must not be any other non-empty text in the paragraph.
    static wxRichTextObject* GetSingleOrSelectedFigure(wxRichTextParagraph* para);

    /// Returns true if the object contains a table.
    static bool ContainsTable(wxRichTextCompositeObject* obj);

    /// Returns an object in one paragraph (para2) that is equivalent to an object in the other paragraph (para1).
    /// Use this when we've copied a paragraph and want to change properties in an object in the
    /// new paragraph
    static wxRichTextObject* GetMatchingObject(wxRichTextParagraph* para1, wxRichTextParagraph* para2, wxRichTextObject* obj);

    /// Returns true if the buffer contains this tag.
    static bool ContainsTag(wxRichTextBuffer& buffer, const wxString& tag, bool startTag);

    /// Returns true if the paragraph contains this tag.
    static bool ContainsTag(wxRichTextParagraph* para, const wxString& tag, bool startTag);

    /// Returns true if the paragraph contains this object type.
    static bool ContainsObject(wxRichTextParagraph* para, const wxString& objType);

    /// Returns true if the paragraph contains non-empty text objects
    static bool ContainsText(wxRichTextParagraph* para);

    /// Returns true if the paragraph contains leading tabs
    static bool ContainsLeadingTabs(wxRichTextParagraph* para);

    /// Removes all tabs
    static bool RemoveTabs(wxRichTextParagraph* para);

    /// Removes fields and objects that could get in the way of
    /// showing text as regular text, including bookmarks and fields.
    static bool RemoveVisualHindrances(wxRichTextCompositeObject* parent);

    /// Returns true if the paragraph only contains empty text objects,
    /// except for the 'exceptObj' argument if given
    static bool EffectivelyEmpty(wxRichTextParagraph* para, wxRichTextObject* exceptObj = NULL);

    /// Returns true if the buffer only contains empty text objects
    static bool EffectivelyEmpty(wxRichTextParagraphLayoutBox* buf);

    /// Returns true if the paragraph contains one or more containers
    static bool ContainsContainers(wxRichTextParagraph* para);

    /// Is this object in a box or table?
    static bool IsContainedInTableOrBox(wxRichTextObject* obj);

    /// Is this object in a table?
    static bool IsContainedInTable(wxRichTextObject* obj);

    /// Find the effective background of the ancestor
    static wxColour GetEffectiveBackgroundColour(wxRichTextObject* obj);

    /// Does this buffer contain URLs?
    static bool ContainsURLs(wxRichTextBuffer& buffer);

    /// Does this buffer contain images? Returns the first, or NULL.
    static wxRichTextImage* ContainsImage(wxRichTextBuffer& buffer);

#ifdef wxHAVE_RICHTEXT2
    /// Move the content from the box and remove the box
    static bool RemoveBox(wxRichTextBox* box);

    /// Find a single box in the paragraph, if only one
    static wxRichTextBox* FindSingleBox(wxRichTextParagraph* para);

    /// Find a table in the paragraph
    static wxRichTextTable* FindTable(wxRichTextParagraph* para);

    /// Does this box have any borders?
    static bool HasBorders(const wxRichTextAttr& boxAttr);
#endif
    /// Find a single image in the paragraph, if only one
    static wxRichTextImage* FindSingleImage(wxRichTextParagraph* para);

    /// Resizes images to a maximum width
    static void ResizeImages(wxRichTextBuffer* buffer, int maxWidth);

    /// Does this object contain an image?
    static bool ContainsImage(wxRichTextObject * obj);

    /// Fixes style sheet for ODT such that paragraph spacing is always specified
    /// since inheritance seems to fail for LibreOffice if only one is specified.
    static void FixStyleSheetForODTInheritance(wxRichTextStyleSheet* sheet);

    static bool WriteRichTextStyleSheet(wxRichTextStyleSheet* sheet, wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle = true);
    static bool WriteRichTextStyle(wxRichTextStyleDefinition* style, wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle = true);
    static bool WriteRichTextAttributes(const wxRichTextAttr& attr, wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle = true);
    static bool WriteRichTextBoxAttributes(const wxRichTextAttr& attr, wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle = true);

    static bool ReadRichTextStyleSheet(wxRichTextStyleSheet* sheet, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, bool newStyle = true, wxStringTable* fontSubstitutions = NULL);
    static wxRichTextStyleDefinition* ReadRichTextStyle(wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, bool newStyle = true, wxStringTable* fontSubstitutions = NULL);
    static bool ReadRichTextAttributes(wxRichTextAttr& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, bool newStyle = true, wxStringTable* fontSubstitutions = NULL);
    static bool ReadRichTextBoxAttributes(wxRichTextAttr& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, bool newStyle = true);

    static bool RecognizeRichTextAttribute(wxRichTextAttr& attr, const wxVariant& v, wxInputStream& stream, wxDataInputStreamEx& dataStream, wxStringTable* fontSubstitutions);
    static bool RecognizeRichTextBoxAttribute(wxRichTextAttr& attr, const wxVariant& v, wxInputStream& stream, wxDataInputStreamEx& dataStream);

    static void WriteAttributeValue(const wxVariant& variant, wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle = true);
    static void WriteAttributeEnd(wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle = true);
    static bool ReadAttributeValue(wxVariant& variant, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, bool newStyle = true);

    /// Whether to use font substitutions on import
    typedef enum { FontSubstitution_None = 0, FontSubstitution_Always = 1, FontSubstitution_IfFontNotFound = 2,
        FontSubstitution_Minimal = 3, FontSubstitution_Compatibility = 4 } FontSubstitutionMethod;

    /// Use a string table to do font substitution
    static wxString SubstituteFont(wxStringTable* stringTable, const wxString& faceName);

    /// Enhanced font substitution
    static wxString SubstituteFont(const wxString& facename, const wxArrayString& systemFonts, int method, const wxString& defaultFacename, wxStringTable* table, wxStringTable* fallbackTable);

    /// Collects the attributes that are common to a range of content, building up a note of
    /// which attributes are absent in some objects and which clash in some objects.
    static void CollectCommonAttributes(wxRichTextAttr& currentStyle, const wxRichTextAttr& attr, wxRichTextAttr& clashingAttr, wxRichTextAttr& absentAttr);

    /// Sets a character in the paragraph at the given index, starting from 0 at the beginning of the paragraph.
    static bool SetCharacter(wxRichTextParagraph& paragraph, int pos, wxChar ch);

#ifdef wxHAVE_RICHTEXT2
    /// Convert to new representation, returning the number of changes made.
    static int ConvertToRichText2(wxRichTextParagraphLayoutBox& buffer, wxRichTextSpecialObjectTemplates* templates);
#endif

    /// Get the bullet numbering as a text string, e.g. "2."
    static wxString GetListBulletText(const wxRichTextAttr& attr);
    static wxString GetListBulletText(int number, int bulletStyle);

    /// Get the TTS-friendly bullet numbering as a text string, e.g. "Item 2."
    static wxString GetTTSListBulletText(const wxRichTextAttr& attr, const wxString& orderedListPrefix, const wxString& unorderedListPrefix);

    /// Delete large bitmaps: used by preview in spellchecking, to avoid expensive streaming
    /// to text operations, and difficulty in viewing the text preview.
    static bool DeleteLargeImages(wxRichTextBuffer& buffer, int widthLargerThan = 400);

    /// Properties for (automatic) styles, using the description to store them in wxRTC1
    /// and proper properties for wxRTC2.
    static bool HasDefinitionProperty(wxRichTextStyleDefinition* def, const wxString& name);
    static wxString GetDefinitionPropertyString(wxRichTextStyleDefinition* def, const wxString& name);
    static double GetDefinitionPropertyDouble(wxRichTextStyleDefinition* def, const wxString& name);
    static void SetDefinitionProperty(wxRichTextStyleDefinition* def, const wxString& name, const wxString& value);
    static void SetDefinitionProperty(wxRichTextStyleDefinition* def, const wxString& name, double value);

    /// Make sure this style can't be mistaken for an automatic style.
    static void MakeStyleNonAutomatic(wxString& styleName);

    /// Defragment optimally. In wxRTC2, ensure virtual attributes are disabled since they can lead
    /// to extraneous fragmentation if we're not dealing with an editable buffer.
    static void DefragmentOptimally(wxRichTextParagraphLayoutBox& buffer);

    /// Check for empty paragraph styles
    static bool CheckEmptyParagraphs(wxRichTextParagraphLayoutBox& buffer);

    /// Collect all the styles into one big list
    static void GetAllStyles(wxRichTextStyleSheet* sheet, wxList& list);

    /// Check whether this is an invalid XML character.
    static bool IsInvalidXMLCharacter(const wxChar& ch, bool lineBreakIsValid = true, bool newLineIsValid = false);

    /// Check whether this has an invalid XML character. If it returns true,
    /// the character will be placed in 'ch'.
    static bool ContainsInvalidXMLCharacter(const wxString& str, wxChar& ch, bool lineBreakIsValid = true, bool newLineIsValid = false);

    /// Gets the index of an invalid XML character. If it returns more than -1,
    /// the character will be placed in 'ch'.
    static int GetInvalidXMLCharacterIndex(const wxString& str, wxChar& ch, bool lineBreakIsValid = true, bool newLineIsValid = false);

    /// Does the control have a selection, whether multiple or not?
    static bool HasAnySelection(wxRichTextCtrl* ctrl);

    /// Select this line
    static void SelectLine(wxRichTextCtrl* ctrl, long lineNumber);

#ifdef wxHAVE_RICHTEXT2
    /// Sorts the objects in row/column order, e.g. after inserting columns or rows.
    static bool SortTableChildren(wxRichTextTable* table);

    /// Does a simplified spanning calculation such that we know which cells
    /// to emit and omit when writing e.g. HTML.
    static bool ComputeTableSpanning(wxRichTextTable* table);

    /// Ensures the rowspans and colspans are within the limits of the table
    static bool CheckTableSpans(wxRichTextTable* table);

    /// Delete table rows.
    static bool DeleteTableRows(wxRichTextTable* table, int startRow, int rowsToDelete = 1);

    /// Delete table columns.
    static bool DeleteTableColumns(wxRichTextTable* table, int startCol, int colsToDelete = 1);

    /// Clears the contents of the specified cells.
    static bool DeleteTableCellContent(wxRichTextTable* table, const wxRichTextTableBlock& block);

    /// Inserts rows. If startRow is the last row + 1, appends rows.
    static bool InsertTableRows(wxRichTextTable* table, wxRichTextStyleSheet* sheet, int startRow, int noRows = 1);

    /// Inserts columns. If startCol is the last col + 1, appends columns.
    static bool InsertTableColumns(wxRichTextTable* table, wxRichTextStyleSheet* sheet, int startCol, int noCols = 1);

    /// Inserts a table with undo, and also tries to change the borders to suit the current position.
    static wxRichTextTable* InsertTableRowsWithUndo(wxRichTextCtrl* ctrl, wxRichTextTable* table, int row, int noRows, bool insertBefore);

    /// Create a subtable out of the table, using the given block.
    static wxRichTextTable* ExtractSubTable(wxRichTextTable* table, const wxRichTextTableBlock& block);

    /// Insert a subtable into the given table, returning a new table.
    static wxRichTextTable* InsertSubTableMergingCells(wxRichTextTable* table, wxRichTextTable* subTable, wxRichTextStyleSheet* sheet, int row, int col);

    /// Insert a subtable as rows.
    static wxRichTextTable* InsertSubTableAsRows(wxRichTextTable* table, wxRichTextTable* subTable, wxRichTextStyleSheet* sheet, int row);

    /// Insert a subtable as columns.
    static wxRichTextTable* InsertSubTableAsColumns(wxRichTextTable* table, wxRichTextTable* subTable, wxRichTextStyleSheet* sheet, int col);

    /// Similar to wxRichTextTableBlock::ComputeBlockForSelection but fails if only part of a block was selected.
    static bool ComputeBlockForSelectionUnlessPartialSelection(wxRichTextTableBlock& block, wxRichTextTable* table, wxRichTextCtrl* ctrl);

    /// Sets the attributes for the cells specified by the selection, but
    /// take into account attributes collected before and after editing, so we
    /// reset attributes that we explicitly reset.
    static bool SetCellStyleAfterEditing(wxRichTextTable& table, const wxRichTextSelection& selection,
        const wxRichTextAttr& collectedStyleBeforeEditing, const wxRichTextAttr& collectedStyleAfterEditing, int flags);

    /// Returns true if borders are set for all cells.
    static bool GetBordersAllSet(wxRichTextTable& table);

    /// Find or create a new box style for changes made to the style name/attributes.
    /// Returns true if a new style was created, false otherwise. attr may be changed regardless
    // of return value.
    static bool ProcessBoxStyleNameandAttributeChanges(const wxRichTextAttr& oldAttr, wxRichTextAttr& attr, wxRichTextStyleSheet* sheet);

    /// Is this object allowed to have a named box style?
    static bool CanHaveBoxStyle(wxRichTextObject* obj);

    /// Set box attributes, including background colour
    static bool SetBoxAttributes(wxRichTextObject* obj, const wxRichTextAttr& attr);

    /// Get box attributes, even if the attributes are taken from a special property
    static wxRichTextAttr GetBoxAttributes(wxRichTextObject* obj);

    /// Are the box attributes equal? Includes background colour.
    static bool BoxAttributesEq(const wxRichTextAttr& attr1, const wxRichTextAttr& attr2);

    /// Are all box attributes unset? Different from IsDefault() because that doesn't
    /// take into account different border constituents such as colour - only whether the
    /// the width is valid.
    /// Actually no, should fix IsDefault instead.
    // static bool AttrIsDefaultDeep(const wxRichTextAttr& attr);

    /// Insert a text box, optionally applying a named box style. If there is selected text,
    /// it will be inserted into the box. If not, dummy text will be inserted and selected.
    /// If useSpecifiedAttributes is true, only the existing box attributes will be used, otherwise
    /// will try to set some defaults.
    static bool InsertTextBox(wxRichTextCtrl* ctrl, const wxString& boxStyleName = wxEmptyString, wxRichTextBox* box = NULL, bool useSpecifiedAttributes = false);

    /// Decide how to apply text box style, e.g. creating new box, or applying to existing object.
    static bool IntelligentlyApplyTextBoxStyle(wxRichTextCtrl* ctrl, wxRichTextBoxStyleDefinition* boxDef, bool cmdDown = false);

    /// Returns true if there is a box object (that can take a named box style) in the selection.
    static bool SelectionContainsBoxObject(wxRichTextCtrl* ctrl);

    /// Set the object id
    static void SetId(wxRichTextObject* obj, const wxString& id);

    /// Returns the object id
    static wxString GetId(wxRichTextObject* obj);

    /// Insert a tag into the parent
    static wxRichTextField* InsertTag(const wxString& tag, bool startTag, wxRichTextCompositeObject* parent, wxRichTextObject* insertInFrontOf = NULL,
        const wxString& paraStyle = wxT("Normal"), const wxString& epubType = wxEmptyString, const wxString& role = wxEmptyString);

    /// Removes a specific set of properties from an object
    static void RemoveCustomProperties(wxRichTextObject* obj, const wxString& propertyGroups);

    /// Add a space-separated HTML attribute value to the object if not in the value already
    static void AddAttributeValue(wxRichTextObject* obj, const wxString& propertyName, const wxString& attributeValue);

    /// Is this space-separated HTML attribute value present?
    static bool AttributeValueExists(wxRichTextObject* obj, const wxString& propertyName, const wxString& attributeValue);

    /// Remove a space-separated HTML attribute value from the object. That is, it's a single value,
    /// and so should be removed if present from the space-separated list.
    static void RemoveAttributeValue(wxRichTextObject* obj, const wxString& propertyName, const wxString& attributeValue);

    /// Does this table have redundant (hidden) rows and columns?
    static bool HasRedundantCells(wxRichTextTable* table, int& redundantRowCount, int& redundantColumnCount);

    /// Removes redundant (hidden) rows and columns
    static bool RemoveRedundantCells(wxRichTextTable* table, wxRichTextTable* newTable);

    /// Are there split or merged cells?
    static bool HasSplitOrMergedCells(wxRichTextTable* table);

    /// Insert an overall unique bookmark to the start of the buffer
    static bool InsertUniqueBookmark(wxRichTextBuffer& buffer, const wxString& docBookmark = wxT("uniquesectionbmk"));
#endif

    /// Get attributes including box attributes at the given position.
    static bool GetStyleIncludingBox(wxRichTextCtrl* ctrl, long position, wxRichTextAttr& style, bool combineStyles = true);
    static bool GetStyleIncludingBox(wxRichTextParagraphLayoutBox& buffer, long position, wxRichTextAttr& style, bool combineStyles = true);

    /// Replaces one style name with another, a sheet's base styles.
    static int ReplaceBaseStyle(wxRichTextStyleSheet* sheet, int which, const wxString& from, const wxString& to);

    /// Set an image's attributes, where the image could be a normal image or a drawing object.
    static void SetImageAttributes(wxRichTextObject* obj, const wxRichTextAttr& attr);

    /// Set an image's attributes, where the image could be a normal image or a drawing object.
    static wxRichTextAttr GetImageAttributes(wxRichTextObject* obj);

    /// Set attributes, where the image could be an object (e.g. text object, text box), a normal image or a drawing object.
    static void SetAttributes(wxRichTextObject* obj, const wxRichTextAttr& attr);

    /// Get attributes, where the image could be an object (e.g. text object, text box), a normal image or a drawing object.
    static wxRichTextAttr GetAttributes(wxRichTextObject* obj);

    /// Find an object of the specified type.
    static wxRichTextObject* FindObject(wxRichTextParagraph* para, wxClassInfo* classInfo);

    /// Gets the line number in the buffer (starting from 0) regardless of nesting.
    static int GetLineNumber(wxRichTextBuffer& buffer, wxRichTextObject* obj);

    // Gets the line number in the list of paragraph objects (starting from 0) regardless of nesting.
    static int GetLineNumber(wxRichTextObjectList& objectList, wxRichTextObject* obj);

    /// Populates a list that can be used to retrieve line numbers
    static void PopulateLineNumbers(wxRichTextObjectList& objectList, wxRichTextBuffer& buffer);

    /// Make a hex string out of the attributes
    static wxString AttributesToHexString(const wxRichTextAttr& attr);

    /// Make attributes out of a hex string
    static wxRichTextAttr HexStringToAttributes(const wxString& str);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    /// Make a hex string out of the advanced attributes
    static wxString AdvancedAttributesToHexString(const wxRichTextAdvancedAttr& attr);

    /// Make advanced attributes out of a hex string
    static wxRichTextAdvancedAttr HexStringToAdvancedAttributes(const wxString& str);
#endif

    /// Send a stylesheet notification event
    static void NotifyStyleSheetChanged(wxRichTextCtrl* ctrl);

    /// Partial equality test, ignoring unset attributes. If @a weakTest is @true, attributes of attr1 do not
    /// have to be present if those attributes of @a attr2 are present. If @a weakTest is
    /// @false, the function will fail if an attribute is present in @a attr2 but not
    /// in attr1.
    /// So common usage is:
    ////   EqPartial(paraAttr, styleToApply, false /* test strongly */);
    /// where we are trying to see if all styles from styleToApply already exist in paraAttr.
    static bool EqPartial(const wxTextAttrEx& attr1, const wxTextAttrEx& attr2, bool weakTest = true);

    /// Fixed Apply, where box borders are set more correctly compared with
    /// wxRTC implementation.
    static bool Apply(wxRichTextAttr& attr1, const wxRichTextAttr& attr2, const wxRichTextAttr* compareWith = NULL);

#ifdef wxHAVE_RICHTEXT2
    /// Helper for above
    static void ApplyFixBorder(wxTextAttrBorder& border1, const wxTextAttrBorder& border2, const wxTextAttrBorder* compareWith = NULL);
#endif

    /// Returns the focus object (or buffer in wxRTC1)
    static wxRichTextParagraphLayoutBox* GetFocusObject(wxRichTextCtrl* ctrl);

#ifdef wxHAVE_RICHTEXT2
    /// Parses CSS-like parameter/value pairs. If there are no parameters, the whole value is placed in
    /// in the "value" property.
    static bool ParseParameters(const wxString& input, wxRichTextProperties& properties);

    /// Parses the body of CSS, removing braces first.
    static bool ParseCustomCSS(const wxString& input, wxRichTextProperties& properties);
#endif

    /// Remove namespace prefixes from e.g. MathML
    static bool RemoveNamespacePrefixes(wxString& xml);
    static bool RemoveNamespacePrefixes(wxXmlNode* node, const wxArrayString& prefixes);

#ifdef wxHAVE_RICHTEXT2
    /// Shows the position in a more user friendly way than the default by not assuming that
    /// showing a tiny amount is OK
    static void ShowPosition(wxRichTextCtrl* ctrl, long pos);

    /// Is the whole line visible on the screen?
    static bool IsWholeLineVisible(wxRichTextCtrl* ctrl, long pos);
#endif

#ifdef wxHAVE_RICHTEXT2
    /// Set appropriate margins to allow box shadow to not overlap other object
    static bool SetMarginsForShadow(wxRichTextAttr& boxAttr);
#endif

    /// Replace fields with textual equivalent, e.g. (page-number)
    static bool MakeTextFriendly(wxRichTextBuffer& buffer);

#ifdef wxHAVE_RICHTEXT2
    /// Scale the dimension
    static bool ScaleDimension(wxTextAttrDimension& dim, double& pixelToTenthsMMScaleFactor, double& cmScaleFactor);

    /// Scales units for character/paragraph attributes, converting pixels to point size for fonts.
    static int ScaleAttributes(wxRichTextAttr& attr, double& pixelToTenthsMMScaleFactor, double& cmScaleFactor, double extraFontScale);

    /// Scale the dimensions in the buffer according to pixel and other-unit factors.
    static bool ScaleBuffer(wxRichTextBuffer& buffer, double& pixelToTenthsMMScaleFactor, double& cmScaleFactor);

    /// Scale the dimensions in the style sheet according to pixel and other-unit factors.
    static bool ScaleStyleSheet(wxRichTextStyleSheet* sheet, double& pixelToTenthsMMScaleFactor, double& cmScaleFactor, double extraFontScale);
#endif

    /// Is this whitespace?
    static bool Iswhitespace(wxChar ch);

    /// Gets the description before the '|'
    static wxString GetDescription(wxRichTextStyleDefinition* def);

    /// Gets the custom CSS, after the '|'
    static wxString GetCustomCSS(wxRichTextStyleDefinition* def);

    /// Find a bookmark in the paragraph
    static wxString FindBookmark(wxRichTextParagraph* para, bool& isReference);

    /// Find all bookmarks in the paragraph
    static wxArrayString FindBookmarks(wxRichTextParagraph* para);

    /// Find the first bookmark in the buffer
    static wxString FindFirstBookmark(wxRichTextBuffer& buffer);

    /// Is this bookmark in the paragraph?
    static bool HasBookmark(wxRichTextParagraph* para, const wxString& bookmark);

    /// Return the value of the bookmark object (not bookmark within a URL)
    /// if this object is a bookmark object.
    static wxString GetBookmarkForBookmarkObject(wxRichTextObject* obj);

    /// Apply URL to the buffer about to be inserted, if a URL is part of the current
    /// attributes, to be consistent with what happens when you insert text.
    static bool ApplyURLToInsertedBuffer(wxRichTextCtrl* ctrl, wxRichTextParagraphLayoutBox* buffer);

    /// Does this style sheet have style names with accents?
    static bool StyleSheetHasAccentedStyles(wxRichTextStyleSheet* styleSheet);

    /// Delete the object, and if the parent is empty, that too.
    static bool DeleteObjectAndEmptyParent(wxRichTextObject* obj);

#ifdef wxHAVE_RICHTEXT2
    /// Write a string (no newlines) taking into account that it may be in the middle of a URL
    static void WriteTextApplyingURL(wxRichTextCtrl* ctrl, const wxString& value);

    /// Merge valid properties with the base properties
    static bool MergeNonEmptyProperties(wxRichTextProperties& properties, const wxRichTextProperties& properties2);

    /// Merge the properties in a style definition with inherited properties.
    static bool MergeStyleProperties(const wxString& styleName, wxClassInfo* styleType, wxRichTextStyleSheet* sheet, wxRichTextProperties& properties);

    /// Get the value of a single property taking into account inheritance
    static bool MergeStyleProperty(wxVariant& value, const wxString& styleName, const wxString& propertyName, wxClassInfo* styleType, wxRichTextFastStyleSheet* sheet);

    /// Do these tags enclose multiple paragraphs?
    static bool TagsEncloseMultipleParagraphs(wxRichTextField* startTag, wxRichTextField* endTag);

    /// Fix a buffer that contains references which should point to different HTML files
    static int FixBufferForChangedHTMLFiles(wxRichTextBuffer& buf, wxGeneralPurposeStringHashMap& hashMap);

    /// Match against only the properties present in both sets of properties
    static bool PartialPropertyMatch(const wxRichTextProperties& prop1, const wxRichTextProperties& prop2);

    /// Fix attributes for a text box or table or table cell that accidentally
    /// has character or paragraph attribute properties - apart from background colour.
    static void RemoveInvalidBoxAttributes(wxRichTextAttr& attr);
#endif

    /// Set the selection; if the object is a table or box, set the focus inside the container so we can
    /// apply operations to it immediately.
    static bool SetSpecialSelection(wxRichTextCtrl* ctrl, wxRichTextParagraphLayoutBox* container, wxRichTextObject* obj);

#ifdef wxHAVE_RICHTEXT2
    /// Set the selection and refresh
    static bool SetSelection(wxRichTextCtrl* ctrl, const wxRichTextSelection& sel);
    static bool SetSelection(wxRichTextCtrl* ctrl, wxRichTextTable* table);
#endif

    /// Are these two image blocks the same?
    static bool ImageBlockIsEq(const wxRichTextImageBlock& block1, const wxRichTextImageBlock& block2);

    /// Is the character style consistent for this range?
    static bool IsCharacterStyleForRangeConsistent(wxRichTextParagraphLayoutBox* container, const wxRichTextRange& range, wxRichTextAttr& style);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    /// Get advanced attributes taking into account inheritance
    static wxRichTextAdvancedAttr GetAdvancedStyleMergedWithBase(wxRichTextStyleSheet* sheet, wxRichTextStyleDefinition* def);

    /// Get advanced attributes from a style definition
    static wxRichTextAdvancedAttr GetAdvancedAttributes(wxRichTextStyleDefinition* def);

    /// Set advanced attributes into a style definition
    static void SetAdvancedAttributes(wxRichTextStyleDefinition* def, const wxRichTextAdvancedAttr& attr);

    /// Get advanced attributes from an object
    static wxRichTextAdvancedAttr GetAdvancedAttributes(wxRichTextObject* obj);

    /// Set advanced attributes into an object
    static void SetAdvancedAttributes(wxRichTextObject* obj, const wxRichTextAdvancedAttr& attr);

    static bool GetAdvancedStyleForRange(wxRichTextParagraphLayoutBox& box, const wxRichTextRange& range, wxRichTextAdvancedAttr& style);
#endif

    /// Equality test missing from stylesheet class
    static bool StyleSheetEq(const wxRichTextStyleSheet* sheet1, const wxRichTextStyleSheet* sheet2);

    /// Describe character attributes, returning an array of descriptions (e.g. Font: Arial)
    static void DescribeCharacterAttributes(const wxRichTextAttr& attr, wxArrayString& arr, bool includeCharStyle = false);

    /// Describe paragraph attributes, returning an array of descriptions (e.g. Font: Arial)
    static void DescribeParagraphAttributes(const wxRichTextAttr& attr, 
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
        const wxRichTextAdvancedAttr& advancedAttr,
#endif
        wxArrayString& arr,
        bool includeParaStyle = false, bool includeListStyle = false);

#ifdef wxHAVE_RICHTEXT2
    /// Describe box attributes, returning an array of descriptions (e.g. Font: Arial)
    static void DescribeBoxAttributes(const wxRichTextAttr& attr, wxArrayString& arr, bool includeBoxStyle = false);
#endif

    /// Get the style name from a custom CSS definition
    static wxString GetStyleNameFromCustomCSS(const wxString& css);

    /// Is cssName a valid CSS name for styleName, as generated by wxRichTextHTMLAdvHandler?
    static bool IsValidCSSName(const wxString& styleName, const wxString& cssName, const wxString& prefix, wxString& shouldBe);

    /// Strip bad characters out of a CSS name
    static wxString EnsureValidCSSName(const wxString& styleName);

    /// Describe attribute flags
    static wxString DescribeFlags(const wxRichTextAttr& attr);

    /// Are the objects' formatting equal? Including whether there are the same number
    /// of child objects.
    static bool FormattingEq(wxRichTextObject* obj1, wxRichTextObject* obj2);

    /// Update the wxRTC so that scrolling will be accurate (platform-dependent)
    static void UpdateView(wxRichTextCtrl* ctrl);

    /// Stores the address within the paragraph in terms of child positions.
    /// E.g. 0.2.3 means: find the first object in the paragraph, then the 3rd object in that object, then the 4th object in that object.
    static wxString CreateSubParagraphAddress(wxRichTextParagraph* topLevelPara, wxRichTextParagraph* actualPara);
    static wxRichTextParagraph* GetSubParagraphFromAddress(wxRichTextParagraph* topLevelPara, const wxString& address);

    /// This checks whether the object is a paragraph, and if not takes the parent; then finds
    /// the top-level paragraph and makes a sub-paragraph address IF they are different.
    static wxString CreateSubParagraphAddress(wxRichTextObject* obj);

    /// Create a unique address taking into account:
    /// address in parent buffer, document id, address of footnote in buffer if within a footnote,
    /// and the position of the buffer within a document (e.g. text object in fixed layout page).
    /// Intended to be used as a unique object identifier rather than indirection to find an object.
    static wxString CreateOverallAddress(wxRichTextObject* obj, wxRichTextBuffer& buffer,
        wxRichTextObject* footnoteObj, long docId, int bufferIdx);

    /// Object/buffer equality test
    static bool BufferEq(const wxRichTextObject* obj1, const wxRichTextObject* obj2);

    /// Moves direct character formatting from a paragraph to text spans, to fix ODT imports
    /// where styles are 'optimised' giving e.g. Normal + Italic.
    /// If accumulatedFlags is not -1, it indicates which character styles are present in objects within
    /// the paragraph so we can optimise whether we need to set any character attributes back to their original values
    /// within objects because they have been affected by applying the overall paragraph character attributes.
    static bool MoveDirectFormattingFromParagraph(wxRichTextParagraph* para, wxRichTextFastStyleSheet* fastSheet, wxRichTextBuffer* actualBuffer, wxRichTextParagraphLayoutBox* buffer, long accumulatedFlags = -1);

    /// Style definition manipulation

    enum StyleType { Style_Paragraph = 0, Style_Character = 1, Style_List = 2, Style_Box = 3, Style_Min = Style_Paragraph, Style_Max = Style_Box };

    static size_t GetStyleCount(wxRichTextStyleSheet* sheet, StyleType type);
    static wxRichTextStyleDefinition* GetStyle(wxRichTextStyleSheet* sheet, StyleType type, size_t i);

#ifdef wxHAVE_RICHTEXT2
    /// Get all the paragraph layout boxes in the buffer (including the top-level),
    /// but excluding footnotes.
    static bool GetParagraphLayoutBoxes(wxRichTextCompositeObject* parent, wxRichTextObjectPtrArray& arr);
#endif

    /// Fix case-insensitive links so they point to the correct bookmarks.
    static int FixCaseInsensitiveLinks(wxRichTextBuffer& buffer);
    static int FixCaseInsensitiveLinksHelper(wxRichTextBuffer& buffer, const wxArrayString& bookmarks);
    static void FixCaseInsensitiveLinksGetBookmarks(wxRichTextBuffer& buffer, wxArrayString& bookmarks);

    /// Replace the content of the control with this buffer - undoable
    static bool UndoableReplaceContentWithBuffer(wxRichTextCtrl* ctrl, wxRichTextBuffer& buffer, const wxString& undoCmd);

#ifdef wxHAVE_RICHTEXT2
    enum { Paste_Text = 0x01, Paste_Bitmap = 0x02, Paste_Any = Paste_Text|Paste_Bitmap };

    /// Can we paste from the clipboard?
    static bool CanPasteFromClipboard(int flags = Paste_Any);

    /// Paste from the clipboard into a buffer and style sheet, if possible.
    static bool PasteFromClipboard(wxRichTextBuffer& buffer, wxRichTextStyleSheet& styleSheet, int flags = Paste_Any);

    /// Replace the specified text with the given text, without undo
    static bool Replace(wxRichTextParagraphLayoutBox* container, const wxRichTextRange& range, const wxString& text);

    /// Sets the first paragraph in the buffer to the current paragraph style if the paragraph is non-empty.
    /// pos is caret position.
    static bool CheckAndSetFirstParagraphStyleToCurrentParagraphStyle(wxRichTextBuffer& buffer, wxRichTextCtrl* ctrl, int pos);

    /// Create a string from the address
    static wxString CreateStringFromAddress(const wxRichTextObjectAddress& address);

    /// Create an address from the string
    static wxRichTextObjectAddress CreateAddressFromString(const wxString& strAddress);

    /// Find the leaf object for a context menu event
    static wxRichTextObject* FindLeafObjectForContextMenuEvent(wxRichTextCtrl* ctrl, const wxPoint& pt);
#endif

    /// Does this have an enabled text effect of this kind?
    static bool HasEnabledTextEffect(const wxTextAttrEx& attr, int effect) { return attr.HasFlag(wxTEXT_ATTR_EFFECTS) && ((attr.GetTextEffectFlags() & effect) != 0) && ((attr.GetTextEffects() & effect) != 0); }

    /// Does this have a disabled text effect of this kind?
    static bool HasDisabledTextEffect(const wxTextAttrEx& attr, int effect) { return attr.HasFlag(wxTEXT_ATTR_EFFECTS) && ((attr.GetTextEffectFlags() & effect) != 0) && ((attr.GetTextEffects() & effect) == 0); }
};

/*
    @class wxRichTextIterator

    Iterator through paragraphs and objects

  */

class wxRichTextIterator
{
public:
    enum { NORECURSE = 0x00, RECURSE = 0x01, INCLUDEPARAGRAPHS = 0x02 };

    wxRichTextIterator(wxRichTextParagraphLayoutBox* buffer = NULL, int flags = RECURSE) { Init(); Reset(buffer, flags); }
    wxRichTextIterator(const wxRichTextParagraphLayoutBox* buffer, int flags = RECURSE) { Init(); Reset((wxRichTextParagraphLayoutBox*) buffer, flags); }

    void Init();

    bool Reset(int flags = NORECURSE);
    bool Reset(wxRichTextParagraphLayoutBox* buffer, int flags = RECURSE);

    bool FirstObject(wxRichTextObject* firstObj = NULL);
    bool NextObject();

    bool FirstParagraph();
    bool NextParagraph();

    // Find focusable containers
    bool FirstContainer();
    bool NextContainer();

    bool HasParagraph();
    bool HasObject();
    bool HasContainer();

    bool DeleteCurrentObject();
    bool DeleteCurrentParagraph();

    bool AtEnd();

    wxRichTextObject* FindNextObject(wxRichTextObject* obj) const;
    wxRichTextObject* FindFirstChild(wxRichTextObject* obj) const;
    wxRichTextObject* FindNextSibling(wxRichTextObject* obj) const;
    wxRichTextObject* FindPreviousSibling(wxRichTextObject* obj) const;

    wxRichTextObject* FindNextLeafObject(wxRichTextObject* obj) const;
    wxRichTextParagraph* FindNextParagraphObject(wxRichTextObject* obj) const;
    wxRichTextParagraphLayoutBox* FindNextContainerObject(wxRichTextObject* obj) const;

    wxRichTextParagraphLayoutBox* GetBuffer() const { return m_buffer; }
    void SetBuffer(wxRichTextParagraphLayoutBox* buffer) { m_buffer = buffer; }

    bool SetParagraphPosition(wxRichTextObjectList::compatibility_iterator node);
    bool SetObjectPosition(wxRichTextObjectList::compatibility_iterator node);

    wxRichTextParagraph* GetCurrentParagraph() const;
    wxRichTextObject* GetCurrentObject() const;
    wxRichTextParagraphLayoutBox* GetCurrentContainer() const;

    wxRichTextParagraph* GetNextParagraph() const;
    wxRichTextObject* GetNextObject() const;
    wxRichTextParagraphLayoutBox* GetNextContainer() const;

    /// Are we at the start of the current paragraph?
    bool IsParagraphStart() const;

    /// Are we at the end of the current paragraph?
    bool IsParagraphEnd() const;

    /// Get the paragraph (line) number
    int GetParagraphNumber() const;

    int GetFlags() const { return m_flags; }
    void SetFlags(int flags) { m_flags = flags; }
    bool HasFlag(int flag) const { return (m_flags & flag) != 0; }

protected:

    wxRichTextParagraphLayoutBox* m_buffer;
    wxRichTextObject* m_currentObject;
    wxRichTextObject* m_nextObject;

    bool    m_initialState;
    int     m_flags;
};

#if !wxCHECK_VERSION(2,9,0) && !defined(wxHAVE_RICHTEXT2)

/**
    @class wxRichTextFontTable
    Manages quick access to a pool of fonts for rendering rich text.

    @library{wxrichtext}
    @category{richtext}

    @see wxRichTextBuffer, wxRichTextCtrl
*/

class wxRichTextFontTable: public wxObject
{
public:
    /**
        Default constructor.
    */
    wxRichTextFontTable();

    /**
        Copy constructor.
    */
    wxRichTextFontTable(const wxRichTextFontTable& table);
    virtual ~wxRichTextFontTable();

    /**
        Returns @true if the font table is valid.
    */
    bool IsOk() const { return m_refData != NULL; }

    /**
        Finds a font for the given attribute object.
    */
    wxFont FindFont(const wxRichTextAttr& fontSpec);

    /**
        Clears the font table.
    */
    void Clear();

    /**
        Assignment operator.
    */
    void operator= (const wxRichTextFontTable& table);

    /**
        Equality operator.
    */
    bool operator == (const wxRichTextFontTable& table) const;

    /**
        Inequality operator.
    */
    bool operator != (const wxRichTextFontTable& table) const { return !(*this == table); }

protected:

    DECLARE_DYNAMIC_CLASS(wxRichTextFontTable)
};

// Also wxRichTextProperties, for compatibility.

WX_DECLARE_USER_EXPORTED_OBJARRAY(wxVariant, wxRichTextVariantArray, WXDLLIMPEXP_RICHTEXT);

/**
    @class wxRichTextProperties
    A simple property class using wxVariants. This is used to give each rich text object the
    ability to store custom properties that can be used by the application.

    @library{wxrichtext}
    @category{richtext}

    @see wxRichTextBuffer, wxRichTextObject, wxRichTextCtrl
*/

class WXDLLIMPEXP_RICHTEXT wxRichTextProperties: public wxObject
{
DECLARE_DYNAMIC_CLASS(wxRichTextProperties)
public:

    /**
        Default constructor.
    */
    wxRichTextProperties() {}

    /**
        Copy constructor.
    */
    wxRichTextProperties(const wxRichTextProperties& props): wxObject() { Copy(props); }

    /**
        Assignment operator.
    */
    void operator=(const wxRichTextProperties& props) { Copy(props); }

    /**
        Equality operator.
    */
    bool operator==(const wxRichTextProperties& props) const;

    /**
        Copies from @a props.
    */
    void Copy(const wxRichTextProperties& props) { m_properties = props.m_properties; }

    /**
        Returns the variant at the given index.
    */
    const wxVariant& operator[](size_t idx) const { return m_properties[idx]; }

    /**
        Returns the variant at the given index.
    */
    wxVariant& operator[](size_t idx) { return m_properties[idx]; }

    /**
        Clears the properties.
    */
    void Clear() { m_properties.Clear(); }

    /**
        Returns the array of variants implementing the properties.
    */
    const wxRichTextVariantArray& GetProperties() const { return m_properties; }

    /**
        Returns the array of variants implementing the properties.
    */
    wxRichTextVariantArray& GetProperties() { return m_properties; }

    /**
        Sets the array of variants.
    */
    void SetProperties(const wxRichTextVariantArray& props) { m_properties = props; }

    /**
        Returns all the property names.
    */
    wxArrayString GetPropertyNames() const;

    /**
        Returns a count of the properties.
    */
    size_t GetCount() const { return m_properties.GetCount(); }

    /**
        Returns @true if the given property is found.
    */
    bool HasProperty(const wxString& name) const { return Find(name) != -1; }

    /**
        Finds the given property.
    */
    int Find(const wxString& name) const;

    /**
        Removes the given property.
    */
    bool Remove(const wxString& name);

    /**
        Gets the property variant by name.
    */
    const wxVariant& GetProperty(const wxString& name) const;

    /**
        Finds or creates a property with the given name, returning a pointer to the variant.
    */
    wxVariant* FindOrCreateProperty(const wxString& name);

    /**
        Gets the value of the named property as a string.
    */
    wxString GetPropertyString(const wxString& name) const;

    /**
        Gets the value of the named property as a long integer.
    */
    long GetPropertyLong(const wxString& name) const;

    /**
        Gets the value of the named property as a boolean.
    */
    bool GetPropertyBool(const wxString& name) const;

    /**
        Gets the value of the named property as a double.
    */
    double GetPropertyDouble(const wxString& name) const;

    /**
        Sets the property by passing a variant which contains a name and value.
    */
    void SetProperty(const wxVariant& variant);

    /**
        Sets a property by name and variant.
    */
    void SetProperty(const wxString& name, const wxVariant& variant);

    /**
        Sets a property by name and string value.
    */
    void SetProperty(const wxString& name, const wxString& value);

    /**
        Sets a property by name and wxChar* value.
    */
    void SetProperty(const wxString& name, const wxChar* value) { SetProperty(name, wxString(value)); }

    /**
        Sets  property by name and long integer value.
    */
    void SetProperty(const wxString& name, long value);

    /**
        Sets  property by name and double value.
    */
    void SetProperty(const wxString& name, double value);

    /**
        Sets  property by name and boolean value.
    */
    void SetProperty(const wxString& name, bool value);

    /**
        Removes the given properties from these properties.
    */
    void RemoveProperties(const wxRichTextProperties& properties);

    /**
        Merges the given properties with these properties.
    */
    void MergeProperties(const wxRichTextProperties& properties);

protected:
    wxRichTextVariantArray  m_properties;
};


#endif

/**
    @class wxRichTextFastStyleSheet
    Manages quick access to a style sheet, reducing search.

*/
class wxRichTextStyleHashMap;

class wxRichTextFastStyleSheet: public wxObject
{
public:
    /**
        Default constructor.
    */
    wxRichTextFastStyleSheet(wxRichTextStyleSheet* sheet = NULL);

    virtual ~wxRichTextFastStyleSheet();

    /**
        Clears the mappings.
    */
    void Clear();

    /// Refreshes the mapping from the style sheet.
    void Refresh();

    void SetStyleSheet(wxRichTextStyleSheet* sheet);

    void AddStyles(wxRichTextStyleSheet* sheet);

    /// Add a definition to the character style list
    bool AddCharacterStyle(wxRichTextCharacterStyleDefinition* def);

    /// Add a definition to the paragraph style list
    bool AddParagraphStyle(wxRichTextParagraphStyleDefinition* def);

    /// Add a definition to the list style list
    bool AddListStyle(wxRichTextListStyleDefinition* def);

#ifdef wxHAVE_RICHTEXT2
    /// Add a definition to the box style list
    bool AddBoxStyle(wxRichTextBoxStyleDefinition* def);
#endif

    /// Add a definition to the appropriate style list
    bool AddStyle(wxRichTextStyleDefinition* def);

    /// Remove a character style
    bool RemoveCharacterStyle(wxRichTextStyleDefinition* def, bool deleteStyle = false);

    /// Remove a paragraph style
    bool RemoveParagraphStyle(wxRichTextStyleDefinition* def, bool deleteStyle = false);

    /// Remove a list style
    bool RemoveListStyle(wxRichTextStyleDefinition* def, bool deleteStyle = false);

#ifdef wxHAVE_RICHTEXT2
    /// Remove a box style
    bool RemoveBoxStyle(wxRichTextStyleDefinition* def, bool deleteStyle = false);
#endif

    /// Remove a style
    bool RemoveStyle(wxRichTextStyleDefinition* def, bool deleteStyle = false);

    /// Find a character definition by name
    wxRichTextCharacterStyleDefinition* FindCharacterStyle(const wxString& name, bool recurse = true) const;

    /// Find a paragraph definition by name
    wxRichTextParagraphStyleDefinition* FindParagraphStyle(const wxString& name, bool recurse = true) const;

    /// Find a list definition by name
    wxRichTextListStyleDefinition* FindListStyle(const wxString& name, bool recurse = true) const;

#ifdef wxHAVE_RICHTEXT2
    /// Find a box definition by name
    wxRichTextBoxStyleDefinition* FindBoxStyle(const wxString& name, bool recurse = true) const;
#endif

    /// Find any definition by name
    wxRichTextStyleDefinition* FindStyle(const wxString& name, bool recurse = true) const;

    /// Replace paragraph style name without having to remove/add definition
    void ReplaceParagraphStyleName(wxRichTextParagraphStyleDefinition* def, const wxString& oldName, const wxString& newName);

    /// Replace character style name without having to remove/add definition
    void ReplaceCharacterStyleName(wxRichTextCharacterStyleDefinition* def, const wxString& oldName, const wxString& newName);

    /// Return the number of character styles
    size_t GetCharacterStyleCount() const;

    /// Return the number of paragraph styles
    size_t GetParagraphStyleCount() const;

    /// Return the number of list styles
    size_t GetListStyleCount() const;

    /// Return the number of box styles
    size_t GetBoxStyleCount() const;

    /// Return the nth character style
    wxRichTextCharacterStyleDefinition* GetCharacterStyle(size_t n) const;

    /// Return the nth paragraph style
    wxRichTextParagraphStyleDefinition* GetParagraphStyle(size_t n) const;

    /// Return the nth list style
    wxRichTextListStyleDefinition* GetListStyle(size_t n) const;

#ifdef wxHAVE_RICHTEXT2
    /// Return the nth box style
    wxRichTextBoxStyleDefinition* GetBoxStyle(size_t n) const;
#endif

    wxRichTextStyleDefinition* GetStyle(size_t n) const;
    size_t GetStyleCount() const;

    /// Gets the style combined with the base style, using a fast style sheet
    wxRichTextAttr GetStyleMergedWithBase(wxRichTextStyleDefinition* thisDef);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    /// Get advanced attributes taking into account inheritance
    wxRichTextAdvancedAttr GetAdvancedStyleMergedWithBase(wxRichTextStyleDefinition* def);
#endif

    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }

protected:

    wxRichTextStyleHashMap* m_hashMap;
    wxRichTextStyleSheet*   m_styleSheet;

    DECLARE_DYNAMIC_CLASS(wxRichTextFastStyleSheet)
};

/**
    @class wxRichTextStyleSubstitutor
    Helper class to substitute styles in buffer and style sheet

*/

class wxRichTextStyleSubstitutor: public wxObject
{
public:
    /**
        Default constructor.
    */
    wxRichTextStyleSubstitutor() {}

    /// Parse A:B;C:D into substitutions
    bool ParseSubstitutions(const wxString& str);

    /// Substitute base paragraph styles. Say we have the spec Normal:Normal Justified.
    /// So if Text Body has base style Normal, it becomes Text Body -> Normal Justified.
    bool SubstituteBaseParagraphStyles(wxRichTextStyleSheet* sheet);

    /// Substitute base character styles.
    bool SubstituteBaseCharacterStyles(wxRichTextStyleSheet* sheet);

    /// Substitute base box styles.
    bool SubstituteBaseBoxStyles(wxRichTextStyleSheet* sheet);

    /// Substitute all paragraph styles in the buffer
    bool SubstituteParagraphStyles(wxRichTextBuffer& buffer);

    /// Substitute all character styles in the buffer
    bool SubstituteCharacterStyles(wxRichTextBuffer& buffer);

    /// Substitute all box styles in the buffer
    bool SubstituteBoxStyles(wxRichTextBuffer& buffer);

    /// Clear substitutions
    void Clear() { m_stylesFrom.Clear(); m_stylesTo.Clear(); }

    /// Has substitutions?
    bool IsOK() const { return m_stylesFrom.GetCount() > 0; }

    const wxArrayString& GetStylesFrom() const { return m_stylesFrom; }
    const wxArrayString& GetStylesTo() const { return m_stylesTo; }

protected:
    // Paragraph substitutions
    wxArrayString m_stylesFrom;
    wxArrayString m_stylesTo;
};

/**
    @class wxRichTextClipboard
    Helper class to retain the style sheet when copying a fragment, so we can add appropriate styles
    into destination buffer.

*/

class wxRichTextClipboard: public wxObject
{
public:
    /**
        Default constructor.
    */
    wxRichTextClipboard();
    ~wxRichTextClipboard();

    /// Clear style sheet
    void Clear();

    /// Has clipboard data, i.e. style sheet?
    bool IsOK() const { return m_styleSheet != NULL; }

    /// Get the clipboard object, if any
    static wxRichTextClipboard* Get() { return sm_clipboard; }

    /// Get style sheet
    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }

    /// Set style sheet
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { delete m_styleSheet; m_styleSheet = sheet; }

    /// Takes a copy of the style sheet, or clears it if NULL.
    bool CopyStyleSheet(wxRichTextStyleSheet* sheet);

    /// Given source buffer (clipboard contents), a user style sheet (e.g. current project style sheet),
    /// the clipboard style sheet, and the current merged style sheet, updates the source buffer style names
    /// and adds new automatic styles to the current document style sheet if necessary.
    bool UpdateStyles(wxRichTextBuffer& sourceBuffer,
                      wxRichTextStyleSheet* projectStyleSheet /* no auto styles */, wxRichTextStyleSheet* mergedStyleSheet  /* contains auto styles */);

protected:
    wxRichTextStyleSheet*           m_styleSheet;
    static wxRichTextClipboard*     sm_clipboard;
};

// Information about bullet settings for ODT writing
class wxBulletInfo: public wxObject
{
public:
    wxBulletInfo() { Init(); }
    wxBulletInfo(const wxBulletInfo& info) { Copy(info); }

    void operator=(const wxBulletInfo& info) { Copy(info); }
    bool operator==(const wxBulletInfo& info) const;

    void Init();
    void Copy(const wxBulletInfo& info);
    void Clear();

    bool Save(wxOutputStream& stream);
    bool Load(wxInputStream& stream);

    const wxString& GetBulletFont() const { return m_bulletFont; }
    void SetBulletFont(const wxString& fontName) { m_bulletFont = fontName; }

    wxArrayString& GetStandardBulletNames() { return m_standardBulletNames; }
    wxArrayString& GetStandardBulletSymbols() { return m_standardBulletSymbols; }

    wxString FindBulletSymbolForName(const wxString& name) const;

    void AddBullet(const wxString& name, const wxString& symbol);

public:
    wxString        m_bulletFont;
    wxArrayString   m_standardBulletNames;
    wxArrayString   m_standardBulletSymbols;
};

/// Make a wxTextAttrEx object with reference to a font table.
wxTextAttrEx wxMakeTextAttrEx(const wxRichTextAttr& richTextAttr, wxRichTextFontTable& fontTable);

/// Save a buffer to a string as efficiently as possible, using wxMemoryOutputStream.
bool wxRichTextSaveBufferToXMLString(const wxRichTextBuffer& buffer, wxString& str);

/// Convert a string to hex: 2 hex digits per character
wxString wxRichTextStringToHex(const wxString& str);

/// Convert a string to hex: 4 hex digits per character
wxString wxRichTextStringToHex4(const wxString& str);

// Convert a hex string to the original string: 2 hex digits per character
wxString wxRichTextHexToString(const wxString& hexStr);

// Convert a hex string to the original string: 4 hex digits per character
wxString wxRichTextHexToString4(const wxString& hexStr);

// Get a token for spell checking
wxString wxGetRichTextToken(wxRichTextParagraphLayoutBox& buffer, int& currentPosition, wxRichTextRange& range, int lastPosition);

// Make the bookmark valid
bool wxMakeBookmarkValid(wxString& bookmark);

// Validate bookmark
bool wxRichTextBookmarkIsValid(const wxString& bookmark, wxString& msg);

// Remove accents
// See better version in DataUtilities::RemoveAccents
// bool wxRichTextRemoveAccents(wxString& str);

#if wxCHECK_VERSION(2,9,0)
// Compatibility with 2.8 - put in 2.9
bool wxTextAttrEqPartial(const wxRichTextAttr& attr1, const wxRichTextAttr& attr2, long flags);
#endif

// Convert to wxImageBlock, leaving the original rich text image block nulled.
bool wxRichTextConvertToImageBlock(wxRichTextImageBlock& richTextImageBlock, wxImageBlock& imageBlock, bool nullOriginal = false);

// Convert from wxImageBlock, leaving the original image block nulled.
bool wxRichTextConvertFromImageBlock(wxImageBlock& imageBlock, wxRichTextImageBlock& richTextImageBlock, bool nullOriginal = false);

// Null the image block without deleting the data
bool wxRichTextImageBlockNull(wxRichTextImageBlock& richTextImageBlock);

// Copy from wxImageBlock
bool wxRichTextCopyFromImageBlock(const wxImageBlock& imageBlock, wxRichTextImageBlock& richTextImageBlock);

// Copy to wxImageBlock
bool wxRichTextCopyToImageBlock(const wxRichTextImageBlock& richTextImageBlock, wxImageBlock& imageBlock);

// A class to store a binary version of wxRTC content
class wxRichTextBinaryStorage: public wxObject
{
public:
    wxRichTextBinaryStorage() { Init(); }
    ~wxRichTextBinaryStorage() { delete[] m_data; }

    wxRichTextBinaryStorage(const wxRichTextBinaryStorage& storage) { Copy(storage); }

    void operator=(const wxRichTextBinaryStorage& storage) { Copy(storage); }
    void Copy(const wxRichTextBinaryStorage& storage);
    void Clear();

    bool ToBuffer(wxRichTextBuffer& buffer, bool includeSheet = false) const;
    bool FromBuffer(const wxRichTextBuffer& buffer, bool includeSheet = false);

    bool ToAttr(wxRichTextAttr& attr);
    bool FromAttr(const wxRichTextAttr& attr);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    bool ToAdvancedAttr(wxRichTextAdvancedAttr& attr);
    bool FromAdvancedAttr(const wxRichTextAdvancedAttr& attr);
#endif

    wxString ToHexString() const;
    bool FromHexString(const wxString& str);

    // Write to a stream
    bool Write(wxOutputStream& stream) const;
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;

    // Read from a stream
    bool Read(wxInputStream& stream);
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    /// Allocate and read from stream as a block of memory
    static unsigned char* ReadBlock(wxInputStream& stream, size_t size);

    // Write memory block to stream
    static bool WriteBlock(wxOutputStream& stream, unsigned char* block, size_t size);

    bool IsOk() const { return m_data != NULL; }

    void Init() { m_data = NULL; m_dataSize = 0; }

    unsigned char*  m_data;
    int             m_dataSize;
};

// HISTORY:
// 0: First version, no recorded version.
// 1: All objects now have attributes, even if they're empty, so we can add information if required
//    without needing a change in binary version number.

#define wxRichTextBinaryIOCurrentVersion 1

// Binary saving/loading helper
class wxRichTextBinaryIO: public wxObject
{
public:
    wxRichTextBinaryIO(wxRichTextBuffer* buffer, bool includeStyleSheet = false)
    { m_buffer = buffer; m_includeStyleSheet = includeStyleSheet; m_binaryIOVersion = 0; }

    virtual bool Load(wxInputStream& stream, wxDataInputStreamEx& dataStream);
    virtual bool Save(wxOutputStream& stream, wxDataOutputStream& dataStream);
    
    virtual bool SaveObject(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj);
    virtual bool SaveAttributes(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj);
    virtual bool SaveObjectData(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj);

    virtual bool LoadObject(wxInputStream& stream, wxDataInputStreamEx& dataStream, wxDataStreamHelper& helper, wxRichTextCompositeObject* parent);
    virtual bool LoadAttributes(wxInputStream& stream, wxDataInputStreamEx& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj);
    virtual bool LoadObjectData(wxInputStream& stream, wxDataInputStreamEx& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj);
    virtual bool ObjectLoadPostProcessing(wxInputStream& stream, wxDataInputStreamEx& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj);

    virtual wxString GetObjectName(wxRichTextObject* obj);
    virtual wxRichTextObject* CreateObject(const wxString& name);

    void SetIncludeStyleSheet(bool b) { m_includeStyleSheet = b; }
    bool GetIncludeStyleSheet() const { return m_includeStyleSheet; }

    int GetBinaryIOVersion() const { return m_binaryIOVersion; }
    void SetBinaryIOVersion(int ver) { m_binaryIOVersion = ver; }

    wxRichTextBuffer*   m_buffer;
    bool                m_includeStyleSheet;
    int                 m_binaryIOVersion;
};

#if wxUSE_DATAOBJ

/*!
 * A binary data object for a wxRichTextBuffer: quicker than wxRichTextBufferDataObject for
 * large amounts of data. This also stores the style sheet with the buffer.
 */

class WXDLLIMPEXP_RICHTEXT wxRichTextBufferBinaryDataObject: public wxDataObjectSimple
{
public:
    // Subtypes indicating what kind of object is being copied or pasted: for example a regular
    // buffer, or a table fragment that happens to be stored within the buffer.
    enum { wxRichTextClipboardSubTypeBuffer = 0, wxRichTextClipboardSubTypeTable = 1 };

    // ctor doesn't copy the pointer, so it shouldn't go away while this object
    // is alive
    wxRichTextBufferBinaryDataObject(wxRichTextBuffer* richTextBuffer = (wxRichTextBuffer*) NULL,
        int subtype = wxRichTextClipboardSubTypeBuffer);
    virtual ~wxRichTextBufferBinaryDataObject();

    // after a call to this function, the buffer is owned by the caller and it
    // is responsible for deleting it. If there is a style sheet associated with it,
    // this also must be deleted explicitly by the caller.
    wxRichTextBuffer* GetRichTextBuffer();

    // Sets the subtype, e.g. buffer or table
    void SetSubType(int subtype) { m_subtype = subtype; }

    // Gets the subtype, e.g. buffer or table
    int GetSubType() const { return m_subtype; }

#ifdef wxHAVE_RICHTEXT2
    // Gets the table from the buffer, if any
    static wxRichTextTable* GetTable(wxRichTextBuffer& buffer);
#endif

    // Returns the id for the new data format
    static const wxChar* GetRichTextBufferFormatId() { return ms_richTextBufferFormatId; }

    // base class pure virtuals

    virtual wxDataFormat GetPreferredFormat(Direction dir) const;
    virtual size_t GetDataSize() const;
    virtual bool GetDataHere(void *pBuf) const;
    virtual bool SetData(size_t len, const void *buf);

    // prevent warnings

    virtual size_t GetDataSize(const wxDataFormat&) const { return GetDataSize(); }
    virtual bool GetDataHere(const wxDataFormat&, void *buf) const { return GetDataHere(buf); }
    virtual bool SetData(const wxDataFormat&, size_t len, const void *buf) { return SetData(len, buf); }

private:
    wxDataFormat            m_formatRichTextBuffer;     // our custom format
    wxRichTextBuffer*       m_richTextBuffer;           // our data
    bool                    m_ownsStyleSheet;           // do we own the style sheet?
    int                     m_subtype;                  // buffer or table fragment
    static const wxChar*    ms_richTextBufferFormatId;  // our format id
};

#if wxUSE_NATIVE_CLIPBOARD

/**
    @class wxNativeDataObject

    Implements a native data object for clipboard transfer.
    May contain DOCX data, for example.
*/

class wxNativeDataObject: public wxDataObjectSimple
{
public:
    wxNativeDataObject();
    wxNativeDataObject(size_t sz, void* data);
    virtual ~wxNativeDataObject();

    void Init();

    /// Sets/gets the data
    void* GetNativeData() const { return m_nativeData; }
    size_t GetNativeDataSize() const { return m_nativeDataSize; }
    void SetNativeData(size_t sz, void* data);

    /// Returns the id for the new data format.
    static const wxChar* GetNativeFormatId() { return ms_nativeFormatId; }

    /// Write data to temporary file and return the file name
    //wxString WriteFile() const;

    /// Write data to temporary file and return the file name,
    /// but skipping to zip data if possible.
    wxString WriteZipFile() const;

    /// Is this a zip file?
    bool IsZipFile(const wxString& filename) const;

    /// Does zip file contain the given entry?
    bool ZipEntryExists(const wxString& filename, const wxString& entryName) const;
    bool ZipEntryExists(wxZipInputStream& stream, const wxString& entryName) const;

    /// Returns a pointer to the data at the start of a zip file
    char* FindZipFileData(int& sz) const;

    /// Is this Microsoft Word data?
    bool IsMicrosoftWord() const;

    // base class pure virtuals

    virtual wxDataFormat GetPreferredFormat(Direction dir) const;
    virtual size_t GetDataSize() const;
    virtual bool GetDataHere(void *pBuf) const;
    virtual bool SetData(size_t len, const void *buf);

    // prevent warnings

    virtual size_t GetDataSize(const wxDataFormat&) const { return GetDataSize(); }
    virtual bool GetDataHere(const wxDataFormat&, void *buf) const { return GetDataHere(buf); }
    virtual bool SetData(const wxDataFormat&, size_t len, const void *buf) { return SetData(len, buf); }

protected:
    wxDataFormat            m_formatNative;     // our custom format
    void*                   m_nativeData;       // our data
    size_t                  m_nativeDataSize;   // our data size
    static const wxChar*    ms_nativeFormatId;     // our format id
};
#endif
    // wxUSE_NATIVE_CLIPBOARD

#endif

// HTML clipboard type - experimental

#if wxUSE_HTML_CLIPBOARD && (!wxCHECK_VERSION(3,0,0) || defined(__WXMSW__))
class HTMLDataObject : public wxDataObjectSimple
{
public:

    // Provision values
    // Raw: application provides or receives all data - platform-specific
    // HTML: application provides or receives just the HTML
    // Fragment: application provides or receives just the relevant fragment (if available), otherwise HTML
    enum { Raw, HTML, Fragment } ;

    // ctor: you can specify the text here or in SetText(), or override
    // GetText()
    HTMLDataObject(const wxString& html = wxEmptyString, int provision =
#ifdef __WXMSW__
                    Fragment
#else
                    HTML
#endif
        )
        : wxDataObjectSimple(wxDF_HTML),
          m_html(html),
          m_provision(provision)
        {
        }

    // Determine whether full text will be passed/returned, or just the indicated fragment.
    void SetProvision(int provision) { m_provision = provision; }
    int GetProvision() const { return m_provision; }

    // virtual functions which you may override if you want to provide text on
    // demand only - otherwise, the trivial default versions will be used
    virtual size_t GetLength() const { return m_html.Len() + 1; }
    virtual wxString GetHTML() const { return m_html; }
    virtual void SetHTML(const wxString& html) { m_html = html; }

    virtual size_t GetDataSize() const;
    virtual bool GetDataHere(void *buf) const;
    virtual bool SetData(size_t len, const void *buf);

    // Must provide overloads to avoid hiding them (and warnings about it)
    virtual size_t GetDataSize(const wxDataFormat&) const
    {
        return GetDataSize();
    }
    virtual bool GetDataHere(const wxDataFormat&, void *buf) const
    {
        return GetDataHere(buf);
    }
    virtual bool SetData(const wxDataFormat&, size_t len, const void *buf)
    {
        return SetData(len, buf);
    }

private:
    wxString m_html;
    // JACS
    int      m_provision;
};
#else
#define HTMLDataObject wxHTMLDataObject
#endif

// Handles date formatting with help for the UI
class wxRichTextDateFormatter
{
public:
    wxRichTextDateFormatter() { Init(); }

    void Init() {}

    /// Returns keywords that can be used
    static void GetPermmissableKeywords(wxArrayString& keywords);

    /// Gets the default date specs and samples to present in the UI
    static void GetDefaultSelections(wxArrayString& specs, wxArrayString& samples);

    /// Formats the spec using this date
    static wxString FormatDate(const wxDateTime& dateTime, const wxString& spec);

    /// Does this specify a date?
    static bool ContainsDate(const wxString& spec);

    /// Does this specify a time?
    static bool ContainsTime(const wxString& spec);

    /// Split into date and time specifications
    static bool SplitDateTime(const wxString& spec, wxString& date, wxString& time, wxString& sep);

    /// Create ODT date/time style
    static wxString CreateODTStyle(const wxString& spec, const wxString& type, const wxString& name);

    /// Parse into variables and text strings
    static bool ParseSpec(const wxString& spec, wxArrayString& components);
};

// Handles custom paper database

class wxPrintPaperDatabase;
class wxPrintPaperType;

class wxRichTextPaperUtilities
{
public:
    wxRichTextPaperUtilities() { }

    static void SetCustomPaperDatabase(wxPrintPaperDatabase* db) { sm_customDatabase = db; }
    wxPrintPaperDatabase* GetCustomPaperDatabase() { return sm_customDatabase; }

    /// Find the paper type for the custom DB, but also the standard DB if specified and not found in
    /// the custom one.
    static wxPrintPaperType* FindPaperType(wxPaperSize paperSize, bool alsoStandardDB = true);
    static wxPrintPaperType* FindPaperType(const wxString& name, bool alsoStandardDB = true);
    static wxPrintPaperType* FindPaperType(const wxSize& sz, bool alsoStandardDB = true);

    /// Get all the ids and names
    static bool EnumerateNames(wxArrayString& paperNames, wxArrayInt& paperIds, bool alsoStandardDB = true);

    /// Reduce the list to more manageable proportions
    static bool FilterOutNonBookSizes(wxArrayString& paperNames, wxArrayInt& paperIds);

    static wxPrintPaperDatabase* sm_customDatabase;
};

#ifdef wxHAVE_RICHTEXT2
// Helper for using and saving global custom colour data
class wxRichTextCustomColours
{
public:
    wxRichTextCustomColours() { Init(); }
    wxRichTextCustomColours(wxRichTextFormattingDialog* dlg) { Init(); m_formattingDialog = dlg; TransferToDialog(); }
    ~wxRichTextCustomColours();

    void Init() { m_formattingDialog = NULL; }

    static bool Save();
    static bool Load();

    static void SetConfig(wxConfigBase* config) { m_config = config; }
    static wxColourData& GetColourData() { return m_colourData; }
    static void SetColourData(const wxColourData& data) { m_colourData = data; }

    void TransferToDialog();
    void TransferFromDialog();

    static wxConfigBase*        m_config;
    static wxColourData         m_colourData;
    wxRichTextFormattingDialog* m_formattingDialog;
};
#else
// Dummy version to avoid ifdefing code
class wxRichTextCustomColours
{
public:
    wxRichTextCustomColours(wxRichTextFormattingDialog* WXUNUSED(dlg) = NULL) {}
};
#endif

#ifdef wxHAVE_RICHTEXT2
class wxRichTextDimensionParser
{
public:
    wxRichTextDimensionParser() { Init(); }

    void Init();

    /// Converts from pt to em (relative to default size, lets say 12pt)
    double EmToMM(double em);

    /// Converts from pt to em (relative to default size, lets say 12pt)
    double PtToEm(double size);
    double PtToEm(int size) { return PtToEm((double) size); }
    double PtToEm(long size) { return PtToEm((double) size); }

    /// Converts from mm to em (relative to default size, lets say 12pt)
    double MmToEm(double valueMM);

    /// Converts from px to em (relative to default size, lets say 12pt)
    double PxToEm(int value);

    /// Converts from em to pt
    long EmToPt(double em);

    /// Converts from pt to px
    long PtToPx(double size);
    long PtToPx(int size) { return PtToPx((double) size); }

    /// Converts from px to pt
    long PxToPt(long size);

    /// Converts from pt to cm
    double PtToCm(double size);
    double PtToCm(int size) { return PtToCm((double) size); }

    /// Converts from px to cm
    double PxToCm(long size);

    /// Converts from cm to px
    long CmToPx(double size);

    /// Converts from cm to pt
    long CmToPt(double size);

    /// Gets the PPI
    int GetPPI();

    /// Scale factor from mm to em
    double GetEmMMScaleFactor() const { return m_emMMScaleFactor; }
    void SetEmMMScaleFactor(double scale) { m_emMMScaleFactor = scale; }

    /// Scale factor from pt to em
    double GetEmPointScaleFactor() const { return m_emPointScaleFactor; }
    void SetEmPointScaleFactor(double scale) { m_emPointScaleFactor = scale; }

    /// Set a custom PPI to use, for consistency. -1 to use screen resolution.
    void SetPPI(int customPPI) { m_customPPI = customPPI; }

    /// Splits number from units and returns a dimension in suitable units
    /// Maybe change the allowPoints default when the wxRTC2 UI is capable of editing points
    /// in dimensions. Especially fractional ones.
    wxTextAttrDimension ParseRichTextDimension(const wxString& dim, bool allowPoints = false);

    int     m_customPPI;
    int     m_ppi;
    double  m_emMMScaleFactor;
    double  m_emPointScaleFactor;
};
#endif

/// Strip a shortcut from the menu label
wxString wxStripShortcut(const wxString& label);

// Implements line number calculations

class wxRichTextObjectToLineNumberMap;

class wxRichTextLineNumbers
{
public:

    wxRichTextLineNumbers() { m_map = NULL; m_count = 0; }
    virtual ~wxRichTextLineNumbers();

    void Compute(wxRichTextBuffer& buffer);

    long GetLineNumber(wxRichTextObject* obj);

    long GetCount() const { return m_count; }

    bool IsPastContent(long lineNumber) const { return lineNumber == -1 || lineNumber >= m_count; }

    wxRichTextObjectToLineNumberMap*    m_map;
    long                                m_count;
};

#if 0
// A class for specifying a range regardless of container
class wxRichTextGlobalRange
{
public:
    wxRichTextGlobalRange() { Init(); }
    wxRichTextGlobalRange(const wxRichTextGlobalRange& range) { Copy(range); }
    wxRichTextGlobalRange(wxRichTextBuffer& buf, const wxRichTextRange& range, wxRichTextObject* container)
    { Set(buf, range, container); }

    void Init() { m_range = wxRICHTEXT_NO_SELECTION; }
    void Copy(const wxRichTextGlobalRange& range) { m_range = range.m_range; m_containerAddress = range.m_containerAddress; }
    void operator=(const wxRichTextGlobalRange& range) { Copy(range); }
    bool operator==(const wxRichTextGlobalRange& range) const;

    /// Get the container for the current address and the given buffer
    wxRichTextCompositeObject* GetContainer(wxRichTextBuffer& buf) const;

    /// Set the range and address of container for the given buffer and container
    bool Set(wxRichTextBuffer& buf, const wxRichTextRange& range, wxRichTextObject* container);

    /// Is this range valid?
    bool IsValid() const { return !(m_range == wxRICHTEXT_NO_SELECTION); }

    /// Make this range invalid
    void Clear() { m_containerAddress.Clear(); m_range = wxRICHTEXT_NO_SELECTION; }

    /// The range within the specified container
    const wxRichTextRange& GetRange() const { return m_range; }
    void SetRange(const wxRichTextRange& range) { m_range = range; }

    /// The container address
    const wxArrayInt& GetContainerAddress() const { return m_containerAddress; }
    void SetContainerAddress(const wxArrayInt& address) { m_containerAddress = address; }

    // The range within the specified container
    wxRichTextRange m_range;

    // An address of the relevant container; each index refers to the position
    // of the next container in the current container. If empty, there
    // is only one container.
    wxArrayInt      m_containerAddress;
};
#endif

// For miscellaneous purposes
WX_DECLARE_OBJARRAY(wxRichTextBuffer, wxRichTextBufferArray);

// A class for implementing custom functionality that can't be defined
// at the wxRTC utility level. Override and set object.

class wxRichTextEditorCustomFunctionality
{
public:
    wxRichTextEditorCustomFunctionality() {}
    virtual ~wxRichTextEditorCustomFunctionality() {}

    virtual bool HasSVGToPNGConversionCapability() const { return false; }
    virtual bool ConvertSVGToPNG(const wxString& inputFilename, const wxString& outputFilename, const wxSize& pngSize, wxWindow* parent, wxString& err) const { return false; }

    // Get an arbitrary property
    virtual wxVariant GetProperty(const wxString& name) const { return wxVariant(); }

    wxString GetPropertyString(const wxString& name) const;
    int GetPropertyInt(const wxString& name) const;
    bool GetPropertyBool(const wxString& name) const;
    double GetPropertyDouble(const wxString& name) const;

    static wxRichTextEditorCustomFunctionality* Get() { return sm_customFunctionality; }
    static void Set(wxRichTextEditorCustomFunctionality* f) { sm_customFunctionality = f; }

    static wxRichTextEditorCustomFunctionality* sm_customFunctionality;
};

// A class for tokenizing a container in a rich text buffer, for e.g. spell-checking
class wxRichTextTokenizer
{
public:
    wxRichTextTokenizer(wxRichTextParagraphLayoutBox* container) { Init(); m_container = container; }
    void Init();
    void SetContainer(wxRichTextParagraphLayoutBox* container) { m_container = container; }
    wxRichTextParagraphLayoutBox* GetContainer() const { return m_container; }

    // Public interface
    
    bool Start();
    bool HasTokens() const;
    wxString GetNextToken(wxRichTextRange& tokenRange);

    // Call if something changed in the buffer
    void Update();

    // Implementation

    /// Gets the text, padding with spaces for non-text objects
    static wxString GetTextForParagraph(wxRichTextParagraph* para);
    bool AdvanceParagraph();
    bool AdvanceCharacter();
    bool EatWhitespace();
    bool EatDelimiters();
    bool EatURL();
    wxString GetCurrentChar();
    int GetCurrentPosition() const { return m_currentPosition; }
    void SetCurrentPosition(int currentPosition) { m_currentPosition = currentPosition; }

    // An optional range to limit tokenizing to
    void SetValidRange(const wxRichTextRange& range) { m_validRange = range; }
    const wxRichTextRange& GetValidRange() const { return m_validRange; }

    wxRichTextParagraphLayoutBox*                   m_container;
    wxRichTextObjectList::compatibility_iterator    m_currentNode;
    int                                             m_currentPosition;
    wxString                                        m_paragraphText; // Remaining text for this para

    static wxString                                 sm_delimiters;
    static wxString                                 sm_apostrophes;
    static wxString                                 sm_urlCharacters;

    // An optional range to limit tokenizing to
    wxRichTextRange                                 m_validRange;
};

#ifdef wxHAVE_RICHTEXT2

WX_DECLARE_OBJARRAY(wxRichTextObjectAddress, wxRichTextObjectAddressArray);

class wxRichTextImageInfo;

// A class for writing images according to set parameters

class wxRichTextImageWriter
{
public:
    wxRichTextImageWriter() { Init(); }
    wxRichTextImageWriter(const wxRichTextImageWriter& writer) { Copy(writer); }

    void Init();
    void Copy(const wxRichTextImageWriter& writer);
    void operator=(const wxRichTextImageWriter& writer) { Copy(writer); }

    /// Returns actual full filename in 'filename'.
    bool WriteImage(const wxString& rootFilename, wxString& filename, const wxRichTextImageInfo& info,
        wxRichTextImageBlock& imageBlock, wxRichTextObject* imageObj = NULL);

    /// Get the image filename that will be used in WriteImage
    bool GetImageFilename(const wxString& rootFilename, wxString& filename, const wxRichTextImageInfo& info, wxRichTextImageBlock& imageBlock);

    /// Determines which max dimension should get priority, and returns new width and height
    static bool ScaleImageSize(int maxImageWidth, int maxImageHeight, int& imageWidth, int& imageHeight);

    /// Whether to flatten images (remove alpha channel)
    void SetFlattenImages(bool flatten) { m_flattenImages = flatten; }
    bool GetFlattenImages() const { return m_flattenImages; }

    /// The mode for flattening images - "parent": use parent colour. "#HHHHHH": use this colour.
    void SetFlattenImagesMode(const wxString& mode) { m_flattenImagesMode = mode; }
    const wxString& GetFlattenImagesMode() const { return m_flattenImagesMode; }

    /// Image quality for JPEG conversion
    int GetImageQuality() const { return m_jpegImageQuality; }
    void SetImageQuality(int quality) { m_jpegImageQuality = quality; }

    /// Set maximum image width on import or export. -1 for no change.
    void SetMaxImageWidth(int maxImageWidth) { m_maxImageWidth = maxImageWidth; }
    int GetMaxImageWidth() const { return m_maxImageWidth; }

    /// Set maximum image height on import or export. -1 for no change.
    void SetMaxImageHeight(int maxImageHeight) { m_maxImageHeight = maxImageHeight; }
    int GetMaxImageHeight() const { return m_maxImageHeight; }

    /// Set units (percentage = true, pixels = false for maximum image width on export.
    void SetMaxImageWidthPercentage(bool b) { m_maxImageWidthPercentage = b; }
    bool GetMaxImageWidthPercentage() const { return m_maxImageWidthPercentage; }

    /// Maximum image to optimize scaling for. E.g. if 800, then only
    /// images with width up to and including 800 will be doubled before shrinking.
    /// -1 or 0 switches off optimization.
    int GetMaxImageWidthForOptimization() const { return m_maxImageWidthForOptimization; }
    void SetMaxImageWidthForOptimization(int w) { m_maxImageWidthForOptimization = w; }

    /// Preserve the original - don't scale or convert
    void SetPreserveGIFImages(bool preserveGIF) { m_preserveGIFImages = preserveGIF; }
    bool GetPreserveGIFImages() const { return m_preserveGIFImages; }

    /// Convert GIF images to PNG
    bool GetConvertGIFImagesToPNG() const { return m_convertGIFImagesToPNG; }
    void SetConvertGIFImagesToPNG(bool b) { m_convertGIFImagesToPNG = b; }

    /// Recompress JPEGs always
    void SetRecompressJPEGImages(bool recompress) { m_recompressJPEGImages = recompress; }
    bool GetRecompressJPEGImages() const { return m_recompressJPEGImages; }

    /// Use specified image file names where possible
    bool GetUseSpecifiedImageFilenames() const { return m_useSpecifiedImageFilenames; }
    void SetUseSpecifiedImageFilenames(bool b) { m_useSpecifiedImageFilenames = b; }

    /// Use alternate SVG images instead of bitmaps, if available
    bool GetUseSVGAlternatives() const { return m_useSVGAlternatives; }
    void SetUseSVGAlternatives(bool b) { m_useSVGAlternatives = b; }

    /// Convert to JPEG
    bool GetConvertToJPEG() const { return m_convertToJPEG; }
    void SetConvertToJPEG(bool b) { m_convertToJPEG = b; }

public:

    bool                m_flattenImages;
    wxString            m_flattenImagesMode;

    /// Convert to JPEG
    bool                m_convertToJPEG;

    /// Max image width on import/export
    int                 m_maxImageWidth;

    /// Max image height on import/export
    int                 m_maxImageHeight;

    /// Maximum image to optimize scaling for. E.g. if 800, then only
    /// images with width up to and including 800 will be doubled before shrinking.
    /// -1 or 0 switches off optimization.
    int                 m_maxImageWidthForOptimization;

    /// Max width expressed as a percentage if true
    bool                m_maxImageWidthPercentage;

    /// Don't scale or convert GIF images
    bool                m_preserveGIFImages;

    /// Convert GIF images to PNG
    bool                m_convertGIFImagesToPNG;

    /// Recompress JPEGs if true
    bool                m_recompressJPEGImages;

    /// Use SVG alternative image where available
    bool                m_useSVGAlternatives;
    
    /// Use specified image file names where possible
    bool                m_useSpecifiedImageFilenames;

    /// Image quality for JPEG conversion
    int                 m_jpegImageQuality;
};

// A class to access default style properties in a style sheet
class wxRichTextStyleSheetDefaults
{
public:
    wxRichTextStyleSheetDefaults(wxRichTextStyleSheet* sheet) { m_sheet = sheet; }

    void SetSheet(wxRichTextStyleSheet* sheet) { m_sheet = sheet; }
    wxRichTextStyleSheet* GetSheet() const { return m_sheet; }

    wxRichTextAttr GetDefaultAttributes() const;
    void SetDefaultAttributes(const wxRichTextAttr& attr);

    wxString GetDefaultParagraphStyle() const;
    void SetDefaultParagraphStyle(const wxString& paraStyle);

    // Apply the defaults, if any
    bool ApplyDefaults(wxRichTextAttr& attr) const;

    wxRichTextStyleSheet* m_sheet;
};

#endif
    // wxHAVE_RICHTEXT2

#endif
    // _RICHTEXTUTILS_H_
