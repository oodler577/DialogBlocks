/////////////////////////////////////////////////////////////////////////////
// Name:        iphone_frame.cpp
// Purpose:     Frame-related proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-13
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/filename.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"

#include "symbols.h"

#if wbUSE_IPHONE

#include "wbdocview.h"
#include "wbpropeditor.h"
#include "iphone_frame.h"
#include "iphone_frameemulator.h"
#include "wx/mobile/frame.h"
#include "wx/mobile/simulator.h"
#include "wbutils.h"
#include "wbmodule.h"
#include "sourcefile.h"
#include "dialogblocks.h"
#include "eventeditor.h"
#include "bitmaps/noicon16x16.xpm"

IMPLEMENT_DYNAMIC_CLASS(wbIPFrameProxy, wbWindowProxy)

void wbIPFrameProxy::Init()
{
    m_previewFrame = NULL;
    m_frame = NULL;
}

wbIPFrameProxy::~wbIPFrameProxy()
{
    if (m_frame)
        m_frame->SetProxy(NULL);
    if (m_previewFrame)
    {
        m_previewFrame->Destroy();
        m_previewFrame = NULL;
    }
    m_frame = NULL;
}

/// Creates the window.
bool wbIPFrameProxy::CreateElement(bool inEditor)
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
        wbIPhoneFrameEmulator* frame = new wbIPhoneFrameEmulator(view->GetDialogScrolledWindow(), -1, wxT("wxFrame"),
            wxPoint(0, 0), sz,
#ifdef __WXGTK__
            wxRAISED_BORDER);
#else
        wxDOUBLE_BORDER);
#endif
        frame->Show(false);
        
        m_window = frame;

        m_frame = new wbIPFrame(frame->GetClientWindow(), wxID_ANY,
            wxEmptyString, wxDefaultPosition, wxDefaultSize, 0);

        frame->GetClientWindow()->SetProxy(this);
        view->GetDialogScrolledWindow()->SetDialogPanel(frame);
        frame->SetProxy(this);
        m_frame->SetProxy(this);
        
        PushMouseHandler(inEditor);
    }

    ApplyProperties(false);
    return true;
}

/// Destroys the window
bool wbIPFrameProxy::DestroyElement()
{
    if (m_frame)
        delete m_frame;
    m_frame = NULL;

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

/// Push event handler.
void wbIPFrameProxy::PushMouseHandler(bool inEditor)
{
    wbWindowProxy::PushMouseHandler(inEditor);

    if (m_frame && !m_frame->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)))
    {
        m_frame->PushEventHandler(new wbProxyEvtHandler(this));
    }

#if 0
    if (inEditor)
    {
        wbIPhoneFrameEmulator* frame = wxDynamicCast(m_window, wbIPhoneFrameEmulator);
        if (frame && frame->GetClientWindow())
        {
            wxWindow* clientWindow = frame->GetClientWindow();
            if (clientWindow && !clientWindow->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)))
            {
                clientWindow->PushEventHandler(new wbProxyEvtHandler(this));
            }
        }
    }
#endif
}

/// Pop event handler.
void wbIPFrameProxy::PopMouseHandler()
{
    wbWindowProxy::PopMouseHandler();

    if (m_frame && m_frame->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)))
    {
        m_frame->PopEventHandler(true);
    }

#if 0
    wbIPhoneFrameEmulator* frame = wxDynamicCast(m_window, wbIPhoneFrameEmulator);
    if (frame)
    {
        if (frame && frame->GetClientWindow())
        {
            wxWindow* clientWindow = frame->GetClientWindow();
            if (clientWindow && clientWindow->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)))
            {
                clientWindow->PopEventHandler(true);
            }
        }
    }
#endif
}

/// Adds properties
void wbIPFrameProxy::AddProperties(wbProxy* parent)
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
        stPropertyCategory category(wxT("Class"));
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

#if 0
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to centre the frame."),
        wxVariant((bool) true, wxT("Centre"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The frame icon. On Windows, this should contain 16x16 and/or 32x32 icons."),
        wxVariant(wxT(""), wxT("Icon")),
        wxT("image")));
#endif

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
        stPropertyCategory category(wxT("Styles"));
#if 0        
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
#endif
    }

#if 0
    {
        stPropertyCategory category(wxT("Sizer"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("If true, the frame will fit to its contents, otherwise it will use the specified frame size."),
            wxVariant((bool) false, wxT("Fit to content")),
            wxT(""), // editor
            wxT(""), // group name
            wxT(""), // exclusivity group name
            0));
    }
#endif

    {
        stPropertyCategory category(wxT("Size"));
        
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
            wxVariant((long) ConvertUnitX(320, wbTO_DIALOG), wxT("Width"))));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The frame height. Set this to -1 to use the default height."),
            wxVariant((long) ConvertUnitY(480, wbTO_DIALOG), wxT("Height"))));
    }
    
    AddEventSourcesProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbIPFrameProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbWindowProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Title"));
}

/// Called when the user has changed a property.
wbApplyValue wbIPFrameProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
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

    return wbWindowProxy::ApplyProperty(prop, oldValue, recreate);
}

/// Generate a constructor for this element
wxString wbIPFrameProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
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
void wbIPFrameProxy::GenerateCreationDetails(wxString& str, int genStyle)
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

    if (GetPropertyBool(wxT("Centre")))
        str << wxT("\tCentre();\n");

    if (HasNestedSplitters())
    {
        str << wxT("\n");
        GenerateSetSashPositions(str, genStyle);
    }
}

/// Generate C++ code for this element.
wxString wbIPFrameProxy::GenerateCPPCode(int codeStyle)
{
    return wxEmptyString;
}

/// Generate new frame call
wxString wbIPFrameProxy::GenerateCPPCreationCode(const wxString& var, const wxString& parentVar, int codeStyle)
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
        frameParameters = wxT("NULL, ");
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
wxString wbIPFrameProxy::GenerateCPPCreateControls(int codeStyle)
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

/// Get the C++ base class name
wxString wbIPFrameProxy::GetCPPBaseClassName()
{
    wxString baseClassName = GetPropertyString(wxT("Base class"));
    if (baseClassName.IsEmpty())
        baseClassName = wxT("wxFrame");
    return baseClassName;
}

/// Make an English description of the control or sizer.
wxString wbIPFrameProxy::GetEnglishDescriptionElement()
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
bool wbIPFrameProxy::Preview(wxWindow* parent, bool prototypeMode)
{
    return false;

    if (m_previewFrame)
        return false;

    wbStandaloneIPFrameProxy* proxy = new wbStandaloneIPFrameProxy;

    proxy->SetDocument(GetDocument());
    proxy->CreateBasic(NULL);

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
    wbIPhonePreviewFrame* frame = wxDynamicCast(proxy->GetWindow(), wbIPhonePreviewFrame);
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

        frame->Show();

        return true;
    }
    return false;
}

void wbIPFrameProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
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
void wbIPFrameProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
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
wxWindow* wbIPFrameProxy::GetClientWindow() const
{
    // Return the window that represents the
    // client window.
    return m_frame;
#if 0
    wbIPhoneFrameEmulator* fakeFrame = wxDynamicCast(GetWindow(), wbIPhoneFrameEmulator);
    wxFrame* realFrame = wxDynamicCast(GetWindow(), wxFrame);

    if (realFrame)
        return GetWindow();
    else if (fakeFrame)
        return fakeFrame->GetClientWindow();
    else
        return NULL;
#endif
}

/// Allows a proxy class to take action after
/// addition of a child
void wbIPFrameProxy::OnAddChild(wbProxy* proxy)
{
    wbWindowProxy::OnAddChild(proxy);
}

/// Allows a proxy class to take action after
/// removal of a child
void wbIPFrameProxy::OnRemoveChild(wbProxy* proxy, int flags)
{
    wbWindowProxy::OnRemoveChild(proxy, flags);
}

/// Called when updating the whole layout:
/// different proxies have different ways
/// of laying themselves out.
void wbIPFrameProxy::DoLayout()
{
    // No longer needed
#if 0
    // Need to send resize event to client window, otherwise
    // the new child won't resize to fit the 'frame'.
    wbIPhoneFrameEmulator* fakeFrame = wxDynamicCast(GetWindow(), wbIPhoneFrameEmulator);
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
void wbIPFrameProxy::Layout()
{
    if (GetWindow())
    {
        wxInvalidateBestSizes(GetWindow());

        // Need to send resize event to client window, otherwise
        // the new child won't resize to fit the 'frame'.
        wbIPhoneFrameEmulator* fakeFrame = wxDynamicCast(GetWindow(), wbIPhoneFrameEmulator);
        wbIPhonePreviewFrame* realFrame = wxDynamicCast(GetWindow(), wbIPhonePreviewFrame);
        if (fakeFrame && fakeFrame->GetClientWindow())
        {
            wxSize sz = fakeFrame->GetClientWindow()->GetSize();

            fakeFrame->DoResize();
            wxSizeEvent event(fakeFrame->GetClientWindow()->GetSize(), fakeFrame->GetClientWindow()->GetId());
            fakeFrame->GetClientWindow()->ProcessEvent(event);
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

            if (GetClientWindow()->GetAutoLayout() && GetClientWindow()->GetSizer())
            {
                // Not relevant since iPhone frames aren't resizable
#if 0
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
#endif
                GetClientWindow()->Layout();
            }
            
            // Sash positions can be incorrectly set during initial sizing
            SetSashPositions();
        }
    }
}

/// Returns all the include files needed by this object.
void wbIPFrameProxy::EnumerateIncludeFilesH(wxArrayString& includes)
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
        includeFile = wxT("iptk/iptk_frame.h");
    }
    if (includes.Index(includeFile) == wxNOT_FOUND)
        includes.Add(includeFile);
}

/// Generate custom #defines such as WINDOWNAME_STYLE
wxString wbIPFrameProxy::GenerateCustomDefines()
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
wbProxy* wbIPFrameProxy::GetTopLevelClientProxy()
{
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        {
            return child;
        }
        node = node->GetNext();
    }
    return NULL;
}

/// Returns true if this frame proxy
/// contains a top-level sizer
bool wbIPFrameProxy::HasTopLevelSizer()
{
    wbSizerProxy* sizerProxy = wxDynamicCast(GetTopLevelClientProxy(), wbSizerProxy);
    return (sizerProxy != NULL);
}

/// Are we a dynamic class?
bool wbIPFrameProxy::IsDynamic() const
{
    return false;
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbIPFrameProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
    wbWindowProxy::IntegrityCheck(errors);
}
#endif

IMPLEMENT_DYNAMIC_CLASS(wbStandaloneIPFrameProxy, wbIPFrameProxy)

/// Creates the window.
bool wbStandaloneIPFrameProxy::CreateElement(bool inEditor)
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

    wbIPhonePreviewFrame* frame = new wbIPhonePreviewFrame(this, NULL, wxTheApp->GetTopWindow(), -1, label, pt, sz,
        style | wxDEFAULT_DIALOG_STYLE, extraStyle);
    frame->SetClientSize(sz);
    m_window = frame;

    m_frame = new wbIPFrame(frame->GetSimulatorPanel()->GetScreenWindow(), wxID_ANY,
        wxEmptyString, wxDefaultPosition, wxDefaultSize, 0);

    m_frame->SetProxy(this);

    ApplyProperties(false);

    return true;
}

/// Destroys the window
bool wbStandaloneIPFrameProxy::DestroyElement()
{
    if (m_frame)
        delete m_frame;
    m_frame = NULL;

    wbWindowProxy::DestroyElement();

    return true;
}

/// Called when the user has changed a property.
wbApplyValue wbStandaloneIPFrameProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    return wbIPFrameProxy::ApplyProperty(prop, oldValue, false);
}

#endif
    // wbUSE_IPHONE
