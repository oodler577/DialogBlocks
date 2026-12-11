/////////////////////////////////////////////////////////////////////////////
// Name:        wx/richtext/richtexthtml_properties.h
// Purpose:     Advanced HTML property handling for wxRichTextCtrl.
//              Allows specification of e.g. Epub 3 markup that is out of
//              the scope of wxRTC attributes.
// Author:      Julian Smart
// Modified by:
// Created:     2013-12-27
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
#include "richtextutils/richtexthtml_adv.h"
#include "richtextutils/richtexttagpropertiespage.h"
#include "richtextutils/richtextobjpropertiespage.h"
#include "richtextutils/richtextcontainer.h"
#include "richtextutils/bitmaps/defaultinputimage.xpm"
#include "fileutils/fileutils.h"
#include "wx/richtext/richtextstyles.h"
#include "wx/richtext/richtextsizepage.h"
#include "wx/sstream.h"
#include "imageutils/imageblock.h"
#include "imageutils/imageutils.h"
#include "datautils/datautils.h"
#include "variantutils/variantutils.h"
#include "uiutils/progressnotifier.h"
#include "wx/fontenum.h"
#include "epubutils/epub_utils.h"

#ifndef WX_PRECOMP
#endif

#include "wx/filename.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"

#if wxUSE_FILESYSTEM
#include "wx/filesys.h"
#include "wx/fs_mem.h"
#endif

#if wxUSE_RICHTEXT_INPUT_TAGS
#include "richtextutils/richtexthtml_input.h"
#endif
#include "richtextutils/richtextssml.h"

void wxRichTextHTMLPropertyDescription::Copy(const wxRichTextHTMLPropertyDescription& descr)
{
    m_propertyDetails = descr.m_propertyDetails;
    m_kind = descr.m_kind;
    m_htmlName = descr.m_htmlName;
    m_valueMappingFrom = descr.m_valueMappingFrom;
    m_valueMappingTo = descr.m_valueMappingTo;
    m_minHTMLVersion = descr.m_minHTMLVersion;
    m_falseIsEmpty = descr.m_falseIsEmpty;

    // An optional HTML export helper that can do more complex code generation
    if (descr.m_codeGenerator)
        SetCodeGenerator(descr.m_codeGenerator->Clone());
    else if (m_codeGenerator)
    {
        delete m_codeGenerator;
        m_codeGenerator = NULL;
    }
}

bool wxRichTextHTMLPropertyDescription::operator==(const wxRichTextHTMLPropertyDescription& descr) const
{
    if (!(m_propertyDetails == descr.m_propertyDetails))
        return false;

    if (!(m_kind == descr.m_kind && m_htmlName == descr.m_htmlName &&
          m_minHTMLVersion == descr.m_minHTMLVersion &&
          m_valueMappingFrom == descr.m_valueMappingFrom &&
          m_valueMappingTo == descr.m_valueMappingTo &&
          m_falseIsEmpty == descr.m_falseIsEmpty
          ))
          return false;

    return true;
}

void wxRichTextHTMLPropertyDescription::Init()
{
    m_kind = Kind_Unknown;
    m_codeGenerator = NULL;
    m_minHTMLVersion = 5;
    m_falseIsEmpty = false;
}

void wxRichTextHTMLPropertyDescription::Cleanup()
{
    if (m_codeGenerator)
    {
        delete m_codeGenerator;
        m_codeGenerator = NULL;
    }
}

// Finds actual output value using value mapping, if any
wxString wxRichTextHTMLPropertyDescription::GetValueFromMapping(const wxString& from) const
{
    int idx = m_valueMappingFrom.Index(from);
    if (idx != wxNOT_FOUND)
        return m_valueMappingTo[idx];
    else
        return from;
}

// Sets the pointer to the code generator for this property, if any, deleting the old one
void wxRichTextHTMLPropertyDescription::SetCodeGenerator(wxRichTextHTMLPropertyCodeGenerator* gen)
{
    if (m_codeGenerator)
    {
        delete m_codeGenerator;
        m_codeGenerator = NULL;
    }
    m_codeGenerator = gen;
}

// Generates name and value, using the generator object if there is one, otherwise using the mapping,
// or just outputting the value.
bool wxRichTextHTMLPropertyDescription::Generate(wxRichTextHTMLAdvHandler* handler, const wxRichTextProperties& properties, const wxVariant& propertyValue, wxString& name, wxString& value)
{
    if (m_codeGenerator)
        return m_codeGenerator->Generate(*this, handler, properties, propertyValue, name, value);
    else
    {
        if (GetFalseIsEmpty() &&
            ((propertyValue.GetType() == wxT("bool") && !propertyValue.GetBool()) ||
             (propertyValue.GetType() == wxT("string") && propertyValue.GetString() != wxT("yes") && propertyValue.GetString() != wxT("true"))))

        {
            value = wxEmptyString;
            return true;
        }

        name = m_htmlName;
        if (propertyValue.GetType() == wxT("string"))
            value = GetValueFromMapping(propertyValue.GetString());
        else // TODO: better output of different types
            value = propertyValue.MakeString();
        return true;
    }
}

WX_DEFINE_OBJARRAY(wxRichTextHTMLPropertyDescriptionArray)

wxRichTextHTMLPropertyDescriptionRegistry* wxRichTextHTMLPropertyDescriptionRegistry::sm_registry = NULL;

wxRichTextHTMLPropertyDescriptionRegistry::~wxRichTextHTMLPropertyDescriptionRegistry()
{
    sm_registry = NULL;
}

void wxRichTextHTMLPropertyDescriptionRegistry::Init()
{
    sm_registry = this;
}

// Populates standard properties
void wxRichTextHTMLPropertyDescriptionRegistry::PopulateStandardProperties()
{
    // See: http://mtdh.ruralinstitute.umt.edu/blog/wp-content/uploads/Accessible_EPUB_3_sized.pdf

    {
        wbPropertyCategory category(wxTRANSLATE("Attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("An optional identifier for the element.")),
                           wxVariant(wxEmptyString, wxT("Id"))),
                wxRichTextHTMLPropertyDescription::Kind_Other, wxT("id")); // Make it Other because it must be processed specially
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("An optional class for the element. The class will replace the style specified by applying Jutoh formatting, except for tag objects, where the class will be used in addition to the Style setting.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Class"))),
                wxRichTextHTMLPropertyDescription::Kind_Other, wxT("class")); // Make it Kind_Other because it must be processed specially
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The optional Epub 3 type describing the object. This attribute will only be output to Epub 3 files.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Epub type")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("epub:type"));
            prop.SetChoices(wxRichTextHTMLPropertyDescriptionRegistry::GetAllEpubTypes());
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("An indication of the purpose of an element. For example, use the value \"presentation\" to denote purely decorative images.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Role")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("role"));

            // This is probably correct:
            // http://www.w3.org/TR/wai-aria/roles#role_definitions

            wxArrayString choices;
            choices.Add(wxT("alert"));
            choices.Add(wxT("alertdialog"));
            choices.Add(wxT("application"));
            choices.Add(wxT("article"));
            choices.Add(wxT("banner"));
            choices.Add(wxT("button"));
            choices.Add(wxT("cell"));
            choices.Add(wxT("checkbox"));
            choices.Add(wxT("columnheader"));
            choices.Add(wxT("combobox"));
            choices.Add(wxT("complementary"));
            choices.Add(wxT("contentinfo"));
            choices.Add(wxT("definition"));
            choices.Add(wxT("dialog"));
            choices.Add(wxT("directory"));
            choices.Add(wxT("document"));
            choices.Add(wxT("figure"));
            choices.Add(wxT("form"));
            choices.Add(wxT("grid"));
            choices.Add(wxT("gridcell"));
            choices.Add(wxT("group"));
            choices.Add(wxT("heading"));
            choices.Add(wxT("img"));
            choices.Add(wxT("link"));
            choices.Add(wxT("list"));
            choices.Add(wxT("listbox"));
            choices.Add(wxT("listitem"));
            choices.Add(wxT("log"));
            choices.Add(wxT("main"));
            choices.Add(wxT("marquee"));
            choices.Add(wxT("math"));
            choices.Add(wxT("menu"));
            choices.Add(wxT("menubar"));
            choices.Add(wxT("menuitem"));
            choices.Add(wxT("menuitemcheckbox"));
            choices.Add(wxT("menuitemradio"));
            choices.Add(wxT("navigation"));
            choices.Add(wxT("none"));
            choices.Add(wxT("note"));
            choices.Add(wxT("option"));
            choices.Add(wxT("presentation"));
            choices.Add(wxT("progressbar"));
            choices.Add(wxT("radio"));
            choices.Add(wxT("radiogroup"));
            choices.Add(wxT("region"));
            choices.Add(wxT("row"));
            choices.Add(wxT("rowgroup"));
            choices.Add(wxT("rowheader"));
            choices.Add(wxT("scrollbar"));
            choices.Add(wxT("search"));
            choices.Add(wxT("separator"));
            choices.Add(wxT("slider"));
            choices.Add(wxT("spinbutton"));
            choices.Add(wxT("status"));
            choices.Add(wxT("tab"));
            choices.Add(wxT("table"));
            choices.Add(wxT("tablist"));
            choices.Add(wxT("tabpanel"));
            choices.Add(wxT("textbox"));
            choices.Add(wxT("timer"));
            choices.Add(wxT("toolbar"));
            choices.Add(wxT("tooltip"));
            choices.Add(wxT("tree"));
            choices.Add(wxT("treegrid"));
            choices.Add(wxT("treeitem"));

            // See also https://www.w3.org/TR/epub-aria-authoring-11/

            wxArrayString docRoles(ebEpubGenerator::GetARIARoles());
            DataUtilities::AppendArray(choices,docRoles);

#if 0
            // From proposal:
            // http://www.w3.org/wiki/PF/XTech/HTML5/RoleAttribute#Proposal_for_a_.22role.22_attribute_for_HTML5
            // so probably wrong
            wxArrayString choices;
            choices.Add(wxT("decorative"));
            choices.Add(wxT("layout"));
            choices.Add(wxT("icon"));
            choices.Add(wxT("logo"));
            choices.Add(wxT("photo"));
            choices.Add(wxT("illustrative"));
            choices.Add(wxT("albumphoto"));
            choices.Add(wxT("portrait"));
            choices.Add(wxT("satelliteimage"));
            choices.Add(wxT("visualization"));
            choices.Add(wxT("chart"));
            choices.Add(wxT("diagram"));
            choices.Add(wxT("drawing"));
            choices.Add(wxT("geomap"));
            choices.Add(wxT("mathexpr"));
            choices.Add(wxT("musicscore"));
            choices.Add(wxT("livecam"));
#endif
            choices.Sort();
            prop.SetChoices(choices);
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        {
            // Does lang work in Epub 2, Kindle etc.?
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("An optional language specification.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Language")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("lang"));

            wxEncodingEnumerator::Init();

            wxArrayString choices;
            size_t i;
            for (i = 0; i < wxEncodingEnumerator::GetWindowsLanguageCount(); i++)
            {
                wxString isoCode = wxEncodingEnumerator::GetWindowsLanguageISOCode(i);
                if (!isoCode.IsEmpty())
                {
                    wxString twoLetterName = isoCode.BeforeFirst(wxT('-'));
                    if (choices.Index(twoLetterName) == wxNOT_FOUND)
                        choices.Add(twoLetterName);
                    if (choices.Index(isoCode) == wxNOT_FOUND)
                        choices.Add(isoCode);
                }
            }

            choices.Sort();
            prop.SetChoices(choices);
            //prop.SetGroupName(wxT("importantattributes"));
            prop.SetGroupName(wxT("languageattribute"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("An optional title for the element.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Title"))),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("title"));
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        // 2024-11-23: ARIA attributes
        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A description for the element.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("ARIA description"))),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("aria-description"));
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A space-separated list of identifiers referencing elements that describe this element.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("ARIA described by"))),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("aria-describedby"));
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A short label for the element.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("ARIA label"))),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("aria-label"));
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A space-separated list of identifiers referencing elements that label this element.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("ARIA labelled by"))),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("aria-labelledby"));
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Check to hide the element from assistive technology.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("ARIA hidden")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("aria-hidden"));
            prop.SetGroupName(wxT("importantattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("true,false"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A space-separated list of identifiers referencing elements that describe this element in detail.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("ARIA details")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("aria-details"));
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A space-separated list of identifiers referencing elements that offer an alternative navigation flow.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("ARIA flow to")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("aria-flowto"));
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A label that offers more appropriate text for braille, for example using abbreviations.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("ARIA braille label")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("aria-braillelabel"));
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Indicates the level of an element that is not a heading element.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("ARIA level")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("aria-level"));
            prop.SetGroupName(wxT("importantattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("1,2,3,4,5,6,7,8,9,10"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Optional attributes for the element. Use these to specify JavaScript handlers, for example.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Custom attributes")), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_Other, wxEmptyString); // Make it Kind_Other because it must be processed specially
            prop.SetGroupName(wxT("importantattributes"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Iframe attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The source HTML document.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Source document")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("src"));
            prop.SetGroupName(wxT("iframeattributes"));
            AddDescription(prop);
        }
    }

#if wxUSE_RICHTEXT_INPUT_TAGS
    {
        wbPropertyCategory category(wxTRANSLATE("Button attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The type of button. Normally this will be 'button'.")),
                           wxVariant(wxT("button"), wxTRANSLATE("Button type")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("type"));
            prop.SetGroupName(wxT("buttononlyattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("button,reset,submit"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies a URL to send the form data to, if the type is 'submit'.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Form action")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("formaction"));
            prop.SetGroupName(wxT("buttonattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies the encoding of the form data, if the type is 'submit'.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Form encoding")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("formenctype"));
            prop.SetGroupName(wxT("buttonattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("application/x-www-form-urlencoded,multipart/form-data,text/plain"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies how to send the form data, if the type is 'submit'.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Form method")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("formmethod"));
            prop.SetGroupName(wxT("buttonattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("get,post"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies that the form should not be validated, if the type is 'submit'.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Form novalidate")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("formnovalidate"));
            prop.SetGroupName(wxT("buttonattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("formnovalidate"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies where to show the response after the form has been submitted, if the type is 'submit'.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Form target")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("formtarget"));
            prop.SetGroupName(wxT("buttonattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("_blank,_self,_parent,_top"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies the button label.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Button label")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("value"));
            prop.SetGroupName(wxT("buttononlyattributes"));
            AddDescription(prop);
        }

    }

    {
        wbPropertyCategory category(wxTRANSLATE("Text area attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The number of columns (characters) in the control.")),
                           wxVariant(wxT(""), wxTRANSLATE("Columns")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("cols"));
            prop.SetGroupName(wxT("textareaattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The number of lines in the control.")),
                           wxVariant(wxT(""), wxTRANSLATE("Rows")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("rows"));
            prop.SetGroupName(wxT("textareaattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The maximum number of characters allowed in the control.")),
                           wxVariant(wxT(""), wxTRANSLATE("Max length")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("maxlength"));
            prop.SetGroupName(wxT("textareaattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A short hint that will appear in the control initially.")),
                           wxVariant(wxT(""), wxTRANSLATE("Placeholder")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("placeholder"));
            prop.SetGroupName(wxT("textareaattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies that the control should be read-only.")),
                           wxVariant(wxT(""), wxTRANSLATE("Read-only")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("readonly"));
            prop.SetGroupName(wxT("textareaattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("readonly"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The default text for the control.")),
                           wxVariant(wxT(""), wxTRANSLATE("Text value")), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("value"));
            prop.SetGroupName(wxT("textareaonlyattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies how the text will be wrapped when used in a form.")),
                           wxVariant(wxT(""), wxTRANSLATE("Wrap")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("wrap"));
            prop.SetGroupName(wxT("textareaattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("hard,soft"),wxT(",")));
            AddDescription(prop);
        }

    }

    {
        wbPropertyCategory category(wxTRANSLATE("Form attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The character encodings that can be used in this form.")),
                           wxVariant(wxT(""), wxTRANSLATE("Accept charset")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("accept-charset"));
            prop.SetGroupName(wxT("formattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The target address for submitting form data to.")),
                           wxVariant(wxT(""), wxTRANSLATE("Action")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("action"));
            prop.SetGroupName(wxT("formattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Whether autocomplete should be enabled for this form.")),
                           wxVariant(wxT(""), wxTRANSLATE("Form autocomplete")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("autocomplete"));
            prop.SetGroupName(wxT("formattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("on,off"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("How the data should be encoded for submission to the server, if the method is 'post'.")),
                           wxVariant(wxT(""), wxTRANSLATE("Encoding type")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("enctype"));
            prop.SetGroupName(wxT("formattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("application/x-www-form-urlencoded,multipart/form-data,text/plain"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The HTTP method to use when sending form data.")),
                           wxVariant(wxT("get"), wxTRANSLATE("Method")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("method"));
            prop.SetGroupName(wxT("formattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("get,post"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A name for the form.")),
                           wxVariant(wxT(""), wxTRANSLATE("Form name")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("name"));
            prop.SetGroupName(wxT("formattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The HTTP method to use when sending form data.")),
                           wxVariant(wxT(""), wxTRANSLATE("Novalidate")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("novalidate"));
            prop.SetGroupName(wxT("formattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("novalidate"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies where to show the response after the form has been submitted.")),
                           wxVariant(wxT(""), wxTRANSLATE("Target")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("target"));
            prop.SetGroupName(wxT("formattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("_blank,_self,_parent,_top"),wxT(",")));
            AddDescription(prop);
        }
    }

    {
        // These won't be displayed or edited by the user; they are there to allow
        // code generation to work by adding appropriate attributes.
        // Actually NO, now it's needed by "input".
        wbPropertyCategory category(wxTRANSLATE("Input attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("The type of input."),
                           wxVariant(wxT("button"), wxTRANSLATE("Input type")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("type"));
            prop.SetGroupName(wxT("inputattributes"));
            prop.SetChoices(DataUtilities::StringToArray(
                wxT("button,checkbox,color,date,datetime,datetime-local,email,file,hidden,image,month,number,password,radio,range,reset,search,submit,tel,text,time,url,week"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies the control text. For buttons, it supplies the label text. For text controls, it is the initial text value. For checkbox, radio and image controls, it is the value associated with the input.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Control value")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("value"));
            prop.SetGroupName(wxT("inputattributes"));
            AddDescription(prop);
        }
        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies whether a checkbox or radio button is initially checked."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Checked")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("checked"));
            prop.SetGroupName(wxT("inputattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("checked"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies a label for checkboxes and radio buttons."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Input label")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("NONE"));
            prop.SetGroupName(wxT("inputattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies a maximum number or date."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Maximum")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("max"));
            prop.SetGroupName(wxT("inputattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies a minimum number or date."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Minimum")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("min"));
            prop.SetGroupName(wxT("inputattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies whether a user can enter multiple items."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Multiple")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("multiple"));
            prop.SetGroupName(wxT("inputattributeslist"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("multiple"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies a regular expression that the value is checked against."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Pattern")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("multiple"));
            prop.SetGroupName(wxT("inputattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies legal intervals for numeric input."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Step")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("step"));
            prop.SetGroupName(wxT("inputattributes"));
            AddDescription(prop);
        }

        /// CONTROL ATTRIBUTES BELOW, not in a separate visual category from input attributes
        /// but these are more general attributes that can be used in several contexts.

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specify 'autofocus' if you want the control to get the focus when the page loads.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Autofocus")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("autofocus"));
            prop.SetGroupName(wxT("controlattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("autofocus"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Whether autocomplete should be enabled for this control.")),
                           wxVariant(wxT(""), wxTRANSLATE("Autocomplete")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("autocomplete"));
            prop.SetGroupName(wxT("controlattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("on,off"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies whether the control should be disabled.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Disabled")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("disabled"));
            prop.SetGroupName(wxT("controlattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("disabled"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies the identifiers of the forms that the control belongs to.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Form")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("form"));
            prop.SetGroupName(wxT("controlattributesform"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies a name for the control. Radio buttons with the same name will be grouped together.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Control name")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("name"));
            prop.SetGroupName(wxT("controlattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies that the control must be filled in.")),
                           wxVariant(wxT(""), wxTRANSLATE("Required")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("required"));
            prop.SetGroupName(wxT("controlattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("required"),wxT(",")));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Output attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The identifiers of other elements involved in the calculation.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Output for")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("for"));
            prop.SetGroupName(wxT("outputattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The identifiers of any forms the output element belongs to.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Output form")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("form"));
            prop.SetGroupName(wxT("outputattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A name for the output element.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Output name")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("name"));
            prop.SetGroupName(wxT("outputattributes"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Select attributes"));

        {
            // Eventually we will have a more sophisticated editor for the list of values,
            // allowing sub-attributes to be specified for the choices.
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A newline-separated list of values.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("List options")), wxT("stringlist")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("NONE"));
            prop.SetGroupName(wxT("selectattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A number starting from zero indicating the default selection.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("List selection")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("NONE"));
            prop.SetGroupName(wxT("selectattributes"));
            AddDescription(prop);
        }
        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The number of visible options in the list.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("List size")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("size"));
            prop.SetGroupName(wxT("selectattributes"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Meter attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The smallest value that is considered to be high.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Meter high value")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("high"));
            prop.SetGroupName(wxT("meterattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The largest value that is considered to be low.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Meter low value")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("low"));
            prop.SetGroupName(wxT("meterattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The maximum value of the meter. The value can be an integer or floating point number.")),
                           wxVariant(wxT("1"), wxTRANSLATE("Meter max value")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("max"));
            prop.SetGroupName(wxT("meterattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The minimum value of the meter. The value can be an integer or floating point number.")),
                           wxVariant(wxT("0"), wxTRANSLATE("Meter min value")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("min"));
            prop.SetGroupName(wxT("meterattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The optimum value of the meter. The value can be an integer or floating point number.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Meter optimum value")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("optimum"));
            prop.SetGroupName(wxT("meterattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The default value of the meter. The value can be an integer or floating point number.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Meter value")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("value"));
            prop.SetGroupName(wxT("meterattributes"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Progress attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The maximum value of the progress control. The value can be an integer or floating point number.")),
                           wxVariant(wxT("1.0"), wxTRANSLATE("Progress max value")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("max"));
            prop.SetGroupName(wxT("progressattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The default value of the progress control. The value can be an integer or floating point number.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Progress value")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("value"));
            prop.SetGroupName(wxT("progressattributes"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Canvas attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies the width in pixels of the canvas."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Canvas width")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("width"));
            prop.SetGroupName(wxT("canvasattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies the height in pixels of the canvas."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Canvas height")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("height"));
            prop.SetGroupName(wxT("canvasattributes"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Image attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies the URL of an image to use for the submit button or image input field."),
                           wxVariant(wxEmptyString, wxT("Image source")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("src"));
            prop.SetGroupName(wxT("imageattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies the width in pixels of the image to use for the submit button or image input field."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Image width")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("width"));
            prop.SetGroupName(wxT("imageattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Specifies the height in pixels of the image to use for the submit button or image input field."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Image height")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("height"));
            prop.SetGroupName(wxT("imageattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("The image alternative text."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Image alt text")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("alt"));
            prop.SetGroupName(wxT("imageattributes"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Window events"));

        wxArrayString names, descriptions;
        GetWindowEvents(names, descriptions);

        size_t i;
        for (i = 0; i < names.GetCount(); i++)
        {
            wxString name(names[i]);
            wxString descr(descriptions[i]);
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(descr,
                           wxVariant(wxEmptyString, name), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, name);
            prop.SetGroupName(wxT("windowevents"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Keyboard events"));

        wxArrayString names, descriptions;
        GetKeyboardEvents(names, descriptions);

        size_t i;
        for (i = 0; i < names.GetCount(); i++)
        {
            wxString name(names[i]);
            wxString descr(descriptions[i]);
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(descr,
                           wxVariant(wxEmptyString, name), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, name);
            prop.SetGroupName(wxT("keyboardevents"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Mouse events"));

        wxArrayString names, descriptions;
        GetMouseEvents(names, descriptions);

        size_t i;
        for (i = 0; i < names.GetCount(); i++)
        {
            wxString name(names[i]);
            wxString descr(descriptions[i]);
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(descr,
                           wxVariant(wxEmptyString, name), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, name);
            prop.SetGroupName(wxT("mouseevents"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Form events"));

        wxArrayString names, descriptions;
        GetFormEvents(names, descriptions);

        size_t i;
        for (i = 0; i < names.GetCount(); i++)
        {
            wxString name(names[i]);
            wxString descr(descriptions[i]);
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(descr,
                           wxVariant(wxEmptyString, name), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, name);
            prop.SetGroupName(wxT("formevents"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Media events"));

        wxArrayString names, descriptions;
        GetMediaEvents(names, descriptions);

        size_t i;
        for (i = 0; i < names.GetCount(); i++)
        {
            wxString name(names[i]);
            wxString descr(descriptions[i]);
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(descr,
                           wxVariant(wxEmptyString, name), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, name);
            prop.SetGroupName(wxT("mediaevents"));
            AddDescription(prop);
        }
    }

#endif

    {
        wbPropertyCategory category(wxTRANSLATE("Advanced attributes"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A shortcut key to activate or set the focus for an element.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Access key"))),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("accesskey"));
            prop.SetGroupName(wxT("advancedattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies whether the content is editable.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Content editable")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("contenteditable"));
            prop.SetGroupName(wxT("advancedattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("true,false"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies a context menu for the element.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Context menu")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("contextmenu"));
            prop.SetGroupName(wxT("advancedattributes"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies the text direction.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Text direction")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("dir"));
            prop.SetGroupName(wxT("advancedattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("ltr,rtl,auto"),wxT(",")));
            prop.SetMinHTMLVersion(4);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies whether the element is draggable.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Draggable")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("draggable"));
            prop.SetGroupName(wxT("advancedattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("true,false"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies whether the element is hidden.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Hidden")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("hidden"));
            prop.SetGroupName(wxT("advancedattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("true,false"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies whether the editable element can have its spelling checked.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Spellcheck")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("spellcheck"));
            prop.SetGroupName(wxT("advancedattributes"));
            prop.SetChoices(DataUtilities::StringToArray(wxT("true,false"),wxT(",")));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies the tab order of the element.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Tab index")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("tabindex"));
            prop.SetGroupName(wxT("advancedattributes"));
            AddDescription(prop);
        }
    }

    {
        // http://www.idpf.org/accessibility/guidelines/content/tts/speech.php
        wbPropertyCategory category(wxTRANSLATE("Speech Properties"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Provides an alternative pronunciation, equivalent to the SSML 'sub' element.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Alias")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT(""));
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("An SSML phonetic alphabet that defines how the phoneme tag is interpreted.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Alphabet")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("ssml:alphabet"));
            wxArrayString choices;
            choices.Add(wxT("x-sampa"));
            choices.Add(wxT("ipa"));
            prop.SetChoices(choices);
            prop.SetGroupName(wxT("speechattributes"));
            prop.SetCodeGenerator(new wxRichTextPhonemePropertyCodeGenerator);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Inserts text after the element."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Content after")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT(""));
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(_("Inserts text before the element."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Content before")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT(""));
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Provides the ability to uniquely identify elements with an aural sound. For example, \"url('audio/bong.mp3')\"."))
                  + wxT(" ") + _("The value consists of either one item or two space-separated items; supply an extra value 'null' to avoid repetition of the value after the element."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Cue")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT("-epub-cue"));
            prop.SetGroupName(wxT("speechproperties"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("The amount of pause in milliseconds that occurs before and after the element that it is applied to. For example, \"50ms\" (50ms before and after) or \"50ms 0ms\" (50ms before and no pause after).")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Pause")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT("-epub-pause"));
            prop.SetGroupName(wxT("speechproperties"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A phonetic definition for pronouncing the contained content.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Phoneme")), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT("ssml:ph"));
            prop.SetGroupName(wxT("speechattributes"));
            prop.SetCodeGenerator(new wxRichTextPhonemePropertyCodeGenerator);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Controls the pause that occurs between any aural cues and the rendering of the associated element. For example, \"25ms 0ms\".")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Rest")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT("-epub-rest"));
            prop.SetGroupName(wxT("speechproperties"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Provides control over how the content is pronounced, using SSML syntax. You can use 'Say as format' and 'Say as detail' with this property. \n\
Values include number, characters, digits, fraction, unit, date, time, telephone, address, vxml:boolean, vxml:date, vxml:currency, vxml:phone.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Say as")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT(""));
            wxArrayString choices(DataUtilities::StringToArray(wxT("number, cardinal, ordinal, characters, spell-out, digits, fraction, unit, date, time, telephone, address, vxml:boolean, vxml:date, vxml:currency, vxml:phone"), wxT(",")));
            prop.SetChoices(choices);
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("When used with 'Say as', provides control over how the content is pronounced, using SSML syntax.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Say as detail")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT(""));
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("When used with 'Say as', provides control over how the content is pronounced, using SSML syntax.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Say as format")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT(""));
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Marks the contained content as a sentence. SSML only.")),
                           wxVariant(false, wxTRANSLATE("Sentence")), wxT("")),
                wxRichTextHTMLPropertyDescription::Kind_XMLAttribute, wxT(""));
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Provides control over how the content is pronounced. Values include literal-punctuation, no-punctuation, digits, spell-out.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Speak as")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT("-epub-speak-as"));
            wxArrayString choices;
            choices.Add(wxT("spell-out"));
            choices.Add(wxT("literal-punctuation"));
            choices.Add(wxT("no-punctuation"));
            choices.Add(wxT("digits"));
            prop.SetChoices(choices);
            prop.SetGroupName(wxT("speechproperties"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Plays a vocal gesture, where supported.")) + wxT(" ") + _("Currently gestures are only supported by the CereProc text-to-speech engine."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Vocal gesture")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT(""));
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999); // TODO: does this stop it being output in Epub 3?
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Manipulates the strength of emphasis, using a combination of pitch and timing changes, loudness and other acoustic features. Not available in Epub 3.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Voice emphasis")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT("voice-stress"));
            wxArrayString choices;
            choices.Add(wxT("normal"));
            choices.Add(wxT("none"));
            choices.Add(wxT("reduced"));
            choices.Add(wxT("moderate"));
            choices.Add(wxT("strong"));
            prop.SetChoices(choices);
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999); // TODO: does this stop it being output in Epub 3?
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Applies an emotion to the voice, where supported.")) + wxT(" ") + _("The value is specific to the current speech engine and voice."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Voice emotion")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT(""));
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999); // TODO: does this stop it being output in Epub 3?
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Provides control over the gender and type of voice used for TTS playback. For example, \"young female 1\"."))
                                   + wxT(" ") + _("Enter specific voice names within single quotes, for example 'eSpeak-EN'."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Voice family")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT("-epub-voice-family"));
            prop.SetGroupName(wxT("speechproperties"));
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies the baseline pitch of the generated speech output. Specify a keyword from x-low, low, medium, high, x-high. Not available in Epub 3.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Voice pitch")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT("voice-pitch"));
            wxArrayString choices;
            choices.Add(wxT("x-low"));
            choices.Add(wxT("low"));
            choices.Add(wxT("medium"));
            choices.Add(wxT("high"));
            choices.Add(wxT("x-high"));
            choices.Add(wxT("default"));
            prop.SetChoices(choices);
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999); // TODO: does this stop it being output in Epub 3?
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A set of targets at time positions in the speech output, conforming to the SSML definition of pitch contour in the prosody element. Each target is a pair (time position,pitch). Example: (0%,+20Hz) (10%,+30%) (40%,+10Hz)")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Voice pitch contour")), wxT("pitchcontour")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT(""));
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999); // TODO: does this stop it being output in Epub 3?
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Manipulates the rate of generated synthetic speech in terms of words per minute. Specify a keyword from normal, x-slow, slow, medium, fast, x-fast, or a percentage. Not available in Epub 3.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Voice rate")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT("voice-rate"));
            wxArrayString choices;
            choices.Add(wxT("normal"));
            choices.Add(wxT("x-slow"));
            choices.Add(wxT("slow"));
            choices.Add(wxT("medium"));
            choices.Add(wxT("fast"));
            choices.Add(wxT("x-fast"));
            prop.SetChoices(choices);
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999); // TODO: does this stop it being output in Epub 3?
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Specifies a variation on the current voice.")) + wxT(" ") + _("The value is specific to the current speech engine and voice."),
                           wxVariant(wxEmptyString, wxTRANSLATE("Voice variant")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT(""));
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999); // TODO: does this stop it being output in Epub 3?
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Allows authors to control the amplitude of the audio waveform generated by the speech synthesiser. Specify a keyword from normal, silent, x-soft, soft, medium, loud, x-loud. Not available in Epub 3.")),
                           wxVariant(wxEmptyString, wxTRANSLATE("Voice volume")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT("voice-volume"));
            wxArrayString choices;
            choices.Add(wxT("normal"));
            choices.Add(wxT("silent"));
            choices.Add(wxT("x-soft"));
            choices.Add(wxT("soft"));
            choices.Add(wxT("medium"));
            choices.Add(wxT("loud"));
            choices.Add(wxT("x-loud"));
            prop.SetChoices(choices);
            prop.SetGroupName(wxT("speechproperties"));
            prop.SetMinHTMLVersion(999); // TODO: does this stop it being output in Epub 3?
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Other Properties"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Controls whether a page break should occur inside a container.")),
                    wxVariant(wxEmptyString, wxTRANSLATE("Page break inside")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT("page-break-inside"));
            wxArrayString choices;
            choices.Add(wxT("auto"));
            choices.Add(wxT("avoid"));
            choices.Add(wxT("initial"));
            choices.Add(wxT("inherit"));
            prop.SetChoices(choices);
            prop.SetGroupName(wxT("importantproperties"));
            prop.SetMinHTMLVersion(4);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Controls the spacing between letters.")),
                    wxVariant(wxEmptyString, wxTRANSLATE("Letter spacing")), wxT("editablechoice")),
                wxRichTextHTMLPropertyDescription::Kind_CSSProperty, wxT("letter-spacing"));
            wxArrayString choices;
            choices.Add(wxT("normal"));
            choices.Add(wxT("initial"));
            choices.Add(wxT("inherit"));
            prop.SetChoices(choices);
            prop.SetGroupName(wxT("importantproperties"));
            prop.SetMinHTMLVersion(4);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Custom CSS properties will be written to the 'style' attribute.")),
                    wxVariant(wxEmptyString, wxTRANSLATE("Custom properties")), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_CSSCustomProperties);
            prop.SetGroupName(wxT("importantproperties"));
            AddDescription(prop);
        }
    }

    {
        wbPropertyCategory category(wxTRANSLATE("Metadata"));

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("A description.")),
                    wxVariant(wxEmptyString, wxTRANSLATE("Description")), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_Other);
            prop.SetGroupName(wxT("metadata"));
            prop.SetMinHTMLVersion(4);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("An author name.")),
                    wxVariant(wxEmptyString, wxTRANSLATE("Author")), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_Other);
            prop.SetGroupName(wxT("metadata"));
            prop.SetMinHTMLVersion(4);
            AddDescription(prop);
        }

        {
            wxRichTextHTMLPropertyDescription prop(
                wbProperty(wxString(_("Comma-separated keywords.")),
                    wxVariant(wxEmptyString, wxTRANSLATE("Keywords")), wxT("multiline")),
                wxRichTextHTMLPropertyDescription::Kind_Other);
            prop.SetGroupName(wxT("metadata"));
            prop.SetMinHTMLVersion(4);
            AddDescription(prop);
        }
    }
}

void wxRichTextHTMLPropertyDescriptionRegistry::Copy(const wxRichTextHTMLPropertyDescriptionRegistry& reg)
{
    m_descriptions = reg.m_descriptions;
}

// Add a description
void wxRichTextHTMLPropertyDescriptionRegistry::AddDescription(const wxRichTextHTMLPropertyDescription& descr1)
{
    wxRichTextHTMLPropertyDescription descr(descr1);
#ifdef __WXDEBUG__
    int idx = Find(descr.GetName());
    wxASSERT(idx == -1);
#endif
    wxString descriptionText = descr.GetPropertyDetails().GetDescription();
    if (!descr.GetHTMLName().IsEmpty())
    {
        wxString label;
        if (descr.IsCSSProperty())
            label = wxT("CSS name:");
        else
            label = wxT("HTML attribute:");
        descriptionText << wxT(" ") << label << wxT(" ") << descr.GetHTMLName();
        descr.SetDescription(descriptionText);
    }
    m_descriptions.Add(descr);
}


int wxRichTextHTMLPropertyDescriptionRegistry::Find(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (GetDescription(i).GetName() == name)
            return i;
    }
    return -1;
}

wxRichTextHTMLPropertyDescription* wxRichTextHTMLPropertyDescriptionRegistry::FindDescriptionByName(const wxString& name) const
{
    int idx = Find(name);
    if (idx != -1)
        return & m_descriptions[idx];
    else
        return NULL;
}

// Populates a wbProperties object with all the relevant properties, ready to be edited
// by the user.
// editorProperties is the properties object that can be directly applied to a property editor,
//     consisting of the merged property definitions and any actual values we may have for these.
// sourceProperties is the array of properties that we already have; which may be empty.
// validKinds is a bit list of kinds.
bool wxRichTextHTMLPropertyDescriptionRegistry::PopulateProperties(wbProperties& editorProperties, const wxRichTextProperties& sourceProperties,
    int validKinds, const wxArrayString& propertyGroups)
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        const wxRichTextHTMLPropertyDescription& descr = GetDescription(i);
        if ((validKinds & descr.GetKind()) != 0 && MatchesGroup(propertyGroups, descr.GetGroupName()))
        {
            wbProperty* prop1 = new wbProperty(descr.GetPropertyDetails());
            int idx = sourceProperties.Find(descr.GetName());
            if (idx != wxNOT_FOUND)
            {
                wxVariant prop2 = sourceProperties.GetProperties()[idx];
                prop1->GetVariant() = prop2;
            }

            editorProperties.AddProperty(prop1);
        }
    }

    // May invoke application-specific code to fill in project-dependent choices
    ProvideEditorDetails(editorProperties, sourceProperties);

    return true;
}

// Applies the values from editorProperties to destProperties, removing any that have the default
// value.
bool wxRichTextHTMLPropertyDescriptionRegistry::ApplyProperties(const wbProperties& editorProperties, wxRichTextProperties& destProperties)
{
    wxArrayString required = GetRequiredAttributes(destProperties);

    int i;
    for (i = 0; i < (int) editorProperties.GetCount(); i++)
    {
        wbProperty* prop = editorProperties.GetProperty(i);

        wxRichTextHTMLPropertyDescription* descr = FindDescriptionByName(prop->GetName());
        if (descr)
        {
#if 0
            // If it's the default, remove the property
            // NO, this causes problems when examining properties.
            if (prop->GetVariant() == descr->GetVariant())
            {
                destProperties.Remove(descr->GetName());
            }
            else
#endif
            // If it's empty, remove the property
            if ((prop->GetVariant().GetType() == wxT("string"))
                && prop->GetVariant().GetString().IsEmpty() && (required.Index(descr->GetName()) == wxNOT_FOUND))
            {
                destProperties.Remove(descr->GetName());
            }
            else
            {
                wxVariant* var = destProperties.FindOrCreateProperty(descr->GetName());
                (*var) = prop->GetVariant();
            }
        }
    }

    return true;
}

// Override to add choices to properties for a particular tag, e.g. resources for input image.
bool wxRichTextHTMLPropertyDescriptionRegistry::ProvideEditorDetails(wbProperties& WXUNUSED(editorProperties), const wxRichTextProperties& WXUNUSED(sourceProperties))
{
    return false;
}

// Override to provide on-the-fly choices after edits have been made.
bool wxRichTextHTMLPropertyDescriptionRegistry::ProvidePropertyChoices(wbProperties& editorProperties, const wxRichTextProperties& sourceProperties, const wxString& name, wxArrayString& choices)
{
    return false;
}

// Override to provide a bitmap for the given resource, at the given size
wxBitmap wxRichTextHTMLPropertyDescriptionRegistry::ProvideBitmapForResource(const wxString& WXUNUSED(resourceName), const wxSize& WXUNUSED(sz))
{
    // Provide a default bitmap if no application-specific override.
    return wxBitmap(defaultinputimage_xpm);
}

// Override to provide an array of 'required' attributes that must be written even if empty
wxArrayString wxRichTextHTMLPropertyDescriptionRegistry::GetRequiredAttributes(const wxRichTextProperties& properties)
{
    wxArrayString arr;

    // Which attributes are required depends dynamically on other attributes.
    wxString tag = properties.GetPropertyString(wxT("ActualTag"));
    if (tag == wxT("input"))
    {
        wxString inputType = properties.GetPropertyString(wxT("Input type"));
        if (inputType == wxT("image"))
            arr.Add(wxT("Image alt text"));
    }
    return arr;
}

// Can we edit this property with a detailed editor?
bool wxRichTextHTMLPropertyDescriptionRegistry::CanEditPropertyDetails(wxRichTextHTMLPropertyData& properties, wbProperty* prop)
{
    return properties.wxPropertyEditorData::CanEditPropertyDetails(prop);
}

// Edit property details
bool wxRichTextHTMLPropertyDescriptionRegistry::EditPropertyDetails(wxRichTextHTMLPropertyData& properties, wxWindow* parentWindow, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue)
{
    return properties.wxPropertyEditorData::EditPropertyDetails(parentWindow, prop, oldValue, newValue);
}

// Does this property group name match the group names? Can use wildcards in the group properties array.
bool wxRichTextHTMLPropertyDescriptionRegistry::MatchesGroup(const wxArrayString& groupNames, const wxString& groupName)
{
    if (groupNames.GetCount() == 0)
        return true;

    size_t i;
    for (i = 0; i < groupNames.GetCount(); i ++)
    {
        wxString n(groupNames[i]);
        if (groupName.Matches(n))
            return true;
    }
    return false;
}


// See:
// http://www.idpf.org/accessibility/guidelines/content/xhtml/sections.php
// http://www.idpf.org/epub/vocab/structure/

// Section epub types
wxArrayString wxRichTextHTMLPropertyDescriptionRegistry::GetSectionEpubTypes()
{
    wxArrayString epubTypes;
    epubTypes.Add(wxT("acknowledgments"));
    epubTypes.Add(wxT("afterword"));
    epubTypes.Add(wxT("appendix"));
    epubTypes.Add(wxT("backmatter"));
    epubTypes.Add(wxT("bilbliography"));
    epubTypes.Add(wxT("bodymatter"));
    epubTypes.Add(wxT("chapter"));
    epubTypes.Add(wxT("colophon"));
    epubTypes.Add(wxT("conclusion"));
    epubTypes.Add(wxT("contributors"));
    epubTypes.Add(wxT("copyright-page"));
    epubTypes.Add(wxT("cover"));
    epubTypes.Add(wxT("dedication"));
    epubTypes.Add(wxT("division"));
    epubTypes.Add(wxT("epigraph"));
    epubTypes.Add(wxT("epilogue"));
    epubTypes.Add(wxT("errata"));
    epubTypes.Add(wxT("footnotes"));
    epubTypes.Add(wxT("foreword"));
    epubTypes.Add(wxT("frontmatter"));
    epubTypes.Add(wxT("glossary"));
    epubTypes.Add(wxT("halftitlepage"));
    epubTypes.Add(wxT("imprimatur"));
    epubTypes.Add(wxT("imprint"));
    epubTypes.Add(wxT("index"));
    epubTypes.Add(wxT("introduction"));
    epubTypes.Add(wxT("landmarks"));
    epubTypes.Add(wxT("loa"));
    epubTypes.Add(wxT("loi"));
    epubTypes.Add(wxT("lot"));
    epubTypes.Add(wxT("lov"));
    epubTypes.Add(wxT("notice"));
    epubTypes.Add(wxT("other-credits"));
    epubTypes.Add(wxT("part"));
    epubTypes.Add(wxT("preamble"));
    epubTypes.Add(wxT("preface"));
    epubTypes.Add(wxT("prologue"));
    epubTypes.Add(wxT("rearnotes"));
    epubTypes.Add(wxT("revision-history"));
    epubTypes.Add(wxT("subchapter"));
    epubTypes.Add(wxT("titlepage"));
    epubTypes.Add(wxT("toc"));
    epubTypes.Add(wxT("volume"));
    epubTypes.Add(wxT("warning"));

    return epubTypes;
}

// Reference epub types
wxArrayString wxRichTextHTMLPropertyDescriptionRegistry::GetReferenceEpubTypes()
{
    wxArrayString epubTypes;
    epubTypes.Add(wxT("noteref"));
    epubTypes.Add(wxT("annoref"));
    return epubTypes;
}

// Note epub types
wxArrayString wxRichTextHTMLPropertyDescriptionRegistry::GetNoteEpubTypes()
{
    wxArrayString epubTypes;
    epubTypes.Add(wxT("annotation"));
    epubTypes.Add(wxT("note"));
    epubTypes.Add(wxT("footnote"));
    epubTypes.Add(wxT("rearnote"));
    return epubTypes;
}

// Other epub types
wxArrayString wxRichTextHTMLPropertyDescriptionRegistry::GetOtherEpubTypes()
{
    wxArrayString epubTypes;
    epubTypes.Add(wxT("glossterm"));
    epubTypes.Add(wxT("glossdef"));
    epubTypes.Add(wxT("biblioentry"));
    epubTypes.Add(wxT("help"));
    epubTypes.Add(wxT("marginalia"));
    epubTypes.Add(wxT("sidebar"));
    epubTypes.Add(wxT("halftitle"));
    epubTypes.Add(wxT("fulltitle"));
    epubTypes.Add(wxT("covertitle"));
    epubTypes.Add(wxT("title"));
    epubTypes.Add(wxT("subtitle"));
    epubTypes.Add(wxT("heading-label"));
    epubTypes.Add(wxT("heading-number"));
    epubTypes.Add(wxT("assessment"));
    epubTypes.Add(wxT("learning-objective"));
    epubTypes.Add(wxT("learning-resource"));
    epubTypes.Add(wxT("outcome"));
    epubTypes.Add(wxT("practice"));
    epubTypes.Add(wxT("practices"));
    epubTypes.Add(wxT("qna"));
    epubTypes.Add(wxT("standard"));
    epubTypes.Add(wxT("keyword"));
    epubTypes.Add(wxT("topic-sentence"));
    epubTypes.Add(wxT("concluding-sentence"));
    epubTypes.Add(wxT("pagebreak"));
    epubTypes.Add(wxT("page-list"));
    epubTypes.Add(wxT("table"));
    epubTypes.Add(wxT("table-row"));
    epubTypes.Add(wxT("table-cell"));
    epubTypes.Add(wxT("list"));
    epubTypes.Add(wxT("list-item"));
    epubTypes.Add(wxT("figure"));
    return epubTypes;
}

// All epub types
wxArrayString wxRichTextHTMLPropertyDescriptionRegistry::GetAllEpubTypes()
{
    wxArrayString epubTypes;
    DataUtilities::MergeArrays(epubTypes, GetSectionEpubTypes());
    DataUtilities::MergeArrays(epubTypes, GetReferenceEpubTypes());
    DataUtilities::MergeArrays(epubTypes, GetNoteEpubTypes());
    DataUtilities::MergeArrays(epubTypes, GetOtherEpubTypes());

    epubTypes.Sort();
    return epubTypes;
}

#define EventDescr(a,b) names.Add(a); descr.Add(b)

// Window event names and their descriptions
void wxRichTextHTMLPropertyDescriptionRegistry::GetWindowEvents(wxArrayString& names, wxArrayString& descr)
{
    EventDescr(wxT("onafterprint"),_("Run after the document is printed."));
    EventDescr(wxT("onbeforeprint"),_("Run before the document is printed."));
    EventDescr(wxT("onbeforeunload"),_("Run before the browser window is closed."));
    EventDescr(wxT("onerror"),_("Run when an error occurs."));
    EventDescr(wxT("onhaschange"),_("Run when the document has changed."));
    EventDescr(wxT("onload"),_("Run after the page has finished loading."));
    EventDescr(wxT("onmessage"),_("Run when a message has been received."));
    EventDescr(wxT("onoffline"),_("Run after the system goes offline."));
    EventDescr(wxT("ononline"),_("Run after the system goes online."));
    EventDescr(wxT("onpagehide"),_("Run when the page is hidden."));
    EventDescr(wxT("onpageshow"),_("Run after the page is shown."));
    EventDescr(wxT("onpopstate"),_("Run when the window history changes."));
    EventDescr(wxT("onredo"),_("Run after a redo operation."));
    EventDescr(wxT("onresize"),_("Run after the browser window is resized."));
    EventDescr(wxT("onstorage"),_("Run after a Web Storage area is updated."));
    EventDescr(wxT("onundo"),_("Run after an undo operation."));
    EventDescr(wxT("onunload"),_("Run after the browser window is closed."));
}

// Form event names and their descriptions
void wxRichTextHTMLPropertyDescriptionRegistry::GetFormEvents(wxArrayString& names, wxArrayString& descr)
{
    EventDescr(wxT("onblur"),_("Run when the element loses focus."));
    EventDescr(wxT("onchange"),_("Run when the value of the element has been changed."));
    EventDescr(wxT("oncontextmenu"),_("Run when a context menu has been requested."));
    EventDescr(wxT("onfocus"),_("Run when the element receives focus."));
    EventDescr(wxT("onformchange"),_("Run when the form has changed."));
    EventDescr(wxT("onforminput"),_("Run when the form receives input."));
    EventDescr(wxT("oninput"),_("Run when the element receives input."));
    EventDescr(wxT("oninvalid"),_("Run when an element is invalid."));
    EventDescr(wxT("onselect"),_("Run when text has been selected in this element."));
    EventDescr(wxT("onsubmit"),_("Run when a form is submitted."));
}

// Keyboard event names and their descriptions
void wxRichTextHTMLPropertyDescriptionRegistry::GetKeyboardEvents(wxArrayString& names, wxArrayString& descr)
{
    EventDescr(wxT("onkeydown"),_("Run when the user is pressing a key."));
    EventDescr(wxT("onkeypress"),_("Run when the user has pressed a key."));
    EventDescr(wxT("onkeyup"),_("Run when the user releases a key."));
}

// Mouse event names and their descriptions
void wxRichTextHTMLPropertyDescriptionRegistry::GetMouseEvents(wxArrayString& names, wxArrayString& descr)
{
    EventDescr(wxT("onclick"),_("Run when a mouse button is clicked."));
    EventDescr(wxT("ondblclick"),_("Run when a mouse button is double-clicked."));
    EventDescr(wxT("ondrag"),_("Run when an element is dragged."));
    EventDescr(wxT("ondragend"),_("Run at the end of a drag operation."));
    EventDescr(wxT("ondragenter"),_("Run when an element has been dragged to a valid drop target."));
    EventDescr(wxT("ondragleave"),_("Run when an element has left a drop target."));
    EventDescr(wxT("ondragover"),_("Run when an element is being dragged over a valid drop target."));
    EventDescr(wxT("ondragstart"),_("Run when a drag operation has started."));
    EventDescr(wxT("ondrop"),_("Run after an element has been dropped."));
    EventDescr(wxT("onmousedown"),_("Run when a mouse button is pressed."));
    EventDescr(wxT("onmousemove"),_("Run when the mouse moves over an element."));
    EventDescr(wxT("onmouseout"),_("Run when the mouse out of an element."));
    EventDescr(wxT("onmouseover"),_("Run when the mouse moves over an element."));
    EventDescr(wxT("onmouseup"),_("Run when a mouse button is released."));
    EventDescr(wxT("onmousewheel"),_("Run when the mouse wheel is being rotated."));
    EventDescr(wxT("onscroll"),_("Run when the element's scrollbar is being moved."));
}

// Media event names and their descriptions
void wxRichTextHTMLPropertyDescriptionRegistry::GetMediaEvents(wxArrayString& names, wxArrayString& descr)
{
    EventDescr(wxT("onabort"),_("Run on abort."));
    EventDescr(wxT("oncanplay"),_("Run when the media is ready to start playing."));
    EventDescr(wxT("oncanplaythrough"),_("Run when the media can be played fully without buffering."));
    EventDescr(wxT("ondurationchange"),_("Run when the length of the media changes."));
    EventDescr(wxT("onemptied"),_("Run when the media becomes unavailable."));
    EventDescr(wxT("onended"),_("Run when the media has finished playing."));
    //EventDescr(wxT("onerror"),_("Run when a load error occurs.")); // Already defined window events
    EventDescr(wxT("onloadeddata"),_("Run when the data has been loaded."));
    EventDescr(wxT("onloadedmetadata"),_("Run when the metadata has been loaded."));
    EventDescr(wxT("onloadstart"),_("Run before the media has started loading."));
    EventDescr(wxT("onpause"),_("Run when the media has been paused."));
    EventDescr(wxT("onplay"),_("Run when the media is ready to start playing."));
    EventDescr(wxT("onplaying"),_("Run when the media has started playing."));
    EventDescr(wxT("onprogress"),_("Run when the media is loading."));
    EventDescr(wxT("onratechange"),_("Run when the playback rate changes."));
    EventDescr(wxT("onreadystatechange"),_("Run when the ready state changes."));
    EventDescr(wxT("onseeked"),_("Run when seeking has ended."));
    EventDescr(wxT("onseeking"),_("Run when seeking is active."));
    EventDescr(wxT("onstalled"),_("Run when the media cannot be loaded."));
    EventDescr(wxT("onsuspend"),_("Run when media loading has been suspended."));
    EventDescr(wxT("ontimeupdate"),_("Run when the playing position has changed."));
    EventDescr(wxT("onvolumechange"),_("Run when the volume has changed."));
    EventDescr(wxT("onwaiting"),_("Run when buffering."));
}

// wxRichTextHTMLTagDescription

WX_DEFINE_OBJARRAY(wxRichTextHTMLTagDescriptionArray)

void wxRichTextHTMLTagDescription::Init()
{
    m_displayMode = wxRichTextFieldTypeSpecialObject::DisplayMode_Auto;
    //m_displayMode = TagDisplay_TagOnly;
    m_parseProperties = 0;
    m_minHTMLVersion = 5;
    m_minRelaxedHTMLVersion = -1;
    m_ignoreIfTagEmpty = false;
    m_allowedInSpan = true;
    m_hasParagraphAttributes = true;
    m_inheritParentAlignment = false;
    m_internalOnly = false;
    m_needsEndTag = true;
    m_selfClosing = false;
    m_whitespaceAfter = false;
    m_extraPropertyPages = 0;
    m_template = wxT("element");
    m_customisation = NULL;
}

wxRichTextHTMLTagDescription::~wxRichTextHTMLTagDescription()
{
    delete m_customisation;
}

void wxRichTextHTMLTagDescription::Copy(const wxRichTextHTMLTagDescription& descr)
{
    m_htmlName = descr.m_htmlName;
    m_fallbackTag = descr.m_fallbackTag;
    m_displayName = descr.m_displayName;
    m_description = descr.m_description;
    m_applicableProperties = descr.m_applicableProperties;
    m_inapplicableProperties = descr.m_inapplicableProperties;
    m_propertyGroups = descr.m_propertyGroups;
    m_whitespaceAfter = descr.m_whitespaceAfter;
    
    m_tagAttributes = descr.m_tagAttributes;
    m_displayMode = descr.m_displayMode;
    m_parseProperties = descr.m_parseProperties;
    m_minHTMLVersion = descr.m_minHTMLVersion;
    m_minRelaxedHTMLVersion = descr.m_minRelaxedHTMLVersion;
    m_ignoreIfTagEmpty = descr.m_ignoreIfTagEmpty;
    m_internalOnly = descr.m_internalOnly;
    m_allowedInSpan = descr.m_allowedInSpan;
    m_hasParagraphAttributes = descr.m_hasParagraphAttributes;
    m_needsEndTag = descr.m_needsEndTag;
    m_selfClosing = descr.m_selfClosing;
    m_extraPropertyPages = descr.m_extraPropertyPages;

    m_template = descr.m_template;

    if (m_customisation)
    {
        m_customisation = NULL;
        delete m_customisation;
    }
    if (descr.m_customisation)
        m_customisation = descr.m_customisation->Clone();
}

bool wxRichTextHTMLTagDescription::operator==(const wxRichTextHTMLTagDescription& descr) const
{
    return (
        m_htmlName == descr.m_htmlName &&
        m_fallbackTag == descr.m_fallbackTag &&
        m_displayName == descr.m_displayName &&
        m_description == descr.m_description &&
        m_applicableProperties == descr.m_applicableProperties &&
        m_inapplicableProperties == descr.m_inapplicableProperties &&
        m_propertyGroups == descr.m_propertyGroups &&
        m_tagAttributes == descr.m_tagAttributes &&
        m_displayMode == descr.m_displayMode &&
        m_parseProperties == descr.m_parseProperties &&
        //m_minEpubVersion == descr.m_minEpubVersion &&
        m_minHTMLVersion == descr.m_minHTMLVersion &&
        m_minRelaxedHTMLVersion == descr.m_minRelaxedHTMLVersion &&
        m_ignoreIfTagEmpty == descr.m_ignoreIfTagEmpty &&
        m_internalOnly == descr.m_internalOnly &&
        m_allowedInSpan == descr.m_allowedInSpan &&
        m_hasParagraphAttributes == descr.m_hasParagraphAttributes &&
        m_needsEndTag == descr.m_needsEndTag &&
        m_selfClosing == descr.m_selfClosing &&
        m_whitespaceAfter == descr.m_whitespaceAfter &&
        m_extraPropertyPages == descr.m_extraPropertyPages &&
        m_template == descr.m_template
        );
}

// Formats a label according to the display mode and available properties
wxString wxRichTextHTMLTagDescription::GetDisplayLabel(const wxString& tagName, int displayMode, const wxRichTextProperties& properties)
{
    if (displayMode != wxRichTextFieldTypeSpecialObject::DisplayMode_NameAndValue && displayMode != wxRichTextFieldTypeSpecialObject::DisplayMode_Value)
    //if (displayMode == TagDisplay_TagOnly)
        return tagName;
    else
    {
        wxString label;
        if (displayMode == wxRichTextFieldTypeSpecialObject::DisplayMode_NameAndValue)
            label << tagName;

        wxString values;

        wxRichTextHTMLPropertyDescriptionRegistry* reg = wxRichTextHTMLPropertyDescriptionRegistry::Get();
        if (reg)
        {
            int count = 0;
            size_t i;
            for (i = 0; i < properties.GetCount(); i++)
            {
                wxString value = properties[i].MakeString();
                if (properties[i].GetType() == wxT("bool"))
                {
                    if (properties[i].GetBool())
                        value = wxT("yes");
                    else
                        value = wxEmptyString;
                }

                if (!value.IsEmpty())
                {
                    int idx = reg->Find(properties[i].GetName());
                    if (idx != wxNOT_FOUND)
                    {
                        if (count > 0)
                            values += wxT("; ");
                        values += properties[i].GetName().Lower();
                        values += wxT("=");
                        values += value;

                        count ++;
                    }
                }
            }
        }

        if (!label.IsEmpty() && !values.IsEmpty())
            label = label + wxT(" | ") + values;
        else if (!values.IsEmpty())
            label = values;
        return label;
    }
}

// Is there is a specific property editor for this tag?
bool wxRichTextHTMLTagDescription::HasSpecialEditor() const
{
    if (m_customisation)
        return m_customisation->HasSpecialEditor();
    else
        return false;
}

// Is there is a specific property editor for this tag?
bool wxRichTextHTMLTagDescription::ShowSpecialEditor(wxRichTextHTMLElementTemplate* templ, wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (m_customisation)
        return m_customisation->ShowSpecialEditor(templ, ctrl, obj, sel, richTextObj);
    else
        return false;
}

// wxRichTextHTMLTagDescriptionRegistry

wxRichTextHTMLTagDescriptionRegistry* wxRichTextHTMLTagDescriptionRegistry::sm_registry = NULL;

wxRichTextHTMLTagDescriptionRegistry::~wxRichTextHTMLTagDescriptionRegistry()
{
    sm_registry = NULL;
}

// Initialize
void wxRichTextHTMLTagDescriptionRegistry::Init()
{
    m_modified = false;
    sm_registry = this;
}

// Populate standard tags
void wxRichTextHTMLTagDescriptionRegistry::PopulateStandardTags()
{
    wxRichTextAttr attr = wxRichTextHTMLElementTemplate::GetStandardTagAttributes();

    wxArrayString commonPropertyGroups(DataUtilities::StringToArray(wxRICHTEXT_ALL_PROPERTY_GROUPS, wxT(",")));

    {
        wxRichTextHTMLTagDescription tag(wxT("span"), wxT("span"), _("Sets properties for a range of content within a paragraph."));
        tag.SetTagAttributes(attr);
        tag.SetPropertyGroups(commonPropertyGroups);
        tag.SetMinHTMLVersion(4);
        tag.SetHasParagraphAttributes(false);
        AddDescription(tag);
    }

    {
        wxRichTextAttr speechAttr(wxRichTextHTMLElementTemplate::GetStandardTagAttributes());
        speechAttr.SetBackgroundColour(wxColour(204, 230, 255));

        wxRichTextHTMLTagDescription tag(wxT("speech"), wxT("speech"), wxString(_("Sets properties for a range of content within a paragraph.")) + wxT(" ") + _("An alias for span, but denoting speech markup."));
        tag.SetTagAttributes(speechAttr);
        tag.SetPropertyGroups(commonPropertyGroups);
        tag.SetMinHTMLVersion(4);
        tag.SetHasParagraphAttributes(false);
        AddDescription(tag);
    }

    {
        wxRichTextAttr speechAttr(wxRichTextHTMLElementTemplate::GetStandardTagAttributes());
        speechAttr.SetBackgroundColour(wxColour(204, 230, 255));

        wxRichTextHTMLTagDescription tag(wxT("pause"), wxT("pause"), wxString(_("Sets properties for a pause in speech.")) + wxT(" ") + _("An alias for span, but denoting speech markup."));
        tag.SetTagAttributes(speechAttr);
        tag.SetPropertyGroups(commonPropertyGroups);
        tag.SetMinHTMLVersion(4);
        tag.SetHasParagraphAttributes(false);
        tag.SetNeedsEndTag(false);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("div"), wxT("div"), _("Sets properties for a potentially large block of content."));
        tag.SetTagAttributes(attr);
        tag.SetParseProperties(wxRichTextHTMLTagDescription::TagParse_OutsidePara);
        tag.SetAllowedInSpan(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        tag.SetMinHTMLVersion(4);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("iframe"), wxT("iframe"), _("Embeds a document inside the page."));
        tag.SetTagAttributes(attr);
        tag.SetParseProperties(wxRichTextHTMLTagDescription::TagParse_OutsidePara);
        tag.SetAllowedInSpan(false);
        tag.SetExtraPropertyPages(wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS|wxRICHTEXT_FORMAT_BORDERS|wxRICHTEXT_FORMAT_BACKGROUND);

        wxArrayString propertyGroups(commonPropertyGroups);
        propertyGroups.Add(wxT("iframeattributes"));

        tag.SetPropertyGroups(propertyGroups);
        tag.SetMinHTMLVersion(5);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("aside"), wxT("aside"), _("An aside is used for content that is not in the normal flow of the document."));
        tag.SetTagAttributes(attr);
        tag.SetParseProperties(wxRichTextHTMLTagDescription::TagParse_OutsidePara);
        tag.SetMinHTMLVersion(5);
        tag.SetFallbackTag(wxT("div"));
        tag.SetAllowedInSpan(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("nav"), wxT("nav"), _("Indicates a set of navigational links."));
        tag.SetTagAttributes(attr);
        tag.SetParseProperties(wxRichTextHTMLTagDescription::TagParse_OutsidePara);
        tag.SetMinHTMLVersion(5);
        tag.SetFallbackTag(wxT("div"));
        tag.SetAllowedInSpan(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("section"), wxT("section"), _("Sets properties for a section of content."));
        tag.SetTagAttributes(attr);
        tag.SetParseProperties(wxRichTextHTMLTagDescription::TagParse_OutsidePara);
        tag.SetMinHTMLVersion(5);
        tag.SetFallbackTag(wxT("div"));
        tag.SetAllowedInSpan(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("figure"), wxT("figure"), _("Defines a figure."));
        tag.SetTagAttributes(attr);
        tag.SetParseProperties(wxRichTextHTMLTagDescription::TagParse_OutsidePara);
        tag.SetMinHTMLVersion(5);
        tag.SetAllowedInSpan(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("figcaption"), wxT("figcaption"), _("Defines a figure caption."));
        tag.SetTagAttributes(attr);
        // 2024-12-11: change from ForbidPara to OutsidePara
        //tag.SetParseProperties(wxRichTextHTMLTagDescription::TagParse_ForbidPara);
        tag.SetParseProperties(wxRichTextHTMLTagDescription::TagParse_OutsidePara);

        tag.SetMinHTMLVersion(5);
        tag.SetAllowedInSpan(false);
        tag.SetInheritParentAlignment(true);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("details"), wxT("details"), _("Defines a detailed description."));
        tag.SetTagAttributes(attr);

        // 2024-12-11
#if 0 // def __WXDEBUG__
        tag.SetParseProperties(wxRichTextHTMLTagDescription::TagParse_ForbidPara);
#endif
        tag.SetMinHTMLVersion(5);
        //tag.SetInternalOnly(true);
        tag.SetAllowedInSpan(false);
        tag.SetInheritParentAlignment(true);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("summary"), wxT("summary"), _("Defines a summary within a detailed description."));
        tag.SetTagAttributes(attr);
#ifdef __WXDEBUG__
        tag.SetParseProperties(wxRichTextHTMLTagDescription::TagParse_ForbidPara);
#endif
        tag.SetMinHTMLVersion(5);
        //tag.SetInternalOnly(true);
        tag.SetAllowedInSpan(false);
        tag.SetNeedsWhitespaceAfter(true);
        tag.SetInheritParentAlignment(true);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("abbr"), wxT("abbr"), _("Represents an abbreviation or acronym."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(4);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("em"), wxT("em"), _("Renders emphasised text."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(4);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("strong"), wxT("strong"), _("Defines important text."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(4);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("code"), wxT("code"), _("Defines a piece of computer code."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(4);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("samp"), wxT("samp"), _("Defines sample output from a computer program."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(4);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("kbd"), wxT("kbd"), _("Defines keyboard input."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(4);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("var"), wxT("var"), _("Defines a variable."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(4);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("dfn"), wxT("dfn"), _("Defines an important term."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(4);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetPropertyGroups(commonPropertyGroups);
        AddDescription(tag);
    }

#if wxUSE_RICHTEXT_INPUT_TAGS
    {
        wxRichTextHTMLTagDescription tag(wxT("output"), wxT("output"), _("Shows the output of a calculation. Place any default text between the tags."));
        tag.SetTagAttributes(attr);
        wxArrayString groups(commonPropertyGroups);
        groups.Add(wxT("outputattributes"));
        tag.SetPropertyGroups(groups);
        tag.SetExtraPropertyPages(wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("select"), wxT("select"), _("A drop-down list of choices."));
        tag.SetTagAttributes(attr);
        wxArrayString groups(commonPropertyGroups);
        groups.Add(wxT("selectattributes"));
        groups.Add(wxT("inputattributeslist"));
        groups.Add(wxT("controlattributes*"));
        tag.SetPropertyGroups(groups);
        tag.SetNeedsEndTag(false);
        tag.SetHasParagraphAttributes(false);
        tag.SetExtraPropertyPages(wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("button"), wxT("button"), _("A button."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(5);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetExtraPropertyPages(wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS);

        wxArrayString propertyGroups(commonPropertyGroups);
        propertyGroups.Add(wxT("buttonattributes"));
        propertyGroups.Add(wxT("buttononlyattributes"));
        propertyGroups.Add(wxT("imageattributes"));
        propertyGroups.Add(wxT("controlattributes*"));
        propertyGroups.Add(wxT("inputattributes*"));
        tag.SetPropertyGroups(propertyGroups);
        tag.SetNeedsEndTag(false);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("textarea"), wxT("textarea"), _("A control for entering text."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(5);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetExtraPropertyPages(wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS);

        wxArrayString propertyGroups(commonPropertyGroups);
        propertyGroups.Add(wxT("textareaattributes")); // Can be reused for input
        propertyGroups.Add(wxT("textareaonlyattributes")); // Only for textarea
        propertyGroups.Add(wxT("controlattributes*"));
        tag.SetPropertyGroups(propertyGroups);
        tag.SetNeedsEndTag(false);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("meter"), wxT("meter"), _("A visual representation of an integer or fractional value."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(5);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetExtraPropertyPages(wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS);

        wxArrayString propertyGroups(commonPropertyGroups);
        propertyGroups.Add(wxT("meterattributes"));
        propertyGroups.Add(wxT("controlattributesform"));
        tag.SetPropertyGroups(propertyGroups);
        tag.SetNeedsEndTag(false);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("progress"), wxT("progress"), _("A visual representation of the progress of a task. The value can be an integer or fractional value, with minimum value zero."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(5);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetExtraPropertyPages(wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS);

        wxArrayString propertyGroups(commonPropertyGroups);
        propertyGroups.Add(wxT("progressattributes"));
        tag.SetPropertyGroups(propertyGroups);
        tag.SetNeedsEndTag(false);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("input"), wxT("input"), _("An input field for entering data."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(5);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);
        tag.SetExtraPropertyPages(wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS);

        wxArrayString propertyGroups(commonPropertyGroups);
        propertyGroups.Add(wxT("inputattributes*"));
        //propertyGroups.Add(wxT("inputattributeslist"));
        propertyGroups.Add(wxT("buttonattributes"));
        propertyGroups.Add(wxT("imageattributes"));
        propertyGroups.Add(wxT("textareaattributes"));
        propertyGroups.Add(wxT("controlattributes*"));
        tag.SetPropertyGroups(propertyGroups);
        tag.SetNeedsEndTag(false);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("form"), wxT("form"), _("A form for grouping controls."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(5);
        tag.SetAllowedInSpan(false);

        wxArrayString propertyGroups(commonPropertyGroups);
        propertyGroups.Add(wxT("formattributes"));
        tag.SetPropertyGroups(propertyGroups);
        tag.SetNeedsEndTag(true);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("canvas"), wxT("canvas"), _("A canvas for drawing graphics using JavaScript."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(5);
        tag.SetAllowedInSpan(true);
        tag.SetExtraPropertyPages(wxRICHTEXT_FORMAT_FONT|wxRICHTEXT_FORMAT_SIZE|wxRICHTEXT_FORMAT_MARGINS);

        wxArrayString propertyGroups(commonPropertyGroups);
        propertyGroups.Add(wxT("canvasattributes"));
        tag.SetPropertyGroups(propertyGroups);
        tag.SetNeedsEndTag(false);
        AddDescription(tag);
    }

    {
        wxRichTextHTMLTagDescription tag(wxT("wbr"), wxT("wbr"), _("A word break opportunity for splitting long lines containing no spaces."));
        tag.SetTagAttributes(attr);
        tag.SetMinHTMLVersion(5);
        // wbr works in ADE for Epub 2
        tag.SetMinRelaxedHTMLVersion(4);
        tag.SetAllowedInSpan(true);
        tag.SetHasParagraphAttributes(false);

        wxArrayString propertyGroups(commonPropertyGroups);
        tag.SetPropertyGroups(propertyGroups);
        tag.SetNeedsEndTag(false);
        tag.SetSelfClosing(true);
        AddDescription(tag);
    }
#endif
}    


// Copy
void wxRichTextHTMLTagDescriptionRegistry::Copy(const wxRichTextHTMLTagDescriptionRegistry& reg)
{
    m_descriptions = reg.m_descriptions;
}

// Find the index for a name
int wxRichTextHTMLTagDescriptionRegistry::Find(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (GetDescription(i).GetDisplayName() == name)
            return i;
    }
    return -1;
}

// Find description by name
wxRichTextHTMLTagDescription* wxRichTextHTMLTagDescriptionRegistry::FindDescriptionByName(const wxString& name) const
{
    int idx = Find(name);
    if (idx != -1)
        return & m_descriptions[idx];
    else
        return NULL;
}

// Load settings into the already-populated tag registry. This ensures
// that the latest registry implementation is used, but saved user settings are still applied.
bool wxRichTextHTMLTagDescriptionRegistry::ReadSettings(const wxString& filename)
{
    wxFileInputStream stream(filename);
    wxDataInputStream dataStream(stream);
    if (stream.IsOk())
        return ReadSettings(stream, dataStream);
    else
        return false;
}

bool wxRichTextHTMLTagDescriptionRegistry::ReadSettings(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);

    int count = 0;
    wxVariant var;
    while (helper.Read(var))
    {
        if (var.GetName() == wxT("item-count"))
            count = var.GetInteger();
        var.MakeNull();
    }

    int i;
    for (i = 0; i < count; i++)
    {
        wxString displayName, attrStr;
        int displayMode = 0;
        while (helper.Read(var))
        {
            wxString name = var.GetName();
            if (name == wxT("item-name"))
                displayName = var.GetString();
            else if (name == wxT("item-attributes"))
                attrStr = var.GetString();
            else if (name == wxT("item-display-mode"))
                displayMode = var.GetInteger();

            var.MakeNull();

            wxRichTextHTMLTagDescription* descr = FindDescriptionByName(displayName);
            if (descr)
            {
                descr->SetDisplayMode(displayMode);
                if (!attrStr.IsEmpty())
                    descr->SetTagAttributes(RichTextUtilities::HexStringToAttributes(attrStr));
            }
        }
    }

    SetModified(false);

    return true;
}

// Save settings
bool wxRichTextHTMLTagDescriptionRegistry::WriteSettings(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    wxDataOutputStream dataStream(stream);
    if (stream.IsOk())
        return WriteSettings(stream, dataStream);
    else
        return false;
}

bool wxRichTextHTMLTagDescriptionRegistry::WriteSettings(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write((int) GetCount(), wxT("item-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wxRichTextHTMLTagDescription& descr = m_descriptions[i];
        helper.Write(descr.GetDisplayName(), wxT("item-name"));
        wxString attrStr = RichTextUtilities::AttributesToHexString(descr.GetTagAttributes());
        helper.Write(attrStr, wxT("item-attributes"));
        helper.Write(descr.GetDisplayMode(), wxT("item-display-mode"));
        helper.WriteEnd();
    }

    SetModified(false);

    return true;
}


WX_DEFINE_OBJARRAY(wxRichTextEditorObjectRegistryItemArray)

void wxRichTextEditorObjectRegistryItem::Init()
{
    m_cmdId = -1;
    m_isCustomTag = false;
    m_kind = Object_Unknown;
    m_displayMode = wxRichTextFieldTypeSpecialObject::DisplayMode_Auto;
    //m_displayMode = wxRichTextHTMLTagDescription::TagDisplay_TagOnly;
}

void wxRichTextEditorObjectRegistryItem::Copy(const wxRichTextEditorObjectRegistryItem& item)
{
    m_kind = item.m_kind;
    m_name = item.m_name;
    m_tagName = item.m_tagName;
    m_description = item.m_description;
    m_cmdId = item.m_cmdId;
    m_isCustomTag = item.m_isCustomTag;
    m_properties = item.m_properties;
    m_tagAttributes = item.m_tagAttributes;
    m_style = item.m_style;
    m_displayMode = item.m_displayMode;
}

bool wxRichTextEditorObjectRegistryItem::operator==(const wxRichTextEditorObjectRegistryItem& item) const
{
    return (
    m_kind == item.m_kind &&
    m_name == item.m_name &&
    m_tagName == item.m_tagName &&
    m_description == item.m_description &&
    m_cmdId == item.m_cmdId &&
    m_isCustomTag == item.m_isCustomTag &&
    m_properties == item.m_properties &&
    m_tagAttributes == item.m_tagAttributes &&
    m_style == item.m_style &&
    m_displayMode == item.m_displayMode
    );
}

void wxRichTextEditorObjectRegistryItem::MakeDescriptionConsistent()
{
    if (m_description.Length() > 0)
    {
        if (m_description[m_description.Length()-1] == wxT('.'))
            m_description = m_description.Mid(0, m_description.Length()-1);
    }
}

bool wxRichTextEditorObjectRegistryItem::Write(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_name, wxT("item-name"));
    helper.Write(m_tagName, wxT("item-tag-name"));
    helper.Write((int) m_kind, wxT("item-kind"));
    helper.Write(m_description, wxT("item-description"));
    helper.Write(m_cmdId, wxT("item-cmd-id"));
    helper.Write(m_isCustomTag, wxT("item-is-custom-tag"));
    helper.Write(m_style, wxT("item-style"));
    helper.Write(m_displayMode, wxT("item-display-mode"));

    if (!m_tagAttributes.IsDefault())
    {
        wxString attrStr = RichTextUtilities::AttributesToHexString(m_tagAttributes);
        helper.Write(attrStr, wxT("item-tag-attributes"));
    }

    size_t i;
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        wxVariant var(m_properties[i]);
        var.SetName(wxString(wxT("property-")) + var.GetName());
        helper.Write(var);
    }

    helper.WriteEnd();

    return true;
}

bool wxRichTextEditorObjectRegistryItem::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant attr;

    m_properties.Clear();

    while (helper.Read(attr))
    {
        wxString name(attr.GetName());
        if (name == wxT("item-name"))
            m_name = attr.GetString();
        else if (name == wxT("item-tag-name"))
            m_tagName = attr.GetString();
        else if (name == wxT("item-kind"))
            m_kind = (wxRichTextEditorObjectRegistryItem::joEditorObjectKind) attr.GetInteger();
        else if (name == wxT("item-description"))
            m_description = attr.GetString();
        else if (name == wxT("item-cmd-id"))
            m_cmdId = attr.GetLong();
        else if (name == wxT("item-is-custom-tag"))
            m_isCustomTag = attr.GetBool();
        else if (name == wxT("item-style"))
            m_style = attr.GetString();
        else if (name == wxT("item-tag-attributes"))
            m_tagAttributes = RichTextUtilities::HexStringToAttributes(attr.GetString());
        else if (name == wxT("item-display-mode"))
            m_displayMode = attr.GetInteger();
        else
        {
            if (name.Find(wxT("property-")) == 0)
            {
                attr.SetName(name.AfterFirst(wxT('-')));
                m_properties.SetProperty(attr);
            }
        }

        attr.MakeNull();
    }

    return true;
}

// Initialize
void wxRichTextEditorObjectRegistry::Init()
{
}

// Copy
void wxRichTextEditorObjectRegistry::Copy(const wxRichTextEditorObjectRegistry& reg)
{
    m_items = reg.m_items;
}

// Write any custom tag objects.
bool wxRichTextEditorObjectRegistry::WriteCustomObjects(wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    int count = 0;
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_items[i].IsCustomTag())
            count ++;
    }

    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(count, wxT("item-count"));
    helper.WriteEnd();

    for (i = 0; i < GetCount(); i++)
    {
        if (m_items[i].IsCustomTag())
        {
            m_items[i].Write(stream, dataStream);
        }
    }

    return true;
}

// Read any custom tag objects.
bool wxRichTextEditorObjectRegistry::ReadCustomObjects(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant attr;

    int count = 0;
    while (helper.Read(attr))
    {
        wxString name(attr.GetName());
        if (name == wxT("item-count"))
            count = attr.GetInteger();
        attr.MakeNull();
    }

    int i;
    for (i = 0; i < count; i++)
    {
        wxRichTextEditorObjectRegistryItem item;
        item.Read(stream, dataStream);
        if (!FindObjectByName(item.GetName()))
            AddObject(item);
    }

    return true;
}

// Merge custom tag objects from the given registry
bool wxRichTextEditorObjectRegistry::CopyCustomObjects(const wxRichTextEditorObjectRegistry& registry, bool merge)
{
    int count = 0;
    size_t i;
    for (i = 0; i < registry.GetCount(); i++)
    {
        if (registry.GetItem(i).IsCustomTag())
        {
            int idx = Find(registry.GetItem(i).GetName());
            if (merge)
            {
                if (idx == wxNOT_FOUND)
                {
                    AddObject(registry.GetItem(i));
                    count ++;
                }
            }
            else
            {
                if (idx != wxNOT_FOUND)
                {
                    Remove(idx);
                }
                AddObject(registry.GetItem(i));
                count ++;
            }
        }
    }
    return (count > 0);
}

// Find the index for a name
int wxRichTextEditorObjectRegistry::Find(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_items[i].GetName() == name)
            return (int) i;
    }
    return -1;
}

// Find the index for a tag name
int wxRichTextEditorObjectRegistry::FindByTagName(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_items[i].GetTagName() == name)
            return (int) i;
    }
    return -1;
}

// Find description by name
wxRichTextEditorObjectRegistryItem* wxRichTextEditorObjectRegistry::FindObjectByName(const wxString& name) const
{
    int idx = Find(name);
    if (idx != -1)
        return & m_items[idx];
    else
        return NULL;
}

// Find object by tag name
wxRichTextEditorObjectRegistryItem* wxRichTextEditorObjectRegistry::FindObjectByTagName(const wxString& tagName) const
{
    int idx = FindByTagName(tagName);
    if (idx != -1)
        return & m_items[idx];
    else
        return NULL;
}

static wxRichTextEditorObjectRegistry* s_objectRegistry = NULL;
static int wxCMPFUNC_CONV wxObjectEditorRegistrySortComparison(wxRichTextEditorObjectRegistryItem** item1, wxRichTextEditorObjectRegistryItem** item2)
{
    if (s_objectRegistry)
        return s_objectRegistry->SortComparison(**item1, **item2);
    else
        return 0;
}

/// Sort the results
void wxRichTextEditorObjectRegistry::Sort()
{
    s_objectRegistry = this;
    m_items.Sort(wxObjectEditorRegistrySortComparison);
    s_objectRegistry = NULL;
}

// Compare two items
int wxRichTextEditorObjectRegistry::SortComparison(wxRichTextEditorObjectRegistryItem& item1, wxRichTextEditorObjectRegistryItem& item2)
{
    return wxStricmp(item1.GetName(), item2.GetName());
}

#if wxUSE_RICHTEXT_ELEMENTS

IMPLEMENT_CLASS(wxRichTextHTMLElementTemplate, wxRichTextSpecialObjectTemplate)

void wxRichTextHTMLElementTemplate::Copy(const wxRichTextHTMLElementTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextHTMLElementTemplate::Init()
{
    SetName(wxT("element"));
    SetDisplayName(wxTRANSLATE("Element"));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), wxT("element"), wxNullBitmap);
#endif
}

// Helper for inserting image and setting the URL, which may be all
// that some new object insertions require.
bool wxRichTextHTMLElementTemplate::InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& range, wxRichTextSpecialObject& obj,
                                                  const wxRichTextAttr& attr)
{
    wxASSERT(obj.IsValid());

    if (!obj.IsValid())
        return false;

    wxASSERT(range != wxRichTextRange(-1, -1));
    if (range == wxRichTextRange(-1, -1))
        return false;

    wxRichTextProperties properties;
    obj.TransferTo(properties);

    return InsertImage(ctrl, range, properties, attr);
}

// Helper for inserting image and setting the URL, which may be all
// that some new object insertions require.
bool wxRichTextHTMLElementTemplate::InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& range, wxRichTextProperties& properties,
                                                  const wxRichTextAttr& attr)
{
    wxASSERT(range != wxRichTextRange(-1, -1));
    if (range == wxRichTextRange(-1, -1))
        return false;

    if (!properties.HasProperty(wxT("object-name")))
        properties.SetProperty(wxT("object-name"), wxT("element"));

    long startPos = range.GetStart();
    long endPos = range.GetEnd();

    ctrl->SelectNone();

    if (startPos != -1 && endPos != -1)
        ctrl->BeginBatchUndo(_("Insert Object"));

    // If we have two tags, generate a unique id for matching the tags
    wxString tagId;
    if (startPos != -1 && endPos != -1)
        tagId = DataUtilities::DecToHex4(rand() % 65535) + DataUtilities::DecToHex4(rand() % 65535) + DataUtilities::DecToHex4(rand() % 65535);

    if (startPos != -1)
    {
        ctrl->SetInsertionPoint(startPos);

        properties.SetProperty(wxT("StartTag"), wxT("yes"));
        if (!tagId.IsEmpty())
            properties.SetProperty(wxT("TagId"), tagId);

        wxRichTextField* field = ctrl->WriteField(GetName(), properties, attr);
        wxUnusedVar(field);

        // We mustn't lose the FieldType property, which links the field with
        // the field type definition.
        wxASSERT(field->GetProperties().HasProperty(wxT("FieldType")));
    }

    // End tag
    if (endPos != -1)
    {
        if (startPos != -1)
            endPos ++;

        wxRichTextProperties endProperties;
        endProperties.SetProperty(wxT("object-name"), properties.GetPropertyString(wxT("object-name")));
        endProperties.SetProperty(wxT("FieldType"), properties.GetPropertyString(wxT("FieldType")));
        endProperties.SetProperty(wxT("Tag"), properties.GetPropertyString(wxT("Tag")));
        endProperties.SetProperty(wxT("ActualTag"), properties.GetPropertyString(wxT("ActualTag")));
        endProperties.SetProperty(wxT("FieldObjectNameOverride"), properties.GetPropertyString(wxT("FieldObjectNameOverride")));
        endProperties.SetProperty(wxT("EndTag"), wxT("yes"));
        if (!tagId.IsEmpty())
            endProperties.SetProperty(wxT("TagId"), tagId);

        //if (endPos == startPos)
        //    endPos ++;

        ctrl->SetInsertionPoint(endPos);

        wxRichTextField* field = ctrl->WriteField(GetName(), endProperties, attr);
        wxUnusedVar(field);
    }

    if (startPos != -1 && endPos != -1)
        ctrl->EndBatchUndo();

    if (startPos != -1)
        ctrl->SetInsertionPoint(startPos+1);
    else if (endPos != -1)
        ctrl->SetInsertionPoint(endPos+1);

    return true;
}

// Helper for creating a field/special object
wxRichTextObject* wxRichTextHTMLElementTemplate::CreateField(wxRichTextSpecialObject& obj, const wxRichTextAttr& attr)
{
    wxASSERT(obj.IsValid());

    if (!obj.IsValid())
        return NULL;

    wxRichTextField* field = new wxRichTextField(GetName());
    field->GetAttributes() = attr;
    obj.TransferTo(field->GetProperties());

    // We mustn't lose the FieldType property, which links the field with
    // the field type definition.
    wxASSERT(field->GetProperties().HasProperty(wxT("FieldType")));

    return field;
}

// Helper for creating a field/special object
wxRichTextField* wxRichTextHTMLElementTemplate::CreateTagField(const wxString& tag, bool isStartTag, const wxString& tagId)
{
    wxRichTextSpecialObject obj(this);
    wxASSERT(obj.IsValid());

    if (!obj.IsValid())
        return NULL;

    obj.SetProperty(wxT("Tag"), tag);
    obj.SetProperty(wxT("ActualTag"), tag);
    if (!tagId.IsEmpty())
        obj.SetProperty(wxT("TagId"), tagId);
    obj.SetProperty(wxT("FieldObjectNameOverride"), tag);
    if (isStartTag)
        obj.SetProperty(wxT("StartTag"), wxT("yes"));
    else
        obj.SetProperty(wxT("EndTag"), wxT("yes"));

    wxRichTextField* field = new wxRichTextField(GetName());
    obj.TransferTo(field->GetProperties());

    // We mustn't lose the FieldType property, which links the field with
    // the field type definition.
    wxASSERT(field->GetProperties().HasProperty(wxT("FieldType")));

    return field;
}

// Utility for GetParseBehaviour. Is this object only preceded by empty text or outside-paragraph tags?
bool wxRichTextHTMLElementTemplate::IsTagEffectivelyAtParagraphStart(wxRichTextObject* obj) const
{
    wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
    if (parent)
    {
        wxRichTextObjectList::compatibility_iterator node = parent->GetChildren().Find(obj);
        node = node->GetPrevious();
        while (node)
        {
            wxRichTextObject* other = node->GetData();
            wxRichTextPlainText* plainText = wxDynamicCast(other, wxRichTextPlainText);
            if (plainText && plainText->GetText().IsEmpty())
            {
                // OK
            }
            else if (plainText && !plainText->GetText().IsEmpty())
            {
                wxString text = plainText->GetText();
                text.Trim(true); text.Trim(false);
                if (!text.IsEmpty())
                    return false;
            }
            else if (other->GetProperties().HasProperty(wxT("ActualTag")) && wxRichTextHTMLTagDescriptionRegistry::Get())
            {
                wxRichTextHTMLTagDescription* tagDescr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(obj->GetProperties().GetPropertyString(wxT("ActualTag")));
                if (tagDescr)
                {
                    if (tagDescr->IsAllowedInSpan())
                        return false;

                    // If not allowed in span, should be outside the paragraph.
                }
            }
            else
                return false;

            node = node->GetPrevious();
        }
    }
    return true;
}

// Utility for GetParseBehaviour. Is this object only succeeded by empty text or outside-paragraph tags?
bool wxRichTextHTMLElementTemplate::IsTagEffectivelyAtParagraphEnd(wxRichTextObject* obj) const
{
    wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
    if (parent)
    {
        wxRichTextObjectList::compatibility_iterator node = parent->GetChildren().Find(obj);
        node = node->GetNext();
        while (node)
        {
            wxRichTextObject* other = node->GetData();
            wxRichTextPlainText* plainText = wxDynamicCast(other, wxRichTextPlainText);
            if (plainText && plainText->GetText().IsEmpty())
            {
                // OK
            }
            else if (plainText && !plainText->GetText().IsEmpty())
            {
                wxString text = plainText->GetText();
                text.Trim(true); text.Trim(false);
                if (!text.IsEmpty())
                    return false;
            }
            else if (other->GetProperties().HasProperty(wxT("ActualTag")) && wxRichTextHTMLTagDescriptionRegistry::Get())
            {
                wxRichTextHTMLTagDescription* tagDescr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(obj->GetProperties().GetPropertyString(wxT("ActualTag")));
                if (tagDescr)
                {
                    if (tagDescr->IsAllowedInSpan())
                        return false;

                    // If not allowed in span, should be outside the paragraph.
                }
            }
            else
                return false;

            node = node->GetNext();
        }
    }
    return true;
}

// Finds the end tag for a given start tag
wxRichTextField* wxRichTextHTMLElementTemplate::FindEndTag(wxRichTextField* startTag)
{
    if (!startTag)
        return NULL;

    wxRichTextParagraphLayoutBox* parent = startTag->GetParentContainer();
    if (parent)
    {
        wxString thisTagId = startTag->GetProperties().GetPropertyString(wxT("TagId"));
        wxString name = startTag->GetProperties().GetPropertyString(wxT("ActualTag"));

        wxRichTextIterator it(parent, wxRichTextIterator::NORECURSE);
        it.FirstObject(startTag);
        bool haveFirstTag = false;
        int tagCount = 0;
        wxRichTextField* foundTagById = NULL;
        wxRichTextField* foundTagByLevel = NULL;
        while (it.HasObject() /* && !foundTag */)
        {
            wxRichTextObject* obj = it.GetCurrentObject();
            if (obj == startTag)
            {
                haveFirstTag = true;
                tagCount ++;
            }
            else if (haveFirstTag)
            {
                wxString thisName = obj->GetProperties().GetPropertyString(wxT("ActualTag"));
                if (thisName == name)
                {
                    if (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))
                    {
                        tagCount ++;
                    }
                    else if (obj->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes"))
                    {
                        tagCount --;

                        wxString tagId = obj->GetProperties().GetPropertyString(wxT("TagId"));
                        if (!tagId.IsEmpty() && tagId == thisTagId)
                        {
                            foundTagById = wxDynamicCast(obj, wxRichTextField);
                            break;
                        }

                        if (tagCount == 0)
                        {
                            if (!foundTagByLevel)
                                foundTagByLevel = wxDynamicCast(obj, wxRichTextField);
                            // If we don't have an id, then we fall back to using nesting level

                            //if (tagId == thisTagId)
                            //    break;
                        }
                    }
                }
            }

            it.NextObject();
        }

        if (foundTagById)
            return foundTagById;
        else
            return foundTagByLevel;

#if 0
        wxString tagId = startTag->GetProperties().GetPropertyString(wxT("TagId"));
        wxString endTagId;
        if (foundTag)
            endTagId = foundTag->GetProperties().GetPropertyString(wxT("TagId"));

        // If we have mismatched TagId properties, try to find by TagId instead.
        // This is necessary if we have overlapping tags.

        if (foundTag && (endTagId != tagId))
        {
            foundTag = NULL;
            wxRichTextIterator it2(parent, wxRichTextIterator::NORECURSE);
            it2.FirstObject();
            haveFirstTag = false;
            while (it2.HasObject() && !foundTag && !tagId.IsEmpty())
            {
                wxRichTextObject* obj = it2.GetCurrentObject();

                if (obj == startTag)
                {
                    haveFirstTag = true;
                }
                else if (haveFirstTag)
                {
                    wxString thisName = obj->GetProperties().GetPropertyString(wxT("ActualTag"));
                    wxString thisTagId = obj->GetProperties().GetPropertyString(wxT("TagId"));
                    if (thisName == name)
                    {
                        if (obj->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes") &&
                            thisTagId == tagId)
                        {
                            foundTag = wxDynamicCast(obj, wxRichTextField);
                            break;
                        }
                    }
                }

                it2.NextObject();
            }
        }
        return foundTag;
#endif
    }
    return NULL;
}

// Finds the start tag for a given end tag, using a simpler method than above.
wxRichTextField* wxRichTextHTMLElementTemplate::FindStartTag(wxRichTextField* endTag)
{
    if (!endTag)
        return NULL;

    wxString name = endTag->GetProperties().GetPropertyString(wxT("ActualTag"));
    wxString tagId = endTag->GetProperties().GetPropertyString(wxT("TagId"));

    wxRichTextCompositeObject* parent = wxDynamicCast(endTag->GetParent(), wxRichTextCompositeObject);
    if (parent)
    {
        wxRichTextObjectList::compatibility_iterator pnode = parent->GetChildren().Find(endTag);
        pnode = pnode->GetPrevious();
        while (pnode)
        {
            wxRichTextField* startTag = wxDynamicCast(pnode->GetData(), wxRichTextField);
            if (startTag && startTag->GetProperties().GetPropertyString(wxT("ActualTag")) == name &&
                startTag->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))
            {
                wxString tagId2 = startTag->GetProperties().GetPropertyString(wxT("TagId"));
                if (tagId.IsEmpty() || tagId2.IsEmpty() || (tagId == tagId2))
                    return startTag;
            }
            pnode = pnode->GetPrevious();
        }
    }
    return NULL;
}

// Finds the end tag for a given start tag. Simpler but deeper and TagId-only version.
wxRichTextField* wxRichTextHTMLElementTemplate::FindEndTagById(wxRichTextField* startTag)
{
    if (!startTag)
        return NULL;

    // Search in the immediate container first
    for (size_t i = 0; i < 2; i++)
    {
        wxRichTextParagraphLayoutBox* container = NULL;
        if (i == 0)
            container = startTag->GetParentContainer();
        else if (i == 1)
        {
            // We were already at the top level
            if (!startTag->GetParentContainer()->GetParent())
                return NULL;
            else
                container = startTag->GetBuffer();
        }

        if (container)
        {
            wxString thisTagId = startTag->GetProperties().GetPropertyString(wxT("TagId"));
            wxString name = startTag->GetProperties().GetPropertyString(wxT("ActualTag"));
            wxRichTextIterator it(container, wxRichTextIterator::RECURSE);
            it.FirstObject(startTag);
            while (it.HasObject())
            {
                wxRichTextField* endTag = wxDynamicCast(it.GetCurrentObject(), wxRichTextField);
                if (endTag && endTag->GetProperties().GetPropertyString(wxT("ActualTag")) == name &&
                    endTag->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes"))
                {
                    wxString tagId2 = endTag->GetProperties().GetPropertyString(wxT("TagId"));
                    if (thisTagId == tagId2)
                        return endTag;
                }
                it.NextObject();
            }
        }
    }

    return NULL;
}

// Finds the start tag for a given end tag. Simpler but deeper and TagId-only version.
wxRichTextField* wxRichTextHTMLElementTemplate::FindStartTagById(wxRichTextField* endTag)
{
    if (!endTag)
        return NULL;
    // Search in the immediate container first
    for (size_t i = 0; i < 2; i++)
    {
        wxRichTextParagraphLayoutBox* container = NULL;
        if (i == 0)
            container = endTag->GetParentContainer();
        else if (i == 1)
        {
            // We were already at the top level
            if (!endTag->GetParentContainer()->GetParent())
                return NULL;
            else
                container = endTag->GetBuffer();
        }

        if (container)
        {
            wxString thisTagId = endTag->GetProperties().GetPropertyString(wxT("TagId"));
            wxString name = endTag->GetProperties().GetPropertyString(wxT("ActualTag"));
            wxRichTextIterator it(container, wxRichTextIterator::RECURSE);
            it.FirstObject();
            while (it.HasObject())
            {
                wxRichTextField* startTag = wxDynamicCast(it.GetCurrentObject(), wxRichTextField);
                if (startTag && startTag->GetProperties().GetPropertyString(wxT("ActualTag")) == name &&
                    startTag->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))
                {
                    wxString tagId2 = startTag->GetProperties().GetPropertyString(wxT("TagId"));
                    if (thisTagId == tagId2)
                        return startTag;
                }
                it.NextObject();
            }
        }
    }

    return NULL;
}

// Does this tag require an end tag?
bool wxRichTextHTMLElementTemplate::RequiresEndTag(wxRichTextField* startTag)
{
    if (!startTag)
        return false;
    wxString tagName = startTag->GetProperties().GetPropertyString(wxT("ActualTag"));
    if (!tagName.IsEmpty())
    {
        wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tagName);
        if (descr)
            return descr->GetNeedsEndTag();
    }
    return false;
}

// Deletes this tag and the end tag too.
bool wxRichTextHTMLElementTemplate::DeleteTags(wxRichTextCtrl* ctrl, wxRichTextField* richTextObj)
{
    wxRichTextField* endTag = wxRichTextHTMLElementTemplate::FindEndTag(wxDynamicCast(richTextObj, wxRichTextField));

    ctrl->BeginBatchUndo(_("Delete Object"));

    ctrl->SetFocusObject(richTextObj->GetParentContainer());

    if (endTag && endTag != richTextObj)
        ctrl->Remove(endTag->GetRange().GetStart(), endTag->GetRange().GetStart()+1);
    ctrl->Remove(richTextObj->GetRange().GetStart(), richTextObj->GetRange().GetStart()+1);

    ctrl->EndBatchUndo();

    return true;
}

// Deletes this tag and the end tag too, using a buffer and not a control
bool wxRichTextHTMLElementTemplate::DeleteTags(wxRichTextParagraphLayoutBox* container, wxRichTextField* richTextObj)
{
    wxRichTextField* endTag = wxRichTextHTMLElementTemplate::FindEndTag(wxDynamicCast(richTextObj, wxRichTextField));

    if (endTag && endTag != richTextObj)
        container->DeleteRange(endTag->GetRange());
    container->DeleteRange(richTextObj->GetRange());
    return true;
}

// Select this tag and if possible, the corresponding end tag.
bool wxRichTextHTMLElementTemplate::SelectTagRange(wxRichTextCtrl* richTextCtrl, wxRichTextObject* richTextObj)
{
    richTextCtrl->SetFocusObject(richTextObj->GetParentContainer());
    richTextCtrl->ShowPosition(richTextObj->GetRange().GetStart());
    wxRichTextField* field = wxDynamicCast(richTextObj, wxRichTextField);
    if (field)
    {
        wxRichTextField* endTag = wxRichTextHTMLElementTemplate::FindEndTagById(field);
        if (endTag && endTag->GetParentContainer() == field->GetParentContainer())
            richTextCtrl->SetSelectionRange(wxRichTextRange(field->GetRange().GetStart(), endTag->GetRange().GetStart()+1));
        else
            richTextCtrl->SetSelectionRange(wxRichTextRange(field->GetRange().GetStart(), field->GetRange().GetStart()+1));
    }
    else
    {
        richTextCtrl->SetSelectionRange(wxRichTextRange(richTextObj->GetRange().GetStart(), richTextObj->GetRange().GetStart()+1));
    }
    return true;
}

// Gets the defaults for a tag object as a static function.
wxRichTextAttr wxRichTextHTMLElementTemplate::GetStandardTagAttributes()
{
    wxRichTextAttr attr = GetStandardAttributes();
    attr.SetBackgroundColour(wxColour(253, 251, 204));
    return attr;
}

// Gets the default background colour for the field.
wxColour wxRichTextHTMLElementTemplate::GetDefaultColour() const
{
    return wxColour(253, 251, 204);
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextHTMLElementTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!richTextObj)
        return false;

    wxString tagName = richTextObj->GetProperties().GetPropertyString(wxT("ActualTag"));
    wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tagName);
    if (descr && descr->HasSpecialEditor())
        return descr->ShowSpecialEditor(this, ctrl, obj, sel, richTextObj);

    return DoShowEditor(ctrl, obj, sel, richTextObj);
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextHTMLElementTemplate::DoShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& WXUNUSED(obj), const wxRichTextRange& sel, wxRichTextObject* richTextObj1)
{
    wxRichTextObject* richTextObj = richTextObj1;
    if (richTextObj->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes"))
    {
        // Go to start tag and edit that.
        wxRichTextField* endTag = wxDynamicCast(richTextObj, wxRichTextField);
        if (endTag)
        {
            wxRichTextField* startTag = FindStartTag(endTag);
            if (startTag)
            {
                // Select the start tag
                richTextObj = startTag;
                wxRichTextParagraphLayoutBox* container = richTextObj->GetParentContainer();
                if (ctrl->GetFocusObject() != container)
                    ctrl->SetFocusObject(container);
                wxRichTextRange r(richTextObj->GetRange().FromInternal());
                ctrl->SetSelection(r.GetStart(), r.GetEnd());
            }
            else
                return false;
        }
        else
            return false;
    }

    wxRichTextEditorObjectRegistryItem data;
    data.SetName(richTextObj->GetProperties().GetPropertyString(wxT("Tag")));
    data.SetTagName(richTextObj->GetProperties().GetPropertyString(wxT("ActualTag")));
    data.SetStyle(richTextObj->GetProperties().GetPropertyString(wxT("Style")));
    // TODO: hide description for live editing. Not easy to get it from field alone anyway.
    // Also hide tag appearance attribute editing.

    wxRichTextObjectPropertiesData advancedPropertiesData;
    wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(data.GetTagName());
    if (descr)
        // Tells the property editor what attributes and properties are relevant to this tag
        advancedPropertiesData.SetPropertyGroups(descr->GetPropertyGroups());

    advancedPropertiesData.CopyFromObject(richTextObj);

    wxString caption(_("Object Properties"));

    // For wxRICHTEXT_FORMAT_OBJECT_PROPERTIES (advanced properties)
    wxRichTextObjectPropertiesPage::ShowBoldHeaders(true);
    
    bool useAttributes = false;
    int pages = wxRICHTEXT_FORMAT_TAG_PROPERTIES|wxRICHTEXT_FORMAT_OBJECT_PROPERTIES;
    if (descr)
    {
        pages |= descr->GetExtraPropertyPages();
        if (descr->GetExtraPropertyPages() != 0)
            useAttributes = true;
    }
    
    wxRichTextSizePage::ShowAlignmentControls(false);
    wxRichTextSizePage::ShowPositionControls(false);
    wxRichTextSizePage::ShowFloatingControls(false);

    wxRichTextFormattingDialog dialog(pages, wxGetTopLevelParent(ctrl), caption);
    wxRichTextCustomColours customColours(& dialog);
    dialog.SetObject(richTextObj);
    if (useAttributes)
        dialog.SetAttributes(richTextObj->GetAttributes());

    wxRichTextObjectPropertiesPage* advancedPropertiesPage = wxDynamicCast(dialog.FindPage(CLASSINFO(wxRichTextObjectPropertiesPage)), wxRichTextObjectPropertiesPage);
    wxRichTextTagPropertiesPage* tagPage = wxDynamicCast(dialog.FindPage(CLASSINFO(wxRichTextTagPropertiesPage)), wxRichTextTagPropertiesPage);

    if (advancedPropertiesPage)
    {
        advancedPropertiesPage->SetProperties(richTextObj->GetProperties());
        advancedPropertiesPage->SetData(advancedPropertiesData);
        advancedPropertiesPage->SetReadOnly(!ctrl->IsEditable());
    }

    if (tagPage)
    {
        tagPage->SetData(data);
        tagPage->SetReadOnly(!ctrl->IsEditable());
        tagPage->SetStyleSheet(ctrl->GetStyleSheet());
        int uiStyle = wxRichTextTagPropertiesPage::UI_ShowStyle;

        // If we're a custom tag, let's show the original tag name to avoid confusion.
        if (data.GetName() != data.GetTagName())
            uiStyle |= wxRichTextTagPropertiesPage::UI_ShowTagName;

        if (richTextObj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))
            uiStyle |= wxRichTextTagPropertiesPage::UI_ShowDeleteTag;
        tagPage->SetUIOptions(uiStyle);
    }

    int ret = dialog.ShowModal();

    if (ret == wxRichTextTagPropertiesPage::ID_RICHTEXTTAGPROPERTIES_DELETE_TAG)
    {
        DeleteTags(ctrl, (wxRichTextField*) richTextObj);
        return true;
    }
    else if (ret == wxID_OK)
    {
        wxRichTextAttr newAttributes = dialog.GetAttributes();
        if (advancedPropertiesPage && tagPage)
        {
            // Apply properties changed in the advanced properties tab
            if (
                (!(data == tagPage->GetData())) ||
                (!useAttributes || !(newAttributes == richTextObj->GetAttributes())) ||
                (!(advancedPropertiesData == advancedPropertiesPage->GetData()))
                )
            {
                wxRichTextObject* newObj = richTextObj->Clone();
                if (useAttributes && !(newAttributes == richTextObj->GetAttributes()))
                    newObj->GetAttributes() = newAttributes;

                advancedPropertiesPage->GetData().CopyToObject(newObj);

                // Nothing else in the main tag editor page is editable in a live object
                newObj->GetProperties().SetProperty(wxT("Style"), tagPage->GetData().GetStyle());

                wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Object Properties"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), richTextObj->GetParentContainer(), ctrl);
                action->SetOldAndNewObjects(richTextObj, newObj);
                action->SetPosition(richTextObj->GetRange().GetStart());
                action->SetRange(richTextObj->GetRange());
                ctrl->GetBuffer().SubmitAction(action);
            }
        }

        return true;
    }
    else
        return false;

    return true;
}


// Returns @true if an editor can be shown for this type and object.
bool wxRichTextHTMLElementTemplate::CanEditProperties(wxRichTextObject* obj) const
{
    return true;
    //return (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"));
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextHTMLElementTemplate::GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int WXUNUSED(flags)) const
{
    // Ignore the image object since it's just a placeholder.
    int parseBehaviour = Parse_NoBracketedContent|Parse_IgnoreObject;

    // If there's only one object, don't emit the empty paragraph.
    parseBehaviour |= Parse_NoParagraph;

    wxString tag = obj.GetProperty(wxT("ActualTag"));
    wxString startTag = obj.GetProperty(wxT("StartTag"));
    wxRichTextField* thisField = wxDynamicCast(richObj, wxRichTextField);

    wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tag);
    if (descr)
    {
        bool outsidePara = (descr->GetParseProperties() & wxRichTextHTMLTagDescription::TagParse_OutsidePara) == wxRichTextHTMLTagDescription::TagParse_OutsidePara;
        bool forbidPara = (descr->GetParseProperties() & wxRichTextHTMLTagDescription::TagParse_ForbidPara) == wxRichTextHTMLTagDescription::TagParse_ForbidPara;

        if (forbidPara)
            parseBehaviour |= Parse_ForbidParagraph;

        if (thisField && !outsidePara && descr->GetNeedsEndTag())
        {
            // Also check whether there is a matching tag within the paragraph.
            // If not, we definitely need to generate the tag outside the paragraph,
            // otherwise we'll have mismatched tags.
            if (startTag == wxT("yes"))
            {
                wxRichTextField* endTag = FindEndTagById(thisField);
                if (endTag && (endTag->GetParent() != richObj->GetParent()))
                    outsidePara = true;
            }
            else
            {
                wxRichTextField* startTag = FindStartTagById(thisField);
                if (startTag && (startTag->GetParent() != richObj->GetParent()))
                    outsidePara = true;
            }
        }

        if (outsidePara)
        {
            if (IsTagEffectivelyAtParagraphStart(richObj))
                parseBehaviour |= Parse_PhaseOneOnly;
            else if (IsTagEffectivelyAtParagraphEnd(richObj))
                parseBehaviour |= Parse_PhaseThreeOnly;
            else
            {
                if (startTag == wxT("yes"))
                    parseBehaviour |= Parse_PhaseOneOnly;
                else
                    parseBehaviour |= Parse_PhaseThreeOnly;
            }
        }
    }

    return parseBehaviour;
}

// Helper for GenerateHTMLStart
wxString wxRichTextHTMLElementTemplate::GenerateTagStart(wxRichTextHTMLTagDescription* descr, wxRichTextObject* richObj, const wxString& tag, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler, bool selfClosing)
{
    return GenerateTagStart(descr, richObj->GetProperties(), richObj->GetAttributes(), tag, flags, buffer, htmlHandler, selfClosing);
}

// Helper for GenerateHTMLStart
wxString wxRichTextHTMLElementTemplate::GenerateTagStart(wxRichTextHTMLTagDescription* descr, const wxRichTextProperties& properties, const wxRichTextAttr& attr, const wxString& tag, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler, bool selfClosing)
{
    wxString html;
    html << wxT("<") << tag;

    wxString id = properties.GetPropertyString(wxT("Id"));
    if (!id.IsEmpty())
    {
        htmlHandler->MakeBookmarkValid(id);
        html << wxT(" id=\"") << id << wxT("\"");
    }

    wxString overallClassName;

    // QUESTION: Why do we use Style, and not GetParagraphStyleName/GetCharacterStyleName/GetBoxStyleName?
    // Let's also handle these attributes.
    if (attr.HasParagraphStyleName())
    {
        overallClassName = htmlHandler->RichTextStyleToHTMLStyleName(attr.GetParagraphStyleName(), wxT("P_"));
    }
    else if (attr.HasCharacterStyleName())
    {
        overallClassName = htmlHandler->RichTextStyleToHTMLStyleName(attr.GetCharacterStyleName(), wxT("C_"));
    }
    else if (attr.GetTextBoxAttr().HasBoxStyleName())
    {
        overallClassName = htmlHandler->RichTextStyleToHTMLStyleName(attr.GetTextBoxAttr().GetBoxStyleName(), wxT("B_"));
    }
    else
    {
        wxString styleName = properties.GetPropertyString(wxT("Style"));
        if (!styleName.IsEmpty())
        {
            wxString prefix(wxT("P_"));
            wxString styleClassName;
            if (buffer->GetStyleSheet())
            {
                if (buffer->GetStyleSheet()->FindParagraphStyle(styleName))
                    prefix = wxT("P_");
                else if (buffer->GetStyleSheet()->FindCharacterStyle(styleName))
                    prefix = wxT("C_");
                else if (buffer->GetStyleSheet()->FindBoxStyle(styleName))
                    prefix = wxT("B_");
            }

            styleClassName = htmlHandler->RichTextStyleToHTMLStyleName(styleName, prefix);
            overallClassName = styleClassName;
        }
    }

    wxString className = properties.GetPropertyString(wxT("Class"));
    if (!className.IsEmpty())
    {
        // Add class name as an additional one if we already specify a style.
        if (!overallClassName.IsEmpty())
            overallClassName += wxT(" ");
        overallClassName += className;
    }

    if (!overallClassName.IsEmpty())
    {
        html << wxT(" class=\"") << overallClassName << wxT("\"");
    }

    html << htmlHandler->WriteAdditionalAttributes(properties);

    wxString cssProperties = htmlHandler->GetCSSExtraPropertiesInline(properties);

    // Also add in any ad hoc styles the user specified
    {
        wxString cssCharacter = htmlHandler->GetCharacterCSS(attr);
        wxString cssParagraph;
        if (!descr || descr->HasParagraphAttributes())
        {
            // Suppress text-align: initial if we allow parent alignment inheritance
            int allowed = htmlHandler->GetAllowedParagraphAttributes();
            if (descr && descr->GetInheritParentAlignment() && !attr.HasAlignment())
                htmlHandler->SetAllowedParagraphAttributes(allowed & ~wxTEXT_ATTR_ALIGNMENT);
            
            cssParagraph = htmlHandler->GetParagraphCSS(attr);
            
            htmlHandler->SetAllowedParagraphAttributes(allowed);
        }
        wxString cssBox = htmlHandler->GetBoxCSS(attr, true);
        cssProperties << cssCharacter << cssParagraph << cssBox;
    }
    cssProperties.Trim(true); cssProperties.Trim(false);

    if (!cssProperties.IsEmpty())
        html << wxT(" style=\"") << cssProperties << wxT("\"");

    if (selfClosing)
        html << wxT("/");
    html << wxT(">");

    return html;
}

// Generate HTML at the start of the object
wxString wxRichTextHTMLElementTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const
{
    wxString html;

    wxString tag = richObj->GetProperties().GetPropertyString(wxT("ActualTag"));

#if wxUSE_RICHTEXT_INPUT_TAGS
    // See if a specific input object handler needs to process this tag.
    wxRichTextHTMLInputObjectHandler* handler = wxRichTextHTMLInputObjectHandler::FindHandler(tag);
    if (handler)
        return handler->GenerateHTML(wxDynamicCast(richObj, wxRichTextField), flags, buffer, htmlHandler);
#endif

    long allowedAttributes = htmlHandler->GetAllowedParagraphAttributes();

    wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(tag);
    if (!descr)
        return html;

    if (htmlHandler->IsDTB() && tag == wxT("section") && richObj->GetProperties().HasProperty(wxT("Level")))
    {
        tag = wxString::Format(wxT("level%d"), (int) richObj->GetProperties().GetPropertyLong(wxT("Level")));
        // Don't generate any extra styles for level
        htmlHandler->SetAllowedParagraphAttributes(0);
    }
    else if (descr->GetMinHTMLVersion() > htmlHandler->GetHTMLVersion())
    {
        if (!descr->GetFallbackTag().IsEmpty())
            tag = descr->GetFallbackTag();
        else if ((descr->GetMinRelaxedHTMLVersion() != -1) && (descr->GetMinRelaxedHTMLVersion() <= htmlHandler->GetRelaxedHTMLVersion()))
        {
            // Continue processing if we're relaxed about version constraints
        }
        else
            return html;
    }

    bool isStartTag = richObj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes");
    // Automatically correct span or speech tag that overlaps multiple paragraphs
    if (tag == wxT("span") || tag == wxT("speech") || tag == wxT("pause"))
    {
        if (tag == wxT("speech") || tag == wxT("pause"))
            tag = wxT("span");

        wxRichTextField* startTag = NULL;
        wxRichTextField* endTag = NULL;
        if (isStartTag)
        {
            startTag = wxDynamicCast(richObj, wxRichTextField);
            endTag = wxRichTextHTMLElementTemplate::FindEndTagById(startTag);
        }
        else
        {
            endTag = wxDynamicCast(richObj, wxRichTextField);
            startTag = wxRichTextHTMLElementTemplate::FindStartTagById(endTag);
        }
        if (startTag && endTag && RichTextUtilities::TagsEncloseMultipleParagraphs(startTag, endTag))
        {
            tag = wxT("div");
        }
    }

    if (isStartTag || !descr->GetNeedsEndTag())
    {
        html << GenerateTagStart(descr, richObj, tag, flags, buffer, htmlHandler, descr->GetSelfClosing());

        if (!descr->GetNeedsEndTag())
        {
            // We don't have an explicit end tag. But if we have a button, for example,
            // we'll need to enclose the label inbetween the tags, so we'll need to call
            // custom code here.
            if (!descr->GetSelfClosing())
                html << wxT("</") << tag << wxT(">");
        }
        else
        {
            htmlHandler->PushObjectTag(tag);
        }
    }
    else
    {
        wxString poppedTag = htmlHandler->PopObjectTag();
        //wxASSERT(poppedTag == tag);

        html << wxT("</") << tag << wxT(">");
    }

    // In case we modified them to control style output for special tags
    htmlHandler->SetAllowedParagraphAttributes(allowedAttributes);

    // If we're outside a paragraph, emit a newline to separate it out from other content.
    if (descr && ((descr->GetParseProperties() & wxRichTextHTMLTagDescription::TagParse_OutsidePara) ||
        descr->GetNeedsWhiteSpaceAfter()))
    {
        html << wxT("\n");
    }

    return html;
}

// Generate HTML at the end of the object
wxString wxRichTextHTMLElementTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

wxString wxRichTextHTMLElementTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer*, wxRichTextODTHandler* odtHandler) const
{
    wxString content;

    wxString tag = richObj->GetProperties().GetPropertyString(wxT("ActualTag"));
    if (tag == wxT("wbr"))
    {
        wxChar ch = (wxChar) 8203;
        content << ch;
    }

    return content;
}

// Generate ODT at the end of the object
wxString wxRichTextHTMLElementTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate SSML at the start of the object
wxString wxRichTextHTMLElementTemplate::GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const
{
    wxString content = ssmlHandler->GenerateSSMLTagStart(this, obj, richObj, flags, buffer);
    return content;
}

// Get bookmarks defined by this object, if any
bool wxRichTextHTMLElementTemplate::GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const
{
    wxString bookmark = obj.GetProperties().FindPropertyValueString(wxT("Bookmark"));
    if (!bookmark.IsEmpty())
    {
        bookmarks.Add(bookmark);
        return true;
    }
    else
        return false;
}

wxString wxRichTextHTMLElementTemplate::GetPropertiesMenuLabel(wxRichTextObject* obj) const
{
    wxString tagName = obj->GetProperties().GetPropertyString(wxT("Tag"));
    if (!tagName.IsEmpty())
    {
        return wxString(wxT("&")) + tagName.Mid(0, 1).Upper() + tagName.Mid(1);
    }
    else
        return _("&Tag");
}

// Returns @true if a tooltip can be shown for this object.
bool wxRichTextHTMLElementTemplate::CanShowTooltip(wxRichTextObject* obj) const
{
    wxColour bgColour(wxT("#FEFFBB"));
    wxColour fgColour(*wxBLACK);
   return (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes") && !GetTooltipHTML(obj, bgColour, fgColour).IsEmpty());
}

// Returns tooltip HTML for this object.
wxString wxRichTextHTMLElementTemplate::GetTooltipHTML(wxRichTextObject* obj, const wxColour& bgColour, const wxColour& fgColour) const
{
    wxArrayString propertyNames, propertyValues;
    wxRichTextHTMLPropertyDescriptionRegistry* reg = wxRichTextHTMLPropertyDescriptionRegistry::Get();
    if (!reg)
        return wxEmptyString;

    size_t i;
    for (i = 0; i < obj->GetProperties().GetCount(); i++)
    {
        const wxVariant& var(obj->GetProperties()[i]);
        wxString value = var.MakeString();
        if (!value.IsEmpty())
        {
            if (var.GetType() == wxT("bool"))
            {
                if (var.GetBool())
                    value = wxT("true");
                else
                    value = wxEmptyString; // wxT("false"); // Assume false is the default
            }

            if (!value.IsEmpty())
            {
                wxString name = var.GetName();
                int idx = reg->Find(name);

                if (idx != wxNOT_FOUND)
                {
                    propertyNames.Add(name);
                    propertyValues.Add(value);
                }
            }
        }
    }

    if (propertyValues.GetCount() == 0)
        return wxEmptyString;

    wxString html;
    html << CreateTooltipHTMLHeader(bgColour, fgColour);
    // #FEFFBB
    html << 
    html << wxT("<font size=-1>");
    html << wxT("<table cellpadding=1 cellspacing=1>\n");

    for (i = 0; i < propertyValues.GetCount(); i++)
    {
        wxString value = propertyValues[i];
        if (value.Length() > 200)
            value = value.Mid(0, 200) + wxT("...");
        DataUtilities::ConvertTextToHTML(value);
        html << wxT("<tr>");
        html << wxT("<td>") << propertyNames[i] << wxT(":</td><td><b>") << value << wxT("</b></td>");
        html << wxT("</tr>");
    }

    html << wxT("</table>");
    html << wxT("</font>");

    html << wxT("</body></html>");

    return html;
}

#endif
    // wxUSE_RICHTEXT_ELEMENTS

IMPLEMENT_CLASS(wxRichTextHTMLPropertyData, wxPropertyEditorData)

wxRichTextHTMLPropertyData::wxRichTextHTMLPropertyData()
{
    m_richTextObject = NULL;
}

wxRichTextHTMLPropertyData::~wxRichTextHTMLPropertyData()
{
}

void wxRichTextHTMLPropertyData::Copy(const wxRichTextHTMLPropertyData& data)
{
    m_properties = data.m_properties;
    m_richTextObject = data.m_richTextObject;
}

/// Apply the property.
bool wxRichTextHTMLPropertyData::ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh)
{
    return true;
}

/// Can we edit this property?
bool wxRichTextHTMLPropertyData::CanEditProperty(wbProperty* prop)
{
    return true;
}

/// Can we edit this property with a detailed editor?
bool wxRichTextHTMLPropertyData::CanEditPropertyDetails(wbProperty* prop)
{
    if (wxRichTextHTMLPropertyDescriptionRegistry::Get())
        return wxRichTextHTMLPropertyDescriptionRegistry::Get()->CanEditPropertyDetails(*this, prop);
    else
        return wxPropertyEditorData::CanEditPropertyDetails(prop);
}

/// Edit property details
bool wxRichTextHTMLPropertyData::EditPropertyDetails(wxWindow* parentWindow, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue)
{
    if (wxRichTextHTMLPropertyDescriptionRegistry::Get())
        return wxRichTextHTMLPropertyDescriptionRegistry::Get()->EditPropertyDetails(*this, parentWindow, prop, oldValue, newValue);
    else
        return wxPropertyEditorData::CanEditPropertyDetails(prop);
}

/// The default property
wxString wxRichTextHTMLPropertyData::GetDefaultProperty()
{
    return wxEmptyString;
}

/// Notification that the properties have been modified
void wxRichTextHTMLPropertyData::Modify()
{
#if 0
    joProject* project = wxDynamicCast(pxGetProjectManager().GetSelectedProject(), joProject);
    if (project)
    {
        project->SetIndexModified(true, true /* refresh titles */);
    }
#endif
}

#ifdef wxHAVE_RICHTEXT2
// This works for both HTML attributes and CSS properties; the calling code will use the appropriate
// syntax (attrName="attrValue" or attrName:attrProperty;)
bool wxRichTextPhonemePropertyCodeGenerator::Generate(const wxRichTextHTMLPropertyDescription& propertyDescr, wxRichTextHTMLAdvHandler* htmlHandler, const wxRichTextProperties& properties,
    const wxVariant& propertyValue, wxString& name, wxString& value)
{
    if (propertyValue.IsNull() || propertyValue.GetString().IsEmpty())
        return false;
    
    wxString phoneme = properties.GetPropertyString(wxT("Phoneme"));
    wxString alphabet = properties.GetPropertyString(wxT("Alphabet"));

    wxArrayString phonemes, alphabets;
    if (htmlHandler->GetValidPhonemes(phoneme, alphabet, phonemes, alphabets) && phonemes.GetCount() > 0)
    {
        wxString p = phonemes[0];
        wxString a = alphabets[0];

        name = propertyDescr.GetHTMLName();

        if (propertyDescr.GetHTMLName() == wxT("ssml:ph"))
            value = p;
        else
            value = a;

        return true;
    }
    else
        return false;
}
#endif

#endif
  // wxHAVE_RICHTEXT2

