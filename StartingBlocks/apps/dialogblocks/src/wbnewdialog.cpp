/////////////////////////////////////////////////////////////////////////////
// Name:        wbnewdialog.cpp
// Purpose:     
// Author:      
// Modified by: 
// Created:     
// RCS-ID:      $Id: wbnewdialog.cpp,v 1.17 2007/12/21 08:40:43 anthemion Exp $
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/statline.h>
#include <wx/valgen.h>
#include <wx/cshelp.h>

#include "wbnewdialog.h"
#include "wbmodule.h"
#include "dialogblocks.h"
#include "wbutils.h"

////@begin XPM images
////@end XPM images

/*!
 * wbNewDialog type definition
 */

IMPLEMENT_CLASS( wbNewDialog, wxDialog )

/*!
 * wbNewDialog event table definition
 */

BEGIN_EVENT_TABLE( wbNewDialog, wxDialog )

////@begin wbNewDialog event table entries
    EVT_TEXT( ID_NEW_DIALOG_TITLE, wbNewDialog::OnNewDialogTitleUpdated )

    EVT_TEXT( ID_NEW_DIALOG_CLASS_NAME, wbNewDialog::OnNewDialogClassNameUpdated )

#if defined(__WXMSW__) || defined(__WXGTK__)
    EVT_BUTTON( wxID_OK, wbNewDialog::OnOkClick )
#endif

#if defined(__WXMSW__) || defined(__WXGTK__)
    EVT_BUTTON( wxID_HELP, wbNewDialog::OnHelp )
#endif

#if defined(__WXMAC__)
    EVT_BUTTON( wxID_HELP, wbNewDialog::OnHelp )
#endif

#if defined(__WXMAC__)
    EVT_BUTTON( wxID_OK, wbNewDialog::OnOkClick )
#endif

////@end wbNewDialog event table entries

END_EVENT_TABLE()

/*!
 * wbNewDialog constructor
 */

wbNewDialog::wbNewDialog( const wxString& appKind, int windowType, wbWorkingModeType workingMode, wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, long style )
{
    m_workingMode = workingMode;
    m_windowType = windowType;
    m_appKind = appKind;

    if (windowType == wbID_DOC_NEW_DIALOG)
        m_baseClass = wxT("wxDialog");
    else if (windowType == wbID_DOC_NEW_PANEL)
        m_baseClass = wxT("wxPanel");
    else if (windowType == wbID_NEW_WIZARD)
        m_baseClass = wxT("wxWizard");
    else if (windowType == wbID_NEW_FRAME)
        m_baseClass = wxT("wxFrame");
    else if (windowType == wbID_NEW_IPHONE_FRAME)
        m_baseClass = wxT("wxIPFrame");
    else if (windowType == wbID_NEW_PROPERTYSHEETDIALOG)
        m_baseClass = wxT("wxPropertySheetDialog");
    else if (m_windowType == wbID_NEW_TOP_LEVEL_CLASS)
        m_baseClass = wxT("wxPanel");

    SetExtraStyle(GetExtraStyle()|wxWS_EX_BLOCK_EVENTS|wxDIALOG_EX_CONTEXTHELP);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();

    if (windowType == wbID_NEW_WIZARD ||
        windowType == wbID_NEW_STANDALONE_MENU ||
        windowType == wbID_NEW_PROPERTYSHEETDIALOG)
    {
        FindWindow(ID_NEW_DIALOG_BASE_CLASS)->Show(FALSE);
        FindWindow(wbID_BASE_CLASS_STATIC)->Show(FALSE);
    }

    if (workingMode == wbWORKING_MODE_XRC)
    {
        m_topSizer->Show(m_cppSizer, false);
    }
    else if (workingMode == wbWORKING_MODE_CPP)
    {
        m_topSizer->Show(m_xrcSizer, false);
    }

    GetSizer()->Fit(this);
    GetSizer()->SetSizeHints(this);
    Centre();
}

/*!
 * Control creation for wbNewDialog
 */

void wbNewDialog::CreateControls()
{    
    UIUtilities::SetStandardWindowVariant(this);

////@begin wbNewDialog content construction
    wbNewDialog* itemDialog1 = this;

    wxBoxSizer* itemBoxSizer2 = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizer2);

    m_topSizer = new wxBoxSizer(wxVERTICAL);
    itemBoxSizer2->Add(m_topSizer, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText4 = new wxStaticText( itemDialog1, wxID_STATIC, _("Please fill in some basic information about your new window."), wxDefaultPosition, wxDefaultSize, 0 );
    m_topSizer->Add(itemStaticText4, 0, wxALIGN_LEFT|wxALL, 5);

    m_topSizer->Add(0, 0, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticLine* itemStaticLine6 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_topSizer->Add(itemStaticLine6, 0, wxGROW|wxALL, 5);

    m_topSizer->Add(0, 0, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5);

    wxStaticText* itemStaticText8 = new wxStaticText( itemDialog1, wxID_STATIC, _("&Window title:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_topSizer->Add(itemStaticText8, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_windowTitleCtrl = new wxTextCtrl( itemDialog1, ID_NEW_DIALOG_TITLE, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    m_windowTitleCtrl->SetHelpText(_("The title for the new window."));
    if (wbNewDialog::ShowToolTips())
        m_windowTitleCtrl->SetToolTip(_("The title for the new window."));
    m_topSizer->Add(m_windowTitleCtrl, 0, wxGROW|wxALL, 5);

    m_cppSizer = new wxBoxSizer(wxVERTICAL);
    m_topSizer->Add(m_cppSizer, 0, wxGROW, 5);

    wxStaticText* itemStaticText11 = new wxStaticText( itemDialog1, wxID_STATIC, _("C++ class &name:"), wxDefaultPosition, wxDefaultSize, 0 );
    m_cppSizer->Add(itemStaticText11, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_classNameCtrl = new wxTextCtrl( itemDialog1, ID_NEW_DIALOG_CLASS_NAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    m_classNameCtrl->SetHelpText(_("The C++ class name for the new window."));
    if (wbNewDialog::ShowToolTips())
        m_classNameCtrl->SetToolTip(_("The C++ class name for the new window."));
    m_cppSizer->Add(m_classNameCtrl, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText13 = new wxStaticText( itemDialog1, wxID_STATIC, _("C++ code &filename (for example, mywindow.cpp):"), wxDefaultPosition, wxDefaultSize, 0 );
    m_cppSizer->Add(itemStaticText13, 0, wxGROW|wxLEFT|wxRIGHT|wxTOP, 5);

    m_implementationFilenameCtrl = new wxTextCtrl( itemDialog1, ID_NEW_DIALOG_CLASS_FILENAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    m_implementationFilenameCtrl->SetHelpText(_("The implementation filename. You can leave this blank if you just want to copy and paste from the code editor."));
    if (wbNewDialog::ShowToolTips())
        m_implementationFilenameCtrl->SetToolTip(_("The implementation filename. You can leave this blank if you just want to copy and paste from the code editor."));
    m_cppSizer->Add(m_implementationFilenameCtrl, 0, wxGROW|wxALL, 5);

    wxStaticText* itemStaticText15 = new wxStaticText( itemDialog1, wxID_STATIC, _("C++ &header filename (for example, mywindow.h):"), wxDefaultPosition, wxDefaultSize, 0 );
    m_cppSizer->Add(itemStaticText15, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_headerFilenameCtrl = new wxTextCtrl( itemDialog1, ID_NEW_DIALOG_HEADER_FILENAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    m_headerFilenameCtrl->SetHelpText(_("The header filename. You can leave this blank if you just want to copy and paste from the code editor."));
    if (wbNewDialog::ShowToolTips())
        m_headerFilenameCtrl->SetToolTip(_("The header filename. You can leave this blank if you just want to copy and paste from the code editor."));
    m_cppSizer->Add(m_headerFilenameCtrl, 0, wxGROW|wxALL, 5);

    m_xrcSizer = new wxBoxSizer(wxVERTICAL);
    m_topSizer->Add(m_xrcSizer, 0, wxGROW, 5);

    wxStaticText* itemStaticText18 = new wxStaticText( itemDialog1, wxID_STATIC, _("&XRC filename (for example, mywindow.xrc):"), wxDefaultPosition, wxDefaultSize, 0 );
    m_xrcSizer->Add(itemStaticText18, 0, wxALIGN_LEFT|wxLEFT|wxRIGHT|wxTOP, 5);

    m_xrcFilenameCtrl = new wxTextCtrl( itemDialog1, ID_NEW_DIALOG_XRC_FILENAME, _T(""), wxDefaultPosition, wxDefaultSize, 0 );
    m_xrcFilenameCtrl->SetHelpText(_("The XRC filename. You can leave this blank if you are not using XRC or have a global XRC file."));
    if (wbNewDialog::ShowToolTips())
        m_xrcFilenameCtrl->SetToolTip(_("The XRC filename. You can leave this blank if you are not using XRC or have a global XRC file."));
    m_xrcSizer->Add(m_xrcFilenameCtrl, 0, wxGROW|wxALL, 5);

    wxBoxSizer* itemBoxSizer20 = new wxBoxSizer(wxHORIZONTAL);
    m_topSizer->Add(itemBoxSizer20, 0, wxGROW, 5);

    wxStaticText* itemStaticText21 = new wxStaticText( itemDialog1, wbID_BASE_CLASS_STATIC, _("&Base class:"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizer20->Add(itemStaticText21, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer20->Add(80, 0, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxArrayString m_baseClassCtrlStrings;
    m_baseClassCtrlStrings.Add(_("wxDialog"));
    m_baseClassCtrlStrings.Add(_("wxPanel"));
    m_baseClassCtrl = new wxChoice( itemDialog1, ID_NEW_DIALOG_BASE_CLASS, wxDefaultPosition, wxDefaultSize, m_baseClassCtrlStrings, 0 );
    m_baseClassCtrl->SetHelpText(_("The C++ base class from which your class will be derived."));
    if (wbNewDialog::ShowToolTips())
        m_baseClassCtrl->SetToolTip(_("The C++ base class from which your class will be derived."));
    itemBoxSizer20->Add(m_baseClassCtrl, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxStaticLine* itemStaticLine24 = new wxStaticLine( itemDialog1, wxID_STATIC, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
    m_topSizer->Add(itemStaticLine24, 0, wxGROW|wxALL, 5);

#if defined(__WXMSW__) || defined(__WXGTK__)
    wxBoxSizer* itemBoxSizer25 = new wxBoxSizer(wxHORIZONTAL);
    m_topSizer->Add(itemBoxSizer25, 0, wxGROW, 5);

    itemBoxSizer25->Add(0, 0, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton27 = new wxButton( itemDialog1, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton27->SetDefault();
    itemButton27->SetHelpText(_("Click to create the new dialog."));
    if (wbNewDialog::ShowToolTips())
        itemButton27->SetToolTip(_("Click to create the new dialog."));
    itemBoxSizer25->Add(itemButton27, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton28 = new wxButton( itemDialog1, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton28->SetHelpText(_("Click to cancel the new dialog creation."));
    if (wbNewDialog::ShowToolTips())
        itemButton28->SetToolTip(_("Click to cancel the new dialog creation."));
    itemBoxSizer25->Add(itemButton28, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxButton* itemButton29 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton29->SetHelpText(_("Click for more help on creating a new dialog."));
    if (wbNewDialog::ShowToolTips())
        itemButton29->SetToolTip(_("Click for more help on creating a new dialog."));
    itemBoxSizer25->Add(itemButton29, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

#if defined(__WXGTK__)
    wxContextHelpButton* itemContextHelpButton30 = new wxContextHelpButton( itemDialog1, wxID_CONTEXT_HELP, wxDefaultPosition, wxSize(20, -1), wxBU_AUTODRAW );
    itemBoxSizer25->Add(itemContextHelpButton30, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

#endif

#endif

#if defined(__WXMAC__)
    wxBoxSizer* itemBoxSizer31 = new wxBoxSizer(wxHORIZONTAL);
    m_topSizer->Add(itemBoxSizer31, 1, wxGROW, 5);

    wxButton* itemButton32 = new wxButton( itemDialog1, wxID_HELP, _("&Help"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton32->SetHelpText(_("Click for more help on creating a new window."));
    if (wbNewDialog::ShowToolTips())
        itemButton32->SetToolTip(_("Click for more help on creating a new window."));
    itemBoxSizer31->Add(itemButton32, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    itemBoxSizer31->Add(0, 0, 1, wxALIGN_CENTER_VERTICAL|wxALL, 5);

    wxButton* itemButton34 = new wxButton( itemDialog1, wxID_CANCEL, _("&Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton34->SetHelpText(_("Click to cancel the new window creation."));
    if (wbNewDialog::ShowToolTips())
        itemButton34->SetToolTip(_("Click to cancel the new window creation."));
    itemBoxSizer31->Add(itemButton34, 0, wxALIGN_CENTER_VERTICAL|wxRIGHT|wxTOP|wxBOTTOM, 5);

    wxButton* itemButton35 = new wxButton( itemDialog1, wxID_OK, _("&OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemButton35->SetDefault();
    itemButton35->SetHelpText(_("Click to create the new window."));
    if (wbNewDialog::ShowToolTips())
        itemButton35->SetToolTip(_("Click to create the new window."));
    itemBoxSizer31->Add(itemButton35, 0, wxALIGN_CENTER_VERTICAL|wxALL, 5);

#endif

////@end wbNewDialog content construction

#if wbUSE_PALETTE_MODULES
    wbToolkit* proxyCreator = wxGetApp().GetElementDescriptions().FindToolkitModule(m_appKind);
    if (proxyCreator)
    {
        wxArrayString baseClassStrings = proxyCreator->GetBaseClassesForNewElement(& wxGetApp().GetElementDescriptions(), m_windowType);
        wxChoice* baseClasses = (wxChoice*) FindWindow(ID_NEW_DIALOG_BASE_CLASS);
        baseClasses->Clear();
        baseClasses->Append(baseClassStrings);
    }
#else
    if (m_windowType == wbID_NEW_FRAME)
    {
        wxChoice* baseClasses = (wxChoice*) FindWindow(ID_NEW_DIALOG_BASE_CLASS);
        baseClasses->Clear();
        baseClasses->Append(wxT("wxFrame"));
        baseClasses->Append(wxT("wxMDIParentFrame"));
        baseClasses->Append(wxT("wxMDIChildFrame"));
        baseClasses->Append(wxT("wxDocParentFrame"));
        baseClasses->Append(wxT("wxDocChildFrame"));
        baseClasses->Append(wxT("wxDocMDIParentFrame"));
        baseClasses->Append(wxT("wxDocMDIChildFrame"));
#if wbUSE_AUI_SUPPORT
        baseClasses->Append(wxT("wxAuiMDIParentFrame"));
        baseClasses->Append(wxT("wxAuiMDIChildFrame"));
#endif
    }
    else if (m_windowType == wbID_NEW_TOP_LEVEL_CLASS)
    {
        wxList descriptions;
        wxArrayString names;
        wxGetApp().GetElementDescriptions().GetDescriptionsForCategory(wxT("Static"), descriptions, wxEmptyString);
        wxGetApp().GetElementDescriptions().GetDescriptionsForCategory(wxT("Buttons"), descriptions, wxEmptyString);
        wxGetApp().GetElementDescriptions().GetDescriptionsForCategory(wxT("Lists"), descriptions, wxEmptyString);
        wxGetApp().GetElementDescriptions().GetDescriptionsForCategory(wxT("Text"), descriptions, wxEmptyString);
        wxGetApp().GetElementDescriptions().GetDescriptionsForCategory(wxT("Range"), descriptions, wxEmptyString);
        wxGetApp().GetElementDescriptions().GetDescriptionsForCategory(wxT("Pickers"), descriptions, wxEmptyString);
        wxGetApp().GetElementDescriptions().GetDescriptionsForCategory(wxT("Containers"), descriptions, wxEmptyString);
        wxGetApp().GetElementDescriptions().GetDescriptionsForCategory(wxT("Books"), descriptions, wxEmptyString);
        wxGetApp().GetElementDescriptions().GetDescriptionsForCategory(wxT("Advanced"), descriptions, wxEmptyString);

        wxArrayString toRemove;
        toRemove.Add(wxT("wxWizardPage"));

        wbElementDescription* def = wxGetApp().GetElementDescriptions().FindDescription(wxT("wxToolBar"));
        if (def)
            descriptions.Append(def);
        def = wxGetApp().GetElementDescriptions().FindDescription(wxT("wxAuiToolBar"));
        if (def)
            descriptions.Append(def);
        for (wxObjectList::compatibility_iterator node = descriptions.GetFirst(); node; node = node->GetNext())
        {
            wbElementDescription* def = (wbElementDescription*) node->GetData();
            if (toRemove.Index(def->GetName()) == wxNOT_FOUND)
                names.Add(def->GetName());
        }
        names.Add(wxT("wxWindow")); // alternate name to Foreign Control

        names.Sort();

        wxChoice* baseClasses = (wxChoice*) FindWindow(ID_NEW_DIALOG_BASE_CLASS);
        baseClasses->Clear();
        baseClasses->Append(names);
    }
#endif

    wxString message;
    if (m_windowType == wbID_DOC_NEW_DIALOG || m_windowType == wbID_NEW_PROPERTYSHEETDIALOG)
        message = _("Please fill in some basic information about your new dialog.");
    else if (m_windowType == wbID_DOC_NEW_PANEL)
        message = _("Please fill in some basic information about your new panel.");
    else if (m_windowType == wbID_NEW_WIZARD)
        message = _("Please fill in some basic information about your new wizard.");
    else if (m_windowType == wbID_NEW_FRAME || m_windowType == wbID_NEW_IPHONE_FRAME)
        message = _("Please fill in some basic information about your new frame.");
    else if (m_windowType == wbID_NEW_STANDALONE_MENU)
        message = _("Please fill in some basic information about your new menu.");
    else if (m_windowType == wbID_NEW_TOP_LEVEL_CLASS)
        message = _("Please fill in some basic information about your new class.");
    itemStaticText4->SetLabel(message);

    FindWindow(ID_NEW_DIALOG_TITLE)->SetValidator(wxGenericValidator(& m_title));
    FindWindow(ID_NEW_DIALOG_CLASS_NAME)->SetValidator(wxGenericValidator(& m_className));
    FindWindow(ID_NEW_DIALOG_CLASS_FILENAME)->SetValidator(wxGenericValidator(& m_filename));
    FindWindow(ID_NEW_DIALOG_HEADER_FILENAME)->SetValidator(wxGenericValidator(& m_headerFilename));
    FindWindow(ID_NEW_DIALOG_XRC_FILENAME)->SetValidator(wxGenericValidator(& m_xrcFilename));

#if 0
    if (m_windowType == wbID_DOC_NEW_DIALOG ||
        m_windowType == wbID_DOC_NEW_PANEL ||
        m_windowType == wbID_NEW_IPHONE_PANEL ||
        m_windowType == wbID_NEW_FRAME ||
        m_windowType == wbID_NEW_IPHONE_FRAME ||
        m_windowType == wbID_NEW_TOP_LEVEL_CLASS)
#endif
    if (FindWindow(ID_NEW_DIALOG_BASE_CLASS)->IsShown())
    {
        FindWindow(ID_NEW_DIALOG_BASE_CLASS)->SetValidator(wxGenericValidator(& m_baseClass));
    }

    ((wxTextCtrl*)FindWindow(ID_NEW_DIALOG_TITLE))->SetFocus();
    ((wxButton*) FindWindow(wxID_OK))->SetDefault();
}

/*!
 * Event handler for wxID_HELP
 */

void wbNewDialog::OnHelp( wxCommandEvent& event )
{
    wxString helpTopic;
    if (m_windowType == wbID_DOC_NEW_DIALOG || m_windowType == wbID_DOC_NEW_PANEL || m_windowType == wbID_NEW_TOP_LEVEL_CLASS)
        helpTopic = wxTRANSLATE("New dialog dialog");
    else if (m_windowType == wbID_NEW_WIZARD)
        helpTopic = wxTRANSLATE("New wizard dialog");        
    else if (m_windowType == wbID_NEW_FRAME)
        helpTopic = wxTRANSLATE("New frame dialog");
    else if (m_windowType == wbID_NEW_IPHONE_FRAME)
        helpTopic = wxTRANSLATE("New frame dialog");
    else if (m_windowType == wbID_NEW_STANDALONE_MENU)
        helpTopic = wxTRANSLATE("New menu dialog"); // Not needed, I think
        
    wxGetApp().ShowHelp(helpTopic, this);
}

bool wbNewDialog::ShowToolTips()
{
    return wbUseToolTips();
}

// Construct a filename given a class name    
wxString wbNewDialog::GetFilenameForClassName(const wxString& className, const wxString& extension)
{
    if (className.IsEmpty())
        return wxEmptyString;
    wxString fileName(AnthemionFileUtilities::MakeValidFilename(className));

    if (!pmGetProjectManager().GetConfigValueBool(wxT("General/PreserveFilenameCase")))
        fileName.MakeLower();

    fileName << wxT(".") << extension;
    return fileName;
}


/*!
 * Get bitmap resources
 */

wxBitmap wbNewDialog::GetBitmapResource( const wxString& name )
{
    // Bitmap retrieval
////@begin wbNewDialog bitmap retrieval
    wxUnusedVar(name);
    return wxNullBitmap;
////@end wbNewDialog bitmap retrieval
}

/*!
 * Get icon resources
 */

wxIcon wbNewDialog::GetIconResource( const wxString& name )
{
    // Icon retrieval
////@begin wbNewDialog icon retrieval
    wxUnusedVar(name);
    return wxNullIcon;
////@end wbNewDialog icon retrieval
}
/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_NEW_DIALOG_CLASS_NAME
 */

void wbNewDialog::OnNewDialogClassNameUpdated( wxCommandEvent& event )
{
    wxTextCtrl* classNameCtrl = (wxTextCtrl*) FindWindow(ID_NEW_DIALOG_CLASS_NAME);
    wxTextCtrl* cppFilenameCtrl = (wxTextCtrl*) FindWindow(ID_NEW_DIALOG_CLASS_FILENAME);
    wxTextCtrl* hFilenameCtrl = (wxTextCtrl*) FindWindow(ID_NEW_DIALOG_HEADER_FILENAME);
    
    wxString className = classNameCtrl->GetValue();
//    if (className.IsEmpty())
//        return;
    
    wxString cppFilename = cppFilenameCtrl->GetValue();
    wxString hFilename = hFilenameCtrl->GetValue();
    
    wxString cppFilenameNew = GetFilenameForClassName(className, wxT("cpp"));
    wxString hFilenameNew = GetFilenameForClassName(className, wxT("h"));
    
    cppFilenameCtrl->SetValue(cppFilenameNew);
    hFilenameCtrl->SetValue(hFilenameNew);
}

/*!
 * wxEVT_COMMAND_TEXT_UPDATED event handler for ID_NEW_DIALOG_TITLE
 */

void wbNewDialog::OnNewDialogTitleUpdated( wxCommandEvent& event )
{
    wxTextCtrl* titleCtrl = (wxTextCtrl*) FindWindow(ID_NEW_DIALOG_TITLE);
    wxTextCtrl* classNameCtrl = (wxTextCtrl*) FindWindow(ID_NEW_DIALOG_CLASS_NAME);
    
    wxString title = titleCtrl->GetValue();
    wxString className = title;
    className.Replace(wxT(" "), wxT(""));
    classNameCtrl->SetValue(className);

    // Necessary for some Linux systems (Ubuntu 7) where change events get lost after the first character.
    // Direct keystrokes cause the handler to be called, but
    // not calling SetValue, it seems.
    OnNewDialogClassNameUpdated(event);
}


/*!
 * wxEVT_COMMAND_BUTTON_CLICKED event handler for wxID_OK
 */

void wbNewDialog::OnOkClick( wxCommandEvent& event )
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    pmProject* project = pmGetProjectManager().GetSelectedProject();
    if (dialogModule && project)
    {
        wxTextCtrl* cppFilenameCtrl = (wxTextCtrl*) FindWindow(ID_NEW_DIALOG_CLASS_FILENAME);
        wxTextCtrl* hFilenameCtrl = (wxTextCtrl*) FindWindow(ID_NEW_DIALOG_HEADER_FILENAME);
        wxTextCtrl* classNameCtrl = (wxTextCtrl*) FindWindow(ID_NEW_DIALOG_CLASS_NAME);
        if (classNameCtrl->GetValue().IsEmpty())
        {
            wxMessageBox(_("Please enter a class name."), _("New Window Class"), wxICON_EXCLAMATION|wxOK, this);
            return;
        }

        if (!wbIsValidClass(classNameCtrl->GetValue()))
        {
            wxMessageBox(_("Please enter a valid C++ class name."), _("New Window Class"), wxOK|wxICON_EXCLAMATION, this);
            return;
        }

        wxArrayString filenames;
        wxString cppStr = cppFilenameCtrl->GetValue();
        wxString hStr = hFilenameCtrl->GetValue();

        if (!cppStr.IsEmpty())
            filenames.Add(cppStr);
        if (!hStr.IsEmpty())
            filenames.Add(hStr);

        size_t i;
        for (i =0; i < filenames.GetCount(); i++)
        {
            wxString msg;
            if (dialogModule->FilenameWasUsed(project, filenames[i], NULL, msg))
            {
                wxMessageBox(msg, _("New Window Class"), wxICON_EXCLAMATION|wxOK, this);
                return;
            }
        }        
    }
    TransferDataFromWindow();
    EndModal(wxID_OK);
}
