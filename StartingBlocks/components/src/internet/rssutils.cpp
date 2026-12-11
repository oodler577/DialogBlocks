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

#include "pch/pch.h"

#include "wx/xrc/xmlres.h"
#include "wx/arrimpl.cpp"
#include "wx/wfstream.h"

#include "internet/rssutils.h"
#include "xmlutils/htmlparser.h"
#include "datautils/datautils.h"

WX_DEFINE_OBJARRAY(rssNewsItemArray)

WX_DEFINE_OBJARRAY(rssChannelArray)

/*!
 * An RSS news item
 */

void rssNewsItem::Init()
{
    m_type = rssITEM_NORMAL;
}

void rssNewsItem::Copy(const rssNewsItem& item)
{
    m_title = item.m_title;
    m_link = item.m_link;
    m_description = item.m_description;
    m_pubDate = item.m_pubDate;
    m_guid = item.m_guid;
    m_category = item.m_category;
    m_url = item.m_url;
    m_thumbnail = item.m_thumbnail;

    m_type = item.m_type;
}

/*!
 * A RSS channel
 */

void rssChannel::Init()
{
}

void rssChannel::Copy(const rssChannel& channel)
{
    m_title = channel.m_title;
    m_link = channel.m_link;
    m_description = channel.m_description;
    m_lastBuildDate = channel.m_lastBuildDate;
    m_language = channel.m_language;
    m_copyright = channel.m_copyright;
    m_docs = channel.m_docs;

    m_items = channel.m_items;
}


/*!
 * RSS parser
 */

class wxXmlNode;

void rssParser::Init()
{
    m_rssVersion = 0.0;
}

/// Clear
void rssParser::Clear()
{
    m_channels.Clear();
}

/// Parse the file
bool rssParser::ParseFile(const wxString& filename)
{
    wxFileInputStream stream(filename);

    wxXmlDocument* xmlDoc = new wxXmlDocument;
    if (xmlDoc->Load(stream))
    {
        wxXmlNode* rssNode = xmlDoc->GetRoot();
        if (rssNode)
        {
            m_rssVersion = DataUtilities::LocaleIndependentStringToDouble(rssNode->GetPropVal(wxT("version"), wxEmptyString));

            wxXmlNode* channelChild = rssNode->GetChildren();
            while (channelChild)
            {
                if (channelChild->GetName() == wxT("channel"))
                {
                    rssChannel channel;
                    channel.m_title = GetText(channelChild, wxT("title"));
                    channel.m_link = GetText(channelChild, wxT("link"));
                    channel.m_description = GetText(channelChild, wxT("description"));
                    channel.m_lastBuildDate = GetText(channelChild, wxT("lastBuildDate"));
                    channel.m_language = GetText(channelChild, wxT("language"));
                    channel.m_copyright = GetText(channelChild, wxT("copyright"));
                    channel.m_docs = GetText(channelChild, wxT("docs"));

                    wxXmlNode* itemChild = channelChild->GetChildren();
                    while (itemChild)
                    {
                        if (itemChild->GetName() == wxT("item"))
                        {
                            rssNewsItem newsItem(rssITEM_NORMAL);

                            newsItem.m_title = GetText(itemChild, wxT("title"));
                            newsItem.m_link = GetText(itemChild, wxT("link"));
                            newsItem.m_description = GetText(itemChild, wxT("description"));
                            newsItem.m_pubDate = GetText(itemChild, wxT("pubDate"));
                            newsItem.m_guid = GetText(itemChild, wxT("guid"));
                            newsItem.m_category = GetText(itemChild, wxT("category"));
                            newsItem.m_thumbnail = GetText(itemChild, wxT("thumbnail"));

                            channel.m_items.Add(newsItem);
                        }
                        else if (itemChild->GetName() == wxT("image"))
                        {
                            rssNewsItem newsItem(rssITEM_IMAGE);

                            newsItem.m_title = GetText(itemChild, wxT("title"));
                            newsItem.m_url = GetText(itemChild, wxT("url"));
                            newsItem.m_link = GetText(itemChild, wxT("link"));

                            channel.m_items.Add(newsItem);
                        }

                        itemChild = itemChild->GetNext();
                    }
                    m_channels.Add(channel);
                }
                channelChild = channelChild->GetNext();
            }
        }
    }
    delete xmlDoc;

    return true;
}

/// Format the RSS as simple HTML
wxString rssParser::FormatHtml()
{
    wxString html;
    html << FormatHead();
    html << FormatBody();
    html << FormatTail();

    return html;
}

wxString rssParser::FormatHead()
{
    wxString html;
    html << wxT("<html>\n<head>\n");
    html << wxT("<meta http-equiv=\"Content-Type\" content=\"text/html; charset=utf-8\">\n");
    html << wxT("<title>RSS</title>\n</head>\n");

    wxColour backgroundColour(*wxWHITE);
    wxColour textColour(*wxBLACK);

    wxString backgroundColourStr = backgroundColour.GetAsString(wxC2S_HTML_SYNTAX);
    wxString textColourStr = textColour.GetAsString(wxC2S_HTML_SYNTAX);

    html << wxT("<body bgcolor=\"") << backgroundColourStr << wxT("\" text=\"") << textColourStr << wxT("\">\n");
    return html;
}

wxString rssParser::FormatBody()
{
    wxString html;
    size_t i;
    for (i = 0; i < GetChannels().GetCount(); i++)
    {
        rssChannel& channel = GetChannels()[i];
        if (!channel.m_title.IsEmpty())
        {
            html << wxT("<h3>") << channel.m_title << wxT("</h3>\n");
        }

        size_t j;
        for (j = 0; j < channel.GetItems().GetCount(); j++)
        {
            rssNewsItem& item = channel.GetItems()[j];
            if (!item.m_title.IsEmpty() && item.GetType() == rssITEM_NORMAL)
            {
                html << wxT("<b><a href=\"") << item.m_link << wxT("\">") << item.m_title << wxT("</a></b>\n");

                html << wxT("<table width=100% colspacing=0 colpadding=0>\n");
                html << wxT("<tr><td width=40><td>\n");

                wxString description = StripHtml(item.m_description);
                html << description << wxT("\n");
                html << wxT("</td></tr></table><p>\n");
            }
        }
    }
    return html;
}

wxString rssParser::FormatTail()
{
    wxString html;
    html << wxT("</body></html>\n");
    return html;
}

/// Strip out HTML that won't display in a simple viewer
wxString rssParser::StripHtml(const wxString& html)
{
    wxString str(html);
    wxArrayString disallowedTags;
    disallowedTags.Add(wxT("img"));

    size_t i;
    for (i = 0; i < disallowedTags.GetCount(); i++)
    {
        wxString tag = wxT("<") + disallowedTags[i];
        while (true)
        {
            int pos = str.Find(tag);
            if (pos == -1)
                break;
            else
            {
                int pos2 = pos+1;
                while (pos2 < (int) str.Length() && str[pos2] != wxT('>'))
                {
                    pos2 ++;
                }
                if (pos >= 0)
                    str = str.Mid(0, pos-1) + str.Mid(pos2+1);
                else
                    str = str.Mid(pos2+1);
            }
        }
    }
    return str;
}

/*!
 * Class to get essential information from a web site, including RSS URL.
 */

void rssWebSiteInfo::Clear()
{
    m_siteTitle = wxEmptyString;
    m_siteDescription = wxEmptyString;
    m_siteRSSUrl = wxEmptyString;
    m_siteKeywords = wxEmptyString;
}

bool rssWebSiteInfo::GetInfo(const wxString& filename)
{
    Clear();

    // TODO: encoding
    wxSimpleHtmlParser parser;
    if (parser.ParseFile(filename) && parser.GetTopLevelTag())
    {
        wxSimpleHtmlTag* tag = parser.GetTopLevelTag()->GetChildren();
        while (tag)
        {
            if (tag->GetName() == wxT("head") && tag->GetType() == wxSimpleHtmlTag_Close)
                break;
            else
            {
                if (tag->GetType() == wxSimpleHtmlTag_Open)
                {
                    if (tag->GetName() == wxT("title"))
                    {
                        tag->FindTextUntilTagClose(m_siteTitle, wxT("title"));
                    }
                    else if (tag->GetName() == wxT("meta"))
                    {
                        if (tag->HasAttribute(wxT("name"), wxT("description")))
                        {
                            tag->GetAttributeValue(m_siteDescription, wxT("content"));
                        }
                    }
                    else if (tag->GetName() == wxT("meta"))
                    {
                        if (tag->HasAttribute(wxT("name"), wxT("keywords")))
                        {
                            tag->GetAttributeValue(m_siteKeywords, wxT("content"));
                        }
                    }
                    else if (tag->GetName() == wxT("link"))
                    {
                        if (tag->HasAttribute(wxT("rel"), wxT("alternate")) && tag->HasAttribute(wxT("type"), wxT("application/rss+xml")))
                        {
                            tag->GetAttributeValue(m_siteRSSUrl, wxT("href"));
                        }
                    }
                }
            }

            tag = tag->GetNext();
        }
        return true;
    }
    return false;
}
