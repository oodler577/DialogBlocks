/////////////////////////////////////////////////////////////////////////////
// Name:        pmdocview.cpp
// Purpose:     Document/view base classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pmdocview.cpp,v 1.15 2007/12/21 08:40:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/clipbrd.h"
#include "wx/dataobj.h"
#include "wx/tokenzr.h"
#include "wx/config.h"
#include "wx/file.h"
#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/variant.h"
#include "wx/tokenzr.h"
#include "wx/arrimpl.cpp"

WX_DEFINE_OBJARRAY(pmVariantArray);

#include "guide/pmdoctemplate.h"
#include "guide/pmprojman.h"
#include "guide/pmtreectrl.h"
#include "guide/pmreportctrl.h"
#include "guide/pmcontain.h"
#include "guide/pmproject.h"
#include "guide/pmutils.h"
#include "guide/pmroot.h"
#include "guide/pmframe.h"

/*
 * pmDocument is a document associated with a particular tool.
 * For example, multiple notes are associated with the Notes tool.
 */

IMPLEMENT_CLASS(pmDocument, wxObject)

pmDocument::pmDocument(const wxString& name)
{
    m_name = name;
    m_view = (pmView*) NULL;
    m_modified = false;
    m_loaded = false;
    m_treeItem = wxTreeItemId();
    // m_listItem = -1;
    m_parent = (pmDocument*) NULL;
    m_project = (pmProject*) NULL;
    m_locked = false;
    m_id = 0;
    m_parentId = 0;
    m_transient = false;
    m_viewable = true;
    m_ownsFile = true;
    m_titleMode = 0;
//    m_useFileNameAsTitle = false;
}

pmDocument::~pmDocument()
{
    if (m_project)
    {
        m_project->OnDeleteDocument(this);
    }
    if (GetParent())
        Unlink();
}

/// Copy the information in the document.
/// Can be called by other CopyObject implementations.
void pmDocument::CopyObject(const pmDocument& doc)
{
    m_name = doc.m_name;
    m_modified = false;
    m_loaded = doc.m_loaded;
    m_treeItem = wxTreeItemId();
    m_parent = (pmDocument*) NULL;
    m_project = (pmProject*) NULL;
    m_locked = doc.m_locked;
    m_id = 0;
    m_parentId = 0;
    m_transient = doc.m_transient;
    m_viewable = doc.m_viewable;
    m_typeName = doc.m_typeName;
    m_iconName = doc.m_iconName;
    m_filename = wxEmptyString;
    m_ownsFile = doc.m_ownsFile;
    m_titleMode = doc.m_titleMode;

    // For the purposes of copy/paste, where we should not
    // copy via load/save, for example for images which would
    // be degraded by this process.
    if (m_originalFilename.IsEmpty())
        m_originalFilename = doc.m_originalFilename;
    if (m_originalFilename.IsEmpty() && doc.GetProject())
        m_originalFilename = doc.GetFullPath();
}

// Delete a document. This is called when
// the documents are cleared naturally when
// the project closes, not when a document is
// explicitly deleted by the user.
bool pmDocument::DeleteDocument(int flags)
{
    if (GetView())
    {
        pmGetProjectManager().UndisplayDocument(this, GetView()->GetMultiDocumentContainerWindow(), true);
    }

    pmGetProjectManager().RemoveFromSearchResults(this);

    // RemoveFile() just marks the file(s) for removal
    if (flags & pmDELETE_DOC_REMOVE_FILE)
        RemoveFile();

    DeleteChildren(flags);

//    Unlink();

    if (GetTreeItem())
    {
        pmGetProjectManager().GetTreeCtrl()->Delete(GetTreeItem());
        SetTreeItem(wxTreeItemId());
    }
    delete this;
    return true;
}

// Detach a document and its children from any view and any particular project
// (e.g. during a cut operation)
bool pmDocument::Detach()
{
    Unlink();

    GetProject()->SetModified(true);

    return DoDetach();
}

bool pmDocument::DoDetach()
{
    // Make sure the data is loaded in case it has to be
    // saved under a new filename after a paste
    if (IsModified())
        Save();
    if (!IsLoaded())
        Load();

    wxObjectList::compatibility_iterator node = m_children.GetFirst();
    while (node)
    {
        pmDocument* doc = (pmDocument*) node->GetData();

        doc->DoDetach();
        node = node->GetNext();
    }

    pmGetProjectManager().RemoveFromSearchResults(this);

    HideDocument();

    SetProject((pmProject*) NULL);

    if (GetTreeItem())
    {
        pmGetProjectManager().GetTreeCtrl()->Delete(GetTreeItem());
        SetTreeItem(wxTreeItemId());
    }
    return true;
}

// Set all project pointers
static void pmSetProjectPointers(pmDocument* doc, pmProject* project)
{
    doc->SetProject(project);

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        pmSetProjectPointers(child, project);

        node = node->GetNext();
    }
}

/// Attach a document and its children
/// (e.g. during a paste operation).
bool pmDocument::Attach(pmDocument* parent, pmDocument* insertAt, pmProject* project, int flags)
{
    wxASSERT_MSG( (parent != (pmDocument*) NULL), _T("Parent cannot be NULL in Attach") );
    wxASSERT_MSG( (!parent->GetChildren().Member(this)), _T("Note cannot be a member of parent already") );

    SetProject(project);

    Link(parent, insertAt);

    pmSetProjectPointers(this, project);
    
    project->SetModified(true);

    DoAttach(project, flags);

    pmGetProjectManager().AssociateDocument(pmGetProjectManager().GetTreeCtrl(), this, GetParent());

    return true;
}

bool pmDocument::DoAttach(pmProject* project, int flags)
{
    SetProject(project);

    // Create a new filename if it's empty, or if the destination project
    // is different from the source one.
    if (GetFilename().IsEmpty() || (project != pmGetProjectManager().GetClipboardProject()))
    {
        CreateNewDocument();

        SetProject(project);
        Save();
    }

    GetProject()->RemoveFromDeleteList(GetFullPath());

    wxObjectList::compatibility_iterator node = m_children.GetFirst();
    while (node)
    {
        pmDocument* doc = (pmDocument*) node->GetData();
        doc->DoAttach(project, flags);
        node = node->GetNext();
    }
    return true;
}

/// Link this document to the parent. Normally this just
/// calls AddChild, but there may be other linking
/// behaviour specific to documents, in which case the
/// function should be overridden and the base function called.
bool pmDocument::Link(pmDocument* parent, pmDocument* insertAt)
{
    parent->AddChild(this, insertAt);
    return true;
}

/// Unlink this document from its parent. Normally this just
/// calls RemoveChild, but there may be other unlinking
/// behaviour specific to documents, in which case the
/// function should be overridden and the base function called.
bool pmDocument::Unlink()
{
    wxASSERT( GetParent() != NULL );
    if (GetParent())
    {
        GetParent()->RemoveChild(this);
        return true;
    }
    return false;
}

/// Adds a child.
void pmDocument::AddChild(pmDocument* doc, pmDocument* insertAt)
{
    wxASSERT_MSG( (!m_children.Member(doc)), _T("Cannot add child twice"));

    if (insertAt)
    {
        wxObjectList::compatibility_iterator node = m_children.Find(insertAt);
        wxASSERT_MSG( (node != (wxObjectList::compatibility_iterator) NULL), _T("Node cannot be NULL in AddChild") );

        m_children.Insert(node, doc);
    }
    else
        m_children.Append(doc);

    doc->SetParent(this);
}

/// Sort children by name
bool pmDocument::SortChildren()
{
    wxList children;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();
        children.Append(child);

        wxObjectList::compatibility_iterator next = node->GetNext();
        delete node;

        node = next;
    }

    node = children.GetFirst();
    while (node)
    {
        pmDocument* child = (pmDocument*) node->GetData();

        pmDocument* insertBefore = NULL;

        wxObjectList::compatibility_iterator node2 = GetChildren().GetFirst();
        while (node2)
        {
            pmDocument* child2 = (pmDocument*) node2->GetData();
            if (child->GetName() < child2->GetName())
            {
                insertBefore = child2;
                break;
            }

            node2 = node2->GetNext();
        }

        AddChild(child, insertBefore);

        node = node->GetNext();
    }

    return true;
}

// Remove all disk file for this document and its children
void pmDocument::PurgeFiles(pmProject* project)
{
    if (project)
    {
        if (GetOwnsFile())
        {
            RemoveFile();
        }
        
        wxObjectList::compatibility_iterator node = m_children.GetFirst();
        while (node)
        {
            pmDocument* doc = (pmDocument*) node->GetData();
            doc->PurgeFiles(project);
            node = node->GetNext();
        }
    }
}

// Make sure this document is not being displayed
void pmDocument::HideDocument()
{
    pmView* view = GetView();
    if (view)
    {
        pmGetProjectManager().UndisplayDocument(this, view->GetMultiDocumentContainerWindow());
    }
}


// Delete all children
void pmDocument::DeleteChildren(int flags)
{
    wxObjectList::compatibility_iterator node = m_children.GetFirst();
    while (node)
    {
        pmDocument* doc = (pmDocument*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();
        doc->DeleteDocument(flags);
        node = next;
    }
    wxASSERT_MSG( (m_children.GetCount() == 0), _T("Children should be gone by now."));
}

// Is this child displayed?
bool pmDocument::IsDisplayed()
{
    if (GetView())
        return true;
    else
        return false;
}

// Get the full filename, including the project path
wxString pmDocument::GetFullPath() const
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project can't be NULL in GetFullPath"));
    // wxASSERT_MSG( (!wxIsAbsolutePath(GetFilename())), _T("Filename should be relative in GetFullPath"));
    return GetProject()->GetFullPath(GetFilename());
}

// Constuct a string representing the 'path' of this note.
wxString pmDocument::GetParentPath() const
{
    wxString path;

    pmDocument* parent = GetParent();
    while (parent)
    {
        wxString parentName;
        if (parent->IsKindOf(CLASSINFO(pmProjectRootNode)))
        {
            parentName = parent->GetProject()->GetProjectName();
        }
        else if (parent->IsKindOf(CLASSINFO(pmRootDocument)))
        {
            return path;
        }
        else
        {
            parentName = parent->GetName();
        }

        if (path == wxEmptyString)
            path = parentName ;
        else
            path = parentName + wxString(_T("/")) + path;

        parent = parent->GetParent();
    }
    return path;
}

// Return document or project name, as appropriate
wxString pmDocument::GetEffectiveName() const
{
    wxString name;
    if (IsKindOf(CLASSINFO(pmProjectRootNode)))
    {
        name = GetProject()->GetProjectName();
    }
    else if (IsKindOf(CLASSINFO(pmRootDocument)))
    {
        name = pmGetProjectManager().GetAppTitle();
    }
    else
    {
        name = GetName();
    }
    return name;
}

pmDocument* pmDocument::FindPreviousSibling() const
{
    pmDocument* parent = GetParent();
    if (parent != (pmDocument*) NULL)
    {
        wxObjectList::compatibility_iterator node = parent->GetChildren().Find((pmDocument*) this);
        if (node && node->GetPrevious())
        {
            return (pmDocument*) node->GetPrevious()->GetData();
        }
    }
    return (pmDocument*) NULL;
}

pmDocument* pmDocument::FindNextSibling() const
{
    pmDocument* parent = GetParent();
    if (parent != (pmDocument*) NULL)
    {
        wxObjectList::compatibility_iterator node = parent->GetChildren().Find((pmDocument*) this);
        if (node && node->GetNext())
        {
            return (pmDocument*) node->GetNext()->GetData();
        }
    }
    return (pmDocument*) NULL;
}

// Generate HTML for this document
bool pmDocument::GenerateHTMLHeader(wxTextOutputStream& stream)
{
#if wxUSE_UNICODE
    wxString encoding = wxT("utf-8");
#else
    wxString encoding = wxT("iso-8859-1");
#endif

    stream << _T("<HTML><HEAD>\n");
    stream << wxT("<META HTTP-EQUIV=\"Content-Type\" CONTENT=\"text/html; charset=") << encoding << wxT("\">\n");
    stream << wxT("<TITLE>") << GetName() << _T("</TITLE></HEAD>\n");
    stream << _T("<BODY>\n");
    stream << _T("<FONT FACE=\"Arial, Lucida Sans, Helvetica\">\n");

    return true;
}

bool pmDocument::GenerateHTMLFooter(wxTextOutputStream& stream)
{
    stream << _T("</FONT></BODY></HTML>\n");
    return true;
}

// Generate the heading using the note name
bool pmDocument::GenerateHTMLHeading(wxTextOutputStream& stream)
{
//    stream << _T("<H3>") << GetName() << _T("<HR NOSHADE COLOR=\"#000000\"></H3>\n");

//    stream << _T("<TABLE BORDER=0 WIDTH=\"100%\"><TR><TD BGCOLOR=\"#C0C0C0\"><B>");
//    stream << GetName() << _T("</B></TD></TR></TABLE><P>\n");

    stream << wxT("<H3>");
    pmOutputTextAsHTML(stream, GetName());
    stream << wxT("</H3>\n");

    return true;
}

// Write a document to HTML
bool pmDocument::WriteHTMLFile(const wxString& filename)
{
    if (pmIsReadOnly(filename))
        pmNotifyReadOnly(GetProject(), filename);

    if (pmIsReadOnly(filename))
        return false;

    wxFileOutputStream fstream(filename);
    if (!fstream.Ok())
    {
        return false;
    }
    {
        wxTextOutputStream stream(fstream);
        
        if (!this->GenerateHTMLHeader(stream))
        {
            return false;
        }
        if (!this->GenerateHTMLBody(stream))
        {
            return false;
        }
        if (!this->GenerateHTMLFooter(stream))
        {
            return false;
        }
    }
    
    return true;
}

// Create the menu that appears when the user right-clicks on the project tree.
// The default menu is fairly generic.
wxMenu* pmDocument::CreateMenu()
{
    wxString docName = pmGetProjectManager().GetStandardTerminology(pmTERMINOLOGY_DOCUMENT, true);

    // Create the tree edit menu
    wxMenu* menu = new wxMenu();

    menu->Append(pmID_DOC_NEW, wxString(_("&New")) + wxT(" ") + docName + wxT("..."));
    
    menu->AppendSeparator();
    
    menu->Append(pmID_TREE_PASTE_BEFORE, _("Paste &Before This ") + docName);
    menu->Append(pmID_TREE_PASTE_AFTER, _("Paste &After This ") + docName);
    menu->Append(pmID_TREE_PASTE_AS_CHILD, _("Paste As &Child of This ") + docName);
    menu->AppendSeparator();
    menu->Append(pmID_TREE_COPY, _("C&opy"));
    menu->Append(pmID_TREE_CUT, _("Cu&t"));
    menu->Append(pmID_TREE_DELETE, _("&Delete"));
    menu->AppendSeparator();
    menu->Append(pmID_SORT_CHILDREN, _("&Sort"));
    menu->AppendSeparator();
    menu->Append(pmID_TREE_RENAME, _("&Rename..."));
    menu->AppendSeparator();
    menu->Append(pmID_DOCUMENT_PROPERTIES, _("&Properties..."));
    return menu;
}

long pmDocument::GetListItem() const
{
    if (!pmGetProjectManager().GetListCtrl())
        return -1;

    int i;
    int len = pmGetProjectManager().GetListCtrl()->GetItemCount();
    for (i = 0; i < len; i++)
    {
        pmSearchData* data = (pmSearchData*) pmGetProjectManager().GetListCtrl()->GetItemData(i);
        if ((pmDocument*) data->m_object == this)
            return i;
    }
    return -1;
}

/// Add attributes to the index file. If you
/// override this, call the base function first.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
bool pmDocument::EnumerateAttributes(pmVariantArray& attributes)
{
    attributes.Add(wxVariant(GetName(), wxT("title")));
//    attributes.Add(wxVariant((long) this, wxT("id")));
    attributes.Add(wxVariant(GetTypeName(), wxT("type")));
    attributes.Add(wxVariant(GetFilename(), wxT("filename")));
    attributes.Add(wxVariant(GetIconName(), wxT("icon-name")));
    attributes.Add(wxVariant((long) IsTransient(), wxT("is-transient")));
    attributes.Add(wxVariant((long) GetOwnsFile(), wxT("owns-file")));
    attributes.Add(wxVariant((long) GetTitleMode(), wxT("title-mode")));

    /// A parent id of zero signifies the root project node or data root node
    long parentId = 0;
    if (this != GetProject()->GetProjectRootNode() && this != GetProject()->GetDataRootNode())
        parentId = (long) GetParent();

    attributes.Add(wxVariant(parentId, wxT("parent")));
    attributes.Add(wxVariant((long) GetLocked(), wxT("locked")));

    if (GetCreationDate().IsValid())
    {
        wxString dateStr;
        dateStr.Printf(_T("%d/%d/%d"), (int) GetCreationDate().GetDay(),
            (int) GetCreationDate().GetMonth()+1, (int) GetCreationDate().GetYear());
        attributes.Add(wxVariant(dateStr, wxT("created")));
    }
    return true;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool pmDocument::RecogniseAttribute(const wxVariant& attribute)
{
    wxString name(attribute.GetName());
    if (name == wxT("title"))
    {
        SetName(attribute.GetString());
        return true;
    }
    else if (name == wxT("id"))
    {
        SetId(attribute.GetLong());
        return true;
    }
    else if (name == wxT("parent"))
    {
        SetParentId(attribute.GetLong());
        return true;
    }
    else if (name == wxT("type") && !attribute.GetString().IsEmpty())
    {
        SetTypeName(attribute.GetString());
        return true;
    }
    else if (name == wxT("filename"))
    {
        SetFilename(attribute.GetString());
        return true;
    }
    else if (name == wxT("locked"))
    {
        SetLocked(attribute.GetLong() != 0);
        return true;
    }
    else if (name == wxT("is-transient"))
    {
        SetTransient(attribute.GetLong() != 0);
        return true;
    }
    else if (name == wxT("owns-file"))
    {
        SetOwnsFile(attribute.GetLong() != 0);
        return true;
    }
    else if (name == wxT("title-mode"))
    {
        SetTitleMode(attribute.GetLong());
        return true;
    }
    else if (name == wxT("icon-name") && !attribute.GetString().IsEmpty())
    {
        SetIconName(attribute.GetString()) ;
        return true;
    }
    else if (name == wxT("created"))
    {
        wxString dateStr = attribute.GetString();
        wxStringTokenizer tokenizer(dateStr, _T("/"));
        wxString dayStr = tokenizer.GetNextToken();
        wxString monthStr = tokenizer.GetNextToken();
        wxString yearStr = tokenizer.GetNextToken();
        
        int day = wxAtoi((const wxChar*) dayStr);
        int month = wxAtoi((const wxChar*) monthStr);
        int year = wxAtoi((const wxChar*) yearStr);
        
        SetCreationDate(wxDateTime((wxDateTime::wxDateTime_t) day, (wxDateTime::Month) (month-1), year));
        return true;
    }
    return false;
}

/// Is this document descendant of doc?
bool pmDocument::IsDescendant(pmDocument* doc) const
{
    if (this == doc)
        return true;

    if (!doc)
        return false;

    if (!GetParent())
        return false;

    return GetParent()->IsDescendant(doc);
}

/// Returns the first ancestor document that is independently viewable
const pmDocument* pmDocument::GetViewableDocument() const
{
    if (IsViewable())
        return this;
    if (!GetParent())
        return NULL;
    return GetParent()->GetViewableDocument();
}

pmDocument* pmDocument::GetViewableDocument()
{
    if (IsViewable())
        return this;
    if (!GetParent())
        return NULL;
    return GetParent()->GetViewableDocument();
}

// Creates in a default way a suitable view object.
pmView* pmDocument::CreateViewObject() const
{
    pmView* view = NULL;
    pmDocumentTemplate* docTempl = pmGetProjectManager().FindTemplateByType(GetTypeName());
    wxASSERT( docTempl != NULL );

    if (docTempl)
    {
        view = docTempl->CreateView();
    }

    return view;
}

/// Update the tree icon and title.
void pmDocument::UpdateTreeItem()
{
    int imageIndex = pmGetProjectManager().FindIconIndex(GetIconName());

    if (GetTreeItem().IsOk())
    {
        pmGetProjectManager().GetTreeCtrl()->SetItemImage(GetTreeItem(), imageIndex, wxTreeItemIcon_Normal);
        pmGetProjectManager().GetTreeCtrl()->SetItemImage(GetTreeItem(), imageIndex, wxTreeItemIcon_Selected);
        pmGetProjectManager().GetTreeCtrl()->SetItemText(GetTreeItem(), GetName());
    }

    if (GetListItem() > -1)
    {
        wxListItem info;
        info.m_text = GetName();
        info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE;
        info.m_itemId = GetListItem();
        info.m_col = 0;
        info.m_image = pmGetProjectManager().FindIconIndex(GetIconName());
        info.m_data = (long) 0;
        
        pmGetProjectManager().GetListCtrl()->SetItem(info);
    }
}

/// Returns true if this document can be cut.
bool pmDocument::CanCut()
{
    // TODO: put these tests in the appropriate classes.
    if (this->GetClassInfo() == CLASSINFO(pmRootDocument) ||
        this->GetClassInfo() == CLASSINFO(pmProjectRootNode) ||
        this->GetLocked())
        return false;
    else
        return true;
}

/// Returns true if this document can be deleted.
bool pmDocument::CanDelete()
{
    return CanCut();
}

/// Returns true if this document can be copy.
bool pmDocument::CanCopy()
{
    // TODO: put these tests in the appropriate classes.
    if (this->GetClassInfo() == CLASSINFO(pmRootDocument) ||
        this->GetClassInfo() == CLASSINFO(pmProjectRootNode))
        return false;
    else
        return true;
}

/// Returns true if this document can be pasted
/// as a child of parent, and in front of insertAt (or appended to the
/// end of parent's children if insertAt is NULL).
bool pmDocument::CanPaste(pmDocument* parent, pmDocument* insertAt)
{
    // Cannot paste a document as sibling or child of
    // a document that is its child.
    if (!parent)
        return false;

    if (parent->IsDescendant(this))
        return false;

    if (insertAt && (insertAt->GetClassInfo() == CLASSINFO(pmRootDocument) || insertAt->GetClassInfo() == CLASSINFO(pmProjectRootNode)))
        return false;

    if (parent->GetClassInfo() == CLASSINFO(pmRootDocument) || !parent->GetProject())
        return false;
    
    return true;
}

/// Returns true if the cut operation succeeded.
bool pmDocument::Cut()
{
    if (GetProject())
        GetProject()->SetModified(true);

    pmGetProjectManager().ClearClipboard();
    pmGetProjectManager().SetClipboard(this);

    Detach();

    return true;
}

/// Returns true if the deletion operation succeeded.
bool pmDocument::Delete()
{
    if (GetProject())
        GetProject()->SetModified(true);

    DeleteDocument(pmDELETE_DOC_FORCE|pmDELETE_DOC_REMOVE_FILE);

#if 0

    Detach();
#endif
    return true;
}

/// Returns true if the copy operation succeeded.
bool pmDocument::Copy()
{
    pmGetProjectManager().ClearClipboard();
    pmDocument* newDoc = this->DeepClone();
    if (newDoc)
    {
        pmGetProjectManager().SetClipboard(newDoc);
        return true;
    }

    return false;
}

/// Returns true if the paste operation succeeded.
bool pmDocument::Paste(pmDocument* parent, pmDocument* insertAt)
{
    if (parent->GetProject())
        parent->GetProject()->SetModified(true);

    Attach(parent, insertAt, parent->GetProject());
    pmGetProjectManager().GetTreeCtrl()->EnsureVisible(GetTreeItem());

    return true;
}

/// Clone the whole hierarchy
pmDocument* pmDocument::DeepClone()
{
    pmDocument* newDoc = Clone();
    if (!newDoc)
        return NULL;
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        pmDocument* childDoc = (pmDocument*) node->GetData();
        pmDocument* newChildDoc = childDoc->DeepClone();
        if (!newChildDoc)
            return NULL;

        newChildDoc->Link(newDoc);

        node = node->GetNext();
    }
    return newDoc;
}

void pmDocument::SetUseFileNameAsTitle(bool filenameAsTitle)
{ 
    pmDocumentTemplate* docTempl = pmGetProjectManager().FindTemplateByType(GetTypeName());
    if (!docTempl)
        docTempl = pmGetProjectManager().FindTemplateByInfo(GetClassInfo());
//    wxASSERT( docTempl != NULL );

    if (docTempl)
    {
        docTempl->SetUseFileNameAsTitle(filenameAsTitle);
    }
}

bool pmDocument::GetUseFileNameAsTitle() const
{ 
//    return (m_useFileNameAsTitle || pmGetProjectManager().GetUseFileNameAsTitle());
    pmDocumentTemplate* docTempl = pmGetProjectManager().FindTemplateByType(GetTypeName());
    if (!docTempl)
        docTempl = pmGetProjectManager().FindTemplateByInfo(GetClassInfo());
//    wxASSERT( docTempl != NULL );

    if (docTempl)
    {
        return docTempl->GetUseFileNameAsTitle();
    }
    else
        return false;
}

void pmDocument::InternalSetModified(bool mod)
{
    m_modified = mod;
    
    if (GetView())
        GetView()->RefreshTitle();
}

void pmDocument::InternalSetFilename(const wxString& filename)
{
    m_filename = filename;

    if (GetUseFileNameAsTitle() && !m_filename.IsEmpty())
        SetName(wxFileNameFromPath(m_filename), true);
}

void pmDocument::InternalSetName(const wxString& name, bool force)
{
    if (!force && GetUseFileNameAsTitle() && !m_filename.IsEmpty())
        m_name = wxFileNameFromPath(m_filename);
    else
        m_name = name;
}

/// Save to new folder.
bool pmDocument::SaveAs(const wxString& oldFolder, const wxString& newFolder)
{
    if (IsLoaded())
    {
        SetModified(true);
        return Save();
    }
    else
    {
        wxString filename(GetFilename());
        if (!filename.IsEmpty())
        {
            wxString oldPath = oldFolder + wxFILE_SEP_PATH + filename;
            wxString newPath = GetFullPath();

            if (oldPath != newPath && wxFileExists(oldPath))
            {
                return wxCopyFile(oldPath, newPath);
            }
            else
                return true;
        }
        return true;
    }
}

/// Try to copy the original file to the current file,
/// during a paste operation.
bool pmDocument::CopyOriginalFile()
{
    if (!m_originalFilename.IsEmpty() && !m_filename.IsEmpty() && wxFileExists(m_originalFilename))
    {
        wxString originalFilename = m_originalFilename;
        m_originalFilename = wxEmptyString;

        wxString filename(GetFullPath());
        if (wxCopyFile(originalFilename, filename))
        {
            if (IsLoaded())
            {
                SetLoaded(false);
                Load();
            }
            return true;
        }
    }
    return false;
}

/// Help that calls pmProjectManager::GetHTMLIconName
wxString pmDocument::GetHTMLIconName(const wxString& id) const
{
    return pmGetProjectManager().GetHTMLIconName(id);
}


#if 0

/*
 * pmNodeDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pmNodeDocument, pmDocument)

pmNodeDocument::pmNodeDocument(const wxString& name): pmDocument(name)
{
}

#endif

/*
 * pmView represents a particular tool, such as Notes or Characters.
 * It manages the organisation of and navigation through the documents
 * associated with this tool.
 */

IMPLEMENT_CLASS(pmView, wxEvtHandler)

wxList pmView::sm_views;

pmView::pmView(const wxString& name)
{
    m_name = name;
    m_window = NULL;
    m_containerWindow = NULL;
    m_document = NULL;
    m_docked = true;
    m_undockedFrame = NULL;
    m_toolBar = NULL;

    sm_views.Append(this);
}

pmView::~pmView()
{
    sm_views.DeleteObject(this);
}

wxFrame* pmView::GetFrame() const
{
    return m_undockedFrame ? (wxFrame*) m_undockedFrame : (wxFrame*) pmGetProjectManager().GetMainFrame();
}

// Called by e.g. the title edit control when editing is done.
// This function changes the title in the document, view, and tree control.
bool pmView::OnChangeTitle(const wxString& title)
{
    if (GetDocument())
    {
        if (GetDocument()->GetName() == title)
        {
            return true;
        }

        if(GetDocument()->GetUseFileNameAsTitle())
        {
            wxString oldFilename = GetDocument()->GetFullPath();
            wxString newFilename = GetDocument()->GetProject()->GetFullPath(title);
            if (oldFilename != newFilename)
            {
                if (wxFileExists(newFilename))
                {
                    // TODO: what calls OnChangeTitle - has it already changed things?
                    wxMessageBox(_("Sorry, this filename already exists."), _("Rename document"), wxICON_EXCLAMATION|wxOK);
                    return false;
                }
                if (wxFileExists(oldFilename))
                {
                    if (!wxRenameFile(oldFilename, newFilename))
                    {
                        wxMessageBox(_("Sorry, could not rename file."), _("Rename document"), wxICON_EXCLAMATION|wxOK);
                        return false;
                    }
                }
                GetDocument()->SetFilename(title);
            }
        }

        GetDocument()->SetName(title, true);
        GetDocument()->GetProject()->SetModified(true);        

        RefreshHeader();

#if 0
        if (GetDocument()->GetListItem() > -1)
        {
            pmGetProjectManager().GetTreeCtrl()->SetItemText(GetDocument()->GetTreeItem(), title);

            wxListItem info;
            info.m_text = title;
            info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE;
            info.m_itemId = GetDocument()->GetListItem();
            info.m_col = 0;
            info.m_image = pmGetProjectManager().FindIconIndex(GetDocument()->GetIconName());
            info.m_data = (long) 0;

            pmGetProjectManager().GetListCtrl()->SetItem(info);
        }
#endif

        RefreshTitle();
    }
    return true;
}

void pmView::RefreshTitle()
{
    if (!GetDocument() || !GetContainerWindow())
        return;

    if (!GetDocked())
    {
        if (pmGetProjectManager().GetAutoSetFrameTitle())
            GetUndockedFrame()->SetTitle(pmGetProjectManager().GetFrameTitle(GetDocument()));
    }
    else
    {
        if (pmGetProjectManager().GetAutoSetFrameTitle())
            ((wxFrame*) wxTheApp->GetTopWindow())->SetTitle(pmGetProjectManager().GetFrameTitle(GetDocument()));

        pmContainerWindow* container = GetContainerWindow();
        wxFrame* frame = container->FindFrame();
        if (pmGetProjectManager().GetAutoSetFrameTitle())
            frame->SetTitle(pmGetProjectManager().GetFrameTitle(GetDocument()));

        pmMultiDocumentContainerWindow* multiContainer = pmGetProjectManager().GetMultiDocumentContainerWindowForFrame(frame);

        if (multiContainer->GetMultipleDocumentMode())
        {
            int id = multiContainer->GetContainerWindowIndex(container);
            if (id > -1)
                multiContainer->GetNavigationBar()->OnChangeDocumentTitle(id);
        }
    }
}

//// Called when the header needs refreshing, e.g. if the title changed.
void pmView::RefreshHeader()
{
    if (GetWindow() && GetWindow()->IsKindOf(CLASSINFO(pmViewContainerWindow)) && GetDocument())
    {
        pmViewContainerWindow* containerWindow = (pmViewContainerWindow*) GetWindow();
        if (containerWindow->GetHeaderWindow() && containerWindow->GetHeaderWindow()->IsShown())
        {
            containerWindow->GetHeaderWindow()->SetText(GetDocument()->GetEffectiveName());
            containerWindow->GetHeaderWindow()->Refresh();
            if (GetDocument()->GetTreeItem().IsOk())
                pmGetProjectManager().GetTreeCtrl()->SetItemText(GetDocument()->GetTreeItem(), GetDocument()->GetEffectiveName());

            if (GetDocument()->GetListItem() > -1)
            {
                wxListItem info;
                info.m_text = GetDocument()->GetEffectiveName();
                info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE;
                info.m_itemId = GetDocument()->GetListItem();
                info.m_col = 0;
                info.m_image = pmGetProjectManager().FindIconIndex(GetDocument()->GetIconName());
                info.m_data = (long) 0;
                
                pmGetProjectManager().GetListCtrl()->SetItem(info);
            }
        }
    }
}

//// Called when the view's appearance has been changed and needs refreshing
void pmView::RefreshAppearance()
{
    RefreshHeader();
    if (GetWindow())
        GetWindow()->Refresh();
}

void pmView::EditTitle()
{
    if (GetWindow() && GetWindow()->IsKindOf(CLASSINFO(pmViewContainerWindow)))
    {
        pmViewContainerWindow* containerWindow = (pmViewContainerWindow*) GetWindow();
        if (containerWindow->GetHeaderWindow() && containerWindow->GetHeaderWindow()->IsShown() && !GetDocument()->GetLocked())
        {
            containerWindow->GetHeaderWindow()->ShowEditCtrl();
        }
    }
}

void pmView::EndEditTitle()
{
    if (GetWindow() && GetWindow()->IsKindOf(CLASSINFO(pmViewContainerWindow)))
    {
        pmViewContainerWindow* containerWindow = (pmViewContainerWindow*) GetWindow();
        if (containerWindow->GetHeaderWindow() && containerWindow->GetHeaderWindow()->IsShown() && !GetDocument()->GetLocked())
        {            
            containerWindow->GetHeaderWindow()->HideEditCtrl();
        }
    }
}

// Dock or undock the view
bool pmView::Dock()
{
    return true;
}

bool pmView::Undock()
{
    return true;
}

pmMultiDocumentContainerWindow* pmView::GetMultiDocumentContainerWindow()
{
    pmContainerWindow* container = GetContainerWindow();
    if (container)
    {
        wxFrame* frame = container->FindFrame();
        if (frame)
            return pmGetProjectManager().GetMultiDocumentContainerWindowForFrame(frame);
    }
    return NULL;
}

int pmCompareVariants(wxVariant** item1, wxVariant** item2)
{
    wxString str1((*item1)->GetName());
    wxString str2((*item2)->GetName());
    return wxStricmp(str1.c_str(), str2.c_str());
}
