/////////////////////////////////////////////////////////////////////////////
// Name:        iphone_containers.cpp
// Purpose:     iPhone containers proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-18
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////
3
#include "dbprec.h"

#include "symbols.h"

#if wbUSE_IPHONE

#include "iphone_containers.h"
#include "wbdocview.h"
#include "wbmodule.h"

#include "wx/mobile/panel.h"
#include "wx/mobile/scrollwin.h"

#include "bitmaps/nobitmap.xpm"
#include "bitmaps/noicon16x16.xpm"

// Explicitly setting the min size can cause problems.
#ifdef DEVELOPMENT_VERSION
#define SET_MIN_SIZE 1
#else
#define SET_MIN_SIZE 1
#endif

IMPLEMENT_DYNAMIC_CLASS(wbIPPanelProxy, wbPanelProxy)

/// Creates the window.
bool wbIPPanelProxy::CreateElement(bool inEditor)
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
        m_window = new wbDialogPanel(parent, -1, pt, sz, style);
        ((wbDialogPanel*)m_window)->SetProxy(this);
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
bool wbIPPanelProxy::DestroyElement()
{
    wbWindowProxy::DestroyElement();

    return true;
}

/// Adds properties
void wbIPPanelProxy::AddProperties(wbProxy* parent)
{
#if wbUSE_CONTROLDERIVATION
    AddEssentialWindowProperties(wxT("ID_PANEL"), -1, wxT("wxMoPanel"));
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
        wxVariant(wxT("wxMoPanel"), wxT("Class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The base class of the window - enter wxMoPanel or a custom class name, defined separately."),
        wxVariant(wxT("wxMoPanel"), wxT("Base class"))));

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
        stPropertyCategory category(wxT("Styles"));

        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxHSCROLL|wxVSCROLL|wxALWAYS_SHOW_SB|wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN|
            wxTAB_TRAVERSAL, wxWS_EX_VALIDATE_RECURSIVELY|wxWS_EX_BLOCK_EVENTS);    
    }
    
    {
        stPropertyCategory category(wxT("Sizer"));
        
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
    GetProperties().SetProperty(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG));
    GetProperties().SetProperty(wxT("Height"), (long) ConvertUnitY(80, wbTO_DIALOG));
#endif
    GetProperties().SetProperty(wxT("wxSUNKEN_BORDER"), (bool) true);
    GetProperties().SetProperty(wxT("wxTAB_TRAVERSAL"), (bool) true);
    if (HasProperty(wxT("wxHSCROLL")))
        GetProperties().SetProperty(wxT("wxHSCROLL"), (bool) false);
    if (HasProperty(wxT("wxVSCROLL")))
        GetProperties().SetProperty(wxT("wxVSCROLL"), (bool) false);

}

/// Called when the user has changed a property.
wbApplyValue wbIPPanelProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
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
wxString wbIPPanelProxy::GenerateCPPCode(int codeStyle)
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

    if (IsKindOf(CLASSINFO(wbIPScrolledWindowProxy)))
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
wxString wbIPPanelProxy::GenerateCPPConstructor(bool isDeclaration, int genStyle)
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
void wbIPPanelProxy::GenerateCreationDetails(wxString& str, int genStyle)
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
wxString wbIPPanelProxy::GenerateCustomDefines()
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
wxString wbIPPanelProxy::GetEnglishDescriptionElement()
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
void wbIPPanelProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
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


void wbIPPanelProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    if (GetClassInfo() == CLASSINFO(wbIPPanelProxy))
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

IMPLEMENT_DYNAMIC_CLASS(wbIPScrolledWindowProxy, wbScrolledWindowProxy)

/// Creates the element.
bool wbIPScrolledWindowProxy::CreateElement(bool inEditor)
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
void wbIPScrolledWindowProxy::AddProperties(wbProxy* parent)
{
#if wbUSE_CONTROLDERIVATION
    AddEssentialWindowProperties(wxT("ID_SCROLLEDWINDOW"), -1, wxT("wxMoScrolledWindow"));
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
        _("The window class name. If you enter a name other than wxMoScrolledWindow, a new class will be generated."),
        wxVariant(wxT("wxMoScrolledWindow"), wxT("Class"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The base class of the window - enter wxMoScrolledWindow or a custom class name, defined separately."),
        wxVariant(wxT("wxMoScrolledWindow"), wxT("Base class"))));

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
        stPropertyCategory category(wxT("Sizer"));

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
        stPropertyCategory category(wxT("Styles"));
        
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

    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(100, wbTO_DIALOG), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(100, wbTO_DIALOG), false);

    SetPropertyBool(wxT("wxSUNKEN_BORDER"), (bool) true, false);
    SetPropertyBool(wxT("External implementation"), (bool) true, false);
}

/// Called when the user has changed a property.
wbApplyValue wbIPScrolledWindowProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbIPPanelProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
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
wxString wbIPScrolledWindowProxy::GenerateCPPCode(int codeStyle)
{
    wxString str = wbIPPanelProxy::GenerateCPPCode(codeStyle);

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
wxString wbIPScrolledWindowProxy::GenerateCPPCreateControls(int codeStyle)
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
        return wbIPPanelProxy::GenerateCPPCreateControls(codeStyle);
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
wxString wbIPScrolledWindowProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    long ppuX = GetPropertyLong(wxT("PPU X"));
    long ppuY = GetPropertyLong(wxT("PPU Y"));
    long unitsX = GetPropertyLong(wxT("Units X"));
    long unitsY = GetPropertyLong(wxT("Units Y"));

    wxString str;

    str << wxT("This wxMoScrolledWindow");
    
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

void wbIPScrolledWindowProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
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

    wbIPPanelProxy::EnumerateEventHandlers(infos);
}

#endif
    // wbUSE_IPHONE
