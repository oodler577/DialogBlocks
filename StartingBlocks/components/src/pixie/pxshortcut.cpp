/////////////////////////////////////////////////////////////////////////////
// Name:        pxshortcut.cpp
// Purpose:     Program shortcut document
// Author:      Julian Smart
// Modified by:
// Created:     2003-12-03
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pixie/pxpch.h"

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

#include "pixie/pxprojman.h"
#include "pixie/pxproject.h"
#include "pixie/pxcontain.h"
#include "pixie/pxutils.h"

#include "pixie/pxshortcut.h"
#include "datautils/datautils.h"

/*
 * Drop target so we can drop files on the shortcut.
 */

class pxShortCutTarget: public wxFileDropTarget
{
public:
    pxShortCutTarget(pxShortcutPanel* owner) { m_pOwner = owner; }

    virtual bool OnDropFiles(wxCoord x, wxCoord y,
                             const wxArrayString& filenames);

private:
    pxShortcutPanel *m_pOwner;
};

/*
 * pxShortcutDocument
 */

IMPLEMENT_DYNAMIC_CLASS(pxShortcutDocument, pxDocument)

pxShortcutDocument::pxShortcutDocument(const wxString& name, const wxString& descr):
	pxDocument(name)
{
    m_text = descr;
    SetIconName(wxT("shortcut"));
    SetTypeName(wxT("shortcut-document"));
}

pxShortcutDocument::~pxShortcutDocument()
{
}

// Clone the document
pxDocument* pxShortcutDocument::Clone(pxProject* project)
{
    if (!IsLoaded())
        Load();

    pxShortcutDocument* doc = new pxShortcutDocument(GetName());
    doc->CopyObject(* this);
    doc->SetProject(project);
    if (pxGetProjectManager().GetPasteInDrag()) // if we're moving, don't change the id
        doc->SetId(GetId());
    else
        doc->SetId(project->AllocateNewId());

    doc->m_text = m_text;
    doc->m_location = m_location;

    return doc;
}

// Init the document
bool pxShortcutDocument::CreateNewDocument(int flags, pxDocumentData* data)
{
    return pxDocument::CreateNewDocument(flags, data);
}

// Shows a new document prompt.
bool pxShortcutDocument::NewDocumentPrompt(wxWindow* parent, int flags, pxDocumentData* data)
{
    if (flags & pxNEW_DOCUMENT_QUIET)
        return true;

    // Can prompt for title _and_ document-specific information.
    if (flags & pxNEW_DOCUMENT_PROMPT_TITLE)
    {
        if (!pxDocument::NewDocumentPrompt(parent, flags, data))
            return false;
    }

    wxASSERT_MSG( (GetProject() != (pxProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));
    
    wxString filename = wxEmptyString;
    wxString path = GetProject()->GetProjectFolder();
    wxString wildcard = _T("All Files (*)|*") ;
    
    wxFileDialog dialog(parent,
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
    
    return true;
}

/// Create silently from given filename
bool pxShortcutDocument::CreateFromFile(const wxString& filename)
{
    wxASSERT_MSG( (GetProject() != (pxProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));
    
    m_created = wxDateTime::Now(); // Set to current date

    SetLocation(filename);
    
    SetModified(true);
    SetLoaded(true);

    return true;
}

// Save to stream
bool pxShortcutDocument::SaveStream(wxOutputStream& stream)
{
    wxDataOutputStream dataStream(stream);

    pxWriteAttributeValue(wxVariant(m_location, wxT("location")), dataStream);
    pxWriteAttributeValue(wxVariant(m_text, wxT("text")), dataStream);
    pxWriteAttributeValue(wxVariant(DataUtilities::ArrayToString(m_tags), wxT("document-tags")), dataStream);
    pxWriteAttributeEnd(dataStream);

    return true;
}

// Load from stream
bool pxShortcutDocument::LoadStream(wxInputStream& stream)
{
    pxDataInputStream dataStream(stream);

    if (stream.IsOk())
    {
        wxVariant attr;
        bool isUnicode = true;

        // Get project properties
        while (pxReadAttributeValue(attr, dataStream, isUnicode))
        {
            wxString name(attr.GetName());
            if (name == wxT("location"))
                m_location = attr.GetString();
            else if (name == wxT("text"))
                m_text = attr.GetString();
            else if (name == wxT("document-tags"))
                 m_tags = DataUtilities::StringToArray(attr.GetString());
        }

        return true;
    }
    else
        return false;

    return true;
}

bool pxShortcutDocument::EnumerateAttributes(pxVariantArray& attributes)
{
    pxDocument::EnumerateAttributes(attributes);

#if 0
    attributes.Add(wxVariant(GetText(), wxT("shortcut-description")));
    attributes.Add(wxVariant(GetLocation(), wxT("shortcut-location")));
#endif
    return true;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool pxShortcutDocument::RecogniseAttribute(const wxVariant& attribute)
{
#if 0
    wxString name(attribute.GetName());
    if (name == wxT("shortcut-description"))
    {
        SetText(attribute.GetString());
        return true;
    }
    else if (name == wxT("shortcut-location"))
    {
        SetLocation(attribute.GetString());
        return true;
    }
    else
#endif
        return pxDocument::RecogniseAttribute(attribute);
}

long pxShortcutDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    wxString target(str);
    if (flags & pxSEARCH_CASE_INSENS)
        target.MakeLower();

    // First search the filename
    wxString urlText(GetLocation());
    if (flags & pxSEARCH_CASE_INSENS)
        urlText.MakeLower();

    int ret = urlText.Find(target);
    if (ret != -1)
        return (long) ret;

    // Then search description
    // If we switch back to using a file to store the info, uncomment this.
    if (!IsLoaded())
    {
        Load();
    }

    wxString toSearch(m_text); // Cheap operation (reference counting)

    if (flags & pxSEARCH_CASE_INSENS)
        toSearch.MakeLower();

    ret = toSearch.Find(target); // -1 or index in string

    return (long) ret;
}

bool pxShortcutDocument::GenerateHTMLBody(wxTextOutputStream& stream, wxRichTextStyleSheet* styleSheet, bool localFile)
{
    if (!IsLoaded())
        Load();

    if ((pxGetProjectManager().GetExportFlags() & pxEXPORT_HTML_NO_HEADING) == 0)
        GenerateHTMLHeading(stream);

    stream << wxT("<a href=\"") << GetLocation() << wxT("\" target=\"_new\">");
//    stream << wxT("<img src=\"url.gif\" border=0>");
    stream << GetLocation() << wxT("</a>\r\n");

    if (!m_text.IsEmpty())
    {
        stream << wxT("<BR>\r\n");
        pxOutputTextAsHTML(stream, m_text);
    }
    stream << wxT("<P>\r\n");

#if 0
    if (!m_filename.IsEmpty() && !GetView())
    {
        SetLoaded(false);
        m_text = wxEmptyString;
    }
#endif

    return true;
}


/*
 * pxShortcutView represents a shortcut file note view
 */

IMPLEMENT_DYNAMIC_CLASS(pxShortcutView, pxView)

BEGIN_EVENT_TABLE(pxShortcutView, pxView)
    EVT_MENU(ID_SHORTCUT_LAUNCH, pxShortcutView::OnLaunch)
    EVT_MENU(ID_TOOL_PROPERTIES_LOCATION_BROWSE, pxShortcutView::OnBrowse)
END_EVENT_TABLE()

pxShortcutView::pxShortcutView():
  pxView(wxT("Shortcut"))
{
    m_shortcutPanel = NULL;
}

pxShortcutView::~pxShortcutView()
{
}

void pxShortcutView::OnLaunch(wxCommandEvent& event)
{
    if (m_shortcutPanel)
        m_shortcutPanel->OnShortcutLaunchClick(event);
}

void pxShortcutView::OnUpdateLaunch(wxUpdateUIEvent& event)
{
    if (m_shortcutPanel)
        m_shortcutPanel->OnShortcutLaunchUpdate(event);
}

void pxShortcutView::OnBrowse(wxCommandEvent& event)
{
    if (m_shortcutPanel)
        m_shortcutPanel->OnToolPropertiesLocationBrowseClick(event);
}

// Activate the view.
// In fact the text control is only shown if there is a currently active document.
bool pxShortcutView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pxContainerWindow*) NULL), wxT("Container window not found in Activate"));

    pxViewContainerWindow* containerWindow = (pxViewContainerWindow*) m_window;
    containerWindow->ShowHeader(GetDocument()->GetName());

//    m_toolBar->Show(wxGetApp().m_showDocToolBar);

    pxShortcutDocument* doc = (pxShortcutDocument*) GetDocument();

    doc->Load();

    m_shortcutPanel->Associate(doc);
    m_shortcutPanel->TransferDataToView(this);

    DisplayTags(false /* don't refresh yet */);

    doc->SetModified(false);

    if (doc->GetProject()->IsReadOnly())
    {
        m_shortcutPanel->m_location->Disable();
        m_shortcutPanel->m_description->Disable();
        if (m_shortcutPanel->FindWindow(ID_TOOL_PROPERTIES_LOCATION_BROWSE))
            m_shortcutPanel->FindWindow(ID_TOOL_PROPERTIES_LOCATION_BROWSE)->Disable();
    }

    m_window->Show(true);
    // textCtrl->SetFocus();

    return true ;
}

// Deactivate the view
bool pxShortcutView::Deactivate(int flags)
{
    //  pxShortcutDocument* doc = (pxShortcutDocument*) GetDocument();

    if (!pxView::Deactivate(flags))
        return false;

    m_shortcutPanel->Associate(NULL);

    return true;
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool pxShortcutView::TransferDataToDocument(pxDocument* doc)
{
    return m_shortcutPanel->TransferDataToDocument(this);
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool pxShortcutView::TransferDataToView(pxDocument* doc)
{
    return m_shortcutPanel->TransferDataToView(this);
}

// Create the necessary windows for this view
bool pxShortcutView::CreateWindows(pxContainerWindow* container)
{
    wxASSERT_MSG( (m_window == NULL), wxT("Window already exists for pxShortcutView"));

    pxViewContainerWindow* viewContainer = new pxViewContainerWindow(container, -1, wxPoint(0, 0),
        wxDefaultSize, wxTAB_TRAVERSAL|wxCLIP_CHILDREN);
    m_window = viewContainer;
    m_shortcutPanel = new pxShortcutPanel(m_window, -1, wxDefaultPosition, wxDefaultSize, wxCLIP_CHILDREN);
    m_shortcutPanel->SetDropTarget(new pxShortCutTarget(m_shortcutPanel));
    m_shortcutPanel->GetLocationCtrl()->SetDropTarget(new pxShortCutTarget(m_shortcutPanel));
    m_shortcutPanel->GetDescriptionCtrl()->SetDropTarget(new pxShortCutTarget(m_shortcutPanel));

    if (pxGetProjectManager().SupportsTags(NULL))
    {
        // There's no toolbar, so make sure there's a simulated tag button
        viewContainer->CreateHeader(pxHEADER_OPTION_SHOW_TAG_BUTTON);
    }

    viewContainer->SetContainerClientWindow(m_shortcutPanel);
    viewContainer->SetView(this);

    m_shortcutPanel->SetView(this);

    return true;
}

// Destroy the windows for this view
bool pxShortcutView::DestroyWindows(pxContainerWindow* container)
{
    if (m_window)
        m_window->Destroy();

    m_window = (wxWindow*) NULL;
    m_shortcutPanel = NULL;
    return true;
}

// Set the focus to the main content window
bool pxShortcutView::SetFocus()
{
    // TODO
    // m_urlTextCtrl->SetFocus();
    return true;
}

// Initialize the content-specific toolbar
void pxShortcutView::InitToolBar(wxToolBar* toolBar)
{
}

// Called when the view's appearance has been changed and needs refreshing
void pxShortcutView::RefreshAppearance()
{
    pxView::RefreshAppearance();
    wxTextCtrl* textCtrl = m_shortcutPanel->GetDescriptionCtrl();
    if (textCtrl)
        textCtrl->SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));
}

/*
 * pxShortcutDescriptionTextCtrl
 */

IMPLEMENT_CLASS(pxShortcutDescriptionTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pxShortcutDescriptionTextCtrl, wxTextCtrl)
    EVT_CHAR(pxShortcutDescriptionTextCtrl::OnChar)
    EVT_TEXT(wxID_ANY, pxShortcutDescriptionTextCtrl::OnTextUpdated)
END_EVENT_TABLE()

pxShortcutDescriptionTextCtrl::pxShortcutDescriptionTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style|wxTE_RICH)
{
    SetFont(pxGetProjectManager().GetStandardFont(pxFONT_MULTILINE_TEXT));
}

void pxShortcutDescriptionTextCtrl::OnChar(wxKeyEvent& event)
{
    pxViewContainerWindow* parent = (pxViewContainerWindow*) GetParent()->GetParent();
    parent->GetView()->GetDocument()->SetModified(true);
    //if (m_filename.IsEmpty()) // modifies project
        parent->GetView()->GetDocument()->GetProject()->SetIndexModified(true);

    event.Skip();
}

void pxShortcutDescriptionTextCtrl::OnTextUpdated(wxCommandEvent& event)
{
    if (GetId() == event.GetId())
    {
        pxViewContainerWindow* parent = (pxViewContainerWindow*) GetParent()->GetParent();
        if (parent->GetView() && parent->GetView()->GetDocument())
            parent->GetView()->GetDocument()->SetModified(true);
    }
    event.Skip();
}

/*
 * pxShortcutTextCtrl
 */

IMPLEMENT_CLASS(pxShortcutTextCtrl, wxTextCtrl)

BEGIN_EVENT_TABLE(pxShortcutTextCtrl, wxTextCtrl)
    EVT_CHAR(pxShortcutTextCtrl::OnChar)
    EVT_TEXT(wxID_ANY, pxShortcutTextCtrl::OnTextUpdated)
END_EVENT_TABLE()

pxShortcutTextCtrl::pxShortcutTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wxTextCtrl(parent, id, value, pos, size, style|wxTE_RICH)
{
    SetFont(wxSystemSettings::GetFont(wxSYS_DEFAULT_GUI_FONT));
}

void pxShortcutTextCtrl::OnChar(wxKeyEvent& event)
{
    pxViewContainerWindow* parent = (pxViewContainerWindow*) GetParent()->GetParent();
    parent->GetView()->GetDocument()->SetModified(true);
    //parent->GetView()->GetDocument()->GetProject()->SetIndexModified(true);

    event.Skip();
}

void pxShortcutTextCtrl::OnTextUpdated(wxCommandEvent& event)
{
    if (GetId() == event.GetId())
    {
        pxViewContainerWindow* parent = (pxViewContainerWindow*) GetParent()->GetParent();
        if (parent->GetView() && parent->GetView()->GetDocument())
            parent->GetView()->GetDocument()->SetModified(true);
    }
    event.Skip();
}

/*
 * pxShortcutTemplate class
 *
 */

IMPLEMENT_CLASS(pxShortcutTemplate, pxDocumentTemplate)

pxShortcutTemplate::pxShortcutTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pxDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, true)
{
}

bool pxShortcutTemplate::CanPasteNewFromClipboard(pxDocument* parent)
{
    return false;
}

pxDocument* pxShortcutTemplate::PasteNewFromClipboard(pxDocument* parent)
{
    return NULL;
}

// Count the number of occurrences of ch in the string.
static int pxCountOccurrences(const wxString& str, char ch)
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
bool pxShortcutTemplate::IsTextURL(const wxString& url) const
{
    // URL is unlikely to have more than 2 lines
    if (pxCountOccurrences(url, '\n') > 2)
        return false;
    // URL is unlikely to be more than 150 characters in length
    if (url.Length() > 150)
        return false;

    wxString url2(url);
    url2.Trim(false); // Trim space from the front
    if (pxStartsWith(url2, wxT("http://")) ||
        pxStartsWith(url2, wxT("ftp://")) ||
        pxStartsWith(url2, wxT("www.")) ||
        pxStartsWith(url2, wxT("file://"))
        )
        return true;

    if (url2.Contains(wxT("\\")))
        return true;

    return false;
}

bool pxShortCutTarget::OnDropFiles(wxCoord, wxCoord, const wxArrayString& filenames)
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
            wxString linkedFilename = pxGetShortcutTarget(filename);
            if (!linkedFilename.IsEmpty())
                filename = linkedFilename;
        }
#endif
        m_pOwner->GetLocationCtrl()->SetValue(filename);
    }
    return true;
}

/*!
 * pxShortcutPanel type definition
 */

IMPLEMENT_CLASS( pxShortcutPanel, wxPanel )

/*!
 * pxShortcutPanel event table definition
 */

BEGIN_EVENT_TABLE( pxShortcutPanel, wxPanel )

////@begin pxShortcutPanel event table entries
    EVT_BUTTON( ID_TOOL_PROPERTIES_LOCATION_BROWSE, pxShortcutPanel::OnToolPropertiesLocationBrowseClick )
    EVT_BUTTON( ID_SHORTCUT_LAUNCH, pxShortcutPanel::OnShortcutLaunchClick )
    EVT_UPDATE_UI( ID_SHORTCUT_LAUNCH, pxShortcutPanel::OnShortcutLaunchUpdate )
////@end pxShortcutPanel event table entries

END_EVENT_TABLE()

/*!
 * pxShortcutPanel constructors
 */

pxShortcutPanel::pxShortcutPanel( )
{
    m_view = NULL;
}

pxShortcutPanel::pxShortcutPanel( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_view = NULL;

    Create(parent, id, pos, size, style);
}

/*!
 * pxShortcutPanel creator
 */

bool pxShortcutPanel::Create( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
////@begin pxShortcutPanel member initialisation
    m_location = NULL;
    m_description = NULL;
////@end pxShortcutPanel member initialisation

////@begin pxShortcutPanel creation
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxPanel::Create( parent, id, pos, size, style );

    CreateControls();
    if (GetSizer())
    {
        GetSizer()->SetSizeHints(this);
    }
    Centre();
////@end pxShortcutPanel creation
    return true;
}

/*!
 * Control creation for pxShortcutPanel
 */

void pxShortcutPanel::CreateControls()
{   
    wxString description(_("A program or document to launch."));
#ifdef __WXMSW__
    description += _("\nYou can drag files from Windows Explorer.");
#endif

////@begin pxShortcutPanel content construction
    pxShortcutPanel* itemPanel1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemPanel1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText4 = new wxStaticText( itemPanel1, wxID_STATIC, _("A program or document to launch."), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticLine* itemStaticLine5 = new wxStaticLine( itemPanel1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    itemBoxSizer3->Add(itemStaticLine5, 0, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText6 = new wxStaticText( itemPanel1, wxID_STATIC, _("Location:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText6, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxBoxSizer* itemBoxSizer7 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer7, 0, wxGROW, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_location = new pxShortcutTextCtrl( itemPanel1, ID_SHORTCUT_LOCATION, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
    m_location->SetHelpText(_("The location of the application or document."));
    if (pxShortcutPanel::ShowToolTips())
        m_location->SetToolTip(_("The location of the application or document."));
    itemBoxSizer7->Add(m_location, 1, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton9 = new wxButton( itemPanel1, ID_TOOL_PROPERTIES_LOCATION_BROWSE, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton9->SetHelpText(_("Click to browse for an application or document."));
    if (pxShortcutPanel::ShowToolTips())
        itemButton9->SetToolTip(_("Click to browse for an application or document."));
    itemBoxSizer7->Add(itemButton9, 0, wxALIGN_CENTER_VERTICAL|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxButton* itemButton10 = new wxButton( itemPanel1, ID_SHORTCUT_LAUNCH, _("Launch"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton10->SetHelpText(_("Click to launch the application or document"));
    if (pxShortcutPanel::ShowToolTips())
        itemButton10->SetToolTip(_("Click to launch the application or document"));
    itemBoxSizer7->Add(itemButton10, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    wxStaticText* itemStaticText11 = new wxStaticText( itemPanel1, wxID_STATIC, _("Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(itemStaticText11, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

    m_description = new pxShortcutDescriptionTextCtrl( itemPanel1, ID_SHORTCUT_DESCRIPTION, wxEmptyString, wxDefaultPosition, wxDLG_UNIT(itemPanel1, wxSize(267, 49)), wxTE_MULTILINE|wxTE_RICH );
    m_description->SetHelpText(_("An optional description."));
    if (pxShortcutPanel::ShowToolTips())
        m_description->SetToolTip(_("An optional description."));
    itemBoxSizer3->Add(m_description, 1, wxGROW|wxALL, wxDLG_UNIT(itemPanel1, wxSize(3, -1)).x);

////@end pxShortcutPanel content construction

    SetHelpText(_("Store a shortcut to an application or document in this note."));
}

/// Associates with the document, or resets validators
/// if NULL
void pxShortcutPanel::Associate(pxShortcutDocument* doc)
{
    if (doc)
    {
        m_location->SetValidator(wxGenericValidator(& doc->m_location));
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

void pxShortcutPanel::OnToolPropertiesLocationBrowseClick( wxCommandEvent& event )
{
    wxString filename = m_location->GetValue();

    pxShortcutDocument* doc = wxDynamicCast(m_view->GetDocument(), pxShortcutDocument);

    // wxString fullFilename = m_view->GetDocument()->GetProject()->GetFullPath(filename);
    wxString fullFilename = doc->GetLocation();
    if (!wxIsAbsolutePath(fullFilename))
        fullFilename = m_view->GetDocument()->GetProject()->GetProjectFolder() + wxFILE_SEP_PATH + fullFilename;

#ifdef __WXMSW__
    wxString filter = _("Program Files (*.exe)|*.exe|All Files (*.*)|*.*");
#else
    wxString filter = _("All Files (*)|*");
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
        m_view->GetDocument()->SetModified(true);
        m_view->GetDocument()->GetProject()->SetIndexModified(true);

        // Change the title if appropriate
        if (m_view && m_view->GetDocument())
        {
            pxDocument* doc = m_view->GetDocument();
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

bool pxShortcutPanel::ShowToolTips()
{
    return true;
    //return wxGetApp().UsingTooltips();
}

/// Save any data from the view to the document. This may only be needed
/// if the view contains data not yet in the document, e.g. a text control.
bool pxShortcutPanel::TransferDataToDocument(pxShortcutView* view)
{
    TransferDataFromWindow();
    return true;
}

/// Load any data from the document to the view. This may only be needed
/// if the document contains data not yet in the view, e.g. a text control.
bool pxShortcutPanel::TransferDataToView(pxShortcutView* view)
{
    TransferDataToWindow();
    return true;
}

/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_SHORTCUT_LAUNCH
 */

void pxShortcutPanel::OnShortcutLaunchClick( wxCommandEvent& event )
{
    wxString filename = m_location->GetValue();
    if (!filename.IsEmpty())
    {
        wxString fullFilename = GetView()->GetDocument()->GetProject()->GetFullPath(filename);
        pxGetProjectManager().ExecuteFile(fullFilename, this);
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_SHORTCUT_LAUNCH
 */

void pxShortcutPanel::OnShortcutLaunchUpdate( wxUpdateUIEvent& event )
{
    wxString filename = m_location->GetValue();
    event.Enable(!filename.IsEmpty());
}

/*!
 * Get bitmap resources
 */

wxBitmap pxShortcutPanel::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin pxShortcutPanel bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end pxShortcutPanel bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon pxShortcutPanel::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin pxShortcutPanel icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end pxShortcutPanel icon retrieval
}
