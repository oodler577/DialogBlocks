/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxytoolbar.cpp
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

#include "bitmaps/blanktool.xpm"

#if wbUSE_TOOLBAR || wbUSE_STATUSBAR
#include "wbproxytoolbar.h"
#endif

#if wbUSE_FRAME_EDITOR
#include "wbproxyframe.h"
#endif

class wbToolBar: public wxBestToolBar
{
    DECLARE_CLASS(wbToolBar)
    DECLARE_EVENT_TABLE()
public:
    wbToolBar(wbToolBarProxy* proxy, wxWindow* parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition, const wxSize& sz = wxDefaultSize, long style = wxTB_HORIZONTAL|wxNO_BORDER):
      wxBestToolBar(parent, id, pos, sz, style)
    {
        m_proxy = proxy;
    }

    void OnTool(wxCommandEvent& event);

    wbToolBarProxy* m_proxy;
};

IMPLEMENT_CLASS(wbToolBar, wxBestToolBar)

BEGIN_EVENT_TABLE(wbToolBar, wxBestToolBar)
    EVT_TOOL(wxID_ANY, wbToolBar::OnTool)
END_EVENT_TABLE()

void wbToolBar::OnTool(wxCommandEvent& event)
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
IMPLEMENT_DYNAMIC_CLASS(wbToolBarProxy, wbControlProxy)

/// Destroys the sizer.
bool wbToolBarProxy::DestroyElement()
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
bool wbToolBarProxy::CreateElement(bool inEditor)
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

        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        long toolSeparation = GetPropertyLong(wxT("Tool separation"));
        long toolPacking = GetPropertyLong(wxT("Tool packing"));
        long marginX = GetPropertyLong(wxT("Margin width"));
        long marginY = GetPropertyLong(wxT("Margin height"));
        long bitmapX = GetPropertyLong(wxT("Bitmap width"));
        long bitmapY = GetPropertyLong(wxT("Bitmap height"));

        if (inEditor)
        {
#if BESTTOOLBAR_ISAUI
            style = 0;
#endif

            m_window = new wbToolBar(this, parent, -1, pt, sz, style);
        }
        else
            m_window = new wxToolBar(parent, -1, pt, sz, style);

        wxBestToolBar* bestToolBar = wxDynamicCast(m_window, wxBestToolBar);
        wxToolBar* toolBar = wxDynamicCast(m_window, wxToolBar);
        wxAuiToolBar* auiToolBar = wxDynamicCast(m_window, wxAuiToolBar);

        if (toolBar)
        {
            toolBar->SetToolPacking(toolPacking);
            toolBar->SetToolSeparation(toolSeparation);
            toolBar->SetToolBitmapSize(wxSize(bitmapX, bitmapY));
            toolBar->SetMargins(marginX, marginY);
        }
        else if (auiToolBar)
        {
            auiToolBar->SetToolPacking(toolPacking);
            auiToolBar->SetToolSeparation(toolSeparation);
            auiToolBar->SetToolBitmapSize(wxSize(bitmapX, bitmapY));
            auiToolBar->SetMargins(marginX, marginY);
        }

        HideIfNecessary(inEditor, m_window);

        // Set the toolbar to the frame if it's the main toolbar
        if (mainToolBar
#if wbUSE_AUI_SUPPORT
            && !IsAuiChild()
#endif
            )
        {
            if (frameEmulator)
            {
                if (bestToolBar)
                    frameEmulator->SetToolBar(bestToolBar);
            }
            if (frame)
                frame->SetToolBar(toolBar);
        }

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
void wbToolBarProxy::Reinitialise(bool createWindows, bool inEditor)
{
    wxToolBar* toolBar = wxDynamicCast(GetWindow(), wxToolBar);
    wxAuiToolBar* auiToolBar = wxDynamicCast(GetWindow(), wxAuiToolBar);
    if (toolBar || auiToolBar)
    {
        if (toolBar)
            toolBar->ClearTools();
        else if (auiToolBar)
            auiToolBar->ClearTools();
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
                tool->AddToToolBar(GetWindow(), inEditor);
            }

            node = node->GetNext();
        }
        if (toolBar)
            toolBar->Realize();
        else if (auiToolBar)
            auiToolBar->Realize();
    }
}

/// Allows a proxy class to take action after
/// addition of a child
void wbToolBarProxy::OnAddChild(wbProxy* proxy)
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
void wbToolBarProxy::OnRemoveChild(wbProxy* proxy, int flags)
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
void wbToolBarProxy::OnRecreateChild(wbProxy* WXUNUSED(proxy))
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
bool wbToolBarProxy::OnRemoveChildWindowFromParent(wbProxy* childProxy)
{
    wbWindowProxy* winChildProxy = wxDynamicCast(childProxy, wbWindowProxy);
    if (winChildProxy && winChildProxy->GetWindow())
    {
        if (GetWindow() && GetWindow()->IsShown())
        {
            wxToolBar* toolBar = wxDynamicCast(GetWindow(), wxToolBar);
            wxAuiToolBar* auiToolBar = wxDynamicCast(GetWindow(), wxAuiToolBar);
            wxASSERT(toolBar != NULL || auiToolBar != NULL);

            if (toolBar)
                toolBar->RemoveTool(winChildProxy->GetWindow()->GetId());
            else if (auiToolBar)
                auiToolBar->DeleteTool(winChildProxy->GetWindow()->GetId());

            return true;
        }
    }

    return false;
}

/// Allows a proxy class to take action after
/// a child has been shown in the editor
void wbToolBarProxy::OnShowChild(wbProxy* proxy)
{
}

/// Called when updating the whole layout:
/// different proxies have different ways
/// of laying themselves out.
void wbToolBarProxy::DoLayout()
{
    wbWindowProxy::DoLayout();
}

#if !wxCHECK_VERSION(2, 5, 0)
    // show the text and the icons alongside, not vertically stacked (Win32/GTK)
#define    wxTB_HORZ_LAYOUT 0x0800
#define    wxTB_HORZ_TEXT   wxTB_HORZ_LAYOUT | wxTB_TEXT
#endif

/// Adds properties.
void wbToolBarProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_TOOLBAR"), -1, wxT("wxToolBar"));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    GetProperties().AddProperty(
        new wbProperty(
        _("The tool bitmap width. Note that this is the size of the bitmap you pass to wxToolBar::AddTool, and not the eventual size of the tool button."),
        wxVariant((long) wbDEFAULT_TOOL_BITMAP_WIDTH, wxT("Bitmap width"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The tool bitmap height. Note that this is the size of the bitmap you pass to wxToolBar::AddTool, and not the eventual size of the tool button."),
        wxVariant((long) wbDEFAULT_TOOL_BITMAP_HEIGHT, wxT("Bitmap height"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Left margin, right margin and inter-tool separation value. The default value is 0."),
        wxVariant((long) wbDEFAULT_TOOL_MARGIN_X, wxT("Margin width"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Top margin, bottom margin and inter-tool separation value. The default value is 0."),
        wxVariant((long) wbDEFAULT_TOOL_MARGIN_Y, wxT("Margin height"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The value used for spacing tools. The default value is 1."),
        wxVariant((long) wbDEFAULT_TOOL_PACKING, wxT("Tool packing"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The default separator size. The default value is 5."),
        wxVariant((long) wbDEFAULT_TOOL_SEPARATION, wxT("Tool separation"))));

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Gives the toolbar a flat look (Windows and GTK+ only)."),
            wxVariant((bool) true, wxT("wxTB_FLAT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTB_FLAT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Makes the toolbar floatable and dockable (GTK only)."),
            wxVariant((bool) false, wxT("wxTB_DOCKABLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTB_DOCKABLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies horizontal layout (default)."),
            wxVariant((bool) true, wxT("wxTB_HORIZONTAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("orientation"), // exclusivity group name
            wxTB_HORIZONTAL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies vertical layout."),
            wxVariant((bool) false, wxT("wxTB_VERTICAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("orientation"), // exclusivity group name
            wxTB_VERTICAL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Shows the text in the toolbar buttons; by default only icons are shown."),
            wxVariant((bool) false, wxT("wxTB_TEXT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTB_TEXT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies no icons in the toolbar buttons; by default they are shown."),
            wxVariant((bool) false, wxT("wxTB_NOICONS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTB_NOICONS));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies no divider (border) above the toolbar (Windows only)."),
            wxVariant((bool) false, wxT("wxTB_NODIVIDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTB_NODIVIDER));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies no alignment with the parent window (Windows only)."),
            wxVariant((bool) false, wxT("wxTB_NOALIGN")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTB_NOALIGN));
        
        // 2.5.x
        wbProperty* horzLayoutProp = GetProperties().AddProperty(
            new wbProperty(
            _("Show the text and the icons alongside, not vertically stacked (Windows and GTK+ 2 only). This style must be used with wxTB_TEXT."),
            wxVariant((bool) false, wxT("wxTB_HORZ_LAYOUT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTB_HORZ_LAYOUT));
        horzLayoutProp->SetMinMaxVersion(wxT("2.5.0"), wxT(""));
        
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
wbApplyValue wbToolBarProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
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
wxString wbToolBarProxy::GenerateCPPCode(int codeStyle)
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

    if (GetParent() && !IsIndependent() && GetParent()->IsKindOf(CLASSINFO(wbFrameProxy))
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

    if (!IsIndependent())
        str << GenerateCreation(codeStyle, thisVariable);    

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

/// Generate the contents of CreateControls()
wxString wbToolBarProxy::GenerateCPPCreateControls(int codeStyle)
{
    wxString str;
    wxString thisVariable = GetIdentifierOrMemberCheckIndependence();
    wxString className = GetPropertyString(wxT("Class"));
    str << wxT("\t") << className << wxT("* ") << thisVariable << wxT(" = this;\n");
    str << GenerateCreation(codeStyle, thisVariable);
    return str;
}

/// Generate the contents of CreateControls()
wxString wbToolBarProxy::GenerateCreation(int codeStyle, const wxString& thisVariable)
{
    wxString str;

    long toolSeparation = GetPropertyLong(wxT("Tool separation"));
    long toolPacking = GetPropertyLong(wxT("Tool packing"));
    long marginX = GetPropertyLong(wxT("Margin width"));
    long marginY = GetPropertyLong(wxT("Margin height"));
    long bitmapX = GetPropertyLong(wxT("Bitmap width"));
    long bitmapY = GetPropertyLong(wxT("Bitmap height"));

    if (toolSeparation != wbDEFAULT_TOOL_SEPARATION)
        str << wxT("\t") << thisVariable << wxT("->SetToolSeparation(") << toolSeparation << wxT(");\n");
    if (toolPacking != wbDEFAULT_TOOL_PACKING)
        str << wxT("\t") << thisVariable << wxT("->SetToolPacking(") << toolPacking << wxT(");\n");
    if (marginX != wbDEFAULT_TOOL_MARGIN_X || marginY != wbDEFAULT_TOOL_MARGIN_Y)
        str << wxT("\t") << thisVariable << wxT("->SetMargins(") << marginX << wxT(", ") << marginY << wxT(");\n");
    if (bitmapX != wbDEFAULT_TOOL_BITMAP_WIDTH || bitmapY != wbDEFAULT_TOOL_BITMAP_HEIGHT)
        str << wxT("\t") << thisVariable << wxT("->SetToolBitmapSize(wxSize(") << bitmapX << wxT(", ") << bitmapY << wxT("));\n");   

    // Create child elements if we have any
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        //wbControlProxy *child = wxDynamicCast(node->GetData(), wbControlProxy);
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy );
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

    return str;
}

/// Returns TRUE if this proxy's GenerateCPPCode generates
/// child proxy code from within its own generator -- so don't repeat.
bool wbToolBarProxy::GeneratesCPPChildCode()
{
    // Should only return true if isn't an independent class
    return !IsIndependent();
}

/// Make an English description of the control or sizer.
wxString wbToolBarProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxToolBar");
    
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

void wbToolBarProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

/// Finds the tool item proxy based on id
wbToolBarButtonProxy* wbToolBarProxy::FindToolBarButtonProxy(wxWindowID id)
{
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbToolBarButtonProxy* buttonProxy = wxDynamicCast(node->GetData(), wbToolBarButtonProxy);
        if (buttonProxy && id == buttonProxy->m_toolId)
            return buttonProxy;

        node = node->GetNext();
    }
    return NULL;
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbToolBarProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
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
bool wbToolBarProxy::SwitchAuiManagerStatus(bool isAuiManager)
{
    // Don't every make this an AUI manager
    return true;
}

/// Switch this window to or from AUI managed status
bool wbToolBarProxy::SwitchAuiManagedStatus(bool isAuiManaged)
{
    wbFrameEmulator* frameEmulator = wxDynamicCast(FindParentWindow(false), wbFrameEmulator);
    wxWindow* clientWindow = NULL;
    if (frameEmulator)
        clientWindow = frameEmulator->GetClientWindow();

    if (isAuiManaged)
    {
        if (frameEmulator)
        {
            // Put the toolbar into the client window if necessary,
            // so it can be managed by AUI.
            wxToolBar* toolBar = wxDynamicCast(GetWindow(), wxToolBar);
            wxAuiToolBar* auiToolBar = wxDynamicCast(GetWindow(), wxAuiToolBar);
            if ((toolBar || auiToolBar) && (GetWindow()->GetParent() == frameEmulator))
            {
                frameEmulator->SetToolBar(NULL);
                GetWindow()->Reparent(clientWindow);
            }
        }

        AddAuiPane();
    }
    else
    {
        if (frameEmulator)
        {
            // Take the toolbar out of the client window if necessary,
            wxBestToolBar* bestToolBar = wxDynamicCast(GetWindow(), wxBestToolBar);
            if (bestToolBar && (GetWindow()->GetParent() == clientWindow))
            {
                frameEmulator->SetToolBar(bestToolBar);
                bestToolBar->Reparent(frameEmulator);
            }
        }

        RemoveAuiPane();
    }

    return true;
}
#endif

IMPLEMENT_DYNAMIC_CLASS(wbToolBarButtonProxy, wbControlProxy)

/// Creates the window.
bool wbToolBarButtonProxy::CreateElement(bool inEditor)
{
    return true;
}

/// Do initialisation after first creation of element
void wbToolBarButtonProxy::Initialize()
{
    wxString idName = GetPropertyString(wxT("Id name"));
    if (!idName.IsEmpty())
    {
        ReallocateNewWindowNamesAndIds(wbALLOCATE_ID_NAME|wbALLOCATE_ID_VALUE|wbALLOCATE_GLOBALLY);
    }
}

/// Destroys the window
bool wbToolBarButtonProxy::DestroyElement()
{
    // Handled by parent
    return true;
}

/// Adds properties
void wbToolBarButtonProxy::AddProperties(wbProxy* parent)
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
        wxT("Specify whether the tool item is normal, checked or radio style.\
 If radio, other buttons in the group will be unchecked when this is checked.\
 If dropdown (2.9+ only), a menu can be associated with the tool via wxToolBar::SetDropdownMenu and will be shown when the button is clicked."),
        wxVariant(wxT("Normal"), wxT("Kind")),
        wxT("choice"));

    wxArrayString choices;
    choices.Add(wxT("Normal"));
    choices.Add(wxT("Check"));
    choices.Add(wxT("Radio"));
    choices.Add(wxT("Dropdown"));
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
void wbToolBarButtonProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    properties.Add(wxT("Label"));
    properties.Add(wxT("Help text"));
    properties.Add(wxT("Tooltip"));
}

/// Called when the user has changed a property.
wbApplyValue wbToolBarButtonProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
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

        wbToolBarProxy* parent = wxDynamicCast(GetParent(), wbToolBarProxy);
        if (parent)
        {
            // We don't need to recreate if we're not using text labels
            long windowStyle = parent->GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
            
            if (parent->GetWindow() && recreate && IsVisibleForPlatform() && ((windowStyle & wxTB_TEXT) == wxTB_TEXT))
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
        wbToolBarProxy* parent = wxDynamicCast(GetParent(), wbToolBarProxy);
        if (parent)
        {
            // We don't need to recreate if we're not using icons
            long windowStyle = parent->GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
            if (parent->GetWindow() && recreate && IsVisibleForPlatform() && ((windowStyle & wxTB_NOICONS) != wxTB_NOICONS))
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
    else if ( name == wxT("Enabled") )
    {
        wbToolBarProxy* parent = wxDynamicCast(GetParent(), wbToolBarProxy);
        if (recreate && parent && parent->GetWindow())
        {
            wxToolBar* toolBar = wxDynamicCast(parent->GetWindow(), wxToolBar);
            wxAuiToolBar* auiToolBar = wxDynamicCast(parent->GetWindow(), wxAuiToolBar);
            if (m_toolId != -1)
            {
                if (toolBar)
                    toolBar->EnableTool(m_toolId, prop->GetVariant().GetBool());
                else if (auiToolBar)
                    auiToolBar->EnableTool(m_toolId, prop->GetVariant().GetBool());
            }
        }

        return wbOK;
    }
    else if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbToolBarButtonProxy::GetEnglishDescriptionElement()
{
    wxString str;
    str << wxT("Tool button") ;
    
    wbConvertTextToHTML(str);

    return str;
}

void wbToolBarButtonProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_MENU_SELECTED,
        wxT("wxEVT_COMMAND_MENU_SELECTED"),
        wxT("EVT_MENU( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Click"),
        _("This handler is called when the user clicks on the menu item."));
    EnumerateUpdateEventHandler(infos);
}

/// Returns the title to be shown in the project tree.
wxString wbToolBarButtonProxy::GetTreeTitle() const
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
bool wbToolBarButtonProxy::AddToToolBar(wxWindow* win, bool inEditor)
{
    wxToolBar* toolBar = wxDynamicCast(win, wxToolBar);
    wxAuiToolBar* auiToolBar = wxDynamicCast(win, wxAuiToolBar);

    // Check whether the toolbar styles require a bitmap,
    // or just text, or both.
    wbToolBarProxy* parent = wxDynamicCast(GetParent(), wbToolBarProxy);
    if (!parent)
        return false;

    long windowStyle = parent->GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxBitmap toolBitmap;
    wxBitmap toolBitmapDisabled;
    wxString toolLabel = GetPropertyString(wxT("Label"));
    wxString toolTip = GetPropertyString(wxT("Tooltip"));
    wxString helpText = GetPropertyString(wxT("Help text"));

    bool isLoaded = false;

    if ((windowStyle & wxTB_NOICONS) != wxTB_NOICONS)
    {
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
    }

    wxString kindStr = GetPropertyString(wxT("Kind"));
    wxItemKind kind = wxITEM_NORMAL;
    if (kindStr == wxT("Check"))
        kind = wxITEM_CHECK;
    else if (kindStr == wxT("Radio"))
        kind = wxITEM_RADIO;
    else if (kindStr == wxT("Dropdown"))
    {
#if wxCHECK_VERSION(2,9,0)
        kind = wxITEM_DROPDOWN;
#else
        kind = wxITEM_NORMAL;
#endif
    }

    static long id = 10000;
    id ++;

    long i = id;
    if (!inEditor)
        i = GetSuitableId(inEditor);

    m_toolId = i;

    if (toolBar)
        toolBar->AddTool(i, toolLabel, toolBitmap, toolBitmapDisabled, kind, toolTip, helpText);
    else if (auiToolBar)
        auiToolBar->AddTool(i, toolLabel, toolBitmap, toolBitmapDisabled, kind, toolTip, helpText, NULL);

    bool enabled = !HasProperty(wxT("Enabled")) || GetPropertyBool(wxT("Enabled"));
    if (!enabled && !inEditor)
    {
        if (toolBar)
            toolBar->EnableTool(i, false);
        else if (auiToolBar)
            auiToolBar->EnableTool(i, false);
    }
        
    return true;
}

/// Generate C++ code for this element.
wxString wbToolBarButtonProxy::GenerateCPPCode(int codeStyle)
{
    wbDialogModuleClientData* clientData = GetClientData();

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
    else if (kindStr == wxT("Dropdown"))
        kind = wxT("wxITEM_DROPDOWN");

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
        str << idName << wxT(", ") << GenerateQuotedString(label) << wxT(", ");
        str << thisVariable << wxT("Bitmap") << wxT(", ") << thisVariable << wxT("BitmapDisabled, ") ;
        str << kind << wxT(", ") << GenerateQuotedString(toolTip, true) << wxT(", ");
        str << helpText << wxT(");\n");
    }
    if (!enabled)
        str << wxT("\t") << parentVariable << wxT("->EnableTool(") << idName << wxT(", false);\n");

    return str;
}

/// Returns all the image filenames referenced by this object.
void wbToolBarButtonProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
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

IMPLEMENT_DYNAMIC_CLASS(wbToolBarSeparatorProxy, wbControlProxy)

/// Creates the window.
bool wbToolBarSeparatorProxy::CreateElement(bool inEditor)
{
    return true;
}

/// Do initialisation after first creation of element
void wbToolBarSeparatorProxy::Initialize()
{
}

/// Destroys the window
bool wbToolBarSeparatorProxy::DestroyElement()
{
    // TODO
    return true;
}

/// Adds properties
void wbToolBarSeparatorProxy::AddProperties(wbProxy* parent)
{
    AddPlatformProperties();
}

/// Called when the user has changed a property.
wbApplyValue wbToolBarSeparatorProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;
    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbToolBarSeparatorProxy::GetEnglishDescriptionElement()
{
    wxString str;
    str << wxT("Separator") ;
    
    wbConvertTextToHTML(str);

    return str;
}

void wbToolBarSeparatorProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
}

/// Returns the title to be shown in the project tree.
wxString wbToolBarSeparatorProxy::GetTreeTitle() const
{
    return wxT("----------");
}

/// Add this tool to the toolbar.
bool wbToolBarSeparatorProxy::AddToToolBar(wxWindow* win, bool WXUNUSED(inEditor))
{
    wxToolBar* toolBar = wxDynamicCast(win, wxToolBar);
    wxAuiToolBar* auiToolBar = wxDynamicCast(win, wxAuiToolBar);

    if (toolBar)
        toolBar->AddSeparator();
    else if (auiToolBar)
        auiToolBar->AddSeparator();
        
    return true;
}

/// Generate C++ code for this element.
wxString wbToolBarSeparatorProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;
    wxString parentVariable = GetParent()->GetIdentifierOrMemberCheckIndependence();
    str << wxT("\t") << parentVariable << wxT("->AddSeparator();\n") ;

    return str;
}

#endif
    // wbUSE_TOOLBAR

#if wbUSE_STATUSBAR

IMPLEMENT_DYNAMIC_CLASS(wbStatusBarProxy, wbWindowProxy)

/// Destroys the sizer.
bool wbStatusBarProxy::DestroyElement()
{
    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wbFrameEmulator* frameEmulator = wxDynamicCast(FindParentWindow(false), wbFrameEmulator);
        wbPreviewFrame* frame = wxDynamicCast(parent, wbPreviewFrame);
        
        if (GetParent() && (frameEmulator || frame) && GetParent()->IsKindOf(CLASSINFO(wbFrameProxy)))
        {
            // Reset the statusbar to the frame if it's the main statusbar
            if (frameEmulator)
                frameEmulator->SetStatusBar(NULL);
            if (frame)
                frame->SetStatusBar(NULL);
        }
    }
    
    return wbWindowProxy::DestroyElement();
}

/// Creates the element.
bool wbStatusBarProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wbFrameEmulator* frameEmulator = wxDynamicCast(FindParentWindow(false), wbFrameEmulator);
        wbPreviewFrame* frame = wxDynamicCast(parent, wbPreviewFrame);

        bool mainStatusBar = false;

        if (GetParent())
        {
            if (frameEmulator && GetParent()->IsKindOf(CLASSINFO(wbFrameProxy)))
            {
                // Don't use client window if it's the frame emulator.
                parent = FindParentWindow(false);
                mainStatusBar = true;
            }
            else if (frame && GetParent()->IsKindOf(CLASSINFO(wbFrameProxy)))
            {
                mainStatusBar = true;
            }
        }

        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

#ifdef __GTK__
        // Disable in emulator, since we don't want the user to resize the preview in situ.
        if (frameEmulator && (style & wxST_SIZEGRIP))
            style -= wxST_SIZEGRIP;
#endif

/* TODO: maybe set the size, at least, if specified.
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
*/
        wxStatusBar* statusbar = new wxStatusBar(parent, -1, style);
        m_window = statusbar;

        // TODO: set statusbar properties

        HideIfNecessary(inEditor, m_window);

        size_t fieldCount = (size_t) GetPropertyLong(wxT("Field count"));
        statusbar->SetFieldsCount(fieldCount);

        if (fieldCount > 0)
        {
            wxArrayString textFields;
            wxArrayInt textWidths;
            ParseFields(GetPropertyString(wxT("Field text")), textFields);
            if (fieldCount == textFields.GetCount())
            {
                size_t i;
                for (i = 0; i < fieldCount; i++)
                    statusbar->SetStatusText(textFields[i], i);
            }
            ParseFields(GetPropertyString(wxT("Field widths")), textWidths);
            if (fieldCount == textWidths.GetCount())
            {
                int* widths = new int[fieldCount];
                size_t i;
                for (i = 0; i < fieldCount; i++)
                    widths[i] = textWidths[i];
                statusbar->SetStatusWidths(fieldCount, widths);
                delete[] widths;
            }
        }

        // Set the statusbar to the frame if it's the main statusbar
        if (mainStatusBar)
        {
            if (frameEmulator)
                frameEmulator->SetStatusBar(statusbar);
            if (frame)
                frame->SetStatusBar(statusbar);
        }

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);

        Reinitialise();

    }
    return (m_window != NULL);
}

/// Reinitialise the children
void wbStatusBarProxy::Reinitialise(bool createWindows)
{
    wxStatusBar* statusBar = wxDynamicCast(GetWindow(), wxStatusBar);
    if (statusBar)
    {
#if 0
        toolBar->ClearTools();
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbControlProxy* tool = wxDynamicCast(node->GetData(), wbControlProxy);
            if (tool)
            {
                if (createWindows)
                    tool->CreateElements(true);
                tool->AddToToolBar(toolBar, true);
            }

            node = node->GetNext();
        }
        toolBar->Realize();
#endif
    }
}

/// Allows a proxy class to take action after
/// addition of a child
void wbStatusBarProxy::OnAddChild(wbProxy* proxy)
{
    // ClearTools doesn't work properly on wxGTK
#ifdef __WXGTK__
    if (GetWindow() && IsVisibleForPlatform())
        RecreateElementHierarchy();
#else
    Reinitialise();
#endif
}

/// Allows a proxy class to take action after
/// removal of a child
void wbStatusBarProxy::OnRemoveChild(wbProxy* WXUNUSED(proxy), int WXUNUSED(flags))
{
//    Reinitialise();
}

/// Allows a proxy class to take action after
/// recreation of a child
void wbStatusBarProxy::OnRecreateChild(wbProxy* WXUNUSED(proxy))
{
//    Reinitialise();
}

/// Allows a proxy class to take action after
/// a child has been shown in the editor
void wbStatusBarProxy::OnShowChild(wbProxy* proxy)
{
}

/// Called when updating the whole layout:
/// different proxies have different ways
/// of laying themselves out.
void wbStatusBarProxy::DoLayout()
{
    wbWindowProxy::DoLayout();
}

/// Adds properties.
void wbStatusBarProxy::AddProperties(wbProxy* parent)
{
#if 1
    AddEssentialWindowProperties(wxT("ID_STATUSBAR"), -1, wxT("wxStatusBar"));
#else
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_STATUSBAR"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    {
#if wbUSE_CONTROLDERIVATION
        stPropertyCategory category(wxTRANSLATE("Class"));
#endif
        GetProperties().AddProperty(
            new wbProperty(_("The window class name. You may have a custom class you wish to use."),
            wxVariant(wxT("wxStatusBar"), wxT("Class"))));
    }

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theControl. Leave blank if you don't need a member variable for this control."),
        wxVariant(wxT(""), wxT("Member variable name"))));
#endif

    AddHelpProperties();
    AddVisualProperties();
//    AddVariableProperties();

    GetProperties().AddProperty(
        new wbProperty(
        _("The number of status fields."),
        wxVariant((long) 2, wxT("Field count"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial text for the status fields, separated by the pipe character (|)."),
        wxVariant(wxT(""), wxT("Field text")),
        wxT("stringlist") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The status field widths. There are two types of fields: fixed widths one and variable width fields. For the fixed width fields you should specify their (constant) width in pixels. For the variable width fields, specify a negative number which indicates how should the field expand: the space left for all variable width fields is divided between them according to the absolute value of this number. A variable width field with width of -2 gets twice as much of it as a field with width -1 and so on."),
        wxVariant(wxT(""), wxT("Field widths")),
        wxT("multiline") // editor
        ));

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("On Windows, displays a gripper at right-hand side of the status bar."),
            wxVariant((bool) true, wxT("wxST_SIZEGRIP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxST_SIZEGRIP));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
    }

    // Unfortunately we can't determine the type of
    // the parent at this point
    // if (GetParent()->IsKindOf(CLASSINFO(wbSizerProxy)))
    //if (GetParent()->IsKindOf(CLASSINFO(wbSizerProxy)))
        AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyBool(wxT("wxNO_BORDER"), (bool) true, false);
}

/// Returns the names of all translatable properties in this proxy.
void wbStatusBarProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    properties.Add(wxT("Field text"));
}

/// Called when the user has changed a property.
wbApplyValue wbStatusBarProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());
    if (name == wxT("Field count"))
    {
        wxStatusBar* statusBar = (wxStatusBar*) m_window;
        if (statusBar)
        {
            statusBar->SetFieldsCount(prop->GetVariant().GetLong());
        }
        return wbOK;
    }
    else if (name == wxT("Field widths") || name == wxT("Field text"))
    {
        // TODO: this is lazy, we should set the widths or text
        // explicitly
        if (recreate && IsVisibleForPlatform())
            RecreateElementHierarchy();
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbStatusBarProxy::GenerateCPPCode(int codeStyle)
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
        idName + wxT(", ") + styleList );

#if 0
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        str << wxT("\t") << memberVariableName << wxT(" = ") << thisVariable << wxT(";\n");
#endif

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);

    size_t fieldCount = GetPropertyLong(wxT("Field count"));
    str << wxT("\t") << thisVariable << wxT("->SetFieldsCount(") << (long) fieldCount << wxT(");\n");

    if (fieldCount > 0)
    {
        wxArrayString textFields;
        wxArrayInt textWidths;
        ParseFields(GetPropertyString(wxT("Field text")), textFields);
        if (fieldCount == textFields.GetCount())
        {
            size_t i;
            for (i = 0; i < fieldCount; i++)
            {
                str << wxT("\t") << thisVariable << wxT("->SetStatusText(");
                str << GenerateQuotedString(textFields[i]) << wxT(", ") << i << wxT(");\n");
            }
        }
        ParseFields(GetPropertyString(wxT("Field widths")), textWidths);
        if (fieldCount == textWidths.GetCount())
        {
            str << wxT("\tint ") << thisVariable << wxT("Widths[") << fieldCount << wxT("];\n");
            size_t i;
            for (i = 0; i < fieldCount; i++)
            {
                str << wxT("\t") << thisVariable << wxT("Widths[") << i << wxT("] = ") << textWidths[i] << wxT(";\n");
            }
            str << wxT("\t") << thisVariable << wxT("->SetStatusWidths(");
            str << fieldCount << wxT(", ") << thisVariable << wxT("Widths);\n");
        }
    }
#if 0
    long toolPacking = GetPropertyLong(wxT("Tool packing"));
    long marginX = GetPropertyLong(wxT("Margin width"));
    long marginY = GetPropertyLong(wxT("Margin height"));
    long bitmapX = GetPropertyLong(wxT("Bitmap width"));
    long bitmapY = GetPropertyLong(wxT("Bitmap height"));

    if (toolSeparation != wbDEFAULT_TOOL_SEPARATION)
        str << wxT("\t") << thisVariable << wxT("->SetToolSeparation(") << toolSeparation << wxT(");\n");
    if (toolPacking != wbDEFAULT_TOOL_PACKING)
        str << wxT("\t") << thisVariable << wxT("->SetToolPacking(") << toolPacking << wxT(");\n");
    if (marginX != wbDEFAULT_TOOL_MARGIN_X || marginY != wbDEFAULT_TOOL_MARGIN_Y)
        str << wxT("\t") << thisVariable << wxT("->SetMargins(") << marginX << wxT(", ") << marginY << wxT(");\n");
    if (bitmapX != wbDEFAULT_TOOL_BITMAP_WIDTH || bitmapY != wbDEFAULT_TOOL_BITMAP_HEIGHT)
        str << wxT("\t") << thisVariable << wxT("->SetToolBitmapSize(wxSize(") << bitmapX << wxT(", ") << bitmapY << wxT("));\n");   

    // Create child elements if we have any
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
//        wbStatusBarToolBaseProxy *child = wxDynamicCast(node->GetData(), wbStatusBarToolBaseProxy);
        wbControlProxy *child = wxDynamicCast(node->GetData(), wbControlProxy);
        if (child)
        {
            str << child->GenerateCPPCode(codeStyle);
            str << wxT("\n");
        }
        node = node->GetNext();
    }
    str << wxT("\t") << thisVariable << wxT("->Realize();\n");
#endif

    if (codeStyle & wbCODE_SIZER)
    {
        str << GenerateCPPCodeAddToParent();
    }
    if (GetParent() && GetParent()->IsKindOf(CLASSINFO(wbFrameProxy)))
    {
        str << wxT("\t") << GetParent()->GetIdentifierOrMemberCheckIndependence() << wxT("->SetStatusBar(") << thisVariable << wxT(");\n");
    }

    return str;
}

/// Make an English description of the control or sizer.
wxString wbStatusBarProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxStatusBar");
    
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

void wbStatusBarProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    EnumerateUpdateEventHandler(infos);
}

/// Parses the pipe-separated fields
bool wbStatusBarProxy::ParseFields(const wxString& value, wxArrayString& fields)
{
    fields.Empty();
    
    wxStringTokenizer tokenizer(value, wxT("|,"));
    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();
        token.Trim(true);
        token.Trim(false);
        fields.Add(token);
    }
    return true;
}

/// Parses the pipe-separated fields
bool wbStatusBarProxy::ParseFields(const wxString& value, wxArrayInt& fields)
{
    fields.Empty();
    wxArrayString strFields;

    if (!ParseFields(value, strFields))
        return false;

    size_t i;
    for (i = 0; i < strFields.GetCount(); i++)
    {
        wxString s(strFields[i]);
        fields.Add(wxAtoi(s));
    }

    return true;
}


#endif
    // wbUSE_STATUSBAR

