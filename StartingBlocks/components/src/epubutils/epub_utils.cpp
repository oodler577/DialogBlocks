/////////////////////////////////////////////////////////////////////////////
// Name:        epub_utils.cpp
// Purpose:     Epub utilities
// Author:      Julian Smart
// Modified by:
// Created:     2008-11-18
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/datstrm.h"
#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"
#include "wx/zipstrm.h"
#include "wx/textfile.h"
#include "wx/sstream.h"
#include "wx/intl.h"
#include "wx/xrc/xmlres.h"
#include "wx/dir.h"
#include "wx/progdlg.h"
#include "wx/module.h"

#include "wx/xml/xml.h"

#include "variantutils/variantutils.h"
#include "fileutils/fileutils.h"
#include "epubutils/epub_utils.h"
#include "uiutils/progressnotifier.h"
#include "datautils/datautils.h"
#include "datautils/sha1.h"
#include "epubutils/epub_elementeditordialog.h"

#if wxCHECK_VERSION(2,9,0) && !defined(wxXmlProperty)
#define wxXmlProperty wxXmlAttribute
#endif

wxString ebTextToHTML(const wxString& str)
{
    wxString s(str);
    ebConvertTextToHTML(s);
    return s;
}

WX_DEFINE_OBJARRAY(ebHtmlFileArray)

/*
 * Basic information about a book
 */

ebBasicInfo::ebBasicInfo()
{
    m_stringTable = NULL;

#if ebUSE_COMPLEX_ATTRIBUTES
    m_title.SetDisplayName(wxTRANSLATE("Title"));
    m_title.SetName(wxT("dc:title"));

    m_id.SetDisplayName(wxTRANSLATE("Identifier"));
    m_id.SetName(wxT("dc:identifier"));
    m_id.InitializeInstances();
    m_id.GetInstance(0).SetAttributeValue(wxT("id"), wxT("BookId"));

    m_language.SetDisplayName(wxTRANSLATE("Language"));
    m_language.SetName(wxT("dc:language"));

    m_author.SetDisplayName(wxTRANSLATE("Author"));
    m_author.SetName(wxT("dc:creator"));
    m_author.SetAttributeValueIfNotFound(wxT("opf:role"), wxT("aut"));

    m_contributors.SetDisplayName(wxTRANSLATE("Contributors"));
    m_contributors.SetName(wxT("dc:contributor"));

    m_publisher.SetDisplayName(wxTRANSLATE("Publisher"));
    m_publisher.SetName(wxT("dc:publisher"));

    m_url.SetDisplayName(wxTRANSLATE("URL"));
    m_url.SetName(wxT("")); // empty - not to be used as an element on its own

    m_subject.SetDisplayName(wxTRANSLATE("Subject"));
    m_subject.SetName(wxT("dc:subject"));

    m_description.SetDisplayName(wxTRANSLATE("Description"));
    m_description.SetName(wxT("dc:description"));

    m_date.SetDisplayName(wxTRANSLATE("Date"));
    m_date.SetName(wxT("dc:date"));

    m_rights.SetDisplayName(wxTRANSLATE("Rights"));
    m_rights.SetName(wxT("dc:rights"));

    m_coverage.SetDisplayName(wxTRANSLATE("Coverage"));
    m_coverage.SetName(wxT("dc:coverage"));

    m_type.SetDisplayName(wxTRANSLATE("Type"));
    m_type.SetName(wxT("dc:type"));

    m_format.SetDisplayName(wxTRANSLATE("Format"));
    m_format.SetName(wxT("dc:format"));

    m_source.SetDisplayName(wxTRANSLATE("Source"));
    m_source.SetName(wxT("dc:source"));

    m_relation.SetDisplayName(wxTRANSLATE("Relation"));
    m_relation.SetName(wxT("dc:relation"));

    // These names don't officially exist, but use for now
    m_series.SetDisplayName(wxTRANSLATE("Series"));
    m_series.SetName(wxT("dc:series"));

    // These names don't officially exist, but use for now
    m_seriesIndex.SetDisplayName(wxTRANSLATE("Series Index"));
    m_seriesIndex.SetName(wxT("dc:series-index"));
#endif
}

void ebBasicInfo::CopyExceptCustomMetadata(const ebBasicInfo& info)
{
    m_stringTable = info.m_stringTable;

    m_title = info.m_title;
    m_id = info.m_id;
    m_language = info.m_language;
    m_author = info.m_author;
    m_contributors = info.m_contributors;
    m_publisher = info.m_publisher;
    m_subject = info.m_subject;
    m_description = info.m_description;
    m_date = info.m_date;
    m_rights = info.m_rights;
    m_coverage = info.m_coverage;
    m_type = info.m_type;
    m_format = info.m_format;
    m_source = info.m_source;
    m_relation = info.m_relation;
    m_url = info.m_url;
    m_series = info.m_series;
    m_seriesIndex = info.m_seriesIndex;
}

void ebBasicInfo::CopyOnlyCustomMetadata(const ebBasicInfo& info)
{
    m_customMetaData = info.m_customMetaData;
}

void ebBasicInfo::Copy(const ebBasicInfo& info)
{
    CopyExceptCustomMetadata(info);
    CopyOnlyCustomMetadata(info);
}

bool ebBasicInfo::operator==(const ebBasicInfo& info) const
{
    if (!(m_title == info.m_title &&
        m_id == info.m_id && 
        m_language == info.m_language && 
        m_author == info.m_author && 
        m_contributors == info.m_contributors && 
        m_publisher == info.m_publisher && 
        m_subject == info.m_subject && 
        m_description == info.m_description && 
        m_date == info.m_date && 
        m_rights == info.m_rights && 
        m_coverage == info.m_coverage && 
        m_type == info.m_type && 
        m_format == info.m_format && 
        m_source == info.m_source && 
        m_relation == info.m_relation && 
        m_url == info.m_url &&
        m_series == info.m_series &&
        m_seriesIndex == info.m_seriesIndex
        ))
        return false;

    if (m_customMetaData.GetCount() != info.m_customMetaData.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_customMetaData.GetCount(); i++)
    {
        if (!(m_customMetaData[i] == info.m_customMetaData[i]))
            return false;
    }

    return true;
}

// Generic API for getting elements
#define STANDARD_ELEMENT_COUNT 18

size_t ebBasicInfo::GetElementCount() const
{
    return STANDARD_ELEMENT_COUNT + m_customMetaData.GetCount();
}

// Find metadata from the custom metadata by tag, e.g. "meta"
ebElement* ebBasicInfo::FindMetadata(const wxString& tag) const
{
    size_t i;
    for (i = 0; i < m_customMetaData.GetCount(); i++)
    {
        if (m_customMetaData[i].GetName() == tag)
            return & m_customMetaData[i];
    }
    return NULL;
}

// Delete metadata from the custom metadata by tag, e.g. "meta"
bool ebBasicInfo::DeleteMetadata(const wxString& tag)
{
    size_t i;
    for (i = 0; i < m_customMetaData.GetCount(); i++)
    {
        if (m_customMetaData[i].GetName() == tag)
        {
            m_customMetaData.RemoveAt(i);
            return true;
        }
    }
    return false;
}

ebElement* ebBasicInfo::GetElement(size_t i)
{
    if (i == 0)
        return & m_title;
    else if (i == 1)
        return & m_id;
    else if (i == 2)
        return & m_language;
    else if (i == 3)
        return & m_author;
    else if (i == 4)
        return & m_contributors;
    else if (i == 5)
        return & m_publisher;
    else if (i == 6)
        return & m_url;
    else if (i == 7)
        return & m_subject;
    else if (i == 8)
        return & m_description;
    else if (i == 9)
        return & m_date;
    else if (i == 10)
        return & m_rights;
    else if (i == 11)
        return & m_coverage;
    else if (i == 12)
        return & m_type;
    else if (i == 13)
        return & m_format;
    else if (i == 14)
        return & m_source;
    else if (i == 15)
        return & m_relation;
    else if (i == 16)
        return & m_series;
    else if (i == 17)
        return & m_seriesIndex;
    else
        return & GetCustomMetaData()[i - STANDARD_ELEMENT_COUNT];
}

// Replace keywords if there's a string table
wxString ebBasicInfo::ReplaceKeywords(const wxString& str) const
{
    if (m_stringTable)
    {
        wxString str1(str);

        size_t i;
        for (i = 0; i < m_stringTable->GetCount(); i++)
        {
            wxString name = wxString(wxT("%")) + m_stringTable->GetName(i) + wxT("%");
            wxString value = m_stringTable->GetStringRaw(i);

            str1.Replace(name, value);
        }

        return str1;
    }
    else
        return str;
}


wxString ebBasicInfo::GetAuthor() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_author.GetDefaultValue());
#else
    return m_author;
#endif
}

void ebBasicInfo::SetAuthor(const wxString& author, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_author.Clear();
    m_author.SetDefaultValue(author);
#else
    m_author = author;
#endif
}

wxString ebBasicInfo::GetTitle() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_title.GetCombinedValue(wxT(" or"), false));
#else
    return m_title;
#endif
}

void ebBasicInfo::SetTitle(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_title.Clear();
    m_title.SetDefaultValue(value);
#else
    m_title = value;
#endif
}

wxString ebBasicInfo::GetId() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_id.GetDefaultValue());
#else
    return m_id;
#endif
}

void ebBasicInfo::SetId(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_id.Clear();
    m_id.SetDefaultValue(value);
#else
    m_id = value;
#endif
}

wxString ebBasicInfo::GetPublisher() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_publisher.GetCombinedValue());
#else
    return m_publisher;
#endif
}

void ebBasicInfo::SetPublisher(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_publisher.Clear();
    m_publisher.SetDefaultValue(value);
#else
    m_publisher = value;
#endif
}

wxString ebBasicInfo::GetLanguage() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_language.GetDefaultValue());
#else
    return m_language;
#endif
}

void ebBasicInfo::SetLanguage(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_language.Clear();
    m_language.SetDefaultValue(value);
#else
    m_language = value;
#endif
}

wxString ebBasicInfo::GetDescription() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_description.GetCombinedValue(wxT("\n"), false));
#else
    return m_description;
#endif
}

void ebBasicInfo::SetDescription(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_description.Clear();
    m_description.SetDefaultValue(value);
#else
    m_description = value;
#endif
}

wxString ebBasicInfo::GetContributors() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_contributors.GetCombinedValue());
#else
    return m_contributors;
#endif
}

void ebBasicInfo::SetContributors(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_contributors.Clear();
    m_contributors.SetDefaultValue(value);
#else
    m_contributors = value;
#endif
}


wxString ebBasicInfo::GetUrl() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_url.GetDefaultValue());
#else
    return m_url;
#endif
}

void ebBasicInfo::SetUrl(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_url.Clear();
    m_url.SetDefaultValue(value);
#else
    m_url = value;
#endif
}

wxString ebBasicInfo::GetSubject() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_subject.GetCombinedValue(wxT(","), false));
#else
    return m_subject;
#endif
}

void ebBasicInfo::SetSubject(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_subject.Clear();
    m_subject.SetDefaultValue(value);
#else
    m_subject = value;
#endif
}

wxString ebBasicInfo::GetDate() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_date.GetDefaultValue());
#else
    return m_date;
#endif
}

void ebBasicInfo::SetDate(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_date.Clear();
    m_date.SetDefaultValue(value);
#else
    m_date = value;
#endif
}


wxString ebBasicInfo::GetRights() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_rights.GetCombinedValue());
#else
    return m_rights;
#endif
}

void ebBasicInfo::SetRights(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_rights.Clear();
    m_rights.SetDefaultValue(value);
#else
    m_rights = value;
#endif
}

wxString ebBasicInfo::GetCoverage() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_coverage.GetCombinedValue());
#else
    return m_coverage;
#endif
}

void ebBasicInfo::SetCoverage(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_coverage.Clear();
    m_coverage.SetDefaultValue(value);
#else
    m_coverage = value;
#endif
}

wxString ebBasicInfo::GetFormat() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_format.GetDefaultValue());
#else
    return m_format;
#endif
}

void ebBasicInfo::SetFormat(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_format.Clear();
    m_format.SetDefaultValue(value);
#else
    m_format = value;
#endif
}

wxString ebBasicInfo::GetType() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_type.GetDefaultValue());
#else
    return m_type;
#endif
}

void ebBasicInfo::SetType(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_type.Clear();
    m_type.SetDefaultValue(value);
#else
    m_type = value;
#endif
}

wxString ebBasicInfo::GetSource() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_source.GetCombinedValue());
#else
    return m_source;
#endif
}

void ebBasicInfo::SetSource(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_source.Clear();
    m_source.SetDefaultValue(value);
#else
    m_source = value;
#endif
}

wxString ebBasicInfo::GetRelation() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_relation.GetCombinedValue(wxT(","), false));
#else
    return m_relation;
#endif
}

void ebBasicInfo::SetRelation(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_relation.Clear();
    m_relation.SetDefaultValue(value);
#else
    m_relation = value;
#endif
}

// New 2018-06-17
wxString ebBasicInfo::GetSeries() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_series.GetCombinedValue());
#else
    return m_series;
#endif
}

void ebBasicInfo::SetSeries(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_series.Clear();
    m_series.SetDefaultValue(value);
#else
    m_series = value;
#endif
}

wxString ebBasicInfo::GetSeriesIndex() const
{
#if ebUSE_COMPLEX_ATTRIBUTES
    return ReplaceKeywords(m_seriesIndex.GetCombinedValue());
#else
    return m_seriesIndex;
#endif
}

void ebBasicInfo::SetSeriesIndex(const wxString& value, bool clear)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    if (clear)
        m_seriesIndex.Clear();
    m_seriesIndex.SetDefaultValue(value);
#else
    m_seriesIndex = value;
#endif
}

bool ebBasicInfo::Load(wxInputStream& stream)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    wxDataInputStream dataStream( stream );
    wxDataStreamHelper helper(stream, dataStream);

    wxVariant projectAttr;

    int customMetaDataCount = 0;

    // PROBLEM: this is not forward-compatible if a later
    // version adds further metadata. Extra metadata
    // can't currently be ignored. Need to release a few versions
    // where we have forward compatibility, before writing new data.

    while (helper.Read(projectAttr))
    {
        wxString name(projectAttr.GetName());

        if (name == wxT("custom-meta-data-count"))
            customMetaDataCount = (int) projectAttr.GetLong();

        // Read basic information
        else if (name == wxT("book-title") || name == wxT("book-title-element"))
            DoReadElement(m_title, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-id") || name == wxT("book-id-element"))
            DoReadElement(m_id, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-language") || name == wxT("book-language-element"))
            DoReadElement(m_language, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-author") || name == wxT("book-author-element"))
            DoReadElement(m_author, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-contributors") || name == wxT("book-contributors-element"))
            DoReadElement(m_contributors, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-publisher") || name == wxT("book-publisher-element"))
            DoReadElement(m_publisher, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-subject") || name == wxT("book-subject-element"))
            DoReadElement(m_subject, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-description") || name == wxT("book-description-element"))
            DoReadElement(m_description, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-date") || name == wxT("book-date-element"))
            DoReadElement(m_date, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-rights") || name == wxT("book-rights-element"))
            DoReadElement(m_rights, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-coverage") || name == wxT("book-coverage-element"))
            DoReadElement(m_coverage, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-type") || name == wxT("book-type-element"))
            DoReadElement(m_type, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-format") || name == wxT("book-format-element"))
            DoReadElement(m_format, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-relation") || name == wxT("book-relation-element"))
            DoReadElement(m_relation, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-source") || name == wxT("book-source-element"))
            DoReadElement(m_source, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-url") || name == wxT("book-url-element"))
            DoReadElement(m_url, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-series") || name == wxT("book-series-element"))
            DoReadElement(m_series, name, projectAttr, stream, dataStream);

        else if (name == wxT("book-series-index") || name == wxT("book-series-index-element"))
            DoReadElement(m_seriesIndex, name, projectAttr, stream, dataStream);

        else
        {
            // Forward compatibility - read the unknown element and throw it away.
            ebElement element;
            DoReadElement(element, name, projectAttr, stream, dataStream);
        }

        projectAttr.MakeNull();
    }

    m_customMetaData.Clear();
    int i;
    for (i = 0; i < customMetaDataCount; i++)
    {
        ebElement element;

        ReadElement(element, stream, dataStream);
        m_customMetaData.Add(element);
    }

#endif
    return true;
}

// Check custom metadata is only accessibility data
bool ebBasicInfo::CheckCustomMetadataIsOnlyAccessibility() const
{
    bool onlyAccessibility = true;
    wxString validProperties(wxT(",schema:accessMode,schema:accessibilityFeature,schema:accessibilityHazard,schema:accessModeSufficient,schema:accessibilitySummary,a11y:certifiedBy,a11y:certifierCredential,a11y:certifierReport,dcterms:conformsTo,dcterms:date,"));
    size_t i;
    for (i = 0; i < m_customMetaData.GetCount(); i++)
    {
        const ebElement& element(m_customMetaData[i]);
        if (element.GetName() == wxT("link"))
        {
            // Ignore
        }
        else if (element.GetName() == wxT("meta"))
        {
            size_t j;
            for (j = 0; j < element.GetCount(); j++)
            {
                const ebElementInstance& inst(element.GetInstance(j));
                if (inst.GetCount() == 0)
                {
                    // Ignore empty instance
                }
                else
                {
                    // Try Epub 3 form
                    wxString propertyValue = inst.GetAttributeValueString(wxT("property"));
                    if (validProperties.Find(wxString(wxT(",")) + propertyValue + wxT(",")) != wxNOT_FOUND)
                    {
                        // OK
                    }
                    else
                    {
                        // Try Epub 2 form
                        propertyValue = inst.GetAttributeValueString(wxT("name"));
                        if (validProperties.Find(wxString(wxT(",")) + propertyValue + wxT(",")) != wxNOT_FOUND)
                        {
                            // OK
                        }
                        else
                            onlyAccessibility = false;
                    }
                }
            }
        }
        else
            onlyAccessibility = false;

        if (!onlyAccessibility)
            break;
    }

    return onlyAccessibility;
}

// Check for presence of the given accessibility metadata
bool ebBasicInfo::HasAccessibilityAttribute(const wxString& attrName) const
{
    ebElement* el = FindMetadata(wxT("meta"));
    if (el)
    {
        size_t j;
        for (j = 0; j < el->GetCount(); j++)
        {
            const ebElementInstance& inst(el->GetInstance(j));
            if (inst.GetCount() == 0)
            {
                // Ignore empty instance
            }
            else
            {
                // Try Epub 3 form
                wxString propertyValue = inst.GetAttributeValueString(wxT("property"));
                if (propertyValue == attrName)
                    return true;
                else
                {
                    // Try Epub 2 form
                    propertyValue = inst.GetAttributeValueString(wxT("name"));
                    if (propertyValue == attrName)
                        return true;
                }
            }
        }
    }
    return false;
}

// Check for presence of all of the required accessibility metadata
bool ebBasicInfo::HasStandardAccessibilityAttributes() const
{
    return (HasAccessibilityAttribute(wxT("schema:accessMode")) &&
            HasAccessibilityAttribute(wxT("schema:accessibilityFeature")) &&
            HasAccessibilityAttribute(wxT("schema:accessibilityHazard")) &&
            HasAccessibilityAttribute(wxT("schema:accessModeSufficient")) &&
            HasAccessibilityAttribute(wxT("schema:accessibilitySummary")) &&
            /* HasAccessibilityAttribute(wxT("a11y:certifiedBy")) && */
            /* HasAccessibilityAttribute(wxT("a11y:certifierCredential")) && */
            /* HasAccessibilityAttribute(wxT("a11y:certifierReport")) && */ /* not essential */
            HasAccessibilityAttribute(wxT("dcterms:conformsTo"))
            );
}

bool ebBasicInfo::Save(wxOutputStream& stream)
{
#if ebUSE_COMPLEX_ATTRIBUTES
    wxDataOutputStream dataStream( stream );

    {
        wxDataStreamHelper helper(stream, dataStream);
        helper.Write((int) m_customMetaData.GetCount(), wxT("custom-meta-data-count"));
    }

    // Write basic information
    DoWriteElement(m_title,          wxT("book-title"), stream, dataStream);
    DoWriteElement(m_id,             wxT("book-id"), stream, dataStream);
    DoWriteElement(m_language,       wxT("book-language"), stream, dataStream);
    DoWriteElement(m_author,         wxT("book-author"), stream, dataStream);
    DoWriteElement(m_contributors,   wxT("book-contributors"), stream, dataStream);
    DoWriteElement(m_publisher,      wxT("book-publisher"), stream, dataStream);
    DoWriteElement(m_subject,        wxT("book-subject"), stream, dataStream);
    DoWriteElement(m_description,    wxT("book-description"), stream, dataStream);
    DoWriteElement(m_date,           wxT("book-date"), stream, dataStream);
    DoWriteElement(m_rights,         wxT("book-rights"), stream, dataStream);
    DoWriteElement(m_coverage,       wxT("book-coverage"), stream, dataStream);
    DoWriteElement(m_type,           wxT("book-type"), stream, dataStream);
    DoWriteElement(m_format,         wxT("book-format"), stream, dataStream);
    DoWriteElement(m_source,         wxT("book-source"), stream, dataStream);
    DoWriteElement(m_relation,       wxT("book-relation"), stream, dataStream);
    DoWriteElement(m_url,            wxT("book-url"), stream, dataStream);

    if (!GetSeries().IsEmpty())
        DoWriteElement(m_series,         wxT("book-series"), stream, dataStream);

    if (!GetSeriesIndex().IsEmpty())
        DoWriteElement(m_seriesIndex,    wxT("book-series-index"), stream, dataStream);

    wxDataStreamHelper helper(stream, dataStream);
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_customMetaData.GetCount(); i++)
    {
        WriteElement(m_customMetaData[i], stream, dataStream);
    }
#endif
    return true;
}

#if ebUSE_COMPLEX_ATTRIBUTES

bool ebBasicInfo::GetElements(ebElementPtrArray& elements)
{
    elements.Add(& m_title);
    elements.Add(& m_id);
    elements.Add(& m_language);
    elements.Add(& m_author);
    elements.Add(& m_contributors);
    elements.Add(& m_publisher);
    elements.Add(& m_url);
    elements.Add(& m_subject);
    elements.Add(& m_description);
    elements.Add(& m_date);
    elements.Add(& m_rights);
    elements.Add(& m_coverage);
    elements.Add(& m_type);
    elements.Add(& m_format);
    elements.Add(& m_source);
    elements.Add(& m_relation);
    elements.Add(& m_series);
    elements.Add(& m_seriesIndex);

    return true;
}

bool ebBasicInfo::DoReadElement(ebElement& value, const wxString& name, const wxVariant& attr, wxInputStream& stream, wxDataInputStream& dataStream)
{
    value.InitializeInstances();
    bool isElement = name.Find(wxT("-element")) != wxNOT_FOUND;

    if (isElement)
    {
        ReadElement(value, stream, dataStream);

        if (name == wxT("book-id-element"))
            ebEpubGenerator::AddIdentifierAttributes(value, true /* reset choices only */);
        else if (name == wxT("book-language-element"))
            ebEpubGenerator::AddLanguageAttributes(value, true /* reset choices only */);
        else if (name == wxT("book-author-element"))
            ebEpubGenerator::AddCreatorAttributes(value, true /* reset choices only */);
        else if (name == wxT("book-contributors-element"))
            ebEpubGenerator::AddContributorAttributes(value, true /* reset choices only */);
        else if (name == wxT("book-date-element"))
            ebEpubGenerator::AddDateAttributes(value, true /* reset choices only */);
    }
    else
    {
        if (name == wxT("book-id"))
            ebEpubGenerator::AddIdentifierAttributes(value);
        else if (name == wxT("book-language"))
            ebEpubGenerator::AddLanguageAttributes(value);
        else if (name == wxT("book-author"))
            ebEpubGenerator::AddCreatorAttributes(value);
        else if (name == wxT("book-contributors"))
            ebEpubGenerator::AddContributorAttributes(value);
        else if (name == wxT("book-date"))
            ebEpubGenerator::AddDateAttributes(value);

        value.SetDefaultValue(attr.GetString());
    }
    return true;
}

bool ebBasicInfo::DoWriteElement(const ebElement& value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write(wxVariant(wxEmptyString, name + wxT("-element")));
    return WriteElement(value, stream, dataStream);
}

#else
bool ebBasicInfo::DoReadElement(wxString& value, const wxString& name, const wxVariant& attr, wxInputStream& stream, wxDataInputStream& dataStream)
{
    value = attr.GetString();
    return true;
}

bool ebBasicInfo::DoWriteElement(const wxString& value, const wxString& name, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    return helper.Write(wxVariant(value, name));
}
#endif

#if ebUSE_COMPLEX_ATTRIBUTES
/// Read an element
bool ebBasicInfo::ReadElement(ebElement& element, wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);
    element.Clear();

    wxVariant attr;
    int instanceCount = 0;

    while (helper.Read(attr))
    {
        wxString name(attr.GetName());
        if (name == wxT("element-name"))
            element.SetName(attr.GetString());

        else if (name == wxT("element-display-name"))
            element.SetDisplayName(attr.GetString());

        else if (name == wxT("element-instance-count"))
            instanceCount = (int) attr.GetLong();

        else if (name == wxT("element-enabled"))
            element.Enable(attr.GetBool());

        attr.MakeNull();
    }

    int i;
    for (i = 0; i < instanceCount; i++)
    {
        ebElementInstance instance;
        wxVariant instanceVariant;
        int attrCount = 0;
        while (helper.Read(instanceVariant))
        {
            wxString name(instanceVariant.GetName());
            if (name == wxT("instance-attribute-count"))
                attrCount = (int) instanceVariant.GetLong();

            instanceVariant.MakeNull();
        }

        int j;
        for (j = 0; j < attrCount; j++)
        {
            wxVariant v;
            helper.Read(v);
            instance.SetAttributeValue(v.GetName(), v.GetString());
        }

        element.AddInstance(instance);
    }

    return true;
}

/// Writes an element
bool ebBasicInfo::WriteElement(const ebElement& element, wxOutputStream& stream, wxDataOutputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(wxVariant(element.GetName(), wxT("element-name")));
    helper.Write(wxVariant(element.GetDisplayName(), wxT("element-display-name")));
    helper.Write(wxVariant((long) element.GetCount(), wxT("element-instance-count")));
    helper.Write(wxVariant(element.IsEnabled(), wxT("element-enabled")));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < element.GetCount(); i++)
    {
        const ebElementInstance& inst = element.GetInstance(i);
        helper.Write(wxVariant((long) inst.GetCount(), wxT("instance-attribute-count")));
        helper.WriteEnd();
        size_t j;
        for (j = 0; j < inst.GetCount(); j++)
        {
            helper.Write(inst.GetAttribute(j));
        }
    }

    return true;
}
#endif

/*
 * Epub generation options
 */

void ebEpubOptions::Init()
{
    m_generateTitlePage = false;
    m_generateTOC = true;
    m_generateGuide = true;
    m_generateCoverPage = true;
    m_generateCSS = false;
    m_generateNCX = true;
    m_generateNavTOC = true;
    m_expandCoverImage = true;
    m_allowHtmlInText = false;
    m_takeTitleFromFirstLine = true;
    m_includeCoverInNavMap = false;
    m_importEncoding = wxT("UTF-8");
    m_exportEncoding = wxT("UTF-8");
    m_generateEpub = true;
    m_generateMobiPocket = false;
    m_kindleFormat = false;
    m_generateEpubForMobiPocket = false;
    m_useCalibreConvert = false;
    m_useRTL = false;
    m_useRTLPageProgression = false;
    m_useDiv = false;
    m_outputXMLDirective = true;
    m_excludeCoverFromReadingOrder = true;
    m_writeImageAsBackground = false;

    // CSS
    m_firstLineIndent = 10;
    m_paragraphSpacing = 10;

    m_compressionLevel = -1;

    m_useRelativeDimensions = true; // Use em in styles where possible
    m_emMMScaleFactor = 0.2; // mm to em scale factor
    m_emPointScaleFactor = 12.0; // pt to em scale factor, for fonts
    m_customPPI = 96;
    m_useCustomPPI = false;

    m_htmlFileExtension = wxT("xhtml");

    m_normalParaClass = wxT("p_normal");
    m_firstParaClass = wxT("p_first");
    m_sectionTitleClass = wxT("chapter_heading");
    m_classesPrecedingFirstPara = wxT("chapter_heading,toc_heading,center,right,caption");

    m_tocHeadingLevel = 1;

    // iBooks
    m_iBooks = false;
    m_iBooksGenerateDisplayOptions = false;
    m_iBooksSpecifiedFonts = false;
    m_fixedLayout = false;
    m_fixedAndReflowableLayout = false;
    m_openToSpread = false;
    m_showBinding = true;
    m_regionMagnification = false;

    m_coverSize = wxDefaultSize;

    m_generateAdobePageMap = false;
    m_generatePageList = false;

    m_epubVersion = wxT("2");
    m_htmlVersion = -1;
    //m_useXHTML = true;
    m_namespace = wxT("xmlns=\"http://www.w3.org/1999/xhtml\"");
}

void ebEpubOptions::Copy(const ebEpubOptions& options)
{
    m_generateTitlePage = options.m_generateTitlePage;
    m_generateTOC = options.m_generateTOC;
    m_generateNCX = options.m_generateNCX;
    m_generateNavTOC = options.m_generateNavTOC;
    m_generateGuide = options.m_generateGuide;
    m_generateCoverPage = options.m_generateCoverPage;
    m_generateCSS = options.m_generateCSS;
    m_expandCoverImage = options.m_expandCoverImage;
    m_allowHtmlInText = options.m_allowHtmlInText;
    m_takeTitleFromFirstLine = options.m_takeTitleFromFirstLine;
    m_importEncoding = options.m_importEncoding;
    m_generateEpub = options.m_generateEpub;
    m_generateMobiPocket = options.m_generateMobiPocket;
    m_kindleFormat = options.m_kindleFormat;
    m_generateEpubForMobiPocket = options.m_generateEpubForMobiPocket;
    m_useCalibreConvert = options.m_useCalibreConvert;
    m_excludeCoverFromReadingOrder = options.m_excludeCoverFromReadingOrder;
    m_useRTL = options.m_useRTL;
    m_useRTLPageProgression = options.m_useRTLPageProgression;
    m_useDiv = options.m_useDiv;
    m_xmlLanguage = options.m_xmlLanguage;
    m_includeCoverInNavMap = options.m_includeCoverInNavMap;
    m_outputXMLDirective = options.m_outputXMLDirective;

    // CSS
    m_firstLineIndent = options.m_firstLineIndent;
    m_paragraphSpacing = options.m_paragraphSpacing;
    m_useRelativeDimensions = options.m_useRelativeDimensions; // Use em in styles where possible
    m_emMMScaleFactor = options.m_emMMScaleFactor; // mm to em scale factor
    m_emPointScaleFactor = options.m_emPointScaleFactor; // pt to em scale factor
    m_customPPI = options.m_customPPI;
    m_useCustomPPI = options.m_useCustomPPI;
    m_htmlFileExtension= options.m_htmlFileExtension;

    m_compressionLevel = options.m_compressionLevel;

    m_normalParaClass = options.m_normalParaClass;
    m_firstParaClass = options.m_firstParaClass;
    m_sectionTitleClass = options.m_sectionTitleClass;
    m_classesPrecedingFirstPara = options.m_classesPrecedingFirstPara;

    m_tocHeadingClass = options.m_tocHeadingClass;
    m_tocHeadingLevel = options.m_tocHeadingLevel;
    m_tocEntryClass = options.m_tocEntryClass;
    m_viewportContent = options.m_viewportContent;

    // iBooks
    m_iBooks = options.m_iBooks;
    m_iBooksGenerateDisplayOptions = options.m_iBooksGenerateDisplayOptions;
    m_iBooksSpecifiedFonts = options.m_iBooksSpecifiedFonts;
    m_fixedLayout = options.m_fixedLayout;
    m_fixedAndReflowableLayout = options.m_fixedAndReflowableLayout;

    m_coverBackgroundColour = options.m_coverBackgroundColour;

    m_epubVersion = options.m_epubVersion;
    m_dtbVersion = options.m_dtbVersion;
    m_htmlVersion = options.m_htmlVersion;
    //m_useXHTML = options.m_useXHTML;
    m_namespace = options.m_namespace;
    m_epubPackagePrefix = options.m_epubPackagePrefix;
    m_epubMetadataNamespaces = options.m_epubMetadataNamespaces;

    m_orientationLock = options.m_orientationLock;
    m_extraMetadata = options.m_extraMetadata;
    m_extraMetadataComment = options.m_extraMetadataComment;

    m_generateAdobePageMap = options.m_generateAdobePageMap;
    m_generatePageList = options.m_generatePageList;

    m_narrationHighlightingClass = options.m_narrationHighlightingClass;

    m_kindlegenLocale = options.m_kindlegenLocale;
    m_fontObfuscation = options.m_fontObfuscation;

    m_fixedWidth = options.m_fixedWidth;
    m_fixedHeight = options.m_fixedHeight;
    m_coverSize = options.m_coverSize;
    m_bookType = options.m_bookType;
    m_regionMagnification = options.m_regionMagnification;
    m_synthesizeSpreads = options.m_synthesizeSpreads;
    m_pagesPerSpread = options.m_pagesPerSpread;
    m_openToSpread = options.m_openToSpread;
    m_showBinding = options.m_showBinding;
    m_writeImageAsBackground = options.m_writeImageAsBackground;

    m_coverHTML = options.m_coverHTML;
    m_coverHeader = options.m_coverHeader;
    m_coverFooter = options.m_coverFooter;
    m_coverImageStyle = options.m_coverImageStyle;

    m_navMapTopBookmark = options.m_navMapTopBookmark;
}

bool ebEpubOptions::operator==(const ebEpubOptions& options) const
{
    return (
    m_generateTitlePage == options.m_generateTitlePage &&
    m_generateTOC == options.m_generateTOC &&
    m_generateNCX == options.m_generateNCX &&
    m_generateNavTOC == options.m_generateNavTOC &&
    m_generateGuide == options.m_generateGuide &&
    m_generateCoverPage == options.m_generateCoverPage &&
    m_generateCSS == options.m_generateCSS &&
    m_expandCoverImage == options.m_expandCoverImage &&
    m_allowHtmlInText == options.m_allowHtmlInText &&
    m_takeTitleFromFirstLine == options.m_takeTitleFromFirstLine &&
    m_importEncoding == options.m_importEncoding &&
    m_generateEpub == options.m_generateEpub &&
    m_generateMobiPocket == options.m_generateMobiPocket &&
    m_kindleFormat == options.m_kindleFormat &&
    m_generateEpubForMobiPocket == options.m_generateEpubForMobiPocket &&
    m_useCalibreConvert == options.m_useCalibreConvert &&
    m_excludeCoverFromReadingOrder == options.m_excludeCoverFromReadingOrder &&
    m_useRTL == options.m_useRTL &&
    m_useRTLPageProgression == options.m_useRTLPageProgression &&
    m_useDiv == options.m_useDiv &&
    m_xmlLanguage == options.m_xmlLanguage &&
    m_includeCoverInNavMap == options.m_includeCoverInNavMap &&
    m_outputXMLDirective == options.m_outputXMLDirective &&

    // CSS
    m_firstLineIndent == options.m_firstLineIndent &&
    m_paragraphSpacing == options.m_paragraphSpacing &&
    m_useRelativeDimensions == options.m_useRelativeDimensions && // Use em in styles where possible
    m_emMMScaleFactor == options.m_emMMScaleFactor && // mm to em scale factor
    m_emPointScaleFactor == options.m_emPointScaleFactor && // pt to em scale factor
    m_customPPI == options.m_customPPI &&
    m_useCustomPPI == options.m_useCustomPPI &&
    m_htmlFileExtension == options.m_htmlFileExtension &&

    m_compressionLevel == options.m_compressionLevel &&

    m_normalParaClass == options.m_normalParaClass &&
    m_firstParaClass == options.m_firstParaClass &&
    m_sectionTitleClass == options.m_sectionTitleClass &&
    m_classesPrecedingFirstPara == options.m_classesPrecedingFirstPara &&

    m_tocHeadingClass == options.m_tocHeadingClass &&
    m_tocHeadingLevel == options.m_tocHeadingLevel &&
    m_tocEntryClass == options.m_tocEntryClass &&
    m_viewportContent == options.m_viewportContent &&

    // iBooks
    m_iBooks == options.m_iBooks &&
    m_iBooksGenerateDisplayOptions == options.m_iBooksGenerateDisplayOptions &&
    m_iBooksSpecifiedFonts == options.m_iBooksSpecifiedFonts &&
    m_fixedLayout == options.m_fixedLayout &&
    m_fixedAndReflowableLayout == options.m_fixedAndReflowableLayout &&

    m_coverBackgroundColour == options.m_coverBackgroundColour &&

    m_epubVersion == options.m_epubVersion &&
    m_dtbVersion == options.m_dtbVersion &&
    m_htmlVersion == options.m_htmlVersion &&
    //m_useXHTML == options.m_useXHTML &&
    m_namespace == options.m_namespace &&
    m_epubPackagePrefix == options.m_epubPackagePrefix &&
    m_epubMetadataNamespaces == options.m_epubMetadataNamespaces &&

    m_orientationLock == options.m_orientationLock &&
    m_extraMetadata == options.m_extraMetadata &&
    m_extraMetadataComment == options.m_extraMetadataComment &&

    m_generateAdobePageMap == options.m_generateAdobePageMap &&
    m_generatePageList == options.m_generatePageList &&

    m_narrationHighlightingClass == options.m_narrationHighlightingClass &&

    m_kindlegenLocale == options.m_kindlegenLocale &&

    m_fontObfuscation == options.m_fontObfuscation &&

    m_fixedWidth == options.m_fixedWidth &&
    m_fixedHeight == options.m_fixedHeight &&
    m_coverSize == options.m_coverSize &&
    m_bookType == options.m_bookType &&
    m_regionMagnification == options.m_regionMagnification &&
    m_synthesizeSpreads == options.m_synthesizeSpreads &&
    m_pagesPerSpread == options.m_pagesPerSpread &&
    m_openToSpread == options.m_openToSpread &&
    m_showBinding == options.m_showBinding &&
    m_writeImageAsBackground == options.m_writeImageAsBackground &&

    m_coverHTML == options.m_coverHTML &&
    m_coverHeader == options.m_coverHeader &&
    m_coverFooter == options.m_coverFooter &&
    m_coverImageStyle == options.m_coverImageStyle &&
    
    m_navMapTopBookmark == options.m_navMapTopBookmark
    );
}

// Returns the major Epub version, e.g. 2 or 3.
int ebEpubOptions::GetMajorEpubVersion() const
{
    if (m_epubVersion.IsEmpty())
        return 2;
    else
    {
        int ver = wxAtoi(m_epubVersion);
        if (ver < 2)
            return 2;
        else
            return ver;
    }
}

// Returns the major DTB version, e.g. 2 or 3.
int ebEpubOptions::GetMajorDTBVersion() const
{
    if (m_dtbVersion.IsEmpty())
        return 3;
    else
    {
        int ver = wxAtoi(m_dtbVersion);
        if (ver < 2)
            return 2;
        else
            return ver;
    }
}

bool ebEpubOptions::Write(wxOutputStream& stream)
{
    wxDataOutputStream dataStream( stream );
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(wxVariant(m_generateTitlePage,    wxT("epub-option-generate-title-page")));
    helper.Write(wxVariant(m_generateGuide,        wxT("epub-option-generate-guide")));
    helper.Write(wxVariant(m_generateTOC,          wxT("epub-option-generate-toc")));
    helper.Write(wxVariant(m_generateNCX,          wxT("epub-option-generate-ncx")));
    helper.Write(wxVariant(m_generateNavTOC,       wxT("epub-option-generate-navtoc")));
    helper.Write(wxVariant(m_generateCoverPage,    wxT("epub-option-generate-cover-page")));
    helper.Write(wxVariant(m_generateCSS,          wxT("epub-option-generate-css")));
    helper.Write(wxVariant(m_expandCoverImage,     wxT("epub-option-expand-cover-image")));
    helper.Write(wxVariant(m_coverBackgroundColour, wxT("epub-option-cover-background-colour")));
    helper.Write(wxVariant(m_allowHtmlInText,      wxT("epub-option-allow-html-in-text")));
    helper.Write(wxVariant(m_takeTitleFromFirstLine, wxT("epub-option-take-title-from-first-line")));
    helper.Write(wxVariant(m_importEncoding,       wxT("epub-option-import-encoding")));
    helper.Write(wxVariant(m_generateEpub,         wxT("epub-option-generate-epub")));
    helper.Write(wxVariant(m_generateMobiPocket,   wxT("epub-option-generate-mobipocket")));
    helper.Write(wxVariant(m_kindleFormat,         wxT("epub-option-kindle-format")));
    helper.Write(wxVariant(m_generateEpubForMobiPocket,   wxT("epub-option-generate-epub-for-mobipocket")));
    helper.Write(wxVariant(m_useCalibreConvert,    wxT("epub-option-use-calibre-convert")));
    helper.Write(wxVariant(m_firstLineIndent,      wxT("epub-option-first-line-indent")));
    helper.Write(wxVariant(m_paragraphSpacing,     wxT("epub-option-paragraph-spacing")));
    helper.Write(wxVariant(m_useRTL,               wxT("epub-option-rtl")));
    helper.Write(wxVariant(m_useRTLPageProgression, wxT("epub-option-rtl-page-progression")));
    helper.Write(wxVariant(m_useDiv,               wxT("epub-option-use-div")));
    helper.Write(wxVariant(m_xmlLanguage,          wxT("epub-option-xml-language")));
    helper.Write(wxVariant(m_includeCoverInNavMap, wxT("epub-option-show-cover-in-navmap")));
    helper.Write(wxVariant(m_excludeCoverFromReadingOrder, wxT("epub-option-exclude-cover-from-reading-order")));
    helper.Write(wxVariant(m_normalParaClass,       wxT("epub-option-normal-para-class")));
    helper.Write(wxVariant(m_firstParaClass,        wxT("epub-option-first-para-class")));
    helper.Write(wxVariant(m_sectionTitleClass,     wxT("epub-option-section-title-class")));
    helper.Write(wxVariant(m_tocHeadingClass,       wxT("epub-option-toc-heading-class")));
    helper.Write(wxVariant(m_tocHeadingLevel,       wxT("epub-option-toc-heading-level")));
    helper.Write(wxVariant(m_tocEntryClass,         wxT("epub-option-toc-entry-class")));
    helper.Write(wxVariant(m_classesPrecedingFirstPara, wxT("epub-option-classes-preceding-first-para")));
    helper.Write(wxVariant(m_useRelativeDimensions, wxT("epub-options-use-relative-dimensions")));
    helper.Write(wxVariant(m_emMMScaleFactor,       wxT("epub-options-em-mm-scale-factor")));
    helper.Write(wxVariant(m_emPointScaleFactor,    wxT("epub-options-em-point-scale-factor")));
    helper.Write(wxVariant(m_customPPI,             wxT("epub-options-custom-ppi")));
    helper.Write(wxVariant(m_useCustomPPI,          wxT("epub-options-use-custom-ppi")));
    helper.Write(wxVariant(m_viewportContent,       wxT("epub-options-viewport-content")));
    helper.Write(wxVariant(m_iBooks,                wxT("epub-options-ibooks")));
    helper.Write(wxVariant(m_iBooksGenerateDisplayOptions, wxT("epub-options-generate-display-options")));
    helper.Write(wxVariant(m_iBooksSpecifiedFonts,  wxT("epub-options-ibooks-specified-fonts")));
    helper.Write(wxVariant(m_fixedLayout,           wxT("epub-options-fixed-layout")));
    helper.Write(wxVariant(m_fixedAndReflowableLayout, wxT("epub-options-fixed-and-reflowable-layout")));
    helper.Write(wxVariant(m_epubVersion,           wxT("epub-options-epub-version")));
    helper.Write(wxVariant(m_htmlVersion,           wxT("epub-options-html-version")));
    //helper.Write(wxVariant(m_useXHTML,              wxT("epub-options-use-xhtml")));
    helper.Write(wxVariant(m_namespace,             wxT("epub-options-namespace")));
    helper.Write(wxVariant(m_orientationLock,       wxT("epub-options-orientation-lock")));
    helper.Write(wxVariant(m_extraMetadata,         wxT("epub-options-extra-metadata")));
    if (!m_extraMetadataComment.IsEmpty())
        helper.Write(wxVariant(m_extraMetadataComment,  wxT("epub-options-extra-metadata-comment")));
    helper.Write(wxVariant(m_htmlFileExtension,     wxT("epub-options-html-file-extension")));
    helper.Write(wxVariant(m_fixedWidth,            wxT("epub-options-fixed-width")));
    helper.Write(wxVariant(m_fixedHeight,           wxT("epub-options-fixed-height")));
    helper.Write(wxVariant(m_coverSize.x,           wxT("epub-options-cover-width")));
    helper.Write(wxVariant(m_coverSize.y,           wxT("epub-options-cover-height")));
    helper.Write(wxVariant(m_bookType,              wxT("epub-options-book-type")));
    helper.Write(wxVariant(m_regionMagnification,   wxT("epub-options-region-magnification")));
    helper.Write(wxVariant(m_synthesizeSpreads,     wxT("epub-options-synthesize-spreads")));
    helper.Write(wxVariant(m_pagesPerSpread,        wxT("epub-options-pages-per-spread")));
    helper.Write(wxVariant(m_openToSpread,          wxT("epub-options-open-to-spread")));
    helper.Write(wxVariant(m_showBinding,           wxT("epub-options-show-binding")));
    helper.Write(wxVariant(m_writeImageAsBackground, wxT("epub-options-write-image-as-background")));
    helper.Write(wxVariant(m_coverHTML,             wxT("epub-options-cover-html")));
    helper.Write(wxVariant(m_coverImageStyle,       wxT("epub-options-cover-image-style")));
    helper.Write(wxVariant(m_narrationHighlightingClass, wxT("epub-options-narration-highlighting-class")));
    helper.Write(wxVariant(m_generateAdobePageMap,  wxT("epub-options-generate-adobe-page-map")));
    helper.Write(wxVariant(m_generatePageList,      wxT("epub-options-generate-page-list")));
    helper.Write(wxVariant(m_kindlegenLocale,       wxT("epub-options-kindlegen-locale")));
    if (!m_fontObfuscation.IsEmpty() && m_fontObfuscation != wxT("(none)"))
        helper.Write(wxVariant(m_fontObfuscation,       wxT("epub-options-font-obfuscation")));

    helper.Write(wxVariant(m_navMapTopBookmark,     wxT("epub-options-navmap-top-bookmark")));

    helper.WriteEnd();

    return true;
}

bool ebEpubOptions::Read(wxInputStream& stream)
{
    wxDataInputStream dataStream( stream );
    wxDataStreamHelper helper(stream, dataStream);

    wxVariant attr;

    while (helper.Read(attr))
    {
        wxString name(attr.GetName());

        // Read options information
        if (name == wxT("epub-option-generate-title-page"))
            m_generateTitlePage = attr.GetBool();
        else if (name == wxT("epub-option-generate-guide"))
            m_generateGuide = attr.GetBool();
        else if (name == wxT("epub-option-generate-toc"))
            m_generateTOC = attr.GetBool();
        else if (name == wxT("epub-option-generate-ncx"))
            m_generateNCX = attr.GetBool();
        else if (name == wxT("epub-option-generate-navtoc"))
            m_generateNavTOC = attr.GetBool();
        else if (name == wxT("epub-option-generate-cover-page"))
            m_generateCoverPage = attr.GetBool();
        else if (name == wxT("epub-option-generate-css"))
            m_generateCSS = attr.GetBool();
        else if (name == wxT("epub-option-expand-cover-image"))
            m_expandCoverImage = attr.GetBool();
        else if (name == wxT("epub-option-allow-html-in-text"))
            m_allowHtmlInText = attr.GetBool();
        else if (name == wxT("epub-option-take-title-from-first-line"))
            m_takeTitleFromFirstLine = attr.GetBool();
        else if (name == wxT("epub-option-import-encoding"))
            m_importEncoding = attr.GetString();
        else if (name == wxT("epub-option-generate-epub"))
            m_generateEpub = attr.GetBool();
        else if (name == wxT("epub-option-generate-mobipocket"))
            m_generateMobiPocket = attr.GetBool();
        else if (name == wxT("epub-options-kindle-format"))
            m_kindleFormat = attr.GetBool();
        else if (name == wxT("epub-option-generate-epub-for-mobipocket"))
            m_generateEpubForMobiPocket = attr.GetBool();
        else if (name == wxT("epub-option-use-calibre-convert"))
            m_useCalibreConvert = attr.GetBool();
        else if (name == wxT("epub-option-first-line-indent"))
            m_firstLineIndent = (int) attr.GetLong();
        else if (name == wxT("epub-option-paragraph-spacing"))
            m_paragraphSpacing = (int) attr.GetLong();
        else if (name == wxT("epub-option-rtl"))
            m_useRTL = attr.GetBool();
        else if (name == wxT("epub-option-rtl-page-progression"))
            m_useRTLPageProgression = attr.GetBool();
        else if (name == wxT("epub-option-use-div"))
            m_useDiv = attr.GetBool();
        else if (name == wxT("epub-option-xml-language"))
            m_xmlLanguage = attr.GetString();
        else if (name == wxT("epub-option-show-cover-in-navmap"))
            m_includeCoverInNavMap = attr.GetBool();
        else if (name == wxT("epub-options-cover-background-colour"))
            m_coverBackgroundColour = attr.GetString();
        else if (name == wxT("epub-option-normal-para-class"))
             m_normalParaClass= attr.GetString();
        else if (name == wxT("epub-option-first-para-class"))
             m_firstParaClass= attr.GetString();
        else if (name == wxT("epub-option-section-title-class"))
             m_sectionTitleClass = attr.GetString();
        else if (name == wxT("epub-option-toc-heading-class"))
             m_tocHeadingClass = attr.GetString();
        else if (name == wxT("epub-option-toc-heading-level"))
             m_tocHeadingLevel = (int) attr.GetLong();
        else if (name == wxT("epub-option-toc-entry-class"))
             m_tocEntryClass = attr.GetString();
        else if (name == wxT("epub-option-classes-preceding-first-para"))
             m_classesPrecedingFirstPara = attr.GetString();
        else if (name == wxT("epub-options-use-relative-dimensions"))
            m_useRelativeDimensions = attr.GetBool();
        else if (name == wxT("epub-options-em-mm-scale-factor"))
            m_emMMScaleFactor = attr.GetDouble();
        else if (name == wxT("epub-options-custom-ppi"))
            m_customPPI = attr.GetLong();
        else if (name == wxT("epub-options-use-custom-ppi"))
            m_useCustomPPI = attr.GetBool();
        else if (name == wxT("epub-options-em-point-scale-factor"))
            m_emPointScaleFactor = attr.GetDouble();
        else if (name == wxT("epub-option-exclude-cover-from-reading-order"))
            m_excludeCoverFromReadingOrder = attr.GetBool();
        else if (name == wxT("epub-option-viewport-content"))
            m_viewportContent = attr.GetString();
        else if (name == wxT("epub-options-generate-display-options"))
            m_iBooksGenerateDisplayOptions = attr.GetBool();
        else if (name == wxT("epub-options-ibooks"))
            m_iBooks = attr.GetBool();
        else if (name == wxT("epub-options-ibooks-specified-fonts"))
            m_iBooksSpecifiedFonts = attr.GetBool();
        else if (name == wxT("epub-options-fixed-layout"))
            m_fixedLayout = attr.GetBool();
        else if (name == wxT("epub-options-fixed-and-reflowable-layout"))
            m_fixedAndReflowableLayout = attr.GetBool();
        else if (name == wxT("epub-options-fixed-width"))
            m_fixedWidth = attr.GetString();
        else if (name == wxT("epub-options-fixed-height"))
            m_fixedHeight = attr.GetString();
        else if (name == wxT("epub-options-cover-width"))
            m_coverSize.x = (int) attr.GetLong();
        else if (name == wxT("epub-options-cover-height"))
            m_coverSize.y = (int) attr.GetLong();
        else if (name == wxT("epub-options-book-type"))
            m_bookType = attr.GetString();
        else if (name == wxT("epub-options-region-magnification"))
            m_regionMagnification = attr.GetBool();
        else if (name == wxT("epub-options-synthesize-spreads"))
            m_synthesizeSpreads = attr.GetString();
        else if (name == wxT("epub-options-pages-per-spread"))
            m_pagesPerSpread = attr.GetString();
        else if (name == wxT("epub-options-open-to-spread"))
            m_openToSpread = attr.GetBool();
        else if (name == wxT("epub-options-show-binding"))
            m_showBinding = attr.GetBool();
        else if (name == wxT("epub-options-write-image-as-background"))
            m_writeImageAsBackground = attr.GetBool();
        else if (name == wxT("epub-options-epub-version"))
            m_epubVersion = attr.GetString();
        else if (name == wxT("epub-options-html-version"))
            m_htmlVersion = attr.GetLong();
        //else if (name == wxT("epub-options-use-xhtml"))
        //    m_useXHTML = attr.GetBool();
        else if (name == wxT("epub-options-namespace"))
            m_namespace = attr.GetString();
        else if (name == wxT("epub-options-orientation-lock"))
            m_orientationLock = attr.GetString();
        else if (name == wxT("epub-options-extra-metadata"))
            m_extraMetadata = attr.GetString();
        else if (name == wxT("epub-options-extra-metadata-comment"))
            m_extraMetadataComment = attr.GetString();
        else if (name == wxT("epub-options-html-file-extension"))
            m_htmlFileExtension= attr.GetString();
        else if (name == wxT("epub-options-cover-html"))
            m_coverHTML = attr.GetString();
        else if (name == wxT("epub-options-cover-image-style"))
            m_coverImageStyle = attr.GetString();
        else if (name == wxT("epub-options-narration-highlighting-class"))
            m_narrationHighlightingClass = attr.GetString();
        else if (name == wxT("epub-options-generate-adobe-page-map"))
            m_generateAdobePageMap = attr.GetBool();
        else if (name == wxT("epub-options-generate-page-list"))
            m_generatePageList = attr.GetBool();
        else if (name == wxT("epub-options-kindlegen-locale"))
            m_kindlegenLocale = attr.GetString();
        else if (name == wxT("epub-options-font-obfuscation"))
            m_fontObfuscation = attr.GetString();

        else if (name == wxT("epub-options-navmap-top-bookmark"))
            m_navMapTopBookmark = attr.GetString();

        attr.MakeNull();
    }

    return true;
}


/*
 * HTML content file storage
 */

void ebHtmlFile::Init()
{
    m_showInTOC = true;
    m_showInNavMap = true;
    m_includeInSpine = true;
    m_level = 1;
    m_mediaOverlayDuration = 0.0;
    m_scripted = false;
    m_usesSVG = false;
    m_usesMathML = false;
    m_usesRemoteResources = false;
    m_guideType = wxT("(none)");
    m_external = false;
    m_encrypted = false;
}

void ebHtmlFile::Copy(const ebHtmlFile& f)
{
    m_fileLocation = f.m_fileLocation;
    m_guideType = f.m_guideType;
    m_manifestProperties = f.m_manifestProperties;
    m_showInTOC = f.m_showInTOC;
    m_showInNavMap = f.m_showInNavMap;
    m_includeInSpine = f.m_includeInSpine;
    m_tocTitle = f.m_tocTitle;
    m_mediaType = f.m_mediaType;
    m_mediaOverlay = f.m_mediaOverlay;
    m_level = f.m_level;
    m_anchor = f.m_anchor;
    m_scripted = f.m_scripted;
    m_usesSVG = f.m_usesSVG;
    m_usesMathML = f.m_usesMathML;
    m_usesRemoteResources = f.m_usesRemoteResources;
    m_properties = f.m_properties;
    m_mediaOverlayDuration = f.m_mediaOverlayDuration;
    m_fixedLayout = f.m_fixedLayout;
    m_id = f.m_id;
    m_external = f.m_external;
    m_encrypted = f.m_encrypted;
}

bool ebHtmlFile::operator==(const ebHtmlFile& f) const
{
    return (
            m_fileLocation == f.m_fileLocation &&
            m_guideType == f.m_guideType &&
            m_manifestProperties == f.m_manifestProperties &&
            m_showInTOC == f.m_showInTOC &&
            m_showInNavMap == f.m_showInNavMap &&
            m_includeInSpine == f.m_includeInSpine &&
            m_tocTitle == f.m_tocTitle &&
            m_mediaType == f.m_mediaType &&
            m_mediaOverlay == f.m_mediaOverlay &&
            m_level == f.m_level &&
            m_anchor == f.m_anchor &&
            m_scripted == f.m_scripted &&
            m_usesSVG == f.m_usesSVG &&
            m_usesMathML == f.m_usesMathML &&
            m_usesRemoteResources == f.m_usesRemoteResources &&
            m_properties == f.m_properties &&
            m_mediaOverlayDuration == f.m_mediaOverlayDuration &&
            m_fixedLayout == f.m_fixedLayout &&
            m_id == f.m_id &&
            m_external == f.m_external &&
            m_encrypted == f.m_encrypted
        );
}

// Is this an HTML file? If not, we assume it's a plain text file.
bool ebHtmlFile::IsHtmlFile() const
{
    if (GetExternal())
        return false;

    wxString ext = FileUtilities::GetExtension(m_fileLocation).Lower();
    if (ext == wxT("html") || ext == wxT("htm") || ext == wxT("xml") || ext == wxT("xhtml"))
        return true;
    else
        return false;
}

// Is this a plain text file (extension txt)?
bool ebHtmlFile::IsTextFile() const
{
    if (GetExternal())
        return false;

    wxString ext = FileUtilities::GetExtension(m_fileLocation).Lower();
    if (ext == wxT("txt"))
        return true;
    else
        return false;
}

// Is this an image file?
bool ebHtmlFile::IsImageFile() const
{
    return (wxImageBlock::DetermineImageType(m_fileLocation) != -1);
}

// Is this an XPGT file?
bool ebHtmlFile::IsXPGTFile() const
{
    wxString ext = FileUtilities::GetExtension(m_fileLocation).Lower();
    if (ext == wxT("xpgt"))
        return true;
    else
        return false;
}

// Return an absolute HTML file, even if it's a text file.
wxString ebHtmlFile::GetAbsoluteHtmlFile(const ebFileLocations& locations, const ebEpubOptions& options) const
{
    wxString filename = m_fileLocation;
    if (!IsHtmlFile())
    {
        FileUtilities::StripExtension(filename);
        wxString ext = options.m_htmlFileExtension.Lower();
        if (ext.IsEmpty())
            ext = wxT("html");
        filename += wxT(".");
        filename += ext;
    }
    if (!wxIsAbsolutePath(filename))
        filename = FileUtilities::AppendPaths(locations.m_projectFolder, filename);
    return filename;
}

// Return an absolute file
wxString ebHtmlFile::GetAbsoluteFile(const ebFileLocations& locations) const
{
    wxString filename = m_fileLocation;
    if (!wxIsAbsolutePath(filename))
        filename = FileUtilities::AppendPaths(locations.m_projectFolder, filename);
    return filename;
}

// Return a relative HTML file, even if it's a text file.
wxString ebHtmlFile::GetRelativeHtmlFile(const ebFileLocations& locations, const ebEpubOptions& options) const
{
    wxString filename(GetRelativeFile(locations));
    if (!IsHtmlFile())
    {
        wxString ext = options.m_htmlFileExtension.Lower();
        if (ext.IsEmpty() || ext == wxT("txt"))
        {
            ext = wxT("html");
            FileUtilities::StripExtension(filename);
            filename += wxT(".");
            filename += ext;
        }
    }
    return filename;
}

// Return a relative file
wxString ebHtmlFile::GetRelativeFile(const ebFileLocations& locations) const
{
    return ebMakeRelative(m_fileLocation, locations.m_projectFolder);
}

/*
 * File locations
 */

ebFileLocations::ebFileLocations()
{
    m_contentSubfolder = wxT("OPS");
    m_opfFile = wxT("content.opf");
}

void ebFileLocations::Copy(const ebFileLocations& info, bool exceptHtmlFiles)
{
    m_projectFolder = info.m_projectFolder;
    m_workingFolder = info.m_workingFolder;
    m_contentSubfolder = info.m_contentSubfolder;
    m_destinationFile = info.m_destinationFile;
    m_cssFile = info.m_cssFile;
    m_opfFile = info.m_opfFile;
    m_coverImageFile = info.m_coverImageFile;

    if (!exceptHtmlFiles)
        m_htmlFiles = info.m_htmlFiles;
}

bool ebFileLocations::operator==(const ebFileLocations& info) const
{
    if (!(  m_projectFolder == info.m_projectFolder &&
            m_workingFolder == info.m_workingFolder &&
            m_contentSubfolder == info.m_contentSubfolder &&
            m_destinationFile == info.m_destinationFile &&
            m_cssFile == info.m_cssFile &&
            m_opfFile == info.m_opfFile &&
            m_coverImageFile == info.m_coverImageFile))
            return false;

    if (m_htmlFiles.GetCount() != info.m_htmlFiles.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_htmlFiles.GetCount(); i++)
    {
        if (!(m_htmlFiles[i] == info.m_htmlFiles[i]))
            return false;
    }

    return true;
}

wxString ebFileLocations::GetAbsoluteLocation(const wxString& path) const
{
    if (wxIsAbsolutePath(path) || path.IsEmpty())
        return path;

    return FileUtilities::AppendPaths(m_projectFolder, path);
}

// Find the index of the HTML filename
int ebFileLocations::FindHtmlFileByFilename(const wxString& filename, const ebEpubOptions& options)
{
    wxString f(filename);
    if (wxIsAbsolutePath(f))
        f = ebMakeRelative(f, m_projectFolder);
    f.Replace(wxT("\\"), wxT("/"));

    size_t i;
    for (i = 0; i < m_htmlFiles.GetCount(); i++)
    {
        wxString f2(m_htmlFiles[i].GetRelativeHtmlFile(* this, options));
        f2.Replace(wxT("\\"), wxT("/"));
        if (f2 == f)
            return i;
    }
    return -1;
}

// Find the index of the filename
int ebFileLocations::FindFileByFilename(const wxString& filename, bool useRawLocation)
{
    wxString f(filename);
    if (!useRawLocation)
    {
        if (wxIsAbsolutePath(f))
            f = ebMakeRelative(f, m_projectFolder);
        f.Replace(wxT("\\"), wxT("/"));
    }

    size_t i;
    for (i = 0; i < m_htmlFiles.GetCount(); i++)
    {
        if (useRawLocation)
        {
            if (m_htmlFiles[i].m_fileLocation == f)
                return i;
        }
        else
        {
            wxString f2(m_htmlFiles[i].GetRelativeFile(* this));
            f2.Replace(wxT("\\"), wxT("/"));
            if (f2 == f)
                return i;
        }
    }
    return -1;
}


/*
 * Generated content information
 */

void ebGeneratedContentInfo::Init(const ebEpubOptions& options)
{
    wxString ext = options.m_htmlFileExtension.Lower();
    if (ext.IsEmpty())
        ext = wxT("html");
    m_tocFilename = wxString(wxT("TableOfContents.")) + ext;
    m_tocTitle = wxT("Table of Contents"); // not translated since we may use string table

    m_coverPageFilename = wxString(wxT("CoverPage.")) + ext;
    m_coverPageTitle = wxT("Cover Page"); // not translated since we may use string table

    m_titlePageFilename = wxString(wxT("TitlePage.")) + ext;
    m_titlePageTitle = wxEmptyString; // Not used - assume is the same as the book title

    m_pageMapFilename = wxString(wxT("pageMap.xml"));
}

void ebGeneratedContentInfo::Copy(const ebGeneratedContentInfo& content)
{
    m_tocFilename = content.m_tocFilename;
    m_tocTitle = content.m_tocTitle;

    m_coverPageFilename = content.m_coverPageFilename;
    m_coverPageTitle = content.m_coverPageTitle;

    m_titlePageFilename = content.m_titlePageFilename;
    m_titlePageTitle = content.m_titlePageTitle;

    m_pageMapFilename = content.m_pageMapFilename;
}

/*
 * .epub generator
 */

wxArrayString ebEpubGenerator::m_validGuideTypesEpub2;
wxArrayString ebEpubGenerator::m_validGuideTypesEpub3;
wxArrayString ebEpubGenerator::m_epubGuideTypesMapping2;
wxArrayString ebEpubGenerator::m_epubGuideTypesMapping3;

class ebEpubModule: public wxModule
{
    DECLARE_DYNAMIC_CLASS(ebEpubModule)

    public:
        virtual bool OnInit()
        {
            ebEpubGenerator::InitializeGuideTypes();
            return true;
        }
        virtual void OnExit()
        {
            ebEpubGenerator::ClearGuideTypes();
        }
};

IMPLEMENT_DYNAMIC_CLASS(ebEpubModule, wxModule)

void ebEpubGenerator::Init()
{
    m_verbosity = ebEPUB_OUTPUT_VERBOSE;
    m_stringTable = NULL;
    m_progressDialog = NULL;
    m_currentProgressStep = 0;
}

void ebEpubGenerator::Copy(const ebEpubGenerator& gen)
{
    m_locations = gen.m_locations;
    m_basicInfo = gen.m_basicInfo;
    m_options = gen.m_options;

    m_navMap = gen.m_navMap;
    m_extraNavMaps = gen.m_extraNavMaps;
    m_pageMap = gen.m_pageMap;

    m_log = gen.m_log;
    m_verbosity = gen.m_verbosity;

    m_relativeZipFiles = gen.m_relativeZipFiles;
    m_absoluteZipFiles = gen.m_absoluteZipFiles;

    //m_imageFiles = gen.m_imageFiles;

    m_mobigenCommand = gen.m_mobigenCommand;
    m_calibreConvertCommand = gen.m_calibreConvertCommand;
}

// Generate the .epub
bool ebEpubGenerator::GenerateEpub()
{
    return DoGenerate();
}

// Helper function
bool ebEpubGenerator::DoGenerate()
{
    wxString relativeEpubPath = wxFileNameFromPath(GetFileLocations().m_destinationFile);
    wxString relativeMobiPocketPath = relativeEpubPath;
    FileUtilities::StripExtension(relativeMobiPocketPath);
    relativeMobiPocketPath += wxT(".mobi");

    m_errorCode = GenerationError_Success;

    if (GetProgressDialog())
    {
        if (!GetProgressDialog()->Update(m_currentProgressStep, wxString(_("Creating content for")) + wxT(" ") + relativeEpubPath + wxT("...")))
            return false;

        m_currentProgressStep ++;
    }

    Clear();

    if (!InitialChecks())
    {
        return false;
    }

    //if (!GetImageFiles())
    //    return false;

    if (!CreateMimeTypeFile())
        return false;

    if (!CreateContainerFile())
        return false;

    if (GetOptions().m_generateNCX && !CreateNCXFile())
        return false;

    if (GetOptions().GetMajorEpubVersion() > 2 && GetOptions().m_generateNavTOC)
    {
        if (!CreateNavFile())
            return false;
    }

    if (GetOptions().m_generateAdobePageMap && GetOptions().GetMajorEpubVersion() < 3 && !GetPageMap().IsEmpty())
    {
        if (!CreateAdobePageMapFile())
            return false;
    }

    if (!CreateIbooksDisplayOptionsFile())
        return false;

    if (!CreateCoverPageFile())
        return false;

    if (!CreateTitlePageFile())
        return false;

    if (!CreateHTMLTOCFile())
        return false;

    //if (!CopyImageFiles())
    //    return false;

    if (!CreateCSSFile())
        return false;

    if (!CreateHtmlFiles())
        return false;

    // Copy other files that might be relevant
    //if (!CopyOtherFiles())
    //    return false;

    if (!CreateContentFile())
        return false;

    if (!CreateEncryptionFile())
        return false;

    if ((GetOptions().m_generateEpub || GetOptions().m_generateEpubForMobiPocket) && GetProgressDialog())
    {
        if (!GetProgressDialog()->Update(m_currentProgressStep, wxString(_("Creating ")) + relativeEpubPath + wxT("...")))
            return false;
        m_currentProgressStep ++;
    }

    if (!CreateEpubFile())
        return false;

    if (GetOptions().m_generateMobiPocket && GetProgressDialog())
    {
        if (!GetProgressDialog()->Update(m_currentProgressStep, wxString(_("Creating ")) + relativeMobiPocketPath + wxT("...")))
            return false;

        m_currentProgressStep ++;
    }

    if (!CreateMobiPocketFile())
    {
        return false;
    }

    return true;
}

// Do initial checks
bool ebEpubGenerator::InitialChecks()
{
    if (m_locations.m_projectFolder.IsEmpty() || !wxDirExists(m_locations.m_projectFolder))
    {
        Log(_("Missing project folder."));
        return false;
    }

    if (!wxIsAbsolutePath(m_locations.m_projectFolder))
    {
        Log(_("Project folder must be an absolute path."));
        return false;
    }

    if (m_locations.m_workingFolder.IsEmpty())
    {
        Log(_("Missing working folder."));
        return false;
    }

    if (!wxIsAbsolutePath(m_locations.m_workingFolder))
    {
        m_locations.m_workingFolder = AppendPaths(m_locations.m_projectFolder, m_locations.m_workingFolder);
    }

    if (!wxDirExists(m_locations.m_workingFolder))
    {
        wxMkdir(m_locations.m_workingFolder);
    }

    if (!wxDirExists(m_locations.m_workingFolder))
    {
        Log(_("Could not create working folder."));
        return false;
    }

    if (!wxIsAbsolutePath(m_locations.m_destinationFile))
    {
        m_locations.m_destinationFile = AppendPaths(m_locations.m_projectFolder, m_locations.m_destinationFile);
    }

    if (!m_locations.m_cssFile.IsEmpty() && !wxIsAbsolutePath(m_locations.m_cssFile))
    {
        m_locations.m_cssFile = AppendPaths(m_locations.m_projectFolder, m_locations.m_cssFile);
    }

    wxString contentFolder = GetContentFolder();

    if (!wxDirExists(contentFolder))
    {
        wxMkdir(contentFolder);
    }

    if (!wxDirExists(contentFolder))
    {
        Log(_("Could not create content folder."));
        return false;
    }

    if (m_options.m_generateCoverPage && m_locations.m_coverImageFile.IsEmpty())
        m_locations.m_coverImageFile = GetCoverPageFilename();

    if (!m_locations.m_coverImageFile.IsEmpty() && !wxIsAbsolutePath(m_locations.m_coverImageFile))
    {
        m_locations.m_coverImageFile = AppendPaths(m_locations.m_projectFolder, m_locations.m_coverImageFile);
    }

#if 0
    if (!m_locations.m_cssFile.IsEmpty() && !wxFileExists(m_locations.m_cssFile))
    {
        Log(_("Could not find CSS file."));
        return false;
    }

    if (!m_locations.m_coverImageFile.IsEmpty() && m_options.m_generateCoverPage && !wxFileExists(m_locations.m_coverImageFile))
    {
        Log(_("Could not find cover image file."));
        return false;
    }
#endif

    if (m_locations.m_htmlFiles.GetCount() == 0)
    {
        Log(_("There are no content XHTML files."));
        return false;
    }

    return true;
}

// Write a log string
void ebEpubGenerator::Log(const wxString& msg, int minLevel)
{
    if (m_verbosity >= minLevel)
    {
        m_log += msg;
        m_log += wxT("\n");
    }
}

// Write a verbose log string
void ebEpubGenerator::LogVerbose(const wxString& msg)
{
    m_verboseLog += msg;
    m_verboseLog += wxT("\n");
}


// Clear all
void ebEpubGenerator::Clear()
{
    ClearLog();
    ClearVerboseLog();

    m_relativeZipFiles.Clear();
    m_absoluteZipFiles.Clear();
    //m_imageFiles.Clear();
}

// Create MIME type file mimetype
bool ebEpubGenerator::CreateMimeTypeFile()
{
    wxString mimeTypeFileRelative = wxT("mimetype");
    wxString mimeTypeFileAbsolute = AppendPaths(m_locations.m_workingFolder, mimeTypeFileRelative);

    wxFileOutputStream stream(mimeTypeFileAbsolute);
    if (stream.Ok())
    {
        wxTextOutputStream textStream(stream, wxEOL_NATIVE, wxConvUTF8);
        textStream << wxT("application/epub+zip");

        m_relativeZipFiles.Add(mimeTypeFileRelative);
        m_absoluteZipFiles.Add(mimeTypeFileAbsolute);
    }
    else
    {
        Log(wxString::Format(_("Could not create %s."), mimeTypeFileAbsolute.c_str()));
        return false;
    }

    return true;
}

// Create container file container.xml
bool ebEpubGenerator::CreateContainerFile()
{
    if (!wxDirExists(AppendPaths(m_locations.m_workingFolder, wxT("META-INF"))))
    {
        wxMkdir(AppendPaths(m_locations.m_workingFolder, wxT("META-INF")));
    }

    if (!wxDirExists(AppendPaths(m_locations.m_workingFolder, wxT("META-INF"))))
    {
        Log(wxString(_("Could not create META-INF folder.")));
    }

    wxString containerFileRelative = wxT("META-INF/container.xml");
    wxString containerFileAbsolute = AppendPaths(m_locations.m_workingFolder, containerFileRelative);

    wxFileOutputStream stream(containerFileAbsolute);
    if (stream.Ok())
    {
        wxTextOutputStream textStream(stream, wxEOL_NATIVE, wxConvUTF8);
        textStream << wxT("<?xml version=\"1.0\" ?>\n");
        textStream << wxT("<container version=\"1.0\" xmlns=\"urn:oasis:names:tc:opendocument:xmlns:container\">\n");
        textStream << wxT("   <rootfiles>\n");
        textStream << wxT("      <rootfile full-path=\"OPS/") << GetFileLocations().m_opfFile << wxT("\" media-type=\"application/oebps-package+xml\"/>\n");
        textStream << wxT("   </rootfiles>\n");
        textStream << wxT("</container>\n");

        if (m_relativeZipFiles.Index(containerFileRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(containerFileRelative);
            m_absoluteZipFiles.Add(containerFileAbsolute);
        }
    }
    else
    {
        Log(wxString::Format(_("Could not create %s."), containerFileAbsolute.c_str()));
        return false;
    }

    return true;
}

// Create encryption.xml
bool ebEpubGenerator::CreateEncryptionFile()
{
    if (GetOptions().m_fontObfuscation.IsEmpty() || GetOptions().m_fontObfuscation == wxT("(none)"))
        return true;

    int encryptionCount = 0;
    size_t i;
    for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
    {
        if (m_locations.m_htmlFiles[i].m_encrypted)
            encryptionCount ++;
    }

    if (encryptionCount == 0)
        return true;

    if (!wxDirExists(AppendPaths(m_locations.m_workingFolder, wxT("META-INF"))))
    {
        wxMkdir(AppendPaths(m_locations.m_workingFolder, wxT("META-INF")));
    }

    if (!wxDirExists(AppendPaths(m_locations.m_workingFolder, wxT("META-INF"))))
    {
        Log(wxString(_("Could not create META-INF folder.")));
    }

    wxString fileRelative = wxT("META-INF/encryption.xml");
    wxString fileAbsolute = AppendPaths(m_locations.m_workingFolder, fileRelative);

    wxFileOutputStream stream(fileAbsolute);
    if (stream.Ok())
    {
        wxTextOutputStream textStream(stream, wxEOL_NATIVE, wxConvUTF8);

        // http://www.idpf.org/epub/20/spec/FontManglingSpec.html
        textStream << wxT("<?xml version=\"1.0\" ?>\n");
        textStream << wxT("<encryption xmlns=\"urn:oasis:names:tc:opendocument:xmlns:container\" xmlns:enc=\"http://www.w3.org/2001/04/xmlenc#\">\n");

        wxString id;
        size_t i;
        for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
        {
            const ebHtmlFile& htmlFile(m_locations.m_htmlFiles[i]);
            if (htmlFile.m_encrypted)
            {
                wxString relativeLocation = htmlFile.GetRelativeHtmlFile(m_locations, m_options);
                relativeLocation.Replace(wxT("\\"), wxT("/"));

                if (!m_locations.m_contentSubfolder.IsEmpty())
                    relativeLocation = m_locations.m_contentSubfolder + wxT("/") + relativeLocation;

                // We're currently assuming it's a font - the only encryption we handle right now.

                textStream << wxT("    <enc:EncryptedData>\n");
                textStream << wxT("        <enc:EncryptionMethod Algorithm=\"http://www.idpf.org/2008/embedding\"/>\n");
                textStream << wxT("        <enc:CipherData>\n");
                textStream << wxT("            <enc:CipherReference URI=\"") << relativeLocation << wxT("\"/>\n");
                textStream << wxT("        </enc:CipherData>\n");
                textStream << wxT("    </enc:EncryptedData>\n");
            }
        }
        textStream << wxT("</encryption>\n");

        if (m_relativeZipFiles.Index(fileRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(fileRelative);
            m_absoluteZipFiles.Add(fileAbsolute);
        }
    }

    return true;
}

// Create content.opf
bool ebEpubGenerator::CreateContentFile()
{
    wxString contentFileRelative;
    if (!m_locations.m_contentSubfolder.IsEmpty())
        contentFileRelative << m_locations.m_contentSubfolder << wxT("/");
    contentFileRelative << GetFileLocations().m_opfFile;
    wxString contentFileAbsolute = AppendPaths(m_locations.m_workingFolder, contentFileRelative);

    bool isMobi = (m_options.m_generateMobiPocket || m_options.m_kindleFormat);

    wxFileOutputStream stream(contentFileAbsolute);
    if (stream.Ok())
    {
        wxString subject = m_basicInfo.GetSubject();
        wxString title = m_basicInfo.GetTitle();
        title.Trim(true); title.Trim(false);
        wxString language = m_basicInfo.GetLanguage();
        wxString relation = m_basicInfo.GetRelation();
        wxString description = m_basicInfo.GetDescription();
        wxString creator = m_basicInfo.GetAuthor();
        wxString publisher = m_basicInfo.GetPublisher();
        wxString date = m_basicInfo.GetDate();
        wxString rights = m_basicInfo.GetRights();
        wxString identifier = m_basicInfo.GetId();
        wxString format = m_basicInfo.GetFormat();
        // Avoid EpubCheck errors with mismatching OPF/NCX identifiers due to spaces
        identifier.Trim(true); identifier.Trim(false);
        wxString source = m_basicInfo.GetSource();
        wxString url = m_basicInfo.GetUrl();
#if 0
        if (subject.IsEmpty())
        {
            if (GetStringTable())
                subject = GetStringTable()->GetString(wxT("General Fiction"));
            else
                subject = wxT("General Fiction");
        }
#endif
        if (date.IsEmpty())
        {
            wxDateTime dateTime(wxDateTime::Now());
            date = dateTime.FormatISODate();
        }

        if (relation.IsEmpty())
            relation = m_basicInfo.GetUrl();
        if (language.IsEmpty())
            language = wxT("en");
        if (identifier.IsEmpty())
        {
            if (!url.IsEmpty())
                identifier = url + wxT("/");
            else if (publisher.IsEmpty())
                identifier = publisher + wxT(" ");
            identifier += title;
        }

        ebConvertTextToHTML(subject);
        ebConvertTextToHTML(title);
        ebConvertTextToHTML(language);
        ebConvertTextToHTML(relation);
        ebConvertTextToHTML(description);
        ebConvertTextToHTML(creator);
        ebConvertTextToHTML(publisher);
        ebConvertTextToHTML(date);
        ebConvertTextToHTML(rights);
        ebConvertTextToHTML(identifier);
        ebConvertTextToHTML(source);
        ebConvertTextToHTML(format);

        // Add some attributes that some platforms may need
        wxString roleAttributeName(wxT("opf:role"));
        if (m_options.GetMajorEpubVersion() > 2)
        {
            roleAttributeName = wxT("role");
        }

        if (m_options.IsDTB())
        {
            m_basicInfo.m_author.RemoveAttribute(wxT("opf:role"));
            m_basicInfo.m_author.RemoveAttribute(wxT("opf:file-as"));
        }
        else if (m_options.GetMajorEpubVersion() > 2)
        {
            m_basicInfo.m_author.RenameAttributeName(wxT("opf:role"), wxT("role"));
            m_basicInfo.m_author.RenameAttributeName(wxT("opf:file-as"), wxT("file-as"));
            //m_basicInfo.m_date.RenameAttributeName(wxT("opf:event"), wxT("event"));
        }
        else
        {
            m_basicInfo.m_author.RenameAttributeName(wxT("role"), wxT("opf:role"));
            m_basicInfo.m_author.RenameAttributeName(wxT("file-as"), wxT("opf:file-as"));
            //m_basicInfo.m_date.RenameAttributeName(wxT("event"), wxT("opf:event"));
        }

        if (!GetOptions().IsDTB())
        {
            m_basicInfo.m_author.SetAttributeValueIfNotFound(roleAttributeName, wxT("aut"));
            if (m_options.GetMajorEpubVersion() > 2)
            {
                /// Remove the given attribute
                m_basicInfo.m_date.RemoveAttribute(wxT("opf:event"));
            }
            else
                m_basicInfo.m_date.SetAttributeValueIfNotFound(wxT("opf:event"), wxT("publication"));

            if (m_basicInfo.m_author.GetCount() == 1)
            {
                wxString fileAs = MakeFileAs(creator);
                if (!fileAs.IsEmpty())
                {
                    wxString fileAsAttributeName(wxT("opf:file-as"));
                    if (GetOptions().GetMajorEpubVersion() > 2)
                        fileAsAttributeName = wxT("file-as");
                    m_basicInfo.m_author.SetAttributeValueIfNotFound(fileAsAttributeName, fileAs);
                }
            }
        }

        // Remove Epub 3 specific attributes
        m_basicInfo.m_author.RemoveAttribute(wxT("display-seq"));
        m_basicInfo.m_title.RemoveAttribute(wxT("display-seq"));
        m_basicInfo.m_subject.RemoveAttribute(wxT("display-seq"));
        m_basicInfo.m_description.RemoveAttribute(wxT("display-seq"));

        wxString bookId(m_basicInfo.m_id.GetAttributeValue(wxT("id")));
        // Avoid EpubCheck errors with mismatching OPF/NCX identifiers due to spaces
        bookId.Trim(true); bookId.Trim(false);
        if (bookId.IsEmpty())
        {
            // Make sure the identifier 'id' attribute exists
            bookId = wxT("BookId");
            m_basicInfo.m_id.SetAttributeValue(wxT("id"), bookId);
        }
        
        if (GetOptions().GetMajorEpubVersion() > 2)
        {
            FixIdentifierURN(m_basicInfo.m_id);
        }

        // Remove title-type properties that are in Epub 3 but not Epub 2.
        // However, if there are multiple titles, Mobi requires title-type even for Epub 2.
        // BUT since Epub 2 doesn't generate the 'refine' syntax, we should just delete
        // the subsequent titles.
        if (GetOptions().GetMajorEpubVersion() == 2)
        {
            size_t i;
            for (i = 0; i < m_basicInfo.m_title.GetCount(); i++)
            {
                ebElementInstance& inst(m_basicInfo.m_title.GetInstance(i));
                wxString value = inst.GetValue();
                wxVariant* titleType = inst.FindAttribute(wxT("title-type"));
                if (titleType)
                {
                    // TODO: might be able to do something more intelligent such as delete instances of titles
                    // that might be confusing.
                    // title-types are main, subtitle, short, collection, edition, extended
                    inst.RemoveAttribute(wxT("title-type"));
                }
            }

            // Delete other titles if generating in '2' mode because we can't satisfy the
            // Kindlegen without actually generating Epub 3 syntax for an Epub 2 file.
            if (isMobi)
            {
                for (i = 1; i < m_basicInfo.m_title.GetCount(); i++)
                    m_basicInfo.m_title.RemoveInstance(1);
            }
        }

        wxCSConv conv(m_options.m_exportEncoding);
        wxTextOutputStream textStream(stream, wxEOL_NATIVE, conv);
        textStream << wxT("<?xml version=\"1.0\" encoding=\"") << m_options.m_exportEncoding << wxT("\"");
        textStream << wxT(" ?>\n");

        //if (GetOptions().m_kindleFormat)
        //    textStream << wxT("<!-- This book may contain Kindle optimizations. -->\n");

        if (m_options.IsDTB())
        {
            textStream << wxT("<!DOCTYPE package PUBLIC \"+//ISBN 0-9673008-1-9//DTD OEB 1.2 Package//EN\" \"http://openebook.org/dtds/oeb-1.2/oebpkg12.dtd\">\n");
            textStream << wxT("<package xmlns=\"http://openebook.org/namespaces/oeb-package/1.0/\" unique-identifier=\"") << bookId << wxT("\"");
            if (!language.IsEmpty())
                textStream << wxT(" xml:lang=\"") << language << wxT("\"");
            textStream << wxT(">\n");
        }
        else
        {
            textStream << wxT("<package xmlns=\"http://www.idpf.org/2007/opf\" unique-identifier=\"") << bookId << wxT("\" version=\"");
            if (GetOptions().GetMajorEpubVersion() > 2)
                textStream << wxT("3.0");
            else
                textStream << wxT("2.0");
            textStream << wxT("\"");

            // xml:lang not allowed in Epub 2
            if (!language.IsEmpty() && GetOptions().GetMajorEpubVersion() > 2)
                textStream << wxT(" xml:lang=\"") << language << wxT("\"");

            if (GetOptions().GetMajorEpubVersion() >= 3 && GetOptions().m_useRTL)
                textStream << wxT(" dir=\"rtl\"");

            if (!GetOptions().m_epubPackagePrefix.IsEmpty())
                textStream << wxT(" prefix=\"") << GetOptions().m_epubPackagePrefix << wxT("\"");
#if 0
            if (m_options.m_fixedLayout && GetOptions().GetMajorEpubVersion() > 2)
                textStream << wxT(" prefix=\"rendition: http://www.idpf.org/vocab/rendition/# ibooks: http://vocabulary.itunes.apple.com/rdf/ibooks/vocabulary-extensions-1.0/\"");
#endif
            textStream << wxT(">\n");
        }

        textStream << wxT("    <metadata");
        if (!GetOptions().m_epubMetadataNamespaces.IsEmpty() && !GetOptions().IsDTB())
            textStream << wxT(" ") << GetOptions().m_epubMetadataNamespaces;

#if 0
        textStream << wxT(" xmlns:dc=\"http://purl.org/dc/elements/1.1/\" xmlns:dcterms=\"http://purl.org/dc/terms/\" ");
        textStream << wxT("xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\" ");
        textStream << wxT("xmlns:opf=\"http://www.idpf.org/2007/opf\"");
#endif
        textStream << wxT(">\n");

        size_t i;
        wxString indent = wxT("        ");
        ebGeneratedContentInfo generatedInfo(m_options);
        wxString coverPageFilename;
        wxString coverPageId;
        // The original cover id
        wxString coverId;

        if (GetOptions().IsDTB())
        {
            wxString indent2 = indent; // indent + wxT("    ");

            textStream << wxT("    <dc-metadata ");
            textStream << wxT("xmlns:dc=\"http://purl.org/dc/elements/1.1/\" xmlns:oebpackage=\"http://openebook.org/namespaces/oeb-package/1.0/\">\n");
            //textStream << indent2 << wxT("<dc:Format>ANSI/NISO Z39.86-2005</dc:Format>\n");

            if (format.IsEmpty())
                format = wxT("ANSI/NISO Z39.86-2005");

            if (!m_options.m_extraMetadataComment.IsEmpty())
            {
                wxString s(m_options.m_extraMetadataComment);
                s.Replace(wxT("\n"), wxString(wxT("\n")) + indent);
                textStream << indent << wxT("<!-- ") << DataUtilities::MakeHtmlCommentValid(s) << wxT(" -->\n");
            }

            textStream << m_basicInfo.m_format.GenerateXML(indent2, format, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_title.GenerateXML(indent2, title, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_author.GenerateXML(indent2, creator, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_contributors.GenerateXML(indent2, wxEmptyString, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_language.GenerateXML(indent2, language, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_id.GenerateXML(indent2, identifier, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_subject.GenerateXML(indent2, subject, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_description.GenerateXML(indent2, description, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_source.GenerateXML(indent2, source, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_relation.GenerateXML(indent2, relation, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_publisher.GenerateXML(indent2, publisher, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_date.GenerateXML(indent2, date, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_rights.GenerateXML(indent2, rights, & m_basicInfo, & m_options);

            textStream << wxT("    </dc-metadata>\n");

            // TODO: x-metadata customisation. Currently we only generate text, so we don't need totalTime.

            textStream << wxT("    <x-metadata>\n");
            // TODO: correct content name?
            textStream << indent2 << wxT("<meta content=\"fullText\" name=\"dtb:multimediaType\"/>\n");
            //textStream << indent2 << wxT("<meta content=\"DAISY Pipeline Narrator\" name=\"dtb:narrator\"/>\n");
            //textStream << indent2 << wxT("<meta content=\"0:50:27.083\" name=\"dtb:totalTime\"/>\n");
            textStream << indent2 << wxT("<meta content=\"text,image\" name=\"dtb:multimediaContent\"/>\n");
            textStream << wxT("    </x-metadata>\n");
        }
        else
        {
            if (!m_options.m_extraMetadataComment.IsEmpty())
            {
                wxString s(m_options.m_extraMetadataComment);
                s.Replace(wxT("\n"), wxString(wxT("\n")) + indent);
                textStream << indent << wxT("<!-- ") << DataUtilities::MakeHtmlCommentValid(s) << wxT(" -->\n");
            }

            textStream << m_basicInfo.m_title.GenerateXML(indent, title, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_author.GenerateXML(indent, creator, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_contributors.GenerateXML(indent, wxEmptyString, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_language.GenerateXML(indent, language, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_id.GenerateXML(indent, identifier, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_subject.GenerateXML(indent, subject, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_description.GenerateXML(indent, description, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_source.GenerateXML(indent, source, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_relation.GenerateXML(indent, relation, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_publisher.GenerateXML(indent, publisher, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_date.GenerateXML(indent, date, & m_basicInfo, & m_options);
            textStream << m_basicInfo.m_rights.GenerateXML(indent, rights, & m_basicInfo, & m_options);

            // TODO:
            // <meta name="calibre:series" content="CAC"/>
            // <meta name="calibre:series_index" content="29"/>

            if (!m_basicInfo.m_series.GetDefaultValue().IsEmpty())
            {
                wxString value = m_basicInfo.m_series.GetDefaultValue();
                ebConvertTextToHTML(value);
                textStream << indent << wxT("<meta name=\"calibre:series\" content=\"") << value << wxT("\"/>\n");
            }

            if (!m_basicInfo.m_seriesIndex.GetDefaultValue().IsEmpty())
            {
                wxString value = m_basicInfo.m_seriesIndex.GetDefaultValue();
                ebConvertTextToHTML(value);
                textStream << indent << wxT("<meta name=\"calibre:series_index\" content=\"") << value << wxT("\"/>\n");
            }

            for (i = 0; i < m_basicInfo.GetCustomMetaData().GetCount(); i++)
            {
                const ebElement& element = m_basicInfo.GetCustomMetaData()[i];
                if (element.IsEnabled())
                {
                    // Convert property/Value to name/content format if present
                    if (GetOptions().GetMajorEpubVersion() == 2)
                    {
                        ebElement convertedElement = element.ConvertEpub3ToEpub2();
                        textStream << convertedElement.GenerateXML(indent, wxEmptyString, & m_basicInfo, & m_options);
                    }
                    else
                        textStream << element.GenerateXML(indent, wxEmptyString, & m_basicInfo, & m_options);
                }
            }

            if (GetOptions().GetMajorEpubVersion() > 2)
            {
                // This property is mandatory
                wxString modifiedDate = DataUtilities::FormatISODateTimeUTC(wxDateTime::Now());
                //wxString modifiedDate(wxDateTime::Now().FormatISODate() + wxT("T") + wxDateTime::Now().FormatISOTime() + wxT("Z"));
                textStream << indent << wxT("<meta property=\"dcterms:modified\">") << modifiedDate << wxT("</meta>\n");

                if (!GetOptions().m_narrationHighlightingClass.IsEmpty())
                {
                    // Default class is -epub-overlay-active
                    textStream << indent << wxT("<meta property=\"media:active-class\">") << GetOptions().m_narrationHighlightingClass << wxT("</meta>\n");
                }

                // Add duration metadata for overlays
                int mediaOverlayCount = 0;
                double durationCount = 0.0;
                size_t i;
                for (i = 0; i < GetFileLocations().GetHtmlFiles().GetCount(); i++)
                {
                    const ebHtmlFile& file = GetFileLocations().GetHtmlFiles()[i];
                    if (FileUtilities::GetExtension(file.m_fileLocation).Lower() == wxT("smil"))
                    {
                        mediaOverlayCount ++;
                        durationCount += file.m_mediaOverlayDuration;
                        const wxString& id = MakeIdFromFilename(file.m_fileLocation);
                        wxString durationStr = CreateTimeString(file.m_mediaOverlayDuration);
                        textStream << indent << wxT("<meta property=\"media:duration\" refines=\"#") << id << wxT("\">") << durationStr << wxT("</meta>\n");
                    }
                }
                if (mediaOverlayCount > 0)
                {
                    wxString durationStr = CreateTimeString(durationCount);
                    textStream << indent << wxT("<meta property=\"media:duration\">") << durationStr << wxT("</meta>\n");
                }
            }

            if (CanGenerateCoverPage())
            {
                coverPageFilename = generatedInfo.m_coverPageFilename;
                coverPageId = MakeIdFromFilename(generatedInfo.m_coverPageFilename);
            }
            else if (GetFileForGuideType(m_locations, wxT("cover")))
            {
                ebHtmlFile* htmlFile = GetFileForGuideType(m_locations, wxT("cover"));
                coverPageFilename = htmlFile->GetRelativeHtmlFile(m_locations, m_options);
#ifdef __WXMSW__
                coverPageFilename.Replace(wxT("\\"), wxT("/"));
#endif
                coverPageId = MakeIdFromFilename(coverPageFilename);
            }

            // This is for MobiPocket as defined here: http://www.mobipocket.com/dev/article.asp?BaseFolder=prcgen&File=cover.htm
            if (!m_locations.m_coverImageFile.IsEmpty())
            {
                wxString filename(ebMakeRelative(m_locations.m_coverImageFile, m_locations.m_projectFolder));
                wxString id(MakeIdFromFilename(filename));
                coverId = id; // save the original cover id

                // Conform to Nook's expectations
#if 1
                id = wxT("cover");
#endif

                textStream << indent << wxT("<meta name=\"cover\" content=\"") << id << wxT("\"/>\n");
            }

            // KF8 only at present - for iBooks, goes into display options
            if (isMobi && !m_options.m_orientationLock.IsEmpty() && (m_options.m_orientationLock.Lower() == wxT("portrait") || m_options.m_orientationLock.Lower() == wxT("landscape")))
                textStream << indent << wxT("<meta name=\"orientation-lock\" content=\"") << m_options.m_orientationLock.Lower() << wxT("\"/>\n");

            if (isMobi && !m_options.m_fixedWidth.IsEmpty() && !m_options.m_fixedHeight.IsEmpty())
                textStream << indent << wxT("<meta name=\"original-resolution\" content=\"") <<
                m_options.m_fixedWidth << wxT("x") << m_options.m_fixedHeight << wxT("\"/>\n");

            if (isMobi && m_options.m_fixedLayout)
                textStream << indent << wxT("<meta name=\"fixed-layout\" content=\"true\"/>\n");

            if (isMobi && !m_options.m_bookType.IsEmpty() && m_options.m_bookType != wxT("(none)"))
                textStream << indent << wxT("<meta name=\"book-type\" content=\"") << m_options.m_bookType << wxT("\"/>\n");

            if (isMobi && m_options.m_regionMagnification)
                textStream << indent << wxT("<meta name=\"RegionMagnification\" content=\"true\"/>\n");

#if 0
            if (isMobi && m_options.m_fixedLayout)
            {
                // Allows full-screen viewing
                textStream << indent << wxT("<meta name=\"zero-gutter\" content=\"true\"/>\n");
                textStream << indent << wxT("<meta name=\"zero-margin\" content=\"true\"/>\n");
            }
#endif

            if (!m_options.m_extraMetadata.IsEmpty())
            {
                wxString s(m_options.m_extraMetadata);
                s.Replace(wxT("\n"), wxString(wxT("\n")) + indent);
                textStream << indent << s << wxT("\n");
            }

            if (m_options.m_fixedLayout && !m_options.m_fixedAndReflowableLayout && GetOptions().GetMajorEpubVersion() > 2)
            {
                // See http://idpf.org/epub/fxl/#property-layout

                textStream << indent << wxT("<meta property=\"rendition:layout\">pre-paginated</meta>\n");

                if (m_options.m_orientationLock.Lower() == wxT("portrait"))
                    textStream << indent << wxT("<meta property=\"rendition:orientation\">portrait</meta>\n");
                else if (m_options.m_orientationLock.Lower() == wxT("landscape"))
                    textStream << indent << wxT("<meta property=\"rendition:orientation\">landscape</meta>\n");
#if 0
                else
                    textStream << indent << wxT("<meta property=\"rendition:orientation\">auto</meta>\n");
#endif

                // Let's assume that we don't mix reflowable and fixed pages, so no need to use e.g.
                // <itemref … properties="rendition:layout-reflowable"/>
                // for spine entries
                // Must add this to XHTML files:
                // <meta name="viewport" content="width=1024, height=600"/>
                // which we do in Jutoh, in fact.

                wxString synthSpreads = m_options.m_synthesizeSpreads.Lower();
                // none, both, landscape, portrait, auto
                if (synthSpreads != wxT("default"))
                    textStream << indent << wxT("<meta property=\"rendition:spread\">") << synthSpreads << wxT("</meta>\n");
                // TESTING
                else
                    textStream << indent << wxT("<meta property=\"rendition:spread\">") << wxT("auto") << wxT("</meta>\n");

                if (m_options.m_iBooks)
                {
                    if (m_options.m_showBinding)
                    {
                        // The default
                        //textStream << indent << wxT("<meta property=\"ibooks:binding\">true</meta>\n");
                    }
                    else
                    {
                        textStream << indent << wxT("<meta property=\"ibooks:binding\">false</meta>\n");
                    }
                }

                // Sony: maybe add an option for Sony, Apple (we already have Mobipocket=KF8 for fixed layout)
#if 0
                textStream << indent << wxT("<meta property=\"layout:fixed-layout\">true</meta>\n");
                if (m_options.m_orientationLock.Lower() == wxT("landscape"))
                    textStream << indent << wxT("<meta property=\"layout:page-spread\">double</meta>\n");
#endif

                // Sony
                // textStream << indent << wxT("<meta property=\"layout:overflow-scroll\">true</meta>\n");
            }

        } // End of Epub part

        textStream << wxT("    </metadata>\n");

        textStream << wxT("    <manifest>\n");

        wxString ncxFile;
        wxArrayString htmlFiles;
        wxArrayInt htmlFilesIncludeInSpine;

        wxArrayString manifestFiles = m_relativeZipFiles;

        // Check if we should also include remote resources
        if (GetOptions().GetMajorEpubVersion() > 2)
        {
            for (i = 0; i < m_locations.GetHtmlFiles().GetCount(); i++)
            {
                wxString f(m_locations.GetHtmlFiles()[i].m_fileLocation);
                if (manifestFiles.Index(f) == wxNOT_FOUND && (f.Find(wxT("://")) != wxNOT_FOUND))
                {
                    manifestFiles.Add(f);
                }
            }
        }

        for (i = 0; i < manifestFiles.GetCount(); i++)
        {
            ebHtmlFile* htmlFile = NULL;

            wxString filename(manifestFiles[i]);
            bool isRemote = filename.Find(wxT("://")) != wxNOT_FOUND;

            // Remove first part of path
            if (!isRemote && !m_locations.m_contentSubfolder.IsEmpty())
                filename.Replace(m_locations.m_contentSubfolder + wxT("/"), wxEmptyString);
#ifdef __WXMSW__
            filename.Replace(wxT("\\"), wxT("/"));
#endif
            bool isScripted = false;
            bool usesMathML = false;
            bool usesSVG = false;
            bool usesRemoteResources = false;
            wxString guideType;
            wxString id;
            wxString mediaType;
            
            {
                int idx = m_locations.FindHtmlFileByFilename(filename, m_options);
                if (idx != wxNOT_FOUND)
                {
                    htmlFile = & (m_locations.m_htmlFiles[idx]);

                    guideType = GetValidEpubGuideType(m_locations.m_htmlFiles[idx].m_guideType, GetOptions().GetMajorEpubVersion());
                    isScripted = m_locations.m_htmlFiles[idx].m_scripted;
                    usesMathML = m_locations.m_htmlFiles[idx].m_usesMathML;
                    usesSVG = m_locations.m_htmlFiles[idx].m_usesSVG;
                    usesRemoteResources = m_locations.m_htmlFiles[idx].m_usesRemoteResources;
                    id = m_locations.m_htmlFiles[idx].m_id;
                    mediaType = m_locations.m_htmlFiles[idx].m_mediaType;
                }
            }

            if (id.IsEmpty())
                id = MakeIdFromFilename(filename, guideType);

            if (id == wxT("toc_ncx"))
                id = wxT("ncx");
            else if (m_options.m_generateTOC && filename == generatedInfo.m_tocFilename)
                id = wxT("toc");

            if (filename != wxT("mimetype") && filename != wxT("META-INF/container.xml") && filename != GetFileLocations().m_opfFile)
            {
                wxString ext = wxFileName(filename).GetExt().Lower();

                bool done = false;

                if (mediaType.IsEmpty() && (ext == wxT("html") || ext == wxT("htm") || ext == wxT("xhtml") || ext == wxT("xml")))
                {
                    done = true;
                    wxString folder = wxPathOnly(filename);
                    if (folder == wxT("META-INF"))
                    {
                        mediaType = wxEmptyString;
                    }
                    else
                    {
                        mediaType = wxT("application/xhtml+xml");
                        htmlFiles.Add(filename);
                        int idx = m_locations.FindHtmlFileByFilename(filename, m_options);
                        if (idx != wxNOT_FOUND)
                            htmlFilesIncludeInSpine.Add(m_locations.m_htmlFiles[idx].m_includeInSpine ? 1 : 0);
                        else
                            htmlFilesIncludeInSpine.Add(1);
                    }
                }
                else if (GetOptions().IsDTB() && (ext == wxT("smil") || ext == wxT("xml")))
                {
                    htmlFiles.Add(filename);
                    htmlFilesIncludeInSpine.Add(1);
                }

#if 0
                // Explicitly-defined media type takes precedence over fallbacks
                // Not needed, media type already set from file above.

                if (!done && mediaType.IsEmpty())
                {
                    int idx = m_locations.FindFileByFilename(filename);
                    if (idx != wxNOT_FOUND)
                        mediaType = m_locations.GetHtmlFiles()[idx].GetMediaType();
                }
#endif

                // Fallbacks

                if (!done && mediaType.IsEmpty())
                {
                    if (ext == wxT("ncx"))
                    {
                        mediaType = wxT("application/x-dtbncx+xml");
                        ncxFile = filename;
                    }
                    else if (ext == wxT("smil"))
                        mediaType = wxT("application/smil+xml");
                    else if (ext == wxT("pls"))
                        mediaType = wxT("application/pls+xml");
                    else if (ext == wxT("xpgt"))
                        mediaType = wxT("application/vnd.adobe-page-template+xml");
                    else if (ext == wxT("ttf"))
                        mediaType = wxT("application/vnd.ms-opentype");
                    else if (ext == wxT("otf"))
                        mediaType = wxT("application/vnd.ms-opentype");
                    else if (ext == wxT("woff"))
                        mediaType = wxT("application/font-woff");
                    else if (ext == wxT("woff2"))
                        mediaType = wxT("application/font-woff2");
                    else if (ext == wxT("css"))
                        mediaType = wxT("text/css");
                    else if (ext == wxT("js") || ext == wxT("javascript"))
                        mediaType = wxT("application/x-javascript");
                    else if (ext == wxT("mp3"))
                        mediaType = wxT("audio/mpeg");
                    else if (ext == wxT("wma"))
                        mediaType = wxT("audio/x-ms-wma");
                    else if (ext == wxT("ogg"))
                        mediaType = wxT("audio/ogg");
                    else if (ext == wxT("aac"))
                        mediaType = wxT("audio/aac");
                    else if (ext == wxT("m4a"))
                        mediaType = wxT("audio/m4a");
                    else if (ext == wxT("mpg"))
                        mediaType = wxT("video/mpeg");
                    else if (ext == wxT("mpeg"))
                        mediaType = wxT("video/mpeg");
                    else if (ext == wxT("mp4"))
                        mediaType = wxT("audio/mp4");
                    else if (ext == wxT("m4v"))
                        mediaType = wxT("video/mpeg4");
                    else if (ext == wxT("mov"))
                        mediaType = wxT("video/quicktime");
                    else if (ext == wxT("webm"))
                        mediaType = wxT("video/webm");
                    else if (ext == wxT("svg"))
                        mediaType = wxT("image/svg+xml");
                    else if (wxImageBlock::DetermineImageType(filename) != -1)
                    {
                        //if (!isMobi)
                        {
                            wxString ext = wxFileName(filename).GetExt().Lower();
                            wxString imageType;
                            if (ext == wxT("jpg"))
                                imageType = wxT("jpeg");
                            else if (ext == wxT("tif"))
                                imageType = wxT("tiff");
                            else
                                imageType = ext;
                            mediaType = wxString(wxT("image/")) + imageType;
                        }
                    }
                }

                if (!mediaType.IsEmpty())
                {
                    // Check if it's the cover, need to override the id
                    if (!coverId.IsEmpty())
                    {
                        // Try to get Nook to do the right thing
                        if (id == coverId)
                            id = wxT("cover");
                    }

                    textStream << wxT("        <item id=\"") << id << wxT("\" href=\"") << ebTextToHTML(filename) << wxT("\"");
                    if (GetOptions().GetMajorEpubVersion() == 3)
                    {
                        if (filename == wxT("navtoc.xhtml"))
                            textStream << wxT(" properties=\"nav\"");

                        if (!coverId.IsEmpty() && ((id == coverId) || (id == wxT("cover"))))
                            textStream << wxT(" properties=\"cover-image\"");
                        
                        if (htmlFile && !htmlFile->m_mediaOverlay.IsEmpty())
                        {
                            wxString mediaOverlayId = MakeIdFromFilename(htmlFile->m_mediaOverlay);
                            textStream << wxT(" media-overlay=\"") << mediaOverlayId << wxT("\"");
                        }
                    }

                    if (GetOptions().IsDTB())
                        mediaType.Replace(wxT("smil+xml"), wxT("smil"));

                    textStream << wxT(" media-type=\"") << mediaType << wxT("\"");

                    if (GetOptions().GetMajorEpubVersion() > 2)
                    {
                        wxArrayString arr;
                        if (htmlFile)
                            arr = DataUtilities::StringToArray(htmlFile->m_manifestProperties, wxT(" "));

                        wxArrayString epub3Properties;
                        if (isScripted)
                            epub3Properties.Add(wxT("scripted"));
                        if (usesSVG)
                            epub3Properties.Add(wxT("svg"));
                        if (usesMathML)
                            epub3Properties.Add(wxT("mathml"));
                        if (usesRemoteResources)
                            epub3Properties.Add(wxT("remote-resources"));

                        DataUtilities::MergeArrays(arr, epub3Properties);

                        if (arr.GetCount() > 0)
                            textStream << wxT(" properties=\"") << DataUtilities::ArrayToString(arr, wxT(" ")) << wxT("\"");
                    }

                    textStream << wxT("/>\n");
                }
            }
        }

        textStream << wxT("    </manifest>\n");

        wxArrayString standardPages;
        standardPages.Add(wxT("cover"));
        standardPages.Add(wxT("title-page"));
        standardPages.Add(wxT("toc"));

        wxArrayString spineFiles;
        wxArrayInt    spineLinear;

        // Let's get the ordering right.
        // First add any special pages.
        if (CanGenerateCoverPage())
        {
            wxString htmlFilename(generatedInfo.m_coverPageFilename);
            spineFiles.Add(htmlFilename);
            spineLinear.Add(1);
        }
        else if (GetFileForGuideType(m_locations, wxT("cover")))
        {
            ebHtmlFile* htmlFile = GetFileForGuideType(m_locations, wxT("cover"));
            wxString filename = htmlFile->GetRelativeHtmlFile(m_locations, m_options);
#ifdef __WXMSW__
            filename.Replace(wxT("\\"), wxT("/"));
#endif
            spineFiles.Add(filename);
            spineLinear.Add(htmlFile->m_includeInSpine ? 1 : 0);
        }

        if (m_options.m_generateTitlePage && !GetFileForGuideType(m_locations, wxT("title-page")))
        {
            spineFiles.Add(generatedInfo.m_titlePageFilename);
            spineLinear.Add(1);
        }

#if 0
        // No, let's output it in file order, not first.
        else if (GetFileForGuideType(m_locations, wxT("title-page")))
        {
            ebHtmlFile* htmlFile = GetFileForGuideType(m_locations, wxT("title-page"));
            wxString filename = htmlFile->GetRelativeHtmlFile(m_locations);
#ifdef __WXMSW__
            filename.Replace(wxT("\\"), wxT("/"));
#endif
            spineFiles.Add(filename);
            spineLinear.Add(htmlFile->m_includeInSpine ? 1 : 0);
        }
#endif

        if (m_options.m_generateTOC && !GetFileForGuideType(m_locations, wxT("toc")))
        {
            spineFiles.Add(generatedInfo.m_tocFilename);
            spineLinear.Add(1);
        }
#if 0
        // No, let's output it in file order, not first.
        else if (GetFileForGuideType(m_locations, wxT("toc")))
        {
            ebHtmlFile* htmlFile = GetFileForGuideType(m_locations, wxT("toc"));
            wxString filename = htmlFile->GetRelativeHtmlFile(m_locations);
#ifdef __WXMSW__
            filename.Replace(wxT("\\"), wxT("/"));
#endif
            spineFiles.Add(filename);
            spineLinear.Add(htmlFile->m_includeInSpine ? 1 : 0);
        }
#endif

        for (i = 0; i < htmlFiles.GetCount(); i++)
        {
            if (ebHtmlFile(htmlFiles[i]).IsHtmlFile() || (GetOptions().IsDTB() && FileUtilities::GetExtension(htmlFiles[i]) == wxT("smil")))
            {
                wxString filename(htmlFiles[i]);
                // Remove first part of path
                if (!m_locations.m_contentSubfolder.IsEmpty())
                    filename.Replace(m_locations.m_contentSubfolder + wxT("/"), wxEmptyString);
#ifdef __WXMSW__
                filename.Replace(wxT("\\"), wxT("/"));
#endif

                if (spineFiles.Index(filename) == wxNOT_FOUND)
                {
                    spineFiles.Add(filename);
                    spineLinear.Add(htmlFilesIncludeInSpine[i]);
                }
            }
        }

#if 1
        wxString ncxFileId = wxT("ncx");
#else
        wxString ncxFileId = MakeIdFromFilename(ncxFile);
        if (ncxFileId.IsEmpty())
            ncxFileId = wxT("toc");
#endif

        textStream << wxT("    <spine");
        if (GetOptions().m_generateNCX && !GetOptions().IsDTB())
            textStream << wxT(" toc=\"") << ncxFileId << wxT("\"");

        if (GetOptions().GetMajorEpubVersion() >= 3 && GetOptions().m_useRTLPageProgression)
            textStream << wxT(" page-progression-direction=\"rtl\"");

        // Adobe page map extension
        if (GetOptions().m_generateAdobePageMap && !GetPageMap().IsEmpty() && (GetOptions().GetMajorEpubVersion() < 3))
        {
            textStream << wxT(" page-map=\"pageMap\"");
        }

        textStream << wxT(">\n");

        for (i = 0; i < spineFiles.GetCount(); i++)
        {
            wxString filename(spineFiles[i]);
            wxString properties;
            wxString guideType;
            bool includeInSpine = true;

            {
                int idx = m_locations.FindHtmlFileByFilename(filename, m_options);
                if (idx != wxNOT_FOUND)
                {
                    ebHtmlFile& file = m_locations.m_htmlFiles[idx];

                    // No, just mark as linear=no if not included, unless outputting DTB.
                    //if (!file.m_includeInSpine)
                    //    includeInSpine = false;
                    if (GetOptions().IsDTB() && !file.m_includeInSpine)
                        includeInSpine = false;

                    guideType = GetValidEpubGuideType(file.m_guideType, GetOptions().GetMajorEpubVersion());
                    properties = file.m_properties;

                    if (file.m_fixedLayout && m_options.m_fixedLayout && m_options.m_fixedAndReflowableLayout && GetOptions().GetMajorEpubVersion() > 2)
                    {
                        // See http://idpf.org/epub/fxl/#property-layout

                        wxArrayString propArr;

                        propArr.Add(wxT("rendition:layout-pre-paginated"));

                        if (m_options.m_orientationLock.Lower() == wxT("portrait"))
                            propArr.Add(wxT("rendition:orientation-portrait"));
                        else if (m_options.m_orientationLock.Lower() == wxT("landscape"))
                            propArr.Add(wxT("rendition:orientation-landscape"));

                        // TODO: CHECK we don't add viewport meta line for reflowable pages in mixed mode

                        wxString synthSpreads = m_options.m_synthesizeSpreads.Lower();
                        // none, both, landscape, portrait
                        if (synthSpreads != wxT("default"))
                            propArr.Add(wxString(wxT("rendition:spread-")) + synthSpreads);

                        wxString extraProp = DataUtilities::ArrayToString(propArr, wxT(" "));
                        if (!properties.IsEmpty())
                            properties << wxT(" ");
                        properties << extraProp;
                    }
                }
                else
                {
                    // Give some hints for a cover in fixed layout
                    if ((filename == generatedInfo.m_coverPageFilename) &&
                        m_options.m_fixedLayout &&
                        (m_options.GetMajorEpubVersion() > 2) &&
                        (m_options.m_coverSize.x > 0) &&
                        (m_options.m_coverSize.y > 0))
                    {
                        wxSize pageSize;
                        pageSize.x = wxAtoi(m_options.m_fixedWidth);
                        pageSize.y = wxAtoi(m_options.m_fixedHeight);

                        int proportionCover = int(100.0 * (float(m_options.m_coverSize.x) / float(m_options.m_coverSize.y)));

                        wxArrayString propArr;
                        if (m_options.m_orientationLock.Lower() == wxT("landscape") && pageSize.x > 0 && pageSize.y > 0)
                        {
                            int proportionBook = int(100.0 * (float(pageSize.x) / float(pageSize.y)));

                            if (m_options.m_pagesPerSpread.Lower() != wxT("two"))
                            {
                                // The page size given here is the full width of a landscape page.
                                if (DataUtilities::ApproxEq(proportionCover, proportionBook, 10))
                                {
                                    propArr.Add(wxT("rendition:page-spread-center"));
                                }
                                else if (DataUtilities::ApproxEq(proportionCover, proportionBook/2, 10))
                                {
                                    if (m_options.m_synthesizeSpreads.Lower() == wxT("landscape") || m_options.m_synthesizeSpreads.Lower() == wxT("both"))
                                        propArr.Add(wxT("rendition:spread-landscape page-spread-right"));
                                    else
                                        propArr.Add(wxT("rendition:spread-none page-spread-right"));
                                }
                            }
                            else if (m_options.m_pagesPerSpread.Lower() == wxT("two"))
                            {
                                // The page size given here is the full width of a landscape page.
                                if (DataUtilities::ApproxEq(proportionCover, proportionBook*2, 10))
                                {
                                    propArr.Add(wxT("rendition:page-spread-center"));
                                }
                                else if (DataUtilities::ApproxEq(proportionCover, proportionBook, 10))
                                {
                                    if (m_options.m_synthesizeSpreads.Lower() == wxT("landscape") || m_options.m_synthesizeSpreads.Lower() == wxT("both"))
                                        propArr.Add(wxT("rendition:spread-landscape page-spread-right"));
                                    else
                                        propArr.Add(wxT("rendition:spread-none page-spread-right"));
                                }
                            }
                        }
                        properties = DataUtilities::ArrayToString(propArr, wxT(" "));
                    }
                }
            }
            wxString htmlFileId(MakeIdFromFilename(filename, guideType));

            if (m_options.m_generateTOC && filename == generatedInfo.m_tocFilename)
                htmlFileId = wxT("toc");

            // Do we ever want this in the spine in Epub 3?
            if (filename == wxT("navtoc.xhtml"))
                includeInSpine = false;

            if (includeInSpine)
            {
                bool linear = (spineLinear[i] == 1);

                // MobiPocket convention to eliminate HTML cover if have image cover
                if (coverPageId == htmlFileId && m_options.m_generateCoverPage && !m_locations.m_coverImageFile.IsEmpty() && m_options.m_excludeCoverFromReadingOrder)
                    linear = false;

                textStream << wxT("        <itemref idref=\"") << htmlFileId << wxT("\"");

                if (!GetOptions().IsDTB())
                {
                    if (!linear)
                        textStream << wxT(" linear=\"no\"");
                    if (!properties.IsEmpty())
                        textStream << wxT(" properties=\"") << properties << wxT("\"");
                }
                textStream << wxT("/>\n");
            }
        }

        textStream << wxT("    </spine>\n");

        // Ensure we don't write a guide if there are no valid entries
        int guideEntries = 0;
        wxString guideStr;
        {
            wxStringOutputStream guideOutputStream(& guideStr);
            wxTextOutputStream guideStream(guideOutputStream);

            if (m_options.m_generateGuide)
            {
                guideStream << wxT("    <guide>\n");

                bool outputCover = false;
                bool outputTitle = false;
                bool outputTOC = false;
                if (CanGenerateCoverPage())
                {
                    wxString htmlFilename(generatedInfo.m_coverPageFilename);
                    wxString guideType = wxT("cover");
                    wxString guideTitle = ebTextToHTML(GetStringFromTable(generatedInfo.m_coverPageTitle));

                    // This ensures that MobiPocket can ignore the cover page if there's an image.
                    guideStream << wxT("        <reference type=\"") << guideType << wxT("\" title=\"") << guideTitle << wxT("\"\n");
                    guideStream << wxT("            href=\"") << ebTextToHTML(htmlFilename) << wxT("\" />\n");

                    guideEntries ++;

                    outputCover = true;
                }

                if (m_options.m_generateTitlePage)
                {
                    wxString htmlFilename(generatedInfo.m_titlePageFilename);
                    // Presumably the guide section is always in Epub 2 format, so use guide type and not epub:type
                    wxString guideType = wxT("title-page");
                    //wxString guideType = GetValidEpubGuideType(htmlFile.m_guideType, GetOptions().GetMajorEpubVersion());
                    wxString guideTitle = ebTextToHTML(GetStringFromTable(generatedInfo.m_titlePageTitle));

                    guideStream << wxT("        <reference type=\"") << guideType << wxT("\" title=\"") << guideTitle << wxT("\"\n");
                    guideStream << wxT("            href=\"") << ebTextToHTML(htmlFilename) << wxT("#titlepage\" />\n");

                    guideEntries ++;

                    outputTitle = true;
                }

                if (m_options.m_generateTOC)
                {
                    wxString htmlFilename(generatedInfo.m_tocFilename);
                    wxString guideType = wxT("toc");
                    wxString guideTitle = ebTextToHTML(GetStringFromTable(generatedInfo.m_tocTitle));

                    guideStream << wxT("        <reference type=\"") << guideType << wxT("\" title=\"") << guideTitle << wxT("\"\n");
                    guideStream << wxT("            href=\"") << ebTextToHTML(htmlFilename) << wxT("#tableofcontents\" />\n");

                    guideEntries ++;

                    outputTOC = true;
                }

                for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
                {
                    // We might have assigned 'cover' to one of these, in which case, check if we have
                    // already generated it above, and don't output it in the guide again if so.
                    const ebHtmlFile& htmlFile = m_locations.m_htmlFiles[i];
                    if (htmlFile.IsValidFile() && (htmlFile.IsHtmlFile() || htmlFile.IsTextFile()) &&
                        !htmlFile.m_guideType.IsEmpty() &&
                        htmlFile.m_guideType != wxT("<none>") && htmlFile.m_guideType != wxT("(none)") &&
                        ((htmlFile.m_guideType != wxT("cover")) || (htmlFile.m_guideType == wxT("cover") && !outputCover)) &&
                        ((!htmlFile.m_guideType.Matches(wxT("title*page"))) || (htmlFile.m_guideType.Matches(wxT("title*page")) && !outputTitle)) &&
                        ((htmlFile.m_guideType != wxT("toc")) || (htmlFile.m_guideType == wxT("toc") && !outputTOC))
                        )
                    {
                        wxString htmlFilename(htmlFile.GetRelativeHtmlFile(m_locations, m_options));
                        if (!m_locations.m_contentSubfolder.IsEmpty())
                            htmlFilename.Replace(m_locations.m_contentSubfolder + wxT("/"), wxEmptyString);
#ifdef __WXMSW__
                        htmlFilename.Replace(wxT("\\"), wxT("/"));
#endif

                        wxString tocTitle = htmlFile.m_tocTitle;

                        /// Presumably gude is always in Epub 2 form
                        wxString guideType = GetValidEpubGuideType(htmlFile.m_guideType, 2 /* GetOptions().GetMajorEpubVersion() */);

                        ebConvertTextToHTML(tocTitle);

                        guideStream << wxT("        <reference type=\"") << guideType << wxT("\" title=\"") << tocTitle << wxT("\"\n");
                        guideStream << wxT("            href=\"") << ebTextToHTML(htmlFilename) << wxT("\" />\n");

                        guideEntries ++;
                    }
                }

                guideStream << wxT("    </guide>\n");
            }
        }

        if (guideEntries > 0)
        {
            size_t len = guideStr.length();
            wxCharBuffer buffer = wxConvUTF8.cWC2MB(guideStr, guideStr.length(), &len);
            stream.Write(buffer, len);
        }

        textStream << wxT("</package>\n");

        if (m_relativeZipFiles.Index(contentFileRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(contentFileRelative);
            m_absoluteZipFiles.Add(contentFileAbsolute);
        }
    }
    else
    {
        Log(wxString::Format(_("Could not create %s."), contentFileAbsolute.c_str()));
        return false;
    }

    return true;
}

// For Epub 3, make sure the identifier has the correct syntax.
bool ebEpubGenerator::FixIdentifierURN(ebElement& id)
{
    size_t i;
    for (i = 0; i < id.GetCount(); i++)
    {
        ebElementInstance& inst(id.GetInstance(i));
        wxString value = inst.GetValue();
        // Avoid EpubCheck errors with mismatching OPF/NCX identifiers due to spaces
        value.Trim(true); value.Trim(false);
        wxVariant* scheme = inst.FindAttribute(wxT("opf:scheme"));
        if (scheme)
        {
            wxString schemeValue = scheme->GetString().Lower();
            inst.RemoveAttribute(wxT("opf:scheme"));

            if (schemeValue.Find(wxT("isbn")) != wxNOT_FOUND)
            {
                if (value.Find(wxT("urn:")) == wxNOT_FOUND)
                {
                    inst.SetValue(wxString(wxT("urn:isbn:")) + value);

                }
                // This generates extra meta information
                if (!inst.FindAttribute(wxT("identifier-type")))
                    inst.SetAttributeValue(wxT("identifier-type"), wxT("15|onix:codelist5"));
            }
            else if (schemeValue.Find(wxT("ean")) != wxNOT_FOUND)
            {
                if (value.Find(wxT("urn:")) == wxNOT_FOUND)
                {
                    inst.SetValue(wxString(wxT("urn:ean:")) + value);
                }
                // This generates extra meta information
                // Assuming this is correct: http://www.editeur.org/files/ONIX%20for%20books%20-%20code%20lists/ONIX_BookProduct_CodeLists_Issue_23.html
                // "GS1 Global Trade Item Number, formerly known as EAN article number (13 digits)."
                if (!inst.FindAttribute(wxT("identifier-type")))
                    inst.SetAttributeValue(wxT("identifier-type"), wxT("15|onix:codelist5"));
            }
            else if (schemeValue.Find(wxT("uuid")) != wxNOT_FOUND)
            {
                if (value.Find(wxT("urn:")) == wxNOT_FOUND)
                {
                    inst.SetValue(wxString(wxT("urn:uuid:")) + value);
                }
                // This generates extra meta information
                if (!inst.FindAttribute(wxT("identifier-type")))
                    inst.SetAttributeValue(wxT("identifier-type"), wxT("uuid|xsd:string"));
            }
        }
    }
    return true;
}

wxString ebEpubGenerator::CreateTimeString(double totalSeconds)
{
    int hours = (int) (totalSeconds / 3600);
    int minutes = (int) ((totalSeconds - (hours * 3600)) / 60);
    double seconds = totalSeconds - (hours * 3600) - (minutes * 60);

    wxString secondsStr = wxString::Format(wxT("%01d:%02d:%06.03f"), hours, minutes, seconds);
    return secondsStr;
}


// If the URL has an anchor, make sure the anchor is valid for XHTML
wxString ebEpubGenerator::MakeURLAnchorValid(const wxString& url)
{
    wxString url2(url);
    if (url2.Find(wxT("#")) != wxNOT_FOUND)
    {
        wxString left = url2.BeforeFirst(wxT('#'));
        wxString bookmark = url2.AfterFirst(wxT('#'));

        if (!wxIsalpha(bookmark[0]))
            bookmark = wxT("a_") + bookmark;
        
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

        url2 = left + wxT("#") + bookmark;
    }
    return url2;
}

// Create NCX table of contents
bool ebEpubGenerator::CreateNCXFile()
{
    wxString ncxFileRelative;
    if (!m_locations.m_contentSubfolder.IsEmpty())
        ncxFileRelative << m_locations.m_contentSubfolder << wxT("/");
    ncxFileRelative << wxT("toc.ncx");
    wxString ncxFileAbsolute = AppendPaths(m_locations.m_workingFolder, ncxFileRelative);

    wxFileOutputStream stream(ncxFileAbsolute);
    if (stream.Ok())
    {
        if (GetOptions().GetMajorEpubVersion() > 2)
            FixIdentifierURN(m_basicInfo.m_id);

        wxString publisher = m_basicInfo.GetPublisher();
        wxString url = m_basicInfo.GetUrl();
        wxString title = m_basicInfo.GetTitle();
        wxString identifier = m_basicInfo.GetId();

        wxString bookId(m_basicInfo.m_id.GetAttributeValue(wxT("id")));
        if (!bookId.IsEmpty())
        {
            ebElementInstance* instance = m_basicInfo.m_id.FindInstance(wxT("id"), bookId);
            if (instance)
            {
                identifier = m_basicInfo.ReplaceKeywords(instance->GetAttributeValueString(wxT("Value")));
            }
        }

        wxString author = m_basicInfo.GetAuthor();
        identifier.Trim(true); identifier.Trim(false);

        wxString language = m_basicInfo.GetLanguage();

        if (language.IsEmpty())
            language = wxT("en");

        if (identifier.IsEmpty())
        {
            if (!url.IsEmpty())
                identifier = url + wxT("/");
            else if (publisher.IsEmpty())
                identifier = publisher + wxT(" ");
            identifier += title;
            ebConvertTextToHTML(identifier);
        }
        else
            ebConvertTextToHTML(identifier);

        ebConvertTextToHTML(language);
        ebConvertTextToHTML(title);
        ebConvertTextToHTML(publisher);
        ebConvertTextToHTML(author);

        wxCSConv conv(m_options.m_exportEncoding);
        wxTextOutputStream textStream(stream, wxEOL_NATIVE, conv);

        int maxDepth = 1;
        size_t i;
        for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
        {
            if (m_locations.m_htmlFiles[i].m_level > maxDepth)
                maxDepth = m_locations.m_htmlFiles[i].m_level;
        }

        textStream << wxT("<?xml version=\"1.0\" encoding=\"") << m_options.m_exportEncoding << wxT("\" ?>\n");

        // DOCTYPE not allowed in Epub 3
        if ((m_options.GetMajorEpubVersion() < 3) || m_options.IsDTB())
        {
            textStream << wxT("<!DOCTYPE ncx PUBLIC \"-//NISO//DTD ncx 2005-1//EN\" ");
            textStream << wxT("\"http://www.daisy.org/z3986/2005/ncx-2005-1.dtd\">\n");
        }

        textStream << wxT("<ncx xmlns=\"http://www.daisy.org/z3986/2005/ncx/\" xml:lang=\"") << language << wxT("\" version=\"2005-1\">\n");

        textStream << wxT("    <head>\n");
        textStream << wxT("        <meta name=\"dtb:uid\" content=\"") << identifier << wxT("\" />\n");

        textStream << wxT("        <meta name=\"dtb:depth\" content=\"") << wxString::Format(wxT("%d"), maxDepth) << wxT("\" />\n");
        textStream << wxT("        <meta name=\"dtb:totalPageCount\" content=\"0\" />\n");
        textStream << wxT("        <meta name=\"dtb:maxPageNumber\" content=\"0\" />\n");
        textStream << wxT("    </head>\n\n");

        textStream << wxT("    <docTitle>\n");
        textStream << wxT("        <text>") << title << wxT("</text>\n");
        textStream << wxT("    </docTitle>\n\n");

        if (m_options.IsDTB() && !author.IsEmpty())
        {
            textStream << wxT("    <docAuthor>\n");
            textStream << wxT("        <text>") << author << wxT("</text>\n");
            textStream << wxT("    </docAuthor>\n\n");
        }

        textStream << wxT("    <navMap>\n");

        // any generated files - cover, toc.

        ebGeneratedContentInfo generatedInfo(m_options);

        int id = 1;

        wxArrayString extraFiles;
        wxArrayString extraFileTitles;

        wxArrayString standardPages;
        // Actually, explicitly adding generated pages to extraFiles should be enough to not
        // repeat the pages.
#if 0
        standardPages.Add(wxT("cover"));
        standardPages.Add(wxT("title-page"));
        standardPages.Add(wxT("toc"));
#endif

        // Don't add cover unless specified. We allow insertion of the cover
        // even if we have prepared the rest of the NavMap, because there's
        // no way of including the cover in the NavMap in e.g. Jutoh
        if (m_options.m_includeCoverInNavMap)
        {
             if (CanGenerateCoverPage())
             {
                 extraFiles.Add(generatedInfo.m_coverPageFilename);

                 wxString title = GetStringFromTable(generatedInfo.m_coverPageTitle);
                 ebConvertTextToHTML(title);
                 extraFileTitles.Add(title);
             }
             else if (GetFileForGuideType(m_locations, wxT("cover")))
             {
                 ebHtmlFile* htmlFile = GetFileForGuideType(m_locations, wxT("cover"));
                 if (htmlFile->m_showInNavMap)
                 {
                     wxString filename = htmlFile->GetRelativeHtmlFile(m_locations, m_options);
#ifdef __WXMSW__
                     filename.Replace(wxT("\\"), wxT("/"));
#endif
                     extraFiles.Add(filename);

                     wxString title = GetStringFromTable(htmlFile->m_tocTitle);
                     ebConvertTextToHTML(title);
                     extraFileTitles.Add(title);
                 }
             }
        }

        bool useBookmarks = !m_options.m_navMapTopBookmark.IsEmpty();

        if (GetNavMap().IsEmpty())
        {
            if (m_options.m_generateTitlePage)
            {
                wxString url(generatedInfo.m_titlePageFilename);
                if (useBookmarks)
                    url << wxT("#titlepage");
                extraFiles.Add(url);

                wxString title = m_basicInfo.GetTitle();
                ebConvertTextToHTML(title);

                extraFileTitles.Add(title);
            }

            if (m_options.m_generateTOC)
            {
                // user table of contents, for readers that can't use the
                // epub navigation features.
                // Lulu doesn't like fragment ids in the NCX, so omit, unless specifically
                // using top bookmarks.
                wxString url(generatedInfo.m_tocFilename);
                if (useBookmarks)
                    url << wxT("#tableofcontents");
                extraFiles.Add(url);

                wxString title = GetStringFromTable(generatedInfo.m_tocTitle);
                ebConvertTextToHTML(title);

                extraFileTitles.Add(title);
            }
        }

        int currentLevel = 0;
            
        if (!GetNavMap().IsEmpty())
        {
            int playOrder = 1;

            // First the generated HTML files
            for (i = 0; i < extraFiles.GetCount(); i++)
            {
                wxString idStr(wxString::Format(wxT("%d"), (int) id));
                wxString htmlFilename(extraFiles[i]);
                wxString title(extraFileTitles[i]);
                wxString playOrderStr = wxString::Format(wxT("%d"), playOrder);
                
                textStream << wxT("        <navPoint id=\"navPoint-") << idStr << wxT("\" playOrder=\"") << playOrderStr << wxT("\">\n");
                textStream << wxT("            <navLabel>\n");
                textStream << wxT("                <text>") << title << wxT("</text>\n");
                textStream << wxT("            </navLabel>\n");
                textStream << wxT("            <content src=\"") << ebTextToHTML(htmlFilename) << wxT("\" />\n");
                textStream << wxT("        </navPoint>\n");
                
                id ++;
                playOrder ++;
            }
            
            // Use explicitly-passed navmap

            int lastPlayOrder = playOrder;
            wxString lastSource;

            for (i = 0; i < GetNavMap().GetItems().GetCount(); i++)
            {
                const ebNavMapItem& item = GetNavMap().GetItems()[i];

                if (item.m_showInNavMap)
                {
                    wxString idStr = item.m_id;
                    if (idStr.IsEmpty())
                    {
                        idStr = wxString::Format(wxT("navPoint-%d"), (int) id);
                        id ++;
                    }
                    
                    wxString ref = item.m_source;
#ifdef __WXMSW__
                    ref.Replace(wxT("\\"), wxT("/"));
#endif
                    ref = MakeURLAnchorValid(ref);
                    if (ref.IsEmpty())
                    {
                        if (!item.m_title.IsEmpty())
                        {
                            wxString indent = IndentString(wxT("        "), currentLevel);
                            textStream << indent << wxT("<!-- ") << DataUtilities::MakeHtmlCommentValid(ebTextToHTML(item.m_title)) << wxT(" -->\n");
                        }
                    }
                    else
                    {
                        int level = item.m_level;
                        if (level < 1)
                            level = 1;
                        wxString title = item.m_title;
                        ebConvertTextToHTML(title);

                        // Avoid different play order for the same source
                        if (ref == lastSource)
                            playOrder = lastPlayOrder;

                        wxString playOrderStr = wxString::Format(wxT("%d"), playOrder);

                        lastSource = ref;
                        lastPlayOrder = playOrder;

                        if (level > currentLevel + 1)
                        {
                            Log(wxString::Format(_("In NavMap (contents), section %s has a level greater than the previous level plus one. Ignoring."), title.c_str()));
                            level = currentLevel + 1;
                        }

                        if (currentLevel >= level)
                        {
                            int j;
                            for (j = currentLevel; j >= level; j--)
                            {
                                textStream << IndentString(wxT("    </navPoint>\n"), j);
                            }
                        }

                        wxString indent = IndentString(wxEmptyString, level);

                        textStream << indent << wxT("    <navPoint id=\"") << idStr << wxT("\" playOrder=\"") << playOrderStr << wxT("\">\n");
                        textStream << indent << wxT("        <navLabel>\n");
                        textStream << indent << wxT("            <text>") << title << wxT("</text>\n");
                        textStream << indent << wxT("        </navLabel>\n");
                        textStream << indent << wxT("        <content src=\"") << ebTextToHTML(ref) << wxT("\"/>\n");

                        currentLevel = level;

                        playOrder ++;
                    }
                }
            }
        }
        else
        {
            // Auto-generate navmap

            int playOrder = 1;
            
            // First the generated HTML files
            for (i = 0; i < extraFiles.GetCount(); i++)
            {
                wxString idStr(wxString::Format(wxT("%d"), (int) id));
                wxString playOrderStr(wxString::Format(wxT("%d"), (int) playOrder));
                wxString htmlFilename(extraFiles[i]);
                wxString title(extraFileTitles[i]);
                
                textStream << wxT("        <navPoint id=\"navPoint-") << idStr << wxT("\" playOrder=\"") << playOrderStr << wxT("\">\n");
                textStream << wxT("            <navLabel>\n");
                textStream << wxT("                <text>") << title << wxT("</text>\n");
                textStream << wxT("            </navLabel>\n");
                textStream << wxT("            <content src=\"") << ebTextToHTML(htmlFilename) << wxT("\" />\n");
                textStream << wxT("        </navPoint>\n");

                // No, this implies we can process it as below, but we can't do the ordering exactly.
                //currentLevel = 1;
                
                id ++;
                playOrder ++;
            }

            int lastPlayOrder = playOrder;
            wxString lastSource;
            
            // Next the remaining HTML files
            for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
            {
                wxString idStr(wxString::Format(wxT("%d"), (int) id));
                const ebHtmlFile& htmlFile = m_locations.m_htmlFiles[i];
                wxString htmlFilename;
                bool isPlaceholder = false;
                if (htmlFile.IsValidFile())
                    htmlFilename = htmlFile.GetRelativeHtmlFile(m_locations, m_options);
                else
                {
                    // We don't have a filename, so the link target should be
                    // the next valid filename
                    isPlaceholder = true;
                    size_t j;
                    for (j = i+1; j < m_locations.m_htmlFiles.GetCount(); j++)
                    {
                        if (m_locations.m_htmlFiles[j].IsValidFile())
                        {
                            htmlFilename = m_locations.m_htmlFiles[j].GetRelativeHtmlFile(m_locations, m_options);
                            break;
                        }
                    }
                }

                if (!htmlFilename.IsEmpty() &&
                    (htmlFile.IsHtmlFile() || htmlFile.IsTextFile() || isPlaceholder) &&
                    htmlFile.m_showInNavMap &&
                    (isPlaceholder || extraFiles.Index(htmlFile.m_fileLocation) == wxNOT_FOUND) &&
                    (isPlaceholder || standardPages.Index(htmlFile.m_guideType) == wxNOT_FOUND)) // don't repeat standard pages we already dealt with
                {
#ifdef __WXMSW__
                    htmlFilename.Replace(wxT("\\"), wxT("/"));
#endif
                    // Use a top-of-the-page bookmark if found; this works around problems
                    // with Kindle not navigating to the correct section.
                    if (useBookmarks && htmlFilename.Find(wxT("#")) == wxNOT_FOUND)
                        htmlFilename << wxT("#") << m_options.m_navMapTopBookmark;

                    // Avoid different play order for the same source
                    if (lastSource == htmlFilename)
                        playOrder = lastPlayOrder;

                    wxString playOrderStr(wxString::Format(wxT("%d"), (int) playOrder));

                    lastPlayOrder = playOrder;
                    lastSource = htmlFilename;

                    wxString title(htmlFile.m_tocTitle);
                    ebConvertTextToHTML(title);

                    int thisLevel = htmlFile.m_level;
                    
                    // Force correctness, since we're dealing with the NCX here and don't offer a way to fix it.
                    while (thisLevel > currentLevel + 1)
                    {
                        thisLevel --;

                        //Log(wxString::Format(_("Section %s has a level greater than the previous level plus one."), htmlFile.m_tocTitle.c_str()));
                        //return false;
                    }
                    
                    if (currentLevel >= thisLevel)
                    {
                        int j;
                        for (j = currentLevel; j >= thisLevel; j--)
                        {
                            textStream << IndentString(wxT("    </navPoint>\n"), j);
                        }
                    }
                    
                    wxString indent = IndentString(wxEmptyString, thisLevel);
                    
                    textStream << indent << wxT("    <navPoint id=\"navPoint-") << idStr << wxT("\" playOrder=\"") << playOrderStr << wxT("\">\n");
                    textStream << indent << wxT("        <navLabel>\n");
                    textStream << indent << wxT("            <text>") << title << wxT("</text>\n");
                    textStream << indent << wxT("        </navLabel>\n");
                    textStream << indent << wxT("        <content src=\"") << ebTextToHTML(htmlFilename) << wxT("\" />\n");
                    
                    currentLevel = thisLevel;
                    
                    id ++;

                    playOrder ++;
                }
                //else
                //    currentLevel = htmlFile.m_level;
                
            }
        }

        if (currentLevel > 0)
        {
            int j;
            for (j = currentLevel; j > 0; j--)
            {
                textStream << IndentString(wxT("    </navPoint>\n"), j);
            }
        }

        textStream << wxT("    </navMap>\n");

        if (GetOptions().m_generatePageList && !GetPageMap().IsEmpty())
        {
            textStream << wxT("    <pageList id=\"pages\" class=\"pageList\">\n");

            // 2024-10-30
            textStream << wxT("        <navLabel><text>Pages</text></navLabel>\n");

            size_t i;
            for (i = 0; i < GetPageMap().GetCount(); i++)
            {
                wxString name = GetPageMap().GetName(i);
                wxString target = GetPageMap().GetTarget(i);

                wxString pageId = wxString::Format(wxT("page%d"), int(i));
                wxString playOrder = wxString::Format(wxT("%d"), int(i+1));

                // 2024-10-30 added playOrder
                textStream << wxT("        <pageTarget id=\"") << pageId << wxT("\" value=\"") << name << wxT("\" ") << wxT("type=\"normal\" playOrder=\"") << playOrder << wxT("\">\n");
                textStream << wxT("            <navLabel>\n");
                textStream << wxT("                <text>") << name << wxT("</text>\n");
                textStream << wxT("            </navLabel>\n");
                textStream << wxT("            <content src=\"") << target << wxT("\"/>\n");
                textStream << wxT("        </pageTarget>\n");
            }

            textStream << wxT("    </pageList>\n");
        }

        textStream << wxT("</ncx>\n");

        if (m_relativeZipFiles.Index(ncxFileRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(ncxFileRelative);
            m_absoluteZipFiles.Add(ncxFileAbsolute);
        }
    }
    else
    {
        Log(wxString::Format(_("Could not create %s."), ncxFileAbsolute.c_str()));
        return false;
    }

    return true;
}

// Create the Epub 3 ToC file
bool ebEpubGenerator::CreateNavFile()
{
    wxString navFileRelative;
    if (!m_locations.m_contentSubfolder.IsEmpty())
        navFileRelative << m_locations.m_contentSubfolder << wxT("/");
    navFileRelative << wxT("navtoc.xhtml");
    wxString navFileAbsolute = AppendPaths(m_locations.m_workingFolder, navFileRelative);

    wxFileOutputStream stream(navFileAbsolute);
    if (stream.Ok())
    {
        wxString publisher = m_basicInfo.GetPublisher();
        wxString url = m_basicInfo.GetUrl();
        wxString title = m_basicInfo.GetTitle();
        wxString identifier = m_basicInfo.GetId();
        identifier.Trim(true); identifier.Trim(false);
        wxString language = m_basicInfo.GetLanguage();

        if (language.IsEmpty())
            language = wxT("en");

        if (identifier.IsEmpty())
        {
            if (!url.IsEmpty())
                identifier = url + wxT("/");
            else if (publisher.IsEmpty())
                identifier = publisher + wxT(" ");
            identifier += title;
            ebConvertTextToHTML(identifier);
        }
        else
            ebConvertTextToHTML(identifier);

        ebConvertTextToHTML(language);
        ebConvertTextToHTML(title);
        ebConvertTextToHTML(publisher);

        wxTextOutputStream textStream(stream, wxEOL_NATIVE, wxConvUTF8);

        int maxDepth = 1;
        size_t i;
        for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
        {
            if (m_locations.m_htmlFiles[i].m_level > maxDepth)
                maxDepth = m_locations.m_htmlFiles[i].m_level;
        }

        int flags = 0;
        if (m_options.m_useRTL)
            flags |= ebHTML_CONVERSION_RTL;
        WriteHTMLHead(textStream, title, m_locations.m_cssFile, flags, & m_options);

        ebGeneratedContentInfo info(m_options);
        
        textStream << wxT("<body>\n");

        // any generated files - cover, toc.

        ebGeneratedContentInfo generatedInfo(m_options);

        int id = 1;

        wxArrayString extraFiles;
        wxArrayString extraFileTitles;

        wxArrayString standardPages;
        //standardPages.Add(wxT("cover"));
        //standardPages.Add(wxT("title-page"));
        //standardPages.Add(wxT("toc"));

        // Don't add cover unless specified.
        if (m_options.m_includeCoverInNavMap)
        {
             if (CanGenerateCoverPage())
             {
                 extraFiles.Add(generatedInfo.m_coverPageFilename);

                 wxString title = GetStringFromTable(generatedInfo.m_coverPageTitle);
                 //ebConvertTextToHTML(title);
                 extraFileTitles.Add(title);
             }
#if 0
             else if (GetFileForGuideType(m_locations, wxT("cover")))
             {
                 ebHtmlFile* htmlFile = GetFileForGuideType(m_locations, wxT("cover"));
                 if (htmlFile->m_showInNavMap)
                 {
                     wxString filename = htmlFile->GetRelativeHtmlFile(m_locations, m_options);
#ifdef __WXMSW__
                     filename.Replace(wxT("\\"), wxT("/"));
#endif
                     extraFiles.Add(filename);

                     wxString title = GetStringFromTable(htmlFile->m_tocTitle);
                     extraFileTitles.Add(title);
                 }
             }
#endif
        }

        if (m_options.m_generateTitlePage)
        {
            extraFiles.Add(generatedInfo.m_titlePageFilename);

            wxString title = m_basicInfo.GetTitle();

            extraFileTitles.Add(title);
        }
#if 0
        else if (GetFileForGuideType(m_locations, wxT("title-page")))
        {
            ebHtmlFile* htmlFile = GetFileForGuideType(m_locations, wxT("title-page"));
            if (htmlFile->m_showInNavMap)
            {
                wxString filename = htmlFile->GetRelativeHtmlFile(m_locations, m_options);
#ifdef __WXMSW__
                filename.Replace(wxT("\\"), wxT("/"));
#endif
                extraFiles.Add(filename);

                wxString title = GetStringFromTable(htmlFile->m_tocTitle);
                extraFileTitles.Add(title);
            }
        }
#endif

        if (m_options.m_generateTOC)
        {
            // user table of contents, for readers that can't use the
            // epub navigation features.
            extraFiles.Add(generatedInfo.m_tocFilename);

            wxString title = GetStringFromTable(generatedInfo.m_tocTitle);

            extraFileTitles.Add(title);
        }
#if 0
        else if (GetFileForGuideType(m_locations, wxT("toc")))
        {
            ebHtmlFile* htmlFile = GetFileForGuideType(m_locations, wxT("toc"));
            if (htmlFile->m_showInNavMap)
            {
                wxString filename = htmlFile->GetRelativeHtmlFile(m_locations, m_options);
#ifdef __WXMSW__
                filename.Replace(wxT("\\"), wxT("/"));
#endif
                extraFiles.Add(filename);

                wxString title = GetStringFromTable(htmlFile->m_tocTitle);
                extraFileTitles.Add(title);
            }
        }
#endif

        ebNavMap* navMap = NULL;
        ebNavMap localNavMap;
        if (!GetNavMap().IsEmpty())
            navMap = & GetNavMap();
        else
        {
            // Don't have an explicit nav map, so create a local one automatically
            navMap = & localNavMap;

            // First the generated HTML files
            for (i = 0; i < extraFiles.GetCount(); i++)
            {
                wxString idStr(wxString::Format(wxT("id%d"), (int) id));
                wxString htmlFilename(extraFiles[i]);
                wxString title(extraFileTitles[i]);

                navMap->GetItems().Add(ebNavMapItem(1, title, htmlFilename, idStr));                
                id ++;
            }
            
            // Next the remaining HTML files
            for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
            {
                wxString idStr(wxString::Format(wxT("id%d"), (int) id));
                const ebHtmlFile& htmlFile = m_locations.m_htmlFiles[i];
                wxString htmlFilename;
                bool isPlaceholder = false;
                if (htmlFile.IsValidFile())
                    htmlFilename = htmlFile.GetRelativeHtmlFile(m_locations, m_options);
                else
                {
                    // We don't have a filename, so the link target should be
                    // the next valid filename
                    isPlaceholder = true;
                    size_t j;
                    for (j = i+1; j < m_locations.m_htmlFiles.GetCount(); j++)
                    {
                        if (m_locations.m_htmlFiles[j].IsValidFile())
                        {
                            htmlFilename = m_locations.m_htmlFiles[j].GetRelativeHtmlFile(m_locations, m_options);
                            break;
                        }
                    }
                }

                if (!htmlFilename.IsEmpty() &&
                    (htmlFile.IsHtmlFile() || htmlFile.IsTextFile() || isPlaceholder) &&
                    htmlFile.m_showInNavMap &&
                    (isPlaceholder || extraFiles.Index(htmlFile.m_fileLocation) == wxNOT_FOUND) &&
                    (isPlaceholder || standardPages.Index(htmlFile.m_guideType) == wxNOT_FOUND)) // don't repeat standard pages we already dealt with
                {
#ifdef __WXMSW__
                    htmlFilename.Replace(wxT("\\"), wxT("/"));
#endif
                    wxString title(htmlFile.m_tocTitle);
                    navMap->GetItems().Add(ebNavMapItem(htmlFile.m_level, title, htmlFilename, idStr));                                    
                    id ++;
                }
            }
        }

        if (navMap && !navMap->IsEmpty())
        {
            textStream << wxT("    <nav xmlns:epub=\"http://www.idpf.org/2007/ops\" epub:type=\"toc\"");
            textStream << ARIARoleAttributeForEpubType(wxT("toc"));
            textStream << wxT(" id=\"navtoc\">\n");
            // Let's be consistent and use h2 with no other styling for all nav elements.
            textStream << wxT("    <h2>") << ebTextToHTML(GetStringFromTable(info.m_tocTitle)) << wxT("</h2>\n\n");
#if 0
            textStream << wxT("    <") << GetHeadingString(GetOptions().m_tocHeadingLevel) << wxT(" class=\"") << GetOptions().m_tocHeadingClass << wxT("\">") << ebTextToHTML(GetStringFromTable(info.m_tocTitle)) << wxT("</") << GetHeadingString(GetOptions().m_tocHeadingLevel) << wxT(">\n\n");
#endif
            GenerateNavMapList(navMap, id, textStream, false /* landmarks */);
            textStream << wxT("    </nav>\n");
        }

        wxString guide = ebTextToHTML(GetStringFromTable(wxT("Guide")));

        // Only add the landmarks nav map if there's at least one guide type, or we'll get an error
        // from EpubCheck.
        if (navMap && GetGuideTypeCount(navMap) > 0)
        {
            // TODO: landmarks section. Have a separate function for outputting content of a nav element.
            textStream << wxT("    <nav xmlns:epub=\"http://www.idpf.org/2007/ops\" epub:type=\"landmarks\" id=\"guide\" aria-labelledby=\"guideheading\">\n");

            // TODO: make heading number/class customisable
            textStream << wxT("    <h2 id=\"guideheading\">") << guide << wxT("</h2>\n");

            GenerateNavMapList(navMap, id, textStream, true /* landmarks */);

            textStream << wxT("    </nav>\n");
        }

        if (!GetPageMap().IsEmpty())
        {
            textStream << wxT("    <nav xmlns:epub=\"http://www.idpf.org/2007/ops\" epub:type=\"page-list\"");
            textStream << ARIARoleAttributeForEpubType(wxT("page-list"));
            textStream << wxT(" id=\"page-list\">\n");

            // TODO: make heading number/class customisable
            textStream << wxT("    <h2>") << wxT("Page Map") << wxT("</h2>\n");

            textStream << wxT("    <ol>\n");
            size_t i;
            for (i = 0; i < GetPageMap().GetCount(); i++)
            {
                wxString name = GetPageMap().GetName(i);
                wxString target = GetPageMap().GetTarget(i);

                textStream << wxT("      <li><a href=\"") << target << wxT("\">") << name << wxT("</a></li>\n");
            }

            textStream << wxT("    </ol>\n");

            textStream << wxT("    </nav>\n");
        }
        
        if (m_relativeZipFiles.Index(navFileRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(navFileRelative);
            m_absoluteZipFiles.Add(navFileAbsolute);
        }

        textStream << wxT("</body>\n</html>");

    }
    else
    {
        Log(wxString::Format(_("Could not create %s."), navFileAbsolute.c_str()));
        return false;
    }

    return true;
}

// Create the Adobe page map file for Epub 2
bool ebEpubGenerator::CreateAdobePageMapFile()
{
    if (GetPageMap().IsEmpty())
        return true;

    wxString pageMapRoot = ebGeneratedContentInfo(GetOptions()).m_pageMapFilename;

    wxString pageFileRelative;
    if (!m_locations.m_contentSubfolder.IsEmpty())
        pageFileRelative << m_locations.m_contentSubfolder << wxT("/");
    pageFileRelative << pageMapRoot;
    wxString pageFileAbsolute = AppendPaths(m_locations.m_workingFolder, pageFileRelative);

    wxFileOutputStream stream(pageFileAbsolute);
    if (stream.Ok())
    {
        wxCSConv conv(m_options.m_exportEncoding);
        wxTextOutputStream textStream(stream, wxEOL_NATIVE, conv);

        textStream << wxT("<?xml version=\"1.0\" encoding=\"") << m_options.m_exportEncoding << wxT("\"?>\n");
        textStream << wxT("<page-map xmlns=\"http://www.idpf.org/2007/opf\">\n");

        size_t i;
        for (i = 0; i < GetPageMap().GetCount(); i++)
        {
            wxString name = GetPageMap().GetName(i);
            wxString target = GetPageMap().GetTarget(i);

            textStream << wxT("  <page name=\"") << name << wxT("\" href=\"") << target << wxT("\" />\n");
        }

        textStream << wxT("</page-map>\n");

        m_relativeZipFiles.Add(pageFileRelative);
        m_absoluteZipFiles.Add(pageFileAbsolute);

        ebHtmlFile htmlFile;
        htmlFile.m_fileLocation = pageMapRoot;
        htmlFile.m_showInNavMap = false;
        htmlFile.m_showInTOC = false;
        htmlFile.m_mediaType = wxT("application/oebps-page-map+xml");
        htmlFile.m_id = wxT("pageMap");
        m_locations.m_htmlFiles.Add(htmlFile);

        return true;
    }
    else
        return false;
}

// Count the number of guide types in files referenced by the nav map, so we can
// decide whether to output a landmarks toc
int ebEpubGenerator::GetGuideTypeCount(ebNavMap* navMap)
{
    int count = 0;
    size_t i;
    for (i = 0; i < navMap->GetItems().GetCount(); i++)
    {
        const ebNavMapItem& item = navMap->GetItems()[i];

        wxString filename = item.m_source.BeforeFirst(wxT('#'));

        int idx = GetFileLocations().FindFileByFilename(filename);
        wxString guideType;
        if (idx != -1)
        {
            guideType = GetValidEpubGuideType(GetFileLocations().GetHtmlFiles()[idx].m_guideType, 3);
        }
        if (!guideType.IsEmpty())
            count ++;
    }
    return count;
}

bool ebEpubGenerator::GenerateNavMapList(ebNavMap* navMap, int& id, wxTextOutputStream& textStream, bool landmarks)
{
    int currentLevel = 0;

    // TODO: what should this be?
    wxString tocListItemClass;
    wxString lastFilename;

    wxString idPrefix = wxT("navtoc");
    if (landmarks)
        idPrefix = wxT("guide");

    size_t i;
    for (i = 0; i < navMap->GetItems().GetCount(); i++)
    {
        const ebNavMapItem& item = navMap->GetItems()[i];

        wxString filename = item.m_source.BeforeFirst(wxT('#'));

        int idx = GetFileLocations().FindFileByFilename(filename);
        wxString guideType;
        if (idx != -1)
        {
            guideType = GetValidEpubGuideType(GetFileLocations().GetHtmlFiles()[idx].m_guideType, 3);
        }

        // Don't repeat a landmark if we're seeing the same file as before,
        // since we're simply using the same guide type.
        if (landmarks && (filename == lastFilename))
            guideType = wxEmptyString;
        if (guideType == wxT("(none)") || guideType == wxT("<none>"))
            guideType = wxEmptyString;

        lastFilename = filename;
        
        if (item.m_showInNavMap && (!landmarks || (landmarks && !guideType.IsEmpty())))
        {
            // Generate each time to ensure no duplicates
            wxString idStr; //  = item.m_id;
            //if (idStr.IsEmpty())
            {
                idStr = wxString::Format(wxT("%s-%d"), idPrefix.c_str(), (int) id);
                id ++;
            }
            
            wxString ref = item.m_source;
#ifdef __WXMSW__
            ref.Replace(wxT("\\"), wxT("/"));
#endif
            ref = MakeURLAnchorValid(ref);
            
            int level = item.m_level;
            if (level < 1)
                level = 1;

            // Flatten if using landmarks since they can occur in arbitrary parts of the hierarchy
            if (landmarks)
                level = 1;

            wxString title = item.m_title;
            ebConvertTextToHTML(title);
            
            if (level > currentLevel + 1)
            {
                Log(wxString::Format(_("In table of contents, section %s has a level greater than the previous level plus one. Ignoring."), title.c_str()));
            }
            else
            {
                if (level == currentLevel)
                {
                    // Close the preceding item
                    textStream << IndentString(wxT("</li>\n"), level);
                }

                if (currentLevel > level)
                {
                    int j;
                    for (j = currentLevel; j > level; j--)
                    {
                        textStream << IndentString(wxT("</li>\n"), j);
                        textStream << IndentString(wxT("</ol>\n"), j);
                    }
                    currentLevel = level;
                    textStream << IndentString(wxT("</li>\n"), level);
                }
                
                wxString indent = IndentString(wxEmptyString, level);
                wxString indentInner = IndentString(wxEmptyString, level+1);
                if (level > currentLevel)
                    textStream << indent << wxT("<ol>\n");
                
                textStream << indent << wxT("<li id=\"") << idStr << wxT("\"");
                if (!tocListItemClass.IsEmpty())
                    textStream << wxT(" class=\"") << tocListItemClass << wxT("\"");
                textStream << wxT(">\n");

                if (!ref.IsEmpty())
                    textStream << indentInner << wxT("<a");
                else
                    textStream << indentInner << wxT("<span");

                if (landmarks && !guideType.IsEmpty())
                {
                    textStream << wxT(" epub:type=\"") << guideType << wxT("\"");
                    // Causes Epubcheck error
                    //textStream << ARIARoleAttributeForEpubType(guideType);
                }
                
                if (!ref.IsEmpty())
                    textStream << wxT(" href=\"") << ebTextToHTML(ref) << wxT("\">");
                else
                    textStream << wxT(">");

                textStream << title;
                
                if (!ref.IsEmpty())
                    textStream << wxT("</a>\n");
                else
                    textStream << wxT("</span>\n");
                
                currentLevel = level;
            }
        }
    }
    if (currentLevel > 0)
    {
        size_t j;
        for (j = currentLevel; j > 0; j--)
        {
            textStream << IndentString(wxT("</li>\n"), j);
            textStream << IndentString(wxT("</ol>\n"), j);
        }
    }

    return true;
}

// Create HTML table of contents
bool ebEpubGenerator::CreateHTMLTOCFile()
{
    if (m_options.m_generateTOC)
    {
        ebGeneratedContentInfo contentInfo(m_options);

        wxString tocPageFileRelative;
        if (!m_locations.m_contentSubfolder.IsEmpty())
            tocPageFileRelative << m_locations.m_contentSubfolder << wxT("/");
        tocPageFileRelative << contentInfo.m_tocFilename;
        wxString tocPageFileAbsolute = AppendPaths(m_locations.m_workingFolder, tocPageFileRelative);
        wxString tocPageTitle = GetStringFromTable(contentInfo.m_tocTitle); // Or the book title?
        ebConvertTextToHTML(tocPageTitle);

        {
            wxFileOutputStream stream(tocPageFileAbsolute);
            wxTextOutputStream textStream(stream, wxEOL_NATIVE, wxConvUTF8);

            int flags = 0;
            if (m_options.m_useRTL)
                flags |= ebHTML_CONVERSION_RTL;

            WriteHTMLHead(textStream, tocPageTitle, m_locations.m_cssFile, flags, & m_options);

            wxString titleHeadingStr = GetHeadingString(m_options.m_tocHeadingLevel);

            wxString tocHeadingClass = wxT("toc_heading");
            wxString tocEntryClass = wxT("p_toc");

            if (!m_options.m_tocHeadingClass.IsEmpty())
                tocHeadingClass = m_options.m_tocHeadingClass;
            if (!m_options.m_tocEntryClass.IsEmpty())
                tocEntryClass = m_options.m_tocEntryClass;

            wxString epubType;
            // nav page also has this type, but I think it's OK to repeat it.
            if (m_options.GetMajorEpubVersion() > 2)
            {
                epubType = wxT(" epub:type=\"toc\"");
                epubType << ARIARoleAttributeForEpubType(wxT("toc"));
            }

            textStream << wxT("<body");
            textStream << wxT(">\n");

            // Let's always use Epub convention now. Kindle guidelines no longer
            // specify this.
#if 0
            if (m_options.m_generateMobiPocket)
                textStream << wxT("<a id=\"tableofcontents\"/>");
#endif

            textStream << wxT("<") << titleHeadingStr << wxT(" class=\"") << tocHeadingClass << wxT("\">");

//            if (!m_options.m_generateMobiPocket)
                textStream << wxT("<a id=\"tableofcontents\"/>");

            textStream << tocPageTitle;
            textStream << wxT("</") << titleHeadingStr << wxT(">\n\n");

            size_t i;
            for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
            {
                const ebHtmlFile& htmlFile = m_locations.m_htmlFiles[i];
                wxString htmlFilename;
                bool isPlaceholder = false;
                if (htmlFile.IsValidFile())
                    htmlFilename = htmlFile.GetRelativeHtmlFile(m_locations, m_options);
                else
                {
                    // We don't have a filename, so the link target should be
                    // the next valid filename
                    isPlaceholder = true;
                    size_t j;
                    for (j = i+1; j < m_locations.m_htmlFiles.GetCount(); j++)
                    {
                        if (m_locations.m_htmlFiles[j].IsValidFile())
                        {
                            htmlFilename = m_locations.m_htmlFiles[j].GetRelativeHtmlFile(m_locations, m_options);
                            break;
                        }
                    }
                }

                if (!htmlFilename.IsEmpty() &&
                    (htmlFile.IsHtmlFile() || htmlFile.IsTextFile() || isPlaceholder) && htmlFile.m_showInTOC && htmlFile.m_guideType != wxT("toc"))
                {
#ifdef __WXMSW__
                    htmlFilename.Replace(wxT("\\"), wxT("/"));
#endif
                    wxString title(htmlFile.m_tocTitle);
                    ebConvertTextToHTML(title);

                    // 2015-02-05 Don't know why we added an extra indent. It will be handled by the style.
#if 0
                    int indentStep = 2; // em per indent
                    wxString indentStyle;
                    int indentMM = htmlFile.m_level * indentStep;
                    if (indentMM > 0)
                        indentStyle = wxString::Format(wxT("style = \"margin-left: %dem;\""), indentMM);
#endif
                    wxString startTag(wxT("<p"));
                    wxString endTag(wxT("</p>"));
                    if (GetOptions().m_useDiv)
                    {
                        startTag = wxT("<div");
                        endTag = wxT("</div>");
                    }
                    textStream << startTag << wxT(" class=\"") << tocEntryClass << wxT("\"");
                    if (m_options.m_useRTL)
                        textStream << wxT(" dir=\"rtl\"");
#if 0
                    if (!indentStyle.IsEmpty())
                        textStream << wxT(" ") << indentStyle;
#endif
                    textStream << wxT(">");

                    if (!htmlFilename.IsEmpty())
                        textStream << wxT("<a href=\"") << ebTextToHTML(htmlFilename) << wxT("\">");
                    textStream << title;
                    if (!htmlFilename.IsEmpty())
                        textStream << wxT("</a>");
                    textStream << endTag << wxT("\n");
                }
            }

            textStream << wxT("</body>\n</html>\n");
        }

        if (m_relativeZipFiles.Index(tocPageFileRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(tocPageFileRelative);
            m_absoluteZipFiles.Add(tocPageFileAbsolute);
        }
    }

    return true;
}

// Create title page file
bool ebEpubGenerator::CreateTitlePageFile()
{
    if (m_options.m_generateTitlePage)
    {
        ebGeneratedContentInfo contentInfo(m_options);

        wxString titlePageFileRelative;
        if (!m_locations.m_contentSubfolder.IsEmpty())
            titlePageFileRelative << m_locations.m_contentSubfolder << wxT("/");
        titlePageFileRelative << contentInfo.m_titlePageFilename;
        wxString titlePageFileAbsolute = AppendPaths(m_locations.m_workingFolder, titlePageFileRelative);
        wxString titlePageTitle = m_basicInfo.GetTitle();

        wxString author = m_basicInfo.GetAuthor();
        wxString contributors = m_basicInfo.GetContributors();
        wxString publisher = m_basicInfo.GetPublisher();
        wxString date = m_basicInfo.GetDate();

        ebConvertTextToHTML(titlePageTitle);
        ebConvertTextToHTML(contributors);
        ebConvertTextToHTML(author);
        ebConvertTextToHTML(publisher);
        ebConvertTextToHTML(date);

        {
            wxFileOutputStream stream(titlePageFileAbsolute);
            wxTextOutputStream textStream(stream, wxEOL_NATIVE, wxConvUTF8);

            int flags = 0;
            if (m_options.m_useRTL)
                flags |= ebHTML_CONVERSION_RTL;

            wxString titleStyle = wxT("style=\"text-align: center; text-indent: 0em;\"");

            WriteHTMLHead(textStream, titlePageTitle, m_locations.m_cssFile, flags, & m_options);

            textStream << wxT("<body>\n");
            if (m_options.m_generateMobiPocket || m_options.m_kindleFormat)
                textStream << wxT("<a id=\"titlepage\"/>");

            textStream << wxT("<h1 ") << titleStyle << wxT(">");
            
            if (!m_options.m_generateMobiPocket || m_options.m_kindleFormat)
                textStream << wxT("<a id=\"titlepage\"/>");

            textStream << titlePageTitle << wxT("</h1>\n\n");

            if (!author.IsEmpty())
                textStream << wxT("<h2 ") << titleStyle << wxT(">") << author << wxT("</h2>\n\n");
            if (!contributors.IsEmpty())
                textStream << wxT("<h3 ") << titleStyle << wxT(">") << GetStringFromTable(wxT("Contributions by")) << wxT(" ") << contributors << wxT("</h3>\n\n");

            if (!publisher.IsEmpty())
                textStream << wxT("<h3 ") << titleStyle << wxT(">") << GetStringFromTable(wxT("Published by")) << wxT(" ") << publisher << wxT("</h3>\n\n");
            if (!date.IsEmpty())
                textStream << wxT("<h3 ") << titleStyle << wxT(">") << date << wxT("</h3>\n\n");

            textStream << wxT("</body>\n</html>\n");
        }

        if (m_relativeZipFiles.Index(titlePageFileRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(titlePageFileRelative);
            m_absoluteZipFiles.Add(titlePageFileAbsolute);
        }
    }

    return true;
}

#define ebUSE_CLASSES 1

// No, less precise, and not required.
#define ebUSE_RELATIVE_VALUES_FOR_FIXED_LAYOUT 0

// Create cover image
bool ebEpubGenerator::CreateCoverPageFile()
{
    if (CanGenerateCoverPage())
    {
        int fixedLayoutPageCount = 0;
        int reflowablePageCount = 0;
        size_t i;
        for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
        {
            if (m_locations.m_htmlFiles[i].m_fixedLayout)
                fixedLayoutPageCount ++;
            else
                reflowablePageCount ++;
        }

        wxString coverImageFileRelative;
        if (!m_locations.m_contentSubfolder.IsEmpty())
            coverImageFileRelative << m_locations.m_contentSubfolder << wxT("/");
        coverImageFileRelative << ebMakeRelative(m_locations.m_coverImageFile, m_locations.m_projectFolder);
        wxString coverImageFileURL = ebMakeRelative(m_locations.m_coverImageFile, m_locations.m_projectFolder);
        wxString coverImageFileAbsolute = AppendPaths(m_locations.m_workingFolder, coverImageFileRelative);

#ifdef __WXMSW__
        coverImageFileRelative.Replace(wxT("\\"), wxT("/"));
        coverImageFileURL.Replace(wxT("\\"), wxT("/"));
        coverImageFileAbsolute.Replace(wxT("/"), wxT("\\"));
#endif

        wxString altText(wxT("cover"));
        if (!m_options.m_coverAltText.IsEmpty())
        {
            altText = m_options.m_coverAltText;
            const wxChar lineBreakChar = (wxChar) 29;
            wxString toReplace = lineBreakChar;
            altText.Replace(toReplace, wxT(" "));
            DataUtilities::ConvertTextToHTML(altText); // deals with quotation marks
        }

        if (!CopyFileWithDirCreation(m_locations.m_coverImageFile, coverImageFileAbsolute))
        {
            Log(wxString::Format(_("Could not copy cover image file %s to %s."), m_locations.m_coverImageFile.c_str(), coverImageFileAbsolute.c_str()));
            return false;
        }

        ebGeneratedContentInfo contentInfo(m_options);

        wxString coverPageFileRelative;
        if (!m_locations.m_contentSubfolder.IsEmpty())
            coverPageFileRelative << m_locations.m_contentSubfolder << wxT("/");
        coverPageFileRelative << ebMakeRelative(contentInfo.m_coverPageFilename, m_locations.m_projectFolder);
        wxString coverPageFileAbsolute = AppendPaths(m_locations.m_workingFolder, coverPageFileRelative);
        wxString coverPageTitle = GetStringFromTable(contentInfo.m_coverPageTitle); // Or the book title?

        {
            if (!wxDirExists(wxPathOnly(coverPageFileAbsolute)))
                FileUtilities::MkDirRecursively(wxPathOnly(coverPageFileAbsolute));

            wxFileOutputStream stream(coverPageFileAbsolute);
            wxTextOutputStream textStream(stream, wxEOL_NATIVE, wxConvUTF8);

            if (!m_options.m_coverHTML.IsEmpty())
                textStream << m_options.m_coverHTML;
            else
            {
                int flags = 0;
                if (m_options.m_useRTL)
                    flags |= ebHTML_CONVERSION_RTL;

                wxString extraCSS = wxT("@page { margin: 0; padding: 0; }\n");
                wxString body;

                wxString epubType;
                if (m_options.GetMajorEpubVersion() > 2)
                {
                    epubType = wxT(" epub:type=\"cover\"");
                    //epubType << ARIARoleAttributeForEpubType(wxT("cover")); // Actually, currently no role equivalent

                    //if (altText.IsEmpty())
                    //    epubType << wxT(" role=\"presentation\");
                }

                wxString bgColour;
                if (!m_options.m_coverBackgroundColour.IsEmpty())
                {
                    wxString colName = m_options.m_coverBackgroundColour;
                    if (colName.Length() == 6)
                        colName = wxT("#") + colName;
                    wxColour colour(colName);
                    if (colour.IsOk())
                        bgColour = wxString::Format(wxT(" background-color: rgb(%d,%d,%d);"), (int) colour.Red(), (int) colour.Green(), (int) colour.Blue());
                }

                wxString startTag(wxT("<p"));
                wxString endTag(wxT("</p>"));
                wxString pTagClass(wxT("p"));
                //if (GetOptions().m_useDiv)
                {
                    startTag = wxT("<div");
                    endTag = wxT("</div>");
                    pTagClass = wxT("div");
                }

                wxString viewportContent;

#if 0
                if (GetOptions().m_writeImageAsBackground && GetOptions().m_fixedLayout)
                {
                    // Needs special treatment for fixed layout KF8 books
                    wxString bodyStyle = wxT("background-image: url(\"");
                    bodyStyle += coverImageFileURL;
                    bodyStyle += wxT("\");");

                    if (!bgColour.IsEmpty())
                    {
                        bodyStyle += bgColour;
                        bodyStyle += wxT(";");
                    }

                    body << wxT("<body");
                    body << epubType;
#if ebUSE_CLASSES
                    extraCSS << wxT("body { ") << bodyStyle << wxT(" }\n");
#else
                    body << wxT(" style=\"") << bodyStyle << wxT("\"");
#endif

                    body << wxT(">\n");

                    // Do we need an empty div?
                    body << wxT("<div></div>\n");
                }
                else
#endif
                {
                    // If there are mostly fixed layout pages, then also generate fixed layout cover.
                    if (GetOptions().m_fixedLayout && (!m_options.m_fixedAndReflowableLayout || (fixedLayoutPageCount > reflowablePageCount)))
                    {
                        wxSize pageSize;
                        pageSize.x = wxAtoi(GetOptions().m_fixedWidth);
                        pageSize.y = wxAtoi(GetOptions().m_fixedHeight);

                        if (GetOptions().m_coverSize != wxDefaultSize)
                        {
                            // Viewport must be the size of the cover image, otherwise it doesn't
                            // size correctly.
                            viewportContent = wxString::Format(wxT("width=%d,height=%d"), GetOptions().m_coverSize.x, GetOptions().m_coverSize.y);
                            pageSize = GetOptions().m_coverSize;
                        }

                        body << wxT("<body");
                        // Trouble is that it won't satisfy both Epubcheck AND Ace for DAISY
                        // as Ace complains about a lack of a role, and then Epubcheck complains about the role.
                        //body << epubType;
#if ebUSE_CLASSES
#if 1
                        // 2018-11-02: add body width and height
                        extraCSS << wxT("body { margin: 0; padding: 0; width: ") << pageSize.x << wxT("px; height: ");
                        //extraCSS << pageSize.y << wxT("px; oeb-column-number: 1;") << bgColour << wxT(" }\n");
                        // Removing obsolete oeb-column-number
                        extraCSS << pageSize.y << wxT("px; column-count: 1;") << bgColour << wxT(" }\n");
#else                    
                        extraCSS << wxT("body { margin: 0; padding: 0; oeb-column-number: 1;") << bgColour << wxT(" }\n");
#endif
#else
                        body << wxT(" style=\"margin: 0; padding: 0; oeb-column-number: 1;");
                        body << bgColour << wxT(" \"");
#endif
                        body << wxT(">\n");

                        wxString pageWidthStr, pageHeightStr;
#if ebUSE_RELATIVE_VALUES_FOR_FIXED_LAYOUT
                        pageWidthStr = wxT("100%");
                        pageHeightStr = wxT("100%");
#else
                        pageWidthStr = wxString::Format(wxT("%dpx"), (int) pageSize.x);
                        pageHeightStr = wxString::Format(wxT("%dpx"), (int) pageSize.y);
#endif

#if ebUSE_CLASSES
                        extraCSS << wxString::Format(wxT("div.PageBox { position: relative; width: %s; height: %s; margin: 0; padding: 0; }\n"),
                            pageWidthStr.c_str(), pageHeightStr.c_str());
                        body << wxT("<div class=\"PageBox\">\n");
#else
                        body << wxString::Format(wxT("<div style=\"position: relative; width: %s; height: %s;\">\n"),
                            pageWidthStr.c_str(), pageHeightStr.c_str());
#endif

                        body << wxT("<!-- Background image -->\n");
#if ebUSE_CLASSES
                        extraCSS << wxT("div.PageBackground { position: absolute; width: 100%; height: 100%; margin: 0; padding: 0; }\n");
                        // 2024-11-05: ADE doesn't like width and height both being specified.
                        // So only using height. BUT only use this if the above doesn't work. TEST
                        // extraCSS << wxT("div.PageBackground { position: absolute; height: 100%; margin: 0; padding: 0; }\n");
                        body << wxT("<div id=\"pagebackground\" class=\"PageBackground\">\n");
#else
                        body << wxT("<div id=\"pagebackground\" style=\"position: absolute; width: 100%; height: 100%; margin: 0; padding: 0;\">\n");
#endif

                        if (GetOptions().m_writeImageAsBackground)
                        {
                            wxString backgroundStyle = wxString::Format(wxT("background-image: url('%s'); background-repeat: no-repeat; background-size: 100%% auto; width: %dpx; height: %dpx; top: 0px; left: 0px; z-index: -1; margin: 0; padding: 0;"), coverImageFileURL.c_str(), (int) pageSize.x, (int) pageSize.y);
                            body << wxT("    <div id=\"") << coverImageFileURL << wxT("\"");
#if ebUSE_CLASSES
                            extraCSS << wxT("div.BackgroundImage { ") << backgroundStyle << wxT(" }\n");
                            body << wxT(" class=\"BackgroundImage\"");
#else
                            body << wxT(" style=\"") << backgroundStyle << wxT("\"");
#endif
                            body << wxT(">\n");
                            body << wxT("    </div>\n");
                        }
                        else
                        {
                            wxString backgroundStyle = wxString::Format(wxT("width: %s; height: %s; margin: 0; padding: 0;"), pageWidthStr.c_str(), pageHeightStr.c_str());
                            body << wxT("    <img src=\"") << coverImageFileURL << wxT("\" alt=\"") << altText << wxT("\"");

#if ebUSE_CLASSES
                            extraCSS << wxT("div.BackgroundImage { ") << backgroundStyle << wxT(" }\n");
                            body << wxT(" class=\"BackgroundImage\"");
#else
                            body << wxT(" style=\"") << backgroundStyle << wxT("\"");
#endif
                            body << wxT("/>");
                        }

                        body << wxT("\n</div>\n</div>\n");
                    }
                    else
                    {
                        body << wxT("<body");
                        // Trouble is that it won't satisfy both Epubcheck AND Ace for DAISY
                        // as Ace complains about a lack of a role, and then Epubcheck complains about the role.
                        // body << epubType;
#if ebUSE_CLASSES
                        //extraCSS << wxT("body { margin: 0; padding: 0; oeb-column-number: 1;") << bgColour << wxT(" }\n");
                        // Removing obsolete oeb-column-number
                        extraCSS << wxT("body { margin: 0; padding: 0; column-count: 1;") << bgColour << wxT(" }\n");
#else
                        body << wxT(" style=\"margin: 0; padding: 0; oeb-column-number: 1;");
                        body << bgColour << wxT("\"");
#endif
                        body << wxT(">\n");

                        if (!m_options.m_coverHeader.IsEmpty())
                            body << m_options.m_coverHeader << wxT("\n");

                        body << startTag;

                        // 2024-11-05: ADE doesn'tlike width and height both being specified.
                        // So only using height.
                        //wxString containerStyle(wxT("width: 100%; height: 100%; margin: 0; padding: 0; text-align: center;"));
                        wxString containerStyle(wxT("height: 100%; margin: 0; padding: 0; text-align: center;"));

#if ebUSE_CLASSES
                        extraCSS << pTagClass << wxT(".ImageContainer { ") << containerStyle << wxT(" }\n");
                        body << wxT(" class=\"ImageContainer\"");
#else
                        body << wxT(" style=\"") << containerStyle << wxT("\"");
#endif

                        //if (m_options.m_useRTL)
                        //    textStream << wxT(" dir=\"rtl\"");

                        body << wxT(">\n");

                        body << wxT("<img alt=\"") << altText << wxT("\"");

                        body << wxT(" id=\"CoverImage\" src=\"") << coverImageFileURL << wxT("\"");
                        if (!m_options.m_coverImageStyle.IsEmpty())
                        {
#if ebUSE_CLASSES
                            extraCSS << wxT("img.CoverImage { ") << m_options.m_coverImageStyle << wxT(" }\n");
                            body << wxT(" class=\"CoverImage\"");
#else
                            body << wxT(" style=\"") << m_options.m_coverImageStyle << wxT("\"");
#endif
                        }
                        else if (m_options.m_expandCoverImage)
                        {
#if 1
                            // Percentage not allowed in height according to recent EpubCheck
                            //body << wxT(" height=\"100%\"");

                            // Trying for better Nook compatibility
                            // Note that Azardi required max-width and max-height in the img tag or it doesn't
                            // scale properly at all.
                            // max-width: 100%; max-height: 100%;
                            // 2014-02-09: trying without fixing height to 100%, since it causes distortion in Readium.
                            // No, that's useless for Kindle and ADE, either too large or too small.
                            //body << wxT(" style=\"max-width: 100%; max-height: 100%; padding: 0; margin: 0;\"");

                            // 2024-11-06: use aspect ratio to determine whether to specify width or height
                            int imageWidth = 0, imageHeight = 0;
                            
                            {
                                wxLogNull logNull;
                                wxImage image;
                                wxBitmapType imageType = (wxBitmapType) wxImageBlock::DetermineImageType(coverImageFileAbsolute);
                                if (image.LoadFile(coverImageFileAbsolute, imageType))
                                {
                                    imageWidth = image.GetWidth();
                                    imageHeight = image.GetHeight();
                                }
                            }

                            wxString dimensionSpec;
                            if (imageWidth > imageHeight)
                                dimensionSpec = wxT("width: 100%;");
                            else
                                dimensionSpec = wxT("height: 100%;");

                            wxString coverImageStyle(dimensionSpec);
                            coverImageStyle << wxT(" max-width: 100%; max-height: 100%; padding: 0; margin: 0;");
#if ebUSE_CLASSES
                            extraCSS << wxT("img.CoverImage { ") << coverImageStyle << wxT(" }\n");
                            body << wxT(" class=\"CoverImage\"");
#else
                            body << wxT(" style=\"") << coverImageStyle << wxT("\"");
#endif

                            //body << wxT(" height=\"96%\""); // to leave some space around edge BUT gives nasty margin on ADE preview
#else
                            // For Adobe Digital Editions: see http://blogs.adobe.com/digitaleditions/2009/03/working_with_the_cover.html
                            //body << wxT(" style=\"max-width: 100%; padding: 0; margin: 0;\"");
#endif
                        }
                        else
                        {
                            // 2014-02-09: now make it only differentiated from the above by 'width/height:100%'
                            wxString coverImageStyle(wxT("max-width: 100%; max-height: 100%; padding: 0; margin: 0;"));
#if ebUSE_CLASSES
                            extraCSS << wxT("img.CoverImage { ") << coverImageStyle << wxT(" }\n");
                            body << wxT(" class=\"CoverImage\"");
#else
                            body << wxT(" style=\"") << coverImageStyle << wxT("\"");
#endif
                        }

                        body << wxT(" />");

                        body << wxT("\n") << endTag << wxT("\n");

                        if (!m_options.m_coverFooter.IsEmpty())
                            body << m_options.m_coverFooter << wxT("\n");
                    }
                }

                body << wxT("</body>\n");

                WriteHTMLHead(textStream, coverPageTitle, m_locations.m_cssFile, flags, & m_options, & extraCSS, & viewportContent);

                textStream << body << wxT("</html>\n");
            }
        }

        if (m_relativeZipFiles.Index(coverImageFileRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(coverImageFileRelative);
            m_absoluteZipFiles.Add(coverImageFileAbsolute);
        }

        if (m_relativeZipFiles.Index(coverPageFileRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(coverPageFileRelative);
            m_absoluteZipFiles.Add(coverPageFileAbsolute);
        }
    }

    return true;
}

// Create CSS
bool ebEpubGenerator::CreateCSSFile()
{
    if (!m_locations.m_cssFile.IsEmpty())
    {
        wxString cssFileRelative;
        if (!m_locations.m_contentSubfolder.IsEmpty())
            cssFileRelative << m_locations.m_contentSubfolder << wxT("/");
        cssFileRelative << ebMakeRelative(m_locations.m_cssFile, m_locations.m_projectFolder);
        wxString cssFileAbsolute = AppendPaths(m_locations.m_workingFolder, cssFileRelative);

        if (m_options.m_generateCSS)
        {
            if (!wxDirExists(wxPathOnly(cssFileAbsolute)))
                FileUtilities::MkDirRecursively(wxPathOnly(cssFileAbsolute));

            wxFileOutputStream stream(m_locations.m_cssFile);
            if (stream.Ok())
            {
                wxTextOutputStream textStream(stream, wxEOL_NATIVE, wxConvUTF8);

                wxString rtl;
                if (m_options.m_useRTL)
                    rtl = wxT("direction:RTL; ");

                textStream << wxT(".center { text-align: center;  text-indent: 0em; }\n");
                textStream << wxT(".right { text-align: right; }\n");
                textStream << wxT(".caption { font-weight: bold; }\n");
                textStream << wxT(".noindent { text-indent: 0em; }\n");
                textStream << wxT(".smallcaps { font-variant: small-caps; }\n");
                textStream << wxT(".small { font-size: small; }\n");
                textStream << wxT(".large { font-size: large; }\n");
                textStream << wxT(".note { font-size: small; text-indent: 0em; }\n");

                textStream << wxT(".chapter_heading { text-align: center; text-indent: 0em; margin-top: 20pt; margin-bottom: 20pt; }\n");
                textStream << wxT(".toc_heading { text-align: center; margin-top: 20pt; margin-bottom: 20pt; }\n");

                int margin = m_options.m_paragraphSpacing/2;
                textStream << wxT(".p_normal { ") << rtl << wxT("text-indent: ") << m_options.m_firstLineIndent << wxT("mm; margin-top: ") << margin << wxT("pt; margin-bottom: ") << margin << wxT("pt;}\n");
                textStream << wxT(".p_first { ") << rtl << wxT("text-indent: 0mm; margin-top: ") << margin << wxT("pt; margin-bottom: ") << margin << wxT("pt;}\n");
                textStream << wxT(".p_toc { ") << rtl << wxT("text-indent: 10mm; margin-top: 10pt; margin-bottom: 10pt;}\n");
            }
        }
        if (wxFileExists(m_locations.m_cssFile))
        {
            if (!CopyFileWithDirCreation(m_locations.m_cssFile, cssFileAbsolute))
            {
                Log(wxString::Format(_("Could not copy CSS file %s to %s."), m_locations.m_cssFile.c_str(), cssFileAbsolute.c_str()));
                return false;
            }
        }

        if (m_relativeZipFiles.Index(cssFileRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(cssFileRelative);
            m_absoluteZipFiles.Add(cssFileAbsolute);
        }
    }

    return true;
}

// Create com.apple.ibooks.display-options.xml file
bool ebEpubGenerator::CreateIbooksDisplayOptionsFile()
{
    if (m_options.m_iBooksGenerateDisplayOptions)
    {
        wxString displayOptionsFileName = wxT("com.apple.ibooks.display-options.xml");

        wxString displayOptionsFileRelative = wxString(wxT("META-INF/")) + displayOptionsFileName;
        wxString displayOptionsFileAbsolute = AppendPaths(m_locations.m_workingFolder, displayOptionsFileRelative);

        wxFileOutputStream stream(displayOptionsFileAbsolute);
        if (stream.Ok())
        {
            {
                wxCSConv conv(m_options.m_exportEncoding);
                wxTextOutputStream textStream(stream, wxEOL_NATIVE, conv);
                
                textStream << wxT("<?xml version=\"1.0\" encoding=\"") << m_options.m_exportEncoding << wxT("\"?>\n");
                textStream << wxT("<display_options>\n");
                textStream << wxT("    <platform name=\"*\">\n");

                textStream << wxT("      <option name=\"specified-fonts\">");
                if (m_options.m_iBooksSpecifiedFonts)
                    textStream << wxT("true");
                else
                    textStream << wxT("false");
                textStream << wxT("</option>\n");

                if (m_options.m_fixedLayout)
                    textStream << wxT("      <option name=\"fixed-layout\">true</option>\n");

                if (!m_options.m_orientationLock.IsEmpty() && (m_options.m_orientationLock.Lower() == wxT("portrait") || m_options.m_orientationLock.Lower() == wxT("landscape")))
                {
                    wxString value;
                    if (m_options.m_orientationLock.Lower() == wxT("portrait"))
                        value = wxT("portrait-only");
                    else if (m_options.m_orientationLock.Lower() == wxT("landscape"))
                        value = wxT("landscape-only");
                    textStream << wxT("      <option name=\"orientation-lock\">") << value << wxT("</option>\n");
                }

                if (m_options.m_openToSpread)
                {
                    textStream << wxT("      <option name=\"open-to-spread\">true</option>\n");
                }
                
                textStream << wxT("    </platform>\n");
                textStream << wxT("</display_options>\n");
            }

            m_relativeZipFiles.Add(displayOptionsFileRelative);
            m_absoluteZipFiles.Add(displayOptionsFileAbsolute);
        }
        else
            return false;
    }
    return true;
}

// Create (in fact just copy) content HTML files
bool ebEpubGenerator::CreateHtmlFiles(bool noCopy)
{
    // wxString otherExtensions(wxT(";xpgt;txt;"));
    size_t i;
    for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
    {
        const ebHtmlFile& htmlFile = m_locations.m_htmlFiles[i];
        wxString ext(FileUtilities::GetExtension(htmlFile.m_fileLocation).Lower());

        if (!htmlFile.m_fileLocation.IsEmpty())
        {
            wxString htmlFilenameSourceAbsolute, htmlFilenameOnly;
            if (htmlFile.IsHtmlFile() || htmlFile.IsTextFile())
            {
                htmlFilenameSourceAbsolute = htmlFile.GetAbsoluteHtmlFile(m_locations, m_options);
                htmlFilenameOnly = htmlFile.GetRelativeHtmlFile(m_locations, m_options);
            }
            else
            {
                htmlFilenameSourceAbsolute = htmlFile.GetAbsoluteFile(m_locations);
                if (FileUtilities::IsAbsolutePath(htmlFile.m_fileLocation))
                    htmlFilenameOnly = wxFileNameFromPath(htmlFile.m_fileLocation);
                else
                    htmlFilenameOnly = htmlFile.GetRelativeFile(m_locations);
            }

            wxString htmlFilenameRelative;
            if (!m_locations.m_contentSubfolder.IsEmpty())
                htmlFilenameRelative << m_locations.m_contentSubfolder << wxT("/");
            htmlFilenameRelative << htmlFilenameOnly;
            wxString htmlFilenameDestinationAbsolute(AppendPaths(m_locations.m_workingFolder, htmlFilenameRelative));

            if (!noCopy && (htmlFilenameSourceAbsolute != htmlFilenameDestinationAbsolute && wxFileExists(htmlFilenameSourceAbsolute)))
            {
                if (!CopyFileWithDirCreation(htmlFilenameSourceAbsolute, htmlFilenameDestinationAbsolute))
                {
                    Log(wxString::Format(_("Could not copy %s to %s."), htmlFilenameSourceAbsolute.c_str(), htmlFilenameDestinationAbsolute.c_str()));
                    return false;
                }
            }

            if (m_relativeZipFiles.Index(htmlFilenameRelative) == wxNOT_FOUND && wxFileExists(htmlFilenameDestinationAbsolute))
            {
                m_relativeZipFiles.Add(htmlFilenameRelative);
                m_absoluteZipFiles.Add(htmlFilenameDestinationAbsolute);
            }
        }
    }
    return true;
}

// Create epub file
bool ebEpubGenerator::CreateEpubFile()
{
    if (!m_options.m_generateEpub && !m_options.m_generateEpubForMobiPocket)
        return true;

    wxString destinationFile = m_locations.m_destinationFile;
    if (!m_options.m_generateEpub && m_options.m_generateEpubForMobiPocket)
        destinationFile = GetEpubForMobipocketFilename();

    if (CreateZipArchive(destinationFile, m_absoluteZipFiles, m_relativeZipFiles, m_options.m_compressionLevel))
    {
        wxString dateStr(wxDateTime::Now().Format());
        Log(wxString::Format(_("Epub compilation successful at %s."), dateStr.c_str()));
        Log(wxString::Format(_("Created %s."), destinationFile.c_str()));

        return true;
    }
    else
    {
        Log(_("Could not create epub zip file."));
        return false;
    }
}

// Create MobiPocket file
bool ebEpubGenerator::CreateMobiPocketFile()
{
    if (!m_options.m_generateMobiPocket)
        return true;

#ifdef __arm__
    // Fail silently if we can't do conversion because Kindlegen doesn't exist on this platform.
    // At least we can still create the Epub file.
    if (!m_options.m_useCalibreConvert)
        return true;
#endif

    if (m_mobigenCommand.IsEmpty() && !m_options.m_useCalibreConvert)
    {
        Log(_("The kindlegen command was empty. MobiPocket file not generated."));
        return false;
    }

    if (m_calibreConvertCommand.IsEmpty() && m_options.m_useCalibreConvert)
    {
        Log(_("The Calibre ebook-convert command was empty. MobiPocket file not generated."));
        return false;
    }

    wxString mobiGenCmd = ebEpubGenerator::MakeExecutableCommand(m_mobigenCommand);
    wxString calibreCmd = ebEpubGenerator::MakeExecutableCommand(m_calibreConvertCommand);

    if (!m_options.m_kindlegenLocale.IsEmpty())
    {
        mobiGenCmd += wxT(" -locale ");
        mobiGenCmd += m_options.m_kindlegenLocale;
    }

    wxString contentFileRelative;
    if (!m_locations.m_contentSubfolder.IsEmpty())
        contentFileRelative << m_locations.m_contentSubfolder << wxT("/");
    contentFileRelative << GetFileLocations().m_opfFile;
    wxString contentFileAbsolute = AppendPaths(m_locations.m_workingFolder, contentFileRelative);

    wxString mobiFileAbsolute = contentFileAbsolute;
    FileUtilities::EnsureExtension(mobiFileAbsolute, wxT("mobi"));

    wxString finalMobiFileAbsolute = m_locations.m_destinationFile;
    FileUtilities::EnsureExtension(finalMobiFileAbsolute, wxT("mobi"));

    wxString epubFilename = GetEpubForMobipocketFilename();
    //if (!m_options.m_generateEpub && m_options.m_generateEpubForMobiPocket)
    //    destinationFile = GetEpubForMobipocketFilename();

    bool movedExistingFile = false;
    wxString backupFile;
    if (wxFileExists(finalMobiFileAbsolute))
    {
        backupFile = finalMobiFileAbsolute + wxT(".bak");
        wxLogNull logNull;
        if (wxRenameFile(finalMobiFileAbsolute, backupFile))
            movedExistingFile = true;
    }

    wxString cmdToReport;
    wxString cmd;
    if (!m_options.m_useCalibreConvert)
    {
        cmd = mobiGenCmd + wxT(" \"") + contentFileAbsolute + wxT("\"");
        cmdToReport = m_mobigenCommand;
    }
    else
    {
        // If the Epub is available, use that, because Calibre can omit the cover if
        // using just the OPF as the input filename, for some reason.
        if (!epubFilename.IsEmpty())
            contentFileAbsolute = epubFilename;

        cmd = calibreCmd + wxT(" \"") + contentFileAbsolute + wxT("\" \"") + finalMobiFileAbsolute + wxT("\"");
        cmdToReport = m_calibreConvertCommand;
    }
    wxArrayString output, errors;
    // Perhaps we do need to show an error. However,
    // the problem is that it can fail for a content error, not just a failure to launch the command.
    wxLogNull logNull;
    wxBusyCursor busy;

    // Kindle can fail if the working directory is not writeable
#ifdef __UNIX__
    wxSetWorkingDirectory(wxT("/tmp"));
#endif

    Log(wxString(_("Running ")) + cmd, ebEPUB_OUTPUT_VERBOSE);

    int ret = wxExecute(cmd, output, errors);
    bool success = ret != -1;

    if (!success)
    {
        if (movedExistingFile)
        {
            wxLogNull logNull;
            wxRenameFile(backupFile, finalMobiFileAbsolute);
        }

        m_errorCode = GenerationError_MobiCreationFailed;
        Log(wxString::Format(_("Could not run %s. Please check your Kindlegen settings."), cmdToReport.c_str()));
        return false;
    }

    wxArrayString allOutput = output;
    DataUtilities::AppendArray(allOutput, errors);
    size_t i;
    for (i = 0; i < allOutput.GetCount(); i++)
    {
        wxString str(allOutput[i]);
        if (!str.IsEmpty())
        {
#ifdef __WXMSW__
            // Correct lack of UTF8 conversion in wxExecute; only seems to be
            // needed on Windows.
            str = FileUtilities::TryConvertFromUTF8(str);
#endif
            if (str.Find(wxT("Warning(")) != wxNOT_FOUND)
                Log(str, ebEPUB_OUTPUT_ERRORS_AND_WARNINGS);
            else if (str.Find(wxT("Error(")) != wxNOT_FOUND)
                Log(str, ebEPUB_OUTPUT_ERRORS_ONLY);
            else
                Log(str, ebEPUB_OUTPUT_VERBOSE);
            LogVerbose(str);
        }
    }

    if (success && !m_options.m_useCalibreConvert)
    {
         if (wxFileExists(mobiFileAbsolute))
         {
             if (!wxCopyFile(mobiFileAbsolute, finalMobiFileAbsolute))
                 success = false;
             wxRemoveFile(mobiFileAbsolute);
         }
         else
             success = false;
         if (!success)
             Log(wxString(_("There may be a problem with your destination file name")) + wxT(" ") + finalMobiFileAbsolute);
    }
    else if (success && m_options.m_useCalibreConvert)
    {
        success = wxFileExists(finalMobiFileAbsolute);
    }

    if (movedExistingFile)
    {
        if (!success && !wxFileExists(finalMobiFileAbsolute))
        {
            wxLogNull logNull;
            wxRenameFile(backupFile, finalMobiFileAbsolute);
        }
        else
        {
            wxLogNull logNull;
            wxRemoveFile(backupFile);
        }
    }

    if (success)
    {
        wxString dateStr(wxDateTime::Now().Format());
#if 1
        Log(wxString::Format(_("Kindle compilation successful at %s."), dateStr.c_str()));
#else
        Log(wxString::Format(_("MobiPocket compilation successful at %s."), dateStr.c_str()));
#endif
        Log(wxString::Format(_("Created %s."), finalMobiFileAbsolute.c_str()));
    }
    else
    {
        m_errorCode = GenerationError_MobiCreationFailed;

#if 1
        Log(_("Sorry, could not create Kindle file."));
#else
        Log(_("Sorry, could not create MobiPocket file."));
#endif
        if (!wxFileExists(cmdToReport))
        {
            Log(wxString::Format(_("In particular, the command %s does not exist."), cmdToReport.c_str()));
        }
        return false;
    }

    return success;
}

// Get the location to place content HTML files etc. in
wxString ebEpubGenerator::GetContentFolder() const
{
    wxString contentFolder;
    if (!m_locations.m_contentSubfolder.IsEmpty())
        contentFolder = AppendPaths(m_locations.m_workingFolder, m_locations.m_contentSubfolder);
    else
        contentFolder = m_locations.m_workingFolder;
    return contentFolder;
}

// Get the cover page filename (without the path)
wxString ebEpubGenerator::GetCoverPageFilename() const
{
    ebGeneratedContentInfo generatedInfo(m_options);
    return generatedInfo.m_coverPageFilename;
}

// Append paths
wxString ebEpubGenerator::AppendPaths(const wxString& path1, const wxString& path2) const
{
    return FileUtilities::AppendPaths(path1, path2);
}

// Can we generate a cover page?
bool ebEpubGenerator::CanGenerateCoverPage() const
{
    return (m_options.m_generateCoverPage && !m_locations.m_coverImageFile.IsEmpty() && wxFileExists(m_locations.m_coverImageFile));
}

// Create a zip file from actual filenames and corresponding archive names.
bool ebEpubGenerator::CreateZipArchive(const wxString& zipArchiveName, const wxArrayString& filenames, const wxArrayString& archiveNames, int compressionLevel)
{
    // Now copy the files into the archive
    if (wxFileExists(zipArchiveName))
        wxRemoveFile(zipArchiveName);

    wxFFileOutputStream outputStr(zipArchiveName);
    if (!outputStr.Ok())
        return false;

    wxZipOutputStream zipStream(outputStr, compressionLevel, wxConvUTF8);

    bool success = true;

    size_t i;
    for (i = 0; i < filenames.GetCount(); i++)
    {
        wxString filename = filenames[i];
        wxString archiveName = archiveNames[i];

        if (wxFileExists(filename))
        {
            wxZipEntry* zipEntry = new wxZipEntry(archiveName);
            if (archiveName == wxT("mimetype"))
                zipEntry->SetMethod(wxZIP_METHOD_STORE);
            else
                zipEntry->SetMethod(wxZIP_METHOD_DEFLATE);

            zipStream.PutNextEntry(zipEntry);

            if (!FileUtilities::CopyFileToStream(zipStream, filename))
            {
                success = false;
                Log(wxString::Format(_("Could not add %s to epub archive."), filename.c_str()));
            }
        }
    }

    zipStream.Close();
    return success;
}

// Save all text files as HTML
bool ebEpubGenerator::ConvertTextFilesToHTML(int flags, wxMBConv& conv)
{
    bool success = true;
    size_t i;

    wxString fullCSSFile = m_locations.m_cssFile;
    if (!FileUtilities::IsAbsolutePath(fullCSSFile))
        fullCSSFile = FileUtilities::AppendPaths(m_locations.m_projectFolder, fullCSSFile);

    for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
    {
        ebHtmlFile htmlFile(m_locations.m_htmlFiles[i]);
        if (htmlFile.IsValidFile() && htmlFile.IsTextFile())
        {
            wxString textFilename = htmlFile.GetAbsoluteFile(m_locations);
            wxString relativeTextFilename = htmlFile.GetRelativeFile(m_locations);
            wxString htmlFilename = htmlFile.GetAbsoluteHtmlFile(m_locations, m_options);

            wxString relativeCSSFile = ebMakeRelative(fullCSSFile, wxPathOnly(htmlFilename));

            if (GetProgressDialog())
            {
                bool skip = false;
                if (!GetProgressDialog()->Update(m_currentProgressStep, wxString(_("Converting")) + wxT(" ") + relativeTextFilename + wxT("..."), & skip))
                    return false;

                m_currentProgressStep ++;

                if (skip)
                    return false;
            }

            wxString title = htmlFile.m_tocTitle;
            ebConvertTextToHTML(title);

            if (m_options.m_useRTL)
                flags |= ebHTML_CONVERSION_RTL;

            if (!ConvertFromTextToHTML(textFilename, htmlFilename, title, relativeCSSFile, m_options, flags, conv))
            {
                Log(wxString::Format(_("Could not convert %s to HTML. This is probably an encoding problem."), textFilename.c_str()));
                success = false;
            }
        }
    }

    return success;
}

// Get the number of files to be converted
int ebEpubGenerator::GetNumberOfTextFilesToBeConverted() const
{
    int count = 0;
    size_t i;
    for (i = 0; i < m_locations.m_htmlFiles.GetCount(); i++)
    {
        const ebHtmlFile& htmlFile = m_locations.m_htmlFiles[i];
        if (htmlFile.IsValidFile() && htmlFile.IsTextFile())
        {
            count ++;
        }
    }
    return count;
}

// Find the HTML file for the given guide type
ebHtmlFile* ebEpubGenerator::GetFileForGuideType(ebFileLocations& locations, const wxString& guideType)
{
    size_t i;
    for (i = 0; i < locations.m_htmlFiles.GetCount(); i++)
    {
        ebHtmlFile& htmlFile = locations.m_htmlFiles[i];
        if (htmlFile.m_guideType == guideType)
        {
            return & htmlFile;
        }
    }
    return NULL;
}


// Write HTML head
bool ebEpubGenerator::WriteHTMLHead(wxTextOutputStream& textStream, const wxString& title, const wxString& cssFilename, int flags, ebEpubOptions* options, wxString* extraCSS, wxString* viewportContent)
{
    wxString encoding(wxT("UTF-8"));
    if (options)
        encoding = options->m_exportEncoding;

    if (!options || options->m_outputXMLDirective)
    {
        textStream << wxT("<?xml version=\"1.0\" encoding=\"") << encoding << wxT("\" ?>\n");
        if (!options || options->GetMajorEpubVersion() < 3)
        {
            textStream << wxT("<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.1//EN\" \"http://www.w3.org/TR/xhtml11/DTD/xhtml11.dtd\">\n");
        }
        else if (options && options->GetMajorEpubVersion() > 2)
        {
            textStream << wxT("<!DOCTYPE html>\n");
        }
    }
    textStream << wxT("<html ");
    if (options)
    {
        if (options->GetMajorEpubVersion() >= 3)
        {
            // If the default, use the correct one instead
            if (options->m_namespace == wxT("xmlns=\"http://www.w3.org/1999/xhtml\""))
                textStream << wxT("xmlns=\"http://www.w3.org/1999/xhtml\" xmlns:epub=\"http://www.idpf.org/2007/ops\"");
            else
                textStream << options->m_namespace;
        }
        else
            textStream << options->m_namespace;
    }
    else
        textStream << wxT("xmlns=\"http://www.w3.org/1999/xhtml\"");

    if (flags & ebHTML_CONVERSION_RTL)
        textStream << wxT(" dir=\"rtl\"");
    if (options && !options->m_xmlLanguage.IsEmpty())
    {
        textStream << wxT(" xml:lang=\"") << options->m_xmlLanguage << wxT("\"");
        // Fails Epubcheck
        //textStream << wxT(" lang=\"") << options->m_xmlLanguage << wxT("\"");
    }

    textStream << wxT(">\n");
    textStream << wxT("<head>\n");
    if (options && (options->m_htmlVersion >= 0 && options->m_htmlVersion < 3))
    {
        textStream << wxT("<meta http-equiv=\"Content-Type\" content=\"text/html; charset=") << encoding << wxT("\" />\n");
    }
    else if (!options || options->GetMajorEpubVersion() < 3)
    {
        textStream << wxT("<meta http-equiv=\"Content-Type\" content=\"application/xhtml+xml; charset=") << encoding << wxT("\" />\n");
    }
    else if (options && options->GetMajorEpubVersion() > 2)
    {
        textStream << wxT("<meta charset=\"") << encoding << wxT("\" />\n");
    }

    // If we are mixing reflowable and fixed layout, the likelihood is that we don't want
    // generated HTML to be fixed layout. So don't output a viewport in that case.
    if (options && (!options->m_viewportContent.IsEmpty() || (viewportContent != NULL && !viewportContent->IsEmpty()))
        && (!options->m_fixedLayout || (options->m_fixedLayout && !options->m_fixedAndReflowableLayout)))
    {
        if (viewportContent)
            textStream << wxT("<meta name=\"viewport\" content=\"") << (*viewportContent) << wxT("\" />\n");
        else
            textStream << wxT("<meta name=\"viewport\" content=\"") << options->m_viewportContent << wxT("\" />\n");
    }
    //else if (options && options->GetMajorEpubVersion() > 3

    wxString cssFilename2 = cssFilename;
    if (FileUtilities::IsAbsolutePath(cssFilename2))
        cssFilename2 = wxFileNameFromPath(cssFilename2); // last resort

    if (!cssFilename.IsEmpty() && !(options->m_htmlVersion >= 0 && options->m_htmlVersion < 3))
        textStream << wxT("<link rel=\"stylesheet\" type=\"text/css\" href=\"") << ebTextToHTML(cssFilename2) << wxT("\" />\n");

    textStream << wxT("<title>") << title << wxT("</title>\n");
    
    if (extraCSS && !(options->m_htmlVersion >= 0 && options->m_htmlVersion < 3))
    {
        textStream << wxT("<style type=\"text/css\">\n") << (*extraCSS) << wxT("</style>\n");
    }

    textStream << wxT("</head>\n");

    return true;
}

#if 0

// Get all image files in the project folder
bool ebEpubGenerator::GetImageFiles()
{
    return GetFilesUnder(m_imageFiles, m_locations.m_projectFolder, m_locations.m_workingFolder, wxT(";png;jpg;jpeg;tif;tiff;gif;svg;ico;bmp;"));
}

// Copy image files
// NOT NEEDED NOW - explicitly adding image files to file list
bool ebEpubGenerator::CopyImageFiles()
{
    size_t i;
    for (i = 0; i < m_imageFiles.GetCount(); i++)
    {
        wxString imageFilenameSourceAbsolute = m_imageFiles[i];

        wxString imageFilenameOnly(ebMakeRelative(imageFilenameSourceAbsolute, m_locations.m_projectFolder));

        wxString imageFilenameRelative;
        if (!m_locations.m_contentSubfolder.IsEmpty())
            imageFilenameRelative << m_locations.m_contentSubfolder << wxT("/");
        imageFilenameRelative << imageFilenameOnly;

        wxString imageFilenameDestinationAbsolute(AppendPaths(m_locations.m_workingFolder, imageFilenameRelative));

#ifdef __WXMSW__
        imageFilenameRelative.Replace(wxT("\\"), wxT("/"));
        imageFilenameDestinationAbsolute.Replace(wxT("/"), wxT("\\"));
#endif

        if (!CopyFileWithDirCreation(imageFilenameSourceAbsolute, imageFilenameDestinationAbsolute))
        {
            Log(wxString::Format(_("Could not copy %s to %s."), imageFilenameSourceAbsolute.c_str(), imageFilenameDestinationAbsolute.c_str()));
            return false;
        }

        if (m_relativeZipFiles.Index(imageFilenameRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(imageFilenameRelative);
            m_absoluteZipFiles.Add(imageFilenameDestinationAbsolute);
        }
    }

    return true;
}

// Copy other files that might be relevant
// NOT NEEDED NOW - explicitly adding xpgt files to file list
bool ebEpubGenerator::CopyOtherFiles()
{
    wxString otherExtensions(wxT(";xpgt;"));

    wxArrayString otherFiles;
    GetFilesUnder(otherFiles, m_locations.m_projectFolder, m_locations.m_workingFolder, otherExtensions);

    size_t i;
    for (i = 0; i < otherFiles.GetCount(); i++)
    {
        wxString f(otherFiles[i]);

        wxString otherFilenameOnly(ebMakeRelative(f, m_locations.m_projectFolder));
        wxString otherFilenameRelative;
        if (!m_locations.m_contentSubfolder.IsEmpty())
            otherFilenameRelative << m_locations.m_contentSubfolder << wxT("/");
        otherFilenameRelative << otherFilenameOnly;
        wxString otherFilenameDestinationAbsolute(AppendPaths(m_locations.m_workingFolder, otherFilenameRelative));

#ifdef __WXMSW__
        otherFilenameRelative.Replace(wxT("\\"), wxT("/"));
        otherFilenameDestinationAbsolute.Replace(wxT("/"), wxT("\\"));
#endif

        if (!CopyFileWithDirCreation(f, otherFilenameDestinationAbsolute))
        {
            Log(wxString::Format(_("Could not copy %s to %s."), f.c_str(), otherFilenameDestinationAbsolute.c_str()));
            return false;
        }

        if (m_relativeZipFiles.Index(otherFilenameRelative) == wxNOT_FOUND)
        {
            m_relativeZipFiles.Add(otherFilenameRelative);
            m_absoluteZipFiles.Add(otherFilenameDestinationAbsolute);
        }
    }

    return true;
}

#endif

// Get a line with the space trimmed from it, and also, if the first line,
// the UTF-8 marker removed.
static wxString ebGetTrimmedLine(wxTextFile& textFile, size_t i)
{
    wxString line(textFile[i]);
    if (i == 0 && line.Length() > 0 && line[0] == (wxChar) 0xFEFF)
    {
        line = line.Mid(1);
    }
    line.Trim(true);
    line.Trim(false);

    return line;
}

// Convert from a text file to an HTML file
bool ebEpubGenerator::ConvertFromTextToHTML(const wxString& textFile, const wxString& htmlFile, wxString& title, const wxString& cssFile, ebEpubOptions& options, int flags, wxMBConv& conv)
{
    if (wxFileExists(textFile))
    {
        wxFileOutputStream outputStream(htmlFile);
        wxTextOutputStream textStream(outputStream, wxEOL_NATIVE, wxConvUTF8);
        if (outputStream.Ok())
        {
            wxTextFile text(textFile);
            if (text.Open(conv))
            {
                wxString lastParaClass;

                int l = 0;
                while (l < (int) text.GetLineCount())
                {
                    wxString line = ebGetTrimmedLine(text, l);
                    if (!line.IsEmpty())
                        break;
                    else
                        l ++;
                }

                size_t startFrom = l;

                if ((flags & ebHTML_CONVERSION_FIRST_LINE_IS_TITLE) && l < (int) (text.GetLineCount()-1))
                {
                    title = ebGetTrimmedLine(text, l);

                    title.Trim(true);
                    title.Trim(false);

                    startFrom ++;
                }
                else if (flags & ebHTML_SKIP_FIRST_LINE_IF_TITLE)
                {
                    wxString tmpTitle = ebGetTrimmedLine(text, l);

                    title.Trim(true);
                    title.Trim(false);

                    if (tmpTitle == title)
                    {
                        startFrom ++;
                    }
                }

                if (title.IsEmpty())
                {
                    title = wxFileNameFromPath(textFile);
                    FileUtilities::StripExtension(title);
                }

                if ((flags & ebHTML_CONVERSION_ALLOW_HTML_IN_TEXT) == 0)
                    ebConvertTextToHTML(title);

                WriteHTMLHead(textStream, title, cssFile, flags, & options);

                wxString titleHeadingStr = GetHeadingString(GetTextHeadingSize());

                textStream << wxT("<body>\n");
                textStream << wxT("<") << titleHeadingStr << wxT(" class=\"") << options.m_sectionTitleClass << wxT("\">") << title << wxT("</") << titleHeadingStr << wxT(">\n\n");

                size_t i;
                for (i = startFrom; i < text.GetLineCount(); i++)
                {
                    wxString line = ebGetTrimmedLine(text, i);

                    if (!line.IsEmpty())
                    {
                        if ((flags & ebHTML_CONVERSION_ALLOW_HTML_IN_TEXT) == 0)
                            ebConvertTextToHTML(line);

                        // Don't generate paragraph tag if it's already in the text.

                        wxString lowerCaseLine(line.Lower());

                        bool emitStartP = lowerCaseLine.Find(wxT("<p>")) == wxNOT_FOUND && lowerCaseLine.Find(wxT("<p ")) == wxNOT_FOUND;
                        bool emitEndP = lowerCaseLine.Find(wxT("</p>")) == wxNOT_FOUND;
                        wxString foundStyle;
                        if (!emitStartP)
                        {
                            // We have a paragraph style - what is it?
                            wxString searchFor(wxT("<p class=\""));
                            int pos = lowerCaseLine.Find(searchFor);
                            if (pos != wxNOT_FOUND)
                            {
                                foundStyle = lowerCaseLine.Mid(pos + searchFor.Length());
                                foundStyle = foundStyle.BeforeFirst(wxT('\"'));
                            }
                        }

                        // See http://en.wikipedia.org/wiki/List_of_XML_and_HTML_character_entity_references

                        // Left double quotes
                        //line.Replace(ebUnicodeString(0x201C), wxT("&ldquo;");
                        //line.Replace(ebUnicodeString(0x201D), wxT("&rdquo;");

                        wxString thisParaClass = options.m_normalParaClass;

                        // If the last paragraph style was empty (beginning of section) or was known to precede
                        // a first paragraph, emit a first paragraph with no indent.
                        if (lastParaClass.IsEmpty() || (options.m_classesPrecedingFirstPara.Find(lastParaClass) != wxNOT_FOUND))
                            thisParaClass = options.m_firstParaClass;

                        if (emitStartP)
                        {
                            textStream << wxT("<p class=\"") << thisParaClass << wxT("\"");
                            if (flags & ebHTML_CONVERSION_RTL)
                                textStream << wxT(" dir=\"rtl\"");
                            textStream << wxT(">");
                        }

                        textStream << line;

                        if (emitEndP)
                            textStream << wxT("</p>");

                        textStream << wxT("\n");

                        if (!foundStyle.IsEmpty())
                            lastParaClass = foundStyle;
                        else
                            lastParaClass = thisParaClass;
                    }
                }

                textStream << wxT("</body>\n");
                textStream << wxT("</html>\n");

                return true;
            }
            else
                return false;
        }
        else
            return false;
    }
    else
        return false;
}

// Get the title from the first line of the file
bool ebEpubGenerator::GetTextFileTitle(const wxString& textFile, wxString& title, wxMBConv& conv)
{
    if (wxFileExists(textFile))
    {
        wxTextFile text(textFile);
        if (text.Open(conv))
        {
            int l = 0;
            while (l < (int) text.GetLineCount())
            {
                wxString line = ebGetTrimmedLine(text, l);
                if (!line.IsEmpty())
                    break;
                else
                    l ++;
            }

            if (l < (int) (text.GetLineCount()-1))
            {
                title = ebGetTrimmedLine(text, l);

                title.Trim(true);
                title.Trim(false);

                return true;
            }
            else
                return false;
        }
        else
            return false;
    }
    else
        return false;
}

// Indent string according to level
wxString ebEpubGenerator::IndentString(const wxString& str, int level, int spacesPerLevel)
{
    wxString s(str);
    if (level >= 1)
        s.Pad(level * spacesPerLevel, wxT(' '), false /* from left */);
    return s;
}

// Copy with creation of directories if necessary
bool ebEpubGenerator::CopyFileWithDirCreation(const wxString& file11, const wxString& file22)
{
    wxString file1(file11);
    wxString file2(file22);
#ifdef __WXMSW__
    file1.Replace(wxT("/"), wxT("\\"));
    file2.Replace(wxT("/"), wxT("\\"));
#else
    file1.Replace(wxT("\\"), wxT("/"));
    file2.Replace(wxT("\\"), wxT("/"));
#endif
    if (file1 == file2)
        return true;

    wxString p2(wxPathOnly(file2));

    if (!wxDirExists(p2))
        FileUtilities::MkDirRecursively(p2);

    return FileUtilities::CopyFile(file1, file2);
}

// Get heading size (h1, h2...) for text file converted to HTML
int ebEpubGenerator::GetTextHeadingSize()
{
    return 1;
}

wxString ebEpubGenerator::GetHeadingString(int size)
{
    if (size != -1)
        return wxString::Format(wxT("h%d"), size);
    else
        return wxT("p");
}

// Convert from existing e-book, copying files to the project folder
bool ebEpubGenerator::ConvertFromExistingEbook(const wxString& ebookFilename, const wxString& utilityDir, wxArrayString& msgs)
{
    if (!wxFileExists(ebookFilename))
    {
        msgs.Add(wxString::Format(_("Sorry, %s\ncould not be found."), ebookFilename.c_str()));
        return false;
    }

    wxString ext = FileUtilities::GetExtension(ebookFilename).Lower();
    
    if (ext == wxT("cbz"))
        return ConvertFromCBZ(ebookFilename, utilityDir, msgs);
    else if (ext == wxT("textpack"))
        return ConvertFromTextPack(ebookFilename, utilityDir, msgs);
    else
    {
        wxString tempFolder = FileUtilities::AppendPaths(m_locations.m_projectFolder, wxT("tempoeb"));
        if (wxDirExists(tempFolder))
            FileUtilities::RemoveDirRecursively(tempFolder);
        FileUtilities::MkDirRecursively(tempFolder);

        wxString cmd;

        if (ext == wxT("epub"))
        {
            if (!ArchiveUtilities::UnzipTo(ebookFilename, tempFolder))
            {
                msgs.Add(wxString::Format(_("Sorry, there was a problem unarchiving the epub file.")));
                return false;
            }
        }
        else
        {
            wxString scriptCmd;
            wxString fullCmd;
            wxString tempEpubFilename = ebookFilename;
            FileUtilities::StripExtension(tempEpubFilename);
            tempEpubFilename += wxT("_temp.epub");

#if defined(__WXMAC__) || defined(__WXMSW__)
            if (!wxDirExists(utilityDir))
            {
                msgs.Add(wxString::Format(_("Sorry, the utility directory %s\ncould not be found."), utilityDir.c_str()));
                return false;
            }
            scriptCmd = wxT("ebook-convert");
            wxString newCalibreCmd = utilityDir + wxFILE_SEP_PATH + scriptCmd;
#ifdef __WXMSW__
            newCalibreCmd += wxT(".exe");
#endif
            if (!wxFileExists(newCalibreCmd))
            {
                msgs.Add(_("Sorry, Calibre could not be found."));
                return false;
            }
            fullCmd = wxT("\"") + newCalibreCmd + wxT("\" \"") + ebookFilename + wxT("\" \"") + tempEpubFilename + wxT("\"");
#endif
#ifdef __WXGTK__
            scriptCmd = wxT("ebook-convert");
            wxString found = FileUtilities::FindInPath(scriptCmd);
            if (found.IsEmpty())
            {
                msgs.Add(_("Sorry, Calibre could not be found."));
                return false;
            }
            fullCmd = wxT("\"") + scriptCmd + wxT("\" \"") + ebookFilename + wxT("\" \"") + tempEpubFilename + wxT("\"");
#endif

            // Run converter
            wxArrayString errors, output;
            int res = wxExecute(fullCmd, errors, output);
            if (res == -1 || errors.GetCount() > 0)
            {
                size_t i;
                for (i = 0; i < output.GetCount(); i++)
                    msgs.Add(output[i]);
                for (i = 0; i < errors.GetCount(); i++)
                    msgs.Add(errors[i]);
            }

            if (!tempEpubFilename.IsEmpty())
            {
                // Unzip the epub we created
                if (!wxFileExists(tempEpubFilename))
                {
                    msgs.Add(wxString::Format(_("Sorry, %s was not generated."), tempEpubFilename.c_str()));
                    return false;
                }
                bool success = ArchiveUtilities::UnzipTo(tempEpubFilename, tempFolder);
                wxRemoveFile(tempEpubFilename);
                if (!success)
                {
                    msgs.Add(wxString::Format(_("Sorry, there was a problem unarchiving the epub file.")));
                    return false;
                }
            }
        }

        // find and parse contents file(s)

        wxArrayString matchingFiles;
        if (wxDir::GetAllFiles(tempFolder, & matchingFiles, wxT("*.opf")) > 0)
        {
            wxString opfFilename = matchingFiles[0];
            wxString contentFolder = wxPathOnly(opfFilename);

            wxString coverImageFilename, coverPageFilename;
            ebFileLocations locations;

            ebEpubParser parser;
            if (parser.ReadOPF(opfFilename, *this, coverImageFilename, coverPageFilename))
            {
                if (m_basicInfo.GetTitle().IsEmpty())
                {
                    wxString title = wxFileNameFromPath(ebookFilename);
                    FileUtilities::StripExtension(title);
                    m_basicInfo.SetTitle(title);
                }

                if (!coverImageFilename.IsEmpty())
                {
                    m_locations.m_coverImageFile = coverImageFilename;
                }
                if (!coverPageFilename.IsEmpty())
                {
                    // TODO: move this to m_locations
                    // Or may be not - just get cover page filename from
                    // HTML file with "cover" type.

                    // m_generatedContent.m_coverPageFile = coverPageFilename;
                }

                // Copy all content files, then remove non-HTML file names from m_locations and fix
                // up other paths.
                // TODO: if image file is in spine, import from image.

                size_t i = 0;
                while (i < m_locations.m_htmlFiles.GetCount())
                {
                    ebHtmlFile& file = m_locations.m_htmlFiles[i];
                    if (file.IsValidFile())
                    {
                        wxString filename(file.m_fileLocation);
                        wxString sourceFilename = FileUtilities::AppendPaths(contentFolder, filename);
                        wxString destFilename = FileUtilities::AppendPaths(m_locations.m_projectFolder, filename);

                        bool doCopy = false;
                        bool isHtml = false;
                        bool doRemove = false;

                        wxString ext = FileUtilities::GetExtension(filename).Lower();
                        if (ext == wxT("htm") || ext == wxT("html") || ext == wxT("xhtml") || ext == wxT("xml"))
                        {
                            doCopy = true;
                            doRemove = false;
                            isHtml = true;

                            wxString title = ebFindTitle(sourceFilename, true);
                            if (title.IsEmpty() || title == wxT("$title")) // Calibre seems to generate $title sometimes
                                title = file.m_tocTitle;

                            file.m_tocTitle = title;
                            file.m_showInTOC = true;
                        }
                        else if (ext == wxT("ttf") || ext == wxT("otf") || ext == wxT("woff") || ext == wxT("woff2"))
                        {
                            doCopy = true;
                            doRemove = false;
                        }
                        // PLS: lexicon file
                        else if (ext == wxT("pls") || ext == wxT("js") || ext == wxT("javascript") || ext == wxT("smil"))
                        {
                            doCopy = true;
                            doRemove = false;
                        }
                        else if (ext == wxT("ncx"))
                        {
                            doCopy = false;
                            doRemove = true;                        
                        }
                        else if (wxImageBlock::DetermineImageType(filename) != -1 && file.m_includeInSpine)
                        {
                            // Fixed layout with images in spine
                            doCopy = true;
                            doRemove = false;
                        }
                        else
                        {
                            doCopy = true;
                            doRemove = true;

                            if (ext == wxT("css"))
                                m_locations.m_cssFile = filename;
                        }

                        if (doRemove)
                            m_locations.m_htmlFiles.RemoveAt(i);
                        else
                            i ++;

                        if (doCopy)
                        {
                            CopyFileWithDirCreation(sourceFilename, destFilename);

                            if (isHtml)
                            {
                                wxLogNull logNull;

                                wxString encoding = FileUtilities::FindHtmlEncoding(destFilename);
                                if (encoding.IsEmpty())
                                    encoding = wxT("utf-8");

                                wxCSConv conv(encoding);

                                // Must prepend XML tag if missing
                                wxTextFile textFile;
                                if (textFile.Open(destFilename, conv) && textFile.GetLineCount() > 0)
                                {
                                    if (textFile.GetLine(0).Find(wxT("<?xml")) == wxNOT_FOUND)
                                    {
                                        textFile.InsertLine(wxT("<!DOCTYPE html PUBLIC \"-//W3C//DTD XHTML 1.1//EN\" \"http://www.w3.org/TR/xhtml11/DTD/xhtml11.dtd\">"), 0);
                                        textFile.InsertLine(wxT("<?xml version=\"1.0\" encoding=\"") + encoding + wxT("\" ?>"), 0);

                                        textFile.Write();
                                    }
                                }
                            }
                        }
                    }
                    else
                        i++;
                }
            }

            matchingFiles.Clear();
            if (wxDir::GetAllFiles(tempFolder, & matchingFiles, wxT("*.ncx")) > 0)
            {
                wxString ncxFilename = matchingFiles[0];
                parser.ReadNCX(ncxFilename, opfFilename, m_navMap);
#if 0
                parser.ReadNCX(ncxFilename, m_basicInfo, m_locations);
#endif
            }

            // Read nav entries in Epub 3
            wxString navFilename;
            size_t i;
            for (i = 0; i < m_locations.GetHtmlFiles().GetCount(); i++)
            {
                if (DataUtilities::StringToArray(m_locations.GetHtmlFiles()[i].m_manifestProperties, wxT(" ")).Index(wxT("nav")) != wxNOT_FOUND)
                {
                    navFilename = contentFolder + wxFILE_SEP_PATH + m_locations.GetHtmlFiles()[i].m_fileLocation;
                    break;
                }
            }

            if (!navFilename.IsEmpty())
            {
                parser.ReadNavs(navFilename, opfFilename, m_extraNavMaps);
            }

            ebNavMap* pageMap = NULL;
            for (i = 0; i < m_extraNavMaps.GetCount(); i++)
            {
                ebNavMap& navMap(m_extraNavMaps[i]);
                if (navMap.GetType() == wxT("toc") && m_navMap.GetItems().GetCount() == 0)
                    m_navMap = navMap;
                if (navMap.GetType() == wxT("page-list"))
                    pageMap = & navMap;
            }

            parser.DeriveTitlesFromNavMap(m_locations, m_navMap, pageMap);
        }

        if (!tempFolder.IsEmpty() && wxDirExists(tempFolder))
            FileUtilities::RemoveDirRecursively(tempFolder);
    }

    return true;
}

// Convert from  an archive of images
bool ebEpubGenerator::ConvertFromCBZ(const wxString& ebookFilename, const wxString& utilityDir, wxArrayString& msgs)
{
    if (!wxFileExists(ebookFilename))
    {
        msgs.Add(wxString::Format(_("Sorry, %s\ncould not be found."), ebookFilename.c_str()));
        return false;
    }

    wxString tempFolder = FileUtilities::AppendPaths(m_locations.m_projectFolder, wxT("tempcbz"));
    if (wxDirExists(tempFolder))
        FileUtilities::RemoveDirRecursively(tempFolder);
    FileUtilities::MkDirRecursively(tempFolder);

    if (!ArchiveUtilities::UnzipTo(ebookFilename, tempFolder))
    {
        msgs.Add(wxString::Format(_("Sorry, there was a problem unarchiving the file.")));
        return false;
    }

    wxArrayString matchingFiles;
    if (wxDir::GetAllFiles(tempFolder, & matchingFiles, wxT("*.*")) > 0)
    {
        // The method can be set by the calling application.
        // By default, there is no sorting.
        wxStringSorter::SetFullPath(true); // We are supplying full paths
        wxStringSorter::Sort(matchingFiles);

        size_t i;
        for (i = 0; i < matchingFiles.GetCount(); i++)
        {
            wxString f(matchingFiles[i]);

            ebHtmlFile file;
            file.m_fileLocation = wxFileNameFromPath(f);
            file.m_tocTitle = file.m_fileLocation;
            FileUtilities::StripExtension(file.m_tocTitle);

            m_locations.GetHtmlFiles().Add(file);

            wxString sourceFilename = f;
            wxString destFilename = FileUtilities::AppendPaths(m_locations.m_projectFolder, file.m_fileLocation);

            CopyFileWithDirCreation(sourceFilename, destFilename);
        }
    }

    if (wxDirExists(tempFolder))
        FileUtilities::RemoveDirRecursively(tempFolder);

    m_options.m_fixedLayout = true;

    return true;
}

// Convert from a textpack (zip of Markdown files). In fact we just gather the files
// for conversion later.
bool ebEpubGenerator::ConvertFromTextPack(const wxString& ebookFilename, const wxString& utilityDir, wxArrayString& msgs)
{
    if (!wxFileExists(ebookFilename))
    {
        msgs.Add(wxString::Format(_("Sorry, %s\ncould not be found."), ebookFilename.c_str()));
        return false;
    }

    if (!ArchiveUtilities::UnzipTo(ebookFilename, GetFileLocations().m_projectFolder))
    {
        msgs.Add(wxString::Format(_("Sorry, there was a problem unarchiving the file.")));
        return false;
    }

    wxArrayString matchingFiles;
    if (wxDir::GetAllFiles(m_locations.m_projectFolder, & matchingFiles, wxT("*.*")) > 0)
    {
        // The method can be set by the calling application.
        // By default, there is no sorting.
        wxStringSorter::SetFullPath(true); // We are supplying full paths
        wxStringSorter::Sort(matchingFiles);

        size_t i;
        for (i = 0; i < matchingFiles.GetCount(); i++)
        {
            wxString f(matchingFiles[i]);

            ebHtmlFile file;
            file.m_fileLocation = FileUtilities::MakeRelative(f, m_locations.m_projectFolder);
            //file.m_tocTitle = file.m_fileLocation;
            FileUtilities::StripExtension(file.m_tocTitle);

            m_locations.GetHtmlFiles().Add(file);
        }
        return true;
    }
    else
        return false;
}

// Create a ComicInfo XML file
bool ebEpubGenerator::CreateComicInfoXML(const wxString& xmlFilename)
{
    wxFileOutputStream fstream(xmlFilename);
    if (!fstream.IsOk())
        return false;
    
    wxTextOutputStream stream(fstream);

    stream << wxT("<?xml version=\"1.0\"?>\n");
    stream << wxT("<ComicInfo xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\" xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\">\n");

    wxString author = GetBasicInfo().GetAuthor();
    wxString descr = GetBasicInfo().GetDescription();
    wxString publisher = GetBasicInfo().GetPublisher();
    if (!author.IsEmpty())
    {
        ebConvertTextToHTML(author);
        stream << wxT("  <Writer>") << author << wxT("</Writer>\n");
    }
    if (!descr.IsEmpty())
    {
        ebConvertTextToHTML(descr);
        stream << wxT("  <Summary>") << descr << wxT("</Summary>\n");
    }
    if (!publisher.IsEmpty())
    {
        ebConvertTextToHTML(publisher);
        stream << wxT("  <Publisher>") << publisher << wxT("</Publisher>\n");
    }

    int pageCount = 0;
    size_t i;
    for (i = 0; i < m_locations.GetHtmlFiles().GetCount(); i++)
    {
        if (wxImageBlock::DetermineImageType(m_locations.GetHtmlFiles()[i].m_fileLocation) != -1)
            pageCount ++;
    }
    stream << wxT("  <PageCount>") << pageCount << wxT("</PageCount>\n");

    stream << wxT("  <Pages>\n");
    pageCount = 0;
    for (i = 0; i < m_locations.GetHtmlFiles().GetCount(); i++)
    {
        const ebHtmlFile& file(m_locations.GetHtmlFiles()[i]);
        if (wxImageBlock::DetermineImageType(file.m_fileLocation) != -1)
        {
            // TODO: image width, height
            stream << wxT("    <Page Image=\"") << pageCount << wxT("\"");
            if (file.m_guideType == wxT("cover"))
                stream << wxT(" Type=\"FrontCover\"");

            if (!file.m_tocTitle.IsEmpty())
            {
                wxString s(file.m_tocTitle);
                ebConvertTextToHTML(s);

                stream << wxT(" Bookmark=\"") << s << wxT("\"");
            }

            stream << wxT(">\n");
            pageCount ++;
        }
    }

    stream << wxT("  </Pages>\n");

    stream << wxT("</ComicInfo>\n");

    return true;
}


// Gets the Epub filename, either the one specified generating Epub also,
// or a temporary one based on the Mobi name.
wxString ebEpubGenerator::GetEpubForMobipocketFilename() const
{
    if (GetOptions().m_generateEpub)
        return GetFileLocations().m_destinationFile;
    else if (GetOptions().m_generateEpubForMobiPocket)
    {
        wxString f(GetFileLocations().m_destinationFile);
        if (FileUtilities::GetExtension(f).Lower() == wxT("epub") || FileUtilities::GetExtension(f).Lower() == wxT("mobi"))
            FileUtilities::StripExtension(f);
        f += wxT("_mobitemp.epub");
        return f;
    }
    return wxEmptyString;
}    

// Get all files under the given directory, excluding another dir, matching the given extensions.
bool ebEpubGenerator::GetFilesUnder(wxArrayString& files, const wxString& folder, const wxString& excludingDir, const wxString& exts, bool recurse)
{
    return GetFilesUnder(files, folder, folder, excludingDir, exts, recurse);
}

bool ebEpubGenerator::GetFilesUnder(wxArrayString& files, const wxString& topDir, const wxString& folder, const wxString& excludingDir, const wxString& exts, bool recurse)
{
    wxString excl(excludingDir);
    if (!wxIsAbsolutePath(excl))
        excl = FileUtilities::AppendPaths(topDir, excludingDir);

    wxArrayString files1;
    wxDir::GetAllFiles(folder, & files1, wxT("*.*"), wxDIR_FILES);
    size_t i;
    for (i = 0; i < files1.GetCount(); i++)
    {
        wxString f(files1[i]);
        wxString ext = wxT(";") + FileUtilities::GetExtension(f).Lower() + wxT(";");
        if (exts.Find(ext) != wxNOT_FOUND)
            files.Add(f);
    }

    if (recurse)
    {
        wxArrayString dirs;
        wxDir dir(folder);
        if (dir.IsOpened())
        {
            wxString filename;

            bool cont = dir.GetFirst(&filename, wxT("*"), wxDIR_DIRS);
            while ( cont )
            {
                wxString d = FileUtilities::AppendPaths(folder, filename);
                if (d != excl)
                {
                    dirs.Add(d);
                }

                cont = dir.GetNext(&filename);
            }
        }


        for (i = 0; i < dirs.GetCount(); i++)
        {
            wxString d(dirs[i]);
            GetFilesUnder(files, topDir, d, excludingDir, exts, recurse);
        }
    }

    return true;
}

// Make suitable id from filename
wxString ebEpubGenerator::MakeIdFromFilename(const wxString& filename, const wxString& guideType)
{
    if (guideType == wxT("toc"))
        return wxT("toc");

    wxString id(wxFileNameFromPath(filename));
    wxString ext = FileUtilities::GetExtension(id);
    FileUtilities::StripExtension(id);

    id.Replace(wxT("\\"), wxT("_"));
    id.Replace(wxT("/"), wxT("_"));
    id.Replace(wxT(" "), wxT(""));
    id.Replace(wxT("&"), wxT(""));
    id.Replace(wxT("."), wxT("_")); // So we make 1.11.1 and 1.1.11 different
    id.Replace(wxT("!"), wxT(""));
    id.Replace(wxT("?"), wxT(""));
    id.Replace(wxT(","), wxT(""));
    id.Replace(wxT("\""), wxT(""));
    id.Replace(wxT("%"), wxT(""));
    id.Replace(wxT("$"), wxT(""));
    id.Replace(wxT(":"), wxT(""));
    id.Replace(wxT(";"), wxT(""));
    id.Replace(wxT("~"), wxT(""));
    id.Replace(wxT("#"), wxT(""));
    id.Replace(wxT("+"), wxT("_"));
    id.Replace(wxT("<"), wxT(""));
    id.Replace(wxT(">"), wxT(""));
    id.Replace(wxT("\'"), wxT(""));
    id.Replace(wxT("("), wxT(""));
    id.Replace(wxT(")"), wxT(""));
    id.Replace(wxT("["), wxT(""));
    id.Replace(wxT("]"), wxT(""));
    id.Replace(wxT("{"), wxT(""));
    id.Replace(wxT("}"), wxT(""));
    id.Replace(wxT("^"), wxT(""));
    id.Replace(wxT("="), wxT(""));

    // Check for Unicode values
    size_t i;
    wxString id2;
    for (i = 0; i < id.Length(); i++)
    {
        wxChar ch = id[i];
        if (((int) ch) > 128)
        {
            // Do nothing
            //id[i] = wxT('_');
        }
        else
            id2 += ch;
    }
    id = id2;

    if (id.Length() == 0)
    {
        wxHashTable hashTable;
        long key = hashTable.MakeKey(filename);
        id = wxString::Format(wxT("id_%ld"), key);
    }

    if (!wxIsalpha(id[0]))
    {
        id = wxString(wxT("id_")) + id;
    }

    // Add back extension to make it unique even if there are similar root names
    if (!ext.IsEmpty())
    {
        id += wxT("_");
        id += ext;
    }

    // Some ids may need to be particular names, e.g. backcover according to iBooks spec.
    if (guideType == wxT("other.back-cover"))
        id = wxT("backcover");
    
    // No, could clash with image id in meta tag
#if 0
    else if (guideType == wxT("cover"))
        id = wxT("cover");
#endif

    return id;
}

// Get a string from the string table, or return itself
wxString ebEpubGenerator::GetStringFromTable(const wxString& name) const
{
    if (m_stringTable)
        return m_stringTable->GetString(name);
    else
        return name;
}

// Add standard instances and attributes for creator
void ebEpubGenerator::AddCreatorAttributes(ebElement& element, bool onlyResetChoices)
{
    wxArrayString roleChoices;
    roleChoices.Add(wxT("aut"));
    roleChoices.Add(wxT("ill"));

    if (onlyResetChoices)
    {
        size_t i;
        for (i = 0; i < element.GetCount(); i++)
        {
            ebElementInstance& inst = element.GetInstance(i);
            size_t j;
            for (j = 0; j < inst.GetCount(); j++)
            {
                EpProperty* prop = inst.GetProperties().GetProperty(j);
                if (prop->GetName() == wxT("opf:role"))
                    prop->SetChoices(roleChoices);
            }
        }
    }
    else
    {
        element.Clear();

        ebElementInstance inst_1;
        inst_1.SetAttributeValue(wxT("Value"), wxEmptyString);
        inst_1.SetAttributeValue(wxT("opf:role"), wxT("aut"), roleChoices);
        inst_1.SetAttributeValue(wxT("opf:file-as"), wxT(""));
        element.AddInstance(inst_1);

        ebElementInstance inst_2;
        inst_2.SetAttributeValue(wxT("Value"), wxEmptyString);
        inst_2.SetAttributeValue(wxT("opf:role"), wxT("ill"), roleChoices);
        inst_2.SetAttributeValue(wxT("opf:file-as"), wxT(""));
        element.AddInstance(inst_2);
    }
}

// Add standard instances and attributes for contributor
void ebEpubGenerator::AddContributorAttributes(ebElement& element, bool onlyResetChoices)
{
    wxArrayString roleChoices;
    roleChoices.Add(wxT("edt")); // editor
    roleChoices.Add(wxT("mdc")); // ??
    roleChoices.Add(wxT("trc")); // ??
    roleChoices.Add(wxT("bkp")); // book producer

    if (onlyResetChoices)
    {
        size_t i;
        for (i = 0; i < element.GetCount(); i++)
        {
            ebElementInstance& inst = element.GetInstance(i);
            size_t j;
            for (j = 0; j < inst.GetCount(); j++)
            {
                EpProperty* prop = inst.GetProperties().GetProperty(j);
                if (prop->GetName() == wxT("opf:role"))
                    prop->SetChoices(roleChoices);
            }
        }
    }
    else
    {
        element.Clear();

        ebElementInstance inst_1;
        inst_1.SetAttributeValue(wxT("Value"), wxEmptyString);
        inst_1.SetAttributeValue(wxT("opf:role"), wxT("edt"), roleChoices);
        inst_1.SetAttributeValue(wxT("opf:file-as"), wxT(""));
        element.AddInstance(inst_1);
    }
}

// Add standard instances and attributes for identifier
void ebEpubGenerator::AddIdentifierAttributes(ebElement& element, bool onlyResetChoices)
{
    wxArrayString schemeChoices;
    schemeChoices.Add(wxT("ISBN"));
    schemeChoices.Add(wxT("URN"));
    schemeChoices.Add(wxT("URI"));

    if (onlyResetChoices)
    {
        size_t i;
        for (i = 0; i < element.GetCount(); i++)
        {
            ebElementInstance& inst = element.GetInstance(i);
            size_t j;
            for (j = 0; j < inst.GetCount(); j++)
            {
                EpProperty* prop = inst.GetProperties().GetProperty(j);
                if (prop->GetName() == wxT("opf:scheme"))
                    prop->SetChoices(schemeChoices);
            }
        }
    }
    else
    {
        element.Clear();

        ebElementInstance inst_1;
        inst_1.SetAttributeValue(wxT("Value"), wxEmptyString);
        inst_1.SetAttributeValue(wxT("opf:scheme"), wxT("URI"), schemeChoices);
        inst_1.SetAttributeValue(wxT("id"), wxT("BookId"));
        element.AddInstance(inst_1);
    }
}

// Add standard instances and attributes for publisher
void ebEpubGenerator::AddPublisherAttributes(ebElement& WXUNUSED(element), bool WXUNUSED(onlyResetChoices))
{
}

// Add standard instances and attributes for date
void ebEpubGenerator::AddDateAttributes(ebElement& element, bool onlyResetChoices)
{
    wxArrayString dctermsChoices;
    dctermsChoices.Add(wxT("dcterms:W3CDTF"));

    if (onlyResetChoices)
    {
        size_t i;
        for (i = 0; i < element.GetCount(); i++)
        {
            ebElementInstance& inst = element.GetInstance(i);
            size_t j;
            for (j = 0; j < inst.GetCount(); j++)
            {
                EpProperty* prop = inst.GetProperties().GetProperty(j);
                if (prop->GetName() == wxT("xsi:type"))
                    prop->SetChoices(dctermsChoices);
            }
        }
    }
    else
    {
        element.Clear();

        ebElementInstance inst_1;
        inst_1.SetAttributeValue(wxT("Value"), wxEmptyString);
        inst_1.SetAttributeValue(wxT("xsi:type"), wxT("dcterms:W3CDTF"), dctermsChoices);
        element.AddInstance(inst_1);
    }
}

// Add standard instances and attributes for language
void ebEpubGenerator::AddLanguageAttributes(ebElement& element, bool onlyResetChoices)
{
    wxArrayString dctermsChoices;
    dctermsChoices.Add(wxT("dcterms:RFC3066"));

    wxArrayString langChoices;

#if 0
    langChoices.Add(wxT("en-US"));
    langChoices.Add(wxT("en-UK"));
#endif

    int i;
    for (i = wxLANGUAGE_UNKNOWN; i < (int) wxLANGUAGE_USER_DEFINED; i++)
    {
        const wxLanguageInfo* info = wxLocale::GetLanguageInfo((wxLanguage) i);
        if (info)
        {
            wxString name = info->Description;
            wxString canonicalName = info->CanonicalName;

            if (!canonicalName.IsEmpty())
            {
                canonicalName.Replace(wxT("_"), wxT("-"));
                if (langChoices.Index(canonicalName) == wxNOT_FOUND)
                    langChoices.Add(canonicalName);
            }
        }
    }

    if (onlyResetChoices)
    {
        size_t i;
        for (i = 0; i < element.GetCount(); i++)
        {
            ebElementInstance& inst = element.GetInstance(i);
            size_t j;
            for (j = 0; j < inst.GetCount(); j++)
            {
                EpProperty* prop = inst.GetProperties().GetProperty(j);
                if (prop->GetName() == wxT("Value"))
                    prop->SetChoices(langChoices);
                else if (prop->GetName() == wxT("xsi:type"))
                    prop->SetChoices(dctermsChoices);
            }
        }
    }
    else
    {
        element.Clear();

        ebElementInstance inst_1;
        inst_1.SetAttributeValue(wxT("Value"), wxEmptyString, langChoices);
        inst_1.SetAttributeValue(wxT("xsi:type"), wxT("dcterms:RFC3066"), dctermsChoices);
        element.AddInstance(inst_1);
    }
}

// Type:
// http://dublincore.org/documents/2000/07/11/dcmi-type-vocabulary/
// http://dublincore.org/documents/usageguide/elements.shtml
// See also:
// http://www.mobileread.com/forums/archive/index.php?t-33192.html

#if 0
// Add standard instances and attributes for type
void ebEpubGenerator::AddTypeAttributes(ebElement& element, bool onlyResetChoices)
{
    wxArrayString typeChoices;
    dctermsChoices.Add(wxT("dcterms:W3CDTF"));

    if (onlyResetChoices)
    {
        size_t i;
        for (i = 0; i < element.GetCount(); i++)
        {
            ebElementInstance& inst = element.GetInstance(i);
            size_t j;
            for (j = 0; j < inst.GetCount(); j++)
            {
                EpProperty* prop = inst.GetProperties().GetProperty(j);
                if (prop->GetName() == wxT("xsi:type"))
                    prop->SetChoices(dctermsChoices);
            }
        }
    }
    else
    {
        element.Clear();

        ebElementInstance inst_1;
        inst_1.SetAttributeValue(wxT("Value"), wxEmptyString);
        inst_1.SetAttributeValue(wxT("xsi:type"), wxT("dcterms:W3CDTF"), dctermsChoices);
        element.AddInstance(inst_1);
    }
}
#endif

// Initialize guide type arrays
void ebEpubGenerator::InitializeGuideTypes()
{
    if (m_validGuideTypesEpub2.GetCount() == 0)
    {
        AddGuideTypeEpub2(wxT("acknowledgements"));
        AddGuideTypeEpub2(wxT("bibliography"));
        AddGuideTypeEpub2(wxT("colophon"));
        AddGuideTypeEpub2(wxT("copyright-page"));
        AddGuideTypeEpub2(wxT("cover"));
        AddGuideTypeEpub2(wxT("dedication"));
        AddGuideTypeEpub2(wxT("epigraph"));
        AddGuideTypeEpub2(wxT("epilogue"));
        AddGuideTypeEpub2(wxT("foreword"));
        AddGuideTypeEpub2(wxT("glossary"));
        AddGuideTypeEpub2(wxT("index"));
        AddGuideTypeEpub2(wxT("loi"));
        AddGuideTypeEpub2(wxT("lot"));
        AddGuideTypeEpub2(wxT("notes"));
        AddGuideTypeEpub2(wxT("other.back-cover"));
        AddGuideTypeEpub2(wxT("other.intro"));
        AddGuideTypeEpub2(wxT("other.ms-firstpage"));
        AddGuideTypeEpub2(wxT("other.reader-start-page"));
        AddGuideTypeEpub2(wxT("preface"));
        AddGuideTypeEpub2(wxT("start"));
        AddGuideTypeEpub2(wxT("text"));
        AddGuideTypeEpub2(wxT("title-page"));
        AddGuideTypeEpub2(wxT("toc"));

        AddGuideTypeEpub3(wxT("cover"));
        AddGuideTypeEpub3(wxT("frontmatter"));
        AddGuideTypeEpub3(wxT("bodymatter"));
        AddGuideTypeEpub3(wxT("backmatter"));
        AddGuideTypeEpub3(wxT("volume"));
        AddGuideTypeEpub3(wxT("part"));
        AddGuideTypeEpub3(wxT("chapter"));
        AddGuideTypeEpub3(wxT("subchapter"));
        AddGuideTypeEpub3(wxT("division"));
        AddGuideTypeEpub3(wxT("epigraph"));
        AddGuideTypeEpub3(wxT("conclusion"));
        AddGuideTypeEpub3(wxT("afterword"));
        AddGuideTypeEpub3(wxT("warning"));
        AddGuideTypeEpub3(wxT("epilogue"));
        AddGuideTypeEpub3(wxT("foreword"));
        AddGuideTypeEpub3(wxT("introduction"));
        AddGuideTypeEpub3(wxT("prologue"));
        AddGuideTypeEpub3(wxT("preface"));
        AddGuideTypeEpub3(wxT("preamble"));
        AddGuideTypeEpub3(wxT("notice"));
        AddGuideTypeEpub3(wxT("landmarks"));
        AddGuideTypeEpub3(wxT("lot"));
        AddGuideTypeEpub3(wxT("index"));
        AddGuideTypeEpub3(wxT("colophon"));
        AddGuideTypeEpub3(wxT("appendix"));
        AddGuideTypeEpub3(wxT("loi"));
        AddGuideTypeEpub3(wxT("toc"));
        AddGuideTypeEpub3(wxT("imprint"));
        AddGuideTypeEpub3(wxT("errata"));
        AddGuideTypeEpub3(wxT("copyright-page"));
        AddGuideTypeEpub3(wxT("acknowledgements"));
        AddGuideTypeEpub3(wxT("other-credits"));
        AddGuideTypeEpub3(wxT("titlepage"));
        AddGuideTypeEpub3(wxT("imprimatur"));
        AddGuideTypeEpub3(wxT("contributors"));
        AddGuideTypeEpub3(wxT("halftitlepage"));
        AddGuideTypeEpub3(wxT("dedication"));
        AddGuideTypeEpub3(wxT("practice"));
        AddGuideTypeEpub3(wxT("page-list"));
        AddGuideTypeEpub3(wxT("glossary"));
        AddGuideTypeEpub3(wxT("bibliography"));
        AddGuideTypeEpub3(wxT("footnotes"));
        AddGuideTypeEpub3(wxT("rearnotes"));

        // Mappings from Epub 2 guide type to Epub 3 epub:type. This is for the purpose of
        // landmarks.
        AddEpubGuideTypeMapping(wxT("other.intro"), wxT("introduction"));
        AddEpubGuideTypeMapping(wxT("text"), wxT("bodymatter"));
        AddEpubGuideTypeMapping(wxT("start"), wxT("bodymatter"));
        AddEpubGuideTypeMapping(wxT("other.ms-firstpage"), wxT("bodymatter"));
        AddEpubGuideTypeMapping(wxT("other.reader-start-page"), wxT("bodymatter"));
        AddEpubGuideTypeMapping(wxT("copyright-page"), wxT("copyright-page"));
        AddEpubGuideTypeMapping(wxT("title-page"), wxT("titlepage"));

        AddEpubGuideTypeMapping(wxT("acknowledgements"), wxT("acknowledgements"));
        AddEpubGuideTypeMapping(wxT("bibliography"), wxT("bibliography"));
        AddEpubGuideTypeMapping(wxT("colophon"), wxT("colophon"));
        AddEpubGuideTypeMapping(wxT("cover"), wxT("cover"));
        AddEpubGuideTypeMapping(wxT("dedication"), wxT("dedication"));
        AddEpubGuideTypeMapping(wxT("epigraph"), wxT("epigraph"));
        AddEpubGuideTypeMapping(wxT("epilogue"), wxT("epilogue"));
        AddEpubGuideTypeMapping(wxT("errata"), wxT("errata"));
        AddEpubGuideTypeMapping(wxT("foreword"), wxT("foreword"));
        AddEpubGuideTypeMapping(wxT("glossary"), wxT("glossary"));
        AddEpubGuideTypeMapping(wxT("index"), wxT("index"));
        AddEpubGuideTypeMapping(wxT("loi"), wxT("loi"));
        AddEpubGuideTypeMapping(wxT("lot"), wxT("lot"));
        AddEpubGuideTypeMapping(wxT("notes"), wxT("endnotes"));
        AddEpubGuideTypeMapping(wxT("endnotes"), wxT("endnotes"));
        //AddEpubGuideTypeMapping(wxT("other.back-cover"));
        AddEpubGuideTypeMapping(wxT("other.intro"), wxT("introduction"));
        AddEpubGuideTypeMapping(wxT("introduction"), wxT("introduction"));
        AddEpubGuideTypeMapping(wxT("preface"), wxT("preface"));
        AddEpubGuideTypeMapping(wxT("toc"), wxT("toc"));
    }
}

// Clean up guide type arrays
void ebEpubGenerator::ClearGuideTypes()
{
    m_validGuideTypesEpub2.Clear();
    m_validGuideTypesEpub3.Clear();
    m_epubGuideTypesMapping2.Clear();
    m_epubGuideTypesMapping3.Clear();
}

// Add a mapping between Epub versions
void ebEpubGenerator::AddEpubGuideTypeMapping(const wxString& epub2, const wxString& epub3)
{
    m_epubGuideTypesMapping2.Add(epub2);
    m_epubGuideTypesMapping3.Add(epub3);
}

// Get a valid guide type given an input and target Epub version
wxString ebEpubGenerator::GetValidEpubGuideType(const wxString& inputGuide, int epubVersion)
{
    if (inputGuide.IsEmpty())
        return wxEmptyString;

    if (epubVersion == 2)
    {
        if (m_validGuideTypesEpub2.Index(inputGuide) != wxNOT_FOUND)
            return inputGuide;

        // Try to map from version 3 to 2
        int idx = m_epubGuideTypesMapping3.Index(inputGuide);
        if (idx != wxNOT_FOUND)
            return m_epubGuideTypesMapping2[idx];

        return wxEmptyString;
    }
    else
    {
        if (m_validGuideTypesEpub3.Index(inputGuide) != wxNOT_FOUND)
            return inputGuide;

        // Try to map from 2 to 3
        int idx = m_epubGuideTypesMapping2.Index(inputGuide);
        if (idx != wxNOT_FOUND)
            return m_epubGuideTypesMapping3[idx];

        return wxEmptyString;
    }
}

// Map from epub:type to ARIA role
wxString ebEpubGenerator::EpubTypeToARIARole(const wxString& epubType)
{
    if (epubType == wxT("abstract"))
        return wxT("doc-abstract");
    else if (epubType == wxT("acknowledgements"))
        return wxT("doc-acknowledgements");
    else if (epubType == wxT("afterword"))
        return wxT("doc-afterword");
    else if (epubType == wxT("appendix"))
        return wxT("doc-appendix");
    else if (epubType == wxT("biblioentry")) // deprecated
        return wxT("doc-biblioentry");
    else if (epubType == wxT("bibliography"))
        return wxT("doc-bibliography");
    else if (epubType == wxT("biblioref"))
        return wxT("doc-biblioref");
    else if (epubType == wxT("chapter"))
        return wxT("doc-chapter");
    else if (epubType == wxT("colophon"))
        return wxT("doc-colophon");
    else if (epubType == wxT("conclusion"))
        return wxT("doc-conclusion");
    else if (epubType == wxT("cover-image"))
        return wxT("doc-cover");
    else if (epubType == wxT("credit"))
        return wxT("doc-credit");
    else if (epubType == wxT("credits"))
        return wxT("doc-credits");
    else if (epubType == wxT("dedication"))
        return wxT("doc-dedication");
    else if (epubType == wxT("endnote")) // deprecated
        return wxT("doc-endnote");
    else if (epubType == wxT("endnotes"))
        return wxT("doc-endnotes");
    else if (epubType == wxT("epigraph"))
        return wxT("doc-epigraph");
    else if (epubType == wxT("epilogue"))
        return wxT("doc-epilogue");
    else if (epubType == wxT("errata"))
        return wxT("doc-errata");
    else if (epubType == wxT("foreword"))
        return wxT("doc-foreword");
    else if (epubType == wxT("glossary"))
        return wxT("doc-glossary");
    else if (epubType == wxT("glossref"))
        return wxT("doc-glossref");
    else if (epubType == wxT("index"))
        return wxT("doc-index");
    else if (epubType == wxT("introduction"))
        return wxT("doc-introduction");
    else if (epubType == wxT("noteref"))
        return wxT("doc-noteref");
    else if (epubType == wxT("notice"))
        return wxT("doc-notice");
    else if (epubType == wxT("pagebreak"))
        return wxT("doc-pagebreak");
    else if (epubType == wxT("pagelist"))
        return wxT("doc-pagelist");
    else if (epubType == wxT("part"))
        return wxT("doc-part");
    else if (epubType == wxT("preface"))
        return wxT("doc-preface");
    else if (epubType == wxT("prologue"))
        return wxT("doc-prologue");
    else if (epubType == wxT("pullquote"))
        return wxT("doc-pullquote");
    else if (epubType == wxT("qna"))
        return wxT("doc-qna");
    else if (epubType == wxT("backlink"))
        return wxT("doc-backlink");
    else if (epubType == wxT("subtitle"))
        return wxT("doc-subtitle");
    else if (epubType == wxT("tip"))
        return wxT("doc-tip");
    else if (epubType == wxT("toc"))
        return wxT("doc-toc");
    else
        return wxEmptyString;
}

// Get all ARIA roles
wxArrayString ebEpubGenerator::GetARIARoles()
{
    wxArrayString roles;
    roles.Add(wxT("doc-abstract"));
    roles.Add(wxT("doc-acknowledgements"));
    roles.Add(wxT("doc-afterword"));
    roles.Add(wxT("doc-appendix"));
    roles.Add(wxT("doc-biblioentry"));
    roles.Add(wxT("doc-bibliography"));
    roles.Add(wxT("doc-biblioref"));
    roles.Add(wxT("doc-chapter"));
    roles.Add(wxT("doc-colophon"));
    roles.Add(wxT("doc-conclusion"));
    roles.Add(wxT("doc-cover"));
    roles.Add(wxT("doc-credit"));
    roles.Add(wxT("doc-credits"));
    roles.Add(wxT("doc-dedication"));
    roles.Add(wxT("doc-endnote"));
    roles.Add(wxT("doc-endnotes"));
    roles.Add(wxT("doc-epigraph"));
    roles.Add(wxT("doc-epilogue"));
    roles.Add(wxT("doc-errata"));
    roles.Add(wxT("doc-foreword"));
    roles.Add(wxT("doc-glossary"));
    roles.Add(wxT("doc-glossref"));
    roles.Add(wxT("doc-index"));
    roles.Add(wxT("doc-introduction"));
    roles.Add(wxT("doc-noteref"));
    roles.Add(wxT("doc-notice"));
    roles.Add(wxT("doc-pagebreak"));
    roles.Add(wxT("doc-pagelist"));
    roles.Add(wxT("doc-part"));
    roles.Add(wxT("doc-preface"));
    roles.Add(wxT("doc-prologue"));
    roles.Add(wxT("doc-pullquote"));
    roles.Add(wxT("doc-qna"));
    roles.Add(wxT("doc-backlink"));
    roles.Add(wxT("doc-subtitle"));
    roles.Add(wxT("doc-tip"));
    roles.Add(wxT("doc-toc"));
    return roles;
}

// Create an optional ARIA attribute string for the Epub type
wxString ebEpubGenerator::ARIARoleAttributeForEpubType(const wxString& epubType, bool spaceBefore)
{
    wxString ariaRole(EpubTypeToARIARole(epubType));
    if (!ariaRole.IsEmpty())
    {
        wxString str(wxString(wxT("role=\"")) + ariaRole + wxT("\""));
        if (spaceBefore)
            str = wxString(wxT(" ")) + str;
        return str;
    }
    else
        return wxEmptyString;
}

// Make a file-as Surname, Forenames string out of an author name
wxString ebEpubGenerator::MakeFileAs(const wxString& name)
{
    wxString name1 = name;
    name1.Trim(true);
    name1.Trim(false);
    if (name1.Find(wxT(" ")) != -1)
    {
        wxString before = name1.BeforeLast(wxT(' '));
        wxString after = name1.AfterLast(wxT(' '));

        return after + wxT(", ") + before;
    }
    else
        return wxEmptyString;
}

// Make a suitable command for executing
wxString ebEpubGenerator::MakeExecutableCommand(const wxString& cmd)
{
    if (cmd.IsEmpty())
        return cmd;

#if defined(__WXMAC__) || defined(__WXGTK__)
    // Needs to be put in quotation marks to execute commands containing spaces etc.
    wxString cmd1(cmd);
    if (cmd[0] != wxT('"'))
        cmd1 = wxString(wxT("\"")) + cmd1 + wxT("\"");
    return cmd1;
#else
    return cmd;
#endif
}

// Create an obfuscation key from an id. If we later use multiple ids,
// they should be space-separated.
// See the EPUB 3 spec, 4.3 Generating the Obfuscation Key 
// (http://www.idpf.org/epub/30/spec/epub30-ocf.html#fobfus-keygen)
wxString ebEpubGenerator::CreateObfuscationKey(const wxString& id)
{
    wxString id2(id);
    id2.Replace(wxT(" "), wxEmptyString);
    id2.Replace(wxT("\t"), wxEmptyString);
    id2.Replace(wxT("\n"), wxEmptyString);
    id2.Replace(wxT("\r"), wxEmptyString);

    return id2;
}

wxString ebEpubGenerator::CreateObfuscationKey(const wxArrayString& ids)
{
    wxString key;
    size_t i;
    for (i = 0; i < ids.GetCount(); i++)
    {
        wxString k(CreateObfuscationKey(ids[i]));
        if (i > 0)
            key << wxT(" ");
        key << k;
    }
    return key;
}

// Obfuscate a font
// Implements the Obfuscation Algorithm from
// http://www.openebook.org/doc_library/informationaldocs/FontManglingSpec.html

bool ebEpubGenerator::ObfuscateFont(const wxString& sourceFont, const wxString& destFont, const wxString& key)
{
#if 0
    {
        char const string[] = "abc";
        char const expect[] = "a9993e364706816aba3e25717850c26c9cd0d89d";
        char result[21];
        char hexresult[41];
        size_t offset;

        /* calculate hash */
        SHA1( result, string, strlen(string) );

        /* format the hash for comparison */
        for( offset = 0; offset < 20; offset++) {
            sprintf( ( hexresult + (2*offset)), "%02x", result[offset]&0xff);
        }

        wxASSERT( strncmp(hexresult, expect, 40) == 0 );
    }
#endif

    wxCharBuffer keyBuffer(key.mb_str(wxMBConvUTF8()));
    int keyBufferLen = strlen(keyBuffer);

    char mask[21];

    /* calculate hash */
    SHA1( mask, keyBuffer, keyBufferLen );

    // The algorithm is correct.

#if 0 // def __WXDEBUG__
    {
        char hexresult[41];
        size_t offset;

        /* format the hash for comparison */
        for( offset = 0; offset < 20; offset++) {
            sprintf( ( hexresult + (2*offset)), "%02x", mask[offset]&0xff);
        }

        wxString hex(wxString::FromAscii(hexresult));

        wxLogInfo(key + wxT(": ") + hex);
    }
#endif

    long bytesLeft = 0;

    {
        wxFile file;
        if (!file.Open(sourceFont))
            return false;

        bytesLeft = file.Length();
        file.Close();
    }

    wxFileInputStream inputStream(sourceFont);
    if (!inputStream.IsOk())
        return false;

    wxFileOutputStream outputStream(destFont);
    if (!outputStream.IsOk())
        return false;

    int inner = 0, outer = 0;
    while (outer < 52 && !inputStream.Eof())
    {
        inner = 0;
        while (inner < 20 && !inputStream.Eof())
        {
            int c = inputStream.GetC();
            bytesLeft --;

            char m = mask[inner];
            char b1 = c;
            char b2 = b1 ^ m;

            outputStream.PutC(b2);

            inner ++;
        }

        outer ++;
    }

    static unsigned char buf[1024];
    while (bytesLeft > 0)
    {
        long bytesToRead = wxMin(1024, bytesLeft);

        inputStream.Read((void*) buf, bytesToRead);
        outputStream.Write((void*) buf, bytesToRead);

        bytesLeft -= bytesToRead;
    }

    return true;
}

/*
 * .epub parser
 */

void ebEpubParser::Init()
{
}

// Read an element, potentially with multiple instances, together with all attributes
bool ebEpubParser::ReadElement(ebElement& element, const wxString& elementName, wxXmlNode* node)
{
    element.Clear();
    element.SetName(elementName);

    wxXmlNode *n = node->GetChildren();

    while (n)
    {
        if (n->GetType() == wxXML_ELEMENT_NODE && n->GetName() == elementName)
        {
            ebElementInstance inst;

            // Make sure this is the first attribute
            inst.SetAttributeValue(wxT("Value"), wxEmptyString);

            wxXmlProperty* prop = n->GetAttributes();
            while (prop)
            {
                inst.SetAttributeValue(prop->GetName(), prop->GetValue());
                prop = prop->GetNext();
            }

            wxString value = GetText(n, wxEmptyString);
            value.Trim(true);
            value.Trim(false);

            inst.SetAttributeValue(wxT("Value"), value);

            element.AddInstance(inst);
        }
        n = n->GetNext();
    }

    return true;
}

// Extracts the OPF spec to a file.
bool ebEpubParser::ExtractOPFToFile(const wxString& epubFilename, wxString& opfFilename, wxString& opfLocationInZip)
{
    return ExtractFileFromArchive(epubFilename, wxT("dummy.opf"), opfFilename, opfLocationInZip, true /* match extension */);
#if 0
    wxFFileInputStream inputStr(epubFilename);
    if (!inputStr.Ok())
        return false;

    wxString tempOpfFilename;

    bool success = false;

    wxZipInputStream zipStr(inputStr, wxConvUTF8);
    wxZipEntry* zipEntry = NULL;
    while (true)
    {
        if (zipEntry)
        {
            delete zipEntry;
        }
        zipEntry = zipStr.GetNextEntry();
        if (!zipEntry)
            break;
        else
        {
            wxString zipFile = zipEntry->GetInternalName();

            wxString ext = wxFileName(zipFile).GetExt().Lower();
            if (ext == wxT("opf"))
            {
                opfLocationInZip = zipFile;

                zipStr.OpenEntry(*zipEntry);
                int len = zipStr.GetSize();

                char* buf = new char[len + 1];
                zipStr.Read(buf, len);
                buf[len] = 0;

                // Write to temporary file
                wxFile file;
                tempOpfFilename = wxFileName::CreateTempFileName(wxT("opf"), & file);
                if (!tempOpfFilename.IsEmpty())
                {
                    file.Write(buf, len);

                    success = true;
                }

                delete zipEntry;
                break;
            }
        }
    }

    if (!success && wxFileExists(tempOpfFilename))
        wxRemoveFile(tempOpfFilename);
    else
        opfFilename = tempOpfFilename;

    return success;
#endif
}

// Reads the basic information about a book
bool ebEpubParser::ReadBasicInfo(const wxString& filename, ebEpubGenerator& generator, wxString& coverImageZipName)
{
    wxFFileInputStream inputStr(filename);
    if (!inputStr.Ok())
        return false;

    wxString tempOpfFilename;
    wxString opfLocation;

    if (ExtractOPFToFile(filename, tempOpfFilename, opfLocation))
    {
        {
            wxFileInputStream stream(tempOpfFilename);

            wxString coverImageFilename, coverPageFilename;
            ebFileLocations locations;

            if (ReadOPF(stream, generator, coverImageFilename, coverPageFilename))
            {
                if (!coverImageFilename.IsEmpty())
                {
                    coverImageZipName = wxPathOnly(opfLocation) + wxT("/") + coverImageFilename;
                }
            }
        }

        wxRemoveFile(tempOpfFilename);
    }

    return true;
}

// Reads advanced information about a book
bool ebEpubParser::ReadAdvancedInfo(const wxString& filename, ebEpubGenerator& generator, wxString& opfLocation, wxString& coverImageFilename, wxString& coverPageFilename)
{
    wxFFileInputStream inputStr(filename);
    if (!inputStr.Ok())
        return false;

    wxString tempOpfFilename;
    wxString tempNcxFilename;

    if (ExtractOPFToFile(filename, tempOpfFilename, opfLocation))
    {
        wxFileInputStream stream(tempOpfFilename);

        if (ReadOPF(stream, generator, coverImageFilename, coverPageFilename))
        {
        }

        wxRemoveFile(tempOpfFilename);
    }

    wxString ncxLocation;
    if (ExtractFileFromArchive(filename, wxT("dummy.ncx"), tempNcxFilename, ncxLocation, true /* match ext */))
    {
        //ReadNCX(filename, generator.GetBasicInfo(), generator.GetFileLocations());

        ebNavMap navMap;
        ReadNCX(tempNcxFilename, tempOpfFilename, navMap);
        DeriveTitlesFromNavMap(generator.GetFileLocations(), navMap);

        wxRemoveFile(tempNcxFilename);
    }

    return true;
}


// Reads the OPF information
//bool ebEpubParser::ReadOPF(wxInputStream& stream, ebBasicInfo& info, ebFileLocations& locations, wxString& coverImageFilename, wxString& coverPageFilename)
bool ebEpubParser::ReadOPF(wxInputStream& stream, ebEpubGenerator& generator, wxString& coverImageFilename, wxString& coverPageFilename)
{
    ebBasicInfo& info = generator.GetBasicInfo();
    ebFileLocations& locations = generator.GetFileLocations();
    wxXmlDocument* xmlDoc = new wxXmlDocument;
    bool success = xmlDoc->Load(stream);
    if (success)
    {
        wxXmlNode* parent = xmlDoc->GetRoot();

        if (!parent)
        {
            delete xmlDoc;
            return false;
        }

        generator.GetOptions().m_epubVersion = parent->GetAttribute(wxT("version"), wxEmptyString);

        wxXmlNode* node = GetParamNode(parent, wxT("metadata"));
        if (node)
        {
            ebElementPtrArray elements;

            ReadElement(info.m_title, wxT("dc:title"), node);
            elements.Add(& info.m_title);

            ReadElement(info.m_author, wxT("dc:creator"), node);
            ebEpubGenerator::AddCreatorAttributes(info.m_author, true /* just reset choices */);
            elements.Add(& info.m_author);

            ReadElement(info.m_publisher, wxT("dc:publisher"), node);
            ebEpubGenerator::AddPublisherAttributes(info.m_publisher, true /* just reset choices */);
            elements.Add(& info.m_publisher);

            ReadElement(info.m_contributors, wxT("dc:contributor"), node);
            ebEpubGenerator::AddContributorAttributes(info.m_contributors, true /* just reset choices */);
            elements.Add(& info.m_contributors);

            ReadElement(info.m_date, wxT("dc:date"), node);
            ebEpubGenerator::AddDateAttributes(info.m_date, true /* just reset choices */);
            elements.Add(& info.m_date);

            ReadElement(info.m_subject, wxT("dc:subject"), node);
            elements.Add(& info.m_subject);

            ReadElement(info.m_description, wxT("dc:description"), node);
            elements.Add(& info.m_description);

            ReadElement(info.m_rights, wxT("dc:rights"), node);
            elements.Add(& info.m_rights);

            ReadElement(info.m_id, wxT("dc:identifier"), node);
            ebEpubGenerator::AddIdentifierAttributes(info.m_id, true /* just reset choices */);
            elements.Add(& info.m_id);

            ReadElement(info.m_language, wxT("dc:language"), node);
            ebEpubGenerator::AddLanguageAttributes(info.m_language, true /* just reset choices */);
            elements.Add(& info.m_language);

            ReadElement(info.m_coverage, wxT("dc:coverage"), node);
            elements.Add(& info.m_coverage);

            ReadElement(info.m_type, wxT("dc:type"), node);
            elements.Add(& info.m_type);

            ReadElement(info.m_format, wxT("dc:format"), node);
            elements.Add(& info.m_format);

            ReadElement(info.m_source, wxT("dc:source"), node);
            elements.Add(& info.m_source);

            ReadElement(info.m_relation, wxT("dc:relation"), node);
            elements.Add(& info.m_relation);

            // Read meta nodes, especially for Epub 3.
            wxXmlNode* metaChild = node->GetChildren();
            while (metaChild)
            {
                if (metaChild->GetName() == wxT("meta"))
                {
                    wxString name = metaChild->GetAttribute(wxT("name"), wxEmptyString);
                    wxString refines = metaChild->GetAttribute(wxT("refines"), wxEmptyString);
                    wxString content = metaChild->GetAttribute(wxT("content"), wxEmptyString);
                    wxString prop = metaChild->GetAttribute(wxT("property"), wxEmptyString);
                    wxString value = GetNodeContent(metaChild);

                    if (!refines.IsEmpty() && !prop.IsEmpty())
                    {
                        if (refines.Find(wxT('#')) != wxNOT_FOUND)
                            refines = refines.AfterFirst(wxT('#'));

                        bool done = false;
                        wxString elementName;
                        ebElementInstance* inst = ebElement::FindInstance(elements, wxT("id"), refines, & elementName);
                        if (inst)
                        {
                            // See if the attribute name is an alias for the main one we use in our application,
                            // e.g. role is an alias for opf:role.
                            if (ebElementEditorDialog::GetElementTemplates())
                            {
                                int idx = ebElementEditorDialog::GetElementTemplates()->Index(elementName);
                                if (idx != -1)
                                {
                                    ebElementTemplate* templ = & ebElementEditorDialog::GetElementTemplates()->GetTemplates()[idx];
                                    size_t i;
                                    for (i = 0; i < templ->GetSets().GetCount(); i++)
                                    {
                                        ebAttributeSet& set = templ->GetSets()[i];
                                        size_t j;
                                        for (j = 0; j < set.GetAttributes().GetCount(); j++)
                                        {
                                            ebAttributeTemplate& attrTempl = set.GetAttributes()[j];
                                            if (attrTempl.GetAlias() == prop)
                                            {
                                                prop = attrTempl.GetName();
                                                done = true;
                                                break;
                                            }
                                        }
                                        if (done)
                                            break;
                                    }
                                }
                            }

                            inst->SetAttributeValue(prop, value);
                        }
                    }
                    else
                    {
                        if (prop == wxT("rendition:layout") && value == wxT("pre-paginated"))
                        {
                            generator.GetOptions().m_fixedLayout = true;
                        }

                        else if (prop == wxT("rendition:orientation") && value == wxT("portrait"))
                        {
                            generator.GetOptions().m_orientationLock = wxT("Portrait");
                        }
                        else if (prop == wxT("rendition:orientation") && value == wxT("Landscape"))
                        {
                            generator.GetOptions().m_orientationLock = wxT("Landscape");
                        }
                        else if (prop == wxT("rendition:orientation") && value == wxT("auto"))
                        {
                            generator.GetOptions().m_orientationLock = wxT("(none)");
                        }

                        else if (prop == wxT("rendition:spread") && value == wxT("both"))
                        {
                            generator.GetOptions().m_synthesizeSpreads = wxT("Both");
                        }
                        else if (prop == wxT("rendition:spread") && value == wxT("landscape"))
                        {
                            generator.GetOptions().m_synthesizeSpreads = wxT("Landscape");
                        }
                        else if (prop == wxT("rendition:spread") && value == wxT("portrait"))
                        {
                            generator.GetOptions().m_synthesizeSpreads = wxT("Portrait");
                        }
                        else if (prop == wxT("rendition:spread") && value == wxT("auto"))
                        {
                            generator.GetOptions().m_synthesizeSpreads = wxT("Default");
                        }
                        else if (prop == wxT("rendition:spread") && value == wxT("none"))
                        {
                            generator.GetOptions().m_synthesizeSpreads = wxT("None");
                        }

                        else if (prop == wxT("ibooks:binding"))
                        {
                            generator.GetOptions().m_showBinding = (value == wxT("true"));
                        }

                        else if (prop == wxT("fixed-layout"))
                        {
                            generator.GetOptions().m_fixedLayout = (content == wxT("true"));
                        }

                        else if (prop == wxT("book-type"))
                        {
                            generator.GetOptions().m_bookType = content;
                        }

                        else if (prop == wxT("orientation-lock") && content == wxT("portrait"))
                        {
                            generator.GetOptions().m_orientationLock = wxT("Portrait");
                        }
                        else if (prop == wxT("orientation-lock") && content == wxT("landscape"))
                        {
                            generator.GetOptions().m_orientationLock = wxT("Landscape");
                        }
                        else if (prop == wxT("orientation-lock"))
                        {
                            generator.GetOptions().m_orientationLock = wxT("(none)");
                        }
                        else if (prop == wxT("original-resolution"))
                        {
                            generator.GetOptions().m_fixedWidth = content.BeforeFirst(wxT('x'));
                            generator.GetOptions().m_fixedHeight = content.AfterFirst(wxT('x'));

                            generator.GetOptions().m_fixedWidth.Trim(true); generator.GetOptions().m_fixedWidth.Trim(false);
                            generator.GetOptions().m_fixedHeight.Trim(true); generator.GetOptions().m_fixedHeight.Trim(false);
                        }
                    }
                }
                metaChild = metaChild->GetNext();
            }
        }

        wxString coverId;
        locations.m_htmlFiles.Clear();

        if (node)
        {
            wxXmlNode* metaNode = GetParamNode(node, wxT("meta"));
            if (metaNode)
            {
                wxString nameParam, idParam;
                nameParam = metaNode->GetAttribute(wxT("name"), wxEmptyString);
                if (nameParam == wxT("cover"))
                    coverId = metaNode->GetAttribute(wxT("content"), wxEmptyString);
            }
        }

        wxArrayString spineIds;
        wxArrayInt spineHtmlFileIndexes;

        // First read the spine to get the ordering right. Record the identifiers and where
        // in our html file array we've put this item.
        wxXmlNode* spineNode = GetParamNode(parent, wxT("spine"));
        if (spineNode)
        {
            wxXmlNode* itemNode = spineNode->GetChildren();
            while (itemNode)
            {
                if (itemNode->GetName() == wxT("itemref"))
                {
                    wxString id = itemNode->GetAttribute(wxT("idref"), wxEmptyString);
                    ebHtmlFile file;
                    file.m_properties = itemNode->GetAttribute(wxT("properties"), wxEmptyString);
                    locations.m_htmlFiles.Add(file);

                    spineIds.Add(id);
                    spineHtmlFileIndexes.Add(locations.m_htmlFiles.GetCount()-1);
                }
                itemNode = itemNode->GetNext();
            }
        }

        wxArrayString manifestFileNames;
        wxArrayString manifestFileIds;

        // We'll add all files in the manifest to the HTML files array,
        // even non-HTML files, and we can sort them out in the calling code.

        wxXmlNode* manifestNode = GetParamNode(parent, wxT("manifest"));
        if (manifestNode)
        {
            wxXmlNode* itemNode = manifestNode->GetChildren();
            while (itemNode)
            {
                if (itemNode->GetName() == wxT("item"))
                {
                    wxString filename = itemNode->GetAttribute(wxT("href"), wxEmptyString);
#if 1
                    filename = FileUtilities::URLToNativePath(filename);
                    filename.Replace(wxT("&amp;"), wxT("&"));
#else
                    filename.Replace(wxT("%20"), wxT(" "));
                    filename.Replace(wxT("%22"), wxT("\""));
                    filename.Replace(wxT("%23"), wxT("#"));
                    filename.Replace(wxT("%24"), wxT("$"));
                    filename.Replace(wxT("%26"), wxT("&"));
                    filename.Replace(wxT("%27"), wxT("'"));
                    filename.Replace(wxT("%28"), wxT("("));
                    filename.Replace(wxT("%29"), wxT(")"));
                    filename.Replace(wxT("%2A"), wxT("*"));
                    filename.Replace(wxT("%2B"), wxT("+"));
                    filename.Replace(wxT("%2C"), wxT(","));
                    filename.Replace(wxT("%2D"), wxT("-"));
                    filename.Replace(wxT("%2E"), wxT("."));
                    filename.Replace(wxT("%2F"), wxT("/"));
                    filename.Replace(wxT("%3A"), wxT(":"));
                    filename.Replace(wxT("%3B"), wxT(";"));
                    filename.Replace(wxT("%3C"), wxT("<"));
                    filename.Replace(wxT("%3D"), wxT("="));
                    filename.Replace(wxT("%3E"), wxT(">"));
                    filename.Replace(wxT("%3F"), wxT("?"));
                    filename.Replace(wxT("%40"), wxT("@"));

                    filename.Replace(wxT("%25"), wxT("%"));
                    filename.Replace(wxT("&amp;"), wxT("&"));
#endif

                    wxString id = itemNode->GetAttribute(wxT("id"), wxEmptyString);
                    wxString manifestProperties = itemNode->GetAttribute(wxT("properties"), wxEmptyString);

                    if (!filename.IsEmpty() && !id.IsEmpty())
                    {
                        manifestFileNames.Add(filename);
                        manifestFileIds.Add(id);

                        int idx;

                        int spineIdIdx = spineIds.Index(id);
                        if (spineIdIdx == -1)
                        {
                            ebHtmlFile file;
                            locations.m_htmlFiles.Add(file);
                            idx = locations.m_htmlFiles.GetCount()-1;
                        }
                        else
                            idx = spineHtmlFileIndexes[spineIdIdx];

                        ebHtmlFile& file = locations.m_htmlFiles[idx];
                        file.m_fileLocation = filename;
                        file.m_tocTitle = id;
                        file.m_manifestProperties = manifestProperties;
                        if (spineIdIdx != -1)
                            file.m_includeInSpine = true;
                        else
                            file.m_includeInSpine = false;

                        FileUtilities::StripExtension(file.m_tocTitle);
                    }
                }

                itemNode = itemNode->GetNext();
            }
        }

        size_t i;
        // Delete any locations that are empty
        // e.g. because a spine item was accidentally repeated
        for (i = 0; i < locations.m_htmlFiles.GetCount(); i++)
        {
            if (locations.m_htmlFiles[i].m_fileLocation.IsEmpty())
            {
                locations.m_htmlFiles.RemoveAt(i);
                i --;
            }
        }

        // Try to find cover image in manifest
        for (i = 0; i < manifestFileNames.GetCount(); i++)
        {
            wxString manifestFilename(manifestFileNames[i]);
            wxString manifestId(manifestFileIds[i]);

            if (!coverId.IsEmpty())
            {
                if (manifestId == coverId)
                {
                    coverImageFilename = manifestFilename;
                    break;
                }
            }
            else
            {
                if (manifestFilename.Lower().Contains(wxT("cover")))
                {
                    coverImageFilename = manifestFilename;
                    break;
                }
            }
        }
        
        // Epub 3
        for (i = 0; i < locations.m_htmlFiles.GetCount(); i++)
        {
            if (locations.m_htmlFiles[i].m_manifestProperties == wxT("cover-image"))
            {
                coverImageFilename = locations.m_htmlFiles[i].m_fileLocation;
                break;
            }
        }

        if (!coverImageFilename.IsEmpty())
            generator.GetOptions().m_generateCoverPage = true;

        /*
        TODO: find coverPageFilename from guide:
        <guide>
          <reference type="cover" title="Cover Page"
              href="CoverPage.html" />
        </guide>
        */
        wxXmlNode* guideNode = GetParamNode(parent, wxT("guide"));
        if (guideNode)
        {
            wxXmlNode* itemNode = guideNode->GetChildren();
            while (itemNode)
            {
                if (itemNode->GetName() == wxT("reference"))
                {
                    wxString filename = itemNode->GetAttribute(wxT("href"), wxEmptyString);
                    filename = FileUtilities::URLToNativePath(filename);
                    filename.Replace(wxT("&amp;"), wxT("&"));

                    wxString anchor;
                    if (filename.Find(wxT("#")) != wxNOT_FOUND)
                    {
                        anchor = filename.AfterLast(wxT('#'));
                        filename = filename.BeforeLast(wxT('#'));
                    }
                    wxString type = itemNode->GetAttribute(wxT("type"), wxEmptyString);
                    wxString title = itemNode->GetAttribute(wxT("title"), wxEmptyString);

                    if (type == wxT("cover"))
                        coverPageFilename = filename;

                    ebEpubOptions options; // use default html extension
                    int idx = locations.FindHtmlFileByFilename(filename, options);
                    if (idx != -1)
                    {
                        locations.m_htmlFiles[idx].m_guideType = type;
                        // Give potentially more accurate title than extracted from the HTML
                        //if (!title.IsEmpty())
                        locations.m_htmlFiles[idx].m_tocTitle = title;
                        locations.m_htmlFiles[idx].m_showInTOC = true;
                    }
                }

                itemNode = itemNode->GetNext();
            }
        }
    }

    delete xmlDoc;
    return success;
}

bool ebEpubParser::ReadOPF(const wxString& filename, ebEpubGenerator& generator, wxString& coverImageFilename, wxString& coverPageFilename)
{
    wxFileInputStream stream(filename);
    return ReadOPF(stream, generator, coverImageFilename, coverPageFilename);
}

#if 0
// Reads the NCX information
bool ebEpubParser::ReadNCX(wxInputStream& stream, ebBasicInfo& info, ebFileLocations& locations)
{
    wxXmlDocument* xmlDoc = new wxXmlDocument;
    if (xmlDoc->Load(stream))
    {
        wxXmlNode* parent = xmlDoc->GetRoot();
        wxXmlNode* node = GetParamNode(parent, wxT("navMap"));
        if (node)
        {
            wxArrayString seenFiles;
            ReadNCXContent(node, info, locations, 0, seenFiles);
        }
    }
    delete xmlDoc;

    return true;
}

// Reads the NCX content recursively and assigns level number for each file
bool ebEpubParser::ReadNCXContent(wxXmlNode* node, ebBasicInfo& info, ebFileLocations& locations, int level, wxArrayString& seenFiles)
{
    wxXmlNode* contentNode = GetParamNode(node, wxT("content"));
    if (contentNode)
    {
        wxString filename = contentNode->GetAttribute(wxT("src"), wxEmptyString);
        filename = FileUtilities::URLToNativePath(filename);
        filename.Replace(wxT("&amp;"), wxT("&"));

        wxString title;
        wxXmlNode* navLabelNode = GetParamNode(node, wxT("navLabel"));
        if (navLabelNode)
            title = GetText(navLabelNode, wxT("text"));
        title.Replace(wxT("\n"), wxT(" "));

        wxString f = filename;
        if (f.Find(wxT("#")) != wxNOT_FOUND)
            f = f.BeforeFirst(wxT('#'));

        size_t i;
        for (i = 0; i < locations.GetHtmlFiles().GetCount(); i++)
        {
            wxString locationFilename = locations.GetHtmlFiles()[i].m_fileLocation;
            if (locationFilename == f)
            {
                locations.GetHtmlFiles()[i].m_level = level;
                //if (!title.IsEmpty())
                if (seenFiles.Index(f) == wxNOT_FOUND)
                {
                    locations.GetHtmlFiles()[i].m_tocTitle = title;
                //else
                    seenFiles.Add(f);
                }
                break;
            }
        }
    }

    wxXmlNode* itemNode = node->GetChildren();
    while (itemNode)
    {
        if (itemNode->GetName() == wxT("navPoint"))
        {
            ReadNCXContent(itemNode, info, locations, level+1, seenFiles);
        }
        itemNode = itemNode->GetNext();
    }

    return true;
}

// Reads the NCX information
bool ebEpubParser::ReadNCX(const wxString& filename, ebBasicInfo& info, ebFileLocations& locations)
{
    wxFileInputStream stream(filename);
    return ReadNCX(stream, info, locations);
}
#endif

// New version that reads directly to a NavMap instead of to file locations
bool ebEpubParser::ReadNCX(const wxString& ncxFilename, const wxString& opfFilename, ebNavMap& navMap)
{
    wxXmlDocument* xmlDoc = new wxXmlDocument;
    if (xmlDoc->Load(ncxFilename))
    {
        wxXmlNode* parent = xmlDoc->GetRoot();
        wxXmlNode* node = GetParamNode(parent, wxT("navMap"));
        if (node)
        {
            wxArrayString seenFiles;
            ReadNCXContent(ncxFilename, opfFilename, node, navMap, 0);
        }
    }
    delete xmlDoc;

    return true;
}

// Make a link relative to the given path
wxString ebEpubParser::MakeLinkRelativeTo(const wxString& linkToMakeRelative, const wxString& existingRelativeTo, const wxString& finalRelativeTo)
{
    wxString f;
    wxString anchor;
    wxString linkToMakeRelative2(linkToMakeRelative);
    if (linkToMakeRelative.Find(wxT('#')) != wxNOT_FOUND)
    {
        anchor = linkToMakeRelative.AfterLast(wxT('#'));
        linkToMakeRelative2 = linkToMakeRelative2.BeforeLast(wxT('#'));
    }

    wxString fullPath = existingRelativeTo + wxFILE_SEP_PATH + linkToMakeRelative2;

    wxFileName fname(fullPath);
    fname.Normalize();

    fname.MakeRelativeTo(finalRelativeTo);
    f = fname.GetFullPath();

    f.Replace(wxT("\\"), wxT("/"));
    if (!anchor.IsEmpty())
    {
        f << wxT("#") << anchor;
    }
    return f;
}

bool ebEpubParser::ReadNCXContent(const wxString& ncxFilename, const wxString& opfFilename, wxXmlNode* node, ebNavMap& navMap, int level)
{
    wxXmlNode* contentNode = GetParamNode(node, wxT("content"));
    if (contentNode)
    {
        wxString filename = contentNode->GetAttribute(wxT("src"), wxEmptyString);

        filename = MakeLinkRelativeTo(filename, wxPathOnly(ncxFilename), wxPathOnly(opfFilename));

        wxString title;
        wxXmlNode* navLabelNode = GetParamNode(node, wxT("navLabel"));
        if (navLabelNode)
            title = GetText(navLabelNode, wxT("text"));
        title.Replace(wxT("\n"), wxT(" "));
        title.Trim(true); title.Trim(false);

        ebNavMapItem item;
        item.m_level = level;
        item.m_title = title;
        item.m_source = filename;
        navMap.GetItems().Add(item);
    }

    wxXmlNode* itemNode = node->GetChildren();
    while (itemNode)
    {
        if (itemNode->GetName() == wxT("navPoint"))
        {
            ReadNCXContent(ncxFilename, opfFilename, itemNode, navMap, level+1);
        }
        itemNode = itemNode->GetNext();
    }

    return true;
}

int ebEpubParser::FindNavMapItemForFilename(const ebNavMap& navMap, const wxString f)
{
    size_t i;
    for (i = 0; i < navMap.GetItems().GetCount(); i++)
    {
        const ebNavMapItem& item = navMap.GetItems()[i];
        wxString filename = FileUtilities::URLToNativePath(item.m_source);
        filename.Replace(wxT("&amp;"), wxT("&"));

        if (filename.Find(wxT("#")) != wxNOT_FOUND)
            filename = filename.BeforeFirst(wxT('#'));
        
        if (filename == f)
            return (int) i;
    }
    return -1;
}


// Get titles from NCX
bool ebEpubParser::DeriveTitlesFromNavMap(ebFileLocations& locations, ebNavMap& navMap, ebNavMap* pageMap)
{
    // We assume we have already got the list of files from the manifest,
    // so we're just filling in the details.
    size_t j;
    for (j = 0; j < locations.GetHtmlFiles().GetCount(); j++)
    {
        ebHtmlFile& file = locations.GetHtmlFiles()[j];
        wxString locationFilename = file.m_fileLocation;

        int idx = FindNavMapItemForFilename(navMap, locationFilename);
        if (idx != -1)
        {
            const ebNavMapItem& item = navMap.GetItems()[idx];
            file.m_level = item.m_level;
            file.m_tocTitle = item.m_title;
        }
        else if (pageMap)
        {
            idx = FindNavMapItemForFilename(*pageMap, locationFilename);
            if (idx != -1)
            {
                const ebNavMapItem& item = pageMap->GetItems()[idx];
                file.m_level = item.m_level;

                wxString title = wxString(_("Page")) + wxT(" ") + item.m_title;
                file.m_tocTitle = title;
            }
            else
            {
                if (DataUtilities::StringToArray(file.m_manifestProperties, wxT(" ")).Index(wxT("cover-image")) != wxNOT_FOUND)
                {
                    file.m_tocTitle = _("Cover");
                }
            }
        }
    }

#if 0
    wxArrayString seenFiles;
    size_t i;
    for (i = 0; i < navMap.GetItems().GetCount(); i++)
    {
        const ebNavMapItem& item = navMap.GetItems()[i];
        wxString filename = FileUtilities::URLToNativePath(item.m_source);
        filename.Replace(wxT("&amp;"), wxT("&"));

        if (filename.Find(wxT("#")) != wxNOT_FOUND)
            filename = filename.BeforeFirst(wxT('#'));

        if (seenFiles.Index(filename) == wxNOT_FOUND)
        {
            // We assume we have already got the list of files from the manifest,
            // so we're just filling in the details.
            size_t j;
            for (j = 0; j < locations.GetHtmlFiles().GetCount(); j++)
            {
                wxString locationFilename = locations.GetHtmlFiles()[j].m_fileLocation;
                if (locationFilename == filename)
                {
                    locations.GetHtmlFiles()[j].m_level = item.m_level;
                    locations.GetHtmlFiles()[j].m_tocTitle = item.m_title;
                    seenFiles.Add(filename);
                    break;
                }
            }
        }
    }
#endif

    return true;
}

// Reads the Epub 3 nav indexes
bool ebEpubParser::ReadNavs(const wxString& navFilename, const wxString& opfFilename, ebNavMapArray& navMaps)
{
    wxXmlDocument* doc = new wxXmlDocument;
    bool success = doc->Load(navFilename);
    if (success)
        success = ReadNavs(navFilename, opfFilename, doc->GetRoot(), navMaps);
    delete doc;
    return success;
}

bool ebEpubParser::ReadNavs(const wxString& navFilename, const wxString& opfFilename, wxXmlNode* node, ebNavMapArray& navMaps)
{
    if (node->GetName() == wxT("nav"))
    {
        ebNavMap navMap;

        if (ReadNav(navFilename, opfFilename, node, navMap))
            navMaps.Add(navMap);
        return true;
    }

    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        ReadNavs(navFilename, opfFilename, child, navMaps);
        child = child->GetNext();
    }

    return true;
}

bool ebEpubParser::ReadNav(const wxString& navFilename, const wxString& opfFilename, wxXmlNode* node, ebNavMap& navMap)
{
    navMap.SetId(node->GetAttribute(wxT("id"), wxEmptyString));
    navMap.SetType(node->GetAttribute(wxT("epub:type"), wxEmptyString));

    // Get the title if there is one
    wxArrayString tags(DataUtilities::StringToArray(wxT("h1,h2,h3,h4,h5")));
    size_t i;
    for (i = 0; i < tags.GetCount(); i++)
    {
        wxXmlNode* title = FindChildNode(tags[i], node);
        if (title)
        {
            wxString titleStr = GetNodeContent(title);
            titleStr.Trim(true); titleStr.Trim(false);
            navMap.SetTitle(titleStr);
            break;
        }
    }
    
    int level = 0;
    ReadNav(navFilename, opfFilename, node, level, navMap);

    return true;
}

bool ebEpubParser::ReadNav(const wxString& navFilename, const wxString& opfFilename, wxXmlNode* node, int level, ebNavMap& navMap)
{
    if (node->GetName() == wxT("ol") || node->GetName() == wxT("ul"))
    {
        level ++;
    }
    else if (node->GetName() == wxT("li"))
    {
        wxXmlNode* link = FindChildNode(wxT("a"), node);
        if (link)
        {
            wxString href = link->GetAttribute(wxT("href"), wxEmptyString);

            // Could be external link, as in Epub 3 Accessibility Guidelines
            if ((href.Find(wxT("http://")) == wxNOT_FOUND) && (href.Find(wxT("https://")) == wxNOT_FOUND))
                href = MakeLinkRelativeTo(href, wxPathOnly(navFilename), wxPathOnly(opfFilename));

            wxString epubType = link->GetAttribute(wxT("epub:type"), wxEmptyString);
            wxString id = link->GetAttribute(wxT("id"), wxEmptyString);
            wxString content = GetNodeContent(link);
            content.Trim(true); content.Trim(false);

            ebNavMapItem item(level, content, href, id);
            navMap.GetItems().Add(item);
        }
        else
        {
            // There may be an item without a link in a nav item.
            // Find the first major node before an ol or li.
            wxXmlNode* child = node->GetChildren();
            while (child && (child->GetType() == wxXML_TEXT_NODE || child->GetType() == wxXML_CDATA_SECTION_NODE))
                child = child->GetNext();

            wxXmlNode* lastChild = NULL;
            while (child && child->GetName() != wxT("ol") && child->GetName() != wxT("ul"))
            {
                if (child->GetType() != wxXML_TEXT_NODE && child->GetType() != wxXML_CDATA_SECTION_NODE)
                    lastChild = child;
                child = child->GetNext();
            }

            if (lastChild)
            {
                wxString id, epubType;
                wxXmlNode* link = FindChildNode(wxT("a"), node);
                if (link)
                {
                    id = link->GetAttribute(wxT("id"), wxEmptyString);
                    epubType = link->GetAttribute(wxT("epub:type"), wxEmptyString);
                }
                wxString content = GetNodeContent(lastChild);
                content.Trim(true); content.Trim(false);
                if (!content.IsEmpty())
                {
                    ebNavMapItem item(level, content, wxEmptyString, id);
                    navMap.GetItems().Add(item);
                }
            }
        }
    }

    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        ReadNav(navFilename, opfFilename, child, level, navMap);
        child = child->GetNext();
    }

    return true;
}

// Extract a file from zip archive, to the given file.
bool ebEpubParser::ExtractFileFromArchive(const wxString& archiveName, const wxString& matchNameOrExt, wxString& destFilename, wxString& locationInZip, bool matchExt)
{
    wxFFileInputStream inputStr(archiveName);
    if (!inputStr.Ok())
        return false;

    bool success = false;

    wxZipInputStream zipStr(inputStr, wxConvUTF8);
    wxZipEntry* zipEntry = NULL;
    while (true)
    {
        if (zipEntry)
        {
            delete zipEntry;
        }
        zipEntry = zipStr.GetNextEntry();
        if (!zipEntry)
            break;
        else
        {
            wxString zipFile = zipEntry->GetInternalName();

            bool found = false;
            if (matchExt)
                found = (FileUtilities::GetExtension(zipFile).Lower() == FileUtilities::GetExtension(matchNameOrExt).Lower());
            else
                found = (matchNameOrExt == zipFile);

            if (found)
            {
                zipStr.OpenEntry(*zipEntry);
                int len = zipStr.GetSize();

                char* buf = new char[len + 1];
                zipStr.Read(buf, len);
                buf[len] = 0;

                wxFile file;
                if (destFilename.IsEmpty())
                    destFilename = wxFileName::CreateTempFileName(wxT("tmp"), & file);
                else
                    file.Create(destFilename, true /* overwrite */);

                // Write to temporary file
                if (!destFilename.IsEmpty() && file.IsOpened())
                {
                    success = (file.Write(buf, len) != 0) || (len == 0);
                }

                locationInZip = zipFile;

                delete zipEntry;
                break;
            }
        }
    }

    if (!success && !destFilename.IsEmpty() && wxFileExists(destFilename))
        wxRemoveFile(destFilename);

    return success;
}

// Create an image block from the image file in the given zip archive
bool ebEpubParser::CreateImageBlockFromZipImage(const wxString& archiveName, const wxString& sourceFilename, wxImageBlock& imageBlock, wxImage& image)
{
    if (sourceFilename.IsEmpty())
        return false;

    int imageType = wxImageBlock::DetermineImageType(sourceFilename);
    if (imageType == -1)
        return false;

    wxString tempFilename = wxFileName::CreateTempFileName(wxT("image"));
    wxString locationInZip;
    if (ExtractFileFromArchive(archiveName, sourceFilename, tempFilename, locationInZip))
    {
        bool success = imageBlock.MakeImageBlock(tempFilename, image, imageType, false);
        wxRemoveFile(tempFilename);
        return success;
    }

    return false;
}

// Insensitive string search
int ebStringFindInsens(const wxString& source, const wxString& match)
{
    size_t len = source.Length();
    size_t matchLen = match.Length();
    for (size_t i = 0; i < len; i++)
    {
        wxString toMatch(source.Mid(i, matchLen));
        if (match.CmpNoCase(toMatch) == 0)
            return i;
    }
    return -1;
}

// Returns the string between start and end tags if found,
// setting 'str' to the remaining part.
wxString ebFindTag(const wxString& str, const wxString& tag, int* pos)
{
    wxString retString(wxEmptyString);

    wxString startTag(tag);
    wxString endTag(tag);

    startTag = wxString(_T("<")) + startTag;
    endTag = wxString(_T("</")) + endTag + wxString(_T(">"));

    bool isNormalTag = TRUE; // True if e.g. <P>...</P> else is e.g. <META ... >

    int first = ebStringFindInsens(str, startTag);

    if (pos)
        (*pos) = first;

    if (first != -1)
    {
        wxString str1 = str.Mid(first + startTag.Length());
        if (str1.GetChar(0) == _T('>'))
        {
            isNormalTag = TRUE;
            str1 = str1.Mid(1);
        }
        else
        {
            isNormalTag = FALSE;
            if (str1.GetChar(0) == _T(' '))
                str1 = str1.Mid(1);
        }

        int last;
        if (isNormalTag)
        {
            last = ebStringFindInsens(str1, endTag);
        }
        else
        {
            last = str1.Find(_T('>'));
        }

        if (last != -1)
        {
            retString = str1.Left(last);

            // Do some white-space trimming
            retString.Trim(FALSE);
            retString.Trim(TRUE);

            while (retString.GetChar(0) == _T('\r') || retString.GetChar(0) == _T('\n'))
                retString = retString.Mid(1);
            while (retString.GetChar(retString.Length()-1) == _T('\r') || retString.GetChar(retString.Length()-1) == _T('\n'))
                retString = retString.Left(retString.Length() - 1);

            return retString;
        }
    }
    return retString;
}

// Returns the string between start and end tags if found,
// setting 'str' to the remaining part.
wxString ebFindTag(wxString& str, const wxString& tag, int* pos)
{
    wxString retString(wxEmptyString);

    wxString startTag(tag);
    wxString endTag(tag);

    startTag = wxString(_T("<")) + startTag;
    endTag = wxString(_T("</")) + endTag + wxString(_T(">"));

    //bool isNormalTag = TRUE; // True if e.g. <P>...</P> else is e.g. <META ... >

    int first = ebStringFindInsens(str, startTag);

    if (pos)
        (*pos) = first;

    if (first != -1)
    {
        wxString str1 = str.Mid(first + startTag.Length());

        while (str1.Length() > 0 && str1[0] != wxT('>'))
            str1 = str1.Mid(1);
        if (str1.Length() > 0 && str1[0] == wxT('>'))
            str1 = str1.Mid(1);

#if 0
        if (str1.GetChar(0) == _T('>'))
        {
            isNormalTag = TRUE;
            str1 = str1.Mid(1);
        }
        else
        {
            isNormalTag = FALSE;
            if (str1.GetChar(0) == _T(' '))
                str1 = str1.Mid(1);
        }
#endif

        int last;
        last = ebStringFindInsens(str1, endTag);
#if 0
        if (isNormalTag)
        {
            last = ebStringFindInsens(str1, endTag);
        }
        else
        {
            last = str1.Find(_T('>'));
        }
#endif
        if (last != -1)
        {
            retString = str1.Left(last);
#if 0
            if (isNormalTag)
                str = str1.Mid(last + endTag.Length());
            else
                str = str1.Mid(last + 1);
#endif

            // Do some white-space trimming
            retString.Trim(FALSE);
            retString.Trim(TRUE);

            while (!retString.IsEmpty() && (retString.GetChar(0) == _T('\r') || retString.GetChar(0) == _T('\n')))
                retString = retString.Mid(1);
            while (!retString.IsEmpty() && (retString.GetChar(retString.Length()-1) == _T('\r') || retString.GetChar(retString.Length()-1) == _T('\n')))
                retString = retString.Left(retString.Length() - 1);

            retString = ebRemoveHTMLTags(retString);

            return retString;
        }
    }
    return retString;
}

// Trim away any HTML within the string
wxString ebRemoveHTMLTags(const wxString& str)
{
    wxString str1;
    int i = 0;
    int len = str.Length();
    while (i < len)
    {
        if (str[i] == wxT('<'))
        {
            while (i < len && str[i] != wxT('>'))
                i ++;
            if (i < len && str[i] == wxT('>'))
                i ++;
        }
        else
        {
            str1 += str[i];
            i ++;
        }
    }

    str1.Replace(wxT("&amp;"), wxT("&"));
    str1.Replace(wxT("&lt;"), wxT("<"));
    str1.Replace(wxT("&gt;"), wxT(">"));

    return str1;
}

// Find title for HTML file
wxString ebFindTitle(const wxString& htmlFilename, bool forceFromHeading)
{
    wxString encoding = FileUtilities::FindHtmlEncoding(htmlFilename);
    if (encoding.IsEmpty())
        encoding = wxT("utf-8");
    wxCSConv conv(encoding);

    wxString htmlString;

    // Find the title of the page if possible
    wxTextFile textFile(htmlFilename);
    if (textFile.Open(conv))
    {
        int l;
        for (l = 0; l < (int) textFile.GetLineCount(); l++)
        {
            htmlString += textFile[l];
            htmlString += wxT("\n");
        }

        wxString title;
        if (!forceFromHeading)
            title = ebFindTag(htmlString, wxT("title"));
        if (title.IsEmpty() || title == wxT("$title") /* calibre bug */)
        {
            int j;
            for (j = 1; j < 5; j++)
            {
                wxString tagName(wxString::Format(wxT("h%d"), j));
                title = ebFindTag(htmlString, tagName);
                if (!title.IsEmpty())
                    break;
            }
        }

        if (title.IsEmpty() && forceFromHeading)
        {
            // Fallback to title tag
            title = ebFindTag(htmlString, wxT("title"));
        }
        title.Replace(wxT("&#13;"), wxT(" "));
        title.Replace(wxT("&#160;"), wxT(" "));
        title.Replace(wxT("\n"), wxT(" "));
        title.Trim(true); title.Trim(false);
        // Eliminate extra spaces
        size_t len = title.Length();
        size_t i;
        for (i = 0; i < len; i++)
        {
            if (title[i] == wxT(' '))
            {
                i ++;
                while (i < len && title[i] == wxT(' '))
                {
                    title.Remove(i, 1);
                    len --;
                }
            }
        }

        return title;
    }

    return wxEmptyString;
}

// Return a relative file
wxString ebMakeRelative(const wxString& filename1, const wxString& relativeTo)
{
    wxString filename(filename1);
    if (wxIsAbsolutePath(filename))
    {
        wxFileName fname(filename);
        if (fname.MakeRelativeTo(relativeTo))
        {
            filename = fname.GetFullPath();

            filename.Replace(wxT("\\"), wxT("/"));

            // JACS: this isn't right, we need to maintain ..'s.
#if 0
            if (filename.Find(wxT("..")) != wxNOT_FOUND)
                filename = wxFileNameFromPath(filename1);
#endif
        }
        else
            filename = wxFileNameFromPath(filename1);
    }

    return filename;
}


#if ebUSE_COMPLEX_ATTRIBUTES

/*
 * ebElementInstance
 * A single instance of an element: consists of attribute/value pairs
 */

void ebElementInstance::Init()
{
}

void ebElementInstance::Copy(const ebElementInstance& inst)
{
    m_attributes = inst.m_attributes;
}

bool ebElementInstance::operator==(const ebElementInstance& inst) const
{
    if (m_attributes.GetCount() != inst.m_attributes.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_attributes.GetCount(); i++)
        if (!((*this)[i] == inst[i]))
            return false;

    return true;
}

void ebElementInstance::SetAttributeValue(const wxString& name, const wxString& value, const wxArrayString& choices)
{
    wxVariant* var = FindAttribute(name);
    if (var)
        (*var) = value;
    else
        m_attributes.AddProperty(new EpProperty(name, value));

    if (choices.GetCount() > 0)
    {
        EpProperty* prop = GetProperties().FindProperty(name);
        if (prop)
            prop->SetChoices(choices);
    }
}

wxVariant ebElementInstance::GetAttributeValue(const wxString& name) const
{
    wxVariant* var = FindAttribute(name);
    if (var)
        return *var;
    else
        return wxNullVariant;
}

wxString ebElementInstance::GetAttributeValueString(const wxString& name) const
{
    wxVariant* var = FindAttribute(name);
    if (var && !var->IsNull())
        return var->GetString();
    else
        return wxEmptyString;
}

bool ebElementInstance::RemoveAttribute(size_t i)
{
    m_attributes.DeleteProperty(i);
    return true;
}

bool ebElementInstance::RemoveAttribute(const wxString& name)
{
    m_attributes.DeleteProperty(name);
    return true;
}

wxVariant* ebElementInstance::FindAttribute(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_attributes.GetCount(); i++)
        if (((*this)[i].GetName() == name))
            return (wxVariant*) & GetAttribute(i);

    return NULL;
}

wxVariant* ebElementInstance::FindOrCreateAttribute(const wxString& name)
{
    wxVariant* v = FindAttribute(name);
    if (!v)
    {
        m_attributes.AddProperty(new EpProperty(name, wxString()));
        v = (wxVariant*) & GetAttribute(GetCount()-1);
    }
    return v;
}

WX_DEFINE_OBJARRAY(ebElementInstanceArray);
WX_DEFINE_OBJARRAY(ebElementArray)

/*
 * ebElement
 * A named element, with one or more instances
 */

void ebElement::Init()
{
    ebElementInstance inst;
    inst.SetAttributeValue(wxT("Value"), wxEmptyString);

    m_instances.Add(inst);

    m_enabled = true;
}

void ebElement::Copy(const ebElement& element)
{
    m_instances = element.m_instances;
    m_name = element.m_name;
    m_displayName = element.m_displayName;
    m_enabled = element.m_enabled;
}

bool ebElement::operator==(const ebElement& element) const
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

void ebElement::AddInstance(const ebElementInstance& instance)
{
    m_instances.Add(instance);
}

bool ebElement::RemoveInstance(size_t i)
{
    m_instances.RemoveAt(i);
    return true;
}

// Find an instance with an attribute matching the given value, e.g. id = "author1"
ebElementInstance* ebElement::FindInstance(const wxString& attrName, const wxString& attrValue) const
{
    size_t i;
    for (i = 0; i < m_instances.GetCount(); i++)
    {
        wxVariant* var = m_instances[i].FindAttribute(attrName);
        if (var && var->GetString() == attrValue)
            return & m_instances[i];
    }
    return NULL;
}

// Find an instance from the given array
ebElementInstance* ebElement::FindInstance(ebElementPtrArray& arr, const wxString& attrName, const wxString& attrValue, wxString* elementName)
{
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        ebElementInstance* inst = arr[i]->FindInstance(attrName, attrValue);
        if (inst)
        {
            if (elementName)
                (*elementName) = arr[i]->GetName();
            return inst;
        }
    }
    return NULL;
}

// Create at least one instance
void ebElement::InitializeInstances()
{
    if (GetCount() == 0)
    {
        ebElementInstance inst;
        inst.SetAttributeValue(wxT("Value"), wxEmptyString);
        m_instances.Add(inst);
    }
}

// Get default value (Value of first instance)
wxString ebElement::GetDefaultValue() const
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
wxArrayString ebElement::GetValues() const
{
    wxArrayString values;
    size_t j;
    for (j = 0; j < GetCount(); j++)
    {
        const ebElementInstance& inst = GetInstance(j);
        wxString value(inst.GetAttributeValue(wxT("Value")).GetString());
        if (!value.IsEmpty())
            values.Add(value);
    }

    return values;
}

// Get combined string value from all instances
wxString ebElement::GetCombinedValue(const wxString& separator, bool useAnd) const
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
            value += values[i];

            if (i < (values.GetCount()-1))
            {
                if (i == (values.GetCount()-1) && useAnd)
                    value += wxT(" and ");
                else
                {
                    value += separator;
                    if (separator != wxT("\n"))
                        value += wxT(" ");
                }
            }
        }
        return value;
    }
}

// Get the variant corresponding to the default value
wxVariant* ebElement::GetDefaultValueVariant()
{
    InitializeInstances();

    return GetInstance(0).FindOrCreateAttribute(wxT("Value"));
}

// Set default value (Value of first instance)
void ebElement::SetDefaultValue(const wxString& value)
{
    InitializeInstances();

    GetInstance(0).SetAttributeValue(wxT("Value"), value);
}

// Get the first attribute matching this name
wxString ebElement::GetAttributeValue(const wxString& name) const
{
    size_t j;
    for (j = 0; j < GetCount(); j++)
    {
        const ebElementInstance& inst = GetInstance(j);
        wxString attrValue(inst.GetAttributeValue(name).GetString());
        if (!attrValue.IsEmpty())
            return attrValue;
    }
    return wxEmptyString;
}

// Set the first instance's attribute
void ebElement::SetAttributeValue(const wxString& name, const wxString& value)
{
    if (GetCount() == 0)
        InitializeInstances();

    GetInstance(0).SetAttributeValue(name, value);
}

void ebElement::SetAttributeValueIfNotFound(const wxString& name, const wxString& value)
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        if (!GetInstance(i).FindAttribute(name))
            GetInstance(i).SetAttributeValue(name, value);
    }
}

// Rename the given attribute for all instances, if found
void ebElement::RenameAttributeName(const wxString& oldAttributeName, const wxString& newAttributeName)
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        size_t j;
        for (j = 0; j < GetInstance(i).GetProperties().GetCount(); j++)
        {
            if (GetInstance(i).GetProperty(j)->GetName() == oldAttributeName)
            {
                GetInstance(i).GetProperty(j)->SetName(newAttributeName);
                GetInstance(i).GetProperty(j)->GetVariant().SetName(newAttributeName);
            }
        }
    }
}

// Remove the given attribute
void ebElement::RemoveAttribute(const wxString& attributeName)
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        GetInstance(i).GetProperties().DeleteProperty(attributeName);
    }
}

// Generate XML for this element
wxString ebElement::GenerateXML(const wxString& indent, const wxString& defaultValue, ebBasicInfo* info, ebEpubOptions* options) const
{
    int epubVersion = 2;
    bool initialCapital = options ? options->IsDTB() : false;
    if (options)
        epubVersion = options->GetMajorEpubVersion();

    wxArrayString epubAttributeMappingFrom, epubAttributeMappingTo;
    if (epubVersion > 2)
    {
        epubAttributeMappingFrom.Add(wxT("opf:role"));
        epubAttributeMappingTo.Add(wxT("role"));

        epubAttributeMappingFrom.Add(wxT("opf:file-as"));
        epubAttributeMappingTo.Add(wxT("file-as"));

        //epubAttributeMappingFrom.Add(wxT("xml:lang"));
        //epubAttributeMappingTo.Add(wxT("lang"));
    }

    wxString s;

    if (!GetName().IsEmpty())
    {
        wxString name = GetName();
        wxString nameNoPrefix = name;
        if (nameNoPrefix.Find(wxT(':')) != wxNOT_FOUND)
        {
            nameNoPrefix = nameNoPrefix.AfterFirst(wxT(':'));

            if (initialCapital)
            {
                wxString prefix = name.BeforeFirst(wxT(':'));
                name = prefix + wxT(":") + DataUtilities::MakeTitleCase(nameNoPrefix);
            }
        }

        size_t j;
        for (j = 0; j < GetCount(); j++)
        {
            const ebElementInstance& inst = GetInstance(j);
            if (inst.GetCount() == 0 && (GetName() == wxT("meta") || GetName() == wxT("links")))
            {
                // Don't write empty meta instance
            }
            else
            {
                wxString id = wxString::Format(wxT("%s%d"), nameNoPrefix.c_str(), (int)(j+1));
                wxString foundId = inst.GetAttributeValueString(wxT("id"));
                if (!foundId.IsEmpty())
                    id = foundId;
                wxString lang = inst.GetAttributeValueString(wxT("xml:lang"));
                if (lang.IsEmpty())
                    lang = inst.GetAttributeValueString(wxT("lang"));

                wxString value(inst.GetAttributeValueString(wxT("Value")));
                if (info)
                    value = info->ReplaceKeywords(value);

                if (value.IsEmpty())
                    value = defaultValue;

                value.Trim(true); value.Trim(false);
                if (!value.IsEmpty() || name == wxT("meta") || name == wxT("link"))
                {
                    ebConvertTextToHTML(value);

                    s << indent << wxT("<") << name;

                    if (epubVersion > 2 && name != wxT("meta") && name != wxT("link"))
                    {
                        // NEW: don't write id unless is either "identifier" or there are multiple instances.
                        // It's redundant, and for "dc:language", can interfere with Amazon when using a non-standard
                        // language such as Polish (for some reason).
                        // For dc:identifier, the id is necessary as it's referenced by the package metadata.
                        if ((name == wxT("dc:identifier")) || (inst.GetCount() > 1))
                            s << wxT(" id=\"") << id << wxT("\"");

                        if (!lang.IsEmpty())
                            s << wxT(" xml:lang=\"") << lang << wxT("\"");
                    }

                    if (epubVersion <= 2 || name == wxT("meta") || name == wxT("link"))
                    {
                        size_t i;
                        for (i = 0; i < inst.GetCount(); i++)
                        {
                            wxVariant v(inst.GetAttribute(i));

                            wxString name(v.GetName());
                            wxString attrValue(v.GetString());
                            if (info)
                                attrValue = info->ReplaceKeywords(attrValue);

                            attrValue.Trim(true); attrValue.Trim(false);
                            if (!attrValue.IsEmpty() && name != wxT("Value"))
                            {
                                ebConvertTextToHTML(attrValue);

                                s << wxT(" ") << name << wxT("=\"") << attrValue << wxT("\"");
                            }
                        }
                    }

                    s << wxT(">");

                    s << value;
                    s << wxT("</") << name << wxT(">\n");

                    if (epubVersion > 2 && name != wxT("meta") && name != wxT("link"))
                    {
                        size_t i;
                        for (i = 0; i < inst.GetCount(); i++)
                        {
                            wxVariant v(inst.GetAttribute(i));
                            wxString name(v.GetName());

                            // E.g. opf:role -> role
                            int idx = epubAttributeMappingFrom.Index(name);
                            if (idx != wxNOT_FOUND)
                                name = epubAttributeMappingTo[idx];

                            if (name != wxT("id") && name != wxT("xml:lang") && name != wxT("lang"))
                            {
                                wxString attrValue(v.GetString());
                                if (info)
                                    attrValue = info->ReplaceKeywords(attrValue);

                                attrValue.Trim(true); attrValue.Trim(false);
                                if (!attrValue.IsEmpty() && name != wxT("Value"))
                                {
                                    ebConvertTextToHTML(attrValue);

                                    // TODO: extra attributes e.g. scheme="marc:relators"

                                    // Have this syntax for value/scheme: identifier-type|xsd:string
                                    wxString schemeStr;
                                    if (attrValue.Find(wxT('|')) != wxNOT_FOUND)
                                    {
                                        schemeStr << wxT(" scheme=\"") << attrValue.AfterFirst(wxT('|')) << wxT("\"");
                                        attrValue = attrValue.BeforeFirst(wxT('|'));
                                    }

                                    s << indent << wxT("<meta refines=\"#") << id << wxT("\" property=\"") << name << wxT("\"");
                                    s << schemeStr;
                                    s << wxT(">");
                                    s << attrValue << wxT("</meta>\n");
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return s;
}

// Convert Epub 3 property/Value syntax to Epub 2 name/content syntax
ebElement ebElement::ConvertEpub3ToEpub2() const
{
    ebElement element;
    element.SetName(GetName());
    element.SetDisplayName(GetDisplayName());
    if (GetName() == wxT("link"))
    {
        element.SetName(wxT("meta"));
        element.SetDisplayName(wxT("meta"));
    }
    element.Enable(IsEnabled());
    element.Clear();

    size_t j;
    for (j = 0; j < GetCount(); j++)
    {
        const ebElementInstance& inst = GetInstance(j);
        bool success = false;
        if (GetName() == wxT("link")) // old name was link
        {
            wxString relName = inst.GetAttributeValue(wxT("rel"));
            wxString url = inst.GetAttributeValueString(wxT("href"));
            if (!relName.IsEmpty() && !url.IsEmpty())
            {
                ebElementInstance newInstance;
                newInstance.SetAttributeValue(wxT("name"), relName);
                newInstance.SetAttributeValue(wxT("content"), url);
                element.AddInstance(newInstance);
                success = true;
            }
        }
        else if (inst.GetCount() >= 2)
        {
            wxVariant* propertyAttr = inst.FindAttribute(wxT("property"));
            if (propertyAttr)
            {
                wxVariant* valueAttr = inst.FindAttribute(wxT("Value"));
                if (valueAttr)
                {
                    ebElementInstance newInstance;
                    newInstance.SetAttributeValue(wxT("name"), propertyAttr->GetString());
                    newInstance.SetAttributeValue(wxT("content"), valueAttr->GetString());
                    element.AddInstance(newInstance);
                    success = true;
                }
            }
        }
        if (!success)
            element.AddInstance(inst);
    }

    return element;
}

#endif
    // ebUSE_COMPLEX_ATTRIBUTES

void ebConvertTextToHTML(wxString& str)
{
    // Try to auto-detect HTML
    if (!str.Matches(wxT("*&??;*")) && !str.Matches(wxT("&???;*")))
    //if (!str.Matches(wxT("*&*;*")))
    {
        str.Replace(wxT("&"), wxT("&amp;"));
        str.Replace(wxT("<"), wxT("&lt;"));
        str.Replace(wxT(">"), wxT("&gt;"));
        str.Replace(wxT("\""), wxT("&quot;"));
    }
}

IMPLEMENT_DYNAMIC_CLASS(ebNavMapItem, wxObject)

void ebNavMapItem::Copy(const ebNavMapItem& item)
{
    m_title = item.m_title;
    m_id = item.m_id;
    m_source = item.m_source;
    m_matchedStyle = item.m_matchedStyle;
    m_level = item.m_level;
    m_showInTOC = item.m_showInTOC;
    m_showInNavMap = item.m_showInNavMap;
}

void ebNavMapItem::Init()
{
    m_level = 0;
    m_showInTOC = true;
    m_showInNavMap = true;
}

bool ebNavMapItem::operator==(const ebNavMapItem& item) const
{
    return (
    m_title == item.m_title &&
    m_id == item.m_id &&
    m_source == item.m_source &&
    m_matchedStyle == item.m_matchedStyle &&
    m_level == item.m_level &&
    m_showInTOC == item.m_showInTOC &&
    m_showInNavMap == item.m_showInNavMap
    );
}

WX_DEFINE_OBJARRAY(ebNavMapItemArray)
WX_DEFINE_OBJARRAY(ebNavMapArray)

IMPLEMENT_DYNAMIC_CLASS(ebNavMap, wxObject)

void ebNavMap::Copy(const ebNavMap& map)
{
    m_items = map.m_items;
    m_id = map.m_id;
    m_type = map.m_type;
    m_title = map.m_title;
}

void ebNavMap::Init()
{
}

bool ebNavMap::operator==(const ebNavMap& map) const
{
    if (m_items.GetCount() != map.m_items.GetCount())
        return false;

    if (m_id != map.m_id || m_type != map.m_type || m_title != map.m_title)
        return false;

    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        if (!(m_items[i] == map.m_items[i]))
            return false;
    }

    return true;
}

bool ebNavMap::Load(wxInputStream& stream)
{
    Clear();

    wxDataInputStream dataStream( stream );
    wxDataStreamHelper helper(stream, dataStream);

    int itemCount = 0;

    wxVariant attr;
    while (helper.Read(attr))
    {
        wxString name(attr.GetName());
        ebNavMapItem item;

        if (name == wxT("navmap-item-count"))
            itemCount = (int) attr.GetLong();
        else if (name == wxT("navmap-id"))
            m_id = attr.GetString();
        else if (name == wxT("navmap-type"))
            m_type = attr.GetString();
        else if (name == wxT("navmap-title"))
            m_title = attr.GetString();

        attr.MakeNull();
    }

    int i;
    for (i = 0; i < itemCount; i++)
    {
        ebNavMapItem item;
        while (helper.Read(attr))
        {
            wxString name(attr.GetName());
            
            if (name == wxT("navmap-item-title"))
                item.m_title = attr.GetString();
            else if (name == wxT("navmap-item-id"))
                item.m_id = attr.GetString();
            else if (name == wxT("navmap-item-source"))
                item.m_source = attr.GetString();
            else if (name == wxT("navmap-item-matched-style"))
                item.m_matchedStyle = attr.GetString();
            else if (name == wxT("navmap-item-level"))
                item.m_level = (int) attr.GetLong();
            else if (name == wxT("navmap-item-show-in-toc"))
                item.m_showInTOC = attr.GetBool();
            else if (name == wxT("navmap-item-show-in-navmap"))
                item.m_showInNavMap = attr.GetBool();
            
            attr.MakeNull();
        }

        m_items.Add(item);
    }
       
    return true;
}

bool ebNavMap::Save(wxOutputStream& stream)
{
    wxDataOutputStream dataStream( stream );
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write((long) m_items.GetCount(), wxT("navmap-item-count"));

    if (!m_id.IsEmpty())
        helper.Write(m_id, wxT("navmap-id"));
    if (!m_type.IsEmpty())
        helper.Write(m_type, wxT("navmap-type"));
    if (!m_title.IsEmpty())
        helper.Write(m_title, wxT("navmap-title"));

    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_items.GetCount(); i++)
    {
        const ebNavMapItem& item = m_items[i];

        helper.Write(item.m_title, wxT("navmap-item-title"));
        helper.Write(item.m_id, wxT("navmap-item-id"));
        helper.Write(item.m_source, wxT("navmap-item-source"));
        if (!item.m_matchedStyle.IsEmpty())
            helper.Write(item.m_matchedStyle, wxT("navmap-item-matched-style"));

        helper.Write(item.m_level, wxT("navmap-item-level"));
        helper.Write(item.m_showInTOC, wxT("navmap-item-show-in-toc"));
        helper.Write(item.m_showInNavMap, wxT("navmap-item-show-in-navmap"));
        helper.WriteEnd();
    }

    return true;
}

static ebNavMap* gs_NavMap = NULL;

static int ebNavMap_Sort(ebNavMapItem** item1, ebNavMapItem** item2)
{
    if (gs_NavMap)
        return gs_NavMap->CmpItems(item1, item2);
    else
        return 0;
}

void ebNavMap::Sort()
{
    gs_NavMap = this;

    m_items.Sort(& ebNavMap_Sort);

    gs_NavMap = NULL;
}

int ebNavMap::CmpItems(ebNavMapItem** item1, ebNavMapItem** item2)
{
    wxString value1 = DataUtilities::RemoveAccents((*item1)->m_title);
    wxString value2 = DataUtilities::RemoveAccents((*item2)->m_title);

    value1 = DataUtilities::RemoveUnwantedCharactersForSorting(value1);
    value2 = DataUtilities::RemoveUnwantedCharactersForSorting(value2);

    return wxStricmp(value1, value2);
}

IMPLEMENT_DYNAMIC_CLASS(ebPageMap, wxObject)

void ebPageMap::Copy(const ebPageMap& map)
{
    m_names = map.m_names;
    m_targets = map.m_targets;
}

void ebPageMap::Init()
{
}

bool ebPageMap::operator==(const ebPageMap& map) const
{
    return m_names == map.m_names && m_targets == map.m_targets;
}

// Element templates to make editing metadata easier

WX_DEFINE_OBJARRAY(ebAttributeTemplateArray)
IMPLEMENT_CLASS(ebAttributeTemplate, wxObject)

void ebAttributeTemplate::Copy(const ebAttributeTemplate& templ)
{
    m_name = templ.m_name;
    m_alias = templ.m_alias;
    m_description = templ.m_description;
    m_defaultValue = templ.m_defaultValue;
    m_choices = templ.m_choices;
    m_descriptions = templ.m_descriptions;
}


WX_DEFINE_OBJARRAY(ebAttributeSetArray)
IMPLEMENT_CLASS(ebAttributeSet, wxObject)

void ebAttributeSet::Copy(const ebAttributeSet& set)
{
    m_name = set.m_name;
    m_description = set.m_description;
    m_attributes = set.m_attributes;
}

// Find attribute for an attribute name
int ebAttributeSet::Index(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_attributes.GetCount(); i++)
        if (m_attributes[i].GetName() == name)
            return i;
    return -1;
}

WX_DEFINE_OBJARRAY(ebElementTemplateArray)
IMPLEMENT_CLASS(ebElementTemplate, wxObject)

void ebElementTemplate::Copy(const ebElementTemplate& templ)
{
    m_name = templ.m_name;
    m_description = templ.m_description;
    m_sets = templ.m_sets;
    m_defaultSet = templ.m_defaultSet;
}

// Get all set names
bool ebElementTemplate::GetSetNames(wxArrayString& setNames) const
{
    size_t i;
    for (i = 0; i < m_sets.GetCount(); i++)
        setNames.Add(m_sets[i].GetName());
    return true;
}

// Find set index for a set name
int ebElementTemplate::Index(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_sets.GetCount(); i++)
        if (m_sets[i].GetName() == name)
            return i;
    return -1;
}

// Find all the possible value/description pairs for the given attribute, looking through all sets.
bool ebElementTemplate::FindAllAttributeChoices(const wxString& attrName, wxArrayString& values, wxArrayString& descriptions) const
{
    size_t i;
    for (i = 0; i < m_sets.GetCount(); i++)
    {
        int attrIdx = m_sets[i].Index(attrName);
        if (attrIdx != -1)
        {
            const ebAttributeTemplate& attrTempl = m_sets[i].GetAttributes()[attrIdx];
            size_t j;
            for (j = 0; j < attrTempl.GetChoices().GetCount(); j++)
            {
                if (values.Index(attrTempl.GetChoices()[j]) == -1)
                {
                    values.Add(attrTempl.GetChoices()[j]);
                    descriptions.Add(attrTempl.GetDescriptions()[j]);
                }
            }
        }
    }
    return true;
}

// Does this template have attribute choices for the given attribute name?
bool ebElementTemplate::HasAttributeChoices(const wxString& attrName) const
{
    size_t i;
    for (i = 0; i < m_sets.GetCount(); i++)
    {
        int attrIdx = m_sets[i].Index(attrName);
        if (attrIdx != -1)
        {
            const ebAttributeTemplate& attrTempl = m_sets[i].GetAttributes()[attrIdx];
            if (attrTempl.GetChoices().GetCount() > 0)
                return true;
        }
    }
    return false;
}


IMPLEMENT_CLASS(ebElementTemplates, wxObject)

void ebElementTemplates::Copy(const ebElementTemplates& templates)
{
    m_templates = templates.m_templates;
}

// Find set index for a template name
int ebElementTemplates::Index(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_templates.GetCount(); i++)
        if (m_templates[i].GetName() == name)
            return i;
    return -1;
}

IMPLEMENT_CLASS(ebEpubError, wxObject)

// Initialization
void ebEpubError::Init()
{
    m_lineNumber = 0;
    m_errorLevel = ErrorLevel_Error;
    m_errorSource = ErrorSource_EpubCheck;
    m_locationId = -1;
    m_objectIdx = -1;
    m_relativeRangeStart = -1;
    m_relativeRangeEnd = -1;
    m_contentMismatch = false;
}


void ebEpubError::Copy(const ebEpubError& err)
{
    m_msg = err.m_msg;
    m_untranslatedMsg = err.m_untranslatedMsg;
    m_hint = err.m_hint;
    m_filename = err.m_filename;
    m_projectFilename = err.m_projectFilename;
    m_lineNumber = err.m_lineNumber;
    m_relativeRangeStart = err.m_relativeRangeStart;
    m_relativeRangeEnd = err.m_relativeRangeEnd;
    m_subParagraphAddress = err.m_subParagraphAddress;
    m_data = err.m_data;
    m_content = err.m_content;
    m_context = err.m_context;
    m_contentMismatch = err.m_contentMismatch;
    m_errorLevel = err.m_errorLevel;
    m_errorSource = err.m_errorSource;
    m_locationId = err.m_locationId;
    m_objectIdx = err.m_objectIdx;
    m_actions = err.m_actions;
}

// Adds a suitable prefix, such as WARNING (Kindlegen): to the message.
void ebEpubError::AddPrefix(const wxString& appName, const wxString& customLevelName)
{
    wxASSERT(!m_msg.IsEmpty());
    //wxASSERT(!m_untranslatedMsg.IsEmpty());

    wxString kind;
    if (m_errorLevel == ErrorLevel_Error)
        kind = wxT("ERROR");
    else if (m_errorLevel == ErrorLevel_Warning)
        kind = wxT("WARNING");
    else if (m_errorLevel == ErrorLevel_Detail)
        kind = wxT("TIP");
    else if (m_errorLevel == ErrorLevel_Custom)
    {
        if (!customLevelName.IsEmpty())
            kind = customLevelName;
        else
            kind = wxT("CUSTOM");
    }
    wxASSERT(!kind.IsEmpty());

    wxString app = appName;
    if (app.IsEmpty())
    {
        if (m_errorSource == ErrorSource_EpubCheck)
            app = wxT("EpubCheck");
        else if (m_errorSource == ErrorSource_Kindlegen)
            app = wxT("Kindlegen");
        else
            app = wxTheApp->GetAppName();
    }
    wxASSERT(!app.IsEmpty());

    wxString translated = wxString(wxGetTranslation(kind)) + wxT(" (") + app + wxT("): ");
    wxString untranslated = kind + wxT(" (") + app + wxT("): ");

    m_msg = translated + m_msg;
    if (!m_untranslatedMsg.IsEmpty())
        m_untranslatedMsg = untranslated + m_untranslatedMsg;
}

WX_DEFINE_OBJARRAY(ebEpubErrorArray)

IMPLEMENT_CLASS(ebEpubErrors, wxObject)

void ebEpubErrors::Copy(const ebEpubErrors& errs)
{
    m_filename = errs.m_filename;
    m_errors = errs.m_errors;

    m_hints.Copy(errs.GetHints());
}

void ebEpubErrors::operator+= (const ebEpubErrors& errs)
{
    size_t i;
    for (i = 0; i < errs.m_errors.GetCount(); i++)
        m_errors.Add(errs.m_errors[i]);
}

bool ebEpubErrors::ParseEpubError(ebEpubError& err, const wxString& msg, size_t WXUNUSED(lineNo), const wxArrayString& WXUNUSED(lines))
{
    wxString keyword(wxT("ERROR"));
    long pos = msg.Find(keyword + wxT(":"));
    if (pos == wxNOT_FOUND)
        pos = msg.Find(keyword + wxT("("));    
    err.SetErrorLevel(ebEpubError::ErrorLevel_Error);

    if (pos == wxNOT_FOUND)
    {
        keyword = wxT("FATAL");
        pos = msg.Index(keyword + wxT(":"));
        if (pos == wxNOT_FOUND)
            pos = msg.Index(keyword + wxT("("));
        err.SetErrorLevel(ebEpubError::ErrorLevel_Error);
    }

    if (pos == wxNOT_FOUND)
    {
        keyword = wxT("WARNING");
        pos = msg.Index(keyword + wxT(":"));
        if (pos == wxNOT_FOUND)
            pos = msg.Index(keyword + wxT("("));
        err.SetErrorLevel(ebEpubError::ErrorLevel_Warning);
    }

    if (pos == wxNOT_FOUND)
    {
        keyword = wxT("INFO");
        pos = msg.Index(keyword + wxT(":"));
        if (pos == wxNOT_FOUND)
            pos = msg.Index(keyword + wxT("("));
        err.SetErrorLevel(ebEpubError::ErrorLevel_Detail);
    }

    if (pos != wxNOT_FOUND)
    {
        wxString rest = msg.Mid(pos + keyword.Length());
        rest.Trim(true); rest.Trim(false);

        keyword = keyword + wxT(" (EpubCheck):");

        long p1 = rest.Find(wxT(".epub"));

        if (p1 != wxNOT_FOUND)
        {
            wxString filename = rest.Mid(0, p1+5);
            rest = rest.Mid(p1+5);

            long p2 = rest.Find(wxT(":"));
            if (p2 != wxNOT_FOUND)
            {
                wxString sourceFilename = rest.Mid(0, p2);
                if (!sourceFilename.IsEmpty() && sourceFilename[0] == wxT('/'))
                    sourceFilename = sourceFilename.Mid(1);

                rest = rest.Mid(p2+1);
                wxString lineNumberStr;

                long p3 = sourceFilename.Find(wxT("("));
                long p4 = sourceFilename.Find(wxT(")"));
                if (p3 != wxNOT_FOUND && p4 != wxNOT_FOUND && !sourceFilename.IsEmpty())
                {
                    lineNumberStr = sourceFilename.Mid(p3+1, p4-p3-1);
                    sourceFilename = sourceFilename.Mid(0, p3);

                    err.SetLineNumber(wxAtoi(lineNumberStr));
                }
                else
                    err.SetLineNumber(-1);

                rest.Trim(true); rest.Trim(false);

                // Try to find source filename from error message
                if (sourceFilename.IsEmpty())
                {
                    wxString target = wxT("could not parse ");
                    int parsePos = rest.Find(target);
                    if (parsePos != wxNOT_FOUND)
                    {
                        sourceFilename = rest.Mid(target.Length()).BeforeFirst(wxT(':'));
                    }
                }

                err.SetFilename(sourceFilename);
                if (!lineNumberStr.IsEmpty())
                    err.SetErrorMessage(keyword + wxT(" ") + sourceFilename + wxT("(") + lineNumberStr + wxT("): ") + rest);
                else if (!sourceFilename.IsEmpty())
                    err.SetErrorMessage(keyword + wxT(" ") + sourceFilename + wxT(": ") + rest);
                else
                    err.SetErrorMessage(keyword + wxT(": ") + rest);

                return true;
            }
            else
                return false;
        }
        else
            return false;
    }
    return false;
}

int ebEpubErrors::ParseEpubErrors(const wxArrayString& lines, const wxString& filename, bool clearFirst)
{
    if (clearFirst)
        Clear();

    int errorCount = 0;

    m_filename = filename;

    size_t i;
    for (i = 0; i < lines.GetCount(); i++)
    {
        const wxString& line = lines[i];
        ebEpubError err;
        if (ParseEpubError(err, line, i, lines))
        {
            err.SetErrorSource(ebEpubError::ErrorSource_EpubCheck);
            m_errors.Add(err);

            errorCount ++;
        }
    }

    return errorCount;
}

bool ebEpubErrors::ParseKindlegenError(ebEpubError& err, const wxString& msg, size_t lineNo, const wxArrayString& lines)
{
    bool found = false;
    wxString keyword;

    if (msg.Matches(wxT("*Error(*):*")))
    {
        found = true;
        err.SetErrorLevel(ebEpubError::ErrorLevel_Error);
        keyword = wxT("ERROR (Kindlegen)");
    }
    else if (msg.Matches(wxT("*Warning(*):*")))
    {
        found = true;
        err.SetErrorLevel(ebEpubError::ErrorLevel_Warning);
        keyword = wxT("WARNING (Kindlegen)");
    }

    if (found)
    {
        wxString rest = msg.AfterFirst(wxT(':'));
        rest.Trim(true); rest.Trim(false);

        // The next line is the file name, so get the next line
        if (rest.Matches(wxT("*file :")) && lineNo < lines.GetCount() &&
                ((lines[lineNo+1].Find(wxT("\\")) != wxNOT_FOUND) || (lines[lineNo+1].Find(wxT("/")) != wxNOT_FOUND)))
        {
            rest += wxT(" ");
            wxString f(lines[lineNo+1]);
            f.Replace(wxT("\\"), wxT("/"));
            int idx = f.Find(wxT("OPS/"));
            if (idx != -1)
                f = f.Mid(idx);
            rest += f;
        }

        // We don't find the line number of source for Kindlegen output

        err.SetErrorMessage(keyword + wxT(": ") + rest);
        return true;
    }
    return false;
}

int ebEpubErrors::ParseKindlegenErrors(const wxArrayString& lines, const wxString& filename, bool clearFirst)
{
    if (clearFirst)
        Clear();

    int errorCount = 0;

    m_filename = filename;

    size_t i;
    for (i = 0; i < lines.GetCount(); i++)
    {
        const wxString& line = lines[i];
        ebEpubError err;
        if (ParseKindlegenError(err, line, i, lines))
        {
            err.SetErrorSource(ebEpubError::ErrorSource_Kindlegen);
            m_errors.Add(err);

            errorCount ++;
        }
    }

    return errorCount;
}

// Add a hint
void ebEpubErrors::AddHint(const wxString& match, const wxString& hint, int hintSource)
{
    m_hints.AddHint(match, hint, hintSource);
}

// Find a hint for an error line
//wxString ebEpubErrors::FindHint(const wxString& err, int errorSource) const
wxString ebEpubErrors::FindHint(const ebEpubError& err, int errorSource) const
{
    return m_hints.FindHint(err, errorSource);
}

int ebEpubErrorsCompare(ebEpubError** entry1, ebEpubError** entry2)
{
    return (*entry1)->GetErrorMessage().CmpNoCase((*entry2)->GetErrorMessage());
}

// Sort alphabetically
void ebEpubErrors::SortAlphabetically()
{
    m_errors.Sort(& ebEpubErrorsCompare);
}

void ebEpubErrors::InitHints()
{
    ClearHints();

    // Epubcheck

    AddHint(wxT("*Non-linear content must be reachable*"),           _("If this relates to the book cover, you may need to disable the configuration option 'Exclude cover from reading order'. Previous versions of Epubcheck were more lax about this and Jutoh's advice is now to enable it."));
    AddHint(wxT("*The \"epub:switch\" element is deprecated*"),           _("This element is used to dynamically provide bitmap fallbacks for SVG and MathML drawing objects. To avoid the warning, ensure the configuration option 'Drawing object formats' defines a specific format for each configuration, and not multiple formats."));
    AddHint(wxT("*required attributes missing*"),           _("Some attributes are mandatory in XHTML, such as the alt and src attributes for the img element."));
    AddHint(wxT("*required elements missing*"),             _("Part of the XHTML file is missing, such as the mandatory body tag. Please contact support."));
    AddHint(wxT("*bad value for attribute*"),               _("The attribute value has an invalid form; for example, the id attribute cannot contain spaces or start with a number."));
    AddHint(wxT("*attribute * not allowed at this point*"), _("This element cannot have the attribute you provided. This might happen when using old HTML syntax in XHTML files."));
    AddHint(wxT("*text not allowed here*"),                 _("A tag may be missing."));
    AddHint(wxT("*unknown element * from namespace*"),      _("The element is invalid for this type of file; for example the font tag cannot be used in XHTML files."));
    AddHint(wxT("*element \"a\" from namespace * not allowed in this context*"), _("In Epub, the \"a\" anchor tag should not be used outside a paragraph. However, the syntax can be used for Mobipocket files where it improves navigation behaviour."));
    AddHint(wxT("*element * from namespace * not allowed in this context*"), _("The element should not be used at this point, for example a li tag outside a list."));
    AddHint(wxT("*element type * must be terminated by matching end-tag*"), _("The element wasn't terminated at the correct point."));
    AddHint(wxT("*unfinished element*"),                    _("This element is missing some data that is mandatory. For example, metadata must contain a title element. Check your project metadata in case there are important missing values."));
    AddHint(wxT("*mimetype entry missing or not the first in archive*"), _("Something went wrong in preparing the Epub file. Please contact support."));
    AddHint(wxT("*mimetype contains wrong type*"),          _("Something went wrong in preparing the Epub file. Please contact support."));
    AddHint(wxT("*empty media-type attribute*"),            _("The OPF file contains an invalid specification for the file type. Please contact support."));
    AddHint(wxT("*invalid content for media-type attribute*"), _("The OPF file contains an invalid specification for the file type; it should contain type/subtype separated by a forward slash. Please contact support."));
    AddHint(wxT("*is not a permissible spine media-type*"), _("Only valid OCF content documents can be listed in the spine section."));
    AddHint(wxT("*use of non-registered URI schem* type in href*"), _("The value of href does not have an expected form. This could be because the link was not resolved properly in the original document; repair the link if necessary."));
    AddHint(wxT("*content.opf*The \"id\" attribute does not have a unique value*"), _("When editing metadata, you must make the 'id' attribute unique for each instance of an element. For example, if you have several identifiers for 'Identifier', such as an ISBN and a UUID, use a different id for each kind of identifier."));
    AddHint(wxT("*The \"id\" attribute does not have a unique value*"), _("This attribute should have a unique value."));
    AddHint(wxT("*different playOrder values * that refer to same target*"), _("There are duplicate items in the NCX file with different play orders."));
    AddHint(wxT("*no implementation available for schema language with namespace*"), _("EpubCheck could not initialise properly."));
    AddHint(wxT("*duplicate resource*"),                    _("The same resource is referenced multiple times in the OPF file."));
    AddHint(wxT("*fragment identifier is not defined*"),    _("The bookmark was not found, or EpubCheck stopped parsing the file containing the bookmark, producing a spurious missing identifier message.\
 For example, a duplicate identifier within the same XHTML file can cause EpubCheck to stop finding further bookmarks. Check the file containing the bookmark, right before the bookmark mentioned in the first of these errors. You may be able to fix later errors by fixing earlier ones first."));
    AddHint(wxT("*Fragment identifier is not defined*"),    _("The bookmark was not found, or EpubCheck stopped parsing the file containing the bookmark, producing a spurious missing identifier message.\
 For example, a duplicate identifier within the same XHTML file can cause EpubCheck to stop finding further bookmarks. Check the file containing the bookmark, right before the bookmark mentioned in the first of these errors. You may be able to fix later errors by fixing earlier ones first."));
    AddHint(wxT("*referenced resource missing*"),            wxString(_("The link was badly formed, or refers to a file that doesn't exist within the compiled book.")) + wxT(" ") +
        _("Check if you have images with similar names that differ only by capitalisation. If so, make the names more unique.") + wxT(" ") + _("Or, you can clear the Name field in the properties for each image."));
    AddHint(wxT("*resource could not be found*"),           _("The link was badly formed, or refers to a file that doesn't exist within the compiled book."));                                                            
    AddHint(wxT("*An invalid XML character*"),              _("There was a strange character in your text. Try editing the content at this point and recompiling."));
    AddHint(wxT("*Element type * must be followed by*"),    _("Please examine the XHTML carefully to find the syntax error, such as a stray double-quote."));
    AddHint(wxT("*Use of non-registered URI schema*"),      _("This kind of link is not supported in XHTML. You may have added a link to a local file, which you will need to remove and replace with either a link to a remote web site or to a page in your book."));
    AddHint(wxT("*Open quote is expected for attribute*"),  _("There seems to be some old-style HTML code in here, without quotation marks around attributes."));
    AddHint(wxT("*non-standard image resource*"),           _("This kind of image is not supported in Epub. Please insert PNG, GIF or JPEG instead, or specify conversion to JPEG."));
    AddHint(wxT("*could not parse*"),                       _("There was an error that stopped EpubCheck parsing the file. Subsequent errors might be spurious."));
    AddHint(wxT("*date value*is not valid*"),               _("You need to enter the date in the correct format, as described in the error message."));
    AddHint(wxT("*element \"body\" incomplete*"),           _("You need to enter at least some content in this section."));
    AddHint(wxT("*element \"metadata\" incomplete*"),       _("You forgot to add some important metadata."));
    AddHint(wxT("*value of attribute \"href\" is invalid; must be a URI*"), _("The URL may contain some invalid characters. If the URL is correct, ignore this error."));
    AddHint(wxT("*value of attribute \"xml:lang\" is invalid*"), _("Please correct the language in the project's metadata."));

    AddHint(wxT("*file is over*"),                          _("The file was large and might fail on some mobile ebook readers. Try splitting the section into several parts."));
    AddHint(wxT("*file has no content*"),                   _("The file was empty. Maybe you forgot to write this bit?"));
    AddHint(wxT("*OPS/XHTML file * is missing*"),           _("Oops, a file was missing."));
    AddHint(wxT("*iTunesMetadata.plist*exists in the zip*"), _("iTunes has impolitely inserted this file without asking. Try quitting iTunes and recompiling the file."));
    AddHint(wxT("*element \"a\" not allowed here*"),        _("Your book is optimized for Mobipocket, placing \"a\" tags outside the paragraph in order to reduce formatting glitches when navigating through the book. EpubCheck doesn't like this; please ignore it."));
    AddHint(wxT("*element \"audio\" not allowed anywhere*"),_("EpubCheck doesn't know about media files. If you are targetting an ebook reader that supports it, ignore this error."));
    AddHint(wxT("*element \"video\" not allowed anywhere*"),_("EpubCheck doesn't know about media files. If you are targetting an ebook reader that supports it, ignore this error."));
    AddHint(wxT("*element \"hr\" not allowed here*"),          _("You may have extra text or a hidden line break in the same paragraph as the horizontal rule. The horizontal rule should be the only element in the paragraph. Please contact support if you cannot solve the problem by editing the original content."));
    AddHint(wxT("*element \"*\" not allowed here*"),          _("The application generated bad XHTML. Please contact support if you cannot solve the problem by editing the original content."));
    AddHint(wxT("*hyperlink to resource outside spine*"),   _("You are linking to a document that's not part of the document structure. This may be OK in certain situations, such as linking to a PDF on Apple Books."));
    AddHint(wxT("*hyperlink to non-standard resource*"),    _("You may be using a reader-specific construct that won't work on other readers."));
    AddHint(wxT("*Filename contains spaces*"),             _("Some ereaders cannot cope with file names containing spaces, so you are strongly advised to eliminate them."));
    AddHint(wxT("*File name contains non-ascii characters*"), _("When specifying images and other files, only include simple ASCII characters."));
    AddHint(wxT("*must be an integer*"),                    _("Only integer values are valid in this context."));
    AddHint(wxT("*attribute \"page-map\" not allowed here*"), _("EpubCheck cannot validate the non-standard Adobe page map extension. This may be OK with some distributors and not others."));
    AddHint(wxT("*CSS selector specifies absolute position*"), _("The HTML file has not been specified as fixed layout in the OPF file. If you ensure your project is either fixed layout, or reflowable, but not both, this warning should not occur."));

    AddHint(wxT("*attribute \"value\" not allowed here*"),  _("You have used non-contiguous list numbering, which requires the 'value' attribute to be present even though EpubCheck doesn't like it. You can remove the non-contiguous numbering, or you can put up with the EpubCheck error; but some distributors will reject books that fail EpubCheck."));
    AddHint(wxT("*attribute * not allowed here*"),          _("You or the application may be using incorrect or old HTML syntax for this construct. Try searching for the correct syntax online."));
    AddHint(wxT("* not allowed anywhere*"),                 _("You or the application may be using incorrect or old HTML syntax for this construct. Try searching for the correct syntax online."));
    AddHint(wxT("*This file should not declare in the OPF the propert*: scripted*"),
                                                            _("Do not check the 'JavaScript' option in document properties unless you have JavaScript code in your document."));
    AddHint(wxT("*This file should declare in the OPF the propert*: svg*"),
                                                            _("Check the 'SVG' option in this document's properties."));
    AddHint(wxT("*This file should declare in the OPF the propert*: scripted*"),
                                                            _("Check the 'JavaScript' option in this document's properties."));
    AddHint(wxT("*meta@dtb:uid content * should conform to unique-identifier in content.opf*"),
                                                            _("Check for leading or trailing spaces in your book identifer, or unusual symbols. This can lead to differences between how the identifier is parsed in different contexts."));
    AddHint(wxT("*spine contains multiple references to the manifest item*"),
                                                            _("This may be a side-effect of having duplicate guide types, such as toc."));
    AddHint(wxT("*element \"spine\" missing required attribute \"toc\"*"),
                                                            // NB this is deliberately the same as a hint in jutohmodule.cpp. If we change this, we must change the other.
                                                            _("There is no NavMap (NCX) for the spine to reference. This is OK in Epub 3 but not in Epub 2. Make sure that the configuration option 'Generate NCX' is checked."));
    AddHint(wxT("*Undefined property:*"),
                                                            _("EpubCheck doesn't know about the value of this attribute, which might reflect a problem, or it might be a bug in EpubCheck."));
    AddHint(wxT("*Date value * is not valid*"),
                                                            _("You need to use a date format such as 2016, or 2016-07, or 2016-07-01."));
    AddHint(wxT("*Remote resource reference not allowed; resource must be placed in the OCF.*"), _("Add a remote resource via a media document to avoid this error."));
    
    // Epubcheck 4
    AddHint(wxT("*Re-declaration of reserved prefix*"),
                                                            _("This may be an over-zealous warning. However, you can remove the referenced prefix via the 'Epub package prefix' configuration option."));
    AddHint(wxT("*XHTML Content Document file name*should have the extension '.xhtml'*"),
                                                            _("This is only a warning, but you can suppress it via Project Properties/Options/HTML file extension."));
    AddHint(wxT("*Font-face reference * refers to non-standard font type*"),
                                                            _("Try using an OTF or WOFF font. You may be able to convert your fonts to one of these formats."));
    AddHint(wxT("*is not a valid URI*"),
                                                            _("Check this link for spaces and other problems."));
    AddHint(wxT("*Error while parsing file*"),
                                                            wxString(_("EpubCheck got confused. There may be a duplicate identifier.")) +
                                                            + wxT(" ") + _("See also") + wxT(" KB0174."));
    AddHint(wxT("*The property * should be declared in the OPF file*"),
                                                            wxString(_("You may need to edit the relevant document's properties.")));
    AddHint(wxT("*The property * should be declared in the OPF file*"),
                                                            wxString(_("You may need to edit the relevant document's properties.")));
    AddHint(wxT("*MathML should either have an alt text attribute or annotation-xml child element."),
                                                            wxString(_("Edit the MathML and add alttext=\"\".")));

    // EpubCheck error
    AddHint(wxT("*nav must be in reading order*"),          wxString(_("Your table of contents is out of sync with the order of your project documents. Please rebuild your TOC using Book | Build Table of Contents.")) + wxT(" ") + _("See also") + wxT(" KB0401."));

    AddHint(wxT("*XHTML Content Document file name * should have the extension \".xhtml\".*"),
                                                            wxString(_("Edit your Project Properties and specify xhtml for the HTML file extension.")));

    // Mobipocket/Kindlegen hints. Even if we don't translate the original errors, we can provide a translated hint.

    AddHint(wxT("*Hyperlink not resolved*"),        wxString(_("The hyperlink could not be resolved. Please check the link in the relevant section.")) + wxT(" ") + _("See also") + wxT(" KB0218."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*The table of content* could not be built.*"),
                                                            _("The table of contents could not be built."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*TOC section scope is not included in the parent chapter*"),
                                                            _("Section ordering doesn't match the table of contents ordering. Try rebuilding the table of contents."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*Language not recognized in metadata.*"),
                                                            _("The language was not recognized in the metadata. The dc:Language field is mandatory. Provide a value such as en."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*The maximum book size we support is 650 MB.*"),
                                                            _("The maximum supported book size is 650 MB. Please reduce the size of the book (for example by reducing JPEG quality) and recompile."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*Could not access file.*"),        _("A file could not be accessed."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*Cannot concatenate strings. Incoherent encodings.*"),
                                                            _("Cannot concatenate strings due to mismatched encodings."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*Some hyperlinks could not be resolved.*"),
                                                            _("Some hyperlinks could not be resolved."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*Cover not specified*"),                   _("A cover was not specified. You should provide a cover unless uploading to KDP."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*Cover is too small*"),                    wxString(_("The cover is too small. A size of 600x800 is typical.")) + wxT(" ") +
                                                                     _("Check the size of your cover design background object; you may have several cover designs in your project."),
                                                            ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*media file not found*"),                  _("A media file was not found."), ebEpubError::ErrorSource_Kindlegen);    
    AddHint(wxT("*Guide title is empty.*"),                 wxString(_("The guide title is empty. This may be a result of another error, such as a section scope error.")) +
                                                            wxT(" ") + _("Check that all documents have titles."),
                                                            ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*Failed to add the guide item*"),
        wxString(_("You may have a duplicate guide type such as toc. Check you haven't repeated some documents or guide types.")) + wxT(" ") + _("Also check if you have accidentally created several tables of contents."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*Removing the CSS property: 'max-*"),      _("This warning is harmless. To remove it, clear the configuration options 'Limit images to viewer size' and 'Optimize for iBooks'."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*CSS style specified in content is not supported*"), _("This warning is harmless but you might like to let us know about it."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*Unrecognized language code in dc:Language*"), _("Please use the correct language code, such as 'en' rather than 'English'. Click '...' next to Language in metadata to select a language from a list."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*Invalid or missing XML tag name*"),       _("This might be a problem in custom metadata, custom HTML or custom CSS."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*String conversion was inexact.*"),        _("A harmless warning that occurs when some Unicode characters (such as En Dash, decimal 8211) appear in the navmap. Just ignore this warning."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*W30001: An overlapping subsequent nav point found for the nav point*"), _("Something is wrong with the navigation map. Check that you don't have duplicate bookmarks."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*Fixed layout books must obey the image size guidelines*"), _("You need to reduce the image size, for example by changing your 'Maximum image width' configuration option, by reducing the quality, or by using individual image and text objects instead of pre-rendered text and images."), ebEpubError::ErrorSource_Kindlegen);
    AddHint(wxT("*embedded font included in your source may not render clearly on all Kindle readers"), _("You may need to convert the font or use an alternative."));
    AddHint(wxT("*usage of property: 'position: relative'*"), _("Despite the warning, using a relative position may actually work on some platforms. But exercise caution."));
    AddHint(wxT("*Value specified for CSS property in content is not supported by Kindle readers.*"), _("Check your ebook carefully - this HTML may work on all, some, or no Kindle platforms."));
    AddHint(wxT("*CFF/Type1 (Postscript) embedded font included in your source may not render clearly*"),
        wxString(_("OTF fonts require embedded TrueType information for Kindle. Try using TTF instead.")) + wxT(" ") + _("See also") + wxT(" KB0223."));
    
    // ERROR (Kindlegen): E20006: There are more than one title defined in OPF metadata. But none of them is refined with "title-type" as "main" title. Refer http://idpf.org/epub/30/spec/epub30-publications.html#sec-opf-dctitle for more info. 
    AddHint(wxT("*But none of them is refined with \"title-type\"*"), _("This errors means you have two elements defined in your book title metadata. Click on \"...\" next to \"Book title\" and either delete one of the elements, or add another attribute \"title-type\" to one of them with the value \"main\". Adding an attribute will only fix the problem if you also set \"Epub type\" to 3 in your configuration."), ebEpubError::ErrorSource_Kindlegen);
    
    AddHint(wxT("*E27012: Item or process id already used*"), _("Your book might contain duplicate guide types, such as toc."));

    AddHint(wxT("*"),                                       _("Hm, this error is a new one for us. Please contact support to let us know about it. Thank you!"));

    // AddHint(wxT("**"), wxT(""));
}

IMPLEMENT_CLASS(ebEpubHints, wxObject)

// Copy
void ebEpubHints::Copy(const ebEpubHints& hints)
{
    m_hintMatches = hints.m_hintMatches;
    m_hintDescriptions = hints.m_hintDescriptions;
    m_hintSources = hints.m_hintSources;
}

// Add a hint
void ebEpubHints::AddHint(const wxString& match, const wxString& hint, int hintSource)
{
    m_hintMatches.Add(match);
    m_hintDescriptions.Add(hint);
    m_hintSources.Add(hintSource);
}

// Find a hint for an error line
wxString ebEpubHints::FindHint(const ebEpubError& err, int errorSource) const
{
    return FindHint(err.GetUntranslatedErrorMessage(), err.GetErrorMessage(), errorSource);
}

/// Find a hint for a string
wxString ebEpubHints::FindHint(const wxString& untranslatedText, const wxString& translatedText, int errorSource) const
{
    wxASSERT(m_hintMatches.GetCount() == m_hintDescriptions.GetCount());

    size_t i;
    for (i = 0; i < m_hintMatches.GetCount(); i++)
    {
        if (((errorSource == ebEpubError::ErrorSource_Unknown) || (errorSource == m_hintSources[i])))
        {
            if (!untranslatedText.IsEmpty() && untranslatedText.Matches(m_hintMatches[i]))
                return m_hintDescriptions[i];
            else if (!translatedText.IsEmpty() && translatedText.Matches(m_hintMatches[i]))
                return m_hintDescriptions[i];
        }
    }

    return wxEmptyString;
}

bool ebKindleInfo::operator==(const ebKindleInfo& info) const
{
    return (m_KF7Size == info.m_KF7Size && m_KF8Size == info.m_KF8Size);
}

void ebKindleInfo::Copy(const ebKindleInfo& info)
{
    m_KF7Size = info.m_KF7Size;
    m_KF8Size = info.m_KF8Size;
}

bool ebKindleInfo::ParseKindleInfo(const wxArrayString& log)
{
    size_t i;
    for (i = 0; i < log.GetCount(); i++)
    {
        wxString str(log[i]);
        if (str.Matches(wxT("*Approximate Standard Mobi Deliverable file size*")))
        {
            str = str.Mid(str.Find(wxT("file size")));
            str = str.AfterFirst(wxT(':'));
            str.Trim(true);
            str.Trim(false);
            DataUtilities::TrimLeadingZeroes(str);
            m_KF7Size = str;
        }
        else if (str.Matches(wxT("*Approximate KF8 Deliverable file size*")))
        {
            str = str.Mid(str.Find(wxT("file size")));
            str = str.AfterFirst(wxT(':'));
            str.Trim(true);
            str.Trim(false);
            DataUtilities::TrimLeadingZeroes(str);
            m_KF8Size = str;
        }
    }
    return true;
}

