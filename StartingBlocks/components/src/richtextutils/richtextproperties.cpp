/////////////////////////////////////////////////////////////////////////////
// Name:        richtextimageproperties.cpp
// Purpose:     
// Author:      Julian Smart
// Modified by: 
// Created:     27/08/2010 05:26:15
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/paper.h"
#include "wx/xml/xml.h"
#include "wx/sstream.h"
#include "wx/richtext/richtextxml.h"
#include "datautils/datautils.h"
#include "variantutils/variantutils.h"

#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextproperties.h"
#include "richtextutils/richtextspecial.h"
#include "wx/arrimpl.cpp"

#if wxCHECK_VERSION(2,9,0)
#define wxXmlProperty wxXmlAttribute
#else
#define HasAttribute HasProp
#endif

#if 0
static void wxConvertTextToHTML(wxString& str)
{
    // Try to auto-detect HTML
    if (!str.Matches(wxT("*&??;*")) && !str.Matches(wxT("&???;*")))
    {
        str.Replace(wxT("&"), wxT("&amp;"));
        str.Replace(wxT("<"), wxT("&lt;"));
        str.Replace(wxT(">"), wxT("&gt;"));
    }
}

static wxString wxTextToHTML(const wxString& str)
{
    wxString s(str);
    wxConvertTextToHTML(s);
    return s;
}
#endif

/*
 * wxRichTextElementInstance
 * A single instance of an element: consists of attribute/value pairs
 */

void wxRichTextElementInstance::Init()
{
}

void wxRichTextElementInstance::Copy(const wxRichTextElementInstance& inst)
{
    m_attributes = inst.m_attributes;
}

bool wxRichTextElementInstance::operator==(const wxRichTextElementInstance& inst) const
{
    if (m_attributes.GetCount() != inst.m_attributes.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_attributes.GetCount(); i++)
        if (!((*this)[i] == inst[i]))
            return false;

    return true;
}

void wxRichTextElementInstance::SetAttributeValue(const wxString& name, const wxString& value, const wxArrayString& choices)
{
    wxVariant* var = FindAttribute(name);
    if (var)
        (*var) = value;
    else
        m_attributes.AddProperty(new wbProperty(name, value));

    if (choices.GetCount() > 0)
    {
        wbProperty* prop = GetProperties().FindProperty(name);
        if (prop)
            prop->SetChoices(choices);
    }
}

void wxRichTextElementInstance::SetAttributeValue(const wxVariant& value)
{
    wxVariant* var = FindAttribute(value.GetName());
    if (var)
        (*var) = value;
    else
        m_attributes.AddProperty(new wbProperty(wxEmptyString, value));
}

wxVariant wxRichTextElementInstance::GetAttributeValue(const wxString& name) const
{
    wxVariant* var = FindAttribute(name);
    if (var)
        return *var;
    else
        return wxNullVariant;
}

bool wxRichTextElementInstance::RemoveAttribute(size_t i)
{
    m_attributes.DeleteProperty(i);
    return true;
}

wxVariant* wxRichTextElementInstance::FindAttribute(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_attributes.GetCount(); i++)
        if (((*this)[i].GetName() == name))
            return (wxVariant*) & GetAttribute(i);

    return NULL;
}

wxVariant* wxRichTextElementInstance::FindOrCreateAttribute(const wxString& name)
{
    wxVariant* v = FindAttribute(name);
    if (!v)
    {
        m_attributes.AddProperty(new wbProperty(name, wxString()));
        v = (wxVariant*) & GetAttribute(GetCount()-1);
    }
    return v;
}

WX_DEFINE_OBJARRAY(wxRichTextElementInstanceArray);
WX_DEFINE_OBJARRAY(wxRichTextElementArray);

/*
 * wxRichTextElement
 * A named element, with one or more instances
 */

void wxRichTextElement::Init()
{
    wxRichTextElementInstance inst;
    inst.SetAttributeValue(wxT("Value"), wxEmptyString);

    m_instances.Add(inst);

    m_enabled = true;
}

void wxRichTextElement::Copy(const wxRichTextElement& element)
{
    m_instances = element.m_instances;
    m_name = element.m_name;
    m_displayName = element.m_displayName;
    m_enabled = element.m_enabled;
}

bool wxRichTextElement::operator==(const wxRichTextElement& element) const
{
    if (m_name != element.m_name)
        return false;
    if (m_displayName != element.m_displayName)
        return false;
    if (m_enabled != element.m_enabled)
        return false;
    if (GetCount() != element.GetCount())
        return false;

    size_t i;
    for (i = 0 ; i < m_instances.GetCount(); i++)
        if (!(m_instances[i] == element.m_instances[i]))
            return false;

    return true;
}

void wxRichTextElement::AddInstance(const wxRichTextElementInstance& instance)
{
    m_instances.Add(instance);
}

bool wxRichTextElement::RemoveInstance(size_t i)
{
    m_instances.RemoveAt(i);
    return true;
}

// Create at least one instance
void wxRichTextElement::InitializeInstances()
{
    if (GetCount() == 0)
    {
        wxRichTextElementInstance inst;
        inst.SetAttributeValue(wxT("Value"), wxEmptyString);
        m_instances.Add(inst);
    }
}

// Get default value (Value of first instance)
wxString wxRichTextElement::GetDefaultValue() const
{
    if (GetCount() > 0)
    {
        wxVariant v(GetInstance(0).GetAttributeValue(wxT("Value")));
        return v.GetString();
    }
    else
        return wxEmptyString;
}

// Get all non-empty values
wxArrayString wxRichTextElement::GetValues() const
{
    wxArrayString values;
    size_t j;
    for (j = 0; j < GetCount(); j++)
    {
        const wxRichTextElementInstance& inst = GetInstance(j);
        wxString value(inst.GetAttributeValue(wxT("Value")).GetString());
        if (!value.IsEmpty())
            values.Add(value);
    }

    return values;
}

// Get combined string value from all instances
wxString wxRichTextElement::GetCombinedValue(const wxString& separator, bool useAnd) const
{
    wxArrayString values(GetValues());
    if (values.GetCount() == 0)
        return wxEmptyString;
    else
    {
        wxString value;
        size_t i;
        for (i = 0; i < values.GetCount(); i++)
        {
            if ((i > 0) && (i == (values.GetCount()-1)) && useAnd)
                value += wxT(" and ");
            else if ((i > 0) && (i == (values.GetCount()-1)))
            {
                value += separator;
                if (separator != wxT("\n"))
                    value += wxT(" ");
            }

            value += values[i];
        }
        return value;
    }
}

// Get the variant corresponding to the default value
wxVariant* wxRichTextElement::GetDefaultValueVariant()
{
    InitializeInstances();

    return GetInstance(0).FindOrCreateAttribute(wxT("Value"));
}

// Set default value (Value of first instance)
void wxRichTextElement::SetDefaultValue(const wxString& value)
{
    InitializeInstances();

    GetInstance(0).SetAttributeValue(wxT("Value"), value);
}

// Get the first attribute matching this name
wxString wxRichTextElement::GetAttributeValue(const wxString& name) const
{
    size_t j;
    for (j = 0; j < GetCount(); j++)
    {
        const wxRichTextElementInstance& inst = GetInstance(j);
        wxString attrValue(inst.GetAttributeValue(name).GetString());
        if (!attrValue.IsEmpty())
            return attrValue;
    }
    return wxEmptyString;
}

// Set the first instance's attribute
void wxRichTextElement::SetAttributeValue(const wxString& name, const wxString& value)
{
    if (GetCount() == 0)
        InitializeInstances();

    GetInstance(0).SetAttributeValue(name, value);
}

void wxRichTextElement::SetAttributeValue(const wxVariant& value)
{
    if (GetCount() == 0)
        InitializeInstances();

    GetInstance(0).SetAttributeValue(value);
}

bool wxRichTextDocumentDetailedProperties::operator==(const wxRichTextDocumentDetailedProperties& props) const
{
    if (m_elements.GetCount() != props.m_elements.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_elements.GetCount(); i++)
    {
        if (!(m_elements[i] == props.m_elements[i]))
            return false;
    }
    return true;
}

wxRichTextElement* wxRichTextDocumentDetailedProperties::FindElement(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_elements.GetCount(); i++)
    {
        if (m_elements[i].GetName() == name)
            return & m_elements[i];
    }
    return NULL;
}

wxRichTextElement* wxRichTextDocumentDetailedProperties::FindOrCreateElement(const wxString& name)
{
    wxRichTextElement* element = FindElement(name);
    if (!element)
    {
        wxRichTextElement el;
        el.SetName(name);
        m_elements.Add(el);
        element = & m_elements[m_elements.GetCount()-1];
    }
    return element;
}

// Get the simple string value
wxString wxRichTextDocumentDetailedProperties::GetValue(const wxString& name, const wxString& propName) const
{
    wxRichTextElement* element = FindElement(name);
    if (element)
        return element->GetAttributeValue(propName);
    else
        return wxEmptyString;
}

// Set the simple string value
void wxRichTextDocumentDetailedProperties::SetValue(const wxString& name, const wxString& value, const wxString& propName)
{
    wxRichTextElement* element = FindOrCreateElement(name);
    element->SetAttributeValue(propName, value);
}

// Set the variant value
void wxRichTextDocumentDetailedProperties::SetValue(const wxVariant& value, const wxString& propName)
{
    wxRichTextElement* element = FindOrCreateElement(value.GetName());
    element->SetAttributeValue(propName, value);
}

/*
 * Specification of page and document properties
 */

void wxRichTextDocumentProperties::Init()
{
    m_hasPageMargins = false;
    m_pageMarginLeft = 2;
    m_pageMarginRight = 2;
    m_pageMarginTop = 2;
    m_pageMarginBottom = 2;

    // Header and footer
    m_hasHeader = false;
    m_hasFooter = false;

    m_language = wxT("en-GB");
    m_paperSize = wxPAPER_A4;
    m_customPaperWidth = 0;
    m_customPaperHeight = 0;

    m_mirrorMargins = false;
}

void wxRichTextDocumentProperties::Copy(const wxRichTextDocumentProperties& properties)
{
    m_detailedProperties = properties.m_detailedProperties;

    m_hasPageMargins = properties.m_hasPageMargins;
    m_pageMarginLeft = properties.m_pageMarginLeft;
    m_pageMarginRight = properties.m_pageMarginRight;
    m_pageMarginTop = properties.m_pageMarginTop;
    m_pageMarginBottom = properties.m_pageMarginBottom;

    m_hasHeader = properties.m_hasHeader;
    m_hasFooter = properties.m_hasFooter;
    m_headerText = properties.m_headerText;
    m_footerText = properties.m_footerText;
    m_headerStyle = properties.m_headerStyle;
    m_footerStyle = properties.m_footerStyle;

    m_defaultStyle = properties.m_defaultStyle;

    m_language = properties.m_language;
    m_generator = properties.m_generator;
    m_author = properties.m_author;
    m_title = properties.m_title;
    m_subject = properties.m_subject;
    m_description = properties.m_description;
    m_keywords = properties.m_keywords;

    m_notes = properties.m_notes;
    m_originalCreator = properties.m_originalCreator;
    m_lastModifiedBy = properties.m_lastModifiedBy;
    m_createdDate = properties.m_createdDate;
    m_lastModifiedDate = properties.m_lastModifiedDate;
    m_documentVersion = properties.m_documentVersion;
    m_tags = properties.m_tags;

    m_paperSize = properties.m_paperSize;
    m_customPaperWidth = properties.m_customPaperWidth;
    m_customPaperHeight = properties.m_customPaperHeight;

    m_mirrorMargins = properties.m_mirrorMargins;
}

bool wxRichTextDocumentProperties::operator==(const wxRichTextDocumentProperties& properties) const
{
    if (!(m_detailedProperties == properties.m_detailedProperties))
        return false;

    return (
        m_hasPageMargins == properties.m_hasPageMargins &&
        m_pageMarginLeft == properties.m_pageMarginLeft &&
        m_pageMarginRight == properties.m_pageMarginRight &&
        m_pageMarginTop == properties.m_pageMarginTop &&
        m_pageMarginBottom == properties.m_pageMarginBottom &&

        m_hasHeader == properties.m_hasHeader &&
        m_hasFooter == properties.m_hasFooter &&
        m_headerText == properties.m_headerText &&
        m_footerText == properties.m_footerText &&
        m_headerStyle == properties.m_headerStyle &&
        m_footerStyle == properties.m_footerStyle &&

        m_defaultStyle == properties.m_defaultStyle &&

        m_language == properties.m_language &&
        m_generator == properties.m_generator &&
        m_author == properties.m_author &&
        m_title == properties.m_title &&
        m_subject == properties.m_subject &&
        m_description == properties.m_description &&
        m_keywords == properties.m_keywords &&

        m_notes == properties.m_notes &&
        m_originalCreator == properties.m_originalCreator &&
        m_lastModifiedBy == properties.m_lastModifiedBy &&
        m_createdDate == properties.m_createdDate &&
        m_lastModifiedDate == properties.m_lastModifiedDate &&
        m_documentVersion == properties.m_documentVersion &&
        m_tags == properties.m_tags &&

        m_paperSize == properties.m_paperSize &&
        m_customPaperWidth == properties.m_customPaperWidth &&
        m_customPaperHeight == properties.m_customPaperHeight &&

        m_mirrorMargins == properties.m_mirrorMargins
        );
}

bool wxRichTextDocumentProperties::GetPaperSize(float& width, float& height) const
{
    width = float(21.0);
    height = float(29.7);

    if (m_customPaperWidth > 0 && m_customPaperHeight > 0)
    {
        // tenths of a mm to cm
        width = float(m_customPaperWidth) / 100.0;
        height = float(m_customPaperHeight) / 100.0;
        return true;
    }
    else if (m_paperSize != wxPAPER_NONE)
    {
        wxSize sz = wxThePrintPaperDatabase->GetSize(m_paperSize);
        if (sz != wxSize(0,0))
        {
            width = float(sz.x) / 100.0;
            height = float(sz.y) / 100.0;

            return true;
        }
    }

    return false;
}

// Get content size in cm once page margins are taken into account
bool wxRichTextDocumentProperties::GetContentSize(float& width, float& height) const
{
    GetPaperSize(width, height);
    width = width - float(m_pageMarginLeft)/10.0 - float(m_pageMarginRight)/10.0;
    height = height - float(m_pageMarginTop)/10.0 - float(m_pageMarginBottom)/10.0;

    return true;
}

/*
    Typical properties in a DOCX core properties file (core.xml):

    dc:subject, dc:title, dc:creator, dc:keywords, dc:description, dc:keywords, dcterms:created,
    cp:lastModifiedBy, cp:revision, dcterms:modified

  <?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<cp:coreProperties xmlns:cp="http://schemas.openxmlformats.org/package/2006/metadata/core-properties"
  xmlns:dc="http://purl.org/dc/elements/1.1/" xmlns:dcterms="http://purl.org/dc/terms/" xmlns:dcmitype="http://purl.org/dc/dcmitype/"
  xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance">

  <dc:title>This is a test for DOCX import</dc:title>
  <dc:subject></dc:subject>
  <dc:creator>Julian Smart</dc:creator>
  <cp:keywords></cp:keywords>
  <dc:description></dc:description>
  <cp:lastModifiedBy>Julian Smart</cp:lastModifiedBy>
  <cp:revision>8</cp:revision>
  <dcterms:created xsi:type="dcterms:W3CDTF">2012-08-09T08:55:00Z</dcterms:created>
  <dcterms:modified xsi:type="dcterms:W3CDTF">2012-08-10T17:39:00Z</dcterms:modified>

  </cp:coreProperties>

*/

bool wxRichTextDocumentProperties::ParseDOCXDocumentProperties(wxXmlNode* parent)
{
    // Should now be done in application because we may need to also parse custom properties.
//    m_detailedProperties.Clear();

    wxXmlNode* node = parent->GetChildren();
    while (node)
    {
        wxString name = node->GetName();

        wxRichTextElement* element = m_detailedProperties.FindOrCreateElement(name);
        wxXmlProperty* p = node->GetAttributes();
        while (p)
        {
            element->SetAttributeValue(p->GetName(), p->GetValue());
            p = p->GetNext();
        }

        // Now get the value, if any
        wxString value;
        wxXmlNode* child = node->GetChildren();
        while (child)
        {
            if (child->GetType() == wxXML_TEXT_NODE)
                value += child->GetContent();
            child = child->GetNext();
        }

        if (!value.IsEmpty())
            element->SetAttributeValue(wxT("Value"), value);

        node = node->GetNext();
    }

    m_originalCreator = m_detailedProperties.GetValue(wxT("dc:creator"));
    m_author = m_detailedProperties.GetValue(wxT("cp:lastModifiedBy"));
    m_documentVersion = m_detailedProperties.GetValue(wxT("cp:revision"));

    if (m_author.IsEmpty() && !m_originalCreator.IsEmpty())
        m_author = m_originalCreator;

    m_title = m_detailedProperties.GetValue(wxT("dc:title"));
    m_subject = m_detailedProperties.GetValue(wxT("dc:subject"));
    m_keywords = m_detailedProperties.GetValue(wxT("cp:keywords"));
    m_description = m_detailedProperties.GetValue(wxT("dc:description"));
    m_createdDate = m_detailedProperties.GetValue(wxT("dcterms:created"));
    m_lastModifiedDate = m_detailedProperties.GetValue(wxT("dcterms:modified"));

    return true;
}

/*
  Parse custom properties.
  Pass the <Properties> top node of the custom.xml file.
<Properties xmlns="http://schemas.openxmlformats.org/officeDocument/2006/custom-properties" xmlns:vt="http://schemas.openxmlformats.org/officeDocument/2006/docPropsVTypes">
  <property fmtid="{D5CDD505-2E9C-101B-9397-08002B2CF9AE}" pid="2" name="My custom text field 1">
    <vt:lpwstr>My value</vt:lpwstr>
  </property>
  <property fmtid="{D5CDD505-2E9C-101B-9397-08002B2CF9AE}" pid="3" name="My custom number field 2">
    <vt:i4>22</vt:i4>
  </property>
  <property fmtid="{D5CDD505-2E9C-101B-9397-08002B2CF9AE}" pid="4" name="Bool field">
    <vt:bool>true</vt:bool>
  </property>
</Properties>

*/

bool wxRichTextDocumentProperties::ParseDOCXCustomDocumentProperties(wxXmlNode* parent)
{
    wxXmlNode* node = parent->GetChildren();
    while (node)
    {
        if (node->GetName() == wxT("property"))
        {
            wxString name = node->GetAttribute(wxT("name"), wxEmptyString);
            if (!name.IsEmpty())
            {
                wxString type;
                wxString value;
                wxXmlNode* child = node->GetChildren();
                while (child)
                {
                    if (child->GetName().BeforeFirst(wxT(':')) == wxT("vt"))
                    {
                        type = child->GetName();

                        // Now get the value, if any
                        wxXmlNode* vNode = child->GetChildren();
                        while (vNode)
                        {
                            if (vNode->GetType() == wxXML_TEXT_NODE)
                                value += vNode->GetContent();
                            vNode = vNode->GetNext();
                        }
                    }
                    child = child->GetNext();
                }
                wxRichTextElement element(name);
                element.SetAttributeValue(wxT("Value"), value);
                element.SetAttributeValue(wxT("custom-type"), type);
                m_detailedProperties.m_elements.Add(element);
            }
        }
        node = node->GetNext();
    }
    return true;
}

/*
<office:document-meta xmlns:meta="urn:oasis:names:tc:opendocument:xmlns:meta:1.0" xmlns:office="urn:oasis:names:tc:opendocument:xmlns:office:1.0" xmlns:grddl="http://www.w3.org/2003/g/data-view#" xmlns:ooo="http://openoffice.org/2004/office" xmlns:xlink="http://www.w3.org/1999/xlink" xmlns:dc="http://purl.org/dc/elements/1.1/" office:version="1.2">
  <office:meta>
    <dc:title>My document title</dc:title>
    <dc:subject>My subject</dc:subject>
    <meta:initial-creator>Julian Smart;A.N.Other</meta:initial-creator>
    <meta:keyword>taggy</meta:keyword>
    <dc:description>Hello, these are my comments.</dc:description>
    <dc:creator>Julian Smart</dc:creator>
    <meta:editing-cycles>2</meta:editing-cycles>
    <meta:creation-date>2020-04-23T10:51:00</meta:creation-date>
    <dc:date>2020-04-23T10:51:00</dc:date>
    <meta:editing-duration>P0D</meta:editing-duration>
    <meta:generator>LibreOffice/6.4.1.2$Windows_X86_64 LibreOffice_project/4d224e95b98b138af42a64d84056446d09082932</meta:generator>
    <meta:document-statistic meta:table-count="0" meta:image-count="0" meta:object-count="0" meta:page-count="1" meta:paragraph-count="1" meta:word-count="2" meta:character-count="8" meta:non-whitespace-character-count="7" />
    <meta:user-defined meta:name="AppVersion">14.0000</meta:user-defined>
    <meta:user-defined meta:name="Bool field" meta:value-type="boolean">true</meta:user-defined>
    <meta:user-defined meta:name="Company">Anthemion Software</meta:user-defined>
    <meta:user-defined meta:name="DocSecurity" meta:value-type="float">0</meta:user-defined>
    <meta:user-defined meta:name="HyperlinkBase" meta:value-type="string">funky</meta:user-defined>
    <meta:user-defined meta:name="HyperlinksChanged" meta:value-type="boolean">false</meta:user-defined>
    <meta:user-defined meta:name="LinksUpToDate" meta:value-type="boolean">false</meta:user-defined>
    <meta:user-defined meta:name="Manager" meta:value-type="string">My boss;Another boss</meta:user-defined>
    <meta:user-defined meta:name="My custom number field 2" meta:value-type="float">22</meta:user-defined>
    <meta:user-defined meta:name="My custom text field 1" meta:value-type="string">My value</meta:user-defined>
    <meta:user-defined meta:name="ScaleCrop" meta:value-type="boolean">false</meta:user-defined>
    <meta:user-defined meta:name="ShareDoc" meta:value-type="boolean">false</meta:user-defined>
    <meta:user-defined meta:name="category" meta:value-type="string">This is a category</meta:user-defined>
    <meta:user-defined meta:name="contentStatus" meta:value-type="string">My status</meta:user-defined>
    <meta:template xlink:type="simple" xlink:actuate="onRequest" xlink:title="Normal.dotm" xlink:href="" />
  </office:meta>
</office:document-meta>

*/

bool wxRichTextDocumentProperties::ParseODTCustomDocumentProperties(wxXmlNode* parent)
{
    wxXmlNode* node = parent->GetChildren();
    while (node)
    {
        if (node->GetName() == wxT("meta:user-defined"))
        {
            wxString name = node->GetAttribute(wxT("meta:name"), wxEmptyString);
            wxString type = node->GetAttribute(wxT("meta:value-type"), wxEmptyString);
            if (type.IsEmpty())
                type = wxT("string");
            if (!name.IsEmpty())
            {
                wxString value;
                wxXmlNode* child = node->GetChildren();
                while (child)
                {
                    if (child->GetType() == wxXML_TEXT_NODE)
                        value += child->GetContent();
                    child = child->GetNext();
                }

                if (name == wxT("Tags"))
                {
                    m_tags = value;
                }
                else
                {
                    wxRichTextElement element(name);
                    element.SetAttributeValue(wxT("Value"), value);
                    element.SetAttributeValue(wxT("custom-type"), type);
                    m_detailedProperties.m_elements.Add(element);
                }
            }
        }
        node = node->GetNext();
    }
    return true;
}

#ifdef wxHAVE_RICHTEXT2

void wxRichTextHeaderFooterStyle::Init()
{
    m_enabled = false;
    m_autoFitHeight = true;
    m_sameFirst = true;
    m_sameLeftRight = true;
}

void wxRichTextHeaderFooterStyle::Copy(const wxRichTextHeaderFooterStyle& style)
{
    m_attr = style.m_attr;
    m_enabled = style.m_enabled;
    m_autoFitHeight = style.m_autoFitHeight;
    m_sameFirst = style.m_sameFirst;
    m_sameLeftRight = style.m_sameLeftRight;
}

bool wxRichTextHeaderFooterStyle::operator==(const wxRichTextHeaderFooterStyle& style) const
{
    return (m_attr == style.m_attr &&
            m_autoFitHeight == style.m_autoFitHeight &&
            m_sameFirst == style.m_sameFirst &&
            m_sameLeftRight == style.m_sameLeftRight &&
            m_enabled == style.m_enabled);
}

WX_DEFINE_OBJARRAY(wxRichTextPageLayoutStyleArray);

void wxRichTextPageLayoutStyle::Init()
{
    m_paperSize = wxPAPER_A4;
    m_layoutMode = LayoutMode_RightAndLeft;
    m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_ARABIC;

	// Set to none so that we won't apply it to the project properties
	// if not explicitly set, otherwise sections that don't specify it
	// may influence the project's settings.
	m_footnoteNumberingStyle = wxTEXT_ATTR_BULLET_STYLE_NONE;
	m_endnoteNumberingStyle = wxTEXT_ATTR_BULLET_STYLE_NONE;

    m_startNumber = 1;
    m_specifyStartNumber = false;
    m_registerTrue = false;
}

void wxRichTextPageLayoutStyle::Copy(const wxRichTextPageLayoutStyle& style)
{
    m_paperSize = style.m_paperSize;
    m_paperSizeName = style.m_paperSizeName;
    m_pageSize = style.m_pageSize;
    m_name = style.m_name;
    m_headerStyle = style.m_headerStyle;
    m_footerStyle = style.m_footerStyle;
    m_layoutMode = style.m_layoutMode;
    m_numberingStyle = style.m_numberingStyle;
    m_footnoteNumberingStyle = style.m_footnoteNumberingStyle;
    m_endnoteNumberingStyle = style.m_endnoteNumberingStyle;

    m_startNumber = style.m_startNumber;
    m_specifyStartNumber = style.m_specifyStartNumber;
    m_registerTrue = style.m_registerTrue;
    m_registerTrueParagraphStyle = style.m_registerTrueParagraphStyle;
}

bool wxRichTextPageLayoutStyle::operator==(const wxRichTextPageLayoutStyle& style) const
{
    return (EqExceptName(style) && 
            m_name == style.m_name
            );
}

bool wxRichTextPageLayoutStyle::EqExceptName(const wxRichTextPageLayoutStyle& style) const
{
    return (m_paperSize == style.m_paperSize && 
            m_paperSizeName == style.m_paperSizeName &&
            m_pageSize == style.m_pageSize &&
            m_layoutMode == style.m_layoutMode &&
            m_numberingStyle == style.m_numberingStyle &&
            m_footnoteNumberingStyle == style.m_footnoteNumberingStyle &&
            m_endnoteNumberingStyle == style.m_endnoteNumberingStyle &&
            m_startNumber == style.m_startNumber &&
            m_specifyStartNumber == style.m_specifyStartNumber &&
            m_headerStyle == style.m_headerStyle &&
            m_footerStyle == style.m_footerStyle &&
            m_registerTrue == style.m_registerTrue &&
            m_registerTrueParagraphStyle == style.m_registerTrueParagraphStyle
            );
}

/// Get paper size in cm
bool wxRichTextPageLayoutStyle::GetPaperSize(float& width, float& height) const
{
    width = float(21.0);
    height = float(29.7);

    if (m_pageSize.GetTextBoxAttr().GetWidth().IsValid() && m_pageSize.GetTextBoxAttr().GetWidth().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM &&
        m_pageSize.GetTextBoxAttr().GetHeight().IsValid() && m_pageSize.GetTextBoxAttr().GetHeight().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
    {
        // tenths of a mm to cm
        width = float(m_pageSize.GetTextBoxAttr().GetWidth().GetValue()) / 100.0;
        height = float(m_pageSize.GetTextBoxAttr().GetHeight().GetValue()) / 100.0;
        return true;
    }

    wxPrintPaperType* paperType = NULL;

    if (m_paperSize != wxPAPER_NONE)
        paperType = wxRichTextPaperUtilities::FindPaperType(m_paperSize);

    if (!paperType && !m_paperSizeName.IsEmpty())
        paperType = wxRichTextPaperUtilities::FindPaperType(m_paperSizeName);

    if (paperType)
    {
        wxSize sz = paperType->GetSize();
        if (sz != wxSize(0,0))
        {
            width = float(sz.x) / 100.0;
            height = float(sz.y) / 100.0;
        }
    }

    return false;
}

/// Get content size once page margins are taken into account
bool wxRichTextPageLayoutStyle::GetContentSize(float& width, float& height) const
{
    GetPaperSize(width, height);

    if (m_pageSize.GetTextBoxAttr().GetMargins().GetLeft().IsValid() && m_pageSize.GetTextBoxAttr().GetMargins().GetLeft().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
        width = width - float(m_pageSize.GetTextBoxAttr().GetMargins().GetLeft().GetValue())/100.0;
    if (m_pageSize.GetTextBoxAttr().GetMargins().GetRight().IsValid() && m_pageSize.GetTextBoxAttr().GetMargins().GetRight().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
        width = width - float(m_pageSize.GetTextBoxAttr().GetMargins().GetRight().GetValue())/100.0;

    if (m_pageSize.GetTextBoxAttr().GetMargins().GetTop().IsValid() && m_pageSize.GetTextBoxAttr().GetMargins().GetTop().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
        height = height - float(m_pageSize.GetTextBoxAttr().GetMargins().GetTop().GetValue())/100.0;
    if (m_pageSize.GetTextBoxAttr().GetMargins().GetBottom().IsValid() && m_pageSize.GetTextBoxAttr().GetMargins().GetBottom().GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
        height = height - float(m_pageSize.GetTextBoxAttr().GetMargins().GetBottom().GetValue())/100.0;

    return true;
}

/// Get a string with the dimension in cm
wxString wxRichTextPageLayoutStyle::GetCm(const wxTextAttrDimension& dim, const wxString& defaultValue)
{
    wxString str;
    if (dim.IsValid() && dim.GetUnits() == wxTEXT_ATTR_UNITS_TENTHS_MM)
    {
        float value = float(dim.GetValue()) / 100.0;
        str = DataUtilities::NormalizeDecimal(wxString::Format(wxT("%.3fcm"), value));
    }
#ifdef wxHAVE_RICHTEXT2
    else if (dim.IsValid() && dim.GetUnits() != wxTEXT_ATTR_UNITS_PERCENTAGE)
    {
        wxTextAttrDimensionConverter converter(72);
        float value = float(converter.GetTenthsMM(dim) / 100.0);
        str = DataUtilities::NormalizeDecimal(wxString::Format(wxT("%.3fcm"), value));        
    }
#endif
    else
        str = defaultValue;
    return str;
}

WX_DEFINE_OBJARRAY(wxRichTextMasterPageStyleArray);

void wxRichTextMasterPageStyle::Init()
{
}

void wxRichTextMasterPageStyle::Copy(const wxRichTextMasterPageStyle& style)
{
    m_name = style.m_name;
    m_nextStyleName = style.m_nextStyleName;
    m_pageLayoutName = style.m_pageLayoutName;
    m_header.wxRichTextParagraphLayoutBox::Copy(style.m_header);
    m_headerFirstPage.wxRichTextParagraphLayoutBox::Copy(style.m_headerFirstPage);
    m_headerLeftPage.wxRichTextParagraphLayoutBox::Copy(style.m_headerLeftPage);
    m_footer.wxRichTextParagraphLayoutBox::Copy(style.m_footer);
    m_footerFirstPage.wxRichTextParagraphLayoutBox::Copy(style.m_footerFirstPage);
    m_footerLeftPage.wxRichTextParagraphLayoutBox::Copy(style.m_footerLeftPage);
}

bool wxRichTextMasterPageStyle::operator==(const wxRichTextMasterPageStyle& style) const
{
    if (!(m_name == style.m_name &&
         m_nextStyleName == style.m_nextStyleName &&
         m_pageLayoutName == style.m_pageLayoutName))
    {
        return false;
    }

    if (!RichTextUtilities::BufferEq(& GetHeader(), & style.GetHeader()))
        return false;

    if (!RichTextUtilities::BufferEq(& GetHeaderFirstPage(), & style.GetHeaderFirstPage()))
        return false;

    if (!RichTextUtilities::BufferEq(& GetHeaderLeftPage(), & style.GetHeaderLeftPage()))
        return false;

    if (!RichTextUtilities::BufferEq(& GetFooter(), & style.GetFooter()))
        return false;

    if (!RichTextUtilities::BufferEq(& GetFooterFirstPage(), & style.GetFooterFirstPage()))
        return false;

    if (!RichTextUtilities::BufferEq(& GetFooterLeftPage(), & style.GetFooterLeftPage()))
        return false;

    return true;
}

void wxRichTextMasterPageStyle::SetHeader(const wxRichTextBuffer& buffer)
{
    m_header.wxRichTextParagraphLayoutBox::Copy(buffer);
}

void wxRichTextMasterPageStyle::SetHeaderFirstPage(const wxRichTextBuffer& buffer)
{
    m_headerFirstPage.wxRichTextParagraphLayoutBox::Copy(buffer);
}

void wxRichTextMasterPageStyle::SetHeaderLeftPage(const wxRichTextBuffer& buffer)
{
    m_headerLeftPage.wxRichTextParagraphLayoutBox::Copy(buffer);
}

void wxRichTextMasterPageStyle::SetFooter(const wxRichTextBuffer& buffer)
{
    m_footer.wxRichTextParagraphLayoutBox::Copy(buffer);
}

void wxRichTextMasterPageStyle::SetFooterFirstPage(const wxRichTextBuffer& buffer)
{
    m_footerFirstPage.wxRichTextParagraphLayoutBox::Copy(buffer);
}

void wxRichTextMasterPageStyle::SetFooterLeftPage(const wxRichTextBuffer& buffer)
{
    m_footerLeftPage.wxRichTextParagraphLayoutBox::Copy(buffer);
}

WX_DEFINE_OBJARRAY(wxRichTextSectionStyleArray);

void wxRichTextSectionStyle::Init()
{
    m_columnCount = 1;
    m_columnGap = 0;
}

void wxRichTextSectionStyle::Copy(const wxRichTextSectionStyle& style)
{
    m_columnCount = style.m_columnCount;
    m_columnGap = style.m_columnGap;
    m_name = style.m_name;
}

bool wxRichTextSectionStyle::operator==(const wxRichTextSectionStyle& style) const
{
    return (
        m_columnCount == style.m_columnCount &&
        m_columnGap == style.m_columnGap &&
        m_name == style.m_name
            );
}

WX_DEFINE_OBJARRAY(wxRichTextOutlineStyleItemArray);

void wxRichTextOutlineStyleItem::Init()
{
    m_paragraphStyle = wxT("Heading 1");
    m_level = 0;
    m_startAt = 1;
    m_showSubLevels = 0;
    m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_NONE;
}

void wxRichTextOutlineStyleItem::Copy(const wxRichTextOutlineStyleItem& item)
{
    m_level = item.m_level;
    m_startAt = item.m_startAt;
    m_showSubLevels = item.m_showSubLevels;
    m_numberingStyle = item.m_numberingStyle;
    m_separatorBefore = item.m_separatorBefore;
    m_separatorAfter = item.m_separatorAfter;
    m_characterStyle = item.m_characterStyle;
    m_paragraphStyle = item.m_paragraphStyle;
}

bool wxRichTextOutlineStyleItem::operator==(const wxRichTextOutlineStyleItem& item) const
{
    return (
        m_level == item.m_level &&
        m_startAt == item.m_startAt &&
        m_showSubLevels == item.m_showSubLevels &&
        m_numberingStyle == item.m_numberingStyle &&
        m_separatorBefore == item.m_separatorBefore &&
        m_separatorAfter == item.m_separatorAfter &&
        m_paragraphStyle == item.m_paragraphStyle &&
        m_characterStyle == item.m_characterStyle
    );
}

WX_DEFINE_OBJARRAY(wxRichTextOutlineStyleArray);

void wxRichTextOutlineStyle::Init()
{
    size_t i;
    for (i = 0; i < 10; i++)
    {
        wxRichTextOutlineStyleItem item;
        item.m_level = (i+1);
        item.m_paragraphStyle = wxString::Format(wxT("Heading %d"), item.m_level);
        item.m_showSubLevels = i+1;
        item.m_startAt = 1;
        item.m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_NONE;

#if 0
        if (i == 0)
        {
            item.m_separatorBefore = wxT("Chapter ");
            item.m_separatorAfter = wxT(" ");
        }
#endif

        m_items.Add(item);
    }
}

void wxRichTextOutlineStyle::Copy(const wxRichTextOutlineStyle& style)
{
    m_items = style.m_items;
    m_name = style.m_name;
}

bool wxRichTextOutlineStyle::operator==(const wxRichTextOutlineStyle& style) const
{
    if (m_name != style.m_name)
        return false;

    if (m_items.GetCount() != style.m_items.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        if (!(m_items[i] == style.m_items[i]))
            return false;
    }

    return true;
}

bool wxRichTextOutlineStyle::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write(m_name, wxT("outline-style-name"));
    helper.Write((int) m_items.GetCount(), wxT("outline-style-item-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        const wxRichTextOutlineStyleItem& item = m_items[i];
        helper.Write(item.m_paragraphStyle, wxT("outline-item-paragraph-style"));
        helper.Write(item.m_characterStyle, wxT("outline-item-character-style"));
        helper.Write(item.m_startAt, wxT("outline-item-start-at"));
        helper.Write(item.m_showSubLevels, wxT("outline-item-show-sublevels"));
        helper.Write(item.m_numberingStyle, wxT("outline-item-numbering-style"));
        helper.Write(item.m_separatorBefore, wxT("outline-item-separator-before"));
        helper.Write(item.m_separatorAfter, wxT("outline-item-separator-after"));
        helper.WriteEnd();
    }

    return true;
}

bool wxRichTextOutlineStyle::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    m_items.Clear();

    wxDataStreamHelper helper(stream, dataStream);
    wxVariant variant;

    int count = 0;
    while (helper.Read(variant))
    {
        wxString name = variant.GetName();

        if (name == wxT("outline-style-name"))
            m_name = variant.GetString();
        else if (name == wxT("outline-style-item-count"))
            count = variant.GetLong();

        variant.MakeNull();
    }

    int i;
    for (i = 0; i < count; i++)
    {
        wxRichTextOutlineStyleItem item;
        item.m_level = (i+1);

        while (helper.Read(variant))
        {
            wxString name = variant.GetName();
            if (name == wxT("outline-item-paragraph-style"))
                item.m_paragraphStyle = variant.GetString();
            else if (name == wxT("outline-item-character-style"))
                item.m_characterStyle = variant.GetString();
            else if (name == wxT("outline-item-start-at"))
                item.m_startAt = (int) variant.GetLong();
            else if (name == wxT("outline-item-show-sublevels"))
                item.m_showSubLevels = variant.GetLong();
            else if (name == wxT("outline-item-numbering-style"))
                item.m_numberingStyle = (int) variant.GetLong();
            else if (name == wxT("outline-item-separator-before"))
                item.m_separatorBefore = variant.GetString();
            else if (name == wxT("outline-item-separator-after"))
                item.m_separatorAfter = variant.GetString();
            variant.MakeNull();
        }

        m_items.Add(item);
    }

    return true;
}

// For a given paragraph style, find a level defined by this outline style, or
// return -1.
int wxRichTextOutlineStyle::FindLevelForStyle(const wxString& styleName) const
{
    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        // Can be pipe-separated strings or wildcard
        wxStringMatch match(m_items[i].m_paragraphStyle);
        if (match.Matches(styleName))
        //if (m_items[i].m_paragraphStyle == styleName)
            return (int) i;

        // Check for automatic styles based on this style
        if (styleName.Find(wxT('+')) != wxNOT_FOUND)
        {
            wxString s = styleName.BeforeFirst(wxT('+'));
            s.Trim(true); s.Trim(false);
            if (match.Matches(s))
            //if (m_items[i].m_paragraphStyle == s)
                return (int) i;
        }
    }
    return -1;
}

// Apply numbering to the attributes as bullet attributes
bool wxRichTextOutlineStyle::ApplyNumbering(wxRichTextAttr& attr, int level, wxArrayInt& levels) const
{
    if (level >= (int) m_items.GetCount())
        return false;

    const wxRichTextOutlineStyleItem& thisItem = m_items[level];

    if (thisItem.m_numberingStyle == wxTEXT_ATTR_BULLET_STYLE_NONE)
        return false;

    int showSubLevels = wxMax(0, thisItem.m_showSubLevels-1);

    wxString text;
    int i;
    for (i = (level - showSubLevels); i <= level; i++)
    {
        const wxRichTextOutlineStyleItem& item = m_items[i];
        int n = levels[i];

        int numStyle = item.m_numberingStyle;

        // Don't add brackets or periods if we're not at the bottom level
        if (i < level)
            numStyle = numStyle & ~(wxTEXT_ATTR_BULLET_STYLE_PARENTHESES|wxTEXT_ATTR_BULLET_STYLE_RIGHT_PARENTHESIS|wxTEXT_ATTR_BULLET_STYLE_PERIOD);
        wxString bulletText = RichTextUtilities::GetListBulletText(n, numStyle);

        if (i < level)
            bulletText += wxT(".");

        text += bulletText;

        if (i == level)
            text = item.m_separatorBefore + text + item.m_separatorAfter;
    }

    attr.SetBulletText(text);
    attr.SetBulletNumber(levels[level]);
    attr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_SYMBOL);
    attr.SetOutlineLevel(level);

    return true;
}

// Remove numbering
bool wxRichTextOutlineStyle::RemoveNumbering(wxRichTextAttr& attr) const
{
    attr.SetBulletText(wxEmptyString);
    attr.SetBulletNumber(0);
    attr.SetBulletStyle(wxTEXT_ATTR_BULLET_STYLE_NONE);
    attr.SetFlags(attr.GetFlags() & ~(wxTEXT_ATTR_BULLET_STYLE|wxTEXT_ATTR_BULLET_NUMBER|wxTEXT_ATTR_BULLET_TEXT));

    return true;
}

// Format the number for the given level
wxString wxRichTextOutlineStyle::FormatNumber(wxArrayInt& levels, int level) const
{
    if (level < 0 || level >= (int) m_items.GetCount() || level >= (int) levels.GetCount() || levels.GetCount() == 0)
        return wxEmptyString;

    const wxRichTextOutlineStyleItem& thisItem = m_items[level];

    if (thisItem.m_numberingStyle == wxTEXT_ATTR_BULLET_STYLE_NONE)
        return wxString::Format(wxT("%d"), levels[level]);

    int showSubLevels = wxMax(0, thisItem.m_showSubLevels-1);

    wxString text;
    int i;
    for (i = (level - showSubLevels); i <= level; i++)
    {
        const wxRichTextOutlineStyleItem& item = m_items[i];

        int numStyle = item.m_numberingStyle;
        int number = levels[i];

        // Don't add brackets or periods
        numStyle = numStyle & ~(wxTEXT_ATTR_BULLET_STYLE_PARENTHESES|wxTEXT_ATTR_BULLET_STYLE_RIGHT_PARENTHESIS|wxTEXT_ATTR_BULLET_STYLE_PERIOD);
        wxString bulletText = RichTextUtilities::GetListBulletText(number, numStyle);

        if (i < level)
            bulletText += wxT(".");

        text += bulletText;
    }
    return text;
}

// Initialise levels for use with RenumberHeadings
void wxRichTextOutlineStyle::InitLevels(wxArrayInt& levels)
{
    levels.Clear();
    size_t i;
    for (i = 0; i < 10; i++)
        levels.Add(0);
}

// Renumber headings or remove numbering, optionally resetting sequence counters
int wxRichTextOutlineStyle::RenumberHeadings(wxRichTextBuffer& buffer, wxArrayInt& levels, bool applyNumbering, wxRichTextSequenceDefinitions* sequences)
{
    int changeCount = 0;

    wxRichTextIterator it(& buffer);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = it.GetCurrentParagraph();
        int level = -1;
        // Don't just use the level, or we'll end up numbering all sections including TOC
#if 0
        if (para->GetAttributes().HasOutlineLevel() && !para->GetAttributes().HasListStyleName())
            level = para->GetAttributes().GetOutlineLevel();
        else
#endif
            level = FindLevelForStyle(para->GetAttributes().GetParagraphStyleName());

        if (level >= 0 && level < 10)
        {
            wxRichTextAttr oldAttr = para->GetAttributes();
            if (applyNumbering)
            {
                levels[level] ++;

                // Don't reset levels below if this level has no numbering
                // Actually we need to test paragraph name - and set to empty string if read from ODT
                //if (m_items[level].m_numberingStyle != wxTEXT_ATTR_BULLET_STYLE_NONE)
                if (!((m_items[level].m_numberingStyle == wxTEXT_ATTR_BULLET_STYLE_NONE) || m_items[level].m_paragraphStyle.IsEmpty()))
                {
                    int j;
                    for (j = level+1; j < (int) levels.GetCount(); j++)
                    {
                        levels[j] = 0;
                    }
                }

                if (ApplyNumbering(para->GetAttributes(), level, levels))
                {
                    if (sequences)
                    {
                        // Reset any sequence variables, if necessary.
                        size_t seq;
                        for (seq = 0; seq < sequences->GetDefinitions().GetCount(); seq ++)
                        {
                            wxRichTextSequenceDefinition& def = sequences->GetDefinitions()[seq];
                            if (def.m_restartAtLevel != -1)
                            {
                                if (level <= def.m_restartAtLevel)
                                    def.m_value = 0;
                            }
                        }
                    }
                }
            }
            else
            {
                RemoveNumbering(para->GetAttributes());
            }
            if (!(oldAttr == para->GetAttributes()))
                changeCount ++;
        }

        it.NextParagraph();
    }

    wxRichTextIterator it2(& buffer);
    it2.FirstObject();
    while (it2.HasObject())
    {
        wxRichTextObject* obj = it2.GetCurrentObject();
        if (wxRichTextSpecialObject::IsBufferObject(obj))
        {
            wxRichTextSpecialObject specialObject(obj);
            wxRichTextBufferObjectInfo info(specialObject);
            wxRichTextBuffer objBuffer;
            info.CopyToBuffer(objBuffer);

            int subCount = RenumberHeadings(objBuffer, levels, applyNumbering, sequences);
            changeCount += subCount;
            if (subCount > 0)
            {
                info.CopyFromBuffer(objBuffer);
                info.CopyTo(specialObject);
                specialObject.Apply(obj);
            }
        }

        it2.NextObject();
    }

    return changeCount;
}

void wxRichTextOutlineStyles::Init()
{
    m_enableODT = false;
    m_enableAutoNumbering = false;
    m_enableAutoUpdateNumbering = true; // Also auto field updating
}

void wxRichTextOutlineStyles::Copy(const wxRichTextOutlineStyles& styles)
{
    m_styles = styles.m_styles;
    m_enableODT = styles.m_enableODT;
    m_enableAutoNumbering = styles.m_enableAutoNumbering;
    m_enableAutoUpdateNumbering = styles.m_enableAutoUpdateNumbering;
}

bool wxRichTextOutlineStyles::operator==(const wxRichTextOutlineStyles& styles) const
{
    if (m_styles.GetCount() != styles.m_styles.GetCount())
        return false;
    
    if (m_enableODT != styles.m_enableODT)
        return false;

    if (m_enableAutoNumbering != styles.m_enableAutoNumbering)
        return false;

    if (m_enableAutoUpdateNumbering != styles.m_enableAutoUpdateNumbering)
        return false;

    size_t i;
    for (i = 0; i < styles.m_styles.GetCount(); i++)
    {
        if (!(m_styles[i] == styles.m_styles[i]))
            return false;
    }

    return true;
}

int wxRichTextOutlineStyles::AddOutlineStyle(const wxRichTextOutlineStyle& style)
{
    m_styles.Add(style);
    return int(m_styles.GetCount()-1);
}

bool wxRichTextOutlineStyles::AddDefaultOutlineStyleIfNecessary()
{
    if (m_styles.GetCount() == 0)
    {
        wxRichTextOutlineStyle style;
        style.m_name = wxT("Outline");
        m_styles.Add(style);
        return true;
    }
    else
        return false;
}

int wxRichTextOutlineStyles::FindOutlineStyleIndex(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        if (m_styles[i].m_name == name)
            return (int) i;
    }
    return -1;
}

wxRichTextOutlineStyle* wxRichTextOutlineStyles::FindOutlineStyle(const wxString& name) const
{
    int idx = FindOutlineStyleIndex(name);
    if (idx != wxNOT_FOUND)
        return & m_styles[idx];
    else
        return NULL;
}

bool wxRichTextOutlineStyles::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write((int) m_styles.GetCount(), wxT("outline-style-count"));
    helper.Write(m_enableAutoNumbering, wxT("outline-enable-auto-numbering"));
    helper.Write(m_enableAutoUpdateNumbering, wxT("outline-enable-auto-update-numbering"));
    helper.Write(m_enableODT, wxT("outline-enable-odt"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        const wxRichTextOutlineStyle& style = m_styles[i];
        style.Write(stream, dataStream);
    }
    return true;
}

bool wxRichTextOutlineStyles::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    m_styles.Clear();
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant variant;
    int count = 0;

    while (helper.Read(variant))
    {
        wxString name = variant.GetName();
        if (name == wxT("outline-style-count"))
            count = variant.GetInteger();
        else if (name == wxT("outline-enable-odt"))
            m_enableODT = variant.GetBool();
        else if (name == wxT("outline-enable-auto-numbering"))
            m_enableAutoNumbering = variant.GetBool();
        else if (name == wxT("outline-enable-auto-update-numbering"))
            m_enableAutoUpdateNumbering = variant.GetBool();

        variant.MakeNull();
    }

    int i;
    for (i = 0; i < count; i++)
    {
        wxRichTextOutlineStyle style;
        style.Read(stream, dataStream);
        m_styles.Add(style);
    }

    return true;
}

// For a given paragraph style, find a level defined by this outline style, or
// return -1.
int wxRichTextOutlineStyles::FindLevelForStyle(const wxString& styleName) const
{
    size_t i;
    for (i = 0; i < m_styles.GetCount(); i++)
    {
        int level = m_styles[i].FindLevelForStyle(styleName);
        if (level != -1)
            return level;
    }
    return -1;
}

void wxRichTextExtraStyles::Init()
{
}

void wxRichTextExtraStyles::Copy(const wxRichTextExtraStyles& styles)
{
    m_pageLayoutStyles = styles.m_pageLayoutStyles;
    m_masterPageStyles = styles.m_masterPageStyles;
    m_sectionStyles = styles.m_sectionStyles;
    m_outlineStyles = styles.m_outlineStyles;
    m_miscStyles = styles.m_miscStyles;
    m_footnotesInfo = styles.m_footnotesInfo;
}

void wxRichTextExtraStyles::Clear()
{
    ClearPageLayoutStyles();
    ClearMasterPageStyles();
    ClearSectionStyles();
    ClearOutlineStyles();
    m_footnotesInfo = wxRichTextFootnotesInfo();
    m_miscStyles.Clear();
}

int wxRichTextExtraStyles::AddPageLayoutStyle(const wxRichTextPageLayoutStyle& style)
{
    m_pageLayoutStyles.Add(style);
    return (int) (m_pageLayoutStyles.GetCount()-1);
}

int wxRichTextExtraStyles::FindPageLayoutStyleIndex(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_pageLayoutStyles.GetCount(); i++)
    {
        if (m_pageLayoutStyles[i].GetName() == name)
            return (int) i;
    }
    return -1;
}

wxRichTextPageLayoutStyle* wxRichTextExtraStyles::FindPageLayoutStyle(const wxString& name) const
{
    int idx = FindPageLayoutStyleIndex(name);
    if (idx != wxNOT_FOUND)
        return & m_pageLayoutStyles[idx];
    else
        return NULL;
}

wxRichTextPageLayoutStyle* wxRichTextExtraStyles::FindMatchingPageLayoutStyle(const wxRichTextPageLayoutStyle& style) const
{
    size_t i;
    for (i = 0; i < m_pageLayoutStyles.GetCount(); i++)
    {
        if (m_pageLayoutStyles[i].EqExceptName(style))
            return & m_pageLayoutStyles[i];
    }
    return NULL;
}

void wxRichTextExtraStyles::ClearPageLayoutStyles()
{
    m_pageLayoutStyles.Clear();
}

wxString wxRichTextExtraStyles::AllocatePageLayoutStyleName(const wxString& prefix, bool alwaysNumber) const
{
    int num = 1;
    wxString str = prefix;
    while (FindPageLayoutStyleIndex(str) != wxNOT_FOUND || (num == 1 && alwaysNumber))
    {
        str = prefix + wxString::Format(wxT(" %d"), num);
        num ++;
    }
    return str;
}

wxString wxRichTextExtraStyles::AllocateMasterPageStyleName(const wxString& prefix, bool alwaysNumber) const
{
    int num = 1;
    wxString str = prefix;
    while (FindMasterPageStyleIndex(str) != wxNOT_FOUND || (num == 1 && alwaysNumber))
    {
        str = prefix + wxString::Format(wxT(" %d"), num);
        num ++;
    }
    return str;
}

int wxRichTextExtraStyles::AddMasterPageStyle(const wxRichTextMasterPageStyle& style)
{
    m_masterPageStyles.Add(style);
    return (int) (m_masterPageStyles.GetCount()-1);
}

int wxRichTextExtraStyles::FindMasterPageStyleIndex(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_masterPageStyles.GetCount(); i++)
    {
        if (m_masterPageStyles[i].GetName() == name)
            return (int) i;
    }
    return -1;
}

wxRichTextMasterPageStyle* wxRichTextExtraStyles::FindMasterPageStyle(const wxString& name) const
{
    int idx = FindMasterPageStyleIndex(name);
    if (idx != wxNOT_FOUND)
        return & m_masterPageStyles[idx];
    else
        return NULL;
}

void wxRichTextExtraStyles::ClearMasterPageStyles()
{
    m_masterPageStyles.Clear();
}

int wxRichTextExtraStyles::AddSectionStyle(const wxRichTextSectionStyle& style)
{
    m_sectionStyles.Add(style);
    return int(m_sectionStyles.GetCount()-1);
}

int wxRichTextExtraStyles::FindSectionStyleIndex(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_sectionStyles.GetCount(); i++)
    {
        if (m_sectionStyles[i].GetName() == name)
            return (int) i;
    }
    return -1;
}

wxRichTextSectionStyle* wxRichTextExtraStyles::FindSectionStyle(const wxString& name) const
{
    int idx = FindSectionStyleIndex(name);
    if (idx != wxNOT_FOUND)
        return & m_sectionStyles[idx];
    else
        return NULL;
}

void wxRichTextExtraStyles::ClearSectionStyles()
{
    m_sectionStyles.Clear();
}

wxString wxRichTextExtraStyles::AllocateSectionStyleName(const wxString& prefix) const
{
    int num = 1;
    int idx = -1;
    wxString str;
    do
    {
        str = wxString::Format(wxT("%s%d"), prefix.c_str(), num);
        idx = FindSectionStyleIndex(str);
        num ++;
    } while (idx != wxNOT_FOUND);
    return str;
}

int wxRichTextExtraStyles::AddOutlineStyle(const wxRichTextOutlineStyle& style)
{
    return m_outlineStyles.AddOutlineStyle(style);
}

int wxRichTextExtraStyles::FindOutlineStyleIndex(const wxString& name) const
{
    return m_outlineStyles.FindOutlineStyleIndex(name);
}

wxRichTextOutlineStyle* wxRichTextExtraStyles::FindOutlineStyle(const wxString& name) const
{
    return m_outlineStyles.FindOutlineStyle(name);
}

void wxRichTextExtraStyles::ClearOutlineStyles()
{
    m_outlineStyles.ClearOutlineStyles();
}

WX_DEFINE_OBJARRAY(wxRichTextPageStyleArray);

void wxRichTextPageStyle::Init()
{
    m_modified = false;
    m_specifyPageSize = false;
    m_alternatePageStyles = false;
}

void wxRichTextPageStyle::Copy(const wxRichTextPageStyle& properties)
{
    m_modified = properties.m_modified;
    m_masterPageStyle = properties.m_masterPageStyle;
    m_pageLayoutStyle = properties.m_pageLayoutStyle;
    m_specifyPageSize = properties.m_specifyPageSize;
    m_name = properties.m_name;
    m_alternatePageStyles = properties.m_alternatePageStyles;
}

bool wxRichTextPageStyle::operator==(const wxRichTextPageStyle& properties) const
{
    return (
        m_modified == properties.m_modified &&
        m_specifyPageSize == properties.m_specifyPageSize &&
        m_masterPageStyle == properties.m_masterPageStyle &&
        m_name == properties.m_name &&
        m_alternatePageStyles == properties.m_alternatePageStyles &&
        m_pageLayoutStyle == properties.m_pageLayoutStyle);
}

bool wxRichTextPageStyle::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    // Page style

    wxDataStreamHelper helper(stream, dataStream);
    helper.Write(m_name, wxT("page-style-name"));
    helper.Write(m_specifyPageSize, wxT("page-style-specify-page-size"));
    helper.Write(m_alternatePageStyles, wxT("page-style-alternate-page-styles"));

    // Page layout style

    helper.Write((int) m_pageLayoutStyle.m_paperSize, wxT("page-style-paper-size"));
    helper.Write(m_pageLayoutStyle.m_paperSizeName, wxT("page-style-paper-size-name"));
    helper.Write(RichTextUtilities::AttributesToHexString(m_pageLayoutStyle.m_pageSize), wxT("page-style-size-attr"));
    helper.Write((int) m_pageLayoutStyle.m_layoutMode, wxT("page-style-layout-mode"));
    helper.Write((int) m_pageLayoutStyle.m_numberingStyle, wxT("page-style-numbering-style"));
    helper.Write((int) m_pageLayoutStyle.m_specifyStartNumber, wxT("page-style-specify-start-number"));
    helper.Write((int) m_pageLayoutStyle.m_startNumber, wxT("page-style-start-number"));
    helper.Write(m_pageLayoutStyle.m_registerTrue, wxT("page-style-register-true"));
    helper.Write(m_pageLayoutStyle.m_registerTrueParagraphStyle, wxT("page-style-register-true-paragraph-style"));

    helper.Write(m_pageLayoutStyle.m_headerStyle.m_enabled, wxT("page-style-header-enabled"));
    helper.Write(m_pageLayoutStyle.m_headerStyle.m_autoFitHeight, wxT("page-style-header-auto-fit-height"));
    helper.Write(m_pageLayoutStyle.m_headerStyle.m_sameFirst, wxT("page-style-header-same-first"));
    helper.Write(m_pageLayoutStyle.m_headerStyle.m_sameLeftRight, wxT("page-style-header-same-left-right"));

    helper.Write(m_pageLayoutStyle.m_footerStyle.m_enabled, wxT("page-style-footer-enabled"));
    helper.Write(m_pageLayoutStyle.m_footerStyle.m_autoFitHeight, wxT("page-style-footer-auto-fit-height"));
    helper.Write(m_pageLayoutStyle.m_footerStyle.m_sameFirst, wxT("page-style-footer-same-first"));
    helper.Write(m_pageLayoutStyle.m_footerStyle.m_sameLeftRight, wxT("page-style-footer-same-left-right"));

    if (!m_pageLayoutStyle.m_headerStyle.m_attr.IsDefault())
        helper.Write(RichTextUtilities::AttributesToHexString(m_pageLayoutStyle.m_headerStyle.m_attr), wxT("page-style-header-attr"));
    if (!m_pageLayoutStyle.m_footerStyle.m_attr.IsDefault())
        helper.Write(RichTextUtilities::AttributesToHexString(m_pageLayoutStyle.m_footerStyle.m_attr), wxT("page-style-footer-attr"));
    helper.Write(m_pageLayoutStyle.m_headerStyle.m_enabled, wxT("page-style-header-enabled"));
    helper.Write(m_pageLayoutStyle.m_footerStyle.m_enabled, wxT("page-style-footer-enabled"));

    // Master page style
    helper.Write(m_masterPageStyle.m_name, wxT("page-style-master-page-name"));
    helper.Write(m_masterPageStyle.m_nextStyleName, wxT("page-style-next-style"));

    if (m_pageLayoutStyle.m_headerStyle.m_enabled && m_masterPageStyle.m_header.GetChildCount() > 0)
    {
        wxString str;
        if (wxRichTextSaveBufferToXMLString(m_masterPageStyle.m_header, str))
            helper.Write(str, wxT("page-style-header"));
    }
    if (m_pageLayoutStyle.m_headerStyle.m_enabled && m_masterPageStyle.m_headerFirstPage.GetChildCount() > 0)
    {
        wxString str;
        if (wxRichTextSaveBufferToXMLString(m_masterPageStyle.m_headerFirstPage, str))
            helper.Write(str, wxT("page-style-header-first-page"));
    }
    if (m_pageLayoutStyle.m_headerStyle.m_enabled && m_masterPageStyle.m_headerLeftPage.GetChildCount() > 0)
    {
        wxString str;
        if (wxRichTextSaveBufferToXMLString(m_masterPageStyle.m_headerLeftPage, str))
            helper.Write(str, wxT("page-style-header-left-page"));
    }

    if (m_pageLayoutStyle.m_footerStyle.m_enabled && m_masterPageStyle.m_footer.GetChildCount() > 0)
    {
        wxString str;
        if (wxRichTextSaveBufferToXMLString(m_masterPageStyle.m_footer, str))
            helper.Write(str, wxT("page-style-footer"));
    }
    if (m_pageLayoutStyle.m_footerStyle.m_enabled && m_masterPageStyle.m_footerFirstPage.GetChildCount() > 0)
    {
        wxString str;
        if (wxRichTextSaveBufferToXMLString(m_masterPageStyle.m_footerFirstPage, str))
            helper.Write(str, wxT("page-style-footer-first-page"));
    }
    if (m_pageLayoutStyle.m_footerStyle.m_enabled && m_masterPageStyle.m_footerLeftPage.GetChildCount() > 0)
    {
        wxString str;
        if (wxRichTextSaveBufferToXMLString(m_masterPageStyle.m_footerLeftPage, str))
            helper.Write(str, wxT("page-style-footer-left-page"));
    }
    helper.WriteEnd();

    return true;
}

bool wxRichTextPageStyle::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant variant;

    while (helper.Read(variant))
    {
        wxString name = variant.GetName();

        if (name == wxT("page-style-name"))
            m_name = variant.GetString();
        else if (name == wxT("page-style-specify-page-size"))
            m_specifyPageSize = variant.GetBool();
        else if (name == wxT("page-style-alternate-page-styles"))
            m_alternatePageStyles = variant.GetBool();

        else if (name == wxT("page-style-header-enabled"))
            m_pageLayoutStyle.m_headerStyle.m_enabled = variant.GetBool();
        else if (name == wxT("page-style-header-auto-fit-height"))
            m_pageLayoutStyle.m_headerStyle.m_autoFitHeight = variant.GetBool();
        else if (name == wxT("page-style-header-same-first"))
            m_pageLayoutStyle.m_headerStyle.m_sameFirst = variant.GetBool();
        else if (name == wxT("page-style-header-same-left-right"))
            m_pageLayoutStyle.m_headerStyle.m_sameLeftRight = variant.GetBool();

        else if (name == wxT("page-style-footer-enabled"))
            m_pageLayoutStyle.m_footerStyle.m_enabled = variant.GetBool();
        else if (name == wxT("page-style-footer-auto-fit-height"))
            m_pageLayoutStyle.m_footerStyle.m_autoFitHeight = variant.GetBool();
        else if (name == wxT("page-style-footer-same-first"))
            m_pageLayoutStyle.m_footerStyle.m_sameFirst = variant.GetBool();
        else if (name == wxT("page-style-footer-same-left-right"))
            m_pageLayoutStyle.m_footerStyle.m_sameLeftRight = variant.GetBool();

        else if (name == wxT("page-style-master-page-name"))
            m_masterPageStyle.m_name = variant.GetString();
        else if (name == wxT("page-style-next-style"))
            m_masterPageStyle.m_nextStyleName = variant.GetString();
        else if (name == wxT("page-style-header"))
            LoadBuffer(m_masterPageStyle.m_header, variant.GetString());
        else if (name == wxT("page-style-header-first-page"))
            LoadBuffer(m_masterPageStyle.m_headerFirstPage, variant.GetString());
        else if (name == wxT("page-style-header-left-page"))
            LoadBuffer(m_masterPageStyle.m_headerLeftPage, variant.GetString());
        else if (name == wxT("page-style-footer"))
            LoadBuffer(m_masterPageStyle.m_footer, variant.GetString());
        else if (name == wxT("page-style-footer-first-page"))
            LoadBuffer(m_masterPageStyle.m_footerFirstPage, variant.GetString());
        else if (name == wxT("page-style-footer-left-page"))
            LoadBuffer(m_masterPageStyle.m_footerLeftPage, variant.GetString());
        //else if (name == wxT("page-style-mirror-margins"))
        //    m_pageLayoutStyle.m_mirrorMargins = variant.GetBool();
        else if (name == wxT("page-style-layout-mode"))
            m_pageLayoutStyle.m_layoutMode = (int) variant.GetLong();
        else if (name == wxT("page-style-register-true"))
            m_pageLayoutStyle.m_registerTrue = variant.GetBool();
        else if (name == wxT("page-style-register-true-paragraph-style"))
            m_pageLayoutStyle.m_registerTrueParagraphStyle = variant.GetString();
        else if (name == wxT("page-style-numbering-style"))
            m_pageLayoutStyle.m_numberingStyle = (int) variant.GetLong();
        else if (name == wxT("page-style-start-number"))
            m_pageLayoutStyle.m_startNumber = (int) variant.GetLong();
        else if (name == wxT("page-style-specify-start-number"))
            m_pageLayoutStyle.m_specifyStartNumber = variant.GetBool();
        else if (name == wxT("page-style-paper-size"))
            m_pageLayoutStyle.m_paperSize = (wxPaperSize) variant.GetLong();
        else if (name == wxT("page-style-paper-size-name"))
            m_pageLayoutStyle.m_paperSizeName = variant.GetString();
        else if (name == wxT("page-style-size-attr"))
            m_pageLayoutStyle.m_pageSize = RichTextUtilities::HexStringToAttributes(variant.GetString());
        else if (name == wxT("page-style-header-enabled"))
            m_pageLayoutStyle.m_headerStyle.m_enabled = variant.GetBool();
        else if (name == wxT("page-style-footer-enabled"))
            m_pageLayoutStyle.m_footerStyle.m_enabled = variant.GetBool();
        else if (name == wxT("page-style-header-attr"))
            m_pageLayoutStyle.m_headerStyle.m_attr = RichTextUtilities::HexStringToAttributes(variant.GetString());
        else if (name == wxT("page-style-footer-attr"))
            m_pageLayoutStyle.m_footerStyle.m_attr = RichTextUtilities::HexStringToAttributes(variant.GetString());

        variant.MakeNull();
    }

    return true;
}

// Load a buffer from a hex/XML string
bool wxRichTextPageStyle::LoadBuffer(wxRichTextBuffer& buffer, const wxString& str)
{
    if (str.IsEmpty())
        return true;
    wxStringInputStream inputStream(str);
    wxRichTextXMLHandler handler;
    return handler.LoadFile(& buffer, inputStream);
}

void wxRichTextPageStyles::Init()
{
}

void wxRichTextPageStyles::Copy(const wxRichTextPageStyles& styles)
{
    m_pageStyles = styles.m_pageStyles;
}

bool wxRichTextPageStyles::operator==(const wxRichTextPageStyles& styles) const
{
    if (m_pageStyles.GetCount() != styles.m_pageStyles.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_pageStyles.GetCount(); i++)
    {
        const wxRichTextPageStyle& a(m_pageStyles[i]);
        const wxRichTextPageStyle& b(styles.m_pageStyles[i]);
        if (!(a == b))
            return false;
    }
    
    return true;
}

int wxRichTextPageStyles::AddPageStyle(const wxRichTextPageStyle& style)
{
    m_pageStyles.Add(style);
    return (int) (m_pageStyles.GetCount()-1);
}

void wxRichTextPageStyles::DeletePageStyle(int idx)
{
    m_pageStyles.RemoveAt(idx);
}

int wxRichTextPageStyles::FindPageStyleIndex(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_pageStyles.GetCount(); i++)
    {
        if (m_pageStyles[i].m_name == name)
            return (int) i;
    }
    return -1;
}

wxRichTextPageStyle* wxRichTextPageStyles::FindPageStyle(const wxString& name) const
{
    int idx = FindPageStyleIndex(name);
    if (idx != wxNOT_FOUND)
        return & m_pageStyles[idx];
    else
        return NULL;
}

bool wxRichTextPageStyles::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write((int) m_pageStyles.GetCount(), wxT("page-style-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_pageStyles.GetCount(); i++)
    {
        const wxRichTextPageStyle& style = m_pageStyles[i];
        style.Write(stream, dataStream);
    }
    return true;
}

bool wxRichTextPageStyles::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    m_pageStyles.Clear();
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant variant;
    int count = 0;

    while (helper.Read(variant))
    {
        wxString name = variant.GetName();
        if (name == wxT("page-style-count"))
            count = variant.GetInteger();

        variant.MakeNull();
    }

    int i;
    for (i = 0; i < count; i++)
    {
        wxRichTextPageStyle style;
        style.Read(stream, dataStream);
        m_pageStyles.Add(style);
    }

	Sort();

    return true;
}

wxArrayString wxRichTextPageStyles::GetStyleNames() const
{
    wxArrayString arr;
    size_t i;
    for (i = 0; i < m_pageStyles.GetCount(); i++)
    {
        arr.Add(m_pageStyles[i].m_name);
    }
    return arr;
}

// Import page styles from extra page styles, with reference to the given buffer - don't
// keep page styles not referenced by the buffer, except "Standard"
bool wxRichTextPageStyles::ImportPageStyles(wxRichTextExtraStyles& extraStyles, wxRichTextBuffer& buffer)
{
    wxArrayString usedStyles;
    usedStyles.Add(wxT("Standard"));

    wxRichTextIterator it(& buffer);
    it.FirstParagraph();
    while (it.HasParagraph())
    {
        if (it.GetCurrentParagraph() && it.GetCurrentParagraph()->GetProperties().HasProperty(wxT("MasterPageStyle")))
        {
            wxString styleName = it.GetCurrentParagraph()->GetProperties().GetPropertyString(wxT("MasterPageStyle"));
            if (!styleName.IsEmpty() && usedStyles.Index(styleName) == wxNOT_FOUND)
                usedStyles.Add(styleName);
        }

        it.NextParagraph();
    }

    size_t i;
    for (i = 0; i < usedStyles.GetCount(); i++)
    {
        wxString name(usedStyles[i]);
        wxRichTextPageStyle style;
        wxRichTextMasterPageStyle* masterPageStyle = extraStyles.FindMasterPageStyle(name);
        if (masterPageStyle)
        {
            wxRichTextPageStyle pageStyle;
            pageStyle.m_masterPageStyle = (*masterPageStyle);

            wxRichTextPageLayoutStyle* layout = extraStyles.FindPageLayoutStyle(masterPageStyle->GetPageLayoutName());
            if (layout)
                pageStyle.m_pageLayoutStyle = (*layout);

            pageStyle.m_name = masterPageStyle->m_name;

            // Have to assume we specify the page size, since we don't any information to the contrary.
            // Don't test custom width and height since they may be empty due to paper size being specified as an identifier.
            // TODO: could test against standard paper size, perhaps, as specified in configurations.
            // E.g. if all page sizes were the same.
#if 0
            bool customPageSizeSpecified = (pageStyle.m_pageLayoutStyle.GetPageSize().GetTextBoxAttr().GetWidth().IsValid() && 
                                           pageStyle.m_pageLayoutStyle.GetPageSize().GetTextBoxAttr().GetHeight().IsValid());
#endif
            pageStyle.m_specifyPageSize = true;

            int idx = FindPageStyleIndex(pageStyle.m_name);
            if (idx != wxNOT_FOUND)
                GetPageStyles()[idx] = pageStyle;
            else
                AddPageStyle(pageStyle);
        }
    }

    return true;
}

int wxRichTextPageStyles::ComparePageStyleDefinitions(wxRichTextPageStyle** item1, wxRichTextPageStyle** item2)
{
	return (*item1)->m_name.Cmp((*item2)->m_name);
}

// Sort
void wxRichTextPageStyles::Sort()
{
	m_pageStyles.Sort(ComparePageStyleDefinitions);
}

// wxRichTextSequenceDefinition

void wxRichTextSequenceDefinition::Copy(const wxRichTextSequenceDefinition& def)
{
    m_name = def.m_name;
    m_label= def.m_label;
    m_value = def.m_value;
    m_numberingStyle = def.m_numberingStyle;
    m_restartAtLevel = def.m_restartAtLevel;
    m_separator = def.m_separator;
    m_chapterNumberSeparator = def.m_chapterNumberSeparator;
    m_showChapterNumbering = def.m_showChapterNumbering;
    m_paragraphStyle = def.m_paragraphStyle;
    m_figureParagraphStyle = def.m_figureParagraphStyle;
    m_boxParagraphStyle = def.m_boxParagraphStyle;
    m_boxStyle = def.m_boxStyle;
    m_imageStyle = def.m_imageStyle;
    m_insertBox = def.m_insertBox;
    m_position = def.m_position;
}

void wxRichTextSequenceDefinition::Init()
{
    m_value = 0;
    m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_ARABIC;
    m_restartAtLevel = -1;
    m_showChapterNumbering = false;
    m_chapterNumberSeparator = wxT(".");
    m_separator = wxT(": ");
    m_paragraphStyle = wxT("Caption");
    m_boxStyle = wxEmptyString;
    m_imageStyle = wxEmptyString;
    m_insertBox = false;
    m_position = 1;
}

bool wxRichTextSequenceDefinition::operator==(const wxRichTextSequenceDefinition& def) const
{
    return (
        m_name == def.m_name &&
        m_label == def.m_label &&
        m_value == def.m_value &&
        m_numberingStyle == def.m_numberingStyle &&
        m_restartAtLevel == def.m_restartAtLevel &&
        m_separator == def.m_separator &&
        m_chapterNumberSeparator == def.m_chapterNumberSeparator &&
        m_showChapterNumbering == def.m_showChapterNumbering &&
        m_paragraphStyle == def.m_paragraphStyle &&
        m_boxStyle == def.m_boxStyle &&
        m_imageStyle == def.m_imageStyle &&
        m_insertBox == def.m_insertBox &&
        m_position == def.m_position &&
        m_figureParagraphStyle == def.m_figureParagraphStyle &&
        m_boxParagraphStyle == def.m_boxParagraphStyle
        );
}

bool wxRichTextSequenceDefinition::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write(m_name, wxT("name"));
    helper.Write(m_label, wxT("label"));
    helper.Write(m_numberingStyle, wxT("numbering-style"));
    helper.Write(m_restartAtLevel, wxT("restart-at-level"));
    helper.Write(m_showChapterNumbering, wxT("show-chapter-numbering"));
    helper.Write(m_separator, wxT("separator"));
    helper.Write(m_chapterNumberSeparator, wxT("chapter-separator"));
    helper.Write(m_paragraphStyle, wxT("paragraph-style"));
    if (!m_figureParagraphStyle.IsEmpty())
        helper.Write(m_figureParagraphStyle, wxT("figure-paragraph-style"));
    if (!m_boxParagraphStyle.IsEmpty())
        helper.Write(m_boxParagraphStyle, wxT("box-paragraph-style"));
    helper.Write(m_boxStyle, wxT("box-style"));
    helper.Write(m_imageStyle, wxT("image-style"));
    helper.Write(m_insertBox, wxT("insert-box"));
    helper.Write(m_position, wxT("position"));
    helper.WriteEnd();
    return true;
}

bool wxRichTextSequenceDefinition::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant variant;

    while (helper.Read(variant))
    {
        wxString name = variant.GetName();

        if (name == wxT("name"))
            m_name = variant.GetString();
        else if (name == wxT("label"))
            m_label = variant.GetString();
        else if (name == wxT("numbering-style"))
            m_numberingStyle = variant.GetInteger();
        else if (name == wxT("restart-at-level"))
            m_restartAtLevel = variant.GetInteger();
        else if (name == wxT("show-chapter-numbering"))
            m_showChapterNumbering = variant.GetBool();
        else if (name == wxT("separator"))
            m_separator = variant.GetString();
        else if (name == wxT("chapter-separator"))
            m_chapterNumberSeparator = variant.GetString();
        else if (name == wxT("paragraph-style"))
            m_paragraphStyle = variant.GetString();
        else if (name == wxT("figure-paragraph-style"))
            m_figureParagraphStyle = variant.GetString();
        else if (name == wxT("box-paragraph-style"))
            m_boxParagraphStyle = variant.GetString();
        else if (name == wxT("image-style"))
            m_imageStyle = variant.GetString();
        else if (name == wxT("box-style"))
            m_boxStyle = variant.GetString();
        else if (name == wxT("insert-box"))
            m_insertBox = variant.GetBool();
        else if (name == wxT("position"))
            m_position = variant.GetInteger();

        variant.MakeNull();
    }
    return true;
}

WX_DEFINE_OBJARRAY(wxRichTextSequenceDefinitionArray)

void wxRichTextSequenceDefinitions::Copy(const wxRichTextSequenceDefinitions& defs)
{
    m_definitions = defs.m_definitions;
}

void wxRichTextSequenceDefinitions::Init()
{
}

bool wxRichTextSequenceDefinitions::operator==(const wxRichTextSequenceDefinitions& defs) const
{
    if (m_definitions.GetCount() != defs.m_definitions.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        if (!(m_definitions[i] == defs.m_definitions[i]))
            return false;
    }

    return true;
}

int wxRichTextSequenceDefinitions::FindDefinition(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        if (m_definitions[i].GetName() == name)
            return (int) i;
    }
    return -1;
}

// Merges definitions with this one
void wxRichTextSequenceDefinitions::MergeDefinitions(const wxRichTextSequenceDefinitions& defs)
{
    size_t i;
    for (i = 0; i < defs.m_definitions.GetCount(); i++)
    {
        if (FindDefinition(defs.m_definitions[i].GetName()) == wxNOT_FOUND)
            AddDefinition(defs.m_definitions[i]);
    }
}

// Resets all definitions
void wxRichTextSequenceDefinitions::ResetDefinitions()
{
    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        m_definitions[i].m_value = 0;
    }
}

bool wxRichTextSequenceDefinitions::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((int) m_definitions.GetCount(), wxT("count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        const wxRichTextSequenceDefinition& def(m_definitions[i]);
        def.Write(stream, dataStream);
    }

    return true;
}

bool wxRichTextSequenceDefinitions::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    m_definitions.Clear();

    wxDataStreamHelper helper(stream, dataStream);
    wxVariant variant;

    int count = 0;
    while (helper.Read(variant))
    {
        wxString name = variant.GetName();

        if (name == wxT("count"))
            count = variant.GetInteger();

        variant.MakeNull();
    }

    int i;
    for (i = 0; i < count; i++)
    {
        wxRichTextSequenceDefinition def;
        def.Read(stream, dataStream);
        AddDefinition(def);
    }

    return true;
}

// Adds default definitions
void wxRichTextSequenceDefinitions::InitStandardDefinitions()
{
    Clear();

    {
        wxRichTextSequenceDefinition def(wxT("Illustration"));
        AddDefinition(def);
    }

    {
        wxRichTextSequenceDefinition def(wxT("Figure"));
        AddDefinition(def);
    }

    {
        wxRichTextSequenceDefinition def(wxT("Table"));
        AddDefinition(def);
    }
}

// Gets all the definition names
wxArrayString wxRichTextSequenceDefinitions::GetCategoryNames() const
{
    wxArrayString arr;

    size_t i;
    for (i = 0; i < m_definitions.GetCount(); i++)
    {
        const wxRichTextSequenceDefinition& def(m_definitions[i]);
        arr.Add(def.GetName());
    }
    return arr;
}

WX_DEFINE_OBJARRAY(wxRichTextMiscStyleArray);

void wxRichTextMiscStyle::Copy(const wxRichTextMiscStyle& def)
{
    m_name = def.m_name;
    m_type = def.m_type;
    m_value = def.m_value;
}

bool wxRichTextMiscStyle::operator==(const wxRichTextMiscStyle& def) const
{
    return (m_name == def.m_name && m_type == def.m_type && m_value == def.m_value);
}

void wxRichTextMiscStyles::Copy(const wxRichTextMiscStyles& defs)
{
    m_definitions = defs.m_definitions;
}

bool wxRichTextMiscStyles::operator==(const wxRichTextMiscStyles& defs) const
{
    if (GetCount() != defs.GetCount())
        return false;
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (!(m_definitions[i] == defs.m_definitions[i]))
            return false;
    }
    
    return true;
}

/// Finds a definition by name
int wxRichTextMiscStyles::FindDefinition(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (m_definitions[i].GetName() == name)
            return (int) i;
    }
    return -1;
}

#endif
    // wxHAVE_RICHTEXT2

// wxRichTextLineNumberingStyle

void wxRichTextLineNumberingStyle::Init()
{
    // Apart from m_characterStyle, defaults are as per LibreOffice's defaults.
    m_enabled = false;
    m_characterStyle = wxEmptyString;
    m_numberingStyle = wxTEXT_ATTR_BULLET_STYLE_ARABIC;
    m_position = Position_Left;
    m_spacing = wxT("0.5cm");
    m_interval = 5 ;
    m_separator = wxEmptyString;
    m_separatorInterval = 3;
    m_countBlankLines = true;
    m_countLinesInTextFrames = false;
    // header/footer option is not present in ODT file and makes no difference - header/footer
    // never included. Online help makes no mention of it either, so must be deprecated,
    m_includeHeaderAndFooter = false;
    m_restartEveryNewPage = false;
    m_stylesToExclude = wxEmptyString;
    m_stylesToRestartNumbering = wxEmptyString;
}

void wxRichTextLineNumberingStyle::Copy(const wxRichTextLineNumberingStyle& style)
{
    m_enabled = style.m_enabled;
    m_characterStyle = style.m_characterStyle;
    m_numberingStyle = style.m_numberingStyle;
    m_position = style.m_position;
    m_spacing = style.m_spacing;
    m_interval = style.m_interval;
    m_separator = style.m_separator;
    m_separatorInterval = style.m_separatorInterval;
    m_countBlankLines = style.m_countBlankLines;
    m_countLinesInTextFrames = style.m_countLinesInTextFrames;
    m_includeHeaderAndFooter = style.m_includeHeaderAndFooter;
    m_restartEveryNewPage = style.m_restartEveryNewPage;
    m_stylesToExclude = style.m_stylesToExclude;
    m_stylesToRestartNumbering = style.m_stylesToRestartNumbering;
}

bool wxRichTextLineNumberingStyle::operator==(const wxRichTextLineNumberingStyle& style) const
{
    return (
        m_enabled == style.m_enabled &&
        m_characterStyle == style.m_characterStyle &&
        m_numberingStyle == style.m_numberingStyle &&
        m_position == style.m_position &&
        m_spacing == style.m_spacing &&
        m_interval == style.m_interval &&
        m_separator == style.m_separator &&
        m_separatorInterval == style.m_separatorInterval &&
        m_countBlankLines == style.m_countBlankLines &&
        m_countLinesInTextFrames == style.m_countLinesInTextFrames &&
        m_includeHeaderAndFooter == style.m_includeHeaderAndFooter &&
        m_restartEveryNewPage == style.m_restartEveryNewPage &&
        m_stylesToExclude == style.m_stylesToExclude &&
        m_stylesToRestartNumbering == style.m_stylesToRestartNumbering
            );
}

bool wxRichTextLineNumberingStyle::IsDefault() const
{
    return ((*this) == wxRichTextLineNumberingStyle());
}

bool wxRichTextLineNumberingStyle::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write(m_enabled, wxT("enabled"));
    helper.Write(m_characterStyle, wxT("character-style"));
    helper.Write(m_numberingStyle, wxT("numbering-style"));
    helper.Write(m_position, wxT("position"));
    helper.Write(m_spacing, wxT("spacing"));
    helper.Write(m_interval, wxT("interval"));
    helper.Write(m_separator, wxT("separator"));
    helper.Write(m_separatorInterval, wxT("separator-interval"));
    helper.Write(m_countBlankLines, wxT("count-blank-lines"));
    helper.Write(m_countLinesInTextFrames, wxT("count-lines-in-text-frames"));
    helper.Write(m_includeHeaderAndFooter, wxT("include-header-and-footer"));
    helper.Write(m_restartEveryNewPage, wxT("restart-every-page"));
    helper.Write(m_stylesToExclude, wxT("styles-to-exclude"));
    helper.WriteEnd();

    return true;
}

bool wxRichTextLineNumberingStyle::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant variant;

    while (helper.Read(variant))
    {
        wxString name = variant.GetName();

        if (name == wxT("enabled"))
            m_enabled = variant.GetBool();
        else if (name == wxT("character-style"))
            m_characterStyle = variant.GetString();
        else if (name == wxT("numbering-style"))
            m_numberingStyle = variant.GetInteger();
        else if (name == wxT("position"))
            m_position = variant.GetInteger();
        else if (name == wxT("spacing"))
            m_spacing = variant.GetString();
        else if (name == wxT("interval"))
            m_interval = variant.GetInteger();
        else if (name == wxT("separator"))
            m_separator = variant.GetString();
        else if (name == wxT("separator-interval"))
            m_separatorInterval = variant.GetInteger();
        else if (name == wxT("count-blank-lines"))
            m_countBlankLines = variant.GetBool();
        else if (name == wxT("count-lines-in-text-frames"))
            m_countLinesInTextFrames = variant.GetBool();
        else if (name == wxT("include-header-and-footer"))
            m_includeHeaderAndFooter = variant.GetBool();
        else if (name == wxT("restart-every-page"))
            m_restartEveryNewPage = variant.GetBool();
        else if (name == wxT("styles-to-exclude"))
            m_stylesToExclude = variant.GetString();

        variant.MakeNull();
    }

    return true;
}

// Should we exclude this paragraph style from line numbering?
bool wxRichTextLineNumberingStyle::ExcludeFromNumbering(const wxString& paragraphStyle) const
{
    if (GetEnabled())
    {
        wxStringMatch match(m_stylesToExclude, wxT(",|"), true);
        return match.Matches(paragraphStyle);        
    }
    else
        return false;
}

// Should we restart line numbering at paragraph style?
bool wxRichTextLineNumberingStyle::RestartNumbering(const wxString& paragraphStyle) const
{
    if (GetEnabled())
    {
        wxStringMatch match(m_stylesToRestartNumbering, wxT(",|"), true);
        return match.Matches(paragraphStyle);        
    }
    else
        return false;
}
