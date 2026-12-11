/////////////////////////////////////////////////////////////////////////////
// Name:        richtextlinkstyles.cpp
// Purpose:     Data structures for representing HTML/CSS link styles.
// Author:      Julian Smart
// Modified by: Julian Smart
// Created:     2016-10-20
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef wxHAVE_RICHTEXT2

#include "datautils/datautils.h"
#include "variantutils/variantutils.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextlinkstyles.h"
#include "richtextutils/richtexthtml_adv.h"
#include "wx/arrimpl.cpp"

WX_DEFINE_OBJARRAY(wxRichTextLinkStyleSelectorArray);
WX_DEFINE_OBJARRAY(wxRichTextLinkStyleArray);

// wxRichTextLinkStyleSelector

void wxRichTextLinkStyleSelector::Init()
{
    m_underliningMode = Mode_Default;

    m_textColourMode = Mode_Default;
    m_textColour = wxEmptyString;

    m_bgColourMode = Mode_Default;
    m_bgColour = wxEmptyString;

    m_bold = false;
    m_italic = false;

    m_additionalProperties = wxEmptyString;
}

void wxRichTextLinkStyleSelector::Copy(const wxRichTextLinkStyleSelector& sel)
{
    m_underliningMode = sel.m_underliningMode;
    m_textColourMode = sel.m_textColourMode;
    m_textColour = sel.m_textColour;
    m_bgColourMode = sel.m_bgColourMode;
    m_bgColour = sel.m_bgColour;
    m_bold = sel.m_bold;
    m_italic = sel.m_italic;
    m_additionalProperties = sel.m_additionalProperties;

    m_attr = sel.m_attr;
}

bool wxRichTextLinkStyleSelector::operator==(const wxRichTextLinkStyleSelector& sel) const
{
    return
        (m_underliningMode == sel.m_underliningMode &&
        m_textColourMode == sel.m_textColourMode &&
        m_textColour == sel.m_textColour &&
        m_bgColourMode == sel.m_bgColourMode &&
        m_bgColour == sel.m_bgColour &&
        m_bold == sel.m_bold &&
        m_italic == sel.m_italic &&
        m_attr == sel.m_attr &&
        m_additionalProperties == sel.m_additionalProperties);
}

// Convert attributes to simplified attributes,
// optionally merging with simplified settings that
// don't have a correspondence in wxRichTextAttr.
void wxRichTextLinkStyleSelector::FromAttr(const wxRichTextAttr& attr, bool merge)
{
    m_attr = attr;

    if (attr.HasFontUnderlined())
    {
        if (attr.GetFontUnderlined())
            m_underliningMode = wxRichTextLinkStyleSelector::Mode_Specified;
        else
            m_underliningMode = wxRichTextLinkStyleSelector::Mode_None;
    }
    else
        m_underliningMode = wxRichTextLinkStyleSelector::Mode_None;
    
    if (attr.HasTextColour() && attr.GetTextColour().IsOk())
    {
        m_textColourMode = wxRichTextLinkStyleSelector::Mode_Specified;
        m_textColour = attr.GetTextColour().GetAsString(wxC2S_HTML_SYNTAX);
    }
    else
    {
        // Keep current selection (None or Default) if merging and is compatible with deselected colour option
        if (!merge || (m_textColourMode == wxRichTextLinkStyleSelector::Mode_Specified))
            m_textColourMode = wxRichTextLinkStyleSelector::Mode_None;
    }

    if (attr.HasBackgroundColour() && attr.GetBackgroundColour().IsOk())
    {
        m_bgColourMode = wxRichTextLinkStyleSelector::Mode_Specified;
        m_bgColour = attr.GetBackgroundColour().GetAsString(wxC2S_HTML_SYNTAX);
    }
    else
    {
        // Keep current selection (None or Default) if merging and is compatible with deselected colour option
        if (!merge || (m_bgColourMode == wxRichTextLinkStyleSelector::Mode_Specified))
            m_bgColourMode = wxRichTextLinkStyleSelector::Mode_None;
    }

    m_bold = (attr.HasFontWeight() && attr.GetFontWeight() == wxFONTWEIGHT_BOLD);
    m_italic = (attr.HasFontItalic() && attr.GetFontStyle() == wxFONTSTYLE_ITALIC);
}

// Convert to an attribute
void wxRichTextLinkStyleSelector::ToAttr(wxRichTextAttr& attr) const
{
    if (m_underliningMode == Mode_Specified)
        attr.SetFontUnderlined(true);
    else if (m_underliningMode == Mode_None)
        attr.SetFontUnderlined(false);
    else
        attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_FONT_UNDERLINE);

    if (m_bold)
        attr.SetFontWeight(wxFONTWEIGHT_BOLD);
    else
        attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_FONT_WEIGHT);

    if (m_italic)
        attr.SetFontStyle(wxFONTSTYLE_ITALIC);
    else
        attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_FONT_ITALIC);

    if (m_textColourMode == Mode_Specified)
        attr.SetTextColour(wxColour(m_textColour));
    else
        attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_TEXT_COLOUR);

    if (m_bgColourMode == Mode_Specified)
        attr.SetBackgroundColour(wxColour(m_bgColour));
    else
        attr.SetFlags(attr.GetFlags() & ~wxTEXT_ATTR_BACKGROUND_COLOUR);
}

// wxRichTextLinkStyle

void wxRichTextLinkStyle::Init()
{
    m_selectors.Clear();
    m_selectors.Add(wxRichTextLinkStyleSelector());
    m_selectors.Add(wxRichTextLinkStyleSelector());
    m_selectors.Add(wxRichTextLinkStyleSelector());
    m_selectors.Add(wxRichTextLinkStyleSelector());
    m_name = wxEmptyString;
    m_applyToStyles = wxEmptyString;
    m_enabled = true;
}

bool wxRichTextLinkStyle::operator==(const wxRichTextLinkStyle& s) const
{
    return m_name == s.m_name &&
           m_enabled == s.m_enabled &&
           m_applyToStyles == s.m_applyToStyles &&
           m_selectors.GetCount() == 4 && s.m_selectors.GetCount() == 4 &&
           m_selectors[0] == s.m_selectors[0] &&
           m_selectors[1] == s.m_selectors[1] &&
           m_selectors[2] == s.m_selectors[2] &&
           m_selectors[3] == s.m_selectors[3];
}

void wxRichTextLinkStyle::Copy(const wxRichTextLinkStyle& s)
{
    m_name = s.m_name;
    m_applyToStyles = s.m_applyToStyles;
    m_selectors = s.m_selectors;
    m_enabled = s.m_enabled;
}

// Apply this selector to all selectors
void wxRichTextLinkStyle::ApplyToAll(const wxRichTextLinkStyleSelector& sel)
{
    size_t i;
    for (i = 0; i < 4; i++)
        m_selectors[i] = sel;
}

// Create from attributes
bool wxRichTextLinkStyle::CreateFromAttributes(const wxRichTextAttr& attr)
{
    wxRichTextLinkStyleSelector& selector = m_selectors[0];

    selector.FromAttr(attr, true);

    m_selectors[1] = selector;
    m_selectors[2] = selector;
    m_selectors[3] = selector;

    return true;
}


// Are all selectors the same?
bool wxRichTextLinkStyle::AllSelectorsSame() const
{
    size_t i;
    for (i = 1; i < m_selectors.GetCount(); i++)
    {
        if (!(m_selectors[i] == m_selectors[0]))
            return false;
    }

    return true;
}

// Write CSS for one character style, or anonymously if applyToStyles is empty.

// NB if using HTML handler to do this, may need to surpress don't-write-colour flag
// since generally we may need to do it for links.

// Also, merge in custom properties using an array

wxString wxRichTextLinkStyle::WriteCSS(wxRichTextHTMLAdvHandler& htmlHandler, bool isAnonymous, bool isPara) const
{
    wxString s;

    // Check if all the selectors are the same.
    bool selectorsIdentical = true;
    size_t j;
    for (j = 1; j < GetSelectors().GetCount(); j++)
    {
        const wxRichTextLinkStyleSelector& selector(GetSelectors()[j]);
        if (!(selector == GetSelectors()[0]))
        {
            selectorsIdentical = false;
            break;
        }
    }

    for (j = 0; j < GetSelectors().GetCount(); j++)
    {
        if (selectorsIdentical && j > 0)
            break;
        else
        {
            const wxRichTextLinkStyleSelector& selector(GetSelectors()[j]);

            wxArrayString selectors;
            //wxString selName;
            if (j == 0 || selectorsIdentical)
                selectors.Add(wxT("link"));
            if (j == 1 || selectorsIdentical)
                selectors.Add(wxT("visited"));
            if (j == 2 || selectorsIdentical)
                selectors.Add(wxT("hover"));
            if (j == 3 || selectorsIdentical)
                selectors.Add(wxT("active"));

            size_t sel;
            for (sel = 0; sel < selectors.GetCount(); sel++)
            {
                wxString selName(selectors[sel]);

                //size_t k;
                //for (k = 0; k < applyToStyles.GetCount(); k++)

                {
                    if (isPara)
                    {
                        // Paragraph style - syntax is "p.MyParagraphClass a:link".
                        // Need to use a variable so the HTML handler can replace with
                        // the appropriate class name, e.g. p.MyParagraphClass, div.MyParagraphClass
                        // We assume the applyToStyles is an array of one string, $CLASSNAME$.
                        s << wxT("$CLASSNAME$ ") << wxT("a");
                    }
                    else
                    {
                        // Character style - syntax is "a.MyCharacterClass:link"
                        s << wxT("a");

                        if (!isAnonymous)
                        {
                            s << wxT(".") << wxT("$CLASSNAME$");
                        }
                    }

                    s << wxT(":") << selName;

                    //if (k < (applyToStyles.GetCount()-1))
                    //    s << wxT(", ");
                }
                
                if (sel < (selectors.GetCount()-1))
                    s << wxT(", ");
            }

            // We have now written the selector(s). Write the body now.
            s << wxT(" {\n");

            wxRichTextVariantArray arr;

            GetSelectorProperties(selector, htmlHandler, arr);
            
            wxRichTextHTMLAdvHandler::EmitCSS(arr, s, wxT(" "));

#if 0
            if (selector.m_underliningMode != wxRichTextLinkStyleSelector::Mode_Default)
            {
                s << wxT("text-decoration: ");
                if (selector.m_underliningMode == wxRichTextLinkStyleSelector::Mode_None)
                    s << wxT("none");
                else
                    s << wxT("underline");

                s << wxT(" !important");
                s << wxT(";\n");
            }

            if (selector.m_textColourMode != wxRichTextLinkStyleSelector::Mode_Default)
            {
                s << wxT("color: ");
                if (selector.m_textColourMode == wxRichTextLinkStyleSelector::Mode_None)
                    s << wxT("inherit");
                else
                    s << selector.m_textColour;

                s << wxT(";\n");
            }

            if (selector.m_bgColourMode != wxRichTextLinkStyleSelector::Mode_Default)
            {
                s << wxT("background-color: ");
                if (selector.m_bgColourMode == wxRichTextLinkStyleSelector::Mode_None)
                    s << wxT("inherit");
                else
                    s << selector.m_bgColour;

                s << wxT(";\n");
            }

            if (selector.m_bold)
                s << wxT("font-weight: bold;\n");
            if (selector.m_italic)
                s << wxT("font-style: italic;\n");

            if (!selector.m_additionalProperties.IsEmpty())
            {
                //s << wxT(" ");
                s << selector.m_additionalProperties;
                if (selector.m_additionalProperties[selector.m_additionalProperties.Length()-1] != wxT(';'))
                    s << wxT(";\n");
            }
#endif

            s << wxT("\n}\n\n");
        }
    }

    return s;
}

/// Put the properties in an array
void wxRichTextLinkStyle::GetSelectorProperties(const wxRichTextLinkStyleSelector& selector, wxRichTextHTMLAdvHandler& htmlHandler,
    wxRichTextVariantArray& arr) const
{
    // Temporarily suppress vetoing of colour, since colour is necessary for links.
    long allowedAttributes = htmlHandler.GetAllowedCharacterAttributes();
    htmlHandler.SetAllowedCharacterAttributes(allowedAttributes | (wxTEXT_ATTR_TEXT_COLOUR|wxTEXT_ATTR_BACKGROUND_COLOUR));

    htmlHandler.WriteCSSCharacterAttributes(NULL /* sheet */, arr, selector.GetAttr(), wxT("dummy"), false, wxT(" "), 12, true, 1.0);

    htmlHandler.SetAllowedCharacterAttributes(allowedAttributes);

    wxRichTextVariantArray additional;
    // Add additional properties that aren't written by the above function.
    if (selector.m_textColourMode == wxRichTextLinkStyleSelector::Mode_None)
        additional.Add(wxVariant(wxT("inherit"), wxT("color")));
    if (selector.m_bgColourMode == wxRichTextLinkStyleSelector::Mode_None)
        additional.Add(wxVariant(wxT("inherit"), wxT("background-color")));
    // For some reason, omitting text-decoration or using 'default' isn't enough
    // for Default on ADE etc., needs to specifically be a plausible default.
    if (selector.m_underliningMode == wxRichTextLinkStyleSelector::Mode_Default)
        additional.Add(wxVariant(wxT("underline !important"), wxT("text-decoration")));

    if (additional.GetCount() > 0)
        wxRichTextHTMLAdvHandler::Merge(arr, additional, true);

    if (!selector.m_additionalProperties.IsEmpty())
    {
        // Merge custom properties ensuring no duplicates
        wxRichTextVariantArray props;
        htmlHandler.ParseCSS(selector.m_additionalProperties, props);

        wxRichTextHTMLAdvHandler::Merge(arr, props, true);
    }
}

// Remove attributes we don't need to apply when reproducing the current attributes
// since character formatting is already present and applying e.g. font size reduction
// will erroneously modify the formatting again.
void wxRichTextLinkStyle::RemoveUnnecessaryAttributesFromLinkStyle(wxRichTextAttr& attr)
{
    attr.SetTextEffectFlags(0);
    attr.SetTextEffects(0);
    attr.SetFontSize(0);
    attr.SetFlags(attr.GetFlags() & ~(wxTEXT_ATTR_EFFECTS|wxTEXT_ATTR_FONT_SIZE));
}

#if 0
// Write CSS. extraApplicableStyles contains further character styles that
// this link style should be applied to.

// TODO: this is the wrong way around; we want to write 1 set of selectors per char style,
// so need to find a link style for each char style.

wxString wxRichTextLinkStyle::WriteCSS(wxRichTextStyleSheet* sheet, const wxArrayString& extraApplicableStyles) const
{
    wxString s;

    // Write character styles to apply to, if any
    // TODO: need to expand this in case there are patterns, applying the patterns
    // to the style sheet to enumerate all relevant styles. Also paragraph styles.
    wxArrayString applyToStyles = DataUtilities::StringToArray(m_applyToStyles, wxT(",;"));
    DataUtilities::MergeArrays(applyToStyles, extraApplicableStyles);
    if (applyToStyles.GetCount() == 0)
        applyToStyles.Add(wxEmptyString);

    // Expand any patterns
    wxArrayString applyToStyles2;

    size_t i;
    for (i = 0; i < applyToStyles.GetCount(); i++)
    {
        wxString styleName(applyToStyles[i]);
        if (styleName.IsEmpty())
            applyToStyles2.Add(styleName);
        else if (styleName.Find(wxT('*')) == wxNOT_FOUND && styleName.Find(wxT('?')) == wxNOT_FOUND)
            applyToStyles2.Add(styleName);
        {
            if (sheet)
            {
                // Find all matching styles
                size_t j;
                for (j = 0; j < sheet->GetCharacterStyleCount(); j ++)
                {
                    if (sheet->GetCharacterStyle(j)->GetName().Matches(styleName))
                        applyToStyles2.Add(sheet->GetCharacterStyle(j)->GetName());
                }
                for (j = 0; j < sheet->GetParagraphStyleCount(); j ++)
                {
                    if (sheet->GetParagraphStyle(j)->GetName().Matches(styleName))
                        applyToStyles2.Add(sheet->GetParagraphStyle(j)->GetName());
                }
            }
        }
    }

    DataUtilities::RemoveDuplicates(applyToStyles2);

    return WriteCSS(applyToStyles2);
}
#endif

// wxRichTextLinkStyles

void wxRichTextLinkStyles::Copy(const wxRichTextLinkStyles& styles)
{
    m_styles = styles.m_styles;
#if 0
    m_defaultStyleName = styles.m_defaultStyleName;
    m_defaultCrossReferenceStyleName = styles.m_defaultCrossReferenceStyleName;
#endif

    m_defaultStyles = styles.m_defaultStyles;
    m_defaultStyleNames = styles.m_defaultStyleNames;
}

void wxRichTextLinkStyles::Init()
{
    m_defaultStyleNames.Clear();
    m_defaultStyleNames.Add(wxTRANSLATE("Whole book"));
    m_defaultStyleNames.Add(wxTRANSLATE("Internal link"));
    m_defaultStyleNames.Add(wxTRANSLATE("External link"));
    m_defaultStyleNames.Add(wxTRANSLATE("Cross-reference"));
    m_defaultStyleNames.Add(wxTRANSLATE("Bibliographic citation"));
    m_defaultStyleNames.Add(wxTRANSLATE("Footnote citation"));
    m_defaultStyleNames.Add(wxTRANSLATE("Footnote backlink"));
    m_defaultStyleNames.Add(wxTRANSLATE("Alphabetical index"));
    m_defaultStyleNames.Add(wxTRANSLATE("Table of contents"));

    m_defaultStyles.Clear();

    size_t i;
    for (i = 0; i < m_defaultStyleNames.GetCount(); i++)
    {
        m_defaultStyles.SetProperty(m_defaultStyleNames[i], wxEmptyString);
    }
}

/// Adds default styles
void wxRichTextLinkStyles::InitStandardStyles()
{
    wxArrayString styleNames;
    styleNames.Add(wxT("Internal link"));
    styleNames.Add(wxT("External link"));
    size_t i;
    for (i = 0; i < styleNames.GetCount(); i++)
    {
        if (FindStyle(styleNames[i]) == wxNOT_FOUND)
        {
            wxRichTextLinkStyle style;
            style.SetName(wxGetTranslation(styleNames[i]));

            wxRichTextLinkStyleSelector sel;
            sel.m_textColourMode = wxRichTextLinkStyleSelector::Mode_Specified;
            sel.m_textColour = wxBLUE->GetAsString(wxC2S_HTML_SYNTAX);

            style.ApplyToAll(sel);

            GetStyles().Add(style);

            if (GetDefaultStyle(styleNames[i]).IsEmpty())
                SetDefaultStyle(styleNames[i], style.GetName());
        }
    }
}

bool wxRichTextLinkStyles::operator==(const wxRichTextLinkStyles& styles) const
{
    if (GetCount() != styles.GetCount())
        return false;

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (!(m_styles[i] == styles.m_styles[i]))
            return false;
    }

#if 0
    if (m_defaultStyleName != styles.m_defaultStyleName)
        return false;

    if (m_defaultCrossReferenceStyleName != styles.m_defaultCrossReferenceStyleName)
        return false;
#endif

    if (!(m_defaultStyles == styles.m_defaultStyles))
        return false;

#if 0
    if (m_selectedStyles.GetCount() != styles.m_selectedStyles.GetCount())
        return false;

    for (i = 0; i < m_selectedStyles.GetCount(); i++)
    {
        if (m_selectedStyles[i] != styles.m_selectedStyles[i])
            return false;
    }
#endif

    return true;
}

/// Gets all the style names
wxArrayString wxRichTextLinkStyles::GetStyleNames() const
{
    wxArrayString arr;
    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        arr.Add(m_styles[i].GetName());
    }
    return arr;
}

/// Finds the style index
int wxRichTextLinkStyles::FindStyle(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        if (m_styles[i].IsEnabled() && name == m_styles[i].GetName())
            return (int) i;
    }
    return -1;
}

/// Finds the style index, even if disabled
int wxRichTextLinkStyles::FindStyleAny(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        if (name == m_styles[i].GetName())
            return (int) i;
    }
    return -1;
}

/// Resets all styles
void wxRichTextLinkStyles::ResetStyles()
{
    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        m_styles[i].Init();
    }
}

/// Read/write
bool wxRichTextLinkStyles::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((int) m_styles.GetCount(), wxT("count"));
    
    size_t i;
    for (i = 0; i < m_defaultStyleNames.GetCount(); i++)
        helper.Write(m_defaultStyles.GetPropertyString(m_defaultStyleNames[i]), m_defaultStyleNames[i]);

    helper.WriteEnd();

    for (i = 0; i < m_styles.GetCount(); i++)
    {
        const wxRichTextLinkStyle& style(m_styles[i]);

        bool selectorsTheSame = style.AllSelectorsSame();

        helper.Write(style.m_name, wxT("name"));
        helper.Write(style.m_enabled, wxT("enabled"));
        helper.Write(style.m_applyToStyles, wxT("apply-to-styles"));
        if (selectorsTheSame)
            helper.Write(1, wxT("selector-count"));
        else
            helper.Write((int) style.m_selectors.GetCount(), wxT("selector-count"));
        helper.WriteEnd();

        size_t j;
        for (j = 0; j < style.m_selectors.GetCount(); j++)
        {
            const wxRichTextLinkStyleSelector& sel(style.m_selectors[j]);
            helper.Write(sel.m_underliningMode, wxT("underlining-mode"));

            helper.Write(sel.m_textColourMode, wxT("text-colour-mode"));
            if (!sel.m_textColour.IsEmpty())
                helper.Write(sel.m_textColour, wxT("text-colour"));

            helper.Write(sel.m_bgColourMode, wxT("bg-colour-mode"));
            if (!sel.m_bgColour.IsEmpty())
                helper.Write(sel.m_bgColour, wxT("bg-colour"));

            helper.Write(sel.m_bold, wxT("bold"));
            helper.Write(sel.m_italic, wxT("italic"));

            if (!sel.m_additionalProperties.IsEmpty())
                helper.Write(sel.m_additionalProperties, wxT("additional-properties"));

            // Write advanced properties
            helper.Write(sel.GetAttr().GetFlags(), wxT("attr-flags"));
            helper.Write(sel.GetAttr().GetTextEffects(), wxT("attr-text-effects"));
            helper.Write(sel.GetAttr().GetTextEffectFlags(), wxT("attr-text-effect-flags"));
            if (sel.GetAttr().HasFontFaceName())
                helper.Write(sel.GetAttr().GetFontFaceName(), wxT("facename"));
            if (sel.GetAttr().HasFontSize())
                helper.Write(sel.GetAttr().GetFontSize(), wxT("fontsize"));

            helper.WriteEnd();

            // Only write 1 if they are the same
            if (selectorsTheSame)
                break;
        }
    }

    return true;
}

bool wxRichTextLinkStyles::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    Clear();

    wxDataStreamHelper helper(stream, dataStream);
    wxVariant var;

    // If we ever allow there to be multiple link style sheets,
    // we can detect if we have old-style data with only one set of styles
    // by seeing if we just have 'count', and not 'link-style-sheet-count'.
    // We can also create a single style sheet and read default styles
    // (link style categories) to that, then just add that default style sheet.
    // If newer data, then this will be empty since we don't immediately
    // read the styles - we will go through a loop.

    int count = 0;
    while (helper.Read(var))
    {
        wxString name = var.GetName();

        if (name == wxT("count"))
            count = var.GetLong();
        else if (m_defaultStyles.HasProperty(name))
        {
            if (var.GetString() == wxT("(none)"))
                m_defaultStyles.SetProperty(name, wxEmptyString);
            else
                m_defaultStyles.SetProperty(name, var.GetString());
        }

        var.MakeNull();
    }

    int i;
    for (i = 0; i < count; i++)
    {
        wxRichTextLinkStyle style;
        int selectorCount = 0;

        while (helper.Read(var))
        {
            wxString name = var.GetName();
            if (name == wxT("name"))
                style.m_name = var.GetString();
            else if (name == wxT("enabled"))
                style.m_enabled = var.GetBool();
            else if (name == wxT("apply-to-styles"))
                style.m_applyToStyles = var.GetString();
            else if (name == wxT("selector-count"))
                selectorCount = (int) var.GetLong();
            var.MakeNull();
        }

        int j;
        for (j = 0; j < selectorCount; j++)
        {
            wxRichTextLinkStyleSelector& sel(style.m_selectors[j]);
            while (helper.Read(var))
            {
                wxString name = var.GetName();
                if (name == wxT("underlining-mode"))
                    sel.m_underliningMode = (int) var.GetLong();
                else if (name == wxT("text-colour-mode"))
                    sel.m_textColourMode = (int) var.GetLong();
                else if (name == wxT("bg-colour-mode"))
                    sel.m_bgColourMode = (int) var.GetLong();
                else if (name == wxT("text-colour"))
                    sel.m_textColour = var.GetString();
                else if (name == wxT("bg-colour"))
                    sel.m_bgColour = var.GetString();
                else if (name == wxT("bold"))
                    sel.m_bold = var.GetBool();
                else if (name == wxT("italic"))
                    sel.m_italic = var.GetBool();
                else if (name == wxT("additional-properties"))
                    sel.m_additionalProperties = var.GetString();

                // Read advanced properties
                if (name == wxT("attr-flags"))
                    sel.GetAttr().SetFlags(var.GetLong());
                else if (name == wxT("attr-text-effects"))
                    sel.GetAttr().SetTextEffects(var.GetLong());
                else if (name == wxT("attr-text-effect-flags"))
                    sel.GetAttr().SetTextEffectFlags(var.GetLong());
                else if (name == wxT("facename"))
                    sel.GetAttr().SetFontFaceName(var.GetString());
                else if (name == wxT("fontsize"))
                    sel.GetAttr().SetFontSize((int) var.GetLong());

                var.MakeNull();
            }

            // For compatibility, to make attr consistent with basic attributes
            sel.ToAttr(sel.m_attr);
        }

        // Duplicate identical selectors
        if (selectorCount == 1)
        {
            for (j = 1; j < 4; j++)
                style.m_selectors[j] = style.m_selectors[0];
        }

        m_styles.Add(style);
    }

    return true;
}

bool wxRichTextLinkStyles::ParseExtraStyleSpec(const wxString& extraStyleSpec, wxArrayString& styleNames, wxArrayString& linkStyleNames, wxString& defaultLinkStyle)
{
    // This information can come from a configuration
    wxArrayString extraStylePairs(DataUtilities::StringToArray(extraStyleSpec, wxT(";")));
    size_t i;
    for (i = 0; i < extraStylePairs.GetCount(); i++)
    {
        // Global default
        if (extraStylePairs[i].Find(wxT(':')) == wxNOT_FOUND)
        {
            defaultLinkStyle = extraStylePairs[i];
            defaultLinkStyle.Trim(true); defaultLinkStyle.Trim(false);
        }
        else
        {
            wxString lhs = extraStylePairs[i].BeforeFirst(wxT(':'));
            wxString rhs = extraStylePairs[i].AfterFirst(wxT(':'));
            lhs.Trim(true); lhs.Trim(false);
            rhs.Trim(true); rhs.Trim(false);

            // Another way of specifying the global default
            if (lhs == wxT("*"))
            {
                defaultLinkStyle = rhs;
            }
            else
            {
                styleNames.Add(lhs);
                linkStyleNames.Add(rhs);
            }
        }
    }
    return true;
}

#if 0
// Write CSS
wxString wxRichTextLinkStyles::WriteCSS(wxRichTextStyleSheet* sheet, const wxString& extraStyleSpec)
{
    wxString s;

    wxArrayString styleNames, linkStyleNames;
    wxString defaultLinkStyle;
    ParseExtraStyleSpec(extraStyleSpec, styleNames, linkStyleNames, defaultLinkStyle);

    wxArrayString extraStyles;
    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        const wxRichTextLinkStyle& style(m_styles[i]);

        // Find all the applicable styles from the extra info we parsed above
        size_t j;
        for (j = 0; j < styleNames.GetCount(); j++)
        {
            if (linkStyleNames[j] == style.GetName())
                extraStyles.Add(styleNames[j]);
        }

        s << style.WriteCSS(sheet, extraStyles);
    }

    return s;
}
#endif

// Attach link CSS to each relevant style
bool wxRichTextLinkStyles::AttachCSS(wxRichTextHTMLAdvHandler& htmlHandler, wxRichTextStyleSheet* sheet, const wxString& extraStyleSpec)
{
    wxArrayString styleNames, linkStyleNames;
    wxString defaultLinkStyle;
    ParseExtraStyleSpec(extraStyleSpec, styleNames, linkStyleNames, defaultLinkStyle);

    // There can only be one link style def per character or paragraph style.
    // We need to find the relevant link style per char/para style, then
    // find the relevant char/para style and set the CSS.
    // So make an array of char/para style names and corresponding link styles.
    wxArrayString stylesExpanded;
    wxArrayString styleTypesExpanded;
    wxArrayString linkStylesExpanded;

    // Find all the style/link style mappings that we specified in extraStyleSpec
    ExpandStylePatterns(sheet, styleNames, linkStyleNames, stylesExpanded, linkStylesExpanded, styleTypesExpanded);

    // Find all the style/link style mappings from our database of styles
    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        const wxRichTextLinkStyle& style(m_styles[i]);

        if (!style.GetApplyToStyles().IsEmpty())
        {
            wxArrayString applyToStyles = DataUtilities::StringToArray(style.GetApplyToStyles(), wxT(",;"));

            wxArrayString styleLinkNames;
            size_t j;
            for (j = 0; j < applyToStyles.GetCount(); j++)
                styleLinkNames.Add(style.GetName());
            
            // Expand the style/link style mapping into the same arrays as above
            ExpandStylePatterns(sheet, applyToStyles, styleLinkNames, stylesExpanded, linkStylesExpanded, styleTypesExpanded);
        }
    }

    wxASSERT(stylesExpanded.GetCount() == linkStylesExpanded.GetCount());

    // OK, now we have expanded style names mapping to link style names.
    // Attach CSS to each relevant style.
    size_t j;
    for (j = 0; j < stylesExpanded.GetCount(); j++)
    {
        wxString styleName(stylesExpanded[j]);
        wxString linkStyleName(linkStylesExpanded[j]);
        wxString stringStyle(styleTypesExpanded[j]);

        wxRichTextStyleDefinition* def = RichTextUtilities::FindStyle(RichTextUtilities::StyleTypeStringToInt(stringStyle), sheet, styleName);
        if (def)
        {
            if (!def->GetProperties().HasProperty(wxT("ExtraCSS")))
            {
                int idx = FindStyle(linkStyleName);
                if (idx != wxNOT_FOUND)
                {
                    const wxRichTextLinkStyle& style(GetStyles()[idx]);
                    wxArrayString arg;
                    arg.Add(styleName);
                    wxString css = style.WriteCSS(htmlHandler, false, def->IsKindOf(CLASSINFO(wxRichTextParagraphStyleDefinition)));
                    def->GetProperties().SetProperty(wxT("ExtraCSS"), css);
                }
            }
        }
    }

    return true;
}

// Generate CSS for styles and also write the global default, if any
bool wxRichTextLinkStyles::FinalizeLinkStyles(wxRichTextHTMLAdvHandler& htmlHandler, wxRichTextStyleSheet* sheet, const wxString& defaultGlobalStyle, const wxString& extraStyleSpec)
{
    if (GetCount() == 0)
        return false;

    // Generate and attach extra CSS to all relevant styles
    AttachCSS(htmlHandler, sheet, extraStyleSpec);

    // Generate a default style, if any
    wxString defaultLinkStyle(defaultGlobalStyle);

    wxArrayString styleNames, linkStyleNames;
    wxString configDefaultLinkStyle;
    ParseExtraStyleSpec(extraStyleSpec, styleNames, linkStyleNames, configDefaultLinkStyle);
    if (!configDefaultLinkStyle.IsEmpty())
        defaultLinkStyle = configDefaultLinkStyle;

    if (!defaultLinkStyle.IsEmpty())
    {
        int idx = FindStyle(defaultLinkStyle);
        if (idx != wxNOT_FOUND)
        {
            const wxRichTextLinkStyle& style(GetStyles()[idx]);
            wxString css(style.WriteCSS(htmlHandler, true /* anonymous */, false));
            if (!css.IsEmpty())
            {
                sheet->GetProperties().SetProperty(wxT("ExtraCSS"), css);
            }
        }
    }

    return true;
}

// Is this character style associated with link information?
bool wxRichTextLinkStyles::IsCharacterStyleAssociatedWithLink(wxRichTextStyleSheet* sheet, const wxString& charStyle, const wxString& extraStyleSpec,
    wxString& linkStyle) const
{
    if (!extraStyleSpec.IsEmpty())
    {
        wxArrayString styleNames, linkStyleNames, styleNamesExpanded, linkStyleNamesExpanded, styleTypesExpanded;
        wxString configDefaultLinkStyle;
        ParseExtraStyleSpec(extraStyleSpec, styleNames, linkStyleNames, configDefaultLinkStyle);

        ExpandStylePatterns(sheet, styleNames, linkStyleNames, styleNamesExpanded, linkStyleNamesExpanded, styleTypesExpanded);

        int idx = wxNOT_FOUND;
        size_t k;
        for (k = 0; k < styleNamesExpanded.GetCount(); k++)
        {
            if (styleNamesExpanded[k] == charStyle && styleTypesExpanded[k] == wxT("C"))
            {
                idx = (int) k;
                break;
            }
        }

        if (idx != wxNOT_FOUND)
        {
            linkStyle = linkStyleNamesExpanded[idx];
            return true;
        }
    }

    // Find all the style/link style mappings from our database of styles
    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        const wxRichTextLinkStyle& style(m_styles[i]);

        if (!style.GetApplyToStyles().IsEmpty() && style.IsEnabled())
        {
            wxArrayString applyToStyles = DataUtilities::StringToArray(style.GetApplyToStyles(), wxT(",;"));

            wxArrayString styleLinkNames;
            size_t j;
            for (j = 0; j < applyToStyles.GetCount(); j++)
                styleLinkNames.Add(style.GetName());
            
            // Expand the style/link style mapping
            wxArrayString stylesExpanded, linkStylesExpanded, styleTypesExpanded;
            ExpandStylePatterns(sheet, applyToStyles, styleLinkNames, stylesExpanded, linkStylesExpanded, styleTypesExpanded);

            int idx = wxNOT_FOUND;
            size_t k;
            for (k = 0; k < stylesExpanded.GetCount(); k++)
            {
                if (stylesExpanded[k] == charStyle && styleTypesExpanded[k] == wxT("C"))
                {
                    idx = (int) k;
                    break;
                }
            }
            if (idx != wxNOT_FOUND)
            {
                linkStyle = linkStylesExpanded[idx];
                return true;
            }
        }
    }

    return false;
}

// Expand the styles in the style/link style mappings
bool wxRichTextLinkStyles::ExpandStylePatterns(wxRichTextStyleSheet* sheet, const wxArrayString& stylesOriginal, const wxArrayString& linkStylesOriginal,
    wxArrayString& stylesExpanded, wxArrayString& linkStylesExpanded, wxArrayString& styleTypesExpanded)
{
    // Expand any patterns
    size_t i;
    for (i = 0; i < stylesOriginal.GetCount(); i++)
    {
        wxString styleName(stylesOriginal[i]);
#if 0
        if (styleName.Find(wxT('*')) == wxNOT_FOUND && styleName.Find(wxT('?')) == wxNOT_FOUND)
        {
            stylesExpanded.Add(styleName);
            linkStylesExpanded.Add(linkStylesOriginal[i]);
        }
        else
#endif
        {
            if (sheet)
            {
                // Find all matching styles
                size_t j;
                for (j = 0; j < sheet->GetCharacterStyleCount(); j ++)
                {
                    if (sheet->GetCharacterStyle(j)->GetName().Matches(styleName))
                    {
                        stylesExpanded.Add(sheet->GetCharacterStyle(j)->GetName());
                        styleTypesExpanded.Add(wxT("C"));
                        linkStylesExpanded.Add(linkStylesOriginal[i]);
                    }
                }
                for (j = 0; j < sheet->GetParagraphStyleCount(); j ++)
                {
                    if (sheet->GetParagraphStyle(j)->GetName().Matches(styleName))
                    {
                        stylesExpanded.Add(sheet->GetParagraphStyle(j)->GetName());
                        styleTypesExpanded.Add(wxT("P"));
                        linkStylesExpanded.Add(linkStylesOriginal[i]);
                    }
                }
            }
        }
    }
    return true;
}

#endif
    // wxHAVE_RICHTEXT2
