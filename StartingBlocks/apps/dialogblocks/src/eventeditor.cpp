/////////////////////////////////////////////////////////////////////////////
// Name:        eventeditor.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/notebook.h"

#include "eventeditor.h"
#include "wbdocview.h"
#include "wbutils.h"
#include "wbmodule.h"
#include "guide/pmproject.h"

////@begin XPM images
////@end XPM images

/*!
 * wbEventHandlerEditor type definition
 */

IMPLEMENT_CLASS( wbEventHandlerEditor, wxScrolledWindow )

/*!
 * wbEventHandlerEditor event table definition
 */

BEGIN_EVENT_TABLE( wbEventHandlerEditor, wxScrolledWindow )

////@begin wbEventHandlerEditor event table entries
    EVT_IDLE( wbEventHandlerEditor::OnIdle )

    EVT_UPDATE_UI( ID_EVENT_HANDLER_STATIC, wbEventHandlerEditor::OnUpdateEventHandlerStatic )

    EVT_CHECKLISTBOX( ID_EVENT_HANDLER_CHECKLISTBOX, wbEventHandlerEditor::OnEventHandlerChecklistbox )
    EVT_UPDATE_UI( ID_EVENT_HANDLER_CHECKLISTBOX, wbEventHandlerEditor::OnUpdateEventHandlerChecklistbox )

    EVT_UPDATE_UI( ID_EVENT_HANDLER_DESCRIPTION, wbEventHandlerEditor::OnUpdateEventHandlerDescription )

#if defined(wbEVENT_EDITOR_CLASS_COMBO_BOX)
    EVT_COMBOBOX( ID_EVENT_HANDLER_CLASS_NAME, wbEventHandlerEditor::OnEventHandlerClassNameSelected )
    EVT_UPDATE_UI( ID_EVENT_HANDLER_CLASS_NAME, wbEventHandlerEditor::OnEventHandlerClassNameUpdate )
#endif

    EVT_TEXT( ID_EVENT_HANDLER_FUNCTION_NAME, wbEventHandlerEditor::OnEventHandlerFunctionName )
    EVT_UPDATE_UI( ID_EVENT_HANDLER_FUNCTION_NAME, wbEventHandlerEditor::OnUpdateEventHandlerFunctionName )

    EVT_BUTTON( ID_EVENT_HANDLER_EDIT_FUNCTION_NAME, wbEventHandlerEditor::OnEventHandlerEditFunctionNameClick )
    EVT_UPDATE_UI( ID_EVENT_HANDLER_EDIT_FUNCTION_NAME, wbEventHandlerEditor::OnEventHandlerEditFunctionNameUpdate )

    EVT_BUTTON( ID_EVENT_HANDLER_GOTO, wbEventHandlerEditor::OnEventHandlerGotoClick )
    EVT_UPDATE_UI( ID_EVENT_HANDLER_GOTO, wbEventHandlerEditor::OnEventHandlerGotoUpdate )

    EVT_CHOICE( ID_EVENT_HANDLER_ACTION, wbEventHandlerEditor::OnEventHandlerActionSelected )
    EVT_UPDATE_UI( ID_EVENT_HANDLER_ACTION, wbEventHandlerEditor::OnEventHandlerActionUpdate )

    EVT_COMBOBOX( ID_EVENT_HANDLER_ACTION_PARAMETER, wbEventHandlerEditor::OnEventHandlerActionParameterSelected )
    EVT_TEXT( ID_EVENT_HANDLER_ACTION_PARAMETER, wbEventHandlerEditor::OnEventHandlerActionParameterUpdated )
    EVT_UPDATE_UI( ID_EVENT_HANDLER_ACTION_PARAMETER, wbEventHandlerEditor::OnEventHandlerActionParameterUpdate )

////@end wbEventHandlerEditor event table entries

    EVT_LISTBOX( ID_EVENT_HANDLER_CHECKLISTBOX, wbEventHandlerEditor::OnEventHandlerChecklistboxSelect )
    EVT_LISTBOX_DCLICK( ID_EVENT_HANDLER_CHECKLISTBOX, wbEventHandlerEditor::OnEventHandlerChecklistboxDoubleClick )
END_EVENT_TABLE()

/*!
 * wbEventHandlerEditor constructor
 */

wbEventHandlerEditor::wbEventHandlerEditor( wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, long style )
{
    m_document = NULL;
    m_currentSelection = -1;
    m_eventHandlers = NULL;

////@begin wbEventHandlerEditor member initialisation
    m_eventHandlersLabelCtrl = NULL;
    m_eventHandlerListBox = NULL;
    m_descriptionLabelCtrl = NULL;
    m_descriptionWindow = NULL;
#if defined(wbEVENT_EDITOR_CLASS_COMBO_BOX)
    m_classNameComboCtrl = NULL;
#endif
    m_functionNameTextCtrl = NULL;
    m_actionNameTextCtrl = NULL;
    m_actionParameterTextCtrl = NULL;
////@end wbEventHandlerEditor member initialisation

    wxScrolledWindow::Create( parent, id, pos, size, style );

    CreateControls();
}

/*!
 * Control creation for wbEventHandlerEditor
 */

void wbEventHandlerEditor::CreateControls()
{    
////@begin wbEventHandlerEditor content construction
    wbEventHandlerEditor* itemScrolledWindow1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemScrolledWindow1->SetSizer(itemBoxSizer2);

    wxBoxSizer* itemBoxSizer3 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(itemBoxSizer3, 1, wxGROW|wxALL, 5);

    m_eventHandlersLabelCtrl = new wxStaticText( itemScrolledWindow1, ID_EVENT_HANDLER_STATIC, _("&Event handlers:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(m_eventHandlersLabelCtrl, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_eventHandlerListBoxStrings;
    m_eventHandlerListBox = new wxCheckListBox( itemScrolledWindow1, ID_EVENT_HANDLER_CHECKLISTBOX, wxDefaultPosition, wxSize(-1, 80), m_eventHandlerListBoxStrings, wxLB_SINGLE );
    m_eventHandlerListBox->SetHelpText(_("Check the event handlers you wish to handle."));
    if (wbEventHandlerEditor::ShowToolTips())
        m_eventHandlerListBox->SetToolTip(_("Check the event handlers you wish to handle."));
    itemBoxSizer3->Add(m_eventHandlerListBox, 1, wxGROW|wxALL, 5);

    m_descriptionLabelCtrl = new wxStaticText( itemScrolledWindow1, ID_EVENT_HANDLER_STATIC, _("&Description:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer3->Add(m_descriptionLabelCtrl, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_descriptionWindow = new wbHtmlWindow( itemScrolledWindow1, ID_EVENT_HANDLER_DESCRIPTION, wxDefaultPosition, wxSize(200, 55), wxHW_SCROLLBAR_AUTO|wxHSCROLL|wxVSCROLL );
    m_descriptionWindow->SetHelpText(_("A description of the selected event handler."));
    if (wbEventHandlerEditor::ShowToolTips())
        m_descriptionWindow->SetToolTip(_("A description of the selected event handler."));
    itemBoxSizer3->Add(m_descriptionWindow, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer8 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer8, 0, wxGROW, 5);

#if defined(wbEVENT_EDITOR_CLASS_COMBO_BOX)
    wxBoxSizer* itemBoxSizer9 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer8->Add(itemBoxSizer9, 0, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText10 = new wxStaticText( itemScrolledWindow1, ID_STATICTEXT, _("&Class:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer9->Add(itemStaticText10, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_classNameComboCtrlStrings;
    m_classNameComboCtrl = new wxComboBox( itemScrolledWindow1, ID_EVENT_HANDLER_CLASS_NAME, wxEmptyString, wxDefaultPosition, wxSize(160, -1), m_classNameComboCtrlStrings, wxCB_READONLY );
    m_classNameComboCtrl->SetHelpText(_("Choose the class containing the event handler."));
    if (wbEventHandlerEditor::ShowToolTips())
        m_classNameComboCtrl->SetToolTip(_("Choose the class containing the event handler."));
    itemBoxSizer9->Add(m_classNameComboCtrl, 0, wxGROW|wxALL, 5);

#endif

    wxBoxSizer* itemBoxSizer12 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer8->Add(itemBoxSizer12, 1, wxALIGN_CENTER_VERTICAL, 5);

    wxStaticText* itemStaticText13 = new wxStaticText( itemScrolledWindow1, ID_EVENT_HANDLER_STATIC, _("&Function name:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer12->Add(itemStaticText13, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_functionNameTextCtrl = new wbEventHandlerFunctionNameEditorCtrl( itemScrolledWindow1, ID_EVENT_HANDLER_FUNCTION_NAME, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_READONLY );
    m_functionNameTextCtrl->SetHelpText(_("Double-click to edit the name of the selected event handler."));
    if (wbEventHandlerEditor::ShowToolTips())
        m_functionNameTextCtrl->SetToolTip(_("Double-click to edit the name of the selected event handler."));
    itemBoxSizer12->Add(m_functionNameTextCtrl, 0, wxGROW|wxALL, 5);

    wxButton* itemButton15 = new wxButton( itemScrolledWindow1, ID_EVENT_HANDLER_EDIT_FUNCTION_NAME, _("Edi&t"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton15->SetHelpText(_("Edit the name of the selected event handler."));
    if (wbEventHandlerEditor::ShowToolTips())
        itemButton15->SetToolTip(_("Edit the name of the selected event handler."));
    itemBoxSizer8->Add(itemButton15, 0, wxALIGN_BOTTOM|wxTOP|wxBOTTOM, 5);

    wxButton* itemButton16 = new wxButton( itemScrolledWindow1, ID_EVENT_HANDLER_GOTO, _("&View"), wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT );
    itemButton16->SetHelpText(_("View the function source."));
    if (wbEventHandlerEditor::ShowToolTips())
        itemButton16->SetToolTip(_("View the function source."));
    itemBoxSizer8->Add(itemButton16, 0, wxALIGN_BOTTOM|wxTOP|wxBOTTOM, 5);

    wxBoxSizer* itemBoxSizer17 = new wxBoxSizer(wxHORIZONTAL);
    itemBoxSizer3->Add(itemBoxSizer17, 0, wxGROW, 5);

    wxBoxSizer* itemBoxSizer18 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer17->Add(itemBoxSizer18, 0, wxGROW, 5);

    wxStaticText* itemStaticText19 = new wxStaticText( itemScrolledWindow1, ID_EVENT_HANDLER_STATIC, _("&Action:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer18->Add(itemStaticText19, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_actionNameTextCtrlStrings;
    m_actionNameTextCtrlStrings.Add(_("<None>"));
    m_actionNameTextCtrlStrings.Add(_("Show window"));
    m_actionNameTextCtrlStrings.Add(_("Show unique window"));
    m_actionNameTextCtrlStrings.Add(_("Destroy window"));
    m_actionNameTextCtrlStrings.Add(_("Show message"));
    m_actionNameTextCtrlStrings.Add(_("Show help"));
    m_actionNameTextCtrl = new wxChoice( itemScrolledWindow1, ID_EVENT_HANDLER_ACTION, wxDefaultPosition, wxSize(160, -1), m_actionNameTextCtrlStrings, 0 );
    m_actionNameTextCtrl->SetHelpText(_("Specify an action to implement simple prototyping."));
    if (wbEventHandlerEditor::ShowToolTips())
        m_actionNameTextCtrl->SetToolTip(_("Specify an action to implement simple prototyping."));
    itemBoxSizer18->Add(m_actionNameTextCtrl, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer21 = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer17->Add(itemBoxSizer21, 1, wxGROW, 5);

    wxStaticText* itemStaticText22 = new wxStaticText( itemScrolledWindow1, ID_EVENT_HANDLER_STATIC, _("&Parameter:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer21->Add(itemStaticText22, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    wxArrayString m_actionParameterTextCtrlStrings;
    m_actionParameterTextCtrl = new wxComboBox( itemScrolledWindow1, ID_EVENT_HANDLER_ACTION_PARAMETER, wxEmptyString, wxDefaultPosition, wxDefaultSize, m_actionParameterTextCtrlStrings, wxCB_DROPDOWN );
    m_actionParameterTextCtrl->SetHelpText(_("Specify a parameter for the current action."));
    if (wbEventHandlerEditor::ShowToolTips())
        m_actionParameterTextCtrl->SetToolTip(_("Specify a parameter for the current action."));
    itemBoxSizer21->Add(m_actionParameterTextCtrl, 0, wxGROW|wxALL, 5);

////@end wbEventHandlerEditor content construction

#if 0
    if (wbHasSmallScreen())
    {
        m_staticBoxSizer->Show(m_eventHandlersLabelCtrl, false);
        m_staticBoxSizer->Show(m_descriptionLabelCtrl, false);
    }
#endif

    m_descriptionWindow->SetBorders(4);

#if 1 // wxCHECK_VERSION(2,5,3) && defined(__WXGTK20__)
    int fontSize = 10;

    m_descriptionWindow->SetStandardFonts(fontSize);
#endif

    SetScrollRate(10, 10);
}

/// Make a suitable HTML page out of the string
wxString wbEventHandlerEditor::MakeHtml(const wxString str)
{
    wxString bodyString = wbGetSystemColoursBodyTag();

    wxString html;
    html << wxT("<HTML>") << bodyString << str << wxT("</BODY></HTML>");
    return html;
}


/*!
 * Update event handler for ID_EVENT_HANDLER_STATIC
 */

void wbEventHandlerEditor::OnUpdateEventHandlerStatic( wxUpdateUIEvent& event )
{
    event.Enable(m_document != NULL);
}

/*!
 * Event handler for ID_EVENT_HANDLER_CHECKLISTBOX
 */

void wbEventHandlerEditor::OnEventHandlerChecklistbox( wxCommandEvent& event )
{
    int sel = event.GetSelection();
    m_currentSelection = sel;
    TransferDataFromWindow();
    if (m_document)
    {
        // Modify this document, and the top-level document
        Modify();

        wxString functionName = m_functionNames[(size_t) sel];
        wxString className = m_classNames[(size_t) sel];
        if (!functionName.IsEmpty())
        {
            bool isChecked = m_eventHandlerListBox->IsChecked(sel);
            if (isChecked)
            {
                // Remove any deletions of this function, in
                // case we unchecked, then checked
                RemoveFunctionDeletion(className, functionName);
            }
            else
            {
                // Schedule a function deletion since we
                // are removing the event handler.
                AddFunctionDeletion(className, functionName);
            }
        }
    }
}

/*!
 * Event handler for ID_EVENT_HANDLER_CHECKLISTBOX
 */

void wbEventHandlerEditor::OnEventHandlerChecklistboxSelect( wxCommandEvent& event )
{
    int sel = event.GetSelection();
    DoSetSelection(sel);
}

void wbEventHandlerEditor::DoSetSelection(int sel)
{
    m_currentSelection = -1;
    if (sel > -1)
    {
        wxString eventName = m_eventHandlerListBox->GetString(sel);
        // The following 3 lines are necessary for wxGTK, or the
        // edit control is disabled for editing for some reason.
        m_functionNameTextCtrl->Enable(TRUE);

        // No - now we don't allow this to be editable directly.
        // m_functionNameTextCtrl->SetEditable(TRUE);

        wxNotebook* nb = wxDynamicCast(GetParent(), wxNotebook);
        if (nb && nb->GetPage(nb->GetSelection()) == this)
        {
            // Set the focus only if the event editor is selected, otherwise
            // we might cause the page to be selected unintentionally
            // as a side effect of the SetFocus call.
            m_functionNameTextCtrl->SetFocus();
        }
        
        m_functionNameTextCtrl->SetValue(m_functionNames[(size_t) sel]);
        wxString actionName = m_actionNames[(size_t) sel];
        int actionSel = wbActionStringToInt(actionName);
        wxString actionParameters = m_actionParameters[(size_t) sel];
        m_actionNameTextCtrl->SetSelection(actionSel);
        UpdateParameterDropDown();
        m_actionParameterTextCtrl->SetValue(actionParameters);

#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
        wxString className = m_classNames[(size_t) sel];
        if ((className.IsEmpty() && m_classNameComboCtrl->GetCount() > 0) || m_classNameComboCtrl->GetCount() == 1)
        {
            className = m_classNameComboCtrl->GetString(0);
            m_classNames[(size_t) sel] = className;
        }

        if (m_classNameComboCtrl->FindString(className) != wxNOT_FOUND)
            m_classNameComboCtrl->SetStringSelection(className);
#endif

        wbEventHandlerInfo* info = m_eventHandlers->FindInfo(eventName);
        if (info)
            m_descriptionWindow->SetPage(MakeHtml(info->GetDoc()));
    }
    m_currentSelection = sel;
}


/*!
 * Update event handler for ID_EVENT_HANDLER_CHECKLISTBOX
 */

void wbEventHandlerEditor::OnUpdateEventHandlerChecklistbox( wxUpdateUIEvent& event )
{
    event.Enable(m_document != NULL);
}

/*!
 * Update event handler for ID_EVENT_HANDLER_DESCRIPTION
 */

void wbEventHandlerEditor::OnUpdateEventHandlerDescription( wxUpdateUIEvent& event )
{
    event.Enable(m_document != NULL && m_eventHandlerListBox->GetSelection() > -1);
}

/*!
 * Event handler for ID_EVENT_HANDLER_FUNCTION_NAME
 */

void wbEventHandlerEditor::OnEventHandlerFunctionName( wxCommandEvent& event )
{
    if (m_currentSelection > -1)
    {
        wxString oldStr = m_functionNames[m_currentSelection];
        m_functionNames[m_currentSelection] = m_functionNameTextCtrl->GetValue();
        TransferDataFromWindow();
        if (m_document && oldStr != m_functionNames[m_currentSelection])
        {
            Modify();

            // Add a note to replace the function name next time
            // the code is regenerated.
            AddNameChange(m_classNames[m_currentSelection], oldStr, m_functionNames[m_currentSelection]);
        }
    }
}

/*!
 * Update event handler for ID_EVENT_HANDLER_FUNCTION_NAME
 */

void wbEventHandlerEditor::OnUpdateEventHandlerFunctionName( wxUpdateUIEvent& event )
{
    if (m_document != NULL && m_eventHandlerListBox->GetSelection() > -1)
    {
        event.Enable(TRUE);
    }
    else
        event.Enable(FALSE);
}

/*!
 * Should we show tooltips?
 */

bool wbEventHandlerEditor::ShowToolTips()
{
    return wbUseToolTips();
}

/// Transfers data
bool wbEventHandlerEditor::TransferDataToWindow()
{
    int sel = m_currentSelection;

    if (m_document && sel > -1)
    {
        wxString eventName = m_eventHandlerListBox->GetString(sel);
        m_functionNameTextCtrl->SetValue(m_functionNames[(size_t) sel]);
        m_actionNameTextCtrl->SetSelection(wbActionStringToInt(m_actionNames[(size_t) sel]));
        m_actionParameterTextCtrl->SetValue(m_actionParameters[(size_t) sel]);
#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
        wxString className = m_classNames[(size_t) sel];
        if (className.IsEmpty() && m_classNameComboCtrl->GetCount() > 0)
            className = m_classNameComboCtrl->GetString(0);

        if (m_classNameComboCtrl->FindString(className) != wxNOT_FOUND)
            m_classNameComboCtrl->SetStringSelection(className);
#endif
        wbEventHandlerInfo* info = m_eventHandlers->FindInfo(eventName);
        if (info)
            m_descriptionWindow->SetPage(MakeHtml(info->GetDoc()));
    }
    else
    {
        m_functionNameTextCtrl->Clear();
        m_actionNameTextCtrl->SetSelection(0);
        m_actionParameterTextCtrl->SetValue(wxEmptyString);
        m_actionParameterTextCtrl->Clear();
        m_descriptionWindow->SetPage(MakeHtml(wxEmptyString));
    }

    return TRUE;
}

/// Transfers data
bool wbEventHandlerEditor::TransferDataFromWindow()
{
    if (m_document)
    {
        m_document->GetEventHandlers().Clear();

        size_t len = m_eventHandlerListBox->GetCount();
        size_t i;
        for (i = 0; i < len; i++)
        {
            if (m_eventHandlerListBox->IsChecked(i))
            {
                wxString eventName = m_eventHandlerListBox->GetString(i);
                wxString functionName = m_functionNames[i];
                wxString actionName = m_actionNames[i];
                wxString actionParameter = m_actionParameters[i];
                wxString className = m_classNames[i];

                wxString str = eventName + wxT("|") + functionName ;

                // if (!actionName.IsEmpty() && actionName != wbACTION_STR_NONE)
                {
                    str = str + wxT("|") + actionName + wxT("|") + actionParameter;
                }
                // if (!className.IsEmpty())
                {
                    str += wxT("|");
                    str += className;
                }

                m_document->GetEventHandlers().Add(str);

            }
        }
    }
    return TRUE;
}

/// Shows the event handlers
void wbEventHandlerEditor::UpdateView()
{
    wbDialogDocument* doc = m_document;

    // Make sure we don't trigger a TransferFromWindow at this point
    m_document = NULL;
    m_eventHandlerListBox->Clear();
    m_functionNameTextCtrl->Clear();
    m_descriptionWindow->SetPage(MakeHtml(wxEmptyString));

    m_functionNames.Clear();
    m_actionNames.Clear();
    m_actionParameters.Clear();
    m_classNames.Clear();

    m_document = doc;

    m_currentSelection = -1;

#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
    m_classNameComboCtrl->Clear();
#endif

    if (m_document)
    {
        //m_staticBox->Enable(TRUE);
        wxString msg;
        wxString title(m_document->GetProxy()->GetTreeTitle());
        // wxString className(m_document->GetProxy()->GetPropertyString(wxT("Class")));
        // if (className.IsEmpty())
        //     className = m_document->GetProxy()->GetCPPBaseClassName();
        msg.Printf(_("Event handlers for %s"), title.c_str());
        //m_staticBox->SetLabel(msg);
        msg += wxT(":");
        m_eventHandlersLabelCtrl->SetLabel(msg);

        m_eventHandlerListBox->Enable(TRUE);

        m_eventHandlers = wbEventHandlerInfos::FindOrCreateInfos(m_document->GetProxy());

        size_t i;
        for (i = 0; i < m_eventHandlers->GetInfos().GetCount(); i++)
        {
            wbEventHandlerInfo* info = (wbEventHandlerInfo*) m_eventHandlers->GetInfos().Item(i)->GetData();

            wxString eventName = info->GetEventName();

            m_eventHandlerListBox->Append(eventName);

            // Instantiate the template
            wxString functionName = info->GetFunctionNameTemplate();
            wxString idName = wbMakeIdentifierName(m_document->GetProxy()->GetPropertyString(wxT("Id name")));
            functionName.Replace(wxT("%IDNAME%"), idName);
            wxString actionName, actionParameter, className;

            if (HasEvent(eventName, functionName, actionName, actionParameter, className))
                m_eventHandlerListBox->Check(m_eventHandlerListBox->GetCount() - 1,
                    TRUE);

            m_functionNames.Add(functionName);
            m_actionNames.Add(actionName);
            m_actionParameters.Add(actionParameter);
            m_classNames.Add(className);
        }

#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
        m_classNameComboCtrl->Clear();
        wxArrayString availableClassNames;

        // Find all available class names
        wbProxy* p = doc->GetProxy();
        while (p)
        {
            if (p->IsKindOf(CLASSINFO(wbWindowProxy)) && p->IsIndependent())
            {
                availableClassNames.Add(p->GetPropertyString(wxT("Class")));
            }
            p = p->GetParent();
        }
        m_classNameComboCtrl->Append(availableClassNames);
#endif

        if (m_eventHandlerListBox->GetCount() > 0)
        {
            m_eventHandlerListBox->SetSelection(0);
            DoSetSelection(0);
        }
        else
            TransferDataToWindow();
    }
    else
    {
        //m_staticBox->Enable(FALSE);
        //m_staticBox->SetLabel(_("Event handlers"));
        m_eventHandlersLabelCtrl->SetLabel(_("Event handlers:"));
    }
}

/// Does the proxy contain this event?
bool wbDocumentHasEvent(wbDialogDocument* document, const wxString& eventName, wxString& functionName,
                                    wxString& actionName, wxString& actionParameter, wxString& className)
{
    actionName = wbACTION_STR_NONE;
    actionParameter = wxEmptyString;

    if (!document)
        return FALSE;

    wxArrayString& eventHandlers = document->GetEventHandlers();
    size_t i;
    for (i = 0; i < eventHandlers.GetCount(); i++)
    {
        wxString eventHandlerSpec = eventHandlers[i];
        wxString eventName2, handlerFunctionName, action, actionArg, className2;
        wbParseEventHandler(eventHandlerSpec, eventName2, handlerFunctionName, action, actionArg, className2);
        if (eventName == eventName2)
        {
            functionName = handlerFunctionName;
            actionName = action;
            actionParameter = actionArg;
            className = className2;
            return TRUE;
        }
    }
    return FALSE;
}

/// Does the proxy contain this event?
bool wbEventHandlerEditor::HasEvent(const wxString& eventName, wxString& functionName,
                                    wxString& actionName, wxString& actionParameter, wxString& className)
{
    return wbDocumentHasEvent(m_document, eventName, functionName, actionName, actionParameter, className);
#if 0
    actionName = wbACTION_STR_NONE;
    actionParameter = wxEmptyString;

    if (!m_document)
        return FALSE;

    wxArrayString& eventHandlers = m_document->GetEventHandlers();
    size_t i;
    for (i = 0; i < eventHandlers.GetCount(); i++)
    {
        wxString eventHandlerSpec = eventHandlers[i];
        wxString eventName2, handlerFunctionName, action, actionArg, className2;
        wbParseEventHandler(eventHandlerSpec, eventName2, handlerFunctionName, action, actionArg, className2);
        if (eventName == eventName2)
        {
            functionName = handlerFunctionName;
            actionName = action;
            actionParameter = actionArg;
            className = className2;
            return TRUE;
        }
    }
    return FALSE;
#endif
}

/// Fix any pending code changes for name change
void wbEventHandlerEditor::AddNameChange(const wxString& className, const wxString& oldName, const wxString& newName)
{
    wbProxy* topLevel = NULL;
    if (m_document->GetProxy()->IsIndependent())
        topLevel = m_document->GetProxy();
    else
        topLevel = m_document->GetProxy()->FindPanelAncestorProxy(TRUE);

    if (!topLevel)
        topLevel = m_document->GetProxy();

    wbDialogDocument* doc = m_document->GetProxy()->FindTopLevelProxy(false)->GetDocument();

    wxString className2 = className;
    wbProxy* proxyForThisClass;

    if (className2.IsEmpty())
    {
        className2 = topLevel->GetPropertyString(wxT("Class"));
        proxyForThisClass = topLevel;
    }
    else
    {
        proxyForThisClass = doc->GetProxy()->FindWindowByClassName(className2);
    }

    // First see if we already have a name change for this
    // function
    wxObjectList::compatibility_iterator node = doc->GetCodeChanges().GetFirst();
    while (node)
    {
        wbCodeChange* change = (wbCodeChange*) node->GetData();

        // The old way of saying this is a wbCodeChangeName type of change
        if (change->GetProperty().GetName() == wxT("FunctionName"))
        {
            wxString oldFunctionName = change->GetOldValue().GetString();
            wxString newFunctionName = change->GetProperty().GetValue();
            wxString oldClassName = change->GetExtraInfo();

            if (oldFunctionName == oldName && oldClassName == className2)
            {
                change->GetProperty().GetVariant() = newName;
                return;
            }

        }
        node = node->GetNext();
    }

    // Does the passed proxy have to be the one containing the class/function?

    wbCodeChange* newChange = new wbCodeChange(proxyForThisClass,
        wbProperty(wxT(""), wxVariant(newName, wxT("FunctionName"))),
        wxVariant(oldName, wxT("FunctionName")), className2);
    doc->AddCodeChange(newChange);
}

/// Get the class::functionname for the given function
wxString wbEventHandlerEditor::GetQualifiedFunctionName(const wxString& className, const wxString& functionName)
{
    wxString className2 = className;

    if (className2.IsEmpty())
    {
        wbProxy* topLevel = NULL;
        if (m_document->GetProxy()->IsIndependent())
            topLevel = m_document->GetProxy();
        else
            topLevel = m_document->GetProxy()->FindPanelAncestorProxy(TRUE);
        
        if (!topLevel)
            topLevel = m_document->GetProxy();
        
        className2 = topLevel->GetPropertyString(wxT("Class"));
    }

    wxString qualifiedFunction = className2 + wxT("::") + functionName;
    return qualifiedFunction;
}

/// Fix any pending code changes for function deletion
void wbEventHandlerEditor::AddFunctionDeletion(const wxString& className, const wxString& functionName)
{
    wbDialogDocument* doc = m_document->GetProxy()->FindTopLevelProxy(false)->GetDocument();

    wxString functionToDelete = GetQualifiedFunctionName(className, functionName);
    if (functionToDelete.IsEmpty())
        return;

    // First see if we already have a function deletion for this
    // function
    wxObjectList::compatibility_iterator node = doc->GetCodeChanges().GetFirst();
    while (node)
    {
        wbCodeChange* change = (wbCodeChange*) node->GetData();

        // The old way of saying this is a wbCodeChangeName type of change
        if (change->GetType() == wbCodeRemoveFunction)
        {
            wxString oldFunctionName = change->GetExtraInfo();

            if (functionToDelete == oldFunctionName)
            {
                return;
            }

        }
        node = node->GetNext();
    }

    wbCodeChange* newChange = new wbCodeChange(m_document->GetProxy(),
        wbCodeRemoveFunction, 
        functionToDelete);
    doc->AddCodeChange(newChange);
}

/// Remove any pending code changes for function deletion
void wbEventHandlerEditor::RemoveFunctionDeletion(const wxString& className, const wxString& functionName)
{
#if 0
    wbProxy* topLevel = NULL;
    if (m_document->GetProxy()->IsIndependent())
        topLevel = m_document->GetProxy();
    else
        topLevel = m_document->GetProxy()->FindPanelAncestorProxy(TRUE);

    if (!topLevel)
        topLevel = m_document->GetProxy();

    wxString className = topLevel->GetPropertyString(wxT("Class"));
#endif

    wbDialogDocument* doc = m_document->GetProxy()->FindTopLevelProxy(false)->GetDocument();

    wxString functionToNotDelete = GetQualifiedFunctionName(className, functionName);

    // See if we have a function deletion for this
    // function; if so, remove it, because we've actually added
    // back the function.
    wxObjectList::compatibility_iterator node = doc->GetCodeChanges().GetFirst();
    while (node)
    {
        wbCodeChange* change = (wbCodeChange*) node->GetData();
        wxObjectList::compatibility_iterator next = node->GetNext();

        // The old way of saying this is a wbCodeChangeName type of change
        if (change->GetType() == wbCodeRemoveFunction)
        {
            wxString oldFunctionName = change->GetExtraInfo();

            if (functionToNotDelete == oldFunctionName)
            {
                delete change;
                doc->GetCodeChanges().DeleteNode(node);
            }
        }
        node = next;
    }
}

void wbEventHandlerEditor::ChangeIdName(const wxString& oldIdName, const wxString& newIdName)
{
    if (!m_document)
        return;

    int changeCount = 0;

    wxArrayString& eventHandlers = m_document->GetEventHandlers();
    size_t i;
    for (i = 0; i < eventHandlers.GetCount(); i++)
    {
        wxString eventHandlerSpec = eventHandlers[i];
        wxString eventName, handlerFunctionName, action, actionArg, className;
        wbParseEventHandler(eventHandlerSpec, eventName, handlerFunctionName, action, actionArg, className);

        wbEventHandlerInfo* info = m_eventHandlers->FindInfo(eventName);
        if (info)
        {
            // Instantiate the template
            wxString oldFunctionName = info->GetFunctionNameTemplate();
            wxString newFunctionName = info->GetFunctionNameTemplate();
            wxString oldIdNameTransformed = wbMakeIdentifierName(oldIdName);
            wxString newIdNameTransformed = wbMakeIdentifierName(newIdName);
            oldFunctionName.Replace(wxT("%IDNAME%"), oldIdNameTransformed);
            newFunctionName.Replace(wxT("%IDNAME%"), newIdNameTransformed);

            // The existing function name is the same as
            // the one that was originally generated -- so this
            // means no user customisation, and we can change the
            // function to match the new Id name.
            if (oldFunctionName == handlerFunctionName)
            {
                eventHandlers[i] = eventName + wxT("|") + newFunctionName;
                eventHandlers[i] += wxT("|") + action;
                eventHandlers[i] += wxT("|") + actionArg;
                eventHandlers[i] += wxT("|") + className;

                AddNameChange(className, oldFunctionName, newFunctionName);
                changeCount ++;
            }
        }
    }
    // Update anyway, to refresh the internal array of names
    // if (changeCount > 0)
        UpdateView();
}

void wbEventHandlerEditor::OnEventHandlerChecklistboxDoubleClick(wxCommandEvent& event)
{
    ViewInEditor();
}

void wbEventHandlerEditor::ViewInEditor()
{
    int sel = m_eventHandlerListBox->GetSelection();
    if (m_document && sel > -1)
    {
        wbDialogDocument* topDoc = m_document->GetTopLevelDialogDocument();
        if (!topDoc)
            return;

        wxString functionName = m_functionNames[(size_t) sel];
        wxString className = m_classNames[(size_t) sel];
        if (!functionName.IsEmpty() && m_eventHandlerListBox->IsChecked(sel))
        {
            wxString functionToFind = GetQualifiedFunctionName(className, functionName);
            if (functionToFind.IsEmpty())
                return;

            functionToFind = wxT(" ") + functionToFind + wxT("(");
            
            //wxMessageBox(functionToFind);
            wbDialogView* view = (wbDialogView*) topDoc->GetView();
            if (!view)
                return;

            wbDialogEditorCodeWindow* codeEditor = view->GetCPPCodeWindow();
            wbCodeEditorCtrl* textCtrl = codeEditor->GetCodeCtrl();
            int lineNumber = -1;
            int i;
            for (i = 0; i < textCtrl->GetNumberOfLines(); i++)
            {
                wxString line = textCtrl->GetLine(i);
                if (line.Find(functionToFind) != wxNOT_FOUND)
                {
                    lineNumber = i;
                    break;
                }
            }
            
            if (lineNumber > -1)
            {
                // Adjust so the comment is visibile
                lineNumber -= 4;
                if (lineNumber < 0)
                    lineNumber = 0;

                view->GetTopLevelNotebook()->SetSelection(2);
                textCtrl->GotoLine(lineNumber);

                // Now adjust so that the line in question
                // is the line at the top of the window.
                int firstVisibleLine = textCtrl->GetFirstVisibleLine();
                if (firstVisibleLine < lineNumber)
                {
                    textCtrl->LineScroll(0, lineNumber - firstVisibleLine);
                }
            }
        }
    }
}

/*!
 * Get bitmap resources
 */

wxBitmap wbEventHandlerEditor::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbEventHandlerEditor bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbEventHandlerEditor bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbEventHandlerEditor::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbEventHandlerEditor icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbEventHandlerEditor icon retrieval
}

/*!
 * wxEVT_COMMAND_CHOICE_SELECTED event handler for ID_EVENT_HANDLER_ACTION
 */

void wbEventHandlerEditor::OnEventHandlerActionSelected( wxCommandEvent& event )
{
    int sel = m_eventHandlerListBox->GetSelection();
    int actionSel = m_actionNameTextCtrl->GetSelection();
    wxString oldAction = m_actionNames[sel];
    if (sel > -1 && actionSel > -1)
    {
        m_actionNames[sel] = wbActionIntToString(actionSel);
    }
    UpdateParameterDropDown();
    TransferDataFromWindow();

    if (GetDocument() && oldAction != m_actionNames[sel])
    {
        Modify();
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_ACTION
 */

void wbEventHandlerEditor::OnEventHandlerActionUpdate( wxUpdateUIEvent& event )
{
    if (m_document != NULL && m_eventHandlerListBox->GetSelection() > -1)
    {
        event.Enable(TRUE);
    }
    else
        event.Enable(FALSE);
}

/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_EVENT_HANDLER_ACTION_PARAMETER
 */

void wbEventHandlerEditor::OnEventHandlerActionParameterSelected( wxCommandEvent& event )
{
    int sel = m_eventHandlerListBox->GetSelection();
    if (sel > -1)
    {
        wxString oldParam = m_actionParameters[sel];
        wxString newParam = m_actionParameterTextCtrl->GetStringSelection();
        m_actionParameters[sel] = newParam;

        TransferDataFromWindow();

        if (GetDocument() && oldParam != m_actionParameters[sel])
        {
            Modify();
        }
    }
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_EVENT_HANDLER_ACTION_PARAMETER
 */

void wbEventHandlerEditor::OnEventHandlerActionParameterUpdated( wxCommandEvent& event )
{
    int sel = m_eventHandlerListBox->GetSelection();
    if (sel > -1)
    {
        wxString oldParam = m_actionParameters[sel];
        wxString newParam = m_actionParameterTextCtrl->GetValue();
        m_actionParameters[sel] = newParam;

        TransferDataFromWindow();

        if (GetDocument() && oldParam != m_actionParameters[sel])
        {
            Modify();
        }
    }
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_ACTION_PARAMETER
 */

void wbEventHandlerEditor::OnEventHandlerActionParameterUpdate( wxUpdateUIEvent& event )
{
    if (m_document != NULL && m_eventHandlerListBox->GetSelection() > -1)
    {
        event.Enable(TRUE);
    }
    else
        event.Enable(FALSE);
}

/// Update the parameter drop-down list according to the current value
/// of the action drop-down
void wbEventHandlerEditor::UpdateParameterDropDown()
{
    wxChoice* actions = (wxChoice*) FindWindow(ID_EVENT_HANDLER_ACTION);
    wxComboBox* parameters = (wxComboBox*) FindWindow(ID_EVENT_HANDLER_ACTION_PARAMETER);
    int sel = actions->GetSelection();

    if (sel > -1)
    {
        parameters->Clear();
        if (sel == wbACTION_SHOW_WINDOW || sel == wbACTION_SHOW_UNIQUE_WINDOW || sel == wbACTION_DESTROY_WINDOW)
        {
            wxArrayString arrStr;
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            size_t i;
            dialogModule->FindAllIdentifiers(arrStr, NULL, true);
            for (i = 0; i < arrStr.GetCount(); i++)
            {
                parameters->Append(arrStr[i]);
            }
        }
    }
}

/// Notify project that something has changed
void wbEventHandlerEditor::Modify()
{
    if (GetDocument())
    {
        GetDocument()->SetModified(true);
        GetDocument()->GetProject()->SetModified(TRUE);
        wbDialogDocument* topDoc = GetDocument()->GetTopLevelDialogDocument();

        // Will also modify referring objects if any (e.g. if this is a menu
        // and other objects refer to it in their "Event sources" property)
        if (topDoc && topDoc->GetProxy())
        {
            topDoc->GetProxy()->Modify();

            wbDialogView* view = (wbDialogView*) topDoc->GetView();
            if (view && view->GetCurrentDocumentWithSeparateFiles())
            {
                view->GetCurrentDocumentWithSeparateFiles()->SetModified(true);
            }
        }
    }
}

/*!
 * wxEVT_IDLE event handler for ID_EVENT_HANDLER_DIALOG
 * This is because on Mac, the comobox doesn't notify us of
 * text updates. Another solution is to use a text control instead.
 */

void wbEventHandlerEditor::OnIdle( wxIdleEvent& event )
{
#ifdef __WXMAC__
    wxChoice* actions = (wxChoice*) FindWindow(ID_EVENT_HANDLER_ACTION);
    if (m_currentSelection > -1 && actions->GetSelection() > 0)
    {
        wxCommandEvent event;
        OnEventHandlerActionParameterUpdated(event);
    }
#endif
    event.Skip();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_CLASS_NAME
 */

#if defined(wbEVENT_EDITOR_CLASS_COMBO_BOX)
void wbEventHandlerEditor::OnEventHandlerClassNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_document != NULL && m_eventHandlerListBox->GetSelection() > -1);
}
#endif

#if defined(wbEVENT_EDITOR_CLASS_COMBO_BOX)
/*!
 * wxEVT_COMMAND_COMBOBOX_SELECTED event handler for ID_EVENT_HANDLER_CLASS_NAME
 */

void wbEventHandlerEditor::OnEventHandlerClassNameSelected( wxCommandEvent& event )
{
    if (m_currentSelection > -1)
    {
        m_classNames[m_currentSelection] = event.GetString();

        TransferDataFromWindow();

        if (GetDocument())
        {
            Modify();
        }
    }
}
#endif


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_EVENT_HANDLER_GOTO
 */

void wbEventHandlerEditor::OnEventHandlerGotoClick( wxCommandEvent& WXUNUSED(event) )
{
    ViewInEditor();
}

/*!
 * wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_GOTO
 */

void wbEventHandlerEditor::OnEventHandlerGotoUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_document != NULL && m_eventHandlerListBox->GetSelection() > -1);
}




/*!
 * wbEventHandlerFunctionNameEditorCtrl type definition
 */

IMPLEMENT_DYNAMIC_CLASS( wbEventHandlerFunctionNameEditorCtrl, wxTextCtrl )


/*!
 * wbEventHandlerFunctionNameEditorCtrl event table definition
 */

BEGIN_EVENT_TABLE( wbEventHandlerFunctionNameEditorCtrl, wxTextCtrl )

////@begin wbEventHandlerFunctionNameEditorCtrl event table entries
    EVT_LEFT_DCLICK( wbEventHandlerFunctionNameEditorCtrl::OnLeftDClick )

////@end wbEventHandlerFunctionNameEditorCtrl event table entries

END_EVENT_TABLE()


/*!
 * wbEventHandlerFunctionNameEditorCtrl constructors
 */

wbEventHandlerFunctionNameEditorCtrl::wbEventHandlerFunctionNameEditorCtrl()
{
    Init();
}

wbEventHandlerFunctionNameEditorCtrl::wbEventHandlerFunctionNameEditorCtrl(wxWindow* parent, wxWindowID id, const wxString& value, const wxPoint& pos, const wxSize& size, long style, const wxValidator& validator)
{
    Init();
    Create(parent, id, value, pos, size, style, validator);
}


/*!
 * wbEventHandlerFunctionNameEditorCtrl creator
 */

bool wbEventHandlerFunctionNameEditorCtrl::Create(wxWindow* parent, wxWindowID id, const wxString& value, const wxPoint& pos, const wxSize& size, long style, const wxValidator& validator)
{
////@begin wbEventHandlerFunctionNameEditorCtrl creation
    wxTextCtrl::Create(parent, id, value, pos, size, style, validator);
    CreateControls();
////@end wbEventHandlerFunctionNameEditorCtrl creation
    return true;
}


/*!
 * wbEventHandlerFunctionNameEditorCtrl destructor
 */

wbEventHandlerFunctionNameEditorCtrl::~wbEventHandlerFunctionNameEditorCtrl()
{
////@begin wbEventHandlerFunctionNameEditorCtrl destruction
////@end wbEventHandlerFunctionNameEditorCtrl destruction
}


/*!
 * Member initialisation
 */

void wbEventHandlerFunctionNameEditorCtrl::Init()
{
////@begin wbEventHandlerFunctionNameEditorCtrl member initialisation
////@end wbEventHandlerFunctionNameEditorCtrl member initialisation
}


/*!
 * Control creation for wbEventHandlerFunctionNameEditorCtrl
 */

void wbEventHandlerFunctionNameEditorCtrl::CreateControls()
{    
////@begin wbEventHandlerFunctionNameEditorCtrl content construction
    this->SetHelpText(_("Double-click to edit the name of the selected event handler."));
    if (wbEventHandlerEditor::ShowToolTips())
        this->SetToolTip(_("Double-click to edit the name of the selected event handler."));
////@end wbEventHandlerFunctionNameEditorCtrl content construction
}




/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for ID_EVENT_HANDLER_EDIT_FUNCTION_NAME
 */

void wbEventHandlerEditor::OnEventHandlerEditFunctionNameClick( wxCommandEvent& WXUNUSED(event) )
{
    EditFunctionName();
}


/*!
 * wxEVT_UPDATE_UI event handler for ID_EVENT_HANDLER_EDIT_FUNCTION_NAME
 */

void wbEventHandlerEditor::OnEventHandlerEditFunctionNameUpdate( wxUpdateUIEvent& event )
{
    event.Enable(m_document != NULL && m_eventHandlerListBox->GetSelection() > -1);
}

/// Edit the current function name
bool wbEventHandlerEditor::EditFunctionName()
{
    if (m_eventHandlerListBox->GetSelection() != -1)
    {
        wxString str = m_functionNameTextCtrl->GetValue();
        wxString str2 = wxGetTextFromUser(_("Function name:"), _("Change Function Name"), str, wxGetTopLevelParent(this));
        if (str2.IsEmpty() || str == str2)
            return true;
        else
        {
            // Should trigger name addition
            m_functionNameTextCtrl->SetValue(str2);
        }
    }

    return true;
}


/*!
 * wxEVT_LEFT_DCLICK event handler for ID_EVENT_HANDLER_FUNCTION_NAME
 */

void wbEventHandlerFunctionNameEditorCtrl::OnLeftDClick( wxMouseEvent& event )
{
    wbEventHandlerEditor* p = wxDynamicCast(GetParent(), wbEventHandlerEditor);
    if (p)
    {
        p->EditFunctionName();
    }
}

