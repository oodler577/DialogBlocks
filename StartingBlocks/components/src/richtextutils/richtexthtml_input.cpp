/////////////////////////////////////////////////////////////////////////////
// Name:        wx/richtext/richtexthtml_input.cpp
// Purpose:     Input control rendering: button, text field etc.
// Author:      Julian Smart
// Modified by:
// Created:     2014-01-27
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#include "wx/arrimpl.cpp"
#include "wx/tokenzr.h"
#include "wx/hashmap.h"
#include "wx/module.h"
#include "wx/datstrm.h"
#include "language/encodings.h"

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtexthtml_properties.h"

#if wxUSE_RICHTEXT_INPUT_TAGS
#include "richtextutils/richtexthtml_input.h"
#include "richtextutils/richtexthtml_adv.h"
#include "richtextutils/richtextcontainer.h"
#include "richtextutils/bitmaps/inputcheckbox_checked.xpm"
#include "richtextutils/bitmaps/inputcheckbox_unchecked.xpm"
#include "richtextutils/bitmaps/inputradiobutton_checked.xpm"
#include "richtextutils/bitmaps/inputradiobutton_unchecked.xpm"
#include "fileutils/fileutils.h"
#include "wx/richtext/richtextstyles.h"
#include "wx/sstream.h"
#include "datautils/datautils.h"
#include "variantutils/variantutils.h"
#include "wx/fontenum.h"

#ifndef WX_PRECOMP
#endif

#include "wx/filename.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"

#if wxUSE_FILESYSTEM
#include "wx/filesys.h"
#include "wx/fs_mem.h"
#endif

#include "richtextutils/richtextspecial.h"

// A module to initialise input control handlers
class wxRichTextHTMLInputModule: public wxModule
{
  public:
      wxRichTextHTMLInputModule() { }
      virtual bool OnInit()
      {
         wxRichTextHTMLInputObjectHandler::SetRenderer(new wxRichTextHTMLInputObjectRenderer);

         wxRichTextHTMLInputObjectHandler::AddHandler(new wxRichTextHTMLButtonHandler);
         wxRichTextHTMLInputObjectHandler::AddHandler(new wxRichTextHTMLTextAreaHandler);
         wxRichTextHTMLInputObjectHandler::AddHandler(new wxRichTextHTMLInputHandler);
         return true;
      };

      virtual void OnExit()
      {
         wxRichTextHTMLInputObjectHandler::SetRenderer(NULL);
         wxRichTextHTMLInputObjectHandler::ClearHandlers();
      };

  private:
      DECLARE_DYNAMIC_CLASS(wxRichTextHTMLInputModule)
};

IMPLEMENT_DYNAMIC_CLASS(wxRichTextHTMLInputModule, wxModule)

wxRichTextHTMLInputObjectHandlerPtrArray     wxRichTextHTMLInputObjectHandler::sm_handlers;
wxRichTextHTMLInputObjectRenderer*           wxRichTextHTMLInputObjectHandler::sm_renderer = NULL;

void wxRichTextHTMLInputObjectHandler::Init()
{
}

wxRichTextHTMLInputObjectHandler* wxRichTextHTMLInputObjectHandler::FindHandler(const wxString& objectType)
{
    size_t i;
    for (i = 0; i < sm_handlers.GetCount(); i++)
    {
        if (sm_handlers[i]->CanHandle(objectType))
            return sm_handlers[i];
    }
    return NULL;
}

void wxRichTextHTMLInputObjectHandler::ClearHandlers()
{
    size_t i;
    for (i = 0; i < sm_handlers.GetCount(); i++)
    {
        delete sm_handlers[i];
    }
    sm_handlers.Clear();
}

void wxRichTextHTMLInputObjectHandler::SetRenderer(wxRichTextHTMLInputObjectRenderer* renderer)
{
    if (sm_renderer)
    {
        delete sm_renderer;
        sm_renderer = NULL;
    }
    sm_renderer = renderer;
}

// Generates HTML for the object
// Default implementation
wxString wxRichTextHTMLInputObjectHandler::GenerateHTML(wxRichTextField* obj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler)
{
    wxString html;

    // Generic HTML for tags.

    wxString tag = obj->GetProperties().GetPropertyString(wxT("ActualTag"));
    wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tag);
    if (!descr)
        return html;

    if (descr->GetMinHTMLVersion() > htmlHandler->GetHTMLVersion())
    //if (descr->GetMinEpubVersion() > htmlHandler->GetEpubVersion())
    {
        if (!descr->GetFallbackTag().IsEmpty())
            tag = descr->GetFallbackTag();
        else
            return html;
    }
    wxRichTextProperties properties(obj->GetProperties());
    wxRichTextAttr attr(obj->GetAttributes());
    html << GenerateTag(descr, properties, attr, tag, flags, buffer, htmlHandler);

    html << wxT("</") << tag << wxT(">");

    return html;
}

// Helper for GenerateHTML
wxString wxRichTextHTMLInputObjectHandler::GenerateTag(wxRichTextHTMLTagDescription* descr, const wxRichTextProperties& properties, const wxRichTextAttr& attr, const wxString& tag, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler)
{
    return wxRichTextHTMLElementTemplate::GenerateTagStart(descr, properties, attr, tag, flags, buffer, htmlHandler);
}

// Helper for getting visual attributes
void wxRichTextHTMLInputObjectHandler::GetColourAndFont(const wxRichTextAttr& attr, wxColour& bgColour, wxColour& fgColour, wxFont& font) const
{
    if (attr.HasBackgroundColour())
        bgColour = attr.GetBackgroundColour();

    if (attr.HasTextColour())
        fgColour = attr.GetTextColour();

    font = GetFont();
}

// Helper for getting any specified size in pixels from the object attributes
wxSize wxRichTextHTMLInputObjectHandler::GetSpecifiedSize(wxRichTextObject* obj, wxDC& dc)
{
    wxSize specifiedSize(-1, -1);

    wxRichTextBuffer* buffer = obj->GetBuffer();
    if (obj->GetAttributes().GetTextBoxAttr().GetSize().GetWidth().IsValid())
    {
        // Dummy parent rectangle in case percentages are used
        wxRect parentRect(0, 0, 800, 400);
        wxTextAttrDimensionConverter converter(dc, buffer ? buffer->GetScale() : 1.0, parentRect.GetSize());
        specifiedSize.x = converter.GetPixels(obj->GetAttributes().GetTextBoxAttr().GetSize().GetWidth(), wxHORIZONTAL);
    }

    if (obj->GetAttributes().GetTextBoxAttr().GetSize().GetHeight().IsValid())
    {
        // Dummy parent rectangle in case percentages are used
        wxRect parentRect(0, 0, 800, 400);
        wxTextAttrDimensionConverter converter(dc, buffer ? buffer->GetScale() : 1.0, parentRect.GetSize());
        specifiedSize.y = converter.GetPixels(obj->GetAttributes().GetTextBoxAttr().GetSize().GetHeight(), wxVERTICAL);
    }

    return specifiedSize;
}

// Parses parameters in a string, for e.g. option string values.
bool wxRichTextHTMLInputObjectHandler::ParseParameters(const wxString& entryValue, wxRichTextProperties& properties)
{
    return RichTextUtilities::ParseParameters(entryValue, properties);
}

void wxRichTextHTMLInputObjectRenderer::Init()
{
    m_penBlack = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    m_penDarkGrey = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DDKSHADOW));
    m_penLightGrey = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_3DLIGHT));
    m_penHighlight = wxPen(wxColour(240,240,240)); // wxSystemSettings::GetColour(wxSYS_COLOUR_3DHIGHLIGHT));
    m_paddingLeft = 2;
    m_paddingRight = 2;
    m_paddingTop = 2;
    m_paddingBottom = 2;
}

wxRichTextHTMLInputObjectRenderer::~wxRichTextHTMLInputObjectRenderer()
{
}

bool wxRichTextHTMLInputObjectRenderer::DrawButtonFace(wxDC& dc, const wxRect& rect, const wxColour& bgColour, int flags)
{
    // Simple version
    dc.SetPen(*wxBLACK_PEN);
    dc.SetBrush(wxBrush(bgColour));
    dc.DrawRoundedRectangle(rect, 4);
    return true;
}

bool wxRichTextHTMLInputObjectRenderer::DrawButton(const wxString& label, wxDC& dc, const wxRect& rect, const wxColour& bgColour, const wxColour& textColour, const wxFont& font, int flags)
{
    if (flags & Mode_Selected)
        DrawButtonFace(dc, rect, wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT), flags);
    else
        DrawButtonFace(dc, rect, bgColour, flags);

    dc.SetFont(font);
    
    if (!label.IsEmpty())
    {
        int w, h, maxDescent;
        dc.GetTextExtent(label, & w, &h, & maxDescent);
        int borderWidth = 1;
        int x = (rect.GetWidth() - w)/2;
        if (x < (m_paddingLeft + borderWidth))
            x = (m_paddingLeft + borderWidth);
        int y = (rect.GetHeight() - h)/2;
        if (y < (m_paddingTop + borderWidth))
            y = (m_paddingTop + borderWidth);

        if (flags & Mode_Selected)
            dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT));
        else
            dc.SetTextForeground(textColour);
        dc.SetBackgroundMode(wxTRANSPARENT);
        dc.SetClippingRegion(rect);

        dc.DrawText(label, rect.x + x, rect.y + y);

        dc.DestroyClippingRegion();
    }

    return true;
}

bool wxRichTextHTMLInputObjectRenderer::DrawTextArea(const wxString& label, wxDC& dc, const wxRect& rect, const wxColour& bgColour, const wxColour& textColour, const wxFont& font, int flags)
{
    if (flags & Mode_Selected)
        dc.SetBrush(wxBrush(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT)));
    else
        dc.SetBrush(wxBrush(bgColour));
    dc.DrawRectangle(rect);

    wxRect rect2(rect);
    DrawSunkenBorder(dc, & rect2);

    if (!label.IsEmpty())
    {
        dc.SetFont(font);

        int w, h, maxDescent;
        dc.GetTextExtent(label, & w, &h, & maxDescent);
        int borderWidth = 2;
        int x = (m_paddingLeft + borderWidth);
        int y = (rect.GetHeight() - h)/2;
        if (y < (m_paddingTop + borderWidth))
            y = (m_paddingTop + borderWidth);

        if (flags & Mode_Selected)
            dc.SetTextForeground(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT));
        else
            dc.SetTextForeground(textColour);
        dc.SetBackgroundMode(wxTRANSPARENT);
        dc.SetClippingRegion(rect);

        dc.DrawText(label, rect.x + x, rect.y + y);

        dc.DestroyClippingRegion();
    }

    return true;
}

void wxRichTextHTMLInputObjectRenderer::DrawRect(wxDC& dc, wxRect *rect, const wxPen& pen)
{
    // draw
    dc.SetPen(pen);
    dc.SetBrush(*wxTRANSPARENT_BRUSH);
    dc.DrawRectangle(*rect);

    // adjust the rect
    rect->Inflate(-1);
}

void wxRichTextHTMLInputObjectRenderer::DrawShadedRect(wxDC& dc, wxRect *rect,
                                   const wxPen& pen1, const wxPen& pen2)
{
    // draw the rectangle
    dc.SetPen(pen1);
    dc.DrawLine(rect->GetLeft(), rect->GetTop(),
                rect->GetLeft(), rect->GetBottom());
    dc.DrawLine(rect->GetLeft() + 1, rect->GetTop(),
                rect->GetRight(), rect->GetTop());
    dc.SetPen(pen2);
    dc.DrawLine(rect->GetRight(), rect->GetTop(),
                rect->GetRight(), rect->GetBottom());
    dc.DrawLine(rect->GetLeft(), rect->GetBottom(),
                rect->GetRight() + 1, rect->GetBottom());

    // adjust the rect
    rect->Inflate(-1);
}

void wxRichTextHTMLInputObjectRenderer::DrawRaisedBorder(wxDC& dc, wxRect *rect)
{
    DrawShadedRect(dc, rect, m_penHighlight, m_penBlack);
    DrawShadedRect(dc, rect, m_penLightGrey, m_penDarkGrey);
}

void wxRichTextHTMLInputObjectRenderer::DrawSunkenBorder(wxDC& dc, wxRect *rect)
{
    DrawShadedRect(dc, rect, m_penDarkGrey, m_penHighlight);
    DrawShadedRect(dc, rect, m_penBlack, m_penLightGrey);
}

////// HANDLERS

////// BUTTON

void wxRichTextHTMLButtonHandler::Init()
{
    SetFont(*wxNORMAL_FONT);
}

bool wxRichTextHTMLButtonHandler::Draw(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style)
{
    return DoDraw(this, obj, dc, context, range, selection, rect, descent, style);
}

bool wxRichTextHTMLButtonHandler::DoDraw(const wxRichTextHTMLInputObjectHandler* handler, wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style)
{
    int flags = 0;
    if (selection.IsValid())
    {
#if 1
        if (selection.WithinSelection(obj->GetRange().GetStart(), obj))
            flags |= wxRichTextHTMLInputObjectRenderer::Mode_Selected;
#else
        wxRichTextRangeArray selectionRanges = selection.GetSelectionForObject(obj);
        if (selectionRanges.GetCount() > 0)
            flags |= wxRichTextHTMLInputObjectRenderer::Mode_Selected;
#endif
    }

    wxRect controlRect(rect.GetPosition(), DoGetSize(handler, obj, dc, context, style));
    wxColour bgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE), fgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT);
    wxFont font;
    handler->GetColourAndFont(obj->GetAttributes(), bgColour, fgColour, font);

    wxString label = obj->GetProperties().GetPropertyString(wxT("Control value"));
    if (label.IsEmpty())
        label = obj->GetProperties().GetPropertyString(wxT("Button label"));
    handler->GetRenderer()->DrawButton(label, dc, controlRect, bgColour, fgColour, font, flags);

    return true;
}

wxSize wxRichTextHTMLButtonHandler::GetSize(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style) const
{
    return DoGetSize(this, obj, dc, context, style);
}

wxSize wxRichTextHTMLButtonHandler::DoGetSize(const wxRichTextHTMLInputObjectHandler* handler, wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style)
{
    // Eventually we will get more font information from the object itself
    dc.SetFont(handler->GetFont());

    // If size is defined in the attributes, use that.
    wxSize specifiedSize = GetSpecifiedSize(obj, dc);
    wxSize naturalSize(-1, -1);

    wxString label = obj->GetProperties().GetPropertyString(wxT("Control value"));
    if (label.IsEmpty())
        label = obj->GetProperties().GetPropertyString(wxT("Button label"));

    int w, h, maxDescent;
    if (label.IsEmpty())
    {
        // Give it a default size if there's no label
        w = 60;
        h = dc.GetCharHeight();
        maxDescent = 0;
    }
    else
    {
        dc.GetTextExtent(label, & w, &h, & maxDescent);
    }

    int borderWidth = 1;
    naturalSize.x = w + handler->GetRenderer()->m_paddingLeft + handler->GetRenderer()->m_paddingRight + 2*borderWidth;
    naturalSize.y = h + handler->GetRenderer()->m_paddingTop + handler->GetRenderer()->m_paddingBottom + 2*borderWidth;

    wxSize size(naturalSize);
    if (specifiedSize.x > naturalSize.x)
        size.x = specifiedSize.x;
    if (specifiedSize.y > naturalSize.y)
        size.y = specifiedSize.y;

    return size;
}

// Generates HTML for the object
// Default implementation
wxString wxRichTextHTMLButtonHandler::GenerateHTML(wxRichTextField* obj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler)
{
    wxString html;

    // Generic HTML for tags.

    wxString tag = obj->GetProperties().GetPropertyString(wxT("ActualTag"));
    wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tag);
    if (!descr)
        return html;

    if (descr->GetMinHTMLVersion() > htmlHandler->GetHTMLVersion())
    //if (descr->GetMinEpubVersion() > htmlHandler->GetEpubVersion())
    {
        if (!descr->GetFallbackTag().IsEmpty())
            tag = descr->GetFallbackTag();
        else
            return html;
    }

    wxRichTextProperties properties(obj->GetProperties());
    wxRichTextAttr attr(obj->GetAttributes());
    wxString buttonType = properties.GetPropertyString(wxT("Button type"));
    if (buttonType.IsEmpty())
        properties.SetProperty(wxT("Button type"), wxT("button"));

    // If we're in a form, use "input", not actual button tag.
    bool isInForm = htmlHandler->IsTagInStack(wxT("form"));

    if (!isInForm)
    {
        // Don't use the "Control value" attribute if we're not in a form
        properties.Remove(wxT("Control value"));
        properties.Remove(wxT("Button label"));
    }
    else
    {
        tag = wxT("input");
    }

    html << GenerateTag(descr, properties, attr, tag, flags, buffer, htmlHandler);

    if (!isInForm)
    {
        wxString label = obj->GetProperties().GetPropertyString(wxT("Control value"));
        if (label.IsEmpty())
            label = obj->GetProperties().GetPropertyString(wxT("Button label"));
        DataUtilities::ConvertTextToHTML(label);
        html << label;
    }

    html << wxT("</") << tag << wxT(">");

    return html;
}

////// TEXTAREA

void wxRichTextHTMLTextAreaHandler::Init()
{
    SetFont(*wxNORMAL_FONT);
}

bool wxRichTextHTMLTextAreaHandler::Draw(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style)
{
    return DoDraw(this, obj, dc, context, range, selection, rect, descent, style);
}

bool wxRichTextHTMLTextAreaHandler::DoDraw(const wxRichTextHTMLInputObjectHandler* handler,  wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style)
{
    int flags = 0;
    if (selection.IsValid())
    {
#if 1
        if (selection.WithinSelection(obj->GetRange().GetStart(), obj))
            flags |= wxRichTextHTMLInputObjectRenderer::Mode_Selected;
#else
        wxRichTextRangeArray selectionRanges = selection.GetSelectionForObject(obj);
        if (selectionRanges.GetCount() > 0)
            flags |= wxRichTextHTMLInputObjectRenderer::Mode_Selected;
#endif
    }

    wxRect controlRect(rect.GetPosition(), DoGetSize(handler, obj, dc, context, style));
    wxColour bgColour = *wxWHITE, fgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT);
    wxFont font;
    handler->GetColourAndFont(obj->GetAttributes(), bgColour, fgColour, font);
    wxString label = obj->GetProperties().GetPropertyString(wxT("Placeholder"));
    if (label.IsEmpty())
    {
        label = obj->GetProperties().GetPropertyString(wxT("Text value"));
        if (label.IsEmpty())
            label = obj->GetProperties().GetPropertyString(wxT("Control value"));
    }
    handler->GetRenderer()->DrawTextArea(label, dc, controlRect, bgColour, fgColour, font, flags);

    return true;
}

wxSize wxRichTextHTMLTextAreaHandler::GetSize(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style) const
{
    return DoGetSize(this, obj, dc, context, style);
}

wxSize wxRichTextHTMLTextAreaHandler::DoGetSize(const wxRichTextHTMLInputObjectHandler* handler, wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style)
{
    // If size is defined in the attributes, use that.
    wxSize specifiedSize = GetSpecifiedSize(obj, dc);
    wxSize naturalSize = wxSize(-1, -1);

    wxString label = obj->GetProperties().GetPropertyString(wxT("Placeholder"));
    if (label.IsEmpty())
    {
        label = obj->GetProperties().GetPropertyString(wxT("Text value"));
        if (label.IsEmpty())
            label = obj->GetProperties().GetPropertyString(wxT("Control value"));
    }

    int w, h, maxDescent;
    if (label.IsEmpty())
    {
        // Give it a default size if there's no label
        w = 40;
        h = dc.GetCharHeight();
        maxDescent = 0;
    }
    else
    {
        dc.GetTextExtent(label, & w, &h, & maxDescent);
    }

    int borderWidth = 2;
    naturalSize.x = w + handler->GetRenderer()->m_paddingLeft + handler->GetRenderer()->m_paddingRight + 2*borderWidth;
    naturalSize.y = h + handler->GetRenderer()->m_paddingTop + handler->GetRenderer()->m_paddingBottom + 2*borderWidth;

    // Eventually we will get more font information from the object itself
    dc.SetFont(handler->GetFont());
    int charWidth = dc.GetCharWidth();
    int charHeight = dc.GetCharHeight();
    int cols = 20;
    int rows = 1;
    wxString rowsStr = obj->GetProperties().GetPropertyString(wxT("Rows"));
    wxString colsStr = obj->GetProperties().GetPropertyString(wxT("Columns"));
    if (!rowsStr.IsEmpty())
        rows = wxAtoi(rowsStr);
    if (!colsStr.IsEmpty())
        cols = wxAtoi(colsStr);
    naturalSize.x = cols*charWidth + handler->GetRenderer()->m_paddingLeft + handler->GetRenderer()->m_paddingRight + 2*borderWidth;
    naturalSize.y = rows*charHeight + handler->GetRenderer()->m_paddingTop + handler->GetRenderer()->m_paddingBottom + 2*borderWidth;

    wxSize size(naturalSize);
    if (specifiedSize.x > naturalSize.x)
        size.x = specifiedSize.x;
    if (specifiedSize.y > naturalSize.y)
        size.y = specifiedSize.y;

    return size;
}

// Generates HTML for the object
// Default implementation
wxString wxRichTextHTMLTextAreaHandler::GenerateHTML(wxRichTextField* obj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler)
{
    wxString html;

    // Generic HTML for tags.

    wxString tag = obj->GetProperties().GetPropertyString(wxT("ActualTag"));
    wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tag);
    if (!descr)
        return html;

    if (descr->GetMinHTMLVersion() > htmlHandler->GetHTMLVersion())
    //if (descr->GetMinEpubVersion() > htmlHandler->GetEpubVersion())
    {
        if (!descr->GetFallbackTag().IsEmpty())
            tag = descr->GetFallbackTag();
        else
            return html;
    }

    wxRichTextProperties properties(obj->GetProperties());
    wxRichTextAttr attr(obj->GetAttributes());
    bool isInForm = htmlHandler->IsTagInStack(wxT("form"));

    // If we're in a form, use "input", not actual button tag.
    if (!isInForm)
    {
        // Don't use this attribute if we're not in a form
        properties.Remove(wxT("Text value"));
        properties.Remove(wxT("Control value"));
    }
    else
    {
        tag = wxT("input");
        properties.SetProperty(wxT("Input type"), wxT("text"));
    }

    html << GenerateTag(descr, properties, attr, tag, flags, buffer, htmlHandler);

    if (!isInForm)
    {
        wxString value = obj->GetProperties().GetPropertyString(wxT("Text value"));
        if (value.IsEmpty())
            value = obj->GetProperties().GetPropertyString(wxT("Control value"));
        DataUtilities::ConvertTextToHTML(value);
        html << value;
    }

    html << wxT("</") << tag << wxT(">");

    return html;
}

////// INPUT

#if wxCHECK_VERSION(3,0,0)
// No window, so scale explicitly using NULL window
#define ART_BITMAP(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16, 24, 32, 48, 64, 128).GetBitmap(HiDPI::Scale(wxSize(16,16), NULL))
#else
#define ART_BITMAP(name) wxBitmapPack(name, wxBitmapPackItem::Type_Art, 16).GetBitmap(wxSize(16,16))
#endif

void wxRichTextHTMLInputHandler::Init()
{
    SetFont(*wxNORMAL_FONT);

    m_initialised = false;    
}

void wxRichTextHTMLInputHandler::InitArtOnDemand()
{
    if (m_initialised)
        return;

    m_checkBoxChecked = ART_BITMAP(wxART_CHECKBOX_CHECKED);
    m_checkBoxUnchecked = ART_BITMAP(wxART_CHECKBOX_UNCHECKED);

    m_radioButtonChecked = ART_BITMAP(wxART_RADIOBUTTON_CHECKED);
    m_radioButtonUnchecked = ART_BITMAP(wxART_RADIOBUTTON_UNCHECKED);

    if (!m_checkBoxChecked.IsOk())
        m_checkBoxChecked = wxBitmap(inputcheckbox_checked_xpm);
    if (!m_checkBoxUnchecked.IsOk())
        m_checkBoxUnchecked = wxBitmap(inputcheckbox_unchecked_xpm);
    if (!m_radioButtonChecked.IsOk())
        m_radioButtonChecked = wxBitmap(inputradiobutton_checked_xpm);
    if (!m_radioButtonUnchecked.IsOk())
        m_radioButtonUnchecked = wxBitmap(inputradiobutton_unchecked_xpm);

    m_initialised = true;
}

// Can this handler handle the given type of input object?
bool wxRichTextHTMLInputHandler::CanHandle(const wxString& objectType) const
{
    return (objectType == wxT("input") ||
            objectType == wxT("select") ||
            objectType == wxT("meter") ||
            objectType == wxT("progress") ||
            objectType == wxT("canvas")
            );
}

// Draw the item, within the given range.
bool wxRichTextHTMLInputHandler::Draw(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style)
{
    bool isSelected = false;
    if (selection.IsValid())
    {
#if 1
        if (selection.WithinSelection(obj->GetRange().GetStart(), obj))
            isSelected = true;
#else
        wxRichTextRangeArray selectionRanges = selection.GetSelectionForObject(obj);
        if (selectionRanges.GetCount() > 0)
            isSelected = true;
#endif
    }

    wxString tag = obj->GetProperties().GetPropertyString(wxT("ActualTag"));
    if (tag == wxT("input"))
    {
        wxString type = obj->GetProperties().GetPropertyString(wxT("Input type"));
        if (type == wxT("button") || type == wxT("submit") || type == wxT("reset"))
        {
            return wxRichTextHTMLButtonHandler::DoDraw(this, obj, dc, context, range, selection, rect, descent, style);
        }
        else if (type == wxT("text") || type == wxT("password") || type == wxT("number") || type == wxT("search") || type == wxT("email") ||
            type == wxT("tel") || type == wxT("url"))
        {
            return wxRichTextHTMLTextAreaHandler::DoDraw(this, obj, dc, context, range, selection, rect, descent, style);
        }
        else if (type == wxT("checkbox") || type == wxT("radio"))
        {
            InitArtOnDemand();
    
            wxString inputLabel = obj->GetProperties().GetPropertyString(wxT("Input label"));
            bool isChecked = obj->GetProperties().GetPropertyString(wxT("Checked")) == wxT("checked");
            wxRect controlRect(rect.GetPosition(), GetSize(obj, dc, context, style));
            wxColour bgColour = *wxWHITE, fgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT);
            wxFont font;
            GetColourAndFont(obj->GetAttributes(), bgColour, fgColour, font);
            if (isSelected)
            {
                bgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT);
                fgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT);

                dc.SetBrush(wxBrush(bgColour));
                dc.SetPen(wxPen(bgColour));
                dc.DrawRectangle(controlRect);
            }

            dc.SetFont(font);
            dc.SetTextForeground(fgColour);
            dc.SetBackgroundMode(wxTRANSPARENT);

#if wxCHECK_VERSION(3,0,0)
            wxSize imageSize(m_checkBoxChecked.GetScaledWidth(), m_checkBoxChecked.GetScaledHeight());
#else
            wxSize imageSize(m_checkBoxChecked.GetWidth(), m_checkBoxChecked.GetHeight());
#endif
            wxSize textSize(0,0);
            if (!inputLabel.IsEmpty())
                textSize = dc.GetTextExtent(inputLabel);
            int interItemPadding = HiDPI::Scale(2, NULL);

            wxBitmap* bmp = NULL;
            if (type == wxT("radio"))
                bmp = isChecked ? & m_radioButtonChecked : & m_radioButtonUnchecked;
            else
                bmp = isChecked ? & m_checkBoxChecked : & m_checkBoxUnchecked;

            if (isSelected)
                dc.SetLogicalFunction(wxINVERT);
            dc.DrawBitmap(* bmp, controlRect.x + GetRenderer()->m_paddingLeft, controlRect.y + GetRenderer()->m_paddingTop, true);
            dc.SetLogicalFunction(wxCOPY);

            if (!inputLabel.IsEmpty())
            {
                dc.DrawText(inputLabel, controlRect.x + imageSize.x + GetRenderer()->m_paddingLeft + interItemPadding,
                    controlRect.y + int(((controlRect.GetHeight() - textSize.y)/2.0) + 0.5));
            }

            return true;
        }
        else if (type == wxT("image"))
        {
            wxString resourceName = obj->GetProperties().GetPropertyString(wxT("Image source"));
            wxString widthStr = obj->GetProperties().GetPropertyString(wxT("Image width"));
            wxString heightStr = obj->GetProperties().GetPropertyString(wxT("Image height"));
            wxSize sz(-1, -1);
            if (!widthStr.IsEmpty())
                sz.x = wxAtoi(widthStr);
            if (!heightStr.IsEmpty())
                sz.y = wxAtoi(heightStr);

            wxBitmap bitmap = wxRichTextHTMLPropertyDescriptionRegistry::Get()->ProvideBitmapForResource(resourceName, sz);
            if (bitmap.Ok())
            {
#if wxCHECK_VERSION(3,0,0)
                wxRect controlRect(wxRect(rect.x, rect.y, bitmap.GetScaledWidth(), bitmap.GetScaledHeight()));
#else
                wxRect controlRect(wxRect(rect.x, rect.y, bitmap.GetWidth(), bitmap.GetHeight()));
#endif
                dc.SetBackgroundMode(wxTRANSPARENT);
                if (isSelected)
                {
                    dc.SetBrush(wxBrush(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT)));
                    dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT)));
                    dc.DrawRectangle(controlRect);
                }
                dc.DrawBitmap(bitmap, rect.x, rect.y, bitmap.GetMask() != NULL);
                if (isSelected && !bitmap.GetMask())
                {
                    dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT)));
                    dc.SetBrush(*wxTRANSPARENT_BRUSH);
                    dc.DrawRectangle(controlRect);
                }
            }
            else
            {
                // In the unlikely event even the fallback image doesn't work
                dc.SetPen(wxPen(*wxBLACK));
                dc.SetBrush(wxBrush(*wxBLACK));
                dc.DrawRectangle(wxRect(rect.x, rect.y, 24, 24));
            }
            return true;
        }
        else if (type == wxT("color") || type == wxT("date") || type == wxT("datetime") || type == wxT("datetime-local") ||
            type == wxT("file") || type == wxT("hidden") || type == wxT("month") || type == wxT("range") ||
            type == wxT("time") || type == wxT("week"))
        {
            // Generic implementation for now
        }

        // We can put the generic implementation here since we would have returned above if we had
        // implemented it more specifically.
        wxRect controlRect(rect.GetPosition(), GetSize(obj, dc, context, style));
        wxColour bgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE), fgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT);
        wxFont font;
        GetColourAndFont(obj->GetAttributes(), bgColour, fgColour, font);

        int flags = 0;
        if (isSelected)
            flags |= wxRichTextHTMLInputObjectRenderer::Mode_Selected;

        wxString label = type;
        GetRenderer()->DrawButton(label, dc, controlRect, bgColour, fgColour, font, flags);
    }
    else if (tag == wxT("select"))
    {
        wxRect controlRect(rect.GetPosition(), GetSize(obj, dc, context, style));
        wxColour bgColour = *wxWHITE, fgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT);
        wxFont font;
        GetColourAndFont(obj->GetAttributes(), bgColour, fgColour, font);

        if (isSelected)
        {
            bgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT);
            fgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT);
        }

        dc.SetFont(font);
        dc.SetBrush(wxBrush(bgColour));

        wxString selectedText;
        wxString listSelectionStr = obj->GetProperties().GetPropertyString(wxT("List selection"));
        int listSelection = -1;
        if (!listSelectionStr.IsEmpty())
            listSelection = wxAtoi(listSelectionStr);
        wxSize maxSize(10*dc.GetCharWidth(),dc.GetCharHeight());
        wxArrayString options = DataUtilities::StringToArray(obj->GetProperties().GetPropertyString(wxT("List options")), wxT("\n"));
        size_t i;
        for (i = 0; i < options.GetCount(); i++)
        {
            wxString option = options[i];
            wxSize sz = dc.GetTextExtent(option);
            if (sz.x > maxSize.x)
                maxSize.x = sz.x;
            if (sz.y > maxSize.y)
                maxSize.y = sz.y;
            if (listSelection == (int)i)
                selectedText = option;
        }

        if (selectedText.IsEmpty() && options.GetCount() > 0)
            selectedText = options[0];

        wxString label;
        if (!selectedText.IsEmpty())
            label = GetLabelForOption(selectedText);

        dc.SetPen(wxPen(GetRenderer()->m_penDarkGrey));
        dc.DrawRoundedRectangle(controlRect, HiDPI::Scale(2, NULL));

        int borderSize = 1;
        int arrowSize = dc.GetCharHeight()/1.8;

        // Draw text
        if (!label.IsEmpty())
        {
            dc.SetTextForeground(fgColour);
            dc.SetBackgroundMode(wxTRANSPARENT);
            int textX = controlRect.x + borderSize + GetRenderer()->m_paddingLeft;
            int textY = controlRect.y + (controlRect.GetHeight() - maxSize.y)/2;
            dc.DrawText(label, textX, textY);
        }

        // Draw arrow
        wxPoint points[3];
        points[0] = wxPoint(controlRect.GetRight() - arrowSize - borderSize - GetRenderer()->m_paddingRight,
                            controlRect.GetTop() + borderSize + GetRenderer()->m_paddingTop + 2);
        points[1] = wxPoint(controlRect.GetRight() - borderSize - GetRenderer()->m_paddingRight,
                            controlRect.GetTop() + borderSize + GetRenderer()->m_paddingTop + 2);
        points[2] = wxPoint(points[0].x + (points[1].x - points[0].x)/2, points[1].y + arrowSize);
        dc.SetPen(wxPen(*wxBLACK));
        dc.SetBrush(wxBrush(*wxBLACK));
        dc.DrawPolygon(3, points);
        return true;
    }
    else if (tag == wxT("meter"))
    {
        wxRect controlRect(rect.GetPosition(), GetSize(obj, dc, context, style));
        wxColour bgColour = wxColour(200, 200, 200);
        wxColour fgColour = wxColour(153, 204, 96); // Green
        wxFont font;
        GetColourAndFont(obj->GetAttributes(), bgColour, fgColour, font);

        if (isSelected)
        {
            bgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT);
            fgColour = bgColour;
        }

        dc.SetBrush(wxBrush(bgColour));
        dc.SetPen(wxPen(bgColour));
        dc.DrawRectangle(controlRect);

        double minPos = wxAtof(obj->GetProperties().GetPropertyString(wxT("Meter min value")));
        double maxPos = wxAtof(obj->GetProperties().GetPropertyString(wxT("Meter max value")));
        double value = wxAtof(obj->GetProperties().GetPropertyString(wxT("Meter value")));
        if (value != 0.0 && maxPos != 0.0 && maxPos > minPos)
        {
            int pixelRange = controlRect.GetWidth();
            int pixelPos = int(((value / (maxPos - minPos)) * double(pixelRange)) + 0.5);
            dc.SetBrush(wxBrush(fgColour));
            dc.SetPen(wxPen(fgColour));
            dc.DrawRectangle(wxRect(controlRect.GetPosition(), wxSize(pixelPos, controlRect.GetHeight())));
        }
    }
    else if (tag == wxT("progress"))
    {
        wxRect controlRect(rect.GetPosition(), GetSize(obj, dc, context, style));
        wxColour bgColour = *wxWHITE;
        wxColour fgColour = wxColour(126,151,169); // Purplish
        wxFont font;
        GetColourAndFont(obj->GetAttributes(), bgColour, fgColour, font);

        if (isSelected)
        {
            bgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT);
            fgColour = bgColour;
        }

        dc.SetBrush(wxBrush(bgColour));
        dc.SetPen(wxPen(fgColour));
        dc.DrawRectangle(controlRect);

        double minPos = 0.0;
        double maxPos = wxAtof(obj->GetProperties().GetPropertyString(wxT("Progress max value")));
        double value = wxAtof(obj->GetProperties().GetPropertyString(wxT("Progress value")));
        if (value != 0.0 && maxPos != 0.0 && maxPos > minPos)
        {
            int pixelRange = controlRect.GetWidth();
            int pixelPos = int(((value / (maxPos - minPos)) * double(pixelRange)) + 0.5);
            dc.SetBrush(wxBrush(fgColour));
            dc.SetPen(wxPen(fgColour));
            dc.DrawRectangle(wxRect(controlRect.GetPosition(), wxSize(pixelPos, controlRect.GetHeight())));
        }
    }
    else if (tag == wxT("canvas"))
    {
        wxRect controlRect(rect.GetPosition(), GetSize(obj, dc, context, style));
        wxColour bgColour = *wxWHITE;
        wxColour fgColour = *wxWHITE;
        wxFont font;
        GetColourAndFont(obj->GetAttributes(), bgColour, fgColour, font);

        if (isSelected)
        {
            bgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT);
            fgColour = bgColour;
        }

        dc.SetBrush(wxBrush(bgColour));
        dc.SetPen(wxPen(fgColour));
        dc.DrawRectangle(controlRect);
    }

    return true;
}

// Gets the size of the field, given the label, font size, and so on.
wxSize wxRichTextHTMLInputHandler::GetSize(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style) const
{
    wxString tag = obj->GetProperties().GetPropertyString(wxT("ActualTag"));
    if (tag == wxT("input"))
    {
        wxString type = obj->GetProperties().GetPropertyString(wxT("Input type"));
        if (type == wxT("button") || type == wxT("submit") || type == wxT("reset"))
        {
            return wxRichTextHTMLButtonHandler::DoGetSize(this, obj, dc, context, style);
        }
        else if (type == wxT("text") || type == wxT("password") || type == wxT("number") || type == wxT("search") || type == wxT("email") ||
            type == wxT("tel") || type == wxT("url"))
        {
            return wxRichTextHTMLTextAreaHandler::DoGetSize(this, obj, dc, context, style);
        }
        else if (type == wxT("checkbox") || type == wxT("radio"))
        {
            ((wxRichTextHTMLInputHandler*) this)->InitArtOnDemand();
            
            wxString inputLabel = obj->GetProperties().GetPropertyString(wxT("Input label"));
            wxColour bgColour, fgColour ;
            wxFont font;
            GetColourAndFont(obj->GetAttributes(), bgColour, fgColour, font);
            dc.SetFont(font);
#if wxCHECK_VERSION(3,0,0)
            wxSize imageSize(m_checkBoxChecked.GetScaledWidth(), m_checkBoxChecked.GetScaledHeight());
#else
            wxSize imageSize(m_checkBoxChecked.GetWidth(), m_checkBoxChecked.GetHeight());
#endif
            wxSize textSize(0,0);
            if (!inputLabel.IsEmpty())
                textSize = dc.GetTextExtent(inputLabel);
            int interItemPadding = HiDPI::Scale(2, NULL);
            wxSize overallSize;
            overallSize.x = imageSize.x + GetRenderer()->m_paddingLeft + GetRenderer()->m_paddingRight;
            overallSize.y = (wxMax(imageSize.y, textSize.y)) + GetRenderer()->m_paddingTop + GetRenderer()->m_paddingBottom;
            if (!inputLabel.IsEmpty())
                overallSize.x += (textSize.x + interItemPadding);
            return overallSize;
        }
        else if (type == wxT("image"))
        {
            wxString resourceName = obj->GetProperties().GetPropertyString(wxT("Image source"));
            wxString widthStr = obj->GetProperties().GetPropertyString(wxT("Image width"));
            wxString heightStr = obj->GetProperties().GetPropertyString(wxT("Image height"));
            wxSize sz(-1, -1);
            if (!widthStr.IsEmpty())
                sz.x = wxAtoi(widthStr);
            if (!heightStr.IsEmpty())
                sz.y = wxAtoi(heightStr);

            if (resourceName.IsEmpty())
            {
                // The size of the default bitmap
                return wxSize(24,24);
            }

            wxBitmap bitmap = wxRichTextHTMLPropertyDescriptionRegistry::Get()->ProvideBitmapForResource(resourceName, sz);
            if (bitmap.Ok())
                return wxSize(bitmap.GetWidth(), bitmap.GetHeight());
            else
                return wxSize(24,24);
        }
        else if (type == wxT("color") || type == wxT("date") || type == wxT("datetime") || type == wxT("datetime-local") ||
            type == wxT("file") || type == wxT("hidden") || type == wxT("month") || type == wxT("range") ||
            type == wxT("time") || type == wxT("week"))
        {
            // Generic implementation for now
        }

        // GENERIC

        wxFont font;
        wxColour bgColour, fgColour;
        GetColourAndFont(obj->GetAttributes(), bgColour, fgColour, font);
        dc.SetFont(font);

        // If size is defined in the attributes, use that.
        wxSize specifiedSize = GetSpecifiedSize(obj, dc);
        wxSize naturalSize(-1, -1);

        wxString label = type;

        int w, h, maxDescent;
        if (label.IsEmpty())
        {
            // Give it a default size if there's no label
            w = HiDPI::Scale(60, NULL);
            h = dc.GetCharHeight();
            maxDescent = 0;
        }
        else
        {
            dc.GetTextExtent(label, & w, &h, & maxDescent);
        }

        int borderWidth = 1;
        naturalSize.x = w + GetRenderer()->m_paddingLeft + GetRenderer()->m_paddingRight + 2*borderWidth;
        naturalSize.y = h + GetRenderer()->m_paddingTop + GetRenderer()->m_paddingBottom + 2*borderWidth;

        wxSize size(naturalSize);
        if (specifiedSize.x > naturalSize.x)
            size.x = specifiedSize.x;
        if (specifiedSize.y > naturalSize.y)
            size.y = specifiedSize.y;
        return size;
    }
    else if (tag == wxT("select"))
    {
        wxColour bgColour, fgColour;
        wxFont font;
        GetColourAndFont(obj->GetAttributes(), bgColour, fgColour, font);
        dc.SetFont(font);

        wxSize maxSize(10*dc.GetCharWidth(),dc.GetCharHeight());
        wxArrayString options = DataUtilities::StringToArray(obj->GetProperties().GetPropertyString(wxT("List options")), wxT("\n"));
        size_t i;
        for (i = 0; i < options.GetCount(); i++)
        {
            wxString option = options[i];
            wxString label = GetLabelForOption(option);
            wxSize sz = dc.GetTextExtent(label);
            if (sz.x > maxSize.x)
                maxSize.x = sz.x;
            if (sz.y > maxSize.y)
                maxSize.y = sz.y;
        }

        int borderSize = 1;
        int arrowSize = dc.GetCharHeight()/1.8;
        int interItemPadding = HiDPI::Scale(2, NULL);
        wxSize overallSize;
        overallSize.x = maxSize.x + GetRenderer()->m_paddingLeft + GetRenderer()->m_paddingRight + arrowSize + interItemPadding + 2*borderSize;
        overallSize.y = maxSize.y + GetRenderer()->m_paddingTop + GetRenderer()->m_paddingBottom + 2*borderSize;
        return overallSize;
    }
    else if (tag == wxT("meter"))
    {
        // Defaults based on Chrome defaults for meter
        wxSize size = GetSpecifiedSize(obj, dc);
        if (size.x == -1)
            size.x = HiDPI::Scale(80, NULL);
        if (size.y == -1)
            size.y = HiDPI::Scale(16, NULL);
        return size;
    }
    else if (tag == wxT("progress"))
    {
        // Defaults based on Chrome defaults for progress
        wxSize size = GetSpecifiedSize(obj, dc);
        if (size.x == -1)
            size.x = HiDPI::Scale(150, NULL);
        if (size.y == -1)
            size.y = HiDPI::Scale(16, NULL);
        return size;
    }
    else if (tag == wxT("canvas"))
    {
        wxSize attributeSize(-1, -1);
        if (!obj->GetProperties().GetPropertyString(wxT("Canvas width")).IsEmpty())
            attributeSize.x = wxAtoi(obj->GetProperties().GetPropertyString(wxT("Canvas width")));
        if (!obj->GetProperties().GetPropertyString(wxT("Canvas height")).IsEmpty())
            attributeSize.y = wxAtoi(obj->GetProperties().GetPropertyString(wxT("Canvas height")));

        // Assuming attributes override CSS (?)
        wxSize size = GetSpecifiedSize(obj, dc);
        if (attributeSize.x != -1)
            size.x = attributeSize.x;
        if (attributeSize.y != -1)
            size.y = attributeSize.y;

        if (size.x == -1)
            size.x = HiDPI::Scale(100, NULL);
        if (size.y == -1)
            size.y = HiDPI::Scale(100, NULL);
        return size;
    }

    return wxSize(20,20);
}

// Generates HTML for the object
wxString wxRichTextHTMLInputHandler::GenerateHTML(wxRichTextField* obj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler)
{
    wxString html;

    // Generic HTML for tags.

    wxString tag = obj->GetProperties().GetPropertyString(wxT("ActualTag"));
    wxString type = obj->GetProperties().GetPropertyString(wxT("Input type"));
    wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tag);
    if (!descr)
        return html;

    if (descr->GetMinHTMLVersion() > htmlHandler->GetHTMLVersion())
    //if (descr->GetMinEpubVersion() > htmlHandler->GetEpubVersion())
    {
        if (!descr->GetFallbackTag().IsEmpty())
            tag = descr->GetFallbackTag();
        else
            return html;
    }

    wxRichTextProperties properties(obj->GetProperties());
    wxRichTextAttr attr(obj->GetAttributes());
    wxString label = properties.GetPropertyString(wxT("Input label"));

    if (tag == wxT("input"))
    {
        // This is only a dummy property to allow us to add a label to a checkbox or radio button.
        // Do not emit.
        properties.Remove(wxT("Input label"));
        // Attempt to get iBooks to enable the control by default. Doesn't work.
        //properties.SetProperty(wxT("Content editable"), wxT("true"));

        html << GenerateTag(descr, properties, attr, tag, flags, buffer, htmlHandler);
    }
    else if (tag == wxT("meter") || tag == wxT("progress") || tag == wxT("canvas"))
    {
        html << GenerateTag(descr, properties, attr, tag, flags, buffer, htmlHandler);

        if (tag == wxT("canvas"))
        {
            html << wxT("Sorry, canvas is not supported in your ebook reader.");
        }
    }
    else if (tag == wxT("select"))
    {
        wxArrayString options = DataUtilities::StringToArray(obj->GetProperties().GetPropertyString(wxT("List options")), wxT("\n"));
        wxString listSelectionStr = obj->GetProperties().GetPropertyString(wxT("List selection"));

        properties.Remove(wxT("List selection"));
        properties.Remove(wxT("List options"));

        html << GenerateTag(descr, properties, attr, tag, flags, buffer, htmlHandler);

        int listSelection = -1;
        if (!listSelectionStr.IsEmpty())
            listSelection = wxAtoi(listSelectionStr);

        size_t i;
        for (i = 0; i < options.GetCount(); i++)
        {
            wxString option = options[i];

            wxRichTextProperties optionProperties;
            if (ParseParameters(option, optionProperties))
            {
                wxString value = optionProperties.GetPropertyString(wxT("value"));
                wxString label = optionProperties.GetPropertyString(wxT("label"));
                if (label.IsEmpty())
                    label = value;
                DataUtilities::ConvertTextToHTML(label);
                html << wxT("<option");
                if ((int) i == listSelection)
                    html << wxT(" selected=\"selected\"");
                size_t j;
                for (j = 0; j < optionProperties.GetCount(); j++)
                {
                    wxString n = optionProperties[j].GetName();
                    wxString v = optionProperties[j].GetString();
                    DataUtilities::ConvertTextToHTML(v);
                    if (n != wxT("label"))
                    {
                        html << wxT(" ") << n << wxT("=\"") << v << wxT("\"");
                    }
                }
                html << wxT(">");
                html << label;
                html << wxT("</option>");
            }
            else
            {
                DataUtilities::ConvertTextToHTML(option);
                html << wxT("<option value=\"") << option << wxT("\"");
                if ((int) i == listSelection)
                    html << wxT(" selected=\"selected\"");
                html << wxT(">") << option << wxT("</option>");
            }
        }        
    }

    html << wxT("</") << tag << wxT(">");

    if (!label.IsEmpty() && (type == wxT("checkbox") || type == wxT("radio")))
    {
        DataUtilities::ConvertTextToHTML(label);

        wxString id = properties.GetPropertyString(wxT("Id"));
        if (!id.IsEmpty())
            html << wxT("<label for=\"") << id << wxT("\">");
        html << label;
        if (!id.IsEmpty())
            html << wxT("</label>");
    }

    return html;
}

// Gets the label for the a given select option
wxString wxRichTextHTMLInputHandler::GetLabelForOption(const wxString& option)
{
    wxRichTextProperties optionProperties;
    if (ParseParameters(option, optionProperties))
    {
        wxString value = optionProperties.GetPropertyString(wxT("value"));
        wxString label = optionProperties.GetPropertyString(wxT("label"));
        if (label.IsEmpty())
            label = value;
        return label;
    }
    else
        return option;
}

#endif
    // wxUSE_RICHTEXT_INPUT_TAGS

#endif
  // wxHAVE_RICHTEXT2

