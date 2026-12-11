/////////////////////////////////////////////////////////////////////////////
// Name:        pinboardrichtext.h
// Purpose:     Pinboard rich text shape
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-08
// RCS-ID:      $Id: pinboardrichtext.h,v 1.2 2007/09/18 15:34:12 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _PINBOARDRICHTEXT_H_
#define _PINBOARDRICHTEXT_H_

#include "richtextutils/richtextcontainer.h"
#include "pinboard/pinboardshapes.h"

/*!
 * A shape for editing rich text
 */

class wxRichTextPinboardShape: public wxPinboardShape
{
DECLARE_DYNAMIC_CLASS(wxRichTextPinboardShape)
 public:

    wxRichTextPinboardShape();
    wxRichTextPinboardShape(const wxRichTextPinboardShape& shape) { Init(); Copy(shape); }
    ~wxRichTextPinboardShape();

// Operations

    void Init();

    virtual wxPinboardShape* Clone() { return new wxRichTextPinboardShape(*this); }

    // Copy the shape
    void Copy(const wxRichTextPinboardShape& shape);

    // Assign the contents of the given shape to this shape
    virtual void Assign(const wxPinboardShape& shape) { Copy((const wxRichTextPinboardShape&) shape); }

    // Draw the object.
    virtual void Draw(wxDC& dc, wxPinboardData* data, int flags = 0, wxPoint* pt = NULL);

    // Write data
    virtual bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream);

    // Read data at attribute at a time
    virtual bool RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode);

    /// Tool left-clicked
    virtual bool OnLeftClickTool(wxPinboardCtrl* ctrl);

    // Start editing in place
    virtual bool StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data);

    // Finish editing in place
    virtual bool FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit);

    // Save edits during edit-in-place, if we're editing.
    virtual bool SaveDuringEditing(wxPinboardCtrl* ctrl, wxPinboardData* data);

    // Called when the object is resized.
    virtual void OnSize(const wxSize& sz, bool duringSize);

    // Returns text to be copied to the clipboard
    virtual wxString GetClipboardText();

    // Set font
    virtual void SetFont(const wxFont& font);

    // Set text colour
    virtual void SetTextColour(const wxColour& colour);

    // Must derive from this to create a suitable container window
    virtual wxRichTextEditorContainerWindow* CreateContainerWindow(wxWindow* parent, wxRichTextEditorContainerWindow* originalWindow) const;

    /// Override to create a different rich text control
    virtual wxRichTextCtrlEx* CreateRichTextCtrl(wxWindow* parent);

    /// Tool activated (double-click or return when focused)
    virtual bool OnActivateTool(wxPinboardCtrl* ctrl);

    /// Called after caption has been been changed
    virtual void OnCaptionChanged(wxPinboardCtrl* ctrl);

    /// Set the size and position of the edited control
    virtual void SetEditCtrlRect(wxPinboardCtrl* ctrl);

    /// Save the buffer to internal storage
    virtual bool SaveBuffer();

    /// Allows generic querying of buffers
    virtual int GetBufferCount() const { return 1; }

    /// Allows generic querying of buffers
    virtual wxRichTextBuffer* GetBufferPtr(int n) { return & m_buffer; }

// Accessors

    // Returns the buffer (rich representation of text)
    const wxRichTextBuffer& GetBuffer() const { return m_buffer; }
    wxRichTextBuffer& GetBuffer() { return m_buffer; }

    // Sets text
    void SetText(const wxString& text);

    // Returns text
    wxString GetText() const;

    // Sets cached XML text
    void SetXMLText(const wxString& text) { m_xmlText = text; }

    // Returns text
    wxString GetXMLText() const { return m_xmlText; }

    /// Get the automatic styles used in this object
    const wxArrayString& GetAutomaticStyles() const { return m_automaticStyles; }

    /// Set the automatic styles used in this object
    void SetAutomaticStyles(const wxArrayString& styles) { m_automaticStyles = styles; }

    /// Find the automatic styles in this buffer. Assume have distinct names between style types.
    //virtual bool FindAutomaticStyles(wxRichTextBuffer& buffer);

    /// Find the automatic styles
    virtual void PopulateAutomaticStyles();

    /// Get the margin to apply when editing
    virtual bool ApplyBufferMargin(int& margin);

protected:
    wxRichTextBuffer    m_buffer;
    wxString            m_xmlText;
    wxArrayString       m_automaticStyles;

};

/*!
 * A class for editing a shape's content
 */

class wxPinboardTextCtrl: public wxRichTextCtrlEx
{
DECLARE_CLASS(wxPinboardTextCtrl)
public:
    wxPinboardTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value = wxT(""),
       const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxTE_MULTILINE);
    ~wxPinboardTextCtrl();

    void OnChar(wxKeyEvent& event);
    void OnTextUpdated(wxCommandEvent& event);
    void OnUpdatePaste(wxUpdateUIEvent& event);
    void OnKillFocus(wxFocusEvent& event);
    void OnLeftClick(wxMouseEvent& event);
    void OnCharacter(wxRichTextEvent& event);
    void OnReturn(wxRichTextEvent& event);

protected:

DECLARE_EVENT_TABLE()
};

/*
 * The rich text container window that contains the transient rich text editor.
 * This one is aware of font scaling (actually, just an increment, but close
 * enough to scaling).
 */

class wxScalingPinboardRichTextContainerWindow: public wxRichTextEditorContainerWindow
{
 public:

    wxScalingPinboardRichTextContainerWindow(const wxString& toolbarName, wxImageCache* imageCache, wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0);
    ~wxScalingPinboardRichTextContainerWindow();

//// Accessors

    /// Override to get the scaled style sheet
    virtual wxRichTextStyleSheet* GetScaledStyleSheet() const = 0;

    /// Get the data associated with the window
    virtual wxPinboardData* GetData() const;

    virtual wxPinboardCtrl* GetPinboardCtrl() const;

//// Operations

    /// Override to mark the data as modified
    virtual void SetModified(bool modified) = 0;

/// Container implementation

    /// Override to be notified when style sheet changed
    virtual void OnStyleSheetChanged(wxRichTextStyleSheet* sheet);

    // Applies the style sheet to the rich text control's style sheet, scaling the fonts and dimensions
    // in the style sheet and character styles in the buffer.
    // OVERRIDDEN since the behaviour is a bit different from the base function:
    // we're not deducing the font size from the control's base font, and we're
    // using the current font scale stored in the document.
    virtual bool ApplyStyleSheetWithRelativeScaling(wxRichTextStyleSheet* styleSheet, const wxString& WXUNUSED(relativeTo), double dimensionScale);

    /// Override to increase or decrease overall font size (+1, -1), or set its properties (0)
    virtual void OnSetOverallFontProperties(int inc);

    // Make sure we mark the document as modified if the user changes styling
    void OnChangeStyle(wxRichTextEvent& event);

    // Apply style sheet. Needed - overrides standard function.
    virtual bool ApplyStyleSheet(wxRichTextStyleSheet* styleSheet);

    // Apply style sheet to the current rich text control editor, if any. Scale the buffer if fontInc is not zero.
    bool ApplyStyleSheetToCurrentRichTextCtrl(wxRichTextStyleSheet* styleSheet, int fontInc = 0);

    /// Applies font properties to the current rich text control, if any
    bool ApplyFontToCurrentRichTextCtrl(const wxPinboardVisualProperties& visualProperties);

    /// Apply specified settings to all shapes
    bool ApplySettingsToAll(bool applyFont, bool applyBackgroundColour);

    DECLARE_CLASS(wxScalingPinboardRichTextContainerWindow)
    DECLARE_EVENT_TABLE()

protected:

};

/*
 * A helper class to perform scaling.
 */

class wxRichTextScalingHelper: public wxObject
{
 public:

    wxRichTextScalingHelper();
    ~wxRichTextScalingHelper();

//// Accessors

//// Operations

/// Container implementation

    /// Apply specified settings to all shapes
    static bool ApplySettingsToAll(wxPinboardData* data, wxRichTextCtrl* richTextCtrl, wxRichTextStyleSheet* originalSheet, wxRichTextStyleSheet* scaledSheet,
        bool applyFont, bool applyBackgroundColour);

    /// Compute font increment based on the different between the current shape font, and the standard size.
    static int ComputeFontScale(wxPinboardData* data, int standardSize = 12);

    // Applies new style sheet scaling. This is the total increment; we need to take into account
    // current increment.
    static bool ApplyStyleSheetScaling(wxRichTextStyleSheet* originalSheet, wxRichTextStyleSheet* scaledSheet, int oldFontInc, int newFontInc, bool reset = false);

    // Applies font scaling to the given buffer. This is a new (total) increment.
    static bool ApplyBufferScaling(wxRichTextBuffer& buffer, int oldFontInc, int newFontInc);

    // Find the scaling container window containing the rich text control
    static wxScalingPinboardRichTextContainerWindow* FindContainerWindow(wxRichTextCtrl* richTextCtrl);

    // Find the rich text control that's a child of the given window
    static wxRichTextCtrl* FindRichTextCtrl(wxWindow* parent);

    // Prompt for and change the overall font
    static bool ChangeOverallFont(wxPinboardData* data, wxRichTextStyleSheet* originalSheet, wxRichTextStyleSheet* scaledSheet);

protected:

};

#endif
    // _PINBOARDRICHTEXT_H_
