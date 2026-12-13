/////////////////////////////////////////////////////////////////////////////
// Name:        wbdocview.cpp
// Purpose:     Dialog editor document and view classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-02
// RCS-ID:      $Id: wbdocview.cpp,v 1.73 2008/01/18 13:11:21 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/wfstream.h>
#include <wx/datstrm.h>
#include <wx/txtstrm.h>
#include <wx/file.h>
#include <wx/variant.h>
#include <wx/notebook.h>
#include <wx/choicebk.h>
#include <wx/clipbrd.h>
#include <wx/filename.h>
#include <wx/fs_mem.h>
#include <wx/wizard.h>
#include <wx/xrc/xmlres.h>

#include "guide/pmprojman.h"
#include "guide/pmframe.h"
#include "guide/pmtreectrl.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmimage.h"
#include "guide/pmutils.h"
#include "guide/pmroot.h"

#include "wbelementdescriptions.h"
#include "wbelementselectionpanel.h"
#include "wbdocview.h"
#include "wbpropeditor.h"
#include "wbmodule.h"
#include "wbnewdialog.h"
#include "wbnewappdlg.h"
#include "regeneratedialog.h"
#include "wbutils.h"
#if wbUSE_VARIABLE_EDITOR
#include "variableeditor.h"
#endif
#if wbUSE_EVENT_EDITOR
#include "eventeditor.h"
#endif
#if wbUSE_FRAME_EDITOR
#include "wbproxyframe.h"
#endif
#if wbUSE_TOOLBAR
#include "wbproxytoolbar.h"
#endif
#include "wbsourceeditor.h"
#include "wbproxyapp.h"
#include "wbproxybooks.h"
#include "symbols.h"
#include "dialogblocks.h"
#include "wbframeemulator.h"
#if wbUSE_IPHONE
#include "iphone_frame.h"
#include "iphone_app.h"
#endif
#include "wbelementdescriptiondlg.h"

#if 0 // wbUSE_PROPERTYGRID
#include "wx/propgrid/propgrid.h"
#endif

#include "fileutils/fileutils.h"

#if wxCHECK_VERSION(2,9,0)
#include "uiutils/uiutils.h"
#else
#include "wx/effects.h"
#endif

#if wbUSE_BUILT_IN_HELP
//#include "helpctrlex.h"
#endif

#if wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE
IMPLEMENT_CLASS(wbAuiNotebookPalette, wxAuiNotebook)
#else
IMPLEMENT_CLASS(wbNotebookPalette, wxNotebook)
IMPLEMENT_CLASS(wbChoicebookPalette, wxChoicebook)
#endif

/*
 * wbDialogDocument
 */

IMPLEMENT_DYNAMIC_CLASS(wbDialogDocument, pmDocument)

bool wbDialogDocument::sm_Interactive = false;
int wbDialogDocument::sm_NewWindowType = 0;
bool wbDialogDocument::sm_InitialGenerate = true;

wbDialogDocument::wbDialogDocument(const wxString& name):
	pmDocument(name)
{
    m_proxy = NULL;
    // m_previewProxy = NULL;
    m_commandProcessor = NULL;
    m_useDialogUnits = FALSE; // For compatibility.
    m_useXRC = 0;
    m_workingMode = wbWORKING_MODE_USE_GLOBAL;
    m_baseId = 10000;
    m_generateAccessors = TRUE;
    m_useIdPrefix = false;
    m_useIdSuffix = false;
    m_currentHeaderFilePos = 0;
    m_currentHeaderCaretPos = 0;
    m_currentImplementationFilePos = 0;
    m_currentImplementationCaretPos = 0;
    m_appKind = wbStandardAppKind;

    SetTypeName(_T("dialog-document"));
    SetIconName(_T("dialog"));

    // The document is always loaded, because it's
    // always kept in memory.
    SetLoaded(TRUE);
}

/// Clone the document.
pmDocument* wbDialogDocument::Clone()
{
    wbDialogDocument* newDoc = new wbDialogDocument(GetName());
    newDoc->CopyObject(*this);

    // If we're dragging we don't wish to change the filename.
    if (pmGetProjectManager().GetPasteInDrag())
    {
        newDoc->m_filename = m_filename;
    }
    return newDoc;
}
    
/// Helper for Clone
void wbDialogDocument::CopyObject(const wbDialogDocument& doc)
{
    pmDocument::CopyObject(doc);

    m_memberVariables = doc.m_memberVariables;
    m_eventHandlers = doc.m_eventHandlers;
    m_useXRC = doc.m_useXRC;
    m_workingMode = doc.m_workingMode;
    m_appKind = doc.m_appKind;
    m_useDialogUnits = doc.m_useDialogUnits;

    if (m_proxy)
        m_proxy->CopyObject(*(doc.m_proxy));
    else
        m_proxy = doc.m_proxy->Clone();

    if (doc.GetCommandProcessor() && !m_commandProcessor)
        m_commandProcessor = new wxCommandProcessor;

    m_proxy->SetDocument(this);
}

/// Initialise members for top-level document only.
/// Called by LinkProxies when project has been loaded.
void wbDialogDocument::InitTopLevelDialogDocument()
{
    if (!m_commandProcessor)
        m_commandProcessor = new wxCommandProcessor;

    // Make the internal state match the "Dialog units" property.
    // We need the internal state to make sure we don't
    // reapply dialog unit conversion.
    if (GetProxy() && GetProxy()->GetProperties().FindProperty(wxT("Dialog units")))
    {
        GetProxy()->SetPropertyBool(wxT("Dialog units"), GetDialogUnits(), false);
    }
}
    
/// Override Link to do proxy linking
bool wbDialogDocument::Link(pmDocument* parent, pmDocument* insertAt)
{
    if (!pmDocument::Link(parent, insertAt))
        return FALSE;

    wbDialogDocument* parentDialogDoc = wxDynamicCast(parent, wbDialogDocument);
    if (parentDialogDoc)
    {
        wbProxy* insertAtProxy = NULL;
        if (insertAt)
        {
            wbDialogDocument* insertAtDialogDoc = wxDynamicCast(insertAt, wbDialogDocument);
            if (insertAtDialogDoc)
                insertAtProxy = insertAtDialogDoc->GetProxy();
        }

        wbProxy* parentProxy = parentDialogDoc->GetProxy();
        if (parentProxy && GetProxy() && !parentProxy->GetChildren().Find(GetProxy()))
            parentProxy->AddChild(GetProxy(), insertAtProxy);

        // Also set the implementing proxy's parent, if necessary
        wbCustomCtrlProxy* customProxy = wxDynamicCast(GetProxy(), wbCustomCtrlProxy);
        if (customProxy && customProxy->GetProxyImpl())
        {
            customProxy->GetProxyImpl()->SetParent(parentProxy);
        }
    }
    return TRUE;
}

/// Override Unlink to do proxy unlinking
bool wbDialogDocument::Unlink()
{
#if wbUSE_INTEGRITY_CHECKER
    if (GetProxy())
        wxGetApp().GetIntegrityChecker().RemoveErrorsContainingElement(GetProxy());
#endif

    DestroyElements();

    wbDialogDocument* parentDialogDoc = wxDynamicCast(GetParent(), wbDialogDocument);
    if (parentDialogDoc)
    {
        wbProxy* parentProxy = parentDialogDoc->GetProxy();
        if (parentProxy && GetProxy())
        {
            parentProxy->RemoveChild(GetProxy());

            // Also reset the implementing proxy's parent, if necessary
            wbCustomCtrlProxy* customProxy = wxDynamicCast(GetProxy(), wbCustomCtrlProxy);
            if (customProxy && customProxy->GetProxyImpl())
            {
                customProxy->GetProxyImpl()->SetParent(NULL);
            }
        }
    }
    return pmDocument::Unlink();
}

bool wbDialogDocument::Attach(pmDocument* parent, pmDocument* insertAt, pmProject* project, int flags)
{
    if (!pmDocument::Attach(parent, insertAt, project))
        return FALSE;

    if ((flags & wbATTACH_REALLOCATE_IDENTIFIERS) && !pmGetProjectManager().GetPasteInDrag() && GetProxy())
    {
        // Make sure we don't duplicate names and identifiers, but only
        // do it per-dialog and not per-project or we may do undesired
        // renaming.
        // What did I mean by that? I think I meant that if you did a cut,
        // then a paste, just to move an element, you could change the identifiers,
        // whereas you really want them to be identical to those before the cut.
        GetProxy()->ReallocateNewWindowNamesAndIds(
            (wbALLOCATE_NO_SOURCE_RENAMING|wbALLOCATE_ONLY_IF_ID_NAME_DUPLICATE|wbALLOCATE_CLASS|wbALLOCATE_ID_NAME|wbALLOCATE_ID_VALUE|wbALLOCATE_RESET_FILENAMES|
            wbALLOCATE_RECURSE|wbALLOCATE_RENAME_EVENT_HANDLERS|wbALLOCATE_AUI_PANE));
    }
    
    // PROBLEM: may not have a view yet.
    // After the paste, we need to call a function
    // to create the view (and elements) if necessary.
    if (GetViewableDocument()->GetView())
    {
        CreateElements();
        UpdateDialogLayout();
    }

    return TRUE;
}

/// Returns TRUE if this document can be pasted
/// as a child of parent, and in front of insertAt (or appended to the
/// end of parent's children if insertAt is NULL).
bool wbDialogDocument::CanPaste(pmDocument* parent, pmDocument* insertAt)
{
    if (!pmDocument::CanPaste(parent, insertAt))
        return FALSE;

    // Cannot paste the whole dialog into a subdocument
    if (GetParent() && (GetParent()->IsKindOf(CLASSINFO(pmProjectRootNode)) &&
                        !parent->IsKindOf(CLASSINFO(pmProjectRootNode))))
        return FALSE;

    // Need this document to have an associated project
    pmProject* oldProject = GetProject();
    if (!oldProject)
        SetProject(parent->GetProject());
    
    wbDialogModuleClientData* clientData = GetProxy()->GetClientData();

    SetProject(oldProject);

    // Can paste dialog into dialog root node
    if (clientData && parent == clientData->GetDialogsRootNode() && this->GetClassInfo() == CLASSINFO(wbDialogDocument))
        return TRUE;

    // Cannot paste dialog into another dialog element
    if (parent->IsKindOf(CLASSINFO(wbDialogDocument)) && this->GetClassInfo() == CLASSINFO(wbDialogDocument))
        return FALSE;

    // Can paste dialog into a folder that's a descendant of the root item
    if (parent->GetClassInfo() == CLASSINFO(pmHTMLFolderDocument) &&
        parent->IsDescendant(clientData->GetDialogsRootNode()) &&
        this->GetClassInfo() == CLASSINFO(wbDialogDocument))
        return TRUE;

    wbDialogDocument* parentDialogDocument = wxDynamicCast(parent, wbDialogDocument);

    if (!parentDialogDocument)
        return FALSE;

    return CanCreateAsChild(parentDialogDocument->GetProxy(), GetProxy());
}

/// Returns TRUE if this document can be cut.
bool wbDialogDocument::CanCut()
{
    if (!pmDocument::CanCut())
        return FALSE;
    return TRUE;
}

wbDialogDocument::~wbDialogDocument()
{
    ClearCodeChanges(NULL);
    DestroyPreviewProxies();

    wbProxy* proxy = m_proxy;

#if wbUSE_INTEGRITY_CHECKER
    if (proxy)
        wxGetApp().GetIntegrityChecker().RemoveErrorsContainingElement(proxy);
#endif

    if (proxy)
        proxy->Destroy(FALSE);
    if (m_commandProcessor)
        delete m_commandProcessor;
}

// Init the document
bool wbDialogDocument::CreateNewDocument()
{
    wxASSERT_MSG( (GetProject() != (pmProject*) NULL), _T("Project cannot be NULL in CreateNewDocument"));

    m_useIdPrefix = wxGetApp().GetDefaultProperties().GetPropertyBool(wxT("Use identifier prefix"));
    m_useIdSuffix = wxGetApp().GetDefaultProperties().GetPropertyBool(wxT("Use identifier suffix"));
    m_idPrefix = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Identifier prefix"));
    m_idSuffix = wxGetApp().GetDefaultProperties().GetPropertyString(wxT("Identifier suffix"));

    if (sm_Interactive)
    {
        wxString caption;
        if (GetNewWindowType() == wbID_NEW_FRAME)
            caption = _("Add New Frame");
        else if (GetNewWindowType() == wbID_NEW_IPHONE_FRAME)
            caption = _("Add New Frame");
        else if (GetNewWindowType() == wbID_DOC_NEW_DIALOG)
            caption = _("Add New Dialog");
        else if (GetNewWindowType() == wbID_NEW_PROPERTYSHEETDIALOG)
            caption = _("Add New Property Sheet Dialog");
        else if (GetNewWindowType() == wbID_DOC_NEW_PANEL)
            caption = _("Add New Panel");
        else if (GetNewWindowType() == wbID_NEW_WIZARD)
            caption = _("Add New Wizard");
        else if (GetNewWindowType() == wbID_NEW_STANDALONE_MENU)
            caption = _("Add New Menu");
        else if (GetNewWindowType() == wbID_NEW_APP)
            caption = _("Add New Application");
        else if (GetNewWindowType() == wbID_NEW_IPHONE_APP)
            caption = _("Add New Application");
        else if (GetNewWindowType() == wbID_NEW_TOP_LEVEL_CLASS)
            caption = _("Add New Top Level Class");

        if (GetNewWindowType() == wbID_DOC_NEW_DIALOG ||
            GetNewWindowType() == wbID_DOC_NEW_PANEL ||
                GetNewWindowType() == wbID_NEW_FRAME ||
                GetNewWindowType() == wbID_NEW_IPHONE_FRAME ||
                GetNewWindowType() == wbID_NEW_PROPERTYSHEETDIALOG ||
                GetNewWindowType() == wbID_NEW_WIZARD
               )
        {
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(GetProject());

            wbNewDialog dialog(dialogModule->GetApplicationKindForProject(GetProject()), GetNewWindowType(), clientData->m_workingMode, pmGetProjectManager().GetCurrentFrame(), -1,
                        caption);
            if (dialog.ShowModal() == wxID_OK)
            {
                // m_created = wxDateTime::Now(); // Set to current date
                m_commandProcessor = new wxCommandProcessor;
                
                GetProject()->SetModified(TRUE);
                GetProject()->AppendToAddList(GetFullPath());
                
                wxASSERT( m_proxy == NULL );
                
                if (GetNewWindowType() == wbID_DOC_NEW_DIALOG || GetNewWindowType() == wbID_DOC_NEW_PANEL)
                {
                    m_proxy = new wbDialogProxy;
                }
                else if (GetNewWindowType() == wbID_NEW_PROPERTYSHEETDIALOG)
                {
                    m_proxy = new wbPropertySheetDialogProxy;
                }
                else if (GetNewWindowType() == wbID_NEW_WIZARD)
                {
                    m_proxy = new wbWizardProxy;
                }
#if wbUSE_FRAME_EDITOR
                else if (GetNewWindowType() == wbID_NEW_FRAME)
                {
                    m_proxy = new wbFrameProxy;
                }
#endif
#if wbUSE_IPHONE
                else if (GetNewWindowType() == wbID_NEW_IPHONE_FRAME)
                {
                    m_proxy = new wbIPFrameProxy;
                }
#endif
                SetIconName(m_proxy->GetIconName());
                m_proxy->SetDocument(this);
                m_proxy->Create(NULL);
                m_proxy->Initialize();
                bool useDialogUnits = FALSE;
                pmGetProjectManager().GetConfig()->Read(wxT("General/UseDialogUnits"), & useDialogUnits);
                SetDialogUnits(useDialogUnits);
                m_proxy->SetPropertyBool(wxT("Dialog units"), useDialogUnits);
                
                if (!dialog.GetBaseClass().IsEmpty())
                {
                    if (m_proxy->GetProperties().FindProperty(wxT("Base class")))
                        m_proxy->SetPropertyString(wxT("Base class"), dialog.GetBaseClass());
                    if (m_proxy->GetProperties().FindProperty(wxT("Window kind")))
                        m_proxy->SetPropertyString(wxT("Window kind"), dialog.GetBaseClass());
                }
                if (!dialog.GetClassName().IsEmpty() && (clientData->m_workingMode != wbWORKING_MODE_XRC))
                    m_proxy->SetPropertyString(wxT("Class"), dialog.GetClassName());
                else
                    m_proxy->SetPropertyString(wxT("Class"), m_proxy->GetPropertyString(wxT("Base class")));

                if (!dialog.GetFilename().IsEmpty())
                    m_proxy->SetPropertyString(wxT("Implementation filename"), dialog.GetFilename());
                if (!dialog.GetHeaderFilename().IsEmpty())
                    m_proxy->SetPropertyString(wxT("Header filename"), dialog.GetHeaderFilename());
                if (!dialog.GetXRCFilename().IsEmpty())
                    m_proxy->SetPropertyString(wxT("XRC filename"), dialog.GetXRCFilename());
                if (!dialog.GetTitle().IsEmpty())
                {
                    m_proxy->SetPropertyString(wxT("Title"), dialog.GetTitle());
                    SetName(dialog.GetTitle());
                }

                if (m_proxy->HasProperty(wxT("Id name")))
                {
                    wxString idName = wxT("ID_") + m_proxy->GetPropertyString(wxT("Class"));
                    idName.MakeUpper();
                    m_proxy->SetPropertyString(wxT("Id name"), idName, false);
                }
                
                // Add the top-level sizer. Will the children be displayed
                // automatically if we create children at this point?
                if (GetNewWindowType() == wbID_DOC_NEW_DIALOG || GetNewWindowType() == wbID_DOC_NEW_PANEL
                    //                || GetNewWindowType() == wbID_NEW_FRAME
                    )
                {
                    wbBoxSizerProxy* topLevelSizerProxy = new wbBoxSizerProxy;
                    topLevelSizerProxy->Create(m_proxy);

#if 0                    
                    // Remove spurious properties
                    // Don't do this, since they reappear on loading anyway.
                    topLevelSizerProxy->GetProperties().DeleteProperty(wxT("wxSHAPED"));
                    topLevelSizerProxy->GetProperties().DeleteProperty(wxT("wxADJUST_MINSIZE"));
                    topLevelSizerProxy->GetProperties().DeleteProperty(wxT("wxFIXED_MINSIZE"));
#endif
                    
                    m_proxy->AddChild(topLevelSizerProxy);

                    wxString baseClassName = m_proxy->GetWindowKind();
                    if (baseClassName == wxT("wxPanel"))
                    {
                        m_proxy->SetPropertyBool(wxT("wxWS_EX_BLOCK_EVENTS"), false, false);
                        m_proxy->SetPropertyBool(wxT("wxCLOSE_BOX"), false, false);
                        m_proxy->SetPropertyBool(wxT("wxSYSTEM_MENU"), false, false);
                        m_proxy->SetPropertyBool(wxT("wxRESIZE_BORDER"), false, false);
                        m_proxy->SetPropertyBool(wxT("wxCAPTION"), false, false);
                    }
                }

                wbElementDescription* def = wxGetApp().GetElementDescriptions().FindDescriptionById(GetNewWindowType());
                if (def)
                    def->ApplyToProxy(m_proxy);
                
                CreateChildDocuments();
            }
            else
                return false;
        }
        else if (GetNewWindowType() == wbID_NEW_APP || GetNewWindowType() == wbID_NEW_IPHONE_APP)
        {
            wbNewAppDialog dialog(pmGetProjectManager().GetCurrentFrame());
            dialog.SetSuggestedNames(GetProject()->GetProjectName());

            if (dialog.ShowModal() == wxID_OK)
            {
                // m_created = wxDateTime::Now(); // Set to current date
                m_commandProcessor = new wxCommandProcessor;

                GetProject()->SetModified(TRUE);
                GetProject()->AppendToAddList(GetFullPath());
                
                wxASSERT( m_proxy == NULL );
                
#if wbUSE_IPHONE
                if (GetNewWindowType() == wbID_NEW_IPHONE_APP)
                    m_proxy = new wbIPAppProxy;
                else
#else
                    m_proxy = new wbAppProxy;                
#endif

                SetIconName(m_proxy->GetIconName());
                m_proxy->SetDocument(this);
                m_proxy->Create(NULL);
                m_proxy->Initialize();

                m_proxy->SetPropertyString(wxT("Class"), dialog.m_appClassName);
                m_proxy->SetPropertyString(wxT("Implementation filename"), dialog.m_appClassImplementation);
                m_proxy->SetPropertyString(wxT("Header filename"), dialog.m_appClassHeader);
                SetName(dialog.m_appClassName);
            }
            else
                return false;
        }
        else if (GetNewWindowType() == wbID_NEW_TOP_LEVEL_CLASS)
        {
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(GetProject());

            wbNewDialog dialog(dialogModule->GetApplicationKindForProject(GetProject()), GetNewWindowType(), clientData->m_workingMode, pmGetProjectManager().GetCurrentFrame(), -1,
                        caption);
            if (dialog.ShowModal() == wxID_OK)
            {
                // m_created = wxDateTime::Now(); // Set to current date
                wxASSERT( m_proxy == NULL );

                wbElementDescription* def = wxGetApp().GetElementDescriptions().FindDescription(dialog.GetBaseClass());

                if (def)
                    m_proxy = dialogModule->CreateProxyForId(def->GetId(), NULL);
                if (!m_proxy)
                {
                    wxMessageBox(_("Sorry, could not create this element."), _("Element Creation Problem"), wxOK|wxICON_INFORMATION);

                    return false;
                }
                
                m_commandProcessor = new wxCommandProcessor;
                
                GetProject()->SetModified(TRUE);
                GetProject()->AppendToAddList(GetFullPath());
                
                SetIconName(m_proxy->GetIconName());
                m_proxy->SetDocument(this);
                m_proxy->Create(NULL);
                m_proxy->Initialize();
                bool useDialogUnits = FALSE;
                pmGetProjectManager().GetConfig()->Read(wxT("General/UseDialogUnits"), & useDialogUnits);
                SetDialogUnits(useDialogUnits);
                m_proxy->SetPropertyBool(wxT("Dialog units"), useDialogUnits);
                m_proxy->SetPropertyBool(wxT("External implementation"), false, false);
                m_proxy->SetPropertyBool(wxT("Separate files"), true, false);
                
                if (!dialog.GetBaseClass().IsEmpty())
                {
                    if (m_proxy->GetProperties().FindProperty(wxT("Base class")))
                        m_proxy->SetPropertyString(wxT("Base class"), dialog.GetBaseClass());
                    if (m_proxy->GetProperties().FindProperty(wxT("Window kind")))
                        m_proxy->SetPropertyString(wxT("Window kind"), dialog.GetBaseClass());
                }
                if (!dialog.GetClassName().IsEmpty() && (clientData->m_workingMode != wbWORKING_MODE_XRC))
                    m_proxy->SetPropertyString(wxT("Class"), dialog.GetClassName());
                else
                    m_proxy->SetPropertyString(wxT("Class"), m_proxy->GetPropertyString(wxT("Base class")));

                if (!dialog.GetFilename().IsEmpty())
                    m_proxy->SetPropertyString(wxT("Implementation filename"), dialog.GetFilename());
                if (!dialog.GetHeaderFilename().IsEmpty())
                    m_proxy->SetPropertyString(wxT("Header filename"), dialog.GetHeaderFilename());
                if (!dialog.GetXRCFilename().IsEmpty())
                    m_proxy->SetPropertyString(wxT("XRC filename"), dialog.GetXRCFilename());
                if (!dialog.GetTitle().IsEmpty())
                {
                    // m_proxy->SetPropertyString(wxT("Title"), dialog.GetTitle());
                    SetName(dialog.GetTitle());
                }

                if (m_proxy->HasProperty(wxT("Id name")))
                {
                    wxString idName = wxT("ID_") + m_proxy->GetPropertyString(wxT("Class"));
                    idName.MakeUpper();
                    m_proxy->SetPropertyString(wxT("Id name"), idName, false);
                }

                CreateChildDocuments();
            }
            else
                return false;
        }
        else
        {
            if (GetNewWindowType() == wbID_NEW_STANDALONE_MENU)
            {
                m_proxy = new wbStandaloneMenuProxy;
                m_commandProcessor = new wxCommandProcessor;
            }
            else if (GetNewWindowType() == wbID_NEW_STANDALONE_MENUBAR)
            {
                m_proxy = new wbStandaloneMenuBarProxy;
                m_commandProcessor = new wxCommandProcessor;
            }
            SetIconName(m_proxy->GetIconName());
            m_proxy->SetDocument(this);
            m_proxy->Create(NULL);
            m_proxy->Initialize();
        }        
            
        // Save the empty file to mark the fact we've allocated ourselves
        // this filename
        SetModified(TRUE);
        SetLoaded(TRUE);
        Save();

        // All configurations will be out of date now
        wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
        dialogModule->SetMakefileDirty(GetProject(), NULL, true, true);

        return TRUE;
    }
    else
    {
        // m_created = wxDateTime::Now(); // Set to current date

        if (!m_commandProcessor)
            m_commandProcessor = new wxCommandProcessor;
        
        GetProject()->SetModified(TRUE);
        GetProject()->AppendToAddList(GetFullPath());
        
        if (!m_proxy)
        {
            if (GetNewWindowType() == wbID_DOC_NEW_DIALOG || GetNewWindowType() == wbID_DOC_NEW_PANEL)
            {
                m_proxy = new wbDialogProxy;
            }
            else if (GetNewWindowType() == wbID_NEW_PROPERTYSHEETDIALOG)
            {
                m_proxy = new wbPropertySheetDialogProxy;
            }
            else if (GetNewWindowType() == wbID_NEW_WIZARD)
            {
                m_proxy = new wbWizardProxy;
            }
#if wbUSE_FRAME_EDITOR
            else if (GetNewWindowType() == wbID_NEW_FRAME)
            {
                m_proxy = new wbFrameProxy;
            }
#endif
#if wbUSE_IPHONE
            else if (GetNewWindowType() == wbID_NEW_IPHONE_FRAME)
            {
                m_proxy = new wbIPFrameProxy;
            }
#endif
            else if (GetNewWindowType() == wbID_NEW_STANDALONE_MENU)
            {
                m_proxy = new wbStandaloneMenuProxy;
            }
            else if (GetNewWindowType() == wbID_NEW_STANDALONE_MENUBAR)
            {
                m_proxy = new wbStandaloneMenuBarProxy;
            }
            else if (GetNewWindowType() == wbID_NEW_APP)
            {
                m_proxy = new wbAppProxy;
            }
#if wbUSE_IPHONE
            else if (GetNewWindowType() == wbID_NEW_IPHONE_APP)
            {
                m_proxy = new wbIPAppProxy;
            }
#endif
            wxASSERT( m_proxy != NULL );
            if (m_proxy)
            {
                SetIconName(m_proxy->GetIconName());
                m_proxy->SetDocument(this);
                m_proxy->Create(NULL);
                m_proxy->Initialize();
            }
        }
        
        // Save the empty file to mark the fact we've allocated ourselves
        // this filename
        SetModified(TRUE);
        SetLoaded(TRUE);
        Save();

        // All configurations will be out of date now
        wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
        dialogModule->SetMakefileDirty(GetProject(), NULL, true, true);

        return TRUE;
    }
    
    return TRUE;
}

// Remove the file from disk
bool wbDialogDocument::RemoveFile()
{
    GetProject()->AppendToDeleteList(GetFullPath());
    return TRUE;
}

// Delete a document
bool wbDialogDocument::DeleteDocument(int flags)
{
    // Without DestroyElements, we leak a lot of
    // event handlers.
    DestroyElements(GetProxy());
#if wbUSE_VARIABLE_EDITOR
    if (GetViewableDocument() && GetViewableDocument()->GetView())
    {
        wbDialogView* view = wxDynamicCast(GetViewableDocument()->GetView(), wbDialogView);
        if (view->GetVariableEditor()->GetDocument() == this)
        {
            view->GetVariableEditor()->SetDocument(NULL);
            view->GetVariableEditor()->UpdateView();
        }
        // TODO: clear text editors?
        view->SetCurrentDocumentWithSeparateFiles(NULL);
    }
#endif
#if wbUSE_EVENT_EDITOR
    if (GetViewableDocument() && GetViewableDocument()->GetView())
    {
        wbDialogView* view = wxDynamicCast(GetViewableDocument()->GetView(), wbDialogView);
        if (view->GetEventEditor()->GetDocument() == this)
        {
            view->GetEventEditor()->SetDocument(NULL);
            view->GetEventEditor()->UpdateView();
        }
    }
#endif
    if (GetViewableDocument() == this && GetProject())
    {
        // All configurations will be out of date now
        wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
        dialogModule->SetMakefileDirty(GetProject(), NULL, true, true);
    }

    return pmDocument::DeleteDocument(flags);
}

// Save document to file, if necessary.
bool wbDialogDocument::Save()
{
    wbDialogView* dialogView = (wbDialogView*) GetViewableDocument()->GetView();

    // TODO: do the sub-documents get Save() called?

    if (GetView())
    {
        GetView()->TransferDataToDocument(this); // doesn't do anything
    }

    // If we're editing this document's source code, sync the files
    // with the view
    if (dialogView && dialogView->GetCurrentDocumentWithSeparateFiles() == this)
    {
        int flags = wbSYNC_STYLE_XRC|wbSYNC_SAVE_IF_TEXT_MODIFIED|wbSYNC_STYLE_LOAD_TEXT|wbSYNC_STYLE_GEN_IF_MODIFIED;

        if (GetEffectiveWorkingMode() != wbWORKING_MODE_XRC)
            flags |= wbSYNC_STYLE_CPP_H;

        dialogView->SyncDocument(this, flags);
    }
    else
    {
        // Must regenerate code if modified, even if it doesn't have a view.
        // This ability is a precursor to being able to regenerate everything
        // in project from menu.
        if (IsModified())
        {
            GenerateCode(false);
        }
    }

    if (GetCommandProcessor())
    {
        if (pmGetProjectManager().GetConfigValueBool(wxT("General/ClearUndoOnSave")))
            GetCommandProcessor()->ClearCommands();
    }

    return true;
}

// Load document from file, if necessary.
bool wbDialogDocument::Load()
{
    return true;
}

/// Add attributes to the index file. If you
/// override this, call the base function first.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
bool wbDialogDocument::EnumerateAttributes(pmVariantArray& attributes)
{
    pmDocument::EnumerateAttributes(attributes);

    if (m_proxy)
    {
        if (GetProxy()->GetParent() == NULL)
        {
            attributes.Add(wxVariant((long) m_baseId, _T("base-id")));
            attributes.Add(wxVariant((bool) m_useIdPrefix, _T("use-id-prefix")));
            attributes.Add(wxVariant(m_idPrefix, _T("id-prefix")));
            attributes.Add(wxVariant((bool) m_useIdSuffix, _T("use-id-suffix")));
            attributes.Add(wxVariant(m_idSuffix, _T("id-suffix")));
            attributes.Add(wxVariant(m_appKind, _T("app-kind")));

            // compatibility only
            m_useXRC = (int) m_workingMode;
            if (m_useXRC > 2)
                m_useXRC = 2;

            attributes.Add(wxVariant((long) m_useXRC, _T("use-xrc")));

            attributes.Add(wxVariant((long) m_workingMode, _T("working-mode")));
        }

        size_t i;
        for (i = 0; i < m_memberVariables.GetCount(); i++)
        {
            wxString name;
            name.Printf(wxT("variable-%d"), (int) i);
            attributes.Add(wxVariant(m_memberVariables[i], name));
        }

#if wbUSE_EVENT_EDITOR
        for (i = 0; i < m_eventHandlers.GetCount(); i++)
        {
            wxString name;
            name.Printf(wxT("event-handler-%d"), (int) i);
            attributes.Add(wxVariant(m_eventHandlers[i], name));
        }
#endif

        if (!m_proxy->GetIdentifier().IsEmpty())
            attributes.Add(wxVariant(m_proxy->GetIdentifier(), wxT("identifier")));

        m_proxy->EnumerateAttributes(attributes);
    }

    attributes.Sort(pmCompareVariants);

    // Now insert the type at the start of the array, since it's important to have it early.

    if (m_proxy)
    {
#if wbUSE_CUSTOM_CONTROLS
        wbCustomCtrlProxy* customCtrlProxy = wxDynamicCast(m_proxy, wbCustomCtrlProxy);
        wbCustomBookProxy* customBookProxy = wxDynamicCast(m_proxy, wbCustomBookProxy);
        if (customCtrlProxy)
        {
            attributes.Insert(wxVariant(wxString(m_proxy->GetClassInfo()->GetClassName()) + wxT(":") + customCtrlProxy->GetCustomControlClassName(),
                _T("proxy-type")), 0);
        }
        else if (customBookProxy)
        {
            attributes.Insert(wxVariant(wxString(m_proxy->GetClassInfo()->GetClassName()) + wxT(":") + customBookProxy->GetCustomControlClassName(),
                _T("proxy-type")), 0);
        }
        else
#endif
        attributes.Insert(wxVariant(m_proxy->GetClassInfo()->GetClassName(), _T("proxy-type")), 0);
    }

    return TRUE;
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool wbDialogDocument::RecogniseAttribute(const wxVariant& attribute)
{
    // Override icon name
    if (attribute.GetName() == wxT("icon-name"))
    {
        return TRUE;
    }

    if (pmDocument::RecogniseAttribute(attribute))
        return TRUE;

    if (attribute.GetName() == _T("proxy-type"))
    {
        wxASSERT( m_proxy == NULL );
        wxString attrValue = attribute.GetString();
        wxString customClassName;

        if (attrValue.Find(wxT(':')) > -1)
        {
            customClassName = attrValue.AfterFirst(wxT(':'));
            attrValue = attrValue.BeforeFirst(wxT(':'));
        }

        m_proxy = (wbProxy*) wxCreateDynamicObject(attrValue);
        wxASSERT( m_proxy != NULL );

        if (!m_proxy)
            return FALSE;

#if wbUSE_CUSTOM_CONTROLS
        wbCustomCtrlProxy* customCtrlProxy = wxDynamicCast(m_proxy, wbCustomCtrlProxy);
        wbCustomBookProxy* customBookProxy = wxDynamicCast(m_proxy, wbCustomBookProxy);
        if (customCtrlProxy)
            customCtrlProxy->SetCustomControlClassName(customClassName);
        if (customBookProxy)
            customBookProxy->SetCustomControlClassName(customClassName);
#endif

        m_proxy->SetDocument(this);
        m_proxy->CreateBasic(NULL);

        // Make the current icon whatever is the current
        // icon, not what's stored in the project file.
        SetIconName(m_proxy->GetIconName());

        return TRUE;
    }
    else if (attribute.GetName() == _T("base-id"))
    {
        m_baseId = attribute.GetLong();
        return TRUE;
    }
    else if (attribute.GetName() == _T("use-id-prefix"))
    {
        m_useIdPrefix = attribute.GetBool();
        return TRUE;
    }
    else if (attribute.GetName() == _T("id-prefix"))
    {
        m_idPrefix = attribute.GetString();
        return TRUE;
    }
    else if (attribute.GetName() == _T("use-id-suffix"))
    {
        m_useIdSuffix = attribute.GetBool();
        return TRUE;
    }
    else if (attribute.GetName() == _T("id-suffix"))
    {
        m_idSuffix = attribute.GetString();
        return TRUE;
    }
    else if (attribute.GetName() == _T("use-xrc"))
    {
        m_useXRC = (int) attribute.GetLong();
        if (m_useXRC)
            m_workingMode = (wbWorkingModeType) m_useXRC;
        return TRUE;
    }
    else if (attribute.GetName() == _T("working-mode"))
    {
        m_workingMode = (wbWorkingModeType) attribute.GetLong();
        return TRUE;
    }
    else if (attribute.GetName().Left(9) == _T("variable-"))
    {
        wxString var = attribute.GetString();
        m_memberVariables.Add(var);
        return TRUE;
    }
    else if (attribute.GetName() == _T("app-kind"))
    {
        m_appKind = attribute.GetString();
        return TRUE;
    }
#if wbUSE_EVENT_EDITOR
    else if (attribute.GetName().Left(14) == _T("event-handler-"))
    {
        wxString var = attribute.GetString();
        m_eventHandlers.Add(var);
        return TRUE;
    }
#endif
#if wbUSE_EVENT_EDITOR
    // Convert old way of doing it to new way
    else if (attribute.GetName() == _T("proxy-Event handler"))
    {
        if (m_proxy && attribute.GetBool())
        {
            // Find what event corresponds to what was the 'standard' event
            wxString oldEventTableMacro = m_proxy->GetEventTableMacro();
            wbEventHandlerInfos* infos = wbEventHandlerInfos::FindOrCreateInfos(m_proxy);
            wbEventHandlerInfo* info = infos->FindInfoByEventTableMacro(oldEventTableMacro);
            if (info)
            {
                wxString idName = m_proxy->GetPropertyString(wxT("Id name"));
                wxString functionName = m_proxy->MakeEventHandlerName(idName, wxT("On"));
                GetEventHandlers().Add(info->GetEventName() + wxT("|") + functionName);
            }
        }
    }
    // Convert old way of doing it to new way
    else if (attribute.GetName() == _T("proxy-Update event handler"))
    {
        if (m_proxy && attribute.GetBool())
        {
            // Find what event corresponds to what was the 'standard' event
            wbEventHandlerInfos* infos = wbEventHandlerInfos::FindOrCreateInfos(m_proxy);
            wbEventHandlerInfo* info = infos->FindInfo(wxT("wxEVT_UPDATE_UI"));
            if (info)
            {
                wxString idName = m_proxy->GetPropertyString(wxT("Id name"));
                wxString functionNameUpdate = m_proxy->MakeEventHandlerName(idName, wxT("OnUpdate"));
                GetEventHandlers().Add(info->GetEventName() + wxT("|") + functionNameUpdate);
            }
        }
    }
#endif
    else if (attribute.GetName() == wxT("identifier"))
    {
        if (m_proxy)
            m_proxy->SetIdentifier(attribute.GetString());
    }
    else
    {
        if (m_proxy)
        {
            return m_proxy->RecogniseAttribute(attribute);
        }
    }

    return FALSE;
}


// Creates a suitable view object for this document.
pmView* wbDialogDocument::CreateViewObject() const
{
    return new wbDialogView;
}

long wbDialogDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
#if 0
    wxString target(str);
    if (flags & pmSEARCH_CASE_INSENS)
        target.MakeLower();

    if (!IsLoaded())
        Load();

    wxString toSearch(m_text); // Cheap operation (reference counting)

    if (flags & pmSEARCH_CASE_INSENS)
        toSearch.MakeLower();

    int ret = toSearch.Find(target); // -1 or index in string
    if (!GetView())
    {
        m_text = wxEmptyString;
        SetLoaded(FALSE);
    }

    return (long) ret;
#endif
    return -1;
}

wxString wbDialogDocument::GetContent()
{
    if (IsModified() && GetView())
        GetView()->TransferDataToDocument(this);

    Load();

    return wxEmptyString;
}


/// Get effective working mode taking into account project settings too
wbWorkingModeType wbDialogDocument::GetEffectiveWorkingMode() const
{
    const wbDialogDocument* topDoc = wxDynamicCast(GetViewableDocument(), wbDialogDocument);
    if (!topDoc)
        topDoc = this;

    wbWorkingModeType mode = GetWorkingMode();

    if (!GetProject())
        return mode;

    if (mode == wbWORKING_MODE_USE_GLOBAL)
    {
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(GetProject());

        return clientData->m_workingMode;
    }
    else
        return mode;
}

static int CompareMemberVariable(const wxString& first, const wxString& second)
{
    wxString varName1, varName2, varDefaultValue1, varDefaultValue2, varType1, varType2, varRootName1, varRootName2, comment1, comment2;
    int accessType1 = 0, accessType2 = 0;
    bool useDataClass1 = false, useDataClass2 = false;
    wbParseMemberVariable(first, varName1, varDefaultValue1, varType1, varRootName1, accessType1, useDataClass1, comment1);
    wbParseMemberVariable(second, varName2, varDefaultValue2, varType2, varRootName2, accessType2, useDataClass2, comment2);

    return wxStrcmp(varName1, varName2);
}

// Sorts the member variables
bool wbDialogDocument::SortMemberVariables()
{
    wxArrayString oldVariables = m_memberVariables;
    m_memberVariables.Sort(& CompareMemberVariable);

    return m_memberVariables != oldVariables;
}

bool wbDialogDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    GenerateHTMLHeading(stream);
#if 0

    if (!IsLoaded())
        Load();

    pmOutputTextAsHTML(stream, m_text);

    if (!GetView())
    {
        SetLoaded(FALSE);
        m_text = wxEmptyString;
    }
#endif

    return TRUE;
}

/// Create a hierarchy of documents corresponding to the
/// proxy items.
bool wbDialogDocument::CreateChildDocuments()
{
    wxASSERT( m_proxy != NULL );

    CreateChildDocuments(m_proxy, this);

    return TRUE;
}

wbDialogDocument* wbDialogDocument::CreateChildDocument(wbProxy* proxy)
{
    wbDialogControlDocument* childDoc = new wbDialogControlDocument(proxy->GetTreeTitle());
    
    childDoc->SetIconName(proxy->GetIconName());
    
    childDoc->SetProject(GetProject());
    childDoc->SetProxy(proxy);
    proxy->SetDocument(childDoc);

    return childDoc;
}

bool wbDialogDocument::CreateChildDocuments(wbProxy* proxy, wbDialogDocument* doc)
{
    wxASSERT( proxy != NULL );

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        if (!childProxy->GetDocument())
        {
            wbDialogDocument* childDoc = CreateChildDocument(childProxy);
            doc->AddChild(childDoc);
        }
        CreateChildDocuments(childProxy, childProxy->GetDocument());

        node = node->GetNext();
    }

    return TRUE;
}

/// Gets the top-level box sizer.
wbSizerProxy* wbDialogDocument::GetTopLevelSizerProxy()
{
    wbDialogDocument* topDoc = wxDynamicCast(GetViewableDocument(), wbDialogDocument);
    wxASSERT (topDoc->GetProxy() != NULL);

    if (!topDoc->GetProxy())
        return NULL;

    return topDoc->GetProxy()->FindTopLevelSizerProxy();
}

/// Gets the top-level proxy.
wbProxy* wbDialogDocument::GetTopLevelProxy()
{
    wbDialogDocument* topDoc = wxDynamicCast(GetViewableDocument(), wbDialogDocument);
    wxASSERT (topDoc->GetProxy() != NULL);

    return topDoc->GetProxy();
}

/// Gets the top-level dialog document
wbDialogDocument* wbDialogDocument::GetTopLevelDialogDocument()
{
    wbDialogDocument* topDoc = wxDynamicCast(GetViewableDocument(), wbDialogDocument);
    return topDoc;
}

bool wbDialogDocument::CanCreateAsChild(wbProxy* parent, wbProxy* child)
{
    if (!parent)
        return FALSE;

    /// Make sure we're looking at the relevant proxy, which might
    /// be an object contained by a custom control.
    wbProxy* parentWithChildren = parent;
    child = child->GetImplementingProxy();
    parent = parent->GetImplementingProxy();
 
#if !wbUSE_ABSOLUTE
    if (parent->IsKindOf(CLASSINFO(wbDialogProxy)))
        return FALSE;
#endif

#if wbUSE_STDDIALOGBUTTONSIZER
    wbStdDialogButtonSizerProxy* parentStdSizer = wxDynamicCast(parent, wbStdDialogButtonSizerProxy);
    if (parentStdSizer)
        return false;
#endif

#if wbUSE_AUI_SUPPORT
    if (parent->GetPropertyBool(wxT("AUI manager")) && child->IsKindOf(CLASSINFO(wbSizerProxy)))
        return false;
#endif

#if wbUSE_FRAME_EDITOR
    if (parent->IsKindOf(CLASSINFO(wbFrameProxy)) && child->IsKindOf(CLASSINFO(wbMenuBarProxy)))
    {
        // Don't duplicate a menubar, or crashes result.
        wbFrameProxy* frame = (wbFrameProxy* ) parent;
        return !frame->GetMenuBarProxy();
    }

    if (parent->IsKindOf(CLASSINFO(wbMenuBarProxy)) && child->IsKindOf(CLASSINFO(wbMenuProxy)))
        return TRUE;

    if (parent->IsKindOf(CLASSINFO(wbMenuBarProxy)) &&
        !child->IsKindOf(CLASSINFO(wbMenuProxy)))
        return FALSE;

    if (parent->IsKindOf(CLASSINFO(wbMenuProxy)))
    {
        if (child->GetClassInfo() == CLASSINFO(wbMenuProxy))
            return FALSE;

        if (child->IsKindOf(CLASSINFO(wbMenuItemProxy)) ||
            child->IsKindOf(CLASSINFO(wbSubmenuProxy)))
            return TRUE;
        else
            return FALSE;
    }

#endif
#if wbUSE_TOOLBAR
    if (parent->IsKindOf(CLASSINFO(wbToolBarProxy)))
    {
        if (
#if 0
           child->IsKindOf(CLASSINFO(wbChoiceProxy)) ||
           child->IsKindOf(CLASSINFO(wbTextCtrlProxy)) ||
           child->IsKindOf(CLASSINFO(wbSpinCtrlProxy)) ||
#endif
           child->IsKindOf(CLASSINFO(wbWindowProxy)) ||
           child->IsKindOf(CLASSINFO(wbToolBarButtonProxy)) ||
           child->IsKindOf(CLASSINFO(wbToolBarSeparatorProxy)))
            return TRUE;
        else
            return FALSE;
    }
#endif

    if (parent->IsKindOf(CLASSINFO(wbSplitterWindowProxy)))
    {
        if (child->IsKindOf(CLASSINFO(wbWindowProxy)))
        {
            if (parentWithChildren->GetChildren().GetCount() > 1)
                return FALSE;
            else
                return TRUE;
        }
        else
            return FALSE;
    }

    if (child->IsKindOf(CLASSINFO(wbWizardPageProxy)))
    {
        if (!parent->IsKindOf(CLASSINFO(wbWizardProxy)))
            return FALSE;
    }

    if (parent->IsKindOf(CLASSINFO(wbWizardProxy)))
    {
        if (!child->IsKindOf(CLASSINFO(wbWizardPageProxy)))
            return FALSE;
    }

    if (parent->IsKindOf(CLASSINFO(wbBookCtrlProxy)) || parent->IsKindOf(CLASSINFO(wbPropertySheetDialogProxy)))
    {
        if (child->IsKindOf(CLASSINFO(wbWindowProxy)) && !child->IsKindOf(CLASSINFO(wbSpacerProxy)))
            return TRUE;
        else
            return FALSE;
    }
    if (parent->IsKindOf(CLASSINFO(wbSpacerProxy)))
        return FALSE;

#if !wbUSE_ABSOLUTE
    if (parent->IsKindOf(CLASSINFO(wbControlProxy)) ||
        parent->IsKindOf(CLASSINFO(wbScrolledWindowProxy)) ||
        (parent->IsKindOf(CLASSINFO(wbPanelProxy)) && (parentWithChildren->GetChildren().GetCount() > 0 || !child->IsKindOf(CLASSINFO(wbSizerProxy)))))
        return FALSE;
#endif

    if (!parent->IsContainer())
        return FALSE;

    return TRUE;
}

/// Returns a paste type if this doc has a preference about how the child doc
/// is pasted
pmPasteType wbDialogDocument::GetPastePreference(pmDocument* childDoc)
{
    wbDialogDocument* childDialogDoc = wxDynamicCast(childDoc, wbDialogDocument);
    wbProxy* thisProxy = GetProxy();
    wbProxy* otherProxy = NULL;
    if (!childDialogDoc || !childDialogDoc->GetProxy() || !thisProxy)
        return pmPASTE_DONT_CARE;
    otherProxy = childDialogDoc->GetProxy();

    if (thisProxy->IsKindOf(CLASSINFO(wbSizerProxy)) && !thisProxy->IsKindOf(CLASSINFO(wbSpacerProxy)))
        return pmPASTE_AS_CHILD;

    return pmPASTE_DONT_CARE;
}

// Add a new control or sizer. This document must be the
// parent for the new element.
bool wbDialogDocument::AddElement(wbProxy* proxy, wbProxy* insertBeforeProxy)
{
    wbDialogDocument* topDoc = wxDynamicCast(GetViewableDocument(), wbDialogDocument);
    wxASSERT( topDoc != NULL );
    if (!topDoc)
    {
        delete proxy;
        return FALSE;
    }

    if (!wxGetApp().GetShareware().IsRegistered())
    {
        if (topDoc->GetDocCount() >= wbRESTRICTION_MAX_DOCS)
        {
            wxString msg;
            msg.Printf(_("Sorry, you need to register to add more than %d elements to a dialog."), wbRESTRICTION_MAX_DOCS);
            wxMessageBox(msg, _("Please register"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());
            delete proxy;
            return FALSE;
        }
    }

    if (!wxGetApp().GetShareware().IsRegistered() && wxGetApp().GetShareware().ShouldNag())
    {
        wxGetApp().Register();
    }

    wbDialogDocument* doc = this;
    pmDocument* insertBefore = insertBeforeProxy ? insertBeforeProxy->GetDocument() : NULL;

    if (!CanCreateAsChild(GetProxy(), proxy))
    {
        // Find the parent for the new element.
        // Don't create more than one child of a wbPanelProxy,
        // since there's only ever one top-level sizer.
        
        insertBefore = pmGetProjectManager().FindNextSibling(doc);
        doc = wxDynamicCast(doc->GetParent(), wbDialogDocument);

        if (!doc || !CanCreateAsChild(doc->GetProxy(), proxy))
        {
            delete proxy;
            return FALSE;
        }
    }

    wxString label(_T("Insert ") + proxy->GetTreeTitle());
    wbDialogDocument* newDoc = topDoc->CreateChildDocument(proxy);

    wxString paletteModuleName(wbStandardAppKind);

    // Set the kind of app this is (what palettes are available, etc.)

    pmProject* project = pmGetProjectManager().GetSelectedProject();
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(project);
    if (clientData)
        paletteModuleName = clientData->GetAppKind();
    newDoc->SetAppKind(paletteModuleName);

    topDoc->GetCommandProcessor()->Submit(
        new wbDialogCommand(label, wbCMD_NEW_ELEMENT, topDoc,
            NULL, newDoc, doc, (pmDocument*) insertBefore));

    return TRUE;
}

/// Deletes the element. This document must be the top-level document.
bool wbDialogDocument::DeleteElement(wbDialogControlDocument* child)
{
    if (child->GetViewableDocument() != this)
        return FALSE;

    // Instead, use wbDialogDocument::Delete
    return child->Delete();
}

/// Can we delete the element?
bool wbDialogDocument::CanDeleteElement(wbDialogControlDocument* child)
{
    if (child->GetViewableDocument() != this)
        return FALSE;

    if (child->GetLocked())
        return FALSE;

    // Let's say we can even delete the top-level sizer.
    // After all, we may wish to replace it, or use
    // absolute positioning.
    return TRUE;
}

/// Creates windows/sizers for all children of this proxy.
bool wbDialogDocument::CreateElements(wbProxy* proxy, bool inEditor)
{
    if (!proxy)
        proxy = GetProxy();
    return proxy->CreateElements(inEditor);
}

/// Clears window/sizer pointers for all children of this proxy.
bool wbDialogDocument::ResetElements(wbProxy* proxy)
{
    if (!proxy)
        proxy = GetProxy();

    return proxy->ResetElements();
}

/// Destroys window/sizer pointers for all children of this proxy.
bool wbDialogDocument::DestroyElements(wbProxy* proxy)
{
    if (!proxy)
        proxy = GetProxy();

    return proxy->DestroyElements();

    return TRUE;
}

void wbDialogDocument::AddPreviewProxy(wbProxy* proxy)
{
    if (!m_previewProxies.Find(proxy))
        m_previewProxies.Append(proxy);
}

void wbDialogDocument::RemovePreviewProxy(wbProxy* proxy)
{
    m_previewProxies.DeleteObject(proxy);
}

wbProxy* wbDialogDocument::GetFirstPreviewProxy()
{
    wxObjectList::compatibility_iterator node = m_previewProxies.GetFirst();
    if (node)
        return (wbProxy*) node->GetData();
    else
        return NULL;
}

void wbDialogDocument::DestroyPreviewProxies()
{
    wxObjectList::compatibility_iterator node = m_previewProxies.GetFirst();
    while (node)
    {
        wxObjectList::compatibility_iterator next = node->GetNext();
        wbWindowProxy* previewProxy = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (previewProxy && previewProxy->GetWindow())
            previewProxy->GetWindow()->Close();

        node = next;
    }
    m_previewProxies.Clear();
}

// Lay out the dialog
void wbDialogDocument::UpdateDialogLayout()
{
    wbDialogDocument* topDoc = wxDynamicCast(GetViewableDocument(), wbDialogDocument);
    wxASSERT( topDoc != NULL );
    if (!topDoc)
        return ;

    wbDialogView* view = wxDynamicCast(topDoc->GetView(), wbDialogView);
    if (!view)
        return;

    if (view->GetDialogScrolledWindow()->GetDialogPanel())
    {
        topDoc->GetProxy()->Layout();

        view->GetDialogScrolledWindow()->GetDialogPanel()->Refresh();
        view->GetDialogScrolledWindow()->PositionPanel();
        view->GetDialogScrolledWindow()->AdjustScrollbarsForPanel();
    }

    // I don't understand why this was needed, especially the selection test
    // which refers to the H tab, so commenting out for now.

#if 0
    // TODO: we should take into account an individual document's
    // is-modified flag. When/how? Loop through all modified files?
    // in which case we'd better not display/load files into view
    // if not the selected doc.

    if (view->GetCPPCodeWindow() && view->GetTopLevelNotebook()->GetSelection() == 1 && topDoc->IsModified())
    {
        int flags = wbSYNC_STYLE_CPP_H|wbSYNC_STYLE_XRC|wbSYNC_STYLE_LOAD_TEXT;
        view->SyncDocument(this, flags);
    }
#endif
}

/// Test dialog
void wbDialogDocument::TestDialog()
{
    wbProxy* topProxy = GetTopLevelProxy();
    topProxy->Preview(NULL);
}

static const char * csquery_xpm[] = {
"12 11 2 1",
"  c None",
". c #000000",
"            ",
"    ....    ",
"   ..  ..   ",
"   ..  ..   ",
"      ..    ",
"     ..     ",
"     ..     ",
"            ",
"     ..     ",
"     ..     ",
"            "};

#include "bitmaps/blanktool.xpm"

class wbXRCTestDialog: public wxDialog
{
  public:
    wbXRCTestDialog(wxWindow* parent, wxWindowID id, const wxString& title,
                    const wxPoint& pos,const wxSize& sz, long style):
        wxDialog(parent, id, title, pos, sz, style)
    {
    }
    
    wbXRCTestDialog() {}

    void OnCloseWindow(wxCloseEvent& event)
    {
        EndModal(wxID_OK);
    }

    DECLARE_EVENT_TABLE()
};

BEGIN_EVENT_TABLE(wbXRCTestDialog, wxDialog)
    EVT_CLOSE(wbXRCTestDialog::OnCloseWindow)
END_EVENT_TABLE()

#if wbUSE_CUSTOM_CONTROLS
extern void wbInitCustomCtrlHandler(wxXmlResource* res);
extern void wbInitCustomBookHandler(wxXmlResource* res);
#endif

/// Test XRC
void wbDialogDocument::TestXRC()
{
    wbDialogView* view = wxDynamicCast(GetView(), wbDialogView);
    if (view)
    {
        wbDialogModuleClientData* clientData = GetProxy()->GetClientData();
        bool tempFile = FALSE;

        // First, load all relevant bitmaps into memory.
        wxArrayString imageFilenames;
        int imageMode = 0;
        GetProxy()->FindAllReferencedImageFilenames(imageFilenames, wbIMAGE_BITMAP|wbIMAGE_ICON);

        if (clientData)
            imageMode = clientData->m_imageMode;

        // Convert all the XPMs
        wxString dummyStr;
        if (imageMode == wbIMAGE_MODE_CONVERT_TO_XPM)
            GetProxy()->GenerateXPMs(imageFilenames, dummyStr, FALSE, imageMode);

        size_t i;
        size_t len = imageFilenames.GetCount();
        for (i = 0; i < len; i++)
        {
            wxString filename = imageFilenames[i];
            if (imageMode == wbIMAGE_MODE_CONVERT_TO_XPM)
            {
                FileUtilities::StripExtension(filename);
                filename += wxT(".xpm");
            }
            if (wxFileExists(filename))
            {
                int imageType = heDetermineImageType(filename);
                if (imageType != -1)
                {
                    wxBitmap bitmap;
                    if (imageType == wxBITMAP_TYPE_ICO)
                    {
                        wxIcon icon(filename);
                        bitmap.CopyFromIcon(icon);
                    }
                    else
                        bitmap.LoadFile(filename, (wxBitmapType) imageType);
                    if (bitmap.Ok())
                    {
                        wxMemoryFSHandler::AddFile(wxFileNameFromPath(filename), bitmap, (wxBitmapType) imageType);
                    }
                    else
                        imageFilenames[i] = wxEmptyString; // Don't try to remove from memory FS
                }
            }
        }

        // Load the cshelp XPM into memory if necessary
        if (GetProxy()->FindWindowById(wxID_CONTEXT_HELP))
        {
            wxBitmap bitmap(csquery_xpm);
            wxMemoryFSHandler::AddFile(wxT("csquery.xpm"), bitmap, wxBITMAP_TYPE_XPM);
        }

        // In case there's no tool on a toolbar button
        wxBitmap blankToolBitmap(blanktool_xpm);
        wxMemoryFSHandler::AddFile(wxT("blanktool.xpm"), blankToolBitmap, wxBITMAP_TYPE_XPM);

        wxString xrcFilename = GetProxy()->GetXRCFilename();
        view->GetXRCCodeWindow()->SetFilename(xrcFilename);
        view->GetXRCCodeWindow()->GetCodeCtrl()->SetReadOnly(FALSE);

        // Generate in final mode
        if (IsModified())
        {
            wxString str = GenerateXRC(FALSE);
            view->GetXRCCodeWindow()->SetText(str);
            view->GetXRCCodeWindow()->GetCodeCtrl()->SetReadOnly(TRUE);
            view->GetXRCCodeWindow()->SetDocument(this);
        }

        // Generate in preview mode
        wxString str = GenerateXRC(TRUE);

        if (xrcFilename.IsEmpty() || !wxFileExists(xrcFilename))
        {
            xrcFilename = wbCreateTempFileName(wxT("xrc"));
            wbWriteText(xrcFilename, str, GetProject(), clientData->m_sourceEncoding, true /* check equality */);
            tempFile = TRUE;
        }

        wxXmlResource* resource = new wxXmlResource(/* 0 */ /* 0 disables encoding converson in Unicode build! */);
        resource->InitAllHandlers();

#if wbUSE_CUSTOM_CONTROLS
        wbInitCustomBookHandler(resource);
        wbInitCustomCtrlHandler(resource);
#endif

        // We really need an Unload, but meanwhile, try to
        // hide errors caused by the old file hanging around
        // and not being found.
        {
            wxLogNull logNull;
            if (!resource->Load(xrcFilename))
            {
                wxMessageBox(_("Sorry, could not reload this XRC file."), _("XRC Dialog Test"), wxOK|wxICON_EXCLAMATION, pmGetProjectManager().GetCurrentFrame());
                delete resource;
                return;
            }
        }

        wxFrame* parent = pmGetProjectManager().GetCurrentFrame();

        wxString resourceName = GetProxy()->GetPropertyString(wxT("Id name"));
        wxString baseClassName = GetProxy()->GetCPPBaseClassName();
        wxString windowKind = GetProxy()->GetWindowKind();
        
        if (GetProxy()->GetClassInfo() == CLASSINFO(wbDialogProxy))
        {
            wxString caption = GetProxy()->GetPropertyString(wxT("Title"));
            wxLogNull logNull;
            if (windowKind == wxT("wxPanel"))
            {
                wbXRCTestDialog dialog(parent, -1, caption, wxDefaultPosition, wxDefaultSize, wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX);
                wxPanel* panel = new wxPanel;
                if (!resource->LoadPanel(panel, & dialog, resourceName))
                {
                    wxMessageBox(_("Sorry, could not load the resource for this dialog."), _("Dialog Preview"), wxICON_INFORMATION|wxOK, pmGetProjectManager().GetCurrentFrame());
                    delete panel;
                }
                else
                {
                    panel->Move(0, 0);
                    bool fitToContent = GetProxy()->GetPropertyBool(_T("Fit to content"));
                    if (fitToContent)
                    {
                        if (panel->GetSizer())
                        {
                            panel->GetSizer()->Fit(panel);
                            wxSize sz = panel->GetSize();
                            dialog.SetClientSize(sz);
                        }
                    }
                    else
                    {
                        wxSize sz(((wbWindowProxy*) GetProxy())->GetSize());
                        panel->SetSize(sz);
                        dialog.SetClientSize(sz);
                    }
                    dialog.ShowModal();
                }
                delete resource;
                resource = NULL;
            }
            else if (windowKind == wxT("wxDialog"))
            {
                wbXRCTestDialog dialog;
                if (!resource->LoadDialog(& dialog, parent, resourceName))
                {
                    wxMessageBox(_("Sorry, could not load the resource for this dialog."), _("Dialog Preview"), wxICON_INFORMATION|wxOK, pmGetProjectManager().GetCurrentFrame());
                }
                else
                {                
                    bool fitToContent = GetProxy()->GetPropertyBool(_T("Fit to content"));
                    if (fitToContent)
                    {
                        if (dialog.GetSizer())
                        {
                            dialog.GetSizer()->Fit(& dialog);
                            dialog.GetSizer()->SetSizeHints(& dialog);
                        }
                    }
                    else
                    {
                        // Should have been done by XRC

                        // wxSize sz(((wbWindowProxy*) GetProxy())->GetSize());
                        // dialog.SetSize(sz);
                    }
                    dialog.ShowModal();
                }
                delete resource;
                resource = NULL;
            }
        }
#if wbUSE_FRAME_EDITOR
        else if (GetProxy()->GetClassInfo() == CLASSINFO(wbFrameProxy))
        {
            wxString caption = GetProxy()->GetPropertyString(wxT("Title"));
            wxLogNull logNull;
            wbPreviewFrame* frame = new wbPreviewFrame;
            if (!resource->LoadFrame(frame, parent, resourceName))
            {
                wxMessageBox(_("Sorry, could not load the resource for this frame."), _("Frame Preview"), wxICON_INFORMATION|wxOK, pmGetProjectManager().GetCurrentFrame());
                frame->Destroy();
            }
            else
            {                
                bool fitToContent = GetProxy()->GetPropertyBool(_T("Fit to content"));
                if (fitToContent)
                {
                    if (frame->GetSizer())
                    {
                        frame->GetSizer()->Fit(frame);
                        frame->GetSizer()->SetSizeHints(frame);
                    }
                }
                else
                {
                    // Should have been done (better) by XRC
                    // wxSize sz(((wbWindowProxy*) GetProxy())->GetSize());
                    // frame->SetSize(sz);
                }
                frame->Show(TRUE);
            }
            delete resource;
            resource = NULL;
        }
#endif
        else if (GetProxy()->GetClassInfo() == CLASSINFO(wbWizardProxy))
        {
            wxLogNull logNull;
            wxWizard dialog;
            if (!resource->LoadObject(& dialog, parent, resourceName, wxT("wxWizard")))
            {
                wxMessageBox(_("Sorry, could not load the resource for this wizard."), _("Wizard Preview"), wxICON_INFORMATION|wxOK, pmGetProjectManager().GetCurrentFrame());
            }
            else
            {
                wxWizardPage* firstPage = NULL;
                wxWindowList::Node* node = dialog.GetChildren().GetFirst();
                while (node)
                {
                // wxWindow* firstWindow = (wxWindow*) firstNode->GetData();

		  // wxWindow* w = (wxWindow*) node->GetData();
                    

                    wxWizardPage* page = wxDynamicCast(node->GetData(), wxWizardPage);
                    if (page)
                    {
                        if (!firstPage)
                            firstPage = page;

                        dialog.GetPageAreaSizer()->Add(page);
                    }

                    node = node->GetNext();
                }
                if (!firstPage)
                {
                    wxMessageBox(_("No first page for this wizard."), _("Wizard Preview"), wxICON_INFORMATION|wxOK, pmGetProjectManager().GetCurrentFrame());
                }
                else
                {
                    dialog.RunWizard(firstPage);
                }
            }
            delete resource;
            resource = NULL;
        }
        
        if (tempFile)
            wxRemoveFile(xrcFilename);

        len = imageFilenames.GetCount();
        for (i = 0; i < len; i++)
        {
            if (!imageFilenames[i].IsEmpty())
            {
                wxString filename = imageFilenames[i];
                if (imageMode == wbIMAGE_MODE_CONVERT_TO_XPM)
                {
                    FileUtilities::StripExtension(filename);
                    filename += wxT(".xpm");
                }
                if (wxFileExists(filename))
                {
                    int imageType = heDetermineImageType(filename);
                    if (imageType != -1)
                    {
                        wxMemoryFSHandler::RemoveFile(wxFileNameFromPath(filename));
                    }
                }
            }
        }

        // Remove the cshelp XPM from memory if necessary
        if (GetProxy()->FindWindowById(wxID_CONTEXT_HELP))
        {
            wxMemoryFSHandler::RemoveFile(wxT("csquery.xpm"));
        }
        wxMemoryFSHandler::RemoveFile(wxT("blanktool.xpm"));
    }
}

// Keep each overwritten output beside its old path so failure leaves a
// recoverable source file. A backup left by an interruption is never reused.
class wbGeneratedFileBackup
{
public:
    explicit wbGeneratedFileBackup(const wxString& path)
        : m_path(path), m_active(false), m_hadFile(false)
    {
    }

    bool Save()
    {
        if (m_path.IsEmpty())
            return true;

        m_backup = m_path + wxT(".dialogblocks-backup");
        if (wxFileExists(m_backup) || wxDirExists(m_backup) ||
            (!wbGetIgnoreReadOnly() && wbIsReadOnly(m_path)))
        {
            wxLogError(_("Cannot protect the existing output %s."), m_path.c_str());
            return false;
        }
        m_hadFile = wxFileExists(m_path);
        if (m_hadFile && !wxRenameFile(m_path, m_backup, false))
        {
            wxLogError(_("Could not back up %s."), m_path.c_str());
            return false;
        }
        m_active = true;
        return true;
    }

    void Finish()
    {
        if (m_active && m_hadFile && !wxRemoveFile(m_backup))
            wxLogWarning(_("The previous output is still available at %s."), m_backup.c_str());
        m_active = false;
    }

    ~wbGeneratedFileBackup()
    {
        if (!m_active)
            return;
        if (m_hadFile)
        {
            if (!wxRenameFile(m_backup, m_path, true))
                wxLogError(_("Could not restore %s. Recover the original from %s."),
                           m_path.c_str(), m_backup.c_str());
        }
        else if (wxFileExists(m_path))
            wxRemoveFile(m_path);
    }

private:
    wxString m_path;
    wxString m_backup;
    bool m_active;
    bool m_hadFile;
};

/// Generate C++ code
bool wbDialogDocument::GenerateCode(bool deleteFiles, bool generateCPP, bool generateXRC)
{
#ifndef __WXGTK__
    wxBusyCursor busy;
#endif

    wbProxy* proxy = GetProxy();
    if (!proxy)
        return false;
    const wxString source = generateCPP ? proxy->GetImplementationFilename() : wxString();
    const wxString header = generateCPP ? proxy->GetHeaderFilename() : wxString();
    wbGeneratedFileBackup sourceBackup(source);
    wbGeneratedFileBackup headerBackup(header);

    if (generateCPP)
    {
        if (deleteFiles && (!sourceBackup.Save() || !headerBackup.Save()))
            return false;

        if (GenerateCPP().IsEmpty() && !source.IsEmpty())
            return false;
        if (GenerateH().IsEmpty() && !header.IsEmpty())
            return false;
    }

    if (generateXRC && GenerateXRC().IsEmpty() && !proxy->GetXRCFilename().IsEmpty())
        return false;

    sourceBackup.Finish();
    headerBackup.Finish();

    // Only discard pending changes once generation has completed.
    if (GetViewableDocument())
        ((wbDialogDocument*) GetViewableDocument())->ClearCodeChanges(proxy);

    SetModified(false);
    return true;
}

/// Generate C++ code for this dialog.
wxString wbDialogDocument::GenerateCPP()
{
    wxString str;
    if (GetProxy())
        str = GetProxy()->GenerateCPP();
    return str;
}

/// Generate header code for this dialog.
wxString wbDialogDocument::GenerateH()
{
    wxString str;
    if (GetProxy())
        str = GetProxy()->GenerateH();
    return str;
}

/// Generate XRC code for this dialog.
wxString wbDialogDocument::GenerateXRC(bool useMemoryFS)
{
    wxString str;
    if (GetProxy())
        str = GetProxy()->GenerateXRC(useMemoryFS);
    return str;
}

/// Returns TRUE if the cut operation succeeded.
bool wbDialogDocument::Cut()
{
    wbDialogDocument* topDoc = wxDynamicCast(GetViewableDocument(), wbDialogDocument);
    if (GetProject())
    {
        GetProject()->SetModified(TRUE);
        if (GetViewableDocument() == this)
        {
            // All configurations will be out of date now
            wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
            dialogModule->SetMakefileDirty(GetProject(), NULL, true, true);
        }
    }
    if (topDoc == this)
    {
        // Can't put it on its own command processor stack,
        // so delete.
        bool success = pmDocument::Cut();
        // this->DeleteDocument(TRUE);

#if wbUSE_INTEGRITY_CHECKER
        wxGetApp().GetIntegrityChecker().AutoCheck();
#endif
        return success;
    }
    else
    {
        topDoc->GetCommandProcessor()->Submit(
            new wbDialogCommand(_T("Cut"), wbCMD_CUT,
            topDoc, this, (wbDialogDocument*) NULL));
    }

    return TRUE;
}

/// Returns TRUE if the cut operation succeeded.
bool wbDialogDocument::Delete()
{
    wbDialogDocument* topDoc = wxDynamicCast(GetViewableDocument(), wbDialogDocument);
    if (GetProject())
    {
        GetProject()->SetModified(TRUE);
        if (GetViewableDocument() == this)
        {
            // All configurations will be out of date now
            wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
            dialogModule->SetMakefileDirty(GetProject(), NULL, true, true);
        }
    }

    if (topDoc == this)
    {
        // Can't put it on its own command processor stack,
        // so delete.
        wxString msg = _("Really delete this element? This operation cannot be undone.");

        if (wxYES == wxMessageBox(msg, _("Delete Element"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame()))
        {
            bool success = pmDocument::Delete();
#if wbUSE_INTEGRITY_CHECKER
            wxGetApp().GetIntegrityChecker().AutoCheck();
#endif
            return success;
        }
        else
            return false;
    }
    else
    {
        topDoc->GetCommandProcessor()->Submit(
            new wbDialogCommand(_T("Delete"), wbCMD_DELETE,
            topDoc, this, (wbDialogDocument*) NULL));
    }

    return TRUE;
}

/// Returns TRUE if the copy operation succeeded.
bool wbDialogDocument::Copy()
{
    return pmDocument::Copy();
}

/// Returns TRUE if the paste operation succeeded.
bool wbDialogDocument::Paste(pmDocument* parent, pmDocument* insertAt)
{
    if (parent->GetProject())
        parent->GetProject()->SetModified(TRUE);
    wbDialogDocument* topDoc = wxDynamicCast(parent->GetViewableDocument(), wbDialogDocument);
    if (topDoc)
    {
        topDoc->GetCommandProcessor()->Submit(new wbDialogCommand(_T("Paste"), wbCMD_PASTE,
            topDoc, NULL, (wbDialogDocument*) this,
            parent, insertAt));
        return TRUE;
    }
    else
    {
        wbProxy* proxy = GetProxy();
        if (proxy && !pmGetProjectManager().GetPasteInDrag())
        {
            // Remove filenames so we don't overwrite existing files
            if (proxy->GetProperties().FindProperty(wxT("Implementation filename")))
                proxy->GetProperties().SetProperty(wxT("Implementation filename"), wxString(wxT("")));
            
            if (proxy->GetProperties().FindProperty(wxT("Header filename")))
                proxy->GetProperties().SetProperty(wxT("Header filename"), wxString(wxT("")));
            
            if (proxy->GetProperties().FindProperty(wxT("XRC filename")))
                proxy->GetProperties().SetProperty(wxT("XRC filename"), wxString(wxT("")));
        }

        
        return pmDocument::Paste(parent, insertAt);
    }

#if 0    
    Attach(parent, insertAt, parent->GetProject());
    pmGetProjectManager().GetTreeCtrl()->EnsureVisible(GetTreeItem());
    return TRUE;
#endif
}

/// Add a code change
void wbDialogDocument::AddCodeChange(wbCodeChange* codeChange)
{
    m_codeChanges.Append(codeChange);
}

/// Clear all code changes without applying them.
void wbDialogDocument::ClearCodeChanges(wbProxy* relevantTo)
{
    if (relevantTo)
    {
        wxObjectList::compatibility_iterator node = m_codeChanges.GetFirst();
        while (node)
        {
            wxObjectList::compatibility_iterator next = node->GetNext();

            wbCodeChange* change = (wbCodeChange*) node->GetData();
            wbProxy* separateFilesAncestor = change->GetProxy()->FindSeparateFilesAncestorProxy();
            if (separateFilesAncestor == relevantTo)
            {
                delete change;
                delete node;
            }

            node = next;
        }
    }
    else
    {
        m_codeChanges.DeleteContents(TRUE);
        m_codeChanges.Clear();
        m_codeChanges.DeleteContents(FALSE);
    }
}

// Count the number of documents in this dialog
int wbDialogDocument::GetDocCount()
{
    wbDialogDocument* topDoc = wxDynamicCast(GetViewableDocument(), wbDialogDocument);
    wxASSERT( topDoc != NULL );
    if (!topDoc)
        return 0;

    int count = 0;
    GetDocCount(topDoc, count);

    return count;
}

void wbDialogDocument::GetDocCount(wbDialogDocument* doc, int& count)
{
    count ++;

    wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
    while (node)
    {
        wbDialogDocument* child = wxDynamicCast(node->GetData(), wbDialogDocument);
        if (child)
        {
            GetDocCount(child, count);
        }
        node = node->GetNext();
    }
}

/*
 * wbDialogControlDocument
 */

IMPLEMENT_DYNAMIC_CLASS(wbDialogControlDocument, wbDialogDocument)

wbDialogControlDocument::wbDialogControlDocument(const wxString& name):
	wbDialogDocument(name)
{
    SetTypeName(_T("dialog-control-document"));
    SetIconName(_T("dialogcontrol"));
    SetViewable(FALSE);
}

wbDialogControlDocument::~wbDialogControlDocument()
{
}

// Init the document
bool wbDialogControlDocument::CreateNewDocument()
{
    // No separate file is associated with a control.

    // m_created = wxDateTime::Now(); // Set to current date
    GetProject()->SetModified(TRUE);
    SetModified(TRUE);
    SetLoaded(TRUE);

    return TRUE;
}

// Remove the file from disk
bool wbDialogControlDocument::RemoveFile()
{
    return TRUE;
}

// Delete a document
bool wbDialogControlDocument::DeleteDocument(int flags)
{
    return pmDocument::DeleteDocument(flags);
}

// Save document to file, if necessary.
bool wbDialogControlDocument::Save()
{
    if (!GetProxy() || !GetProxy()->IsIndependent())
        return true;

    wbDialogDocument* viewableDoc = wxDynamicCast(GetViewableDocument(), wbDialogDocument);
    if (viewableDoc)
    {
        wbDialogView* view = wxDynamicCast(viewableDoc->GetView(), wbDialogView);
        if (view && (view->GetCurrentDocumentWithSeparateFiles() == this))
        {
            int flags = wbSYNC_STYLE_XRC|wbSYNC_SAVE_IF_TEXT_MODIFIED|wbSYNC_STYLE_LOAD_TEXT|wbSYNC_STYLE_GEN_IF_MODIFIED;

            if (GetEffectiveWorkingMode() != wbWORKING_MODE_XRC)
                flags |= wbSYNC_STYLE_CPP_H;

            view->SyncDocument(this, flags);
        }
        else
        {
            // Must regenerate code if modified, even if it doesn't have a view.
            // This ability is a precursor to being able to regenerate everything
            // in project from menu.
            if (IsModified())
            {
                GenerateCode(false);
            }
        }
    }
    
    return true;
}

// Load document from file, if necessary.
bool wbDialogControlDocument::Load()
{
    return TRUE;
}

/// Clone the document.
pmDocument* wbDialogControlDocument::Clone()
{
    wbDialogControlDocument* newDoc = new wbDialogControlDocument(GetName());
    newDoc->CopyObject(*this);
    return newDoc;
}
    
/// Add attributes to the index file. If you
/// override this, call the base function first.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
bool wbDialogControlDocument::EnumerateAttributes(pmVariantArray& attributes)
{
    return wbDialogDocument::EnumerateAttributes(attributes);
}

/// Recognise an attribute read from the index file.
/// It can be useful to store attributes associated with
/// a document in the index file, so the document file itself
/// can remain a text file (for example).
/// If you don't recognise the attribute, pass it to the base function.
bool wbDialogControlDocument::RecogniseAttribute(const wxVariant& attribute)
{
    return wbDialogDocument::RecogniseAttribute(attribute);
}


// Creates a suitable view object for this document.
pmView* wbDialogControlDocument::CreateViewObject() const
{
    return NULL;
}

long wbDialogControlDocument::SearchContent(const wxString& str, long searchFrom, int flags)
{
    wxString target(str);
    if (flags & pmSEARCH_CASE_INSENS)
        target.MakeLower();

    if (!IsLoaded())
        Load();

#if 0
    wxString toSearch(m_text); // Cheap operation (reference counting)

    if (flags & pmSEARCH_CASE_INSENS)
        toSearch.MakeLower();

    int ret = toSearch.Find(target); // -1 or index in string
    if (!GetView())
    {
        SetLoaded(FALSE);
    }

    return (long) ret;
#endif
    return -1;
}

wxString wbDialogControlDocument::GetContent()
{
    if (IsModified() && GetView())
        GetView()->TransferDataToDocument(this);

    Load();

    wxString emptyString;

    return emptyString;
}

bool wbDialogControlDocument::GenerateHTMLBody(wxTextOutputStream& stream, bool localFile)
{
    GenerateHTMLHeading(stream);
#if 0
    if (!IsLoaded())
        Load();

    pmOutputTextAsHTML(stream, m_text);

    if (!GetView())
    {
        SetLoaded(FALSE);
        m_text = wxEmptyString;
    }
#endif
    return TRUE;
}

/*
 * Implements a dialog editing command.
 */

wbDialogCommand::wbDialogCommand(const wxString& name, int cmdId,
        wbDialogDocument *topLevelDoc,
        wbDialogDocument* activeState, wbDialogDocument* savedState,
        pmDocument* parentDoc, pmDocument* insertAtDoc,
        bool ignoreFirstTime): wxCommand(TRUE, name)
{
    wbDialogAction* action = new wbDialogAction(cmdId, topLevelDoc, activeState,
        savedState, parentDoc, insertAtDoc,ignoreFirstTime);
    AddAction(action);
}

wbDialogCommand::wbDialogCommand(const wxString& name, int cmdId,
        wbDialogDocument *topLevelDoc,
        wbDialogDocument* activeState,  wbProperties* properties,
        bool ignoreFirstTime): wxCommand(TRUE, name)
{
    wbDialogAction* action = new wbDialogAction(cmdId, topLevelDoc, activeState,
        properties, ignoreFirstTime);
    AddAction(action);
}

wbDialogCommand::wbDialogCommand(const wxString& name):
    wxCommand(TRUE, name)
{
}

wbDialogCommand::~wbDialogCommand()
{
    DeleteActions();
}

bool wbDialogCommand::Do()
{
    wxObjectList::compatibility_iterator node = m_actions.GetFirst();
    while (node)
    {
        wbDialogAction* action = (wbDialogAction*) node->GetData();

        if (! action->Do() )
            return FALSE;

        node = node->GetNext();
    }
    return true;
}

bool wbDialogCommand::Undo()
{
    wxObjectList::compatibility_iterator node = m_actions.GetLast();
    while (node)
    {
        wbDialogAction* action = (wbDialogAction*) node->GetData();

        if (! action->Undo() )
            return FALSE;

        node = node->GetPrevious();
    }
    return true;
}

void wbDialogCommand::AddAction(wbDialogAction* action)
{
    m_actions.Append(action);
}

void wbDialogCommand::DeleteActions()
{
    wxObjectList::compatibility_iterator node = m_actions.GetFirst();
    while (node)
    {
        wbDialogAction* action = (wbDialogAction*) node->GetData();
        delete action;
        node = node->GetNext();
    }
    m_actions.Clear();
}
    
/*
 * Implements a dialog editing action (1 or more actions makes a command)
 */

wbDialogAction::wbDialogAction(int cmdId,
        wbDialogDocument *topLevelDoc,
        wbDialogDocument* activeState, wbDialogDocument* savedState,
        pmDocument* parentDoc, pmDocument* insertAtDoc,
        bool ignoreFirstTime)
{
    m_topLevelDoc = topLevelDoc;
    m_activeState = activeState;
    m_savedState = savedState;
    m_ignoreThis = ignoreFirstTime;
    m_cmdId = cmdId;
    m_properties = NULL;
    m_parent = parentDoc;
    m_insertAt = insertAtDoc;
    m_project = NULL;
}

wbDialogAction::wbDialogAction(int cmdId,
        wbDialogDocument *topLevelDoc,
        wbDialogDocument* activeState,  wbProperties* properties,
        bool ignoreFirstTime)
{
    m_topLevelDoc = topLevelDoc;
    m_activeState = activeState;
    m_savedState = NULL;
    m_properties = properties;
    m_ignoreThis = ignoreFirstTime;
    m_cmdId = cmdId;
    m_properties = properties;
    m_parent = NULL;
    m_insertAt = NULL;
    m_project = NULL;
}

wbDialogAction::~wbDialogAction()
{
    if (m_savedState)
        delete m_savedState;
    if (m_properties)
        delete m_properties;
}

bool wbDialogAction::Do()
{
    return DoAndUndo(TRUE);
}

bool wbDialogAction::Undo()
{
    return DoAndUndo(FALSE);
}

// Combine Do and Undo into one
bool wbDialogAction::DoAndUndo(bool doCmd)
{
    switch (m_cmdId)
    {
    case wbCMD_CUT:
    case wbCMD_DELETE:
        {
            if (doCmd)
            {
                wxASSERT(m_savedState == NULL);
                wxASSERT(m_activeState != NULL);

                m_project = m_activeState->GetProject();

                wbDialogView* view = wxDynamicCast(m_topLevelDoc->GetView(), wbDialogView);
                if (view)
                {
                    view->ClosePropertyEditorControls();

                    if (view->GetCurrentDocumentWithSeparateFiles() && view->GetCurrentDocumentWithSeparateFiles()->IsDescendant(m_activeState))
                    {
                        view->SwitchSourceFiles(NULL, NULL);
                    }
                }

                if (m_cmdId == wbCMD_CUT)
                {
                    pmDocument* newDoc = m_activeState->DeepClone();
                    
                    // This will delete the old clipboard contents, if any.
                    pmGetProjectManager().ClearClipboard();
                    pmGetProjectManager().SetClipboard(newDoc);
                }
                
                m_parent = m_activeState->GetParent();
                m_insertAt = pmGetProjectManager().FindNextSibling(m_activeState);

                m_activeState->Detach();
                m_savedState = m_activeState;
                m_activeState = NULL;

                wxASSERT (m_project != NULL );
                if (m_project)
                    m_project->SetModified(TRUE);
            }
            else
            {
                wxASSERT(m_savedState != NULL);
                wxASSERT(m_activeState == NULL);

                wxASSERT (m_project != NULL );
                if (m_project)
                    m_project->SetModified(TRUE);
                m_savedState->Attach(m_parent, m_insertAt, m_project);
                m_activeState = m_savedState;
                m_savedState = NULL;
                m_parent = NULL;
                m_insertAt = NULL;
                m_project = NULL;
            }

            m_topLevelDoc->UpdateDialogLayout();
            m_topLevelDoc->SetModified(TRUE);

#if wbUSE_INTEGRITY_CHECKER
            wxGetApp().GetIntegrityChecker().AutoCheck();
#endif
            break;
        }
    case wbCMD_PASTE:
        {
            if (doCmd)
            {
                wxASSERT(m_savedState != NULL);
                wxASSERT(m_activeState == NULL);

                m_savedState->Attach(m_parent, m_insertAt, m_parent->GetProject(), wbATTACH_REALLOCATE_IDENTIFIERS);
                m_activeState = m_savedState;
                m_savedState = NULL;
            }
            else
            {
                wxASSERT(m_savedState == NULL);
                wxASSERT(m_activeState != NULL);

                wbDialogView* view = wxDynamicCast(m_topLevelDoc->GetView(), wbDialogView);
                if (view)
                {
                    view->ClosePropertyEditorControls();
                    if (view->GetCurrentDocumentWithSeparateFiles() && view->GetCurrentDocumentWithSeparateFiles()->IsDescendant(m_activeState))
                    {
                        view->SwitchSourceFiles(NULL, NULL);
                    }
                }

                m_activeState->Detach();
                m_savedState = m_activeState;
                m_activeState = NULL;
            }

            // TODO: only update at end of doing all sub-commands
            m_topLevelDoc->UpdateDialogLayout();
            m_topLevelDoc->SetModified(TRUE);

            wxASSERT (m_topLevelDoc->GetProject() != NULL );
            if (m_topLevelDoc->GetProject())
                m_topLevelDoc->GetProject()->SetModified(TRUE);

#if wbUSE_INTEGRITY_CHECKER
            wxGetApp().GetIntegrityChecker().AutoCheck();
#endif
            break;
        }
    case wbCMD_NEW_ELEMENT:
        {
            wbDialogView* view = wxDynamicCast(m_topLevelDoc->GetView(), wbDialogView);
            if (doCmd)
            {
                wxASSERT(m_savedState != NULL);
                wxASSERT(m_activeState == NULL);

                if (view)
                    view->ClosePropertyEditorControls();

                m_savedState->Attach(m_parent, m_insertAt, m_parent->GetProject());

                // Only called when the user has added an element.
                // It does id allocation for window objects, and must be
                // done _after_ the proxy is attached.
                m_savedState->GetProxy()->Initialize();

                m_activeState = m_savedState;
                m_savedState = NULL;

                pmGetProjectManager().ExpandDocument(pmGetProjectManager().GetTreeCtrl(), m_parent);
                pmGetProjectManager().DisplayDocument(m_activeState);
            }
            else
            {
                wxASSERT(m_savedState == NULL);
                wxASSERT(m_activeState != NULL);

                if (view)
                {
                    view->ClosePropertyEditorControls();
                    if (view->GetCurrentDocumentWithSeparateFiles() && view->GetCurrentDocumentWithSeparateFiles()->IsDescendant(m_activeState))
                    {
                        view->SwitchSourceFiles(NULL, NULL);
                    }
                }

                m_activeState->Detach();
                m_savedState = m_activeState;
                m_activeState = NULL;
            }

            m_topLevelDoc->SetModified(true);
            if (view && view->GetCurrentDocumentWithSeparateFiles())
                view->GetCurrentDocumentWithSeparateFiles()->SetModified(true);

            wxASSERT (m_topLevelDoc->GetProject() != NULL );
            if (m_topLevelDoc->GetProject())
                m_topLevelDoc->GetProject()->SetModified(true);
            m_topLevelDoc->UpdateDialogLayout();
            
#if wbUSE_INTEGRITY_CHECKER
            wxGetApp().GetIntegrityChecker().AutoCheck();
#endif
            break;
        }
    case wbCMD_REPLACE:
        {
            wbDialogView* view = wxDynamicCast(m_topLevelDoc->GetView(), wbDialogView);
            // TODO
            // m_savedState contains the new proxy.
            // m_activeState is the document in question;
            // The proxies get swapped in Do/Undo.
            pmProject* project = m_topLevelDoc->GetProject();
            if (project)
            {
                pmDocument* rootDoc = project->GetProjectRootNode();
                if (rootDoc)
                {
                    if (view)
                        view->ClosePropertyEditorControls();

                    // This deselects the current document, deleting all elements, so we're
                    // free to manipulate the objects.
                    pmGetProjectManager().UndisplayDocument(m_topLevelDoc, NULL);

                    //pmGetProjectManager().DisplayDocument(rootDoc, true);
                    
                    wxASSERT(m_savedState != NULL);
                    wxASSERT(m_activeState != NULL);

                    // Swap proxies.
                    // Take the proxy in m_activeState, unlink it from its children
                    // and parent. Then add in the proxy from m_savedState,
                    // set the previous proxy into m_savedState, and
                    // link in the new proxy.

                    wbProxy* savedProxy = m_savedState->GetProxy();
                    wbProxy* activeProxy = m_activeState->GetProxy();
                    wbProxy* parent = activeProxy->GetParent();

                    // Transfer the children
                    savedProxy->GetChildren().Clear(); // just in case
                    wxObjectList::compatibility_iterator node = activeProxy->GetChildren().GetFirst();
                    while (node)
                    {
                        wbProxy* child = (wbProxy*) node->GetData();
                        wxObjectList::compatibility_iterator next = node->GetNext();
                        savedProxy->AddChild(child);
                        activeProxy->RemoveChild(child);

                        // Restore parent pointer voided by the above
                        child->SetParent(savedProxy);

                        node = next;
                    }

                    if (parent)
                    {
                        // Remove active, insert saved
                        wxObjectList::compatibility_iterator insertBefore = NULL;
                        wbProxy* proxyInsertBefore = NULL;
                        wxObjectList::compatibility_iterator posInParent = parent->GetChildren().Find(activeProxy);
                        if (posInParent)
                        {
                            insertBefore = posInParent->GetNext();
                            if (insertBefore)
                                proxyInsertBefore = (wbProxy*) insertBefore->GetData();
                        }
                        parent->RemoveChild(activeProxy);
                        parent->AddChild(savedProxy, proxyInsertBefore);
                    }

                    // Swap pointers
                    m_activeState->SetProxy(savedProxy);
                    m_savedState->SetProxy(activeProxy);
                    savedProxy->SetDocument(m_activeState);
                    savedProxy->SetParent(parent);
                    activeProxy->SetParent(NULL);
                    activeProxy->SetDocument(NULL);

                    wbGridBagSizerProxy* gridBagSizer = wxDynamicCast(m_activeState->GetProxy(), wbGridBagSizerProxy);
                    if (gridBagSizer)
                    {
                        gridBagSizer->AllocateChildPositions();
                    }

                    m_activeState->GetProxy()->UpdateTreeItem();

                    // Pass the correct icon to the document
                    m_activeState->SetIconName(m_activeState->GetProxy()->GetIconName());

                    pmGetProjectManager().RefreshDocumentIcon(m_activeState);

                    wxASSERT(m_activeState->GetProxy() != NULL);
                    wxASSERT(savedProxy->GetDocument() != NULL);
                                        
                    if (m_topLevelDoc == m_activeState)
                        pmGetProjectManager().DisplayDocument(m_topLevelDoc, true);
                    else
                        pmGetProjectManager().DisplayDocument(m_topLevelDoc, true, m_activeState);
                }
            }

            // View may have been replaced
            view = wxDynamicCast(m_topLevelDoc->GetView(), wbDialogView);

            m_topLevelDoc->SetModified(TRUE);
            if (view && view->GetCurrentDocumentWithSeparateFiles())
                view->GetCurrentDocumentWithSeparateFiles()->SetModified(true);
            wxASSERT (m_topLevelDoc->GetProject() != NULL );
            if (m_topLevelDoc->GetProject())
                m_topLevelDoc->GetProject()->SetModified(TRUE);
            // m_topLevelDoc->UpdateDialogLayout();

#if wbUSE_INTEGRITY_CHECKER
            wxGetApp().GetIntegrityChecker().AutoCheck();
#endif
            break;
        }
    case wbCMD_APPLY_PROPERTY:
        {
            wxASSERT(m_properties != NULL);
            wxASSERT(m_activeState != NULL);

            // TODO: the top-level doc might not be the one with the currently
            // active view, so the property sheet might not be updated correctly.
            wbDialogView* view = wxDynamicCast(m_topLevelDoc->GetView(), wbDialogView);

            // Don't update the proxy and properties editor first time
            // around since it will be done one property at a time
            // initially (and no property editor update required)
            if (!m_ignoreThis)
            {
                // Just swap the saved and current properties.
                wbProperties propsTemp = m_activeState->GetProxy()->GetProperties() ;
                m_activeState->GetProxy()->GetProperties() = (* m_properties);
                (* m_properties) = propsTemp;

                // Apply only those that need applying
                // (those properties in activeState that are not in propsTemp)
                wxObjectList::compatibility_iterator node = m_activeState->GetProxy()->GetProperties().GetList().GetFirst();
                while (node)
                {
                    wbProperty* prop = (wbProperty*) node->GetData();
                    wbProperty* otherProp = propsTemp.FindProperty(prop->GetName());
                    if (otherProp && ((*prop) != (*otherProp)))
                    {
                        m_activeState->GetProxy()->ApplyProperty(prop, otherProp->GetVariant(), TRUE);
                    }
                    node = node->GetNext();
                }

                m_topLevelDoc->UpdateDialogLayout();

                if (view)
                {
                    // Update the property editor view
                    view->GetDialogContainerWindow()->GetPropertyEditor()->UpdateProxy();
                }

            }

            m_topLevelDoc->SetModified(TRUE);
            wxASSERT (m_topLevelDoc->GetProject() != NULL );
            
            if (m_topLevelDoc->GetProject())
                m_topLevelDoc->GetProject()->SetModified(TRUE);
            
            if (view && view->GetCurrentDocumentWithSeparateFiles())
                view->GetCurrentDocumentWithSeparateFiles()->SetModified(true);

#if wbUSE_INTEGRITY_CHECKER
            wxGetApp().GetIntegrityChecker().AutoCheck();
#endif

            m_ignoreThis = FALSE;

            break;
        }
    }
    return TRUE;
}


/*
 * wbDialogView represents a simple text note
 */

IMPLEMENT_DYNAMIC_CLASS(wbDialogView, pmView)

BEGIN_EVENT_TABLE(wbDialogView, pmView)
    EVT_MENU(wxID_UNDO, wbDialogView::OnUndo)
    EVT_MENU(wxID_REDO, wbDialogView::OnRedo)
    EVT_UPDATE_UI(wxID_UNDO, wbDialogView::OnUpdateUndo)
    EVT_UPDATE_UI(wxID_REDO, wbDialogView::OnUpdateRedo)

    EVT_NOTEBOOK_PAGE_CHANGED(-1, wbDialogView::OnTabSelect)
    EVT_AUINOTEBOOK_PAGE_CHANGED(-1, wbDialogView::OnAuiTabSelect)

    EVT_STC_MODIFIED(-1, wbDialogView::OnCodeUpdated)

/*
    EVT_MENU(wxID_CUT, wbDialogView::OnCut)
    EVT_MENU(wxID_COPY, wbDialogView::OnCopy)
    EVT_MENU(wxID_PASTE, wbDialogView::OnPaste)

    EVT_UPDATE_UI(wxID_CUT, wbDialogView::OnUpdateCut)
    EVT_UPDATE_UI(wxID_COPY, wbDialogView::OnUpdateCopy)
    EVT_UPDATE_UI(wxID_PASTE, wbDialogView::OnUpdatePaste)
*/
END_EVENT_TABLE()

bool wbDialogView::m_describeElement = FALSE;
bool wbDialogView::m_showDescriptionWindow = FALSE;

wbDialogView::wbDialogView():
  pmView(_T("Dialog"))
{
    m_dialogScrolledWindow = NULL;
    m_dialogContainerWindow = NULL;
    m_topLevelNotebook = NULL;
    m_codeWindowHeader = NULL;
    m_codeWindowCPP = NULL;
    m_codeWindowXRC = NULL;
    m_noModify = false;
    m_settingPlatform = false;
#if wbUSE_VARIABLE_EDITOR
    m_variableEditor = NULL;
#endif
#if wbUSE_EVENT_EDITOR
    m_eventEditor = NULL;
#endif
    m_currentDocWithSeparateFiles = NULL; 
}

wbDialogView::~wbDialogView()
{
}

bool wbDialogView::UpdateCustomToolBar()
{
#if wbUSE_TOOL_PALETTE
    wxObjectList::compatibility_iterator node = pmGetProjectManager().GetViews().GetFirst();
    while (node)
    {
        pmView* view = (pmView*) node->GetData();
        wbDialogView* dialogView = wxDynamicCast(view, wbDialogView);
        
        if (dialogView && dialogView->GetDialogContainerWindow() && dialogView->GetDialogContainerWindow()->UsingPalette())
            dialogView->GetDialogContainerWindow()->RecreateControlToolBar();
        
        node = node->GetNext();
    }
#endif

    return true;
}

/// Synchronize the H and CPP of this document with disk and text editor,
/// first saving any edits in the text editor, then generating and showing the code.
bool wbDialogView::SyncDocument(wbDialogDocument* doc, int flags)
{
#ifndef __WXGTK__
    wxBusyCursor busy;
#endif

    bool allowCancel = (flags & wbSYNC_ALLOW_CANCEL) != 0;
    bool allowInteraction = (flags & wbSYNC_ALLOW_INTERACTION) != 0;

    wxString sourceFilename = doc->GetProxy()->GetImplementationFilename();
    wxString headerFilename = doc->GetProxy()->GetHeaderFilename();

    bool sourceFileExists = (!sourceFilename.IsEmpty() && wxFileExists(sourceFilename));
    bool headerFileExists = (!headerFilename.IsEmpty() && wxFileExists(headerFilename));

    bool regeneratedCPP = false;
    bool discardEdits = pmGetProjectManager().GetConfigValueBool(wxT("General/ClearUndoOnSave"));

#ifdef __WXDEBUG__
    wxString msg;
    if (flags & wbSYNC_STYLE_MINIMUM_GENERATION)
        msg << wxT("wbSYNC_STYLE_MINIMUM_GENERATION present");
    else
        msg << wxT("wbSYNC_STYLE_MINIMUM_GENERATION *not* present");
    //wxMessageBox(msg);
#endif

    if (flags & wbSYNC_STYLE_DELETE_FILES)
    {
        // We want to regenerate the code from scratch

        if (sourceFileExists)
            wxRemoveFile(sourceFilename);

        if (headerFileExists)
            wxRemoveFile(headerFilename);
    }

    bool modified = doc->IsModified();

    if (flags & wbSYNC_STYLE_CPP_H)
    {
        // Don't try to save saved text if we've told the function
        // to delete the files (in preparation for a clean regeneration)

        if (((flags & wbSYNC_STYLE_DELETE_FILES) == 0) && (flags & wbSYNC_SAVE_IF_TEXT_MODIFIED))
        {
            // Save if modified

            if (!sourceFilename.IsEmpty())
            {
                if (GetCPPCodeWindow()->SaveIfModified(allowInteraction, allowCancel))
                    doc->GetProxy()->SetLastModifiedCPP(wxFileName(sourceFilename).GetModificationTime());
                else
                    return false;
            }

            if (!headerFilename.IsEmpty())
            {
                if (GetHeaderCodeWindow()->SaveIfModified(allowInteraction, allowCancel))
                    doc->GetProxy()->SetLastModifiedH(wxFileName(headerFilename).GetModificationTime());
                else
                    return false;
            }            
        }

        // Now generate code, which will have the side-effect of saving the files
        // (or rather the newly-generated parts) if filenames have been specified.

        {
            if (flags & wbSYNC_STYLE_LOAD_TEXT)
            {
                wbNoModify noModify(this);
                
                GetCPPCodeWindow()->SetDocument(doc);
                int pos = GetCPPCodeWindow()->GetCodeCtrl()->GetCurrentPos() ;
                int filePos = GetCPPCodeWindow()->GetCodeCtrl()->GetFirstVisibleLine();
                
                // We'll make the assumption that if we didn't want modified text to be saved,
                // then we're not reloading text for the same document - it may be a different document,
                // so don't save the file position. TODO: maybe have a separate style for this, or
                // check the document current associated with the control.
                if ((flags & wbSYNC_SAVE_IF_TEXT_MODIFIED) && ((flags & wbSYNC_RESTORE_POSITION) == 0))
                {
                    doc->m_currentImplementationFilePos = filePos;
                    doc->m_currentImplementationCaretPos = pos;
                }

                if ((flags & wbSYNC_STYLE_MINIMUM_GENERATION) && sourceFileExists)
                {
                    GetCPPCodeWindow()->DoLoad(sourceFilename);
                    wxLogNull logNull;
                    doc->GetProxy()->SetLastModifiedCPP(wxFileName(sourceFilename).GetModificationTime());
                }
                else
                {
                    if (modified || ((flags & wbSYNC_STYLE_GEN_IF_MODIFIED) == 0))
                    {
                        wxString str = doc->GenerateCPP();
                        GetCPPCodeWindow()->SetText(str, discardEdits);

                        regeneratedCPP = true;
                    }
                }
                
                GetCPPCodeWindow()->GetCodeCtrl()->ScrollToLine(doc->m_currentImplementationFilePos);
                
                GetCPPCodeWindow()->GetCodeCtrl()->SetSelection(doc->m_currentImplementationCaretPos, doc->m_currentImplementationCaretPos);
                GetCPPCodeWindow()->GetCodeCtrl()->SetCurrentPos(doc->m_currentImplementationCaretPos);
                GetCPPCodeWindow()->SetFilename(sourceFilename);
                if (pmGetProjectManager().GetConfigValueBool(wxT("General/ClearUndoOnSave")))
                    GetCPPCodeWindow()->GetCodeCtrl()->DiscardEdits();
            }
        }

        {
            if (flags & wbSYNC_STYLE_LOAD_TEXT)
            {
                wbNoModify noModify(this);
                
                GetHeaderCodeWindow()->SetDocument(doc);
                int pos = GetHeaderCodeWindow()->GetCodeCtrl()->GetCurrentPos() ;
                int filePos = GetHeaderCodeWindow()->GetCodeCtrl()->GetFirstVisibleLine();
                
                // We'll make the assumption that if we didn't want modified text to be saved,
                // then we're not reloading text for the same document - it may be a different document,
                // so don't save the file position. TODO: maybe have a separate style for this, or
                // check the document current associated with the control.
                if ((flags & wbSYNC_SAVE_IF_TEXT_MODIFIED) && ((flags & wbSYNC_RESTORE_POSITION) == 0))
                {
                    doc->m_currentHeaderFilePos = filePos;
                    doc->m_currentHeaderCaretPos = pos;
                }
                
                if ((flags & wbSYNC_STYLE_MINIMUM_GENERATION) && headerFileExists)
                {
                    GetHeaderCodeWindow()->DoLoad(headerFilename);
                    wxLogNull logNull;
                    doc->GetProxy()->SetLastModifiedH(wxFileName(headerFilename).GetModificationTime());
                }
                else
                {
                    if (modified || ((flags & wbSYNC_STYLE_GEN_IF_MODIFIED) == 0))
                    {
                        wxString str = doc->GenerateH();
                        GetHeaderCodeWindow()->SetText(str, discardEdits);
                    }
                }
                
                GetHeaderCodeWindow()->GetCodeCtrl()->ScrollToLine(doc->m_currentHeaderFilePos);
                
                GetHeaderCodeWindow()->GetCodeCtrl()->SetSelection(doc->m_currentHeaderCaretPos, doc->m_currentHeaderCaretPos);
                GetHeaderCodeWindow()->GetCodeCtrl()->SetCurrentPos(doc->m_currentHeaderCaretPos);
                GetHeaderCodeWindow()->SetFilename(headerFilename);
                if (pmGetProjectManager().GetConfigValueBool(wxT("General/ClearUndoOnSave")))
                    GetHeaderCodeWindow()->GetCodeCtrl()->DiscardEdits();
            }
        }
    }
    else
    {
        GetHeaderCodeWindow()->SetFilename(wxEmptyString);
        GetCPPCodeWindow()->SetFilename(wxEmptyString);
    }

    if (flags & wbSYNC_STYLE_XRC)        
    {
        // At present this should only be done for a top-level dialog,
        // not e.g. a panel with a filename, since we don't have an XRC filename.
        if (doc->GetProxy()->GetProperties().FindProperty(wxT("XRC filename")))
        {
            wxString xrcFilename = doc->GetProxy()->GetXRCFilename();
            GetXRCCodeWindow()->SetFilename(xrcFilename);
            GetXRCCodeWindow()->SetDocument(doc);

            if (flags & wbSYNC_STYLE_LOAD_TEXT)
            {
                wbNoModify noModify(this);
                
                if ((flags & wbSYNC_STYLE_MINIMUM_GENERATION) && wxFileExists(xrcFilename))
                {
                    GetXRCCodeWindow()->GetCodeCtrl()->SetReadOnly(FALSE);
                    GetXRCCodeWindow()->DoLoad(xrcFilename, true /* is XRC */);
                    GetXRCCodeWindow()->GetCodeCtrl()->SetReadOnly(TRUE);
                }
                else
                {
                    // TODO: optimize so we're not generating XRC unnecessarily
                    // E.g. when switching from panel with filenames to panel
                    // with no filenames, switches to generating top-level XRC,
                    // but didn't really need to generate the previous XRC for
                    // the with-filename panel - it doesn't use XRC for just the
                    // panel, it generates XRC only for top-level element.
                    // Also, could have option to suppress XRC generation.

                    if (modified || ((flags & wbSYNC_STYLE_GEN_IF_MODIFIED) == 0))
                    {
                        wbDialogModuleClientData* clientData = doc->GetProxy()->GetClientData();
                        // Regenerate XRC if there's a filename and we're no vetoing 'casual' generation
                        // of XRC (we can suppress it for speed, e.g. if we're not doing XRC at all)
                        if (!clientData || !xrcFilename.IsEmpty() || clientData->m_alwaysGenerateXRC)
                        {
                            wxString str = doc->GenerateXRC();
                            wbNoModify noModify(this);
                            
                            GetXRCCodeWindow()->GetCodeCtrl()->SetReadOnly(FALSE);
                            GetXRCCodeWindow()->SetText(str, discardEdits);
                            GetXRCCodeWindow()->GetCodeCtrl()->SetReadOnly(TRUE);
                        }
                        else
                        {
                            wbNoModify noModify(this);
                            GetXRCCodeWindow()->GetCodeCtrl()->SetReadOnly(FALSE);
                            GetXRCCodeWindow()->SetText(wxEmptyString, discardEdits);
                            GetXRCCodeWindow()->GetCodeCtrl()->SetReadOnly(TRUE);
                        }
                    }
                }
            }
        }
    }
    else
    {
        GetXRCCodeWindow()->SetDocument(doc);
    }

    // We've applied any changes to .h and .cpp,
    // so clear the changes that have applied to this file.

    if (regeneratedCPP && doc->GetViewableDocument())
        ((wbDialogDocument*) doc->GetViewableDocument())->ClearCodeChanges(doc->GetProxy());

    if ((flags & wbSYNC_NO_MODIFIED_RESET) == 0)
        doc->SetModified(false);

    return true;
}


/// Switch to showing the source H and CPP files for the given
/// document
void wbDialogView::SwitchSourceFiles(wbDialogDocument* oldDoc, wbDialogDocument* newDoc)
{
    wbWorkingModeType mode = GetDocument() ? ((wbDialogDocument*) GetDocument())->GetEffectiveWorkingMode() : wbWORKING_MODE_CPP;

    if (oldDoc)
    {
        int flags = wbSYNC_STYLE_XRC|wbSYNC_SAVE_IF_TEXT_MODIFIED|wbSYNC_STYLE_LOAD_TEXT|wbSYNC_STYLE_GEN_IF_MODIFIED;

        if (mode != wbWORKING_MODE_XRC)
            flags |= wbSYNC_STYLE_CPP_H;

        SyncDocument(oldDoc, flags);
    }
    if (newDoc)
    {
        int flags = wbSYNC_STYLE_LOAD_TEXT;
        if (mode != wbWORKING_MODE_XRC)
            flags |= wbSYNC_STYLE_CPP_H;

        // Only need to regenerate XRC if we don't have XRC already displayed by previous doc
        if (!oldDoc || newDoc->IsModified())
            flags |= wbSYNC_STYLE_XRC;

        if (newDoc->IsModified())
            flags |= wbSYNC_STYLE_GEN_IF_MODIFIED;
        else
            flags |= wbSYNC_STYLE_MINIMUM_GENERATION;

        // Restore the text position from the document
        flags |= wbSYNC_RESTORE_POSITION;

        SyncDocument(newDoc, flags);
    }
    SetCurrentDocumentWithSeparateFiles(newDoc);

    if (!newDoc)
    {
        GetCPPCodeWindow()->SetDocument(NULL);
        GetHeaderCodeWindow()->SetDocument(NULL);
        GetXRCCodeWindow()->SetDocument(NULL);
    }
}

// Activate the view.
bool wbDialogView::Activate()
{
    wxASSERT_MSG( (GetContainerWindow() != (pmContainerWindow*) NULL), _T("Container window not found in Activate"));

    pmViewContainerWindow* containerWindow = (pmViewContainerWindow*) m_window;
    containerWindow->Show(TRUE);

    if (!pmGetProjectManager().GetConfigValueBool(wxT("General/UseCompactPalette")))
        containerWindow->ShowHeader(GetDocument()->GetName());

    bool show = FALSE;
    pmGetProjectManager().GetConfigValue(_T("ShowDocToolBar"), show);
    if (m_toolBar)
        m_toolBar->Show(show);

    wbDialogDocument* doc = (wbDialogDocument*) GetDocument();

    m_currentDocWithSeparateFiles = doc;

    // bool isModified = doc->IsModified();

    bool justLoaded = FALSE;
    if (!doc->IsLoaded())
    {
        justLoaded = TRUE;
        doc->Load();
    }

    InitialLoadOrGenerate(doc);

    TransferDataToView(doc);

    bool expandChildren = true;
    pmGetProjectManager().GetConfigValue(wxT("General/ExpandElementsOnSelection"), expandChildren);
    if (expandChildren)
        ExpandAllChildren(doc);

#if wbUSE_VARIABLE_EDITOR
    GetVariableEditor()->SetDocument(doc);
    GetVariableEditor()->UpdateView();
#endif

#if wbUSE_EVENT_EDITOR
    GetEventEditor()->SetDocument(doc);
    GetEventEditor()->UpdateView();
#endif

#if wbUSE_PALETTE_MODULES
    AdjustPalette();
#endif

    if (justLoaded)
        doc->SetModified(false);

    wbDialogModuleClientData* clientData = doc->GetProxy()->GetClientData();
    if (clientData)
    {
        pmFrame* frame = (pmFrame*) wxGetApp().GetTopWindow();
        if (frame->GetFrameToolBar())
        {
#if wbUSE_DIFFERENT_COMBOBOX_FOR_TOOLBAR
            wxChoice* comboBox = wxDynamicCast(frame->GetFrameToolBar()->FindWindow(wbID_PLATFORM_SELECTOR), wxChoice);
            if (comboBox)
            {
                SetSettingPlatform(true);

                if (comboBox->FindString(clientData->GetPlatform()) != wxNOT_FOUND)
                    comboBox->SetStringSelection(clientData->GetPlatform());
                //else
                //    comboBox->SetValue(clientData->GetPlatform());

                SetSettingPlatform(false);
            }
#else
            wxComboBox* comboBox = wxDynamicCast(frame->GetFrameToolBar()->FindWindow(wbID_PLATFORM_SELECTOR), wxComboBox);
            if (comboBox)
            {
                SetSettingPlatform(true);

                if (comboBox->FindString(clientData->GetPlatform()) != wxNOT_FOUND)
                    comboBox->SetStringSelection(clientData->GetPlatform());
                else
                    comboBox->SetValue(clientData->GetPlatform());

                SetSettingPlatform(false);
            }
#endif
        }
    }

    // On Linux, can initialize scrolled horizontally
    if (GetHeaderCodeWindow())
        GetHeaderCodeWindow()->GetCodeCtrl()->ScrollToColumn(0);
    if (GetCPPCodeWindow())
        GetCPPCodeWindow()->GetCodeCtrl()->ScrollToColumn(0);
    if (GetXRCCodeWindow())
        GetXRCCodeWindow()->GetCodeCtrl()->ScrollToColumn(0);
    return TRUE ;
}

// Deactivate the view
bool wbDialogView::Deactivate(bool hideWindows)
{
    wbDialogDocument* doc = wxDynamicCast(GetDocument(), wbDialogDocument);

    if (m_dialogContainerWindow->GetSplitterWindow())
    {
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wxSize sz = m_dialogContainerWindow->GetSplitterWindow()->GetSize();
        int splitterPos = m_dialogContainerWindow->GetSplitterWindow()->GetSashPosition();
        int propertyEditorWindowSize = sz.x - splitterPos;
        dialogModule->SetPropertyEditorWindowSize(propertyEditorWindowSize);
    }

    m_dialogContainerWindow->GetPropertyEditor()->TransferDataFromWindow();
    m_dialogContainerWindow->GetPropertyEditor()->ShowProxy(NULL);

    if (GetHeaderCodeWindow())
    {
        doc->m_currentHeaderFilePos = GetHeaderCodeWindow()->GetCodeCtrl()->GetFirstVisibleLine();
        doc->m_currentHeaderCaretPos = GetHeaderCodeWindow()->GetCodeCtrl()->GetCurrentPos();
    }
    if (GetCPPCodeWindow())
    {
        doc->m_currentImplementationFilePos = GetCPPCodeWindow()->GetCodeCtrl()->GetFirstVisibleLine();
        doc->m_currentImplementationCaretPos = GetCPPCodeWindow()->GetCodeCtrl()->GetCurrentPos();
    }

    // ShowProxy(NULL) may have caused the document to become modified, if the
    // user was in the middle of editing a value, for example.
    if (doc->IsModified() && doc->IsLoaded())
    {
        doc->Save();
        doc->SetModified(FALSE);

        // If we're editing a different document, we must save that too.
        if ((GetCurrentDocumentWithSeparateFiles() != doc) && GetCurrentDocumentWithSeparateFiles())
        {
            GetCurrentDocumentWithSeparateFiles()->Save();
            GetCurrentDocumentWithSeparateFiles()->SetModified(FALSE);
        }
    }

    wbNoModify noModify(this);

    if (GetHeaderCodeWindow())
    {
        GetHeaderCodeWindow()->SetDocument(NULL);
        GetHeaderCodeWindow()->GetCodeCtrl()->SetText(wxEmptyString);
        GetHeaderCodeWindow()->GetCodeCtrl()->DiscardEdits();
    }
    if (GetCPPCodeWindow())
    {
        GetCPPCodeWindow()->SetDocument(NULL);
        GetCPPCodeWindow()->GetCodeCtrl()->SetText(wxEmptyString);
        GetCPPCodeWindow()->GetCodeCtrl()->DiscardEdits();
    }
    if (GetXRCCodeWindow())
    {
        GetXRCCodeWindow()->SetDocument(NULL);
        GetXRCCodeWindow()->GetCodeCtrl()->SetReadOnly(FALSE);
        GetXRCCodeWindow()->GetCodeCtrl()->SetText(wxEmptyString);
        GetXRCCodeWindow()->GetCodeCtrl()->SetReadOnly(TRUE);
    }

#if wbUSE_VARIABLE_EDITOR
    GetVariableEditor()->SetDocument(NULL);
    GetVariableEditor()->UpdateView();
#endif

#if wbUSE_EVENT_EDITOR
    GetEventEditor()->SetDocument(doc);
    GetEventEditor()->UpdateView();
#endif

    if (GetDialogScrolledWindow() && GetDialogScrolledWindow()->GetDialogPanel())
        GetDialogScrolledWindow()->GetDialogPanel()->Show(FALSE);
    doc->DestroyElements();

    m_currentDocWithSeparateFiles = NULL;

    if (hideWindows)
    {
        GetWindow()->Show(FALSE);
    }

    return TRUE;
}

void wbDialogView::AdjustPalette()
{
#if wbUSE_PALETTE_MODULES
    wbDialogDocument* doc = (wbDialogDocument*) GetDocument();

    // Switch to the set of palettes supported by this document.
    GetDialogContainerWindow()->GetPaletteSwitcherCtrl()->SetPaletteNotebookSelection(doc->GetAppKind());

    wxGetApp().GetElementSelectorPanel()->RefreshPanel(doc->GetAppKind(), false /* don't force; may be same toolkit module as before */);
#endif
}

/// Called before undisplay document. If this function returns false,
/// the new document is not displayed.
bool wbDialogView::SaveBeforeUndisplay(pmDocument* WXUNUSED(doc))
{
    return true;
#if 0
    // wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    wbDialogDocument* dialogDoc = GetCurrentDocumentWithSeparateFiles();

    if (dialogDoc)
    {
        int flags = wbSYNC_SAVE_IF_TEXT_MODIFIED|wbSYNC_STYLE_CPP_H|wbSYNC_ALLOW_CANCEL|wbSYNC_ALLOW_INTERACTION|wbSYNC_NO_MODIFIED_RESET;
    
        return SyncDocument(dialogDoc, flags);
    }
    else
        return true;
#endif
}

/// Show the H or CPP file at the given line
void wbDialogView::ShowSourceFile(bool isCPP, int lineNo)
{
    // TODO: may need to switch to the appropriate source file

    wbDialogEditorCodeWindow* codeEditor = isCPP ? GetCPPCodeWindow() : GetHeaderCodeWindow();
    wbCodeEditorCtrl* textCtrl = codeEditor->GetCodeCtrl();

    GetTopLevelNotebook()->SetSelection(isCPP ? 2 : 1);

    if (lineNo > -1)
    {
        textCtrl->GotoLine(lineNo);
        
        // Now adjust so that the line in question
        // is the line at the top of the window.
        int firstVisibleLine = textCtrl->GetFirstVisibleLine();
        if (firstVisibleLine < lineNo)
        {
            textCtrl->LineScroll(0, lineNo - firstVisibleLine);
        }

        textCtrl->SetSelection(textCtrl->PositionFromLine(lineNo), textCtrl->GetLineEndPosition(lineNo));

    }
    textCtrl->SetFocus();
}


/// Expand all children
void wbDialogView::ExpandAllChildren(wbDialogDocument* doc)
{
    if (doc->GetChildren().GetCount() > 0 && doc->GetTreeItem().IsOk())
    {
        pmGetProjectManager().GetTreeCtrl()->Expand(doc->GetTreeItem());

        wxObjectList::compatibility_iterator node = doc->GetChildren().GetFirst();
        while (node)
        {
            wbDialogDocument* child = wxDynamicCast(node->GetData(), wbDialogDocument);
            if (child)
            {
                ExpandAllChildren(child);
            }
            node = node->GetNext();
        }
    }
}

/// Called when a child document is shown.
void wbDialogView::ShowChildDocument(pmDocument* childDoc)
{
    wbDialogDocument* doc = wxDynamicCast(childDoc, wbDialogDocument);
    if (doc && doc->GetProxy())
    {
#if wbUSE_TOOL_PALETTE
        wxString paletteToShow = doc->GetProxy()->GetPalettePageToSelect();
        if (!paletteToShow.IsEmpty())
            m_dialogContainerWindow->ShowPalette(paletteToShow);
#endif
        m_dialogContainerWindow->GetPropertyEditor()->ShowProxy(doc->GetProxy());
        // Give the ancestor proxies a chance to do something,
        // e.g. a notebook showing the correct tab
        wbProxy* parent = doc->GetProxy()->GetParent();
        wbProxy* childProxy = doc->GetProxy();
        while (parent)
        {
            parent->OnShowChild(childProxy);
            childProxy = parent;
            parent = parent->GetParent();
        }

        if (GetDialogScrolledWindow()->GetDialogPanel())
            GetDialogScrolledWindow()->GetDialogPanel()->Refresh();

        if (doc->GetProxy()->IsIndependent())
        {
#if wbUSE_VARIABLE_EDITOR
            GetVariableEditor()->SetDocument(doc);
            GetVariableEditor()->UpdateView();
#endif
        }

        wbProxy* separateFilesProxy = doc->GetProxy()->FindSeparateFilesAncestorProxy();
        wbDialogDocument* currentDoc = GetCurrentDocumentWithSeparateFiles();
        if (separateFilesProxy && separateFilesProxy->GetDocument() &&
            (separateFilesProxy->GetDocument() != currentDoc))
        {
            // Load/generate code for this document
            SwitchSourceFiles(currentDoc, separateFilesProxy->GetDocument());
        }

#if wbUSE_EVENT_EDITOR
        GetEventEditor()->SetDocument(doc);
        GetEventEditor()->UpdateView();
#endif
    }
}

// Save any data from the view to the document. This may only be needed
// if the view contains data not yet in the document, e.g. a text control.
bool wbDialogView::TransferDataToDocument(pmDocument* doc)
{
    return TRUE;
}

// Load any data from the document to the view. This may only be needed
// if the document contains data not yet in the view, e.g. a text control.
bool wbDialogView::TransferDataToView(pmDocument* doc)
{
    wbNoModify noModify(this);
    wbDialogDocument* dialogDoc = wxDynamicCast(doc, wbDialogDocument);
    dialogDoc->CreateElements();

    // Fit around the elements
    dialogDoc->UpdateDialogLayout();

    if (GetDialogScrolledWindow()->GetDialogPanel())
        GetDialogScrolledWindow()->GetDialogPanel()->Show(TRUE);

    return TRUE;
}

// Delete and recreate elements
bool wbDialogView::RefreshElements()
{
    wbNoModify noModify(this);
    wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
    dialogDoc->DestroyElements();
    dialogDoc->CreateElements();

    // Fit around the elements
    dialogDoc->UpdateDialogLayout();

    if (GetDialogScrolledWindow()->GetDialogPanel())
        GetDialogScrolledWindow()->GetDialogPanel()->Show(TRUE);

    return TRUE;
}


// Create the necessary windows for this view
bool wbDialogView::CreateWindows(pmContainerWindow* container)
{
    wbNoModify noModify(this);
    // wxSize winSize = container->GetSize();
    // wxLogDebug("Container size = %d, %d", winSize.x, winSize.y);
    
    wxASSERT_MSG( (m_window == NULL), _T("Window already exists for wbDialogView"));
    wxASSERT_MSG( (m_toolBar == NULL), _T("Toolbar already exists for wbDialogView"));

    pmViewContainerWindow* viewContainer = new pmViewContainerWindow(container, -1,
        wxPoint(-100, -100),
        // Try to ensure window sizes don't get too small
        // because I suspect Xlib crashes due to this
#ifdef __WXGTK__
        wxSize(400, 100),
#else
        wxSize(100, 100),
#endif
        wxCLIP_CHILDREN|wxNO_BORDER);
    m_window = viewContainer;
    viewContainer->SetView(this);

    if (pmGetProjectManager().GetConfigValueBool(wxT("General/UseCompactPalette")))
        viewContainer->HideHeader();

    // TODO: investigate why starting with a large notebook width doesn't allow it
    // to contract back to a reasonable size on Unix and Mac

    if (pmGetProjectManager().GetConfigValueBool(wxT("General/UseCompactPalette")))
    {
        m_topLevelNotebook = new wbGenericNotebook(new wxAuiNotebook(viewContainer, -1, wxDefaultPosition,
#if !defined(__WXMSW__)
            wxSize(600, 300), wxNB_TOP|wxNO_BORDER));
#else
            wxSize(1500, 300), wxNB_TOP|wxNO_BORDER));
#endif
        // Only gains about 2 pixels on Windows, so not really worth shrinking the size.
        // However, on Linux, AUI tabs take less space than regular notebooks.
#ifdef __WXGTK__
        wxFont normalFont(*wxNORMAL_FONT);
        normalFont.SetPointSize(normalFont.GetPointSize() - 2);
        m_topLevelNotebook->GetAuiNotebook()->SetFont(normalFont);
#endif
    }
    else
    {
        m_topLevelNotebook = new wbGenericNotebook(new wxNotebook(viewContainer, -1, wxDefaultPosition,
#if !defined(__WXMSW__)
                        wxSize(600, 300), wxNB_TOP));
            //            wxSize(200, 200), wxNB_TOP));
#else
            wxSize(1500, 300), wxNB_TOP));
#endif
    }
    m_topLevelNotebook->GetWindow()->SetMinSize(wxSize(10, 10));

    m_dialogContainerWindow = new wbDialogEditorContainerWindow(m_topLevelNotebook->GetWindow(), -1, wxDefaultPosition, wxSize(1500, 300), wxNO_BORDER);
    m_dialogScrolledWindow = m_dialogContainerWindow->GetScrolledWindow();
    viewContainer->SetContainerClientWindow(m_topLevelNotebook->GetWindow());
    m_codeWindowHeader = new wbDialogEditorCodeWindow(
#if wbUSE_EDITOR_SETTINGS
        wxT("C++"),
#else
        wbLANG_CPP,
#endif
        m_topLevelNotebook->GetWindow(), -1, wxDefaultPosition,
        wxSize(100, 100), wxNO_BORDER);
    m_codeWindowCPP = new wbDialogEditorCodeWindow(
#if wbUSE_EDITOR_SETTINGS
        wxT("C++"),
#else
        wbLANG_CPP,
#endif
        m_topLevelNotebook->GetWindow(), -1, wxDefaultPosition,
        wxSize(100, 100), wxNO_BORDER);
    m_codeWindowXRC = new wbDialogEditorCodeWindow(
#if wbUSE_EDITOR_SETTINGS
        wxT("XRC"),
#else
        wbLANG_HTML,
#endif
        m_topLevelNotebook->GetWindow(), -1, wxDefaultPosition,
        wxSize(100, 100), wxNO_BORDER);
#if wbUSE_VARIABLE_EDITOR
    m_variableEditor = new wbVariableEditorPanel(m_topLevelNotebook->GetWindow(), -1, wxDefaultPosition,
        wxSize(100, 100), wxNO_BORDER|wxTAB_TRAVERSAL);
#endif
#if wbUSE_EVENT_EDITOR
    m_eventEditor = new wbEventHandlerEditor(m_topLevelNotebook->GetWindow(), -1, wxDefaultPosition,
        wxSize(100, 100), wxNO_BORDER|wxTAB_TRAVERSAL);
#endif

    m_topLevelNotebook->AddPage(m_dialogContainerWindow, _T("Editor"), TRUE);
    m_topLevelNotebook->AddPage(m_codeWindowHeader, _T("h"), FALSE);
    m_topLevelNotebook->AddPage(m_codeWindowCPP, _T("cpp"), FALSE);
    m_topLevelNotebook->AddPage(m_codeWindowXRC, _T("xrc"), FALSE);
#if wbUSE_VARIABLE_EDITOR
    m_topLevelNotebook->AddPage(m_variableEditor, _T("Variables"), FALSE);    
#endif
#if wbUSE_EVENT_EDITOR
    m_topLevelNotebook->AddPage(m_eventEditor, _T("Event handlers"), FALSE);    
#endif

    return TRUE;
}

// Destroy the windows for this view
bool wbDialogView::DestroyWindows(pmContainerWindow* container)
{
    if (m_toolBar)
        m_toolBar->Destroy();
    if (m_window)
        m_window->Destroy();
    m_window = (wxWindow*) NULL;
    m_dialogScrolledWindow = NULL;
    m_toolBar = NULL;
    return TRUE;
}

// Set the focus to the main content window
bool wbDialogView::SetFocus()
{
    if (!m_topLevelNotebook)
        return false;

    switch (m_topLevelNotebook->GetSelection())
    {
    case 0:
        if (m_dialogScrolledWindow)
            m_dialogScrolledWindow->SetFocus();
        break;
    case 1:
        GetHeaderCodeWindow()->GetCodeCtrl()->SetFocus();
        break;
    case 2:
        GetCPPCodeWindow()->GetCodeCtrl()->SetFocus();
        break;
    case 3:
        GetXRCCodeWindow()->GetCodeCtrl()->SetFocus();
        break;
    case 4:
        break;
    case 5:
        break;
    default:
        break;
    }
    return TRUE;
}

// Initialize the content-specific toolbar
void wbDialogView::InitToolBar(wxBestToolBar* toolBar)
{
}

// Initially, don't rewrite the source files but just
// load them into the editor windows.
void wbDialogView::InitialLoadOrGenerate(wbDialogDocument* doc)
{
    int flags = wbSYNC_STYLE_XRC|wbSYNC_STYLE_LOAD_TEXT|wbSYNC_RESTORE_POSITION;

    if (doc->GetEffectiveWorkingMode() != wbWORKING_MODE_XRC)
        flags |= wbSYNC_STYLE_CPP_H;

    if (wbDialogDocument::GetInitialGenerate() && !doc->IsModified())
    {
        // Just load files if possible, without generating
        flags |= wbSYNC_STYLE_MINIMUM_GENERATION;
    }

    SyncDocument(doc, flags);
}

// Import, prompting for a file to import.
bool wbDialogView::Import(wxWindow* parent)
{
    return FALSE;
}

/// Intercept text modification
void wbDialogView::OnCodeUpdated(wxStyledTextEvent& event)
{
    // Can't use this since it gets called at
    // all sorts of strange times e.g. during painting
/*
    if (!GetNoModify())
    {
        wxMessageBox(wxT("Modified"));
    }
*/
}

void wbDialogView::OnUndo(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (doc && doc->GetCommandProcessor())
    {
        doc->GetCommandProcessor()->Undo();
    }
}

void wbDialogView::OnRedo(wxCommandEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (doc && doc->GetCommandProcessor())
    {
        doc->GetCommandProcessor()->Redo();
    }
}

void wbDialogView::OnUpdateUndo(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (doc && doc->GetCommandProcessor())
    {
        event.SetText(doc->GetCommandProcessor()->GetUndoMenuLabel());
        event.Enable(doc->GetCommandProcessor()->CanUndo());
    }
    else
        event.Enable(FALSE);
}

void wbDialogView::OnUpdateRedo(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (doc && doc->GetCommandProcessor())
    {
        event.SetText(doc->GetCommandProcessor()->GetRedoMenuLabel());
        event.Enable(doc->GetCommandProcessor()->CanRedo());
    }
    else
        event.Enable(FALSE);
}

/// Intercept Editor/Code tab selection
void wbDialogView::OnTabSelect(wxNotebookEvent& event)
{
    if (m_topLevelNotebook->GetWindow() != event.GetEventObject())
    {
        event.Skip();
        return;
    }

    DoTabSelect(event.GetSelection());
}

/// Intercept Editor/Code tab selection
void wbDialogView::OnAuiTabSelect(wxAuiNotebookEvent& event)
{
    if (m_topLevelNotebook->GetWindow() != event.GetEventObject())
    {
        event.Skip();
        return;
    }

    DoTabSelect(event.GetSelection());
}

/// Do Editor/Code tab selection
void wbDialogView::DoTabSelect(int sel)
{
#if wbUSE_VARIABLE_EDITOR
	ClosePropertyEditorControls();

    // If we select a different tab, make sure we've
    // registered the fact that something may have been
    // edited.
    if (sel != 4)
    {
        if (GetVariableEditor()->GetDocument())
            GetVariableEditor()->TransferDataFromWindow();
    }
#endif
#if wbUSE_EVENT_EDITOR
    // If we select a different tab, make sure we've
    // registered the fact that something may have been
    // edited.
    if (sel != 5)
    {
        if (GetEventEditor()->GetDocument())
            GetEventEditor()->TransferDataFromWindow();
    }
#endif

    if (sel > 0)
    {
        wbDialogDocument* doc = GetCurrentDocumentWithSeparateFiles();

        if (doc->IsModified())
        {
            int flags = wbSYNC_STYLE_XRC|wbSYNC_SAVE_IF_TEXT_MODIFIED|wbSYNC_STYLE_LOAD_TEXT;

            if (doc->GetEffectiveWorkingMode() != wbWORKING_MODE_XRC)
                flags |= wbSYNC_STYLE_CPP_H;

            SyncDocument(doc, flags);
        }
    }
    switch (m_topLevelNotebook->GetSelection())
    {
    case 0:
        if (m_dialogScrolledWindow)
            m_dialogScrolledWindow->SetFocus();
        break;
    case 1:
        GetHeaderCodeWindow()->GetCodeCtrl()->SetFocus();
        break;
    case 2:
        GetCPPCodeWindow()->GetCodeCtrl()->SetFocus();
        break;
    case 3:
        GetXRCCodeWindow()->GetCodeCtrl()->SetFocus();
        break;
    case 4:
        break;
    case 5:
        break;
    default:
        break;
    }
}

// Close any property editor controls if we're editing something
void wbDialogView::ClosePropertyEditorControls()
{
#if wbUSE_VARIABLE_EDITOR
    wbPropertyEditor* propEditor = GetDialogContainerWindow()->GetPropertyEditor();

#if wbUSE_PROPERTYGRID
    propEditor->FinishEditing();
#else

    // Make sure we save any editor being edited
    if (propEditor && propEditor->GetAttributeEditorGrid()->IsCellEditControlEnabled())
        propEditor->GetAttributeEditorGrid()->EnableCellEditControl(FALSE);
#endif
#endif
}

/// Apply the given value to the named property, and notify the
/// proxy object.
/// If the proxy is the one being viewed in the editor, update the editor view.
bool wbDialogView::ApplyPropertyValue(wbProxy* proxy, const wxString& propertyName, const wxVariant& variant)
{
    static bool s_Applying = FALSE;

    if (s_Applying)
        return false;

    wbProperty* property = proxy->GetProperties().FindProperty(propertyName);
    if (!property)
        return false;

    s_Applying = TRUE;

    // Save the old values
    wbProperties* oldProperties = new wbProperties(proxy->GetProperties());

    wxVariant oldValue = property->GetVariant();

    // Apply the new value
    property->GetVariant() = variant;

    // Find a property that needs to be disabled because it is
    // mutually exclusive with this one.
    wbProperty* exclusiveProperty = FindMutuallyExclusiveProperty(proxy, property);
    if (exclusiveProperty)
    {
        wxVariant oldExclusiveValue = exclusiveProperty->GetVariant();

        exclusiveProperty->GetVariant() = (bool) FALSE;
        
        // Don't apply a style recreating the control now, since
        // it will be recreated in the next ApplyProperty.
        proxy->ApplyProperty(exclusiveProperty, oldExclusiveValue, FALSE);
    }
    
    wbApplyValue success = proxy->ApplyProperty(property, oldValue, TRUE);
    
    wbPropertyEditor* editor = GetDialogContainerWindow()->GetPropertyEditor();
    if (editor->GetProxy() == proxy)
        editor->UpdateProxy();

    if (success != wbFAIL)
    {
        proxy->UpdateDialogLayout();
        proxy->Modify();
    
        wbDialogDocument* topDoc = wxDynamicCast(proxy->GetDocument()->GetViewableDocument(), wbDialogDocument);
        wxString menuLabel(_("Change ") + property->GetName());
        
        // This won't do anything first time Do is applied,
        // since we've already done the action for this property.
        // But when we Undo or Redo, the changed properties will be applied.
        if (!topDoc->GetCommandProcessor())
        {
            wxLogError(_("The document for this element is in an inconsistent state.\nPlease check that your hierarchy is valid (no nested top-level elements,\nsuch as a dialog under an application object)."));
        }
        else
        {
            topDoc->GetCommandProcessor()->Submit(
                new wbDialogCommand(menuLabel, wbCMD_APPLY_PROPERTY,
                topDoc, proxy->GetDocument(), oldProperties, TRUE));
        }
    }
    else
    {
        delete oldProperties;
    }

    s_Applying = FALSE;

    return success != wbFAIL;
}

/// Find a mutually exclusive property that is on and should
/// be switched off, when the given property is switched on.
wbProperty* wbDialogView::FindMutuallyExclusiveProperty(wbProxy* proxy, wbProperty* prop)
{
    if (proxy)
        return NULL;

    wxString exclGroupName = prop->GetExclusivityGroupName();
    if (exclGroupName.IsEmpty())
        return NULL;

    wxObjectList::compatibility_iterator node = proxy->GetProperties().GetList().GetFirst();
    while (node)
    {
        wbProperty* prop1 = (wbProperty*) node->GetData();
        if (prop1 != prop)
        {
            if (prop1->GetExclusivityGroupName() == exclGroupName)
            {
                if (prop1->GetVariant().GetType() == _T("bool") &&
                    prop1->GetVariant().GetBool())
                    return prop1;
            }

        }
        node = node->GetNext();
    }
    return NULL;
}

/// Called when the user renames a C++ implementation file
bool wbDialogView::DoRenameImplementationFilename(const wxString& oldName, const wxString& newName, wbDialogDocument* doc)
{
    if (!doc->GetProject())
        return false;

    wxString oldPath(doc->GetProject()->GetFullPath(oldName));
    wxString newPath(doc->GetProject()->GetFullPath(newName));

    if (GetCurrentDocumentWithSeparateFiles() == doc)
    {
        GetCPPCodeWindow()->SaveIfModified(false, false);
        GetCPPCodeWindow()->SetFilename(newPath);

        if (wxFileExists(oldPath))
        {
            wxLogNull logNull;
            //wxCopyFile(oldPath, oldPath + wxT(".bak"));
            if (!wxRenameFile(oldPath, newPath))
            {
                if (wxCopyFile(oldPath, newPath))
                    wxRemoveFile(oldPath);
            }
        }
    }

    return true;
}

/// Called when the user renames a C++ header file
bool wbDialogView::DoRenameHeaderFilename(const wxString& oldName, const wxString& newName, wbDialogDocument* doc)
{
    if (!doc->GetProject())
        return false;

    wxString oldPath(doc->GetProject()->GetFullPath(oldName));
    wxString newPath(doc->GetProject()->GetFullPath(newName));

    if (GetCurrentDocumentWithSeparateFiles() == doc)
    {
        GetHeaderCodeWindow()->SaveIfModified(false, false);
        GetHeaderCodeWindow()->SetFilename(newPath);

        if (wxFileExists(oldPath))
        {
            //wxCopyFile(oldPath, oldPath + wxT(".bak"));
            wxLogNull logNull;
            if (!wxRenameFile(oldPath, newPath))
            {
                if (wxCopyFile(oldPath, newPath))
                    wxRemoveFile(oldPath);
            }
        }
    }

    return true;
}

/// Called when the user renames an XRC header file
bool wbDialogView::DoRenameXRCFilename(const wxString& oldName, const wxString& newName, wbDialogDocument* doc)
{
    if (!doc->GetProject())
        return false;

    wxString oldPath(doc->GetProject()->GetFullPath(oldName));
    wxString newPath(doc->GetProject()->GetFullPath(newName));

    if (GetCurrentDocumentWithSeparateFiles() == doc)
    {
        GetXRCCodeWindow()->SaveIfModified(false, false);
        GetXRCCodeWindow()->SetFilename(newPath);

        if (wxFileExists(oldPath))
        {
            //wxCopyFile(oldPath, oldPath + wxT(".bak"));
            wxLogNull logNull;
            if (!wxRenameFile(oldPath, newPath))
            {
                if (wxCopyFile(oldPath, newPath))
                    wxRemoveFile(oldPath);
            }
        }
    }

    return true;
}

/*
 * wbDialogTemplate class
 *
 */

IMPLEMENT_CLASS(wbDialogTemplate, pmDocumentTemplate)

wbDialogTemplate::wbDialogTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pmDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, false)
{
}

bool wbDialogTemplate::CanPasteNewFromClipboard()
{
    bool canPaste = FALSE;
#if 0
    if (wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
        {
            canPaste = TRUE;
        }
        wxTheClipboard->Close();
    }
#endif
    return canPaste;
}

pmDocument* wbDialogTemplate::PasteNewFromClipboard()
{
    pmDocument* doc = (pmDocument*) NULL;
    return doc;
}

/// Override to prevent an invalid hierarchy being created
bool wbDialogTemplate::CanCreateAsChild(pmDocument* parentDoc, pmDocument* WXUNUSED(doc), const wxString& WXUNUSED(title), const wxString& WXUNUSED(displayName), wxString& errMsg)
{
    wbDialogDocument* dialogParentDocument = wxDynamicCast(parentDoc, wbDialogDocument);
    if (dialogParentDocument)
    {
        errMsg = _("Sorry, a top-level element cannot be a child of another element.");
        return false;
    }

    return true;
}

/*
 * wbDialogControlTemplate class
 *
 */

IMPLEMENT_CLASS(wbDialogControlTemplate, pmDocumentTemplate)

wbDialogControlTemplate::wbDialogControlTemplate(wxClassInfo* docInfo, wxClassInfo* viewInfo, const wxString& displayName,
        const wxString& typeName, const wxString& defaultExtension):
    pmDocumentTemplate(docInfo, viewInfo, displayName, typeName, defaultExtension, FALSE)
{
}

bool wbDialogControlTemplate::CanPasteNewFromClipboard()
{
    bool canPaste = FALSE;
    return canPaste;
}

pmDocument* wbDialogControlTemplate::PasteNewFromClipboard()
{
    pmDocument* doc = (pmDocument*) NULL;
    return doc;
}

/// Override to prevent an invalid hierarchy being created
bool wbDialogControlTemplate::CanCreateAsChild(pmDocument* parentDoc, pmDocument* doc, const wxString& title, const wxString& displayName, wxString& errMsg)
{
    return true;
}

///// wbEditorPanelHelper begin

wbEditorPanelHelper::~wbEditorPanelHelper()
{
#if wbUSE_AUI_SUPPORT
    AuiUninit();
#endif
}

void wbEditorPanelHelper::Init()
{
    m_window = NULL;
    m_proxy = NULL;
#if wbUSE_AUI_SUPPORT
    m_auiInitialized = false;
    m_auiManager = NULL;
#endif
}

void wbEditorPanelHelper::DrawSelection()
{
    if (!m_window)
        return;

    wxClientDC dc(m_window);
    m_window->PrepareDC(dc);
    DrawSelection(dc);
}

void wbEditorPanelHelper::DrawRectangle(wxDC& dc, wbProxy* proxy)
{
    if (!m_window)
        return;

    wxRect rect = proxy->GetRect();

    if (proxy->IsKindOf(CLASSINFO(wbWindowProxy)))
    {
        wbWindowProxy* windowProxy = wxDynamicCast(proxy, wbWindowProxy);
        if (windowProxy->GetWindow())
        {
            wxSize sz = ((wbWindowProxy*) proxy)->GetWindow()->GetSize();
            if (sz.x == rect.width)
            {
                rect.x --;
                rect.width += 2;
            }

            if (sz.y == rect.height)
            {
                rect.y --;
                rect.height += 2;
            }
        }
    }
    
    rect.width --;
    rect.height --;

    // Don't draw silly rectangle
    if (rect.width <= 0 || rect.height <= 0)
        return;

    // dc.DrawRectangle(rect);

    // For some reason there are missing pixels
    // on the top line, so fill them in

    // Top
    dc.DrawLine(rect.x, rect.y, rect.x + rect.width + 1, rect.y);
    dc.DrawLine(rect.x, rect.y+1, rect.x + rect.width, rect.y+1);

    // Left
    dc.DrawLine(rect.x, rect.y, rect.x, rect.y + rect.height);
    dc.DrawLine(rect.x+1, rect.y, rect.x+1, rect.y + rect.height);

    // Bottom
    dc.DrawLine(rect.x, rect.y+rect.height, rect.x+rect.width, rect.y + rect.height);
    dc.DrawLine(rect.x, rect.y+rect.height-1, rect.x+rect.width, rect.y + rect.height-1);

    // Right
    dc.DrawLine(rect.x+rect.width, rect.y+rect.height, rect.x+rect.width, rect.y);
    dc.DrawLine(rect.x+rect.width-1, rect.y+rect.height, rect.x+rect.width-1, rect.y);
}

void wbEditorPanelHelper::DrawSelection(wxDC& dc)
{
    if (!m_window)
        return;

    if (m_proxy)
    {
        wbDialogDocument* selDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(), wbDialogDocument);
        if (!selDoc)
            return;

#if wbUSE_FRAME_EDITOR
        if (m_proxy->IsKindOf(CLASSINFO(wbMenuBarProxy)) ||
            m_proxy->IsKindOf(CLASSINFO(wbMenuProxy)) ||
            m_proxy->IsKindOf(CLASSINFO(wbMenuItemProxy)))
            return;

        // Only draw the selection on the client area, not
        // on the main window area.
        if (m_proxy->IsKindOf(CLASSINFO(wbFrameProxy)))
        {
            wbFrameProxy* frameProxy = (wbFrameProxy*) m_proxy;
            if (frameProxy->GetClientWindow() != m_window)
                return;
        }
#endif

        wbProxy* proxy = selDoc->GetProxy();
        if (!proxy)
            return;

        // Don't try to draw selection around menubar, toolbar
        // or statusbar if part of frame.
        if (m_proxy->IsKindOf(CLASSINFO(wbFrameProxy)) &&
            (proxy->IsKindOf(CLASSINFO(wbMenuBarProxy)) ||
             proxy->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
             proxy->IsKindOf(CLASSINFO(wbStatusBarProxy))))
             return;

        // Check the selection is actually part of the document

        wbProxy* panelAncestorProxy = proxy->FindPanelAncestorProxy();
        //wbProxy* panelAncestorProxy = proxy->FindTopLevelProxy();
        if ((panelAncestorProxy != m_proxy) ||
            m_proxy->IsKindOf(CLASSINFO(wbPropertySheetDialogProxy)) /* Don't draw panel positions.
                                                                        Could replace with virtual function to see whether can
                                                                        draw on this proxy. */
            )
            return;

        // Don't draw the selection if it's the top-level
        // sizer of a panel
        if (proxy->IsKindOf(CLASSINFO(wbSizerProxy)) && m_proxy == proxy->GetParent())
            return;

        if (!proxy->GetParent())
            return;

        wxPen redPen(_T("RED"), 1, wxPENSTYLE_SOLID);
        
        dc.SetPen(redPen);
        dc.SetBrush(* wxTRANSPARENT_BRUSH);
        dc.SetLogicalFunction(wxCOPY);
        dc.SetBackgroundMode(wxSOLID);
        
        DrawRectangle(dc, proxy);
        
        dc.SetPen(wxNullPen);
        dc.SetBrush(wxNullBrush);
        
        wbProxy* parentProxy = proxy->GetParent();
        if (parentProxy && parentProxy->GetParent()) // && parentProxy != m_document->GetTopLevelSizerProxy())
        {
            // Don't draw the selection's parent if it's the top-level
            // sizer of a panel
            //if (parentProxy->IsKindOf(CLASSINFO(wbSizerProxy)) && m_proxy == parentProxy->GetParent())
            //    return;

            // Don't draw parent on the wrong window
            wbWindowProxy* grandParentWindow = wxDynamicCast(parentProxy->GetParent(), wbWindowProxy);
            if (grandParentWindow && (grandParentWindow->GetWindow() != m_window))
                return;

            wxPen bluePen(_T("BLUE"), 1, wxPENSTYLE_SOLID);
            // wxRect rect = parentProxy->GetRect();

            dc.SetPen(bluePen);
            dc.SetBrush(* wxTRANSPARENT_BRUSH);
            dc.SetBackgroundMode(wxSOLID);
            
            DrawRectangle(dc, parentProxy);
            
            dc.SetPen(wxNullPen);
            dc.SetBrush(wxNullBrush);
        }
    }
}


#if wbUSE_GRID_BAG_SIZER
void wbEditorPanelHelper::FindGridBagProxies(wxList& list, wbProxy* proxy)
{
    if (!proxy)
        proxy = m_proxy;
    wbGridBagSizerProxy* gbProxy = wxDynamicCast(proxy, wbGridBagSizerProxy);
    if (gbProxy)
        list.Append(gbProxy);

    // Stop recursing if we're into another panel which may itself contain
    // a grid bag sizer
    if (!proxy || (proxy != m_proxy && proxy->IsKindOf(CLASSINFO(wbPanelProxy))))
        return;

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        FindGridBagProxies(list, childProxy);
        node = node->GetNext();
    }
}
#endif

/// Recursively paint items on this panel
void wbEditorPanelHelper::PaintItems(wbProxy* proxy, wxDC& dc)
{
    if (!m_window)
        return;

    // Only draw the selection on the client area, not
    // on the main window area.
    if (m_proxy && m_proxy->IsKindOf(CLASSINFO(wbFrameProxy)))
    {
        wbFrameProxy* frameProxy = (wbFrameProxy*) m_proxy;
        if (frameProxy->GetClientWindow() != m_window)
            return;
    }

    // Stop recursing if we're into another panel which may itself contain
    // a grid bag sizer
    if (!proxy || (proxy != m_proxy && proxy->IsKindOf(CLASSINFO(wbPanelProxy))))
        return;

    proxy->Draw(dc, m_window);

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        PaintItems(childProxy, dc);
        node = node->GetNext();
    }
}

void wbEditorPanelHelper::PaintPanel(wxDC& dc)
{
#if wbUSE_WINDOW_TEXTURES
    if (!m_window)
        return;

    if (m_proxy)
    {
        wxString bitmapFilename = m_proxy->GetPropertyString(wxT("Texture"));
        if (bitmapFilename != m_textureFilename)
        {
            if (bitmapFilename.IsEmpty())
            {
                m_textureFilename = wxEmptyString;
                m_textureBitmap = wxNullBitmap;
            }
            else
            {
                wxBitmap bitmap;
                if (m_proxy->LoadBitmapOrResource(bitmap, bitmapFilename))
                {
                    m_textureFilename = bitmapFilename;
                    m_textureBitmap = bitmap;
                }
            }
        }

        if (m_textureBitmap.Ok())
        {
            wxString textureStyle = m_proxy->GetPropertyString(wxT("Texture style"));
            bool tileTexture = true;
            if (textureStyle == wxT("Centred") || textureStyle == wxT("Centered"))
                tileTexture = false;
            if (tileTexture)
            {
                wxEffects effects;
                effects.TileBitmap(m_window->GetClientRect(), dc, m_textureBitmap);
            }
            else
            {
                wxSize sz = m_window->GetClientSize();
                dc.DrawBitmap(m_textureBitmap, ((sz.x - m_textureBitmap.GetWidth())/2), ((sz.y - m_textureBitmap.GetHeight())/2), false);
            }
        }
    }
#endif

    if (pmGetProjectManager().GetConfigValueBool(wxT("General/ShowSizers")))
    {
        // Check if we're previewing or editing
        if (m_window->GetEventHandler()->GetClassInfo() == CLASSINFO(wbProxyEvtHandler))
            PaintItems(m_proxy, dc);
    }

#if 0 // def __WXDEBUG__
    wxRegion region(GetUpdateRegion());
    wxRect rect = region.GetBox();
    wxLogDebug(wxT("Calling OnPaint for window %s, %ld: pos = (%d, %d), size = (%d, %d)"), GetName(), (long) this,
        (int) rect.x, (int) rect.y, (int) rect.width, (int) rect.height);
#endif
    DrawSelection(dc);
}

#if wbUSE_AUI_SUPPORT
bool wbEditorPanelHelper::AuiInit()
{
    if (!m_auiInitialized)
    {
        if (!m_auiManager)
            m_auiManager = new wxAuiManager;
        m_auiManager->SetManagedWindow(m_window);
#if defined(__WXMAC__)
        m_auiManager->SetFlags(wxAUI_MGR_DEFAULT|wxAUI_MGR_LIVE_RESIZE);
#endif
        m_auiInitialized = true;
    }
    return true;
}

bool wbEditorPanelHelper::AuiUninit()
{
    if (m_auiInitialized)
    {
        if (m_auiManager)
        {
            m_auiManager->UnInit();
            delete m_auiManager;
            m_auiManager = NULL;
        }
        m_auiInitialized = false;
    }
    return true;
}
#endif


//// wbEditorHelperPanel end

// wbDialogPanel, on which the dialog elements will be displayed.

#if wbUSE_SCROLLEDWINDOW_FOR_PANEL
IMPLEMENT_CLASS(wbDialogPanel, wxScrolledWindow)
#else
IMPLEMENT_CLASS(wbDialogPanel, wxPanel)
#endif

#if wbUSE_SCROLLEDWINDOW_FOR_PANEL
BEGIN_EVENT_TABLE(wbDialogPanel, wxScrolledWindow)
#else
BEGIN_EVENT_TABLE(wbDialogPanel, wxPanel)
#endif
    EVT_PAINT(wbDialogPanel::OnPaint)
    EVT_SIZE(wbDialogPanel::OnSize)
    EVT_CHILD_FOCUS(wbDialogPanel::HandleOnChildFocus)
END_EVENT_TABLE()

wbDialogPanel::wbDialogPanel(wxWindow* parent, wxWindowID id,
                             const wxPoint& pos, const wxSize& size, long style)
{
    Init();

    Create(parent, id, pos, size, style);
}

wbDialogPanel::~wbDialogPanel()
{
}

bool wbDialogPanel::Create(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style)
{
#if wbUSE_SCROLLEDWINDOW_FOR_PANEL
    wxScrolledWindow::Create(parent, id, pos, size, style);
#else
    wxPanel::Create(parent, id, pos, size, style);
#endif
    if (!parent->IsKindOf(CLASSINFO(wxNotebook)))
    {
#if !wxCHECK_VERSION(2,9,0)
        SetBackgroundStyle(wxBG_STYLE_COLOUR);
#endif
        SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
    }
    return false;
}

void wbDialogPanel::Init()
{
    SetWindow(this);
}

void wbDialogPanel::SetFocus()
{
    wxWindow::SetFocus();
}

void wbDialogPanel::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);
    PrepareDC(dc);

    PaintPanel(dc);
}

    // Must check we're _really_ a scrolled window
#if wbUSE_SCROLLEDWINDOW_FOR_PANEL
bool wbDialogPanel::Layout()
{
    if (m_proxy && (!m_proxy->IsKindOf(CLASSINFO(wbScrolledWindowProxy)) /* || !m_proxy->GetPropertyBool(wxT("Fit to content")) */ ))
        return wxPanel::Layout();
    else
    {
        // Need to do layout when scrollbars are at zero positions, else
        // we can't use sizer positions to paint items since they are calculated
        // relative to the scroll position.
        int viewStartX, viewStartY;
        GetViewStart(& viewStartX, & viewStartY);

        if (viewStartX > 0 || viewStartY > 0)
            Scroll(0, 0);

        bool success = wxScrolledWindow::Layout();

        if (viewStartX > 0 || viewStartY > 0)
            Scroll(viewStartX, viewStartY);

        return success;
    }
}
#endif

/// Handle size event
void wbDialogPanel::OnSize(wxSizeEvent& event)
{
#if wbUSE_SCROLLEDWINDOW_FOR_PANEL
    if (m_proxy && !m_proxy->IsKindOf(CLASSINFO(wbScrolledWindowProxy)))
        wxPanel::Layout();
    else
#endif
        event.Skip();
}

void wbDialogPanel::HandleOnChildFocus(wxChildFocusEvent& WXUNUSED(event))
{
    // Do nothing so we don't scroll unnecessarily
}

#if wbUSE_NONSCROLLING_PANEL

IMPLEMENT_CLASS(wbNonscrollingDialogPanel, wxPanel)

BEGIN_EVENT_TABLE(wbNonscrollingDialogPanel, wxPanel)
    EVT_PAINT(wbNonscrollingDialogPanel::OnPaint)
    EVT_SIZE(wbNonscrollingDialogPanel::OnSize)
    EVT_CHILD_FOCUS(wbNonscrollingDialogPanel::HandleOnChildFocus)
END_EVENT_TABLE()

wbNonscrollingDialogPanel::wbNonscrollingDialogPanel(wxWindow* parent, wxWindowID id,
                             const wxPoint& pos, const wxSize& size, long style)
{
    Init();

    Create(parent, id, pos, size, style);
}

wbNonscrollingDialogPanel::~wbNonscrollingDialogPanel()
{
}

bool wbNonscrollingDialogPanel::Create(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style)
{
    wxPanel::Create(parent, id, pos, size, style);
    if (!parent->IsKindOf(CLASSINFO(wxNotebook)))
    {
#if !wxCHECK_VERSION(2,9,0)
        SetBackgroundStyle(wxBG_STYLE_COLOUR);
#endif
        SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
    }
    return false;
}

void wbNonscrollingDialogPanel::Init()
{
    SetWindow(this);
}

void wbNonscrollingDialogPanel::SetFocus()
{
    wxWindow::SetFocus();
}

void wbNonscrollingDialogPanel::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);
    PrepareDC(dc);

    PaintPanel(dc);
}

/// Handle size event
void wbNonscrollingDialogPanel::OnSize(wxSizeEvent& event)
{
    if (m_proxy && !m_proxy->IsKindOf(CLASSINFO(wbScrolledWindowProxy)))
        wxPanel::Layout();
    else
        event.Skip();
}

void wbNonscrollingDialogPanel::HandleOnChildFocus(wxChildFocusEvent& WXUNUSED(event))
{
    // Do nothing so we don't scroll unnecessarily
}

#endif
    // wbUSE_NONSCROLLING_PANEL

#if wbUSE_CUSTOM_CONTROLS
// wbCustomCtrl

IMPLEMENT_CLASS(wbCustomCtrl, wbDialogPanel)

BEGIN_EVENT_TABLE(wbCustomCtrl, wbDialogPanel)
    EVT_PAINT(wbCustomCtrl::OnPaint)
END_EVENT_TABLE()

wbCustomCtrl::wbCustomCtrl(wxWindow* parent, wxWindowID id,
                             const wxPoint& pos, const wxSize& size, long style):
    wbDialogPanel(parent, id, pos, size, style)
{
    m_definition = NULL;
}

wbCustomCtrl::~wbCustomCtrl()
{
    if (m_definition && m_destroyDef)
        delete m_definition;
}

void wbCustomCtrl::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);
    PrepareDC(dc);

    DrawSelection(dc);

    // TODO: draw image and label

    wxString label = CreateLabel();
    wxSize szClient = GetClientSize();
    wbCustomControlDefinition* def = GetAppropriateDefinition();

    if (def && CreateBitmapIfNeeded() && m_bitmap.Ok())
    {
        wxPoint pos;
        
        if (def->m_imageHAlignment == wbCustomControlHAlignLeft)
            pos.x = 0;
        else if (def->m_imageHAlignment == wbCustomControlHAlignRight)
            pos.x = szClient.x - m_bitmap.GetWidth();
        else
            pos.x = wxMax(0, (szClient.x - m_bitmap.GetWidth())/2);


        if (def->m_imageVAlignment == wbCustomControlVAlignTop)
            pos.y = 0;
        else if (def->m_imageVAlignment == wbCustomControlVAlignBottom)
            pos.y = szClient.y - m_bitmap.GetHeight();
        else
            pos.y = wxMax(0, (szClient.y - m_bitmap.GetHeight())/2);

        if (def->m_tileImage)
        {
            wxEffects effects;
            effects.TileBitmap(wxRect(wxPoint(0, 0), szClient), dc, m_bitmap);
        }
        else
            dc.DrawBitmap(m_bitmap, pos.x, pos.y, true);
    }

    if (!label.IsEmpty())
    {
        int w, h;
        dc.SetFont(GetFont());
        dc.GetTextExtent(label, & w, & h);
        dc.SetBackgroundMode(wxTRANSPARENT);
        dc.SetTextForeground(*wxBLACK);

        wxPoint pos;
        pos.x = wxMax(0, (szClient.x - w)/2);
        pos.y = wxMax(0, (szClient.y - h)/2);

        dc.DrawText(label, pos.x, pos.y);
    }

}

/// Create and scale bitmap as required
bool wbCustomCtrl::CreateBitmapIfNeeded()
{
    wbCustomControlDefinition* def = GetAppropriateDefinition();
    if (def)
    {
        wxSize clientSize = GetClientSize();
        wxSize desiredImageSize;
        wxSize originalImageSize;
        wxSize currentImageSize;

        // First calculate the desired size of the bitmap
        if (def->LoadImage() && def->m_image.Ok())
        {
            originalImageSize.x = def->m_image.GetWidth();
            originalImageSize.y = def->m_image.GetHeight();

            if (def->m_tileImage)
            {
                desiredImageSize = originalImageSize;
            }
            else
            {                
                if (def->m_imageHAlignment == wbCustomControlHAlignStretch)
                {
                    desiredImageSize.x = clientSize.x;
                }
                else
                {
                    desiredImageSize.x = def->m_image.GetWidth();
                }
                
                if (def->m_imageVAlignment == wbCustomControlVAlignStretch)
                {
                    desiredImageSize.y = clientSize.y;
                }
                else
                {
                    desiredImageSize.y = def->m_image.GetHeight();
                }
            }
            
            if (m_bitmap.Ok())
            {
                currentImageSize.x = m_bitmap.GetWidth();
                currentImageSize.y = m_bitmap.GetHeight();

                if (currentImageSize == desiredImageSize)
                {
                    return true;
                }
            }

            // OK, either we don't have a bitmap, or it's
            // the wrong size.
            // If no scaling, just convert the image.
            if (desiredImageSize == originalImageSize || def->m_tileImage)
            {
                m_bitmap = wxBitmap(def->m_image);
            }
            else
            {
                wxImage scaledImage = def->m_image.Scale(desiredImageSize.x, desiredImageSize.y);
                if (scaledImage.Ok())
                    m_bitmap = wxBitmap(scaledImage);
            }
            return m_bitmap.Ok();
        }
        else
            return false;
    }
    return false;
}


/// Reset visual attributes such as background colour
void wbCustomCtrl::ResetAppearance()
{
    wbCustomCtrlProxy* customProxy = wxDynamicCast(m_proxy, wbCustomCtrlProxy);
    wbCustomControlDefinition* def = GetAppropriateDefinition();

    if (def)
    {
        if (customProxy)
        {
            // Only paint the definition-defined colour if we don't have a custom
            // background colour.
            wxString customColour = customProxy->GetPropertyString(wxT("Background colour"));
            if (!def->m_colour.IsEmpty() && customColour.IsEmpty())
            {
#if !wxCHECK_VERSION(2,9,0)
                SetBackgroundStyle(wxBG_STYLE_COLOUR);
#endif
                SetBackgroundColour(heHexStringToColour(def->m_colour));
            }
        }
        else
        {
            if (!def->m_colour.IsEmpty())
            {
#if !wxCHECK_VERSION(2,9,0)
                SetBackgroundStyle(wxBG_STYLE_COLOUR);
#endif
                SetBackgroundColour(heHexStringToColour(def->m_colour));
            }
        }
        
        Refresh();
    }
}

/// Create label and do substitutions
wxString wbCustomCtrl::CreateLabel()
{
    wxString str;
    wbCustomCtrlProxy* customProxy = wxDynamicCast(m_proxy, wbCustomCtrlProxy);
    wbCustomControlDefinition* def = GetAppropriateDefinition();
    if (def && !def->m_label.IsEmpty())
    {
        str = def->m_label;

        size_t i;
        for (i = 0; i < def->GetProperties().GetCount(); i++)
        {
            wbCustomControlProperty* propDef = def->GetProperties().GetProperty(i);
            wxString substKey = wxString(wxT("%")) + propDef->m_name + wxT("%");
            wxString substValue;
            if (customProxy)
            {
                substValue = customProxy->GetProperties().FindPropertyValueString(propDef->m_name);
            }
            else
            {
                substValue = propDef->m_defaultValue;
            }
            str.Replace(substKey, substValue);
        }
    }
    return str;
}

/// Get appropriate definition
wbCustomControlDefinition* wbCustomCtrl::GetAppropriateDefinition() const
{
    wbCustomCtrlProxy* customProxy = wxDynamicCast(m_proxy, wbCustomCtrlProxy);
    wbCustomControlDefinition* def = GetDefinition();
    if (customProxy && customProxy->GetDefinition())
        def = customProxy->GetDefinition();
    return def;
}

#endif

// wbTestingDialog, a standalone dialog for testing the layout.

#if wbUSE_SCROLLING_DIALOGS
IMPLEMENT_CLASS(wbTestingDialog, wxScrollingDialog)
#else
IMPLEMENT_CLASS(wbTestingDialog, wxDialog)
#endif

#if wbUSE_SCROLLING_DIALOGS
BEGIN_EVENT_TABLE(wbTestingDialog, wxScrollingDialog)
#else
BEGIN_EVENT_TABLE(wbTestingDialog, wxDialog)
#endif
    EVT_CLOSE(wbTestingDialog::OnCloseWindow)
    EVT_SIZE(wbTestingDialog::OnSize)
    EVT_PAINT(wbTestingDialog::OnPaint)
END_EVENT_TABLE()

wbTestingDialog::wbTestingDialog(wxWindow* parent, wxWindowID id,
                             const wxString& title,
                             const wxPoint& pos, const wxSize& size, long style, long exStyle)
{
    Init();

    if (exStyle & wxDIALOG_EX_CONTEXTHELP)
        SetExtraStyle(wxDIALOG_EX_CONTEXTHELP);
    SetExtraStyle(GetExtraStyle() | wxWS_EX_BLOCK_EVENTS);
#if wbUSE_SCROLLING_DIALOGS
    wxScrollingDialog::Create(parent, id, title, pos, size, style);
#else
    wxDialog::Create(parent, id, title, pos, size, style);
#endif
}

void wbTestingDialog::Init()
{
    m_clonedProxy = NULL;
    m_originalProxy = NULL;

#if wbUSE_AUI_SUPPORT
    m_auiManager = NULL;
    m_auiInitialized = false;
#endif
}

wbTestingDialog::~wbTestingDialog()
{
    if (m_originalProxy)
    {
        if (m_originalProxy->GetDocument())
            m_originalProxy->GetDocument()->RemovePreviewProxy(m_clonedProxy);
    }
    // Make sure we don't NULL the proxy pointer
    // in the document.
    if (m_clonedProxy)
    {
        m_clonedProxy->DestroyElements();
        m_clonedProxy->NullDocuments();
        //m_clonedProxy->ResetElements();
        m_clonedProxy->Destroy();
        m_clonedProxy = NULL;
    }

#if wbUSE_AUI_SUPPORT
    AuiUninit();
#endif
}

void wbTestingDialog::OnPaint(wxPaintEvent& event)
{
    wxPaintDC dc(this);
    PrepareDC(dc);

#if wbUSE_WINDOW_TEXTURES
    if (m_originalProxy)
    {
        wxString bitmapFilename = m_originalProxy->GetPropertyString(wxT("Texture"));
        if (bitmapFilename != m_textureFilename)
        {
            if (bitmapFilename.IsEmpty())
            {
                m_textureFilename = wxEmptyString;
                m_textureBitmap = wxNullBitmap;
            }
            else
            {
                wxBitmap bitmap;
                if (m_originalProxy->LoadBitmapOrResource(bitmap, bitmapFilename))
                {
                    m_textureFilename = bitmapFilename;
                    m_textureBitmap = bitmap;
                }
            }
        }

        if (m_textureBitmap.Ok())
        {
            wxString textureStyle = m_originalProxy->GetPropertyString(wxT("Texture style"));
            bool tileTexture = true;
            if (textureStyle == wxT("Centred") || textureStyle == wxT("Centered"))
                tileTexture = false;
            if (tileTexture)
            {
                wxEffects effects;
                effects.TileBitmap(GetClientRect(), dc, m_textureBitmap);
            }
            else
            {
                wxSize sz = GetClientSize();
                dc.DrawBitmap(m_textureBitmap, ((sz.x - m_textureBitmap.GetWidth())/2), ((sz.y - m_textureBitmap.GetHeight())/2), false);
            }
        }
    }
#endif
}

void wbTestingDialog::OnSize(wxSizeEvent& event)
{
#if wbUSE_AUI_SUPPORT
    if (!GetAuiManager())
#endif
    {
        event.Skip();
    }
}

void wbTestingDialog::OnCloseWindow(wxCloseEvent& event)
{
    if (m_clonedProxy)
    {
        m_clonedProxy->PopMouseHandler();
        //m_clonedProxy->NullDocuments();
        //m_clonedProxy->ResetElements();
    }
    if (IsModal())
        EndModal(wxID_OK);
    else
        Destroy();
}

#if wbUSE_AUI_SUPPORT
bool wbTestingDialog::AuiInit()
{
    if (!m_auiInitialized)
    {
        if (!m_auiManager)
            m_auiManager = new wxAuiManager;
        m_auiManager->SetManagedWindow(this);
#if defined(__WXMAC__)
        m_auiManager->SetFlags(wxAUI_MGR_DEFAULT|wxAUI_MGR_LIVE_RESIZE);
#endif
        m_auiInitialized = true;
    }
    return true;
}

bool wbTestingDialog::AuiUninit()
{
    if (m_auiInitialized)
    {
        if (m_auiManager)
        {
            m_auiManager->UnInit();
            delete m_auiManager;
            m_auiManager = NULL;
        }
        m_auiInitialized = false;
    }
    return true;
}
#endif

// wbDialogScrolledWindow, on which the panel will be displayed.

IMPLEMENT_CLASS(wbDialogScrolledWindow, wxScrolledWindow)

BEGIN_EVENT_TABLE(wbDialogScrolledWindow, wxScrolledWindow)
    EVT_SIZE(wbDialogScrolledWindow::OnSize)
    EVT_LEFT_DOWN(wbDialogScrolledWindow::OnLeftClick)
END_EVENT_TABLE()

wbDialogScrolledWindow::wbDialogScrolledWindow(wxWindow* parent, wxWindowID id,
                             const wxPoint& pos, const wxSize& size, long style):
    wxScrolledWindow(parent, id, pos, size, style|wxVSCROLL|wxHSCROLL), m_dialogPanel(NULL)
{
    // SetBackgroundColour(* wxWHITE);
    SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));

    AdjustScrollbarsForPanel();
}

// Adjusts the scrollbars according to the contained panel.
void wbDialogScrolledWindow::AdjustScrollbarsForPanel()
{
    if (m_dialogPanel)
    {
        int margin = 10;

        int startX, startY;
        GetViewStart(& startX, & startY);

        wxSize scrolledWindowSize = GetClientSize();

        wxSize sz = m_dialogPanel->GetSize() + wxSize(2*margin, 2*margin);

        int maxPositionX = wxMax(sz.x - scrolledWindowSize.x, 0);
        int maxPositionY = wxMax(sz.y - scrolledWindowSize.y, 0);

        SetScrollbars(1, 1, sz.x, sz.y, wxMin(maxPositionX, startX), wxMin(maxPositionY, startY));
    }
}

// Centres the panel if there's space.
void wbDialogScrolledWindow::PositionPanel()
{
    if (m_dialogPanel)
    {
        int margin = 10;

        int startX, startY;
        GetViewStart(& startX, & startY);

        wxPoint pt(margin - startX, margin - startY);
        m_dialogPanel->Move(pt);
    }
}

// Centres the panel if there's space.
void wbDialogScrolledWindow::OnSize(wxSizeEvent& event)
{
    PositionPanel();
    event.Skip();
}

// Selects the top-level element
void wbDialogScrolledWindow::OnLeftClick(wxMouseEvent& event)
{
    wbDialogPanel* dialogPanel = wxDynamicCast(m_dialogPanel, wbDialogPanel);
    if (dialogPanel && dialogPanel->GetProxy())
    {
        wbDialogDocument* dialogDoc = wxDynamicCast(dialogPanel->GetProxy()->GetDocument(), wbDialogDocument);
        if (dialogDoc)
        {
            pmGetProjectManager().DisplayDocument(dialogDoc);
        }
    }

    event.Skip();
}

/*!
 * wbDialogEditorContainerWindow, containing the dialog editor window and
 * the property editor.
 */

IMPLEMENT_CLASS(wbDialogEditorContainerWindow, wxWindow)

BEGIN_EVENT_TABLE(wbDialogEditorContainerWindow, wxWindow)
    EVT_SPLITTER_SASH_POS_CHANGED(-1, wbDialogEditorContainerWindow::OnMoveSash)
    EVT_SIZE(wbDialogEditorContainerWindow::OnSize)

    EVT_TOOL_RCLICKED_RANGE(1300, wbID_NEW_CUSTOM_CONTROL_END, wbDialogEditorContainerWindow::OnRightClickTool)

    EVT_MENU(ID_TOOL_PALETTE_CONTEXT_MENU_ADD, wbDialogEditorContainerWindow::OnContextMenuCommand)
    EVT_MENU(ID_TOOL_PALETTE_CONTEXT_MENU_ADD_BEFORE, wbDialogEditorContainerWindow::OnContextMenuCommand)
    EVT_MENU(ID_TOOL_PALETTE_CONTEXT_MENU_ADD_AFTER, wbDialogEditorContainerWindow::OnContextMenuCommand)
    EVT_MENU(ID_TOOL_PALETTE_CONTEXT_MENU_ADD_AS_CHILD, wbDialogEditorContainerWindow::OnContextMenuCommand)
    EVT_MENU(ID_TOOL_PALETTE_CONTEXT_MENU_DESCRIBE, wbDialogEditorContainerWindow::OnContextMenuCommand)

    EVT_UPDATE_UI(ID_TOOL_PALETTE_CONTEXT_MENU_ADD, wbDialogEditorContainerWindow::OnUpdateAddElement)
    EVT_UPDATE_UI(ID_TOOL_PALETTE_CONTEXT_MENU_ADD_AFTER, wbDialogEditorContainerWindow::OnUpdateAddAfterElement)
    EVT_UPDATE_UI(ID_TOOL_PALETTE_CONTEXT_MENU_ADD_BEFORE, wbDialogEditorContainerWindow::OnUpdateAddBeforeElement)
    EVT_UPDATE_UI(ID_TOOL_PALETTE_CONTEXT_MENU_ADD_AS_CHILD, wbDialogEditorContainerWindow::OnUpdateAddAsChild)
    EVT_UPDATE_UI(ID_TOOL_PALETTE_CONTEXT_MENU_DESCRIBE, wbDialogEditorContainerWindow::OnUpdateDescribeElement)

    EVT_IDLE(wbDialogEditorContainerWindow::OnIdle)
END_EVENT_TABLE()

#if wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE
bool wbAuiNotebookPalette::SetFont(const wxFont& font)
{
    wxControl::SetFont(font);

    wxFont normalFont(font);
    wxFont selectedFont(normalFont);
    selectedFont.SetWeight(wxBOLD);

#if wxCHECK_VERSION(2,9,0)
    m_normalFont = normalFont;
    m_selectedFont = selectedFont;    
#else
    m_normal_font = normalFont;
    m_selected_font = selectedFont;    
#endif
    GetArtProvider()->SetNormalFont(normalFont);
    GetArtProvider()->SetSelectedFont(selectedFont);
    GetArtProvider()->SetMeasuringFont(selectedFont);

    return true;
}

int wbAuiNotebookPalette::GetHeightForPageHeight(int pageHeight)
{
    UpdateTabCtrlHeight();

    int tabCtrlHeight = GetTabCtrlHeight();
    int decorHeight = 2; // a guess. can we get it from art?
    int v = tabCtrlHeight + pageHeight + decorHeight;
#if 0
    wxString msg(wxString::Format(wxT("Tab ctrl height: %d; page height: %d; total palette height: %d"), tabCtrlHeight,
        pageHeight, v));
    wxMessageBox(msg);
#endif
    return v;
}

int wbAuiNotebookPalette::GetTabCtrlHeight() const
{
#if wxCHECK_VERSION(2,9,0)
    return m_tabCtrlHeight;
#else
    return m_tab_ctrl_height;
#endif
}

#endif

wbDialogEditorContainerWindow::wbDialogEditorContainerWindow(wxWindow* parent, wxWindowID id,
                             const wxPoint& pos, const wxSize& size, long style):
    wxWindow(parent, id, pos, size, style)
{
    m_doDelayedProcessing = false;
    m_scrolledWindow = NULL;
    m_propertyEditor = NULL;
    m_toolbarWindow = NULL;
#if wbUSE_PALETTE_MODULES
    m_paletteSwitcherCtrl = NULL;
#else
    m_paletteNotebook = NULL;
#endif
    m_splitterWindow = NULL;
    m_currentTool = 0;
    m_contextMenu = NULL;

#if wbUSE_PALETTE_MODULES
    m_paletteSwitcherCtrl = new wbPaletteSwitcherCtrl(this, wxID_ANY, wxPoint(0, 0), wxDefaultSize, wxNO_BORDER);
    m_paletteSwitcherCtrl->CreatePalettes();

#else

#  if wbUSE_TOOL_PALETTE
    if (!pmGetProjectManager().GetConfigValueBool(_T("General/UseClassicElementToolBars")))
    {
#    if wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE
        // TODO: fix AUI to do font setting (incl. editing Clone())
        m_paletteNotebook = new wxAuiNotebook(this, wxID_ANY, wxPoint(0, 0), wxDefaultSize, wxNO_BORDER|wxAUI_NB_SCROLL_BUTTONS);

        wxFont normalFont(*wxNORMAL_FONT);
        normalFont.SetPointSize(normalFont.GetPointSize() - 2);
        m_paletteNotebook->SetFont(normalFont);

#    else
        if (pmGetProjectManager().GetConfigValueBool(wxT("General/UseCompactPalette")))
        {
#      ifdef __WXMSW__
            // Isn't actually applied to choicebook; must be overridden.
            // Could have own wbChoicebook:
            // (1) center wxChoice vertically;
            // (2) allow border. Or just draw a line underneath.
            // wxChoicebook does use wxALIGN_CENTRE_VERTICAL when adding wxChoice, but for some reason it doesn't work.
            int borderStyle = wxBORDER_THEME;
#      else
            int borderStyle = wxBORDER_SIMPLE;
#      endif

            m_paletteNotebook = new wbChoicebookPalette(this, wxID_ANY, wxPoint(0, 0), wxDefaultSize, borderStyle|wxBK_LEFT);

#      ifdef __WXMSW__
            m_paletteNotebook->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
#      else
            m_paletteNotebook->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
#      endif
        }
        else
            m_paletteNotebook = new wbNotebookPalette(this, wxID_ANY, wxPoint(0, 0), wxDefaultSize, wxNO_BORDER);
#    endif
        wxGetApp().GetElementDescriptions().AddPalettePages(m_paletteNotebook, m_customToolBars, wxEmptyString);
    }
    else
#  endif
        m_toolbarWindow = new wbDialogEditorToolbarContainer(this, -1, wxPoint(0, 0), wxSize(400, 10), wxNO_BORDER);

#endif
    // wbUSE_PALETTE_MODULES
    
    int sashPos = 200;
    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
    if (dialogModule)
        sashPos = dialogModule->GetEditorSplitterSize();

    int splitterWidth = 1000;
    if (sashPos > (splitterWidth/2))
        splitterWidth = sashPos + 400;

    m_splitterWindow = new wxSplitterWindow(this, wbID_DIALOG_EDITOR_SPLITTER, wxDefaultPosition, wxSize(splitterWidth, 300),
            wxSP_3DSASH/*|wxSP_3DBORDER*/
#if 1 // def __WXMAC__
        |wxSP_LIVE_UPDATE
#endif
#if wxCHECK_VERSION(2,5,2)
        |wxSP_NO_XP_THEME
#endif
        );
    m_splitterWindow->SetMinSize(wxSize(50, 50));
    // No, don't want sash position to change when the window size changes, at least not right now.
    //m_splitterWindow->SetSashGravity(1.0);
    m_splitterWindow->SetWindowStyle(m_splitterWindow->GetWindowStyle() & ~wxTAB_TRAVERSAL);
    // Don't allow removal of splitter
    m_splitterWindow->SetMinimumPaneSize(5);
    m_scrolledWindow = new wbDialogScrolledWindow(m_splitterWindow, -1, wxDefaultPosition, wxSize(splitterWidth, 200), /* wxSUNKEN_BORDER */ wxNO_BORDER);
    m_scrolledWindow->SetMinSize(wxSize(50, 50));
    m_scrolledWindow->SetHelpText(_("Arrange controls on this panel."));

    m_propertyEditor = new wbPropertyEditor(m_splitterWindow, -1, wxDefaultPosition, wxSize(splitterWidth, 200), wxNO_BORDER |wbPE_NO_MARGINS);

#if 0
    wxSize propEditorSize = m_propertyEditor->GetSize();
    wxPrintf(wxT("splitterWidth = %d, sashPos = %d, propEditorSize = %d\n"), splitterWidth, sashPos, propEditorSize.x);
#endif
    long propEditorPosition = 1;
    pmGetProjectManager().GetConfigValue(_T("General/PropertyEditorPosition"), propEditorPosition);

    if (propEditorPosition == 1)
        m_splitterWindow->SplitVertically(m_scrolledWindow, m_propertyEditor, sashPos);
    else
        m_splitterWindow->SplitVertically(m_propertyEditor, m_scrolledWindow, sashPos);

    int sashPosAfter = m_splitterWindow->GetSashPosition();
    if (sashPosAfter < 50)
        m_splitterWindow->SetSashPosition(200, TRUE);

    m_doDelayedProcessing = true;
}

wbDialogEditorContainerWindow::~wbDialogEditorContainerWindow()
{
    if (m_contextMenu)
        delete m_contextMenu;
}

void wbDialogEditorContainerWindow::OnRightClickTool(wxCommandEvent& event)
{
    m_currentTool = event.GetId();
    
    CreatePaletteContextMenu();

    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);
    PopupMenu(m_contextMenu, ptClient);
}

/// Create tool palette context menu
void wbDialogEditorContainerWindow::CreatePaletteContextMenu()
{
    if (!m_contextMenu)
    {
        m_contextMenu = new wxMenu;
        m_contextMenu->Append(ID_TOOL_PALETTE_CONTEXT_MENU_ADD, _("&Add"));
        m_contextMenu->AppendSeparator();
        m_contextMenu->Append(ID_TOOL_PALETTE_CONTEXT_MENU_ADD_BEFORE, _("&Insert Before"));
        m_contextMenu->Append(ID_TOOL_PALETTE_CONTEXT_MENU_ADD_AFTER, _("Add A&fter"));
        m_contextMenu->Append(ID_TOOL_PALETTE_CONTEXT_MENU_ADD_AS_CHILD, _("Add As &Child"));
        m_contextMenu->AppendSeparator();
        m_contextMenu->Append(ID_TOOL_PALETTE_CONTEXT_MENU_DESCRIBE, _("&Describe..."));
    }
}

/// Called on context menu click
void wbDialogEditorContainerWindow::OnContextMenuCommand(wxCommandEvent& event)
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    wbElementDescription* descr = wxGetApp().GetElementDescriptions().FindDescriptionById(m_currentTool);

    if (event.GetId() == ID_TOOL_PALETTE_CONTEXT_MENU_ADD)
    {
        dialogModule->CreateProxy(m_currentTool);
    }
    else if (event.GetId() == ID_TOOL_PALETTE_CONTEXT_MENU_ADD_BEFORE)
    {
        dialogModule->CreateProxy(m_currentTool, wbElementCreateBefore);
    }
    else if (event.GetId() == ID_TOOL_PALETTE_CONTEXT_MENU_ADD_AFTER)
    {
        dialogModule->CreateProxy(m_currentTool, wbElementCreateAfter);
    }
    else if (event.GetId() == ID_TOOL_PALETTE_CONTEXT_MENU_ADD_AS_CHILD)
    {
        dialogModule->CreateProxy(m_currentTool, wbElementCreateAsChild);
    }
    else if (event.GetId() == ID_TOOL_PALETTE_CONTEXT_MENU_DESCRIBE)
    {
        if (descr && !descr->m_description.IsEmpty())
        {
            wbElementDescriptionDialog dlg(descr, wbGetParentWindow(this));
            
            if (dlg.ShowModal() == wxID_HELP)
            {
                if (!dlg.GetTopic().IsEmpty())
                {
                    wxGetApp().InitReference();
                    wxHtmlHelpController* helpController = wxGetApp().GetReferenceHelpController() ;
#if wbUSE_NON_TABBED_HELP
                    pmGetProjectManager().GetAuiManager().GetPane(wxT("Bookshelf")).Show();
                    pmGetProjectManager().GetAuiManager().Update();
#else
                    if (helpController)
                    {
                        ((pmFrame*) wxGetApp().GetTopWindow())->GetClientAreaNotebook()->SetSelection(1);
                    }
#endif
                    
                    if (helpController)
                        helpController->Display(dlg.GetTopic());                    
                }
            }
        }
    }
}

/// Update functions for context menu
void wbDialogEditorContainerWindow::OnUpdateAddElement(wxUpdateUIEvent& event)
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

    wxUpdateUIEvent event2(m_currentTool);
    if (dialogModule->ProcessEvent(event2))
    {
        event.Enable(event2.GetEnabled());
    }
}

void wbDialogEditorContainerWindow::OnUpdateAddAfterElement(wxUpdateUIEvent& event)
{
    OnUpdateAddElement(event);
}

void wbDialogEditorContainerWindow::OnUpdateAddBeforeElement(wxUpdateUIEvent& event)
{
    OnUpdateAddElement(event);
}

void wbDialogEditorContainerWindow::OnUpdateAddAsChild(wxUpdateUIEvent& event)
{
    OnUpdateAddElement(event);
}

void wbDialogEditorContainerWindow::OnUpdateDescribeElement(wxUpdateUIEvent& event)
{
    wbElementDescription* descr = wxGetApp().GetElementDescriptions().FindDescriptionById(m_currentTool);
    event.Enable( descr && !descr->m_description.IsEmpty() );
}

// Regenerates the control toolbar
void wbDialogEditorContainerWindow::RecreateControlToolBar()
{
#if wbUSE_PALETTE_MODULES
    size_t i;
    for (i = 0; i < m_paletteSwitcherCtrl->GetPageCount(); i++)
    {
        wbPaletteNotebookClass* nb = m_paletteSwitcherCtrl->GetPaletteNotebook(i);

        PopulateCustomToolbar(nb, this);
    }
#else
#if wbUSE_TOOL_PALETTE
    if (m_customToolBars.GetCount() > 0)
    {
        //m_customToolBar->ClearTools();
        wxGetApp().GetElementDescriptions().PopulateCustomToolBar(m_paletteNotebook, m_customToolBars);
    }
#endif
#endif
}

// Regenerates the control toolbar
void wbDialogEditorContainerWindow::PopulateCustomToolbar(wbPaletteNotebookClass* nb, wbDialogEditorContainerWindow* containerWindow)
{
    // Returns the custom toolbars for this palette
    wxList* customToolbars = GetCustomToolbars(nb, containerWindow);
    if (customToolbars)
        wxGetApp().GetElementDescriptions().PopulateCustomToolBar(nb, * customToolbars);
}

// Returns the custom toolbars for this palette
wxList* wbDialogEditorContainerWindow::GetCustomToolbars(wbPaletteNotebookClass* nb, wbDialogEditorContainerWindow* containerWindow)
{
#if wbUSE_PALETTE_MODULES
#if wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE
    wxUnusedVar(containerWindow);
    
    // TODO: we need to add m_customToolBars to each wbPaletteNotebook.
    // So wbPaletteNotebook must be a proper class, and not a define as
    // in wbelementdescriptions.h.
    
    if (nb)
        return & nb->GetCustomToolbars();
#else
    wbNotebookPalette* notebookPalette = wxDynamicCast(nb, wbNotebookPalette);
    wbChoicebookPalette* choicebookPalette = wxDynamicCast(nb, wbChoicebookPalette);
    if (notebookPalette)
        return & notebookPalette->GetCustomToolbars();
    else if (choicebookPalette)
        return & choicebookPalette->GetCustomToolbars();
    
#endif
    return NULL;
#else
#if wbUSE_TOOL_PALETTE
    return & containerWindow->m_customToolBars;
#endif
#endif
}

// Shows the named palette
void wbDialogEditorContainerWindow::ShowPalette(const wxString& paletteName)
{
#if wbUSE_PALETTE_MODULES
    // TODO
#else
#if wbUSE_TOOL_PALETTE
    if (m_paletteNotebook)
    {
        wxWindow* oldFocus = wxWindow::FindFocus();
        int i;
        for (i = 0; i < (int) m_paletteNotebook->GetPageCount(); i++)
        {
            wxWindow* page = m_paletteNotebook->GetPage(i);
            if (page->GetName() == paletteName)
            {
                m_paletteNotebook->SetSelection(i);
                if (oldFocus)
                    oldFocus->SetFocus();
                break;
            }
        }
    }
#endif
#endif
}

void wbDialogEditorContainerWindow::OnMoveSash(wxSplitterEvent& event)
{
    int pos = event.GetSashPosition();
    wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
    if (dialogModule)
    {
        if (event.GetId() == wbID_DIALOG_EDITOR_SPLITTER)
            dialogModule->SetEditorSplitterSize(pos);
        else if (event.GetId() == wbID_PROPERTY_EDITOR_SPLITTER)
            dialogModule->SetPropertyEditorSplitterSize(pos);
    }
}

// Resizes the content.
void wbDialogEditorContainerWindow::OnSize(wxSizeEvent& event)
{
#if wbUSE_PALETTE_MODULES
    if (!m_splitterWindow || !m_paletteSwitcherCtrl)
        return;
#else
    if (!m_splitterWindow || (!m_toolbarWindow && !m_paletteNotebook))
        return;
#endif

    wxSize toolbarWindowSize;

#if wbUSE_PALETTE_MODULES
    toolbarWindowSize = m_paletteSwitcherCtrl->GetBestControlSize();    
#else
    if (m_paletteNotebook)
    {
#if wbUSE_TOOL_PALETTE && wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE
        wbAuiNotebookPalette* nb = wxDynamicCast(m_paletteNotebook, wbAuiNotebookPalette);
        if (nb)
        {
            wxWindow* firstPage = m_paletteNotebook->GetPage(0);
            wxSize firstPageSize = firstPage->GetSize();
            toolbarWindowSize = wxSize(100, nb->GetHeightForPageHeight(firstPageSize.y));
        }
        else
#endif
            toolbarWindowSize = m_paletteNotebook->GetBestSize();
    }
    else if (m_toolbarWindow)
        toolbarWindowSize = m_toolbarWindow->GetBestSize();
#endif
    // wbUSE_PALETTE_MODULES

    wxSize sz = GetClientSize();
    // wxLogDebug(wxT("wbDialogEditorContainerWindow::OnSize: %d, %d"), sz.x, sz.y);
#ifdef __WXGTK__
    // For some reason we get an OnSize event with a very small
    // window size, so ignore this initially or it will mess up
    // the splitter position.
    if (sz.x < 10 || sz.y < 10)
        return;
#endif
    if (m_toolbarWindow)
        m_toolbarWindow->SetSize(0, 0, sz.x, toolbarWindowSize.y);

#if wbUSE_PALETTE_MODULES
    m_paletteSwitcherCtrl->SetSize(0, 0, sz.x, toolbarWindowSize.y);
#else
    if (m_paletteNotebook)
        m_paletteNotebook->SetSize(0, 0, sz.x, toolbarWindowSize.y);
#endif
    m_splitterWindow->SetSize(0, toolbarWindowSize.y, sz.x, sz.y - toolbarWindowSize.y);
}

// On idle processing
void wbDialogEditorContainerWindow::OnIdle(wxIdleEvent& event)
{
    if (m_doDelayedProcessing && m_splitterWindow)
    {
        // Only set the gravity when window sizes have settled down, or will
        // compute the wrong sash position.
        // Could also do a sanity check on sash width and window width in case we reduced
        // the size of the window without reducing sash size. Should really
        // save the 2nd window size, not 1st window size.
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wxSize sz = m_splitterWindow->GetSize();
        int propertyEditorWindowSize = dialogModule->GetPropertyEditorWindowSize();
        if (propertyEditorWindowSize > 0)
        {
            int sashPos = sz.x - propertyEditorWindowSize;
            if (sashPos > 0)
                m_splitterWindow->SetSashPosition(sashPos);
        }

        m_splitterWindow->SetSashGravity(1.0);
        m_doDelayedProcessing = false;
    }
    event.Skip();
}

/*!
 * wbDialogEditorToolbarContainer manages the toolbars for this view.
 */

#include "bitmaps/vert.xpm"
#include "bitmaps/horiz.xpm"
#include "bitmaps/alignb.xpm"
#include "bitmaps/alignl.xpm"
#include "bitmaps/alignr.xpm"
#include "bitmaps/alignt.xpm"
#include "bitmaps/stretchvert.xpm"
#include "bitmaps/stretchhoriz.xpm"
#include "bitmaps/borderl.xpm"
#include "bitmaps/borderr.xpm"
#include "bitmaps/bordert.xpm"
#include "bitmaps/borderb.xpm"
#include "bitmaps/stretch.xpm"
#include "bitmaps/controls.xpm"
#include "bitmaps/static.xpm"
#include "bitmaps/book16x16.xpm"
#include "bitmaps/picker16x16.xpm"
#include "bitmaps/insertsizer.xpm"
#include "bitmaps/sizerhelp.xpm"
#include "bitmaps/insertwindow.xpm"
#include "bitmaps/insertadvanced.xpm"
#include "bitmaps/insertmenu.xpm"
#include "bitmaps/inserttool.xpm"
#include "bitmaps/insertcustomcontrol.xpm"
#include "bitmaps/helpclass.xpm"

IMPLEMENT_CLASS(wbDialogEditorToolbarContainer, wxWindow)
BEGIN_EVENT_TABLE(wbDialogEditorToolbarContainer, wxWindow)
    EVT_SIZE(wbDialogEditorToolbarContainer::OnSize)
    EVT_MENU(wbID_INSERT_CONTROL, wbDialogEditorToolbarContainer::OnNewControl)
    EVT_MENU(wbID_INSERT_BOOK, wbDialogEditorToolbarContainer::OnNewBook)
    EVT_MENU(wbID_INSERT_PICKER, wbDialogEditorToolbarContainer::OnNewPicker)
    EVT_MENU(wbID_INSERT_STATIC_CONTROL, wbDialogEditorToolbarContainer::OnNewStatic)
    EVT_MENU(wbID_INSERT_SIZER, wbDialogEditorToolbarContainer::OnNewSizer)
    EVT_MENU(wbID_INSERT_WINDOW, wbDialogEditorToolbarContainer::OnNewWindow)
    EVT_MENU(wbID_INSERT_ADVANCED, wbDialogEditorToolbarContainer::OnNewAdvanced)
    EVT_MENU(wbID_INSERT_CUSTOM_CONTROL, wbDialogEditorToolbarContainer::OnNewCustomControl)
#if wbUSE_FRAME_EDITOR
    EVT_MENU(wbID_INSERT_MENUBAR_ELEMENT, wbDialogEditorToolbarContainer::OnNewMenuBarElement)
#endif
#if wbUSE_TOOLBAR
    EVT_MENU(wbID_INSERT_TOOLBAR_ELEMENT, wbDialogEditorToolbarContainer::OnNewToolBarElement)
#endif
    EVT_UPDATE_UI(wbID_INSERT_CONTROL, wbDialogEditorToolbarContainer::OnUpdateNewElement)
    EVT_UPDATE_UI(wbID_INSERT_BOOK, wbDialogEditorToolbarContainer::OnUpdateNewElement)
    EVT_UPDATE_UI(wbID_INSERT_PICKER, wbDialogEditorToolbarContainer::OnUpdateNewElement)
    EVT_UPDATE_UI(wbID_INSERT_STATIC_CONTROL, wbDialogEditorToolbarContainer::OnUpdateNewElement)
    EVT_UPDATE_UI(wbID_INSERT_SIZER, wbDialogEditorToolbarContainer::OnUpdateNewElement)
    EVT_UPDATE_UI(wbID_INSERT_WINDOW, wbDialogEditorToolbarContainer::OnUpdateNewElement)
    EVT_UPDATE_UI(wbID_INSERT_ADVANCED, wbDialogEditorToolbarContainer::OnUpdateNewElement)
    EVT_UPDATE_UI(wbID_INSERT_CUSTOM_CONTROL, wbDialogEditorToolbarContainer::OnUpdateNewElement)
#if wbUSE_FRAME_EDITOR
    EVT_UPDATE_UI(wbID_INSERT_MENUBAR_ELEMENT, wbDialogEditorToolbarContainer::OnUpdateNewMenuBarElement)
#endif
#if wbUSE_TOOLBAR
    EVT_UPDATE_UI(wbID_INSERT_TOOLBAR_ELEMENT, wbDialogEditorToolbarContainer::OnUpdateNewToolBarElement)
#endif

END_EVENT_TABLE()

wbDialogEditorToolbarContainer::wbDialogEditorToolbarContainer(wxWindow* parent, wxWindowID id,
  const wxPoint& pos, const wxSize& size, long style):
    wxWindow(parent, id, pos, size, style)
{
    CreateToolbars();
    FitToToolbars();

    m_controlMenu = new wxMenu;
    m_staticControlMenu = new wxMenu;
    m_sizerMenu = new wxMenu;
    m_windowMenu = new wxMenu;
    m_advancedMenu = new wxMenu;
    m_customControlMenu = NULL;
#if wbUSE_FRAME_EDITOR
    m_menuBarElementMenu = new wxMenu;
#endif
#if wbUSE_TOOLBAR
    m_toolBarElementMenu = new wxMenu;
#endif
    m_pickerMenu = new wxMenu;
    m_bookMenu = new wxMenu;

    m_controlMenu->Append(wbID_NEW_BUTTON, wbPrependCtrlAccel(_T("wxButton\tAlt+B")));
    m_controlMenu->Append(wbID_NEW_BITMAP_BUTTON, _T("wxBitmapButton\tAlt+P"));
    m_controlMenu->Append(wbID_NEW_TOGGLEBUTTON, _T("wxToggleButton"));
    m_controlMenu->Append(wbID_NEW_COMBOBOX, _T("wxComboBox\tAlt+Y"));
    m_controlMenu->Append(wbID_NEW_CHOICE, _T("wxChoice\tAlt+U"));
    m_controlMenu->Append(wbID_NEW_LISTBOX, _T("wxListBox\tAlt+L"));
    m_controlMenu->Append(wbID_NEW_SPINBUTTON, _T("wxSpinButton\tAlt+N"));
    m_controlMenu->Append(wbID_NEW_SPINCTRL, _T("wxSpinCtrl\tAlt+S"));
    m_controlMenu->Append(wbID_NEW_TEXTCTRL_SINGLE, _("wxTextCtrl (single-line)\tAlt+T"));
    m_controlMenu->Append(wbID_NEW_TEXTCTRL_MULTIPLE, _("wxTextCtrl (multiline)\tAlt+M"));
    m_controlMenu->Append(wbID_NEW_RADIOBUTTON, _T("wxRadioButton\tAlt+R"));
    m_controlMenu->Append(wbID_NEW_RADIOBOX, _T("wxRadioBox\tAlt+O"));
    m_controlMenu->Append(wbID_NEW_CHECKBOX, _T("wxCheckBox\tAlt+C"));
    m_controlMenu->Append(wbID_NEW_SLIDER, wbPrependCtrlAccel(_T("wxSlider\tAlt+E")));
    m_controlMenu->Append(wbID_NEW_SCROLLBAR, _T("wxScrollBar"));

    m_controlMenu->Append(wbID_NEW_CHECKLISTBOX, _T("wxCheckListBox"));
    m_controlMenu->Append(wbID_NEW_CONTEXT_HELP_BUTTON, _("wxContextHelpButton"));

    m_controlMenu->AppendSeparator();
    m_controlMenu->Append(wbID_NEW_SPACER, _("Spacer\tAlt+Space"));

    m_pickerMenu->Append(wbID_NEW_DATEPICKERCTRL, _T("wxDatePickerCtrl"));

#if wbUSE_FONTPICKER && wbUSE_COLOURPICKER && wbUSE_FILEPICKER && wbUSE_DIRPICKER
    m_pickerMenu->Append(wbID_NEW_COLOURPICKERCTRL, _("wxColourPickerCtrl"));
    m_pickerMenu->Append(wbID_NEW_FONTPICKERCTRL, _("wxFontPickerCtrl"));
    m_pickerMenu->Append(wbID_NEW_FILEPICKERCTRL, _("wxFilePickerCtrl"));
    m_pickerMenu->Append(wbID_NEW_DIRPICKERCTRL, _("wxDirPickerCtrl"));
#endif

    m_bookMenu->Append(wbID_NEW_NOTEBOOK, _T("wxNotebook"));
#if wbUSE_AUI_SUPPORT
    m_bookMenu->Append(wbID_NEW_AUINOTEBOOK, _T("wxAuiNotebook"));
#endif
    m_bookMenu->Append(wbID_NEW_LISTBOOK, _T("wxListbook"));
    m_bookMenu->Append(wbID_NEW_CHOICEBOOK, _("wxChoicebook"));
#if wbUSE_TREEBOOK
    m_bookMenu->Append(wbID_NEW_TREEBOOK, _("wxTreebook"));
#endif
#if wbUSE_TOOLBOOK
    m_bookMenu->Append(wbID_NEW_TOOLBOOK, _("wxToolbook"));
#endif

    m_windowMenu->Append(wbID_NEW_PANEL, _T("wxPanel\tAlt+Z"));
    m_windowMenu->Append(wbID_NEW_SCROLLED_WINDOW, _T("wxScrolledWindow"));
    m_windowMenu->Append(wbID_NEW_SPLITTER_WINDOW, _T("wxSplitterWindow"));
    m_windowMenu->Append(wbID_NEW_SASH_WINDOW, _T("wxSashWindow"));
    m_windowMenu->Append(wbID_NEW_SASH_LAYOUT_WINDOW, _T("wxSashLayoutWindow"));
#if wbUSE_WIZARD
    m_windowMenu->Append(wbID_NEW_WIZARD_PAGE, _T("wxWizardPage"));
#endif
#if wbUSE_STATUSBAR
    m_windowMenu->Append(wbID_NEW_STATUSBAR, _T("wxStatusBar"));
#endif
#if wbUSE_COLLAPSIBLEPANE
    m_windowMenu->Append(wbID_NEW_COLLAPSIBLEPANE, _("wxCollapsiblePane"));
#endif

    m_advancedMenu->Append(wbID_NEW_FOREIGN, _("Foreign Window\tAlt+F"));
#if wbUSE_RICHTEXTCTRL
    m_advancedMenu->Append(wbID_NEW_RICHTEXTCTRL, _("wxRichTextCtrl"));
#endif
    m_advancedMenu->Append(wbID_NEW_LISTCTRL, _T("wxListCtrl"));
    m_advancedMenu->Append(wbID_NEW_TREECTRL, _T("wxTreeCtrl"));
    m_advancedMenu->Append(wbID_NEW_DIRCTRL, _T("wxDirCtrl"));
    m_advancedMenu->Append(wbID_NEW_CALENDARCTRL, _T("wxCalendarCtrl"));
    m_advancedMenu->Append(wbID_NEW_GRID, _T("wxGrid"));
    m_advancedMenu->Append(wbID_NEW_HTML_WINDOW, _T("wxHtmlWindow"));
    m_advancedMenu->Append(wbID_NEW_GLCANVAS, _T("wxGLCanvas"));
#if wbUSE_COMBOCTRL
    m_advancedMenu->Append(wbID_NEW_COMBOCTRL, _("wxComboCtrl"));
    m_advancedMenu->Append(wbID_NEW_OWNERDRAWNCOMBOBOX, _("wxOwnerDrawnComboBox"));
    m_advancedMenu->Append(wbID_NEW_BITMAPCOMBOBOX, _("wxBitmapComboBox"));
#endif
#if wbUSE_SIMPLEHTMLLISTBOX
    m_advancedMenu->Append(wbID_NEW_HTMLLISTBOX, _("wxHtmlListBox"));
    m_advancedMenu->Append(wbID_NEW_SIMPLEHTMLLISTBOX, _("wxSimpleHtmlListBox"));
#endif
#if wbUSE_HYPERLINKCTRL
    m_advancedMenu->Append(wbID_NEW_HYPERLINKCTRL, _("wxHyperlinkCtrl"));
#endif
#if wbUSE_MEDIACTRL
    m_advancedMenu->Append(wbID_NEW_MEDIACTRL, _("wxMediaCtrl"));
#endif
    m_advancedMenu->Append(wbID_NEW_SEARCHCTRL, _("wxSearchCtrl"));

    m_staticControlMenu->Append(wbID_NEW_STATIC_TEXT, _T("wxStaticText\tAlt+A"));
    m_staticControlMenu->Append(wbID_NEW_STATIC_BITMAP, _T("wxStaticBitmap\tAlt+Q"));
    m_staticControlMenu->Append(wbID_NEW_STATIC_BOX, _T("wxStaticBox\tAlt+K"));
    m_staticControlMenu->Append(wbID_NEW_STATIC_LINE_HORIZ, _T("wxStaticLine (horizontal)\tAlt+I"));
    m_staticControlMenu->Append(wbID_NEW_STATIC_LINE_VERT, _T("wxStaticLine (vertical)\tAlt+J"));
    m_staticControlMenu->Append(wbID_NEW_GAUGE, _T("wxGauge\tAlt+G"));
#if wbUSE_ANIMATIONCTRL
    m_staticControlMenu->Append(wbID_NEW_ANIMATIONCTRL, _("wxAnimationCtrl"));
#endif

    m_sizerMenu->Append(wbID_NEW_SIZER_BOX_HORIZ, wbPrependCtrlAccel(_T("wxBoxSizer (horizontal)\tAlt+H")));
    m_sizerMenu->Append(wbID_NEW_SIZER_BOX_VERT, wbPrependCtrlAccel(_T("wxBoxSizer (vertical)\tAlt+V")));
    m_sizerMenu->Append(wbID_NEW_SIZER_STATICBOX_HORIZ, _T("wxStaticBoxSizer (horizontal)"));
    m_sizerMenu->Append(wbID_NEW_SIZER_STATICBOX_VERT, _T("wxStaticBoxSizer (vertical)"));
    m_sizerMenu->Append(wbID_NEW_SIZER_GRID, _T("wxGridSizer"));
    m_sizerMenu->Append(wbID_NEW_SIZER_FLEX, _T("wxFlexGridSizer"));
#if wbUSE_GRID_BAG_SIZER
    // if (wxGetApp().GetShareware().IsFeatureEnabled(wbFEATURE_GRIDBAGSIZER))
        m_sizerMenu->Append(wbID_NEW_SIZER_GRID_BAG, _T("wxGridBagSizer"));
#endif
#if wbUSE_STDDIALOGBUTTONSIZER
    m_sizerMenu->Append(wbID_NEW_STDDIALOGBUTTONSIZER, _T("wxStdDialogButtonSizer"));
#endif
    m_sizerMenu->Append(wbID_NEW_SPACER, _("Spacer\tAlt+Space"));

#if wbUSE_FRAME_EDITOR
    m_menuBarElementMenu->Append(wbID_NEW_MENUBAR, wxT("wxMenuBar"));
    m_menuBarElementMenu->AppendSeparator();
    m_menuBarElementMenu->Append(wbID_NEW_MENU, wxT("wxMenu"));
    m_menuBarElementMenu->Append(wbID_NEW_MENU_ITEM, _("Menu item"));
    m_menuBarElementMenu->Append(wbID_NEW_SUBMENU, _("Submenu"));
    m_menuBarElementMenu->Append(wbID_NEW_MENU_SEPARATOR, _("Separator"));
#endif
#if wbUSE_TOOLBAR
    m_toolBarElementMenu->Append(wbID_NEW_TOOLBAR, wxT("wxToolBar"));
    m_toolBarElementMenu->AppendSeparator();
    m_toolBarElementMenu->Append(wbID_NEW_TOOL_BUTTON, _("Button tool"));
    m_toolBarElementMenu->Append(wbID_NEW_TOOL_CHOICE, _("wxChoice tool"));
    m_toolBarElementMenu->Append(wbID_NEW_TOOL_COMBOBOX, _("wxComboBox tool"));
    m_toolBarElementMenu->Append(wbID_NEW_TOOL_TEXTCTRL, _("wxTextCtrl tool"));
    m_toolBarElementMenu->Append(wbID_NEW_TOOL_SPINCTRL, _("wxSpinCtrl tool"));
    m_toolBarElementMenu->AppendSeparator();
    m_toolBarElementMenu->Append(wbID_NEW_TOOL_SEPARATOR, _("Separator"));
#endif
}

wbDialogEditorToolbarContainer::~wbDialogEditorToolbarContainer()
{
    delete m_controlMenu;
    delete m_staticControlMenu;
    delete m_sizerMenu;
    delete m_windowMenu;
    delete m_advancedMenu;
#if wbUSE_FRAME_EDITOR
    delete m_menuBarElementMenu;
#endif
#if wbUSE_TOOLBAR
    delete m_toolBarElementMenu;
#endif
    if (m_customControlMenu)
        delete m_customControlMenu;
    delete m_pickerMenu;
    delete m_bookMenu;
}

/// Initialise the toolbars.
void wbDialogEditorToolbarContainer::CreateToolbars()
{
    wxBitmap toolBarBitmaps[40];

    toolBarBitmaps[0] = wxBitmap(alignl_xpm);
    toolBarBitmaps[1] = wxBitmap(alignr_xpm);
    toolBarBitmaps[2] = wxBitmap(alignb_xpm);
    toolBarBitmaps[3] = wxBitmap(alignt_xpm);
    toolBarBitmaps[4] = wxBitmap(vert_xpm);
    toolBarBitmaps[5] = wxBitmap(horiz_xpm);
    toolBarBitmaps[6] = wxBitmap(stretchhoriz_xpm);
    toolBarBitmaps[7] = wxBitmap(stretchvert_xpm);
    toolBarBitmaps[8] = wxBitmap(borderl_xpm);
    toolBarBitmaps[9] = wxBitmap(borderr_xpm);
    toolBarBitmaps[10] = wxBitmap(bordert_xpm);
    toolBarBitmaps[11] = wxBitmap(borderb_xpm);
    toolBarBitmaps[12] = wxBitmap(stretch_xpm);
    toolBarBitmaps[13] = wxBitmap(controls_xpm);
    toolBarBitmaps[14] = wxBitmap(static_xpm);
    toolBarBitmaps[15] = wxBitmap(insertsizer_xpm);
    toolBarBitmaps[16] = wxBitmap(sizerhelp_xpm);
    toolBarBitmaps[17] = wxBitmap(insertwindow_xpm);
#if wbUSE_FRAME_EDITOR
    toolBarBitmaps[18] = wxBitmap(insertmenu_xpm);
#endif
#if wbUSE_TOOLBAR
    toolBarBitmaps[19] = wxBitmap(inserttool_xpm);
#endif
    toolBarBitmaps[20] = wxBitmap(helpclass_xpm);
    toolBarBitmaps[21] = wxBitmap(insertcustomcontrol_xpm);
    toolBarBitmaps[22] = wxBitmap(book16x16_xpm);
    toolBarBitmaps[23] = wxBitmap(picker16x16_xpm);
    toolBarBitmaps[24] = wxBitmap(insertadvanced_xpm);
    wxSize toolBarSize = wxDefaultSize;

#ifdef __WXMAC__
    toolBarSize = wxSize(100, 30);
#endif

    wxBestToolBar* toolBar = new wxBestToolBar(this, -1, wxDefaultPosition, toolBarSize, wxTB_FLAT|wxTB_NODIVIDER|wxTB_NOALIGN );

    toolBar->AddTool(wbID_INSERT_CONTROL, wxEmptyString, toolBarBitmaps[13], wxNullBitmap, wxITEM_NORMAL, _("Insert a control"));
    toolBar->AddTool(wbID_INSERT_STATIC_CONTROL, wxEmptyString, toolBarBitmaps[14], wxNullBitmap, wxITEM_NORMAL, _("Insert a static control"));
    toolBar->AddTool(wbID_INSERT_PICKER, wxEmptyString, toolBarBitmaps[23], wxNullBitmap, wxITEM_NORMAL, _("Insert a picker control"));
    toolBar->AddTool(wbID_INSERT_BOOK, wxEmptyString, toolBarBitmaps[22], wxNullBitmap, wxITEM_NORMAL, _("Insert a book control"));
    toolBar->AddTool(wbID_INSERT_WINDOW, wxEmptyString, toolBarBitmaps[17], wxNullBitmap, wxITEM_NORMAL, _("Insert a container window"));
    toolBar->AddTool(wbID_INSERT_ADVANCED, wxEmptyString, toolBarBitmaps[24], wxNullBitmap, wxITEM_NORMAL, _("Insert an advanced control"));
    toolBar->AddTool(wbID_INSERT_SIZER, wxEmptyString, toolBarBitmaps[15], wxNullBitmap, wxITEM_NORMAL, _("Insert a sizer"));
#if wbUSE_FRAME_EDITOR
    toolBar->AddTool(wbID_INSERT_MENUBAR_ELEMENT, wxEmptyString, toolBarBitmaps[18], wxNullBitmap, wxITEM_NORMAL, _("Insert a menubar element"));
#endif
#if wbUSE_FRAME_EDITOR
    toolBar->AddTool(wbID_INSERT_TOOLBAR_ELEMENT, wxEmptyString, toolBarBitmaps[19], wxNullBitmap, wxITEM_NORMAL, _("Insert a toolbar element"));
#endif
#if wbUSE_CUSTOM_CONTROLS
    toolBar->AddTool(wbID_INSERT_CUSTOM_CONTROL, wxEmptyString, toolBarBitmaps[21], wxNullBitmap, wxITEM_NORMAL, _("Insert a custom control"));
#endif
    toolBar->AddSeparator();

    toolBar->AddTool(wbID_ALIGN_LEFT, wxEmptyString, toolBarBitmaps[0], wxNullBitmap, wxITEM_CHECK, _("Align left"));
    toolBar->AddTool(wbID_ALIGN_RIGHT, wxEmptyString, toolBarBitmaps[1], wxNullBitmap, wxITEM_CHECK, _("Align right"));
    toolBar->AddTool(wbID_ALIGN_CENTRE_HORIZ, wxEmptyString, toolBarBitmaps[5], wxNullBitmap, wxITEM_CHECK, _("Align centre horizontally"));
    toolBar->AddTool(wbID_ALIGN_STRETCH_HORIZ, wxEmptyString, toolBarBitmaps[6], wxNullBitmap, wxITEM_CHECK, _("Expand horizontally"));
    toolBar->AddSeparator();
    toolBar->AddTool(wbID_ALIGN_TOP, wxEmptyString, toolBarBitmaps[3], wxNullBitmap, wxITEM_CHECK, _("Align top"));
    toolBar->AddTool(wbID_ALIGN_BOTTOM, wxEmptyString, toolBarBitmaps[2], wxNullBitmap, wxITEM_CHECK, _("Align bottom"));
    toolBar->AddTool(wbID_ALIGN_CENTRE_VERT, wxEmptyString, toolBarBitmaps[4], wxNullBitmap, wxITEM_CHECK, _("Align centre vertically"));
    toolBar->AddTool(wbID_ALIGN_STRETCH_VERT, wxEmptyString, toolBarBitmaps[7], wxNullBitmap, wxITEM_CHECK, _("Expand vertically"));
    toolBar->AddSeparator();
    toolBar->AddTool(wbID_BORDER_LEFT, wxEmptyString, toolBarBitmaps[8], wxNullBitmap, wxITEM_CHECK, _("Left border"));
    toolBar->AddTool(wbID_BORDER_TOP, wxEmptyString, toolBarBitmaps[10], wxNullBitmap, wxITEM_CHECK, _("Top border"));
    toolBar->AddTool(wbID_BORDER_RIGHT, wxEmptyString, toolBarBitmaps[9], wxNullBitmap, wxITEM_CHECK, _("Right border"));
    toolBar->AddTool(wbID_BORDER_BOTTOM, wxEmptyString, toolBarBitmaps[11], wxNullBitmap, wxITEM_CHECK, _("Bottom border"));
    toolBar->AddSeparator();
    toolBar->AddTool(wbID_STRETCH_FACTOR, wxEmptyString, toolBarBitmaps[12], wxNullBitmap, wxITEM_CHECK, _("Toggle the stretch factor"));
    toolBar->AddSeparator();
    toolBar->AddTool(wbID_DESCRIBE_ELEMENT, wxEmptyString, toolBarBitmaps[16], wxNullBitmap, wxITEM_CHECK, _("Describe the selected item."));    
    toolBar->AddTool(wbID_CLASS_HELP, wxEmptyString, toolBarBitmaps[20], wxNullBitmap, wxITEM_NORMAL, _("Show wxWidgets help on this class."));    
    toolBar->Realize();

//    toolBar->SetSize(wxSize(400, 26));

    AddToolbar(toolBar);

    wxSetWindowToNotebookColour(toolBar);
}

/// Adds a toolbar to this window.
void wbDialogEditorToolbarContainer::AddToolbar(wxBestToolBar* toolBar)
{
    wxPoint pos(0, 0);
    wxObjectList::compatibility_iterator node = m_toolbars.GetLast();
    if (node)
    {
        wxBestToolBar* tbar = (wxBestToolBar*) node->GetData();
        wxRect toolBarRect = tbar->GetRect();
        pos.y = toolBarRect.GetBottom();
    }

    m_toolbars.Append(toolBar);

    toolBar->Move(pos.x, pos.y);
}
    
/// Fits the window around the toolbars.
void wbDialogEditorToolbarContainer::FitToToolbars()
{
    wxSize sz(0, 0);
    wxObjectList::compatibility_iterator node = m_toolbars.GetFirst();
    while (node)
    {
        wxBestToolBar* tbar = (wxBestToolBar*) node->GetData();
        wxSize toolBarSize = tbar->GetSize();
#ifdef __WXMSW__
//        toolBarSize.y += 4;
#endif
        if (toolBarSize.x > sz.x)
            sz.x = toolBarSize.x;
        sz.y += toolBarSize.y;

        node = node->GetNext();
    }
    SetClientSize(sz.x, sz.y);
}

void wbDialogEditorToolbarContainer::OnSize(wxSizeEvent& event)
{
    wxSize sz = GetClientSize();
    wxObjectList::compatibility_iterator node = m_toolbars.GetFirst();
    while (node)
    {
        wxBestToolBar* tbar = (wxBestToolBar*) node->GetData();
        wxSize toolBarSize = tbar->GetSize();
        tbar->SetSize(wxSize(sz.x, toolBarSize.y));

        node = node->GetNext();
    }
}

/// Show the control menu.
void wbDialogEditorToolbarContainer::OnNewControl(wxCommandEvent& event)
{
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);
    PopupMenu(m_controlMenu, ptClient);
}

/// Show the static control menu.
void wbDialogEditorToolbarContainer::OnNewStatic(wxCommandEvent& event)
{
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);
    PopupMenu(m_staticControlMenu, ptClient);
}

/// Show the book menu.
void wbDialogEditorToolbarContainer::OnNewBook(wxCommandEvent& event)
{
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);
    PopupMenu(m_bookMenu, ptClient);
}

/// Show the picker menu.
void wbDialogEditorToolbarContainer::OnNewPicker(wxCommandEvent& event)
{
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);
    PopupMenu(m_pickerMenu, ptClient);
}

/// Show the window menu.
void wbDialogEditorToolbarContainer::OnNewWindow(wxCommandEvent& event)
{
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);
    PopupMenu(m_windowMenu, ptClient);
}

/// Show the advanced menu.
void wbDialogEditorToolbarContainer::OnNewAdvanced(wxCommandEvent& event)
{
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);
    PopupMenu(m_advancedMenu, ptClient);
}

/// Show the sizer menu.
void wbDialogEditorToolbarContainer::OnNewSizer(wxCommandEvent& event)
{
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);
    PopupMenu(m_sizerMenu, ptClient);
}

/// Show the menubar element menu.
void wbDialogEditorToolbarContainer::OnNewMenuBarElement(wxCommandEvent& event)
{
#if wbUSE_FRAME_EDITOR
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);
    PopupMenu(m_menuBarElementMenu, ptClient);
#endif
}

/// Show the menubar element menu.
void wbDialogEditorToolbarContainer::OnNewToolBarElement(wxCommandEvent& event)
{
#if wbUSE_TOOLBAR
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);
    PopupMenu(m_toolBarElementMenu, ptClient);
#endif
}

/// Show the window menu.
void wbDialogEditorToolbarContainer::OnNewCustomControl(wxCommandEvent& event)
{
#if wbUSE_CUSTOM_CONTROLS
    wxPoint pt = wxGetMousePosition();
    wxPoint ptClient = ScreenToClient(pt);

    // Create the custom control menu on demand
    wxArrayString customControlNames;
    wxGetApp().GetCustomControlDefinitions().GetNames(customControlNames);
    if (customControlNames.GetCount() > 0)
    {
        if (m_customControlMenu)
            delete m_customControlMenu;

        m_customControlMenu = new wxMenu;
        size_t i;
        for (i = 0; i < customControlNames.GetCount(); i++)
        {
            m_customControlMenu->Append(wbID_NEW_CUSTOM_CONTROL_START + i, customControlNames[i]);
        }

        PopupMenu(m_customControlMenu, ptClient);
    }
    else
    {
        int ans = wxMessageBox(_("There are no custom control definitions yet.\nWould you like to see the Custom Controls editor?"),
            _("Custom Controls"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame());
        if (ans == wxYES)
        {
            wxGetApp().ShowSettings(_("Custom Controls"));
        }
        return;
    }
#endif
}

void wbDialogEditorToolbarContainer::OnUpdateNewElement(wxUpdateUIEvent& event)
{
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    event.Enable(doc != NULL &&
        !doc->GetProxy()->IsKindOf(CLASSINFO(wbStandaloneMenuBarProxy)) &&
        !doc->GetProxy()->IsKindOf(CLASSINFO(wbStandaloneMenuProxy)) &&
        ((doc->GetProxy() && doc->GetProxy()->IsContainer()) ||
        (doc->GetProxy() && doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsContainer())));
}

/// Update the menubar element menu.
void wbDialogEditorToolbarContainer::OnUpdateNewMenuBarElement(wxUpdateUIEvent& event)
{
#if wbUSE_FRAME_EDITOR
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    wbDialogDocument* topLevelDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
    event.Enable(doc != NULL && topLevelDoc != NULL &&
        (topLevelDoc->GetProxy()->IsKindOf(CLASSINFO(wbFrameProxy)) ||
        topLevelDoc->GetProxy()->IsKindOf(CLASSINFO(wbStandaloneMenuProxy)) ||
        topLevelDoc->GetProxy()->IsKindOf(CLASSINFO(wbStandaloneMenuBarProxy))
        ) &&
        ((doc->GetProxy() && doc->GetProxy()->IsContainer()) ||
        (doc->GetProxy() && doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsContainer())));
#endif
}

/// Update the toolbar element menu.
void wbDialogEditorToolbarContainer::OnUpdateNewToolBarElement(wxUpdateUIEvent& event)
{
#if wbUSE_TOOLBAR
    wbDialogDocument* doc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_DOCUMENT_OR_CHILD), wbDialogDocument);
    if (doc && doc->GetProxy())
    {
        event.Enable(
            !doc->GetProxy()->IsKindOf(CLASSINFO(wbStandaloneMenuProxy)) &&
            !doc->GetProxy()->IsKindOf(CLASSINFO(wbStandaloneMenuBarProxy)) &&

              (doc->GetProxy()->IsContainer() || doc->GetProxy()->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                     (doc->GetProxy()->GetParent() && doc->GetProxy()->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))));
        return;
    }
    event.Enable(FALSE);
#endif
}

/*!
 * wbDialogEditorCodeWindow represents a page showing code
 * (.h, .cpp, XRC, ...) and a panel with a Copy to Clipboard
 * button.
 */

IMPLEMENT_CLASS(wbDialogEditorCodeWindow, wxPanel)

BEGIN_EVENT_TABLE(wbDialogEditorCodeWindow, wxPanel)
    EVT_BUTTON(wbID_SOURCE_EDITOR_COPY_CODE_TO_CLIPBOARD, wbDialogEditorCodeWindow::OnCopyToClipboard)
    EVT_BUTTON(wbID_SOURCE_EDITOR_RELOAD, wbDialogEditorCodeWindow::OnReload)
    EVT_BUTTON(wbID_SOURCE_EDITOR_SAVE, wbDialogEditorCodeWindow::OnSaveText)
    EVT_BUTTON(wbID_SOURCE_EDITOR_REGENERATE, wbDialogEditorCodeWindow::OnRegenerate)
    EVT_UPDATE_UI(wbID_SOURCE_EDITOR_SAVE, wbDialogEditorCodeWindow::OnUpdateSaveText)
    EVT_BUTTON(wbID_SOURCE_EDITOR_OPEN, wbDialogEditorCodeWindow::OnOpenFile)
    EVT_UPDATE_UI(wbID_SOURCE_EDITOR_OPEN, wbDialogEditorCodeWindow::OnUpdateOpenFile)

    EVT_MENU(pmID_FIND, wbDialogEditorCodeWindow::OnFind)
    EVT_MENU(pmID_REPLACE, wbDialogEditorCodeWindow::OnReplace)
    EVT_UPDATE_UI(pmID_FIND, wbDialogEditorCodeWindow::OnUpdateFind)
    EVT_UPDATE_UI(pmID_REPLACE, wbDialogEditorCodeWindow::OnUpdateReplace)

    //EVT_STC_CHARADDED(wxID_ANY, wbDialogEditorCodeWindow::OnTextModified)
END_EVENT_TABLE()

wbDialogEditorCodeWindow::wbDialogEditorCodeWindow(
#if wbUSE_EDITOR_SETTINGS
                                                const wxString& lang,
#else
                                                int lang,
#endif
                                                   wxWindow* parent, wxWindowID id,
                                                   const wxPoint& pos, const wxSize& size, long style):
    wxPanel(parent, id, pos, size, style)
{
    m_codeCtrl = NULL;
    m_filenameCtrl = NULL;
    m_doc = NULL;
    CreateWindows(lang);
    m_ignoreUpdates = false;
}

wbDialogEditorCodeWindow::~wbDialogEditorCodeWindow()
{
}

/// Initialise the windows.
void wbDialogEditorCodeWindow::CreateWindows(
#if wbUSE_EDITOR_SETTINGS
                                             const wxString& lang
#else
                                             int lang
#endif
                                             )
{
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxBoxSizer *item2 = new wxBoxSizer( wxHORIZONTAL );
    item0->Add( item2, 0, wxGROW|wxALIGN_CENTER_VERTICAL, 5 );

    wxButton *item1 = new wxButton( this, wbID_SOURCE_EDITOR_SAVE, _("&Save"), wxDefaultPosition, wxDefaultSize, 0 );
    item2->Add( item1, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
    item1->SetHelpText(_("Saves any changes you made in this editor."));

    wxButton *item3 = new wxButton( this, wbID_SOURCE_EDITOR_RELOAD, _("&Reload"), wxDefaultPosition, wxDefaultSize, 0 );
    item2->Add( item3, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM|wxRIGHT, 5 );
    item3->SetHelpText(_("Reloads the file."));

    wxButton *item4 = new wxButton( this, wbID_SOURCE_EDITOR_COPY_CODE_TO_CLIPBOARD, _("&Copy"), wxDefaultPosition, wxDefaultSize, 0 );
    item2->Add( item4, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM|wxRIGHT, 5 );
    item4->SetHelpText(_("Copies the selection or whole file to the clipboard."));

    wxButton *item5 = new wxButton( this, wbID_SOURCE_EDITOR_REGENERATE, _("Re&generate"), wxDefaultPosition, wxDefaultSize, 0 );
    item2->Add( item5, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM|wxRIGHT, 5 );
    item5->SetHelpText(_("Regenerates the code, with the option to regenerate completely from scratch."));

    m_filenameCtrl = new wxTextCtrl(this, -1, wxEmptyString, wxDefaultPosition, wxSize(10, -1), wxSUNKEN_BORDER|wxTE_READONLY);
    item2->Add( m_filenameCtrl, 1, /* wxGROW| */ wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM|wxRIGHT, 5 );
    m_filenameCtrl->SetHelpText(_("Shows the filename where the code is being saved."));

    wxButton *item6 = new wxButton( this, wbID_SOURCE_EDITOR_OPEN, _("..."), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    item2->Add( item6, 0, wxGROW|wxALIGN_CENTER_VERTICAL|wxTOP|wxBOTTOM|wxRIGHT, 5 );
    item6->SetHelpText(_("Changes the current filename."));

    // The code editor
    m_codeCtrl = new wbDialogCodeEditorCtrl(lang, this, -1, wxEmptyString, wxDefaultPosition, wxSize(20, 20), wxTE_RICH|wxTE_MULTILINE|wxSUNKEN_BORDER);
    item0->Add( m_codeCtrl, 1, wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5 );

    SetAutoLayout( TRUE );
    SetSizer( item0 );
}

/// Copies the text to the clipboard.
void wbDialogEditorCodeWindow::OnCopyToClipboard(wxCommandEvent& event)
{
    // Try to copy the selection first
    long int selFrom, selTo;
    m_codeCtrl->GetSelection(& selFrom, & selTo);
    if (selFrom != selTo)
    {
        m_codeCtrl->Copy();
        return;
    }

    // Copy the whole amount
    if (!wxTheClipboard->Open())
    {
        wxMessageBox(_("Sorry, could not open the clipboard."), _("Clipboard problem"), wxICON_EXCLAMATION|wxOK, pmGetProjectManager().GetCurrentFrame());
        return;
    }
    
    wxString value(m_codeCtrl->GetValue());
#ifdef __WXMSW__
    value.Replace(_T("\n"), _T("\r\n"));
#endif
    wxTextDataObject *data = new wxTextDataObject( value );
    
    if (!wxTheClipboard->SetData( data ))
    {
        wxTheClipboard->Close();
        wxMessageBox(_("Sorry, could not copy to the clipboard."), _("Clipboard problem"), wxICON_EXCLAMATION|wxOK, pmGetProjectManager().GetCurrentFrame());
    }
    else
    {
        wxTheClipboard->Close();
    }
}

/// Sets the code in the text control.
void wbDialogEditorCodeWindow::SetText(const wxString& text, bool discardEdits)
{
    if (m_codeCtrl)
    {
        // Retrieve the line at the top of the display.
        int firstLine = m_codeCtrl->GetFirstVisibleLine();
//        int currentPos = m_codeCtrl->GetCurrentPos();

        wxString value = m_codeCtrl->GetValue();
        wxString text1(text);

        // Too time-consuming
#if 0 // def __WXMSW__
        // value has 13, 10, while text has just 10
        wxString newLine;
        newLine += (wxChar) 13;
        value.Replace(newLine, wxEmptyString);
        text1.Replace(newLine, wxEmptyString);
#endif
        int len1 = text1.Length();
        int len2 = value.Length();

        if (value == text1)
        {
            // Do nothing
            if (discardEdits)
                m_codeCtrl->DiscardEdits();
        }
        else
            m_codeCtrl->SetValue(text);

        // Restore the view
        m_codeCtrl->ScrollToLine(firstLine);

        // Loses focus anyway
#if 0
        m_codeCtrl->SetCurrentPos(currentPos);
        m_codeCtrl->SetSelectionStart(currentPos);
        m_codeCtrl->SetSelectionEnd(currentPos);
#endif
    }
}

/// Sets the filename.
void wbDialogEditorCodeWindow::SetFilename(const wxString& filename)
{
    if (m_filenameCtrl)
        m_filenameCtrl->SetValue(filename);
}

/// Do the saving, taking source encoding into account
bool wbDialogEditorCodeWindow::DoSave(const wxString& filename, bool regenerate)
{
    if (!m_codeCtrl->IsModified())
        return true;

    wxString fname = filename;
    if (fname.IsEmpty())
    {
        fname = m_filenameCtrl->GetValue();
    }
    if (!fname.IsEmpty())
    {
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        wxString projectFilename, encoding;
        if (GetDocument() != NULL)
        {
            pmProject* project = GetDocument()->GetProject();
            wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(project);
            projectFilename = project->GetFilename();
            encoding = clientData->GetSourceEncoding();
        }

        m_codeCtrl->SaveFile(fname, projectFilename, encoding);
        if (pmGetProjectManager().GetConfigValueBool(wxT("General/ClearUndoOnSave")))
            m_codeCtrl->DiscardEdits();
        
        // Regenerate and reload
        if (regenerate)
        {
            wbDialogDocument* viewableDoc = ((wbDialogDocument*) m_doc->GetViewableDocument());

            int flags = wbSYNC_STYLE_XRC|wbSYNC_SAVE_IF_TEXT_MODIFIED|wbSYNC_STYLE_LOAD_TEXT;

            if (viewableDoc->GetEffectiveWorkingMode() != wbWORKING_MODE_XRC)
                flags |= wbSYNC_STYLE_CPP_H;

            ((wbDialogView*)viewableDoc->GetView())->SyncDocument(m_doc, flags);
        }
        
        if (dialogModule)
            dialogModule->CheckFilesUpdated(m_doc);

        return true;
    }
    return false;
}

/// Do the loading, taking source encoding into account
bool wbDialogEditorCodeWindow::DoLoad(const wxString& filename, bool isXRC)
{
    wxString fname = filename;
    if (fname.IsEmpty())
    {
        fname = m_filenameCtrl->GetValue();
    }
    if (!fname.IsEmpty())
    {
        wxString projectFilename, encoding;
        if (GetDocument() != NULL)
        {
            pmProject* project = GetDocument()->GetProject();
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(project);
            projectFilename = project->GetFilename();
            if (isXRC)
                encoding = clientData->GetXRCEncoding();
            else
                encoding = clientData->GetSourceEncoding();
        }

        m_ignoreUpdates = true;
        bool success = m_codeCtrl->LoadFile(fname, encoding);
        m_ignoreUpdates = false;
        return success;
    }
    return false;
}

// Don't use this, it's called on clear etc., would be too hard to
// only modify document when real edits are done
#if 0
void wbDialogEditorCodeWindow::OnTextModified(wxStyledTextEvent& event)
{
    if (m_ignoreUpdates)
        return;

    if (m_codeCtrl && event.GetId() == m_codeCtrl->GetId())
    {
        if (GetDocument())
            GetDocument()->SetModified(true);
    }
    else
        event.Skip();
}
#endif

/// Saves the file.
void wbDialogEditorCodeWindow::OnSaveText(wxCommandEvent& event)
{
    if (m_codeCtrl->IsModified())
    {
        DoSave();
    }
}

void wbDialogEditorCodeWindow::OnUpdateSaveText(wxUpdateUIEvent& event)
{
    event.Enable(m_codeCtrl && m_codeCtrl->IsModified());
}

/// Reloads the file.
void wbDialogEditorCodeWindow::OnReload(wxCommandEvent& event)
{
    // Retrieve the line at the top of the display.
    int firstLine = m_codeCtrl->GetFirstVisibleLine();
    
    wxString filename(m_filenameCtrl->GetValue());
    if (!filename.IsEmpty())
    {
        if (m_codeCtrl->IsModified())
        {
            bool promptForReload = true;
            pmGetProjectManager().GetConfig()->Read(_T("General/PromptForReload"), & promptForReload);

            if (promptForReload && (wxNO == wxMessageBox(_("Discard edits?"), _("Reload source"), wxYES_NO|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame())))
            {
                return;
            }
            m_codeCtrl->DiscardEdits();
        }

        DoLoad(filename);

        // Restore the view
        m_codeCtrl->ScrollToLine(firstLine);
    }
}

/// Regenerates from scratch.
void wbDialogEditorCodeWindow::OnRegenerate(wxCommandEvent& event)
{
    if (m_doc)
    {
        // Retrieve the line at the top of the display.
        int firstLine = m_codeCtrl->GetFirstVisibleLine();

        wxString filename(m_filenameCtrl->GetValue());
        if (m_codeCtrl->IsModified() && !filename.IsEmpty())
        {
            int ans = wxMessageBox(_("Save edits before regenerating?"), _("Regenerate source"), wxYES_NO|wxCANCEL|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame());
            if (wxYES == ans)
            {
                DoSave(filename, false /* no regenerate */);
            }
            else if (wxCANCEL == ans)
                return;
        }

        bool deleteFiles = FALSE;

        wbRegenerateDialog dialog(this);
        if (dialog.ShowModal() == wxID_OK)
        {
            deleteFiles = !dialog.Merge();

            if (deleteFiles)
            {
                int ans = wxMessageBox(_("Really overwrite the source code for this dialog? You will lose any changes you have made to them."), _("Regenerate source"), wxOK|wxCANCEL|wxICON_QUESTION, pmGetProjectManager().GetCurrentFrame());
                if (ans == wxCANCEL)
                    return;
            }
        }
        else
            return;

        // Delete files and regenerate
        m_doc->SetModified(TRUE);

        wbDialogDocument* viewableDoc = ((wbDialogDocument*) m_doc->GetViewableDocument());

        int flags = wbSYNC_STYLE_XRC|wbSYNC_SAVE_IF_TEXT_MODIFIED|wbSYNC_STYLE_LOAD_TEXT;

        if (viewableDoc->GetEffectiveWorkingMode() != wbWORKING_MODE_XRC)
            flags |= wbSYNC_STYLE_CPP_H;

        if (deleteFiles)
            flags |= wbSYNC_STYLE_DELETE_FILES;

        ((wbDialogView*)viewableDoc->GetView())->SyncDocument(m_doc, flags);

        // Restore the view
        m_codeCtrl->ScrollToLine(firstLine);
    }
}

/// Save file if changed. Abort operation if returns FALSE.
bool wbDialogEditorCodeWindow::SaveIfModified(bool prompt, bool allowCancel, const wxString& projectFilename)
{
    wxString filename(m_filenameCtrl->GetValue());
    if (m_codeCtrl->IsModified() && !filename.IsEmpty())
    {
        bool saveIt = TRUE;

        if (prompt)
        {
            wxString msg;
            msg.Printf(_("Save edits to %s?"), (const wxChar*) filename);
            int style = wxYES_NO|wxICON_QUESTION;
            if (allowCancel)
                style |= wxCANCEL;
            int ans = wxMessageBox(msg, _("Save File"), style, pmGetProjectManager().GetCurrentFrame());
            if (ans == wxYES)
                saveIt = TRUE;
            else if (ans == wxNO)
                saveIt = FALSE;
            else if (ans == wxCANCEL)
                return FALSE;
        }
        
        if (saveIt)
        {
            DoSave(filename, false /* no regenerate */);
            return TRUE;
        }
    }
    return true;
}

// These are probably not doing any good. Need to find a way
// to focus the code controls when switching back to DB.

void wbDialogEditorCodeWindow::OnFind(wxCommandEvent& event)
{
    m_codeCtrl->OnFind(event);
}

void wbDialogEditorCodeWindow::OnReplace(wxCommandEvent& event)
{
    m_codeCtrl->OnReplace(event);
}

void wbDialogEditorCodeWindow::OnUpdateFind(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

void wbDialogEditorCodeWindow::OnUpdateReplace(wxUpdateUIEvent& event)
{
    event.Enable(true);
}

/// Changes the filename
void wbDialogEditorCodeWindow::OnOpenFile(wxCommandEvent& event)
{
    if (m_doc)
    {
        wbDialogDocument* viewableDoc = ((wbDialogDocument*) m_doc->GetViewableDocument());
        wbDialogView* view = ((wbDialogView*)viewableDoc->GetView());
        wbDialogDocument* currentSeparateFilesDoc = view->GetCurrentDocumentWithSeparateFiles();

        if (currentSeparateFilesDoc && currentSeparateFilesDoc->GetProxy())
        {
            wxString propName;
            wxString wildcard;

            if (view->GetCPPCodeWindow() == this)
            {
                propName = wxT("Implementation filename");
                wildcard = _T("C++ files (*.cpp)|*.cpp|All files (*.*)|*.*") ;
            }
            else if (view->GetHeaderCodeWindow() == this)
            {
                propName = wxT("Header filename");
                wildcard = _T("Header files (*.h)|*.h|All files (*.*)|*.*") ;
            }
            else if (view->GetXRCCodeWindow() == this)
            {
                propName = wxT("XRC filename");
                wildcard = _T("XRC files (*.xrc)|*.xrc|All files (*.*)|*.*") ;
            }

            if (currentSeparateFilesDoc->GetProxy()->HasProperty(propName))
            {
                wxString projectFolder = currentSeparateFilesDoc->GetProject()->GetProjectFolder();
#if 0
                wxString oldFilename = currentSeparateFilesDoc->GetProxy()->GetPropertyString(propName);
                if (!oldFilename.IsEmpty() && !wxIsAbsolutePath(oldFilename))
                    oldFilename = project->GetProjectFolder() + wxFILE_SEP_PATH + oldFilename;
#endif
                wxString oldFilename = currentSeparateFilesDoc->GetProxy()->GetPropertyString(propName);
                if (!oldFilename.IsEmpty())
                    oldFilename = wxFileNameFromPath(oldFilename);
                wxString path = projectFolder;
                
                wxFileDialog dialog(wxTheApp->GetTopWindow(),
                    _("Choose a filename"),
                    path, oldFilename ,
                    wildcard, wxFD_OPEN);
                
                if (dialog.ShowModal() == wxID_OK)
                {
                    if (wxNO == wxMessageBox(_("This will change the name of the file for this element. Continue?"), _("Change Filename"), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow()))
                    {
                        return;
                    }

                    wxString fullPath = dialog.GetPath();
                    wxFileName f(fullPath);
                    
                    if (f.MakeRelativeTo(projectFolder))
                        fullPath = f.GetFullPath();

                    wxVariant value(fullPath, propName);
                    view->ApplyPropertyValue(currentSeparateFilesDoc->GetProxy(), propName, value);                    
                }
            }
        }
    }
}

void wbDialogEditorCodeWindow::OnUpdateOpenFile(wxUpdateUIEvent& event)
{
    if (m_doc)
    {
        wbDialogDocument* viewableDoc = wxDynamicCast(m_doc->GetViewableDocument(), wbDialogDocument);
        if (viewableDoc)
        {
            wbDialogView* view = wxDynamicCast(viewableDoc->GetView(), wbDialogView);
            if (view)
            {
                wbDialogDocument* currentSeparateFilesDoc = view->GetCurrentDocumentWithSeparateFiles();
                
                if (currentSeparateFilesDoc && currentSeparateFilesDoc->GetProxy())
                {
                    if ((view->GetXRCCodeWindow() != this) || (currentSeparateFilesDoc->GetProxy()->HasProperty(wxT("XRC filename"))))
                    {
                        event.Enable(true);
                        return;
                    }
                }
            }
        }
    }
    
    event.Enable(false);
}

/*
 * wbDialogCodeEditorCtrl
 */

IMPLEMENT_CLASS(wbDialogCodeEditorCtrl, wbCodeEditorCtrl)

BEGIN_EVENT_TABLE(wbDialogCodeEditorCtrl, wbCodeEditorCtrl)
    EVT_CHAR(wbDialogCodeEditorCtrl::OnChar)
    EVT_KEY_DOWN(wbDialogCodeEditorCtrl::OnKeyDown)
    EVT_MENU(wxID_CUT, wbDialogCodeEditorCtrl::OnCut)
    EVT_MENU(wxID_PASTE, wbDialogCodeEditorCtrl::OnPaste)
    EVT_MENU(wxID_COPY, wbDialogCodeEditorCtrl::OnCopy)
    EVT_MENU(wxID_UNDO, wbDialogCodeEditorCtrl::OnUndo)
    EVT_MENU(wxID_REDO, wbDialogCodeEditorCtrl::OnRedo)
END_EVENT_TABLE()

wbDialogCodeEditorCtrl::wbDialogCodeEditorCtrl(
#if wbUSE_EDITOR_SETTINGS
                                               const wxString& defaultLang,
#else
                                               int defaultLang,
#endif
                                               wxWindow* parent, wxWindowID id, const wxString& value,
       const wxPoint& pos, const wxSize& size, long style):
    wbCodeEditorCtrl(defaultLang, parent, id, value, pos, size, style)
{
}

void wbDialogCodeEditorCtrl::OnChar(wxKeyEvent& event)
{
    SetDocModified();

    event.Skip();
}

void wbDialogCodeEditorCtrl::OnKeyDown(wxKeyEvent& event)
{
    if (event.GetKeyCode() == WXK_DELETE || event.GetKeyCode() == WXK_BACK)
    {
        SetDocModified();
    }

    event.Skip();
}

void wbDialogCodeEditorCtrl::OnPaste(wxCommandEvent& event)
{
    if (CanPaste())
    {
        Paste();
        SetDocModified();
    }
}

void wbDialogCodeEditorCtrl::OnCut(wxCommandEvent& event)
{
    if (CanCut())
    {
        Cut();
        SetDocModified();
    }
}

void wbDialogCodeEditorCtrl::OnCopy(wxCommandEvent& WXUNUSED(event))
{
    Copy();
}

void wbDialogCodeEditorCtrl::OnUndo(wxCommandEvent& WXUNUSED(event))
{
    SetDocModified();
    Undo();
}

void wbDialogCodeEditorCtrl::OnRedo(wxCommandEvent& WXUNUSED(event))
{
    SetDocModified();
    Redo();
}

void wbDialogCodeEditorCtrl::SetDocModified()
{
    wbDialogEditorCodeWindow* codeWindow = wxDynamicCast(GetParent(), wbDialogEditorCodeWindow);
#if 1
    if (codeWindow && codeWindow->GetDocument())
    {
        wbDialogDocument* doc = wxDynamicCast(codeWindow->GetDocument(), wbDialogDocument);
        while (doc)
        {
            doc->SetModified(true);
            doc = wxDynamicCast(doc->GetParent(), wbDialogDocument);
        }
    }
#else
    if (codeWindow && codeWindow->GetDocument() && codeWindow->GetDocument()->GetView())
    {
        wbDialogView* dialogView = (wbDialogView*) codeWindow->GetDocument()->GetView();
        if (!dialogView->GetNoModify())
        {
//            wxMessageBox(wxT("Modified"));
            codeWindow->GetDocument()->SetModified(TRUE);
        }
    }
#endif
}

#if wbUSE_PALETTE_MODULES
IMPLEMENT_CLASS(wbPaletteSwitcherCtrl, wxExternalControllerBook)

wbPaletteSwitcherCtrl::wbPaletteSwitcherCtrl(wxWindow* parent, wxWindowID id,
        const wxPoint& pos, const wxSize& size, long style)
{
    Init();
    Create(parent, id, pos, size, style);
}

wbPaletteSwitcherCtrl::~wbPaletteSwitcherCtrl()
{
}

void wbPaletteSwitcherCtrl::Init()
{
}

// Returns the current palette type.
wxString wbPaletteSwitcherCtrl::GetSelectedAppKind()
{
    wbPaletteNotebookClass* nb = GetSelectedPaletteNotebook();
    if (nb)
        return nb->GetName();
    else
        return wxEmptyString;
}

// Returns the current palette notebook.
wbPaletteNotebookClass* wbPaletteSwitcherCtrl::GetSelectedPaletteNotebook()
{
    int sel = GetSelection();
    if (sel != wxNOT_FOUND)
    {
        wbPaletteNotebookClass* nb = GetPaletteNotebook(sel);
        if (nb)
            return nb;
    }
    return NULL;
}

// Returns the specified palette notebook.
wbPaletteNotebookClass* wbPaletteSwitcherCtrl::FindPaletteNotebook(const wxString& moduleName)
{
    size_t i;
    for (i = 0; i < GetPageCount(); i++)
    {
        wbPaletteNotebookClass* nb = GetPaletteNotebook(i);
        if (nb && nb->GetName() == moduleName)
            return nb;
    }
    return NULL;
}

// Selects the given palette notebook
void wbPaletteSwitcherCtrl::SetPaletteNotebookSelection(const wxString& moduleName)
{
    size_t i;
    for (i = 0; i < GetPageCount(); i++)
    {
        wbPaletteNotebookClass* nb = GetPaletteNotebook(i);
        if (nb && nb->GetName() == moduleName)
        {
            SetSelection(i);
            return;
        }
    }
}

// Gets the appropriate size (uses the first palette size it can find)
wxSize wbPaletteSwitcherCtrl::GetBestControlSize()
{
    wxSize toolbarWindowSize(0, 0);
    if (GetPageCount() > 0)
    {
        wbPaletteNotebookClass* firstPalette = GetPaletteNotebook(0);

#if wbUSE_TOOL_PALETTE && wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE
        wbAuiNotebookPalette* nb = wxDynamicCast(firstPalette, wbAuiNotebookPalette);
        if (nb)
        {
            wxWindow* firstPage = firstPalette->GetPage(0);
            wxSize firstPageSize = firstPage->GetSize();
            if (firstPageSize.y <= 0)
                firstPageSize.y = 30;
            toolbarWindowSize = wxSize(100, nb->GetHeightForPageHeight(firstPageSize.y));
        }
        else
#endif
        {
            toolbarWindowSize = firstPalette->GetBestSize();
//            if (firstPalette->IsKindOf(CLASSINFO(wxAuiToolBar)))
//                toolbarWindowSize.y = 24;
        }
    }
    return toolbarWindowSize;
}

// Gets the palette notebook
wbPaletteNotebookClass* wbPaletteSwitcherCtrl::GetPaletteNotebook(size_t i) const
{
    wxWindow* page = GetPage(i);
    wbPaletteNotebookClass* nb = wxDynamicCast(page, wbPaletteNotebookClass);
    return nb;
}

// Creates all available palettes
bool wbPaletteSwitcherCtrl::CreatePalettes()
{
    const wbToolkitArray& creators = wxGetApp().GetElementDescriptions().GetToolkitModules();
    size_t i;
    for (i = 0; i < creators.GetCount(); i++)
    {
        wxString appKind = creators[i]->GetAppKind();
        (void) CreatePalette(appKind);
    }

    if (creators.GetCount() > 0)
        SetSelection(0);

    return true;
}

// Creates and populates a palette
wbPaletteNotebookClass* wbPaletteSwitcherCtrl::CreatePalette(const wxString& paletteModuleName)
{
    wbPaletteNotebookClass* paletteNotebook = NULL;
    
#if wbUSE_AUINOTEBOOK_FOR_TOOL_PALETTE
    // TODO: fix AUI to do font setting (incl. editing Clone())
    paletteNotebook = new wbAuiNotebookPalette(this, wxID_ANY, wxPoint(0, 0), wxDefaultSize, wxNO_BORDER|wxAUI_NB_SCROLL_BUTTONS);
    
    wxFont normalFont(*wxNORMAL_FONT);
    normalFont.SetPointSize(normalFont.GetPointSize() - 2);
    paletteNotebook->SetFont(normalFont);    
#else
    if (pmGetProjectManager().GetConfigValueBool(wxT("General/UseCompactPalette")))
    {
#  ifdef __WXMSW__
        // Isn't actually applied to choicebook; must be overridden.
        // Could have own wbChoicebook:
        // (1) center wxChoice vertically;
        // (2) allow border. Or just draw a line underneath.
        // wxChoicebook does use wxALIGN_CENTRE_VERTICAL when adding wxChoice, but for some reason it doesn't work.
        int borderStyle = wxBORDER_THEME;
#  else
        int borderStyle = wxBORDER_SIMPLE;
#  endif
        
        paletteNotebook = new wbChoicebookPalette(this, wxID_ANY, wxPoint(0, 0), wxDefaultSize, borderStyle|wxBK_LEFT);
        
#  ifdef __WXMSW__
        paletteNotebook->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
#  else
        paletteNotebook->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
#  endif
    }
    else
        paletteNotebook = new wbNotebookPalette(this, wxID_ANY, wxPoint(0, 0), wxDefaultSize, wxNO_BORDER);
#endif

    if (paletteNotebook)
    {
        wxList* customToolbars = wbDialogEditorContainerWindow::GetCustomToolbars(paletteNotebook, NULL);
        if (customToolbars)
            wxGetApp().GetElementDescriptions().AddPalettePages(paletteNotebook, * customToolbars, paletteModuleName);

        paletteNotebook->SetName(paletteModuleName);
        AddPage(paletteNotebook, paletteModuleName);
    }

    return paletteNotebook;
}

#endif
    // wbUSE_PALETTE_MODULES
