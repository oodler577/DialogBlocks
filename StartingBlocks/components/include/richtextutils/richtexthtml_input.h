/////////////////////////////////////////////////////////////////////////////
// Name:        wx/richtext/richtexthtml_input.h
// Purpose:     Input control rendering: button, text field etc.
// Author:      Julian Smart
// Modified by:
// Created:     2014-01-27
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_RICHTEXTHTML_INPUT_H_
#define _WX_RICHTEXTHTML_INPUT_H_

/*!
 * Includes
 */

#include "wx/dynarray.h"
#include "wx/richtext/richtextbuffer.h"
#include "richtextutils/richtextspecial.h"

class wxOutputStream;
class wxDataOutputStream;
class wxInputStream;
class wxDataInputStream;
class wxRichTextHTMLInputObjectHandler;
class wxRichTextHTMLInputObjectRenderer;
class wxRichTextHTMLAdvHandler;

WX_DEFINE_ARRAY_PTR(wxRichTextHTMLInputObjectHandler*, wxRichTextHTMLInputObjectHandlerPtrArray);

/*
  @class wxRichTextHTMLInputObjectHandler
 
  Handles aspects of drawing and responding to an object that represents an input field
  such as a button, text control, and so on.
 */

class wxRichTextHTMLInputObjectHandler: public wxObject
{
public:
    wxRichTextHTMLInputObjectHandler() { Init(); }
    ~wxRichTextHTMLInputObjectHandler() { }

    void Init();
    
    /// Can this handler handle the given type of input object?
    virtual bool CanHandle(const wxString& objectType) const = 0;

    /// Draw the item, within the given range.
    virtual bool Draw(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style) = 0;

    /// Gets the size of the field, given the label, font size, and so on.
    virtual wxSize GetSize(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style) const = 0;

    /// Generates HTML for the object
    virtual wxString GenerateHTML(wxRichTextField* obj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler);

    const wxFont& GetFont() const { return m_font; }
    void SetFont(const wxFont& font) { m_font = font; }

    /// Helper for GenerateHTML
    static wxString GenerateTag(wxRichTextHTMLTagDescription* descr, const wxRichTextProperties& properties, const wxRichTextAttr& attr, const wxString& tag, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler);

    /// Helper for getting visual attributes
    void GetColourAndFont(const wxRichTextAttr& attr, wxColour& bgColour, wxColour& fgColour, wxFont& font) const;

    /// Helper for getting any specified size in pixels from the object attributes
    static wxSize GetSpecifiedSize(wxRichTextObject* obj, wxDC& dc);

    /// Parses parameters in a string, for e.g. option string values.
    static bool ParseParameters(const wxString& entryValue, wxRichTextProperties& properties);
    
// Handler access functions

    static void AddHandler(wxRichTextHTMLInputObjectHandler* handler) { sm_handlers.Add(handler); }
    static wxRichTextHTMLInputObjectHandler* FindHandler(const wxString& objectType);
    static wxRichTextHTMLInputObjectHandlerPtrArray& GetHandlers() { return sm_handlers; }
    static void ClearHandlers();

// Renderer functions

    static wxRichTextHTMLInputObjectRenderer* GetRenderer() { return sm_renderer; }
    static void SetRenderer(wxRichTextHTMLInputObjectRenderer* renderer);

public:

    static wxRichTextHTMLInputObjectHandlerPtrArray     sm_handlers;
    static wxRichTextHTMLInputObjectRenderer*           sm_renderer;

// Defaults for objects of this type

    wxFont  m_font;

};

/*
  @class wxRichTextHTMLInputObjectRenderer
 
  Implements common drawing functions.
 */

class wxRichTextHTMLInputObjectRenderer: public wxObject
{
public:
    enum { Mode_Normal = 0x00, Mode_Selected = 0x01 };

    wxRichTextHTMLInputObjectRenderer() { Init(); }
    ~wxRichTextHTMLInputObjectRenderer();

    void Init();
    
    // Draw a button face
    virtual bool DrawButtonFace(wxDC& dc, const wxRect& rect, const wxColour& bgColour, int flags);

    // Draw a button
    virtual bool DrawButton(const wxString& label, wxDC& dc, const wxRect& rect, const wxColour& bgColour, const wxColour& textColour, const wxFont& font, int flags);

    // Draw a text area
    virtual bool DrawTextArea(const wxString& label, wxDC& dc, const wxRect& rect, const wxColour& bgColour, const wxColour& textColour, const wxFont& font, int flags);

    // fill the rectangle with a brush of given colour (must be valid)
    void DrawSolidRect(wxDC& dc, const wxColour& col, const wxRect& rect);

    // all the functions in this section adjust the rect parameter to
    // correspond to the interiour of the drawn area

        // draw complete rectangle
    void DrawRect(wxDC& dc, wxRect *rect, const wxPen& pen);

        // draw the rectange using the first pen for the left and top sides
        // and the second one for the bottom and right ones
    void DrawShadedRect(wxDC& dc, wxRect *rect,
                        const wxPen& pen1, const wxPen& pen2);

        // border drawing routines, may be overridden in the derived class
    virtual void DrawRaisedBorder(wxDC& dc, wxRect *rect);
    virtual void DrawSunkenBorder(wxDC& dc, wxRect *rect);

    wxPen m_penBlack,
          m_penDarkGrey,
          m_penLightGrey,
          m_penHighlight;

    int m_paddingLeft, m_paddingTop, m_paddingRight, m_paddingBottom;
};

/*
  @class wxRichTextHTMLButtonHandler
 
  Draws a button.
 */

class wxRichTextHTMLButtonHandler: public wxRichTextHTMLInputObjectHandler
{
public:
    wxRichTextHTMLButtonHandler() { Init(); }
    ~wxRichTextHTMLButtonHandler() { }

    void Init();
    
    /// Can this handler handle the given type of input object?
    virtual bool CanHandle(const wxString& objectType) const { return objectType == wxT("button"); }

    /// Draw the item, within the given range.
    virtual bool Draw(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style);

    /// Gets the size of the field, given the label, font size, and so on.
    virtual wxSize GetSize(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style) const;

    /// Generates HTML for the object
    virtual wxString GenerateHTML(wxRichTextField* obj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler);

    /// Helper for Draw
    static bool DoDraw(const wxRichTextHTMLInputObjectHandler* handler,  wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style);

    /// Helper for GetSize
    static wxSize DoGetSize(const wxRichTextHTMLInputObjectHandler* handler, wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style);
public:
};

/*
  @class wxRichTextHTMLTextAreaHandler
 
  Draws a text area.
 */

class wxRichTextHTMLTextAreaHandler: public wxRichTextHTMLInputObjectHandler
{
public:
    wxRichTextHTMLTextAreaHandler() { Init(); }
    ~wxRichTextHTMLTextAreaHandler() { }

    void Init();
    
    /// Can this handler handle the given type of input object?
    virtual bool CanHandle(const wxString& objectType) const { return objectType == wxT("textarea"); }

    /// Draw the item, within the given range.
    virtual bool Draw(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style);

    /// Gets the size of the field, given the label, font size, and so on.
    virtual wxSize GetSize(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style) const;

    /// Generates HTML for the object
    virtual wxString GenerateHTML(wxRichTextField* obj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler);
    
    /// Helper for Draw
    static bool DoDraw(const wxRichTextHTMLInputObjectHandler* handler,  wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style);

   /// Helper for GetSize
    static wxSize DoGetSize(const wxRichTextHTMLInputObjectHandler* handler, wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style);
public:
};

/*
  @class wxRichTextHTMLInputHandler
 
  Draws an input tag field.
 */

class wxRichTextHTMLInputHandler: public wxRichTextHTMLInputObjectHandler
{
public:
    wxRichTextHTMLInputHandler() { Init(); }
    ~wxRichTextHTMLInputHandler() { }

    void Init();

    void InitArtOnDemand();

    /// Can this handler handle the given type of input object?
    virtual bool CanHandle(const wxString& objectType) const;

    /// Draw the item, within the given range.
    virtual bool Draw(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style);

    /// Gets the size of the field, given the label, font size, and so on.
    virtual wxSize GetSize(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style) const;

    /// Generates HTML for the object
    virtual wxString GenerateHTML(wxRichTextField* obj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler);

    /// Gets the label for the a given select option
    static wxString GetLabelForOption(const wxString& option);
public:
    wxBitmap m_checkBoxUnchecked;
    wxBitmap m_checkBoxChecked;
    wxBitmap m_radioButtonUnchecked;
    wxBitmap m_radioButtonChecked;
    bool m_initialised;
};

#endif
    // _WX_RICHTEXTHTML_INPUT_H_
