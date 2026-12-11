/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxycreator_standard.cpp
// Purpose:     A class that knows how to create proxies for the standard
//              elements.
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-09
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wbproxy.h"
#include "wbproxyapp.h"
#include "wbproxycontrols.h"
#include "wbproxycontrolsadv.h"
#include "wbproxybooks.h"
#include "wbproxypickers.h"
#include "wbproxywindowsaui.h"
#if wbUSE_FRAME_EDITOR
#include "wbproxyframe.h"
#endif
#if wbUSE_TOOLBAR || wbUSE_STATUSBAR
#include "wbproxytoolbar.h"
#endif
#if wbUSE_AUI_TOOLBAR
#include "wbproxyauitoolbar.h"
#endif

#include "wbmodule.h"
#include "wbdocview.h"

#include "wbtoolkit_standard.h"

/// Buttons

#include "bitmaps/button24x24.xpm"
#include "bitmaps/bitmapbutton24x24.xpm"
#include "bitmaps/togglebutton24x24.xpm"
#include "bitmaps/checkbox24x24.xpm"
#include "bitmaps/radiobutton24x24.xpm"
#include "bitmaps/contexthelpbutton24x24.xpm"
#include "bitmaps/spinbutton24x24.xpm"

/// Static

#include "bitmaps/statictext24x24.xpm"
#include "bitmaps/staticbitmap24x24.xpm"
#include "bitmaps/staticbox24x24.xpm"
#include "bitmaps/staticlinevert24x24.xpm"
#include "bitmaps/staticlinehoriz24x24.xpm"
#include "bitmaps/gauge24x24.xpm"

/// Lists

#include "bitmaps/listbox24x24.xpm"
#include "bitmaps/checklistbox24x24.xpm"
#include "bitmaps/listctrl24x24.xpm"
#include "bitmaps/choice24x24.xpm"
#include "bitmaps/combobox24x24.xpm"
#include "bitmaps/radiobox24x24.xpm"
#include "bitmaps/comboctrl24x24.xpm"
#include "bitmaps/comboctrlbitmap24x24.xpm"
#include "bitmaps/comboctrlowner24x24.xpm"
#include "bitmaps/htmllistbox24x24.xpm"
#include "bitmaps/htmlsimplelistbox24x24.xpm"

/// Text

#include "bitmaps/textctrlsingle24x24.xpm"
#include "bitmaps/textctrlmulti24x24.xpm"
#include "bitmaps/richtextctrl24x24.xpm"
#include "bitmaps/searchctrl24x24.xpm"

/// Ranges

#include "bitmaps/scrollbar24x24.xpm"
#include "bitmaps/spinctrl24x24.xpm"
#include "bitmaps/slider24x24.xpm"

/// Pickers

#include "bitmaps/datepickerctrl24x24.xpm"
#include "bitmaps/fontpickerctrl24x24.xpm"
#include "bitmaps/colourpickerctrl24x24.xpm"
#include "bitmaps/filepickerctrl24x24.xpm"
#include "bitmaps/dirpickerctrl24x24.xpm"

/// Advanced

#include "bitmaps/treectrl24x24.xpm"
#include "bitmaps/dirctrl24x24.xpm"
#include "bitmaps/calendarctrl24x24.xpm"
#include "bitmaps/grid24x24.xpm"
#include "bitmaps/glcanvas24x24.xpm"
#include "bitmaps/htmlwindow24x24.xpm"
#include "bitmaps/hyperlink24x24.xpm"
#if wbUSE_MEDIACTRL
#include "bitmaps/mediactrl24x24.xpm"
#endif
#include "bitmaps/animationctrl24x24.xpm"

/// Custom

#include "bitmaps/foreignwindow24x24.xpm"

/// Containers

#include "bitmaps/panel24x24.xpm"
#include "bitmaps/scrolledwindow24x24.xpm"
#include "bitmaps/splitterwindow24x24.xpm"
#include "bitmaps/sashwindow24x24.xpm"
#include "bitmaps/sashlayoutwindow24x24.xpm"
#include "bitmaps/collapsiblepane24x24.xpm"
#include "bitmaps/wizardpage24x24.xpm"

/// Books

#include "bitmaps/notebook24x24.xpm"
#include "bitmaps/listbook24x24.xpm"
#include "bitmaps/choicebook24x24.xpm"
#include "bitmaps/treebook24x24.xpm"
#include "bitmaps/toolbook24x24.xpm"
#include "bitmaps/auinotebook24x24.xpm"

/// Managed windows

#include "bitmaps/dialog24x24.xpm"
#include "bitmaps/frame24x24.xpm"
#include "bitmaps/propertysheetdialog24x24.xpm"
#include "bitmaps/wizard24x24.xpm"

/// Bars

#include "bitmaps/toolbar24x24.xpm"
#include "bitmaps/auitoolbar24x24.xpm"
#include "bitmaps/toolbarbutton24x24.xpm"
#include "bitmaps/toolbarseparator24x24.xpm"
#include "bitmaps/menubar24x24.xpm"
#include "bitmaps/menuitem24x24.xpm"
#include "bitmaps/menu24x24.xpm"
#include "bitmaps/menuseparator24x24.xpm"
#include "bitmaps/statusbar24x24.xpm"

/// Sizers

#include "bitmaps/sizerhoriz24x24.xpm"
#include "bitmaps/sizervertical24x24.xpm"
#include "bitmaps/staticboxsizerhoriz24x24.xpm"
#include "bitmaps/staticboxsizervert24x24.xpm"
#include "bitmaps/gridsizer24x24.xpm"
#include "bitmaps/flexgridsizer24x24.xpm"
#include "bitmaps/gridbagsizer24x24.xpm"
#include "bitmaps/stdbuttonsizer24x24.xpm"
#include "bitmaps/spacer24x24.xpm"

/// Tasks
#if wbUSE_TASKS
#include "bitmaps/task_data_exchange24x24.xpm"
#include "bitmaps/task_analyze24x24.xpm"
#include "bitmaps/task_setupwizard24x24.xpm"
#include "bitmaps/task_add_function24x24.xpm"
#endif

wbStandardToolkit::wbStandardToolkit()
{
    SetAppKind(wbStandardAppKind);
    SetDisplayName(_("Desktop Application"));
    SetDescription(_("Provides tools for desktop applications."));
    SetDefaultWindowSize(wxSize(400, 300));
}

// Implement to provide the id of the app class to create for this toolkit/app kind.
int wbStandardToolkit::GetAppId()
{
    return wbID_NEW_APP;
}

// Called to create a proxy given an identifier. Return the proxy in newProxy,
// and return false only if not processed.
bool wbStandardToolkit::CreateProxy(wbElementDescriptions* descriptions, int id, wbDialogDocument* doc, wbProxy** newProxy)
{
    * newProxy = NULL;

    wbProxyTakeEditorValues takeValues;

    wbProxy* parent = NULL;
    if (doc)
        parent = doc->GetProxy();

    wbProxy* proxy = NULL;
    switch (id)
    {
    case wbID_NEW_BUTTON:
        {
            proxy = new wbButtonProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_BITMAP_BUTTON:
        {
            proxy = new wbBitmapButtonProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_COMBOBOX:
        {
            proxy = new wbComboBoxProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#if wbUSE_COMBOCTRL
    case wbID_NEW_COMBOCTRL:
        {
            proxy = new wbComboCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_OWNERDRAWNCOMBOBOX:
        {
            proxy = new wbOwnerDrawnComboBoxProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_BITMAPCOMBOBOX:
        {
            proxy = new wbBitmapComboBoxProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
    case wbID_NEW_CHOICE:
        {
            proxy = new wbChoiceProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_LISTBOX:
        {
            proxy = new wbListBoxProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_LISTCTRL:
        {
            proxy = new wbListCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_TREECTRL:
        {
            proxy = new wbTreeCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SPINBUTTON:
        {
            proxy = new wbSpinButtonProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SPINCTRL:
        {
            proxy = new wbSpinCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_NOTEBOOK:
        {
            proxy = new wbNotebookProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#if wbUSE_AUI_SUPPORT
    case wbID_NEW_AUINOTEBOOK:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_AUINOTEBOOK))
                return false;

            proxy = new wbAuiNotebookProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
    case wbID_NEW_LISTBOOK:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_LISTBOOK))
                return false;

            proxy = new wbListbookProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_CHOICEBOOK:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_CHOICEBOOK))
                return false;

            proxy = new wbChoicebookProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#if wbUSE_TREEBOOK
    case wbID_NEW_TREEBOOK:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_TREEBOOK))
                return false;

            proxy = new wbTreebookProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
#if wbUSE_TOOLBOOK
    case wbID_NEW_TOOLBOOK:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_TOOLBOOK))
                return false;

            proxy = new wbToolbookProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
    case wbID_NEW_TEXTCTRL_SINGLE:
        {
            proxy = new wbTextCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;

            proxy->SetPropertyBool(_T("wxTE_MULTILINE"), false);
            break;
        }
    case wbID_NEW_TEXTCTRL_MULTIPLE:
        {
            proxy = new wbTextCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;

            proxy->SetPropertyBool(_T("wxTE_MULTILINE"), true);
            break;
        }
#if wbUSE_RICHTEXTCTRL
    case wbID_NEW_RICHTEXTCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_RICHTEXTCTRL))
                return false;
            proxy = new wbRichTextCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
#if wbUSE_ANIMATIONCTRL
    case wbID_NEW_ANIMATIONCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_ANIMATIONCTRL))
                return false;
            proxy = new wbAnimationCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
    case wbID_NEW_STATIC_TEXT:
        {
#if wbUSE_AUI_TOOLBAR
            if (parent && (parent->IsKindOf(CLASSINFO(wbAuiToolBarProxy)) || (parent && parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbAuiToolBarProxy)))))
            {
                proxy = new wbAuiToolBarLabelProxy;
            }
            else
#endif
            {
                proxy = new wbStaticTextProxy;
            }
            if (!InitProxy(proxy, parent))
                return false;

            break;
        }
    case wbID_NEW_STATIC_BITMAP:
        {
            proxy = new wbStaticBitmapProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_STATIC_BOX:
        {
            proxy = new wbStaticBoxProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_STATIC_LINE_HORIZ:
        {
            proxy = new wbStaticLineProxy;
            if (!InitProxy(proxy, parent))
                return false;

            proxy->SetPropertyBool(_T("wxLI_HORIZONTAL"), true);
            proxy->SetPropertyBool(_T("wxLI_VERTICAL"), false);
            
            if (parent->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(_T("AlignH"), _T("Expand"));
            else
                proxy->SetPropertyString(_T("AlignV"), _T("Expand"));
            break;
        }
    case wbID_NEW_STATIC_LINE_VERT:
        {
            proxy = new wbStaticLineProxy;
            if (!InitProxy(proxy, parent))
                return false;

            proxy->SetPropertyBool(_T("wxLI_HORIZONTAL"), false);
            proxy->SetPropertyBool(_T("wxLI_VERTICAL"), true);
            
            if (parent->AllowChildOrientation(wxHORIZONTAL))
                proxy->SetPropertyString(_T("AlignV"), _T("Expand"));
            else
                proxy->SetPropertyString(_T("AlignH"), _T("Expand"));
            break;
        }
    case wbID_NEW_RADIOBUTTON:
        {
            proxy = new wbRadioButtonProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_RADIOBOX:
        {
            proxy = new wbRadioBoxProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_CHECKBOX:
        {
            proxy = new wbCheckBoxProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_GAUGE:
        {
            proxy = new wbGaugeProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SLIDER:
        {
            proxy = new wbSliderProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_PANEL:
        {
            proxy = new wbPanelProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#if wbUSE_COLLAPSIBLEPANE
    case wbID_NEW_COLLAPSIBLEPANE:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_COLLAPSIBLEPANE))
                return false;

            proxy = new wbCollapsiblePaneProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
    case wbID_NEW_GRID:
        {
            proxy = new wbGridProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SCROLLED_WINDOW:
        {
            proxy = new wbScrolledWindowProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SPLITTER_WINDOW:
        {
            proxy = new wbSplitterWindowProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SPACER:
        {
#if wbUSE_AUI_TOOLBAR
            if ((parent && parent->IsKindOf(CLASSINFO(wbAuiToolBarProxy))) || (parent && parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbAuiToolBarProxy))))
            {
                proxy = new wbAuiToolBarSpacerProxy;
            }
            else
#endif
            {
                proxy = new wbSpacerProxy;
            }
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_FOREIGN:
        {
            proxy = new wbForeignCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_CHECKLISTBOX:
        {
            proxy = new wbCheckListBoxProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_CONTEXT_HELP_BUTTON:
        {
            proxy = new wbContextHelpButtonProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_HTML_WINDOW:
        {
            proxy = new wbHtmlWindowProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#if wbUSE_SIMPLEHTMLLISTBOX
    case wbID_NEW_HTMLLISTBOX:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_HTMLLISTBOX))
                return false;

            proxy = new wbHtmlListBoxProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SIMPLEHTMLLISTBOX:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_HTMLLISTBOX))
                return false;

            proxy = new wbSimpleHtmlListBoxProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
    case wbID_NEW_SCROLLBAR:
        {
            proxy = new wbScrollBarProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_DIRCTRL:
        {
            proxy = new wbDirCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_CALENDARCTRL:
        {
            proxy = new wbCalendarCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_DOC_NEW_DIALOG:
        {
            wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
            dialogModule->NewDialog(wbID_DOC_NEW_DIALOG);
            return false;
            break;
        }
    case wbID_NEW_WIZARD:
        {
            wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
            dialogModule->NewDialog(wbID_NEW_WIZARD);
            return false;
            break;
        }
    case wbID_NEW_PROPERTYSHEETDIALOG:
        {
            wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
            dialogModule->NewDialog(wbID_NEW_PROPERTYSHEETDIALOG);
            return true;
            break;
        }
    case wbID_NEW_FRAME:
        {
            wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
            dialogModule->NewDialog(wbID_NEW_FRAME);
            return true;
            break;
        }
    case wbID_NEW_TOP_LEVEL_CLASS:
        {
            wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
            dialogModule->NewDialog(wbID_NEW_TOP_LEVEL_CLASS);
            return true;
            break;
        }
    case wbID_NEW_WIZARD_PAGE:
        {
            wbWizardProxy* docWizard = wxDynamicCast(parent, wbWizardProxy);
            wbWizardProxy* docParentWizard = parent ? wxDynamicCast(parent->GetParent(), wbWizardProxy) : (wbWizardProxy*) NULL;
            
            if (docWizard || docParentWizard)
            {
                if (!wxGetApp().GetShareware().IsRegistered() ||
                    (wxGetApp().GetShareware().GetRegistrationLevel() == wbREGISTRATION_PERSONAL))
                {
                    wbWizardProxy* wizardProxy = docWizard ? docWizard : docParentWizard;
                    
                    if (wizardProxy->GetChildren().GetCount() >= wbRESTRICTION_MAX_WIZARD_PAGES)
                    {
                        wxString msg;
                        msg.Printf(_("Sorry, you need to register to add more than %d pages to a wizard."), wbRESTRICTION_MAX_WIZARD_PAGES);
                        wxMessageBox(msg, _("Please register"), wxOK|wxICON_INFORMATION, wxTheApp->GetTopWindow());
                        return false;
                    }
                }
            }
            proxy = new wbWizardPageProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_TOGGLEBUTTON:
        {
            proxy = new wbToggleButtonProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_STANDALONE_MENU:
        {
            proxy = new wbStandaloneMenuProxy;
            if (!InitProxy(proxy, parent))
                return false;
            // TODO
            break;
        }
    case wbID_NEW_STANDALONE_MENUBAR:
        {
            proxy = new wbStandaloneMenuBarProxy;
            if (!InitProxy(proxy, parent))
                return false;
            // TODO
            break;
        }
    case wbID_NEW_APP:
        {
            proxy = new wbAppProxy;
            if (!InitProxy(proxy, parent))
                return false;
            // TODO
            break;
        }
    case wbID_NEW_SASH_WINDOW:
        {
            proxy = new wbSashWindowProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_DATEPICKERCTRL:
        {
            proxy = new wbDatePickerCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#if wbUSE_COLOURPICKER
    case wbID_NEW_COLOURPICKERCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_PICKERS))
                return false;
            
            proxy = new wbColourPickerCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
#if wbUSE_FONTPICKER
    case wbID_NEW_FONTPICKERCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_PICKERS))
                return false;
            
            proxy = new wbFontPickerCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
#if wbUSE_FILEPICKER
    case wbID_NEW_FILEPICKERCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_PICKERS))
                return false;
            
            proxy = new wbFilePickerCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
#if wbUSE_DIRPICKER
    case wbID_NEW_DIRPICKERCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_PICKERS))
                return false;
            
            proxy = new wbDirPickerCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
#if wbUSE_MEDIACTRL
    case wbID_NEW_MEDIACTRL:
        {
            proxy = new wbMediaCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
    case wbID_NEW_STDDIALOGBUTTONSIZER:
        {
            proxy = new wbStdDialogButtonSizerProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SASH_LAYOUT_WINDOW:
        {
            proxy = new wbSashLayoutWindowProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_GLCANVAS:
        {
            proxy = new wbGLCanvasProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SIZER_BOX_HORIZ:
        {
            proxy = new wbBoxSizerProxy;
            if (!InitProxy(proxy, parent))
                return false;
            proxy->GetProperties().SetProperty(_T("Orientation"), wxString(_T("Horizontal")));
            break;
        }
    case wbID_NEW_SIZER_BOX_VERT:
        {
            proxy = new wbBoxSizerProxy;
            if (!InitProxy(proxy, parent))
                return false;
            proxy->GetProperties().SetProperty(_T("Orientation"), wxString(_T("Vertical")));
            break;
        }
    case wbID_NEW_SIZER_STATICBOX_HORIZ:
        {
            proxy = new wbStaticBoxSizerProxy;
            if (!InitProxy(proxy, parent))
                return false;
            proxy->GetProperties().SetProperty(_T("Orientation"), wxString(_T("Horizontal")));
            break;
        }
    case wbID_NEW_SIZER_STATICBOX_VERT:
        {
            proxy = new wbStaticBoxSizerProxy;
            if (!InitProxy(proxy, parent))
                return false;
            proxy->GetProperties().SetProperty(_T("Orientation"), wxString(_T("Vertical")));
            break;
        }
    case wbID_NEW_SIZER_GRID:
        {
            proxy = new wbGridSizerProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SIZER_FLEX:
        {
            proxy = new wbFlexGridSizerProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SIZER_NOTEBOOK:
        {
            proxy = new wbNotebookProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SIZER_GRID_BAG:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_GRIDBAGSIZER))
                return false;

            proxy = new wbGridBagSizerProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#if wbUSE_AUI_TOOLBAR
    case wbID_NEW_AUI_TOOLBAR:
        {
            proxy = new wbAuiToolBarProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
    case wbID_NEW_TOOLBAR:
        {
            proxy = new wbToolBarProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_MENUBAR:
        {
            proxy = new wbMenuBarProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_STATUSBAR:
        {
            proxy = new wbStatusBarProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
        
    case wbID_NEW_TOOL_BUTTON:
        {
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
#if wbUSE_AUI_TOOLBAR
                if (parent->IsKindOf(CLASSINFO(wbAuiToolBarProxy)) || (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbAuiToolBarProxy))))
                {
                    proxy = new wbAuiToolBarButtonProxy;
                }
                else
#endif
                {
                    proxy = new wbToolBarButtonProxy;
                }
                if (!InitProxy(proxy, parent))
                    return false;
            }
            break;
        }
    case wbID_NEW_TOOL_SEPARATOR:
        {
            wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
            wbDialogDocument* doc = dialogModule->FindSuitableParentDocument();
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
#if wbUSE_AUI_TOOLBAR
                if (parent->IsKindOf(CLASSINFO(wbAuiToolBarProxy)) || (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbAuiToolBarProxy))))
                {
                    proxy = new wbAuiToolBarSeparatorProxy;
                }
                else
#endif
                {
                    proxy = new wbToolBarSeparatorProxy;
                }
                if (!InitProxy(proxy, parent))
                return false;
            }
            break;
        }
    case wbID_NEW_TOOL_CHOICE:
        {
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
                proxy = new wbChoiceProxy;
                if (!InitProxy(proxy, parent))
                return false;
            }
            break;
        }
    case wbID_NEW_TOOL_COMBOBOX:
        {
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
                proxy = new wbComboBoxProxy;
                if (!InitProxy(proxy, parent))
                return false;
            }
            break;
        }
    case wbID_NEW_TOOL_TEXTCTRL:
        {
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
                proxy = new wbTextCtrlProxy;
                if (!InitProxy(proxy, parent))
                return false;
             }
            break;
        }
    case wbID_NEW_TOOL_SPINCTRL:
        {
            if (doc && parent &&
                (parent->IsKindOf(CLASSINFO(wbToolBarProxy)) ||
                (parent->GetParent() && parent->GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))))
            {
                proxy = new wbSpinCtrlProxy;
                if (!InitProxy(proxy, parent))
                return false;
            }
            break;
        }
        
    case wbID_NEW_MENU:
        {
            if (parent && (parent->IsKindOf(CLASSINFO(wbMenuItemProxy)) || parent->IsKindOf(CLASSINFO(wbMenuProxy))))
                proxy = new wbSubmenuProxy;
            else
                proxy = new wbMenuProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_MENU_ITEM:
        {
            proxy = new wbMenuItemProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SUBMENU:
        {
            proxy = new wbSubmenuProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_MENU_SEPARATOR:
        {
            proxy = new wbMenuSeparatorProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#if wbUSE_HYPERLINKCTRL
    case wbID_NEW_HYPERLINKCTRL:
        {
            if (!wxGetApp().GetShareware().IsFeatureAvailableNotify(wbFEATURE_HYPERLINKCTRL))
                return false;

            proxy = new wbHyperlinkCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
#if wbUSE_VLISTBOX
    case wbID_NEW_VLISTBOX:
        {
            proxy = new wbVListBoxProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
#if wbUSE_VSCROLLEDWINDOW
    case wbID_NEW_VSCROLLEDWINDOW:
        {
            proxy = new wbVScrolledWindowProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
#if wbUSE_STYLEDTEXTCTRL
    case wbID_NEW_STYLEDTEXTCTRL:
        {
            proxy = new wbStyledTextCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
#if wbUSE_HTMLHELPWINDOW
    case wbID_NEW_HTMLHELPWINDOW:
        {
            proxy = new wbHtmlHelpWindowProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
#endif
    case wbID_NEW_SEARCHCTRL:
        {
            proxy = new wbSearchCtrlProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    default:
            {
                break;
            }
    }

    // Try custom controls
    if (!proxy)
    {
        int idx = id - wbID_NEW_CUSTOM_CONTROL_START;
        wxArrayString names;
        wxGetApp().GetCustomControlDefinitions().GetNames(names);
        
        if (idx >= 0 && ((size_t) idx < names.GetCount()))
        {
            wxString name = names[(size_t) idx];

            wbCustomControlDefinition* def = wxGetApp().GetCustomControlDefinitions().FindDefinition(name);
            if (def)
            {
                if (def->m_isBook)
                {
                    wbCustomBookProxy* p = new wbCustomBookProxy;
                    p->InitializeFromDefinition(name);
                    
                    proxy = p;
                }
                else
                {
                    wbCustomCtrlProxy* p = new wbCustomCtrlProxy;
                    p->InitializeFromDefinition(name);
                    
                    proxy = p;
                }                
                
                /// Calls proxy->Create()
                if (!InitProxy(proxy, parent))
                    return false;
            }
        }
    }
    if (proxy)
    {
        *newProxy = proxy;
        return true;
    }
    else
        return false;
}

// Implement to add elements to the descriptions object.
bool wbStandardToolkit::AddElements(wbElementDescriptions* elements)
{
    elements->AddElement(wxT("Sizers"), wxT("wxBoxSizer (horizontal)"),   wbID_NEW_SIZER_BOX_HORIZ).
        SetDescription(_("A box for laying out elements horizontally.")).
        SetAccelerator(wxT("Ctrl+Alt+H")).
        SetBitmap(wxBitmap(sizerhoriz24x24_xpm));

    elements->AddElement(wxT("Sizers"), wxT("wxBoxSizer (vertical)"),     wbID_NEW_SIZER_BOX_VERT).
        SetDescription(_("A box for laying out elements vertically.")).
        SetAccelerator(wxT("Ctrl+Alt+V")).
        SetBitmap(wxBitmap(sizervertical24x24_xpm));

    elements->AddElement(wxT("Sizers"), wxT("wxStaticBoxSizer (horizontal)"), wbID_NEW_SIZER_STATICBOX_HORIZ).
        SetDescription(_("A box for laying out elements horizontally, grouped with a box and an optional label.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(staticboxsizerhoriz24x24_xpm));

    elements->AddElement(wxT("Sizers"), wxT("wxStaticBoxSizer (vertical)"), wbID_NEW_SIZER_STATICBOX_VERT).
        SetDescription(_("A box for laying out elements vertically, grouped with a box and an optional label.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(staticboxsizervert24x24_xpm));

    elements->AddElement(wxT("Sizers"), wxT("wxGridSizer"),               wbID_NEW_SIZER_GRID).
        SetDescription(_("A sizer that lays out its children in a two-dimensional table with all table fields having the same size. \
That is, the width of each field is the width of the widest child, and the height of each field is the height of the tallest child.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(gridsizer24x24_xpm));

    elements->AddElement(wxT("Sizers"), wxT("wxFlexGridSizer"),           wbID_NEW_SIZER_FLEX).
        SetDescription(_("A sizer that lays out its children in a two-dimensional table with all table fields in one row having \
the same height and all fields in one column having the same width, but unlike wxGridSizer, all rows or all columns are not necessarily the same height \
or width.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(flexgridsizer24x24_xpm));

    elements->AddElement(wxT("Sizers"), wxT("wxGridBagSizer"),            wbID_NEW_SIZER_GRID_BAG).
        SetDescription(_("A sizer that can lay out items in a virtual grid like a wxFlexGridSizer, but supports explicit positioning of elements, \
and elements can optionally span more than one row and/or column.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(gridbagsizer24x24_xpm));

    elements->AddElement(wxT("Sizers"), wxT("wxStdDialogButtonSizer"),    wbID_NEW_STDDIALOGBUTTONSIZER).
        SetDescription(_("Creates button layouts that conform to the standard button spacing and ordering defined by the platform or toolkit's user \
interface guidelines (if such things exist). By using this class, you can ensure that all your standard dialogs look correct on all major platforms. \
Currently it conforms to the Windows, GTK+ and Mac OS X human interface guidelines.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(stdbuttonsizer24x24_xpm));

    elements->AddElement(wxT("Sizers"), wxT("Spacer"),                    wbID_NEW_SPACER).
        SetDescription(_("A spacer can be added to a sizer to define space between other items. If you set a proportion (stretch value), you can align elements. \
For example, if you add a stretchable spacer and a button in a horizontal box sizer, the spacer will cause the button to be right-aligned.")).
        SetDocTopic(wxT("Sizer overview")).
        SetAccelerator(wxT("Ctrl+Alt+Space")).
        SetBitmap(wxBitmap(spacer24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Static"), wxT("wxStaticText"),              wbID_NEW_STATIC_TEXT).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays one or more lines of read-only text.")).
        SetAccelerator(wxT("Ctrl+Alt+A")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Label%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(statictext24x24_xpm));
    
    elements->AddElement(wbStandardAppKind, wxT("Static"), wxT("wxStaticBitmap"),            wbID_NEW_STATIC_BITMAP).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays a small bitmap.")).
        SetAccelerator(wxT("Ctrl+Alt+Q")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Bitmap%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(staticbitmap24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Static"), wxT("wxStaticBox"),               wbID_NEW_STATIC_BOX).
        SetCustomCtrlBase(true).
        SetDescription(_("Draws a rectangle around other controls to denote a logical grouping, with an optional label. \
Normally, you should use a wxStaticBoxSizer instead of this control directly. Note also that the controls in a wxStaticBox should \
be created as siblings of it, not children.")).
        SetAccelerator(wxT("Ctrl+Alt+K")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Label%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(staticbox24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Static"), wxT("wxStaticLine (horizontal)"), wbID_NEW_STATIC_LINE_HORIZ).
        SetCustomCtrlBase(true).
        SetDescription(_("Draws a horizontal line.")).
        SetAccelerator(wxT("Ctrl+Alt+I")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(staticlinehoriz24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Static"), wxT("wxStaticLine (vertical)"),   wbID_NEW_STATIC_LINE_VERT).
        SetCustomCtrlBase(true).
        SetDescription(_("Draws a vertical line.")).
        SetAccelerator(wxT("Ctrl+Alt+J")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(staticlinevert24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Static"), wxT("wxGauge"),                   wbID_NEW_GAUGE).
        SetCustomCtrlBase(true).
        SetDescription(_("A vertical or horizontal bar that shows a quantity.")).
        SetAccelerator(wxT("Ctrl+Alt+G")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Range%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(gauge24x24_xpm));
    
#if wbUSE_ANIMATIONCTRL
    elements->AddElement(wbStandardAppKind, wxT("Static"), wxT("wxAnimationCtrl"),         wbID_NEW_ANIMATIONCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays simple animations, in particular animated GIFs.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, wxAnimation(), %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(animationctrl24x24_xpm));
#endif

    elements->AddElement(wbStandardAppKind, wxT("Buttons"), wxT("wxButton"),                 wbID_NEW_BUTTON).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays a text string, and can be pushed.")).
        SetAccelerator(wxT("Ctrl+Alt+B")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Label%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(button24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Buttons"), wxT("wxBitmapButton"),           wbID_NEW_BITMAP_BUTTON).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays a bitmap, and can be pushed.")).
        SetAccelerator(wxT("Ctrl+Alt+P")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Bitmap%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(bitmapbutton24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Buttons"), wxT("wxToggleButton"),           wbID_NEW_TOGGLEBUTTON).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays a text string, and can be toggled between two states.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Label%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(togglebutton24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Buttons"), wxT("wxCheckBox"),               wbID_NEW_CHECKBOX).
        SetCustomCtrlBase(true).
        SetDescription(_("Toggles between either two or three states, depending on how it is created.")).
        SetAccelerator(wxT("Ctrl+Alt+C")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Label%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(checkbox24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Buttons"), wxT("wxRadioButton"),            wbID_NEW_RADIOBUTTON).
        SetCustomCtrlBase(true).
        SetDescription(_("Toggles between two states and can be placed in a group for mutual exclusivity.")).
        SetAccelerator(wxT("Ctrl+Alt+R")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Label%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(radiobutton24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Buttons"), wxT("wxContextHelpButton"),      wbID_NEW_CONTEXT_HELP_BUTTON).
        SetCustomCtrlBase(true).
        SetDescription(_("When clicked, puts the application into a context help mode showing help for window the user subsequently clicks on.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(contexthelpbutton24x24_xpm));
    
    elements->AddElement(wbStandardAppKind, wxT("Buttons"), wxT("wxSpinButton"),             wbID_NEW_SPINBUTTON).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays up and down buttons for incrementing and decrementing a value. Use wxSpinCtrl in preference to this control if possible.")).
        SetAccelerator(wxT("Ctrl+Alt+N")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(spinbutton24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Lists"), wxT("wxListBox"),                  wbID_NEW_LISTBOX).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays a list of strings, either single or multiple selectable.")).
        SetAccelerator(wxT("Ctrl+Alt+L")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %Strings%, %STYLE%")).
        SetBitmap(wxBitmap(listbox24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Lists"), wxT("wxListCtrl"),                 wbID_NEW_LISTCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("A complex control that presents lists in a number of formats: list view, report view, icon view and small icon view.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(listctrl24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Lists"), wxT("wxCheckListBox"),             wbID_NEW_CHECKLISTBOX).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays a list of strings, either single or multiple selectable, and also displays a checkbox by each item.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %Strings%, %STYLE%")).
        SetBitmap(wxBitmap(checklistbox24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Lists"), wxT("wxChoice"),                   wbID_NEW_CHOICE).
        SetCustomCtrlBase(true).
        SetDescription(_("Lets the user choose from a drop-down list of strings. Essentially it is a read-only combobox, but may be implemented \
differently from a combobox on some platforms.")).
        SetAccelerator(wxT("Ctrl+Alt+U")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %Strings%, %STYLE%")).
        SetBitmap(wxBitmap(choice24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Lists"), wxT("wxComboBox"),                 wbID_NEW_COMBOBOX).
        SetCustomCtrlBase(true).
        SetDescription(_("Lets the user choose from a drop-down list of strings, but also has a text field for typing a value not in the list (except in read-only mode).")).
        SetAccelerator(wxT("Ctrl+Alt+Y")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Initial value%, %POSITION%, %SIZE%, %Strings%, %STYLE%")).
        SetBitmap(wxBitmap(combobox24x24_xpm));

#if wbUSE_COMBOCTRL
    elements->AddElement(wbStandardAppKind, wxT("Lists"), wxT("wxComboCtrl"),                wbID_NEW_COMBOCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("A generic combobox allowing custom popups. You should use this with a class derived from wxComboPopup.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Initial value%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(comboctrl24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Lists"), wxT("wxOwnerDrawnComboBox"),       wbID_NEW_OWNERDRAWNCOMBOBOX).
        SetCustomCtrlBase(true).
        SetDescription(_("A combobox with owner-drawn list items, building on wxComboCtrl. To use, derive a new class and override OnDrawItem, OnMeasureItem and OnMeasureItemWidth.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Initial value%, %POSITION%, %SIZE%, %Strings%, %STYLE%")).
        SetBitmap(wxBitmap(comboctrlowner24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Lists"), wxT("wxBitmapComboBox"),           wbID_NEW_BITMAPCOMBOBOX).
        SetCustomCtrlBase(true).
        SetDescription(_("A combobox that displays a bitmap in front of each list item.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Initial value%, %POSITION%, %SIZE%, %Strings%, %STYLE%")).
        SetBitmap(wxBitmap(comboctrlbitmap24x24_xpm));

#endif
    elements->AddElement(wbStandardAppKind, wxT("Lists"), wxT("wxRadioBox"),                 wbID_NEW_RADIOBOX).
        SetCustomCtrlBase(true).
        SetDescription(_("Groups a number of radio buttons with a static box and label.")).
        SetAccelerator(wxT("Ctrl+Alt+O")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %Items%, %Major dimension count%, %STYLE%")).
        SetBitmap(wxBitmap(radiobox24x24_xpm));

#if wbUSE_SIMPLEHTMLLISTBOX
    elements->AddElement(wbStandardAppKind, wxT("Lists"), wxT("wxHtmlListBox"),              wbID_NEW_HTMLLISTBOX).
        SetCustomCtrlBase(true).
        SetDescription(_("An abstract class for displaying HTML lists. To use, derive a new class, override OnGetItem, and call SetItemCount.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(htmllistbox24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Lists"), wxT("wxSimpleHtmlListBox"),        wbID_NEW_SIMPLEHTMLLISTBOX).
        SetCustomCtrlBase(true).
        SetDescription(_("A class for displaying HTML lists. Unlike wxHtmlListBox, you can use it as-is since it stores the HTML items itself.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %Strings%, %STYLE%")).
        SetBitmap(wxBitmap(htmlsimplelistbox24x24_xpm));

#endif
    
    elements->AddElement(wbStandardAppKind, wxT("Text"), wxT("wxTextCtrl (single-line)"),  wbID_NEW_TEXTCTRL_SINGLE).
        SetCustomCtrlBase(true).
        SetDescription(_("A field for entering a single line of text.")).
        SetAccelerator(wxT("Ctrl+Alt+T")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Initial value%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(textctrlsingle24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Text"), wxT("wxTextCtrl (multiline)"),    wbID_NEW_TEXTCTRL_MULTIPLE).
        SetCustomCtrlBase(true).
        SetDescription(_("A field for entering multiple lines of text. See also wxRichTextCtrl.")).
        SetAccelerator(wxT("Ctrl+Alt+M")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Initial value%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(textctrlmulti24x24_xpm));
    
#if wbUSE_RICHTEXTCTRL
    elements->AddElement(wbStandardAppKind, wxT("Text"), wxT("wxRichTextCtrl"),          wbID_NEW_RICHTEXTCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("An editor for content that includes text formatted with paragraph styles (such as centering, line spacing and indentation) \
and character styles (such as font and colour). It can also display images.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Initial value%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(richtextctrl24x24_xpm));
#endif

    elements->AddElement(wbStandardAppKind, wxT("Text"), wxT("wxSearchCtrl"),    wbID_NEW_SEARCHCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("A composite control, derived from wxTextCtrl, with a search button, a text control, and a cancel button.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Initial value%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(searchctrl24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Range"), wxT("wxScrollBar"),                wbID_NEW_SCROLLBAR).
        SetCustomCtrlBase(true).
        SetDescription(_("A vertical or horizontal scrollbar, for when you need more control than the built-in window scrollbars provide.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(scrollbar24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Range"), wxT("wxSpinCtrl"),                 wbID_NEW_SPINCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays up and down buttons for incrementing and decrementing a value, and also supplies a text field for entering the value directly.")).
        SetAccelerator(wxT("Ctrl+Alt+S")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, wxEmptyString, %POSITION%, %SIZE%, %STYLE%, %Minimum value%, %Maximum value%, %Initial value%")).
        SetBitmap(wxBitmap(spinctrl24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Range"), wxT("wxSlider"),                   wbID_NEW_SLIDER).
        SetCustomCtrlBase(true).
        SetDescription(_("A control with a handle that can be pulled back and forth to change the value.")).
        SetAccelerator(wxT("Ctrl+Alt+E")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Initial value%, %Minimum value%, %Maximum value%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(slider24x24_xpm));
    
    elements->AddElement(wbStandardAppKind, wxT("Pickers"), wxT("wxDatePickerCtrl"),         wbID_NEW_DATEPICKERCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("A small clickable window displaying the selected date.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Default date%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(datepickerctrl24x24_xpm));

#if wbUSE_FONTPICKER && wbUSE_COLOURPICKER && wbUSE_FILEPICKER && wbUSE_DIRPICKER
    elements->AddElement(wbStandardAppKind, wxT("Pickers"), wxT("wxColourPickerCtrl"),       wbID_NEW_COLOURPICKERCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("A button showing the selected colour.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, wxColour(%Default colour%), %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(colourpickerctrl24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Pickers"), wxT("wxFontPickerCtrl"),         wbID_NEW_FONTPICKERCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("A button showing the selected font.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, wxNullFont, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(fontpickerctrl24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Pickers"), wxT("wxFilePickerCtrl"),         wbID_NEW_FILEPICKERCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("A button showing the selected file.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Default filename%, %Message%, %Wildcard%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(filepickerctrl24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Pickers"), wxT("wxDirPickerCtrl"),          wbID_NEW_DIRPICKERCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("A button showing the selected folder.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Default path%, %Message%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(dirpickerctrl24x24_xpm));
#endif
    
    elements->AddElement(wxT("Custom"), wxT("Foreign Window"),            wbID_NEW_FOREIGN).
        SetAlternateName(wxT("wxWindow")).
        SetDescription(_("Allows insertion of a control class not directly supported by DialogBlocks.")).
        SetAccelerator(wxT("Ctrl+Alt+F")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(foreignwindow24x24_xpm));
        
    elements->AddElement(wbStandardAppKind, wxT("Containers"), wxT("wxPanel"),               wbID_NEW_PANEL).
        SetCustomCtrlBase(true).
        SetDescription(_("A window suitable for adding further controls. Normally you will have one top-level sizer, and add controls below that.")).
        SetAccelerator(wxT("Ctrl+Alt+Z")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(panel24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Containers"), wxT("wxScrolledWindow"),      wbID_NEW_SCROLLED_WINDOW).
        SetCustomCtrlBase(true).
        SetDescription(_("A window that implements scrolling behaviour.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(scrolledwindow24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Containers"), wxT("wxSplitterWindow"),      wbID_NEW_SPLITTER_WINDOW).
        SetCustomCtrlBase(true).
        SetDescription(_("A window that can contain one or two windows, with a sash for resizing the windows.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(splitterwindow24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Containers"), wxT("wxSashWindow"),          wbID_NEW_SASH_WINDOW).
        SetCustomCtrlBase(true).
        SetDescription(_("Allows any of the window's edges to have a sash that can be dragged to resize the window.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(sashwindow24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Containers"), wxT("wxSashLayoutWindow"),    wbID_NEW_SASH_LAYOUT_WINDOW).
        SetCustomCtrlBase(true).
        SetDescription(_("Responds to OnCalculateLayout events generated by wxLayoutAlgorithm. It allows the application \
to use simple accessors to specify how the window should be laid out, rather than having to respond to events.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(sashlayoutwindow24x24_xpm));

#if wbUSE_COLLAPSIBLEPANE
    elements->AddElement(wbStandardAppKind, wxT("Containers"), wxT("wxCollapsiblePane"),     wbID_NEW_COLLAPSIBLEPANE).
        SetCustomCtrlBase(true).
        SetDescription(_("A button controlling the visibility of an associated panel. The control creates and manages its own wxPanel, so you don't have to do this explicitly.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(collapsiblepane24x24_xpm));
#endif
    
    elements->AddElement(wbStandardAppKind, wxT("Containers"), wxT("wxWizardPage"),          wbID_NEW_WIZARD_PAGE).
        SetDescription(_("A page to be placed within a wizard. Normally you would add a top-level sizer, and then controls.")).
        SetHowTo(wxTRANSLATE("How to work with wxWizard dialogs")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(wizardpage24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Containers"), wxT("wxStatusBar"),                 wbID_NEW_STATUSBAR).
        SetDescription(_("A status bar control. This can be used anywhere a normal control is used, or as part of a frame.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(statusbar24x24_xpm));
    
    elements->AddElement(wbStandardAppKind, wxT("Books"), wxT("wxNotebook"),            wbID_NEW_NOTEBOOK).
        //SetCustomCtrlBase(true).  // Code isn't there to support custom notebooks - for example:
                                    // sizerParentProxy->GetSizer()->Insert(index, m_window, option, flag, border);
                                    // asserts because of confusion between custom and actual window
        SetDescription(_("A book containing pages accessed by clicking on tabs. Usually you will add wxPanels for pages, and each wxPanel should have a top-level sizer.")).
        SetHowTo(wxTRANSLATE("How to work with wxNotebook controls")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(notebook24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Books"), wxT("wxListbook"),            wbID_NEW_LISTBOOK).
        SetDescription(_("A book containing pages accessed by clicking on items in a wxListCtrl. Usually you will add wxPanels for pages, and each wxPanel should have a top-level sizer.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(listbook24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Books"), wxT("wxChoicebook"),          wbID_NEW_CHOICEBOOK).
        SetDescription(_("A book containing pages accessed by clicking on a wxChoice control. Usually you will add wxPanels for pages, and each wxPanel should have a top-level sizer.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(choicebook24x24_xpm));
    
#if wbUSE_TREEBOOK
    elements->AddElement(wbStandardAppKind, wxT("Books"), wxT("wxTreebook"),            wbID_NEW_TREEBOOK).
        SetDescription(_("A book containing pages accessed by clicking on a wxTreeCtrl. Usually you will add wxPanels for pages, and each wxPanel should have a top-level sizer.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(treebook24x24_xpm));

#endif
#if wbUSE_TOOLBOOK
    elements->AddElement(wbStandardAppKind, wxT("Books"), wxT("wxToolbook"),            wbID_NEW_TOOLBOOK).
        SetDescription(_("A book containing pages accessed by clicking on a wxToolBar. Usually you will add wxPanels for pages, and each wxPanel should have a top-level sizer.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(toolbook24x24_xpm));
#endif
    
#if wbUSE_AUI_SUPPORT
    elements->AddElement(wbStandardAppKind, wxT("Books"), wxT("wxAuiNotebook"),         wbID_NEW_AUINOTEBOOK).
        SetDescription(_("A tabbed book whose pages can be reordered within the control, dragged to different areas on the book control, \
or even dragged to other wxAuiNotebooks. Usually you will add wxPanels for pages, and each wxPanel should have a top-level sizer.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(auinotebook24x24_xpm));
#endif

    elements->AddElement(wbStandardAppKind, wxT("Managed Windows"), wxT("wxDialog"),              wbID_DOC_NEW_DIALOG).
        SetDescription(_("A dialog is a top-level window with a title and optional system menu. Use it to get or display information. Most dialogs are modal, \
which means they block program execution until they are dismissed. Check the wxDIALOG_MODAL property to tell DialogBlocks that the dialog is modal.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Title%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(dialog24x24_xpm));
    
    elements->AddElement(wbStandardAppKind, wxT("Managed Windows"), wxT("wxFrame"),              wbID_NEW_FRAME).
        SetDescription(_("A frame is a top-level window with a title and optional system menu. A frame may have a menubar, toolbar and status bar.")).
        SetHowTo(wxTRANSLATE("How to work with wxFrame windows")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Title%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(frame24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Managed Windows"), wxT("wxPropertySheetDialog"), wbID_NEW_PROPERTYSHEETDIALOG).
        SetDescription(_("A property sheet dialog shows a number of pages, using the appropriate presentation for the platform. Add wxPanel elements to the dialog and populate each page with a top-level sizer, and further child elements.")).
        SetHowTo(wxTRANSLATE("How to work with wxPropertySheetDialog")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Title%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(propertysheetdialog24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Managed Windows"), wxT("wxWizard"),              wbID_NEW_WIZARD).
        SetDescription(_("A wizard is a sequence of pages to guide the user through a number of steps. Add one or more wxWizardPage elements as children of the wxWizard.")).
        SetHowTo(wxTRANSLATE("How to work with wxWizard dialogs")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Title%, wxNullBitmap, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(wizard24x24_xpm));
    
    elements->AddElement(wbStandardAppKind, wxT("Advanced"), wxT("wxTreeCtrl"),              wbID_NEW_TREECTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("A control showing a hierarchy of items, with optional icons.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(treectrl24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Advanced"), wxT("wxGenericDirCtrl"),               wbID_NEW_DIRCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("A control for displaying directories and files.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Default folder%, %POSITION%, %SIZE%, %STYLE%, %Filter%, %Default filter%")).
        SetBitmap(wxBitmap(dirctrl24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Advanced"), wxT("wxCalendarCtrl"),          wbID_NEW_CALENDARCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("A control for displaying a calendar, allowing date selection.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, wxDateTime(%Default date%), %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(calendarctrl24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Advanced"), wxT("wxGrid"),                  wbID_NEW_GRID).
        SetCustomCtrlBase(true).
        SetDescription(_("A control for displaying and editing tabular data.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(grid24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Advanced"), wxT("wxGLCanvas"),              wbID_NEW_GLCANVAS).
        SetCustomCtrlBase(true).
        SetDescription(_("A control for displaying OpenGL graphics.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(glcanvas24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Advanced"), wxT("wxHtmlWindow"),            wbID_NEW_HTML_WINDOW).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays simple HTML.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(htmlwindow24x24_xpm));

#if wbUSE_HYPERLINKCTRL
    elements->AddElement(wbStandardAppKind, wxT("Advanced"), wxT("wxHyperlinkCtrl"),         wbID_NEW_HYPERLINKCTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays a label and a URL, generating an event when the URL is clicked. The default event handler shows the URL in the default browser.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Label%, %URL%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(hyperlink24x24_xpm));
#endif
#if wbUSE_MEDIACTRL
    elements->AddElement(wbStandardAppKind, wxT("Advanced"), wxT("wxMediaCtrl"),             wbID_NEW_MEDIACTRL).
        SetCustomCtrlBase(true).
        SetDescription(_("Presents a media file such as a video or sound file.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Filename%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(mediactrl24x24_xpm));
#endif
    elements->AddElement(wbStandardAppKind, wxT("Advanced"), wxT("Top-level class"),             wbID_NEW_TOP_LEVEL_CLASS).
        SetCustomCtrlBase(false).
        SetDocTopic(_("How to add window elements at the top level")).
        SetDescription(_("Allows you to create any supported window as an independent element with its own class.")).
        SetAccelerator(wxT("")).
        //SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(foreignwindow24x24_xpm));
    
    elements->AddElement(wbStandardAppKind, wxT("Toolbar"), wxT("wxToolBar"),                   wbID_NEW_TOOLBAR).
        SetCustomCtrlBase(true).
        SetDescription(_("A horizontal or vertical toolbar control. This can be used anywhere a normal control is used, or as part of a frame.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(toolbar24x24_xpm));

#if wbUSE_AUI_TOOLBAR
    elements->AddElement(wbStandardAppKind, wxT("Toolbar"), wxT("wxAuiToolBar"),                   wbID_NEW_AUI_TOOLBAR).
        SetCustomCtrlBase(true).
        SetDescription(_("A horizontal or vertical AUI toolbar control. This can be used anywhere a normal control is used, and is particularly suited to AUI layouts.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(auitoolbar24x24_xpm));
#endif

    elements->AddElement(wbStandardAppKind, wxT("Toolbar"), wxT("wxToolBar button"),            wbID_NEW_TOOL_BUTTON).
        SetDescription(_("A press or toggle button for a toolbar.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(toolbarbutton24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Toolbar"), wxT("wxToolBar separator"),         wbID_NEW_TOOL_SEPARATOR).
        SetDescription(_("A separator for a toolbar.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(toolbarseparator24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Toolbar"), wxT("wxChoice tool"),               wbID_NEW_TOOL_CHOICE).
        SetDescription(_("A wxChoice tool.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(choice24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Toolbar"), wxT("wxComboBox tool"),               wbID_NEW_TOOL_COMBOBOX).
        SetDescription(_("A wxComboBox tool.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(combobox24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Toolbar"), wxT("wxTextCtrl tool"),               wbID_NEW_TOOL_TEXTCTRL).
        SetDescription(_("A wxTextCtrl tool.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(textctrlsingle24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Toolbar"), wxT("wxSpinCtrl tool"),               wbID_NEW_TOOL_SPINCTRL).
        SetDescription(_("A wxSpinCtrl tool.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(spinctrl24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Menubar"), wxT("wxMenuBar"),                   wbID_NEW_MENUBAR).
        SetDescription(_("A menubar for a frame.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(menubar24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Menubar"), wxT("wxMenu"),                      wbID_NEW_MENU).
        SetDescription(_("A top-level menu for a menubar, or a submenu.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(menu24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Menubar"), wxT("wxMenu item"),                 wbID_NEW_MENU_ITEM).
        SetDescription(_("A menu item for a menu, with optional bitmap.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(menuitem24x24_xpm));

    elements->AddElement(wbStandardAppKind, wxT("Menubar"), wxT("wxMenu separator"),            wbID_NEW_MENU_SEPARATOR).
        SetDescription(_("A menu separator.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(menuseparator24x24_xpm));

/// Tasks
    elements->AddElement(wxT("Tasks"), wxT("Set Up DialogBlocks"),                    wbID_GETTING_STARTED_WIZARD).
        SetDescription(_("This task helps you set up compiler paths and other basic information.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(task_setupwizard24x24_xpm));

    elements->AddElement(wxT("Tasks"), wxT("Analyze Project"),                        wbID_TASK_ANALYZE).
        SetDescription(_("This task analyzes your project.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(task_analyze24x24_xpm));

#if wbUSE_DATA_EXCHANGE
    elements->AddElement(wxT("Tasks"), wxT("Set Up Data Transfer"),                   wbID_TASK_DATA_EXCHANGE).
        SetDescription(_("This task helps you set up data transfer for the selected window.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(task_data_exchange24x24_xpm));
#endif

#if wbUSE_FUNCTION_INSERTION
    elements->AddElement(wxT("Tasks"), wxT("Add Function"),                        wbID_TASK_INSERT_FUNCTION).
        SetDescription(_("This task adds a function to the selected window class.")).
        SetAccelerator(wxT("")).
        SetBitmap(wxBitmap(task_add_function24x24_xpm));
#endif
    return true;
}

// Implement to provide base classes for the New Dialog dialog.
wxArrayString wbStandardToolkit::GetBaseClassesForNewElement(wbElementDescriptions* elements, int id)
{
    wxArrayString baseClasses;

    if (id == wbID_NEW_FRAME)
    {
        baseClasses.Add(wxT("wxFrame"));
        baseClasses.Add(wxT("wxMDIParentFrame"));
        baseClasses.Add(wxT("wxMDIChildFrame"));
        baseClasses.Add(wxT("wxDocParentFrame"));
        baseClasses.Add(wxT("wxDocChildFrame"));
        baseClasses.Add(wxT("wxDocMDIParentFrame"));
        baseClasses.Add(wxT("wxDocMDIChildFrame"));
#if wbUSE_AUI_SUPPORT
        baseClasses.Add(wxT("wxAuiMDIParentFrame"));
        baseClasses.Add(wxT("wxAuiMDIChildFrame"));
#endif
    }
    else if (id == wbID_DOC_NEW_DIALOG)
    {
        baseClasses.Add(wxT("wxDialog"));
        baseClasses.Add(wxT("wxPanel"));
    }
    else if (id == wbID_DOC_NEW_PANEL)
    {
        baseClasses.Add(wxT("wxDialog"));
        baseClasses.Add(wxT("wxPanel"));
    }
    else if (id == wbID_NEW_PROPERTYSHEETDIALOG)
    {
        baseClasses.Add(wxT("wxPropertySheetDialog"));
    }
    else if (id == wbID_NEW_WIZARD)
    {
        baseClasses.Add(wxT("wxWizard"));
    }
    else if (id == wbID_NEW_TOP_LEVEL_CLASS)
    {
        wxList descriptions;
        elements->GetDescriptionsForCategory(wxT("Static"), descriptions, wbStandardAppKind);
        elements->GetDescriptionsForCategory(wxT("Buttons"), descriptions, wbStandardAppKind);
        elements->GetDescriptionsForCategory(wxT("Lists"), descriptions, wbStandardAppKind);
        elements->GetDescriptionsForCategory(wxT("Text"), descriptions, wbStandardAppKind);
        elements->GetDescriptionsForCategory(wxT("Range"), descriptions, wbStandardAppKind);
        elements->GetDescriptionsForCategory(wxT("Pickers"), descriptions, wbStandardAppKind);
        elements->GetDescriptionsForCategory(wxT("Containers"), descriptions, wbStandardAppKind);
        elements->GetDescriptionsForCategory(wxT("Books"), descriptions, wbStandardAppKind);
        elements->GetDescriptionsForCategory(wxT("Advanced"), descriptions, wbStandardAppKind);

        wxArrayString toRemove;
        toRemove.Add(wxT("wxWizardPage"));

        wbElementDescription* def = elements->FindDescription(wxT("wxToolBar"));
        if (def)
            descriptions.Append(def);
        def = elements->FindDescription(wxT("wxAuiToolBar"));
        if (def)
            descriptions.Append(def);
        for (wxObjectList::compatibility_iterator node = descriptions.GetFirst(); node; node = node->GetNext())
        {
            wbElementDescription* def = (wbElementDescription*) node->GetData();
            if (toRemove.Index(def->GetName()) == wxNOT_FOUND)
                baseClasses.Add(def->GetName());
        }
        baseClasses.Add(wxT("wxWindow")); // alternate name to Foreign Control

        baseClasses.Sort();
    }

    return baseClasses;
}
