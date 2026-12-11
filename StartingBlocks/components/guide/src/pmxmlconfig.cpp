/////////////////////////////////////////////////////////////////////////////
// Name:        pmxmlconfig.cpp
// Purpose:     XML wxConfig class.
// Author:      Hans Van Leemputten
// Modified by:
// Created:     2003-01-27
// RCS-ID:      $Id: pmxmlconfig.cpp,v 1.1 2005/12/01 06:51:05 anthemion Exp $
// Copyright:   (c) Hans Van Leemputten
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/app.h"
#include "wx/textfile.h"
#include "wx/memtext.h"
#include "wx/log.h"

#include "guide/pmxmlconfig.h"

#if wxUSE_UNICODE_MSLU

WXDLLEXPORT int wxMSLU__tremove(const wxChar *name);

#endif


// ----------------------------------------------------------------------------
// Helper strings
// ----------------------------------------------------------------------------

// NB: On Mac at least, could get crash on exit due to const wxString definitions, so
// use defines instead.
#define CfgKeyPath   (wxT("path"))

#define CfgKeyValue  (wxT("value"))

#define CfgAttrType  (wxT("type"))

#define CfgAttrName  (wxT("name"))


#define CfgTypeUnknown (wxT("unknown"))

#define CfgTypeString (wxT("string"))

#define CfgTypeInt   (wxT("Integer"))

#define CfgTypeBool  (wxT("bool"))

#define CfgTypeFloat (wxT("Float"))


// ----------------------------------------------------------------------------
// Helper functions to manupilate XML parser.
// ----------------------------------------------------------------------------
pmSimpleHtmlTag *FindChildTagWithName(pmSimpleHtmlTag *parent, const wxString& tagName, const wxString &value)
{
    if (!parent)
        return NULL;

    pmSimpleHtmlTag* tag = parent->GetChildren();
    while (tag)
    {
        if (tag->GetType() == pmSimpleHtmlTag_Open && 
             tag->NameIs(tagName) && 
             tag->HasAttribute(CfgAttrName, value))
            return tag;

        tag = tag->GetNext();
    }
    
    return NULL;
}

// ----------------------------------------------------------------------------
// XML Parser used by pmXMLConfig
// ----------------------------------------------------------------------------

bool pmXMLHelperParser::IsCloseTagNeeded(const wxString &name)
{
    if (name.IsSameAs(CfgKeyPath, FALSE))
        return TRUE;
    if (name.IsSameAs(CfgKeyValue, FALSE))
        return TRUE;

    return FALSE;
}

// ----------------------------------------------------------------------------
// Constructor(s) and Destructor
// ----------------------------------------------------------------------------
pmXMLConfig::pmXMLConfig(const wxString& appName, const wxString& vendorName,
                         const wxString& localFilename, const wxString& globalFilename)
    :wxConfigBase(appName, vendorName, localFilename, globalFilename)
{
    m_strLocalFile = localFilename;
    //m_strGlobalFile = globalFilename; // HVL => Don't know what this should do...

    if (m_strLocalFile.IsEmpty() && wxTheApp)
        m_strLocalFile = wxTheApp->GetAppName();

    if(wxFileExists(m_strLocalFile))
        m_XMLParser.ParseFile(m_strLocalFile);

    Init();
}
    
#if wxUSE_STREAMS
pmXMLConfig::pmXMLConfig(wxInputStream &inStream)
{    
    // translate everything to the current (platform-dependent) line
    // termination character
    wxString strTrans;
    {
        wxString strTmp;

        char buf[1024];
        while ( !inStream.Read(buf, WXSIZEOF(buf)).Eof() )
            strTmp.append(wxConvertMB2WX(buf), inStream.LastRead());

        strTmp.append(wxConvertMB2WX(buf), inStream.LastRead());

        strTrans = wxTextBuffer::Translate(strTmp);
    }

    m_XMLParser.ParseString(strTrans);

    if (wxTheApp)
        m_strLocalFile = wxTheApp->GetAppName();

    Init();
}
#endif // wxUSE_STREAMS
    
pmXMLConfig::~pmXMLConfig()
{
    if (m_bHasChanged)
        Flush();

    m_XMLParser.Clear();
}

void pmXMLConfig::Init()
{
    if (!m_XMLParser.GetTopLevelTag())
    {
        m_XMLParser.ParseString(wxT("<?xml version=\"1.0\" ?>\n"));
        m_bHasChanged = TRUE;
    }
    else
    {
        m_bHasChanged = FALSE;
    }

    SetRootPath();
}

// ----------------------------------------------------------------------------
// set/retrieve path
// ----------------------------------------------------------------------------

void pmXMLConfig::SetRootPath()
{
    m_strPath.Empty();
    m_pCurrentPathTag = m_XMLParser.GetTopLevelTag();
}

void pmXMLConfig::SetPath(const wxString& strPath)
{
    wxArrayString aParts;
    
    if ( strPath.IsEmpty() ) {
        SetRootPath();
        return;
    }
    
    if ( strPath[0] == wxCONFIG_PATH_SEPARATOR ) {
        // absolute path
        wxSplitPath(aParts, strPath);
    }
    else {
        // relative path, combine with current one
        wxString strFullPath = m_strPath;
        strFullPath << wxCONFIG_PATH_SEPARATOR << strPath;
        wxSplitPath(aParts, strFullPath);
    }

    // change current group
    size_t n;
    m_pCurrentPathTag = m_XMLParser.GetTopLevelTag();
    for ( n = 0; n < aParts.Count(); n++ ) 
    {
        pmSimpleHtmlTag *tag = FindChildTagWithName(m_pCurrentPathTag, CfgKeyPath, aParts[n]);

        // Check if we need to add a tag.
        if (tag == NULL)
        {
            // Create and init open tag.
            tag = new pmSimpleHtmlTag(CfgKeyPath, pmSimpleHtmlTag_Open);
            tag->AppendAttribute(CfgAttrName, aParts[n]);

            // Append open tag and create and append Close tag.
            m_pCurrentPathTag->AppendTag(tag);    
            m_pCurrentPathTag->AppendTag(
                new pmSimpleHtmlTag(CfgKeyPath, pmSimpleHtmlTag_Close));
        }

        m_pCurrentPathTag = tag;
    }
    
    // recombine path parts in one variable
    m_strPath.Empty();
    for ( n = 0; n < aParts.Count(); n++ ) 
    {
        m_strPath << wxCONFIG_PATH_SEPARATOR << aParts[n];
    }
}

// ----------------------------------------------------------------------------
// Internal XML read/write values
// ----------------------------------------------------------------------------

bool pmXMLConfig::DoRead(const wxString& key, wxString &Str, wxConfigBase::EntryType &type) const
{
    wxConfigPathChanger path(this, key);
    
    if (!m_pCurrentPathTag)
        return FALSE;
    
    // Search the value tag with the wanted name.
    pmSimpleHtmlTag *valueTag = FindChildTagWithName(m_pCurrentPathTag, CfgKeyValue, path.Name());
    wxString valueStr;
    
    if (valueTag == NULL || !valueTag->GetAttributeValue(valueStr, CfgAttrType))
    {
        return FALSE;
    }

    // Go hunt the text value
    while (valueTag && valueTag->GetType() != pmSimpleHtmlTag_Text)
    {
        valueTag = valueTag->GetNext();

        // Check for a clossing tag, if one is found 
        // we lost hope of finding the text tag. As there will be none.
        if (valueTag && valueTag->GetType() == pmSimpleHtmlTag_Close)
            valueTag = NULL;
    }

    // Check if we found the text field, 
    // if not we just give a empty string as value.
    if (valueTag)
        Str = valueTag->GetTagText();
    else
        Str = wxEmptyString;

    // Determent the value type.
    if (valueStr == CfgTypeString)
        type = wxConfigBase::Type_String;
    else if (valueStr == CfgTypeInt)
        type = wxConfigBase::Type_Integer;
    else if (valueStr == CfgTypeBool)
        type = wxConfigBase::Type_Boolean;
    else if (valueStr == CfgTypeFloat)
        type = wxConfigBase::Type_Float;
    else if (valueStr == CfgTypeUnknown)
        type = wxConfigBase::Type_Unknown;
    else
        type = wxConfigBase::Type_Unknown;

    return TRUE;
}

bool pmXMLConfig::DoWrite(const wxString& key, const wxString& szValue, const wxConfigBase::EntryType &type)
{
    wxConfigPathChanger path(this, key);
    
    if (!m_pCurrentPathTag)
        return FALSE;

    // Determent the value type.
    wxString strType(CfgTypeUnknown);
    if (type == wxConfigBase::Type_String)
        strType = CfgTypeString;
    else if (type == wxConfigBase::Type_Integer)
        strType = CfgTypeInt;
    else if (type == wxConfigBase::Type_Boolean)
        strType = CfgTypeBool;
    else if (type == wxConfigBase::Type_Float)
        strType = CfgTypeFloat;
    else if (type == wxConfigBase::Type_Unknown)
        strType = CfgTypeUnknown;

    // Find a previous tag with this value.
    pmSimpleHtmlTag *valueTag = FindChildTagWithName(m_pCurrentPathTag, CfgKeyValue, path.Name());

    // Was one found? if none was found we have to add the value tag.
    if (!valueTag)
    {
        valueTag = new pmSimpleHtmlTag(CfgKeyValue, pmSimpleHtmlTag_Open);
        valueTag->AppendAttribute(CfgAttrName, path.Name());
        valueTag->AppendAttribute(CfgAttrType, strType);
        
        pmSimpleHtmlTag *textTag = new pmSimpleHtmlTag(CfgKeyValue, pmSimpleHtmlTag_Text);
        textTag->SetText(szValue);

        m_pCurrentPathTag->AppendTag(valueTag);
        m_pCurrentPathTag->AppendTag(textTag);
        m_pCurrentPathTag->AppendTag(
            new pmSimpleHtmlTag(CfgKeyValue, pmSimpleHtmlTag_Close));
    }
    else
    {
        wxString typeStr;

        // Check if the current type is the same as the type specified.        
        if (!valueTag->GetAttributeValue(typeStr, CfgAttrType) || typeStr != strType)
            return FALSE; // FIXME:: is it correct that we don't allow 2 
                          //         value tags but with a different type???

        // Go hunt the text value...
        while (valueTag && valueTag->GetType() != pmSimpleHtmlTag_Text)
        {
            pmSimpleHtmlTag *textTag = valueTag->GetNext();
            
            // Check for a clossing tag, if one is found 
            // we lost hope of finding the text tag. As there will be none, so creat one.
            if (textTag && textTag->GetType() == pmSimpleHtmlTag_Close)
            {
                textTag = new pmSimpleHtmlTag(CfgKeyValue, pmSimpleHtmlTag_Text);

                // Insert the text field into the list.
                valueTag->AppendTagAfterUs(textTag);
            }
            
            valueTag = textTag;            
        }

        // This should not occure... but test anyway.
        if (!valueTag)
            return FALSE;

        // Correct the text value.
        valueTag->SetText(szValue);
    }

    m_bHasChanged = TRUE;
    return TRUE;
}

// ----------------------------------------------------------------------------
// read/write values
// ----------------------------------------------------------------------------

bool pmXMLConfig::DoReadString(const wxString& key, wxString *pStr) const
{
    wxConfigBase::EntryType type;
    wxString value;

    if (DoRead(key, value, type) && type == wxConfigBase::Type_String)
    {
        *pStr = value;    
        return TRUE;
    }

    return FALSE;
}

bool pmXMLConfig::DoReadLong(const wxString& key, long *pl) const
{
    wxConfigBase::EntryType type;
    wxString value;

    if (DoRead(key, value, type) && type == wxConfigBase::Type_Integer)
    {
        value.ToLong(pl);    
        return TRUE;
    }

    return FALSE;
}

bool pmXMLConfig::DoReadInt(const wxString& key, int *pi) const
{
    return DoReadLong(key, (long*)pi);
}

bool pmXMLConfig::DoReadDouble(const wxString& key, double* val) const
{
    wxConfigBase::EntryType type;
    wxString value;

    if (DoRead(key, value, type) && type == wxConfigBase::Type_Float)
    {
        value.ToDouble(val);
        return TRUE;
    }

    return FALSE;
}

bool pmXMLConfig::DoReadBool(const wxString& key, bool* val) const
{
    wxConfigBase::EntryType type;
    wxString value;

    if (DoRead(key, value, type) && type == wxConfigBase::Type_Boolean)
    {
        if (value == _T("FALSE"))
            *val = FALSE;
        else
            *val = TRUE;
        return TRUE;
    }

    return FALSE;
}
    
bool pmXMLConfig::DoWriteString(const wxString& key, const wxString& szValue)
{
    return DoWrite(key, szValue, wxConfigBase::Type_String);
}

bool pmXMLConfig::DoWriteLong(const wxString& key, long lValue)
{
    return DoWrite(key, wxString::Format(_T("%ld"), lValue), wxConfigBase::Type_Integer);
}

bool pmXMLConfig::DoWriteInt(const wxString& key, int value)
{
    return DoWrite(key, wxString::Format(_T("%d"), value), wxConfigBase::Type_Integer);
}

bool pmXMLConfig::DoWriteDouble(const wxString& key, double value)
{
    return DoWrite(key, wxString::Format(_T("%f"), value), wxConfigBase::Type_Float);
}

bool pmXMLConfig::DoWriteBool(const wxString& key, bool value)
{
    if (value)
        return DoWrite(key, _T("TRUE"), wxConfigBase::Type_Boolean);
    else
        return DoWrite(key, _T("FALSE"), wxConfigBase::Type_Boolean);
}

// ----------------------------------------------------------------------------
// enumeration
// ----------------------------------------------------------------------------

bool pmXMLConfig::GetFirstGroup(wxString& str, long& lIndex) const
{
    lIndex = 0;
    return GetNextGroup(str, lIndex);
}

bool pmXMLConfig::GetNextGroup (wxString& str, long& lIndex) const
{
    if (!m_pCurrentPathTag)
        return FALSE;

    size_t count = 0;
    pmSimpleHtmlTag *tag = m_pCurrentPathTag->GetChildren();      

    while(tag)
    {
        if (tag->GetType() == pmSimpleHtmlTag_Open && 
            tag->GetName() == CfgKeyPath)
        {
            if(count == size_t(lIndex))
            {
                lIndex++;
                return tag->GetAttributeValue(str, CfgAttrName);
            }

            count++;
        }

        tag = tag->GetNext();
    }

    return FALSE;
}

bool pmXMLConfig::GetFirstEntry(wxString& str, long& lIndex) const
{
    lIndex = 0;
    return GetNextEntry(str, lIndex);
}

bool pmXMLConfig::GetNextEntry (wxString& str, long& lIndex) const
{
    if (!m_pCurrentPathTag)
        return FALSE;

    size_t count = 0;
    pmSimpleHtmlTag *tag = m_pCurrentPathTag->GetChildren();      

    while(tag)
    {
        if (tag->GetType() == pmSimpleHtmlTag_Open && 
            tag->GetName() == CfgKeyValue)
        {
            if(count == size_t(lIndex))
            {
                lIndex++;
                return tag->GetAttributeValue(str, CfgAttrName);
            }

            count++;
        }

        tag = tag->GetNext();
    }

    return FALSE;
}

size_t pmXMLConfig::GetNumberOfEntries(bool bRecursive) const
{
    if (!m_pCurrentPathTag)
        return 0;

    size_t count = 0;
    pmSimpleHtmlTag *tag = m_pCurrentPathTag->GetChildren();  
    
    while(tag)
    {
        if (tag->GetType() == pmSimpleHtmlTag_Open && 
            tag->GetName() == CfgKeyValue)
        {
            count++;
        }
        else if (tag->GetType() == pmSimpleHtmlTag_Open &&
                 tag->GetName() == CfgKeyPath)
        {
            if (bRecursive)
            {
                pmSimpleHtmlTag *oldTag = m_pCurrentPathTag;
                m_pCurrentPathTag = tag;
                count = count + GetNumberOfGroups(TRUE);
                m_pCurrentPathTag = oldTag;
            }
        }
            
        tag = tag->GetNext();
    }    
    
    return count;
}
size_t pmXMLConfig::GetNumberOfGroups(bool bRecursive) const
{
    if (!m_pCurrentPathTag)
        return 0;

    size_t count = 0;
    pmSimpleHtmlTag *tag = m_pCurrentPathTag->GetChildren();  
    
    while(tag)
    {
        if (tag->GetType() == pmSimpleHtmlTag_Open &&
            tag->GetName() == CfgKeyPath)
        {
            if (bRecursive)
            {
                pmSimpleHtmlTag *oldTag = m_pCurrentPathTag;
                m_pCurrentPathTag = tag;
                count = count + GetNumberOfGroups(TRUE);
                m_pCurrentPathTag = oldTag;
            }

            count++;
        }
            
        tag = tag->GetNext();
    }    
    
    return count;
}

bool pmXMLConfig::HasGroup(const wxString& strName) const
{  
    if (!m_pCurrentPathTag)
        return FALSE;
    
    return FindChildTagWithName(m_pCurrentPathTag, CfgKeyPath, strName) != NULL;
}

bool pmXMLConfig::HasEntry(const wxString& strName) const
{
    if (!m_pCurrentPathTag)
        return FALSE;
    
    return FindChildTagWithName(m_pCurrentPathTag, CfgKeyValue, strName) != NULL;
}

// ----------------------------------------------------------------------------
// Flush to file.
// ----------------------------------------------------------------------------

bool pmXMLConfig::Flush(bool /* bCurrentOnly */)
{
    if (m_strLocalFile.IsEmpty())
        return FALSE;

    return m_XMLParser.WriteFile(m_strLocalFile);
}

// ----------------------------------------------------------------------------
// renaming groups/entries
// ----------------------------------------------------------------------------

bool pmXMLConfig::RenameEntry(const wxString& oldName,
                               const wxString& newName)
{
    if (!m_pCurrentPathTag)
        return FALSE;

    // check that the entry exists
    pmSimpleHtmlTag *tag = FindChildTagWithName(m_pCurrentPathTag, CfgKeyValue, oldName);
    
    if (!tag)
        return FALSE;

    // Check that the new entry doesn't already exist
    // Note: this check doesn't care about the type, 
    //       because it is not allowed to have the same entry with a different type!
    if (FindChildTagWithName(m_pCurrentPathTag, CfgKeyValue, newName))
        return FALSE;

    // And rename...
    tag->FindAttribute(CfgAttrName)->SetValue(newName);

    return TRUE;
}

bool pmXMLConfig::RenameGroup(const wxString& oldName,
                               const wxString& newName)
{
    if (!m_pCurrentPathTag)
        return FALSE;

    // check that the entry exists
    pmSimpleHtmlTag *tag = FindChildTagWithName(m_pCurrentPathTag, CfgKeyPath, oldName);
    
    if (!tag)
        return FALSE;

    // Check that the new entry doesn't already exist
    // Note: this check doesn't care about the type, 
    //       because it is not allowed to have the same entry with a different type!
    if (FindChildTagWithName(m_pCurrentPathTag, CfgKeyPath, newName))
        return FALSE;

    // And rename...
    tag->FindAttribute(CfgAttrName)->SetValue(newName);

    return TRUE;
}

// ----------------------------------------------------------------------------
// delete groups/entries
// ----------------------------------------------------------------------------

bool pmXMLConfig::DeleteEntry(const wxString& key, bool bGroupIfEmptyAlso)
{
    wxConfigPathChanger path(this, key);
    
    if (!m_pCurrentPathTag)
        return FALSE;
    
    pmSimpleHtmlTag *tagOpen = FindChildTagWithName(m_pCurrentPathTag, CfgKeyValue, path.Name());
    if (!tagOpen)
        return FALSE;
    
    bool bCloseFound = FALSE;
    pmSimpleHtmlTag *tag = tagOpen->GetNext();
    while (tag)
    {   
        if(tag && tag->GetType() == pmSimpleHtmlTag_Close && tag->GetName() == CfgKeyValue)
            bCloseFound = TRUE;
        if(tag)
            tagOpen->GetParent()->RemoveChild(tag);
        if(bCloseFound)
            break;
        tag = tagOpen->GetNext();            
    }

    tagOpen->GetParent()->RemoveChild(tagOpen);
    
    if (bGroupIfEmptyAlso && m_pCurrentPathTag->GetChildCount() == 0)
    {
        wxFAIL_MSG(_T("Not yet implemented!!!"));
        //DeleteGroup("");
    }
    
    return TRUE;
}

bool pmXMLConfig::DeleteGroup(const wxString& key)
{
    wxConfigPathChanger path(this, key);
    
    if (!m_pCurrentPathTag)
        return FALSE;
    
    pmSimpleHtmlTag *tagOpen = FindChildTagWithName(m_pCurrentPathTag, CfgKeyPath, path.Name());
    if (!tagOpen)
        return FALSE;
    
    bool bCloseFound = FALSE;
    pmSimpleHtmlTag *tag = tagOpen->GetNext();
    while (tag)
    {   
        if(tag && tag->GetType() == pmSimpleHtmlTag_Close && tag->GetName() == CfgKeyPath)
            bCloseFound = TRUE;
        if(tag)
            tagOpen->GetParent()->RemoveChild(tag);
        if(bCloseFound)
            break;
        tag = tagOpen->GetNext();            
    }
    
    tagOpen->GetParent()->RemoveChild(tagOpen);
        
    return TRUE;
}

bool pmXMLConfig::DeleteAll()
{
    m_XMLParser.Clear();
    
    if ( wxRemove(m_strLocalFile) == -1 )
    {
        wxLogSysError(_("can't delete user configuration file '%s'"), m_strLocalFile.c_str());
    }
    
    m_strLocalFile /*= m_strGlobalFile */= wxEmptyString;
    Init();
    
    return TRUE;
}

wxConfigBase::EntryType pmXMLConfig::GetEntryType(const wxString& name) const
{
    wxConfigBase::EntryType type;
    wxString str;

    DoRead(name, str, type);

    return type;
}

