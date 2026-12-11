/////////////////////////////////////////////////////////////////////////////
// Name:        rssutils.h
// Purpose:     Anthemion RSS utilities
// Author:      Julian Smart
// Modified by:
// Created:     2008-11-18
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#ifndef __RSSUTILSH__
#define __RSSUTILSH__

#include "wx/dynarray.h"

/// From StartingBlocks/components/utils/src
#include "xmlutils/xmlparser.h"

enum rssItemType
{
    rssITEM_NORMAL,
    rssITEM_IMAGE
};

/*!
 * An RSS news item 
 */

class rssNewsItem: public wxObject
{
public:
    rssNewsItem(rssItemType t = rssITEM_NORMAL) { Init(); m_type = t; }
    rssNewsItem(const rssNewsItem& item) { Copy(item); }

    void Init();

    void Copy(const rssNewsItem& item);
    void operator=(const rssNewsItem& item) { Copy(item); }

    rssItemType GetType() const { return m_type; }

    wxString        m_title;
    wxString        m_link;
    wxString        m_description;
    wxString        m_pubDate;
    wxString        m_guid;
    wxString        m_category;
    wxString        m_url; // for image type
    wxString        m_thumbnail;

    rssItemType     m_type;
};

WX_DECLARE_OBJARRAY(rssNewsItem, rssNewsItemArray);

/*!
 * A RSS channel
 */

class rssChannel: public wxObject
{
public:
    rssChannel() { Init(); }
    rssChannel(const rssChannel& channel) { Copy(channel); }

    void Init();

    void Copy(const rssChannel& channel);
    void operator=(const rssChannel& channel) { Copy(channel); }

    rssNewsItemArray& GetItems() { return m_items; }
    const rssNewsItemArray& GetItems() const { return m_items; }

    wxString        m_title;
    wxString        m_link;
    wxString        m_description;
    wxString        m_lastBuildDate;
    wxString        m_language;
    wxString        m_copyright;
    wxString        m_docs;

    rssNewsItemArray    m_items;
};

WX_DECLARE_OBJARRAY(rssChannel, rssChannelArray);

/*!
 * RSS parser
 */

class wxXmlNode;

class rssParser: public wxXMLParser
{
public:

    rssParser() { Init(); }
    void Init();

    /// Clear
    void Clear();

    /// Parse the file
    bool ParseFile(const wxString& filename);

    /// Format the RSS as simple HTML
    wxString FormatHtml();
    wxString FormatHead();
    wxString FormatBody();
    wxString FormatTail();

    /// Strip out HTML that won't display in a simple viewer
    wxString StripHtml(const wxString& html);

    /// Get the channels
    rssChannelArray& GetChannels() { return m_channels; }
    const rssChannelArray& GetChannels() const { return m_channels; }

    /// RSS version
    double GetRSSVersion() const { return m_rssVersion; }
    void SetRSSVersion(double version) { m_rssVersion = version; }

protected:

    rssChannelArray m_channels;
    double          m_rssVersion;
};

/*!
 * Class to get essential information from a web site, including RSS URL.
 */

class rssWebSiteInfo: public wxObject
{
public:
    rssWebSiteInfo() { Init(); }
    void Init() {}

    void Clear();

    bool GetInfo(const wxString& filename);

    const wxString& GetSiteTitle() const { return m_siteTitle; }
    const wxString& GetSiteDescription() const { return m_siteDescription; }
    const wxString& GetSiteRSSUrl() const { return m_siteRSSUrl; }
    const wxString& GetSiteKeywords() const { return m_siteKeywords; }

public:
    wxString    m_siteTitle;
    wxString    m_siteDescription;
    wxString    m_siteRSSUrl;
    wxString    m_siteKeywords;
};

#endif
    // __RSSUTILSH__
