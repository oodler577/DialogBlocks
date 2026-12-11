/////////////////////////////////////////////////////////////////////////////
// Name:        markdown/markdown.cpp
// Purpose:     Converts markdown to HTML
// Author:      Julian Smart
// Modified by:
// Created:     2018-08-07
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

// Includes other headers for precompiled compilation
#include "pch/pch.h"

#include "wx/textfile.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"
#include "wx/textfile.h"
#include "wx/zipstrm.h"

#include "markdown/markdown.h"
#include "fileutils/fileutils.h"
#include "imageutils/imageblock.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextfootnotes.h"
#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextimageobject.h"
#include "richtextutils/richtextimagefield.h"
#include "richtextutils/richtextdrawing.h"
#include "richtextutils/richtextdrawinginfo.h"

#include "document.h"
#include "html.h"

#define DEF_IUNIT 1024
#define DEF_OUNIT 64
#define DEF_MAX_NESTING 16

enum renderer_type {
	RENDERER_HTML,
	RENDERER_HTML_TOC
};

struct option_data {
	char *basename;
	int done;

	/* time reporting */
	int show_time;

	/* I/O */
	size_t iunit;
	size_t ounit;
	const char *filename;

	/* renderer */
	enum renderer_type renderer;
	int toc_level;
	hoedown_html_flags html_flags;

	/* parsing */
	hoedown_extensions extensions;
	size_t max_nesting;
};

wxMarkdownParser::wxMarkdownParser()
{
}

wxMarkdownParser::~wxMarkdownParser()
{
}

bool wxMarkdownParser::ConvertToHTML(const wxString& input, const wxString& output, const wxString& inputEncoding)
{
	struct option_data data;
	clock_t t1, t2;
	FILE *file = stdin;
	hoedown_buffer *ib, *ob;
	hoedown_renderer *renderer = NULL;
	void (*renderer_free)(hoedown_renderer *) = NULL;
	hoedown_document *document;

	/* Parse options */
	//data.basename = argv[0];
    data.basename = 0;
	data.done = 0;
	data.show_time = 0;
	data.iunit = DEF_IUNIT;
	data.ounit = DEF_OUNIT;
	data.filename = NULL;
	data.renderer = RENDERER_HTML;
	data.toc_level = 0;
	data.html_flags = (hoedown_html_flags) 0;
	data.extensions = (hoedown_extensions) 0;
	data.max_nesting = DEF_MAX_NESTING;
    
    //data.filename = input.c_str();

    /*
	{HOEDOWN_EXT_TABLES, "tables", "Parse PHP-Markdown style tables."},
	{HOEDOWN_EXT_FENCED_CODE, "fenced-code", "Parse fenced code blocks."},
	{HOEDOWN_EXT_FOOTNOTES, "footnotes", "Parse footnotes."},

	{HOEDOWN_EXT_AUTOLINK, "autolink", "Automatically turn safe URLs into links."},
	{HOEDOWN_EXT_STRIKETHROUGH, "strikethrough", "Parse ~~stikethrough~~ spans."},
	{HOEDOWN_EXT_UNDERLINE, "underline", "Parse _underline_ instead of emphasis."},
	{HOEDOWN_EXT_HIGHLIGHT, "highlight", "Parse ==highlight== spans."},
	{HOEDOWN_EXT_QUOTE, "quote", "Render \"quotes\" as <q>quotes</q>."},
	{HOEDOWN_EXT_SUPERSCRIPT, "superscript", "Parse super^script."},
	{HOEDOWN_EXT_MATH, "math", "Parse TeX $$math$$ syntax, Kramdown style."},

	{HOEDOWN_EXT_NO_INTRA_EMPHASIS, "disable-intra-emphasis", "Disable emphasis_between_words."},
	{HOEDOWN_EXT_SPACE_HEADERS, "space-headers", "Require a space after '#' in headers."},
	{HOEDOWN_EXT_MATH_EXPLICIT, "math-explicit", "Instead of guessing by context, parse $inline math$ and $$always block math$$ (requires --math)."},

	{HOEDOWN_EXT_DISABLE_INDENTED_CODE, "disable-indented-code", "Don't parse indented code blocks."},

    */

    unsigned int extensions = 0;

    extensions |= HOEDOWN_EXT_TABLES;
    extensions |= HOEDOWN_EXT_FENCED_CODE;
    extensions |= HOEDOWN_EXT_FOOTNOTES;
    extensions |= HOEDOWN_EXT_AUTOLINK;
    extensions |= HOEDOWN_EXT_STRIKETHROUGH;
    extensions |= HOEDOWN_EXT_HIGHLIGHT;
    extensions |= HOEDOWN_EXT_QUOTE; // ?
    extensions |= HOEDOWN_EXT_SUPERSCRIPT;
    extensions |= HOEDOWN_EXT_NO_INTRA_EMPHASIS;
    extensions |= HOEDOWN_EXT_SPACE_HEADERS;
    // extensions |= HOEDOWN_EXT_MATH;
    // extensions |= HOEDOWN_EXT_MATH_EXPLICIT
    // extensions |= HOEDOWN_EXT_DISABLE_INDENTED_CODE;

    data.extensions = (hoedown_extensions) extensions;

#if 0
	argc = parse_options(argc, argv, parse_short_option, parse_long_option, parse_argument, &data);
	if (data.done) return 0;
	if (!argc) return 1;
#endif

	/* Open input file, if needed */
    file = wxFopen(input, wxT("r"));
	if (!file) {
		//fprintf(stderr, "Unable to open input file \"%s\": %s\n", data.filename, strerror(errno));
		return false;
	}

	/* Read everything */
	ib = hoedown_buffer_new(data.iunit);

	if (hoedown_buffer_putf(ib, file)) {
		//fprintf(stderr, "I/O errors found while reading input.\n");
		return false;
	}

	if (file != stdin) fclose(file);

	/* Create the renderer */
	switch (data.renderer) {
		case RENDERER_HTML:
			renderer = hoedown_html_renderer_new(data.html_flags, data.toc_level);
			renderer_free = hoedown_html_renderer_free;
			break;
		case RENDERER_HTML_TOC:
			renderer = hoedown_html_toc_renderer_new(data.toc_level);
			renderer_free = hoedown_html_renderer_free;
			break;
	};

	/* Perform Markdown rendering */
	ob = hoedown_buffer_new(data.ounit);
	document = hoedown_document_new(renderer, data.extensions, data.max_nesting);

	t1 = clock();
	hoedown_document_render(document, ob, ib->data, ib->size);
	t2 = clock();

	/* Cleanup */
	hoedown_buffer_free(ib);
	hoedown_document_free(document);
	renderer_free(renderer);

	/* Write the result */
    FILE* fd = wxFopen(output, wxT("w"));
    bool success = false;
    if (fd)
    {
        success = true;

        wxString head, tail;
        // Put top and tail on HTML
        head << wxT("<html>\n<head>\n");
        if (!inputEncoding.IsEmpty())
            head << wxT("<meta http-equiv=\"Content-Type\" content=\"text/html; charset=") << inputEncoding << wxT("\">\n");
        head << wxT("</head>\n");
        head << wxT("<body>\n");

        tail << wxT("</body>\n</html>\n");

        {
            wxCharBuffer buf(head.ToUTF8());
            fwrite(buf.data(), 1, strlen(buf.data()), fd);
        }

        fwrite(ob->data, 1, ob->size, fd);

        {
            wxCharBuffer buf(tail.ToUTF8());
            fwrite(buf.data(), 1, strlen(buf.data()), fd);
        }

        fclose(fd);
    }
    
	// (void)fwrite(ob->data, 1, ob->size, stdout);
	hoedown_buffer_free(ob);

    return success;
}

wxArrayString wxMarkdownParser::GetMarkdownExtensions()
{
    wxArrayString arr;
    arr.Add(wxT("md"));
    arr.Add(wxT("markdown"));
    arr.Add(wxT("mdown"));
    arr.Add(wxT("mkdn"));
#if 0
    arr.Add(wxT("mkd"));
    arr.Add(wxT("mdwn"));
    arr.Add(wxT("mdtxt"));
#endif
    arr.Add(wxT("text"));
    return arr;
}

bool wxMarkdownParser::IsMarkdownExtension(const wxString& ext)
{
    return GetMarkdownExtensions().Index(ext.Lower()) != wxNOT_FOUND;
}

wxString wxMarkdownParser::GetMarkdownWildcards()
{
    wxArrayString arr(GetMarkdownExtensions());
    wxString wild;
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        wild << wxT("*.") << arr[i];
        if (i < (arr.GetCount()-1))
            wild << wxT(";");
    }
    return wild;
}

// Try to get a heading from the markdown, to name the section
wxString wxMarkdownParser::GetHeadingFromMarkdown(const wxString& filename)
{
    wxString encoding;
    encoding = FileUtilities::GuessEncoding(filename);
    if (encoding.IsEmpty())
        encoding = wxT("UTF-8");

    wxTextFile textFile(filename);
    wxCSConv conv(encoding);
    if (textFile.Open(conv))
    {
        size_t i;
        for (i = 0; i < textFile.GetLineCount(); i++)
        {
            // Find #, #, ##, ...
            wxString token(textFile[i].BeforeFirst(wxT(' ')));
            wxString text(textFile[i].AfterFirst(wxT(' ')));
            token.Trim(true); token.Trim(false);
            text.Trim(true); text.Trim(false);

            if (!text.IsEmpty() &&
                (token == wxT("#") || token == wxT("##") || token == wxT("###") ||
                 token == wxT("####") || token == wxT("#####") || token == wxT("######")
                ))
            {
                wxString endToken = text.AfterLast(wxT(' '));
                if (!endToken.IsEmpty() && endToken[0] == wxT('#'))
                {
                    text = text.BeforeLast(wxT(' '));
                    text.Trim();
                }

                return text;
            }

            // Try underline. === is heading 1, --- is heading 2
            wxString rawLine(textFile[i]);
            if (i > 0 && rawLine.Length() >= 3 && (rawLine.Left(3) == wxT("===") || rawLine.Left(3) == wxT("---")) && !textFile[i-1].IsEmpty())
            {
                return textFile[i-1];
            }
        }
    }
    return wxEmptyString;
}

// Get a filter of the form Markdown files (*.markdown;...)|*.markdown;...
wxString wxMarkdownParser::GetMarkdownFileDialogFilter(const wxArrayString& extensions, const wxString& descr)
{
    wxString filter;
    wxString ex;
    size_t i;
    for (i = 0; i < extensions.GetCount(); i++)
    {
        if (i > 0)
            ex << wxT(";");
        ex << wxT("*.") << extensions[i];
    }
    filter << descr << wxT("(") << ex << wxT(")|") << ex;
    return filter;
}

// Post-process a buffer after importing from markdown/HTML, for example
// collating footnotes.
bool wxMarkdownParser::PostProcessBuffer(wxRichTextBuffer& buffer)
{
    wxRichTextFootnoteArray footnotes;

    // Find footnotes
    {
        wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
        it.FirstParagraph();
        while (it.HasParagraph())
        {
            wxRichTextParagraph* para = it.GetCurrentParagraph();

            bool getNext = true;
            if (para->GetChildCount() > 0)
            {
                wxRichTextField* firstObj = wxDynamicCast(para->GetChild(0), wxRichTextField);

                wxString bookmark = RichTextUtilities::GetBookmarkForBookmarkObject(firstObj);
                if (!bookmark.IsEmpty() && bookmark.Find(wxT("fn")) == 0 && bookmark.Find(wxT("fnref")) == -1)
                {
                    // Find the horizontal rule preceding the first footnote.
                    if (footnotes.GetCount() == 0)
                    {
                        wxRichTextParagraph* previousParagraph = wxDynamicCast(RichTextUtilities::GetPreviousSibling(para), wxRichTextParagraph);
                        if (previousParagraph && previousParagraph->GetChildCount() > 0)
                        {
                            wxRichTextObject* hrule = previousParagraph->GetChild(0);
                            if (hrule && hrule->GetProperties().GetPropertyString(wxT("object-name")) == wxT("hrule"))
                            {
                                wxRichTextCompositeObject* parent = wxDynamicCast(previousParagraph->GetParent(), wxRichTextCompositeObject);
                                if (parent)
                                {
                                    parent->RemoveChild(previousParagraph);
                                    delete previousParagraph;
                                }
                            }
                        }
                    }

                    wxString ref(bookmark.Mid(2));

                    wxRichTextParagraph* p = new wxRichTextParagraph(* para);
                    wxRichTextObject* firstObj2 = wxDynamicCast(p->GetChild(0), wxRichTextObject);
                    p->GetChildren().DeleteObject(firstObj2);

                    p->GetAttributes().SetListStyleName(wxEmptyString);
                    p->GetAttributes().SetLeftIndent(0, 0);
                    p->GetAttributes().SetBulletText(wxEmptyString);
                    p->GetAttributes().SetBulletStyle(0);
                    p->GetAttributes().SetFlags(p->GetAttributes().GetFlags() & ~wxTEXT_ATTR_LEFT_INDENT & ~wxTEXT_ATTR_BULLET_STYLE & ~wxTEXT_ATTR_BULLET_NUMBER & ~wxTEXT_ATTR_BULLET_TEXT & wxTEXT_ATTR_LIST_STYLE_NAME);

                    wxRichTextFootnote footnote;
                    footnote.GetParagraphs().AppendChild(p);
                    footnote.SetBookmark2(ref);

                    it.DeleteCurrentObject();
                    it.NextParagraph();

                    getNext = false;

                    while (it.HasParagraph() && it.GetCurrentParagraph()->GetAttributes().HasBulletStyle() &&
                        (it.GetCurrentParagraph()->GetAttributes().GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_CONTINUATION))
                    {
                        wxRichTextParagraph* p = new wxRichTextParagraph(* it.GetCurrentParagraph());
                        p->GetAttributes().SetListStyleName(wxEmptyString);
                        p->GetAttributes().SetLeftIndent(0, 0);
                        p->GetAttributes().SetBulletText(wxEmptyString);
                        p->GetAttributes().SetBulletStyle(0);
                        p->GetAttributes().SetFlags(p->GetAttributes().GetFlags() & ~wxTEXT_ATTR_LEFT_INDENT & ~wxTEXT_ATTR_BULLET_STYLE & ~wxTEXT_ATTR_BULLET_NUMBER & ~wxTEXT_ATTR_BULLET_TEXT & wxTEXT_ATTR_LIST_STYLE_NAME);
                        footnote.GetParagraphs().AppendChild(p);

                        it.DeleteCurrentParagraph();
                        it.NextParagraph();
                    }

                    RemoveMarkdownFootnoteCharacters(footnote.GetParagraphs());

                    footnotes.Add(footnote);
                }
            }

            if (getNext)
                it.NextParagraph();
        }
    }

    // Next, find the references to the footnotes and insert the footnotes.
    {
        wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextObject* obj = it.GetCurrentObject();
            if (obj->GetAttributes().HasURL())
            {
                wxRichTextURLParser urlParser(obj->GetAttributes().GetURL());
                if (urlParser.HasURL())
                {
                    wxString url = urlParser.GetURL();
                    if (url.Find(wxT("#fn")) == 0)
                    {
                        wxString ref = url.Mid(3);
                        int idx = wxRichTextFootnoteFindByBookmark(footnotes, ref);
                        if (idx != -1)
                        {
                            wxRichTextFootnote footnote = footnotes[idx];
                            footnote.SetBookmark2(wxEmptyString);
                            wxRichTextSpecialObject footnoteObj(wxT("footnote"), wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates());
                            if (footnoteObj.IsValid())
                            {
                                footnote.CopyTo(footnoteObj);
                                wxRichTextObject* childObj = footnoteObj.GetTemplate()->CreateField(footnoteObj);
                                if (childObj)
                                {
                                    // Insert the new object, and delete the old one
                                    wxRichTextParagraph* para = wxDynamicCast(obj->GetParent(), wxRichTextParagraph);
                                    para->InsertChild(childObj, obj);
                                    it.DeleteCurrentObject();
                                }
                            }
                        }
                    }
                }
            }

            it.NextObject();
        }
    }

    // Delete redundant bookmarks
    {
        wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextObject* obj = it.GetCurrentObject();
            wxString bookmark = RichTextUtilities::GetBookmarkForBookmarkObject(obj);
            if (!bookmark.IsEmpty() && bookmark.Find(wxT("fnref")) == 0)
                it.DeleteCurrentObject();
            it.NextObject();
        }
    }

    // Make all tables collapsed since that's normally the best way for Jutoh table
    // operations. Possibly should do this in HTML parsing, but meanwhile do it here.
    {
        wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextTable* obj = wxDynamicCast(it.GetCurrentObject(), wxRichTextTable);
            if (obj)
                obj->GetAttributes().GetTextBoxAttr().SetCollapseBorders(wxTEXT_BOX_ATTR_COLLAPSE_FULL);
            it.NextObject();
        }
    }

    return true;
}

// Remove extra characters added to footnotes by markdown parser
bool wxMarkdownParser::RemoveMarkdownFootnoteCharacters(wxRichTextParagraphLayoutBox& paragraphs)
{
    // First remove links so that we can merge strings and therefore find all relevant characters
    // below
    {
        wxRichTextIterator it(& paragraphs, wxRichTextIterator::RECURSE);
        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextPlainText* obj = wxDynamicCast(it.GetCurrentObject(), wxRichTextPlainText);
            if (obj)
            {
                int idx = obj->GetText().Find((wxChar) 8617);
                if (idx != -1)
                {
                    obj->SetAttributes(wxRichTextAttr());
                }
            }
            it.NextObject();
        }
    }

    wxRichTextDrawingContext context(NULL);
    paragraphs.Defragment(context);

    {
        wxRichTextIterator it(& paragraphs, wxRichTextIterator::RECURSE);
        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextPlainText* obj = wxDynamicCast(it.GetCurrentObject(), wxRichTextPlainText);
            if (obj)
            {
                int idx = obj->GetText().Find((wxChar) 8617);
                if (idx != -1)
                {
                    wxString text = obj->GetText().Left(idx) + obj->GetText().Mid(idx+1);
                    if (idx > 0 && (text[idx-1] == (wxChar) 160 || text[idx-1] == ' '))
                        text = text.Left(idx-1) + text.Mid(idx);

                    obj->SetText(text);
                }
            }
            it.NextObject();
        }
    }
    return true;
}

// wxMarkdownWriter

wxMarkdownWriter::~wxMarkdownWriter()
{
}

int wxMarkdownWriter::sm_imageCounter = 1;
int wxMarkdownWriter::sm_footnoteCounter = 1;
wxArrayString wxMarkdownWriter::sm_assetFilenames;
wxArrayString wxMarkdownWriter::sm_assetArchiveNames;

// Reset internal counters globally
void wxMarkdownWriter::Reset()
{
    sm_imageCounter = 1;
    sm_footnoteCounter = 1;
    sm_assetFilenames.Clear();
    sm_assetArchiveNames.Clear();
}

void wxMarkdownWriter::Init()
{
    m_inTable = 0;
    m_styleSheet = NULL;
    m_preformattedStyle = wxT("*Preformatted*");
    m_verbatimHTMLStyle = wxT("*HTML*");
    m_verbatimHTMLCharacterStyle = wxT("*HTML Text*");
    m_codeStyle = wxT("*Code*");
    m_assetsFolder = wxT("assets");
    m_useImageNames = true;
    m_footnoteText = wxEmptyString;
}

// Is this paragraph preformatted?
bool wxMarkdownWriter::IsPreformatted(const wxString& style) const
{
    if (GetPreformattedStyle().IsEmpty())
        return false;

    wxStringMatch match(GetPreformattedStyle(), wxT("|"), true /* ignore spaces */);
    return match.Matches(style);
}

// Is this a blockquote style?
bool wxMarkdownWriter::IsBlockquote(const wxString& style) const
{
    if (GetBlockquoteStyle().IsEmpty())
        return false;

    wxStringMatch match(GetBlockquoteStyle(), wxT("|"), true /* ignore spaces */);
    return match.Matches(style);
}

// Is this style code?
bool wxMarkdownWriter::IsCode(const wxString& style) const
{
    if (GetCodeStyle().IsEmpty())
        return false;

    wxStringMatch match(GetCodeStyle(), wxT("|"), true /* ignore spaces */);
    return match.Matches(style);
}

// Do we have 2 newlines already?
bool wxMarkdownWriter::HaveDoubleNewLine(const wxString& text)
{
    return (text.Length() > 1 && text[text.Length()-1] == wxT('\n') && text[text.Length()-2] == wxT('\n'));
}

#define MARKDOWN_LOCAL_ESCAPE wxT("%%%ESCAPE%%%")

// Escape special markdown characters
void wxMarkdownWriter::EscapeText(wxString& text)
{
    text.Replace(wxT("\\"), wxT("\\\\"));
    text.Replace(wxT("`"), wxT("\\`"));
    text.Replace(wxT("["), wxT("\\["));
    text.Replace(wxT("]"), wxT("\\]"));
    text.Replace(wxT("{"), wxT("\\{"));
    text.Replace(wxT("}"), wxT("\\}"));
    text.Replace(wxT("#"), wxT("\\#"));
    text.Replace(wxT("<"), wxT("\\<"));
    text.Replace(wxT(">"), wxT("\\>"));
    text.Replace(wxT("~"), wxT("\\~"));
    text.Replace(wxT("*"), wxT("\\*"));
    text.Replace(wxT("_"), wxT("\\_"));
    //text.Replace(wxT("="), wxT("\\="));
    text.Replace(wxT("^"), wxT("\\^"));

    // Allows us to use escaping before this function is called without translating to a literal backslash
    text.Replace(MARKDOWN_LOCAL_ESCAPE, wxT("\\"));
}

// Check that the first string in a paragraph doesn't contain accidental markdown
void wxMarkdownWriter::EscapeAccidentalMarkdown(wxString& text)
{
    if (text.Length() > 1 && text.Left(2) == wxT("- "))
        text = wxString(MARKDOWN_LOCAL_ESCAPE) + text;
    else
    {
        int pos = text.Find(wxT('.'));
        if (pos != wxNOT_FOUND && pos > 0)
        {
            wxString left(text.Left(pos));
            int digitCount = 0;
            int whitespaceCount = 0;
            size_t j;
            for (j = 0; j < left.Length(); j++)
            {
                if (wxIsdigit(left[j]))
                    digitCount ++;
                else if (IsWhitespace(left[j]))
                    whitespaceCount ++;
            }
            // We have found a number followed by a period - escape the period.
            // Doesn't matter if we over-escape due to there being other letters.
            if (digitCount > 0 && (digitCount + whitespaceCount) == pos)
            {
                text = text.Left(pos) + MARKDOWN_LOCAL_ESCAPE + wxT(".") + text.Mid(pos+1);
            }
        }
    }

    // Replace first space at the start of the string as they will be
    // interpreted as preformatted text.
    if (text.Length() > 0 && text[0] == wxT(' '))
        text[0] = (wxChar) 160;
}

bool wxMarkdownWriter::IsWhitespace(wxChar ch)
{
    return (ch == wxT('\n') || ch == wxT(' ') || ch == wxT('\t') || ch == (wxChar) 160 ||
        ch == (wxChar) 8201 || ch == (wxChar) 8198 || ch == (wxChar) 8239);
}


// Write the buffer to a text file

// Hard stuff: links, references
bool wxMarkdownWriter::WriteBuffer(wxRichTextBuffer& buffer, const wxString& filename)
{
    wxFFileOutputStream stream(filename);
    if (!stream.IsOk())
        return false;
    wxTextOutputStream textStream(stream);

    wxString text;
    bool success = WriteBuffer(buffer, text);
    textStream << text;

    return success;
}

bool wxMarkdownWriter::WriteBuffer(wxRichTextBuffer& buffer, wxString& text)
{
    m_styleSheet = buffer.GetStyleSheet();
    wxASSERT(m_styleSheet != NULL);
    if (!m_styleSheet)
        return false;

    wxASSERT(!m_destinationFolder.IsEmpty());
    if (m_destinationFolder.IsEmpty())
        return false;

    wxMarkdownContainerData data;
    bool success = DoWriteBuffer(buffer, data, text);
    text << m_footnoteText;

    return success;
}

bool wxMarkdownWriter::DoWriteBuffer(wxRichTextParagraphLayoutBox& container, wxMarkdownContainerData& data, wxString& text)
{
    bool inItalics = false;
    bool inBold = false;
    bool inStrikethrough = false;
    bool inCode = false;
    bool inSuperscript = false;
    bool inSubscript = false;

    wxString lineBreakChar;
    lineBreakChar << (wxChar) 29;

    wxRichTextIterator it(& container, wxRichTextIterator::NORECURSE);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();
        int headingLevel = 0;
        bool isHeading = IsHeading(para->GetAttributes(), headingLevel);
        
        if (IsPreformatted(para->GetAttributes().GetParagraphStyleName()))
        {
            data.SetPreformatted(1);
            text << wxT("    "); // 4 spaces
        }
        else
        {
            // Only one level of blockquote supported
            if (IsBlockquote(para->GetAttributes().GetParagraphStyleName()))
                text << wxT("> ");

            // Subsequent paragraphs in a footnote need to be indented to indicate they belong in the
            // same footnote
            if (data.IsInFootnote() && RichTextUtilities::GetPreviousSibling(para))
                text << wxT("    ");

            BeginParagraph(para, data, text);
        }

        wxRichTextObjectList::compatibility_iterator paraNode = para->GetChildren().GetFirst();
        while (paraNode)
        {
            wxRichTextObject* obj = paraNode->GetData();
            wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
            wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
            wxRichTextImage* imageObj = wxDynamicCast(obj, wxRichTextImage);
            wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);

            wxRichTextAttr attr(para->GetCombinedAttributes(obj->GetAttributes()));
            wxRichTextAttr nextAttr;

            wxRichTextObject* nextObj = NULL;
            if (paraNode->GetNext())
            {
                nextObj = paraNode->GetNext()->GetData();
                nextAttr = para->GetCombinedAttributes(nextObj->GetAttributes());
            }

            // This encompasses Xrefs as well as normal URLs
            wxString url = wxRichTextSpecialObject::GetActualURL(obj);
            wxRichTextURLParser urlParser(url);

            if (!data.IsPreformatted())
            {
                if (urlParser.HasBookmark())
                {
                    // Only way to do it AFAIK
                    text << wxT("<a name=\"") << urlParser.GetBookmark() << wxT("\"></a>");
                }

                // Open code
                if (attr.HasCharacterStyleName() && IsCode(attr.GetCharacterStyleName()) && !inCode)
                {
                    text << wxT("`");
                    inCode = true;
                }

                // Open strikethrough
                // If this attribute comes from a heading, don't repeat the formatting since it will
                // be applied through styles.
                if (HasStrikethrough(attr) && !(isHeading && HasStrikethrough(para->GetAttributes())) &&
                    !inStrikethrough)
                {
                    text << wxT("~~");
                    inStrikethrough = true;
                }

                // Open bold
                if (HasBold(attr) && !(isHeading && HasBold(para->GetAttributes())) &&
                    !inBold)
                {
                    text << wxT("**");
                    inBold = true;
                }

                // Open italics
                if (HasItalics(attr) && !(isHeading && HasItalics(para->GetAttributes())) &&
                    !inItalics)
                {
                    text << wxT("*");
                    inItalics = true;
                }

                // Open superscript
                if (HasSuperscript(attr) && !(isHeading && HasSuperscript(para->GetAttributes())) &&
                    !inSuperscript)
                {
                    text << wxT("^(");
                    inSuperscript = true;
                }

                // Open subscript
                if (HasSubscript(attr) && !(isHeading && HasSubscript(para->GetAttributes())) &&
                    !inSubscript)
                {
                    text << wxT("<sub>");
                    inSubscript = true;
                }
            }

            // Can only use links with text at present
            if (textObj && urlParser.HasURL())
                text << wxT("[");

            // How to do cross-references?

            if (textObj)
            {
                wxString text2 = textObj->GetText();
                if (m_inTable > 0)
                    text2.Replace(lineBreakChar, wxT(" "));
                else
                    text2.Replace(lineBreakChar, wxT("  \n"));

                if (attr.HasTextEffects() && (attr.GetTextEffects() & (wxTEXT_ATTR_EFFECT_CAPITALS|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS)))
                    text2.MakeUpper();

                if (!inCode && !data.IsPreformatted())
                {
                    // Check we won't accidentally start a list at the beginning of the paragraph.
                    // Make the assumption that styles haven't fragmented the text before
                    // the end of a "number" "period" sequence.
                    if (!text2.IsEmpty() && obj->GetRange().GetStart() == para->GetRange().GetStart())
                    {
                        EscapeAccidentalMarkdown(text2);
                    }

                    EscapeText(text2);
                }

                text << text2;
            }
            else if (imageField)
            {
                WriteDrawingObject(obj, data, text);
            }
            else if (imageObj)
            {
                WriteImage(obj, data, text);
            }
            else if (wxRichTextSpecialObject::IsSpecialObject(obj))
            {
                wxRichTextSpecialObject specialObject(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates(), obj);

                if (specialObject.GetName() == wxT("hrule"))
                {
                    text << wxT("\n-----------\n");
                }
                else if (specialObject.IsValid() && specialObject.GetTemplate()->CanGenerateText(specialObject, obj))
                {
                    wxString text2;

                    int parseBehaviour = specialObject.GetTemplate()->GetParseBehaviour(specialObject, obj, wxRichTextSpecialObjectTemplate::Format_Text);

                    // Parse_ProvideBuffer not currently used in HTML and text, but is for ODT generation.
                    // You can use it if the special object creates a sub-container of content
                    // to be output at this point.
                    if (parseBehaviour & wxRichTextSpecialObjectTemplate::Parse_ProvideBuffer)
                    {
                        // NOT IMPLEMENTED
                    }
                    else
                        text2 << specialObject.GetTemplate()->GenerateTextStart(specialObject, obj, 0);

                    // Now generate the closing code
                    text2 << specialObject.GetTemplate()->GenerateTextEnd(specialObject, obj, 0);

                    if (!inCode && !data.IsPreformatted())
                        EscapeText(text2);

                    text << text2;
                }
                else if (!data.IsPreformatted() && obj->GetProperties().HasProperty(wxT("object-name")) &&
                     obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("footnote"))
                {
                    wxRichTextSpecialObject specialObject(obj);
                    wxRichTextFootnote footnote(true, specialObject);

                    // Syntax:
                    // I have more [^1] to say up here.
                    // [^1]: To say down here.

                    wxMarkdownContainerData footnoteData;
                    footnoteData.m_inFootnote = 1;
                    wxString footnoteText;
                    footnoteText << wxT("[^") << sm_footnoteCounter << wxT("]: ");
                    bool success = DoWriteBuffer(footnote.GetParagraphs(), footnoteData, footnoteText);
                    wxUnusedVar(success);

                    text << wxT("[^") << sm_footnoteCounter << wxT("]");

                    m_footnoteText << footnoteText;

                    sm_footnoteCounter ++;
                }
            }
            else if (table)
            {
                wxMarkdownContainerData data2;
                WriteTable(table, data2, text);
            }
            else if (obj->IsTopLevel())
            {
                wxRichTextParagraphLayoutBox* c = wxDynamicCast(obj, wxRichTextParagraphLayoutBox);
                if (c)
                {
                    wxMarkdownContainerData data2;
                    DoWriteBuffer(* c, data2, text);
                }
            }
#ifdef wxHAVE_RICHTEXT2
            else if (obj->IsKindOf(CLASSINFO(wxRichTextField)) && obj->GetProperties().HasProperty(wxT("Field-Value")))
            {
                wxString value = obj->GetProperties().GetPropertyString(wxT("Field-Value"));
                text << value;
            }
#endif

            // Can only use links with text at present
            if (textObj && urlParser.HasURL())
            {
                wxString title = obj->GetProperties().GetPropertyString(wxT("Title"));
                // Escape quotation marks
                title.Replace(wxT("\""), wxT("\\\""));

                text << wxT("](") << urlParser.GetURL();
                if (!title.IsEmpty())
                    text << wxT(" \"") << title << wxT("\"");
                text << wxT(")");
            }

            if (!data.IsPreformatted())
            {
                // Close subscript
                if (HasSubscript(attr) && !(isHeading && HasSubscript(para->GetAttributes())) &&
                    (!nextObj || !HasSubscript(nextAttr)))
                {
                    text << wxT("</sub>");
                    inSubscript = false;
                }

                // Close superscript
                if (HasSuperscript(attr) && !(isHeading && HasSuperscript(para->GetAttributes())) &&
                    (!nextObj || !HasSuperscript(nextAttr)))
                {
                    text << wxT(")");
                    inSuperscript = false;
                }

                // Close italics
                if (HasItalics(attr) && !(isHeading && HasItalics(para->GetAttributes())) &&
                    (!nextObj || !HasItalics(nextAttr)))
                {
                    text << wxT("*");
                    inItalics = false;
                }

                // Close bold
                if (HasBold(attr) && !(isHeading && HasBold(para->GetAttributes())) &&
                    (!nextObj || !HasBold(nextAttr)))
                {
                    text << wxT("**");
                    inBold = false;
                }

                // Close strikethrough
                if (HasStrikethrough(attr) && !(isHeading && HasStrikethrough(para->GetAttributes())) &&
                    (!nextObj || !HasStrikethrough(nextAttr)))
                {
                    text << wxT("~~");
                    inStrikethrough = false;
                }

                // Close code
                if (inCode && (!nextObj || ! (nextAttr.HasCharacterStyleName() && IsCode(nextAttr.GetCharacterStyleName()))))
                {
                    text << wxT("`");
                    inCode = false;
                }
            }

            paraNode = paraNode->GetNext();
        }

        if (data.IsPreformatted())
        {
            text << wxT("\n");
            if (!it.GetNextParagraph() || !IsPreformatted(it.GetNextParagraph()->GetAttributes().GetParagraphStyleName()))
                text << wxT("\n");
        }
        else
            EndParagraph(para, data, text);

        if (data.IsPreformatted() && (!it.GetNextParagraph() || !IsPreformatted(it.GetNextParagraph()->GetAttributes().GetParagraphStyleName())))
            data.SetPreformatted(0);
        
        it.NextParagraph();
    }

    data.CloseLists(* this, -1000, text);

    return true;
}

bool wxMarkdownWriter::HasStrikethrough(const wxRichTextAttr& attr) const
{
    return (attr.HasTextEffects() && (0 != (attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_STRIKETHROUGH)));
}

bool wxMarkdownWriter::HasItalics(const wxRichTextAttr& attr) const
{
    return (attr.HasFontItalic() && (attr.GetFontStyle() == wxFONTSTYLE_ITALIC));
}

bool wxMarkdownWriter::HasBold(const wxRichTextAttr& attr) const
{
    return (attr.HasFontWeight() && (attr.GetFontWeight() == wxFONTWEIGHT_BOLD));
}

bool wxMarkdownWriter::HasSuperscript(const wxRichTextAttr& attr) const
{
    return (attr.HasTextEffects() && (attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPERSCRIPT));
}

bool wxMarkdownWriter::HasSubscript(const wxRichTextAttr& attr) const
{
    return (attr.HasTextEffects() && (attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUBSCRIPT));
}


void wxMarkdownWriter::BeginParagraph(wxRichTextParagraph* para, wxMarkdownContainerData& data, wxString& text)
{
    wxRichTextAttr thisStyle(para->GetAttributes());

    if (thisStyle.HasLeftIndent() && thisStyle.HasBulletStyle())
    {
        int indent = thisStyle.GetLeftIndent();

        bool isContinuationItem = ((thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_CONTINUATION) != 0);
        wxRichTextListStyleDefinition* listDef = NULL;
        int originalListLevel = -1;
        //wxRichTextParagraphStyleDefinition* paraDef = GetStyleSheet()->FindParagraphStyle(para->GetAttributes().GetParagraphStyleName());

        listDef = GetStyleSheet()->FindListStyle(para->GetAttributes().GetListStyleName());

        originalListLevel = para->GetAttributes().GetOutlineLevel();
        bool haveListItem = para->GetAttributes().HasBulletStyle() && para->GetAttributes().HasListStyleName();

        // Safety check
        if (para->GetAttributes().HasOutlineLevel() && originalListLevel < 0)
            originalListLevel = 0;

        // Try to guess the outline level, if it's not explicitly provided by the paragraph attributes
        if (haveListItem && listDef && !para->GetAttributes().HasOutlineLevel())
            originalListLevel = listDef->FindLevelForIndent(para->GetAttributes().GetLeftIndent()); // todo - should find indent of overall style            

        // 2013-05-08: only close all lists if we're encountering a different list style on the same level.
        // Otherwise, allow nested lists of different types.
        if ((originalListLevel == (int) (data.m_indents.GetCount()-1)) &&
            data.m_currentListStyle != thisStyle.GetListStyleName())
        {
            data.CloseLists(* this, -1000, text);
        }
        else
        {
            // Close levels deeper than this
            data.CloseLists(* this, originalListLevel, text, isContinuationItem);
        }

        data.m_currentListStyle = thisStyle.GetListStyleName();
        
        bool startingList = false;
        int listType = TypeOfList(data, thisStyle);

        bool hasValidListLevels = (originalListLevel != -1 && ((data.m_outlines.GetCount() == 0) || data.m_outlines.Last() != -1));
        
        if (data.m_indents.GetCount() > 0 &&
             ((hasValidListLevels && originalListLevel == data.m_outlines.Last()) ||
              (!hasValidListLevels && indent == data.m_indents.Last())))
        {
        }
        else if (data.m_indents.GetCount() == 0 ||
             (hasValidListLevels && originalListLevel > data.m_outlines.Last()) ||
             (!hasValidListLevels && indent > data.m_indents.Last()))
        {
            startingList = true;

            data.m_indents.Add(indent);
            data.m_outlines.Add(originalListLevel);
            data.m_numbering.Add(0);
            data.m_listTypes.Add(listType);
        }

        if (startingList)
            isContinuationItem = false;

        if (!isContinuationItem)
        {
            if (data.m_numbering.GetCount() > 0)
                data.m_numbering[data.m_numbering.GetCount()-1] ++;
        }
        
        text << wxString().Pad((data.m_indents.GetCount()-1)*2);

        wxString listText;
        if (isContinuationItem)
            listText = wxT("\n    ");
        else if (listType == 0 && thisStyle.HasBulletNumber())
            listText = wxString::Format(wxT("%d. "), thisStyle.GetBulletNumber());
        else if (thisStyle.HasBulletStyle() && (0 != (thisStyle.GetBulletStyle() &
            (wxTEXT_ATTR_BULLET_STYLE_SYMBOL|wxTEXT_ATTR_BULLET_STYLE_STANDARD|wxTEXT_ATTR_BULLET_STYLE_BITMAP))))
        {
            listText = wxT("* ");
        }

        text << listText;

        int headingLevel = 0;
        if (IsHeading(para->GetAttributes(), headingLevel))
        {
            text << wxString().Pad(headingLevel, wxT('#')) << wxT(" ");
        }
    }
    else
    {
        data.CloseLists(* this, -1000, text);
        
        int headingLevel = 0;
        if (IsHeading(para->GetAttributes(), headingLevel))
        {
            text << wxString().Pad(headingLevel, wxT('#')) << wxT(" ");
        }
    }
}

void wxMarkdownWriter::EndParagraph(wxRichTextParagraph* para, wxMarkdownContainerData& data, wxString& text)
{
    if (m_inTable)
        text << wxT(" ");
    else if (data.InList())
    {
        text << wxT("\n");
        // No, shouldn't make any difference. But what if multiline list?
        // 2nd and subsequent paras need separation with an extra newline. In fact
        // any continuation paragraphs.
#if 0
        if (para->GetAttributes().HasParagraphSpacingAfter() && para->GetAttributes().GetParagraphSpacingAfter() > 0)
            text << wxT("\n");
#endif
    }
    else if (!HaveDoubleNewLine(text))
        text << wxT("\n\n");
}

void wxMarkdownWriter::WriteTable(wxRichTextTable* table1, wxMarkdownContainerData& data, wxString& text)
{
    m_inTable ++;

    wxRichTextTable table(* table1);
    table.SetParent(table1->GetParent());

    // 2019-01-06
    // Avoid rows without cells, which is syntactically correct
    {
        int redundantRowCount = 0, redundantColumnCount = 0;
        if (RichTextUtilities::HasRedundantCells(& table, redundantRowCount, redundantColumnCount))
        {
            wxRichTextTable* newTable = new wxRichTextTable;
            newTable->wxRichTextBox::Copy(table);

            if (RichTextUtilities::RemoveRedundantCells(& table, newTable))
            {
                table.Copy(* newTable);
                table.SetParent(table1->GetParent());

                newTable->SetParent(NULL);
                delete newTable;
            }
        }
    }

#if 1
    // Markdown requires the first row to be a header.
    int headerRows = 1;
#else
    int headerRows = 0;
    if (table->GetProperties().HasProperty(wxT("HeaderRows")))
        headerRows = (int) table.GetProperties().GetPropertyLong(wxT("HeaderRows"));
#endif

    int r, c;
    for (r = 0; r < table.GetRowCount(); r++)
    {
        text << wxT("| ");
        int visibleCells = 0;
        for (c = 0; c < table.GetColumnCount(); c++)
        {
            wxRichTextCell* cell = table.GetCell(r, c);
            if (cell && cell->IsShown())
            {
                if (visibleCells > 0)
                    text << wxT(" | ");

                wxMarkdownContainerData data2;
                DoWriteBuffer(* cell, data2, text);

                visibleCells ++;
            }
        }
        text << wxT(" |\n");

        if (headerRows > 0 && headerRows == (r+1))
        {
            visibleCells = 0;
            text << wxT("|");
            for (c = 0; c < table.GetColumnCount(); c++)
            {
                wxRichTextCell* cell = table.GetCell(r, c);
                if (cell && cell->IsShown())
                {
                    if (visibleCells > 0)
                        text << wxT("|");

                    wxTextAttrAlignment alignment = wxTEXT_ALIGNMENT_LEFT;
                    if (cell->GetChildCount() > 0 && cell->GetChild(0)->GetAttributes().HasAlignment())
                        alignment = cell->GetChild(0)->GetAttributes().GetAlignment();

                    if (alignment == wxTEXT_ALIGNMENT_CENTRE)
                        text << wxT(":---:");
                    else if (alignment == wxTEXT_ALIGNMENT_RIGHT)
                        text << wxT("---:");
                    else
                        text << wxT(" --- ");
                
                    visibleCells ++;
                }
            }
            text << wxT("|\n");
        }
    }
    text << wxT("\n");

    m_inTable --;
}

// Write an image
void wxMarkdownWriter::WriteImage(wxRichTextObject* obj, wxMarkdownContainerData& data, wxString& text)
{
    wxRichTextImage* imageObj = wxDynamicCast(obj, wxRichTextImage);

    wxRichTextImageInfo info(imageObj);

    DoWriteImage(obj, info, & imageObj->GetImageBlock(), text);
}

// Write a drawing object
void wxMarkdownWriter::WriteDrawingObject(wxRichTextObject* obj, wxMarkdownContainerData& data, wxString& text)
{
    wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);

    wxRichTextDrawingInfo drawingInfo(imageField);
    wxRichTextImageInfo info;
    drawingInfo.CopyTo(info);

    // TODO: write SVG in drawing object if present; need to refine as per
    // configuration, so need to reproduce config values in
    // this class. See wxRichTextDrawingObjectTemplate::GenerateHTMLStart
    // TODO: convert to JPEG if required

    wxRichTextDrawingObjectTemplate* templ = wxDynamicCast(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object")), wxRichTextDrawingObjectTemplate);
    if (!templ)
        return;

    bool useMathML = false;
    bool useSVG = false;
    bool useBitmap = false;

    int formatsToBeExportedCount = 0;

    wxString formats = templ->GetGlobalProperties().FindPropertyValueString(wxT("Formats"));
    wxString defaultSVGMethod = templ->GetGlobalProperties().FindPropertyValueString(wxT("SVGMethod"));
    formats = formats.Lower();
    formats.Trim(true);
    formats.Trim(false);
    if (formats.IsEmpty() || formats == wxT("all"))
    {
        useMathML = true;
        useSVG = true;
        useBitmap = true;
    }
    else if (formats == wxT("none"))
    {
        // Nothing to do
    }
    else
    {
        wxArrayString formatArr = templ->GetFormatsForTag(drawingInfo.m_tag);
        size_t i;
        for (i = 0; i < formatArr.GetCount(); i++)
        {
            if (formatArr[i] == wxT("mathml"))
                useMathML = true;
            else if (formatArr[i] == wxT("svg"))
                useSVG = true;
            else if (formatArr[i] == wxT("bitmap"))
                useBitmap = true;
        }
    }

    if (useMathML && drawingInfo.m_mathMLContent.IsEmpty() && drawingInfo.m_mathMLResource.IsEmpty())
        useMathML = false;

    if (useSVG && drawingInfo.m_svgContent.IsEmpty() && drawingInfo.m_svgResource.IsEmpty())
        useSVG = false;

    if (useBitmap && !imageField->GetImageBlock().IsOk())
        useBitmap = false;

    if (useMathML)
        formatsToBeExportedCount ++;
    if (useSVG)
        formatsToBeExportedCount ++;
    if (useBitmap)
        formatsToBeExportedCount ++;

    // Say we have a bitmap but no SVG, but we specified SVG in the configuration, then
    // assume that we want to show something at least, so show the image.
    if (formatsToBeExportedCount == 0 && imageField->GetImageBlock().IsOk())
    {
        useBitmap = true;
        formatsToBeExportedCount ++;
    }

    if (formatsToBeExportedCount == 0)
        return;

    {
        if (useMathML)
        {
            wxString content;
            if (!drawingInfo.m_mathMLResource.IsEmpty())
                content = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetTextResource(drawingInfo.m_mathMLResource);
            else if (!drawingInfo.m_mathMLContent.IsEmpty())
                content = drawingInfo.m_mathMLContent;

            if (templ->GetGlobalProperties().FindPropertyValueBool(wxT("StripMathMLNamespacePrefixes")) && content.Find(wxT("<mathml ")) == wxNOT_FOUND)
            {
                RichTextUtilities::RemoveNamespacePrefixes(content);
            }

            DoWriteXML(obj, drawingInfo, content, wxT("mathml"), text);
        }
        
        if (useSVG && (!drawingInfo.m_svgContent.IsEmpty() || !drawingInfo.m_svgResource.IsEmpty()))
        {
            wxString content = drawingInfo.m_svgContent;
            bool useContent = drawingInfo.m_svgResource.IsEmpty();
            if (!drawingInfo.m_svgResource.IsEmpty())
            {
                content = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetTextResource(drawingInfo.m_svgResource);
                useContent = true;
            }

            DoWriteXML(obj, drawingInfo, content, wxT("svg"), text);
        }
        
        if (useBitmap && imageField->GetImageBlock().IsOk())
        {
            DoWriteImage(obj, info, & imageField->GetImageBlock(), text);
        }
    }
}

// Write an image
bool wxMarkdownWriter::DoWriteImage(wxRichTextObject* obj, const wxRichTextImageInfo& info, wxRichTextImageBlock* imageBlock,
    wxString& text)
{
    wxString title = obj->GetProperties().GetPropertyString(wxT("Title"));
    wxString imageName = info.GetName();
    wxString altText = info.GetAltText();

    // TODO: SVG alternative. Or maybe don't implement.
    //if (m_useSVGAlternatives && !info.m_svg.IsEmpty())

    // Escape quotation marks
    title.Replace(wxT("\""), wxT("\\\""));
    altText.Replace(wxT("\""), wxT("\\\""));

    if (imageBlock)
    {
        wxString imageFilename = imageName;
        if (imageFilename.IsEmpty() || !GetUseImageNames())
        {
            if (m_filePrefix.IsEmpty())
                imageFilename = wxT("image");
            else
                imageFilename = m_filePrefix + wxT("_image");

            imageFilename << sm_imageCounter;
            sm_imageCounter ++;
        }
        else
        {
            FileUtilities::StripExtension(imageFilename);
            imageFilename = FileUtilities::MakeValidFilename(imageFilename);
        }

        if (!m_assetsFolder.IsEmpty())
            imageFilename = FileUtilities::AppendPaths(m_assetsFolder, imageFilename);
        
        wxString rootImagePath = FileUtilities::AppendPaths(m_destinationFolder, imageFilename);
        wxString imagePath;
        if (!GetImageFilename(rootImagePath, imagePath, info, * imageBlock))
            return false;

        if (GetAssetFilenames().Index(imagePath) == wxNOT_FOUND)
        {
            if (!wxRichTextImageWriter::WriteImage(rootImagePath, imagePath, info, * imageBlock, obj))
                return false;
        }

        wxString relativeImageFilename = wxFileNameFromPath(imagePath);

        wxString relativeImageURL = wxFileNameFromPath(wxFileSystem::FileNameToURL(relativeImageFilename));
        if (!m_assetsFolder.IsEmpty())
        {
            relativeImageURL = m_assetsFolder + wxT("/") + relativeImageURL;
            relativeImageFilename = m_assetsFolder + wxT("/") + relativeImageFilename;
        }

        // For now, no title text
        text << wxT("![") << altText << wxT("](") << relativeImageURL << wxT(" \"") << title << wxT("\")");

        if (GetAssetFilenames().Index(imagePath) == wxNOT_FOUND)
        {
            sm_assetFilenames.Add(imagePath);
            sm_assetArchiveNames.Add(relativeImageFilename);
        }
    }
    return true;
}

// Write XML image
bool wxMarkdownWriter::DoWriteXML(wxRichTextObject* obj, const wxRichTextDrawingInfo& info, const wxString& content,
    const wxString& ext, wxString& text)
{
    wxString title = obj->GetProperties().GetPropertyString(wxT("Title"));
    wxString imageName = info.GetName();
    wxString altText = info.GetAltText();

    // Escape quotation marks
    title.Replace(wxT("\""), wxT("\\\""));
    altText.Replace(wxT("\""), wxT("\\\""));

    wxString imageFilename = imageName;
    if (imageFilename.IsEmpty() || !GetUseImageNames())
    {
        if (m_filePrefix.IsEmpty())
            imageFilename = wxT("image");
        else
            imageFilename = m_filePrefix + wxT("_image");

        imageFilename << sm_imageCounter;
        sm_imageCounter ++;
    }
    else
    {
        FileUtilities::StripExtension(imageFilename);
        imageFilename = FileUtilities::MakeValidFilename(imageFilename);
    }

    if (!m_assetsFolder.IsEmpty())
        imageFilename = FileUtilities::AppendPaths(m_assetsFolder, imageFilename);
        
    wxString rootImagePath = FileUtilities::AppendPaths(m_destinationFolder, imageFilename);
    wxString imagePath = rootImagePath + wxT(".") + ext;

    if (GetAssetFilenames().Index(imagePath) == wxNOT_FOUND)
    {
        FileUtilities::WriteText(imagePath, content);
    }

    wxString relativeImageFilename = wxFileNameFromPath(imagePath);

    wxString relativeImageURL = wxFileNameFromPath(wxFileSystem::FileNameToURL(relativeImageFilename));
    if (!m_assetsFolder.IsEmpty())
    {
        relativeImageURL = m_assetsFolder + wxT("/") + relativeImageURL;
        relativeImageFilename = m_assetsFolder + wxT("/") + relativeImageFilename;
    }

    // For now, no title text
    text << wxT("![") << altText << wxT("](") << relativeImageURL << wxT(" \"") << title << wxT("\")");

    if (GetAssetFilenames().Index(imagePath) == wxNOT_FOUND)
    {
        sm_assetFilenames.Add(imagePath);
        sm_assetArchiveNames.Add(relativeImageFilename);
    }

    return true;
}

int wxMarkdownWriter::TypeOfList(wxMarkdownContainerData& containerData, const wxRichTextAttr& thisStyle)
{
    // We can use number attribute of li tag but not all the browsers support it.
    // also wxHtmlWindow doesn't support type attribute.

    bool m_is_ul = false;
    if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ARABIC) // |wxTEXT_ATTR_BULLET_STYLE_PERIOD))
    {
    }
    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER)
    {
    }
    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER)
    {
    }
    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER)
    {
    }
    else if (thisStyle.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER)
    {
    }
    else
    {
        m_is_ul = true;
    }

    if (m_is_ul)
        return 1;
    else
        return 0;
}

bool wxMarkdownWriter::IsHeading(const wxRichTextAttr& attr, int& headingLevel)
{
    wxString styleName(attr.GetParagraphStyleName());
    wxArrayString stylePrefixes;
    if (m_headingPrefix.IsEmpty())
    {
        stylePrefixes.Add(wxT("Heading"));
        stylePrefixes.Add(wxT("h"));
    }
    else
        stylePrefixes = DataUtilities::StringToArray(m_headingPrefix, wxT("|"));

    size_t i;
    for (i = 0; i < stylePrefixes.GetCount(); i++)
    {
        wxString headingStr(stylePrefixes[i]);
        headingStr.Trim(true); headingStr.Trim(false);

        if (headingStr != wxT("h"))
            headingStr += wxT(" ");

        wxString styleName2(styleName);
        if (styleName2.Find(wxT("+")) != wxNOT_FOUND)
        {
            styleName2 = styleName2.BeforeFirst(wxT('+'));
            styleName2.Trim(true);
            styleName2.Trim(false);
        }
        int pos = styleName2.Find(headingStr);
        if (pos == 0)
        {
            wxString levelStr = styleName2.Mid(pos + headingStr.Length());
            levelStr.Replace(wxT("_"), wxT(" "));
            int p2 = levelStr.Find(wxT(" "));
            if (p2 != wxNOT_FOUND)
                levelStr = levelStr.Mid(0, p2);
            long levelLong = 0;
            if (levelStr.ToLong(& levelLong) && levelLong > 0)
            {
                if (levelLong > 6)
                    levelLong = 6;
                headingLevel = (int) levelLong;
                return true;
            }
        }
    }

    wxStringMatch match(m_headingPrefix);
    if (match.Matches(attr.GetParagraphStyleName()) && attr.HasOutlineLevel())
    {
        headingLevel = attr.GetOutlineLevel() + 1;
        return true;
    }

    return false;
}

// Write files to the given zip file using the given relative archive names.
bool wxMarkdownWriter::WriteArchive(const wxString& archiveFilename, const wxArrayString& filenames, const wxArrayString& archiveNames)
{
    bool success = true;

    wxASSERT(filenames.GetCount() == archiveNames.GetCount());
    if (filenames.GetCount() != archiveNames.GetCount())
        return false;

    // Now copy the files into the archive
    if (wxFileExists(archiveFilename))
        wxRemoveFile(archiveFilename);

    wxFFileOutputStream outputStr(archiveFilename);
    if (!outputStr.Ok())
        success = false;

    if (success)
    {
        wxZipOutputStream zipStream(outputStr, -1, wxConvUTF8);

        size_t i;
        for (i = 0; i < filenames.GetCount(); i++)
        {
            const wxString& filename(filenames[i]);
            const wxString& archiveName(archiveNames[i]);

            if (wxFileExists(filename))
            {
                wxZipEntry* zipEntry = new wxZipEntry(archiveName);
                zipEntry->SetMethod(wxZIP_METHOD_DEFLATE);

                zipStream.PutNextEntry(zipEntry);

                if (!FileUtilities::CopyFileToStream(zipStream, filename))
                {
                    success = false;
                }
            }
        }

        zipStream.Close();
    }

    return success;
}

// Write JSON metadata file
bool wxMarkdownWriter::WriteJSONMetadata(const wxString& filename, 
        bool transient,
        const wxString& creatorURL, const wxString& creatorIdentifier,
        const wxString sourceURL,
        int version, const wxString& type)
{
    wxFFileOutputStream outputStr(filename);
    if (!outputStr.IsOk())
        return false;

    wxTextOutputStream stream(outputStr);

    stream << wxT("{\n");

    wxRichTextVariantArray arr;
    arr.Add(wxVariant(version, wxT("version")));
    arr.Add(wxVariant(type, wxT("type")));
    arr.Add(wxVariant(transient, wxT("transient")));
    arr.Add(wxVariant(creatorURL, wxT("creatorURL")));
    arr.Add(wxVariant(creatorIdentifier, wxT("creatorIdentifier")));
    arr.Add(wxVariant(sourceURL, wxT("sourceURL")));
    
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        const wxVariant& var(arr[i]);
        bool written = false;

        if (var.GetType() == wxT("bool"))
        {
            stream << wxT("  ") << wxT("\"") << var.GetName() << wxT("\" : ") << (var.GetBool() ? wxT("true") : wxT("false"));
            written = true;
        }
        else if (var.GetType() == wxT("long"))
        {
            stream << wxT("  ") << wxT("\"") << var.GetName() << wxT("\" : ") << (int) var.GetLong();
            written = true;           
        }
        else if (var.GetType() == wxT("string"))
        {
            wxString value = var.GetString();
            if (!value.IsEmpty())
            {
                value.Replace(wxT("/"), wxT("\\"));
                value.Replace(wxT("\""), wxT("\\\""));
                stream << wxT("  ") << wxT("\"") << var.GetName() << wxT("\" : \"") << value << wxT("\"");
                written = true;
            }
        }
        if (written && i < (arr.GetCount()-1))
            stream << wxT(",");
    }

    stream << wxT("}\n");
    return true;
}

void wxMarkdownContainerData::Init()
{
    m_preformatted = 0;
    m_inFootnote = 0;
}

/// Closes lists to given indent (-1000 means close all)
void wxMarkdownContainerData::CloseLists(wxMarkdownWriter& writer, int level, wxString& str, bool isContinuationParagraph, bool emitText)
{
    // Close levels higher than this
    int i = m_outlines.GetCount()-1;
    while (i >= 0)
    {
        int l = m_outlines[i];
        if (l > level)
        {
            if (emitText)
            {
                // TODO anything?
            }
            m_indents.RemoveAt(i);
            m_outlines.RemoveAt(i);
            m_listTypes.RemoveAt(i);
            m_numbering.RemoveAt(i);
        }
        else if (l == level)
        {
            if (emitText)
            {
                //str << wxT("\n");
            }
            break;
        }
        else
            break;

        i --;

        // Emit a blank line after all lists have closed
        if (i == -1 && emitText)
            str << wxT("\n");
    }

    if (m_indents.GetCount() == 0)
        m_currentListStyle = wxEmptyString;
}

