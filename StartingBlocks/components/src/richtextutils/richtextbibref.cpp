/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextbibref.h
// Purpose:     Bibliographic reference implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2014-12-09
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#if defined(wxHAVE_RICHTEXT2)

#include "wx/sstream.h"
#include "wx/datstrm.h"
#include "wx/arrimpl.cpp"
#include "wx/richtext/richtextstyles.h"
#include "wx/richtext/richtextxml.h"
#include "wx/xml/xml.h"

#include "variantutils/variantutils.h"
#include "richtextutils/richtextodt.h"
#include "richtextutils/richtextbibref.h"
#include "richtextutils/richtextutils.h"
#include "richtextutils/richtexthtml_adv.h"

#include "xmlutils/xmlparser.h"
#include "datautils/datautils.h"
#include "uiutils/messageboxex.h"
#include "uiutils/progressnotifier.h"

#include "wx/arrimpl.cpp"

#define wxRTC_USE_TAGS_FOR_BIBENTRIES 1

IMPLEMENT_CLASS(wxRichTextBibRefFieldTemplate, wxRichTextMultiPurposeFieldTemplate)

void wxRichTextBibRefFieldTemplate::Copy(const wxRichTextBibRefFieldTemplate& obj)
{
    wxRichTextMultiPurposeFieldTemplate::Copy(obj);
}

void wxRichTextBibRefFieldTemplate::Init()
{
    SetName(wxT("bib-ref"));
    SetDisplayName(wxTRANSLATE("Citation"));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), wxT("bib-ref"), wxNullBitmap);
#endif
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextBibRefFieldTemplate::GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int WXUNUSED(flags)) const
{
    // Ignore the image object since it's just a placeholder.
    int parseBehaviour = Parse_NoBracketedContent|Parse_IgnoreObject;

    return parseBehaviour;
}

// Generate HTML at the start of the object
wxString wxRichTextBibRefFieldTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer*, wxRichTextHTMLAdvHandler* htmlHandler) const
{
    // Note that in Jutoh, this is overridden to use Expand and regular HTML generation.

    wxString html;

    wxRichTextBibRef ref;
    ref.CopyFrom(obj);

    wxString url = ref.GetURL();
    wxString citation = ref.GetCitation();
    citation = wxRichTextBufferManipulation::TextToXHTML(citation);
    wxString className;
    wxString citationStyle = richObj->GetProperties().GetProperty(wxT("Citation style"));
    if (!citationStyle.IsEmpty())
        className = htmlHandler->RichTextStyleToHTMLStyleName(citationStyle, wxT("C_"));
    html << wxT("<a");
    if (!className.IsEmpty())
        html << wxT(" class=\"") << className << wxT("\"");
    html << wxT(" href=\"") << url << wxT("\">") << citation << wxT("</a>");

    return html;
}

wxString wxRichTextBibRefFieldTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer*, wxRichTextODTHandler* odtHandler) const
{
    wxString text;
    return text;
}

// Gets the field type information
bool wxRichTextBibRefFieldTemplate::GetFieldTypeInfo(const wxString& fieldType, wxString& displayName, wxString& descr)
{
    displayName = _("Citation");
    descr = _("Bibliographic citation");
    return true;
}

// Gets the properties for a given type, including any values already in the field
bool wxRichTextBibRefFieldTemplate::GetFieldProperties(wxRichTextObject* obj, const wxString& name, wbProperties& properties, const wxRichTextProperties& existingProperties, int flags)
{
    wxRichTextBibRef bib;
    bib.InitStandardFields();
    size_t i;
    for (i = 0; i < bib.GetProperties().GetCount(); i++)
    {
        wxString name = bib.GetProperties().GetProperties()[i].GetName();
        wxArrayString choices;
        wxString editor;
        if (name == wxT("Type"))
        {
            editor = wxT("editablechoice");
            choices = DataUtilities::StringToArray(wxT("article,book,booklet,conference,email,inbook,incollection,inproceedings,journal,manual,mastersthesis,misc,phdthesis,proceedings,techreport,unpublished,www"), wxT(","));
        }

        wbProperty* prop = new wbProperty(
            wxEmptyString, // TODO
            wxVariant(wxEmptyString, name),
            editor, // editor ???
            wxT(""), // group name
            wxT("")); // exclusivity group name

        if (choices.GetCount() > 0)
            prop->SetChoices(choices);

        properties.AddProperty(prop);
    }

    if (obj)
    {
        SetPropertyValues(obj, GetName(), properties);
    }

    return true;
}

// Updates the labels for the field, to change how it looks in the editor
bool wxRichTextBibRefFieldTemplate::AfterFieldEdited(wxRichTextProperties& properties)
{
    wxString fieldType = GetName();
    if (fieldType.IsEmpty())
        return false;

    UpdateFieldValues(fieldType, properties);

    wxString name = fieldType;
    wxString displayName, descr;
    GetFieldTypeInfo(fieldType, displayName, descr);
    
    properties.SetProperty(wxT("FieldObjectNameOverride"), fieldType);

    wxString value;
    
    if (!value.IsEmpty())
        properties.SetProperty(wxT("FieldValueLabel"), value);

    return true;
}

// Updates the value and other dynamic aspects
bool wxRichTextBibRefFieldTemplate::UpdateFieldValues(const wxString& fieldType, wxRichTextProperties& properties)
{
    return true;
}

// Gets the properties for a given type
bool wxRichTextBibRefFieldTemplate::GetFieldProperties(const wxRichTextProperties& existingProperties, wbProperties& properties, wxRichTextBibDBTemplate* dbTempl, bool showAllProperties, const wxString& propertyPrefix)
{
    wxRichTextBibRef bib;
    wxArrayString importantProperties;
    wxArrayString otherProperties;
    wxArrayString typeNames;
    wxArrayString seenFields;
    wxString currentBibType = existingProperties.GetPropertyString(propertyPrefix + wxT("Type"));
    if (dbTempl)
    {
        dbTempl->InitialiseRef(bib);

        typeNames = dbTempl->GetTypeDescriptions().GetTypeNames();

        if (currentBibType.IsEmpty() && typeNames.GetCount() > 0)
            currentBibType = typeNames[0];

        if (!currentBibType.IsEmpty())
        {
            wxRichTextBibTypeDescription* descr = dbTempl->GetTypeDescriptions().Find(currentBibType);
            if (descr)
            {
                importantProperties = descr->GetImportantFields();
                otherProperties = descr->GetOtherFields();
            }
        }
    }

    // Show the important properties first, then others, then
    // finally any of other properties that are set.
    wxArrayString allFields;
    DataUtilities::MergeArrays(allFields, importantProperties);
    if (showAllProperties)
        DataUtilities::MergeArrays(allFields, otherProperties);
    int idx;
    if ((idx = allFields.Index(wxT("Type"))) != wxNOT_FOUND)
        allFields.RemoveAt(idx);
    allFields.Insert(wxT("Type"), 0);
    if ((idx = allFields.Index(wxT("Custom citation"))) != wxNOT_FOUND)
        allFields.RemoveAt(idx);
    allFields.Insert(wxT("Custom citation"), 1);

    size_t i;

    // Check if there are some set properties in neither list
    for (i = 0; i < existingProperties.GetCount(); i++)
    {
        wxString name = existingProperties.GetProperties()[i].GetName();
        if (propertyPrefix.IsEmpty() || name.Find(propertyPrefix) == 0)
        {
            if (!propertyPrefix.IsEmpty())
                name.Replace(propertyPrefix, wxEmptyString);
            if (!existingProperties.GetProperties()[i].IsNull() && !existingProperties.GetProperties()[i].GetString().IsEmpty())
            {
                if (allFields.Index(name) == wxNOT_FOUND && otherProperties.Index(name) == wxNOT_FOUND)
                    allFields.Add(name);
            }
        }
    }

    for (i = 0; i < allFields.GetCount(); i++)
    {
        wxString name = allFields[i];
        wxString descr;
        wxString defaultValue;
        wxArrayString choices;
        if (dbTempl)
        {
            wxRichTextBibFieldTemplate* t = dbTempl->FindFieldDescription(name);
            if (t)
            {
                descr = t->GetDescription();
                choices = DataUtilities::StringToArray(t->GetPossibleValues(), wxT("|"));
                defaultValue = t->GetValue();
            }
        }
        wxString editor;
        if (name == wxT("Type"))
        {
            if (typeNames.GetCount() > 0)
                choices = typeNames;
        }
        if (choices.GetCount() > 0)
            editor = wxT("editablechoice");

        {
            wbProperty* prop = new wbProperty(
                descr,
                wxVariant(defaultValue, name),
                editor, // editor
                wxT(""), // group name
                wxT("")); // exclusivity group name

            if (choices.GetCount() > 0)
                prop->SetChoices(choices);

            properties.AddProperty(prop);
        }        
    }

    return true;
}

// Is this field a link (cross-reference)?
bool wxRichTextBibRefFieldTemplate::IsXRef(wxRichTextObject* WXUNUSED(obj))
{
    return true;
}

// Get the link for this field
wxString wxRichTextBibRefFieldTemplate::GetXRef(wxRichTextObject* obj)
{
    // If we're outputting special formatting for ODT, we don't want to
    // find that there's no bookmark for this URL, so make the URL empty.
    if (GetGlobalProperties().FindPropertyValueBool(wxT("NoExpansion")))
        return wxEmptyString;
    else
        return obj->GetProperties().GetPropertyString(wxT("URL"));
}

// Set the link for this field
void wxRichTextBibRefFieldTemplate::SetXRef(wxRichTextObject* obj, const wxString& xref)
{
    obj->GetProperties().SetProperty(wxT("URL"), xref);
}

// wxRichTextBibRef

WX_DEFINE_OBJARRAY(wxRichTextBibRefArray);

void wxRichTextBibRef::Init()
{
    m_citationNumber = 0;
}

bool wxRichTextBibRef::operator ==(const wxRichTextBibRef& info) const
{
    return (m_citation == info.m_citation) &&
           (m_citationPrefix == info.m_citationPrefix) &&
           (m_citationPostfix == info.m_citationPostfix) &&
           (m_chapter == info.m_chapter) &&
           (m_bibBookmark == info.m_bibBookmark) &&
           (m_url == info.m_url) &&
           (m_citationNumber == info.m_citationNumber) &&
           (m_properties == info.m_properties);
}

void wxRichTextBibRef::Copy(const wxRichTextBibRef& info)
{
    m_properties = info.m_properties;
    m_citation = info.m_citation;
    m_citationPrefix = info.m_citationPrefix;
    m_citationPostfix = info.m_citationPostfix;
    m_chapter = info.m_chapter;
    m_bibBookmark = info.m_bibBookmark;
    m_citationNumber = info.m_citationNumber;
    m_url = info.m_url;
}

void wxRichTextBibRef::Merge(const wxRichTextBibRef& info)
{
    size_t i;
    for (i = 0; i < info.GetProperties().GetCount(); i++)
    {
        const wxVariant& otherProp = info.GetProperties()[i];
        if (!otherProp.IsNull() || !otherProp.GetString().IsEmpty())
            GetProperties().SetProperty(otherProp);
    }
}

bool wxRichTextBibRef::Write(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper)
{
    helper.Write((int) GetProperties().GetCount(), wxT("property-count"));
    helper.Write(m_citation, wxT("citation"));
    helper.Write(m_citationPrefix, wxT("citation-prefix"));
    helper.Write(m_citationPostfix, wxT("citation-postfix"));
    helper.Write(m_chapter, wxT("chapter-title"));
    helper.Write(m_bibBookmark, wxT("bookmark"));
    helper.Write(m_url, wxT("url"));
    helper.Write(m_citationNumber, wxT("citation-number"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < GetProperties().GetCount(); i++)
    {
        helper.Write(GetProperties().GetProperties()[i]);
    }

    return true;
}

bool wxRichTextBibRef::Read(wxInputStream& stream, wxDataInputStream& dataStream, wxDataStreamHelper& helper)
{
    int propertyCount = 0;
    wxVariant v;
    while (helper.Read(v))
    {
        wxString name(v.GetName());
        if (name == wxT("property-count"))
            propertyCount = v.GetInteger();
        else if (name == wxT("citation"))
            m_citation = v.GetString();
        else if (name == wxT("citation-prefix"))
            m_citationPrefix = v.GetString();
        else if (name == wxT("citation-postfix"))
            m_citationPostfix = v.GetString();
        else if (name == wxT("chapter-title"))
            m_chapter = v.GetString();
        else if (name == wxT("bookmark"))
            m_bibBookmark = v.GetString();
        else if (name == wxT("url"))
            m_url = v.GetString();
        else if (name == wxT("citation-number"))
            m_citationNumber = v.GetInteger();
        v.MakeNull();
    }

    int i;
    for (i = 0; i < propertyCount; i++)
    {
        helper.Read(v);
        GetProperties().SetProperty(v);

        v.MakeNull();
    }

    return true;
}

void wxRichTextBibRef::SetProperty(const wxString& name, const wxString& value)
{
    m_properties.SetProperty(name, value);
}

void wxRichTextBibRef::InitStandardFields()
{
    // SUPERCEDED BY EXPLICIT FIELD REPRESENTATION
    SetProperty(wxT("Short name"));
    SetProperty(wxT("Type"));
    SetProperty(wxT("Author"));
    SetProperty(wxT("Title"));
    SetProperty(wxT("Year"));
    SetProperty(wxT("Month"));
    SetProperty(wxT("Publisher"));
    SetProperty(wxT("Address"));
    SetProperty(wxT("Standard number"));
    SetProperty(wxT("Chapter"));
    SetProperty(wxT("Pages"));
    SetProperty(wxT("Editor"));
    SetProperty(wxT("Edition"));
    SetProperty(wxT("Book title"));
    SetProperty(wxT("Volume"));
    SetProperty(wxT("Publication type"));
    SetProperty(wxT("Organisation"));
    SetProperty(wxT("Institution"));
    SetProperty(wxT("University"));
    SetProperty(wxT("Report type"));
    SetProperty(wxT("Journal"));
    SetProperty(wxT("Series"));
    SetProperty(wxT("Annotation"));
    SetProperty(wxT("Note"));
    SetProperty(wxT("URL"));
    SetProperty(wxT("User-defined 1"));
    SetProperty(wxT("User-defined 2"));
    SetProperty(wxT("User-defined 3"));
    SetProperty(wxT("User-defined 4"));
    SetProperty(wxT("User-defined 5"));
}

// Gets a mapping between wxRTC property names and ODT names for bibliographic references

#define ADD_ODT_MAPPING(rtcName, odtName) { rtcNames.Add(rtcName); odtNames.Add(odtName); }
#define ADD_DOCX_MAPPING(rtcName, docxName) { rtcNames.Add(rtcName); docxNames.Add(docxName); }
#define ADD_BIB_MAPPING(rtcName, bibName) { rtcNames.Add(rtcName); bibNames.Add(bibName); }

void wxRichTextBibRef::GetODTMapping(wxArrayString& rtcNames, wxArrayString& odtNames)
{
    ADD_ODT_MAPPING(wxT("Short name"), wxT("identifier"));
    ADD_ODT_MAPPING(wxT("Author"), wxT("author"));
    ADD_ODT_MAPPING(wxT("Type"), wxT("bibliography-type"));
    ADD_ODT_MAPPING(wxT("Address"), wxT("address"));
    ADD_ODT_MAPPING(wxT("Annotation"), wxT("annote"));
    ADD_ODT_MAPPING(wxT("Book title"), wxT("booktitle"));
    ADD_ODT_MAPPING(wxT("Chapter"), wxT("chapter"));
    ADD_ODT_MAPPING(wxT("Edition"), wxT("edition"));
    ADD_ODT_MAPPING(wxT("Editor"), wxT("editor"));
    ADD_ODT_MAPPING(wxT("Publication type"), wxT("howpublished"));
    ADD_ODT_MAPPING(wxT("Institution"), wxT("institution"));
    ADD_ODT_MAPPING(wxT("Journal"), wxT("journal"));
    ADD_ODT_MAPPING(wxT("Month"), wxT("month"));
    ADD_ODT_MAPPING(wxT("Note"), wxT("note"));
    ADD_ODT_MAPPING(wxT("Issue"), wxT("number"));
    ADD_ODT_MAPPING(wxT("Organisation"), wxT("organizations"));
    ADD_ODT_MAPPING(wxT("Pages"), wxT("pages"));
    ADD_ODT_MAPPING(wxT("Publisher"), wxT("publisher"));
    ADD_ODT_MAPPING(wxT("University"), wxT("school"));
    ADD_ODT_MAPPING(wxT("Series"), wxT("series"));
    ADD_ODT_MAPPING(wxT("Title"), wxT("title"));
    ADD_ODT_MAPPING(wxT("Report type"), wxT("report-type"));
    ADD_ODT_MAPPING(wxT("Volume"), wxT("volume"));
    ADD_ODT_MAPPING(wxT("Year"), wxT("year"));
    ADD_ODT_MAPPING(wxT("URL"), wxT("url"));
    ADD_ODT_MAPPING(wxT("User-defined 1"), wxT("custom1"));
    ADD_ODT_MAPPING(wxT("User-defined 2"), wxT("custom2"));
    ADD_ODT_MAPPING(wxT("User-defined 3"), wxT("custom3"));
    ADD_ODT_MAPPING(wxT("User-defined 4"), wxT("custom4"));
    ADD_ODT_MAPPING(wxT("User-defined 5"), wxT("custom5"));
    ADD_ODT_MAPPING(wxT("Standard number"), wxT("isbn"));
}

// Gets a mapping between wxRTC bib type values and ODT type values
void wxRichTextBibRef::GetODTTypeMapping(wxArrayString& rtcNames, wxArrayString& odtNames)
{
    ADD_ODT_MAPPING(wxT("Article"), wxT("article"));
    ADD_ODT_MAPPING(wxT("Book"), wxT("book"));
    ADD_ODT_MAPPING(wxT("Brochure"), wxT("booklet"));
    ADD_ODT_MAPPING(wxT("Article in conference proceedings"), wxT("conference"));
    ADD_ODT_MAPPING(wxT("Email"), wxT("email"));
    ADD_ODT_MAPPING(wxT("Book excerpt"), wxT("inbook"));
    ADD_ODT_MAPPING(wxT("In collection"), wxT("incollection"));
    ADD_ODT_MAPPING(wxT("Journal"), wxT("journal"));
    ADD_ODT_MAPPING(wxT("Technical documentation"), wxT("manual"));
    ADD_ODT_MAPPING(wxT("Thesis"), wxT("mastersthesis"));
    ADD_ODT_MAPPING(wxT("Miscellaneous"), wxT("misc"));
    ADD_ODT_MAPPING(wxT("Dissertation"), wxT("phdthesis"));
    ADD_ODT_MAPPING(wxT("Conference proceedings"), wxT("proceedings"));
    ADD_ODT_MAPPING(wxT("Research report"), wxT("techreport"));
    ADD_ODT_MAPPING(wxT("Unpublished"), wxT("unpublished"));
    ADD_ODT_MAPPING(wxT("Web site"), wxT("www"));

    // These are not ODT but might be used if exporting to ODT and then importing.
    ADD_ODT_MAPPING(wxT("Electronic source"), wxT("electronicsource"));
    ADD_ODT_MAPPING(wxT("Art"), wxT("art"));
    ADD_ODT_MAPPING(wxT("Sound recording"), wxT("soundrecording"));
    ADD_ODT_MAPPING(wxT("Performance"), wxT("performance"));
    ADD_ODT_MAPPING(wxT("Film"), wxT("film"));
    ADD_ODT_MAPPING(wxT("Interview"), wxT("interview"));
    ADD_ODT_MAPPING(wxT("Patent"), wxT("patent"));
    ADD_ODT_MAPPING(wxT("Case"), wxT("case"));
}

// Gets a mapping between wxRTC property names and DOCX names for bibliographic references
void wxRichTextBibRef::GetDOCXMapping(wxArrayString& rtcNames, wxArrayString& docxNames)
{
    ADD_DOCX_MAPPING(wxT("Short name"), wxT("Tag"));
    ADD_DOCX_MAPPING(wxT("Type"), wxT("SourceType"));
    ADD_DOCX_MAPPING(wxT("Author"), wxT("Author"));
    ADD_DOCX_MAPPING(wxT("Title"), wxT("Title"));
    ADD_DOCX_MAPPING(wxT("Day"), wxT("Day"));
    ADD_DOCX_MAPPING(wxT("Month"), wxT("Month"));
    ADD_DOCX_MAPPING(wxT("Year"), wxT("Year"));
    ADD_DOCX_MAPPING(wxT("Publisher"), wxT("Publisher"));
    ADD_DOCX_MAPPING(wxT("Standard number"), wxT("StandardNumber"));
    ADD_DOCX_MAPPING(wxT("Chapter"), wxT("ChapterNumber"));
    ADD_DOCX_MAPPING(wxT("Pages"), wxT("Pages"));
    ADD_DOCX_MAPPING(wxT("Editor"), wxT("Editor"));
    ADD_DOCX_MAPPING(wxT("Edition"), wxT("Edition"));
    ADD_DOCX_MAPPING(wxT("Book title"), wxT("BookTitle"));
    ADD_DOCX_MAPPING(wxT("Volume"), wxT("Volume"));
    ADD_DOCX_MAPPING(wxT("Institution"), wxT("Institution"));
    ADD_DOCX_MAPPING(wxT("Report type"), wxT("ThesisType"));
    ADD_DOCX_MAPPING(wxT("Journal"), wxT("JournalName"));
    ADD_DOCX_MAPPING(wxT("Journal"), wxT("PeriodicalTitle"));
    ADD_DOCX_MAPPING(wxT("Note"), wxT("Comments"));
    ADD_DOCX_MAPPING(wxT("URL"), wxT("URL"));
    ADD_DOCX_MAPPING(wxT("Abbreviated case number"), wxT("AbbreviatedCaseNumber"));
    ADD_DOCX_MAPPING(wxT("Album title"), wxT("AlbumTitle"));
    ADD_DOCX_MAPPING(wxT("Artist"), wxT("Artist"));
    ADD_DOCX_MAPPING(wxT("Book author"), wxT("BookAuthor"));
    ADD_DOCX_MAPPING(wxT("Broadcaster"), wxT("Broadcaster"));
    ADD_DOCX_MAPPING(wxT("Broadcast title"), wxT("BroadcastTitle"));
    ADD_DOCX_MAPPING(wxT("Case number"), wxT("CaseNumber"));
    ADD_DOCX_MAPPING(wxT("City"), wxT("City"));
    ADD_DOCX_MAPPING(wxT("Compiler"), wxT("Compiler"));
    ADD_DOCX_MAPPING(wxT("Composer"), wxT("Composer"));
    ADD_DOCX_MAPPING(wxT("Conductor"), wxT("Conductor"));
    ADD_DOCX_MAPPING(wxT("Conference name"), wxT("ConferenceName"));
    ADD_DOCX_MAPPING(wxT("Corporate author"), wxT("Corporate"));
    ADD_DOCX_MAPPING(wxT("Counsel"), wxT("Counsel"));
    ADD_DOCX_MAPPING(wxT("Country/Region"), wxT("CountryRegion"));
    ADD_DOCX_MAPPING(wxT("Court"), wxT("Court"));
    ADD_DOCX_MAPPING(wxT("Day accessed"), wxT("DayAccessed"));
    ADD_DOCX_MAPPING(wxT("Department"), wxT("Department"));
    ADD_DOCX_MAPPING(wxT("Director"), wxT("Director"));
    ADD_DOCX_MAPPING(wxT("Distributor"), wxT("Distributor"));
    ADD_DOCX_MAPPING(wxT("DOI"), wxT("DOI"));
    ADD_DOCX_MAPPING(wxT("Internet site title"), wxT("InternetSiteTitle"));
    ADD_DOCX_MAPPING(wxT("Interviewee"), wxT("Interviewee"));
    ADD_DOCX_MAPPING(wxT("Interviewer"), wxT("Interviewer"));
    ADD_DOCX_MAPPING(wxT("Inventor"), wxT("Inventor"));
    ADD_DOCX_MAPPING(wxT("Issue"), wxT("Issue"));
    ADD_DOCX_MAPPING(wxT("Medium"), wxT("Medium"));
    ADD_DOCX_MAPPING(wxT("Month accessed"), wxT("MonthAccessed"));
    ADD_DOCX_MAPPING(wxT("Number of volumes"), wxT("NumberVolumes"));
    ADD_DOCX_MAPPING(wxT("Patent number"), wxT("PatentNumber"));
    ADD_DOCX_MAPPING(wxT("Patent type"), wxT("Type"));
    ADD_DOCX_MAPPING(wxT("Performer"), wxT("Performer"));
    ADD_DOCX_MAPPING(wxT("Producer"), wxT("ProducerName"));
    ADD_DOCX_MAPPING(wxT("Production company"), wxT("ProductionCompany"));
    ADD_DOCX_MAPPING(wxT("Publication title"), wxT("PublicationTitle"));
    ADD_DOCX_MAPPING(wxT("Recording number"), wxT("RecordingNumber"));
    ADD_DOCX_MAPPING(wxT("Reporter"), wxT("Reporter"));
    ADD_DOCX_MAPPING(wxT("Short title"), wxT("ShortTitle"));
    ADD_DOCX_MAPPING(wxT("State/Province"), wxT("StateProvince"));
    ADD_DOCX_MAPPING(wxT("Station"), wxT("Station"));
    ADD_DOCX_MAPPING(wxT("Theater"), wxT("Theater"));
    ADD_DOCX_MAPPING(wxT("Translator"), wxT("Translator"));
    ADD_DOCX_MAPPING(wxT("Version"), wxT("Version"));
    ADD_DOCX_MAPPING(wxT("Writer"), wxT("Writer"));
    ADD_DOCX_MAPPING(wxT("Year accessed"), wxT("YearAccessed"));
}

// Gets a mapping between wxRTC bib type values and DOCX type values
void wxRichTextBibRef::GetDOCXTypeMapping(wxArrayString& rtcNames, wxArrayString& docxNames)
{
    ADD_DOCX_MAPPING(wxT("Book"), wxT("book"));
    ADD_DOCX_MAPPING(wxT("Book excerpt"), wxT("book section"));
    ADD_DOCX_MAPPING(wxT("Article"), wxT("journal article"));
    ADD_DOCX_MAPPING(wxT("Article"), wxT("article in a periodical"));
    ADD_DOCX_MAPPING(wxT("Conference proceedings"), wxT("conference proceedings"));
    ADD_DOCX_MAPPING(wxT("Research report"), wxT("report"));
    ADD_DOCX_MAPPING(wxT("Web site"), wxT("web site"));
    ADD_DOCX_MAPPING(wxT("Web site"), wxT("document from web site"));
    ADD_DOCX_MAPPING(wxT("Electronic source"), wxT("electronic dource"));
    ADD_DOCX_MAPPING(wxT("Art"), wxT("art"));
    ADD_DOCX_MAPPING(wxT("Sound recording"), wxT("sound recording"));
    ADD_DOCX_MAPPING(wxT("Performance"), wxT("performance"));
    ADD_DOCX_MAPPING(wxT("Film"), wxT("film"));
    ADD_DOCX_MAPPING(wxT("Interview"), wxT("interview"));
    ADD_DOCX_MAPPING(wxT("Patent"), wxT("patent"));
    ADD_DOCX_MAPPING(wxT("Case"), wxT("case"));
    ADD_DOCX_MAPPING(wxT("Miscellaneous"), wxT("miscellaneous"));
}

// Gets a mapping between wxRTC property names and BibTex fields for bibliographic references
// See http://en.wikipedia.org/wiki/BibTeX
void wxRichTextBibRef::GetBibtexMapping(wxArrayString& rtcNames, wxArrayString& bibNames)
{
    ADD_BIB_MAPPING(wxT("Address"), wxT("address"));
    ADD_BIB_MAPPING(wxT("Annotation"), wxT("annote"));
    ADD_BIB_MAPPING(wxT("Author"), wxT("author"));
    ADD_BIB_MAPPING(wxT("Book title"), wxT("booktitle"));
    ADD_BIB_MAPPING(wxT("Chapter"), wxT("chapter"));
    ADD_BIB_MAPPING(wxT("Crossref"), wxT("crossref")); // Not in Jutoh
    ADD_BIB_MAPPING(wxT("DOI"), wxT("doi"));
    ADD_BIB_MAPPING(wxT("Edition"), wxT("edition"));
    ADD_BIB_MAPPING(wxT("Eprint"), wxT("eprint")); // Not in Jutoh
    ADD_BIB_MAPPING(wxT("Publication type"), wxT("howpublished"));
    ADD_BIB_MAPPING(wxT("Institution"), wxT("institution"));
    ADD_BIB_MAPPING(wxT("Journal"), wxT("journal"));
    ADD_BIB_MAPPING(wxT(""), wxT("key")); // Not in Jutoh
    ADD_BIB_MAPPING(wxT("Month"), wxT("month"));
    ADD_BIB_MAPPING(wxT("Note"), wxT("note"));
    ADD_BIB_MAPPING(wxT("Issue"), wxT("number"));
    ADD_BIB_MAPPING(wxT("Organisation"), wxT("organisation"));
    ADD_BIB_MAPPING(wxT("Pages"), wxT("pages"));
    ADD_BIB_MAPPING(wxT("Publisher"), wxT("publisher"));
    ADD_BIB_MAPPING(wxT("University"), wxT("school"));
    ADD_BIB_MAPPING(wxT("Series"), wxT("series"));
    ADD_BIB_MAPPING(wxT("Title"), wxT("title"));
    ADD_BIB_MAPPING(wxT(""), wxT("type")); // Not in Jutoh
    ADD_BIB_MAPPING(wxT("URL"), wxT("url"));
    ADD_BIB_MAPPING(wxT("Volume"), wxT("volume"));
    ADD_BIB_MAPPING(wxT("Year"), wxT("year"));
}

// Gets a mapping between wxRTC types and BibTex types
// http://en.wikipedia.org/wiki/BibTeX
void wxRichTextBibRef::GetBibtexTypeMapping(wxArrayString& rtcNames, wxArrayString& bibNames)
{
    ADD_BIB_MAPPING(wxT("Article"), wxT("article"));
    ADD_BIB_MAPPING(wxT("Book"), wxT("book"));
    ADD_BIB_MAPPING(wxT("Brochure"), wxT("booklet"));
    ADD_BIB_MAPPING(wxT("Article in conference proceedings"), wxT("conference"));
    ADD_BIB_MAPPING(wxT("Book excerpt"), wxT("inbook"));
    ADD_BIB_MAPPING(wxT("In collection"), wxT("incollection"));
    ADD_BIB_MAPPING(wxT("Article in conference proceedings"), wxT("inproceedings"));
    ADD_BIB_MAPPING(wxT("Technical documentation"), wxT("manual"));
    ADD_BIB_MAPPING(wxT("Thesis"), wxT("mastersthesis"));
    ADD_BIB_MAPPING(wxT("Miscellaneous"), wxT("misc"));
    ADD_BIB_MAPPING(wxT("Dissertation"), wxT("phdthesis"));
    ADD_BIB_MAPPING(wxT("Conference proceedings"), wxT("proceedings"));
    ADD_BIB_MAPPING(wxT("Research report"), wxT("techreport"));
    ADD_BIB_MAPPING(wxT("Unpublished"), wxT("unpublished"));
}

void wxRichTextBibRef::CopyTo(wxRichTextSpecialObject& obj)
{
    obj.SetProperty(wxT("Citation"), m_citation);
    obj.SetProperty(wxT("CitationPrefix"), m_citationPrefix);
    obj.SetProperty(wxT("CitationPostfix"), m_citationPostfix);
    obj.SetProperty(wxT("Bookmark"), m_bibBookmark);
    obj.SetProperty(wxT("Chapter"), m_chapter);
    obj.SetProperty(wxT("URL"), m_url);

    size_t i;
    for (i = 0; i < GetProperties().GetCount(); i++)
    {
        wxString name = GetProperties().GetProperties()[i].GetName();
        name = wxString(wxT("Field-")) + name;
        obj.SetProperty(name, GetProperties().GetProperties()[i].GetString());
    }
}

void wxRichTextBibRef::CopyTo(wxRichTextProperties& properties)
{
    wxRichTextSpecialObject obj;
    CopyTo(obj);
    obj.CopyTo(properties);
}

// Add Field- prefixes
void wxRichTextBibRef::AddFieldPrefixes(wxRichTextProperties& fieldProps)
{
    size_t i;
    for (i = 0; i < fieldProps.GetProperties().GetCount(); i++)
    {
        fieldProps.GetProperties()[i].SetName(wxString(wxT("Field-")) + fieldProps.GetProperties()[i].GetName());
    }
}

void wxRichTextBibRef::CopyFrom(wxRichTextSpecialObject& obj)
{
    SetCitation(obj.GetProperty(wxT("Citation")));
    SetCitationPrefix(obj.GetProperty(wxT("CitationPrefix")));
    SetCitationPostfix(obj.GetProperty(wxT("CitationPostfix")));
    SetBibBookmark(obj.GetProperty(wxT("Bookmark")));
    SetChapterTitle(obj.GetProperty(wxT("Chapter")));
    SetURL(obj.GetProperty(wxT("URL")));

    size_t i;
    for (i = 0; i < obj.GetProperties().GetCount(); i++)
    {
        wxString name = obj.GetProperties().GetProperty(i)->GetName();
        if (name.Find(wxT("Field-")) == 0)
        {
            name.Replace(wxT("Field-"), wxEmptyString);
            SetProperty(name, obj.GetProperties().GetProperty(i)->GetValue());
        }
    }
}

void wxRichTextBibRef::CopyFrom(wxRichTextProperties& properties)
{
    wxRichTextSpecialObject obj;
    obj.CopyFrom(properties);
    CopyFrom(obj);
}

void wxRichTextBibRef::InitTestData()
{
    size_t i;
    for (i = 0; i < GetProperties().GetCount(); i++)
    {
        wxVariant& var = GetProperties()[i];
        if (var.GetName() == wxT("Short name"))
            var = wxT("Smart2015");
        else if (var.GetName() == wxT("Author"))
            var = wxT("Julian Smart");
        else if (var.GetName() == wxT("Title"))
            var = wxT("Creating Great Ebooks with Jutoh");
        else if (var.GetName() == wxT("Publisher"))
            var = wxT("Anthemion");
        else if (var.GetName() == wxT("City"))
            var = wxT("Edinburgh");
    }
}

// wxRichTextBibRefDB

WX_DEFINE_OBJARRAY(wxRichTextBibRefDBArray);

bool wxRichTextBibRefDB::operator ==(const wxRichTextBibRefDB& info) const
{
    if (m_bibrefs.GetCount() != info.m_bibrefs.GetCount())
        return false;

    if (m_name != info.m_name)
        return false;

    size_t i;
    for (i = 0; i < m_bibrefs.GetCount(); i++)
    {
        if (!(m_bibrefs[i] == info.m_bibrefs[i]))
            return false;
    }

    if (!(m_template == info.m_template))
        return false;
    
    return true;
}

void wxRichTextBibRefDB::Copy(const wxRichTextBibRefDB& info)
{
    m_bibrefs = info.m_bibrefs;
    m_template = info.m_template;
    m_name = info.m_name;
}

bool wxRichTextBibRefDB::Write(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((int) m_bibrefs.GetCount(), wxT("bibref-count"));
    helper.Write(m_name, wxT("name"));
    helper.Write(!m_template.IsNull(), wxT("use-template"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_bibrefs.GetCount(); i++)
        m_bibrefs[i].Write(stream, dataStream, helper);

    if (!m_template.IsNull())
        m_template.Write(stream);

    return true;
}

bool wxRichTextBibRefDB::Read(wxInputStream& stream)
{
    m_bibrefs.Clear();
    int bibCount = 0;
    bool useTemplate = false;
    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant v;
    while (helper.Read(v))
    {
        wxString name(v.GetName());
        if (name == wxT("bibref-count"))
            bibCount = v.GetInteger();
        else if (name == wxT("name"))
            m_name = v.GetString();
        else if (name == wxT("use-template"))
            useTemplate = v.GetBool();
        v.MakeNull();
    }

    int i;
    for (i = 0; i < bibCount; i++)
    {
        wxRichTextBibRef ref;
        ref.Read(stream, dataStream, helper);
        m_bibrefs.Add(ref);
    }

    if (useTemplate)
        m_template.Read(stream);

    return true;
}

void wxRichTextBibRefDB::Init()
{
}

int wxRichTextBibRefDB::FindByShortName(const wxString& name)
{
    int i;
    for (i = 0; i < (int) m_bibrefs.GetCount(); i++)
    {
        wxRichTextBibRef& ref = m_bibrefs[i];
        if (ref.GetProperty(wxT("Short name")) == name)
            return i;
    }
    return -1;
}

// Parse a DOCX bibliography enclosed in b:Sources tags
bool wxRichTextBibRefDB::ParseDOCXBibliography(wxXmlDocument* doc, wxString& log)
{
    wxXmlNode* node = doc->GetRoot();
    while (node)
    {
        if (node->GetName() == wxT("b:Sources"))
        {
            wxXmlNode* sourcesNode = node->GetChildren();
            while (sourcesNode)
            {
                if (sourcesNode->GetName() == wxT("b:Source"))
                {
                    wxRichTextBibRef bib;
                    GetTemplate().InitialiseRef(bib);

                    ParseDOCXSource(bib, sourcesNode, log);
#if 0
                    wxXmlNode* sourceNode = sourcesNode->GetChildren();
                    while (sourceNode)
                    {
                        ParseDOCXSource(bib, sourceNode, log);

                        sourceNode = sourceNode->GetNext();
                    }
#endif
                    
                    GetBibRefs().Add(bib);
                }

                sourcesNode = sourcesNode->GetNext();
            }
        }
        node = node->GetNext();
    }
    return true;
}

// Parse a DOCX bibliography enclosed in b:Sources tags
bool wxRichTextBibRefDB::ParseDOCXSource(wxRichTextBibRef& bib, wxXmlNode* sourceNode, wxString& log)
{
    wxArrayString rtcNames, docxNames;
    wxRichTextBibRef::GetDOCXMapping(rtcNames, docxNames);

    int count = 0;

    wxXmlNode* fieldNode = sourceNode->GetChildren();
    while (fieldNode)
    {
        wxString name = fieldNode->GetName();

        // There is a nested b:Author, weirdly, which has further fields. So parse these recursively.
        if (name == wxT("b:Author") && fieldNode->GetParent()->GetName() == wxT("b:Source") && ParseDOCXSource(bib, fieldNode, log))
        {
            // Do nothing, we parsed it
        }
        else
        {
            wxString value;
            wxXmlNode* nameList = wxXMLParser::FindChildNode(wxT("b:NameList"), fieldNode);
            wxXmlNode* corporate = wxXMLParser::FindChildNode(wxT("b:Corporate"), fieldNode);
            if (nameList)
                value = ParseDOCXNameList(nameList, log);
            else if (corporate)
            {
                value = wxXMLParser::GetNodeContent(corporate);
                name = wxT("b:Corporate");
            }
            else
                value = wxXMLParser::GetNodeContent(fieldNode);

            if (name.Find(wxT("b:")) == 0)
                name = name.Mid(2);

            if (name == wxT("Guid") || name == wxT("RefOrder"))
            {
                // Not processing these at present.
            }
            else
            {
                int idx = docxNames.Index(name);
                if (idx == wxNOT_FOUND)
                {
                    if (!log.IsEmpty())
                        log << wxT("\n");
                    log << wxString::Format(wxT("The Word citation field %s was not recognised."), name.c_str());
                }
                else
                {
                    wxString rtcName = rtcNames[idx];
                    bib.SetProperty(rtcName, value);

                    count ++;
                }
            }
        }
        fieldNode = fieldNode->GetNext();
    }
    return count > 0;
}

// Parse a name list
wxString wxRichTextBibRefDB::ParseDOCXNameList(wxXmlNode* doc, wxString& log)
{
    wxArrayString arr;

    wxXmlNode* personNode = doc->GetChildren();
    while (personNode)
    {
        if (personNode->GetName() == wxT("b:Person"))
        {
            wxString person;

            wxXmlNode* firstName = wxXMLParser::FindChildNode(wxT("b:First"), personNode);
            wxXmlNode* middleName = wxXMLParser::FindChildNode(wxT("b:Middle"), personNode);
            wxXmlNode* lastName = wxXMLParser::FindChildNode(wxT("b:Last"), personNode);

            if (firstName)
                person << wxXMLParser::GetNodeContent(firstName);
            if (middleName)
            {
                if (!person.IsEmpty())
                    person << wxT(" ");
                person << wxXMLParser::GetNodeContent(middleName);
            }
            if (lastName)
            {
                if (!person.IsEmpty())
                    person << wxT(" ");
                person << wxXMLParser::GetNodeContent(lastName);
            }

            if (!person.IsEmpty())
                arr.Add(person);
        }

        personNode = personNode->GetNext();
    }
    return DataUtilities::ArrayToString(arr, wxT("; "));
}

// Parse a .bib BibTex bibliography
bool wxRichTextBibRefDB::ParseBibtexFile(const wxString& filename)
{
    return false;
}

// Sort the database according to the specified criteria.

static wxRichTextBibRefDB* gs_BibDB = NULL;
static wxArrayString gs_NameFields;
static wxArrayString gs_SortFields;

static int wxRichTextBibRefDB_Sort(wxRichTextBibRef** ref1, wxRichTextBibRef** ref2)
{
    if (gs_BibDB)
        return gs_BibDB->DoSort(** ref1, ** ref2);
    else
        return 0;
}

void wxRichTextBibRefDB::SortDatabase(const wxString& sortFields)
{
    gs_BibDB = this;
    gs_SortFields = DataUtilities::StringToArray(sortFields, wxT(","));
    gs_NameFields.Clear();
    size_t i;
    for (i = 0; i < GetTemplate().GetFieldTemplates().GetCount(); i++)
    {
        if (GetTemplate().GetFieldTemplates()[i].GetIsPerson())
            gs_NameFields.Add(GetTemplate().GetFieldTemplates()[i].GetName());
    }

    GetBibRefs().Sort(& wxRichTextBibRefDB_Sort);
    gs_BibDB = NULL;
    gs_NameFields.Clear();
    gs_SortFields.Clear();

#if 0
    for (i = 0; i < db.GetBibRefs().GetCount(); i++)
    {
        db.GetBibRefs()[i].SetCitationNumber((int) (i+1));
    }
#endif
}

// Do the sort.
int wxRichTextBibRefDB::DoSort(wxRichTextBibRef& ref1, wxRichTextBibRef& ref2)
{
    size_t i;
    for (i = 0; i < gs_SortFields.GetCount(); i++)
    {
        wxArrayString fieldAlternatives = DataUtilities::StringToArray(gs_SortFields[i], wxT("|"));

        wxString value1, value2;
        size_t j;
        for (j = 0; j < fieldAlternatives.GetCount(); j++)
        {
            wxString field = fieldAlternatives[j];
            value1 = ref1.GetProperty(field);
            if (!value1.IsEmpty())
            {
                if (gs_NameFields.Index(field) != wxNOT_FOUND)
                    value1 = DataUtilities::ArrayToString(wxRichTextBibliographyName::GetNamesSurnameFirstAll(value1), wxT("; "));
                break;
            }
        }
        for (j = 0; j < fieldAlternatives.GetCount(); j++)
        {
            wxString field = fieldAlternatives[j];
            value2 = ref2.GetProperty(field);
            if (!value2.IsEmpty())
            {
                if (gs_NameFields.Index(field) != wxNOT_FOUND)
                    value2 = DataUtilities::ArrayToString(wxRichTextBibliographyName::GetNamesSurnameFirstAll(value2), wxT("; "));
                break;
            }
        }

        value1 = DataUtilities::RemoveAccents(value1);
        value2 = DataUtilities::RemoveAccents(value2);

        int ret = wxStrcmp(value1.c_str(), value2.c_str());

        if (ret != 0)
            return ret;

        // Otherwise keep going until there's a difference
    }

    return 0;
}


// wxRichTextBibInfo

IMPLEMENT_CLASS(wxRichTextBibInfo, wxObject)

void wxRichTextBibInfo::Init()
{
    //m_bibliographyStyle = wxT("Bibliography");
    m_bibliographyTitleStyle = wxT("Bibliography Heading");
    m_bibliographyGroupStyle = wxT("Bibliography Group");
    m_bibliographyTitle = wxT("Bibliography");
    m_citationStyle = wxT("Citation");
    m_citationFormat = wxT("%SHORT NAME%");
    m_citationPrefix = wxT("[");
    m_citationPostfix = wxT("]");
    m_mergedCitationSeparator = wxT("; ");
    m_citationPersonSeparator = wxT("; ");
    m_mergeCitations = false;
    m_entryIdFormat = wxT("%NUMBER%: ");
    m_entryStyle = wxT("Bibliography Entry");
    m_entryListStyle = wxT("Numbered List 1");
    m_useList = false;
    m_sortItems = false;
    m_includeAllItems = false;
    m_useCustomCitations = true;
    m_showCitations = true;
    m_sortFields = wxT("Author|Corporate Author|Writer,Year,Short name,Title");
    m_currentDatabase = wxT("Internal Database");
    m_currentProjectFormattingTemplate = wxT("(none)");
    //m_entryFormattingTemplate = wxT("(default)");
    m_autoBuildBibliography = false;
    m_epubMarkupForBibliography = false; // project-wide
    m_bibliographyNumberingStyle = BibliographyStyle_GlobalNumbering;
    m_bibliographyDocId = -1;
}

bool wxRichTextBibInfo::operator ==(const wxRichTextBibInfo& info) const
{
    if (m_bibliographyTitle != info.m_bibliographyTitle)
        return false;

    if (m_bibliographyTitleStyle != info.m_bibliographyTitleStyle)
        return false;

    if (m_citationStyle != info.m_citationStyle)
        return false;

    if (m_citationFormat != info.m_citationFormat)
        return false;

    if (m_citationPrefix != info.m_citationPrefix)
        return false;

    if (m_citationPostfix != info.m_citationPostfix)
        return false;

    if (m_mergedCitationSeparator != info.m_mergedCitationSeparator)
        return false;

    if (m_citationPersonSeparator != info.m_citationPersonSeparator)
        return false;

    if (m_mergeCitations != info.m_mergeCitations)
        return false;

    if (m_entryStyle != info.m_entryStyle)
        return false;

    if (m_entryListStyle != info.m_entryListStyle)
        return false;

    if (m_useList != info.m_useList)
        return false;

    if (m_useCustomCitations != info.m_useCustomCitations)
        return false;

    if (m_showCitations != info.m_showCitations)
        return false;

    if (m_sortFields != info.m_sortFields)
        return false;

    if (m_sortItems != info.m_sortItems)
        return false;

    if (m_includeAllItems != info.m_includeAllItems)
        return false;

    if (m_entryIdFormat != info.m_entryIdFormat)
        return false;

    //if (m_entryFormattingTemplate != info.m_entryFormattingTemplate)
    //    return false;

    //if (m_bibliographyStyle != info.m_bibliographyStyle)
    //    return false;

    if (m_autoBuildBibliography != info.m_autoBuildBibliography)
        return false;

    if (m_epubMarkupForBibliography != info.m_epubMarkupForBibliography)
        return false;

    if (m_bibliographyGroupStyle != info.m_bibliographyGroupStyle)
        return false;

    if (m_bibliographyNumberingStyle != info.m_bibliographyNumberingStyle)
        return false;

    if (m_currentDatabase != info.m_currentDatabase)
        return false;

    if (m_currentProjectFormattingTemplate != info.m_currentProjectFormattingTemplate)
        return false;

    if (m_bibs.GetCount() != info.m_bibs.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_bibs.GetCount(); i++)
    {
        if (!(m_bibs[i] == info.m_bibs[i]))
            return false;
    }

    if (!(m_formattingTemplates == info.m_formattingTemplates))
        return false;

    return true;
}

void wxRichTextBibInfo::Copy(const wxRichTextBibInfo& info)
{
    //m_bibliographyStyle = info.m_bibliographyStyle;
    m_bibliographyTitleStyle = info.m_bibliographyTitleStyle;
    m_bibliographyGroupStyle = info.m_bibliographyGroupStyle;
    m_bibliographyTitle = info.m_bibliographyTitle;
    m_autoBuildBibliography = info.m_autoBuildBibliography;
    m_bibliographyNumberingStyle = info.m_bibliographyNumberingStyle;
    m_bibliographyDocId = info.m_bibliographyDocId;
    m_citationStyle = info.m_citationStyle;
    m_citationPersonSeparator = info.m_citationPersonSeparator;
    m_citationFormat = info.m_citationFormat;
    m_citationPrefix = info.m_citationPrefix;
    m_citationPostfix = info.m_citationPostfix;
    m_mergedCitationSeparator = info.m_mergedCitationSeparator;
    m_mergeCitations = info.m_mergeCitations;
    m_entryStyle = info.m_entryStyle;
    m_entryListStyle = info.m_entryListStyle;
    m_useList = info.m_useList;
    m_sortItems = info.m_sortItems;
    m_sortFields = info.m_sortFields;
    m_includeAllItems = info.m_includeAllItems;
    m_useCustomCitations = info.m_useCustomCitations;
    m_showCitations = info.m_showCitations;
    m_entryIdFormat = info.m_entryIdFormat;
    //m_entryFormattingTemplate = info.m_entryFormattingTemplate;
    m_epubMarkupForBibliography = info.m_epubMarkupForBibliography;
    m_currentDatabase = info.m_currentDatabase;
    m_currentProjectFormattingTemplate = info.m_currentProjectFormattingTemplate;

    m_bibs = info.m_bibs;
    m_formattingTemplates = info.m_formattingTemplates;
}

bool wxRichTextBibInfo::Write(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_bibliographyTitle, wxT("bibliography-title"));
    helper.Write(m_bibliographyTitleStyle, wxT("bibliography-title-style"));
    //helper.Write(m_bibliographyStyle, wxT("bibliography-style"));
    helper.Write(m_bibliographyGroupStyle, wxT("bibliography-group-style"));
    helper.Write(m_citationStyle, wxT("bibliography-citation-style"));
    helper.Write(m_citationFormat, wxT("bibliography-citation-format"));
    helper.Write(m_citationPostfix, wxT("bibliography-citation-postfix"));
    helper.Write(m_citationPrefix, wxT("bibliography-citation-prefix"));
    helper.Write(m_citationPersonSeparator, wxT("bibliography-citation-person-separator"));
    helper.Write(m_mergedCitationSeparator, wxT("bibliography-citation-sep"));
    helper.Write(m_mergeCitations, wxT("bibliography-merge-citations"));
    helper.Write(m_entryStyle, wxT("bibliography-entry-style"));
    helper.Write(m_entryListStyle, wxT("bibliography-entry-list-style"));
    helper.Write(m_useList, wxT("bibliography-use-list"));
    helper.Write(m_sortFields, wxT("bibliography-sort-fields"));
    helper.Write(m_sortItems, wxT("bibliography-sort-items"));
    helper.Write(m_includeAllItems, wxT("bibliography-include-all-items"));
    helper.Write(m_useCustomCitations, wxT("bibliography-use-custom-citations"));
    helper.Write(m_showCitations, wxT("bibliography-show-citations"));
    helper.Write(m_entryIdFormat, wxT("bibliography-entry-id-format"));
    //helper.Write(m_entryFormattingTemplate, wxT("bibliography-entry-formatting-template"));
    helper.Write(m_autoBuildBibliography, wxT("auto-build-bibliographys"));
    helper.Write(m_bibliographyNumberingStyle, wxT("bibliography-numbering-style"));
    helper.Write(m_bibliographyDocId, wxT("bibliography-doc-id"));
    helper.Write(m_epubMarkupForBibliography, wxT("epub-markup-for-bibliography"));
    helper.Write(m_currentDatabase, wxT("current-db"));
    helper.Write(m_currentProjectFormattingTemplate, wxT("current-project-formatting-template"));
    helper.Write((int) m_bibs.GetCount(), wxT("bib-count"));

    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_bibs.GetCount(); i++)
    {
        m_bibs[i].Write(stream);
    }

    m_formattingTemplates.Write(stream);

    return true;
}

bool wxRichTextBibInfo::Read(wxInputStream& stream)
{
    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    int bibCount = 0;

    wxVariant v;
    while (helper.Read(v))
    {
        wxString name(v.GetName());
        if (name == wxT("bibliography-title"))
            m_bibliographyTitle = v.GetString();
        else if (name == wxT("bibliography-title-style"))
            m_bibliographyTitleStyle = v.GetString();
        //else if (name == wxT("bibliography-style"))
        //    m_bibliographyStyle = v.GetString();
        else if (name == wxT("bibliography-citation-style"))
            m_citationStyle = v.GetString();
        else if (name == wxT("bibliography-citation-format"))
            m_citationFormat = v.GetString();
        else if (name == wxT("bibliography-citation-prefix"))
            m_citationPrefix = v.GetString();
        else if (name == wxT("bibliography-citation-postfix"))
            m_citationPostfix = v.GetString();
        else if (name == wxT("bibliography-citation-sep"))
            m_mergedCitationSeparator = v.GetString();
        else if (name == wxT("bibliography-citation-person-separator"))
            m_citationPersonSeparator = v.GetString();
        else if (name == wxT("bibliography-merge-citations"))
            m_mergeCitations = v.GetBool();
        else if (name == wxT("auto-build-bibliographys"))
            m_autoBuildBibliography = v.GetBool();
        else if (name == wxT("bibliography-numbering-style"))
            m_bibliographyNumberingStyle = v.GetLong();
        else if (name == wxT("bibliography-group-style"))
            m_bibliographyGroupStyle = v.GetString();
        else if (name == wxT("bibliography-entry-style"))
            m_entryStyle = v.GetString();
        else if (name == wxT("bibliography-entry-list-style"))
            m_entryListStyle = v.GetString();
        else if (name == wxT("bibliography-use-list"))
            m_useList = v.GetBool();
        else if (name == wxT("bibliography-sort-items"))
            m_sortItems = v.GetBool();
        else if (name == wxT("bibliography-sort-fields"))
            m_sortFields = v.GetString();
        else if (name == wxT("bibliography-include-all-items"))
            m_includeAllItems = v.GetBool();
        else if (name == wxT("bibliography-use-custom-citations"))
            m_useCustomCitations = v.GetBool();
        else if (name == wxT("bibliography-show-citations"))
            m_showCitations = v.GetBool();
        else if (name == wxT("bibliography-entry-id-format"))
            m_entryIdFormat = v.GetString();
        //else if (name == wxT("bibliography-entry-formatting-template"))
        //    m_entryFormattingTemplate = v.GetString();
        else if (name == wxT("bibliography-doc-id"))
            m_bibliographyDocId = v.GetLong();
        else if (name == wxT("epub-markup-for-bibliography"))
            m_epubMarkupForBibliography = v.GetBool();
        else if (name == wxT("current-db"))
            m_currentDatabase = v.GetString();
        else if (name == wxT("current-project-formatting-template"))
            m_currentProjectFormattingTemplate = v.GetString();

        else if (name == wxT("bib-count"))
            bibCount = v.GetInteger();

        v.MakeNull();
    }

    m_bibs.Clear();
    int i;
    for (i = 0; i < bibCount; i++)
    {
        wxRichTextBibRefDB bib;
        m_bibs.Add(bib);

        // More efficient to read in after adding, otherwise we copy everything
        wxRichTextBibRefDB& bib2 = m_bibs[m_bibs.GetCount()-1];
        bib2.Read(stream);
    }

    // Remove any databases with empty names and no entries that might accidentally
    // have been added due to historical application bugs
    i = 0;
    while (i < (int) m_bibs.GetCount())
    {
        if (m_bibs[i].GetName().IsEmpty() && m_bibs[i].GetBibRefs().GetCount() == 0)
            m_bibs.RemoveAt(i);
        else
            i++;
    }

    m_formattingTemplates.Read(stream);

    return true;
}

int wxRichTextBibInfo::FindDatabase(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_bibs.GetCount(); i++)
    {
        if (m_bibs[i].GetName() == name)
            return (int) i;
    }
    return -1;
}

bool wxRichTextBibInfo::EnsureInternalDatabaseExists()
{
    if (m_bibs.GetCount() == 0)
    {
        wxRichTextBibRefDB bib;
        bib.SetName(wxT("Internal Database"));
        bib.GetTemplate().InitStandardTemplate();
        m_bibs.Add(bib);

        m_currentDatabase = bib.GetName();

        return true;
    }
    else
        return false;
}

// Synchronise from internal and/or source databases.
bool wxRichTextBibInfo::SyncFromDatabases(wxRichTextBibRef& bib)
{
    wxString shortName = bib.GetProperty(wxT("Short name"));
    wxArrayString sourceDatabases = DataUtilities::StringToArray(m_currentDatabase, wxT(","));
    size_t i;
    // First try other sources, not internal one.
    for (i = 1; i < m_bibs.GetCount(); i++)
    {
        wxRichTextBibRefDB& db = m_bibs[i];
        if (sourceDatabases.Index(db.GetName()) != wxNOT_FOUND)
        {
            int idx = db.FindByShortName(shortName);
            if (idx != wxNOT_FOUND)
            {
                wxRichTextBibRef& otherBib = db.GetBibRefs()[idx];
                if (otherBib.GetProperties() == bib.GetProperties())
                    return false; // no change

                bib.GetProperties() = otherBib.GetProperties();

                return true;
            }
        }
    }

    if (m_bibs.GetCount() > 0)
    {
        wxRichTextBibRefDB& db = m_bibs[0];
        int idx = db.FindByShortName(shortName);
        if (idx != wxNOT_FOUND)
        {
            wxRichTextBibRef& otherBib = db.GetBibRefs()[idx];
            if (!(bib.GetProperties() == otherBib.GetProperties()))
            {
                bib.GetProperties() = otherBib.GetProperties();
                
                return true;
            }
        }
    }

    return false;
}

// Synchronise to internal and/or source databases. Returns true if databases were updated.
bool wxRichTextBibInfo::SyncToDatabases(wxRichTextBibRef& bib)
{
    int changeCount = 0;
    wxString shortName = bib.GetProperty(wxT("Short name"));
    wxArrayString sourceDatabases = DataUtilities::StringToArray(m_currentDatabase, wxT(","));
    size_t i;
    for (i = 0; i < m_bibs.GetCount(); i++)
    {
        wxRichTextBibRefDB& db = m_bibs[i];
        if ((i == 0) || (sourceDatabases.Index(db.GetName()) != wxNOT_FOUND))
        {
            int idx = db.FindByShortName(shortName);
            if (idx != wxNOT_FOUND)
            {
                wxRichTextBibRef& otherBib = db.GetBibRefs()[idx];
                wxString name = db.GetName();
                if (!(bib.GetProperties() == otherBib.GetProperties()))
                {
                    bool okToUpdate = true;
                    if (i > 0)
                    {
                        if (wxNO == wxMessageBox(wxString::Format(_("Update changes in '%s' to database '%s'?"), shortName.c_str(), name.c_str()),
                                wxTheApp->GetAppName(), wxYES_NO|wxICON_QUESTION))
                        {
                            okToUpdate = false;
                        }
                    }
                    if (okToUpdate)
                    {
                        otherBib.GetProperties() = bib.GetProperties();
                        changeCount ++;
                    }
                }
            }
            else
            {
                // Only add it if the internal database
                if (i == 0)
                {
                    db.GetBibRefs().Add(bib);
                    changeCount ++;
                }
            }
        }
    }

    return changeCount > 0;
}

// Merge from sources to this database
void wxRichTextBibInfo::MergeFromSources(wxRichTextBibRefDB& db)
{
    wxArrayString sourceDatabases = DataUtilities::StringToArray(m_currentDatabase, wxT(","));
    size_t i;
    for (i = 1; i < m_bibs.GetCount(); i++)
    {
        const wxRichTextBibRefDB& otherDb = m_bibs[i];
        if (sourceDatabases.Index(otherDb.GetName()) != wxNOT_FOUND)
        {
            size_t j;
            for (j = 0; j < otherDb.GetBibRefs().GetCount(); j++)
            {
                wxRichTextBibRef& ref(otherDb.GetBibRefs()[j]);
                wxString shortName = ref.GetProperty(wxT("Short name"));
                if (!shortName.IsEmpty())
                {
                    int idx = db.FindByShortName(shortName);
                    if (idx == wxNOT_FOUND)
                    {
                        db.GetBibRefs().Add(ref);
                    }
                }
            }
        }
    }
}

// Make sure that there's at least one, default formatting template
bool wxRichTextBibInfo::EnsureFormattingTemplateExists()
{
    if (GetFormattingTemplates().GetTemplates().GetCount() == 0)
    {
        wxRichTextBibFormattingTemplate templ;
        templ.SetName(wxT("Default Formatting Template"));
        templ.InitDefaultTemplate();
        GetFormattingTemplates().GetTemplates().Add(templ);
        SetCurrentProjectFormattingTemplate(templ.GetName());
        return true;
    }
    return false;
}

// Get the current bibliography formatting template
wxRichTextBibFormattingTemplate* wxRichTextBibInfo::GetCurrentFormattingTemplate() const
{
    wxRichTextBibFormattingTemplate* templ = NULL;
    if (!GetCurrentProjectFormattingTemplate().IsEmpty())
    {
        int idx = GetFormattingTemplates().FindTemplate(GetCurrentProjectFormattingTemplate());
        if (idx != wxNOT_FOUND)
            templ = & (GetFormattingTemplates().GetTemplates()[idx]);
    }
    if (!templ && GetFormattingTemplates().GetTemplates().GetCount() > 0)
        templ = & (GetFormattingTemplates().GetTemplates()[0]);
    return templ;
}

// Format the bib item, setting appropriate fields
bool wxRichTextBibInfo::FormatItem(wxRichTextBibRef& ref, wxRichTextBibRefDB* db, int itemNumber)
{
    if (!db && GetBibs().GetCount() > 0)
        db = & (GetBibs()[0]);

    wxString citation = GetCitationFormat();
    citation.Replace(wxT("%NUMBER%"), wxString::Format(wxT("%d"), itemNumber));

    wxArrayString personFields;
    size_t j;
    if (db && db->GetTemplate().GetFieldTemplates().GetCount() > 0)
    {
        for (j = 0; j < db->GetTemplate().GetFieldTemplates().GetCount(); j++)
        {
            if (db->GetTemplate().GetFieldTemplates()[j].GetIsPerson())
                personFields.Add(db->GetTemplate().GetFieldTemplates()[j].GetName().Upper());
        }
    }
    if (personFields.GetCount() == 0)
        personFields.Add(wxT("AUTHOR"));
    
    wxString personSeparator = GetCitationPersonSeparator();

    size_t i;
    for (i = 0; i < ref.GetProperties().GetCount(); i++)
    {
        wxString name = ref.GetProperties().GetProperties()[i].GetName().Upper();

        if (citation.Find(name) != wxNOT_FOUND)
        {
            wxArrayString names, values;
            wxString value = ref.GetProperties().GetProperties()[i].GetString();

            names.Add(name);
            values.Add(value);

            if (personFields.Index(name) != wxNOT_FOUND)
            {
                wxArrayString people = wxRichTextBibliographyName::GetPeople(value);
                if (people.GetCount() > 0)
                {
                    {
                        wxString nameSurname = name + wxT(".SURNAME");
                        wxString surname = wxRichTextBibliographyName::GetSurname(people[0]);
                        names.Add(nameSurname);
                        values.Add(surname);
                    }

                    {
                        wxString nameSurname = name + wxT(".SURNAMES");
                        wxString peopleSurnames = DataUtilities::ArrayToString(wxRichTextBibliographyName::GetPeopleSurnames(value), personSeparator);
                        names.Add(nameSurname);
                        values.Add(peopleSurnames);
                    }

                    {
                        wxString nameForenames = name + wxT(".FORENAMES");
                        wxString forenames, surname;
                        wxRichTextBibliographyName::GetNames(people[0], forenames, surname);
                        names.Add(nameForenames);
                        values.Add(forenames);
                    }

                    {
                        wxString nameSurname = name + wxT(".SURNAMELAST");
                        wxString surname = wxRichTextBibliographyName::GetNamesSurnameLast(people[0]);
                        names.Add(nameSurname);
                        values.Add(surname);
                    }

                    {
                        wxString nameSurname = name + wxT(".SURNAMEFIRST");
                        wxString surname = wxRichTextBibliographyName::GetNamesSurnameFirst(people[0]);
                        names.Add(nameSurname);
                        values.Add(surname);
                    }

                    {
                        wxString nameSurname = name + wxT(".SURNAMESLAST");
                        wxString surname = DataUtilities::ArrayToString(wxRichTextBibliographyName::GetNamesSurnameFirstAll(value), personSeparator);
                        names.Add(nameSurname);
                        values.Add(surname);
                    }

                    {
                        wxString nameSurname = name + wxT(".SURNAMESFIRST");
                        wxString surname = DataUtilities::ArrayToString(wxRichTextBibliographyName::GetNamesSurnameLastAll(value), personSeparator);
                        names.Add(nameSurname);
                        values.Add(surname);
                    }
                }
            }

            for (j = 0; j < names.GetCount(); j++)
            {
                wxString n = wxString(wxT("%")) + names[j] + wxT("%");
                wxString v = values[j];
                citation.Replace(n, v);
            }
        }
    }

    ref.SetCitation(citation);
    ref.SetCitationPrefix(GetCitationPrefix());
    ref.SetCitationPostfix(GetCitationPostfix());

    return true;
}

// Add the bibliography-related styles if not already there.
bool wxRichTextBibInfo::AddDefaultStyles(wxRichTextStyleSheet* sheet, int normalTextSize)
{
#ifdef __WXMSW__
    wxString facename = wxT("Times New Roman");
#else
    wxString facename = wxT("Times Roman");
#endif

    int count = 0;
    bool hasNormal = (sheet->FindParagraphStyle(wxT("Normal")) != NULL);

    if (!GetBibliographyTitleStyle().IsEmpty() && !sheet->FindParagraphStyle(GetBibliographyTitleStyle()))
    {
        wxRichTextParagraphStyleDefinition* paraDef = new wxRichTextParagraphStyleDefinition;
        paraDef->SetName(GetBibliographyTitleStyle());
        if (hasNormal)
        {
            paraDef->SetBaseStyle(wxT("Normal"));
            paraDef->SetNextStyle(wxT("Normal"));
        }
        else
            paraDef->GetStyle().SetFontFaceName(facename);

        paraDef->GetStyle().SetFontSize(16);
        paraDef->GetStyle().SetFontWeight(wxFONTWEIGHT_BOLD);
        //paraDef->GetStyle().SetOutlineLevel(0);
        paraDef->GetStyle().SetParagraphSpacingAfter(60);
        paraDef->SetDescription(_("Style for bibliography captions."));
        sheet->AddParagraphStyle(paraDef);

        count ++;
    }

    // Group is not currently used
    if (!GetBibliographyGroupStyle().IsEmpty() && !sheet->FindParagraphStyle(GetBibliographyGroupStyle()))
    {
        wxRichTextParagraphStyleDefinition* paraDef = new wxRichTextParagraphStyleDefinition;
        paraDef->SetName(GetBibliographyGroupStyle());
        if (hasNormal)
        {
            paraDef->SetBaseStyle(wxT("Normal"));
            paraDef->SetNextStyle(wxT("Normal"));
        }
        else
            paraDef->GetStyle().SetFontFaceName(facename);

        paraDef->GetStyle().SetFontSize(14);
        //paraDef->GetStyle().SetOutlineLevel(0);
        paraDef->GetStyle().SetParagraphSpacingBefore(60);
        paraDef->GetStyle().SetParagraphSpacingAfter(60);
        paraDef->SetDescription(_("Style for bibliography groups."));
        sheet->AddParagraphStyle(paraDef);

        count ++;
    }

    if (!GetEntryStyle().IsEmpty() && !sheet->FindParagraphStyle(GetEntryStyle()))
    {
        wxRichTextParagraphStyleDefinition* paraDef = new wxRichTextParagraphStyleDefinition;
        paraDef->SetName(GetEntryStyle());
        if (hasNormal)
        {
            paraDef->SetBaseStyle(wxT("Normal"));
            paraDef->SetNextStyle(wxT("Normal"));
        }
        else
        {
            paraDef->GetStyle().SetFontFaceName(facename);
            paraDef->GetStyle().SetFontSize(normalTextSize);
        }

        paraDef->GetStyle().SetLeftIndent(0, 90);
        paraDef->SetDescription(_("Style for bibliography entries."));
        sheet->AddParagraphStyle(paraDef);

        count ++;
    }

    if (!GetCitationStyle().IsEmpty() && !sheet->FindCharacterStyle(GetCitationStyle()))
    {
        wxRichTextCharacterStyleDefinition* charDef = new wxRichTextCharacterStyleDefinition;
        charDef->SetName(GetCitationStyle());
        charDef->SetDescription(_("Style for citations."));
        sheet->AddCharacterStyle(charDef);

        count ++;
    }

    return count > 0;
}

// wxRichTextBibFieldTemplate

WX_DEFINE_OBJARRAY(wxRichTextBibFieldTemplateArray);

bool wxRichTextBibFieldTemplate::operator ==(const wxRichTextBibFieldTemplate& info) const
{
    return (m_variant == info.m_variant && m_description == info.m_description && m_possibleValues == info.m_possibleValues &&
        m_wordName == info.m_wordName && m_openDocumentName == info.m_openDocumentName &&
        m_isPerson == info.m_isPerson);
}

void wxRichTextBibFieldTemplate::Copy(const wxRichTextBibFieldTemplate& info)
{
    m_variant = info.m_variant;
    m_description = info.m_description;
    m_possibleValues = info.m_possibleValues;
    m_wordName = info.m_wordName;
    m_openDocumentName = info.m_openDocumentName;
    m_isPerson = info.m_isPerson;
}

bool wxRichTextBibFieldTemplate::Write(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper)
{
    helper.Write(m_variant.GetName(), wxT("name"));
    if (!m_variant.IsNull())
        helper.Write(m_variant.GetString(), wxT("default-string-value"));
    helper.Write(m_description, wxT("description"));
    helper.Write(m_possibleValues, wxT("values"));
    helper.Write(m_wordName, wxT("word-name"));
    helper.Write(m_openDocumentName, wxT("od-name"));
    helper.Write(m_isPerson, wxT("is-person"));
    helper.WriteEnd();

    return true;
}

bool wxRichTextBibFieldTemplate::Read(wxInputStream& stream, wxDataInputStream& dataStream, wxDataStreamHelper& helper)
{
    wxVariant variant;
    while (helper.Read(variant))
    {
        if (variant.GetName() == wxT("name"))
            m_variant.SetName(variant.GetString());
        else if (variant.GetName() == wxT("default-string-value"))
            m_variant = variant.GetString();
        else if (variant.GetName() == wxT("description"))
            m_description = variant.GetString();
        else if (variant.GetName() == wxT("values"))
            m_possibleValues = variant.GetString();
        else if (variant.GetName() == wxT("word-name"))
            m_wordName = variant.GetString();
        else if (variant.GetName() == wxT("od-name"))
            m_openDocumentName = variant.GetString();
        else if (variant.GetName() == wxT("is-person"))
            m_isPerson = variant.GetBool();
        variant.MakeNull();
    }
    return true;
}

void wxRichTextBibFieldTemplate::Init()
{
    m_isPerson = false;
}

// wxRichTextBibTypeDescription

WX_DEFINE_OBJARRAY(wxRichTextBibTypeDescriptionArray);

bool wxRichTextBibTypeDescription::operator ==(const wxRichTextBibTypeDescription& info) const
{
    return m_typeName == info.m_typeName && m_description == info.m_description &&
        //m_odtName == info.m_odtName &&
        m_importantFields == info.m_importantFields &&
        m_otherFields == info.m_otherFields;
}

void wxRichTextBibTypeDescription::Copy(const wxRichTextBibTypeDescription& info)
{
    m_typeName = info.m_typeName;
    //m_odtName = info.m_odtName;
    m_description = info.m_description;
    m_importantFields = info.m_importantFields;
    m_otherFields = info.m_otherFields;
}

bool wxRichTextBibTypeDescription::Write(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper)
{
    helper.Write(m_typeName, wxT("type-name"));
    //helper.Write(m_odtName, wxT("odt-name"));
    helper.Write(m_description, wxT("description"));
    helper.Write(DataUtilities::ArrayToString(m_importantFields), wxT("important-fields"));
    helper.Write(DataUtilities::ArrayToString(m_otherFields), wxT("other-fields"));
    helper.WriteEnd();
    return true;
}

bool wxRichTextBibTypeDescription::Read(wxInputStream& stream, wxDataInputStream& dataStream, wxDataStreamHelper& helper)
{
    wxVariant variant;
    while (helper.Read(variant))
    {
        if (variant.GetName() == wxT("type-name"))
            m_typeName = variant.GetString();
        //else if (variant.GetName() == wxT("odt-name"))
        //    m_odtName = variant.GetString();
        else if (variant.GetName() == wxT("description"))
            m_description = variant.GetString();
        else if (variant.GetName() == wxT("important-fields"))
            m_importantFields = DataUtilities::StringToArray(variant.GetString());
        else if (variant.GetName() == wxT("other-fields"))
            m_otherFields = DataUtilities::StringToArray(variant.GetString());
        variant.MakeNull();
    }
    return true;
}

void wxRichTextBibTypeDescription::Init()
{
}

// wxRichTextBibTypeDescriptions

bool wxRichTextBibTypeDescriptions::operator ==(const wxRichTextBibTypeDescriptions& info) const
{
    if (m_descriptions.GetCount() != info.m_descriptions.GetCount())
        return false;
    size_t i;
    for (i = 0; i < m_descriptions.GetCount(); i++)
    {
        if (!(m_descriptions[i] == info.m_descriptions[i]))
            return false;
    }
    return true;
}

void wxRichTextBibTypeDescriptions::Copy(const wxRichTextBibTypeDescriptions& info)
{
    m_descriptions = info.m_descriptions;
}

wxRichTextBibTypeDescription& wxRichTextBibTypeDescription::ImportantFields(const wxString& fields)
{
    m_importantFields = DataUtilities::StringToArray(fields, wxT(","));
    return *this;
}

wxRichTextBibTypeDescription& wxRichTextBibTypeDescription::OtherFields(const wxString& fields)
{
    m_otherFields = DataUtilities::StringToArray(fields, wxT(","));
    return *this;
}


bool wxRichTextBibTypeDescriptions::Write(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((int) m_descriptions.GetCount(), wxT("description-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_descriptions.GetCount(); i++)
    {
        m_descriptions[i].Write(stream, dataStream, helper);
    }
    return true;
}

bool wxRichTextBibTypeDescriptions::Read(wxInputStream& stream)
{
    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant variant;
    int count = 0;
    while (helper.Read(variant))
    {
        if (variant.GetName() == wxT("description-count"))
            count = variant.GetInteger();
        variant.MakeNull();
    }
    m_descriptions.Clear();
    int i;
    for (i = 0; i < count; i++)
    {
        wxRichTextBibTypeDescription descr;
        descr.Read(stream, dataStream, helper);
        m_descriptions.Add(descr);
    }
    return true;
}

void wxRichTextBibTypeDescriptions::Init()
{
}

int wxRichTextBibTypeDescriptions::FindByName(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_descriptions.GetCount(); i++)
    {
        if (m_descriptions[i].GetTypeName() == name)
            return (int) i;
    }
    return -1;
}

wxRichTextBibTypeDescription* wxRichTextBibTypeDescriptions::Find(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_descriptions.GetCount(); i++)
    {
        if (m_descriptions[i].GetTypeName() == name)
            return & (m_descriptions[i]);
    }
    return NULL;
}

wxArrayString wxRichTextBibTypeDescriptions::GetTypeNames() const
{
    wxArrayString typeNames;
    size_t i;
    for (i = 0; i < m_descriptions.GetCount(); i++)
    {
        typeNames.Add(m_descriptions[i].GetTypeName());
    }
    return typeNames;
}

void wxRichTextBibTypeDescriptions::Add(const wxString& name, const wxString& descr)
{
    m_descriptions.Add(wxRichTextBibTypeDescription(name, descr));
}

// wxRichTextBibDBTemplate

WX_DEFINE_OBJARRAY(wxRichTextBibDBTemplateArray);

bool wxRichTextBibDBTemplate::operator ==(const wxRichTextBibDBTemplate& info) const
{
    if (m_name != info.m_name)
        return false;
    if (m_templates.GetCount() != info.m_templates.GetCount())
        return false;
    if (!(m_typeDescriptions == info.m_typeDescriptions))
        return false;
    size_t i;
    for (i = 0; i < m_templates.GetCount(); i++)
    {
        if (!(m_templates[i] == info.m_templates[i]))
            return false;
    }
    return true;
}

void wxRichTextBibDBTemplate::Copy(const wxRichTextBibDBTemplate& info)
{
    m_name = info.m_name;
    m_templates = info.m_templates;
    m_typeDescriptions = info.m_typeDescriptions;
}

bool wxRichTextBibDBTemplate::Write(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    helper.Write(GetName(), wxT("name"));
    helper.Write((int) m_templates.GetCount(), wxT("field-count"));
    helper.WriteEnd();

    m_typeDescriptions.Write(stream);

    size_t i;
    for (i = 0; i < m_templates.GetCount(); i++)
    {
        m_templates[i].Write(stream, dataStream, helper);
    }

    return true;
}

bool wxRichTextBibDBTemplate::Read(wxInputStream& stream)
{
    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);
    wxVariant variant;
    int count = 0;
    while (helper.Read(variant))
    {
        if (variant.GetName() == wxT("name"))
            SetName(variant.GetString());
        else if (variant.GetName() == wxT("field-count"))
            count = variant.GetInteger();
        variant.MakeNull();
    }

    m_typeDescriptions.Read(stream);

    m_templates.Clear();
    int i;
    for (i = 0; i < count; i++)
    {
        wxRichTextBibFieldTemplate templ;
        templ.Read(stream, dataStream, helper);
        m_templates.Add(templ);
    }
    return true;
}

void wxRichTextBibDBTemplate::Init()
{
}

// Adds a type description
wxRichTextBibTypeDescription& wxRichTextBibDBTemplate::AddType(const wxString& name, const wxString& descr)
{
    GetTypeDescriptions().Add(name, descr);
    return GetTypeDescriptions().GetTypeDescriptions()[GetTypeDescriptions().GetTypeDescriptions().GetCount()-1];
}

// Find a field for an OpenDocument tag name
wxRichTextBibFieldTemplate* wxRichTextBibDBTemplate::FindOpenDocumentTag(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetFieldTemplates().GetCount(); i++)
    {
        wxRichTextBibFieldTemplate& templ(GetFieldTemplates()[i]);
        if (templ.GetOpenDocumentName() == name)
            return & templ;
    }
    return NULL;
}

// Find a field for a Word tag name
wxRichTextBibFieldTemplate* wxRichTextBibDBTemplate::FindWordTag(const wxString& name) const
{
    size_t i;
    for (i = 0; i < GetFieldTemplates().GetCount(); i++)
    {
        wxRichTextBibFieldTemplate& templ(GetFieldTemplates()[i]);
        if (templ.GetWordName() == name)
            return & templ;
    }
    return NULL;
}

// Make a standard template
void wxRichTextBibDBTemplate::InitStandardTemplate()
{
    GetFieldTemplates().Clear();
    
    AddField(wxTRANSLATE("Short name"), wxTRANSLATE("A unique identifier for the citation. Example: SMART02"))
        .WordName(wxT("Tag")).OpenDocumentName(wxT("identifier"));
    
    AddField(wxTRANSLATE("Type"), wxTRANSLATE("The source type, determining the fields that are available."), wxT("Article"))
        .WordName(wxT("SourceType")).OpenDocumentName(wxT("bibliography-type"));

    AddField(wxTRANSLATE("Custom citation"), wxTRANSLATE("User-defined citation text. Example: Smart, 1992."));

    AddField(wxTRANSLATE("Author"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Author")).OpenDocumentName(wxT("author")).IsPerson();

    AddField(wxTRANSLATE("Title"), wxTRANSLATE("Example: The Importance of Being Earnest"))
        .WordName(wxT("Title")).OpenDocumentName(wxT("title"));

    AddField(wxTRANSLATE("Year"), wxTRANSLATE("Example: 2014"))
        .WordName(wxT("Year")).OpenDocumentName(wxT("year"));

    AddField(wxTRANSLATE("Month"), wxTRANSLATE("Example: March"))
        .WordName(wxT("Month")).OpenDocumentName(wxT("month"));

    AddField(wxTRANSLATE("Day"), wxTRANSLATE("Example: 1"))
        .WordName(wxT("Day")).OpenDocumentName(wxT("day"));

    AddField(wxTRANSLATE("Publisher"), wxTRANSLATE("Example: Acme Inc"))
        .WordName(wxT("Publisher")).OpenDocumentName(wxT("publisher"));

    // No equivalent in Word: could combine the following fields when parsing:
    // City, State/Province, Country/Region
    AddField(wxTRANSLATE("Address"), wxTRANSLATE("City or full address. Example: 1 Granton Place, Edinburgh, Scotland"))
        .WordName(wxT("")).OpenDocumentName(wxT("address"));

    AddField(wxTRANSLATE("Standard number"), wxTRANSLATE("ISBN or other identifier. Example: 978-1-907873-14-0"))
        .WordName(wxT("StandardNumber")).OpenDocumentName(wxT("isbn"));

    AddField(wxTRANSLATE("Chapter"), wxTRANSLATE("Example: 1"))
        .WordName(wxT("ChapterNumber")).OpenDocumentName(wxT("chapter"));

    AddField(wxTRANSLATE("Pages"), wxTRANSLATE("Example: 2-12"))
        .WordName(wxT("Pages")).OpenDocumentName(wxT("pages"));

    AddField(wxTRANSLATE("Editor"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Editor")).OpenDocumentName(wxT("editor")).IsPerson();

    AddField(wxTRANSLATE("Edition"), wxTRANSLATE("Example: 4th"))
        .WordName(wxT("Edition")).OpenDocumentName(wxT("edition"));

    AddField(wxTRANSLATE("Book title"), wxTRANSLATE("Example: Jutoh for Beginners"))
        .WordName(wxT("BookTitle")).OpenDocumentName(wxT("booktitle"));

    AddField(wxTRANSLATE("Volume"), wxTRANSLATE("Example: IV"))
        .WordName(wxT("Volume")).OpenDocumentName(wxT("volume"));

    AddField(wxTRANSLATE("Publication type"), wxTRANSLATE("How the source was published. Example: New York Times"))
        .WordName(wxT("")).OpenDocumentName(wxT("howpublished"));

    // No separate Organisation in Word.
    AddField(wxTRANSLATE("Organisation"), wxTRANSLATE("Example: British Sarcasm Association"))
        .WordName(wxT("")).OpenDocumentName(wxT("organizations"));

    AddField(wxTRANSLATE("Institution"), wxTRANSLATE("Example: Pothole Research Institute"))
        .WordName(wxT("Institution")).OpenDocumentName(wxT("institution"));

    // No University tag in Word, so when parsing, put in Institution if there is none for that already.
    AddField(wxTRANSLATE("University"), wxTRANSLATE("Example: University of Life"))
        .WordName(wxT("")).OpenDocumentName(wxT("school"));

    AddField(wxTRANSLATE("Report type"), wxTRANSLATE("Example: PhD Thesis"))
        .WordName(wxT("ThesisType")).OpenDocumentName(wxT("report-type"));

    AddField(wxTRANSLATE("Journal"), wxTRANSLATE("Example: Clock Repair Monthly"))
        .WordName(wxT("JournalName,PeriodicalTitle")).OpenDocumentName(wxT("journal"));

    // No Word equivalent. Check Bibtex usage.
    AddField(wxTRANSLATE("Series"), wxTRANSLATE("Example: Bruce Perens' Open Source Series"))
        .WordName(wxT("")).OpenDocumentName(wxT("series"));

    // No Word equivalent.
    AddField(wxTRANSLATE("Annotation"), wxTRANSLATE("Example: This article was published in The Telegraph."))
        .WordName(wxT("")).OpenDocumentName(wxT("annote"));

    AddField(wxTRANSLATE("Note"), wxTRANSLATE("Any comments about this entry."))
        .WordName(wxT("Comments")).OpenDocumentName(wxT("note"));

    AddField(wxT("URL"), wxTRANSLATE("Example: http://www.jutoh.com"))
        .WordName(wxT("URL")).OpenDocumentName(wxT("url"));

    // No Word equivalents for these
    AddField(wxT("User-defined 1"), wxEmptyString)
        .WordName(wxT("")).OpenDocumentName(wxT("custom1"));

    AddField(wxT("User-defined 2"), wxEmptyString)
        .WordName(wxT("")).OpenDocumentName(wxT("custom2"));

    AddField(wxT("User-defined 3"), wxEmptyString)
        .WordName(wxT("")).OpenDocumentName(wxT("custom3"));

    AddField(wxT("User-defined 4"), wxEmptyString)
        .WordName(wxT("")).OpenDocumentName(wxT("custom4"));

    AddField(wxT("User-defined 5"), wxEmptyString)
        .WordName(wxT("")).OpenDocumentName(wxT("custom5"));

    // These fields are defined in Word, but not in ODT

    // Incorrect example in Word
    AddField(wxTRANSLATE("Abbreviated case number"), wxEmptyString)
        .WordName(wxT("AbbreviatedCaseNumber")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Album title"), wxTRANSLATE("Example: Past, Present and Future"))
        .WordName(wxT("AlbumTitle")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Artist"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Artist")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Book author"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("BookAuthor")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Broadcaster"), wxTRANSLATE("Example: BBC"))
        .WordName(wxT("Broadcaster")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Broadcast title"), wxTRANSLATE("Example: Top Gear"))
        .WordName(wxT("BroadcastTitle")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Case number"), wxTRANSLATE("Example: 3,456b"))
        .WordName(wxT("CaseNumber")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("City"), wxTRANSLATE("Example: Edinburgh"))
        .WordName(wxT("City")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Compiler"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Compiler")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Composer"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Composer")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Conductor"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Conductor")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Conference name"), wxTRANSLATE("Example: App Development for Cats"))
        .WordName(wxT("ConferenceName")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Corporate author"), wxTRANSLATE("Example: Acme Inc"))
        .WordName(wxT("Corporate")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Counsel"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Counsel")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Country/Region"), wxTRANSLATE("Example: Scotland"))
        .WordName(wxT("CountryRegion")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Court"), wxTRANSLATE("Example: The Lower Court"))
        .WordName(wxT("Court")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Day accessed"), wxTRANSLATE("Example: 1"))
        .WordName(wxT("DayAccessed")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Department"), wxTRANSLATE("Example: Department of Physics"))
        .WordName(wxT("Department")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Director"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Director")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Distributor"), wxTRANSLATE("Example: Acme Inc"))
        .WordName(wxT("Distributor")).OpenDocumentName(wxT(""));

    AddField(wxT("DOI"), wxTRANSLATE("The Digital Object Identifier. Example: 10.1000/182"))
        .WordName(wxT("DOI")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Internet site title"), wxTRANSLATE("Example: Jutoh"))
        .WordName(wxT("InternetSiteTitle")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Interviewee"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Interviewee")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Interviewer"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Interviewer")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Inventor"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Inventor")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Issue"), wxTRANSLATE("Example: 1"))
        .WordName(wxT("Issue")).OpenDocumentName(wxT("number"));

    AddField(wxTRANSLATE("Medium"), wxTRANSLATE("Example: DVD"))
        .WordName(wxT("Medium")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Month accessed"), wxTRANSLATE("Example: March"))
        .WordName(wxT("MonthAccessed")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Number of volumes"), wxTRANSLATE("Example: 1"))
        .WordName(wxT("NumberOfVolumes")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Patent number"), wxTRANSLATE("Example: 456,789"))
        .WordName(wxT("PatentNumber")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Patent type"), wxTRANSLATE("Example: Software"))
        .WordName(wxT("Type")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Performer"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Performer")).OpenDocumentName(wxT("")).IsPerson();

    // Use Journal instead
#if 0
    // TODO: is this equivalent to Series in ODT? Or maybe Journal
    AddField(wxT("Periodical title"))
        .WordName(wxT("PeriodicalTitle")).OpenDocumentName(wxT(""));
#endif

    AddField(wxTRANSLATE("Producer"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("ProducerName")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Production company"), wxTRANSLATE("Example: Acme Inc"))
        .WordName(wxT("ProductionCompany")).OpenDocumentName(wxT(""));

    // TODO: is this equivalent to an existing field?
    AddField(wxTRANSLATE("Publication title"), wxEmptyString)
        .WordName(wxT("PublicationTitle")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Recording number"), wxTRANSLATE("Example: 1234"))
        .WordName(wxT("RecordingNumber")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Reporter"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Reporter")).OpenDocumentName(wxT("")).IsPerson();

    // TODO: example?
    AddField(wxTRANSLATE("Short title"), wxEmptyString)
        .WordName(wxT("ShortTitle")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("State/Province"), wxTRANSLATE("Example: California"))
        .WordName(wxT("StateProvince")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Station"), wxTRANSLATE("Example: BBC Radio 4"))
        .WordName(wxT("Station")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Theater"), wxTRANSLATE("Example: The Playhouse"))
        .WordName(wxT("Theater")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Translator"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Translator")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Version"), wxTRANSLATE("Example: 1"))
        .WordName(wxT("Version")).OpenDocumentName(wxT(""));

    AddField(wxTRANSLATE("Writer"), wxTRANSLATE("Example: Dr. Felicity Plunkett; James Smith"))
        .WordName(wxT("Writer")).OpenDocumentName(wxT("")).IsPerson();

    AddField(wxTRANSLATE("Year accessed"), wxTRANSLATE("Example: 2014"))
        .WordName(wxT("YearAccessed")).OpenDocumentName(wxT(""));

    // These are the fields defined in Word but not yet defined here
    // City (subsumed into Address), CountryRegion (ditto), StateProvince

    GetTypeDescriptions().Clear();

    // TODO: add descriptions

    // Note: LibreOffice has several different kinds of proceedings, which have the same
    // name in the UI, confusingly.
/*
    Name            Name in UI
    conference      Conference proceedings: BibText compatibility, same as inproceedings
    inproceedings   Conference proceedings
    proceedings     Conference proceedings

    http://en.libreofficeforum.org/node/6907

*/

    // 1) OpenDocument types (including Word equivalents if any)
    AddType(wxT("Article"))
        //.ODTName(wxT("article"))
        .ImportantFields(wxT("Short name,Title,Author,Corporate author,Year,Month,Journal,Pages,Note"))
        .OtherFields(wxT("City,State/Province,Country/Region,Day,Editor,Publisher,Volume,Short title,Standard number,Edition,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Book"))
        //.ODTName(wxT("book"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Year,City,Publisher,Standard number"))
        .OtherFields(wxT("State/Province,Country/Region,Editor,Volume,Number of volumes,Translator,Short title,Pages,Edition,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Brochure")) // Brochures
        //.ODTName(wxT("booklet"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Year,City,Publisher"))
        .OtherFields(wxT("State/Province,Country/Region,Editor,Volume,Number of volumes,Translator,Short title,Standard number,Pages,Edition,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));

#if 0
    // Only for BibTeX compatibility - same as inproceedings - so don't have this for now.
    AddType(wxT("Conference proceedings")) // Conference proceedings (in LibreOffice, but wrong I think, since should be Conference). Fields are guessed
        //.ODTName(wxT("conference"))
        .ImportantFields(wxT("Short name,Conference name,City,Publisher,Year,Month,Day,Organisation"))
        .OtherFields(wxT("Editor,Volume,Number of volumes,Translator,Short title,Standard number,Pages,Edition,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
#endif

    AddType(wxT("Email")) // fields are guessed
        //.ODTName(wxT("email"))
        .ImportantFields(wxT("Short name,URL,Author,Corporate author,Year,Month,Day,Organisation"))
        .OtherFields(wxT("State/Province,Country/Region,Comments,Medium,Year accessed,Month accessed,Day accessed,DOI"));
    AddType(wxT("Book excerpt")) // Book excerpt
        //.ODTName(wxT("inbook"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Book author,Book title,Year,Pages,City,Publisher,Organisation"))
        .OtherFields(wxT("State/Province,Country/Region,Editor,Volume,Number of volumes,Translator,Short title,Standard number,Pages,Edition,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("In collection"))
        //.ODTName(wxT("incollection"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Book author,Book title,Year,Pages,City,Publisher,Organisation"))
        .OtherFields(wxT("State/Province,Country/Region,Editor,Volume,Number of volumes,Translator,Short title,Standard number,Pages,Edition,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Article in conference proceedings")) // Conference proceedings
        //.ODTName(wxT("inproceedings"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Year,Pages,Conference name,City,Publisher,Organisation"))
        .OtherFields(wxT("State/Province,Country/Region,Editor,Volume,Number of volumes,Translator,Short title,Standard number,Edition,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Journal"))
        //.ODTName(wxT("journal"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Year,City,Publisher,Organisation"))
        .OtherFields(wxT("State/Province,Country/Region,Editor,Volume,Number of volumes,Translator,Short title,Standard number,Pages,Edition,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Technical documentation")) // Techn. documentation
        //.ODTName(wxT("manual"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Year,City,Publisher,Organisation"))
        .OtherFields(wxT("State/Province,Country/Region,Editor,Volume,Number of volumes,Translator,Short title,Standard number,Pages,Edition,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Thesis")) // Thesis
        //.ODTName(wxT("mastersthesis"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Year,City,Publisher,Organisation"))
        .OtherFields(wxT("State/Province,Country/Region,Editor,Volume,Number of volumes,Translator,Short title,Standard number,Pages,Edition,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Miscellaneous")) // Miscellaneous
        //.ODTName(wxT("misc"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Publication title,Year,Month,Day,City,State/Province,Country/Region, Publisher"))
        .OtherFields(wxT("Editor,Pages,Volume,Edition,Issue,Translator,Compiler,Short title,Standard number,Comments,Medium,Year aAccessed,Month accessed,Day Accessed,URL,DOI"));
    AddType(wxT("Dissertation")) // Dissertation
        //.ODTName(wxT("phdthesis"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Year,City,Publisher,Organisation"))
        .OtherFields(wxT("Editor,Pages,Volume,Edition,Issue,Translator,Compiler,Short title,Standard number,Comments,Medium,Year aAccessed,Month accessed,Day Accessed,URL,DOI"));
    AddType(wxT("Conference proceedings")) // Reference to whole proceedings
        //.ODTName(wxT("proceedings"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Pages,Year,Conference name,City,Publisher"))
        .OtherFields(wxT("Editor,Volume,Short title,Standard number,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Research report")) // Research report
        //.ODTName(wxT("techreport"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Year,Publisher,City"))
        .OtherFields(wxT("Pages,Report type,Short title,Standard number,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Unpublished"))
        //.ODTName(wxT("unpublished"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Year,City,Organisation"))
        .OtherFields(wxT("Pages,Report type,Short title,Month,Day,Standard number,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Web site"))
        //.ODTName(wxT("www"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,Year,Month,Day,URL"))
        .OtherFields(wxT("Editor,Producer,Production company,Year accessed,Month accessed,Day accessed,Version,Short title,Standard number,Comments,Medium,DOI"));

    // 2) Word-only ones
    // Available types: Book (book), Book Section (inbook), Journal Article (article), Article in a Periodical (article),
    // Conference Proceedings (proceedings), Report (techreport), Web site (www), Document From Web site (www),
    // Electronic Source (new type: electronicsource), Art (new type: art), Sound Recording (new type: soundrecording),
    // Performance (new type: performance), Film (new type: film), Interview (new type: interview),
    // Patent (new type: patent), Case (new type: case), Miscellaneous (misc)

    AddType(wxT("Electronic source"))
        //.ODTName(wxT("electronicsource"))
        .ImportantFields(wxT("Short name,Author,Corporate author,Title,City,State/Province,Country/Region,Year,Month,Day"))
        .OtherFields(wxT("Publication title,Editor,Producer,Production company,Translator,Publisher,Edition,Medium,Volume,Short title,Standard number,Comments,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Art"))
        //.ODTName(wxT("art"))
        .ImportantFields(wxT("Short name,Artist,Title,Organisation,Publication title,City"))
        .OtherFields(wxT("State/Province,Country/Region,Publisher,Year,Pages,Short title,Comments,Medium,Year accessed,Month accessed,Day accessed, URL, DOI"));
    AddType(wxT("Sound recording"))
        //.ODTName(wxT("soundrecording"))
        .ImportantFields(wxT("Short name,Composer,Conductor,Performer,Title,Year,City,State/Province,Country/Region"))
        .OtherFields(wxT("Artist,Album title,Producer,Production company,Medium,Recording number,Short title,Standard number,Comments,Year accessed,Month accessed,Day accessed,URL, DOI"));
    AddType(wxT("Performance"))
        //.ODTName(wxT("performance"))
        .ImportantFields(wxT("Short name,Title,Writer,Performer,Theater,City,State/Province,Country/Region,Year,Month,Day"))
        .OtherFields(wxT("Producer,Production company,Director,Short title,Standard number,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Film"))
        //.ODTName(wxT("film"))
        .ImportantFields(wxT("Short name,Title,Director,Year"))
        .OtherFields(wxT("Performer,Producer,Production company,Country/Region,Distributor,Writer,Medium,Short title,Standard number,Comments,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Interview"))
        //.ODTName(wxT("interview"))
        .ImportantFields(wxT("Short name,Interviewee,Title,Interviewer,Year,Month,Day"))
        .OtherFields(wxT("Broadcast title,Publisher,Broadcaster,Station,City,State/Province,Country/Region,Editor,Translator,Compiler,Pages,Short title,Standard number,Comments,Medium,Year accessed,Month accessed,Day Accessed,URL,DOI"));
    AddType(wxT("Patent"))
        //.ODTName(wxT("patent"))
        .ImportantFields(wxT("Short name,Title,Inventor,Year,Country/Region,Patent type,Patent number"))
        .OtherFields(wxT("Month,Day,Author,Corporate author,Editor,Translator,Short title,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
    AddType(wxT("Case"))
        //.ODTName(wxT("case"))
        .ImportantFields(wxT("Short name,Title,Case number,Court,Year,Month,Day"))
        .OtherFields(wxT("Author,Corporate author,Reporter,City,Counsel,Abbreviated case number,Short title,Comments,Medium,Year accessed,Month accessed,Day accessed,URL,DOI"));
}

int wxRichTextBibDBTemplate::FindByName(const wxString& name)
{
    int i;
    for (i = 0; i < (int) m_templates.GetCount(); i++)
    {
        if (m_templates[i].GetName() == name)
            return i;
    }
    return -1;
}

// Adds a field description
wxRichTextBibFieldTemplate& wxRichTextBibDBTemplate::AddField(const wxString& name, const wxString& descr, const wxString& defaultValue)
{
    wxRichTextBibFieldTemplate& templ = AddField(wxVariant(defaultValue, name));
    templ.SetDescription(descr);
    return templ;
}

wxRichTextBibFieldTemplate& wxRichTextBibDBTemplate::AddField(const wxVariant& var)
{
    wxRichTextBibFieldTemplate templ;
    templ.SetVariant(var);
    //templ.SetDescription(descr);
    m_templates.Add(templ);

    return m_templates[m_templates.GetCount()-1];
}

// Finds a field description
wxRichTextBibFieldTemplate* wxRichTextBibDBTemplate::FindFieldDescription(const wxString& name) const
{
    size_t i;
    for (i = 0; i < m_templates.GetCount(); i++)
    {
        if (m_templates[i].GetName() == name)
            return & m_templates[i];
    }
    return NULL;
}

// Initialise the bib ref object with suitable fields using the field templates
void wxRichTextBibDBTemplate::InitialiseRef(wxRichTextBibRef& ref)
{
    size_t i;
    for (i = 0; i < m_templates.GetCount(); i++)
    {
        const wxRichTextBibFieldTemplate& templ = m_templates[i];
        wxString value;
        if (!templ.GetVariant().IsNull())
            value = templ.GetVariant().GetString();
        ref.SetProperty(templ.GetName(), value);
    }
}

// wxRichTextBibliographyProcessor

IMPLEMENT_CLASS(wxRichTextBibliographyProcessor, wxRichTextBufferManipulation)

long wxRichTextBibliographyProcessor::sm_syncDialogHelpId = -1;

// Find all the bibliography references in this buffer, allocating reference text ([1] or [SMART97])
// and returning the number of found objects.
int wxRichTextBibliographyProcessor::CollectBibliographyEntries(int& currentBibliographyItem, wxRichTextBuffer& buffer, const wxString& chapterTitle,
        wxRichTextBibInfo& info, wxRichTextBibRefDB& entries,
        long originalDocId, long bibliographysDocId, wxRichTextStyleSheet* destStyleSheet, bool interactive, wxWindow* parent, wxProgressNotifier* progress)
{
    wxRichTextBibliographySyncInfo syncInfo;
    return CollectBibliographyEntries(currentBibliographyItem, buffer, chapterTitle, info, entries, originalDocId, bibliographysDocId, destStyleSheet, interactive, parent, progress, syncInfo);
}

int wxRichTextBibliographyProcessor::CollectBibliographyEntries(int& currentBibliographyItem, wxRichTextBuffer& buffer, const wxString& chapterTitle,
        wxRichTextBibInfo& info, wxRichTextBibRefDB& entries,
        long originalDocId, long bibliographysDocId, wxRichTextStyleSheet* destStyleSheet, bool interactive, wxWindow* parent, wxProgressNotifier* progress, wxRichTextBibliographySyncInfo& syncInfo, bool doApply)
{
    int changedCount = 0;

    wxArrayString sourceDatabases = DataUtilities::StringToArray(info.GetCurrentDatabase(), wxT(","));

    wxRichTextIterator it(& buffer);
    it.FirstObject();
    while (it.HasObject())
    {
        wxRichTextObject* obj = it.GetCurrentObject();

        if (wxRichTextSpecialObject::IsSpecialObject(obj))
        {
            wxRichTextSpecialObject specialObject(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates(), obj);
            if (specialObject.GetName() == wxT("bib-ref"))
            {
                wxRichTextBibRef ref;
                ref.CopyFrom(specialObject);

                wxRichTextBibRef oldRef = ref;

                wxString oldCitation = ref.GetProperty(wxT("Citation"));
                wxString shortName = ref.GetProperty(wxT("Short name"));
                wxString oldCitationStyle = obj->GetProperties().GetProperty(wxT("Citation style"));
                wxString citationStyle = info.GetCitationStyle();

                // We have the working database (entries), the previous known set of
                // entres (internal database at position zero in the databases),
                // and optionally, source databases to search in.

                // Possibilities:
                // 1. Citation and database are in agreement.
                // 2. Citation and database are different. When not interactive: use database value but DON'T copy to content.
                // 3. Citation and database are different. When interactive: if keeping content, copy content to database and save any changes to the reference link/number to content.
                // 4. Citation and database are different. When interactive: if keeping db ref, copy database ref to content and save any changes to the reference link/number to content.
                // 5. Citation and database are different. When interactive: if choosing not to do anything to resolve, use database value but DON'T copy to content.

                // In the above, when keeping content, we still want to update any citation number/link and save to content,
                // so we could keep 2 copies of the local citation before saving: one where fields are unmodified (but essential updates are done) and one where fields are modified.

                wxString newCitation;

                bool applyToContent = false;
                bool applyToDatabase = false;

                // (1) Look in the working database, that started off empty.
                int idx = entries.FindByShortName(shortName);
                if (idx != -1)
                {
                    // If we already found it in our working database, we already looked in
                    // source databases and the internal database, so no need to look further.
                    wxRichTextBibRef& existingRef = entries.GetBibRefs()[idx];
                    ref.GetProperties() = existingRef.GetProperties();
                    existingRef.GetProperties() = ref.GetProperties();
                    ref.SetCitationNumber(existingRef.GetCitationNumber());
                    ref.SetCitation(existingRef.GetCitation());
                    ref.SetCitationPrefix(existingRef.GetCitationPrefix());
                    ref.SetCitationPostfix(existingRef.GetCitationPostfix());
                    ref.SetURL(existingRef.GetURL());
                }
                else
                {
                    // (2) Search in source databases and internal database. Let's assume that
                    // that the internal database takes priority over the source ones, so you can
                    // override the source database. The user can clear the internal one to update
                    // everything cleanly from the source database.
                    // Also taking from the internal DB first means we can sort it, and then
                    // run CollectBibliographyEntries again. To output all references, transfer all
                    // to Internal database, and call CollectBibliographyEntries a 2nd time.

                    size_t i;
                    for (i = 0; i < info.GetBibs().GetCount(); i++)
                    {
                        wxRichTextBibRefDB& db = info.GetBibs()[i];
                        if ((i == 0) || sourceDatabases.Index(db.GetName()) != wxNOT_FOUND)
                        {
                            int idxSource = db.FindByShortName(shortName);
                            // Don't merge, because this might not eliminate deleted fields in the original ref.
                            if (idxSource != -1)
                            {
                                wxRichTextBibRef& dbRef = db.GetBibRefs()[idxSource];

                                // NEW BEHAVIOUR
                                if (interactive && !(dbRef.GetProperties() == ref.GetProperties()))
                                {
                                    // This won't show a dialog if we've opted to apply to all.
                                    PromptToSyncEntries(db, ref, dbRef, syncInfo, parent, progress);

                                    // We want to actually have a situation where we keep
                                    // old field values in a content citation, but have the new
                                    // ref added to the internal database with updated links etc.
                                    // So we need to separate out change in internal database ref
                                    // and change in content citation.

                                    if (syncInfo.m_syncToContentCitation)
                                    {
                                        // TODO: mark DB as having been modified or check
                                        // project properties mark as modified.
                                        dbRef.SetProperties(ref.GetProperties());
                                        applyToDatabase = true;
                                    }
                                    else if (syncInfo.m_syncToDatabaseCitation)
                                    {
                                        ref.SetProperties(dbRef.GetProperties());
                                        applyToContent = true;
                                    }
                                    else
                                    {
                                        // Don't explicitly change the database or content, but use what we
                                        // find in the database.
                                        ref.GetProperties() = db.GetBibRefs()[idxSource].GetProperties();
                                    }
                                }
                                else
                                    // If not interactive, just assume we get the reference from the database
                                    ref.GetProperties() = db.GetBibRefs()[idxSource].GetProperties();

                                // Preserve the old custom citation
                                if (!oldRef.GetProperty(wxT("Custom citation")).IsEmpty() &&
                                    ref.GetProperty(wxT("Custom citation")).IsEmpty())
                                {
                                    ref.SetProperty(wxT("Custom citation"), oldRef.GetProperty(wxT("Custom citation")));
                                }
                            }
                        }
                    }

                    ref.SetCitationNumber(currentBibliographyItem);
                    info.FormatItem(ref, & entries, currentBibliographyItem);
                    wxString bookmark = shortName.Lower();
                    wxMakeBookmarkValid(bookmark);
                    ref.SetBibBookmark(bookmark);

                    ref.SetURL(wxString::Format(wxT("doc:%ld,%s"), bibliographysDocId, bookmark.c_str()));

                    entries.GetBibRefs().Add(ref);

                    currentBibliographyItem ++;
                }

                if (doApply && ((!(ref == oldRef)) || (citationStyle != oldCitationStyle)))
                {
                    info.FormatItem(ref, & entries, ref.GetCitationNumber());

                    // Also modify the oldRef object so that if we don't want to change
                    // the citation itself from the database, we don't have to - keep the original fields,
                    // but change the things that need to be updated dynamically.
                    oldRef.SetCitation(ref.GetCitation());
                    oldRef.SetCitationNumber(ref.GetCitationNumber());
                    oldRef.SetCitationPrefix(ref.GetCitationPrefix());
                    oldRef.SetCitationPostfix(ref.GetCitationPostfix());
                    oldRef.SetBibBookmark(ref.GetBibBookmark());
                    oldRef.SetURL(ref.GetURL());
                    
                    changedCount ++;

                    if (applyToContent)
                    {
                        // Wipe Field-* attributes first but ONLY if we're interactive
                        // and have therefore decided what is the canonical entry.
                        specialObject.ClearByPattern(wxT("Field-*"), true /* set to empty */);

                        // Apply the whole new reference to the content, fields and all,
                        // as found in a database.
                        ref.CopyTo(specialObject);
                    }
                    else
                    {
                        // We haven't explicitly had the go-ahead for updating the in-content citation,
                        // so use the old ref - but with new dynmically updated properties set.
                        oldRef.CopyTo(specialObject);
                    }
                    specialObject.GetTemplate()->UpdateFieldLabels(specialObject);
                    // We don't want to clear any other properties that might be set in this object,
                    // just DB ref fields.
                    specialObject.ClearByPattern(wxT("Field-*"), obj->GetProperties(), true /* set to empty */);
                    specialObject.Apply(obj);
                }

                obj->GetProperties().SetProperty(wxT("Citation style"), citationStyle);
            }
            else if (wxRichTextSpecialObject::IsBufferObject(obj))
            {
                // Recurse into other objects that contain a buffer of further content
                wxRichTextSpecialObject specialObject(obj);
                wxRichTextBufferObjectInfo objInfo(specialObject);
                wxRichTextBuffer objBuffer;
                objInfo.CopyToBuffer(objBuffer);

                int subcount = CollectBibliographyEntries(currentBibliographyItem, objBuffer, chapterTitle,
                    info, entries, originalDocId, bibliographysDocId, destStyleSheet, interactive, parent, progress, syncInfo);
                if (subcount > 0 && doApply)
                {
                    objInfo.CopyFromBuffer(objBuffer);
                    objInfo.CopyTo(specialObject);
                    specialObject.Apply(obj);

                    changedCount += subcount;
                }
            }
        }

        it.NextObject();
    }

    return changedCount;
}

bool wxRichTextBibliographyProcessor::UpdateRefFromDatabase(wxRichTextBibRef& ref, const wxRichTextBibInfo& info)
{
    wxString shortName = ref.GetProperty(wxT("Short name"));
    size_t i;
    for (i = 0; i < info.GetBibs().GetCount(); i++)
    {
        wxRichTextBibRefDB& db = info.GetBibs()[i];
        int idxSource = db.FindByShortName(shortName);
        // Don't merge, because this might not eliminate deleted fields in the original ref.
        if (idxSource != -1)
        {
            wxRichTextBibRef& dbRef = db.GetBibRefs()[idxSource];

            // Get the reference from the database
            ref.GetProperties() = db.GetBibRefs()[idxSource].GetProperties();

            return true;
        }
    }
    return false;
}

// Helper for CollectBibliographyEntries for when entries don't match
bool wxRichTextBibliographyProcessor::PromptToSyncEntries(wxRichTextBibRefDB& db, wxRichTextBibRef& contentEntry, wxRichTextBibRef& databaseEntry, wxRichTextBibliographySyncInfo& syncInfo, wxWindow* parent, wxProgressNotifier* progress)
{
    if (syncInfo.m_applyToAll)
        return true;

    if (progress)
        progress->Hide();

    wxString dbName(db.GetName());
    wxMessageDialogEx dialog;
    wxString msg(wxString::Format(_("There was a difference between the citation in the text, and the citation in the database '%s'. Choose which one to keep, or ignore the differences for now."), dbName.c_str()));
    dialog.SetShowApplyToAll(true);
    dialog.SetYesLabel(_("Keep &Content Citation"));
    dialog.SetNoLabel(_("Keep &Database Citation"));
    dialog.SetCancelLabel(_("&Ignore"));
    dialog.SetHelpId(GetSyncDialogHelpId());
    dialog.SetShowHtmlWindow(true);

    wxString html;
    html << wxT("<html><body>");

    // TODO: colours etc.

    html << wxT("<h3>") << _("Citation in content") << wxT("</h3>\n");

    size_t i;
    for (i = 0; i < contentEntry.GetProperties().GetCount(); i++)
    {
        wxString name(contentEntry.GetProperties().GetProperties()[i].GetName());
        wxString value(contentEntry.GetProperties().GetProperties()[i].GetString());

        bool include = true;
        bool isDifferent = false;
        int idx = databaseEntry.GetProperties().Find(name);
        if (idx == wxNOT_FOUND)
        {
            if (value.IsEmpty())
                include = false;
            else
                isDifferent = true;
        }
        else
        {
            wxString otherValue(databaseEntry.GetProperties().GetProperties()[idx].GetString());
            if (!otherValue.IsEmpty() && (otherValue != value))
                isDifferent = true;
            else if (otherValue.IsEmpty() && value.IsEmpty())
                include = false;
        }

        if (include)
        {
            if (isDifferent)
                html << wxT("<font color=\"#FF0000\">");
            html << DataUtilities::TextToHTML(name) << wxT(": ") << DataUtilities::TextToHTML(value);
            if (isDifferent)
                html << wxT("</font>");
            html << wxT("<br>");
        }
    }

    html << wxT("<h3>") << _("Citation in database") << wxT("</h3>\n");

    for (i = 0; i < databaseEntry.GetProperties().GetCount(); i++)
    {
        wxString name(databaseEntry.GetProperties().GetProperties()[i].GetName());
        wxString value(databaseEntry.GetProperties().GetProperties()[i].GetString());

        bool include = true;
        bool isDifferent = false;
        int idx = contentEntry.GetProperties().Find(name);
        if (idx == wxNOT_FOUND)
        {
            if (value.IsEmpty())
                include = false;
            else
                isDifferent = true;
        }
        else
        {
            wxString otherValue(contentEntry.GetProperties().GetProperties()[idx].GetString());
            if (!otherValue.IsEmpty() && (otherValue != value))
                isDifferent = true;
            else if (otherValue.IsEmpty() && value.IsEmpty())
                include = false;
        }

        if (include)
        {
            if (isDifferent)
                html << wxT("<font color=\"#FF0000\">");
            html << DataUtilities::TextToHTML(name) << wxT(": ") << DataUtilities::TextToHTML(value);
            if (isDifferent)
                html << wxT("</font>");
            html << wxT("<br>");
        }
    }

    html << wxT("</body></html>");

    long flags = wxYES|wxNO|wxCANCEL;

    if (GetSyncDialogHelpId() != -1)
        flags |= wxHELP;

    dialog.Create(parent, msg, _("Synchronize Citations"), flags);
    dialog.SetHtmlPage(html);

    int ans = dialog.ShowModal();

    syncInfo.m_applyToAll = dialog.GetApplyToAll();
    if (ans == wxID_CANCEL)
    {
        syncInfo.m_syncToContentCitation = false;
        syncInfo.m_syncToDatabaseCitation = false;
    }
    else if (ans == wxID_YES)
    {
        syncInfo.m_syncToContentCitation = true;
        syncInfo.m_syncToDatabaseCitation = false;
    }
    else if (ans == wxID_NO)
    {
        syncInfo.m_syncToContentCitation = false;
        syncInfo.m_syncToDatabaseCitation = true;
    }

    if (progress)
        progress->Show(-1);

    return true;
}

// Add a bibliography reference to a buffer
bool wxRichTextBibliographyProcessor::AddBibRef(wxRichTextBuffer& buffer, wxRichTextBibInfo& info, wxRichTextBibRef& bibref, wxRichTextBibliographyFormatInterpreter& interpreter, wxRichTextSpecialObjectTemplates* specialObjectTemplates)
{
    wxString bookmark = bibref.GetBibBookmark();

    // Construct a buffer containing all the content for this entry, including section tags,
    // and then append it to the buffer.
    interpreter.GetBuffer().Clear();
    wxRichTextParagraph* p = new wxRichTextParagraph;
    interpreter.GetBuffer().AppendChild(p);

    int citationNumber = bibref.GetCitationNumber();

    interpreter.SetProperties(bibref.GetProperties());
    interpreter.GetProperties().SetProperty(wxT("Number"), wxString::Format(wxT("%d"), citationNumber));
    interpreter.SetInfo(& info);
    interpreter.SetExtraProperties(); // Set FormatAsList

    if (!interpreter.Execute() && !interpreter.GetLog().IsEmpty())
        wxLogWarning(interpreter.GetLog());
    
    wxRichTextIterator it(& interpreter.GetBuffer());
    it.FirstParagraph();
    wxRichTextParagraph* firstParagraph = NULL;
    wxRichTextParagraph* lastParagraph = NULL;
    
    // Use a container (div) for the note
    bool useContainer = false;
    useContainer = info.GetEpubMarkupForBibliography();

    //wxRichTextParagraphStyleDefinition* bibStyleDefinition = buffer.GetStyleSheet()->FindParagraphStyle(info.GetEntryStyle());

    while (it.HasParagraph())
    {
        wxRichTextParagraph* para = wxDynamicCast(it.GetCurrentParagraph()->Clone(), wxRichTextParagraph);
        if (para)
        {
            if (!firstParagraph)
                firstParagraph = para;

            para->GetAttributes().SetParagraphStyleName(info.GetEntryStyle());
            
            if (firstParagraph == para && info.GetUseList() && !info.GetEntryListStyle().IsEmpty() && (info.GetEntryListStyle() != wxT("(none)")))
            {
                para->GetAttributes().SetListStyleName(info.GetEntryListStyle());
                para->GetAttributes().SetOutlineLevel(0);
                para->GetAttributes().SetBulletNumber(citationNumber);

                para->GetProperties().SetProperty(wxT("ListItemEpubType"), wxT("biblioentry"));
            }
            else
                para->GetProperties().SetProperty(wxT("Epub type"), wxT("biblioentry"));
            
            buffer.AppendChild(para);            
        }
        it.NextParagraph();

        if (!it.HasParagraph())
            lastParagraph = para;
    }

    if (useContainer && firstParagraph && lastParagraph)
    {
        wxRichTextCompositeObject* parent = wxDynamicCast(firstParagraph->GetParent(), wxRichTextCompositeObject);
#if wxRTC_USE_TAGS_FOR_BIBENTRIES
        wxString containerTag = wxT("section");
#else
        wxString containerTag = wxT("div");
#endif

        bool useOldMethod = false;

#if wxRTC_USE_TAGS_FOR_BIBENTRIES
        // Start tag
        wxRichTextField* startTag = RichTextUtilities::InsertTag(containerTag, true /* start tag */, parent, firstParagraph,
            wxT("Normal"), wxT("biblioentry"));
        if (!startTag)
        {
            containerTag = wxT("div");
            useOldMethod = true;
        }
        else
        {
            // End tag
            wxRichTextParagraph* nextPara = wxDynamicCast(RichTextUtilities::GetNextSibling(lastParagraph), wxRichTextParagraph);
            /* wxRichTextField* endTag = */ RichTextUtilities::InsertTag(containerTag, false /* end tag */, parent, nextPara);
        }
#else
        useOldMethod = true;
#endif
        if (useOldMethod)
        {
            // This only really makes sense when generating footnotes as part of preprocessing,
            // since then we immediately export to HTML rather than keep in the project.
            // Although, it would be OK in the endnotes so long as we didn't edit it and
            // remove properties.
            if (firstParagraph)
            {
                firstParagraph->GetProperties().SetProperty(containerTag + wxT("-start"), true);

                wxString htmlAttributes(wxT("epub:type=\"biblioentry\" id=\""));
                htmlAttributes += bookmark;
                htmlAttributes += wxT("\"");
                firstParagraph->GetProperties().SetProperty(containerTag + wxT("-attributes"), htmlAttributes);
            }

            if (lastParagraph)
            {
                lastParagraph->GetProperties().SetProperty(containerTag + wxT("-end"), true);
            }
        }
    }

    if (firstParagraph)
        firstParagraph->GetProperties().SetProperty(wxT("Id"), bookmark);

    return true;
}

// Get all people referenced in this field, assuming they are separated by semicolons.
wxArrayString wxRichTextBibliographyName::GetPeople(const wxString& str)
{
    return DataUtilities::StringToArray(str, wxT(";"));
}

// Get the surnames of all people referenced in this field, assuming they are separated by semicolons.
wxArrayString wxRichTextBibliographyName::GetPeopleSurnames(const wxString& str)
{
    wxArrayString arr = GetPeople(str);
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        arr[i] = GetSurname(arr[i]);
    }
    return arr;
}

// Get forenames and surname
bool wxRichTextBibliographyName::GetNames(const wxString& person, wxString& forenames, wxString& surname)
{
    wxString str(person);
    str.Trim(true); str.Trim(false);
    int idx = str.Find(wxT(','));
    if (idx != wxNOT_FOUND)
    {
        surname = str.BeforeFirst(wxT(','));
        surname.Trim(true); surname.Trim(false);
        forenames = str.AfterFirst(wxT(','));
        forenames.Trim(true); forenames.Trim(false);
    }
    else
    {
        wxString before = str.BeforeLast(wxT(' '));
        if (before.IsEmpty())
        {
            forenames = wxEmptyString;
            surname = str;
        }
        else
        {
            forenames = before;
            surname = str.AfterLast(wxT(' '));
        }
    }
    return true;
}

// Get surname of a person
wxString wxRichTextBibliographyName::GetSurname(const wxString& person)
{
    wxString forenames, surname;
    GetNames(person, forenames, surname);
    return surname;
}

// Get name, surname last
wxString wxRichTextBibliographyName::GetNamesSurnameLast(const wxString& person)
{
    if (person.Find(wxT(',')) == wxNOT_FOUND)
        return person;
    else
    {
        wxString first, last;
        GetNames(person, first, last);
        wxString str;
        if (!first.IsEmpty())
        {
            str << first << wxT(" ");
        }
        str << last;
        return str;
    }
}

// Get name, surname last for all people
wxArrayString wxRichTextBibliographyName::GetNamesSurnameLastAll(const wxString& people)
{
    wxArrayString arrPeople = GetPeople(people);
    wxArrayString arr;
    size_t i;
    for (i = 0; i < arrPeople.GetCount(); i++)
    {
        arr.Add(GetNamesSurnameLast(arrPeople[i]));
    }
    return arr;
}

// Get name, surname first followed by a comma
wxString wxRichTextBibliographyName::GetNamesSurnameFirst(const wxString& person)
{
    if (person.Find(wxT(',')) != wxNOT_FOUND)
        return person;
    else
    {
        wxString first, last;
        GetNames(person, first, last);
        wxString str;
        str << last;
        if (!first.IsEmpty())
        {
            str << wxT(", ") << first;
        }
        return str;
    }
}

// Get name, surname first followed by a comma, for all people
wxArrayString wxRichTextBibliographyName::GetNamesSurnameFirstAll(const wxString& people)
{
    wxArrayString arrPeople = GetPeople(people);
    wxArrayString arr;
    size_t i;
    for (i = 0; i < arrPeople.GetCount(); i++)
    {
        arr.Add(GetNamesSurnameFirst(arrPeople[i]));
    }
    return arr;
}

// wxRichTextBibFormattingTemplate

WX_DEFINE_OBJARRAY(wxRichTextBibFormattingTemplateArray);

bool wxRichTextBibFormattingTemplate::operator ==(const wxRichTextBibFormattingTemplate& info) const
{
    return (m_name == info.m_name && m_description == info.m_description && m_xml == info.m_xml);
}

void wxRichTextBibFormattingTemplate::Copy(const wxRichTextBibFormattingTemplate& info)
{
    m_name = info.m_name;
    m_description = info.m_description;
    m_xml = info.m_xml;
}

bool wxRichTextBibFormattingTemplate::Write(wxOutputStream& stream, wxDataOutputStream& dataStream, wxDataStreamHelper& helper)
{
    helper.Write(m_name, wxT("name"));
    helper.Write(m_xml, wxT("xml"));
    helper.Write(m_description, wxT("description"));
    helper.WriteEnd();

    return true;
}

bool wxRichTextBibFormattingTemplate::Read(wxInputStream& stream, wxDataInputStream& dataStream, wxDataStreamHelper& helper)
{
    wxVariant v;
    while (helper.Read(v))
    {
        wxString name(v.GetName());
        if (name == wxT("name"))
            m_name = v.GetString();
        else if (name == wxT("xml"))
            m_xml = v.GetString();
        else if (name == wxT("description"))
            m_description = v.GetString();
        v.MakeNull();
    }
    return true;
}

void wxRichTextBibFormattingTemplate::Init()
{
}

static const wxChar* g_defaultFormattingTemplate =
wxT("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n\
<xi version=\"1.0.0.0\">\n\
\n\
    <!-- Use the new variable Id so we can change it easily -->\n\
    <set name=\"Id\" value-of=\"Number\"/>\n\n\
    <!-- Specify the person separator -->\n\
    <set name=\"PersonSeparator\" value-of=\"; \"/>\n\
\n\
    <!-- A catch-all formatting clause -->\n\
    <write if-variable-neq=\"FormatAsList\" value=\"1\">\n\
        <variable name=\"Id\"/>\n\
        <text value=\". \"/>\n\
    </write>\n\
    <write if-variable-set=\"Title\">\n\
        <variable name=\"Title\"/>\n\
    </write>\n\
    <write if-variable-set=\"Book\">\n\
        <text value=\", \"/>\n\
        <variable name=\"Book\"/>\n\
    </write>\n\
    <write if-variable-set=\"Author\">\n\
        <text value=\", \"/>\n\
        <variable name=\"Author.surnameslast\"/>\n\
    </write>\n\
    <write if-variable-set=\"Corporate author\">\n\
        <text value=\", \"/>\n\
        <variable name=\"Corporate author\"/>\n\
    </write>\n\
    <write if-variable-set=\"Journal\">\n\
        <text value=\", \"/>\n\
        <variable name=\"Journal\"/>\n\
    </write>\n\
    <write if-variable-set=\"Year\">\n\
        <text value=\", \"/>\n\
        <variable name=\"Year\"/>\n\
    </write>\n\
    <write if-variable-set=\"City\">\n\
        <text value=\", \"/>\n\
        <variable name=\"City\"/>\n\
    </write>\n\
    <write>\n\
        <text value=\".\"/>\n\
    </write>\n\
    <finish/>\n\
</xi>\n\
");

void wxRichTextBibFormattingTemplate::InitDefaultTemplate()
{
    m_xml = g_defaultFormattingTemplate;
}

// wxRichTextBibFormattingTemplates

bool wxRichTextBibFormattingTemplates::operator ==(const wxRichTextBibFormattingTemplates& info) const
{
    if (GetTemplates().GetCount() != info.GetTemplates().GetCount())
        return false;

    size_t i;
    for (i = 0; i < GetTemplates().GetCount(); i++)
    {
        if (!(GetTemplates()[i] == info.GetTemplates()[i]))
            return false;
    }

    return true;
}

void wxRichTextBibFormattingTemplates::Copy(const wxRichTextBibFormattingTemplates& info)
{
    m_templates = info.GetTemplates();
}

bool wxRichTextBibFormattingTemplates::Write(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write((int) GetTemplates().GetCount(), wxT("template-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < GetTemplates().GetCount(); i++)
    {
        GetTemplates()[i].Write(stream, dataStream, helper);
    }

    return true;
}

bool wxRichTextBibFormattingTemplates::Read(wxInputStream& stream)
{
    GetTemplates().Clear();

    wxDataInputStream dataStream(stream);
    wxDataStreamHelper helper(stream, dataStream);

    int count = 0;
    wxVariant v;
    while (helper.Read(v))
    {
        wxString name(v.GetName());
        if (name == wxT("template-count"))
        {
            count = v.GetInteger();
        }
        v.MakeNull();
    }

    int i;
    for (i = 0; i < count; i++)
    {
        wxRichTextBibFormattingTemplate templ;
        templ.Read(stream, dataStream, helper);
        GetTemplates().Add(templ);
    }

    return true;
}

void wxRichTextBibFormattingTemplates::Init()
{
}

int wxRichTextBibFormattingTemplates::FindTemplate(const wxString& name) const
{
    int i;
    for (i = 0; i < (int) GetTemplates().GetCount(); i++)
    {
        if (GetTemplates()[i].GetName() == name)
            return i;
    }
    return -1;
}

wxArrayString wxRichTextBibFormattingTemplates::GetTemplateNames() const
{
    wxArrayString names;
    int i;
    for (i = 0; i < (int) GetTemplates().GetCount(); i++)
    {
        names.Add(GetTemplates()[i].GetName());
    }
    return names;
}

// wxRichTextBibliographyFormatInterpreter

IMPLEMENT_CLASS(wxRichTextBibliographyFormatInterpreter, xiInterpreter)

void wxRichTextBibliographyFormatInterpreter::Init()
{
    m_info = NULL;
    m_styleSheet = NULL;
    AddHandler(new xiWriteCommandHandler(wxT("write")));
}

wxRichTextBibliographyFormatInterpreter::~wxRichTextBibliographyFormatInterpreter()
{
    CleanUpHandlers();
}

void wxRichTextBibliographyFormatInterpreter::Copy(const wxRichTextBibliographyFormatInterpreter& info)
{
    xiInterpreter::Copy(info);

    m_properties = info.m_properties;
}

// Variable access - override in derived class
bool wxRichTextBibliographyFormatInterpreter::HasVariable(const wxString& name)
{
    return m_properties.HasProperty(name);
}

wxVariant wxRichTextBibliographyFormatInterpreter::GetVariableValue(const wxString& name)
{
    // Check for . syntax
    wxString actualName = name;
    wxString operation;
    wxString personSeparator;
    if (actualName.Find(wxT('.')) != wxNOT_FOUND)
    {
        wxString left = actualName.BeforeLast(wxT('.'));
        wxString right = actualName.AfterLast(wxT('.')).Lower();
        if (right == wxT("surname") ||
            right == wxT("surnames") ||
            right == wxT("forenames") ||
            right == wxT("surnamelast") ||
            right == wxT("surnamefirst") ||
            right == wxT("surnameslast") ||
            right == wxT("surnamesfirst")
            )
        {
            actualName = left;
            operation = right;
        }
    }

    wxVariant var = m_properties.GetProperty(actualName);
    if (var.IsNull())
        var = wxEmptyString;

    if (!operation.IsEmpty())
    {
        personSeparator = m_properties.GetPropertyString(wxT("PersonSeparator"));
        if (personSeparator.IsEmpty())
            personSeparator = wxT("; ");
    }

    if (operation == wxT("surname"))
    {
        wxString value = var.GetString();
        wxArrayString people = wxRichTextBibliographyName::GetPeople(value);
        if (people.GetCount() > 0)
            var = wxRichTextBibliographyName::GetSurname(people[0]);
    }
    else if (operation == wxT("surnames"))
    {
        wxString value = var.GetString();
        wxArrayString people = wxRichTextBibliographyName::GetPeopleSurnames(value);
        if (people.GetCount() > 0)
            var = DataUtilities::ArrayToString(people, personSeparator);
    }
    else if (operation == wxT("forenames"))
    {
        wxString value = var.GetString();
        wxString forenames, surname;
        wxArrayString people = wxRichTextBibliographyName::GetPeople(value);
        if (people.GetCount() > 0)
        {
            wxRichTextBibliographyName::GetNames(people[0], forenames, surname);
            var = forenames;
        }
    }
    else if (operation == wxT("surnamelast"))
    {
        wxString value = var.GetString();
        wxArrayString people = wxRichTextBibliographyName::GetPeople(value);
        if (people.GetCount() > 0)
        {
            var = wxRichTextBibliographyName::GetNamesSurnameLast(people[0]);
        }
    }
    else if (operation == wxT("surnamefirst"))
    {
        wxString value = var.GetString();
        wxArrayString people = wxRichTextBibliographyName::GetPeople(value);
        if (people.GetCount() > 0)
        {
            var = wxRichTextBibliographyName::GetNamesSurnameFirst(people[0]);
        }
    }
    else if (operation == wxT("surnamesfirst"))
    {
        wxString value = var.GetString();
        var = DataUtilities::ArrayToString(wxRichTextBibliographyName::GetNamesSurnameFirstAll(value), personSeparator);
    }
    else if (operation == wxT("surnameslast"))
    {
        wxString value = var.GetString();
        var = DataUtilities::ArrayToString(wxRichTextBibliographyName::GetNamesSurnameLastAll(value), personSeparator);
    }
    return var;
}

void wxRichTextBibliographyFormatInterpreter::SetVariableValue(const wxString& name, const wxVariant& value)
{
    m_properties.SetProperty(name, value);
}

// Set some properties from the bibliography settings that may be useful
// for scripts
void wxRichTextBibliographyFormatInterpreter::SetExtraProperties()
{
    if (GetInfo())
    {
        GetProperties().SetProperty(wxT("FormatAsList"), GetInfo()->GetUseList() ? wxT("1") : wxT("0"));
    }
}


// xiWriteCommandHandler

int xiWriteCommandHandler::Execute(wxXmlNode* node, xiInterpreter* xi)
{
    wxRichTextBibliographyFormatInterpreter* bi = wxDynamicCast(xi, wxRichTextBibliographyFormatInterpreter);
    if (!bi)
        return xiInterpreter::FAILURE;

    if (bi->GetBuffer().GetChildCount() == 0)
    {
        wxRichTextParagraph* para = new wxRichTextParagraph;
        if (bi->GetInfo())
            para->GetAttributes().SetParagraphStyleName(bi->GetInfo()->GetEntryStyle());
        bi->GetBuffer().AppendChild(para);
    }

    wxRichTextParagraph* para = wxDynamicCast(bi->GetBuffer().GetChild(bi->GetBuffer().GetChildCount()-1), wxRichTextParagraph);

    wxString styleName = node->GetAttribute(wxT("style"), wxEmptyString);
    wxString overallAttributes = node->GetAttribute(wxT("attributes"), wxEmptyString);
    wxString ifVariableSet = node->GetAttribute(wxT("if-variable-set"), wxEmptyString);
    wxString ifVariableEq = node->GetAttribute(wxT("if-variable-eq"), wxEmptyString);
    wxString ifVariableNeq = node->GetAttribute(wxT("if-variable-neq"), wxEmptyString);
    wxString value = node->GetAttribute(wxT("value"), wxEmptyString);
    if (!ifVariableSet.IsEmpty())
    {
        wxVariant var = xi->GetVariableValue(ifVariableSet);
        if (var.IsNull() || var.GetString().IsEmpty())
            return xiInterpreter::SUCCESS;
    }
    if (!ifVariableEq.IsEmpty())
    {
        wxVariant var = xi->GetVariableValue(ifVariableEq);
        wxString value1 = var.IsNull() ? wxString() : var.GetString();
        if (value != value1)
            return xiInterpreter::SUCCESS;
    }
    if (!ifVariableNeq.IsEmpty())
    {
        wxVariant var = xi->GetVariableValue(ifVariableNeq);
        wxString value1 = var.IsNull() ? wxString() : var.GetString();
        if (value == value1)
            return xiInterpreter::SUCCESS;
    }

    wxXmlNode* child = node->GetChildren();
    while (child)
    {
        if ((child->GetName() == wxT("variable")) || (child->GetName() == wxT("text")))
        {
            wxString value;

            if (child->GetName() == wxT("variable"))
            {
                wxString varName = child->GetAttribute(wxT("name"), wxEmptyString);
                if (!varName.IsEmpty())
                {
                    value = xi->GetVariableValue(varName).GetString();
                }
            }
            else if (child->GetName() == wxT("text"))
            {
                value = child->GetAttribute(wxT("value"), wxEmptyString);
            }

            if (!value.IsEmpty())
            {
                bool success = false;
                if (ContainsHTML(value))
                {
                    wxString htmlValue(value);

                    // Let's parse the simple HTML inside the string and convert it to wxRichTextBuffer formatting.
                    // First, correct a potential mistake with the presence of a non-HTML ampersand.
                    htmlValue.Replace(wxT(" & "), wxT(" &amp; "));

                    wxRichTextBuffer buffer;
                    buffer.SetStyleSheet(bi->GetStyleSheet());
                    wxStringInputStream stream(htmlValue);
                    wxRichTextHTMLAdvHandler handler;
                    if (handler.LoadFile(& buffer, stream))
                    {
                        wxRichTextParagraph* firstPara = wxDynamicCast(buffer.GetChildAtPosition(0), wxRichTextParagraph);
                        if (firstPara && firstPara->GetChildCount() > 0)
                        {
                            AddStylingParagraph(child, firstPara, styleName, overallAttributes, bi);

                            // Now copy children to our actual buffer
                            wxRichTextObjectList::compatibility_iterator node2 = firstPara->GetChildren().GetFirst();
                            while (node2)
                            {
                                wxRichTextObject* obj = node2->GetData();

                                para->AppendChild(obj->Clone());

                                node2 = node2->GetNext();
                            }

                            success = true;
                        }
                    }
                    buffer.SetStyleSheet(NULL);
                }

                if (!success)
                {
                    wxRichTextPlainText* text = new wxRichTextPlainText(value);

                    AddStyling(child, text, styleName, overallAttributes, bi);

                    para->AppendChild(text);
                }
            }
        }
        else
        {
            wxString name = child->GetName();
            bi->Log(wxString::Format(_("Unrecognised command '%s'."), name.c_str()));
        }

        child = child->GetNext();
    }

    return xiInterpreter::SUCCESS;
}

// Add styling to the child
void xiWriteCommandHandler::DetermineStyling(wxXmlNode* child, const wxString& overallStyle, const wxString& overallAttributes, wxRichTextBibliographyFormatInterpreter* bi, wxString& characterStyleName, wxRichTextCharacterStyleDefinition** def)
{
    wxString urlName = child->GetAttribute(wxT("url-name"), wxEmptyString);
    wxString thisStyle = child->GetAttribute(wxT("style"), wxEmptyString);
    wxString thisAttributes = child->GetAttribute(wxT("attributes"), wxEmptyString);
    if (thisStyle.IsEmpty() && thisAttributes.IsEmpty())
        thisStyle = overallStyle;
    if (thisAttributes.IsEmpty() && thisStyle.IsEmpty())
        thisAttributes = overallAttributes;

    // Turn attributes into a style name
    if (!thisAttributes.IsEmpty())
    {
        wxArrayString actualAttributes(DataUtilities::StringToArray(thisAttributes.Lower(), wxT(",")));
        wxArrayString possibleAttributes(DataUtilities::StringToArray(wxT("strong,emphasis,underline,caps,smallcaps,superscript,subscript"), wxT(",")));

        wxRichTextAttr attr;
        wxString styleName(wxT("Bibliography"));
        size_t i;
        for (i = 0; i < possibleAttributes.GetCount(); i++)
        {
            wxString a = possibleAttributes[i];
            if (actualAttributes.Index(a) != wxNOT_FOUND)
            {
                wxString name = a;
                name[0] = wxToupper(name[0]);
                styleName << wxT(" ");
                styleName << name;

                if (a == wxT("strong"))
                    attr.SetFontWeight(wxFONTWEIGHT_BOLD);
                else if (a == wxT("emphasis"))
                    attr.SetFontStyle(wxFONTSTYLE_ITALIC);
                else if (a == wxT("underline"))
                    attr.SetFontUnderlined(true);
                else if (a == wxT("caps"))
                {
                    attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_CAPITALS);
                    attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_CAPITALS);
                }
                else if (a == wxT("smallcaps"))
                {
                    attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
                    attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS);
                }
                else if (a == wxT("superscript"))
                {
                    attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
                    attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SUPERSCRIPT);
                }
                else if (a == wxT("subscript"))
                {
                    attr.SetTextEffects(attr.GetTextEffects()|wxTEXT_ATTR_EFFECT_SUBSCRIPT);
                    attr.SetTextEffectFlags(attr.GetTextEffectFlags()|wxTEXT_ATTR_EFFECT_SUBSCRIPT);
                }
            }
        }

        if (!attr.IsDefault() && bi->GetStyleSheet())
        {
            (* def) = bi->GetStyleSheet()->FindCharacterStyle(styleName);
            if (!(*def))
            {
                (*def) = new wxRichTextCharacterStyleDefinition;
                (*def)->SetName(styleName);
                attr.SetCharacterStyleName(styleName);
                (*def)->SetStyle(attr);
                bi->GetStyleSheet()->AddCharacterStyle((*def));
            }

            characterStyleName = styleName;
        }
    }
    else
        characterStyleName = thisStyle;
}

// Does it contain HTML? Quick and dirty test
bool xiWriteCommandHandler::ContainsHTML(const wxString& value)
{
    wxString value2(value.Lower());

    return (
        (value2.Index(wxT("<b>")) != wxNOT_FOUND) ||
        (value2.Index(wxT("<strong>")) != wxNOT_FOUND) ||
        (value2.Index(wxT("<i>")) != wxNOT_FOUND) ||
        (value2.Index(wxT("<em>")) != wxNOT_FOUND) ||
        (value2.Index(wxT("<u>")) != wxNOT_FOUND) ||
        (value2.Index(wxT("<tt>")) != wxNOT_FOUND) ||
        (value2.Index(wxT("<sup>")) != wxNOT_FOUND) ||
        (value2.Index(wxT("<sub>")) != wxNOT_FOUND) ||
        (value2.Index(wxT("<font")) != wxNOT_FOUND) ||
        (value2.Index(wxT("&amp;")) != wxNOT_FOUND)
        );
}

// Add styling to the child
void xiWriteCommandHandler::AddStyling(wxXmlNode* child, wxRichTextObject* obj, const wxString& overallStyle, const wxString& overallAttributes, wxRichTextBibliographyFormatInterpreter* bi)
{
    wxString urlName = child->GetAttribute(wxT("url-name"), wxEmptyString);
    wxString thisStyle = child->GetAttribute(wxT("style"), wxEmptyString);

    wxString characterStyleName;
    wxRichTextCharacterStyleDefinition* def = NULL;
    DetermineStyling(child, overallStyle, overallAttributes, bi, characterStyleName, & def);

    if (!characterStyleName.IsEmpty())
        obj->GetAttributes().SetCharacterStyleName(characterStyleName);

    if (!urlName.IsEmpty())
    {
        wxString urlValue = bi->GetVariableValue(urlName);
        if (!urlValue.IsEmpty())
        {
            if (urlValue.Find(wxT("://")) == wxNOT_FOUND)
                urlValue = wxString(wxT("http://")) + urlValue;
            obj->GetAttributes().SetURL(urlValue);
            if (thisStyle.IsEmpty() && bi->GetStyleSheet() && bi->GetStyleSheet()->FindCharacterStyle(wxT("URL")))
                obj->GetAttributes().SetCharacterStyleName(wxT("URL"));
        }
    }
}

// Add styling to a paragraph
void xiWriteCommandHandler::AddStylingParagraph(wxXmlNode* child, wxRichTextParagraph* para, const wxString& overallStyle, const wxString& overallAttributes, wxRichTextBibliographyFormatInterpreter* bi)
{
    wxString urlName = child->GetAttribute(wxT("url-name"), wxEmptyString);
    wxString thisStyle = child->GetAttribute(wxT("style"), wxEmptyString);

    wxString characterStyleName;
    wxRichTextCharacterStyleDefinition* def = NULL;
    DetermineStyling(child, overallStyle, overallAttributes, bi, characterStyleName, & def);

    wxRichTextAttr rawStyleAttr;
    if (def)
    {
        rawStyleAttr = def->GetStyle();
        rawStyleAttr.SetCharacterStyleName(wxEmptyString);
        rawStyleAttr.SetFlags(rawStyleAttr.GetFlags() & (~wxTEXT_ATTR_CHARACTER_STYLE_NAME));
    }

    wxRichTextObjectList::compatibility_iterator node = para->GetChildren().GetFirst();
    while (node)
    {
        wxRichTextObject* obj = node->GetData();

        if (!characterStyleName.IsEmpty())
        {
            wxRichTextAttr attr = obj->GetAttributes();
            if (attr.IsDefault())
            {
                obj->GetAttributes().SetCharacterStyleName(characterStyleName);
            }
            else
            {
                // Merge
                wxRichTextAttr newAttr(rawStyleAttr);

                newAttr.Apply(obj->GetAttributes());

                newAttr.SetCharacterStyleName(wxEmptyString);
                newAttr.SetFlags(newAttr.GetFlags() & (~wxTEXT_ATTR_CHARACTER_STYLE_NAME));

                wxString charStyleName = wxAutomaticStylesHelper::DoCreateAutoStyleName(newAttr, wxT("Bibliography"));
                // Make non-auto
                charStyleName.Replace(wxT(" + "), wxT(" "));

                wxRichTextCharacterStyleDefinition* charDef = NULL;
                charDef = bi->GetStyleSheet()->FindCharacterStyle(charStyleName);
                int ctr = 1;
                wxString baseCharStyleName = charStyleName;
                while (charDef)
                {
                    wxRichTextAttr attr1(charDef->GetStyle());
                    attr1.SetCharacterStyleName(wxEmptyString);
                    attr1.SetFlags(attr1.GetFlags() & (~wxTEXT_ATTR_CHARACTER_STYLE_NAME));

                    if (attr1 == newAttr)
                    {
                        // Use this style
                        break;
                    }
                    else
                    {
                        charStyleName = baseCharStyleName + wxString::Format(wxT(" %d"), ctr);
                        charDef = bi->GetStyleSheet()->FindCharacterStyle(charStyleName);

                        ctr ++;
                    }
                }

                if (!charDef)
                {
                    newAttr.SetCharacterStyleName(charStyleName);
                    charDef = new wxRichTextCharacterStyleDefinition;
                    charDef->SetName(charStyleName);
                    charDef->SetStyle(newAttr);
                    bi->GetStyleSheet()->AddCharacterStyle(charDef);
                }

#if 0
                wxAutomaticStylesHelper helper(para->GetBuffer());
                bool createdNewStyle = false;
                wxRichTextCharacterStyleDefinition* charDef = helper.FindOrCreateAutoCharacterStyle(bi->GetStyleSheet(), newAttr, wxEmptyString, createdNewStyle);
#endif

                obj->SetAttributes(charDef->GetStyle());
            }
        }

        // Don't bother with merging styles if URL
        if (!urlName.IsEmpty())
        {
            wxString urlValue = bi->GetVariableValue(urlName);
            if (!urlValue.IsEmpty())
            {
                if (urlValue.Find(wxT("://")) == wxNOT_FOUND)
                    urlValue = wxString(wxT("http://")) + urlValue;
                obj->GetAttributes().SetURL(urlValue);
                if (thisStyle.IsEmpty() && bi->GetStyleSheet() && bi->GetStyleSheet()->FindCharacterStyle(wxT("URL")))
                    obj->GetAttributes().SetCharacterStyleName(wxT("URL"));
            }
        }

        node = node->GetNext();
    }
}


#endif
    // wxHAVE_RICHTEXT2
