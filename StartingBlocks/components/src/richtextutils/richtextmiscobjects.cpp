/////////////////////////////////////////////////////////////////////////////
// Name:        richtextindexmiscobjects.cpp
// Purpose:     Various special objects for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2010-09-11
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/datstrm.h"
#include "wx/richtext/richtextstyles.h"

#include "variantutils/variantutils.h"
#include "richtextutils/richtextmiscobjects.h"
#include "richtextutils/bitmaps/bookmark16x16.xpm"
#include "richtextutils/bitmaps/hrule400x16.xpm"
#include "richtextutils/bitmaps/nonbreakingspace.xpm"
#include "richtextutils/bitmaps/nonbreakinghyphen.xpm"
#include "richtextutils/bitmaps/wordjoiner.xpm"
#include "richtextutils/richtextbookmarkdialog.h"
#include "richtextutils/richtexthruledialog.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtexthtml_adv.h"

#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtextssml.h"
#endif
#include "richtextutils/richtextodt.h"
#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtextodtimport.h"
#endif

#include "datautils/datautils.h"

// Note: the colour for highlighting inline bookmarks (defined in the URL) is initialised in
// joJutohApp::AddStandardHighlightItems in Jutoh.
// The colour for this object is specified by GetDefaultColour() in richtextmiscobjects.h.

IMPLEMENT_CLASS(wxRichTextBookmarkObjectTemplate, wxRichTextSpecialObjectTemplate)

void wxRichTextBookmarkObjectTemplate::Copy(const wxRichTextBookmarkObjectTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextBookmarkObjectTemplate::Init()
{
    SetBitmap(wxBitmap(bookmark16x16_xpm));

    AddProperty(wxT("URL"), wxEmptyString, _("The bookmark."));

    SetName(wxT("bookmark"));
#if 1
    SetDisplayName(wxTRANSLATE("Bookmark object"));
#else
    SetDisplayName(wxTRANSLATE("Bookmark"));
#endif
    SetDescription(_("A bookmark that spans no content."));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), _("bookmark"), GetBitmap());
#endif
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextBookmarkObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!obj.IsValid())
        return false;

    wxRichTextURLParser urlParser(obj.GetProperty(wxT("URL")));
    wxString bookmark = urlParser.GetBookmark();

    wxRichTextBookmarkDialog dialog(wxGetTopLevelParent(ctrl));
    dialog.SetBookmark(bookmark);

    int ans = dialog.ShowModal();

    if (ctrl && !ctrl->IsEditable())
        return false;

    if (ans == wxID_OK)
    {
        urlParser.SetBookmark(dialog.GetBookmark());
        wxRichTextSpecialObject obj2(obj);
        obj2.SetProperty(wxT("URL"), urlParser.CreateContainerURL());
        UpdateFieldLabels(obj2);

        if (obj2.IsNew())
        {
            // New, so insert
            return InsertSpecialObject(ctrl, sel, obj2);
        }
        else
        {
#ifdef wxHAVE_RICHTEXT2
            wxRichTextProperties properties;
            obj2.TransferTo(properties);
            ctrl->SetProperties(sel, properties, wxRICHTEXT_SETPROPERTIES_CHARACTERS_ONLY|wxRICHTEXT_SETPROPERTIES_WITH_UNDO);
#else
            wxString url2 = obj2.CreateURL();
            if (url2.IsEmpty())
                return false;
            
            // Assume that the range is correct
            wxRichTextAttr attr;
            attr.SetURL(url2);
            
            ctrl->SetStyleEx(sel, attr);
#endif
            return true;
        }
    }
    else if (ans == wxRichTextBookmarkDialog::ID_EDITBOOKMARK_REMOVE)
    {
        ctrl->Remove(sel.GetStart(), sel.GetEnd());
        return true;
    }
    else
        return false;

    return true;
}

#if wxUSE_RICHTEXT_FIELDS
void wxRichTextBookmarkObjectTemplate::UpdateFieldLabels(wxRichTextSpecialObject& obj)
{
    wxRichTextURLParser urlParser(obj.GetProperty(wxT("URL")));
    wxString bookmark = urlParser.GetBookmark();
    obj.SetProperty(wxT("FieldValueLabel"), bookmark);
}
#endif

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextBookmarkObjectTemplate::GetParseBehaviour(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) const
{
    // For an index entry, there is no bracketed text following the object.
    // Also, ignore the image object since it's just a placeholder.
    return Parse_NoBracketedContent|Parse_IgnoreObject;
}

// Generate HTML at the start of the object
wxString wxRichTextBookmarkObjectTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextHTMLAdvHandler* htmlHandler) const
{
    wxString html;
    wxRichTextURLParser urlParser(obj.GetProperty(wxT("URL")));
    wxString bookmark = urlParser.GetBookmark();
    if (bookmark.IsEmpty())
        bookmark = wxT("unknown_bookmark");

    wxMakeBookmarkValid(bookmark);

    if (htmlHandler->GetParagraphBookmarks().Index(bookmark) == wxNOT_FOUND)
    {
        htmlHandler->GetParagraphBookmarks().Add(bookmark);

        wxString idName;
        if (flags & Code_XHTML)
            idName = wxT("id");
        else
            idName = wxT("name");

        // Mobipocket bookmarks specified at start of paragraph
        // if ((flags & Code_MobipocketOptimizations) == 0)
        {
            html << wxT("<a ") << idName << wxT("=\"") << bookmark << wxT("\"></a>");
        }
    }

    return html;
}

// Generate HTML at the end of the object
wxString wxRichTextBookmarkObjectTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate ODT at the start of the object
// TODO: do we also want to support bookmarks that span a range?
// May need to pass a range to this function so we can determine
// what we need to do.

wxString wxRichTextBookmarkObjectTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextODTHandler* odtHandler) const
{
    wxString str;

    wxRichTextURLParser urlParser(obj.GetProperty(wxT("URL")));
    wxString bookmark = urlParser.GetBookmark();
    if (odtHandler->m_currentBookmarkName != bookmark)
    {
        bookmark = wxRichTextBufferManipulation::TextToXHTML(bookmark);

        str << wxT("<text:bookmark text:name=\"") << bookmark << wxT("\"/>");
    }

    return str;
}

// Generate ODT at the end of the object
wxString wxRichTextBookmarkObjectTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate SSML at the start of the object
wxString wxRichTextBookmarkObjectTemplate::GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const
{
    wxString text;
#ifdef wxHAVE_RICHTEXT2
    wxRichTextURLParser urlParser(obj.GetProperty(wxT("URL")));
    wxString bookmark = urlParser.GetBookmark();
    if (bookmark.IsEmpty())
        bookmark = wxT("unknown_bookmark");

    wxMakeBookmarkValid(bookmark);

    if (ssmlHandler->GetParagraphBookmarks().Index(bookmark) == wxNOT_FOUND)
    {
        ssmlHandler->GetParagraphBookmarks().Add(bookmark);

        if (ssmlHandler->GetSpeechFormat() == wxRichTextSSMLHandler::Format_SSML)
        {
            text << wxT("<mark name=\"") << bookmark << wxT("\"/>");
        }
        else if (ssmlHandler->GetSpeechFormat() == wxRichTextSSMLHandler::Format_SAPI)
        {
            text << wxT("<bookmark mark=\"") << bookmark << wxT("\"/>");
        }
    }
#endif
    return text;
}

// Get bookmarks defined by this object, if any
bool wxRichTextBookmarkObjectTemplate::GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const
{
    wxRichTextURLParser urlParser(obj.GetProperty(wxT("URL")));
    wxString bookmark = urlParser.GetBookmark();
    if (!bookmark.IsEmpty())
    {
        bookmarks.Add(bookmark);
        return true;
    }
    else
        return false;
}

// Convenience function: create an image object containing bookmark
wxRichTextObject* wxRichTextBookmarkObjectTemplate::AppendBookmark(wxRichTextSpecialObjectTemplates* templates, wxRichTextCompositeObject* richTextObject, const wxString& bookmark)
{
    wxRichTextSpecialObjectTemplate* templ = templates->FindObjectTemplate(wxT("bookmark"));
    wxASSERT(templ);
    if (templ)
    {
        wxRichTextSpecialObject obj(templ);
        wxASSERT(obj.IsValid());
        
        if (!obj.IsValid())
            return NULL;

        obj.SetProperty(wxT("URL"), wxT("bookmark:") + bookmark);

        return templ->AppendImage(richTextObject, obj);
    }
    return NULL;
}

// Convenience function: create an image object containing bookmark
wxRichTextObject* wxRichTextBookmarkObjectTemplate::InsertBookmark(wxRichTextSpecialObjectTemplates* templates, wxRichTextCompositeObject* richTextObject, const wxString& bookmark, wxRichTextObject* inFrontOf)
{
    wxRichTextSpecialObjectTemplate* templ = templates->FindObjectTemplate(wxT("bookmark"));
    wxASSERT(templ);
    if (templ)
    {
        wxRichTextSpecialObject obj(templ);
        wxASSERT(obj.IsValid());
        
        if (!obj.IsValid())
            return NULL;

        obj.SetProperty(wxT("URL"), wxT("bookmark:") + bookmark);

        return templ->InsertImage(richTextObject, obj, inFrontOf);
    }
    return NULL;
}


IMPLEMENT_CLASS(wxRichTextHRuleObjectTemplate, wxRichTextSpecialObjectTemplate)

void wxRichTextHRuleObjectTemplate::Copy(const wxRichTextHRuleObjectTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextHRuleObjectTemplate::Init()
{
    SetBitmap(wxBitmap(hrule400x16_xpm));

    AddProperty(wxT("Width"), wxT("100%"), _("The rule width in percentage, cm, in or px."));
    AddProperty(wxT("Height"), wxT(""), _("The rule thickness in cm, in or px."));
    AddProperty(wxT("Alignment"), wxT("0"), _("The alignment - Left, Centre or Right."));
    AddProperty(wxT("Style"), wxT("2"), _("The rule style."));
    //AddProperty(wxT("BorderWidth"), wxT("0"), _("The border width."));
    AddProperty(wxT("BoxHeight"), wxT(""), _("The rule box height in cm, in or px."));
    AddProperty(wxT("Colour"), wxT(""), _("The rule border colour."));
    AddProperty(wxT("BackgroundColour"), wxT(""), _("The rule background colour."));
    AddProperty(wxT("CustomCSS"), wxT(""), _("Custom CSS."));

    SetName(wxT("hrule"));
    SetDisplayName(wxTRANSLATE("Horizontal rule"));
    SetDescription(_("A horizontal rule."));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), _("rule"), GetBitmap());
#endif
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextHRuleObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!obj.IsValid())
        return false;

    wxRichTextHRuleInfo info(obj);

    wxRichTextHRuleDialog dialog(wxGetTopLevelParent(ctrl));
    dialog.SetInfo(info);

    int ans = dialog.ShowModal();
    if (ans == wxID_OK && (!ctrl || ctrl->IsEditable()))
    {
        wxRichTextSpecialObject obj2(obj);
        dialog.GetInfo().CopyTo(obj2);
        UpdateFieldLabels(obj2);

        if (obj2.IsNew())
        {
            // New, so insert
            return InsertSpecialObject(ctrl, sel, obj2);
        }
        else
        {
#ifdef wxHAVE_RICHTEXT2
            wxRichTextProperties properties;
            obj2.TransferTo(properties);
            ctrl->SetProperties(sel, properties, wxRICHTEXT_SETPROPERTIES_CHARACTERS_ONLY|wxRICHTEXT_SETPROPERTIES_WITH_UNDO);
            // TODO: reset old-style URL properties
#else
            wxString url2 = obj2.CreateURL();
            if (url2.IsEmpty())
                return false;
            
            // Assume that the range is correct
            wxRichTextAttr attr;
            attr.SetURL(url2);
            
            ctrl->SetStyleEx(sel, attr);
#endif
            return true;
        }
    }
    else
        return false;

    return true;
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextHRuleObjectTemplate::GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const
{
    // For a horizontal rule, there is no bracketed text following the object.
    // Also, ignore the image object since it's just a placeholder.
    int parseFlags = Parse_NoBracketedContent|Parse_IgnoreObject;

    if ((flags & Format_HTML) || (flags & Format_ODT))
        parseFlags |= Parse_NoParagraph;

#if 0
    // Provide a paragraph containing an image for now in ODT
    if (flags & Format_ODT)
        parseFlags |= Parse_ProvideBuffer;
#endif

    // Try to move hr in front of or after paragraph.
    if (richObj && !RichTextUtilities::GetPreviousNonEmptySibling(richObj))
        parseFlags |= wxRichTextSpecialObjectTemplate::Parse_PhaseOneOnly;
    else
        parseFlags |= wxRichTextSpecialObjectTemplate::Parse_PhaseThreeOnly;

    return parseFlags;
}

// Generate HTML at the start of the object
wxString wxRichTextHRuleObjectTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextHTMLAdvHandler* htmlHandler) const
{
    wxString html;
    if (htmlHandler && htmlHandler->IsDTB())
        return html;

    int alignment = wxAtoi(obj.GetProperty(wxT("Alignment")));
    int style = wxAtoi(obj.GetProperty(wxT("Style")));
    wxString widthStr = obj.GetProperty(wxT("Width"));
    wxString borderWidthStr = obj.GetProperty(wxT("Height"));
    wxString boxHeightStr = obj.GetProperty(wxT("BoxHeight"));
    wxString colour = obj.GetProperty(wxT("Colour"));
    wxString backgroundColour = obj.GetProperty(wxT("BackgroundColour"));
    wxString url = obj.GetProperty(wxT("URL"));
    wxString customCSS = wxRichTextHexToString(obj.GetProperty(wxT("CustomCSS")));
    wxString customClass = obj.GetProperty(wxT("Class"));

    if (!colour.IsEmpty() && colour[0] != wxT('#'))
        colour = wxT("#") + colour;
    if (!backgroundColour.IsEmpty() && backgroundColour[0] != wxT('#'))
        backgroundColour = wxT("#") + backgroundColour;

    if (flags & Code_XHTML)
    {
        html << wxT("<hr");

        if (!url.IsEmpty())
        {
            wxRichTextURLParser urlParser(url);
            
            //if (urlParser.HasBookmark() /* && (flags & wxRichTextSpecialObjectTemplate::Code_Mobipocket) == 0 */)
            if (urlParser.HasBookmark())
            {
                wxString bookmark = urlParser.GetBookmark();
                wxMakeBookmarkValid(bookmark);
                if (!htmlHandler || (htmlHandler && htmlHandler->HasFlags(wxRICHTEXT_HANDLER_XHTML) && !htmlHandler->HasFlags(wxRICHTEXT_HANDLER_ANCHOR_BEFORE_PARAGRAPH) && htmlHandler->GetParagraphBookmarks().Index(bookmark) == wxNOT_FOUND))
                {
                    html << wxT(" id=\"") << bookmark << wxT("\"");

                    if (htmlHandler)
                        htmlHandler->GetParagraphBookmarks().Add(bookmark);
                }
            }
        }

        wxString htmlStyle;

        if (!customCSS.IsEmpty())
        {
            htmlStyle = customCSS;
        }
        else
        {
            if (alignment == wxRichTextHRuleInfo::Alignment_Centre)
            {
#if 0
                wxString value, dim;
                if (wxRichTextHTMLAdvHandler::SplitValueUnits(widthStr, value, dim))
                {
                    if (value.Find(wxT('.')) != wxNOT_FOUND)
                    {
                        float v = wxAtof(value);
                    }
                    else
                    {
                    }
                }
                else
                    htmlStyle << wxT(" text-align:center;");
#endif
#if 1
                // TODO: no effect on ADE, so make margin-left half the left over amount
                // if width expressed in percentages.
                if (widthStr.Find(wxT("%")) != wxNOT_FOUND)
                {
                    // ADE in Epub 3 mode requires margin-right or centre alignment doesn't work properly.
                    int remaining = (100 - wxAtoi(widthStr))/2;
                    htmlStyle << wxString::Format(wxT(" margin-left:%d%%; margin-right:%d%%;"), remaining, remaining);
                }
                else
                    htmlStyle << wxT(" text-align:center;");
#endif
            }
            else if (alignment == wxRichTextHRuleInfo::Alignment_Right)
                htmlStyle << wxT(" text-align:right;margin-right:0;"); // cross-browser support
            else
                htmlStyle << wxT(" text-align:left;margin-left:0;");

            if (!widthStr.IsEmpty())
                htmlStyle << wxT(" width:") << widthStr << wxT(";");
            if (!boxHeightStr.IsEmpty())
                htmlStyle << wxT(" height:") << boxHeightStr << wxT(";");
            if (!colour.IsEmpty())
                htmlStyle << wxT(" border-color:") << colour << wxT(";");
            if (!backgroundColour.IsEmpty() /* && !boxHeightStr.IsEmpty() */)
                htmlStyle << wxT(" background-color:") << backgroundColour << wxT(";");

            // Possible styles: dotted, dashed, solid, double, groove, outset, double, ridge, inset

            /*
            NEW: say we now have

            0: Solid
            1: Shaded
            2: Default (don't specify the style)
            3: No border (previously solid, meaning no border, only background)
            4: Dotted
            5: Dashed
            6: Double
            7: Groove
            8: Ridge
            9: Inset
           10: Outset

            */

            wxString borderStyle;
            if (style == wxRichTextHRuleInfo::Style_SolidBorder)
                borderStyle = wxT("solid");
            else if (style == wxRichTextHRuleInfo::Style_Shaded)
                borderStyle = wxT("shaded");
            else if (style == wxRichTextHRuleInfo::Style_DottedBorder)
                borderStyle = wxT("dotted");
            else if (style == wxRichTextHRuleInfo::Style_DashedBorder)
                borderStyle = wxT("dashed");
            else if (style == wxRichTextHRuleInfo::Style_DoubleBorder)
                borderStyle = wxT("double");
            else if (style == wxRichTextHRuleInfo::Style_GrooveBorder)
                borderStyle = wxT("groove");
            else if (style == wxRichTextHRuleInfo::Style_RidgeBorder)
                borderStyle = wxT("ridge");
            else if (style == wxRichTextHRuleInfo::Style_InsetBorder)
                borderStyle = wxT("inset");
            else if (style == wxRichTextHRuleInfo::Style_OutsetBorder)
                borderStyle = wxT("outset");

            if (style == wxRichTextHRuleInfo::Style_NoBorder)
            {
                htmlStyle << wxT(" border-width:0;");
            }
            else
            {
                if (!borderWidthStr.IsEmpty())
                {
                    if (boxHeightStr.IsEmpty())
                        // Assumem that only the top border is of interest; zero the others.
                        htmlStyle << wxT(" border-width:") << borderWidthStr << wxT(" 0 0 0;");
                    else
                        // Assume all borders will be the same
                        htmlStyle << wxT(" border-width:") << borderWidthStr << wxT(";");
                }
                if (!borderStyle.IsEmpty())
                    htmlStyle << wxT(" border-style:") << borderStyle << wxT(";");
            }
        }

        htmlStyle.Trim(true);
        htmlStyle.Trim(false);

        if (!customClass.IsEmpty())
            html << wxT(" class=\"") << customClass << wxT("\"");

        html << wxT(" style=\"") << htmlStyle << wxT("\"");
        
#ifdef wxHAVE_RICHTEXT2
        // Write epub:type and more
        html << htmlHandler->WriteAdditionalAttributes(richObj);
#endif

        html << wxT("/>\n");
    }
    else
    {

        html << wxT("<hr");

        if (alignment == wxRichTextHRuleInfo::Alignment_Centre)
            html << wxT(" align=center");
        else if (alignment == wxRichTextHRuleInfo::Alignment_Right)
            html << wxT(" align=right");
        else
            html << wxT(" align=left");

        if (style != wxRichTextHRuleInfo::Style_NoBorder && style != wxRichTextHRuleInfo::Style_Shaded)
            html << wxT(" noshade=\"noshade\"");

        // TODO: convert width dimensions to pixels
        if (widthStr.Find(wxT("%")) != wxNOT_FOUND)
            html << wxT(" width=") << widthStr;
        // TODO: convert height dimensions to pixels

        html << wxT(">\n");
    }
    return html;
}

// Generate HTML at the end of the object
wxString wxRichTextHRuleObjectTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate ODT at the start of the object
// TODO: do we also want to support bookmarks that span a range?
// May need to pass a range to this function so we can determine
// what we need to do.

wxString wxRichTextHRuleObjectTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* WXUNUSED(odtHandler)) const
{
    wxString str;
    return str;
#if 0
#if 0
    str << wxT("<text:p text:style-name=\"Normal\">\n------------------------------------\n</text:p>\n");
#endif
    if (buffer)
    {
        //int alignment = wxAtoi(obj.GetProperty(wxT("Alignment")));
        int style = wxAtoi(obj.GetProperty(wxT("Style")));
        wxString widthStr = obj.GetProperty(wxT("Width"));
        wxString heightStr = obj.GetProperty(wxT("Height"));
        wxString colour = obj.GetProperty(wxT("Colour"));
        if (!colour.IsEmpty() && colour[0] != wxT('#'))
            colour = wxT("#") + colour;

        wxRichTextParagraph* newPara = new wxRichTextParagraph;

        wxString paraStyle = wxT("Normal");
        if (style == wxRichTextHRuleInfo::Alignment_Centre)
            paraStyle = wxT("Centre");

        newPara->GetAttributes().SetParagraphStyleName(paraStyle);

        int width = 400;
        int height = 2;

        // Very rough conversion
        if (widthStr.Find(wxT("px")) != wxNOT_FOUND)
            width = wxAtoi(widthStr);
        else if (widthStr.Find(wxT("cm")) != wxNOT_FOUND)
            width = 50 * wxAtoi(widthStr);
        else if (widthStr.Find(wxT("mm")) != wxNOT_FOUND)
            width = 5 * wxAtoi(widthStr);
        else if (widthStr.Find(wxT("%")) != wxNOT_FOUND)
            width = 6 * wxAtoi(widthStr); // say the width is 600 pixels

        if (heightStr.Find(wxT("px")) != wxNOT_FOUND)
            height = wxAtoi(heightStr);
        else if (heightStr.Find(wxT("cm")) != wxNOT_FOUND)
            height = 50 * wxAtoi(heightStr);
        else if (heightStr.Find(wxT("mm")) != wxNOT_FOUND)
            height = 5 * wxAtoi(heightStr);

        // TODO: could create this more elaborately. In fact we could make
        // it a generic function so we can use it for e.g. Mobipocket.
        // (Actually not worth it now that KF8 is more capable).
        // TODO: take into account border colour, border size, various
        // border styles.
        wxBitmap bitmap(width, height);
        {
            wxColour col(colour);
            wxMemoryDC memDC;
            memDC.SelectObject(bitmap);
            memDC.SetBackground(wxBrush(col));
            memDC.Clear();
            memDC.SelectObject(wxNullBitmap);
        }

        wxImage image(bitmap.ConvertToImage());

        wxRichTextImage* imageObject = new wxRichTextImage(image);
        newPara->AppendChild(imageObject);

        buffer->AppendChild(newPara);
    }
    return str;
#endif
}

// Generate ODT at the end of the object
wxString wxRichTextHRuleObjectTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Expand this object when preprocessing, inserting and deleting objects as necessary
bool wxRichTextHRuleObjectTemplate::Expand(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags)
{
    if (flags & Format_ODT)
    {
        //int alignment = wxAtoi(obj.GetProperty(wxT("Alignment")));
        int style = wxAtoi(obj.GetProperty(wxT("Style")));
        wxString widthStr = obj.GetProperty(wxT("Width"));
        wxString heightStr = obj.GetProperty(wxT("Height"));
        wxString colour = obj.GetProperty(wxT("Colour"));
        if (!colour.IsEmpty() && colour[0] != wxT('#'))
            colour = wxT("#") + colour;

        wxRichTextParagraph* newPara = new wxRichTextParagraph;

        wxString paraStyle = wxT("Normal");
        if (style == wxRichTextHRuleInfo::Alignment_Centre)
            paraStyle = wxT("Centre");

        newPara->GetAttributes().SetParagraphStyleName(paraStyle);

        int width = 400;
        int height = 2;

        // Very rough conversion
        if (widthStr.Find(wxT("px")) != wxNOT_FOUND)
            width = wxAtoi(widthStr);
        else if (widthStr.Find(wxT("cm")) != wxNOT_FOUND)
            width = 50 * wxAtoi(widthStr);
        else if (widthStr.Find(wxT("mm")) != wxNOT_FOUND)
            width = 5 * wxAtoi(widthStr);
        else if (widthStr.Find(wxT("%")) != wxNOT_FOUND)
            width = 6 * wxAtoi(widthStr); // say the width is 600 pixels

        if (heightStr.Find(wxT("px")) != wxNOT_FOUND)
            height = wxAtoi(heightStr);
        else if (heightStr.Find(wxT("cm")) != wxNOT_FOUND)
            height = 50 * wxAtoi(heightStr);
        else if (heightStr.Find(wxT("mm")) != wxNOT_FOUND)
            height = 5 * wxAtoi(heightStr);

        // TODO: could create this more elaborately. In fact we could make
        // it a generic function so we can use it for e.g. Mobipocket.
        // (Actually not worth it now that KF8 is more capable).
        // TODO: take into account border colour, border size, various
        // border styles.
        wxBitmap bitmap(width, height);
        {
            wxColour col(colour);
            wxMemoryDC memDC;
            memDC.SelectObject(bitmap);
            memDC.SetBackground(wxBrush(col));
            memDC.Clear();
            memDC.SelectObject(wxNullBitmap);
        }

        wxImage image(bitmap.ConvertToImage());

        wxRichTextParagraph* parent = wxDynamicCast(richObj->GetParent(), wxRichTextParagraph);
        if (parent)
        {
            wxRichTextImage* imageObject = new wxRichTextImage(image);
#ifdef wxHAVE_RICHTEXT2
            if (widthStr.Find(wxT("%")) != wxNOT_FOUND)
            {
                imageObject->GetAttributes().GetTextBoxAttr().GetSize().SetWidth(wxAtoi(widthStr), wxTEXT_ATTR_UNITS_PERCENTAGE);
                if (!heightStr.IsEmpty())
                {
                    wxTextAttrDimension dim = wxRichTextODTImportHandler::ParseRichTextDimension(heightStr);
                    if (dim.IsValid())
                        imageObject->GetAttributes().GetTextBoxAttr().GetSize().GetHeight() = dim;
                }
            }
#endif
            // If not in a paragraph on its own, insert a break.
            if (!RichTextUtilities::EffectivelyEmpty(parent, richObj))
            {
                wxString br;
                br << wxRichTextLineBreakChar;
                parent->InsertChild(new wxRichTextPlainText(br), richObj);
            }

            parent->InsertChild(imageObject, richObj);
        }

        return true;        
    }
    else
        return false;
}

// Get bookmarks defined by this object, if any
bool wxRichTextHRuleObjectTemplate::GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const
{
    wxRichTextURLParser urlParser(obj.GetProperty(wxT("URL")));
    wxString bookmark = urlParser.GetBookmark();
    if (!bookmark.IsEmpty())
    {
        bookmarks.Add(bookmark);
        return true;
    }
    else
        return false;
}

// Convenience function: create an image object containing hrule
bool wxRichTextHRuleObjectTemplate::AppendHRule(wxRichTextSpecialObjectTemplates* templates, wxRichTextCompositeObject* richTextObject, const wxRichTextHRuleInfo& info)
{
    wxRichTextSpecialObjectTemplate* templ = templates->FindObjectTemplate(wxT("hrule"));
    wxASSERT(templ);
    if (templ)
    {
        wxRichTextSpecialObject obj(templ);
        wxASSERT(obj.IsValid());

        if (!obj.IsValid())
            return false;

        info.CopyTo(obj);
        templ->UpdateFieldLabels(obj);
        
        return (templ->AppendImage(richTextObject, obj) != NULL);
    }
    else
        return false;
}

IMPLEMENT_CLASS(wxRichTextHRuleInfo, wxObject)

wxRichTextHRuleInfo::wxRichTextHRuleInfo(const wxRichTextSpecialObject& obj)
{
    m_width = obj.GetProperty(wxT("Width"));
    m_height = obj.GetProperty(wxT("Height"));
    m_boxHeight = obj.GetProperty(wxT("BoxHeight"));
    m_alignment = wxAtoi(obj.GetProperty(wxT("Alignment")));
    m_style = wxAtoi(obj.GetProperty(wxT("Style")));
    m_colour = obj.GetProperty(wxT("Colour"));
    m_backgroundColour = obj.GetProperty(wxT("BackgroundColour"));
    m_customCSS = wxRichTextHexToString(obj.GetProperty(wxT("CustomCSS")));
    m_class = obj.GetProperty(wxT("Class"));
}

void wxRichTextHRuleInfo::CopyTo(wxRichTextSpecialObject& obj) const
{
    obj.SetProperty(wxT("Width"), m_width);
    obj.SetProperty(wxT("Height"), m_height);
    obj.SetProperty(wxT("BoxHeight"), m_boxHeight);
    obj.SetProperty(wxT("Alignment"), wxString::Format(wxT("%d"), m_alignment));
    obj.SetProperty(wxT("Style"), wxString::Format(wxT("%d"), m_style));
    obj.SetProperty(wxT("Colour"), m_colour);
    obj.SetProperty(wxT("BackgroundColour"), m_backgroundColour);
    obj.SetProperty(wxT("CustomCSS"), wxRichTextStringToHex(m_customCSS));
    obj.SetProperty(wxT("Class"), m_class);
}

void wxRichTextHRuleInfo::Copy(const wxRichTextHRuleInfo& info)
{
    m_width = info.m_width;
    m_height = info.m_height;
    m_boxHeight = info.m_boxHeight;
    m_colour = info.m_colour;
    m_backgroundColour = info.m_backgroundColour;
    m_alignment = info.m_alignment;
    m_style = info.m_style;
    m_customCSS = info.m_customCSS;
    m_class = info.m_class;
}

#ifdef wxHAVE_RICHTEXT2
// Copy information from a border object
void wxRichTextHRuleInfo::Copy(const wxTextAttrBorder& border)
{
    if (border.GetWidth().IsValid())
    {
        if (border.GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
            m_height = DataUtilities::NormalizeDecimal(wxString::Format(wxT(".3fcm"), float(border.GetWidth().GetValue()) / 100.0));
        else if (border.GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
            m_height = wxString::Format(wxT("%dpx"), border.GetWidth().GetValue());
        else if (border.GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE)
            m_height = wxString::Format(wxT("%d%%"), border.GetWidth().GetValue());
        else if (border.GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT)
            m_height = DataUtilities::NormalizeDecimal(wxString::Format(wxT("%.2fpt"), float(border.GetWidth().GetValue()) / 100.0));
        else if (border.GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_POINTS)
            m_height = wxString::Format(wxT("%dpt"), border.GetWidth().GetValue());
    }
    if (border.HasColour())
    {
        m_colour = border.GetColour().GetAsString(wxC2S_HTML_SYNTAX);
        m_backgroundColour = m_colour;
    }
    if (border.HasStyle())
    {
        if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_SOLID)
            m_style = Style_SolidBorder;
        else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_DOTTED)
            m_style = Style_DottedBorder;
        else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_DASHED)
            m_style = Style_DashedBorder;
        else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_DOUBLE)
            m_style = Style_DoubleBorder;
        else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_GROOVE)
            m_style = Style_GrooveBorder;
        else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_RIDGE)
            m_style = Style_RidgeBorder;
        else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_INSET)
            m_style = Style_InsetBorder;
        else if (border.GetStyle() == wxTEXT_BOX_ATTR_BORDER_OUTSET)
            m_style = Style_OutsetBorder;
        else
            m_style = Style_SolidBorder;
    }
    m_alignment = Alignment_Centre;
    m_width = wxT("100%");
}
#endif

bool wxRichTextHRuleInfo::operator ==(const wxRichTextHRuleInfo& info) const
{
    return (m_width == info.m_width && m_height == info.m_height && m_colour == info.m_colour &&
        m_backgroundColour == info.m_backgroundColour && m_boxHeight == info.m_boxHeight &&
        m_customCSS == info.m_customCSS &&
        m_class == info.m_class &&
        m_alignment == info.m_alignment && m_style == info.m_style);
}

void wxRichTextHRuleInfo::Init()
{
    m_width = wxT("100%");
    m_height = wxEmptyString;
    m_boxHeight = wxEmptyString;
    m_colour = wxEmptyString;
    m_backgroundColour = wxEmptyString;
    m_customCSS = wxEmptyString;
    m_alignment = Alignment_Left;
    m_style = Style_Default;
}

IMPLEMENT_CLASS(wxRichTextNonBreakingSpaceObjectTemplate, wxRichTextSpecialObjectTemplate)

void wxRichTextNonBreakingSpaceObjectTemplate::Copy(const wxRichTextNonBreakingSpaceObjectTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextNonBreakingSpaceObjectTemplate::Init()
{
    SetBitmap(wxBitmap(nonbreakingspace_xpm));

    SetName(wxT("nonbreakingspace"));
#if 1
    SetDisplayName(wxTRANSLATE("Non-breaking space object"));
#else
    SetDisplayName(wxTRANSLATE("Non-Breaking Space"));
#endif
    SetDescription(_("A non-breaking space."));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), _("nbsp"), GetBitmap());
#endif
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextNonBreakingSpaceObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!obj.IsValid())
        return false;

    wxMessageBox(_("This is a non-breaking space."), _("Jutoh"), wxOK, wxGetTopLevelParent(ctrl));

    return true;
}

// Generate HTML at the start of the object
wxString wxRichTextNonBreakingSpaceObjectTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextHTMLAdvHandler* WXUNUSED(htmlHandler)) const
{
    return wxT("&nbsp;");
}

// Generate HTML at the end of the object
wxString wxRichTextNonBreakingSpaceObjectTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate ODT at the start of the object
// TODO: do we also want to support bookmarks that span a range?
// May need to pass a range to this function so we can determine
// what we need to do.

wxString wxRichTextNonBreakingSpaceObjectTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* WXUNUSED(odtHandler)) const
{
    return wxT("&#160;");
}

// Generate ODT at the end of the object
wxString wxRichTextNonBreakingSpaceObjectTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate text at the start of the object
wxString wxRichTextNonBreakingSpaceObjectTemplate::GenerateTextStart(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    wxString str;
    wxChar ch((wxChar) 160);
    str << ch;
    return str;
}

// Generate SSML at the start of the object
wxString wxRichTextNonBreakingSpaceObjectTemplate::GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const
{
    return wxT(" ");
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextNonBreakingSpaceObjectTemplate::GetParseBehaviour(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) const
{
    // Ignore the image object since it's just a placeholder.
    return Parse_NoBracketedContent|Parse_IgnoreObject;
}

IMPLEMENT_CLASS(wxRichTextNonBreakingHyphenObjectTemplate, wxRichTextSpecialObjectTemplate)

void wxRichTextNonBreakingHyphenObjectTemplate::Copy(const wxRichTextNonBreakingHyphenObjectTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextNonBreakingHyphenObjectTemplate::Init()
{
    SetBitmap(wxBitmap(nonbreakinghyphen_xpm));

    SetName(wxT("nonbreakinghyphen"));
#if 1
    SetDisplayName(wxTRANSLATE("Non-breaking hyphen object"));
#else
    SetDisplayName(wxTRANSLATE("Non-Breaking Hyphen"));
#endif
    SetDescription(_("A non-breaking hyphen."));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), _("-"), GetBitmap());
#endif
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextNonBreakingHyphenObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!obj.IsValid())
        return false;

    wxMessageBox(_("This is a non-breaking hyphen."), _("Jutoh"), wxOK, wxGetTopLevelParent(ctrl));

    return true;
}

// Generate HTML at the start of the object
wxString wxRichTextNonBreakingHyphenObjectTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextHTMLAdvHandler* WXUNUSED(htmlHandler)) const
{
    return wxT("&#8209;");
}

// Generate HTML at the end of the object
wxString wxRichTextNonBreakingHyphenObjectTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate ODT at the start of the object
// TODO: do we also want to support bookmarks that span a range?
// May need to pass a range to this function so we can determine
// what we need to do.

wxString wxRichTextNonBreakingHyphenObjectTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* WXUNUSED(odtHandler)) const
{
    return wxT("&#8209;");
}

// Generate ODT at the end of the object
wxString wxRichTextNonBreakingHyphenObjectTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate text at the start of the object
wxString wxRichTextNonBreakingHyphenObjectTemplate::GenerateTextStart(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    wxString str;
    wxChar ch((wxChar) 8209);
    str << ch;
    return str;
}

// Generate SSML at the start of the object
wxString wxRichTextNonBreakingHyphenObjectTemplate::GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const
{
    return wxT("-");
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextNonBreakingHyphenObjectTemplate::GetParseBehaviour(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) const
{
    // Ignore the image object since it's just a placeholder.
    return Parse_NoBracketedContent|Parse_IgnoreObject;
}

// NEW

IMPLEMENT_CLASS(wxRichTextWordJoinerObjectTemplate, wxRichTextSpecialObjectTemplate)

void wxRichTextWordJoinerObjectTemplate::Copy(const wxRichTextWordJoinerObjectTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextWordJoinerObjectTemplate::Init()
{
    SetBitmap(wxBitmap(wordjoiner_xpm));

    SetName(wxT("wordjoiner"));
    SetDisplayName(wxTRANSLATE("Word joiner object"));
    SetDescription(_("A word joiner."));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), wxT("wj"), GetBitmap());
#endif
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextWordJoinerObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!obj.IsValid())
        return false;

    wxMessageBox(_("This is a word joiner."), _("Jutoh"), wxOK, wxGetTopLevelParent(ctrl));

    return true;
}

// Generate HTML at the start of the object
wxString wxRichTextWordJoinerObjectTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextHTMLAdvHandler* WXUNUSED(htmlHandler)) const
{
    return wxT("&#x2060;");
}

// Generate HTML at the end of the object
wxString wxRichTextWordJoinerObjectTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate ODT at the start of the object
// TODO: do we also want to support bookmarks that span a range?
// May need to pass a range to this function so we can determine
// what we need to do.

wxString wxRichTextWordJoinerObjectTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* buffer, wxRichTextODTHandler* WXUNUSED(odtHandler)) const
{
    return wxT("&#x2060;");
}

// Generate ODT at the end of the object
wxString wxRichTextWordJoinerObjectTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate text at the start of the object
wxString wxRichTextWordJoinerObjectTemplate::GenerateTextStart(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    wxString str;
    wxChar ch((wxChar) 8288);
    str << ch;
    return str;
}

// Generate SSML at the start of the object
wxString wxRichTextWordJoinerObjectTemplate::GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const
{
    return wxEmptyString;
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextWordJoinerObjectTemplate::GetParseBehaviour(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) const
{
    // Ignore the image object since it's just a placeholder.
    return Parse_NoBracketedContent|Parse_IgnoreObject;
}

