/////////////////////////////////////////////////////////////////////////////
// Name:        wbRCImporter.h
// Purpose:     Imports RC resources
// Author:      Julian Smart
// Modified by:
// Created:     2003-05-22
// RCS-ID:      $Id: wbrcimporter.cpp,v 1.10 2007/12/30 11:43:32 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/wfstream.h>
#include <wx/datstrm.h>
#include <wx/file.h>
#include <wx/variant.h>
#include <wx/notebook.h>
#include <wx/tokenzr.h>
#include <wx/fontmap.h>
#include <wx/textfile.h>

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmroot.h"

#include "wbdocview.h"
#include "wbrcimporter.h"
#include "wbproxy.h"
#include "wbproxycontrols.h"
#include "wbproxycontrolsadv.h"
#include "wbproxybooks.h"
#include "wbmodule.h"
#include "wbutils.h"
#include "dialogblocks.h"

#include "uiutils/multiplechoicedlg.h"

//-----------------------------------------------------------------------------
//  wbRCImporter
//-----------------------------------------------------------------------------


IMPLEMENT_CLASS(wbRCImporter, wxObject)

wbRCImporter::wbRCImporter(wxWindow* windowForDialogUnits, bool usingDialogUnits) 
{
    m_windowForDialogUnits = windowForDialogUnits;
    m_usingDialogUnits = usingDialogUnits;
}

wbRCImporter::~wbRCImporter()
{
}

bool wbRCImporter::Import( pmDocument* document , const wxString& filename, const wxString& encoding)
{
    wbRCParser parser;
    wbRCNode* topNode = parser.Parse(m_identifiers, filename, encoding);
    if (!topNode)
    {
        wxMessageBox(wxString::Format(_("Sorry, could not open this file using encoding %s."), encoding.c_str()), _("RC import"), wxICON_INFORMATION|wxOK);
        return false;
    }

    m_rcFilename = filename;

    // Record the images the parsrer found
    SetImageFilenames(parser.GetImageFilenames());
    SetImageNames(parser.GetImageNames());

    wxArrayString resources;

    wbRCNode* resource = NULL;
    wxString dummy;
    wxObjectList::compatibility_iterator node = topNode->GetChildren().GetFirst();
    while (node)    
    {
        resource = (wbRCNode*) node->GetData();
        if ( resource->GetType() == wxT("DIALOG"))
        {
            wxString name(resource->GetName());
            resources.Add(name);
        }
        node = node->GetNext();
    }

    resources.Sort();

	wxArrayInt selections ;
	size_t noSelections = 0;

    if (resources.GetCount() == 0)
    {
        wxMessageBox(_("There were no dialog resources in this file."), _("RC Import"), wxOK|wxICON_INFORMATION);
    }
    else if (resources.GetCount() == 1)
    {
        noSelections = 1 ;
        selections.Add(0);
    }
    else
    {
        size_t j;
        for (j = 0; j < resources.GetCount(); j++)
            selections.Add(j);

        wxMultipleChoiceDialog dialog(wxTheApp->GetTopWindow(), _("Please select dialog resources to import."), _("RC Import"), resources);
        dialog.SetSelections(selections);

        if (dialog.ShowModal() == wxID_OK)
        {
            selections = dialog.GetSelections();
            noSelections = selections.GetCount();
        }
        else
        {
            delete topNode;
            return false;
        }
    }

    if (noSelections > 0 && !wxGetApp().GetShareware().IsRegistered())
    {
        wxString msg;
        msg.Printf(_("Sorry, you need to register to import from RC files."));
        wxMessageBox(msg, _("Please register"), wxOK|wxICON_INFORMATION);
        delete topNode;
        return FALSE;
    }

    wxBusyCursor busy;

    for( size_t i = 0 ; i < noSelections ; ++i )
    {
		wxString resourceName = resources[selections[i]];

        // Interpret resource
        if (!ImportDialog(document, topNode, resourceName))
        {
            delete topNode;
            return FALSE;
        }
    }

    delete topNode;
    return TRUE;
}

bool wbRCImporter::ImportDialog( pmDocument* document, wbRCNode* parent, const wxString& dialogResource)
{
    wbRCNode* node = FindResource(parent, dialogResource, wxEmptyString);
    wxASSERT (node != NULL);

    if (!node)
        return FALSE;

    pmMultiDocumentContainerWindow* containerWindow = pmGetProjectManager().GetCurrentMultiDocumentContainerWindow();
    if (containerWindow)
    {
        wxBusyCursor busy;
        wbDialogDocument* doc = new wbDialogDocument(wxT("Untitled"));
        wbDialogProxy* dialogProxy = new wbDialogProxy;
        document->AddChild(doc);
        doc->SetProject(document->GetProject());
        doc->SetModified(TRUE);
        doc->SetProxy(dialogProxy);

        dialogProxy->CreateBasic(NULL);
        doc->SetDialogUnits(TRUE); // UsingDialogUnits());
        dialogProxy->SetPropertyBool(wxT("Dialog units"), (bool) TRUE /* UsingDialogUnits() */ );
        dialogProxy->SetDocument(doc);
        dialogProxy->Initialize();
        doc->InitTopLevelDialogDocument();

        if (!doc)
        {
            return FALSE;
        }

        if (!ImportDialogProperties(doc->GetProxy(), node))
        {
            doc->DeleteDocument(pmDELETE_DOC_FORCE);
            return FALSE;
        }

        if (!ImportChildren(doc->GetProxy(), node))
        {
            doc->DeleteDocument(pmDELETE_DOC_FORCE);
            return FALSE;
        }
        doc->CreateChildDocuments();
        document->GetProject()->SetModified(TRUE);
        pmDocument* childDocToShow = NULL;
        if (doc->GetTopLevelSizerProxy())
            childDocToShow = doc->GetTopLevelSizerProxy()->GetDocument();

        pmGetProjectManager().AssociateDocument(doc, doc->GetParent());
        pmGetProjectManager().ShowDocument(doc, TRUE, childDocToShow);

        return TRUE;
    }

    return FALSE;
}

wbRCNode* wbRCImporter::FindResource( wbRCNode* parent, const wxString& name, const wxString& className)
{
    wxObjectList::compatibility_iterator node = parent->GetChildren().GetFirst();
    while (node)    
    {
        wbRCNode* resource = (wbRCNode*) node->GetData();
        if ( resource->GetName() == name)
        {
            return resource;
        }
        node = node->GetNext();
    }
    
    return NULL;
}

bool wbRCImporter::ImportDialogProperties(wbProxy* proxy, wbRCNode* node)
{
    proxy->SetPropertyLong(wxT("Width"), (long) node->GetSize().x);
    proxy->SetPropertyLong(wxT("Height"), (long) node->GetSize().y);
    wxString caption(node->GetCaption());
    if (caption.IsEmpty())
        caption = node->GetName();
    proxy->SetPropertyString(wxT("Title"), caption);
    if (!node->GetCaption().IsEmpty())
        proxy->GetDocument()->SetName(caption);
    proxy->SetPropertyString(wxT("Id name"), node->GetName());

    proxy->SetPropertyBool(wxT("Fit to content"), (bool) FALSE);
    proxy->SetPropertyBool(wxT("wxRESIZE_BORDER"), (bool) FALSE);
    return TRUE;
}

bool wbRCImporter::ImportChildren(wbProxy* proxy, wbRCNode* parent)
{
    wxObjectList::compatibility_iterator node = parent->GetChildren().GetFirst();
    while (node)    
    {
        wbRCNode* resource = (wbRCNode*) node->GetData();
        wbProxy* child = NULL;
        wxString type(resource->GetType());
        wxString className(resource->GetClassName());

        if (type == wxT("CHECKBOX") || type == wxT("AUTO3STATE") ||
                 type == wxT("STATE3") ||
                 (type == wxT("CONTROL") && className.CmpNoCase(wxT("button")) == 0 &&
                  (resource->GetStyle().Find(wxT("BS_AUTOCHECKBOX")) != wxNOT_FOUND ||
                   resource->GetStyle().Find(wxT("BS_CHECKBOX")) != wxNOT_FOUND ||
                   resource->GetStyle().Find(wxT("BS_3STATE")) != wxNOT_FOUND)))
        {
            child = new wbCheckBoxProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportCheckBox(child, resource);
        }
        else if (type == wxT("RADIOBUTTON") || type == wxT("AUTORADIOBUTTON") ||
                 (type == wxT("CONTROL") && className.CmpNoCase(wxT("button")) == 0 &&
                  (resource->GetStyle().Find(wxT("BS_AUTORADIOBUTTON")) != wxNOT_FOUND ||
                   resource->GetStyle().Find(wxT("BS_RADIOBUTTON")) != wxNOT_FOUND)))
        {
            child = new wbRadioButtonProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportRadioButton(child, resource);
        }
        else if (type == wxT("COMBOBOX") ||
                 (type == wxT("CONTROL") && className.CmpNoCase(wxT("combobox")) == 0))
        {
            child = new wbComboBoxProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportComboBox(child, resource);
        }
        else if (type == wxT("ICON") ||
                 (type == wxT("CONTROL") && className.CmpNoCase(wxT("Static")) == 0 &&
                  ((resource->GetStyle().Find(wxT("SS_ICON")) != wxNOT_FOUND) ||
                  (resource->GetStyle().Find(wxT("SS_BITMAP")) != wxNOT_FOUND))))
        {
            child = new wbStaticBitmapProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportStaticBitmap(child, resource);
        }
        else if (type == wxT("CTEXT") || type == wxT("LTEXT") || type == wxT("RTEXT") ||
                 (type == wxT("CONTROL") && className.CmpNoCase(wxT("Static")) == 0))
        {
            child = new wbStaticTextProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportStaticText(child, resource);
        }
        else if (type == wxT("EDITTEXT") ||
                 (type == wxT("CONTROL") && className.CmpNoCase(wxT("edit")) == 0))
        {
            child = new wbTextCtrlProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportTextCtrl(child, resource);
        }
        else if (type == wxT("GROUPBOX") ||
                 (type == wxT("CONTROL") && className.CmpNoCase(wxT("button")) == 0 &&
                  (resource->GetStyle().Find(wxT("BS_GROUPBOX")) != wxNOT_FOUND)))
        {
            child = new wbStaticBoxProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportStaticBox(child, resource);
        }
        else if (type == wxT("LISTBOX") ||
                 (type == wxT("CONTROL") && className.CmpNoCase(wxT("listbox")) == 0))
        {
            child = new wbListBoxProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportListBox(child, resource);
        }
        else if (type == wxT("SCROLLBAR") ||
                 (type == wxT("CONTROL") && className.CmpNoCase(wxT("scrollbar")) == 0))
        {
            child = new wbScrollBarProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportScrollBar(child, resource);
        }
        else if (type == wxT("CONTROL") && className.CmpNoCase(wxT("msctls_updown32")) == 0)
        {
            child = new wbSpinButtonProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportSpinButton(child, resource);
        }
        else if (type == wxT("CONTROL") && className.CmpNoCase(wxT("SysTabControl32")) == 0)
        {
            child = new wbNotebookProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportNotebook(child, resource);
        }
        else if (type == wxT("CONTROL") && className.CmpNoCase(wxT("Button")) == 0 &&
                  (resource->GetStyle().Find(wxT("SS_ICON")) != wxNOT_FOUND))
        {
            child = new wbBitmapButtonProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportBitmapButton(child, resource);
        }
        else if (type == wxT("PUSHBUTTON") || type == wxT("DEFPUSHBUTTON") ||
            type == wxT("PUSHBOX") ||
            (type == wxT("CONTROL") && className.CmpNoCase(wxT("button")) == 0))
        {
            child = new wbButtonProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportButton(child, resource);
        }
        else if (type == wxT("CONTROL") && className.CmpNoCase(wxT("msctls_trackbar32")) == 0)
        {
            child = new wbSliderProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportSlider(child, resource);
        }
        else if (type == wxT("CONTROL") && className.CmpNoCase(wxT("SysListView32")) == 0)
        {
            child = new wbListCtrlProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportListCtrl(child, resource);
        }
        else if (type == wxT("CONTROL") && className.CmpNoCase(wxT("SysTreeView32")) == 0)
        {
            child = new wbTreeCtrlProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportTreeCtrl(child, resource);
        }
        else if (type == wxT("CONTROL") && className.CmpNoCase(wxT("msctls_progress32")) == 0)
        {
            child = new wbTreeCtrlProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportGauge(child, resource);
        }
        else
        {
            wxLogError(wxT("%s, %s not supported."), type.c_str(), className.c_str());
            wbForeignCtrlProxy* child = new wbForeignCtrlProxy;
            proxy->AddChild(child);
            child->Create(proxy);
            ImportForeignCtrl(child, resource);
        }
        
        node = node->GetNext();
    }
    return TRUE;
}

void wbRCImporter::ImportButton(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
    proxy->SetPropertyString(wxT("Label"), node->GetCaption());
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("label")))
    {
        wxString str = GetText(node, wxT("label"));
        proxy->SetPropertyString(wxT("Label"), str);
    }
	if (HasParam(node, wxT("default")))
	{
		bool def = GetBool(node, wxT("default") ) ;
		proxy->SetPropertyBool(wxT("Default"),def ) ;
	}
#endif
}

void wbRCImporter::ImportBitmapButton(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();

    if (!node->GetImageName().IsEmpty())
    {
        wxString relativePath = ImportImage(node->GetImageName());
        if (!relativePath.IsEmpty())
            proxy->SetPropertyString(wxT("Bitmap"), relativePath);
    }
}

void wbRCImporter::ImportCheckBox(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
    proxy->SetPropertyString(wxT("Label"), node->GetCaption());
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("label")))
    {
        wxString str = GetText(node, wxT("label"));
        proxy->SetPropertyString(wxT("Label"), str);
    }
    if (HasParam(node, wxT("checked")))
    {
        bool checked = GetBool(node, wxT("checked"));
        proxy->SetPropertyBool(wxT("Initial value"), (bool) checked);
    }
#endif
}

void wbRCImporter::ImportChoice(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("content")))
    {
        wxString strings;
        GetStrings(node, strings);
        if (strings)
            proxy->SetPropertyString(wxT("Strings"), strings);
    }
    if (HasParam(node, wxT("selection")))
    {
        int selection = (int) GetLong(node, wxT("selection"));
        wxArrayString strings;
        GetStrings(node, strings);
        if (selection >= 0 && selection < (int) strings.GetCount())
        {
            wxString sel = strings[(size_t) selection];
            if (sel)
                proxy->SetPropertyString(wxT("Initial value"), sel);
        }
    }
#endif
}

void wbRCImporter::ImportComboBox(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("content")))
    {
        wxString strings;
        GetStrings(node, strings);
        if (strings)
            proxy->SetPropertyString(wxT("Strings"), strings);
    }
    if (HasParam(node, wxT("selection")))
    {
        int selection = (int) GetLong(node, wxT("selection"));
        wxArrayString strings;
        GetStrings(node, strings);
        if (selection >= 0 && selection < (int) strings.GetCount())
        {
            wxString sel = strings[(size_t) selection];
            if (sel)
                proxy->SetPropertyString(wxT("Initial value"), sel);
        }
    }
#endif
}

void wbRCImporter::ImportRadioButton(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
    proxy->SetPropertyString(wxT("Label"), node->GetCaption());
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("label")))
    {
        wxString str = GetText(node, wxT("label"));
        proxy->SetPropertyString(wxT("Label"), str);
    }
    if (HasParam(node, wxT("value")))
    {
        bool checked = GetBool(node, wxT("value"));
        proxy->SetPropertyBool(wxT("Initial value"), (bool) checked);
    }
#endif
}

void wbRCImporter::ImportRadioBox(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("content")))
    {
        wxString strings;
        GetStrings(node, strings);
        if (strings)
            proxy->SetPropertyString(wxT("Items"), strings);
    }
    if (HasParam(node, wxT("selection")))
    {
        // TODO
    }
#endif
}

void wbRCImporter::ImportTextCtrl(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();

    proxy->SetPropertyBool(wxT("wxTE_MULTILINE"), node->HasStyle(wxT("ES_MULTILINE")));
    proxy->SetPropertyBool(wxT("wxTE_PASSWORD"), node->HasStyle(wxT("ES_PASSWORD")));
    proxy->SetPropertyBool(wxT("wxTE_READONLY"), node->HasStyle(wxT("ES_READONLY")));
    proxy->SetPropertyBool(wxT("wxTE_LEFT"), node->HasStyle(wxT("ES_LEFT")));
    proxy->SetPropertyBool(wxT("wxTE_CENTRE"), node->HasStyle(wxT("ES_CENTER")));
    proxy->SetPropertyBool(wxT("wxTE_RIGHT"), node->HasStyle(wxT("ES_RIGHT")));
    proxy->SetPropertyBool(wxT("wxTE_PROCESS_ENTER"), node->HasStyle(wxT("ES_WANTRETURN")));
    proxy->SetPropertyString(wxT("Label"), node->GetCaption());

#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("value")))
    {
        wxString str = GetText(node, wxT("value"));
        if (str)
            proxy->SetPropertyString(wxT("Initial value"), str);
    }
#endif
}

void wbRCImporter::ImportListBox(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
    proxy->SetPropertyBool(wxT("wxLB_MULTIPLE"), node->HasStyle(wxT("LBS_MULTIPLESEL")));
    proxy->SetPropertyBool(wxT("wxLB_SINGLE"), !node->HasStyle(wxT("LBS_MULTIPLESEL")) && !node->HasStyle(wxT("LBS_EXTENDEDSEL")));
    proxy->SetPropertyBool(wxT("wxLB_EXTENDED"), node->HasStyle(wxT("LBS_EXTENDEDSEL")));
    proxy->SetPropertyBool(wxT("wxLB_SORT"), node->HasStyle(wxT("LBS_SORT")));
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("content")))
    {
        wxString strings;
        GetStrings(node, strings);
        if (strings)
            proxy->SetPropertyString(wxT("Strings"), strings);
    }
    if (HasParam(node, wxT("selection")))
    {
        int selection = (int) GetLong(node, wxT("selection"));
        wxArrayString strings;
        GetStrings(node, strings);
        if (selection >= 0 && selection < (int) strings.GetCount())
        {
            wxString sel = strings[(size_t) selection];
            if (sel)
                proxy->SetPropertyString(wxT("Initial value"), sel);
        }
    }
#endif
}

void wbRCImporter::ImportSpinButton(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("value")))
    {
        long value = GetLong(node, wxT("value"));
        proxy->SetPropertyLong(wxT("Initial value"), value);
    }
    if (HasParam(node, wxT("min")))
    {
        long value = GetLong(node, wxT("min"));
        proxy->SetPropertyLong(wxT("Minimum value"), value);
    }
    if (HasParam(node, wxT("max")))
    {
        long value = GetLong(node, wxT("max"));
        proxy->SetPropertyLong(wxT("Maximum value"), value);
    }
#endif
}

void wbRCImporter::ImportSpinCtrl(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("value")))
    {
        long value = GetLong(node, wxT("value"));
        proxy->SetPropertyLong(wxT("Initial value"), value);
    }
    if (HasParam(node, wxT("min")))
    {
        long value = GetLong(node, wxT("min"));
        proxy->SetPropertyLong(wxT("Minimum value"), value);
    }
    if (HasParam(node, wxT("max")))
    {
        long value = GetLong(node, wxT("max"));
        proxy->SetPropertyLong(wxT("Maximum value"), value);
    }
#endif
}

void wbRCImporter::ImportSlider(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("value")))
    {
        long value = GetLong(node, wxT("value"));
        proxy->SetPropertyLong(wxT("Initial value"), value);
    }
    if (HasParam(node, wxT("min")))
    {
        long value = GetLong(node, wxT("min"));
        proxy->SetPropertyLong(wxT("Minimum value"), value);
    }
    if (HasParam(node, wxT("max")))
    {
        long value = GetLong(node, wxT("max"));
        proxy->SetPropertyLong(wxT("Maximum value"), value);
    }
    // TODO: tickfreq, pagesize, linesize, thumb, tick, selmin, selmax
#endif
}

void wbRCImporter::ImportGauge(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();

    proxy->SetPropertyBool(wxT("wxGA_SMOOTH"), node->HasStyle(wxT("PBS_SMOOTH")));
    proxy->SetPropertyBool(wxT("wxGA_HORIZONTAL"), !node->HasStyle(wxT("PBS_VERTICAL")));
    proxy->SetPropertyBool(wxT("wxGA_VERTICAL"), node->HasStyle(wxT("PBS_VERTICAL")));

#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("value")))
    {
        long value = GetLong(node, wxT("value"));
        proxy->SetPropertyLong(wxT("Initial value"), value);
    }
    if (HasParam(node, wxT("range")))
    {
        long value = GetLong(node, wxT("range"));
        proxy->SetPropertyLong(wxT("Range"), value);
    }
#endif
}

void wbRCImporter::ImportScrollBar(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("value")))
    {
        long value = GetLong(node, wxT("value"));
        proxy->SetPropertyLong(wxT("Initial value"), value);
    }
    if (HasParam(node, wxT("range")))
    {
        long value = GetLong(node, wxT("range"));
        proxy->SetPropertyLong(wxT("Range"), value);
    }
    if (HasParam(node, wxT("thumbsize")))
    {
        long value = GetLong(node, wxT("thumbsize"));
        proxy->SetPropertyLong(wxT("Thumb size"), value);
    }
    if (HasParam(node, wxT("pagesize")))
    {
        long value = GetLong(node, wxT("pagesize"));
        proxy->SetPropertyLong(wxT("Page size"), value);
    }
#endif
}

void wbRCImporter::ImportGrid(wbProxy* proxy, wbRCNode* node)
{
    // TODO
}

void wbRCImporter::ImportHtmlWindow(wbProxy* proxy, wbRCNode* node)
{
    // TODO
}

void wbRCImporter::ImportCalendarCtrl(wbProxy* proxy, wbRCNode* node)
{
    // TODO
}

void wbRCImporter::ImportDirCtrl(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("filter")))
    {
        wxString str = GetParamValue(node, wxT("filter"));
        proxy->SetPropertyString(wxT("Filter"), str);
    }
    if (HasParam(node, wxT("defaultfolder")))
    {
        wxString str = GetParamValue(node, wxT("defaultfolder"));
        proxy->SetPropertyString(wxT("Default folder"), str);
    }
    if (HasParam(node, wxT("defaultfilter")))
    {
        long defaultFilter = GetLong(node, wxT("defaultfilter"));
        proxy->SetPropertyLong(wxT("Default filter"), defaultFilter);
    }
#endif
}

void wbRCImporter::ImportStaticText(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
    proxy->SetPropertyString(wxT("Label"), node->GetCaption());
    ResetStyle(proxy);

    if (node->GetType() == wxT("RTEXT") || node->HasStyle(wxT("SS_RIGHT")))
        proxy->SetPropertyBool(wxT("wxALIGN_RIGHT"), TRUE);
    else if (node->GetType() == wxT("CTEXT") || node->HasStyle(wxT("SS_CENTER")))
        proxy->SetPropertyBool(wxT("wxALIGN_CENTRE"), TRUE);
}

void wbRCImporter::ImportStaticBitmap(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();

    if (!node->GetImageName().IsEmpty())
    {
        wxString relativePath = ImportImage(node->GetImageName());
        if (!relativePath.IsEmpty())
            proxy->SetPropertyString(wxT("Bitmap"), relativePath);
    }
}

void wbRCImporter::ImportStaticLine(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
#endif
}

void wbRCImporter::ImportStaticBox(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
    proxy->SetPropertyString(wxT("Label"), node->GetCaption());
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
#endif
}

void wbRCImporter::ImportPanel(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
#endif
}

void wbRCImporter::ImportScrolledWindow(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
#endif
}

void wbRCImporter::ImportSplitterWindow(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("orientation")))
    {
        wxString str = GetParamValue(node, wxT("orientation"));
        if (str == wxT("vertical"))
            proxy->SetPropertyString(wxT("Orientation"), wxT("Vertical"));
        else
            proxy->SetPropertyString(wxT("Orientation"), wxT("Horizontal"));
    }
    if (HasParam(node, wxT("sashpos")))
    {
        long sashPos = GetLong(node, wxT("sashpos"));
        proxy->SetPropertyLong(wxT("Sash position"), sashPos);
    }

    // TODO: "minsize"
#endif
}

void wbRCImporter::ImportNotebook(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("usenotebooksizer")))
    {
        bool useSizer = GetBool(node, wxT("usenotebooksizer"));
        proxy->SetPropertyBool(wxT("Notebook sizer"), (bool) useSizer);
    }
#endif
}

void wbRCImporter::ImportCheckListBox(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
    if (HasParam(node, wxT("content")))
    {
        // TODO: also get "checked" bool property
        wxString strings;
        GetStrings(node, strings);
        if (strings)
            proxy->SetPropertyString(wxT("Strings"), strings);
    }
#endif
}

void wbRCImporter::ImportTreeCtrl(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();

    proxy->SetPropertyBool(wxT("wxTR_EDIT_LABELS"), node->HasStyle(wxT("TVS_EDITLABELS")));
    proxy->SetPropertyBool(wxT("wxTR_NO_BUTTONS"), !node->HasStyle(wxT("TVS_HASBUTTONS")));
    proxy->SetPropertyBool(wxT("wxTR_HAS_BUTTONS"), node->HasStyle(wxT("TVS_HASBUTTONS")));
    proxy->SetPropertyBool(wxT("wxTR_NO_LINES"), !node->HasStyle(wxT("TVS_HASLINES")));
    proxy->SetPropertyBool(wxT("wxTR_FULL_ROW_HIGHLIGHT"), node->HasStyle(wxT("TVS_FULLROWSELECT")));
    proxy->SetPropertyBool(wxT("wxTR_LINES_AT_ROOT"), node->HasStyle(wxT("TVS_LINESATROOT")));
}

void wbRCImporter::ImportListCtrl(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();

    proxy->SetPropertyBool(wxT("wxLC_REPORT"), node->HasStyle(wxT("LVS_REPORT")));
    proxy->SetPropertyBool(wxT("wxLC_LIST"), node->HasStyle(wxT("LVS_LIST")));
    proxy->SetPropertyBool(wxT("wxLC_ICON"), node->HasStyle(wxT("LVS_ICON")));
    proxy->SetPropertyBool(wxT("wxLC_SMALL_ICON"), node->HasStyle(wxT("LVS_SMALLICON")));
    proxy->SetPropertyBool(wxT("wxLC_SINGLE_SEL"), node->HasStyle(wxT("LVS_SINGLESEL")));
    proxy->SetPropertyBool(wxT("wxLC_VIRTUAL"), node->HasStyle(wxT("LVS_OWNERDATA")));
    proxy->SetPropertyBool(wxT("wxLC_SORT_ASCENDING"), node->HasStyle(wxT("LVS_SORTASCENDING")));
    proxy->SetPropertyBool(wxT("wxLC_SORT_DESCENDING"), node->HasStyle(wxT("LVS_SORTDESCENDING")));
    proxy->SetPropertyBool(wxT("wxLC_NO_HEADER"), node->HasStyle(wxT("LVS_NOCOLUMNHEADER")));
    proxy->SetPropertyBool(wxT("wxLC_EDIT_LABELS"), node->HasStyle(wxT("LVS_EDITLABELS")));
    proxy->SetPropertyBool(wxT("wxLC_ALIGN_TOP"), node->HasStyle(wxT("LVS_ALIGNTOP")));
    proxy->SetPropertyBool(wxT("wxLC_ALIGN_LEFT"), node->HasStyle(wxT("LVS_ALIGNLEFT")));
    proxy->SetPropertyBool(wxT("wxLC_AUTOARRANGE"), node->HasStyle(wxT("LVS_AUTOARRANGE")));

    if (!proxy->GetPropertyBool(wxT("wxLC_REPORT")) && !proxy->GetPropertyBool(wxT("wxLC_LIST")) &&
        !proxy->GetPropertyBool(wxT("wxLC_ICON")) && !proxy->GetPropertyBool(wxT("wxLC_SMALL_ICON")))
        proxy->SetPropertyBool(wxT("wxLC_REPORT"), true);
}

void wbRCImporter::ImportForeignCtrl(wbProxy* proxy, wbRCNode* node)
{
    ImportSizerItem(proxy, node, node->GetParent());
    ImportName(proxy, node);
    proxy->AllocateNewWindowId();
#if 0
    if (HasParam(node, wxT("style")))
    {
        wxString str = GetParamValue(node, wxT("style"));
        ImportStyle(proxy, str);
    }
#endif
}

void wbRCImporter::ImportSizerItem(wbProxy* proxy, wbRCNode* node, wbRCNode* parentNode)
{
    proxy->SetPropertyLong(wxT("Width"), (long) node->GetSize().x);
    proxy->SetPropertyLong(wxT("Height"), (long) node->GetSize().y);
    proxy->SetPropertyLong(wxT("X"), (long) node->GetPosition().x);
    proxy->SetPropertyLong(wxT("Y"), (long) node->GetPosition().y);
}

void wbRCImporter::ImportName(wbProxy* proxy, wbRCNode* node)
{
    proxy->SetPropertyString(wxT("Id name"), node->GetName());
}

wxColour wbRCImporter::GetColour(wbRCNode *node, const wxString& param)
{
#if 0
    wxString v = GetParamValue(node, param);
    unsigned long tmp = 0;

    if (v.Length() != 7 || v[0u] != wxT('#') ||
        wxSscanf(v.c_str(), wxT("#%lX"), &tmp) != 1)
    {
        wxLogError(_("XRC resource: Incorrect colour specification '%s' for property '%s'."),
                   v.c_str(), param.c_str());
        return wxNullColour;
    }

    return wxColour((unsigned char) ((tmp & 0xFF0000) >> 16) ,
                    (unsigned char) ((tmp & 0x00FF00) >> 8),
                    (unsigned char) ((tmp & 0x0000FF)));
#endif
    return wxColour();
}

wxBitmap wbRCImporter::GetBitmap(wbRCNode *node, const wxString& param,
                                         wxSize size)
{
#if 0
    /* If the bitmap is specified as stock item, query wxArtProvider for it: */
    wbRCNode *bmpNode = GetParamNode(node, param);
    if ( bmpNode )
    {
        wxString sid = bmpNode->GetPropVal(wxT("stock_id"), wxEmptyString);
        if ( !sid.empty() )
        {
            wxString scl = bmpNode->GetPropVal(wxT("stock_client"), defaultArtClient);
            wxBitmap stockArt =
                wxArtProvider::GetBitmap(wxART_MAKE_ART_ID_FROM_STR(sid),
                                         wxART_MAKE_CLIENT_ID_FROM_STR(scl),
                                         size);
            if ( stockArt.Ok() )
                return stockArt;
        }
    }

    /* ...or load the bitmap from file: */
    wxString name = GetParamValue(node, param);
    if (name.IsEmpty()) return wxNullBitmap;
#if 0 // wxUSE_FILESYSTEM
    wxFSFile *fsfile = GetCurFileSystem().OpenFile(name);
    if (fsfile == NULL)
    {
        wxLogError(_("XRC resource: Cannot create bitmap from '%s'."),
                   name.c_str());
        return wxNullBitmap;
    }
    wxImage img(*(fsfile->GetStream()));
    delete fsfile;
#else
    wxImage img(GetParamValue(node, wxT("bitmap")));
#endif

    if (!img.Ok())
    {
        wxLogError(_("XRC resource: Cannot create bitmap from '%s'."), param.c_str());
        return wxNullBitmap;
    }
    if (!(size == wxDefaultSize)) img.Rescale(size.x, size.y);
    return wxBitmap(img);
#endif
    return wxBitmap();
}

wxIcon wbRCImporter::GetIcon(wbRCNode *node, const wxString& param,
                                     wxSize size)
{
    wxIcon icon;
//    icon.CopyFromBitmap(GetBitmap(node, param, defaultArtClient, size));
    return icon;
}



wxSize wbRCImporter::GetSize(wbRCNode *node, const wxString& param)
{
#if 0
    wxString s = GetParamValue(node, param);
    if (s.IsEmpty()) s = wxT("-1,-1");
    bool isDlg;
    long sx, sy;

    isDlg = s[s.Length()-1] == wxT('d');
    if (isDlg) s.RemoveLast();

    if (!s.BeforeFirst(wxT(',')).ToLong(&sx) ||
        !s.AfterLast(wxT(',')).ToLong(&sy))
    {
        wxLogError(_("Cannot parse coordinates from '%s'."), s.c_str());
        return wxDefaultSize;
    }

    // Only do conversion to pixels if we're
    // not using dialog units throughout.
    if (isDlg && !UsingDialogUnits())
    {
        if (GetWindowForDialogUnits())
            return wxDLG_UNIT(GetWindowForDialogUnits(), wxSize(sx, sy));
        else
        {
            wxLogError(_("Cannot convert dialog units: dialog unknown."));
            return wxSize(sx, sy);
        }
    }
    else if (!isDlg && UsingDialogUnits())
    {
        if (GetWindowForDialogUnits())
            return GetWindowForDialogUnits()->ConvertPixelsToDialog(wxSize(sx, sy));
        else
        {
            wxLogError(_("Cannot convert dialog units: dialog unknown."));
            return wxSize(sx, sy);
        }
    }
    else
        return wxSize(sx, sy);
#endif
    return wxSize();
}

wxPoint wbRCImporter::GetPosition(wbRCNode *node, const wxString& param)
{
    wxSize sz = GetSize(node, param);
    return wxPoint(sz.x, sz.y);
}

wxCoord wbRCImporter::GetDimension(wbRCNode *node, const wxString& param, wxCoord defaultv)
{
#if 0
    wxString s = GetParamValue(node, param);
    if (s.IsEmpty()) return defaultv;
    bool is_dlg;
    long sx;

    is_dlg = s[s.Length()-1] == wxT('d');
    if (is_dlg) s.RemoveLast();

    if (!s.ToLong(&sx))
    {
        wxLogError(_("Cannot parse dimension from '%s'."), s.c_str());
        return defaultv;
    }

    // Only do conversion to pixels if we're
    // not using dialog units throughout.
    if (is_dlg && !UsingDialogUnits())
    {
        if (GetWindowForDialogUnits())
            return wxDLG_UNIT(GetWindowForDialogUnits(), wxSize(sx, 0)).x;
        else
        {
            wxLogError(_("Cannot convert dialog units: dialog unknown."));
            return defaultv;
        }
    }
    else if (!is_dlg && UsingDialogUnits())
    {
        if (GetWindowForDialogUnits())
            return GetWindowForDialogUnits()->ConvertPixelsToDialog(wxSize(sx, 0)).x;
        else
        {
            wxLogError(_("Cannot convert dialog units: dialog unknown."));
            return defaultv;
        }
    }
    else
        return sx;
#endif
    return 0;
}

wxFont wbRCImporter::GetFont(wbRCNode *node, const wxString& param)
{
#if 0
    wbRCNode *font_node = GetParamNode(node, param);
    if (font_node == NULL)
    {
        wxLogError(_("Cannot find font node '%s'."), param.c_str());
        return wxNullFont;
    }

    long size = GetLong(node, wxT("size"), 12);

    wxString style = GetParamValue(font_node, wxT("style"));
    wxString weight = GetParamValue(font_node, wxT("weight"));
    int istyle = wxNORMAL, iweight = wxNORMAL;
    if (style == wxT("italic")) istyle = wxITALIC;
    else if (style == wxT("slant")) istyle = wxSLANT;
    if (weight == wxT("bold")) iweight = wxBOLD;
    else if (weight == wxT("light")) iweight = wxLIGHT;

    wxString family = GetParamValue(font_node, wxT("family"));
    int ifamily = wxDEFAULT;
         if (family == wxT("decorative")) ifamily = wxDECORATIVE;
    else if (family == wxT("roman")) ifamily = wxROMAN;
    else if (family == wxT("script")) ifamily = wxSCRIPT;
    else if (family == wxT("swiss")) ifamily = wxSWISS;
    else if (family == wxT("modern")) ifamily = wxMODERN;

    bool underlined = GetBool(font_node, wxT("underlined"), FALSE);

    wxString encoding = GetParamValue(font_node, wxT("encoding"));
    wxFontMapper mapper;
    wxFontEncoding enc = wxFONTENCODING_DEFAULT;
    if (!encoding.IsEmpty())
        enc = mapper.CharsetToEncoding(encoding);
    if (enc == wxFONTENCODING_SYSTEM)
        enc = wxFONTENCODING_DEFAULT;

    wxString faces = GetParamValue(font_node, wxT("face"));
    wxString facename = wxEmptyString;
    wxFontEnumerator enu;
    enu.EnumerateFacenames();
    wxStringTokenizer tk(faces, wxT(","));
    while (tk.HasMoreTokens())
    {
        int index = enu.GetFacenames()->Index(tk.GetNextToken(), FALSE);
        if (index != wxNOT_FOUND)
        {
            facename = (*enu.GetFacenames())[index];
            break;
        }
    }

    wxFont font(size, ifamily, istyle, iweight, underlined, facename, enc);
    return font;
#endif
    return wxFont();
}

// Gets an array of strings from e.g. <content><item>...</item></content>
bool wbRCImporter::GetStrings(wbRCNode* node, wxArrayString& strings, const wxString& contentName,
                const wxString& itemName)
{
#if 0
    wbRCNode* contentNode = GetParamNode(node, contentName);
    if (contentNode)
    {
        wbRCNode *n = contentNode->GetChildren();
        
        while (n)
        {
            if (n->GetType() == wxXML_ELEMENT_NODE && n->GetName() == itemName)
            {
                wxString str = GetText(n, wxEmptyString);
                if (str)
                    strings.Add(str);
            }
            n = n->GetNext();
        }
        return TRUE;
    }
    else
        return FALSE;
}

// Gets an array of strings from e.g. <content><item>...</item></content>
// and puts them into a string, e.g. "Thing|One|Two".
bool wbRCImporter::GetStrings(wbRCNode* node, wxString& strings, const wxString& contentName,
                const wxString& itemName)
{
    wxArrayString arr;
    if (GetStrings(node, arr, contentName, itemName))
    {
        strings = wxT("");
        size_t i;
        for (i = 0; i < arr.GetCount(); i++)
        {
            strings += arr[i];
            if (i < arr.GetCount() - 1)
                strings += wxT("|");
        }
        return TRUE;
    }
    else
#endif
        return FALSE;
}

// Reset all window styles to FALSE
bool wbRCImporter::ResetStyle(wbProxy* proxy)
{
    // First reset existing properties
    wxObjectList::compatibility_iterator node = proxy->GetProperties().GetList().GetFirst();
    while (node)
    {
        wbProperty* prop = (wbProperty*) node->GetData();
        if (prop->GetGroupName() == wxT("window-style"))
            prop->GetVariant() = (bool) FALSE;

        node = node->GetNext();
    }
    return TRUE;
}

// TODO: take into account combined styles, somehow.
// have a map of combined styles to actual styles
bool wbRCImporter::ImportStyle(wbProxy* proxy, const wxString& styleString)
{
    ResetStyle(proxy);

    wxStringTokenizer tk(styleString, wxT("|"));
    while (tk.HasMoreTokens())
    {
        wxString s = tk.GetNextToken();
        wbProperty* p = proxy->GetProperties().FindProperty(s);
        if (p)
        {
            p->GetVariant() = (bool) TRUE;

            // Find a property that needs to be disabled because it is
            // mutually exclusive with this one.
            wbProperty* exclusiveProperty = FindMutuallyExclusiveProperty(proxy, p);
            if (exclusiveProperty)
            {
                exclusiveProperty->GetVariant() = (bool) FALSE;
            }
        }
    }
    return TRUE;
}

bool wbRCImporter::ImportSizerFlags(wbProxy* proxy, const wxString& styleString)
{
    if (!proxy->GetParent())
        return FALSE;

    // First reset all relevant properties
    proxy->SetPropertyBool(wxT("wxLEFT"), (bool) FALSE);
    proxy->SetPropertyBool(wxT("wxTOP"), (bool) FALSE);
    proxy->SetPropertyBool(wxT("wxRIGHT"), (bool) FALSE);
    proxy->SetPropertyBool(wxT("wxBOTTOM"), (bool) FALSE);
    proxy->SetPropertyLong(wxT("wxBORDER"), 0);
    proxy->SetPropertyString(wxT("AlignH"), wxT("Left"));
    proxy->SetPropertyString(wxT("AlignV"), wxT("Top"));

    wxStringTokenizer tk(styleString, wxT("|"));
    while (tk.HasMoreTokens())
    {
        wxString s = tk.GetNextToken();
        if (s == wxT("wxALL"))
        {
            proxy->SetPropertyBool(wxT("wxTOP"), (bool) TRUE);
            proxy->SetPropertyBool(wxT("wxBOTTOM"), (bool) TRUE);
            proxy->SetPropertyBool(wxT("wxRIGHT"), (bool) TRUE);
            proxy->SetPropertyBool(wxT("wxLEFT"), (bool) TRUE);
        }
        else if (s == wxT("wxGROW") || s == wxT("wxEXPAND"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(wxT("AlignH"), wxT("Expand"));
            if (proxy->GetParent()->AllowChildOrientation(wxVERTICAL))
                proxy->SetPropertyString(wxT("AlignV"), wxT("Expand"));
        }
        else if (s == wxT("wxALIGN_LEFT"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(wxT("AlignH"), wxT("Left"));
        }
        else if (s == wxT("wxALIGN_RIGHT"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(wxT("AlignH"), wxT("Right"));
        }
        else if (s == wxT("wxALIGN_TOP"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxVERTICAL))
                proxy->SetPropertyString(wxT("AlignV"), wxT("Top"));
        }
        else if (s == wxT("wxALIGN_BOTTOM"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxVERTICAL))
                proxy->SetPropertyString(wxT("AlignV"), wxT("Bottom"));
        }
        else if (s == wxT("wxALIGN_CENTER_HORIZONTAL") || s == wxT("wxALIGN_CENTRE_HORIZONTAL"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(wxT("AlignH"), wxT("Centre"));
        }
        else if (s == wxT("wxALIGN_CENTER_VERTICAL") || s == wxT("wxALIGN_CENTRE_VERTICAL"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxVERTICAL))
                proxy->SetPropertyString(wxT("AlignV"), wxT("Centre"));
        }
        else if (s == wxT("wxALIGN_CENTER") || s == wxT("wxALIGN_CENTRE"))
        {
            if (proxy->GetParent()->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(wxT("AlignH"), wxT("Centre"));
            if (proxy->GetParent()->AllowChildOrientation(wxVERTICAL))
                proxy->SetPropertyString(wxT("AlignV"), wxT("Centre"));
        }
        else
        {
            wbProperty* p = proxy->GetProperties().FindProperty(s);
            if (p)
                p->GetVariant() = (bool) TRUE;
        }
    }
    return TRUE;
}

/// Find a mutually exclusive property that is on and should
/// be switched off, when the given property is switched on.
wbProperty* wbRCImporter::FindMutuallyExclusiveProperty(wbProxy* proxy, wbProperty* prop)
{
    if (!proxy)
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

static const wxString g_RCKeywords[] = {
    wxT("COMBOBOX"),
    wxT("CONTROL"),
    wxT("RTEXT"),
    wxT("LTEXT"),
    wxT("CTEXT"),
    wxT("EDITTEXT"),
    wxT("PUSHBUTTON"),
    wxT("GROUPBOX"),
    wxT("SCROLLBAR"),
    wxT("DIALOG"),
    wxT("DIALOGEX"),
    wxT("AUTO3STATE"),
    wxT("AUTOCHECKBOX"),
    wxT("AUTORADIOBUTTON"),
    wxT("CHECKBOX"),
    wxT("DEFPUSHBUTTON"),
    wxT("ICON"),
    wxT("LISTBOX"),
    wxT("PUSHBOX"),
    wxT("RADIOBUTTON"),
    wxT("STATE3"),

    wxT("STYLE"),
    wxT("EXSTYLE"),
    wxT("CAPTION"),
    wxT("FONT"),
    wxT("BEGIN"),
    wxT("END"),
    wxT("CLASS"),
    wxT("LANGUAGE"),
    wxT("BITMAP"),
    wxT("CURSOR"),
    wxT("MENU"),
    wxT("MENUEX"),
    wxT("MESSAGETABLE"),
    wxT("POPUP"),
    wxT("RCDATA"),
    wxT("STRINGTABLE"),
    wxT("VERSIONINFO"),
    wxT("CHARACTERISTICS"),
    wxT("VERSION"),
    wxT("{"),
    wxT("}"),
    wxT("") // Last symbol marker
};

wxString wbRCImporter::ImportImage(const wxString& imageName)
{
    wbDialogModule* module = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    if (!module)
        return wxEmptyString;

    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (!project)
        return wxEmptyString;

    // Find filename for image
    int idx = m_imageNames.Index(imageName);
    if (idx == wxNOT_FOUND)
        return wxEmptyString;

    wxString filename = m_imageFilenames[idx];

    wxString relativePath;
    wxString fullOriginalPath;
    wxString fullDestinationPath;
    wxString relativeDestinationPath;

    if (!wxIsAbsolutePath(filename) && (filename.Find(wxT('\\')) != wxNOT_FOUND || filename.Find(wxT('/')) != wxNOT_FOUND))
    {
        relativePath = wxPathOnly(filename);
    }

    if (!wxIsAbsolutePath(filename))
    {
        fullOriginalPath = wxPathOnly(m_rcFilename) + wxFILE_SEP_PATH + filename;
        fullDestinationPath = project->GetFullPath(filename);
        relativeDestinationPath = filename;
    }
    else
    {
        fullOriginalPath = filename;
        fullDestinationPath = project->GetFullPath(wxFileNameFromPath(filename));
        relativeDestinationPath = wxFileNameFromPath(filename);
    }

#ifdef __WXMSW__
    fullOriginalPath.Replace(wxT("\\"), wxT("/"));
    relativeDestinationPath.Replace(wxT("\\"), wxT("/"));
    relativePath.Replace(wxT("\\"), wxT("/"));
#endif

    if (!wxFileExists(fullDestinationPath))
        module->ImportImage(fullOriginalPath, project, true /* take a copy */, relativePath);

    return relativeDestinationPath;
}

// A class to parse a .RC file, returning
// a wbRCNode containing further nodes (one per dialog resource).
IMPLEMENT_CLASS(wbRCParser, wxObject)

wbRCNode* wbRCParser::Parse(wbStringIntHashMap& identifierMap, const wxString& filename, const wxString& encoding)
{
    if (!wxFileExists(filename))
        return NULL;

    wxTextFile textFile;

    wxString encoding2(encoding);
    if (encoding2.IsEmpty() || encoding2 == wxT("<System"))
    {
#if wxUSE_UNICODE
        encoding2 = wxT("UTF-8");
#else
        encoding2 = wxT("ISO-8859-1");
#endif
    }
    wxLogNull logNull;
    wxCSConv conv(encoding2);
    if (!textFile.Open(filename, conv))
    {
        //  Try default
        if (!textFile.Open(filename))
        {
            return NULL;
        }
    }

    m_topLevelNode = new wbRCNode;

    // TODO: process #includes
    int i = 0;
    int blockScope = 0;
    int len = textFile.GetLineCount();
    while (i < len)
    {
        wxString line(textFile[i]);
        
        line.Trim(TRUE);
        line.Trim(FALSE);

        wxStringTokenizer tokenizer(line, wxT(" "));
        wxString token = tokenizer.GetNextToken();

        if (line.IsEmpty())
            i ++;
        else if (line.Mid(2) == wxT("//"))
            i ++;
        else if (line.Find(wxT("#define")) > 1)
        {
            // This is surely broken. It should be > -1, and there's
            // one too many call to GetNextToken (see call above).
            // TEST!!!
            wxString dummy = tokenizer.GetNextToken();
            wxString name = tokenizer.GetNextToken();
            wxString id = tokenizer.GetNextToken();
            if (!name.IsEmpty() && id.IsNumber())
            {
                long num = 0;
                id.ToLong(& num);
                identifierMap[name] = num;
            }
            i ++;
        }
        else if (token == wxT("BEGIN"))
        {
            blockScope ++;
            i ++;
        }
        else if (token == wxT("END"))
        {
            blockScope --;
            i ++;
        }
        // Don't look inside blocks, because we can
        // erroneously parse stuff that looks like a dialog.
        else if (blockScope == 0 && IsDialog(textFile, i) && ParseDialog(textFile, i, m_topLevelNode))
        {
            // Do nothing
        }
        else if (blockScope == 0 && IsImage(textFile, i) && ParseImage(textFile, i))
        {
            // Do nothing
        }
        else
            i ++;
    }

    return m_topLevelNode;
}

bool wbRCParser::ParseDialog(wxTextFile& textFile, int& i, wbRCNode* parent)
{
    if (!IsDialog(textFile, i))
        return FALSE;

    int len = textFile.GetLineCount();
    int oldIndex = i;

    wxString line(textFile[i]);

    line.Trim(TRUE);
    line.Trim(FALSE);   
   
    i ++;
    EatLinesUntilKeyword(textFile, line, i);

    wxStringTokenizer tokenizer(line, wxT(" "));
    wxString name = tokenizer.GetNextToken();
    wxString type = tokenizer.GetNextToken();

    wbRCNode* dialogNode = new wbRCNode;
    dialogNode->m_type = wxT("DIALOG");
    dialogNode->m_name = name;
    parent->Add(dialogNode);

    wxString rest = tokenizer.GetString();
    GetSizeAndPosition(dialogNode, rest);

    // Now parse the dialog style, etc.
    bool inHead = TRUE;
    while (inHead && i < len)
    {
        line = textFile[i];
        
        line.Trim(TRUE);
        line.Trim(FALSE);   
        
        if (line.IsEmpty())
            i ++;
        else
        {
            tokenizer.SetString(line, wxT(" "));
            wxString token = tokenizer.GetNextToken();
            if (token == wxT("STYLE"))
            {
                i ++;
                EatLinesUntilKeyword(textFile, line, i);
                dialogNode->m_windowStyle = Rest(line).Trim(FALSE);
            }
            else if (token == wxT("EXSTYLE"))
            {
                i ++;
                EatLinesUntilKeyword(textFile, line, i);
                dialogNode->m_exWindowStyle = Rest(line).Trim(FALSE);
            }
            else if (token == wxT("CAPTION"))
            {
                i ++;
                EatLinesUntilKeyword(textFile, line, i);
                wxString rest(Rest(line));
                dialogNode->m_caption = ParseString(rest);
            }
            else if (token == wxT("FONT"))
            {
                i ++;
                EatLinesUntilKeyword(textFile, line, i);
                dialogNode->m_fontSpec = Rest(line).Trim(FALSE);
            }
            else if (token == wxT("BEGIN") || token == wxT("{"))
            {
                inHead = FALSE;
                i ++;
            }
            else
            {
                i ++;
            }
        }
    }
    if (!inHead)
    {
        // Collect controls until END.
        while (i < len)
        {
            line = textFile[i];
            
            line.Trim(TRUE);
            line.Trim(FALSE);   
            
            if (line.IsEmpty())
                i ++;
            else
            {
                wxStringTokenizer tokenizer(line, wxT(" "));
                wxString token = tokenizer.GetNextToken();
                if (token == wxT("END") || token == wxT("}"))
                {
                    i ++;
                    break;
                }
                else if (IsKeyword(token))
                {
                    ParseControl(dialogNode, textFile, i);
                }
                else
                {
                    i ++;
                }
            }
        }
    }

    return TRUE;

    // If we were to fail, have to reset the pointer
    i = oldIndex;
    return FALSE;
}

bool wbRCParser::IsDialog(wxTextFile& textFile, int& i)
{
    wxString line(textFile[i]);

    line.Trim(TRUE);
    line.Trim(FALSE);   
   
    // Is it a dialog statement?
    if (!line.IsEmpty())
    {
        wxStringTokenizer tokenizer(line, wxT(" "));
        wxString name = tokenizer.GetNextToken();
        if (tokenizer.HasMoreTokens())
        {
            wxString type = tokenizer.GetNextToken();
            if (type == wxT("DIALOG") || type == wxT("DIALOGEX"))
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}

/// Try to find and parse a control at this line.
bool wbRCParser::ParseControl(wbRCNode* parent, wxTextFile& textFile, int& i)
{
 //   int len = textFile.GetLineCount();
    wxString line(textFile[i]);

    line.Trim(TRUE);
    line.Trim(FALSE);

    i ++;
    EatLinesUntilKeyword(textFile, line, i);
   
    wxStringTokenizer tokenizer(line, wxT(" "));
    wxString type = tokenizer.GetNextToken();

    wbRCNode* child = new wbRCNode;
    parent->Add(child);
    child->m_type = type;

    wxString rest = tokenizer.GetString();

    bool foundCaption = FALSE ;
    wxString caption = ParseString(rest, & foundCaption );
    if (foundCaption)
        child->m_caption = caption;
    else
        child->m_name = caption;

    child->m_imageName = child->m_name;

    if (type == wxT("CONTROL"))
    {
        tokenizer.SetString(rest, wxT(","));
        child->m_name = tokenizer.GetNextToken();
        rest = tokenizer.GetString();

        child->m_className = ParseString(rest);
        tokenizer.SetString(rest, wxT(","));

        child->m_windowStyle = tokenizer.GetNextToken();
        rest = tokenizer.GetString();
        GetSizeAndPosition(child, rest);
    }
    else
    {
        tokenizer.SetString(rest, wxT(","));

        // If we just got a string, we need to get the identifier now
        if (foundCaption)
        {
            child->m_name = tokenizer.GetNextToken();
        }
        if (!tokenizer.HasMoreTokens())
            return TRUE;
        
        rest = tokenizer.GetString();

        GetSizeAndPosition(child, rest);
        tokenizer.SetString(rest, wxT(","));
        if (tokenizer.HasMoreTokens())
            child->m_windowStyle = tokenizer.GetNextToken();
    }

    return TRUE;
}

/// Concatenate lines that belong to the same definition
void wbRCParser::EatLinesUntilKeyword(wxTextFile& textFile, wxString& line, int& i)
{
    while (i < (int) textFile.GetLineCount())
    {
        wxString line2(textFile[i]);
        line2.Trim(TRUE);
        line2.Trim(FALSE);

        if (line2.IsEmpty())
            i ++;
        else if (line2.Mid(2) == wxT("//"))
            i ++;
        else
        {
            wxStringTokenizer tokenizer(line2, wxT(" "));
            wxString token = tokenizer.GetNextToken();
            if (IsKeyword(token))
            {
                return;
            }
            else
            {
                line = line + wxT(" ") + line2;
                i ++;
            }
        }
    }
}

/// Is this a keyword?
bool wbRCParser::IsKeyword(const wxString& word)
{
    int i = 0;
    while (TRUE)
    {
        if (g_RCKeywords[i].IsEmpty())
            return FALSE;
        else if (g_RCKeywords[i] == word)
            return TRUE;
        i ++;
    }
    return FALSE;
}

/// Get size and position.
void wbRCParser::GetSizeAndPosition(wbRCNode* node, wxString& line)
{
    if (!line.IsEmpty() && line.GetChar(0) == wxT(','))
        line = line.Mid(1);
    wxStringTokenizer tokenizer(line, wxT(","));
    wxString xStr = tokenizer.GetNextToken();
    wxString yStr = tokenizer.GetNextToken();
    wxString widthStr = tokenizer.GetNextToken();
    wxString heightStr = tokenizer.GetNextToken();

    node->m_pos.x = (int) wxAtoi(xStr);
    node->m_pos.y = (int) wxAtoi(yStr);
    node->m_size.x = (int) wxAtoi(widthStr);
    node->m_size.y = (int) wxAtoi(heightStr);

    line = tokenizer.GetString();
}

/// Get the line without the first token.
wxString wbRCParser::Rest(const wxString& str)
{
    wxStringTokenizer tokenizer(str, wxT(" "));
    wxString dummy = tokenizer.GetNextToken();
    return tokenizer.GetString();
}

wxString wbRCParser::ParseString(wxString& line, bool* foundCaption)
{
    if (foundCaption) *foundCaption = FALSE;
    wxString str;
    line.Trim(FALSE);
    int i = 0;
    int len = line.Length();
    if (len > 0 && line.GetChar(0) == wxT('"'))
    {
        if (foundCaption) *foundCaption = TRUE;

        i ++;
        while (i < len && line.GetChar(i) != wxT('"'))
        {
            str += line.GetChar(i);
            i ++;
        }
        if (i < len && line.GetChar(i) == wxT('"'))
            i ++;
    }
    // No quote, so just parse an identifier
    else if (len > 0)
    {
        while (i < len && (wxIsalnum(line.GetChar(i)) || line.GetChar(i) == wxT('_') || line.GetChar(i) == wxT('-')))
        {
            str += line.GetChar(i);
            i ++;
        }
    }

    if (i < len && line.GetChar(i) == wxT(','))
        i ++;
    line = line.Mid(i);
    return str;
}

/// Split string into tokens separated by spaces, treating strings containing spaces as single tokens
bool wbRCParser::SplitString(const wxString& line, wxArrayString& tokens)
{
    size_t len = line.Length();
    size_t i;
    wxString token;
    for (i = 0; i < len; i++)
    {
        // Eat whitespace
        while (i < len && (line[i] == wxT(' ') || line[i] == wxT('\t')))
            i ++;

        if (i >= len)
            break;

        if (!token.IsEmpty())
        {
            tokens.Add(token);
            token = wxEmptyString;
        }
        
        wxChar ch = line[i];
        if (ch == wxT('\"'))
        {
            i ++;

            do
            {
                ch = line[i];
                if (ch != wxT('\"'))
                {
                    token += ch;
                }
                i ++;

            } while (i < len && ch != wxT('\"'));

            tokens.Add(token);
        }
        else
        {
            // Eat token
            while (i < len && (line[i] != wxT(' ') && line[i] != wxT('\t')))
            {
                token += line[i];
                i ++;
            }
        }
    }

    if (!token.IsEmpty())
    {
        tokens.Add(token);
        token = wxEmptyString;
    }
    
    return true;
}

/// Try to find and parse an image at this line
bool wbRCParser::ParseImage(wxTextFile& textFile, int& i)
{
    wxString line(textFile[i]);

    line.Trim(TRUE);
    line.Trim(FALSE);   
   
    if (!line.IsEmpty())
    {
        wxArrayString tokens;
        if (SplitString(line, tokens) && tokens.GetCount() > 0)
        {
            int len = tokens.GetCount();
            int tokenIdx = 0;
            
            wxString name = tokens[tokenIdx];
            tokenIdx ++;
            
            if (tokenIdx < len)
            {
                wxString type = tokens[tokenIdx];
                tokenIdx ++;
                
                if (tokenIdx < len && (type == wxT("ICON") || type == wxT("BITMAP")))
                {
                    wxString token = tokens[tokenIdx];
                    tokenIdx ++;
                    
                    if (token == wxT("FIXED") || token == wxT("MOVEABLE") || token == wxT("DISCARDABLE") || token == wxT("PURE") ||
                        token == wxT("IMPURE") || token == wxT("SHARED") || token == wxT("NONSHARED"))
                    {
                        tokenIdx ++;
                        token = tokens[tokenIdx];
                    }
                    
                    if (!token.IsEmpty() && token[0] == wxT('\"'))
                        token = token.Mid(1);
                    if (!token.IsEmpty() && token[token.Length()-1] == wxT('\"'))
                        token = token.Left(token.Length()-1);
                    
                    m_imageNames.Add(name);

                    token.Replace(wxT("\\\\"), wxT("\\"));
                    m_imageFilenames.Add(token);
                    
                    i ++;
                    
                    return TRUE;
                }
            }
        }
    }
    
    return FALSE;
}

/// Is there an image at this line?
bool wbRCParser::IsImage(wxTextFile& textFile, int& i)
{
    wxString line(textFile[i]);

    line.Trim(TRUE);
    line.Trim(FALSE);   
   
    // Is it a bitmap or icon statement?
    if (!line.IsEmpty())
    {
        wxStringTokenizer tokenizer(line, wxT(" "));
        wxString name = tokenizer.GetNextToken();
        if (tokenizer.HasMoreTokens())
        {
            wxString type = tokenizer.GetNextToken();
            if (type == wxT("ICON") || type == wxT("BITMAP"))
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
