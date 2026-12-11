/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdocument.cpp
// Purpose:     Base rich text document class with some common functionality.
// Author:      Julian Smart
// Modified by:
// Created:     2010-06-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/clipbrd.h"
#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/textfile.h"
#include "wx/variant.h"
#include "wx/clipbrd.h"
#include "wx/sstream.h"

#include "wx/richtext/richtextbuffer.h"
#include "wx/richtext/richtextstyles.h"
#include "wx/richtext/richtextxml.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextautoreplace.h"
#include "richtextutils/richtextproject.h"
#include "richtextutils/richtextdocument.h"
#include "richtextutils/richtextspecial.h"
#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtextactivespellcheck.h"
#endif

#include "datautils/datautils.h"
#include "uiutils/uiutils.h"

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxcontain.h"

// If 1, only purges styles when we open the document. This means that we won't
// have problems when we undo/redo after saving causing old auto styles being applied
// but not present in the style sheet.
#define RTC_PURGE_STYLES_ON_ACTIVATE 1

IMPLEMENT_CLASS(pxRichTextDocument, pxTextNoteDocument)

// bool pxRichTextDocument::sm_alwaysSaveAsBinary = false;

pxRichTextDocument::pxRichTextDocument(const wxString& name):
    pxTextNoteDocument(name)
{
    m_mergedStyleSheet = new wxRichTextStyleSheet;
    m_wordCount = -1;
    m_characterCount = -1;
#ifdef wxHAVE_RICHTEXT2
    m_bufferVersion = 2;
#else
    m_bufferVersion = 1;
#endif
    m_cacheBufferValid = false;
}

void pxRichTextDocument::Copy(const pxRichTextDocument& doc)
{
    m_cacheBufferValid = false;
}

pxRichTextDocument::~pxRichTextDocument()
{
    delete m_mergedStyleSheet;

    InvalidateCacheBuffer();
}

// Load into a buffer
bool pxRichTextDocument::LoadIntoBuffer(wxRichTextBuffer& buffer, int* conversionCount) const
{
    if (!IsLoaded())
    {
        ((pxRichTextDocument*) this)->Load();
    }
    if (!IsLoaded())
        return false;

    // This can set the wxRTC to the same stylesheet as the document,
    // and then they will overwrite each other. So only set this if
    // it has no style sheet already, and it's not associated with a wxRTC
    if (!buffer.GetStyleSheet() && !buffer.GetRichTextCtrl())
        buffer.SetStyleSheet(GetLocalStyleSheet());

    bool success = false;
    if (m_binaryStorage.IsOk())
    {
        m_binaryStorage.ToBuffer(buffer);

#ifdef wxHAVE_RICHTEXT2
        wxASSERT(!buffer.GetProperties().HasProperty(wxT("HasMarkers")));
#endif

        buffer.UpdateRanges();
        success = true;
    }
    else
        success = LoadIntoBuffer(buffer, m_text);

#ifdef wxHAVE_RICHTEXT2
    if (GetBufferVersion() < 2)
    {
        int count = RichTextUtilities::ConvertToRichText2(buffer, wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates());
        if (conversionCount)
            (*conversionCount) = count;
    }
#endif

    ProcessBufferAfterLoading(buffer);

    return success;
}

// Load into a buffer
bool pxRichTextDocument::LoadIntoBuffer(wxRichTextBuffer& buffer, const wxString& text) const
{
    if (!text.IsEmpty())
    {
        wxRichTextXMLHandler xmlHandler;
        xmlHandler.SetFlags(0 /* wxRICHTEXT_HANDLER_CONVERT_FACENAMES */);

        bool success = false;

        wxString theText(text);

#if 0 // def __WXDEBUG__
        {
            wxFileOutputStream stream(wxT("c:\\temp\\rtc.xml"));
            wxTextOutputStream textStream(stream);
            textStream << theText;
        }
#endif

        // Give it two tries
        size_t i;
        for (i = 0; i < 2; i++)
        {
            {
                wxStringInputStream stream(theText);
                success = xmlHandler.LoadFile(& buffer, stream);
            }

            if (success)
            {
                if (i == 1)
                {
                    wxLogWarning(_("The application had to strip line breaks (ASCII 29) from %s to load correctly."), m_name.c_str());
                }

                break;
            }
            else if (i == 0)
            {
                // This may also remove legitimate line breaks, so only use
                // as a last resort.
                DataUtilities::RemoveBadCharacters(theText);
            }
        }

        if (success)
        {
            buffer.UpdateRanges();
            return true;
        }
        else
        {
            wxLogError(_("The application could not load section %s."), m_name.c_str());
            return false;
        }
    }
    else
        return true;
}

// Save buffer to document storage
bool pxRichTextDocument::SaveFromBuffer(wxRichTextBuffer& buffer)
{
    m_text = wxEmptyString;

    // If we are saving, we will now have a mismatch with the cached buffer,
    // so invalidate it.
    if ((& buffer) != (& m_cacheBuffer))
        InvalidateCacheBuffer();

    wxRichTextBuffer* actualBuffer = & buffer;
    wxRichTextBuffer* tempBuffer = NULL;

#ifdef wxHAVE_RICHTEXT2
    if (buffer.GetRichTextCtrl() && MayModifyBufferOnSaving(buffer))
    {
        tempBuffer = new wxRichTextBuffer;
        tempBuffer->wxRichTextParagraphLayoutBox::Copy(buffer);
        actualBuffer = tempBuffer;
    }

    // If we change the buffer for the purposes of saving,
    // and the buffer is part of a wxRTC or maybe stored in a pinboard,
    // we may need to make a copy because it will change the edited buffer
    // storage.
    ProcessBufferBeforeSaving(* actualBuffer);

    if (!buffer.GetRichTextCtrl())
    {
        // Make sure the buffer is as unfragmented as possible,
        // but not if the buffer is 'live' within a rich text control,
        // since it will muck up formatting.
        wxRichTextDrawingContext context(actualBuffer);
        context.EnableVirtualAttributes(false);
        actualBuffer->Defragment(context);
    }

    // Will always be at version 2 if we created or previously
    // loaded the buffer, since we now always convert on loading.
    SetBufferVersion(2);
#endif

    // Invalidate the word count
    SetWordCount(-1);
    SetCharacterCount(-1);

    bool success = false;
    // No longer use old storage format
    //if (GetAlwaysSaveAsBinary())
        success = m_binaryStorage.FromBuffer(* actualBuffer);
#if 0
    else
    {
        m_binaryStorage.Clear();
        success = wxRichTextSaveBufferToXMLString(buffer, m_text);
    }
#endif

    if (tempBuffer)
        delete tempBuffer;
    return success;
}

// Invalidate the cache and clear the buffer if necessary
void pxRichTextDocument::InvalidateCacheBuffer()
{
    if (m_cacheBufferValid)
    {
        if (m_cacheBuffer.GetStyleSheet())
            delete m_cacheBuffer.GetStyleSheet();
        m_cacheBuffer.SetStyleSheet(NULL);
        m_cacheBuffer.Clear();
        m_cacheBufferValid = false;
    }
}

// Load the cache buffer, but not if already loaded and force is false.
bool pxRichTextDocument::LoadCacheBuffer(bool force)
{
    if (GetCacheBufferValid() && !force)
        return true;

    InvalidateCacheBuffer();

    pxDocumentLoader loader(this, false /* don't persist if wasn't already loaded */);

    if (LoadIntoBuffer(m_cacheBuffer))
    {
#ifdef wxHAVE_RICHTEXT2
        wxRichTextDrawingContext context(& m_cacheBuffer);
        m_cacheBuffer.Defragment(context);
#endif

        // Make a copy of the style sheet so it remains even when unloaded
        if (m_cacheBuffer.GetStyleSheet())
            m_cacheBuffer.SetStyleSheet(new wxRichTextStyleSheet(* (m_cacheBuffer.GetStyleSheet())));
        m_cacheBufferValid = true;
        
        // Ensure the merged style sheet is up-to-date.
        // TODO: do we have a memory leak if we apply a style to the cached buffer?
        if (GetSourceStyleSheet())
        {
            MergeStyleSheet(GetSourceStyleSheet());

            wxAutomaticStylesHelper helper(& m_cacheBuffer);
            helper.ApplyStyleSheet(GetLocalStyleSheet());
        }
    }
    else
    {
        m_cacheBuffer.SetStyleSheet(NULL);
    }
    return GetCacheBufferValid();
}

// Unload the data from the document, to free up memory.
bool pxRichTextDocument::Unload()
{
    if (IsLoaded())
    {
        m_text.Empty();
        m_binaryStorage.Clear();
        if (m_mergedStyleSheet)
            m_mergedStyleSheet->DeleteStyles();
        m_currentStyleSheetName.Empty();

        SetLoaded(false);

        // Must have saved. If this is triggered, check if there's somewhere we're not
        // saving before we unload.
        wxASSERT(!IsModified());
    }
    return true;
}

#if 0
// TODO: not sure what use this is; won't be any use in binary storage mode
wxString pxRichTextDocument::GetContent()
{
    if (IsModified() && GetView())
        GetView()->TransferDataToDocument(this);

    Load();

    wxString content(m_text);

    return content;
}
#endif

long pxRichTextDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    wxString contentCache;
    return DoSearchContent(str, searchFrom, flags, contentCache);
}

// Search content, but used cached content string if not empty
long pxRichTextDocument::DoSearchContent(const wxString& str, long searchFrom, int flags, wxString& contentCache)
{
    if (contentCache.IsEmpty())
    {
        pxRichTextDocumentView* view = wxDynamicCast(GetView(), pxRichTextDocumentView);
        if (view && view->GetRichTextCtrl())
        {
             return SearchBuffer(str, searchFrom, flags, contentCache, view->GetRichTextCtrl()->GetBuffer());
        }
        else
        {
            pxDocumentLoader loader(this);
            
            if (IsContentValid())
            {
                wxRichTextBuffer buffer;
                if (LoadIntoBuffer(buffer))
                {
                    long pos = SearchBuffer(str, searchFrom, flags, contentCache, buffer);

                    return pos;
                }
            }
        }
    }

    return -1;
}

// Search footnotes, returning the position of a matching footnote.
long pxRichTextDocument::SearchFootnotes(int WXUNUSED(objectIdx), const wxString& str, long searchFrom, int flags)
{
    pxRichTextDocumentView* view = wxDynamicCast(GetView(), pxRichTextDocumentView);
    if (view && view->GetRichTextCtrl())
    {
        return DoSearchFootnotes(str, searchFrom, flags, view->GetRichTextCtrl()->GetBuffer());
    }
    else
    {
        pxDocumentLoader loader(this);

        if (IsContentValid())
        {
            wxRichTextBuffer buffer;
            if (LoadIntoBuffer(buffer))
            {
                long pos = DoSearchFootnotes(str, searchFrom, flags, buffer);
                return pos;
            }
        }
    }

    return -1;
}

// Search content, but used cached content string if not empty
long pxRichTextDocument::SearchBuffer(const wxString& str, long searchFrom, int flags, wxString& contentCache, wxRichTextBuffer& buffer)
{
    wxString target(str);
    if (flags & pxSEARCH_CASE_INSENS)
        target.MakeLower();

#if joUSE_REGEX
    bool useRegex = (target.Length() > 0) && (target[0] == wxT('|'));
    if (useRegex)
        target = target.Mid(1);
    
    wxRegEx regExp;
    if (useRegex)
    {
        if (!regExp.Compile(target))
            useRegex = false;
    }
#endif

    wxString toSearch = contentCache;

    if (toSearch.IsEmpty())
    {
#ifdef wxHAVE_RICHTEXT2
        toSearch = RichTextUtilities::RichTextBufferToPlainTextFlattening(buffer);
#else
        toSearch = RichTextUtilities::RichTextBufferToPlainTextPreservingPositions(buffer);
#endif

        contentCache = toSearch;
    }

    if (flags & pxSEARCH_CASE_INSENS)
        toSearch.MakeLower();

    if (searchFrom > 0 && searchFrom < (int) toSearch.Length())
        toSearch = toSearch.Mid(searchFrom);

    int ret = -1;
    while (!toSearch.IsEmpty() && ret == -1)
    {
#if joUSE_REGEX
        if (useRegex)
        {
            size_t start, end;
            if (regExp.Matches(toSearch))
            {
                if (regExp.GetMatch(& start, & end))
                {
                    ret = start;
                }
            }
            // No more matches if we didn't find it first time.
            break;
        }
        else
#endif
        {
            ret = toSearch.Find(target); // -1 or index in string
            if (ret != -1 && !contentCache.IsEmpty() && (flags & pxSEARCH_WHOLE_WORD))
            {
                // If we're searching for a whole word, then we fail the match
                // if either there's an alphanumeric character to the left, or to the right.
                bool alphaNumToLeft = searchFrom > 0 && wxIsalnum(contentCache[(size_t)(searchFrom+ret-1)]);
                bool alphaNumToRight = ((searchFrom + ret + target.Length()) < (contentCache.Length()))
                    && wxIsalnum(contentCache[(size_t) (searchFrom + ret + target.Length())]);
                
                if (alphaNumToLeft || alphaNumToRight)
                {
                    // Carry on searching
                    toSearch = toSearch.Mid(1);
                    searchFrom ++;
                    ret = -1;
                }
                else
                    break;
            }
            else
                break;
        }
    }

    if (ret != -1)
        ret += searchFrom;

    // We should now have an accurate wxRTC position.
    // TODO: when we allow nested objects, this has to change
    // because positions depend on level. Unless we deliberately
    // flatten them for the purposes of this function,
    // and somehow unflatten them when highlighting the found text.

    return (long) ret;
}

// Search for a matching footnote from this point in the (top-level) buffer.
// We return the buffer position, not within the footnote, since we intend to simply
// flag up that the footnote contains a match.
long pxRichTextDocument::DoSearchFootnotes(const wxString& str, long searchFrom, int flags, wxRichTextBuffer& buffer)
{
    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (obj && obj->GetRange().GetStart() >= searchFrom)
        {
            if (wxRichTextSpecialObject::IsBufferObject(obj))
            {
                wxRichTextSpecialObject specialObject(obj);
                // Recurse into footnotes and similar objects, in case there are index entries there.
                wxRichTextBufferObjectInfo info(specialObject);
                wxRichTextBuffer objBuffer;
                info.CopyToBuffer(objBuffer);

                wxString contentCache;
                long pos = SearchBuffer(str, searchFrom, flags, contentCache, objBuffer);
                if (pos != -1)
                {
                    // TODO: flatten in RTC2
                    return obj->GetRange().GetStart();
                }
            }
        }
        it.NextObject();
    }
    return -1;
}

// Merge the source sheet with the internal merged sheet.
bool pxRichTextDocument::MergeStyleSheet(wxRichTextStyleSheet* sourceSheet)
{
    // TODO: reset style in wxRTC in case we get dangling pointers?

    // Eventually we'll write code to purge unused auto styles but for now don't bother
    // wxArrayString autoParaStyles, autoCharStyles, autoListStyles;

    if (!m_mergedStyleSheet)
        m_mergedStyleSheet = new wxRichTextStyleSheet;

    if (sourceSheet)
    {
        RichTextUtilities::MergeStyleSheet(sourceSheet, m_mergedStyleSheet);
#ifdef wxHAVE_RICHTEXT2
        m_mergedStyleSheet->GetProperties() = sourceSheet->GetProperties();
#endif
    }

    return true;
}

// Merge the automatic styles in the control's sheet into the internal merged sheet.
bool pxRichTextDocument::MergeAutomaticStyles(wxRichTextStyleSheet* richTextCtrlSheet)
{
    pxRichTextDocumentView* view = wxDynamicCast(GetView(), pxRichTextDocumentView);
    wxASSERT(view != NULL); // only call this function when it's displayed - no need to do so otherwise since we do it on activation
    if (!view)
        return false;
    return view->GetRichTextContainerWindow()->MergeAutomaticStyles(richTextCtrlSheet);    
}

// Remove unused automatic styles
int pxRichTextDocument::PurgeUnusedAutomaticStyles()
{
    pxRichTextDocumentView* view = wxDynamicCast(GetView(), pxRichTextDocumentView);
    // JACS 2010-09-16 - actually we may do this before saving, even if
    // document wasn't being viewed.
    // Ah, but we need to use the view to get the buffer.
    // wxASSERT(view != NULL); // only call this function when it's displayed - no need to do so otherwise since we do it on activation
    if (!view || !m_mergedStyleSheet || !view->GetRichTextCtrl())
        return 0;

    wxRichTextBuffer* buffer = & view->GetRichTextCtrl()->GetBuffer();

    wxArrayString autoStyles, autoCharStyles, autoBoxStyles;
    RichTextUtilities::FindAutomaticStyles(*buffer, autoStyles, autoCharStyles, autoBoxStyles);

    int count = RichTextUtilities::PurgeUnusedAutomaticStyles(m_mergedStyleSheet,
        view->GetRichTextCtrl()->GetStyleSheet(), autoStyles, autoCharStyles, autoBoxStyles);

    return count;
}

/// Get the client data associated with the window
pxRichTextProject* pxRichTextDocument::GetRichTextProject() const
{
    return wxDynamicCast(GetProject(), pxRichTextProject);
}

// Get or calculate the word count
int pxRichTextDocument::GetOrCalculateWordCount(const wxString& paragraphsToExclude, int& charCount, bool onlyIfFast, bool forceRecount, bool countFootnotes)
{
    if (m_wordCount == -1 || m_characterCount == -1 || forceRecount)
    {
        int oldValue = m_wordCount;
        int oldCharacterCount = m_characterCount;

        bool wasLoaded = IsLoaded();
        if (!wasLoaded)
        {
            Load();

            if (m_wordCount != -1 && m_characterCount != -1 && !forceRecount)
            {
                // We have a valid cached word count, so can return now.
                if (!pxGetProjectManager().GetKeepDocumentsInMemory())
                    Unload();

                charCount = m_characterCount;
                return m_wordCount;
            }
        }

        if (IsLoaded())
        {
            pxRichTextDocumentView* view = wxDynamicCast(GetView(), pxRichTextDocumentView);
            if (view && view->GetRichTextCtrl())
            {
                m_wordCount = RichTextUtilities::CountWords(view->GetRichTextCtrl()->GetBuffer(), paragraphsToExclude, m_characterCount, wxRichTextRange(-1, -1), countFootnotes);
                charCount = m_characterCount;

                // Ensure we will save this document
                if (((m_wordCount != oldValue && oldValue != -1) || (m_characterCount != oldCharacterCount && oldCharacterCount != -1))
                    && !IsModified() && !GetProject()->IsReadOnly())
                {
                    SetModified(true);
                }

                return m_wordCount;
            }

            // If we need it to be quick, we have to return here because
            // loading into a buffer can take a long time in some cases.
            if (onlyIfFast && !forceRecount)
                return -1;

            wxRichTextBuffer buffer;
            if (LoadIntoBuffer(buffer))
            {
                m_wordCount = RichTextUtilities::CountWords(buffer, paragraphsToExclude, m_characterCount, wxRichTextRange(-1, -1), countFootnotes);

                // Save this document
                if ((m_wordCount != oldValue || m_characterCount != oldCharacterCount) && /* oldValue != -1 && */ !IsModified() && !GetProject()->IsReadOnly())
                {
                    SetModified(true);
                    Save(pxSAVE_QUIET);
                }
            }

            if (!wasLoaded && !pxGetProjectManager().GetKeepDocumentsInMemory())
                Unload();
        }
    }

    charCount = m_characterCount;

    if (m_wordCount != -1)
        return m_wordCount;
    else
        return 0;
}

IMPLEMENT_CLASS(pxRichTextDocumentTemplate, pxDocumentTemplate)

pxRichTextDocumentTemplate::pxRichTextDocumentTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pxDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, true)
{
}

bool pxRichTextDocumentTemplate::CanPasteNewFromClipboard(pxDocument* parent)
{
    bool canPaste = false;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            canPaste = true;
        }
        wxTheClipboard->Close();
    }
    return canPaste;
}

pxDocument* pxRichTextDocumentTemplate::PasteNewFromClipboard(pxDocument* parent)
{
    pxDocument* doc = (pxDocument*) NULL;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            wxTextDataObject data;
            wxTheClipboard->GetData(data);
            wxString text(data.GetText());

            wxString str(text);
            str.Trim(false);
            str.Trim(true);
            str = str.BeforeFirst(_T('\n'));
            str = str.BeforeFirst(_T('\r'));

            if (str.Len() > 40)
            {
                str = str.Left(40) + _T("...");
            }

            doc = CreateDocument();
            doc->SetName(str);

            pxRichTextDocument* richTextDoc = wxDynamicCast(doc, pxRichTextDocument);
            if (richTextDoc)
            {
                wxRichTextBuffer buffer;
                buffer.InsertTextWithUndo(0, text, NULL, 0);
                richTextDoc->SaveFromBuffer(buffer);
                richTextDoc->SetLoaded(true);
            }
            // ((pxRichTextDocument*)doc)->SetText(text);

        }
        wxTheClipboard->Close();
    }
    return doc;
}

IMPLEMENT_CLASS(pxRichTextDocumentView, pxView)

BEGIN_EVENT_TABLE(pxRichTextDocumentView, pxView)
END_EVENT_TABLE()

pxRichTextDocumentView::pxRichTextDocumentView(const wxString& name):
  pxView(name)
{
    m_richTextContainerWindow = NULL;
    m_richTextCtrl = NULL;
}

pxRichTextDocumentView::~pxRichTextDocumentView()
{
}

// Apply rich text to the control.
bool pxRichTextDocumentView::SetRichText(/* wxString& text, */ bool restoreInsertionPoint)
{
    wxASSERT_MSG( (GetRichTextCtrl() != NULL), _T("Content window not found in SetRichText"));

    pxRichTextDocument* textDoc = wxDynamicCast(GetDocument(), pxRichTextDocument);
    pxRichTextEditorCtrl* richTextCtrl = wxDynamicCast(GetRichTextCtrl(), pxRichTextEditorCtrl);

    richTextCtrl->Freeze();

    int margin = 4;
    wxString strFont;
    GetRichTextContainerWindow()->GetConfig()->Read(_T("Aesthetics/ScrapsFont"), & strFont);

    {
        wxFont font;
        if (!strFont.IsEmpty())
            font = DataUtilities::StringToFont(strFont);
        
        // Should set the correct margin
        GetRichTextContainerWindow()->SetEditCtrlFont(font, false);

        margin = richTextCtrl->GetBuffer().GetLeftMargin();
    }

    // JACS: don't want to do this every time
    // GetRichTextContainerWindow()->SetFontSizeIncrement(0);

    if (richTextCtrl && textDoc->GetText().IsEmpty() && !textDoc->GetBinaryStorage().IsOk())
    {
        richTextCtrl->SetIgnoreUpdate(true);
        richTextCtrl->ClearAll();
        richTextCtrl->SetIgnoreUpdate(false);
    }
    else if (richTextCtrl) // && stIsXML(text))
    {
        richTextCtrl->SetIgnoreUpdate(true);

        bool modified = textDoc->IsModified();

        richTextCtrl->ClearAll();

        if (!textDoc->LoadIntoBuffer(richTextCtrl->GetBuffer()))
        {
            if (!textDoc->GetText().IsEmpty())
                richTextCtrl->ChangeValue(textDoc->GetText());
        }

        // Ensure we use the correct margin as previously set via SetEditCtrlFont
        richTextCtrl->SetMargins(margin, margin);

#ifdef wxHAVE_RICHTEXT2
        if (richTextCtrl->GetAutomaticSpellChecking() && wxRichTextActiveSpellCheck::Get())
        {
            if (wxRichTextActiveSpellCheck::Get()->IsEnabled())
                wxRichTextActiveSpellCheck::Get()->ApplyGlobalSpellCheck(richTextCtrl->GetBuffer());
            else
                wxRichTextActiveSpellCheck::Get()->RemoveMarkup(richTextCtrl->GetBuffer());
        }
#endif

        // This is required so that there are cached lines for ShowPosition to work
        richTextCtrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
        richTextCtrl->LayoutContent();
        richTextCtrl->Refresh();
        richTextCtrl->Update();

        wxASSERT_MSG(richTextCtrl->GetMargins().x > 0 && richTextCtrl->GetMargins().y > 0, wxT("Margins are zero!"));

        textDoc->SetModified(modified);

        richTextCtrl->SetIgnoreUpdate(false);
    }
#if 0
    else
    {
        wxString text2(text);
        text2.Replace(wxT("\n\n"), wxT("\n"));
        GetRichTextCtrl()->ChangeValue(text2);
    }
#endif

    if (textDoc->GetSourceStyleSheet() != textDoc->GetLocalStyleSheet())
        textDoc->MergeStyleSheet(textDoc->GetSourceStyleSheet());

    GetRichTextContainerWindow()->ApplyStyleSheet(textDoc->GetLocalStyleSheet());

    textDoc->SetCurrentStyleSheetName(textDoc->GetSourceStyleSheet()->GetName());

    // Unfortunately when we clear a new text control, the style sheet is not yet initialised,
    // so apply the current style to the buffer doesn't work correctly (the Normal style is not
    // found). So, when initialising a new scrap, we must apply the Normal style at this point.
    // Alternatively - make sure the style sheet is initialised earlier.

#ifdef wxHAVE_RICHTEXT2
    wxRichTextRange bufferRange = richTextCtrl->GetBuffer().GetOwnRange();
#else
    wxRichTextRange bufferRange = richTextCtrl->GetBuffer().GetRange();
#endif
    if (bufferRange.GetLength() == 1)
    {
        wxRichTextParagraph* p = RichTextUtilities::GetFirstParagraph(richTextCtrl->GetBuffer());
        if (!p || !p->GetAttributes().HasParagraphStyleName())
        {
            wxRichTextAttr defaultStyle;
            defaultStyle.SetParagraphStyleName(wxT("Normal"));
            richTextCtrl->GetBuffer().SetStyle(bufferRange, defaultStyle, wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY);
        }
#if !defined(wxHAVE_RICHTEXT2)
        richTextCtrl->GetBuffer().SetDirty(true);
#endif
        richTextCtrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
        //richTextCtrl->Refresh();
    }

    richTextCtrl->Thaw();

    int charCount = 0;
    textDoc->SetWordCount(RichTextUtilities::CountWords(richTextCtrl->GetBuffer(), textDoc->GetParagraphsToExclude(), charCount, wxRichTextRange(-1, -1), textDoc->GetCountFootnotes()));
    textDoc->SetCharacterCount(charCount);

    return true;
}

#if 0
// OBSOLETE since we have different ways of storing the content
// Get the rich text from the control
wxString pxRichTextDocumentView::GetRichText()
{
    wxASSERT_MSG( (GetRichTextCtrl() != NULL), _T("Content window not found in GetRichText"));

    wxRichTextCtrl* richTextCtrl = GetRichTextCtrl();
    wxString value;
    
    if (!wxRichTextSaveBufferToXMLString(richTextCtrl->GetBuffer(), value))
        value = richTextCtrl->GetValue();

#if 0
    // Too slow, since it appends to a string
    wxStringOutputStream stream(& value);
    
    if (!handler.SaveFile(& richTextCtrl->GetBuffer(), stream))
        value = richTextCtrl->GetValue();
#endif

    return value;
}
#endif

// Find the text control that has the focus,
// or the main text control if none.
wxWindow* pxRichTextDocumentView::GetFocusTextCtrl() const
{
    wxWindow* win = wxWindow::FindFocus();
    pxViewContainerWindow* viewContainer = wxDynamicCast(m_window, pxViewContainerWindow);

    if (viewContainer->GetHeaderWindow()->GetTextCtrl() == (wxTextCtrl*) win)
        return win;
    else
        return GetRichTextCtrl();
}

wxRichTextEditorContainerWindow* pxRichTextDocumentView::GetActualRichTextContainerWindow() const
{
    return m_richTextContainerWindow;
}

// Notify style sheet changed
void pxRichTextDocumentView::DoSourceStyleSheetChanged(wxRichTextStyleSheet* sheet)
{
    GetRichTextContainerWindow()->DoStyleSheetChanged(sheet);
}

// Set the focus to the main content window
bool pxRichTextDocumentView::SetFocus()
{
    wxLogNull logNull; // suppress error if focus doesn't happen
    wxWindow* focusWindow = wxWindow::FindFocus();
    if (!UIUtilities::IsDescendant(GetWindow(), focusWindow))
    {
        if (GetRichTextCtrl() && !pxFocusSuppressor::SuppressFocus())
            GetRichTextCtrl()->SetFocus();
    }
    return true;
}

// Import, prompting for a file to import.
bool pxRichTextDocumentView::Import(wxWindow* parent)
{
    if (!GetRichTextCtrl())
        return false;

    wxString wildcard;

    wildcard = _T("Text files (*.txt)|*.txt|All files (*.*)|*.*");

    wxFileDialog dialog(parent, _("Import text file"), wxEmptyString, wxEmptyString,
        wildcard, wxFD_OPEN);

    if ((dialog.ShowModal() == wxID_OK) && wxFileExists(dialog.GetPath()))
    {
        wxString str(dialog.GetPath());
        DataUtilities::RemoveBadCharacters(str);
        GetDocument()->SetModified(true);
        return GetRichTextCtrl()->LoadFile(str);
    }

    return false;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxRichTextDocumentView::TransferDataToDocument(pxDocument* doc)
{
    wxASSERT_MSG( (GetRichTextCtrl() != NULL), _T("Content window not found in Deactivate"));

    pxRichTextDocument* textDoc = (pxRichTextDocument*) doc;

    pxRichTextEditorCtrl* richTextCtrl = wxDynamicCast(GetRichTextCtrl(), pxRichTextEditorCtrl);
    wxString value;
    if (richTextCtrl)
    {
        textDoc->InvalidateCacheBuffer();

#if !RTC_PURGE_STYLES_ON_ACTIVATE
        if (textDoc->PurgeUnusedAutomaticStyles() > 0)
        {
            GetRichTextContainerWindow()->UpdateStyleUI(textDoc->GetLocalStyleSheet());
        }
#endif

        textDoc->SaveFromBuffer(richTextCtrl->GetBuffer());

        int charCount = 0;
        textDoc->SetWordCount(RichTextUtilities::CountWords(richTextCtrl->GetBuffer(), textDoc->GetParagraphsToExclude(), charCount, wxRichTextRange(-1, -1), textDoc->GetCountFootnotes()));
        textDoc->SetCharacterCount(charCount);
        textDoc->SetInsertionPoint(FindInsertionPoint(richTextCtrl));
    }
#if 0
    else
    {
        textDoc->SetText(GetRichTextCtrl()->GetValue());
    }
#endif

    textDoc->SetLoaded(true);

    return true;
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxRichTextDocumentView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pxContainerWindow*) NULL), _T("Container window not found in Activate"));

    pxViewContainerWindow* containerWindow = wxDynamicCast(m_window, pxViewContainerWindow);
    containerWindow->Show(true);
    containerWindow->ShowHeader(GetDocument()->GetName());

    m_richTextContainerWindow->SetFontSizeIncrement(0);

    wxASSERT_MSG( (GetRichTextCtrl() != NULL), _T("Content window not found in Activate"));

    if (GetRichTextCtrl())
    {
        GetRichTextCtrl()->SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));
        m_richTextContainerWindow->ApplyRichTextCtrlColours(GetRichTextCtrl());
    }

    pxRichTextDocument* doc = wxDynamicCast(GetDocument(), pxRichTextDocument);
    m_richTextContainerWindow->SetDocument(doc);

    bool justLoaded = false;
    bool justConverted = false;
    if (!doc->IsLoaded())
    {
        justLoaded = true;
        doc->Load();
    }

    // We won't need the cache buffer if we have the document loaded
    doc->InvalidateCacheBuffer();

#ifdef wxHAVE_RICHTEXT2
    if (doc->GetBufferVersion() < 2 && doc->IsLoaded())
    {
        // Convert from RTC1 to RTC2
        wxRichTextBuffer buffer;
        int conversionCount = 0;
        if (doc->LoadIntoBuffer(buffer, & conversionCount))
        {
            if (conversionCount > 0)
            {
                doc->SaveFromBuffer(buffer);
            }

            doc->SetBufferVersion(2);
            justLoaded = false;

            if (!doc->GetProject()->IsReadOnly())
                justConverted = true;

            // Can't do this, because it calls TransferDataFromView, and cancels out our saved buffer.
            // We could 
            //doc->Save(pxSAVE_QUIET);
        }
    }
#endif

    TransferDataToView(doc);

#if RTC_PURGE_STYLES_ON_ACTIVATE
    if (doc->PurgeUnusedAutomaticStyles() > 0)
    {
        GetRichTextContainerWindow()->UpdateStyleUI(doc->GetLocalStyleSheet());
    }
#endif

    if (justLoaded)
        doc->SetModified(false);
    if (justConverted)
        doc->SetModified(true);

    if (doc->GetProject()->IsReadOnly())
    {
        GetRichTextCtrl()->SetEditable(false);
        m_richTextContainerWindow->SetEditorEnabled(false);
        if (m_richTextContainerWindow->GetToolBar())
            m_richTextContainerWindow->GetToolBar()->Enable(false);
    }

    GetRichTextCtrl()->Refresh();

    return true ;
}

// Deactivate the view
bool pxRichTextDocumentView::Deactivate(int flags)
{
    wxASSERT_MSG( (GetRichTextCtrl() != NULL), _T("Content window not found in Deactivate"));

    pxRichTextDocument* doc = wxDynamicCast(GetDocument(), pxRichTextDocument);

    // Conserve memory by clearing the cache when closing a document view
    doc->InvalidateCacheBuffer();

    if (GetRichTextCtrl())
    {
        doc->SetInsertionPoint(FindInsertionPoint(GetRichTextCtrl()));
        // Don't clear this, because it can cause flashing if reusing
        // the same control to load another document.
        // GetRichTextCtrl()->ChangeValue(wxEmptyString);
    }

    if (doc->IsModified() && doc->IsLoaded())
    {
        if (doc->GetProject()->IsReadOnly() || doc->Save())
            doc->SetModified(false);
        else
            return false;
    }

    m_richTextContainerWindow->SetDocument(NULL);
    m_richTextContainerWindow->UpdateStyleUI(NULL);

    if (flags & pxDEACTIVATE_HIDE_WINDOWS)
    {
        GetWindow()->Show(false);
    }

    return true;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxRichTextDocumentView::TransferDataToView(pxDocument* doc)
{
    wxASSERT_MSG( (GetRichTextCtrl() != NULL), _T("Content window not found in Activate"));

    return SetRichText(true);
}

// Find the insertion point at the top level, so we don't use the insertion point
// in a nested container.
long pxRichTextDocumentView::FindInsertionPoint(wxRichTextCtrl* ctrl)
{
    long insertionPt = ctrl->GetInsertionPoint();
#if !defined(wxHAVE_RICHTEXT2)
    return insertionPt;
#else
    wxRichTextCompositeObject* p = ctrl->GetFocusObject();
    if (!p->GetParent())
        return insertionPt;
    else
    {
        while (p && p->GetParent())
        {
            // Say we reach a table, whose parent is the overall buffer (which doesn't have a parent).
            // Stop here, and use the start of the table's range as the insertion point.
            if (!p->GetParent()->GetParent())
                return p->GetRange().GetStart();

            p = wxDynamicCast(p->GetParent(), wxRichTextCompositeObject);
        }
    }
    return 0;
#endif
}

IMPLEMENT_CLASS(pxRichTextDocumentContainerWindow, wxRichTextEditorContainerWindow)

BEGIN_EVENT_TABLE(pxRichTextDocumentContainerWindow, wxRichTextEditorContainerWindow)
    EVT_RICHTEXT_STYLE_CHANGED(wxID_ANY, pxRichTextDocumentContainerWindow::OnChangeStyle)
#ifdef wxHAVE_RICHTEXT2
    EVT_RICHTEXT_PROPERTIES_CHANGED(wxID_ANY, pxRichTextDocumentContainerWindow::OnPropertiesChanged)
#endif
    EVT_RICHTEXT_STYLESHEET_CHANGED(wxID_ANY,   pxRichTextDocumentContainerWindow::OnChangeStyleSheet)

#ifdef __WXMAC__
    EVT_IDLE(pxRichTextDocumentContainerWindow::OnIdle)
#endif

END_EVENT_TABLE()

bool pxRichTextDocumentContainerWindow::Create(const wxString& toolbarName, wxImageCache* imageCache, wxWindow* p, wxWindowID id,
                            const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    return wxRichTextEditorContainerWindow::Create(toolbarName, imageCache, p, id, pos, size, style|wxEDITOR_EXTRA_STYLE_RULE_UNDER_TOOLBAR_ALWAYS, 0);
}

void pxRichTextDocumentContainerWindow::Init()
{
    m_doc = NULL;
    m_editCtrl = NULL;
    m_delayedRefresh = false;
    m_project = NULL;
}

void pxRichTextDocumentContainerWindow::DelayRefresh()
{
    m_delayedRefresh = true;
}

// Only needed for Mac, to work around lack of refresh when we scroll on showing
// a document.
void pxRichTextDocumentContainerWindow::OnIdle(wxIdleEvent& event)
{
    if (m_delayedRefresh)
    {
        if (GetRichTextCtrl())
            GetRichTextCtrl()->Refresh();
        m_delayedRefresh = false;
    }
    event.Skip();
}

/// Recreate the toolbars with the current settings
void pxRichTextDocumentContainerWindow::RefreshToolbars()
{
    wxRichTextEditorContainerWindow::RefreshToolbars(wxNO_BORDER|wxTB_FLAT|/*wxTB_NODIVIDER|*/wxTB_NOALIGN);

    // Necessary in case the control has been recreated.
    if (GetDocument() && m_styleComboCtrl)
        m_styleComboCtrl->UpdateStyles();
}

/// Override to get the style sheet to edit
wxRichTextStyleSheet* pxRichTextDocumentContainerWindow::GetStyleSheetToEdit() const
{
    pxRichTextDocument* scrap = GetDocument();
    wxASSERT(scrap != NULL);
    if (scrap)
        return scrap->GetSourceStyleSheet();
    else
        return NULL;
}

/// Override to get the local (merged) style sheet
wxRichTextStyleSheet* pxRichTextDocumentContainerWindow::GetDocumentStyleSheet() const
{
    pxRichTextDocument* scrap = GetDocument();
    wxASSERT(scrap != NULL);
    if (scrap)
        return scrap->GetLocalStyleSheet();
    else
        return NULL;
}

/// Apply style sheet
bool pxRichTextDocumentContainerWindow::ApplyStyleSheet(wxRichTextStyleSheet* styleSheet)
{
    wxRichTextCtrl* richTextCtrl = GetRichTextCtrl();

    if (richTextCtrl && richTextCtrl->GetStyleSheet())
    {
        if (m_editCtrl)
            m_editCtrl->SetIgnoreUpdate(true);

        if (styleSheet)
            ApplyStyleSheetWithRelativeScaling(styleSheet, wxT("Normal"), 1.0);

        if (m_editCtrl)
            m_editCtrl->SetIgnoreUpdate(false);

        return true;
    }
    return false;
}

// Apply style sheet scaling.
bool pxRichTextDocumentContainerWindow::ApplyScalingToStyleSheet(wxRichTextBuffer& buffer, wxRichTextStyleSheet* styleSheet)
{
    int sizeInc = GetFontSizeIncrement();
    
    if (sizeInc != 0)
        ScaleStyleSheet(styleSheet, 1.0, sizeInc);
    
    wxAutomaticStylesHelper helper(& buffer);
    helper.ApplyStyleSheet(styleSheet);

    return true;
}

/// Set the font for the edit controls
void pxRichTextDocumentContainerWindow::SetEditCtrlFont(const wxFont& font, bool reapplyStyle)
{
    if (!m_editCtrl)
        return;

    m_editCtrl->SetIgnoreUpdate(true);
    if (font.IsOk())
        m_editCtrl->GetTextCtrl()->SetFont(font);

    wxRichTextCtrl* richTextCtrl = wxDynamicCast(m_editCtrl->GetTextCtrl(), wxRichTextCtrl);
    if (richTextCtrl)
        ApplyRichTextCtrlColours(richTextCtrl);
    
    if (reapplyStyle)
    {
        ApplyStyleSheet(GetDocumentStyleSheet());
    }
    m_editCtrl->SetIgnoreUpdate(false);
}

/// Respond to changes in the style sheet, for example addition of automatic styles
void pxRichTextDocumentContainerWindow::OnChangeStyleSheet(wxRichTextEvent& event)
{
    if (GetRichTextCtrl())
    {
        if (event.GetId() == GetRichTextCtrl()->GetId())
        {
            // TODO: a more efficient way of synchronising style changes
            // without so much copying and updating. Perhaps have a separate event for
            // adding a style (or multiple styles).

            // The rich text control's sheet is potentially scaled, so it gets
            // unscaled in MergeAutomaticStyles.

            MergeAutomaticStyles(GetRichTextCtrl()->GetStyleSheet());

            UpdateStyleUI(GetDocumentStyleSheet());
        }
        else
            event.Skip();
    }
}

/// Override to be notified when style sheet changed
void pxRichTextDocumentContainerWindow::OnStyleSheetChanged(wxRichTextStyleSheet* sheet)
{
    if (GetRichTextProject())
    {
        // Notify all scraps, including this one
        wxArrayString sheets;
        sheets.Add(sheet->GetName());
        GetRichTextProject()->NotifyStyleSheetChanges(sheets);
    }
}

/// Responds to a style sheet change but doesn't do further notification of other scraps
void pxRichTextDocumentContainerWindow::DoStyleSheetChanged(wxRichTextStyleSheet* sheet)
{
    pxRichTextDocument* doc = wxDynamicCast(GetDocument(), pxRichTextDocument);
    if (GetStyleSheetToEdit())
    {
        if (GetStyleSheetToEdit() == sheet)
        {
            MergeStyleSheet(GetStyleSheetToEdit());

            ApplyStyleSheet(GetDocumentStyleSheet());

            if (GetSecondaryContainer())
            {
                pxRichTextDocumentContainerWindow* other = wxDynamicCast(GetSecondaryContainer(), pxRichTextDocumentContainerWindow);
                if (other)
                    other->ApplyStyleSheet(GetDocumentStyleSheet());
            }

            if (doc)
                doc->SetCurrentStyleSheetName(sheet->GetName());
        }

        if (doc)
            doc->GetProject()->SetAllModified(true, true);
    }
}

// Merge the source sheet with the internal merged sheet.
bool pxRichTextDocumentContainerWindow::MergeStyleSheet(wxRichTextStyleSheet* sourceSheet)
{
    pxRichTextDocument* doc = wxDynamicCast(GetDocument(), pxRichTextDocument);
    if (doc)
        return doc->MergeStyleSheet(sourceSheet);
    else
        return false;
}

// Merge the automatic styles in the control's sheet into the internal merged sheet.
bool pxRichTextDocumentContainerWindow::MergeAutomaticStyles(wxRichTextStyleSheet* richTextCtrlSheet)
{
    if (GetDocumentStyleSheet())
    {
        // We need to unscale the style sheet since it may currently be scaled
        
        wxRichTextStyleSheet* tempSheet = new wxRichTextStyleSheet(*richTextCtrlSheet);
        ScaleStyleSheet(tempSheet, 1.0, - GetFontSizeIncrement());
        
        RichTextUtilities::MergeStyleSheets(tempSheet, GetDocumentStyleSheet(), true /* override existing */, true /* automatic only */, false /* delete auto first */);
        
        delete tempSheet;
    }
    
    return true;
}

// Allow an implementation reserve space on the left (for now)
wxSize pxRichTextDocumentContainerWindow::ReserveLeftAreaSpace()
{
    wxSize sz(0, 0);
    // TODO: trouble is that position of the widget area depends
    // on its size and where the content areas is.

    int y = 0;

    if (GetToolBar() && GetToolBar()->IsShown())
        y += GetToolBar()->GetSize().y;

    m_widgetManager.Layout(wxRect(0, y, 0, 0), false /* don't do move yet */);
    return m_widgetManager.GetRect().GetSize();
}

// Set the left area position optionally
void pxRichTextDocumentContainerWindow::SetLeftAreaRect(const wxRect& rect)
{
    m_widgetManager.Layout(rect);
}

#ifdef wxHAVE_RICHTEXT2
void pxRichTextDocumentContainerWindow::OnPropertiesChanged(wxRichTextEvent& event)
{
    if (GetRichTextCtrl())
        GetRichTextCtrl()->SetModified(true);
    if (GetDocument())
        GetDocument()->SetModified(true);
}
#endif

/// Override to increase or decrease overall font size (+1, -1), or set its properties (0)
void pxRichTextDocumentContainerWindow::OnSetOverallFontProperties(int inc)
{
    wxString strScrapsFont;
    wxFont font;

    if (GetConfig()->Read(_T("Aesthetics/ScrapsFont"), & strScrapsFont))
    {
        font = DataUtilities::StringToFont(strScrapsFont);
    }

    if (!font.IsOk())
        return;
    
    if (inc == 0)
    {
        wxFontData fontData;
        fontData.SetInitialFont(font);

        wxFontDialog dialog(wxGetTopLevelParent(this), fontData);
        dialog.SetTitle(_("Choose an overall font"));
        if (dialog.ShowModal() == wxID_OK)
        {
            fontData = dialog.GetFontData();
            font = dialog.GetFontData().GetChosenFont();
        }
        else
            return;
    }
    else
    {
        font.SetPointSize(font.GetPointSize() + inc);
    }

    strScrapsFont = DataUtilities::FontToString(font);
    GetConfig()->Write(_T("Aesthetics/ScrapsFont"), strScrapsFont);

    UpdateGlobalAppearance();
}

/// Get the client data associated with the window
pxRichTextProject* pxRichTextDocumentContainerWindow::GetRichTextProject() const
{
    if (m_project)
        return m_project;
    pxRichTextDocument* doc = wxDynamicCast(GetDocument(), pxRichTextDocument);
    if (doc)
        return doc->GetRichTextProject();
    return NULL;
}

void pxRichTextDocumentContainerWindow::SetRichTextProject(pxRichTextProject* project)
{
    m_project = project;
}

// Make sure we mark the document as modified if the user changes styling
void pxRichTextDocumentContainerWindow::OnChangeStyle(wxRichTextEvent& event)
{
    pxRichTextDocument* doc = GetDocument();
    if (doc)
        doc->SetModified(true);
}

IMPLEMENT_CLASS(pxRichTextEditorCtrl, wxRichTextCtrlEx)

BEGIN_EVENT_TABLE(pxRichTextEditorCtrl, wxRichTextCtrlEx)
    EVT_LEFT_DOWN(                                      pxRichTextEditorCtrl::OnLeftClick)
    EVT_TEXT(-1,                                        pxRichTextEditorCtrl::OnTextUpdated)
END_EVENT_TABLE()

long pxRichTextEditorCtrl::sm_lastEditTime = 0;

pxRichTextEditorCtrl::pxRichTextEditorCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxRichTextCtrlEx(parent, id, value, pos, size, style|wxVSCROLL)
{
    SetStyleSheet(new wxRichTextStyleSheet);
    SetDefaultParagraphStyle(wxT("Normal"));
    m_contextObject = NULL;
    m_ignoreUpdate = false;
}

pxRichTextEditorCtrl::~pxRichTextEditorCtrl()
{
    wxRichTextStyleSheet* sheet = GetStyleSheet();
    delete sheet;
    SetStyleSheet(NULL);
}

void pxRichTextEditorCtrl::OnLeftClick(wxMouseEvent& event)
{
    SetFocus();
    event.Skip();
}

void pxRichTextEditorCtrl::OnTextUpdated(wxCommandEvent& event)
{
    if (event.GetId() != GetId())
    {
        event.Skip();
        return;
    }

    pxRichTextDocumentContainerWindow* parent = GetContainerWindow();
    if (!GetIgnoreUpdate() && parent && parent->GetDocument())
    {
        sm_lastEditTime = wxGetLocalTime();
        parent->GetDocument()->SetModified(true);
        parent->GetDocument()->SetWordCount(-1);
        parent->GetDocument()->SetCharacterCount(-1);

        parent->OnTextChanged();
    }
    event.Skip();
}

// Get the parent container window
pxRichTextDocumentContainerWindow* pxRichTextEditorCtrl::GetContainerWindow() const
{
    wxWindow* win = GetParent();
    while (win)
    {
        pxRichTextDocumentContainerWindow* c = wxDynamicCast(win, pxRichTextDocumentContainerWindow);
        if (c)
            return c;
        win = win->GetParent();
    }
    return NULL;
}

// Get the project for the given text control
pxRichTextProject* pxGetRichTextProject(wxRichTextCtrl* ctrl)
{
    if (ctrl)
    {
        wxWindow* p = ctrl->GetParent();
        while (p)
        {
            pxContainerWindow* container = wxDynamicCast(p, pxContainerWindow);
            if (container && container->GetView() && container->GetView()->GetDocument())
            {
                return wxDynamicCast(container->GetView()->GetDocument()->GetProject(), pxRichTextProject);
            }
            p = p->GetParent();
        }
    }

    if (!ctrl && !pxProjectManager::Get())
        return NULL;

    return wxDynamicCast(pxGetProjectManager().GetActiveProject(), pxRichTextProject);
}
