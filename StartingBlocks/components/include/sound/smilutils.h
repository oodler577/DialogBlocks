/////////////////////////////////////////////////////////////////////////////
// Name:        smilutils.h
// Purpose:     SMIL utility functions and classes
// Author:      Julian Smart
// Modified by:
// Created:     2014-01-14
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _SMILUTILS_H_
#define _SMILUTILS_H_

#include "wx/object.h"
#include "wx/dynarray.h"
#include "wx/hashmap.h"

class wxTextOutputStream;
class wxDataOutputStream;
class wxOutputStream;

/*!
    @class wxSMILUtilities
*/

class wxSMILUtilities
{
public:
    wxSMILUtilities() {}
};

/*!
    @class wxSMILNode

    Defines a duration and label for a media fragment.
*/

class wxSMILNode;
WX_DECLARE_OBJARRAY(wxSMILNode, wxSMILNodes);

class wxSMILNode: public wxObject
{
public:
    enum { FragmentType_Seq = 0, FragmentType_Par = 1 };

    wxSMILNode() { Init(); }
    
    wxSMILNode(const wxSMILNode& node) { Copy(node); }

    void operator=(const wxSMILNode& node) { Copy(node); }
    bool operator==(const wxSMILNode& node) const;
    void Copy(const wxSMILNode& node);
    void CopyPropertiesOnly(const wxSMILNode& node);
    void Init();

    wxSMILNodes& GetChildren() { return m_children; }
    const wxSMILNodes& GetChildren() const { return m_children; }
    wxSMILNode& AddChild(const wxSMILNode& child) { m_children.Add(child); return m_children[m_children.GetCount()-1]; }

    /// Prune sequences with no parallel parts, since that's an error.
    void PruneLoneSequences();

    bool WriteXML(wxTextOutputStream& textStream, int level, int options);
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);
    
    // Start in seconds
    double      m_start;

    // End in seconds
    double      m_end;
    
    // The id of content in the HTML file
    wxString    m_targetId;

    // The name of the referenced HTML file
    wxString    m_targetFilename;

    // The name of the media file
    wxString    m_mediaFilename;

    // The id of this item
    wxString    m_id;

    // The type of this fragment - par or seq
    int         m_type;

    // An optional epub type
    wxString    m_epubType;

    // Child fragments
    wxSMILNodes    m_children;
};

WX_DEFINE_EXPORTED_ARRAY_PTR(wxSMILNode*, wxSMILNodePtrArray);

WX_DECLARE_STRING_HASH_MAP(wxSMILNode*, wxSMILNodeHashMap);

/*!
    @class wxSMILFile

    Defines a set of fragments plus an associated media file, and optional Audacity label file.
*/

class wxSMILFile: public wxObject
{
public:
    enum { Options_None = 0x0, Options_NoEpub = 0x01, Options_XMLDirective = 0x02 };

    wxSMILFile() { Init(); }
    ~wxSMILFile();
    
    wxSMILFile(const wxSMILFile& file) { Copy(file); }

    void operator=(const wxSMILFile& file) { Copy(file); }
    bool operator==(const wxSMILFile& file) const;
    void Copy(const wxSMILFile& file);
    void CopyPropertiesOnly(const wxSMILFile& file);
    void Init();
    void PruneLoneSequences() { m_rootNode.PruneLoneSequences(); }

    bool WriteXML(const wxString& smilFilename, int options = 0);
    bool WriteXML(wxTextOutputStream& textStream, int options = 0);
    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    bool ImportAudacityLabelFile(const wxString& filename);
    bool ExportAudacityLabelFile(const wxString& filename);

    void SetLanguage(const wxString& lang) { m_language = lang; }
    const wxString& GetLanguage() const { return m_language; }

    /// For searching a set of timings; not recursive.
    void CreateHashMap();
    void ClearHashMap();
    wxSMILNode* FindNode(const wxString& label) const;

    /// If the top is a seq with no epub type, with a single eq that has an epub type,
    /// get rid of the top level.
    bool OptimizeRoot();

    wxSMILNode              m_rootNode;
    wxString                m_mediaFilename;
    wxString                m_labelFilename;
    wxString                m_name; // A title for the file for convenience when editing
    wxString                m_language;
    double                  m_duration;

    // To speed up searching of timings
    wxSMILNodeHashMap       m_hashMap;
};

WX_DECLARE_OBJARRAY(wxSMILFile, wxSMILFileArray);

/*!
    @class wxSMILFileBundle

    Defines a bundle of files. You might have a bundle of timings for a single document, allowing
    use of several media files, each with a set of timings.
*/

class wxSMILFileBundle: public wxObject
{
public:
    wxSMILFileBundle() { Init(); }
    
    wxSMILFileBundle(const wxSMILFileBundle& bundle) { Copy(bundle); }

    void operator=(const wxSMILFileBundle& bundle) { Copy(bundle); }
    bool operator==(const wxSMILFileBundle& bundle) const;
    void Copy(const wxSMILFileBundle& bundle);
    void Init();

    wxSMILFileArray& GetTimingsArray() { return m_bundle; }
    const wxSMILFileArray& GetTimingsArray() const { return m_bundle; }
    void SetTimingsArray(const wxSMILFileArray& bundle) { m_bundle = bundle; }
    size_t GetCount() const { return GetTimingsArray().GetCount(); }

    bool Write(wxOutputStream& stream, wxDataOutputStream& dataStream) const;
    bool Read(wxInputStream& stream, wxDataInputStream& dataStream);

    // For searching a set of timings; not recursive.
    void CreateHashMaps();
    void ClearHashMaps();
    wxSMILNode* FindNode(const wxString& label, wxSMILFile** file) const;

    wxSMILFileArray         m_bundle;
    wxString                m_id; // Application defined id for associated information, such as a document id.
    wxString                m_name; // The name of this bundle
    wxString                m_smilFilename; // The SMIL file name to use
};

// WX_DECLARE_OBJARRAY(wxSMILFileBundle, wxSMILFileBundleArray);

#endif
    // _SMILUTILS_H_
