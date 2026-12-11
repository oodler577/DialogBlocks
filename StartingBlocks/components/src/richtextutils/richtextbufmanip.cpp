/////////////////////////////////////////////////////////////////////////////
// Name:        richtextbufmanip.cpp
// Purpose:     Rich text buffer manipulation utilities.
// Author:      Julian Smart
// Modified by:
// Created:     2010-06-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/richtext/richtextbuffer.h"
#include "richtextutils/richtextbufmanip.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextspecial.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextfootnotes.h"

#if wxHAVE_RICHTEXT2
#include "richtextutils/richtextmultipurposefield.h"
#include "richtextutils/richtexthtml_properties.h"
#endif

// In richtextscrap.cpp because I can't get it to compile in this file!
//WX_DEFINE_OBJARRAY(wxRichTextSubObjectArray)

IMPLEMENT_CLASS(wxRichTextBufferManipulation, wxObject)

// Delete automatically generated bookmarks
int wxRichTextBufferManipulation::DeleteAutoBookmarks(wxRichTextBuffer& buffer, const wxString& bookmarkId)
{
    int count = 0;

    wxString autoBookmarkPrefix = wxT("auto_bookmark_");
    if (!bookmarkId.IsEmpty())
    {
        // Search for specific kind of auto bookmark only
        autoBookmarkPrefix = wxT("auto_bookmark_");
        autoBookmarkPrefix += bookmarkId;
        autoBookmarkPrefix += wxT("_");
    }

    {
        wxRichTextIterator it(& buffer);

        it.FirstObject();
        while (it.HasObject())
        {
            wxRichTextObject* child = it.GetCurrentObject();

            wxString actualUrl = wxRichTextSpecialObject::GetActualURL(child);
            if (!actualUrl.IsEmpty())
            {
                wxString url = child->GetAttributes().GetURL();

                wxRichTextURLParser urlParser(actualUrl);
                if (urlParser.HasBookmark())
                {
                    wxString bookmark = urlParser.GetBookmark();

                    if ((bookmark.Find(autoBookmarkPrefix) == 0) ||
                        (bookmark.Find(wxT("autobookmark")) == 0) || // old style
                        // Bug in Jutoh 1.62 may cause these to be inserted, so delete
                        (bookmark.Find(wxT("uto_bookmark_")) == 0)
                        )
                    {
                        urlParser.SetBookmark(wxEmptyString);
                        wxString urlSpec = urlParser.CreateContainerURL();

                        if (wxRichTextSpecialObject::IsSpecialObject(url))
                        {
                            child->GetAttributes().SetURL(wxRichTextSpecialObject::SetActualURL(url, urlSpec));
                        }
                        else
                        {
                            bool processed = false;
                            if (wxRichTextSpecialObject::IsSpecialObject(child))
                            {
                                wxRichTextSpecialObject specialObj(child);
                                if (specialObj.GetName() == wxT("bookmark"))
                                {
                                    it.DeleteCurrentObject();
                                    processed = true;
                                }
                            }

                            if (!processed)
                            {
                                if (urlSpec.IsEmpty())
                                {
                                    child->GetAttributes().SetURL(wxEmptyString);
                                    child->GetAttributes().SetFlags(child->GetAttributes().GetFlags() & ~wxTEXT_ATTR_URL);
                                }
                                else
                                    child->GetAttributes().SetURL(urlSpec);
                            }
                        }
                        count ++;
                    }
                }
            }

            it.NextObject();
        }
    }

#ifdef wxHAVE_RICHTEXT2
    {
        wxRichTextIterator it(& buffer);

        it.FirstParagraph();
        while (it.HasParagraph())
        {
            wxRichTextParagraph* para = it.GetCurrentParagraph();

            if (para && para->GetProperties().HasProperty(wxT("Id")) && (para->GetProperties().GetPropertyString(wxT("Id")).Find(autoBookmarkPrefix) == 0))
            {
                para->GetProperties().Remove(wxT("Id"));
            }

            it.NextParagraph();
        }
    }
#endif
    
    return count;
}

// Find the context for an object in a paragraph
wxString wxRichTextBufferManipulation::GetContextForParagraphObject(wxRichTextParagraph* para, wxRichTextObject* obj)
{
    wxString context(RichTextUtilities::GetTextForParagraphAfter(para, obj, true /* inclusive */));
    if (context.IsEmpty())
        context = RichTextUtilities::GetTextForParagraphBefore(para, obj, true /* inclusive */);

#if 0
    wxString context(RichTextUtilities::RichTextParagraphToPlainTextPreservingPositions(*para, 32));
    if (obj->GetRange().GetStart() >= 0 && para->GetRange().GetStart() >= 0)
    {
        // If we have a reasonable span of text, use the text from the start of the bookmark
        // instead of the whole paragraph.
        wxString context2 = context.Mid(obj->GetRange().GetStart() - para->GetRange().GetStart());
        context2.Trim(true);
        context2.Trim(false);
        if (context2.Length() > 2)
            context = context2;
    }
#endif
    context.Trim(true);
    context.Trim(false);
    return context;
}

// Find all the bookmarks in a buffer
bool wxRichTextBufferManipulation::FindBookmarks(wxRichTextBuffer& buffer, wxArrayString& bookmarks, wxArrayString& context, bool getContext, wxRichTextObjectList* objectList,
    int* duplicateCount, bool includeDuplicates)
{
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE|wxRichTextIterator::INCLUDEPARAGRAPHS);
    it.FirstObject();

    while (it.HasObject())
    {
        wxRichTextObject* child = it.GetCurrentObject();
        
        wxString url = wxRichTextSpecialObject::GetActualURL(child);
        if (!url.IsEmpty())
        {
            wxRichTextURLParser urlParser(url);
            if (urlParser.HasBookmark())
            {
                wxString bookmark = urlParser.GetBookmark();
                int idx = bookmarks.Index(bookmark);
                if (idx != -1 && duplicateCount)
                {
                    (*duplicateCount) ++;
                }

                if ((idx == -1) || includeDuplicates)
                {
                    bookmarks.Add(bookmark);
                    if (getContext)
                    {
                        wxRichTextParagraph* para = wxDynamicCast(child->GetParent(), wxRichTextParagraph);
                        if (para)
                        {
                            wxString thisContext(GetContextForParagraphObject(para, child));
                            context.Add(thisContext);
                        }
                        else
                            context.Add(wxEmptyString);
                    }
                    if (objectList)
                        objectList->Append(child);
                }
            }
        }

#ifdef wxHAVE_RICHTEXT2
        wxString id = child->GetProperties().GetPropertyString(wxT("Id"));
        if (!id.IsEmpty())
        {
            int idx = bookmarks.Index(id);
            if (idx != -1 && duplicateCount)
            {
                (*duplicateCount) ++;
            }

            if ((idx == -1) || includeDuplicates)
            {
                bookmarks.Add(id);
                if (getContext)
                {
                    wxString thisContext;
                    wxRichTextParagraph* para = wxDynamicCast(child, wxRichTextParagraph);
                    if (para)
                    {
                        thisContext = RichTextUtilities::RichTextParagraphToPlainTextPreservingPositions(* para, 32);
                    }
                    else
                    {
                        wxRichTextParagraph* para = wxDynamicCast(child->GetParent(), wxRichTextParagraph);
                        if (para)
                            thisContext = GetContextForParagraphObject(para, child);
                    }

                    context.Add(thisContext);
                }
                if (objectList)
                    objectList->Append(child);
            }
        }
#endif

        if (wxRichTextSpecialObject::IsBufferObject(child))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(child);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);
            wxRichTextObjectList bufferObjectList;

            // Can't add object because object will go away when objBuffer is destroyed
            FindBookmarks(objBuffer, bookmarks, context, getContext, & bufferObjectList, duplicateCount, includeDuplicates);

            // Fill out with nulls
            if (objectList)
            {
                size_t i;
                for (i = 0; i < bufferObjectList.GetCount(); i++)
                    objectList->Append(NULL);
            }
        }

        it.NextObject();
    }
    
    return true;
}

#ifdef wxHAVE_RICHTEXT2
bool wxRichTextBufferManipulation::FindBookmarksWithAddresses(wxRichTextBuffer& buffer, wxArrayString& bookmarks, wxArrayString& context, bool getContext,
        wxRichTextObjectAddressArray& addresses, wxRichTextRangeArray& ranges, 
        wxRichTextObjectAddressArray& footnoteAddresses, wxRichTextRangeArray& footnoteRanges, 
        int* duplicateCount, bool includeDuplicates, wxRichTextObject* footnoteObj)
{
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE|wxRichTextIterator::INCLUDEPARAGRAPHS);
    it.FirstObject();

    while (it.HasObject())
    {
        wxRichTextObject* child = it.GetCurrentObject();
        
        wxString url = wxRichTextSpecialObject::GetActualURL(child);
        if (!url.IsEmpty())
        {
            wxRichTextURLParser urlParser(url);
            if (urlParser.HasBookmark())
            {
                wxString bookmark = urlParser.GetBookmark();
                int idx = bookmarks.Index(bookmark);
                if (idx != -1 && duplicateCount)
                {
                    (*duplicateCount) ++;
                }

                if ((idx == -1) || includeDuplicates)
                {
                    bookmarks.Add(bookmark);
                    if (getContext)
                    {
                        wxRichTextParagraph* para = wxDynamicCast(child->GetParent(), wxRichTextParagraph);
                        if (para)
                        {
                            wxString thisContext(GetContextForParagraphObject(para, child));
                            context.Add(thisContext);
                        }
                        else
                            context.Add(wxEmptyString);
                    }

                    wxRichTextObjectAddress address;
                    address.Create(child->GetBuffer(), child);
                    
                    addresses.Add(address);
                    ranges.Add(child->GetRange());

                    if (footnoteObj)
                    {
                        wxRichTextObjectAddress address2;
                        address2.Create(footnoteObj->GetBuffer(), footnoteObj);

                        footnoteAddresses.Add(address2);
                        footnoteRanges.Add(footnoteObj->GetRange());
                    }
                    else
                    {
                        footnoteAddresses.Add(wxRichTextObjectAddress());
                        footnoteRanges.Add(wxRICHTEXT_NONE);
                    }
                }
            }
        }

#ifdef wxHAVE_RICHTEXT2
        wxString id = child->GetProperties().GetPropertyString(wxT("Id"));
        if (!id.IsEmpty())
        {
            int idx = bookmarks.Index(id);
            if (idx != -1 && duplicateCount)
            {
                (*duplicateCount) ++;
            }

            if ((idx == -1) || includeDuplicates)
            {
                bookmarks.Add(id);
                if (getContext)
                {
                    wxString thisContext;
                    wxRichTextParagraph* para = wxDynamicCast(child, wxRichTextParagraph);
                    if (para)
                    {
                        thisContext = RichTextUtilities::RichTextParagraphToPlainTextPreservingPositions(* para, 32);
                    }
                    else
                    {
                        wxRichTextParagraph* para = wxDynamicCast(child->GetParent(), wxRichTextParagraph);
                        if (para)
                            thisContext = GetContextForParagraphObject(para, child);
                    }

                    context.Add(thisContext);
                }

                wxRichTextObjectAddress address;
                address.Create(child->GetBuffer(), child);

                addresses.Add(address);
                ranges.Add(child->GetRange());

                if (footnoteObj)
                {
                    wxRichTextObjectAddress address2;
                    address2.Create(footnoteObj->GetBuffer(), footnoteObj);

                    footnoteAddresses.Add(address2);
                    footnoteRanges.Add(footnoteObj->GetRange());
                }
                else
                {
                    footnoteAddresses.Add(wxRichTextObjectAddress());
                    footnoteRanges.Add(wxRICHTEXT_NONE);
                }
            }
        }
#endif

        if (wxRichTextSpecialObject::IsBufferObject(child))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(child);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            FindBookmarksWithAddresses(objBuffer, bookmarks, context, getContext,
                addresses, ranges, footnoteAddresses, footnoteRanges,
                duplicateCount, includeDuplicates, footnoteObj ? footnoteObj : child);
        }

        it.NextObject();
    }
    
    return true;
}
#endif


// Find all the links in a buffer
bool wxRichTextBufferManipulation::FindLinks(wxRichTextBuffer& buffer, wxArrayString& links, wxArrayString& context, bool getContext, wxRichTextObjectList* objectList)
{
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE|wxRichTextIterator::INCLUDEPARAGRAPHS);
    it.FirstObject();

    while (it.HasObject())
    {
        wxRichTextObject* child = it.GetCurrentObject();
        
        wxString url = wxRichTextSpecialObject::GetActualURL(child);
        if (!url.IsEmpty())
        {
            wxRichTextURLParser urlParser(url);
            if (urlParser.HasURL())
            {
                wxString url = urlParser.GetURL();
                links.Add(url);
                if (getContext)
                {
                    wxRichTextParagraph* para = wxDynamicCast(child->GetParent(), wxRichTextParagraph);
                    if (para)
                    {
                        wxString thisContext;
                        wxRichTextPlainText* textObj = wxDynamicCast(child, wxRichTextPlainText);
                        if (textObj && textObj->GetText().Length() > 0)
                            thisContext = textObj->GetText();
                        else
                            thisContext = GetContextForParagraphObject(para, child);
                        context.Add(thisContext);
                    }
                    else
                        context.Add(wxEmptyString);
                }
                if (objectList)
                    objectList->Append(child);
            }
        }

        if (wxRichTextSpecialObject::IsBufferObject(child))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(child);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);
            wxRichTextObjectList bufferObjectList;

            // Can't add object because object will go away when objBuffer is destroyed
            FindLinks(objBuffer, links, context, getContext, & bufferObjectList);

            // Fill out with nulls
            if (objectList)
            {
                size_t i;
                for (i = 0; i < bufferObjectList.GetCount(); i++)
                    //objectList->Append(NULL);
                    objectList->Append(child);
            }
        }

        it.NextObject();
    }
    
    return true;
}

#ifdef wxHAVE_RICHTEXT2
// Find all the links in a buffer, with addresses
bool wxRichTextBufferManipulation::FindLinksWithAddresses(wxRichTextBuffer& buffer, wxArrayString& links, wxArrayString& context, bool getContext,
        wxRichTextObjectAddressArray& addresses, wxRichTextRangeArray& ranges, 
        wxRichTextObjectAddressArray& footnoteAddresses, wxRichTextRangeArray& footnoteRanges, 
        wxRichTextObject* footnoteObj)
{
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE|wxRichTextIterator::INCLUDEPARAGRAPHS);
    it.FirstObject();

    while (it.HasObject())
    {
        wxRichTextObject* child = it.GetCurrentObject();
        
        wxString url = wxRichTextSpecialObject::GetActualURL(child);
        if (!url.IsEmpty())
        {
            wxRichTextURLParser urlParser(url);
            if (urlParser.HasURL())
            {
                wxString url = urlParser.GetURL();
                links.Add(url);
                if (getContext)
                {
                    wxRichTextParagraph* para = wxDynamicCast(child->GetParent(), wxRichTextParagraph);
                    if (para)
                    {
                        wxString thisContext;
                        wxRichTextPlainText* textObj = wxDynamicCast(child, wxRichTextPlainText);
                        if (textObj && textObj->GetText().Length() > 0)
                            thisContext = textObj->GetText();
                        else
                            thisContext = GetContextForParagraphObject(para, child);
                        context.Add(thisContext);
                    }
                    else
                        context.Add(wxEmptyString);
                }

                wxRichTextObjectAddress address;
                address.Create(child->GetBuffer(), child);

                addresses.Add(address);
                ranges.Add(child->GetRange());

                if (footnoteObj)
                {
                    wxRichTextObjectAddress address2;
                    address2.Create(footnoteObj->GetBuffer(), footnoteObj);

                    footnoteAddresses.Add(address2);
                    footnoteRanges.Add(footnoteObj->GetRange());
                }
                else
                {
                    footnoteAddresses.Add(wxRichTextObjectAddress());
                    footnoteRanges.Add(wxRICHTEXT_NONE);
                }
            }
        }

        if (wxRichTextSpecialObject::IsBufferObject(child))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(child);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            FindLinksWithAddresses(objBuffer, links, context, getContext, addresses, ranges, footnoteAddresses, footnoteRanges, footnoteObj ? footnoteObj : child);
        }

        it.NextObject();
    }
    
    return true;
}
#endif

#if wxHAVE_RICHTEXT2
// Find all the fields in a buffer
bool wxRichTextBufferManipulation::FindFields(wxRichTextBuffer& buffer, wxArrayString& fields, wxArrayString& context, bool getContext, wxRichTextObjectList* objectList)
{
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
    it.FirstObject();

    while (it.HasObject())
    {
        wxRichTextObject* child = it.GetCurrentObject();
        if (wxRichTextSpecialObject::IsSpecialObject(child))
        {
            wxRichTextMultiPurposeFieldTemplate* fieldTemplate = wxDynamicCast(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(child->GetProperties().GetPropertyString(wxT("object-name"))),
                wxRichTextMultiPurposeFieldTemplate);
            if (fieldTemplate)
            {
                wxString fieldType = child->GetProperties().GetPropertyString(wxT("object-name"));
                wxString descr;
                fieldTemplate->GetFieldTypeInfo(fieldType, fieldType, descr);
                fields.Add(fieldType);
                if (getContext)
                {
                    wxRichTextParagraph* para = wxDynamicCast(child->GetParent(), wxRichTextParagraph);
                    if (para)
                    {
                        wxString thisContext = GetContextForParagraphObject(para, child);
                        context.Add(thisContext);
                    }
                    else
                        context.Add(wxEmptyString);
                }
                if (objectList)
                    objectList->Append(child);
            }
        }        

        if (wxRichTextSpecialObject::IsBufferObject(child))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(child);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);
            wxRichTextObjectList bufferObjectList;

            // Can't add object because object will go away when objBuffer is destroyed
            FindFields(objBuffer, fields, context, getContext, & bufferObjectList);

            // Fill out with nulls
            if (objectList)
            {
                size_t i;
                for (i = 0; i < bufferObjectList.GetCount(); i++)
                    //objectList->Append(NULL);
                    objectList->Append(child);
            }
        }

        it.NextObject();
    }
    
    return true;
}

// Find all the fields in a buffer, with addresses
bool wxRichTextBufferManipulation::FindFieldsWithAddresses(wxRichTextBuffer& buffer, wxArrayString& fields, wxArrayString& context, bool getContext,
        wxRichTextObjectAddressArray& addresses, wxRichTextRangeArray& ranges, 
        wxRichTextObjectAddressArray& footnoteAddresses, wxRichTextRangeArray& footnoteRanges, 
        wxRichTextObject* footnoteObj)
{
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
    it.FirstObject();

    while (it.HasObject())
    {
        wxRichTextObject* child = it.GetCurrentObject();
        if (wxRichTextSpecialObject::IsSpecialObject(child))
        {
            wxRichTextMultiPurposeFieldTemplate* fieldTemplate = wxDynamicCast(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(child->GetProperties().GetPropertyString(wxT("object-name"))),
                wxRichTextMultiPurposeFieldTemplate);
            if (fieldTemplate)
            {
                wxString fieldType = child->GetProperties().GetPropertyString(wxT("object-name"));
                wxString descr;
                fieldTemplate->GetFieldTypeInfo(fieldType, fieldType, descr);
                fields.Add(fieldType);
                if (getContext)
                {
                    wxRichTextParagraph* para = wxDynamicCast(child->GetParent(), wxRichTextParagraph);
                    if (para)
                    {
                        wxString thisContext = GetContextForParagraphObject(para, child);
                        context.Add(thisContext);
                    }
                    else
                        context.Add(wxEmptyString);
                }

                wxRichTextObjectAddress address;
                address.Create(child->GetBuffer(), child);

                addresses.Add(address);
                ranges.Add(child->GetRange());

                if (footnoteObj)
                {
                    wxRichTextObjectAddress address2;
                    address2.Create(footnoteObj->GetBuffer(), footnoteObj);

                    footnoteAddresses.Add(address2);
                    footnoteRanges.Add(footnoteObj->GetRange());
                }
                else
                {
                    footnoteAddresses.Add(wxRichTextObjectAddress());
                    footnoteRanges.Add(wxRICHTEXT_NONE);
                }
            }
        }        

        if (wxRichTextSpecialObject::IsBufferObject(child))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(child);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            FindFieldsWithAddresses(objBuffer, fields, context, getContext, addresses, ranges, footnoteAddresses, footnoteRanges, footnoteObj ? footnoteObj : child);
        }

        it.NextObject();
    }
    
    return true;
}

// Find all the elements in a buffer
bool wxRichTextBufferManipulation::FindElements(wxRichTextBuffer& buffer, wxArrayString& elements, wxArrayString& descriptions, wxRichTextObjectList* objectList)
{
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
    it.FirstObject();

    while (it.HasObject())
    {
        wxRichTextObject* child = it.GetCurrentObject();
        if (wxRichTextSpecialObject::IsSpecialObject(child) && child->GetProperties().GetPropertyString(wxT("object-name")) == wxT("element") &&
            child->GetProperties().GetPropertyString(wxT("EndTag")) != wxT("yes"))
        {
            wxRichTextHTMLElementTemplate* elementTemplate = wxDynamicCast(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(child->GetProperties().GetPropertyString(wxT("object-name"))),
                wxRichTextHTMLElementTemplate);
            if (elementTemplate)
            {
                wxString elementTag = child->GetProperties().GetPropertyString(wxT("ActualTag"));
                wxString descr;

                wxRichTextHTMLPropertyDescriptionRegistry* reg = wxRichTextHTMLPropertyDescriptionRegistry::Get();
                if (reg)
                {
                    size_t i;
                    for (i = 0; i < child->GetProperties().GetCount(); i++)
                    {
                        const wxVariant& var(child->GetProperties()[i]);
                        wxString value = var.MakeString();
                        if (!value.IsEmpty())
                        {
                            if (var.GetType() == wxT("bool"))
                            {
                                if (var.GetBool())
                                    value = wxT("true");
                                else
                                    value = wxEmptyString; // Assume false is the default
                            }

                            if (!value.IsEmpty())
                            {
                                wxString name = var.GetName();
                                int idx = reg->Find(name);

                                if (idx != wxNOT_FOUND)
                                {
                                    if (!descr.IsEmpty())
                                        descr << wxT("; ");
                                    descr << name << wxT(": ") << value;
                                }
                            }
                        }
                    }
                }

                elements.Add(elementTag);
                descriptions.Add(descr);
                if (objectList)
                    objectList->Append(child);
            }
        }        

        if (wxRichTextSpecialObject::IsBufferObject(child))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(child);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);
            wxRichTextObjectList bufferObjectList;

            // Can't add object because object will go away when objBuffer is destroyed
            FindElements(objBuffer, elements, descriptions, & bufferObjectList);

            // Fill out object list
            if (objectList)
            {
                size_t i;
                for (i = 0; i < bufferObjectList.GetCount(); i++)
                    objectList->Append(child);
            }
        }

        it.NextObject();
    }

    return true;
}

// Find all the elements in a buffer, with addresses
bool wxRichTextBufferManipulation::FindElementsWithAddresses(wxRichTextBuffer& buffer, wxArrayString& elements, wxArrayString& descriptions,
        wxRichTextObjectAddressArray& addresses, wxRichTextRangeArray& ranges, 
        wxRichTextObjectAddressArray& footnoteAddresses, wxRichTextRangeArray& footnoteRanges, 
        wxRichTextObject* footnoteObj)
{
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
    it.FirstObject();

    while (it.HasObject())
    {
        wxRichTextObject* child = it.GetCurrentObject();
        if (wxRichTextSpecialObject::IsSpecialObject(child) && child->GetProperties().GetPropertyString(wxT("object-name")) == wxT("element") &&
            child->GetProperties().GetPropertyString(wxT("EndTag")) != wxT("yes"))
        {
            wxRichTextHTMLElementTemplate* elementTemplate = wxDynamicCast(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(child->GetProperties().GetPropertyString(wxT("object-name"))),
                wxRichTextHTMLElementTemplate);
            if (elementTemplate)
            {
                wxString elementTag = child->GetProperties().GetPropertyString(wxT("ActualTag"));
                wxString descr;

                wxRichTextHTMLPropertyDescriptionRegistry* reg = wxRichTextHTMLPropertyDescriptionRegistry::Get();
                if (reg)
                {
                    size_t i;
                    for (i = 0; i < child->GetProperties().GetCount(); i++)
                    {
                        const wxVariant& var(child->GetProperties()[i]);
                        wxString value = var.MakeString();
                        if (!value.IsEmpty())
                        {
                            if (var.GetType() == wxT("bool"))
                            {
                                if (var.GetBool())
                                    value = wxT("true");
                                else
                                    value = wxEmptyString; // Assume false is the default
                            }

                            if (!value.IsEmpty())
                            {
                                wxString name = var.GetName();
                                int idx = reg->Find(name);

                                if (idx != wxNOT_FOUND)
                                {
                                    if (!descr.IsEmpty())
                                        descr << wxT("; ");
                                    descr << name << wxT(": ") << value;
                                }
                            }
                        }
                    }
                }

                elements.Add(elementTag);
                descriptions.Add(descr);

                wxRichTextObjectAddress address;
                address.Create(child->GetBuffer(), child);

                addresses.Add(address);
                ranges.Add(child->GetRange());

                if (footnoteObj)
                {
                    wxRichTextObjectAddress address2;
                    address2.Create(footnoteObj->GetBuffer(), footnoteObj);

                    footnoteAddresses.Add(address2);
                    footnoteRanges.Add(footnoteObj->GetRange());
                }
                else
                {
                    footnoteAddresses.Add(wxRichTextObjectAddress());
                    footnoteRanges.Add(wxRICHTEXT_NONE);
                }
            }
        }        

        if (wxRichTextSpecialObject::IsBufferObject(child))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(child);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            FindElementsWithAddresses(objBuffer, elements, descriptions, addresses, ranges, footnoteAddresses, footnoteRanges, footnoteObj ? footnoteObj : child);
        }

        it.NextObject();
    }

    return true;
}

#endif

// Add a heading to the buffer
bool wxRichTextBufferManipulation::AddHeading(const wxString& title, const wxString& headingStyle, const wxString& bookmark, wxRichTextBuffer& buffer)
{
    wxRichTextAttr attr;
    attr.SetParagraphStyleName(headingStyle);
    if (buffer.GetStyleSheet())
    {
        wxRichTextParagraphStyleDefinition* def = buffer.GetStyleSheet()->FindParagraphStyle(headingStyle);
        if (def)
            attr = def->GetStyleMergedWithBase(buffer.GetStyleSheet());
    }

    wxRichTextParagraph* newPara = new wxRichTextParagraph;
    newPara->GetAttributes() = attr;

    buffer.AppendChild(newPara);

    wxRichTextPlainText* plainText = new wxRichTextPlainText(title, newPara);
    newPara->AppendChild(plainText);

    if (!bookmark.IsEmpty())
        plainText->GetAttributes().SetURL(bookmark);

    return true;
}

// Add a paragraph with some text and the given style
wxRichTextParagraph* wxRichTextBufferManipulation::AddParagraph(wxRichTextBuffer& buffer, const wxString& text, const wxString& style)
{
    wxRichTextAttr attr;
    attr.SetParagraphStyleName(style);
    if (buffer.GetStyleSheet())
    {
        wxRichTextParagraphStyleDefinition* def = buffer.GetStyleSheet()->FindParagraphStyle(style);
        if (!def)
        {
            // Attempt to give it a known style if it's gone missing
            attr.SetParagraphStyleName(wxT("Normal"));
            def = buffer.GetStyleSheet()->FindParagraphStyle(attr.GetParagraphStyleName());
        }

        if (def)       
            attr = def->GetStyleMergedWithBase(buffer.GetStyleSheet());
    }
    
    wxRichTextParagraph* newPara = new wxRichTextParagraph;
    newPara->GetAttributes() = attr;
    buffer.AppendChild(newPara);

    // No: an empty paragraph is also valid
    //if (!text.IsEmpty())
    {
        wxRichTextPlainText* textObj = new wxRichTextPlainText(text, newPara);
        newPara->AppendChild(textObj);
    }

    return newPara;
}

// Convert plain text to XHTML-friendly text
wxString wxRichTextBufferManipulation::TextToXHTML(const wxString& text)
{
    wxString text2(text);
    text2.Replace(wxT("&"), wxT("&amp;"), true);
    text2.Replace(wxT(">"), wxT("&gt;"), true);
    text2.Replace(wxT("<"), wxT("&lt;"), true);
    text2.Replace(wxT("\""), wxT("&quot;"), true);

    return text2;
}

// Extract curly-bracketed text in this paragraph from this point, to a paragraph object.
// Probably not needed any more since we're using embedded content in special
// object properties for e.g. footnotes.
bool wxRichTextBufferManipulation::ExtractBracketedArgument(const wxRichTextParagraph& sourcePara, wxRichTextParagraph& destPara,
        wxRichTextObjectList::compatibility_iterator objectNodeFrom, const wxString& openBracket, const wxString& closeBracket)
{
    bool started = false;
    wxRichTextObjectList::compatibility_iterator node = objectNodeFrom;
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
        if (!started && textObj)
        {
            wxString text = textObj->GetText();
            int pos = text.Find(openBracket);
            if (pos != wxNOT_FOUND)
            {
                started = true;
                wxString afterText;
                if (pos < (int)(text.Length()-1))
                {
                    afterText = text.Mid(pos+1);
                    destPara.AppendChild(new wxRichTextPlainText(afterText));
                }
            }
        }
        else if (started && textObj)
        {
            wxString text = textObj->GetText();
            int pos = text.Find(closeBracket);
            if (pos != wxNOT_FOUND)
            {
                wxString beforeText;
                if (pos > 0)
                {
                    beforeText = text.Mid(0, pos);
                    destPara.AppendChild(new wxRichTextPlainText(beforeText));
                }

                return true;
            }
        }
        else if (started)
        {
            destPara.AppendChild(obj->Clone());
        }

        node = node->GetNext();
    }

    return true;
}

// Combine the attributes from the given style (if any) with the
// given attributes, and return the appropriate style.
bool wxRichTextBufferManipulation::GetSuitableCharacterStyle(wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet, wxRichTextAttr& attr, const wxString& styleName, bool createdNewStyle)
{
    createdNewStyle = false;

    if (!sheet)
        return false;

    // Must not apply URL at this point.
    wxASSERT((attr.GetFlags() & wxTEXT_ATTR_URL) == 0);

    bool styleIsEmpty = (attr.GetFlags() == 0);

    wxRichTextCharacterStyleDefinition* def = NULL;
    if (!styleName.IsEmpty())
        def = sheet->FindCharacterStyle(styleName);
    if (def)
    {
        wxRichTextAttr attr1(def->GetStyleMergedWithBase(sheet));
        // Let's not overwrite font size, at least, if we already have it at this point.
        if (attr.HasFontSize())
            attr1.SetFlags(attr1.GetFlags() & ~wxTEXT_ATTR_FONT_SIZE);
        attr.Apply(attr1);
    }

    // If we only have the named character style attributes, we don't have to
    // find an auto style, so return now. Also return if we still don't have any
    // attributes (named character style wasn't found).
    if (styleIsEmpty || (attr.GetFlags() == 0))
        return true;

    wxString baseStyleName; // none
    bool createdNewStyle2 = false;

    wxAutomaticStylesHelper helper(& buffer);

    wxRichTextCharacterStyleDefinition* newAutoStyle =
        helper.FindOrCreateAutoCharacterStyle(sheet, attr, baseStyleName, createdNewStyle2);

    createdNewStyle = createdNewStyle2;

    // Apply named character
    if (newAutoStyle)
        attr = newAutoStyle->GetStyleMergedWithBase(sheet);

    return true;
}

void wxRichTextBufferManipulation::EatSpace(const wxString& text, int& i)
{
    int len = text.Length();
    while (i < len && !wxIsalnum(text[i]) && text[i] != wxT(' '))
        i ++;
}

void wxRichTextBufferManipulation::EatText(const wxString& text, int& i)
{
    int start = i;
    int len = text.Length();
    while (i < len && (wxIsalnum(text[i]) || text[i] == wxT('-')))
        i ++;
    if (i > start)
        i --;
}

void wxRichTextBufferManipulation::EatTextAndPeriods(const wxString& text, int& i)
{
    int start = i;
    int len = text.Length();
    while (i < len && (wxIsalnum(text[i]) || text[i] == wxT('-') || text[i] == wxT('.')))
        i ++;
    if (i > start)
        i --;
}

void wxRichTextBufferManipulation::DoSoftHyphenation(wxString& text, wxRichTextStringHashMap* softHyphenationTable)
{
    wxString str = text;

    int i = 0;

    while (i < (int) str.Length())
    {
        EatSpace(str, i);
        if (i >= (int) str.Length())
            break;

        int start = i;
        EatText(str, i);
        if (start == i)
            i ++;
        else
        {
            wxString word = str.Mid(start, (i - start) + 1);
            wxString wordLower = word.Lower();
            bool firstIsUpper = (wxIsupper(word[0]) != 0);
            bool allIsUpper = (firstIsUpper && word.Length() > 1 && wxIsupper(word[1]));
            wxRichTextStringHashMap::iterator entry = softHyphenationTable->find(wordLower);
            if (entry == softHyphenationTable->end() || entry->second.IsEmpty())
            {
                // Do nothing
                i ++;
            }
            else
            {
                // Soft hyphen is unicode 0173 or &shy;
                wxString softHyphen;
                softHyphen += (wxChar) 0173;
                wxString value = entry->second;
                value.Replace(wxT("--"), wxT("|"));
                value.Replace(wxT("-"), softHyphen);

                if (allIsUpper)
                    value = value.Upper();
                else if (firstIsUpper)
                    value = value.Mid(0, 1).Upper() + value.Mid(1);

                value.Replace(wxT("|"), wxT("-"));

                wxString firstPart, lastPart;
                if (start > 0)
                    firstPart = str.Mid(0, start);
                if (i < (int) (str.Length()-1))
                    lastPart = str.Mid(i+1);
                str = firstPart + value + lastPart;

                i += 1;
                i += (value.Length() - word.Length());
            }
        }
    }

    text = str;
}

// Apply abbreviation table, inserting a non-breaking space after the abbreviation.
// We assume that the abbreviation and the space after is wholly contained in the string.
void wxRichTextBufferManipulation::DoAbbreviations(wxString& text, wxRichTextStringHashMap* abbreviationTable)
{
    wxString str = text;

    wxString nbSp;
    nbSp += (wxChar) 160;

    int i = 0;

    while (i < (int) str.Length())
    {
        EatSpace(str, i);
        if (i >= (int) str.Length())
            break;

        int start = i;
        EatTextAndPeriods(str, i);
        if (start == i)
            i ++;
        else
        {
            wxString word = str.Mid(start, (i - start) + 1);

            wxRichTextStringHashMap::iterator entry = abbreviationTable->find(word);
            if (entry == abbreviationTable->end())
            {
                // Do nothing
                i ++;
            }
            else
            {
                wxString beforeWord = str.Mid(0, start);
                wxString rest = str.Mid(i+1);

                if (rest.IsEmpty())
                {
                    str += nbSp;
                }
                else if (rest[0] == wxT(' '))
                {
                    // Remove the normal space after the abbreviation and insert a non-breaking space.
                    str = beforeWord + word + nbSp + rest.Mid(1);
                }

                i += 1;
            }
        }
    }

    text = str;
}

// Process guillemets by inserting non-breaking spaces - normal or narrow.
void wxRichTextBufferManipulation::ProcessGuillemets(GuillemetMode mode, wxString& text)
{
    if (mode == GuillemetMode_None)
        return;

    static const wxChar leftGuillemet = (wxChar) 171;
    static const wxChar rightGuillemet = (wxChar) 187;

    static const wxChar thinNBSpace = (wxChar) 8239;
    static const wxChar normalNBSpace = (wxChar) 160;

    size_t i = 0;
    while (i < text.Length())
    {
        if (text[i] == leftGuillemet)
        {
            int lenBefore = text.Length();

            wxString leftPiece = text.Mid(0, i+1);
            wxString rightPiece = text.Mid(i+1);

            if (rightPiece.Length() > 0 && (wxIsspace(rightPiece[0]) || (rightPiece[0] == thinNBSpace) || (rightPiece[0] == normalNBSpace)))
                rightPiece = rightPiece.Mid(1);

            if (mode == GuillemetMode_ThinNBSpace)
                leftPiece << thinNBSpace;
            else if (mode == GuillemetMode_NormalNBSpace)
                leftPiece << normalNBSpace;
            else if (mode == GuillemetMode_NoSpace)
            {
            }

            text = leftPiece + rightPiece;

            int lenAfter = text.Length();

            i += (1 + (lenAfter - lenBefore));
        }
        else if (text[i] == rightGuillemet)
        {
            int lenBefore = text.Length();

            wxString leftPiece = text.Mid(0, i);
            wxString rightPiece = text.Mid(i);

            if (leftPiece.Length() > 0 && (wxIsspace(leftPiece[leftPiece.Length()-1]) || (leftPiece[leftPiece.Length()-1] == thinNBSpace) || (leftPiece[leftPiece.Length()-1] == normalNBSpace)))
                leftPiece = leftPiece.Mid(0, leftPiece.Length()-1);
            
            if (mode == GuillemetMode_ThinNBSpace)
                leftPiece << thinNBSpace;
            else if (mode == GuillemetMode_NormalNBSpace)
                leftPiece << normalNBSpace;
            else if (mode == GuillemetMode_NoSpace)
            {
            }

            text = leftPiece + rightPiece;

            int lenAfter = text.Length();

            i += (1 + (lenAfter - lenBefore));
        }
        else
            i++;
    }
}

// Subobject manipulation

// Find all subobjects in the top-level container.
int wxRichTextBufferManipulation::FindSubObjects(wxRichTextParagraphLayoutBox& container, wxRichTextSubObjectArray& objects, wxRichTextFootnoteArray* footnotes)
{
    int parentIdx = int(objects.GetCount())-1;

    wxRichTextIterator it(& container);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (wxRichTextSpecialObject::IsBufferObject(obj))
        {
            // NEW 2026-05-04
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);

            if (footnotes)
            {
                wxRichTextFootnote footnote(false /* dummy */, specialObject);
                footnotes->Add(footnote);
            }

            // This buffer will be the parent for any other footnotes we find
            wxRichTextBuffer buffer;
            info.CopyToBuffer(buffer);

            wxRichTextObjectAddress objAddress(& container, obj);

            wxRichTextSubObject subObj(objAddress, parentIdx);

            objects.Add(subObj);

            FindSubObjects(buffer, objects, footnotes);
        }
        it.NextObject();
    }
    return objects.GetCount();
}

// Find the subobject in the top-level container; it may be nested within footnotes.
wxRichTextObject* wxRichTextBufferManipulation::GetSubObject(wxRichTextBuffer& tempBuffer, wxRichTextParagraphLayoutBox& container, int subObjectIdx, wxRichTextSubObjectArray& objects)
{
    if (subObjectIdx > -1 && subObjectIdx < (int) objects.GetCount())
    {
        return GetSubObjectByAddress(tempBuffer, container, objects, subObjectIdx);
    }

    return NULL;
}

// Find the subobject in the top-level container.
wxRichTextObject* wxRichTextBufferManipulation::GetTopLevelSubObject(wxRichTextParagraphLayoutBox& container, int subObjectIdx, wxRichTextSubObjectArray& objects)
{
    if (subObjectIdx > -1 && subObjectIdx < (int) objects.GetCount())
    {
        int topLevelSubObject = subObjectIdx;
        int p = objects[subObjectIdx].GetParentIdx();
        while (p != -1)
        {
            topLevelSubObject = p;
            p = objects[topLevelSubObject].GetParentIdx();
        }

        if (topLevelSubObject != -1 && (topLevelSubObject < (int) objects.GetCount()))
             return GetTopLevelSubObject(container, objects[topLevelSubObject].GetAddress());
    }
    return NULL;
}

// Find the subobject in the top-level container using an address
wxRichTextObject* wxRichTextBufferManipulation::GetTopLevelSubObject(wxRichTextParagraphLayoutBox& container, const wxRichTextObjectAddress& address)
{
    return address.GetObject(& container);
}

// Given a top-level container, get the object that is at subObjectIdx by means of the addresses, and if necessary
// by copying the parent of the object to the temporary buffer if it's nested.

wxRichTextObject* wxRichTextBufferManipulation::GetSubObjectByAddress(wxRichTextBuffer& tempBuffer, wxRichTextParagraphLayoutBox& container, wxRichTextSubObjectArray& objects, int subObjectIdx)
{
    int parentIdx = objects[subObjectIdx].GetParentIdx();

    if (parentIdx != -1)
    {
        wxRichTextObjectAddressArray addresses;
        int idx = subObjectIdx;

        // Check whether we're adding enough addresses.
        // Let's say we have one top-level footnote (parent is -1)
        // and one nested footnote. There are therefore two subobjects
        // in our subobjects array. But the top-level one has a -1 parent index,
        // but still should be treated as something we have to get a parent for.

        while (idx != -1)
        {
            addresses.Insert(objects[idx].GetAddress(), 0);
            idx = objects[idx].GetParentIdx();
        }

        wxRichTextParagraphLayoutBox* p = & container;
        wxRichTextBuffer* buffers = new wxRichTextBuffer[addresses.GetCount()];
        size_t i;
        for (i = 0; i < addresses.GetCount(); i++)
        {
            if (i == (addresses.GetCount()-1))
            {
                tempBuffer.wxRichTextParagraphLayoutBox::Copy(* p);

                wxRichTextObject* obj = addresses[i].GetObject(& tempBuffer);

                delete[] buffers;
                return obj;
            }
            else
            {
                wxRichTextObject* obj = addresses[i].GetObject(p);
                if (obj && wxRichTextSpecialObject::IsBufferObject(obj))
                {
                    wxRichTextSpecialObject specialObject(obj);
                    wxRichTextBufferObjectInfo info(specialObject);

                    info.CopyToBuffer(buffers[i]);
                    p = & buffers[i];
                }
                else
                {
                    delete[] buffers;
                    return NULL;
                }
            }
        }
        delete[] buffers;

        return NULL;
    }
    else
        return objects[subObjectIdx].GetAddress().GetObject(& container);
}

// addresses gives the path to a specific nested buffer (footnote) that we want to apply in bufferObj's hierarchy.
// So we need to unpack buffers recursively.
//
// topLevel footnote: parent = -1, idx = 0
// nested footnote 1: parent = 0, idx = 1
// nested footnote 2: parent = 1, idx = 2
//
//

#ifdef __WXDEBUG__
wxString wxRichTextBufferManipulation::GetAddressString(const wxRichTextObjectAddress& addr)
{
    wxString a;
    size_t j;
    for (j = 0; j < addr.GetAddress().GetCount(); j++)
    {
        if (j > 0)
            a << wxT(" ");
        a << wxString::Format(wxT("%d"), addr.GetAddress()[j]);
    }
    return a;
}

void wxRichTextBufferManipulation::LogAddresses(const wxRichTextObjectAddressArray& addresses)
{
    size_t i;
    for (i = 0; i < addresses.GetCount(); i++)
    {
        wxRichTextObjectAddress addr(addresses[i]);
        wxString a(GetAddressString(addr));
        wxLogDebug(wxT("\nAddress %d: %s"), (int) i, a.c_str());
    }
}

void wxRichTextBufferManipulation::LogSubObjectAddresses(const wxRichTextSubObjectArray& objects)
{
    size_t i;
    for (i = 0; i < objects.GetCount(); i++)
    {
        wxRichTextObjectAddress addr(objects[i].GetAddress());
        wxString a(GetAddressString(addr));
        wxLogDebug(wxT("\nAddress for object %d: %s"), (int) i, a.c_str());
    }
}
#endif

/// Apply the source buffer and footnote info given an arrage of objects, index of the subobject and the top-level buffer.
/// Should work whether the subobject is at the top-level or not.
bool wxRichTextBufferManipulation::ApplySourceBufferToNestedObject(wxRichTextBuffer& sourceBuffer, wxRichTextFootnote* footnoteInfo, wxRichTextBuffer& parentBuffer, wxRichTextObject* actualObjectToReplace, wxRichTextSubObjectArray& objects, int subObjectIdx, int footnoteCopyFlags)
{
    // Make an array of addresses forming a path to the nested footnote at the leaf.
    wxRichTextObjectAddressArray addresses;
    int idx = subObjectIdx;

    // As we climb the parent tree, we put each parent address at the front,
    // so we have a path down from the top.
    while (idx != -1)
    {
        addresses.Insert(objects[idx].GetAddress(), 0);
        idx = objects[idx].GetParentIdx();
    }

    // Now we know the path through the nested subobjects to get to our currently
    // edited footnote, we can find it in our new top-level object, and apply
    // our new edits at the correct point.

    return ApplySourceBufferToNestedObject(sourceBuffer, footnoteInfo, parentBuffer, actualObjectToReplace, addresses, footnoteCopyFlags);
}

/// Apply the source buffer to footnote in hierarchy, using an array of addresses representing the position in each nested buffer.
bool wxRichTextBufferManipulation::ApplySourceBufferToNestedObject(wxRichTextBuffer& sourceBuffer, wxRichTextFootnote* footnoteInfo, wxRichTextBuffer& parentBuffer, wxRichTextObject* actualObjectToReplace, const wxRichTextObjectAddressArray& addresses, int footnoteCopyFlags)
{
    return DoApplySourceBufferToNestedObject(sourceBuffer, footnoteInfo, parentBuffer, actualObjectToReplace, addresses, 0, footnoteCopyFlags);
}

/// Apply the source buffer to footnote in hierarchy, using an array of addresses representing the position in each nested buffer.
bool wxRichTextBufferManipulation::DoApplySourceBufferToNestedObject(wxRichTextBuffer& sourceBuffer, wxRichTextFootnote* footnoteInfo, wxRichTextBuffer& parentBuffer, wxRichTextObject* actualObjectToReplace, const wxRichTextObjectAddressArray& addresses, int idx, int footnoteCopyFlags)
{
    wxRichTextObject* obj = addresses[idx].GetObject(& parentBuffer);

    // We may wish to make the changes in our own object, rather than in our original buffer parent,
    // so make the substitution if we have one. It must be the top-level object.

    if (actualObjectToReplace && idx == 0)
        obj = actualObjectToReplace;

    if (obj && wxRichTextSpecialObject::IsBufferObject(obj))
    {
        if (idx == int(addresses.GetCount() - 1))
        {
            // Last one. We're at the leaf, so copy the information.
            wxRichTextSpecialObject editedObj(obj);

            // Optionally copy footnote properties
            if (footnoteInfo)
                footnoteInfo->CopyTo(editedObj, footnoteCopyFlags);

            wxRichTextBufferObjectInfo editedObjInfo(editedObj);

            // Only copy the bufffer if we're not simply changing the mode.
            if (footnoteCopyFlags != wxRichTextFootnote_CopyMode)
            {
                editedObjInfo.CopyFromBuffer(sourceBuffer);            
                editedObjInfo.CopyTo(editedObj);
            }

            editedObj.Apply(obj);

            return true;
        }
        else
        {
            // Use addresses to find the next object in the 'path' from top-level to currently-edited

            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);

            wxRichTextBuffer newBuffer;
            info.CopyToBuffer(newBuffer);

            DoApplySourceBufferToNestedObject(sourceBuffer, footnoteInfo, newBuffer, obj, addresses, idx+1, footnoteCopyFlags);

            // This should implicitly copy any properties changed in the recursion terminal case
            // above, since the child object is in newBuffer.
            info.CopyFromBuffer(newBuffer);

            // Copies just the buffer content
            info.CopyTo(specialObject);

            specialObject.Apply(obj);
        }

        return true;
    }
    return false;
}
