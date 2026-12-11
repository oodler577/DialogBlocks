/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxyframe.cpp
// Purpose:     Frame-related proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2003-11-22
// RCS-ID:      $Id: wbproxyframe.cpp,v 1.24 2007/12/21 08:40:44 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/filename.h>

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
//#include "guide/pmimage.h"

#include "wbdocview.h"
#include "wbpropeditor.h"
#include "wbproxyframe.h"
#include "wbutils.h"
#include "wbmodule.h"
#include "wbproxytoolbar.h"
#include "sourcefile.h"
#include "dialogblocks.h"
#include "symbols.h"
#include "eventeditor.h"
#include "bitmaps/noicon16x16.xpm"

#if wbUSE_FRAME_EDITOR
#include "wbframeemulator.h"
#endif

#if wbUSE_FRAME_EDITOR

IMPLEMENT_DYNAMIC_CLASS(wbFrameProxy, wbDialogProxy)

wbFrameProxy::~wbFrameProxy()
{
    if (m_previewFrame)
    {
        m_previewFrame->Destroy();
        m_previewFrame = NULL;
    }
}

/// Creates the window.
bool wbFrameProxy::CreateElement(bool inEditor)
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
    if (inEditor)
    {
        wbFrameEmulator* frame = new wbFrameEmulator(view->GetDialogScrolledWindow(), -1, wxT("wxFrame"),
            wxPoint(0, 0), sz,
#ifdef __WXGTK__
            wxRAISED_BORDER);
#else
        wxDOUBLE_BORDER);
#endif
        frame->Show(false);
        
        m_window = frame;
        frame->GetClientWindow()->SetProxy(this);
        view->GetDialogScrolledWindow()->SetDialogPanel(frame);
        frame->SetProxy(this);
        
        PushMouseHandler(inEditor);
    }

    ApplyProperties(false);
    return true;
}

/// Destroys the window
bool wbFrameProxy::DestroyElement()
{
    return wbDialogProxy::DestroyElement();
#if 0
    wbWindowProxy::DestroyElement();

    wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (!dialogDoc)
        return false;
    wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
    if (!view)
        return false;

    view->GetDialogScrolledWindow()->SetDialogPanel(NULL);

    return true;
#endif
}

/// Push event handler.
void wbFrameProxy::PushMouseHandler(bool inEditor)
{
    wbWindowProxy::PushMouseHandler(inEditor);

    if (inEditor)
    {
        wbFrameEmulator* frame = (wbFrameEmulator*) m_window;
        if (frame && frame->GetClientWindow())
        {
            wbFrameClientWindow* clientWindow = frame->GetClientWindow();
            if (clientWindow && !clientWindow->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)))
            {
                clientWindow->PushEventHandler(new wbProxyEvtHandler(this));
            }
        }
    }
}

/// Pop event handler.
void wbFrameProxy::PopMouseHandler()
{
    wbWindowProxy::PopMouseHandler();

    wbFrameEmulator* frame = wxDynamicCast(m_window, wbFrameEmulator);
    if (frame)
    {
        if (frame && frame->GetClientWindow())
        {
            wbFrameClientWindow* clientWindow = frame->GetClientWindow();
            if (clientWindow && clientWindow->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)))
            {
                clientWindow->PopEventHandler(true);
            }
        }
    }
}

/// Adds properties
void wbFrameProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The window identifier name. Event handler function names are generated from this, so make the name unique."),
        wxVariant(wxT("ID_FRAME"), wxT("Id name")), wxT("identifier")));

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
            wxVariant(wxT("Frame"), wxT("Class"))));
        
        wbProperty* prop = new wbProperty(
            _("The base class of the window - normally wxFrame"),
            wxVariant(wxT("wxFrame"), wxT("Base class")),
            wxT("editablechoice") // editor
            );
        
        wxArrayString hChoices;
        hChoices.Add(wxT("wxFrame"));
        hChoices.Add(wxT("wxMDIParentFrame"));
        hChoices.Add(wxT("wxMDIChildFrame"));
        hChoices.Add(wxT("wxDocParentFrame"));
        hChoices.Add(wxT("wxDocChildFrame"));
        hChoices.Add(wxT("wxDocMDIParentFrame"));
        hChoices.Add(wxT("wxDocMDIChildFrame"));
#if wbUSE_AUI_SUPPORT
        hChoices.Add(wxT("wxAuiMDIParentFrame"));
        hChoices.Add(wxT("wxAuiMDIChildFrame"));
#endif
        prop->SetChoices(hChoices);
        
        GetProperties().AddProperty(prop);
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The C++ implementation filename for the class, for example myframe.cpp."),
            wxVariant(wxT(""), wxT("Implementation filename")),
            wxT("filename")));  
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The C++ header filename for the class, for example myframe.h."),
            wxVariant(wxT(""), wxT("Header filename")),
            wxT("filename")));  
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The XRC filename for the class, for example myframe.xrc."),
            wxVariant(wxT(""), wxT("XRC filename")),
            wxT("filename")));  
    }

    GetProperties().AddProperty(
        new wbProperty(
        _("The frame caption."),
        wxVariant(wxT("Dialog"), wxT("Title")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to centre the frame."),
        wxVariant((bool) true, wxT("Centre"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The frame icon. On Windows, this should contain 16x16 and/or 32x32 icons."),
        wxVariant(wxT(""), wxT("Icon")),
        wxT("image")));

#if wbUSE_ABSOLUTE
    GetProperties().AddProperty(
        new wbProperty(
        wxT("Check to use dialog units (based on the default font) for size and position values."),
        wxVariant((bool) false, wxT("Dialog units"))));
#endif

    AddHelpProperties();
    AddVisualProperties();
    AddDataExchangeManagerProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies the default frame style, which may be different on different platforms."),
            wxVariant((bool) false, wxT("wxDEFAULT_FRAME_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDEFAULT_FRAME_STYLE));
        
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
            _("Displays the frame minimized (iconized). Windows only."),
            wxVariant((bool) false, wxT("wxMINIMIZE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("minimizemaximize"), // exclusivity group name
            wxMINIMIZE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays the frame maximized. Windows only."),
            wxVariant((bool) false, wxT("wxMAXIMIZE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("minimizemaximize"), // exclusivity group name
            wxMAXIMIZE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays a minimize box on the frame."),
            wxVariant((bool) false, wxT("wxMINIMIZE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxMINIMIZE_BOX));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays a maximize box on the frame."),
            wxVariant((bool) false, wxT("wxMAXIMIZE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxMAXIMIZE_BOX));
        
        // Not in earlier versions of wxWidgets
#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif
        
        wbProperty* closeBoxProperty = GetProperties().AddProperty(
            new wbProperty(
            _("Displays a close box on the frame. wxWidgets 2.5.0 and above."),
            wxVariant((bool) true, wxT("wxCLOSE_BOX")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCLOSE_BOX));
        closeBoxProperty->SetMinMaxVersion(wxT("2.5.0"), wxT(""));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Causes a frame with a small titlebar to be created; the frame does not appear in the taskbar under Windows."),
            wxVariant((bool) false, wxT("wxFRAME_TOOL_WINDOW")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFRAME_TOOL_WINDOW));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The frame will always be on top of its parent (unlike wxSTAY_ON_TOP). A frame created with this style must have a non-NULL parent."),
            wxVariant((bool) false, wxT("wxFRAME_FLOAT_ON_PARENT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFRAME_FLOAT_ON_PARENT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates an otherwise normal frame but it does not appear in the taskbar under Windows (note that it will minimize to the desktop window which may seem strange to the users and thus it might be better to use this style only without wxMINIMIZE_BOX style). Has no effect under other platforms."),
            wxVariant((bool) false, wxT("wxFRAME_NO_TASKBAR")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFRAME_NO_TASKBAR));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The dialog stays on top of other windows (Windows only)."),
            wxVariant((bool) false, wxT("wxSTAY_ON_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSTAY_ON_TOP));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN|wxTAB_TRAVERSAL,
            wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS|wxWS_EX_TRANSIENT|wxVSCROLL|wxHSCROLL);
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Under Windows, puts a query button on the caption. When pressed, Windows will go into a context-sensitive help mode and wxWidgets will send a wxEVT_HELP event if the user clicked on an application window. Note that this is an extended style and must be set by calling SetExtraStyle before Create is called (two-step construction)."),
            wxVariant((bool) false, wxT("wxFRAME_EX_CONTEXTHELP")),
            wxT(""), // editor
            wxT("window-style-ex"), // group name
            wxT(""), // exclusivity group name
            wxFRAME_EX_CONTEXTHELP));
    }


    {
        stPropertyCategory category(wxTRANSLATE("Sizer"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("If true, the frame will fit to its contents, otherwise it will use the specified frame size."),
            wxVariant((bool) false, wxT("Fit to content")),
            wxT(""), // editor
            wxT(""), // group name
            wxT(""), // exclusivity group name
            0));
    }

    {
        stPropertyCategory category(wxTRANSLATE("Size"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The frame x position. Set this to -1 to use the default position."),
            wxVariant((long) -1, wxT("X"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The frame y position. Set this to -1 to use the default position."),
            wxVariant((long) -1, wxT("Y"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The frame width. Set this to -1 to use the default width."),
            wxVariant((long) ConvertUnitX(400, wbTO_DIALOG), wxT("Width"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The frame height. Set this to -1 to use the default height."),
            wxVariant((long) ConvertUnitY(300, wbTO_DIALOG), wxT("Height"))));
    }
    
#if wbUSE_AUI_SUPPORT
    AddAuiManagerProperties();
#endif

    AddEventSourcesProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbFrameProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbWindowProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Title"));
}

/// Called when the user has changed a property.
wbApplyValue wbFrameProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    // We don't apply any window styles now, only when
    // we create the dialog.

    wxString name(prop->GetName());
    if ( name == wxT("Id name") )
    {
        wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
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
    else if (name == wxT("AUI manager"))
        return wbWindowProxy::ApplyProperty(prop, oldValue, recreate);

    return wbDialogProxy::ApplyProperty(prop, oldValue, recreate);
}

/// Generate a constructor for this element
wxString wbFrameProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
{
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString title = GetPropertyString(wxT("Title"));
    if (baseClassName.IsEmpty())
        baseClassName = wxT("wxFrame");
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

    wxString frameParameters, frameParametersPassed;
    if (baseClassName == wxT("wxMDIParentFrame"))
    {
        frameParameters = wxT("wxWindow* parent, ");
        frameParametersPassed = wxT("parent, ");
    }
    else if (baseClassName == wxT("wxMDIChildFrame"))
    {
        frameParameters = wxT("wxMDIParentFrame* parent, ");
        frameParametersPassed = wxT("parent, ");
    }
    else if (baseClassName == wxT("wxDocMDIParentFrame"))
    {
        frameParameters = wxT("wxDocManager *manager, wxFrame *parent, ");
        frameParametersPassed = wxT("manager, parent, ");
    }
    else if (baseClassName == wxT("wxDocMDIChildFrame"))
    {
        frameParameters = wxT("wxDocument *doc, wxView *view, wxMDIParentFrame *parent, ");
        frameParametersPassed = wxT("doc, view, parent, ");
    }
    else if (baseClassName == wxT("wxDocChildFrame"))
    {
        frameParameters = wxT("wxDocument *doc, wxView *view, wxFrame *parent, ");
        frameParametersPassed = wxT("doc, view, parent, ");
    }
    else if (baseClassName == wxT("wxDocParentFrame"))
    {
        frameParameters = wxT("wxDocManager *manager, wxFrame *parent, ");
        frameParametersPassed = wxT("manager, parent, ");
    }
#if wbUSE_AUI_SUPPORT
    else if (baseClassName == wxT("wxAuiMDIParentFrame"))
    {
        frameParameters = wxT("wxWindow* parent, ");
        frameParametersPassed = wxT("parent, ");
    }
    else if (baseClassName == wxT("wxAuiMDIChildFrame"))
    {
        frameParameters = wxT("wxAuiMDIParentFrame* parent, ");
        frameParametersPassed = wxT("parent, ");
    }
#endif
    else
    {
        frameParameters = wxT("wxWindow* parent, ");
        frameParametersPassed = wxT("parent, ");
    }

    // Acount for missing default ctor and Create function in 2.4.x
    wxString targetVersion = GetTargetVersion();
    bool missingCtor = false;
    if ((baseClassName == wxT("wxDocMDIParentFrame") || baseClassName == wxT("wxDocMDIChildFrame"))
        &&
        !targetVersion.IsEmpty() && targetVersion != wxT("<Any>") && wbVersionGe(wxT("2.5.0"), targetVersion))
        missingCtor = true;
    if (baseClassName == wxT("wxDocParentFrame") || baseClassName == wxT("wxDocChildFrame"))
        missingCtor = true;

    wxString str;
    if (isDeclaration)
    {
        // str << wxT("\t/// Constructors\n");
        str << InstantiateFunctionDeclTemplate(wxT("Constructors"));

        // 2-step constructor
        if (!missingCtor)
            str << wxT("\t") << className << wxT("();\n");

        str << wxT("\t") << className;
        
        str << wxT("( ") << frameParameters << wxT("wxWindowID id = ") << idSymbol << wxT(", const wxString& caption = ") << titleSymbol << wxT(",");
        str << wxT(" const wxPoint& pos = ") << positionSymbol << wxT(",");
        str << wxT(" const wxSize& size = ") << sizeSymbol << wxT(",");
        str << wxT(" long style = ") << styleSymbol << wxT(" );\n\n");
        
        str << wxT("\tbool Create") ;
        
        str << wxT("( ") << frameParameters << wxT("wxWindowID id = ") << idSymbol << wxT(", const wxString& caption = ") << titleSymbol << wxT(",");
        str << wxT(" const wxPoint& pos = ") << positionSymbol << wxT(",");
        str << wxT(" const wxSize& size = ") << sizeSymbol << wxT(",");
        str << wxT(" long style = ") << styleSymbol << wxT(" );\n\n");
    }
    else
    {
        // str << wxT("/*!\n * ") << className << wxT(" constructors\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" constructors"));
        
        if (!missingCtor)
        {
            str << className << wxT("::") << className << wxT("()\n");
            str << wxT("{\n");
            str << wxT("\tInit();\n");
            str << wxT("}\n\n");
        }
        
        str << className << wxT("::") << className;

        str << wxT("( ") << frameParameters << wxT("wxWindowID id, const wxString& caption, const wxPoint& pos,");
        str << wxT(" const wxSize& size, long style )\n");
        if (missingCtor)
        {
            str << wxT("\t: ") << baseClassName << wxT("( ") << frameParametersPassed ;
            str << wxT("id, caption, pos, size, style )\n");
        }

        str << wxT("{\n");
        str << wxT("\tInit();\n");
        str << wxT("\tCreate( ") << frameParametersPassed << wxT("id, caption, pos, size, style );\n");
        str << wxT("}\n\n");

        // str << wxT("/*!\n * ") << className << wxT(" creator\n */\n\n");
        str << InstantiateFunctionImplTemplate(className + wxT(" creator"));
        
        str << wxT("bool") << functionTypeWhiteSpace << className << wxT("::Create");

        str << wxT("( ") << frameParameters << wxT("wxWindowID id, const wxString& caption, const wxPoint& pos,");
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
}

/// Generate e.g. call to Create() in ctor
void wbFrameProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();

    // Acount for missing default ctor and Create function in 2.4.x
    wxString targetVersion = GetTargetVersion();
    bool missingCtor = false;
    if ((baseClassName == wxT("wxDocMDIParentFrame") || baseClassName == wxT("wxDocMDIChildFrame"))
        &&
        !targetVersion.IsEmpty() && targetVersion != wxT("<Any>") && wbVersionGe(wxT("2.5.0"), targetVersion))
        missingCtor = true;
    if (baseClassName == wxT("wxDocParentFrame") || baseClassName == wxT("wxDocChildFrame"))
        missingCtor = true;

    wxString exStyleList = GetProperties().CombineStylesString(wxT("window-style-ex"), GetTargetVersion());
    if (!exStyleList.IsEmpty())
        str << wxT("\tSetExtraStyle(") << exStyleList << wxT(");\n");

    if ((genStyle & wbCODE_CPP) && !missingCtor)
    {
        wxString frameParameters;
        if (baseClassName == wxT("wxMDIParentFrame"))
        {
            frameParameters = wxT("parent, ");
        }
        else if (baseClassName == wxT("wxMDIChildFrame"))
        {
            frameParameters = wxT("parent, ");
        }
        else if (baseClassName == wxT("wxDocMDIParentFrame"))
        {
            frameParameters = wxT("manager, parent, ");
        }
        else if (baseClassName == wxT("wxDocMDIChildFrame"))
        {
            frameParameters = wxT("doc, view, parent, ");
        }
        else if (baseClassName == wxT("wxDocChildFrame"))
        {
            frameParameters = wxT("doc, view, parent, ");
        }
        else if (baseClassName == wxT("wxDocParentFrame"))
        {
            frameParameters = wxT("manager, parent, ");
        }
        else
        {
            frameParameters = wxT("parent, ");
        }
        str << wxT("\t") << baseClassName << wxT("::Create( ");
        str << frameParameters << wxT("id, caption, pos, size, style );\n\n");
    }
    else
        str << wxT("\tSetParent(parent);\n");

    str << GenerateCPPCodeHelpText(false, true);
    str << GenerateColourSetting(wxT("this"));

    str << wxT("\tCreateControls();\n");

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

    if (DoesDefaultSizingInterfereWithAui())
    {
        str << wxT("\twxMessageBox(_(\"Please add another panel, or provide an empty OnSize handler,\\nto prevent the default sizing behaviour interfering with wxAUI.\"));\n");
    }

    if (GetPropertyBool(wxT("Centre")))
        str << wxT("\tCentre();\n");

    if (HasNestedSplitters())
    {
        str << wxT("\n");
        GenerateSetSashPositions(str, genStyle);
    }
}


/// Generate C++ code for this element.
wxString wbFrameProxy::GenerateCPPCode(int codeStyle)
{
    return wxEmptyString;
}

/// Generate new frame call
wxString wbFrameProxy::GenerateCPPCreationCode(const wxString& var, const wxString& parentVar, int codeStyle)
{
    wxString className = GetPropertyString(wxT("Class"));
    wxString baseClassName = GetCustomizedCPPBaseClassName();
    wxString idName = MakeScopedIdNameIfIndependent();
    wxString label = GetPropertyString(wxT("Title"));
    wxString str;
    wxString frameParameters;
    if (baseClassName == wxT("wxMDIParentFrame"))
    {
        frameParameters = parentVar;
    }
    else if (baseClassName == wxT("wxMDIChildFrame"))
    {
        frameParameters = parentVar;
    }
    else if (baseClassName == wxT("wxDocMDIParentFrame"))
    {
        // TODO: how to cope with doc manager
        frameParameters = wxT("NULL, ") + parentVar;
    }
    else if (baseClassName == wxT("wxDocMDIChildFrame"))
    {
        // TODO: how to cope with doc, view
        frameParameters = wxT("NULL, NULL, ") + parentVar;
    }
    else if (baseClassName == wxT("wxDocChildFrame"))
    {
        // TODO: how to cope with doc, view
        frameParameters = wxT("NULL, NULL, ") + parentVar;
    }
    else if (baseClassName == wxT("wxDocParentFrame"))
    {
        // TODO: how to cope with doc manager
        frameParameters = wxT("NULL, ") + parentVar;
    }
    else
    {
        frameParameters = parentVar;
    }

#if 0
    frameParameters += wxT(", ");
#endif
    
    str << GenerateCPPNewWindow(var, className,
        frameParameters /* + idName */);

    return str;
}


/// Generate the contents of CreateControls().
/// This is different from the implementation
/// in wbWindowProxy, because we need to generate
/// menubar last since it can generate
/// premature size events that screw up layout.
wxString wbFrameProxy::GenerateCPPCreateControls(int codeStyle)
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

        str << wxT("\tif (!");
        if (windowKind != wxT("wxFrame"))
        {
            str << wxT("wxXmlResource::Get()->LoadObject(this, GetParent(), wxT(\"");
            str << idName << wxT("\"), wxT(\"") << windowKind << wxT("\")");
        }
        else
        {
            str << wxT("wxXmlResource::Get()->LoadFrame(this, GetParent(), wxT(\"");
            str << idName << wxT("\")");
        }
        str << wxT("))\n\t\twxLogError(wxT(\"Missing wxXmlResource::Get()->Load() in OnInit()?\"));\n");
    }
    else
    {
        str << wxT("\t") << className << wxT("* ") << GetIdentifier() << wxT(" = this;\n\n");
        
#if wbUSE_AUI_SUPPORT
        str << GenerateCPPCodeInitAui();
#endif

        wbMenuBarProxy* menuBarProxy = GetMenuBarProxy();
        if (menuBarProxy)
            str << menuBarProxy->GenerateCPPDialog(menuBarProxy);
        
        wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
        while (node)
        {
            wbProxy* child = (wbProxy*) node->GetData();
            if (child != menuBarProxy)
                str << GenerateCPPDialog(child);
            node = node->GetNext();
        }
#if wbUSE_AUI_SUPPORT
        str << GenerateCPPCodeUpdateAui();
#endif
    }
    
    return str;
}

/// Get the C++ base class name
wxString wbFrameProxy::GetCPPBaseClassName()
{
    wxString baseClassName = GetPropertyString(wxT("Base class"));
    if (baseClassName.IsEmpty())
        baseClassName = wxT("wxFrame");
    return baseClassName;
}

/// Make an English description of the control or sizer.
wxString wbFrameProxy::GetEnglishDescriptionElement()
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
bool wbFrameProxy::Preview(wxWindow* parent, bool prototypeMode)
{
    if (m_previewFrame)
        return false;

    wbStandaloneFrameProxy* proxy = new wbStandaloneFrameProxy;

    proxy->SetDocument(GetDocument());
    proxy->CreateBasic(NULL);

#if wbUSE_AUI_SUPPORT
    proxy->AddAuiManagerProperties();
#endif

    GetDocument()->AddPreviewProxy(proxy);

    wbSizerProxy* sizerProxy = wxDynamicCast(GetTopLevelClientProxy(), wbSizerProxy);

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
    // standalone frame proxy at the top.

    proxy->CreateElements(false);
    proxy->PushMouseHandler(false);

    // Apply tooltips
    wbApplyTooltips(proxy);

    // Now show the frame
    wbPreviewFrame* frame = wxDynamicCast(proxy->GetWindow(), wbPreviewFrame);
    frame->SetOriginalProxy(this);

    if (frame)
    {
#if 1
        // Only do layout if we have a top-level sizer
        if (sizerProxy)
        {
            //proxy->RecursivelyLayout();
            bool fitToContent = proxy->GetPropertyBool(_T("Fit to content"));
            if (fitToContent && frame->GetSizer())
            {
                // frame->GetSizer()->Fit(frame);
                frame->GetSizer()->SetSizeHints(frame);
            }
        }
        else
        {
            wxSizeEvent sizeEvent(frame->GetSize(), frame->GetId());
            frame->GetEventHandler()->ProcessEvent(sizeEvent);

            // Stupid person made this protected!!!
            // frame->DoLayout();

            // Shouldn't this be done by CreateElements?
//            int w = topProxy->GetPropertyLong(wxT("Width"));
//            int h = topProxy->GetPropertyLong(wxT("Height"));
//            dialog->SetSize(wxSize(w, h));
        }
#else
        bool fitToContent = proxy->GetPropertyBool(_T("Fit to content"));
        if (fitToContent)
        {
            // dialog->GetSizer()->Fit(dialog);
            dialog->GetSizer()->SetSizeHints(dialog);
        }
#endif
        // Sash positions can be incorrectly set during initial sizing
        proxy->SetSashPositions();

        //proxy->DoLayout();
        frame->Centre();

        wxSize sz = frame->GetSize();

        // If the frame is too small, it cannot be closed.
        if (sz.x < 50 || sz.y < 50)
        {
            frame->SetSize(100, 100);
        }

#if wbUSE_AUI_SUPPORT
        proxy->RecursiveAuiUpdate();
#endif

        frame->Show();

        return true;
    }
    return false;
}

void wbFrameProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_CLOSE_WINDOW,
        wxT("wxEVT_CLOSE_WINDOW"),
        wxT("EVT_CLOSE( %FUNCTION% )"),
        wxT("wxCloseEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnCloseWindow"),
        _("This handler is called when the user closes the frame via the window decorations."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_ICONIZE,
        wxT("wxEVT_ICONIZE"),
        wxT("EVT_ICONIZE( %FUNCTION% )"),
        wxT("wxIconizeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnIconize"),
        _("This handler is called when the user minimizes the frame. Only supported on Windows and GTK+."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_MAXIMIZE,
        wxT("wxEVT_MAXIMIZE"),
        wxT("EVT_MAXIMIZE( %FUNCTION% )"),
        wxT("wxMaximizeEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnMaximize"),
        _("This handler is called when the user maximizes or restores the frame. Only supported on Windows and GTK+."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_MENU_OPEN,
        wxT("wxEVT_MENU_OPEN"),
        wxT("EVT_MENU_OPEN( %FUNCTION% )"),
        wxT("wxMenuEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnMenuOpen"),
        _("This handler is called when a menu is about to be opened."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_MENU_CLOSE,
        wxT("wxEVT_MENU_CLOSE"),
        wxT("EVT_MENU_CLOSE( %FUNCTION% )"),
        wxT("wxMenuEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnMenuClose"),
        _("This handler is called when a menu has been closed."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        wxEVT_MENU_HIGHLIGHT,
        wxT("wxEVT_MENU_HIGHLIGHT"),
        wxT("EVT_MENU_HIGHLIGHT( %ID%, %FUNCTION% )"),
        wxT("wxMenuEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Highlight"),
        _("This handler is called when the menu item with the specified id has been highlighted. Used to show help prompts in a frame's status bar."),
        wbEVENT_STYLE_NOT_COMMAND);

    infos->AddInfo(
        0,
        wxT("All menu highlight events"),
        wxT("EVT_MENU_HIGHLIGHT_ALL( %FUNCTION% )"),
        wxT("wxMenuEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("OnHighlightAll"),
        _("This handler is called when a menu item has been highlighted. Used to show help prompts in a frame's status bar."),
        wbEVENT_STYLE_NOT_COMMAND,
        wxT("wxEVT_MENU_HIGHLIGHT"));

    EnumerateBasicEventHandlers(infos);
}

/// Returns all the image filenames referenced by this object.
void wbFrameProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
#if 0
    bool useXRC = GetUseXRC();
    if (useXRC)
        return;
#endif

    if (imageType & wbIMAGE_ICON)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Icon"));
        wbAddNonDuplicateString(filenames, bitmapFilename);
    }
}


/// Returns the associated window.
wxWindow* wbFrameProxy::GetClientWindow() const
{
    // TODO: return the window that represents the
    // client window.
    wbFrameEmulator* fakeFrame = wxDynamicCast(GetWindow(), wbFrameEmulator);
    wxFrame* realFrame = wxDynamicCast(GetWindow(), wxFrame);

    if (realFrame)
        return GetWindow();
    else if (fakeFrame)
        return fakeFrame->GetClientWindow();
    else
        return NULL;
}

/// Allows a proxy class to take action after
/// addition of a child
void wbFrameProxy::OnAddChild(wbProxy* proxy)
{
    wbWindowProxy::OnAddChild(proxy);
}

/// Allows a proxy class to take action after
/// removal of a child
void wbFrameProxy::OnRemoveChild(wbProxy* proxy, int flags)
{
    wbWindowProxy::OnRemoveChild(proxy, flags);
#if 0
    if (proxy->IsKindOf(CLASSINFO(wbToolBarProxy)))
    {
        wbFrameEmulator* fakeFrame = wxDynamicCast(GetWindow(), wbFrameEmulator);
        if (fakeFrame && fakeFrame->GetMenuBar() == )
        {
            fakeFrame->DoResize();
            wxSizeEvent event(fakeFrame->GetClientWindow()->GetSize(), fakeFrame->GetClientWindow()->GetId());
            fakeFrame->GetClientWindow()->ProcessEvent(event);
        }
    }
#endif
}


/// Called when updating the whole layout:
/// different proxies have different ways
/// of laying themselves out.
void wbFrameProxy::DoLayout()
{
    // No longer needed
#if 0
    // Need to send resize event to client window, otherwise
    // the new child won't resize to fit the 'frame'.
    wbFrameEmulator* fakeFrame = wxDynamicCast(GetWindow(), wbFrameEmulator);
    wbPreviewFrame* realFrame = wxDynamicCast(GetWindow(), wbPreviewFrame);
    if (fakeFrame && fakeFrame->GetClientWindow())
    {
        fakeFrame->DoResize();
        wxSizeEvent event(fakeFrame->GetClientWindow()->GetSize(), fakeFrame->GetClientWindow()->GetId());
        fakeFrame->GetClientWindow()->ProcessEvent(event);
    }

    if (GetClientWindow() && GetClientWindow()->GetAutoLayout() && GetClientWindow()->GetSizer())
    {
        if (GetPropertyBool(_T("Fit to content")))
        {            
            if (realFrame)
            {
                GetClientWindow()->GetSizer()->Fit(GetClientWindow());
                realFrame->GetSizer()->SetSizeHints(realFrame);
            }
            else if (fakeFrame)
            {
                wxSize clientSize = wxSizerFitSize( GetClientWindow()->GetSizer(), GetClientWindow() ) ;
                fakeFrame->SetClientSize(clientSize.x, clientSize.y);
            }
        }
        else
        {
            GetClientWindow()->Layout();
        }
    }
#endif
}

/// Called when updating the whole layout:
/// different proxies have different ways
/// of laying themselves out.
void wbFrameProxy::Layout()
{
    if (GetWindow())
    {
        wxInvalidateBestSizes(GetWindow());

        // Need to send resize event to client window, otherwise
        // the new child won't resize to fit the 'frame'.
        wbFrameEmulator* fakeFrame = wxDynamicCast(GetWindow(), wbFrameEmulator);
        wbPreviewFrame* realFrame = wxDynamicCast(GetWindow(), wbPreviewFrame);
        if (fakeFrame && fakeFrame->GetClientWindow())
        {
            wxSize sz = fakeFrame->GetClientWindow()->GetSize();

            fakeFrame->DoResize();
            wxSizeEvent event(fakeFrame->GetClientWindow()->GetSize(), fakeFrame->GetClientWindow()->GetId());
            fakeFrame->GetClientWindow()->wxEvtHandler::ProcessEvent(event);
        }

        if (GetClientWindow())
        {
            wbProxy* clientProxy = GetTopLevelClientProxy();
            if (clientProxy)
            {                
#if 0
                // Recurse on children explicitly, to avoid
                // fitting the panel to its content again
                wxObjectList::compatibility_iterator node = clientProxy->GetChildren().GetFirst();
                while (node)
                {
                    wbProxy* child2 = (wbProxy*) node->GetData();
                    child2->Layout();
                    node = node->GetNext();
                }
#else
                clientProxy->Layout();
#endif
            }
#if wbUSE_AUI_SUPPORT
#if 0
            wbDialogPanel* panel = wxDynamicCast(GetClientWindow(), wbDialogPanel);
            if (panel && panel->GetAuiManager())
            {
                panel->GetAuiManager()->Update();
            }
#endif
            wxAuiManager* auiManager = GetAuiManager(false);
            if (auiManager)
                auiManager->Update();
            else
#endif
            if (GetClientWindow()->GetAutoLayout() && GetClientWindow()->GetSizer())
            {
                if (GetPropertyBool(_T("Fit to content")))
                {            
                    if (realFrame)
                    {
                        GetClientWindow()->GetSizer()->Fit(GetClientWindow());
                        realFrame->GetSizer()->SetSizeHints(realFrame);
                    }
                    else if (fakeFrame)
                    {
                        wxSize clientSize = wxSizerFitSize( GetClientWindow()->GetSizer(), GetClientWindow() ) ;
                        fakeFrame->SetClientSize(clientSize.x, clientSize.y);
                    }
                }
                GetClientWindow()->Layout();
            }
            
            // Sash positions can be incorrectly set during initial sizing
            SetSashPositions();
        }
    }
}

/// Get the menubar proxy, if any
wbMenuBarProxy* wbFrameProxy::GetMenuBarProxy()
{
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        wbMenuBarProxy* menuBarProxy = wxDynamicCast(childProxy, wbMenuBarProxy);
        if (menuBarProxy)
            return menuBarProxy;
        
        node = node->GetNext();
    }
    return NULL;
}

/// Returns all the include files needed by this object.
void wbFrameProxy::EnumerateIncludeFilesH(wxArrayString& includes)
{
    wbWindowProxy::EnumerateIncludeFilesH(includes);

    wxString baseClassName = GetPropertyString(wxT("Base class"));
    wxString includeFile;

    if (baseClassName == wxT("wxMDIParentFrame") ||
        baseClassName == wxT("wxMDIChildFrame"))
    {
        includeFile = wxT("wx/mdi.h");
    }
    else if (baseClassName == wxT("wxDocMDIParentFrame") ||
             baseClassName == wxT("wxDocMDIChildFrame"))
    {
        includeFile = wxT("wx/docmdi.h");
    }
    else if (baseClassName == wxT("wxDocParentFrame") ||
             baseClassName == wxT("wxDocChildFrame"))
    {
        includeFile = wxT("wx/docview.h");
    }
#if wbUSE_AUI_SUPPORT
    else if (baseClassName == wxT("wxAuiMDIParentFrame") ||
             baseClassName == wxT("wxAuiMDIChildFrame"))
    {
        includeFile = wxT("wx/aui/tabmdi.h");
    }
#endif
    else
    {
        includeFile = wxT("wx/frame.h");
    }
    if (includes.Index(includeFile) == wxNOT_FOUND)
        includes.Add(includeFile);
}

/// Generate custom #defines such as WINDOWNAME_STYLE
wxString wbFrameProxy::GenerateCustomDefines()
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

/// Returns the top proxy for the client area
wbProxy* wbFrameProxy::GetTopLevelClientProxy()
{
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        if (!child->IsKindOf(CLASSINFO(wbMenuBarProxy)) &&
            !child->IsKindOf(CLASSINFO(wbStatusBarProxy)) &&
            !child->IsKindOf(CLASSINFO(wbToolBarProxy)))
        {
            return child;
        }
        node = node->GetNext();
    }
    return NULL;
}

/// Returns true if this frame proxy
/// contains a top-level sizer
bool wbFrameProxy::HasTopLevelSizer()
{
    wbSizerProxy* sizerProxy = wxDynamicCast(GetTopLevelClientProxy(), wbSizerProxy);
    return (sizerProxy != NULL);
}

/// Are we a dynamic class?
bool wbFrameProxy::IsDynamic() const
{
    return false;
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbFrameProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
    wbDialogProxy::IntegrityCheck(errors);
}
#endif

IMPLEMENT_DYNAMIC_CLASS(wbStandaloneFrameProxy, wbFrameProxy)

/// Creates the window.
bool wbStandaloneFrameProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
    long extraStyle = GetProperties().CombineStyles(wxT("window-style-ex"), GetTargetVersion());
    style |= wxSYSTEM_MENU; // or we won't be able to close the dialog
    style |= wxFRAME_FLOAT_ON_PARENT; // so we always see it above the DB frame.
    if (style & wxNO_BORDER)
        style -= wxNO_BORDER;

    style &= ~wxMINIMIZE; // so we don't see it minimized
    wxString label = ExtractLabel(GetPropertyString(wxT("Title")));
    // bool fitToContent = GetPropertyBool(wxT("Fit to content"));
    wxSize sz = GetSize();
    wxPoint pt = GetPosition();

    wbPreviewFrame* frame = new wbPreviewFrame(this, NULL, wxTheApp->GetTopWindow(), -1, label, pt, sz,
        style | wxDEFAULT_DIALOG_STYLE, extraStyle);
    frame->SetClientSize(sz);
    m_window = frame;

    ApplyProperties(false);

    return true;
}

/// Destroys the window
bool wbStandaloneFrameProxy::DestroyElement()
{
    wbWindowProxy::DestroyElement();

    return true;
}

/// Called when the user has changed a property.
wbApplyValue wbStandaloneFrameProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
//    return wbWindowProxy::ApplyProperty(prop, oldValue, false);
    return wbFrameProxy::ApplyProperty(prop, oldValue, false);
}

IMPLEMENT_DYNAMIC_CLASS(wbMenuBarProxy, wbWindowProxy)

/// Creates the window.
bool wbMenuBarProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    // Don't find client window, find actual window
    wxWindow* parent = FindParentWindow(false);

    if (parent->IsKindOf(CLASSINFO(wbFrameEmulator)))
    {
        wbFrameEmulator* frameEmulator = (wbFrameEmulator*) parent;
        wbMenuBar* menuBar = frameEmulator->CreateMenuBar(this);
        if (menuBar && menuBar->GetMenuBarProxy() == this)
            m_window = menuBar;
    }
    else if (parent->IsKindOf(CLASSINFO(wbPreviewFrame)))
    {
        wbPreviewFrame* frame = (wbPreviewFrame*) parent;
        wxMenuBar* menuBar = frame->CreateMenuBar(this);
        if (menuBar)
            frame->SetMenuBar(menuBar);
    }

    ApplyProperties(false);
    return true;
}

/// Destroys the window
bool wbMenuBarProxy::DestroyElement()
{
    // Don't find client window, find actual window
    wxWindow* parent = FindParentWindow(false);
    // TODO: destroy real menubar in preview mode
    if (parent && parent->IsKindOf(CLASSINFO(wbFrameEmulator)))
    {
        wbFrameEmulator* frameEmulator = (wbFrameEmulator*) parent;
        frameEmulator->DestroyMenuBar();
        m_window = NULL;
    }
    return true;
}

/// Adds properties
void wbMenuBarProxy::AddProperties(wbProxy* parent)
{
    // No significant properties at all for a menubar.
    // But what about an identifier for XRC?
    GetProperties().AddProperty(
        new wbProperty(
        _("The menubar identifier name, only used for XRC generation."),
        wxVariant(wxT("ID_MENUBAR"), wxT("Id name")), wxT("identifier")));
    AddPlatformProperties();
}

/// Called when the user has changed a property.
wbApplyValue wbMenuBarProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    return wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
}

/// Generate a constructor for this element
wxString wbMenuBarProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
{
    return wxEmptyString;
}

/// Generate e.g. call to Create() in ctor
void wbMenuBarProxy::GenerateCreationDetails(wxString& str, int genStyle)
{
}


/// Generate C++ code for this element.
wxString wbMenuBarProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;
    GenerateCPPMenuBar(str);
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        str << wxT("\t") << memberVariableName << wxT(" = menuBar;\n");

    wbFrameProxy* frame = wxDynamicCast(GetParent(), wbFrameProxy);
    if (frame)
    {
        str << wxT("\t") << frame->GetIdentifier() << wxT("->SetMenuBar(menuBar);\n");
    }

    return str;
}

// Construct a menu for the given wbMenuProxy
void wbMenuBarProxy::GenerateCPPMenuBar(wxString& str)
{
    str << wxT("\t") << wxT("wxMenuBar* menuBar = new wxMenuBar;\n");

    int i = 0;
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbMenuProxy* child = wxDynamicCast(node->GetData(), wbMenuProxy);

        str << child->GeneratePlatformConditionStart();
        child->GenerateCPPMenu(str);
        wxString label = child->GetPropertyString(wxT("Label"));
        if (!label.IsEmpty())
        {
            str << wxT("\tmenuBar->Append(") << child->GetIdentifierOrMember() << wxT(", ");
            str << GenerateQuotedString(label) << wxT(");\n");
            bool isEnabled = child->GetPropertyBool(wxT("Enabled"));
            if (!isEnabled)
            {
                str << wxT("\tmenuBar->EnableTop(") << i << wxT(", false);\n");
            }
        }
        str << child->GeneratePlatformConditionEnd();

        i ++;

        node = node->GetNext();
    }
}

// Construct a menu for the given wbMenuProxy
void wbMenuBarProxy::GenerateCPPMenu(wbMenuProxy* menuProxy, wxString& str)
{
    menuProxy->GenerateCPPMenu(str);
}

/// Get the C++ base class name
wxString wbMenuBarProxy::GetCPPBaseClassName()
{
    return wxT("wxMenuBar");
}

/// Make an English description of the control or sizer.
wxString wbMenuBarProxy::GetEnglishDescriptionElement()
{
    wxString str;
    str << wxT("wxMenuBar") ;
    
    wbConvertTextToHTML(str);

    return str;
}

void wbMenuBarProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
//    EnumerateUpdateEventHandler(infos);
}

// Find the menubar ancestor.
wbMenuBarProxy* wbFindMenuBarProxy(wbProxy* proxy)
{
    wbProxy* p = proxy->GetParent();
    while (p && !p->IsKindOf(CLASSINFO(wbMenuBarProxy)))
        p = p->GetParent();
    wbMenuBarProxy* menuBarProxy = wxDynamicCast(p, wbMenuBarProxy);
    return menuBarProxy;
}

// Construct a menu for the given wbMenuProxy
wxMenu* wbMenuBarProxy::CreateMenu(wbMenuProxy* menuProxy, int& id, bool inEditor)
{
    return menuProxy->CreateMenu(id, inEditor);
}

IMPLEMENT_DYNAMIC_CLASS(wbStandaloneMenuBarProxy, wbMenuBarProxy)

/// Do initialisation after first creation of element
void wbStandaloneMenuBarProxy::Initialize()
{
    ReallocateNewWindowNamesAndIds(wbALLOCATE_ID_NAME|wbALLOCATE_GLOBALLY);
    SetPropertyString(wxT("Resource function"), GenerateResourceFunctionName());
    UpdateTreeItem();
}

/// Creates the window.
bool wbStandaloneMenuBarProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (!dialogDoc)
        return false;
    wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
    if (!view)
        return false;

    // wxSize sz = GetSize();
    if (inEditor)
    {
        wbMenuBar* menuBarWindow = new wbMenuBar(view->GetDialogScrolledWindow(), -1, wxPoint(0, 0), wxSize(100, 50));
        wxString menuTitle = GetPropertyString(wxT("Label"));
        if (menuTitle.IsEmpty())
            menuTitle = wxT("<No label>");
        
        m_window = menuBarWindow;
        menuBarWindow->SetProxy(this);
        menuBarWindow->SetMenuBarProxy(this);

        menuBarWindow->SetMenuSize(menuTitle);

        view->GetDialogScrolledWindow()->SetDialogPanel(menuBarWindow);
    }


    ApplyProperties(false);
    return true;
}

/// Destroys the window
bool wbStandaloneMenuBarProxy::DestroyElement()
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

/// Does the deletion for this object.
void wbStandaloneMenuBarProxy::DoDestroy(bool WXUNUSED(deleteWindows))
{
    if (m_document)
    {
        m_document->SetProxy(NULL);
        m_document = NULL;
    }

    if (m_parent)
        m_parent->RemoveChild(this);
}


/// Adds properties
void wbStandaloneMenuBarProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The menubar identifier name, only used for XRC generation."),
        wxVariant(wxT("ID_MENUBAR"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The resource function name. Call this static function to create the menubar."),
        wxVariant(wxT("CreateMenuBar"), wxT("Resource function")),
        wxT("multiline")));

    AddPlatformProperties();
}

/// Called when the user has changed a property.
wbApplyValue wbStandaloneMenuBarProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name = prop->GetName();
    if ( name == wxT("Id name") )
    {
        // Should move this code out of wbProxy to make wbProxy
        // totally generic
        wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
#if 0
        if (GetDocument())
        {
            wxString oldName = wxT("wxMenuBar: ") + oldValue.GetString();
            wxString newName = wxT("wxMenuBar: ") + prop->GetValue();
            wxString actualDocName = GetDocument()->GetName();

            // If we're still using the generated name, set to the new generated name,
            // otherwise keep it to what the user explicitly entered.
            if (oldName == actualDocName || actualDocName.IsEmpty())
            {
                GetDocument()->SetName(newName);
                GetDocument()->UpdateTreeItem();
                if (GetDocument()->GetView())
                {
                    GetDocument()->GetView()->RefreshTitle();
                    GetDocument()->GetView()->RefreshHeader();
                }
            }
        }
#endif
        return wbOK;
    }
    else
        return wbMenuBarProxy::ApplyProperty(prop, oldValue, recreate);
    return wbUNKNOWN;
}

/// Create a resource function name from the id name
wxString wbStandaloneMenuBarProxy::GenerateResourceFunctionName()
{
    wxString idName = GetPropertyString(wxT("Id name"));
    return wxT("CreateMenu") + wbMakeIdentifierName(idName);
}

/// Get the (full) header filename
wxString wbStandaloneMenuBarProxy::GetHeaderFilename() const
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    return dialogModule->GetResourceHeaderFilename();
}

/// Get the (full) cpp filename
wxString wbStandaloneMenuBarProxy::GetImplementationFilename() const
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    return dialogModule->GetResourceImplementationFilename();
}

/// Generate the whole header fragment for this element
wxString wbStandaloneMenuBarProxy::GenerateH()
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    return dialogModule->GenerateResourceH(this);
}

/// Generate the whole C++ fragment for this element
wxString wbStandaloneMenuBarProxy::GenerateCPP()
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    return dialogModule->GenerateResourceCPP(this);
}

/// Generate the resource function, if a resource
wxString wbStandaloneMenuBarProxy::GenerateResourceFunctionDeclaration(int codeStyle)
{
    wxString resourceClassName = wxT("Resources");
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        resourceClassName = clientData->m_resourceClassName;
    }
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString functionName = GetPropertyString(wxT("Resource function"));
    wxString str;
    // str << wxT("\t/// Menubar creation function for ") << idName << wxT("\n");
    str << InstantiateFunctionDeclTemplate(wxT("Menubar creation function for ") + idName);
    str << wxT("\tstatic wxMenuBar* ") << functionName << wxT("();\n\n");

    return str;
}

/// Generate the resource function implementation
wxString wbStandaloneMenuBarProxy::GenerateResourceFunctionImplementation(int codeStyle)
{
    wxString str;

    wxString idName = GetPropertyString(wxT("Id name"));
    // long idValue = GetPropertyLong(wxT("Id value"));
    // What platform(s) are we relevant to?
    wxString platformSpec = FindPlatformCondition();
    wxString resourceClassName = wxT("Resources");
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        resourceClassName = clientData->m_resourceClassName;
    }
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
    wxString functionName = GetPropertyString(wxT("Resource function"));

    if (idName.IsEmpty())
        idName = wxT("ID_UNIDENTIFIED");

    wxString fullFunctionName = resourceClassName + wxT("::") + functionName;
    
    str << GeneratePlatformConditionStart();
    // str << wxT("/*!\n * Menubar creation function for ") << idName << wxT("\n */\n\n");
    str << InstantiateFunctionImplTemplate(wxT("Menubar creation function for ") + idName);
    str << wxT("wxMenuBar*") << functionTypeWhiteSpace << fullFunctionName << wxT("()\n");
    str << wxT("{\n");
    if (codeStyle & wbCODE_XRC)
    {
        str << wxT("\treturn wxXmlResource::Get()->LoadMenuBar(wxT(\"");
        str << idName << wxT("\"));\n");
    }
    else
    {
        GenerateCPPMenuBar(str);
        str << wxT("\treturn menuBar;\n");
    }

    str << wxT("}\n");
    str << GeneratePlatformConditionEnd();
    str << wxT("\n");
    
    return str;
}


IMPLEMENT_DYNAMIC_CLASS(wbMenuProxy, wbWindowProxy)

/// Creates the window.
bool wbMenuProxy::CreateElement(bool inEditor)
{
    wbMenuBarProxy* menuBarProxy = wbFindMenuBarProxy(this);
    if (menuBarProxy && menuBarProxy->GetWindow())
    {
        if (menuBarProxy->IsKindOf(CLASSINFO(wbStandaloneMenuBarProxy)))
            ((wbMenuBar*) menuBarProxy->GetWindow())->SetMenuBarSize();
        menuBarProxy->GetWindow()->Refresh();
    }
    return true;
}

/// Destroys the window
bool wbMenuProxy::DestroyElement()
{
    wbMenuBarProxy* menuBarProxy = wbFindMenuBarProxy(this);
    if (menuBarProxy && menuBarProxy->GetWindow())
    {
        if (menuBarProxy->IsKindOf(CLASSINFO(wbStandaloneMenuBarProxy)))
            ((wbMenuBar*) menuBarProxy->GetWindow())->SetMenuBarSize();
        menuBarProxy->GetWindow()->Refresh();
    }
    return true;
}

/// Does the deletion for this object.
void wbMenuProxy::DoDestroy(bool WXUNUSED(deleteWindows))
{
    if (m_document)
    {
        m_document->SetProxy(NULL);
        m_document = NULL;
    }

    if (m_parent)
        m_parent->RemoveChild(this);
}

/// Adds properties
void wbMenuProxy::AddProperties(wbProxy* parent)
{
    // No significant properties at all for a menubar.
    // But what about an identifier for XRC?
    GetProperties().AddProperty(
        new wbProperty(
        _("The menu label."),
        wxVariant(wxT("Menu"), wxT("Label")),
        wxT("multiline")));
    GetProperties().AddProperty(
		new wbProperty(
        _("Specify whether the menu is initially enabled."),
        wxVariant((bool) true, wxT("Enabled")),
        wxT("") // editor
		));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_editMenu. Leave blank if you don't need a member variable for this menu."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    AddPlatformProperties();
}

/// Returns the names of all translatable properties in this proxy.
void wbMenuProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    properties.Add(wxT("Label"));
}

/// Called when the user has changed a property.
wbApplyValue wbMenuProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name(prop->GetName());
    if (name == wxT("Label"))
    {
        wbMenuBarProxy* menuBarProxy = wbFindMenuBarProxy(this);
        if (menuBarProxy && menuBarProxy->GetWindow())
        {
            if (menuBarProxy->IsKindOf(CLASSINFO(wbStandaloneMenuBarProxy)))
                ((wbMenuBar*) menuBarProxy->GetWindow())->SetMenuBarSize();
            menuBarProxy->GetWindow()->Refresh();
        }
        UpdateTreeItem();
    }
    else if (name == wxT("Id name"))
    {
        wbProxy::ApplyProperty(prop, oldValue, recreate);

        UpdateTreeItem();
        return wbOK;
    }
    else  if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbMenuProxy::GetEnglishDescriptionElement()
{
    wxString str;
    str << wxT("wxMenu: ") << GetPropertyString(wxT("Label"));
    
    wbConvertTextToHTML(str);

    return str;
}

void wbMenuProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
//    EnumerateUpdateEventHandler(infos);
}

/// Returns the title to be shown in the project tree.
#if 0
wxString wbMenuProxy::GetTreeTitle() const
{
    wxString label = GetPropertyString(wxT("Label"));
    if (label.IsEmpty())
        return wxT("wxMenu");
    else
    {
        label = wxStripMenuCodes(label);
        wxString idName = GetPropertyString(wxT("Id name"));
        if (!idName.IsEmpty())
            label = label + wxT(": ") + idName;
        return label;
    }
}
#endif

/// Returns the title to be shown in the project tree.
wxString wbMenuProxy::GetTreeTitle() const
{
    wxString label = GetPropertyString(wxT("Label"));
    if (label.IsEmpty())
        label = wxT("wxMenu");
    label = wxStripMenuCodes(label);
    wxString idName = GetPropertyString(wxT("Id name"));
    if (!idName.IsEmpty())
        label = label + wxT(": ") + idName;
    return label;
}

// Construct a menu for the given wbMenuProxy
wxMenu* wbMenuProxy::CreateMenu(int& id, bool inEditor)
{
    wxMenu* menu = new wxMenu;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        if (!inEditor)
            id = (int) child->GetPropertyLong(wxT("Id value"));

        if (child->IsKindOf(CLASSINFO(wbSubmenuProxy)))
        {
            wbMenuProxy* childMenuProxy = (wbMenuProxy*) child;
            wxMenu* subMenu = childMenuProxy->CreateMenu(id, inEditor);
            if (subMenu)
            {
                wxString label = childMenuProxy->GetPropertyString(wxT("Label"));
                menu->Append(id, label, subMenu);
                if (child->HasProperty(wxT("Enabled")) && !child->GetPropertyBool(wxT("Enabled")))
                    menu->Enable(id, false);
                id ++;
            }
        }
        else if (child->IsKindOf(CLASSINFO(wbMenuSeparatorProxy)))
        {
            menu->AppendSeparator();
        }
        else if (child->IsKindOf(CLASSINFO(wbMenuItemProxy)))
        {
            wbMenuItemProxy* childItemProxy = (wbMenuItemProxy*) child;
            wxString itemType = childItemProxy->GetPropertyString(wxT("Kind"));
            wxItemKind kind = wxITEM_NORMAL;
            if (itemType == wxT("Check"))
                kind = wxITEM_CHECK;
            else if (itemType == wxT("Radio"))
                kind = wxITEM_RADIO;
            wxString label = childItemProxy->GetPropertyString(wxT("Label")) ;
            label.Replace(wxT("\\t"), wxT("\t"));
            wxString helpText = childItemProxy->GetPropertyString(wxT("Help text")) ;

            wxMenuItem* menuItem = new wxMenuItem(menu, id, label, helpText, kind);

            bool isLoaded = false;
            wxString filename(childItemProxy->GetPropertyString(wxT("Bitmap")));
            wxString filename2(childItemProxy->GetPropertyString(wxT("Bitmap unchecked")));
            if (!filename.IsEmpty())
            {
                wxBitmap bitmap;
                wxBitmap bitmap2;
                if (LoadBitmapOrResource(bitmap, filename))
                {
                    isLoaded = true;
#ifdef __WXMSW__
                    if (!filename2.IsEmpty() && LoadBitmapOrResource(bitmap2, filename2))
                        menuItem->SetBitmaps(bitmap, bitmap2);
                    else
#endif
                        menuItem->SetBitmap(bitmap);
                }
            }

            menu->Append(menuItem);
            if (kind == wxITEM_CHECK || kind == wxITEM_RADIO)
            {
                if (childItemProxy->GetPropertyBool(wxT("Checked")))
                    menu->Check(id, true);
            }
            if (child->HasProperty(wxT("Enabled")) && !child->GetPropertyBool(wxT("Enabled")))
                menu->Enable(id, false);

            id ++;
        }
        
        node = node->GetNext();
    }
    return menu;
}

// Construct a menu for this wbMenuProxy
void wbMenuProxy::GenerateCPPMenu(wxString& str)
{
    wbDialogModuleClientData* clientData = GetClientData();

    str << wxT("\t");

    wxString variableName = GetIdentifier();
    wxString thisVariable = GetIdentifierOrMember();

    if (variableName == thisVariable)
        str << wxT("wxMenu* ");

    str << thisVariable << wxT(" = new wxMenu;\n");

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();

        str << child->GeneratePlatformConditionStart();

        if (child->IsKindOf(CLASSINFO(wbSubmenuProxy)))
        {
            wbMenuProxy* childMenuProxy = (wbMenuProxy*) child;
            childMenuProxy->GenerateCPPMenu(str);
            wxString subMenuVariable = childMenuProxy->GetIdentifierOrMember();
            wxString idName = childMenuProxy->GetPropertyString(wxT("Id name"));
            wxString label = childMenuProxy->GetPropertyString(wxT("Label"));
            str << wxT("\t") << thisVariable << wxT("->Append(") ;
            str << idName << wxT(", ") << GenerateQuotedString(label, true) << wxT(", ") << subMenuVariable << wxT(");\n");
            if (child->HasProperty(wxT("Enabled")) && !child->GetPropertyBool(wxT("Enabled")))
                str << wxT("\t") << thisVariable << wxT("->Enable(") << idName << wxT(", false);\n");
        }
        else if (child->IsKindOf(CLASSINFO(wbMenuSeparatorProxy)))
        {
            str << wxT("\t") << thisVariable << wxT("->AppendSeparator();\n");
        }
        else if (child->IsKindOf(CLASSINFO(wbMenuItemProxy)))
        {
            wbMenuItemProxy* childItemProxy = (wbMenuItemProxy*) child;
            wxString itemType = childItemProxy->GetPropertyString(wxT("Kind"));
            wxString kind = wxT("wxITEM_NORMAL");
            if (itemType == wxT("Check"))
                kind = wxT("wxITEM_CHECK");
            else if (itemType == wxT("Radio"))
                kind = wxT("wxITEM_RADIO");
            wxString label = childItemProxy->GetPropertyString(wxT("Label")) ;
            wxString idName = childItemProxy->GetPropertyString(wxT("Id name"));
            wxString helpString = childItemProxy->GetPropertyString(wxT("Help text"));
            wxString filename(childItemProxy->GetPropertyString(wxT("Bitmap")));
            wxString filename2(childItemProxy->GetPropertyString(wxT("Bitmap unchecked")));
            bool checkItem = false;
            if (kind == wxT("wxITEM_CHECK") || kind == wxT("wxITEM_RADIO"))
            {
                if (childItemProxy->GetPropertyBool(wxT("Checked")))
                    checkItem = true;
            }

            // If no bitmap, use the simpler form.
            if (filename.IsEmpty())
            {
                str << wxT("\t") << thisVariable << wxT("->Append(") ;
                str << idName << wxT(", ") << GenerateQuotedString(label, true) << wxT(", ");
                str << GenerateQuotedString(helpString, true) << wxT(", ") << kind << wxT(");\n");
            }
            else
            {
                // We have a bitmap so we have to use wxMenuItem.
                // Scope.
                str << wxT("\t{\n") ;
                str << wxT("\t\twxMenuItem* menuItem = new wxMenuItem(") << thisVariable << wxT(", ");
                str << idName << wxT(", ") << GenerateQuotedString(label, true) << wxT(", ");
                str << GenerateQuotedString(helpString, true) << wxT(", ");
                str << kind << wxT(");\n");

                str << wxT("\t\twxBitmap bitmap(") << GenerateBitmapAssignment(filename, this, true) << wxT(");\n");

                if (!filename2.IsEmpty())
                {
                    str << wxT("#ifdef __WXMSW__\n");
                    str << wxT("\t\twxBitmap bitmapUnchecked(") << GenerateBitmapAssignment(filename2, this, true) << wxT(");\n");
                    str << wxT("\t\tmenuItem->SetBitmaps(bitmap, bitmapUnchecked);\n");
                    str << wxT("#else\n");
                    str << wxT("\t\t\tmenuItem->SetBitmap(bitmap);\n");
                    str << wxT("#endif\n");
                }
                else
                {
                    str << wxT("\t\tmenuItem->SetBitmap(bitmap);\n");
                }
                
                str << wxT("\t\t") << thisVariable << wxT("->Append(menuItem);\n") ;
                str << wxT("\t}\n") ;
            }
            if (checkItem)
                str << wxT("\t") << thisVariable << wxT("->Check(") << idName << wxT(", true);\n");
            if (child->HasProperty(wxT("Enabled")) && !child->GetPropertyBool(wxT("Enabled")))
                str << wxT("\t") << thisVariable << wxT("->Enable(") << idName << wxT(", false);\n");
        }
        str << child->GeneratePlatformConditionEnd();
        
        node = node->GetNext();
    }
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbMenuProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
    wbWindowProxy::IntegrityCheck(errors);

    if (GetChildCount() == 0)
    {
        wbIntegrityErrorInstance inst(wbIntegrityErrorEmptyMenu, this);
        errors.Add(inst);
    }
}
#endif

IMPLEMENT_DYNAMIC_CLASS(wbStandaloneMenuProxy, wbMenuProxy)

/// Do initialisation after first creation of element
void wbStandaloneMenuProxy::Initialize()
{
    ReallocateNewWindowNamesAndIds(wbALLOCATE_ID_NAME|wbALLOCATE_GLOBALLY);
    SetPropertyString(wxT("Resource function"), GenerateResourceFunctionName());
    UpdateTreeItem();
}

#if 0
/// Returns the title to be shown in the project tree.
wxString wbStandaloneMenuProxy::GetTreeTitle() const
{
    wxString title;
    if (GetDocument())
        title = GetDocument()->GetName();
    return title;
}
#endif

/// Creates the window.
bool wbStandaloneMenuProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wbDialogDocument* dialogDoc = wxDynamicCast(GetDocument(), wbDialogDocument);
    if (!dialogDoc)
        return false;
    wbDialogView* view = wxDynamicCast(dialogDoc->GetView(), wbDialogView);
    if (!view)
        return false;

    // wxSize sz = GetSize();
    if (inEditor)
    {
        wbMenuBar* menuBarWindow = new wbMenuBar(view->GetDialogScrolledWindow(), -1, wxPoint(0, 0), wxSize(100, 50));
#if 0
        wxString menuTitle = GetPropertyString(wxT("Label"));
        if (menuTitle.IsEmpty())
            menuTitle = wxT("<No label>");
#endif
        wxString menuTitle = wxT("Menu");
        m_window = menuBarWindow;
        menuBarWindow->SetProxy(this);
        menuBarWindow->SetMenuProxy(this);

        menuBarWindow->SetMenuSize(menuTitle);

        view->GetDialogScrolledWindow()->SetDialogPanel(menuBarWindow);
    }

    ApplyProperties(false);

    return true;
}

/// Destroys the window
bool wbStandaloneMenuProxy::DestroyElement()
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

/// Does the deletion for this object.
void wbStandaloneMenuProxy::DoDestroy(bool WXUNUSED(deleteWindows))
{
    if (m_document)
    {
        m_document->SetProxy(NULL);
        m_document = NULL;
    }

    if (m_parent)
        m_parent->RemoveChild(this);
}

/// Adds properties
void wbStandaloneMenuProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The menu identifier name, used for XRC only."),
        wxVariant(wxT("ID_MENU"), wxT("Id name"))));
#if 0
    GetProperties().AddProperty(
        new wbProperty(
        _("The menu label."),
        wxVariant(wxT("Menu"), wxT("Label")),
        wxT("multiline")));
#endif
    GetProperties().AddProperty(
        new wbProperty(
        _("The resource function name. Call this static function to create the menu."),
        wxVariant(wxT("CreateMenu"), wxT("Resource function")),
        wxT("multiline")));
    AddPlatformProperties();
}

/// Called when the user has changed a property.
wbApplyValue wbStandaloneMenuProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name(prop->GetName());
#if 0
    if (name == wxT("Label"))
    {
        wbMenuBar* menuBar = wxDynamicCast(m_window, wbMenuBar);
        if (menuBar)
        {
            menuBar->SetMenuSize(prop->GetVariant().GetString());
            menuBar->Refresh();
        }
        if (GetDocument())
        {
            GetDocument()->SetName(GetTreeTitle());
            GetDocument()->UpdateTreeItem();
        }
    }
    else
#endif
    if ( name == wxT("Id name") )
    {
        // Should move this code out of wbProxy to make wbProxy
        // totally generic
        wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
#if 0
        if (GetDocument())
        {
            wxString oldName = wxT("wxMenu: ") + oldValue.GetString();
            wxString newName = wxT("wxMenu: ") + prop->GetValue();
            wxString actualDocName = GetDocument()->GetName();

            // If we're still using the generated name, set to the new generated name,
            // otherwise keep it to what the user explicitly entered.
            if (oldName == actualDocName || actualDocName.IsEmpty())
            {
                GetDocument()->SetName(newName);
                GetDocument()->UpdateTreeItem();
                if (GetDocument()->GetView())
                {
                    GetDocument()->GetView()->RefreshTitle();
                    GetDocument()->GetView()->RefreshHeader();
                }
            }
        }
#endif
        return wbOK;
    }
    else if (name == wxT("Resource function"))
    {
    }
    else if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;


    return wbUNKNOWN;
}

/// Create a resource function name from the id name
wxString wbStandaloneMenuProxy::GenerateResourceFunctionName()
{
    wxString idName = GetPropertyString(wxT("Id name"));
    return wxT("CreateMenu") + wbMakeIdentifierName(idName);
}

/// Get the (full) header filename
wxString wbStandaloneMenuProxy::GetHeaderFilename() const
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    return dialogModule->GetResourceHeaderFilename();
}

/// Get the (full) cpp filename
wxString wbStandaloneMenuProxy::GetImplementationFilename() const
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    return dialogModule->GetResourceImplementationFilename();
}

/// Generate the whole header fragment for this element
wxString wbStandaloneMenuProxy::GenerateH()
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    return dialogModule->GenerateResourceH(this);
}

/// Generate the whole C++ fragment for this element
wxString wbStandaloneMenuProxy::GenerateCPP()
{
    wbDialogModule* dialogModule = wxDynamicCast(pmModule::FindModule(CLASSINFO(wbDialogModule)), wbDialogModule);
    return dialogModule->GenerateResourceCPP(this);
}

/// Generate the resource function, if a resource
wxString wbStandaloneMenuProxy::GenerateResourceFunctionDeclaration(int codeStyle)
{
    wxString resourceClassName = wxT("Resources");
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        resourceClassName = clientData->m_resourceClassName;
    }
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString functionName = GetPropertyString(wxT("Resource function"));
    wxString str;
    // str << wxT("\t/// Menu creation function for ") << idName << wxT("\n");
    str << InstantiateFunctionDeclTemplate(wxT("Menu creation function for ") + idName);
    str << wxT("\tstatic wxMenu* ") << functionName << wxT("();\n\n");

    return str;
}

/// Generate the resource function implementation
wxString wbStandaloneMenuProxy::GenerateResourceFunctionImplementation(int codeStyle)
{
    wxString str;

    wxString idName = GetPropertyString(wxT("Id name"));
    // long idValue = GetPropertyLong(wxT("Id value"));
    // What platform(s) are we relevant to?
    wxString platformSpec = FindPlatformCondition();
    wxString resourceClassName = wxT("Resources");
    wbDialogModuleClientData* clientData = GetClientData();
    if (clientData)
    {
        resourceClassName = clientData->m_resourceClassName;
    }
    wxString functionTypeWhiteSpace(GetFunctionReturnTypeWhitespace());
    wxString functionName = GetPropertyString(wxT("Resource function"));

    if (idName.IsEmpty())
        idName = wxT("ID_UNIDENTIFIED");

    wxString fullFunctionName = resourceClassName + wxT("::") + functionName;
    
    bool includeIt = true;
/*    
    // Don't add the event handler if it already exists
    if (onlyIfDoesNotExist && sourceFile)
    {
        int line;
        wxString searchFor = wxT("wxMenu* ") + fullFunctionName + wxT("(") ;
        if (sourceFile->FindTextInSource(searchFor, line))
            includeIt = false;
    }
*/    
    if (includeIt)
    {
        str << GeneratePlatformConditionStart();
        // str << wxT("/*!\n * Menu creation function for ") << idName << wxT("\n */\n\n");
        str << InstantiateFunctionImplTemplate(wxT("Menu creation function for ") + idName);
        str << wxT("wxMenu*") << functionTypeWhiteSpace << fullFunctionName << wxT("()\n");
        str << wxT("{\n");
        if (codeStyle & wbCODE_XRC)
        {
            str << wxT("\treturn wxXmlResource::Get()->LoadMenu(wxT(\"");
            str << idName << wxT("\"));\n");
        }
        else
        {
            GenerateCPPMenu(str);
            wxString thisVariable = GetIdentifier();
            str << wxT("\treturn ") << thisVariable << wxT(";\n");
        }
        str << wxT("}\n");
        str << GeneratePlatformConditionEnd();
        str << wxT("\n");
    }

    return str;
}


IMPLEMENT_DYNAMIC_CLASS(wbSubmenuProxy, wbMenuProxy)

/// Creates the window.
bool wbSubmenuProxy::CreateElement(bool inEditor)
{
    // Should refresh the menubar at this point
    return true;
}

/// Do initialisation after first creation of element
void wbSubmenuProxy::Initialize()
{
    ReallocateNewWindowNamesAndIds(wbALLOCATE_ID_NAME|wbALLOCATE_ID_VALUE|wbALLOCATE_GLOBALLY);
    UpdateTreeItem();
}

/// Adds properties
void wbSubmenuProxy::AddProperties(wbProxy* parent)
{
    // No significant properties at all for a menubar.
    // But what about an identifier for XRC?
    GetProperties().AddProperty(
        new wbProperty(
        _("The menu identifier name."),
        wxVariant(wxT("ID_MENU"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The menu identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The menu label."),
        wxVariant(wxT("Menu"), wxT("Label")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        wxT("Help text for context-sensitive help."),
        wxVariant(wxT(""), wxT("Help text")),
        wxT("multiline")));

    GetProperties().AddProperty(
		new wbProperty(
        _("Specify whether the menu is initially enabled."),
        wxVariant((bool) true, wxT("Enabled")),
        wxT("") // editor
		));

    AddPlatformProperties();
}

/// Called when the user has changed a property.
wbApplyValue wbSubmenuProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
#if 0
    if (prop->GetName() == wxT("Id name"))
    {
        wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
        // UpdateTreeItem();

        return wbOK;
    }
    else
#endif
    if (wbMenuProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbSubmenuProxy::GetEnglishDescriptionElement()
{
    wxString str;
    str << wxT("wxMenu: ") << GetPropertyString(wxT("Label"));
    
    wbConvertTextToHTML(str);

    return str;
}

void wbSubmenuProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    EnumerateUpdateEventHandler(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbMenuItemProxy, wbProxy)

/// Creates the window.
bool wbMenuItemProxy::CreateElement(bool inEditor)
{
    return true;
}

/// Do initialisation after first creation of element
void wbMenuItemProxy::Initialize()
{
    wxString idName = GetPropertyString(wxT("Id name"));
    if (!idName.IsEmpty())
    {
        ReallocateNewWindowNamesAndIds(wbALLOCATE_ID_NAME|wbALLOCATE_ID_VALUE|wbALLOCATE_GLOBALLY);
    }
    UpdateTreeItem();
}

wxString wbMenuItemProxy::GetTreeTitle() const
{
    wxString name = GetPropertyString(wxT("Label"));
    wxString idName = GetPropertyString(wxT("Id name"));
    if (!idName.IsEmpty())
        name = name + wxT(": ") + idName;
    return name;
}

/// Destroys the window
bool wbMenuItemProxy::DestroyElement()
{
    wbMenuBarProxy* menuBarProxy = wbFindMenuBarProxy(this);
    if (menuBarProxy && menuBarProxy->GetWindow())
    {
        menuBarProxy->GetWindow()->Refresh();
    }
    return true;
}

/// Does the deletion for this object.
void wbMenuItemProxy::DoDestroy(bool WXUNUSED(deleteWindows))
{
    if (m_document)
    {
        m_document->SetProxy(NULL);
        m_document = NULL;
    }

    if (m_parent)
        m_parent->RemoveChild(this);
}

/// Adds properties
void wbMenuItemProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The menu item identifier name."),
        wxVariant(wxT("ID_MENUITEM"), wxT("Id name")), wxT("identifier")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The menu item identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The menu item label."),
        wxVariant(wxT("Item"), wxT("Label")),
        wxT("multiline")));

    wbProperty* typeProperty = new wbProperty(
        _("Specify whether the menu item will display a check, a radio button, or neither."),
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
        _("Specifies whether the item is initially checked (check or radio item only)."),
        wxVariant((bool) false, wxT("Checked"))));

    GetProperties().AddProperty(
		new wbProperty(
        _("Specify whether the item is initially enabled."),
        wxVariant((bool) true, wxT("Enabled")),
        wxT("") // editor
		));

    GetProperties().AddProperty(
        new wbProperty(
        wxT("Help text for context-sensitive help."),
        wxVariant(wxT(""), wxT("Help text")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The bitmap for an icon that will be drawn next to the menu text (wxMSW and wxGTK only)."),
        wxVariant(wxT(""), wxT("Bitmap")),
        wxT("image") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The bitmap for an icon that will be drawn next to the menu text for unchecked items (wxMSW only)."),
        wxVariant(wxT(""), wxT("Bitmap unchecked")),
        wxT("image") // editor
        ));

    AddPlatformProperties();
}

/// Returns the names of all translatable properties in this proxy.
void wbMenuItemProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    properties.Add(wxT("Label"));
    properties.Add(wxT("Help text"));
    properties.Add(wxT("Label"));
}

/// Called when the user has changed a property.
wbApplyValue wbMenuItemProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name(prop->GetName());
    if (name == wxT("Label"))
    {
        if (IsVisibleForPlatform())
        {
            wbMenuBarProxy* menuBarProxy = wbFindMenuBarProxy(this);
            if (menuBarProxy && menuBarProxy->GetWindow())
            {
                menuBarProxy->GetWindow()->Refresh();
            }
        }
        UpdateTreeItem();
    }
    else if (name == wxT("Bitmap"))
    {
        return wbOK;
    }
    else if (name == wxT("Bitmap unchecked"))
    {
        return wbOK;
    }
    else if (name == wxT("Id name"))
    {
        wbProxy::ApplyProperty(prop, oldValue, recreate);
        UpdateTreeItem();

        return wbOK;
    }
    else if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbMenuItemProxy::GetEnglishDescriptionElement()
{
    wxString str;
    str << wxT("Menu item: ") << GetPropertyString(wxT("Label"));
    
    wbConvertTextToHTML(str);

    return str;
}

void wbMenuItemProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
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

/// Returns all the image filenames referenced by this object.
void wbMenuItemProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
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

        wxString bitmapFilename2 = GetPropertyString(wxT("Bitmap unchecked"));
        wbAddNonDuplicateString(filenames, bitmapFilename2);
    }
}

#if 0
/// Returns the title to be shown in the project tree.
wxString wbMenuItemProxy::GetTreeTitle() const
{
    wxString label = GetPropertyString(wxT("Label"));
    if (label.IsEmpty())
        return wxT("Menu item");
    else
        return wxStripMenuCodes(label);
}
#endif

IMPLEMENT_DYNAMIC_CLASS(wbMenuSeparatorProxy, wbMenuItemProxy)

/// Do initialisation after first creation of element
void wbMenuSeparatorProxy::Initialize()
{
    UpdateTreeItem();
}

/// Creates the window.
bool wbMenuSeparatorProxy::CreateElement(bool inEditor)
{
    // Should refresh the menubar at this point
    return true;
}

/// Destroys the window
bool wbMenuSeparatorProxy::DestroyElement()
{
    return true;
}

/// Adds properties
void wbMenuSeparatorProxy::AddProperties(wbProxy* parent)
{
    AddPlatformProperties();
}

/// Called when the user has changed a property.
wbApplyValue wbMenuSeparatorProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbMenuSeparatorProxy::GetEnglishDescriptionElement()
{
    wxString str;
    str << wxT("Menu separator.") ;
    
    wbConvertTextToHTML(str);

    return str;
}

void wbMenuSeparatorProxy::EnumerateEventHandlers(wbEventHandlerInfos* WXUNUSED(infos))
{
    // Add none
}

#endif
// wbUSE_FRAME_EDITOR
