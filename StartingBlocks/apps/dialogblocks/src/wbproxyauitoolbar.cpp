/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxyauitoolbar.cpp
// Purpose:     Toolbar proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxytoolbar.cpp,v 1.25 2007/12/21 08:40:45 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/filename.h"
#include "wx/statusbr.h"
#include "wx/tokenzr.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmimage.h"

#include "wbdocview.h"
#include "wbproxyframe.h"
#include "wbpropeditor.h"
#include "wbproxy.h"
#include "wbutils.h"
#include "wbxrcexporter.h"
#include "wbmodule.h"
#include "sourcefile.h"
#include "eventeditor.h"
#include "wbframeemulator.h"
#include "dialogblocks.h"
#include "symbols.h"

#if wbUSE_AUI_TOOLBAR

static int g_ToolId = 10000;

#include "bitmaps/blanktool.xpm"

#include "wx/aui/auibar.h"

#include "wbproxyauitoolbar.h"

class wbAuiToolBar: public wxAuiToolBar
{
    DECLARE_CLASS(wbAuiToolBar)
    DECLARE_EVENT_TABLE()
public:
    wbAuiToolBar(wbAuiToolBarProxy* proxy, wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long style = 0):
      wxAuiToolBar(parent, id, pos, sz, style)
    {
        m_proxy = proxy;
    }
    virtual wxSize DoGetBestSize() const
    {
        wxSize sz = GetSize();
        if (sz == wxDefaultSize)
            sz = wxSize(20, 20);
        return sz;
    }

    void OnTool(wxCommandEvent& event);

    wbAuiToolBarProxy* m_proxy;
};

IMPLEMENT_CLASS(wbAuiToolBar, wxAuiToolBar)

BEGIN_EVENT_TABLE(wbAuiToolBar, wxAuiToolBar)
    EVT_TOOL(wxID_ANY, wbAuiToolBar::OnTool)
END_EVENT_TABLE()

void wbAuiToolBar::OnTool(wxCommandEvent& event)
{
    wbToolBarButtonProxy* buttonProxy = m_proxy->FindToolBarButtonProxy(event.GetId());
    if (buttonProxy && buttonProxy->GetDocument())
    {
        pmDocument* doc = m_proxy->GetDocument()->GetViewableDocument();
    
        pmGetProjectManager().ShowDocument(doc, true, buttonProxy->GetDocument());
    }
    else
    {
        pmDocument* doc = m_proxy->GetDocument()->GetViewableDocument();
        pmDocument* childDoc = m_proxy->GetDocument();
        if (doc == childDoc)
            childDoc = NULL;
    
        pmGetProjectManager().ShowDocument(doc, true, childDoc);
    }
}

#if wbUSE_TOOLBAR
IMPLEMENT_DYNAMIC_CLASS(wbAuiToolBarProxy, wbToolBarProxy)

/// Destroys the sizer.
bool wbAuiToolBarProxy::DestroyElement()
{
    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wbFrameEmulator* frameEmulator = wxDynamicCast(FindParentWindow(false), wbFrameEmulator);
        wbPreviewFrame* frame = wxDynamicCast(parent, wbPreviewFrame);
        
        if (GetParent() && GetParent()->IsKindOf(CLASSINFO(wbFrameProxy)))
        {
            // Reset the toolbar to the frame if it's the main toolbar
            if (frameEmulator)
                frameEmulator->SetToolBar(NULL);
            if (frame)
                frame->SetToolBar(NULL);
        }
    }
    
    return wbWindowProxy::DestroyElement();
}

/// Creates the element.
bool wbAuiToolBarProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wbFrameEmulator* frameEmulator = wxDynamicCast(FindParentWindow(false), wbFrameEmulator);
        wbPreviewFrame* frame = wxDynamicCast(parent, wbPreviewFrame);

        bool mainToolBar = false;

#if wbUSE_AUI_SUPPORT
        if (!IsAuiChild())
#endif
        {
            if (GetParent())
            {
                if (frameEmulator && GetParent()->IsKindOf(CLASSINFO(wbFrameProxy)))
                {
                    // Don't use client window if it's the frame emulator.
                    parent = FindParentWindow(false);
                    mainToolBar = true;
                }
                else if (frame && GetParent()->IsKindOf(CLASSINFO(wbFrameProxy)))
                {
                    mainToolBar = true;
                }
            }
        }

        if (IsAuiChild() && GetPropertyBool(wxT("AUI gripper")))
            SetPropertyBool(wxT("wxAUI_TB_GRIPPER"), true, false);

        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        long toolSeparation = GetPropertyLong(wxT("Tool separation"));
        long toolPacking = GetPropertyLong(wxT("Tool packing"));
        long marginX = GetPropertyLong(wxT("Margin width"));
        long marginY = GetPropertyLong(wxT("Margin height"));
        long bitmapX = GetPropertyLong(wxT("Bitmap width"));
        long bitmapY = GetPropertyLong(wxT("Bitmap height"));

        wxAuiToolBar* toolbar = NULL;
        if (inEditor)
            toolbar = new wbAuiToolBar(this, parent, -1, pt, sz, style);
        else
            toolbar = new wxAuiToolBar(parent, -1, pt, sz, style);

        // Necessary since wxAuiToolBar doesn't implement DoGetBestSize.
        toolbar->SetInitialSize(toolbar->GetSize());

        m_window = toolbar;

        toolbar->SetToolPacking(toolPacking);

        // Can't do this in 2.8.10 or below because of a bug in wxAuiDefaultToolBarArt::SetElementSize
#if wxCHECK_VERSION(2,8,11)
        toolbar->SetToolSeparation(toolSeparation);
#endif
        toolbar->SetToolBitmapSize(wxSize(bitmapX, bitmapY));
        toolbar->SetMargins(marginX, marginY, -1, -1);

        HideIfNecessary(inEditor, m_window);

        // Add tools before adding AUI pane, since it calculates best size immediately
        Reinitialise(true, inEditor);

        AddToParentSizer();

        if (!inEditor)
            PushMouseHandler(inEditor);

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Reinitialise the children
void wbAuiToolBarProxy::Reinitialise(bool createWindows, bool inEditor)
{
    wxAuiToolBar* toolBar = wxDynamicCast(GetWindow(), wxAuiToolBar);
    if (toolBar)
    {
        toolBar->ClearTools();
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            // The pointer will be dangling at this point due to ClearTools
            wbProxy* t = (wbProxy*) node->GetData();
            t->ResetElements();

            //wbControlProxy* tool = wxDynamicCast(node->GetData(), wbControlProxy);
            wbWindowProxy* tool = wxDynamicCast(node->GetData(), wbWindowProxy);
            if (tool && tool->IsVisibleForPlatform())
            {
                if (createWindows)
                    tool->CreateElements(true);
                tool->AddToToolBar(toolBar, inEditor);
            }

            node = node->GetNext();
        }
        toolBar->Realize();
        UpdateAuiBestSize();
    }
}

/// Update the pane best size in case we changed the size of the window,
/// e.g. added or removed a tool on a toolbar
void wbAuiToolBarProxy::UpdateAuiBestSize()
{
    // wxAuiToolBar doesn't implement DoGetBestSize so this sizes the toolbar
    // to the default control size - not good.
    // UpdateAuiBestSize();
    wxAuiManager* manager = GetParentAuiManager();
    if (manager)
    {
        wxString name = GetPropertyString(wxT("AUI name"));
        if (IsAuiChild() && m_window)
        {
            wxAuiPaneInfo& info = manager->GetPane(name);
            info.best_size = m_window->GetSize();
        }
    }
}

/// Allows a proxy class to take action after
/// addition of a child
void wbAuiToolBarProxy::OnAddChild(wbProxy* proxy)
{
    // ClearTools doesn't work properly on wxGTK
#ifdef __WXGTK__
    if (GetWindow() && IsVisibleForPlatform())
        GetPertinentProxy()->RecreateElementHierarchy();
#else
    Reinitialise(true, true);
#endif

#if wbUSE_AUI_SUPPORT
    UpdateAuiBestSize();
#endif
}

/// Allows a proxy class to take action after
/// removal of a child
void wbAuiToolBarProxy::OnRemoveChild(wbProxy* proxy, int flags)
{
    // ClearTools doesn't work properly on wxGTK
#ifdef __WXGTK__
    if (GetWindow() && IsVisibleForPlatform())
        GetPertinentProxy()->RecreateElementHierarchy();
#else
    Reinitialise(true, true);
#endif

#if wbUSE_AUI_SUPPORT
    UpdateAuiBestSize();
#endif
}

/// Allows a proxy class to take action after
/// recreation of a child
void wbAuiToolBarProxy::OnRecreateChild(wbProxy* WXUNUSED(proxy))
{
    // ClearTools doesn't work properly on wxGTK
#ifdef __WXGTK__
    if (GetWindow() && IsVisibleForPlatform())
        GetPertinentProxy()->RecreateElementHierarchy();
#else
    Reinitialise(true, true);
#endif
}

/// Allows special processing for removing the child's window from this parent window.
/// The preference is for the child window not to be deleted, but if it must
/// be deleted, the function will return true. Should return false if the window
/// was not deleted.
bool wbAuiToolBarProxy::OnRemoveChildWindowFromParent(wbProxy* childProxy)
{
    wbWindowProxy* winChildProxy = wxDynamicCast(childProxy, wbWindowProxy);
    if (winChildProxy && winChildProxy->GetWindow())
    {
        if (GetWindow() && GetWindow()->IsShown())
        {
            wxAuiToolBar* toolBar = (wxAuiToolBar*) GetWindow();

            toolBar->DeleteTool(winChildProxy->GetWindow()->GetId());

            return true;
        }
    }

    return false;
}

/// Allows a proxy class to take action after
/// a child has been shown in the editor
void wbAuiToolBarProxy::OnShowChild(wbProxy* proxy)
{
}

/// Called when updating the whole layout:
/// different proxies have different ways
/// of laying themselves out.
void wbAuiToolBarProxy::DoLayout()
{
    wbWindowProxy::DoLayout();
}

/// Adds properties.
void wbAuiToolBarProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_TOOLBAR"), -1, wxT("wxAuiToolBar"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    GetProperties().AddProperty(
        new wbProperty(
        _("The tool bitmap width. Note that this is the size of the bitmap you pass to wxAuiToolBar::AddTool, and not the eventual size of the tool button."),
        wxVariant((long) wbDEFAULT_AUI_TOOL_BITMAP_WIDTH, wxT("Bitmap width"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The tool bitmap height. Note that this is the size of the bitmap you pass to wxAuiToolBar::AddTool, and not the eventual size of the tool button."),
        wxVariant((long) wbDEFAULT_AUI_TOOL_BITMAP_HEIGHT, wxT("Bitmap height"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Left margin, right margin and inter-tool separation value. The default value is 5."),
        wxVariant((long) wbDEFAULT_AUI_TOOL_MARGIN_X, wxT("Margin width"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Top margin, bottom margin and inter-tool separation value. The default value is 5."),
        wxVariant((long) wbDEFAULT_AUI_TOOL_MARGIN_Y, wxT("Margin height"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The value used for spacing tools. The default value is 1."),
        wxVariant((long) wbDEFAULT_AUI_TOOL_PACKING, wxT("Tool packing"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The default separator size. The default value is 5. Note that due to a bug in wxAuiToolBar, this is only available in wxWidgets 2.8.11 and above."),
        wxVariant((long) wbDEFAULT_AUI_TOOL_SEPARATION, wxT("Tool separation"))));

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies horizontal text layout, where text is shown to the right of the icon."),
            wxVariant((bool) false, wxT("wxAUI_TB_HORZ_LAYOUT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("orientation"), // exclusivity group name
            wxAUI_TB_HORZ_LAYOUT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies vertical layout."),
            wxVariant((bool) false, wxT("wxAUI_TB_VERTICAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("orientation"), // exclusivity group name
            wxAUI_TB_VERTICAL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Shows the text in the toolbar buttons; by default only icons are shown."),
            wxVariant((bool) false, wxT("wxAUI_TB_TEXT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_TB_TEXT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies no tooltips."),
            wxVariant((bool) false, wxT("wxAUI_TB_NO_TOOLTIPS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_TB_NO_TOOLTIPS));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies no automatic resize."),
            wxVariant((bool) false, wxT("wxAUI_TB_NO_AUTORESIZE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_TB_NO_AUTORESIZE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Shows a gripper."),
            wxVariant((bool) false, wxT("wxAUI_TB_GRIPPER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_TB_GRIPPER));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Shows an overflow control."),
            wxVariant((bool) false, wxT("wxAUI_TB_OVERFLOW")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxAUI_TB_OVERFLOW));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
    }

    // Unfortunately we can't determine the type of
    // the parent at this point
    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

//    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(200, wbTO_DIALOG), false);
//    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(200, wbTO_DIALOG), false);
        // Don't do this: XRC doesn't accept border styles for toolbar
//    SetPropertyBool(wxT("wxNO_BORDER"), (bool) true, false);
}

/// Called when the user has changed a property.
wbApplyValue wbAuiToolBarProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());
    if (recreate && IsVisibleForPlatform() && (name == wxT("Bitmap width") || name == wxT("Bitmap height") ||
                     name == wxT("Margin width") || name == wxT("Margin height") ||
                     name == wxT("Tool packing") || name == wxT("Tool separation")))
    {
        GetPertinentProxy()->RecreateElementHierarchy();
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbAuiToolBarProxy::GenerateCPPCode(int codeStyle)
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

    if (GetParent() && GetParent()->IsKindOf(CLASSINFO(wbFrameProxy))
#if wbUSE_AUI_SUPPORT
        && !IsAuiChild()
#endif
        )
    {
        wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
        str << wxT("\t") ;
        
        if (thisVariable != memberVariableName)
            str << className << wxT("* ");
        
        str << thisVariable << wxT(" = CreateToolBar( ") << styleList <<
            wxT(", ") << idName << wxT(" );\n");
    }
    else
        str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);

    long toolSeparation = GetPropertyLong(wxT("Tool separation"));
    long toolPacking = GetPropertyLong(wxT("Tool packing"));
    long marginX = GetPropertyLong(wxT("Margin width"));
    long marginY = GetPropertyLong(wxT("Margin height"));
    long bitmapX = GetPropertyLong(wxT("Bitmap width"));
    long bitmapY = GetPropertyLong(wxT("Bitmap height"));

    if (toolSeparation != wbDEFAULT_AUI_TOOL_SEPARATION)
    {
        str << wxT("#if wxCHECK_VERSION(2,8,11)\n");
        str << wxT("\t") << thisVariable << wxT("->SetToolSeparation(") << toolSeparation << wxT(");\n");
        str << wxT("#endif\n");
    }
    if (toolPacking != wbDEFAULT_AUI_TOOL_PACKING)
        str << wxT("\t") << thisVariable << wxT("->SetToolPacking(") << toolPacking << wxT(");\n");
    if (marginX != wbDEFAULT_AUI_TOOL_MARGIN_X || marginY != wbDEFAULT_AUI_TOOL_MARGIN_Y)
        str << wxT("\t") << thisVariable << wxT("->SetMargins(") << marginX << wxT(", ") << marginY << wxT(", -1, -1);\n");
    if (bitmapX != wbDEFAULT_AUI_TOOL_BITMAP_WIDTH || bitmapY != wbDEFAULT_AUI_TOOL_BITMAP_HEIGHT)
        str << wxT("\t") << thisVariable << wxT("->SetToolBitmapSize(wxSize(") << bitmapX << wxT(", ") << bitmapY << wxT("));\n");   

    // Create child elements if we have any
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
//        wbAuiToolBarToolBaseProxy *child = wxDynamicCast(node->GetData(), wbAuiToolBarToolBaseProxy);
        //wbControlProxy *child = wxDynamicCast(node->GetData(), wbControlProxy);
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child)
        {
            str << child->GeneratePlatformConditionStart();
            str << child->GenerateCPPCode(codeStyle);
            str << child->GeneratePlatformConditionEnd();
            //str << wxT("\n");
        }
        node = node->GetNext();
    }
    str << wxT("\t") << thisVariable << wxT("->Realize();\n");

    if (codeStyle & wbCODE_SIZER)
    {
        str << GenerateCPPCodeAddToParent();
    }
    if (GetParent() && GetParent()->IsKindOf(CLASSINFO(wbFrameProxy))
#if wbUSE_AUI_SUPPORT
            && !IsAuiChild()
#endif
        )
    {
        str << wxT("\t") << parentVariable << wxT("->SetToolBar(") << thisVariable << wxT(");\n");
    }

    return str;
}

/// Make an English description of the control or sizer.
wxString wbAuiToolBarProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxAuiToolBar");
    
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

void wbAuiToolBarProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_AUITOOLBAR_OVERFLOW_CLICK,
        wxT("wxEVT_COMMAND_AUITOOLBAR_OVERFLOW_CLICK"),
        wxT("EVT_AUITOOLBAR_OVERFLOW_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxAuiToolBarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%OverflowClick"),
        _("This handler is called when the user clicks on the overflow button."));

    infos->AddInfo(
        wxEVT_COMMAND_AUITOOLBAR_RIGHT_CLICK,
        wxT("wxEVT_COMMAND_AUITOOLBAR_RIGHT_CLICK"),
        wxT("EVT_AUITOOLBAR_RIGHT_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxAuiToolBarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%RightClick"),
        _("This handler is called when the user right-clicks on the background of the toolbar."));

    infos->AddInfo(
        wxEVT_COMMAND_AUITOOLBAR_BEGIN_DRAG,
        wxT("wxEVT_COMMAND_AUITOOLBAR_BEGIN_DRAG"),
        wxT("EVT_AUITOOLBAR_BEGIN_DRAG( %ID%, %FUNCTION% )"),
        wxT("wxAuiToolBarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%BeginDrag"),
        _("This handler is called when the user begins to drag the toolbar."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

/// Finds the tool item proxy based on id
wbToolBarButtonProxy* wbAuiToolBarProxy::FindToolBarButtonProxy(wxWindowID id)
{
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbAuiToolBarButtonProxy* buttonProxy = wxDynamicCast(node->GetData(), wbAuiToolBarButtonProxy);
        if (buttonProxy && id == buttonProxy->m_toolId)
            return buttonProxy;

        node = node->GetNext();
    }
    return NULL;
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbAuiToolBarProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
    wbControlProxy::IntegrityCheck(errors);

    if (GetChildCount() == 0)
    {
        wbIntegrityErrorInstance inst(wbIntegrityErrorEmptyToolBar, this);
        errors.Add(inst);
    }
}
#endif

#if wbUSE_AUI_SUPPORT
/// Switch this window to or from AUI manager status
bool wbAuiToolBarProxy::SwitchAuiManagerStatus(bool isAuiManager)
{
    // Don't every make this an AUI manager
    return true;
}

/// Switch this window to or from AUI managed status
bool wbAuiToolBarProxy::SwitchAuiManagedStatus(bool isAuiManaged)
{
    wbFrameEmulator* frameEmulator = wxDynamicCast(FindParentWindow(false), wbFrameEmulator);
    wxWindow* clientWindow = NULL;
    if (frameEmulator)
        clientWindow = frameEmulator->GetClientWindow();

    if (isAuiManaged)
    {
#if 0
        if (frameEmulator)
        {
            // Put the toolbar into the client window if necessary,
            // so it can be managed by AUI.
            wxAuiToolBar* toolBar = wxDynamicCast(m_window, wxAuiToolBar);
            if (toolBar && (toolBar->GetParent() == frameEmulator))
            {
                frameEmulator->SetToolBar(NULL);
                toolBar->Reparent(clientWindow);
            }
        }
#endif

        AddAuiPane();
    }
    else
    {
#if 0
        if (frameEmulator)
        {
            // Take the toolbar out of the client window if necessary,
            wxAuiToolBar* toolBar = wxDynamicCast(m_window, wxAuiToolBar);
            if (toolBar && (toolBar->GetParent() == clientWindow))
            {
                frameEmulator->SetToolBar(toolBar);
                toolBar->Reparent(frameEmulator);
            }
        }
#endif

        RemoveAuiPane();
    }

    return true;
}
#endif

IMPLEMENT_DYNAMIC_CLASS(wbAuiToolBarButtonProxy, wbToolBarButtonProxy)

/// Creates the window.
bool wbAuiToolBarButtonProxy::CreateElement(bool inEditor)
{
    return true;
}

/// Do initialisation after first creation of element
void wbAuiToolBarButtonProxy::Initialize()
{
    wxString idName = GetPropertyString(wxT("Id name"));
    if (!idName.IsEmpty())
    {
        ReallocateNewWindowNamesAndIds(wbALLOCATE_ID_NAME|wbALLOCATE_ID_VALUE|wbALLOCATE_GLOBALLY);
    }
}

/// Destroys the window
bool wbAuiToolBarButtonProxy::DestroyElement()
{
    // Handled by parent
    return true;
}

/// Adds properties
void wbAuiToolBarButtonProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The tool identifier name."),
        wxVariant(wxT("ID_TOOL"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The tool identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The tool image for the normal state."),
        wxVariant(wxT(""), wxT("Bitmap")),
        wxT("image")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The tool image for the disabled state (optional)."),
        wxVariant(wxT(""), wxT("Bitmap (disabled)")),
        wxT("image")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The tool label (optional)."),
        wxVariant(wxT(""), wxT("Label")),
        wxT("multiline")));

    // TODO: bitmap

    wbProperty* typeProperty = new wbProperty(
        wxT("Specify whether the tool item is normal, checked or radio style. If radio, other buttons in the group will be unchecked when this is checked."),
        wxVariant(wxT("Normal"), wxT("Kind")),
        wxT("choice"));

    wxArrayString choices;
    choices.Add(wxT("Normal"));
    choices.Add(wxT("Check"));
    choices.Add(wxT("Radio"));
    typeProperty->SetChoices(choices);

    GetProperties().AddProperty(typeProperty);

    GetProperties().AddProperty(
		new wbProperty(
        _("Specify whether the tool is initially enabled."),
        wxVariant((bool) true, wxT("Enabled")),
        wxT("") // editor
		));

    GetProperties().AddProperty(
        new wbProperty(
        _("The tool tip shown when the pointer hovers over the tool."),
        wxVariant(wxT(""), wxT("Tooltip")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The long help text. You might use this for displaying the tool description on the status bar."),
        wxVariant(wxT(""), wxT("Help text")),
        wxT("multiline")));

    AddPlatformProperties();
}

/// Returns the names of all translatable properties in this proxy.
void wbAuiToolBarButtonProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    properties.Add(wxT("Label"));
    properties.Add(wxT("Help text"));
    properties.Add(wxT("Tooltip"));
}

/// Called when the user has changed a property.
wbApplyValue wbAuiToolBarButtonProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name(prop->GetName());
    if (name == wxT("Label"))
    {
#if 0
        if (GetDocument())
        {
            wxString n = GetTreeTitle() + wxT(": ") + GetPropertyString(wxT("Id name"));
            GetDocument()->SetName(n);
            GetDocument()->UpdateTreeItem();
        }
#endif
        UpdateTreeItem();

        wbAuiToolBarProxy* parent = wxDynamicCast(GetParent(), wbAuiToolBarProxy);
        if (parent)
        {
            // We don't need to recreate if we're not using text labels
            long windowStyle = parent->GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
            
            if (parent->GetWindow() && recreate && IsVisibleForPlatform() && ((windowStyle & wxAUI_TB_TEXT) == wxAUI_TB_TEXT))
            {
#ifdef __WXGTK__
                if (GetWindow() && IsVisibleForPlatform())
                    parent->RecreateElementHierarchy();
#else
                parent->Reinitialise(true, true);
#endif
            }
        }
        return wbOK;
    }
    else if (name == wxT("Bitmap") || name == wxT("Bitmap (disabled)"))
    {
        wbAuiToolBarProxy* parent = wxDynamicCast(GetParent(), wbAuiToolBarProxy);
        if (parent)
        {
            // We don't need to recreate if we're not using icons
            long windowStyle = parent->GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
            if (parent->GetWindow() && recreate && IsVisibleForPlatform())
            {
#ifdef __WXGTK__
                if (IsVisibleForPlatform())
                    parent->RecreateElementHierarchy();
#else
                parent->Reinitialise(true, true);
#endif
            }
        }
        return wbOK;
    }
    else if ( name == wxT("Id name") )
    {
        wbProxy::ApplyProperty(prop, oldValue, recreate);

        UpdateTreeItem();
        return wbOK;
    }
    else if ( name == wxT("Kind") )
    {
        if (recreate)
        {
            if (IsVisibleForPlatform() && GetParent())
                GetParent()->RecreateElementHierarchy();
        }

        return wbOK;
    }
    else if (name == wxT("Tool packing") || name == wxT("Tool separation"))
    {
        if (recreate)
        {
            if (IsVisibleForPlatform() && GetParent())
                GetParent()->RecreateElementHierarchy();
        }

        return wbOK;
    }
    else if ( name == wxT("Enabled") )
    {
        wbAuiToolBarProxy* parent = wxDynamicCast(GetParent(), wbAuiToolBarProxy);
        if (recreate && parent && parent->GetWindow())
        {
            wxAuiToolBar* toolBar = wxDynamicCast(parent->GetWindow(), wxAuiToolBar);
            if (toolBar && m_toolId != -1)
            {
                toolBar->EnableTool(m_toolId, prop->GetVariant().GetBool());
            }
        }

        return wbOK;
    }
    else if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbAuiToolBarButtonProxy::GetEnglishDescriptionElement()
{
    wxString str;
    str << wxT("Tool button") ;
    
    wbConvertTextToHTML(str);

    return str;
}

void wbAuiToolBarButtonProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_MENU_SELECTED,
        wxT("wxEVT_COMMAND_MENU_SELECTED"),
        wxT("EVT_MENU( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Click"),
        _("This handler is called when the user clicks on the toolbar button."));

    infos->AddInfo(
        wxEVT_COMMAND_AUITOOLBAR_TOOL_DROPDOWN,
        wxT("wxEVT_COMMAND_AUITOOLBAR_TOOL_DROPDOWN"),
        wxT("EVT_AUITOOLBAR_TOOL_DROPDOWN( %ID%, %FUNCTION% )"),
        wxT("wxAuiToolBarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DropDown"),
        _("This handler is called when the user clicks on a drop-down button."));

    infos->AddInfo(
        wxEVT_COMMAND_AUITOOLBAR_RIGHT_CLICK,
        wxT("wxEVT_COMMAND_AUITOOLBAR_RIGHT_CLICK"),
        wxT("EVT_AUITOOLBAR_RIGHT_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxAuiToolBarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%RightClick"),
        _("This handler is called when the user right-clicks on a button."));

    infos->AddInfo(
        wxEVT_COMMAND_AUITOOLBAR_MIDDLE_CLICK,
        wxT("wxEVT_COMMAND_AUITOOLBAR_MIDDLE_CLICK"),
        wxT("EVT_AUITOOLBAR_MIDDLE_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxAuiToolBarEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%MiddleClick"),
        _("This handler is called when the user middle-clicks on a button."));

    EnumerateUpdateEventHandler(infos);
}

/// Returns the title to be shown in the project tree.
wxString wbAuiToolBarButtonProxy::GetTreeTitle() const
{
    wxString label = GetPropertyString(wxT("Label"));
    if (label.IsEmpty())
        label = wxT("Tool");
    
    label = wxStripMenuCodes(label);
    wxString idName = GetPropertyString(wxT("Id name"));
    if (!idName.IsEmpty())
        label = label + wxT(": ") + idName;
    return label;
}


/// Add this tool to the toolbar.
bool wbAuiToolBarButtonProxy::AddToToolBar(wxWindow* toolBar1, bool inEditor)
{
    // Check whether the toolbar styles require a bitmap,
    // or just text, or both.
    wxAuiToolBar* toolBar = wxDynamicCast(toolBar1, wxAuiToolBar);
    if (!toolBar)
        return false;

    wbAuiToolBarProxy* parent = wxDynamicCast(GetParent(), wbAuiToolBarProxy);
    if (!parent)
        return false;

    long windowStyle = parent->GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxBitmap toolBitmap;
    wxBitmap toolBitmapDisabled;
    wxString toolLabel = GetPropertyString(wxT("Label"));
    wxString toolTip = GetPropertyString(wxT("Tooltip"));
    wxString helpText = GetPropertyString(wxT("Help text"));

    bool isLoaded = false;

    wxString filename(GetPropertyString(wxT("Bitmap")));
    if (!filename.IsEmpty())
    {
        if (LoadBitmapOrResource(toolBitmap, filename))
        {
            isLoaded = true;
        }
    }
    if (!isLoaded)
    {
        toolBitmap = wxBitmap(blanktool_xpm);
    }
    
    wxString filenameDisabled(GetPropertyString(wxT("Bitmap (disabled)")));
    if (!filenameDisabled.IsEmpty())
    {
        if (LoadBitmapOrResource(toolBitmapDisabled, filenameDisabled))
        {
        }
    }
    
    wxString kindStr = GetPropertyString(wxT("Kind"));
    wxItemKind kind = wxITEM_NORMAL;
    if (kindStr == wxT("Check"))
        kind = wxITEM_CHECK;
    else if (kindStr == wxT("Radio"))
        kind = wxITEM_RADIO;

    g_ToolId ++;

    long i = g_ToolId;
    if (!inEditor)
        i = GetSuitableId(inEditor);

    m_toolId = i;

    toolBar->AddTool(i, toolLabel, toolBitmap, toolBitmapDisabled, kind, toolTip, helpText, NULL);

    bool enabled = !HasProperty(wxT("Enabled")) || GetPropertyBool(wxT("Enabled"));
    if (!enabled && !inEditor)
        toolBar->EnableTool(i, false);
        
    return true;
}

/// Generate C++ code for this element.
wxString wbAuiToolBarButtonProxy::GenerateCPPCode(int codeStyle)
{
    bool convertToXPM = true;

    wbDialogModuleClientData* clientData = GetClientData();
    int imageMode = 0;
    if (clientData)
    {
        // convertToXPM = clientData->m_convertImagesToXPM;
        imageMode = clientData->m_imageMode;
    }

    wxString str;

    wxString parentVariable = GetParent()->GetIdentifierOrMemberCheckIndependence();
    wxString thisVariable = GetIdentifierOrMember();
    wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
    wxString bitmapDisabledFilename = GetPropertyString(wxT("Bitmap (disabled)"));
    wxString label = GetPropertyString(wxT("Label"));
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString toolTip = GetPropertyString(wxT("Tooltip"));
    wxString helpText = GetPropertyString(wxT("Help text"));
    bool enabled = !HasProperty(wxT("Enabled")) || GetPropertyBool(wxT("Enabled"));
        
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << wxT("\twxBitmap ") << thisVariable << wxT("Bitmap(") << GenerateBitmapAssignment(bitmapFilename, this, true) << wxT(");\n");
    if (!bitmapDisabledFilename.IsEmpty())
        str << wxT("\twxBitmap ") << thisVariable << wxT("BitmapDisabled(") << GenerateBitmapAssignment(bitmapDisabledFilename, this, true) << wxT(");\n");
    else
        str << wxT("\twxBitmap ") << thisVariable << wxT("BitmapDisabled;\n");

    wxString kindStr = GetPropertyString(wxT("Kind"));
    wxString kind = wxT("wxITEM_NORMAL");
    if (kindStr == wxT("Check"))
        kind = wxT("wxITEM_CHECK");
    else if (kindStr == wxT("Radio"))
        kind = wxT("wxITEM_RADIO");

    // Use the simpler form if no help text
    if (helpText.IsEmpty())
    {
        helpText = wxT("wxEmptyString");
    }
    else
    {
        helpText = GenerateQuotedString(helpText);
    }
/*
    {
        str << wxT("\t") << parentVariable << wxT("->AddTool(") ;
        str << idName << wxT(", ") << GenerateQuotedString(label) << wxT(", ");
        str << thisVariable << wxT("Bitmap") << wxT(", ") ;
        str << GenerateQuotedString(toolTip, true) << wxT(", ") << kind << wxT(");\n");
    }
*/
    {
        str << wxT("\t") << parentVariable << wxT("->AddTool(") ;
        str << idName                                   // id
            << wxT(", ")
            << GenerateQuotedString(label)              // label
            << wxT(", ")
            << thisVariable << wxT("Bitmap")            // bitmap
            << wxT(", ")
            << thisVariable << wxT("BitmapDisabled, ")  // disabled bitmap
            << kind                                     // kind
            << wxT(", ")
            << GenerateQuotedString(toolTip, true)      // short help
            << wxT(", ")
            << helpText                                 // long help
            << wxT(", NULL")                            // client data
            << wxT(");\n");
    }
    if (!enabled)
        str << wxT("\t") << parentVariable << wxT("->EnableTool(") << idName << wxT(", false);\n");

    return str;
}

/// Returns all the image filenames referenced by this object.
void wbAuiToolBarButtonProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
#if 0
    bool useXRC = GetUseXRC();
    if (useXRC)
        return;
#endif

    if (imageType & wbIMAGE_BITMAP)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
        if (!bitmapFilename.IsEmpty())
            wbAddNonDuplicateString(filenames, bitmapFilename);
        wxString bitmapDisabledFilename = GetPropertyString(wxT("Bitmap (disabled)"));
        if (!bitmapDisabledFilename.IsEmpty())
            wbAddNonDuplicateString(filenames, bitmapDisabledFilename);
    }
}

IMPLEMENT_DYNAMIC_CLASS(wbAuiToolBarSeparatorProxy, wbToolBarSeparatorProxy)

/// Creates the window.
bool wbAuiToolBarSeparatorProxy::CreateElement(bool inEditor)
{
    return true;
}

/// Do initialisation after first creation of element
void wbAuiToolBarSeparatorProxy::Initialize()
{
}

/// Destroys the window
bool wbAuiToolBarSeparatorProxy::DestroyElement()
{
    // TODO
    return true;
}

/// Adds properties
void wbAuiToolBarSeparatorProxy::AddProperties(wbProxy* parent)
{
    AddPlatformProperties();
}

/// Called when the user has changed a property.
wbApplyValue wbAuiToolBarSeparatorProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;
    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbAuiToolBarSeparatorProxy::GetEnglishDescriptionElement()
{
    wxString str;
    str << wxT("Separator") ;
    
    wbConvertTextToHTML(str);

    return str;
}

void wbAuiToolBarSeparatorProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
}

/// Returns the title to be shown in the project tree.
wxString wbAuiToolBarSeparatorProxy::GetTreeTitle() const
{
    return wxT("----------");
}

/// Add this tool to the toolbar.
bool wbAuiToolBarSeparatorProxy::AddToToolBar(wxWindow* toolBar1, bool WXUNUSED(inEditor))
{
    wxAuiToolBar* toolBar = wxDynamicCast(toolBar1, wxAuiToolBar);
    if (!toolBar)
        return false;

    toolBar->AddSeparator();
        
    return true;
}

/// Generate C++ code for this element.
wxString wbAuiToolBarSeparatorProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;
    wxString parentVariable = GetParent()->GetIdentifierOrMemberCheckIndependence();
    str << wxT("\t") << parentVariable << wxT("->AddSeparator();\n") ;

    return str;
}

IMPLEMENT_DYNAMIC_CLASS(wbAuiToolBarLabelProxy, wbControlProxy)

/// Creates the window.
bool wbAuiToolBarLabelProxy::CreateElement(bool inEditor)
{
    return true;
}

/// Do initialisation after first creation of element
void wbAuiToolBarLabelProxy::Initialize()
{
    wxString idName = GetPropertyString(wxT("Id name"));
    if (!idName.IsEmpty())
    {
        ReallocateNewWindowNamesAndIds(wbALLOCATE_ID_NAME|wbALLOCATE_ID_VALUE|wbALLOCATE_GLOBALLY);
    }
}

/// Destroys the window
bool wbAuiToolBarLabelProxy::DestroyElement()
{
    // Handled by parent
    return true;
}

/// Adds properties
void wbAuiToolBarLabelProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The label identifier name."),
        wxVariant(wxT("ID_LABEL"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The tool identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The tool label (optional)."),
        wxVariant(wxT("Label"), wxT("Label")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The width of the tool label.This is not automatically calculated, yet."),
        wxVariant(100, wxT("Width")),
        wxT("")));

#if 0
    GetProperties().AddProperty(
		new wbProperty(
        _("Specify whether the tool is initially enabled."),
        wxVariant((bool) true, wxT("Enabled")),
        wxT("") // editor
		));
#endif
    AddPlatformProperties();
}

/// Returns the names of all translatable properties in this proxy.
void wbAuiToolBarLabelProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    properties.Add(wxT("Label"));
}

/// Called when the user has changed a property.
wbApplyValue wbAuiToolBarLabelProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name(prop->GetName());
    if (name == wxT("Label"))
    {
        UpdateTreeItem();

        wbAuiToolBarProxy* parent = wxDynamicCast(GetParent(), wbAuiToolBarProxy);
        if (parent)
        {
            // We don't need to recreate if we're not using text labels
            long windowStyle = parent->GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
            
            if (parent->GetWindow() && recreate && IsVisibleForPlatform() && ((windowStyle & wxAUI_TB_TEXT) == wxAUI_TB_TEXT))
            {
#ifdef __WXGTK__
                if (GetWindow() && IsVisibleForPlatform())
                    parent->RecreateElementHierarchy();
#else
                parent->Reinitialise(true, true);
#endif
            }
        }
        return wbOK;
    }
    else if ( name == wxT("Id name") )
    {
        wbProxy::ApplyProperty(prop, oldValue, recreate);

        UpdateTreeItem();
        return wbOK;
    }
    else if (name == wxT("Width"))
    {
        wbAuiToolBarProxy* parent = wxDynamicCast(GetParent(), wbAuiToolBarProxy);
        if (parent && parent->GetWindow() && recreate && IsVisibleForPlatform())
        {
            parent->Reinitialise(true, true);
        }
        return wbOK;
    }
#if 0
    else if ( name == wxT("Enabled") )
    {
        wbAuiToolBarProxy* parent = wxDynamicCast(GetParent(), wbAuiToolBarProxy);
        if (recreate && parent && parent->GetWindow())
        {
            wxAuiToolBar* toolBar = wxDynamicCast(parent->GetWindow(), wxAuiToolBar);
            if (toolBar && m_toolId != -1)
            {
                toolBar->EnableTool(m_toolId, prop->GetVariant().GetBool());
            }
        }

        return wbOK;
    }
#endif
    else if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbAuiToolBarLabelProxy::GetEnglishDescriptionElement()
{
    wxString str;
    str << wxT("Label") ;
    
    wbConvertTextToHTML(str);

    return str;
}

void wbAuiToolBarLabelProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
}

/// Returns the title to be shown in the project tree.
wxString wbAuiToolBarLabelProxy::GetTreeTitle() const
{
    wxString label = GetPropertyString(wxT("Label"));
    if (label.IsEmpty())
        label = wxT("Tool");
    
    label = wxStripMenuCodes(label);
    wxString idName = GetPropertyString(wxT("Id name"));
    if (!idName.IsEmpty())
        label = label + wxT(": ") + idName;
    return label;
}


/// Add this tool to the toolbar.
bool wbAuiToolBarLabelProxy::AddToToolBar(wxWindow* toolBar1, bool inEditor)
{
    wxAuiToolBar* toolBar = wxDynamicCast(toolBar1, wxAuiToolBar);
    if (!toolBar)
        return false;

    // Check whether the toolbar styles require a bitmap,
    // or just text, or both.
    wbAuiToolBarProxy* parent = wxDynamicCast(GetParent(), wbAuiToolBarProxy);
    if (!parent)
        return false;

    long windowStyle = parent->GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString label = GetPropertyString(wxT("Label"));
    int labelWidth = (int) GetPropertyLong(wxT("Width"));

    g_ToolId ++;

    long i = g_ToolId;
    if (!inEditor)
        i = GetSuitableId(inEditor);

    m_toolId = i;

    toolBar->AddLabel(i, label, labelWidth);
#if 0
    bool enabled = !HasProperty(wxT("Enabled")) || GetPropertyBool(wxT("Enabled"));
    if (!enabled && !inEditor)
        toolBar->EnableTool(i, false);
#endif
    return true;
}

/// Generate C++ code for this element.
wxString wbAuiToolBarLabelProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = GetParent()->GetIdentifierOrMemberCheckIndependence();
    wxString thisVariable = GetIdentifierOrMember();
    wxString label = GetPropertyString(wxT("Label"));
    wxString idName = MakeScopedIdNameIfIndependent();
    int labelWidth = (int) GetPropertyLong(wxT("Width"));
    bool enabled = !HasProperty(wxT("Enabled")) || GetPropertyBool(wxT("Enabled"));
        
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    {
        str << wxT("\t") << parentVariable << wxT("->AddLabel(") ;
        str << idName                                   // id
            << wxT(", ")
            << GenerateQuotedString(label)              // label
            << wxT(", ")
            << labelWidth
            << wxT(");\n");
    }
#if 0
    if (!enabled)
       str << wxT("\t") << parentVariable << wxT("->EnableTool(") << idName << wxT(", false);\n");
#endif

    return str;
}

IMPLEMENT_DYNAMIC_CLASS(wbAuiToolBarSpacerProxy, wbControlProxy)

/// Creates the window.
bool wbAuiToolBarSpacerProxy::CreateElement(bool inEditor)
{
    return true;
}

/// Do initialisation after first creation of element
void wbAuiToolBarSpacerProxy::Initialize()
{
}

/// Destroys the window
bool wbAuiToolBarSpacerProxy::DestroyElement()
{
    // Handled by parent
    return true;
}

/// Adds properties
void wbAuiToolBarSpacerProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The spacer width in pixels. If the proportion property is non-zero, the width will be ignored."),
        wxVariant(10, wxT("Width")),
        wxT("")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The stretch spacer proportion. If this is non-zero, it overrides the width in pixels. A typical value would be 1."),
        wxVariant(0, wxT("Proportion")),
        wxT("")));

    AddPlatformProperties();
}

/// Returns the names of all translatable properties in this proxy.
void wbAuiToolBarSpacerProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
}

/// Called when the user has changed a property.
wbApplyValue wbAuiToolBarSpacerProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name(prop->GetName());
    if (name == wxT("Width") || name == wxT("Proportion"))
    {
        wbAuiToolBarProxy* parent = wxDynamicCast(GetParent(), wbAuiToolBarProxy);
        if (parent && parent->GetWindow() && recreate && IsVisibleForPlatform())
        {
            parent->Reinitialise(true, true);
        }
        return wbOK;
    }
    else if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbAuiToolBarSpacerProxy::GetEnglishDescriptionElement()
{
    wxString str;
    str << wxT("Spacer") ;
    return str;
}

void wbAuiToolBarSpacerProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
}

/// Returns the title to be shown in the project tree.
wxString wbAuiToolBarSpacerProxy::GetTreeTitle() const
{
    return _("Spacer");
}


/// Add this tool to the toolbar.
bool wbAuiToolBarSpacerProxy::AddToToolBar(wxWindow* toolBar1, bool inEditor)
{
    wxAuiToolBar* toolBar = wxDynamicCast(toolBar1, wxAuiToolBar);
    if (!toolBar)
        return false;

    // Check whether the toolbar styles require a bitmap,
    // or just text, or both.
    wbAuiToolBarProxy* parent = wxDynamicCast(GetParent(), wbAuiToolBarProxy);
    if (!parent)
        return false;

    long windowStyle = parent->GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    int width = (int) GetPropertyLong(wxT("Width"));
    int proportion = (int) GetPropertyLong(wxT("Proportion"));

    if (proportion < 1)
    {
        toolBar->AddSpacer(width);
    }
    else
    {
        toolBar->AddStretchSpacer(proportion);
    }

    return true;
}

/// Generate C++ code for this element.
wxString wbAuiToolBarSpacerProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = GetParent()->GetIdentifierOrMemberCheckIndependence();

    int width = (int) GetPropertyLong(wxT("Width"));
    int proportion = (int) GetPropertyLong(wxT("Proportion"));

    if (proportion < 1)
    {
        str << wxT("\t") << parentVariable << wxT("->AddSpacer(") << width << wxT(");\n");
    }
    else
    {
        str << wxT("\t") << parentVariable << wxT("->AddStretchSpacer(") << proportion << wxT(");\n");
    }

    return str;
}


#endif
    // wbUSE_TOOLBAR

#endif
    // wbUSE_AUI_TOOLBAR
