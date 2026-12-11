/////////////////////////////////////////////////////////////////////////////
// Name:        markdown/markdown.h
// Purpose:     Converts markdown to HTML
// Author:      Julian Smart
// Modified by:
// Created:     2018-08-07
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef _MARKDOWN_H_
#define _MARKDOWN_H_

class wxRichTextBuffer;
class wxRichTextParagraphLayoutBox;
class wxTextOutputStream;
class wxMarkdownContainerData;
class wxRichTextParagraph;
class wxRichTextStyleSheet;
class wxRichTextAttr;
class wxRichTextTable;
class wxRichTextObject;
class wxRichTextDrawingInfo;

#include "richtextutils/richtextutils.h"

/*!
    @class wxMarkdownParser
    Parses and converts markdown using the hoedown library.
 */

class wxMarkdownParser
{
    
public:
    wxMarkdownParser();
    ~wxMarkdownParser();

//// Operations

    /// Convert the markdown file to an HTML file using the hoedown parser
    bool ConvertToHTML(const wxString& input, const wxString& output, const wxString& inputEncoding = wxEmptyString);

    /// Is this a markdown extension, except txt?
    static bool IsMarkdownExtension(const wxString& ext);

    /// Get the possible markdown extensions, excluding txt
    static wxArrayString GetMarkdownExtensions();

    /// Get *.markdown; etc.
    static wxString GetMarkdownWildcards();
    
    /// Get a filter of the form Markdown files (*.markdown;...)|*.markdown;...
    static wxString GetMarkdownFileDialogFilter(const wxArrayString& extensions, const wxString& descr = _("Markdown Files"));
    
    /// Try to get a heading from the markdown, to name the section
    static wxString GetHeadingFromMarkdown(const wxString& filename);

    /// Post-process a buffer after importing from markdown/HTML, for example
    /// collating footnotes.
    static bool PostProcessBuffer(wxRichTextBuffer& buffer);

    /// Remove extra characters added to footnotes by markdown parser
    static bool RemoveMarkdownFootnoteCharacters(wxRichTextParagraphLayoutBox& paragraphs);
};

/*!
    @class wxMarkdownWriter
    Writes rich text buffer to markdown text.
 */

class wxMarkdownWriter: public wxRichTextImageWriter
{
    
public:
    wxMarkdownWriter() { Init(); }
    ~wxMarkdownWriter();

    /// Reset internal counters globally. Call before calling WriteBuffer repeatedly.
    static void Reset();

    /// Write the buffer to a file as markdown
    bool WriteBuffer(wxRichTextBuffer& buffer, const wxString& filename);

    /// Write the buffer to a text string as markdown
    bool WriteBuffer(wxRichTextBuffer& buffer, wxString& text);

    /// Write files to the given zip file using the given relative archive names.
    static bool WriteArchive(const wxString& archiveFilename, const wxArrayString& filenames, const wxArrayString& archiveNames);

    /// Write JSON metadata file
    static bool WriteJSONMetadata(const wxString& filename, 
        bool transient = true,
        const wxString& creatorURL = wxEmptyString, const wxString& creatorIdentifier = wxEmptyString,
        const wxString sourceURL = wxEmptyString,
        int version = 2, const wxString& type = wxT("net.daringfireball.markdown"));

// Implementation

    /// Initialisation
    void Init();

    /// Write the buffer recursively
    bool DoWriteBuffer(wxRichTextParagraphLayoutBox& container, wxMarkdownContainerData& data, wxString& text);

    /// Begin formatting a paragraph
    void BeginParagraph(wxRichTextParagraph* para, wxMarkdownContainerData& data, wxString& text);

    /// End formatting a paragraph
    void EndParagraph(wxRichTextParagraph* para, wxMarkdownContainerData& data, wxString& text);

    /// Write a table
    void WriteTable(wxRichTextTable* table, wxMarkdownContainerData& data, wxString& text);

    /// Write an image
    void WriteImage(wxRichTextObject* obj, wxMarkdownContainerData& data, wxString& text);

    /// Write a drawing object
    void WriteDrawingObject(wxRichTextObject* obj, wxMarkdownContainerData& data, wxString& text);

    /// Write an image
    bool DoWriteImage(wxRichTextObject* obj, const wxRichTextImageInfo& info, wxRichTextImageBlock* imageBlock, wxString& text);

    /// Write XML image
    bool DoWriteXML(wxRichTextObject* obj, const wxRichTextDrawingInfo& info, const wxString& content,
                        const wxString& ext, wxString& text);

    /// Does this attribute indicate a heading?
    bool IsHeading(const wxRichTextAttr& attr, int& headingLevel);

    /// Is this paragraph preformatted?
    bool IsPreformatted(const wxString& style) const;

    /// Is this style code?
    bool IsCode(const wxString& style) const;

    /// Style for blockquote output
    const wxString& GetBlockquoteStyle() const { return m_blockquoteStyle; }
    void SetBlockquoteStyle(const wxString& style) { m_blockquoteStyle = style; }

    /// Is this a blockquote style?
    bool IsBlockquote(const wxString& style) const;

    /// Do we have 2 newlines already?
    static bool HaveDoubleNewLine(const wxString& text);

    /// Is this whitespace?
    static bool IsWhitespace(wxChar ch);

    /// Escape special markdown characters
    static void EscapeText(wxString& text);

    /// Check that the first string in a paragraph doesn't contain accidental markdown
    static void EscapeAccidentalMarkdown(wxString& text);

    /// Determine the bullet type of the list item
    static int TypeOfList(wxMarkdownContainerData& containerData, const wxRichTextAttr& thisStyle);

    /// Font attributes
    bool HasStrikethrough(const wxRichTextAttr& attr) const;
    bool HasItalics(const wxRichTextAttr& attr) const;
    bool HasBold(const wxRichTextAttr& attr) const;
    bool HasSuperscript(const wxRichTextAttr& attr) const;
    bool HasSubscript(const wxRichTextAttr& attr) const;

// Accessors

    wxRichTextStyleSheet* GetStyleSheet() const { return m_styleSheet; }
    void SetStyleSheet(wxRichTextStyleSheet* sheet) { m_styleSheet = sheet; }

    const wxString& GetHeadingPrefix() const { return m_headingPrefix; }
    void SetHeadingPrefix(const wxString& h) { m_headingPrefix = h; }

    void SetDestinationFolder(const wxString& folder) { m_destinationFolder = folder; }
    const wxString& GetDestinationFolder() const { return m_destinationFolder; }

    void SetFilePrefix(const wxString& prefix) { m_filePrefix = prefix; }
    const wxString& GetFilePrefix() const { return m_filePrefix; }

    /// Set/get the paragraph style to be used for preformatted text in HTML output
    void SetPreformattedStyle(const wxString& style) { m_preformattedStyle = style; }
    const wxString& GetPreformattedStyle() const { return m_preformattedStyle; }

    /// Set the paragraph style to be used for verbatim HTML output
    void SetVerbatimHTMLStyle(const wxString& style) { m_verbatimHTMLStyle = style; }
    const wxString& GetVerbatimHTMLStyle() const { return m_verbatimHTMLStyle; }

    /// Set the character style to be used for verbatim HTML output
    void SetVerbatimHTMLCharacterStyle(const wxString& style) { m_verbatimHTMLCharacterStyle = style; }
    const wxString& GetVerbatimHTMLCharacterStyle() const { return m_verbatimHTMLCharacterStyle; }

    /// Set the character style to be used for code in HTML output
    void SetCodeStyle(const wxString& style) { m_codeStyle = style; }
    const wxString& GetCodeStyle() const { return m_codeStyle; }

    bool GetUseImageNames() const { return m_useImageNames; }
    void SetUseImageNames(bool b) { m_useImageNames = b; }

    /// A relative path
    const wxString& GetAssetsFolder() const { return m_assetsFolder; }
    void SetAssetsFolder(const wxString& folder) { m_assetsFolder = folder; }

    static wxArrayString& GetAssetFilenames() { return sm_assetFilenames; }
    static wxArrayString& GetAssetArchiveNames() { return sm_assetArchiveNames; }

// Member variables

    wxRichTextStyleSheet*   m_styleSheet;
    wxString                m_headingPrefix;
    wxString                m_preformattedStyle;
    wxString                m_blockquoteStyle;
    wxString                m_verbatimHTMLStyle;
    wxString                m_verbatimHTMLCharacterStyle;
    wxString                m_codeStyle;
    wxString                m_destinationFolder;
    wxString                m_filePrefix;
    wxString                m_assetsFolder;
    wxString                m_footnoteText; // Accumulated for each file
    int                     m_inTable;
    bool                    m_useImageNames;

    static int              sm_imageCounter;
    static int              sm_footnoteCounter;
    static wxArrayString    sm_assetFilenames;
    static wxArrayString    sm_assetArchiveNames;
};

/*!
    @class wxMarkdownContainerData
    Data used when outputting containers
 */

class wxMarkdownContainerData
{
public:
    wxMarkdownContainerData() { Init(); }

    void Init();

    /// Closes lists to level (-1 means close all)
    void CloseLists(wxMarkdownWriter& writer, int level, wxString& str, bool isContinuationParagraph = false, bool emitText = true);

    int IsPreformatted() const { return m_preformatted > 0; }
    void SetPreformatted(int p) { m_preformatted = p; }

    bool InList() const { return m_indents.GetCount() > 0; }

    int IsInFootnote() const { return m_inFootnote > 0; }

    /// Indentation values
    wxArrayInt      m_indents;

    /// Outlines of the current set of lists
    wxArrayInt      m_outlines;

    /// Keeping track list numbering
    wxArrayInt      m_numbering;

    /// Stack of list types: 0 = ol, 1 = ul
    wxArrayInt      m_listTypes;

    wxString        m_currentListStyle;

    int             m_preformatted;
    int             m_inFootnote;
};

#endif
    // _MARKDOWN_H_
