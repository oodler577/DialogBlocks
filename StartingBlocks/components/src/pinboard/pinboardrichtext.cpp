/////////////////////////////////////////////////////////////////////////////
// Name:        pinboardrichtext.cpp
// Purpose:     Pinboard rich text shape
// Author:      Julian Smart
// Modified by:
// Created:     2007-09-08
// RCS-ID:      $Id: pinboardrichtext.cpp,v 1.4 2007/11/27 15:28:11 anthemion Exp $
// Copyright:   (c) Julian Smart and Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/dir.h"
#include "wx/wfstream.h"
#include "wx/sstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/filename.h"
#include "wx/fontdlg.h"
#include "wx/richtext/richtextxml.h"

#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextautoreplace.h"
#include "richtextutils/richtextutils.h"
#include "variantutils/variantutils.h"
#include "uiutils/uiutils.h"
#include "datautils/datautils.h"

#include "pinboard/pinboarddata.h"
#include "pinboard/pinboardctrl.h"
#include "pinboard/pinboardrichtext.h"

/*!
 * A rich text shape
 */

IMPLEMENT_DYNAMIC_CLASS(wxRichTextPinboardShape, wxPinboardShape)

wxRichTextPinboardShape::wxRichTextPinboardShape()
{
    Init();

    m_buffer.Reset();

    // The base attributes must all have default values
    wxTextAttrEx attributes;
    attributes.SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
    attributes.SetTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT));
    attributes.SetAlignment(wxTEXT_ALIGNMENT_LEFT);
    attributes.SetLineSpacing(10);
    attributes.SetParagraphSpacingAfter(10);
    attributes.SetParagraphSpacingBefore(0);
    attributes.SetTextEffects(0);
    attributes.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_STRIKETHROUGH|wxTEXT_ATTR_EFFECT_CAPITALS);

    m_buffer.SetBasicStyle(attributes);
}

void wxRichTextPinboardShape::Init()
{
}

wxRichTextPinboardShape::~wxRichTextPinboardShape()
{
}

void wxRichTextPinboardShape::Copy(const wxRichTextPinboardShape& shape)
{
    wxPinboardShape::Copy(shape);

    m_buffer.Copy(shape.m_buffer);
    m_automaticStyles = shape.m_automaticStyles;

    m_buffer.Invalidate();
#if !defined(wxHAVE_RICHTEXT2) && !wxCHECK_VERSION(2,9,0)
    m_buffer.SetDirty(true);
#endif
}

// Draw the object.
void wxRichTextPinboardShape::Draw(wxDC& dc, wxPinboardData* data, int flags, wxPoint* pt)
{
    if (!IsShown())
        return;

    wxPoint pos = GetPosition();
    if (pt)
        pos = *pt;

    pos.y += GetCaptionHeight();

    int margin = 2;

    wxSize contentSize = GetContentRect(data).GetSize();
    
    wxRect rect(pos, contentSize);
    wxRect rect2(rect);
    rect2.x += margin;
    rect2.y += margin;
    rect2.width -= 2*margin;
    rect2.height -= 2*margin;    

    DrawBackground(dc, data, flags, pt);
    DrawCaption(dc, data, flags, pt);

    wxRect rect3(wxPoint(0, 0), rect2.GetSize());

#if defined(wxHAVE_RICHTEXT2)
    wxRichTextDrawingContext context(& m_buffer);
    if (m_buffer.IsDirty())
#else
    if (m_buffer.GetDirty())
#endif
    {
#if defined(wxHAVE_RICHTEXT2)
        int sizeInc = data->GetCurrentFontScale();
        int baseFontSize = 12;
        double fontScale = double(sizeInc + baseFontSize) / double(baseFontSize);
        m_buffer.SetFontScale(fontScale);
        m_buffer.SetMargins(4); // Hard-wire rather than use document setting - may be too large
        m_buffer.Layout(dc, context, rect3, rect3, wxRICHTEXT_FIXED_WIDTH|wxRICHTEXT_VARIABLE_HEIGHT);
#else
        m_buffer.Layout(dc, rect3, wxRICHTEXT_FIXED_WIDTH|wxRICHTEXT_VARIABLE_HEIGHT);
#endif
#if !defined(wxHAVE_RICHTEXT2)
        m_buffer.SetDirty(false);
#endif
    }

    wxPoint origin = dc.GetDeviceOrigin();
    double scaleX, scaleY;
    dc.GetUserScale(& scaleX, & scaleY);

    dc.SetDeviceOrigin(origin.x + scaleX*(pos.x + margin), origin.y + scaleY*(pos.y + margin));

    dc.SetClippingRegion(wxRect(0, 0, contentSize.x - 2*margin, contentSize.y - 2*margin));

#if defined(wxHAVE_RICHTEXT2)
    wxRichTextSelection sel;
    m_buffer.SetMargins(4); // Hard-wire rather than use document setting - may be too large
    m_buffer.Draw(dc, context, m_buffer.GetOwnRange(), sel, rect3, 0, 0);
#else
    m_buffer.Draw(dc, m_buffer.GetRange(), wxRichTextRange(-2,-2), rect3, 0, 0);
#endif

    dc.DestroyClippingRegion();

    dc.SetDeviceOrigin(origin.x, origin.y);
    
    if (((flags & wxPINBOARD_DRAW_NO_RESIZE_CORNER) == 0) && IsSelected() &&
         (!data->GetPinboardCtrl() || (data->GetPinboardCtrl()->GetEditedShape() != this)))
        DrawResizeCorner(dc, data, flags, pt);
}

// Write data
bool wxRichTextPinboardShape::Write(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxPinboardShape::Write(stream, dataStream);

    wxWriteAttributeValue(wxVariant(GetXMLText(), wxT("shape-content")), stream, dataStream);
    wxWriteAttributeValue(wxVariant(DataUtilities::ArrayToString(m_automaticStyles), wxT("shape-styles-used")), stream, dataStream);

    return true;
}

// Read data at attribute at a time
bool wxRichTextPinboardShape::RecognizeAttribute(const wxVariant& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool fileIsUnicode)
{
    wxString name(attr.GetName());
    if (name == wxT("shape-content"))
    {
        SetXMLText(attr.GetString());
        
        if (!m_xmlText.IsEmpty())
        {
            // Initialize the buffer
            wxRichTextXMLHandler handler;
            
            wxStringInputStream stream(m_xmlText);
            handler.LoadFile(& m_buffer, stream);
            PopulateAutomaticStyles();
            //FindAutomaticStyles(m_buffer);
        }
    }
    else if (name == wxT("shape-styles-used"))
    {
        m_automaticStyles = DataUtilities::StringToArray(attr.GetString());
    }
    else
        return wxPinboardShape::RecognizeAttribute(attr, stream, dataStream, fileIsUnicode);

    return true;
}

// Tool left-clicked
bool wxRichTextPinboardShape::OnLeftClickTool(wxPinboardCtrl* ctrl)
{
    return StartEditing(ctrl, ctrl->GetData());
}

// Start editing in place
bool wxRichTextPinboardShape::StartEditing(wxPinboardCtrl* ctrl, wxPinboardData* data)
{
    wxWindow* existingEditor = ctrl->GetEditInPlaceCtrl();
    wxRichTextEditorContainerWindow* containerWindow = wxDynamicCast(existingEditor, wxRichTextEditorContainerWindow);
    if (existingEditor && !containerWindow)
    {
        delete existingEditor;
        existingEditor = NULL;
    }

    // If container window is non-NULL, CreateContainerWindow will simply reinitialise some pointers.
    containerWindow = CreateContainerWindow(ctrl, containerWindow);
    wxRichTextCtrlEx* textCtrl = wxDynamicCast(containerWindow->GetRichTextCtrl(), wxRichTextCtrlEx);

    if (ctrl->GetScaleFactor() == 1.0)
        containerWindow->SetContentBorderStyle(wxEDITOR_STYLE_NO_BORDER);
    else
        containerWindow->SetContentBorderStyle(wxEDITOR_STYLE_THIN_CONTAINER_BORDER);

    if (!textCtrl)
    {
        textCtrl = CreateRichTextCtrl(containerWindow);
        containerWindow->SetRichTextCtrl(textCtrl);
        textCtrl->Show(false);
    }

    textCtrl->SetEditable(!ctrl->IsReadOnly());

#ifdef wxHAVE_RICHTEXT2
    // Clear the font table so we create fonts at a particular scale.
    textCtrl->GetBuffer().GetFontTable().Clear();
#endif
    textCtrl->SetIgnoreUpdate(true);
    textCtrl->SetBackgroundColour(GetBackgroundColour());
    textCtrl->SetForegroundColour(GetTextColour());
#ifdef wxHAVE_RICHTEXT2
    textCtrl->SetScale(ctrl->GetScaleFactor());
#endif

    textCtrl->ClearAll();

    m_buffer.SetStyleSheet(textCtrl->GetStyleSheet());
#ifdef wxHAVE_RICHTEXT2
    int margin = 4;
    ApplyBufferMargin(margin); // Specifies a margin for editing the buffer. Override default in ApplyBufferMargin
    m_buffer.SetMargins(margin);
    if (m_buffer.GetOwnRange().GetLength() == 1)
#else
    if (m_buffer.GetRange().GetLength() == 1)
#endif
    {
        wxRichTextAttr defaultStyle;
        defaultStyle.SetParagraphStyleName(wxT("Normal"));
#ifdef wxHAVE_RICHTEXT2
        m_buffer.SetStyle(m_buffer.GetOwnRange(), defaultStyle, wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY);
#else
        m_buffer.SetStyle(m_buffer.GetRange(), defaultStyle, wxRICHTEXT_SETSTYLE_PARAGRAPHS_ONLY);
#endif
    }

    ctrl->SetEditInPlaceCtrl(containerWindow);
    ctrl->SetEditedShape(this);

    SetEditCtrlRect(ctrl);

    if (m_buffer.GetChildren().GetCount() > 0)
        textCtrl->GetBuffer().Copy(m_buffer);

    // Adding line 22/5/9
    // Just scales the control's style sheet, not the buffer (which should already maintain the correct scaling)
    containerWindow->ApplyStyleSheetWithRelativeScaling(containerWindow->GetStyleSheetToEdit(), wxEmptyString, 1.0);

    int sizeInc = data->GetCurrentFontScale();
    int baseFontSize = 12;
    double fontScale = 1.0;
    if (sizeInc != 0)
        fontScale = double(sizeInc + baseFontSize) / double(baseFontSize);

    textCtrl->GetBuffer().SetFontScale(fontScale);

#if !defined(wxHAVE_RICHTEXT2)
    textCtrl->GetBuffer().SetDirty(true);
#endif
    textCtrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);

    textCtrl->DiscardEdits();

    containerWindow->Show(true);
    containerWindow->SetRichTextCtrl(textCtrl);
    containerWindow->SetEditorEnabled(true);
    containerWindow->PositionWindows();

    textCtrl->Show(true);
    textCtrl->SetFocus();
    textCtrl->MoveCaret(-1);

    textCtrl->SetIgnoreUpdate(false);

    wxRichTextAttr defaultStyle;
    defaultStyle.SetParagraphStyleName(wxT("Normal"));
    textCtrl->SetDefaultStyle(defaultStyle);

    if (containerWindow)
    {
        containerWindow->SetRichTextCtrl(textCtrl);
        containerWindow->SetEditorEnabled(true);
    }

    if (containerWindow)
        containerWindow->UpdateStyleCombo(textCtrl->GetStyleSheet());

    return true;
}

// Finish editing in place
bool wxRichTextPinboardShape::FinishEditing(wxPinboardCtrl* ctrl, wxPinboardData* data, bool cancelEdit)
{
    wxWindow* existingEditor = ctrl->GetEditInPlaceCtrl();
    wxRichTextEditorContainerWindow* containerWindow = wxDynamicCast(existingEditor, wxRichTextEditorContainerWindow);
    wxRichTextCtrlEx* textCtrl = NULL;

    if (containerWindow)
        textCtrl = wxDynamicCast(containerWindow->GetRichTextCtrl(), wxRichTextCtrlEx);

    wxASSERT(textCtrl != NULL);

    m_buffer.SetStyleSheet(NULL);

    // Probably done below via SaveBuffer(), but keep to be on the safe side
    // in case not always done.
    PopulateAutomaticStyles();

    containerWindow->UpdateStyleCombo(NULL);

    // containerWindow->SetRichTextCtrl(NULL);
    containerWindow->SetEditorEnabled(false);

    if (textCtrl)
    {
#if defined(wxHAVE_RICHTEXT2)
        // Must reset the focus object or it may be wrong next time if it was not
        // the top-level buffer.
        textCtrl->SetFocusObject(NULL);
#endif

        if (!cancelEdit && textCtrl->IsModified() && textCtrl->IsEditable())
        {
            wxPinboardShape* oldShape = this->Clone();

            m_buffer.Copy(textCtrl->GetBuffer());

            // Remove invisible markers, if any
#if defined(wxHAVE_RICHTEXT2)
            if (m_buffer.GetProperties().HasProperty(wxT("HasMarkers")))
            {
                RichTextUtilities::DeleteMarkers(m_buffer);
                m_buffer.GetProperties().Remove(wxT("HasMarkers"));
                m_buffer.UpdateRanges();
                wxRichTextDrawingContext context(& m_buffer);
                context.EnableVirtualAttributes(false);
                m_buffer.Defragment(context);
            }
#endif

#if !defined(wxHAVE_RICHTEXT2)
            m_buffer.SetDirty(true);
#endif
            m_buffer.Invalidate();

            SaveBuffer();

            wxString cmdName(wxPinboardCtrl::GetCommandName(wxTRANSLATE("Edit"), false, wxTRANSLATE("Edit Note")));
            wxPinboardCommand* cmd = new wxPinboardCommand(cmdName, data, NULL, true /* ignore first time */);
            
            // oldShape is passed in where new shape would normally be, but it's OK because
            // we're ignoring the first Do().
            cmd->AddState(new wxPinboardCommandState(cmdName, wxPINBOARD_CMD_CHANGE_CONTENT, oldShape, this));
            
            data->GetCommandProcessor()->Submit(cmd);
        }

        containerWindow->Show(false);
        textCtrl->Show(false);
        ctrl->wxWindow::SetFocus();
    }

    // Do even if we failed to find a text control, just in case.
    ctrl->SetEditedShape(NULL);

    return true;
}

// Get the margin to apply
bool wxRichTextPinboardShape::ApplyBufferMargin(int& margin)
{
    margin = 4;
    return true;
}

// Save edits during edit-in-place, if we're editing.
bool wxRichTextPinboardShape::SaveDuringEditing(wxPinboardCtrl* ctrl, wxPinboardData* data)
{
    wxRichTextEditorContainerWindow* containerWindow = wxDynamicCast(ctrl->GetEditInPlaceCtrl(), wxRichTextEditorContainerWindow);
    if (containerWindow && containerWindow->GetRichTextCtrl())
    {
        if (containerWindow->GetRichTextCtrl()->IsModified())
        {
            wxPinboardShape* oldShape = this->Clone();

            m_buffer.Copy(containerWindow->GetRichTextCtrl()->GetBuffer());
            m_buffer.Invalidate();

            SaveBuffer();

            containerWindow->GetRichTextCtrl()->SetModified(false);

            wxString cmdName(wxPinboardCtrl::GetCommandName(wxTRANSLATE("Edit"), false, wxTRANSLATE("Edit Note")));
            wxPinboardCommand* cmd = new wxPinboardCommand(cmdName, data, NULL, true /* ignore first time */);
            
            // oldShape is passed in where new shape would normally be, but it's OK because
            // we're ignoring the first Do().
            cmd->AddState(new wxPinboardCommandState(cmdName, wxPINBOARD_CMD_CHANGE_CONTENT, oldShape, this));
            
            data->GetCommandProcessor()->Submit(cmd);
        }
    }
    return true;
}

// Save the buffer to XML string
bool wxRichTextPinboardShape::SaveBuffer()
{
    wxRichTextXMLHandler handler;
    m_xmlText = wxEmptyString;
    
    wxStringOutputStream stream(& m_xmlText);
    handler.SaveFile(& m_buffer, stream);    

    return true;
}

// Called when the object is resized.
void wxRichTextPinboardShape::OnSize(const wxSize& sz, bool WXUNUSED(duringSize))
{
#if !defined(wxHAVE_RICHTEXT2)
    m_buffer.SetDirty(true);
#endif
    m_buffer.Invalidate();
}

/// Set the size and position of the edited control
void wxRichTextPinboardShape::SetEditCtrlRect(wxPinboardCtrl* ctrl)
{
    wxWindow* existingEditor = ctrl->GetEditInPlaceCtrl();
    wxRichTextEditorContainerWindow* containerWindow = wxDynamicCast(existingEditor, wxRichTextEditorContainerWindow);
    wxRichTextCtrlEx* textCtrl = NULL;
    
    if (containerWindow)
        textCtrl = wxDynamicCast(containerWindow->GetRichTextCtrl(), wxRichTextCtrlEx);
    
    if (textCtrl)
    {
        wxRect rect = GetContentRect(ctrl->GetData());
        rect.SetPosition(ctrl->GetScaledPoint(rect.GetPosition()) + ctrl->GetOrigin());

        // Only try to put the text control inside the shape if we're not zoomed.
        // If we're zoomed, then we simply position the control over the shape.
        if (ctrl->GetScaleFactor() == 1.0)
        {
            int margin = 2;
            rect.x += margin;
            rect.y += margin;
            rect.width -= 2*margin;
            rect.height -= 2*margin;
        }
        
        wxPoint viewStart = ctrl->GetCurrentPixelScrollPosition();
        rect.x -= viewStart.x;
        rect.y -= viewStart.y;
        rect.SetSize(ctrl->GetScaledSize(rect.GetSize()));
        
        containerWindow->SetSize(rect);
    }
}

/// Called after caption has been been changed
void wxRichTextPinboardShape::OnCaptionChanged(wxPinboardCtrl* ctrl)
{
    wxPinboardShape::OnCaptionChanged(ctrl);

    if (ctrl->GetEditedShape() == this)
    {
        SetEditCtrlRect(ctrl);
    }
}

#if 0
// Find the automatic styles in this buffer. Assume have distinct names between style types.
bool wxRichTextPinboardShape::FindAutomaticStyles(wxRichTextBuffer& buffer)
{
    m_automaticStyles.Clear();
    RichTextUtilities::FindAutomaticStyles(buffer, m_automaticStyles, m_automaticStyles, m_automaticStyles);
    return true;
}
#endif

// Find the automatic styles
void wxRichTextPinboardShape::PopulateAutomaticStyles()
{
    m_automaticStyles.Clear();
    RichTextUtilities::FindAutomaticStyles(m_buffer, m_automaticStyles, m_automaticStyles, m_automaticStyles);
}

// Sets text
void wxRichTextPinboardShape::SetText(const wxString& text)
{
    wxRichTextPlainTextHandler handler;
    wxStringInputStream stream(text);

    handler.LoadFile(& m_buffer, stream);
}

// Returns text
wxString wxRichTextPinboardShape::GetText() const
{
    return m_buffer.GetText();
}

// Returns text to be copied to the clipboard
wxString wxRichTextPinboardShape::GetClipboardText()
{
    return GetText();
}

/// Set font
void wxRichTextPinboardShape::SetFont(const wxFont& font)
{
    wxPinboardShape::SetFont(font);

    wxString facename = font.GetFaceName();
    //wxLogDebug(wxT("Setting font %s in pinboard shape"),facename.c_str());
    //wxLogDebug(wxT("Setting font size %d in pinboard shape"),font.GetPointSize());

    // The base attributes must all have default values
    wxRichTextAttr attributes(m_buffer.GetBasicStyle());
    attributes.SetFont(font);
    attributes.SetTextColour(m_buffer.GetBasicStyle().GetTextColour());
    attributes.SetAlignment(m_buffer.GetBasicStyle().GetAlignment());
    attributes.SetLineSpacing(m_buffer.GetBasicStyle().GetLineSpacing());
    attributes.SetParagraphSpacingAfter(m_buffer.GetBasicStyle().GetParagraphSpacingAfter());
    attributes.SetParagraphSpacingBefore(m_buffer.GetBasicStyle().GetParagraphSpacingBefore());
    attributes.SetTextEffects(m_buffer.GetBasicStyle().GetTextEffects());
    attributes.SetTextEffectFlags(m_buffer.GetBasicStyle().GetTextEffectFlags());

    m_buffer.SetBasicStyle(attributes);

#if !defined(wxHAVE_RICHTEXT2)
    m_buffer.SetDirty(true);
#endif
    m_buffer.Invalidate();
}

// Set text colour
void wxRichTextPinboardShape::SetTextColour(const wxColour& colour)
{
    wxPinboardShape::SetTextColour(colour);

    // The base attributes must all have default values
    wxRichTextAttr attributes(m_buffer.GetBasicStyle());
    attributes.SetFont(GetFont());
    attributes.SetTextColour(colour);
    attributes.SetAlignment(m_buffer.GetBasicStyle().GetAlignment());
    attributes.SetLineSpacing(m_buffer.GetBasicStyle().GetLineSpacing());
    attributes.SetParagraphSpacingAfter(m_buffer.GetBasicStyle().GetParagraphSpacingAfter());
    attributes.SetParagraphSpacingBefore(m_buffer.GetBasicStyle().GetParagraphSpacingBefore());
    attributes.SetTextEffects(m_buffer.GetBasicStyle().GetTextEffects());
    attributes.SetTextEffectFlags(m_buffer.GetBasicStyle().GetTextEffectFlags());

    m_buffer.SetBasicStyle(attributes);

#if !defined(wxHAVE_RICHTEXT2)
    m_buffer.SetDirty(true);
#endif
    m_buffer.Invalidate();
}

// Must derive from this to create a suitable container window
wxRichTextEditorContainerWindow* wxRichTextPinboardShape::CreateContainerWindow(wxWindow* parent, wxRichTextEditorContainerWindow* originalWindow) const
{
    // TODO
    wxASSERT(false);
    return NULL;
#if 0
    // Shouldn't really implement this here, but for compatibility,
    // assume pinboard
    joPinboardWindow* pinboardWindow = wxDynamicCast(parent->GetParent(), joPinboardWindow);
    if (pinboardWindow)
    {
        if (!originalWindow)
        {
            // TODO
            wxASSERT(false);
            // originalWindow = new joPinboardRichTextContainerWindow(pinboardWindow, parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxNO_BORDER);
        }
    }
    else
    {
        wxASSERT(false);
    }

    // must update these in case toolbar was recreated in the meantime
    originalWindow->SetToolBar(pinboardWindow->GetToolBar());
    originalWindow->SetStyleComboCtrl(pinboardWindow->GetStyleComboCtrl());
    originalWindow->SetPointSizeComboBox(pinboardWindow->GetPointSizeComboBox());
    originalWindow->SetFaceNameComboBox(pinboardWindow->GetFaceNameComboBox());
    originalWindow->SetFullSize(true);

    return originalWindow;
#endif
}

// Override to create a different rich text control
wxRichTextCtrlEx* wxRichTextPinboardShape::CreateRichTextCtrl(wxWindow* parent)
{
    wxRichTextCtrlEx* textCtrl = new wxPinboardTextCtrl(parent, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE);
    return textCtrl;
}

/// Tool activated (double-click or return when focused)
bool wxRichTextPinboardShape::OnActivateTool(wxPinboardCtrl* ctrl)
{
    return ctrl->StartEditing(this);
}

/*
 * wxPinboardTextCtrl
 */

IMPLEMENT_CLASS(wxPinboardTextCtrl, wxRichTextCtrlEx)

BEGIN_EVENT_TABLE(wxPinboardTextCtrl, wxRichTextCtrlEx)
    EVT_KEY_DOWN(wxPinboardTextCtrl::OnChar)
    EVT_TEXT(-1, wxPinboardTextCtrl::OnTextUpdated)
    EVT_KILL_FOCUS(wxPinboardTextCtrl::OnKillFocus)
    EVT_UPDATE_UI(wxID_PASTE, wxPinboardTextCtrl::OnUpdatePaste)
    EVT_LEFT_DOWN(wxPinboardTextCtrl::OnLeftClick)
    EVT_RICHTEXT_CHARACTER(wxID_ANY, wxPinboardTextCtrl::OnCharacter)
    EVT_RICHTEXT_RETURN(wxID_ANY, wxPinboardTextCtrl::OnReturn)
END_EVENT_TABLE()

wxPinboardTextCtrl::wxPinboardTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxRichTextCtrlEx(parent, id, value, pos, size, style)
{
    wxWindow* p = parent;
    while (p && !p->IsKindOf(CLASSINFO(wxPinboardCtrl)))
        p = p->GetParent();

    wxPinboardCtrl* ctrl = wxDynamicCast(p, wxPinboardCtrl);
    if (ctrl && ctrl->GetData())
        SetFont(ctrl->GetData()->GetVisualProperties().m_shapeFont);

    //SetFont(wxGetApp().GetSettings().GetPinboardVisualProperties().m_shapeFont);
    SetStyleSheet(new wxRichTextStyleSheet());
    SetDefaultParagraphStyle(wxT("Normal"));
}

wxPinboardTextCtrl::~wxPinboardTextCtrl()
{
    delete GetStyleSheet();
    SetStyleSheet(NULL);
}

void wxPinboardTextCtrl::OnChar(wxKeyEvent& event)
{
    wxPinboardCtrl* pinboardCtrl = wxDynamicCast(GetParent()->GetParent(), wxPinboardCtrl);
    if (!pinboardCtrl || !IsShown())
    {
        event.Skip();
        return;
    }

    if (event.GetKeyCode() == WXK_ESCAPE && pinboardCtrl->GetEditedShape())
    {
        pinboardCtrl->FinishEditing(pinboardCtrl->GetEditedShape());
        pinboardCtrl->wxWindow::SetFocus();
        return;
    }

    event.Skip();
}

void wxPinboardTextCtrl::OnCharacter(wxRichTextEvent& event)
{
    if (event.GetId() != GetId())
    {
        event.Skip();
        return;
    }

    if (wxRichTextAutoReplaceDatabase::Get())
        wxRichTextAutoReplaceDatabase::Get()->ApplyAutoReplace(this, event.GetPosition(), event.GetCharacter());
}

void wxPinboardTextCtrl::OnReturn(wxRichTextEvent& event)
{
    if (event.GetId() != GetId())
    {
        event.Skip();
        return;
    }

    if (wxRichTextAutoReplaceDatabase::Get())
        wxRichTextAutoReplaceDatabase::Get()->ApplyAutoReplace(this, event.GetPosition(), 10);
}

void wxPinboardTextCtrl::OnLeftClick(wxMouseEvent& event)
{
    SetFocus();
    event.Skip();
}

void wxPinboardTextCtrl::OnTextUpdated(wxCommandEvent& event)
{
    if (GetId() != event.GetId())
    {
        event.Skip();
        return;
    }

    wxPinboardCtrl* pinboardCtrl = wxDynamicCast(GetParent()->GetParent(),wxPinboardCtrl);
    if (pinboardCtrl && !GetIgnoreUpdate())
    {
        pinboardCtrl->GetData()->SetModified(true);
        pinboardCtrl->GetData()->OnDataModified();
    }

    event.Skip();
}

void wxPinboardTextCtrl::OnKillFocus(wxFocusEvent& event)
{
    // Essential to make wxRichTextCtrl caret work
    event.Skip();

    // Can't do this, because showing a formatting dialog would kill the focus.

#if 0
    wxPinboardCtrl* pinboardCtrl = wxDynamicCast(GetParent()->GetParent(),wxPinboardCtrl);
    if (pinboardCtrl && pinboardCtrl->GetEditedShape())
    {
        pinboardCtrl->FinishEditing(pinboardCtrl->GetEditedShape());
    }
#endif
}

void wxPinboardTextCtrl::OnUpdatePaste(wxUpdateUIEvent& event)
{
#ifdef __WXGTK__
    // Workaround a problem with IsSupported on wxGTK
    event.Enable(true);
#else
    event.Enable(CanPaste());
#endif
}

/*
 * wxScalingPinboardRichTextContainerWindow implementation
 */

IMPLEMENT_CLASS(wxScalingPinboardRichTextContainerWindow, wxRichTextEditorContainerWindow)

BEGIN_EVENT_TABLE(wxScalingPinboardRichTextContainerWindow, wxRichTextEditorContainerWindow)
    EVT_RICHTEXT_STYLE_CHANGED(wxID_ANY, wxScalingPinboardRichTextContainerWindow::OnChangeStyle)
END_EVENT_TABLE()

wxScalingPinboardRichTextContainerWindow::wxScalingPinboardRichTextContainerWindow(const wxString& toolbarName, wxImageCache* imageCache, wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, const long style):
  wxRichTextEditorContainerWindow(toolbarName, imageCache, parent, id, pos, size, style|wxEDITOR_EXTRA_STYLE_RULE_UNDER_TOOLBAR_ALWAYS)
{
}

wxScalingPinboardRichTextContainerWindow::~wxScalingPinboardRichTextContainerWindow()
{
}

/// Get the data associated with the window
wxPinboardData* wxScalingPinboardRichTextContainerWindow::GetData() const
{
    wxPinboardCtrl* ctrl = GetPinboardCtrl();
    if (ctrl)
        return ctrl->GetData();
    else
        return NULL;    
}

wxPinboardCtrl* wxScalingPinboardRichTextContainerWindow::GetPinboardCtrl() const
{
    wxWindow* p = (wxWindow*) this;
    while (p && !p->IsKindOf(CLASSINFO(wxPinboardCtrl)))
        p = p->GetParent();
    return wxDynamicCast(p, wxPinboardCtrl);
}


/// Override to be notified when style sheet changed
void wxScalingPinboardRichTextContainerWindow::OnStyleSheetChanged(wxRichTextStyleSheet* sheet)
{
    wxPinboardData* data = GetData();
    if (data)
    {
        SetModified(true);
        
        wxRichTextStyleSheet* scaledSheet = GetScaledStyleSheet();
        wxRichTextStyleSheet* originalSheet = GetStyleSheetToEdit();

        wxRichTextScalingHelper::ApplyStyleSheetScaling(originalSheet, scaledSheet, 0, data->GetCurrentFontScale(), true /* reset */);
        
        ApplyStyleSheet(sheet);
    }
}

// Overrides standard function
bool wxScalingPinboardRichTextContainerWindow::ApplyStyleSheet(wxRichTextStyleSheet* styleSheet)
{
    // Apply the changed style sheet to all text shapes

    wxPinboardData* data = GetData();
    if (data)
    {
        data->ApplyStyleSheetToShapes(GetScaledStyleSheet());
        ApplyStyleSheetToCurrentRichTextCtrl(styleSheet);
        
        GetPinboardCtrl()->Refresh();
    }

    return true;
}

// Applies the style sheet to the rich text control's style sheet, scaling the fonts and dimensions
// in the style sheet and character styles in the buffer.
// OVERRIDDEN since the behaviour is a bit different from the base function:
// we're not deducing the font size from the control's base font, and we're
// using the current font scale stored in the document.
bool wxScalingPinboardRichTextContainerWindow::ApplyStyleSheetWithRelativeScaling(wxRichTextStyleSheet* styleSheet, const wxString& relativeTo, double dimensionScale)
{
    int sizeInc = 0;
    wxPinboardData* data = GetData();
    if (data)
    {
        sizeInc = data->GetCurrentFontScale();
        
        wxRichTextCtrl* richTextCtrl = GetRichTextCtrl();
        
        // There needs to be a style sheet associated with the rich text control
        // to receive possibly scaled styles.
        wxASSERT( richTextCtrl && richTextCtrl->GetStyleSheet() );
        
        if (richTextCtrl && richTextCtrl->GetStyleSheet())
        {
#ifdef wxHAVE_RICHTEXT2
            int baseFontSize = 12; // richTextCtrl->GetFont().GetPointSize();
            double fontScale = double(sizeInc + baseFontSize) / double(baseFontSize);
            richTextCtrl->SetFontScale(fontScale);
#else
            SetFontSizeIncrement(sizeInc);
#endif
        
            // Replace the styles with the given report styles
            (*(richTextCtrl->GetStyleSheet())) = (*styleSheet);
            
            // Do any extra style processing specific to the window
            ApplyExtraStyleProcessing(richTextCtrl->GetStyleSheet());
            
#ifndef wxHAVE_RICHTEXT2
            if (sizeInc != 0)
                ScaleStyleSheet(richTextCtrl->GetStyleSheet(), dimensionScale, sizeInc);
#endif
            
            // Apply the changed style sheet to the content
            richTextCtrl->BeginSuppressUndo();
            richTextCtrl->Freeze();
            
            wxAutomaticStylesHelper helper(richTextCtrl);
            helper.ApplyStyleSheet(richTextCtrl->GetStyleSheet());
            
            richTextCtrl->GetBuffer().Invalidate();
            
            richTextCtrl->Thaw();
            richTextCtrl->EndSuppressUndo();
            
            // Update the style combo, and any other style UI
            UpdateStyleUI(styleSheet);

            return true;
        }
    }

    return false;
}

/// Override to increase or decrease overall font size (+1, -1), or set its properties (0)
void wxScalingPinboardRichTextContainerWindow::OnSetOverallFontProperties(int inc)
{
    wxPinboardData* data = GetData();
    if (data)
    {
        wxFont font = data->GetVisualProperties().GetShapeFont();
        if (!font.IsOk())
            return;
        
        if (inc == 0)
        {
            wxFontData fontData;
            fontData.SetInitialFont(font);
            fontData.SetColour(data->GetVisualProperties().GetShapeColour());
            
            wxFontDialog dialog(wxGetTopLevelParent(this), fontData);
            dialog.SetTitle(_("Choose an overall font"));
            if (dialog.ShowModal() == wxID_OK)
            {
                fontData = dialog.GetFontData();
                font = dialog.GetFontData().GetChosenFont();
                data->GetVisualProperties().SetShapeColour(fontData.GetColour());
            }
            else
                return;
        }
        else
        {
            font.SetPointSize(font.GetPointSize() + inc);
        }
        
        data->GetVisualProperties().SetShapeFont(font);

        wxRichTextCtrl* richTextCtrl = wxRichTextScalingHelper::FindRichTextCtrl(GetPinboardCtrl());
        
        // Set font for current control, and update all other shapes
        wxRichTextScalingHelper::ApplySettingsToAll(data, richTextCtrl, GetStyleSheetToEdit(), GetScaledStyleSheet(), true /* font */, false /* background colour */);

        SetModified(true);
        
        GetPinboardCtrl()->Refresh();
        GetPinboardCtrl()->DoInitialLayout();
    }
}

bool wxScalingPinboardRichTextContainerWindow::ApplyStyleSheetToCurrentRichTextCtrl(wxRichTextStyleSheet* styleSheet, int fontInc)
{
    wxRichTextCtrl* richTextCtrl = GetRichTextCtrl();

    if (!richTextCtrl)
        return false;

    if (richTextCtrl->GetStyleSheet())
    {
        double dimensionScale = 1.0;
        ApplyStyleSheetWithRelativeScaling(styleSheet, wxEmptyString, /* wxT("Normal"), */ dimensionScale);
    }

    if (fontInc != 0)
    {
#if !defined(wxHAVE_RICHTEXT2)
        richTextCtrl->GetBuffer().SetDirty(true);
#endif
        richTextCtrl->GetBuffer().Invalidate();
    }

    richTextCtrl->Refresh();

    return true;
}

bool wxScalingPinboardRichTextContainerWindow::ApplyFontToCurrentRichTextCtrl(const wxPinboardVisualProperties& visualProperties)
{
    wxRichTextCtrl* richTextCtrl = GetRichTextCtrl();

    if (!richTextCtrl)
        return false;

    wxTextAttrEx attributes(richTextCtrl->GetBasicStyle());
    attributes.SetFont(visualProperties.GetShapeFont());
    attributes.SetTextColour(visualProperties.GetShapeColour());

    richTextCtrl->SetBasicStyle(attributes);

#if !defined(wxHAVE_RICHTEXT2)
    richTextCtrl->GetBuffer().SetDirty(true);
#endif
    richTextCtrl->GetBuffer().Invalidate();
    richTextCtrl->Refresh();

    return true;
}

// Make sure we mark the document as modified if the user changes styling
void wxScalingPinboardRichTextContainerWindow::OnChangeStyle(wxRichTextEvent& event)
{
    SetModified(true);
}

// Applies font scaling to the given buffer. This is a new (total) increment.
bool wxRichTextScalingHelper::ApplyBufferScaling(wxRichTextBuffer& buffer, int oldFontInc, int newFontInc)
{
    int fontInc = newFontInc - oldFontInc;
    if (fontInc != 0)
    {
        // Assume no-op, as it used to be.
        //wxRichTextEditorContainerWindow::ScaleBuffer(buffer, fontInc);

#if !defined(wxHAVE_RICHTEXT2)
        buffer.SetDirty(true);
#endif
        buffer.Invalidate();
    }
    
    return true;
}

// Apply specified settings to all shapes
bool wxRichTextScalingHelper::ApplySettingsToAll(wxPinboardData* data, wxRichTextCtrl* richTextCtrl,
                                                 wxRichTextStyleSheet* originalSheet, wxRichTextStyleSheet* scaledSheet,
                                                 bool applyFont, bool applyBackgroundColour)
{
    wxScalingPinboardRichTextContainerWindow* containerWindow = FindContainerWindow(richTextCtrl);

    if (data)
    {
        int oldFontInc = data->GetCurrentFontScale();
        int newFontInc = oldFontInc;
        if (applyFont)
        {
            newFontInc = ComputeFontScale(data);
            
            if (newFontInc != oldFontInc)
            {
                data->SetCurrentFontScale(newFontInc);

                ApplyStyleSheetScaling(originalSheet, scaledSheet, oldFontInc, newFontInc);

                if (containerWindow)
                    containerWindow->ApplyStyleSheetToCurrentRichTextCtrl(originalSheet, newFontInc - oldFontInc);
            }

            if (containerWindow)
                containerWindow->ApplyFontToCurrentRichTextCtrl(data->GetVisualProperties());
        }
        
        // Calls SetCurrentFontScale
        data->ApplySettingsToShapes(applyFont, applyBackgroundColour, oldFontInc, newFontInc, scaledSheet);

        if (containerWindow)
            containerWindow->SetFontSizeIncrement(data->GetCurrentFontScale());

        if (data->GetPinboardCtrl())
            data->GetPinboardCtrl()->Refresh();
    }

    return true;
}

// Compute font increment based on the different between the current shape font, and the standard size.
int wxRichTextScalingHelper::ComputeFontScale(wxPinboardData* data, int standardSize)
{
    if (data)
    {
        int fontInc = data->GetVisualProperties().GetShapeFont().GetPointSize() - standardSize;
        return fontInc;
    }
    else
        return 0;
}

// Applies new style sheet scaling. This is the total increment; we need to take into account
// current increment.
bool wxRichTextScalingHelper::ApplyStyleSheetScaling(wxRichTextStyleSheet* originalSheet, wxRichTextStyleSheet* scaledSheet, int oldFontInc, int newFontInc, bool reset)
{
    if (scaledSheet && originalSheet)
    {
        if (reset)
            (* scaledSheet) = (* originalSheet);
        int fontInc = newFontInc - oldFontInc;
        if (fontInc != 0)
            wxRichTextEditorContainerWindow::ScaleStyleSheet(scaledSheet, 1.0, fontInc);

        return true;
    }
    else
        return false;    
}

wxScalingPinboardRichTextContainerWindow* wxRichTextScalingHelper::FindContainerWindow(wxRichTextCtrl* richTextCtrl)
{
    if (richTextCtrl)
    {
        wxWindow* p = richTextCtrl->GetParent();
        while (p)
        {
            wxScalingPinboardRichTextContainerWindow* container = wxDynamicCast(p, wxScalingPinboardRichTextContainerWindow);
            if (container)
                return container;
            p = p->GetParent();
        }
    }
    return NULL;
}

// Find the rich text control that's a child of the given window
wxRichTextCtrl* wxRichTextScalingHelper::FindRichTextCtrl(wxWindow* parent)
{
    if (!parent)
        return NULL;

    wxRichTextCtrl* richTextCtrl = wxDynamicCast(UIUtilities::FindDescendantOfClass(parent, CLASSINFO(wxRichTextCtrl)), wxRichTextCtrlEx);
    return richTextCtrl;
}

// Prompt for and change the overall font
bool wxRichTextScalingHelper::ChangeOverallFont(wxPinboardData* data, wxRichTextStyleSheet* originalSheet, wxRichTextStyleSheet* scaledSheet)
{
    wxFont font = data->GetVisualProperties().GetShapeFont();
    if (!font.IsOk())
        return false;

    wxFontData fontData;
    fontData.SetInitialFont(font);
    fontData.SetColour(data->GetVisualProperties().GetShapeColour());
    
    wxFontDialog dialog(wxGetTopLevelParent(data->GetPinboardCtrl()), fontData);
    dialog.SetTitle(_("Choose an overall font"));
    if (dialog.ShowModal() == wxID_OK)
    {
        fontData = dialog.GetFontData();
        font = dialog.GetFontData().GetChosenFont();
        data->GetVisualProperties().SetShapeColour(fontData.GetColour());
    }
    else
        return false;

    data->GetVisualProperties().SetShapeFont(font);

    wxRichTextCtrl* richTextCtrl = FindRichTextCtrl(data->GetPinboardCtrl());

    // Set font for current control, and update all other shapes
    ApplySettingsToAll(data, richTextCtrl, originalSheet, scaledSheet, true /* font */, false /* background colour */);
        
    if (data->GetPinboardCtrl())
    {
        data->GetPinboardCtrl()->Refresh();
        data->GetPinboardCtrl()->DoInitialLayout();
    }

    return true;
}

