/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils.cpp
// Purpose:     Utility functions and classes in support of wxRichTextCtrl
// Author:      Julian Smart
// Modified by:
// Created:     2007-06-07
// RCS-ID:      $Id: richtextutils.cpp,v 1.7 2008/01/25 14:32:57 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows Licence
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/sstream.h"
#include "wx/datstrm.h"
#include "wx/mstream.h"
#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"
#include "wx/zipstrm.h"
#include "wx/tokenzr.h"
#include "wx/fontenum.h"
#include "wx/xml/xml.h"
#include "wx/paper.h"
#include "wx/dataobj.h"
#include "wx/clipbrd.h"

// For isascii
#include <ctype.h>

#include "variantutils/variantutils.h"
#include "datautils/datautils.h"
#include "datautils/stringtable.h"
#include "imageutils/imageblock.h"

#if wxUSE_RICHTEXT
#include "wx/richtext/richtextctrl.h"
#include "wx/richtext/richtextxml.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtextfootnotes.h"
#include "richtextutils/richtextmediaobject.h"
#include "richtextutils/richtextcontainer.h"

#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtextimagefield.h"
#include "richtextutils/richtextdrawing.h"
#include "richtextutils/richtextdrawinginfo.h"
#include "richtextutils/richtextimageobject.h"
#include "richtextutils/richtexthtml_properties.h"
#include "richtextutils/richtextobjpropertiespage.h"
#include "wx/richtext/richtextformatdlg.h"
#endif

#if wxCHECK_VERSION(2,9,0)
#define wxXmlProperty wxXmlAttribute
#define DeleteProperty DeleteAttribute
#else
#define HasAttribute HasProp
#endif

#if !wxCHECK_VERSION(2,9,0) && !defined(wxHAVE_RICHTEXT2)
WX_DEFINE_OBJARRAY(wxRichTextRangeArray);
#endif

WX_DEFINE_OBJARRAY(wxRichTextBufferArray);

#ifdef wxHAVE_RICHTEXT2
WX_DEFINE_OBJARRAY(wxRichTextObjectAddressArray);
#endif

bool stWriteRichTextStyleSheet(wxRichTextStyleSheet* sheet, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return RichTextUtilities::WriteRichTextStyleSheet(sheet, stream, dataStream, false);
}

bool stWriteRichTextStyle(wxRichTextStyleDefinition* style, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return RichTextUtilities::WriteRichTextStyle(style, stream, dataStream, false);
}

bool stWriteRichTextAttributes(const wxRichTextAttr& attr, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return RichTextUtilities::WriteRichTextAttributes(attr, stream, dataStream, false);
}

bool stWriteRichTextBoxAttributes(const wxRichTextAttr& attr, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    return RichTextUtilities::WriteRichTextBoxAttributes(attr, stream, dataStream, false);
}

bool stReadRichTextStyleSheet(wxRichTextStyleSheet* sheet, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, wxStringTable* fontSubstitutions)
{
    return RichTextUtilities::ReadRichTextStyleSheet(sheet, stream, dataStream, isUnicode, false, fontSubstitutions);
}

wxRichTextStyleDefinition* stReadRichTextStyle(wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode)
{
    return RichTextUtilities::ReadRichTextStyle(stream, dataStream, isUnicode, false);
}

bool stReadRichTextAttributes(wxRichTextAttr& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode)
{
    return RichTextUtilities::ReadRichTextAttributes(attr, stream, dataStream, isUnicode, false);
}

bool stReadRichTextBoxAttributes(wxRichTextAttr& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode)
{
    return RichTextUtilities::ReadRichTextBoxAttributes(attr, stream, dataStream, isUnicode, false);
}

bool RichTextUtilities::WriteRichTextStyleSheet(wxRichTextStyleSheet* sheet, wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle)
{
    size_t i;
    
    WriteAttributeValue(wxVariant(sheet->GetName(), wxT("sheet-name")), stream, dataStream, newStyle);
    WriteAttributeValue(wxVariant(sheet->GetDescription(), wxT("sheet-description")), stream, dataStream, newStyle);
#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < sheet->GetProperties().GetCount(); i++)
    {
        wxVariant v(sheet->GetProperties().GetProperties()[i]);
        v.SetName(wxString(wxT("sheet-property-")) + v.GetName());
        WriteAttributeValue(v, stream, dataStream, newStyle);
    }
#endif

    WriteAttributeValue(wxVariant((int) (sheet->GetCharacterStyleCount() + sheet->GetParagraphStyleCount() + sheet->GetListStyleCount()
#ifdef wxHAVE_RICHTEXT2
        + sheet->GetBoxStyleCount()
#endif
        ),
        wxT("sheet-style-count")), stream, dataStream, newStyle);

    for (i = 0; i < sheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = sheet->GetCharacterStyle(i);
        RichTextUtilities::WriteRichTextStyle(def, stream, dataStream, newStyle);
    }
    
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);
        RichTextUtilities::WriteRichTextStyle(def, stream, dataStream, newStyle);
    }
    
    for (i = 0; i < sheet->GetListStyleCount(); i++)
    {
        wxRichTextListStyleDefinition* def = sheet->GetListStyle(i);
        RichTextUtilities::WriteRichTextStyle(def, stream, dataStream, newStyle);
    }

#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = sheet->GetBoxStyle(i);
        RichTextUtilities::WriteRichTextStyle(def, stream, dataStream, newStyle);
    }
#endif

    // End of style sheet

    WriteAttributeEnd(stream, dataStream, newStyle);

    return true;
}

bool RichTextUtilities::WriteRichTextStyle(wxRichTextStyleDefinition* style, wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle)
{
    wxRichTextCharacterStyleDefinition* charDef = wxDynamicCast(style, wxRichTextCharacterStyleDefinition);    
    wxRichTextParagraphStyleDefinition* paraDef = wxDynamicCast(style, wxRichTextParagraphStyleDefinition);
    wxRichTextListStyleDefinition* listDef = wxDynamicCast(style, wxRichTextListStyleDefinition);
#ifdef wxHAVE_RICHTEXT2
    wxRichTextBoxStyleDefinition* boxDef = wxDynamicCast(style, wxRichTextBoxStyleDefinition);
#endif

    wxString styleType;
    if (listDef)
        styleType = wxT("list");
    else if (paraDef)
        styleType = wxT("paragraph");
    else if (charDef)
        styleType = wxT("character");
#ifdef wxHAVE_RICHTEXT2
    else if (boxDef)
        styleType = wxT("box");
#endif
    else
    {
        wxASSERT_MSG(false, wxT("Unknown style type."));
    }

    // Write general style info
    WriteAttributeValue(wxVariant(styleType, wxT("style-type")), stream, dataStream, newStyle);
    WriteAttributeValue(wxVariant(style->GetName(), wxT("style-name")), stream, dataStream, newStyle);
    WriteAttributeValue(wxVariant(style->GetDescription(), wxT("style-description")), stream, dataStream, newStyle);
    WriteAttributeValue(wxVariant(style->GetBaseStyle(), wxT("style-based-on")), stream, dataStream, newStyle);
    if (paraDef)
        WriteAttributeValue(wxVariant(paraDef->GetNextStyle(), wxT("style-next-style")), stream, dataStream, newStyle);

    /// Write the main attributes for this style
    {
        WriteAttributeValue(wxVariant(wxEmptyString, wxT("style-attributes")), stream, dataStream, newStyle);

        // Write attributes as a nested object
        RichTextUtilities::WriteRichTextAttributes(style->GetStyle(), stream, dataStream, newStyle);

        WriteAttributeEnd(stream, dataStream, newStyle);
    }

    if (listDef)
    {
        WriteAttributeValue(wxVariant(10, wxT("style-level-count")), stream, dataStream, newStyle);
        int i;
        for (i = 0; i < 10; i++)
        {
            wxRichTextAttr* levelAttr = listDef->GetLevelAttributes(i);
            RichTextUtilities::WriteRichTextAttributes(*levelAttr, stream, dataStream, newStyle);
            WriteAttributeEnd(stream, dataStream, newStyle);
        }
    }
#ifdef wxHAVE_RICHTEXT2
    if (boxDef)
    {
        WriteAttributeValue(wxVariant(wxEmptyString, wxT("box-attributes")), stream, dataStream, newStyle);
        RichTextUtilities::WriteRichTextBoxAttributes(boxDef->GetStyle(), stream, dataStream, newStyle);
        WriteAttributeEnd(stream, dataStream, newStyle);
    }

#endif

#ifdef wxHAVE_RICHTEXT2
    size_t i;
    for (i = 0; i < style->GetProperties().GetCount(); i++)
    {
        wxVariant prop(style->GetProperties().GetProperties()[i]);
        // Change the name to identify it as a property
        prop.SetName(wxString(wxT("property-")) + prop.GetName());
        WriteAttributeValue(prop, stream, dataStream, newStyle);
    }
#endif

    // End of style

    WriteAttributeEnd(stream, dataStream, newStyle);

    return true;
}

bool RichTextUtilities::WriteRichTextAttributes(const wxRichTextAttr& attr, wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle)
{
    /// FLAGS
    
    WriteAttributeValue(wxVariant(attr.GetFlags(), wxT("attr-flags")), stream, dataStream, newStyle);

    /// COLOUR

    if (attr.HasTextColour())
    {
        wxString textColour;
        if (attr.HasTextColour() && attr.GetTextColour().Ok())
            textColour = attr.GetTextColour().GetAsString(wxC2S_HTML_SYNTAX);
        WriteAttributeValue(wxVariant(textColour, wxT("attr-text-colour")), stream, dataStream, newStyle);
    }

    if (attr.HasBackgroundColour())
    {
        wxString backgroundColour;
        if (attr.HasBackgroundColour() && attr.GetBackgroundColour().Ok())
            backgroundColour = attr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX);
        WriteAttributeValue(wxVariant(backgroundColour, wxT("attr-background-colour")), stream, dataStream, newStyle);
    }

    /// FONT

    if (attr.HasFontWeight())
    {
        int iWeight = attr.GetFontWeight();
        // Ensure we're wxWidgets 2 (and pre-3.1.5) compatible.
        // We will convert back when we read it.
        iWeight = DataUtilities::ConvertBoldToStandardValue(iWeight);

        WriteAttributeValue(wxVariant(iWeight, wxT("attr-font-weight")), stream, dataStream, newStyle);
    }
    if (attr.HasFontItalic())
        WriteAttributeValue(wxVariant(attr.GetFontStyle(), wxT("attr-font-style")), stream, dataStream, newStyle);
    if (attr.HasFontUnderlined())
        WriteAttributeValue(wxVariant(attr.GetFontUnderlined(), wxT("attr-font-underlined")), stream, dataStream, newStyle);
    if (attr.HasFontFaceName())
        WriteAttributeValue(wxVariant(attr.GetFontFaceName(), wxT("attr-font-facename")), stream, dataStream, newStyle);
#ifdef wxHAVE_RICHTEXT2
    if (attr.HasFontPointSize())
        WriteAttributeValue(wxVariant(attr.GetFontSize(), wxT("attr-font-point-size")), stream, dataStream, newStyle);
    else if (attr.HasFontPixelSize())
        WriteAttributeValue(wxVariant(attr.GetFontSize(), wxT("attr-font-pixel-size")), stream, dataStream, newStyle);
#else
    if (attr.HasFontSize())
        WriteAttributeValue(wxVariant(attr.GetFontSize(), wxT("attr-font-size")), stream, dataStream, newStyle);
#endif
    /// STYLE NAMES
    if (attr.HasCharacterStyleName())
        WriteAttributeValue(wxVariant(attr.GetCharacterStyleName(), wxT("attr-character-style-name")), stream, dataStream, newStyle);
    if (attr.HasParagraphStyleName())
        WriteAttributeValue(wxVariant(attr.GetParagraphStyleName(), wxT("attr-paragraph-style-name")), stream, dataStream, newStyle);
    if (attr.HasListStyleName())
        WriteAttributeValue(wxVariant(attr.GetListStyleName(), wxT("attr-list-style-name")), stream, dataStream, newStyle);

    /// TEXT EFFECTS
    if (attr.HasTextEffects())
    {
        WriteAttributeValue(wxVariant(attr.GetTextEffectFlags(), wxT("attr-text-effect-flags")), stream, dataStream, newStyle);
        WriteAttributeValue(wxVariant(attr.GetTextEffects(), wxT("attr-text-effects")), stream, dataStream, newStyle);
    }

    /// PARAGRAPH PROPERTIES
    if (attr.HasAlignment())
        WriteAttributeValue(wxVariant(attr.GetAlignment(), wxT("attr-alignment")), stream, dataStream, newStyle);
    if (attr.HasLeftIndent())
    {
        WriteAttributeValue(wxVariant(attr.GetLeftIndent(), wxT("attr-left-indent")), stream, dataStream, newStyle);
        WriteAttributeValue(wxVariant(attr.GetLeftSubIndent(), wxT("attr-left-subindent")), stream, dataStream, newStyle);
    }
    if (attr.HasRightIndent())
        WriteAttributeValue(wxVariant(attr.GetRightIndent(), wxT("attr-right-indent")), stream, dataStream, newStyle);
    if (attr.HasParagraphSpacingBefore())
        WriteAttributeValue(wxVariant(attr.GetParagraphSpacingBefore(), wxT("attr-para-spacing-before")), stream, dataStream, newStyle);
    if (attr.HasParagraphSpacingAfter())
        WriteAttributeValue(wxVariant(attr.GetParagraphSpacingAfter(), wxT("attr-para-spacing-after")), stream, dataStream, newStyle);
    if (attr.HasLineSpacing())
        WriteAttributeValue(wxVariant(attr.GetLineSpacing(), wxT("attr-line-spacing")), stream, dataStream, newStyle);
    if (attr.HasBulletStyle())
    {
        WriteAttributeValue(wxVariant(attr.GetBulletStyle(), wxT("attr-bullet-style")), stream, dataStream, newStyle);
        WriteAttributeValue(wxVariant(attr.GetBulletFont(), wxT("attr-bullet-font")), stream, dataStream, newStyle);
    }
    if (attr.HasBulletNumber())
        WriteAttributeValue(wxVariant(attr.GetBulletNumber(), wxT("attr-bullet-number")), stream, dataStream, newStyle);
    if (attr.HasBulletText())
        WriteAttributeValue(wxVariant(attr.GetBulletText(), wxT("attr-bullet-text")), stream, dataStream, newStyle);
    if (attr.HasBulletName())
        WriteAttributeValue(wxVariant(attr.GetBulletName(), wxT("attr-bullet-name")), stream, dataStream, newStyle);
    if (attr.HasOutlineLevel())
        WriteAttributeValue(wxVariant(attr.GetOutlineLevel(), wxT("attr-outline-level")), stream, dataStream, newStyle);

    /// URL
    if (attr.HasURL())
        WriteAttributeValue(wxVariant(attr.GetURL(), wxT("attr-url")), stream, dataStream, newStyle);

    /// TABS
    if (attr.HasTabs())
    {
        WriteAttributeValue(wxVariant((int) attr.GetTabs().GetCount(), wxT("attr-tab-count")), stream, dataStream, newStyle);
        size_t i;
        for (i = 0; i < attr.GetTabs().GetCount(); i++)
        {
            dataStream << (int) attr.GetTabs()[i];
        }
    }

    return true;
}

bool RichTextUtilities::ReadRichTextStyleSheet(wxRichTextStyleSheet* sheet, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, bool newStyle, wxStringTable* fontSubstitutions)
{
#ifdef wxHAVE_RICHTEXT2
    sheet->GetProperties().Clear();
#endif

    wxVariant attr;
    while (ReadAttributeValue(attr, stream, dataStream, isUnicode, newStyle))
    {
        if (attr.GetName() == wxT("sheet-name"))
        {
            sheet->SetName(attr.GetString());
        }
        else if (attr.GetName() == wxT("sheet-description"))
        {
            sheet->SetDescription(attr.GetString());
        }
#ifdef wxHAVE_RICHTEXT2
        else if (attr.GetName().Find(wxT("sheet-property-")) == 0)
        {
            wxString name(attr.GetName());
            name.Replace(wxT("sheet-property-"), wxEmptyString);
            wxVariant v(attr);
            v.SetName(name);
            sheet->GetProperties().GetProperties().Add(v);
        }
#endif
        else if (attr.GetName() == wxT("sheet-style-count"))
        {
            int count = (int) attr.GetLong();
            int i;
            for (i = 0; i < count; i++)
            {
                wxRichTextStyleDefinition* def = RichTextUtilities::ReadRichTextStyle(stream, dataStream, isUnicode, newStyle, fontSubstitutions);
                if (def)
                {
                    wxRichTextCharacterStyleDefinition* charDef = wxDynamicCast(def, wxRichTextCharacterStyleDefinition);    
                    wxRichTextParagraphStyleDefinition* paraDef = wxDynamicCast(def, wxRichTextParagraphStyleDefinition);
                    wxRichTextListStyleDefinition* listDef = wxDynamicCast(def, wxRichTextListStyleDefinition);
#ifdef wxHAVE_RICHTEXT2
                    wxRichTextBoxStyleDefinition* boxDef = wxDynamicCast(def, wxRichTextBoxStyleDefinition);
#endif

                    if (listDef)
                        sheet->AddListStyle(listDef);
                    else if (paraDef)
                        sheet->AddParagraphStyle(paraDef);
                    else if (charDef)
                        sheet->AddCharacterStyle(charDef);                    
#ifdef wxHAVE_RICHTEXT2
                    else if (boxDef)
                        sheet->AddBoxStyle(boxDef);
#endif
                }
            }
        }
        attr.MakeNull();
    }
    return true;
}

wxRichTextStyleDefinition* RichTextUtilities::ReadRichTextStyle(wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, bool newStyle, wxStringTable* fontSubstitutions)
{
    wxString styleType, styleName, styleDescription, basedOn, nextStyle;
    wxRichTextAttr mainAttributes;
    wxRichTextStyleDefinition* def = NULL;

    wxRichTextCharacterStyleDefinition* charDef = NULL;
    wxRichTextParagraphStyleDefinition* paraDef = NULL;
    wxRichTextListStyleDefinition* listDef = NULL;
#ifdef wxHAVE_RICHTEXT2
    wxRichTextBoxStyleDefinition* boxDef = NULL;
#endif

    wxVariant attr;
    while (ReadAttributeValue(attr, stream, dataStream, isUnicode, newStyle))
    {
        if (attr.GetName() == wxT("style-type"))
        {
            styleType = attr.GetString();
            if (styleType == wxT("character"))
            {
                charDef = new wxRichTextCharacterStyleDefinition;
                def = charDef;
            }
            else if (styleType == wxT("paragraph"))
            {
                paraDef = new wxRichTextParagraphStyleDefinition;
                def = paraDef;
            }
            else if (styleType == wxT("list"))
            {
                listDef = new wxRichTextListStyleDefinition;
                def = listDef;
                paraDef = listDef;
            }
            else if (styleType == wxT("box"))
            {
#ifdef wxHAVE_RICHTEXT2
                boxDef = new wxRichTextBoxStyleDefinition;
                def = boxDef;
#endif
            }
            else
            {
                wxASSERT(false);
            }
        }
        else if (attr.GetName() == wxT("style-name"))
        {
            styleName = attr.GetString();
            if (def)
                def->SetName(styleName);
        }
        else if (attr.GetName() == wxT("style-description"))
        {
            styleDescription = attr.GetString();
            if (def)
                def->SetDescription(styleDescription);
        }
        else if (attr.GetName() == wxT("style-based-on"))
        {
            basedOn = attr.GetString();
            if (def)
                def->SetBaseStyle(basedOn);
        }
        else if (attr.GetName() == wxT("style-next-style"))
        {
            nextStyle = attr.GetString();
            if (paraDef)
                paraDef->SetNextStyle(nextStyle);
        }
        else if (attr.GetName() == wxT("style-attributes"))
        {
            RichTextUtilities::ReadRichTextAttributes(mainAttributes, stream, dataStream, isUnicode, newStyle, fontSubstitutions);
            if (def)
                def->SetStyle(mainAttributes);
        }
        else if (attr.GetName() == wxT("box-attributes"))
        {
#ifdef wxHAVE_RICHTEXT2
            RichTextUtilities::ReadRichTextBoxAttributes(mainAttributes, stream, dataStream, isUnicode, newStyle);
            if (boxDef)
                boxDef->SetStyle(mainAttributes);
#else
            // Forward compatibility: read all attributes
            wxVariant v;
            while (ReadAttributeValue(v, stream, dataStream, isUnicode, newStyle))
            {
            }
#endif
        }
        else if (attr.GetName() == wxT("style-level-count"))
        {
            int count = (int) attr.GetLong();
            for (int i = 0; i < count; i++)
            {
                wxRichTextAttr levelAttributes;
                RichTextUtilities::ReadRichTextAttributes(levelAttributes, stream, dataStream, isUnicode, newStyle);
                if (listDef)
                    listDef->SetLevelAttributes(i, levelAttributes);
            }
        }
        else // Probably a property
        {
#ifdef wxHAVE_RICHTEXT2
            if (def)
            {
                wxVariant prop(attr);
                if (prop.GetName().Find(wxT("property-")) == 0)
                    prop.SetName(prop.GetName().AfterFirst(wxT('-')));
                def->GetProperties().SetProperty(prop);
            }
#endif
        }

        attr.MakeNull();
    }

    return def;
}

bool RichTextUtilities::ReadRichTextAttributes(wxRichTextAttr& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, bool newStyle, wxStringTable* fontSubstitutions)
{
    wxVariant v;
    while (ReadAttributeValue(v, stream, dataStream, isUnicode, newStyle))
    {
        if (RecognizeRichTextAttribute(attr, v, stream, dataStream, fontSubstitutions))
        {
        }
#ifdef wxHAVE_RICHTEXT2
        else if (RecognizeRichTextBoxAttribute(attr, v, stream, dataStream))
        {
        }
#endif

        v.MakeNull();
    }
    return true;
}

bool RichTextUtilities::RecognizeRichTextAttribute(wxRichTextAttr& attr, const wxVariant& v, wxInputStream& WXUNUSED(stream), wxDataInputStreamEx& dataStream, wxStringTable* fontSubstitutions)
{
    /// FLAGS
    if (v.GetName() == wxT("attr-flags"))
    {
        // Correction for bug - very unlikely to specify 'no strikethrough'
        // so remove this flag. In fact we don't read or write the strikethrough attribute for a font,
        // only the text effect.
#ifdef wxHAVE_RICHTEXT2
        attr.SetFlags(v.GetLong() & ~wxTEXT_ATTR_FONT_STRIKETHROUGH);
#else
        attr.SetFlags(v.GetLong());
#endif
    }
    /// COLOUR
    else if (v.GetName() == wxT("attr-text-colour"))
    {
        wxString col = v.GetString();
        if (attr.HasFlag(wxTEXT_ATTR_TEXT_COLOUR) && !col.IsEmpty())
        {
            wxColour colour(col);
            if (colour.Ok())
                attr.SetTextColour(colour);
        }
    }
    else if (v.GetName() == wxT("attr-background-colour"))
    {
        wxString col = v.GetString();
        if (attr.HasFlag(wxTEXT_ATTR_BACKGROUND_COLOUR) && !col.IsEmpty())
        {
            wxColour colour(col);
            if (colour.Ok())
                attr.SetBackgroundColour(colour);
        }
    }

    /// FONT
    else if (v.GetName() == wxT("attr-font-weight"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_FONT_WEIGHT))
        {
            int iWeight = (int) v.GetLong();

            iWeight = DataUtilities::ConvertBoldToCurrentValue(iWeight);

            attr.SetFontWeight((wxFontWeight) iWeight);
        }
    }
    else if (v.GetName() == wxT("attr-font-style"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_FONT_ITALIC))
            attr.SetFontStyle((wxFontStyle) (int) v.GetLong());
    }
    else if (v.GetName() == wxT("attr-font-underlined"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_FONT_UNDERLINE))
            attr.SetFontUnderlined(v.GetBool());
    }
    else if (v.GetName() == wxT("attr-font-size") || v.GetName() == wxT("attr-font-point-size"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_FONT_SIZE))
        {
            // On Mac, a spurious zero or even 1 causes a crash when rendering.
            if (v.GetLong() < 2)
                attr.SetFontSize(2);
            else
                attr.SetFontSize((int) v.GetLong());
        }
    }
#ifdef wxHAVE_RICHTEXT2
    else if (v.GetName() == wxT("attr-font-pixel-size"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_FONT_PIXEL_SIZE))
        {
            // On Mac, a spurious zero or even 1 causes a crash when rendering.
            if (v.GetLong() < 2)
                attr.SetFontPixelSize(2);
            else
                attr.SetFontPixelSize((int) v.GetLong());
        }
    }
#endif
    else if (v.GetName() == wxT("attr-font-facename"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_FONT_FACE))
        {
            wxString faceName(v.GetString());

            // Make sure the font is present in the system, and provide one that is
            // (assuming we've passed a suitable font substitution table)
            if (fontSubstitutions)
                faceName = SubstituteFont(fontSubstitutions, faceName);

            // stFixFaceName(faceName);
            attr.SetFontFaceName(faceName);
        }
    }

    /// STYLE NAMES
    else if (v.GetName() == wxT("attr-character-style-name"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_CHARACTER_STYLE_NAME))
            attr.SetCharacterStyleName(v.GetString());
    }
    else if (v.GetName() == wxT("attr-paragraph-style-name"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME))
            attr.SetParagraphStyleName(v.GetString());
    }
    else if (v.GetName() == wxT("attr-list-style-name"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_LIST_STYLE_NAME))
            attr.SetListStyleName(v.GetString());
    }

    /// TEXT EFFECTS
    else if (v.GetName() == wxT("attr-text-effect-flags"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_EFFECTS))
            attr.SetTextEffectFlags((int) v.GetLong());
    }
    else if (v.GetName() == wxT("attr-text-effects"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_EFFECTS))
            attr.SetTextEffects((int) v.GetLong());
    }

    /// PARAGRAPH PROPERTIES
    else if (v.GetName() == wxT("attr-alignment"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_ALIGNMENT))
            attr.SetAlignment((wxTextAttrAlignment) v.GetLong());
    }
    else if (v.GetName() == wxT("attr-left-indent"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_LEFT_INDENT))
            attr.SetLeftIndent((int) v.GetLong(), attr.GetLeftSubIndent());
    }
    else if (v.GetName() == wxT("attr-left-subindent"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_LEFT_INDENT))
            attr.SetLeftIndent(attr.GetLeftIndent(), (int) v.GetLong());
    }
    else if (v.GetName() == wxT("attr-right-indent"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_RIGHT_INDENT))
            attr.SetRightIndent((int) v.GetLong());
    }
    else if (v.GetName() == wxT("attr-para-spacing-before"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_PARA_SPACING_BEFORE))
            attr.SetParagraphSpacingBefore((int) v.GetLong());
    }
    else if (v.GetName() == wxT("attr-para-spacing-after"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_PARA_SPACING_AFTER))
            attr.SetParagraphSpacingAfter((int) v.GetLong());
    }
    else if (v.GetName() == wxT("attr-line-spacing"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_LINE_SPACING))
            attr.SetLineSpacing((int) v.GetLong());
    }
    else if (v.GetName() == wxT("attr-bullet-style"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_BULLET_STYLE))
            attr.SetBulletStyle((int) v.GetLong());
    }
    else if (v.GetName() == wxT("attr-bullet-number"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_BULLET_NUMBER))
            attr.SetBulletNumber((int) v.GetLong());
    }
    else if (v.GetName() == wxT("attr-bullet-text"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_BULLET_TEXT))
            attr.SetBulletText(v.GetString());
    }
    else if (v.GetName() == wxT("attr-bullet-name"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_BULLET_NAME))
            attr.SetBulletName(v.GetString());
    }
    else if (v.GetName() == wxT("attr-bullet-font"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_BULLET_STYLE))
            attr.SetBulletFont(v.GetString());
    }

    /// URL
    else if (v.GetName() == wxT("attr-url"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_URL))
            attr.SetURL(v.GetString());
    }
    else if (v.GetName() == wxT("attr-outline-level"))
    {
        if (attr.HasFlag(wxTEXT_ATTR_OUTLINE_LEVEL))
            attr.SetOutlineLevel((int) v.GetLong());
    }

    /// TABS
    else if (v.GetName() == wxT("attr-tab-count"))
    {
        int count = (int) v.GetLong();
        wxArrayInt tabs;
        for (int i = 0; i < count; i++)
        {
            int t = 0;
            dataStream >> t;
            tabs.Add(i);
        }
        if (attr.HasFlag(wxTEXT_ATTR_TABS))
            attr.SetTabs(tabs);
    }
    else
        return false;

    return true;
}

void RichTextUtilities::WriteAttributeValue(const wxVariant& variant, wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle)
{
    if (newStyle)
        wxWriteAttributeValue(variant, stream, dataStream);
    else
        stWriteAttributeValue(variant, dataStream);
}

void RichTextUtilities::WriteAttributeEnd(wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle)
{
    if (newStyle)
        wxWriteAttributeEnd(stream, dataStream);
    else
        stWriteAttributeEnd(dataStream);
}

bool RichTextUtilities::ReadAttributeValue(wxVariant& variant, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, bool newStyle)
{
    if (newStyle)
        return wxReadAttributeValue(variant, stream, dataStream, isUnicode);
    else
        return stReadAttributeValue(variant, dataStream, isUnicode);
}

#ifdef wxHAVE_RICHTEXT2

static inline wxString MakeString(const int& v) { return wxString::Format(wxT("%d"), v); }

static inline void AddAttribute(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& name, const int& v, bool newStyle)
{
    RichTextUtilities::WriteAttributeValue(wxVariant(v, name), stream, dataStream, newStyle);
}

#if 0
static inline void AddAttribute(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& name, const long& v, bool newStyle)
{
    RichTextUtilities::WriteAttributeValue(wxVariant(v, name), stream, dataStream, newStyle);
}

static inline void AddAttribute(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& name, const double& v, bool newStyle)
{
    RichTextUtilities::WriteAttributeValue(wxVariant(v, name), stream, dataStream, newStyle);
}

static inline void AddAttribute(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& name, const wxChar* s, bool newStyle)
{
    RichTextUtilities::WriteAttributeValue(wxVariant(wxString(s), name), stream, dataStream, newStyle);
}
#endif

static inline void AddAttribute(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& name, const wxString& s, bool newStyle)
{
    RichTextUtilities::WriteAttributeValue(wxVariant(s, name), stream, dataStream, newStyle);
}

static inline void AddAttribute(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& name, const wxColour& col, bool newStyle)
{
    wxString s = wxString(wxT("#")) + DataUtilities::ColourToHexString(col);
    RichTextUtilities::WriteAttributeValue(wxVariant(s, name), stream, dataStream, newStyle);
}

static inline void AddAttribute(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& name, const wxTextAttrDimension& dim, bool newStyle)
{
    if (dim.IsValid())
    {
        wxString value = MakeString(dim.GetValue()) + wxT(",") + MakeString((int) dim.GetFlags());
        RichTextUtilities::WriteAttributeValue(wxVariant(value, name), stream, dataStream, newStyle);
    }
}

static inline void AddAttribute(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& rootName, const wxTextAttrDimensions& dims, bool newStyle)
{
    if (dims.GetLeft().IsValid())
        AddAttribute(stream, dataStream, rootName + wxString(wxT("-left")), dims.GetLeft(), newStyle);
    if (dims.GetRight().IsValid())
        AddAttribute(stream, dataStream, rootName + wxString(wxT("-right")), dims.GetRight(), newStyle);
    if (dims.GetTop().IsValid())
        AddAttribute(stream, dataStream, rootName + wxString(wxT("-top")), dims.GetTop(), newStyle);
    if (dims.GetBottom().IsValid())
        AddAttribute(stream, dataStream, rootName + wxString(wxT("-bottom")), dims.GetBottom(), newStyle);
}

static inline void AddAttribute(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& rootName, const wxTextAttrBorder& border, bool newStyle)
{
    if (border.HasStyle())
        AddAttribute(stream, dataStream, rootName + wxString(wxT("-style")), border.GetStyle(), newStyle);
    if (border.HasColour())
        AddAttribute(stream, dataStream, rootName + wxString(wxT("-colour")), border.GetColour(), newStyle);
    if (border.HasWidth())
        AddAttribute(stream, dataStream, rootName + wxString(wxT("-width")), border.GetWidth(), newStyle);
}

static inline void AddAttribute(wxOutputStream& stream, wxDataOutputStream& dataStream, const wxString& rootName, const wxTextAttrBorders& borders, bool newStyle)
{
    AddAttribute(stream, dataStream, rootName + wxString(wxT("-left")), borders.GetLeft(), newStyle);
    AddAttribute(stream, dataStream, rootName + wxString(wxT("-right")), borders.GetRight(), newStyle);
    AddAttribute(stream, dataStream, rootName + wxString(wxT("-top")), borders.GetTop(), newStyle);
    AddAttribute(stream, dataStream, rootName + wxString(wxT("-bottom")), borders.GetBottom(), newStyle);
}

static inline wxTextAttrDimension wxRichTextParseDimension(const wxString& dimStr)
{
    wxString valuePart = dimStr.BeforeFirst(wxT(','));
    wxString flagsPart;
    if (dimStr.Contains(wxT(",")))
        flagsPart = dimStr.AfterFirst(wxT(','));
    wxTextAttrDimension dim;
    dim.SetValue(wxAtoi(valuePart));
    dim.SetFlags(wxAtoi(flagsPart));

    return dim;
}

static inline long wxRichTextColourStringToLong(const wxString& colStr)
{
    if (!colStr.IsEmpty())
    {
        wxColour col(colStr);
#if wxCHECK_VERSION(2,9,0)
        return col.GetRGB();
#else
        return (col.Red() | (col.Green() << 8) | (col.Blue() << 16));
#endif
    }
    else
        return 0;
}

#endif

bool RichTextUtilities::WriteRichTextBoxAttributes(const wxRichTextAttr& attr, wxOutputStream& stream, wxDataOutputStream& dataStream, bool newStyle)
{
#ifdef wxHAVE_RICHTEXT2
    if (attr.GetTextBoxAttr().HasBoxStyleName())
        AddAttribute(stream, dataStream, wxT("boxstyle"), attr.GetTextBoxAttr().GetBoxStyleName(), newStyle);

    AddAttribute(stream, dataStream, wxT("margin"), attr.GetTextBoxAttr().GetMargins(), newStyle);
    AddAttribute(stream, dataStream, wxT("padding"), attr.GetTextBoxAttr().GetPadding(), newStyle);
    AddAttribute(stream, dataStream, wxT("position"), attr.GetTextBoxAttr().GetPosition(), newStyle);
    AddAttribute(stream, dataStream, wxT("border"), attr.GetTextBoxAttr().GetBorder(), newStyle);
    AddAttribute(stream, dataStream, wxT("outline"), attr.GetTextBoxAttr().GetOutline(), newStyle);
    AddAttribute(stream, dataStream, wxT("width"), attr.GetTextBoxAttr().GetWidth(), newStyle);
    AddAttribute(stream, dataStream, wxT("height"), attr.GetTextBoxAttr().GetHeight(), newStyle);
    AddAttribute(stream, dataStream, wxT("minwidth"), attr.GetTextBoxAttr().GetMinSize().GetWidth(), newStyle);
    AddAttribute(stream, dataStream, wxT("minheight"), attr.GetTextBoxAttr().GetMinSize().GetHeight(), newStyle);
    AddAttribute(stream, dataStream, wxT("maxwidth"), attr.GetTextBoxAttr().GetMaxSize().GetWidth(), newStyle);
    AddAttribute(stream, dataStream, wxT("maxheight"), attr.GetTextBoxAttr().GetMaxSize().GetHeight(), newStyle);
    AddAttribute(stream, dataStream, wxT("corner-radius"), attr.GetTextBoxAttr().GetCornerRadius(), newStyle);

    if (attr.GetTextBoxAttr().HasVerticalAlignment())
    {
        wxString value;
        if (attr.GetTextBoxAttr().GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP)
            value = wxT("top");
        else if (attr.GetTextBoxAttr().GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE)
            value = wxT("centre");
        else if (attr.GetTextBoxAttr().GetVerticalAlignment() == wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_BOTTOM)
            value = wxT("bottom");
        else
            value = wxT("none");
        AddAttribute(stream, dataStream, wxT("verticalalignment"), value, newStyle);
    }

    if (attr.GetTextBoxAttr().HasFloatMode())
    {
        wxString value;
        if (attr.GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_LEFT)
            value = wxT("left");
        else if (attr.GetTextBoxAttr().GetFloatMode() == wxTEXT_BOX_ATTR_FLOAT_RIGHT)
            value = wxT("right");
        else
            value = wxT("none");
        AddAttribute(stream, dataStream, wxT("float"), value, newStyle);
    }

    if (attr.GetTextBoxAttr().HasClearMode())
    {
        wxString value;
        if (attr.GetTextBoxAttr().GetClearMode() == wxTEXT_BOX_ATTR_CLEAR_LEFT)
            value = wxT("left");
        else if (attr.GetTextBoxAttr().GetClearMode() == wxTEXT_BOX_ATTR_CLEAR_RIGHT)
            value = wxT("right");
        else if (attr.GetTextBoxAttr().GetClearMode() == wxTEXT_BOX_ATTR_CLEAR_BOTH)
            value = wxT("both");
        else
            value = wxT("none");
        AddAttribute(stream, dataStream, wxT("clear"), value, newStyle);
    }

    if (attr.GetTextBoxAttr().HasCollapseBorders())
        AddAttribute(stream, dataStream, wxT("collapse-borders"), (int) attr.GetTextBoxAttr().GetCollapseBorders(), newStyle);

    if (attr.GetTextBoxAttr().HasWhitespaceMode())
        AddAttribute(stream, dataStream, wxT("whitespace-mode"), (int) attr.GetTextBoxAttr().GetWhitespaceMode(), newStyle);

#if wxRICHTEXT_USE_SHADOW
    if (attr.GetTextBoxAttr().GetShadow().IsValid())
    {
        AddAttribute(stream, dataStream, wxT("has-shadow"), true, newStyle);
        AddAttribute(stream, dataStream, wxT("shadow-offset-x"), attr.GetTextBoxAttr().GetShadow().GetOffsetX(), newStyle);
        AddAttribute(stream, dataStream, wxT("shadow-offset-y"), attr.GetTextBoxAttr().GetShadow().GetOffsetY(), newStyle);
        AddAttribute(stream, dataStream, wxT("shadow-spread"), attr.GetTextBoxAttr().GetShadow().GetSpread(), newStyle);
        AddAttribute(stream, dataStream, wxT("shadow-blur-distance"), attr.GetTextBoxAttr().GetShadow().GetBlurDistance(), newStyle);
        AddAttribute(stream, dataStream, wxT("shadow-opacity"), attr.GetTextBoxAttr().GetShadow().GetOpacity(), newStyle);
        if (attr.GetTextBoxAttr().GetShadow().HasColour())
            AddAttribute(stream, dataStream, wxT("shadow-colour"), attr.GetTextBoxAttr().GetShadow().GetColourLong(), newStyle);
    }
#endif

#endif

    return true;
}

bool RichTextUtilities::ReadRichTextBoxAttributes(wxRichTextAttr& attr, wxInputStream& stream, wxDataInputStreamEx& dataStream, bool isUnicode, bool newStyle)
{
    wxVariant v;
    while (ReadAttributeValue(v, stream, dataStream, isUnicode, newStyle))
    {
        if (RecognizeRichTextBoxAttribute(attr, v, stream, dataStream))
        {
        }

        v.MakeNull();
    }

    return true;
}

bool RichTextUtilities::RecognizeRichTextBoxAttribute(wxRichTextAttr& attr, const wxVariant& v, wxInputStream& WXUNUSED(stream), wxDataInputStreamEx& WXUNUSED(dataStream))
{
#ifndef wxHAVE_RICHTEXT2
    return false;
#else
    wxString name = v.GetName();

    if (name == wxT("width"))
    {
        attr.GetTextBoxAttr().GetWidth().SetValue(wxRichTextParseDimension(v.GetString()));
    }
    else if (name == wxT("height"))
    {
        attr.GetTextBoxAttr().GetHeight().SetValue(wxRichTextParseDimension(v.GetString()));
    }

    else if (name == wxT("minwidth"))
    {
        attr.GetTextBoxAttr().GetMinSize().GetWidth().SetValue(wxRichTextParseDimension(v.GetString()));
    }
    else if (name == wxT("minheight"))
    {
        attr.GetTextBoxAttr().GetMinSize().GetHeight().SetValue(wxRichTextParseDimension(v.GetString()));
    }
    else if (name == wxT("maxwidth"))
    {
        attr.GetTextBoxAttr().GetMaxSize().GetWidth().SetValue(wxRichTextParseDimension(v.GetString()));
    }
    else if (name == wxT("maxheight"))
    {
        attr.GetTextBoxAttr().GetMaxSize().GetHeight().SetValue(wxRichTextParseDimension(v.GetString()));
    }
    else if (name == wxT("corner-radius"))
    {
        attr.GetTextBoxAttr().SetCornerRadius(wxRichTextParseDimension(v.GetString()));
    }
    
    else if (name == wxT("boxstyle"))
    {
        if (!v.GetString().IsEmpty())
            attr.GetTextBoxAttr().SetBoxStyleName(v.GetString());
    }
    
    else if (name == wxT("verticalalignment"))
    {
        wxString value = v.GetString();

        if (value == wxT("top"))
            attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_TOP);
        else if (value == wxT("centre"))
            attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_CENTRE);
        else if (value == wxT("bottom"))
            attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_BOTTOM);
        else if (value == wxT("none"))
            attr.GetTextBoxAttr().SetVerticalAlignment(wxTEXT_BOX_ATTR_VERTICAL_ALIGNMENT_NONE);
    }
    else if (name == wxT("float"))
    {
        wxString value = v.GetString();

        if (value == wxT("left"))
            attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_LEFT);
        else if (value == wxT("right"))
            attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_RIGHT);
        else if (value == wxT("none"))
            attr.GetTextBoxAttr().SetFloatMode(wxTEXT_BOX_ATTR_FLOAT_NONE);
    }
    else if (name == wxT("clear"))
    {
        wxString value = v.GetString();

        if (value == wxT("left"))
            attr.GetTextBoxAttr().SetClearMode(wxTEXT_BOX_ATTR_CLEAR_LEFT);
        else if (value == wxT("right"))
            attr.GetTextBoxAttr().SetClearMode(wxTEXT_BOX_ATTR_CLEAR_RIGHT);
        else if (value == wxT("both"))
            attr.GetTextBoxAttr().SetClearMode(wxTEXT_BOX_ATTR_CLEAR_BOTH);
        else if (value == wxT("none"))
            attr.GetTextBoxAttr().SetClearMode(wxTEXT_BOX_ATTR_CLEAR_NONE);
    }
    else if (name == wxT("collapse-borders"))
    {
        attr.GetTextBoxAttr().SetCollapseBorders((wxTextBoxAttrCollapseMode) v.GetLong());
    }
    else if (name == wxT("whitespace-mode"))
    {
        attr.GetTextBoxAttr().SetWhitespaceMode((wxTextBoxAttrWhitespaceMode) v.GetLong());
    }
    
    else if (name.Contains(wxT("border-")))
    {
        if (name == wxT("border-left-style"))
            attr.GetTextBoxAttr().GetBorder().GetLeft().SetStyle(v.GetLong());
        else if (name == wxT("border-right-style"))
            attr.GetTextBoxAttr().GetBorder().GetRight().SetStyle(v.GetLong());
        else if (name == wxT("border-top-style"))
            attr.GetTextBoxAttr().GetBorder().GetTop().SetStyle(v.GetLong());
        else if (name == wxT("border-bottom-style"))
            attr.GetTextBoxAttr().GetBorder().GetBottom().SetStyle(v.GetLong());
        
        else if (name == wxT("border-left-colour"))
            attr.GetTextBoxAttr().GetBorder().GetLeft().SetColour(wxRichTextColourStringToLong(v.GetString()));
        else if (name == wxT("border-right-colour"))
            attr.GetTextBoxAttr().GetBorder().GetRight().SetColour(wxRichTextColourStringToLong(v.GetString()));
        else if (name == wxT("border-top-colour"))
            attr.GetTextBoxAttr().GetBorder().GetTop().SetColour(wxRichTextColourStringToLong(v.GetString()));
        else if (name == wxT("border-bottom-colour"))
            attr.GetTextBoxAttr().GetBorder().GetBottom().SetColour(wxRichTextColourStringToLong(v.GetString()));
        
        else if (name == wxT("border-left-width"))
            attr.GetTextBoxAttr().GetBorder().GetLeft().SetWidth(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("border-right-width"))
            attr.GetTextBoxAttr().GetBorder().GetRight().SetWidth(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("border-top-width"))
            attr.GetTextBoxAttr().GetBorder().GetTop().SetWidth(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("border-bottom-width"))
            attr.GetTextBoxAttr().GetBorder().GetBottom().SetWidth(wxRichTextParseDimension(v.GetString()));
    }
    else if (name.Contains(wxT("outline-")))
    {
        if (name == wxT("outline-left-style"))
            attr.GetTextBoxAttr().GetOutline().GetLeft().SetStyle(v.GetLong());
        else if (name == wxT("outline-right-style"))
            attr.GetTextBoxAttr().GetOutline().GetRight().SetStyle(v.GetLong());
        else if (name == wxT("outline-top-style"))
            attr.GetTextBoxAttr().GetOutline().GetTop().SetStyle(v.GetLong());
        else if (name == wxT("outline-bottom-style"))
            attr.GetTextBoxAttr().GetOutline().GetBottom().SetStyle(v.GetLong());
        
        else if (name == wxT("outline-left-colour"))
            attr.GetTextBoxAttr().GetOutline().GetLeft().SetColour(wxRichTextColourStringToLong(v.GetString()));
        else if (name == wxT("outline-right-colour"))
            attr.GetTextBoxAttr().GetOutline().GetRight().SetColour(wxRichTextColourStringToLong(v.GetString()));
        else if (name == wxT("outline-top-colour"))
            attr.GetTextBoxAttr().GetOutline().GetTop().SetColour(wxRichTextColourStringToLong(v.GetString()));
        else if (name == wxT("outline-bottom-colour"))
            attr.GetTextBoxAttr().GetOutline().GetBottom().SetColour(wxRichTextColourStringToLong(v.GetString()));
        
        else if (name == wxT("outline-left-width"))
            attr.GetTextBoxAttr().GetOutline().GetLeft().SetWidth(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("outline-right-width"))
            attr.GetTextBoxAttr().GetOutline().GetRight().SetWidth(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("outline-top-width"))
            attr.GetTextBoxAttr().GetOutline().GetTop().SetWidth(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("outline-bottom-width"))
            attr.GetTextBoxAttr().GetOutline().GetBottom().SetWidth(wxRichTextParseDimension(v.GetString()));
    }
    else if (name.Contains(wxT("margin-")))
    {
        if (name == wxT("margin-left"))
            attr.GetTextBoxAttr().GetMargins().GetLeft().SetValue(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("margin-right"))
            attr.GetTextBoxAttr().GetMargins().GetRight().SetValue(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("margin-top"))
            attr.GetTextBoxAttr().GetMargins().GetTop().SetValue(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("margin-bottom"))
            attr.GetTextBoxAttr().GetMargins().GetBottom().SetValue(wxRichTextParseDimension(v.GetString()));
    }
    else if (name.Contains(wxT("padding-")))
    {
        if (name == wxT("padding-left"))
            attr.GetTextBoxAttr().GetPadding().GetLeft().SetValue(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("padding-right"))
            attr.GetTextBoxAttr().GetPadding().GetRight().SetValue(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("padding-top"))
            attr.GetTextBoxAttr().GetPadding().GetTop().SetValue(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("padding-bottom"))
            attr.GetTextBoxAttr().GetPadding().GetBottom().SetValue(wxRichTextParseDimension(v.GetString()));
    }
    else if (name.Contains(wxT("position-")))
    {
        if (name == wxT("position-left"))
            attr.GetTextBoxAttr().GetPosition().GetLeft().SetValue(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("position-right"))
            attr.GetTextBoxAttr().GetPosition().GetRight().SetValue(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("position-top"))
            attr.GetTextBoxAttr().GetPosition().GetTop().SetValue(wxRichTextParseDimension(v.GetString()));
        else if (name == wxT("position-bottom"))
            attr.GetTextBoxAttr().GetPosition().GetBottom().SetValue(wxRichTextParseDimension(v.GetString()));
    }
#if wxRICHTEXT_USE_SHADOW
    else if (name == wxT("has-shadow"))
        attr.GetTextBoxAttr().GetShadow().SetValid(true);
    else if (name == wxT("shadow-offset-x"))
        attr.GetTextBoxAttr().GetShadow().GetOffsetX().SetValue(wxRichTextParseDimension(v.GetString()));
    else if (name == wxT("shadow-offset-y"))
        attr.GetTextBoxAttr().GetShadow().GetOffsetY().SetValue(wxRichTextParseDimension(v.GetString()));
    else if (name == wxT("shadow-spread"))
        attr.GetTextBoxAttr().GetShadow().GetSpread().SetValue(wxRichTextParseDimension(v.GetString()));
    else if (name == wxT("shadow-blur-distance"))
        attr.GetTextBoxAttr().GetShadow().GetBlurDistance().SetValue(wxRichTextParseDimension(v.GetString()));
    else if (name == wxT("shadow-opacity"))
        attr.GetTextBoxAttr().GetShadow().GetOpacity().SetValue(wxRichTextParseDimension(v.GetString()));
    else if (name == wxT("shadow-colour"))
        attr.GetTextBoxAttr().GetShadow().SetColour(v.GetLong());
#endif
    else
        return false;
#endif
    return true;
}

// Use a string table to do font substitution
wxString RichTextUtilities::SubstituteFont(wxStringTable* stringTable, const wxString& faceName)
{
    static wxArrayString sm_availableFacenames;
    if (sm_availableFacenames.GetCount() == 0)
    {
        wxFontEnumerator fontEnum;
        fontEnum.EnumerateFacenames();
        sm_availableFacenames = fontEnum.GetFacenames();
    }

    return SubstituteFont(faceName, sm_availableFacenames, FontSubstitution_IfFontNotFound, wxEmptyString, stringTable, NULL);

#if 0

    // If this font is available, don't do the substitution.
    if (sm_availableFacenames.Index(faceName) != wxNOT_FOUND)
        return faceName;

    size_t i;
    for (i = 0; i < stringTable->GetCount(); i++)
    {
        if (stringTable->GetName(i) == faceName)
        {
            wxString value = stringTable->GetStringRaw(i);
            wxArrayString values = DataUtilities::StringToArray(stringTable->GetStringRaw(i), wxT(","));
            size_t j;
            for (j = 0; j < values.GetCount(); j++)
            {
                wxString fontName = values[j];
                fontName.Trim(true);
                fontName.Trim(false);
            
                if (sm_availableFacenames.Index(fontName) != wxNOT_FOUND)
                    return fontName;
            }
        }
    }

    return faceName;
#endif
}

// Substitute font: enhanced version
wxString RichTextUtilities::SubstituteFont(const wxString& facename, const wxArrayString& systemFonts, int method, const wxString& defaultFacename, wxStringTable* table, wxStringTable* fallbackTable)
{
    if (method == FontSubstitution_None)
        return facename;

    if (method == FontSubstitution_IfFontNotFound && systemFonts.Index(facename) != wxNOT_FOUND)
        return facename;

    if (table)
    {
        size_t i;
        for (i = 0; i < table->GetCount(); i++)
        {
            if (table->GetName(i) == facename)
            {
                wxString value = table->GetStringRaw(i);
                wxArrayString values = DataUtilities::StringToArray(table->GetStringRaw(i), wxT(","));
                size_t j;
                for (j = 0; j < values.GetCount(); j++)
                {
                    wxString fontName = values[j];
                    fontName.Trim(true);
                    fontName.Trim(false);

                    if (systemFonts.Index(fontName) != wxNOT_FOUND)
                        return fontName;
                }

                if (method == FontSubstitution_Always && values.GetCount() > 0)
                {
                    wxString fontName = values[0];
                    fontName.Trim(true);
                    fontName.Trim(false);
                    return fontName;
                }
            }
        }
    }

    if (fallbackTable)
    {
        size_t i;
        for (i = 0; i < fallbackTable->GetCount(); i++)
        {
            if (facename.Find(fallbackTable->GetName(i)) != wxNOT_FOUND)
            {
                wxString value = fallbackTable->GetStringRaw(i);
                wxArrayString values = DataUtilities::StringToArray(fallbackTable->GetStringRaw(i), wxT(","));
                size_t j;
                for (j = 0; j < values.GetCount(); j++)
                {
                    wxString fontName = values[j];
                    fontName.Trim(true);
                    fontName.Trim(false);

                    if (systemFonts.Index(fontName) != wxNOT_FOUND)
                        return fontName;
                }
            }
        }
    }

    if (defaultFacename.IsEmpty())
        return facename;
    else
        return defaultFacename;
}

/// Add a plausible default set of styles
void stAddDefaultParagraphStyles(wxRichTextStyleSheet* sheet, int normalTextSize)
{
    wxString facename = wxT("Times Roman");

    wxRichTextParagraphStyleDefinition* paraDef = new wxRichTextParagraphStyleDefinition;
    paraDef->SetName(wxTRANSLATE("Normal"));
    paraDef->SetDescription(_("Style for normal text."));
    if (normalTextSize != -1)
        paraDef->GetStyle().SetFontSize(normalTextSize);
    paraDef->GetStyle().SetParagraphSpacingAfter(40);
    paraDef->GetStyle().SetParagraphStyleName(facename);
    sheet->AddParagraphStyle(paraDef);

    paraDef = new wxRichTextParagraphStyleDefinition;
    paraDef->SetName(wxTRANSLATE("Title"));
    paraDef->SetBaseStyle(wxTRANSLATE("Normal"));
    paraDef->SetDescription(_("Style for titles."));
    paraDef->GetStyle().SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
    paraDef->GetStyle().SetFontSize(16);
    paraDef->GetStyle().SetFontWeight(wxFONTWEIGHT_BOLD);
    paraDef->GetStyle().SetParagraphSpacingAfter(40);
    sheet->AddParagraphStyle(paraDef);

    paraDef = new wxRichTextParagraphStyleDefinition;
    paraDef->SetName(wxTRANSLATE("Heading 1"));
    paraDef->SetBaseStyle(wxTRANSLATE("Normal"));
    paraDef->SetDescription(_("Style for arbitrary document headings, level 1."));
    paraDef->GetStyle().SetFontWeight(wxFONTWEIGHT_BOLD);
    paraDef->GetStyle().SetFontSize(16);
    paraDef->GetStyle().SetOutlineLevel(2);
    paraDef->GetStyle().SetParagraphSpacingAfter(40);
    sheet->AddParagraphStyle(paraDef);

    paraDef = new wxRichTextParagraphStyleDefinition;
    paraDef->SetName(wxTRANSLATE("Heading 2"));
    paraDef->SetBaseStyle(wxTRANSLATE("Normal"));
    paraDef->SetDescription(_("Style for arbitrary document headings, level 2."));
    paraDef->GetStyle().SetFontWeight(wxFONTWEIGHT_BOLD);
    paraDef->GetStyle().SetFontSize(14);
    paraDef->GetStyle().SetOutlineLevel(3);
    paraDef->GetStyle().SetParagraphSpacingAfter(40);
    sheet->AddParagraphStyle(paraDef);

    paraDef = new wxRichTextParagraphStyleDefinition;
    paraDef->SetName(wxTRANSLATE("Heading 3"));
    paraDef->SetBaseStyle(wxTRANSLATE("Normal"));
    paraDef->SetDescription(_("Style for arbitrary document headings, level 3."));
    paraDef->GetStyle().SetFontWeight(wxFONTWEIGHT_BOLD);
    paraDef->GetStyle().SetFontSize(12);
    paraDef->GetStyle().SetOutlineLevel(4);
    paraDef->GetStyle().SetParagraphSpacingAfter(40);
    sheet->AddParagraphStyle(paraDef);

    paraDef = new wxRichTextParagraphStyleDefinition;
    paraDef->SetName(wxTRANSLATE("Comment"));
    paraDef->SetBaseStyle(wxTRANSLATE("Normal"));
    paraDef->SetNextStyle(wxT("Comment"));
    paraDef->SetDescription(_("Style for comment text."));
    paraDef->GetStyle().SetParagraphSpacingAfter(40);
    sheet->AddParagraphStyle(paraDef);

    paraDef = new wxRichTextParagraphStyleDefinition;
    paraDef->SetName(wxTRANSLATE("Headers"));
    paraDef->SetBaseStyle(wxTRANSLATE("Normal"));
    paraDef->SetDescription(_("Style for headers."));
    paraDef->GetStyle().SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
    sheet->AddParagraphStyle(paraDef);

    paraDef = new wxRichTextParagraphStyleDefinition;
    paraDef->SetName(wxTRANSLATE("Footers"));
    paraDef->SetBaseStyle(wxTRANSLATE("Normal"));
    paraDef->SetDescription(_("Style for footers."));
    paraDef->GetStyle().SetAlignment(wxTEXT_ALIGNMENT_RIGHT);
    sheet->AddParagraphStyle(paraDef);

    /// Miscellaneous useful styles

    paraDef = new wxRichTextParagraphStyleDefinition;
    paraDef->SetName(wxTRANSLATE("Centre"));
    paraDef->SetBaseStyle(wxTRANSLATE("Normal"));
    paraDef->SetDescription(_("Style for centring text."));
    paraDef->GetStyle().SetAlignment(wxTEXT_ALIGNMENT_CENTRE);
    paraDef->GetStyle().SetParagraphSpacingAfter(40);
    sheet->AddParagraphStyle(paraDef);

    paraDef = new wxRichTextParagraphStyleDefinition;
    paraDef->SetName(wxTRANSLATE("Right"));
    paraDef->SetBaseStyle(wxTRANSLATE("Normal"));
    paraDef->SetDescription(_("Style for right-justifying text."));
    paraDef->GetStyle().SetAlignment(wxTEXT_ALIGNMENT_RIGHT);
    paraDef->GetStyle().SetParagraphSpacingAfter(40);
    sheet->AddParagraphStyle(paraDef);

    // TODO: check that list styles are catered for when saving/loading etc!
    wxRichTextListStyleDefinition* bulletList = new wxRichTextListStyleDefinition(wxT("Bullet List 1"));
    int i;
    for (i = 0; i < 10; i++)
    {
        wxString bulletText;
        if (i == 0)
            bulletText = wxT("standard/circle");
        else if (i == 1)
            bulletText = wxT("standard/square");
        else if (i == 2)
            bulletText = wxT("standard/circle");
        else if (i == 3)
            bulletText = wxT("standard/square");
        else
            bulletText = wxT("standard/circle");

        bulletList->SetAttributes(i, (i+1)*60, 60, wxTEXT_ATTR_BULLET_STYLE_STANDARD, bulletText);
    }

    sheet->AddListStyle(bulletList);

    wxRichTextListStyleDefinition* numberedList = new wxRichTextListStyleDefinition(wxT("Numbered List 1"));
    for (i = 0; i < 10; i++)
    {
        long numberStyle;
        if (i == 0)
            numberStyle = wxTEXT_ATTR_BULLET_STYLE_ARABIC|wxTEXT_ATTR_BULLET_STYLE_PERIOD;
        else if (i == 1)
            numberStyle = wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER|wxTEXT_ATTR_BULLET_STYLE_PARENTHESES;
        else if (i == 2)
            numberStyle = wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER|wxTEXT_ATTR_BULLET_STYLE_PARENTHESES;
        else if (i == 3)
            numberStyle = wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER|wxTEXT_ATTR_BULLET_STYLE_PARENTHESES;
        else
            numberStyle = wxTEXT_ATTR_BULLET_STYLE_ARABIC|wxTEXT_ATTR_BULLET_STYLE_PERIOD;

        numberStyle |= wxTEXT_ATTR_BULLET_STYLE_ALIGN_RIGHT;

        numberedList->SetAttributes(i, (i+1)*60, 60, numberStyle);
    }

    sheet->AddListStyle(numberedList);

    wxRichTextListStyleDefinition* outlineList = new wxRichTextListStyleDefinition(wxT("Outline List 1"));
    for (i = 0; i < 10; i++)
    {
        long numberStyle;
        if (i < 4)
            numberStyle = wxTEXT_ATTR_BULLET_STYLE_OUTLINE|wxTEXT_ATTR_BULLET_STYLE_PERIOD;
        else
            numberStyle = wxTEXT_ATTR_BULLET_STYLE_ARABIC|wxTEXT_ATTR_BULLET_STYLE_PERIOD;

        outlineList->SetAttributes(i, (i+1)*120, 120, numberStyle);
    }

    sheet->AddListStyle(outlineList);
}

/// Is this string XML, or plain text?
bool stIsXML(const wxString& value)
{
    return (value.Left(5) == wxT("<?xml"));
}

/// Append an array of paragraphs in plain text form to the XML content, returning new XML content
wxString stAppendParagraphsToRichTextXML(const wxString& content, const wxArrayString& paragraphs, const wxString& styleName, wxRichTextStyleSheet* styleSheet)
{
    wxStringInputStream stream(content);
    
    wxRichTextBuffer buffer;
    wxRichTextXMLHandler xmlHandler;
    
    if (content.IsEmpty() || xmlHandler.LoadFile(& buffer, stream))
    {
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
        wxRichTextAttr attr;
#else
        wxTextAttrEx attr;
#endif
        attr.SetParagraphStyleName(styleName);
        
        size_t k;
        for (k = 0; k < paragraphs.GetCount(); k++)
        {
            buffer.AppendChild(new wxRichTextParagraph(paragraphs[k], & buffer, & attr));
        }

        if (styleSheet)
            buffer.ApplyStyleSheet(styleSheet);
        
        wxString newText;
        wxStringOutputStream stream2(& newText);
        
        if (xmlHandler.SaveFile(& buffer, stream2))
        {
            stream2.Close();
            
            return newText;
        }
    }

    // Return original text if we didn't succeed
    return content;
}

#define stAddFlag(name, flag) names.Add(wxT(name)); flags.Add(flag)

wxString stGetRichTextAttrFlagsString(const wxRichTextAttr& attr)
{
    wxArrayString names;
    wxArrayInt flags;
    stAddFlag("wxTEXT_ATTR_TEXT_COLOUR", wxTEXT_ATTR_TEXT_COLOUR);
    stAddFlag("wxTEXT_ATTR_BACKGROUND_COLOUR", wxTEXT_ATTR_BACKGROUND_COLOUR);
    stAddFlag("wxTEXT_ATTR_FONT_FACE", wxTEXT_ATTR_FONT_FACE);
    stAddFlag("wxTEXT_ATTR_FONT_SIZE", wxTEXT_ATTR_FONT_SIZE);
#ifdef wxHAVE_RICHTEXT2
    stAddFlag("wxTEXT_ATTR_FONT_POINT_SIZE", wxTEXT_ATTR_FONT_POINT_SIZE);
    stAddFlag("wxTEXT_ATTR_FONT_PIXEL_SIZE", wxTEXT_ATTR_FONT_PIXEL_SIZE);
#endif
    stAddFlag("wxTEXT_ATTR_FONT_WEIGHT", wxTEXT_ATTR_FONT_WEIGHT);
    stAddFlag("wxTEXT_ATTR_FONT_ITALIC",wxTEXT_ATTR_FONT_ITALIC);
    stAddFlag("wxTEXT_ATTR_FONT_UNDERLINE", wxTEXT_ATTR_FONT_UNDERLINE);
    stAddFlag("wxTEXT_ATTR_ALIGNMENT", wxTEXT_ATTR_ALIGNMENT);
    stAddFlag("wxTEXT_ATTR_LEFT_INDENT", wxTEXT_ATTR_LEFT_INDENT);
    stAddFlag("wxTEXT_ATTR_RIGHT_INDENT", wxTEXT_ATTR_RIGHT_INDENT);
    stAddFlag("wxTEXT_ATTR_TABS", wxTEXT_ATTR_TABS);

    stAddFlag("wxTEXT_ATTR_PARA_SPACING_AFTER", wxTEXT_ATTR_PARA_SPACING_AFTER);
    stAddFlag("wxTEXT_ATTR_PARA_SPACING_BEFORE", wxTEXT_ATTR_PARA_SPACING_BEFORE);
    stAddFlag("wxTEXT_ATTR_LINE_SPACING", wxTEXT_ATTR_LINE_SPACING);
    stAddFlag("wxTEXT_ATTR_CHARACTER_STYLE_NAME", wxTEXT_ATTR_CHARACTER_STYLE_NAME);
    stAddFlag("wxTEXT_ATTR_PARAGRAPH_STYLE_NAME", wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
    stAddFlag("wxTEXT_ATTR_LIST_STYLE_NAME", wxTEXT_ATTR_LIST_STYLE_NAME);
    stAddFlag("wxTEXT_ATTR_BULLET_STYLE", wxTEXT_ATTR_BULLET_STYLE);
    stAddFlag("wxTEXT_ATTR_BULLET_NUMBER", wxTEXT_ATTR_BULLET_NUMBER);
    stAddFlag("wxTEXT_ATTR_BULLET_TEXT", wxTEXT_ATTR_BULLET_TEXT);
    stAddFlag("wxTEXT_ATTR_BULLET_NAME", wxTEXT_ATTR_BULLET_NAME);
    stAddFlag("wxTEXT_ATTR_URL", wxTEXT_ATTR_URL);
    stAddFlag("wxTEXT_ATTR_PAGE_BREAK", wxTEXT_ATTR_PAGE_BREAK);
    stAddFlag("wxTEXT_ATTR_EFFECTS", wxTEXT_ATTR_EFFECTS);
    stAddFlag("wxTEXT_ATTR_OUTLINE_LEVEL", wxTEXT_ATTR_OUTLINE_LEVEL);

    wxString str;

    size_t i;
    for (i = 0; i < names.GetCount(); i++)
    {
        if (attr.HasFlag(flags[i]))
        {
            if (!str.IsEmpty())
                str += wxT(", ");
            wxString name = names[i];
            str += name;
        }
    }

    return str;
}

bool stTextAttrEq(const wxTextAttrEx& attr1, const wxRichTextAttr& attr2)
{
    if (attr1.GetFlags() != attr2.GetFlags())
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_TEXT_COLOUR) && !(attr1.GetTextColour() == attr2.GetTextColour()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_BACKGROUND_COLOUR) && !(attr1.GetBackgroundColour() == attr2.GetBackgroundColour()))
        return false;
#ifdef wxHAVE_RICHTEXT2
    if (attr1.HasFlag(wxTEXT_ATTR_FONT_POINT_SIZE) && !( attr1.GetFont().GetPointSize() == attr2.GetFontSize()))
        return false;
    if (attr1.HasFlag(wxTEXT_ATTR_FONT_PIXEL_SIZE) && !( attr1.GetFont().GetPixelSize().y == attr2.GetFontSize()))
        return false;
#else
    if (attr1.HasFlag(wxTEXT_ATTR_FONT_SIZE) && !( attr1.GetFont().GetPointSize() == attr2.GetFontSize()))
        return false;
#endif

    if (attr1.HasFlag(wxTEXT_ATTR_FONT_ITALIC) && !(attr1.GetFont().GetStyle() == attr2.GetFontStyle()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_FONT_WEIGHT) && !(attr1.GetFont().GetWeight() == attr2.GetFontWeight()))
        return false;

    if (attr1.HasFlag(wxTEXT_ATTR_FONT_FACE) && !(attr1.GetFont().GetFaceName() == attr2.GetFontFaceName()))
        return false;

    if (attr1.HasFlag(wxTEXT_ATTR_FONT_UNDERLINE) && !(attr1.GetFont().GetUnderlined() == attr2.GetFontUnderlined()))
        return false;

    if (attr1.HasFlag(wxTEXT_ATTR_EFFECTS) && !(attr1.GetTextEffects() == attr2.GetTextEffects() &&
                                                attr1.GetTextEffectFlags() == attr2.GetTextEffectFlags()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_ALIGNMENT) && !(attr1.GetAlignment() == attr2.GetAlignment()))
        return false;

    if (attr1.HasFlag(wxTEXT_ATTR_LEFT_INDENT) && !(attr1.GetLeftIndent() == attr2.GetLeftIndent() &&
                                                    attr1.GetLeftSubIndent() == attr2.GetLeftSubIndent()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_RIGHT_INDENT) && !(attr1.GetRightIndent() == attr2.GetRightIndent()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_TABS) && !wxRichTextTabsEq(attr1.GetTabs(), attr2.GetTabs()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_LINE_SPACING) && !(attr1.GetLineSpacing() == attr2.GetLineSpacing()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_PARA_SPACING_AFTER) && !(attr1.GetParagraphSpacingAfter() == attr2.GetParagraphSpacingAfter()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_PARA_SPACING_BEFORE) && !(attr1.GetParagraphSpacingBefore() == attr2.GetParagraphSpacingBefore()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_BULLET_STYLE) && !(attr1.GetBulletStyle() == attr2.GetBulletStyle() &&
                                                     attr1.GetBulletFont() == attr2.GetBulletFont()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_BULLET_NUMBER) && !(attr1.GetBulletNumber() == attr2.GetBulletNumber()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_BULLET_TEXT) && !(attr1.GetBulletText() == attr2.GetBulletText()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_BULLET_NAME) && !(attr1.GetBulletName() == attr2.GetBulletName()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_OUTLINE_LEVEL) && !(attr1.GetOutlineLevel() == attr2.GetOutlineLevel()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_CHARACTER_STYLE_NAME) && !(attr1.GetCharacterStyleName() == attr2.GetCharacterStyleName()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME) && !(attr1.GetParagraphStyleName() == attr2.GetParagraphStyleName()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_LIST_STYLE_NAME) && !(attr1.GetListStyleName() == attr2.GetListStyleName()))
        return false;
    
    if (attr1.HasFlag(wxTEXT_ATTR_PAGE_BREAK) && !(attr1.HasPageBreak() == attr2.HasPageBreak()))
        return false;

    if (attr1.HasURL() && attr1.GetURL() != attr2.GetURL())
        return false;

    return true;
}

/// Returns true if attr has the same attributes as compareWith.
/// attr has potentially a range of attributes, whereas compareWith specifies one or more
/// attributes of interest.
bool stHasSameAttributes(const wxRichTextAttr& attr, const wxRichTextAttr& compareWith)
{
    wxRichTextAttr attr1(attr);
    attr1.SetFlags(attr1.GetFlags() & compareWith.GetFlags());

    // Now we should have just the attributes that are in compareWith,
    // so we can compare them directly.
    bool success = stTextAttrEq(attr1, compareWith);

#if 0
    wxString strAttr1 = stGetRichTextAttrFlagsString(attr2);
    wxString strAttr2 = stGetRichTextAttrFlagsString(compareWith);

    wxPrintf(wxT("Initial attr: ") + strAttr2 + wxT("\n"));
    if (compareWith.HasURL())
        wxPrintf(wxT("  URL:") + compareWith.GetURL() + wxT("\n"));
        
    wxPrintf(wxT("Found attr:   ") + strAttr1 + wxT("\n"));
    if (attr2.HasURL())
        wxPrintf(wxT("  URL:") + attr2.GetURL() + wxT("\n"));
#endif

    return success;
}

/// Returns the range of content that has the same attributes
wxRichTextRange stGetRangeWithSameAttributes(wxRichTextCtrl* richTextCtrl, long pos, const wxRichTextAttr& compareWith)
{
    long firstPos = pos;
    long lastPos = pos;

    // TODO: limit to same container? Probably want to. Or maybe this happens automatically.
    
    // Find first position for this note link
    while (firstPos > 0)
    {
        long i = firstPos-1;
        
        wxRichTextAttr attr2;
        attr2.SetFlags(compareWith.GetFlags());
        richTextCtrl->GetStyle(i, attr2);

        if (stHasSameAttributes(attr2, compareWith))
        {
            firstPos = i;
        }
        else
            break;
    }
    
    // Find last position for this note link
    while (lastPos < richTextCtrl->GetLastPosition())
    {
        long i = lastPos+1;
        
        wxRichTextAttr attr2;
        attr2.SetFlags(compareWith.GetFlags());
        richTextCtrl->GetStyle(i, attr2);
        
        if (stHasSameAttributes(attr2, compareWith))
            lastPos = i;
        else
            break;
    }

    return wxRichTextRange(firstPos, lastPos);
}

/// Replace face name with current name for platform
bool stFixFaceName(wxString& facename)
{
    if (facename.IsEmpty())
        return false;

#ifdef __WXMSW__
    if (facename == wxT("Times"))
    {
        facename = wxT("Times New Roman");
        return true;
    }
    else if (facename == wxT("Helvetica"))
    {
        facename = wxT("Arial");
        return true;
    }
    else if (facename == wxT("Courier"))
    {
        facename = wxT("Courier New");
        return true;
    }
    else
        return false;
#elif defined(__WXMAC__)

#if 0
    if (facename == wxT("Times New Roman"))
    {
        facename = wxT("Times");
        return true;
    }
    else
#endif
    if (facename == wxT("Arial"))
    {
        facename = wxT("Helvetica");
        return true;
    }
    else if (facename == wxT("Courier New"))
    {
        facename = wxT("Courier");
        return true;
    }
    else
        return false;
#endif
    return false;
}

// Gets the plain text from a wxRichTextCtrl XML string
wxString RichTextUtilities::RichTextXMLToPlainText(const wxString& xml)
{
    if (!IsRichTextXML(xml))
        return xml;

    wxStringInputStream stream(xml);
    
    wxRichTextBuffer buffer;
    wxRichTextXMLHandler xmlHandler;
    
    if (xmlHandler.LoadFile(& buffer, stream))
    {
        return buffer.GetTextForRange(buffer.GetRange());
    }
    else
        return wxEmptyString;
}

// Is rich text XML?
bool RichTextUtilities::IsRichTextXML(const wxString& text)
{
    return (text.Left(5) == wxT("<?xml"));
}

// Gets all the paragraph style names
bool RichTextUtilities::GetParagraphStyleNames(wxRichTextStyleSheet* sheet, wxArrayString& names)
{
    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        names.Add(sheet->GetParagraphStyle(i)->GetName());
    }
    names.Sort();

    return (names.GetCount() > 0);
}

// Gets all the character style names
bool RichTextUtilities::GetCharacterStyleNames(wxRichTextStyleSheet* sheet, wxArrayString& names)
{
    size_t i;
    for (i = 0; i < sheet->GetCharacterStyleCount(); i++)
    {
        names.Add(sheet->GetCharacterStyle(i)->GetName());
    }
    names.Sort();

    return (names.GetCount() > 0);
}

// Gets all the list style names
bool RichTextUtilities::GetListStyleNames(wxRichTextStyleSheet* sheet, wxArrayString& names)
{
    size_t i;
    for (i = 0; i < sheet->GetListStyleCount(); i++)
    {
        names.Add(sheet->GetListStyle(i)->GetName());
    }
    names.Sort();

    return (names.GetCount() > 0);
}

#ifdef wxHAVE_RICHTEXT2
// Gets all the box style names
bool RichTextUtilities::GetBoxStyleNames(wxRichTextStyleSheet* sheet, wxArrayString& names)
{
    size_t i;
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
    {
        names.Add(sheet->GetBoxStyle(i)->GetName());
    }
    names.Sort();

    return (names.GetCount() > 0);
}
#endif

// Gets the plain text from a buffer
wxString RichTextUtilities::RichTextBufferToPlainText(const wxRichTextParagraphLayoutBox& buffer, const wxRichTextRange& range, bool includeFootnotes)
{
    wxRichTextRange range2(range);

#ifdef wxHAVE_RICHTEXT2
    if (range2 == wxRichTextRange(-1, -1))
        range2 = buffer.GetOwnRange();
#if 1
    return GetTextForRange((wxRichTextBuffer*) & buffer, range2, includeFootnotes);
#else
    return buffer.GetTextForRange(range2);
#endif
#else
    if (range2 == wxRichTextRange(-1, -1))
        range2 = buffer.GetRange();
    return buffer.GetTextForRange(range2);
#endif
}

// Gets the plain text from a buffer, taking into account ranges and, where possible, fields
wxString RichTextUtilities::GetTextForRange(wxRichTextObject* obj, const wxRichTextRange& range, bool includeFootnotes, bool recurse,
    bool omitFinalNewline)
{
#ifndef wxHAVE_RICHTEXT2
    return obj->GetTextForRange(range);
#else
    wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
    wxRichTextParagraphLayoutBox* layoutBox = wxDynamicCast(obj, wxRichTextParagraphLayoutBox);
    wxRichTextCompositeObject* compositeObj = wxDynamicCast(obj, wxRichTextCompositeObject);
    wxRichTextField* fieldObj = wxDynamicCast(obj, wxRichTextField);

    if (textObj)
    {
        return textObj->GetTextForRange(range);
    }
    else if (includeFootnotes && obj->GetProperties().HasProperty(wxT("object-name")) && obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("footnote"))
    {
        wxRichTextSpecialObject specialObject(obj);
        wxRichTextFootnote footnote(true, specialObject);

        wxString subText = GetTextForRange(& footnote.GetParagraphs(), footnote.GetParagraphs().GetOwnRange(), includeFootnotes);
        return wxString(wxT(" ")) + subText;
    }
    else if (fieldObj)
    {
        wxString value;
        if (!fieldObj->GetRange().IsOutside(range))
        {
            value = fieldObj->GetProperties().GetPropertyString(wxT("Field-Value"));
        }
        return value;
    }
    else if (compositeObj && recurse)
    {
        wxString text;
        wxRichTextObjectList::compatibility_iterator node = compositeObj->GetChildren().GetFirst();
        while (node)
        {
            wxRichTextObject* child = node->GetData();
            wxRichTextRange childRange = range;
            if (!child->GetRange().IsOutside(range))
            {
                if (child->IsTopLevel())
                    childRange = child->GetOwnRange();
                else
                    childRange.LimitTo(child->GetRange());

                wxString childText = GetTextForRange(child, childRange, includeFootnotes, recurse);

                text += childText;

                // If a paragraph, add newline
                // if (layoutBox /* && (childRange.GetEnd() == child->GetRange().GetEnd()) && node->GetNext() */)
                // 2018-11-18: restore test as per original GetTextForRange so omit final newline
                if (layoutBox && (!omitFinalNewline || ((childRange.GetEnd() == child->GetRange().GetEnd()) && node->GetNext())))
                    text += wxT("\n");
            }
            node = node->GetNext();
        }

        return text;
    }
    return wxEmptyString;
#endif
}

// Gets the plain text from a buffer, taking into account ranges and, where possible, fields.
// This does not recurse.
wxString RichTextUtilities::GetTextForRangeNoRecursion(wxRichTextObject* obj, const wxRichTextRange& range)
{
    return GetTextForRange(obj, range, false, false);
}

// Gets the plain text from the top-level of a paragraph layout box, filling embedded containers, fields, images
// etc. with spaces.
wxString RichTextUtilities::GetTextForRangeTopLevel(wxRichTextParagraphLayoutBox& box, const wxRichTextRange& range)
{
#ifndef wxHAVE_RICHTEXT2
    return box.GetTextForRange(range);
#else
    wxString text;
    wxRichTextObjectList::compatibility_iterator node = box.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* child = wxDynamicCast(node->GetData(), wxRichTextParagraph);
        if (!child->GetRange().IsOutside(range))
        {
            wxRichTextObjectList::compatibility_iterator paraNode = child->GetChildren().GetFirst();
            while (paraNode)
            {
                wxRichTextObject* obj = paraNode->GetData();
                if (!obj->GetRange().IsOutside(range))
                {
                    wxRichTextRange thisRange = range;
                    thisRange.LimitTo(obj->GetRange());
                    wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
                    if (textObj)
                    {
                        text += textObj->GetTextForRange(thisRange);
                    }
                    else
                    {
                        wxString padding;
                        padding.Pad(obj->GetRange().GetLength(), wxRichTextLineBreakChar);
                        text += padding;
                    }
                }

                paraNode = paraNode->GetNext();
            }

            if (range.GetEnd() >= child->GetRange().GetEnd())
                text += wxT("\n");
        }
        if (range.GetEnd() <= child->GetRange().GetEnd())
            break;

        node = node->GetNext();
    }

    return text;
#endif
}

// Gets the plain text from a buffer preserving wxRTC positions
// TODO: nested objects are a problem, because flattening out the buffer *doesn't* preserve
// positions. How does this affect search???
wxString RichTextUtilities::RichTextBufferToPlainTextPreservingPositions(const wxRichTextBuffer& buffer)
{
    // TODO: recurse for 2.9+
    wxString text;
    wxRichTextObjectList::compatibility_iterator node = buffer.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextCompositeObject* child = wxDynamicCast(node->GetData(), wxRichTextCompositeObject);
        if (child)
        {
            wxRichTextObjectList::compatibility_iterator paraNode = child->GetChildren().GetFirst();
            while (paraNode)
            {
                wxRichTextObject* leaf = paraNode->GetData();
                wxRichTextPlainText* textObj = wxDynamicCast(leaf, wxRichTextPlainText);
                if (textObj)
                {
                    text += textObj->GetText();
                }
                else
                {
                    wxString padding;
                    padding.Pad(leaf->GetRange().GetLength(), 1 /* wxRichTextLineBreakChar */);
                    text += padding;
                }
                paraNode = paraNode->GetNext();
            }

            text += wxT("\n");
        }

        node = node->GetNext();
    }

    return text;
}

// Gets the plain text from a paragraph preserving wxRTC positions
wxString RichTextUtilities::RichTextParagraphToPlainTextPreservingPositions(const wxRichTextParagraph& paragraph, int padWithChar)
{
    wxString text;
    wxRichTextObjectList::compatibility_iterator paraNode = paragraph.GetChildren().GetFirst();
    while (paraNode)
    {
        wxRichTextObject* leaf = paraNode->GetData();
        wxRichTextPlainText* textObj = wxDynamicCast(leaf, wxRichTextPlainText);
        if (textObj)
        {
            text += textObj->GetText();
        }
        else
        {
            wxString padding;
            padding.Pad(leaf->GetRange().GetLength(), padWithChar /* wxRichTextLineBreakChar */);
            text += padding;
        }
        paraNode = paraNode->GetNext();
    }
    return text;
}

#if 0
// Gets the plain text from a rich text container, this container only, preserving wxRTC positions
wxString RichTextUtilities::RichTextParagraphLayoutToPlainTextPreservingPositions(const wxRichTextParagraphLayoutBox& layout, int padWithChar)
{
    wxString text;
    wxRichTextObjectList::compatibility_iterator paraNode = layout.GetChildren().GetFirst();
    while (paraNode)
    {
        wxRichTextParagraph* para = wxDynamicCast(paraNode->GetData(), wxRichTextParagraph);
        if (para)
        {
            text += RichTextParagraphToPlainTextPreservingPositions(*para, padWithChar);
        }
        paraNode = paraNode->GetNext();
    }
    return text;
}
#endif

// Gets the plain text from a buffer recursively, one paragraph at a time
wxString RichTextUtilities::RichTextBufferToPlainTextFlattening(const wxRichTextBuffer& buffer)
{
    wxString text;
    wxRichTextIterator it((wxRichTextBuffer*) & buffer);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextObjectList::compatibility_iterator paraNode = it.GetCurrentParagraph()->GetChildren().GetFirst();
        while (paraNode)
        {
            wxRichTextObject* leaf = paraNode->GetData();
            wxRichTextPlainText* textObj = wxDynamicCast(leaf, wxRichTextPlainText);
            if (textObj)
            {
                text += textObj->GetText();
            }
            else
            {
                wxString padding;
                padding.Pad(leaf->GetRange().GetLength(), 1 /* wxRichTextLineBreakChar */);
                text += padding;
            }
            paraNode = paraNode->GetNext();
        }
        
        //text += wxT("\n");
        // Make sure we can't easily search across boundaries
        text += (wxChar) 1 /* wxRichTextLineBreakChar */;

        it.NextParagraph();
    }

    return text;
}

// Gets the container object and position for an index into flattened text
bool RichTextUtilities::RichTextBufferFromPlainTextFlattened(const wxRichTextBuffer& buffer, long globalPos, wxRichTextObject** container, long* position)
{
    wxRichTextIterator it((wxRichTextBuffer*) & buffer);
    it.FirstParagraph();

    long count = 0;
    while (it.HasParagraph())
    {
        long length = it.GetCurrentParagraph()->GetRange().GetLength();

        if (globalPos <= count + length)
        {
#ifdef wxHAVE_RICHTEXT2
            * container = it.GetCurrentParagraph()->GetParentContainer();
#else
            * container = (wxRichTextObject*) (wxRichTextBuffer*) & buffer;
#endif
            * position = it.GetCurrentParagraph()->GetRange().GetStart() + (globalPos - count);

            return true;
        }

        it.NextParagraph();
        count += length;
    }

    return false;
}

// Get the text for the paragraph object, without needing ranges to be up to date.
wxString RichTextUtilities::GetTextForParagraph(wxRichTextParagraph* para)
{
    wxString text;
    wxRichTextObjectList::compatibility_iterator pnode = para->GetChildren().GetFirst();
    while (pnode)
    {
        wxRichTextPlainText* obj = wxDynamicCast(pnode->GetData(), wxRichTextPlainText);
        if (obj)
            text += obj->GetText();
#ifdef wxHAVE_RICHTEXT2
        else if (pnode->GetData()->GetProperties().HasProperty(wxT("Field-Value")))
            text += pnode->GetData()->GetProperties().GetPropertyString(wxT("Field-Value"));
#endif
        pnode = pnode->GetNext();
    }

    return text;
}

// Get the text for the object.
wxString RichTextUtilities::GetTextForObject(wxRichTextObject* obj1)
{
    wxString text;
    wxRichTextCompositeObject* parent = wxDynamicCast(obj1, wxRichTextCompositeObject);
    if (parent)
    {
        wxRichTextObjectList::compatibility_iterator pnode = parent->GetChildren().GetFirst();
        while (pnode)
        {
            text += GetTextForObject(pnode->GetData());
            pnode = pnode->GetNext();
        }
    }
    else
    {
        wxRichTextPlainText* obj = wxDynamicCast(obj1, wxRichTextPlainText);
        if (obj)
            text += obj->GetText();
#ifdef wxHAVE_RICHTEXT2
        else if (obj1->GetProperties().HasProperty(wxT("Field-Value")))
            text += obj1->GetProperties().GetPropertyString(wxT("Field-Value"));
#endif
    }

    return text;
}

// Get the text before the given object.
wxString RichTextUtilities::GetTextForParagraphBefore(wxRichTextParagraph* para, wxRichTextObject* obj, bool inclusive)
{
    wxString text;
    wxRichTextObjectList::compatibility_iterator pnode = para->GetChildren().GetFirst();
    while (pnode)
    {
        if (!inclusive && pnode->GetData() == obj)
            break;
        else
        {
            wxRichTextPlainText* o = wxDynamicCast(pnode->GetData(), wxRichTextPlainText);
            if (o)
                text += o->GetText();
#ifdef wxHAVE_RICHTEXT2
            else if (pnode->GetData()->GetProperties().HasProperty(wxT("Field-Value")))
                text += pnode->GetData()->GetProperties().GetPropertyString(wxT("Field-Value"));
#endif
            pnode = pnode->GetNext();

            if (pnode && (pnode->GetData() == obj))
                break;
        }
    }

    return text;
}

// Get the text after the given object.
wxString RichTextUtilities::GetTextForParagraphAfter(wxRichTextParagraph* para, wxRichTextObject* obj, bool inclusive)
{
    wxString text;
    wxRichTextObjectList::compatibility_iterator pnode = para->GetChildren().GetFirst();
    bool started = false;
    while (pnode)
    {
        if (started || (inclusive && (obj == pnode->GetData())))
        {
            wxRichTextPlainText* o = wxDynamicCast(pnode->GetData(), wxRichTextPlainText);
            if (o)
                text += o->GetText();
#ifdef wxHAVE_RICHTEXT2
            else if (pnode->GetData()->GetProperties().HasProperty(wxT("Field-Value")))
                text += pnode->GetData()->GetProperties().GetPropertyString(wxT("Field-Value"));
#endif
            if (obj == pnode->GetData())
                started = true;
        }
        else if (obj == pnode->GetData())
            started = true;

        pnode = pnode->GetNext();
    }

    return text;
}

// Get the text between the two objects, for the whole parent and not just within a paragraph.
wxString RichTextUtilities::GetTextBetween(wxRichTextObject* first, wxRichTextObject* last, bool inclusive)
{
    wxString text;
    if (!first->GetParent() || !first->GetParent()->GetParent())
        return text;

    wxRichTextCompositeObject* composite = wxDynamicCast(first->GetParent()->GetParent(), wxRichTextCompositeObject);
    if (!composite)
        return text;

    bool started = false;
    wxRichTextObjectList::compatibility_iterator node = composite->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
        if (para)
        {
            wxRichTextObjectList::compatibility_iterator paraNode = para->GetChildren().GetFirst();
            while (paraNode)
            {
                wxRichTextObject* leaf = paraNode->GetData();
                if (leaf == first)
                    started = true;
                else if (leaf == last)
                {
                    return text;
                }
                else if (started && leaf)
                {
                    wxRichTextPlainText* o = wxDynamicCast(leaf, wxRichTextPlainText);
                    if (o)
                        text += o->GetText();
#ifdef wxHAVE_RICHTEXT2
                    else if (leaf->GetProperties().HasProperty(wxT("Field-Value")))
                        text += leaf->GetProperties().GetPropertyString(wxT("Field-Value"));
#endif
                }
                paraNode = paraNode->GetNext();
            }
        }

        node = node->GetNext();
    }

    return text;
}

// Gets the top-level paragraph object that contains this object
wxRichTextParagraph* RichTextUtilities::GetTopLevelParagraph(wxRichTextObject* obj)
{
    wxRichTextObject* o = obj;
    while (o)
    {
        wxRichTextParagraph* p = wxDynamicCast(o, wxRichTextParagraph);
        if (p && !p->GetParent()->GetParent())
            return p;
        o = o->GetParent();
    }
    return NULL;
}

// Does this paragraph only contain whitespace?
bool RichTextUtilities::IsOnlyWhiteSpace(wxRichTextParagraph* para)
{
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextPlainText* text = wxDynamicCast(node->GetData(), wxRichTextPlainText);
        if (!text)
            return false;
        wxString str(text->GetText());
        str.Trim(true); str.Trim(false);
        if (!str.IsEmpty())
            return false;

        node = node->GetNext();
    }

    return true;
}

// Find a style of a given type
wxRichTextStyleDefinition* RichTextUtilities::FindStyle(wxRichTextStyleType styleType, wxRichTextStyleSheet* sheet, const wxString& name)
{
    if (!sheet)
        return NULL;

    if (styleType == RichTextStyle_Character)
        return sheet->FindCharacterStyle(name);
    else if (styleType == RichTextStyle_Paragraph)
        return sheet->FindParagraphStyle(name);
    else if (styleType == RichTextStyle_List)
        return sheet->FindListStyle(name);
#if wxHAVE_RICHTEXT2
    else if (styleType == RichTextStyle_Box)
        return sheet->FindBoxStyle(name);
#endif
    else
        return sheet->FindStyle(name);
}

// Convert "P", "C", "B", "L" to style type
wxRichTextStyleType RichTextUtilities::StyleTypeStringToInt(const wxString& t)
{
    if (t == wxT("C"))
        return RichTextStyle_Character;
    else if (t == wxT("P"))
        return RichTextStyle_Paragraph;
    else if (t == wxT("L"))
        return RichTextStyle_List;
    else if (t == wxT("B"))
        return RichTextStyle_Box;
    else
        return RichTextStyle_Unknown;
}

// Merge the styles in source sheet to destination sheet, overriding if override is true.
bool RichTextUtilities::MergeStyleSheets(wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* destSheet, bool overrideExisting, bool automaticOnly, bool deleteNonAutomaticStylesFirst)
{
    if (!sourceSheet || !destSheet)
        return false;

    wxRichTextFastStyleSheet fastDestSheet(destSheet);
    if (deleteNonAutomaticStylesFirst)
    {
        /// PARAGRAPHS
        wxList deleteList;
        size_t i;
        for (i = 0; i < fastDestSheet.GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = fastDestSheet.GetParagraphStyle(i);
            if (!wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
                deleteList.Append(def);        
        }
        for (i = 0; i < deleteList.GetCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = (wxRichTextParagraphStyleDefinition*) deleteList[i];
            fastDestSheet.RemoveParagraphStyle(def, true);
        }
        deleteList.Clear();
        
        /// CHARACTERS
        for (i = 0; i < fastDestSheet.GetCharacterStyleCount(); i++)
        {
            wxRichTextCharacterStyleDefinition* def = fastDestSheet.GetCharacterStyle(i);
            if (!wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
                deleteList.Append(def);        
        }
        for (i = 0; i < deleteList.GetCount(); i++)
        {
            wxRichTextCharacterStyleDefinition* def = (wxRichTextCharacterStyleDefinition*) deleteList[i];
            fastDestSheet.RemoveCharacterStyle(def, true);
        }
        deleteList.Clear();
        
        /// LISTS
        for (i = 0; i < fastDestSheet.GetListStyleCount(); i++)
        {
            wxRichTextListStyleDefinition* def = fastDestSheet.GetListStyle(i);
            if (!wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
                deleteList.Append(def);        
        }
        for (i = 0; i < deleteList.GetCount(); i++)
        {
            wxRichTextListStyleDefinition* def = (wxRichTextListStyleDefinition*) deleteList[i];
            fastDestSheet.RemoveListStyle(def, true);
        }
        deleteList.Clear();

#ifdef wxHAVE_RICHTEXT2
        /// BOXES
        for (i = 0; i < fastDestSheet.GetBoxStyleCount(); i++)
        {
            wxRichTextBoxStyleDefinition* def = fastDestSheet.GetBoxStyle(i);
            if (!wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
                deleteList.Append(def);        
        }
        for (i = 0; i < deleteList.GetCount(); i++)
        {
            wxRichTextBoxStyleDefinition* def = (wxRichTextBoxStyleDefinition*) deleteList[i];
            fastDestSheet.RemoveBoxStyle(def, true);
        }
        deleteList.Clear();
#endif
    }

    size_t i;
    for (i = 0; i < sourceSheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sourceSheet->GetParagraphStyle(i);
        if (!automaticOnly || wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
        {
            wxRichTextParagraphStyleDefinition* existingDef = fastDestSheet.FindParagraphStyle(def->GetName());
            
            // Avoid duplication of names across different style types
            // TODO: want this?
            // if (!fastStyleSheet.FindCharacterStyle(def->GetName()) && !fastStyleSheet.FindListStyle(def->GetName()))
            {
                if (existingDef)
                {
                    if (overrideExisting)
                        (*existingDef) = (*def);
                }
                else
                    fastDestSheet.AddParagraphStyle(new wxRichTextParagraphStyleDefinition(*def));
            }
        }
    }
    for (i = 0; i < sourceSheet->GetListStyleCount(); i++)
    {
        wxRichTextListStyleDefinition* def = sourceSheet->GetListStyle(i);        
        if (!automaticOnly || wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
        {
            wxRichTextListStyleDefinition* existingDef = fastDestSheet.FindListStyle(def->GetName());
            
            // Avoid duplication of names across different style types
            // TODO
            // if (!fastStyleSheet.FindCharacterStyle(def->GetName()) && !fastStyleSheet.FindParagraphStyle(def->GetName()))
            {
                if (existingDef)
                {
                    if (overrideExisting)
                        (*existingDef) = (*def);
                }
                else
                    fastDestSheet.AddListStyle(new wxRichTextListStyleDefinition(*def));
            }
        }
    }
#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < sourceSheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = sourceSheet->GetBoxStyle(i);
        if (!automaticOnly || wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
        {
            wxRichTextBoxStyleDefinition* existingDef = fastDestSheet.FindBoxStyle(def->GetName());
            
            // Avoid duplication of names across different style types
            // TODO
            // if (!fastStyleSheet.FindCharacterStyle(def->GetName()) && !fastStyleSheet.FindParagraphStyle(def->GetName()))
            {
                if (existingDef)
                {
                    if (overrideExisting)
                        (*existingDef) = (*def);
                }
                else
                    fastDestSheet.AddBoxStyle(new wxRichTextBoxStyleDefinition(*def));
            }
        }
    }
#endif
    for (i = 0; i < sourceSheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = sourceSheet->GetCharacterStyle(i);
        if (!automaticOnly || wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))
        {
            wxRichTextCharacterStyleDefinition* existingDef = fastDestSheet.FindCharacterStyle(def->GetName());
            // Avoid duplication of names across different style types
            // TODO
            // if (!fastStyleSheet.FindParagraphStyle(def->GetName()) && !fastStyleSheet.FindListStyle(def->GetName()))
            {
                if (existingDef )
                {
                    if (overrideExisting)
                        (*existingDef) = (*def);
                }
                else
                    fastDestSheet.AddCharacterStyle(new wxRichTextCharacterStyleDefinition(*def));
            }
        }
    }

    return true;
}

// Append a buffer at the end of another buffer
bool RichTextUtilities::AppendBuffer(const wxRichTextParagraphLayoutBox& sourceBuffer, wxRichTextParagraphLayoutBox& destBuffer)
{
    wxRichTextObjectList::compatibility_iterator node = sourceBuffer.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        destBuffer.AppendChild(obj->Clone());

        node = node->GetNext();
    }

    return true;
}

// Insert a buffer in front of this object
bool RichTextUtilities::InsertBuffer(const wxRichTextParagraphLayoutBox& sourceBuffer, wxRichTextParagraphLayoutBox& destBuffer, wxRichTextObject* insertBefore)
{
    wxRichTextObjectList::compatibility_iterator node = sourceBuffer.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        if (insertBefore)
            destBuffer.InsertChild(obj->Clone(), insertBefore);
        else
            destBuffer.AppendChild(obj->Clone());

        node = node->GetNext();
    }

    return true;
}

// Prepend text before a paragraph
bool RichTextUtilities::PrependParagraphText(wxRichTextParagraph* para, const wxString& text)
{
    wxRichTextPlainText* plainText = new wxRichTextPlainText(text, para);
    wxRichTextObject* obj = NULL;
    if (para->GetChildren().GetCount() > 0)
        obj = para->GetChildren().Item(0)->GetData();
    para->InsertChild(plainText, obj);
    return true;
}

// Append text at end of paragraph
bool RichTextUtilities::AppendParagraphText(wxRichTextParagraph* para, const wxString& text)
{
    wxRichTextPlainText* plainText = new wxRichTextPlainText(text, para);
    para->AppendChild(plainText);
    return true;
}

// Append text as a whole paragraph, with optional paragraph style
bool RichTextUtilities::AppendParagraphText(wxRichTextParagraphLayoutBox& buffer, const wxString& text, const wxString& style)
{
    wxString text1(text);
#ifdef __WXMSW__
    text1.Replace(wxT("\r"), wxEmptyString);
#endif
    wxArrayString arr = DataUtilities::StringToArray(text1, wxT("\n"));
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        wxRichTextParagraph* para = new wxRichTextParagraph;
        buffer.AppendChild(para);
        wxRichTextPlainText* plainText = new wxRichTextPlainText(arr[i], para);
        para->AppendChild(plainText);
        
        if (!style.IsEmpty())
            para->GetAttributes().SetParagraphStyleName(style);
    }
    return true;
}

// Prepend a paragraph at the start of a buffer
bool RichTextUtilities::PrependParagraph(wxRichTextParagraphLayoutBox& buffer, wxRichTextParagraph* para)
{
    wxRichTextObject* obj = NULL;
    if (buffer.GetChildren().GetCount() > 0)
        obj = buffer.GetChildren().Item(0)->GetData();
    buffer.InsertChild(para, obj);
    return true;
}

// Append a paragraph to a buffer
bool RichTextUtilities::AppendParagraph(wxRichTextParagraphLayoutBox& buffer, wxRichTextParagraph* para)
{
    buffer.AppendChild(para);
    return true;
}

// Find the next child in the buffer
wxRichTextObject* RichTextUtilities::GetNextSibling(wxRichTextObject* obj)
{
    if (!obj->GetParent())
        return NULL;

    wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
    if (parent)
    {
        wxRichTextObjectList::compatibility_iterator pnode = parent->GetChildren().Find(obj);
        if (pnode && pnode->GetNext())
            return pnode->GetNext()->GetData();
    }
    return NULL;
}

// Find the previous sibling in the buffer
wxRichTextObject* RichTextUtilities::GetPreviousSibling(wxRichTextObject* obj)
{
    if (!obj->GetParent())
        return NULL;

    wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
    if (parent)
    {
        wxRichTextObjectList::compatibility_iterator pnode = parent->GetChildren().Find(obj);
        if (pnode && pnode->GetPrevious())
            return pnode->GetPrevious()->GetData();
    }
    return NULL;
}

// Find the next non-empty and non-bookmark sibling
wxRichTextObject* RichTextUtilities::GetNextNonEmptySibling(wxRichTextObject* obj)
{
    wxRichTextObject* o = obj;

    do
    {
        o = GetNextSibling(o);
    } while (o && ((o->IsKindOf(CLASSINFO(wxRichTextPlainText)) && o->IsEmpty())
                   ||
                   wxRichTextSpecialObject::IsSpecialObject(o, wxT("bookmark")))
            );

    return o;
}

// Find the previous non-empty and non-bookmark sibling in the buffer
wxRichTextObject* RichTextUtilities::GetPreviousNonEmptySibling(wxRichTextObject* obj)
{
    wxRichTextObject* o = obj;

    do
    {
        o = GetPreviousSibling(o);
    } while (o && ((o->IsKindOf(CLASSINFO(wxRichTextPlainText)) && o->IsEmpty())
                   ||
                   wxRichTextSpecialObject::IsSpecialObject(o, wxT("bookmark")))
            );

    return o;
}

// Returns the first paragraph in the buffer
wxRichTextParagraph* RichTextUtilities::GetFirstParagraph(wxRichTextParagraphLayoutBox& buffer)
{
    if (buffer.GetChildCount() > 0)
        return wxDynamicCast(buffer.GetChild(0), wxRichTextParagraph);
    else
        return NULL;
}

// Returns the last paragraph in the buffer
wxRichTextParagraph* RichTextUtilities::GetLastParagraph(wxRichTextParagraphLayoutBox& buffer)
{
    if (buffer.GetChildCount() > 0)
        return wxDynamicCast(buffer.GetChild(buffer.GetChildCount()-1), wxRichTextParagraph);
    else
        return NULL;
}

// Returns the first non-empty leaf object in the buffer, not taking into account nesting
wxRichTextObject* RichTextUtilities::GetFirstObject(wxRichTextParagraphLayoutBox& buffer)
{
    wxRichTextParagraph* para = GetFirstParagraph(buffer);
    if (para && para->GetChildCount() > 0)
    {
        // There may be a zero-length plain text object at the start. Ignore this.
        wxRichTextObject* obj = para->GetChild(0);
        wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
        if (textObj && textObj->GetText().IsEmpty())
        {
            if (para->GetChildCount() > 1)
                obj = para->GetChild(1);
        }
        return obj;
    }
    return NULL;
}

// Returns the last leaf object in the buffer, not taking into account nesting
wxRichTextObject* RichTextUtilities::GetLastObject(wxRichTextParagraphLayoutBox& buffer)
{
    wxRichTextParagraph* para = GetLastParagraph(buffer);
    if (para && para->GetChildCount() > 0)
    {
        wxRichTextObject* obj = para->GetChild(para->GetChildCount()-1);
        wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
        if (textObj && textObj->GetText().IsEmpty())
        {
            if (para->GetChildCount() > 1)
                obj = para->GetChild(para->GetChildCount()-2);
        }
        return obj;
    }
    return NULL;
}

// Find the first text object in the paragraph
wxRichTextPlainText* RichTextUtilities::GetFirstTextObject(wxRichTextParagraph* para, bool firstNonEmptyObject)
{
    wxRichTextObjectList::compatibility_iterator pnode = para->GetChildren().GetFirst();
    while (pnode)
    {
        wxRichTextPlainText* obj = wxDynamicCast(pnode->GetData(), wxRichTextPlainText);
        if (obj && (!firstNonEmptyObject || (firstNonEmptyObject && obj->GetText().Length() > 0)))
            return obj;
        pnode = pnode->GetNext();
    }
    return NULL;
}

// Find the last text object in the paragraph
wxRichTextPlainText* RichTextUtilities::GetLastTextObject(wxRichTextParagraph* para)
{
    wxRichTextObjectList::compatibility_iterator pnode = para->GetChildren().GetLast();
    while (pnode)
    {
        wxRichTextPlainText* obj = wxDynamicCast(pnode->GetData(), wxRichTextPlainText);
        if (obj)
            return obj;
        pnode = pnode->GetPrevious();
    }
    return NULL;
}

// Clesr the image data in the buffer, without deleting the image objects.
bool RichTextUtilities::ClearImageData(wxRichTextBuffer& buffer)
{
    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextImage* image = wxDynamicCast(it.GetCurrentObject(), wxRichTextImage);
        if (image)
            image->GetImageBlock().Clear();
#ifdef wxHAVE_RICHTEXT2
        wxRichTextImageField* imageField = wxDynamicCast(it.GetCurrentObject(), wxRichTextImageField);
        if (imageField)
            imageField->GetImageBlock().Clear();
#endif
        it.NextObject();
    }

    return true;
}

// Get the paragraph at the given position, not returning NULL (returning last para if necessary)
wxRichTextParagraph* RichTextUtilities::GetParagraphAtPositionSafe(wxRichTextCtrl* ctrl, long pos, bool caretPosition)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextParagraph* para = ctrl->GetFocusObject()->GetParagraphAtPosition(pos, caretPosition);
    if (!para)
    {
        if (ctrl->GetFocusObject()->GetChildCount() > 0)
        {
            para = wxDynamicCast(ctrl->GetFocusObject()->GetChild(ctrl->GetFocusObject()->GetChildCount()-1), wxRichTextParagraph);
        }
    }
#else
    wxRichTextParagraph* para = ctrl->GetBuffer().GetParagraphAtPosition(pos, caretPosition);
    if (!para)
    {
        if (ctrl->GetBuffer().GetChildCount() > 0)
        {
            para = wxDynamicCast(ctrl->GetBuffer().GetChild(ctrl->GetBuffer().GetChildCount()-1), wxRichTextParagraph);
        }
    }
#endif
    return para;
}

#ifdef wxHAVE_RICHTEXT2
// Copy the content between two tags to the given buffer. Fails if the tags have different parent containers.
bool RichTextUtilities::CopyContentBetweenTags(wxRichTextObject* startTag, wxRichTextObject* endTag,
        wxRichTextParagraphLayoutBox& destBuffer)
{
    if (!startTag || !endTag)
        return false;

    if (startTag->GetParentContainer() != endTag->GetParentContainer())
        return false;

    wxRichTextParagraph* parentParaStart = wxDynamicCast(startTag->GetParent(), wxRichTextParagraph);
    wxRichTextParagraph* parentParaEnd = wxDynamicCast(endTag->GetParent(), wxRichTextParagraph);
    if (!parentParaStart || !parentParaEnd)
        return false;

    wxRichTextCompositeObject* container = wxDynamicCast(parentParaStart->GetParent(), wxRichTextCompositeObject);
    if (!container)
        return false;

    bool foundEnd = false;
    wxRichTextObjectList::compatibility_iterator paraNode = container->GetChildren().Find(parentParaStart);
    while (paraNode && !foundEnd)
    {
        wxRichTextParagraph* para = wxDynamicCast(paraNode->GetData(), wxRichTextParagraph);
        if (para)
        {
            wxRichTextParagraph* newPara = new wxRichTextParagraph;
            newPara->GetAttributes() = para->GetAttributes();

            if (para == parentParaStart)
            {
                // Copy objects after the start tag
                wxRichTextObjectList::compatibility_iterator objNode = para->GetChildren().GetFirst();
                bool afterStart = false;
                while (objNode)
                {
                    bool isStartTag = (objNode->GetData() == startTag);
                    bool isEndTag = (objNode->GetData() == endTag);

                    if (afterStart && !isEndTag)
                        newPara->AppendChild(objNode->GetData()->Clone());

                    if (isStartTag)
                        afterStart = true;

                    if (isEndTag)
                    {
                        foundEnd = true;
                        break;
                    }

                    objNode = objNode->GetNext();
                }
            }
            
            if (!foundEnd && para == parentParaEnd)
            {
                // Copy objects until the end tag
                wxRichTextObjectList::compatibility_iterator objNode = para->GetChildren().GetFirst();
                while (objNode)
                {
                    bool isEndTag = (objNode->GetData() == endTag);

                    if (isEndTag)
                    {
                        foundEnd = true;
                        break;
                    }
                    else
                        newPara->AppendChild(objNode->GetData()->Clone());

                    objNode = objNode->GetNext();
                }
            }

            if (!foundEnd && para != parentParaStart && para != parentParaEnd)
            {
                newPara->Copy(*para);
            }

            if (newPara->GetChildCount() == 0 || IsOnlyWhiteSpace(newPara))
            {
                delete newPara;
            }
            else
                destBuffer.AppendChild(newPara);

        }
        paraNode = paraNode->GetNext();
    }

    return true;
}

// Delete the content between and including tags, and any empty paragraphs it leaves.
bool RichTextUtilities::DeleteContentBetweenTags(wxRichTextField* startTag, wxRichTextField* endTag, bool deleteWhiteSpacePara)
{
    if (!startTag || !endTag)
        return false;

    if (startTag->GetParentContainer() != endTag->GetParentContainer())
        return false;

    wxRichTextParagraph* parentParaStart = wxDynamicCast(startTag->GetParent(), wxRichTextParagraph);
    wxRichTextParagraph* parentParaEnd = wxDynamicCast(endTag->GetParent(), wxRichTextParagraph);
    if (!parentParaStart || !parentParaEnd)
        return false;

    wxRichTextCompositeObject* container = wxDynamicCast(parentParaStart->GetParent(), wxRichTextCompositeObject);
    if (!container)
        return false;

    bool foundEnd = false;
    wxRichTextObjectList::compatibility_iterator paraNode = container->GetChildren().Find(parentParaStart);
    while (paraNode && !foundEnd)
    {
        wxRichTextParagraph* para = wxDynamicCast(paraNode->GetData(), wxRichTextParagraph);
        wxRichTextObjectList::compatibility_iterator paraNext = paraNode->GetNext();
        if (para)
        {
            if (para == parentParaStart)
            {
                // Delete objects after the start tag
                wxRichTextObjectList::compatibility_iterator objNode = para->GetChildren().GetFirst();
                bool afterStart = false;
                while (objNode)
                {
                    wxRichTextObjectList::compatibility_iterator next = objNode->GetNext();

                    bool isStartTag = (objNode->GetData() == startTag);
                    bool isEndTag = (objNode->GetData() == endTag);
                    if (isStartTag)
                        afterStart = true;

                    if (afterStart)
                        para->RemoveChild(objNode->GetData(), true);

                    if (isEndTag)
                    {
                        foundEnd = true;
                        break;
                    }

                    objNode = next;
                }
            }
            
            if (!foundEnd && para == parentParaEnd)
            {
                // Delete objects until and including the end tag
                wxRichTextObjectList::compatibility_iterator objNode = para->GetChildren().GetFirst();
                while (objNode)
                {
                    wxRichTextObjectList::compatibility_iterator next = objNode->GetNext();
                    bool isEndTag = (objNode->GetData() == endTag);

                    para->RemoveChild(objNode->GetData(), true);
                    
                    if (isEndTag)
                    {
                        foundEnd = true;
                        break;
                    }

                    objNode = next;
                }
            }

            if (!foundEnd && para != parentParaStart && para != parentParaEnd)
            {
                para->DeleteChildren();
            }

            if (para->GetChildCount() == 0 || (deleteWhiteSpacePara && IsOnlyWhiteSpace(para)))
            {
                container->RemoveChild(para, true);
            }
        }

        paraNode = paraNext;
    }

    return true;
}

/// Copy the buffer, taking into account the control's selection or starting at the current caret position.
/// Preserve tags that affect the copied text. Or rather, eliminate tags with no pair.
bool RichTextUtilities::CopySelectionPreservingTags(wxRichTextCtrl* ctrl, wxRichTextBuffer& buffer)
{
    // If selection, or current position is in a sub-object, assume we only want to preserve content in this
    // container, for simplicity.

    wxRichTextRange range;
    wxRichTextParagraphLayoutBox* container = ctrl->GetFocusObject();
    if (!container)
        container = & ctrl->GetBuffer();

    if (ctrl->HasSelection())
        range = ctrl->GetSelectionRange();
    else
        range = wxRichTextRange(ctrl->GetInsertionPoint(), container->GetOwnRange().GetEnd());

    buffer.wxRichTextParagraphLayoutBox::Copy(* container);
    buffer.UpdateRanges();

    if (!(range == buffer.GetOwnRange()))
    {
        // Prune
        wxRichTextObject* firstObject = buffer.GetLeafObjectAtPosition(range.GetStart());
        wxRichTextObject* lastObject = buffer.GetLeafObjectAtPosition(range.GetEnd()-1);

        // Make sure we're at the top level, since the next step will assume it.
        while (firstObject && firstObject->GetParentContainer() != & buffer)
        {
            firstObject = firstObject->GetParent();
        }
        if (firstObject)
        {
            wxRichTextParagraph* firstPara = NULL;
            wxRichTextParagraph* lastPara = NULL;
            if (firstObject->IsKindOf(CLASSINFO(wxRichTextParagraph)))
                firstPara = wxDynamicCast(firstObject, wxRichTextParagraph);
            else
                firstPara = wxDynamicCast(firstObject->GetParent(), wxRichTextParagraph);

            if (lastObject->IsKindOf(CLASSINFO(wxRichTextParagraph)))
                lastPara = wxDynamicCast(lastObject, wxRichTextParagraph);
            else
                lastPara = wxDynamicCast(lastObject->GetParent(), wxRichTextParagraph);

            if (firstPara && lastPara)
            {
                bool deleting = true;
                wxRichTextObjectList::compatibility_iterator node = buffer.GetChildren().GetFirst();
                while (node)
                {
                    wxRichTextParagraph* p = wxDynamicCast(node->GetData(), wxRichTextParagraph);
                    node = node->GetNext();

                    if (p)
                    {
                        if (p == firstPara)
                        {
                            deleting = false;
                        }
                        else if (deleting)
                        {
                            // Remove
                            buffer.RemoveChild(p, true);
                        }

                        if (p == lastPara)
                        {
                            deleting = true;
                        }
                    }
                }

                // TODO: prune start and end of paragraph, and take into account tags.

                // Prune at the start of the first paragraph.
                node = firstPara->GetChildren().GetFirst();
                while (node)
                {
                    wxRichTextObject* o = node->GetData();
                    node = node->GetNext();

                    if (o == firstObject)
                        break;

                    // Remove
                    firstPara->RemoveChild(o, true);
                }

                // Prune at the end of the last paragraph.
                node = lastPara->GetChildren().GetFirst();
                deleting = false;
                while (node)
                {
                    wxRichTextObject* o = node->GetData();
                    node = node->GetNext();

                    if (o == lastObject)
                    {
                        deleting = true;
                    }
                    else
                    {
                        if (deleting)
                            lastPara->RemoveChild(o, true);
                    }
                }

                // Trim first and last text objects
                wxRichTextPlainText* firstPlainText = wxDynamicCast(firstObject, wxRichTextPlainText);
                wxRichTextPlainText* lastPlainText = wxDynamicCast(lastObject, wxRichTextPlainText);

                wxRichTextRange internalRange = range.ToInternal();

                if (firstPlainText||lastPlainText)
                {
                    int relativeSelStart = 0;
                    int relativeSelEnd = 0;
                    if (firstPlainText)
                        relativeSelStart = internalRange.GetStart() - firstPlainText->GetRange().GetStart();
                    if (lastPlainText)
                        relativeSelEnd = internalRange.GetEnd() - lastPlainText->GetRange().GetStart();

                    if (firstPlainText == lastPlainText)
                    {
                        firstPlainText->SetText(firstPlainText->GetText().Mid(relativeSelStart, (relativeSelEnd - relativeSelStart) + 1));
                    }
                    else
                    {
                        if (firstPlainText && internalRange.GetStart() > firstPlainText->GetRange().GetStart())
                            firstPlainText->SetText(firstPlainText->GetText().Mid(relativeSelStart));

                        if (lastPlainText && internalRange.GetEnd() < lastPlainText->GetRange().GetEnd())
                            lastPlainText->SetText(lastPlainText->GetText().Mid(0, relativeSelEnd+1));
                    }
                }
            }
        }
    }

    // Now eliminate any unpaired tags.
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextField* field = wxDynamicCast(it.GetCurrentObject(), wxRichTextField);
        if (field)
        {
            if (field->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes"))
            {
                if (!wxRichTextHTMLElementTemplate::FindStartTagById(field))
                    it.DeleteCurrentObject();
            }
            else if (field->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))
            {
                if (wxRichTextHTMLElementTemplate::RequiresEndTag(field) && !wxRichTextHTMLElementTemplate::FindEndTagById(field))
                    it.DeleteCurrentObject();
            }
        }

        it.NextObject();
    }

    return true;
}

// Make a unique tag id
wxString RichTextUtilities::MakeTagId()
{
    return DataUtilities::DecToHex4(rand() % 65535) + DataUtilities::DecToHex4(rand() % 65535) + DataUtilities::DecToHex4(rand() % 65535);
 }

// Make tag ids unique, for example for pasted content that should not duplicate other ids.
int RichTextUtilities::MakeTagIdsUnique(wxRichTextBuffer& buffer)
{
    int changeCount = 0;
    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        wxRichTextField* field = wxDynamicCast(obj, wxRichTextField);

        if (field && field->GetProperties().HasProperty(wxT("StartTag")) && field->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))
        {
            wxString tagId = field->GetProperties().GetPropertyString(wxT("TagId"));
            if (!tagId.IsEmpty())
            {
                wxString newTagId = MakeTagId();
                wxRichTextField* endTag = wxRichTextHTMLElementTemplate::FindEndTagById(field);
                if (endTag)
                    endTag->GetProperties().SetProperty(wxT("TagId"), newTagId);
                field->GetProperties().SetProperty(wxT("TagId"), newTagId);

                changeCount ++;
            }
        }
        else if (wxRichTextSpecialObject::IsBufferObject(obj))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            int subChangeCount = MakeTagIdsUnique(objBuffer);
            if (subChangeCount > 0)
            {
                info.CopyFromBuffer(objBuffer);
                info.CopyTo(specialObject);
                specialObject.Apply(obj);
            }

            changeCount += subChangeCount;
        }

        it.NextObject();
    }
    return changeCount;
}

#endif

// Merge the specific section's style sheet into the global merged style sheet,
// and also correct the buffer to refer to styles in the global merged style sheet
// (so we can solve style name clashes)
bool RichTextUtilities::MergeStyleSheetAndFixBuffer(wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet /* global sheet */, wxRichTextStyleSheet* sectionSheet /* the specific section sheet */,
                            bool automaticStyles, bool extraSearch)
{
    wxArrayString oldParagraphStyleNames, newParagraphStyleNames;
    wxArrayString oldCharacterStyleNames, newCharacterStyleNames;
    wxArrayString oldBoxStyleNames, newBoxStyleNames;
    wxArrayString oldListStyleNames, newListStyleNames;

    MergeStyleSheet(sheet, sectionSheet, oldParagraphStyleNames, newParagraphStyleNames,
                        oldCharacterStyleNames, newCharacterStyleNames,
                        oldBoxStyleNames, newBoxStyleNames,
                        oldListStyleNames, newListStyleNames,
                        automaticStyles, extraSearch
                        );

    FixBuffer(buffer, oldParagraphStyleNames, newParagraphStyleNames, oldCharacterStyleNames, newCharacterStyleNames,
        oldBoxStyleNames, newBoxStyleNames, oldListStyleNames, newListStyleNames);

    return true;
}

// Merge the specific section's style sheet into the global merged style sheet,
// and also correct the buffers to refer to styles in the global merged style sheet
// (so we can solve style name clashes)
bool RichTextUtilities::MergeStyleSheetAndFixBuffers(wxList& buffers, wxRichTextStyleSheet* sheet /* global sheet */, wxRichTextStyleSheet* sectionSheet /* the specific section sheet */,
                            bool automaticStyles, bool extraSearch)
{
    wxArrayString oldParagraphStyleNames, newParagraphStyleNames;
    wxArrayString oldCharacterStyleNames, newCharacterStyleNames;
    wxArrayString oldBoxStyleNames, newBoxStyleNames;
    wxArrayString oldListStyleNames, newListStyleNames;

    MergeStyleSheet(sheet, sectionSheet, oldParagraphStyleNames, newParagraphStyleNames,
                        oldCharacterStyleNames, newCharacterStyleNames,
                        oldBoxStyleNames, newBoxStyleNames,
                        oldListStyleNames, newListStyleNames,
                        automaticStyles, extraSearch
                        );

    size_t i;
    for (i = 0; i < buffers.GetCount(); i++)
    {
        wxRichTextBuffer* buffer = (wxRichTextBuffer*) buffers[i];

        FixBuffer(*buffer, oldParagraphStyleNames, newParagraphStyleNames, oldCharacterStyleNames, newCharacterStyleNames,
                    oldBoxStyleNames, newBoxStyleNames, oldListStyleNames, newListStyleNames);
    }

    return true;
}

// Are the level attributes the same?
bool RichTextUtilities::ListLevelsEq(wxRichTextListStyleDefinition* def1, wxRichTextListStyleDefinition* def2)
{
    if (def1->GetLevelCount() != def2->GetLevelCount())
        return false;
    int i;
    for (i = 0; i < def1->GetLevelCount(); i++)
    {
        if (!((*def1->GetLevelAttributes(i)) == (*def2->GetLevelAttributes(i))))
            return false;
    }
    return true;
}

// Merge the specific section's style sheet into the global merged style sheet,
// collecting style rename arrays.
bool RichTextUtilities::MergeStyleSheet(wxRichTextStyleSheet* sheet /* global sheet */, wxRichTextStyleSheet* sectionSheet /* the specific section sheet */,
                                        wxArrayString& oldParagraphStyleNames,
                                        wxArrayString& newParagraphStyleNames,
                                        wxArrayString& oldCharacterStyleNames,
                                        wxArrayString& newCharacterStyleNames,
                                        wxArrayString& oldBoxStyleNames,
                                        wxArrayString& newBoxStyleNames,
                                        wxArrayString& oldListStyleNames,
                                        wxArrayString& newListStyleNames,
                                        bool automaticStyles,
                                        bool extraSearch)
{
    wxRichTextFastStyleSheet fastSheet(sheet);

    // Make a record of which styles were only in sectionSheet, so we can then
    // fix any parent style names that should use new names, if any.
    wxArrayString paragraphStylesOnlyInSection, characterStylesOnlyInSection, listStylesOnlyInSection, boxStylesOnlyInSection;

    // Add in any styles, resolving any clashes with existing styles, taking into account
    // differences in attributes. This function deals with either automatic styles, or
    // non-automatic styles, but not both at the same time.

    size_t i;
    for (i = 0; i < sectionSheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sectionSheet->GetParagraphStyle(i);
        if (((automaticStyles && wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName())) ||
           (!automaticStyles && !wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))) &&
            oldParagraphStyleNames.Index(def->GetName()) == wxNOT_FOUND)
        {
            wxString originalName = def->GetName();
            wxString currentName = originalName;
            wxRichTextAttr attr1 = def->GetStyleMergedWithBase(sheet);
            attr1.SetFlags(attr1.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

            wxRichTextAttr attr1Relaxed = attr1;
            attr1Relaxed.SetFlags(attr1Relaxed.GetFlags() & ~wxTEXT_ATTR_FONT_FACE);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            wxRichTextAdvancedAttr attrAdvanced1 = RichTextUtilities::GetAdvancedStyleMergedWithBase(sheet, def);
#endif

            int counter = 1;
            bool done = false;

            if (!fastSheet.FindParagraphStyle(originalName))
                paragraphStylesOnlyInSection.Add(originalName);

            // We'll get out of the loop if (a) we didn't find an existing definition,
            // or (b) we found an existing style that matches our attributes.
            while (!done)
            {
                wxRichTextParagraphStyleDefinition* existingDef = fastSheet.FindParagraphStyle(currentName);
                if (existingDef)
                {
                    wxRichTextAttr attr2 = existingDef->GetStyleMergedWithBase(sheet);
                    attr2.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

                    wxRichTextAttr attr2Relaxed = attr2;
                    attr2Relaxed.SetFlags(attr2Relaxed.GetFlags() & ~wxTEXT_ATTR_FONT_FACE);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                    wxRichTextAdvancedAttr attrAdvanced2 = RichTextUtilities::GetAdvancedStyleMergedWithBase(sheet, existingDef);
#endif
#ifdef __WXDEBUG__
                    wxString attr1Text = wxAutomaticStylesHelper::DoCreateAutoStyleName(attr1Relaxed, wxEmptyString);
                    wxString attr2Text = wxAutomaticStylesHelper::DoCreateAutoStyleName(attr2Relaxed, wxEmptyString);
#endif

                    // If the attributes are (largely) the same, we can simply use the existing style.
                    // If they are not the same, but the name was the same, then we need to substitute
                    // another definition.
                    if ((attr1Relaxed == attr2Relaxed)
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                        && (attrAdvanced1 == attrAdvanced2)
#endif
                        )
                    {
                        // OK, no need to make a new one.
                        if (currentName == originalName)
                        {
                            // No need for a substitution
                        }
                        else
                        {
                            oldParagraphStyleNames.Add(originalName);
                            newParagraphStyleNames.Add(currentName);
                        }
                        done = true;
                        break;
                    }
                    else
                    {
                        wxString originalNameRoot = originalName;
                        int idx = originalNameRoot.Find(wxT('_'));
                        if (idx && idx > 0)
                            originalNameRoot = originalNameRoot.BeforeFirst(wxT('_'));

                        if (!automaticStyles && extraSearch)
                        {
                            // See if any similarly named styles match
                            size_t j;
                            size_t c = fastSheet.GetParagraphStyleCount();
                            for (j = 0; j < c; j++)
                            {
                                wxRichTextParagraphStyleDefinition* d = fastSheet.GetParagraphStyle(j);
                                if ((d->GetName().Find(wxT('_')) != wxNOT_FOUND) &&
                                    (d->GetName().BeforeFirst(wxT('_')) == originalNameRoot))
                                {
                                    wxRichTextAttr attr3 = d->GetStyleMergedWithBase(sheet);
                                    attr3.SetFlags(attr3.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                    wxRichTextAdvancedAttr attrAdvanced3 = RichTextUtilities::GetAdvancedStyleMergedWithBase(sheet, d);
#endif
                                    if ((attr1 == attr3)
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                        && (attrAdvanced1 == attrAdvanced3)
#endif
                                        )
                                    {
                                        oldParagraphStyleNames.Add(originalName);
                                        newParagraphStyleNames.Add(d->GetName());
                                        done = true;
                                        break;
                                    }
                                }
                            }
                        }

                        if (!done)
                        {
                            do
                            {
                                currentName = wxString::Format(wxT("%s_%d"), originalNameRoot.c_str(), counter);
#ifdef __WXDEBUG__
                                if (counter > 50)
                                {
                                    int k = 0;
                                    k ++;
                                }
#endif
                                counter ++;
                            }
                            while (fastSheet.FindParagraphStyle(currentName));
                        }
                    }
                }
                else
                {
                    break;
                }
            }
            if (!done)
            {
                wxRichTextParagraphStyleDefinition* newDef = new wxRichTextParagraphStyleDefinition(* def);
                newDef->SetName(currentName);
                fastSheet.AddParagraphStyle(newDef);
                if (currentName != originalName)
                {
                    oldParagraphStyleNames.Add(originalName);
                    newParagraphStyleNames.Add(currentName);
                    paragraphStylesOnlyInSection.Add(currentName);
                }
            }
        }
    }

    for (i = 0; i < sectionSheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = sectionSheet->GetCharacterStyle(i);
        if (((automaticStyles && wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName())) ||
           (!automaticStyles && !wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))) &&
            oldCharacterStyleNames.Index(def->GetName()) == wxNOT_FOUND)
        {
            wxString originalName = def->GetName();
            wxString currentName = originalName;
            wxRichTextAttr attr1 = def->GetStyleMergedWithBase(sheet);
            attr1.SetFlags(attr1.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
            wxRichTextAdvancedAttr attrAdvanced1 = RichTextUtilities::GetAdvancedStyleMergedWithBase(sheet, def);
#endif

            int counter = 1;
            bool done = false;

            if (!fastSheet.FindCharacterStyle(originalName))
                characterStylesOnlyInSection.Add(originalName);

            // We'll get out of the loop if (a) we didn't find an existing definition,
            // or (b) we found an existing style that matches our attributes.
            while (!done)
            {
                wxRichTextCharacterStyleDefinition* existingDef = fastSheet.FindCharacterStyle(currentName);
                if (existingDef)
                {
                    wxRichTextAttr attr2 = existingDef->GetStyleMergedWithBase(sheet);
                    attr2.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                    wxRichTextAdvancedAttr attrAdvanced2 = RichTextUtilities::GetAdvancedStyleMergedWithBase(sheet, existingDef);
#endif

                    // If the attributes are the same, we can simply use the existing style.
                    // If they are not the same, but the name was the same, then we need to substitute
                    // another definition.
                    if ((attr1 == attr2)
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                        && (attrAdvanced1 == attrAdvanced2)
#endif
                        )
                    {
                        // OK, no need to make a new one.
                        if (currentName == originalName)
                        {
                            // No need for a substitution
                        }
                        else
                        {
                            oldCharacterStyleNames.Add(originalName);
                            newCharacterStyleNames.Add(currentName);
                        }
                        done = true;
                        break;
                    }
                    else
                    {
                        wxString originalNameRoot = originalName;
                        int idx = originalNameRoot.Find(wxT('_'));
                        if (idx && idx > 0)
                            originalNameRoot = originalNameRoot.BeforeFirst(wxT('_'));

                        if (!automaticStyles && extraSearch)
                        {
                            // See if any similarly named styles match
                            size_t j;
                            size_t c = fastSheet.GetCharacterStyleCount();
                            for (j = 0; j < c; j++)
                            {
                                wxRichTextCharacterStyleDefinition* d = fastSheet.GetCharacterStyle(j);
                                if ((d->GetName().Find(wxT('_')) != wxNOT_FOUND) &&
                                    (d->GetName().BeforeFirst(wxT('_')) == originalNameRoot))
                                {
                                    wxRichTextAttr attr3 = d->GetStyleMergedWithBase(sheet);
                                    attr3.SetFlags(attr3.GetFlags() & ~wxTEXT_ATTR_CHARACTER_STYLE_NAME);
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                    wxRichTextAdvancedAttr attrAdvanced3 = RichTextUtilities::GetAdvancedStyleMergedWithBase(sheet, d);
#endif
                                    if ((attr1 == attr3)
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                                        && (attrAdvanced1 == attrAdvanced3)
#endif
                                        )
                                    {
                                        oldCharacterStyleNames.Add(originalName);
                                        newCharacterStyleNames.Add(d->GetName());
                                        done = true;
                                        break;
                                    }
                                }
                            }
                        }

                        if (!done)
                        {
                            do
                            {
                                currentName = wxString::Format(wxT("%s_%d"), originalNameRoot.c_str(), counter);
                                counter ++;
                            }
                            while (fastSheet.FindCharacterStyle(currentName));
                        }
                    }
                }
                else
                {
                    break;
                }
            }
            if (!done)
            {
                wxRichTextCharacterStyleDefinition* newDef = new wxRichTextCharacterStyleDefinition(* def);
                newDef->SetName(currentName);
                fastSheet.AddCharacterStyle(newDef);
                if (currentName != originalName)
                {
                    oldCharacterStyleNames.Add(originalName);
                    newCharacterStyleNames.Add(currentName);
                    characterStylesOnlyInSection.Add(currentName);
                }
            }
        }
    }

    for (i = 0; i < sectionSheet->GetListStyleCount(); i++)
    {
        wxRichTextListStyleDefinition* def = sectionSheet->GetListStyle(i);
        if (((automaticStyles && wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName())) ||
           (!automaticStyles && !wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))) &&
            oldListStyleNames.Index(def->GetName()) == wxNOT_FOUND)
        {
            wxString originalName = def->GetName();
            wxString currentName = originalName;
            wxRichTextAttr attr1 = def->GetStyleMergedWithBase(sheet);
            attr1.SetFlags(attr1.GetFlags() & ~wxTEXT_ATTR_LIST_STYLE_NAME);
            int counter = 1;
            bool done = false;

            if (!fastSheet.FindListStyle(originalName))
                listStylesOnlyInSection.Add(originalName);

            // We'll get out of the loop if (a) we didn't find an existing definition,
            // or (b) we found an existing style that matches our attributes.
            while (!done)
            {
                wxRichTextListStyleDefinition* existingDef = fastSheet.FindListStyle(currentName);
                if (existingDef)
                {
                    wxRichTextAttr attr2 = existingDef->GetStyleMergedWithBase(sheet);
                    attr2.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_LIST_STYLE_NAME);

                    // If the attributes are the same, we can simply use the existing style.
                    // If they are not the same, but the name was the same, then we need to substitute
                    // another definition.
                    if (attr1 == attr2 && ListLevelsEq(def, existingDef))
                    {
                        // OK, no need to make a new one.
                        if (currentName == originalName)
                        {
                            // No need for a substitution
                        }
                        else
                        {
                            oldListStyleNames.Add(originalName);
                            newListStyleNames.Add(currentName);
                        }
                        done = true;
                        break;
                    }
                    else
                    {
                        wxString originalNameRoot = originalName;
                        int idx = originalNameRoot.Find(wxT('_'));
                        if (idx && idx > 0)
                            originalNameRoot = originalNameRoot.BeforeFirst(wxT('_'));

                        if (!automaticStyles && extraSearch)
                        {
                            // See if any similarly named styles match
                            size_t j;
                            size_t c = fastSheet.GetListStyleCount();
                            for (j = 0; j < c; j++)
                            {
                                wxRichTextListStyleDefinition* d = fastSheet.GetListStyle(j);
                                if ((d->GetName().Find(wxT('_')) != wxNOT_FOUND) &&
                                    (d->GetName().BeforeFirst(wxT('_')) == originalNameRoot))
                                {
                                    wxRichTextAttr attr3 = d->GetStyleMergedWithBase(sheet);
                                    attr3.SetFlags(attr3.GetFlags() & ~wxTEXT_ATTR_LIST_STYLE_NAME);
                                    if (attr1 == attr3 && ListLevelsEq(def, d))
                                    {
                                        oldListStyleNames.Add(originalName);
                                        newListStyleNames.Add(d->GetName());
                                        done = true;
                                        break;
                                    }
                                }
                            }
                        }

                        if (!done)
                        {
                            do
                            {
                                currentName = wxString::Format(wxT("%s_%d"), originalNameRoot.c_str(), counter);
#ifdef __WXDEBUG__
                                if (counter > 50)
                                {
                                    int k = 0;
                                    k ++;
                                }
#endif
                                counter ++;
                            }
                            while (fastSheet.FindListStyle(currentName));
                        }
                    }
                }
                else
                {
                    break;
                }
            }
            if (!done)
            {
                wxRichTextListStyleDefinition* newDef = new wxRichTextListStyleDefinition(* def);
                newDef->SetName(currentName);
                fastSheet.AddListStyle(newDef);
                if (currentName != originalName)
                {
                    oldListStyleNames.Add(originalName);
                    newListStyleNames.Add(currentName);
                    listStylesOnlyInSection.Add(currentName);
                }
            }
        }
    }

#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < sectionSheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = sectionSheet->GetBoxStyle(i);
        if (((automaticStyles && wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName())) ||
           (!automaticStyles && !wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName()))) &&
            oldBoxStyleNames.Index(def->GetName()) == wxNOT_FOUND)
        {
            wxString originalName = def->GetName();
            wxString currentName = originalName;
            wxRichTextAttr attr1 = def->GetStyleMergedWithBase(sheet);
            attr1.GetTextBoxAttr().SetFlags(attr1.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
            int counter = 1;
            bool done = false;

            if (!fastSheet.FindBoxStyle(originalName))
                boxStylesOnlyInSection.Add(originalName);

            // We'll get out of the loop if (a) we didn't find an existing definition,
            // or (b) we found an existing style that matches our attributes.
            while (!done)
            {
                wxRichTextBoxStyleDefinition* existingDef = fastSheet.FindBoxStyle(currentName);
                if (existingDef)
                {
                    wxRichTextAttr attr2 = existingDef->GetStyleMergedWithBase(sheet);
                    attr2.GetTextBoxAttr().SetFlags(attr2.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);

                    // If the attributes are the same, we can simply use the existing style.
                    // If they are not the same, but the name was the same, then we need to substitute
                    // another definition.
                    if (attr1 == attr2)
                    {
                        // OK, no need to make a new one.
                        if (currentName == originalName)
                        {
                            // No need for a substitution
                        }
                        else
                        {
                            oldBoxStyleNames.Add(originalName);
                            newBoxStyleNames.Add(currentName);
                        }
                        done = true;
                        break;
                    }
                    else
                    {
                        wxString originalNameRoot = originalName;
                        int idx = originalNameRoot.Find(wxT('_'));
                        if (idx && idx > 0)
                            originalNameRoot = originalNameRoot.BeforeFirst(wxT('_'));

                        if (!automaticStyles && extraSearch)
                        {
                            // See if any similarly named styles match
                            size_t j;
                            size_t c = fastSheet.GetBoxStyleCount();
                            for (j = 0; j < c; j++)
                            {
                                wxRichTextBoxStyleDefinition* d = fastSheet.GetBoxStyle(j);
                                if ((d->GetName().Find(wxT('_')) != wxNOT_FOUND) &&
                                    (d->GetName().BeforeFirst(wxT('_')) == originalNameRoot))
                                {
                                    wxRichTextAttr attr3 = d->GetStyleMergedWithBase(sheet);
                                    attr3.GetTextBoxAttr().SetFlags(attr3.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
                                    if (attr1 == attr3)
                                    {
                                        oldBoxStyleNames.Add(originalName);
                                        newBoxStyleNames.Add(d->GetName());
                                        done = true;
                                        break;
                                    }
                                }
                            }
                        }

                        if (!done)
                        {
                            do
                            {
                                currentName = wxString::Format(wxT("%s_%d"), originalNameRoot.c_str(), counter);
                                counter ++;
                            }
                            while (fastSheet.FindBoxStyle(currentName));
                        }
                    }
                }
                else
                {
                    break;
                }
            }
            if (!done)
            {
                wxRichTextBoxStyleDefinition* newDef = new wxRichTextBoxStyleDefinition(* def);
                newDef->SetName(currentName);
                fastSheet.AddBoxStyle(newDef);
                if (currentName != originalName)
                {
                    oldBoxStyleNames.Add(originalName);
                    newBoxStyleNames.Add(currentName);
                }
            }
        }
    }
#endif

    if (!automaticStyles)
    {
        for (i = 0; i < paragraphStylesOnlyInSection.GetCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = fastSheet.FindParagraphStyle(paragraphStylesOnlyInSection[i]);
            if (def)
            {
                wxString baseName = def->GetBaseStyle();
                if (!baseName.IsEmpty())
                {
                    int idx = oldParagraphStyleNames.Index(baseName);
                    if (idx != wxNOT_FOUND)
                    {
                        wxString newName = newParagraphStyleNames[idx];
                        def->SetBaseStyle(newName);
                    }
                }
            }
        }

        for (i = 0; i < characterStylesOnlyInSection.GetCount(); i++)
        {
            wxRichTextCharacterStyleDefinition* def = fastSheet.FindCharacterStyle(characterStylesOnlyInSection[i]);
            if (def)
            {
                wxString baseName = def->GetBaseStyle();
                if (!baseName.IsEmpty())
                {
                    int idx = oldCharacterStyleNames.Index(baseName);
                    if (idx != wxNOT_FOUND)
                    {
                        wxString newName = newCharacterStyleNames[idx];
                        def->SetBaseStyle(newName);
                    }
                }
            }
        }

        for (i = 0; i < listStylesOnlyInSection.GetCount(); i++)
        {
            wxRichTextListStyleDefinition* def = fastSheet.FindListStyle(listStylesOnlyInSection[i]);
            if (def)
            {
                wxString baseName = def->GetBaseStyle();
                if (!baseName.IsEmpty())
                {
                    int idx = oldListStyleNames.Index(baseName);
                    if (idx != wxNOT_FOUND)
                    {
                        wxString newName = newListStyleNames[idx];
                        def->SetBaseStyle(newName);
                    }
                }
            }
        }

#ifdef wxHAVE_RICHTEXT2
        for (i = 0; i < boxStylesOnlyInSection.GetCount(); i++)
        {
            wxRichTextBoxStyleDefinition* def = fastSheet.FindBoxStyle(boxStylesOnlyInSection[i]);
            if (def)
            {
                wxString baseName = def->GetBaseStyle();
                if (!baseName.IsEmpty())
                {
                    int idx = oldBoxStyleNames.Index(baseName);
                    if (idx != wxNOT_FOUND)
                    {
                        wxString newName = newBoxStyleNames[idx];
                        def->SetBaseStyle(newName);
                    }
                }
            }
        }
#endif
    }

    return true;
}

bool RichTextUtilities::FixBuffer(wxRichTextParagraphLayoutBox& box,
                                                  const wxArrayString& oldParagraphStyleNames, const wxArrayString& newParagraphStyleNames,
                                                  const wxArrayString& oldCharacterStyleNames, const wxArrayString& newCharacterStyleNames,
                                                  const wxArrayString& oldBoxStyleNames, const wxArrayString& newBoxStyleNames,
                                                  const wxArrayString& oldListStyleNames, const wxArrayString& newListStyleNames
                                                  )
{
    if (oldParagraphStyleNames.GetCount() > 0 || oldCharacterStyleNames.GetCount() > 0 || oldListStyleNames.GetCount() > 0 ||
        oldBoxStyleNames.GetCount() > 0)
    {
        wxRichTextIterator it(& box);
        it.FirstParagraph();
        while (it.HasParagraph())
        {
            wxRichTextParagraph* para = it.GetCurrentParagraph();
            if (para)
            {
                if (para->GetAttributes().HasParagraphStyleName())
                {
                    int idx = oldParagraphStyleNames.Index(para->GetAttributes().GetParagraphStyleName());
                    if (idx != wxNOT_FOUND)
                        para->GetAttributes().SetParagraphStyleName(newParagraphStyleNames[idx]);
                }

                if (para->GetAttributes().HasListStyleName())
                {
                    int idx = oldListStyleNames.Index(para->GetAttributes().GetListStyleName());
                    if (idx != wxNOT_FOUND)
                        para->GetAttributes().SetListStyleName(newListStyleNames[idx]);
                }

                wxRichTextObjectList::compatibility_iterator cnode = para->GetChildren().GetFirst();
                while (cnode)
                {
                    wxRichTextObject* obj = wxDynamicCast(cnode->GetData(), wxRichTextObject);
#ifdef wxHAVE_RICHTEXT2
                    wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
#endif
                    wxRichTextObjectList::compatibility_iterator cnext = cnode->GetNext();
                    
#ifdef wxHAVE_RICHTEXT2
                    if (imageField)
                    {
                        // Process image field separately for efficiency, since we don't want to
                        // slow all processing down just in case obj is an image field.
                        wxRichTextAttr attr(GetAttributes(imageField));
                        if (attr.HasCharacterStyleName())
                        {
                            int idx = oldCharacterStyleNames.Index(attr.GetCharacterStyleName());
                            if (idx != wxNOT_FOUND)
                            {
                                attr.SetCharacterStyleName(newCharacterStyleNames[idx]);
                                SetAttributes(imageField, attr);
                            }
                        }
                        if (attr.GetTextBoxAttr().HasBoxStyleName())
                        {
                            int idx = oldBoxStyleNames.Index(attr.GetTextBoxAttr().GetBoxStyleName());
                            if (idx != wxNOT_FOUND)
                            {
                                attr.GetTextBoxAttr().SetBoxStyleName(newBoxStyleNames[idx]);
                                SetAttributes(imageField, attr);
                            }
                        }
                    }
                    else
#endif
                    if (obj)
                    {
                        if (obj->GetAttributes().HasCharacterStyleName())
                        {
                            int idx = oldCharacterStyleNames.Index(obj->GetAttributes().GetCharacterStyleName());
                            if (idx != wxNOT_FOUND)
                                obj->GetAttributes().SetCharacterStyleName(newCharacterStyleNames[idx]);
                        }

#ifdef wxHAVE_RICHTEXT2
                        if (obj->GetAttributes().GetTextBoxAttr().HasBoxStyleName())
                        {
                            int idx = oldBoxStyleNames.Index(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName());
                            if (idx != wxNOT_FOUND)
                                obj->GetAttributes().GetTextBoxAttr().SetBoxStyleName(newBoxStyleNames[idx]);
                        }
#endif

                        if (wxRichTextSpecialObject::IsSpecialObject(obj))
                        {
                            wxRichTextSpecialObject specialObject(obj);
                            if (specialObject.GetName() == wxT("footnote"))
                            {
                                // Avoid empty text fragments
                                if (obj->IsKindOf(CLASSINFO(wxRichTextImage))
#ifdef wxHAVE_RICHTEXT2
                                    || obj->IsKindOf(CLASSINFO(wxRichTextField))
#endif
                                    )
                                {
                                    wxRichTextFootnote footnote(true, specialObject);

                                    FixBuffer(footnote.GetParagraphs(),
                                        oldParagraphStyleNames, newParagraphStyleNames,
                                        oldCharacterStyleNames, newCharacterStyleNames,
                                        oldBoxStyleNames, newBoxStyleNames,
                                        oldListStyleNames, newListStyleNames);

                                    footnote.CopyTo(specialObject);
                                    specialObject.Apply(obj);
                                }
                            }
                        }
                    }
                    
                    cnode = cnext;
                }
            }
            it.NextParagraph();
        }
    }
    return true;
}

/// Given source buffer (e.g. clipboard contents), destination buffer, a user style sheet (e.g. current project style sheet),
/// the clipboard style sheet, and the current document style sheet, updates the source buffer style names
/// and adds new automatic styles to the current document style sheet if necessary.
/// Suitable for clipboard operations and more comprehensive than other Merge... functions.
/// Can call this with multiple clipboard source buffers, and will look in each one for styles
/// that need to be merged.
/// Note that is more suited to internal copying than merging from imported content, because
/// it assumes styles are going to be the same for a given name - not necessarily true
/// even for clipboard operations, if we're copying from a different project.
bool RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles(
                    wxRichTextStyleSheet* sourceSheet,
                  wxRichTextBuffer& sourceBuffer,
                  wxRichTextStyleSheet* projectStyleSheet /* no auto styles */,
                  wxRichTextStyleSheet* mergedStyleSheet /* contains project styles + auto styles */)
{
    if (!sourceSheet)
        return false;

    wxArrayString mappingParaFrom, mappingParaTo;
    wxArrayString mappingCharFrom, mappingCharTo;
    wxArrayString mappingBoxFrom, mappingBoxTo;
    wxArrayString mappingListFrom, mappingListTo;

    wxAutomaticStylesHelper helper;

    int changeCount1 = RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles_CollectMappings(
                    sourceSheet,
                    sourceBuffer,
                    projectStyleSheet /* no auto styles */,
                    mergedStyleSheet /* contains project styles + auto styles */,
                    mappingParaFrom, mappingParaTo,
                    mappingCharFrom, mappingCharTo,
                    mappingBoxFrom, mappingBoxTo,
                    mappingListFrom, mappingListTo);

    // Now change styles in destination buffer, if they have changed
    int changeCount2 = RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles_ApplyMappings(
                    sourceSheet,
                    sourceBuffer,
                    projectStyleSheet /* no auto styles */,
                    mergedStyleSheet /* contains project styles + auto styles */,
                    mappingParaFrom, mappingParaTo,
                    mappingCharFrom, mappingCharTo,
                    mappingBoxFrom, mappingBoxTo,
                    mappingListFrom, mappingListTo);

    return (changeCount1 + changeCount2) > 0;
}

// Helper for MergeStylesAndFixBufferIncludingNonAutomaticStyles: collects mappings between
// original styles and newly pasted styles, creating styles in the destination style sheet
// if necessary.
int RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles_CollectMappings(
                    wxRichTextStyleSheet* sourceSheet,
                    wxRichTextBuffer& sourceBuffer,
                    wxRichTextStyleSheet* projectStyleSheet /* no auto styles */,
                    wxRichTextStyleSheet* mergedStyleSheet /* contains project styles + auto styles */,
                    wxArrayString& mappingParaFrom, wxArrayString& mappingParaTo,
                    wxArrayString& mappingCharFrom, wxArrayString& mappingCharTo,
                    wxArrayString& mappingBoxFrom, wxArrayString& mappingBoxTo,
                    wxArrayString& mappingListFrom, wxArrayString& mappingListTo
                  )
{
    wxAutomaticStylesHelper helper;

    int changeCount = 0;

    wxRichTextIterator iterator(& sourceBuffer);
    iterator.FirstParagraph();
    while (iterator.HasParagraph())
    {
        wxRichTextParagraph* para = iterator.GetCurrentParagraph();
        if (para)
        {
            // Add style to destination style sheet
            if (para->GetAttributes().HasParagraphStyleName())
            {
                wxString paraStyleName = para->GetAttributes().GetParagraphStyleName();
                if (helper.IsAutomaticStyle(paraStyleName))
                {
                    wxRichTextParagraphStyleDefinition* def = sourceSheet->FindParagraphStyle(paraStyleName);
                    if (def)
                    {
                        // See whether we can reuse an automatic style in the existing document style sheet
                        wxRichTextAttr attr = def->GetStyle();
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                        wxRichTextAdvancedAttr advancedAttr(RichTextUtilities::GetAdvancedAttributes(def));
#endif

                        // Add the base styles
                        wxString immediateBaseStyle = def->GetBaseStyle();
                        changeCount += RichTextUtilities::AddParagraphBaseStyles(immediateBaseStyle, sourceSheet, projectStyleSheet, mergedStyleSheet);
                        
                        // We need to work on a merged style sheet if we're going to deal with the base style
                        // correctly. Then trigger joRichTextScrapContainerWindow::OnChangeStyleSheet to cause
                        // the new style(s) to be merged into the document style sheet. Take into account scaling.
                        bool createdNewStyle = false;
                        wxRichTextParagraphStyleDefinition* newOrExistingStyle =
                            helper.FindOrCreateAutoParagraphStyle(mergedStyleSheet, attr,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
                            advancedAttr,
#endif
                            immediateBaseStyle,
                            createdNewStyle, wxEmptyString);

                        // Add mapping of old styles to new, if they are different,
                        // and apply these to the destination buffer.

                        if (paraStyleName != newOrExistingStyle->GetName() &&
                            mappingParaFrom.Index(paraStyleName) == wxNOT_FOUND)
                        {
                            mappingParaFrom.Add(paraStyleName);
                            mappingParaTo.Add(newOrExistingStyle->GetName());
                        }

                        if (createdNewStyle)
                            changeCount ++;
                    }
                }
                else
                {
                    wxRichTextParagraphStyleDefinition* def = projectStyleSheet->FindParagraphStyle(paraStyleName);
                    if (def)
                    {
                        // Assume we want to use the style in the project style sheet, even if it's not entirely
                        // the same as the original. So do nothing.
                    }
                    else
                    {
                        wxRichTextParagraphStyleDefinition* originalDef = sourceSheet->FindParagraphStyle(paraStyleName);
                        if (originalDef)
                        {
                            projectStyleSheet->AddParagraphStyle(new wxRichTextParagraphStyleDefinition(* originalDef));

                            if (!mergedStyleSheet->FindParagraphStyle(paraStyleName))
                                mergedStyleSheet->AddParagraphStyle(new wxRichTextParagraphStyleDefinition(* originalDef));

                            changeCount ++;

                            // Add the base styles
                            wxString immediateBaseStyle = originalDef->GetBaseStyle();
                            changeCount += RichTextUtilities::AddParagraphBaseStyles(immediateBaseStyle, sourceSheet, projectStyleSheet, mergedStyleSheet);
                        }
                    }
                }
            }

            if (para->GetAttributes().HasListStyleName())
            {
                wxString listStyleName = para->GetAttributes().GetListStyleName();
                if (helper.IsAutomaticStyle(listStyleName))
                {
                    // No such thing at present
                }
                else
                {
                    wxRichTextListStyleDefinition* def = projectStyleSheet->FindListStyle(listStyleName);
                    if (def)
                    {
                        // Assume we want to use the style in the project style sheet, even if it's not entirely
                        // the same as the original. So do nothing.
                    }
                    else
                    {
                        wxRichTextListStyleDefinition* originalDef = sourceSheet->FindListStyle(listStyleName);
                        if (originalDef)
                        {
                            projectStyleSheet->AddListStyle(new wxRichTextListStyleDefinition(* originalDef));

                            if (!mergedStyleSheet->FindListStyle(listStyleName))
                                mergedStyleSheet->AddListStyle(new wxRichTextListStyleDefinition(* originalDef));

                            changeCount ++;
                            
                            // Add the base styles
                            wxString immediateBaseStyle = originalDef->GetBaseStyle();
                            changeCount += RichTextUtilities::AddListBaseStyles(immediateBaseStyle, sourceSheet, projectStyleSheet, mergedStyleSheet);
                        }
                    }
                }
            }
        }

        iterator.NextParagraph();
    }

    // Now do objects
    iterator.Reset(& sourceBuffer);
    iterator.FirstObject();
    while (iterator.HasObject())
    {
        wxRichTextObject* obj = iterator.GetCurrentObject();
        if (obj->GetAttributes().HasCharacterStyleName())
        {
            wxString charStyleName = obj->GetAttributes().GetCharacterStyleName();
            if (helper.IsAutomaticStyle(charStyleName))
            {
                wxRichTextCharacterStyleDefinition* def = sourceSheet->FindCharacterStyle(charStyleName);
                if (def)
                {
                    // See whether we can reuse an automatic style in the existing document style sheet
                    wxRichTextAttr attr = def->GetStyle();

                    // Add the base styles
                    wxString immediateBaseStyle = def->GetBaseStyle();
                    changeCount += RichTextUtilities::AddCharacterBaseStyles(immediateBaseStyle, sourceSheet, projectStyleSheet, mergedStyleSheet);
                    
                    // We need to work on a merged style sheet if we're going to deal with the base style
                    // correctly. Then trigger joRichTextScrapContainerWindow::OnChangeStyleSheet to cause
                    // the new style(s) to be merged into the document style sheet. Take into account scaling.
                    bool createdNewStyle = false;
                    wxRichTextCharacterStyleDefinition* newOrExistingStyle =
                        helper.FindOrCreateAutoCharacterStyle(mergedStyleSheet, attr, immediateBaseStyle,
                        createdNewStyle, wxEmptyString);
                    
                    if (charStyleName != newOrExistingStyle->GetName() && mappingCharFrom.Index(charStyleName) == wxNOT_FOUND)
                    {
                        mappingCharFrom.Add(charStyleName);
                        mappingCharTo.Add(newOrExistingStyle->GetName());
                    }
                    if (createdNewStyle)
                        changeCount ++;
                }
            }
            else
            {
                wxRichTextCharacterStyleDefinition* def = projectStyleSheet->FindCharacterStyle(charStyleName);
                if (def)
                {
                    // Assume we want to use the style in the project style sheet, even if it's not entirely
                    // the same as the original. So do nothing.
                }
                else
                {
                    wxRichTextCharacterStyleDefinition* originalDef = sourceSheet->FindCharacterStyle(charStyleName);
                    if (originalDef)
                    {
                        projectStyleSheet->AddCharacterStyle(new wxRichTextCharacterStyleDefinition(* originalDef));

                        if (!mergedStyleSheet->FindCharacterStyle(charStyleName))
                            mergedStyleSheet->AddCharacterStyle(new wxRichTextCharacterStyleDefinition(* originalDef));

                        changeCount ++;

                        // Add the base styles
                        wxString immediateBaseStyle = originalDef->GetBaseStyle();
                        changeCount += RichTextUtilities::AddCharacterBaseStyles(immediateBaseStyle, sourceSheet, projectStyleSheet, mergedStyleSheet);
                    }
                }
            }
        }
#ifdef wxHAVE_RICHTEXT2
        if (obj->GetAttributes().GetTextBoxAttr().HasBoxStyleName())
        {
            wxString boxStyleName = obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName();
            if (helper.IsAutomaticStyle(boxStyleName))
            {
                wxRichTextBoxStyleDefinition* def = sourceSheet->FindBoxStyle(boxStyleName);
                if (def)
                {
                    // See whether we can reuse an automatic style in the existing document style sheet
                    wxRichTextAttr attr = def->GetStyle();

                    // Add the base styles
                    wxString immediateBaseStyle = def->GetBaseStyle();
                    changeCount += RichTextUtilities::AddBoxBaseStyles(immediateBaseStyle, sourceSheet, projectStyleSheet, mergedStyleSheet);
                    
                    // We need to work on a merged style sheet if we're going to deal with the base style
                    // correctly. Then trigger joRichTextScrapContainerWindow::OnChangeStyleSheet to cause
                    // the new style(s) to be merged into the document style sheet. Take into account scaling.
                    bool createdNewStyle = false;
                    wxRichTextBoxStyleDefinition* newOrExistingStyle =
                        helper.FindOrCreateAutoBoxStyle(mergedStyleSheet, attr, immediateBaseStyle,
                        createdNewStyle);
                    
                    if (boxStyleName != newOrExistingStyle->GetName() && mappingBoxFrom.Index(boxStyleName) == wxNOT_FOUND)
                    {
                        mappingBoxFrom.Add(boxStyleName);
                        mappingBoxTo.Add(newOrExistingStyle->GetName());
                    }
                    if (createdNewStyle)
                        changeCount ++;
                }
            }
            else
            {
                wxRichTextBoxStyleDefinition* def = projectStyleSheet->FindBoxStyle(boxStyleName);
                if (def)
                {
                    // Assume we want to use the style in the project style sheet, even if it's not entirely
                    // the same as the original. So do nothing.
                }
                else
                {
                    wxRichTextBoxStyleDefinition* originalDef = sourceSheet->FindBoxStyle(boxStyleName);
                    if (originalDef)
                    {
                        projectStyleSheet->AddBoxStyle(new wxRichTextBoxStyleDefinition(* originalDef));

                        if (!mergedStyleSheet->FindBoxStyle(boxStyleName))
                            mergedStyleSheet->AddBoxStyle(new wxRichTextBoxStyleDefinition(* originalDef));

                        changeCount ++;

                        // Add the base styles
                        wxString immediateBaseStyle = originalDef->GetBaseStyle();
                        changeCount += RichTextUtilities::AddBoxBaseStyles(immediateBaseStyle, sourceSheet, projectStyleSheet, mergedStyleSheet);
                    }
                }
            }
        }
#endif

#ifdef wxHAVE_RICHTEXT2
        if (wxRichTextSpecialObject::IsBufferObject(obj))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            int subChangeCount = RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles_CollectMappings(
                    sourceSheet,
                    objBuffer,
                    projectStyleSheet /* no auto styles */,
                    mergedStyleSheet /* contains project styles + auto styles */,
                    mappingParaFrom, mappingParaTo,
                    mappingCharFrom, mappingCharTo,
                    mappingBoxFrom, mappingBoxTo,
                    mappingListFrom, mappingListTo);

            if (subChangeCount > 0)
            {
                info.CopyFromBuffer(objBuffer);
                info.CopyTo(specialObject);
                specialObject.Apply(obj);
            }

            changeCount += subChangeCount;
        }
#endif

        iterator.NextObject();
    }

    return changeCount;
}

// Helper for MergeStylesAndFixBufferIncludingNonAutomaticStyles: applies style mappings to
// the buffer for it to be correct in its new location.
int RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles_ApplyMappings(
                    wxRichTextStyleSheet* sourceSheet,
                    wxRichTextBuffer& sourceBuffer,
                    wxRichTextStyleSheet* projectStyleSheet /* no auto styles */,
                    wxRichTextStyleSheet* mergedStyleSheet /* contains project styles + auto styles */,
                    wxArrayString& mappingParaFrom, wxArrayString& mappingParaTo,
                    wxArrayString& mappingCharFrom, wxArrayString& mappingCharTo,
                    wxArrayString& mappingBoxFrom, wxArrayString& mappingBoxTo,
                    wxArrayString& mappingListFrom, wxArrayString& mappingListTo
                  )
{
    wxAutomaticStylesHelper helper;

    int changeCount = 0;

    // Now change styles in destination buffer, if they have changed
    wxRichTextIterator iterator(& sourceBuffer);
    iterator.FirstParagraph();
    while (iterator.HasParagraph())
    {
        wxRichTextParagraph* para = iterator.GetCurrentParagraph();
        if (para && para->GetAttributes().HasParagraphStyleName() && helper.IsAutomaticStyle(para->GetAttributes().GetParagraphStyleName()))
        {
            int idx = mappingParaFrom.Index(para->GetAttributes().GetParagraphStyleName());
            if (idx != wxNOT_FOUND)
            {
                para->GetAttributes().SetParagraphStyleName(mappingParaTo[idx]);
                changeCount ++;
            }
        }

        iterator.NextParagraph();
    }

    iterator.Reset(& sourceBuffer);
    iterator.FirstObject();
    while (iterator.HasObject())
    {
        wxRichTextObject* obj = iterator.GetCurrentObject();
        if (obj && obj->GetAttributes().HasCharacterStyleName() && helper.IsAutomaticStyle(obj->GetAttributes().GetCharacterStyleName()))
        {
            int idx = mappingCharFrom.Index(obj->GetAttributes().GetCharacterStyleName());
            if (idx != wxNOT_FOUND)
            {
                obj->GetAttributes().SetCharacterStyleName(mappingCharTo[idx]);
                changeCount ++;
            }

        }
#ifdef wxHAVE_RICHTEXT2
        if (obj && obj->GetAttributes().GetTextBoxAttr().HasBoxStyleName() && helper.IsAutomaticStyle(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName()))
        {
            int idx = mappingBoxFrom.Index(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName());
            if (idx != wxNOT_FOUND)
            {
                obj->GetAttributes().GetTextBoxAttr().SetBoxStyleName(mappingBoxTo[idx]);
                changeCount ++;
            }
        }
#endif

#ifdef wxHAVE_RICHTEXT2
        if (wxRichTextSpecialObject::IsBufferObject(obj))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            int subChangeCount = RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles_ApplyMappings(
                    sourceSheet,
                    objBuffer,
                    projectStyleSheet /* no auto styles */,
                    mergedStyleSheet /* contains project styles + auto styles */,
                    mappingParaFrom, mappingParaTo,
                    mappingCharFrom, mappingCharTo,
                    mappingBoxFrom, mappingBoxTo,
                    mappingListFrom, mappingListTo);

            if (subChangeCount > 0)
            {
                info.CopyFromBuffer(objBuffer);
                info.CopyTo(specialObject);
                specialObject.Apply(obj);
            }

            changeCount += subChangeCount;
        }
#endif
        iterator.NextObject();
    }

    return changeCount;
}

// Add base styles, if any, to destination two sheets from source sheet
int RichTextUtilities::AddParagraphBaseStyles(const wxString& immediateBaseStyle, wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* sheet1, wxRichTextStyleSheet* sheet2)
{
    int changeCount = 0;

    wxString baseStyle = immediateBaseStyle;
    wxArrayString styleNamesFound;
    while (!baseStyle.IsEmpty())
    {
        wxRichTextParagraphStyleDefinition* baseDef = sheet1->FindParagraphStyle(baseStyle);
        if (!baseDef)
        {
            // We need to add the base styles as well
            wxRichTextParagraphStyleDefinition* baseDef = sourceSheet->FindParagraphStyle(baseStyle);
            if (baseDef)
            {
                sheet1->AddParagraphStyle(new wxRichTextParagraphStyleDefinition(* baseDef));

                if (sheet2 && !sheet2->FindParagraphStyle(baseStyle))
                    sheet2->AddParagraphStyle(new wxRichTextParagraphStyleDefinition(* baseDef));

                changeCount ++;

                baseStyle = baseDef->GetBaseStyle();

                if (!baseStyle.IsEmpty())
                {
                    // Avoid cycles
                    if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                        baseStyle = wxEmptyString;
                    else
                        styleNamesFound.Add(baseStyle);
                }
            }
            else
                baseStyle = wxEmptyString;
        }
        else
        {
            baseStyle = baseDef->GetBaseStyle();
            if (!baseStyle.IsEmpty())
            {
                // Avoid cycles
                if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                    baseStyle = wxEmptyString;
                else
                    styleNamesFound.Add(baseStyle);
            }
        }
    }

    return changeCount;
}

// Add base styles, if any, to destination two sheets from source sheet
int RichTextUtilities::AddListBaseStyles(const wxString& immediateBaseStyle, wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* sheet1, wxRichTextStyleSheet* sheet2)
{
    int changeCount = 0;

    wxString baseStyle = immediateBaseStyle;
    wxArrayString styleNamesFound;
    while (!baseStyle.IsEmpty())
    {
        wxRichTextListStyleDefinition* baseDef = sheet1->FindListStyle(baseStyle);
        if (!baseDef)
        {
            // We need to add the base styles as well
            wxRichTextListStyleDefinition* baseDef = sourceSheet->FindListStyle(baseStyle);
            if (baseDef)
            {
                sheet1->AddListStyle(new wxRichTextListStyleDefinition(* baseDef));

                if (sheet2 && !sheet2->FindListStyle(baseStyle))
                    sheet2->AddListStyle(new wxRichTextListStyleDefinition(* baseDef));

                changeCount ++;

                baseStyle = baseDef->GetBaseStyle();

                if (!baseStyle.IsEmpty())
                {
                    // Avoid cycles
                    if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                        baseStyle = wxEmptyString;
                    else
                        styleNamesFound.Add(baseStyle);
                }
            }
            else
                baseStyle = wxEmptyString;
        }
        else
        {
            baseStyle = baseDef->GetBaseStyle();
            if (!baseStyle.IsEmpty())
            {
                // Avoid cycles
                if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                    baseStyle = wxEmptyString;
                else
                    styleNamesFound.Add(baseStyle);
            }
        }
    }

    return changeCount;
}

// Add base styles, if any, to destination two sheets from source sheet
int RichTextUtilities::AddCharacterBaseStyles(const wxString& immediateBaseStyle, wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* sheet1, wxRichTextStyleSheet* sheet2)
{
    int changeCount = 0;

    wxString baseStyle = immediateBaseStyle;
    wxArrayString styleNamesFound;
    while (!baseStyle.IsEmpty())
    {
        wxRichTextCharacterStyleDefinition* baseDef = sheet1->FindCharacterStyle(baseStyle);
        if (!baseDef)
        {
            // We need to add the base styles as well
            wxRichTextCharacterStyleDefinition* baseDef = sourceSheet->FindCharacterStyle(baseStyle);
            if (baseDef)
            {
                sheet1->AddCharacterStyle(new wxRichTextCharacterStyleDefinition(* baseDef));

                if (sheet2 && !sheet2->FindCharacterStyle(baseStyle))
                    sheet2->AddCharacterStyle(new wxRichTextCharacterStyleDefinition(* baseDef));

                changeCount ++;

                baseStyle = baseDef->GetBaseStyle();

                if (!baseStyle.IsEmpty())
                {
                    // Avoid cycles
                    if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                        baseStyle = wxEmptyString;
                    else
                        styleNamesFound.Add(baseStyle);
                }
            }
            else
                baseStyle = wxEmptyString;
        }
        else
        {
            baseStyle = baseDef->GetBaseStyle();
            if (!baseStyle.IsEmpty())
            {
                // Avoid cycles
                if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                    baseStyle = wxEmptyString;
                else
                    styleNamesFound.Add(baseStyle);
            }
        }
    }

    return changeCount;
}

#if wxHAVE_RICHTEXT2
// Add base styles, if any, to destination two sheets from source sheet
int RichTextUtilities::AddBoxBaseStyles(const wxString& immediateBaseStyle, wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* sheet1, wxRichTextStyleSheet* sheet2)
{
    int changeCount = 0;

    wxString baseStyle = immediateBaseStyle;
    wxArrayString styleNamesFound;
    while (!baseStyle.IsEmpty())
    {
        wxRichTextBoxStyleDefinition* baseDef = sheet1->FindBoxStyle(baseStyle);
        if (!baseDef)
        {
            // We need to add the base styles as well
            wxRichTextBoxStyleDefinition* baseDef = sourceSheet->FindBoxStyle(baseStyle);
            if (baseDef)
            {
                if (!sheet1->FindBoxStyle(baseStyle))
                    sheet1->AddBoxStyle(new wxRichTextBoxStyleDefinition(* baseDef));

                if (sheet2 && !sheet2->FindBoxStyle(baseStyle))
                    sheet2->AddBoxStyle(new wxRichTextBoxStyleDefinition(* baseDef));

                changeCount ++;

                baseStyle = baseDef->GetBaseStyle();

                if (!baseStyle.IsEmpty())
                {
                    // Avoid cycles
                    if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                        baseStyle = wxEmptyString;
                    else
                        styleNamesFound.Add(baseStyle);
                }
            }
            else
                baseStyle = wxEmptyString;
        }
        else
        {
            baseStyle = baseDef->GetBaseStyle();
            if (!baseStyle.IsEmpty())
            {
                // Avoid cycles
                if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                    baseStyle = wxEmptyString;
                else
                    styleNamesFound.Add(baseStyle);
            }
        }
    }

    return changeCount;
}
#endif


// Creates styles where missing in the original buffer
bool RichTextUtilities::RestoreMissingStyles(wxRichTextBuffer& buffer, wxRichTextStyleSheet* sheet, wxRichTextStyleSheet* referenceSheet)
{
    if (!sheet)
        return false;

    wxAutomaticStylesHelper helper(& buffer);

    wxRichTextAttr basicStyle = buffer.GetBasicStyle();

    wxRichTextParagraphStyleDefinition* defaultDef = referenceSheet->FindParagraphStyle(wxT("Normal"));
    if (!defaultDef)
        defaultDef = referenceSheet->FindParagraphStyle(wxT("Default"));
    wxRichTextAttr defaultAttr;
    if (defaultDef)
        defaultAttr = defaultDef->GetStyleMergedWithBase(referenceSheet);
    // We need to add the default paragraph definition to the working style sheet or
    // FindOrCreateAutoParagraphStyle won't work.
    if (defaultDef && !sheet->FindParagraphStyle(defaultDef->GetName()))
        sheet->AddParagraphStyle(new wxRichTextParagraphStyleDefinition(*defaultDef));

    wxRichTextIterator iterator(& buffer);
    iterator.FirstParagraph();
    while (iterator.HasParagraph())
    {
        wxRichTextParagraph* para = iterator.GetCurrentParagraph();
        if (para)
        {
            // Add style to destination style sheet
            //if (para->GetAttributes().HasParagraphStyleName())
            {
                wxString paraStyleName = para->GetAttributes().GetParagraphStyleName();
                if (paraStyleName.IsEmpty() || !sheet->FindParagraphStyle(paraStyleName))
                {
                    wxRichTextAttr attr;
                    if (paraStyleName.IsEmpty() && defaultDef)
                    {
                        attr.Apply(para->GetAttributes(), & defaultAttr);

                        if (!attr.HasFontSize() && !defaultAttr.HasFontSize())
                            attr.SetFontSize(12);
                        if (!attr.HasFontFaceName() && !defaultAttr.HasFontFaceName())
                            attr.SetFontFaceName(wxT("Times New Roman"));
                    }
                    else
                    {
                        // Remove attributes already in the basic buffer style
                        attr.Apply(para->GetAttributes(), & basicStyle);

                        if (!attr.HasFontSize())
                            attr.SetFontSize(12);
                        if (!attr.HasFontFaceName())
                            attr.SetFontFaceName(wxT("Times New Roman"));
                    }

                    // If flags is 0, causes assertion
                    if (paraStyleName.IsEmpty() && (0 != (attr.GetFlags() & ~(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME|wxTEXT_ATTR_BULLET_NUMBER))))
                    {
                        bool createdNewStyle = false;
                        wxString baseStyleName;
                        if (defaultDef)
                            baseStyleName = defaultDef->GetName();
                        wxRichTextParagraphStyleDefinition* def = helper.FindOrCreateAutoParagraphStyle(sheet, attr, baseStyleName, createdNewStyle);
                        attr = def->GetStyle();
                        attr.SetParagraphStyleName(def->GetName());
                        para->GetAttributes() = attr;
                    }
                    else
                    {
                        wxRichTextParagraphStyleDefinition* def = new wxRichTextParagraphStyleDefinition(paraStyleName);
                        def->GetStyle() = attr;
                        attr.SetParagraphStyleName(paraStyleName);
                        para->GetAttributes() = attr;
                        sheet->AddParagraphStyle(def);
                    }
                }
            }
        }

        iterator.NextParagraph();
    }

    // Now do objects
    iterator.Reset(& buffer);
    iterator.FirstObject();
    while (iterator.HasObject())
    {
        wxRichTextObject* obj = iterator.GetCurrentObject();
        //if (obj->GetAttributes().HasCharacterStyleName())
        {
            wxString charStyleName = obj->GetAttributes().GetCharacterStyleName();
            if ((!obj->GetAttributes().IsDefault() && charStyleName.IsEmpty()) ||
                (obj->GetAttributes().HasCharacterStyleName() && !sheet->FindCharacterStyle(charStyleName)))
            {
                wxTextAttrEx attr = obj->GetAttributes();
                if (attr.HasURL())
                {
                    attr.SetURL(wxEmptyString);
                    attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_URL);
                }

                if (charStyleName.IsEmpty())
                {
                    bool createdNewStyle = false;
                    wxRichTextCharacterStyleDefinition* def = helper.FindOrCreateAutoCharacterStyle(sheet, attr, wxEmptyString, createdNewStyle);
                    obj->GetAttributes().SetCharacterStyleName(def->GetName());
                }
                else
                {
                    wxRichTextCharacterStyleDefinition* def = new wxRichTextCharacterStyleDefinition(charStyleName);
                    def->GetStyle() = attr;
                    sheet->AddCharacterStyle(def);
                }
            }
        }
#ifdef wxHAVE_RICHTEXT2
        if (obj->GetAttributes().GetTextBoxAttr().HasBoxStyleName())
        {
            wxString boxStyleName = obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName();
            if (!sheet->FindBoxStyle(boxStyleName))
            {
                wxRichTextAttr attr = obj->GetAttributes();
                wxRichTextBoxStyleDefinition* def = new wxRichTextBoxStyleDefinition(boxStyleName);
                def->GetStyle() = attr;
                sheet->AddBoxStyle(def);
            }
        }
#endif

        iterator.NextObject();
    }
    return true;
}

// If we're pasting from a different project, and non-automatic styles are missing
// from our destination (project) sheet, then add them from our source sheet
int RichTextUtilities::AddStylesFromForeignBuffer(
                    wxRichTextBuffer& sourceBuffer,
                    wxRichTextStyleSheet* sourceSheet,
                    wxRichTextStyleSheet* projectStyleSheet /* no auto styles */,
                    bool overrideStyles)
{
    int changeCount = 0;
    // Don't override styles multiple times, to save time.
    wxArrayString paragraphStyleProcessed;
    wxArrayString charStyleProcessed;
    wxArrayString listStyleProcessed;
    wxArrayString boxStyleProcessed;

    wxRichTextIterator iterator(& sourceBuffer);
    iterator.FirstParagraph();
    while (iterator.HasParagraph())
    {
        wxRichTextParagraph* para = iterator.GetCurrentParagraph();
        if (para)
        {
            // Add style to destination style sheet
            if (para->GetAttributes().HasParagraphStyleName())
            {
                wxString paraStyleName = para->GetAttributes().GetParagraphStyleName();
                wxArrayString seen;
                while (!paraStyleName.IsEmpty() && seen.Index(paraStyleName) == wxNOT_FOUND)
                {
                    seen.Add(paraStyleName);

                    wxRichTextParagraphStyleDefinition* originalDef = sourceSheet->FindParagraphStyle(paraStyleName);
                    if (originalDef)
                    {
                        if (!wxAutomaticStylesHelper::IsAutomaticStyle(paraStyleName))
                        {
                            wxRichTextParagraphStyleDefinition* existingDef = projectStyleSheet->FindParagraphStyle(paraStyleName);
                            if (!existingDef)
                            {
                                projectStyleSheet->AddParagraphStyle(new wxRichTextParagraphStyleDefinition(* originalDef));
                                changeCount ++;
                            }
                            else if (overrideStyles && existingDef && paragraphStyleProcessed.Index(paraStyleName) == wxNOT_FOUND)
                            {
                                (*existingDef) = (*originalDef);
                                changeCount ++;
                            }
                            else if (!overrideStyles && existingDef)
                            {
                                if (paragraphStyleProcessed.Index(paraStyleName) == wxNOT_FOUND)
                                {
                                    // If we are going with the existing style in the destination sheet,
                                    // we want to change the source sheet too (in Jutoh, will be merged sheet)
                                    (*originalDef) = (*existingDef);
                                    changeCount ++;
                                }

                                // Follow base styles through the existing def
                                originalDef = existingDef;
                            }
                            if (paragraphStyleProcessed.Index(paraStyleName) == wxNOT_FOUND)
                                paragraphStyleProcessed.Add(paraStyleName);
                        }
                        paraStyleName = originalDef->GetBaseStyle();
                    }
                    else
                        break;
                }
            }

            if (para->GetAttributes().HasListStyleName())
            {
                wxString listStyleName = para->GetAttributes().GetListStyleName();
                wxArrayString seen;
                while (!listStyleName.IsEmpty() && seen.Index(listStyleName) == wxNOT_FOUND)
                {
                    seen.Add(listStyleName);
                    wxRichTextListStyleDefinition* originalDef = sourceSheet->FindListStyle(listStyleName);
                    if (originalDef)
                    {
                        if (!wxAutomaticStylesHelper::IsAutomaticStyle(listStyleName))
                        {
                            wxRichTextListStyleDefinition* existingDef = projectStyleSheet->FindListStyle(listStyleName);
                            if (!existingDef)
                            {
                                projectStyleSheet->AddListStyle(new wxRichTextListStyleDefinition(* originalDef));
                                changeCount ++;
                            }
                            else if (overrideStyles && existingDef && listStyleProcessed.Index(listStyleName) == wxNOT_FOUND)
                            {
                                (*existingDef) = (*originalDef);
                                changeCount ++;
                            }
                            else if (!overrideStyles && existingDef)
                            {
                                if (listStyleProcessed.Index(listStyleName) == wxNOT_FOUND)
                                {
                                    // If we are going with the existing style in the destination sheet,
                                    // we want to change the source sheet too (in Jutoh, will be merged sheet)
                                    (*originalDef) = (*existingDef);
                                    changeCount ++;
                                }
                                // If we are going with the original style in the destination sheet,
                                // we want to change the source sheet too (in Jutoh, will be merged sheet)
                                (*originalDef) = (*existingDef);
                            }
                            if (listStyleProcessed.Index(listStyleName) == wxNOT_FOUND)
                                listStyleProcessed.Add(listStyleName);
                        }
                        listStyleName = originalDef->GetBaseStyle();
                    }
                    else
                        break;
                }
            }
        }

        iterator.NextParagraph();
    }

    // Now do objects
    iterator.Reset(& sourceBuffer);
    iterator.FirstObject();
    while (iterator.HasObject())
    {
        wxRichTextObject* obj = iterator.GetCurrentObject();
        if (obj->GetAttributes().HasCharacterStyleName())
        {
            wxString charStyleName = obj->GetAttributes().GetCharacterStyleName();
            wxArrayString seen;
            while (!charStyleName.IsEmpty() && seen.Index(charStyleName) == wxNOT_FOUND)
            {
                seen.Add(charStyleName);
                wxRichTextCharacterStyleDefinition* originalDef = sourceSheet->FindCharacterStyle(charStyleName);
                if (originalDef)
                {
                    if (!wxAutomaticStylesHelper::IsAutomaticStyle(charStyleName))
                    {
                        wxRichTextCharacterStyleDefinition* existingDef = projectStyleSheet->FindCharacterStyle(charStyleName);

                        if (!existingDef)
                        {
                            projectStyleSheet->AddCharacterStyle(new wxRichTextCharacterStyleDefinition(* originalDef));
                            changeCount ++;
                        }
                        else if (overrideStyles && existingDef && charStyleProcessed.Index(charStyleName) == wxNOT_FOUND)
                        {
                            (*existingDef) = (*originalDef);
                            changeCount ++;
                        }
                        else if (!overrideStyles && existingDef)
                        {
                            if (charStyleProcessed.Index(charStyleName) == wxNOT_FOUND)
                            {
                                // If we are going with the existing style in the destination sheet,
                                // we want to change the source sheet too (in Jutoh, will be merged sheet)
                                (*originalDef) = (*existingDef);
                                changeCount ++;
                            }

                            // If we are going with the original style in the destination sheet,
                            // we want to look at the base style of the *original*, not the new one that
                            // we just ignored.
                            originalDef = existingDef;
                        }
                        if (charStyleProcessed.Index(charStyleName) == wxNOT_FOUND)
                            charStyleProcessed.Add(charStyleName);
                    }
                    charStyleName = originalDef->GetBaseStyle();
                }
                else
                    break;
            }
        }
#ifdef wxHAVE_RICHTEXT2
        if (obj->GetAttributes().GetTextBoxAttr().HasBoxStyleName())
        {
            wxString boxStyleName = obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName();
            wxArrayString seen;
            while (!boxStyleName.IsEmpty() && seen.Index(boxStyleName) == wxNOT_FOUND)
            {
                seen.Add(boxStyleName);
                wxRichTextBoxStyleDefinition* originalDef = sourceSheet->FindBoxStyle(boxStyleName);
                if (originalDef)
                {
                    if (!wxAutomaticStylesHelper::IsAutomaticStyle(boxStyleName))
                    {
                        wxRichTextBoxStyleDefinition* existingDef = projectStyleSheet->FindBoxStyle(boxStyleName);
                        if (!existingDef)
                        {
                            projectStyleSheet->AddBoxStyle(new wxRichTextBoxStyleDefinition(* originalDef));
                            changeCount ++;
                        }
                        else if (overrideStyles && existingDef && boxStyleProcessed.Index(boxStyleName) == wxNOT_FOUND)
                        {
                            (*existingDef) = (*originalDef);
                            changeCount ++;
                        }
                        else if (!overrideStyles && existingDef)
                        {
                            if (boxStyleProcessed.Index(boxStyleName) == wxNOT_FOUND)
                            {
                                // If we are going with the existing style in the destination sheet,
                                // we want to change the source sheet too (in Jutoh, will be merged sheet)
                                (*originalDef) = (*existingDef);
                                changeCount ++;
                            }
                            // Follow base styles through the existing def
                            originalDef = existingDef;
                        }
                        if (boxStyleProcessed.Index(boxStyleName) == wxNOT_FOUND)
                            boxStyleProcessed.Add(boxStyleName);
                    }
                    boxStyleName = originalDef->GetBaseStyle();
                }
                else
                    break;
            }
        }
#endif

#ifdef wxHAVE_RICHTEXT2
        if (wxRichTextSpecialObject::IsBufferObject(obj))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            int subChangeCount = RichTextUtilities::AddStylesFromForeignBuffer(
                    objBuffer,
                    sourceSheet,
                    projectStyleSheet /* no auto styles */);

            if (subChangeCount > 0)
            {
                info.CopyFromBuffer(objBuffer);
                info.CopyTo(specialObject);
                specialObject.Apply(obj);
            }

            changeCount += subChangeCount;
        }
#endif

        iterator.NextObject();
    }

    return changeCount;
}

bool RichTextUtilities::IsSeparator(const wxChar& ch)
{
//    return (ch == wxT(' ') || ch == wxT('\n') || ch == wxT('\r') || ch == wxT('\t') || ch == wxT('-'));
    return (ch == wxT(' ') || ch == wxT('\n') || ch == wxT('\r') || ch == wxT('\t') || /* ch == wxT('-') || */
            ch == wxT('.') || ch == wxT(';') || ch == wxT(':') || ch == wxT(',') || ch == wxT('!') || ch == wxT('?') ||
            ch == (wxChar) 65306 || // Full-width colon
            ((ch >= (wxChar) 8192 && ch <= (wxChar) 8303) && (ch != (wxChar) 8217)) || // Punctuation, except apostrophe
            ch == (wxChar) 12290 // Ideographic full stop
            || ch == (wxChar) 8211 || ch == (wxChar) 8212 // en and em-dash
        );
}

bool RichTextUtilities::IsPunctuation(const wxChar& ch)
{
    return (ch == wxT('.') || ch == wxT(';') || ch == wxT(':') || ch == wxT(',') || ch == wxT('!') || ch == wxT('?') ||
            ch == (wxChar) 65306 || // Full-width colon
            (ch >= (wxChar) 8192 && ch <= (wxChar) 8303) || // Punctuation
            ch == (wxChar) 12290 || // Ideographic full stop
            ch == wxT('\'') || ch == wxT('\"') || ch == (wxChar) 8211 || ch == (wxChar) 8212 // en and em-dash
        );
}

bool RichTextUtilities::IsHyphen(const wxChar& ch)
{
    return ch == wxT('-') ||
            ch == (wxChar) 8209; // Non-breaking hyphen
}

bool RichTextUtilities::IsChineseCharacter(const wxChar& ch)
{
    int i = (int) ch;
    //return (i >= 0x4E00 && i <= 0x9FFF);
    return (i >= 0x4E00 && i <= 0x9FFF) ||
           (i >= (int) (wxChar) 9632 && i <= (int) (wxChar) 9727); // Geometric shapes
}

#if 0 // def __WXDEBUG__
#define DEBUG_WORD_COUNT 1
#else
#define DEBUG_WORD_COUNT 0
#endif

// Count words and characters
int RichTextUtilities::CountWords(const wxRichTextParagraphLayoutBox& buffer, const wxString& paragraphsToExclude, int& charCount, const wxRichTextRange& range, bool includeFootnotes)
{
#if 1
    // Match paragraph styles against pipe-separated patterns
    wxStringMatch match(paragraphsToExclude, wxT("|,"), true /* ignore spaces */);

    // Optimise: do per paragraph so we don't end up with an enormous document-length string.
    wxRichTextRange range2(range);
    if (range2 == wxRichTextRange(-1, -1))
#ifdef wxHAVE_RICHTEXT2
        range2 = buffer.GetOwnRange();
#else
        range2 = buffer.GetRange();
#endif
    int wordCount = 0;
    charCount = 0;
    int localCharCount = 0;

    wxRichTextIterator it(& buffer, wxRichTextIterator::NORECURSE);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();
        if (para && (paragraphsToExclude.IsEmpty() || !match.Matches(para->GetAttributes().GetParagraphStyleName())))
        {
            wxString str = GetTextForRange(para, range2, includeFootnotes);
            localCharCount = 0;
            wordCount += CountWordsInText(str, localCharCount);
            
            charCount += localCharCount;
        }
        it.NextParagraph();
    }
    return wordCount;
#else
    wxString str = RichTextBufferToPlainText(buffer, range, includeFootnotes);

    return CountWordsInText(str, charCount);
#endif
}

// Count words and characters
int RichTextUtilities::CountWordsInText(const wxString& str, int& charCount)
{
    int wordCount = 0;

#if DEBUG_WORD_COUNT
    wxString wordStr;
#endif

    int len = str.Length();
    size_t i = 0;

    bool hasWord = false;
    while (i < (size_t) len)
    {
#if DEBUG_WORD_COUNT
        wordStr = wxEmptyString;
#endif
        // Skip past separators and also dashes used on their own, since we don't want to count
        // that as a word.
        while (i < (size_t) len && (IsSeparator(str[i]) || IsHyphen(str[i])))
        {
            i ++;
        }

        if (i < (size_t) len)
        {
            if (IsChineseCharacter(str[i]))
            {
                // Count the previous word, if we've accumulated one
                if (hasWord)
                    wordCount ++;
                
#if DEBUG_WORD_COUNT
                if (hasWord)
                {
                    wordStr += str[i];
                    wxLogDebug(wordStr);
                }
                
                wordStr = wxEmptyString;
#endif
                
                hasWord = false;
                // Count the chinese character
                wordCount ++;
                
                i ++;
            }
            else
            {
                hasWord = true;
                while (i < (size_t) len && !IsSeparator(str[i]) && !IsChineseCharacter(str[i]))
                {
#if DEBUG_WORD_COUNT
                    wordStr += str[i];
#endif
                    i ++;
                }
                
                // If we found a Chinese character, stop trying to accumulate a word,
                // but do count this one.
                if (i < (size_t) len && IsChineseCharacter(str[i]))
                    i ++;

                wordCount ++;
#if DEBUG_WORD_COUNT
                wxLogDebug(wordStr);
#endif
                hasWord = false;
            }
        }
    }

    charCount += len;

    return wordCount;
}

// Split the paragraph into words
int RichTextUtilities::SplitParagraph(const wxRichTextParagraph& para, wxArrayString& words, wxRichTextRangeArray& wordBoundaries)
{
    wxString paraText = RichTextParagraphToPlainTextPreservingPositions(para);

    int wordCount = 0;

    wxString wordStr;

    int len = paraText.Length();
    size_t i = 0;

    int startWordPos = 0, lastWordPos = 0;

    bool hasWord = false;
    wxUnusedVar(hasWord);
    while (i < (size_t) len)
    {
        wordStr = wxEmptyString;
        while (i < (size_t) len && IsSeparator(paraText[i]))
        {
            i ++;
        }
        startWordPos = i;

        if (i < (size_t) len)
        {
            if (IsChineseCharacter(paraText[i]))
            {
                wordStr += paraText[i];
                startWordPos = i;
                lastWordPos = i;
                
                words.Add(wordStr);
                wordBoundaries.Add(wxRichTextRange(startWordPos + para.GetRange().GetStart(), lastWordPos + para.GetRange().GetStart()));

                wordStr = wxEmptyString;                
                hasWord = false;
                wordCount ++;
                
                i ++;
                startWordPos = i;
                lastWordPos = i;
            }
            else
            {
                hasWord = true;
                startWordPos = i;
                while (i < (size_t) len && !IsSeparator(paraText[i]) && !IsChineseCharacter(paraText[i]))
                {
                    wordStr += paraText[i];
                    lastWordPos = i;
                    i ++;
                }

                if (!wordStr.IsEmpty())
                {
                    words.Add(wordStr);
                    wordBoundaries.Add(wxRichTextRange(startWordPos + para.GetRange().GetStart(), lastWordPos + para.GetRange().GetStart()));
                }

                wordStr = wxEmptyString;
                
                // If we found a Chinese character, stop trying to accumulate a word,
                // but do count this one.
                if (i < (size_t) len && IsChineseCharacter(paraText[i]))
                {
                    wxString w;
                    w += paraText[i];
                    words.Add(w);
                    wordBoundaries.Add(wxRichTextRange(i + para.GetRange().GetStart(), i + para.GetRange().GetStart()));
                    i ++;
                }

                wordCount ++;
                hasWord = false;
            }
        }
    }

    return wordCount;
}

bool RichTextUtilities::IsWordCharacter(int ch)
{
    return (wxIsalnum(ch) || ch == (int) wxT('-'));
}

bool RichTextUtilities::IsSentenceEnd(int ch)
{
    // TODO: ellipsis, French quotes. Maybe define customisable sentence delimiters somewhere
    return (ch == (int) wxT('\"') ||
            //ch == 8217 || // end single quote
            ch == 8221 || // end double quote
            ch == (int) wxT('.') ||
            ch == (int) wxT('?') ||
            ch == (int) wxT('!'));
}

// Divide into words or sentences, creating ranges
bool RichTextUtilities::DivideIntoWordsOrSentences(wxRichTextRangeArray& ranges, wxRichTextParagraph* paragraph, bool words,
            const wxRichTextRange& selectionRange)
{
    wxString plainText = RichTextParagraphToPlainTextPreservingPositions(*paragraph);
    int len = plainText.Length();
    int i = 0;
    int start = -1, end = -1;
    if (words)
    {
        // Words
        while (i < len)
        {
            if (selectionRange != wxRichTextRange(-1, -1) && !selectionRange.ToInternal().Contains(paragraph->GetRange().GetStart() + i))
            {
                // Outside selection
                if (start != -1)
                {
                    end = i-1;
                    if ((end - start) > -1)
                        ranges.Add(wxRichTextRange(paragraph->GetRange().GetStart() + start, paragraph->GetRange().GetStart() + end));

                    start = -1;
                    end = -1;
                }
                i ++;
                continue;
            }

            int ch = (int) plainText[i];
            if (start == -1)
            {
                if (IsWordCharacter(ch))
                    start = i;
            }
            else
            {
                if (!IsWordCharacter(ch))
                {
                    end = i-1;

                    if ((end - start) > -1)
                    {
                        ranges.Add(wxRichTextRange(paragraph->GetRange().GetStart() + start, paragraph->GetRange().GetStart() + end));
                    }

                    start = -1;
                    end = -1;
                }
            }

            i ++;
        }
    }
    else
    {
        // Sentences
        while (i < len)
        {
            if (selectionRange != wxRichTextRange(-1, -1) && !selectionRange.ToInternal().Contains(paragraph->GetRange().GetStart() + i))
            {
                // Outside selection
                if (start != -1)
                {
                    end = i-1;
                    if ((end - start) > -1)
                        ranges.Add(wxRichTextRange(paragraph->GetRange().GetStart() + start, paragraph->GetRange().GetStart() + end));

                    start = -1;
                    end = -1;
                }
                i ++;
                continue;
            }

            int ch = (int) plainText[i];
            if (start == -1)
            {
                if (ch != 1) // Anything except an object can be the start of a sentence.
                    start = i;
            }
            else
            {
                // Count a link break as a kind of sentence delimiter
                if ((ch == (int) wxRichTextLineBreakChar) && (i > start))
                {
                    end = i-1;

                    if ((end - start) > -1)
                    {
                        ranges.Add(wxRichTextRange(paragraph->GetRange().GetStart() + start, paragraph->GetRange().GetStart() + end));
                    }

                    start = -1;
                    end = -1;

                    i ++;
                    while (i < len && (plainText[i] == wxT(' ')))
                        i ++;

                    // Because we'll increment below
                    i --;
                }
                // Don't count apostrophe that's in the middle of a word
                else if (IsSentenceEnd(ch) /* || ((ch == 8217) && (i < int(len-1)) && !wxIsalnum(plainText[i+1])) */)
                {
                    // In case of further characters such as qotation marks
                    while (i < len && (IsSentenceEnd(plainText[i]) || (ch == 8217)))
                        i ++;

                    end = i-1;

                    if ((end - start) > -1)
                    {
                        ranges.Add(wxRichTextRange(paragraph->GetRange().GetStart() + start, paragraph->GetRange().GetStart() + end));
                    }

                    start = -1;
                    end = -1;

                    while (i < len && (plainText[i] == wxT(' ')))
                        i ++;

                    // Because we'll increment below
                    i --;
                }
            }

            i ++;
        }
    }

    if (start != -1 && ((len-1) - start) > 0)
    {
        ranges.Add(wxRichTextRange(paragraph->GetRange().GetStart() + start, paragraph->GetRange().GetStart() + len-1));
    }

    return true;
}

#ifdef wxHAVE_RICHTEXT2
// Add invisible markers around sentences for TTS highlighting
bool RichTextUtilities::AddSentenceMarkers(wxRichTextCtrl* ctrl, const wxString& bookmarkPrefix)
{
    wxRichTextHTMLElementTemplate* templ = wxDynamicCast(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("element")), wxRichTextHTMLElementTemplate);
    wxArrayString bookmarks, context;
    wxString formatStr = bookmarkPrefix + wxT("%ld");
    long bufferId = 1;
    int totalIdCount = 0;

    wxRichTextParagraphLayoutBox* currentFocus = ctrl->GetFocusObject();
    if (!currentFocus)
        currentFocus = & ctrl->GetBuffer();
    long currentInsertionPoint = ctrl->GetInsertionPoint();
    wxRichTextRange selection(-1, -1);
    bool hasSelection = ctrl->HasSelection();
    if (hasSelection)
        selection = ctrl->GetSelectionRange();

    long newInsertionPoint = currentInsertionPoint;
    wxRichTextRange newSelection(selection);

    ctrl->GetCaret()->Hide();
    ctrl->Freeze();

    wxRichTextIterator containerIt(& ctrl->GetBuffer(), wxRichTextIterator::RECURSE);
    containerIt.FirstContainer();
    while (containerIt.HasContainer())
    {
        int allocatedIdCount = 0;
        wxRichTextParagraphLayoutBox* subContainer = containerIt.GetCurrentContainer();

        wxRichTextIterator it(subContainer, wxRichTextIterator::NORECURSE);
        it.FirstParagraph();
        while (it.HasParagraph())
        {
            wxRichTextParagraph* paragraph = it.GetCurrentParagraph();
            wxRichTextRangeArray ranges;

            RichTextUtilities::DivideIntoWordsOrSentences(ranges, paragraph, false /* sentences */, wxRichTextRange(-1,-1));

            int rangeOffset = 0;
            int i = 0;
            for (i = 0; i < (int) ranges.GetCount(); i++)
            {
                wxRichTextRange originalRange = ranges[i];
                wxRichTextRange range = originalRange;
                range.SetStart(range.GetStart() + rangeOffset);
                range.SetEnd(range.GetEnd() + rangeOffset + 1);

                wxRichTextProperties properties;
                properties.SetProperty(wxT("object-name"), wxT("marker"));
                properties.SetProperty(wxT("Tag"), wxT("marker"));
                properties.SetProperty(wxT("FieldObjectNameOverride"), wxT("marker"));
                properties.SetProperty(wxT("ActualTag"), wxT("marker"));
                //properties.SetProperty(wxT("Sentence"), true);

                wxString id;
                do
                {
                    id = wxString::Format(formatStr, bufferId);
                    bufferId ++;
                } while (bookmarks.Index(id) != wxNOT_FOUND);
                
                bookmarks.Add(id);

                properties.SetProperty(wxT("Id"), id);

                ctrl->SetFocusObject(paragraph->GetParentContainer());

                if (allocatedIdCount == 0)
                {
                    ctrl->BeginBatchUndo(_("Add Spans"));
                }

                templ->InsertImage(ctrl, range, properties);

                if (paragraph->GetParentContainer() == currentFocus)
                {
                    if (range.GetStart() < newInsertionPoint)
                        newInsertionPoint ++;
                    if (range.GetEnd() < newInsertionPoint)
                        newInsertionPoint ++;

                    if (hasSelection)
                    {
                        // Deal with start tag
                        if (originalRange.GetStart() == selection.GetStart())
                            newSelection.SetEnd(newSelection.GetEnd()+1);
                        else if (originalRange.GetStart() < selection.GetStart())
                        {
                            newSelection.SetStart(newSelection.GetStart()+1);
                            newSelection.SetEnd(newSelection.GetEnd()+1);
                        }
                        else if (originalRange.GetStart() > selection.GetStart() && originalRange.GetStart() < selection.GetEnd())
                        {
                            newSelection.SetEnd(newSelection.GetEnd()+1);
                        }

                        // Deal with end tag
                        if (originalRange.GetEnd() < selection.GetStart())
                        {
                            newSelection.SetStart(newSelection.GetStart()+1);
                            newSelection.SetEnd(newSelection.GetEnd()+1);
                        }
                        else if (originalRange.GetEnd() <= selection.GetEnd())
                            newSelection.SetEnd(newSelection.GetEnd()+1);
                    }
                }

                // Added 2 more positions
                rangeOffset += 2;

                allocatedIdCount ++;
            }

            it.NextParagraph();
        }

        if (allocatedIdCount > 0)
        {
            ctrl->EndBatchUndo();
        }

        totalIdCount += allocatedIdCount;

        containerIt.NextContainer();
    }

    ctrl->Thaw();
    ctrl->GetCaret()->Show();

    if (ctrl->GetFocusObject() != currentFocus)
        ctrl->SetFocusObject(currentFocus);
    ctrl->SetInsertionPoint(newInsertionPoint);
    if (hasSelection)
        ctrl->SetSelectionRange(newSelection);

    return true;
}

// Delete marker objects. If ctrl is non-NULL, the current insertion position/selection is preserved.
int RichTextUtilities::DeleteMarkers(wxRichTextBuffer& buffer, wxRichTextCtrl* ctrl)
{
    wxRichTextParagraphLayoutBox* currentFocus = NULL;
    long currentInsertionPoint = 0;
    wxRichTextRange selection(-1, -1);
    bool hasSelection = false;
    if (ctrl)
    {
        currentFocus = ctrl->GetFocusObject();
        if (!currentFocus)
            currentFocus = & ctrl->GetBuffer();
        currentInsertionPoint = ctrl->GetInsertionPoint();
        hasSelection = ctrl->HasSelection();
        if (hasSelection)
            selection = ctrl->GetSelectionRange();
    }

    long newInsertionPoint = currentInsertionPoint;
    wxRichTextRange newSelection(selection);

    int count = 0;
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (obj->GetProperties().HasProperty(wxT("object-name")) && obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("marker"))
        {
            if (ctrl)
            {
                if (obj->GetParentContainer() == currentFocus)
                {
                    if (obj->GetRange().GetStart() < currentInsertionPoint)
                        currentInsertionPoint --;
                    if (hasSelection && obj->GetRange().GetStart() < selection.GetStart())
                    {
                        newSelection.SetStart(newSelection.GetStart() - 1);
                        newSelection.SetEnd(newSelection.GetEnd() - 1);
                    }
                    else if (hasSelection && obj->GetRange().GetStart() < selection.GetEnd())
                    {
                        newSelection.SetEnd(newSelection.GetEnd() - 1);
                    }
                }
            }

            it.DeleteCurrentObject();
            count ++;
        }

        it.NextObject();
    }

    if (ctrl)
    {
        if (ctrl->GetFocusObject() != currentFocus)
            ctrl->SetFocusObject(currentFocus);
        ctrl->SetInsertionPoint(newInsertionPoint);
        if (hasSelection)
            ctrl->SetSelectionRange(newSelection);
    }

    return count;
}

// Find an object with the specified Id.
wxRichTextObject* RichTextUtilities::FindObjectById(wxRichTextBuffer& buffer, const wxString& id)
{
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (obj->GetProperties().HasProperty(wxT("Id")) && obj->GetProperties().GetPropertyString(wxT("Id")) == id)
        {
            return obj;
        }

        it.NextObject();
    }
    return NULL;
}

#endif

// Remove attributes from sourceAttr that are the same in refAttr.
// Just character styles for now.
bool RichTextUtilities::RemoveMatchingAttributes(wxRichTextAttr& sourceAttr, const wxRichTextAttr& refAttr)
{
    int originalFlags = sourceAttr.GetFlags();

    // Remove colour, but only if same as the attributes we're looking for
    if (sourceAttr.HasTextColour() && refAttr.HasTextColour())
    {
        if (sourceAttr.GetTextColour() == refAttr.GetTextColour())
            sourceAttr.SetFlags(sourceAttr.GetFlags() & ~wxTEXT_ATTR_TEXT_COLOUR);
    }
    if (sourceAttr.HasBackgroundColour() && refAttr.HasBackgroundColour())
    {
        if (sourceAttr.GetBackgroundColour() == refAttr.GetBackgroundColour())
            sourceAttr.SetFlags(sourceAttr.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);
    }
    if (sourceAttr.HasFontFaceName() && refAttr.HasFontFaceName())
    {
        if (sourceAttr.GetFontFaceName() == refAttr.GetFontFaceName())
            sourceAttr.SetFlags(sourceAttr.GetFlags() & ~wxTEXT_ATTR_FONT_FACE);
    }
    if (sourceAttr.HasFontItalic() && refAttr.HasFontItalic())
    {
        if (sourceAttr.GetFontStyle() == refAttr.GetFontStyle())
            sourceAttr.SetFlags(sourceAttr.GetFlags() & ~wxTEXT_ATTR_FONT_ITALIC);
    }
    if (sourceAttr.HasFontWeight() && refAttr.HasFontWeight())
    {
        if (sourceAttr.GetFontWeight() == refAttr.GetFontWeight())
            sourceAttr.SetFlags(sourceAttr.GetFlags() & ~wxTEXT_ATTR_FONT_WEIGHT);
    }
    if (sourceAttr.HasFontUnderlined() && refAttr.HasFontUnderlined())
    {
        if (sourceAttr.GetFontUnderlined() == refAttr.GetFontUnderlined())
            sourceAttr.SetFlags(sourceAttr.GetFlags() & ~wxTEXT_ATTR_FONT_UNDERLINE);
    }
#ifdef wxHAVE_RICHTEXT2
    if (sourceAttr.HasFontPointSize() && refAttr.HasFontPointSize())
    {
        if (sourceAttr.GetFontSize() == refAttr.GetFontSize())
            sourceAttr.SetFlags(sourceAttr.GetFlags() & ~wxTEXT_ATTR_FONT_POINT_SIZE);
    }
    if (sourceAttr.HasFontPixelSize() && refAttr.HasFontPixelSize())
    {
        if (sourceAttr.GetFontSize() == refAttr.GetFontSize())
            sourceAttr.SetFlags(sourceAttr.GetFlags() & ~wxTEXT_ATTR_FONT_PIXEL_SIZE);
    }
#else
    if (sourceAttr.HasFontSize() && refAttr.HasFontSize())
    {
        if (sourceAttr.GetFontSize() == refAttr.GetFontSize())
            sourceAttr.SetFlags(sourceAttr.GetFlags() & ~wxTEXT_ATTR_FONT_SIZE);
    }
#endif

    return originalFlags != sourceAttr.GetFlags();
}

// Find the automatic paragraph and character styles.
void RichTextUtilities::FindAutomaticStyles(const wxRichTextParagraphLayoutBox& paragraphs, wxArrayString& paraStyles, wxArrayString& charStyles,
    wxArrayString& boxStyles)
{
    wxArrayString listStyles;
    FindStyles(paragraphs, paraStyles, charStyles, boxStyles, listStyles, FindStyles_Automatic /* automatic only */);
}

// Find the styles in a buffer.
void RichTextUtilities::FindStyles(const wxRichTextParagraphLayoutBox& paragraphs, wxArrayString& paraStyles, wxArrayString& charStyles,
    wxArrayString& boxStyles, wxArrayString& listStyles, FindStylesType styleType)
{
    bool onlyAutomatic = (styleType == FindStyles_Automatic);
    bool onlyNamed = (styleType == FindStyles_Named);
    bool all = (styleType == FindStyles_All);

    wxRichTextIterator it(& paragraphs);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();
        const wxString& styleName = para->GetAttributes().GetParagraphStyleName();
        if (para->GetAttributes().HasParagraphStyleName() &&
            ((onlyNamed && !wxAutomaticStylesHelper::IsAutomaticStyle(styleName)) ||
             (onlyAutomatic && wxAutomaticStylesHelper::IsAutomaticStyle(styleName)) ||
             all) &&
             paraStyles.Index(styleName) == wxNOT_FOUND)
        {
            paraStyles.Add(styleName);
        }

        if (para->GetAttributes().HasListStyleName() &&
            ((onlyNamed && !wxAutomaticStylesHelper::IsAutomaticStyle(para->GetAttributes().GetListStyleName())) ||
             (onlyAutomatic && wxAutomaticStylesHelper::IsAutomaticStyle(para->GetAttributes().GetListStyleName())) ||
             all) &&
            listStyles.Index(para->GetAttributes().GetListStyleName()) == wxNOT_FOUND)
        {
            listStyles.Add(para->GetAttributes().GetListStyleName());
        }

        // TODO: a general way of opening up content within a special object.
        // Could enumerate content attributes in the special object template
        wxRichTextObjectList::compatibility_iterator node;
        node = para->GetChildren().GetFirst();
        while (node)
        {
            wxRichTextObject* obj = node->GetData();
            
            if (obj->GetAttributes().HasCharacterStyleName() &&
                ((onlyNamed && !wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetCharacterStyleName())) ||
                 (onlyAutomatic && wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetCharacterStyleName())) ||
                 all) &&
                charStyles.Index(obj->GetAttributes().GetCharacterStyleName()) == wxNOT_FOUND)
            {
                charStyles.Add(obj->GetAttributes().GetCharacterStyleName());
            }

#ifdef wxHAVE_RICHTEXT2
            if (obj->GetAttributes().GetTextBoxAttr().HasBoxStyleName() &&
                ((onlyNamed && !wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName())) ||
                 (onlyAutomatic && wxAutomaticStylesHelper::IsAutomaticStyle(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName())) ||
                 all) &&                
                boxStyles.Index(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName()) == wxNOT_FOUND)
            {
                boxStyles.Add(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName());
            }
#endif

            if (wxRichTextSpecialObject::IsSpecialObject(obj))
            {
                wxRichTextSpecialObject specialObject(obj);
                if (specialObject.GetName() == wxT("footnote"))
                {
                    wxRichTextFootnote footnote(true, specialObject);
                    FindStyles(footnote.GetParagraphs(), paraStyles, charStyles, boxStyles, listStyles, styleType);
                }
            }

            node = node->GetNext();
        }

        it.NextParagraph();
    }
}

// Remove unused automatic styles from a sheet, and optionally from an additional specified sheet (such as the wxRTC's sheet).
// Returns the number of styles deleted.
int RichTextUtilities::PurgeUnusedAutomaticStyles(wxRichTextStyleSheet* sheet, wxRichTextStyleSheet* additionalSheet, const wxArrayString& usedAutoParaStyles, const wxArrayString& usedAutoCharStyles,
    const wxArrayString& usedAutoBoxStyles)
{
    return PurgeUnusedStyles(sheet, additionalSheet, usedAutoParaStyles, usedAutoCharStyles, usedAutoBoxStyles, true /* only automatic */);
}

// Remove unused automatic styles from a sheet, and optionally from an additional specified sheet (such as the wxRTC's sheet).
// Returns the number of styles deleted.
int RichTextUtilities::PurgeUnusedStyles(wxRichTextStyleSheet* sheet, wxRichTextStyleSheet* additionalSheet,
                                         const wxArrayString& usedParaStyles, const wxArrayString& usedCharStyles,
                                         const wxArrayString& usedBoxStyles, bool onlyAutomatic)
{
    int count = 0;

    int i;
    for (i = 0; i < (int) sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);
        wxString name = def->GetName();
        if ((!onlyAutomatic || wxAutomaticStylesHelper::IsAutomaticStyle(name)) && usedParaStyles.Index(name) == wxNOT_FOUND)
        {
            sheet->RemoveParagraphStyle(def, true /* delete */);
            i --;

            if (additionalSheet)
            {
                wxRichTextParagraphStyleDefinition* def2 = additionalSheet->FindParagraphStyle(name);
                if (def2)
                    additionalSheet->RemoveParagraphStyle(def2, true);
            }

            count ++;
        }
    }

    for (i = 0; i < (int) sheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = sheet->GetCharacterStyle(i);
        wxString name = def->GetName();
        if ((!onlyAutomatic || wxAutomaticStylesHelper::IsAutomaticStyle(name)) && usedCharStyles.Index(name) == wxNOT_FOUND)
        {
            sheet->RemoveCharacterStyle(def, true /* delete */);
            i --;

            if (additionalSheet)
            {
                wxRichTextCharacterStyleDefinition* def2 = additionalSheet->FindCharacterStyle(name);
                if (def2)
                    additionalSheet->RemoveCharacterStyle(def2, true);
            }

            count ++;
        }
    }

#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < (int) sheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = sheet->GetBoxStyle(i);
        wxString name = def->GetName();
        if ((!onlyAutomatic || wxAutomaticStylesHelper::IsAutomaticStyle(name)) && usedBoxStyles.Index(name) == wxNOT_FOUND)
        {
            sheet->RemoveBoxStyle(def, true /* delete */);
            i --;

            if (additionalSheet)
            {
                wxRichTextBoxStyleDefinition* def2 = additionalSheet->FindBoxStyle(name);
                if (def2)
                    additionalSheet->RemoveBoxStyle(def2, true);
            }

            count ++;
        }
    }
#endif

    return count;
}

// Remove unused styles from a sheet, and optionally from an additional specified sheet (such as the wxRTC's sheet),
// given a buffer.
int RichTextUtilities::PurgeUnusedStyles(wxRichTextStyleSheet* sheet, wxRichTextStyleSheet* additionalSheet, wxRichTextParagraphLayoutBox& paragraphs, bool onlyAutomatic)
{
    wxArrayString paraStyles, charStyles, boxStyles, listStyles;
    FindStyles(paragraphs, paraStyles, charStyles, boxStyles, listStyles, onlyAutomatic ? FindStyles_Automatic : FindStyles_All);

    return PurgeUnusedStyles(sheet, additionalSheet, paraStyles, charStyles, boxStyles, onlyAutomatic);
}

// Merge the source sheet with a current, merged sheet that contains automatic styles.
bool RichTextUtilities::MergeStyleSheet(wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* destSheet)
{
    return MergeStyleSheets(sourceSheet, destSheet, true /* override existing definitions */, false /* not just auto styles */, true /* delete auto styles first */);
}

// Merge the styles in source sheet to destination sheet, overriding if override is true.
// Can determine which kinds of styles end up in the destination.
bool RichTextUtilities::MergeStyleSheetsEx(wxRichTextStyleSheet* sourceSheet, wxRichTextStyleSheet* destSheet,
        bool overrideExisting, bool mergeAutomatic, bool mergeNonAutomatic, bool copyBaseStyles)
{
    if (!sourceSheet || !destSheet)
        return false;

    wxRichTextFastStyleSheet fastDestSheet(destSheet);
    size_t i;
    for (i = 0; i < sourceSheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sourceSheet->GetParagraphStyle(i);
        bool isAuto = wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName());
        if ((isAuto && mergeAutomatic) || (!isAuto && mergeNonAutomatic))
        {
            wxRichTextParagraphStyleDefinition* existingDef = fastDestSheet.FindParagraphStyle(def->GetName());
            
            // Avoid duplication of names across different style types
            // TODO: want this?
            // if (!fastStyleSheet.FindCharacterStyle(def->GetName()) && !fastStyleSheet.FindListStyle(def->GetName()))
            {
                if (existingDef)
                {
                    if (overrideExisting)
                        (*existingDef) = (*def);
                }
                else
                {
                    fastDestSheet.AddParagraphStyle(new wxRichTextParagraphStyleDefinition(*def));

                    if (copyBaseStyles)
                    {
                        wxString baseStyle = def->GetBaseStyle();
                        wxString immediateBaseStyle = baseStyle;
                        wxArrayString styleNamesFound;
                        while (!baseStyle.IsEmpty())
                        {
                            wxRichTextParagraphStyleDefinition* baseDef = fastDestSheet.FindParagraphStyle(baseStyle);
                            if (!baseDef)
                            {
                                // We need to add the base styles as well
                                baseDef = sourceSheet->FindParagraphStyle(baseStyle);
                                if (baseDef)
                                {
                                    fastDestSheet.AddParagraphStyle(new wxRichTextParagraphStyleDefinition(* baseDef));
                                    baseStyle = baseDef->GetBaseStyle();

                                    if (!baseStyle.IsEmpty())
                                    {
                                        // Avoid cycles
                                        if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                                            baseStyle = wxEmptyString;
                                        else
                                            styleNamesFound.Add(baseStyle);
                                    }
                                }
                                else
                                    baseStyle = wxEmptyString;
                            }
                            else
                            {
                                baseStyle = baseDef->GetBaseStyle();
                                if (!baseStyle.IsEmpty())
                                {
                                    // Avoid cycles
                                    if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                                        baseStyle = wxEmptyString;
                                    else
                                        styleNamesFound.Add(baseStyle);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    for (i = 0; i < sourceSheet->GetListStyleCount(); i++)
    {
        wxRichTextListStyleDefinition* def = sourceSheet->GetListStyle(i);        
        bool isAuto = wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName());
        if ((isAuto && mergeAutomatic) || (!isAuto && mergeNonAutomatic))
        {
            wxRichTextListStyleDefinition* existingDef = fastDestSheet.FindListStyle(def->GetName());
            
            // Avoid duplication of names across different style types
            // TODO
            // if (!fastStyleSheet.FindCharacterStyle(def->GetName()) && !fastStyleSheet.FindParagraphStyle(def->GetName()))
            {
                if (existingDef)
                {
                    if (overrideExisting)
                        (*existingDef) = (*def);
                }
                else
                {
                    fastDestSheet.AddListStyle(new wxRichTextListStyleDefinition(*def));
                    if (copyBaseStyles)
                    {
                        wxString baseStyle = def->GetBaseStyle();
                        wxString immediateBaseStyle = baseStyle;
                        wxArrayString styleNamesFound;
                        while (!baseStyle.IsEmpty())
                        {
                            wxRichTextListStyleDefinition* baseDef = fastDestSheet.FindListStyle(baseStyle);
                            if (!baseDef)
                            {
                                // We need to add the base styles as well
                                baseDef = sourceSheet->FindListStyle(baseStyle);
                                if (baseDef)
                                {
                                    fastDestSheet.AddListStyle(new wxRichTextListStyleDefinition(* baseDef));
                                    baseStyle = baseDef->GetBaseStyle();

                                    if (!baseStyle.IsEmpty())
                                    {
                                        // Avoid cycles
                                        if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                                            baseStyle = wxEmptyString;
                                        else
                                            styleNamesFound.Add(baseStyle);
                                    }
                                }
                                else
                                    baseStyle = wxEmptyString;
                            }
                            else
                            {
                                baseStyle = baseDef->GetBaseStyle();
                                if (!baseStyle.IsEmpty())
                                {
                                    // Avoid cycles
                                    if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                                        baseStyle = wxEmptyString;
                                    else
                                        styleNamesFound.Add(baseStyle);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < sourceSheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = sourceSheet->GetBoxStyle(i);
        bool isAuto = wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName());
        if ((isAuto && mergeAutomatic) || (!isAuto && mergeNonAutomatic))
        {
            wxRichTextBoxStyleDefinition* existingDef = fastDestSheet.FindBoxStyle(def->GetName());
            
            // Avoid duplication of names across different style types
            // TODO
            // if (!fastStyleSheet.FindCharacterStyle(def->GetName()) && !fastStyleSheet.FindParagraphStyle(def->GetName()))
            {
                if (existingDef)
                {
                    if (overrideExisting)
                        (*existingDef) = (*def);
                }
                else
                {
                    fastDestSheet.AddBoxStyle(new wxRichTextBoxStyleDefinition(*def));
                    if (copyBaseStyles)
                    {
                        wxString baseStyle = def->GetBaseStyle();
                        wxString immediateBaseStyle = baseStyle;
                        wxArrayString styleNamesFound;
                        while (!baseStyle.IsEmpty())
                        {
                            wxRichTextBoxStyleDefinition* baseDef = fastDestSheet.FindBoxStyle(baseStyle);
                            if (!baseDef)
                            {
                                // We need to add the base styles as well
                                baseDef = sourceSheet->FindBoxStyle(baseStyle);
                                if (baseDef)
                                {
                                    fastDestSheet.AddBoxStyle(new wxRichTextBoxStyleDefinition(* baseDef));
                                    baseStyle = baseDef->GetBaseStyle();

                                    if (!baseStyle.IsEmpty())
                                    {
                                        // Avoid cycles
                                        if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                                            baseStyle = wxEmptyString;
                                        else
                                            styleNamesFound.Add(baseStyle);
                                    }
                                }
                                else
                                    baseStyle = wxEmptyString;
                            }
                            else
                            {
                                baseStyle = baseDef->GetBaseStyle();
                                if (!baseStyle.IsEmpty())
                                {
                                    // Avoid cycles
                                    if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                                        baseStyle = wxEmptyString;
                                    else
                                        styleNamesFound.Add(baseStyle);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
#endif
    for (i = 0; i < sourceSheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = sourceSheet->GetCharacterStyle(i);
        bool isAuto = wxAutomaticStylesHelper::IsAutomaticStyle(def->GetName());
        if ((isAuto && mergeAutomatic) || (!isAuto && mergeNonAutomatic))
        {
            wxRichTextCharacterStyleDefinition* existingDef = fastDestSheet.FindCharacterStyle(def->GetName());
            // Avoid duplication of names across different style types
            // TODO
            // if (!fastStyleSheet.FindParagraphStyle(def->GetName()) && !fastStyleSheet.FindListStyle(def->GetName()))
            {
                if (existingDef )
                {
                    if (overrideExisting)
                        (*existingDef) = (*def);
                }
                else
                {
                    fastDestSheet.AddCharacterStyle(new wxRichTextCharacterStyleDefinition(*def));
                    if (copyBaseStyles)
                    {
                        wxString baseStyle = def->GetBaseStyle();
                        wxString immediateBaseStyle = baseStyle;
                        wxArrayString styleNamesFound;
                        while (!baseStyle.IsEmpty())
                        {
                            wxRichTextCharacterStyleDefinition* baseDef = fastDestSheet.FindCharacterStyle(baseStyle);
                            if (!baseDef)
                            {
                                // We need to add the base styles as well
                                baseDef = sourceSheet->FindCharacterStyle(baseStyle);
                                if (baseDef)
                                {
                                    fastDestSheet.AddCharacterStyle(new wxRichTextCharacterStyleDefinition(* baseDef));
                                    baseStyle = baseDef->GetBaseStyle();

                                    if (!baseStyle.IsEmpty())
                                    {
                                        // Avoid cycles
                                        if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                                            baseStyle = wxEmptyString;
                                        else
                                            styleNamesFound.Add(baseStyle);
                                    }
                                }
                                else
                                    baseStyle = wxEmptyString;
                            }
                            else
                            {
                                baseStyle = baseDef->GetBaseStyle();
                                if (!baseStyle.IsEmpty())
                                {
                                    // Avoid cycles
                                    if (styleNamesFound.Index(baseStyle) != wxNOT_FOUND)
                                        baseStyle = wxEmptyString;
                                    else
                                        styleNamesFound.Add(baseStyle);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return true;
}

// Compute a style sheet that contains the styles that are in newer but not in older.
// Returns true if there are any differences.
bool RichTextUtilities::ComputeStyleSheetDifferences(wxRichTextStyleSheet* olderSheet, wxRichTextStyleSheet* newerSheet, wxRichTextStyleSheet* destSheet)
{
    int count = 0;
    size_t i;
    for (i = 0; i < newerSheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = newerSheet->GetParagraphStyle(i);
        if (!olderSheet->FindParagraphStyle(def->GetName()))
        {
            destSheet->AddParagraphStyle(new wxRichTextParagraphStyleDefinition(* def));
            count ++;
        }
    }

    for (i = 0; i < newerSheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = newerSheet->GetCharacterStyle(i);
        if (!olderSheet->FindCharacterStyle(def->GetName()))
        {
            destSheet->AddCharacterStyle(new wxRichTextCharacterStyleDefinition(* def));
            count ++;
        }
    }
    for (i = 0; i < newerSheet->GetListStyleCount(); i++)
    {
        wxRichTextListStyleDefinition* def = newerSheet->GetListStyle(i);
        if (!olderSheet->FindListStyle(def->GetName()))
        {
            destSheet->AddListStyle(new wxRichTextListStyleDefinition(* def));
            count ++;
        }
    }

#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < newerSheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = newerSheet->GetBoxStyle(i);
        if (!olderSheet->FindBoxStyle(def->GetName()))
        {
            destSheet->AddBoxStyle(new wxRichTextBoxStyleDefinition(* def));
            count ++;
        }
    }
#endif

    return (count > 0);
}


/// Finds Normal or Standard style and converts any "Current + ..." automatic paragraph styles
/// to "Normal + ...". In some cases this will revert the styles to Normal.
/// Returns the number of automatic styles added.
int RichTextUtilities::NormaliseAutomaticParagraphStyles(wxRichTextBuffer& buffer, wxRichTextStyleSheet* documentSheet, const wxString& normalParagraphStyleName1)
{
    wxAutomaticStylesHelper helper;
    int autoStyleChangeCount = 0;
    wxString normalParagraphStyleName(normalParagraphStyleName1);
    if (normalParagraphStyleName.IsEmpty())
    {
        wxArrayString names;
        names.Add(wxT("Normal"));
        names.Add(wxT("Standard"));

        size_t i;
        for (i = 0; i < names.GetCount(); i++)
        {
            if (documentSheet->FindParagraphStyle(names[i]))
            {
                normalParagraphStyleName = names[i];
                break;
            }
        }
    }

    if (!normalParagraphStyleName.IsEmpty())
    {
        wxRichTextParagraphStyleDefinition* def = documentSheet->FindParagraphStyle(normalParagraphStyleName);
        wxRichTextAttr originalAttr(def->GetStyleMergedWithBase(documentSheet));
        wxRichTextAttr attr(originalAttr);
        attr.SetParagraphStyleName(wxEmptyString);
        attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

        wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
        it.FirstParagraph();
        while (it.HasParagraph())
        {
            wxRichTextParagraph* para = it.GetCurrentParagraph();
            if (para)
            {
                if (para->GetAttributes().HasParagraphStyleName() && wxAutomaticStylesHelper::IsAutomaticStyle(para->GetAttributes().GetParagraphStyleName()) && para->GetAttributes().GetParagraphStyleName().Find(wxT("Current")) == 0)
                {
                    wxRichTextParagraphStyleDefinition* def2 = documentSheet->FindParagraphStyle(para->GetAttributes().GetParagraphStyleName());
                    if (def2)
                    {
                        wxRichTextAttr attr2(def2->GetStyleMergedWithBase(documentSheet));
                        attr2.SetParagraphStyleName(wxEmptyString);
                        attr2.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);

                        // Tidy up possibly unnecessary attributes
                        if (attr2.HasLeftIndent() && (attr2.GetLeftIndent() == 0 && attr2.GetLeftSubIndent() == 0) && !attr.HasLeftIndent())
                            attr.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_LEFT_INDENT);
                        if (attr2.HasRightIndent() && attr2.GetRightIndent() == 0 && !attr.HasRightIndent())
                            attr.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_RIGHT_INDENT);

                        wxRichTextAttr remainingAttr;
                        remainingAttr.Apply(attr2, & attr);

                        if (remainingAttr.IsDefault())
                        {
                            para->SetAttributes(originalAttr);
                        }
                        else
                        {
                            bool createdNewStyle = false;
                            wxRichTextParagraphStyleDefinition* newOrExistingStyle =
                                helper.FindOrCreateAutoParagraphStyle(documentSheet, remainingAttr,
                                normalParagraphStyleName,
                                createdNewStyle, wxEmptyString);
                            wxRichTextAttr newAttr(newOrExistingStyle->GetStyleMergedWithBase(documentSheet));
                            newAttr.SetParagraphStyleName(newOrExistingStyle->GetName());
                            para->SetAttributes(newAttr);

                            if (createdNewStyle)
                                autoStyleChangeCount ++;
                        }
                    }
                }

                wxRichTextObjectList::compatibility_iterator cnode = para->GetChildren().GetFirst();
                while (cnode)
                {
                    wxRichTextObject* obj = wxDynamicCast(cnode->GetData(), wxRichTextObject);
                    wxRichTextObjectList::compatibility_iterator cnext = cnode->GetNext();
                    
                    if (obj && wxRichTextSpecialObject::IsBufferObject(obj))
                    {
                        // Recurse into other objects that contain a buffer of further content
                        wxRichTextSpecialObject specialObject(obj);
                        wxRichTextBufferObjectInfo info(specialObject);
                        wxRichTextBuffer objBuffer;
                        info.CopyToBuffer(objBuffer);

                        int subChangeCount = NormaliseAutomaticParagraphStyles(objBuffer, documentSheet, normalParagraphStyleName);
                        if (subChangeCount > 0)
                        {
                            info.CopyFromBuffer(objBuffer);
                            info.CopyTo(specialObject);
                            specialObject.Apply(obj);

                            autoStyleChangeCount += subChangeCount;
                        }
                    }

                    cnode = cnext;
                }
            }
            it.NextParagraph();
        }
    }

    return autoStyleChangeCount;
}

// Find the commonest face name in the style sheet
wxString RichTextUtilities::GetCommonestFaceName(wxRichTextStyleSheet* sheet)
{
    wxArrayString facenames;
    wxArrayInt  frequencies;

    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);
        if (def->GetStyle().HasFontFaceName())
        {
            int idx = facenames.Index(def->GetStyle().GetFontFaceName());
            if (idx == wxNOT_FOUND)
            {
                facenames.Add(def->GetStyle().GetFontFaceName());
                frequencies.Add(1);
            }
            else
            {
                frequencies[idx] ++;
            }
        }
    }

    int highestFreq = 0;
    wxString facename;
    for (i = 0; i < facenames.GetCount(); i++)
    {
        if (frequencies[i] > highestFreq)
        {
            highestFreq = frequencies[i];
            facename = facenames[i];
        }
    }
    if (facename.IsEmpty())
    {
        wxRichTextParagraphStyleDefinition* def = sheet->FindParagraphStyle(wxT("Normal"));
        if (def && def->GetStyle().HasFontFaceName())
            facename = def->GetStyle().GetFontFaceName();
    }
    return facename;
}

// Make sure face name, point size is always set in paragraph styles.
bool RichTextUtilities::EnsureEssentialAttributesSet(wxRichTextStyleSheet* sheet, const wxString& defaultFacename1, int defaultPointSize1)
{
    wxString defaultFacename = defaultFacename1;
    if (defaultFacename.IsEmpty())
    {
        defaultFacename = GetCommonestFaceName(sheet);
        if (defaultFacename.IsEmpty())
            defaultFacename = wxT("Times New Roman");
    }
    int defaultPointSize = defaultPointSize1;
    if (defaultPointSize <= 0)
       defaultPointSize = 12;

    // First, try to fill in base styles. This may make it unnecessary to make changes
    // to styles based on these.
    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);
        if (def->GetBaseStyle().IsEmpty())
        {
            if (!def->GetStyle().HasFontFaceName())
                def->GetStyle().SetFontFaceName(defaultFacename);
            if (!def->GetStyle().HasFontSize())
                def->GetStyle().SetFontSize(defaultPointSize);
        }
    }

    // Now check the remaining styles, that are based on something
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);
        if (!def->GetBaseStyle().IsEmpty())
        {
            wxRichTextAttr attr = def->GetStyleMergedWithBase(sheet);
            if (!attr.HasFontFaceName())
                def->GetStyle().SetFontFaceName(defaultFacename);
            if (!attr.HasFontSize())
                def->GetStyle().SetFontSize(defaultPointSize);
        }
    }
    
    return true;
}

// Returns true if the paragraph contains only text objects.
bool RichTextUtilities::ContainsOnlyText(wxRichTextParagraph* para)
{
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextPlainText* plainText = wxDynamicCast(node->GetData(), wxRichTextPlainText);
        if (!plainText)
            return false;
        node = node->GetNext();
    }
    return true;
}

// Is child a descendant of parent?
bool RichTextUtilities::IsDescendantOf(wxRichTextObject* child, wxRichTextObject* parent)
{
    if (!child || !parent)
        return false;

    wxRichTextObject* o = child->GetParent();
    while (o)
    {
        if (o == parent)
            return true;
        o = o->GetParent();
    }

    return false;
}

// Returns more than zero if the paragraph contains at least one image, table or media object
int RichTextUtilities::ContainsFigure(wxRichTextParagraph* para)
{
    int count = 0;
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        if (wxRichTextSpecialObject::IsSpecialObject(obj))
        {
            wxRichTextSpecialObject specialObject(obj);
            if (specialObject.GetName() == wxT("media-object") || specialObject.GetName() == wxT("drawing-object"))
                count ++;
        }
        else
        {
            wxRichTextImage* image = wxDynamicCast(node->GetData(), wxRichTextImage);
            if (image
#ifdef wxHAVE_RICHTEXT2
                && image->GetProperties().GetPropertyString(wxT("Role")) != wxT("presentation")
#endif
                )
                count ++;
#ifdef wxHAVE_RICHTEXT2
            wxRichTextImageField* field = wxDynamicCast(node->GetData(), wxRichTextImageField);
            if (field
                && field->GetProperties().GetPropertyString(wxT("Role")) != wxT("presentation")
                )
                count ++;
#endif
#ifdef wxHAVE_RICHTEXT2
            wxRichTextTable* table = wxDynamicCast(node->GetData(), wxRichTextTable);
            if (table)
                count ++;
#endif
        }
        node = node->GetNext();
    }
    return count;
}

// Returns an object that is either selected or found as a single object (only) in the paragraph.
// There must not be any other non-empty text in the paragraph.
wxRichTextObject* RichTextUtilities::GetSingleOrSelectedFigure(wxRichTextParagraph* para)
{
    // First look at the selection.
    wxRichTextBuffer* buf = para->GetBuffer();
    if (!buf)
        return NULL;
    wxRichTextCtrl* ctrl = buf->GetRichTextCtrl();
    if (ctrl && ctrl->HasSelection() && ctrl->GetSelectionRange().GetLength() == 2)
    {
        wxRichTextObject* obj = para->FindObjectAtPosition(ctrl->GetSelectionRange().GetStart());
        if (obj &&
              (obj->IsKindOf(CLASSINFO(wxRichTextImage))
#ifdef wxHAVE_RICHTEXT2
              || obj->IsKindOf(CLASSINFO(wxRichTextImageField))
              || obj->IsKindOf(CLASSINFO(wxRichTextTable))
#endif
               ))
        {
            return obj;
        }
    }

    // Now see if there's just a single relevant object in this paragraph.
    wxRichTextObject* foundObject = NULL;

    int objCount = 0;
    int textCount = 0;
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        wxRichTextPlainText* text = wxDynamicCast(obj, wxRichTextPlainText);
        wxRichTextImage* image = wxDynamicCast(obj, wxRichTextImage);
#ifdef wxHAVE_RICHTEXT2
        wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
        wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);
#endif

        if (image
#ifdef wxHAVE_RICHTEXT2
            || imageField || table
#endif
            )
        {
            foundObject = obj;
            objCount ++;
        }
        else if (text)
        {
            textCount = text->GetText().Length();
        }
        // When we implement this, also update code that uses it plus the selected-object code above
#if 0
        else if (wxRichTextSpecialObject::IsSpecialObject(obj))
        {
            wxRichTextSpecialObject specialObject(obj);
            if (specialObject.GetName() == wxT("media-object"))
            {
                foundObject = obj;
                count ++;
            }
        }
#endif
        else
            // Some other object, inc the object count
            objCount ++;
        node = node->GetNext();
    }

    if (objCount == 1 && foundObject && textCount == 0)
        return foundObject;
    return NULL;
}

// Returns true if the object contains a table.
bool RichTextUtilities::ContainsTable(wxRichTextCompositeObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextObjectList::compatibility_iterator node = obj->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* child = node->GetData();
        if (child->GetClassInfo() == CLASSINFO(wxRichTextTable))
            return true;

        wxRichTextCompositeObject* composite = wxDynamicCast(child, wxRichTextCompositeObject);
        if (composite)
        {
            if (ContainsTable(composite))
                return true;
        }

        node = node->GetNext();
    }
#endif
    return false;
}

// Returns an object in one paragraph (para2) that is equivalent to an object in the other paragraph (para1).
// Use this when we've copied a paragraph and want to change properties in an object in the
// new paragraph
wxRichTextObject* RichTextUtilities::GetMatchingObject(wxRichTextParagraph* para1, wxRichTextParagraph* para2, wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    if (obj == NULL)
        return NULL;

    wxRichTextDrawingContext context(NULL);
    para1->Defragment(context);
    para2->Defragment(context);

    wxRichTextObjectList::compatibility_iterator node1 = para1->GetChildren().GetFirst();
    wxRichTextObjectList::compatibility_iterator node2 = para2->GetChildren().GetFirst();
    while (node1 && node2)
    {
        wxRichTextObject* obj1 = node1->GetData();
        wxRichTextObject* obj2 = node2->GetData();

        if (obj == obj1 && obj1->GetClassInfo() == obj2->GetClassInfo())
            return obj2;

        node1 = node1->GetNext();
        node2 = node2->GetNext();
    }
#endif
    return NULL;
}

// Returns true if the buffer contains this tag.
bool RichTextUtilities::ContainsTag(wxRichTextBuffer& buffer, const wxString& tag, bool startTag)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextIterator it(& buffer, wxRichTextIterator::NORECURSE);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextField* field = wxDynamicCast(it.GetCurrentObject(), wxRichTextField);
        if (field && field->GetProperties().GetPropertyString(wxT("object-name")) == wxT("element"))
        {
            if ((field->GetProperties().GetPropertyString(wxT("ActualTag")) == tag) &&
                ((startTag && field->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes")) ||
                 (!startTag && field->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes"))))
            {
                return true;
            }
        }
        it.NextObject();
    }
#endif
    return false;
}

// Returns true if the paragraph contains this tag.
bool RichTextUtilities::ContainsTag(wxRichTextParagraph* para, const wxString& tag, bool startTag)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextField* field = wxDynamicCast(node->GetData(), wxRichTextField);
        if (field && field->GetProperties().GetPropertyString(wxT("object-name")) == wxT("element"))
        {
            if ((field->GetProperties().GetPropertyString(wxT("ActualTag")) == tag) &&
                ((startTag && field->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes")) ||
                 (!startTag && field->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes"))))
            {
                return true;
            }
        }
        node = node->GetNext();
    }
#endif
    return false;
}

// Returns true if the paragraph contains this object type.
bool RichTextUtilities::ContainsObject(wxRichTextParagraph* para, const wxString& objType)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextField* field = wxDynamicCast(node->GetData(), wxRichTextField);
        if (field && field->GetProperties().GetPropertyString(wxT("object-name")) == objType)
        {
            return true;
        }
        node = node->GetNext();
    }
#endif
    return false;
}

// Returns true if the paragraph contains non-empty text objects
bool RichTextUtilities::ContainsText(wxRichTextParagraph* para)
{
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextPlainText* text = wxDynamicCast(node->GetData(), wxRichTextPlainText);
        if (text && !text->GetText().IsEmpty())
            return true;
        node = node->GetNext();
    }
    return false;
}

// Returns true if the paragraph only contains empty text objects
bool RichTextUtilities::EffectivelyEmpty(wxRichTextParagraph* para, wxRichTextObject* exceptObj)
{
    int nonEmptyObjCount = 0;

    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = wxDynamicCast(node->GetData(), wxRichTextObject);
        wxRichTextPlainText* text = wxDynamicCast(node->GetData(), wxRichTextPlainText);
        if ((!text || !text->GetText().IsEmpty()) && (!exceptObj || exceptObj != obj))
            nonEmptyObjCount ++;

        node = node->GetNext();
    }

    return nonEmptyObjCount == 0;
}

// Returns true if the buffer only contains empty text objects
bool RichTextUtilities::EffectivelyEmpty(wxRichTextParagraphLayoutBox* buf)
{
    wxRichTextObjectList::compatibility_iterator node = buf->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
        if (para && !EffectivelyEmpty(para))
            return false;

        node = node->GetNext();
    }

    return true;
}

// Returns true if the paragraph contains one or more containers
bool RichTextUtilities::ContainsContainers(wxRichTextParagraph* para)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraphLayoutBox* container = wxDynamicCast(node->GetData(), wxRichTextParagraphLayoutBox);
        if (container)
            return true;
        node = node->GetNext();
    }
#endif
    return false;
}

// Returns true if the paragraph contains leading tabs
bool RichTextUtilities::ContainsLeadingTabs(wxRichTextParagraph* para)
{
    wxRichTextPlainText* text = GetFirstTextObject(para, true /* first non-empty object */);
    if (text && text->GetText().Length() > 0 && text->GetText()[0] == wxT('\t'))
        return true;
    else
        return false;
}

// Removes all tabs
bool RichTextUtilities::RemoveTabs(wxRichTextParagraph* para)
{
    int count = 0;
    wxRichTextObjectList::compatibility_iterator node = para ? para->GetChildren().GetFirst() : NULL;
    while (node)
    {
        wxRichTextPlainText* text = wxDynamicCast(node->GetData(), wxRichTextPlainText);
        if (text && !text->GetText().IsEmpty())
        {
            if (text->GetText().Find(wxT('\t')) != wxNOT_FOUND)
            {
                wxString str(text->GetText());
                str.Replace(wxT("\t"), wxEmptyString);
                text->SetText(str);
                count ++;
            }
        }
        node = node->GetNext();
    }
    return (count > 0);
}

// Removes fields and objects that could get in the way of
// showing text as regular text, including bookmarks and fields.
bool RichTextUtilities::RemoveVisualHindrances(wxRichTextCompositeObject* parent)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextObjectList::compatibility_iterator node = parent ? parent->GetChildren().GetFirst() : NULL;
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        wxRichTextPlainText* text = wxDynamicCast(obj, wxRichTextPlainText);
        wxRichTextImage* image = wxDynamicCast(obj, wxRichTextImage);
        wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);
        wxRichTextBox* box = wxDynamicCast(obj, wxRichTextBox);
        wxRichTextCell* cell = wxDynamicCast(obj, wxRichTextCell);
        wxRichTextField* field = wxDynamicCast(obj, wxRichTextField);
        wxString fieldName = field ? field->GetProperties().GetPropertyString(wxT("FieldType")) : wxString();
        if (box)
        {
            RemoveVisualHindrances(box);
            node = node->GetNext();
        }
        else if (table)
        {
            RemoveVisualHindrances(table);
            node = node->GetNext();
        }
        else if (cell)
        {
            RemoveVisualHindrances(cell);
            node = node->GetNext();
        }
        else if (field)
        {
            if (fieldName == wxT("date") || fieldName == wxT("sequence") || fieldName == wxT("variable-set") || fieldName == wxT("variable-get") || fieldName == wxT("cross-ref"))
            {
                // These are visually OK
                node = node->GetNext();
            }
            else
            {
                // These will look weird in the book, so remove.
                node = node->GetNext();
                parent->RemoveChild(obj, true);
            }
        }
        else if (obj && !text && !image)
        {
            node = node->GetNext();
            parent->RemoveChild(obj, true);

        }
        else if (text)
        {
            // Remove link underlining
            if (text->GetAttributes().HasFontUnderlined())
            {
                wxRichTextAttr attr = text->GetAttributes();
                attr.SetFlags(attr.GetFlags() & ~(wxTEXT_ATTR_FONT_UNDERLINE | wxTEXT_ATTR_TEXT_COLOUR));
                text->SetAttributes(attr);
            }
            node = node->GetNext();
        }
        else
            node = node->GetNext();
    }
#endif
    return true;
}

// Is this object in a box or table?
bool RichTextUtilities::IsContainedInTableOrBox(wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
    while (parent)
    {
        wxRichTextTable* table = wxDynamicCast(parent, wxRichTextTable);
        wxRichTextBox* box = wxDynamicCast(parent, wxRichTextBox);
        wxRichTextCell* cell = wxDynamicCast(parent, wxRichTextCell);

        if (table || box || cell)
            return true;

        parent = wxDynamicCast(parent->GetParent(), wxRichTextCompositeObject);
    }
#endif

    return false;
}

// Is this object in a table?
bool RichTextUtilities::IsContainedInTable(wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
    while (parent)
    {
        wxRichTextTable* table = wxDynamicCast(parent, wxRichTextTable);

        if (table)
            return true;

        parent = wxDynamicCast(parent->GetParent(), wxRichTextCompositeObject);
    }
#endif

    return false;
}

// Find the effective background of the ancestor
wxColour RichTextUtilities::GetEffectiveBackgroundColour(wxRichTextObject* obj)
{
    if (obj)
    {
        wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
        while (parent)
        {
            if (parent->GetAttributes().HasBackgroundColour())
                return parent->GetAttributes().GetBackgroundColour();

            parent = wxDynamicCast(parent->GetParent(), wxRichTextCompositeObject);
        }
    }

    return *wxWHITE;
}

// Does this buffer contain URLs?
bool RichTextUtilities::ContainsURLs(wxRichTextBuffer& buffer)
{
    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxString url = wxRichTextSpecialObject::GetActualURL(it.GetCurrentObject());
        if (!url.IsEmpty())
        {
            wxRichTextURLParser parser(url);
            if (parser.HasURL())
                return true;
        }
        it.NextObject();
    }
    return false;
}

// Does this buffer contain images? Returns the first, or NULL.
wxRichTextImage* RichTextUtilities::ContainsImage(wxRichTextBuffer& buffer)
{
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextImage* image = wxDynamicCast(it.GetCurrentObject(), wxRichTextImage);
        if (image)
            return image;
        it.NextObject();
    }
    return NULL;
}

#ifdef wxHAVE_RICHTEXT2
// Move the content from the box and remove the box
bool RichTextUtilities::RemoveBox(wxRichTextBox* box)
{
    wxRichTextParagraph* para = wxDynamicCast(box->GetParent(), wxRichTextParagraph);
    if (para)
    {
        wxRichTextParagraph* nextPara = wxDynamicCast(RichTextUtilities::GetNextSibling(para), wxRichTextParagraph);
        wxRichTextParagraphLayoutBox* container = wxDynamicCast(para->GetParent(), wxRichTextParagraphLayoutBox);
        if (container)
        {
            wxRichTextObjectList::compatibility_iterator node = box->GetChildren().GetFirst();
            while (node)
            {
                wxRichTextObjectList::compatibility_iterator next = node->GetNext();
                wxRichTextParagraph* p = wxDynamicCast(node->GetData(), wxRichTextParagraph);
                if (p)
                {
                    p->SetParent(NULL);
                    node->SetData(NULL);
                    box->GetChildren().DeleteNode(node);

                    if (nextPara)
                        container->InsertChild(p, nextPara);
                    else
                        container->AppendChild(p);
                }
                node = next;
            }
            para->RemoveChild(box, true);
        }
        else
            return false;
    }
    else
        return false;
    return true;
}

// Find a single box in the paragraph, if only one
wxRichTextBox* RichTextUtilities::FindSingleBox(wxRichTextParagraph* para)
{
    wxRichTextBox* box = NULL;
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        if (obj->GetClassInfo() == CLASSINFO(wxRichTextBox))
        {
            if (!box)
                box = wxDynamicCast(obj, wxRichTextBox);
            else
                return NULL;
        }
        else if (obj->GetClassInfo() == CLASSINFO(wxRichTextPlainText))
        {
            // Empty strings are allowed
            wxRichTextPlainText* text = wxDynamicCast(obj, wxRichTextPlainText);
            if (text && !text->GetText().IsEmpty())
                return NULL;
        }
        else if (obj->GetClassInfo() == CLASSINFO(wxRichTextField) && obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("bookmark"))
        {
            // OK, it's just a bookmark
        }
        else
            return NULL;

        node = node->GetNext();
    }
    return box;
}

// Find a table in the paragraph.
wxRichTextTable* RichTextUtilities::FindTable(wxRichTextParagraph* para)
{
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        if (obj->GetClassInfo() == CLASSINFO(wxRichTextTable))
        {
            return wxDynamicCast(obj, wxRichTextTable);
        }

        node = node->GetNext();
    }
    return NULL;
}

// Does this box have any borders?
bool RichTextUtilities::HasBorders(const wxRichTextAttr& boxAttr)
{
    const wxTextBoxAttr& attr(boxAttr.GetTextBoxAttr());
    bool noBorder =
        (!attr.GetTopBorder().IsValid() || (attr.GetTopBorder().GetWidth().GetValue() == 0)) &&
        (!attr.GetLeftBorder().IsValid() || (attr.GetLeftBorder().GetWidth().GetValue() == 0)) &&
        (!attr.GetRightBorder().IsValid() || (attr.GetRightBorder().GetWidth().GetValue() == 0)) &&
        (!attr.GetBottomBorder().IsValid() || (attr.GetBottomBorder().GetWidth().GetValue() == 0));
    
    return !noBorder;
}

#endif

// Find a single image in the paragraph, if only one
wxRichTextImage* RichTextUtilities::FindSingleImage(wxRichTextParagraph* para)
{
    wxRichTextImage* image = NULL;
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        if (obj->GetClassInfo() == CLASSINFO(wxRichTextImage))
        {
            if (!image)
                image = wxDynamicCast(obj, wxRichTextImage);
            else
                return NULL;
        }
        else if (obj->GetClassInfo() == CLASSINFO(wxRichTextPlainText))
        {
            // Empty strings are allowed
            wxRichTextPlainText* text = wxDynamicCast(obj, wxRichTextPlainText);
            if (text && !text->GetText().IsEmpty())
                return NULL;
        }
#ifdef wxHAVE_RICHTEXT2
        else if (obj->GetClassInfo() == CLASSINFO(wxRichTextField) && obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("bookmark"))
        {
            // OK, it's just a bookmark
        }
#endif
		else
            return NULL;

        node = node->GetNext();
    }
    return image;
}

// Resizes images to a maximum width
void RichTextUtilities::ResizeImages(wxRichTextBuffer* buffer, int maxWidth)
{
    wxRichTextIterator it(buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextImage* imageObj = wxDynamicCast(it.GetCurrentObject(), wxRichTextImage);
        if (imageObj)
        {
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
            wxRichTextImageBlock& block = imageObj->GetImageBlock();
            if (block.IsOk())
            {
                wxImage im;
                if (block.Load(im))
                {
                    if (im.GetWidth() > maxWidth)
                    {
                        int height = (int) (double(im.GetHeight()) * (double(maxWidth)/double(im.GetWidth())));
                        im.Rescale(maxWidth, height, wxIMAGE_QUALITY_HIGH);
                        wxBitmap bmp = wxBitmap(im);
                        imageObj->SetImageCache(bmp);
                    }
                }
            }
#else
            if (imageObj->LoadFromBlock() && imageObj->GetImage().IsOk())
            {
                if (imageObj->GetImage().GetWidth() > maxWidth)
                {
                    wxImage im(imageObj->GetImage());
                    int height = (int) (double(im.GetHeight()) * (double(maxWidth)/double(im.GetWidth())));
                    im.Rescale(maxWidth, height, wxIMAGE_QUALITY_HIGH);
                    imageObj->SetImage(im);
                }
            }
#endif
        }
        
        it.NextObject();
    }
}

// Does this object contain an image?
bool RichTextUtilities::ContainsImage(wxRichTextObject * obj)
{
    if (obj->IsKindOf(CLASSINFO(wxRichTextImage))
#ifdef wxHAVE_RICHTEXT2
        ||
        obj->IsKindOf(CLASSINFO(wxRichTextImageField))
#endif
        )
        return true;

    wxRichTextCompositeObject* comp = wxDynamicCast(obj, wxRichTextCompositeObject);
    if (comp)
    {
        wxRichTextObjectList::compatibility_iterator node = comp->GetChildren().GetFirst();
        while (node)
        {
            wxRichTextObject* child = node->GetData();
            if (ContainsImage(child))
                return true;
            node = node->GetNext();
        }
    }

    return false;
}

// Fixes style sheet for ODT such that paragraph spacing is always specified
// since inheritance seems to fail for LibreOffice if only one is specified.
void RichTextUtilities::FixStyleSheetForODTInheritance(wxRichTextStyleSheet* sheet)
{
    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);
        if (!def->GetBaseStyle().IsEmpty())
        {
            if ((def->GetStyle().HasParagraphSpacingAfter() && !def->GetStyle().HasParagraphSpacingBefore()) ||
                (!def->GetStyle().HasParagraphSpacingAfter() && def->GetStyle().HasParagraphSpacingBefore()))
            {
                wxArrayString seen;
                wxString baseStyleName = def->GetBaseStyle();
                while (!baseStyleName.IsEmpty() && seen.Index(baseStyleName) == wxNOT_FOUND)
                {
                    wxRichTextParagraphStyleDefinition* base = sheet->FindParagraphStyle(baseStyleName);
                    if (!base)
                        break;

                    if (def->GetStyle().HasParagraphSpacingAfter() && !def->GetStyle().HasParagraphSpacingBefore())
                    {
                        if (base->GetStyle().HasParagraphSpacingBefore())
                        {
                            def->GetStyle().SetParagraphSpacingBefore(base->GetStyle().GetParagraphSpacingBefore());
                            break;
                        }
                    }
                    else if (!def->GetStyle().HasParagraphSpacingAfter() && def->GetStyle().HasParagraphSpacingBefore())
                    {
                        if (base->GetStyle().HasParagraphSpacingAfter())
                        {
                            def->GetStyle().SetParagraphSpacingAfter(base->GetStyle().GetParagraphSpacingAfter());
                            break;
                        }
                    }

                    seen.Add(baseStyleName);
                    baseStyleName = base->GetBaseStyle();
                }
            }
        }            
    }
}


// Collects the attributes that are common to a range of content, building up a note of
// which attributes are absent in some objects and which clash in some objects.
void RichTextUtilities::CollectCommonAttributes(wxRichTextAttr& currentStyle, const wxRichTextAttr& attr, wxRichTextAttr& clashingAttr, wxRichTextAttr& absentAttr)
{
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
    wxTextAttrCollectCommonAttributes(currentStyle, attr, clashingAttr, absentAttr);
#endif
    // TODO, maybe
#if 0
    absentAttr.SetFlags(absentAttr.GetFlags() | (~attr.GetFlags() & wxTEXT_ATTR_ALL));
    absentAttr.SetTextEffectFlags(absentAttr.GetTextEffectFlags() | (~attr.GetTextEffectFlags() & 0xFFFF));

    long forbiddenFlags = clashingAttr.GetFlags()|absentAttr.GetFlags();

    if (attr.HasFont())
    {
        // If different font size units are being used, this is a clash.
        if (((attr.GetFlags() & wxTEXT_ATTR_FONT_SIZE) | (currentStyle.GetFlags() & wxTEXT_ATTR_FONT_SIZE)) == wxTEXT_ATTR_FONT_SIZE)
        {
            currentStyle.SetFontSize(0);
            currentStyle.RemoveFlag(wxTEXT_ATTR_FONT_SIZE);
            clashingAttr.AddFlag(wxTEXT_ATTR_FONT_SIZE);
        }
        else
        {
            if (attr.HasFontPointSize() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_FONT_POINT_SIZE))
            {
                if (currentStyle.HasFontPointSize())
                {
                    if (currentStyle.GetFontSize() != attr.GetFontSize())
                    {
                        // Clash of attr - mark as such
                        clashingAttr.AddFlag(wxTEXT_ATTR_FONT_POINT_SIZE);
                        currentStyle.RemoveFlag(wxTEXT_ATTR_FONT_POINT_SIZE);
                    }
                }
                else
                    currentStyle.SetFontSize(attr.GetFontSize());
            }

            if (attr.HasFontPixelSize() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_FONT_PIXEL_SIZE))
            {
                if (currentStyle.HasFontPixelSize())
                {
                    if (currentStyle.GetFontSize() != attr.GetFontSize())
                    {
                        // Clash of attr - mark as such
                        clashingAttr.AddFlag(wxTEXT_ATTR_FONT_PIXEL_SIZE);
                        currentStyle.RemoveFlag(wxTEXT_ATTR_FONT_PIXEL_SIZE);
                    }
                }
                else
                    currentStyle.SetFontPixelSize(attr.GetFontSize());
            }
        }

        if (attr.HasFontItalic() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_FONT_ITALIC))
        {
            if (currentStyle.HasFontItalic())
            {
                if (currentStyle.GetFontStyle() != attr.GetFontStyle())
                {
                    // Clash of attr - mark as such
                    clashingAttr.AddFlag(wxTEXT_ATTR_FONT_ITALIC);
                    currentStyle.RemoveFlag(wxTEXT_ATTR_FONT_ITALIC);
                }
            }
            else
                currentStyle.SetFontStyle(attr.GetFontStyle());
        }

        if (attr.HasFontFamily() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_FONT_FAMILY))
        {
            if (currentStyle.HasFontFamily())
            {
                if (currentStyle.GetFontFamily() != attr.GetFontFamily())
                {
                    // Clash of attr - mark as such
                    clashingAttr.AddFlag(wxTEXT_ATTR_FONT_FAMILY);
                    currentStyle.RemoveFlag(wxTEXT_ATTR_FONT_FAMILY);
                }
            }
            else
                currentStyle.SetFontFamily(attr.GetFontFamily());
        }

        if (attr.HasFontWeight() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_FONT_WEIGHT))
        {
            if (currentStyle.HasFontWeight())
            {
                if (currentStyle.GetFontWeight() != attr.GetFontWeight())
                {
                    // Clash of attr - mark as such
                    clashingAttr.AddFlag(wxTEXT_ATTR_FONT_WEIGHT);
                    currentStyle.RemoveFlag(wxTEXT_ATTR_FONT_WEIGHT);
                }
            }
            else
                currentStyle.SetFontWeight(attr.GetFontWeight());
        }

        if (attr.HasFontFaceName() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_FONT_FACE))
        {
            if (currentStyle.HasFontFaceName())
            {
                wxString faceName1(currentStyle.GetFontFaceName());
                wxString faceName2(attr.GetFontFaceName());

                if (faceName1 != faceName2)
                {
                    // Clash of attr - mark as such
                    clashingAttr.AddFlag(wxTEXT_ATTR_FONT_FACE);
                    currentStyle.RemoveFlag(wxTEXT_ATTR_FONT_FACE);
                }
            }
            else
                currentStyle.SetFontFaceName(attr.GetFontFaceName());
        }

        if (attr.HasFontUnderlined() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_FONT_UNDERLINE))
        {
            if (currentStyle.HasFontUnderlined())
            {
                if (currentStyle.GetFontUnderlined() != attr.GetFontUnderlined())
                {
                    // Clash of attr - mark as such
                    clashingAttr.AddFlag(wxTEXT_ATTR_FONT_UNDERLINE);
                    currentStyle.RemoveFlag(wxTEXT_ATTR_FONT_UNDERLINE);
                }
            }
            else
                currentStyle.SetFontUnderlined(attr.GetFontUnderlined());
        }

        if (attr.HasFontStrikethrough() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_FONT_STRIKETHROUGH))
        {
            if (currentStyle.HasFontStrikethrough())
            {
                if (currentStyle.GetFontStrikethrough() != attr.GetFontStrikethrough())
                {
                    // Clash of attr - mark as such
                    clashingAttr.AddFlag(wxTEXT_ATTR_FONT_STRIKETHROUGH);
                    currentStyle.RemoveFlag(wxTEXT_ATTR_FONT_STRIKETHROUGH);
                }
            }
            else
                currentStyle.SetFontStrikethrough(attr.GetFontStrikethrough());
        }
    }

    if (attr.HasTextColour() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_TEXT_COLOUR))
    {
        if (currentStyle.HasTextColour())
        {
            if (currentStyle.GetTextColour() != attr.GetTextColour())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_TEXT_COLOUR);
                currentStyle.RemoveFlag(wxTEXT_ATTR_TEXT_COLOUR);
            }
        }
        else
            currentStyle.SetTextColour(attr.GetTextColour());
    }

    if (attr.HasBackgroundColour() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_BACKGROUND_COLOUR))
    {
        if (currentStyle.HasBackgroundColour())
        {
            if (currentStyle.GetBackgroundColour() != attr.GetBackgroundColour())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_BACKGROUND_COLOUR);
                currentStyle.RemoveFlag(wxTEXT_ATTR_BACKGROUND_COLOUR);
            }
        }
        else
            currentStyle.SetBackgroundColour(attr.GetBackgroundColour());
    }

    if (attr.HasAlignment() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_ALIGNMENT))
    {
        if (currentStyle.HasAlignment())
        {
            if (currentStyle.GetAlignment() != attr.GetAlignment())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_ALIGNMENT);
                currentStyle.RemoveFlag(wxTEXT_ATTR_ALIGNMENT);
            }
        }
        else
            currentStyle.SetAlignment(attr.GetAlignment());
    }

    if (attr.HasTabs() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_TABS))
    {
        if (currentStyle.HasTabs())
        {
            if (!wxRichTextTabsEq(currentStyle.GetTabs(), attr.GetTabs()))
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_TABS);
                currentStyle.RemoveFlag(wxTEXT_ATTR_TABS);
            }
        }
        else
            currentStyle.SetTabs(attr.GetTabs());
    }

    if (attr.HasLeftIndent() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_LEFT_INDENT))
    {
        if (currentStyle.HasLeftIndent())
        {
            if (currentStyle.GetLeftIndent() != attr.GetLeftIndent() || currentStyle.GetLeftSubIndent() != attr.GetLeftSubIndent())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_LEFT_INDENT);
                currentStyle.RemoveFlag(wxTEXT_ATTR_LEFT_INDENT);
            }
        }
        else
            currentStyle.SetLeftIndent(attr.GetLeftIndent(), attr.GetLeftSubIndent());
    }

    if (attr.HasRightIndent() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_RIGHT_INDENT))
    {
        if (currentStyle.HasRightIndent())
        {
            if (currentStyle.GetRightIndent() != attr.GetRightIndent())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_RIGHT_INDENT);
                currentStyle.RemoveFlag(wxTEXT_ATTR_RIGHT_INDENT);
            }
        }
        else
            currentStyle.SetRightIndent(attr.GetRightIndent());
    }

    if (attr.HasParagraphSpacingAfter() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_PARA_SPACING_AFTER))
    {
        if (currentStyle.HasParagraphSpacingAfter())
        {
            if (currentStyle.GetParagraphSpacingAfter() != attr.GetParagraphSpacingAfter())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_PARA_SPACING_AFTER);
                currentStyle.RemoveFlag(wxTEXT_ATTR_PARA_SPACING_AFTER);
            }
        }
        else
            currentStyle.SetParagraphSpacingAfter(attr.GetParagraphSpacingAfter());
    }

    if (attr.HasParagraphSpacingBefore() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_PARA_SPACING_BEFORE))
    {
        if (currentStyle.HasParagraphSpacingBefore())
        {
            if (currentStyle.GetParagraphSpacingBefore() != attr.GetParagraphSpacingBefore())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_PARA_SPACING_BEFORE);
                currentStyle.RemoveFlag(wxTEXT_ATTR_PARA_SPACING_BEFORE);
            }
        }
        else
            currentStyle.SetParagraphSpacingBefore(attr.GetParagraphSpacingBefore());
    }

    if (attr.HasLineSpacing() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_LINE_SPACING))
    {
        if (currentStyle.HasLineSpacing())
        {
            if (currentStyle.GetLineSpacing() != attr.GetLineSpacing())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_LINE_SPACING);
                currentStyle.RemoveFlag(wxTEXT_ATTR_LINE_SPACING);
            }
        }
        else
            currentStyle.SetLineSpacing(attr.GetLineSpacing());
    }

    if (attr.HasCharacterStyleName() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_CHARACTER_STYLE_NAME))
    {
        if (currentStyle.HasCharacterStyleName())
        {
            if (currentStyle.GetCharacterStyleName() != attr.GetCharacterStyleName())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_CHARACTER_STYLE_NAME);
                currentStyle.RemoveFlag(wxTEXT_ATTR_CHARACTER_STYLE_NAME);
            }
        }
        else
            currentStyle.SetCharacterStyleName(attr.GetCharacterStyleName());
    }

    if (attr.HasParagraphStyleName() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_PARAGRAPH_STYLE_NAME))
    {
        if (currentStyle.HasParagraphStyleName())
        {
            if (currentStyle.GetParagraphStyleName() != attr.GetParagraphStyleName())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
                currentStyle.RemoveFlag(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
            }
        }
        else
            currentStyle.SetParagraphStyleName(attr.GetParagraphStyleName());
    }

    if (attr.HasListStyleName() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_LIST_STYLE_NAME))
    {
        if (currentStyle.HasListStyleName())
        {
            if (currentStyle.GetListStyleName() != attr.GetListStyleName())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_LIST_STYLE_NAME);
                currentStyle.RemoveFlag(wxTEXT_ATTR_LIST_STYLE_NAME);
            }
        }
        else
            currentStyle.SetListStyleName(attr.GetListStyleName());
    }

    if (attr.HasBulletStyle() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_BULLET_STYLE))
    {
        if (currentStyle.HasBulletStyle())
        {
            if (currentStyle.GetBulletStyle() != attr.GetBulletStyle())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_BULLET_STYLE);
                currentStyle.RemoveFlag(wxTEXT_ATTR_BULLET_STYLE);
            }
        }
        else
            currentStyle.SetBulletStyle(attr.GetBulletStyle());
    }

    if (attr.HasBulletNumber() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_BULLET_NUMBER))
    {
        if (currentStyle.HasBulletNumber())
        {
            if (currentStyle.GetBulletNumber() != attr.GetBulletNumber())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_BULLET_NUMBER);
                currentStyle.RemoveFlag(wxTEXT_ATTR_BULLET_NUMBER);
            }
        }
        else
            currentStyle.SetBulletNumber(attr.GetBulletNumber());
    }

    if (attr.HasBulletText() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_BULLET_TEXT))
    {
        if (currentStyle.HasBulletText())
        {
            if (currentStyle.GetBulletText() != attr.GetBulletText())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_BULLET_TEXT);
                currentStyle.RemoveFlag(wxTEXT_ATTR_BULLET_TEXT);
            }
        }
        else
        {
            currentStyle.SetBulletText(attr.GetBulletText());
            currentStyle.SetBulletFont(attr.GetBulletFont());
        }
    }

    if (attr.HasBulletName() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_BULLET_NAME))
    {
        if (currentStyle.HasBulletName())
        {
            if (currentStyle.GetBulletName() != attr.GetBulletName())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_BULLET_NAME);
                currentStyle.RemoveFlag(wxTEXT_ATTR_BULLET_NAME);
            }
        }
        else
        {
            currentStyle.SetBulletName(attr.GetBulletName());
        }
    }

    if (attr.HasURL() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_URL))
    {
        if (currentStyle.HasURL())
        {
            if (currentStyle.GetURL() != attr.GetURL())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_URL);
                currentStyle.RemoveFlag(wxTEXT_ATTR_URL);
            }
        }
        else
        {
            currentStyle.SetURL(attr.GetURL());
        }
    }

    if (attr.HasTextEffects() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_EFFECTS))
    {
        if (currentStyle.HasTextEffects())
        {
            // We need to find the bits in the new attr that are different:
            // just look at those bits that are specified by the new attr.

            // We need to remove the bits and flags that are not common between current attr
            // and new attr. In so doing we need to take account of the styles absent from one or more of the
            // previous styles.

            int currentRelevantTextEffects = currentStyle.GetTextEffects() & attr.GetTextEffectFlags();
            int newRelevantTextEffects = attr.GetTextEffects() & attr.GetTextEffectFlags();

            if (currentRelevantTextEffects != newRelevantTextEffects)
            {
                // Find the text effects that were different, using XOR
                int differentEffects = currentRelevantTextEffects ^ newRelevantTextEffects;

                // Clash of attr - mark as such
                clashingAttr.SetTextEffectFlags(clashingAttr.GetTextEffectFlags() | differentEffects);
                currentStyle.SetTextEffectFlags(currentStyle.GetTextEffectFlags() & ~differentEffects);
            }
        }
        else
        {
            currentStyle.SetTextEffects(attr.GetTextEffects());
            currentStyle.SetTextEffectFlags(attr.GetTextEffectFlags());
        }

        // Mask out the flags and values that cannot be common because they were absent in one or more objecrs
        // that we've looked at so far
        currentStyle.SetTextEffects(currentStyle.GetTextEffects() & ~absentAttr.GetTextEffectFlags());
        currentStyle.SetTextEffectFlags(currentStyle.GetTextEffectFlags() & ~absentAttr.GetTextEffectFlags());

        if (currentStyle.GetTextEffectFlags() == 0)
            currentStyle.RemoveFlag(wxTEXT_ATTR_EFFECTS);
    }

    if (attr.HasOutlineLevel() && !wxHasStyle(forbiddenFlags, wxTEXT_ATTR_OUTLINE_LEVEL))
    {
        if (currentStyle.HasOutlineLevel())
        {
            if (currentStyle.GetOutlineLevel() != attr.GetOutlineLevel())
            {
                // Clash of attr - mark as such
                clashingAttr.AddFlag(wxTEXT_ATTR_OUTLINE_LEVEL);
                currentStyle.RemoveFlag(wxTEXT_ATTR_OUTLINE_LEVEL);
            }
        }
        else
            currentStyle.SetOutlineLevel(attr.GetOutlineLevel());
    }
#endif
}

// Sets a character in the paragraph at the given index, starting from 0 at the beginning of the paragraph.
bool RichTextUtilities::SetCharacter(wxRichTextParagraph& paragraph, int pos, wxChar ch)
{
    int startPos = paragraph.GetRange().GetStart();
    int actualPos = pos + startPos;
    wxRichTextObjectList::compatibility_iterator node = paragraph.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextPlainText* plainText = wxDynamicCast(node->GetData(), wxRichTextPlainText);
        if (plainText && (actualPos >= plainText->GetRange().GetStart()) && (actualPos <= plainText->GetRange().GetEnd()))
        {
            int idx = actualPos - plainText->GetRange().GetStart();
            if (idx >= 0 && idx < (int) (plainText->GetText().Length()))
            {
                wxString text = plainText->GetText();
                text[idx] = ch;
                plainText->SetText(text);
                return true;
            }
        }
        node = node->GetNext();
    }
    return false;
}

#ifdef wxHAVE_RICHTEXT2

/*
    Convert to new representation, returning the number of changes made.

    A field in Jutoh is implemented by a single wxRichTextFieldTypeSpecialObject,
    where the "FieldType" property in the field object tells Jutoh which
    wxRichTextSpecialObjectTemplate to use.

    InsertImage and AppendImage, in RTC2 mode, add an actual field that uses
    the generic wxRichTextFieldTypeSpecialObject field type.

    The question is, can a single, bitmap-based wxRichTextFieldTypeSpecialObject class
    handle all future field types? Also, should they? E.g. begin/end tag fields.
    All future field implementations could be done with straightforward fields
    instead of special objects. But would this break code that tests for/uses
    special objects, such as code generation?

    Keeping special objects is good because they handle more than just field
    aesthetics and properties: it's a Jutoh-specific API for handling code
    generation and potentially other aspects, as well providing compatibility
    with RTC1 properties. In the future we may want to have other virtual functions
    for other important, generic functionality/intelligence that can't be
    implemented centrally in a collection of disparate field templates.

    The key question is how we can redirect functionality from arbitrary field
    templates, to special object handlers.

    For every special object type, we currently add a wxRichTextFieldTypeSpecialObject
    passing a name that identifies the special object template. So, we can add a completely
    custom field so long as (in special object template init) we also add
    a wxRichTextFieldTypeSpecialObject (or class derived from it, or from a different
    base class) that can map to the special object template. The field type can implement
    whatever it wants apart from that.

    In other words, no problem with the current scheme.
    
    Should probably add field conversion to the special object template, similar
    to InsertImage.

    TODO: make sure that when we import documents, we use NEW style in wxRTC2 mode.

*/
int RichTextUtilities::ConvertToRichText2(wxRichTextParagraphLayoutBox& buffer, wxRichTextSpecialObjectTemplates* templates)
{
    int changeCount = 0;
    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (obj && !obj->IsKindOf(CLASSINFO(wxRichTextField)))
        {
            if (obj->IsKindOf(CLASSINFO(wxRichTextPlainText)) && wxRichTextSpecialObject::IsSpecialObject(obj->GetAttributes().GetURL()))
            {
                // Wrong attributes in the text object; remove
                wxRichTextSpecialObject specialObj(obj->GetAttributes().GetURL());
                wxString url2 = specialObj.GetProperty(wxT("URL"));
                if (url2.IsEmpty())
                {
                    obj->GetAttributes().SetURL(wxEmptyString);
                    obj->GetAttributes().SetFlags(obj->GetAttributes().GetFlags() & ~wxTEXT_ATTR_URL);
                }
                else
                {
                    obj->GetAttributes().SetURL(url2);
                }
                changeCount ++;
            }

            if (wxRichTextSpecialObject::IsSpecialObject(obj))
            {
                wxRichTextSpecialObject specialObject(templates, obj);
                if (specialObject.GetName() == wxT("footnote"))
                {
                    // Avoid empty text fragments
                    if (obj->IsKindOf(CLASSINFO(wxRichTextImage)))
                    {
                        // Recurse into footnotes
                        wxRichTextFootnote footnote(true, specialObject);
                        int subChangeCount = ConvertToRichText2(footnote.GetParagraphs(), templates);
                        if (subChangeCount > 0)
                        {
                            changeCount ++;
                            footnote.CopyTo(specialObject);
                            specialObject.Apply(obj);
                        }
                    }
                }

                if (obj->IsKindOf(CLASSINFO(wxRichTextPlainText)) && specialObject.GetName() == wxT("image-properties"))
                {
                    // Wrong attributes in the text object; remove
                    obj->GetAttributes().SetURL(wxEmptyString);
                    obj->GetAttributes().SetFlags(obj->GetAttributes().GetFlags() & ~wxTEXT_ATTR_URL);
                    changeCount ++;
                }
                else if (obj->IsKindOf(CLASSINFO(wxRichTextImage)))
                {
                    wxRichTextImage* image = wxDynamicCast(obj, wxRichTextImage);
                    // Check if it's an actual image, or just a special object
                    if (specialObject.GetName() == wxT("image-properties"))
                    {
                        // Only convert image properties.
                        // Extract the properties and convert them to RTC2 attributes
                        wxRichTextImageInfo info;
                        wxRichTextImageInfo::PropertiesToInfo(obj->GetProperties(), info, obj);
                        wxRichTextAttr attr = obj->GetAttributes();

                        if (wxRichTextSpecialObject::IsSpecialObject(attr.GetURL()))
                        {
                            wxString actualURL = wxRichTextSpecialObject::GetActualURL(attr.GetURL());

                            wxRichTextSpecialObject specialObj(attr.GetURL());
                            info.CopyFrom(specialObj);

#if 1
                            info.InfoToProperties(image->GetProperties(), image);

                            // Size, padding and so on
                            wxRichTextImageInfo::ConvertToStandardAttributes(info, image->GetAttributes());
#else
                            // Also invokes ConvertToStandardAttributes
                            // DON'T use this because at the end it calls Apply() which will copy unnecessary
                            // values and turn the object into a special object
                            info.CopyTo(image);
#endif

                            //wxRichTextImageInfo::ConvertToStandardAttributes(info, attr);
                            // Attributes may have changed a this point
                            attr = image->GetAttributes();

                            if (!actualURL.IsEmpty())
                                attr.SetURL(actualURL);
                            else
                            {
                                attr.SetURL(wxEmptyString);
                                attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_URL);
                            }

                            obj->SetAttributes(attr);
                            RichTextUtilities::SetId(obj, info.m_id);

                            changeCount ++;
                        }
                    }
                    else
                    {
                        if (specialObject.GetTemplate())
                        {
                            wxRichTextField* field = specialObject.GetTemplate()->ConvertToField(obj);
                            if (field)
                                changeCount ++;

                            // At this point, obj is invalid since it has been replaced with a field.
                        }
                    }
                }
            }

        }
        it.NextObject();
    }
    return changeCount;
}

#endif

// Get the bullet numbering as a text string, e.g. "2."
wxString RichTextUtilities::GetListBulletText(const wxRichTextAttr& attr)
{
    wxString text;
    if (attr.HasBulletStyle() && (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_CONTINUATION) != 0)
    {
        // Do nothing for a continuation paragraph
    }
    else if (attr.HasBulletNumber() && (0 == (attr.GetBulletStyle() & (wxTEXT_ATTR_BULLET_STYLE_SYMBOL|wxTEXT_ATTR_BULLET_STYLE_STANDARD|wxTEXT_ATTR_BULLET_STYLE_BITMAP))))
    {
        if (attr.GetBulletNumber() <= 0)
        {
            // This is an unexpected value, so just use the Arabic number, or we'll
            // get an error.
            text = wxString::Format(wxT("%d"), attr.GetBulletNumber());
        }
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER)
        {
			text = DataUtilities::ConvertNumberToLetterAdvanced(attr.GetBulletNumber(), true);
            //text = DataUtilities::ConvertNumberToLetter(attr.GetBulletNumber());
            //text.MakeUpper();
        }
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER)
        {
			text = DataUtilities::ConvertNumberToLetterAdvanced(attr.GetBulletNumber(), false);
            //text = DataUtilities::ConvertNumberToLetter(attr.GetBulletNumber());
        }
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER)
        {
            text = DataUtilities::ConvertNumberToRomanNumeral(attr.GetBulletNumber());
        }
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER)
        {
            text = DataUtilities::ConvertNumberToRomanNumeral(attr.GetBulletNumber());
            text.MakeLower();
        }
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ARABIC)
        {
            text = wxString::Format(wxT("%d"), attr.GetBulletNumber());
        }
    }
    else if (attr.HasBulletStyle() && (0 != (attr.GetBulletStyle() &
        (wxTEXT_ATTR_BULLET_STYLE_SYMBOL|wxTEXT_ATTR_BULLET_STYLE_STANDARD|wxTEXT_ATTR_BULLET_STYLE_BITMAP))))
    {
        text = wxT("*");
    }

    if (attr.HasBulletStyle())
    {
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_PARENTHESES)
            text = wxString(wxT("(")) + text + wxT(")");
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_RIGHT_PARENTHESIS)
            text = text + wxT(")");

        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_PERIOD)
            text = text + wxT(".");
    }

    return text;
}

// Get the TTS-friendly bullet numbering as a text string, e.g. "Item 2."
wxString RichTextUtilities::GetTTSListBulletText(const wxRichTextAttr& attr, const wxString& orderedListPrefix, const wxString& unorderedListPrefix)
{
    wxString text;
    if (attr.HasBulletStyle() && (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_CONTINUATION) != 0)
    {
        // Do nothing for a continuation paragraph
    }
    else if (attr.HasBulletNumber() && (0 == (attr.GetBulletStyle() & (wxTEXT_ATTR_BULLET_STYLE_SYMBOL|wxTEXT_ATTR_BULLET_STYLE_STANDARD|wxTEXT_ATTR_BULLET_STYLE_BITMAP))))
    {
        if (attr.GetBulletNumber() <= 0)
        {
            // This is an unexpected value, so just use the Arabic number, or we'll
            // get an error.
            if (!orderedListPrefix.IsEmpty())
                text << orderedListPrefix << wxT(" ");
            text << wxString::Format(wxT("%d"), attr.GetBulletNumber());
        }
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER)
        {
            if (!orderedListPrefix.IsEmpty())
                text << orderedListPrefix << wxT(" ");
            wxString t = DataUtilities::ConvertNumberToLetter(attr.GetBulletNumber());
            t.MakeUpper();
            text << t;
        }
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER)
        {
            if (!orderedListPrefix.IsEmpty())
                text << orderedListPrefix << wxT(" ");
            wxString t = DataUtilities::ConvertNumberToLetter(attr.GetBulletNumber());
            t.MakeUpper();
            text << t;
        }
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER)
        {
            if (!orderedListPrefix.IsEmpty())
                text << orderedListPrefix << wxT(" ");
            //text = DataUtilities::ConvertNumberToRomanNumeral(attr.GetBulletNumber());
            text << wxString::Format(wxT("%d"), attr.GetBulletNumber());
        }
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER)
        {
            if (!orderedListPrefix.IsEmpty())
                text << orderedListPrefix << wxT(" ");
            //text = DataUtilities::ConvertNumberToRomanNumeral(attr.GetBulletNumber());
            text << wxString::Format(wxT("%d"), attr.GetBulletNumber());
        }
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ARABIC)
        {
            if (!orderedListPrefix.IsEmpty())
                text << orderedListPrefix << wxT(" ");
            text << wxString::Format(wxT("%d"), attr.GetBulletNumber());
        }
    }
    else if (attr.HasBulletStyle() && (0 != (attr.GetBulletStyle() &
        (wxTEXT_ATTR_BULLET_STYLE_SYMBOL|wxTEXT_ATTR_BULLET_STYLE_STANDARD|wxTEXT_ATTR_BULLET_STYLE_BITMAP))))
    {
        //text = wxT("*");
        if (!unorderedListPrefix.IsEmpty())
            text << unorderedListPrefix;
    }

    if (!text.IsEmpty())
        text << wxT(". ");

#if 0
    if (attr.HasBulletStyle())
    {
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_PARENTHESES)
            text = wxString(wxT("(")) + text + wxT(")");
        else if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_RIGHT_PARENTHESIS)
            text = text + wxT(")");

        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_PERIOD)
            text = text + wxT(".");
    }
#endif

    return text;
}



// Get the bullet numbering as a text string, e.g. "2."
wxString RichTextUtilities::GetListBulletText(int number, int bulletStyle)
{
    wxRichTextAttr attr;
    attr.SetBulletNumber(number);
    attr.SetBulletStyle(bulletStyle);
    return GetListBulletText(attr);
}

// Delete large bitmaps: used by preview in spellchecking, to avoid expensive streaming
// to text operations, and difficulty in viewing the text preview.
bool RichTextUtilities::DeleteLargeImages(wxRichTextBuffer& buffer, int widthLargerThan)
{
    wxImage blankImage;
    blankImage.Create(1,1);

    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextImage* image = wxDynamicCast(it.GetCurrentObject(), wxRichTextImage);
        if (image)
        {
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
            if (image->GetOriginalImageSize().x > widthLargerThan)
            {
                image->GetImageBlock().MakeImageBlock(blankImage, wxBITMAP_TYPE_PNG);
                image->SetOriginalImageSize(wxSize(1,1));
                image->SetImageCache(wxBitmap());
                //it.DeleteCurrentObject();
            }
#else
            if (image->GetImage().IsOk() && image->GetImage().GetWidth() > widthLargerThan)
            {
                image->SetImage(blankImage);
                //it.DeleteCurrentObject();
            }
#endif
        }
#ifdef wxHAVE_RICHTEXT2
        else
        {
            wxRichTextImageField* field = wxDynamicCast(it.GetCurrentObject(), wxRichTextImageField);
            if (field && (field->GetOriginalImageSize().x > widthLargerThan))
            {
                field->GetImageBlock().MakeImageBlock(blankImage, wxBITMAP_TYPE_PNG);
                field->SetOriginalImageSize(wxSize(1,1));
                field->SetImageCache(wxBitmap());
                //it.DeleteCurrentObject();
            }
        }
#endif

        it.NextObject();
    }

    return true;
}

// Properties for (automatic) styles, using the description to store them in wxRTC1
// and proper properties for wxRTC2.
bool RichTextUtilities::HasDefinitionProperty(wxRichTextStyleDefinition* def, const wxString& name)
{
#ifdef wxHAVE_RICHTEXT2
    return def->GetProperties().HasProperty(name);
#else
    if (wxRichTextSpecialObject::IsSpecialObject(def->GetDescription()))
    {
        wxRichTextSpecialObject obj(def->GetDescription());
        return (obj.GetProperties().FindProperty(name) != NULL);
    }
    return false;
#endif
}

wxString RichTextUtilities::GetDefinitionPropertyString(wxRichTextStyleDefinition* def, const wxString& name)
{
#ifdef wxHAVE_RICHTEXT2
    return def->GetProperties().GetPropertyString(name);
#else
    if (wxRichTextSpecialObject::IsSpecialObject(def->GetDescription()))
    {
        wxRichTextSpecialObject obj(def->GetDescription());
        return obj.GetProperties().FindPropertyValueString(name);
    }
    return wxEmptyString;
#endif
}

double RichTextUtilities::GetDefinitionPropertyDouble(wxRichTextStyleDefinition* def, const wxString& name)
{
#ifdef wxHAVE_RICHTEXT2
    return def->GetProperties().GetPropertyDouble(name);
#else
    if (wxRichTextSpecialObject::IsSpecialObject(def->GetDescription()))
    {
        wxRichTextSpecialObject obj(def->GetDescription());
        return obj.GetProperties().FindPropertyValueDouble(name);
    }
    return 0.0;
#endif
}

void RichTextUtilities::SetDefinitionProperty(wxRichTextStyleDefinition* def, const wxString& name, const wxString& value)
{
#ifdef wxHAVE_RICHTEXT2
    def->GetProperties().SetProperty(name, value);
#else
    wxRichTextSpecialObject obj;
    obj.SetName(wxT("definition"));
    if (wxRichTextSpecialObject::IsSpecialObject(def->GetDescription()))
        obj.Parse(def->GetDescription());
    obj.GetProperties().SetProperty(name, value);
    def->SetDescription(obj.CreateURL());
#endif
}

void RichTextUtilities::SetDefinitionProperty(wxRichTextStyleDefinition* def, const wxString& name, double value)
{
#ifdef wxHAVE_RICHTEXT2
    def->GetProperties().SetProperty(name, value);
#else
    wxRichTextSpecialObject obj;
    obj.SetName(wxT("definition"));
    if (wxRichTextSpecialObject::IsSpecialObject(def->GetDescription()))
        obj.Parse(def->GetDescription());
    obj.GetProperties().SetProperty(name, value);
    def->SetDescription(obj.CreateURL());
#endif
}

// Make sure this style can't be mistaken for an automatic style.
void RichTextUtilities::MakeStyleNonAutomatic(wxString& styleName)
{
    styleName.Replace(wxT("+"), wxT("And"));
}

// Defragment optimally. In wxRTC2, ensure virtual attributes are disabled since they can lead
// to extraneous fragmentation if we're not dealing with an editable buffer.
void RichTextUtilities::DefragmentOptimally(wxRichTextParagraphLayoutBox& buffer)
{
    if (!buffer.GetRichTextCtrl())
    {
#if defined(wxHAVE_RICHTEXT2) || wxCHECK_VERSION(2,9,0)
        wxRichTextDrawingContext context(buffer.GetBuffer());
        context.EnableVirtualAttributes(false);
        buffer.Defragment(context);
#else
        buffer.Defragment();
#endif
    }
}

// Check for empty paragraph styles
bool RichTextUtilities::CheckEmptyParagraphs(wxRichTextParagraphLayoutBox& buffer)
{
    wxRichTextIterator it(& buffer);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextObject* obj = it.GetCurrentParagraph();
        if (obj->GetAttributes().GetParagraphStyleName().IsEmpty())
        {
            wxLogDebug(wxT("Empty paragraph"));
            return false;
        }

        it.NextParagraph();
    }
    
    return true;
}

// Collect all the styles into one big list
void RichTextUtilities::GetAllStyles(wxRichTextStyleSheet* sheet, wxList& list)
{
    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
        list.Append(sheet->GetParagraphStyle(i));
    for (i = 0; i < sheet->GetListStyleCount(); i++)
        list.Append(sheet->GetListStyle(i));
    for (i = 0; i < sheet->GetCharacterStyleCount(); i++)
        list.Append(sheet->GetCharacterStyle(i));

#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
        list.Append(sheet->GetBoxStyle(i));
#endif
}

// Check whether this is an invalid XML character.
bool RichTextUtilities::IsInvalidXMLCharacter(const wxChar& ch, bool lineBreakIsValid, bool newLineIsValid)
{
    if (ch < 32)
    {
        if (ch != 9 && ((ch != 10) || !newLineIsValid) && ((ch != 13) || newLineIsValid) && ((ch != 29) || !lineBreakIsValid))
            return true;
    }

    return false;
}

// Check whether this has an invalid XML character. If it returns true,
// the character will be placed in 'ch'.
bool RichTextUtilities::ContainsInvalidXMLCharacter(const wxString& str, wxChar& ch, bool lineBreakIsValid, bool newLineIsValid)
{
    return GetInvalidXMLCharacterIndex(str, ch, lineBreakIsValid, newLineIsValid) != -1;
}

// Check whether this has an invalid XML character. If it returns true,
// the character will be placed in 'ch'.
int RichTextUtilities::GetInvalidXMLCharacterIndex(const wxString& str, wxChar& ch, bool lineBreakIsValid, bool newLineIsValid)
{
    size_t i;
    size_t len = str.Length();
    for (i = 0; i < len; i++)
    {
        const wxChar& c = str[i];
        if (IsInvalidXMLCharacter(c, lineBreakIsValid, newLineIsValid))
        {
            ch = c;
            return (int) i;
        }
    }
    return -1;
}

// Does the control have a selection, whether multiple or not?
bool RichTextUtilities::HasAnySelection(wxRichTextCtrl* ctrl)
{
    return (ctrl->HasSelection()
#ifdef wxHAVE_RICHTEXT2
        || ctrl->HasUnfocusedSelection()
#endif
        );
}

// Select this line
void RichTextUtilities::SelectLine(wxRichTextCtrl* ctrl, long lineNumber)
{
    long pos = ctrl->XYToPosition(0, lineNumber);
    if (pos != -1)
    {
        wxRichTextParagraph* para = RichTextUtilities::GetParagraphAtPositionSafe(ctrl, pos);
        if (para)
        {
            wxRichTextRange range(para->GetRange().FromInternal());
            range.SetEnd(range.GetEnd()-1);
            ctrl->SetSelectionRange(range);
        }
    }
}

#ifdef wxHAVE_RICHTEXT2
// Sorts the objects in row/column order, e.g. after inserting columns or rows.
bool RichTextUtilities::SortTableChildren(wxRichTextTable* table)
{
    int i, j;
    for (i = 0; i < table->GetRowCount(); i++)
    {
        for (j = 0; j < table->GetColumnCount(); j++)
        {
            wxRichTextCell* cell = table->GetCell(i, j);
            table->RemoveChild(cell);
        }
    }

    for (i = 0; i < table->GetRowCount(); i++)
    {
        for (j = 0; j < table->GetColumnCount(); j++)
        {
            wxRichTextCell* cell = table->GetCell(i, j);
            table->AppendChild(cell);
        }
    }

    return true;
}

// Does a simplified spanning calculation such that we know which cells
// to emit and omit when writing e.g. HTML.
bool RichTextUtilities::ComputeTableSpanning(wxRichTextTable* table)
{
    // We also have to take account of row spans which can mean cells being missed out
    // of subequent rows. So keep running totals of these spans, for each column.
    wxArrayInt rowSpans, colsSpans;
    int i;
    for (i = 0; i < table->GetColumnCount(); i++)
        rowSpans.Add(0);
    //for (i = 0; i < table->GetRowCount(); i++)
    //    colSpans.Add(0);

    int row, col;
    for (row = 0; row < table->GetRowCount(); row++)
    {
        for (col = 0; col < table->GetColumnCount(); col++)
        {
            if (rowSpans[col] > 0)
                rowSpans[col] --;
        }

        int colSpanning = 0;
        for (col = 0; col < table->GetColumnCount(); col++)
        {
            wxRichTextCell* cell = table->GetCell(row, col);

            int colSpan = cell->GetColSpan();
            int rowSpan = cell->GetRowSpan();

            bool isShown = true;
            if (rowSpans[col] > 0)
                isShown = false;
#if 0
            else if (colSpans[row] > 0)
                isShown = false;
#else
            else if (colSpanning > 0)
                isShown = false;
#endif

            cell->Show(isShown);

            if (colSpanning > 0)
                colSpanning --;

            if (colSpan > 1)
                colSpanning = colSpan - 1;

            if (rowSpan > 1)
            {
                int c;
                for (c = col; c < col + colSpan; c++)
                {
                    //rowSpans[c] = rowSpan - 1;
                    rowSpans[c] = rowSpan;
                }
            }
        }


    }

    return true;
}

// Ensures the rowspans and colspans are within the limits of the table
bool RichTextUtilities::CheckTableSpans(wxRichTextTable* table)
{
    int i, j;
    for (i = 0; i < table->GetRowCount(); i++)
    {
        for (j = 0; j < table->GetColumnCount(); j++)
        {
            wxRichTextCell* cell = table->GetCell(i, j);
            if (j + cell->GetColSpan() >= table->GetColumnCount())
                cell->SetColSpan(table->GetColumnCount() - j);
            if (i + cell->GetRowSpan() >= table->GetRowCount())
                cell->SetRowSpan(table->GetRowCount() - i);
        }
    }
    return true;
}

bool RichTextUtilities::DeleteTableRows(wxRichTextTable* table, int startRow, int rowsToDelete)
{
    if (rowsToDelete >= table->GetRowCount())
        rowsToDelete = table->GetRowCount()-1;

    int initialRowCount = table->GetRowCount();

    int i, j;
    for (i = startRow; i < (startRow+rowsToDelete); i++)
    {
        wxRichTextObjectPtrArray& colArray = table->GetCells()[startRow];
        for (j = 0; j < (int) colArray.GetCount(); j++)
        {
            wxRichTextObject* cell = colArray[j];
            table->RemoveChild(cell, true);
        }

        // Keep deleting at the same position, since we move all
        // the others up
        table->GetCells().RemoveAt(startRow);
    }

    table->SetRowCount(initialRowCount - rowsToDelete);

    SortTableChildren(table);

    // Ensure spans are OK now
    CheckTableSpans(table);

    return true;
}

bool RichTextUtilities::DeleteTableColumns(wxRichTextTable* table, int startCol, int colsToDelete)
{
    if (colsToDelete >= table->GetColumnCount())
        colsToDelete = table->GetColumnCount()-1;

    int originalColCount = table->GetColumnCount();

    int i, j;
    for (i = 0; i < table->GetRowCount(); i++)
    {
        wxRichTextObjectPtrArray& colArray = table->GetCells()[i];
        for (j = 0; j < colsToDelete; j++) 
        {
            wxRichTextObject* cell = colArray[startCol];
            table->RemoveChild(cell, true);
            colArray.RemoveAt(startCol);
        }
    }

    table->SetColumnCount(originalColCount - colsToDelete);

    SortTableChildren(table);

    // Ensure spans are OK now
    CheckTableSpans(table);

    return true;
}

// Clears the contents of the specified cells.
bool RichTextUtilities::DeleteTableCellContent(wxRichTextTable* table, const wxRichTextTableBlock& block)
{
    int r, c;
    for (r = block.RowStart(); r <= block.RowEnd(); r++)
    {
        for (c = block.ColStart(); c <= block.ColEnd(); c++)
        {
            wxRichTextCell* cell = table->GetCell(r, c);

            wxRichTextAttr attr;
            if (cell->GetChildCount() > 0)
                attr = cell->GetChild(0)->GetAttributes();
            if (attr.GetParagraphStyleName().IsEmpty())
                attr.SetParagraphStyleName(wxT("Normal"));

            cell->Clear();
            cell->AddParagraph(wxEmptyString);
            
            cell->GetChild(0)->SetAttributes(attr);
        }
    }

    return true;
}

// Inserts rows. If startRow is the last row + 1, appends rows.
bool RichTextUtilities::InsertTableRows(wxRichTextTable* table, wxRichTextStyleSheet* sheet, int startRow, int noRows)
{
    int initialRowCount = table->GetRowCount();

    if (startRow > initialRowCount)
        return false;

    wxRichTextAttr attr;
    if (sheet)
    {
        wxRichTextParagraphStyleDefinition* normalDef = sheet->FindParagraphStyle(wxT("Normal"));
        if (normalDef)
            attr = normalDef->GetStyleMergedWithBase(sheet);
    }
    attr.SetParagraphStyleName(wxT("Normal"));

    int i, j;

    // Take a note of cells of a nearby row to copy attributes from
    wxRichTextObjectPtrArray rowToCopy;
    int rowSource = startRow;
    if (startRow == initialRowCount)
        rowSource --;

    for (i = 0; i < table->GetColumnCount(); i++)
        rowToCopy.Add(table->GetCell(rowSource, i));

    for (i = 0; i < noRows; i++)
    {
        int idx;
        if (startRow == initialRowCount)
        {
            table->GetCells().Add(wxRichTextObjectPtrArray());
            idx = table->GetCells().GetCount() - 1;
        }
        else
        {
            table->GetCells().Insert(wxRichTextObjectPtrArray(), startRow+i);
            idx = startRow+i;
        }

        wxRichTextObjectPtrArray& colArray = table->GetCells()[idx];
        for (j = 0; j < table->GetColumnCount(); j++)
        {
            wxRichTextCell* cell = new wxRichTextCell;
            cell->GetAttributes() = rowToCopy[j]->GetAttributes();
            cell->GetProperties() = rowToCopy[j]->GetProperties();

            table->AppendChild(cell);
            cell->AddParagraph(wxEmptyString);
            if (cell->GetChildCount() > 0)
            {
                wxRichTextParagraph* para = wxDynamicCast(cell->GetChild(0), wxRichTextParagraph);
                if (para)
                    para->GetAttributes() = attr;
            }
            colArray.Add(cell);
        }
    }

    table->SetRowCount(initialRowCount + noRows);

    SortTableChildren(table);

    return true;
}

/// Inserts columns. If startCol is the last col + 1, appends columns.
bool RichTextUtilities::InsertTableColumns(wxRichTextTable* table, wxRichTextStyleSheet* sheet, int startCol, int noCols)
{
    int initialColCount = table->GetColumnCount();

    if (startCol > initialColCount)
        return false;

    wxRichTextAttr attr;
    if (sheet)
    {
        wxRichTextParagraphStyleDefinition* normalDef = sheet->FindParagraphStyle(wxT("Normal"));
        if (normalDef)
            attr = normalDef->GetStyleMergedWithBase(sheet);
    }
    attr.SetParagraphStyleName(wxT("Normal"));

    int i, j;

    // Take a note of cells of a nearby column to copy attributes from
    wxRichTextObjectPtrArray colToCopy;
    int colSource = startCol;
    if (startCol == initialColCount)
        colSource --;
    for (i = 0; i < table->GetRowCount(); i++)
        colToCopy.Add(table->GetCell(i, colSource));

    for (i = 0; i < table->GetRowCount(); i++)
    {
        wxRichTextObjectPtrArray& colArray = table->GetCells()[i];
        for (j = 0; j < noCols; j++)
        {
            wxRichTextCell* cell = new wxRichTextCell;
            cell->GetAttributes() = colToCopy[i]->GetAttributes();
            cell->GetProperties() = colToCopy[i]->GetProperties();

            table->AppendChild(cell);
            cell->AddParagraph(wxEmptyString);

            if (cell->GetChildCount() > 0)
            {
                wxRichTextParagraph* para = wxDynamicCast(cell->GetChild(0), wxRichTextParagraph);
                if (para)
                {
                    para->GetAttributes() = attr;
                }
            }

            if (startCol == initialColCount)
                colArray.Add(cell);
            else
                colArray.Insert(cell, startCol+j);
        }
    }

    table->SetColumnCount(initialColCount + noCols);

    SortTableChildren(table);

    return true;
}

/// Inserts a table with undo, and also tries to change the borders to suit the current position.
wxRichTextTable* RichTextUtilities::InsertTableRowsWithUndo(wxRichTextCtrl* ctrl, wxRichTextTable* table, int row, int noRows, bool insertBefore)
{
    wxRichTextCell* cell = table->GetCell(row, 0);
    wxRichTextParagraph* firstPara = RichTextUtilities::GetFirstParagraph(* cell);

    int startRow;
    if (insertBefore)
        startRow = row;
    else
        startRow = row+1;

    if (startRow > table->GetRowCount())
        return NULL;

    int takeAttributesFrom = row;

    int removeTopBorderStart = -1;
    int removeTopBorderEnd = -1;

    int removeBottomBorderStart = -1;
    int removeBottomBorderEnd = -1;

    // We assume that we use right and bottom borders for constructing a table,
    // usually. Therefore extra left and top borders from the edge of the table are not wanted
    // in internal cells.
    if (row == 0)
    {
        removeTopBorderStart = 1;
        removeTopBorderEnd = noRows;
    }

    wxRichTextTable* newTable = wxDynamicCast(table->Clone(), wxRichTextTable);

    int i, j;
    for (i = 0; i < noRows; i++)
    {
        int idx;
        if (startRow == newTable->GetRowCount())
        {
            newTable->GetCells().Add(wxRichTextObjectPtrArray());
            idx = newTable->GetCells().GetCount() - 1;
        }
        else
        {
            newTable->GetCells().Insert(wxRichTextObjectPtrArray(), startRow+i);
            idx = startRow+i;
        }

        wxRichTextObjectPtrArray& colArray = newTable->GetCells()[idx];
        for (j = 0; j < newTable->GetColumnCount(); j++)
        {
            wxRichTextCell* newCell = new wxRichTextCell;
            wxRichTextCell* originalCell = table->GetCell(takeAttributesFrom, j);

            newCell->GetAttributes() = originalCell->GetAttributes();

            newTable->AppendChild(newCell);
            newCell->AddParagraph(wxEmptyString);
            wxRichTextParagraph* firstPara2 = RichTextUtilities::GetFirstParagraph(* newCell);
            if (firstPara2)
                firstPara2->GetAttributes() = firstPara->GetAttributes();

            colArray.Add(newCell);
        }
    }

    newTable->SetRowCount(newTable->GetRowCount() + noRows);
    RichTextUtilities::SortTableChildren(newTable);

    // Now we need to set the top and bottom borders sensibly, if necessary.
    if (removeTopBorderStart != -1)
    {
        for (i = removeTopBorderStart; i <= removeTopBorderEnd; i++)
        {
            // Reset the top borders since we duplicated the first row borders
            for (j = 0; j < newTable->GetColumnCount(); j++)
            {
                wxRichTextCell* c = newTable->GetCell(i, j);
                c->GetAttributes().GetTextBoxAttr().GetBorder().GetTop() = wxTextAttrBorder();
            }
        }
    }

    if (removeBottomBorderStart != -1)
    {
        for (i = removeBottomBorderStart; i <= removeBottomBorderEnd; i++)
        {
            // Reset the top borders since we duplicated the first row borders
            for (j = 0; j < newTable->GetColumnCount(); j++)
            {
                wxRichTextCell* c = newTable->GetCell(i, j);
                c->GetAttributes().GetTextBoxAttr().GetBorder().GetBottom() = wxTextAttrBorder();
            }
        }
    }

    wxRichTextAction* action = new wxRichTextAction(NULL, _("Add Rows"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), table->GetParentContainer(), ctrl);
    action->SetOldAndNewObjects(table, newTable);
    action->SetPosition(table->GetRange().GetStart());
    action->SetRange(table->GetRange());
    ctrl->GetBuffer().SubmitAction(action);

    return newTable;
}

// Create a subtable out of the table, using the given block.
wxRichTextTable* RichTextUtilities::ExtractSubTable(wxRichTextTable* table, const wxRichTextTableBlock& block)
{
    wxRichTextTable* newTable = wxDynamicCast(table->Clone(), wxRichTextTable);
    if (newTable)
    {
        // Delete the rows up until the end of the table
        if (block.RowEnd() < (table->GetRowCount()-1))
        {
            DeleteTableRows(newTable, block.RowEnd()+1, (table->GetRowCount() - block.RowEnd() - 1));
        }

        // Delete the rows up until the start of the block
        if (block.RowStart() > 0)
        {
            DeleteTableRows(newTable, 0, block.RowStart());
        }

        // Delete the columns up until the end of the table
        if (block.ColEnd() < (table->GetColumnCount()-1))
        {
            DeleteTableColumns(newTable, block.ColEnd()+1, (table->GetColumnCount() - block.ColEnd() - 1));
        }

        // Delete the columns up until the start of the block
        if (block.ColStart() > 0)
        {
            DeleteTableColumns(newTable, 0, block.ColStart());
        }

        return newTable;
    }
    else
        return NULL;
}

// Insert a subtable into the given table, returning a new table.
// This overwrites existing cells, and creates any rows and columns necessary for the overflow.
wxRichTextTable* RichTextUtilities::InsertSubTableMergingCells(wxRichTextTable* table, wxRichTextTable* subTable, wxRichTextStyleSheet* sheet, int row, int col)
{
    wxRichTextTable* newTable = wxDynamicCast(table->Clone(), wxRichTextTable);

    int extraRowsNeeded = (subTable->GetRowCount() + row) - table->GetRowCount();
    if (extraRowsNeeded > 0)
        InsertTableRows(newTable, sheet, newTable->GetRowCount(), extraRowsNeeded);

    int extraColsNeeded = (subTable->GetColumnCount() + col) - table->GetColumnCount();
    if (extraColsNeeded > 0)
        InsertTableColumns(newTable, sheet, newTable->GetColumnCount(), extraColsNeeded);

    int r, c;
    for (r = 0; r < subTable->GetRowCount(); r++)
    {
        for (c = 0; c < subTable->GetColumnCount(); c++)
        {
            wxRichTextCell* subTableCell = subTable->GetCell(r, c);
            wxRichTextCell* newTableCell = newTable->GetCell(r + row, c + col);

            newTableCell->Clear();
            AppendBuffer(* subTableCell, * newTableCell);
            newTableCell->GetAttributes() = subTableCell->GetAttributes();
            newTableCell->GetProperties() = subTableCell->GetProperties();
        }
    }

    // Ensure spans are OK now
    CheckTableSpans(newTable);

    return newTable;
}

// Insert a subtable as rows.
wxRichTextTable* RichTextUtilities::InsertSubTableAsRows(wxRichTextTable* table, wxRichTextTable* subTable, wxRichTextStyleSheet* sheet, int row)
{
    wxASSERT(table->GetColumnCount() == subTable->GetColumnCount());
    if (table->GetColumnCount() != subTable->GetColumnCount())
        return NULL;

    wxRichTextTable* newTable = wxDynamicCast(table->Clone(), wxRichTextTable);

    InsertTableRows(newTable, sheet, row, subTable->GetRowCount());

    int r, c;
    for (r = row; r < (row + subTable->GetRowCount()); r++)
    {
        for (c = 0; c < newTable->GetColumnCount(); c++)
        {
            wxRichTextCell* subTableCell = subTable->GetCell(r - row, c);
            wxRichTextCell* newTableCell = newTable->GetCell(r, c);
            newTableCell->Clear();
            AppendBuffer(* subTableCell, * newTableCell);
            newTableCell->GetAttributes() = subTableCell->GetAttributes();
            newTableCell->GetProperties() = subTableCell->GetProperties();
        }
    }

    // Ensure spans are OK now
    CheckTableSpans(newTable);

    return newTable;
}

// Insert a subtable as columns.
wxRichTextTable* RichTextUtilities::InsertSubTableAsColumns(wxRichTextTable* table, wxRichTextTable* subTable, wxRichTextStyleSheet* sheet, int col)
{
    wxASSERT(table->GetRowCount() == subTable->GetRowCount());
    if (table->GetRowCount() != subTable->GetRowCount())
        return NULL;

    wxRichTextTable* newTable = wxDynamicCast(table->Clone(), wxRichTextTable);

    InsertTableColumns(newTable, sheet, col, subTable->GetColumnCount());

    int r, c;
    for (c = col; c < (col + subTable->GetColumnCount()); c++)
    {
        for (r = 0; r < newTable->GetRowCount(); r++)
        {
            wxRichTextCell* subTableCell = subTable->GetCell(r, c - col);
            wxRichTextCell* newTableCell = newTable->GetCell(r, c);
            newTableCell->Clear();
            AppendBuffer(* subTableCell, * newTableCell);
            newTableCell->GetAttributes() = subTableCell->GetAttributes();
            newTableCell->GetProperties() = subTableCell->GetProperties();
        }
    }

    // Ensure spans are OK now
    CheckTableSpans(newTable);

    return newTable;
}

/// Similar to wxRichTextTableBlock::ComputeBlockForSelection but fails if only part of a block was selected.
bool RichTextUtilities::ComputeBlockForSelectionUnlessPartialSelection(wxRichTextTableBlock& block, wxRichTextTable* table, wxRichTextCtrl* ctrl)
{
    if (!ctrl)
        return false;

    block.ColStart() = 0;
    block.ColEnd() = table->GetColumnCount()-1;
    block.RowStart() = 0;
    block.RowEnd() = table->GetRowCount()-1;

    wxRichTextSelection selection = ctrl->GetSelection();
    if (selection.IsValid() && selection.GetContainer() == table)
    {
        // Start with an invalid block and increase.
        wxRichTextTableBlock selBlock(-1, -1, -1, -1);
        wxRichTextRangeArray ranges = selection.GetRanges();
        int row, col;
        for (row = 0; row < table->GetRowCount(); row++)
        {
            for (col = 0; col < table->GetColumnCount(); col++)
            {
                if (selection.WithinSelection(table->GetCell(row, col)->GetRange().GetStart()))
                {
                    if (selBlock.ColStart() == -1)
                        selBlock.ColStart() = col;
                    if (selBlock.ColEnd() == -1)
                        selBlock.ColEnd() = col;
                    if (col < selBlock.ColStart())
                        selBlock.ColStart() = col;
                    if (col > selBlock.ColEnd())
                        selBlock.ColEnd() = col;

                    if (selBlock.RowStart() == -1)
                        selBlock.RowStart() = row;
                    if (selBlock.RowEnd() == -1)
                        selBlock.RowEnd() = row;
                    if (row < selBlock.RowStart())
                        selBlock.RowStart() = row;
                    if (row > selBlock.RowEnd())
                        selBlock.RowEnd() = row;
                }
            }
        }

        if (selBlock.RowStart() != -1 && selBlock.RowEnd() != -1 && selBlock.ColStart() != -1 && selBlock.ColEnd() != -1)
            block = selBlock;
    }
    else
    {
#if 0
        // See if a whole cell's contents is selected, in which case we can treat the cell as selected.
        // wxRTC lacks the ability to select a single cell.
        wxRichTextCell* cell = wxDynamicCast(ctrl->GetFocusObject(), wxRichTextCell);
        if (cell && ctrl->HasSelection() && ctrl->GetSelectionRange() == cell->GetOwnRange())
        {
            int row, col;
            if (table->GetCellRowColumnPosition(cell->GetRange().GetStart(), row, col))
            {
                block.RowStart() = row;
                block.RowEnd() = row;
                block.ColStart() = col;
                block.ColEnd() = col;
            }
        }
        else
#endif
            return false;
    }

    return true;
}

// Sets the attributes for the cells specified by the selection, but
// take into account attributes collected before and after editing, so we
// reset attributes that we explicitly reset.
bool RichTextUtilities::SetCellStyleAfterEditing(wxRichTextTable& table, const wxRichTextSelection& selection,
    const wxRichTextAttr& collectedStyleBeforeEditing, const wxRichTextAttr& collectedStyleAfterEditing, int flags)
{
    if (selection.GetContainer() != & table)
        return false;

    wxRichTextAttr attr1, attr2, toRemove;
    wxRichTextAttr clashingAttr, originalClashingAttr, absentAttr, originalAbsentAttr;

    // Find the absent attributes before we edited
    attr1.CollectCommonAttributes(collectedStyleBeforeEditing, originalClashingAttr, originalAbsentAttr);

    // Find the absent attributes after we edited
    attr2.CollectCommonAttributes(collectedStyleAfterEditing, clashingAttr, absentAttr);

    // Eliminate the original absent attributes. We will then have the attributes
    // we wish to reset in each cell.
    toRemove.Apply(absentAttr, & originalAbsentAttr);

    // 2016-06-07: border, outline and corner work differently; unchecked means valid border, but wxTEXT_BOX_ATTR_BORDER_NONE
    // style. Intermediate means 'not valid' border. I.e. remove any border info OR we have conflicting border values.
    // So we are saying here that if we *change* the values (from original values) we mean to remove that attribute.
    // Is that fair? Probably best to keep this meaning.

    wxRichTextBuffer* buffer = table.GetBuffer();
    bool haveControl = (buffer && buffer->GetRichTextCtrl() != NULL);
    bool withUndo = haveControl && ((flags & wxRICHTEXT_SETSTYLE_WITH_UNDO) != 0);

    if (withUndo)
        buffer->BeginBatchUndo(_("Set Cell Style"));

    // Make a list of cells first because submitting a command could change the selection.
    wxRichTextObjectList cells;
    wxRichTextObjectList::compatibility_iterator node = table.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextCell* cell = wxDynamicCast(node->GetData(), wxRichTextCell);
        if (cell && selection.WithinSelection(cell->GetRange().GetStart()))
        {
            cells.Append(cell);
        }
        node = node->GetNext();
    }

    node = cells.GetFirst();
    while (node)
    {
        wxRichTextCell* cell = wxDynamicCast(node->GetData(), wxRichTextCell);
        if (cell)
        {
            bool withUndo = flags & wxRICHTEXT_SETSTYLE_WITH_UNDO;
            bool haveControl = (buffer->GetRichTextCtrl() != NULL);

            wxRichTextAction *action = NULL;
            wxRichTextAttr newAttr = cell->GetAttributes();
            newAttr.Apply(collectedStyleAfterEditing);
            
            // Remove only attributes that we explicitly removed in the editor and
            // weren't already reset in the editor (perhaps due to clashing attributes)
            newAttr.RemoveStyle(toRemove); 

            if (haveControl && withUndo)
            {
                action = new wxRichTextAction(NULL, _("Change Object Style"), wxRICHTEXT_CHANGE_ATTRIBUTES, buffer, cell->GetContainer(), buffer->GetRichTextCtrl());
                action->SetRange(cell->GetRange().FromInternal());
                action->SetPosition(buffer->GetRichTextCtrl()->GetCaretPosition());
                action->MakeObject(cell);

                action->GetAttributes() = newAttr;
            }
            else
                cell->GetAttributes() = newAttr;

            if (haveControl && withUndo)
                buffer->SubmitAction(action);
        }
        node = node->GetNext();
    }

    // Do action, or delay it until end of batch.
    if (withUndo)
        buffer->EndBatchUndo();

    return true;
}

// Returns true if borders are set for all cells.
bool RichTextUtilities::GetBordersAllSet(wxRichTextTable& table)
{
    int row, col;

    // Top
    if (table.GetAttributes().GetTextBoxAttr().GetBorder().GetTop().IsValid() &&
        table.GetAttributes().GetTextBoxAttr().GetBorder().GetTop().GetWidth().GetValue() > 0)
    {
        // OK
    }
    else
    {
        for (col = 0; col < table.GetColumnCount(); col ++)
        {
            if (table.GetCell(0, col) &&
                table.GetCell(0, col)->GetAttributes().GetTextBoxAttr().GetBorder().GetTop().IsValid() &&
                table.GetCell(0, col)->GetAttributes().GetTextBoxAttr().GetBorder().GetTop().GetWidth().GetValue() > 0)
            {
                // OK
            }
            else
                return false;
        }
    }

    // Bottom
    if (table.GetAttributes().GetTextBoxAttr().GetBorder().GetBottom().IsValid() &&
        table.GetAttributes().GetTextBoxAttr().GetBorder().GetBottom().GetWidth().GetValue() > 0)
    {
        // OK
    }
    else
    {
        for (col = 0; col < table.GetColumnCount(); col ++)
        {
            if (table.GetCell(table.GetRowCount()-1, col) &&
                table.GetCell(table.GetRowCount()-1, col)->GetAttributes().GetTextBoxAttr().GetBorder().GetBottom().IsValid() &&
                (table.GetCell(table.GetRowCount()-1, col)->GetAttributes().GetTextBoxAttr().GetBorder().GetBottom().GetWidth().GetValue() > 0)
                )
            {
                // OK
            }
            else
                return false;
        }
    }

    // Left
    if (table.GetAttributes().GetTextBoxAttr().GetBorder().GetLeft().IsValid() &&
        table.GetAttributes().GetTextBoxAttr().GetBorder().GetLeft().GetWidth().GetValue() > 0)
    {
        // OK
    }
    else
    {
        for (row = 0; row < table.GetRowCount(); row ++)
        {
            if (table.GetCell(row, 0) &&
                table.GetCell(row, 0)->GetAttributes().GetTextBoxAttr().GetBorder().GetLeft().IsValid() &&
                table.GetCell(row, 0)->GetAttributes().GetTextBoxAttr().GetBorder().GetLeft().GetWidth().GetValue() > 0)
            {
                // OK
            }
            else
                return false;
        }
    }

    // Right
    if (table.GetAttributes().GetTextBoxAttr().GetBorder().GetRight().IsValid() &&
        table.GetAttributes().GetTextBoxAttr().GetBorder().GetRight().GetWidth().GetValue() > 0)
    {
        // OK
    }
    else
    {
        for (row = 0; row < table.GetRowCount(); row ++)
        {
            if (table.GetCell(row, table.GetColumnCount()-1) &&
                table.GetCell(row, table.GetColumnCount()-1)->GetAttributes().GetTextBoxAttr().GetBorder().GetRight().IsValid() &&
                table.GetCell(row, table.GetColumnCount()-1)->GetAttributes().GetTextBoxAttr().GetBorder().GetRight().GetWidth().GetValue() > 0)
            {
                // OK
            }
            else
                return false;
        }
    }

    // Inner cells. In Jutoh, right and bottom edges are used to give the border.
    for (row = 0; row < (table.GetRowCount()-1); row ++)
    {
        for (col = 0; col < (table.GetColumnCount()-1); col ++)
        {
            wxRichTextCell* cell = table.GetCell(row, col);
            if (cell && cell->IsShown())
            {
                if (cell->GetAttributes().GetTextBoxAttr().GetBorder().GetRight().IsValid() && 
                    cell->GetAttributes().GetTextBoxAttr().GetBorder().GetRight().GetWidth().GetValue() > 0 &&
                    cell->GetAttributes().GetTextBoxAttr().GetBorder().GetBottom().IsValid() &&
                    cell->GetAttributes().GetTextBoxAttr().GetBorder().GetBottom().GetWidth().GetValue() > 0)
                {
                    // OK
                }
                else
                    return false;
            }
        }
    }

    return true;
}

// Returns true only if a new auto style was created
bool RichTextUtilities::ProcessBoxStyleNameandAttributeChanges(const wxRichTextAttr& oldAttr, wxRichTextAttr& attr, wxRichTextStyleSheet* sheet)
{
    if (oldAttr.GetTextBoxAttr() == attr.GetTextBoxAttr() &&
        oldAttr.HasBackgroundColour() == attr.HasBackgroundColour() &&
        oldAttr.GetBackgroundColour() == attr.GetBackgroundColour())
        return false;

    // Going from a box style to no box style
    if (!attr.GetTextBoxAttr().HasBoxStyleName())
    {
        // Assume we want all text box attributes to be reset
        if (oldAttr.GetTextBoxAttr().HasBoxStyleName())
        {
            wxRichTextBoxStyleDefinition* boxDef = sheet->FindBoxStyle(oldAttr.GetTextBoxAttr().GetBoxStyleName());
            if (boxDef)
            {
                // Remove these attributes
                wxRichTextAttr boxDefAttr;

                // If we're removing an automatic style, try to preserve the original attributes such as size.
                // So only remove the base style's attributes.
                if (wxAutomaticStylesHelper::IsAutomaticStyle(oldAttr.GetTextBoxAttr().GetBoxStyleName()) && !boxDef->GetBaseStyle().IsEmpty())
                {
                    wxRichTextBoxStyleDefinition* baseBoxDef = sheet->FindBoxStyle(boxDef->GetBaseStyle());
                    if (baseBoxDef)
                        boxDefAttr = baseBoxDef->GetStyle();
                    else
                        boxDefAttr = boxDef->GetStyleMergedWithBase(sheet);
                }
                else
                    boxDefAttr = boxDef->GetStyleMergedWithBase(sheet);
                wxRichTextAttr attr2(attr);
                attr2.GetTextBoxAttr().Reset();
                // This applies the original attributes, except those that were defined in
                // the box style we're removing. So, if we defined (say a size) the attributes,
                // but to wasn't in the old to-be-removed, we keep it.
                attr2.GetTextBoxAttr().Apply(attr.GetTextBoxAttr(), & boxDefAttr.GetTextBoxAttr());

                // If we are removing the named box style and it has a background colour, we need to remove it
                // from the new attributes.
                // But if it was in the auto style, but not in the base style, preserve the colour.
                if (boxDefAttr.HasBackgroundColour())
                    attr2.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);
                else if (attr.HasBackgroundColour())
                    attr2.SetBackgroundColour(attr.GetBackgroundColour());

                attr = attr2;
            }
            else
            {
                attr.GetTextBoxAttr().Reset();
                attr.SetBackgroundColour(wxColour());
                attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);
            }
        }
        return false;
    }

    wxRichTextAttr oldAttrMinusName = oldAttr;
    wxRichTextAttr attrMinusName = attr;

    oldAttrMinusName.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
    oldAttrMinusName.GetTextBoxAttr().SetFlags(oldAttrMinusName.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
    //oldAttrMinusName.SetFlags(oldAttrMinusName.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);

    attrMinusName.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
    attrMinusName.GetTextBoxAttr().SetFlags(attrMinusName.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
    //attrMinusName.SetFlags(attrMinusName.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);

    wxRichTextBoxStyleDefinition* boxDef = sheet->FindBoxStyle(attr.GetTextBoxAttr().GetBoxStyleName());
    if (boxDef)
    {
        wxRichTextAttr boxDefAttr = boxDef->GetStyleMergedWithBase(sheet);
        boxDefAttr.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
        boxDefAttr.GetTextBoxAttr().SetFlags(boxDefAttr.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
        // Don't know why we would eliminate background colour
        //boxDefAttr.SetFlags(boxDefAttr.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);

        // Attributes match the style
        if (boxDefAttr.GetTextBoxAttr() == attrMinusName.GetTextBoxAttr() &&
            boxDefAttr.HasBackgroundColour() == attrMinusName.HasBackgroundColour() &&
            boxDefAttr.GetBackgroundColour() == attrMinusName.GetBackgroundColour())
            return false;

        // Make a new box style derived from a base style
        wxRichTextAttr basicAttributes;
        wxString baseStyleName;

        if (wxAutomaticStylesHelper::IsAutomaticStyle(attr.GetTextBoxAttr().GetBoxStyleName()))
        {
            baseStyleName = boxDef->GetBaseStyle();
            if (!baseStyleName.IsEmpty())
            {
                wxRichTextBoxStyleDefinition* baseBoxDef = sheet->FindBoxStyle(baseStyleName);
                if (baseBoxDef)
                {
                    basicAttributes = baseBoxDef->GetStyleMergedWithBase(sheet);
                    basicAttributes.GetTextBoxAttr().SetBoxStyleName(wxEmptyString);
                    basicAttributes.GetTextBoxAttr().SetFlags(basicAttributes.GetTextBoxAttr().GetFlags() & ~wxTEXT_BOX_ATTR_BOX_STYLE_NAME);
                    // Removing
                    //basicAttributes.SetFlags(basicAttributes.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);
                }
                else
                    baseStyleName = wxEmptyString;
            }
        }
        else
        {
            baseStyleName = attr.GetTextBoxAttr().GetBoxStyleName();
            basicAttributes = boxDefAttr;
        }

        wxRichTextAttr attributesLeft;
        // Use fixed version of Apply that leaves borders in a correct state and not half-filled out
        RichTextUtilities::Apply(attributesLeft, attrMinusName, & basicAttributes);

        // To override attributes in the named style, the user will have to explicitly set borders etc.
        // to zero.
        if (attributesLeft.IsDefault())
        {
            // We may have removed attributes, so that we can use just the base style again.
            if (wxAutomaticStylesHelper::IsAutomaticStyle(attr.GetTextBoxAttr().GetBoxStyleName()) &&
                !baseStyleName.IsEmpty())
            {
                attr = basicAttributes;
                attr.GetTextBoxAttr().SetBoxStyleName(baseStyleName);
            }
            return false;
        }

        bool createdNewStyle = false;
        wxAutomaticStylesHelper helper;

        wxRichTextBoxStyleDefinition* autoDef = helper.FindOrCreateAutoBoxStyle(sheet, attributesLeft, baseStyleName, createdNewStyle);
        if (autoDef)
        {
            // Make sure the final box attributes are the same as when we apply the
            // style later.
            attr = basicAttributes;
            attr.Apply(attributesLeft);
            attr.GetTextBoxAttr().SetBoxStyleName(autoDef->GetName());

            return true;
        }
    }
    
    return false;
}

// Is this object allowed to have a named box style?
bool RichTextUtilities::CanHaveBoxStyle(wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
#endif
    wxRichTextImage* image = wxDynamicCast(obj, wxRichTextImage);
    wxRichTextParagraphLayoutBox* box = wxDynamicCast(obj, wxRichTextParagraphLayoutBox);
    wxRichTextCell* cell = wxDynamicCast(obj, wxRichTextCell);
    wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);
    return (obj->GetParent() &&
                ((image != NULL) ||
#ifdef wxHAVE_RICHTEXT2
                  (imageField != NULL) ||
#endif
                 (box != NULL && cell == NULL && table == NULL)));
}

// Set box attributes, including background colour
bool RichTextUtilities::SetBoxAttributes(wxRichTextObject* obj, const wxRichTextAttr& attr)
{
    wxRichTextAttr attr2(GetBoxAttributes(obj));
    attr2.GetTextBoxAttr() = attr.GetTextBoxAttr();
    if (attr.HasBackgroundColour())
        attr2.SetBackgroundColour(attr.GetBackgroundColour());
    else
        attr2.SetFlags(attr2.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);

#ifdef wxHAVE_RICHTEXT2
    wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
    if (imageField)
        SetImageAttributes(obj, attr2);
    else
#endif
    {
        if (wxRichTextSpecialObject::IsSpecialObject(obj))
        {
            wxRichTextSpecialObject object(obj);
            if (object.GetName() == wxT("media-object"))
            {
                wxRichTextMediaInfo mediaInfo(object);
                mediaInfo.SetAttributes(attr2);
                mediaInfo.CopyTo(object);
                object.Apply(obj);
                return true;
            }
        }

        obj->GetAttributes() = attr2;
    }

    return true;
}

// Get box attributes, even if the attributes are taken from a special property
wxRichTextAttr RichTextUtilities::GetBoxAttributes(wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
    if (imageField)
        return imageField->GetAttributesFromProperties();
    else
#endif
    {
        if (wxRichTextSpecialObject::IsSpecialObject(obj))
        {
            wxRichTextSpecialObject object(obj);
            if (object.GetName() == wxT("media-object"))
            {
                wxRichTextMediaInfo mediaInfo(object);
                return mediaInfo.GetAttributes();
            }
        }

        return obj->GetAttributes();
    }
}

// Are the box attributes equal? Includes background colour.
bool RichTextUtilities::BoxAttributesEq(const wxRichTextAttr& attr1, const wxRichTextAttr& attr2)
{
    return (attr1.GetTextBoxAttr() == attr2.GetTextBoxAttr() &&
            attr1.HasBackgroundColour() == attr2.HasBackgroundColour() &&
            attr1.GetBackgroundColour() == attr2.GetBackgroundColour()
            );
}

#if 0
// Are all attributes unset? Different from IsDefault() because that doesn't
// take into account different border constituents such as colour - only whether the
// the width is valid.
bool RichTextUtilities::AttrIsDefaultDeep(const wxRichTextAttr& attr)
{
    if ((attr.GetFlags() != 0) || (attr.GetTextBoxAttr().GetFlags() != 0))
        return false;

    if (attr.GetTextBoxAttr().GetSize().IsValid() ||
        attr.GetTextBoxAttr().GetMinSize().IsValid() ||
        attr.GetTextBoxAttr().GetMaxSize().IsValid() ||
        attr.GetTextBoxAttr().GetPosition().IsValid() ||
        attr.GetTextBoxAttr().GetPadding().IsValid() ||
        attr.GetMargins().IsValid())
        return false;

    // TODO


    return true;

}
#endif

// Insert a text box, optionally applying a named box style. If there is selected text,
// it will be inserted into the box. If not, dummy text will be inserted and selected.
bool RichTextUtilities::InsertTextBox(wxRichTextCtrl* ctrl, const wxString& boxStyleName, wxRichTextBox* box, bool useSpecifiedAttributes)
{
    wxString paragraphStyleName = wxT("Normal");
    wxRichTextParagraph* para = ctrl->GetFocusObject()->GetParagraphAtPosition(ctrl->GetInsertionPoint(), true);
    if (para)
        paragraphStyleName = para->GetAttributes().GetParagraphStyleName();

    wxRichTextAttr boxAttr = ctrl->GetFocusObject()->GetBasicStyle();
    wxRichTextBox* textBox = box;
    if (!textBox)
        textBox = new wxRichTextBox;
    textBox->Clear();

    ctrl->BeginBatchUndo(_("Insert Text Box"));

    bool hadSelection = ctrl->HasSelection();
    if (ctrl->HasSelection())
    {
        // Copy to the text box
        wxRichTextRange range = ctrl->GetInternalSelectionRange();
        ctrl->GetFocusObject()->CopyFragment(range, * textBox);
        ctrl->DeleteSelection();
    }
    else
    {
        wxRichTextAttr paraAttr;
        wxRichTextParagraphStyleDefinition* def = ctrl->GetStyleSheet()->FindParagraphStyle(paragraphStyleName);
        if (def)
            paraAttr = def->GetStyleMergedWithBase(ctrl->GetStyleSheet());
        paraAttr.SetParagraphStyleName(paragraphStyleName);
        textBox->AddParagraph(_("Text box"));
        RichTextUtilities::GetFirstParagraph(* textBox)->SetAttributes(paraAttr);
    }

    if (!useSpecifiedAttributes)
    {
        if (!boxStyleName.IsEmpty())
        {
            wxRichTextBoxStyleDefinition* boxDef = ctrl->GetStyleSheet()->FindBoxStyle(boxStyleName);
            if (boxDef)
            {
                // Don't overwrite other basic styles in the text box.
                RichTextUtilities::SetBoxAttributes(textBox, boxDef->GetStyleMergedWithBase(ctrl->GetStyleSheet()));
            }
        }
        else
        {
            boxAttr.GetTextBoxAttr().GetPadding().GetLeft().SetValue(20, wxTEXT_ATTR_UNITS_TENTHS_MM);
            boxAttr.GetTextBoxAttr().GetPadding().GetTop().SetValue(20, wxTEXT_ATTR_UNITS_TENTHS_MM);
            boxAttr.GetTextBoxAttr().GetPadding().GetRight().SetValue(20, wxTEXT_ATTR_UNITS_TENTHS_MM);
            boxAttr.GetTextBoxAttr().GetPadding().GetBottom().SetValue(20, wxTEXT_ATTR_UNITS_TENTHS_MM);

            boxAttr.GetTextBoxAttr().GetMargins().Reset();

            boxAttr.GetTextBoxAttr().GetBorder().SetColour(*wxBLACK);
            boxAttr.GetTextBoxAttr().GetBorder().SetWidth(100, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);
            boxAttr.GetTextBoxAttr().GetBorder().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);

            RichTextUtilities::SetBoxAttributes(textBox, boxAttr);
        }
    }

     wxRichTextObject* obj = ctrl->GetFocusObject()->InsertObjectWithUndo(& ctrl->GetBuffer(), ctrl->GetCaretPosition()+1, textBox, ctrl, 0);
     ctrl->EndBatchUndo();

     wxRichTextBox* boxResult = wxDynamicCast(obj, wxRichTextBox);
     if (boxResult)
     {
         ctrl->SetFocusObject(boxResult);

         // If we inserted dummy text, select all so the user can easily delete it by starting to type.
         if (!hadSelection)
             ctrl->SelectAll();

         ctrl->SetFocus();
     }

     return true;
}

// Decide how to apply text box style, e.g. creating new box, or applying to existing object.
bool RichTextUtilities::IntelligentlyApplyTextBoxStyle(wxRichTextCtrl* ctrl, wxRichTextBoxStyleDefinition* boxDef, bool cmdDown)
{
    bool containerIsBox = (ctrl->GetFocusObject()->GetClassInfo() == CLASSINFO(wxRichTextBox));

    // If we force creation of a new text object, or we don't have any
    // box objects to apply the style, create a new box object.
    if ((cmdDown || (!containerIsBox && !RichTextUtilities::SelectionContainsBoxObject(ctrl))))
    {
        RichTextUtilities::InsertTextBox(ctrl, boxDef->GetName());
    }
    else if (containerIsBox && !ctrl->HasSelection())
    {
        wxRichTextObject* obj = ctrl->GetFocusObject();
        wxRichTextObject* clone = obj->Clone();

        wxRichTextAttr attr = boxDef->GetStyleMergedWithBase(ctrl->GetStyleSheet());
        RichTextUtilities::SetBoxAttributes(clone, attr);

        wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Box Style"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), obj->GetParentContainer(), ctrl);
        action->SetOldAndNewObjects(obj, clone);
        action->SetPosition(obj->GetRange().GetStart());
        action->SetRange(obj->GetRange());
        ctrl->GetBuffer().SubmitAction(action);
    }
    else if (ctrl->HasSelection())
    {
        // Apply box style
        wxAutomaticStylesHelper helper(ctrl);
        helper.ApplyBoxStyle(boxDef);
    }
    else
        return false;
    return true;
}

// Returns true if there is a box object (that can take a named box style) in the selection.
bool RichTextUtilities::SelectionContainsBoxObject(wxRichTextCtrl* ctrl)
{
    if (!ctrl->HasSelection())
        return false;
    wxRichTextRange range = ctrl->GetInternalSelectionRange();
    wxRichTextIterator it(ctrl->GetFocusObject(), wxRichTextIterator::NORECURSE);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        // Stop searching if we're beyond the range of interest
        if (obj->GetRange().GetStart() > range.GetEnd())
            break;
        if (!obj->GetRange().IsOutside(range))
        {
            if (CanHaveBoxStyle(obj))
                return true;
        }

        it.NextObject();
    }
    return false;
}

// Set the object id
void RichTextUtilities::SetId(wxRichTextObject* obj, const wxString& id)
{
    //obj->SetId(id);
    obj->GetProperties().SetProperty(wxT("Id"), id);
}

// Returns the object id
wxString RichTextUtilities::GetId(wxRichTextObject* obj)
{
#if 0
    if (!obj->GetId().IsEmpty())
        return obj->GetId();
    else
#endif
        return obj->GetProperties().GetPropertyString(wxT("Id"));
}

// Insert a tag into the parent
wxRichTextField* RichTextUtilities::InsertTag(const wxString& tag, bool startTag, wxRichTextCompositeObject* parent, wxRichTextObject* insertInFrontOf,
        const wxString& paraStyle, const wxString& epubType, const wxString& role)
{
    wxRichTextHTMLElementTemplate* templ = wxDynamicCast(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("element")),
        wxRichTextHTMLElementTemplate);
    if (templ)
    {
        // Create a new paragraph for the start tag so it doesn't interfere with single-image processing e.g. iBooks fix.
        wxRichTextParagraph* newPara = new wxRichTextParagraph;
        newPara->GetAttributes().SetParagraphStyleName(paraStyle);

        wxRichTextField* tagField = templ->CreateTagField(tag, startTag /* start tag */);
        if (!epubType.IsEmpty())
            tagField->GetProperties().SetProperty(wxT("Epub type"), epubType);
        if (!role.IsEmpty())
            tagField->GetProperties().SetProperty(wxT("Role"), role);

        newPara->AppendChild(tagField);
        if (insertInFrontOf)
            parent->InsertChild(newPara, insertInFrontOf);
        else
            parent->AppendChild(newPara);

        return tagField;
    }

    return NULL;
}

// Removes a specific set of properties from an object
void RichTextUtilities::RemoveCustomProperties(wxRichTextObject* obj, const wxString& propertyGroups)
{
    // Identify the relevant properties to remove
    wxRichTextObjectPropertiesData propertiesData;
    propertiesData.SetPropertyGroups(DataUtilities::StringToArray(wxT("speechproperties,importantproperties"),wxT(",")));
    // Extract the specified properties
    propertiesData.CopyFromProperties(obj->GetProperties());
    int p;
    for (p = 0; p < propertiesData.GetHtmlPropertyData().GetCount(); p++)
    {
        wxString propName = propertiesData.GetHtmlPropertyData().GetProperties().GetProperty(p)->GetName();
        obj->GetProperties().Remove(propName);
    }
}

/// Add a space-separated HTML attribute value to the object if not in the value already
void RichTextUtilities::AddAttributeValue(wxRichTextObject* obj, const wxString& propertyName, const wxString& attributeValue)
{
    wxArrayString arrVal = DataUtilities::StringToArray(obj->GetProperties().GetPropertyString(propertyName), wxT(" "));
    if (arrVal.Index(attributeValue) == wxNOT_FOUND)
    {
        arrVal.Add(attributeValue);
        obj->GetProperties().SetProperty(propertyName, DataUtilities::ArrayToString(arrVal, wxT(" ")));
    }
}

/// Is this space-separated HTML attribute value present?
bool RichTextUtilities::AttributeValueExists(wxRichTextObject* obj, const wxString& propertyName, const wxString& attributeValue)
{
    wxArrayString arrVal = DataUtilities::StringToArray(obj->GetProperties().GetPropertyString(propertyName), wxT(" "));
    return arrVal.Index(attributeValue) != wxNOT_FOUND;
}

/// Remove a space-separated HTML attribute value from the object. That is, it's a single value,
/// and so should be removed if present from the space-separated list.
void RichTextUtilities::RemoveAttributeValue(wxRichTextObject* obj, const wxString& propertyName, const wxString& attributeValue)
{
    wxArrayString arrVal = DataUtilities::StringToArray(obj->GetProperties().GetPropertyString(propertyName), wxT(" "));
    int idx = -1;
    if ((idx = arrVal.Index(attributeValue)) != wxNOT_FOUND)
    {
        arrVal.RemoveAt(idx);
        obj->GetProperties().SetProperty(propertyName, DataUtilities::ArrayToString(arrVal, wxT(" ")));
    }
}

// Does this table have redundant (hidden) rows and columns?
bool RichTextUtilities::HasRedundantCells(wxRichTextTable* table, int& redundantRowCount, int& redundantColumnCount)
{
    redundantRowCount = 0;
    redundantColumnCount = 0;

    int i, j;
    for (i = 0; i < table->GetColumnCount(); i++)
    {
        int span = -1;
        for (j = 0; j < table->GetRowCount(); j++)
        {
            wxRichTextCell* cell = table->GetCell(j, i);
            int colSpan = -1;
            if (cell)
            {
                colSpan = cell->GetColSpan();
                if (span == -1)
                {
                    span = colSpan;
                    if (span < 2) // no spanning, give up for this column
                    {
                        span = -1;
                        break;
                    }
                }
                else
                {
                    if (colSpan != span) // different spanning, give up
                    {
                        span = -1;
                        break;
                    }
                }
            }
        }
        if (span > 1)
            redundantColumnCount += (span - 1);
    }

    for (i = 0; i < table->GetRowCount(); i++)
    {
        int span = -1;
        for (j = 0; j < table->GetColumnCount(); j++)
        {
            wxRichTextCell* cell = table->GetCell(i, j);
            int rowSpan = -1;
            if (cell)
            {
                rowSpan = cell->GetRowSpan();
                if (span == -1)
                {
                    span = rowSpan;
                    if (span < 2) // no spanning, give up for this column
                    {
                        span = -1;
                        break;
                    }
                }
                else
                {
                    // TODO: what can we do to recover?
                    if (rowSpan != span) // different spanning, give up
                    {
                        span = -1;
                        break;
                    }
                }
            }
        }
        if (span > 1)
            redundantRowCount += (span - 1);
    }

    return redundantColumnCount > 0 || redundantRowCount > 0;
}

// Removes redundant (hidden) rows and columns
bool RichTextUtilities::RemoveRedundantCells(wxRichTextTable* table, wxRichTextTable* newTable)
{
    int redundantRowCount = 0, redundantColumnCount = 0;
    if (!HasRedundantCells(table, redundantRowCount, redundantColumnCount))
        return false;

    int newRows = table->GetRowCount() - redundantRowCount;
    int newCols = table->GetColumnCount() - redundantColumnCount;

    if (newRows < 1 || newCols < 1)
        return false;

    // Do it in 2 stages if we have both columns and rows to delete, so that we're always
    // skipping cells in one orientation only.

    wxRichTextTable* intermediateTable = NULL;
    wxRichTextTable* currentTable = NULL;
    wxRichTextTable* oldTable = table;

    if (redundantRowCount > 0 && redundantColumnCount > 0)
    {
        intermediateTable = new wxRichTextTable;
        // The intermediate stage uses the old row count, but the new col count.
        intermediateTable->CreateTable(table->GetRowCount(), newCols);
        currentTable = intermediateTable;
    }
    else
    {
        // Only one phase
        currentTable = newTable;
    }

    newTable->CreateTable(newRows, newCols);

    int i, j;
    if (redundantColumnCount > 0)
    {
        int newColPosition = 0;
        for (i = 0; i < table->GetColumnCount(); i++)
        {
            int span = -1;
            for (j = 0; j < table->GetRowCount(); j++)
            {
                wxRichTextCell* cell = table->GetCell(j, i);
                if (cell)
                {
                    if (span == -1)
                    {
                        span = cell->GetColSpan();
                        if (span < 2) // no spanning, give up for this column
                        {
                            span = -1;
                            break;
                        }
                    }
                    else
                    {
                        if (cell->GetColSpan() != span) // different spanning, give up
                        {
                            span = -1;
                            break;
                        }
                    }
                }
            }

            for (j = 0; j < table->GetRowCount(); j++)
            {
                wxRichTextCell* cell = table->GetCell(j, i);
                wxRichTextCell* newCell = currentTable->GetCell(j, newColPosition);
                if (cell && newCell)
                {
                    newCell->Copy(*cell);
                    if (span > 1)
                    {
                        newCell->SetColSpan(1);
                    }
                }
            }

            if (span > 1)
            {
                i += (span - 1);
            }

            newColPosition ++;
        }
    }

    if (redundantRowCount > 0 && redundantColumnCount > 0)
    {
        oldTable = intermediateTable;
        currentTable = newTable;
    }

    if (redundantRowCount > 0)
    {
        int newRowPosition = 0;
        for (i = 0; i < oldTable->GetRowCount(); i++)
        {
            int span = -1;
            for (j = 0; j < oldTable->GetColumnCount(); j++)
            {
                wxRichTextCell* cell = oldTable->GetCell(i, j);
                if (cell)
                {
                    if (span == -1)
                    {
                        span = cell->GetRowSpan();
                        if (span < 2) // no spanning, give up for this column
                        {
                            span = -1;
                            break;
                        }
                    }
                    else
                    {
                        if (cell->GetRowSpan() != span) // different spanning, give up
                        {
                            span = -1;
                            break;
                        }
                    }
                }
            }
            if (span > 1)
                redundantRowCount ++;

            for (j = 0; j < oldTable->GetColumnCount(); j++)
            {
                wxRichTextCell* cell = oldTable->GetCell(i, j);
                wxRichTextCell* newCell = currentTable->GetCell(newRowPosition, j);
                if (cell && newCell)
                {
                    newCell->Copy(*cell);
                    if (span > 1)
                    {
                        newCell->SetRowSpan(1);
                    }
                }
            }

            if (span > 1)
            {
                i += (span - 1);
            }

            newRowPosition ++;
        }
    }

    if (intermediateTable)
        delete intermediateTable;

    return true;
}

// Are there split or merged cells?
bool RichTextUtilities::HasSplitOrMergedCells(wxRichTextTable* table)
{
    int i, j;
    for (i = 0; i < table->GetColumnCount(); i++)
    {
        for (j = 0; j < table->GetRowCount(); j++)
        {
            wxRichTextCell* cell = table->GetCell(j, i);
            if (cell && (cell->GetRowSpan() > 1 || cell->GetColSpan() > 1))
                return true;
        }
    }

    return false;
}

#endif
    // wxHAVE_RICHTEXT2

/// Get attributes including box attributes at the given position.
bool RichTextUtilities::GetStyleIncludingBox(wxRichTextCtrl* ctrl, long position, wxRichTextAttr& style, bool combineStyles)
{
#ifdef wxHAVE_RICHTEXT2
    return GetStyleIncludingBox(* (ctrl->GetFocusObject()), position, style, combineStyles);
#else
    return GetStyleIncludingBox(ctrl->GetBuffer(), position, style, combineStyles);
#endif
}

bool RichTextUtilities::GetStyleIncludingBox(wxRichTextParagraphLayoutBox& buffer, long position, wxRichTextAttr& style, bool combineStyles)
{
    wxRichTextObject* obj wxDUMMY_INITIALIZE(NULL);

    if (style.IsParagraphStyle())
    {
        obj = buffer.GetParagraphAtPosition(position);
        if (obj)
        {
            if (combineStyles)
            {
                // Start with the base style
                style = buffer.GetAttributes();
#ifdef wxHAVE_RICHTEXT2
                style.GetTextBoxAttr().Reset();
#endif

                // Apply the paragraph style
                wxRichTextApplyStyle(style, obj->GetAttributes());
            }
            else
                style = obj->GetAttributes();

            return true;
        }
    }
    else
    {
        obj = buffer.GetLeafObjectAtPosition(position);
        if (obj)
        {
            if (combineStyles)
            {
                wxRichTextParagraph* para = wxDynamicCast(obj->GetParent(), wxRichTextParagraph);
#ifdef wxHAVE_RICHTEXT2
                style = para ? para->GetCombinedAttributes(obj->GetAttributes(), true /* include box attributes */) : obj->GetAttributes();
#else
                style = para ? para->GetCombinedAttributes(obj->GetAttributes()) : obj->GetAttributes();
#endif
            }
            else
                style = obj->GetAttributes();

            return true;
        }
    }
    return false;
}


// Replaces one style name with another, a sheet's base styles.
int RichTextUtilities::ReplaceBaseStyle(wxRichTextStyleSheet* sheet, int which, const wxString& from, const wxString& to)
{
    int count = 0;
    if (which == wxRichTextStyleListBox::wxRICHTEXT_STYLE_PARAGRAPH)
    {
        size_t i;
        for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
        {
            wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);
            if (def->GetBaseStyle() == from)
            {
                def->SetBaseStyle(to);
                count ++;
            }
        }
    }
    else if (which == wxRichTextStyleListBox::wxRICHTEXT_STYLE_CHARACTER)
    {
        size_t i;
        for (i = 0; i < sheet->GetCharacterStyleCount(); i++)
        {
            wxRichTextCharacterStyleDefinition* def = sheet->GetCharacterStyle(i);
            if (def->GetBaseStyle() == from)
            {
                def->SetBaseStyle(to);
                count ++;
            }
        }
    }
    else if (which == wxRichTextStyleListBox::wxRICHTEXT_STYLE_LIST)
    {
        size_t i;
        for (i = 0; i < sheet->GetListStyleCount(); i++)
        {
            wxRichTextListStyleDefinition* def = sheet->GetListStyle(i);
            if (def->GetBaseStyle() == from)
            {
                def->SetBaseStyle(to);
                count ++;
            }
        }
    }
#ifdef wxHAVE_RICHTEXT2
    else if (which == wxRichTextStyleListBox::wxRICHTEXT_STYLE_BOX)
    {
        size_t i;
        for (i = 0; i < sheet->GetBoxStyleCount(); i++)
        {
            wxRichTextBoxStyleDefinition* def = sheet->GetBoxStyle(i);
            if (def->GetBaseStyle() == from)
            {
                def->SetBaseStyle(to);
                count ++;
            }
        }
    }
#endif

    return count;
}

// Set an image's attributes, where the image could be a normal image or a drawing object.
void RichTextUtilities::SetImageAttributes(wxRichTextObject* obj, const wxRichTextAttr& attr)
{
    wxRichTextImage* image = wxDynamicCast(obj, wxRichTextImage);
#ifdef wxHAVE_RICHTEXT2
    wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
#endif
    if (image)
        image->GetAttributes() = attr;
#ifdef wxHAVE_RICHTEXT2
    else if (imageField)
        imageField->SetAttributesToProperties(attr);
#endif
}

// Set an image's attributes, where the image could be a normal image or a drawing object.
wxRichTextAttr RichTextUtilities::GetImageAttributes(wxRichTextObject* obj)
{
    wxRichTextImage* image = wxDynamicCast(obj, wxRichTextImage);
#ifdef wxHAVE_RICHTEXT2
    wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
#endif
    if (image)
        return image->GetAttributes();
#ifdef wxHAVE_RICHTEXT2
    else if (imageField)
        return imageField->GetAttributesFromProperties();
#endif
    else
        return wxRichTextAttr();
}

// Set attributes, where the image could be an object (e.g. text object, text box), a normal image or a drawing object.
void RichTextUtilities::SetAttributes(wxRichTextObject* obj, const wxRichTextAttr& attr)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
#endif
#ifdef wxHAVE_RICHTEXT2
    if (imageField)
        imageField->SetAttributesToProperties(attr);
    else
#endif
    if (obj)
        obj->GetAttributes() = attr;
}

// Get attributes, where the image could be an object (e.g. text object, text box), a normal image or a drawing object.
wxRichTextAttr RichTextUtilities::GetAttributes(wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextImageField* imageField = wxDynamicCast(obj, wxRichTextImageField);
#endif
#ifdef wxHAVE_RICHTEXT2
    if (imageField)
        return imageField->GetAttributesFromProperties();
    else
#endif
     if (obj)
        return obj->GetAttributes();
     else
         return wxRichTextAttr();
}

// Find an object of the specified type.
wxRichTextObject* RichTextUtilities::FindObject(wxRichTextParagraph* para, wxClassInfo* classInfo)
{
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        if (obj->GetClassInfo() == classInfo)
            return obj;
        node = node->GetNext();
    }

    return NULL;
}

// Gets the line number in the buffer (starting from 0) regardless of nesting.
int RichTextUtilities::GetLineNumber(wxRichTextBuffer& buffer, wxRichTextObject* obj)
{
    // Find the top-level paragraph for the object
    wxRichTextObject* p = obj;
    while (p && (p->GetParent() != & buffer))
        p = p->GetParent();
    int lineNo = -1;
    if (p)
    {
        int idx = buffer.GetChildren().IndexOf(p);
        if (idx != wxNOT_FOUND)
            lineNo = idx;
    }
    return lineNo;
}

// Gets the line number in the list of paragraph objects (starting from 0) regardless of nesting.
int RichTextUtilities::GetLineNumber(wxRichTextObjectList& objectList, wxRichTextObject* obj)
{
    // Find the top-level paragraph for the object
    wxRichTextObject* p = obj;

    while (p)
    {
        int idx = objectList.IndexOf(p);
        if (idx != wxNOT_FOUND)
            return idx;
        p = p->GetParent();
    }
    return -1;
}

// Populates a list that can be used to retrieve line numbers
void RichTextUtilities::PopulateLineNumbers(wxRichTextObjectList& objectList, wxRichTextBuffer& buffer)
{
    wxRichTextObjectList::compatibility_iterator node = buffer.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        objectList.Append(obj);
        node = node->GetNext();
    }
}

// Make a hex string out of the attributes
wxString RichTextUtilities::AttributesToHexString(const wxRichTextAttr& attr)
{
    wxRichTextBinaryStorage storage;
    if (!attr.IsDefault() && storage.FromAttr(attr))
    {
        wxString text = storage.ToHexString();
        return text;
    }
    else
        return wxEmptyString;
}

// Make attributes out of a hex string
wxRichTextAttr RichTextUtilities::HexStringToAttributes(const wxString& str)
{
    wxRichTextAttr attr;
    if (!str.IsEmpty())
    {
        wxRichTextBinaryStorage storage;
        storage.FromHexString(str);
        storage.ToAttr(attr);
    }

    return attr;
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
// Make a hex string out of the advanced attributes
wxString RichTextUtilities::AdvancedAttributesToHexString(const wxRichTextAdvancedAttr& attr)
{
    wxRichTextBinaryStorage storage;
    if (!attr.IsDefault() && storage.FromAdvancedAttr(attr))
    {
        wxString text = storage.ToHexString();
        return text;
    }
    else
        return wxEmptyString;
}

// Make advanced attributes out of a hex string
wxRichTextAdvancedAttr RichTextUtilities::HexStringToAdvancedAttributes(const wxString& str)
{
    wxRichTextAdvancedAttr attr;
    if (!str.IsEmpty())
    {
        wxRichTextBinaryStorage storage;
        storage.FromHexString(str);
        storage.ToAdvancedAttr(attr);
    }

    return attr;
}
#endif

// Send a stylesheet notification event
void RichTextUtilities::NotifyStyleSheetChanged(wxRichTextCtrl* ctrl)
{
    wxRichTextStyleSheet* styleSheet = ctrl->GetStyleSheet();
    wxRichTextEvent event(wxEVT_COMMAND_RICHTEXT_STYLESHEET_CHANGED, ctrl->GetId());
    event.SetEventObject(ctrl);
    event.SetOldStyleSheet(styleSheet);
    event.SetNewStyleSheet(styleSheet);

    ctrl->GetBuffer().SendEvent(event);
}

#ifdef wxHAVE_RICHTEXT2
// Parses parameter/value pairs. If there are no parameters, the whole value is placed in
// in the "value" property.
bool RichTextUtilities::ParseParameters(const wxString& input, wxRichTextProperties& properties)
{
    bool success = true;
    wxString rest = input;
    while (!rest.IsEmpty())
    {
        rest.Trim(false);

        int pos = rest.Find(wxT(':'));
        if (pos == wxNOT_FOUND)
        {
            rest.Trim(true);

            // Strip quotes
            if (rest.Length() > 1 && rest[0] == wxT('"') && rest[rest.Length()-1] == wxT('"'))
                rest = rest.Mid(1, rest.Length()-2);

            if (!rest.IsEmpty())
                properties.SetProperty(wxT("value"), rest);
            break;
        }
        else
        {
            wxString name = rest.Mid(0, pos);
            rest = rest.Mid(pos+1);
            rest.Trim(false);
            wxString value;

            if (rest.IsEmpty())
            {
                success = false;
                break;
            }
            else
            {
                if (rest[0] == wxT('"'))
                {
                    int i = 1;
                    while (i < (int) rest.Length())
                    {
                         // Process escape: \"
                        if ((rest[i] == wxT('\\')) && ((i+1) < (int) rest.Length()) && (rest[i+1] == wxT('"')))
                        {
                            // Remove the escape character
                            rest = rest.Mid(0, i) + rest.Mid(i+1);
                        }
                        else if (rest[i] == wxT('"'))
                            break;
                        else
                        {
                            //value += rest[i];
                        }
                        i ++;
                    }

                    if (i >= (int) rest.Length())
                    {
                        success = false;
                        break;
                    }
                    else
                    {
                        value = rest.Mid(1, i-1);
                        rest = rest.Mid(i+1);
                    }
                }
                else
                {
                    pos = rest.Find(wxT(";"));
                    if (pos == wxNOT_FOUND)
                    {
                        value = rest;
                        rest = wxEmptyString;
                    }
                    else
                    {
                        value = rest.Mid(0, pos);
                        rest = rest.Mid(pos+1);
                    }
                }
                if (success)
                {
                    rest.Trim(false);
                    if (!rest.IsEmpty() && rest[0] == wxT(';'))
                        rest = rest.Mid(1);
                    value.Trim(true); value.Trim(false);
                    name.Trim(true); name.Trim(false);
                    properties.SetProperty(name, value);
                }
            }
        }
    }

    return success;
}

// Parses the body of CSS, removing braces first.
bool RichTextUtilities::ParseCustomCSS(const wxString& input, wxRichTextProperties& properties)
{
    wxString input2(input);
    int idx = input2.Find(wxT('{'));
    if (idx != wxNOT_FOUND)
    {
        input2 = input2.Mid(idx+1);
        input2.Replace(wxT("}"), wxEmptyString);
    }

    input2.Trim(true); input2.Trim(false);
    return ParseParameters(input2, properties);
}

#endif

// Remove namespace prefixes from e.g. MathML
bool RichTextUtilities::RemoveNamespacePrefixes(wxString& xml)
{
    wxArrayString prefixes;
    wxStringInputStream strStream(xml);
    wxXmlDocument doc;
    if (doc.Load(strStream))
    {
        int xmlnsAttributeCount = 0;
        wxArrayString attributesToDelete;
        wxXmlProperty* prop = doc.GetRoot()->GetAttributes();
        while (prop)
        {
            wxString attrName = prop->GetName();
            wxString attrValue = prop->GetValue();

            if (attrName.Find(wxT("xmlns")) == 0 && attrName.Find(wxT(":")) != wxNOT_FOUND)
            {
                xmlnsAttributeCount ++;
                if (xmlnsAttributeCount == 1)
                {
                    wxString prefix = attrName.AfterFirst(wxT(':'));
                    prefixes.Add(prefix);
                    prop->SetName(attrName.BeforeFirst(wxT(':')));
                }
                else
                {
                    // Don't duplicate xmlns attributes
                    attributesToDelete.Add(attrName);
                }
            }
            else if (attrName == wxT("xmlns"))
            {
                xmlnsAttributeCount ++;
                if (xmlnsAttributeCount > 1)
                    attributesToDelete.Add(attrName);
            }
            
            prop = prop->GetNext();
        }

        size_t i;
        for (i = 0; i < attributesToDelete.GetCount(); i++)
        {
            doc.GetRoot()->DeleteProperty(attributesToDelete[i]);
        }

        if (prefixes.GetCount() == 0)
            return true;

        RemoveNamespacePrefixes(doc.GetRoot(), prefixes);

        wxString outputStr;
        wxStringOutputStream strOutputStream(& outputStr);
        if (doc.Save(strOutputStream))
        {
            xml = outputStr;
            return true;
        }
    }
    return false;
}

bool RichTextUtilities::RemoveNamespacePrefixes(wxXmlNode* node, const wxArrayString& prefixes)
{
    size_t i;
    for (i = 0; i < prefixes.GetCount(); i++)
    {
        wxString prefix(prefixes[i]);
        if (node->GetName().Find(prefix + wxT(":")) == 0)
        {
            node->SetName(node->GetName().AfterFirst(wxT(':')));
        }
    }
    wxXmlNode* n = node->GetChildren();
    while (n)
    {
        RemoveNamespacePrefixes(n, prefixes);
        n = n->GetNext();
    }
    return true;
}

// Partial equality test, ignoring unset attributes. If @a weakTest is @true, attributes of this object do not
// have to be present if those attributes of @a attr are present. If @a weakTest is
// @false, the function will fail if an attribute is present in @a attr but not
// in this object.
bool RichTextUtilities::EqPartial(const wxTextAttrEx& attr1, const wxTextAttrEx& attr2, bool weakTest)
{
#ifdef wxHAVE_RICHTEXT2
    return attr1.EqPartial(attr2, weakTest);
#else
    int flags = attr2.GetFlags();

    if (!weakTest &&
        ((!attr1.HasTextColour() && attr2.HasTextColour()) ||
         (!attr1.HasBackgroundColour() && attr2.HasBackgroundColour()) ||
         (!attr1.HasFontFaceName() && attr2.HasFontFaceName()) ||
         (!attr1.HasFontSize() && attr2.HasFontSize()) ||
         (!attr1.HasFontWeight() && attr2.HasFontWeight()) ||
         (!attr1.HasFontItalic() && attr2.HasFontItalic()) ||
         (!attr1.HasFontUnderlined() && attr2.HasFontUnderlined()) ||
         (!attr1.HasURL() && attr2.HasURL()) ||
         (!attr1.HasAlignment() && attr2.HasAlignment()) ||
         (!attr1.HasLeftIndent() && attr2.HasLeftIndent()) ||
         (!attr1.HasParagraphSpacingAfter() && attr2.HasParagraphSpacingAfter()) ||
         (!attr1.HasParagraphSpacingBefore() && attr2.HasParagraphSpacingBefore()) ||
         (!attr1.HasLineSpacing() && attr2.HasLineSpacing()) ||
         (!attr1.HasCharacterStyleName() && attr2.HasCharacterStyleName()) ||
         (!attr1.HasParagraphStyleName() && attr2.HasParagraphStyleName()) ||
         (!attr1.HasListStyleName() && attr2.HasListStyleName()) ||
         (!attr1.HasBulletStyle() && attr2.HasBulletStyle()) ||
         (!attr1.HasBulletNumber() && attr2.HasBulletNumber()) ||
         (!attr1.HasBulletText() && attr2.HasBulletText()) ||
         (!attr1.HasBulletName() && attr2.HasBulletName()) ||
         (!attr1.HasTabs() && attr2.HasTabs()) ||
         (!attr1.HasTextEffects() && attr2.HasTextEffects()) ||
         (!attr1.HasOutlineLevel() && attr2.HasOutlineLevel())))
    {
        return false;
    }

    if (attr1.HasTextColour() && attr2.HasTextColour() && attr1.GetTextColour() != attr2.GetTextColour())
        return false;

    if (attr1.HasBackgroundColour() && attr2.HasBackgroundColour() && attr1.GetBackgroundColour() != attr2.GetBackgroundColour())
        return false;

    if (attr1.HasFontFaceName() && attr2.HasFontFaceName() && attr1.GetFont().GetFaceName() != attr2.GetFont().GetFaceName())
        return false;

    if (attr1.HasFontSize() && attr2.HasFontSize() && attr1.GetFont().GetPointSize() != attr2.GetFont().GetPointSize())
        return false;

    if (attr1.HasFontWeight() && attr2.HasFontWeight() && attr1.GetFont().GetWeight() != attr2.GetFont().GetWeight())
        return false;

    if (attr1.HasFontItalic() && attr2.HasFontItalic() && attr1.GetFont().GetStyle() != attr2.GetFont().GetStyle())
        return false;

    if (attr1.HasFontUnderlined() && attr2.HasFontUnderlined() && attr1.GetFont().GetUnderlined() != attr2.GetFont().GetUnderlined())
        return false;

    if (attr1.HasURL() && attr2.HasURL() && attr1.GetURL() != attr2.GetURL())
        return false;

    if (attr1.HasAlignment() && attr2.HasAlignment() && attr1.GetAlignment() != attr2.GetAlignment())
        return false;

    if (attr1.HasLeftIndent() && attr2.HasLeftIndent() &&
        ((attr1.GetLeftIndent() != attr2.GetLeftIndent()) || (attr1.GetLeftSubIndent() != attr2.GetLeftSubIndent())))
        return false;

    if (attr1.HasRightIndent() && attr2.HasRightIndent() && (attr1.GetRightIndent() != attr2.GetRightIndent()))
        return false;

    if (attr1.HasParagraphSpacingAfter() && attr2.HasParagraphSpacingAfter() &&
        (attr1.GetParagraphSpacingAfter() != attr2.GetParagraphSpacingAfter()))
        return false;

    if (attr1.HasParagraphSpacingBefore() && attr2.HasParagraphSpacingBefore() &&
        (attr1.GetParagraphSpacingBefore() != attr2.GetParagraphSpacingBefore()))
        return false;

    if (attr1.HasLineSpacing() && attr2.HasLineSpacing() && (attr1.GetLineSpacing() != attr2.GetLineSpacing()))
        return false;

    if (attr1.HasCharacterStyleName() && attr2.HasCharacterStyleName() && (attr1.GetCharacterStyleName() != attr2.GetCharacterStyleName()))
        return false;

    if (attr1.HasParagraphStyleName() && attr2.HasParagraphStyleName() && (attr1.GetParagraphStyleName() != attr2.GetParagraphStyleName()))
        return false;

    if (attr1.HasListStyleName() && attr2.HasListStyleName() && (attr1.GetListStyleName() != attr2.GetListStyleName()))
        return false;

    if (attr1.HasBulletStyle() && attr2.HasBulletStyle() && (attr1.GetBulletStyle() != attr2.GetBulletStyle()))
         return false;

    if (attr1.HasBulletNumber() && attr2.HasBulletNumber() && (attr1.GetBulletNumber() != attr2.GetBulletNumber()))
         return false;

    if (attr1.HasBulletText() && attr2.HasBulletText() &&
        (attr1.GetBulletText() != attr2.GetBulletText()) &&
        (attr1.GetBulletFont() != attr2.GetBulletFont()))
         return false;

    if (attr1.HasBulletName() && attr2.HasBulletName() && (attr1.GetBulletName() != attr2.GetBulletName()))
         return false;

    if (attr1.HasTabs() && attr2.HasTabs() && !wxRichTextTabsEq(attr1.GetTabs(), attr2.GetTabs()))
        return false;

    if ((attr1.HasPageBreak() != attr2.HasPageBreak()))
         return false;

    if (attr1.HasTextEffects() && attr2.HasTextEffects())
    {
        // If doing a strong test, and attributes in attr are missing in 'this', then fail.
        if (!weakTest && (attr1.GetTextEffectFlags() & attr2.GetTextEffectFlags()) != attr2.GetTextEffectFlags())
            return false;
        
        if (!wxRichTextBitlistsEqPartial(attr1.GetTextEffects(), attr2.GetTextEffects(), (attr1.GetTextEffectFlags() & attr2.GetTextEffectFlags())))
            return false;
    }

    if (attr1.HasOutlineLevel() && attr2.HasOutlineLevel() && (attr1.GetOutlineLevel() != attr2.GetOutlineLevel()))
         return false;

    return true;
#endif
}

#ifdef wxHAVE_RICHTEXT2
// Helper for above
void RichTextUtilities::ApplyFixBorder(wxTextAttrBorder& border1, const wxTextAttrBorder& border2, const wxTextAttrBorder* compareWith)
{
    // Make up for a deficiency in Apply whereby if the style is the same,
    // but colour/border is not, style will be missing.
    if (border1.IsDefault() && !border2.IsDefault() && (!compareWith || !(border2 == (*compareWith))))
    {
        border1 = border2;
    }
}
#endif

// Fixed Apply, where box borders are set more correctly compared with
// wxRTC implementation.
bool RichTextUtilities::Apply(wxRichTextAttr& attr1, const wxRichTextAttr& attr2, const wxRichTextAttr* compareWith)
{
    attr1.Apply(attr2, compareWith);

#ifdef wxHAVE_RICHTEXT2
    // Fix border

    ApplyFixBorder(attr1.GetTextBoxAttr().GetBorder().GetLeft(), attr2.GetTextBoxAttr().GetBorder().GetLeft(),
        compareWith ? & compareWith->GetTextBoxAttr().GetBorder().GetLeft() : NULL);

    ApplyFixBorder(attr1.GetTextBoxAttr().GetBorder().GetTop(), attr2.GetTextBoxAttr().GetBorder().GetTop(),
        compareWith ? & compareWith->GetTextBoxAttr().GetBorder().GetTop() : NULL);

    ApplyFixBorder(attr1.GetTextBoxAttr().GetBorder().GetRight(), attr2.GetTextBoxAttr().GetBorder().GetRight(),
        compareWith ? & compareWith->GetTextBoxAttr().GetBorder().GetRight() : NULL);

    ApplyFixBorder(attr1.GetTextBoxAttr().GetBorder().GetBottom(), attr2.GetTextBoxAttr().GetBorder().GetBottom(),
        compareWith ? & compareWith->GetTextBoxAttr().GetBorder().GetBottom() : NULL);

    // Fix outline

    ApplyFixBorder(attr1.GetTextBoxAttr().GetOutline().GetLeft(), attr2.GetTextBoxAttr().GetOutline().GetLeft(),
        compareWith ? & compareWith->GetTextBoxAttr().GetOutline().GetLeft() : NULL);

    ApplyFixBorder(attr1.GetTextBoxAttr().GetOutline().GetTop(), attr2.GetTextBoxAttr().GetOutline().GetTop(),
        compareWith ? & compareWith->GetTextBoxAttr().GetOutline().GetTop() : NULL);

    ApplyFixBorder(attr1.GetTextBoxAttr().GetOutline().GetRight(), attr2.GetTextBoxAttr().GetOutline().GetRight(),
        compareWith ? & compareWith->GetTextBoxAttr().GetOutline().GetRight() : NULL);

    ApplyFixBorder(attr1.GetTextBoxAttr().GetOutline().GetBottom(), attr2.GetTextBoxAttr().GetOutline().GetBottom(),
        compareWith ? & compareWith->GetTextBoxAttr().GetOutline().GetBottom() : NULL);
#endif

#if 0
#ifdef wxHAVE_RICHTEXT2
    // Make up for a deficiency in Apply whereby if the style is the same,
    // but colour/border is not, style will be missing.
    if (attr1.GetTextBoxAttr().GetBorder().GetLeft().IsDefault() && !attr2.GetTextBoxAttr().GetBorder().GetLeft().IsDefault() &&
        (!compareWith || !(attr2.GetTextBoxAttr().GetBorder().GetLeft() == compareWith->GetTextBoxAttr().GetBorder().GetLeft())))
    {
        attr1.GetTextBoxAttr().GetBorder().GetLeft() = attr2.GetTextBoxAttr().GetBorder().GetLeft();
    }
    if (attr1.GetTextBoxAttr().GetBorder().GetTop().IsDefault() && !attr2.GetTextBoxAttr().GetBorder().GetTop().IsDefault() &&
        (!compareWith || !(attr2.GetTextBoxAttr().GetBorder().GetTop() == compareWith->GetTextBoxAttr().GetBorder().GetTop())))
    {
        attr1.GetTextBoxAttr().GetBorder().GetTop() = attr2.GetTextBoxAttr().GetBorder().GetTop();
    }
    if (attr1.GetTextBoxAttr().GetBorder().GetRight().IsDefault() && !attr2.GetTextBoxAttr().GetBorder().GetRight().IsDefault() &&
        (!compareWith || !(attr2.GetTextBoxAttr().GetBorder().GetRight() == compareWith->GetTextBoxAttr().GetBorder().GetRight())))
    {
        attr1.GetTextBoxAttr().GetBorder().GetRight() = attr2.GetTextBoxAttr().GetBorder().GetRight();
    }
    if (attr1.GetTextBoxAttr().GetBorder().GetBottom().IsDefault() && !attr2.GetTextBoxAttr().GetBorder().GetBottom().IsDefault() &&
        (!compareWith || !(attr2.GetTextBoxAttr().GetBorder().GetBottom() == compareWith->GetTextBoxAttr().GetBorder().GetBottom())))
    {
        attr1.GetTextBoxAttr().GetBorder().GetBottom() = attr2.GetTextBoxAttr().GetBorder().GetBottom();
    }
#endif
#endif

    return true;
}

#ifdef wxHAVE_RICHTEXT2
bool RichTextUtilities::SetMarginsForShadow(wxRichTextAttr& boxAttr)
{
#if wxRICHTEXT_USE_SHADOW
    // set the relevant margin(s) based on position and spread
    if (boxAttr.GetTextBoxAttr().GetShadow().IsValid() &&
        boxAttr.GetTextBoxAttr().GetWidth().IsValid() && boxAttr.GetTextBoxAttr().GetWidth().IsValid() &&
        boxAttr.GetTextBoxAttr().GetHeight().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE && boxAttr.GetTextBoxAttr().GetHeight().GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE)
    {
        wxTextAttrDimensionConverter converter(72);
        wxRect rect(0, 0, converter.GetTenthsMM(boxAttr.GetTextBoxAttr().GetWidth()), converter.GetTenthsMM(boxAttr.GetTextBoxAttr().GetHeight()));
        wxRect shadowRect = rect;
        if (boxAttr.GetTextBoxAttr().GetShadow().GetOffsetX().IsValid())
            shadowRect.SetX(converter.GetTenthsMM(boxAttr.GetTextBoxAttr().GetShadow().GetOffsetX()));
        if (boxAttr.GetTextBoxAttr().GetShadow().GetOffsetY().IsValid())
            shadowRect.SetY(converter.GetTenthsMM(boxAttr.GetTextBoxAttr().GetShadow().GetOffsetY()));

        if (boxAttr.GetTextBoxAttr().GetShadow().GetSpread().IsValid())
        {
            int spread = converter.GetTenthsMM(boxAttr.GetTextBoxAttr().GetShadow().GetSpread());
            shadowRect.x -= spread;
            shadowRect.y -= spread;
            shadowRect.width += 2*spread;
            shadowRect.height += 2*spread;
        }

        // Now calculate the margins we'll need to keep the shadows out of the way of
        // other content.
        int marginLeft = wxMax(0, rect.GetLeft() - shadowRect.GetLeft());
        int marginTop = wxMax(0, rect.GetTop() - shadowRect.GetTop());
        int marginRight = wxMax(0, shadowRect.GetRight() - rect.GetRight());
        int marginBottom = wxMax(0, shadowRect.GetBottom() - rect.GetBottom());

        // Only set the margins if any existing margins are smaller.
        if (marginLeft > 0 && (!boxAttr.GetTextBoxAttr().GetMargins().GetLeft().IsValid() || (boxAttr.GetTextBoxAttr().GetMargins().GetLeft().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE) || (marginLeft > converter.GetTenthsMM(boxAttr.GetTextBoxAttr().GetMargins().GetLeft()))))
            boxAttr.GetTextBoxAttr().GetMargins().GetLeft().SetValue(marginLeft, wxTEXT_ATTR_UNITS_TENTHS_MM);
        if (marginTop> 0 && (!boxAttr.GetTextBoxAttr().GetMargins().GetTop().IsValid() || (boxAttr.GetTextBoxAttr().GetMargins().GetTop().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE) || (marginTop > converter.GetTenthsMM(boxAttr.GetTextBoxAttr().GetMargins().GetTop()))))
            boxAttr.GetTextBoxAttr().GetMargins().GetTop().SetValue(marginTop, wxTEXT_ATTR_UNITS_TENTHS_MM);
        if (marginRight > 0 && (!boxAttr.GetTextBoxAttr().GetMargins().GetRight().IsValid() || (boxAttr.GetTextBoxAttr().GetMargins().GetRight().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE) || (marginRight > converter.GetTenthsMM(boxAttr.GetTextBoxAttr().GetMargins().GetRight()))))
            boxAttr.GetTextBoxAttr().GetMargins().GetRight().SetValue(marginRight, wxTEXT_ATTR_UNITS_TENTHS_MM);
        if (marginBottom > 0 && (!boxAttr.GetTextBoxAttr().GetMargins().GetBottom().IsValid() || (boxAttr.GetTextBoxAttr().GetMargins().GetBottom().GetUnits() == wxTEXT_ATTR_UNITS_PERCENTAGE) || (marginBottom > converter.GetTenthsMM(boxAttr.GetTextBoxAttr().GetMargins().GetBottom()))))
            boxAttr.GetTextBoxAttr().GetMargins().GetBottom().SetValue(marginBottom, wxTEXT_ATTR_UNITS_TENTHS_MM);

        return true;
    }
#endif
    return false;
}
#endif

// Replace fields with textual equivalent, e.g. (page-number)
bool RichTextUtilities::MakeTextFriendly(wxRichTextBuffer& buffer)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextIterator it(& buffer, wxRichTextIterator::RECURSE);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (obj && obj->IsKindOf(CLASSINFO(wxRichTextField)))
        {
            wxString objectName = obj->GetProperties().GetPropertyString(wxT("object-name"));
            if (!objectName.IsEmpty())
            {
                wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
                if (parent)
                {
                    wxRichTextObjectList::compatibility_iterator node = parent->GetChildren().Find(obj);
                    if (node)
                    {
                        node->SetData(NULL);
                        obj->SetParent(NULL);
                        delete obj;
                        wxRichTextPlainText* text = new wxRichTextPlainText(wxString(wxT("(") + objectName + wxT(")")));
                        text->SetParent(parent);
                        node->SetData(text);
                    }
                }
            }
        }
        it.NextObject();
    }
#endif
    return true;
}

#ifdef wxHAVE_RICHTEXT2
// Scales units, setting units to tenths of a mm if in pixels.
bool RichTextUtilities::ScaleDimension(wxTextAttrDimension& dim, double& pixelToTenthsMMScaleFactor, double& cmScaleFactor)
{
    if (dim.IsValid())
    {
        if (dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM ||
            dim.GetUnits() == wxTEXT_ATTR_UNITS_POINTS ||
            dim.GetUnits() == wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT)
        {
            int oldValue = dim.GetValue();
            int newValue = (int) ((oldValue * cmScaleFactor) + 0.5);
            if (newValue == 0 && oldValue > 0)
                newValue = 1;
            // Take care not to overwrite the position
            dim.SetValue(newValue, (wxTextAttrDimensionFlags) (dim.GetUnits() | wxTEXT_ATTR_VALUE_VALID | dim.GetPosition()));
        }
        else if (dim.GetUnits() == wxTEXT_ATTR_UNITS_PIXELS)
        {
            int oldValue = dim.GetValue();
            int newValue = (int) ((oldValue * pixelToTenthsMMScaleFactor) + 0.5);
            if (newValue == 0 && oldValue > 0)
                newValue = 1;
            dim.SetValue(newValue, (wxTextAttrDimensionFlags) (wxTEXT_ATTR_UNITS_TENTHS_MM | wxTEXT_ATTR_VALUE_VALID | dim.GetPosition()));
        }
    }
    return true;
}

// Scales units for character/paragraph attributes, converting pixels to point size for fonts.
int RichTextUtilities::ScaleAttributes(wxRichTextAttr& attr, double& pixelToTenthsMMScaleFactor, double& cmScaleFactor, double extraFontScale)
{
    int changes = 0;

#ifdef wxHAVE_RICHTEXT2
    if (attr.HasFontPointSize())
    {
        int oldSize = attr.GetFontSize();
        int newSize = (int) ((oldSize * cmScaleFactor * extraFontScale) + 0.5);
        if (oldSize > 0 && newSize <= 0)
            newSize = 1;
        attr.SetFontPointSize(newSize);
        changes ++;
    }
    else if (attr.HasFontPixelSize())
    {
        int oldSize = attr.GetFontSize();
        int newSizeTenthsMM = (int) ((oldSize * pixelToTenthsMMScaleFactor * extraFontScale) + 0.5);
        int newSizePoints = (int) ((newSizeTenthsMM * (72.0 / 254.0)) + 0.5);

        if (oldSize > 0 && newSizePoints <= 0)
            newSizePoints = 1;
        attr.SetFontPointSize(newSizePoints);
        changes ++;
    }
#else
    if (attr.HasFontSize())
    {
        int oldSize = attr.GetFontSize();
        int newSize = (int) ((oldSize * cmScaleFactor * extraFontScale) + 0.5);
        if (oldSize > 0 && newSize <= 0)
            newSize = 1;
        attr.SetFontSize(newSize);
        changes ++;
    }
#endif

    if (attr.HasParagraphSpacingAfter())
    {
        int oldSize = attr.GetParagraphSpacingAfter();
        int newSize = (int) (0.5 + (cmScaleFactor * oldSize));
        if (newSize <= 0 && oldSize > 0)
            newSize = 1;
        attr.SetParagraphSpacingAfter(newSize);
        changes ++;
    }

    if (attr.HasParagraphSpacingBefore())
    {
        int oldSize = attr.GetParagraphSpacingBefore();
        int newSize = (int) (0.5 + (cmScaleFactor * oldSize));
        if (newSize <= 0 && oldSize > 0)
            newSize = 1;
        attr.SetParagraphSpacingBefore(newSize);
        changes ++;
    }

    if (attr.HasLeftIndent())
    {
        int oldSize = attr.GetLeftIndent();
        int oldSubIndent = attr.GetLeftSubIndent();
        int newSize = (int) (0.5 + (cmScaleFactor * oldSize));
        int newSubIndent = (int) (0.5 + (cmScaleFactor * oldSubIndent));
        if (newSize <= 0 && oldSize > 0)
            newSize = 1;
        if (newSubIndent <= 0 && oldSubIndent > 0)
            newSubIndent = 1;
        attr.SetLeftIndent(newSize, newSubIndent);
        changes ++;
    }

    if (attr.HasRightIndent())
    {
        int oldSize = attr.GetLeftIndent();
        int newSize = (int) (0.5 + (cmScaleFactor * oldSize));
        if (newSize <= 0 && oldSize > 0)
            newSize = 1;
        attr.SetRightIndent(newSize);
        changes ++;
    }

    return changes;
}

// Scale the dimensions in the buffer according to pixel and other-unit factors.
bool RichTextUtilities::ScaleBuffer(wxRichTextBuffer& buffer, double& pixelToTenthsMMScaleFactor, double& cmScaleFactor)
{
    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();

#ifdef wxHAVE_RICHTEXT2
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetWidth(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetHeight(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetLeft(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetTop(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetRight(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetBottom(), pixelToTenthsMMScaleFactor, cmScaleFactor);

        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetMaxSize().GetWidth(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetMaxSize().GetHeight(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetMinSize().GetWidth(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetMinSize().GetHeight(), pixelToTenthsMMScaleFactor, cmScaleFactor);

        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetMargins().GetLeft(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetMargins().GetTop(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetMargins().GetRight(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetMargins().GetBottom(), pixelToTenthsMMScaleFactor, cmScaleFactor);

        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetPadding().GetLeft(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetPadding().GetTop(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetPadding().GetRight(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(obj->GetAttributes().GetTextBoxAttr().GetPadding().GetBottom(), pixelToTenthsMMScaleFactor, cmScaleFactor);
#endif

        // TODO: borders
        // TODO: objects with specially-encoded attributes

        it.NextObject();
    }
    return true;
}

// Scale the dimensions in the style sheet according to pixel and other-unit factors.
bool RichTextUtilities::ScaleStyleSheet(wxRichTextStyleSheet* sheet, double& pixelToTenthsMMScaleFactor, double& cmScaleFactor, double extraFontScale)
{
    int i;
    for (i = 0; i < (int) sheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = sheet->GetCharacterStyle(i);

        ScaleAttributes(def->GetStyle(), pixelToTenthsMMScaleFactor, cmScaleFactor, extraFontScale);
    }
    
    for (i = 0; i < (int) sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);

        ScaleAttributes(def->GetStyle(), pixelToTenthsMMScaleFactor, cmScaleFactor, extraFontScale);
    }
    
    for (i = 0; i < (int) sheet->GetListStyleCount(); i++)
    {
        wxRichTextListStyleDefinition* def = sheet->GetListStyle(i);

        ScaleAttributes(def->GetStyle(), pixelToTenthsMMScaleFactor, cmScaleFactor, extraFontScale);
        size_t j;
        for (j = 0; j < 10; j++)
        {
            if (def->GetLevelAttributes(j))
                ScaleAttributes(* (def->GetLevelAttributes(j)), pixelToTenthsMMScaleFactor, cmScaleFactor, extraFontScale);
        }
    }

#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < (int) sheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = sheet->GetBoxStyle(i);
        ScaleAttributes(def->GetStyle(), pixelToTenthsMMScaleFactor, cmScaleFactor, extraFontScale);

        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetWidth(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetHeight(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetLeft(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetTop(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetRight(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetBottom(), pixelToTenthsMMScaleFactor, cmScaleFactor);

        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetMaxSize().GetWidth(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetMaxSize().GetHeight(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetMinSize().GetWidth(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetMinSize().GetHeight(), pixelToTenthsMMScaleFactor, cmScaleFactor);

        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetMargins().GetLeft(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetMargins().GetTop(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetMargins().GetRight(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetMargins().GetBottom(), pixelToTenthsMMScaleFactor, cmScaleFactor);

        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetPadding().GetLeft(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetPadding().GetTop(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetPadding().GetRight(), pixelToTenthsMMScaleFactor, cmScaleFactor);
        ScaleDimension(def->GetStyle().GetTextBoxAttr().GetPadding().GetBottom(), pixelToTenthsMMScaleFactor, cmScaleFactor);
    }
#endif
    return true;
}
#endif


// Returns the focus object (or buffer in wxRTC1)
wxRichTextParagraphLayoutBox* RichTextUtilities::GetFocusObject(wxRichTextCtrl* ctrl)
{
#ifdef wxHAVE_RICHTEXT2
    return ctrl->GetFocusObject();
#else
    return & ctrl->GetBuffer();
#endif
}

// THESE TWO FUNCTIONS WILL BE REDUNDANT AFTER FIXING RICHTEXTCTRL.CPP

#ifdef wxHAVE_RICHTEXT2
// Shows the position in a more user friendly way than the default by not assuming that
// showing a tiny amount is OK
void RichTextUtilities::ShowPosition(wxRichTextCtrl* ctrl, long pos)
{
    if (!IsWholeLineVisible(ctrl, pos))
        ctrl->ScrollIntoView(pos-1, WXK_DOWN);
}

// Is the whole line visible on the screen?
bool RichTextUtilities::IsWholeLineVisible(wxRichTextCtrl* ctrl, long pos)
{
    wxRichTextLine* line = ctrl->GetVisibleLineForCaretPosition(pos-1);

    if (!line)
        return false;

    int ppuX, ppuY;
    ctrl->GetScrollPixelsPerUnit(& ppuX, & ppuY);

    int startX, startY;
    ctrl->GetViewStart(& startX, & startY);
    startX = 0;
    startY = startY * ppuY;

    wxRect rect = ctrl->GetScaledRect(line->GetRect());
    wxSize clientSize = ctrl->GetClientSize();

    int topMargin = (int) (0.5 + ctrl->GetBuffer().GetTopMargin() * ctrl->GetScale());
    int bottomMargin = (int) (0.5 + ctrl->GetBuffer().GetBottomMargin() * ctrl->GetScale());

    // The line will actually be positioned offset on the window, so adding the margin will
    // reflect the actual position as drawn (GetScaledRect doesn't take the margin into account).
    rect.y += topMargin;

    return (rect.GetTop() >= (startY + topMargin)) &&
           (rect.GetBottom() <= (startY + clientSize.y - bottomMargin));
#if 0
    return (rect.GetTop() >= (startY + topMargin)) &&
           (rect.GetBottom() <= (startY + clientSize.y - bottomMargin));
#endif
}
#endif

bool RichTextUtilities::Iswhitespace(wxChar ch)
{
    return (ch == wxT('\n') || ch == wxT(' ') || ch == wxT('\t') || ch == (wxChar) 160 ||
        ch == (wxChar) 8201 || ch == (wxChar) 8198 || ch == (wxChar) 8239);
}

// Gets the description before the '|'
wxString RichTextUtilities::GetDescription(wxRichTextStyleDefinition* def)
{
    if (def->GetDescription().Find(wxT('|')) == wxNOT_FOUND)
        return def->GetDescription();
    else
        return def->GetDescription().Before(wxT('|'));
}

// Gets the custom CSS, after the '|'
wxString RichTextUtilities::GetCustomCSS(wxRichTextStyleDefinition* def)
{
    if (def->GetDescription().Find(wxT('|')) == wxNOT_FOUND)
        return wxEmptyString;
    else
        return def->GetDescription().After(wxT('|'));
}

// Find a bookmark in the paragraph
wxString RichTextUtilities::FindBookmark(wxRichTextParagraph* para, bool& isReference)
{
    isReference = false;
#ifdef wxHAVE_RICHTEXT2
    wxString id = para->GetProperties().GetPropertyString(wxT("Id"));
    if (!id.IsEmpty())
        return id;
#endif
    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* child = node->GetData();

        wxString bookmark = wxRichTextSpecialObject::GetBookmark(child);
        if (!bookmark.IsEmpty())
        {
#ifdef wxHAVE_RICHTEXT2
            if (child->GetProperties().GetPropertyString(wxT("object-name")) == wxT("ref"))
                isReference = true;
#endif
            return bookmark;
        }

        node = node->GetNext();
    }

    return wxEmptyString;
}

// Find all bookmarks in the paragraph
wxArrayString RichTextUtilities::FindBookmarks(wxRichTextParagraph* para)
{
    wxArrayString arr;
#ifdef wxHAVE_RICHTEXT2
    wxString id = para->GetProperties().GetPropertyString(wxT("Id"));
    if (!id.IsEmpty())
        arr.Add(id);
#endif

    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* child = node->GetData();

        wxString bookmark = wxRichTextSpecialObject::GetBookmark(child);
        if (!bookmark.IsEmpty())
        {
            arr.Add(bookmark);
        }

        node = node->GetNext();
    }
    return arr;
}

// Find the first bookmark in the buffer
wxString RichTextUtilities::FindFirstBookmark(wxRichTextBuffer& buffer)
{
    wxRichTextIterator it(& buffer);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxArrayString bookmarks = FindBookmarks(it.GetCurrentParagraph());
        if (bookmarks.GetCount() > 0)
            return bookmarks[0];
        it.NextParagraph();
    }
    return wxEmptyString;
}

// Is this bookmark in the paragraph?
bool RichTextUtilities::HasBookmark(wxRichTextParagraph* para, const wxString& bookmark)
{
    wxArrayString arr(FindBookmarks(para));
    return arr.Index(bookmark) != wxNOT_FOUND;
}

// Return the value of the bookmark object (not bookmark within a URL)
// if this object is a bookmark object.
wxString RichTextUtilities::GetBookmarkForBookmarkObject(wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    if (obj && obj->GetProperties().GetPropertyString(wxT("object-name")) == wxT("bookmark"))
    {
        wxRichTextURLParser parser(obj->GetProperties().GetPropertyString(wxT("URL")));
        if (parser.HasBookmark())
        {
            return parser.GetBookmark();
        }
    }
#endif
    return wxEmptyString;
}

// Apply URL to the buffer about to be inserted, if a URL is part of the current
// attributes, to be consistent with what happens when you insert text.
// This is not foolproof, for example with complex formatting, but it may be better than
// nothing.
bool RichTextUtilities::ApplyURLToInsertedBuffer(wxRichTextCtrl* ctrl, wxRichTextParagraphLayoutBox* buffer)
{
    // If there are multiple paragraphs, we really don't want to apply the URL.
    if (buffer->GetChildCount() > 1 || !buffer->GetPartialParagraph())
        return false;

    int changes = 0;
    wxRichTextAttr attr = ctrl->GetDefaultStyleEx();
    if (attr.HasURL())
    {
        bool stop = false;
        wxRichTextObjectList::compatibility_iterator paraNode = buffer->GetChildren().GetFirst();
        while (paraNode && !stop)
        {
            wxRichTextParagraph* para = wxDynamicCast(paraNode->GetData(), wxRichTextParagraph);
            if (para)
            {
                wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
                while (node && !stop)
                {
                    wxRichTextObject* child = node->GetData();
                    // Currently, only do text objects
                    if (child->IsKindOf(CLASSINFO(wxRichTextPlainText)))
                    {
                        if (!child->GetAttributes().HasURL())
                        {
                            if (!child->GetAttributes().HasCharacterStyleName() && attr.HasCharacterStyleName())
                            {
                                wxRichTextCharacterStyleDefinition* def = ctrl->GetStyleSheet()->FindCharacterStyle(attr.GetCharacterStyleName());
                                if (def)
                                {
                                    wxRichTextAttr childAttr = def->GetStyleMergedWithBase(ctrl->GetStyleSheet());
                                    child->GetAttributes() = childAttr;
                                }
                                child->GetAttributes().SetCharacterStyleName(attr.GetCharacterStyleName());
                            }
                            child->GetAttributes().SetURL(attr.GetURL());
                            changes ++;
                        }
                        else if (child->GetAttributes().HasURL() != attr.GetURL())
                        {
                            stop = true;
                            break;
                        }
                    }

                    node = node->GetNext();
                }
            }
            paraNode = paraNode->GetNext();
        }
    }

    return changes > 0;
}

#ifdef wxHAVE_RICHTEXT2
// Actually, this may not be necessary. WriteText seems to do the right thing already.
// But not necessarily in a box, because it may access the wrong box's default style.
void RichTextUtilities::WriteTextApplyingURL(wxRichTextCtrl* ctrl, const wxString& value)
{
#if 1
    wxString valueUnix = value;
#else
    wxString valueUnix = wxTextFile::Translate(value, wxTextFileType_Unix);
#endif

    wxRichTextBuffer buffer;
    wxRichTextParagraph* para = new wxRichTextParagraph;
    para->AppendChild(new wxRichTextPlainText(value));
    buffer.AppendChild(para);
    buffer.SetPartialParagraph(true);
    buffer.UpdateRanges();

    // Ensure we don't break up a bookmark or URL, if possible.
    RichTextUtilities::ApplyURLToInsertedBuffer(ctrl, & buffer);

    ctrl->GetFocusObject()->InsertParagraphsWithUndo(& ctrl->GetBuffer(), ctrl->GetCaretPosition()+1, buffer, ctrl, 0);

    if (!ctrl->IsFrozen())
    {
        wxRichTextDrawingContext context(& ctrl->GetBuffer());
        ctrl->GetBuffer().Defragment(context);
    }

#if wxCHECK_VERSION(2,9,0)
    ctrl->wxRichTextCtrl::SendTextUpdatedEvent(ctrl);
#else
    ctrl->SendTextUpdatedEvent();
#endif
}

/// Merge valid properties with the base properties
bool RichTextUtilities::MergeNonEmptyProperties(wxRichTextProperties& properties, const wxRichTextProperties& properties2)
{
    size_t j;
    for (j = 0; j < properties2.GetCount(); j++)
    {
        const wxVariant& var = properties2[j];

        if (var.IsNull() || (var.IsType(wxT("string")) && var.GetString().IsEmpty()))
        {
        }
        else
        {
            int idx = properties.Find(var.GetName());
            if (idx == wxNOT_FOUND)
                properties.SetProperty(var);
            else
                properties[idx] = var;
        }
    }

    return true;
}

/// Merge the properties in a style definition with inherited properties.
bool RichTextUtilities::MergeStyleProperties(const wxString& styleName, wxClassInfo* styleType, wxRichTextStyleSheet* sheet, wxRichTextProperties& properties)
{
    if (!styleType)
        return false;

    wxList styleDefinitions;

    // First build up a list of base styles
    wxString name = styleName;
    while (!name.IsEmpty())
    {
        wxRichTextStyleDefinition* def = NULL;
        if (styleType == CLASSINFO(wxRichTextParagraphStyleDefinition))
            def = sheet->FindParagraphStyle(name);
        else if (styleType == CLASSINFO(wxRichTextCharacterStyleDefinition))
            def = sheet->FindCharacterStyle(name);
        else if (styleType == CLASSINFO(wxRichTextListStyleDefinition))
            def = sheet->FindListStyle(name);
        else if (styleType == CLASSINFO(wxRichTextBoxStyleDefinition))
            def = sheet->FindBoxStyle(name);
        if (def && !styleDefinitions.Find(def))
        {
            styleDefinitions.Insert((size_t) 0, def);
            name = def->GetBaseStyle();
        }
        else
            break;
    }

    // Now merge
    size_t i;
    for (i = 0; i < styleDefinitions.GetCount(); i++)
    {
        wxRichTextStyleDefinition* def = (wxRichTextStyleDefinition*) styleDefinitions.Item(i)->GetData();
        MergeNonEmptyProperties(properties, def->GetProperties());
    }

    return true;
}

// Get the value of a single property taking into account inheritance
bool RichTextUtilities::MergeStyleProperty(wxVariant& value, const wxString& styleName, const wxString& propertyName, wxClassInfo* styleType, wxRichTextFastStyleSheet* sheet)
{
    wxList styleDefinitions;

    // First build up a list of base styles
    wxString name = styleName;
    while (!name.IsEmpty())
    {
        wxRichTextStyleDefinition* def = NULL;
        if (styleType == CLASSINFO(wxRichTextParagraphStyleDefinition))
            def = sheet->FindParagraphStyle(name);
        else if (styleType == CLASSINFO(wxRichTextCharacterStyleDefinition))
            def = sheet->FindCharacterStyle(name);
        else if (styleType == CLASSINFO(wxRichTextListStyleDefinition))
            def = sheet->FindListStyle(name);
        else if (styleType == CLASSINFO(wxRichTextBoxStyleDefinition))
            def = sheet->FindBoxStyle(name);
        if (def && !styleDefinitions.Find(def))
        {
            styleDefinitions.Append(def);
            name = def->GetBaseStyle();
        }
        else
            break;
    }

    // Now merge
    size_t i;
    for (i = 0; i < styleDefinitions.GetCount(); i++)
    {
        wxRichTextStyleDefinition* def = (wxRichTextStyleDefinition*) styleDefinitions.Item(i)->GetData();
        if (def->GetProperties().HasProperty(propertyName))
        {
            const wxVariant& var(def->GetProperties().GetProperty(propertyName));
            if (!(var.IsNull() || var.GetString().IsEmpty()))
            {
                value = var;
                return true;
            }
        }
    }

    return false;
}

// Do these tags enclose multiple paragraphs?
bool RichTextUtilities::TagsEncloseMultipleParagraphs(wxRichTextField* startTag, wxRichTextField* endTag)
{
    if (!startTag || !endTag)
        return false;

    return startTag->GetParent() != endTag->GetParent();
}

// Fix a buffer that contains references which should point to different HTML files
int RichTextUtilities::FixBufferForChangedHTMLFiles(wxRichTextBuffer& buf, wxGeneralPurposeStringHashMap& hashMap)
{
    int count = 0;
    if (hashMap.empty())
        return count;

    wxRichTextIterator it(& buf, wxRichTextIterator::RECURSE);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();

        if (obj->GetAttributes().HasURL())
        {
            wxString url, rest;
            if (obj->GetAttributes().GetURL().Find(wxT('#')) != wxNOT_FOUND)
            {
                url = obj->GetAttributes().GetURL().BeforeFirst(wxT('#'));
                rest = obj->GetAttributes().GetURL().AfterFirst(wxT('#'));
            }
            else
                url = obj->GetAttributes().GetURL();
            
            wxGeneralPurposeStringHashMap::const_iterator it = hashMap.find(url);
            if (!(it == hashMap.end()))
            {
                url = it->second;
                if (!rest.IsEmpty())
                    url << wxT("#") << rest;
                obj->GetAttributes().SetURL(url);

                count ++;
            }
        }

        if (wxRichTextSpecialObject::IsBufferObject(obj))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            int subChangeCount = FixBufferForChangedHTMLFiles(objBuffer, hashMap);
            if (subChangeCount > 0)
            {
                info.CopyFromBuffer(objBuffer);
                info.CopyTo(specialObject);
                specialObject.Apply(obj);

                count += subChangeCount;
            }
        }

        it.NextObject();
    }

    return count;
}

// Match against only the properties present in both sets of properties
bool RichTextUtilities::PartialPropertyMatch(const wxRichTextProperties& prop1, const wxRichTextProperties& prop2)
{
    size_t i;
    for (i = 0; i < prop1.GetCount(); i++)
    {
        const wxVariant& var1 = prop1.GetProperties()[i];
        int idx = prop2.Find(var1.GetName());
        if (idx != -1)
        {
            const wxVariant& var2 = prop2.GetProperties()[idx];
            if (!(var1 == var2))
                return false;
        }
    }
    return true;
}

// Fix attributes for a text box or table or table cell that accidentally
// has character or paragraph attribute properties - apart from background colour and URL.
void RichTextUtilities::RemoveInvalidBoxAttributes(wxRichTextAttr& attr)
{
    if (attr.GetFlags() != 0)
    {
        wxRichTextAttr attr2;
        attr2.GetTextBoxAttr() = attr.GetTextBoxAttr();
        if (attr.HasURL())
            attr2.SetURL(attr.GetURL());
        if (attr.HasBackgroundColour())
            attr2.SetBackgroundColour(attr.GetBackgroundColour());
        attr = attr2;
    }
}

#endif

#ifdef wxHAVE_RICHTEXT2
// Insert an overall unique bookmark to the start of the buffer
bool RichTextUtilities::InsertUniqueBookmark(wxRichTextBuffer& buffer, const wxString& docBookmark)
{
    // Add a bookmark unique to this document
    if (buffer.GetChildCount() > 0)
    {
        wxRichTextParagraph* p = wxDynamicCast(buffer.GetChild(0), wxRichTextParagraph);
        if (p)
        {
            // Have to insert the bookmark into a cell within the table to avoid
            // bookmarks being orphaned in a separate page in ODT
            wxRichTextTable* table = FindTable(p);
            if (table)
            {
                bool processed = false;
                int row, col;
                for (row = 0; row < table->GetRowCount(); row ++)
                {
                    for (col = 0; col < table->GetColumnCount(); col ++)
                    {
                        wxRichTextCell* cell = table->GetCell(row, col);
                        if (cell && cell->IsShown() && cell->GetChildCount() > 0)
                        {
                            p = wxDynamicCast(cell->GetChild(0), wxRichTextParagraph);
                            processed = true;
                            break;
                        }
                    }
                    if (processed)
                        break;
                }
            }
            wxRichTextBookmarkObjectTemplate::InsertBookmark(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates(), p, docBookmark, p->GetChildCount() > 0 ? p->GetChild(0) : NULL);
            return true;
        }
    }
    return false;
}
#endif

static void AddTextEffect(const wxRichTextAttr& attr, wxArrayString& arr, const wxString& name, long effect)
{
    if (attr.GetTextEffectFlags() & effect)
    {
        wxString str(name);
        if ((attr.GetTextEffects() & effect) == 0)
            // Use a suitable translation e.g "No"
            str = wxString(_("NOATTRIBUTE")) + wxT(" ") + str;
        arr.Add(str);
    }
}

// Describe character attributes, returning an array of descriptions (e.g. Font: Arial)
void RichTextUtilities::DescribeCharacterAttributes(const wxRichTextAttr& attr, wxArrayString& arr, bool includeCharStyle)
{
    wxString s;

    if (attr.HasFontFaceName())
    {
        s = wxT("Font:");
        s << wxT(" ");
        s << attr.GetFontFaceName();
        arr.Add(s);
    }
    if (attr.HasFontSize())
    {
#ifdef wxHAVE_RICHTEXT2
        if (attr.HasFontPixelSize())
            s = wxString::Format(wxT("%dpx"), attr.GetFontSize());
        else
#endif
        {
            s = wxString::Format(wxT("%dpt"), attr.GetFontSize());
        }
        arr.Add(s);

    }
    if (attr.HasFontItalic())
    {
        if (attr.GetFontStyle() == wxFONTSTYLE_SLANT)
            s = wxT("Slant");
        else if (attr.GetFontStyle() == wxFONTSTYLE_ITALIC)
            s = wxT("Italic");
        else if (attr.GetFontStyle() == wxFONTSTYLE_NORMAL)
            s = wxT("Normal style");
        arr.Add(s);
    }
    if (attr.HasFontWeight())
    {
        if (attr.GetFontWeight() == wxFONTWEIGHT_LIGHT)
            s = wxT("Light");
        else if (attr.GetFontWeight() == wxFONTWEIGHT_BOLD)
            s = wxT("Bold");
        else if (attr.GetFontWeight() == wxFONTWEIGHT_NORMAL)
            s = wxT("Normal weight");
        arr.Add(s);
    }
    if (attr.HasFontUnderlined())
    {
        s = wxT("Underlined");
        arr.Add(s);
    }
#if defined(__WXDEBUG__) && defined(wxHAVE_RICHTEXT2)
    if (attr.HasFontEncoding())
    {
        s = wxT("Font encoding");
        arr.Add(s);
    }
    if (attr.HasURL())
    {
        s = wxString(wxT("URL")) + wxT(" ") + attr.GetURL();
        arr.Add(s);
    }
#endif
    if (attr.HasTextColour())
    {
        s = wxT("Text colour:");
        s << wxT(" ");
        s << attr.GetTextColour().GetAsString(wxC2S_HTML_SYNTAX);
        arr.Add(s);
    }
    if (attr.HasBackgroundColour())
    {
        s = wxT("Background colour:");
        s << wxT(" ");
        s << attr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX);
        arr.Add(s);
    }
    if (attr.HasTextEffects())
    {
        AddTextEffect(attr, arr, _("Capitals"), wxTEXT_ATTR_EFFECT_CAPITALS);

        AddTextEffect(attr, arr, _("Small capitals"), wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
        AddTextEffect(attr, arr, _("Strikethrough"), wxTEXT_ATTR_EFFECT_STRIKETHROUGH);
        AddTextEffect(attr, arr, _("Double strikethrough"), wxTEXT_ATTR_EFFECT_DOUBLE_STRIKETHROUGH);
        AddTextEffect(attr, arr, _("Shadow"), wxTEXT_ATTR_EFFECT_SHADOW);
        AddTextEffect(attr, arr, _("Emboss"), wxTEXT_ATTR_EFFECT_EMBOSS);
        AddTextEffect(attr, arr, _("Outline"), wxTEXT_ATTR_EFFECT_OUTLINE);
        AddTextEffect(attr, arr, _("Engrave"), wxTEXT_ATTR_EFFECT_ENGRAVE);
        AddTextEffect(attr, arr, _("Superscript"), wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
        AddTextEffect(attr, arr, _("Subscript"), wxTEXT_ATTR_EFFECT_SUBSCRIPT);
    }
    if (includeCharStyle && attr.HasCharacterStyleName())
    {
        arr.Insert(wxString(wxT("Character style")) + wxT(": ") + attr.GetCharacterStyleName(), 0);
    }
}

// Describe paragraph attributes, returning an array of descriptions (e.g. Font: Arial)
void RichTextUtilities::DescribeParagraphAttributes(const wxRichTextAttr& attr,
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    const wxRichTextAdvancedAttr& advancedAttr,
#endif
    wxArrayString& arr, bool includeParaStyle, bool includeListStyle)
{
    wxString s;

    if (attr.HasAlignment())
    {
        s = wxEmptyString;
        if (attr.GetAlignment() == wxTEXT_ALIGNMENT_LEFT)
            s << _("Left alignment");
        else if (attr.GetAlignment() == wxTEXT_ALIGNMENT_RIGHT)
            s << _("Right alignment");
        else if (attr.GetAlignment() == wxTEXT_ALIGNMENT_CENTRE)
            s << _("Centred");
        else if (attr.GetAlignment() == wxTEXT_ALIGNMENT_JUSTIFIED)
            s << _("Justified");
        else if (attr.GetAlignment() == wxTEXT_ALIGNMENT_DEFAULT)
            s << _("Default alignment");
        arr.Add(s);
    }
    if (attr.HasLeftIndent())
    {
        s = _("Left indent:");
        s << wxT(" ");
        s << wxString::Format(wxT("%d"), attr.GetLeftIndent());
        s << wxT(", ");
        s << _("Left subindent:");
        s << wxT(" ");
        s << wxString::Format(wxT("%d"), attr.GetLeftSubIndent());
        arr.Add(s);
    }
    if (attr.HasRightIndent())
    {
        s = _("Right indent:");
        s << wxT(" ");
        s << wxString::Format(wxT("%d"), attr.GetRightIndent());
        arr.Add(s);
    }
    if (attr.HasParagraphSpacingBefore())
    {
        s = _("Space before:");
        s << wxT(" ");
        s << wxString::Format(wxT("%d"), attr.GetParagraphSpacingBefore());
        arr.Add(s);
    }
    if (attr.HasParagraphSpacingAfter())
    {
        s = _("Space after:");
        s << wxT(" ");
        s << wxString::Format(wxT("%d"), attr.GetParagraphSpacingAfter());
        arr.Add(s);
    }
    if (attr.HasLineSpacing())
    {
        s = _("Line spacing:");
        s << wxT(" ");
        if (attr.GetLineSpacing() == wxTEXT_ATTR_LINE_SPACING_NORMAL)
            s << wxT("Normal");
        else if (attr.GetLineSpacing() == wxTEXT_ATTR_LINE_SPACING_HALF)
            s << wxT("Half");
        else if (attr.GetLineSpacing() == wxTEXT_ATTR_LINE_SPACING_TWICE)
            s << wxT("Twice");
        else
        {
            s << wxString::Format(wxT("%d%%"), int(attr.GetLineSpacing()*10));
        }

        arr.Add(s);
    }
    if (attr.HasPageBreak())
    {
        s = _("Page break");
        arr.Add(s);
    }
#ifdef wxHAVE_RICHTEXT2
    if (attr.GetFlags() & wxTEXT_ATTR_AVOID_PAGE_BREAK_BEFORE)
    {
        s = _("Avoid page break before");
        arr.Add(s);
    }
    if (attr.GetFlags() & wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER)
    {
        s = _("Avoid page break after");
        arr.Add(s);
    }
    if (attr.HasTextEffect(wxTEXT_ATTR_EFFECT_SUPPRESS_HYPHENATION))
    {
        s = _("Suppress hyphenation");
        if ((attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPPRESS_HYPHENATION) == 0)
            s << wxT(" ") << _("disabled");
        arr.Add(s);
    }
#endif
    if (attr.HasOutlineLevel())
    {
        s = _("Level");
        s << wxT(" ");
        s << wxString::Format(wxT("%d"), (int)(attr.GetOutlineLevel()+1));
        arr.Add(s);
    }
    if (attr.HasTabs())
    {
        s = _("Tabs:");
        s << wxT(" ");
        size_t i;
        for (i = 0; i < attr.GetTabs().GetCount(); i++)
        {
            if (i > 0)
                s << wxT(", ");
            s << wxString::Format(wxT("%d"), attr.GetTabs()[i]);
        }
        arr.Add(s);
    }
    if (attr.HasBulletName())
    {
        s = _("Bullet name:");
        s << wxT(" ");
        s << DataUtilities::TextToHTML(attr.GetBulletName());
        arr.Add(s);
    }
    if (attr.HasBulletNumber())
    {
        s = _("Bullet number:");
        s << wxT(" ");
        s << wxString::Format(wxT("%d"), attr.GetBulletNumber());
        arr.Add(s);
    }
    if (attr.HasBulletText())
    {
        s = _("Bullet text:");
        s << wxT(" ");
        s << DataUtilities::TextToHTML(attr.GetBulletText());
        arr.Add(s);
    }
    if (attr.HasBulletStyle())
    {
        s = _("Bullet style:");
        s << wxT(" ");
        wxArrayString styles;
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ARABIC)
            styles.Add(wxT("Arabic"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_LOWER)
            styles.Add(wxT("Lower case"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_LETTERS_UPPER)
            styles.Add(wxT("Upper case"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_UPPER)
            styles.Add(wxT("Upper Roman"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ROMAN_LOWER)
            styles.Add(wxT("Lower Roman"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_SYMBOL)
            styles.Add(wxT("Symbol"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_BITMAP)
            styles.Add(wxT("Bitmap"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_STANDARD)
            styles.Add(wxT("Standard bullet"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_PARENTHESES)
            styles.Add(wxT("Brackets"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_RIGHT_PARENTHESIS)
            styles.Add(wxT("Right bracket"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_PERIOD)
            styles.Add(wxT("Period"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ALIGN_LEFT)
            styles.Add(wxT("Align left"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ALIGN_RIGHT)
            styles.Add(wxT("Align right"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_ALIGN_CENTRE)
            styles.Add(wxT("Align centre"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_OUTLINE)
            styles.Add(wxT("Outline"));
        if (attr.GetBulletStyle() & wxTEXT_ATTR_BULLET_STYLE_CONTINUATION)
            styles.Add(wxT("Continuation"));

        s << DataUtilities::ArrayToString(styles, wxT("/"));

        arr.Add(s);
    }
#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
    if (advancedAttr.HasDropCaps())
    {
        s = _("Drop Caps");
        // TODO: details
        arr.Add(s);
    }
#endif
    if (includeParaStyle && attr.HasParagraphStyleName())
    {
        arr.Insert(wxString(wxT("Paragraph style")) + wxT(": ") + attr.GetParagraphStyleName(), 0);
    }
    if (includeListStyle && attr.HasListStyleName())
    {
        arr.Insert(wxString(wxT("List style")) + wxT(": ") + attr.GetListStyleName(), 0);
    }
}

#ifdef wxHAVE_RICHTEXT2
// Describe box attributes, returning an array of descriptions (e.g. Font: Arial)
void RichTextUtilities::DescribeBoxAttributes(const wxRichTextAttr& attr, wxArrayString& arr, bool includeBoxStyle)
{
    wxString str = wxRichTextTableTemplateManager::GetBoxAttrDescription(attr);
    // TODO: proper description of values
    wxArrayString arr2 = DataUtilities::StringToArray(str, wxT(","));
    DataUtilities::AppendArray(arr, arr2);
    if (includeBoxStyle && attr.GetTextBoxAttr().HasBoxStyleName())
        arr.Insert(wxString(wxT("Box style")) + wxT(": ") + attr.GetTextBoxAttr().GetBoxStyleName(), 0);
}
#endif

// Are the objects' formatting equal? Including whether there are the same number
// of child objects.
bool RichTextUtilities::FormattingEq(wxRichTextObject* obj1, wxRichTextObject* obj2)
{
    if (!(obj1->GetAttributes() == obj2->GetAttributes()))
        return false;
#ifdef wxHAVE_RICHTEXT2
    if (!(obj1->GetProperties() == obj2->GetProperties()))
        return false;
#endif
    if (obj1->GetClassInfo() != obj2->GetClassInfo())
        return false;

    wxRichTextCompositeObject* composite1 = wxDynamicCast(obj1, wxRichTextCompositeObject);
    wxRichTextCompositeObject* composite2 = wxDynamicCast(obj2, wxRichTextCompositeObject);
    if ((composite1 && !composite2) || (!composite1 && composite2))
        return false;

    if (composite1 && composite2)
    {
        if (composite1->GetChildCount() != composite2->GetChildCount())
            return false;
        size_t i;
        for (i = 0; i < composite1->GetChildCount(); i++)
        {
            wxRichTextObject* child1 = composite1->GetChild(i);
            wxRichTextObject* child2 = composite2->GetChild(i);
            if (!FormattingEq(child1, child2))
                return false;
        }
    }
    return true;
}

#define ADD_FLAG(a) arrFlags.Add(a); arrStr.Add(wxT(#a))

// Describe attribute flags
wxString RichTextUtilities::DescribeFlags(const wxRichTextAttr& attr)
{
    wxString str;
    wxArrayString arr;
    wxArrayInt arrFlags;
    wxArrayString arrStr;
    ADD_FLAG(wxTEXT_ATTR_TEXT_COLOUR);
    ADD_FLAG(wxTEXT_ATTR_BACKGROUND_COLOUR);
    ADD_FLAG(wxTEXT_ATTR_FONT_FACE);
#ifdef wxHAVE_RICHTEXT2
    ADD_FLAG(wxTEXT_ATTR_FONT_POINT_SIZE);
    ADD_FLAG(wxTEXT_ATTR_FONT_PIXEL_SIZE);
#endif
    ADD_FLAG(wxTEXT_ATTR_FONT_WEIGHT);
    ADD_FLAG(wxTEXT_ATTR_FONT_UNDERLINE);
#ifdef wxHAVE_RICHTEXT2
    ADD_FLAG(wxTEXT_ATTR_FONT_STRIKETHROUGH);
    ADD_FLAG(wxTEXT_ATTR_FONT_ENCODING);
    ADD_FLAG(wxTEXT_ATTR_FONT_FAMILY);
#endif
    ADD_FLAG(wxTEXT_ATTR_ALIGNMENT);
    ADD_FLAG(wxTEXT_ATTR_LEFT_INDENT);
    ADD_FLAG(wxTEXT_ATTR_RIGHT_INDENT);
    ADD_FLAG(wxTEXT_ATTR_TABS);
    ADD_FLAG(wxTEXT_ATTR_PARA_SPACING_AFTER);
    ADD_FLAG(wxTEXT_ATTR_PARA_SPACING_BEFORE);
    ADD_FLAG(wxTEXT_ATTR_LINE_SPACING);
    ADD_FLAG(wxTEXT_ATTR_CHARACTER_STYLE_NAME);
    ADD_FLAG(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
    ADD_FLAG(wxTEXT_ATTR_LIST_STYLE_NAME);
    ADD_FLAG(wxTEXT_ATTR_BULLET_STYLE);
    ADD_FLAG(wxTEXT_ATTR_BULLET_NUMBER);
    ADD_FLAG(wxTEXT_ATTR_BULLET_TEXT);
    ADD_FLAG(wxTEXT_ATTR_BULLET_NAME);
    ADD_FLAG(wxTEXT_ATTR_URL);
    ADD_FLAG(wxTEXT_ATTR_PAGE_BREAK);
    ADD_FLAG(wxTEXT_ATTR_EFFECTS);
    ADD_FLAG(wxTEXT_ATTR_OUTLINE_LEVEL);
#ifdef wxHAVE_RICHTEXT2
    ADD_FLAG(wxTEXT_ATTR_AVOID_PAGE_BREAK_BEFORE);
    ADD_FLAG(wxTEXT_ATTR_AVOID_PAGE_BREAK_AFTER);
#endif
    size_t i;
    for (i = 0; i < arrFlags.GetCount(); i++)
    {
        if (attr.GetFlags() & arrFlags[i])
            arr.Add(arrStr[i]);
    }

    return DataUtilities::ArrayToString(arr, wxT("|"));
}

// Get the style name from a custom CSS definition
wxString RichTextUtilities::GetStyleNameFromCustomCSS(const wxString& css)
{
    wxString css2(css);
    css2.Replace(wxT("\n"), wxT(" "));
    css2.Replace(wxT("\t"), wxT(" "));
    css2.Replace(wxT("\r"), wxT(" "));

    css2.Trim(false);
    int idx1 = css2.Find(wxT('{'));
    int idx2 = css2.Find(wxT(' '));
    int idx = -1;
    if (idx1 != -1 && idx2 != -1)
        idx = (idx1 < idx2) ? idx1 : idx2;
    else
        if (idx1 == -1)
            idx = idx2;
        else
            idx = idx1;
    if (idx == -1)
        return wxEmptyString;
    else
    {
        wxString name(css2.Left(idx));
        name.Trim();
        return name;
    }
}

// Is cssName a valid CSS name for styleName, as generated by wxRichTextHTMLAdvHandler?
bool RichTextUtilities::IsValidCSSName(const wxString& styleName, const wxString& cssName, const wxString& prefix, wxString& shouldBe)
{
    // Give up if we have wrapped it in a @media directive
    if (cssName == wxT("@media"))
        return true;

    shouldBe = wxString(wxT(".")) + prefix + EnsureValidCSSName(styleName);

    return ((shouldBe == cssName) || ((prefix == wxT("P_")) && (shouldBe == (wxString(wxT("p")) + cssName))));
}

// Strip bad characters out of a CSS name
wxString RichTextUtilities::EnsureValidCSSName(const wxString& styleName)
{
    wxString htmlStyle(styleName);

    htmlStyle.Replace(wxT(" "), wxT("_"));
    htmlStyle.Replace(wxT("+"), wxT("_And_"));
    htmlStyle.Replace(wxT(","), wxT("_COMMA_"));
    htmlStyle.Replace(wxT("."), wxT("_STOP_"));
    htmlStyle.Replace(wxT(";"), wxT("_SEMICOLON_"));
    htmlStyle.Replace(wxT(":"), wxT("_COLON_"));
    htmlStyle.Replace(wxT("#"), wxT("_HASH_"));
    htmlStyle.Replace(wxT("("), wxT("_OPENPAR_"));
    htmlStyle.Replace(wxT(")"), wxT("_CLOSEPAR_"));
    htmlStyle.Replace(wxT("["), wxT("_OPENSQ_"));
    htmlStyle.Replace(wxT("]"), wxT("_CLOSESQ_"));
    htmlStyle.Replace(wxT("{"), wxT("_OPENCURLY_"));
    htmlStyle.Replace(wxT("}"), wxT("_CLOSECURLY_"));
    htmlStyle.Replace(wxT("|"), wxT("_PIPE_"));
    htmlStyle.Replace(wxT("%"), wxT("_PERCENT_"));
    htmlStyle.Replace(wxT("*"), wxT("_STAR_"));
    htmlStyle.Replace(wxT("$"), wxT("_DOLLAR_"));
    htmlStyle.Replace(wxT("&"), wxT("_AMPERSAND_"));
    htmlStyle.Replace(wxT("\""), wxT("_DOUBLEQUOTE_"));
    htmlStyle.Replace(wxT("'"), wxT("_SINGLEQUOTE_"));
    htmlStyle.Replace(wxT("/"), wxT("_SLASH_"));
    htmlStyle.Replace(wxT("\\"), wxT("_BACKSLASH_"));
    htmlStyle.Replace(wxT("@"), wxT("_AT_"));
    htmlStyle.Replace(wxT("~"), wxT("_TILDE_"));
    htmlStyle.Replace(wxT("<"), wxT("_LT_"));
    htmlStyle.Replace(wxT(">"), wxT("_GT_"));
    htmlStyle.Replace(wxT("?"), wxT("_QUERY_"));
    htmlStyle.Replace(wxT("!"), wxT("_EXCLAMATION_"));

    htmlStyle = DataUtilities::RemoveAccents(htmlStyle);

    return htmlStyle;
}

// Update the wxRTC so that scrolling will be accurate (platform-dependent)
void RichTextUtilities::UpdateView(wxRichTextCtrl* ctrl)
{
    if (ctrl)
    {
        ctrl->ForceDelayedLayout();
        ctrl->Update();
#ifdef __WXMAC__
        // Needed for both Linux and Mac OS X (Cocoa).
        // Actually, doesn't work reliably on Linux - can cause the invoking button to freeze
        // until somewhere else is clicked. So don't do this on Linux after all.
        wxSafeYield();
#endif
    }
}

wxString RichTextUtilities::CreateSubParagraphAddress(wxRichTextParagraph* topLevelPara, wxRichTextParagraph* actualPara)
{
    wxString address;
    if (topLevelPara == actualPara)
        return address;

    wxArrayInt arr;
    wxRichTextObject* o = actualPara;
    while (o)
    {
        wxRichTextCompositeObject* p = wxDynamicCast(o->GetParent(), wxRichTextCompositeObject);
        if (!p)
            return wxEmptyString;

        int pos = p->GetChildren().IndexOf(o);
        if (pos == -1)
            return wxEmptyString;

        arr.Insert(pos, 0);

        if (p == topLevelPara)
            break;

        o = p;
    }

    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        if (!address.IsEmpty())
            address << wxT(".");
        address << arr[i];
    }

    return address;
}

wxRichTextParagraph* RichTextUtilities::GetSubParagraphFromAddress(wxRichTextParagraph* topLevelPara, const wxString& address)
{
    if (address.IsEmpty())
        return topLevelPara;
    wxArrayString arrStr(DataUtilities::StringToArray(address, wxT(".")));
    wxRichTextCompositeObject* p = topLevelPara;
    size_t i;
    for (i = 0; i < arrStr.GetCount(); i++)
    {
        int pos = wxAtoi(arrStr[i]);

        if (pos < (int) p->GetChildCount())
        {    
            p = wxDynamicCast(p->GetChild(pos), wxRichTextCompositeObject);
            if (!p)
                return NULL;
        }
        else
            return NULL;
    }
    return wxDynamicCast(p, wxRichTextParagraph);
}

// This checks whether the object is a paragraph, and if not takes the parent; then finds
// the top-level paragraph and makes a sub-paragraph address IF they are different.
wxString RichTextUtilities::CreateSubParagraphAddress(wxRichTextObject* obj)
{
    wxRichTextParagraph* p = wxDynamicCast(obj, wxRichTextParagraph);
    if (!p)
        p = wxDynamicCast(obj->GetParent(), wxRichTextParagraph);
    if (!p)
        return wxEmptyString;

    // Find top-level paragraph
    wxRichTextCompositeObject* c = p;
    wxRichTextParagraph* topLevelPara = NULL;
    while (c)
    {
        if (c->GetClassInfo() == CLASSINFO(wxRichTextParagraph) && c->GetParent() && !c->GetParent()->GetParent())
        {
            topLevelPara = wxDynamicCast(c, wxRichTextParagraph);
            break;
        }
        c = wxDynamicCast(c->GetParent(), wxRichTextCompositeObject);
    }
    if (p && topLevelPara && p != topLevelPara)
        return CreateSubParagraphAddress(topLevelPara, p);
    return wxEmptyString;
}

/// Create a unique address taking into account:
/// address in parent buffer, document id, address of footnote in buffer if within a footnote,
/// and the position of the buffer within a document (e.g. text object in fixed layout page).
/// Intended to be used as a unique object identifier rather than indirection to find an object.
wxString RichTextUtilities::CreateOverallAddress(wxRichTextObject* obj, wxRichTextBuffer& buffer,
    wxRichTextObject* footnoteObj, long docId, int bufferIdx)
{
    wxString address;
#ifdef wxHAVE_RICHTEXT2
    wxRichTextObjectAddress addr(& buffer, obj);
    size_t i;
    for (i = 0; i < addr.GetAddress().GetCount(); i++)
        address << addr.GetAddress()[i] << wxT(".");
    address << docId << wxT(".") << bufferIdx;
    if (footnoteObj)
    {
        wxRichTextObjectAddress addr2(footnoteObj->GetBuffer(), footnoteObj);
        for (i = 0; i < addr2.GetAddress().GetCount(); i++)
            address << wxT(".") << addr2.GetAddress()[i];
    }
#endif
    return address;
}

// Object/buffer equality test
// NB: be sure to ensure all objects are as merged as they can be before
// testing, so should do it right after editing. Otherwise may have different numbers
// of objects but the same content.
bool RichTextUtilities::BufferEq(const wxRichTextObject* obj1, const wxRichTextObject* obj2)
{
    if (!obj1 && !obj2)
        return true;
    else if (!obj1 || !obj2)
        return false;

    if (obj1->GetClassInfo() != obj2->GetClassInfo())
        return false;

    if (!(obj1->GetAttributes() == obj2->GetAttributes()))
    {
#if defined(__WXDEBUG__) && defined(wxHAVE_RICHTEXT2)
        wxArrayString arr1, arr2;

        RichTextUtilities::DescribeCharacterAttributes(obj1->GetAttributes(), arr1, true);
        RichTextUtilities::DescribeParagraphAttributes(obj1->GetAttributes(), wxRichTextAdvancedAttr(), arr1);

        wxString descr1(DataUtilities::ArrayToString(arr1, wxT(";")));

        RichTextUtilities::DescribeCharacterAttributes(obj2->GetAttributes(), arr2, true);
        RichTextUtilities::DescribeParagraphAttributes(obj2->GetAttributes(), wxRichTextAdvancedAttr(), arr2);

        wxString descr2(DataUtilities::ArrayToString(arr2, wxT(";")));

        wxString flags1 = RichTextUtilities::DescribeFlags(obj1->GetAttributes());
        wxString flags2 = RichTextUtilities::DescribeFlags(obj2->GetAttributes());
#endif
        return false;
    }

#ifdef wxHAVE_RICHTEXT2
    if (!(obj1->GetProperties() == obj2->GetProperties()))
        return false;
#endif

    if (obj1->GetRange() != obj2->GetRange())
        return false;

    wxRichTextPlainText* text1 = wxDynamicCast(obj1, wxRichTextPlainText);
    wxRichTextPlainText* text2 = wxDynamicCast(obj2, wxRichTextPlainText);

    if (text1 && text2)
        return (text1->GetText() == text2->GetText());

    wxRichTextImage* image1 = wxDynamicCast(obj1, wxRichTextImage);
    wxRichTextImage* image2 = wxDynamicCast(obj2, wxRichTextImage);

    if (image1 && image2)
    {
#ifdef wxHAVE_RICHTEXT2
        if (image1->GetOriginalImageSize() != image2->GetOriginalImageSize())
            return false;
#endif
        if (!ImageBlockIsEq(image1->GetImageBlock(), image2->GetImageBlock()))
            return false;
    }

#ifdef wxHAVE_RICHTEXT2
    wxRichTextTable* table1 = wxDynamicCast(obj1, wxRichTextTable);
    wxRichTextTable* table2 = wxDynamicCast(obj2, wxRichTextTable);
    if (table1 && table2)
    {
        // Rest of table equality should be handled by composite code below
        if ((table1->GetColumnCount() != table2->GetColumnCount()) || (table1->GetRowCount() != table2->GetRowCount()))
            return false;
    }

    wxRichTextImageField* imageField1 = wxDynamicCast(obj1, wxRichTextImageField);
    wxRichTextImageField* imageField2 = wxDynamicCast(obj2, wxRichTextImageField);
    if (imageField1 && imageField2)
    {
        if (imageField1->GetOriginalImageSize() != imageField2->GetOriginalImageSize())
            return false;
        if (!(imageField1->GetXMLContent() == imageField2->GetXMLContent()))
            return false;
        if (!(imageField1->GetXMLContentTypes() == imageField2->GetXMLContentTypes()))
            return false;
        if (!ImageBlockIsEq(imageField1->GetImageBlock(), imageField2->GetImageBlock()))
            return false;
    }
#endif

    wxRichTextCompositeObject* composite1 = wxDynamicCast(obj1, wxRichTextCompositeObject);
    wxRichTextCompositeObject* composite2 = wxDynamicCast(obj2, wxRichTextCompositeObject);

    if (composite1 && composite2)
    {
        if (composite1->GetChildCount() != composite2->GetChildCount())
            return false;
        size_t i;
        for (i = 0; i < composite1->GetChildCount(); i++)
        {
            if (!BufferEq(composite1->GetChild(i), composite2->GetChild(i)))
                return false;
        }
    }

    return true;
}

// Moves direct character formatting from a paragraph to text spans, to fix ODT imports
// where styles are 'optimised' giving e.g. Normal + Italic.
bool RichTextUtilities::MoveDirectFormattingFromParagraph(wxRichTextParagraph* para,
    wxRichTextFastStyleSheet* fastSheet, wxRichTextBuffer* actualBuffer, wxRichTextParagraphLayoutBox* buffer,
    long accumulatedFlags)
{
    int count = 0;

    // Try to move direct formatting from the paragraph to the text, e.g. Normal + Italic -> Normal (and italic text for all
    // objects). Don't do this if there are any relevant styles already in the text objects,
    // because this would indicate a clash that's hard to sort out (these should override the paragraph formatting).
    if (para->GetAttributes().HasParagraphStyleName() &&
        wxAutomaticStylesHelper::IsAutomaticStyle(para->GetAttributes().GetParagraphStyleName()))
    {
        // To begin with, only undo the direct formatting if the paragraph ONLY has character direct
        // formatting. Later, we'll try to do it when there's also direct paragraph formatting, such
        // as alignment.
        wxRichTextParagraphStyleDefinition* def = fastSheet->FindParagraphStyle(para->GetAttributes().GetParagraphStyleName());
        if (def && !def->GetBaseStyle().IsEmpty() && !wxAutomaticStylesHelper::IsAutomaticStyle(def->GetBaseStyle()))
        {
            long flags = (def->GetStyle().GetFlags() & ~wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
            long paraFlags = (flags & wxTEXT_ATTR_PARAGRAPH);
            long charFlags = (flags & wxTEXT_ATTR_CHARACTER);
            if (charFlags != 0)
            {
                count ++;

                wxRichTextParagraph* paraCopy = NULL;
                if ((accumulatedFlags == -1) || (charFlags & accumulatedFlags) != 0)
                    paraCopy = new wxRichTextParagraph(* para);

                wxAutomaticStylesHelper helper(actualBuffer);
#ifdef wxHAVE_RICHTEXT2
                helper.SetFocusObject(para->GetParentContainer());
#else
                helper.SetFocusObject(actualBuffer);
#endif

                if (paraFlags != 0)
                {
                    // We still have some paragraph attributes left, so make an automatic style.
                    wxRichTextAttr tempAttr(def->GetStyle());
                    tempAttr.SetFlags(paraFlags);
                    wxRichTextAttr paraAttr;
                    paraAttr.Apply(tempAttr);

                    bool createdStyle = false;

                    wxRichTextParagraphStyleDefinition* newDef = helper.FindOrCreateAutoParagraphStyle(paraAttr, def->GetBaseStyle(), createdStyle);
                    if (createdStyle)
                        fastSheet->Refresh();

                    if (newDef)
                    {
                        para->GetAttributes() = paraAttr;
                        para->GetAttributes().SetParagraphStyleName(newDef->GetName());
                    }
                }
                else
                {
                    // We have no attributes left, so we can revert to the base paragraph style.
                    wxRichTextParagraphStyleDefinition* baseDef = fastSheet->FindParagraphStyle(def->GetBaseStyle());
                    if (baseDef)
                    {
                        para->GetAttributes() = baseDef->GetStyle();
                        para->GetAttributes().SetParagraphStyleName(baseDef->GetName());
                    }
                }

                // Let's try to make character attributes into text object attributes
                // instead of an automatic paragraph style.
                // It's important to apply the paragraph style above first,
                // then do SetStyle, because otherwise SetStyle tries to compare with
                // the wrong paragraph attributes.
                wxRichTextAttr tempAttr(def->GetStyle());
                tempAttr.SetFlags(charFlags);
                wxRichTextAttr charAttr;
                charAttr.Apply(tempAttr);
                // Now we have just the character attributes.
                wxASSERT(actualBuffer->GetStyleSheet() != NULL);
                helper.SetStyle(para->GetRange().FromInternal(), charAttr, wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY);

                // SetStyle may have caused automatic styles to be created
                fastSheet->Refresh();

                if (paraCopy)
                {
                    // Apply old character styles again where they need to override the
                    // previously applied paragraph attributes. Use the original paragraph with the original
                    // styles and objects.
                    buffer->UpdateRanges();

                    wxRichTextObjectList::compatibility_iterator childNode = paraCopy->GetChildren().GetFirst();
                    while (childNode)
                    {
                        wxRichTextObject* obj = childNode->GetData();
                        if (obj->GetAttributes().GetFlags() & charAttr.GetFlags())
                        {
                            wxRichTextAttr tempAttr2(obj->GetAttributes());
                            tempAttr2.SetFlags((tempAttr2.GetFlags() & wxTEXT_ATTR_CHARACTER) & ~(wxTEXT_ATTR_URL|wxTEXT_ATTR_CHARACTER_STYLE_NAME));
                            wxRichTextAttr charAttr2;
                            charAttr2.Apply(tempAttr2);

#ifdef wxHAVE_RICHTEXT2
                            helper.SetFocusObject(para->GetParentContainer());
#else
                            helper.SetFocusObject(actualBuffer);
#endif
                            helper.SetStyle(obj->GetRange().FromInternal(), charAttr2, wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY);

                            // SetStyle may have caused automatic styles to be created
                            fastSheet->Refresh();
                        }
                        childNode = childNode->GetNext();
                    }

                    wxASSERT(paraCopy->GetParent() == NULL);

                    delete paraCopy;
                }
            }
        }
    }

    return count > 0;
}

size_t RichTextUtilities::GetStyleCount(wxRichTextStyleSheet* sheet, StyleType type)
{
    if (type == Style_Paragraph)
        return sheet->GetParagraphStyleCount();
    else if (type == Style_Character)
        return sheet->GetCharacterStyleCount();
    else if (type == Style_List)
        return sheet->GetListStyleCount();
#ifdef wxHAVE_RICHTEXT2
    else if (type == Style_Box)
        return sheet->GetBoxStyleCount();
#endif
    return 0;
}

wxRichTextStyleDefinition* RichTextUtilities::GetStyle(wxRichTextStyleSheet* sheet, StyleType type, size_t i)
{
    if (type == Style_Paragraph)
        return sheet->GetParagraphStyle(i);
    else if (type == Style_Character)
        return sheet->GetCharacterStyle(i);
    else if (type == Style_List)
        return sheet->GetListStyle(i);
#ifdef wxHAVE_RICHTEXT2
    else if (type == Style_Box)
        return sheet->GetBoxStyle(i);
#endif
    return NULL;
}

#ifdef wxHAVE_RICHTEXT2
// Get all the paragraph layout boxes in the buffer (including the top-level),
// but excluding footnotes.
bool RichTextUtilities::GetParagraphLayoutBoxes(wxRichTextCompositeObject* parent, wxRichTextObjectPtrArray& arr)
{
    if (parent->IsKindOf(CLASSINFO(wxRichTextParagraphLayoutBox)))
        arr.Add((wxRichTextParagraphLayoutBox*) parent);

    size_t i;
    for (i = 0; i < parent->GetChildCount(); i++)
    {
        wxRichTextCompositeObject* childComposite = wxDynamicCast(parent->GetChild(i), wxRichTextCompositeObject);
        if (childComposite)
            GetParagraphLayoutBoxes(childComposite, arr);
    }

    return true;
}
#endif

// Fix case-insensitive links so they point to the correct bookmarks.
int RichTextUtilities::FixCaseInsensitiveLinks(wxRichTextBuffer& buffer)
{
    int count = 0;
    wxArrayString bookmarks;

    FixCaseInsensitiveLinksGetBookmarks(buffer, bookmarks);
    count = FixCaseInsensitiveLinksHelper(buffer, bookmarks);

    return count;
}

int RichTextUtilities::FixCaseInsensitiveLinksHelper(wxRichTextBuffer& buffer, const wxArrayString& bookmarks)
{
    int count = 0;

    wxRichTextIterator it((wxRichTextBuffer*) & buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();

        if (wxRichTextSpecialObject::IsBufferObject(obj))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            int subCount = FixCaseInsensitiveLinksHelper(objBuffer, bookmarks);
            if (subCount > 0)
            {
                info.CopyFromBuffer(objBuffer);
                info.CopyTo(specialObject);
                specialObject.Apply(obj);

                count += subCount;
            }
        }
        else
        {
            wxString url = wxRichTextSpecialObject::GetActualURL(obj);
            if (!url.IsEmpty())
            {
                wxRichTextURLParser urlObj(url);
                if (urlObj.HasURL())
                {
                    wxString bookmark = urlObj.GetURL();
                    if (bookmark.Length() > 0 && bookmark[0] == wxT('#'))
                    {
                        bookmark = bookmark.Mid(1);
                        if (!bookmark.IsEmpty() && (bookmarks.Index(bookmark) == wxNOT_FOUND))
                        {
                            int idx = DataUtilities::FindCaseInsensitive(bookmarks, bookmark);
                            if (idx != -1 && bookmarks[idx] != bookmark)
                            {
                                // Our link is a different case, so change it to the real one.
                                urlObj.SetURL(wxString(wxT("#")) + bookmarks[idx]);
                                wxRichTextSpecialObject::SetActualURL(obj, urlObj.CreateContainerURL());

                                count ++;
                            }
                        }
                    }
                }
            }
        }

        it.NextObject();
    }

    return count;
}

void RichTextUtilities::FixCaseInsensitiveLinksGetBookmarks(wxRichTextBuffer& buffer, wxArrayString& bookmarks)
{
    wxRichTextIterator it((wxRichTextBuffer*) & buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();

        if (wxRichTextSpecialObject::IsBufferObject(obj))
        {
            // Recurse into other objects that contain a buffer of further content
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            FixCaseInsensitiveLinksGetBookmarks(objBuffer, bookmarks);
        }
        else
        {
#ifdef wxHAVE_RICHTEXT2
            if (obj->GetProperties().HasProperty(wxT("Id")))
            {
                wxString propId = obj->GetProperties().GetPropertyString(wxT("Id"));
                if (!propId.IsEmpty() && bookmarks.Index(propId) == wxNOT_FOUND)
                    bookmarks.Add(propId);
            }
#endif
            wxString url = wxRichTextSpecialObject::GetActualURL(obj);
            if (!url.IsEmpty())
            {
                wxRichTextURLParser urlObj(url);
                if (urlObj.HasBookmark())
                {
                    wxString bookmark = urlObj.GetBookmark();
                    if (!bookmark.IsEmpty() && bookmarks.Index(bookmark) == wxNOT_FOUND)
                        bookmarks.Add(bookmark);
                }
            }
        }

        it.NextObject();
    }
}

#ifdef wxHAVE_RICHTEXT2

/// Can we paste from the clipboard?
bool RichTextUtilities::CanPasteFromClipboard(int flags)
{
    bool canPaste = false;
#if wxUSE_CLIPBOARD && wxUSE_DATAOBJ
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (((flags & Paste_Text) && wxTheClipboard->IsSupported(wxDF_TEXT))
#if wxUSE_UNICODE
            || ((flags & Paste_Text) && wxTheClipboard->IsSupported(wxDF_UNICODETEXT))
#endif
            || ((flags & Paste_Text) && wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferDataObject::GetRichTextBufferFormatId())))
#ifdef wxHAVE_RICHTEXT2
            || ((flags & Paste_Text) && wxTheClipboard->IsSupported(wxDataFormat(wxOldRichTextBufferDataObject::GetOldRichTextBufferFormatId())))
            || ((flags & Paste_Text) && wxTheClipboard->IsSupported(wxDataFormat(wxEmbeddedODTDataObject::GetODTDataFormatId())))
            || ((flags & Paste_Text) && wxTheClipboard->IsSupported(wxDataFormat(wxMathMLDataObject::GetMathMLFormatId())))
            || ((flags & Paste_Bitmap) && wxTheClipboard->IsSupported(wxDataFormat(wxPNGDataObject::GetPNGFormatId())))
#endif
            || ((flags & Paste_Bitmap) && wxTheClipboard->IsSupported(wxDF_BITMAP))
            || ((flags & Paste_Text) && wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferBinaryDataObject::GetRichTextBufferFormatId())))

            )
        {
            canPaste = true;
        }
        wxTheClipboard->Close();
    }
#endif
    return canPaste;
}

/// Paste from the clipboard into a buffer and style sheet, if possible.
bool RichTextUtilities::PasteFromClipboard(wxRichTextBuffer& buffer, wxRichTextStyleSheet& styleSheet, int flags)
{
#if wxUSE_CLIPBOARD && wxUSE_DATAOBJ
    if (CanPasteFromClipboard())
    {
        if (wxTheClipboard->Open())
        {
            bool success = false;

            // Binary data - quicker and includes the style sheet
            if ((flags & Paste_Text) && wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferBinaryDataObject::GetRichTextBufferFormatId())))
            {
                wxRichTextBufferBinaryDataObject data;
                wxTheClipboard->GetData(data);
                wxRichTextBuffer* richTextBuffer = data.GetRichTextBuffer();
                if (richTextBuffer)
                {
#ifdef wxHAVE_RICHTEXT2
                    RichTextUtilities::MakeTagIdsUnique(* richTextBuffer);
#endif

                    buffer.wxRichTextParagraphLayoutBox::Copy(* richTextBuffer);
                    if (richTextBuffer->GetStyleSheet())
                    {
                        styleSheet = *(richTextBuffer->GetStyleSheet());
                        delete richTextBuffer->GetStyleSheet();
                        richTextBuffer->SetStyleSheet(NULL);
                    }

                    delete richTextBuffer;

                    success = true;
                }
            }
            
            if ((flags & Paste_Text) && !success &&
                     (wxTheClipboard->IsSupported(wxDataFormat(wxRichTextBufferDataObject::GetRichTextBufferFormatId()))
#ifdef wxHAVE_RICHTEXT2
                     || wxTheClipboard->IsSupported(wxDataFormat(wxOldRichTextBufferDataObject::GetOldRichTextBufferFormatId()))
#endif
                ))
            {
                wxRichTextBufferDataObject* dataPtr = NULL;
                wxRichTextBufferDataObject data;
#ifdef wxHAVE_RICHTEXT2
                wxOldRichTextBufferDataObject oldData;
                if (wxTheClipboard->IsSupported(wxDataFormat(wxOldRichTextBufferDataObject::GetOldRichTextBufferFormatId())))
                    dataPtr = & oldData;
                else
#endif
                {
                    dataPtr = & data;
                }

                wxTheClipboard->GetData(* dataPtr);
                wxRichTextBuffer* richTextBuffer = dataPtr->GetRichTextBuffer();
                if (richTextBuffer)
                {
#ifdef wxHAVE_RICHTEXT2
                    RichTextUtilities::MakeTagIdsUnique(* richTextBuffer);
#endif

                    buffer.wxRichTextParagraphLayoutBox::Copy(* richTextBuffer);
                    if (richTextBuffer->GetStyleSheet())
                    {
                        styleSheet = *(richTextBuffer->GetStyleSheet());
                        delete richTextBuffer->GetStyleSheet();
                        richTextBuffer->SetStyleSheet(NULL);
                    }

                    delete richTextBuffer;

                    success = true;
                }
            }
#ifdef wxHAVE_RICHTEXT2
            if ((flags & Paste_Text) && !success &&
                     wxTheClipboard->IsSupported(wxDataFormat(wxEmbeddedODTDataObject::GetODTDataFormatId())) &&
                     wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object")))
            {
                wxEmbeddedODTDataObject data;
                wxTheClipboard->GetData(data);

                if (data.GetODTData().IsOk())
                {
                    wxString mimeType = data.GetODTData().GetMimeType();
                    mimeType.Trim(true); mimeType.Trim(false);

                    if (mimeType == wxT("application/vnd.oasis.opendocument.formula"))
                    {
                        wxString text = data.GetODTData().GetContentXML();

                        // Make a new drawing object
                        wxRichTextDrawingInfo drawingInfo;
                        drawingInfo.m_mathMLContent =  text;
                        drawingInfo.m_tag = wxT("math");

                        wxRichTextCtrlEx::PasteAdditionalDrawingObjectFormats(drawingInfo);

                        wxRichTextImageField* newObj = new wxRichTextImageField;
                        newObj->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
                        newObj->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));
                        drawingInfo.CopyTo(newObj);

                        wxRichTextParagraph* para = new wxRichTextParagraph;
                        para->GetAttributes().SetParagraphStyleName(wxT("Normal"));
                        para->AppendChild(newObj);

                        buffer.AppendChild(para);

                        success = true;
                    }
                    else if (mimeType == wxT("application/vnd.oasis.opendocument.text"))
                    {
                        wxString errorMsg;
                        //PasteFromODT(pos, data.GetODTData(), errorMsg);

                        wxRichTextBuffer tempBuffer;
                        if (wxRichTextCtrlEx::ODTToBuffer(data.GetODTData(), tempBuffer, styleSheet, errorMsg))
                        {
                            if (tempBuffer.GetStyleSheet() && (tempBuffer.GetStyleSheet() != & styleSheet))
                            {
                                styleSheet = *(tempBuffer.GetStyleSheet());
                                delete tempBuffer.GetStyleSheet();
                                tempBuffer.SetStyleSheet(NULL);
                            }
                            buffer.wxRichTextParagraphLayoutBox::Copy(tempBuffer);

                            success = true;
                        }
                    }
                }
            }
            
            if ((flags & Paste_Text) && !success && wxTheClipboard->IsSupported(wxDataFormat(wxMathMLDataObject::GetMathMLFormatId())) &&
                     wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object")))
            {
                wxMathMLDataObject data;
                wxTheClipboard->GetData(data);

                if (!data.GetMathML().IsEmpty())
                {
                    wxString text = data.GetMathML();

                    // Make a new drawing object
                    wxRichTextDrawingInfo drawingInfo;
                    drawingInfo.m_mathMLContent =  text;
                    drawingInfo.m_tag = wxT("math");

                    wxRichTextCtrlEx::PasteAdditionalDrawingObjectFormats(drawingInfo);

                    wxRichTextImageField* newObj = new wxRichTextImageField;
                    newObj->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
                    newObj->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));
                    drawingInfo.CopyTo(newObj);

                    wxRichTextParagraph* para = new wxRichTextParagraph;
                    para->GetAttributes().SetParagraphStyleName(wxT("Normal"));
                    para->AppendChild(newObj);

                    buffer.AppendChild(para);
                    buffer.SetPartialParagraph(true);

                    success = true;
                }
            }

#if wxUSE_NATIVE_CLIPBOARD
            if ((flags & Paste_Text) && !success &&
                     wxTheClipboard->IsSupported(wxDataFormat(wxNativeDataObject::GetNativeFormatId())))
            {
                wxNativeDataObject dataObject;
                wxTheClipboard->GetData(dataObject);
                if (dataObject.IsMicrosoftWord())
                {
                    wxMemoryInputStream memStream(dataObject.GetNativeData(), dataObject.GetNativeDataSize());
                    wxString errorMsg;
                    success = wxRichTextCtrlEx::DOCXToBuffer(memStream, buffer, styleSheet, errorMsg);
                }
            }
#endif

#if wxUSE_HTML_CLIPBOARD
            if ((flags & Paste_Text) && !success &&
                     wxTheClipboard->IsSupported(wxDataFormat(wxDF_HTML)))
            {
                HTMLDataObject data;

#ifdef __WXMSW__
                // Get whole HTML text, not just the fragment.
                // Function added by JACS on Windows only (currently)
                data.SetProvision(HTMLDataObject::HTML);
#endif
                wxTheClipboard->GetData(data);

                wxString errorMsg;
                buffer.SetStyleSheet(& styleSheet);
                success = wxRichTextCtrlEx::HTMLToBuffer(data, buffer, styleSheet, errorMsg);
            }
#endif
#endif
#ifdef wxHAVE_RICHTEXT2
            if ((flags & Paste_Text) && !success && wxTheClipboard->IsSupported(wxDataFormat(wxSVGDataObject::GetSVGFormatId())) &&
                     wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object")))
            {
                wxSVGDataObject data;
                wxTheClipboard->GetData(data);

                if (!data.GetSVG().IsEmpty())
                {
                    wxString text = data.GetSVG();

                    // Make a new drawing object
                    wxRichTextDrawingInfo drawingInfo;
                    drawingInfo.m_svgContent =  text;
                    drawingInfo.m_tag = wxT("drawing");

                    wxRichTextCtrlEx::PasteAdditionalDrawingObjectFormats(drawingInfo);

                    wxRichTextImageField* newObj = new wxRichTextImageField;
                    newObj->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
                    newObj->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));
                    drawingInfo.CopyTo(newObj);

                    wxRichTextParagraph* para = new wxRichTextParagraph;
                    para->GetAttributes().SetParagraphStyleName(wxT("Normal"));
                    para->AppendChild(newObj);

                    buffer.AppendChild(para);
                    buffer.SetPartialParagraph(true);

                    success = true;
                }
            }
#endif
            if ((flags & Paste_Text) && !success && (wxTheClipboard->IsSupported(wxDF_TEXT) || wxTheClipboard->IsSupported(wxDF_UNICODETEXT)))
            {
                wxTextDataObject data;
                wxTheClipboard->GetData(data);
                wxString text(data.GetText());
                if (text.Length() > 0)
                {
#ifdef __WXMSW__
                    wxString text2;
                    text2.Alloc(text.Length()+1);
                    size_t i;
                    for (i = 0; i < text.Length(); i++)
                    {
                        wxChar ch = text[i];
                        if (ch != wxT('\r'))
                            text2 += ch;
                    }
#else
                    wxString text2 = text;
#endif
#if defined(wxHAVE_RICHTEXT2)
                    if ((text2.Find(wxT("<mathml ")) == 0 || text2.Find(wxT("<mml:mathml ")) == 0) && wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(wxT("drawing-object")))
                    {
                        // Make a new drawing object
                        wxRichTextDrawingInfo drawingInfo;
                        drawingInfo.m_mathMLContent =  text;
                        drawingInfo.m_tag = wxT("math");

                        wxRichTextCtrlEx::PasteAdditionalDrawingObjectFormats(drawingInfo);

                        wxRichTextImageField* newObj = new wxRichTextImageField;
                        newObj->GetProperties().SetProperty(wxT("object-name"), wxT("drawing-object"));
                        newObj->GetProperties().SetProperty(wxT("FieldType"), wxT("drawing-object"));
                        drawingInfo.CopyTo(newObj);

                        wxRichTextParagraph* para = new wxRichTextParagraph;
                        para->GetAttributes().SetParagraphStyleName(wxT("Normal"));
                        para->AppendChild(newObj);

                        buffer.AppendChild(para);
                        buffer.SetPartialParagraph(true);
                        
                        success = true;
                    }
                    else
#endif
                    {
                        if (text2.Find(wxT('\n')) != wxNOT_FOUND)
                        {
                            wxArrayString lines(DataUtilities::SplitString(text2, wxT("\n")));
                            size_t i;
                            for (i = 0; i < lines.GetCount(); i++)
                            {
                                if (lines.IsEmpty() && int(i) == int(lines.GetCount()) - 1)
                                {
                                    // Don't add last empty line
                                }
                                else
                                {
                                    wxRichTextParagraph* para = new wxRichTextParagraph(lines[i]);
                                    para->GetAttributes().SetParagraphStyleName(wxT("Normal"));
                                    buffer.AppendChild(para);

                                    // If there was no final newline, then it's a partial paragraph
                                    if (int(i) == int(lines.GetCount()) - 1)
                                        buffer.SetPartialParagraph(true);
                                }
                            }
                        }
                        else
                        {
                            wxRichTextParagraph* para = new wxRichTextParagraph(text2);
                            para->GetAttributes().SetParagraphStyleName(wxT("Normal"));
                            buffer.AppendChild(para);
                            buffer.SetPartialParagraph(true);
                        }
                    
                        success = true;
                    }
                }
            }
#ifdef wxHAVE_RICHTEXT2
            if ((flags & Paste_Bitmap) && !success && wxTheClipboard->IsSupported(wxDataFormat(wxPNGDataObject::GetPNGFormatId())))
            {
                wxPNGDataObject data;
                wxTheClipboard->GetData(data);
                if (data.GetImageBlock().IsOk())
                {
                    wxRichTextParagraph* para = new wxRichTextParagraph;
                    para->GetAttributes().SetParagraphStyleName(wxT("Normal"));
                    para->AppendChild(new wxRichTextImage(data.GetImageBlock()));
                    buffer.AppendChild(para);
                    buffer.SetPartialParagraph(true);

                    success = true;
                }
            }
#endif
            if ((flags & Paste_Bitmap) && !success && wxTheClipboard->IsSupported(wxDF_BITMAP))
            {
                wxBitmapDataObject data;
                wxTheClipboard->GetData(data);
                wxBitmap bitmap(data.GetBitmap());
                if (bitmap.IsOk())
                {
                    wxImage image(bitmap.ConvertToImage());

                    wxSize sz = wxRichTextEditorContainerWindow::DoGetInsertedPictureSize(image, NULL);

                    int maxWidth = sz.x;

                    if (image.GetWidth() > maxWidth)
                    {
                        double imageWidth = (double) image.GetWidth();
                        double imageHeight = (double) image.GetHeight();

                        double scale = ((double) maxWidth)/imageWidth;
                        int newWidth = maxWidth;
                        int newHeight = (int) (scale * imageHeight);
                        image.Rescale(newWidth, newHeight, wxIMAGE_QUALITY_HIGH);
                    }

                    wxRichTextImageBlock imageBlock;

                    int bitmapType = wxRichTextCtrlEx::GetPreferredBitmapType();
                    if (bitmapType == wxBITMAP_TYPE_ANY)
                        bitmapType = wxBITMAP_TYPE_PNG;

                    if (image.Ok() && imageBlock.MakeImageBlock(image, (wxBitmapType) bitmapType))
                    {
                        wxRichTextParagraph* para = new wxRichTextParagraph;
                        para->GetAttributes().SetParagraphStyleName(wxT("Normal"));
                        para->AppendChild(new wxRichTextImage(imageBlock));
                        buffer.AppendChild(para);
                        buffer.SetPartialParagraph(true);
                        
                        success = true;
                    }
                }
            }
        }
        wxTheClipboard->Close();
    }
#else
    return false;
#endif
    return buffer.GetChildCount() > 0;
}

/// Sets the first paragraph in the buffer to the current paragraph style if the paragraph is non-empty.
/// pos is caret position.
bool RichTextUtilities::CheckAndSetFirstParagraphStyleToCurrentParagraphStyle(wxRichTextBuffer& buffer, wxRichTextCtrl* ctrl, int pos)
{
    wxRichTextParagraph* currentPara = RichTextUtilities::GetParagraphAtPositionSafe(ctrl, pos, true);
    if (currentPara && currentPara->GetAttributes().HasParagraphStyleName())
    {
        wxString currentParaStyle = currentPara->GetAttributes().GetParagraphStyleName();

        wxRichTextIterator it(& buffer, wxRichTextIterator::NORECURSE);
        it.FirstParagraph();
        if (it.HasParagraph())
        {
            wxRichTextParagraph* para = it.GetCurrentParagraph();
            if ((para->GetRange().GetLength() > 1) && (currentPara->GetRange().GetStart() != (pos+1)))
            {
                para->GetAttributes().SetParagraphStyleName(currentParaStyle);

                return true;
            }
        }
    }
    return false;
}

/// Replace the specified text with the given text, without undo
bool RichTextUtilities::Replace(wxRichTextParagraphLayoutBox* container, const wxRichTextRange& range, const wxString& text)
{
    if (range.GetLength() > 0)
    {
        container->DeleteRange(range);
        container->UpdateRanges();
    }

    if (!text.IsEmpty())
    {
        wxRichTextParagraphLayoutBox content;
        content.AddParagraphs(text, NULL);

        if (!text.empty() && text.Last() != wxT('\n'))
            content.SetPartialParagraph(true);

        container->InsertFragment(range.GetStart(), content);
    }

    return true;
}

// Create a string from the address
wxString RichTextUtilities::CreateStringFromAddress(const wxRichTextObjectAddress& address)
{
    wxString str;
    size_t i;
    for (i = 0; i < address.GetAddress().GetCount(); i++)
    {
        if (!str.IsEmpty())
            str << wxT(".");
        str << address.GetAddress()[i];
    }
    return str;
}

// Create an address from the string
wxRichTextObjectAddress RichTextUtilities::CreateAddressFromString(const wxString& strAddress)
{
    wxArrayInt arr;
    wxArrayString arrStr(DataUtilities::StringToArray(strAddress, wxT(".")));
    size_t i;
    for (i = 0; i < arrStr.GetCount(); i++)
        arr.Add(wxAtoi(arrStr[i]));
    wxRichTextObjectAddress address;
    address.SetAddress(arr);
    return address;
}

// Find the leaf object for a context menu event
wxRichTextObject* RichTextUtilities::FindLeafObjectForContextMenuEvent(wxRichTextCtrl* ctrl, const wxPoint& pt)
{
    wxClientDC dc(ctrl);
    ctrl->PrepareDC(dc);
    dc.SetFont(ctrl->GetFont());

    long position = 0;
    wxRichTextObject* hitObj = NULL;
    wxRichTextObject* contextObj = NULL;
    if (pt != wxDefaultPosition)
    {
        wxPoint logicalPt = ctrl->GetLogicalPoint(ctrl->ScreenToClient(pt));
        wxRichTextDrawingContext context(& ctrl->GetBuffer());
        int hit = ctrl->GetBuffer().HitTest(dc, context, ctrl->GetUnscaledPoint(logicalPt), position, & hitObj, & contextObj);

        return hitObj;
    }
    else
    {
        // Invoked from the keyboard, so don't set the caret position and don't use the event
        // position
        hitObj = ctrl->GetFocusObject()->GetLeafObjectAtPosition(ctrl->GetCaretPosition()+1);

        return hitObj;
    }

    return NULL;
}
#endif
    // wxHAVE_RICHTEXT2

// wxRichTextIterator

void wxRichTextIterator::Init()
{
    m_buffer = NULL;
    m_currentObject = NULL;
    m_nextObject = NULL;
    m_initialState = true;
    m_flags = 0;
}

bool wxRichTextIterator::Reset(int flags)
{
    if (!m_buffer)
        return false;

    return Reset(m_buffer, flags);
}

bool wxRichTextIterator::Reset(wxRichTextParagraphLayoutBox* buffer, int flags)
{
    m_flags = flags;
    m_currentObject = NULL;
    m_nextObject = NULL;
    m_initialState = true;

    m_buffer = buffer;
    if (!m_buffer)
        return false;

    return true;
}

bool wxRichTextIterator::FirstObject(wxRichTextObject* firstObj)
{
    m_initialState = false;
    if (firstObj)
        m_currentObject = firstObj;
    else
        m_currentObject = FindNextLeafObject(m_buffer);
    if (m_currentObject)
        m_nextObject = FindNextLeafObject(m_currentObject);
    else
        m_nextObject = NULL;
    return (m_currentObject != NULL);
}

bool wxRichTextIterator::NextObject()
{
    // Must call FirstObject first
    wxASSERT(!m_initialState);

    if (m_nextObject)
    {
        m_currentObject = m_nextObject;
        m_nextObject = FindNextLeafObject(m_currentObject);
    }
    else
        m_currentObject = NULL;
    return m_currentObject != NULL;
}

bool wxRichTextIterator::FirstParagraph()
{
    m_initialState = false;
    m_currentObject = FindNextParagraphObject(m_buffer);
    if (m_currentObject)
        m_nextObject = FindNextParagraphObject(m_currentObject);
    else
        m_nextObject = NULL;
    return (m_currentObject != NULL);
}

bool wxRichTextIterator::NextParagraph()
{
    // Must call FirstParagraph first
    wxASSERT(!m_initialState);

    if (m_nextObject)
    {
        m_currentObject = m_nextObject;
        m_nextObject = FindNextParagraphObject(m_currentObject);
    }
    else
        m_currentObject = NULL;
    return (m_currentObject != NULL);
}

// Find focusable containers
bool wxRichTextIterator::FirstContainer()
{
    m_initialState = false;
    m_currentObject = m_buffer;
    if (m_currentObject)
        m_nextObject = FindNextContainerObject(m_currentObject);
    else
        m_nextObject = NULL;
    return (m_currentObject != NULL);
}

bool wxRichTextIterator::NextContainer()
{
    // Must call FirstParagraph first
    wxASSERT(!m_initialState);

    if (m_nextObject)
    {
        m_currentObject = m_nextObject;
        m_nextObject = FindNextContainerObject(m_currentObject);
    }
    else
        m_currentObject = NULL;
    return (m_currentObject != NULL);
}

wxRichTextObject* wxRichTextIterator::FindFirstChild(wxRichTextObject* obj) const
{
    wxRichTextCompositeObject* composite = wxDynamicCast(obj, wxRichTextCompositeObject);
    if (composite && composite->GetChildren().GetCount() > 0)
        return composite->GetChildren().Item(0)->GetData();
    else
        return NULL;
}

wxRichTextObject* wxRichTextIterator::FindNextSibling(wxRichTextObject* obj) const
{
    wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
    if (parent)
    {
        wxRichTextObjectList::compatibility_iterator node = parent->GetChildren().Find(obj);
        if (node && node->GetNext())
            return node->GetNext()->GetData();
    }
    return NULL;
}

wxRichTextObject* wxRichTextIterator::FindPreviousSibling(wxRichTextObject* obj) const
{
    wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
    if (parent)
    {
        wxRichTextObjectList::compatibility_iterator node = parent->GetChildren().Find(obj);
        if (node && node->GetPrevious())
            return node->GetPrevious()->GetData();
    }
    return NULL;
}

wxRichTextObject* wxRichTextIterator::FindNextObject(wxRichTextObject* obj) const
{
    /* To find the next object:
     * - find first child
     * - if none, find next sibling
     * - if none, go to parent, find next sibling
     */
    wxRichTextObject* next = NULL;

#if defined(wxHAVE_RICHTEXT2)
    // Don't recurse if we didn't specify it and this object is a non-buffer, top-level object
    if (HasFlag(RECURSE) || !((obj != m_buffer) && obj->IsTopLevel()))
    {
        next = FindFirstChild(obj);
    }
#else
    next = FindFirstChild(obj);
#endif

    if (!next)
    {
        wxRichTextObject* obj1 = obj;
        // Limit the hierarchy to the subtree passed to the constructor
        while (obj1 && !next)
        {
            if (obj1 == m_buffer)
                return NULL;

            next = FindNextSibling(obj1);
            obj1 = obj1->GetParent();
        }
    }
    return next;
}

wxRichTextObject* wxRichTextIterator::FindNextLeafObject(wxRichTextObject* obj) const
{
    wxRichTextObject* obj1 = FindNextObject(obj);
    if (HasFlag(INCLUDEPARAGRAPHS))
    {
        if (obj1 && obj1->GetParent())
            return obj1;
        else
            return NULL;
    }

    while (obj1 && obj1->GetParent() && !obj1->GetParent()->IsKindOf(CLASSINFO(wxRichTextParagraph)))
        obj1 = FindNextObject(obj1);

    if (obj1 && obj1->GetParent() && obj1->GetParent()->IsKindOf(CLASSINFO(wxRichTextParagraph)))
        return obj1;
    else
        return NULL;
}

wxRichTextParagraph* wxRichTextIterator::FindNextParagraphObject(wxRichTextObject* obj) const
{
    wxRichTextObject* obj1 = FindNextObject(obj);
    while (obj1 && !obj1->IsKindOf(CLASSINFO(wxRichTextParagraph)))
        obj1 = FindNextObject(obj1);
    return wxDynamicCast(obj1, wxRichTextParagraph);
}

wxRichTextParagraphLayoutBox* wxRichTextIterator::FindNextContainerObject(wxRichTextObject* obj) const
{
    wxRichTextObject* obj1 = FindNextObject(obj);
    while (obj1)
    {
        wxRichTextParagraphLayoutBox* b = wxDynamicCast(obj1, wxRichTextParagraphLayoutBox);
        if (b
#if defined(wxHAVE_RICHTEXT2)
            && b->AcceptsFocus()
#endif
            )
            return b;
        obj1 = FindNextObject(obj1);
    }
    return NULL;
}

bool wxRichTextIterator::HasParagraph()
{
    // Must call FirstParagraph first
    wxASSERT(!m_initialState);
    return (m_currentObject != NULL && m_currentObject->IsKindOf(CLASSINFO(wxRichTextParagraph)));
}

bool wxRichTextIterator::HasObject()
{
    // Must call FirstObject first
    wxASSERT(!m_initialState);
    return (m_currentObject != NULL && (HasFlag(INCLUDEPARAGRAPHS) || !m_currentObject->IsKindOf(CLASSINFO(wxRichTextParagraph))));
}

bool wxRichTextIterator::HasContainer()
{
#if wxHAVE_RICHTEXT2
    return (m_currentObject != NULL && m_currentObject->IsTopLevel());
#else
    return (m_currentObject != NULL && m_currentObject->IsKindOf(CLASSINFO(wxRichTextParagraphLayoutBox)));
#endif
}

bool wxRichTextIterator::AtEnd()
{
    // Must call FirstParagraph first
    wxASSERT(!m_initialState);
    return !m_currentObject;
}

bool wxRichTextIterator::SetParagraphPosition(wxRichTextObjectList::compatibility_iterator node)
{
    m_currentObject = node->GetData();
    m_nextObject = FindNextParagraphObject(m_currentObject);

    return true;    
}

bool wxRichTextIterator::SetObjectPosition(wxRichTextObjectList::compatibility_iterator node)
{
    m_currentObject = node->GetData();
    m_nextObject = FindNextLeafObject(m_currentObject);

    return true;
}

wxRichTextParagraph* wxRichTextIterator::GetCurrentParagraph() const
{
    return wxDynamicCast(m_currentObject, wxRichTextParagraph);
}

wxRichTextParagraph* wxRichTextIterator::GetNextParagraph() const
{
    return wxDynamicCast(m_nextObject, wxRichTextParagraph);
}

wxRichTextObject* wxRichTextIterator::GetCurrentObject() const
{
    return m_currentObject;
}

wxRichTextObject* wxRichTextIterator::GetNextObject() const
{
    return m_nextObject;
}

wxRichTextParagraphLayoutBox* wxRichTextIterator::GetCurrentContainer() const
{
    return wxDynamicCast(m_currentObject, wxRichTextParagraphLayoutBox);
}

wxRichTextParagraphLayoutBox* wxRichTextIterator::GetNextContainer() const
{
    return wxDynamicCast(m_nextObject, wxRichTextParagraphLayoutBox);
}

// Get the paragraph (line) number
int wxRichTextIterator::GetParagraphNumber() const
{
    if (m_currentObject && m_currentObject->GetParent())
    {
        wxRichTextCompositeObject* parent = wxDynamicCast(m_currentObject->GetParent(), wxRichTextCompositeObject);
        if (parent)
            return parent->GetChildren().IndexOf(m_currentObject);
        else
            return -1;
    }
    else
        return -1;
}

/// Are we at the start of the current paragraph?
bool wxRichTextIterator::IsParagraphStart() const
{
    if (m_currentObject)
        return !FindPreviousSibling(m_currentObject);
    else
        return false;
}

/// Are we at the end of the current paragraph?
bool wxRichTextIterator::IsParagraphEnd() const
{
    if (m_currentObject)
        return !FindNextSibling(m_currentObject);
    else
        return false;
}

bool wxRichTextIterator::DeleteCurrentObject()
{
    if (m_currentObject)
    {
        wxRichTextCompositeObject* parent = wxDynamicCast(m_currentObject->GetParent(), wxRichTextCompositeObject);
        if (parent)
            parent->RemoveChild(m_currentObject);
        delete m_currentObject;
        m_currentObject = NULL;
        return true;
    }
    else
        return false;
}

bool wxRichTextIterator::DeleteCurrentParagraph()
{
    if ((m_flags & RECURSE) && m_currentObject)
    {
        // We want to guarantee that no children of this paragraph will be considered
        m_nextObject = m_currentObject;
        do
        {
            m_nextObject = FindNextParagraphObject(m_nextObject);
        } while (m_nextObject && RichTextUtilities::IsDescendantOf(m_nextObject, m_currentObject));

#if 0
        m_nextObject = wxDynamicCast(RichTextUtilities::GetNextSibling(m_currentObject), wxRichTextParagraph);
#endif
    }

    return DeleteCurrentObject();
}

/// Save a buffer to a string as time-efficiently as possible, using wxMemoryOutputStream.
bool wxRichTextSaveBufferToXMLString(const wxRichTextBuffer& buffer, wxString& str)
{
    wxRichTextXMLHandler handler;

#if 1
    wxMemoryOutputStream stream;
    wxBufferedOutputStream bufferedStream(stream);
    
    if (handler.SaveFile((wxRichTextBuffer*) & buffer, bufferedStream))
    {
        bufferedStream.Sync();
        if (stream.GetSize() > 0)
        {
            int size = stream.GetSize();
            int size2 = stream.GetOutputStreamBuffer()->GetIntPosition();
            wxASSERT(size == size2);
            wxUnusedVar(size2);

            unsigned char* data = new unsigned char[size];
            stream.CopyTo(data, size);

            str = wxString((const char*) data, wxConvUTF8, size);
            delete[] data;
        }
        else
            str = wxEmptyString;

        return true;
    }
    else
        return false;
#else

    wxStringOutputStream stream(& str);
    if (!handler.SaveFile(& buffer, stream))
        return false;
    else
        return true;
#endif
    
}

// Array used in DecToHex conversion routine.
static char hexArray[] = "0123456789ABCDEF";

// Convert decimal integer to 2-character hex string
inline void wxRichTextDecToHex(int dec, char* buf)
{
    int firstDigit = (int)(dec/16.0);
    int secondDigit = (int)(dec - (firstDigit*16.0));
    buf[0] = hexArray[firstDigit];
    buf[1] = hexArray[secondDigit];
}

// Convert decimal integer to 4-character hex string
inline void wxRichTextDecToHex4(int dec, char* buf)
{
    int n1 = dec/256;
    int n2 = dec - n1*256;

    wxRichTextDecToHex(n1, buf);
    wxRichTextDecToHex(n2, buf+2);
}

inline int wxRichTextHexToDec(const wxChar* buf)
{
    int firstDigit, secondDigit;

    if (buf[0] >= wxT('A'))
        firstDigit = buf[0] - wxT('A') + 10;
    else
       firstDigit = buf[0] - wxT('0');

    if (buf[1] >= wxT('A'))
        secondDigit = buf[1] - wxT('A') + 10;
    else
        secondDigit = buf[1] - wxT('0');

    return (firstDigit & 0xF) * 16 + (secondDigit & 0xF );
}

inline int wxRichTextHexToDec4(const wxChar* buf)
{
    int n1 = wxRichTextHexToDec(buf);
    int n2 = wxRichTextHexToDec(buf+2);
    return n1*256 + n2;
}

// Convert a string to hex
wxString wxRichTextStringToHex(const wxString& str)
{
    if (str.IsEmpty())
        return wxEmptyString;

    wxString hexStr;
    wxStringOutputStream stream(& hexStr);

    const int bufSize = 512;
    char buf[bufSize+1];
    const wxChar* data = str.c_str();

    int dataSize = str.Length();

    int left = dataSize;
    int n, i, j;
    j = 0;
    while (left > 0)
    {
        if (left*2 > bufSize)
        {
            n = bufSize; left -= (bufSize/2);
        }
        else
        {
            n = left*2; left = 0;
        }

        char* b = buf;
        for (i = 0; i < (n/2); i++)
        {
            wxRichTextDecToHex(data[j], b);
            b += 2; j ++;
        }

        buf[n] = 0;
        stream.Write((const char*) buf, n);
    }

    return hexStr;
}

// Convert a string to hex
wxString wxRichTextStringToHex4(const wxString& str)
{
    if (str.IsEmpty())
        return wxEmptyString;

    wxString hexStr;
    wxStringOutputStream stream(& hexStr);

    const int bufSize = 512;
    char buf[bufSize+1];
    const wxChar* data = str.c_str();

    int dataSize = str.Length();

    int left = dataSize;
    int n, i, j;
    j = 0;
    while (left > 0)
    {
        if (left*4 > bufSize)
        {
            n = bufSize; left -= (bufSize/4);
        }
        else
        {
            n = left*4; left = 0;
        }

        char* b = buf;
        for (i = 0; i < (n/4); i++)
        {
            wxRichTextDecToHex4(data[j], b);
            b += 4; j ++;
        }

        buf[n] = 0;
        stream.Write((const char*) buf, n);
    }

    return hexStr;
}

// Convert a hex string to the original string
wxString wxRichTextHexToString(const wxString& hexStr)
{
    if (hexStr.IsEmpty())
        return wxEmptyString;

    wxString outputStr;
    const wxChar* hexData = hexStr.c_str();
    int hexPtr = 0;

    int dataSize = hexStr.Length()/2;

    wxChar str[2];
    int i;
    for (i = 0; i < dataSize; i ++)
    {
        str[0] = hexData[hexPtr];
        hexPtr ++;

        str[1] = hexData[hexPtr];
        hexPtr ++;

        wxChar ch = (wxChar) wxRichTextHexToDec(str);
        outputStr += ch;
    }

    return outputStr;
}

// Convert a hex string to the original string
wxString wxRichTextHexToString4(const wxString& hexStr)
{
    if (hexStr.IsEmpty())
        return wxEmptyString;

    wxString outputStr;
    const wxChar* hexData = hexStr.c_str();
    int hexPtr = 0;

    int dataSize = hexStr.Length()/4;

    wxChar str[4];
    int i;
    for (i = 0; i < dataSize; i ++)
    {
        str[0] = hexData[hexPtr];
        hexPtr ++;

        str[1] = hexData[hexPtr];
        hexPtr ++;

        str[2] = hexData[hexPtr];
        hexPtr ++;

        str[3] = hexData[hexPtr];
        hexPtr ++;

        wxChar ch = (wxChar) wxRichTextHexToDec4(str);
        outputStr += ch;
    }

    return outputStr;
}

// Get a token for spell checking
wxString wxGetRichTextToken(wxRichTextParagraphLayoutBox& buffer, int& currentPosition, wxRichTextRange& range, int lastPosition)
{
    static wxString strDelimiters = _T(" \t\r\n.,?!@#$%^&*()-=_+[]{}\\|;:\"<>/~0123456789");
    static wxString apostrophes = _T("'");
    static bool init = false;

#if wxUSE_UNICODE
    if (!init)
    {
        init = true;

        // From: http://en.wikipedia.org/wiki/Quotation_mark,_non-English_usage

        strDelimiters += (wxChar) 8220; // Start double quote
        strDelimiters += (wxChar) 8221; // end double quote

        strDelimiters += (wxChar) 8222; // German start double quote (end is 8220)
        strDelimiters += (wxChar) 8218; // German start single quote

        strDelimiters += (wxChar) 187; // Finnish/Swedish double quotation
        strDelimiters += (wxChar) 8211; // Finnish/Swedish alternative denotation at the beginning of quoted speech

        strDelimiters += (wxChar) 8249; // French start single quote
        strDelimiters += (wxChar) 8250; // French end single quote
        strDelimiters += (wxChar) 171; // French start double quote
        strDelimiters += (wxChar) 187; // French end double quote

        // From: http://en.wikipedia.org/wiki/Dash
        strDelimiters += (wxChar) 8210; // Figure dash
        strDelimiters += (wxChar) 8211; // en dash
        strDelimiters += (wxChar) 8212; // em dash
        strDelimiters += (wxChar) 8213; // horizontal bar
        strDelimiters += (wxChar) 8275; // swung dash

        strDelimiters << (wxChar) 160;   // hard space
        strDelimiters << (wxChar) 163;   // pound
        strDelimiters << (wxChar) 169;   // (c)
        strDelimiters << (wxChar) 174;   // (r)
        strDelimiters << (wxChar) 176;   // degree
        strDelimiters << (wxChar) 8482;  // TM

        strDelimiters += (wxChar) 8230; // ellipsis

        apostrophes += (wxChar) 8216; // Left single-quote mark
        apostrophes += (wxChar) 8217; // End single-quote, or apostrophe

        // Line break
        strDelimiters += (wxChar) 29;
    }
#endif

    wxString token;

    int i = currentPosition;
    while (i <= lastPosition)
    {
        //wxString text = buffer.GetTextForRange(wxRichTextRange(i, i));
        wxString text = RichTextUtilities::GetTextForRangeTopLevel(buffer, wxRichTextRange(i, i));
        if (strDelimiters.Find(text) == wxNOT_FOUND)
            break;
        i ++;
    }

    int firstPosition = i;
    int endPosition = i;

    while (i <= lastPosition)
    {
        //wxString text = buffer.GetTextForRange(wxRichTextRange(i, i));
        wxString text = RichTextUtilities::GetTextForRangeTopLevel(buffer, wxRichTextRange(i, i));
        if (text.IsEmpty())
        {
            i ++;
            endPosition = i-1;
            break;
        }
        else if (strDelimiters.Find(text) == wxNOT_FOUND)
        {
            token += text;
            i ++;
        }
        else
        {
            endPosition = i-1;
            i ++;

            // Strip off apostrophes from start and end
            while (firstPosition <= lastPosition)
            {
                //wxString next = buffer.GetTextForRange(wxRichTextRange(firstPosition, firstPosition));
                wxString next = RichTextUtilities::GetTextForRangeTopLevel(buffer, wxRichTextRange(firstPosition, firstPosition));
                if (apostrophes.Find(next) != wxNOT_FOUND)
                {
                    firstPosition ++;
                    token = token.Mid(1);
                }
                else
                    break;
            }

            while (endPosition > firstPosition)
            {
                //wxString next = buffer.GetTextForRange(wxRichTextRange(endPosition, endPosition));
                wxString next = RichTextUtilities::GetTextForRangeTopLevel(buffer, wxRichTextRange(endPosition, endPosition));
                if (apostrophes.Find(next) != wxNOT_FOUND)
                {
                    endPosition --;
                    token = token.Mid(0, token.Length() - 1);
                }
                else
                    break;
            }

            break;
        }
    }

    range = wxRichTextRange(firstPosition, endPosition);

    // JACS 2014-07-21. Make it better for English, at least, if we have
    // thing and thing's - don't want thing's to be treated as a new word.
    int pos = token.Find(wxT('\''));
    if (pos == -1)
        pos = token.Find((wxChar) 8217);

    if (pos > 0 && token.Mid(pos+1).Lower() == wxT("s"))
    {
        token = token.Mid(0, pos);
        endPosition -= 2;
    }

    if (currentPosition == endPosition)
        currentPosition ++;
    else
        currentPosition = endPosition + 1;

    return token;
}

#if !wxCHECK_VERSION(2,9,0) && !defined(wxHAVE_RICHTEXT2)

/*
 * wxRichTextFontTable
 * Manages quick access to a pool of fonts for rendering rich text
 */

WX_DECLARE_STRING_HASH_MAP_WITH_DECL(wxFont, wxRichTextFontTableHashMap, class WXDLLIMPEXP_RICHTEXT);

class wxRichTextFontTableData: public wxObjectRefData
{
public:
    wxRichTextFontTableData() {}

    wxFont FindFont(const wxRichTextAttr& fontSpec);

    wxRichTextFontTableHashMap  m_hashMap;
};

wxFont wxRichTextFontTableData::FindFont(const wxRichTextAttr& fontSpec)
{
    wxString facename(fontSpec.GetFontFaceName());
    wxString spec(wxString::Format(wxT("%d-%d-%d-%d-%s"), fontSpec.GetFontSize(), fontSpec.GetFontStyle(), fontSpec.GetFontWeight(), (int) fontSpec.GetFontUnderlined(), facename.c_str()));
    wxRichTextFontTableHashMap::iterator entry = m_hashMap.find(spec);

    if ( entry == m_hashMap.end() )
    {
        wxFont font(fontSpec.GetFontSize(), wxDEFAULT, fontSpec.GetFontStyle(), fontSpec.GetFontWeight(), fontSpec.GetFontUnderlined(), facename.c_str());
        m_hashMap[spec] = font;
        return font;
    }
    else
    {
        return entry->second;
    }
}

IMPLEMENT_DYNAMIC_CLASS(wxRichTextFontTable, wxObject)

wxRichTextFontTable::wxRichTextFontTable()
{
    m_refData = new wxRichTextFontTableData;
}

wxRichTextFontTable::wxRichTextFontTable(const wxRichTextFontTable& table)
    : wxObject()
{
    (*this) = table;
}

wxRichTextFontTable::~wxRichTextFontTable()
{
    UnRef();
}

bool wxRichTextFontTable::operator == (const wxRichTextFontTable& table) const
{
    return (m_refData == table.m_refData);
}

void wxRichTextFontTable::operator= (const wxRichTextFontTable& table)
{
    Ref(table);
}

wxFont wxRichTextFontTable::FindFont(const wxRichTextAttr& fontSpec)
{
    wxRichTextFontTableData* data = (wxRichTextFontTableData*) m_refData;
    if (data)
        return data->FindFont(fontSpec);
    else
        return wxFont();
}

void wxRichTextFontTable::Clear()
{
    wxRichTextFontTableData* data = (wxRichTextFontTableData*) m_refData;
    if (data)
        data->m_hashMap.clear();
}

WX_DEFINE_OBJARRAY(wxRichTextVariantArray);

IMPLEMENT_DYNAMIC_CLASS(wxRichTextProperties, wxObject)

bool wxRichTextProperties::operator==(const wxRichTextProperties& props) const
{
    if (m_properties.GetCount() != props.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        const wxVariant& var1 = m_properties[i];
        int idx = props.Find(var1.GetName());
        if (idx == -1)
            return false;
        const wxVariant& var2 = props.m_properties[idx];
        if (!(var1 == var2))
            return false;
    }

    return true;
}

wxArrayString wxRichTextProperties::GetPropertyNames() const
{
    wxArrayString arr;
    size_t i;
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        arr.Add(m_properties[i].GetName());
    }
    return arr;
}

int wxRichTextProperties::Find(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        if (m_properties[i].GetName() == name)
            return (int) i;
    }
    return -1;
}

bool wxRichTextProperties::Remove(const wxString& name)
{
    int idx = Find(name);
    if (idx != -1)
    {
        m_properties.RemoveAt(idx);
        return true;
    }
    else
        return false;
}

wxVariant* wxRichTextProperties::FindOrCreateProperty(const wxString& name)
{
    int idx = Find(name);
    if (idx == wxNOT_FOUND)
        SetProperty(name, wxString());
    idx = Find(name);
    if (idx != wxNOT_FOUND)
    {
        return & (*this)[idx];
    }
    else
        return NULL;
}

const wxVariant& wxRichTextProperties::GetProperty(const wxString& name) const
{
    static const wxVariant nullVariant;
    int idx = Find(name);
    if (idx != -1)
        return m_properties[idx];
    else
        return nullVariant;
}

wxString wxRichTextProperties::GetPropertyString(const wxString& name) const
{
    return GetProperty(name).GetString();
}

long wxRichTextProperties::GetPropertyLong(const wxString& name) const
{
    return GetProperty(name).GetLong();
}

bool wxRichTextProperties::GetPropertyBool(const wxString& name) const
{
    return GetProperty(name).GetBool();
}

double wxRichTextProperties::GetPropertyDouble(const wxString& name) const
{
    return GetProperty(name).GetDouble();
}

void wxRichTextProperties::SetProperty(const wxVariant& variant)
{
    wxASSERT(!variant.GetName().IsEmpty());

    int idx = Find(variant.GetName());

    if (idx == -1)
        m_properties.Add(variant);
    else
        m_properties[idx] = variant;
}

void wxRichTextProperties::SetProperty(const wxString& name, const wxVariant& variant)
{
    int idx = Find(name);
    wxVariant var(variant);
    var.SetName(name);

    if (idx == -1)
        m_properties.Add(var);
    else
        m_properties[idx] = var;
}

void wxRichTextProperties::SetProperty(const wxString& name, const wxString& value)
{
    SetProperty(name, wxVariant(value, name));
}

void wxRichTextProperties::SetProperty(const wxString& name, long value)
{
    SetProperty(name, wxVariant(value, name));
}

void wxRichTextProperties::SetProperty(const wxString& name, double value)
{
    SetProperty(name, wxVariant(value, name));
}

void wxRichTextProperties::SetProperty(const wxString& name, bool value)
{
    SetProperty(name, wxVariant(value, name));
}

void wxRichTextProperties::RemoveProperties(const wxRichTextProperties& properties)
{
    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        wxString name = properties.GetProperties()[i].GetName();
        if (HasProperty(name))
            Remove(name);
    }
}

void wxRichTextProperties::MergeProperties(const wxRichTextProperties& properties)
{
    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        SetProperty(properties.GetProperties()[i]);
    }
}

#endif


IMPLEMENT_DYNAMIC_CLASS(wxRichTextFastStyleSheet, wxObject)

WX_DECLARE_STRING_HASH_MAP(wxRichTextStyleDefinition*, wxRichTextStyleHashMap);

wxRichTextFastStyleSheet::wxRichTextFastStyleSheet(wxRichTextStyleSheet* sheet)
{
    m_hashMap = new wxRichTextStyleHashMap;
    if (sheet)
    {
        m_styleSheet = sheet;
        AddStyles(sheet);
    }
}

wxRichTextFastStyleSheet::~wxRichTextFastStyleSheet()
{
    delete m_hashMap;
}

void wxRichTextFastStyleSheet::Refresh()
{
    if (m_styleSheet)
    {
        m_hashMap->clear();
        AddStyles(m_styleSheet);
    }
}

void wxRichTextFastStyleSheet::SetStyleSheet(wxRichTextStyleSheet* sheet)
{
    m_hashMap->clear();
    m_styleSheet = sheet;
    AddStyles(sheet);
}

void wxRichTextFastStyleSheet::AddStyles(wxRichTextStyleSheet* sheet)
{
    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
        (*m_hashMap)[wxString(wxT("Paragraph:")) + sheet->GetParagraphStyle(i)->GetName()] = sheet->GetParagraphStyle(i);
    for (i = 0; i < sheet->GetCharacterStyleCount(); i++)
        (*m_hashMap)[wxString(wxT("Character:")) + sheet->GetCharacterStyle(i)->GetName()] = sheet->GetCharacterStyle(i);
    for (i = 0; i < sheet->GetListStyleCount(); i++)
        (*m_hashMap)[wxString(wxT("List:")) + sheet->GetListStyle(i)->GetName()] = sheet->GetListStyle(i);
#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
        (*m_hashMap)[wxString(wxT("Box:")) + sheet->GetBoxStyle(i)->GetName()] = sheet->GetBoxStyle(i);
#endif
}

void wxRichTextFastStyleSheet::Clear()
{
    m_hashMap->clear();
    m_styleSheet = NULL;
}

/// Add a definition to the character style list
bool wxRichTextFastStyleSheet::AddCharacterStyle(wxRichTextCharacterStyleDefinition* def)
{
    wxRichTextStyleHashMap::iterator entry = m_hashMap->find(wxString(wxT("Character:")) + def->GetName());
    if (entry == m_hashMap->end())
        (*m_hashMap)[wxString(wxT("Character:")) + def->GetName()] = def;
    if (!m_styleSheet->FindCharacterStyle(def->GetName()))
        return m_styleSheet->AddCharacterStyle(def);
    else
        return true;
}

/// Add a definition to the paragraph style list
bool wxRichTextFastStyleSheet::AddParagraphStyle(wxRichTextParagraphStyleDefinition* def)
{
    wxRichTextStyleHashMap::iterator entry = m_hashMap->find(wxString(wxT("Paragraph:")) + def->GetName());
    if (entry == m_hashMap->end())
        (*m_hashMap)[wxString(wxT("Paragraph:")) + def->GetName()] = def;
    if (!m_styleSheet->FindParagraphStyle(def->GetName()))
        return m_styleSheet->AddParagraphStyle(def);
    else
        return true;
}

/// Add a definition to the list style list
bool wxRichTextFastStyleSheet::AddListStyle(wxRichTextListStyleDefinition* def)
{
    wxRichTextStyleHashMap::iterator entry = m_hashMap->find(wxString(wxT("List:")) + def->GetName());
    if (entry == m_hashMap->end())
        (*m_hashMap)[wxString(wxT("List:")) + def->GetName()] = def;
    if (!m_styleSheet->FindListStyle(def->GetName()))
        return m_styleSheet->AddListStyle(def);
    else
        return true;
}

#ifdef wxHAVE_RICHTEXT2
/// Add a definition to the box style list
bool wxRichTextFastStyleSheet::AddBoxStyle(wxRichTextBoxStyleDefinition* def)
{
    wxRichTextStyleHashMap::iterator entry = m_hashMap->find(wxString(wxT("Box:")) + def->GetName());
    if (entry == m_hashMap->end())
        (*m_hashMap)[wxString(wxT("Box:")) + def->GetName()] = def;
    if (!m_styleSheet->FindBoxStyle(def->GetName()))
        return m_styleSheet->AddBoxStyle(def);
    else
        return true;
}
#endif

/// Add a definition to the appropriate style list
bool wxRichTextFastStyleSheet::AddStyle(wxRichTextStyleDefinition* def)
{
    wxString prefix;
    if (def->IsKindOf(CLASSINFO(wxRichTextListStyleDefinition)))
        prefix = wxT("List:");
    else if (def->IsKindOf(CLASSINFO(wxRichTextCharacterStyleDefinition)))
        prefix = wxT("Character:");
#ifdef wxHAVE_RICHTEXT2
    else if (def->IsKindOf(CLASSINFO(wxRichTextBoxStyleDefinition)))
        prefix = wxT("Box:");
#endif
    else
        prefix = wxT("Paragraph:");

    wxRichTextStyleHashMap::iterator entry = m_hashMap->find(prefix + def->GetName());
    if (entry == m_hashMap->end())
        (*m_hashMap)[prefix + def->GetName()] = def;

    return m_styleSheet->AddStyle(def);
}

/// Remove a character style
bool wxRichTextFastStyleSheet::RemoveCharacterStyle(wxRichTextStyleDefinition* def, bool deleteStyle)
{
    m_hashMap->erase(wxString(wxT("Character:")) + def->GetName());
    return m_styleSheet->RemoveCharacterStyle(def, deleteStyle);
}

/// Remove a paragraph style
bool wxRichTextFastStyleSheet::RemoveParagraphStyle(wxRichTextStyleDefinition* def, bool deleteStyle)
{
    m_hashMap->erase(wxString(wxT("Paragraph:")) + def->GetName());
    return m_styleSheet->RemoveParagraphStyle(def, deleteStyle);
}

/// Remove a list style
bool wxRichTextFastStyleSheet::RemoveListStyle(wxRichTextStyleDefinition* def, bool deleteStyle)
{
    m_hashMap->erase(wxString(wxT("List:")) + def->GetName());
    return m_styleSheet->RemoveListStyle(def, deleteStyle);
}

#ifdef wxHAVE_RICHTEXT2
/// Remove a box style
bool wxRichTextFastStyleSheet::RemoveBoxStyle(wxRichTextStyleDefinition* def, bool deleteStyle)
{
    m_hashMap->erase(wxString(wxT("Box:")) + def->GetName());
    return m_styleSheet->RemoveBoxStyle(def, deleteStyle);
}
#endif

/// Replace paragraph style name without having to remove/add definition
void wxRichTextFastStyleSheet::ReplaceParagraphStyleName(wxRichTextParagraphStyleDefinition* def, const wxString& oldName, const wxString& newName)
{
    m_hashMap->erase(wxString(wxT("Paragraph:")) + oldName);
    (*m_hashMap)[wxString(wxT("Paragraph:")) + newName] = def;
}

/// Replace character style name without having to remove/add definition
void wxRichTextFastStyleSheet::ReplaceCharacterStyleName(wxRichTextCharacterStyleDefinition* def, const wxString& oldName, const wxString& newName)
{
    m_hashMap->erase(wxString(wxT("Character:")) + oldName);
    (*m_hashMap)[wxString(wxT("Character:")) + newName] = def;
}

/// Remove a style
bool wxRichTextFastStyleSheet::RemoveStyle(wxRichTextStyleDefinition* def, bool deleteStyle)
{
    if (def->IsKindOf(CLASSINFO(wxRichTextListStyleDefinition)))
    {
        wxRichTextListStyleDefinition* listStyle = wxDynamicCast(def, wxRichTextListStyleDefinition);
        return RemoveListStyle(listStyle);
    }
    else if (def->IsKindOf(CLASSINFO(wxRichTextParagraphStyleDefinition)))
    {
        wxRichTextParagraphStyleDefinition* paraStyle = wxDynamicCast(def, wxRichTextParagraphStyleDefinition);
        return RemoveParagraphStyle(paraStyle);
    }
    else if (def->IsKindOf(CLASSINFO(wxRichTextCharacterStyleDefinition)))
    {
        wxRichTextCharacterStyleDefinition* charStyle = wxDynamicCast(def, wxRichTextCharacterStyleDefinition);
        return RemoveCharacterStyle(charStyle);
    }
#ifdef wxHAVE_RICHTEXT2
    else if (def->IsKindOf(CLASSINFO(wxRichTextBoxStyleDefinition)))
    {
        wxRichTextBoxStyleDefinition* boxStyle = wxDynamicCast(def, wxRichTextBoxStyleDefinition);
        return RemoveBoxStyle(boxStyle);
    }
#endif
    else
        return false;
}

/// Find a character definition by name
wxRichTextCharacterStyleDefinition* wxRichTextFastStyleSheet::FindCharacterStyle(const wxString& name, bool recurse) const
{
    wxRichTextStyleHashMap::iterator entry = m_hashMap->find(wxString(wxT("Character:")) + name);

    if ( entry == m_hashMap->end() )
        return NULL;
    else
        return wxDynamicCast(entry->second, wxRichTextCharacterStyleDefinition);
}

/// Find a paragraph definition by name
wxRichTextParagraphStyleDefinition* wxRichTextFastStyleSheet::FindParagraphStyle(const wxString& name, bool recurse) const
{
    wxRichTextStyleHashMap::iterator entry = m_hashMap->find(wxString(wxT("Paragraph:")) + name);

    if ( entry == m_hashMap->end() )
        return NULL;
    else
        return wxDynamicCast(entry->second, wxRichTextParagraphStyleDefinition);
}

/// Find a list definition by name
wxRichTextListStyleDefinition* wxRichTextFastStyleSheet::FindListStyle(const wxString& name, bool recurse) const
{
    wxRichTextStyleHashMap::iterator entry = m_hashMap->find(wxString(wxT("List:")) + name);

    if ( entry == m_hashMap->end() )
        return NULL;
    else
        return wxDynamicCast(entry->second, wxRichTextListStyleDefinition);
}

#ifdef wxHAVE_RICHTEXT2
/// Find a box definition by name
wxRichTextBoxStyleDefinition* wxRichTextFastStyleSheet::FindBoxStyle(const wxString& name, bool recurse) const
{
    wxRichTextStyleHashMap::iterator entry = m_hashMap->find(wxString(wxT("Box:")) + name);

    if ( entry == m_hashMap->end() )
        return NULL;
    else
        return wxDynamicCast(entry->second, wxRichTextBoxStyleDefinition);
}
#endif

/// Find any definition by name
wxRichTextStyleDefinition* wxRichTextFastStyleSheet::FindStyle(const wxString& name, bool recurse) const
{
    wxRichTextStyleHashMap::iterator entry = m_hashMap->find(wxString(wxT("Paragraph:")) + name);
    if (entry == m_hashMap->end())
        entry = m_hashMap->find(wxString(wxT("Character:")) + name);
    if (entry == m_hashMap->end())
        entry = m_hashMap->find(wxString(wxT("List:")) + name);
#ifdef wxHAVE_RICHTEXT2
    if (entry == m_hashMap->end())
        entry = m_hashMap->find(wxString(wxT("Box:")) + name);
#endif

    if ( entry == m_hashMap->end() )
        return NULL;
    else
        return entry->second;
}

/// Return the number of character styles
size_t wxRichTextFastStyleSheet::GetCharacterStyleCount() const
{
    return m_styleSheet->GetCharacterStyleCount();
}

/// Return the number of paragraph styles
size_t wxRichTextFastStyleSheet::GetParagraphStyleCount() const
{
    return m_styleSheet->GetParagraphStyleCount();
}

/// Return the number of list styles
size_t wxRichTextFastStyleSheet::GetListStyleCount() const
{
    return m_styleSheet->GetListStyleCount();
}

#ifdef wxHAVE_RICHTEXT2
/// Return the number of box styles
size_t wxRichTextFastStyleSheet::GetBoxStyleCount() const
{
    return m_styleSheet->GetBoxStyleCount();
}
#endif

wxRichTextStyleDefinition* wxRichTextFastStyleSheet::GetStyle(size_t n) const
{
#ifdef wxHAVE_RICHTEXT2
    size_t boxStart = GetParagraphStyleCount() + GetCharacterStyleCount() + GetListStyleCount();
#endif
    size_t listStart = GetParagraphStyleCount() + GetCharacterStyleCount();
    size_t charStart = GetParagraphStyleCount();

#ifdef wxHAVE_RICHTEXT2
    if (n >= boxStart)
        return GetBoxStyle(n - boxStart);
#endif
    if (n >= listStart)
        return GetListStyle(n - listStart);
    if (n >= charStart)
        return GetCharacterStyle(n - charStart);
    return GetParagraphStyle(n);
}

size_t wxRichTextFastStyleSheet::GetStyleCount() const
{
    size_t count = 0;
    count += GetParagraphStyleCount();
    count += GetCharacterStyleCount();
    count += GetListStyleCount();
#ifdef wxHAVE_RICHTEXT2
    count += GetBoxStyleCount();
#endif
    return count;
}

/// Return the nth character style
wxRichTextCharacterStyleDefinition* wxRichTextFastStyleSheet::GetCharacterStyle(size_t n) const
{
    return m_styleSheet->GetCharacterStyle(n);
}

/// Return the nth paragraph style
wxRichTextParagraphStyleDefinition* wxRichTextFastStyleSheet::GetParagraphStyle(size_t n) const
{
    return m_styleSheet->GetParagraphStyle(n);
}

/// Return the nth list style
wxRichTextListStyleDefinition* wxRichTextFastStyleSheet::GetListStyle(size_t n) const
{
    return m_styleSheet->GetListStyle(n);
}

#ifdef wxHAVE_RICHTEXT2
/// Return the nth box style
wxRichTextBoxStyleDefinition* wxRichTextFastStyleSheet::GetBoxStyle(size_t n) const
{
    return m_styleSheet->GetBoxStyle(n);
}
#endif

// Make a wxTextAttrEx object with reference to a font table.
wxTextAttrEx wxMakeTextAttrEx(const wxRichTextAttr& richTextAttr, wxRichTextFontTable& fontTable)
{
#ifdef wxHAVE_RICHTEXT2
    // No need to convert via a font in wxRTC2 - messes up pixel units anyway
    wxUnusedVar(fontTable);
    return richTextAttr;
#else
    wxTextAttrEx attr;
    attr.SetTextColour(richTextAttr.GetTextColour());
    attr.SetBackgroundColour(richTextAttr.GetBackgroundColour());
    attr.SetAlignment(richTextAttr.GetAlignment());
    attr.SetTabs(richTextAttr.GetTabs());
    attr.SetLeftIndent(richTextAttr.GetLeftIndent(), richTextAttr.GetLeftSubIndent());
    attr.SetRightIndent(richTextAttr.GetRightIndent());
    if (richTextAttr.HasFont())
        attr.SetFont(fontTable.FindFont(richTextAttr));

    attr.SetParagraphSpacingAfter(richTextAttr.GetParagraphSpacingAfter());
    attr.SetParagraphSpacingBefore(richTextAttr.GetParagraphSpacingBefore());
    attr.SetLineSpacing(richTextAttr.GetLineSpacing());
    attr.SetBulletStyle(richTextAttr.GetBulletStyle());
    attr.SetBulletNumber(richTextAttr.GetBulletNumber());
    attr.SetBulletText(richTextAttr.GetBulletText());
    attr.SetBulletName(richTextAttr.GetBulletName());
    attr.SetBulletFont(richTextAttr.GetBulletFont());
    attr.SetCharacterStyleName(richTextAttr.GetCharacterStyleName());
    attr.SetParagraphStyleName(richTextAttr.GetParagraphStyleName());
    attr.SetListStyleName(richTextAttr.GetListStyleName());
    attr.SetTextEffects(richTextAttr.GetTextEffects());
    attr.SetTextEffectFlags(richTextAttr.GetTextEffectFlags());
    attr.SetOutlineLevel(richTextAttr.GetOutlineLevel());

    attr.SetURL(richTextAttr.GetURL());

    attr.SetFlags(richTextAttr.GetFlags()); // Important: set after SetFont and others, since they set flags
    return attr;
#endif
}

/// Gets the style combined with the base style, using a fast style sheet
wxRichTextAttr wxRichTextFastStyleSheet::GetStyleMergedWithBase(wxRichTextStyleDefinition* thisDef)
{
    if (thisDef->GetBaseStyle().IsEmpty())
        return thisDef->GetStyle();
        
    bool isParaStyle = IsKindOf(CLASSINFO(wxRichTextParagraphStyleDefinition));
    bool isCharStyle = IsKindOf(CLASSINFO(wxRichTextCharacterStyleDefinition));
    bool isListStyle = IsKindOf(CLASSINFO(wxRichTextListStyleDefinition));

    // Collect the styles, detecting loops
    wxArrayString styleNames;
    wxList styles;
    const wxRichTextStyleDefinition* def = thisDef;
    while (def)
    {
        styles.Insert((wxObject*) def);
        styleNames.Add(def->GetName());
        
        wxString baseStyleName = def->GetBaseStyle();
        if (!baseStyleName.IsEmpty() && styleNames.Index(baseStyleName) == wxNOT_FOUND)
        {
            if (isParaStyle)
                def = FindParagraphStyle(baseStyleName);
            else if (isCharStyle)
                def = FindCharacterStyle(baseStyleName);
            else if (isListStyle)
                def = FindListStyle(baseStyleName);
            else
                def = FindStyle(baseStyleName);
        }
        else
            def = NULL;
    }
    
    wxRichTextAttr attr;
    wxList::compatibility_iterator node = styles.GetFirst();
    while (node)
    {
        wxRichTextStyleDefinition* def = (wxRichTextStyleDefinition*) node->GetData();
        attr.Apply(def->GetStyle(), NULL);
        node = node->GetNext();
    }
    
    return attr;
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
// Get advanced attributes taking into account inheritance
wxRichTextAdvancedAttr wxRichTextFastStyleSheet::GetAdvancedStyleMergedWithBase(wxRichTextStyleDefinition* def)
{
    wxRichTextAdvancedAttr attr;
    if (!def)
        return attr;

    bool isParaStyle = def->IsKindOf(wxCLASSINFO(wxRichTextParagraphStyleDefinition));
    bool isCharStyle = def->IsKindOf(wxCLASSINFO(wxRichTextCharacterStyleDefinition));
    bool isListStyle = def->IsKindOf(wxCLASSINFO(wxRichTextListStyleDefinition));
    bool isBoxStyle = def->IsKindOf(wxCLASSINFO(wxRichTextBoxStyleDefinition));

    // Collect the styles, detecting loops
    wxArrayString styleNames;
    wxList styles;
    while (def)
    {
        styles.Insert((wxObject*) def);
        styleNames.Add(def->GetName());

        wxString baseStyleName = def->GetBaseStyle();
        if (!baseStyleName.IsEmpty() && styleNames.Index(baseStyleName) == wxNOT_FOUND)
        {
            if (isParaStyle)
                def = FindParagraphStyle(baseStyleName);
            else if (isCharStyle)
                def = FindCharacterStyle(baseStyleName);
            else if (isListStyle)
                def = FindListStyle(baseStyleName);
            else if (isBoxStyle)
                def = FindBoxStyle(baseStyleName);
            else
                def = FindStyle(baseStyleName);
        }
        else
            def = NULL;
    }

    wxList::compatibility_iterator node = styles.GetFirst();
    while (node)
    {
        wxRichTextStyleDefinition* def = (wxRichTextStyleDefinition*) node->GetData();
        wxRichTextAdvancedAttr attr2;
        attr2.CopyFrom(def->GetProperties());
        if (!attr2.IsDefault())
            attr.Apply(attr2, NULL);
        node = node->GetNext();
    }

    return attr;
}
#endif

// Style substitution

// Parse A:B;C:D into substitutions
bool wxRichTextStyleSubstitutor::ParseSubstitutions(const wxString& str)
{
    Clear();

    if (str.IsEmpty())
        return false;

    wxStringTokenizer tokenizer(str, wxT(";|"));
    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();

        wxString match = token.BeforeFirst(wxT(':'));
        match.Trim(true); match.Trim(false);

        wxString value = token.AfterFirst(wxT(':'));
        value.Trim(true); value.Trim(false);

        if (!match.IsEmpty() && !value.IsEmpty())
        {
            m_stylesFrom.Add(match);
            m_stylesTo.Add(value);
        }
    }

    return true;
}

/// Substitute base paragraph styles. Say we have the spec Normal:Normal Justified.
/// So if Text Body has base style Normal, it becomes Text Body -> Normal Justified.
bool wxRichTextStyleSubstitutor::SubstituteBaseParagraphStyles(wxRichTextStyleSheet* sheet)
{
    if (m_stylesFrom.GetCount() == 0)
        return false;

    size_t i;
    for (i = 0; i < sheet->GetParagraphStyleCount(); i++)
    {
        wxRichTextParagraphStyleDefinition* def = sheet->GetParagraphStyle(i);
        if (!def->GetBaseStyle().IsEmpty())
        {
            int idx = m_stylesFrom.Index(def->GetBaseStyle());
            if (idx != wxNOT_FOUND)
                def->SetBaseStyle(m_stylesTo[idx]);
        }
    }
    return true;
}

/// Substitute base character styles.
bool wxRichTextStyleSubstitutor::SubstituteBaseCharacterStyles(wxRichTextStyleSheet* sheet)
{
    if (m_stylesFrom.GetCount() == 0)
        return false;

    size_t i;
    for (i = 0; i < sheet->GetCharacterStyleCount(); i++)
    {
        wxRichTextCharacterStyleDefinition* def = sheet->GetCharacterStyle(i);
        if (!def->GetBaseStyle().IsEmpty())
        {
            int idx = m_stylesFrom.Index(def->GetBaseStyle());
            if (idx != wxNOT_FOUND)
                def->SetBaseStyle(m_stylesTo[idx]);
        }
    }
    return true;
}

/// Substitute all paragraph styles in the buffer
bool wxRichTextStyleSubstitutor::SubstituteParagraphStyles(wxRichTextBuffer& buffer)
{
    // TODO: do footnotes
    if (m_stylesFrom.GetCount() == 0)
        return false;

    wxRichTextIterator it(& buffer);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();
        if (para->GetAttributes().HasParagraphStyleName())
        {
            int idx = m_stylesFrom.Index(para->GetAttributes().GetParagraphStyleName());
            if (idx != wxNOT_FOUND)
            {
                para->GetAttributes().SetParagraphStyleName(m_stylesTo[idx]);
            }
        }
        it.NextParagraph();
    }
    return true;
}

/// Substitute all character styles in the buffer
bool wxRichTextStyleSubstitutor::SubstituteCharacterStyles(wxRichTextBuffer& buffer)
{
    if (m_stylesFrom.GetCount() == 0)
        return false;

    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (obj->GetAttributes().HasCharacterStyleName())
        {
            int idx = m_stylesFrom.Index(obj->GetAttributes().GetCharacterStyleName());
            if (idx != wxNOT_FOUND)
            {
                obj->GetAttributes().SetCharacterStyleName(m_stylesTo[idx]);
            }
        }
        it.NextObject();
    }
    return true;
}

// Substitute base box styles.
bool wxRichTextStyleSubstitutor::SubstituteBaseBoxStyles(wxRichTextStyleSheet* sheet)
{
#ifdef wxHAVE_RICHTEXT2
    if (m_stylesFrom.GetCount() == 0)
        return false;

    size_t i;
    for (i = 0; i < sheet->GetBoxStyleCount(); i++)
    {
        wxRichTextBoxStyleDefinition* def = sheet->GetBoxStyle(i);
        if (!def->GetBaseStyle().IsEmpty())
        {
            int idx = m_stylesFrom.Index(def->GetBaseStyle());
            if (idx != wxNOT_FOUND)
                def->SetBaseStyle(m_stylesTo[idx]);
        }
    }
#endif
    return true;
}

// Substitute all box styles in the buffer
bool wxRichTextStyleSubstitutor::SubstituteBoxStyles(wxRichTextBuffer& buffer)
{
#ifdef wxHAVE_RICHTEXT2
    if (m_stylesFrom.GetCount() == 0)
        return false;

    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();
        if (obj->GetAttributes().GetTextBoxAttr().HasBoxStyleName())
        {
            int idx = m_stylesFrom.Index(obj->GetAttributes().GetTextBoxAttr().GetBoxStyleName());
            if (idx != wxNOT_FOUND)
            {
                obj->GetAttributes().GetTextBoxAttr().SetBoxStyleName(m_stylesTo[idx]);
            }
        }
        it.NextObject();
    }
#endif
    return true;
}

// wxRichTextClipboard implementation

wxRichTextClipboard* wxRichTextClipboard::sm_clipboard = NULL;

wxRichTextClipboard::wxRichTextClipboard()
{
    m_styleSheet = NULL;

    wxASSERT(sm_clipboard == NULL);

    sm_clipboard = this;
}

wxRichTextClipboard::~wxRichTextClipboard()
{
    Clear();

    if (sm_clipboard == this)
    {
        sm_clipboard = NULL;
    }
}

/// Clear style sheet
void wxRichTextClipboard::Clear()
{
    if (m_styleSheet)
    {
        delete m_styleSheet;
        m_styleSheet = NULL;
    }
}

/// Takes a copy of the style sheet, or clears it if NULL.
bool wxRichTextClipboard::CopyStyleSheet(wxRichTextStyleSheet* sheet)
{
    if (!sheet)
        Clear();
    else
    {
        if (!m_styleSheet)
            m_styleSheet = new wxRichTextStyleSheet;
        (*m_styleSheet) = (*sheet);
    }
    return true;
}

/// Given source buffer (clipboard contents), destination buffer, a user style sheet (e.g. current project style sheet),
/// the clipboard style sheet, and the current document style sheet, updates the source buffer style names
/// and adds new automatic styles to the current document style sheet if necessary.
bool wxRichTextClipboard::UpdateStyles(wxRichTextBuffer& sourceBuffer,
                  wxRichTextStyleSheet* projectStyleSheet /* no auto styles */,
                  wxRichTextStyleSheet* mergedStyleSheet /* contains project styles + auto styles */)
{
    if (!GetStyleSheet())
        return false;

    return RichTextUtilities::MergeStylesAndFixBufferIncludingNonAutomaticStyles(
                    GetStyleSheet(), sourceBuffer, projectStyleSheet, mergedStyleSheet);
}

// Information about bullet settings for ODT writing
void wxBulletInfo::Init()
{
    // Circle
    wxChar circleSymbol = 0x2022;
    wxChar outlineCircleSymbol = 0x2218;
    wxChar squareSymbol = 0x25AA;
    wxChar diamondSymbol = 0xE001;
    wxChar triangleSymbol = 0xE00E;

    AddBullet(wxT("standard/circle"), wxString(circleSymbol));
    AddBullet(wxT("standard/circle-outline"), wxString(outlineCircleSymbol));
    AddBullet(wxT("standard/square"), wxString(squareSymbol));
    AddBullet(wxT("standard/diamond"), wxString(diamondSymbol));
    AddBullet(wxT("standard/triangle"), wxString(triangleSymbol));

    m_bulletFont = wxT("Times New Roman");
}

void wxBulletInfo::Copy(const wxBulletInfo& info)
{
    m_bulletFont = info.m_bulletFont;
    m_standardBulletNames = info.m_standardBulletNames;
    m_standardBulletSymbols = info.m_standardBulletSymbols;
}

bool wxBulletInfo::operator==(const wxBulletInfo& info) const
{
    if (m_bulletFont != info.m_bulletFont)
        return false;

    size_t i;
    for (i = 0; i < m_standardBulletSymbols.GetCount(); i++)
    {
        if (m_standardBulletSymbols[i] != info.m_standardBulletSymbols[i])
            return false;
    }

    return true;
}

bool wxBulletInfo::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream( stream );
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write((int) GetStandardBulletNames().GetCount(), wxT("symbol-count"));
    helper.Write(m_bulletFont, wxT("bullet-font"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < GetStandardBulletNames().GetCount(); i++)
    {
        helper.Write(GetStandardBulletNames()[i], wxT("symbol-name"));
        helper.Write(GetStandardBulletSymbols()[i], wxT("symbol-value"));
        helper.WriteEnd();
    }

    return true;
}

bool wxBulletInfo::Load(wxInputStream& stream)
{
    wxDataInputStream dataStream( stream );
    wxDataStreamHelper helper(stream, dataStream);

    wxVariant attr;
    int symbolCount = 0;

    Clear();

    while (helper.Read(attr))
    {
        wxString name(attr.GetName());

        if (name == wxT("symbol-count"))
            symbolCount = (int) attr.GetLong();

        // Read basic information
        else if (name == wxT("bullet-font"))
            m_bulletFont = attr.GetString();

        attr.MakeNull();
    }

    int i;
    for (i = 0; i < symbolCount; i++)
    {
        wxString symbolName, symbolValue;
        while (helper.Read(attr))
        {
            wxString name(attr.GetName());
            if (name == wxT("symbol-name"))
                symbolName = attr.GetString();
            else if (name == wxT("symbol-value"))
                symbolValue = attr.GetString();

            attr.MakeNull();
        }
        AddBullet(symbolName, symbolValue);
    }

    return true;
}

void wxBulletInfo::Clear()
{
    m_bulletFont.empty();
    m_standardBulletNames.Clear();
    m_standardBulletSymbols.Clear();
}

void wxBulletInfo::AddBullet(const wxString& name, const wxString& symbol)
{
    m_standardBulletNames.Add(name);
    m_standardBulletSymbols.Add(symbol);
}

wxString wxBulletInfo::FindBulletSymbolForName(const wxString& name) const
{
    int idx = m_standardBulletNames.Index(name);
    if (idx != wxNOT_FOUND)
        return m_standardBulletSymbols[idx];
    else
        return wxEmptyString;
}

// Make the bookmark/anchor valid
// See better version in DataUtilities::RemoveAccents

#if 0
#define AddCharMapping(a, b) { s_from.Add(a); s_to.Add(b); }

bool wxRichTextRemoveAccents(wxString& str)
{
    static wxArrayInt s_from;
    static wxArrayString s_to;
    if (s_from.GetCount() == 0)
    {
        // French

        AddCharMapping(224, wxT("a"));      // a grave
        AddCharMapping(226, wxT("a"));      // a hat
        AddCharMapping(228, wxT("ae"));      // a dots
        AddCharMapping(232, wxT("e"));      // e grave
        AddCharMapping(233, wxT("e"));      // e acute
        AddCharMapping(234, wxT("e"));      // e hat
        AddCharMapping(235, wxT("e"));      // e dots
        AddCharMapping(238, wxT("i"));      // i hat
        AddCharMapping(239, wxT("i"));      // i dots
        AddCharMapping(244, wxT("o"));      // o hat
        AddCharMapping(156, wxT("oe"));      // oe
        AddCharMapping(249, wxT("u"));      // u grave
        AddCharMapping(251, wxT("u"));      // u hat
        AddCharMapping(252, wxT("ue"));      // u dots
        AddCharMapping(255, wxT("y"));      // y dots
        AddCharMapping(199, wxT("C"));      // C cedilla
        AddCharMapping(231, wxT("c"));      // c cedilla

        AddCharMapping(192, wxT("A"));      // A grave
        AddCharMapping(194, wxT("A"));      // A hat
        AddCharMapping(196, wxT("AE"));      // A dots
        AddCharMapping(200, wxT("E"));      // E grave
        AddCharMapping(201, wxT("E"));      // E acute
        AddCharMapping(202, wxT("E"));      // E hat
        AddCharMapping(203, wxT("E"));      // E dots
        AddCharMapping(206, wxT("I"));      // I hat
        AddCharMapping(207, wxT("I"));      // I dots
        AddCharMapping(212, wxT("O"));      // O hat
        AddCharMapping(140, wxT("OE"));      // OE
        AddCharMapping(217, wxT("U"));      // U grave
        AddCharMapping(219, wxT("U"));      // U hat
        AddCharMapping(220, wxT("UE"));      // U dots
        AddCharMapping(159, wxT("Y"));      // Y dots

        // German

        AddCharMapping(246, wxT("oe"));      // o dots
        AddCharMapping(214, wxT("OE"));      // O dots
        AddCharMapping(223, wxT("ss"));      // ss

        // Italian

        AddCharMapping(236, wxT("i"));      // i grave
        AddCharMapping(204, wxT("I"));      // I grave
        AddCharMapping(242, wxT("o"));      // o grave
        AddCharMapping(210, wxT("O"));      // O grave

        // Spanish

        AddCharMapping(225, wxT("a"));      // a acute
        AddCharMapping(193, wxT("A"));      // A acute
        AddCharMapping(243, wxT("o"));      // o acute
        AddCharMapping(211, wxT("O"));      // O acute
        AddCharMapping(250, wxT("u"));      // u acute
        AddCharMapping(218, wxT("U"));      // U acute
        AddCharMapping(241, wxT("n"));      // n tilde
        AddCharMapping(209, wxT("N"));      // N tilde
        AddCharMapping(191, wxT(""));      // Upside-down question mark
        AddCharMapping(161, wxT(""));      // Upside-down exclamation mark
        AddCharMapping(171, wxT(""));      // <<
        AddCharMapping(187, wxT(""));      // >>
    }

    size_t i;
    bool changed = false;
    wxString str2;
    str2.Alloc(str.Length());
    for (i = 0; i < str.Length(); i++)
    {
        int ch = (int) str[i];
        int idx = s_from.Index(ch);
        if (idx != -1)
        {
            str2 += s_to[idx];
            changed = true;
            //str[i] = (wxChar) s_to[idx];
        }
        else
            str2 += (wxChar) ch;
    }

    if (changed)
        str = str2;

    return true;
}
#endif

// Make the bookmark valid
bool wxMakeBookmarkValid(wxString& bookmark)
{
    if (bookmark.IsEmpty())
        return false;

    wxASSERT(bookmark.Find(wxT("#")) == wxNOT_FOUND);

    if (!wxIsalpha(bookmark[0]))
        bookmark = wxT("a_") + bookmark;

    bookmark = DataUtilities::RemoveAccents(bookmark);
    //wxRichTextRemoveAccents(bookmark);

    bookmark.Replace(wxT(" "), wxT("_"));
    bookmark.Replace(wxT("&amp;"), wxT("_"));
    bookmark.Replace(wxT("&"), wxT("_"));
    bookmark.Replace(wxT("\""), wxT("_"));
    bookmark.Replace(wxT("'"), wxT("_"));

    size_t i;
    for (i = 0; i < bookmark.Length(); i++)
    {
        wxChar ch = bookmark[i];
        if (!wxIsalnum(ch) && ch != wxT('-') && ch != wxT('_'))
        {
            bookmark[i] = wxT('_');
        }
    }

    return true;
}

// Validate bookmark
bool wxRichTextBookmarkIsValid(const wxString& bookmark, wxString& msg)
{
    size_t i;
    for (i = 0; i < bookmark.Length(); i++)
    {
        wxChar ch = bookmark[i];
        if (!wxIsalnum(ch) && ch != wxT('-') && ch != wxT('_'))
        {
            msg = wxString::Format(wxT("Sorry, '%c' is not allowed."), ch);
            return false;
        }
    }
    return true;
}

#if wxCHECK_VERSION(2,9,0)
// Compatibility with 2.8 - put in 2.9
bool wxTextAttrEqPartial(const wxRichTextAttr& attr1, const wxRichTextAttr& attr2, long flags)
{
    wxRichTextAttr attr3(attr2);
    attr3.SetFlags(flags);
    return attr1.EqPartial(attr3);
}
#endif

// Convert to wxImageBlock, leaving the original rich text image block nulled.
bool wxRichTextConvertToImageBlock(wxRichTextImageBlock& richTextImageBlock, wxImageBlock& imageBlock, bool nullOriginal)
{
    if (richTextImageBlock.GetData())
    {
        imageBlock.SetData(richTextImageBlock.GetData());
        imageBlock.SetDataSize(richTextImageBlock.GetDataSize());
        imageBlock.SetImageType(richTextImageBlock.GetImageType());

        if (nullOriginal)
        {
            richTextImageBlock.SetData(NULL);
            richTextImageBlock.SetDataSize(0);
            richTextImageBlock.SetImageType(wxBITMAP_TYPE_ANY);
        }

        return true;
    }
    else
        return false;
}

// Convert from wxImageBlock, leaving the original image block nulled.
bool wxRichTextConvertFromImageBlock(wxImageBlock& imageBlock, wxRichTextImageBlock& richTextImageBlock, bool nullOriginal)
{
    if (imageBlock.GetData())
    {
        richTextImageBlock.SetData(imageBlock.GetData());
        richTextImageBlock.SetDataSize(imageBlock.GetDataSize());
        richTextImageBlock.SetImageType((wxBitmapType) imageBlock.GetImageType());

        if (nullOriginal)
        {
            imageBlock.SetData(NULL);
            imageBlock.SetDataSize(0);
            imageBlock.SetImageType(wxBITMAP_TYPE_ANY);
        }

        return true;
    }
    else
        return false;
}

// Null the image block without deleting the data
bool wxRichTextImageBlockNull(wxRichTextImageBlock& richTextImageBlock)
{
    richTextImageBlock.SetData(NULL);
    richTextImageBlock.SetDataSize(0);
    richTextImageBlock.SetImageType(wxBITMAP_TYPE_ANY);
    return true;
}

// Copy from wxImageBlock
bool wxRichTextCopyFromImageBlock(const wxImageBlock& imageBlock, wxRichTextImageBlock& richTextImageBlock)
{
    if (imageBlock.GetData())
    {
        richTextImageBlock.SetDataSize(imageBlock.GetDataSize());
        if (richTextImageBlock.GetDataSize() == 0)
            return false;

        richTextImageBlock.SetData(new unsigned char[imageBlock.GetDataSize()]);
        unsigned int i;
        for (i = 0; i < imageBlock.GetDataSize(); i++)
            richTextImageBlock.GetData()[i] = imageBlock.GetData()[i];

        richTextImageBlock.SetImageType((wxBitmapType) imageBlock.GetImageType());
        return true;
    }
    else
        return false;
}

// Copy to wxImageBlock
bool wxRichTextCopyToImageBlock(const wxRichTextImageBlock& richTextImageBlock, wxImageBlock& imageBlock)
{
    if (richTextImageBlock.GetData())
    {
        imageBlock.SetDataSize(richTextImageBlock.GetDataSize());
        if (imageBlock.GetDataSize() == 0)
            return false;

        imageBlock.SetData(new unsigned char[richTextImageBlock.GetDataSize()]);
        unsigned int i;
        for (i = 0; i < richTextImageBlock.GetDataSize(); i++)
            imageBlock.GetData()[i] = richTextImageBlock.GetData()[i];

        imageBlock.SetImageType(richTextImageBlock.GetImageType());
        return true;
    }
    else
        return false;
}

bool wxRichTextBinaryIO::Load(wxInputStream& stream, wxDataInputStreamEx& dataStream)
{
    if (!stream.IsOk() || !m_buffer)
        return false;

    m_buffer->ResetAndClearCommands();
    m_buffer->Clear();

    bool success = true;

    wxDataStreamHelper helper(stream, dataStream);
    LoadObject(stream, dataStream, helper, NULL);

    return success;
}

bool wxRichTextBinaryIO::Save(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    if (!stream.IsOk() || !m_buffer)
        return false;

    wxDataStreamHelper helper(stream, dataStream);

    SaveObject(stream, dataStream, helper, m_buffer);

    return true;
}

bool wxRichTextBinaryIO::SaveObject(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj)
{
    helper.Write(GetObjectName(obj), wxT("richtext-object-class"));
#ifdef wxHAVE_RICHTEXT2
    helper.Write(obj->IsShown(), wxT("richtext-is-shown"));
    //helper.Write(obj->GetId(), wxT("richtext-id"));
#endif

    wxRichTextCompositeObject* composite = wxDynamicCast(obj, wxRichTextCompositeObject);
    if (composite)
        helper.Write((int) composite->GetChildCount(), wxT("richtext-child-count"));

    if (!obj->GetParent())
    {
        wxRichTextBuffer* buffer = wxDynamicCast(obj, wxRichTextBuffer);
        if (buffer)
        {
            helper.Write(buffer->GetPartialParagraph(), wxT("richtext-is-partial-paragraph"));
            helper.Write(wxRichTextBinaryIOCurrentVersion, wxT("binary-io-version"));
        }
    }

    if (GetIncludeStyleSheet() && !obj->GetParent())
    {
        wxRichTextBuffer* buffer = wxDynamicCast(obj, wxRichTextBuffer);
        if (buffer && buffer->GetStyleSheet())
        {
            helper.Write(wxString(), wxT("richtext-style-sheet"));
            RichTextUtilities::WriteRichTextStyleSheet(buffer->GetStyleSheet(), stream, dataStream);
        }
    }

#ifdef wxHAVE_RICHTEXT2
    size_t i;
    for (i = 0; i < obj->GetProperties().GetCount(); i++)
    {
        helper.Write(obj->GetProperties().GetProperties()[i]);
    }
#endif

    helper.WriteEnd();

    // Paragraphs must have parents
    wxASSERT(!obj->IsKindOf(CLASSINFO(wxRichTextParagraph)) || (obj->GetParent() != NULL));

    // Write attributes - but not if the top-level object
    if (obj->GetParent())
        SaveAttributes(stream, dataStream, helper, obj);
    helper.WriteEnd();

    // Write specific object data, e.g. text, image
    SaveObjectData(stream, dataStream, helper, obj);

    if (composite)
    {
        wxRichTextObjectList::compatibility_iterator node = composite->GetChildren().GetFirst();
        while (node)
        {
            wxRichTextObject* child = node->GetData();

            SaveObject(stream, dataStream, helper, child);

            node = node->GetNext();
        }
    }

    return true;
}

bool wxRichTextBinaryIO::SaveAttributes(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj)
{
    RichTextUtilities::WriteRichTextAttributes(obj->GetAttributes(), stream, dataStream, true);
#ifdef wxHAVE_RICHTEXT2
    RichTextUtilities::WriteRichTextBoxAttributes(obj->GetAttributes(), stream, dataStream, true);
#endif
    return true;
}

bool wxRichTextBinaryIO::SaveObjectData(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    if (obj->IsKindOf(CLASSINFO(wxRichTextImageField)))
    {
        wxRichTextImageField* imageObj = wxDynamicCast(obj, wxRichTextImageField);
        if (imageObj->GetImageBlock().IsOk())
        {
            helper.Write(imageObj->GetImageBlock().GetImageType(), wxT("image-type"));
            helper.Write((int) imageObj->GetImageBlock().GetDataSize(), wxT("image-data-size"));
            helper.Write(wxString(), wxT("image-data"));
            imageObj->GetImageBlock().WriteBlock(stream, imageObj->GetImageBlock().GetData(), imageObj->GetImageBlock().GetDataSize());
        }
        helper.Write(imageObj->GetOriginalImageSize().GetWidth(), wxT("image-original-width"));
        helper.Write(imageObj->GetOriginalImageSize().GetHeight(), wxT("image-original-height"));

        // Write extra XML formats
        size_t i;
        for (i = 0; i < imageObj->GetXMLContentTypes().GetCount(); i++)
        {
            const wxString& xmlType = imageObj->GetXMLContentTypes()[i];
            const wxString& xml = imageObj->GetXMLContent()[i];

            if (!xmlType.IsEmpty() && !xml.IsEmpty())
            {
                wxString attrName = wxT("image-xml-");
                attrName += xmlType;
                helper.Write(xml, attrName);
            }
        }

        helper.WriteEnd();
    }
    else if (obj->IsKindOf(CLASSINFO(wxRichTextField)))
    {
        // FieldType is already handled by properties.
        // But always write the end marker.
        helper.WriteEnd();
    }
    else if (obj->IsKindOf(CLASSINFO(wxRichTextTable)))
    {
        wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);
        helper.Write(table->GetRowCount(), wxT("table-row-count"));
        helper.Write(table->GetColumnCount(), wxT("table-col-count"));
        helper.WriteEnd();
    }
    else if (obj->IsKindOf(CLASSINFO(wxRichTextCell)))
    {
        wxRichTextCell* cell = wxDynamicCast(obj, wxRichTextCell);
        wxUnusedVar(cell);
        // Not using this any more, reverting to old property-based spans.
#if 0
        helper.Write(cell->GetColSpan(), wxT("cell-col-span"));
        helper.Write(cell->GetRowSpan(), wxT("cell-row-span"));
#endif
        helper.WriteEnd();
    }
    else
#endif
    if (obj->IsKindOf(CLASSINFO(wxRichTextImage)))
    {
        wxRichTextImage* imageObj = wxDynamicCast(obj, wxRichTextImage);
#if !defined(wxHAVE_RICHTEXT2) && !wxCHECK_VERSION(2,9,0)
        if (!imageObj->GetImageBlock().IsOk())
            imageObj->MakeBlock();
#endif
        if (imageObj->GetImageBlock().IsOk())
        {
            helper.Write(imageObj->GetImageBlock().GetImageType(), wxT("image-type"));
            helper.Write((int) imageObj->GetImageBlock().GetDataSize(), wxT("image-data-size"));
            helper.Write(wxString(), wxT("image-data"));
            imageObj->GetImageBlock().WriteBlock(stream, imageObj->GetImageBlock().GetData(), imageObj->GetImageBlock().GetDataSize());
        }
#ifdef wxHAVE_RICHTEXT2
        helper.Write(imageObj->GetOriginalImageSize().GetWidth(), wxT("image-original-width"));
        helper.Write(imageObj->GetOriginalImageSize().GetHeight(), wxT("image-original-height"));
#endif
        helper.WriteEnd();
    }
    else if (obj->IsKindOf(CLASSINFO(wxRichTextPlainText)))
    {
        wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
        helper.Write(textObj->GetText(), wxT("text"));
        helper.WriteEnd();
    }
    else
        // Always write the end marker
        helper.WriteEnd();

    return true;
}

bool wxRichTextBinaryIO::LoadObject(wxInputStream& stream, wxDataInputStreamEx& dataStream, wxDataStreamHelper& helper, wxRichTextCompositeObject* parent)
{
    wxVariant variant;
    wxRichTextObject* obj = NULL;
    int childCount = 0;
    if (!parent)
        obj = m_buffer;

    while (helper.Read(variant))
    {
        if (variant.GetName() == wxT("richtext-object-class"))
        {
            if (!obj && parent)
            {
                wxString objectClass = variant.GetString();
                obj = CreateObject(objectClass);

                if (obj)
                    parent->AppendChild(obj);
            }
        }
        else if (variant.GetName() == wxT("richtext-child-count"))
        {
            childCount = variant.GetInteger();
        }
        else if (variant.GetName() == wxT("binary-io-version"))
        {
            m_binaryIOVersion = variant.GetInteger();
        }
        else if (variant.GetName() == wxT("richtext-style-sheet"))
        {
            wxRichTextStyleSheet* sheet = new wxRichTextStyleSheet;
            RichTextUtilities::ReadRichTextStyleSheet(sheet, stream, dataStream, true);

            if (GetIncludeStyleSheet())
            {
                // If there's already a style sheet, don't risk deleting it;
                // simply change it and delete the just-read sheet.
                if (m_buffer->GetStyleSheet())
                {
                    * (m_buffer->GetStyleSheet()) = * sheet;
                    delete sheet;
                }
                else
                    // Calling code must delete the sheet
                    m_buffer->SetStyleSheet(sheet);
            }
            else
            {
                delete sheet;
            }
        }
        else if (variant.GetName() == wxT("richtext-is-partial-paragraph"))
        {
            m_buffer->SetPartialParagraph(variant.GetBool());
        }
#ifdef wxHAVE_RICHTEXT2
        else if (variant.GetName() == wxT("richtext-is-shown"))
        {
            if (obj)
                obj->Show(variant.GetBool());
        }
        else if (variant.GetName() == wxT("richtext-id"))
        {
            if (obj)
                obj->GetProperties().SetProperty(wxT("Id"), variant.GetString());
        }
#endif
        else
        {
#ifdef wxHAVE_RICHTEXT2
            if (obj)
                obj->GetProperties().SetProperty(variant);
#endif
        }

        variant.MakeNull();
    }

    if (!obj)
        return false;

    // This will eat the final end marker, so don't eat a further one
    LoadAttributes(stream, dataStream, helper, obj);

    LoadObjectData(stream, dataStream, helper, obj);

    if (childCount > 0)
    {
        wxRichTextCompositeObject* composite = wxDynamicCast(obj, wxRichTextCompositeObject);
        if (composite)
        {
            int i;
            for (i = 0; i < childCount; i++)
            {
                if (!LoadObject(stream, dataStream, helper, composite))
                    return false;
            }
        }
    }

    ObjectLoadPostProcessing(stream, dataStream, helper, obj);

    return true;
}

bool wxRichTextBinaryIO::LoadAttributes(wxInputStream& stream, wxDataInputStreamEx& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    return RichTextUtilities::ReadRichTextAttributes(obj->GetAttributes(), stream, dataStream, true);
#else
    wxRichTextAttr attr(obj->GetAttributes());
    bool success = RichTextUtilities::ReadRichTextAttributes(attr, stream, dataStream, true);
    obj->GetAttributes() = attr;
    return success;
#endif
}

bool wxRichTextBinaryIO::LoadObjectData(wxInputStream& stream, wxDataInputStreamEx& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    if (obj->IsKindOf(CLASSINFO(wxRichTextImageField)))
    {
        wxRichTextImageField* imageObj = wxDynamicCast(obj, wxRichTextImageField);
        wxVariant variant;
        int imageSize = 0;
#ifdef wxHAVE_RICHTEXT2
        wxSize originalImageSize;
#endif
        while (helper.Read(variant))
        {
            wxString name = variant.GetName();
            if (name == wxT("image-type"))
            {
                imageObj->GetImageBlock().SetImageType((wxBitmapType) (int) variant.GetLong());
            }
            else if (name == wxT("image-data-size"))
            {
                imageSize = (int) variant.GetLong();
            }
            else if (name == wxT("image-data"))
            {
                if (imageSize > 0)
                {
                    imageObj->GetImageBlock().SetData(imageObj->GetImageBlock().ReadBlock(stream, imageSize));
                    imageObj->GetImageBlock().SetDataSize(imageSize);
                }
            }
            else if (name == wxT("image-original-width"))
            {
                originalImageSize.x = (int) variant.GetLong();
            }
            else if (name == wxT("image-original-height"))
            {
                originalImageSize.y = (int) variant.GetLong();
            }
            else if (name.Find(wxT("image-xml-")) == 0)
            {
                wxString attrType = name.Mid(10);
                imageObj->SetXML(variant.GetString(), attrType);
            }

            variant.MakeNull();
        }

        imageObj->SetOriginalImageSize(originalImageSize);
        imageObj->UpdateAttributesForKindOfContent();
    }
    else if (obj->IsKindOf(CLASSINFO(wxRichTextField)))
    {
        if (GetBinaryIOVersion() > 0)
        {
            // FieldType is already handled by properties
            wxVariant variant;
            while (helper.Read(variant))
            {
                variant.MakeNull();
            }
        }
    }
    else if (obj->IsKindOf(CLASSINFO(wxRichTextTable)))
    {
        wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);
        wxVariant variant;
        while (helper.Read(variant))
        {
            wxString name = variant.GetName();
            if (name == wxT("table-row-count"))
                table->SetRowCount(variant.GetInteger());
            else if (name == wxT("table-col-count"))
                table->SetColumnCount(variant.GetInteger());

            variant.MakeNull();
        }
        RichTextUtilities::RemoveInvalidBoxAttributes(obj->GetAttributes());
    }
    else if (obj->IsKindOf(CLASSINFO(wxRichTextCell)))
    {
        wxRichTextCell* cell = wxDynamicCast(obj, wxRichTextCell);
        wxVariant variant;
        while (helper.Read(variant))
        {
            wxString name = variant.GetName();
            // Compatibility only
            if (name == wxT("cell-col-span"))
                cell->SetColSpan(variant.GetInteger());
            else if (name == wxT("cell-row-span"))
                cell->SetRowSpan(variant.GetInteger());
            variant.MakeNull();
        }
        RichTextUtilities::RemoveInvalidBoxAttributes(obj->GetAttributes());
        // Actually, we're reverting to old style to be compatible with wx3.0.
#if 0
        // Check old style of storage
        if (cell->GetProperties().HasProperty(wxT("colspan")))
        {
            cell->SetColSpan((int) cell->GetProperties().GetPropertyLong(wxT("colspan")));
            cell->GetProperties().Remove(wxT("colspan"));
        }
        if (cell->GetProperties().HasProperty(wxT("rowspan")))
        {
            cell->SetRowSpan((int) cell->GetProperties().GetPropertyLong(wxT("rowspan")));
            cell->GetProperties().Remove(wxT("rowspan"));
        }
#endif
    }
    else if (obj->GetClassInfo() == CLASSINFO(wxRichTextBox))
    {
        // Always eat an end-of-attributes marker
        if (GetBinaryIOVersion() > 0)
        {
            // FieldType is already handled by properties
            wxVariant variant;
            while (helper.Read(variant))
            {
                variant.MakeNull();
            }
        }
        RichTextUtilities::RemoveInvalidBoxAttributes(obj->GetAttributes());
    }
    else
#endif
    if (obj->IsKindOf(CLASSINFO(wxRichTextImage)))
    {
        wxRichTextImage* imageObj = wxDynamicCast(obj, wxRichTextImage);
        wxVariant variant;
        int imageSize = 0;
#ifdef wxHAVE_RICHTEXT2
        wxSize originalImageSize;
#endif
        while (helper.Read(variant))
        {
            wxString name = variant.GetName();
            if (name == wxT("image-type"))
            {
                imageObj->GetImageBlock().SetImageType((wxBitmapType) (int) variant.GetLong());
            }
            else if (name == wxT("image-data-size"))
            {
                imageSize = (int) variant.GetLong();
            }
            else if (name == wxT("image-data"))
            {
                if (imageSize > 0)
                {
                    imageObj->GetImageBlock().SetData(imageObj->GetImageBlock().ReadBlock(stream, imageSize));
                    imageObj->GetImageBlock().SetDataSize(imageSize);
                }
            }
#ifdef wxHAVE_RICHTEXT2
            else if (name == wxT("image-original-width"))
            {
                originalImageSize.x = (int) variant.GetLong();
            }
            else if (name == wxT("image-original-height"))
            {
                originalImageSize.y = (int) variant.GetLong();
            }
#endif

            variant.MakeNull();
            
#if wxHAVE_RICHTEXT2
            RichTextUtilities::RemoveInvalidBoxAttributes(obj->GetAttributes());
#endif
        }

#ifdef wxHAVE_RICHTEXT2
        imageObj->SetOriginalImageSize(originalImageSize);
#endif
    }
    else if (obj->IsKindOf(CLASSINFO(wxRichTextPlainText)))
    {
        wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
        wxVariant variant;
        while (helper.Read(variant))
        {
            wxString name = variant.GetName();
            if (name == wxT("text"))
                textObj->SetText(variant.GetString());

            variant.MakeNull();
        }
    }
    else
    {
        // Always eat an end-of-attributes marker
        if (GetBinaryIOVersion() > 0)
        {
            // FieldType is already handled by properties
            wxVariant variant;
            while (helper.Read(variant))
            {
                variant.MakeNull();
            }
        }
    }

    return true;
}

bool wxRichTextBinaryIO::ObjectLoadPostProcessing(wxInputStream& stream, wxDataInputStreamEx& dataStream, wxDataStreamHelper& helper, wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    if (obj->GetClassInfo() == CLASSINFO(wxRichTextTable))
    {
        wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);
        table->GetCells().Add(wxRichTextObjectPtrArray(), table->GetRowCount());
        int i, j;
        for (i = 0; i < table->GetRowCount(); i++)
        {
            wxRichTextObjectPtrArray& colArray = table->GetCells()[i];
            for (j = 0; j < table->GetColumnCount(); j++)
            {
                int idx = i * table->GetColumnCount() + j;
                if (idx < (int) table->GetChildren().GetCount())
                {
                    wxRichTextCell* cell = wxDynamicCast(table->GetChildren().Item(idx)->GetData(), wxRichTextCell);
                    if (cell)
                        colArray.Add(cell);
                }
            }
        }
    }
#endif
    return true;
}

wxString wxRichTextBinaryIO::GetObjectName(wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    return obj->GetXMLNodeName();
#else
    if (obj->IsKindOf(CLASSINFO(wxRichTextImage)))
        return wxT("image");
    else if (obj->IsKindOf(CLASSINFO(wxRichTextParagraph)))
        return wxT("paragraph");
    else if (obj->IsKindOf(CLASSINFO(wxRichTextPlainText)))
        return wxT("text");
    else if (obj->IsKindOf(CLASSINFO(wxRichTextBuffer)))
        return wxT("buffer");
    else
        return wxT("unknown");
#endif
}

wxRichTextObject* wxRichTextBinaryIO::CreateObject(const wxString& name)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextXMLHandler handler;
    return handler.CreateObjectForXMLName(NULL /* not used */, name);
#else
    if (name == wxT("image"))
        return new wxRichTextImage;
    else if (name == wxT("paragraph"))
        return new wxRichTextParagraph;
    else if (name == wxT("text"))
        return new wxRichTextPlainText;
    else
        return NULL;
#endif
}

void wxRichTextBinaryStorage::Clear()
{
    if (m_data)
    {
        delete[] m_data;
        m_data = NULL;
    }
    m_dataSize = 0;
}

void wxRichTextBinaryStorage::Copy(const wxRichTextBinaryStorage& storage)
{
    Clear();

    if (storage.m_data && storage.m_dataSize > 0)
    {
        m_dataSize = storage.m_dataSize;
        m_data = new unsigned char[m_dataSize];
        int i;
        for (i = 0; i < m_dataSize; i++)
            m_data[i] = storage.m_data[i];
    }
}

bool wxRichTextBinaryStorage::ToBuffer(wxRichTextBuffer& buffer, bool includeSheet) const
{
    if (m_data && m_dataSize > 0)
    {
        wxMemoryInputStream stream(m_data, m_dataSize);
        wxDataInputStreamEx dataStream(stream);

        wxRichTextBinaryIO helper(& buffer);
        helper.SetIncludeStyleSheet(includeSheet);
    
        if (helper.Load(stream, dataStream))
        {
            return true;
        }
    }

    return false;
}

// For some reason, using a buffered output stream actually slows performance down
// by a factor of 2 or so. Maybe there are more calls, or reallocating by 1024 is more
// expensive? Very odd.
#define USE_BUFFERED_OUTPUT_STREAM 1

bool wxRichTextBinaryStorage::FromBuffer(const wxRichTextBuffer& buffer, bool includeSheet)
{
    Clear();

    wxMemoryOutputStream stream;
#if USE_BUFFERED_OUTPUT_STREAM
    wxBigBufferedOutputStream bufferedStream(stream);
    wxDataOutputStream dataStream(bufferedStream);
#else
    wxDataOutputStream dataStream(stream);
#endif

    wxRichTextBinaryIO helper((wxRichTextBuffer*) & buffer);
    helper.SetIncludeStyleSheet(includeSheet);
    
#if USE_BUFFERED_OUTPUT_STREAM
    if (helper.Save(bufferedStream, dataStream))
#else
    if (helper.Save(stream, dataStream))
#endif
    {
#if USE_BUFFERED_OUTPUT_STREAM
        bufferedStream.Sync();
#endif
        if (stream.GetSize() > 0)
        {
            int size = stream.GetSize();
            int size2 = stream.GetOutputStreamBuffer()->GetIntPosition();
            wxASSERT(size == size2);
            wxUnusedVar(size2);

            m_dataSize = size;
            m_data = new unsigned char[size];
            stream.CopyTo(m_data, size);

            return true;
        }
    }
#if USE_BUFFERED_OUTPUT_STREAM
    else
        // Make sure the buffered stream destructor doesn't try to access the memory stream
        bufferedStream.Sync();
#endif

    return false;
}

bool wxRichTextBinaryStorage::ToAttr(wxRichTextAttr& attr)
{
    if (m_data && m_dataSize > 0)
    {
        wxMemoryInputStream stream(m_data, m_dataSize);
        wxDataInputStreamEx dataStream(stream);

        return RichTextUtilities::ReadRichTextAttributes(attr, stream, dataStream, true);
    }

    return false;
}

bool wxRichTextBinaryStorage::FromAttr(const wxRichTextAttr& attr)
{
    Clear();

    wxMemoryOutputStream stream;
    wxDataOutputStream dataStream(stream);

    RichTextUtilities::WriteRichTextAttributes(attr, stream, dataStream);
#ifdef wxHAVE_RICHTEXT2
    RichTextUtilities::WriteRichTextBoxAttributes(attr, stream, dataStream);
#endif

    wxDataStreamHelper helper(stream, dataStream);
    helper.WriteEnd();
    
    if (stream.GetSize() > 0)
    {
        int size = stream.GetSize();
        int size2 = stream.GetOutputStreamBuffer()->GetIntPosition();
        wxASSERT(size == size2);
        wxUnusedVar(size2);

        m_dataSize = size;
        m_data = new unsigned char[size];
        stream.CopyTo(m_data, size);

        return true;
    }

    return false;
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
bool wxRichTextBinaryStorage::ToAdvancedAttr(wxRichTextAdvancedAttr& attr)
{
    if (m_data && m_dataSize > 0)
    {
        wxMemoryInputStream stream(m_data, m_dataSize);
        wxDataInputStreamEx dataStream(stream);
        wxDataStreamHelper helper(stream, dataStream);

        wxRichTextProperties properties;
        wxVariant var;
        while (helper.Read(var))
        {
            properties.GetProperties().Add(var);

            var.MakeNull();
        }

        attr.CopyFrom(properties);

        return true;
    }

    return false;
}

bool wxRichTextBinaryStorage::FromAdvancedAttr(const wxRichTextAdvancedAttr& attr)
{
    Clear();

    wxMemoryOutputStream stream;
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    wxRichTextProperties properties;
    attr.CopyTo(properties);
    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        helper.Write(properties[i]);
    }

    helper.WriteEnd();
    
    if (stream.GetSize() > 0)
    {
        int size = stream.GetSize();
        int size2 = stream.GetOutputStreamBuffer()->GetIntPosition();
        wxASSERT(size == size2);
        wxUnusedVar(size2);

        m_dataSize = size;
        m_data = new unsigned char[size];
        stream.CopyTo(m_data, size);

        return true;
    }

    return false;
}
#endif

wxString wxRichTextBinaryStorage::ToHexString() const
{
    if (!m_data || (m_dataSize == 0))
        return wxEmptyString;

    wxString hexStr;
    wxStringOutputStream stream(& hexStr);

    const int bufSize = 512;
    char buf[bufSize+1];

    int left = m_dataSize;
    int n, i, j;
    j = 0;
    while (left > 0)
    {
        if (left*2 > bufSize)
        {
            n = bufSize; left -= (bufSize/2);
        }
        else
        {
            n = left*2; left = 0;
        }

        char* b = buf;
        for (i = 0; i < (n/2); i++)
        {
            wxRichTextDecToHex(m_data[j], b);
            b += 2; j ++;
        }

        buf[n] = 0;
        stream.Write((const char*) buf, n);
    }

    return hexStr;
}

bool wxRichTextBinaryStorage::FromHexString(const wxString& hexStr)
{
    Clear();

    if (hexStr.IsEmpty())
        return true;

    const wxChar* hexData = hexStr.c_str();
    int hexPtr = 0;

    m_dataSize = hexStr.Length()/2;
    m_data = new unsigned char[m_dataSize];
    int dataPtr = 0;

    wxChar str[2];
    int i;
    for (i = 0; i < m_dataSize; i ++)
    {
        str[0] = hexData[hexPtr];
        hexPtr ++;

        str[1] = hexData[hexPtr];
        hexPtr ++;

        unsigned char b = wxRichTextHexToDec(str);
        m_data[dataPtr] = b;
        dataPtr ++;
    }

    return true;
}

// Write to a stream
bool wxRichTextBinaryStorage::Write(wxOutputStream& stream) const
{
    wxDataOutputStream dataStream(stream);
    return Write(stream, dataStream);
}

bool wxRichTextBinaryStorage::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    dataStream << (wxUint32) m_dataSize;

    if (m_dataSize > 0)
        return WriteBlock(stream, m_data, m_dataSize);
    else
        return false;
}

// Read from a stream
bool wxRichTextBinaryStorage::Read(wxInputStream& stream)
{
    wxDataInputStream dataStream(stream);
    return Read(stream, dataStream);
}

bool wxRichTextBinaryStorage::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    if (m_data)
        delete[] m_data;
    m_data = NULL;

    wxUint32 dataSize;
    dataStream >> dataSize;
    m_dataSize = dataSize;

    if (m_dataSize > 0)
        m_data = ReadBlock(stream, m_dataSize);
    return (m_data != NULL);
}

// Allocate and read from stream as a block of memory
unsigned char* wxRichTextBinaryStorage::ReadBlock(wxInputStream& stream, size_t size)
{
    unsigned char* block = new unsigned char[size];
    if (!block)
        return NULL;

    stream.Read(block, size);

    return block;
}

// Write memory block to stream
bool wxRichTextBinaryStorage::WriteBlock(wxOutputStream& stream, unsigned char* block, size_t size)
{
    stream.Write((void*) block, size);
    return stream.IsOk();

}

#if wxUSE_DATAOBJ

/*!
 * The binary data object for a wxRichTextBuffer.
 */

// Name must conform to this pattern for Copy and Paste to work on wxOSX 3.1.3+.
const wxChar *wxRichTextBufferBinaryDataObject::ms_richTextBufferFormatId = wxT("com.anthemion.jutoh.richtextbinary");

wxRichTextBufferBinaryDataObject::wxRichTextBufferBinaryDataObject(wxRichTextBuffer* richTextBuffer, int subtype)
{
    m_subtype = subtype;

    m_richTextBuffer = richTextBuffer;
    if (m_richTextBuffer)
        m_ownsStyleSheet = (m_richTextBuffer->GetStyleSheet() != NULL);
    else
        m_ownsStyleSheet = false;

    // this string should uniquely identify our format, but is otherwise
    // arbitrary
    m_formatRichTextBuffer.SetId(GetRichTextBufferFormatId());

    SetFormat(m_formatRichTextBuffer);
}

wxRichTextBufferBinaryDataObject::~wxRichTextBufferBinaryDataObject()
{
    if (m_ownsStyleSheet && m_richTextBuffer && m_richTextBuffer->GetStyleSheet())
    {
        delete m_richTextBuffer->GetStyleSheet();
        m_richTextBuffer->SetStyleSheet(NULL);
    }
    delete m_richTextBuffer;
}

// after a call to this function, the richTextBuffer is owned by the caller and it
// is responsible for deleting it!
wxRichTextBuffer* wxRichTextBufferBinaryDataObject::GetRichTextBuffer()
{
    wxRichTextBuffer* richTextBuffer = m_richTextBuffer;
    m_richTextBuffer = NULL;
    m_ownsStyleSheet = false;

    return richTextBuffer;
}

#ifdef wxHAVE_RICHTEXT2
// Gets the table from the buffer, if any
wxRichTextTable* wxRichTextBufferBinaryDataObject::GetTable(wxRichTextBuffer& buffer)
{
    wxRichTextParagraph* para = wxDynamicCast(buffer.GetChild(0), wxRichTextParagraph);
    if (para)
    {
        return wxDynamicCast(para->GetChild(0), wxRichTextTable);
    }
    return NULL;
}
#endif

wxDataFormat wxRichTextBufferBinaryDataObject::GetPreferredFormat(Direction WXUNUSED(dir)) const
{
    return m_formatRichTextBuffer;
}

size_t wxRichTextBufferBinaryDataObject::GetDataSize() const
{
    if (!m_richTextBuffer)
        return 0;

    wxMemoryOutputStream stream;
    wxDataOutputStream dataStream(stream);

#ifdef wxHAVE_RICHTEXT2
    m_richTextBuffer->GetProperties().SetProperty(wxT("ClipboardSubtype"), (long) m_subtype);
#endif

    wxRichTextBinaryIO binaryIO(m_richTextBuffer, true /* include style sheet if possible */);
    binaryIO.Save(stream, dataStream);

#ifdef wxHAVE_RICHTEXT2
    m_richTextBuffer->GetProperties().Remove(wxT("ClipboardSubtype"));
#endif

    size_t sz = stream.GetLength();

    //wxLogInfo(wxT("wxRichTextBufferBinaryDataObject::GetDataSize: %d"), (int) sz);

    return sz;
}

bool wxRichTextBufferBinaryDataObject::GetDataHere(void *pBuf) const
{
    if (!pBuf || !m_richTextBuffer)
        return false;

    wxMemoryOutputStream stream;
    wxDataOutputStream dataStream(stream);

#ifdef wxHAVE_RICHTEXT2
    m_richTextBuffer->GetProperties().SetProperty(wxT("ClipboardSubtype"), (long) m_subtype);
#endif

    wxRichTextBinaryIO binaryIO(m_richTextBuffer, true /* include style sheet if possible */);
    binaryIO.Save(stream, dataStream);

#ifdef wxHAVE_RICHTEXT2
    m_richTextBuffer->GetProperties().Remove(wxT("ClipboardSubtype"));
#endif
    //wxLogInfo(wxT("wxRichTextBufferBinaryDataObject::GetDataHere: about to copy %d bytes"), (int) stream.GetLength());

    stream.CopyTo((char*) pBuf, stream.GetLength());
    return true;
}

bool wxRichTextBufferBinaryDataObject::SetData(size_t len, const void *buf)
{
    if (m_ownsStyleSheet && m_richTextBuffer && m_richTextBuffer->GetStyleSheet())
    {
        delete m_richTextBuffer->GetStyleSheet();
        m_richTextBuffer->SetStyleSheet(NULL);
    }
    delete m_richTextBuffer;
    m_richTextBuffer = NULL;

    m_richTextBuffer = new wxRichTextBuffer;

    wxMemoryInputStream stream(buf, len);
    wxDataInputStreamEx dataStream(stream);

    wxRichTextBinaryIO binaryIO(m_richTextBuffer, true /* include style sheet if possible */);
    if (!binaryIO.Load(stream, dataStream))
    {
        wxDELETE(m_richTextBuffer);
        //wxLogInfo(wxT("wxRichTextBufferBinaryDataObject::SetData: failed to load."));
        return false;
    }
    else
    {
        if (m_richTextBuffer->GetStyleSheet())
            m_ownsStyleSheet = true;

#ifdef wxHAVE_RICHTEXT2
        if (m_richTextBuffer->GetProperties().HasProperty(wxT("ClipboardSubtype")))
            m_subtype = m_richTextBuffer->GetProperties().GetPropertyLong(wxT("ClipboardSubtype"));

        m_richTextBuffer->GetProperties().Remove(wxT("ClipboardSubtype"));
#endif
        //wxLogInfo(wxT("wxRichTextBufferBinaryDataObject::SetData: successfully loaded."));
        return true;
    }
}

#if wxUSE_NATIVE_CLIPBOARD

#if defined(__WXMAC__) && wxCHECK_VERSION(3,1,0)
const wxChar *wxNativeDataObject::ms_nativeFormatId = wxT("public.native");
#else
const wxChar *wxNativeDataObject::ms_nativeFormatId = wxT("Native");
#endif

wxNativeDataObject::wxNativeDataObject()
{
    Init();
}

void wxNativeDataObject::Init()
{
    m_nativeData = NULL;
    m_nativeDataSize = 0;

    m_formatNative.SetId(GetNativeFormatId());
    SetFormat(m_formatNative);
}

wxNativeDataObject::wxNativeDataObject(size_t sz, void* data)
{
    Init();
    SetNativeData(sz, data);
}

wxNativeDataObject::~wxNativeDataObject()
{
    if (m_nativeDataSize > 0 && m_nativeData)
    {
        delete[] m_nativeData;
        m_nativeDataSize = 0;
    }
}

wxDataFormat wxNativeDataObject::GetPreferredFormat(Direction WXUNUSED(dir)) const
{
    return m_formatNative;
}

size_t wxNativeDataObject::GetDataSize() const
{
    return m_nativeDataSize;
}

bool wxNativeDataObject::GetDataHere(void *pBuf) const
{
    if (m_nativeDataSize > 0)
    {
        memcpy(pBuf, m_nativeData, m_nativeDataSize);
        return true;
    }
    else
        return false;
}

void wxNativeDataObject::SetNativeData(size_t sz, void* data)
{
    SetData(sz, data);
}

bool wxNativeDataObject::SetData(size_t len, const void *buf)
{
    if (m_nativeDataSize > 0 && m_nativeData)
    {
        delete[] m_nativeData;
        m_nativeDataSize = 0;
    }
    m_nativeDataSize = len;
    m_nativeData = new unsigned char[len];
    memcpy(m_nativeData, buf, len);
    return true;
}

#if 0
// Write data to temporary file and return the file name
wxString wxNativeDataObject::WriteFile() const
{
    if (m_nativeDataSize > 0 && m_nativeData)
    {
        wxString tempFilename = wxFileName::CreateTempFileName(wxT("nativedata"));
        if (!tempFilename.IsEmpty())
        {
            wxFileOutputStream stream(tempFilename);
            stream.Write(m_nativeData, m_nativeDataSize);
            return tempFilename;
        }
    }
    return wxEmptyString;
}
#endif

// Write data to temporary file and return the file name,
// but skipping to zip data if possible.
wxString wxNativeDataObject::WriteZipFile() const
{
    int sz = (int) m_nativeDataSize;
    int i = 0;
    char* ptr = (char*) m_nativeData;
    while (sz >= 4 && !(ptr[0] == 0x50 && ptr[1] == 0x4b && ptr[2] == 0x03 && ptr[3] == 0x04))
    {
        i ++;
        sz --;
        ptr ++;
    }

    if (sz > 4)
    {
        wxString tempFilename = wxFileName::CreateTempFileName(wxT("nativedata"));
        if (!tempFilename.IsEmpty())
        {
            wxFileOutputStream stream(tempFilename);
            stream.Write(ptr, (size_t) sz);
            return tempFilename;
        }
    }
    return wxEmptyString;
}

// Returns a pointer to the data at the start of a zip file
char* wxNativeDataObject::FindZipFileData(int& sz) const
{
    sz = (int) m_nativeDataSize;
    int i = 0;
    char* ptr = (char*) m_nativeData;
    while (sz >= 4 && !(ptr[0] == 0x50 && ptr[1] == 0x4b && ptr[2] == 0x03 && ptr[3] == 0x04))
    {
        i ++;
        sz --;
        ptr ++;
    }

    if (sz > 4)
    {
        return ptr;
    }
    else
    {
        sz = 0;
        return NULL;
    }
}

// Is this a zip file?
bool wxNativeDataObject::IsZipFile(const wxString& filename) const
{
    char bytes[4];
    wxFile f;
    if (f.Open(filename))
    {
        f.Read(bytes, 4);
        f.Close();
        if (bytes[0] == 0x50 && bytes[1] == 0x4b && bytes[2] == 0x03 && bytes[3] == 0x04)
            return true;
    }
    return false;
}

// Is this Microsoft Word data?
bool wxNativeDataObject::IsMicrosoftWord() const
{
    if (!m_nativeData || m_nativeDataSize == 0)
        return false;

    wxMemoryInputStream memStream(m_nativeData, m_nativeDataSize);
    wxZipInputStream zipStream(memStream);
    return ZipEntryExists(zipStream, wxT("word/document.xml"));
}

// Does zip file contain the given entry?
bool wxNativeDataObject::ZipEntryExists(const wxString& filename, const wxString& entryName) const
{
    wxFileInputStream fstream(filename);
    wxZipInputStream stream(fstream);

    return ZipEntryExists(stream, entryName);
}

// Does zip file contain the given entry?
bool wxNativeDataObject::ZipEntryExists(wxZipInputStream& stream, const wxString& entryName) const
{
    if (stream.IsOk())
    {
        wxZipEntry* entry = ArchiveUtilities::FindEntry(stream, entryName);
        if (entry)
        {
            delete entry;
            return true;
        }
    }
    return false;
}
#endif
    // wxUSE_NATIVE_CLIPBOARD

#endif
    // wxUSE_DATAOBJ

// Returns keywords that can be used
void wxRichTextDateFormatter::GetPermmissableKeywords(wxArrayString& keywords)
{
    keywords.Add(wxT("$weekday$"));
    keywords.Add(wxT("$weekday-abbrev$"));
    keywords.Add(wxT("$month-name$"));
    keywords.Add(wxT("$month-name-abbrev$"));
    keywords.Add(wxT("$month-number$"));
    keywords.Add(wxT("$month-number-zero-padded$"));
    keywords.Add(wxT("$month-number-space-padded$"));
    keywords.Add(wxT("$year$"));
    keywords.Add(wxT("$day$"));
    keywords.Add(wxT("$day-zero-padded$"));
    keywords.Add(wxT("$day-space-padded$"));
    keywords.Add(wxT("$hour$"));
    keywords.Add(wxT("$hour-zero-padded$"));
    keywords.Add(wxT("$hour-space-padded$"));
    keywords.Add(wxT("$minute$"));
    keywords.Add(wxT("$minute-zero-padded$"));
    keywords.Add(wxT("$minute-space-padded$"));
    keywords.Add(wxT("$second$"));
    keywords.Add(wxT("$second-zero-padded$"));
    keywords.Add(wxT("$second-space-padded$"));
    keywords.Add(wxT("$am-pm$"));
}

#define AddDate(spec, sample) { specs.Add(spec); samples.Add(sample); }

// Gets the default date specs and samples to present in the UI
void wxRichTextDateFormatter::GetDefaultSelections(wxArrayString& specs, wxArrayString& samples)
{
    AddDate(wxT("$year$-$month-number-zero-padded$-$day-zero-padded$"), wxT("2012-02-25"));
    AddDate(wxT("$year$/$month-number-zero-padded$/$day-zero-padded$"), wxT("2012/02/25"));
    AddDate(wxT("$year$"), wxT("2012"));
    AddDate(wxT("$year$-$month-number-zero-padded$"), wxT("2012-02"));
    AddDate(wxT("$day$ $month-name$ $year$"), wxT("23 March 2012"));
    AddDate(wxT("$weekday$, $day$ $month-name$ $year$"), wxT("Wed, 23 March 2012"));
    AddDate(wxT("$year$-$month-number-zero-padded$-$day-zero-padded$ $hour-zero-padded$:$minute-zero-padded$"), wxT("2012-02-25 22:10"));
    AddDate(wxT("$year$-$month-number-zero-padded$-$day-zero-padded$ $hour-zero-padded$:$minute-zero-padded$ $am-pm$"), wxT("2012-02-25 10:10 PM"));
}

// Formats the spec using this date
wxString wxRichTextDateFormatter::FormatDate(const wxDateTime& dateTime, const wxString& spec)
{
    wxString s(spec);

    s.Replace(wxT("$weekday$"), dateTime.Format(wxT("%A")));
    s.Replace(wxT("$weekday-abbrev$"), dateTime.Format(wxT("%a")));
    s.Replace(wxT("$month-name$"), dateTime.Format(wxT("%B")));
    s.Replace(wxT("$month-name-abbrev$"), dateTime.Format(wxT("%b")));
    s.Replace(wxT("$month-number$"), wxString::Format(wxT("%d"), dateTime.GetMonth()+1));
    s.Replace(wxT("$month-number-zero-padded$"), wxString::Format(wxT("%02d"), (int) (dateTime.GetMonth()+1)));
    s.Replace(wxT("$month-number-space-padded$"), wxString::Format(wxT("%2d"), (int) (dateTime.GetMonth()+1)));
    s.Replace(wxT("$year$"), wxString::Format(wxT("%d"), dateTime.GetYear()));
    s.Replace(wxT("$day$"), wxString::Format(wxT("%d"), (int) dateTime.GetDay()));
    s.Replace(wxT("$day-zero-padded$"), wxString::Format(wxT("%02d"), (int) dateTime.GetDay()));
    s.Replace(wxT("$day-space-padded$"), wxString::Format(wxT("%2d"), (int) dateTime.GetDay()));

    int hour = (int) dateTime.GetHour();

    wxString ampm;
    if (dateTime.GetHour() >= 12)
        ampm = wxT("PM");
    else
        ampm = wxT("AM");

    if (s.Find(wxT("$am-pm$")) != wxNOT_FOUND)
    {
        if (hour > 12)
            hour = hour - 12;
    }

    s.Replace(wxT("$hour$"), wxString::Format(wxT("%d"), hour));
    s.Replace(wxT("$hour-zero-padded$"), wxString::Format(wxT("%02d"), hour));
    s.Replace(wxT("$hour-space-padded$"), wxString::Format(wxT("%2d"), hour));
    s.Replace(wxT("$minute$"), wxString::Format(wxT("%d"), (int) dateTime.GetMinute()));
    s.Replace(wxT("$minute-zero-padded$"), wxString::Format(wxT("%02d"), (int) dateTime.GetMinute()));
    s.Replace(wxT("$minute-space-padded$"), wxString::Format(wxT("%2d"), (int) dateTime.GetMinute()));
    s.Replace(wxT("$second$"), wxString::Format(wxT("%d"), (int) dateTime.GetSecond()));
    s.Replace(wxT("$second-zero-padded$"), wxString::Format(wxT("%02d"), (int) dateTime.GetSecond()));
    s.Replace(wxT("$second-space-padded$"), wxString::Format(wxT("%2d"), (int) dateTime.GetSecond()));
    s.Replace(wxT("$am-pm$"), ampm);

    return s;
}

bool wxRichTextDateFormatter::ContainsDate(const wxString& spec)
{
    if (spec.Find(wxT("$year")) != wxNOT_FOUND ||
        spec.Find(wxT("$month")) != wxNOT_FOUND ||
        spec.Find(wxT("$day")) != wxNOT_FOUND ||
        spec.Find(wxT("$weekdate")) != wxNOT_FOUND ||
        spec.Find(wxT("$year")) != wxNOT_FOUND)
        return true;
    else
        return false;
}

bool wxRichTextDateFormatter::ContainsTime(const wxString& spec)
{
    if (spec.Find(wxT("$hour")) != wxNOT_FOUND ||
        spec.Find(wxT("$minute")) != wxNOT_FOUND ||
        spec.Find(wxT("$second")) != wxNOT_FOUND)
        return true;
    else
        return false;

    return false;
}

// Split into date and time specifications
bool wxRichTextDateFormatter::SplitDateTime(const wxString& spec, wxString& date, wxString& time, wxString& sep)
{
    wxArrayInt dateIndexes;
    wxArrayString dateNames(DataUtilities::StringToArray(wxT("$year,$day,$month,$weekday"), wxT(",")));

    wxArrayInt timeIndexes;
    wxArrayString timeNames(DataUtilities::StringToArray(wxT("$hour,$minute,$second,$am-pm"), wxT(",")));

    size_t i;
    for (i = 0; i < dateNames.GetCount(); i++)
    {
        dateIndexes.Add(spec.Find(dateNames[i]));
    }
    for (i = 0; i < timeNames.GetCount(); i++)
    {
        timeIndexes.Add(spec.Find(timeNames[i]));
    }

    // Now find the earliest position of each
    int firstTimePosition = -1, firstDatePosition = -1;
    for (i = 0; i < dateIndexes.GetCount(); i++)
    {
        if (dateIndexes[i] != -1 && (firstDatePosition == -1 || dateIndexes[i] < firstDatePosition))
            firstDatePosition = dateIndexes[i];
    }
    for (i = 0; i < timeIndexes.GetCount(); i++)
    {
        if (timeIndexes[i] != -1 && (firstTimePosition == -1 || timeIndexes[i] < firstTimePosition))
            firstTimePosition = timeIndexes[i];
    }

    sep = wxEmptyString;
    if (firstTimePosition == -1)
    {
        date = spec;
        time = wxEmptyString;
    }
    else if (firstDatePosition == -1)
    {
        time = spec;
        date = wxEmptyString;
    }
    else
    {
        if (firstTimePosition < firstDatePosition)
        {
            time = spec.Mid(0, firstDatePosition);
            date = spec.Mid(firstDatePosition);
            int sepPosition = firstDatePosition;
            while (sepPosition > 0 && spec[sepPosition] != wxT('$'))
                sepPosition --;
            if (sepPosition >= 0)
                sep = spec.Mid(sepPosition, firstDatePosition - sepPosition);
        }
        else
        {
            date = spec.Mid(0, firstTimePosition);
            time = spec.Mid(firstTimePosition);
            int sepPosition = firstTimePosition;
            while (sepPosition > 0 && spec[sepPosition] != wxT('$'))
                sepPosition --;
            if (sepPosition >= 0)
                sep = spec.Mid(sepPosition, firstTimePosition - sepPosition);
        }
    }

    return true;
}

// Create ODT date/time style
wxString wxRichTextDateFormatter::CreateODTStyle(const wxString& spec, const wxString& type, const wxString& name)
{
    wxString xml;

    xml << wxT("<number:") << type;
    xml << wxT(" style:name=\"") << name << wxT("\">");

    wxArrayString components;
    if (wxRichTextDateFormatter::ParseSpec(spec, components))
    {
        size_t i;
        for (i = 0; i < components.GetCount(); i++)
        {
            wxString tag;
            wxString c(components[i]);
            if (c == wxT("$weekday$"))
            {
                xml << wxT("<number:day-of-week number:style=\"long\"/>");
            }
            else if (c == wxT("$weekday-abbrev$"))
            {
                xml << wxT("<number:day-of-week/>");
            }
            else if (c == wxT("$month-name$"))
            {
                xml << wxT("<number:month number:style=\"long\" number:textual=\"true\"/>");
            }
            else if (c == wxT("$month-name-abbrev$"))
            {
                xml << wxT("<number:month number:textual=\"true\"/>");
            }
            else if (c == wxT("$month-number$"))
            {
                xml << wxT("<number:month/>");
            }
            else if (c == wxT("$month-number-zero-padded$"))
            {
                xml << wxT("<number:month number:style=\"long\"/>");
            }
            else if (c == wxT("$month-number-space-padded$"))
            {
                xml << wxT("<number:month/>");
            }
            else if (c == wxT("$year$"))
            {
                // TODO: $year-abbrev$
                xml << wxT("<number:year number:style=\"long\"/>");
            }
            else if (c == wxT("$day$"))
            {
                xml << wxT("<number:day/>");
            }
            else if (c == wxT("$day-zero-padded$"))
            {
                xml << wxT("<number:day number:style=\"long\"/>");
            }
            else if (c == wxT("$day-space-padded$"))
            {
                xml << wxT("<number:day/>");
            }
            else if (c == wxT("$hour$"))
            {
                xml << wxT("<number:hours/>");
            }
            else if (c == wxT("$hour-zero-padded$"))
            {
                xml << wxT("<number:hours number:style=\"long\"/>");
            }
            else if (c == wxT("$hour-space-padded$"))
            {
                xml << wxT("<number:hours/>");
            }
            else if (c == wxT("$minute$"))
            {
                xml << wxT("<number:minutes/>");
            }
            else if (c == wxT("$minute-zero-padded$"))
            {
                xml << wxT("<number:minutes number:style=\"long\"/>");
            }
            else if (c == wxT("$minute-space-padded$"))
            {
                xml << wxT("<number:minutes/>");
            }
            else if (c == wxT("$second$"))
            {
                xml << wxT("<number:seconds/>");
            }
            else if (c == wxT("$second-zero-padded$"))
            {
                xml << wxT("<number:seconds number:style=\"long\"/>");
            }
            else if (c == wxT("$second-space-padded$"))
            {
                xml << wxT("<number:seconds/>");
            }
            else if (c == wxT("$am-pm$"))
            {
                xml << wxT("<number:am-pm/>");
            }
            else
            {
                DataUtilities::ConvertTextToHTML(c);
                xml << wxT("<number:text>") << c << wxT("</number:text>");
            }
        }
    }

    xml << wxT("</number:") << type << wxT(">");

    return xml;
}

// Parse into variables and text strings
bool wxRichTextDateFormatter::ParseSpec(const wxString& spec, wxArrayString& components)
{
    wxString currentText;
    bool haveKeyword = false;
    size_t i;
    for (i = 0; i < spec.Length(); i++)
    {
        wxChar ch = spec[i];
        if (ch == wxT('$'))
        {
            if (!haveKeyword)
            {
                if (!currentText.IsEmpty())
                    components.Add(currentText);
                currentText = wxEmptyString;
                haveKeyword = true;
                currentText += ch;
            }
            else
            {
                currentText += ch;
                components.Add(currentText);
                currentText = wxEmptyString;
                haveKeyword = false;
            }
        }
        else
        {
            currentText += ch;
        }
    }
    if (!currentText.IsEmpty())
        components.Add(currentText);
    return true;
}

// Handles custom paper database

wxPrintPaperDatabase* wxRichTextPaperUtilities::sm_customDatabase = NULL;

wxPrintPaperType* wxRichTextPaperUtilities::FindPaperType(wxPaperSize paperSize, bool alsoStandardDB)
{
    wxPrintPaperType* paperType = NULL;
    if (sm_customDatabase)
        paperType = sm_customDatabase->FindPaperType(paperSize);
    if (!paperType && alsoStandardDB)
        paperType = wxThePrintPaperDatabase->FindPaperType(paperSize);
    return paperType;
}

// Find the paper type for the custom DB, but also the standard DB if specified and not found in
// the custom one.
wxPrintPaperType* wxRichTextPaperUtilities::FindPaperType(const wxString& name, bool alsoStandardDB)
{
    wxPrintPaperType* paperType = NULL;
    if (sm_customDatabase)
        paperType = sm_customDatabase->FindPaperType(name);
    if (!paperType && alsoStandardDB)
        paperType = wxThePrintPaperDatabase->FindPaperType(name);
    return paperType;
}

wxPrintPaperType* wxRichTextPaperUtilities::FindPaperType(const wxSize& sz, bool alsoStandardDB)
{
    wxPrintPaperType* paperType = NULL;
    if (sm_customDatabase)
        paperType = sm_customDatabase->FindPaperType(sz);
    if (!paperType && alsoStandardDB)
        paperType = wxThePrintPaperDatabase->FindPaperType(sz);
    return paperType;
}

// Get all the names and size ids
bool wxRichTextPaperUtilities::EnumerateNames(wxArrayString& paperNames, wxArrayInt& paperIds, bool alsoStandardDB)
{
    size_t i;
    if (sm_customDatabase)
    {
        for (i = 0; i < sm_customDatabase->GetCount(); i++)
        {
            wxPrintPaperType* paperType = sm_customDatabase->Item(i);
            paperNames.Add(paperType->GetName());
            paperIds.Add(paperType->GetId());
        }
    }

    if (alsoStandardDB)
    {
        for (i = 0; i < wxThePrintPaperDatabase->GetCount(); i++)
        {
            wxPrintPaperType* paperType = wxThePrintPaperDatabase->Item(i);
            if (paperNames.Index(paperType->GetName()) == wxNOT_FOUND)
            {
                paperNames.Add(paperType->GetName());
                paperIds.Add(paperType->GetId());
            }
        }
    }

    return true;
}

// Reduce the list to more manageable proportions
bool wxRichTextPaperUtilities::FilterOutNonBookSizes(wxArrayString& paperNames, wxArrayInt& paperIds)
{
    wxASSERT(paperNames.GetCount() == paperIds.GetCount());

    wxArrayString exclude;
    exclude.Add(wxT("envelope"));
    exclude.Add(wxT("postcard"));
    size_t i;
    for (i = 0; i < paperNames.GetCount(); i++)
    {
        bool b = false;
        wxString p(paperNames[i].Lower());
        size_t j;
        for (j = 0; j < exclude.GetCount(); j++)
        {
            if (p.Find(exclude[j]) != wxNOT_FOUND)
            {
                b = true;
                break;
            }
        }
        if (b)
        {
            paperNames.RemoveAt(i);
            paperIds.RemoveAt(i);
            i --;
        }
    }
    return true;
}

// Does this style sheet have style names with accents?
bool RichTextUtilities::StyleSheetHasAccentedStyles(wxRichTextStyleSheet* styleSheet)
{
    wxList styles;
    RichTextUtilities::GetAllStyles(styleSheet, styles);
    size_t i;
    for (i = 0; i < styles.GetCount(); i++)
    {
        wxRichTextStyleDefinition* def = (wxRichTextStyleDefinition*) styles[i];
        if (DataUtilities::RemoveAccents(def->GetName()) != def->GetName())
            return true;
    }

    return false;
}

// Delete the object, and if the paragraph is empty, that too.
bool RichTextUtilities::DeleteObjectAndEmptyParent(wxRichTextObject* obj)
{
    wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
    if (parent)
    {
        parent->RemoveChild(obj, true);
        if (parent->GetChildCount() == 0)
        {
            wxRichTextCompositeObject* grandParent = wxDynamicCast(parent->GetParent(), wxRichTextCompositeObject);
            if (grandParent && grandParent->GetChildCount() > 1)
                grandParent->RemoveChild(parent, true);
        }
        return true;
    }
    return false;
}

/// Set the selection; if the object is a table or box, set the focus inside the container so we can
/// apply operations to it immediately.
bool RichTextUtilities::SetSpecialSelection(wxRichTextCtrl* ctrl, wxRichTextParagraphLayoutBox* container, wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextTable* table = wxDynamicCast(obj, wxRichTextTable);
    wxRichTextBox* box = wxDynamicCast(obj, wxRichTextBox);
    if (table && table->IsShown())
    {
        // Find the first visible cell
        int row, col;
        for (row = 0; row < table->GetRowCount(); row ++)
        {
            for (col = 0; col < table->GetColumnCount(); col ++)
            {
                wxRichTextCell* cell = table->GetCell(row, col);
                if (cell && cell->IsShown())
                {
                    ctrl->SetFocusObject(cell);
                    ctrl->SetInsertionPoint(0);

                    RichTextUtilities::SetSelection(ctrl, table);

                    ctrl->ShowPosition(0);

                    return true;
                }
            }
        }
    }
    else if (box && !box->IsKindOf(CLASSINFO(wxRichTextCell)) && box->IsShown())
    {
        ctrl->SetFocusObject(box);
        ctrl->SetInsertionPoint(0);
        ctrl->ShowPosition(0);
        ctrl->SetSelection(box->GetOwnRange().GetStart(), obj->GetOwnRange().GetEnd()+1);

        return true;
    }
#endif
    
#ifdef wxHAVE_RICHTEXT2
    ctrl->SetFocusObject(container);
#endif

    if (obj != container)
    {
        ctrl->ShowPosition(obj->GetRange().GetStart());
        ctrl->SetSelection(obj->GetRange().GetStart(), obj->GetRange().GetEnd()+1);
    }

    return true;
}

#ifdef wxHAVE_RICHTEXT2
// Set the selection and refresh
bool RichTextUtilities::SetSelection(wxRichTextCtrl* ctrl, const wxRichTextSelection& sel)
{
    wxRichTextSelection oldSel = ctrl->GetSelection();

    ctrl->SetSelection(sel);

    // Should really incorporate this into SetSelection
    ctrl->RefreshForSelectionChange(oldSel, sel);
    return true;
}

bool RichTextUtilities::SetSelection(wxRichTextCtrl* ctrl, wxRichTextTable* table)
{
    wxRichTextSelection sel;
    sel.SetContainer(table);
    sel.SetRange(wxRichTextRange(0, table->GetChildCount()-1));

    return SetSelection(ctrl, sel);
}
#endif

// Are these two image blocks the same?
bool RichTextUtilities::ImageBlockIsEq(const wxRichTextImageBlock& block1, const wxRichTextImageBlock& block2)
{
    if (block1.GetDataSize() != block2.GetDataSize())
        return false;

    if (block1.GetImageType() != block2.GetImageType())
        return false;

    if (block1.GetData() && block2.GetData())
    {
        size_t i;
        for (i = 0; i < block1.GetDataSize(); i++)
        {
            if (block1.GetData()[i] != block2.GetData()[i])
                return false;
        }
    }

    return true;
}

// Is the character style consistent for this range?
bool RichTextUtilities::IsCharacterStyleForRangeConsistent(wxRichTextParagraphLayoutBox* container, const wxRichTextRange& range, wxRichTextAttr& style)
{
    style = wxRichTextAttr();

    int count = 0;

    wxRichTextObjectList::compatibility_iterator node = container->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
        if (para && !(para->GetRange().GetStart() > range.GetEnd() || para->GetRange().GetEnd() < range.GetStart()))
        {
            if (para->GetChildren().GetCount() == 0)
            {
            }
            else
            {
                wxRichTextRange paraRange(para->GetRange());
                paraRange.LimitTo(range);

                wxRichTextObjectList::compatibility_iterator childNode = para->GetChildren().GetFirst();

                while (childNode)
                {
                    wxRichTextObject* child = childNode->GetData();
                    if (!(child->GetRange().GetStart() > range.GetEnd() || child->GetRange().GetEnd() < range.GetStart()))
                    {
                        wxRichTextAttr childStyle = child->GetAttributes();

                        if (count == 0)
                            style = childStyle;
                        else
                        {
                            // Inconsistency detected
                            if (!(childStyle == style))
                                return false;
                        }

                        count ++;
                    }

                    childNode = childNode->GetNext();
                }
            }
        }
        node = node->GetNext();
    }

    return true;
}

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
// Get advanced attributes taking into account inheritance
wxRichTextAdvancedAttr RichTextUtilities::GetAdvancedStyleMergedWithBase(wxRichTextStyleSheet* sheet, wxRichTextStyleDefinition* def)
{
    wxRichTextAdvancedAttr attr;
    if (!def || !sheet)
        return attr;

    bool isParaStyle = def->IsKindOf(wxCLASSINFO(wxRichTextParagraphStyleDefinition));
    bool isCharStyle = def->IsKindOf(wxCLASSINFO(wxRichTextCharacterStyleDefinition));
    bool isListStyle = def->IsKindOf(wxCLASSINFO(wxRichTextListStyleDefinition));
    bool isBoxStyle = def->IsKindOf(wxCLASSINFO(wxRichTextBoxStyleDefinition));

    // Collect the styles, detecting loops
    wxArrayString styleNames;
    wxList styles;
    while (def)
    {
        styles.Insert((wxObject*) def);
        styleNames.Add(def->GetName());

        wxString baseStyleName = def->GetBaseStyle();
        if (!baseStyleName.IsEmpty() && styleNames.Index(baseStyleName) == wxNOT_FOUND)
        {
            if (isParaStyle)
                def = sheet->FindParagraphStyle(baseStyleName);
            else if (isCharStyle)
                def = sheet->FindCharacterStyle(baseStyleName);
            else if (isListStyle)
                def = sheet->FindListStyle(baseStyleName);
            else if (isBoxStyle)
                def = sheet->FindBoxStyle(baseStyleName);
            else
                def = sheet->FindStyle(baseStyleName);
        }
        else
            def = NULL;
    }

    wxList::compatibility_iterator node = styles.GetFirst();
    while (node)
    {
        wxRichTextStyleDefinition* def = (wxRichTextStyleDefinition*) node->GetData();
        wxRichTextAdvancedAttr attr2;
        attr2.CopyFrom(def->GetProperties());
        if (!attr2.IsDefault())
            attr.Apply(attr2, NULL);
        node = node->GetNext();
    }

    return attr;
}

// Get advanced attributes from a style definition
wxRichTextAdvancedAttr RichTextUtilities::GetAdvancedAttributes(wxRichTextStyleDefinition* def)
{
    wxRichTextAdvancedAttr attr;
    attr.CopyFrom(def->GetProperties());
    return attr;
}

// Set advanced attributes into a style definition
void RichTextUtilities::SetAdvancedAttributes(wxRichTextStyleDefinition* def, const wxRichTextAdvancedAttr& attr)
{
    attr.CopyTo(def->GetProperties());
}

// Get advanced attributes from an object
wxRichTextAdvancedAttr RichTextUtilities::GetAdvancedAttributes(wxRichTextObject* obj)
{
    wxRichTextAdvancedAttr attr;
    attr.CopyFrom(obj->GetProperties());
    return attr;
}

// Set advanced attributes into an object
void RichTextUtilities::SetAdvancedAttributes(wxRichTextObject* obj, const wxRichTextAdvancedAttr& attr)
{
    attr.CopyTo(obj->GetProperties());
}

// Collect non-clashing advanced attributes
bool RichTextUtilities::GetAdvancedStyleForRange(wxRichTextParagraphLayoutBox& box, const wxRichTextRange& range, wxRichTextAdvancedAttr& style)
{
    style = wxRichTextAdvancedAttr();

    wxRichTextAdvancedAttr clashingAttrPara, absentAttrPara, clashingAttrChar, absentAttrChar;

    wxRichTextObjectList::compatibility_iterator node = box.GetChildren().GetFirst();
    while (node)
    {
        wxRichTextParagraph* para = wxDynamicCast(node->GetData(), wxRichTextParagraph);
        if (para && !(para->GetRange().GetStart() > range.GetEnd() || para->GetRange().GetEnd() < range.GetStart()))
        {
            if (para->GetChildren().GetCount() == 0)
            {
                wxRichTextAdvancedAttr paraStyle;
                paraStyle.CopyFrom(para);

                style.CollectCommonAttributes(paraStyle, clashingAttrPara, absentAttrPara);
            }
            else
            {
                wxRichTextRange paraRange(para->GetRange());
                paraRange.LimitTo(range);

                // First collect paragraph attributes only
                wxRichTextAdvancedAttr paraStyle;
                paraStyle.CopyFrom(para);

                style.CollectCommonAttributes(paraStyle, clashingAttrPara, absentAttrPara);

                wxRichTextObjectList::compatibility_iterator childNode = para->GetChildren().GetFirst();

                while (childNode)
                {
                    wxRichTextObject* child = childNode->GetData();
                    if (!(child->GetRange().GetStart() > range.GetEnd() || child->GetRange().GetEnd() < range.GetStart()))
                    {
                        wxRichTextAdvancedAttr childStyle;
                        childStyle.CopyFrom(child);

                        if (!childStyle.IsDefault())
                            style.CollectCommonAttributes(childStyle, clashingAttrChar, absentAttrChar);
                    }

                    childNode = childNode->GetNext();
                }
            }
        }
        node = node->GetNext();
    }
    return true;
}

#endif

// Equality test missing from stylesheet class
bool RichTextUtilities::StyleSheetEq(const wxRichTextStyleSheet* sheet1, const wxRichTextStyleSheet* sheet2)
{
    if (sheet1->GetName() != sheet2->GetName())
        return false;
    if (sheet1->GetDescription() != sheet2->GetDescription())
        return false;

#ifdef wxHAVE_RICHTEXT2
    if (!(sheet1->GetProperties() == sheet2->GetProperties()))
        return false;
#endif

    if ((sheet1->GetParagraphStyleCount() != sheet2->GetParagraphStyleCount()) ||
        (sheet1->GetCharacterStyleCount() != sheet2->GetCharacterStyleCount()) ||
        (sheet1->GetListStyleCount() != sheet2->GetListStyleCount())
#ifdef wxHAVE_RICHTEXT2
        || (sheet1->GetBoxStyleCount() != sheet2->GetBoxStyleCount())
#endif
        )
    {
        return false;
    }

    size_t i;
    for (i = 0; i < sheet1->GetParagraphStyleCount(); i++)
    {
        if (!(*(sheet1->GetParagraphStyle(i)) == (*(sheet2->GetParagraphStyle(i)))))
        {
#ifdef __WXDEBUG__
            wxRichTextParagraphStyleDefinition* def1 = sheet1->GetParagraphStyle(i);
            wxRichTextParagraphStyleDefinition* def2 = sheet2->GetParagraphStyle(i);
            wxRichTextAttr attr1(def1->GetStyle());
            wxRichTextAttr attr2(def2->GetStyle());
            wxString flags1 = RichTextUtilities::DescribeFlags(attr1);
            wxString flags2 = RichTextUtilities::DescribeFlags(attr2);
#endif
            return false;
        }
        // Style == operator doesn't include description, which can include custom CSS
        if (sheet1->GetParagraphStyle(i)->GetDescription() != sheet2->GetParagraphStyle(i)->GetDescription())
            return false;
    }
    for (i = 0; i < sheet1->GetCharacterStyleCount(); i++)
    {
        if (!(*(sheet1->GetCharacterStyle(i)) == (*(sheet2->GetCharacterStyle(i)))))
            return false;
        // Style == operator doesn't include description, which can include custom CSS
        if (sheet1->GetCharacterStyle(i)->GetDescription() != sheet2->GetCharacterStyle(i)->GetDescription())
            return false;
    }
    for (i = 0; i < sheet1->GetListStyleCount(); i++)
    {
        if (!(*(sheet1->GetListStyle(i)) == (*(sheet2->GetListStyle(i)))))
            return false;
        // Style == operator doesn't include description, which can include custom CSS
        if (sheet1->GetListStyle(i)->GetDescription() != sheet2->GetListStyle(i)->GetDescription())
            return false;
    }
#ifdef wxHAVE_RICHTEXT2
    for (i = 0; i < sheet1->GetBoxStyleCount(); i++)
    {
        if (!(*(sheet1->GetBoxStyle(i)) == (*(sheet2->GetBoxStyle(i)))))
            return false;
        // Style == operator doesn't include description, which can include custom CSS
        if (sheet1->GetBoxStyle(i)->GetDescription() != sheet2->GetBoxStyle(i)->GetDescription())
            return false;
    }
#endif

    return true;
}

// Replace the content of the control with this buffer - undoable
bool RichTextUtilities::UndoableReplaceContentWithBuffer(wxRichTextCtrl* ctrl, wxRichTextBuffer& buffer, const wxString& undoCmd)
{
    buffer.UpdateRanges();
    if (ctrl->GetStyleSheet())
    {
        wxAutomaticStylesHelper helper(& buffer);
        helper.ApplyStyleSheet(ctrl->GetStyleSheet());
    }

#ifdef wxHAVE_RICHTEXT2
    ctrl->SetFocusObject(& ctrl->GetBuffer());
#endif
    ctrl->SelectAll();

    ctrl->BeginBatchUndo(undoCmd);
    // Set this here or after undoing, caret could be where it was before deletion
    // and cause the caret to get 'stuck' because it's beyond the buffer range.
    ctrl->SetCaretPosition(-1);
    ctrl->DeleteSelectedContent();
    ctrl->GetBuffer().DeleteChildren(); // Delete the first empty paragraph
    ctrl->SetDefaultStyle(wxRichTextAttr());
    // Have to use partial paragraphs or the first, empty paragraph will show at the end.
    // No, fixed by calling DeleteChildren above.
    //buffer.SetPartialParagraph(true);
    ctrl->GetBuffer().InsertParagraphsWithUndo(0, buffer, ctrl);
    ctrl->EndBatchUndo();

    if (ctrl->GetStyleSheet())
    {
        wxAutomaticStylesHelper helper(ctrl);
        helper.ApplyStyleSheet(ctrl->GetStyleSheet());
    }

    ctrl->GetBuffer().Invalidate(wxRICHTEXT_ALL);
    ctrl->Refresh();

    return true;
}

#ifdef wxHAVE_RICHTEXT2

wxConfigBase* wxRichTextCustomColours::m_config = NULL;
wxColourData wxRichTextCustomColours::m_colourData;

// Helper for using and saving global custom colour data
wxRichTextCustomColours::~wxRichTextCustomColours()
{
    TransferFromDialog();
}

void wxRichTextCustomColours::TransferToDialog()
{
    if (m_formattingDialog)
    {
        m_formattingDialog->SetColourData(m_colourData);
    }
}

void wxRichTextCustomColours::TransferFromDialog()
{
    if (m_formattingDialog)
    {
        m_colourData = m_formattingDialog->GetColourData();
        m_formattingDialog = NULL;
    }
}

bool wxRichTextCustomColours::Save()
{
    if (m_config)
    {
        wxString key(wxT("/CustomColours/"));
        size_t i;
        for (i = 0; i < 16; i++)
        {
            wxString name = key + wxString::Format(wxT("Colour%d"), int(i+1));
            if (m_colourData.GetCustomColour(i).IsOk())
            {
                wxString value = m_colourData.GetCustomColour(i).GetAsString(wxC2S_HTML_SYNTAX);
                m_config->Write(name, value);
            }
        }
        return true;
    }
    return false;
}

bool wxRichTextCustomColours::Load()
{
    if (m_config)
    {
        wxString key(wxT("/CustomColours/"));
        size_t i;
        for (i = 0; i < 16; i++)
        {
            wxString name = key + wxString::Format(wxT("Colour%d"), int(i+1));
            wxString value;
            if (m_config->Read(name, & value))
            {
                wxColour colour(value);
                m_colourData.SetCustomColour(i, colour);
            }
        }
        return true;
    }
    return false;
}

#ifdef wxHAVE_RICHTEXT2

void wxRichTextDimensionParser::Init()
{
    m_customPPI = -1;
    m_ppi = 0;
    m_emMMScaleFactor = 0.2;
    m_emPointScaleFactor = 12.0;
}

// Splits number from units and returns a dimension in suitable units
wxTextAttrDimension wxRichTextDimensionParser::ParseRichTextDimension(const wxString& dim, bool allowPoints)
{
    wxTextAttrDimension textDim;
    wxString number;

    if (dim == wxT("auto") || dim == wxT("inherit"))
        return textDim;

    // Not sure what this should be
    //double pixelsToMM = 0.1;
    //double ptToMM = 0.2;
    //double ptToMM = 0.352783462;
    double mm = 0.0;
    int pos;
    if ((pos = dim.Find(wxT("mm"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = DataUtilities::LocaleIndependentStringToDouble(number);
        textDim.SetValue(int((mm * 10.0)+0.5), wxTEXT_ATTR_UNITS_TENTHS_MM);
        return textDim;
    }
    else if ((pos = dim.Find(wxT("cm"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = 10.0 * DataUtilities::LocaleIndependentStringToDouble(number);
        textDim.SetValue(int((mm * 10.0)+0.5), wxTEXT_ATTR_UNITS_TENTHS_MM);
        return textDim;
    }
    else if ((pos = dim.Find(wxT("in"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = 25.4 * DataUtilities::LocaleIndependentStringToDouble(number);
        textDim.SetValue(int((mm * 10.0)+0.5), wxTEXT_ATTR_UNITS_TENTHS_MM);
        return textDim;
    }
    else if ((pos = dim.Find(wxT("em"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        mm = EmToMM(DataUtilities::LocaleIndependentStringToDouble(number));
        textDim.SetValue(int((mm * 10.0)+0.5), wxTEXT_ATTR_UNITS_TENTHS_MM);
        return textDim;
    }
    else if ((pos = dim.Find(wxT("%"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        textDim.SetValue(wxAtoi(number), wxTEXT_ATTR_UNITS_PERCENTAGE);
        return textDim;
    }
    else if ((pos = dim.Find(wxT("pt"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        double num = DataUtilities::LocaleIndependentStringToDouble(number);
        if (allowPoints)
        {
            int numInt = (int) ((num*100.0) + 0.5);
            textDim.SetValue(numInt, wxTEXT_ATTR_UNITS_HUNDREDTHS_POINT);
            return textDim;
        }
        else
        {
            // 1 pt = 1/72 of an inch
            double tenthsMM = (int) (num * 254.0 / 72.0);
            textDim.SetValue(tenthsMM, wxTEXT_ATTR_UNITS_TENTHS_MM);
            return textDim;
        }
    }
    else if ((pos = dim.Find(wxT("px"))) != wxNOT_FOUND)
    {
        number = dim.Left(pos);
        textDim.SetValue(wxAtoi(number), wxTEXT_ATTR_UNITS_PIXELS);
        return textDim;
    }
    else
    {
        // Assume pixels
        number = dim;

        wxString units;
        size_t i;
        for (i = 0; i < number.Length(); i++)
        {
            if (wxIsalpha(number[i]))
            {
                units = number.Mid(i);
                units.Trim(true); units.Trim(false);
                break;
            }
        }

        if (!units.IsEmpty())
        {
            //Log(wxString::Format(_("Sorry, did not recognize units %s. Assuming pixels."), units.c_str()));
        }

        textDim.SetValue(wxAtoi(number), wxTEXT_ATTR_UNITS_PIXELS);
        return textDim;
    }

    return textDim;
}

// Converts from pt to em (relative to default size, lets say 12pt)
double wxRichTextDimensionParser::PtToEm(double size)
{
    double em = size / GetEmPointScaleFactor();
    return em;
}

// Converts from em to pt
long wxRichTextDimensionParser::EmToPt(double em)
{
    long pt = long(em * GetEmPointScaleFactor() + 0.5) ;
    return pt;
}

// Converts from em to mm
double wxRichTextDimensionParser::EmToMM(double em)
{
    // Roughly 5 mm to an em
    double mm = em / GetEmMMScaleFactor();
    return mm;
}

// Converts from cm to em (relative to default size, lets say 12pt)
double wxRichTextDimensionParser::MmToEm(double valueMM)
{
    return valueMM*GetEmMMScaleFactor();
}

// Converts from px to em (relative to default size, lets say 12pt)
double wxRichTextDimensionParser::PxToEm(int value)
{
    double mm = PxToCm(value) * 10.0;
    return MmToEm(mm);
}

// Converts from px to pt
long wxRichTextDimensionParser::PtToPx(double size)
{
    int ppi = GetPPI();

    // ppi pixels in 1 inch
    // pt is 1/72 inch
    // ppi pixels in 72 pts
    // 1 pixel = 72pt / ppi

    // Say PPI is 100
    // then 100 pixels = 72 pt
    // 100/72 = 1 pt
    // => pixels = pts*(100/72)
    // PX = PTS*(PPI/72);
    // PTS = PX * (72/PPI)

    return (int)((size * (double(ppi)/72.0)) + 0.5);
}

// Converts from pt to px
long wxRichTextDimensionParser::PxToPt(long size)
{
    int ppi = GetPPI();
    return (int)((double(size) * (72.0/double(ppi))) + 0.5);
}

// Converts from pt to cm
double wxRichTextDimensionParser::PtToCm(double size)
{
    // 1 pt = 1/72 of an inch
    return size * 2.54 / 72.0;
}

// Converts from px to cm
double wxRichTextDimensionParser::PxToCm(long size)
{
    int ppi = GetPPI();
    // First, calculate PxToInch; then convert to cm.
    return (double(size) / double(ppi)) * 2.54;
}

// Converts from cm to px
long wxRichTextDimensionParser::CmToPx(double size)
{
    int ppi = GetPPI();
    return (long) (((size * double(ppi)) / 2.54) + 0.5);
}

// Converts from cm to pt
long wxRichTextDimensionParser::CmToPt(double size)
{
    return (int) (((size * 72.0) / 2.54) + 0.5);
}

// Gets the PPI
int wxRichTextDimensionParser::GetPPI()
{
    if (m_customPPI != -1)
        return m_customPPI;

    if (m_ppi == 0)
    {
        wxScreenDC dc;
        m_ppi = dc.GetPPI().y;
    }
    return m_ppi;
}

#endif

#endif
    // wxHAVE_RICHTEXT2

#endif
    // wxUSE_RICHTEXT

/// Strip a shortcut from the menu label
wxString wxStripShortcut(const wxString& label)
{
    wxString label2(label);
    if (label2.Find(wxT('\t')) != wxNOT_FOUND)
        label2 = label2.BeforeFirst(wxT('\t'));
    return label2;
}

WX_DECLARE_HASH_MAP(wxRichTextObject*, long, wxPointerHash, wxPointerEqual, wxRichTextObjectToLineNumberMap);

wxRichTextLineNumbers::~wxRichTextLineNumbers()
{
    if (m_map)
        delete m_map;
}

void wxRichTextLineNumbers::Compute(wxRichTextBuffer& buffer)
{
    if (m_map)
        delete m_map;
    m_map = new wxRichTextObjectToLineNumberMap;
    wxRichTextObjectList::compatibility_iterator node = buffer.GetChildren().GetFirst();
    int lineNumber = 0;
    while (node)
    {
        wxRichTextObject* obj = node->GetData();
        (*m_map)[obj] = lineNumber;
        lineNumber ++;
        node = node->GetNext();
    }

    m_count = lineNumber;
}

long wxRichTextLineNumbers::GetLineNumber(wxRichTextObject* obj)
{
    wxASSERT(m_map != NULL);
    if (!m_map)
        return 0;

    wxRichTextObject* p = obj;

    while (p)
    {
        wxRichTextObjectToLineNumberMap::iterator entry = m_map->find(p);

        if ( entry == m_map->end() )
        {
            // Keep going up
        }
        else
        {
            return entry->second;
        }
        p = p->GetParent();
    }
    return -1;
}

#if 0

// Get the container for the current address and the given buffer
wxRichTextCompositeObject* wxRichTextGlobalRange::GetContainer(wxRichTextBuffer& buf) const
{
    if (m_containerAddress.GetCount() == 0)
        return & buf;

    wxRichTextCompositeObject* p = & buf;
    size_t i = 0;
    while (p && i < m_containerAddress.GetCount())
    {
        int pos = m_containerAddress[i];
        wxASSERT(pos >= 0 && pos < (int) p->GetChildren().GetCount());
        if (pos < 0 || pos >= (int) p->GetChildren().GetCount())
            return NULL;

        wxRichTextObject* p1 = p->GetChild(pos);
        if (i == (m_containerAddress.GetCount()-1))
            return wxDynamicCast(p1, wxRichTextCompositeObject);

        p = wxDynamicCast(p1, wxRichTextCompositeObject);
        i ++;
    }
    return NULL;
}

// Set the range and address of container for the given buffer and container
bool wxRichTextGlobalRange::Set(wxRichTextBuffer& buf, const wxRichTextRange& range, wxRichTextObject* container)
{
    m_range = range;
    m_containerAddress.Clear();

    if ((& buf) == container)
        return true;

    wxRichTextObject* o = container;
    while (o)
    {
        wxRichTextCompositeObject* p = wxDynamicCast(o->GetParent(), wxRichTextCompositeObject);
        if (!p)
            return false;

        int pos = p->GetChildren().IndexOf(o);
        if (pos == -1)
            return false;

        m_containerAddress.Insert(pos, 0);

        if (p == & buf)
            return true;

        o = p;
    }

    return false;
}

bool wxRichTextGlobalRange::operator==(const wxRichTextGlobalRange& range) const
{
    if (!(m_range == range.m_range))
        return false;
    if (m_containerAddress.GetCount() != range.m_containerAddress.GetCount())
        return false;
    size_t i;
    for (i = 0; i < m_containerAddress.GetCount(); i++)
    {
        if (m_containerAddress[i] != range.m_containerAddress[i])
            return false;
    }
    return true;
}

#endif

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES

void wxRichTextAdvancedAttr::Init()
{
    m_flags = 0;
    m_dropCapsEnabled = false;
    m_dropCapsMode = 0;
    m_dropCapsWordCount = 0;
    m_dropCapsLineCount = 0;
    m_dropCapsCharCount = 0;
    m_dropCapsSpaceToText = wxEmptyString;
    m_dropCapsCharacterStyle = wxEmptyString;
    m_dropCapsCustomCSS = wxEmptyString;
}

void wxRichTextAdvancedAttr::Copy(const wxRichTextAdvancedAttr& attr)
{
    m_flags = attr.m_flags;
    m_dropCapsEnabled = attr.m_dropCapsEnabled;
    m_dropCapsMode = attr.m_dropCapsMode;
    m_dropCapsWordCount = attr.m_dropCapsWordCount;
    m_dropCapsLineCount = attr.m_dropCapsLineCount;
    m_dropCapsCharCount = attr.m_dropCapsCharCount;
    m_dropCapsSpaceToText = attr.m_dropCapsSpaceToText;
    m_dropCapsCharacterStyle = attr.m_dropCapsCharacterStyle;
    m_dropCapsCustomCSS = attr.m_dropCapsCustomCSS;
}

bool wxRichTextAdvancedAttr::operator==(const wxRichTextAdvancedAttr& attr) const
{
    return
        (
        m_flags == attr.m_flags &&
        m_dropCapsEnabled == attr.m_dropCapsEnabled &&
        m_dropCapsMode == attr.m_dropCapsMode &&
        m_dropCapsWordCount == attr.m_dropCapsWordCount &&
        m_dropCapsLineCount == attr.m_dropCapsLineCount &&
        m_dropCapsCharCount == attr.m_dropCapsCharCount &&
        m_dropCapsSpaceToText == attr.m_dropCapsSpaceToText &&
        m_dropCapsCharacterStyle == attr.m_dropCapsCharacterStyle &&
        m_dropCapsCustomCSS == attr.m_dropCapsCustomCSS
         );
}

void wxRichTextAdvancedAttr::CopyFrom(const wxRichTextProperties& properties)
{
    Init();

    m_flags = properties.HasProperty(wxT("AdvancedAttributes")) ? properties.GetPropertyLong(wxT("AdvancedAttributes")) : 0;

    if (m_flags != 0)
    {
        m_dropCapsEnabled = properties.HasProperty(wxT("DropCapsEnabled")) ? properties.GetPropertyBool(wxT("DropCapsEnabled")) : false;
        m_dropCapsMode = properties.HasProperty(wxT("DropCapsMode")) ? properties.GetPropertyBool(wxT("DropCapsMode")) : 0;
        m_dropCapsWordCount = properties.HasProperty(wxT("DropCapsWordCount")) ? properties.GetPropertyLong(wxT("DropCapsWordCount")) : 0;
        m_dropCapsLineCount = properties.HasProperty(wxT("DropCapsLineCount")) ? properties.GetPropertyLong(wxT("DropCapsLineCount")) : 0;
        m_dropCapsCharCount = properties.HasProperty(wxT("DropCapsCharCount")) ? properties.GetPropertyDouble(wxT("DropCapsCharCount")) : 0;
        m_dropCapsSpaceToText = properties.HasProperty(wxT("DropCapsSpaceToText")) ? properties.GetPropertyString(wxT("DropCapsSpaceToText")) : wxString();
        m_dropCapsCharacterStyle = properties.HasProperty(wxT("DropCapsCharStyle")) ? properties.GetPropertyString(wxT("DropCapsCharStyle")) : wxString();
        m_dropCapsCustomCSS = properties.HasProperty(wxT("DropCapsCustomCSS")) ? properties.GetPropertyString(wxT("DropCapsCustomCSS")) : wxString();
    }
}

void wxRichTextAdvancedAttr::CopyTo(wxRichTextProperties& properties) const
{
    if (m_flags == 0)
    {
        if (properties.HasProperty(wxT("AdvancedAttributes")))
            properties.Remove(wxT("AdvancedAttributes"));
        else
        {
            // Optimisation: if it didn't contain any advanced attributes, we don't
            // have to try removing further properties since they are presumably not present.
            return;
        }
    }
    else
        properties.SetProperty(wxT("AdvancedAttributes"), (long) m_flags);

    if (HasFlag(wxTEXT_ATTR_ADV_DROP_CAPS))
    {
        properties.SetProperty(wxT("DropCapsEnabled"), m_dropCapsEnabled);
        properties.SetProperty(wxT("DropCapsMode"), (long) m_dropCapsMode);
        properties.SetProperty(wxT("DropCapsWordCount"), (long) m_dropCapsWordCount);
        properties.SetProperty(wxT("DropCapsLineCount"), (long) m_dropCapsLineCount);
        properties.SetProperty(wxT("DropCapsCharCount"), (long) m_dropCapsCharCount);
        properties.SetProperty(wxT("DropCapsSpaceToText"), m_dropCapsSpaceToText);
        properties.SetProperty(wxT("DropCapsCharStyle"), m_dropCapsCharacterStyle);
        properties.SetProperty(wxT("DropCapsCustomCSS"), m_dropCapsCustomCSS);
    }
    else
    {
        properties.Remove(wxT("DropCapsEnabled"));
        properties.Remove(wxT("DropCapsMode"));
        properties.Remove(wxT("DropCapsWordCount"));
        properties.Remove(wxT("DropCapsLineCount"));
        properties.Remove(wxT("DropCapsCharCount"));
        properties.Remove(wxT("DropCapsSpaceToText"));
        properties.Remove(wxT("DropCapsCharStyle"));
        properties.Remove(wxT("DropCapsCustomCSS"));
    }
}

// Partial equality test.  If @a weakTest is @true, attributes of this object do not
// have to be present if those attributes of @a attr are present. If @a weakTest is
// @false, the function will fail if an attribute is present in @a attr but not
// in this object.
bool wxRichTextAdvancedAttr::EqPartial(const wxRichTextAdvancedAttr& attr, bool weakTest) const
{
    if (!weakTest &&
        !HasDropCaps() && attr.HasDropCaps())
        return false;

    if (HasDropCaps() && attr.HasDropCaps() &&
        (m_dropCapsEnabled != attr.m_dropCapsEnabled ||
         m_dropCapsMode != attr.m_dropCapsMode ||
         m_dropCapsWordCount != attr.m_dropCapsWordCount ||
         m_dropCapsLineCount != attr.m_dropCapsLineCount ||
         m_dropCapsCharCount != attr.m_dropCapsCharCount ||
         m_dropCapsSpaceToText != attr.m_dropCapsSpaceToText ||
         m_dropCapsCharacterStyle != attr.m_dropCapsCharacterStyle ||
         m_dropCapsCustomCSS != attr.m_dropCapsCustomCSS
        ))
        return false;

    return true;
}

// Merges the given attributes. If compareWith
// is non-NULL, then it will be used to mask out those attributes that are the same in style
// and compareWith, for situations where we don't want to explicitly set inherited attributes.
bool wxRichTextAdvancedAttr::Apply(const wxRichTextAdvancedAttr& style, const wxRichTextAdvancedAttr* compareWith)
{
    if (style.HasDropCaps())
    {
        if (!(compareWith && compareWith->HasDropCaps() &&
              (compareWith->m_dropCapsEnabled == style.m_dropCapsEnabled) &&
              (compareWith->m_dropCapsMode == style.m_dropCapsMode) &&
              (compareWith->m_dropCapsLineCount == style.m_dropCapsLineCount) &&
              (compareWith->m_dropCapsCharCount == style.m_dropCapsCharCount) &&
              (compareWith->m_dropCapsWordCount == style.m_dropCapsWordCount) &&
              (compareWith->m_dropCapsSpaceToText == style.m_dropCapsSpaceToText) &&
              (compareWith->m_dropCapsCharacterStyle == style.m_dropCapsCharacterStyle) &&
              (compareWith->m_dropCapsCustomCSS == style.m_dropCapsCustomCSS)
              ))
        {
            SetDropCapsEnabled(style.GetDropCapsEnabled());
            m_dropCapsMode = style.m_dropCapsMode;
            m_dropCapsWordCount = style.m_dropCapsWordCount;
            m_dropCapsLineCount = style.m_dropCapsLineCount;
            m_dropCapsCharCount = style.m_dropCapsCharCount;
            m_dropCapsSpaceToText = style.m_dropCapsSpaceToText;
            m_dropCapsCharacterStyle = style.m_dropCapsCharacterStyle;
            m_dropCapsCustomCSS = style.m_dropCapsCustomCSS;
        }
    }

    return true;
}

// Collects the attributes that are common to a range of content, building up a note of
// which attributes are absent in some objects and which clash in some objects.
void wxRichTextAdvancedAttr::CollectCommonAttributes(const wxRichTextAdvancedAttr& attr, wxRichTextAdvancedAttr& clashingAttr, wxRichTextAdvancedAttr& absentAttr)
{
    if (attr.HasDropCaps())
    {
        if (!clashingAttr.HasDropCaps() && !absentAttr.HasDropCaps())
        {
            if (HasDropCaps())
            {
                if (GetDropCapsEnabled() != attr.GetDropCapsEnabled() ||
                    m_dropCapsMode != attr.m_dropCapsMode ||
                    m_dropCapsWordCount != attr.m_dropCapsWordCount ||
                    m_dropCapsCharCount != attr.m_dropCapsCharCount ||
                    m_dropCapsLineCount != attr.m_dropCapsLineCount ||
                    m_dropCapsSpaceToText != attr.m_dropCapsSpaceToText ||
                    m_dropCapsCharacterStyle != attr.m_dropCapsCharacterStyle ||
                    m_dropCapsCustomCSS != attr.m_dropCapsCustomCSS
                    )
                {
                    clashingAttr.AddFlag(wxTEXT_ATTR_ADV_DROP_CAPS);
                    SetDropCapsEnabled(false);
                    RemoveFlag(wxTEXT_ATTR_ADV_DROP_CAPS);
                }
            }
            else
            {
                SetDropCapsEnabled(attr.GetDropCapsEnabled());

                m_dropCapsMode = attr.m_dropCapsMode;
                m_dropCapsWordCount = attr.m_dropCapsWordCount;
                m_dropCapsCharCount = attr.m_dropCapsCharCount;
                m_dropCapsLineCount = attr.m_dropCapsLineCount;
                m_dropCapsSpaceToText = attr.m_dropCapsSpaceToText;
                m_dropCapsCharacterStyle = attr.m_dropCapsCharacterStyle;
                m_dropCapsCustomCSS = attr.m_dropCapsCustomCSS;
            }
        }
    }
    else
    {
        absentAttr.AddFlag(wxTEXT_ATTR_ADV_DROP_CAPS);
        SetDropCapsEnabled(false);
        RemoveFlag(wxTEXT_ATTR_ADV_DROP_CAPS);
    }
}

// Removes the attributes
bool wxRichTextAdvancedAttr::RemoveStyle(const wxRichTextAdvancedAttr& style)
{
    if (style.HasDropCaps())
    {
        RemoveFlag(wxTEXT_ATTR_ADV_DROP_CAPS);
        m_dropCapsEnabled = false;
        m_dropCapsMode = 0;
        m_dropCapsWordCount = 0;
        m_dropCapsLineCount = 0;
        m_dropCapsCharCount = 0;
        m_dropCapsSpaceToText = wxEmptyString;
        m_dropCapsCharacterStyle = wxEmptyString;
        m_dropCapsCustomCSS = wxEmptyString;
    }

    return true;
}

bool wxRichTextAdvancedAttr::IsCharacterStyle() const
{
    // No character attributes yet
    return false;
}

bool wxRichTextAdvancedAttr::IsParagraphStyle() const
{
    return HasFlag(wxTEXT_ATTR_ADV_DROP_CAPS);
}

bool wxRichTextAdvancedAttr::IsBoxStyle() const
{
    // No box attributes yet
    return false;
}

// Is this property actually an advanced attribute?
bool wxRichTextAdvancedAttr::IsAdvancedAttrProperty(const wxString& propName)
{
    return (propName == wxT("AdvancedAttributes") ||
            propName == wxT("DropCapsEnabled") ||
            propName == wxT("DropCapsMode") ||
            propName == wxT("DropCapsWordCount") ||
            propName == wxT("DropCapsLineCount") ||
            propName == wxT("DropCapsCharCount") ||
            propName == wxT("DropCapsSpaceToText") ||
            propName == wxT("DropCapsCharStyle") ||
            propName == wxT("DropCapsCustomCSS")
            );
}

#endif

wxRichTextEditorCustomFunctionality* wxRichTextEditorCustomFunctionality::sm_customFunctionality = NULL;

// Module to delete the custom object

class wxRichTextEditorCustomFunctionalityModule: public wxModule
{
    DECLARE_DYNAMIC_CLASS(wxRichTextEditorCustomFunctionalityModule)
public:
    wxRichTextEditorCustomFunctionalityModule() {}
    virtual void OnExit() { delete wxRichTextEditorCustomFunctionality::Get(); wxRichTextEditorCustomFunctionality::Set(NULL); }
    virtual bool OnInit() { return true; }
};

IMPLEMENT_DYNAMIC_CLASS(wxRichTextEditorCustomFunctionalityModule, wxModule)

wxString wxRichTextEditorCustomFunctionality::GetPropertyString(const wxString& name) const
{
    wxVariant var = GetProperty(name);
    if (var.GetType() == wxT("string"))
        return var.GetString();
    else
        return wxEmptyString;
}

int wxRichTextEditorCustomFunctionality::GetPropertyInt(const wxString& name) const
{
    wxVariant var = GetProperty(name);
    if (var.GetType() == wxT("long"))
        return (int) var.GetLong();
    else
        return 0;
}

bool wxRichTextEditorCustomFunctionality::GetPropertyBool(const wxString& name) const
{
    wxVariant var = GetProperty(name);
    if (var.GetType() == wxT("bool"))
        return var.GetBool();
    else
        return false;
}

double wxRichTextEditorCustomFunctionality::GetPropertyDouble(const wxString& name) const
{
    wxVariant var = GetProperty(name);
    if (var.GetType() == wxT("double"))
        return var.GetDouble();
    else
        return 0.0;
}

wxString wxRichTextTokenizer::sm_delimiters;
wxString wxRichTextTokenizer::sm_apostrophes;
wxString wxRichTextTokenizer::sm_urlCharacters;

void wxRichTextTokenizer::Init()
{
    m_container = NULL;
    m_currentNode = NULL;
    m_currentPosition = -1; // Mark as currently invalid
    m_validRange = wxRICHTEXT_NONE; // Only check if range is valid

    if (sm_delimiters.IsEmpty())
    {
        sm_delimiters = wxT(" \t\r\n.,?!@#$%^&*()-=_+[]{}\\|;:\"<>/~0123456789");
        sm_urlCharacters = wxT("@:/?&~+=_-%$#;");
        sm_apostrophes = wxT("'");

#if wxUSE_UNICODE
        // From: http://en.wikipedia.org/wiki/Quotation_mark,_non-English_usage

        sm_delimiters += (wxChar) 8220; // Start double quote
        sm_delimiters += (wxChar) 8221; // end double quote

        sm_delimiters += (wxChar) 8222; // German start double quote (end is 8220)
        sm_delimiters += (wxChar) 8218; // German start single quote

        sm_delimiters += (wxChar) 187; // Finnish/Swedish double quotation
        sm_delimiters += (wxChar) 8211; // Finnish/Swedish alternative denotation at the beginning of quoted speech

        sm_delimiters += (wxChar) 8249; // French start single quote
        sm_delimiters += (wxChar) 8250; // French end single quote
        sm_delimiters += (wxChar) 171; // French start double quote
        sm_delimiters += (wxChar) 187; // French end double quote

        // From: http://en.wikipedia.org/wiki/Dash
        sm_delimiters += (wxChar) 8210; // Figure dash
        sm_delimiters += (wxChar) 8211; // en dash
        sm_delimiters += (wxChar) 8212; // em dash
        sm_delimiters += (wxChar) 8213; // horizontal bar
        sm_delimiters += (wxChar) 8275; // swung dash

        // Hard space
        sm_delimiters << (wxChar) 160;

        sm_delimiters += (wxChar) 8230; // ellipsis

        sm_apostrophes += (wxChar) 8216; // Left single-quote mark
        sm_apostrophes += (wxChar) 8217; // End single-quote, or apostrophe

        // Line break
        sm_delimiters += (wxChar) 29;

        /* OLD
        // Start quote, end quote
        sm_delimiters += (wxChar) 8220;
        sm_delimiters += (wxChar) 8221;

        // From: http://en.wikipedia.org/wiki/Dash
        sm_delimiters += (wxChar) 8210; // Figure dash
        sm_delimiters += (wxChar) 8211; // en dash
        sm_delimiters += (wxChar) 8212; // em dash
        sm_delimiters += (wxChar) 8213; // horizontal bar
        sm_delimiters += (wxChar) 8275; // swung dash
        */
    }
#endif
}

// Public interface
bool wxRichTextTokenizer::Start()
{
    m_currentPosition = -1;

    if (!m_container)
        return false;

    m_currentNode = NULL;
    
    return AdvanceParagraph();
}

bool wxRichTextTokenizer::AdvanceParagraph()
{
    if (!m_currentNode)
    {
        // If we specified a range, get the paragraph at the start of the range
        if (m_validRange.GetStart() != -1)
        {
            wxRichTextParagraph* para = m_container->GetParagraphAtPosition(m_validRange.GetStart());
            if (para)
            {
                m_currentNode = m_container->GetChildren().Find(para);
                if (!m_currentNode)
                    return false;
            }
            else
                return false;
        }
        else
            m_currentNode = m_container->GetChildren().GetFirst();
    }
    else
        m_currentNode = m_currentNode->GetNext();

    if (!m_currentNode)
        return false;

    wxRichTextParagraph* para = wxDynamicCast(m_currentNode->GetData(), wxRichTextParagraph);

    if (m_validRange != wxRICHTEXT_NONE && para && para->GetRange().GetStart() > m_validRange.GetEnd())
    {
        m_currentNode = NULL;
        m_currentPosition = -1;
        return false;
    }

    if (para)
    {
        m_paragraphText = GetTextForParagraph(para);
        m_currentPosition = para->GetRange().GetStart();
        return true;
    }
    else
        return false;
}

bool wxRichTextTokenizer::HasTokens() const
{
#ifdef wxHAVE_RICHTEXT2
    return m_container && m_currentPosition != -1 &&
        m_currentPosition < m_container->GetOwnRange().GetEnd() &&
        (m_validRange.GetEnd() == -1 || m_currentPosition < m_validRange.GetEnd());
#else
    return m_container && m_currentPosition != -1 && m_currentPosition < m_container->GetRange().GetEnd();
#endif
}

// Call if something changed in the buffer
void wxRichTextTokenizer::Update()
{
    if (m_currentNode)
    {
        wxRichTextParagraph* para = wxDynamicCast(m_currentNode->GetData(), wxRichTextParagraph);
        if (para)
        {
            // Might have changed, so get again
            m_paragraphText = GetTextForParagraph(para);
        }
    }
}

wxString wxRichTextTokenizer::GetNextToken(wxRichTextRange& tokenRange)
{
    wxString token;

    // Strip off leading delimiters
    EatDelimiters();

    // Strip out URLs
    while (EatURL()) {}

    tokenRange = wxRichTextRange(m_currentPosition, m_currentPosition);

    while (HasTokens())
    {
        wxString text = GetCurrentChar();
        if (text.IsEmpty())
            break;

        if (sm_delimiters.Find(text) == wxNOT_FOUND)
        {
            token += text;
            tokenRange.SetEnd(m_currentPosition);
            AdvanceCharacter();
        }
        else
        {
            AdvanceCharacter();
            break;
        }
    }

    // Strip off apostrophes
    if (!token.IsEmpty() && sm_apostrophes.Find(token[0]) != wxNOT_FOUND)
    {
        token = token.Mid(1);
        tokenRange.SetStart(tokenRange.GetStart()+1);
    }
    if (!token.IsEmpty() && sm_apostrophes.Find(token[token.Length()-1]) != wxNOT_FOUND)
    {
        token = token.Left(token.Length()-1);
        tokenRange.SetEnd(tokenRange.GetEnd()-1);
    }

    int pos = token.Find(wxT('\''));
    if (pos == -1)
        pos = token.Find((wxChar) 8217);

    // Make it better for English, at least, if we have thing and thing's -
    // don't want thing's to be treated as a new word.
    if (pos == int(token.Length()-2) && token.Mid(pos+1).Lower() == wxT("s"))
    {
        token = token.Mid(0, pos);
        tokenRange.SetEnd(tokenRange.GetEnd()-2);
    }

    return token;
}

bool wxRichTextTokenizer::EatURL()
{
    if (!m_currentNode || m_currentPosition == -1)
        return false;

    if ((m_currentPosition - m_currentNode->GetData()->GetRange().GetStart()) < 0)
        return false;

    // First check for URLs. Checking for http etc. and also
    // simply allow text, :, ., /, ? and no spaces. At least one period should
    // be present, e.g. thing.com.
    wxString url;
    // Go from this point in the paragraph string onwards
    int i = (m_currentPosition - m_currentNode->GetData()->GetRange().GetStart());
    while (i >= 0 && i < int(m_paragraphText.Length()))
    {
        wxChar ch = m_paragraphText[i];
        if ((isascii(ch) || sm_urlCharacters.Find(ch) != wxNOT_FOUND) && !RichTextUtilities::Iswhitespace(ch))
        {
            url << ch;
            i ++;
        }
        else
            break;
    }
    // Is this a URL?
    if (!url.IsEmpty())
    {
        int pos = url.Index(wxT('.'));
        if (pos != wxNOT_FOUND && pos > 0 && pos < int(url.Length()-1) &&
            isascii(url[pos-1]) && isascii(url[pos+1]))
        {
            m_currentPosition = m_currentPosition + url.Length();
            EatDelimiters();

            return true;
        }
    }

    return false;
}

bool wxRichTextTokenizer::EatWhitespace()
{
    wxString text;
    while (HasTokens())
    {
        text = GetCurrentChar();
        if (text.IsEmpty())
            return false;

        if (!RichTextUtilities::Iswhitespace(text[0]))
            return true;

        if (!AdvanceCharacter())
            return false;
    }

    return true;
}

bool wxRichTextTokenizer::EatDelimiters()
{
    // Strip off leading delimiters
    while (HasTokens())
    {
        wxString text = GetCurrentChar();

        if (sm_delimiters.Find(text) == wxNOT_FOUND)
            break;

        if (!AdvanceCharacter())
            break;
    }
    return true;
}

wxString wxRichTextTokenizer::GetCurrentChar()
{
    if (m_currentPosition != -1 && m_currentNode != NULL &&
        m_currentPosition >= m_currentNode->GetData()->GetRange().GetStart() &&
        m_currentPosition <= m_currentNode->GetData()->GetRange().GetEnd() &&
        ((m_currentPosition - m_currentNode->GetData()->GetRange().GetStart()) < (int) m_paragraphText.Length()))
    {
        return m_paragraphText[int(m_currentPosition - m_currentNode->GetData()->GetRange().GetStart())];
    }
    else
        return wxEmptyString;
}

bool wxRichTextTokenizer::AdvanceCharacter()
{
    if (m_currentPosition != -1 && m_currentNode != NULL && (m_currentPosition >= m_currentNode->GetData()->GetRange().GetStart()))
    {
        if (m_currentPosition < m_currentNode->GetData()->GetRange().GetEnd())
        {
            m_currentPosition ++;
            return true;
        }
        else
        {
            return AdvanceParagraph();
        }
    }
    return false;
}

// Gets the text, padding with spaces for non-text objects
wxString wxRichTextTokenizer::GetTextForParagraph(wxRichTextParagraph* para)
{
    wxString text;
    wxRichTextObjectList::compatibility_iterator paraNode = para->GetChildren().GetFirst();
    while (paraNode)
    {
        wxRichTextObject* obj = paraNode->GetData();
        wxRichTextPlainText* textObj = wxDynamicCast(obj, wxRichTextPlainText);
        if (textObj)
        {
            text += textObj->GetText();
        }
        else
        {
            wxString padding;
            padding.Pad(obj->GetRange().GetLength(), wxRichTextLineBreakChar);
            text += padding;
        }

        paraNode = paraNode->GetNext();
    }

    text += wxT("\n");
    return text;
}

#ifdef wxHAVE_RICHTEXT2

// wxRichTextImageWriter

void wxRichTextImageWriter::Init()
{
    m_convertToJPEG = false;
    m_flattenImages = false;
    m_flattenImagesMode = wxEmptyString;
    m_maxImageWidth = -1;
    m_maxImageHeight = -1;
    m_maxImageWidthForOptimization = -1;
    m_maxImageWidthPercentage = false;
    m_preserveGIFImages = false;
    m_convertGIFImagesToPNG = false;
    m_recompressJPEGImages = false;
    m_useSVGAlternatives = false;
    m_useSpecifiedImageFilenames = false;
    m_jpegImageQuality = 80;
    //m_suppressTransparentImageConversion = false;
}

void wxRichTextImageWriter::Copy(const wxRichTextImageWriter& writer)
{
    m_convertToJPEG = writer.m_convertToJPEG;
    m_flattenImages = writer.m_flattenImages;
    m_flattenImagesMode = writer.m_flattenImagesMode;
    m_maxImageWidth = writer.m_maxImageWidth;
    m_maxImageHeight = writer.m_maxImageHeight;
    m_maxImageWidthForOptimization = writer.m_maxImageWidthForOptimization;
    m_maxImageWidthPercentage = writer.m_maxImageWidthPercentage;
    m_preserveGIFImages = writer.m_preserveGIFImages;
    m_convertGIFImagesToPNG = writer.m_convertGIFImagesToPNG;
    m_recompressJPEGImages = writer.m_recompressJPEGImages;
    m_useSVGAlternatives = writer.m_useSVGAlternatives;
    m_useSpecifiedImageFilenames = writer.m_useSpecifiedImageFilenames;
    m_jpegImageQuality = writer.m_jpegImageQuality;
    //m_suppressTransparentImageConversion = writer.m_suppressTransparentImageConversion;
}

bool wxRichTextImageWriter::WriteImage(const wxString& rootFilename, wxString& filename,
                                  const wxRichTextImageInfo& info, wxRichTextImageBlock& imageBlock, wxRichTextObject* imageObj)
{
    wxString ext(imageBlock.GetExtension());
    int bitmapType = imageBlock.GetImageType();

    bool convertToJPEG = (!info.m_preserveOriginalFormat && GetConvertToJPEG() &&
        (m_recompressJPEGImages || (bitmapType != wxBITMAP_TYPE_JPEG)));
    if (convertToJPEG && m_preserveGIFImages && (bitmapType == wxBITMAP_TYPE_GIF))
        convertToJPEG = false;

    bool convertToPNG = false;
    if (bitmapType == wxBITMAP_TYPE_GIF && GetConvertGIFImagesToPNG() && !info.m_preserveOriginalFormat)
    {
        convertToJPEG = false;
        convertToPNG = true;
    }

    bool resizeImage = false;
    wxImage imageToUse;

    if (((GetMaxImageWidth() > 0) || (GetMaxImageHeight() > 0)) && (convertToJPEG || convertToPNG || bitmapType != wxBITMAP_TYPE_GIF))
    {
        wxImage im;
        imageBlock.Load(im);

        if (im.Ok())
        {
            int newWidth = im.GetWidth();
            int newHeight = im.GetHeight();

            if (GetMaxImageWidthPercentage() && GetMaxImageWidth() > 0)
            {
                double scale = double(GetMaxImageWidth()) / 100.0;
                int width = int((scale * im.GetWidth()));
                int height = int((scale * im.GetHeight()));

                // It helps to first enlarge the image before scaling
                if ((width < im.GetWidth()) &&
                    (GetMaxImageWidthForOptimization() > 0 && im.GetWidth() <= GetMaxImageWidthForOptimization()))
                {
                    imageToUse = im.Scale(im.GetWidth()*2, im.GetHeight()*2, wxIMAGE_QUALITY_NORMAL);
                    imageToUse.Rescale(width, height, wxIMAGE_QUALITY_HIGH);
                }
                else
                    imageToUse = im.Scale(width, height, wxIMAGE_QUALITY_HIGH);

                resizeImage = true;
            }
            else if (!GetMaxImageWidthPercentage() && ScaleImageSize(GetMaxImageWidth(), GetMaxImageHeight(), newWidth, newHeight))
            {
                int width = newWidth;
                int height = newHeight;

                // Bizarrely, we get a much better result if we first double the image size.
                // Check wxWidgets 2.9.2+ for possible improvements to image scaling.
                
                // It helps to first enlarge the image before scaling
                if ((width < im.GetWidth()) &&
                    (GetMaxImageWidthForOptimization() > 0 && im.GetWidth() <= GetMaxImageWidthForOptimization()))
                {
                    imageToUse = im.Scale(im.GetWidth()*2, im.GetHeight()*2, wxIMAGE_QUALITY_NORMAL);
                    imageToUse.Rescale(width, height, wxIMAGE_QUALITY_HIGH);
                }
                else
                    imageToUse = im.Scale(width, height, wxIMAGE_QUALITY_HIGH);

                resizeImage = true;
            }
        }
    }

    {
        wxImage actualImage;
        imageBlock.Load(actualImage);

        wxImage *im = NULL;
        if (imageToUse.Ok())
            im = & imageToUse;
        else
            im = & actualImage;

        if (imageBlock.GetData())
        {
            wxString ext(imageBlock.GetExtension().Lower());
            int imageFormat = imageBlock.GetImageType();

            if ((convertToJPEG || convertToPNG || resizeImage || (GetFlattenImages() && (imageFormat == wxBITMAP_TYPE_PNG || imageFormat == wxBITMAP_TYPE_TIF))) &&
                !(imageFormat == wxBITMAP_TYPE_GIF && !convertToJPEG && !convertToPNG)) // Can't save in GIF format
            {
                if (convertToJPEG)
                {
                    ext = wxT("jpg");
                    imageFormat = wxBITMAP_TYPE_JPEG;
                }
                else if (convertToPNG)
                {
                    ext = wxT("png");
                    imageFormat = wxBITMAP_TYPE_PNG;
                }

                filename = rootFilename + wxT(".") + ext;
                
                FileUtilities::MkDirRecursively(wxPathOnly(filename));

                if (im->Ok())
                {
                    // Need a new image to set an option (may be const)
                    wxImage newImage = (*im);
                    if (newImage.IsOk())
                    {
                        newImage.SetOption(wxT("quality"), GetImageQuality());

                        if (convertToPNG)
                            // We'll be converting from an 8-bit GIF
                            newImage.SetOption(wxIMAGE_OPTION_PNG_BITDEPTH, 8);
                        else
                            newImage.SetOption(wxIMAGE_OPTION_PNG_BITDEPTH, 16);

                        if ((newImage.HasAlpha() || newImage.HasMask()) && GetFlattenImages())
                        {
                            wxBitmap bitmap(newImage);
                            wxBitmap destBitmap(newImage.GetWidth(), newImage.GetHeight());
                            if (destBitmap.IsOk())
                            {
                                wxColour backgroundColour(*wxWHITE);

                                if (GetFlattenImagesMode().Lower() == wxT("white"))
                                    backgroundColour = *wxWHITE;
                                else if (GetFlattenImagesMode().Lower() == wxT("black"))
                                    backgroundColour = *wxBLACK;
                                else if (GetFlattenImagesMode().Lower() == wxT("parent") && imageObj)
                                    backgroundColour = RichTextUtilities::GetEffectiveBackgroundColour(imageObj);
                                else if (!GetFlattenImagesMode().IsEmpty() && GetFlattenImagesMode()[0] == wxT('#'))
                                    backgroundColour.Set(GetFlattenImagesMode());

                                {
                                    wxMemoryDC dc;
                                    dc.SelectObject(destBitmap);
                                    dc.SetBackground(wxBrush(backgroundColour));
                                    dc.SetTextBackground(backgroundColour);
                                    dc.Clear();
                                    dc.DrawBitmap(bitmap, 0, 0, true);
                                    dc.SelectObject(wxNullBitmap);
                                }

                                newImage = destBitmap.ConvertToImage();
                            }

                            return newImage.SaveFile(filename, (wxBitmapType) imageFormat);
                        }
                        else if (!convertToJPEG && !convertToPNG && !resizeImage)
                        {
                            return imageBlock.Write(filename);
                        }
                        else
                        {
                            return newImage.SaveFile(filename, (wxBitmapType) imageFormat);
                        }
                    }
                }
            }
            else
            {
                filename = rootFilename + wxT(".") + ext;

                FileUtilities::MkDirRecursively(wxPathOnly(filename));

                return imageBlock.Write(filename);
            }
        }
    }

    return false;
}

// Get the image filename that will be used in WriteImage
bool wxRichTextImageWriter::GetImageFilename(const wxString& rootFilename, wxString& filename, const wxRichTextImageInfo& info, wxRichTextImageBlock& imageBlock)
{
    wxString ext(imageBlock.GetExtension());
    int bitmapType = imageBlock.GetImageType();

    bool convertToJPEG = (!info.m_preserveOriginalFormat && GetConvertToJPEG() &&
        (m_recompressJPEGImages || (bitmapType != wxBITMAP_TYPE_JPEG)));
    if (convertToJPEG && m_preserveGIFImages && (bitmapType == wxBITMAP_TYPE_GIF))
        convertToJPEG = false;

    bool convertToPNG = false;
    if (bitmapType == wxBITMAP_TYPE_GIF && GetConvertGIFImagesToPNG() && !info.m_preserveOriginalFormat)
    {
        convertToJPEG = false;
        convertToPNG = true;
    }

    bool resizeImage = false;
    wxImage imageToUse;

    if (((GetMaxImageWidth() > 0) || (GetMaxImageHeight() > 0)) && (convertToJPEG || convertToPNG || bitmapType != wxBITMAP_TYPE_GIF))
    {
        wxImage im;
        imageBlock.Load(im);

        if (im.Ok())
        {
            int newWidth = im.GetWidth();
            int newHeight = im.GetHeight();

            if (GetMaxImageWidthPercentage() && GetMaxImageWidth() > 0)
            {
                resizeImage = true;
            }
            else if (!GetMaxImageWidthPercentage() && ScaleImageSize(GetMaxImageWidth(), GetMaxImageHeight(), newWidth, newHeight))
            {
                resizeImage = true;
            }
        }
    }

    if (imageBlock.GetData())
    {
        wxString ext(imageBlock.GetExtension().Lower());
        int imageFormat = imageBlock.GetImageType();

        if ((convertToJPEG || convertToPNG || resizeImage || (GetFlattenImages() && (imageFormat == wxBITMAP_TYPE_PNG || imageFormat == wxBITMAP_TYPE_TIF))) &&
            !(imageFormat == wxBITMAP_TYPE_GIF && !convertToJPEG && !convertToPNG)) // Can't save in GIF format
        {
            if (convertToJPEG)
            {
                ext = wxT("jpg");
            }
            else if (convertToPNG)
            {
                ext = wxT("png");
            }
        }
        filename = rootFilename + wxT(".") + ext;
        return true;
    }
    return false;
}

// Determines which max dimension should get priority, and returns new width and height
bool wxRichTextImageWriter::ScaleImageSize(int maxImageWidth, int maxImageHeight, int& imageWidth, int& imageHeight)
{
    if (maxImageWidth <= 0 && maxImageHeight <= 0)
        return false;

    // Don't scale if we have a very small width or height - could be a rule.
    if (imageWidth <= 5 || imageHeight <= 5)
        return false;

    if (maxImageWidth > 0 && maxImageHeight <= 0 && imageWidth > maxImageWidth)
    {
        int newWidth = maxImageWidth;
        int newHeight = int(0.5 + (double(imageHeight) * double(newWidth) / double(imageWidth)));

        imageWidth = newWidth;
        imageHeight = newHeight;

        return true;
    }
    else if (maxImageHeight > 0 && maxImageWidth <= 0 && imageHeight > maxImageHeight)
    {
        int newHeight = maxImageHeight;
        int newWidth = int(0.5 + (double(imageWidth) * double(newHeight) / double(imageHeight)));

        imageWidth = newWidth;
        imageHeight = newHeight;

        return true;
    }
    else if (maxImageHeight > 0 && maxImageWidth > 0)
    {
        // Both specified

        int newWidth = imageWidth;
        int newHeight = imageHeight;

        if (imageWidth > maxImageWidth)
        {
            newWidth = maxImageWidth;
            newHeight = int(0.5 + (double(imageHeight) * double(newWidth) / double(imageWidth)));
        }

        if (newHeight > maxImageHeight)
        {
            newHeight = maxImageHeight;
            newWidth = int(0.5 + (double(imageWidth) * double(newHeight) / double(imageHeight)));
        }

        // Don't scale if we reduced the image to nothing
        if (newWidth <= 0 || newHeight <= 0)
            return false;

        if (imageWidth != newWidth || imageHeight != newHeight)
        {
            imageWidth = newWidth;
            imageHeight = newHeight;
            return true;
        }
        else
            return false; // no scaling necessary
    }
    else
        return false;
}

// A class to access default style properties in a style sheet
wxRichTextAttr wxRichTextStyleSheetDefaults::GetDefaultAttributes() const
{
    wxRichTextAttr attr;

    if (m_sheet && m_sheet->GetProperties().HasProperty(wxT("DefaultAttributes")))
    {
        wxString strAttr = m_sheet->GetProperties().GetPropertyString(wxT("DefaultAttributes"));
        if (!strAttr.IsEmpty())
            attr = RichTextUtilities::HexStringToAttributes(strAttr);
    }

    return attr;
}

void wxRichTextStyleSheetDefaults::SetDefaultAttributes(const wxRichTextAttr& attr)
{
    if (m_sheet)
    {
        wxString strAttr;
        if (!attr.IsDefault())
            strAttr = RichTextUtilities::AttributesToHexString(attr);
        m_sheet->GetProperties().SetProperty(wxT("DefaultAttributes"), strAttr);
    }
}

wxString wxRichTextStyleSheetDefaults::GetDefaultParagraphStyle() const
{
    if (!m_sheet || !m_sheet->GetProperties().HasProperty(wxT("DefaultParagraphStyle")))
        return wxEmptyString;

    return m_sheet->GetProperties().GetPropertyString(wxT("DefaultParagraphStyle"));
}

void wxRichTextStyleSheetDefaults::SetDefaultParagraphStyle(const wxString& paraStyle)
{
    if (m_sheet)
        m_sheet->GetProperties().SetProperty(wxT("DefaultParagraphStyle"), paraStyle);
}

// Apply the defaults, if any
bool wxRichTextStyleSheetDefaults::ApplyDefaults(wxRichTextAttr& attr) const
{
    if (!m_sheet)
        return false;

    int count = 0;
    wxString paraStyleName = GetDefaultParagraphStyle();
    if (!paraStyleName.IsEmpty())
    {
        wxRichTextParagraphStyleDefinition* def = m_sheet->FindParagraphStyle(paraStyleName);
        if (def)
        {
            wxRichTextAttr a = def->GetStyleMergedWithBase(m_sheet);
            a.SetParagraphStyleName(wxEmptyString);
            a.RemoveFlag(wxTEXT_ATTR_PARAGRAPH_STYLE_NAME);
            a.RemoveFlag(wxTEXT_ATTR_TEXT_COLOUR);
            a.RemoveFlag(wxTEXT_ATTR_BACKGROUND_COLOUR);
            if (!a.IsDefault())
            {
                attr.Apply(a);
                count ++;
            }
        }
    }

    // Specified attributes can override the named style's attributes
    wxRichTextAttr defaultAttributes = GetDefaultAttributes();

    // Don't apply colours that could cause text invisibility
    defaultAttributes.RemoveFlag(wxTEXT_ATTR_TEXT_COLOUR);
    defaultAttributes.RemoveFlag(wxTEXT_ATTR_BACKGROUND_COLOUR);

    if (!defaultAttributes.IsDefault())
    {
        attr.Apply(defaultAttributes);
        count ++;
    }

    return count > 0;
}

#if wxUSE_HTML_CLIPBOARD && (!wxCHECK_VERSION(3,0,0) || defined(__WXMSW__))

// ----------------------------------------------------------------------------
// HTMLDataObject
// ----------------------------------------------------------------------------

size_t HTMLDataObject::GetDataSize() const
{
    wxCharBuffer buffer = wxConvUTF8.cWX2MB( m_html.c_str() );

    size_t sz = buffer ? strlen( buffer ) : 0;

    // On Windows we need to add some stuff to the string to satisfy
    // its clipboard format requirements.
    // On other platforms, we may also be passing a fragment
    // and wrapping in further HTML tags
    sz += 400;

    return sz;
}

bool HTMLDataObject::GetDataHere(void *buf) const
{
    if ( !buf )
        return false;

    // Windows and Mac always use UTF-8, and docs suggest GTK does as well.
    if ( !buf )
        return false;

    wxCharBuffer htmlBuffer = wxConvUTF8.cWX2MB( m_html.c_str() );
    if ( !htmlBuffer )
        return false;

    char* const buffer = static_cast<char*>(buf);
    memset(buf, 0, GetDataSize(wxDF_HTML));

#ifdef __WXMSW__
    // add the extra info that the MSW clipboard format requires.

    // Create a template string for the HTML header...
    if (GetProvision() == HTML || GetProvision() == Fragment)
        strcat(buffer,
            "Version:0.9\r\n"
            "StartHTML:00000000\r\n"
            "EndHTML:00000000\r\n"
            "StartFragment:00000000\r\n"
            "EndFragment:00000000\r\n");
#endif

    // JACS
    if (GetProvision() == Fragment)
    {
        strcat(buffer,
        "<html><body>\r\n"
        "<!--StartFragment -->\r\n");
    }

    // Append the HTML...
    strcat(buffer, htmlBuffer);
    // Finish up the HTML format...
    // JACS
    if (GetProvision() == Fragment)
    {
        strcat(buffer, "\r\n");
        strcat(buffer,
            "<!--EndFragment-->\r\n"
            "</body>\r\n"
            "</html>");
    }

#ifdef __WXMSW__
    // Now go back, calculate all the lengths, and write out the
    // necessary header information. Note, wsprintf() truncates the
    // string when you overwrite it so you follow up with code to replace
    // the 0 appended at the end with a '\r'...
    char *ptr = strstr(buffer, "StartHTML");
    if (ptr)
    {
        sprintf(ptr+10, "%08u", (unsigned)(strstr(buffer, "<html>") - buffer));
        *(ptr+10+8) = '\r';
    }

    ptr = strstr(buffer, "EndHTML");
    if (ptr)
    {
        sprintf(ptr+8, "%08u", (unsigned)strlen(buffer));
        *(ptr+8+8) = '\r';
    }

    ptr = strstr(buffer, "StartFragment");
    if (ptr)
    {
        sprintf(ptr+14, "%08u", (unsigned)(strstr(buffer, "<!--StartFrag") - buffer));
        *(ptr+14+8) = '\r';
    }

    ptr = strstr(buffer, "EndFragment");
    if (ptr)
    {
        sprintf(ptr+12, "%08u", (unsigned)(strstr(buffer, "<!--EndFrag") - buffer));
        *(ptr+12+8) = '\r';
    }
#endif // __WXMSW__

    return true;
}

bool HTMLDataObject::SetData(size_t len, const void *buf)
{
    if ( buf == NULL )
        return false;

    // Windows and Mac always use UTF-8, and docs suggest GTK does as well.
    wxString html = wxString::FromUTF8(static_cast<const char*>(buf));

    // Although some applications such as Word may pass the correctly-sized buffer, let's
    // ensure we can read the HTML even if there's garbage at the end. For example,
    // on Windows, LibreOffice includes extraneous terminating characters, as can be seen via a
    // clipboard viewer such as Free Clipboard Viewer.
    if (html.IsEmpty())
        html = wxString((const char *) buf, wxMBConvUTF8(wxMBConvUTF8::MAP_INVALID_UTF8_TO_OCTAL), wxString::npos);

    if (GetProvision() == Fragment)
    {
        // Only retrieve the Fragment part of the Windows HTML clipboard format.
        // This is the default behaviour, but pass HTML or Raw to the object ctor
        // if you need more or all of the original content.
        int fragmentStart = html.rfind(wxT("StartFragment"));
        int fragmentEnd = html.rfind(wxT("EndFragment"));

        bool success = false;
        if (fragmentStart != wxNOT_FOUND && fragmentEnd != wxNOT_FOUND)
        {
            int startCommentEnd = html.find(wxT("-->"), fragmentStart) + 3;
            int endCommentStart = html.rfind(wxT("<!--"), fragmentEnd);

            if (startCommentEnd != wxNOT_FOUND && endCommentStart != wxNOT_FOUND)
            {
                html = html.Mid(startCommentEnd, endCommentStart - startCommentEnd);
                success = true;
            }
        }
        if (!success)
        {
            // Find the text inside the body
            int fragmentStart = html.rfind(wxT("<body"));
            int fragmentEnd = html.rfind(wxT("</body>"));
            if (fragmentStart != wxNOT_FOUND && fragmentEnd != wxNOT_FOUND)
            {
                while ((fragmentStart < int(html.Length()-1)) && html[fragmentStart] != wxT('>'))
                    fragmentStart ++;
                if (fragmentStart < int(html.Length()-1))
                    fragmentStart ++;
                    
                html = html.Mid(fragmentStart, fragmentEnd - fragmentStart);
            }
        }
    }
    else if (GetProvision() == HTML)
    {
        int fragmentStart = html.rfind(wxT("<html"));
        int fragmentEnd = html.rfind(wxT("</html>"));
        if (fragmentStart != wxNOT_FOUND && fragmentEnd != wxNOT_FOUND)
            html = html.Mid(fragmentStart, fragmentEnd - fragmentStart + 7);
        else if (fragmentStart != wxNOT_FOUND)
            html = html.Mid(fragmentStart);
    }

    SetHTML( html );

    return true;
}

#if 0

bool HTMLDataObject::SetData(size_t len, const void *buf)
{
    if ( buf == NULL )
        return false;

    // Windows and Mac always use UTF-8, and docs suggest GTK does as well.
    // JACS: Try using given size, now we've got a more accurate size from GlobalSize in wxWidgets
    wxString html = wxString((const char *) buf, wxMBConvUTF8(), len);

    // Although some applications such as Word may well pass the correctly-sized buffer, let's
    // ensure we can read the HTML even if there's garbage at the end.
    if (html.IsEmpty())
        html = wxString((const char *) buf, wxMBConvUTF8(wxMBConvUTF8::MAP_INVALID_UTF8_TO_OCTAL), wxString::npos);

#ifdef __WXMSW__
    // To be consistent with other platforms, we only add the Fragment part
    // of the Windows HTML clipboard format to the data object.
    if (GetProvision() == Fragment)
    {
        int fragmentStart = html.rfind(wxT("StartFragment"));
        int fragmentEnd = html.rfind(wxT("EndFragment"));

        if (fragmentStart != wxNOT_FOUND && fragmentEnd != wxNOT_FOUND)
        {
            int startCommentEnd = html.find(wxT("-->"), fragmentStart) + 3;
            int endCommentStart = html.rfind(wxT("<!--"), fragmentEnd);

            if (startCommentEnd != wxNOT_FOUND && endCommentStart != wxNOT_FOUND)
                html = html.Mid(startCommentEnd, endCommentStart - startCommentEnd);
        }
    }
    else
#endif
    if (GetProvision() == Fragment || GetProvision() == HTML)
    {
        int fragmentStart = html.rfind(wxT("<html"));
        int fragmentEnd = html.rfind(wxT("</html>"));
        if (fragmentStart != wxNOT_FOUND && fragmentEnd != wxNOT_FOUND)
            html = html.Mid(fragmentStart, fragmentEnd - fragmentStart + 7);
        else if (fragmentStart != wxNOT_FOUND)
            html = html.Mid(fragmentStart);
    }

    SetHTML( html );

    return true;
}
#endif
    // 0

#endif

#endif
    // wxHAVE_RICHTEXT2

