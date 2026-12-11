/////////////////////////////////////////////////////////////////////////////
// Name:        richtextdropcapspage.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     10/4/2016 11:10:46 AM
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

////@begin includes
////@end includes

#include "wx/richtext/richtextbuffer.h"
#include "richtextutils/richtextdropcapspage.h"

#if wxRICHTEXT_USE_ADVANCED_ATTRIBUTES

#include "richtextutils/richtextformatdlgex.h"
#include "richtextutils/richtextautostyles.h"
#include "richtextutils/richtexthtml_adv.h"
#include "datautils/datautils.h"

////@begin XPM images
////@end XPM images

void wxRichTextDropCapsInfo::Init()
{
    m_dropCapsEnabled = false;
    m_mode = 0;
    m_wordCount = 0;
    m_lineCount = 0;
    m_charCount = 1;
}

void wxRichTextDropCapsInfo::Copy(const wxRichTextDropCapsInfo& info)
{
    m_dropCapsEnabled = info.m_dropCapsEnabled;
    m_mode = info.m_mode;
    m_wordCount = info.m_wordCount;
    m_lineCount = info.m_lineCount;
    m_charCount = info.m_charCount;
    m_spaceToText = info.m_spaceToText;
    m_charStyle = info.m_charStyle;
    m_customCSS = info.m_customCSS;
    m_charStyle = info.m_charStyle;
}

void wxRichTextDropCapsInfo::CopyFrom(const wxRichTextAdvancedAttr& attr)
{
    m_dropCapsEnabled = attr.HasDropCaps() && attr.GetDropCapsEnabled();
    m_mode = attr.m_dropCapsMode;
    m_wordCount = attr.m_dropCapsWordCount;
    m_lineCount = attr.m_dropCapsLineCount;
    m_charCount = attr.m_dropCapsCharCount;
    m_customCSS = attr.m_dropCapsCustomCSS;
    
    // Make sensible defaults
    if (m_lineCount < 1 || m_lineCount > 10)
        m_lineCount = 2;
    if (m_charCount < 1 || m_charCount > 100)
        m_charCount = 1;

    m_spaceToText = attr.m_dropCapsSpaceToText;
    m_charStyle = attr.m_dropCapsCharacterStyle;

    if (m_charStyle.IsEmpty())
        m_charStyle = wxT("(none)");

#if 0
    if (!attr.m_dropCapsMargins.IsEmpty())
    {
        wxArrayString margins = DataUtilities::StringToArray(attr.m_dropCapsMargins, wxT(";"));
        if (margins.GetCount() == 4)
        {
            m_leftMargin = margins[0];
            m_rightMargin = margins[1];
            m_topMargin = margins[2];
            m_bottomMargin = margins[3];
        }
    }
#endif
}

void wxRichTextDropCapsInfo::CopyTo(wxRichTextAdvancedAttr& attr)
{
    if (!m_dropCapsEnabled)
    {
        attr.SetDropCapsEnabled(false);
        attr.m_dropCapsMode = 0;
        attr.m_dropCapsCharCount = 0;
        attr.m_dropCapsLineCount = 0;
        attr.m_dropCapsWordCount = 0;
        attr.m_dropCapsSpaceToText = wxEmptyString;
        attr.m_dropCapsCharacterStyle = wxEmptyString;
        attr.m_dropCapsCustomCSS = wxEmptyString;
        attr.RemoveFlag(wxTEXT_ATTR_ADV_DROP_CAPS);
    }
    else
    {
        attr.SetDropCapsEnabled(true);
        attr.m_dropCapsMode = m_mode;
        attr.m_dropCapsWordCount = m_wordCount;
        attr.m_dropCapsCharCount = m_charCount;
        attr.m_dropCapsLineCount = m_lineCount;
        attr.m_dropCapsSpaceToText = m_spaceToText;
        attr.m_dropCapsCharacterStyle = m_charStyle;
        attr.m_dropCapsCustomCSS = m_customCSS;

        if (attr.m_dropCapsCharacterStyle == wxT("(none)"))
            attr.m_dropCapsCharacterStyle = wxEmptyString;

#if 0
        if (m_leftMargin.IsEmpty() && m_rightMargin.IsEmpty() && m_topMargin.IsEmpty() && m_bottomMargin.IsEmpty())
            attr.m_dropCapsMargins = wxEmptyString;
        else
        {
            attr.m_dropCapsMargins = wxEmptyString;
            attr.m_dropCapsMargins << m_leftMargin << wxT(";") << m_rightMargin << wxT(";") << m_topMargin << wxT(";") << m_bottomMargin;
        }
#endif
    }
}

// Operation to help implement drop caps for Epub/Mobi/HTML with custom CSS
bool wxRichTextDropCapsInfo::ApplyCharacterStyleHTML(wxRichTextBuffer& buffer, wxRichTextParagraph* para,
        wxRichTextStyleSheet* styleSheet, const wxRichTextAdvancedAttr& attr, const wxString& cssTemplate1,
        wxRichTextHTMLAdvHandler& handler)
{
    if (attr.HasDropCaps())
    {
        wxRichTextRange range = GetDropCapsRange(para, attr);
        if (range.GetStart() == -1 || range.GetEnd() == -1)
            return false;

        wxRichTextParagraphLayoutBox* parent = para->GetParentContainer();
        if (!parent)
            return false;

        // Now we have a range to work with. Let's construct a new
        // character style with the relevant CSS.
        
        wxRichTextVariantArray properties;

        // Get the default variable values for the current attr and HTML handler settings
        wxRichTextVariantArray variables;
        GetVariables(attr, handler, variables);

        wxString cssTemplate(cssTemplate1);

        // If attributes are specified per-paragraph/style, use these
        // instead of the configuration template.
        if (!attr.m_dropCapsCustomCSS.IsEmpty())
        {
            wxString str(attr.m_dropCapsCustomCSS);
            str.Trim(true); str.Trim(false);
            if (!str.IsEmpty())
                cssTemplate = str;
        }

        // Check for CSS template having been accidentally cleared or replaced with a space
        cssTemplate.Trim(true); cssTemplate.Trim(false);
        if (cssTemplate.IsEmpty())
            cssTemplate = wxRICHTEXT_DROP_CAPS_TEMPLATE;

        // Parse the CSS template into an array of CSS properties
        ParseCSS(cssTemplate, properties);

        // Do variable substitutions, so the appropriate default values for the considered
        // configuration can be used, but can be overridden by the user.
        SubstituteVariables(properties, variables);

        wxRichTextAttr simpleAttr;

        // If a char style is defined in drop caps, generate its CSS
        // and merge with the properties. The char style's CSS attributes do NOT override
        // those in the template CSS.
        bool needToWriteCSSStyle = true;
        wxString charStyleName;
        if (!attr.m_dropCapsCharacterStyle.IsEmpty())
        {
            wxRichTextCharacterStyleDefinition* charDef = styleSheet->FindCharacterStyle(attr.m_dropCapsCharacterStyle);
            if (charDef)
            {
                // If we define capitals, for example, this will ensure that it is respected.
                simpleAttr.Apply(charDef->GetStyleMergedWithBase(styleSheet));

                wxString customCSS = RichTextUtilities::GetCustomCSS(charDef);
                if (!customCSS.IsEmpty())
                {
                    // We will write the style as per normal using custom CSS
                    needToWriteCSSStyle = false;
                    charStyleName = attr.m_dropCapsCharacterStyle;
                }
                else
                {
                    // We will merge the generated CSS properties with the ones specifically for drop caps
                    wxRichTextVariantArray css2;
                    handler.WriteCSSCharacterAttributes(styleSheet, css2, charDef->GetStyleMergedWithBase(styleSheet), attr.m_dropCapsCharacterStyle,
                        false, wxT(" "));
                    if (css2.GetCount() > 0)
                        handler.Merge(properties, css2, false /* don't override */);
                }
            }
        }
        else
        {
            // No character style specified; set essential attributes to allow
            // the HTML handler to transform to capitals
            simpleAttr.SetTextEffects(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
            simpleAttr.SetTextEffectFlags(simpleAttr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
        }

        // Give it a dummy attribute just to satisfy the code
        if (simpleAttr.IsDefault())
            simpleAttr.SetFontWeight(wxFONTWEIGHT_NORMAL);

        wxAutomaticStylesHelper helper(& buffer);
        helper.SetFocusObject(parent);

        if (needToWriteCSSStyle)
        {
            bool createdNewStyle = false;
            wxString overrideName = wxT("Char Drop Caps");

            // When we merge in any char style we defined in the drop caps properties,
            // we need to make sure the style name will be unique. It will be if we pass advanced attributes
            // from the paragraph, which we're doing now.
            wxRichTextCharacterStyleDefinition* newDef = helper.FindOrCreateAutoCharacterStyle(styleSheet,
                simpleAttr, attr, wxEmptyString, createdNewStyle, overrideName);

            wxString css;
            wxString cssStyleName = wxRichTextHTMLAdvHandler::RichTextStyleToHTMLStyleName(newDef->GetName(), wxT("C_"));

            bool useMediaQuery = handler.HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET) ; // && (attr.m_dropCapsMode == wxTEXT_ATTR_ADV_DROP_CAPS_MODE_DROP_CAPS);

            if (useMediaQuery)
            {
                css << wxT("@media amzn-mobi\n");
                css << wxT("{\n");
                css << wxT(".") << cssStyleName << wxT(" { ");

                if (attr.m_dropCapsMode == wxTEXT_ATTR_ADV_DROP_CAPS_MODE_DROP_CAPS)
                    css << wxT("font-size: 3em; font-weight: bold;");
                else if (attr.m_dropCapsMode == wxTEXT_ATTR_ADV_DROP_CAPS_MODE_SMALL_CAPS)
                    css << wxT("font-size: 90%; font-weight: bold; text-transform: uppercase;");
                css << wxT(" }\n}\n\n");

                css << wxT("@media amzn-kf8\n");
                css << wxT("{\n");
            }

            // Write the CSS style to be used as custom CSS when generated.
            // TODO: if Kindle, write style to be used for KF7 also.
            css << wxT(".") << cssStyleName << wxT(" { ");

            size_t i;
            for (i = 0; i < properties.GetCount(); i++)
            {
                wxString name = properties[i].GetName();
                wxString value = properties[i].GetString();
                if (!value.IsEmpty())
                {
                    css << name << wxT(": ") << value;
                    if (i < (properties.GetCount()-1))
                        css << wxT("; ");
                }
            }

            css << wxT(" }\n");

            if (useMediaQuery)
            {
                css << wxT("}\n");
            }

            // Our way of denoting custom CSS: sticking it in the description.
            newDef->SetDescription(wxString(wxT("|")) + css);

            charStyleName = newDef->GetName();
        }

        if (!charStyleName.IsEmpty())
        {
            // Apply the style to the give range
            wxRichTextAttr charAttr;
            charAttr.SetCharacterStyleName(charStyleName);

            helper.SetStyle(range.FromInternal(), charAttr, wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY|wxRICHTEXT_SETSTYLE_RESET);

            return true;
        }
    }

    return false;
}

bool wxRichTextDropCapsInfo::ApplyCharacterStyleGeneric(wxRichTextBuffer& buffer, wxRichTextParagraph* para,
        wxRichTextStyleSheet* fastStyleSheet, const wxRichTextAdvancedAttr& attr,
        const wxString& cssTemplate)
{
    // For ODT, only necessary to modify the buffer in small caps mode
    if (attr.m_dropCapsMode == wxTEXT_ATTR_ADV_DROP_CAPS_MODE_SMALL_CAPS)
    {
        wxRichTextRange range(GetDropCapsRange(para, attr));
        if (range.GetStart() == -1 || range.GetEnd() == -1)
            return false;

        wxRichTextAttr simpleAttr;

        if (!attr.m_dropCapsCharacterStyle.IsEmpty())
        {
            simpleAttr.SetCharacterStyleName(attr.m_dropCapsCharacterStyle);
        }
        else
        {
            simpleAttr.SetTextEffects(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
            simpleAttr.SetTextEffectFlags(wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
            simpleAttr.SetFontWeight(wxFONTWEIGHT_BOLD);
        }

        wxRichTextParagraphLayoutBox* parent = para->GetParentContainer();
        if (!parent)
            return false;

        wxAutomaticStylesHelper helper(& buffer);
        helper.SetFocusObject(parent);

        helper.SetStyle(range.FromInternal(), simpleAttr, wxRICHTEXT_SETSTYLE_CHARACTERS_ONLY);
    }

    return true;
}

// Find the range specified by the attribute
wxRichTextRange wxRichTextDropCapsInfo::GetDropCapsRange(wxRichTextParagraph* para,
    const wxRichTextAdvancedAttr& attr)
{
    int charCount = attr.m_dropCapsCharCount;
    if (charCount < 1 || charCount > 100)
        charCount = 1;

    long rangeStart = -1;
    long rangeEnd = -1;

    // Find the range in question
    long pos = para->GetRange().GetStart();
    int currentCharCount = 0;
    int currentWordCount = 0;
    while (pos < para->GetRange().GetEnd())
    {
        wxString str(para->GetTextForRange(wxRichTextRange(pos, pos)));
        if (rangeStart == -1)
        {
            if (!(str.IsEmpty() || RichTextUtilities::Iswhitespace(str[0])))
            {
                currentCharCount ++;
                rangeStart = pos;
                if (charCount == 1 && (attr.m_dropCapsWordCount == 0))
                {
                    rangeEnd = rangeStart;
                    break;
                }
            }
        }
        else if (rangeEnd == -1)
        {
            if (!str.IsEmpty())
            {
                currentCharCount ++;
                if (RichTextUtilities::Iswhitespace(str[0]))
                {
                    currentWordCount ++;

                    if (attr.m_dropCapsWordCount > 0 && currentWordCount >= attr.m_dropCapsWordCount)
                    {
                        rangeEnd = pos-1;
                        break;
                    }
                    else if (attr.m_dropCapsWordCount == 0)
                    {
                        // If not looking for words, stop at a word break.
                        rangeEnd = pos-1;
                        break;
                    }
                    // Otherwise carry on.
                }

                if ((attr.m_dropCapsWordCount == 0) && (currentCharCount >= charCount))
                {
                    rangeEnd = pos;
                    break;
                }
            }
        }
        pos ++;
    }

    if (rangeEnd == -1)
        rangeEnd = para->GetRange().GetEnd()-1;

    return wxRichTextRange(rangeStart, rangeEnd);
}

// Parse semicolon CSS attributes into a wxRichTextVariantArray
bool wxRichTextDropCapsInfo::ParseCSS(const wxString& css, wxRichTextVariantArray& arr)
{
    return wxRichTextHTMLAdvHandler::ParseCSS(css, arr);
}

// Check custom CSS syntax
bool wxRichTextDropCapsInfo::CheckCustomCSS(const wxString& css, wxString& errMsg)
{
    if (css.IsEmpty())
        return true;

    wxString str(css);
    str.Trim(false);
    if (str.Find(wxT(".")) == 0 || str.Find(wxT("{")) != wxNOT_FOUND)
    {
        // Same string as in jutohmodule.cpp
        errMsg = wxRICHTEXT_DROP_CAPS_CUSTOM_CSS_CLASS_ERROR;
        return false;
    }
    else
        return true;
}

// Do variable substitutions
bool wxRichTextDropCapsInfo::SubstituteVariables(wxRichTextVariantArray& properties, const wxRichTextVariantArray& variables)
{
    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        wxVariant var(properties[i]);
        wxString oldValue(var.GetString());
        wxString value(var.GetString());

        size_t j;
        for (j = 0; j < variables.GetCount(); j++)
        {
            wxString varName = variables[j].GetName();
            wxString varValue = variables[j].GetString();

            value.Replace(varName, varValue);
        }

        // Can't have variables still in the value
        if (value.Find(wxT("$")) != wxNOT_FOUND)
            value = wxEmptyString;

        if (value != oldValue)
            properties[i] = value;
    }

    return true;
}

// Get variables for the current drop caps properties and current HTML handler settings
bool wxRichTextDropCapsInfo::GetVariables(const wxRichTextAdvancedAttr& attr, wxRichTextHTMLAdvHandler& handler, wxRichTextVariantArray& variables)
{
    if (attr.m_dropCapsMode == wxTEXT_ATTR_ADV_DROP_CAPS_MODE_DROP_CAPS)
    {
        // 2021-06-03: Size isn't right on Kindle, so revert to just the Epub values.
        // Actually, this messes up on Kindle for PC (too small) so revert again
        // back to Kindle-specific values. BUT TODO: try to improve.
#if 1
        if (handler.HasFlags(wxRICHTEXT_HANDLER_MOBIPOCKET))
        {
            variables.Add(wxVariant(wxEmptyString, wxT("$FONT-VARIANT$")));
            variables.Add(wxVariant(wxEmptyString, wxT("$MARGIN-LEFT$")));
            variables.Add(wxVariant(wxT("normal"), wxT("$FONT-WEIGHT$")));
            variables.Add(wxVariant(wxEmptyString, wxT("$HEIGHT$")));
            variables.Add(wxVariant(wxEmptyString, wxT("$LINE-HEIGHT$")));
            variables.Add(wxVariant(wxT("left"), wxT("$FLOAT$")));
            variables.Add(wxVariant(attr.m_dropCapsSpaceToText.IsEmpty() ? wxString(wxT("0.1em")) : attr.m_dropCapsSpaceToText,
                wxT("$MARGIN-RIGHT$")));

            wxString marginTop(wxT("-0.3225em"));
            wxString marginBottom(wxT("-0.3245em"));
            wxString fontSize(wxT("320%"));

            if (attr.m_dropCapsLineCount == 2)
            {
                fontSize = wxT("320%");
                marginTop = wxT("-0.3225em");
                marginBottom = wxT("-0.3245em");
            }
            else if (attr.m_dropCapsLineCount == 3)
            {
                fontSize = wxT("580%");
                marginTop = wxT("-0.41em");
                marginBottom = wxT("-0.41em");
            }
            else if (attr.m_dropCapsLineCount == 4)
            {
                fontSize = wxT("660%");
                marginTop = wxT("-0.41em");
                marginBottom = wxT("-0.41em");
            }
            else if (attr.m_dropCapsLineCount == 5)
            {
                fontSize = wxT("815%");
                marginTop = wxT("-0.42em");
                marginBottom = wxT("-0.42em");
            }
            else if (attr.m_dropCapsLineCount == 6)
            {
                fontSize = wxT("1150%");
                marginTop = wxT("-0.43em");
                marginBottom = wxT("-0.43em");
            }
            else if (attr.m_dropCapsLineCount == 7)
            {
                fontSize = wxT("1300%");
                marginTop = wxT("-0.43em");
                marginBottom = wxT("-0.43em");
            }
            else if (attr.m_dropCapsLineCount == 8)
            {
                fontSize = wxT("1450%");
                marginTop = wxT("-0.45em");
                marginBottom = wxT("-0.45em");
            }
            else if (attr.m_dropCapsLineCount == 9)
            {
                fontSize = wxT("1600%");
                marginTop = wxT("-0.48em");
                marginBottom = wxT("-0.48em");
            }
            else if (attr.m_dropCapsLineCount == 10)
            {
                fontSize = wxT("1900%");
                marginTop = wxT("-0.5em");
                marginBottom = wxT("-0.5em");
            }

            variables.Add(wxVariant(fontSize, wxT("$FONT-SIZE$")));
            variables.Add(wxVariant(marginTop, wxT("$MARGIN-TOP$")));
            variables.Add(wxVariant(marginBottom, wxT("$MARGIN-BOTTOM$")));
        }
        else
#endif
        {
            // Epub, HTML (and now Kindle)

            variables.Add(wxVariant(wxEmptyString, wxT("$FONT-VARIANT$")));
            variables.Add(wxVariant(wxEmptyString, wxT("$MARGIN-TOP$")));
            variables.Add(wxVariant(wxEmptyString, wxT("$MARGIN-BOTTOM$")));
            variables.Add(wxVariant(wxEmptyString, wxT("$MARGIN-LEFT$")));
            variables.Add(wxVariant(wxEmptyString, wxT("$FONT-WEIGHT$")));
            variables.Add(wxVariant(wxT("left"), wxT("$FLOAT$")));
            variables.Add(wxVariant(attr.m_dropCapsSpaceToText.IsEmpty() ? wxString(wxT("0.1em")) : attr.m_dropCapsSpaceToText,
                wxT("$MARGIN-RIGHT$")));
            variables.Add(wxVariant(wxT("0.75em"), wxT("$HEIGHT$")));
            variables.Add(wxVariant(wxT("90%"), wxT("$LINE-HEIGHT$")));

            wxString fontSize(wxT("280%"));
            if (attr.m_dropCapsLineCount == 2)
                fontSize = wxT("280%");
            else if (attr.m_dropCapsLineCount == 3)
                fontSize = wxT("460%");
            else if (attr.m_dropCapsLineCount == 4)
                fontSize = wxT("600%");
            else if (attr.m_dropCapsLineCount == 5)
                fontSize = wxT("760%");
            else if (attr.m_dropCapsLineCount == 6)
                fontSize = wxT("940%");
            else if (attr.m_dropCapsLineCount == 7)
                fontSize = wxT("1100%");
            else if (attr.m_dropCapsLineCount == 8)
                fontSize = wxT("1250%");
            else if (attr.m_dropCapsLineCount == 9)
                fontSize = wxT("1400%");
            else if (attr.m_dropCapsLineCount == 10)
                fontSize = wxT("1550%");

            variables.Add(wxVariant(fontSize, wxT("$FONT-SIZE$")));
        }
    }
    else if (attr.m_dropCapsMode == wxTEXT_ATTR_ADV_DROP_CAPS_MODE_SMALL_CAPS)
    {
        // Don't know why we had bold
        //variables.Add(wxVariant(wxT("bold"), wxT("$FONT-WEIGHT$")));
        variables.Add(wxVariant(wxEmptyString, wxT("$FONT-WEIGHT$")));
        variables.Add(wxVariant(wxEmptyString, wxT("$HEIGHT$")));
        variables.Add(wxVariant(wxEmptyString, wxT("$LINE-HEIGHT$")));
        variables.Add(wxVariant(wxEmptyString, wxT("$FLOAT$")));
        variables.Add(wxVariant(wxEmptyString, wxT("$MARGIN-LEFT$")));
        variables.Add(wxVariant(wxEmptyString, wxT("$MARGIN-TOP$")));
        variables.Add(wxVariant(wxEmptyString, wxT("$MARGIN-BOTTOM$")));
        variables.Add(wxVariant(attr.m_dropCapsSpaceToText.IsEmpty() ? wxString() : attr.m_dropCapsSpaceToText,
            wxT("$MARGIN-RIGHT$")));
        variables.Add(wxVariant(wxT("90%"), wxT("$FONT-SIZE$")));
        variables.Add(wxVariant(wxT("small-caps"), wxT("$FONT-VARIANT$")));
    }
    return true;
}

/*
 * wxRichTextDropCapsPage type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wxRichTextDropCapsPage, wxRichTextDialogPage )

IMPLEMENT_HELP_PROVISION(wxRichTextDropCapsPage)

wxArrayString wxRichTextDropCapsPage::m_charStyles;
//bool wxRichTextDropCapsPage::sm_boldHeaders = false;

/*
 * wxRichTextDropCapsPage event table definition
 */

BEGIN_EVENT_TABLE( wxRichTextDropCapsPage, wxRichTextDialogPage )

////@begin wxRichTextDropCapsPage event table entries
    EVT_UPDATE_UI( ID_DROPCAPS_ENABLE, wxRichTextDropCapsPage::OnDropcapsEnableUpdate )
    EVT_UPDATE_UI( ID_DROPCAPS_MODE, wxRichTextDropCapsPage::OnDropcapsDropCapsIsEnabledUpdate )
    EVT_UPDATE_UI( ID_DROPCAPS_LINE_COUNT, wxRichTextDropCapsPage::OnDropcapsLineCountUpdate )
    EVT_UPDATE_UI( ID_DROPCAPS_CHAR_COUNT, wxRichTextDropCapsPage::OnDropcapsDropCapsCharCountUpdate )
    EVT_CHECKBOX( ID_DROPCAPS_WORDS, wxRichTextDropCapsPage::OnDropcapsWordsClick )
    EVT_UPDATE_UI( ID_DROPCAPS_WORDS, wxRichTextDropCapsPage::OnDropcapsDropCapsIsEnabledUpdate )
    EVT_UPDATE_UI( ID_DROPCAPS_WORD_COUNT, wxRichTextDropCapsPage::OnDropcapsWordCountUpdate )
    EVT_UPDATE_UI( ID_DROPCAPS_SPACE_TO_TEXT, wxRichTextDropCapsPage::OnDropcapsDropCapsIsEnabledUpdate )
    EVT_UPDATE_UI( ID_DROPCAPS_CHAR_STYLE, wxRichTextDropCapsPage::OnDropcapsDropCapsIsEnabledUpdate )
    EVT_BUTTON( ID_DROPCAPS_INSERT_DEFAULTS, wxRichTextDropCapsPage::OnDropcapsInsertDefaultsClick )
    EVT_UPDATE_UI( ID_DROPCAPS_INSERT_DEFAULTS, wxRichTextDropCapsPage::OnDropcapsDropCapsIsEnabledUpdate )
    EVT_UPDATE_UI( ID_DROPCAPS_CUSTOM_CSS, wxRichTextDropCapsPage::OnDropcapsDropCapsIsEnabledUpdate )
////@end wxRichTextDropCapsPage event table entries

END_EVENT_TABLE()


/*
 * wxRichTextDropCapsPage constructors
 */

wxRichTextDropCapsPage::wxRichTextDropCapsPage()
{
    Init();
}

wxRichTextDropCapsPage::wxRichTextDropCapsPage( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    Init();
    Create(parent, id, pos, size, style);
}


/*
 * wxRichTextNotesPage creator
 */

bool wxRichTextDropCapsPage::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////!@begin wxRichTextDropCapsPage creation
    wxRichTextDialogPage::Create( parent, id, pos, size, style );

    CreateControls();
    //Centre();
////!@end wxRichTextDropCapsPage creation
    return true;
}

/*
 * wxRichTextDropCapsPage destructor
 */

wxRichTextDropCapsPage::~wxRichTextDropCapsPage()
{
////@begin wxRichTextDropCapsPage destruction
////@end wxRichTextDropCapsPage destruction
}

/*
 * Member initialisation
 */

void wxRichTextDropCapsPage::Init()
{
////@begin wxRichTextDropCapsPage member initialisation
    m_innerSizer = NULL;
    m_dropCapsEnableCtrl = NULL;
    m_dropCapsModeCtrl = NULL;
    m_lineCountCtrl = NULL;
    m_wholeWordCtrl = NULL;
    m_wordCountCtrl = NULL;
    m_spaceToTextCtrl = NULL;
    m_charStylesCtrl = NULL;
    m_customCSSCtrl = NULL;
////@end wxRichTextDropCapsPage member initialisation
}

/*
 * Control creation for wxRichTextNotesPage
 */

void wxRichTextDropCapsPage::CreateControls()
{    
////@begin wxRichTextDropCapsPage content construction
    wxRichTextDropCapsPage* itemRichTextDialogPage1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemRichTextDialogPage1->SetSizer(itemBoxSizer2);

    m_innerSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_innerSizer, 1, wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer4 = new wxBoxSizer(wxVERTICAL);
    m_innerSizer->Add(itemBoxSizer4, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_dropCapsEnableCtrl = new wxCheckBox( itemRichTextDialogPage1, ID_DROPCAPS_ENABLE, _("&Display drop caps"), wxDefaultPosition, wxDefaultSize, 0 );
    m_dropCapsEnableCtrl->SetValue(false);
    m_dropCapsEnableCtrl->SetHelpText(_("Check to enable drop caps for this paragraph."));
    if (wxRichTextDropCapsPage::ShowToolTips())
        m_dropCapsEnableCtrl->SetToolTip(_("Check to enable drop caps for this paragraph."));
    itemBoxSizer4->Add(m_dropCapsEnableCtrl, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    itemBoxSizer4->Add(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxFlexGridSizer* itemFlexGridSizer7 = new wxFlexGridSizer(0, 2, 0, 0);
    itemBoxSizer4->Add(itemFlexGridSizer7, 1, wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText8 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Display &mode:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText8->SetHelpText(_("Specify Drop Caps to show drop caps, or Small Caps to show the first letters or words in small caps and bold."));
    if (wxRichTextDropCapsPage::ShowToolTips())
        itemStaticText8->SetToolTip(_("Specify Drop Caps to show drop caps, or Small Caps to show the first letters or words in small caps and bold."));
    itemFlexGridSizer7->Add(itemStaticText8, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxArrayString m_dropCapsModeCtrlStrings;
    m_dropCapsModeCtrlStrings.Add(_("Drop Caps"));
    m_dropCapsModeCtrlStrings.Add(_("Small Caps"));
    m_dropCapsModeCtrl = new wxChoice( itemRichTextDialogPage1, ID_DROPCAPS_MODE, wxDefaultPosition, wxDefaultSize, m_dropCapsModeCtrlStrings, 0 );
    m_dropCapsModeCtrl->SetStringSelection(_("Drop Caps"));
    itemFlexGridSizer7->Add(m_dropCapsModeCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText10 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Number of &lines:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer7->Add(itemStaticText10, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_lineCountCtrl = new wxSpinCtrl( itemRichTextDialogPage1, ID_DROPCAPS_LINE_COUNT, wxT("2"), wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(40, -1)), wxSP_ARROW_KEYS, 2, 10, 2 );
    m_lineCountCtrl->SetHelpText(_("The number of lines the letter should take up vertically."));
    if (wxRichTextDropCapsPage::ShowToolTips())
        m_lineCountCtrl->SetToolTip(_("The number of lines the letter should take up vertically."));
    itemFlexGridSizer7->Add(m_lineCountCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText12 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&Number of characters:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer7->Add(itemStaticText12, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer13 = new wxBoxSizer(wxHORIZONTAL);
    itemFlexGridSizer7->Add(itemBoxSizer13, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxSpinCtrl* itemSpinCtrl14 = new wxSpinCtrl( itemRichTextDialogPage1, ID_DROPCAPS_CHAR_COUNT, wxT("1"), wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(40, -1)), wxSP_ARROW_KEYS, 1, 100, 1 );
    itemSpinCtrl14->SetHelpText(_("The number of characters that should be dropped."));
    if (wxRichTextDropCapsPage::ShowToolTips())
        itemSpinCtrl14->SetToolTip(_("The number of characters that should be dropped."));
    itemBoxSizer13->Add(itemSpinCtrl14, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_wholeWordCtrl = new wxCheckBox( itemRichTextDialogPage1, ID_DROPCAPS_WORDS, _("Number of &words:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_wholeWordCtrl->SetValue(false);
    m_wholeWordCtrl->SetHelpText(_("Check to make the whole word drop caps."));
    if (wxRichTextDropCapsPage::ShowToolTips())
        m_wholeWordCtrl->SetToolTip(_("Check to make the whole word drop caps."));
    itemFlexGridSizer7->Add(m_wholeWordCtrl, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_wordCountCtrl = new wxSpinCtrl( itemRichTextDialogPage1, ID_DROPCAPS_WORD_COUNT, wxT("0"), wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(40, -1)), wxSP_ARROW_KEYS, 0, 100, 0 );
    m_wordCountCtrl->SetHelpText(_("The number of words that should be formatted."));
    if (wxRichTextDropCapsPage::ShowToolTips())
        m_wordCountCtrl->SetToolTip(_("The number of words that should be formatted."));
    itemFlexGridSizer7->Add(m_wordCountCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText17 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("&Space to text:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer7->Add(itemStaticText17, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_spaceToTextCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_DROPCAPS_SPACE_TO_TEXT, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(40, -1)), 0 );
    m_spaceToTextCtrl->SetHelpText(_("The distance from the drop caps to the following text. Examples: 1em, 0.5cm, 6pt"));
    if (wxRichTextDropCapsPage::ShowToolTips())
        m_spaceToTextCtrl->SetToolTip(_("The distance from the drop caps to the following text. Examples: 1em, 0.5cm, 6pt"));
    itemFlexGridSizer7->Add(m_spaceToTextCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText19 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("C&haracter style:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemFlexGridSizer7->Add(itemStaticText19, 0, wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxArrayString m_charStylesCtrlStrings;
    m_charStylesCtrl = new wxComboBox( itemRichTextDialogPage1, ID_DROPCAPS_CHAR_STYLE, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(167, -1)), m_charStylesCtrlStrings, wxCB_DROPDOWN );
    m_charStylesCtrl->SetHelpText(_("An optional character style. The style may have custom CSS."));
    if (wxRichTextDropCapsPage::ShowToolTips())
        m_charStylesCtrl->SetToolTip(_("An optional character style. The style may have custom CSS."));
    itemFlexGridSizer7->Add(m_charStylesCtrl, 0, wxALIGN_LEFT|wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer21 = new wxBoxSizer(wxVERTICAL);
    itemFlexGridSizer7->Add(itemBoxSizer21, 0, wxALIGN_RIGHT|wxGROW, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText22 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Custom CSS &properties:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer21->Add(itemStaticText22, 0, wxALIGN_RIGHT|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    itemBoxSizer21->Add(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 3)).y, 1, wxALIGN_CENTER_HORIZONTAL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxButton* itemButton24 = new wxButton( itemRichTextDialogPage1, ID_DROPCAPS_INSERT_DEFAULTS, _("Insert Defaults"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton24->SetHelpText(_("Sets the custom CSS to relevant properties."));
    if (wxRichTextDropCapsPage::ShowToolTips())
        itemButton24->SetToolTip(_("Sets the custom CSS to relevant properties."));
    itemBoxSizer21->Add(itemButton24, 0, wxALIGN_RIGHT|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    m_customCSSCtrl = new wxTextCtrl( itemRichTextDialogPage1, ID_DROPCAPS_CUSTOM_CSS, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(167, 43)), wxTE_MULTILINE|wxTE_RICH );
    m_customCSSCtrl->SetHelpText(_("Optional CSS properties to use instead of the defaults."));
    if (wxRichTextDropCapsPage::ShowToolTips())
        m_customCSSCtrl->SetToolTip(_("Optional CSS properties to use instead of the defaults."));
    itemFlexGridSizer7->Add(m_customCSSCtrl, 0, wxALIGN_LEFT|wxGROW|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    itemFlexGridSizer7->AddGrowableRow(6);
    itemFlexGridSizer7->AddGrowableCol(1);

    itemBoxSizer4->Add(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(-1, 3)).y, 0, wxALIGN_CENTER_HORIZONTAL|wxLEFT|wxRIGHT, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText27 = new wxStaticText( itemRichTextDialogPage1, wxID_STATIC, _("Note that drop caps will be shown in the generated document, not in the editor."), wxDefaultPosition, wxDefaultSize, 0 );
    itemStaticText27->Wrap(wxDLG_UNIT(itemRichTextDialogPage1, wxSize(307, -1)).x);
    itemBoxSizer4->Add(itemStaticText27, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemRichTextDialogPage1, wxSize(3, -1)).x);

    // Set validators
    m_dropCapsEnableCtrl->SetValidator( wxGenericValidator(& m_info.m_dropCapsEnabled) );
    m_dropCapsModeCtrl->SetValidator( wxGenericValidator(& m_info.m_mode) );
    m_lineCountCtrl->SetValidator( wxGenericValidator(& m_info.m_lineCount) );
    itemSpinCtrl14->SetValidator( wxGenericValidator(& m_info.m_charCount) );
    m_wordCountCtrl->SetValidator( wxGenericValidator(& m_info.m_wordCount) );
    m_spaceToTextCtrl->SetValidator( wxGenericValidator(& m_info.m_spaceToText) );
    m_charStylesCtrl->SetValidator( wxGenericValidator(& m_info.m_charStyle) );
    m_customCSSCtrl->SetValidator( wxGenericValidator(& m_info.m_customCSS) );
////@end wxRichTextDropCapsPage content construction

    SetReadOnly(wxRichTextFormattingDialogEx::GetDialog(this)->IsReadOnly());

    //if (!sm_boldHeaders)
    //    m_innerSizer->Show(m_staticTOCHeader, false);
}

/*
 * Should we show tooltips?
 */

bool wxRichTextDropCapsPage::ShowToolTips()
{
    return wxRichTextFormattingDialog::ShowToolTips();
}

bool wxRichTextDropCapsPage::TransferDataToWindow()
{
    m_charStylesCtrl->Freeze();
    m_charStylesCtrl->Clear();
    wxArrayString charStyles = m_charStyles;
    charStyles.Sort();
    charStyles.Insert(wxT("(none)"), 0);
    m_charStylesCtrl->Append(charStyles);
    m_charStylesCtrl->Thaw();

    wxRichTextFormattingDialogEx* dialog = wxRichTextFormattingDialogEx::GetDialog(this);
    if (dialog)
        m_info.CopyFrom(dialog->GetAdvancedAttributes());

    wxRichTextDialogPage::TransferDataToWindow();
    
    m_wholeWordCtrl->SetValue(m_info.m_wordCount > 0);
    
    return true;
}

bool wxRichTextDropCapsPage::TransferDataFromWindow()
{
    wxRichTextDialogPage::TransferDataFromWindow();
    
    if (m_wholeWordCtrl->GetValue() && m_wordCountCtrl->GetValue() > 0)
        m_info.m_wordCount = wxMax(1, m_info.m_wordCount);
    else
        m_info.m_wordCount = 0;

    wxRichTextFormattingDialogEx* dialog = wxRichTextFormattingDialogEx::GetDialog(this);
    if (dialog)
        m_info.CopyTo(dialog->GetAdvancedAttributes());

    wxString untranslatedErrMsg;
    if (!wxRichTextDropCapsInfo::CheckCustomCSS(m_info.m_customCSS, untranslatedErrMsg))
    {
        wxMessageBox(wxGetTranslation(untranslatedErrMsg), wxTheApp->GetAppName(), wxOK|wxICON_INFORMATION, wxGetTopLevelParent(this));
        return false;
    }

    return true;
}

/*
 * Get bitmap resources
 */

wxBitmap wxRichTextDropCapsPage::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wxRichTextDropCapsPage bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wxRichTextDropCapsPage bitmap retrieval
}

/*
 * Get icon resources
 */

wxIcon wxRichTextDropCapsPage::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wxRichTextDropCapsPage icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wxRichTextDropCapsPage icon retrieval
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DROPCAPS_ENABLE
 */

void wxRichTextDropCapsPage::OnDropcapsEnableUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DROPCAPS_WHOLEWORD
 */

void wxRichTextDropCapsPage::OnDropcapsLineCountUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_dropCapsEnableCtrl->GetValue() && m_dropCapsModeCtrl->GetSelection() == 0);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DROPCAPS_CHAR_COUNT
 */

void wxRichTextDropCapsPage::OnDropcapsDropCapsCharCountUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_dropCapsEnableCtrl->GetValue() && !m_wholeWordCtrl->GetValue());
}

/*
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_DROPCAPS_INSERT_DEFAULTS
 */

void wxRichTextDropCapsPage::OnDropcapsInsertDefaultsClick( wxCommandEvent& event )
{
    m_customCSSCtrl->SetValue(wxRICHTEXT_DROP_CAPS_TEMPLATE);
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DROPCAPS_MODE
 */

void wxRichTextDropCapsPage::OnDropcapsDropCapsIsEnabledUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_dropCapsEnableCtrl->GetValue());
}

/*
 * wxEVT_UPDATE_UI event handler for ID_DROPCAPS_WORD_COUNT
 */

void wxRichTextDropCapsPage::OnDropcapsWordCountUpdate( wxUpdateUIEvent& event )
{
    event.Enable(!IsReadOnly() && m_wholeWordCtrl->GetValue());
}

/*
 * wxEVT_COMMAND_CHECKBOX_CLICKED event handler for ID_DROPCAPS_WORDS
 */

void wxRichTextDropCapsPage::OnDropcapsWordsClick( wxCommandEvent& event )
{
    if (!IsReadOnly())
    {
        if (m_wholeWordCtrl->GetValue() && m_wordCountCtrl->GetValue() == 0)
            m_wordCountCtrl->SetValue(1);
        else if (!m_wholeWordCtrl->GetValue() && m_wordCountCtrl->GetValue() > 0)
            m_wordCountCtrl->SetValue(0);
    }
}

#endif
    // wxRICHTEXT_USE_ADVANCED_ATTRIBUTES
