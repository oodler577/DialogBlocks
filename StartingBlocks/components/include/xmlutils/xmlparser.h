/////////////////////////////////////////////////////////////////////////////
// Name:        xmlparser.h
// Purpose:     Anthemion XML parser utilities
// Author:      Julian Smart
// Modified by:
// Created:     2008-11-18
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#ifndef __XMLPARSERH__
#define __XMLPARSERH__

/*!
 * An XML parser base class
 */

class wxXmlNode;

class wxXMLParser
{
public:

    wxXMLParser() { Init(); }
    void Init() {}

    /// Check to see if a parameter exists.
    static bool HasParam(wxXmlNode *node, const wxString& param);

    /// Finds the node or returns NULL.
    static wxXmlNode *GetParamNode(wxXmlNode *node, const wxString& param);
    
    /// Gets node content from wxXML_ENTITY_NODE
    /// The problem is, <tag>content<tag> is represented as
    /// wxXML_ENTITY_NODE name="tag", content=""
    ///    |-- wxXML_TEXT_NODE or
    ///        wxXML_CDATA_SECTION_NODE name="" content="content"
    static wxString GetNodeContent(wxXmlNode *node);

    /// Finds the parameter value or returns the empty string.
    static wxString GetParamValue(wxXmlNode *node, const wxString& param);

    // Gets text from param and does some conversions:
    /// - replaces \n, \r, \t by respective chars (according to C syntax)
    /// - replaces _ by & and __ by _ (needed for _File => &File because of XML)
    /// - calls wxGetTranslations (unless disabled in wxXmlResource)
    static wxString GetText(wxXmlNode *node, const wxString& param);

    /// Find all strings with the given tag
    static wxArrayString FindValues(wxXmlNode* node, const wxString& tag);

    /// Finds a node in the children
    static wxXmlNode* FindChildNode(const wxString& name, const wxXmlNode* root);

protected:
};

#endif
    // __XMLPARSERH__
