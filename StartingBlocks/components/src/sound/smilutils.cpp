/////////////////////////////////////////////////////////////////////////////
// Name:        smilutils.cpp
// Purpose:     SMIL utility functions and classes
// Author:      Julian Smart
// Modified by:
// Created:     2014-01-14
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef wxHAVE_RICHTEXT2

#include "wx/arrimpl.cpp"
#include "wx/ffile.h"
#include "wx/filename.h"
#include "wx/textfile.h"
#include "wx/txtstrm.h"
#include "wx/datstrm.h"
#include "wx/wfstream.h"
#include "sound/smilutils.h"
#include "epubutils/epub_utils.h"
#include "variantutils/variantutils.h"
#include "datautils/datautils.h"

WX_DEFINE_OBJARRAY(wxSMILNodes)

void wxSMILNode::Init()
{
    m_start = 0.0;
    m_end = 0.0;
    m_type = FragmentType_Seq;
}

bool wxSMILNode::operator==(const wxSMILNode& node) const
{
    if (!(
            m_start == node.m_start &&
            m_end == node.m_end &&
            m_targetId == node.m_targetId &&
            m_targetFilename == node.m_targetFilename &&
            m_mediaFilename == node.m_mediaFilename &&
            m_id == node.m_id &&
            m_type == node.m_type &&
            m_epubType == node.m_epubType
            ))
        return false;

    if (m_children.GetCount() != node.m_children.GetCount())
        return false;

    size_t i;
    for (i = 0; i < m_children.GetCount(); i++)
    {
        if (!(m_children[i] == node.m_children[i]))
            return false;
    }

    return true;
}

void wxSMILNode::Copy(const wxSMILNode& node)
{
    CopyPropertiesOnly(node);
    m_children = node.m_children;
}

void wxSMILNode::CopyPropertiesOnly(const wxSMILNode& node)
{
    m_start = node.m_start;
    m_end = node.m_end;
    m_targetId = node.m_targetId;
    m_targetFilename = node.m_targetFilename;
    m_mediaFilename = node.m_mediaFilename;
    m_id = node.m_id;
    m_type = node.m_type;
    m_epubType = node.m_epubType;
}

// Prune sequences with no parallel parts, since that's an error.
void wxSMILNode::PruneLoneSequences()
{
    size_t i;
    for (i = 0; i < m_children.GetCount(); i++)
    {
        m_children[i].PruneLoneSequences();
    }

    for (i = 0; i < m_children.GetCount(); i++)
    {
         if (m_children[i].GetChildren().GetCount() == 0 && m_children[i].m_type == FragmentType_Seq)
        {
            m_children.RemoveAt(i);
            i --;
        }
    }
}

bool wxSMILNode::WriteXML(wxTextOutputStream& textStream, int level, int options)
{
    wxString tag;
    if (m_type == FragmentType_Seq)
        tag = wxT("seq");
    else 
        tag = wxT("par");

    wxString targetId = m_targetId;
    // A seq must have a target id, so find first one in children
    if (targetId.IsEmpty())
    {
        size_t i;
        for (i = 0; i < m_children.GetCount(); i++)
        {
            wxSMILNode& child = m_children[i];
            if (!child.m_targetId.IsEmpty())
            {
                targetId = child.m_targetId;
                break;
            }
        }
    }

    wxString padding;
    padding.Pad(level*2);

    textStream << padding << wxT("<") << tag;
    
    if (!m_id.IsEmpty())
        textStream << wxT(" id=\"") << m_id << wxT("\"");

    wxString targetFilename = m_targetFilename;
    if (!targetFilename.IsEmpty() && FileUtilities::IsAbsolutePath(targetFilename))
    {
        targetFilename = wxFileNameFromPath(targetFilename);
    }
    
    if (!targetFilename.IsEmpty() && m_type != FragmentType_Par && (options & wxSMILFile::Options_NoEpub) == 0)
    {
        textStream << wxT(" epub:textref=\"") << targetFilename;
        if (!targetId.IsEmpty())
            textStream << wxT("#") << targetId;
        textStream << wxT("\"");
    }
    
    if (!m_epubType.IsEmpty() && (options & wxSMILFile::Options_NoEpub) == 0)
        textStream << wxT(" epub:type=\"") << m_epubType << wxT("\"");
    textStream << wxT(">\n");

    if (m_type == FragmentType_Par)
    {
        wxString padding2;
        padding2.Pad((level+1)*2);

        if (!m_targetId.IsEmpty())
        {
            wxString clipBegin = ebEpubGenerator::CreateTimeString(m_start);
            wxString clipEnd = ebEpubGenerator::CreateTimeString(m_end);

            textStream << padding2 << wxT("<text src=\"") << targetFilename << wxT("#") << m_targetId << wxT("\"/>\n");
            if (!m_mediaFilename.IsEmpty())
            {
                textStream << padding2 << wxT("<audio");
                textStream << wxT(" src=\"") << m_mediaFilename << wxT("\"");
                textStream << wxT(" clipBegin=\"") << clipBegin << wxT("\"");
                textStream << wxT(" clipEnd=\"") << clipEnd << wxT("\"");
                textStream << wxT("/>\n");
            }
        }
    }

    if (m_children.GetCount() > 0)
    {
        level ++;

        size_t i;
        for (i = 0; i < m_children.GetCount(); i++)
        {
            wxSMILNode& child = m_children[i];
            child.WriteXML(textStream, level, options);
        }

        level --;
    }

    textStream << padding << wxT("</") << tag << wxT(">\n");

    return true;
}

bool wxSMILNode::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_targetId, wxT("target-id"));
    helper.Write(m_targetFilename, wxT("target-filename"));
    helper.Write(m_mediaFilename, wxT("media-filename"));
    helper.Write(m_id, wxT("id"));
    helper.Write(m_type, wxT("type"));
    helper.Write(m_epubType, wxT("epub-type"));
    helper.Write(m_start, wxT("clip-start"));
    helper.Write(m_end, wxT("clip-end"));
    helper.Write((int) m_children.GetCount(), wxT("child-count"));
    helper.WriteEnd();

    int i;
    for (i = 0; i < (int) m_children.GetCount(); i++)
    {
        m_children[i].Write(stream, dataStream);
    }

    return true;
}

bool wxSMILNode::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);

    int childCount = 0;

    wxVariant attr;
    while (helper.Read(attr))
    {
        wxString name(attr.GetName());

        if (name == wxT("target-filename"))
            m_targetFilename = attr.GetString();
        else if (name == wxT("target-id"))
            m_targetId = attr.GetString();
        else if (name == wxT("media-filename"))
            m_mediaFilename = attr.GetString();
        else if (name == wxT("id"))
            m_id = attr.GetString();
        else if (name == wxT("type"))
            m_type = attr.GetInteger();
        else if (name == wxT("epub-type"))
            m_epubType = attr.GetString();
        else if (name == wxT("clip-start"))
            m_start = attr.GetDouble();
        else if (name == wxT("clip-end"))
            m_end = attr.GetDouble();
        else if (name == wxT("child-count"))
            childCount = attr.GetInteger();

        attr.MakeNull();
    }

    m_children.Clear();

    int i;
    for (i = 0; i < childCount; i++)
    {
        wxSMILNode node;
        node.Read(stream, dataStream);
        m_children.Add(node);
    }

    return true;
}

wxSMILFile::~wxSMILFile()
{
    ClearHashMap();
}

bool wxSMILFile::operator==(const wxSMILFile& file) const
{
    if (!(m_rootNode == file.m_rootNode))
        return false;

    return (
        m_mediaFilename == file.m_mediaFilename &&
        m_labelFilename == file.m_labelFilename &&
        m_name == file.m_name &&
        m_duration == file.m_duration &&
        m_language == file.m_language
        );
}

void wxSMILFile::Copy(const wxSMILFile& file)
{
    m_rootNode = file.m_rootNode;

    CopyPropertiesOnly(file);
}

void wxSMILFile::CopyPropertiesOnly(const wxSMILFile& file)
{
    m_mediaFilename = file.m_mediaFilename;
    m_labelFilename = file.m_labelFilename;
    m_duration = file.m_duration;
    m_language = file.m_language;
    m_name = file.m_name;
}

void wxSMILFile::Init()
{
    m_duration = 0.0;
}

void wxSMILFile::CreateHashMap()
{
    size_t i;
    for (i = 0; i < m_rootNode.GetChildren().GetCount(); i++)
    {
        wxSMILNode& node = m_rootNode.GetChildren()[i];
        m_hashMap[node.m_targetId] = & node;
    }
}

void wxSMILFile::ClearHashMap()
{
    m_hashMap.clear();
}

wxSMILNode* wxSMILFile::FindNode(const wxString& label) const
{
    if (m_hashMap.empty())
    {
        size_t i;
        for (i = 0; i < m_rootNode.GetChildren().GetCount(); i++)
        {
            wxSMILNode& node = m_rootNode.GetChildren()[i];
            if (node.m_targetId == label)
                return & node;
        }
        return NULL;
    }
    else
    {
        const wxSMILNodeHashMap::const_iterator& it = m_hashMap.find(label);
        if (it == m_hashMap.end())
            return NULL;
        else
            return it->second;
    }
}

bool wxSMILFile::WriteXML(const wxString& smilFilename, int options)
{
    wxFileOutputStream stream(smilFilename);
    wxTextOutputStream textStream(stream);
    return WriteXML(textStream, options);
}

bool wxSMILFile::WriteXML(wxTextOutputStream& textStream, int options)
{
    if (options & Options_XMLDirective)
    {
        textStream << wxT("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
        textStream << wxT("<!DOCTYPE smil PUBLIC \"-//NISO//DTD dtbsmil 2005-2//EN\" \"http://www.daisy.org/z3986/2005/dtbsmil-2005-2.dtd\">\n");
    }
    textStream << wxT("<smil");
    if (options & Options_NoEpub)
        textStream << wxT(" xmlns=\"http://www.w3.org/2001/SMIL20/\"");
    else
        textStream << wxT(" xmlns=\"http://www.w3.org/ns/SMIL\" xmlns:epub=\"http://www.idpf.org/2007/ops\" version=\"3.0\"");
#if 0
    // Epubcheck doesn't like the xml:lang attribute
    if (!m_language.IsEmpty())
        textStream << wxT(" xml:lang=\"") << m_language << wxT("\"");
#endif
    textStream << wxT(">\n");
    textStream << wxT("  <body>\n");

    m_rootNode.WriteXML(textStream, 2, options);

    textStream << wxT("  </body>\n");
    textStream << wxT("</smil>\n");
    return true;
}

bool wxSMILFile::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_mediaFilename, wxT("media-filename"));
    helper.Write(m_labelFilename, wxT("label-filename"));
    helper.Write(m_name, wxT("name"));
    helper.Write(m_duration, wxT("duration"));
    helper.Write(m_language, wxT("language"));
    helper.Write((int) m_rootNode.GetChildren().GetCount(), wxT("child-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_rootNode.GetChildren().GetCount(); i++)
    {
        const wxSMILNode& node = m_rootNode.GetChildren()[i];
        node.Write(stream, dataStream);
    }

    return true;
}

bool wxSMILFile::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);

    m_rootNode.GetChildren().Clear();

    int childCount = 0;

    wxVariant attr;
    while (helper.Read(attr))
    {
        wxString name(attr.GetName());

        if (name == wxT("media-filename"))
            m_mediaFilename = attr.GetString();
        else if (name == wxT("label-filename"))
            m_labelFilename = attr.GetString();
        else if (name == wxT("duration"))
            m_duration = attr.GetDouble();
        else if (name == wxT("language"))
            m_language = attr.GetString();
        else if (name == wxT("name"))
            m_name = attr.GetString();
        else if (name == wxT("child-count"))
            childCount = attr.GetInteger();

        attr.MakeNull();
    }

    int i;
    for (i = 0; i < childCount; i++)
    {
        wxSMILNode node;
        node.Read(stream, dataStream);

        m_rootNode.AddChild(node);
    }

    return true;
}

bool wxSMILFile::ImportAudacityLabelFile(const wxString& filename)
{
    wxTextFile textFile;
    if (textFile.Open(filename))
    {
        m_rootNode.m_children.Clear();
        size_t i;
        for (i = 0; i < textFile.GetLineCount(); i++)
        {
            wxString line = textFile.GetLine(i);
            line.Trim(true);
            line.Trim(false);

            wxArrayString arr = DataUtilities::StringToArray(line, wxT("\t"));
            if (arr.GetCount() == 3)
            {
                wxSMILNode node;
                node.m_start = DataUtilities::LocaleIndependentStringToDouble(arr[0]);
                node.m_end = DataUtilities::LocaleIndependentStringToDouble(arr[1]);
                node.m_targetId = arr[2];

                m_rootNode.m_children.Add(node);
            }
        }
        return true;
    }
    else
        return false;
}

bool wxSMILFile::ExportAudacityLabelFile(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    if (!stream.IsOk())
        return false;

    wxTextOutputStream textStream(stream);
    size_t i;
    for (i = 0; i < m_rootNode.m_children.GetCount(); i++)
    {
        const wxSMILNode& node = m_rootNode.m_children[i];
        textStream << wxString::Format(wxT("%.3f"), node.m_start) << wxT("\t") << wxString::Format(wxT("%.3f"), node.m_end)  << node.m_targetId << wxT("\n");
    }
    return true;
}

// If the top is a seq with no epub type, with a single eq that has an epub type,
// get rid of the top level.
bool wxSMILFile::OptimizeRoot()
{
    if (m_rootNode.m_children.GetCount() == 1 &&
        (m_rootNode.m_epubType.IsEmpty() || (m_rootNode.m_epubType == m_rootNode.m_children[0].m_epubType)) &&
        !m_rootNode.m_children[0].m_epubType.IsEmpty() &&
        (m_rootNode.m_children[0].m_type == wxSMILNode::FragmentType_Seq))
    {
        wxSMILNode tmp = m_rootNode.m_children[0];
        m_rootNode = tmp;
        return true;
    }
    else
        return false;
}

WX_DEFINE_OBJARRAY(wxSMILFileArray)

bool wxSMILFileBundle::operator==(const wxSMILFileBundle& bundle) const
{
    if (m_bundle.GetCount() != bundle.m_bundle.GetCount())
        return false;
    size_t i;
    for (i = 0; i < m_bundle.GetCount(); i++)
    {
        if (!(m_bundle[i] == bundle.m_bundle[i]))
            return false;
    }

    return (m_id == bundle.m_id &&
        m_name == bundle.m_name &&
        m_smilFilename == bundle.m_smilFilename);
}

void wxSMILFileBundle::Copy(const wxSMILFileBundle& bundle)
{
    m_bundle = bundle.m_bundle;
    m_id = bundle.m_id;
    m_name = bundle.m_name;
    m_smilFilename = bundle.m_smilFilename;
}

void wxSMILFileBundle::Init()
{
}

bool wxSMILFileBundle::Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const
{
    wxDataStreamHelper helper(stream, dataStream);

    helper.Write(m_id, wxT("id"));
    helper.Write(m_name, wxT("name"));
    helper.Write(m_smilFilename, wxT("smil-filename"));
    helper.Write((int) m_bundle.GetCount(), wxT("child-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_bundle.GetCount(); i++)
    {
        const wxSMILFile& file = m_bundle[i];
        file.Write(stream, dataStream);
    }

    return true;
}

bool wxSMILFileBundle::Read(wxInputStream& stream, wxDataInputStream& dataStream)
{
    wxDataStreamHelper helper(stream, dataStream);

    m_bundle.Clear();

    int childCount = 0;

    wxVariant attr;
    while (helper.Read(attr))
    {
        wxString name(attr.GetName());

        if (name == wxT("id"))
            m_id = attr.GetString();
        else if (name == wxT("name"))
            m_name = attr.GetString();
        else if (name == wxT("child-count"))
            childCount = attr.GetInteger();

        attr.MakeNull();
    }

    int i;
    for (i = 0; i < childCount; i++)
    {
        wxSMILFile file;
        file.Read(stream, dataStream);

        m_bundle.Add(file);
    }

    return true;
}

// For searching a set of timings; not recursive.
void wxSMILFileBundle::CreateHashMaps()
{
    size_t i;
    for (i = 0; i < m_bundle.GetCount(); i++)
    {
        wxSMILFile& file = m_bundle[i];
        file.CreateHashMap();
    }
}

void wxSMILFileBundle::ClearHashMaps()
{
    size_t i;
    for (i = 0; i < m_bundle.GetCount(); i++)
    {
        wxSMILFile& file = m_bundle[i];
        file.ClearHashMap();
    }
}

wxSMILNode* wxSMILFileBundle::FindNode(const wxString& label, wxSMILFile** file) const
{
    size_t i;
    for (i = 0; i < m_bundle.GetCount(); i++)
    {
        wxSMILFile& thisFile = m_bundle[i];
        wxSMILNode* node = thisFile.FindNode(label);
        if (node)
        {
            (*file) = & thisFile;
            return node;
        }
    }
    return NULL;
}

#endif
    // wxHAVE_RICHTEXT2
