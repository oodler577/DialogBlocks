/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxywindows.cpp
// Purpose:     Dialog control proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxywindows.cpp,v 1.82 2008/01/21 04:58:02 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/variant.h>
#include <wx/splitter.h>
#include <wx/laywin.h>
#include <wx/tokenzr.h>
#include <wx/filename.h>
#include <wx/wfstream.h>
#include <wx/grid.h>
#include <wx/cshelp.h>
#include <wx/wizard.h>
#include <wx/listbook.h>
#include <wx/propdlg.h>
#include <wx/choicebk.h>
#include <wx/html/htmlwin.h>

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmimage.h"

#include "datautils/datautils.h"

#include "wbdocview.h"
#include "wbpropeditor.h"
#include "wbproxy.h"
#include "wbutils.h"
#include "wbxrcexporter.h"
#include "wbmodule.h"
#include "sourcefile.h"
#include "wbproxyframe.h"
#include "wbproxytoolbar.h"
#include "dialogblocks.h"
#include "symbols.h"
#include "wbwizard.h"
#if wbUSE_PROPERTYSHEETDIALOG
#include "wbpropsheetemulator.h"
#endif
#include "wbproxybooks.h"
#include "eventeditor.h"
#include "wbelementderivationdlg.h"

#include "bitmaps/nobitmap.xpm"
#include "bitmaps/noicon16x16.xpm"

#if wbUSE_GRID_BAG_SIZER
#include "wx/gbsizer.h"
#endif

#if wbUSE_AUI_SUPPORT
#include "wbproxywindowsaui.h"
#include "wx/aui/auibook.h"
#endif

#if wbUSE_TOOLBOOK
#include "wx/toolbook.h"
#endif

#if wbUSE_DATA_EXCHANGE
#include "wbdataexchangeclassmanager.h"
#include "wbdataexchangewizard.h"
#endif

#if wbUSE_AUI_TOOLBAR
#include "wbproxyauitoolbar.h"
#endif

#include "uiutils/scrollingwizard.h"

// Explicitly setting the min size can cause problems.
#ifdef DEVELOPMENT_VERSION
#define SET_MIN_SIZE 1
#else
#define SET_MIN_SIZE 1
#endif

IMPLEMENT_CLASS(wbWindowProxy, wbProxy)

/// Do initialisation: calls AddProperties(). Used for brand new elements.
bool wbWindowProxy::Create(wbProxy* parent)
{
    AddProperties(parent);

#if wbUSE_AUI_SUPPORT
    wbWindowProxy* parentWindow = wxDynamicCast(parent, wbWindowProxy);
    if (parentWindow && parentWindow->IsAuiManager() &&
        !(parentWindow->IsKindOf(CLASSINFO(wbFrameProxy)) &&
                   (IsKindOf(CLASSINFO(wbStatusBarProxy)) || IsKindOf(CLASSINFO(wbMenuBarProxy)))))
    {
        AddAuiChildWindowProperties();
        AllocateAuiName(parent);
    }
#endif

    if (IsAbstractClass())
    {
        if (!PromptForDerivedClassProperties(wxGetApp().GetTopWindow()))
            return false;
    }

    return true;
}

/// Do initialisation after first creation of element
void wbWindowProxy::Initialize()
{
    ReallocateNewWindowNamesAndIds(wbALLOCATE_ID_NAME|wbALLOCATE_ID_VALUE /*|wbALLOCATE_GLOBALLY */);
    UpdateTreeItem();
}

/// Returns the title to be shown in the project tree.
wxString wbWindowProxy::GetTreeTitle() const
{
    wxString className = GetPropertyString(wxT("Class"));
    if (className.IsEmpty())
        className = GetBaseTreeTitle();
    if (className.IsEmpty())
        className = m_treeTitle;

    wxString idName = GetPropertyString(wxT("Id name"));

    wxString title;
    if (!className.IsEmpty())
    {
        title = className + wxT(": ");
    }
    title += idName;

    return title;
}

/// Does the deletion for this object.
void wbWindowProxy::DoDestroy(bool deleteWindows)
{
    if (m_document)
    {
        m_document->SetProxy(NULL);
        m_document = NULL;
    }

    if (deleteWindows && m_window)
    {
        m_window->Destroy();
        m_window = NULL;
    }
    if (m_parent)
        m_parent->RemoveChild(this);
//    delete this;
}

/// Destroys the window
bool wbWindowProxy::DestroyElement()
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
        
        //bool inEditor = m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler));

        wbSizerProxy* parentSizerProxy = wxDynamicCast(m_parent, wbSizerProxy);
        if (parentSizerProxy && parentSizerProxy->GetSizer())
        {
            parentSizerProxy->GetSizer()->Detach(m_window);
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

    }
    return true;
}

/// Get the rectangle (relative to the parent window)
/// for this element.
wxRect wbWindowProxy::GetRect()
{
    wxSizerItem* sizerItem = FindSizerItem();
    if (sizerItem)
    {
        wxPoint pos = sizerItem->GetPosition();
        wxSize sz = sizerItem->GetSize();
        return wxRect(pos, sz);
    }
    else if (m_window)
        return m_window->GetRect();
    else
        return wxRect(0, 0, 0, 0);
#if 0
    if (m_window)
    {
        return m_window->GetRect();
    }
    else
        return wxRect(0, 0, 0, 0);
#endif
}

/// Get the position, from the properties.
wxPoint wbWindowProxy::GetPosition(bool convertUnit)
{
#if wbUSE_ABSOLUTE
    long x = GetPropertyLong(wxT("X"));
    long y = GetPropertyLong(wxT("Y"));
#else
    long x = -1;
    long y = -1;
#endif
    if (convertUnit)
        return ConvertUnit(wxPoint(x, y));
    else
        return wxPoint(x, y);
}

/// Get the size, from the properties.
wxSize wbWindowProxy::GetSize(bool convertUnit)
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    if (convertUnit)
        return ConvertUnit(wxSize(width, height));
    else
        return wxSize(width, height);
}

// Get a suitable id for editor or preview
int wbWindowProxy::GetSuitableId(bool inEditor)
{
    if (inEditor)
        return -1;
    int id = (int) GetPropertyLong(wxT("Id value"));
    if (id == 0)
        id = -1;
    return id;
}

/// Push event handler.
void wbWindowProxy::PushMouseHandler(bool inEditor)
{
    if (inEditor)
    {
        if (m_window && !m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)))
        {
            m_window->PushEventHandler(new wbProxyEvtHandler(this));
        }
    }
    else
    {
        if (m_window && !m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbPrototypeEvtHandler)))
        {
            m_window->PushEventHandler(new wbPrototypeEvtHandler(this));
        }
    }
}

/// Pop event handler.
void wbWindowProxy::PopMouseHandler()
{
    if (m_window &&
        (m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) ||
         m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbPrototypeEvtHandler))))
    {
        m_window->PopEventHandler(true);
    }
}

/// Push event handler for each child.
void wbWindowProxy::PushMouseHandlerChildren(bool inEditor)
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
}

/// Pop event handler for each child.
void wbWindowProxy::PopMouseHandlerChildren()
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
}


/// Returns all the image filenames referenced by this object.
void wbWindowProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
    if (imageType & wbIMAGE_BITMAP)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Texture"));
        wbAddNonDuplicateString(filenames, bitmapFilename);
    }
}

/// Returns all the include files needed by this object.
void wbWindowProxy::EnumerateIncludeFilesH(wxArrayString& includes)
{
    wbProxy::EnumerateIncludeFilesH(includes);

#if wbUSE_AUI_SUPPORT
    bool isAuiManager = GetPropertyBool(wxT("AUI manager"));
    if (isAuiManager && (includes.Index(wxT("wx/aui/framemanager.h")) == wxNOT_FOUND))
    {
        includes.Add(wxT("wx/aui/framemanager.h"));
    }
#endif
}

/// Returns all the cpp file includes needed by this object.
void wbWindowProxy::EnumerateIncludeFilesCPP(wxArrayString& includes)
{
    wbProxy::EnumerateIncludeFilesCPP(includes);

#if wbUSE_WINDOW_TEXTURES
#if 0
    wxString bitmapFilename = GetPropertyString(wxT("Texture"));
    if (!bitmapFilename.IsEmpty() && includes.Index(wxT("wx/effects.h")) == wxNOT_FOUND)
    {
        includes.Add(wxT("wx/effects.h"));
    }
#endif
#endif
}

/// Returns the names of all translatable properties in this proxy.
void wbWindowProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wxString label = GetPropertyString(wxT("Tab label"));
    if (!label.IsEmpty())
        properties.Add(wxT("Tab label"));
    properties.Add(wxT("Help text"));
    properties.Add(wxT("Tooltip text"));
}

/// Enumerate basic event handlers such as for sizing, painting, mouse and keyboard
void wbWindowProxy::EnumerateBasicEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_CREATE,
        wxT("wxEVT_CREATE"),
        wxT("EVT_WINDOW_CREATE( %FUNCTION% )"),
        wxT("wxWindowCreateEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnCreate"),
        _("This handler is called just after the window associated with the wxWindow object has been created."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_DESTROY,
        wxT("wxEVT_DESTROY"),
        wxT("EVT_WINDOW_DESTROY( %FUNCTION% )"),
        wxT("wxWindowDestroyEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnDestroy"),
        _("This handler is called just before the window associated with the wxWindow object is destroyed."),
        wbEVENT_STYLE_NOT_COMMAND|wbEVENT_STYLE_CONNECT_ONLY);

    infos->AddInfo(
        wxEVT_SIZE,
        wxT("wxEVT_SIZE"),
        wxT("EVT_SIZE( %FUNCTION% )"),
        wxT("wxSizeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnSize"),
        _("This handler is called when the window's size is changed."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_PAINT,
        wxT("wxEVT_PAINT"),
        wxT("EVT_PAINT( %FUNCTION% )"),
        wxT("wxPaintEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\twxPaintDC dc(%WINDOW%);\n"),
        wxT("OnPaint"),
        _("This handler is called when the window needs to be repainted."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_IDLE,
        wxT("wxEVT_IDLE"),
        wxT("EVT_IDLE( %FUNCTION% )"),
        wxT("wxIdleEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnIdle"),
        _("This handler is called in idle time, after other events have been processed."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_ERASE_BACKGROUND,
        wxT("wxEVT_ERASE_BACKGROUND"),
        wxT("EVT_ERASE_BACKGROUND( %FUNCTION% )"),
        wxT("wxEraseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnEraseBackground"),
        _("This handler is called when the window background needs to be repainted."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_LEFT_DOWN,
        wxT("wxEVT_LEFT_DOWN"),
        wxT("EVT_LEFT_DOWN( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnLeftDown"),
        _("This handler is called when the left mouse button is pressed down."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_LEFT_UP,
        wxT("wxEVT_LEFT_UP"),
        wxT("EVT_LEFT_UP( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnLeftUp"),
        _("This handler is called when the left mouse button is released."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_LEFT_DCLICK,
        wxT("wxEVT_LEFT_DCLICK"),
        wxT("EVT_LEFT_DCLICK( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnLeftDClick"),
        _("This handler is called when the left mouse button is double-clicked."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_MIDDLE_DOWN,
        wxT("wxEVT_MIDDLE_DOWN"),
        wxT("EVT_MIDDLE_DOWN( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnMiddleDown"),
        _("This handler is called when the middle mouse button is pressed down."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_MIDDLE_UP,
        wxT("wxEVT_MIDDLE_UP"),
        wxT("EVT_MIDDLE_UP( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnMiddleUp"),
        _("This handler is called when the middle mouse button is released."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_MIDDLE_DCLICK,
        wxT("wxEVT_MIDDLE_DCLICK"),
        wxT("EVT_MIDDLE_DCLICK( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnMiddleDClick"),
        _("This handler is called when the middle mouse button is double-clicked."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_RIGHT_DOWN,
        wxT("wxEVT_RIGHT_DOWN"),
        wxT("EVT_RIGHT_DOWN( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnRightDown"),
        _("This handler is called when the right mouse button is pressed down."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_RIGHT_UP,
        wxT("wxEVT_RIGHT_UP"),
        wxT("EVT_RIGHT_UP( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnRightUp"),
        _("This handler is called when the right mouse button is released."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_RIGHT_DCLICK,
        wxT("wxEVT_RIGHT_DCLICK"),
        wxT("EVT_RIGHT_DCLICK( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnRightDClick"),
        _("This handler is called when the right mouse button is double-clicked."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_MOTION,
        wxT("wxEVT_MOTION"),
        wxT("EVT_MOTION( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnMotion"),
        _("This handler is called when the mouse is in motion."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_ENTER_WINDOW,
        wxT("wxEVT_ENTER_WINDOW"),
        wxT("EVT_ENTER_WINDOW( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnEnterWindow"),
        _("This handler is called when the mouse enters the window."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_LEAVE_WINDOW,
        wxT("wxEVT_LEAVE_WINDOW"),
        wxT("EVT_LEAVE_WINDOW( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnLeaveWindow"),
        _("This handler is called when the mouse leaves the window."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_MOUSEWHEEL,
        wxT("wxEVT_MOUSEWHEEL"),
        wxT("EVT_MOUSEWHEEL( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnMouseWheel"),
        _("This handler is called when a mousewheel event is generated."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        0,
        wxT("All mouse events"),
        wxT("EVT_MOUSE_EVENTS( %FUNCTION% )"),
        wxT("wxMouseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnMouse"),
        _("This handler is called when any mouse event is generated."),
        wbEVENT_STYLE_NOT_COMMAND,
        wxT("wxEVT_LEFT_DOWN|wxEVT_LEFT_UP|wxEVT_LEFT_DCLICK|wxEVT_RIGHT_DOWN|wxEVT_RIGHT_UP|wxEVT_RIGHT_DCLICK|wxEVT_MIDDLE_DOWN|wxEVT_MIDDLE_UP|wxEVT_MIDDLE_DCLICK|wxEVT_MOTION|wxEVT_ENTER_WINDOW|wxEVT_LEAVE_WINDOW|wxEVT_MOUSEWHEEL"));

    infos->AddInfo(
        wxEVT_CONTEXT_MENU,
        wxT("wxEVT_CONTEXT_MENU"),
        wxT("EVT_CONTEXT_MENU( %FUNCTION% )"),
        wxT("wxContextMenuEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnContextMenu"),
        _("This handler is called when when the user right clicks on a window or presses Shift-F10."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_CHAR,
        wxT("wxEVT_CHAR"),
        wxT("EVT_CHAR( %FUNCTION% )"),
        wxT("wxKeyEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnChar"),
        _("This handler is called when a character event is generated."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_KEY_DOWN,
        wxT("wxEVT_KEY_DOWN"),
        wxT("EVT_KEY_DOWN( %FUNCTION% )"),
        wxT("wxKeyEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnKeyDown"),
        _("This handler is called when a key is pressed."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_KEY_UP,
        wxT("wxEVT_KEY_UP"),
        wxT("EVT_KEY_UP( %FUNCTION% )"),
        wxT("wxKeyEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnKeyUp"),
        _("This handler is called when a key is released."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_SET_FOCUS,
        wxT("wxEVT_SET_FOCUS"),
        wxT("EVT_SET_FOCUS( %FUNCTION% )"),
        wxT("wxFocusEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnSetFocus"),
        _("This handler is called when the window receives the keyboard focus."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_KILL_FOCUS,
        wxT("wxEVT_KILL_FOCUS"),
        wxT("EVT_KILL_FOCUS( %FUNCTION% )"),
        wxT("wxFocusEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnKillFocus"),
        _("This handler is called when the window loses the keyboard focus."),
        wbEVENT_STYLE_NOT_COMMAND);
}

/// Enumerate all functions known to this class
void wbWindowProxy::EnumerateFunctions(wbFunctionInfos* infos)
{
    if (!infos->FindInfo(wxT("TransferDataToWindow")))
    {
        infos->AddInfo(wxT("TransferDataToWindow"), wxT("bool"), wxT(""), wxT(""), wxT(""), wxT("\treturn %BASECLASS%::TransferDataToWindow();\n"),
            wxT("Transfers data to the window"));
        infos->AddInfo(wxT("TransferDataFromWindow"), wxT("bool"), wxT(""), wxT(""), wxT(""), wxT("\treturn %BASECLASS%::TransferDataFromWindow();\n"),
            wxT("Transfers data from the window"));
    }
}

/// Make an English description of the control or sizer.
wxString wbWindowProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This ") << GetPropertyString(wxT("Class"));
    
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

/// Generate a member function declaration
wxString wbWindowProxy::GenerateMemberFunctionDeclaration()
{
    wxString str;
#if wbUSE_AUI_SUPPORT
    if (IsAuiManager() && IsIndependent())
    {
        // str << wxT("\t/// Returns the AUI manager object\n");
        str << InstantiateFunctionDeclTemplate(wxT("Returns the AUI manager object"));
        str << wxT("\twxAuiManager& GetAuiManager() { return m_auiManager; }\n\n");
    }
#endif
    return str;
}


/// Generate a C++ destructor for this element
wxString wbWindowProxy::GenerateCPPDestructor(bool isDeclaration, int genStyle)
{
    wxString className = GetPropertyString(wxT("Class"));

    wxString str;
    if (isDeclaration)
    {
        // str << wxT("\t/// Destructor\n");
        str << InstantiateFunctionDeclTemplate(wxT("Destructor"));

        str << wxT("\t~") << className << wxT("();\n\n");
    }
    else
    {
        // str << wxT("/*!\n * ") << className << wxT(" destructor\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" destructor"));

        str << className << wxT("::~") << className << wxT("()\n");
        str << wxT("{\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" destruction\n");
        GenerateDestructionDetails(str, genStyle);
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" destruction\n");
        str << wxT("}\n\n");        
    }
    return str;
}

/// Generate destruction code
void wbWindowProxy::GenerateDestructionDetails(wxString& str, int genStyle)
{
#if wbUSE_AUI_SUPPORT
    str << GenerateCPPCodeUninitAui();
#endif
}

/// Generate the contents of CreateControls()
wxString wbWindowProxy::GenerateCPPCreateControls(int codeStyle)
{
    wxString str;
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    str << dialogModule->GenerateIntrusiveCodeComment(wbDIALOGBLOCKS_COMMENT_CODE);

    wxString className = GetPropertyString(wxT("Class"));
    wxString windowKind = GetWindowKind();
    wxString idName = GetPropertyString(_T("Id name"));

    if (codeStyle & wbCODE_XRC)
    {
        str << GenerateCPPCodeHelpText(false, true);
        
        // Only need to load the resource at the top-level
        if (!GetParent())
        {
            str << wxT("\tif (!");
            if (GetClassInfo() == CLASSINFO(wbPanelProxy) || windowKind == wxT("wxPanel"))
                str << wxT("wxXmlResource::Get()->LoadPanel(this, GetParent(), wxT(\"");
            else if (IsKindOf(CLASSINFO(wbFrameProxy)))
                str << wxT("wxXmlResource::Get()->LoadFrame(this, GetParent(), wxT(\"");
            else  if (GetClassInfo() == CLASSINFO(wbDialogProxy))
                str << wxT("wxXmlResource::Get()->LoadDialog(this, GetParent(), wxT(\"");
            str << idName << wxT("\")");

            str << wxT("))\n\t\twxLogError(wxT(\"Missing wxXmlResource::Get()->Load() in OnInit()?\"));\n");
        }
    }
    else
    {
        if (GetChildren().GetCount() > 0)
            str << wxT("\t") << className << wxT("* ") << GetIdentifier() << wxT(" = this;\n\n");

#if wbUSE_AUI_SUPPORT
        str << GenerateCPPCodeInitAui();
#endif

        str << GenerateCPPCodeHelpText(false, true);
        str << GenerateColourSetting(wxT("this"));
        
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbProxy* child = (wbProxy*) node->GetData();
            str << GenerateCPPDialog(child);
            node = node->GetNext();
        }

#if wbUSE_AUI_SUPPORT
        str << GenerateCPPCodeUpdateAui();
#endif

    }
    
    return str;
}

/// BEGIN NEW STUFF

/// Generate a constructor for this element
wxString wbWindowProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
{
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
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

    wxString str;
    if (isDeclaration)
    {
        // str << wxT("\t/// Constructors\n");
        str << InstantiateFunctionDeclTemplate(wxT("Constructors"));

        // 2-step constructor
        str << wxT("\t") << className << wxT("();\n");

        // 1-step constructors
        wxArrayString ctorDeclarationSignatures = GetCPPConstructorDeclarationSignatures();
        size_t i;
        for (i = 0; i < ctorDeclarationSignatures.GetCount(); i++)
        {
            wxString signature = ctorDeclarationSignatures[i];

            signature.Replace(wxT("%CLASS%"), className);
            str << wxT("\t") << signature << wxT(";\n\n");
        }

        // str << wxT("\t/// Creation\n");
        str << InstantiateFunctionDeclTemplate(wxT("Creation"));
        for (i = 0; i < ctorDeclarationSignatures.GetCount(); i++)
        {
            wxString signature = ctorDeclarationSignatures[i];

            signature.Replace(wxT("%CLASS%"), wxT("Create"));
            str << wxT("\tbool ") << signature << wxT(";\n\n");
        }
    }
    else
    {
        // str << wxT("/*!\n * ") << className << wxT(" constructors\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" constructors"));

        str << className << wxT("::") << className << wxT("()\n");
        str << wxT("{\n");
        str << wxT("\tInit();\n");
        str << wxT("}\n\n");

        // 1-step constructors
        wxArrayString ctorImplementationSignatures = GetCPPConstructorImplementationSignatures();
        wxArrayString ctorBaseCalls = GetCPPConstructorBaseConstructionCalls();
        size_t i;
        for (i = 0; i < ctorImplementationSignatures.GetCount(); i++)
        {
            wxString signature = ctorImplementationSignatures[i];
            wxString createCall = ctorBaseCalls[i];

            signature.Replace(wxT("%CLASS%"), className);
            createCall.Replace(wxT("%BASECLASS%"), wxT("Create"));

            str << className << wxT("::") << signature << wxT("\n");

            str << wxT("{\n");
            str << wxT("\tInit();\n");
            str << wxT("\t") << createCall << wxT(";\n");
            str << wxT("}\n\n");
        }

        // str << wxT("/*!\n * ") << className << wxT(" creator\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" creator"));

        // Now generate Create() functions
        for (i = 0; i < ctorImplementationSignatures.GetCount(); i++)
        {
            wxString signature = ctorImplementationSignatures[i];

            signature.Replace(wxT("%CLASS%"), wxT("Create"));

            str << wxT("bool ") << className << wxT("::") << signature << wxT("\n");

            str << wxT("{\n");
            str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" creation\n");
            
            // TODO: need to pass an integer to indicate which creation function it is.
            GenerateCreationDetails(str, genStyle);
            str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" creation\n");
            
            str << wxT("\treturn true;\n");
            
            str << wxT("}\n\n");
        }
    }
    return str;
}

/// Generate e.g. call to Create() in ctor
void wbWindowProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());

    if (!exStyleList.IsEmpty())
        str << wxT("\tSetExtraStyle(") << exStyleList << wxT(");\n");

    if (genStyle & wbCODE_CPP)
    {
        // Generate BaseClass::Create() call

        wxArrayString ctorBaseCalls = GetCPPConstructorBaseConstructionCalls();
        if (ctorBaseCalls.GetCount() > 0)
        {
            // TODO: pass argument to determine which Create() this is.
            
            wxString createCall = ctorBaseCalls[0];
            
            createCall.Replace(wxT("%BASECLASS%"), wxT("Create"));
            
            str << wxT("\t") << baseClassName << wxT("::") << createCall << wxT(";\n");
        }
    }
    else
        str << wxT("\tSetParent(parent);\n");

    str << wxT("\tCreateControls();\n");

    if (HasTopLevelSizer() && (GetPropertyBool(wxT("Fit to content")) ||
                               GetPropertyBool(wxT("wxADJUST_MINSIZE"))))
    {
        // Test necessary in case XRC, non-top-level window that does nothing
        // in CreateControls
        str << wxT("\tif (GetSizer())\n");
        str << wxT("\t\tGetSizer()->Fit(this);\n");
    }        
}

/// Generate custom #defines such as WINDOWNAME_STYLE
wxString wbWindowProxy::GenerateCustomDefines()
{
    if (!IsIndependent())
        return wxEmptyString;

    wxString className = GetPropertyString(wxT("Class"));
    wxString baseName = MakeIdentifier(className);

    wxString idName = GetPropertyString(wxT("Id name"));
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(wxEmptyString);
    wxString posStr = MakePosition(wxEmptyString);

    wxString str;
    str << wxT("#define ") << baseName << wxT("_STYLE ") << styleList << wxT("\n");
    str << wxT("#define ") << baseName << wxT("_IDNAME ") << idName << wxT("\n");
    str << wxT("#define ") << baseName << wxT("_SIZE ") << szStr << wxT("\n");
    str << wxT("#define ") << baseName << wxT("_POSITION ") << posStr << wxT("\n");

    return str;
}

/// Each control returns an array of strings, 1 per ctor, that can be used for both
/// declarations and generating the implementation.
wxArrayString wbWindowProxy::GetCPPConstructors()
{
    return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = wxID_ANY, const wxPoint& pos = %POSITION%, const wxSize& size = %SIZE%, long style = %STYLE%):\
%BASECLASS%(parent, id, pos, size, style)"));
}

/// Helper for when there is only one constructor signature
wxArrayString wbWindowProxy::GetCPPConstructor(const wxString& ctor)
{
    wxArrayString ctors;

    ctors.Add(ctor);
    return ctors;
}

/// Returns the signatures, including default values, that can be inserted into the class declaration.
wxArrayString wbWindowProxy::GetCPPConstructorDeclarationSignatures()
{
    wxArrayString ctors = GetCPPConstructors();
    wxArrayString declarations;

    size_t i;
    for (i = 0; i < ctors.GetCount(); i++)
    {
        wxString ctor = ctors[i];

        // Remove the base class call
        wxString declaration = ctor.BeforeFirst(wxT(':'));

        DoKeywordReplacements(declaration);
        declarations.Add(declaration);
    }

    return declarations;
}

/// Returns the signatures for ctors/creation functions, without default values, that can be inserted into the class implementation.
wxArrayString wbWindowProxy::GetCPPConstructorImplementationSignatures()
{
    wxArrayString ctors = GetCPPConstructors();
    wxArrayString signatures;

    size_t i;
    for (i = 0; i < ctors.GetCount(); i++)
    {
        // Remove the base class call
        wxString signature = ctors[i].BeforeFirst(wxT(':'));

        RemoveDefaultArgs(signature);
        DoKeywordReplacements(signature);

        signatures.Add(signature);
    }

    return signatures;
}

/// Returns the call for the base Create function. This will be used both for the
/// ctor to call the new class's Create function, and for the new Create
/// function to call the base Create function. This assumes that both new class
/// and base class have the same sigantures.
wxArrayString wbWindowProxy::GetCPPConstructorBaseConstructionCalls()
{
    wxArrayString ctors = GetCPPConstructors();
    wxArrayString signatures;

    size_t i;
    for (i = 0; i < ctors.GetCount(); i++)
    {
        // Find the base class call
        wxString signature = ctors[i].AfterFirst(wxT(':'));

        DoKeywordReplacements(signature);

        signatures.Add(signature);
    }

    return signatures;
}

void wbWindowProxy::DoKeywordReplacements(wxString& s)
{
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    
    wxString parentVariable = FindSuitableAncestorWindowVariable();
    s.Replace(wxT("%PARENT%"), parentVariable);

    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent(GetPropertyString(wxT("Id name")));
    
    s.Replace(wxT("%ID%"), idName);
    s.Replace(wxT("%SIZE%"), szStr);
    s.Replace(wxT("%POSITION%"), posStr);
    s.Replace(wxT("%STYLE%"), styleList);

    // TODO: also properties
}

/// Remove default C++ arguments
void wbWindowProxy::RemoveDefaultArgs(wxString& s)
{
    wxString s2;

    size_t i;
    for (i = 0; i < s.Length(); i++)
    {
        wxChar ch = s[i];
        if (ch == wxT('='))
        {
            wxChar nextChar = s[i+1];
            do
            {
                i ++;
                ch = s[i];
                if (i < s.Length())
                    nextChar = s[i+1];
                else
                    nextChar = 0;
            }
            while (ch != wxT(',') && (ch != wxT(')') || nextChar == wxT(',')) && i < s.Length());

            s2 += ch;
        }
        else
            s2 += ch;
    }
    s2.Replace(wxT(" ,"), wxT(","));
    s2.Replace(wxT(" )"), wxT(")"));

    s = s2;
}

// END NEW STUFF

/// Generate C++ code that needs to be inserted after the child code
wxString wbWindowProxy::GenerateCPPCodePost(int codeStyle)
{
    wxString str;

#if wbUSE_AUI_SUPPORT
    if (IsAuiChild())
    {
        // Implement "Fit to content"

        // wxSize minSize = wxSize(GetPropertyLong(wxT("AUI min width")), GetPropertyLong(wxT("AUI min height")));
        if (/* minSize == wxDefaultSize && */ GetPropertyBool(wxT("Fit to content")) && HasTopLevelSizer())
        {
            wxString parentIdentifier = FindPanelAncestorProxy()->GetIdentifierOrMemberCheckIndependence();
            wxString thisIdentifier = GetIdentifierOrMember();

            str << wxT("\t// Fit to content\n");

            str << wxT("\t") << parentIdentifier << wxT("->GetAuiManager().GetPane(") << GenerateQuotedString(GetPropertyString(wxT("AUI name")), false, true /* no translate */) << wxT(")");
                
            str << wxT(".BestSize(") << thisIdentifier << wxT("->GetSizer()->Fit(") << thisIdentifier << wxT("))");
            str << wxT(".MinSize(") << thisIdentifier << wxT("->GetSizer()->GetMinSize())");
            
            str << wxT(";\n");
        }        
    }
#endif

    return str;
}

/// Generate an event handler for this element
wxString wbProxy::GenerateEventHandler(int codeStyle, bool isUpdateEvent, bool onlyIfDoesNotExist, wbSourceFile* sourceFile, wbProxy* targetProxy, bool force)
{
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());

    wbProxy* defaultTarget = IsIndependent() ? this : FindPanelAncestorProxy(true);

    wxString str;

#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
    wbProxy* topLevel = targetProxy;
#else
    wbProxy* topLevel = NULL;
    if (IsIndependent())
        topLevel = this;
    else
        topLevel = targetProxy;
    if (!topLevel)
        topLevel = defaultTarget;
    if (!topLevel)
        topLevel = this;
#endif

    wxString topLevelClassName = topLevel->GetPropertyString(wxT("Class"));
    wxString idName = GetPropertyString(wxT("Id name"));

    // What platform(s) are we relevant to?
    wxString platformSpec = FindPlatformCondition();

    wbEventHandlerInfos* infos = wbEventHandlerInfos::FindOrCreateInfos(this);
    size_t eventHandlerCount = GetPertinentProxy()->GetDocument()->GetEventHandlers().GetCount();
    size_t i;
    for (i = 0; i < eventHandlerCount; i++)
    {
        wxString eventHandlerSpec = GetPertinentProxy()->GetDocument()->GetEventHandlers()[i];
        wxString eventName, handlerFunctionName, action, actionArg, className;
        wbParseEventHandler(eventHandlerSpec, eventName, handlerFunctionName, action, actionArg, className);

        bool emitThisHandler = true;

#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
        if (className.IsEmpty())
        {
            // Standalone wxMenus may have empty class names, and so might old project files
            if (!force && (defaultTarget != targetProxy))
               emitThisHandler = false; // It's not relevant to the target proxy we're currently generating
        }
        else
        {
            if (className != topLevelClassName)
               emitThisHandler = false; // It's not relevant to the target proxy we're currently generating
        }
#endif
        if (emitThisHandler)
        {
            wbEventHandlerInfo* info = infos->FindInfo(eventName);
            
            wxString fullFunctionName = topLevelClassName + wxT("::") + handlerFunctionName;
            
            // Don't emit the same function twice
            if (info && sm_emittedEventHandlers.Index(fullFunctionName) == wxNOT_FOUND)
            {
                bool includeIt = true;
                
                // Don't add the event handler if it already exists
                if (onlyIfDoesNotExist && sourceFile)
                {
                    int line;                
                    wxString searchFor = wxT("void*") + fullFunctionName + wxT("*"); /* asterisk is wildcard */
                    if (sourceFile->FindTextInSource(searchFor, line))
                        includeIt = false;
                }
                
                wxString blockIdentifier = info->GetEventName() + wxT(" event handler");
                if (!idName.IsEmpty())
                    blockIdentifier += (wxT(" for ") + idName);
                blockIdentifier += (wxT(" in ") + topLevelClassName + wxT("."));
                
                sm_emittedEventHandlers.Add(fullFunctionName);
                sm_emittedEventHandlersPlatform.Add(platformSpec);
                
                bool usingConnect = (info->GetStyle() & wbEVENT_STYLE_CONNECT_ONLY) ||
                    ((info->GetStyle() & wbEVENT_STYLE_NOT_COMMAND) && !this->IsIndependent());

                if (includeIt)
                {
                    // NB: if the function is repeated, this will only generate the first
                    // event handler. If you want the handler to be the same for > 1, you
                    // need to remove the #ifdefs.
                    str << GeneratePlatformConditionStart();
#if 0
                    str << wxT("/*!\n * ") << info->GetEventName() << wxT(" event handler");
                    if (!idName.IsEmpty())
                        str << wxT(" for ") << idName;
                    str << wxT("\n */\n\n");
#endif
                    wxString s(info->GetEventName() + wxT(" event handler"));
                    if (!idName.IsEmpty())
                        s << wxT(" for ") << idName;

                    str << InstantiateFunctionImplTemplate(s);

                    str << wxT("void") << functionTypeWhiteSpace << fullFunctionName << wxT("( ") << info->GetEventClass() << wxT("& event )\n");
                    str << wxT("{\n");
                    
                    // Generate comment block
                    str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << blockIdentifier << wxT("\n");
                    if (action.IsEmpty() || action == wbACTION_STR_NONE)
                        str << GenerateEventHandlerBody(codeStyle, topLevel, info, usingConnect);
                    else
                    {
                        str << wxT("\t// Before editing this code, remove the block markers.\n");
                        str << GenerateCPPActionCode(action, actionArg, codeStyle);
                    }
                    str << wbEND_SPECIAL_COMMENT << wxT(" ") << blockIdentifier << wxT(" \n");
                    str << wxT("}\n");
                    str << GeneratePlatformConditionEnd();
                    str << wxT("\n");
                }
                else
                {
                    if (sourceFile)
                    {
                        wxString body;
                        if (action.IsEmpty() || action == wbACTION_STR_NONE)
                            body << GenerateEventHandlerBody(codeStyle, topLevel, info, usingConnect);
                        else
                        {
                            body << wxT("\t// Before editing this code, remove the block markers.\n");
                            body << GenerateCPPActionCode(action, actionArg, codeStyle);
                        }
                        sourceFile->InsertSection(blockIdentifier, body);
                    }
                }
            }
        }
    }
    return str;
}

/// Generate an event handler for this element
wxString wbProxy::GenerateEventHandlerBody(int codeStyle, wbProxy* proxy, wbEventHandlerInfo* info, bool usingConnect)
{
#if wbUSE_WINDOW_TEXTURES
    if (info->GetEventType() == wxEVT_PAINT && proxy->IsIndependent())
    {
        // TODO: get rid of 'proxy->' for these properties? since 'this' is the proxy in question.
        wxString bitmapFilename = /* proxy-> */ GetPropertyString(wxT("Texture"));
        if (!bitmapFilename.IsEmpty())
        {
            wxString textureStyle = /* proxy-> */ GetPropertyString(wxT("Texture style"));
            bool tileTexture = true;
            if (textureStyle == wxT("Centred") || textureStyle == wxT("Centered"))
                tileTexture = false;

            wxString str;
            if (usingConnect)
                str << wxT("\twxWindow* window = wxDynamicCast(event.GetEventObject(), wxWindow);\n");
            else
                str << wxT("\twxWindow* window = this;\n");
            str << wxT("\twxPaintDC dc(window);\n");
            str << wxT("\twxRect rect = window->GetClientRect();\n");
            str << wxT("\twxBitmap texture = ") << GenerateBitmapAssignment(bitmapFilename, proxy, true) << wxT(";\n");
            str << wxT("\tif (texture.Ok() && texture.GetWidth() > 0 && texture.GetHeight() > 0)\n");
            str << wxT("\t{\n");
            if (tileTexture)
            {
#if 1
                str << wxT("\t\tint w = texture.GetWidth();\n");
                str << wxT("\t\tint h = texture.GetHeight();\n\n");

                str << wxT("\t\twxMemoryDC dcMem;\n\n");

                str << wxT("\t\tdcMem.SelectObjectAsSource(texture);\n");

                str << wxT("\t\tint i, j;\n");
                str << wxT("\t\tfor (i = rect.x; i < rect.x + rect.width; i += w)\n");
                str << wxT("\t\t{\n");
                str << wxT("\t\t\tfor (j = rect.y; j < rect.y + rect.height; j+= h)\n");
                str << wxT("\t\t\t\tdc.Blit(i, j, w, h, & dcMem, 0, 0);\n");
                str << wxT("\t\t\t}\n");
                str << wxT("\t\tdcMem.SelectObject(wxNullBitmap);\n");

#else
                str << wxT("\t\twxEffects effects;\n");
                str << wxT("\t\teffects.TileBitmap(GetClientRect(), dc, texture);\n");
#endif
            }
            else
            {
                str << wxT("\t\twxSize sz = rect.GetSize();\n");
                str << wxT("\t\tdc.DrawBitmap(texture, ((sz.x - texture.GetWidth())/2), ((sz.y - texture.GetHeight())/2), false);\n");
            }
            str << wxT("\t}\n");
            return str;
        }
    }
#endif
    wxString str = info->GetDefaultFunctionBody();
    if (usingConnect)
        str.Replace(wxT("%WINDOW%"), wxT("wxDynamicCast(event.GetEventObject(), wxWindow)"));
    else
        str.Replace(wxT("%WINDOW%"), wxT("this"));
    return str;

}

/// Generate an event table entry for this element
wxString wbProxy::GenerateEventTableEntry(wbProxy* targetProxy, bool force)
{
    wbProxy* defaultTarget = IsIndependent() ? this : FindPanelAncestorProxy(true);

    wxString str;

#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
    wbProxy* topLevel = targetProxy;
#else
    wbProxy* topLevel = NULL;
    if (IsIndependent())
        topLevel = this;
    else
        topLevel = targetProxy;
    if (!topLevel)
        topLevel = defaultTarget;

    if (!topLevel)
        topLevel = this;
#endif

    bool useXRC = GetUseXRC();

    wxString topLevelClassName = topLevel->GetPropertyString(wxT("Class"));
    wxString idName = GetPropertyString(wxT("Id name"));

    // If the identifier is -1, we can't use the event table.
    // if (idValue == -1)
    //    return str;

    if (idName.IsEmpty())
        idName = wxT("ID_UNIDENTIFIED");

    wbEventHandlerInfos* infos = wbEventHandlerInfos::FindOrCreateInfos(this);
    size_t eventHandlerCount = GetPertinentProxy()->GetDocument()->GetEventHandlers().GetCount();
    size_t i;
    if (useXRC)
        idName = MakeXRCId(idName);

    for (i = 0; i < eventHandlerCount; i++)
    {
        wxString eventHandlerSpec = GetPertinentProxy()->GetDocument()->GetEventHandlers()[i];
        wxString eventName, handlerFunctionName, action, actionArg, className;
        wbParseEventHandler(eventHandlerSpec, eventName, handlerFunctionName, action, actionArg, className);

        bool emitThisHandler = true;

#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
        if (className.IsEmpty())
        {
            if (!force && (defaultTarget != targetProxy))
               emitThisHandler = false; // It's not relevant to the target proxy we're currently generating
        }
        else
        {
            if (className != topLevelClassName)
               emitThisHandler = false; // It's not relevant to the target proxy we're currently generating
        }
#endif
        if (emitThisHandler)
        {
            wbEventHandlerInfo* info = infos->FindInfo(eventName);
            if (info)
            {
                if ((info->GetStyle() & wbEVENT_STYLE_NOT_COMMAND) && (this != topLevel))
                {
                    // Can't put it in the event table: not a command and we don't have an independent
                    // class.
                }
                else
                {
                    wxString eventTableEntry = info->GetEventTableEntry();
                    if ((info->GetStyle() & wbEVENT_STYLE_USE_PARENT_ID) && topLevel == this)
                        eventTableEntry.Replace(wxT("%ID%"), wxT("-1"));
                    else
                        eventTableEntry.Replace(wxT("%ID%"), idName);
                    wxString fullFunctionName = topLevelClassName + wxT("::") + handlerFunctionName;
                    eventTableEntry.Replace(wxT("%FUNCTION%"), fullFunctionName);
                    
                    str << wxT("\t") << eventTableEntry << wxT("\n");
                }
            }
        }
    }
    return str;
}

static bool wbFunctionNameAndPlatformNameFound(const wxArrayString& functionNames, const wxArrayString& platformNames, const wxString& func, const wxString& platform)
{
    int i;
    for (i = 0; i < (int) functionNames.GetCount(); i++)
    {
        if (functionNames[i] == func && platformNames[i] == platform)
            return true;
    }
    return false;
}

/// Generate an event handler declaration for this element
wxString wbProxy::GenerateEventHandlerDeclaration(bool isUpdateEvent, wbProxy* targetProxy, bool force)
{
    wxString str;
    wxString idName = GetPropertyString(wxT("Id name"));
    if (idName.IsEmpty())
        idName = wxT("ID_UNIDENTIFIED");
    
    wbProxy* defaultTarget = IsIndependent() ? this : FindPanelAncestorProxy(true);

#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
    wbProxy* topLevel = targetProxy;
#else
    wbProxy* topLevel = NULL;
    if (IsIndependent())
        topLevel = this;
    if (!topLevel)
        topLevel = FindPanelAncestorProxy(true);
    if (!topLevel)
        topLevel = this;
#endif

    wxString topLevelClassName = topLevel->GetPropertyString(wxT("Class"));

    // What platform(s) are we relevant to?
    wxString platformSpec = FindPlatformCondition();

    // If the identifier is -1, we can't use the event table.
    // if (idValue == -1)
    //    return str;

    wbEventHandlerInfos* infos = wbEventHandlerInfos::FindOrCreateInfos(this);
    size_t eventHandlerCount = GetPertinentProxy()->GetDocument()->GetEventHandlers().GetCount();
    size_t i;
    for (i = 0; i < eventHandlerCount; i++)
    {
        wxString eventHandlerSpec = GetPertinentProxy()->GetDocument()->GetEventHandlers()[i];
        wxString eventName, handlerFunctionName, action, actionArg, className;
        wbParseEventHandler(eventHandlerSpec, eventName, handlerFunctionName, action, actionArg, className);
        
        bool emitThisHandler = true;
        
#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
        if (className.IsEmpty())
        {
            if (!force && (defaultTarget != targetProxy))
                emitThisHandler = false; // It's not relevant to the target proxy we're currently generating
        }
        else
        {
            if (className != topLevelClassName)
                emitThisHandler = false; // It's not relevant to the target proxy we're currently generating
        }
#endif
        if (emitThisHandler)
        {            
            wxString fullFunctionName = topLevelClassName + wxT("::") + handlerFunctionName;
            
            // Don't emit the same function twice for the same platform
            if (!wbFunctionNameAndPlatformNameFound(sm_emittedEventHandlers, sm_emittedEventHandlersPlatform,
                fullFunctionName, platformSpec))
            {
                sm_emittedEventHandlers.Add(fullFunctionName);
                sm_emittedEventHandlersPlatform.Add(platformSpec);
                
                wbEventHandlerInfo* info = infos->FindInfo(eventName);
                if (info)
                {
                    // str << wxT("\t/// ") << info->GetEventName() << wxT(" event handler for ") << idName << wxT("\n");
                    str << InstantiateFunctionDeclTemplate(info->GetEventName() + wxT(" event handler for ") + idName);

                    str << wxT("\t");
                    if (GetClientData() && GetClientData()->m_generateVirtualEventHandlers)
                        str << wxT("virtual ");
                    str << wxT("void ") << handlerFunctionName << wxT("( ") << info->GetEventClass() << wxT("& event );\n\n");
                }
            }
        }
    }
    return str;
}

/// Generate Connect calls for this element
wxString wbProxy::GenerateConnectCallsForElement(int codeStyle, wbProxy* targetProxy, bool force)
{
    wxString str;
    wxString idName = GetPropertyString(wxT("Id name"));
    if (idName.IsEmpty())
        idName = wxT("ID_UNIDENTIFIED");
    wxString thisIdentifier = GetIdentifierOrMember();
    wxString functionName = MakeEventHandlerName(idName, wxT("On"));

    wbProxy* defaultTarget = IsIndependent() ? this : FindPanelAncestorProxy(true);

#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
    wbProxy* topLevel = targetProxy;
#else
    wbProxy* topLevel = NULL;
    if (IsIndependent())
        topLevel = this;
    if (!topLevel)
        topLevel = FindPanelAncestorProxy(true);
    if (!topLevel)
        topLevel = this;
#endif

    wxString topLevelClassName = topLevel->GetPropertyString(wxT("Class"));

    // What platform(s) are we relevant to?
    wxString platformSpec = FindPlatformCondition();

    // If the identifier is -1, we can't use the event table.
    // if (idValue == -1)
    //     return str;

    if (codeStyle & wbCODE_XRC)
    {
        idName = MakeXRCId(idName);
        thisIdentifier = wxString(wxT("FindWindow(")) + idName + wxT(")");
    }
    
    wbEventHandlerInfos* infos = wbEventHandlerInfos::FindOrCreateInfos(this);
    size_t eventHandlerCount = GetPertinentProxy()->GetDocument()->GetEventHandlers().GetCount();
    size_t i;
    for (i = 0; i < eventHandlerCount; i++)
    {
        wxString eventHandlerSpec = GetPertinentProxy()->GetDocument()->GetEventHandlers()[i];
        wxString eventName, handlerFunctionName, action, actionArg, className;
        wbParseEventHandler(eventHandlerSpec, eventName, handlerFunctionName, action, actionArg, className);

        bool emitThisHandler = true;
        
#if wbUSE_EVENT_EDITOR_CLASS_CHOICE
        if (className.IsEmpty())
        {
            if (!force && (defaultTarget != targetProxy))
                emitThisHandler = false; // It's not relevant to the target proxy we're currently generating
        }
        else
        {
            if (className != topLevelClassName)
                emitThisHandler = false; // It's not relevant to the target proxy we're currently generating
        }
#endif
        if (emitThisHandler)
        {
            
            wxString fullFunctionName = topLevelClassName + wxT("::") + handlerFunctionName;
            
#if 0
            // TODO
            // Don't emit the same function twice for the same platform
            if (!wbFunctionNameAndPlatformNameFound(sm_emittedEventHandlers, sm_emittedEventHandlersPlatform,
                fullFunctionName, platformSpec))
#endif
            {
                wbEventHandlerInfo* info = infos->FindInfo(eventName);
                
                // Only add a Connect if it's not a command and this isn't an independent class
                // (in which case it could use event tables)
                if (info && ((info->GetStyle() & wbEVENT_STYLE_CONNECT_ONLY) ||
                    ((info->GetStyle() & wbEVENT_STYLE_NOT_COMMAND) && !this->IsIndependent())))
                {
                    wxString typeCast = info->GetEventClass() + wxT("Handler");
                    
                    if (info->GetMultipleEvents().IsEmpty())
                    {
                        str << wxT("\t") << thisIdentifier << wxT("->Connect(") << idName << wxT(", ") << info->GetEventName() << wxT(", ");
                        str << typeCast << wxT("(") << fullFunctionName << wxT("), NULL, this);\n");
                    }
                    else
                    {
                        // For those events which are actually a combination, but can't be expressed with a single Connect.
                        wxStringTokenizer strTok(info->GetMultipleEvents(), wxT("|,"));
                        while (strTok.HasMoreTokens())
                        {
                            wxString eachEventName = strTok.GetNextToken();
                            str << wxT("\t") << thisIdentifier << wxT("->Connect(") << idName << wxT(", ") << eachEventName << wxT(", ");
                            str << typeCast << wxT("(") << fullFunctionName << wxT("), NULL, this);\n");
                        }
                    }
                    
                    // sm_emittedEventHandlers.Add(fullFunctionName);
                    // sm_emittedEventHandlersPlatform.Add(platformSpec);
                }
            }
        }
    }
    return str;
}

/// Adds the window to the parent sizer.
void wbWindowProxy::AddToParentSizer()
{
    // Check if we need to set the window to be the only child of the view
    if (!GetParent() && m_window)
    {
        wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
        if (dialogDoc)
        {
            wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
            if (view && m_window->GetParent() == view->GetDialogScrolledWindow())
            {
                view->GetDialogScrolledWindow()->SetDialogPanel(m_window);
            }
        }
    }
        
#if wbUSE_AUI_SUPPORT
    AddAuiPane();
#endif

    wbSizerProxy* sizerParentProxy = wxDynamicCast(GetParent(), wbSizerProxy);
#if wbUSE_GRID_BAG_SIZER
    wbGridBagSizerProxy* gridBagSizerParentProxy = wxDynamicCast(GetParent(), wbGridBagSizerProxy);
    if (gridBagSizerParentProxy)
    {
        wxASSERT( gridBagSizerParentProxy->GetSizer() != NULL );

        int flag = GetSizerStyle();
        int border = GetSizerBorder();

        wxGBPosition pos(GetPropertyLong(wxT("Grid y")), GetPropertyLong(wxT("Grid x")));
        wxGBSpan span(GetPropertyLong(wxT("Span y")), GetPropertyLong(wxT("Span x")));

        int index = sizerParentProxy->GetChildren().IndexOf(GetPertinentProxy());
        if (index > -1 && index < (int) (sizerParentProxy->GetSizer()->GetChildren().GetCount()))
        {
            wxGBSizerItem* item = new wxGBSizerItem(m_window, pos, span, flag, border, NULL);
            gridBagSizerParentProxy->InsertItem(index, (wxGridBagSizer*) gridBagSizerParentProxy->GetSizer(), item);
        }
        else
        {
            ((wxGridBagSizer*) gridBagSizerParentProxy->GetSizer())->Add(m_window, pos, span, flag, border);
        }

        // gridBagSizerParentProxy->GetSizer()->Layout();
    }
    else
#endif
    if (sizerParentProxy)
    {
        wxASSERT( sizerParentProxy->GetSizer() != NULL );

        if (sizerParentProxy->GetSizer())
        {
            int option = GetSizerOption();
            int flag = GetSizerStyle();
            int border = GetSizerBorder();
            
            int index = sizerParentProxy->GetChildren().IndexOf(GetPertinentProxy());
            if ((index < (int) (sizerParentProxy->GetChildren().GetCount() - 1)) &&
                ((int)sizerParentProxy->GetSizer()->GetChildren().GetCount() > index))
                sizerParentProxy->GetSizer()->Insert(index, m_window, option, flag, border);
            else
                sizerParentProxy->GetSizer()->Add(m_window, option, flag, border);
        }
    }
}

/// Generate the code to add this to the parent sizer.
wxString wbWindowProxy::GenerateCPPCodeAddToParent(const wxString& identifier, bool useDummyNames)
{
    wxString str;

    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();

    wbSizerProxy* sizerParentProxy = wxDynamicCast(GetParent(), wbSizerProxy);
    wbGridBagSizerProxy* gridBagSizerParentProxy = wxDynamicCast(GetParent(), wbGridBagSizerProxy);
#if wbUSE_AUI_SUPPORT
    if (IsAuiChild())
        str << GenerateCPPCodeAddToParentAui(identifier, useDummyNames);
    else
#endif
    if (sizerParentProxy)
    {
        int option = GetSizerOption();
        wxString flag = GetSizerStyleString();
        int border = GetSizerBorder(false /* don't convert from dialog units */);

        wxString parentIdentifier = sizerParentProxy->GetIdentifierOrMember();
        wxString thisIdentifier = GetIdentifierOrMember();
        if (useDummyNames)
        {
            parentIdentifier = wxT("parentSizer");
            thisIdentifier = wxT("item");
        }
        else if (!identifier.IsEmpty())
            thisIdentifier = identifier;

        if (gridBagSizerParentProxy)
        {
            wxGBPosition pos(GetPropertyLong(wxT("Grid y")), GetPropertyLong(wxT("Grid x")));
            wxGBSpan span(GetPropertyLong(wxT("Span y")), GetPropertyLong(wxT("Span x")));

            str << wxT("\t") << parentIdentifier << wxT("->Add(") << thisIdentifier << wxT(", ");
            str << wxT("wxGBPosition(") << pos.GetRow() << wxT(", ") << pos.GetCol() << wxT("), ");
            str << wxT("wxGBSpan(") << span.GetRowspan() << wxT(", ") << span.GetColspan() << wxT("), ");
            str << flag << wxT(", ");
        }
        else
        {
            str << wxT("\t") << parentIdentifier << wxT("->Add(");
            str << thisIdentifier << wxT(", ") << option << wxT(", ") << flag << wxT(", ");
        }
        wxString parentVariable = FindSuitableAncestorWindowVariable();
        if (useDialogUnits && topProxy && border != 0 && !topProxy->GetUseSizerPixelCompatibility() && !topProxy->GetUseSizerPixelCompatibility())
            str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", wxSize(") << border << wxT(", -1)).x");
        else
            str << border;
        str << wxT(");\n");
    }
    return str;
}

/// Generate the code to add help text
wxString wbWindowProxy::GenerateCPPCodeHelpText(bool useDummyNames, bool useThis)
{
    wxString str;

    wbDialogModuleClientData* clientData = GetClientData();
    wxString thisIdentifier = GetIdentifierOrMember();
    wxString helpText = GetPropertyString(wxT("Help text"));
    wxString tooltipText = GetPropertyString(wxT("Tooltip text"));
    if (useDummyNames)
        thisIdentifier = wxT("item");
    else if (useThis)
        thisIdentifier = wxT("this");

    if (!helpText.IsEmpty())
    {
        str << wxT("\t") << thisIdentifier << wxT("->SetHelpText(") << GenerateQuotedString(helpText, true) << wxT(");\n");
        if (clientData->m_useHelpForTooltips && tooltipText.IsEmpty())
            tooltipText = helpText;
    }

    if (!tooltipText.IsEmpty())
    {
        // Find nearest container that has ShowToolTips()
        wbProxy* p = this;
        while (p && !(p->IsIndependent() && p->IsContainer() && p->IsKindOf(CLASSINFO(wbWindowProxy))))
        {
            p = p->GetParent();
        }

        if (p)
        {
            wxString scope;
            if (p != this)
            {
                scope = p->GetPropertyString(wxT("Class")) + wxT("::");
            }
            str << wxT("\tif (") << scope << wxT("ShowToolTips())\n");
            str << wxT("\t\t") << thisIdentifier << wxT("->SetToolTip(") << GenerateQuotedString(tooltipText, true) << wxT(");\n");
        }
        else
        {
            str << wxT("\t") << thisIdentifier << wxT("->SetToolTip(") << GenerateQuotedString(tooltipText, true) << wxT(");\n");
        }
    }

    str << GenerateCPPCodeWindowName(thisIdentifier);

    return str;
}

wxString wbWindowProxy::GenerateCPPCodeWindowName(const wxString& thisIdentifier)
{
    wbDialogModuleClientData* clientData = GetClientData();
    wxString str;
    wxString windowName = GetPropertyString(wxT("Name"));
    if (windowName.IsEmpty() && clientData && clientData->m_useIdNameForName)
        windowName = GetPropertyString(wxT("Id name"));

    if (!windowName.IsEmpty())
    {
        str << wxT("\t");
        if (!thisIdentifier.IsEmpty())
            str << thisIdentifier << wxT("->");
        str << wxT("SetName(") << GenerateQuotedString(windowName, true, true /* force no translate */) << wxT(");\n");
    }
    return str;
}

/// Generate the code to add a control to the toolbar
wxString wbWindowProxy::GenerateCPPCodeAddControl(bool useDummyNames, bool useThis)
{
    wxString str;
    if (GetParent() && GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))
    {
        wxString controlLabel = GetPropertyString(wxT("Help text"));
        wxString parentVariable = FindPanelAncestorProxy()->GetIdentifierOrMemberCheckIndependence();
        wxString thisVariable = GetIdentifierOrMember();
        if (useDummyNames)
        {
            thisVariable = wxT("item");
            parentVariable = wxT("parent");
        }
        else if (useThis)
            thisVariable = wxT("this");
        
#if wbUSE_TOOLBAR
#if wbUSE_AUI_TOOLBAR
        // In case we're a child of a toolbar
        if (GetParent()->IsKindOf(CLASSINFO(wbAuiToolBarProxy)))
        {
            if (!controlLabel.IsEmpty())
            {
                str << wxT("\t") << parentVariable << wxT("->AddControl(") << thisVariable << wxT(", ") << GenerateQuotedString(controlLabel) << wxT(");\n");
            }
            else
            {
                str << wxT("\t") << parentVariable << wxT("->AddControl(") << thisVariable << wxT(");\n");
            }
        }
        else
#endif
        if (GetParent()->IsKindOf(CLASSINFO(wbToolBarProxy)))
        {
            str << wxT("\t") << parentVariable << wxT("->AddControl(") << thisVariable << wxT(");\n");
        }
#endif
    }
    return str;
}

/// Find variable or code returning suitable ancestor window
wxString wbProxy::FindSuitableAncestorWindowVariable()
{
    wbProxy* ancestor = NULL;

    // First look for a sizer that may need to be the parent
    wbProxy* parent = GetParent();
    while (parent)
    {
        wbStaticBoxSizerProxy* boxSizerProxy = wxDynamicCast(parent, wbStaticBoxSizerProxy);
        if (boxSizerProxy)
        {
            wxString strategy = boxSizerProxy->GetPropertyString(wxT("Parenting"));
            if (strategy == wxT("Use wxWidgets version"))
            {
                wxString version = GetTargetVersion();
                if (wbVersionGe(version, wxT("2.9.0")))
                    ancestor = boxSizerProxy;
                break;
            }
            else if (strategy == wxT("True children"))
            {
                ancestor = boxSizerProxy;
                break;
            }
            else
                break;
        }
        else if (parent->IsKindOf(CLASSINFO(wbWindowProxy)))
            // Stop looking for a sizer, use FindPanelAncestoryProxy below
            break;
        else
            parent = parent->GetParent();
    }

    if (!ancestor)
        ancestor = FindPanelAncestorProxy();

    wxString parentVariable;
    if (ancestor)
    {
        wbCollapsiblePaneProxy* paneProxy = wxDynamicCast(ancestor, wbCollapsiblePaneProxy);
        wbStaticBoxSizerProxy* staticBoxSizerProxy = wxDynamicCast(ancestor, wbStaticBoxSizerProxy);

        if (staticBoxSizerProxy)
            parentVariable = ancestor->GetIdentifierOrMemberCheckIndependence() + wxT("->GetStaticBox()");
        else

        // TODO: have a virtual function for the parent to indicate what the
        // actual code should be for accessing the parent window
#if wbUSE_COLLAPSIBLEPANE
        if (paneProxy)
        {
            parentVariable = ancestor->GetIdentifierOrMemberCheckIndependence() + wxT("->GetPane()");
        }
        else
#endif
        {
            parentVariable = ancestor->GetIdentifierOrMemberCheckIndependence();
        }
    }
    return parentVariable;
}

/// Generate the code to create a new window of given class.
/// This will do 1-step or 2-step construction.
wxString wbWindowProxy::GenerateCPPNewWindow(const wxString& variableName, const wxString& className, const wxString& parameters, wxArrayString* propertiesUsed, bool allowTwoStep)
{
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    bool twoStepConstruction = false;
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
        twoStepConstruction = clientData->m_useTwoStepConstruction;

    wbCustomCtrlProxy* customCtrlProxy = wxDynamicCast(this, wbCustomCtrlProxy);
    wbCustomBookProxy* customBookProxy = wxDynamicCast(this, wbCustomBookProxy);
    wbCustomControlDefinition* def = NULL;
    if (customCtrlProxy)
        def = customCtrlProxy->GetDefinition();
    if (customBookProxy)
        def = customBookProxy->GetDefinition();

    wxString str;

    wxString args = parameters;
    wxString customArgs = GetPropertyString(wxT("Custom arguments"));
    wxString customCtorArgs = GetPropertyString(wxT("Custom ctor arguments"));
    for (int i = 0; i < 2; i++)
    {
        wxString& s = (i == 0 ? customArgs : customCtorArgs);
        if (!s.IsEmpty())
        {
            wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
            if (styleList.IsEmpty())
                styleList = wxT("0");
            
            wxString parentVariable = FindSuitableAncestorWindowVariable();;
            s.Replace(wxT("%PARENT%"), parentVariable);

            wxString szStr = MakeSize(parentVariable);
            wxString posStr = MakePosition(parentVariable);
            wxString idName = MakeScopedIdNameIfIndependent(GetPropertyString(wxT("Id name")));

            // Old: %IDENTIFIER%
            s.Replace(wxT("%IDENTIFIER%"), idName);
            s.Replace(wxT("%ID%"), idName);
            s.Replace(wxT("%SIZE%"), szStr);
            s.Replace(wxT("%POSITION%"), posStr);
            s.Replace(wxT("%STYLE%"), styleList);
            
            // Also replace property values
            // TODO: need to check custom control definition to see if the property
            // actually has an image editor, in which case we should generate GetBitmapResource.
            // Hm, don't see why prop->GetEditorType() won't suffice, so not checking
            // the def for now.

            for (wxObjectList::compatibility_iterator node = GetProperties().GetList().GetFirst(); node; node = node->GetNext())
            {
                wbProperty* prop = (wbProperty*) node->GetData();
                wxString name = wxT("%") + prop->GetName() + wxT("%");
                wxString value = prop->GetValue();

                bool dontTranslateString = false;

                if (s.Find(name) != wxNOT_FOUND)
                {
                    wxString propType; // e.g. wxString
                    if (def)
                    {
                        wbCustomControlProperty* propDef = def->GetProperties().FindProperty(prop->GetName());
                        if (propDef)
                        {
                            dontTranslateString = !propDef->m_translateable;
                            propType = propDef->m_type;
                        }
                    }
                    wxString variantType = prop->GetVariant().GetType();
                    if (propType.IsEmpty())
                    {
                        if (prop->GetEditorType() == wxT("stringlist"))
                            propType = wxT("wxArrayString");
                        else
                            propType = variantType;
                    }

                    value = GeneratePropertyValue(prop, prop->GetEditorType(), propType, str, dontTranslateString);
                    s.Replace(name, value);

                    // Tell the calling code that we've used this property, so we don't need to initialise its value
                    // (e.g. bitmap or string array) explicitly.
                    if (propertiesUsed && propertiesUsed->Index(prop->GetName()) == wxNOT_FOUND)
                        propertiesUsed->Add(prop->GetName());
                }
            }
        }
    }

    str << wxT("\t") ;

    if (variableName != memberVariableName)
        str << className << wxT("* ");

    str << variableName << wxT(" = new ") << className ;

    if (!customArgs.IsEmpty())
    {
        args = customArgs;
    }

    if (twoStepConstruction && allowTwoStep)
    {
        if (!customCtorArgs.IsEmpty())
            str << wxT("( ") << customCtorArgs << wxT(" )");
        str << wxT(";\n");
        str << wxT("\t") << variableName << wxT("->Create( ") << args << wxT(" );\n");
    }
    else
    {
        str << wxT("( ") << args << wxT(" );\n");
    }

    return str;
}

/// Called when the user has changed a property.
wbApplyValue wbWindowProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name = prop->GetName();

    if (name == _T("Class") || name == _T("Base class"))
    {
        // Queue up a name change to apply to the
        // code.
        if (prop->GetVariant() != oldValue)
        {
            wxString className;
            // If the base class name, we also want to store the class name so we can
            // construct suitable search strings.
            if (name == _T("Base class"))
            {
                className = GetProperties().FindPropertyValueString(wxT("Class"));
            }
            wbProxy* topLevelProxy = FindTopLevelProxy();
            if (topLevelProxy && topLevelProxy->GetDocument())
            {
                wbCodeChange* codeChange = new wbCodeChange(this, *prop, oldValue, className);
                topLevelProxy->GetDocument()->AddCodeChange(codeChange);
                UpdateTreeItem();
                
                // We also need to immediately update any event handlers
                if (name == _T("Class") && FindTopLevelProxy(false)->ApplyClassNameChange(oldValue.GetString(), prop->GetValue()))
                {
                    // If we made some changes, update the event editor view to reflect the changes
                    if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetViewableDocument())
                    {
                        wbDialogView* view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument()->GetView(), wbDialogView);
                        if (view)
                        {                    
                            if (view->GetEventEditor()->GetDocument())
                                view->GetEventEditor()->UpdateView();
                        }
                    }
                }
            }
        }
        return wbOK;
    }
#if 0
    if (name == _T("Class"))
    {
        UpdateTreeItem();
        return wbOK;
    }
#endif
    else if (name == wxT("Help text"))
    {
        wxString value = prop->GetValue();
        if (m_window && !value.IsEmpty())
        {
            if (m_window)
                m_window->SetHelpText(value);
        }
        return wbOK;
    }
    else if (name == wxT("External implementation"))
    {
        if (recreate)
        {
            wbDialogView* view = NULL;
            if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetViewableDocument())
                view = wxDynamicCast(GetPertinentProxy()->GetDocument()->GetViewableDocument()->GetView(), wbDialogView);
            if (view)
            {                    
                // Change all the function names that haven't
                // been customized by the user, and as a side-effect,
                // add a list of changes to be made to the source code.
                if (view->GetEventEditor()->GetDocument() == GetPertinentProxy()->GetDocument())
                    view->GetEventEditor()->UpdateView();
            }
        }
#if 0
        if (recreate && !prop->GetVariant().GetBool())
        {
#if wbUSE_DATA_EXCHANGE
            AddDataExchangeManagerProperties();
#endif
        }
#endif
        return wbOK;
    }
    else if (name == wxT("Separate files"))
    {
        if (recreate && FindTopLevelProxy() && FindTopLevelProxy()->GetDocument())
        {
            if (prop->GetVariant().GetBool() && !IsIndependent())
            {
                wxWindow* parent = wxGetApp().GetTopWindow();
                wxMessageBox(_("You must specify a derived class name in the Class property first\nand ensure that \"External implementation\" is not checked."), _("DialogBlocks Warning"), wxOK|wxICON_INFORMATION, parent);
                prop->GetVariant() = oldValue;
                return wbFAIL;
            }

            wxString implFilename = GetPropertyString(wxT("Implementation filename"));
            wxString headerFilename = GetPropertyString(wxT("Header filename"));

            if (prop->GetVariant().GetBool() && (implFilename.IsEmpty() || headerFilename.IsEmpty()))
            {
                wxWindow* parent = wxGetApp().GetTopWindow();
                if (wxYES == wxMessageBox(_("You must specify filenames before checking this option. Create filenames from the class name?"), _("DialogBlocks Warning"), wxYES_NO|wxICON_QUESTION, parent))
                {
                    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
                    wxString className = GetPropertyString(wxT("Class"));
                    
                    wxString cppFilenameNew = dialogModule->GetFilenameForClassName(className, wxT("cpp"));
                    wxString hFilenameNew = dialogModule->GetFilenameForClassName(className, wxT("h"));

                    if (implFilename.IsEmpty())
                        SetPropertyString(wxT("Implementation filename"), cppFilenameNew, false);
                    if (headerFilename.IsEmpty())
                        SetPropertyString(wxT("Header filename"), hFilenameNew, false);
                }
                else
                {
                    prop->GetVariant() = oldValue;
                    
                    return wbFAIL;
                }
            }

            wbDialogView* view = (wbDialogView*) FindTopLevelProxy()->GetDocument()->GetView();
            if (view)
            {
                bool separateFiles = prop->GetVariant().GetBool();

                if (separateFiles)
                    view->SwitchSourceFiles(view->GetCurrentDocumentWithSeparateFiles(), GetPertinentProxy()->GetDocument());
                else
                {
                    wbProxy* separateFilesAncestor = FindSeparateFilesAncestorProxy();
                    if (separateFilesAncestor)
                        view->SwitchSourceFiles(view->GetCurrentDocumentWithSeparateFiles(), separateFilesAncestor->GetPertinentProxy()->GetDocument());
                }
            }

            // Make all makefiles/project files dirty
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            pmProject* project = GetPertinentProxy()->GetDocument()->GetProject();
            if (dialogModule && project)
                dialogModule->SetMakefileDirty(project, NULL, true, true);
        }
        return wbOK;
    }
    else if (name == wxT("Tab label"))
    {
        wbBookCtrlProxy* notebookProxy = wxDynamicCast(GetParent(), wbBookCtrlProxy);
        wbPropertySheetDialogProxy* propSheetProxy = wxDynamicCast(GetParent(), wbPropertySheetDialogProxy);
        wxBookCtrlBase* bookctrl = NULL;
        wbProxy* bookProxy = NULL;
        int index = GetParent() ? GetParent()->GetChildren().IndexOf(this) : -1;

#if wbUSE_AUI_SUPPORT
        wbAuiNotebookProxy* auiNotebookProxy = wxDynamicCast(GetParent(), wbAuiNotebookProxy);;
        if (auiNotebookProxy)
        {
            wxAuiNotebook* auiNotebook = wxDynamicCast(auiNotebookProxy->GetWindow(), wxAuiNotebook);
            if (auiNotebook && index != wxNOT_FOUND && index < (int) auiNotebook->GetPageCount())

            {
                auiNotebook->SetPageText(index, ExtractLabel(prop->GetValue()));
            }
        }
        else
#endif
        {
            if (notebookProxy)
            {
                bookctrl = wbCastToBookCtrlBase(notebookProxy->GetWindow());
                bookProxy = notebookProxy;
            }
            else if (propSheetProxy)
            {
                bookctrl = wbCastToBookCtrlBase(propSheetProxy->GetBookCtrl());
                bookProxy = propSheetProxy;
            }
            
            if (bookProxy && bookctrl)
            {
                if (index != wxNOT_FOUND && index < (int) bookctrl->GetPageCount())
                {
#if wbUSE_TOOLBOOK
                    // wxToolbook can't replace label, so recreate
                    if (bookctrl->IsKindOf(CLASSINFO(wxToolbook)) && recreate && GetParent())
                    {
                        GetPertinentProxy()->GetParent()->RecreateElementHierarchy();
                    }
                    else
#endif
                        bookctrl->SetPageText(index, ExtractLabel(prop->GetValue()));
                }
            }
        }

        return wbOK;
    }
    else if (name == wxT("Tab icon"))
    {
        wbBookCtrlProxy* notebookProxy = wxDynamicCast(GetParent(), wbBookCtrlProxy);
        wbPropertySheetDialogProxy* propSheetProxy = wxDynamicCast(GetParent(), wbPropertySheetDialogProxy);
        int index = GetParent() ? GetParent()->GetChildren().IndexOf(this) : -1;

        if (IsVisibleForPlatform() && recreate)
        {
#if wbUSE_AUI_SUPPORT
            wbAuiNotebookProxy* auiNotebookProxy = wxDynamicCast(GetParent(), wbAuiNotebookProxy);;
            if (auiNotebookProxy)
            {
                wxAuiNotebook* auiNotebook = wxDynamicCast(auiNotebookProxy->GetWindow(), wxAuiNotebook);
                if (auiNotebook)
                {
                    bool isLoaded = false;
                    wxString filename(prop->GetValue());
                    if (!filename.IsEmpty())
                    {
                        wxBitmap bitmap;
                        if (LoadBitmapOrResource(bitmap, filename))
                        {
                            isLoaded = true;
                            auiNotebook->SetPageBitmap(index, bitmap);
                        }
                    }
                    if (!isLoaded)
                    {
                        auiNotebook->SetPageBitmap(index, wxNullBitmap);
                    }                    
                }
            }
            else
#endif
            {
                if (notebookProxy)
                {
                    // Recreate the image list and set all the icons
                    notebookProxy->CreateImageList();
                    notebookProxy->SetPageIcons();
                }
                else if (propSheetProxy)
                {
                    // Recreate the image list and set all the icons
                    propSheetProxy->CreateImageList();
                    propSheetProxy->SetPageIcons();
                }
            }            
        }

        return wbOK;
    }
    else if (name == wxT("Tab level"))
    {
        wbTreebookProxy* treebookProxy = wxDynamicCast(GetParent(), wbTreebookProxy);
        if (IsVisibleForPlatform() && recreate && treebookProxy)
        {
            bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
            treebookProxy->Reinitialise(inEditor);
        }

        return wbOK;
    }
#if wbUSE_AUI_SUPPORT
    else if (name == wxT("AUI manager"))
    {
        if (recreate)
        {
            // Check for independent
            if (!IsIndependent())
            {
                wxWindow* parent = wxGetApp().GetTopWindow();
                wxMessageBox(_("Sorry, cannot make this an AUI manager unless it has its own derived class."), _("DialogBlocks Warning"), wxOK|wxICON_INFORMATION, parent);
                prop->GetVariant() = oldValue;
                
                return wbFAIL;
            }

            // Check for sizers
            if (prop->GetVariant().GetBool())
            {
                for (wxObjectList::compatibility_iterator node = GetChildren().GetFirst(); node; node = node->GetNext())
                {
                    wbSizerProxy* sizerProxy = wxDynamicCast((wbProxy*) node->GetData(), wbSizerProxy);
                    if (sizerProxy)
                    {
                        wxWindow* parent = wxGetApp().GetTopWindow();
                        wxMessageBox(_("Sorry, cannot make this an AUI manager if there are still sizers present."), _("DialogBlocks Warning"), wxOK|wxICON_INFORMATION, parent);
                        prop->GetVariant() = oldValue;

                        return wbFAIL;
                    }
                }
            }

            SwitchAuiManagerStatus(prop->GetVariant().GetBool());
        }
        return wbOK;
    }
    else if (name == wxT("AUI managed"))
    {
        if (recreate)
            SwitchAuiManagedStatus(prop->GetVariant().GetBool());
        return wbOK;
    }
    else if (name == wxT("AUI toolbar"))
    {
        if (recreate)
        {
            SetAuiToolBarDefaults(prop->GetVariant().GetBool());
        }
        return wbOK;
    }
    else if (name == wxT("AUI close button") || name == wxT("AUI pin button") || name == wxT("AUI maximize button"))
    {
        if (recreate && IsAuiChild())
        {
            // This has to be done since these UI attributes are set in AddPane
            RemoveAuiPane();
            AddAuiPane();
        }
        return wbOK;
    }
    else if (name.Left(4) == wxT("AUI "))
    {
        UpdateAuiPaneProperties();
        return wbOK;
    }
#endif

#if 0
    else if ( name == wxT("Hidden") )
	{
		return wbOK ;
	}
#endif
	else if ( name == wxT("Background colour") )
	{
        wxString value = prop->GetValue();
        if (m_window && !value.IsEmpty())
        {	
            wxColour colour = GetColour(value); ;
            if (colour.Ok())
            {
                GetClientWindow()->SetBackgroundColour(colour);
            }
        }
        else if (m_window && recreate && IsVisibleForPlatform())
        {
            // If the colour is empty, recreate in order
            // to restore the default colour.
            GetPertinentProxy()->RecreateElementHierarchy();
        }
		return wbOK;
	}
	else if ( name == wxT("Foreground colour") )
	{
        wxString value = prop->GetValue();
        if (m_window && !value.IsEmpty())
        {	
            wxColour colour = GetColour(value); ;
            if (colour.Ok())
            {
                GetClientWindow()->SetForegroundColour(colour);
            }
        }
        else if (m_window && recreate && IsVisibleForPlatform())
        {
            // If the colour is empty, recreate in order
            // to restore the default colour.
            GetPertinentProxy()->RecreateElementHierarchy();
        }
		return wbOK;
	}
	else if ( name == wxT("Font") )
	{
        wxString value = prop->GetValue();
        if (m_window && !value.IsEmpty())
        {	
			wxFont font;
            if (wbFontSpecToFont(value, font))
            {
                GetClientWindow()->SetFont(font);
                if (recreate)
                    GetPertinentProxy()->RecreateElementHierarchy();
			}
        }
        else if (value.IsEmpty() && m_window && recreate && IsVisibleForPlatform())
        {
            GetPertinentProxy()->RecreateElementHierarchy();
        }
		return wbOK;
	}
    else if ( name == wxT("Header filename") )
    {
        if (recreate)
        {
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            pmProject* project = GetPertinentProxy()->GetDocument()->GetProject();
            if (dialogModule && project)
                dialogModule->MakeAppDirtyIfNecessary(project, this);
        }
        return wbOK;
    }
#if wbUSE_WINDOW_TEXTURES
    else if ( name == wxT("Texture") )
    {
        if (recreate)
        {
            if (oldValue.GetString().IsEmpty() && !prop->GetValue().IsEmpty())
            {
                wxString functionName, actionName, actionParameter, className;
                if (!HasEvent(wxT("wxEVT_PAINT"), functionName, actionName, actionParameter, className))
                {
                    wxWindow* parent = wxGetApp().GetTopWindow();
                    wxMessageBox(_("Enable the wxEVT_PAINT handler for this class to have DialogBlocks generate texture painting code."), _("DialogBlocks Information"), wxOK|wxICON_INFORMATION, parent);
                }
            }

            if (m_window)
                m_window->Refresh();
        }
        return wbOK;
    }
#endif
#if wbUSE_DATA_EXCHANGE
    else if (name == wbDATA_EXCHANGE_CLASS_NAME)
    {
        if (recreate)
        {
            wxString value = prop->GetValue();
            if (IsIndependent())
            {
                wxString thisWindowClass = GetPropertyString(wxT("Class"));
                // wxString headerFilename = GetPropertyString(wbDATA_EXCHANGE_HEADER_FILENAME);
                // wxString implFilename = GetPropertyString(wbDATA_EXCHANGE_IMPLEMENTATION_FILENAME);
                // wxString baseClassName = wxT("wxObject");
                wxString windowClass = GetPropertyString(wbDATA_EXCHANGE_MANAGER_WINDOW);
                // wxString dataSource = GetPropertyString(wbDATA_EXCHANGE_DATA_SOURCE);

                if (!value.IsEmpty() && oldValue.GetString().IsEmpty())
                {
                    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
                    wxString newDataClassName = dialogModule->DoDataExchangeTask(this, value, false /* don't update property editor */);
                    if (newDataClassName.IsEmpty())
                    {
                        prop->GetVariant() = oldValue;
                        return wbFAIL;
                    }
                    else
                    {
                        prop->GetVariant() = newDataClassName;
                    }
#if 0
                    wbDataExchangeWizard wizard(pmGetProjectManager().GetCurrentFrame());
                    wizard.SetProxy(this);
                    wizard.m_classPage->m_className = value;
                    wizard.m_classPage->m_baseClassName = wxT("wxObject");
                    wizard.m_filenamePage->m_headerFilename = headerFilename;
                    wizard.m_filenamePage->m_implementationFilename = implFilename;
                    wizard.m_classLocationPage->m_windowClass = windowClass;
                    wizard.m_dataSourcePage->m_dataSource = dataSource;

                    if (wizard.Run())
                    {
                        headerFilename = wizard.m_filenamePage->m_headerFilename;
                        implFilename = wizard.m_filenamePage->m_implementationFilename;
                        dataSource = wizard.m_dataSourcePage->m_dataSource;
                        windowClass = wizard.m_classLocationPage->m_windowClass;
                        value = wizard.m_classPage->m_className;
                        prop->GetVariant() = value;
                        
                        SetPropertyString(wbDATA_EXCHANGE_HEADER_FILENAME, headerFilename, false);
                        SetPropertyString(wbDATA_EXCHANGE_IMPLEMENTATION_FILENAME, implFilename, false);
                        SetPropertyString(wbDATA_EXCHANGE_MANAGER_WINDOW, windowClass, false);
                        SetPropertyString(wbDATA_EXCHANGE_DATA_SOURCE, dataSource, false);

                        baseClassName = wizard.m_classPage->m_baseClassName;

                        if (windowClass.IsEmpty() || windowClass == wxT("<This>") || windowClass == thisWindowClass)
                        {
                            wbDataExchangeClassManager classManager(this);
                            classManager.SetBaseClassName(baseClassName);
                            
                            classManager.RegenerateHeaderFile();
                            classManager.RegenerateImplementationFile();
                            classManager.CheckAddToSources();
                        }

                        return wbOK;
                    }
                    else
                    {
                        prop->GetVariant() = oldValue;
                        return wbFAIL;
                    }
#endif
                }
                else if (!value.IsEmpty() && !oldValue.GetString().IsEmpty())
                {
                    // Change the class name
                    wbDataExchangeClassManager classManager(this);
                    classManager.SetClassName(oldValue.GetString());
                    classManager.RenameClass(oldValue.GetString(), value);

                    return wbOK;
                }
                else if (value.IsEmpty() && !oldValue.GetString().IsEmpty())
                {
                    if (windowClass != wxT("<This>") && !windowClass.IsEmpty() && windowClass != thisWindowClass)
                    {
                        // Do nothing - we're using a different class
                    }
                    else
                    {
                        wbDataExchangeClassManager classManager(this);
                        classManager.SetClassName(oldValue.GetString());
                        if (classManager.DeleteFiles(pmGetProjectManager().GetCurrentFrame(), true /* prompt */))
                        {
                            SetPropertyString(wbDATA_EXCHANGE_IMPLEMENTATION_FILENAME, wxEmptyString, false);
                            SetPropertyString(wbDATA_EXCHANGE_HEADER_FILENAME, wxEmptyString, false);
                        }
                    }
                }
            }
        }
        return wbOK;
    }
#endif
    else
        return wbProxy::ApplyProperty(prop, oldValue, recreate);
}

/// Apply width and height properties.
wbApplyValue wbWindowProxy::ApplySizeProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name(prop->GetName());

    if (name == wxT("Width") || name == wxT("Height"))
    {
        if (m_window)
        {
            long width, height;
            if (name == wxT("Width"))
            {
                width = ConvertUnitX(prop->GetVariant().GetLong());
                height = ConvertUnitY(GetPropertyLong(wxT("Height")));
            }
            else
            {
                width = ConvertUnitX(GetPropertyLong(wxT("Width")));
                height = ConvertUnitY(prop->GetVariant().GetLong());
            }

            wxSize actualMinSize = m_window->GetMinSize();
            if (height != -1)
                actualMinSize.y = height;
            if (width != -1)
                actualMinSize.x = width;

            wbSizerProxy* parentSizer = wxDynamicCast(GetParent(), wbSizerProxy);
            if (parentSizer && parentSizer->GetSizer() && GetParent()->GetPropertyBool(wxT("Fit to content")))
            {
                parentSizer->GetSizer()->SetItemMinSize(m_window, actualMinSize);

            }
#if SET_MIN_SIZE
            if (/* m_window->IsKindOf(CLASSINFO(wxPanel)) || */ !m_window->IsKindOf(CLASSINFO(wxScrolledWindow)) || !GetPropertyBool(wxT("Fit to content")))
            {
                m_window->SetSize(width, height);

                // For toolbars, this messes up AUI sizing
                if (!m_window->IsKindOf(CLASSINFO(wxToolBar)) && !m_window->GetSizer())
                    m_window->SetMinSize(actualMinSize);
            }
#endif
        }
        return wbOK;
    }
    else if (name == wxT("X"))
    {
        if (m_window)
        {
            int x = (int) ConvertUnitX(prop->GetVariant().GetLong());
            int y = (int) ConvertUnitY(GetPropertyLong(wxT("Y")));
            m_window->Move(wxPoint(x, y));
        }
        return wbOK;
    }
    else if (name == wxT("Y"))
    {
        if (m_window)
        {
            int x = (int) ConvertUnitX(GetPropertyLong(wxT("X")));
            int y = (int) ConvertUnitY(prop->GetVariant().GetLong());
            m_window->Move(wxPoint(x, y));
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Add separate files property, and implementation/header properties
void wbWindowProxy::AddSeparateFileProperties()
{
    AddProperty(
        _("Check if you wish the code for this window to be in separate files."),
        wxVariant((bool) false, wxT("Separate files")));

    AddProperty(
        _("The C++ implementation filename for the class, for example mypanel.cpp."),
        wxVariant(wxEmptyString, wxT("Implementation filename")),
        wxT("filename"));

    AddProperty(
        _("The C++ header filename for the class, for example mypanel.h."),
        wxVariant(wxEmptyString, wxT("Header filename")),
        wxT("filename"));

}

void wbWindowProxy::AddTextureProperties()
{
#if wbUSE_WINDOW_TEXTURES
    GetProperties().AddProperty(
        new wbProperty(
        _("Supply an image for showing a texture on the window background."),
        wxVariant(wxEmptyString, wxT("Texture")),
        wxT("image")
        ));

    wbProperty* prop = GetProperties().AddProperty(
        new wbProperty(
        _("Specify the texture style."),
        wxVariant(wxT("Tiled"), wxT("Texture style")),
        wxT("choice") // editor
        ));

    wxArrayString choices;
    choices.Add(wxT("Tiled"));
    choices.Add(wxT("Centred"));
    prop->SetChoices(choices);
#endif
}

/// Add visual properties.
void wbWindowProxy::AddVisualProperties()
{
	GetProperties().AddProperty(
		new wbProperty(
        _("Specify the background colour of a window."),
        wxVariant(wxT(""), wxT("Background colour")),
        wxT("colour") // editor
		));

	GetProperties().AddProperty(
		new wbProperty(
        _("Specify the foreground colour of a window."),
        wxVariant(wxT(""), wxT("Foreground colour")),
        wxT("colour") // editor
		));

	GetProperties().AddProperty(
		new wbProperty(
        _("Specify the font properties of a window separated by commas: [System Font:] Point Size, Family, Style, Weight, Underlined, Facename. Clear this string to specify the default font; for each font property specify 'default' to base that property on the value of wxNORMAL_FONT (or the specified system font). You can prefix the point size with an asterisk (*) to specify a relative font size, to be multiplied by the system font size. Double-click to show a font selector.<p>For example:<p>12,wxSWISS,wxITALIC,wxBOLD,false,default<br>wxSYS_DEFAULT_GUI_FONT:*1.2,default,default,wxBOLD,false,default"),
        wxVariant(wxT(""), wxT("Font")),
        wxT("font") // editor
		));

    GetProperties().AddProperty(
		new wbProperty(
        _("Specify whether the control is initially invisible."),
        wxVariant((bool) false, wxT("Hidden")),
        wxT("") // editor
		));

    GetProperties().AddProperty(
		new wbProperty(
        _("Specify whether the control is initially enabled."),
        wxVariant((bool) true, wxT("Enabled")),
        wxT("") // editor
		));

    AddPlatformProperties();
}

/// Add variable and variant properties.
void wbWindowProxy::AddDataExchangeManagerProperties()
{
#if wbUSE_DATA_EXCHANGE
    if (HasProperty(wbDATA_EXCHANGE_CLASS_NAME))
        return;

    {
        stPropertyCategory category(wxTRANSLATE("Data Transfer"));

        //if (IsIndependent())
        {
            GetProperties().AddProperty(
                new wbProperty(
                _("Specify the data source - the location of the data object. Often this will be GetData() if this window is the data manager window."),
                wxVariant(wxT(""), wbDATA_EXCHANGE_DATA_SOURCE),
                wxT("") // editor
                ));

            GetProperties().AddProperty(
                new wbProperty(
                _("Specify a data class to store the data in instead of the window class. DialogBlocks will generate and maintain the data class."),
                wxVariant(wxEmptyString, wbDATA_EXCHANGE_CLASS_NAME),
                wxT("") // editor
                ));
            
            GetProperties().AddProperty(
                new wbProperty(
                _("Specify the implementation filename (.cpp) for the separate data class."),
                wxVariant(wxEmptyString, wbDATA_EXCHANGE_IMPLEMENTATION_FILENAME),
                wxT("filename") // editor
                ));
            
            GetProperties().AddProperty(
                new wbProperty(
                _("Specify the header filename (.h) for the separate data class."),
                wxVariant(wxEmptyString, wbDATA_EXCHANGE_HEADER_FILENAME),
                wxT("filename") // editor
                ));

            wbProperty* prop = GetProperties().AddProperty(
                new wbProperty(
                _("Specify the window class that is managing the data class. In the simplest case, it will be empty or <This> (this window). \
If you specify <None>, a manually edited data class is assumed."),
                wxVariant(wxT(""), wbDATA_EXCHANGE_MANAGER_WINDOW),
                wxT("editablechoice") // editor
                ));
            wxArrayString choices;
            choices.Add(wxT("<This>"));
            choices.Add(wxT("<None>"));
            prop->SetChoices(choices);

        }
    }
#endif
}

/// Add variable and variant properties.
void wbWindowProxy::AddVariableProperties()
{
    {
#if wbUSE_DATA_EXCHANGE
        stPropertyCategory category(wxTRANSLATE("Data Transfer"));
#endif        
        
        wbProperty* variableProp = new wbProperty(
            _("Specify a data variable to validate."),
            wxVariant(wxT(""), wxT("Data variable")),
            wxT("variable") // editor
            );
        GetProperties().AddProperty(variableProp);
        
        wbProperty* validatorProp = new wbProperty(
            _("Specify a validator to use with the variable you have chosen."),
            wxVariant(wxT(""), wxT("Data validator")),
            wxT("editablechoice") // editor
            );
        GetProperties().AddProperty(validatorProp);
        
        wxArrayString choices;
        choices.Add(wxT("wxGenericValidator(& %VARIABLE%)"));
        choices.Add(wxT("wxTextValidator(wxFILTER_NONE, & %VARIABLE%)"));
        validatorProp->SetChoices(choices);
    }

    AddDataExchangeManagerProperties();
}

/// Add "Custom arguments" property
void wbWindowProxy::AddCustomArgumentsProperty()
{
    wbProperty* prop = new wbProperty(
        _("Specify custom arguments for the constructor or Create function in place of the usual ones for this window. You may specify %PARENT% for the \
parent variable, %ID% for the identifier name, %POSITION% for position, %SIZE% for size, and %STYLE% for window style."),
        wxVariant(wxT(""), wxT("Custom arguments")),
        wxT("multiline") // editor
        );
	GetProperties().AddProperty(prop);

    wbProperty* prop2 = new wbProperty(
        _("Specify custom arguments for the window constructor, if two-step construction is being used. \
The constructor will be passed these arguments, while Create will be called with the usual arguments."),
        wxVariant(wxT(""), wxT("Custom ctor arguments")),
        wxT("multiline") // editor
        );
	GetProperties().AddProperty(prop2);
}

/// Add Event sources property
void wbWindowProxy::AddEventSourcesProperty()
{
    GetProperties().AddProperty(
        new wbProperty(
        _("A comma-separated list of identifier names of further event sources such as menus. The event handlers for these sources will be defined in this class."),
        wxVariant(wxT(""), wxT("Event sources")),
        wxT("multiline")));
}

void wbWindowProxy::AddEssentialWindowProperties(const wxString& idName, long idValue, const wxString& className, const wxString& baseClassName, int flags)
{
    wxString theBaseClassName = baseClassName;
    if (theBaseClassName.IsEmpty())
        theBaseClassName = className;

    if (flags & wbPROPERTY_ID_NAME)
    {
        AddProperty(
            _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
           wxVariant(idName, wxT("Id name")), wxT("identifier"));
    }

    if (flags & wbPROPERTY_ID_VALUE)
    {
        AddProperty(
            _("The window identifier value."),
            wxVariant((long) idValue, wxT("Id value")));
    }

    if (flags & wbPROPERTY_WINDOW_NAME)
    {
        AddProperty(
            _("The window name, as accessed with SetName() and GetName(). This is not used by wxWidgets, but can be convenient for identifying windows during debugging, for example."),
            wxVariant(wxEmptyString, wxT("Name")));
    }

    {
        stPropertyCategory category(wxTRANSLATE("Class"));
        
        if (flags & wbPROPERTY_CLASS)
        {
            AddProperty(
                _("The window class name - you may have a custom class you wish to use. If 'Class' is different from 'Base class', a new class will be generated. To suppress this, check 'External implementation'."),
                wxVariant(className, wxT("Class")));
        }
        
#if wbUSE_CONTROLDERIVATION
        if (flags & wbPROPERTY_BASE_CLASS)
        {
            AddProperty(
                _("The window base class name. If you are not deriving a class, it is usually the same as the Class."),
                wxVariant(theBaseClassName, wxT("Base class")));
        }
#endif

        /*
        
          Problem: now when we read in old files, Class and Base class may be different if the user specified a different class name,
          and DB will attempt to generate the derived class. We could initialise External implementation to true to avoid this.
          
        */
        
#if wbUSE_CONTROLDERIVATION
        if (flags & wbPROPERTY_EXTERNAL_IMPLEMENTATION)
        {
            bool externalImplInit = false;
            if (flags & wbPROPERTY_EXTERNAL_IMPLEMENTATION_TRUE)
                externalImplInit = true;
            
            AddProperty(
                _("If the Class property is different from the Base class property, DialogBlocks will derive a separate class. Check this property if you do not want DialogBlocks to generate the declaration and implementation for this class, or clear it if you want DialogBlocks to generate a derived class."),
                wxVariant((bool) externalImplInit, wxT("External implementation")));
        }
#endif
        
#if wbUSE_CONTROLDERIVATION
        if (flags & wbPROPERTY_FILENAMES)
            AddSeparateFileProperties();
#endif
    }

    if (flags & wbPROPERTY_MEMBER)
    {
        AddProperty(
            _("The member variable name, such as m_theControl. Leave blank if you don't need a member variable for this control."),
            wxVariant(wxEmptyString, wxT("Member variable name")));
    }

}

/// Add general properties.
void wbWindowProxy::AddBasicWindowProperties(long useStyle, long useStyleEx)
{
    if (useStyle & wxNO_BORDER)
    GetProperties().AddProperty(
        new wbProperty(
        _("Displays no border."),
        wxVariant((bool) false, wxT("wxNO_BORDER")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT("window-border-style"), // exclusivity group name
        wxNO_BORDER));

    if (useStyle & wxSIMPLE_BORDER)
    GetProperties().AddProperty(
        new wbProperty(
        _("Displays a thin border around the window. wxBORDER is the old name for this style."),
        wxVariant((bool) false, wxT("wxSIMPLE_BORDER")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT("window-border-style"), // exclusivity group name
        wxSIMPLE_BORDER));

    if (useStyle & wxDOUBLE_BORDER)
    GetProperties().AddProperty(
        new wbProperty(
        _("Displays a double border. Windows only."),
        wxVariant((bool) false, wxT("wxDOUBLE_BORDER")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT("window-border-style"), // exclusivity group name
        wxDOUBLE_BORDER));

    if (useStyle & wxBORDER_THEME)
    GetProperties().AddProperty(
        new wbProperty(
        _("Displays a border consistent with the current platform and theme."),
        wxVariant((bool) false, wxT("wxBORDER_THEME")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT("window-border-style"), // exclusivity group name
        wxBORDER_THEME));

    if (useStyle & wxSUNKEN_BORDER)
    GetProperties().AddProperty(
        new wbProperty(
        _("Displays a sunken border."),
        wxVariant((bool) false, wxT("wxSUNKEN_BORDER")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT("window-border-style"), // exclusivity group name
        wxSUNKEN_BORDER));

    if (useStyle & wxRAISED_BORDER)
    GetProperties().AddProperty(
        new wbProperty(
        _("Displays a raised border."),
        wxVariant((bool) false, wxT("wxRAISED_BORDER")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT("window-border-style"), // exclusivity group name
        wxRAISED_BORDER));

    if (useStyle & wxSTATIC_BORDER)
    GetProperties().AddProperty(
        new wbProperty(
        _("Displays a border suitable for a static control. Windows only."),
        wxVariant((bool) false, wxT("wxSTATIC_BORDER")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT("window-border-style"), // exclusivity group name
        wxSTATIC_BORDER));

    if (useStyle & wxWANTS_CHARS)
    GetProperties().AddProperty(
        new wbProperty(
        _("Use this to indicate that the window wants to get all char events - even for keys like TAB or ENTER which are usually used for dialog navigation and which wouldn't be generated without this style."),
        wxVariant((bool) false, wxT("wxWANTS_CHARS")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT(""), // exclusivity group name
        wxWANTS_CHARS ));

#ifndef wxFULL_REPAINT_ON_RESIZE
#define wxFULL_REPAINT_ON_RESIZE wxNO_FULL_REPAINT_ON_RESIZE
#endif

    if (useStyle & (wxNO_FULL_REPAINT_ON_RESIZE|wxFULL_REPAINT_ON_RESIZE))
    {
        wbProperty* noFullRepaintProperty = GetProperties().AddProperty(
            new wbProperty(
            _("Disables repainting the window completely when its size is changed - you will have to repaint the new window area manually if you use this style. Currently only has an effect for Windows, and for version of wxWidgets before 2.5.1."),
            wxVariant((bool) false, wxT("wxNO_FULL_REPAINT_ON_RESIZE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("full-repaint-on-resize"), // exclusivity group name
            wxNO_FULL_REPAINT_ON_RESIZE ));
        noFullRepaintProperty->SetMinMaxVersion(wxT(""), wxT("2.5.0"));
        
        // if (useStyle & wxFULL_REPAINT_ON_RESIZE)
        wbProperty* fullRepaintProperty = GetProperties().AddProperty(
            new wbProperty(
            _("New in 2.5.1. Use this style to force a complete redraw of the window whenever it is resized instead of redrawing just the part of the window affected by resizing. Note that this was the behaviour by default before 2.5.1 release and that if you experience redraw problems with the code which previously used to work you may want to try this."),
            wxVariant((bool) false, wxT("wxFULL_REPAINT_ON_RESIZE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("full-repaint-on-resize"), // exclusivity group name
            wxFULL_REPAINT_ON_RESIZE ));
        fullRepaintProperty->SetMinMaxVersion(wxT("2.5.1"), wxT(""));
    }
    
    if (useStyle & wxCLIP_CHILDREN)
    GetProperties().AddProperty(
        new wbProperty(
        _("Use this style to eliminate flicker caused by the background being repainted, then children being painted over them. Windows only."),
        wxVariant((bool) false, wxT("wxCLIP_CHILDREN")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT(""), // exclusivity group name
        wxCLIP_CHILDREN ));

    if (useStyle & wxHSCROLL)
    GetProperties().AddProperty(
        new wbProperty(
        _("Specify whether a horizontal scrollbar is to be shown."),
        wxVariant((bool) true, wxT("wxHSCROLL")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT(""), // exclusivity group name
        wxHSCROLL));

    if (useStyle & wxVSCROLL)
    GetProperties().AddProperty(
        new wbProperty(
        _("Specify whether a vertical scrollbar is to be shown."),
        wxVariant((bool) true, wxT("wxVSCROLL")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT(""), // exclusivity group name
        wxVSCROLL));

    if (useStyle & wxTAB_TRAVERSAL)
    GetProperties().AddProperty(
        new wbProperty(
        _("Adds automatic tab traversal to the window."),
        wxVariant((bool) false, wxT("wxTAB_TRAVERSAL")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT(""), // exclusivity group name
        wxTAB_TRAVERSAL));

    if (useStyle & wxALWAYS_SHOW_SB)
    GetProperties().AddProperty(
        new wbProperty(
        _("If a window has scrollbars, disable them instead of hiding them when they are not needed (i.e. when the size of the window is big enough to not require the scrollbars to navigate it). This style is currently implemented for wxMSW, wxGTK and wxUniversal and does nothing on the other platforms."),
        wxVariant((bool) false, wxT("wxALWAYS_SHOW_SB")),
        wxT(""), // editor
        wxT("window-style"), // group name
        wxT(""), // exclusivity group name
        wxALWAYS_SHOW_SB));

    if (useStyleEx & wxWS_EX_VALIDATE_RECURSIVELY)
    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies recursive validation."),
        wxVariant((bool) false, wxT("wxWS_EX_VALIDATE_RECURSIVELY")),
        wxT(""), // editor
        wxT("window-style-ex"), // group name
        wxT(""), // exclusivity group name
        wxWS_EX_VALIDATE_RECURSIVELY));

    if (useStyleEx & wxWS_EX_BLOCK_EVENTS)
    GetProperties().AddProperty(
        new wbProperty(
        _("wxCommandEvents and the objects of the derived classes are forwarded to the parent window and so on recursively by default. Using this flag for the given window allows to block this propagation at this window, i.e. prevent the events from being propagated further upwards. Dialogs have this flag on by default."),
        wxVariant((bool) false, wxT("wxWS_EX_BLOCK_EVENTS")),
        wxT(""), // editor
        wxT("window-style-ex"), // group name
        wxT(""), // exclusivity group name
        wxWS_EX_BLOCK_EVENTS));

    if (useStyleEx & wxWS_EX_TRANSIENT )
    GetProperties().AddProperty(
        new wbProperty(
        _("Don't use this window as an implicit parent for the other windows: this must be used with transient windows as otherwise there is the risk of creating a dialog/frame with this window as a parent which would lead to a crash if the parent is destroyed before the child."),
        wxVariant((bool) false, wxT("wxWS_EX_TRANSIENT")),
        wxT(""), // editor
        wxT("window-style-ex"), // group name
        wxT(""), // exclusivity group name
        wxWS_EX_TRANSIENT));

    GetProperties().AddProperty(
        new wbProperty(
        _("Custom window styles separated by pipes, e.g. STYLE1|STYLE2."),
        wxVariant(wxT(""), wxT("Custom styles"))));
}

/// Called when an abstract class is created, to prompt for appropriate values
bool wbWindowProxy::PromptForDerivedClassProperties(wxWindow* parent)
{
    wxString baseClassName = GetPropertyString(wxT("Base class"));
    wxString title;
    title.Printf(_("New %s"), baseClassName.c_str());

    wbElementDerivationDialog dlg;
    dlg.SetBaseClassName(baseClassName);
    dlg.Create(parent, wxID_ANY, title);

    if (dlg.ShowModal() == wxID_OK)
    {
        SetPropertyString(wxT("Class"), dlg.GetClassName());
        SetPropertyBool(wxT("External implementation"), dlg.GetExternalImplementation());
        SetPropertyBool(wxT("Separate files"), dlg.GetUseSeparateFiles());
        SetPropertyString(wxT("Implementation filename"), dlg.GetImplementationFilename());
        SetPropertyString(wxT("Header filename"), dlg.GetHeaderFilename());

        return true;
    }
    else
        return false;
}

/// Add this tool to the toolbar, if parent is a toolbar.
bool wbWindowProxy::AddToToolBar(wxWindow* win, bool inEditor)
{
    wxToolBar* toolBar = wxDynamicCast(win, wxToolBar);
    wxAuiToolBar* auiToolBar = wxDynamicCast(win, wxAuiToolBar);

    if (GetParent() && GetParent()->IsKindOf(CLASSINFO(wbWindowProxy)) && GetWindow())
    {
        //wxBestToolBar* toolBar = wxDynamicCast(((wbWindowProxy*)GetParent())->GetWindow(), wxBestToolBar);
        if (toolBar)
        {
            toolBar->AddControl((wxControl*) GetWindow());
            return true;
        }
        else if (auiToolBar)
        {
            auiToolBar->AddControl((wxControl*) GetWindow());
            return true;
        }
    }
    return false;
}

#if wbUSE_AUI_TOOLBAR

#if 0
/// Add this tool to the toolbar, if parent is a toolbar.
bool wbWindowProxy::AddToToolBar(wxAuiToolBar* toolBar, bool inEditor)
{
    if (GetParent() && GetParent()->IsKindOf(CLASSINFO(wbWindowProxy)) && GetWindow())
    {
        wxString controlLabel = GetPropertyString(wxT("Help text"));
        toolBar->AddControl((wxControl*) GetWindow(), controlLabel);
        return true;
    }
    return false;
}
#endif
#endif

/// Called when updating the whole layout:
/// different proxies have different ways
/// of laying themselves out.
void wbWindowProxy::DoLayout()
{
#if 0 // !wxCHECK_VERSION(2,5,3)
    if (GetClientWindow() && GetClientWindow()->GetAutoLayout() && GetClientWindow()->GetSizer())
    {
        if (GetPropertyBool(_T("Fit to content")))
            GetClientWindow()->GetSizer()->Fit(GetClientWindow());
        GetClientWindow()->Layout();
    }
#else

    wbScrolledWindowProxy* sw = wxDynamicCast(this, wbScrolledWindowProxy);

#ifdef __WXDEBUG__
    if (sw)
    {
        int i = 0;
        i ++;
    }
#endif

#if wbUSE_AUI_SUPPORT
    wxAuiManager* auiManager = GetAuiManager(false);
    if (auiManager)
        auiManager->Update();
    else
#endif
    if (GetClientWindow() && GetClientWindow()->GetSizer())
    {
        if (sw && GetPropertyBool(wxT("Fit to content")))
        {
            wxScrolledWindow* s = (wxScrolledWindow*) GetClientWindow();
#if 1
            s->FitInside();
#else
            // TESTING
            wxSize sz = s->GetBestVirtualSize();
            s->SetVirtualSize(sz.x, sz.y);
#endif
        }
        else
        {
            GetClientWindow()->Layout();

            // Don't try to fit a frame's content window if the frame itself isn't set to fit
            wbFrameProxy* frameParent = wxDynamicCast(GetParent(), wbFrameProxy);
            bool parentFit = (GetParent() != NULL) && GetParent()->GetPropertyBool(_T("Fit to content"));
            bool canFit = !frameParent || (frameParent && parentFit);
            
            if (GetPropertyBool(_T("Fit to content")) && canFit && (!GetParent() ||
                (!GetParent()->IsKindOf(CLASSINFO(wbBookCtrlProxy)) &&
                !GetParent()->IsKindOf(CLASSINFO(wbSplitterWindowProxy)) &&
                !GetParent()->IsKindOf(CLASSINFO(wbPropertySheetDialogProxy))
                )))
                GetClientWindow()->Fit();
        }

#if 0 // def __WXDEBUG__
        wxString idName(GetPropertyString(wxT("Id name")));

        wxSize minSize = GetClientWindow()->GetMinSize();
        wxSize bestSize = GetClientWindow()->GetBestSize();

        wxString msg;
        msg.Printf(wxT("%s min size: (%d, %d), best size: (%d, %d)"), (const wxChar*) idName,
            minSize.x, minSize.y, bestSize.x, bestSize.y);
        wxLogDebug(msg);
#endif
    }

#if 0
    wbSizerProxy* sizerProxy = wxDynamicCast(GetParent(), wbSizerProxy);
    if (sizerProxy && sizerProxy->GetSizer() && GetWindow())
    {
        int w = (int) GetPropertyLong(wxT("Width"));
        int h = (int) GetPropertyLong(wxT("Height"));
        sizerProxy->GetSizer()->SetItemMinSize(GetWindow(), w, h);
        if (GetClientWindow())
            GetClientWindow()->Layout();
    }
#endif
#endif
}

/// Allows a proxy class to take action after
/// addition of a child
void wbWindowProxy::OnAddChild(wbProxy* proxy)
{
#if wbUSE_AUI_SUPPORT
    wbWindowProxy* windowProxy = wxDynamicCast(proxy, wbWindowProxy);
    if (windowProxy && IsAuiManager() &&
        !(IsKindOf(CLASSINFO(wbFrameProxy)) &&
                   (proxy->IsKindOf(CLASSINFO(wbStatusBarProxy)) || proxy->IsKindOf(CLASSINFO(wbMenuBarProxy)))))
    {
        windowProxy->AddAuiChildWindowProperties();
        windowProxy->AddAuiPane();
        // windowProxy->UpdateAuiPaneProperties();
    }
#else
    wxUnusedVar(proxy);
#endif
}

/// Allows a proxy class to take action after
/// removal of a child
void wbWindowProxy::OnRemoveChild(wbProxy* proxy, int flags)
{
#if wbUSE_AUI_SUPPORT
    wbWindowProxy* windowProxy = wxDynamicCast(proxy, wbWindowProxy);
    if (windowProxy && windowProxy->IsAuiChild())
    {
        if ((flags & wbREMOVE_CHILD_HIDING) == 0)
            windowProxy->RemoveAuiChildWindowProperties();
        wxAuiManager* manager = GetAuiManager();
        if (manager && manager->GetManagedWindow())
            manager->Update();
    }
#endif

    // If we have two top-level sizers, and remove one,
    // we might need to find the other and make it the
    // top-level sizer again.
    if (proxy->IsKindOf(CLASSINFO(wbSizerProxy)) && GetWindow())
    {
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbSizerProxy* sizerProxy = wxDynamicCast(node->GetData(), wbSizerProxy);
            if (sizerProxy && sizerProxy != proxy && sizerProxy->GetSizer())
            {
                GetClientWindow()->SetSizer(sizerProxy->GetSizer(), false);
                break;
            }
            node = node->GetNext();
        }
    }
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbWindowProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
    wbProxy::IntegrityCheck(errors);

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorIdentifierClash) && HasProperty(wxT("Id name")) && GetDocument() &&
        wbProxy::GetStandardIdentifierForName(GetPropertyString(wxT("Id name"))) == -1)
    {
        long idValue = GetPropertyLong(wxT("Id value"));
        wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
        pmProject* project = GetDocument()->GetProject();
        if (project && idValue != -1 && dialogModule->GetIdentifierValueUsageCount(idValue) > 1)
        {
            // TODO: testing the name of the first-found element with the same id value
            // probably isn't good enough; we should only increment the id value usage count
            // if the name was different. Or, search for an element whose value is the same
            // but whose id name is different, and only add error if they are different.

            wbProxy* other = dialogModule->FindWindowById(project, idValue, NULL, this);
            if (other && (other->GetPropertyString(wxT("Id name")) != GetPropertyString(wxT("Id name"))))
            {
                wbIntegrityErrorInstance inst(wbIntegrityErrorIdentifierClash, this, other);
                wxString extraText;
                extraText.Printf(_("Click <a href=\"proxy:%ld\">here</a> to see the element with the same identifier value."), (long) other);
                inst.SetExtraDescription(extraText);

                errors.Add(inst);
            }
        }
    }

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorStandardIdentifierClash) && HasProperty(wxT("Id name")) && GetDocument() &&
        wbProxy::GetStandardIdentifierForName(GetPropertyString(wxT("Id name"))) == -1)
    {
        long idValue = GetPropertyLong(wxT("Id value"));
        if (idValue != -1 && (idValue >= wxID_LOWEST && idValue <= wxID_HIGHEST))
        {
            wbIntegrityErrorInstance inst(wbIntegrityErrorStandardIdentifierClash, this);
            
            errors.Add(inst);
        }
    }

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorIdentifierOutOfRange) && HasProperty(wxT("Id name")) && GetDocument())
    {
        long idValue = GetPropertyLong(wxT("Id value"));
        if (idValue < -1 || idValue >= 32767)
        {
            wbIntegrityErrorInstance inst(wbIntegrityErrorIdentifierOutOfRange, this);
            
            errors.Add(inst);
        }
    }

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorMissingHelp) && GetPropertyString(wxT("Id name")) != wxT("wxID_STATIC") && HasProperty(wxT("Help text")) && GetPropertyString(wxT("Help text")).IsEmpty())
    {
        wbIntegrityErrorInstance inst(wbIntegrityErrorMissingHelp, this);
        errors.Add(inst);
    }

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorMissingTooltip) && HasProperty(wxT("Tooltip text")) && GetPropertyString(wxT("Tooltip text")).IsEmpty())
    {
        wbIntegrityErrorInstance inst(wbIntegrityErrorMissingTooltip, this);
        errors.Add(inst);
    }

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorMissingValidator) && HasProperty(wxT("Data variable")))
    {
        if (!GetPropertyString(wxT("Data variable")).IsEmpty() && GetPropertyString(wxT("Data validator")).IsEmpty())
        {
            wbIntegrityErrorInstance inst(wbIntegrityErrorMissingValidator, this);
            errors.Add(inst);
        }
    }

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorMissingFilename) && IsIndependent() && !HasProperty(wxT("Separate files")))
    {
        wbDialogModuleClientData* clientData = GetClientData();
        
        if (clientData && (clientData->m_workingMode != wbWORKING_MODE_XRC))
        {
            wxString cppFilename = GetPropertyString(wxT("Implementation filename"));
            wxString hFilename = GetPropertyString(wxT("Header filename"));
            
            if (cppFilename.IsEmpty() || hFilename.IsEmpty())
            {
                wbIntegrityErrorInstance inst(wbIntegrityErrorMissingFilename, this);
                errors.Add(inst);
            }
        }
    }

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorBadChildCount))
    {
        int sizerCount = 0;
        size_t i;
        for (i = 0; i < GetChildCount(); i++)
        {
            wbSizerProxy* sizerProxy = wxDynamicCast(GetChild(i), wbSizerProxy);
            if (sizerProxy)
                sizerCount ++;
        }
        if (sizerCount > 1)
        {
            wbIntegrityErrorInstance inst(wbIntegrityErrorBadChildCount, this);
            wxString text(_("There should only be one top-level sizer in a window."));
            inst.SetExtraDescription(text);
            errors.Add(inst);
        }
    }

    bool checkObsoleteStyle = wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorObsoleteStyle);
    bool checkInapplicableStyle = wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorStyleNotApplicable);

    if (checkObsoleteStyle || checkInapplicableStyle)
    {
        wxString version = GetTargetVersion();
        if (!version.IsEmpty() && version != wxT("<Any>"))
        {
            size_t i;
            for (i = 0; i < GetProperties().GetCount(); i++)
            {
                wbProperty* prop = GetProperties().GetNth(i);

                // Special case: want to keep quiet about this style since we still use it to
                // tell DB we want a modal dialog

                if (prop->GetName() != wxT("wxDIALOG_MODAL"))
                {
                    if (!prop->GetGroupName().IsEmpty() && prop->GetVariant().GetBool())
                    {
                        wxString styleName = prop->GetName();

                        wxString sizerNote;
                        if (prop->GetGroupName() == wxT("sizer-flag"))
                            sizerNote = wxT(" Note that this style is listed in the Sizer properties page, not the Styles page.");

                        if (checkInapplicableStyle && !prop->GetMinVersion().IsEmpty() && wbVersionGt(prop->GetMinVersion(), version))
                        {
                            wbIntegrityErrorInstance inst(wbIntegrityErrorStyleNotApplicable, this);
                            wxString text(wxString::Format(_("The style %s is not applicable to version %s of wxWidgets."), styleName.c_str(), version.c_str()));
                            text += sizerNote;

                            wxString disableThisStyle(wxString::Format(_(" <a href=\"disablestyle:%d,%s\">Remove this style</a>."), (int) wbIntegrityErrorStyleNotApplicable, styleName.c_str()));
                            text += disableThisStyle;

                            inst.SetExtraDescription(text);
                            errors.Add(inst);
                        }
                        if (checkObsoleteStyle && !prop->GetMaxVersion().IsEmpty() && wbVersionGt(version, prop->GetMaxVersion()))
                        {
                            wbIntegrityErrorInstance inst(wbIntegrityErrorObsoleteStyle, this);
                            wxString text(wxString::Format(_("The style %s is obsolete in version %s of wxWidgets."), styleName.c_str(), version.c_str()));
                            text += sizerNote;

                            wxString disableThisStyle(wxString::Format(_(" <a href=\"disablestyle:%d,%s\">Remove this style</a>."), (int) wbIntegrityErrorObsoleteStyle, styleName.c_str()));
                            text += disableThisStyle;

                            inst.SetExtraDescription(text);
                            errors.Add(inst);
                        }
                    }
                }
            }
        }
    }
}
#endif


IMPLEMENT_DYNAMIC_CLASS(wbDialogProxy, wbWindowProxy)

/// Creates the window.
bool wbDialogProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (!dialogDoc)
        return false;
    wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
    if (!view)
        return false;

    wxSize sz = GetSize();
#if wbUSE_NONSCROLLING_PANEL
    wbNonscrollingDialogPanel* panel = new wbNonscrollingDialogPanel(view->GetDialogScrolledWindow(), -1, wxPoint(0, 0), sz,
#ifdef __WXGTK__
              wxRAISED_BORDER
#else
              wxDOUBLE_BORDER
#endif
              |wxFULL_REPAINT_ON_RESIZE);
#else
    wbDialogPanel* panel = new wbDialogPanel(view->GetDialogScrolledWindow(), -1, wxPoint(0, 0), sz,
#ifdef __WXGTK__
              wxRAISED_BORDER
#else
              wxDOUBLE_BORDER
#endif
              |wxFULL_REPAINT_ON_RESIZE);
#endif
    panel->Show(false);
    
    m_window = panel;
    view->GetDialogScrolledWindow()->SetDialogPanel(panel);
    panel->SetProxy(this);

    PushMouseHandler(inEditor);

    ApplyProperties(false);
    return true;
}

/// Destroys the window
bool wbDialogProxy::DestroyElement()
{
    wbWindowProxy::DestroyElement();

    wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (!dialogDoc)
        return false;
    wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
    if (!view)
        return false;

    view->GetDialogScrolledWindow()->SetDialogPanel(NULL);

    return true;
}

void wbRecursivelyFitInside(wbProxy* proxy)
{
    wbScrolledWindowProxy* sp = wxDynamicCast(proxy, wbScrolledWindowProxy);
    if (sp && sp->GetWindow() && sp->GetWindow()->GetSizer() && proxy->GetPropertyBool(wxT("Fit to content")))
    {
        wxSize sz = sp->GetSize();
        if (sz != wxDefaultSize)
        {
            sp->GetWindow()->Layout();
            sp->GetWindow()->GetSizer()->FitInside(sp->GetWindow());
        }
    }
    for (wxObjectList::compatibility_iterator child = proxy->GetChildren().GetFirst(); child; child = child->GetNext())
    {
        wbProxy* cp = (wbProxy*) child->GetData();
        wbRecursivelyFitInside(cp);
    }
}

/// Called when updating the whole layout:
/// different proxies have different ways
/// of laying themselves out.
void wbDialogProxy::DoLayout()
{
    if (GetWindow())
    {
#if wbUSE_AUI_SUPPORT
        wbDialogPanel* panel = wxDynamicCast(GetClientWindow(), wbDialogPanel);
        if (panel && panel->GetAuiManager())
        {
            panel->GetAuiManager()->Update();
        }
        else
#endif
        {
            // TESTING (commenting out)
            // GetWindow()->Layout();
            if (GetWindow()->GetSizer()
                && GetPropertyBool(_T("Fit to content")))
                GetWindow()->GetSizer()->Fit(GetWindow());
            GetWindow()->Layout();
            
            // Scrolled windows with widgets inside need FitInside
            // wbRecursivelyFitInside(this);
        }
    }
}

/// Recursively lays out hierarchy.
void wbRecursivelyResetWindows(wbProxy* proxy)
{
    wbSizerProxy* p = wxDynamicCast(proxy, wbSizerProxy);
    // wbWindowProxy* w = wxDynamicCast(proxy, wbWindowProxy);

    // Experimental
    // if (w && w->GetWindow())
    //    w->GetWindow()->InvalidateBestSize();

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        
        wbRecursivelyResetWindows(child);
        node = node->GetNext();
    }

    if (p && p->GetSizer())
    {
//        if (p->GetWindow())
//            p->GetWindow()->SetSize(wxSize(w, h));
        node = proxy->GetChildren().GetFirst();

        // Reset min size
        while (node)
        {
            wbProxy* child = (wbProxy*) node->GetData();
            wbWindowProxy* childP = wxDynamicCast(child, wbWindowProxy);
            if (childP && childP->GetWindow())
            {

#if SET_MIN_SIZE
                if (/* childP->GetWindow()->IsKindOf(CLASSINFO(wxPanel)) || */ !childP->GetWindow()->IsKindOf(CLASSINFO(wxScrolledWindow)) || !childP->GetPropertyBool(wxT("Fit to content")))
                {
/*
                    int w = (int) childP->GetPropertyLong(wxT("Width"));
                    int h = (int) childP->GetPropertyLong(wxT("Height"));
*/
                    wxSize sz = childP->GetSize();
                    int w = sz.x;
                    int h = sz.y;

                    // Don't set the min size for those controls that have their own
                    // sizer and set their min size in the constructor. Otherwise,
                    // setting the min size to -1, -1 will cause the best size to be
                    // used, which may not be defined for this control and so it'll end
                    // up a default large size.

                    if (!(!childP->IsContainer() && childP->GetWindow()->GetSizer()))
                    {
                        p->GetSizer()->SetItemMinSize(childP->GetWindow(), w, h);
                    }
                    // EXPERIMENTAL
                    // childP->GetWindow()->InvalidateBestSize();
                }
                else
                {
                    p->GetSizer()->SetItemMinSize(childP->GetWindow(), -1, -1);
                }
#endif
                childP->Layout();
            }

            node = node->GetNext();
        }
    }
}

wxSize wxSizerGetMinWindowSize( wxSizer* sizer, wxWindow *window )
{
    wxSize      minSize( sizer->GetMinSize() );
    wxSize      size( window->GetSize() );
    wxSize      client_size( window->GetClientSize() );

    return wxSize( minSize.x+size.x-client_size.x,
                   minSize.y+size.y-client_size.y );
}

// Return a window size that will fit within the screens dimensions
wxSize wxSizerFitSize( wxSizer* sizer, wxWindow *window )
{
    wxSize size     = wxSizerGetMinWindowSize( sizer, window );
    wxSize sizeMax  = window->GetMaxSize();

    // Limit the size if sizeMax != wxDefaultSize

    if ( size.x > sizeMax.x && sizeMax.x != wxDefaultCoord )
        size.x = sizeMax.x;
    if ( size.y > sizeMax.y && sizeMax.y != wxDefaultCoord )
        size.y = sizeMax.y;

    return size;
}

/// Recursively invalidate best sizes
void wxInvalidateBestSizes(wxWindow* win)
{
    win->InvalidateBestSize();

    wxWindowList::compatibility_iterator node = win->GetChildren().GetFirst();
    while (node)
    {
        wxWindow* child = wxDynamicCast(node->GetData(), wxWindow);
        wxInvalidateBestSizes(child);
        node = node->GetNext();
    }
}

// This is needed in 2.6.0 :-( to set elements that have not
// been set, thanks to deferred positioning.
void wxFixPositions(wxWindow* win)
{
    wxSizer* sizer = win->GetContainingSizer();
    if (sizer)
    {
        wxSizerItem* item = sizer->GetItem(win, true);
        if (item->GetRect().GetPosition() != win->GetPosition())
        {
            win->Move(item->GetRect().GetPosition());
        }
    }

    for ( wxWindowList::compatibility_iterator node = win->GetChildren().GetFirst();
    node;
    node = node->GetNext() )
    {
        wxWindow *child = node->GetData();
        wxFixPositions(child);        
    }
}

/// Override to do something other than recursively layout
void wbDialogProxy::Layout()
{
    if (GetWindow())
    {
        wxInvalidateBestSizes(GetWindow());
        wbRecursivelyResetWindows(this);

        wbProxy::Layout();

        //GetWindow()->Layout();
        if (GetWindow()->GetSizer()
            && GetPropertyBool(_T("Fit to content")))
        {
#if 0
            GetWindow()->GetSizer()->Fit(GetWindow());
#else
            // We're pretending to be top-level, so use
            // code found in wxSizer::Fit
            wxSize size(wxSizerFitSize(GetWindow()->GetSizer(), GetWindow()));
            GetWindow()->SetSize( size );
#endif
        }
        else
        {
            wxSize sz = GetSize();
            int w = sz.x;
            int h = sz.y;

            // A wizard, for example, has no explicit size, so ignore it
            if (w != 0 && h != 0)
            {
                wxSize sz = GetWindow()->GetSize();
                if (sz == wxSize(w, h))
                    GetWindow()->Layout();
                else
                    GetWindow()->SetSize(w, h);
            }
        }

        // Sash positions can be incorrectly set during initial sizing
        SetSashPositions();
    }
}

/// Adds properties
void wbDialogProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_DIALOG"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    {
#if wbUSE_CONTROLDERIVATION
        stPropertyCategory category(wxTRANSLATE("Class"));
#endif
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The window class name."),
            wxVariant(wxT("Dialog"), wxT("Class"))));
        
        wbProperty* prop = new wbProperty(
            _("The base class of the window - enter wxDialog, wxPanel or a custom class name, defined separately."),
            wxVariant(wxT("wxDialog"), wxT("Base class")),
            wxT("editablechoice") // editor
            );
        
        wxArrayString hChoices;
        hChoices.Add(wxT("wxDialog"));
        hChoices.Add(wxT("wxPanel"));
        prop->SetChoices(hChoices);
        
        GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("The type of window - wxDialog or wxPanel. DialogBlocks determines the appropriate parameter list from this setting."),
            wxVariant(wxT("wxDialog"), wxT("Window kind")),
            wxT("choice") // editor
            );
        
        wxArrayString hChoices2;
        hChoices2.Add(wxT("wxDialog"));
        hChoices2.Add(wxT("wxPanel"));
        prop->SetChoices(hChoices2);
        
        GetProperties().AddProperty(prop);
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The C++ implementation filename for the class, for example mydialog.cpp."),
            wxVariant(wxT(""), wxT("Implementation filename")),
            wxT("filename")));  
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The C++ header filename for the class, for example mydialog.h."),
            wxVariant(wxT(""), wxT("Header filename")),
            wxT("filename")));  
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The XRC filename for the class, for example mydialog.xrc."),
            wxVariant(wxT(""), wxT("XRC filename")),
            wxT("filename")));
    }

    GetProperties().AddProperty(
        new wbProperty(
        _("The dialog caption."),
        wxVariant(wxT("Dialog"), wxT("Title")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to centre the dialog."),
        wxVariant((bool) true, wxT("Centre"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The dialog icon. On Windows, this should contain 16x16 and/or 32x32 icons."),
        wxVariant(wxT(""), wxT("Icon")),
        wxT("image")));

#if wbUSE_ABSOLUTE
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to use dialog units (based on the default font) for size and position values."),
        wxVariant((bool) false, wxT("Dialog units"))));
#endif

    AddHelpProperties();
    AddVisualProperties();
    AddDataExchangeManagerProperties();
    AddTextureProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies the default dialog style, which may be different on different platforms."),
            wxVariant((bool) false, wxT("wxDEFAULT_DIALOG_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDEFAULT_DIALOG_STYLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Adds a caption to the dialog."),
            wxVariant((bool) true, wxT("wxCAPTION")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCAPTION));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Adds a resize border. Under Windows, the border will look the same but the dialog will be resizeable."),
            wxVariant((bool) true, wxT("wxRESIZE_BORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxRESIZE_BORDER));

#if 0        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays a thick frame around the dialog."),
            wxVariant((bool) false, wxT("wxTHICK_FRAME")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTHICK_FRAME));
#endif
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays a system menu."),
            wxVariant((bool) true, wxT("wxSYSTEM_MENU")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSYSTEM_MENU));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog stays on top of other windows (Windows only)."),
            wxVariant((bool) false, wxT("wxSTAY_ON_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSTAY_ON_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("By default, a dialog created with a NULL parent window will be given the application's top level window as parent. Use this style to prevent this from happening and create an orphan dialog. This is not recommended for modal dialogs."),
            wxVariant((bool) false, wxT("wxDIALOG_NO_PARENT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIALOG_NO_PARENT));
        
        // Not in earlier versions of wxWidgets
#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif
        
        wbProperty* closeBoxProperty = GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a close box on the window. wxWidgets 2.5.0 and above."),
            wxVariant((bool) true, wxT("wxCLOSE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCLOSE_BOX));
        closeBoxProperty->SetMinMaxVersion(wxT("2.5.0"), wxT(""));
        
        wbProperty* maxBoxProperty = GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a maximize box on the window. wxWidgets 2.5.0 and above."),
            wxVariant((bool) false, wxT("wxMAXIMIZE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxMAXIMIZE_BOX));
        maxBoxProperty->SetMinMaxVersion(wxT("2.4.0"), wxT(""));
        
        wbProperty* minBoxProperty = GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a minimize box on the window. wxWidgets 2.5.0 and above."),
            wxVariant((bool) false, wxT("wxMINIMIZE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxMINIMIZE_BOX));
        minBoxProperty->SetMinMaxVersion(wxT("2.4.0"), wxT(""));
        
        wbProperty* modalProperty = GetProperties().AddProperty(
            new wbProperty(
            _("If present, the dialog will be modal. Currently this is only used by code generated for the application class' OnInit function."),
            wxVariant((bool) true, wxT("wxDIALOG_MODAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIALOG_MODAL));
        modalProperty->SetMinMaxVersion(wxT("2.4.0"), wxT("2.7.0"));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN|wxTAB_TRAVERSAL,
            wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxWS_EX_TRANSIENT);

        GetProperties().SetProperty(wxT("wxWS_EX_VALIDATE_RECURSIVELY"), true);
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Under Windows, puts a query button on the caption. When pressed, Windows will go into a context-sensitive help mode and wxWidgets will send a wxEVT_HELP event if the user clicked on an application window. Note that this is an extended style and must be set by calling SetExtraStyle before Create is called (two-step construction)."),
            wxVariant((bool) false, wxT("wxDIALOG_EX_CONTEXTHELP")),
            wxT(""), // editor
            wxT("window-style-ex"), // group name
            wxT(""), // exclusivity group name
            wxDIALOG_EX_CONTEXTHELP));
    }

    {
        stPropertyCategory category(wxTRANSLATE("Sizer"));

        GetProperties().AddProperty(
            new wbProperty(
            _("If true, the dialog will fit to its contents, otherwise it will use the specified dialog size."),
            wxVariant((bool) true, wxT("Fit to content")),
            wxT(""), // editor
            wxT(""), // group name
            wxT(""), // exclusivity group name
            0));
    }

    {
        stPropertyCategory category(wxTRANSLATE("Size"));

        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog x position. Set this to -1 to use the default position."),
            wxVariant((long) -1, wxT("X"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog y position. Set this to -1 to use the default position."),
            wxVariant((long) -1, wxT("Y"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog width. Set this to -1 to use the default width."),
            wxVariant((long) ConvertUnitX(400, wbTO_DIALOG, parent), wxT("Width"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog height. Set this to -1 to use the default height."),
            wxVariant((long) ConvertUnitY(300, wbTO_DIALOG, parent), wxT("Height"))));
    }
    
#if wbUSE_AUI_SUPPORT
    AddAuiManagerProperties();
#endif

    AddEventSourcesProperty();

    SetPropertyBool(wxT("wxWS_EX_BLOCK_EVENTS"), true, false);
    SetPropertyBool(wxT("wxTAB_TRAVERSAL"), true, false);
}

/// Returns the names of all translatable properties in this proxy.
void wbDialogProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    properties.Add(wxT("Title"));
}

/// Called when the user has changed a property.
wbApplyValue wbDialogProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    // We don't apply any window styles now, only when
    // we create the dialog.

    wxString name(prop->GetName());
    if (name == _T("Class") || name == _T("Base class"))
    {
        return wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
    }
    else if (name == _T("Window kind"))
    {
        bool changed = false;
        wxString value = prop->GetVariant().GetString();
        if (value != oldValue.GetString())
        {
            wbProperty* baseClassProp = GetProperties().FindProperty(wxT("Base class"));
            if (value == wxT("wxDialog") || value == wxT("wxPanel"))
            {                
                // We only want to change the base class value
                // if it contradicts what we're setting here.
                if (baseClassProp)
                {
                    wxString baseClassValue = baseClassProp->GetVariant().GetString();
                    if ((baseClassValue != value) &&
                        (baseClassValue == wxT("wxDialog") || baseClassValue == wxT("wxPanel")))
                    {
                        baseClassProp->SetValue(value);
                    }
                }
            }
            
            // Queue up a name change to apply to the
            // code.
            if (changed && baseClassProp)
            {
                // We also want to store the class name so we can
                // construct suitable search strings.
                wxString baseClassValue = baseClassProp->GetVariant().GetString();
                wxString className = GetProperties().FindPropertyValueString(wxT("Class"));
                wbCodeChange* codeChange = new wbCodeChange(this, *baseClassProp, baseClassValue, className);
                GetDocument()->AddCodeChange(codeChange);
            }
        }
        
        return wbOK;
    }
    else if (name == _T("Title"))
    {
        // No: let the title for the dialog be different from
        // the name in the dialog editor.
        // GetDocument()->GetView()->OnChangeTitle(ExtractLabel(prop->GetValue()));
        return wbOK;
    }
    else if (name == _T("Icon"))
    {
        if (m_window && !prop->GetValue().IsEmpty())
        {
            wxTopLevelWindow* w = wxDynamicCast(m_window, wxTopLevelWindow);
            if (w)
            {
                wxIcon icon;
                if (!LoadIconOrResource(icon, prop->GetValue()))
                    icon = wxIcon(noicon16x16_xpm);
                if (icon.Ok())
                    w->SetIcon(icon);
            }
        }
        return wbOK;
    }
    else if (name == wxT("Width"))
    {
        if (!GetPropertyBool(wxT("Fit to content")))
        {
            int width = ConvertUnitX(prop->GetVariant().GetLong());
            int height = ConvertUnitY(GetPropertyLong(wxT("Height")));
            m_window->SetMinSize(wxSize(width, height));
            m_window->SetSize(-1, -1, width, height);
        }
        else
            m_window->SetMinSize(wxSize(-1, -1));
        return wbOK;
    }
    else if (name == wxT("Height"))
    {
        if (!GetPropertyBool(wxT("Fit to content")))
        {
            int height = ConvertUnitY(prop->GetVariant().GetLong());
            int width = ConvertUnitX(GetPropertyLong(wxT("Width")));
            m_window->SetMinSize(wxSize(width, height));
            m_window->SetSize(-1, -1, width, height);
        }
        else
            m_window->SetMinSize(wxSize(-1, -1));
        return wbOK;
    }
    else if (name == wxT("Fit to content"))
    {
        if (!prop->GetVariant().GetBool())
        {
            int width = ConvertUnitX(GetPropertyLong(wxT("Width")));
            int height = ConvertUnitY(GetPropertyLong(wxT("Height")));
            m_window->SetMinSize(wxSize(width, height));
            m_window->SetSize(-1, -1, width, height);
        }
        else
            m_window->SetMinSize(wxSize(-1, -1));
        return wbOK;
    }
    else if (name == wxT("Background colour") || name == wxT("Foreground colour"))
    {
        if (recreate && IsVisibleForPlatform())
        {
            GetPertinentProxy()->RecreateElementHierarchy();
            // The 'dialog' window is initially hidden to
            // reduce flicker
            if (GetWindow())
                GetWindow()->Show(true);
            return wbOK;
        }
        else
            return wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
    }
    else if ( name == wxT("Id name") )
    {
        wbWindowProxy::ApplyProperty(prop, oldValue, recreate);

        return wbOK;
    }
    else if (name == wxT("wxDIALOG_MODAL"))
    {
        if (recreate)
        {
            wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
            pmProject* project = GetDocument()->GetProject();
            if (dialogModule && project)
                dialogModule->MakeAppDirtyIfNecessary(project, this);
        }
        return wbOK;
    }
#if wbUSE_ABSOLUTE
    else if (name == wxT("Dialog units"))
    {
        if (GetDocument() && m_window)
        {
            pmDocument* doc = GetDocument()->GetViewableDocument();
            if (doc)
            {
                bool value = prop->GetVariant().GetBool();
                if (value != GetDocument()->GetDialogUnits())
                {
                    GetDocument()->SetDialogUnits(value);
                    ApplyDialogUnits(value, m_window, this);
#if 1
                    if (GetPertinentProxy()->GetDocument() && GetPertinentProxy()->GetDocument()->GetProject())
                    {
                        pmDocument* rootDoc = GetPertinentProxy()->GetDocument()->GetProject()->GetProjectRootNode();
                        if (rootDoc)
                        {
                            pmDocument* doc = GetPertinentProxy()->GetDocument()->GetViewableDocument();
                            wbDialogView* view = wxDynamicCast(doc->GetView(), wbDialogView);
                            if (view && view->GetDialogContainerWindow()->GetPropertyEditor())
                            {
                                view->GetDialogContainerWindow()->GetPropertyEditor()->CancelDelayedUpdate();

                                if (this == view->GetDialogContainerWindow()->GetPropertyEditor()->GetProxy())
                                    view->GetDialogContainerWindow()->GetPropertyEditor()->ShowProxy(this);
                            }
                        }
                    }
#else
                    // This seems to be causing crashes for some people - recreation of window
                    // seems unnecessary
                    RedisplayDocument();
#endif
                }
            }
        }
        return wbOK;
    }
#endif
    else if (name == wxT("Texture"))
    {
        return wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
    }
    else if (name == wxT("AUI manager"))
        return wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
    else if (name == wxT("Implementation filename") || 
             name == wxT("Header filename") ||
             name == wxT("XRC filename"))
    {
        return wbProxy::ApplyProperty(prop, oldValue, recreate);
    }
#if wbUSE_DATA_EXCHANGE
    else if (name == wbDATA_EXCHANGE_CLASS_NAME)
    {
        if (recreate)
            return wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
        else
            return wbOK;
    }
#endif
    else if ( name == wxT("Font") )
    {
        wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
        if (GetWindow() && recreate)
            GetWindow()->Show(true);

        return wbOK;
    }

    return wbUNKNOWN;
}

static void wbConvertDialogUnitsX(wbProxy* proxy, wxWindow* win, const wxString& propertyName, bool useDialogUnits)
{
    wbProperty* prop = NULL;
    if ((prop = proxy->GetProperties().FindProperty(propertyName)))
    {
        int x = (int) prop->GetVariant().GetLong();
        if (x != -1)
        {
            if (useDialogUnits)
                x = wbMorePreciseConvertPixelsToDialog(win, wxPoint(x, -1)).x;
            else
                x = win->ConvertDialogToPixels(wxPoint(x, -1)).x;
            prop->GetVariant() = (long) x;
        }
    }
}

static void wbConvertDialogUnitsY(wbProxy* proxy, wxWindow* win, const wxString& propertyName, bool useDialogUnits)
{
    wbProperty* prop = NULL;
    if ((prop = proxy->GetProperties().FindProperty(propertyName)))
    {
        int y = (int) prop->GetVariant().GetLong();
        if (y != -1)
        {
            if (useDialogUnits)
                y = wbMorePreciseConvertPixelsToDialog(win, wxPoint(-1, y)).y;
            else
                y = win->ConvertDialogToPixels(wxPoint(-1, y)).y;
            prop->GetVariant() = (long) y;
        }
    }
}


/// Apply dialog units change. We assume that
/// the proxies have not had this applied before (i.e.
/// we are sure that this is definitely a real state change.)
void wbDialogProxy::ApplyDialogUnits(bool useDialogUnits, wxWindow* window, wbProxy* proxy)
{
    if (!proxy)
        proxy = this;

    if (proxy->IsKindOf(CLASSINFO(wbWindowProxy)))
    {
        wbConvertDialogUnitsX(proxy, m_window, wxT("X"), useDialogUnits);
        wbConvertDialogUnitsY(proxy, m_window, wxT("Y"), useDialogUnits);
        wbConvertDialogUnitsX(proxy, m_window, wxT("Width"), useDialogUnits);
        wbConvertDialogUnitsY(proxy, m_window, wxT("Height"), useDialogUnits);
    }

    if (!proxy->GetUseSizerPixelCompatibility())
    {
        wbConvertDialogUnitsX(proxy, m_window, wxT("Wrapping width"), useDialogUnits);
        wbConvertDialogUnitsX(proxy, m_window, wxT("Border"), useDialogUnits);
        wbConvertDialogUnitsX(proxy, m_window, wxT("Empty cell width"), useDialogUnits);
        wbConvertDialogUnitsY(proxy, m_window, wxT("Empty cell height"), useDialogUnits);

        if (proxy->IsKindOf(CLASSINFO(wbGridProxy)))
        {
            wbConvertDialogUnitsX(proxy, m_window, wxT("Row label width"), useDialogUnits);
            wbConvertDialogUnitsY(proxy, m_window, wxT("Column label height"), useDialogUnits);
            wbConvertDialogUnitsX(proxy, m_window, wxT("Column width"), useDialogUnits);
            wbConvertDialogUnitsY(proxy, m_window, wxT("Row height"), useDialogUnits);
        }

        if (proxy->IsKindOf(CLASSINFO(wbSplitterWindowProxy)))
        {
            wbConvertDialogUnitsX(proxy, m_window, wxT("Sash position"), useDialogUnits);
            wbConvertDialogUnitsX(proxy, m_window, wxT("Minimum pane size"), useDialogUnits);
        }
    }

    wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child =(wbProxy*) node->GetData();
        ApplyDialogUnits(useDialogUnits, window, child);
        node = node->GetNext();
    }
    // TODO: maybe reapply size properties at this point,
    // to cope with rounding errors.
}

/// Generate a constructor for this element
wxString wbDialogProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
{
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString windowKind = GetWindowKind();
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString title = GetPropertyString(wxT("Title"));
    if (baseClassName.IsEmpty())
        baseClassName = wxT("wxDialog");
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");

    // Use symbols in the declaration rather than action
    // values so they can be replaced in the defines block
    wxString baseSymbolName = MakeIdentifier(className);
    wxString idSymbol = baseSymbolName + wxT("_IDNAME");
    wxString titleSymbol = baseSymbolName + wxT("_TITLE");
    wxString styleSymbol = baseSymbolName + wxT("_STYLE");
    wxString sizeSymbol = baseSymbolName + wxT("_SIZE");
    wxString positionSymbol = baseSymbolName + wxT("_POSITION");

    wxString str;
    if (isDeclaration)
    {
        // str << wxT("\t/// Constructors\n");
        str << InstantiateFunctionDeclTemplate(wxT("Constructors"));

        // 2-step constructor
        str << wxT("\t") << className << wxT("();\n");

        // 1-step constructor

        str << wxT("\t") << className;
        if (windowKind == wxT("wxPanel"))
        {
            str << wxT("( wxWindow* parent, wxWindowID id = ") << idSymbol << wxT(",");
            str << wxT(" const wxPoint& pos = ") << positionSymbol << wxT(",");
            str << wxT(" const wxSize& size = ") << sizeSymbol << wxT(",");
            str << wxT(" long style = ") << styleSymbol << wxT(" );\n\n");
        }
        else
        {
            str << wxT("( wxWindow* parent, wxWindowID id = ") << idSymbol << wxT(", const wxString& caption = ") << titleSymbol << wxT(",");
            str << wxT(" const wxPoint& pos = ") << positionSymbol << wxT(",");
            str << wxT(" const wxSize& size = ") << sizeSymbol << wxT(",");
            str << wxT(" long style = ") << styleSymbol << wxT(" );\n\n");
        }

        // str << wxT("\t/// Creation\n");
        str << InstantiateFunctionDeclTemplate(wxT("Creation"));

        str << wxT("\tbool Create");
        if (windowKind == wxT("wxPanel"))
        {
            str << wxT("( wxWindow* parent, wxWindowID id = ") << idSymbol << wxT(",");
            str << wxT(" const wxPoint& pos = ") << positionSymbol << wxT(",");
            str << wxT(" const wxSize& size = ") << sizeSymbol << wxT(",");
            str << wxT(" long style = ") << styleSymbol << wxT(" );\n\n");
        }
        else
        {
            str << wxT("( wxWindow* parent, wxWindowID id = ") << idSymbol << wxT(", const wxString& caption = ") << titleSymbol << wxT(",");
            str << wxT(" const wxPoint& pos = ") << positionSymbol << wxT(",");
            str << wxT(" const wxSize& size = ") << sizeSymbol << wxT(",");
            str << wxT(" long style = ") << styleSymbol << wxT(" );\n\n");
        }
    }
    else
    {
        // str << wxT("/*!\n * ") << className << wxT(" constructors\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" constructors"));

        str << className << wxT("::") << className << wxT("()\n");
        str << wxT("{\n");
        str << wxT("\tInit();\n");
        str << wxT("}\n\n");
        
        str << className << wxT("::") << className;
        if (windowKind == wxT("wxPanel"))
        {
            str << wxT("( wxWindow* parent, wxWindowID id, const wxPoint& pos,");
            str << wxT(" const wxSize& size, long style )\n");
            str << wxT("{\n");
            str << wxT("\tInit();\n");
            str << wxT("\tCreate(parent, id, pos, size, style);\n");
            str << wxT("}\n\n");
        }
        else
        {
            str << wxT("( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos,");
            str << wxT(" const wxSize& size, long style )\n");
            str << wxT("{\n");
            str << wxT("\tInit();\n");
            str << wxT("\tCreate(parent, id, caption, pos, size, style);\n");
            str << wxT("}\n\n");
        }

        // str << wxT("/*!\n * ") << className << wxT(" creator\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" creator"));
        
        str << wxT("bool") << functionTypeWhiteSpace << className << wxT("::Create") ;
        if (windowKind == wxT("wxPanel"))
        {
            str << wxT("( wxWindow* parent, wxWindowID id, const wxPoint& pos,");
            str << wxT(" const wxSize& size, long style )\n");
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
        else
        {
            str << wxT("( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos,");
            str << wxT(" const wxSize& size, long style )\n");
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
    }
    return str;
}

/// Generate e.g. call to Create() in ctor
void wbDialogProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString windowKind = GetWindowKind();
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());
    if (!exStyleList.IsEmpty())
        // str << wxT("\tSetExtraStyle(GetExtraStyle()|") << exStyleList << wxT(");\n");    
        str << wxT("\tSetExtraStyle(") << exStyleList << wxT(");\n");    

    if (genStyle & wbCODE_CPP)
    {
        if (windowKind == wxT("wxPanel"))
            str << wxT("\t") << baseClassName << wxT("::Create( parent, id, pos, size, style );\n\n");
        else
            str << wxT("\t") << baseClassName << wxT("::Create( parent, id, caption, pos, size, style );\n\n");
    }
    else
        str << wxT("\tSetParent(parent);\n");
    str << wxT("\tCreateControls();\n");

    str << GenerateCPPCodeWindowName(wxEmptyString);

//    str << GenerateCPPCodeHelpText(false, true);
//    str << GenerateColourSetting(wxT("this"));

    wxString iconFilename = GetPropertyString(wxT("Icon"));
    if (!iconFilename.IsEmpty())
    {
        str << wxT("\tSetIcon(") << GenerateBitmapAssignment(iconFilename, NULL, false) << wxT(");\n");
    }

    if (HasTopLevelSizer() && (GetPropertyBool(wxT("Fit to content")) ||
        GetPropertyBool(wxT("wxADJUST_MINSIZE"))))
    {
        str << wxT("\tif (GetSizer())\n\t{\n");
        // str << wxT("\t\tGetSizer()->Fit(this);\n");
        str << wxT("\t\tGetSizer()->SetSizeHints(this);\n");
        str << wxT("\t}\n");
    }        
    if (GetPropertyBool(wxT("Centre")))
        str << wxT("\tCentre();\n");

    if (DoesDefaultSizingInterfereWithAui())
    {
        str << wxT("\twxMessageBox(_(\"Please add another panel, or provide an empty OnSize handler,\\nto prevent the default sizing behaviour interfering with wxAUI.\"));\n");
    }

    if (HasNestedSplitters())
    {
        str << wxT("\n");
        GenerateSetSashPositions(str, genStyle);
    }
}

/// Each control returns an array of strings, 1 per ctor, that can be used for both
/// declarations and generating the implementation.
wxArrayString wbDialogProxy::GetCPPConstructors()
{
    wxString str = GetWindowKind();

    if (str == wxT("wxDialog"))
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = %ID%, const wxString& title = %TITLE%, const wxPoint& pos = %POSITION%, const wxSize& size = %SIZE%, long style = %STYLE%):\
%BASECLASS%(parent, id, title, pos, size, style)"));
    }
    else
    {
        return GetCPPConstructor(wxT("%CLASS%(wxWindow* parent, wxWindowID id = %ID%, const wxPoint& pos = %POSITION%, const wxSize& size = %SIZE%, long style = %STYLE%):\
%BASECLASS%(parent, id, pos, size, style)"));
    }
}


/// Generate C++ code for this element.
wxString wbDialogProxy::GenerateCPPCode(int codeStyle)
{
    return wxEmptyString;
}

/// Generate custom #defines such as WINDOWNAME_STYLE
wxString wbDialogProxy::GenerateCustomDefines()
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseName = MakeIdentifier(className);

    wxString idName = GetPropertyString(wxT("Id name"));
    wxString title = GetPropertyString(wxT("Title"));
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(wxEmptyString);
    wxString posStr = MakePosition(wxEmptyString);

    wxString str;
    str << wxT("#define ") << baseName << wxT("_STYLE ") << styleList << wxT("\n");
    str << wxT("#define ") << baseName << wxT("_TITLE ") << GenerateQuotedString(title) << wxT("\n");
    str << wxT("#define ") << baseName << wxT("_IDNAME ") << idName << wxT("\n");
    str << wxT("#define ") << baseName << wxT("_SIZE ") << szStr << wxT("\n");
    str << wxT("#define ") << baseName << wxT("_POSITION ") << posStr << wxT("\n");

    return str;
}

/// Get the C++ base class name
wxString wbDialogProxy::GetCPPBaseClassName()
{
    wxString baseClassName = GetPropertyString(wxT("Base class"));
    if (baseClassName.IsEmpty())
        baseClassName = wxT("wxDialog");
    return baseClassName;
}

/// Make an English description of the control or sizer.
wxString wbDialogProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString title = ExtractLabel(GetPropertyString(wxT("Title")));
    wxString idName = GetPropertyString(wxT("Id name"));
    //    long idValue = GetPropertyLong(wxT("Id value"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
    bool fitToContent = GetPropertyBool(wxT("Fit to content"));
    wxString baseClassName = GetPropertyString(wxT("Base class"));

    wxString str;
    str << wxT("'") << title << wxT("'");
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" is a ") << baseClassName ;
    str << wxT(" with");

    if (width == -1)
        str << wxT(" default width,");
    else
        str << wxT(" width=") << width << wxT(",");
    if (height == -1)
        str << wxT(" default height.");
    else
        str << wxT(" height=") << height << wxT(".");

    if (fitToContent)
        str << wxT(" It will be sized to fit its content initially.");
    else
        str << wxT(" It will not be sized to fit its content initially.");

    if (style & wxRESIZE_BORDER)
    {
        str << _("The window is resizeable by the user.");
    }
    wbConvertTextToHTML(str);

    return str;
}

/// Preview this top-level proxy.
bool wbDialogProxy::Preview(wxWindow* parent, bool prototypeMode)
{
    wbDialogProxy* proxy = new wbStandaloneDialogProxy;

    proxy->SetDocument(GetDocument());
    proxy->CreateBasic(NULL);
    GetDocument()->AddPreviewProxy(proxy);

    // wbSizerProxy* sizerProxy = FindTopLevelSizerProxy();
    wbProxy* topProxy = FindTopLevelProxy();
    wxObjectList::compatibility_iterator node = topProxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        wbProxy* clonedHierarchy = childProxy->DeepClone();
        proxy->AddChild(clonedHierarchy);
        
        node = node->GetNext();
    }
    
    // Copy the top-level properties
    proxy->CopyObject(* topProxy);

    // Now we have a copy of the hierarchy, but with a
    // standalone dialog proxy at the top.

    proxy->CreateElements(false);

    // For some reason we get size events during e.g. scrolled window
    // creation, which we don't normally get, so invalidate sizes now.
    wxInvalidateBestSizes(proxy->GetWindow());

    // Apply tooltips
    wbApplyTooltips(proxy);

    // Now show the modal dialog
    wbTestingDialog* dialog = wxDynamicCast(proxy->GetWindow(), wbTestingDialog);

    if (dialog)
    {
#if wbUSE_SCROLLING_DIALOGS
        // Don't do adaptation if we're using wxAUI
        if (proxy->IsAuiManager())
            dialog->SetLayoutAdaptationLevel(0);
#endif

        // Without this, the dialog can be sized too small because
        // the scrollbars only appear later, by which time the size is fixed.
        wbRecursivelyFitInside(proxy);

        // proxy->Layout();
        bool fitToContent = proxy->GetPropertyBool(_T("Fit to content"));
        if (fitToContent && dialog->GetSizer())
        {
            // dialog->GetSizer()->Fit(dialog);
            dialog->GetSizer()->SetSizeHints(dialog);
        }
        for (wxObjectList::compatibility_iterator node = proxy->GetChildren().GetFirst(); node; node = node->GetNext())
        {
            wbProxy* p = (wbProxy*) node->GetData();
            p->Layout();
        }

        // Sash positions can be incorrectly set during initial sizing
        proxy->SetSashPositions();

#if wbUSE_AUI_SUPPORT
        proxy->RecursiveAuiUpdate();
#endif
        // Scrolled windows with controls need FitInside
        // wbRecursivelyFitInside(proxy);

        wxSize sz = dialog->GetSize();

        // If the dialog is too small, it cannot be closed.
        if (sz.x < 50 || sz.y < 50)
        {
            dialog->SetSize(100, 100);
        }
        dialog->Centre();
        dialog->SetClonedProxy(proxy);
        dialog->SetOriginalProxy(this);

        bool isModal = proxy->GetPropertyBool(wxT("wxDIALOG_MODAL"));
        if (isModal || !prototypeMode)
        {
            dialog->ShowModal();
            dialog->Destroy();
        }
        else
        {
            dialog->Show(true);
        }

        return true;
    }
    return false;
}

void wbDialogProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_INIT_DIALOG,
        wxT("wxEVT_INIT_DIALOG"),
        wxT("EVT_INIT_DIALOG( %FUNCTION% )"),
        wxT("wxInitDialogEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnInitDialog"),
        _("This handler is called after creation to initialise the dialog. The default handler calls TransferDataToWindow."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_CLOSE_WINDOW,
        wxT("wxEVT_CLOSE_WINDOW"),
        wxT("EVT_CLOSE( %FUNCTION% )"),
        wxT("wxCloseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnCloseWindow"),
        _("This handler is called when the user closes the dialog via the window decorations."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_ICONIZE,
        wxT("wxEVT_ICONIZE"),
        wxT("EVT_ICONIZE( %FUNCTION% )"),
        wxT("wxIconizeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnIconize"),
        _("This handler is called when the user minimizes the dialog. Only supported on Windows and GTK+."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_MAXIMIZE,
        wxT("wxEVT_MAXIMIZE"),
        wxT("EVT_MAXIMIZE( %FUNCTION% )"),
        wxT("wxMaximizeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnMaximize"),
        _("This handler is called when the user maximizes or restores the dialog. Only supported on Windows and GTK+."),
        wbEVENT_STYLE_NOT_COMMAND);

    EnumerateBasicEventHandlers(infos);
//    EnumerateUpdateEventHandler(infos);
}

/// Returns all the image filenames referenced by this object.
void wbDialogProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
    wbWindowProxy::EnumerateImageFilenames(filenames, imageType);

    if (imageType & wbIMAGE_ICON)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Icon"));
        wbAddNonDuplicateString(filenames, bitmapFilename);
    }
}

// Check whether there's a single panel + AUI management, which will cause resizing problems
// due to wxTopLevelFrameBase::DoLayout.
bool wbDialogProxy::DoesDefaultSizingInterfereWithAui()
{
    if (IsAuiManager() && GetPertinentProxy() && GetPertinentProxy()->GetDocument())
    {
        int windowCount = 0;
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWindowProxy* childProxy = wxDynamicCast(node->GetData(), wbWindowProxy);
            if (childProxy)
                windowCount ++;
            
            node = node->GetNext();
        }

        wxString functionName, actionName, actionParameter, className;
        if (windowCount == 1 && !wbDocumentHasEvent(GetPertinentProxy()->GetDocument(), wxT("wxEVT_SIZE"), functionName,
                        actionName, actionParameter, className))
        {
            return true;
        }
    }
    return false;
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbDialogProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
    wbWindowProxy::IntegrityCheck(errors);

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorUsePropertySheetDialog))
    {
        /// Finds a control in this dialog with the given class name
        wbProxy* nbProxy = wxGetApp().GetIntegrityChecker().FindElementByBaseClass(this, wxT("wxNotebook"), false /* don't recurse into windows */);
        if (nbProxy)
        {
            // Also check if there are only buttons (or this window) in the rest of the dialog
            wxList windows;
            bool onlyButtonsOrNotebook = true;
            wxGetApp().GetIntegrityChecker().GetWindowsInElement(this, windows, false);
            for (wxObjectList::compatibility_iterator node = windows.GetFirst(); node; node = node->GetNext())
            {
                wbProxy* p = (wbProxy*) node->GetData();
                if (! ((p == nbProxy) || (p->IsKindOf(CLASSINFO(wbButtonProxy)))))
                {
                    onlyButtonsOrNotebook = false;
                    break;
                }
            }

            if (onlyButtonsOrNotebook)
            {
                wbIntegrityErrorInstance inst(wbIntegrityErrorUsePropertySheetDialog, this);
                errors.Add(inst);
            }
        }
    }

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorMissingSizer) && !IsAuiManager() &&
        !IsKindOf(CLASSINFO(wbWizardProxy)) &&
        !IsKindOf(CLASSINFO(wbPropertySheetDialogProxy)))
    {
        int sizerCount = 0;
        size_t i;
        for (i = 0; i < GetChildCount(); i++)
        {
            wbSizerProxy* sizerProxy = wxDynamicCast(GetChild(i), wbSizerProxy);
            if (sizerProxy)
                sizerCount ++;
        }
        if (sizerCount == 0)
        {
            bool addError = true;

            // Check if we're a frame with a single window, which is OK
            wbFrameProxy* f = wxDynamicCast(this, wbFrameProxy);
            if (f)
            {
                int windowCount = 0;
                wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
                while (node)
                {
                    wbWindowProxy* child = wxDynamicCast(node->GetData(), wbWindowProxy);
                    if (child && (!child->IsKindOf(CLASSINFO(wbMenuBarProxy)) &&
                                  !child->IsKindOf(CLASSINFO(wbStatusBarProxy)) &&
                                  !child->IsKindOf(CLASSINFO(wbToolBarProxy))))
                    {
                        windowCount ++;
                    }
                    node = node->GetNext();
                }
                if (windowCount == 1)
                    addError = false;
            }

            if (addError)
            {
                wbIntegrityErrorInstance inst(wbIntegrityErrorMissingSizer, this);
                errors.Add(inst);
            }
        }
    }

    if (DoesDefaultSizingInterfereWithAui())
    {
        wbIntegrityErrorInstance inst(wbIntegrityErrorAuiLayoutInterference, this);
        
        errors.Add(inst);
    }
}
#endif

IMPLEMENT_DYNAMIC_CLASS(wbStandaloneDialogProxy, wbDialogProxy)

/// Creates the window.
bool wbStandaloneDialogProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
    long extraStyle = GetProperties().CombineStyles(wxT("window-style-ex"), GetTargetVersion());
    style |= wxSYSTEM_MENU; // or we won't be able to close the dialog

    if (style & wxNO_BORDER)
        style -= wxNO_BORDER;

    wxString label = ExtractLabel(GetPropertyString(wxT("Title")));
    // bool fitToContent = GetPropertyBool(wxT("Fit to content"));
    wxSize sz = GetSize();
    wxPoint pt = GetPosition();

    wbTestingDialog* dialog = new wbTestingDialog(wxTheApp->GetTopWindow(), -1, label, pt, sz,
        style | wxDEFAULT_DIALOG_STYLE, extraStyle);
    dialog->SetClientSize(sz);
    m_window = dialog;

    ApplyProperties(false);

    return true;
}

/// Destroys the window
bool wbStandaloneDialogProxy::DestroyElement()
{
    wbWindowProxy::DestroyElement();

    return true;
}

/// Called when the user has changed a property.
wbApplyValue wbStandaloneDialogProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
//    return wbWindowProxy::ApplyProperty(prop, oldValue, false);
    return wbDialogProxy::ApplyProperty(prop, oldValue, false);
}


IMPLEMENT_DYNAMIC_CLASS(wbPanelProxy, wbWindowProxy)

/// Creates the window.
bool wbPanelProxy::CreateElement(bool inEditor)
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

/// TESTING
#if 0
        if (!inEditor)
            m_window = new wxPanel(parent, -1, pt, sz, style);
        else
        {
            m_window = new wbDialogPanel(parent, -1, pt, sz, style);
            ((wbDialogPanel*)m_window)->SetProxy(this);
        }
#else
#if wbUSE_NONSCROLLING_PANEL
        m_window = new wbNonscrollingDialogPanel(parent, -1, pt, sz, style);
        ((wbNonscrollingDialogPanel*)m_window)->SetProxy(this);
#else
        m_window = new wbDialogPanel(parent, -1, pt, sz, style);
        ((wbDialogPanel*)m_window)->SetProxy(this);
#endif
#endif

        m_window->SetExtraStyle(/* m_window->GetExtraStyle() | */ exStyle);

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        // TESTING August 2009
        //CreateElements(inEditor);

		/// TESTING: don't apply all properties.
		wxArrayString exceptions;
#if 0
		if (!inEditor)
		{
			exceptions.Add(wxT("Width"));
			exceptions.Add(wxT("Height"));
			exceptions.Add(wxT("X"));
			exceptions.Add(wxT("Y"));
		}
#endif
        ApplyProperties(false, exceptions);
        // TESTING August 2009
        CreateElements(inEditor);
    }
    return (m_window != NULL);
}

/// Destroys the window
bool wbPanelProxy::DestroyElement()
{
    wbWindowProxy::DestroyElement();

    return true;
}

/// Adds properties
void wbPanelProxy::AddProperties(wbProxy* parent)
{
#if wbUSE_CONTROLDERIVATION
    AddEssentialWindowProperties(wxT("ID_PANEL"), -1, wxT("wxPanel"));
#else
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_PANEL"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier value."),
        wxVariant((long) -1, wxT("Id value"))));
        
    GetProperties().AddProperty(
        new wbProperty(
        _("The panel class name. If you enter a name other than wxPanel, a new class will be generated."),
        wxVariant(wxT("wxPanel"), wxT("Class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The base class of the window - enter wxPanel or a custom class name, defined separately."),
        wxVariant(wxT("wxPanel"), wxT("Base class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theControl. Leave blank if you don't need a member variable for this control."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check this property if you do not want DialogBlocks to generate the declaration and implementation for this class."),
        wxVariant((bool) false, wxT("External implementation"))));

    AddSeparateFileProperties();
#endif

    AddHelpProperties();
    AddVisualProperties();
    AddDataExchangeManagerProperties();
    AddTextureProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));

        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxHSCROLL|wxVSCROLL|wxALWAYS_SHOW_SB|wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN|
            wxTAB_TRAVERSAL, wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);    

        GetProperties().SetProperty(wxT("wxWS_EX_VALIDATE_RECURSIVELY"), true);
    }
    
    {
        stPropertyCategory category(wxTRANSLATE("Sizer"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("If true, the panel will fit to its contents, otherwise it will use the specified panel size."),
            wxVariant((bool) true, wxT("Fit to content")),
            wxT(""), // editor
            wxT(""), // group name
            wxT(""), // exclusivity group name
            0));
    }

    AddSizerItemProperties(parent);
    
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

#if wbUSE_AUI_SUPPORT
    AddAuiManagerProperties();
#endif

    // Note that a nested panel needs to have a minimum
    // size or it will be invisible. This is because unlike
    // controls, it has no default size.
#if !wxCHECK_VERSION(2,5,3)
    GetProperties().SetProperty(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent));
    GetProperties().SetProperty(wxT("Height"), (long) ConvertUnitY(80, wbTO_DIALOG, parent));
#endif
    GetProperties().SetProperty(wxT("wxSUNKEN_BORDER"), (bool) true);
    GetProperties().SetProperty(wxT("wxTAB_TRAVERSAL"), (bool) true);
    if (HasProperty(wxT("wxHSCROLL")))
        GetProperties().SetProperty(wxT("wxHSCROLL"), (bool) false);
    if (HasProperty(wxT("wxVSCROLL")))
        GetProperties().SetProperty(wxT("wxVSCROLL"), (bool) false);

}

/// Called when the user has changed a property.
wbApplyValue wbPanelProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());
    if (name == _T("Class") || name == _T("Base class"))
    {
        return wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
    }
    else if (name == wxT("Background colour") || name == wxT("Foreground colour"))
    {
        // Need to recreate it in order to have children
        // take on the correct background colour.
        if (recreate && IsVisibleForPlatform())
        {
            GetPertinentProxy()->RecreateElementHierarchy();
            return wbOK;
        }
        else
            return wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
    }
    else
        return wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
}

/// Generate C++ code for this element.
wxString wbPanelProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString className = GetPropertyString(wxT("Class"));

    /* No, always use the class name provided.
    if (!IsIndependent())
    {
        className = GetPropertyString(wxT("Base class name"));
    }
    */
    if (className.IsEmpty())
        className = wxT("wxPanel");

    wxString parentVariable = FindSuitableAncestorWindowVariable();

    // If a child of a wxPropertySheetDialog, must add to book control, not
    // parent
    wbPropertySheetDialogProxy* propSheetDialog = wxDynamicCast(GetParent(), wbPropertySheetDialogProxy);
    if (propSheetDialog)
        parentVariable = wxT("GetBookCtrl()");

    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);

    if (IsKindOf(CLASSINFO(wbScrolledWindowProxy)))
    {
        // Not sure why this isn't the same for a panel, but if you specify the size
        // immediately and then add a sizer and children, the children won't be laid out
        // until the user resizes the window. So don't set the correct size immediately.
        // (However on 2.6.x, with fit to content on we must still pass wxDefaultSize.)

        wxString targetVersion = GetTargetVersion();
        if (wbVersionGt(wxT("2.8.0"), targetVersion))
        {
            if (GetPropertyBool(wxT("Fit to content")))
            {
                long ppuX = GetPropertyLong(wxT("PPU X"));
                long ppuY = GetPropertyLong(wxT("PPU Y"));
                if (ppuX == 0 && ppuY > 0)
                {
                    szStr = MakeSize(parentVariable, true, false);
                }
                else if (ppuY == 0 && ppuX > 0)
                {
                    szStr = MakeSize(parentVariable, false, true);
                }
                else if (ppuY == 0 && ppuX == 0)
                    szStr = wxT("wxDefaultSize");
            }
        }
        else
        {
            bool fitToContent = GetPropertyBool(wxT("Fit to content"));
            
            if (GetChildren().GetCount() > 0 && !fitToContent)
            {
                szStr = wxT("wxDefaultSize");
            }
        }
    }

    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    if (!exStyleList.IsEmpty())
        str << wxT("\t") << thisVariable << wxT("->SetExtraStyle(") /* << thisVariable << wxT("->GetExtraStyle()|") */ << exStyleList << wxT(");\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);

    str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Generate a constructor for this element
wxString wbPanelProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
{
#if 1
    return wbWindowProxy::GenerateCPPConstructor(isDeclaration, genStyle);
#else
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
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

    wxString str;
    if (isDeclaration)
    {
        // str << wxT("\t/// Constructors\n");
        str << InstantiateFunctionDeclTemplate(wxT("Constructors"));

        // 2-step constructor
        str << wxT("\t") << className << wxT("();\n");

        // 1-step constructor
        str << wxT("\t") << className;
        str << wxT("( wxWindow* parent, wxWindowID id = ") << idSymbol << wxT(",");
        str << wxT(" const wxPoint& pos = ") << positionSymbol << wxT(",");
        str << wxT(" const wxSize& size = ") << sizeSymbol << wxT(",");
        str << wxT(" long style = ") << styleSymbol << wxT(" );\n\n");

        // str << wxT("\t/// Creation\n");
        str << InstantiateFunctionDeclTemplate(wxT("Creation"));

        str << wxT("\tbool Create");
        str << wxT("( wxWindow* parent, wxWindowID id = ") << idSymbol << wxT(",");
        str << wxT(" const wxPoint& pos = ") << positionSymbol << wxT(",");
        str << wxT(" const wxSize& size = ") << sizeSymbol << wxT(",");
        str << wxT(" long style = ") << styleSymbol << wxT(" );\n\n");
    }
    else
    {
        // str << wxT("/*!\n * ") << className << wxT(" constructors\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" constructors"));
        
        str << className << wxT("::") << className << wxT("()\n");
        str << wxT("{\n");
        str << wxT("\tInit();\n");
        str << wxT("}\n\n");
        
        str << className << wxT("::") << className;
        str << wxT("( wxWindow* parent, wxWindowID id, const wxPoint& pos,");
        str << wxT(" const wxSize& size, long style )\n");
        str << wxT("{\n");
        str << wxT("\tInit();\n");
        str << wxT("\tCreate(parent, id, pos, size, style);\n");
        str << wxT("}\n\n");

        // str << wxT("/*!\n * ") << className << wxT(" creator\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" creator"));
        
        str << wxT("bool") << functionTypeWhiteSpace << className << wxT("::Create") ;
        str << wxT("( wxWindow* parent, wxWindowID id, const wxPoint& pos,");
        str << wxT(" const wxSize& size, long style )\n");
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
#endif
}

/// Generate e.g. call to Create() in ctor
void wbPanelProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
#if 1
    wbWindowProxy::GenerateCreationDetails(str, genStyle);
#else
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());

    if (!exStyleList.IsEmpty())
        str << wxT("\tSetExtraStyle(") << exStyleList << wxT(");\n");
    
    if (genStyle & wbCODE_CPP)
        str << wxT("\t") << baseClassName << wxT("::Create( parent, id, pos, size, style );\n\n");
    else
        str << wxT("\tSetParent(parent);\n");
    str << wxT("\tCreateControls();\n");

    str << GenerateCPPCodeWindowName(wxEmptyString);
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
#endif
}

/// Generate custom #defines such as WINDOWNAME_STYLE
wxString wbPanelProxy::GenerateCustomDefines()
{
#if 1
    return wbWindowProxy::GenerateCustomDefines();
#else
    if (!IsIndependent())
        return wxEmptyString;

    wxString className = GetPropertyString(wxT("Class"));
    wxString baseName = MakeIdentifier(className);

    wxString idName = GetPropertyString(wxT("Id name"));
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(wxEmptyString);
    wxString posStr = MakePosition(wxEmptyString);

    wxString str;
    str << wxT("#define ") << baseName << wxT("_STYLE ") << styleList << wxT("\n");
    str << wxT("#define ") << baseName << wxT("_IDNAME ") << idName << wxT("\n");
    str << wxT("#define ") << baseName << wxT("_SIZE ") << szStr << wxT("\n");
    str << wxT("#define ") << baseName << wxT("_POSITION ") << posStr << wxT("\n");

    return str;
#endif
}

/// Make an English description of the control or sizer.
wxString wbPanelProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    // long idValue = GetPropertyLong(wxT("Id value"));
    // long style = GetProperties().CombineStyles(wxT("window-style"));
    // bool fitToContent = GetPropertyBool(wxT("Fit to content"));
    wxString baseClassName = GetPropertyString(wxT("Base class"));

    wxString str;
    str << wxT("This panel") ;
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" is a kind of ") << baseClassName ;
    str << wxT(" and has");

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

/// Returns all the image filenames referenced by this object.
void wbPanelProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
    wbWindowProxy::EnumerateImageFilenames(filenames, imageType);

#if wbUSE_WINDOW_TEXTURES
    if (imageType & wbIMAGE_BITMAP)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Texture"));
        if (!bitmapFilename.IsEmpty())
            wbAddNonDuplicateString(filenames, bitmapFilename);
    }
#endif
}


void wbPanelProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    if (GetClassInfo() == CLASSINFO(wbPanelProxy))
    {
        infos->AddInfo(
            wxEVT_INIT_DIALOG,
            wxT("wxEVT_INIT_DIALOG"),
            wxT("EVT_INIT_DIALOG( %FUNCTION% )"),
            wxT("wxInitDialogEvent"),
            wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
            wxT("OnInitDialog"),
            _("This handler is called when the application calls wxPanel::InitDialog(). The default handler calls TransferDataToWindow."),
            wbEVENT_STYLE_NOT_COMMAND);
    }

    EnumerateBasicEventHandlers(infos);

    EnumerateUpdateEventHandler(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbScrolledWindowProxy, wbPanelProxy)

/// Creates the element.
bool wbScrolledWindowProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();

        long ppuX = GetPropertyLong(wxT("PPU X"));
        long ppuY = GetPropertyLong(wxT("PPU Y"));
        long unitsX = GetPropertyLong(wxT("Units X"));
        long unitsY = GetPropertyLong(wxT("Units Y"));

#if !wxCHECK_VERSION(2,8,0)
        if (HasTopLevelSizer() && GetPropertyBool(wxT("Fit to content")))
        {
            if (ppuX == 0)
                sz.x = -1;
            if (ppuY == 0)
                sz.y = -1;
        }
#endif

        /// TODO: when we use wbDialogPanel, doesn't properly size
        /// scrolled window contents. So need to do FitInside.
#if wbUSE_SCROLLEDWINDOW_FOR_PANEL
        m_window = new wbDialogPanel(parent, -1, pt, sz, style);
        ((wbDialogPanel*) m_window)->SetProxy(this);
#else
        m_window = new wxScrolledWindow(parent, -1, pt, sz, style);
#endif

        m_window->SetName(wxT("wxScrolledWindow"));

        // This is necessary if we're not fitting to content, otherwise
        // the window will try its damnedest to fit around its contents.
        // PROBLEM: if we don't set the min size here, then the scrolled
        // window doesn't ever get smaller when shrinking the dialog in preview.
        // So look again at why we shouldn't always call it.
#if wxCHECK_VERSION(2,8,0)
        if (!GetPropertyBool(wxT("Fit to content")))
#endif
        {
#if wxCHECK_VERSION(2,8,0)
            if (!HasTopLevelSizer())
#endif
                m_window->SetMinSize(sz);
        }

        HideIfNecessary(inEditor, m_window);

        ((wxScrolledWindow*)m_window)->SetScrollbars(ppuX, ppuY, unitsX, unitsY);

        AddToParentSizer();
        PushMouseHandler(inEditor);

		/// TESTING: don't apply all properties.
		wxArrayString exceptions;

		if (!inEditor)
		{
			exceptions.Add(wxT("Width"));
			exceptions.Add(wxT("Height"));
			exceptions.Add(wxT("X"));
			exceptions.Add(wxT("Y"));
		}

#if 0
        exceptions.Add(wxT("PPU X"));
        exceptions.Add(wxT("PPU Y"));
        exceptions.Add(wxT("Units X"));
        exceptions.Add(wxT("Units Y"));
        exceptions.Add(wxT("Help text"));
        exceptions.Add(wxT("Tooltip text")),
        exceptions.Add(wxT("Background colour"));
        exceptions.Add(wxT("Foreground colour"));
        exceptions.Add(wxT("Font"));
        exceptions.Add(wxT("Hidden"));
        exceptions.Add(wxT("Enabled"));
        exceptions.Add(wxT("Platform"));
        exceptions.Add(wxT("wxNO_BORDER"));
        exceptions.Add(wxT("wxSIMPLE_BORDER"));
        exceptions.Add(wxT("wxDOUBLE_BORDER"));
        exceptions.Add(wxT("wxSUNKEN_BORDER"));
        exceptions.Add(wxT("wxRAISED_BORDER"));
        exceptions.Add(wxT("wxSTATIC_BORDER"));
        exceptions.Add(wxT("wxWANTS_CHARS"));
        exceptions.Add(wxT("wxNO_FULL_REPAINT_ON_RESIZE"));
        exceptions.Add(wxT("wxFULL_REPAINT_ON_RESIZE"));
        exceptions.Add(wxT("wxCLIP_CHILDREN"));
        exceptions.Add(wxT("wxHSCROLL"));
        exceptions.Add(wxT("wxVSCROLL"));
        exceptions.Add(wxT("wxTAB_TRAVERSAL"));
        exceptions.Add(wxT("wxWS_EX_VALIDATE_RECURSIVELY"));
        exceptions.Add(wxT("wxWS_EX_BLOCK_EVENTS"));
        exceptions.Add(wxT("wxWS_EX_TRANSIENT"));
        exceptions.Add(wxT("Custom styles"));
        exceptions.Add(wxT("AlignH"));
        exceptions.Add(wxT("AlignV"));
        exceptions.Add(wxT("Stretch factor"));
        exceptions.Add(wxT("Border"));
        exceptions.Add(wxT("wxLEFT"));
        exceptions.Add(wxT("wxRIGHT"));
        exceptions.Add(wxT("wxTOP"));
        exceptions.Add(wxT("wxBOTTOM"));
        exceptions.Add(wxT("wxSHAPED"));
        exceptions.Add(wxT("wxADJUST_MINSIZE"));
        exceptions.Add(wxT("wxFIXED_MINSIZE"));
#endif

        ApplyProperties(false, exceptions);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbScrolledWindowProxy::AddProperties(wbProxy* parent)
{
#if wbUSE_CONTROLDERIVATION
    AddEssentialWindowProperties(wxT("ID_SCROLLEDWINDOW"), -1, wxT("wxScrolledWindow"));
#else
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_SCROLLEDWINDOW"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window class name. If you enter a name other than wxScrolledWindow, a new class will be generated."),
        wxVariant(wxT("wxScrolledWindow"), wxT("Class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The base class of the window - enter wxScrolledWindow or a custom class name, defined separately."),
        wxVariant(wxT("wxScrolledWindow"), wxT("Base class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theControl. Leave blank if you don't need a member variable for this control."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check this property if you do not want DialogBlocks to generate the declaration and implementation for this class."),
        wxVariant((bool) false, wxT("External implementation"))));

    AddSeparateFileProperties();
#endif

#if !wbUSE_EVENT_EDITOR
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate an event handler for this window."),
        wxVariant((bool) false, wxT("Event handler"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate a UI update event handler for this window."),
        wxVariant((bool) false, wxT("Update event handler"))));
#endif

    GetProperties().AddProperty(
        new wbProperty(
        _("Pixels per scroll unit in the x direction. Needs to be a positive value for automatic sizer/scrollbar management to work in this direction."),
        wxVariant((long) 1, wxT("PPU X"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Pixels per scroll unit in the y direction. Needs to be a positive value for automatic sizer/scrollbar management to work in this direction."),
        wxVariant((long) 1, wxT("PPU Y"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Number of scroll units in the x direction. Leave as zero for automatic scrolling behaviour when the window contains controls."),
        wxVariant((long) 0, wxT("Units X"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Number of scroll units in the y direction. Leave as zero for automatic scrolling behaviour when the window contains controls."),
        wxVariant((long) 0, wxT("Units Y"))));

    AddHelpProperties();
    AddVisualProperties();
    AddDataExchangeManagerProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Sizer"));

        GetProperties().AddProperty(
            new wbProperty(
            _("If true, and the window has a sizer, it will fit to its contents, otherwise it will use the specified size."),
            wxVariant((bool) true, wxT("Fit to content")),
            wxT(""), // editor
            wxT(""), // group name
            wxT(""), // exclusivity group name
            0));
    }

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN|
            wxHSCROLL|wxVSCROLL|wxALWAYS_SHOW_SB|wxTAB_TRAVERSAL, wxWS_EX_VALIDATE_RECURSIVELY);
    }
    
    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

#if wbUSE_AUI_SUPPORT
    AddAuiManagerProperties();
#endif

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG, parent), false);

    SetPropertyBool(wxT("wxSUNKEN_BORDER"), (bool) true, false);
    SetPropertyBool(wxT("External implementation"), (bool) true, false);
}


/// Called when the user has changed a property.
wbApplyValue wbScrolledWindowProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPanelProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxScrolledWindow* scrolledWindow = (wxScrolledWindow*) m_window;

    wxString name(prop->GetName());

    if (prop->GetName() == wxT("PPU X"))
    {
        long ppuX = prop->GetVariant().GetLong();
        long ppuY = GetPropertyLong(wxT("PPU Y"));
        long unitsX = GetPropertyLong(wxT("Units X"));
        long unitsY = GetPropertyLong(wxT("Units Y"));
        if (scrolledWindow && recreate)
            scrolledWindow->SetScrollbars(ppuX, ppuY, unitsX, unitsY);
        return wbOK;
    }
    else if (prop->GetName() == wxT("PPU Y"))
    {
        long ppuX = GetPropertyLong(wxT("PPU X"));
        long ppuY = prop->GetVariant().GetLong();
        long unitsX = GetPropertyLong(wxT("Units X"));
        long unitsY = GetPropertyLong(wxT("Units Y"));
        if (scrolledWindow && recreate)
            scrolledWindow->SetScrollbars(ppuX, ppuY, unitsX, unitsY);
        return wbOK;
    }
    else if (prop->GetName() == wxT("Units X"))
    {
        long ppuX = GetPropertyLong(wxT("PPU X"));
        long ppuY = GetPropertyLong(wxT("PPU Y"));;
        long unitsX = prop->GetVariant().GetLong();
        long unitsY = GetPropertyLong(wxT("Units Y"));
        if (scrolledWindow && recreate)
            scrolledWindow->SetScrollbars(ppuX, ppuY, unitsX, unitsY);
        return wbOK;
    }
    else if (prop->GetName() == wxT("Units Y"))
    {
        long ppuX = GetPropertyLong(wxT("PPU X"));
        long ppuY = GetPropertyLong(wxT("PPU Y"));
        long unitsX = GetPropertyLong(wxT("Units X"));
        long unitsY = prop->GetVariant().GetLong();
        if (scrolledWindow && recreate)
            scrolledWindow->SetScrollbars(ppuX, ppuY, unitsX, unitsY);
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbScrolledWindowProxy::GenerateCPPCode(int codeStyle)
{
    wxString str = wbPanelProxy::GenerateCPPCode(codeStyle);

    if (IsIndependent())
        return str;
    
    long ppuX = GetPropertyLong(wxT("PPU X"));
    long ppuY = GetPropertyLong(wxT("PPU Y"));
    long unitsX = GetPropertyLong(wxT("Units X"));
    long unitsY = GetPropertyLong(wxT("Units Y"));

    bool fitToContent = GetPropertyBool(wxT("Fit to content"));

    wxString thisVariable = GetIdentifierOrMember();

    if (!(ppuX == 0 && ppuY == 0 && unitsX == 0 && unitsY == 0))
    {
        str << wxT("\t") << thisVariable << wxT("->SetScrollbars(") << ppuX << wxT(", ") << ppuY << wxT(", ");
        str << unitsX << wxT(", ") << unitsY << wxT(");\n");
    }

    // Generate code for children now

    bool doneFitInside = false;
    for (wxObjectList::compatibility_iterator node = GetChildren().GetFirst(); node ; node = node->GetNext())
    {
        wbProxy* child = wxDynamicCast(node->GetData(), wbProxy);
        str << child->GenerateCPPCodeRecursively(codeStyle);

        wbSizerProxy* sizerProxy = wxDynamicCast(node->GetData(), wbSizerProxy);
        if (sizerProxy && !doneFitInside && fitToContent)
        {
            str << wxT("\t") << thisVariable << wxT("->FitInside();\n");
            doneFitInside = true;
        }
    }

    // This is required to cause the non-fit-to-content sizing to work, after content has been added.
    // Otherwise, the children aren't laid out properly initially.
    if (!fitToContent && GetChildren().GetCount() > 0)
    {
        wxString parentVariable = FindSuitableAncestorWindowVariable();
        wxString sizeStr = MakeSize(parentVariable);
        str << wxT("\t") << thisVariable << wxT("->SetMinSize(") << sizeStr << wxT(");\n");
    }
    return str;
}

/// Generate the contents of CreateControls()
wxString wbScrolledWindowProxy::GenerateCPPCreateControls(int codeStyle)
{
    wxString str;
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    str << dialogModule->GenerateIntrusiveCodeComment(wbDIALOGBLOCKS_COMMENT_CODE);

    wxString className = GetPropertyString(wxT("Class"));
    wxString windowKind = GetWindowKind();
    wxString idName = GetPropertyString(_T("Id name"));
    wxString thisVariable = wxT("this"); // GetIdentifierOrMember();
    bool fitToContent = GetPropertyBool(wxT("Fit to content"));

    if (codeStyle & wbCODE_XRC)
    {
        return wbPanelProxy::GenerateCPPCreateControls(codeStyle);
    }
    else
    {
        str << wxT("\t") << className << wxT("* ") << GetIdentifier() << wxT(" = this;\n\n");
        
        str << GenerateCPPCodeHelpText(false, true);
        str << GenerateColourSetting(wxT("this"));
        str << GenerateHiding(thisVariable);
        
        long ppuX = GetPropertyLong(wxT("PPU X"));
        long ppuY = GetPropertyLong(wxT("PPU Y"));
        long unitsX = GetPropertyLong(wxT("Units X"));
        long unitsY = GetPropertyLong(wxT("Units Y"));
        
        if (!(ppuX == 0 && ppuY == 0 && unitsX == 0 && unitsY == 0))
        {
            str << wxT("\t") << thisVariable << wxT("->SetScrollbars(") << ppuX << wxT(", ") << ppuY << wxT(", ");
            str << unitsX << wxT(", ") << unitsY << wxT(");\n");
        }
        
        // Generate code for children now
        
        bool doneFitInside = false;
        for (wxObjectList::compatibility_iterator node = GetChildren().GetFirst(); node ; node = node->GetNext())
        {
            wbProxy* child = wxDynamicCast(node->GetData(), wbProxy);
            str << child->GenerateCPPCodeRecursively(codeStyle);
            
            wbSizerProxy* sizerProxy = wxDynamicCast(node->GetData(), wbSizerProxy);
            if (sizerProxy && !doneFitInside && fitToContent)
            {
                str << wxT("\t") << thisVariable << wxT("->FitInside();\n");
                doneFitInside = true;
            }
        }

        // This is required to cause the non-fit-to-content sizing to work, after content has been added.
        // Otherwise, the children aren't laid out properly initially.
        if (!fitToContent && GetChildren().GetCount() > 0)
        {
            wxString parentVariable = FindSuitableAncestorWindowVariable();
            wxString sizeStr = MakeSize(parentVariable);
            str << wxT("\t") << thisVariable << wxT("->SetMinSize(") << sizeStr << wxT(");\n");
        }
    }
    
    return str;
}

/// Make an English description of the control or sizer.
wxString wbScrolledWindowProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    long ppuX = GetPropertyLong(wxT("PPU X"));
    long ppuY = GetPropertyLong(wxT("PPU Y"));
    long unitsX = GetPropertyLong(wxT("Units X"));
    long unitsY = GetPropertyLong(wxT("Units Y"));

    wxString str;

    str << wxT("This wxScrolledWindow");
    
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

    str << wxT(" Pixels per unit are (") << ppuX << wxT(", ") << ppuY << wxT("); number of scroll units are (") << unitsX << wxT(", ") << unitsY << wxT(").");
    str << unitsX << wxT(", ") << unitsY << wxT(");\n");

    wbConvertTextToHTML(str);
    return str;
}

void wbScrolledWindowProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_SCROLLWIN_TOP,
        wxT("wxEVT_SCROLLWIN_TOP"),
        wxT("EVT_SCROLLWIN_TOP( %FUNCTION% )"),
        wxT("wxScrollWinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnScrollTop"),
        _("This handler is called when the user scrolls to the top of the window."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_SCROLLWIN_BOTTOM,
        wxT("wxEVT_SCROLLWIN_BOTTOM"),
        wxT("EVT_SCROLLWIN_BOTTOM( %FUNCTION% )"),
        wxT("wxScrollWinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnScrollBottom"),
        _("This handler is called when the user scrolls to the bottom of the window."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_SCROLLWIN_LINEUP,
        wxT("wxEVT_SCROLLWIN_LINEUP"),
        wxT("EVT_SCROLLWIN_LINEUP( %FUNCTION% )"),
        wxT("wxScrollWinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnScrollLineUp"),
        _("This handler is called when the user scrolls up a line."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_SCROLLWIN_LINEDOWN,
        wxT("wxEVT_SCROLLWIN_LINEDOWN"),
        wxT("EVT_SCROLLWIN_LINEDOWN( %FUNCTION% )"),
        wxT("wxScrollWinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnScrollLineDown"),
        _("This handler is called when the user scrolls down a line."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_SCROLLWIN_PAGEUP,
        wxT("wxEVT_SCROLLWIN_PAGEUP"),
        wxT("EVT_SCROLLWIN_PAGEUP( %FUNCTION% )"),
        wxT("wxScrollWinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnScrollPageUp"),
        _("This handler is called when the user scrolls up a page."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_SCROLLWIN_PAGEDOWN,
        wxT("wxEVT_SCROLLWIN_PAGEDOWN"),
        wxT("EVT_SCROLLWIN_PAGEDOWN( %FUNCTION% )"),
        wxT("wxScrollWinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnScrollPageDown"),
        _("This handler is called when the user scrolls down a page."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_SCROLLWIN_THUMBTRACK,
        wxT("wxEVT_SCROLLWIN_THUMBTRACK"),
        wxT("EVT_SCROLLWIN_THUMBTRACK( %FUNCTION% )"),
        wxT("wxScrollWinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnScrollThumbtrack"),
        _("This handler is called as the user drags the thumbtrack."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_SCROLLWIN_THUMBRELEASE,
        wxT("wxEVT_SCROLLWIN_THUMBRELEASE"),
        wxT("EVT_SCROLLWIN_THUMBRELEASE( %FUNCTION% )"),
        wxT("wxScrollWinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnScrollThumbRelease"),
        _("This handler is called when the user releases the thumbtrack."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        0,
        wxT("All scroll events"),
        wxT("EVT_SCROLLWIN( %FUNCTION% )"),
        wxT("wxScrollWinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnScroll"),
        _("This handler is called for any scroll event."),
        wbEVENT_STYLE_NOT_COMMAND,
        wxT("wxEVT_SCROLLWIN_TOP|wxEVT_SCROLLWIN_BOTTOM|wxEVT_SCROLLWIN_LINEUP|wxEVT_SCROLLWIN_LINEDOWN|wxEVT_SCROLLWIN_PAGEUP|wxEVT_SCROLLWIN_PAGEDOWN|wxEVT_SCROLLWIN_THUMBTRACK|wxEVT_SCROLLWIN_THUMBRELEASE"));

    wbPanelProxy::EnumerateEventHandlers(infos);
}


IMPLEMENT_DYNAMIC_CLASS(wbSplitterWindowProxy, wbPanelProxy)

/// Creates the element.
bool wbSplitterWindowProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxSplitterWindow* splitter = new wxSplitterWindow(parent, -1, pt, sz, style);
#ifdef __WXMSW__
        splitter->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_3DFACE));
#if !wxCHECK_VERSION(2,9,0)
        splitter->SetBackgroundStyle(wxBG_STYLE_COLOUR);
#endif
#endif

        m_window = splitter;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        Reinitialise(inEditor);

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Reinitialise the splitter children
void wbSplitterWindowProxy::Reinitialise(bool inEditor)
{
    wxSplitterWindow* splitter = wxDynamicCast(m_window, wxSplitterWindow);
    if (splitter)
    {
        long sashPos = ConvertUnitX(GetPropertyLong(wxT("Sash position")));
        wxString orient = GetPropertyString(wxT("Orientation"));
        if (orient.IsEmpty())
            orient = wxT("Vertical");

        // Create child elements if we have any
        wbWindowProxy* child1 = NULL;
        wbWindowProxy* child2 = NULL;
        wxWindow* childWindow1 = NULL;
        wxWindow* childWindow2 = NULL;
        if (GetChildren().GetCount() > 0)
            child1 = wxDynamicCast(GetChildren().Item(0)->GetData(), wbWindowProxy);
        if (GetChildren().GetCount() > 1)
            child2 = wxDynamicCast(GetChildren().Item(1)->GetData(), wbWindowProxy);

        if (child1)
        {
            child1->CreateElements(inEditor);
            childWindow1 = child1->GetWindow();
        }

        if (child2)
        {
            child2->CreateElements(inEditor);
            childWindow2 = child2->GetWindow();
        }

        bool needResize = false;
        if (childWindow1 && !childWindow2)
        {
            splitter->Initialize(childWindow1);
            needResize = true;
        }
        else if (childWindow1 && childWindow2)
        {
            if (splitter->IsSplit())
            {
                splitter->Initialize(childWindow1);
            }

            if (orient == wxT("Horizontal"))
                splitter->SplitHorizontally(childWindow1, childWindow2, sashPos);
            else
                splitter->SplitVertically(childWindow1, childWindow2, sashPos);
            needResize = true;
        }
        else
        {
            splitter->Initialize(NULL);
        }

        if (needResize)
        {
            wxSize sz = splitter->GetSize();
            wxSizeEvent event(sz, splitter->GetId());
            splitter->GetEventHandler()->ProcessEvent(event);

            // Further attempt to make layout work
            if (childWindow1 && childWindow1->GetSizer())
                childWindow1->Layout();
            if (childWindow2 && childWindow2->GetSizer())
                childWindow2->Layout();
        }
    }
}

/// Creates the element.
void wbSplitterWindowProxy::DoLayout()
{
    if (m_window)
    {
        ((wxSplitterWindow*)m_window)->UpdateSize();
    }
}

/// Allows a proxy class to take action after
/// addition of a child
void wbSplitterWindowProxy::OnAddChild(wbProxy* WXUNUSED(proxy))
{
    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
}

/// Allows a proxy class to take action after
/// removal of a child
void wbSplitterWindowProxy::OnRemoveChild(wbProxy* WXUNUSED(proxy), int WXUNUSED(flags))
{
    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
}

/// Allows a proxy class to take action after
/// recreation of a child
void wbSplitterWindowProxy::OnRecreateChild(wbProxy* WXUNUSED(proxy))
{
    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
}

/// Adds properties.
void wbSplitterWindowProxy::AddProperties(wbProxy* parent)
{
#if wbUSE_CONTROLDERIVATION
    AddEssentialWindowProperties(wxT("ID_SPLITTERWINDOW"), -1, wxT("wxSplitterWindow"));
#else
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_SPLITTERWINDOW"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window class name. If you enter a name other than wxSplitterWindow, a new class will be generated."),
        wxVariant(wxT("wxSplitterWindow"), wxT("Class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The base class of the window - enter wxSplitterWindow or a custom class name, defined separately."),
        wxVariant(wxT("wxSplitterWindow"), wxT("Base class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theControl. Leave blank if you don't need a member variable for this control."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check this property if you do not want DialogBlocks to generate the declaration and implementation for this class."),
        wxVariant((bool) false, wxT("External implementation"))));

    AddSeparateFileProperties();
#endif

#if !wbUSE_EVENT_EDITOR
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate an event handler for this window."),
        wxVariant((bool) false, wxT("Event handler"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate a UI update event handler for this window."),
        wxVariant((bool) false, wxT("Update event handler"))));
#endif

    wbProperty* prop = new wbProperty(
        _("Specifies splitter orientation."),
        wxVariant(wxT("Vertical"), wxT("Orientation")),
        wxT("choice") // editor
        );

    wxArrayString choices;
    choices.Add(wxT("Horizontal"));
    choices.Add(wxT("Vertical"));
    prop->SetChoices(choices);

    GetProperties().AddProperty(prop);

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial sash position."),
        wxVariant((long) ConvertUnitX(50, wbTO_DIALOG, parent), wxT("Sash position"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The minimum pane size. The default is zero."),
        wxVariant((long) 0, wxT("Minimum pane size"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Gravity controls position of sash while resizing wxSplitterWindow. Gravity tells wxSplitterWindow how much will left/top window grow while resizing. It should be a value between 0.0 and 1.0."),
        wxVariant((double) 0.0, wxT("Gravity"))));

    AddHelpProperties();
    AddVisualProperties();
    AddDataExchangeManagerProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Draws a 3D effect border."),
            wxVariant((bool) true, wxT("wxSP_3DBORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("splitter-border"), // exclusivity group name
            wxSP_3DBORDER));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Draws a thin black border."),
            wxVariant((bool) false, wxT("wxSP_BORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("splitter-border"), // exclusivity group name
            wxSP_BORDER));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Draws a 3D effect sash."),
            wxVariant((bool) true, wxT("wxSP_3DSASH")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("splitter-sash"), // exclusivity group name
            wxSP_3DSASH));
#if 0        
        GetProperties().AddProperty(
            new wbProperty(
            _("Draws the ends of the sash, so the window can be used without a border."),
            wxVariant((bool) false, wxT("wxSP_FULLSASH")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("splitter-sash"), // exclusivity group name
            wxSP_FULLSASH));
#endif        
        GetProperties().AddProperty(
            new wbProperty(
            _("Omits sash drawing."),
            wxVariant((bool) false, wxT("wxSP_NOSASH")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("splitter-sash"), // exclusivity group name
            wxSP_NOSASH));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Always allow the user to unsplit, even with the minimum pane size other than zero."),
            wxVariant((bool) false, wxT("wxSP_PERMIT_UNSPLIT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSP_PERMIT_UNSPLIT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Don't draw XOR line but resize the child windows immediately."),
            wxVariant((bool) false, wxT("wxSP_LIVE_UPDATE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSP_LIVE_UPDATE));
        
#if wxCHECK_VERSION(2,5,2) && defined(wxSP_NO_XP_THEME)
        GetProperties().AddProperty(
            new wbProperty(
            _("Don't try to emulate the Windows XP lack of borders. If this style is checked, borders will be drawn."),
            wxVariant((bool) false, wxT("wxSP_NO_XP_THEME")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSP_NO_XP_THEME));
#endif
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG, parent), false);
    SetPropertyBool(wxT("wxNO_BORDER"), (bool) true, false);
    SetPropertyBool(wxT("External implementation"), (bool) true, false);
}


/// Called when the user has changed a property.
wbApplyValue wbSplitterWindowProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPanelProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxSplitterWindow* splitter = (wxSplitterWindow*) m_window;

    wxString name(prop->GetName());

    if (prop->GetName() == wxT("Sash position"))
    {
        if (splitter)
            splitter->SetSashPosition(ConvertUnitX(prop->GetVariant().GetLong()));
        return wbOK;
    }
    else if (prop->GetName() == wxT("Minimum pane size"))
    {
        if (splitter)
            splitter->SetMinimumPaneSize((int) ConvertUnitX(prop->GetVariant().GetLong()));
        return wbOK;
    }
    else if (prop->GetName() == wxT("Orientation"))
    {
        if (recreate && IsVisibleForPlatform())
            GetPertinentProxy()->RecreateElementHierarchy();
        return wbOK;
    }
    else if (prop->GetName() == wxT("Gravity"))
    {
        if (splitter)
            splitter->SetSashGravity((double) prop->GetVariant().GetDouble());
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbSplitterWindowProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    wxString orient = GetPropertyString(wxT("Orientation"));
    double gravity = GetPropertyDouble(wxT("Gravity"));
    long minPaneSize = GetPropertyLong(wxT("Minimum pane size"));

    if (orient.IsEmpty())
        orient = wxT("Vertical");
    long sashPos = GetPropertyLong(wxT("Sash position"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    if (!IsIndependent())
    {
        if (minPaneSize != -1)
        {
            str << wxT("\t") << thisVariable << wxT("->SetMinimumPaneSize(");
            if (useDialogUnits && topProxy && !topProxy->GetUseSizerPixelCompatibility() && !topProxy->GetUseSizerPixelCompatibility())
                str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", wxSize(") << minPaneSize << wxT(", -1)).x");
            else
                str << (int) minPaneSize;
            str << wxT(");\n");
        }
        if (gravity != 0.0)
            str << wxT("\t") << thisVariable << wxT("->SetSashGravity(") << wbFormatDouble(gravity) << wxT(");\n");
    
        str << GenerateCPPCodeHelpText(false);
        str << GenerateColourSetting(thisVariable);
        str << GenerateHiding(thisVariable);
        
        // Create child elements if we have any
        wbWindowProxy * child1 = NULL;
        wbWindowProxy * child2 = NULL;
        if (GetChildren().GetCount() > 0)
            child1 = wxDynamicCast(GetChildren().Item(0)->GetData(), wbWindowProxy);
        if (GetChildren().GetCount() > 1)
            child2 = wxDynamicCast(GetChildren().Item(1)->GetData(), wbWindowProxy);
        
        if (child1 && !child2)
        {
            wbAddBlankLine(str);
            
            str << child1->GenerateCPPCodeRecursively(codeStyle);
            
            str << wxT("\t") << thisVariable << wxT("->Initialize(") << child1->GetIdentifierOrMember() << wxT(");\n");
        }
        else if (child1 && child2)
        {
            wbAddBlankLine(str);
            str << child1->GenerateCPPCodeRecursively(codeStyle);
            str << child2->GenerateCPPCodeRecursively(codeStyle);
            
            if (orient == wxT("Vertical"))
                str << wxT("\t") << thisVariable << wxT("->SplitVertically(");
            else
                str << wxT("\t") << thisVariable << wxT("->SplitHorizontally(");
            str << child1->GetIdentifierOrMember() << wxT(", ") << child2->GetIdentifierOrMember();
            str << wxT(", ");
            if (useDialogUnits && topProxy && !topProxy->GetUseSizerPixelCompatibility() && !topProxy->GetUseSizerPixelCompatibility())
                str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", wxSize(") << sashPos << wxT(", -1)).x");
            else
                str << sashPos;
            str << wxT(");\n");
        }
    }

    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    return str;
}

/// Generate the contents of CreateControls()
wxString wbSplitterWindowProxy::GenerateCPPCreateControls(int codeStyle)
{
    wxString str;
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    str << dialogModule->GenerateIntrusiveCodeComment(wbDIALOGBLOCKS_COMMENT_CODE);

    wxString className = GetPropertyString(wxT("Class"));
    wxString windowKind = GetWindowKind();
    wxString idName = GetPropertyString(_T("Id name"));
    wxString thisVariable = wxT("this"); // GetIdentifierOrMember();
    wxString orient = GetPropertyString(wxT("Orientation"));
    if (orient.IsEmpty())
        orient = wxT("Vertical");
    long sashPos = GetPropertyLong(wxT("Sash position"));
    double gravity = GetPropertyDouble(wxT("Gravity"));
    long minPaneSize = GetPropertyLong(wxT("Minimum pane size"));

    if (codeStyle & wbCODE_XRC)
    {
        str << GenerateCPPCodeHelpText(false, true);
        
        // Only need to load the resource at the top-level
        if (!GetParent())
        {
            str << wxT("\tif (!wxXmlResource::Get()->LoadObject(this, GetParent(), wxT(\"");
            str << idName << wxT("\"), wxSplitterWindow");

            str << wxT("))\n\t\twxLogError(wxT(\"Missing wxXmlResource::Get()->Load() in OnInit()?\"));\n");
        }
    }
    else
    {
        str << wxT("\t") << className << wxT("* ") << GetIdentifier() << wxT(" = this;\n\n");
        
        str << GenerateCPPCodeHelpText(false, true);
        str << GenerateColourSetting(wxT("this"));
        str << GenerateHiding(thisVariable);

        if (minPaneSize != -1)
            str << wxT("\tSetMinimumPaneSize(") << (int) minPaneSize << wxT(");\n");
        if (gravity != 0.0)
            str << wxT("\tSetSashGravity(") << wbFormatDouble(gravity) << wxT(");\n");

        // Create child elements if we have any
        wbWindowProxy * child1 = NULL;
        wbWindowProxy * child2 = NULL;
        if (GetChildren().GetCount() > 0)
            child1 = wxDynamicCast(GetChildren().Item(0)->GetData(), wbWindowProxy);
        if (GetChildren().GetCount() > 1)
            child2 = wxDynamicCast(GetChildren().Item(1)->GetData(), wbWindowProxy);
        
        if (child1 && !child2)
        {
            wbAddBlankLine(str);
            str << child1->GenerateCPPCodeRecursively(codeStyle);
            // str << wxT("\t") << thisVariable << wxT("->Initialize(") << child1->GetIdentifierOrMember() << wxT(");\n");
        }
        else if (child1 && child2)
        {
            wbAddBlankLine(str);
            str << child1->GenerateCPPCodeRecursively(codeStyle);
            str << child2->GenerateCPPCodeRecursively(codeStyle);
            if (orient == wxT("Vertical"))
                str << wxT("\t") << thisVariable << wxT("->SplitVertically(");
            else
                str << wxT("\t") << thisVariable << wxT("->SplitHorizontally(");
            str << child1->GetIdentifierOrMember() << wxT(", ") << child2->GetIdentifierOrMember();
            str << wxT(", ") << sashPos << wxT(");\n");
        }
    }
    
    return str;
}

/// Make an English description of the control or sizer.
wxString wbSplitterWindowProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxSplitterWindow");
    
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

void wbSplitterWindowProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_SPLITTER_SASH_POS_CHANGED,
        wxT("wxEVT_COMMAND_SPLITTER_SASH_POS_CHANGED"),
        wxT("EVT_SPLITTER_SASH_POS_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxSplitterEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SashPosChanged"),
        _("This handler is called when the splitter's sash position changes. May be used to modify the sash position before it is set, or to prevent the change from taking place."));

    infos->AddInfo(
        wxEVT_COMMAND_SPLITTER_SASH_POS_CHANGING,
        wxT("wxEVT_COMMAND_SPLITTER_SASH_POS_CHANGING"),
        wxT("EVT_SPLITTER_SASH_POS_CHANGING( %ID%, %FUNCTION% )"),
        wxT("wxSplitterEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SashPosChanging"),
        _("This handler is called when the splitter's sash position is in the process of being changed. You may prevent this change from happening by calling Veto or you may also modify the position of the tracking bar to properly reflect the position that would be set if the drag were to be completed at this point."));

    infos->AddInfo(
        wxEVT_COMMAND_SPLITTER_DOUBLECLICKED,
        wxT("wxEVT_COMMAND_SPLITTER_DOUBLECLICKED"),
        wxT("EVT_SPLITTER_DCLICK( %ID%, %FUNCTION% )"),
        wxT("wxSplitterEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SashDClick"),
        _("This handler is called when the splitter's sash is double-clicked. The default behaviour is to unsplit the window when this happens (unless the minimum pane size has been set to a value greater than zero). This won't happen if you veto this event."));

    infos->AddInfo(
        wxEVT_COMMAND_SPLITTER_UNSPLIT,
        wxT("wxEVT_COMMAND_SPLITTER_UNSPLIT"),
        wxT("EVT_SPLITTER_UNSPLIT( %ID%, %FUNCTION% )"),
        wxT("wxSplitterEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SashUnsplit"),
        _("This handler is called when the splitter was unsplit. This event cannot be vetoed."));

    wbPanelProxy::EnumerateEventHandlers(infos);
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbSplitterWindowProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
    wbWindowProxy::IntegrityCheck(errors);

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorBadChildCount))
    {
        if (GetChildren().GetCount() == 0 || GetChildren().GetCount() > 2)
        {
            wbIntegrityErrorInstance inst(wbIntegrityErrorBadChildCount, this);
            wxString text;
            if (GetChildren().GetCount() == 0)
                text = _("There should be at least one child in a wxSplitterWindow.");
            else
                text = _("There should not be more than two children in a wxSplitterWindow.");
            inst.SetExtraDescription(text);
            errors.Add(inst);
        }
    }
}
#endif


IMPLEMENT_DYNAMIC_CLASS(wbSashWindowProxy, wbPanelProxy)

/// Creates the element.
bool wbSashWindowProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxSashWindow* sashWindow = new wxSashWindow(parent, -1, pt, sz, style);
        m_window = sashWindow;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        Reinitialise(inEditor);

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Reinitialise the splitter children
void wbSashWindowProxy::Reinitialise(bool inEditor)
{
#if 0
    wxSashWindow* splitter = wxDynamicCast(m_window, wxSashWindow);
    if (splitter)
    {
        long sashPos = GetPropertyLong(wxT("Sash position"));
        wxString orient = GetPropertyString(wxT("Orientation"));
        if (orient.IsEmpty())
            orient = wxT("Vertical");

        // Create child elements if we have any
        wbWindowProxy* child1 = NULL;
        wbWindowProxy* child2 = NULL;
        wxWindow* childWindow1 = NULL;
        wxWindow* childWindow2 = NULL;
        if (GetChildren().GetCount() > 0)
            child1 = wxDynamicCast(GetChildren().Item(0)->GetData(), wbWindowProxy);
        if (GetChildren().GetCount() > 1)
            child2 = wxDynamicCast(GetChildren().Item(1)->GetData(), wbWindowProxy);

        if (child1)
        {
            child1->CreateElements(inEditor);
            childWindow1 = child1->GetWindow();
        }

        if (child2)
        {
            child2->CreateElements(inEditor);
            childWindow2 = child2->GetWindow();
        }

        bool needResize = false;
        if (childWindow1 && !childWindow2)
        {
            splitter->Initialize(childWindow1);
            needResize = true;
        }
        else if (childWindow1 && childWindow2)
        {
            if (splitter->IsSplit())
            {
                splitter->Initialize(childWindow1);
            }

            if (orient == wxT("Horizontal"))
                splitter->SplitHorizontally(childWindow1, childWindow2, sashPos);
            else
                splitter->SplitVertically(childWindow1, childWindow2, sashPos);
            needResize = true;
        }
        else
        {
            splitter->Initialize(NULL);
        }

        if (needResize)
        {
            wxSize sz = splitter->GetSize();
            wxSizeEvent event(sz, splitter->GetId());
            splitter->GetEventHandler()->ProcessEvent(event);

            // Further attempt to make layout work
            if (childWindow1 && childWindow1->GetSizer())
                childWindow1->Layout();
            if (childWindow2 && childWindow2->GetSizer())
                childWindow2->Layout();
        }
    }
#endif
}

/// Allows a proxy class to take action after
/// addition of a child
void wbSashWindowProxy::OnAddChild(wbProxy* WXUNUSED(proxy))
{
#if 0
    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
#endif
}

/// Allows a proxy class to take action after
/// removal of a child
void wbSashWindowProxy::OnRemoveChild(wbProxy* WXUNUSED(proxy), int WXUNUSED(flags))
{
#if 0
    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
#endif
}

/// Allows a proxy class to take action after
/// recreation of a child
void wbSashWindowProxy::OnRecreateChild(wbProxy* WXUNUSED(proxy))
{
#if 0
    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
#endif
}

/// Adds properties.
void wbSashWindowProxy::AddProperties(wbProxy* parent)
{
#if wbUSE_CONTROLDERIVATION
    AddEssentialWindowProperties(wxT("ID_SASHWINDOW"), -1, wxT("wxSashWindow"));
#else
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_SASHWINDOW"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window class name. If you enter a name other than wxSashWindow, a new class will be generated."),
        wxVariant(wxT("wxSashWindow"), wxT("Class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The base class of the window - enter wxSashWindow or a custom class name, defined separately."),
        wxVariant(wxT("wxSashWindow"), wxT("Base class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theControl. Leave blank if you don't need a member variable for this control."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check this property if you do not want DialogBlocks to generate the declaration and implementation for this class."),
        wxVariant((bool) false, wxT("External implementation"))));

    AddSeparateFileProperties();
#endif

#if !wbUSE_EVENT_EDITOR
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate an event handler for this window."),
        wxVariant((bool) false, wxT("Event handler"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate a UI update event handler for this window."),
        wxVariant((bool) false, wxT("Update event handler"))));
#endif

    GetProperties().AddProperty(
        new wbProperty(
        _("Draws a sash on the left edge."),
        wxVariant((bool) false, wxT("Sash left"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Draws a sash on the right edge."),
        wxVariant((bool) false, wxT("Sash right"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Draws a sash on the top edge."),
        wxVariant((bool) false, wxT("Sash top"))));
    
    GetProperties().AddProperty(
        new wbProperty(
        _("Draws a sash on the bottom edge."),
        wxVariant((bool) false, wxT("Sash bottom"))));

    AddHelpProperties();
    AddVisualProperties();
    AddDataExchangeManagerProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Draws a 3D effect border."),
            wxVariant((bool) true, wxT("wxSW_3DBORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("splitter-border"), // exclusivity group name
            wxSW_3DBORDER));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Draws a thin black border."),
            wxVariant((bool) false, wxT("wxSW_BORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("splitter-border"), // exclusivity group name
            wxSW_BORDER));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Draws a 3D effect sash."),
            wxVariant((bool) true, wxT("wxSW_3DSASH")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("splitter-sash"), // exclusivity group name
            wxSW_3DSASH));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG, parent), false);
    SetPropertyBool(wxT("wxNO_BORDER"), (bool) true, false);
    SetPropertyBool(wxT("External implementation"), (bool) true, false);
}


/// Called when the user has changed a property.
wbApplyValue wbSashWindowProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPanelProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxSashWindow* sashWin = (wxSashWindow*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Sash left"))
    {
        if (sashWin)
            sashWin->SetSashVisible(wxSASH_LEFT, prop->GetVariant().GetBool());
        if (recreate)
            sashWin->Refresh();
        return wbOK;
    }
    else if (name == wxT("Sash right"))
    {
        if (sashWin)
            sashWin->SetSashVisible(wxSASH_RIGHT, prop->GetVariant().GetBool());
        if (recreate)
            sashWin->Refresh();
        return wbOK;
    }
    else if (name == wxT("Sash top"))
    {
        if (sashWin)
            sashWin->SetSashVisible(wxSASH_TOP, prop->GetVariant().GetBool());
        if (recreate)
            sashWin->Refresh();
        return wbOK;
    }
    else if (name == wxT("Sash bottom"))
    {
        if (sashWin)
            sashWin->SetSashVisible(wxSASH_BOTTOM, prop->GetVariant().GetBool());
        if (recreate)
            sashWin->Refresh();
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbSashWindowProxy::GenerateCPPCode(int codeStyle)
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

    if (GetPropertyBool(wxT("Sash left")))
        str << wxT("\t") << thisVariable << wxT("->SetSashVisible(wxSASH_LEFT, true);\n");
    if (GetPropertyBool(wxT("Sash right")))
        str << wxT("\t") << thisVariable << wxT("->SetSashVisible(wxSASH_RIGHT, true);\n");
    if (GetPropertyBool(wxT("Sash top")))
        str << wxT("\t") << thisVariable << wxT("->SetSashVisible(wxSASH_TOP, true);\n");
    if (GetPropertyBool(wxT("Sash bottom")))
        str << wxT("\t") << thisVariable << wxT("->SetSashVisible(wxSASH_BOTTOM, true);\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);

    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbSashWindowProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxSashWindow");
    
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

void wbSashWindowProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_SASH_DRAGGED,
        wxT("wxEVT_SASH_DRAGGED"),
        wxT("EVT_SASH_DRAGGED( %ID%, %FUNCTION% )"),
        wxT("wxSashEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SashDragged"),
        _("This handler is called when the user has finished dragging a sash."));

    wbPanelProxy::EnumerateEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbSashLayoutWindowProxy, wbPanelProxy)

/// Creates the element.
bool wbSashLayoutWindowProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxSashLayoutWindow* sashWindow = new wxSashLayoutWindow(parent, -1, pt, sz, style);
        m_window = sashWindow;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        Reinitialise(inEditor);

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbSashLayoutWindowProxy::AddProperties(wbProxy* parent)
{
#if wbUSE_CONTROLDERIVATION
    AddEssentialWindowProperties(wxT("ID_SASHLAYOUTWINDOW"), -1, wxT("wxSashLayoutWindow"));
#else
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_SASHLAYOUTWINDOW"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window class name. If you enter a name other than wxSashLayoutWindow, a new class will be generated."),
        wxVariant(wxT("wxSashLayoutWindow"), wxT("Class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The base class of the window - enter wxSashLayoutWindow or a custom class name, defined separately."),
        wxVariant(wxT("wxSashLayoutWindow"), wxT("Base class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theControl. Leave blank if you don't need a member variable for this control."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check this property if you do not want DialogBlocks to generate the declaration and implementation for this class."),
        wxVariant((bool) false, wxT("External implementation"))));

    AddSeparateFileProperties();
#endif

#if !wbUSE_EVENT_EDITOR
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate an event handler for this window."),
        wxVariant((bool) false, wxT("Event handler"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate a UI update event handler for this window."),
        wxVariant((bool) false, wxT("Update event handler"))));
#endif

    GetProperties().AddProperty(
        new wbProperty(
        _("Draws a sash on the left edge."),
        wxVariant((bool) false, wxT("Sash left"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Draws a sash on the right edge."),
        wxVariant((bool) false, wxT("Sash right"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Draws a sash on the top edge."),
        wxVariant((bool) false, wxT("Sash top"))));
    
    GetProperties().AddProperty(
        new wbProperty(
        wxT("Draws a sash on the bottom edge."),
        wxVariant((bool) false, wxT("Sash bottom"))));

    wbProperty* alignmentProp =
        new wbProperty(
        _("Sets the edge of the available parent client area that the window is attached to."),
        wxVariant(wxT("wxLAYOUT_TOP"), wxT("Alignment")),
        wxT("choice"));
    GetProperties().AddProperty(alignmentProp);
    wxArrayString alignmentChoices;
    alignmentChoices.Add(wxT("wxLAYOUT_TOP"));
    alignmentChoices.Add(wxT("wxLAYOUT_BOTTOM"));
    alignmentChoices.Add(wxT("wxLAYOUT_LEFT"));
    alignmentChoices.Add(wxT("wxLAYOUT_RIGHT"));
    alignmentProp->SetChoices(alignmentChoices);

    wbProperty* orientationProp =
        new wbProperty(
        wxT("Sets the direction the window will stretch in, to fill the available parent client area."),
        wxVariant(wxT("wxLAYOUT_HORIZONTAL"), wxT("Orientation")),
        wxT("choice"));
    GetProperties().AddProperty(orientationProp);
    wxArrayString orientationChoices;
    orientationChoices.Add(wxT("wxLAYOUT_HORIZONTAL"));
    orientationChoices.Add(wxT("wxLAYOUT_VERTICAL"));
    orientationProp->SetChoices(orientationChoices);

    AddHelpProperties();
    AddVisualProperties();
    AddDataExchangeManagerProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Draws a 3D effect border."),
            wxVariant((bool) true, wxT("wxSW_3DBORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("splitter-border"), // exclusivity group name
            wxSW_3DBORDER));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Draws a thin black border."),
            wxVariant((bool) false, wxT("wxSW_BORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("splitter-border"), // exclusivity group name
            wxSW_BORDER));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Draws a 3D effect sash."),
            wxVariant((bool) true, wxT("wxSW_3DSASH")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("splitter-sash"), // exclusivity group name
            wxSW_3DSASH));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }
    
    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG, parent), false);
    SetPropertyBool(wxT("wxNO_BORDER"), (bool) true, false);
    SetPropertyBool(wxT("External implementation"), (bool) true, false);
}

/// Get actual alignment value for string
int wbSashLayoutWindowProxy::GetAlignment(const wxString& strAlignment)
{
    wxLayoutAlignment alignment = wxLAYOUT_TOP;
    if (strAlignment == wxT("wxLAYOUT_TOP"))
        alignment = wxLAYOUT_TOP;
    else if (strAlignment == wxT("wxLAYOUT_BOTTOM"))
        alignment = wxLAYOUT_BOTTOM;
    else if (strAlignment == wxT("wxLAYOUT_LEFT"))
        alignment = wxLAYOUT_LEFT;
    else if (strAlignment == wxT("wxLAYOUT_RIGHT"))
        alignment = wxLAYOUT_RIGHT;

    return (int) alignment;
}

/// Get actual orientation value for string
int wbSashLayoutWindowProxy::GetOrientation(const wxString& strOrientation)
{
    wxLayoutOrientation orientation = wxLAYOUT_HORIZONTAL;
    if (strOrientation == wxT("wxLAYOUT_HORIZONTAL"))
        orientation = wxLAYOUT_HORIZONTAL;
    else if (strOrientation == wxT("wxLAYOUT_VERTICAL"))
        orientation = wxLAYOUT_VERTICAL;
    return (int) orientation;
}


/// Called when the user has changed a property.
wbApplyValue wbSashLayoutWindowProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxSashLayoutWindow* sashWin = (wxSashLayoutWindow*) m_window;
    wxString name(prop->GetName());

    if (name == wxT("Width"))
    {
        if (sashWin)
        {
            int height = GetPropertyLong(wxT("Height"));

            sashWin->SetDefaultSize(wxSize(prop->GetVariant().GetLong(), height));
        }
    }
    else if (name == wxT("Height"))
    {
        if (sashWin)
        {
            int width = GetPropertyLong(wxT("Width"));

            sashWin->SetDefaultSize(wxSize(width, prop->GetVariant().GetLong()));
        }
    }

    if (wbSashWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (name == wxT("Alignment"))
    {
        if (sashWin)
            sashWin->SetAlignment((wxLayoutAlignment) GetAlignment(prop->GetVariant().GetString()));
        return wbOK;
    }
    else if (name == wxT("Orientation"))
    {
        if (sashWin)
            sashWin->SetOrientation((wxLayoutOrientation) GetOrientation(prop->GetVariant().GetString()));
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbSashLayoutWindowProxy::GenerateCPPCode(int codeStyle)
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

    if (GetPropertyBool(wxT("Sash left")))
        str << wxT("\t") << thisVariable << wxT("->SetSashVisible(wxSASH_LEFT, true);\n");
    if (GetPropertyBool(wxT("Sash right")))
        str << wxT("\t") << thisVariable << wxT("->SetSashVisible(wxSASH_RIGHT, true);\n");
    if (GetPropertyBool(wxT("Sash top")))
        str << wxT("\t") << thisVariable << wxT("->SetSashVisible(wxSASH_TOP, true);\n");
    if (GetPropertyBool(wxT("Sash bottom")))
        str << wxT("\t") << thisVariable << wxT("->SetSashVisible(wxSASH_BOTTOM, true);\n");

    wxString orientation = GetPropertyString(wxT("Orientation"));
    str << wxT("\t") << thisVariable << wxT("->SetOrientation(") << orientation << wxT(");\n");

    wxString alignment = GetPropertyString(wxT("Alignment"));
    str << wxT("\t") << thisVariable << wxT("->SetAlignment(") << alignment << wxT(");\n");

    str << wxT("\t") << thisVariable << wxT("->SetDefaultSize(") << szStr << wxT(");\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);

    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbSashLayoutWindowProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxSashLayoutWindow");
    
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

void wbSashLayoutWindowProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    wbSashWindowProxy::EnumerateEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbGridProxy, wbPanelProxy)

#ifndef wxEVT_GRID_CELL_CHANGE
#define wxEVT_GRID_CELL_CHANGE wxEVT_GRID_CELL_CHANGED
#endif

#if !wxCHECK_VERSION(2,9,0)
#define wxEVT_GRID_CELL_CHANGED 0
#define wxEVT_GRID_CELL_CHANGING 0
#endif

/// Creates the element.
bool wbGridProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        long cols = GetPropertyLong(wxT("Columns"));
        long rows = GetPropertyLong(wxT("Rows"));
        long colLabelSize = ConvertUnitY(GetPropertyLong(wxT("Column label height")));
        long rowLabelSize = ConvertUnitX(GetPropertyLong(wxT("Row label width")));
        long colWidth = ConvertUnitX(GetPropertyLong(wxT("Column width")));
        long rowHeight = ConvertUnitY(GetPropertyLong(wxT("Row height")));
        wxString selMode = GetPropertyString(wxT("Selection mode"));
        wxGrid::wxGridSelectionModes sel;
        if (selMode == wxT("Rows"))
            sel = wxGrid::wxGridSelectRows;
        else if (selMode == wxT("Columns"))
            sel = wxGrid::wxGridSelectColumns;
        else
            sel = wxGrid::wxGridSelectCells;

        wxGrid* grid = new wxGrid(parent, -1, pt, sz, style);
        if (rows > 0 && cols > 0)
        {
            grid->SetDefaultColSize(colWidth);
            grid->SetDefaultRowSize(rowHeight);
            grid->SetColLabelSize(colLabelSize);
            grid->SetRowLabelSize(rowLabelSize);
            grid->CreateGrid(rows, cols, sel);
        }

        m_window = grid;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Push event handler.
void wbGridProxy::PushMouseHandler(bool inEditor)
{
    if (inEditor)
    {
        if (m_window)
        {
            wxGrid* grid = (wxGrid*) m_window;
            if (!grid->GetGridWindow()->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)))
            {
                grid->GetGridWindow()->PushEventHandler(new wbProxyEvtHandler(this));
            }
        }
    }
    else
    {
        if (m_window)
        {
            wxGrid* grid = (wxGrid*) m_window;
            if (!grid->GetGridWindow()->GetEventHandler()->IsKindOf(CLASSINFO(wbPrototypeEvtHandler)))
            {
                grid->GetGridWindow()->PushEventHandler(new wbPrototypeEvtHandler(this));
            }
        }
    }

    wbWindowProxy::PushMouseHandler(inEditor);
}

/// Pop event handler.
void wbGridProxy::PopMouseHandler()
{
    if (m_window)
    {
        wxGrid* grid = (wxGrid*) m_window;
        if (grid->GetGridWindow()->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler))
            ||
            grid->GetGridWindow()->GetEventHandler()->IsKindOf(CLASSINFO(wbPrototypeEvtHandler)))
        {
            grid->GetGridWindow()->PopEventHandler(true);
        }
    }

    wbWindowProxy::PopMouseHandler();
}

/// Adds properties.
void wbGridProxy::AddProperties(wbProxy* parent)
{
#if wbUSE_CONTROLDERIVATION
    AddEssentialWindowProperties(wxT("ID_GRID"), -1, wxT("wxGrid"));
#else
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_GRID"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window class name. If you enter a name other than wxGrid, a new class will be generated."),
        wxVariant(wxT("wxGrid"), wxT("Class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The base class of the window - enter wxGrid or a custom class name, defined separately."),
        wxVariant(wxT("wxGrid"), wxT("Base class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theControl. Leave blank if you don't need a member variable for this control."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check this property if you do not want DialogBlocks to generate the declaration and implementation for this class."),
        wxVariant((bool) false, wxT("External implementation"))));
#endif

#if !wbUSE_EVENT_EDITOR
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate a UI update event handler for this window."),
        wxVariant((bool) false, wxT("Update event handler"))));
#endif

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the number of rows."),
        wxVariant((long) 5, wxT("Rows")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the number of columns."),
        wxVariant((long) 5, wxT("Columns")),
        wxT("") // editor
        ));

    wbProperty* prop = new wbProperty(
        _("Specifies whether to select by rows, columns or cells."),
        wxVariant(wxT("Cells"), wxT("Selection mode")),
        wxT("choice") // editor
        );

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the default column width."),
        wxVariant((long) ConvertUnitX(50, wbTO_DIALOG, parent), wxT("Column width")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the default row height."),
        wxVariant((long) ConvertUnitY(25, wbTO_DIALOG, parent), wxT("Row height")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the column label height; zero means no column labels."),
        wxVariant((long) ConvertUnitY(25, wbTO_DIALOG, parent), wxT("Column label height")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the row label width; zero means no row labels."),
        wxVariant((long) ConvertUnitX(50, wbTO_DIALOG, parent), wxT("Row label width")),
        wxT("") // editor
        ));

    wxArrayString choices;
    choices.Add(wxT("Cells"));
    choices.Add(wxT("Rows"));
    choices.Add(wxT("Columns"));
    prop->SetChoices(choices);

    GetProperties().AddProperty(prop);

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|wxBORDER_THEME|
            wxHSCROLL|wxVSCROLL|wxALWAYS_SHOW_SB|wxRAISED_BORDER|wxSTATIC_BORDER|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(200, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(150, wbTO_DIALOG, parent), false);
    SetPropertyBool(wxT("wxSUNKEN_BORDER"), (bool) true, false);
    SetPropertyBool(wxT("External implementation"), (bool) true, false);
}

/// Called when the user has changed a property.
wbApplyValue wbGridProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPanelProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxGrid* grid = (wxGrid*) m_window;

    wxString name(prop->GetName());

    if (prop->GetName() == wxT("Rows"))
    {
        if (prop->GetVariant().GetLong() < 0)
        {
            prop->GetVariant() = oldValue;
            return wbOK;
        }
        if (grid)
        {
            // TODO: shouldn't we call Create if necessary?
            if (prop->GetVariant().GetLong() > 0)
            {
                grid->DeleteRows(0, grid->GetNumberRows());
                grid->InsertRows(0, prop->GetVariant().GetLong());
            }

            // Make sure scrollbars are up-to-date, etc.
            wxSizeEvent event(grid->GetSize(), grid->GetId());
            grid->GetEventHandler()->ProcessEvent(event);
        }
        return wbOK;
    }
    else if (prop->GetName() == wxT("Columns"))
    {
        if (prop->GetVariant().GetLong() < 0)
        {
            prop->GetVariant() = oldValue;
            return wbOK;
        }
        if (grid)
        {
            // TODO: shouldn't we call Create if necessary?
            if (prop->GetVariant().GetLong() > 0)
            {
                grid->DeleteCols(0, grid->GetNumberCols());
                grid->InsertCols(0, prop->GetVariant().GetLong());

                // Make sure scrollbars are up-to-date, etc.
                wxSizeEvent event(grid->GetSize(), grid->GetId());
                grid->GetEventHandler()->ProcessEvent(event);
            }
        }
        return wbOK;
    }
    else if (prop->GetName() == wxT("Selection mode"))
    {
        if (grid)
        {
            if (recreate && IsVisibleForPlatform())
                RecreateElement();
        }
        return wbOK;
    }
    else if (prop->GetName() == wxT("Column width") ||
             prop->GetName() == wxT("Row height") ||
             prop->GetName() == wxT("Column label height") ||
             prop->GetName() == wxT("Row label width"))
    {
        if (grid)
        {
            if (recreate && IsVisibleForPlatform())
                RecreateElement();
        }
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbGridProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString className = GetPropertyString(wxT("Class"));
    wxString selMode = GetPropertyString(wxT("Selection mode"));
    long rows = GetPropertyLong(wxT("Rows"));
    long cols = GetPropertyLong(wxT("Columns"));
    if (selMode == wxT("Rows"))
        selMode = wxT("wxGrid::wxGridSelectRows");
    else if (selMode == wxT("Columns"))
        selMode = wxT("wxGrid::wxGridSelectColumns");
    else
        selMode = wxT("wxGrid::wxGridSelectCells");
    long colLabelSize = GetPropertyLong(wxT("Column label height"));
    long rowLabelSize = GetPropertyLong(wxT("Row label width"));
    long colWidth = GetPropertyLong(wxT("Column width"));
    long rowHeight = GetPropertyLong(wxT("Row height"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    bool allowTwoStep = false;
    if (!GetTargetVersion().IsEmpty() && GetTargetVersion() != wxT("<Any>") && wbVersionGe(GetTargetVersion(), wxT("2.5.0")))
    {
        allowTwoStep = true;
    }

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList, NULL, allowTwoStep);

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    str << wxT("\t") << thisVariable << wxT("->SetDefaultColSize(");
    if (useDialogUnits && topProxy && !topProxy->GetUseSizerPixelCompatibility())
        str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", wxSize(") << colWidth << wxT(", -1)).x");
    else
        str << colWidth;
    str << wxT(");\n");
    str << wxT("\t") << thisVariable << wxT("->SetDefaultRowSize(");
    if (useDialogUnits && topProxy && !topProxy->GetUseSizerPixelCompatibility())
        str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", wxSize(-1, ") << rowHeight << wxT(")).y");
    else
        str << rowHeight;
    str << wxT(");\n");
    str << wxT("\t") << thisVariable << wxT("->SetColLabelSize(");
    if (useDialogUnits && topProxy && !topProxy->GetUseSizerPixelCompatibility())
        str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", wxSize(-1, ") << colLabelSize << wxT(")).y");
    else
        str << colLabelSize;
    str << wxT(");\n");
    str << wxT("\t") << thisVariable << wxT("->SetRowLabelSize(");
    if (useDialogUnits && topProxy && !topProxy->GetUseSizerPixelCompatibility())
        str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", wxSize(") << rowLabelSize << wxT(", -1)).x");
    else
        str << rowLabelSize;
    str << wxT(");\n");
    if (rows > 0 && cols > 0)
        str << wxT("\t") << thisVariable << wxT("->CreateGrid(") << rows << wxT(", ") << cols << wxT(", ") << selMode << wxT(");\n");

    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Generate a constructor for this element.
/// If using an earlier version of wxWidgets, cannot call Create(...).
wxString wbGridProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
{
    if (!GetTargetVersion().IsEmpty() && GetTargetVersion() != wxT("<Any>") && wbVersionGe(GetTargetVersion(), wxT("2.5.0")))
        return wbPanelProxy::GenerateCPPConstructor(isDeclaration, genStyle);
    else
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
        
        wxString str;
        if (isDeclaration)
        {
            // str << wxT("\t/// Constructors\n");
            str << InstantiateFunctionDeclTemplate(wxT("Constructors"));
            
            // 2-step constructor
            str << wxT("\t") << className << wxT("();\n");
            
            // 1-step constructor
            str << wxT("\t") << className;
            str << wxT("( wxWindow* parent, wxWindowID id = ") << idSymbol << wxT(",");
            str << wxT(" const wxPoint& pos = ") << positionSymbol << wxT(",");
            str << wxT(" const wxSize& size = ") << sizeSymbol << wxT(",");
            str << wxT(" long style = ") << styleSymbol << wxT(" );\n\n");            
        }
        else
        {
            // str << wxT("/*!\n * ") << className << wxT(" constructors\n */\n\n");
            str << InstantiateFunctionImplTemplate(className + wxT(" constructors"));
            
            str << className << wxT("::") << className << wxT("()\n");
            str << wxT("{\n");
            str << wxT("\tInit();\n");
            str << wxT("}\n\n");
            
            str << className << wxT("::") << className;
            str << wxT("( wxWindow* parent, wxWindowID id, const wxPoint& pos,");
            str << wxT(" const wxSize& size, long style )\n");

            if (genStyle & wbCODE_CPP)
                str << wxT("\t:wxGrid(parent, id, pos, size, style)\n");

            str << wxT("{\n");
            str << wxT("\tInit();\n");
#if 0
            str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member initialisation\n");
            
            GenerateCustomMemberVariablesInitialisations(str);
            GenerateMemberVariableInitialisation(this, str, 0);
            
            str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" member initialisation\n\n");
#endif            
            str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" creation\n");       
            GenerateCreationDetails(str, genStyle);
            str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" creation\n");            
            
            str << wxT("}\n\n");
        }
        return str;
    }
}
    
/// Generate e.g. call to Create() in ctor
void wbGridProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
    if (!GetTargetVersion().IsEmpty() && GetTargetVersion() != wxT("<Any>") && wbVersionGe(GetTargetVersion(), wxT("2.5.0")))
        wbPanelProxy::GenerateCreationDetails(str, genStyle);
    else
    {
        wxString className = GetPropertyString(wxT("Class"));
        wxString baseClassName = GetCustomizedCPPBaseClassName();
        wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());
        
        if (!exStyleList.IsEmpty())
            str << wxT("\tSetExtraStyle(") << exStyleList << wxT(");\n");
        
        if (genStyle & wbCODE_CPP)
        {
        }
        else
            str << wxT("\tSetParent(parent);\n");

        str << wxT("\tCreateControls();\n");
        str << GenerateCPPCodeWindowName(wxEmptyString);
        
        if (HasTopLevelSizer() && (GetPropertyBool(wxT("Fit to content")) ||
            GetPropertyBool(wxT("wxADJUST_MINSIZE"))))
        {
            // Test necessary in case XRC, non-top-level window that does nothing
            // in CreateControls
            str << wxT("\tif (GetSizer())\n");
            str << wxT("\t\tGetSizer()->Fit(this);\n");
        }
    }
}

/// Make an English description of the control or sizer.
wxString wbGridProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxGrid");
    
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

void wbGridProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_GRID_CELL_LEFT_CLICK,
        wxT("wxEVT_GRID_CELL_LEFT_CLICK"),
        wxT("EVT_GRID_CELL_LEFT_CLICK( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnCellLeftClick"),
        _("This handler is called when the user left-clicks on a cell."));
    infos->AddInfo(
        wxEVT_GRID_CELL_RIGHT_CLICK,
        wxT("wxEVT_GRID_CELL_RIGHT_CLICK"),
        wxT("EVT_GRID_CELL_RIGHT_CLICK( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnCellRightClick"),
        _("This handler is called when the user right-clicks on a cell."));
    infos->AddInfo(
        wxEVT_GRID_CELL_LEFT_DCLICK,
        wxT("wxEVT_GRID_CELL_LEFT_DCLICK"),
        wxT("EVT_GRID_CELL_LEFT_DCLICK( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnLeftDClick"),
        _("This handler is called when the user double left-clicks on a cell."));
    infos->AddInfo(
        wxEVT_GRID_CELL_RIGHT_DCLICK,
        wxT("wxEVT_GRID_CELL_RIGHT_DCLICK"),
        wxT("EVT_GRID_CELL_RIGHT_DCLICK( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnRightDClick"),
        _("This handler is called when the user right double-clicks on a cell."));
    infos->AddInfo(
        wxEVT_GRID_LABEL_LEFT_CLICK,
        wxT("wxEVT_GRID_LABEL_LEFT_CLICK"),
        wxT("EVT_GRID_LABEL_LEFT_CLICK( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnLabelLeftClick"),
        _("This handler is called when the user left-clicks on a label."));
    infos->AddInfo(
        wxEVT_GRID_LABEL_RIGHT_CLICK,
        wxT("wxEVT_GRID_LABEL_RIGHT_CLICK"),
        wxT("EVT_GRID_LABEL_RIGHT_CLICK( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnLabelRightClick"),
        _("This handler is called when the user right-clicks on a label."));
    infos->AddInfo(
        wxEVT_GRID_LABEL_LEFT_DCLICK,
        wxT("wxEVT_GRID_LABEL_LEFT_DCLICK"),
        wxT("EVT_GRID_LABEL_LEFT_DCLICK( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnLabelLeftDClick"),
        _("This handler is called when the user left double-clicks on a label."));
    infos->AddInfo(
        wxEVT_GRID_LABEL_RIGHT_DCLICK,
        wxT("wxEVT_GRID_LABEL_RIGHT_DCLICK"),
        wxT("EVT_GRID_LABEL_RIGHT_DCLICK( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnLabelRightDClick"),
        _("This handler is called when the user right double-clicks on a label."));
    infos->AddInfo(
        wxEVT_GRID_CELL_CHANGE,
        wxT("wxEVT_GRID_CELL_CHANGE"),
        wxT("EVT_GRID_CELL_CHANGE( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnCellChange"),
        _("This handler is called when the user has changed data in a cell. Deprecated from wxWidgets 2.9"));
    infos->AddInfo(
        wxEVT_GRID_CELL_CHANGED,
        wxT("wxEVT_GRID_CELL_CHANGED"),
        wxT("EVT_GRID_CELL_CHANGED( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnCellChanged"),
        _("This handler is called when the user has changed data in a cell. Only available from wxWidgets 2.9."));
    infos->AddInfo(
        wxEVT_GRID_CELL_CHANGING,
        wxT("wxEVT_GRID_CELL_CHANGING"),
        wxT("EVT_GRID_CELL_CHANGING( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnCellChanging"),
        _("This handler is called when the user is about to change data in a cell. Only available from wxWidgets 2.9."));
    infos->AddInfo(
        wxEVT_GRID_SELECT_CELL,
        wxT("wxEVT_GRID_SELECT_CELL"),
        wxT("EVT_GRID_SELECT_CELL( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnSelectCell"),
        _("This handler is called when the user selects a cell."));
    infos->AddInfo(
        wxEVT_GRID_EDITOR_HIDDEN,
        wxT("wxEVT_GRID_EDITOR_HIDDEN"),
        wxT("EVT_GRID_EDITOR_HIDDEN( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnEditorHidden"),
        _("This handler is called when the editor for a cell is hidden."));
    infos->AddInfo(
        wxEVT_GRID_EDITOR_SHOWN,
        wxT("wxEVT_GRID_EDITOR_SHOWN"),
        wxT("EVT_GRID_EDITOR_SHOWN( %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnEditorShown"),
        _("This handler is called when the editor for a cell is shown."));

    infos->AddInfo(
        wxEVT_GRID_COL_SIZE,
        wxT("wxEVT_GRID_COL_SIZE"),
        wxT("EVT_GRID_COL_SIZE( %FUNCTION% )"),
        wxT("wxGridSizeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnColSize"),
        _("This handler is called when a column is resized."));
    infos->AddInfo(
        wxEVT_GRID_ROW_SIZE,
        wxT("wxEVT_GRID_ROW_SIZE"),
        wxT("EVT_GRID_ROW_SIZE( %FUNCTION% )"),
        wxT("wxGridSizeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnRowSize"),
        _("This handler is called when a row is resized."));

    infos->AddInfo(
        wxEVT_GRID_RANGE_SELECT,
        wxT("wxEVT_GRID_RANGE_SELECT"),
        wxT("EVT_GRID_RANGE_SELECT( %FUNCTION% )"),
        wxT("wxGridRangeSelectEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnRangeSelect"),
        _("This handler is called when the user selects a group of contiguous cells."));

    infos->AddInfo(
        wxEVT_GRID_EDITOR_CREATED,
        wxT("wxEVT_GRID_EDITOR_CREATED"),
        wxT("EVT_GRID_EDITOR_CREATED( %FUNCTION% )"),
        wxT("wxGridEditorCreatedEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnEditorCreated"),
        _("This handler is called when a cell editor is created."));

    /////////////////////////// Now the new ones with window id parameters

#if wxCHECK_VERSION(2, 5, 3)
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_CELL_LEFT_CLICK */,
        wxT("wxEVT_GRID_CMD_CELL_LEFT_CLICK"),
        wxT("EVT_GRID_CMD_CELL_LEFT_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%CellLeftClick"),
        _("This handler is called when the user left-clicks on a cell. The macro takes a window identifier in addition to the event handler function."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_CELL_RIGHT_CLICK */,
        wxT("wxEVT_GRID_CMD_CELL_RIGHT_CLICK"),
        wxT("EVT_GRID_CMD_CELL_RIGHT_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%CellRightClick"),
        _("This handler is called when the user right-clicks on a cell. The macro takes a window identifier in addition to the event handler function."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_CELL_LEFT_DCLICK */,
        wxT("wxEVT_GRID_CMD_CELL_LEFT_DCLICK"),
        wxT("EVT_GRID_CMD_CELL_LEFT_DCLICK( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%LeftDClick"),
        _("This handler is called when the user double left-clicks on a cell. The macro takes a window identifier in addition to the event handler function."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_CELL_RIGHT_DCLICK */,
        wxT("wxEVT_GRID_CMD_CELL_RIGHT_DCLICK"),
        wxT("EVT_GRID_CMD_CELL_RIGHT_DCLICK( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%RightDClick"),
        _("This handler is called when the user right double-clicks on a cell. The macro takes a window identifier in addition to the event handler function."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_LABEL_LEFT_CLICK */,
        wxT("wxEVT_GRID_CMD_LABEL_LEFT_CLICK"),
        wxT("EVT_GRID_CMD_LABEL_LEFT_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%LabelLeftClick"),
        _("This handler is called when the user left-clicks on a label. The macro takes a window identifier in addition to the event handler function."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_LABEL_RIGHT_CLICK */,
        wxT("wxEVT_GRID_CMD_LABEL_RIGHT_CLICK"),
        wxT("EVT_GRID_CMD_LABEL_RIGHT_CLICK( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%LabelRightClick"),
        _("This handler is called when the user right-clicks on a label. The macro takes a window identifier in addition to the event handler function."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_LABEL_LEFT_DCLICK */,
        wxT("wxEVT_GRID_CMD_LABEL_LEFT_DCLICK"),
        wxT("EVT_GRID_CMD_LABEL_LEFT_DCLICK( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%LabelLeftDClick"),
        _("This handler is called when the user left double-clicks on a label. The macro takes a window identifier in addition to the event handler function."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_LABEL_RIGHT_DCLICK */,
        wxT("wxEVT_GRID_CMD_LABEL_RIGHT_DCLICK"),
        wxT("EVT_GRID_CMD_LABEL_RIGHT_DCLICK( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%LabelRightDClick"),
        _("This handler is called when the user right double-clicks on a label. The macro takes a window identifier in addition to the event handler function."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_CELL_CHANGE */,
        wxT("wxEVT_GRID_CMD_CELL_CHANGE"),
        wxT("EVT_GRID_CMD_CELL_CHANGE( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%CellChange"),
        _("This handler is called when the user has changed data in a cell. The macro takes a window identifier in addition to the event handler function. Deprecated from wxWidgets 2.9 in favour of EVT_GRID_CMD_CELL_CHANGED."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_CELL_CHANGED */,
        wxT("wxEVT_GRID_CMD_CELL_CHANGED"),
        wxT("EVT_GRID_CMD_CELL_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%CellChanged"),
        _("This handler is called when the user has changed data in a cell. The macro takes a window identifier in addition to the event handler function. Only available from wxWidgets 2.9."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_CELL_CHANGING */,
        wxT("wxEVT_GRID_CMD_CELL_CHANGING"),
        wxT("EVT_GRID_CMD_CELL_CHANGING( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%CellChange"),
        _("This handler is called when the user is about to change the data in a cell. The macro takes a window identifier in addition to the event handler function. Only available from wxWidgets 2.9."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_SELECT_CELL */,
        wxT("wxEVT_GRID_CMD_SELECT_CELL"),
        wxT("EVT_GRID_CMD_SELECT_CELL( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%SelectCell"),
        _("This handler is called when the user selects a cell. The macro takes a window identifier in addition to the event handler function."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_EDITOR_HIDDEN */,
        wxT("wxEVT_GRID_CMD_EDITOR_HIDDEN"),
        wxT("EVT_GRID_CMD_EDITOR_HIDDEN( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%EditorHidden"),
        _("This handler is called when the editor for a cell is hidden. The macro takes a window identifier in addition to the event handler function."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_EDITOR_SHOWN */,
        wxT("wxEVT_GRID_CMD_EDITOR_SHOWN"),
        wxT("EVT_GRID_CMD_EDITOR_SHOWN( %ID%, %FUNCTION% )"),
        wxT("wxGridEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%EditorShown"),
        _("This handler is called when the editor for a cell is shown. The macro takes a window identifier in addition to the event handler function."));

    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_COL_SIZE */,
        wxT("wxEVT_GRID_CMD_COL_SIZE"),
        wxT("EVT_GRID_CMD_COL_SIZE( %ID%, %FUNCTION% )"),
        wxT("wxGridSizeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ColSize"),
        _("This handler is called when a column is resized. The macro takes a window identifier in addition to the event handler function."));
    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_ROW_SIZE */,
        wxT("wxEVT_GRID_CMD_ROW_SIZE"),
        wxT("EVT_GRID_CMD_ROW_SIZE( %ID%, %FUNCTION% )"),
        wxT("wxGridSizeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%RowSize"),
        _("This handler is called when a row is resized. The macro takes a window identifier in addition to the event handler function."));

    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_RANGE_SELECT */,
        wxT("wxEVT_GRID_CMD_RANGE_SELECT"),
        wxT("EVT_GRID_CMD_RANGE_SELECT( %ID%, %FUNCTION% )"),
        wxT("wxGridRangeSelectEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%RangeSelect"),
        _("This handler is called when the user selects a group of contiguous cells. The macro takes a window identifier in addition to the event handler function."));

    infos->AddInfo(
        0 /* wxEVT_GRID_CMD_EDITOR_CREATED */,
        wxT("wxEVT_GRID_CMD_EDITOR_CREATED"),
        wxT("EVT_GRID_CMD_EDITOR_CREATED( %ID%, %FUNCTION% )"),
        wxT("wxGridEditorCreatedEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%EditorCreated"),
        _("This handler is called when a cell editor is created. The macro takes a window identifier in addition to the event handler function."));
#endif

    wbPanelProxy::EnumerateEventHandlers(infos);
}

#if wbUSE_WIZARD

IMPLEMENT_DYNAMIC_CLASS(wbWizardProxy, wbDialogProxy)

/// Creates the element.
bool wbWizardProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    if (inEditor)
    {
        wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
        if (!dialogDoc)
            return false;
        wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
        if (!view)
            return false;
        
        wxWindow* parent = view->GetDialogScrolledWindow();
        if (parent)
        {
            long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
            long extraStyle = GetProperties().CombineStyles(wxT("window-style-ex"), GetTargetVersion());

            wxString caption = ExtractLabel(GetPropertyString(wxT("Title")));
            wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
            wxBitmap wizardBitmap;
            LoadBitmapOrResource(wizardBitmap, bitmapFilename, wxEmptyString /* wxT("wizard.png") */);

            wbWizard* wizard = new wbWizard;
            wizard->SetExtraStyle(extraStyle);
            wizard->Create(parent, -1, caption, wizardBitmap,
                wxDefaultPosition, style);
            wizard->SetProxy(this);
            m_window = wizard;
            view->GetDialogScrolledWindow()->SetDialogPanel(wizard);
            
            // Make the children, and use the first child
            // if any, to start the wizard.
            wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
            while (node)
            {
                wbProxy* proxy = (wbProxy*) node->GetData();
                proxy->CreateElements(inEditor);
                wbWizardPageProxy* pageProxy = wxDynamicCast(proxy, wbWizardPageProxy);
                if (pageProxy && pageProxy->GetWindow())
                    pageProxy->GetWindow()->Show(false);

                node = node->GetNext();
            }

            node = GetChildren().GetFirst();
            if (node)
            {
                wbWizardPageProxy* page = wxDynamicCast(node->GetData(), wbWizardPageProxy);
                if (page && page->GetWindow())
                    wizard->RunWizard((wbWizardPage*) page->GetWindow());
            }
            else
                wizard->RunWizard(NULL);

            PushMouseHandler(inEditor);
            ApplyProperties(false);
        }
    }
    else
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        long extraStyle = GetProperties().CombineStyles(wxT("window-style-ex"), GetTargetVersion());
        wxString caption = ExtractLabel(GetPropertyString(wxT("Title")));

        wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
        wxBitmap wizardBitmap;
        LoadBitmapOrResource(wizardBitmap, bitmapFilename, wxEmptyString /* wxT("wizard.png") */ );

        //wxWizard* wizard = new wxWizard;
        wxScrollingWizard* wizard = new wxScrollingWizard;
        wizard->SetExtraStyle(extraStyle);
        wizard->Create(NULL, -1, caption, wizardBitmap,
                wxDefaultPosition, style);
        m_window = wizard;

        ApplyProperties(false);
        
        // Make the children, and use the first child
        // if any, to start the wizard.
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWizardPageProxy* proxy = wxDynamicCast(node->GetData(), wbWizardPageProxy);
            if (proxy)
            {
                proxy->CreateElements(inEditor);
                
                // The following is unnecessary and in fact messes up splitter
                // layout in pages
#if 0
                proxy->Layout();
                wxWizardPageSimple* simplePage = wxDynamicCast(proxy->GetWindow(), wxWizardPageSimple);
                wizard->FitToPage(simplePage);
#endif
            }
            node = node->GetNext();
        }
        // Now chain the pages together
        node = GetChildren().GetFirst();
        while (node)
        {
            wbWizardPageProxy* proxy = wxDynamicCast(node->GetData(), wbWizardPageProxy);
            if (proxy)
            {
                wxWizardPageSimple* simplePage = wxDynamicCast(proxy->GetWindow(), wxWizardPageSimple);
                
                node = node->GetNext();
                
                if (node)
                {
                    wbWizardPageProxy* nextProxy = wxDynamicCast(node->GetData(), wbWizardPageProxy);
                    wxWizardPageSimple* nextSimplePage = wxDynamicCast(nextProxy->GetWindow(), wxWizardPageSimple);
                    
                    if (simplePage && nextSimplePage)
                        wxWizardPageSimple::Chain(simplePage, nextSimplePage);
                }
            }
            else
                node = node->GetNext();
        }

        // Apply tooltips
        wbApplyTooltips(this);
        
#if wbUSE_AUI_SUPPORT
        RecursiveAuiUpdate();
#endif

        node = GetChildren().GetFirst();
        if (node)
        {
            wbWizardPageProxy* page = wxDynamicCast(node->GetData(), wbWizardPageProxy);
            if (page && page->GetWindow())
                wizard->RunWizard((wxWizardPage*) page->GetWindow());
        }

        wizard->Destroy();
    }
    return (m_window != NULL);
}

/// Allows a proxy class to take action after
/// addition of a child
void wbWizardProxy::OnAddChild(wbProxy* proxy)
{
    wbWindowProxy* proxyChild = wxDynamicCast(proxy, wbWindowProxy);
    if (m_window && proxyChild)
    {
        if (m_window->IsKindOf(CLASSINFO(wxScrollingWizard)))
        {
            wxScrollingWizard* wizard = wxDynamicCast(m_window, wxScrollingWizard);
            proxyChild->CreateElement(false);
            wxWizardPage* wizardPage = wxDynamicCast(proxyChild->GetWindow(), wxWizardPage);
            if (wizardPage)
            {
                wizard->ShowPage(wizardPage, true);
            }
        }
        else
        {
            wbWizard* wizard = wxDynamicCast(m_window, wbWizard);
            proxyChild->CreateElement(true);
            wbWizardPage* wizardPage = wxDynamicCast(proxyChild->GetWindow(), wbWizardPage);
            if (wizardPage)
            {
                wizard->ShowPage(wizardPage, true);
            }
        }
    }
}
    
/// Allows a proxy class to take action after
/// removal of a child
void wbWizardProxy::OnRemoveChild(wbProxy* proxy, int WXUNUSED(flags))
{
    wbWizardPageProxy* pageProxy = wxDynamicCast(proxy, wbWizardPageProxy);
    wbWizard* wizard = wxDynamicCast(m_window, wbWizard);
    wbWizardPage* wizardPage = NULL;
    if (pageProxy)
        wizardPage = wxDynamicCast(pageProxy->GetWindow(), wbWizardPage);
    if (pageProxy && wizard && (!wizardPage || (wizard->GetCurrentPage() == wizardPage)))
        wizard->SetCurrentPage(NULL);
}

/// Allows a proxy class to take action after
/// recreation of a child
void wbWizardProxy::OnRecreateChild(wbProxy* WXUNUSED(proxy))
{
}

/// Allows a proxy class to take action after
/// a child has been shown in the editor
void wbWizardProxy::OnShowChild(wbProxy* proxy)
{
    wbWizardPageProxy* pageProxy = wxDynamicCast(proxy, wbWizardPageProxy);
    wbWizard* wizard = wxDynamicCast(m_window, wbWizard);
    if (wizard && pageProxy)
        wizard->ShowPage(wxDynamicCast(pageProxy->GetWindow(), wbWizardPage), true);
}

/// Called when updating the whole layout:
/// different proxies have different ways
/// of laying themselves out.
void wbWizardProxy::DoLayout()
{
    // Should no longer be called; see Layout below
#if 0
    if (GetWindow())
    {
        wbWizard* fakeWizard = wxDynamicCast(GetWindow(), wbWizard);
        wxWizard* realWizard = wxDynamicCast(GetWindow(), wxWizard);

        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWizardPageProxy* child = wxDynamicCast(node->GetData(), wbWizardPageProxy);

            if (child && child->GetWindow())
            {
//                child->DoLayout();

                if (child->GetPropertyBool(wxT("Fit to content")))
                {
                    if (fakeWizard)
                        fakeWizard->FitToPage(wxDynamicCast(child->GetWindow(), wbWizardPage));
                    else if (realWizard)
                        realWizard->FitToPage(wxDynamicCast(child->GetWindow(), wxWizardPage));
                }
            }

            node = node->GetNext();
        }
    }
#endif
}

/// The overall layout: override to stop pages being
/// shrunk to fit; but they should still be laid out internally
void wbWizardProxy::Layout()
{
    if (GetWindow())
    {
        wxInvalidateBestSizes(GetWindow());

        wbWizard* fakeWizard = wxDynamicCast(GetWindow(), wbWizard);
        wxScrollingWizard* realWizard = wxDynamicCast(GetWindow(), wxScrollingWizard);

        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWizardPageProxy* child = wxDynamicCast(node->GetData(), wbWizardPageProxy);

            if (child && child->GetWindow())
            {
                // if (child->GetPropertyBool(wxT("Fit to content")))
                {
                    if (fakeWizard)
                    {
                        fakeWizard->FitToPage(wxDynamicCast(child->GetWindow(), wbWizardPage));
#if 0
                        child->Layout();
#else
                        child->GetWindow()->Layout();

                        // Recurse on children explicitly, to avoid
                        // fitting the panel to its content again
                        wxObjectList::compatibility_iterator node = child->GetChildren().GetFirst();
                        while (node)
                        {
                            wbProxy* child2 = (wbProxy*) node->GetData();
                            child2->Layout();
                            node = node->GetNext();
                        }
#endif
                    }
                    else if (realWizard)
                    {
                        realWizard->FitToPage(wxDynamicCast(child->GetWindow(), wxWizardPage));
                        child->GetWindow()->Layout();
                    }
                }
            }

            node = node->GetNext();
        }
        // Sash positions can be incorrectly set during initial sizing
        SetSashPositions();
    }
}


/// Adds properties.
void wbWizardProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_WIZARD"), wxT("Id name")), wxT("identifier")));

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
            wxVariant(wxT("Wizard"), wxT("Class"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The base class of the window - enter wxWizard or a custom class name, defined separately."),
            wxVariant(wxT("wxWizard"), wxT("Base class"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The C++ implementation filename for the class, for example mydialog.cpp."),
            wxVariant(wxT(""), wxT("Implementation filename")),
            wxT("filename")));  
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The C++ header filename for the class, for example mydialog.h."),
            wxVariant(wxT(""), wxT("Header filename")),
            wxT("filename")));  
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The XRC filename for the class, for example mydialog.xrc."),
            wxVariant(wxT(""), wxT("XRC filename")),
            wxT("filename")));
    }

    GetProperties().AddProperty(
        new wbProperty(
        _("The dialog caption."),
        wxVariant(wxT("Dialog"), wxT("Title")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The wizard image file."),
        wxVariant(wxT("wizard.png"), wxT("Bitmap")),
        wxT("image") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to centre the dialog."),
        wxVariant((bool) true, wxT("Centre"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The dialog icon. On Windows, this should contain 16x16 and/or 32x32 icons."),
        wxVariant(wxT(""), wxT("Icon")),
        wxT("image")));

#if !wbUSE_EVENT_EDITOR
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate an event handler for this window."),
        wxVariant((bool) false, wxT("Event handler"))));
#endif

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to use dialog units (based on the default font) for size and position values."),
        wxVariant((bool) false, wxT("Dialog units"))));

 /*

  GetProperties().AddProperty(
        new wbProperty(
        _("Check to create a wxNotebookSizer for this notebook control, if you wish the notebook to reflect the maximum page size. If checked, you must provide sizers for your child pages, or the layout will not work."),
        wxVariant((bool) false, wxT("Notebook sizer")),
        wxT("") // editor
        ));
*/
    AddHelpProperties();
    AddVisualProperties();
    AddDataExchangeManagerProperties();

    AddEventSourcesProperty();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies the default dialog style, which may be different on different platforms."),
            wxVariant((bool) true, wxT("wxDEFAULT_DIALOG_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDEFAULT_DIALOG_STYLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Adds a caption to the dialog."),
            wxVariant((bool) true, wxT("wxCAPTION")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCAPTION));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Adds a resize border. Under Windows, the border will look the same but the dialog will be resizeable."),
            wxVariant((bool) true, wxT("wxRESIZE_BORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxRESIZE_BORDER));
#if 0        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays a thick frame around the dialog."),
            wxVariant((bool) false, wxT("wxTHICK_FRAME")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTHICK_FRAME));
#endif
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays a system menu."),
            wxVariant((bool) true, wxT("wxSYSTEM_MENU")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSYSTEM_MENU));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog stays on top of other windows (Windows only)."),
            wxVariant((bool) false, wxT("wxSTAY_ON_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSTAY_ON_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("By default, a dialog created with a NULL parent window will be given the application's top level window as parent. Use this style to prevent this from happening and create an orphan dialog. This is not recommended for modal dialogs."),
            wxVariant((bool) false, wxT("wxDIALOG_NO_PARENT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIALOG_NO_PARENT));
        
        // Not in earlier versions of wxWidgets
#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif
        
        wbProperty* closeBoxProperty = GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a close box on the window. wxWidgets 2.5.0 and above."),
            wxVariant((bool) true, wxT("wxCLOSE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCLOSE_BOX));
        closeBoxProperty->SetMinMaxVersion(wxT("2.5.0"), wxT(""));
        
        wbProperty* maxBoxProperty = GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a maximize box on the window. wxWidgets 2.5.0 and above."),
            wxVariant((bool) false, wxT("wxMAXIMIZE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxMAXIMIZE_BOX));
        maxBoxProperty->SetMinMaxVersion(wxT("2.4.0"), wxT(""));
        
        wbProperty* minBoxProperty = GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a minimize box on the window. wxWidgets 2.5.0 and above."),
            wxVariant((bool) false, wxT("wxMINIMIZE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxMINIMIZE_BOX));
        minBoxProperty->SetMinMaxVersion(wxT("2.4.0"), wxT(""));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN,
            wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxWS_EX_TRANSIENT);

        GetProperties().AddProperty(
            new wbProperty(
            _("Under Windows, puts a query button on the caption. When pressed, Windows will go into a context-sensitive help mode and wxWidgets will send a wxEVT_HELP event if the user clicked on an application window. Note that this is an extended style and must be set by calling SetExtraStyle before Create is called (two-step construction)."),
            wxVariant((bool) false, wxT("wxDIALOG_EX_CONTEXTHELP")),
            wxT(""), // editor
            wxT("window-style-ex"), // group name
            wxT(""), // exclusivity group name
            wxDIALOG_EX_CONTEXTHELP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Show a help button on the wizard."),
            wxVariant((bool) true, wxT("wxWIZARD_EX_HELPBUTTON")),
            wxT(""), // editor
            wxT("window-style-ex"), // group name
            wxT(""), // exclusivity group name
            wxWIZARD_EX_HELPBUTTON));
    }

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(400, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(300, wbTO_DIALOG, parent), false);
    SetPropertyBool(wxT("wxWS_EX_BLOCK_EVENTS"), true, false);
}

/// Returns the names of all translatable properties in this proxy.
void wbWizardProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbWindowProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Title"));
}

/// Called when the user has changed a property.
wbApplyValue wbWizardProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wbWizard* wizard = wxDynamicCast(m_window,wbWizard);

    wxString name(prop->GetName());
    if (wizard)
    {
        if (name == _T("Class") || name == _T("Base class"))
        {
            // Queue up a name change to apply to the
            // code.
            if (prop->GetVariant() != oldValue)
            {
                wxString className;
                // If the base class name, we also want to store the class name so we can
                // construct suitable search strings.
                if (name == _T("Base class"))
                {
                    className = GetProperties().FindPropertyValueString(wxT("Class"));
                }
                wbCodeChange* codeChange = new wbCodeChange(this, *prop, oldValue, className);
                FindTopLevelProxy()->GetDocument()->AddCodeChange(codeChange);
            }
            return wbOK;
        }
        else if (name == wxT("wxWIZARD_EX_HELPBUTTON"))
        {
            long oldExtraStyle = wizard->GetExtraStyle();
            if (prop->GetVariant().GetBool())
            {
                oldExtraStyle |= wxWIZARD_EX_HELPBUTTON;
            }
            else
            {
                oldExtraStyle &= ~wxWIZARD_EX_HELPBUTTON;
            }
            if (oldExtraStyle != wizard->GetExtraStyle())
            {
                wizard->SetExtraStyle(oldExtraStyle);
                wizard->ClearControls();
                wizard->DoCreateControls();
            }
        }
        else if (name == wxT("Bitmap"))
        {
            wxBitmap bitmap;
            wxString filename(prop->GetValue());
            if (recreate && IsVisibleForPlatform())
            {
                if (LoadBitmapOrResource(bitmap, filename, wxEmptyString /* wxT("wizard.png") */ ))
                {
                }
                wizard->SetBitmap(bitmap);
                wizard->ClearControls();
                wizard->DoCreateControls();
            }
            return wbOK;
        }
        else if ( name == wxT("Id name") )
        {
            wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
            return wbOK;
        }
        else if (name == _T("Icon"))
        {
            if (m_window && !prop->GetValue().IsEmpty())
            {
                wxScrollingWizard* w = wxDynamicCast(m_window, wxScrollingWizard);
                if (w)
                {
                    wxIcon icon;
                    if (!LoadIconOrResource(icon, prop->GetValue()))
                        icon = wxIcon(noicon16x16_xpm);
                    if (icon.Ok())
                        w->SetIcon(icon);
                }
            }
            return wbOK;
        }
        else if ( name == wxT("Dialog units") )
        {
            return wbDialogProxy::ApplyProperty(prop, oldValue, recreate);
        }
    }
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    return wbUNKNOWN;
}

/// Generate a constructor for this element
wxString wbWizardProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
{
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString caption = GetPropertyString(wxT("Title"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());

    // wbDialogModuleClientData* clientData = GetClientData();

    // Use symbols in the declaration rather than action
    // values so they can be replaced in the defines block
    wxString baseSymbolName = MakeIdentifier(className);
    wxString idSymbol = baseSymbolName + wxT("_IDNAME");
    //wxString positionSymbol = baseSymbolName + wxT("_POSITION");
    wxString positionSymbol = wxT("wxDefaultPosition");

    wxString str;
    if (isDeclaration)
    {
        // str << wxT("\t/// Constructors\n");
        str << InstantiateFunctionDeclTemplate(wxT("Constructors"));

        // 2-step constructor
        str << wxT("\t") << className << wxT("();\n");

        // 1-step constructor
        str << wxT("\t") << className;
        str << wxT("( wxWindow* parent, wxWindowID id = ") << idSymbol << wxT(", ");
        str << wxT("const wxPoint& pos = ") << positionSymbol << wxT(" );\n\n");

        // str << wxT("\t/// Creation\n");
        str << InstantiateFunctionDeclTemplate(wxT("Creation"));

        str << wxT("\tbool Create( wxWindow* parent, wxWindowID id = ") << idSymbol << wxT(", ");
        str << wxT("const wxPoint& pos = ") << positionSymbol << wxT(" );\n\n");
    }
    else
    {
        // str << wxT("/*!\n * ") << className << wxT(" constructors\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" constructors"));

        // Default ctor
        str << className << wxT("::") << className << wxT("()\n");
        str << wxT("{\n");
        str << wxT("\tInit();\n");
        str << wxT("}\n\n");
        
        // Creating ctor
        str << className << wxT("::") << className;
        str << wxT("( wxWindow* parent, wxWindowID id, const wxPoint& pos )\n");
        str << wxT("{\n");
        str << wxT("\tInit();\n");
        str << wxT("\tCreate(parent, id, pos);\n");
        str << wxT("}\n\n");

        // Create

        // str << wxT("/*!\n * ") << className << wxT(" creator\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" creator"));
        
        str << wxT("bool") << functionTypeWhiteSpace << className << wxT("::Create") ;
        str << wxT("( wxWindow* parent, wxWindowID id, const wxPoint& pos )\n");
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
void wbWizardProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString caption = GetPropertyString(wxT("Title"));
    wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());

    // wbDialogModuleClientData* clientData = GetClientData();

    if (!exStyleList.IsEmpty())
        // str << wxT("\tSetExtraStyle(GetExtraStyle()|") << exStyleList << wxT(");\n");
        str << wxT("\tSetExtraStyle(") << exStyleList << wxT(");\n");
    
    if (genStyle & wbCODE_CPP)
    {
        str << wxT("\twxBitmap wizardBitmap(") << GenerateBitmapAssignment(bitmapFilename, NULL, true) << wxT(");\n");

        wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
        if (styleList.IsEmpty())
            styleList = wxT("0");
        str << wxT("\t") << baseClassName << wxT("::Create( parent, id, ") << GenerateQuotedString(caption) << wxT(", wizardBitmap, pos");
        if (styleList.IsEmpty() || styleList == wxT("wxDEFAULT_DIALOG_STYLE"))
        {
            str << wxT(" );\n\n");
        }
        else
        {
            wxString version = GetTargetVersion();

            if (wbVersionGe(version, wxT("2.5.0")))
                str << wxT(", ") << styleList << wxT(" );\n\n");
            else
                str << wxT(");\n\n");
        }
    }
    else
        str << wxT("\tSetParent(parent);\n");
    str << wxT("\tCreateControls();\n");
    
    str << GenerateCPPCodeWindowName(wxEmptyString);

    wxString iconFilename = GetPropertyString(wxT("Icon"));
    if (!iconFilename.IsEmpty())
    {
        str << wxT("\tSetIcon(") << GenerateBitmapAssignment(iconFilename, NULL, false) << wxT(");\n");
    }

    if (HasNestedSplitters())
    {
        str << wxT("\n");
        GenerateSetSashPositions(str, genStyle);
    }
/*
    if (GetPropertyBool(wxT("Centre")))
        str << wxT("\tCentre();\n");
*/
}

/// Generate custom #defines such as SYMBOL_MYDIALOG_STYLE
wxString wbWizardProxy::GenerateCustomDefines()
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseName = MakeIdentifier(className);

    wxString idName = GetPropertyString(wxT("Id name"));
//    wxString posStr = MakePosition(wxEmptyString);

    wxString str;
    str << wxT("#define ") << baseName << wxT("_IDNAME ") << idName << wxT("\n");
//    str << wxT("#define ") << baseName << wxT("_POSITION ") << posStr << wxT("\n");

    return str;
}

/// Generate C++ code for this element.
wxString wbWizardProxy::GenerateCPPCode(int codeStyle)
{
    return wxEmptyString;
}

/// Generate C++ code for CreateControls() for this element.
wxString wbWizardProxy::GenerateCPPCreateControls(int codeStyle)
{
    wxString str;
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    str << dialogModule->GenerateIntrusiveCodeComment(wbDIALOGBLOCKS_COMMENT_CODE);

    wxString thisVariable = GetIdentifier();
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());
    wxString caption = GetPropertyString(wxT("Title"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString targetVersion = GetTargetVersion();
    //if (codeStyle & wbCODE_XRC)
    //    idName = MakeXRCId(idName);

    if (codeStyle & wbCODE_XRC)
    {
        str << wxT("\tif (!");
        str << wxT("wxXmlResource::Get()->LoadObject(this, GetParent(), wxT(\"");
        str << idName << wxT("\"), wxT(\"wxWizard\")");
        str << wxT("))\n\t\twxLogError(wxT(\"Missing wxXmlResource::Get()->Load() in OnInit()?\"));\n");
        
        // Have to explicitly add pages to page area sizer
        if (targetVersion == wxT("<Any>") || !wbVersionGt(wxT("2.6.0"), targetVersion))
        {
            str << wxT("\n");
            str << wxT("\tfor (wxWindowList::Node* node = GetChildren().GetFirst(); node; node = node->GetNext())\n");
            str << wxT("\t{\n");
            str << wxT("\t\twxWizardPage* page = wxDynamicCast(node->GetData(), wxWizardPage);\n");
            str << wxT("\t\tif (page)\n");
            str << wxT("\t\t\tGetPageAreaSizer()->Add(page);\n");
            str << wxT("\t}\n\n");
        }
    }
    else
    {
        str << wxT("\t") << className << wxT("* ") << thisVariable << wxT(" = this;\n\n");
        
        // Create child elements if we have any
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWizardPageProxy *child = wxDynamicCast(node->GetData(), wbWizardPageProxy);
            if (child)
            {
                // This recurses
                str << child->GenerateCPPCodeRecursively(codeStyle);
                
                if (child->GetPropertyBool(wxT("Fit to content")))
                {
                    str << child->GeneratePlatformConditionStart(false);

                    if (targetVersion != wxT("<Any>") && wbVersionGt(wxT("2.6.0"), targetVersion))
                    {
                        // Old-style code generation
                        str << wxT("\t") << thisVariable << wxT("->FitToPage(") << child->GetIdentifierOrMember() << wxT(");\n");
                    }
                    else
                    {
                        // New-style code generation
                        str << wxT("\t") << thisVariable << wxT("->GetPageAreaSizer()->Add(") << child->GetIdentifierOrMember() << wxT(");\n");
                    }

                    str << child->GeneratePlatformConditionEnd(false);
                }
                wbAddBlankLine(str);
            }
            node = node->GetNext();
        }
        // Chain any simple pages together
        node = GetChildren().GetFirst();
        str << wxT("\twxWizardPageSimple* lastPage = NULL;\n");
        while (node)
        {
            wbWizardPageProxy *child = wxDynamicCast(node->GetData(), wbWizardPageProxy);
            if (child)
            {
                str << child->GeneratePlatformConditionStart(false);

                if (child->GetPropertyString(wxT("Window kind")) == wxT("wxWizardPageSimple"))
                {
                    wxString childVar = child->GetIdentifierOrMember();
                    str << wxT("\tif (lastPage)\n");
                    str << wxT("\t\twxWizardPageSimple::Chain(lastPage, ") << childVar << wxT(");\n");
                    str << wxT("\tlastPage = ") << childVar << wxT(";\n");
                }

                str << child->GeneratePlatformConditionEnd(false);
            }
            node = node->GetNext();
        }
        str << GenerateCPPCodeHelpText(false, true);
        str << GenerateColourSetting(wxT("this"));
    }

    return str;
}

/// Generate a member function for this element
wxString wbWizardProxy::GenerateMemberFunction(bool onlyIfDoesNotExist, wbSourceFile* sourceFile)
{
    bool includeIt = true;
    wxString str;
    wxString className = GetPropertyString(wxT("Class"));

    // Don't add the event handler if it already exists
    if (onlyIfDoesNotExist && sourceFile)
    {
        int line;
        wxString searchFor1 = wxT("void*") + className + wxT("::Run()*");
        wxString searchFor2 = wxT("bool*") + className + wxT("::Run()*");
        if (sourceFile->FindTextInSource(searchFor1, line) || sourceFile->FindTextInSource(searchFor2, line))
            includeIt = false;
    }
    
    if (includeIt)
    {
        wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());

        wxString targetVersion = GetTargetVersion();
        // str << wxT("/*!\n * Runs the wizard.\n */\n\n");
        str << InstantiateFunctionImplTemplate(wxT("Runs the wizard."));
        str << wxT("bool") << functionTypeWhiteSpace << className << wxT("::Run()\n");
        str << wxT("{\n");
        // str << wxT("\twxWizardPage* startPage = NULL;\n");
        if (targetVersion != wxT("<Any>") && wbVersionGt(wxT("2.6.0"), targetVersion))
            str << wxT("\twxWindowListNode* node ");
        else
            str << wxT("\twxWindowList::compatibility_iterator node ");
        str << wxT("= GetChildren().GetFirst();\n");
        str << wxT("\twhile (node)\n");
        str << wxT("\t{\n");
        str << wxT("\t\twxWizardPage* startPage = wxDynamicCast(node->GetData(), wxWizardPage);\n");
        str << wxT("\t\tif (startPage) return RunWizard(startPage);\n");
        str << wxT("\t\tnode = node->GetNext();\n");
        str << wxT("\t}\n");
        str << wxT("\treturn false;\n");
        str << wxT("}\n\n");
    }
    return str;
}

/// Generate a member function declaration
wxString wbWizardProxy::GenerateMemberFunctionDeclaration()
{
    wxString str = wbWindowProxy::GenerateMemberFunctionDeclaration();

    // str << wxT("\t/// Runs the wizard.\n");
    str << InstantiateFunctionDeclTemplate(wxT("Runs the wizard"));
    str << wxT("\tbool Run();\n\n");
    return str;
}

/// Make an English description of the control or sizer.
wxString wbWizardProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxWizard");
    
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

/// Preview this top-level proxy.
bool wbWizardProxy::Preview(wxWindow* parent, bool prototypeMode)
{
    if (GetChildren().GetCount() == 0)
    {
        wxMessageBox(_("You need to add some pages before previewing the wizard."), _("Wizard Preview"), wxICON_INFORMATION|wxOK, parent);
        return false;
    }

    wbWindowProxy* proxy = new wbStandaloneWizardProxy;

    proxy->SetDocument(GetDocument());
    proxy->CreateBasic(NULL);

    // wbSizerProxy* sizerProxy = FindTopLevelSizerProxy();
    wbProxy* topProxy = FindTopLevelProxy();
    wxObjectList::compatibility_iterator node = topProxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        wbProxy* clonedHierarchy = childProxy->DeepClone();
        proxy->AddChild(clonedHierarchy);
        
        node = node->GetNext();
    }
    
    // Copy the top-level properties
    proxy->CopyObject(* topProxy);

    // Now we have a copy of the hierarchy, but with a
    // standalone dialog proxy at the top.
    // This shows the wizard modally.

    proxy->CreateElements(false);

    // Make sure we don't NULL the proxy pointer
    // in the document.
    proxy->NullDocuments();
    proxy->DestroyElements();
    proxy->Destroy();
    
    return true;
}

/// Returns all the image filenames referenced by this object.
void wbWizardProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
#if 0
    bool useXRC = GetUseXRC();
    if (useXRC)
        return;
#endif

    if (imageType & wbIMAGE_BITMAP)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
        wbAddNonDuplicateString(filenames, bitmapFilename);
    }
    if (imageType & wbIMAGE_ICON)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Icon"));
        wbAddNonDuplicateString(filenames, bitmapFilename);
    }
}

void wbWizardProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_WIZARD_PAGE_CHANGED,
        wxT("wxEVT_WIZARD_PAGE_CHANGED"),
        wxT("EVT_WIZARD_PAGE_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxWizardEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanged"),
        _("This handler is called when the page has just changed."));
    infos->AddInfo(
        wxEVT_WIZARD_PAGE_CHANGING,
        wxT("wxEVT_WIZARD_PAGE_CHANGING"),
        wxT("EVT_WIZARD_PAGE_CHANGING( %ID%, %FUNCTION% )"),
        wxT("wxWizardEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanging"),
        _("This handler is called when the page is about to change. This can be vetoed with Veto()."));
    infos->AddInfo(
        wxEVT_WIZARD_CANCEL,
        wxT("wxEVT_WIZARD_CANCEL"),
        wxT("EVT_WIZARD_CANCEL( %ID%, %FUNCTION% )"),
        wxT("wxWizardEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Cancel"),
        _("This handler is called when the user is attempting to cancel the wizard. This can be vetoed with Veto()."));
    infos->AddInfo(
        wxEVT_WIZARD_FINISHED,
        wxT("wxEVT_WIZARD_FINISHED"),
        wxT("EVT_WIZARD_FINISHED( %ID%, %FUNCTION% )"),
        wxT("wxWizardEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Finished"),
        _("This handler is called when the user clicked on the Finish button."));
    infos->AddInfo(
        wxEVT_WIZARD_HELP,
        wxT("wxEVT_WIZARD_HELP"),
        wxT("EVT_WIZARD_HELP( %ID%, %FUNCTION% )"),
        wxT("wxWizardEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Help"),
        _("This handler is called when the clicks on the Help button."));
    infos->AddInfo(
        wxEVT_INIT_DIALOG,
        wxT("wxEVT_INIT_DIALOG"),
        wxT("EVT_INIT_DIALOG( %FUNCTION% )"),
        wxT("wxInitDialogEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnInitDialog"),
        _("This handler is called after creation to initialise the dialog. The default handler calls TransferDataToWindow."),
        wbEVENT_STYLE_NOT_COMMAND);

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}


IMPLEMENT_DYNAMIC_CLASS(wbStandaloneWizardProxy, wbWizardProxy)

/// Creates the window.
bool wbStandaloneWizardProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    return wbWizardProxy::CreateElement(false);
}

/// Destroys the window
bool wbStandaloneWizardProxy::DestroyElement()
{
    wbWindowProxy::DestroyElement();

    return true;
}

/// Called when the user has changed a property.
wbApplyValue wbStandaloneWizardProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
//    return wbWindowProxy::ApplyProperty(prop, oldValue, false);
    return wbWizardProxy::ApplyProperty(prop, oldValue, false);
}

IMPLEMENT_DYNAMIC_CLASS(wbWizardPageProxy, wbPanelProxy)

/// Do initialisation after first creation of element
void wbWizardPageProxy::Initialize()
{
    ReallocateNewWindowNamesAndIds(wbALLOCATE_ID_NAME|wbALLOCATE_ID_VALUE /*|wbALLOCATE_GLOBALLY */);
    AllocateNewClassName(wxT("WizardPage"));
    UpdateTreeItem();
}

/// Get the C++ base class name
wxString wbWizardPageProxy::GetCPPBaseClassName()
{
    return GetPropertyString(wxT("Base class"));
}

/// Generate a constructor for this element
wxString wbWizardPageProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
{
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());
    wxString str;
    if (isDeclaration)
    {
        // Two constructors, default and creator
        // str << wxT("\t/// Constructors\n");
        str << InstantiateFunctionDeclTemplate(wxT("Constructors"));
        str << wxT("\t") << className << wxT("();\n\n");
        str << wxT("\t") << className << wxT("( wxWizard* parent );\n\n");
        // str << wxT("\t/// Creation\n");
        str << InstantiateFunctionDeclTemplate(wxT("Creation"));
        str << wxT("\tbool Create( wxWizard* parent );\n\n");
    }
    else
    {
        // str << wxT("/*!\n * ") << className << wxT(" constructors\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" constructors"));
        
        str << className << wxT("::") << className << wxT("()\n");
        str << wxT("{\n");
        str << wxT("\tInit();\n");
        str << wxT("}\n\n");
        
        str << className << wxT("::") << className;
        str << wxT("( wxWizard* parent )\n");
        str << wxT("{\n");
        str << wxT("\tInit();\n");
        str << wxT("\tCreate( parent );\n");
        str << wxT("}\n\n");

        // str << wxT("/*!\n * ") << className << wxT(" creator\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" creator"));
        
        str << wxT("bool") << functionTypeWhiteSpace << className << wxT("::Create") ;
        str << wxT("( wxWizard* parent )\n");
        str << wxT("{\n");
        str << wbBEGIN_SPECIAL_COMMENT << wxT(" ") << className << wxT(" creation\n");       
        GenerateCreationDetails(str, genStyle);
        str << wbEND_SPECIAL_COMMENT << wxT(" ") << className << wxT(" creation\n");

        str << wxT("\treturn true;\n");

        str << wxT("}\n\n");
    }
    return str;
}

/// Generate e.g. call to Create() in ctor
void wbWizardPageProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString windowKind = GetPropertyString(wxT("Window kind"));
    wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());
    // wbDialogModuleClientData* clientData = GetClientData();

    if (!exStyleList.IsEmpty())
        str << wxT("\tSetExtraStyle(") << exStyleList << wxT(");\n");
    
    if (genStyle & wbCODE_CPP)
    {
        str << wxT("\twxBitmap wizardBitmap(") << GenerateBitmapAssignment(bitmapFilename, NULL, true) << wxT(");\n");
        
        if (windowKind == wxT("wxWizardPage"))
            str << wxT("\t") << baseClassName << wxT("::Create( parent, wizardBitmap );\n\n");
        else if (windowKind == wxT("wxWizardPageSimple"))
            str << wxT("\t") << baseClassName << wxT("::Create( parent, NULL, NULL, wizardBitmap );\n\n");
        else
            str << wxT("\t") << baseClassName << wxT("::Create( parent, wizardBitmap );\n\n");

        str << wxT("\tCreateControls();\n");
        str << GenerateCPPCodeWindowName(wxEmptyString);

        if (HasTopLevelSizer() && (GetPropertyBool(wxT("Fit to content")) ||
            GetPropertyBool(wxT("wxADJUST_MINSIZE"))))
        {
            str << wxT("\tif (GetSizer())\n");
            str << wxT("\t\tGetSizer()->Fit(this);\n");
        }        
    }
    else
    {
        str << wxT("\tCreateControls();\n");
        // str << wxT("\tSetParent(parent);\n");
    }

}

/// Creates the element.
bool wbWizardPageProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wbWizardProxy* wizardProxy = wxDynamicCast(GetParent(), wbWizardProxy);
    wxASSERT( wizardProxy != NULL );

	if (!wizardProxy)
		return false;

    wxScrollingWizard* wizardParent = wxDynamicCast(wizardProxy->GetWindow(), wxScrollingWizard);
    wbWizard* fakeWizardParent = wxDynamicCast(wizardProxy->GetWindow(), wbWizard);
    if (wizardParent)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
        wxBitmap wizardBitmap;
        LoadBitmapOrResource(wizardBitmap, bitmapFilename, wxEmptyString /* wxT("wizard.png") */);
        wxWizardPageSimple* wizardPage = new wxWizardPageSimple(wizardParent, NULL, NULL, wizardBitmap);
        m_window = wizardPage;

        wizardParent->GetPageAreaSizer()->Add(wizardPage);

        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    if (fakeWizardParent)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
        wxBitmap wizardBitmap;
        LoadBitmapOrResource(wizardBitmap, bitmapFilename, wxEmptyString /* wxT("wizard.png") */);
        wbWizardPageSimple* wizardPage = new wbWizardPageSimple(this, fakeWizardParent, NULL, NULL, wizardBitmap);
        m_window = wizardPage;

        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }

    return (m_window != NULL);
}

/// Allows a proxy class to take action after
/// addition of a child
void wbWizardPageProxy::OnAddChild(wbProxy* proxy)
{
}

/// Allows a proxy class to take action after
/// removal of a child
void wbWizardPageProxy::OnRemoveChild(wbProxy* WXUNUSED(proxy), int WXUNUSED(flags))
{
}

/// Allows a proxy class to take action after
/// recreation of a child
void wbWizardPageProxy::OnRecreateChild(wbProxy* WXUNUSED(proxy))
{
}

/// Adds properties.
void wbWizardPageProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_WIZARDPAGE"), wxT("Id name")), wxT("identifier")));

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
            wxVariant(wxT("WizardPage"), wxT("Class"))));
        
        wbProperty* prop = new wbProperty(
            _("The base class of the window. If wxWizardPageSimple, you can use wxWizardPageSimple::Chain() to order the pages. If wxWizardPage, you must override GetPrev() and GetNext()."),
            wxVariant(wxT("wxWizardPageSimple"), wxT("Base class")),
            wxT("editablechoice") // editor
            );
        
        wxArrayString hChoices;
        hChoices.Add(wxT("wxWizardPageSimple"));
        hChoices.Add(wxT("wxWizardPage"));
        prop->SetChoices(hChoices);
        GetProperties().AddProperty(prop);
        
        prop = new wbProperty(
            _("The type of window - wxWizardPageSimple or wxWizardPage. DialogBlocks determines the appropriate parameter list from this setting."),
            wxVariant(wxT("wxWizardPageSimple"), wxT("Window kind")),
            wxT("choice") // editor
            );
        
        wxArrayString hChoices2;
        hChoices2.Add(wxT("wxWizardPageSimple"));
        hChoices2.Add(wxT("wxWizardPage"));
        prop->SetChoices(hChoices2);
        
        GetProperties().AddProperty(prop);
        
        AddSeparateFileProperties();
    }
    
    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_thePage. Leave blank if you don't need a member variable for this control."),
        wxVariant(wxT(""), wxT("Member variable name"))));

#if !wbUSE_EVENT_EDITOR
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate a EVT_WIZARD_PAGE_CHANGING event handler for this window."),
        wxVariant((bool) false, wxT("Event handler"))));
#endif

    GetProperties().AddProperty(
        new wbProperty(
        _("The page image file."),
        wxVariant(wxT(""), wxT("Bitmap")),
        wxT("image") // editor
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddDataExchangeManagerProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN|
            wxTAB_TRAVERSAL, wxWS_EX_VALIDATE_RECURSIVELY);

        GetProperties().SetProperty(wxT("wxWS_EX_VALIDATE_RECURSIVELY"), true);
    }
    
    {
        stPropertyCategory category(wxTRANSLATE("Sizer"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("If true, the page will fit to its contents, otherwise it will use the specified dialog size."),
            wxVariant((bool) true, wxT("Fit to content")),
            wxT(""), // editor
            wxT(""), // group name
            wxT(""), // exclusivity group name
            0));
    }
        
    GetProperties().AddProperty(
        new wbProperty(
        _("The item width. Set this to -1 to use the default width."),
        wxVariant((long) -1, wxT("Width"))));
    
    GetProperties().AddProperty(
        new wbProperty(
        _("The item height. Set this to -1 to use the default height."),
        wxVariant((long) -1, wxT("Height"))));
    
#if wbUSE_AUI_SUPPORT
    AddAuiManagerProperties();
#endif

    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    GetProperties().SetProperty(wxT("wxTAB_TRAVERSAL"), (bool) true);
}


/// Called when the user has changed a property.
wbApplyValue wbWizardPageProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPanelProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wbWizardPage* page = wxDynamicCast(m_window, wbWizardPage);
    wbWizardProxy* wizard = wxDynamicCast(GetParent(), wbWizardProxy);

    wxString name(prop->GetName());
    if (name == _T("Window kind"))
    {
        bool changed = false;
        wxString value = prop->GetVariant().GetString();
        if (value != oldValue.GetString())
        {
            wbProperty* baseClassProp = GetProperties().FindProperty(wxT("Base class"));
            if (value == wxT("wxWizardPage") || value == wxT("wxWizardPageSimple"))
            {                
                // We only want to change the base class value
                // if it contradicts what we're setting here.
                if (baseClassProp)
                {
                    wxString baseClassValue = baseClassProp->GetVariant().GetString();
                    if ((baseClassValue != value) &&
                        (baseClassValue == wxT("wxWizardPage") || baseClassValue == wxT("wxWizardPageSimple")))
                    {
                        baseClassProp->SetValue(value);
                    }
                }
            }
            
            // Queue up a name change to apply to the
            // code.
            if (changed && baseClassProp)
            {
                // We also want to store the class name so we can
                // construct suitable search strings.
                wxString baseClassValue = baseClassProp->GetVariant().GetString();
                wxString className = GetProperties().FindPropertyValueString(wxT("Class"));
                wbCodeChange* codeChange = new wbCodeChange(this, *baseClassProp, baseClassValue, className);
                GetDocument()->AddCodeChange(codeChange);
            }
        }
        
        return wbOK;
    }
    else if (name == wxT("Bitmap"))
    {
        if (page)
        {
            wxBitmap bitmap;
            wxString filename(prop->GetValue());
            if (recreate && IsVisibleForPlatform() && !filename.IsEmpty() && LoadBitmapOrResource(bitmap, filename, wxEmptyString /* wxT("wizard.png") */ ))
            {
                page->SetBitmap(bitmap);
                if (wizard)
                {
                    wbWizard* wiz = wxDynamicCast(wizard->GetWindow(), wbWizard);
                    if (wiz)
                        wiz->ShowPage(page, true, true);
                }
            }
            else if (filename.IsEmpty())
            {
                page->SetBitmap(bitmap);
                if (wizard)
                {
                    wbWizard* wiz = wxDynamicCast(wizard->GetWindow(), wbWizard);
                    if (wiz)
                        wiz->ShowPage(page, true, true);
                }
            }
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbWizardPageProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString className = GetPropertyString(wxT("Class"));

/*
    if (!IsIndependent())
    {
        className = GetPropertyString(wxT("Base class name"));
    }
*/
    if (className.IsEmpty())
        className = wxT("wxWizardPage");

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    // wxString idName = MakeScopedIdNameIfIndependent();
    //    long idValue = GetPropertyLong(wxT("Id value"));

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable );

#if 0
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        str << wxT("\t") << memberVariableName << wxT(" = ") << thisVariable << wxT(";\n");
#endif

    // Done it in the constructor
//    str << GenerateCPPCodeHelpText(false);
//    str << GenerateColourSetting(thisVariable);

    str << GenerateCPPCodeAddToParent();

    return str;
}

wxString wbWizardPageProxy::GenerateCPPCreateControls(int codeStyle)
{
    wxString str;
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    str << dialogModule->GenerateIntrusiveCodeComment(wbDIALOGBLOCKS_COMMENT_CODE);

    // When using XRC, don't load the panel because
    // it will be done implicitly on reading in
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString idName = GetPropertyString(_T("Id name"));
    if (codeStyle & wbCODE_XRC)
    {
        str << GenerateCPPCodeHelpText(false, true);
        str << GenerateColourSetting(wxT("this"));
    }
    else
    {
        str << wxT("\t") << className << wxT("* ") << GetIdentifier() << wxT(" = this;\n\n");
        str << GenerateCPPCodeHelpText(false, true);
        str << GenerateColourSetting(wxT("this"));
        
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbProxy* child = (wbProxy*) node->GetData();
            str << GenerateCPPDialog(child);
            node = node->GetNext();
        }
    }
    
    return str;
}

/// Make an English description of the control or sizer.
wxString wbWizardPageProxy::GetEnglishDescriptionElement()
{
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString baseClassName = GetPropertyString(wxT("Base class"));

    wxString str;
    str << wxT("This wxWizardPage") ;
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" is a kind of ") << baseClassName ;
    str << wxT(".");
    wbConvertTextToHTML(str);

    return str;
}

/// Called from wbWizard implementation to
/// select element from Next/Previous.
void wbWizardPageProxy::Select()
{
    wbProxy* topProxy = FindTopLevelProxy();
    pmGetProjectManager().ShowDocument(topProxy->GetDocument(), true, GetDocument());
}

/// Returns all the image filenames referenced by this object.
void wbWizardPageProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
#if 0
    bool useXRC = GetUseXRC();
    if (useXRC)
        return;
#endif

    if (imageType & wbIMAGE_BITMAP)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
        wbAddNonDuplicateString(filenames, bitmapFilename);
    }
}

/// Generate an event handler declarations for this element
wxString wbWizardPageProxy::GenerateEventHandlerDeclaration(bool isUpdateEvent, wbProxy* targetProxy)
{
    return wbPanelProxy::GenerateEventHandlerDeclaration(isUpdateEvent, targetProxy);
}

/// Generate a member function for this element
wxString wbWizardPageProxy::GenerateMemberFunction(bool onlyIfDoesNotExist, wbSourceFile* sourceFile)
{
    bool includeIt = true;
    wxString str;
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString windowKind = GetPropertyString(wxT("Window kind"));
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());

    // Have to provide GetPrev, GetNext if not wxWizardPageSimple
    if (windowKind == wxT("wxWizardPage"))
    {
        // Don't add the function if it already exists
        if (onlyIfDoesNotExist && sourceFile)
        {
            int line;
            wxString searchFor = wxT("wxWizardPage*") + className + wxT("::GetPrev() const*");
            if (sourceFile->FindTextInSource(searchFor, line))
                includeIt = false;
        }
        
        if (includeIt)
        {
            // str << wxT("/*!\n * Gets the previous page.\n */\n\n");
            str << InstantiateFunctionImplTemplate(wxT("Gets the previous page."));
            str << wxT("wxWizardPage*") << functionTypeWhiteSpace << className << wxT("::GetPrev() const\n");
            str << wxT("{\n");
            str << wxT("\t// TODO: return the previous page\n");
            str << wxT("\treturn NULL;\n");
            str << wxT("}\n\n");
        }

        includeIt = true;

        // Don't add the function if it already exists
        if (onlyIfDoesNotExist && sourceFile)
        {
            int line;
            wxString searchFor = wxT("wxWizardPage*") + className + wxT("::GetNext() const*");
            if (sourceFile->FindTextInSource(searchFor, line))
                includeIt = false;
        }
        
        if (includeIt)
        {
            // str << wxT("/*!\n * Gets the next page.\n */\n\n");
            str << InstantiateFunctionImplTemplate(wxT("Gets the next page."));
            str << wxT("wxWizardPage*") << functionTypeWhiteSpace << className << wxT("::GetNext() const\n");
            str << wxT("{\n");
            str << wxT("\t// TODO: return the next page\n");
            str << wxT("\treturn NULL;\n");
            str << wxT("}\n\n");
        }
    }
    return str;
}

/// Generate a member function declaration
wxString wbWizardPageProxy::GenerateMemberFunctionDeclaration()
{
    wxString str = wbWindowProxy::GenerateMemberFunctionDeclaration();

    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString windowKind = GetPropertyString(wxT("Window kind"));

    // Have to provide GetPrev, GetNext if not wxWizardPageSimple
    if (windowKind == wxT("wxWizardPage"))
    {
        // str << wxT("\t/// Gets the previous page.\n");
        str << InstantiateFunctionDeclTemplate(wxT("Gets the previous page"));
        str << wxT("\tvirtual wxWizardPage* GetPrev() const;\n\n");
        // str << wxT("\t/// Gets the next page.\n");
        str << InstantiateFunctionDeclTemplate(wxT("Gets the next page"));
        str << wxT("\tvirtual wxWizardPage* GetNext() const;\n\n");
    }
    return str;
}

void wbWizardPageProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_WIZARD_PAGE_CHANGED,
        wxT("wxEVT_WIZARD_PAGE_CHANGED"),
        wxT("EVT_WIZARD_PAGE_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxWizardEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanged"),
        _("This handler is called when the page has just changed."),
        wbEVENT_STYLE_USE_PARENT_ID);
    infos->AddInfo(
        wxEVT_WIZARD_PAGE_CHANGING,
        wxT("wxEVT_WIZARD_PAGE_CHANGING"),
        wxT("EVT_WIZARD_PAGE_CHANGING( %ID%, %FUNCTION% )"),
        wxT("wxWizardEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%PageChanging"),
        _("This handler is called when the page is about to changed. This can be vetoed with Veto()."),
        wbEVENT_STYLE_USE_PARENT_ID);
    infos->AddInfo(
        wxEVT_WIZARD_CANCEL,
        wxT("wxEVT_WIZARD_CANCEL"),
        wxT("EVT_WIZARD_CANCEL( %ID%, %FUNCTION% )"),
        wxT("wxWizardEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Cancel"),
        _("This handler is called when the user is attempting to cancel the wizard. This can be vetoed with Veto()."),
        wbEVENT_STYLE_USE_PARENT_ID);
    infos->AddInfo(
        wxEVT_WIZARD_FINISHED,
        wxT("wxEVT_WIZARD_FINISHED"),
        wxT("EVT_WIZARD_FINISHED( %ID%, %FUNCTION% )"),
        wxT("wxWizardEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Finished"),
        _("This handler is called when the user clicked on the Finish button."));
    infos->AddInfo(
        wxEVT_WIZARD_HELP,
        wxT("wxEVT_WIZARD_HELP"),
        wxT("EVT_WIZARD_HELP( %ID%, %FUNCTION% )"),
        wxT("wxWizardEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Help"),
        _("This handler is called when the clicks on the Help button."),
        wbEVENT_STYLE_USE_PARENT_ID);

    infos->AddInfo(
        wxEVT_INIT_DIALOG,
        wxT("wxEVT_INIT_DIALOG"),
        wxT("EVT_INIT_DIALOG( %FUNCTION% )"),
        wxT("wxInitDialogEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnInitDialog"),
        _("This handler is called when the application calls wxPanel::InitDialog(). The default handler calls TransferDataToWindow."),
        wbEVENT_STYLE_NOT_COMMAND);
    EnumerateBasicEventHandlers(infos);
    EnumerateUpdateEventHandler(infos);
}

/* This is needed for XRC preview to work for wxWizardPage, since
 * XRC expects a subclass to exist.
 * No, actually I don't know how to make a wxWizardPage in XRC,
 * so I'll fake the preview using a wxWizardPageSimple.
 * wxWizardPage in XRC has to be done by AttachUnknownControl
 * because you can't create a class dynamically whose base class
 * is abstract. TODO: generate C++-for-XRC code that does this.
 * Presumably, people can still use wxWizardPageSimple and subclass
 * it, overriding GetNext/GetPrev.
 */

#if 0
class wbDummyWizardPage: public wxWizardPage
{
    DECLARE_DYNAMIC_CLASS(wbDummyWizardPage)

public:
    wbDummyWizardPage(wxWizard* parent = NULL):
        wxWizardPage(parent)
    {
        // m_next = m_prev = NULL;
    }
    virtual wxWizardPage* GetPrev() const
    {
        wxWizard* wizard = wxDynamicCast(GetParent(), wxWizard);
        if (!wizard)
            return NULL;

        wxWindowList::compatibility_iterator node = wizard->GetChildren().GetFirst();
        while (node)
        {
            const wxWizardPage* page = wxDynamicCast(node->GetData(), wxWizardPage);
            if (page == this)
            {
                node = node->GetPrevious();
                if (node)
                    return wxDynamicCast(node->GetData(), wxWizardPage);
                else
                    return NULL;
            }
            node = node->GetNext();
        }

        return NULL;
    }
    virtual wxWizardPage* GetNext() const
    {
        wxWizard* wizard = wxDynamicCast(GetParent(), wxWizard);
        if (!wizard)
            return NULL;

        wxWindowList::compatibility_iterator node = wizard->GetChildren().GetFirst();
        while (node)
        {
            const wxWizardPage* page = wxDynamicCast(node->GetData(), wxWizardPage);
            if (page == this)
            {
                node = node->GetNext();
                if (node)
                    return wxDynamicCast(node->GetData(), wxWizardPage);
                else
                    return NULL;
            }
            node = node->GetNext();
        }

        return NULL;
    }
/*
    wxWizardPage* m_prev;
    wxWizardPage* m_next;
 */
};

IMPLEMENT_DYNAMIC_CLASS(wbDummyWizardPage, wxWizardPage)

#endif

#if wbUSE_PROPERTYSHEETDIALOG

/*!
 * wbPropertySheetTestingDialog, for testing property sheet dialogs.
 */

#if wbUSE_SCROLLING_DIALOGS
class wbPropertySheetTestingDialog: public wxScrollingPropertySheetDialog
#else
class wbPropertySheetTestingDialog: public wxPropertySheetDialog
#endif
{
DECLARE_CLASS(wbPropertySheetTestingDialog)
public:
    wbPropertySheetTestingDialog(wxWindow* parent, wxWindowID id, const wxString& title,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE,
        long exStyle = 0, long sheetStyle = 0);
    ~wbPropertySheetTestingDialog();

    void SetOriginalProxy(wbPropertySheetDialogProxy* proxy) { m_originalProxy = proxy; }
    void SetClonedProxy(wbPropertySheetDialogProxy* proxy) { m_clonedProxy = proxy; }

    void OnCloseWindow(wxCloseEvent& event);

protected:
    wbPropertySheetDialogProxy* m_clonedProxy;
    wbPropertySheetDialogProxy* m_originalProxy;

DECLARE_EVENT_TABLE()
};


#if wbUSE_SCROLLING_DIALOGS
IMPLEMENT_CLASS(wbPropertySheetTestingDialog, wxScrollingPropertySheetDialog)
#else
IMPLEMENT_CLASS(wbPropertySheetTestingDialog, wxPropertySheetDialog)
#endif

#if wbUSE_SCROLLING_DIALOGS
BEGIN_EVENT_TABLE(wbPropertySheetTestingDialog, wxScrollingPropertySheetDialog)
#else
BEGIN_EVENT_TABLE(wbPropertySheetTestingDialog, wxPropertySheetDialog)
#endif
    EVT_CLOSE(wbPropertySheetTestingDialog::OnCloseWindow)
END_EVENT_TABLE()

wbPropertySheetTestingDialog::wbPropertySheetTestingDialog(wxWindow* parent, wxWindowID id,
                             const wxString& title,
                             const wxPoint& pos, const wxSize& size, long style, long exStyle, long sheetStyle)
{
    m_clonedProxy = NULL;
    m_originalProxy = NULL;

    if (exStyle & wxDIALOG_EX_CONTEXTHELP)
        SetExtraStyle(wxDIALOG_EX_CONTEXTHELP);
    SetExtraStyle(GetExtraStyle() | wxWS_EX_BLOCK_EVENTS);

#if wxCHECK_VERSION(2,8,0)
    SetSheetStyle(sheetStyle);
#endif

#if wbUSE_SCROLLING_DIALOGS
    wxScrollingPropertySheetDialog::Create(parent, id, title, pos, size, style);
#else
    wxPropertySheetDialog::Create(parent, id, title, pos, size, style);
#endif
}

wbPropertySheetTestingDialog::~wbPropertySheetTestingDialog()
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
        m_clonedProxy->NullDocuments();
        m_clonedProxy->DestroyElements();
        m_clonedProxy = NULL;
    }
}

void wbPropertySheetTestingDialog::OnCloseWindow(wxCloseEvent& event)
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

IMPLEMENT_DYNAMIC_CLASS(wbPropertySheetDialogProxy, wbDialogProxy)

/// Creates the window.
bool wbPropertySheetDialogProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (!dialogDoc)
        return false;
    wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
    if (!view)
        return false;

    wxWindow* oldFocus = wxWindow::FindFocus();

    wxSize sz = GetSize();

    long sheetStyle = GetProperties().CombineStyles(wxT("sheet-style"), GetTargetVersion());

    wbPropertySheetEmulator* panel = new wbPropertySheetEmulator(view->GetDialogScrolledWindow(), -1, wxEmptyString, wxPoint(0, 0), sz,
#ifdef __WXGTK__
              wxRAISED_BORDER
#else
              wxDOUBLE_BORDER
#endif
              |wxFULL_REPAINT_ON_RESIZE,
              sheetStyle);

    int flags = 0;
    bool okButton = GetPropertyBool(wxT("wxOK"));
    bool cancelButton = GetPropertyBool(wxT("wxCANCEL"));
    bool helpButton = GetPropertyBool(wxT("wxHELP"));
    if (okButton)
        flags |= wxOK;
    if (cancelButton)
        flags |= wxCANCEL;
    if (helpButton)
        flags |= wxHELP;

    panel->CreateButtons(flags);
    m_window = panel;

    // Make the children
    Reinitialise(true, true);
    
    panel->LayoutDialog();

    panel->Show(false);
    
    view->GetDialogScrolledWindow()->SetDialogPanel(panel);
    panel->SetProxy(this);

    PushMouseHandler(inEditor);

    ApplyProperties(false);

    if (oldFocus)
        oldFocus->SetFocus();

    return true;
}

/// Push event handler.
void wbPropertySheetDialogProxy::PushMouseHandler(bool inEditor)
{
    wbWindowProxy::PushMouseHandler(inEditor);

    if (inEditor)
    {
        if (GetClientWindow() && !GetClientWindow()->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)))
        {
            GetClientWindow()->PushEventHandler(new wbProxyEvtHandler(this));
        }
    }
}

/// Pop event handler.
void wbPropertySheetDialogProxy::PopMouseHandler()
{
    wbWindowProxy::PopMouseHandler();

    if (GetClientWindow() &&
        (GetClientWindow()->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) ||
         GetClientWindow()->GetEventHandler()->IsKindOf(CLASSINFO(wbPrototypeEvtHandler))))
    {
        GetClientWindow()->PopEventHandler(true);
    }
}

/// Destroys window/sizer pointers for all children of this proxy.
bool wbPropertySheetDialogProxy::DestroyElements()
{
    // Overridden so only the property sheet is destroyed,
    // since it implicitly deletes the pages.
    DestroyElement();
    ResetElements();
    return true;
}

/// Destroys the window
bool wbPropertySheetDialogProxy::DestroyElement()
{
    wbWindowProxy::DestroyElement();

    wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (!dialogDoc)
        return false;
    wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
    if (!view)
        return false;

    view->GetDialogScrolledWindow()->SetDialogPanel(NULL);

    return true;
}

/// Returns the associated client window (where controls/subwindows can be created).
wxWindow* wbPropertySheetDialogProxy::GetClientWindow() const
{
    wbPropertySheetEmulator* windowEmulator = wxDynamicCast(m_window, wbPropertySheetEmulator);
    wxPropertySheetDialog* windowReal = wxDynamicCast(m_window, wxPropertySheetDialog);
    if (!windowEmulator && !windowReal)
        return NULL;
    if (windowReal)
        return windowReal->GetBookCtrl();
    else
        return windowEmulator->GetBookCtrl();
}

/// Allows a proxy class to take action after
/// addition of a child
void wbPropertySheetDialogProxy::OnAddChild(wbProxy* proxy)
{
    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
}

/// Allows a proxy class to take action after
/// removal of a child
void wbPropertySheetDialogProxy::OnRemoveChild(wbProxy* WXUNUSED(proxy), int WXUNUSED(flags))
{
    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
}

/// Allows a proxy class to take action after
/// recreation of a child
void wbPropertySheetDialogProxy::OnRecreateChild(wbProxy* proxy)
{
    bool inEditor = m_window ? m_window->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) : true;
    Reinitialise(inEditor);
}

/// Allows special processing for removing the child's window from this parent window.
/// The preference is for the child window not to be deleted, but if it must
/// be deleted, the function will return true. Should return false if the window
/// was not deleted.
bool wbPropertySheetDialogProxy::OnRemoveChildWindowFromParent(wbProxy* childProxy)
{    
    wxBookCtrlBase* notebook = wbCastToBookCtrlBase(GetClientWindow());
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

/// Reinitialise the children
void wbPropertySheetDialogProxy::Reinitialise(bool inEditor, bool createWindows)
{
    wbPropertySheetEmulator* windowEmulator = wxDynamicCast(m_window, wbPropertySheetEmulator);
    wxPropertySheetDialog* windowReal = wxDynamicCast(m_window, wxPropertySheetDialog);
    if (!windowEmulator && !windowReal)
        return;

    bool isToolbook = GetPropertyBool(wxT("wxPROPSHEET_TOOLBOOK"));

    wxBookCtrlBase* notebook = (wxBookCtrlBase*) (windowEmulator ? windowEmulator->GetBookCtrl() : windowReal->GetBookCtrl());
    size_t i;
    if (notebook)
    {
        // Remove and re-add pages
        int len = notebook->GetPageCount();
        for (i = 0; i < (size_t) len; i++)
            notebook->RemovePage(0);
    }

#if wbUSE_TOOLBOOK
    if (isToolbook)
    {
        notebook->SetImageList(NULL);
        
        CreateImageList();
        if (m_imageList)
            notebook->SetImageList(m_imageList);
        
        // Create child elements if we have any
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        i = 0;
        while (node)
        {
            wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
            if (child)
            {
                // Add dynamic property in case it's missing.
                AddTabLabelProperty(child);
                
                if (notebook && !child->GetWindow() && createWindows)
                    child->CreateElements(inEditor);
                wxWindow* childWindow = (wxWindow*) child->GetWindow();
                if (childWindow)
                {
                    wxString tabName = ExtractLabel(child->GetPropertyString(wxT("Tab label")));
                    if (!tabName)
                        tabName = wxT("Tab");
                    notebook->AddPage(childWindow, tabName, false, i);
                }
            }
            i ++;
            node = node->GetNext();
        }
    }
    else
#endif
    {
        // Create child elements if we have any
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
            if (child)
            {
                // Add dynamic property in case it's missing.
                AddTabLabelProperty(child);
                
                if (notebook && !child->GetWindow() && createWindows)
                    child->CreateElements(inEditor);
                wxWindow* childWindow = (wxWindow*) child->GetWindow();
                if (notebook && childWindow)
                {
                    wxString tabName = ExtractLabel(child->GetPropertyString(wxT("Tab label")));
                    if (!tabName)
                        tabName = wxT("Tab");
                    notebook->AddPage(childWindow, tabName);
                }
            }
            node = node->GetNext();
        }
        
        CreateImageList();
        SetPageIcons();
    }
}

/// Allows a proxy class to take action after
/// a child has been shown in the editor
void wbPropertySheetDialogProxy::OnShowChild(wbProxy* proxy)
{
    wxBookCtrlBase* bookCtrl = GetBookCtrl();
    if (bookCtrl)
    {
        wbWindowProxy* windowProxy = wxDynamicCast(proxy, wbWindowProxy);
        if (!windowProxy)
            return;

        int i = 0;
        for (i = 0; i < (int) bookCtrl->GetPageCount(); i++)
        {
            if (bookCtrl->GetPage(i) == windowProxy->GetWindow())
            {
                bookCtrl->SetSelection(i);
                return;
            }
        }
#if 0
        int index = GetChildren().IndexOf(proxy);
        if (index != wxNOT_FOUND && index < (int) bookCtrl->GetPageCount())
            bookCtrl->SetSelection(index);
#endif
    }
}

wxBookCtrlBase* wbPropertySheetDialogProxy::GetBookCtrl()
{
    return wbCastToBookCtrlBase(GetClientWindow());
}

/// Removes the Tab label property from a child if
/// necessary.
void wbPropertySheetDialogProxy::RemoveTabLabelProperty(wbProxy* child)
{
    wbProperty* property = NULL;
    if ((property = child->GetProperties().FindProperty(wxT("Tab label"))))
    {
        child->GetProperties().RemoveProperty(property);
    }
}

/// Adds the Tab label property to a child if
/// necessary.
void wbPropertySheetDialogProxy::AddTabLabelProperty(wbProxy* child)
{
    wbProperty* prop = child->GetProperties().FindProperty(wxT("Tab label"));
    if (!prop || !prop->IsShown())
    {
        child->GetProperties().AddProperty(
            new wbProperty(
            _("The book control tab label."),
            wxVariant(wxT("Tab"), wxT("Tab label"))),
            wxT("Member variable name")); // Insert after this property
    }
    prop = child->GetProperties().FindProperty(wxT("Tab icon"));
    if (!prop || !prop->IsShown())
    {
        child->GetProperties().AddProperty(
            new wbProperty(
            _("The book control tab icon."),
            wxVariant(wxT(""), wxT("Tab icon")), wxT("image")),
            wxT("Tab label")); // Insert after this property
    }
}

/// Returns all the image filenames referenced by this object.
void wbPropertySheetDialogProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
    if (imageType & wbIMAGE_ICON)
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


/// Gets all the icon filenames for this notebook, returning
/// the number of icons found.
int wbPropertySheetDialogProxy::FindAllPageIcons(wxArrayString& icons)
{
    int iconsFound = 0;

    // Create child elements if we have any
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child && child->GetWindow())
        {
            wxString tabIcon = child->GetPropertyString(wxT("Tab icon"));
            if (tabIcon.IsEmpty())
            {
                icons.Add(wxT(""));
            }
            else
            {
                icons.Add(tabIcon);
                iconsFound ++;
            }
        }
        node = node->GetNext();
    }
    return iconsFound;
}

/// Generates the image list, return true if one was 'created'
bool wbPropertySheetDialogProxy::GenerateImageList(wxString& str, const wxString& parentVariable)
{
    wxArrayString icons;
    int n = FindAllPageIcons(icons);
    if (n > 0)
    {
        wxString thisVariable = GetIdentifierOrMember();
        str << wxT("\twxImageList* ") << thisVariable << wxT("ImageList = new wxImageList(16, 16, true, ") << n << wxT(");\n");
        str << wxT("\t{\n");

        size_t i;
        for (i = 0; i < icons.GetCount(); i++)
        {
            wxString filename(icons[i]);
            if (!filename.IsEmpty())
            {
                str << wxT("\t\twxIcon ") << thisVariable << wxT("Icon") << i << wxT("(") << GenerateBitmapAssignment(filename, this, false) << wxT(");\n");
                str << wxT("\t\t") << thisVariable << wxT("ImageList->Add(") << thisVariable << wxT("Icon") << i << wxT(");\n");
            }
        }

        str << wxT("\t}\n");
        return true;
    }
    else
        return false;    
}

wxSize wbPropertySheetDialogProxy::FindPageIconSize(const wxArrayString& icons)
{
    int iconWidth = 16;
    int iconHeight = 16;

    if (icons.GetCount() > 0 && GetDocument() && GetDocument()->GetProject())
    {
        // Use the first icon to guess the width and height for the wxImageList
        wxString folder = GetDocument()->GetProject()->GetProjectFolder();
        wxString imageFile = icons[0];
        if (!wxIsAbsolutePath(imageFile))
            imageFile = folder + wxFILE_SEP_PATH + imageFile;
        
        if (wxFileExists(imageFile))
        {
            wxLogNull logNull;
            wxImage image(imageFile, wxBITMAP_TYPE_ANY);
            if (image.Ok())
            {
                iconWidth = image.GetWidth();
                iconHeight = image.GetHeight();

                if (iconWidth == 16 && iconHeight < 16)
                    iconHeight = 16;
            }
        }
    }
    return wxSize(iconWidth, iconHeight);
}

/// Creates the image list, return true if one was created
bool wbPropertySheetDialogProxy::CreateImageList()
{
    wbPropertySheetEmulator* windowEmulator = wxDynamicCast(m_window, wbPropertySheetEmulator);
    wxPropertySheetDialog* windowReal = wxDynamicCast(m_window, wxPropertySheetDialog);
    if (!windowEmulator && !windowReal)
        return false;
    
    wxBookCtrlBase* notebook = (wxBookCtrlBase*) (windowEmulator ? windowEmulator->GetBookCtrl() : windowReal->GetBookCtrl());

    wxArrayString icons;
    int n = FindAllPageIcons(icons);
    if (n > 0)
    {
        wxSize iconSize = FindPageIconSize(icons);

        if (m_imageList)
        {
            m_imageList->RemoveAll();
        }
        else
        {
            m_imageList = new wxImageList(iconSize.x, iconSize.y, true, n);
        }
        size_t i;
        for (i = 0; i < icons.GetCount(); i++)
        {
            wxString filename(icons[i]);
            if (!filename.IsEmpty())
            {
                wxIcon icon;
                if (!LoadIconOrResource(icon, filename))
                    icon = wxIcon(nobitmap_xpm);
                m_imageList->Add(icon);
            }
#if wbUSE_TOOLBOOK
            else
            {
                if (notebook->IsKindOf(CLASSINFO(wxToolbook)))
                {
                    wxIcon icon(nobitmap_xpm);
                    m_imageList->Add(icon);
                }
            }
#endif
        }

        if (notebook)
        {
            notebook->SetImageList(m_imageList);
        }
        
        return true;

    }
    else if (m_imageList)
    {
        if (notebook)
        {
            notebook->SetImageList(NULL);
        }
        delete m_imageList;
        m_imageList = NULL;
        return false;
    }
    return false;
}

/// Sets the page icons
bool wbPropertySheetDialogProxy::SetPageIcons()
{
    wbPropertySheetEmulator* windowEmulator = wxDynamicCast(m_window, wbPropertySheetEmulator);
    wxPropertySheetDialog* windowReal = wxDynamicCast(m_window, wxPropertySheetDialog);
    if (!windowEmulator && !windowReal)
        return false;
    
    wxBookCtrlBase* notebook = (wxBookCtrlBase*) (windowEmulator ? windowEmulator->GetBookCtrl() : windowReal->GetBookCtrl());
    if (!notebook)
        return false;

    // Some books don't implement images
    if (notebook->IsKindOf(CLASSINFO(wxChoicebook)))
        return false;

    wxArrayString icons;
    int n = FindAllPageIcons(icons);
    if (n > 0)
    {
        int i = 0;
        int page = 0;
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
            if (child && child->GetWindow())
            {
                wxString tabIcon = child->GetPropertyString(wxT("Tab icon"));
                if (!tabIcon.IsEmpty())
                {
                    notebook->SetPageImage(page, i);
                    i ++;
                }
                page ++;
            }
            node = node->GetNext();
        }
        return true;
    }
    else
        return false;    
}


/// Called when updating the whole layout:
/// different proxies have different ways
/// of laying themselves out.
void wbPropertySheetDialogProxy::DoLayout()
{
    if (GetWindow())
    {
        GetWindow()->Layout();
        if (GetWindow()->GetSizer()
            && GetPropertyBool(_T("Fit to content")))
            GetWindow()->GetSizer()->Fit(GetWindow());
        GetWindow()->Layout();
    }
}

/// Override to do something other than recursively layout
void wbPropertySheetDialogProxy::Layout()
{
    wbDialogProxy::Layout();
}

/// Adds properties
void wbPropertySheetDialogProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_DIALOG"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    {
#if wbUSE_CONTROLDERIVATION
        stPropertyCategory category(wxTRANSLATE("Class"));
#endif

        GetProperties().AddProperty(
            new wbProperty(
            _("The window class name."),
            wxVariant(wxT("PropertySheetDialog"), wxT("Class"))));
        
        wbProperty* prop = new wbProperty(
            _("The base class of the window - enter wxDialog, wxPanel or a custom class name, defined separately."),
            wxVariant(wxT("wxDialog"), wxT("Base class")),
            wxT("editablechoice") // editor
            );
        
        wxArrayString hChoices;
        hChoices.Add(wxT("wxPropertySheetDialog"));
        prop->SetChoices(hChoices);
        
        GetProperties().AddProperty(prop);
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The C++ implementation filename for the class, for example mydialog.cpp."),
            wxVariant(wxT(""), wxT("Implementation filename")),
            wxT("filename")));  
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The C++ header filename for the class, for example mydialog.h."),
            wxVariant(wxT(""), wxT("Header filename")),
            wxT("filename")));  
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The XRC filename for the class, for example mydialog.xrc."),
            wxVariant(wxT(""), wxT("XRC filename")),
            wxT("filename")));  
    }
    
    GetProperties().AddProperty(
        new wbProperty(
        _("The dialog caption."),
        wxVariant(wxT("Dialog"), wxT("Title")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to centre the dialog."),
        wxVariant((bool) true, wxT("Centre"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The dialog icon. On Windows, this should contain 16x16 and/or 32x32 icons."),
        wxVariant(wxT(""), wxT("Icon")),
        wxT("image")));

#if wbUSE_ABSOLUTE
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to use dialog units (based on the default font) for size and position values."),
        wxVariant((bool) false, wxT("Dialog units"))));
#endif

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to show an OK button"),
        wxVariant((bool) true, wxT("wxOK"))
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to show an Cancel button"),
        wxVariant((bool) true, wxT("wxCANCEL"))
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to show a Help button"),
        wxVariant((bool) true, wxT("wxHELP"))
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddDataExchangeManagerProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));

#if wxCHECK_VERSION(2,8,0)
        wbProperty* prop = AddProperty(
            _("Uses the default look and feel for the controller window, normally a notebook except on Smartphone where a choice control is used."),
            wxVariant((bool) true, wxT("wxPROPSHEET_DEFAULT")),
            wxT(""), // editor
            wxT("sheet-style"), // group name
            wxT("sheet-kind"), // exclusivity group name
            wxPROPSHEET_DEFAULT);
        prop->SetMinMaxVersion(wxT("2.7.2"), wxEmptyString);

        prop = AddProperty(
            _("Uses a wxToolbook for the controller window."),
            wxVariant((bool) false, wxT("wxPROPSHEET_TOOLBOOK")),
            wxT(""), // editor
            wxT("sheet-style"), // group name
            wxT("sheet-kind"), // exclusivity group name
            wxPROPSHEET_TOOLBOOK);
        prop->SetMinMaxVersion(wxT("2.7.2"), wxEmptyString);

        prop = AddProperty(
            _("Uses a wxChoicebook for the controller window."),
            wxVariant((bool) false, wxT("wxPROPSHEET_CHOICEBOOK")),
            wxT(""), // editor
            wxT("sheet-style"), // group name
            wxT("sheet-kind"), // exclusivity group name
            wxPROPSHEET_CHOICEBOOK);
        prop->SetMinMaxVersion(wxT("2.7.2"), wxEmptyString);

        prop = AddProperty(
            _("Uses a wxListbook for the controller window."),
            wxVariant((bool) false, wxT("wxPROPSHEET_LISTBOOK")),
            wxT(""), // editor
            wxT("sheet-style"), // group name
            wxT("sheet-kind"), // exclusivity group name
            wxPROPSHEET_LISTBOOK);
        prop->SetMinMaxVersion(wxT("2.7.2"), wxEmptyString);

        prop = AddProperty(
            _("Uses a wxTreebook for the controller window."),
            wxVariant((bool) false, wxT("wxPROPSHEET_TREEBOOK")),
            wxT(""), // editor
            wxT("sheet-style"), // group name
            wxT("sheet-kind"), // exclusivity group name
            wxPROPSHEET_TREEBOOK);
        prop->SetMinMaxVersion(wxT("2.7.2"), wxEmptyString);

        prop = AddProperty(
            _("Shrinks the dialog window to fit the currently selected page (common behaviour for property sheets on Mac OS X)."),
            wxVariant((bool) false, wxT("wxPROPSHEET_SHRINKTOFIT")),
            wxT(""), // editor
            wxT("sheet-style"), // group name
            wxT(""), // exclusivity group name
            wxPROPSHEET_SHRINKTOFIT);
        prop->SetMinMaxVersion(wxT("2.7.2"), wxEmptyString);
#endif
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies the default dialog style, which may be different on different platforms."),
            wxVariant((bool) false, wxT("wxDEFAULT_DIALOG_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDEFAULT_DIALOG_STYLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Adds a caption to the dialog."),
            wxVariant((bool) true, wxT("wxCAPTION")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCAPTION));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Adds a resize border. Under Windows, the border will look the same but the dialog will be resizeable."),
            wxVariant((bool) true, wxT("wxRESIZE_BORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxRESIZE_BORDER));
#if 0        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays a thick frame around the dialog."),
            wxVariant((bool) false, wxT("wxTHICK_FRAME")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTHICK_FRAME));
#endif
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays a system menu."),
            wxVariant((bool) true, wxT("wxSYSTEM_MENU")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSYSTEM_MENU));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog stays on top of other windows (Windows only)."),
            wxVariant((bool) false, wxT("wxSTAY_ON_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSTAY_ON_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("By default, a dialog created with a NULL parent window will be given the application's top level window as parent. Use this style to prevent this from happening and create an orphan dialog. This is not recommended for modal dialogs."),
            wxVariant((bool) false, wxT("wxDIALOG_NO_PARENT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIALOG_NO_PARENT));
        
        // Not in earlier versions of wxWidgets
#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif
        
        wbProperty* closeBoxProperty = GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a close box on the window. wxWidgets 2.5.0 and above."),
            wxVariant((bool) true, wxT("wxCLOSE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCLOSE_BOX));
        closeBoxProperty->SetMinMaxVersion(wxT("2.5.0"), wxT(""));
        
        wbProperty* maxBoxProperty = GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a maximize box on the window. wxWidgets 2.5.0 and above."),
            wxVariant((bool) false, wxT("wxMAXIMIZE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxMAXIMIZE_BOX));
        maxBoxProperty->SetMinMaxVersion(wxT("2.4.0"), wxT(""));
        
        wbProperty* minBoxProperty = GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a minimize box on the window. wxWidgets 2.5.0 and above."),
            wxVariant((bool) false, wxT("wxMINIMIZE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxMINIMIZE_BOX));
        minBoxProperty->SetMinMaxVersion(wxT("2.4.0"), wxT(""));
        
        wbProperty* modalProperty = GetProperties().AddProperty(
            new wbProperty(
            _("If present, the dialog will be modal. Currently this is only used by code generated for the application class' OnInit function."),
            wxVariant((bool) true, wxT("wxDIALOG_MODAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIALOG_MODAL));
        modalProperty->SetMinMaxVersion(wxT("2.4.0"), wxT("2.7.0"));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN|wxTAB_TRAVERSAL,
            wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxWS_EX_TRANSIENT);
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Under Windows, puts a query button on the caption. When pressed, Windows will go into a context-sensitive help mode and wxWidgets will send a wxEVT_HELP event if the user clicked on an application window. Note that this is an extended style and must be set by calling SetExtraStyle before Create is called (two-step construction)."),
            wxVariant((bool) false, wxT("wxDIALOG_EX_CONTEXTHELP")),
            wxT(""), // editor
            wxT("window-style-ex"), // group name
            wxT(""), // exclusivity group name
            wxDIALOG_EX_CONTEXTHELP));
    }

    {
        stPropertyCategory category(wxTRANSLATE("Sizer"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("If true, the dialog will fit to its contents, otherwise it will use the specified dialog size."),
            wxVariant((bool) true, wxT("Fit to content")),
            wxT(""), // editor
            wxT(""), // group name
            wxT(""), // exclusivity group name
            0));
    }

    {
        stPropertyCategory category(wxTRANSLATE("Size"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog x position. Set this to -1 to use the default position."),
            wxVariant((long) -1, wxT("X"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog y position. Set this to -1 to use the default position."),
            wxVariant((long) -1, wxT("Y"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog width. Set this to -1 to use the default width."),
            wxVariant((long) ConvertUnitX(400, wbTO_DIALOG, parent), wxT("Width"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog height. Set this to -1 to use the default height."),
            wxVariant((long) ConvertUnitY(300, wbTO_DIALOG, parent), wxT("Height"))));
    }
    
    AddEventSourcesProperty();

    SetPropertyBool(wxT("wxWS_EX_BLOCK_EVENTS"), true, false);
    SetPropertyBool(wxT("wxWS_EX_VALIDATE_RECURSIVELY"), true, false);
}

/// Returns the names of all translatable properties in this proxy.
void wbPropertySheetDialogProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    properties.Add(wxT("Title"));
}

/// Called when the user has changed a property.
wbApplyValue wbPropertySheetDialogProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name = prop->GetName();
    if (name == wxT("wxOK") || name == wxT("wxCANCEL") || name == wxT("wxHELP"))
    {
        if (recreate)
        {
            GetPertinentProxy()->RecreateElementHierarchy();
        }
        return wbOK;
    }
    return wbDialogProxy::ApplyProperty(prop, oldValue, recreate);
}

/// Generate a constructor for this element
wxString wbPropertySheetDialogProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
{
    return wbDialogProxy::GenerateCPPConstructor(isDeclaration, genStyle);
}

/// Generate e.g. call to Create() in ctor
void wbPropertySheetDialogProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString windowKind = GetWindowKind();
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());
    if (!exStyleList.IsEmpty())
        // str << wxT("\tSetExtraStyle(GetExtraStyle()|") << exStyleList << wxT(");\n");    
        str << wxT("\tSetExtraStyle(") << exStyleList << wxT(");\n");    
    bool okButton = GetPropertyBool(wxT("wxOK"));
    bool cancelButton = GetPropertyBool(wxT("wxCANCEL"));
    bool helpButton = GetPropertyBool(wxT("wxHELP"));

    wxString buttonOptions;
    if (okButton)
        buttonOptions += wxT("wxOK");
    if (cancelButton)
    {
        if (!buttonOptions.IsEmpty())
            buttonOptions += wxT("|");
        buttonOptions += wxT("wxCANCEL");
    }
    if (helpButton)
    {
        if (!buttonOptions.IsEmpty())
            buttonOptions += wxT("|");
        buttonOptions += wxT("wxHELP");
    }
    if (buttonOptions.IsEmpty())
        buttonOptions = wxT("0");

    wxString sheetStyleList = GetProperties().CombineStylesString(wxT("sheet-style"), GetTargetVersion());
    if (!sheetStyleList.IsEmpty())
    {
        str << wxT("\tSetSheetStyle(") << sheetStyleList << wxT(");\n");
    }

    if (genStyle & wbCODE_CPP)
    {
        str << wxT("\t") << baseClassName << wxT("::Create( parent, id, caption, pos, size, style );\n\n");
    }
    else
        str << wxT("\tSetParent(parent);\n");

    if (buttonOptions != wxT("0") && (genStyle & wbCODE_CPP))
        str << wxT("\tCreateButtons(") << buttonOptions << wxT(");\n");

    str << wxT("\tCreateControls();\n");
    str << GenerateCPPCodeWindowName(wxEmptyString);

//    str << GenerateCPPCodeHelpText(false, true);
//    str << GenerateColourSetting(wxT("this"));

    wxString iconFilename = GetPropertyString(wxT("Icon"));
    if (!iconFilename.IsEmpty())
    {
        str << wxT("\tSetIcon(") << GenerateBitmapAssignment(iconFilename, NULL, false) << wxT(");\n");
    }
    str << wxT("\tLayoutDialog();\n");
/*
    if (HasTopLevelSizer() && (GetPropertyBool(wxT("Fit to content")) ||
        GetPropertyBool(wxT("wxADJUST_MINSIZE"))))
    {
        str << wxT("\tif (GetSizer())\n\t{\n");
        // str << wxT("\t\tGetSizer()->Fit(this);\n");
        str << wxT("\t\tGetSizer()->SetSizeHints(this);\n");
        str << wxT("\t}\n");
    }
*/
    if (GetPropertyBool(wxT("Centre")))
        str << wxT("\tCentre();\n");

    if (HasNestedSplitters())
    {
        str << wxT("\n");
        GenerateSetSashPositions(str, genStyle);
    }
}

/// Generate C++ code for CreateControls() for this element.
wxString wbPropertySheetDialogProxy::GenerateCPPCreateControls(int codeStyle)
{
    wxString str;
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    str << dialogModule->GenerateIntrusiveCodeComment(wbDIALOGBLOCKS_COMMENT_CODE);

    wxString thisVariable = GetIdentifier();
    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());
    wxString caption = GetPropertyString(wxT("Title"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();

    if (codeStyle & wbCODE_XRC)
    {
        str << wxT("\tif (!");
        str << wxT("wxXmlResource::Get()->LoadObject(this, GetParent(), wxT(\"");
        str << idName << wxT("\"), wxT(\"wxPropertySheetDialog\")");
        str << wxT("))\n\t\twxLogError(wxT(\"Missing wxXmlResource::Get()->Load() in OnInit()?\"));\n");
    }
    else
    {
        str << wxT("\t") << className << wxT("* ") << thisVariable << wxT(" = this;\n\n");
        
        // Generate the wxImageList if necessary
        if (GenerateImageList(str, wxEmptyString))
        {
            str << wxT("\tGetBookCtrl()->AssignImageList(") << thisVariable << wxT("ImageList);\n");
        }
        
        wbAddBlankLine(str);

        // Create child elements if we have any
        int iconId = 0;
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
            if (child)
            {
                // This recurses
                str << child->GenerateCPPCodeRecursively(codeStyle);

                str << child->GeneratePlatformConditionStart(false);

                wxString childName = child->GetIdentifierOrMember();

                wxString tabName = child->GetPropertyString(wxT("Tab label"));
                wxString tabIcon = child->GetPropertyString(wxT("Tab icon"));
                if (!tabIcon.IsEmpty())
                {
                    str << wxT("\tGetBookCtrl()->AddPage(") << childName << wxT(", ") << GenerateQuotedString(tabName)  << wxT(", false, ") << iconId << wxT(");\n");
                    iconId ++;
                }
                else
                    str << wxT("\tGetBookCtrl()->AddPage(") << childName << wxT(", ") << GenerateQuotedString(tabName)  << wxT(");\n");

                str << child->GeneratePlatformConditionEnd(false);
                wbAddBlankLine(str);
            }
            node = node->GetNext();
        }
        str << GenerateCPPCodeHelpText(false, true);
        str << GenerateColourSetting(wxT("this"));
    }

    return str;
}

/// Generate C++ code for this element.
wxString wbPropertySheetDialogProxy::GenerateCPPCode(int codeStyle)
{
    return wxEmptyString;
}

/// Get the C++ base class name
wxString wbPropertySheetDialogProxy::GetCPPBaseClassName()
{
    wxString baseClassName = GetPropertyString(wxT("Base class"));
    if (baseClassName.IsEmpty())
        baseClassName = wxT("wxDialog");
    return baseClassName;
}

/// Returns all the include files needed by this object.
void wbPropertySheetDialogProxy::EnumerateIncludeFilesH(wxArrayString& includes)
{
    wbWindowProxy::EnumerateIncludeFilesH(includes);

    if (includes.Index(wxT("wx/propdlg.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/propdlg.h"));
}

/// Returns all the cpp file includes needed by this object.
void wbPropertySheetDialogProxy::EnumerateIncludeFilesCPP(wxArrayString& includes)
{
    wbWindowProxy::EnumerateIncludeFilesCPP(includes);

    if (includes.Index(wxT("wx/bookctrl.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/bookctrl.h"));
}

/// Make an English description of the control or sizer.
wxString wbPropertySheetDialogProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString title = ExtractLabel(GetPropertyString(wxT("Title")));
    wxString idName = GetPropertyString(wxT("Id name"));
    //    long idValue = GetPropertyLong(wxT("Id value"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
    bool fitToContent = GetPropertyBool(wxT("Fit to content"));
    wxString baseClassName = GetPropertyString(wxT("Base class"));

    wxString str;
    str << wxT("'") << title << wxT("'");
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" is a ") << baseClassName ;
    str << wxT(" with");

    if (width == -1)
        str << wxT(" default width,");
    else
        str << wxT(" width=") << width << wxT(",");
    if (height == -1)
        str << wxT(" default height.");
    else
        str << wxT(" height=") << height << wxT(".");

    if (fitToContent)
        str << wxT(" It will be sized to fit its content initially.");
    else
        str << wxT(" It will not be sized to fit its content initially.");

    if (style & wxRESIZE_BORDER)
    {
        str << _("The window is resizeable by the user.");
    }
    wbConvertTextToHTML(str);

    return str;
}

/// Preview this top-level proxy.
bool wbPropertySheetDialogProxy::Preview(wxWindow* parent, bool prototypeMode)
{
    wbStandalonePropertySheetDialogProxy* proxy = new wbStandalonePropertySheetDialogProxy;

    proxy->SetDocument(GetDocument());
    proxy->CreateBasic(NULL);
    GetDocument()->AddPreviewProxy(proxy);

    // wbSizerProxy* sizerProxy = FindTopLevelSizerProxy();
    wbProxy* topProxy = FindTopLevelProxy();
    wxObjectList::compatibility_iterator node = topProxy->GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        wbProxy* clonedHierarchy = childProxy->DeepClone();
        proxy->AddChild(clonedHierarchy);
        
        node = node->GetNext();
    }
    
    // Copy the top-level properties
    proxy->CopyObject(* topProxy);

    // Now we have a copy of the hierarchy, but with a
    // standalone dialog proxy at the top.

    proxy->CreateElements(false);

    // Apply tooltips
    wbApplyTooltips(proxy);

    // Now show the modal dialog
    wbPropertySheetTestingDialog* dialog = wxDynamicCast(proxy->GetWindow(), wbPropertySheetTestingDialog);
    if (dialog)
    {
        bool fitToContent = proxy->GetPropertyBool(_T("Fit to content"));
        if (fitToContent && dialog->GetSizer())
        {
            // dialog->GetSizer()->Fit(dialog);
            dialog->GetSizer()->SetSizeHints(dialog);
        }

        // Sash positions can be incorrectly set during initial sizing
        proxy->SetSashPositions();

#if wbUSE_AUI_SUPPORT
        proxy->RecursiveAuiUpdate();
#endif

        wxSize sz = dialog->GetSize();

        // If the dialog is too small, it cannot be closed.
        if (sz.x < 50 || sz.y < 50)
        {
            dialog->SetSize(100, 100);
        }
        dialog->Centre();
        dialog->SetClonedProxy(proxy);
        dialog->SetOriginalProxy(this);

        bool isModal = true; // proxy->GetPropertyBool(wxT("wxDIALOG_MODAL"));
        if (isModal || !prototypeMode)
        {
            dialog->ShowModal();
            dialog->Destroy();

            //proxy->ResetElements();
            //delete proxy;
        }
        else
        {
            dialog->Show(true);
        }

        return true;
    }
    return false;
}

IMPLEMENT_DYNAMIC_CLASS(wbStandalonePropertySheetDialogProxy, wbPropertySheetDialogProxy)

/// Creates the window.
bool wbStandalonePropertySheetDialogProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
    //long extraStyle = GetProperties().CombineStyles(wxT("window-style-ex"), GetTargetVersion());
    style |= wxSYSTEM_MENU; // or we won't be able to close the dialog
    wxString label = ExtractLabel(GetPropertyString(wxT("Title")));
    // bool fitToContent = GetPropertyBool(wxT("Fit to content"));
    wxSize sz = GetSize();
    wxPoint pt = GetPosition();

    long sheetStyle = GetProperties().CombineStyles(wxT("sheet-style"), GetTargetVersion());

    wxPropertySheetDialog* dialog = new wbPropertySheetTestingDialog(wxTheApp->GetTopWindow(), -1, label, pt, sz,
        style | wxDEFAULT_DIALOG_STYLE, 0, sheetStyle);
    m_window = dialog;

    bool okButton = GetPropertyBool(wxT("wxOK"));
    bool cancelButton = GetPropertyBool(wxT("wxCANCEL"));
    bool helpButton = GetPropertyBool(wxT("wxHELP"));
    int flags = 0;
    if (okButton)
        flags |= wxOK;
    if (cancelButton)
        flags |= wxCANCEL;
    if (helpButton)
        flags |= wxHELP;

    dialog->CreateButtons(flags);

    // Make the children
    Reinitialise(false, true);
    
    dialog->LayoutDialog();

    ApplyProperties(false);

    return true;
}

/// Destroys the window
bool wbStandalonePropertySheetDialogProxy::DestroyElement()
{
    wbWindowProxy::DestroyElement();

    return true;
}


#endif

/*
 * wxHtmlWindow
 */

IMPLEMENT_DYNAMIC_CLASS(wbHtmlWindowProxy, wbWindowProxy)

/// Creates the element.
bool wbHtmlWindowProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxString url = GetPropertyString(wxT("URL"));
        wxString htmlCode = GetPropertyString(wxT("HTML code"));

        wxHtmlWindow* htmlWindow = new wxHtmlWindow(parent, -1, pt, sz, style);
#if 0
        if (!url.IsEmpty())
        {
            wxString projectPath = project->GetProjectFolder();
            htmlWindow->LoadPage(projectPath);
        }
        else if (!htmlCode.IsEmpty())
        {
            htmlWindow->SetPage(htmlCode);
        }
#endif
        m_window = htmlWindow;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Push event handler.
void wbHtmlWindowProxy::PushMouseHandler(bool inEditor)
{
    wbWindowProxy::PushMouseHandler(inEditor);
}

/// Pop event handler.
void wbHtmlWindowProxy::PopMouseHandler()
{
    wbWindowProxy::PopMouseHandler();
}

/// Adds properties.
void wbHtmlWindowProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_HTMLWINDOW"), -1, wxT("wxHtmlWindow"));
#if 0
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_HTMLWINDOW"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    GetProperties().AddProperty(
        new wbProperty(_("The window class name. You may have a custom class you wish to use."),
        wxVariant(wxT("wxHtmlWindow"), wxT("Class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theControl. Leave blank if you don't need a member variable for this control."),
        wxVariant(wxT(""), wxT("Member variable name"))));
#endif

#if !wbUSE_EVENT_EDITOR
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to generate a UI update event handler for this window."),
        wxVariant((bool) false, wxT("Update event handler"))));
#endif

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies a URL to load."),
        wxVariant(wxT(""), wxT("URL")),
        wxT("url") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies HTML text to load."),
        wxVariant(wxT(""), wxT("HTML code")),
        wxT("multiline") // editor
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Never show a vertical scrollbar."),
            wxVariant((bool) false, wxT("wxHW_SCROLLBAR_NEVER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("show-vertical-scrollbar"), // exclusivity group name
            wxHW_SCROLLBAR_NEVER));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Show a vertical scrollbar if necessary."),
            wxVariant((bool) true, wxT("wxHW_SCROLLBAR_AUTO")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("show-vertical-scrollbar"), // exclusivity group name
            wxHW_SCROLLBAR_AUTO));
        
#if !defined(wxHW_NO_SELECTION)
#define wxHW_NO_SELECTION       0x0008
#endif
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Don't allow the user to select text."),
            wxVariant((bool) false, wxT("wxHW_NO_SELECTION")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxHW_NO_SELECTION));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxHSCROLL|wxVSCROLL|wxALWAYS_SHOW_SB|wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN, wxWS_EX_VALIDATE_RECURSIVELY);
    }
    
    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
    AddEventSourcesProperty();

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(200, wbTO_DIALOG, parent), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(150, wbTO_DIALOG, parent), false);
    SetPropertyBool(wxT("wxSUNKEN_BORDER"), (bool) true, false);
}

/// Called when the user has changed a property.
wbApplyValue wbHtmlWindowProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxHtmlWindow* htmlWindow = (wxHtmlWindow*) m_window;

    wxString name(prop->GetName());

    if (name == wxT("URL"))
    {
        if (htmlWindow)
        {
            wxString url = GetURL(prop->GetVariant().GetString());
            if (!url.IsEmpty())
                htmlWindow->LoadPage(url);
        }
        return wbOK;
    }
    else if (name == wxT("HTML code"))
    {
        if (htmlWindow)
        {
            wxString code = prop->GetVariant().GetString();
            if (!code.IsEmpty())
                htmlWindow->SetPage(code);
        }
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Get the actual URL
wxString wbHtmlWindowProxy::GetURL(const wxString& url)
{
    wxString u;
    if (url.IsEmpty())
        u = GetPropertyString(wxT("URL"));
    else
        u = url;
    u.Replace(wxT("\\"), wxT("/"));
    return u;
}



/// Generate C++ code for this element.
wxString wbHtmlWindowProxy::GenerateCPPCode(int codeStyle)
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
    wxString url = GetURL();
    wxString htmlCode = GetPropertyString(wxT("HTML code"));

    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") + styleList );

    if (!url.IsEmpty())
    {
        str << wxT("\t") << thisVariable << wxT("->LoadPage(wxT(\"") << url << wxT("\"));\n");
    }
    else if (!htmlCode.IsEmpty())
    {
        str << wxT("\t") << thisVariable << wxT("->SetPage(") << GenerateQuotedString(htmlCode);
        str << wxT(");\n");
    }

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);

    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbHtmlWindowProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxHtmlWindow");
    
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

void wbHtmlWindowProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_HTML_CELL_CLICKED,
        wxT("wxEVT_COMMAND_HTML_CELL_CLICKED"),
        wxT("EVT_HTML_CELL_CLICKED( %ID%, %FUNCTION% )"),
        wxT("wxHtmlCellEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%CellClicked"),
        _("This handler is called when a cell is clicked."));

    infos->AddInfo(
        wxEVT_COMMAND_HTML_CELL_HOVER,
        wxT("wxEVT_COMMAND_HTML_CELL_HOVER"),
        wxT("EVT_HTML_CELL_HOVER( %ID%, %FUNCTION% )"),
        wxT("wxHtmlCellEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%CellHover"),
        _("This handler is called when the user moves the mouse over a cell."));

    infos->AddInfo(
        wxEVT_COMMAND_HTML_LINK_CLICKED,
        wxT("wxEVT_COMMAND_HTML_LINK_CLICKED"),
        wxT("EVT_HTML_LINK_CLICKED( %ID%, %FUNCTION% )"),
        wxT("wxHtmlLinkEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%LinkClicked"),
        _("This handler is called when a link is clicked."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

/// Returns the names of all translatable properties in this proxy.
void wbHtmlWindowProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbWindowProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("HTML code"));
}

#endif

