/////////////////////////////////////////////////////////////////////////////
// Name:        pxdocview.cpp
// Purpose:     Document/view base classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-08-15
// RCS-ID:      $Id: pxdocview.cpp,v 1.15 2007/12/21 08:40:48 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:     wxWindows licence
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/tokenzr.h>
#include <wx/config.h>
#include <wx/file.h>
#include <wx/wfstream.h>
#include <wx/datstrm.h>
#include <wx/txtstrm.h>
#include <wx/variant.h>
#include <wx/arrimpl.cpp>

WX_DEFINE_OBJARRAY(pxVariantArray);

#include "pixie/pxdoctemplate.h"
#include "pixie/pxprojman.h"
#include "pixie/pxreportctrl.h"
#include "pixie/pxcontain.h"
#include "pixie/pxproject.h"
#include "pixie/pxutils.h"
#include "pixie/pxroot.h"
#include "pixie/pxframe.h"
#include "pixie/pxsavedocumentdialog.h"
#include "pixie/pxstorage.h"

#include "uiutils/tageditordialog.h"
#include "uiutils/uiutils.h"

IMPLEMENT_CLASS(pxDocumentData, wxObject)

/*
 * pxDocument is a document associated with a particular tool.
 * For example, multiple notes are associated with the Notes tool.
 */

IMPLEMENT_CLASS(pxDocument, wxObject)

pxDocument::pxDocument(const wxString& name)
{
    m_documentTemplate = NULL;
    m_name = name;
    m_view = (pxView*) NULL;
    m_modified = false;
    m_loaded = false;
    m_navigatorItem = NULL;

    m_parent = (pxDocument*) NULL;
    m_project = (pxProject*) NULL;
    m_locked = false;
    m_id = 0;
    m_currentDataId = 0;
    m_parentId = 0;
    m_viewable = true;
    m_ownsFile = true;
    m_titleMode = 0;
    m_timeLastSaved = 0;
    m_timeLastModified = 0;
    m_undockedRect.SetPosition(wxDefaultPosition);
    m_undockedRect.SetSize(wxDefaultSize);
    m_undockedWindowStatus = pxSHOW_STATUS_UNKNOWN;
}

pxDocument::~pxDocument()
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
void pxDocument::CopyObject(const pxDocument& doc)
{
    m_name = doc.m_name;
    m_modified = false;
    m_loaded = doc.m_loaded;
    m_undockedRect = doc.m_undockedRect;
    m_undockedWindowStatus = doc.m_undockedWindowStatus;
    m_parent = (pxDocument*) NULL;
    m_project = (pxProject*) NULL;
    m_locked = doc.m_locked;
    m_id = 0;
    m_timeLastSaved = 0;
    m_timeLastModified = 0;
    m_currentDataId = 0;
    m_parentId = 0;
    //m_transient = doc.m_transient;
    m_viewable = doc.m_viewable;
    m_typeName = doc.m_typeName;
    m_iconName = doc.m_iconName;
    m_statusIconName = doc.m_statusIconName;
    m_textColour = doc.m_textColour;
    m_textBackgroundColour = doc.m_textBackgroundColour;
    m_filename = wxEmptyString;
    m_ownsFile = doc.m_ownsFile;
    m_titleMode = doc.m_titleMode;
    m_defaultExtension = doc.m_defaultExtension;
    m_documentTemplate = doc.m_documentTemplate;

    // For the purposes of copy/paste, where we should not
    // copy via load/save, for example for images which would
    // be degraded by this process.
    if (m_originalFilename.IsEmpty())
        m_originalFilename = doc.m_originalFilename;
    if (m_originalFilename.IsEmpty() && doc.GetProject())
        m_originalFilename = doc.GetFullPath();

    m_tags = doc.m_tags;

    m_created = doc.m_created;
}

// Init the document
bool pxDocument::CreateNewDocument(int flags, pxDocumentData* data)
{
    if (GetProject())
        return GetProject()->GetProjectStorage()->InitializeNewDocument(& pxGetProjectManager(), GetProject(), this, flags, data);
    else
        return false;
}

// Shows a new document prompt according to flags. By default,
// calls storage class function to implement this.
bool pxDocument::NewDocumentPrompt(wxWindow* parent, int flags, pxDocumentData* data)
{
    if (GetProject())
        return GetProject()->GetProjectStorage()->NewDocumentPrompt(& pxGetProjectManager(), GetProject(), this, parent, flags, data);
    else
        return false;
}

// Remove the file from disk
bool pxDocument::RemoveFile()
{
    ScheduleForDeletion();
    return true;
}

// Delete a document. This is called when
// the documents are cleared naturally when
// the project closes, not when a document is
// explicitly deleted by the user.
bool pxDocument::DeleteDocument(int flags)
{
    if (GetView())
    {
        // Can't reuse the view since it will cause the container/tab not to be deleted,
        // then we'll get a complaint later when closing the tab that a view still points
        // to the container (pxMultiDocumentContainerWindow::CloseContainer - "Another view was pointing to a container being deleted."
        if (!pxGetProjectManager().UndisplayDocument(this, GetView()->GetMultiDocumentContainerWindow(),
            /* pxUNDISPLAY_REUSE_VIEW| */ pxUNDISPLAY_DESTROY_CONTAINER|pxUNDISPLAY_HIDE_WINDOWS|pxUNDISPLAY_FORCE))
            return false;
    }

    pxGetProjectManager().RemoveFromSearchResults(this);

    // RemoveFile() just marks the file(s) for removal
    if (flags & pxDELETE_DOC_REMOVE_FILE)
        RemoveFile();

    DeleteChildren(flags);

    RefreshParentDisplay();

    if (GetNavigatorItem())
    {
        pxGetProjectManager().GetNavigator()->DeleteItem(GetNavigatorItem());
        SetNavigatorItem(NULL);
    }
    delete this;
    return true;
}

// Detach a document and its children from any view and any particular project
// (e.g. during a cut operation)
bool pxDocument::Detach(int detachFlags)
{
    Unlink();

    GetProject()->SetAllModified(true);

    return DoDetach(detachFlags);
}

bool pxDocument::DoDetach(int detachFlags)
{
    // Make sure the data is loaded in case it has to be
    // saved under a new filename after a paste
    if (IsModified())
    {
        if (!Save(pxSAVE_QUIET))
            return false;
    }

    if (!IsLoaded())
        Load();

    // Schedule any data associated with the document for deletion.
    // It should be OK for the underlying record to be deleted from
    // the SQLite file so long as the document has all the in-memory
    // (or on-file) information required to write the record from scratch again.
    ScheduleForDeletion();

    wxObjectList::compatibility_iterator node = m_children.GetFirst();
    while (node)
    {
        pxDocument* doc = (pxDocument*) node->GetData();

        if (!doc->DoDetach(detachFlags))
            return false;

        node = node->GetNext();
    }

    pxGetProjectManager().RemoveFromSearchResults(this);

    int undisplayFlags = pxUNDISPLAY_DEFAULTS;
    undisplayFlags &= ~pxUNDISPLAY_REUSE_VIEW; // 2011-11-29: remove pxUNDISPLAY_REUSE_VIEW so Cut doesn't leave container
    if (detachFlags & pxDETACH_KEEP_DATA)
        undisplayFlags |= pxUNDISPLAY_KEEP_DATA;
    if (!HideDocument(undisplayFlags))
        return false;

    SetProject((pxProject*) NULL);

    if (GetNavigatorItem())
    {
        pxGetProjectManager().GetNavigator()->DeleteItem(GetNavigatorItem());
        SetNavigatorItem(NULL);
    }
    return true;
}

// Set all project pointers
static void pxSetProjectPointers(pxDocument* doc, pxProject* project)
{
    doc->SetProject(project);

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        pxSetProjectPointers(child, project);

        node = node->GetNext();
    }
}

/// Attach a document and its children
/// (e.g. during a paste operation).
bool pxDocument::Attach(pxDocument* parent, pxDocument* insertAt, pxProject* project, int flags)
{
    wxASSERT_MSG( (parent != (pxDocument*) NULL), _T("Parent cannot be NULL in Attach") );
    wxASSERT_MSG( (!parent->GetChildren().Member(this)), _T("Note cannot be a member of parent already") );

    SetProject(project);

    Link(parent, insertAt);

    pxSetProjectPointers(this, project);
    
    project->SetAllModified(true);

    DoAttach(project, flags);

    pxGetProjectManager().AssociateDocument(this, GetParent());

    return true;
}

bool pxDocument::DoAttach(pxProject* project, int flags)
{
    SetProject(project);

    if (GetId() == 0)
        SetId(project->AllocateNewId());

    // JACS: should no longer do this in DoAttach.
#if 0
    // Create a new filename if it's empty, or if the destination project
    // is different from the source one.
    if (GetFilename().IsEmpty() || (project != pxGetProjectManager().GetClipboardProject()))
    {
        CreateNewDocument();

        SetProject(project);
        Save();
    }
#endif

    // In case we previously scheduled it for deletion
    UnscheduleForDeletion();

    wxObjectList::compatibility_iterator node = m_children.GetFirst();
    while (node)
    {
        pxDocument* doc = (pxDocument*) node->GetData();
        doc->DoAttach(project, flags);
        node = node->GetNext();
    }
    return true;
}

// Override to schedule other objects for deletion
void pxDocument::ScheduleForDeletion()
{
    if (GetProject())
        GetProject()->GetProjectStorage()->ScheduleObjectForDeletion(& pxGetProjectManager(), GetProject(), this);
}

// Override to unschedule other objects for deletion
void pxDocument::UnscheduleForDeletion()
{
    // In case we previously scheduled it for deletion
    if (GetProject() && GetProject()->GetProjectStorage())
        GetProject()->GetProjectStorage()->UnscheduleObjectForDeletion(& pxGetProjectManager(), GetProject(), this);
}

/// Link this document to the parent. Normally this just
/// calls AddChild, but there may be other linking
/// behaviour specific to documents, in which case the
/// function should be overridden and the base function called.
bool pxDocument::Link(pxDocument* parent, pxDocument* insertAt)
{
    parent->AddChild(this, insertAt);
    return true;
}

/// Unlink this document from its parent. Normally this just
/// calls RemoveChild, but there may be other unlinking
/// behaviour specific to documents, in which case the
/// function should be overridden and the base function called.
bool pxDocument::Unlink()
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
void pxDocument::AddChild(pxDocument* doc, pxDocument* insertAt)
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
bool pxDocument::SortChildren()
{
    wxList children;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        children.Append(child);

        wxObjectList::compatibility_iterator next = node->GetNext();
        GetChildren().DeleteNode(node);

        node = next;
    }

    node = children.GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();

        pxDocument* insertBefore = NULL;

        wxObjectList::compatibility_iterator node2 = GetChildren().GetFirst();
        while (node2)
        {
            pxDocument* child2 = (pxDocument*) node2->GetData();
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

// Remove all disk file for this document and its children.
// This is storage-type independent since it uses RemoveFile.
void pxDocument::PurgeFiles(pxProject* project)
{
    if (project)
    {
        RemoveFile();
        
        wxObjectList::compatibility_iterator node = m_children.GetFirst();
        while (node)
        {
            pxDocument* doc = (pxDocument*) node->GetData();
            doc->PurgeFiles(project);
            node = node->GetNext();
        }
    }
}

// Make sure this document is not being displayed
bool pxDocument::HideDocument(int undisplayFlags)
{
    pxView* view = GetView();
    if (view)
    {
        return pxGetProjectManager().UndisplayDocument(this, view->GetMultiDocumentContainerWindow(), undisplayFlags);
    }
    return true;
}


// Delete all children
void pxDocument::DeleteChildren(int flags)
{
    wxObjectList::compatibility_iterator node = m_children.GetFirst();
    while (node)
    {
        pxDocument* doc = (pxDocument*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();
        doc->DeleteDocument(flags);
        node = next;
    }
    wxASSERT_MSG( (m_children.GetCount() == 0), _T("Children should be gone by now."));
}

// Find child by unique ID
pxDocument* pxDocument::FindChildByUniqueId(const wxString& id) const
{
    if (!GetProject())
        return NULL;

    wxObjectList::compatibility_iterator node = m_children.GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();
        wxString id2 = GetProject()->GetProjectStorage()->GetUniqueIdentifier(& pxGetProjectManager(), GetProject(), child);
        if (id2 == id)
            return child;

        node = node->GetNext();
    }
    return NULL;
}

// Is this child displayed?
bool pxDocument::IsDisplayed()
{
    if (GetView())
        return true;
    else
        return false;
}

// Get template
pxDocumentTemplate* pxDocument::GetTemplate() const
{
    if (m_documentTemplate)
        return m_documentTemplate;
    else
        return pxGetProjectManager().FindTemplateByType(GetTypeName(), GetProject());
}

// Get the full filename, including the project path
wxString pxDocument::GetFullPath() const
{
    wxASSERT_MSG( (GetProject() != (pxProject*) NULL), _T("Project can't be NULL in GetFullPath"));
    //wxASSERT_MSG( (!wxIsAbsolutePath(GetFilename())), _T("Filename should be relative in GetFullPath"));

    return GetProject()->GetFullPath(GetFilename());
}

// Constuct a string representing the 'path' of this note.
wxString pxDocument::GetParentPath() const
{
    wxString path;

    pxDocument* parent = GetParent();
    while (parent)
    {
        wxString parentName;
        if (parent->IsKindOf(CLASSINFO(pxProjectRootNode)))
        {
            parentName = parent->GetProject()->GetProjectName();
        }
        else if (parent->IsKindOf(CLASSINFO(pxRootDocument)))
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
wxString pxDocument::GetEffectiveName() const
{
    wxString name;
    if (IsKindOf(CLASSINFO(pxProjectRootNode)))
    {
        name = GetProject()->GetProjectName();
    }
    else if (IsKindOf(CLASSINFO(pxRootDocument)))
    {
        name = pxGetProjectManager().GetAppTitle();
    }
    else
    {
        name = GetName();
    }
    return name;
}

pxDocument* pxDocument::FindPreviousSibling() const
{
    pxDocument* parent = GetParent();
    if (parent != (pxDocument*) NULL)
    {
        wxObjectList::compatibility_iterator node = parent->GetChildren().Find((pxDocument*) this);
        if (node && node->GetPrevious())
        {
            return (pxDocument*) node->GetPrevious()->GetData();
        }
    }
    return (pxDocument*) NULL;
}

pxDocument* pxDocument::FindNextSibling() const
{
    pxDocument* parent = GetParent();
    if (parent != (pxDocument*) NULL)
    {
        wxObjectList::compatibility_iterator node = parent->GetChildren().Find((pxDocument*) this);
        if (node && node->GetNext())
        {
            return (pxDocument*) node->GetNext()->GetData();
        }
    }
    return (pxDocument*) NULL;
}

// Generate HTML for this document
bool pxDocument::GenerateHTMLHeader(wxTextOutputStream& stream)
{
#if wxUSE_UNICODE
    wxString encoding = wxT("utf-8");
#else
    wxString encoding = wxT("iso-8859-1");
#endif

    stream << _T("<html><head>\n");
    stream << wxT("<meta http-equiv=\"Content-Type\" content=\"text/html; charset=") << encoding << wxT("\">\n");
    stream << wxT("<title>") << GetName() << _T("</title></head>\n");
    stream << _T("<body>\n");
    stream << _T("<font face=\"Arial, Lucida Sans, Helvetica\">\n");

    return true;
}

bool pxDocument::GenerateHTMLFooter(wxTextOutputStream& stream)
{
    stream << _T("</font></body></html>\n");
    return true;
}

// Generate the heading using the note name
bool pxDocument::GenerateHTMLHeading(wxTextOutputStream& stream)
{
//    stream << _T("<H3>") << GetName() << _T("<HR NOSHADE COLOR=\"#000000\"></H3>\n");

//    stream << _T("<TABLE BORDER=0 WIDTH=\"100%\"><TR><TD BGCOLOR=\"#C0C0C0\"><B>");
//    stream << GetName() << _T("</B></TD></TR></TABLE><P>\n");

    stream << wxT("<h3>");
    pxOutputTextAsHTML(stream, GetName());
    stream << wxT("</h3>\n");

    return true;
}

// Write a document to HTML
bool pxDocument::WriteHTMLFile(const wxString& filename, wxRichTextStyleSheet* styleSheet)
{
    if (pxIsReadOnly(filename))
        pxNotifyReadOnly(GetProject(), filename);

    if (pxIsReadOnly(filename))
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
        if (!this->GenerateHTMLBody(stream, styleSheet))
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
wxMenu* pxDocument::CreateMenu()
{
    wxString docName = pxGetProjectManager().GetStandardTerminology(pxTERMINOLOGY_DOCUMENT, true);

    // Create the tree edit menu
    wxMenu* menu = new wxMenu();

    if (GetProject() && GetProject()->GetProjectStorage()->IsSingleFileBasedStorage())
    {
        menu->Append(pxID_TREE_COPY, _("C&opy"));
        menu->AppendSeparator();
        menu->Append(pxID_TREE_RENAME, _("&Rename..."));
        menu->AppendSeparator();
        menu->Append(pxID_DOCUMENT_PROPERTIES, _("&Properties..."));
    }
    else
    {
        menu->Append(pxID_DOC_NEW, wxString(_("&New")) + wxT(" ") + docName + wxT("..."));
        
        menu->AppendSeparator();
        
        if (pxGetProjectManager().GetProjectStructureUndo())
        {
            // New layout
            menu->Append(pxID_PROJECT_UNDO, _("&Undo"));
            menu->Append(pxID_PROJECT_REDO, _("&Redo"));
            menu->AppendSeparator();
            menu->Append(pxID_TREE_COPY, _("C&opy"));
            menu->Append(pxID_TREE_CUT, _("Cu&t"));
            menu->Append(pxID_TREE_DELETE, _("&Delete"));
            menu->AppendSeparator();
            menu->Append(pxID_TREE_PASTE_BEFORE, _("Paste &Before This ") + docName);
            menu->Append(pxID_TREE_PASTE_AFTER, _("Paste &After This ") + docName);
            menu->Append(pxID_TREE_PASTE_AS_CHILD, _("Paste As &Child of This ") + docName);
            menu->AppendSeparator();
            menu->Append(pxID_TREE_MOVE_UNDER_HERE, wxString(_("&Move Under This")) + wxT(" ") + docName + wxT("..."));
            menu->AppendSeparator();
            menu->Append(pxID_SORT_CHILDREN, _("&Sort"));
            if (IsKindOf(CLASSINFO(pxProjectRootNode)) && GetProject())
                menu->Append(pxID_TREE_CLOSE_PROJECT, wxString(_("&Close")));
            menu->AppendSeparator();
            menu->Append(pxID_TREE_RENAME, _("&Rename..."));
            menu->Append(pxID_DOCUMENT_PROPERTIES, _("&Properties..."));
        }
        else
        {
            menu->Append(pxID_TREE_PASTE_BEFORE, _("Paste &Before This ") + docName);
            menu->Append(pxID_TREE_PASTE_AFTER, _("Paste &After This ") + docName);
            menu->Append(pxID_TREE_PASTE_AS_CHILD, _("Paste As &Child of This ") + docName);
            menu->Append(pxID_TREE_MOVE_UNDER_HERE, wxString(_("&Move Under This")) + wxT(" ") + docName + wxT("..."));
            menu->AppendSeparator();
            menu->Append(pxID_TREE_COPY, _("C&opy"));
            menu->Append(pxID_TREE_CUT, _("Cu&t"));
            menu->Append(pxID_TREE_DELETE, _("&Delete"));
            menu->AppendSeparator();
            menu->Append(pxID_SORT_CHILDREN, _("&Sort"));
            if (IsKindOf(CLASSINFO(pxProjectRootNode)) && GetProject())
                menu->Append(pxID_TREE_CLOSE_PROJECT, wxString(_("&Close")));
            menu->AppendSeparator();
            menu->Append(pxID_TREE_RENAME, _("&Rename..."));
            menu->AppendSeparator();
            menu->Append(pxID_DOCUMENT_PROPERTIES, _("&Properties..."));
        }

    }

    return menu;
}

long pxDocument::GetListItem() const
{
    if (!pxGetProjectManager().GetListCtrl())
        return -1;

    int i;
    int len = pxGetProjectManager().GetListCtrl()->GetItemCount();
    for (i = 0; i < len; i++)
    {
        pxSearchData* data = (pxSearchData*) pxGetProjectManager().GetListCtrl()->GetItemData(i);
        if ((pxDocument*) data->m_object == this)
            return i;
    }
    return -1;
}

/// Add attributes to the index file. If you
/// override this, call the base function first.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
bool pxDocument::EnumerateAttributes(pxVariantArray& attributes)
{
    attributes.Add(wxVariant(GetName(), wxT("title")));
    attributes.Add(wxVariant(m_id, wxT("id")));
    attributes.Add(wxVariant(GetTypeName(), wxT("type")));
    attributes.Add(wxVariant(GetFilename(), wxT("filename")));
    attributes.Add(wxVariant(GetIconName(), wxT("icon-name")));
    if (!GetStatusIconName().IsEmpty())
        attributes.Add(wxVariant(GetStatusIconName(), wxT("status-icon-name")));
    //attributes.Add(wxVariant((long) IsTransient(), wxT("is-transient")));
    attributes.Add(wxVariant((long) GetOwnsFile(), wxT("owns-file")));
    attributes.Add(wxVariant((long) GetTitleMode(), wxT("title-mode")));

    /// A parent id of zero signifies the root project node or data root node
    long parentId = 0;
    if (this != GetProject()->GetProjectRootNode() && this != GetProject()->GetDataRootNode() && GetParent())
        parentId = GetParent()->GetId();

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
bool pxDocument::RecogniseAttribute(const wxVariant& attribute)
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
#if 0
    else if (name == wxT("is-transient"))
    {
        SetTransient(attribute.GetLong() != 0);
        return true;
    }
#endif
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
    else if (name == wxT("status-icon-name") && !attribute.GetString().IsEmpty())
    {
        SetStatusIconName(attribute.GetString()) ;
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
bool pxDocument::IsDescendant(pxDocument* doc) const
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
const pxDocument* pxDocument::GetViewableDocument() const
{
    if (IsViewable())
        return this;
    if (!GetParent())
        return NULL;
    return GetParent()->GetViewableDocument();
}

pxDocument* pxDocument::GetViewableDocument()
{
    if (IsViewable())
        return this;
    if (!GetParent())
        return NULL;
    return GetParent()->GetViewableDocument();
}

// Creates in a default way a suitable view object.
pxView* pxDocument::CreateViewObject() const
{
    pxView* view = NULL;
    pxDocumentTemplate* docTempl = GetTemplate();
    wxASSERT( docTempl != NULL );

    if (docTempl)
    {
        view = docTempl->CreateView();
    }

    return view;
}

/// Update the tree icon and title.
void pxDocument::UpdateTreeItem()
{
    pxGetProjectManager().GetNavigator()->UpdateDocumentLabel(this);

    // TODO: abstract. Possibly put in pxNavigator.
    if (GetListItem() > -1)
    {
        wxListItem info;
        info.m_text = GetName();
        info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE;
        info.m_itemId = GetListItem();
        info.m_col = 0;
        info.m_image = pxGetProjectManager().GetListCtrl()->GetNamedImageList().FindIconIndex(GetIconName());
        info.m_data = (long) 0;
        
        pxGetProjectManager().GetListCtrl()->SetItem(info);
    }
}

/// Returns true if this document can be cut.
bool pxDocument::CanCut()
{
    // TODO: put these tests in the appropriate classes.
    if (this->GetClassInfo() == CLASSINFO(pxRootDocument) ||
        this->GetClassInfo() == CLASSINFO(pxProjectRootNode) ||
        (GetProject() && GetProject()->IsReadOnly()) ||
#if 1 // ndef __WXDEBUG__ // Why did I switch this off??? It's important.
        this->GetLocked() ||
#endif
        (GetProject() && GetProject()->GetProjectStorage()->IsSingleFileBasedStorage()))
        return false;
    else
        return true;
}

/// Returns true if this document can be deleted.
bool pxDocument::CanDelete()
{
    return CanCut();
}

/// Returns true if this document can be copy.
bool pxDocument::CanCopy()
{
    // TODO: put these tests in the appropriate classes.
    if (this->GetClassInfo() == CLASSINFO(pxRootDocument) ||
        this->GetClassInfo() == CLASSINFO(pxProjectRootNode) ||
        this->GetLocked() ||
        (GetProject() && GetProject()->GetProjectStorage()->IsSingleFileBasedStorage()))
        return false;
    else
        return true;
}

/// Returns true if this document can be pasted
/// as a child of parent, and in front of insertAt (or appended to the
/// end of parent's children if insertAt is NULL).
bool pxDocument::CanPaste(pxDocument* parent, pxDocument* insertAt)
{
    // Cannot paste a document as sibling or child of
    // a document that is its child.
    if (!parent)
        return false;

    if (parent->IsDescendant(this))
        return false;

    if (insertAt && (insertAt->GetClassInfo() == CLASSINFO(pxRootDocument) || insertAt->GetClassInfo() == CLASSINFO(pxProjectRootNode)))
        return false;

    if (parent->GetClassInfo() == CLASSINFO(pxRootDocument) || !parent->GetProject())
        return false;

    if (GetProject() && GetProject()->GetProjectStorage()->IsSingleFileBasedStorage())
        return false;
    
    if (GetProject() && GetProject()->IsReadOnly())
        return false;

    return true;
}

/// Returns true if the cut operation succeeded.
bool pxDocument::Cut()
{
    // If dragging, we want to reuse the existing object.
    // This is safe because it's in the same project and we
    // can reuse the object ids, etc.
    if (pxGetProjectManager().GetPasteInDrag())
    {
        if (GetProject())
            GetProject()->SetIndexModified(true);

        pxGetProjectManager().ClearClipboard();
        pxGetProjectManager().SetClipboard(this);

        return Detach(pxDETACH_KEEP_DATA);
    }
    else
    {
        if (!Copy())
            return false;
        return Delete();
    }
}

/// Returns true if the deletion operation succeeded.
bool pxDocument::Delete()
{
    if (pxGetProjectManager().GetProjectStructureUndo() && GetProject() && GetProject()->GetCommandProcessor() && !pxProjectCommand::SuppressingUndo())
    {
        GetProject()->GetCommandProcessor()->Submit(
            new pxProjectCommand(_("Delete Document"), new pxProjectCommandState(pxProjectCommandState::DeleteFileState, GetProject(), this)));
        return true;
    }
    else
    {
        if (GetProject())
            GetProject()->SetIndexModified(true);

        DeleteDocument(pxDELETE_DOC_FORCE|pxDELETE_DOC_REMOVE_FILE);
    }

    return true;
}

/// Returns true if the copy operation succeeded.
bool pxDocument::Copy()
{
    pxGetProjectManager().ClearClipboard();
    pxDocument* newDoc = this->DeepCloneToMemory(GetProject());
    if (newDoc)
    {
        // Doesn't actually have any project allegiance at this point.
        pxSetProjectPointers(newDoc, NULL);
        pxGetProjectManager().SetClipboard(newDoc);
        return true;
    }

    return false;
}

/// Returns true if the paste operation succeeded.
bool pxDocument::Paste(pxDocument* parent, pxDocument* insertAt)
{
    if (pxGetProjectManager().GetProjectStructureUndo() && parent->GetProject() && !pxProjectCommand::SuppressingUndo())
    {
        GetProject()->GetCommandProcessor()->Submit(
            new pxProjectCommand(_("Paste Document"), new pxProjectCommandState(pxProjectCommandState::InsertFileState, GetProject(), this, parent, insertAt)));
        pxGetProjectManager().ShowDocument(this, true);
    }
    else
    {
        if (parent->GetProject())
            parent->GetProject()->SetAllModified(true);

        Attach(parent, insertAt, parent->GetProject());
        pxGetProjectManager().GetNavigator()->EnsureDocumentVisible(this);
    }

    return true;
}

/// Clone the whole hierarchy
pxDocument* pxDocument::DeepClone(pxProject* project)
{
    pxDocument* newDoc = Clone(project);
    if (!newDoc)
        return NULL;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        pxDocument* childDoc = (pxDocument*) node->GetData();
        pxDocument* newChildDoc = childDoc->DeepClone(project);
        if (!newChildDoc)
            return NULL;

        newChildDoc->Link(newDoc);

        node = node->GetNext();
    }
    return newDoc;
}

/// Clone the whole hierarchy
pxDocument* pxDocument::DeepCloneToMemory(pxProject* project)
{
    pxDocument* newDoc = CloneToMemory(project);
    if (!newDoc)
        return NULL;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        pxDocument* childDoc = (pxDocument*) node->GetData();
        pxDocument* newChildDoc = childDoc->DeepCloneToMemory(project);
        if (!newChildDoc)
            return NULL;

        newChildDoc->Link(newDoc);

        node = node->GetNext();
    }
    return newDoc;
}

bool pxDocument::SaveToMemoryRecursive(pxProject* project)
{
    if (!SaveToMemory(project))
        return false;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        pxDocument* childDoc = (pxDocument*) node->GetData();
        if (!childDoc->SaveToMemoryRecursive(project))
            return false;

        node = node->GetNext();
    }

    return true;
}

bool pxDocument::RestoreFromMemoryRecursive(pxProject* project)
{
    if (!RestoreFromMemory(project))
        return false;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        pxDocument* childDoc = (pxDocument*) node->GetData();
        if (!childDoc->RestoreFromMemoryRecursive(project))
            return false;

        node = node->GetNext();
    }

    return true;
}

void pxDocument::SetUseFileNameAsTitle(bool filenameAsTitle)
{ 
    pxDocumentTemplate* docTempl = GetTemplate();

    if (docTempl)
    {
        docTempl->SetUseFileNameAsTitle(filenameAsTitle);
    }
}

bool pxDocument::GetUseFileNameAsTitle() const
{ 
    pxDocumentTemplate* docTempl = GetTemplate();

    if (docTempl)
    {
        return docTempl->GetUseFileNameAsTitle();
    }
    else
        return false;
}

void pxDocument::InternalSetModified(bool mod)
{
    m_modified = mod;

    // We can tell if project content has been modified, but we can't
    // tell if overall the project content has been unmodified (nothing to save).
    if (mod && GetProject())
        GetProject()->SetContentModified(true);
    
    if (GetView())
        GetView()->RefreshTitle();
}

void pxDocument::InternalSetFilename(const wxString& filename)
{
    m_filename = filename;

    if (GetUseFileNameAsTitle() && !m_filename.IsEmpty())
        SetName(wxFileNameFromPath(m_filename), true);
}

void pxDocument::InternalSetName(const wxString& name, bool force)
{
    if (!force && GetUseFileNameAsTitle() && !m_filename.IsEmpty())
        m_name = wxFileNameFromPath(m_filename);
    else
        m_name = name;
    // Delete bad characters: for now, the most common one, ASCII 29
    wxString s;
    s << (wxChar) 29;
    m_name.Replace(s, wxEmptyString);
}

// Change the name making sure we update the navigator even if we have no view
void pxDocument::ChangeName(const wxString& name, bool force)
{
    OnChangeTitle(name);
#if 0
    if (GetView())
        GetView()->OnChangeTitle(name);
    else
    {
        SetName(name, force);
        pxGetProjectManager().GetNavigator()->UpdateDocumentLabel(this);
    }
#endif
}

/// Try to copy the original file to the current file,
/// during a paste operation.
bool pxDocument::CopyOriginalFile()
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

/// Help that calls pxProjectManager::GetHTMLIconName
wxString pxDocument::GetHTMLIconName(const wxString& id) const
{
    return pxGetProjectManager().GetHTMLIconName(id);
}

// Returns if we need to prompt if modified (taking into account template setting)
bool pxDocument::MustPromptToSave() const
{
    bool prompt = false;
    if (ShouldSave())
    {
        int promptCap = GetPromptToSaveCapability();
        if (promptCap == pxALWAYS_PROMPT_TO_SAVE)
            prompt = true;
        else if (promptCap == pxNEVER_PROMPT_TO_SAVE)
            prompt = false;
        else if (promptCap == pxDEFAULT_PROMPT_TO_SAVE)
        {
            pxDocumentTemplate* docTempl = GetTemplate();
            if (!docTempl || docTempl->GetPromptToSave())
                prompt = true;
        }
    }
    return prompt;
}

// Save document to file, if necessary.
bool pxDocument::Save(int flags)
{
    if (IsModified() && GetProject())
    {
        if (GetProject()->IsReadOnly())
            return true;

        // Ensure that objects that don't know which project they belong to
        // can access the project being saved.
        pxActiveProject activeProject(GetProject());

        // This should be done whether or not ShouldSave returns true,
        // so any data can be saved to the index storage (some documents
        // only store data in the index).

        if (ShouldSave())
        {
            pxDocumentTemplate* docTempl = GetTemplate();
            bool prompt = false;
            int promptCap = GetPromptToSaveCapability();
            if ((flags & pxSAVE_QUIET) || (flags & pxSAVE_FORCE))
                prompt = false;
            else if (promptCap == pxALWAYS_PROMPT_TO_SAVE)
                prompt = true;
            else if (promptCap == pxDEFAULT_PROMPT_TO_SAVE)
            {
                if (!docTempl || docTempl->GetPromptToSave())
                    prompt = true;
            }

            if (prompt)
            {
                wxWindow* parent = pxGetProjectManager().GetMainFrame();
                if (GetView() && GetView()->GetWindow())
                    parent = wxGetTopLevelParent(GetView()->GetWindow());

                pxSaveDocumentDialog dialog(GetName(), parent);
                int ans = dialog.ShowModal();

                if (dialog.AvoidPromptingForThisClass() && ans != wxID_CANCEL)
                {
                    if (docTempl)
                    {
                        docTempl->SetPromptToSave(false);
                    }
                }

                if (ans == wxID_CANCEL)
                {
                    return false;
                }
                else if (ans == wxID_NO)
                {
                    SetModified(false);
                    return true;
                }
                else if (ans == wxID_SAVEAS) // Means save later
                {
                    // TODO: check this doesn't cause problems when closing
                    // project. In fact, pass force arg to Save() so we can force it.
                    if (GetView())
                        GetView()->TransferDataToDocument(this);

                    return true;
                }
                else if (ans == wxID_OK)
                {
                    // Do the save
                }
            }

            BeforeSave();

            if (GetView() && (flags & pxSAVE_NO_UPDATE_FROM_VIEW) == 0)
                GetView()->TransferDataToDocument(this);

            bool success = GetProject()->GetProjectStorage()->SaveDocument(& pxGetProjectManager(), GetProject(), this, flags);

            // See if this makes content no longer modified, which means we should
            // change the title accordingly.
            if (success && (flags & pxSAVE_INDIVIDUAL))
                GetProject()->CheckResetContentModified();

            AfterSave();

            GetProject()->NotifyFileWritten();

            return success;
        }
        else
        {
            SetModified(false);
            return true;
        }
    }
    else
        return true;
}

// Load document from file, if necessary.
bool pxDocument::Load()
{
    // If we are trying to load when the document is modified, this is probably
    // a mistake that will lose data.
    wxASSERT(!IsModified());
    bool success = true;

    if (GetProject())
    {
        if (ShouldSave())
        {
            BeforeLoad();

            success = GetProject()->GetProjectStorage()->ReadDocument(& pxGetProjectManager(), GetProject(), this);

            AfterLoad();
        }
    }
    return success;
}

// If it returns false, the document could not
// be reset and the document cannot be loaded.
// By default, the document is saved quietly.
bool pxDocument::HandleLoadFailure()
{
    return Save(pxSAVE_QUIET|pxSAVE_INDIVIDUAL);
}

// Return one of pxALWAYS_PROMPT_TO_SAVE, pxNEVER_PROMPT_TO_SAVE, pxDEFAULT_PROMPT_TO_SAVE.
// Calls the template function by default, to allow specification for a class of documents.
int pxDocument::GetPromptToSaveCapability() const
{
    pxDocumentTemplate* docTempl = GetTemplate();
    if (docTempl)
        return docTempl->GetPromptToSaveCapability((pxDocument*) this);
    else if (ShouldSave())
        return pxDEFAULT_PROMPT_TO_SAVE;
    else
        return pxNEVER_PROMPT_TO_SAVE;
}

// Allocate new id for data objects owned by the document
long pxDocument::AllocateNewDataId()
{
    SetModified(true);
    m_currentDataId ++;
    return m_currentDataId;
}

// Is this document transient? A transient document
// should not be displayed in a view tab.
bool pxDocument::IsTransient() const
{
    if (GetTemplate())
        return GetTemplate()->IsTransient();
    else
        return false;
}

// Should this have its own tab?
bool pxDocument::HasUniqueTab() const
{
    if (GetTemplate())
        return GetTemplate()->HasUniqueTab();
    else
        return true;
}

// Called by the document if the thumbnail is likely to need 
// refreshing; causes CreateThumbnail to be called.
bool pxDocument::DirtyThumbnail()
{
    // TODO: call storage handler
    return true;
}

// Save thumbnail
bool pxDocument::SaveThumbnail(const pxThumbnailBundle& bundle)
{
    if (GetProject() && GetProject()->GetProjectStorage() && GetProject()->GetProjectStorage()->SupportsThumbnails(& pxGetProjectManager(), GetProject()))
        return GetProject()->GetProjectStorage()->StoreThumbnailBundle(& pxGetProjectManager(), GetProject(), this, bundle, 0);
    else
        return false;
}

// Get thumbnail, if any
bool pxDocument::GetThumbnail(pxThumbnailBundle& bundle)
{
    if (GetProject() && GetProject()->GetProjectStorage() && GetProject()->GetProjectStorage()->SupportsThumbnails(& pxGetProjectManager(), GetProject()))
        return GetProject()->GetProjectStorage()->GetThumbnailBundle(& pxGetProjectManager(), GetProject(), this, bundle, 0);
    else
        return false;
}

// Called by a child to update the parent thumbnails etc.
void pxDocument::RefreshParentDisplay(bool full)
{
    if (GetParent() && GetParent()->GetView())
        GetParent()->GetView()->UpdateDisplay(full);
}

// Recursive save
bool pxDocument::SaveRecursively(int flags)
{
    if (ShouldSave())
        Save(flags);

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        pxDocument* childDoc = (pxDocument*) node->GetData();
        childDoc->SaveRecursively(flags);

        node = node->GetNext();
    }

    return true;
}

// Does this document match the given tags? If the document is multi-page, it
// should return true if any sub-pages match.
bool pxDocument::MatchesTags(const wxArrayString& tags, int exportFlags)
{
    if (!SupportsTags())
        return true;
    bool unload = !IsLoaded();
    if (unload)
        Load();
    bool matches = pxMatchTags(GetActiveTags(), tags, exportFlags);

    // Only unload if we're not going to do something when this matches.
    if (unload && !matches)
        Unload();
    return matches;
}

void pxDocument::SetModified(bool mod) 
{ 
    if (!mod)
        m_timeLastModified = 0;
    else
        m_timeLastModified = wxGetLocalTime();

    if (m_modified != mod)
        InternalSetModified(mod);

    if (GetView())
        GetView()->OnModify(mod);
}

// Called by e.g. the title edit control when editing is done.
// This function changes the title in the document, view, and tree control.
bool pxDocument::OnChangeTitle(const wxString& title)
{
    wxCommandProcessor* proc = GetCommandProcessor();

    if (proc)
    {
        pxTitleChangeCommand* cmd = new pxTitleChangeCommand(_("Title"), title, this);
        proc->Submit(cmd);
        return true;
    }
    else
        return DoChangeTitle(title);
}

bool pxDocument::DoChangeTitle(const wxString& title)
{
    if (GetName() == title)
    {
        return true;
    }

    wxString title1 = pxGetProjectManager().FilterEditedTitle(title);

    if (GetUseFileNameAsTitle() && GetView())
    {
        GetProject()->GetProjectStorage()->RenameOnTitleChange(GetView(), title1);
    }

    SetName(title1, true);
    GetProject()->SetAllModified(true);

    UpdateDocumentLabels();

    if (GetView())
    {
        GetView()->RefreshHeader();
        GetView()->RefreshTitle();
    }
    else
    {
        // If there's no view, refresh the current selection instead so the frame title gets updated
        // if e.g. the project was modified.
        pxDocument* selDoc = pxGetProjectManager().GetSelectedDocument();
        if (selDoc && selDoc->GetView())
            selDoc->GetView()->RefreshTitle();
    }

    return true;
}

// Update navigator and search list labels for a name change
void pxDocument::UpdateDocumentLabels()
{
    pxGetProjectManager().GetNavigator()->UpdateDocumentLabel(this);

    if (GetListItem() > -1)
    {
        wxListItem info;
        info.m_text = GetEffectiveName();
        info.m_mask = wxLIST_MASK_TEXT | wxLIST_MASK_IMAGE;
        info.m_itemId = GetListItem();
        info.m_col = 0;
        info.m_image = pxGetProjectManager().GetListCtrl()->GetNamedImageList().FindIconIndex(GetIconName());
        info.m_data = (long) 0;

        pxGetProjectManager().GetListCtrl()->SetItem(info);
    }
}

/*
 * pxView represents a particular tool, such as Notes or Characters.
 * It manages the organisation of and navigation through the documents
 * associated with this tool.
 */

IMPLEMENT_CLASS(pxView, wxEvtHandler)

BEGIN_EVENT_TABLE(pxView, wxEvtHandler)
    EVT_MENU(pxID_TAG_MENU, pxView::OnShowTagMenu)
    EVT_UPDATE_UI(pxID_TAG_MENU, pxView::OnUpdateShowTagMenu)
    EVT_MENU_RANGE(pxID_TAG_FIRST, pxID_TAG_LAST, pxView::OnTagMenuCommand)
    EVT_MENU(pxID_TAG_CLEAR, pxView::OnTagClear)
    EVT_MENU(pxID_TAG_EDIT, pxView::OnTagEdit)
END_EVENT_TABLE()

wxList pxView::sm_views;

pxView::pxView(const wxString& name)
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

pxView::~pxView()
{
    sm_views.DeleteObject(this);
}

// Deactivate the view
bool pxView::Deactivate(int flags)
{
    if (GetDocument() && GetDocument()->IsModified())
    {
        int saveFlags = pxSAVE_NORMAL|pxSAVE_INDIVIDUAL;
        if (flags & pxDEACTIVATE_FORCE)
            saveFlags |= pxSAVE_FORCE;

        if (GetDocument()->ShouldSave() && !GetDocument()->Save(saveFlags))
            return false;
        GetDocument()->SetModified(false);
    }

    if (GetWindow() && (flags & pxDEACTIVATE_HIDE_WINDOWS))
        GetWindow()->Show(false);

    return true;
}

wxFrame* pxView::GetFrame() const
{
    return m_undockedFrame ? (wxFrame*) m_undockedFrame : (wxFrame*) pxGetProjectManager().GetMainFrame();
}

void pxView::RefreshTitle()
{
    if (!GetDocument() || !GetContainerWindow())
        return;

    if (!GetDocked())
    {
        if (pxGetProjectManager().GetAutoSetFrameTitle())
            GetUndockedFrame()->SetTitle(pxGetProjectManager().GetFrameTitle(GetDocument()));
    }
    else
    {
        pxContainerWindow* container = GetContainerWindow();
        pxMultiDocumentContainerWindow* multiContainer = container->FindMultiDocContainer();
        // Change the title if the document tab is active, even if it's not the current
        // selection in the project tree.
        // GetCurrentContainer will return the active tab's container
        if (multiContainer && multiContainer->GetCurrentContainer() == container)
        {
            wxFrame* frame = container->FindFrame();
            // Don't test for IsShown() as this won't work on Mac (container not shown until after selection event sent)
            if (pxGetProjectManager().GetAutoSetFrameTitle() /* && container->IsShown() */)
            {
                wxString name = GetDocument()->GetName();
                wxString title = pxGetProjectManager().GetFrameTitle(GetDocument());
                //wxLogInfo(wxT("pxView::RefreshTitle(1): name=%s, title=%s"), name.c_str(), title.c_str());
                frame->SetTitle(title);
            }
        }

        if (multiContainer && multiContainer->GetMultipleDocumentMode())
        {
#if !pxUSE_AUI_TABS
            int id = multiContainer->GetContainerWindowIndex(container);
            if (id > -1)
                multiContainer->GetNavigationBar()->OnChangeDocumentTitle(id);
#else
            wxString name = GetDocument()->GetName();
            //wxLogInfo(wxT("pxView::RefreshTitle(2): name=%s"), name.c_str());
            multiContainer->OnChangeDocumentTitle(GetDocument());
#endif
        }
    }
}

// Set the header text possibly in a view-specific way
void pxView::SetHeaderText(pxHeaderWindow* window)
{
    if (GetDocument())
        window->SetText(GetDocument()->GetEffectiveName());
}

// Shows the tag menu
bool pxView::ShowTagMenu()
{
    // Show menu
    if (GetDocument())
    {
        pxProject* project = GetDocument()->GetProject();
        if (project)
        {
            project->GetTagManager().Sort();
            wxMenu* menu = new wxMenu;
            menu->Append(pxID_TAG_CLEAR, _("&Remove All Tags"));
            menu->Append(pxID_TAG_EDIT, _("&Edit Tags"));
            if (project->GetTagManager().GetTagTypes().GetCount() > 0)
                menu->AppendSeparator();
            size_t i;
            for (i = 0; i < project->GetTagManager().GetTagTypes().GetCount(); i++)
            {
                wxString tag = project->GetTagManager().GetTagTypes()[i].GetName();
                menu->Append(pxID_TAG_FIRST + i, tag);
            }
            
            GetWindow()->PopupMenu(menu);
            
            delete menu;

            return true;
        }
    }
    return false;
}

/// Called when tags are set, e.g. from tag edit dialog
bool pxView::DisplayTags(bool refresh)
{
    pxDocument* doc = GetDocument();
    if (doc && doc->SupportsTags() && pxGetProjectManager().SupportsTags(doc->GetProject()))
    {
        wxTagColourArray colours;
        wxArrayString tags;
        if (doc->IsTagSupplierActive())
        {
            tags = doc->GetActiveTags();
            doc->GetProject()->GetTagManager().FindColours(tags, colours);
        }
        
        pxHeaderWindow* headerWindow = GetHeaderWindow();
        if (headerWindow)
        {
            if (!headerWindow->IsShown())
                headerWindow->Show(true);
            if (!headerWindow->GetTagStrip()->IsShown())
                headerWindow->GetTagStrip()->Show(true);
            headerWindow->RefreshTags(tags, colours, refresh);
        }
    }

    return true;
}

void pxView::OnTagMenuCommand(wxCommandEvent& event)
{
    if (event.GetId() >= pxID_TAG_FIRST && event.GetId() <= pxID_TAG_LAST && GetHeaderWindow() && GetHeaderWindow()->GetTagStrip())
    {
        if (GetDocument())
        {
            if (!GetDocument()->IsTagSupplierActive())
                return;
            
            pxProject* project = GetDocument()->GetProject();
            if (project)
            {
                wxString tag = project->GetTagManager().GetTagTypes()[event.GetId() - pxID_TAG_FIRST].GetName();
                if (GetHeaderWindow()->GetTagStrip()->GetTags().Index(tag) == wxNOT_FOUND)
                    OnAddTag(tag);
                else
                    OnRemoveTag(tag);
            }
        }
    }
}

void pxView::OnTagClear(wxCommandEvent& event)
{
    if (GetDocument())
    {
        if (!GetContainerWindow()->GetView()->GetDocument()->IsTagSupplierActive())
            return;
        OnClearTags();
    }   
}

void pxView::OnTagEdit(wxCommandEvent& event)
{
    if (GetDocument())
    {
        if (!GetDocument()->IsTagSupplierActive())
            return;

        wxTagManager* tagManager = pxGetProjectManager().GetTagManager(GetDocument()->GetProject());
        if (tagManager)
        {
            wxArrayString oldTags = GetDocument()->GetActiveTags();
            wxTagEditorDialog dialog(GetDocument()->GetActiveTags(), tagManager, wxGetTopLevelParent(GetWindow()));
            int ans = dialog.ShowModal();
            if (dialog.GetTagTypesModified())
                GetDocument()->GetProject()->SetIndexModified(true, true);
            if (ans == wxID_OK)
            {
                if ((oldTags != dialog.GetTags()) || dialog.GetTagTypesModified())
                {
                    GetDocument()->SetActiveTags(dialog.GetTags());
                    GetDocument()->SetModified(true);
                    DisplayTags(true);
                }
            }
        }
    }
}

void pxView::OnShowTagMenu(wxCommandEvent& event)
{
    ShowTagMenu();
}

void pxView::OnUpdateShowTagMenu(wxUpdateUIEvent& event)
{
    pxDocument* doc = GetDocument();
    event.Enable(doc != NULL && doc->SupportsTags());
}

/// Called when a tag is added, e.g. from tag strip
bool pxView::OnAddTag(const wxString& tag)
{
    pxDocument* doc = GetDocument();
    if (doc && doc->IsTagSupplierActive())
    {
        wxArrayString tags = doc->GetActiveTags();
        if (tags.Index(tag) == wxNOT_FOUND)
        {
            tags.Add(tag);
            tags.Sort();
            doc->SetActiveTags(tags);

            DisplayTags(true);
        }
    }

    return true;
}

/// Called when a tag is added, e.g. from tag strip
bool pxView::OnRemoveTag(const wxString& tag)
{
    pxDocument* doc = GetDocument();
    if (doc && doc->IsTagSupplierActive())
    {
        wxArrayString tags = doc->GetActiveTags();
        if (tags.Index(tag) != wxNOT_FOUND)
        {
            tags.Remove(tag);
            tags.Sort();
            doc->SetActiveTags(tags);

            DisplayTags(true);
        }
    }

    return true;
}

/// Called when tags are set, e.g. from tag edit dialog
bool pxView::OnSetTags(const wxArrayString& tags)
{
    pxDocument* doc = GetDocument();
    if (doc && doc->IsTagSupplierActive())
    {
        wxArrayString tags2(tags);
        tags2.Sort();

        doc->SetActiveTags(tags2);
        
        wxTagColourArray colours;
        doc->GetProject()->GetTagManager().FindColours(doc->GetActiveTags(), colours);
        
        DisplayTags(true);
    }

    return true;
}

/// Called when tags are cleared
bool pxView::OnClearTags()
{
    pxDocument* doc = GetDocument();
    if (doc && doc->IsTagSupplierActive())
    {
        doc->SetActiveTags(wxArrayString());
        
        DisplayTags(true);
    }
    return true;
}

// Gets the header window
pxHeaderWindow* pxView::GetHeaderWindow()
{
    pxViewContainerWindow* containerWindow = wxDynamicCast(GetWindow(), pxViewContainerWindow);
    if (containerWindow)
        return containerWindow->GetHeaderWindow();
    else
        return NULL;
}

//// Called when the header needs refreshing, e.g. if the title changed.
void pxView::RefreshHeader()
{
    if (GetWindow() && GetWindow()->IsKindOf(CLASSINFO(pxViewContainerWindow)) && GetDocument())
    {
        pxViewContainerWindow* containerWindow = wxDynamicCast(GetWindow(), pxViewContainerWindow);
        if (containerWindow && containerWindow->GetHeaderWindow() && containerWindow->GetHeaderWindow()->IsShown())
        {
            SetHeaderText(containerWindow->GetHeaderWindow());
            containerWindow->GetHeaderWindow()->Refresh();
        }
    }
}

//// Called when the view's appearance has been changed and needs refreshing
void pxView::RefreshAppearance()
{
    RefreshHeader();
    if (GetWindow())
        GetWindow()->Refresh();
}

void pxView::EditTitle()
{
    if (GetWindow() && GetWindow()->IsKindOf(CLASSINFO(pxViewContainerWindow)))
    {
        pxViewContainerWindow* containerWindow = (pxViewContainerWindow*) GetWindow();
        if (containerWindow->GetHeaderWindow() && containerWindow->GetHeaderWindow()->IsShown() && !GetDocument()->GetLocked())
        {
            containerWindow->GetHeaderWindow()->ShowEditCtrl();
        }
    }
}

void pxView::EndEditTitle()
{
    if (GetWindow() && GetWindow()->IsKindOf(CLASSINFO(pxViewContainerWindow)))
    {
        pxViewContainerWindow* containerWindow = (pxViewContainerWindow*) GetWindow();
        if (containerWindow->GetHeaderWindow() && containerWindow->GetHeaderWindow()->IsShown() && !GetDocument()->GetLocked())
        {            
            containerWindow->GetHeaderWindow()->HideEditCtrl();
        }
    }
}

// Show or hide the windows
bool pxView::ShowWindows(bool show)
{
    if (GetWindow())
        GetWindow()->Show(show);

    return true;
}

// Dock or undock the view
bool pxView::Dock()
{
    if (!GetDocked() && GetDocument())
        pxGetProjectManager().Dock(GetDocument());

    return true;
}

bool pxView::Undock()
{
    if (GetDocked() && GetDocument())
        pxGetProjectManager().Undock(GetDocument());

    return true;
}

pxMultiDocumentContainerWindow* pxView::GetMultiDocumentContainerWindow()
{
    pxContainerWindow* container = GetContainerWindow();
    if (container)
    {
        wxFrame* frame = container->FindFrame();
        if (frame)
            return pxGetProjectManager().GetMultiDocumentContainerWindowForFrame(frame);
    }
    return NULL;
}

// Get the pxContainerTabWindow
pxContainerTabWindow* pxView::GetContainerTabWindow() const
{
    wxWindow* container = GetContainerWindow();
    while (container)
    {
        pxContainerTabWindow* tabWindow = wxDynamicCast(container, pxContainerTabWindow);
        if (tabWindow)
            return tabWindow;

        container = container->GetParent();
    }
    return NULL;
}

// Is the tab sticky?
bool pxView::IsSticky() const
{
    pxContainerTabWindow* tabWindow = GetContainerTabWindow();
    if (tabWindow)
        return tabWindow->GetSticky();
    else
        return false;
}

/// Set the tab as sticky
void pxView::SetSticky(bool b)
{
    pxContainerTabWindow* tabWindow = GetContainerTabWindow();
    if (tabWindow)
        tabWindow->SetSticky(true);
}

IMPLEMENT_CLASS(pxCustomObject, wxObject)

bool pxCustomObject::Load(const pxStorageContext& context)
{
    if (context.GetProject() && context.GetProject()->GetProjectStorage())
        return context.GetProject()->GetProjectStorage()->LoadCustomObject(context.GetProject(), this, context);
    else
        return false;
}

bool pxCustomObject::Save(const pxStorageContext& context)
{
    if (context.GetProject() && context.GetProject()->GetProjectStorage())
        return context.GetProject()->GetProjectStorage()->SaveCustomObject(context.GetProject(), this, context);
    else
        return false;
}

bool pxCustomObject::Delete(const pxStorageContext& context)
{
    if (context.GetProject() && context.GetProject()->GetProjectStorage())
        return context.GetProject()->GetProjectStorage()->DeleteCustomObject(context.GetProject(), this, context);
    else
        return false;
}

bool pxCustomObject::Exists(const pxStorageContext& context)
{
    if (context.GetProject() && context.GetProject()->GetProjectStorage())
        return context.GetProject()->GetProjectStorage()->CustomObjectExists(context.GetProject(), this, context);
    else
        return false;
}

// Get the children of a document
bool pxCustomObject::GetChildren(pxDocument* doc, wxArrayString& ids)
{
    if (doc->GetProject())
        return doc->GetProject()->GetProjectStorage()->GetChildren(doc->GetProject(), doc, ids);
    else
        return false;
}

pxDocumentLoader::pxDocumentLoader(pxDocument* doc, bool persist)
{
    m_doc = doc;
    m_persist = persist;
    m_wasLoaded = doc ? doc->IsLoaded() : false;
    if (!m_wasLoaded && m_doc)
        m_doc->Load();
}

bool pxDocumentLoader::ShouldUnload() const
{
    return (!m_wasLoaded && m_doc && m_doc->IsLoaded() && !m_doc->GetView() && !pxGetProjectManager().GetKeepDocumentsInMemory() && !m_persist);
}

pxDocumentLoader::~pxDocumentLoader()
{
    if (ShouldUnload())
        m_doc->Unload();
}

pxKeepDocumentsInMemory::pxKeepDocumentsInMemory(bool unloadAfter)
{
    if (sm_usageCount == 0)
    {
        // Ignore the argument after the first usage
        sm_unloadAfter = unloadAfter;
        sm_oldKeepSetting = pxGetProjectManager().GetKeepDocumentsInMemory();
        pxGetProjectManager().SetKeepDocumentsInMemory(true);
    }
    sm_usageCount ++;
}

pxKeepDocumentsInMemory::~pxKeepDocumentsInMemory()
{
    sm_usageCount --;
    if (sm_usageCount == 0)
    {
        if (!sm_oldKeepSetting && sm_unloadAfter)
        {
            UnloadAll();
        }

        pxGetProjectManager().SetKeepDocumentsInMemory(sm_oldKeepSetting);
    }
}

void pxKeepDocumentsInMemory::UnloadAll()
{
    wxObjectList::compatibility_iterator node = pxGetProjectManager().GetProjects().GetFirst();
    while (node)
    {
        pxProject* project = (pxProject*) node->GetData();

        UnloadAll(project->GetProjectRootNode());

        node = node->GetNext();
    }
}

void pxKeepDocumentsInMemory::UnloadAll(pxDocument* doc)
{
    if (doc && doc->IsLoaded() && !doc->IsModified() && !doc->GetView())
    {
        doc->Unload();
    }

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        pxDocument* child = (pxDocument*) node->GetData();

        UnloadAll(child);

        node = node->GetNext();
    }
}

bool pxKeepDocumentsInMemory::sm_oldKeepSetting = false;
int pxKeepDocumentsInMemory::sm_usageCount = 0;
bool pxKeepDocumentsInMemory::sm_unloadAfter = true;

pxTitleChangeCommand::pxTitleChangeCommand(const wxString& name, const wxString& title, pxDocument* doc):
    wxCommand(true, name), m_documentTitle(title), m_document(doc)
{
}

bool pxTitleChangeCommand::Do()
{
    wxString existingTitle = m_document->GetName();
    if (existingTitle != m_documentTitle)
    {
        m_document->DoChangeTitle(m_documentTitle);
        m_documentTitle = existingTitle;
        m_document->SetModified(true);
    }
    return true;
}

bool pxTitleChangeCommand::Undo()
{
    return Do();
}

int pxCompression::sm_usageCount = 0;
int pxCompression::sm_mode = pxCompression::Mode_DontCare;

pxCompression::pxCompression(int compressionMode)
{
    sm_usageCount ++;
    sm_mode = compressionMode;
}

pxCompression::~pxCompression()
{
    sm_usageCount --;
    if (sm_usageCount == 0)
        sm_mode = Mode_DontCare;
}
void pxDocumentLocation::Init()
{
    m_docId = -1;
    m_objectId = -1;
    m_position = -1;
}

void pxDocumentLocation::Copy(const pxDocumentLocation& location)
{
    m_docId = location.m_docId;
    m_objectId = location.m_objectId;
    m_address = location.m_address;
    m_position = location.m_position;
    m_bookmark = location.m_bookmark;
    m_name = location.m_name;
}

bool pxDocumentLocation::operator==(const pxDocumentLocation& location) const
{
    return (
        m_docId == location.m_docId &&
        m_objectId == location.m_objectId &&
        m_address == location.m_address &&
        m_position == location.m_position &&
        m_bookmark == location.m_bookmark &&
        m_name == location.m_name);
}
