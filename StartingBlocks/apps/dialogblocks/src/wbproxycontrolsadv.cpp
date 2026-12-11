/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxycontrolsadv.cpp
// Purpose:     Advanced control proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxycontrolsadv.cpp,v 1.38 2007/11/11 17:43:32 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/variant.h>
#include <wx/spinctrl.h>
#include <wx/spinbutt.h>
#include <wx/checklst.h>
#include <wx/gauge.h>
#include <wx/slider.h>
#include <wx/listctrl.h>
#include <wx/treectrl.h>
#include <wx/stattext.h>
#include <wx/statline.h>
#include <wx/statbox.h>
#include <wx/tokenzr.h>
#include <wx/filename.h>
#include <wx/wfstream.h>
#include <wx/cshelp.h>
#include <wx/dirctrl.h>
#include <wx/calctrl.h>
#include <wx/tglbtn.h>
#include "wx/xrc/xmlres.h"
#include "wx/srchctrl.h"

#include "symbols.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmimage.h"

#include "wbdocview.h"
#include "wbpropeditor.h"
#include "wbproxycontrolsadv.h"
#include "wbutils.h"
#include "wbxrcexporter.h"
#include "wbmodule.h"
#include "sourcefile.h"
#include "eventeditor.h"
#include "dialogblocks.h"

#if wbUSE_RICHTEXTCTRL
#include "wx/richtext/richtextctrl.h"
#endif

#if wbUSE_COLLAPSIBLEPANE
#include "wx/collpane.h"
#endif

#if wbUSE_RICHTEXTCTRL
#include "wx/animate.h"
#endif

#if wbUSE_SIMPLEHTMLLISTBOX
#include "wx/htmllbox.h"
#endif

#if wbUSE_COMBOCTRL
#include "wx/combo.h"
#include "wx/odcombo.h"
#include "wx/bmpcbox.h"
#endif

#if wbUSE_HYPERLINKCTRL
#include "wx/hyperlink.h"
#endif

#if wbUSE_MEDIACTRL && wxUSE_MEDIACTRL
#include "wx/mediactrl.h"
#endif

// Deprecated in wx3
#ifndef wxTR_EXTENDED
#define wxTR_EXTENDED            0x0040
#endif

IMPLEMENT_DYNAMIC_CLASS(wbTreeCtrlProxy, wbControlProxy)

/// Creates the element.
bool wbTreeCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxTreeCtrl(parent, GetSuitableId(inEditor), pt, sz, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbTreeCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_TREECTRL"), -1, wxT("wxTreeCtrl"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(
            _("Use this style if you wish the user to be able to edit labels in the tree control."),
            wxVariant((bool) false, wxT("wxTR_EDIT_LABELS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTR_EDIT_LABELS);
        
        AddProperty(
            _("For convenience to document that no buttons are to be drawn."),
            wxVariant((bool) false, wxT("wxTR_NO_BUTTONS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("has-buttons"), // exclusivity group name
            wxTR_NO_BUTTONS);
        
        AddProperty(
            _("Use this style to show + and - buttons to the left of parent items."),
            wxVariant((bool) false, wxT("wxTR_HAS_BUTTONS ")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("has-buttons"), // exclusivity group name
            wxTR_HAS_BUTTONS );
        
        AddProperty(
            _("Use this style to show Mac-style twister buttons to the left of parent items. If both wxTR_HAS_BUTTONS and wxTR_TWIST_BUTTONS are given, twister buttons are generated. Generic implementation only."),
            wxVariant((bool) false, wxT("wxTR_TWIST_BUTTONS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTR_TWIST_BUTTONS);
        
        AddProperty(
            _("Use this style to hide vertical level connectors."),
            wxVariant((bool) false, wxT("wxTR_NO_LINES")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTR_NO_LINES);
        
        AddProperty(
            _("Use this style to have the background colour and the selection highlight extend over the entire horizontal row of the tree control window. (This flag is ignored under Windows unless you specify wxTR_NO_LINES as well.)"),
            wxVariant((bool) false, wxT("wxTR_FULL_ROW_HIGHLIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTR_FULL_ROW_HIGHLIGHT);
        
        AddProperty(
            _("Use this style to show lines between root nodes. Only applicable if wxTR_HIDE_ROOT is set and wxTR_NO_LINES is not set."),
            wxVariant((bool) false, wxT("wxTR_LINES_AT_ROOT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTR_LINES_AT_ROOT);
        
        AddProperty(
            _("Use this style to suppress the display of the root node, effectively causing the first-level nodes to appear as a series of root nodes."),
            wxVariant((bool) false, wxT("wxTR_HIDE_ROOT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTR_HIDE_ROOT);
        
        AddProperty(
            _("Use this style to draw a contrasting border between displayed rows."),
            wxVariant((bool) false, wxT("wxTR_ROW_LINES")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTR_ROW_LINES);
        
        AddProperty(
            _("Use this style to cause row heights to be just big enough to fit the content. If not set, all rows use the largest row height. The default is that this flag is unset. Generic only."),
            wxVariant((bool) false, wxT("wxTR_HAS_VARIABLE_ROW_HEIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTR_HAS_VARIABLE_ROW_HEIGHT);
        
        AddProperty(
            wxT("For convenience to document that only one item may be selected at a time. Selecting another item causes the current selection, if any, to be deselected. This is the default."),
            wxVariant((bool) true, wxT("wxTR_SINGLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("multiple-selection"), // exclusivity group name
            wxTR_SINGLE);
        
        AddProperty(
            _("Use this style to allow a range of items to be selected. If a second range is selected, the current range, if any, is deselected."),
            wxVariant((bool) false, wxT("wxTR_MULTIPLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("multiple-selection"), // exclusivity group name
            wxTR_MULTIPLE);
        
        AddProperty(
            _("Use this style to allow disjoint items to be selected. (Only partially implemented; may not work in all cases.)"),
            wxVariant((bool) false, wxT("wxTR_EXTENDED")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("multiple-selection"), // exclusivity group name
            wxTR_EXTENDED);
        
#if 0
        AddProperty(
            _("The set of flags that are closest to the defaults for the native control for a particular toolkit."),
            wxVariant((bool) true, wxT("wxTR_DEFAULT_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTR_DEFAULT_STYLE );
#endif
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG, parent), false);
}


/// Called when the user has changed a property.
wbApplyValue wbTreeCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    // wxTreeCtrl* treeCtrl = (wxTreeCtrl*) m_window;

    wxString name(prop->GetName());
#if 0
    if (name == wxT("Label"))
    {
        if (button)
            button->SetLabel(prop->GetValue());
        return wbOK;
    }
#endif
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbTreeCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") + idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") + styleList );

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbTreeCtrlProxy::GetEnglishDescriptionElement()
{
    return wbWindowProxy::GetEnglishDescriptionElement();
}

void wbTreeCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_TREE_SEL_CHANGED,
        wxT("wxEVT_COMMAND_TREE_SEL_CHANGED"),
        wxT("EVT_TREE_SEL_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SelChanged"),
        _("This handler is called when the selection changes."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_SEL_CHANGING,
        wxT("wxEVT_COMMAND_TREE_SEL_CHANGING"),
        wxT("EVT_TREE_SEL_CHANGING( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SelChanging"),
        _("This handler is called when the selection is changing. This can be prevented by calling Veto()."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_BEGIN_DRAG,
        wxT("wxEVT_COMMAND_TREE_BEGIN_DRAG"),
        wxT("EVT_TREE_BEGIN_DRAG( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%BeginDrag"),
        _("This handler is called when the user starts dragging a tree item with the left mouse button."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_END_DRAG,
        wxT("wxEVT_COMMAND_TREE_END_DRAG"),
        wxT("EVT_TREE_END_DRAG( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%EndDrag"),
        _("This handler is called when the user has released the mouse button after dragging a tree item."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_BEGIN_RDRAG,
        wxT("wxEVT_COMMAND_TREE_BEGIN_RDRAG"),
        wxT("EVT_TREE_BEGIN_RDRAG( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%BeginRDrag"),
        _("This handler is called when the user starts dragging a tree item with the right mouse button."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_BEGIN_LABEL_EDIT,
        wxT("wxEVT_COMMAND_TREE_BEGIN_LABEL_EDIT"),
        wxT("EVT_TREE_BEGIN_LABEL_EDIT( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%BeginLabelEdit"),
        _("This handler is called when the user starts editing a tree item label."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_END_LABEL_EDIT,
        wxT("wxEVT_COMMAND_TREE_END_LABEL_EDIT"),
        wxT("EVT_TREE_END_LABEL_EDIT( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%EndLabelEdit"),
        _("This handler is called when the user finishes editing a tree item label."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_DELETE_ITEM,
        wxT("wxEVT_COMMAND_TREE_DELETE_ITEM"),
        wxT("EVT_TREE_DELETE_ITEM( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DeleteItem"),
        _("This handler is called when an item is deleted."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_GET_INFO,
        wxT("wxEVT_COMMAND_TREE_GET_INFO"),
        wxT("EVT_TREE_GET_INFO( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%GetInfo"),
        _("This handler is called when information is being requested."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_SET_INFO,
        wxT("wxEVT_COMMAND_TREE_SET_INFO"),
        wxT("EVT_TREE_SET_INFO( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SetInfo"),
        _("This handler is called when information is being supplied."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_ITEM_ACTIVATED,
        wxT("wxEVT_COMMAND_TREE_ITEM_ACTIVATED"),
        wxT("EVT_TREE_ITEM_ACTIVATED( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ItemActivated"),
        _("This handler is called when an item has been activated, i.e. chosen by double clicking it with mouse or from keyboard."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_ITEM_COLLAPSED,
        wxT("wxEVT_COMMAND_TREE_ITEM_COLLAPSED"),
        wxT("EVT_TREE_ITEM_COLLAPSED( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ItemCollapsed"),
        _("This handler is called when an item has been collapsed."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_ITEM_COLLAPSING,
        wxT("wxEVT_COMMAND_TREE_ITEM_COLLAPSING"),
        wxT("EVT_TREE_ITEM_COLLAPSING( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ItemCollapsing"),
        _("This handler is called when an item is collapsing. This can be prevented by calling Veto()."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_ITEM_EXPANDED,
        wxT("wxEVT_COMMAND_TREE_ITEM_EXPANDED"),
        wxT("EVT_TREE_ITEM_EXPANDED( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ItemExpanded"),
        _("This handler is called when an item has been expanded."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_ITEM_EXPANDING,
        wxT("wxEVT_COMMAND_TREE_ITEM_EXPANDING"),
        wxT("EVT_TREE_ITEM_EXPANDING( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ItemExpanding"),
        _("This handler is called when an item is expanding. This can be prevented by calling Veto()."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_KEY_DOWN,
        wxT("wxEVT_COMMAND_TREE_KEY_DOWN"),
        wxT("EVT_TREE_KEY_DOWN( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%KeyDown"),
        _("This handler is called when a key has been pressed."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_ITEM_MENU,
        wxT("wxEVT_COMMAND_TREE_ITEM_MENU"),
        wxT("EVT_TREE_ITEM_MENU( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ItemMenu"),
        _("This handler is called when a context menu is required."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_ITEM_RIGHT_CLICK,
        wxT("wxEVT_COMMAND_TREE_ITEM_RIGHT_CLICK"),
        wxT("EVT_TREE_ITEM_RIGHT_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ItemRightClick"),
        _("This handler is called when the right mouse button is clicked over an item."));
    infos->AddInfo(
        wxEVT_COMMAND_TREE_ITEM_MIDDLE_CLICK,
        wxT("wxEVT_COMMAND_TREE_ITEM_MIDDLE_CLICK"),
        wxT("EVT_TREE_ITEM_MIDDLE_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ItemMiddleClick"),
        _("This handler is called when the middle mouse button is clicked over an item."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbDirCtrlProxy, wbControlProxy)

/// Creates the element.
bool wbDirCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxString defaultFolder = ExtractLabel(GetPropertyString(wxT("Default folder")));
        wxString filter = ExtractLabel(GetPropertyString(wxT("Filter")));
        long defaultFilter = GetPropertyLong(wxT("Default filter"));
        m_window = new wxGenericDirCtrl(parent, GetSuitableId(inEditor), defaultFolder, pt, sz, style,
            filter, defaultFilter);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbDirCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_DIRCTRL"), -1, wxT("wxGenericDirCtrl"));

    AddProperty(
        _("The default folder."),
        wxVariant(wxT(""), wxT("Default folder")));

    AddProperty(
        _("The filename filter, for example 'All files (*.*)|*.*|JPEG files (*.jpg)|*.jpg.'"),
        wxVariant(wxT("All files (*.*)|*.*"), wxT("Filter")));

    AddProperty(
        _("The zero-based default filter setting."),
        wxVariant((long) 0, wxT("Default filter")));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(
            _("Only show directories, and not files."),
            wxVariant((bool) false, wxT("wxDIRCTRL_DIR_ONLY")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIRCTRL_DIR_ONLY );
        
        AddProperty(
            _("Use 3D borders for internal controls."),
            wxVariant((bool) false, wxT("wxDIRCTRL_3D_INTERNAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("has-buttons"), // exclusivity group name
            wxDIRCTRL_3D_INTERNAL );
        
        AddProperty(
            _("When setting the default path, select the first file in the directory."),
            wxVariant((bool) false, wxT("wxDIRCTRL_SELECT_FIRST")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("has-buttons"), // exclusivity group name
            wxDIRCTRL_SELECT_FIRST);
        
        AddProperty(

            _("Show the drop-down filter list."),
            wxVariant((bool) false, wxT("wxDIRCTRL_SHOW_FILTERS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIRCTRL_SHOW_FILTERS );
        
        AddProperty(

            _("Allow the folder and file labels to be editable."),
            wxVariant((bool) false, wxT("wxDIRCTRL_EDIT_LABELS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIRCTRL_EDIT_LABELS);

#if wxCHECK_VERSION(2,9,0)
        AddProperty(

            _("Allow multiple folders to be selected."),
            wxVariant((bool) false, wxT("wxDIRCTRL_MULTIPLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIRCTRL_MULTIPLE);
#endif
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG, parent), false);
}

/// Returns the names of all translatable properties in this proxy.
void wbDirCtrlProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Filter"));
}

/// Called when the user has changed a property.
wbApplyValue wbDirCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxGenericDirCtrl* dirCtrl = (wxGenericDirCtrl*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Default folder"))
    {
        if (dirCtrl)
        {
            dirCtrl->SetDefaultPath(ExtractLabel(prop->GetValue()));
        }
        return wbOK;
    }
    else if (name == wxT("Default filter"))
    {
        if (dirCtrl)
        {
            dirCtrl->SetFilterIndex((int) prop->GetVariant().GetLong());
        }
        return wbOK;
    }
    else if (name == wxT("Filter"))
    {
        if (dirCtrl)
        {
            // dirCtrl->SetFilter(prop->GetValue());
            if (recreate && IsVisibleForPlatform())
                RecreateElement();
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbDirCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    if (className == wxT("wxDirCtrl"))
        className = wxT("wxGenericDirCtrl");
    wxString defaultFolder = GetPropertyString(wxT("Default folder"));
    wxString filter = GetPropertyString(wxT("Filter"));
    long defaultFilter = GetPropertyLong(wxT("Default filter"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(defaultFolder, false, true) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") + 
        styleList + wxT(", ") +
        GenerateQuotedString(filter, false, true) + wxT(", ") + wbStringToInt(defaultFilter) );

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbDirCtrlProxy::GetEnglishDescriptionElement()
{
    return wbWindowProxy::GetEnglishDescriptionElement();
}

void wbDirCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    // TODO: tree control styles?
    infos->AddInfo(
        wxEVT_COMMAND_TREE_SEL_CHANGED,
        wxT("wxEVT_COMMAND_TREE_SEL_CHANGED"),
        wxT("EVT_TREE_SEL_CHANGED( wxID_TREECTRL, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SelChanged"),
        _("This handler is called when the tree selection changes."));

    infos->AddInfo(
        wxEVT_COMMAND_TREE_ITEM_ACTIVATED,
        wxT("wxEVT_COMMAND_TREE_ITEM_ACTIVATED"),
        wxT("EVT_TREE_ITEM_ACTIVATED( wxID_TREECTRL, %FUNCTION% )"),
        wxT("wxTreeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ItemActivated"),
        _("This handler is called when an item has been activated, i.e. chosen by double clicking it with mouse or from keyboard."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbListCtrlProxy, wbControlProxy)

/// Creates the element.
bool wbListCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxListCtrl(parent, GetSuitableId(inEditor), pt, sz, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbListCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_LISTCTRL"), -1, wxT("wxListCtrl"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(

            _("Multicolumn list view, with optional small icons. Columns are computed automatically, i.e. you don't set columns as in wxLC_REPORT. In other words, the list wraps, unlike a wxListBox."),
            wxVariant((bool) false, wxT("wxLC_LIST ")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("view-mode"), // exclusivity group name
            wxLC_LIST );
        
        AddProperty(

            _("Single or multicolumn report view, with optional header."),
            wxVariant((bool) true, wxT("wxLC_REPORT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("view-mode"), // exclusivity group name
            wxLC_REPORT );
        
        AddProperty(

            _("Large icon view, with optional labels."),
            wxVariant((bool) false, wxT("wxLC_ICON")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("view-mode"), // exclusivity group name
            wxLC_ICON );
        
        AddProperty(

            _("Small icon view, with optional labels."),
            wxVariant((bool) false, wxT("wxLC_SMALL_ICON")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("view-mode"), // exclusivity group name
            wxLC_SMALL_ICON);
        
        AddProperty(

            _("Virtual control, may only be used with wxLC_REPORT."),
            wxVariant((bool) false, wxT("wxLC_VIRTUAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLC_VIRTUAL);
        
        AddProperty(

            _("Icons align to the top. Win32 default, Win32 only."),
            wxVariant((bool) false, wxT("wxLC_ALIGN_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("view-alignment"), // exclusivity group name
            wxLC_ALIGN_TOP);
        
        AddProperty(

            _("Icons align to the left."),
            wxVariant((bool) false, wxT("wxLC_ALIGN_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("view-alignment"), // exclusivity group name
            wxLC_ALIGN_LEFT);
        
        AddProperty(

            _("Icons arrange themselves. Win32 only."),
            wxVariant((bool) false, wxT("wxLC_AUTOARRANGE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLC_AUTOARRANGE );
        
        AddProperty(

            _("The application provides label text on demand, except for column headers. Win32 only."),
            wxVariant((bool) false, wxT("wxLC_USER_TEXT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLC_USER_TEXT);
        
        AddProperty(

            _("Labels are editable: the application will be notified when editing starts."),
            wxVariant((bool) false, wxT("wxLC_EDIT_LABELS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLC_EDIT_LABELS);
        
        AddProperty(

            _("No header in report mode."),
            wxVariant((bool) false, wxT("wxLC_NO_HEADER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLC_NO_HEADER);
        
        AddProperty(

            _("Creates a header in report mode that can't be clicked."),
            wxVariant((bool) false, wxT("wxLC_NO_SORT_HEADER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLC_NO_SORT_HEADER);
        
        AddProperty(

            _("Single selection."),
            wxVariant((bool) false, wxT("wxLC_SINGLE_SEL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLC_SINGLE_SEL);
        
        AddProperty(

            _("Sort in ascending order (must still supply a comparison callback in SortItems)."),
            wxVariant((bool) false, wxT("wxLC_SORT_ASCENDING")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("sort-mode"), // exclusivity group name
            wxLC_SORT_ASCENDING);
        
        AddProperty(

            _("Sort in descending order (must still supply a comparison callback in SortItems)."),
            wxVariant((bool) false, wxT("wxLC_SORT_DESCENDING")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("sort-mode"), // exclusivity group name
            wxLC_SORT_DESCENDING);
        
        AddProperty(

            _("Draws light horizontal rules between rows in report mode."),
            wxVariant((bool) false, wxT("wxLC_HRULES")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLC_HRULES);
        
        AddProperty(

            _("Draws light vertical rules between columns in report mode."),
            wxVariant((bool) false, wxT("wxLC_VRULES")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLC_VRULES);
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG, parent), false);
}


/// Called when the user has changed a property.
wbApplyValue wbListCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    // wxListCtrl* listCtrl = (wxListCtrl*) m_window;

    wxString name(prop->GetName());
#if 0
    if (name == wxT("Label"))
    {
        if (button)
            button->SetLabel(prop->GetValue());
        return wbOK;
    }
#endif
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbListCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbListCtrlProxy::GetEnglishDescriptionElement()
{
    return wbWindowProxy::GetEnglishDescriptionElement();
}

void wbListCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_LIST_ITEM_SELECTED,
        wxT("wxEVT_COMMAND_LIST_ITEM_SELECTED"),
        wxT("EVT_LIST_ITEM_SELECTED( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Selected"),
        _("This handler is called when an item is selected."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_ITEM_DESELECTED,
        wxT("wxEVT_COMMAND_LIST_ITEM_DESELECTED"),
        wxT("EVT_LIST_ITEM_DESELECTED( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Deselected"),
        _("This handler is called when an item is deselected."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_BEGIN_DRAG,
        wxT("wxEVT_COMMAND_LIST_BEGIN_DRAG"),
        wxT("EVT_LIST_BEGIN_DRAG( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%BeginDrag"),
        _("This handler is called when the user starts dragging a list control item with the left mouse button."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_BEGIN_RDRAG,
        wxT("wxEVT_COMMAND_LIST_BEGIN_RDRAG"),
        wxT("EVT_LIST_BEGIN_RDRAG( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%BeginRDrag"),
        _("This handler is called when the user starts dragging a list control item with the right mouse button."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_BEGIN_LABEL_EDIT,
        wxT("wxEVT_COMMAND_LIST_BEGIN_LABEL_EDIT"),
        wxT("EVT_LIST_BEGIN_LABEL_EDIT( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%BeginLabelEdit"),
        _("This handler is called when the user starts editing a list control item label."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_END_LABEL_EDIT,
        wxT("wxEVT_COMMAND_LIST_END_LABEL_EDIT"),
        wxT("EVT_LIST_END_LABEL_EDIT( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%EndLabelEdit"),
        _("This handler is called when the user finishes editing a list control item label."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_DELETE_ITEM,
        wxT("wxEVT_COMMAND_LIST_DELETE_ITEM"),
        wxT("EVT_LIST_DELETE_ITEM( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DeleteItem"),
        _("This handler is called when an item is deleted."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_DELETE_ALL_ITEMS,
        wxT("wxEVT_COMMAND_LIST_DELETE_ALL_ITEMS"),
        wxT("EVT_LIST_DELETE_ALL_ITEMS( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DeleteAllItems"),
        _("This handler is called when all items are deleted."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_ITEM_ACTIVATED,
        wxT("wxEVT_COMMAND_LIST_ITEM_ACTIVATED"),
        wxT("EVT_LIST_ITEM_ACTIVATED( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ItemActivated"),
        _("This handler is called when an item has been activated, i.e. chosen by double clicking it with mouse or from keyboard."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_ITEM_FOCUSED,
        wxT("wxEVT_COMMAND_LIST_ITEM_FOCUSED"),
        wxT("EVT_LIST_ITEM_FOCUSED( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ItemFocused"),
        _("This handler is called when the current focus item has changed."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_ITEM_MIDDLE_CLICK,
        wxT("wxEVT_COMMAND_LIST_ITEM_MIDDLE_CLICK"),
        wxT("EVT_LIST_ITEM_MIDDLE_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%MiddleClick"),
        _("This handler is called when the user has clicked an item with the middle mouse button"));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_ITEM_RIGHT_CLICK,
        wxT("wxEVT_COMMAND_LIST_ITEM_RIGHT_CLICK"),
        wxT("EVT_LIST_ITEM_RIGHT_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%RightClick"),
        _("This handler is called when the user has clicked an item with the right mouse button"));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_KEY_DOWN,
        wxT("wxEVT_COMMAND_LIST_KEY_DOWN"),
        wxT("EVT_LIST_KEY_DOWN( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%KeyDown"),
        _("This handler is called when a key has been pressed."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_INSERT_ITEM,
        wxT("wxEVT_COMMAND_LIST_INSERT_ITEM"),
        wxT("EVT_LIST_INSERT_ITEM( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%InsertItem"),
        _("This handler is called when an item has been inserted."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_COL_CLICK,
        wxT("wxEVT_COMMAND_LIST_COL_CLICK"),
        wxT("EVT_LIST_COL_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ColLeftClick"),
        _("This handler is called when the user has left-clicked on a column header (m_col)."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_COL_RIGHT_CLICK,
        wxT("wxEVT_COMMAND_LIST_COL_RIGHT_CLICK"),
        wxT("EVT_LIST_COL_RIGHT_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ColRightClick"),
        _("This handler is called when the user has right-clicked on a column header (m_col)."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_COL_BEGIN_DRAG,
        wxT("wxEVT_COMMAND_LIST_COL_BEGIN_DRAG"),
        wxT("EVT_LIST_COL_BEGIN_DRAG( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ColBeginDrag"),
        _("This handler is called when the user starts to drag a column."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_COL_DRAGGING,
        wxT("wxEVT_COMMAND_LIST_COL_DRAGGING"),
        wxT("EVT_LIST_COL_DRAGGING( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ColDragging"),
        _("This handler is called when the divider between columns is being dragged."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_COL_END_DRAG,
        wxT("wxEVT_COMMAND_LIST_COL_END_DRAG"),
        wxT("EVT_LIST_COL_END_DRAG( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ColEndDrag"),
        _("This handler is called when the user finishes dragging a column."));
    infos->AddInfo(
        wxEVT_COMMAND_LIST_CACHE_HINT,
        wxT("wxEVT_COMMAND_LIST_CACHE_HINT"),
        wxT("EVT_LIST_CACHE_HINT( %ID%, %FUNCTION% )"),
        wxT("wxListEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%CacheHint"),
        _("This handler is called to prepare the cache for a virtual list control."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbForeignCtrlProxy, wbPanelProxy)

/// Creates the window.
bool wbForeignCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        long exStyle = GetProperties().CombineStyles(wxT("window-style-ex"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());

        wxWindow* win = new wxWindow(parent, GetSuitableId(inEditor), pt, sz, style);
        m_window = win;
        m_window->SetExtraStyle(m_window->GetExtraStyle() | exStyle);

        win->SetBackgroundColour(* wxWHITE);

        HideIfNecessary(inEditor, m_window);

        PushMouseHandler(inEditor);
        AddToParentSizer();
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbForeignCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_FOREIGN"), -1, wxT("wxWindow"));

    AddProperty(

        _("Check to generate constructor inside control creation block, leave unchecked to retrieve a manually created window. \
Your custom window class must have the same arguments as a wxPanel."),
        wxVariant((bool) true, wxT("Create in situ")));

#if 0
    AddProperty(

        wxT("Custom window styles separated by pipes, e.g. STYLE1|STYLE2."),
        wxVariant(wxT(""), wxT("Custom styles")));
#endif
    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxHSCROLL|wxVSCROLL|wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN,
            wxWS_EX_VALIDATE_RECURSIVELY);
    }
    
    AddSizerItemProperties(parent);

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG, parent), false);
    SetPropertyBool(wxT("wxSIMPLE_BORDER"), (bool) true, false);
    SetPropertyBool(wxT("External implementation"), (bool) true, false);
    if (HasProperty(wxT("wxHSCROLL")))
        SetPropertyBool(wxT("wxHSCROLL"), (bool) false);
    if (HasProperty(wxT("wxVSCROLL")))
        SetPropertyBool(wxT("wxVSCROLL"), (bool) false);

    AddProperty(

        _("A comma-separated list of identifier names of further event sources such as menus. The event handlers for these sources will be defined in this class."),
        wxVariant(wxT(""), wxT("Event sources")));
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();
}

/// Called when the user has changed a property.
wbApplyValue wbForeignCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPanelProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());

    if (prop->GetGroupName() == wxT("window-style"))
    {
        if (recreate && IsVisibleForPlatform())
            RecreateElement();
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbForeignCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString className = GetPropertyString(wxT("Class"));
#if 0
    wxString customStyles = GetPropertyString(wxT("Custom styles"));
    if (!customStyles.IsEmpty())
    {
        if (!styleList.IsEmpty())
            styleList += wxT("|");
        styleList += customStyles;
    }
#endif

    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString idName = MakeScopedIdNameIfIndependent();
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    bool createInSitu = GetPropertyBool(wxT("Create in situ"));
    if (createInSitu)
    {
        str << GenerateCPPNewWindow(thisVariable, className,
            parentVariable + wxT(", ") +
            idName + wxT(", ") +
            posStr + wxT(", ") + szStr + wxT(", ") +
            styleList );        
    }
    else
    {
        wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
        str << wxT("\t");
        if (thisVariable != memberVariableName)
            str << className << wxT("* ");

        str << thisVariable << wxT(" = (") << className << wxT("*) FindWindow(") << idName << wxT(");\n");
        str << wxT("\twxASSERT( ") << thisVariable << wxT(" != NULL );\n");
    }

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbForeignCtrlProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This foreign control");
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" has");

    if (width == -1)
        str << wxT(" default width,");
    else
        str << wxT(" width=") << width << wxT(",");
    if (height == -1)
        str << wxT(" default height.");
    else
        str << wxT(" height=") << height << wxT(".");

    wbConvertTextToHTML(str);
    return str;
}

void wbForeignCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    wbPanelProxy::EnumerateEventHandlers(infos);
}

#if wbUSE_CUSTOM_CONTROLS

IMPLEMENT_DYNAMIC_CLASS(wbCustomCtrlProxy, wbForeignCtrlProxy)

wbCustomCtrlProxy::wbCustomCtrlProxy(const wbCustomCtrlProxy& proxy):
    wbForeignCtrlProxy(proxy)
{
    if (proxy.m_definition)
        m_definition = new wbCustomControlDefinition(*proxy.m_definition);
    else
        m_definition = NULL;
    m_customControlClassName = proxy.m_customControlClassName;

    m_proxyImpl = NULL;

    InitializeFromDefinition();

    if (m_definition && m_definition->m_useExistingBaseClass)
        GetProperties() = proxy.GetProperties();
}

wbCustomCtrlProxy::~wbCustomCtrlProxy()
{
    if (m_definition)
        delete m_definition;
    m_definition = NULL;

    if (m_proxyImpl)
        delete m_proxyImpl;
    m_proxyImpl = NULL;
}

/// Do initialisation: calls AddProperties().
bool wbCustomCtrlProxy::Create(wbProxy* proxy)
{
    CreateBasic(proxy);
    if (m_proxyImpl)
    {
        m_proxyImpl->SetParent(proxy);
#if wbUSE_AUI_SUPPORT
        m_proxyImpl->AllocateAuiName(proxy);
#endif
    }
    else
    {
#if wbUSE_AUI_SUPPORT
        AllocateAuiName(proxy);
#endif
    }

    return true;
}

void wbCustomCtrlProxy::CreateBasic(wbProxy* parent)
{
    if (!m_definition && !m_customControlClassName.IsEmpty())
    {
        InitializeFromDefinition(m_customControlClassName);
    }
    wbForeignCtrlProxy::CreateBasic(parent);
}

void wbCustomCtrlProxy::InitializeFromDefinition(const wxString& defName)
{
    wbCustomControlDefinition* def = wxGetApp().GetCustomControlDefinitions().FindDefinition(defName);
    if (def)
    {
        if (m_definition)
            delete m_definition;

        m_customControlClassName = defName;
        m_definition = new wbCustomControlDefinition(*def);

        InitializeFromDefinition();
    }
}

void wbCustomCtrlProxy::InitializeFromDefinition()
{
    if (!m_proxyImpl && m_definition && m_definition->m_useExistingBaseClass && !m_definition->m_baseClass.IsEmpty())
    {
        wbElementDescription* descr = wxGetApp().GetElementDescriptions().FindDescription(m_definition->m_baseClass);
        if (descr)
        {
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            
            m_proxyImpl = wxDynamicCast(dialogModule->CreateProxyForId(descr->GetId(), NULL), wbWindowProxy);
            m_proxyImpl->SetCompanionProxy(this);
            m_proxyImpl->SetParent(GetParent());

            m_proxyImpl->SetPropertyString(wxT("Class"), m_definition->m_name);
            m_proxyImpl->SetPropertyString(wxT("Base class"), m_definition->m_name);
        }
    }
}

bool wbCustomCtrlProxy::IsContainer() const
{
    if (m_definition)
    {
        if (m_proxyImpl && m_proxyImpl->IsContainer())
            return true;
        else
            return m_definition->m_isContainer;
    }
    else
        return true;
}

/// Returns all the image filenames referenced by this object.
void wbCustomCtrlProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
    if (!m_definition)
        return;

    if (m_proxyImpl)
        m_proxyImpl->EnumerateImageFilenames(filenames, imageType);
    else
        wbWindowProxy::EnumerateImageFilenames(filenames, imageType);

    if (imageType & wbIMAGE_BITMAP)
    {
        size_t i;
        for (i = 0; i < m_definition->GetProperties().GetCount(); i++)
        {
            wbCustomControlProperty* propDefinition = m_definition->GetProperties().GetProperty(i);

            if (propDefinition->m_type == wxT("wxString") && propDefinition->m_editor == wxT("image"))
            {
                wxString bitmapFilename = GetPropertyString(propDefinition->m_name);
                wbAddNonDuplicateString(filenames, bitmapFilename);
            }
        }
    }
}

/// Returns all the include files needed by this object.
void wbCustomCtrlProxy::EnumerateIncludeFilesH(wxArrayString& includes)
{
    if (m_proxyImpl)
        m_proxyImpl->EnumerateIncludeFilesH(includes);
    else
        wbForeignCtrlProxy::EnumerateIncludeFilesH(includes);

    if (m_definition && !m_definition->m_includeFilename.IsEmpty())
    {
        if (includes.Index(m_definition->m_includeFilename) == wxNOT_FOUND)
            includes.Add(m_definition->m_includeFilename);
    }
}

/// Returns all the include files needed by this object.
void wbCustomCtrlProxy::EnumerateIncludeFilesCPP(wxArrayString& includes)
{
    if (m_proxyImpl)
        m_proxyImpl->EnumerateIncludeFilesCPP(includes);
    else
        wbForeignCtrlProxy::EnumerateIncludeFilesCPP(includes);
}

/// Returns the icon name for this proxy
wxString wbCustomCtrlProxy::GetIconName() const
{
    if (m_proxyImpl)
        return m_proxyImpl->GetIconName();
    else
        return wxT("foreign");
}

/// Creates the window.
bool wbCustomCtrlProxy::CreateElement(bool inEditor)
{
    if (m_proxyImpl)
    {
        wxASSERT( m_proxyImpl->GetParent() != NULL );

        return m_proxyImpl->CreateElement(inEditor);
    }
    else
    {
        if (m_window)
            return true;
        
        wxWindow* parent = FindParentWindow();
        if (parent)
        {
            long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
            long exStyle = GetProperties().CombineStyles(wxT("window-style-ex"), GetTargetVersion());
            wxSize sz = GetSize();
            wxPoint pt = GetPosition();
            wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
            
            wbCustomCtrl* win = new wbCustomCtrl(parent, GetSuitableId(inEditor), pt, sz, style);
            m_window = win;
            m_window->SetExtraStyle(m_window->GetExtraStyle() | exStyle);
            
            win->SetProxy(this);
            win->SetBackgroundColour(* wxWHITE);
            win->ResetAppearance();
            HideIfNecessary(inEditor, m_window);
            
            PushMouseHandler(inEditor);
            AddToParentSizer();
            ApplyProperties(false);
        }
        return (m_window != NULL);
    }
}

/// Destroys the window
bool wbCustomCtrlProxy::DestroyElement()
{
    if (m_proxyImpl)
    {
        return m_proxyImpl->DestroyElement();
    }
    else
    {
        return wbForeignCtrlProxy::DestroyElement();
    }
}

/// Returns the associated client window (where controls/subwindows can be created).
wxWindow* wbCustomCtrlProxy::GetClientWindow() const
{
    if (m_proxyImpl)
    {
        return m_proxyImpl->GetClientWindow();
    }
    else
    {
        return wbForeignCtrlProxy::GetClientWindow();
    }
}

/// Returns the associated window
wxWindow* wbCustomCtrlProxy::GetWindow() const
{
    if (m_proxyImpl)
    {
        return m_proxyImpl->GetWindow();
    }
    else
    {
        return wbForeignCtrlProxy::GetWindow();
    }
}

/// Get the proxy that really implements the behaviour. Normally it's
/// 'this', but if we're using a custom control, it might be the implementing
/// proxy.
wbProxy* wbCustomCtrlProxy::GetImplementingProxy()
{
    if (m_proxyImpl)
        return m_proxyImpl;
    else
        return this;
}

/// Resets the pointer to the element (sizer or window)
bool wbCustomCtrlProxy::ResetElement()
{
    if (m_proxyImpl)
    {
        m_proxyImpl->ResetElement();
    }

    return wbForeignCtrlProxy::ResetElement();
}

/// Does the deletion for this object.
void wbCustomCtrlProxy::DoDestroy(bool deleteWindows)
{
    if (m_proxyImpl)
    {
        m_proxyImpl->DoDestroy(deleteWindows);
    }

    wbForeignCtrlProxy::DoDestroy(deleteWindows);
}

/// Adds properties.
void wbCustomCtrlProxy::AddProperties(wbProxy* parent)
{
    if (m_proxyImpl)
    {
        m_proxyImpl->AddProperties(parent);

        if (m_definition)
        {
            m_definition->AddCustomProperties(m_proxyImpl);

            m_proxyImpl->SetPropertyString(wxT("Class"), m_definition->m_name);
            
            m_proxyImpl->SetPropertyString(wxT("Custom arguments"), m_definition->m_customArguments);
            m_proxyImpl->SetPropertyString(wxT("Custom ctor arguments"), m_definition->m_customCtorArguments);            
        }
    }
    else
    {
        AddEssentialWindowProperties(wxT("ID_CUSTOM"), -1, wxT("wxWindow"));
        
        if (m_definition)
            m_definition->AddCustomProperties(this);
        
        AddHelpProperties();
        AddVisualProperties();
        AddVariableProperties();
        
        {
            stPropertyCategory category(wxTRANSLATE("Styles"));
            
            if (m_definition)
                m_definition->AddCustomStyles(this);
            
            AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
                wxDOUBLE_BORDER|wxSUNKEN_BORDER|
                wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
                wxHSCROLL|wxVSCROLL|wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN,
                wxWS_EX_VALIDATE_RECURSIVELY);        
        }
        
        AddSizerItemProperties(parent);
        
#if wbUSE_AUI_SUPPORT
        AddAuiManagerProperties();
#endif
        
        AddProperty(
            
            _("A comma-separated list of identifier names of further event sources such as menus. The event handlers for these sources will be defined in this class."),
            wxVariant(wxT(""), wxT("Event sources")));
        AddCustomArgumentsProperty();
        AddEventSourcesProperty();
        
        long defaultWidth = 100;
        long defaultHeight = 100;
        
        if (m_definition)
        {
            SetPropertyString(wxT("Class"), m_definition->m_name);
            SetPropertyString(wxT("Base class"), m_definition->m_name);
            
            SetPropertyString(wxT("Custom arguments"), m_definition->m_customArguments);
            SetPropertyString(wxT("Custom ctor arguments"), m_definition->m_customCtorArguments);
            
            defaultWidth = m_definition->m_defaultWidth;
            defaultHeight = m_definition->m_defaultHeight;
            
            if (!m_definition->m_borderStyle.IsEmpty() && GetProperties().FindProperty(m_definition->m_borderStyle))
                SetPropertyBool(m_definition->m_borderStyle, (bool) true, false);
        }
        else
        {
            SetPropertyBool(wxT("wxSIMPLE_BORDER"), (bool) true, false);
        }
        
        SetPropertyLong(wxT("Width"), (long) ConvertUnitX(defaultWidth, wbTO_DIALOG, parent), false);
        SetPropertyLong(wxT("Height"), (long) ConvertUnitY(defaultHeight, wbTO_DIALOG, parent), false);  
        
        SetPropertyBool(wxT("External implementation"), (bool) true, false);
        if (HasProperty(wxT("wxHSCROLL")))
            SetPropertyBool(wxT("wxHSCROLL"), (bool) false);
        if (HasProperty(wxT("wxVSCROLL")))
            SetPropertyBool(wxT("wxVSCROLL"), (bool) false);
    }
        
}

/// Called when the user has changed a property.
wbApplyValue wbCustomCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (m_proxyImpl)
    {
        return m_proxyImpl->ApplyProperty(prop, oldValue, recreate);
    }
    else
    {
        if (wbForeignCtrlProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
            return wbOK;
        
        wxString name(prop->GetName());
        
        if (prop->GetGroupName() == wxT("window-style"))
        {
            if (recreate && IsVisibleForPlatform())
                RecreateElement();
            return wbOK;
        }
        
        /// The property change may affect the label, if the label
        /// contains keywords.
        if (recreate && m_window)
            m_window->Refresh();
        
        return wbUNKNOWN;
    }
}

/// Generate C++ code for this element.
wxString wbCustomCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;
        
    if (m_proxyImpl)
    {
        str << m_proxyImpl->GenerateCPPCode(codeStyle);

        // Generate property settings
        if (m_definition)
        {
            wxString thisVariable = m_proxyImpl->GetIdentifierOrMember();
            str << m_definition->GeneratePropertySetting(m_proxyImpl, thisVariable);
        }
    }
    else
    {
        wbWindowProxy* p = (wbWindowProxy*) this;
        
        wxString parentVariable = p->FindSuitableAncestorWindowVariable();
        wxString thisVariable = p->GetIdentifierOrMember();
        wxString styleList = p->GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
        wxString szStr = p->MakeSize(parentVariable);
        wxString posStr = p->MakePosition(parentVariable);
        wxString className = p->GetPropertyString(wxT("Class"));
        
        if (styleList.IsEmpty())
            styleList = wxT("0");
        wxString idName = p->MakeScopedIdNameIfIndependent();
        if (codeStyle & wbCODE_XRC)
            idName = p->MakeXRCId(idName);
        
        bool createInSitu = true;
        if (createInSitu)
        {
            str << p->GenerateCPPNewWindow(thisVariable, className,
                parentVariable + wxT(", ") +
                idName + wxT(", ") +
                posStr + wxT(", ") + szStr + wxT(", ") +
                styleList );        
        }
        else
        {
            wxString memberVariableName = p->GetPropertyString(wxT("Member variable name"));
            str << wxT("\t");
            if (thisVariable != memberVariableName)
                str << className << wxT("* ");
            
            str << thisVariable << wxT(" = (") << className << wxT("*) FindWindow(") << idName << wxT(");\n");
            str << wxT("\twxASSERT( ") << thisVariable << wxT(" != NULL );\n");
        }
        
        // Generate property settings
        if (m_definition)
            str << m_definition->GeneratePropertySetting(this, thisVariable);
        
        str << p->GenerateCPPCodeHelpText(false);
        str << p->GenerateColourSetting(thisVariable);
        str << p->GenerateHiding(thisVariable);
        if (codeStyle & wbCODE_SIZER) str << p->GenerateCPPCodeAddToParent();
        
        // If a child of a toolbar, add to toolbar
        str << p->GenerateCPPCodeAddControl();
    }

    return str;
}

/// Generate the contents of CreateControls()
wxString wbCustomCtrlProxy::GenerateCPPCreateControls(int codeStyle)
{
    // TODO: shouldn't we set some properties here, and if independent, not
    //  set them in GenerateCPPCode?
    if (m_proxyImpl)
        return m_proxyImpl->GenerateCPPCreateControls(codeStyle);
    else
        return wbForeignCtrlProxy::GenerateCPPCreateControls(codeStyle);
}

/// Generate e.g. call to Create() in ctor
void wbCustomCtrlProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
    if (m_proxyImpl)
        m_proxyImpl->GenerateCreationDetails(str, genStyle);
    else
        wbForeignCtrlProxy::GenerateCreationDetails(str, genStyle);
}

/// Make an English description of the control or sizer.
wxString wbCustomCtrlProxy::GetEnglishDescriptionElement()
{
    if (m_proxyImpl)
    {
        return m_proxyImpl->GetEnglishDescriptionElement();
    }
    else
    {
        long width = GetPropertyLong(wxT("Width"));
        long height = GetPropertyLong(wxT("Height"));
        wxString idName = GetPropertyString(wxT("Id name"));
        
        wxString str;
        
        str << wxT("This custom control");
        
        if (!idName.IsEmpty())
            str << wxT(" (") << idName << wxT(")");
        str << wxT(" has");
        
        if (width == -1)
            str << wxT(" default width,");
        else
            str << wxT(" width=") << width << wxT(",");
        if (height == -1)
            str << wxT(" default height.");
        else
            str << wxT(" height=") << height << wxT(".");
        
        wbConvertTextToHTML(str);
        return str;
    }
}

void wbCustomCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    if (m_proxyImpl)
        m_proxyImpl->EnumerateEventHandlers(infos);
    else
        wbForeignCtrlProxy::EnumerateEventHandlers(infos);

    if (m_definition)
        m_definition->EnumerateEventHandlers(this, infos);
}

/// Functions overridden in order to divert to existing control proxy
/// or to the base class. Problem: sometimes the existing control proxy's
/// functions will expect to find a parent, especially if recreating the
/// control. One possibility: each wbProxy has a pointer to a 'companion'
/// proxy, i.e. the real one. If there is no parent, go through the companion
/// instead.

/// Returns the properties
wbProperties& wbCustomCtrlProxy::GetProperties()
{
    if (m_proxyImpl)
        return m_proxyImpl->GetProperties();
    else
        return m_properties;
}

const wbProperties& wbCustomCtrlProxy::GetProperties() const
{
    if (m_proxyImpl)
        return m_proxyImpl->GetProperties();
    else
        return m_properties;
}

/// Get the C++ base class name
wxString wbCustomCtrlProxy::GetCPPBaseClassName()
{
    if (m_proxyImpl)
        return m_proxyImpl->GetCPPBaseClassName();
    else
        return wbForeignCtrlProxy::GetCPPBaseClassName();
}

/// Get the 'default' property to indicate what should be
/// edited when double-clicking.
wxString wbCustomCtrlProxy::GetDefaultProperty()
{
    if (m_proxyImpl)
        return m_proxyImpl->GetDefaultProperty();
    else
        return wbForeignCtrlProxy::GetDefaultProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbCustomCtrlProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    if (m_proxyImpl)        
        m_proxyImpl->EnumerateTranslatableProperties(properties);
    else
        wbForeignCtrlProxy::EnumerateTranslatableProperties(properties);

    if (m_definition)
        m_definition->EnumerateTranslatableProperties(this, properties);
}

/// Each control returns an array of strings, 1 per ctor, that can be used for both
/// declarations and generating the implementation.
wxArrayString wbCustomCtrlProxy::GetCPPConstructors()
{
    if (m_proxyImpl)
        return m_proxyImpl->GetCPPConstructors();
    else
        return wbForeignCtrlProxy::GetCPPConstructors();
}

/// Sets the C++ variable identifier
void wbCustomCtrlProxy::SetIdentifier(const wxString& id)
{
    if (m_proxyImpl)
        m_proxyImpl->SetIdentifier(id);
    else
        wbForeignCtrlProxy::SetIdentifier(id);
}

/// Gets the C++ variable identifier
const wxString& wbCustomCtrlProxy::GetIdentifier() const
{
    if (m_proxyImpl)
        return m_proxyImpl->GetIdentifier();
    else
        return wbForeignCtrlProxy::GetIdentifier();
}

/// Returns the title to be shown in the project tree.
wxString wbCustomCtrlProxy::GetTreeTitle() const
{
    if (m_proxyImpl)
        return m_proxyImpl->GetTreeTitle();
    else
        return wbForeignCtrlProxy::GetTreeTitle();
}

/// Returns the base title (e.g. class, or name) to be prepended
/// to rest of title
wxString wbCustomCtrlProxy::GetBaseTreeTitle() const
{
    if (m_proxyImpl)
        return m_proxyImpl->GetBaseTreeTitle();
    else
        return wbForeignCtrlProxy::GetBaseTreeTitle();
}

/// Sets the title to be shown in the project tree.
void wbCustomCtrlProxy::SetTreeTitle(const wxString& title)
{
    if (m_proxyImpl)
        m_proxyImpl->SetTreeTitle(title);
    else
        wbForeignCtrlProxy::SetTreeTitle(title);
}

/// Sets the properties
void wbCustomCtrlProxy::SetProperties(const wbProperties& prop)
{
    if (m_proxyImpl)
        m_proxyImpl->SetProperties(prop);
    else
        wbForeignCtrlProxy::SetProperties(prop);
}

/// Allows a proxy class to take action after
/// addition of a child
void wbCustomCtrlProxy::OnAddChild(wbProxy* proxy)
{
    if (m_proxyImpl)
        m_proxyImpl->OnAddChild(proxy);
    else
        wbForeignCtrlProxy::OnAddChild(proxy);
}

/// Allows a proxy class to take action after
/// removal of a child
void wbCustomCtrlProxy::OnRemoveChild(wbProxy* proxy, int flags)
{
    if (m_proxyImpl)
        m_proxyImpl->OnRemoveChild(proxy, flags);
    else
        wbForeignCtrlProxy::OnRemoveChild(proxy, flags);
}

/// Allows a proxy class to take action after
/// recreation of a child
void wbCustomCtrlProxy::OnRecreateChild(wbProxy* proxy)
{
    if (m_proxyImpl)
        m_proxyImpl->OnRecreateChild(proxy);
    else
        wbForeignCtrlProxy::OnRecreateChild(proxy);
}


/// Defines an XRC handler for custom control

class WXDLLIMPEXP_XRC wbCustomCtrlXmlHandler : public wxXmlResourceHandler
{
DECLARE_DYNAMIC_CLASS(wbCustomCtrlXmlHandler )
public:
    wbCustomCtrlXmlHandler ();
    virtual wxObject *DoCreateResource();
    virtual bool CanHandle(wxXmlNode *node);
};

void wbInitCustomCtrlHandler(wxXmlResource* res)
{
    res->AddHandler(new wbCustomCtrlXmlHandler);
}

IMPLEMENT_DYNAMIC_CLASS(wbCustomCtrlXmlHandler, wxXmlResourceHandler)

wbCustomCtrlXmlHandler::wbCustomCtrlXmlHandler()
: wxXmlResourceHandler()

{
//    XRC_ADD_STYLE(wxCHK_2STATE);
    AddWindowStyles();
}

wxObject *wbCustomCtrlXmlHandler::DoCreateResource()
{
    XRC_MAKE_INSTANCE(control, wbCustomCtrl)

    control->Create(m_parentAsWindow,
                    GetID(),
                    GetPosition(), GetSize(),
                    GetStyle());
    
    wbCustomControlDefinition* def = wxGetApp().GetCustomControlDefinitions().FindDefinition(m_class);
    if (def)
    {
        // Set the default properties, so the preview is OK

        wbCustomControlDefinition* newDef = new wbCustomControlDefinition(*def);
        control->SetDefinition(newDef, true);

        size_t i;
        for (i = 0; i < newDef->GetProperties().GetCount(); i++)
        {
            wbCustomControlProperty* propDefinition = newDef->GetProperties().GetProperty(i);
            if (propDefinition->m_kind == wbCustomControlPropertyNormal && !propDefinition->m_xrcTag.IsEmpty())
            {
                propDefinition->m_defaultValue = GetText(propDefinition->m_xrcTag);
            }
        }
    }

    SetupWindow(control);

    return control;
}

bool wbCustomCtrlXmlHandler::CanHandle(wxXmlNode *node)
{
    size_t i;
    for (i = 0; i < wxGetApp().GetCustomControlDefinitions().GetCount(); i++)
    {
        wbCustomControlDefinition* def = wxGetApp().GetCustomControlDefinitions().GetDefinition(i);
        if (IsOfClass(node, def->m_name))
            return true;
    }
    return false;
}

#endif

/*
 * wxCalendarCtrl
 */

IMPLEMENT_DYNAMIC_CLASS(wbCalendarCtrlProxy, wbControlProxy)

/// Creates the element.
bool wbCalendarCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxString defaultDateStr = GetPropertyString(wxT("Default date"));
        wxDateTime defaultDate;
        if (!defaultDate.ParseDate(defaultDateStr))
        {
            // defaultDate = wxDateTime::Now();
        }

        wxCalendarCtrl* cal = new wxCalendarCtrl(parent, GetSuitableId(inEditor), defaultDate, pt, sz, style);

        m_window = cal;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Push event handler.
void wbCalendarCtrlProxy::PushMouseHandler(bool inEditor)
{
    if (inEditor)
    {
        if (m_window)
        {
            wxWindowList::Node* node = m_window->GetChildren().GetFirst();
            while (node)
            {
                wxWindow* child = (wxWindow*) node->GetData();
                child->PushEventHandler(new wbProxyEvtHandler(this));
                node = node->GetNext();
            }
        }
    }
    else
    {
        if (m_window)
        {
            wxWindowList::Node* node = m_window->GetChildren().GetFirst();
            while (node)
            {
                wxWindow* child = (wxWindow*) node->GetData();
                child->PushEventHandler(new wbPrototypeEvtHandler(this));
                node = node->GetNext();
            }
        }
    }

    wbControlProxy::PushMouseHandler(inEditor);
}

/// Pop event handler.
void wbCalendarCtrlProxy::PopMouseHandler()
{
    if (m_window)
    {
        wxWindowList::Node* node = m_window->GetChildren().GetFirst();
        while (node)
        {
            wxWindow* child = (wxWindow*) node->GetData();
            child->PopEventHandler(true);
            node = node->GetNext();
        }
    }

    wbControlProxy::PopMouseHandler();
}

/// Adds properties.
void wbCalendarCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_CALCTRL"), -1, wxT("wxCalendarCtrl"));

    AddProperty(

        _("Specifies the default date."),
        wxVariant(wxT(""), wxT("Default date")),
        wxT("multiline") // editor
        );

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(

            _("Show Sunday as the first day in the week."),
            wxVariant((bool) true, wxT("wxCAL_SUNDAY_FIRST")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("first-dow"), // exclusivity group name
            wxCAL_SUNDAY_FIRST);
        
        AddProperty(

            _("Show Monday as the first day in the week."),
            wxVariant((bool) false, wxT("wxCAL_MONDAY_FIRST")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("first-dow"), // exclusivity group name
            wxCAL_MONDAY_FIRST);
        
        AddProperty(

            _("Highlight holidays in the calendar."),
            wxVariant((bool) false, wxT("wxCAL_SHOW_HOLIDAYS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCAL_SHOW_HOLIDAYS);
        
        AddProperty(

            _("Disable the year changing."),
            wxVariant((bool) false, wxT("wxCAL_NO_YEAR_CHANGE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCAL_NO_YEAR_CHANGE );
        
        AddProperty(

            _("Disable the month (and, implicitly, the year) changing."),
            wxVariant((bool) false, wxT("wxCAL_NO_MONTH_CHANGE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCAL_NO_MONTH_CHANGE);
        
        AddProperty(

            _("Show the neighbouring weeks in the previous and next months."),
            wxVariant((bool) false, wxT("wxCAL_SHOW_SURROUNDING_WEEKS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCAL_SHOW_SURROUNDING_WEEKS);
        
        AddProperty(

            _("Use alternative, more compact, style for the month and year selection controls."),
            wxVariant((bool) false, wxT("wxCAL_SEQUENTIAL_MONTH_SELECTION")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCAL_SEQUENTIAL_MONTH_SELECTION);
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    // Calendar control must have default size or layout is buggy
    // SetPropertyLong(wxT("Width"), (long) ConvertUnitX(200, wbTO_DIALOG), false);
    // SetPropertyLong(wxT("Height"), (long) ConvertUnitY(150, wbTO_DIALOG), false);

    SetPropertyBool(wxT("wxSUNKEN_BORDER"), (bool) true, false);
}

/// Called when the user has changed a property.
wbApplyValue wbCalendarCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbControlProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxCalendarCtrl* cal = (wxCalendarCtrl*) m_window;

    wxString name(prop->GetName());

    if (prop->GetName() == wxT("Default date"))
    {
        if (cal)
        {
            wxDateTime dateTime;
            if (!prop->GetVariant().GetString().IsEmpty())
            {
                if (dateTime.ParseDate(prop->GetVariant().GetString()))
                    cal->SetDate(dateTime);
            }
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbCalendarCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    wxString dateTimeStr = GetPropertyString(wxT("Default date"));
    wxDateTime dateTime;
    wxString dateTimeCode;
    if (!dateTime.ParseDate(dateTimeStr))
    {
        // dateTime = wxDateTime::Now();
        dateTimeCode = wxT("wxDateTime()");
    }
    else
    {
        int year = dateTime.GetYear();
        int month = (int) dateTime.GetMonth();
        int day = dateTime.GetDay();
        dateTimeCode << wxT("wxDateTime(") << day << wxT(", (wxDateTime::Month) ") << month << wxT(", ") << year << wxT(")");
    }

    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + dateTimeCode + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);

    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbCalendarCtrlProxy::GetEnglishDescriptionElement()
{
    return wbWindowProxy::GetEnglishDescriptionElement();
}

void wbCalendarCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_CALENDAR_DOUBLECLICKED,
        wxT("wxEVT_CALENDAR_DOUBLECLICKED"),
        wxT("EVT_CALENDAR( %ID%, %FUNCTION% )"),
        wxT("wxCalendarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DoubleClicked"),
        _("This handler is called when a day is double-clicked in the calendar."));

    infos->AddInfo(
        wxEVT_CALENDAR_SEL_CHANGED,
        wxT("wxEVT_CALENDAR_SEL_CHANGED"),
        wxT("EVT_CALENDAR_SEL_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxCalendarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SelChanged"),
        _("This handler is called when the selected date changes."));

    infos->AddInfo(
        wxEVT_CALENDAR_DAY_CHANGED,
        wxT("wxEVT_CALENDAR_DAY_CHANGED"),
        wxT("EVT_CALENDAR_DAY( %ID%, %FUNCTION% )"),
        wxT("wxCalendarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DayChanged"),
        _("This handler is called when the selected day changes."));

    infos->AddInfo(
        wxEVT_CALENDAR_MONTH_CHANGED,
        wxT("wxEVT_CALENDAR_MONTH_CHANGED"),
        wxT("EVT_CALENDAR_MONTH( %ID%, %FUNCTION% )"),
        wxT("wxCalendarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%MonthChanged"),
        _("This handler is called when the selected month changes."));

    infos->AddInfo(
        wxEVT_CALENDAR_YEAR_CHANGED,
        wxT("wxEVT_CALENDAR_YEAR_CHANGED"),
        wxT("EVT_CALENDAR_YEAR( %ID%, %FUNCTION% )"),
        wxT("wxCalendarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%YearChanged"),
        _("This handler is called when the selected year changes."));

    infos->AddInfo(
        wxEVT_CALENDAR_WEEKDAY_CLICKED,
        wxT("wxEVT_CALENDAR_WEEKDAY_CLICKED"),
        wxT("EVT_CALENDAR_WEEKDAY_CLICKED( %ID%, %FUNCTION% )"),
        wxT("wxCalendarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%WeekdayClicked"),
        _("This handler is called when the selected weekday is clicked."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

/*
 * wxGLCanvas
 */

IMPLEMENT_DYNAMIC_CLASS(wbGLCanvasProxy, wbPanelProxy)

/// Creates the element.
bool wbGLCanvasProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();

        m_window = new wbDialogPanel(parent, -1, pt, sz, style);
        ((wbDialogPanel*)m_window)->SetProxy(this);

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbGLCanvasProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_GLCANVAS"), -1, wxT("wxGLCanvas"));
    // TODO: extra arguments for OpenGL attributes

    AddProperty(

        _("Optional name of an array of attributes to pass to the window constructor."),
        wxVariant(wxEmptyString, wxT("Attributes")));

#if !wbUSE_CONTROLDERIVATION
    AddSeparateFileProperties();
#endif

    AddHelpProperties();
    AddVisualProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS/*|wxFULL_REPAINT_ON_RESIZE*/|wxCLIP_CHILDREN);
    }


    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyBool(wxT("wxSUNKEN_BORDER"), (bool) false, false);
#if !wxCHECK_VERSION(2,5,3)
    GetProperties().SetProperty(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent));
    GetProperties().SetProperty(wxT("Height"), (long) ConvertUnitY(80, wbTO_DIALOG, parent));
#endif
}

/// Called when the user has changed a property.
wbApplyValue wbGLCanvasProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPanelProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());

    // TODO: extra arguments for OpenGL attributes
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbGLCanvasProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    wxString attributes = GetPropertyString(wxT("Attributes"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    // TODO: extra arguments for OpenGL attributes
    // Problem: will cause compatibility problems.
    wxString args = parentVariable + wxT(", ") +
        idName + wxT(", NULL, ") + posStr + wxT(", ") + szStr + wxT(", ") +
        styleList;
    if (!attributes.IsEmpty())
    {
        args += wxT(", wxT(\"GLCanvas\"), ");
        args += attributes;
    }

    str << GenerateCPPNewWindow(thisVariable, className, args, NULL, false /* no default ctor so no 2-step */);

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);

    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Generate a constructor for this element
wxString wbGLCanvasProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString idName = GetPropertyString(wxT("Id name"));

    // Use symbols in the declaration rather than action
    // values so they can be replaced in the defines block
    wxString baseSymbolName = MakeIdentifier(className);
    wxString idSymbol = baseSymbolName + wxT("_IDNAME");
    wxString styleSymbol = baseSymbolName + wxT("_STYLE");
    wxString sizeSymbol = baseSymbolName + wxT("_SIZE");
    wxString positionSymbol = baseSymbolName + wxT("_POSITION");
    wxString windowName = wxT("wxT(\"GLCanvas\")");

    // TODO: extra arguments for OpenGL attributes

    wxString str;
    if (isDeclaration)
    {
        // TODO for 2.9: note that Create has different ordering from ctor.
#if 0
        wxGLCanvas::wxGLCanvas(wxWindow *parent,
                       wxWindowID id,
                       const int *attribList,
                       const wxPoint& pos,
                       const wxSize& size,
                       long style,
                       const wxString& name,
                       const wxPalette& palette)
        {
            Init();

            (void)Create(parent, id, pos, size, style, name, attribList, palette);
        }

#endif
        // str << wxT("\t/// Constructors\n");
        str << InstantiateFunctionDeclTemplate(wxT("Constructors"));

        // 2-step constructor: not available in wxGLCanvas
        // str << wxT("\t") << className << wxT("();\n");

        // 1-step constructor
        str << wxT("\t") << className;
        str << wxT("( wxWindow* parent, wxWindowID id = ") << idSymbol << wxT(",");
        str << wxT(" const int *attribs = NULL,"); // NEW but should work for 2.8 as well
        str << wxT(" const wxPoint& pos = ") << positionSymbol << wxT(",");
        str << wxT(" const wxSize& size = ") << sizeSymbol << wxT(",");
        str << wxT(" long style = ") << styleSymbol << wxT(",");
        str << wxT(" const wxString& name = ") << windowName;        
        str <<wxT(" );\n\n");

        // str << wxT("\t/// Creation\n");
        str << InstantiateFunctionDeclTemplate(wxT("Creation"));

        str << wxT("\tbool Create");
        str << wxT("( wxWindow* parent, wxWindowID id = ") << idSymbol << wxT(",");
        str << wxT(" const int *attribs = NULL,"); // NEW but should work for 2.8 as well
        str << wxT(" const wxPoint& pos = ") << positionSymbol << wxT(",");
        str << wxT(" const wxSize& size = ") << sizeSymbol << wxT(",");
        str << wxT(" long style = ") << styleSymbol << wxT(",");
        str << wxT(" const wxString& name = ") << windowName;
        
        str <<wxT(" );\n\n");
    }
    else
    {
        // str << wxT("/*!\n * ") << className << wxT(" constructors\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" constructors"));

        // Default ctor not available in wxGLCanvas
        /*
        str << className << wxT("::") << className << wxT("()\n");
        str << wxT("{\n}\n\n");
        */
        
        str << className << wxT("::") << className;
        str << wxT("( wxWindow* parent, wxWindowID id, const int *attribs, const wxPoint& pos,");
        str << wxT(" const wxSize& size, long style, const wxString& name ):\n");
        str << wxT("  ") << baseClassName << wxT("(parent, id, attribs, pos, size, style, name)\n");
        str << wxT("{\n");
        str << wxT("\tInit();\n");
        str << wxT("\tCreate(parent, id, attribs, pos, size, style, name);\n");
        str << wxT("}\n\n");

        // str << wxT("/*!\n * ") << className << wxT(" creator\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" creator"));
        
        str << wxT("bool ") << className << wxT("::Create") ;
        str << wxT("( wxWindow* parent, wxWindowID id, const int *attribs, const wxPoint& pos,");
        str << wxT(" const wxSize& size, long style, const wxString& name )\n");
        str << wxT("{\n");
#if 0
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member initialisation\n");
        GenerateCustomMemberVariablesInitialisations(str);
        GenerateMemberVariableInitialisation(this, str, 0);
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member initialisation\n\n");
#endif
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" creation\n");       
        GenerateCreationDetails(str, genStyle);
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" creation\n");

        str << wxT("\treturn true;\n");

        str << wxT("}\n\n");
    }
    return str;
}

/// Generate e.g. call to Create() in ctor
void wbGLCanvasProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());

    if (!exStyleList.IsEmpty())
        str << wxT("\tSetExtraStyle(") << exStyleList << wxT(");\n");
    
    if (genStyle & wbCODE_CPP)
    {
        // Don't call create, because we had to do in the constructor (no equivalent full Create
        // in wxGLCanvas)

        // str << wxT("\t") << baseClassName << wxT("::Create( parent, id, pos, size, style );\n\n");
    }
    else
        str << wxT("\tSetParent(parent);\n");
    str << wxT("\tCreateControls();\n");
//    str << GenerateCPPCodeHelpText(false);
//    str << GenerateColourSetting(wxT("this"));

    if (HasTopLevelSizer() && (GetPropertyBool(wxT("Fit to content")) ||
                               GetPropertyBool(wxT("wxADJUST_MINSIZE"))))
    {
        // Test necessary in case XRC, non-top-level window that does nothing
        // in CreateControls
        str << wxT("\tif (GetSizer())\n");
        str << wxT("\t\tGetSizer()->Fit(this);\n");
    }        
}


/// Make an English description of the control or sizer.
wxString wbGLCanvasProxy::GetEnglishDescriptionElement()
{
    return wbWindowProxy::GetEnglishDescriptionElement();
}

#if wbUSE_RICHTEXTCTRL
IMPLEMENT_DYNAMIC_CLASS(wbRichTextCtrlProxy, wbTextCtrlProxy)

/// Creates the element.
bool wbRichTextCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxRichTextCtrl(parent, GetSuitableId(inEditor), wxT(""), pt, sz, style);

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbRichTextCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_RICHTEXTCTRL"), -1, wxT("wxRichTextCtrl"));

    AddProperty(

        _("The initial text for the control."),
        wxVariant(wxT(""), wxT("Initial value")),
        wxT("multiline") // editor
        );

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(
            _("The text will not be user-editable."),
            wxVariant((bool) false, wxT("wxTE_READONLY")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_READONLY);
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxALWAYS_SHOW_SB|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyBool(wxT("wxWANTS_CHARS"), true, false);
    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG, parent), false);
}

/// Returns the names of all translatable properties in this proxy.
void wbRichTextCtrlProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbTextCtrlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Initial value"));
}

/// Called when the user has changed a property.
wbApplyValue wbRichTextCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxRichTextCtrl* textCtrl = (wxRichTextCtrl*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Initial value"))
    {
        if (textCtrl)
            textCtrl->SetValue(ExtractLabel(prop->GetValue()));
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbRichTextCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString defaultText = GetPropertyString(wxT("Initial value"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(defaultText, true) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbRichTextCtrlProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString value = ExtractLabel(GetPropertyString(wxT("Initial value")));
    wxString idName = GetPropertyString(wxT("Id name"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This wxRichTextCtrl");
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" has");

    if (width == -1)
        str << wxT(" default width,");
    else
        str << wxT(" width=") << width << wxT(",");
    if (height == -1)
        str << wxT(" default height.");
    else
        str << wxT(" height=") << height << wxT(".");

    str << wxT(" It's a");
    if (style & wxTE_READONLY)
        str << wxT(" read-only");
    str << wxT(" multi-line control.");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbRichTextCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_TEXT_UPDATED,
        wxT("wxEVT_COMMAND_TEXT_UPDATED"),
        wxT("EVT_TEXT( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%TextUpdated"),
        _("This handler is called when the user types text in the text control."));

    infos->AddInfo(
        wxEVT_COMMAND_TEXT_ENTER,
        wxT("wxEVT_COMMAND_TEXT_ENTER"),
        wxT("EVT_TEXT_ENTER( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Enter"),
        _("This handler is called when the user presses the enter key in the text control."));

    infos->AddInfo(
        wxEVT_COMMAND_TEXT_URL,
        wxT("wxEVT_COMMAND_TEXT_URL"),
        wxT("EVT_TEXT_URL( %ID%, %FUNCTION% )"),
        wxT("wxTextUrlEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ClickUrl"),
        _("This handler is called when the user clicks on a URL in the text control."));

    infos->AddInfo(
        wxEVT_COMMAND_RICHTEXT_CHARACTER,
        wxT("wxEVT_COMMAND_RICHTEXT_CHARACTER"),
        wxT("EVT_RICHTEXT_CHARACTER( %ID%, %FUNCTION% )"),
        wxT("wxRichTextEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Character"),
        _("This handler is called when the user presses a character key."));

    infos->AddInfo(
        wxEVT_COMMAND_RICHTEXT_DELETE,
        wxT("wxEVT_COMMAND_RICHTEXT_DELETE"),
        wxT("EVT_RICHTEXT_DELETE( %ID%, %FUNCTION% )"),
        wxT("wxRichTextEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Delete"),
        _("This handler is called when the user presses the backspace or delete key."));

    infos->AddInfo(
        wxEVT_COMMAND_RICHTEXT_RETURN,
        wxT("wxEVT_COMMAND_RICHTEXT_RETURN"),
        wxT("EVT_RICHTEXT_RETURN( %ID%, %FUNCTION% )"),
        wxT("wxRichTextEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Return"),
        _("This handler is called when the user presses the return key."));

    infos->AddInfo(
        wxEVT_COMMAND_RICHTEXT_STYLE_CHANGED,
        wxT("wxEVT_COMMAND_RICHTEXT_STYLE_CHANGED"),
        wxT("EVT_RICHTEXT_STYLE_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxRichTextEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%StyleChanged"),
        _("This handler is called styling has been applied to the content in the control."));

    infos->AddInfo(
        wxEVT_COMMAND_RICHTEXT_STYLESHEET_CHANGED,
        wxT("wxEVT_COMMAND_RICHTEXT_STYLESHEET_CHANGED"),
        wxT("EVT_RICHTEXT_STYLESHEET_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxRichTextEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%StylesheetChanged"),
        _("This handler is called when the control's stylesheet has changed, for example the user added, edited or deleted a style."));

    infos->AddInfo(
        wxEVT_COMMAND_RICHTEXT_STYLESHEET_REPLACING,
        wxT("wxEVT_COMMAND_RICHTEXT_STYLESHEET_REPLACING"),
        wxT("EVT_RICHTEXT_STYLESHEET_REPLACING( %ID%, %FUNCTION% )"),
        wxT("wxRichTextEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%StylesheetReplacing"),
        _("This handler is called when the control's stylesheet is about to be replaced, for example when a file is loaded into the control."));

    infos->AddInfo(
        wxEVT_COMMAND_RICHTEXT_STYLESHEET_REPLACED,
        wxT("wxEVT_COMMAND_RICHTEXT_STYLESHEET_REPLACED"),
        wxT("EVT_RICHTEXT_STYLESHEET_REPLACED( %ID%, %FUNCTION% )"),
        wxT("wxRichTextEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%StylesheetReplaced"),
        _("This handler is called when the control's stylesheet has been replaced, for example when a file is loaded into the control."));

    infos->AddInfo(
        wxEVT_COMMAND_RICHTEXT_CONTENT_INSERTED,
        wxT("wxEVT_COMMAND_RICHTEXT_CONTENT_INSERTED"),
        wxT("EVT_RICHTEXT_CONTENT_INSERTED( %ID%, %FUNCTION% )"),
        wxT("wxRichTextEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ContentInserted"),
        _("This handler is called when content has been inserted into the control."));

    infos->AddInfo(
        wxEVT_COMMAND_RICHTEXT_CONTENT_DELETED,
        wxT("wxEVT_COMMAND_RICHTEXT_CONTENT_DELETED"),
        wxT("EVT_RICHTEXT_CONTENT_DELETED( %ID%, %FUNCTION% )"),
        wxT("wxRichTextEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ContentDeleted"),
        _("This handler is called when content has been removed from the control."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}
#endif

#if wbUSE_COLLAPSIBLEPANE
IMPLEMENT_DYNAMIC_CLASS(wbCollapsiblePaneProxy, wbControlProxy)

class wbCollapsiblePaneEventHandler: public wxEvtHandler, public wbEditorPanelHelper
{
    DECLARE_CLASS(wbCollapsiblePaneEventHandler)
    DECLARE_EVENT_TABLE()
public:
    wbCollapsiblePaneEventHandler(wbProxy* proxy, wxWindow* win)
    {
        SetProxy(proxy);
        SetWindow(win);
    }

    /// Paint the selection boxes.
    void OnPaint(wxPaintEvent& event)
    {
        wxPaintDC dc(GetWindow());
        GetWindow()->PrepareDC(dc);

        PaintPanel(dc);
    }
};

IMPLEMENT_CLASS(wbCollapsiblePaneEventHandler, wxEvtHandler)
BEGIN_EVENT_TABLE(wbCollapsiblePaneEventHandler, wxEvtHandler)
    EVT_PAINT(wbCollapsiblePaneEventHandler::OnPaint)
END_EVENT_TABLE()

class wbCollapsiblePane: public wxCollapsiblePane, public wbEditorPanelHelper
{
    DECLARE_CLASS(wbCollapsiblePane)
    DECLARE_EVENT_TABLE()
public:
    wbCollapsiblePane(wbCollapsiblePaneProxy* proxy, wxWindow* parent, wxWindowID id,
        const wxString& label, const wxPoint& pos, const wxSize& sz, long style)
    {
        Init();

        m_proxy = proxy;

        wxCollapsiblePane::Create(parent, id, label, pos, sz, style);

        GetPane()->PushEventHandler(new wbCollapsiblePaneEventHandler(proxy, GetPane()));
    }

    ~wbCollapsiblePane()
    {
        if (GetPane() && GetPane()->GetEventHandler() && GetPane()->GetEventHandler()->IsKindOf(CLASSINFO(wbCollapsiblePaneEventHandler)))
        {
            GetPane()->PopEventHandler(true);
        }
    }

    void Init() { SetWindow(this); }

    void OnCollapse(wxCollapsiblePaneEvent& event);

#if 0
    /// Paint the selection boxes. No, we need to do this for the
    /// actual child pane, not the overall collapsible control.
    void OnPaint(wxPaintEvent& event)
    {
        wxPaintDC dc(this);
        PrepareDC(dc);

        PaintPanel(dc);
    }
#endif

    /// Handle size event
    void OnSize(wxSizeEvent& event)
    {
        event.Skip();
    }

    /// Override auto-scrolling
    void HandleOnChildFocus(wxChildFocusEvent& event)
    {
        // Do nothing so we don't scroll unnecessarily
    }

    /// Set focus as per wbDialogPanel
    virtual void SetFocus() { wxWindow::SetFocus(); }

    wbCollapsiblePaneProxy* GetCollapsiblePaneProxy() const { return (wbCollapsiblePaneProxy*) m_proxy; }

    //wbCollapsiblePaneProxy* m_proxy;
};

IMPLEMENT_CLASS(wbCollapsiblePane, wxCollapsiblePane)

BEGIN_EVENT_TABLE(wbCollapsiblePane, wxCollapsiblePane)
    EVT_COLLAPSIBLEPANE_CHANGED(wxID_ANY, wbCollapsiblePane::OnCollapse)

    //EVT_PAINT(wbCollapsiblePane::OnPaint)
    EVT_SIZE(wbCollapsiblePane::OnSize)
    EVT_CHILD_FOCUS(wbCollapsiblePane::HandleOnChildFocus)

END_EVENT_TABLE()

void wbCollapsiblePane::OnCollapse(wxCollapsiblePaneEvent& event)
{
    if (m_proxy)
    {
        m_proxy->FindTopLevelProxy()->GetDocument()->UpdateDialogLayout();
    }
    else
        event.Skip();
}


/// Creates the element.
bool wbCollapsiblePaneProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        if (inEditor)
            style |= wxCP_NO_TLW_RESIZE;

        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxString label = GetPropertyString(wxT("Label"));
        m_window = new wbCollapsiblePane(inEditor ? this : (wbCollapsiblePaneProxy*) NULL, parent, GetSuitableId(inEditor), label, pt, sz, style);

        if (!GetPropertyBool(wxT("Collapsed")))
            ((wxCollapsiblePane*) m_window)->Expand();

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbCollapsiblePaneProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_COLLAPSIBLEPANE"), -1, wxT("wxCollapsiblePane"));

    AddProperty(
        _("The label for the collapsible's pane button."),
        wxVariant(wxT("Label"), wxT("Label")),
        wxT("") // editor
        );

    AddProperty(
        _("Whether the default state is to collapse the pane."),
        wxVariant(true, wxT("Collapsed")),
        wxT("") // editor
        );

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(

            _("The default style (wxTAB_TRAVERSAL | wxNO_BORDER)."),
            wxVariant((bool) true, wxT("wxCP_DEFAULT_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCP_DEFAULT_STYLE);

        AddProperty(

            _("Don't do resizing - handle it in the application."),
            wxVariant((bool) false, wxT("wxCP_NO_TLW_RESIZE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCP_NO_TLW_RESIZE);

        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbCollapsiblePaneProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Label"));
}

/// Called when the user has changed a property.
wbApplyValue wbCollapsiblePaneProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxCollapsiblePane* collPane = (wxCollapsiblePane*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Label"))
    {
        if (collPane)
            collPane->SetLabel(ExtractLabel(prop->GetValue()));
        return wbOK;
    }
    else if (name == wxT("Collapsed"))
    {
        if (collPane)
        {
            if (!prop->GetVariant().GetBool())
                collPane->Expand();
            else
                collPane->Collapse();
        }
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbCollapsiblePaneProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString label = GetPropertyString(wxT("Label"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(label, true) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    if (!GetPropertyBool(wxT("Collapsed")))
        str << wxT("\t") << thisVariable << wxT("->Expand();\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbCollapsiblePaneProxy::GetEnglishDescriptionElement()
{
    return wbWindowProxy::GetEnglishDescriptionElement();
}

/// Enumerate all event handler information
void wbCollapsiblePaneProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_COLLPANE_CHANGED,
        wxT("wxEVT_COMMAND_COLLPANE_CHANGED"),
        wxT("EVT_COLLAPSIBLEPANE_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxCollapsiblePaneEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PaneChanged"),
        _("This handler is called when the user presses the button."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

/// Returns the associated client window (where controls/subwindows can be created).
wxWindow* wbCollapsiblePaneProxy::GetClientWindow() const
{
    if (m_window)
        return ((wxCollapsiblePane*) m_window)->GetPane();
    else
        return NULL;
}

/// Push event handler.
void wbCollapsiblePaneProxy::PushMouseHandler(bool inEditor)
{
    PushMouseHandlerChildren(inEditor);

    // wbControlProxy::PushMouseHandler(inEditor);
}

/// Pop event handler.
void wbCollapsiblePaneProxy::PopMouseHandler()
{
    PopMouseHandlerChildren();

    // wbControlProxy::PopMouseHandler();
}


#endif

#if wbUSE_ANIMATIONCTRL
IMPLEMENT_DYNAMIC_CLASS(wbAnimationCtrlProxy, wbTextCtrlProxy)

/// Creates the element.
bool wbAnimationCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxAnimationCtrl(parent, GetSuitableId(inEditor), wxAnimation(), pt, sz, style);

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbAnimationCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_ANIMATIONCTRL"), -1, wxT("wxAnimationCtrl"));

    AddProperty(

        _("The animation filename."),
        wxVariant(wxT(""), wxT("Animation")),
        wxT("filename") // editor. TODO: animation type
        );

    AddProperty(

        _("The image to be used when the animation is not playing."),
        wxVariant(wxT(""), wxT("Inactive bitmap")),
        wxT("image") // editor
        );

    AddProperty(

        _("Whether to play the animation immediately"),
        wxVariant((bool) true, wxT("Play immediately")),
        wxT("") // editor
        );

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(
            _("The default style: wxNO_BORDER."),
            wxVariant((bool) true, wxT("wxAC_DEFAULT_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAC_DEFAULT_STYLE);
        
        AddProperty(
            _("By default, the control will adjust its size to exactly fit to the size of the animation when SetAnimation is called. If this style flag is given, the control will not change its size."),
            wxVariant((bool) false, wxT("wxAC_NO_AUTORESIZE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAC_NO_AUTORESIZE);
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

//    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent), false);
//    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG, parent), false);
}

/// Returns the names of all translatable properties in this proxy.
void wbAnimationCtrlProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
}

/// Called when the user has changed a property.
wbApplyValue wbAnimationCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxAnimationCtrl* animationCtrl = (wxAnimationCtrl*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Animation"))
    {
        if (animationCtrl)
        {
            wxString filename = prop->GetVariant().GetString();
            if (!filename.IsEmpty() && wxFileExists(filename))
            {
                if (animationCtrl->LoadFile(filename))
                    animationCtrl->Play();
            }
        }

        return wbOK;
    }
    else if (name == wxT("Inactive bitmap"))
    {
        if (animationCtrl)
        {
            wxString filename(prop->GetValue());
            if (!filename.IsEmpty())
            {
                wxBitmap bitmap;
                if (LoadBitmapOrResource(bitmap, filename))
                {
                    animationCtrl->SetInactiveBitmap(bitmap);
                }
            }
        }
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbAnimationCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString filename = GetPropertyString(wxT("Animation"));
    wxString bitmapFilename = GetPropertyString(wxT("Inactive bitmap"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", wxAnimation(), ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    if (!bitmapFilename)
    {
        str << wxT("\twxBitmap ") << thisVariable << wxT("Bitmap(") << GenerateBitmapAssignment(bitmapFilename, this, true) << wxT(");\n");
        str << wxT("\t") << thisVariable << wxT("->SetInactiveBitmap(") << thisVariable << wxT("Bitmap);\n");
    }

    // Load and set animation
    if (!filename.IsEmpty())
    {
        str << wxT("\t") << thisVariable << wxT("->LoadFile(") << GenerateQuotedString(filename, false, true /* no translation */) << wxT(");\n");
        if (GetPropertyBool(wxT("Play immediately")))
        {
            str << wxT("\t") << thisVariable << wxT("->Play();\n");
        }
    }

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbAnimationCtrlProxy::GetEnglishDescriptionElement()
{
    return wbWindowProxy::GetEnglishDescriptionElement();
}

/// Enumerate all event handler information
void wbAnimationCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}
#endif

#if wbUSE_SIMPLEHTMLLISTBOX

IMPLEMENT_DYNAMIC_CLASS(wbHtmlListBoxProxy, wbControlProxy)

/// Creates the element.
bool wbHtmlListBoxProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxSimpleHtmlListBox(parent, GetSuitableId(inEditor), pt, sz,
            0, NULL, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbHtmlListBoxProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_HTMLLISTBOX"), -1, wxT("wxHtmlListBox"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(
            _("The default style: wxSUNKEN_BORDER."),
            wxVariant((bool) true, wxT("wxHLB_DEFAULT_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbox-style"), // exclusivity group name
            wxHLB_DEFAULT_STYLE);
        
        AddProperty(
            _("Specifies a multiple-selection listbox. The user can toggle multiple items on and off."),
            wxVariant((bool) false, wxT("wxHLB_MULTIPLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbox-style"), // exclusivity group name
            wxHLB_MULTIPLE);
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();
}

/// Each control returns an array of strings, 1 per ctor, that can be used for both
/// declarations and generating the implementation.
wxArrayString wbHtmlListBoxProxy::GetCPPConstructors()
{
    // wxHtmlListBox. TODO: ought to be able to specify own arguments, i.e. different class and base class arguments.
    // The built-in one can be the default, with a new property for specifying the Class args
    return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxHLB_DEFAULT_STYLE):\
%BASECLASS%(parent, id, pos, size, style)"));
}

/// Returns the names of all translatable properties in this proxy.
void wbHtmlListBoxProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
}

/// Called when the user has changed a property.
wbApplyValue wbHtmlListBoxProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbHtmlListBoxProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString initialValue = GetPropertyString(wxT("Initial value"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbHtmlListBoxProxy::GetEnglishDescriptionElement()
{
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
    wxString str = wbWindowProxy::GetEnglishDescriptionElement();

    if (style & wxHLB_MULTIPLE)
        str << wxT(" It's a multiple-selection listbox.");

    return str;
}

/// Enumerate all event handler information
void wbHtmlListBoxProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_LISTBOX_SELECTED,
        wxT("wxEVT_COMMAND_LISTBOX_SELECTED"),
        wxT("EVT_LISTBOX( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Selected"),
        _("This handler is called when the user selects an item in the listbox."));
    
    infos->AddInfo(
        wxEVT_COMMAND_LISTBOX_DOUBLECLICKED,
        wxT("wxEVT_COMMAND_LISTBOX_DOUBLECLICKED"),
        wxT("EVT_LISTBOX_DCLICK( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DoubleClicked"),
        _("This handler is called when the user double-clicks an item in the listbox."));

    infos->AddInfo(
        wxEVT_COMMAND_HTML_CELL_CLICKED,
        wxT("wxEVT_COMMAND_HTML_CELL_CLICKED"),
        wxT("EVT_HTML_CELL_CLICKED( %ID%, %FUNCTION% )"),
        wxT("wxHtmlCellEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%CellClicked"),
        _("This handler is called when a wxHtmlCell was clicked."));
    
    infos->AddInfo(
        wxEVT_COMMAND_HTML_CELL_HOVER,
        wxT("wxEVT_COMMAND_HTML_CELL_HOVER"),
        wxT("EVT_HTML_CELL_HOVER( %ID%, %FUNCTION% )"),
        wxT("wxHtmlCellEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%CellHover"),
        _("This handler is called when the mouse passed over a wxHtmlCell."));
    
    infos->AddInfo(
        wxEVT_COMMAND_HTML_LINK_CLICKED,
        wxT("wxEVT_COMMAND_HTML_LINK_CLICKED"),
        wxT("EVT_HTML_LINK_CLICKED( %ID%, %FUNCTION% )"),
        wxT("wxHtmlLinkEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%LinkClicked"),
        _("This handler is called when a wxHtmlCell containing a hyperlink was clicked."));    
    
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

/// Generate essential virtual function declarations
wxString wbHtmlListBoxProxy::GetEssentialCPPVirtualFunctionDeclarations()
{
    wxString str;
    // str << wxT("\t/// Returns the HTML for the given item\n");
    str << InstantiateFunctionDeclTemplate(wxT("Returns the HTML for the given item"));
    str << wxT("\tvirtual wxString OnGetItem(size_t n);\n\n");

    return str;
}

/// Generate essential virtual function implementations
wxString wbHtmlListBoxProxy::GetEssentialCPPVirtualFunctionImplementations()
{
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
    wxString className = GetPropertyString(wxT("Class"));

    wxString str;
    // str << wxT("/*!\n * Returns the HTML for the given item\n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Returns the HTML for the given item"));
    str << wxT("wxString") << functionTypeWhiteSpace << className << wxT("::OnGetItem(size_t n)\n");
    str << wxT("{\n\t// TODO: implement me\n\treturn wxString::Format(wxT(\"Item %d\"), n);\n}\n");

    return str;
}

IMPLEMENT_DYNAMIC_CLASS(wbSimpleHtmlListBoxProxy, wbHtmlListBoxProxy)

/// Creates the element.
bool wbSimpleHtmlListBoxProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxSimpleHtmlListBox(parent, GetSuitableId(inEditor), pt, sz,
            0, NULL, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbSimpleHtmlListBoxProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_SIMPLEHTMLLISTBOX"), -1, wxT("wxSimpleHtmlListBox"));

    AddProperty(

        _("An initial list of strings, separated by the pipe (|) character."),
        wxVariant(wxT(""), wxT("Strings")),
        wxT("stringlist") // editor
        );

    AddProperty(

        _("The initial selection."),
        wxVariant(wxT(""), wxT("Initial value")));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(
            _("The default style: wxSUNKEN_BORDER."),
            wxVariant((bool) true, wxT("wxHLB_DEFAULT_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbox-style"), // exclusivity group name
            wxHLB_DEFAULT_STYLE);
        
        AddProperty(
            _("Specifies a multiple-selection listbox. The user can toggle multiple items on and off."),
            wxVariant((bool) false, wxT("wxHLB_MULTIPLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbox-style"), // exclusivity group name
            wxHLB_MULTIPLE);
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();
}

/// Each control returns an array of strings, 1 per ctor, that can be used for both
/// declarations and generating the implementation.
wxArrayString wbSimpleHtmlListBoxProxy::GetCPPConstructors()
{
    return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxSize& size, const wxArrayString& choices, long style = wxHLB_DEFAULT_STYLE, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, pos, size, choices, style, validator)"));
}

/// Returns the names of all translatable properties in this proxy.
void wbSimpleHtmlListBoxProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbHtmlListBoxProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Initial value"));
    properties.Add(wxT("Strings"));
}

/// Called when the user has changed a property.
wbApplyValue wbSimpleHtmlListBoxProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbHtmlListBoxProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxSimpleHtmlListBox* simpleHtmlListBox = (wxSimpleHtmlListBox*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Strings"))
    {
        wxArrayString strArray;
        SplitStrings(prop->GetValue(), strArray);
        size_t i;
        for (i = 0; i < strArray.GetCount(); i++)
            strArray[i] = ExtractLabel(strArray[i]);
        if (simpleHtmlListBox)
        {
            simpleHtmlListBox->Append(strArray);
            wxString initialValue = ExtractLabel(GetPropertyString(wxT("Initial value")));
            if (!initialValue.IsEmpty() && simpleHtmlListBox->FindString(initialValue) > -1)
                simpleHtmlListBox->SetStringSelection(initialValue);
        }

        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        wxString initialValue = ExtractLabel(prop->GetValue());
        if (simpleHtmlListBox && !initialValue.IsEmpty() && simpleHtmlListBox->FindString(initialValue) >= 0)
        {
            simpleHtmlListBox->SetStringSelection(initialValue);
        }
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbSimpleHtmlListBoxProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString initialValue = GetPropertyString(wxT("Initial value"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    wxArrayString propertiesUsed;

    wxString newWindowCode = GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        GetStringArrayVariable(thisVariable) + wxT(", ") + styleList,
        & propertiesUsed);

    if (propertiesUsed.Index(wxT("%Strings%")) == wxNOT_FOUND)
    {
        wxString items = GetPropertyString(wxT("Strings"));
        str << GenerateStringArray(GetStringArrayVariable(thisVariable), items);
    }

    str << newWindowCode;

    // value may be a symbol/value pair so don't try searching for it
    if (!initialValue.IsEmpty()) // && itemsArray.Index(initialValue) >= 0)
    {
        str << wxT("\t") << thisVariable << wxT("->SetStringSelection(") ;
        str << GenerateQuotedString(initialValue) << wxT(");\n");
    }

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}


#endif

#if wbUSE_COMBOCTRL

IMPLEMENT_DYNAMIC_CLASS(wbComboCtrlProxy, wbComboBoxProxy)

/// Creates the element.
bool wbComboCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxOwnerDrawnComboBox(parent, GetSuitableId(inEditor), wxEmptyString, pt, sz, 0, NULL, style);

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbComboCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_COMBOCTRL"), -1, wxT("wxComboCtrl"));

    AddProperty(

        _("The initial selection."),
        wxVariant(wxT(""), wxT("Initial value")));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(

            _("Only the strings specified as the combobox choices can be selected, it is impossible to select (even from a program) a string which is not in the choices list."),
            wxVariant((bool) false, wxT("wxCB_READONLY")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("combo-style"), // exclusivity group name
            wxCB_READONLY);
        
        AddProperty(

            _("Sorts the entries in the list alphabetically."),
            wxVariant((bool) false, wxT("wxCB_SORT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCB_SORT);
        
        AddProperty(

            _("The control will generate the event wxEVT_COMMAND_TEXT_ENTER (otherwise pressing Enter key is either processed internally by the control or used for navigation between dialog controls). Windows only."),
            wxVariant((bool) false, wxT("wxTE_PROCESS_ENTER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_PROCESS_ENTER);
        
        AddProperty(

            _("Double-clicking triggers a call to popup's OnComboDoubleClick. Actual behaviour is defined by a derived class. For instance, wxOwnerDrawnComboBox will cycle an item. This style only applies if wxCB_READONLY is used as well."),
            wxVariant((bool) false, wxT("wxCC_SPECIAL_DCLICK")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCC_SPECIAL_DCLICK);
        
        AddProperty(

            _("The drop button will behave more like a standard push button."),
            wxVariant((bool) false, wxT("wxCC_STD_BUTTON")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCC_STD_BUTTON);
        
        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbComboCtrlProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Initial value"));
}


/// Called when the user has changed a property.
wbApplyValue wbComboCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());

    wxOwnerDrawnComboBox* comboBox = (wxOwnerDrawnComboBox*) m_window;
    if (name == wxT("Initial value"))
    {
        wxString initialValue = ExtractLabel(prop->GetValue());
        if (comboBox && !initialValue.IsEmpty() && comboBox->FindString(initialValue) >= 0)
        {
            comboBox->SetStringSelection(initialValue);
        }
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbComboCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString initialValue = GetPropertyString(wxT("Initial value"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(initialValue) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +        
        styleList );

    initialValue = ExtractLabel(initialValue);

    // Don't try searching as may be symbol/value pair
    if (!initialValue.IsEmpty()) // && itemsArray.Index(initialValue) >= 0)
    {
        str << wxT("\t") << thisVariable << wxT("->SetStringSelection(") ;
        str << GenerateQuotedString(initialValue) << wxT(");\n");
    }

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbComboCtrlProxy::GetEnglishDescriptionElement()
{
    return wbWindowProxy::GetEnglishDescriptionElement();
}

/// Enumerate all event handler information
void wbComboCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_COMBOBOX_SELECTED,
        wxT("wxEVT_COMMAND_COMBOBOX_SELECTED"),
        wxT("EVT_COMBOBOX( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Selected"),
        _("This handler is called when the user selects an item in the combobox."));
    infos->AddInfo(
        wxEVT_COMMAND_TEXT_UPDATED,
        wxT("wxEVT_COMMAND_TEXT_UPDATED"),
        wxT("EVT_TEXT( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Updated"),
        _("This handler is called when the user types text into the text field of the control."));
    infos->AddInfo(
        wxEVT_COMMAND_TEXT_ENTER,
        wxT("wxEVT_COMMAND_TEXT_ENTER"),
        wxT("EVT_TEXT_ENTER( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Enter"),
        _("This handler is called when the user presses enter in the text field of the control."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

/// Each control returns an array of strings, 1 per ctor, that can be used for both
/// declarations and generating the implementation.
wxArrayString wbComboCtrlProxy::GetCPPConstructors()
{
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& value = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, value, id, pos, size, style)"));
}

IMPLEMENT_DYNAMIC_CLASS(wbOwnerDrawnComboBoxProxy, wbComboCtrlProxy)

/// Creates the element.
bool wbOwnerDrawnComboBoxProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxOwnerDrawnComboBox(parent, GetSuitableId(inEditor), wxEmptyString, pt, sz, 0, NULL, style);

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbOwnerDrawnComboBoxProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_OWNERDRAWNCOMBOCTRL"), -1, wxT("wxOwnerDrawnComboBox"));

    AddProperty(

        _("A list of strings, separated by the pipe (|) character."),
        wxVariant(wxT(""), wxT("Strings")),
        wxT("stringlist") // editor
        );

    AddProperty(

        _("The initial selection."),
        wxVariant(wxT(""), wxT("Initial value")));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(

            _("Only the strings specified as the combobox choices can be selected, it is impossible to select (even from a program) a string which is not in the choices list."),
            wxVariant((bool) false, wxT("wxCB_READONLY")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("combo-style"), // exclusivity group name
            wxCB_READONLY);
        
        AddProperty(

            _("Sorts the entries in the list alphabetically."),
            wxVariant((bool) false, wxT("wxCB_SORT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCB_SORT);
        
        AddProperty(

            _("The control will generate the event wxEVT_COMMAND_TEXT_ENTER (otherwise pressing Enter key is either processed internally by the control or used for navigation between dialog controls). Windows only."),
            wxVariant((bool) false, wxT("wxTE_PROCESS_ENTER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_PROCESS_ENTER);
        
        AddProperty(

            _("Double-clicking triggers a call to popup's OnComboDoubleClick. Actual behaviour is defined by a derived class. For instance, wxOwnerDrawnComboBox will cycle an item. This style only applies if wxCB_READONLY is used as well."),
            wxVariant((bool) false, wxT("wxCC_SPECIAL_DCLICK")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCC_SPECIAL_DCLICK);
        
        AddProperty(

            _("The drop button will behave more like a standard push button."),
            wxVariant((bool) false, wxT("wxCC_STD_BUTTON")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCC_STD_BUTTON);
        
        AddProperty(

            _("Double-clicking cycles item if wxCB_READONLY is also used. Synonymous with wxCC_SPECIAL_DCLICK."),
            wxVariant((bool) false, wxT("wxODCB_DCLICK_CYCLES")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxODCB_DCLICK_CYCLES);
        
        AddProperty(

            _("Control itself is not custom painted using OnDrawItem. Even if this style is not used, writable wxOwnerDrawnComboBox is never custom painted unless SetCustomPaintWidth is called."),
            wxVariant((bool) false, wxT("wxODCB_STD_CONTROL_PAINT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxODCB_STD_CONTROL_PAINT);
        
        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbOwnerDrawnComboBoxProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Strings"));
    properties.Add(wxT("Initial value"));
}


/// Called when the user has changed a property.
wbApplyValue wbOwnerDrawnComboBoxProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbComboCtrlProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());

    wxOwnerDrawnComboBox* comboBox = (wxOwnerDrawnComboBox*) m_window;
    if (name == wxT("Strings"))
    {
        wxArrayString strArray;
        SplitStrings(prop->GetValue(), strArray);
        if (comboBox)
        {
            comboBox->Clear();
#ifdef __WXMSW__
            comboBox->Append(strArray);
#else
            size_t i, len = strArray.GetCount();
            for (i = 0; i < len; i++)
                comboBox->Append(strArray[i]);
#endif
            size_t j;
            for (j = 0; j < strArray.GetCount(); j++)
                strArray[j] = ExtractLabel(strArray[j]);
            wxString initialValue = ExtractLabel(GetPropertyString(wxT("Initial value")));
            if (!initialValue.IsEmpty() && comboBox->FindString(initialValue) > -1)
                comboBox->SetStringSelection(initialValue);
        }

        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        wxString initialValue = ExtractLabel(prop->GetValue());
        if (comboBox && !initialValue.IsEmpty() && comboBox->FindString(initialValue) >= 0)
        {
            comboBox->SetStringSelection(initialValue);
        }
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbOwnerDrawnComboBoxProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString initialValue = GetPropertyString(wxT("Initial value"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    wxArrayString propertiesUsed;

    wxString newWindowCode = GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(initialValue) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        GetStringArrayVariable(thisVariable) + wxT(", ") + styleList,
        & propertiesUsed);

    if (propertiesUsed.Index(wxT("%Strings%")) == wxNOT_FOUND)
    {
        wxString items = GetPropertyString(wxT("Strings"));
        str << GenerateStringArray(GetStringArrayVariable(thisVariable), items);
    }

    str << newWindowCode;

    initialValue = ExtractLabel(initialValue);

    // Don't try searching as may be symbol/value pair
    if (!initialValue.IsEmpty()) // && itemsArray.Index(initialValue) >= 0)
    {
        str << wxT("\t") << thisVariable << wxT("->SetStringSelection(") ;
        str << GenerateQuotedString(initialValue) << wxT(");\n");
    }

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbOwnerDrawnComboBoxProxy::GetEnglishDescriptionElement()
{
    return wbWindowProxy::GetEnglishDescriptionElement();
}

/// Each control returns an array of strings, 1 per ctor, that can be used for both
/// declarations and generating the implementation.
wxArrayString wbOwnerDrawnComboBoxProxy::GetCPPConstructors()
{
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxString& value, const wxSize& size, const wxArrayString& choices, long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, value, pos, size, choices, style, validator)"));
}

/// Generate essential virtual function declarations
wxString wbOwnerDrawnComboBoxProxy::GetEssentialCPPVirtualFunctionDeclarations()
{
    wxString str;
    // str << wxT("\t/// Draws the given item\n");
    str << InstantiateFunctionDeclTemplate(wxT("Draws the given item"));
    str << wxT("\tvirtual void OnDrawItem(wxDC& dc, const wxRect& rect, int item, int flags) const;\n\n");

    // str << wxT("\t/// Draws the given item's background\n");
    str << InstantiateFunctionDeclTemplate(wxT("Draws the given item's background"));
    str << wxT("\tvirtual void OnDrawBackground(wxDC& dc, const wxRect& rect, int item, int flags) const;\n\n");

    // str << wxT("\t/// Measures the given item's height\n");
    str << InstantiateFunctionDeclTemplate(wxT("Measures the given item's height"));
    str << wxT("\tvirtual wxCoord OnMeasureItem(size_t item) const;\n\n");

    // str << wxT("\t/// Measures the given item's width\n");
    str << InstantiateFunctionDeclTemplate(wxT("Measures the given item's width"));
    str << wxT("\tvirtual wxCoord OnMeasureItemWidth(size_t item) const;\n\n");

    return str;
}

/// Generate essential virtual function implementations
wxString wbOwnerDrawnComboBoxProxy::GetEssentialCPPVirtualFunctionImplementations()
{
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
    wxString className = GetPropertyString(wxT("Class"));

    wxString str;
    // str << wxT("/*!\n * Draws the given item\n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Draws the given item"));

    str << wxT("void") << functionTypeWhiteSpace << className << wxT("::OnDrawItem(wxDC& dc, const wxRect& rect, int item, int flags) const\n");
    str << wxT("{\n\t// TODO: implement me\n\twxOwnerDrawnComboBox::OnDrawItem(dc, rect, item, flags);\n}\n");

    // str << wxT("/*!\n * Draws the given item\n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Draws the given item"));

    str << wxT("void") << functionTypeWhiteSpace << className << wxT("::OnDrawBackground(wxDC& dc, const wxRect& rect, int item, int flags) const\n");
    str << wxT("{\n\t// TODO: implement me\n\twxOwnerDrawnComboBox::OnDrawBackground(dc, rect, item, flags);\n}\n");

    // str << wxT("/*!\n * Measures the given item's height\n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Measures the given item's height"));

    str << wxT("wxCoord") << functionTypeWhiteSpace << className << wxT("::OnMeasureItem(size_t WXUNUSED(item)) const\n");
    str << wxT("{\n\t// TODO: implement me\n\treturn -1;\n}\n");

    // str << wxT("/*!\n * Measures the given item's width\n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Measures the given item's width"));

    str << wxT("wxCoord") << functionTypeWhiteSpace << className << wxT("::OnMeasureItemWidth(size_t WXUNUSED(item)) const\n");
    str << wxT("{\n\t// TODO: implement me\n\treturn -1;\n}\n");
    return str;
}

IMPLEMENT_DYNAMIC_CLASS(wbBitmapComboBoxProxy, wbComboCtrlProxy)

/// Creates the element.
bool wbBitmapComboBoxProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxBitmapComboBox(parent, GetSuitableId(inEditor), wxEmptyString, pt, sz, 0, NULL, style);

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbBitmapComboBoxProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_BITMAPCOMBOBOX"), -1, wxT("wxBitmapComboBox"));

    AddProperty(

        _("A list of strings, separated by the pipe (|) character."),
        wxVariant(wxT(""), wxT("Strings")),
        wxT("stringlist") // editor
        );

    AddProperty(

        _("The initial selection."),
        wxVariant(wxT(""), wxT("Initial value")));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(

            _("Only the strings specified as the combobox choices can be selected, it is impossible to select (even from a program) a string which is not in the choices list."),
            wxVariant((bool) false, wxT("wxCB_READONLY")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("combo-style"), // exclusivity group name
            wxCB_READONLY);
        
        AddProperty(

            _("Sorts the entries in the list alphabetically."),
            wxVariant((bool) false, wxT("wxCB_SORT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCB_SORT);
        
        AddProperty(

            _("The control will generate the event wxEVT_COMMAND_TEXT_ENTER (otherwise pressing Enter key is either processed internally by the control or used for navigation between dialog controls). Windows only."),
            wxVariant((bool) false, wxT("wxTE_PROCESS_ENTER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_PROCESS_ENTER);
        
        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbBitmapComboBoxProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Strings"));
    properties.Add(wxT("Initial value"));
}


/// Called when the user has changed a property.
wbApplyValue wbBitmapComboBoxProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbOwnerDrawnComboBoxProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());

    //wxComboBox* comboBox = (wxComboBox*) m_window;

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbBitmapComboBoxProxy::GenerateCPPCode(int codeStyle)
{
    return wbOwnerDrawnComboBoxProxy::GenerateCPPCode(codeStyle);
}

/// Make an English description of the control or sizer.
wxString wbBitmapComboBoxProxy::GetEnglishDescriptionElement()
{
    return wbOwnerDrawnComboBoxProxy::GetEnglishDescriptionElement();
}

/// Each control returns an array of strings, 1 per ctor, that can be used for both
/// declarations and generating the implementation.
wxArrayString wbBitmapComboBoxProxy::GetCPPConstructors()
{
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id, const wxPoint& pos, const wxString& value, const wxSize& size, const wxArrayString& choices, long style = 0, const wxValidator& validator = wxDefaultValidator):\
%BASECLASS%(parent, id, value, pos, size, choices, style, validator)"));
}


#endif

#if wbUSE_HYPERLINKCTRL

IMPLEMENT_DYNAMIC_CLASS(wbHyperlinkCtrlProxy, wbControlProxy)

/// Creates the element.
bool wbHyperlinkCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
        wxString url = GetPropertyString(wxT("URL"));
        wxHyperlinkCtrl* ctrl = new wxHyperlinkCtrl(parent, GetSuitableId(inEditor), label, url, pt, sz, style);
        m_window = ctrl;

        wxColour normalColour = GetPropertyColour(wxT("Normal colour"));
        wxColour visitedColour = GetPropertyColour(wxT("Visited colour"));
        wxColour hoverColour = GetPropertyColour(wxT("Hover colour"));
        if (normalColour.Ok())
            ctrl->SetNormalColour(normalColour);
        if (visitedColour.Ok())
            ctrl->SetVisitedColour(visitedColour);
        if (hoverColour.Ok())
            ctrl->SetHoverColour(hoverColour);

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbHyperlinkCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_HYPERLINKCTRL"), -1, wxT("wxHyperlinkCtrl"));

    AddProperty(
        _("The label."),
        wxVariant(wxT("Label"), wxT("Label")));

    AddProperty(
        _("The URL."),
        wxVariant(wxT(""), wxT("URL")));

    AddProperty(
        _("The colour used to draw the label when the link has never been clicked before (i.e. the link has not been visited) and the mouse is not over the control."),
        wxVariant(wxT(""), wxT("Normal colour")),
        wxT("colour"));

    AddProperty(
        _("The colour used to draw the label when the mouse is not over the control and the link has already been clicked before (i.e. the link has been visited)."),
        wxVariant(wxT(""), wxT("Visited colour")),
        wxT("colour"));

    AddProperty(
        _("The colour used to draw the label of the hyperlink when the mouse is over the control."),
        wxVariant(wxT(""), wxT("Hover colour")),
        wxT("colour"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddProperty(
            _("The default style for wxHyperlinkCtrl: wxNO_BORDER|wxHL_CONTEXTMENU|wxHL_ALIGN_CENTRE."),
            wxVariant((bool) true, wxT("wxHL_DEFAULT_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxHL_DEFAULT_STYLE);
        
        AddProperty(
            _("Aligns the text to the left."),
            wxVariant((bool) false, wxT("wxHL_ALIGN_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("alignment"), // exclusivity group name
            wxHL_ALIGN_LEFT);
        
        AddProperty(
            _("Aligns the text to the right."),
            wxVariant((bool) false, wxT("wxHL_ALIGN_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("alignment"), // exclusivity group name
            wxHL_ALIGN_RIGHT);
        
        AddProperty(
            _("Centres the text."),
            wxVariant((bool) false, wxT("wxHL_ALIGN_CENTRE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("alignment"), // exclusivity group name
            wxHL_ALIGN_CENTRE);
        
        AddProperty(
            _("Pops up a context menu when the hyperlink is right-clicked. The context menu contains a Copy URL menu item which is automatically handled by the hyperlink and which just copies the URL (not the label) to the clipboard."),
            wxVariant((bool) false, wxT("wxHL_CONTEXTMENU")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxHL_CONTEXTMENU);
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

    // SetPropertyBool(wxT("wxNO_BORDER"), (bool) true, false);
}

/// Returns the names of all translatable properties in this proxy.
void wbHyperlinkCtrlProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Label"));
}

/// Called when the user has changed a property.
wbApplyValue wbHyperlinkCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxHyperlinkCtrl* hyperlinkCtrl = (wxHyperlinkCtrl*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Label"))
    {
        if (hyperlinkCtrl)
        {
            hyperlinkCtrl->SetLabel(ExtractLabel(prop->GetValue()));
        }
        return wbOK;
    }
    else if (name == wxT("URL"))
    {
        if (hyperlinkCtrl)
        {
            hyperlinkCtrl->SetURL(prop->GetValue());
        }
        return wbOK;
    }
    else if (name == wxT("Normal colour"))
    {
        if (hyperlinkCtrl && !prop->GetValue().IsEmpty())
        {
            wxColour colour = GetColour(prop->GetValue());
            if (colour.Ok())
                hyperlinkCtrl->SetNormalColour(colour);
        }
        return wbOK;
    }
    else if (name == wxT("Hover colour"))
    {
        if (hyperlinkCtrl && !prop->GetValue().IsEmpty())
        {
            wxColour colour = GetColour(prop->GetValue());
            if (colour.Ok())
                hyperlinkCtrl->SetHoverColour(colour);
        }
        return wbOK;
    }
    else if (name == wxT("Visited colour"))
    {
        if (hyperlinkCtrl && !prop->GetValue().IsEmpty())
        {
            wxColour colour = GetColour(prop->GetValue());
            if (colour.Ok())
                hyperlinkCtrl->SetVisitedColour(colour);
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbHyperlinkCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    if (className == wxT("wxHyperlinkCtrl"))
        className = wxT("wxHyperlinkCtrl");
    wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
    wxString url = GetPropertyString(wxT("URL"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(label) + wxT(", ") + GenerateQuotedString(url, false, true /* no translate */) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") + 
        styleList);

    str << GenerateColourSettingForProperty(thisVariable, wxT("Normal colour"), wxT("SetNormalColour"));
    str << GenerateColourSettingForProperty(thisVariable, wxT("Visited colour"), wxT("SetVisitedColour"));
    str << GenerateColourSettingForProperty(thisVariable, wxT("Hover colour"), wxT("SetHoverColour"));

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbHyperlinkCtrlProxy::GetEnglishDescriptionElement()
{
    return wbWindowProxy::GetEnglishDescriptionElement();
}

void wbHyperlinkCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_HYPERLINK,
        wxT("wxEVT_COMMAND_HYPERLINK"),
        wxT("EVT_HYPERLINK( %ID%, %FUNCTION% )"),
        wxT("wxHyperlinkEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%HyperlinkClicked"),
        _("This handler is called when the URL is clicked."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

#endif
    // wbUSE_HYPERLINKCTRL

#if wbUSE_MEDIACTRL

IMPLEMENT_DYNAMIC_CLASS(wbMediaCtrlProxy, wbControlProxy)

/// Creates the element.
bool wbMediaCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxString filename = ExtractLabel(GetPropertyString(wxT("Filename")));
#if wxUSE_MEDIACTRL
        wxMediaCtrl* ctrl = new wxMediaCtrl(parent, GetSuitableId(inEditor), filename, pt, sz, style);
#else
        wxWindow* ctrl = new wxWindow(parent, GetSuitableId(inEditor), pt, sz, style);
#endif
        m_window = ctrl;

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbMediaCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_MEDIACTRL"), -1, wxT("wxMediaCtrl"));

    AddProperty(
        _("The media filename."),
        wxVariant(wxT(""), wxT("Filename")),
        wxT("filename"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyBool(wxT("wxNO_BORDER"), (bool) true, false);
    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG, parent), false);
}

/// Returns the names of all translatable properties in this proxy.
void wbMediaCtrlProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
}

/// Called when the user has changed a property.
wbApplyValue wbMediaCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());
    if (name == wxT("Filename"))
    {
#if wxUSE_MEDIACTRL
        wxMediaCtrl* mediaCtrl = wxDynamicCast(m_window, wxMediaCtrl);
        if (mediaCtrl && GetPertinentProxy()->GetDocument() && GetProject())
        {
            wxString path = prop->GetValue();

            if (!wxIsAbsolutePath(path))
                path = GetPertinentProxy()->GetDocument()->GetProject()->GetFullPath(path);

            if (wxFileExists(path))
                mediaCtrl->Load(path);
        }
#endif
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbMediaCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    if (className == wxT("wxMediaCtrl"))
        className = wxT("wxMediaCtrl");
    wxString filename = GetPropertyString(wxT("Filename"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(filename, false, true) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") + 
        styleList);

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbMediaCtrlProxy::GetEnglishDescriptionElement()
{
    return wbWindowProxy::GetEnglishDescriptionElement();
}

#if !wxUSE_MEDIACTRL
#define wxEVT_MEDIA_LOADED          1
#define wxEVT_MEDIA_STOP            2
#define wxEVT_MEDIA_FINISHED        3
#define wxEVT_MEDIA_STATECHANGED    4
#define wxEVT_MEDIA_PLAY            5
#define wxEVT_MEDIA_PAUSE           6
#endif

void wbMediaCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_MEDIA_LOADED,
        wxT("wxEVT_MEDIA_LOADED"),
        wxT("EVT_MEDIA_LOADED( %ID%, %FUNCTION% )"),
        wxT("wxMediaEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%MediaLoaded"),
        _("This handler is called when a media control has loaded enough data that it can start playing."));

    infos->AddInfo(
        wxEVT_MEDIA_STOP,
        wxT("wxEVT_MEDIA_STOP"),
        wxT("EVT_MEDIA_STOP( %ID%, %FUNCTION% )"),
        wxT("wxMediaEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%MediaStop"),
        _("This handler is called when a media control has switched to the wxMEDIATSTATE_STOPPED state. You may be able to Veto this event to prevent it from stopping, causing it to continue playing - even if it has reached the end of the media (note that this may not have the desired effect - if you want to loop the media, for example, catch the EVT_MEDIA_FINISHED and play there instead)."));

    infos->AddInfo(
        wxEVT_MEDIA_FINISHED,
        wxT("wxEVT_MEDIA_FINISHED"),
        wxT("EVT_MEDIA_FINISHED( %ID%, %FUNCTION% )"),
        wxT("wxMediaEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%MediaFinished"),
        _("This handler is called when a media control has finished playing its content."));

    infos->AddInfo(
        wxEVT_MEDIA_STATECHANGED,
        wxT("wxEVT_MEDIA_STATECHANGED"),
        wxT("EVT_MEDIA_STATECHANGED( %ID%, %FUNCTION% )"),
        wxT("wxMediaEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%MediaStateChanged"),
        _("This handler is called when a media control has switched its state."));

    infos->AddInfo(
        wxEVT_MEDIA_PLAY,
        wxT("wxEVT_MEDIA_PLAY"),
        wxT("EVT_MEDIA_PLAY( %ID%, %FUNCTION% )"),
        wxT("wxMediaEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%MediaPlay"),
        _("This handler is called when a media control has switched to the wxMEDIASTATE_PLAYING state."));

    infos->AddInfo(
        wxEVT_MEDIA_PAUSE,
        wxT("wxEVT_MEDIA_PAUSE"),
        wxT("EVT_MEDIA_PAUSE( %ID%, %FUNCTION% )"),
        wxT("wxMediaEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%MediaPause"),
        _("This handler is called when a media control has switched to the wxMEDIASTATE_PAUSE state."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

#endif
    // wbUSE_MEDIACTRL

IMPLEMENT_DYNAMIC_CLASS(wbSearchCtrlProxy, wbTextCtrlProxy)

/// Creates the element.
bool wbSearchCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxSearchCtrl(parent, GetSuitableId(inEditor), wxEmptyString, pt, sz, style);

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbSearchCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_SEARCHCTRL"), -1, wxT("wxSearchCtrl"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial text for the control."),
        wxVariant(wxT(""), wxT("Initial value")),
        wxT("multiline") // editor
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The control will generate the message wxEVENT_TYPE_TEXT_ENTER_COMMAND (otherwise pressing <Enter> is either processed internally by the control or used for navigation between dialog controls)."),
            wxVariant((bool) false, wxT("wxTE_PROCESS_ENTER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("multiline"), // exclusivity group name
            wxTE_PROCESS_ENTER));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The control will receive EVT_CHAR messages for TAB pressed - normally, TAB is used for passing to the next control in a dialog instead. For the control created with this style, you can still use Ctrl-Enter to pass to the next control from the keyboard."),
            wxVariant((bool) false, wxT("wxTE_PROCESS_TAB")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_PROCESS_TAB));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("By default, the Windows text control doesn't show the selection when it doesn't have focus - use this style to force it to always show it. It doesn't do anything under other platforms."),
            wxVariant((bool) false, wxT("wxTE_NOHIDESEL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_NOHIDESEL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The text control will be left-justified (the default)."),
            wxVariant((bool) false, wxT("wxTE_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("textctrl-alignment"), // exclusivity group name
            wxTE_LEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The text control will be centre-justified."),
            wxVariant((bool) false, wxT("wxTE_CENTRE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("textctrl-alignment"), // exclusivity group name
            wxTE_CENTRE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The text control will be right-justified."),
            wxVariant((bool) false, wxT("wxTE_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("textctrl-alignment"), // exclusivity group name
            wxTE_RIGHT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("On PocketPC and Smartphone, causes the first letter to be capitalized."),
            wxVariant((bool) false, wxT("wxTE_CAPITALIZE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_CAPITALIZE));

        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbSearchCtrlProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbTextCtrlProxy::EnumerateTranslatableProperties(properties);
    //properties.Add(wxT("Initial value"));
}

/// Called when the user has changed a property.
wbApplyValue wbSearchCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxSearchCtrl* searchCtrl = (wxSearchCtrl*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Initial value"))
    {
        if (searchCtrl)
            searchCtrl->SetValue(ExtractLabel(prop->GetValue()));
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbSearchCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString defaultText = GetPropertyString(wxT("Initial value"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(defaultText, true) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbSearchCtrlProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString value = ExtractLabel(GetPropertyString(wxT("Initial value")));
    wxString idName = GetPropertyString(wxT("Id name"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This wxSearchCtrl");
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" has");

    if (width == -1)
        str << wxT(" default width,");
    else
        str << wxT(" width=") << width << wxT(",");
    if (height == -1)
        str << wxT(" default height.");
    else
        str << wxT(" height=") << height << wxT(".");

    if (style & wxTE_CENTRE)
        str << wxT(" Text will be centred.");
    else if (style & wxTE_RIGHT)
        str << wxT(" Text will be right-justified.");
    else
        str << wxT(" Text will be left-justified.");
    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbSearchCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_SEARCHCTRL_SEARCH_BTN,
        wxT("wxEVT_COMMAND_SEARCHCTRL_SEARCH_BTN"),
        wxT("EVT_SEARCHCTRL_SEARCH_BTN( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SearchButtonClick"),
        _("This handler is called when the user clicks on the search button."));
    infos->AddInfo(
        wxEVT_COMMAND_SEARCHCTRL_CANCEL_BTN,
        wxT("wxEVT_COMMAND_SEARCHCTRL_CANCEL_BTN"),
        wxT("EVT_SEARCHCTRL_CANCEL_BTN( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SearchButtonClick"),
        _("This handler is called when the user clicks on the cancel button."));

    wbTextCtrlProxy::EnumerateEventHandlers(infos);
}
