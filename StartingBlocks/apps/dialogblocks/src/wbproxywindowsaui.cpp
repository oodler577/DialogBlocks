/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxywindowsaui.cpp
// Purpose:     AUI-related code
// Author:      Julian Smart
// Modified by:
// Created:     2007-01-15
// RCS-ID:      $Id: wbproxywindowsaui.cpp,v 1.24 2007/12/21 08:40:46 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#if wbUSE_AUI_SUPPORT
#include "wbproxywindowsaui.h"
#include "wbdocview.h"
#include "wbutils.h"
#include "wbframeemulator.h"
#include "wbproxyframe.h"
#include "wbproxytoolbar.h"
#include "wbmodule.h"

#if wbUSE_AUI_TOOLBAR
#include "wbproxyauitoolbar.h"
#endif

#include "wx/aui/aui.h"

// Recursively call Update on AUI managers
void wbProxy::RecursiveAuiUpdate()
{
    wbWindowProxy* windowProxy = wxDynamicCast(this, wbWindowProxy);
    if (windowProxy)
    {
        if (windowProxy->IsAuiManager() && windowProxy->GetAuiManager())
            windowProxy->GetAuiManager()->Update();
    }

    for (wxObjectList::compatibility_iterator node = GetChildren().GetFirst(); node; node = node->GetNext())
    {
        wbProxy* child = (wbProxy*) node->GetData();
        child->RecursiveAuiUpdate();
    }
}

/// Add AUI manager properties
void wbWindowProxy::AddAuiManagerProperties()
{
    stPropertyCategory category(wxTRANSLATE("AUI"));

    AddProperty(
        _("Check to make this window an AUI manager window."),
        wxVariant((bool) false, wxT("AUI manager")));
}

/// Add AUI child window properties
void wbWindowProxy::AddAuiChildWindowProperties()
{
    if (GetProperties().FindProperty(wxT("AUI name")))
        return;

    stPropertyCategory category(wxTRANSLATE("AUI"));

    wbProperty* prop = NULL;

    AddProperty(
            _("Check this to have the window managed by AUI."),
            wxVariant((bool) true, wxT("AUI managed")));
    
    AddProperty(
            _("Type a unique name for this AUI child window."),
            wxVariant(GetPropertyString(wxT("Id name")), wxT("AUI name")));
    
    AddProperty(
        _("Type a caption for this AUI child window."),
        wxVariant(wxEmptyString, wxT("AUI caption")));
    
    AddProperty(
        _("Whether this window should take on the default properties for a toolbar."),
        wxVariant(false, wxT("AUI toolbar")));
    
    prop = AddProperty(
        _("The docking direction for this AUI child window."),
        wxVariant(wxT("Left"), wxT("AUI direction")),
        wxT("choice"));

    if (prop)
    {
        wxArrayString directions;
        directions.Add(wxT("Left"));
        directions.Add(wxT("Right"));
        directions.Add(wxT("Top"));
        directions.Add(wxT("Bottom"));
        directions.Add(wxT("Centre"));
        prop->SetChoices(directions);
    }
    
    AddProperty(
        _("The layer number for this AUI child window."),
        wxVariant(0, wxT("AUI layer")));
    
    AddProperty(
        _("The row for this AUI child window."),
        wxVariant(0, wxT("AUI row")));
    
    AddProperty(
        _("The position for this AUI child window."),
        wxVariant(0, wxT("AUI position")));

    AddProperty(
        _("Indicates that a pane caption should be visible."),
        wxVariant(false, wxT("AUI caption visible")));

    AddProperty(
        _("Indicates whether a pane can be docked on the left of the frame."),
        wxVariant(true, wxT("AUI left dockable")));

    AddProperty(
        _("Indicates whether a pane can be docked on the right of the frame."),
        wxVariant(true, wxT("AUI right dockable")));

    AddProperty(
        _("Indicates whether a pane can be docked at the top of the frame."),
        wxVariant(true, wxT("AUI top dockable")));

    AddProperty(
        _("Whether the AUI pane can be docked at the bottom of the managed window."),
        wxVariant(true, wxT("AUI bottom dockable")));

/*
    AddProperty(
        _("Specifies that the pane should adopt the default center pane settings. Centre panes usually do not have caption bars. This function provides an easy way of preparing a pane to be displayed in the center dock position."),
        wxVariant(false, wxT("AUI centre pane")));
*/

    AddProperty(
        _("Indicates that a close button should be drawn for the pane."),
        wxVariant(false, wxT("AUI close button")));

/*
    AddProperty(
        _("Specifies that the pane should adopt the default pane settings."),
        wxVariant(false, wxT("AUI default pane")));
*/

    AddProperty(
        _("Indicates whether a pane should be detroyed when it is closed. Normally a pane is simply hidden when the close button is clicked. Setting this to true will cause the window to be destroyed when the user clicks the pane's close button."),
        wxVariant(false, wxT("AUI destroy on close")));
/*
    AddProperty(
        _("Specifies whether a frame can be docked or not. It is the same as specifying top dockable, bottom dockable, left dockable, and right dockable."),
        wxVariant(true, wxT("AUI dockable")));
*/

    AddProperty(
        _("Indicates whether the pane is resizable (it is fixed if false)."),
        wxVariant(true, wxT("AUI resizable")));
#if 0
    AddProperty(
        _("Indicates that a pane should be floated."),
        wxVariant(false, wxT("AUI float")));
#endif

    AddProperty(
        _("Specifies whether the user will be able to undock a pane and turn it into a floating window."),
        wxVariant(false, wxT("AUI floatable")));

    AddProperty(
        _("Indicates that a pane should be hidden."),
        wxVariant(false, wxT("AUI hidden")));

    AddProperty(
        _("Indicates whether a frame can be moved."),
        wxVariant(true, wxT("AUI movable")));

    AddProperty(
        _("Indicates that a border should be drawn for the pane."),
        wxVariant(true, wxT("AUI pane border")));

    AddProperty(
        _("Indicates that a maximize button should be drawn for the pane."),
        wxVariant(false, wxT("AUI maximize button")));

#if 0
    AddProperty(
        _("Indicates that a minimize button should be drawn for the pane. This style is not currently implemented."),
        wxVariant(false, wxT("AUI minimize button")));
#endif

    AddProperty(
        _("Indicates that a pin button should be drawn for the pane."),
        wxVariant(false, wxT("AUI pin button")));

    AddProperty(
        _("Indicates that a gripper should be drawn for the pane."),
        wxVariant(false, wxT("AUI gripper")));

    AddProperty(
        _("Indicates that a gripper should be drawn at the top of the pane."),
        wxVariant(false, wxT("AUI gripper top")));

    AddProperty(
        _("The minimum allowed width for this AUI child window."),
        wxVariant(-1, wxT("AUI min width")));
    
    AddProperty(
        _("The minimum allowed height for this AUI child window."),
        wxVariant(-1, wxT("AUI min height")));
    
    AddProperty(
        _("The maximum allowed width for this AUI child window."),
        wxVariant(-1, wxT("AUI max width")));
    
    AddProperty(
        _("The maximum allowed height for this AUI child window."),
        wxVariant(-1, wxT("AUI max height")));
    
    AddProperty(
        _("The best width for this AUI child window."),
        wxVariant(-1, wxT("AUI best width")));
    
    AddProperty(
        _("The best height for this AUI child window."),
        wxVariant(-1, wxT("AUI best height")));
    
    AddProperty(
        _("Sets the x position of the floating pane."),
        wxVariant(-1, wxT("AUI floating x")));

    AddProperty(
        _("Sets the y position of the floating pane."),
        wxVariant(-1, wxT("AUI floating y")));

    AddProperty(
        _("Sets the width position of the floating pane."),
        wxVariant(-1, wxT("AUI floating width")));

    AddProperty(
        _("Sets the height position of the floating pane."),
        wxVariant(-1, wxT("AUI floating height")));

    // Set the defaults correctly for a toolbar
    if (IsKindOf(CLASSINFO(wbToolBarProxy)))
    {
        SetPropertyBool(wxT("AUI toolbar"), true, false);

        SetAuiToolBarDefaults(true);
    }
}

/// Remove AUI child window properties
void wbWindowProxy::RemoveAuiChildWindowProperties()
{
    GetProperties().DeleteProperty(wxT("AUI name"));
    GetProperties().DeleteProperty(wxT("AUI managed"));
    GetProperties().DeleteProperty(wxT("AUI caption"));
    GetProperties().DeleteProperty(wxT("AUI toolbar"));
    GetProperties().DeleteProperty(wxT("AUI direction"));
    GetProperties().DeleteProperty(wxT("AUI min width"));
    GetProperties().DeleteProperty(wxT("AUI min height"));
    GetProperties().DeleteProperty(wxT("AUI max width"));
    GetProperties().DeleteProperty(wxT("AUI max height"));
    GetProperties().DeleteProperty(wxT("AUI best width"));
    GetProperties().DeleteProperty(wxT("AUI best height"));
    GetProperties().DeleteProperty(wxT("AUI layer"));
    GetProperties().DeleteProperty(wxT("AUI row"));
    GetProperties().DeleteProperty(wxT("AUI position"));
    GetProperties().DeleteProperty(wxT("AUI bottom dockable"));
    GetProperties().DeleteProperty(wxT("AUI caption visible"));
//    GetProperties().DeleteProperty(wxT("AUI centre pane"));
    GetProperties().DeleteProperty(wxT("AUI close button"));
//    GetProperties().DeleteProperty(wxT("AUI default pane"));
    GetProperties().DeleteProperty(wxT("AUI destroy on close"));
//    GetProperties().DeleteProperty(wxT("AUI dockable"));
    GetProperties().DeleteProperty(wxT("AUI resizable"));
    GetProperties().DeleteProperty(wxT("AUI floatable"));
    GetProperties().DeleteProperty(wxT("AUI floating x"));
    GetProperties().DeleteProperty(wxT("AUI floating y"));
    GetProperties().DeleteProperty(wxT("AUI floating width"));
    GetProperties().DeleteProperty(wxT("AUI floating height"));
    GetProperties().DeleteProperty(wxT("AUI gripper"));
    GetProperties().DeleteProperty(wxT("AUI gripper top"));
    GetProperties().DeleteProperty(wxT("AUI hidden"));
    GetProperties().DeleteProperty(wxT("AUI left dockable"));
    GetProperties().DeleteProperty(wxT("AUI maximize button"));
    GetProperties().DeleteProperty(wxT("AUI minimize button"));
    GetProperties().DeleteProperty(wxT("AUI movable"));
    GetProperties().DeleteProperty(wxT("AUI pane border"));
    GetProperties().DeleteProperty(wxT("AUI pin button"));
    GetProperties().DeleteProperty(wxT("AUI right dockable"));
    GetProperties().DeleteProperty(wxT("AUI top dockable"));
}

void wbWindowProxy::SetAuiToolBarDefaults(bool isToolbar)
{
    if (isToolbar)
    {
        SetPropertyString(wxT("AUI direction"), wxT("Top"), false);
        SetPropertyBool(wxT("AUI gripper"), true, false);
        SetPropertyBool(wxT("AUI resizable"), false, false);
        SetPropertyBool(wxT("AUI caption visible"), false, false);
        SetPropertyLong(wxT("AUI layer"), 10, false);

        SetPropertyBool(wxT("wxTB_NODIVIDER"), true, false); // or sizes wrongly
    }
    else
    {
        SetPropertyBool(wxT("AUI gripper"), false, false);
        SetPropertyBool(wxT("AUI resizable"), true, false);
        SetPropertyBool(wxT("AUI caption visible"), false, false);
        SetPropertyLong(wxT("AUI layer"), 0, false);
    }
}

/// Is this window an AUI manager?
bool wbWindowProxy::IsAuiManager() const
{
    return GetPropertyBool(wxT("AUI manager"));
}

/// Is this window an AUI child?
bool wbWindowProxy::IsAuiChild() const
{
    return HasProperty(wxT("AUI name")) && GetPropertyBool(wxT("AUI managed"));
}

/// Get the parent's manager
wxAuiManager* wbWindowProxy::GetParentAuiManager(bool forceCreate)
{
    wbWindowProxy* parentWindowProxy = wxDynamicCast(GetParent(), wbWindowProxy);
    if (parentWindowProxy)
    {
        wbDialogPanel* panel = wxDynamicCast(parentWindowProxy->GetClientWindow(), wbDialogPanel);
        wbPreviewFrame* frame = wxDynamicCast(parentWindowProxy->GetClientWindow(), wbPreviewFrame);
        wbTestingDialog* dialog = wxDynamicCast(parentWindowProxy->GetClientWindow(), wbTestingDialog);
#if wbUSE_NONSCROLLING_PANEL
        wbNonscrollingDialogPanel* nonScrollingPanel = wxDynamicCast(parentWindowProxy->GetClientWindow(), wbNonscrollingDialogPanel);
        if (nonScrollingPanel)
        {
            if (forceCreate && !nonScrollingPanel->GetAuiManager())
                nonScrollingPanel->AuiInit();
            return nonScrollingPanel->GetAuiManager();
        }
#endif
        if (panel)
        {
            if (forceCreate && !panel->GetAuiManager())
                panel->AuiInit();
            return panel->GetAuiManager();
        }
        if (frame)
        {
            if (forceCreate && !frame->GetAuiManager())
                frame->AuiInit();
            return frame->GetAuiManager();
        }
        if (dialog)
        {
            if (forceCreate && !dialog->GetAuiManager())
                dialog->AuiInit();
            return dialog->GetAuiManager();
        }
    }
    return NULL;
}

/// Get this window's manager
wxAuiManager* wbWindowProxy::GetAuiManager(bool forceCreate)
{
    wbDialogPanel* panel = wxDynamicCast(GetClientWindow(), wbDialogPanel);
    wbPreviewFrame* frame = wxDynamicCast(GetClientWindow(), wbPreviewFrame);
    wbTestingDialog* dialog = wxDynamicCast(GetClientWindow(), wbTestingDialog);
#if wbUSE_NONSCROLLING_PANEL
    wbNonscrollingDialogPanel* nonScrollingPanel = wxDynamicCast(GetClientWindow(), wbNonscrollingDialogPanel);
    if (nonScrollingPanel)
    {
        if (forceCreate && !nonScrollingPanel->GetAuiManager())
            nonScrollingPanel->AuiInit();
        
        return nonScrollingPanel->GetAuiManager();
    }
#endif
    if (panel)
    {
        if (forceCreate && !panel->GetAuiManager())
            panel->AuiInit();
        
        return panel->GetAuiManager();
    }
    if (frame)
    {
        if (forceCreate && !frame->GetAuiManager())
            frame->AuiInit();
        
        return frame->GetAuiManager();
    }
    if (dialog)
    {
        if (forceCreate && !dialog->GetAuiManager())
            dialog->AuiInit();
        
        return dialog->GetAuiManager();
    }
    return NULL;
}

/// Add this pane to the parent's AUI manager
bool wbWindowProxy::AddAuiPane()
{
    wxString name = GetPropertyString(wxT("AUI name"));
    if (name.IsEmpty() || !IsAuiChild())
        return false;

    wxAuiManager* manager = GetParentAuiManager(true /* force create */);
    if (manager)
    {
        wxAuiPaneInfo existingInfo = manager->GetPane(name);
        // Already there
        if (existingInfo.name == name)
            return true;

        wxAuiPaneInfo info;
        MakeAuiPaneInfo(info);

        wxWindow* win = GetClientWindow();

        if (win)
        {
            manager->AddPane(win, info);
            // manager->Update();
        }

        return true;
    }
        
    return false;
}

/// Add this pane from the parent's AUI manager
bool wbWindowProxy::RemoveAuiPane()
{
    wxString name = GetPropertyString(wxT("AUI name"));

    wxAuiManager* manager = GetParentAuiManager();
    if (manager && manager->GetManagedWindow())
    {
        if (GetClientWindow())
        {
            manager->DetachPane(GetClientWindow());
        }
    }
    return true;
}

/// Switch this window to or from AUI manager status
bool wbWindowProxy::SwitchAuiManagerStatus(bool isAuiManager)
{
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbWindowProxy* windowProxy = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (windowProxy && !windowProxy->IsKindOf(CLASSINFO(wbMenuBarProxy)) && !windowProxy->IsKindOf(CLASSINFO(wbStatusBarProxy)))
        {
            if (isAuiManager)
            {
                windowProxy->AddAuiChildWindowProperties();
                windowProxy->AllocateAuiName(this);

                windowProxy->SwitchAuiManagedStatus(true);
            }
            else
            {
                windowProxy->SwitchAuiManagedStatus(false);

                windowProxy->RemoveAuiChildWindowProperties();
            }
        }
        node = node->GetNext();
    }
    
    if (isAuiManager)
        AuiInit();
    else
    {
        AuiUninit();

        wbFrameEmulator* frameEmulator = wxDynamicCast(GetWindow(), wbFrameEmulator);
        if (frameEmulator)
            // A DoResize and even RecreateElementHierarchy doesn't do, on Windows
            RedisplayDocument();
    }

    return true;
}

/// Switch this window to or from AUI manager status
bool wbWindowProxy::SwitchAuiManagedStatus(bool isAuiManaged)
{
    if (isAuiManaged)
        AddAuiPane();
    else
        RemoveAuiPane();

    return true;
}

/// Set all the pane properties
bool wbWindowProxy::UpdateAuiPaneProperties()
{
    wxAuiManager* manager = GetParentAuiManager();
    wxString name = GetPropertyString(wxT("AUI name"));
    if (manager && IsAuiChild())
    {
        wxAuiPaneInfo& info = manager->GetPane(name);
        MakeAuiPaneInfo(info);
#if 0
        if (manager->GetManagedWindow())
            manager->Update();
#endif
    }
    return true;
}

/// Update the pane best size in case we changed the size of the window,
/// e.g. added or removed a tool on a toolbar
void wbWindowProxy::UpdateAuiBestSize()
{
    wxAuiManager* manager = GetParentAuiManager();
    wxString name = GetPropertyString(wxT("AUI name"));
    if (manager && IsAuiChild() && m_window)
    {
        wxAuiPaneInfo& info = manager->GetPane(name);
        info.best_size = m_window->GetBestSize();
    }
}

/// Set all the pane properties
bool wbWindowProxy::MakeAuiPaneInfo(wxAuiPaneInfo& info)
{
    if (GetPropertyBool(wxT("AUI toolbar")))
        info.ToolbarPane();

    info.Name(GetPropertyString(wxT("AUI name"))).Caption(GetPropertyString(wxT("AUI caption")));

    wxString direction = GetPropertyString(wxT("AUI direction"));
    int dockDir = 0;

    if (direction == wxT("Left"))
        dockDir = wxAUI_DOCK_LEFT;
    else if (direction == wxT("Right"))
        dockDir = wxAUI_DOCK_RIGHT;
    else if (direction == wxT("Top"))
        dockDir = wxAUI_DOCK_TOP;
    else if (direction == wxT("Bottom"))
        dockDir = wxAUI_DOCK_BOTTOM;
    else if (direction == wxT("Centre"))
        dockDir = wxAUI_DOCK_CENTRE;
    info.Direction(dockDir);

    wxSize minSize = wxSize(GetPropertyLong(wxT("AUI min width")), GetPropertyLong(wxT("AUI min height")));

    if (minSize != wxDefaultSize)
        info.MinSize(minSize);
    else if (GetPropertyBool(wxT("Fit to content")) && HasTopLevelSizer())
    {
        wbSizerProxy* sizerProxy = FindTopLevelSizerProxy();
        if (sizerProxy && sizerProxy->GetSizer())
            info.MinSize(sizerProxy->GetSizer()->GetMinSize());
    }

    info.MaxSize(wxSize(GetPropertyLong(wxT("AUI max width")), GetPropertyLong(wxT("AUI max height"))));

    // Take care not to set this unnecessarily, because it could override calculated best size, e.g.
    // for toolbars.

    wxSize bestSize(GetPropertyLong(wxT("AUI best width")), GetPropertyLong(wxT("AUI best height")));
    if (bestSize != wxDefaultSize)
        info.BestSize(bestSize);

    info.Row(GetPropertyLong(wxT("AUI row")));
    info.Layer(GetPropertyLong(wxT("AUI layer")));
    info.Position(GetPropertyLong(wxT("AUI position")));

    info.BottomDockable(GetPropertyBool(wxT("AUI bottom dockable")));

    info.CaptionVisible(GetPropertyBool(wxT("AUI caption visible")));
    info.CloseButton(GetPropertyBool(wxT("AUI close button")));

    // don't want to apply this in-situ
    // info.DestroyOnClose(GetPropertyBool(wxT("AUI destroy on close")));

    info.Resizable(GetPropertyBool(wxT("AUI resizable")));

    info.Floatable(GetPropertyBool(wxT("AUI floatable")));
    info.FloatingPosition(wxPoint(GetPropertyBool(wxT("AUI floating x")), GetPropertyBool(wxT("AUI floating y"))));
    info.FloatingSize(wxSize(GetPropertyBool(wxT("AUI floating width")), GetPropertyBool(wxT("AUI floating height"))));
    info.Gripper(GetPropertyBool(wxT("AUI gripper")));
    info.GripperTop(GetPropertyBool(wxT("AUI gripper top")));

    if (GetPropertyBool(wxT("AUI hidden")))
        info.Hide();
    else
        info.Show();

    info.LeftDockable(GetPropertyBool(wxT("AUI left dockable")));
    info.MaximizeButton(GetPropertyBool(wxT("AUI maximize button")));
    info.MinimizeButton(GetPropertyBool(wxT("AUI minimize button")));
    info.Movable(GetPropertyBool(wxT("AUI movable")));
    info.PaneBorder(GetPropertyBool(wxT("AUI pane border")));
    info.PinButton(GetPropertyBool(wxT("AUI pin button")));
    info.RightDockable(GetPropertyBool(wxT("AUI right dockable")));
    info.TopDockable(GetPropertyBool(wxT("AUI top dockable")));

    if (info.HasGripper())
    {
        if (IsKindOf(CLASSINFO(wbAuiToolBarProxy)) /* && GetPropertyBool(wxT("wxAUI_TB_GRIPPER")) */)
        {
            // prevent duplicate gripper -- both wxAuiManager and wxAuiToolBar
            // have a gripper control.  The toolbar's built-in gripper
            // meshes better with the look and feel of the control than ours,
            // so turn wxAuiManager's gripper off, and the toolbar's on.

            info.SetFlag(wxAuiPaneInfo::optionGripper, false);
            SetPropertyBool(wxT("wxAUI_TB_GRIPPER"), true, false);
        }
    }

/*
    info.Dockable(GetPropertyBool(wxT("AUI dockable")));
    if (GetPropertyBool(wxT("AUI centre pane")))
        info.CentrePane();
*/

    return true;
}

/// Make a unique AUI name
void wbWindowProxy::AllocateAuiName(wbProxy* parent)
{
    if (parent)
    {
        wxString name;
        int i = 0;
        while (true)
        {
            i ++;
            name = wxString::Format(wxT("Pane%d"), i);
            bool found = false;
            wxObjectList::compatibility_iterator node = parent->GetChildren().GetFirst();
            while (node)
            {
                wbProxy* childProxy = (wbProxy*) node->GetData();
                wxString auiName = childProxy->GetPropertyString(wxT("AUI name"));
                if (name == auiName)
                    found = true;
                
                node = node->GetNext();
            }
            
            if (!found)
                break;
        }
        SetPropertyString(wxT("AUI name"), name, false);
    }
}

/// Initialise and update AUI for the associated window
void wbWindowProxy::AuiInit()
{
    // Try to avoid strange crashes in ProcessPendingEvents, by making sure there are none
    // by the time we've initialised AUI.
    wxGetApp().ProcessPendingEvents();

    wbDialogPanel* panel = wxDynamicCast(GetClientWindow(), wbDialogPanel);
    wbPreviewFrame* frame = wxDynamicCast(GetClientWindow(), wbPreviewFrame);
    wbTestingDialog* dialog = wxDynamicCast(GetClientWindow(), wbTestingDialog);
#if wbUSE_NONSCROLLING_PANEL
    wbNonscrollingDialogPanel* nonScrollingPanel = wxDynamicCast(GetClientWindow(), wbNonscrollingDialogPanel);
    if (nonScrollingPanel)
        nonScrollingPanel->AuiInit();
#endif    
    if (panel)
        panel->AuiInit();

    if (frame)
        frame->AuiInit();

    if (dialog)
        dialog->AuiInit();
}

/// Uninit and remove AUI for the associated window
void wbWindowProxy::AuiUninit()
{
    // Try to avoid strange crashes in ProcessPendingEvents, by making sure there are none
    // by the time we've uninitialised AUI.
    wxGetApp().ProcessPendingEvents();

    wbDialogPanel* panel = wxDynamicCast(GetClientWindow(), wbDialogPanel);
    wbPreviewFrame* frame = wxDynamicCast(GetClientWindow(), wbPreviewFrame);
    wbTestingDialog* dialog = wxDynamicCast(GetClientWindow(), wbTestingDialog);
#if wbUSE_NONSCROLLING_PANEL
    wbNonscrollingDialogPanel* nonScrollingPanel = wxDynamicCast(GetClientWindow(), wbNonscrollingDialogPanel);
    if (nonScrollingPanel)
        nonScrollingPanel->AuiUninit();
#endif

    if (panel)
        panel->AuiUninit();

    if (frame)
        frame->AuiUninit();

    if (dialog)
        dialog->AuiUninit();
}

inline wxString wbBoolToString(bool b)
{
    if (b)
        return wxT("true");
    else
        return wxT("false");
}

/// Generate C++ code for adding child to parent
wxString wbWindowProxy::GenerateCPPCodeAddToParentAui(const wxString& identifier, bool useDummyNames)
{
    wxString str;

    // wxString parentIdentifier = GetParent()->GetIdentifierOrMember();
    wxString parentIdentifier = FindPanelAncestorProxy()->GetIdentifierOrMemberCheckIndependence();
    wxString thisIdentifier = GetIdentifierOrMember();
    if (!identifier.IsEmpty())
        thisIdentifier = identifier;

    str << wxT("\t") << parentIdentifier << wxT("->GetAuiManager().AddPane(") << thisIdentifier << wxT(", wxAuiPaneInfo()\n");
    str << wxT("\t\t");

    // Let's only set those attributes that are non-default

    if (GetPropertyBool(wxT("AUI toolbar")))
        str << wxT(".ToolbarPane()");

    str << wxT(".Name(") << GenerateQuotedString(GetPropertyString(wxT("AUI name")), false, true /* no translate */) << wxT(")");

    if (!GetPropertyString(wxT("AUI caption")).IsEmpty())
        str << wxT(".Caption(") << GenerateQuotedString(GetPropertyString(wxT("AUI caption"))) << wxT(")");

    wxString direction = GetPropertyString(wxT("AUI direction"));
    if (direction != wxT("Left"))
        str << wxT(".") << direction << wxT("()");

    wxSize minSize = wxSize(GetPropertyLong(wxT("AUI min width")), GetPropertyLong(wxT("AUI min height")));
    if (minSize != wxDefaultSize)
        str << wxT(".MinSize(wxSize(") << minSize.x << wxT(", ") << minSize.y << wxT("))");

    wxSize maxSize = wxSize(GetPropertyLong(wxT("AUI max width")), GetPropertyLong(wxT("AUI max height")));
    if (maxSize != wxDefaultSize)
        str << wxT(".MaxSize(wxSize(") << maxSize.x << wxT(", ") << maxSize.y << wxT("))");

    wxSize bestSize = wxSize(GetPropertyLong(wxT("AUI best width")), GetPropertyLong(wxT("AUI best height")));
    if (bestSize != wxDefaultSize)
        str << wxT(".BestSize(wxSize(") << bestSize.x << wxT(", ") << bestSize.y << wxT("))");

    if (GetPropertyLong(wxT("AUI row")) != 0)
        str << wxT(".Row(") << GetPropertyLong(wxT("AUI row")) << wxT(")");

    if (GetPropertyLong(wxT("AUI layer")) != 0)
        str << wxT(".Layer(") << GetPropertyLong(wxT("AUI layer")) << wxT(")");

    if (GetPropertyLong(wxT("AUI position")) != 0)
        str << wxT(".Position(") << GetPropertyLong(wxT("AUI position")) << wxT(")");

    bool leftDockable = GetPropertyBool(wxT("AUI left dockable"));
    bool bottomDockable = GetPropertyBool(wxT("AUI bottom dockable"));
    bool rightDockable = GetPropertyBool(wxT("AUI right dockable"));
    bool topDockable = GetPropertyBool(wxT("AUI top dockable"));

    if (leftDockable && bottomDockable && rightDockable && topDockable)
    {
        // Nothing, it's the default
    }
    else if (!leftDockable && !bottomDockable && !rightDockable && !topDockable)
    {
        str << wxT(".Dockable(false)");
    }
    else
    {
        if (!leftDockable)
            str << wxT(".LeftDockable(false)");
        if (!rightDockable)
            str << wxT(".RightDockable(false)");
        if (!topDockable)
            str << wxT(".TopDockable(false)");
        if (!bottomDockable)
            str << wxT(".BottomDockable(false)");
    }

    if (!GetPropertyBool(wxT("AUI caption visible")))
        str << wxT(".CaptionVisible(") << wbBoolToString(GetPropertyBool(wxT("AUI caption visible"))) << wxT(")");

    if (!GetPropertyBool(wxT("AUI close button")))
        str << wxT(".CloseButton(") << wbBoolToString(GetPropertyBool(wxT("AUI close button"))) << wxT(")");

    str << wxT(".DestroyOnClose(") << wbBoolToString(GetPropertyBool(wxT("AUI destroy on close"))) << wxT(")");

    str << wxT(".Resizable(") << wbBoolToString(GetPropertyBool(wxT("AUI resizable"))) << wxT(")");

    if (!GetPropertyBool(wxT("AUI floatable")))
        str << wxT(".Floatable(") << wbBoolToString(GetPropertyBool(wxT("AUI floatable"))) << wxT(")");

    wxPoint floatingPos = wxPoint(GetPropertyLong(wxT("AUI floating x")), GetPropertyLong(wxT("AUI floating y")));
    if (floatingPos != wxDefaultPosition)
        str << wxT(".FloatingPosition(wxPoint(") << floatingPos.x << wxT(", ") << floatingPos.y << wxT("))");

    wxSize floatingSize = wxSize(GetPropertyLong(wxT("AUI floating width")), GetPropertyLong(wxT("AUI floating height")));
    if (floatingSize != wxDefaultSize)
        str << wxT(".FloatingSize(wxSize(") << floatingSize.x << wxT(", ") << floatingSize.y << wxT("))");

    if (GetPropertyBool(wxT("AUI gripper")))
        str << wxT(".Gripper(") << wbBoolToString(GetPropertyBool(wxT("AUI gripper"))) << wxT(")");

    if (GetPropertyBool(wxT("AUI gripper top")))
        str << wxT(".GripperTop(") << wbBoolToString(GetPropertyBool(wxT("AUI gripper top"))) << wxT(")");

    if (GetPropertyBool(wxT("AUI hidden")))
        str << wxT(".Hide()");

    if (GetPropertyBool(wxT("AUI maximize button")))
        str << wxT(".MaximizeButton(") << wbBoolToString(GetPropertyBool(wxT("AUI maximize button"))) << wxT(")");

    if (GetPropertyBool(wxT("AUI minimize button")))
        str << wxT(".MinimizeButton(") << wbBoolToString(GetPropertyBool(wxT("AUI minimize button"))) << wxT(")");

    if (!GetPropertyBool(wxT("AUI movable")))
        str << wxT(".Movable(") << wbBoolToString(GetPropertyBool(wxT("AUI movable"))) << wxT(")");

    if (!GetPropertyBool(wxT("AUI pane border")))
        str << wxT(".PaneBorder(") << wbBoolToString(GetPropertyBool(wxT("AUI pane border"))) << wxT(")");

    if (GetPropertyBool(wxT("AUI pin button")))
        str << wxT(".PinButton(") << wbBoolToString(GetPropertyBool(wxT("AUI pin button"))) << wxT(")");

/*
    if (GetPropertyBool(wxT("AUI default pane")))
        str << wxT(".DefaultPane()");
    str << wxT(".Dockable(") << wbBoolToString(GetPropertyBool(wxT("AUI dockable"))) << wxT(")");

    if (GetPropertyBool(wxT("AUI centre pane")))
    {
        str << wxT(".CentrePane()");
    }
*/
    str << wxT(");\n");

    return str;
}

/// Generate C++ code for initialising manager
wxString wbWindowProxy::GenerateCPPCodeInitAui()
{
    wxString str;

    if (IsAuiManager())
    {
        str << wxT("\tGetAuiManager().SetManagedWindow(this);\n\n");
    }

    return str;
}

/// Generate C++ code for initialising manager
wxString wbWindowProxy::GenerateCPPCodeUpdateAui()
{
    wxString str;

    if (IsAuiManager())
    {
        str << wxT("\tGetAuiManager().Update();\n\n");
    }

    return str;
}

/// Generate C++ code for uninitialising manager
wxString wbWindowProxy::GenerateCPPCodeUninitAui()
{
    wxString str;

    if (IsAuiManager())
    {
        str << wxT("\tGetAuiManager().UnInit();\n");
    }

    return str;
}

class wbAuiNotebook : public wxAuiNotebook
{
    DECLARE_CLASS(wbAuiNotebook)
    DECLARE_EVENT_TABLE()
public:

    wbAuiNotebook();
    wbAuiNotebook(wxWindow* parent,
                  wxWindowID id = wxID_ANY,
                  const wxPoint& pos = wxDefaultPosition,
                  const wxSize& size = wxDefaultSize,
                  long style = wxAUI_NB_DEFAULT_STYLE);

    bool Create(wxWindow* parent,
                wxWindowID id = wxID_ANY,
                const wxPoint& pos = wxDefaultPosition,
                const wxSize& size = wxDefaultSize,
                long style = 0);

    void SetProxy(wbProxy* proxy) { m_proxy = proxy; }
    wbProxy* GetProxy() const { return m_proxy; }

    void OnPageChanged(wxAuiNotebookEvent& event);

    bool    m_dontUpdate;
protected:
    wbProxy* m_proxy;
};
                
IMPLEMENT_CLASS(wbAuiNotebook, wxAuiNotebook)

BEGIN_EVENT_TABLE(wbAuiNotebook, wxAuiNotebook)
    EVT_AUINOTEBOOK_PAGE_CHANGED(-1, wbAuiNotebook::OnPageChanged)
END_EVENT_TABLE()

wbAuiNotebook::wbAuiNotebook()
{
    m_proxy = NULL;
    m_dontUpdate = false;
}

wbAuiNotebook::wbAuiNotebook(wxWindow *parent,
                             wxWindowID id,
                             const wxPoint& pos,
                             const wxSize& size,
                             long style)
{
    m_proxy = NULL;
    m_dontUpdate = false;

    Create(parent, id, pos, size, style);
}

bool wbAuiNotebook::Create(wxWindow* parent,
                           wxWindowID id,
                           const wxPoint& pos,
                           const wxSize& size,
                           long style)
{
    if (!wxAuiNotebook::Create(parent, id, pos, size, style))
        return false;

    return true;
}

void wbAuiNotebook::OnPageChanged(wxAuiNotebookEvent& event)
{
    if (event.GetId() != GetId())
        event.Skip();
    else
    {
        if (m_dontUpdate)
            return;

        wxWindow* page = GetPage(event.GetSelection());
        if (m_proxy && page)
        {
            wxObjectList::compatibility_iterator node = m_proxy->GetChildren().GetFirst();
            while (node)
            {
                wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
                if (child && (child->GetWindow() == page) && (child->GetPertinentProxy()->GetDocument() && child->GetPertinentProxy()->GetDocument() != pmGetProjectManager().GetSelectedDocument()))
                {
                    wbDialogDocument* childDoc = child->GetPertinentProxy()->GetDocument();
                    pmDocument* doc = childDoc->GetViewableDocument();
                    if (doc == childDoc)
                        childDoc = NULL;

                    pmGetProjectManager().ShowDocument(doc, true, childDoc);
                    break;
                }
                node = node->GetNext();
            }
        }
    }
}


IMPLEMENT_DYNAMIC_CLASS(wbAuiNotebookProxy, wbNotebookProxy)

/// Destroys the sizer.
bool wbAuiNotebookProxy::DestroyElement()
{
    if (m_window)
    {
        wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
        if (dialogDoc)
        {
            wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
            if (view && view->GetDialogScrolledWindow()->GetDialogPanel() == m_window)
            {
                view->GetDialogScrolledWindow()->SetDialogPanel(NULL);
            }
        }

#if wbUSE_AUI_SUPPORT
        if (IsAuiChild())
            RemoveAuiPane();
#endif
        
        wbSizerProxy* parentSizerProxy = wxDynamicCast(m_parent, wbSizerProxy);

        if (parentSizerProxy && parentSizerProxy->GetSizer())
        {
#if 1 // wxCHECK_VERSION(2,9,0)
            parentSizerProxy->GetSizer()->Detach(m_window);
#else
            parentSizerProxy->GetSizer()->Remove(m_window);
#endif
        }
        PopMouseHandler();

        wxWindow* win = m_window;

        bool alreadyDestroyed = false;

        // Before the window is actually destroyed, remove
        // it from e.g. a wxNotebook or wxToolBar parent.
        if (GetParent())
            alreadyDestroyed = GetParent()->OnRemoveChildWindowFromParent(GetPertinentProxy());

        m_window = NULL;

        if (!alreadyDestroyed)
            win->Destroy();
#if 0
        wxWindow* win = m_window;
        m_window = NULL;

        wbBookCtrlProxy* parentNotebookProxy = wxDynamicCast(m_parent, wbBookCtrlProxy);
        if (parentNotebookProxy && parentNotebookProxy->GetWindow() && parentNotebookProxy->GetWindow()->IsShown())
        {
            parentNotebookProxy->Reinitialise(inEditor, false); // don't create windows on demand
        }

        win->Destroy();
#endif
    }

    // Image list not used for wxAuiNotebook
    wxASSERT ( m_imageList == NULL );
#if 0
    if (m_imageList)
    {
        delete m_imageList;
        m_imageList = NULL;
    }
#endif
    return true;
}

/// Creates the element.
bool wbAuiNotebookProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wbAuiNotebook* notebook = new wbAuiNotebook(parent, -1, pt, sz, style);
        if (inEditor)
            notebook->SetProxy(this);

        m_window = notebook;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        Reinitialise(inEditor);

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbAuiNotebookProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_AUINOTEBOOK"), -1, wxT("wxAuiNotebook"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies the default style, defined as wxAUI_NB_TOP|wxAUI_NB_TAB_SPLIT|wxAUI_NB_TAB_MOVE|wxAUI_NB_SCROLL_BUTTONS|wxAUI_NB_CLOSE_ON_ACTIVE_TAB."),
            wxVariant((bool) true, wxT("wxAUI_NB_DEFAULT_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxAUI_NB_DEFAULT_STYLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the top of the notebook."),
            wxVariant((bool) true, wxT("wxAUI_NB_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxAUI_NB_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Place tabs along the bottom of the notebook."),
            wxVariant((bool) false, wxT("wxAUI_NB_BOTTOM")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("notebook-tab-placement"), // exclusivity group name
            wxAUI_NB_BOTTOM));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Allows the tab control to be split by dragging a tab."),
            wxVariant((bool) false, wxT("wxAUI_NB_TAB_SPLIT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_NB_TAB_SPLIT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Allows a tab to be moved horizontally by dragging."),
            wxVariant((bool) false, wxT("wxAUI_NB_TAB_MOVE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_NB_TAB_MOVE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Allows a tab to be moved to another tab control."),
            wxVariant((bool) false, wxT("wxAUI_NB_TAB_EXTERNAL_MOVE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_NB_TAB_EXTERNAL_MOVE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("With this style, all tabs have the same width."),
            wxVariant((bool) false, wxT("wxAUI_NB_TAB_FIXED_WIDTH")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_NB_TAB_FIXED_WIDTH));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("With this style, left and right scroll buttons are displayed."),
            wxVariant((bool) false, wxT("wxAUI_NB_SCROLL_BUTTONS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_NB_SCROLL_BUTTONS));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("With this style, a drop-down list of windows is available."),
            wxVariant((bool) false, wxT("wxAUI_NB_WINDOWLIST_BUTTON")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_NB_WINDOWLIST_BUTTON));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("With this style, a close button is available on the tab bar. "),
            wxVariant((bool) false, wxT("wxAUI_NB_CLOSE_BUTTON")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_NB_CLOSE_BUTTON));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("With this style, the close button is visible on the active tab."),
            wxVariant((bool) false, wxT("wxAUI_NB_CLOSE_ON_ACTIVE_TAB")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_NB_CLOSE_ON_ACTIVE_TAB));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("With this style, the close button is visible on all tabs."),
            wxVariant((bool) false, wxT("wxAUI_NB_CLOSE_ON_ALL_TABS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_NB_CLOSE_ON_ALL_TABS));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

/// Called when the user has changed a property.
wbApplyValue wbAuiNotebookProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbNotebookProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    // wxString name(prop->GetName());    

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbAuiNotebookProxy::GenerateCPPCode(int codeStyle)
{
    wxString targetVersion = GetTargetVersion();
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

    str << GenerateHiding(thisVariable);

    if (!IsIndependent())
    {
        str << GenerateCPPCodeHelpText(false);
        str << GenerateColourSetting(thisVariable);
        
        wbAddBlankLine(str);

        str << GenerateCPPChildren(thisVariable, codeStyle);
    }

    if (codeStyle & wbCODE_SIZER)
    {
        str << GenerateCPPCodeAddToParent();
    }

    wbAddBlankLine(str);

    return str;
}

/// Helper for C++ generation
wxString wbAuiNotebookProxy::GenerateCPPChildren(const wxString& parentVariable, int codeStyle)
{
    wxString str;

    // Create child elements if we have any
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child)
        {
            str << child->GenerateCPPCodeRecursively(codeStyle);

            str << child->GeneratePlatformConditionStart(false);

            wxString tabName = child->GetPropertyString(wxT("Tab label"));
            wxString tabIcon = child->GetPropertyString(wxT("Tab icon"));
            wxString childVariable = child->GetIdentifierOrMember();

            if (!tabIcon.IsEmpty())
            {
                str << wxT("\twxBitmap ") << childVariable << wxT("Bitmap(") << GenerateBitmapAssignment(tabIcon, child, true) << wxT(");\n");
                str << wxT("\t") << parentVariable << wxT("->AddPage(") << childVariable << wxT(", ") << GenerateQuotedString(tabName) << wxT(", false, ") << childVariable << wxT("Bitmap);\n");
            }
            else
                str << wxT("\t") << parentVariable << wxT("->AddPage(") << childVariable << wxT(", ") << GenerateQuotedString(tabName) << wxT(", false);\n");

            str << child->GeneratePlatformConditionEnd(false);
            wbAddBlankLine(str);
        }
        node = node->GetNext();
    }

    return str;
}

void wbAuiNotebookProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_PAGE_CLOSED,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_PAGE_CLOSED"),
        wxT("EVT_AUINOTEBOOK_PAGE_CLOSED( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageClosed"),
        _("This handler is called after a page has been closed."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_PAGE_CLOSE,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_PAGE_CLOSE"),
        wxT("EVT_AUINOTEBOOK_PAGE_CLOSE( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageClosed"),
        _("This handler is called when a page is closed. Call event.Veto() from your handler to stop the page from being closed."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_PAGE_CHANGED,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_PAGE_CHANGED"),
        wxT("EVT_AUINOTEBOOK_PAGE_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanged"),
        _("This handler is called when the page changes."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_PAGE_CHANGING,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_PAGE_CHANGING"),
        wxT("EVT_AUINOTEBOOK_PAGE_CHANGING( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanging"),
        _("This handler is called when the page is about to change. You can veto the page change by calling Veto()."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_BUTTON,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_BUTTON"),
        wxT("EVT_AUINOTEBOOK_BUTTON( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Button"),
        _("This handler is called when a button is pressed on the notebook."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_TAB_MIDDLE_DOWN,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_TAB_MIDDLE_DOWN"),
        wxT("EVT_AUINOTEBOOK_TAB_MIDDLE_DOWN( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%TabMiddleDown"),
        _("This handler is called when the middle button is pressed on a tab."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_TAB_MIDDLE_UP,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_TAB_MIDDLE_UP"),
        wxT("EVT_AUINOTEBOOK_TAB_MIDDLE_UP( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%TabMiddleUp"),
        _("This handler is called when the middle button is released on a tab."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_TAB_RIGHT_DOWN,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_TAB_RIGHT_DOWN"),
        wxT("EVT_AUINOTEBOOK_TAB_RIGHT_DOWN( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%TabRightDown"),
        _("This handler is called when the right button is pressed on a tab."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_TAB_RIGHT_UP,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_TAB_RIGHT_UP"),
        wxT("EVT_AUINOTEBOOK_TAB_RIGHT_UP( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%TabRightUp"),
        _("This handler is called when the right button is released on a tab."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_ALLOW_DND,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_ALLOW_DND"),
        wxT("EVT_AUINOTEBOOK_ALLOW_DND( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%AllowDnd"),
        _("This handler is called to give the application the opportunity to veto page drag and drop. Call event.Allow() in your handler to allow dragging."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_BEGIN_DRAG,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_BEGIN_DRAG"),
        wxT("EVT_AUINOTEBOOK_BEGIN_DRAG( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%BeginDrag"),
        _("This handler is called when the user starts to drag a page."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_END_DRAG,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_END_DRAG"),
        wxT("EVT_AUINOTEBOOK_END_DRAG( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%EndDrag"),
        _("This handler is called when a page drag operation ends."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_DRAG_DONE,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_DRAG_DONE"),
        wxT("EVT_AUINOTEBOOK_DRAG_DONE( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DragDone"),
        _("This handler is called when a drag operation has been completed."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_DRAG_MOTION,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_DRAG_MOTION"),
        wxT("EVT_AUINOTEBOOK_DRAG_MOTION( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DragMotion"),
        _("This handler is called during a page drag operation."));

    infos->AddInfo(
        wxEVT_COMMAND_AUINOTEBOOK_BG_DCLICK,
        wxT("wxEVT_COMMAND_AUINOTEBOOK_BG_DCLICK"),
        wxT("EVT_AUINOTEBOOK_BG_DCLICK( %ID%, %FUNCTION% )"),
        wxT("wxAuiNotebookEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%BgDClick"),
        _("This handler is called when a mouse button is double-clicked over the background of the notebook control."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

/// Reinitialise the children
void wbAuiNotebookProxy::Reinitialise(bool inEditor, bool createWindows)
{
    wbAuiNotebook* notebook = wxDynamicCast(m_window, wbAuiNotebook);
    if (notebook)
    {
        notebook->m_dontUpdate = true;

        // Remove and re-add pages
        size_t i;
        int len = notebook->GetPageCount();
        for (i = 0; i < (size_t) len; i++)
            notebook->RemovePage(0);

        // Create child elements if we have any
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
            if (child)
            {
                // Add dynamic property in case it's missing.
                AddTabLabelProperty(child);

                if (!child->GetWindow() && createWindows)
                    child->CreateElements(inEditor);
                wxWindow* childWindow = (wxWindow*) child->GetWindow();
                if (childWindow)
                {
                    wxString tabName = ExtractLabel(child->GetPropertyString(wxT("Tab label")));
                    wxString tabIcon = child->GetPropertyString(wxT("Tab icon"));
                    if (!tabName)
                        tabName = wxT("Tab");

                    wxBitmap bitmap;
                    if (!tabIcon.IsEmpty())
                        LoadBitmapOrResource(bitmap, tabIcon);

                    notebook->AddPage(childWindow, tabName, false, bitmap);
                }
            }
            node = node->GetNext();
        }

        notebook->m_dontUpdate = false;
    }
}

/// Allows special processing for removing the child's window from this parent window.
/// The preference is for the child window not to be deleted, but if it must
/// be deleted, the function will return true. Should return false if the window
/// was not deleted.
bool wbAuiNotebookProxy::OnRemoveChildWindowFromParent(wbProxy* childProxy)
{
    wxAuiNotebook* notebook = wxDynamicCast(m_window, wxAuiNotebook);
    wbWindowProxy* childWindowProxy = wxDynamicCast(childProxy, wbWindowProxy);
    if (notebook && childWindowProxy && childWindowProxy->GetWindow())
    {
        size_t i;
        int len = notebook->GetPageCount();
        for (i = 0; i < (size_t) len; i++)
        {
            if (notebook->GetPage(i) == childWindowProxy->GetWindow())
            {
                notebook->RemovePage(i);
                return false;
            }
        }
    }
    return false;
}


/// Allows a proxy class to take action after
/// a child has been shown in the editor
void wbAuiNotebookProxy::OnShowChild(wbProxy* proxy)
{
    wbWindowProxy* windowProxy = wxDynamicCast(proxy, wbWindowProxy);
    if (!windowProxy)
        return;

    wbAuiNotebook* notebook = wxDynamicCast(m_window, wbAuiNotebook);
    if (!notebook)
        return;

    int i = 0;
    for (i = 0; i < (int) notebook->GetPageCount(); i++)
    {
        if (notebook->GetPage(i) == windowProxy->GetWindow())
        {
            wxWindow* oldFocus = wxWindow::FindFocus();
            
            notebook->m_dontUpdate = true;

            notebook->SetSelection(i);

            notebook->m_dontUpdate = false;

            if (oldFocus && oldFocus == (wxWindow*) pmGetProjectManager().GetTreeCtrl())
                oldFocus->SetFocus();

            return;
        }
    }
#if 0
    int index = GetChildren().IndexOf(proxy);
    wbAuiNotebook* notebook = wxDynamicCast(m_window, wbAuiNotebook);
    if (notebook && index != wxNOT_FOUND && index < (int) notebook->GetPageCount())
    {
        wxWindow* oldFocus = wxWindow::FindFocus();

        notebook->m_dontUpdate = true;

        notebook->SetSelection(index);

        notebook->m_dontUpdate = false;

        if (oldFocus && oldFocus == (wxWindow*) pmGetProjectManager().GetTreeCtrl())
            oldFocus->SetFocus();
    }
#endif
}

/// Returns all the image filenames referenced by this object.
void wbAuiNotebookProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
    if (imageType & wbIMAGE_BITMAP)
    {
        // Create child elements if we have any
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
            if (child)
            {
                wxString bitmapFilename = child->GetPropertyString(wxT("Tab icon"));
                wbAddNonDuplicateString(filenames, bitmapFilename);
            }
            node = node->GetNext();
        }
    }
}

#endif
    // AUI
