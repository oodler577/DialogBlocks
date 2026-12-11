/////////////////////////////////////////////////////////////////////////////
// Name:        wbintegritychecker.cpp
// Purpose:     Checker for project problems
// Author:      Julian Smart
// Modified by:
// Created:     2007-06-01
// RCS-ID:      $Id: wbintegritychecker.cpp,v 1.7 2008/01/18 13:11:22 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#if wbUSE_INTEGRITY_CHECKER

#include "wx/fileconf.h"

#include "wbintegritychecker.h"
#include "wbintegritycheckerpanel.h"
#include "wbutils.h"
#include "wbdocview.h"
#include "wbmodule.h"

#include "guide/pmproject.h"

/*
 * wbIntegrityErrorDefinition
 */

void wbIntegrityErrorDefinition::Init()
{
    m_errorId = wbIntegrityErrorUnknown;
    m_category = wbIntegrityCategoryCritical;
    m_enabled = true;
}

/*
 * wbIntegrityErrorInstance
 */

void wbIntegrityErrorInstance::Copy(const wbIntegrityErrorInstance& inst)
{
    m_errorId = inst.m_errorId;
    m_proxy = inst.m_proxy;
    m_referencedProxy = inst.m_referencedProxy;
    m_configuration = inst.m_configuration;
    m_extraDescription = inst.m_extraDescription;
    m_show = inst.m_show;
}

void wbIntegrityErrorInstance::operator= (const wbIntegrityErrorInstance& inst)
{
    Copy(inst);
}

bool wbIntegrityErrorInstance::operator== (const wbIntegrityErrorInstance& inst) const
{
    return (m_show == inst.m_show && m_errorId == inst.m_errorId && m_extraDescription == inst.m_extraDescription && m_proxy == inst.m_proxy && m_referencedProxy == inst.m_referencedProxy && m_configuration == inst.m_configuration);
}

void wbIntegrityErrorInstance::Init()
{
    m_errorId = wbIntegrityErrorUnknown;
    m_proxy = NULL;
    m_referencedProxy = NULL;
    m_configuration = NULL;
    m_show = true;
}

#include "wx/arrimpl.cpp"

WX_DEFINE_OBJARRAY(wbIntegrityErrorInstanceArray);

/*
 * wbIntegrityChecker manages integrity checks
 */

void wbIntegrityChecker::Init()
{
    m_dirty = false;
    m_definitionIndex = NULL;
    m_options = wbINTEGRITY_CHECKER_GLOBAL|wbINTEGRITY_CHECKER_CHECK_ERRORS|wbINTEGRITY_CHECKER_CHECK_WARNINGS|wbINTEGRITY_CHECKER_CHECK_SUGGESTIONS|wbINTEGRITY_CHECKER_CHECK_CONFIGURATIONS;
}

/*

Other possibilities:

  - hotkeys absent from button labels
  - not default button
  - class to be generated, but class and base class identical
  - missing button click event handlers
  - event handler action references non-existent window id
  - missing bitmap for toolbar tool, wxBitmapButton
  - use of controls with no corresponding XRC handler (if in XRC mode)
  - use of controls not in the target version of wxWidgets
  - wrong compiler version for the currently set VC++ location
  - wrong wxWidgets version for the currently set wxWidgets location
  - use of non-standard background/foreground colours
  
  Also source code checks:

  - missing comment blocks

  */

/// Add standard permutations to the given list
void wbIntegrityChecker::InitErrors()
{
    /// CRITICAL ERRORS

    AddErrorDefinition(wbIntegrityErrorIdentifierClash,     wbIntegrityCategoryCritical, wxTRANSLATE("Identifier clash"), _("The same identifier number was used for more than one identifier name."));
    AddErrorDefinition(wbIntegrityErrorStandardIdentifierClash, wbIntegrityCategoryCritical, wxTRANSLATE("Standard identifier clash"), _("The identifier number is in the wxWidgets standard identifier range."));
    AddErrorDefinition(wbIntegrityErrorIdentifierOutOfRange, wbIntegrityCategoryCritical, wxTRANSLATE("Identifier out of range"), _("The identifier number was not -1 (wxID_ANY) or between 0 and 32767."));
    AddErrorDefinition(wbIntegrityErrorBadChildCount,       wbIntegrityCategoryCritical, wxTRANSLATE("Bad child count"), _("This element has the wrong number of children."));
    AddErrorDefinition(wbIntegrityErrorAuiLayoutInterference, wbIntegrityCategoryCritical, wxTRANSLATE("AUI/default layout clash"), _("This element is an AUI manager with only one child. Add an empty size handler to avoid a clash with the wxWidgets default layout code, or add another child."));

    /// WARNINGS

    AddErrorDefinition(wbIntegrityErrorMissingHelp,         wbIntegrityCategoryWarning,  wxTRANSLATE("Missing help topic"), _("The help topic was missing."), wxEmptyString, false);
    AddErrorDefinition(wbIntegrityErrorMissingTooltip,      wbIntegrityCategoryWarning,  wxTRANSLATE("Missing tooltip"), _("The tooltip was missing."), wxEmptyString, false);
    AddErrorDefinition(wbIntegrityErrorEmptySizer,          wbIntegrityCategoryWarning,  wxTRANSLATE("Empty sizer"), _("An empty sizer was found."));
    AddErrorDefinition(wbIntegrityErrorObsoleteStyle,       wbIntegrityCategoryWarning,  wxTRANSLATE("Obsolete style"), _("The style is obsolete for the version of wxWidgets currently set."));
    AddErrorDefinition(wbIntegrityErrorStyleNotApplicable,  wbIntegrityCategoryWarning,  wxTRANSLATE("Style not applicable"), _("The style is not appropriate to the version of wxWidgets currently set."));
    // Not sure if we need the following one, since mostly the user can't select conflicting styles. But
    // there are probably some exceptions.
    // AddErrorDefinition(wbIntegrityErrorInconsistentStyle,  wbIntegrityCategoryWarning, wxTRANSLATE("Inconsistent style"), _("A style clashes with other styles that are currently enabled."));
    AddErrorDefinition(wbIntegrityErrorInconsistentConfiguration, wbIntegrityCategoryWarning, wxTRANSLATE("Inconsistent configuration"), _("A setting in this configuration is not consistent with the settings in other configurations for this compiler."));
    AddErrorDefinition(wbIntegrityErrorMisplacedSizer,      wbIntegrityCategoryWarning, wxTRANSLATE("Misplaced sizer"), _("There should not be a sizer here."));

    AddErrorDefinition(wbIntegrityErrorMissingValidator,    wbIntegrityCategoryWarning, wxTRANSLATE("Misssing validator"), _("You have specified a variable, but not a corresponding validator."));
    AddErrorDefinition(wbIntegrityErrorEmptyMenu,           wbIntegrityCategoryWarning, wxTRANSLATE("Empty menu"), _("You need to specify children of a menu."));
    AddErrorDefinition(wbIntegrityErrorEmptyToolBar,        wbIntegrityCategoryWarning, wxTRANSLATE("Empty toolbar"), _("You need to specify children of a toolbar."));
    AddErrorDefinition(wbIntegrityErrorMissingFilename,     wbIntegrityCategoryWarning, wxTRANSLATE("Missing filename"), _("A filename is missing. You can add it on the Class tab of the property editor."));
    
    /// SUGGESTIONS
    AddErrorDefinition(wbIntegrityErrorMissingSizer,        wbIntegrityCategorySuggestion, wxTRANSLATE("Missing sizer"), _("There should probably be a sizer under this element."));
    AddErrorDefinition(wbIntegrityErrorUsePropertySheetDialog, wbIntegrityCategorySuggestion, wxTRANSLATE("Use a property sheet dialog"), _("You could use a wxPropertySheetDialog here instead of a dialog and a notebook, for better platform conformance."));
    AddErrorDefinition(wbIntegrityErrorUseStaticBoxSizer,   wbIntegrityCategorySuggestion, wxTRANSLATE("Use a static box sizer"), _("You should normally use a wxStaticBoxSizer instead of a wxStaticBox, for sizer layout of the box content."));    
    AddErrorDefinition(wbIntegrityErrorUseRadioButtons,     wbIntegrityCategorySuggestion, wxTRANSLATE("Use radio buttons"), _("Creating separate radio buttons usually gives a better appearance than using a wxRadioBox."));    

    CreateIndex();
}

void wbIntegrityChecker::Clear()
{
    m_definitions.DeleteContents(true);
    m_definitions.Clear();
    m_definitions.DeleteContents(false);

    if (m_definitionIndex)
    {
        delete[] m_definitionIndex;
        m_definitionIndex = NULL;

    }
    ClearErrors();
}

/// Create fast index
void wbIntegrityChecker::CreateIndex()
{
    if (m_definitionIndex)
        delete[] m_definitionIndex;

    m_definitionIndex = new wbIntegrityErrorDefinition*[(int) (wbIntegrityErrorLastError + 1)];
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wbIntegrityErrorDefinition* errDef = GetErrorDefinition(i);
        m_definitionIndex[(int) errDef->GetErrorId()] = errDef;
    }
}

wbIntegrityErrorDefinition* wbIntegrityChecker::AddErrorDefinition(wbIntegrityErrorDefinition *errDef)
{
    wxASSERT (m_definitionIndex == NULL);

    m_definitions.Append(errDef); return errDef;
}

/// Find error definition
wbIntegrityErrorDefinition* wbIntegrityChecker::FindErrorDefinition(wbIntegrityErrorId errorId) const
{
    if (m_definitionIndex)
    {
        return m_definitionIndex[(int) errorId];
    }
    else
    {
        size_t i;
        for (i = 0; i < GetCount(); i++)
        {
            wbIntegrityErrorDefinition* errDef = GetErrorDefinition(i);
            if (errDef->GetErrorId() == errorId)
                return errDef;
        }
    }
    return NULL;
}

/// Should we check for this?
bool wbIntegrityChecker::CheckFor(wbIntegrityErrorId errorId) const
{
    wbIntegrityErrorDefinition* def = FindErrorDefinition(errorId);
    if (def)
        return (def->GetEnabled() && (GetOptions() & (int) def->GetErrorCategory()) != 0);
    else
        return false;
}

/// Load user settings

bool wbIntegrityChecker::LoadFile()
{
    wxString filename = wbGetUserAppDataDirectory() + wxFILE_SEP_PATH + wxT("CheckerSettings.dat");

    return LoadFile(filename);
}

bool wbIntegrityChecker::LoadFile(const wxString& filename)
{
    if (!wxFileExists(filename))
        return false;

    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);

    config.Read(wxT("Options"), & m_options);

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wbIntegrityErrorDefinition* errDef = GetErrorDefinition(i);

        bool enabled = true;

        if (config.Read(errDef->GetName(), & enabled))
        {
            errDef->SetEnabled(enabled);
        }
    }

    m_dirty = false;

    return true;
}

/// Save user settings

bool wbIntegrityChecker::SaveFile()
{
    wxString filename = wbGetUserAppDataDirectory() + wxFILE_SEP_PATH + wxT("CheckerSettings.dat");
    return SaveFile(filename);
}

bool wbIntegrityChecker::SaveFile(const wxString& filename)
{
    wxFileConfig config(wxEmptyString, wxEmptyString, filename, wxEmptyString, wxCONFIG_USE_LOCAL_FILE);

    config.Write(wxT("Options"), m_options);

    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        wbIntegrityErrorDefinition* errDef = GetErrorDefinition(i);

        config.Write(errDef->GetName(), errDef->GetEnabled());
    }

    m_dirty = false;

    return true;
}

/// Remove any errors that contain the given element, so we don't have dangling pointers
void wbIntegrityChecker::RemoveErrorsContainingElement(wbProxy* proxy)
{
    wxListCtrl* listCtrl = wxGetApp().GetOutputWindow()->GetCheckerWindow()->GetListCtrl();

    size_t i;
    for (i = 0; i < m_currentErrors.GetCount(); i++)
    {
        if (m_currentErrors[i].GetProxy() == proxy || m_currentErrors[i].GetReferencedProxy() == proxy)
        {
            m_currentErrors[i].Show(false);

            if (listCtrl)
            {
                long itemId = listCtrl->FindItem(-1, (long) i);
                if (itemId != -1)
                {
                    listCtrl->DeleteItem(itemId);
                }
            }
        }
    }
}

/// Remove any errors that correspond to the error id
void wbIntegrityChecker::RemoveErrorsMatchingId(wbIntegrityErrorId id)
{
    wxListCtrl* listCtrl = wxGetApp().GetOutputWindow()->GetCheckerWindow()->GetListCtrl();

    size_t i;
    for (i = 0; i < m_currentErrors.GetCount(); i++)
    {
        wbIntegrityErrorInstance& inst = m_currentErrors[i];
        wbIntegrityErrorId instId = inst.GetErrorId();

        if (instId == id)
        {
            m_currentErrors[i].Show(false);

            if (listCtrl)
            {
                long itemId = listCtrl->FindItem(-1, (long) i);
                if (itemId != -1)
                {
                    listCtrl->DeleteItem(itemId);
                }
            }
        }
    }
}

/// Remove any errors that contain the given config
void wbIntegrityChecker::RemoveErrorsContainingConfiguration(wbConfigDataDocument* doc)
{
    wxListCtrl* listCtrl = wxGetApp().GetOutputWindow()->GetCheckerWindow()->GetListCtrl();

    size_t i;
    for (i = 0; i < m_currentErrors.GetCount(); i++)
    {
        if (m_currentErrors[i].GetConfiguration() == doc)
        {
            m_currentErrors[i].Show(false);

            if (listCtrl)
            {
                long itemId = listCtrl->FindItem(-1, (long) i);
                if (itemId != -1)
                {
                    listCtrl->DeleteItem(itemId);
                }
            }
        }
    }
}

/// Disable all styles for proxies associated with the errors matching the given error type
bool wbIntegrityChecker::DisableStyles(wbIntegrityErrorId id, const wxString& style)
{
    if (wxNO == wxMessageBox(wxString::Format(_("Remove %s for all matching elements?"), style.c_str()), _("Remove Style"), wxYES_NO|wxICON_QUESTION, wxTheApp->GetTopWindow()))
        return false;

    wxListCtrl* listCtrl = wxGetApp().GetOutputWindow()->GetCheckerWindow()->GetListCtrl();

    size_t i;
    for (i = 0; i < m_currentErrors.GetCount(); i++)
    {
        if (m_currentErrors[i].GetErrorId() == id)
        {
            wbProxy* proxy = m_currentErrors[i].GetProxy();
            if (proxy)
            {
                proxy->SetPropertyBool(style, false);

                if (proxy->GetDocument() && proxy->GetDocument()->GetProject())
                {
                    proxy->GetDocument()->SetModified(true);
                    proxy->GetProject()->SetModified(true);
                }

                m_currentErrors[i].Show(false);
                
                if (listCtrl)
                {
                    long itemId = listCtrl->FindItem(-1, (long) i);
                    if (itemId != -1)
                    {
                        listCtrl->DeleteItem(itemId);
                    }
                }
            }
        }
    }
    return true;
}

/// Do checking

bool wbIntegrityChecker::Check(wbProxy* proxy, wbIntegrityErrorInstanceArray& errors)
{
    proxy->IntegrityCheck(errors);

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* p = (wbProxy*) node->GetData();
        Check(p, errors);
        
        node = node->GetNext();
    }                    
    return true;
}

pmDocument* wbIntegrityChecker::GetDialogRoot()
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    pmProject* project = pmGetProjectManager().GetSelectedProject() ;
    if (!project)
        return NULL;

    wbDialogModuleClientData* clientData = dialogModule->GetProjectClientData(project);
    if (clientData)
    {
        pmDocument* parentDoc = clientData->GetDialogsRootNode();
        return parentDoc;
    }
    else
        return NULL;
}

bool wbIntegrityChecker::Check()
{
    wxBusyCursor busy;

    ClearErrors();

    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    pmProject* project = pmGetProjectManager().GetSelectedProject() ;

    if (GetOptions() & wbINTEGRITY_CHECKER_GLOBAL)
    {
        int noSteps = 0;

        // noSteps ++; // general issues (when we've implemented it)

        if (GetOptions() & wbINTEGRITY_CHECKER_CHECK_CONFIGURATIONS)
            noSteps ++; // configurations

        pmDocument* dialogRoot = GetDialogRoot();
        if (dialogRoot)
            noSteps += dialogRoot->GetChildren().GetCount();

        
        wbIntegrityCheckerPanel* panel = wxGetApp().GetOutputWindow()->GetCheckerWindow();
        panel->ProgressStart(noSteps);

#if 0
        panel->ProgressTick();
        CheckGeneralIssues(m_currentErrors);
#endif

        if (GetOptions() & wbINTEGRITY_CHECKER_CHECK_CONFIGURATIONS)
        {
            panel->ProgressTick(_("Configurations"));
            CheckConfigurations(m_currentErrors);
        }

        if (project && dialogRoot)
        {
            // Cache identifiers for quicker search
            if (CheckFor(wbIntegrityErrorIdentifierClash))
                dialogModule->FillIdentifierTables(project);
            
            wxObjectList::compatibility_iterator node = dialogRoot->GetChildren().GetFirst();
            while (node)
            {
                wbDialogDocument* d = wxDynamicCast(node->GetData(), wbDialogDocument);
                if (d && d->GetProxy())
                {
                    panel->ProgressTick(d->GetName());
                    Check(d->GetProxy(), m_currentErrors);
                }
                
                node = node->GetNext();
            }                    
        }

        panel->ProgressEnd();
    }
    else if (GetOptions() & wbINTEGRITY_CHECKER_THIS_ELEMENT)
    {
        wbDialogDocument* dialogDoc = wxDynamicCast(pmGetProjectManager().GetSelectedDocument(pmSELECTED_PARENT_DOCUMENT_ONLY), wbDialogDocument);
        if (dialogDoc && dialogDoc->GetProxy())
        {
            // Cache identifiers for quicker search
            if (CheckFor(wbIntegrityErrorIdentifierClash))
            {
                dialogModule->ClearIdentifierTables();
                dialogModule->FillIdentifierTables(project, dialogDoc->GetProxy());
            }
        
            Check(dialogDoc->GetProxy(), m_currentErrors);
        }
    }

    ShowErrors();

    return true;
}

bool wbIntegrityChecker::AutoCheck()
{
    if (GetOptions() & wbINTEGRITY_CHECKER_AUTOCHECK)
        return Check();
    else
        return false;
}

bool wbIntegrityChecker::CheckConfigurations(wbIntegrityErrorInstanceArray& errors)
{
    pmProject* project = pmGetProjectManager().GetSelectedProject() ;
    if (project)
    {
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);

        // We find all the configurations in the project, and then we
        // check one template at a time for consistency amongst documents
        // of that template.

        wxList allConfigs;
        dialogModule->GetConfigurations(project, allConfigs);

        wxList templates;
        wxObjectList::compatibility_iterator node = allConfigs.GetFirst();
        while (node)
        {
            wbConfigDataDocument* doc = (wbConfigDataDocument*) node->GetData();
            wbConfigDataTemplate* templ = wbConfigDataTemplate::FindTemplate(doc->GetTemplateName());

            if (!templates.Find(templ))
            {
                templates.Append(templ);

                wxList configs;
                dialogModule->GetConfigurations(project, configs, templ->GetDisplayName());

                templ->IntegrityCheck(errors, configs);
            }

            node = node->GetNext();
        }

    }
    return true;
}

bool wbIntegrityChecker::CheckGeneralIssues(wbIntegrityErrorInstanceArray& errors)
{
    // TODO
    return true;
}

/// Clear all errors
void wbIntegrityChecker::ClearErrors()
{
    if (m_currentErrors.GetCount() > 0)
    {
        m_currentErrors.Clear();

        // also clear from view
        ShowErrors(true);
    }
}

/// Get the text to show in the list control
wxString wbIntegrityChecker::GetErrorItemText(const wbIntegrityErrorInstance& inst)
{
    wbIntegrityErrorDefinition* def = FindErrorDefinition(inst.GetErrorId());

    wxString line;
    if (def)
    {
        line += def->GetName();
        
        wxString className, idName;                
        if (inst.GetProxy())
        {
            className = inst.GetProxy()->GetPropertyString(wxT("Class"));
            idName = inst.GetProxy()->GetPropertyString(wxT("Id name"));
            
            if (!className.IsEmpty() && !idName.IsEmpty())
            {
                line += (wxT(": ") + className + wxT(" (") + idName + wxT(")"));
            }
            else if (!className.IsEmpty())
            {
                line += (wxT(": ") + className);
            }
            else if (!idName.IsEmpty())
            {
                line += (wxT(": ") + idName);
            }
        }
        else if (inst.GetConfiguration())
        {
            line += (wxT(": ") + inst.GetConfiguration()->GetName());
        }
    }
    return line;
}

/// Get the text to show in the description window
wxString wbIntegrityChecker::GetErrorDescriptionText(const wbIntegrityErrorInstance& inst)
{
    wbIntegrityErrorDefinition* def = FindErrorDefinition(inst.GetErrorId());

    if (def)
    {
        wxString text = wxT("<b>") + GetErrorItemText(inst) + wxT("</b><p>");

        text += def->GetDescription();

        if (inst.GetProxy())
        {
            wxString proxyLink;
            proxyLink.Printf(_("Click <a href=\"proxy:%ld\">here</a> to see this element."), (long) inst.GetProxy());
            text += wxT("<p>");
            text += proxyLink;
        }

        if (!inst.GetExtraDescription().IsEmpty())
        {
            text += wxT("<p>");
            text += inst.GetExtraDescription();
        }

        if (!def->GetTopic().IsEmpty())
        {
            text += wxT("<p>");
            text += (wxT("<a href=\"topic:") + def->GetTopic() + wxT("\">") + _("Further information") + wxT("</a>"));
        }

        {
            text += wxT("\n<p><font size=-1>");
            wxString strId(wxString::Format(wxT("%d"), (int) def->GetErrorId()));

            text += (wxT("<a href=\"disable:") + strId + wxT("\">") + _("Disable this check") + wxT("</a>"));
            text += wxT("</font>");
        }

        return text;
    }
    else
        return wxEmptyString;
}

// Sort function
#ifndef CALLBACK
#define CALLBACK
#endif

int CALLBACK wbIntegrityCheckerSortFunc(long data1, long data2, long data)
{
    wbIntegrityErrorInstance& inst1 = wxGetApp().GetIntegrityChecker().GetCurrentErrors()[(int) data1];
    wbIntegrityErrorInstance& inst2 = wxGetApp().GetIntegrityChecker().GetCurrentErrors()[(int) data2];

    wbIntegrityErrorDefinition* def1 = wxGetApp().GetIntegrityChecker().FindErrorDefinition(inst1.GetErrorId());
    wbIntegrityErrorDefinition* def2 = wxGetApp().GetIntegrityChecker().FindErrorDefinition(inst2.GetErrorId());

    if (def1 && def2)
        return wxStricmp(def1->GetName(), def2->GetName());
    else
        return 0;
}

/// Show the errors in the list control
bool wbIntegrityChecker::ShowErrors(bool blank)
{
    wxListCtrl* listCtrl = wxGetApp().GetOutputWindow()->GetCheckerWindow()->GetListCtrl();
    listCtrl->DeleteAllItems();
    ShowErrorDescription(-1);

    size_t i;
    for (i = 0; i < m_currentErrors.GetCount(); i++)
    {
        wbIntegrityErrorInstance& inst = m_currentErrors[i];

        if (inst.IsShown())
        {
            wxString line;
            
            wbIntegrityErrorDefinition* def = FindErrorDefinition(inst.GetErrorId());
            
            if (def)
            {
                if (((int) def->GetErrorCategory()) & GetOptions())
                {
                    line = GetErrorItemText(inst);
                    int imageIndex = 0;
                    if (def->GetErrorCategory() == wbIntegrityCategoryCritical)
                        imageIndex = 0;
                    else if (def->GetErrorCategory() == wbIntegrityCategoryWarning)
                        imageIndex = 1;
                    else if (def->GetErrorCategory() == wbIntegrityCategorySuggestion)
                        imageIndex = 2;
                    
                    // Add to list control
                    
                    wxListItem item;
                    // item.SetBackgroundColour(m_errorColour);
                    item.SetId(listCtrl->GetItemCount());
                    item.SetColumn(0);
                    item.SetText(line);
                    item.SetData(i);
                    item.SetImage(imageIndex);
                    listCtrl->InsertItem(item);
                }
            }
        }
    }
        
    listCtrl->SortItems((wxListCtrlCompare) wbIntegrityCheckerSortFunc, 0);

    if (listCtrl->GetItemCount() > 0)
    {
        listCtrl->SetItemState(0, wxLIST_STATE_SELECTED, wxLIST_STATE_SELECTED);
    }
    else
    {
        wxHtmlWindow* htmlWindow = wxGetApp().GetOutputWindow()->GetCheckerWindow()->GetDescriptionCtrl();

        wxString html;
        if (blank)
        {
            html = wxString(_("<html></html>"));
        }
        else if (GetOptions() & wbINTEGRITY_CHECKER_GLOBAL)
        {
            html = wxString(_("<html>Analyzed whole project - no problems were found.</html>"));
        }
        else
        {
            html = wxString(_("<html>Analyzed selected element only - no problems were found.</html>"));
        }

        htmlWindow->SetPage(html);
    }

    return true;
}

/// Show the description for this item, or clear it if -1
void wbIntegrityChecker::ShowErrorDescription(int item)
{
    wxHtmlWindow* htmlWindow = wxGetApp().GetOutputWindow()->GetCheckerWindow()->GetDescriptionCtrl();

    if (item == -1)
    {
        htmlWindow->SetPage(wxEmptyString);
        htmlWindow->Update();
    }
    else
    {
        wxString text = GetErrorDescriptionText(m_currentErrors[item]);
        htmlWindow->SetPage(text);
    }
}

/// Go to item
bool wbIntegrityChecker::GoToItem(int item)
{
    const wbIntegrityErrorInstance& inst = m_currentErrors[item];

    if (inst.GetProxy())
    {
        wbDialogDocument* childDoc = inst.GetProxy()->GetDocument();
        if (childDoc)
        {
            pmDocument* doc = childDoc->GetViewableDocument();
            if (doc == childDoc)
                childDoc = NULL;
        
            pmGetProjectManager().ShowDocument(doc, true, childDoc);
        }        
    }

#if 0
    wxString text = GetErrorItemText(inst);

    // TODO
    wxMessageBox(text);
#endif

    return true;
}

/// Get the windows in this dialog, not recursing deeper than the first one
/// found.
bool wbIntegrityChecker::GetWindowsInElement(wbProxy* proxy, wxList& windows, bool lookInsideWindows)
{
    for (wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst(); node; node = node->GetNext())
    {
        wbProxy* p = (wbProxy*) node->GetData();
        GetWindowsInElement1(p, windows, lookInsideWindows);
    }

    return true;
}

bool wbIntegrityChecker::GetWindowsInElement1(wbProxy* proxy, wxList& windows, bool lookInsideWindows)
{
    for (wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst(); node; node = node->GetNext())
    {
        wbProxy* p = (wbProxy*) node->GetData();
        wbWindowProxy* pw = wxDynamicCast(p, wbWindowProxy);

        if (pw)
        {
            windows.Append(pw);
            if (lookInsideWindows)
                GetWindowsInElement1(pw, windows, lookInsideWindows);
        }
        else
            GetWindowsInElement1(p, windows, lookInsideWindows);
    }

    return true;
}

/// Find a proxy by base class, optionally looking inside windows
wbProxy* wbIntegrityChecker::FindElementByBaseClass(wbProxy* proxy, const wxString& baseClassName, bool lookInsideWindows)
{
    for (wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst(); node; node = node->GetNext())
    {
        wbProxy* p = (wbProxy*) node->GetData();
        wbProxy* found = FindElementByBaseClass1(p, baseClassName, lookInsideWindows);
        if (found)
            return found;
    }

    return NULL;
}

wbProxy* wbIntegrityChecker::FindElementByBaseClass1(wbProxy* proxy, const wxString& baseClassName, bool lookInsideWindows)
{
    for (wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst(); node; node = node->GetNext())
    {
        wbProxy* p = (wbProxy*) node->GetData();

        if (p->GetCPPBaseClassName() == baseClassName)
            return p;

        wbWindowProxy* pw = wxDynamicCast(p, wbWindowProxy);

        if (!pw || lookInsideWindows)
        {
            wbProxy* found = FindElementByBaseClass1(p, baseClassName, lookInsideWindows);
            if (found)
                return found;
        }
    }

    return NULL;
}


int wbSuppressIntegrityChecking::sm_oldAutoCheckValue = 0;

wbSuppressIntegrityChecking::wbSuppressIntegrityChecking()
{
    StartSuppressAutoCheck();
}

wbSuppressIntegrityChecking::~wbSuppressIntegrityChecking()
{
    EndSuppressAutoCheck();
}

void wbSuppressIntegrityChecking::StartSuppressAutoCheck()
{
    sm_oldAutoCheckValue = wxGetApp().GetIntegrityChecker().GetOptions();
    wxGetApp().GetIntegrityChecker().SetOptions(sm_oldAutoCheckValue & ~wbINTEGRITY_CHECKER_AUTOCHECK);
}

void wbSuppressIntegrityChecking::EndSuppressAutoCheck()
{
    wxGetApp().GetIntegrityChecker().SetOptions(sm_oldAutoCheckValue);
}

#endif
    // wbUSE_INTEGRITY_CHECKER
