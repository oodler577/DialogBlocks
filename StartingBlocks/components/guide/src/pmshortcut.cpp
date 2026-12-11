/////////////////////////////////////////////////////////////////////////////
// Name:        pmshortcut.cpp
// Purpose:     Program shortcut document
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-03
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "guide/pmpch.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#include "wx/wfstream.h"
#include "wx/datstrm.h"
#include "wx/txtstrm.h"
#include "wx/textfile.h"
#include "wx/variant.h"
#include "wx/dnd.h"
#include "wx/statline.h"
#include "wx/filename.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"

#include "guide/pmshortcut.h"

#ifdef __WXMSW__
#include <windows.h>
#include <wininet.h>
#include "wx/msw/winundef.h"
#include "wx/msw/private.h"
#include <shlobj.h>
#endif

/*
 * Drop target so we can drop files on the shortcut.
 */

class pmShortCutTarget: public wxFileDropTarget
{
public:
    pmShortCutTarget(pmShortcutPanel* owner) { m_pOwner = owner; }

    virtual bool OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames);

private:
    pmShortcutPanel *m_pOwner;
};

/*
 * pmShortcutDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pmShortcutDocument, pmDocument)

pmShortcutDocument::pmShortcutDocument(const wxString& name, const wxString& descr):
	pmDocument(name)
{
    m_text = descr;
    //m_location = wxEmptyString;
    SetIconName(wxT("shortcut"));
    SetTypeName(wxT("shortcut-document"));
}

pmShortcutDocument::~pmShortcutDocument()
{
}

// Clone the document
pmDocument* pmShortcutDocument::Clone()
{
    if (!IsLoaded())
        Load();

    pmShortcutDocument* doc = new pmShortcutDocument(GetName());
    doc->CopyObject(* this);

    doc->m_text = m_text;
    //doc->m_location = m_location;
    return doc;
}

// Init the document
bool pmShortcutDocument::CreateNewDocument()
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));
    
    wxString filename = wxEmptyString;
    wxString path = GetProject()->GetProjectFolder();
    wxString wildcard = _T("All files (*)|*") ;
    
    wxFileDialog dialog(wxTheApp->GetTopWindow(),
        _("Choose an existing file"),
        path, filename ,
        wildcard, wxFD_OPEN|wxFD_FILE_MUST_EXIST);
    
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString fullPath = dialog.GetPath();
        wxFileName f(fullPath);
        
        if (f.MakeRelativeTo(GetProject()->GetProjectFolder()))
            fullPath = f.GetFullPath();

        if (!CreateFromFile(fullPath))
            return false;
    }
    else
        return false;    
    
    return TRUE;
}

/// Create silently from given filename
bool pmShortcutDocument::CreateFromFile(const wxString& filename)
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));
    
    m_created = wxDateTime::Now(); // Set to current date

    SetFilename(filename);
    
    GetProject()->SetModified(TRUE);

    // No: we don't want to delete the file if we remove it from
    // the project (or delete the document)

    //GetProject()->AppendToAddList(GetFullPath());
    GetProject()->RemoveFromDeleteList(GetFullPath());
    
    SetModified(false);

#if 0
    if (!wxFileExists(GetFullPath()))
    {
        // Create empty file
        wbWriteText(GetFullPath(), wxEmptyString);
#if 0
        // Doesn't set permissions correctly
        wxFile file;
        file.Create(GetFullPath(), false, wxFile::write);
#endif
    }
#endif

    SetLoaded(TRUE);
    return TRUE;
}

// Remove the file from disk
bool pmShortcutDocument::RemoveFile()
{
#if 0 // TODO
    if (!GetFilename().IsEmpty())
        GetProject()->AppendToDeleteList(GetFullPath());
#endif
    return TRUE;
}

bool pmShortcutDocument::EnumerateAttributes(pmVariantArray& attributes)
{
    pmDocument::EnumerateAttributes(attributes);

    attributes.Add(wxVariant(GetText(), wxT("description")));

    return true;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool pmShortcutDocument::RecogniseAttribute(const wxVariant& attribute)
{
    wxString name(attribute.GetName());
    if (name == wxT("description"))
    {
        SetText(attribute.GetString());
        return true;
    }
    else
        return pmDocument::RecogniseAttribute(attribute);
}

// Save document to file, if necessary.
bool pmShortcutDocument::Save()
{
    if (GetView())
        GetView()->TransferDataToDocument(this);

    SetModified(false);

    return TRUE;
}

// Load document from file, if necessary.
bool pmShortcutDocument::Load()
{
    SetLoaded(true);
    return true;
}

long pmShortcutDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    wxString target(str);
    if (flags & pmSEARCH_CASE_INSENS)
        target.MakeLower();

    // First search the filename
    wxString urlText(m_filename);
    if (flags & pmSEARCH_CASE_INSENS)
        urlText.MakeLower();

    int ret = urlText.Find(target);
    if (ret != -1)
        return (long) ret;

    // Then search description
    if (!m_filename.IsEmpty() && !IsLoaded())
    {
        Load(); // New method: use filename instead of inline text
    }

    wxString toSearch(m_text); // Cheap operation (reference counting)

    if (flags & pmSEARCH_CASE_INSENS)
        toSearch.MakeLower();

    ret = toSearch.Find(target); // -1 or index in string

    if (!m_filename.IsEmpty())
    {
        m_text = wxEmptyString; // Only get rid of text if using new method (with filename)
        SetLoaded(FALSE);
    }

    return (long) ret;
}

bool pmShortcutDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    if (!m_filename.IsEmpty() && !IsLoaded())
        Load();

    GenerateHTMLHeading(stream);

    stream << wxT("<a href=\"") << m_filename << wxT("\" target=\"_new\">");
//    stream << wxT("<img src=\"url.gif\" border=0>");
    stream << m_filename << wxT("</a>\r\n");

    if (!m_text.IsEmpty())
    {
        stream << wxT("<BR>\r\n");
        pmOutputTextAsHTML(stream, m_text);
    }
    stream << wxT("<P>\r\n");

    if (!m_filename.IsEmpty() && !GetView())
    {
        SetLoaded(FALSE);
        m_text = wxEmptyString;
    }

    return TRUE;
}


/*
 * pmShortcutView represents a shortcut file note view
 */

IMPLEMENT_DYNAMIC_CLASS(pmShortcutView, pmView)

BEGIN_EVENT_TABLE(pmShortcutView, pmView)
END_EVENT_TABLE()

pmShortcutView::pmShortcutView():
  pmView(wxT("Shortcut"))
{
    m_shortcutPanel = NULL;
}

pmShortcutView::~pmShortcutView()
{
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pmShortcutView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pmContainerWindow*) NULL), wxT("Container window not found in Activate"));

    pmViewContainerWindow* containerWindow = (pmViewContainerWindow*) m_window;
    containerWindow->ShowHeader(GetDocument()->GetName());

//    m_toolBar->Show(wxGetApp().m_showDocToolBar);

    pmShortcutDocument* doc = (pmShortcutDocument*) GetDocument();

    doc->Load();

    m_shortcutPanel->Associate(doc);
    m_shortcutPanel->TransferDataToView(this);

    doc->SetModified(FALSE);

    m_window->Show(TRUE);
    // textCtrl->SetFocus();

    return TRUE ;
}

// Deactivate the view
bool pmShortcutView::Deactivate(bool hideWindows)
{
    pmShortcutDocument* doc = (pmShortcutDocument*) GetDocument();

    if (doc->IsModified())
    {
        doc->Save();
        doc->SetModified(FALSE);
    }

    m_shortcutPanel->Associate(NULL);

    if (hideWindows)
        m_window->Show(FALSE);

    return TRUE;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pmShortcutView::TransferDataToDocument(pmDocument* doc)
{
    return m_shortcutPanel->TransferDataToDocument(this);
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pmShortcutView::TransferDataToView(pmDocument* doc)
{
    return m_shortcutPanel->TransferDataToView(this);
}

// Create the necessary windows for this view
bool pmShortcutView::CreateWindows(pmContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), wxT("Window already exists for pmShortcutView"));

    pmViewContainerWindow* viewContainer = new pmViewContainerWindow(container, -1, wxPoint(0, 0),
        wxDefaultSize, wxTAB_TRAVERSAL|wxCLIP_CHILDREN);
    m_window = viewContainer;
    m_shortcutPanel = new pmShortcutPanel(m_window, -1, wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN);
    m_shortcutPanel->SetDropTarget(new pmShortCutTarget(m_shortcutPanel));
    m_shortcutPanel->GetLocationCtrl()->SetDropTarget(new pmShortCutTarget(m_shortcutPanel));
    m_shortcutPanel->GetDescriptionCtrl()->SetDropTarget(new pmShortCutTarget(m_shortcutPanel));

    viewContainer->SetContainerClientWindow(m_shortcutPanel);
    viewContainer->SetView(this);

    m_shortcutPanel->SetView(this);

    return TRUE;
}

// Destroy the windows for this view
bool pmShortcutView::DestroyWindows(pmContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();

    m_window = (wxWindow*) NULL;
    m_shortcutPanel = NULL;
    return TRUE;
}

// Set the focus to the main content window
bool pmShortcutView::SetFocus()
{
    // TODO
    // m_urlTextCtrl->SetFocus();
    return TRUE;
}

// Initialize the content-specific toolbar
void pmShortcutView::InitToolBar(wxBestToolBar* toolBar)
{
}

// Called when the view's appearance has been changed and needs refreshing
void pmShortcutView::RefreshAppearance()
{
    pmView::RefreshAppearance();
    wxTextCtrl* textCtrl = m_shortcutPanel->GetDescriptionCtrl();
    if (textCtrl)
        textCtrl->SetFont(pmGetProjectManager().GetStandardFont(pmFONT_MULTILINE_TEXT));
}

/*
 * pmShortcutDescriptionTextCtrl
 */

IMPLEMENT_CLASS(pmShortcutDescriptionTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pmShortcutDescriptionTextCtrl, wxTextCtrl)
    EVT_CHAR(pmShortcutDescriptionTextCtrl::OnChar)
    EVT_TEXT(wxID_ANY, pmShortcutDescriptionTextCtrl::OnTextUpdated)
END_EVENT_TABLE()

pmShortcutDescriptionTextCtrl::pmShortcutDescriptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style|wxTE_RICH)
{
    SetFont(pmGetProjectManager().GetStandardFont(pmFONT_MULTILINE_TEXT));
}

void pmShortcutDescriptionTextCtrl::OnChar(wxKeyEvent& event)
{
    pmViewContainerWindow* parent = (pmViewContainerWindow*) GetParent()->GetParent();
    parent->GetView()->GetDocument()->SetModified(TRUE);
    if (m_filename.IsEmpty()) // Old method: modifies project
        parent->GetView()->GetDocument()->GetProject()->SetModified(TRUE);

    event.Skip();
}

void pmShortcutDescriptionTextCtrl::OnTextUpdated(wxCommandEvent& event)
{
    if (GetId() == event.GetId())
    {
        pmViewContainerWindow* parent = (pmViewContainerWindow*) GetParent()->GetParent();
        if (parent->GetView() && parent->GetView()->GetDocument())
            parent->GetView()->GetDocument()->SetModified(TRUE);
    }
    event.Skip();
}

/*
 * pmShortcutTextCtrl
 */

IMPLEMENT_CLASS(pmShortcutTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pmShortcutTextCtrl, wxTextCtrl)
    EVT_CHAR(pmShortcutTextCtrl::OnChar)
    EVT_TEXT(wxID_ANY, pmShortcutTextCtrl::OnTextUpdated)
END_EVENT_TABLE()

pmShortcutTextCtrl::pmShortcutTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style|wxTE_RICH)
{
    SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
}

void pmShortcutTextCtrl::OnChar(wxKeyEvent& event)
{
    pmViewContainerWindow* parent = (pmViewContainerWindow*) GetParent()->GetParent();
    parent->GetView()->GetDocument()->SetModified(TRUE);
    parent->GetView()->GetDocument()->GetProject()->SetModified(TRUE);

    event.Skip();
}

void pmShortcutTextCtrl::OnTextUpdated(wxCommandEvent& event)
{
    if (GetId() == event.GetId())
    {
        pmViewContainerWindow* parent = (pmViewContainerWindow*) GetParent()->GetParent();
        if (parent->GetView() && parent->GetView()->GetDocument())
            parent->GetView()->GetDocument()->SetModified(TRUE);
    }
    event.Skip();
}

/*
 * pmShortcutTemplate class
 *
 */

IMPLEMENT_CLASS(pmShortcutTemplate, pmDocumentTemplate)

pmShortcutTemplate::pmShortcutTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pmDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, TRUE)
{
}

bool pmShortcutTemplate::CanPasteNewFromClipboard()
{
    return FALSE;
}

pmDocument* pmShortcutTemplate::PasteNewFromClipboard()
{
    return NULL;
}

// Count the number of occurrences of ch in the string.
static int pmCountOccurrences(const wxString& str, char ch)
{
    int idx = 0;
    int i = -1;
    wxString s(str);
    do
    {
        s = s.Mid(idx + 1);
        idx = s.Find(ch);
        i ++;
    } while (idx != -1);
    return i;
}

// Determine if the given text is a URL or not (for pasting new note)
bool pmShortcutTemplate::IsTextURL(const wxString& url) const
{
    // URL is unlikely to have more than 2 lines
    if (pmCountOccurrences(url, '\n') > 2)
        return FALSE;
    // URL is unlikely to be more than 150 characters in length
    if (url.Length() > 150)
        return FALSE;

    wxString url2(url);
    url2.Trim(FALSE); // Trim space from the front
    if (pmStartsWith(url2, wxT("http://")) ||
        pmStartsWith(url2, wxT("ftp://")) ||
        pmStartsWith(url2, wxT("www.")) ||
        pmStartsWith(url2, wxT("file://"))
        )
        return TRUE;

    if (url2.Contains(wxT("\\")))
        return TRUE;

    return FALSE;
}

bool pmShortCutTarget::OnDropFiles(wxCoord, wxCoord, const wxArrayString& filenames)
{
    size_t nFiles = filenames.GetCount();
    if (nFiles > 0)
    {
        wxString filename = filenames[0];
#ifdef __WXMSW__
        wxString path, file, ext;
        wxFileName::SplitPath(filename, & path, & file, & ext);
        if (ext.Lower() == wxT("lnk"))
        {
            wxString linkedFilename = pmGetShortcutTarget(filename);
            if (!linkedFilename.IsEmpty())
                filename = linkedFilename;
        }
#endif
        m_pOwner->GetLocationCtrl()->SetValue(filename);
    }
    return TRUE;
}

/*!
 * pmShortcutPanel type definition
 */

IMPLEMENT_CLASS( pmShortcutPanel, wxPanel )

/*!
 * pmShortcutPanel event table definition
 */

BEGIN_EVENT_TABLE( pmShortcutPanel, wxPanel )

////@begin pmShortcutPanel event table entries
    EVT_BUTTON( ID_SHORTCUT_LAUNCH, pmShortcutPanel::OnShortcutLaunchClick )
    EVT_UPDATE_UI( ID_SHORTCUT_LAUNCH, pmShortcutPanel::OnShortcutLaunchUpdate )

    EVT_BUTTON( ID_TOOL_PROPERTIES_LOCATION_BROWSE, pmShortcutPanel::OnToolPropertiesLocationBrowseClick )

////@end pmShortcutPanel event table entries

END_EVENT_TABLE()

/*!
 * pmShortcutPanel constructors
 */

pmShortcutPanel::pmShortcutPanel( )
{
    m_view = NULL;
}

pmShortcutPanel::pmShortcutPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_view = NULL;

    Create(parent, id, pos, size, style);
}

/*!
 * pmShortcutPanel creator
 */

bool pmShortcutPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin pmShortcutPanel member initialisation
    m_location = NULL;
    m_description = NULL;
////@end pmShortcutPanel member initialisation

////@begin pmShortcutPanel creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end pmShortcutPanel creation
    return TRUE;
}

/*!
 * Control creation for pmShortcutPanel
 */

void pmShortcutPanel::CreateControls()
{   
    wxString description(_("A program or document to launch."));
#ifdef __WXMSW__
    description += _("\nYou can drag files from Windows Explorer.");
#endif

////@begin pmShortcutPanel content construction
    pmShortcutPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemPanel1, wxID_STATIC, _("A program or document to launch."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    wxButton* itemButton5 = new wxButton( itemPanel1, ID_SHORTCUT_LAUNCH, _("&Launch"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton5->SetHelpText(_("Click to launch the application or document"));
    if (pmShortcutPanel::ShowToolTips())
        itemButton5->SetToolTip(_("Click to launch the application or document"));
    itemBoxSizer3->Add(itemButton5, 0, wxGROW|wxALL, 5);

    wxStaticLine* itemStaticLine6 = new wxStaticLine( itemPanel1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine6, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText7 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Location:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText7, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer8, 0, wxGROW, 5);

    m_location = new pmShortcutTextCtrl( itemPanel1, ID_SHORTCUT_LOCATION, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    m_location->SetHelpText(_("The location of the application or document."));
    if (pmShortcutPanel::ShowToolTips())
        m_location->SetToolTip(_("The location of the application or document."));
    itemBoxSizer8->Add(m_location, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton10 = new wxButton( itemPanel1, ID_TOOL_PROPERTIES_LOCATION_BROWSE, _("&Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Click to browse for an application or document."));
    if (pmShortcutPanel::ShowToolTips())
        itemButton10->SetToolTip(_("Click to browse for an application or document."));
    itemBoxSizer8->Add(itemButton10, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticText* itemStaticText11 = new wxStaticText( itemPanel1, wxID_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText11, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_description = new pmShortcutDescriptionTextCtrl( itemPanel1, ID_SHORTCUT_DESCRIPTION, _T(""), wxDefaultPosition, wxSize(400, 80), wxTE_MULTILINE|wxTE_RICH );
    m_description->SetHelpText(_("An optional description."));
    if (pmShortcutPanel::ShowToolTips())
        m_description->SetToolTip(_("An optional description."));
    itemBoxSizer3->Add(m_description, 1, wxGROW|wxALL, 5);

////@end pmShortcutPanel content construction

    SetHelpText(_("Store a shortcut to an application or document in this note."));
}

/// Associates with the document, or resets validators
/// if NULL
void pmShortcutPanel::Associate(pmShortcutDocument* doc)
{
    if (doc)
    {
        m_location->SetValidator(wxGenericValidator(& doc->m_filename));
        m_description->SetValidator(wxGenericValidator(& doc->m_text));
    }
    else
    {
        m_location->SetValidator(wxDefaultValidator);
        m_description->SetValidator(wxDefaultValidator);
    }
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_TOOL_PROPERTIES_LOCATION_BROWSE
 */

void pmShortcutPanel::OnToolPropertiesLocationBrowseClick( wxCommandEvent& event )
{
    wxString filename = m_location->GetValue();

    wxString fullFilename = m_view->GetDocument()->GetProject()->GetFullPath(filename);

#ifdef __WXMSW__
    wxString filter = _("Program files (*.exe)|*.exe|All files (*.*)|*.*");
#else
    wxString filter = _("All files (*)|*");
#endif

    wxFileDialog dialog(this,
                _("Choose an application or document"),
                wxPathOnly(fullFilename),
                wxFileNameFromPath(fullFilename),
                filter,
                wxFD_OPEN);
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString newFilename = dialog.GetPath();

        wxString relativePath = newFilename;
        wxFileName f(newFilename);
        
        if (f.MakeRelativeTo(GetView()->GetDocument()->GetProject()->GetProjectFolder()))
            relativePath = f.GetFullPath();
#ifdef __WXMSW__
        relativePath.Replace(wxT("\\"), wxT("/"));
#endif

        m_location->SetValue(relativePath);
        m_view->GetDocument()->SetModified(TRUE);
        m_view->GetDocument()->GetProject()->SetModified(TRUE);

        // Change the title if appropriate
        if (m_view && m_view->GetDocument())
        {
            pmDocument* doc = m_view->GetDocument();
            wxString title(doc->GetName());

            if (title == _("Untitled") || title == wxFileNameFromPath(filename))
            {
                doc->SetName(wxFileNameFromPath(newFilename));
                m_view->RefreshTitle();
                m_view->RefreshHeader();
            }
        }
    }
}

/*!
 * Should we show tooltips?
 */

bool pmShortcutPanel::ShowToolTips()
{
    return true;
    //return wxGetApp().UsingTooltips();
}

/// Save any data from the view to the document. This may only be needed
/// if the view contains data not yet in the document, e.g. a text control.
bool pmShortcutPanel::TransferDataToDocument(pmShortcutView* view)
{
    TransferDataFromWindow();
    return TRUE;
}

/// Load any data from the document to the view. This may only be needed
/// if the document contains data not yet in the view, e.g. a text control.
bool pmShortcutPanel::TransferDataToView(pmShortcutView* view)
{
    TransferDataToWindow();
    return TRUE;
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUT_LAUNCH
 */

void pmShortcutPanel::OnShortcutLaunchClick( wxCommandEvent& event )
{
    wxString filename = m_location->GetValue();
    if (!filename.IsEmpty())
    {
        wxString fullFilename = GetView()->GetDocument()->GetProject()->GetFullPath(filename);
        pmGetProjectManager().ExecuteFile(fullFilename, this);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUT_LAUNCH
 */

void pmShortcutPanel::OnShortcutLaunchUpdate( wxUpdateUIEvent& event )
{
    wxString filename = m_location->GetValue();
    event.Enable(!filename.IsEmpty());
}

/*!
 * Get bitmap resources
 */

wxBitmap pmShortcutPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pmShortcutPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pmShortcutPanel bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon pmShortcutPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pmShortcutPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pmShortcutPanel icon retrieval
}

#ifdef __WXMSW__

/*
http://codeguru.earthweb.com/shell/gettingshortcuts.shtml

I saw Michael Taupitz's idea of creating Links (shortcuts) and I
realized that there are many times when we stumble across a link
in command prompt mode and we have no idea what this .lnk file points to.

Here's a function I wrote which returns the Target and Arguments of a .lnk
file in a wxString. Hope you find it helpful.
*/

wxString pmGetShortcutTarget(const wxString& LinkFileName)
{
	HRESULT hres;
	
	wxString Link, Temp = LinkFileName;
	Temp.MakeLower();
	if (Temp.Find(wxT(".lnk"))==-1)           //Check if the name ends with .lnk
		Link = LinkFileName + wxT(".lnk");   //if not, append it
	else
		Link = LinkFileName;

	wxString Info;
	Info.Empty();
	
	IShellLink* psl;

	//Create the ShellLink object
	hres = CoCreateInstance(CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER,
				IID_IShellLink, (LPVOID*) &psl);
	
	if (SUCCEEDED(hres))
	{
		IPersistFile* ppf;
		//Bind the ShellLink object to the Persistent File
		hres = psl->QueryInterface( IID_IPersistFile, (LPVOID *) &ppf);
		if (SUCCEEDED(hres))
		{
			WCHAR wsz[MAX_PATH];
			//Get a UNICODE wide string wsz from the Link path
			MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, Link.mb_str(), -1, wsz,
                MAX_PATH);
			
			//Read the link into the persistent file
			hres = ppf->Load(wsz, 0);
			
			if (SUCCEEDED(hres))
			{
				//Read the target information from the link object
				//UNC paths are supported (SLGP_UNCPRIORITY)

                wxChar buf[1024];
				psl->GetPath(buf, 1024, NULL, 				             
                    SLGP_UNCPRIORITY);
				Info = wxString(buf);

				//Read the arguments from the link object
				psl->GetArguments(buf, 1024);
                wxString args(buf);
                if (!args.IsEmpty())
                {
				    Info += wxT(" ");
                    Info += args;
                }
			}
		}
	}
	psl->Release();
	//Return the Target and the Argument as a wxString
	return Info;
}
#endif
