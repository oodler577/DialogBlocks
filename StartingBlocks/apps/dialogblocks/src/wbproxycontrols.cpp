/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxycontrols.cpp
// Purpose:     Dialog control proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxycontrols.cpp,v 1.40 2007/11/11 17:43:31 anthemion Exp $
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
#include <wx/filename.h>
#include <wx/cshelp.h>
#include <wx/dirctrl.h>
#include <wx/calctrl.h>
#include <wx/tglbtn.h>
#include "wx/xrc/xmlres.h"

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmimage.h"

#include "wbdocview.h"
#include "wbpropeditor.h"
#include "wbproxycontrols.h"
#include "wbproxytoolbar.h"
#include "wbutils.h"
#include "wbxrcexporter.h"
#include "wbmodule.h"
#include "sourcefile.h"
#include "eventeditor.h"
#include "wbframeemulator.h"
#include "dialogblocks.h"
#include "symbols.h"

#if wbUSE_AUI_TOOLBAR
#include "wx/aui/auibar.h"
#endif

#include "bitmaps/nobitmap.xpm"

IMPLEMENT_CLASS(wbControlProxy, wbWindowProxy)

IMPLEMENT_DYNAMIC_CLASS(wbButtonProxy, wbControlProxy)

/// Creates the window.
bool wbButtonProxy::CreateElement(bool inEditor)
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

        wxWindowID identifier = GetSuitableId(inEditor);
#if wbUSE_STDDIALOGBUTTONSIZER
        // Button identifier has to be the correct one when a child of
        // wxStdDialogButtonSizer
        wbStdDialogButtonSizerProxy* sizerParent = wxDynamicCast(GetParent(), wbStdDialogButtonSizerProxy);
        if (sizerParent)
            identifier = GetPropertyLong(wxT("Id value"));
#endif

        m_window = new wxButton(parent, identifier, label, pt, sz, style);

        if (!inEditor && GetPropertyBool(wxT("Default")))
            ((wxButton*) m_window)->SetDefault();

        HideIfNecessary(inEditor, m_window);

        PushMouseHandler(inEditor);

#if wbUSE_STDDIALOGBUTTONSIZER
        if (!sizerParent)
#endif
        AddToParentSizer();

        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbButtonProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_BUTTON"), -1, wxT("wxButton"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The window label."),
        wxVariant(wxT("Button"), wxT("Label")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("Make this button the default."),
        wxVariant((bool) false, wxT("Default"))));

    AddHelpProperties();
    AddVariableProperties();
    AddVisualProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Left-align the label."),
            wxVariant((bool) false, wxT("wxBU_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("button-alignment-horiz"), // exclusivity group name
            wxBU_LEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Right-align the label."),
            wxVariant((bool) false, wxT("wxBU_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("button-alignment-horiz"), // exclusivity group name
            wxBU_RIGHT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Top-align the label."),
            wxVariant((bool) false, wxT("wxBU_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("button-alignment-vert"), // exclusivity group name
            wxBU_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Bottom-align the label."),
            wxVariant((bool) false, wxT("wxBU_BOTTOM")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("button-alignment-vert"), // exclusivity group name
            wxBU_BOTTOM));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Make the button fit exactly around the text."),
            wxVariant((bool) false, wxT("wxBU_EXACTFIT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxBU_EXACTFIT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a flat button, on Windows and GTK+."),
            wxVariant((bool) false, wxT("wxNO_BORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxNO_BORDER));
        
        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }
    
    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbButtonProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Label"));
}

/// Called when the user has changed a property.
wbApplyValue wbButtonProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxButton* button = (wxButton*) m_window;

    wxString name(prop->GetName());

    if (name == wxT("Label"))
    {
        if (button)
            button->SetLabel(ExtractLabel(prop->GetValue()));
        return wbOK;
    }
    else if (name == wxT("Default"))
    {
        // On wxWidgets 2.8.3, wxMSW, can cause crash when switching to a different element.
#if 0
        if (button && prop->GetVariant().GetBool())
            button->SetDefault();
#endif
        return wbOK;
    }
    else if (prop->GetGroupName() == wxT("window-style"))
    {
        if (recreate && IsVisibleForPlatform())
            RecreateElement();
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbButtonProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();

    // wxString parentVariable = FindPanelAncestorProxy()->GetIdentifierOrMemberCheckIndependence();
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
        idName + wxT(", ") + GenerateQuotedString(label, true) +
        wxT(", ") + posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    if (GetPropertyBool(wxT("Default")))
        str << wxT("\t") << thisVariable << wxT("->SetDefault();\n");
    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);

    if (codeStyle & wbCODE_SIZER)
    {
#if wbUSE_STDDIALOGBUTTONSIZER
        // Button identifier has to be the correct one when a child of
        // wxStdDialogButtonSizer
        wbStdDialogButtonSizerProxy* sizerParent = wxDynamicCast(GetParent(), wbStdDialogButtonSizerProxy);
        if (sizerParent)
        {
            wxString parentSizerVariable = GetParent()->GetIdentifierOrMember();
            str << wxT("\t") << parentSizerVariable << wxT("->AddButton(") << thisVariable << wxT(");\n");
        }
        else
#endif
        str << GenerateCPPCodeAddToParent();
    }

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbButtonProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
    wxString idName = GetPropertyString(wxT("Id name"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("'") << label << wxT("'");
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" has");

    if (width == -1)
        str << wxT(" default width,");
    else
        str << wxT(" width=") << width << wxT(",");
    if (height == -1)
        str << wxT(" default height,");
    else
        str << wxT(" height=") << height << wxT(",");

    str << wxT(" and the label will be");

    if (style & wxBU_RIGHT)
        str << wxT(" right-aligned");
    else if (style & wxBU_LEFT)
        str << wxT(" left-aligned");
    else
        str << wxT(" centred");
    if (style & wxBU_TOP)
        str << wxT(" and top-aligned");
    else if (style & wxBU_BOTTOM)
        str << wxT(" and bottom-aligned");
    str << wxT(".");
    if (style & wxBU_EXACTFIT)
        str << wxT(" The button will be sized exactly around the text.");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbButtonProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_BUTTON_CLICKED,
        wxT("wxEVT_COMMAND_BUTTON_CLICKED"),
        wxT("EVT_BUTTON( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Click"),
        _("This handler is called when the user clicks on the button."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbContextHelpButtonProxy, wbBitmapButtonProxy)

/// Creates the window.
bool wbContextHelpButtonProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxContextHelpButton(parent, GetSuitableId(inEditor), pt, sz, style);
        HideIfNecessary(inEditor, m_window);

        PushMouseHandler(inEditor);
        AddToParentSizer();
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbContextHelpButtonProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("wxID_CONTEXT_HELP"), wxID_CONTEXT_HELP, wxT("wxContextHelpButton"));

    GetProperties().AddProperty(
        new wbProperty(
        _("Make this button the default."),
        wxVariant((bool) false, wxT("Default"))));

    AddHelpProperties();
    AddVisualProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("If this is specified, the button will be drawn automatically using the label bitmap only, providing a 3D-look border. If this style is not specified, the button will be drawn without borders and using all provided bitmaps. WIN32 only."),
            wxVariant((bool) true, wxT("wxBU_AUTODRAW")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxBU_AUTODRAW));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Left-justifies the bitmap label. WIN32 only."),
            wxVariant((bool) false, wxT("wxBU_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxBU_LEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Right-justifies the bitmap label. WIN32 only."),
            wxVariant((bool) false, wxT("wxBU_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxBU_RIGHT));
        
        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }
    
    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

    SetPropertyLong(wxT("Width"), ConvertUnitX(20, false, parent), false);
}


/// Called when the user has changed a property.
wbApplyValue wbContextHelpButtonProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    return wbBitmapButtonProxy::ApplyProperty(prop, oldValue, recreate);
}

/// Generate C++ code for this element.
wxString wbContextHelpButtonProxy::GenerateCPPCode(int codeStyle)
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
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList, NULL, false ); // Don't allow 2-step construction (no default ctor)

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbContextHelpButtonProxy::GetEnglishDescriptionElement()
{
    wxString idName = GetPropertyString(wxT("Id name"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
    wxSize sz = GetSize();
    int width = sz.x;
    int height = sz.y;
    // wxPoint pt = GetPosition();
    wxString platforms = GetPropertyString(wxT("Platform"));

    wxString str;
    str << wxT("This wxContextHelpButton");
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" has");

    if (width == -1)
        str << wxT(" default width,");
    else
        str << wxT(" width=") << sz.x << wxT(",");
    if (height == -1)
        str << wxT(" default height,");
    else
        str << wxT(" height=") << sz.y << wxT(",");

    str << wxT(" and the label will be");

    if (style & wxBU_RIGHT)
        str << wxT(" right-aligned");
    else if (style & wxBU_LEFT)
        str << wxT(" left-aligned");
    else
        str << wxT(" centred");
    if (style & wxBU_TOP)
        str << wxT(" and top-aligned");
    else if (style & wxBU_BOTTOM)
        str << wxT(" and bottom-aligned");
    str << wxT(".");
    if (style & wxBU_AUTODRAW)
        str << wxT(" The 3D look will be drawn automatically.");

    if (platforms.IsEmpty())
        str << wxT(" It will be shown on all platforms.");
    else
        str << wxT(" It will be shown only if one or more of ") << platforms << wxT(" is defined.");

    wbConvertTextToHTML(str);
    return str;
}

IMPLEMENT_DYNAMIC_CLASS(wbBitmapButtonProxy, wbControlProxy)

/// Creates the element.
bool wbBitmapButtonProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wxBitmap bitmap(nobitmap_xpm);

        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxBitmapButton(parent, GetSuitableId(inEditor), bitmap, pt, sz, style);
        if (!inEditor && GetPropertyBool(wxT("Default")))
            ((wxBitmapButton*) m_window)->SetDefault();

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbBitmapButtonProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_BITMAPBUTTON"), -1, wxT("wxBitmapButton"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The image file for the normal state."),
        wxVariant(wxT(""), wxT("Bitmap")),
        wxT("image") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The image file for the selected state."),
        wxVariant(wxT(""), wxT("Bitmap (selected)")),
        wxT("image") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The image file for the focused state."),
        wxVariant(wxT(""), wxT("Bitmap (focused)")),
        wxT("image") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The image file for the disabled state."),
        wxVariant(wxT(""), wxT("Bitmap (disabled)")),
        wxT("image") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The image file for the hover state. This is new to wxWidgets 2.8.0."),
        wxVariant(wxT(""), wxT("Bitmap (hover)")),
        wxT("image") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Make this button the default."),
        wxVariant((bool) false, wxT("Default"))));

    AddHelpProperties();
    AddVariableProperties();
    AddVisualProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("If this is specified, the button will be drawn automatically using the label bitmap only, providing a 3D-look border. If this style is not specified, the button will be drawn without borders and using all provided bitmaps. WIN32 only."),
            wxVariant((bool) true, wxT("wxBU_AUTODRAW")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxBU_AUTODRAW));
        
        // Doesn't currently work, but _should_
#if 0
        wbProperty* exactFitProp = GetProperties().AddProperty(
            new wbProperty(
            _("Creates the button as small as possible instead of making it of the standard size (which is the default behaviour). wxWidgets 2.5.2 and greater only."),
            wxVariant((bool) true, wxT("wxBU_EXACTFIT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxBU_EXACTFIT));
        exactFitProp->SetMinMaxVersion(wxT("2.5.2"), wxT(""));
#endif
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Left-justifies the bitmap label. WIN32 only."),
            wxVariant((bool) false, wxT("wxBU_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxBU_LEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Right-justifies the bitmap label. WIN32 only."),
            wxVariant((bool) false, wxT("wxBU_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxBU_RIGHT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Aligns the bitmap label to the top of the button. WIN32 only."),
            wxVariant((bool) false, wxT("wxBU_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxBU_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Aligns the bitmap label to the bottom of the button. WIN32 only."),
            wxVariant((bool) false, wxT("wxBU_BOTTOM")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxBU_BOTTOM));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a flat button, on Windows and GTK+."),
            wxVariant((bool) false, wxT("wxNO_BORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxNO_BORDER));
        
        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}


/// Called when the user has changed a property.
wbApplyValue wbBitmapButtonProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxBitmapButton* button = (wxBitmapButton*) m_window;
    if (!button)
        return wbFAIL;

    wxString name(prop->GetName());

    if (name == wxT("Bitmap"))
    {
        bool isLoaded = false;
        wxString filename(prop->GetValue());
        if (!filename.IsEmpty())
        {
            wxBitmap bitmap;
            if (LoadBitmapOrResource(bitmap, filename) && !bitmap.IsNull())
            {
                isLoaded = true;
                button->SetBitmapLabel(bitmap);
                button->Refresh();
            }
        }
        if (!isLoaded)
        {
            wxBitmap bitmap(nobitmap_xpm);
            button->SetBitmapLabel(bitmap);
        }
        
        return wbOK;
    }
    else if (name == wxT("Bitmap (selected)"))
    {
        bool isLoaded = false;
        wxString filename(prop->GetValue());
        if (!filename.IsEmpty())
        {
            wxBitmap bitmap;
            if (LoadBitmapOrResource(bitmap, filename) && !bitmap.IsNull())
            {
                isLoaded = true;
                button->SetBitmapSelected(bitmap);
                button->Refresh();
            }
        }
#if wxCHECK_VERSION(2,9,0)
        // Unfortunately on Mac, we can't set a null bitmap.
#ifndef __WXMAC__
        if (!isLoaded)
        {
            button->SetBitmapSelected(wxNullBitmap);
        }
#endif
#else
        // Only bother doing this if there was previously a bitmap
        if (!isLoaded)
        {
            wxBitmap bitmap(nobitmap_xpm);
            button->SetBitmapSelected(filename.IsEmpty() ? wxNullBitmap : bitmap);
        }
#endif
        return wbOK;
    }
    else if (name == wxT("Bitmap (focused)"))
    {
        bool isLoaded = false;
        wxString filename(prop->GetValue());
        if (!filename.IsEmpty())
        {
            wxBitmap bitmap;
            if (LoadBitmapOrResource(bitmap, filename) && !bitmap.IsNull())
            {
                isLoaded = true;
                button->SetBitmapFocus(bitmap);
                button->Refresh();
            }
        }
#if wxCHECK_VERSION(2,9,0)
        // Unfortunately on Mac, we can't set a null bitmap.
#ifndef __WXMAC__
        if (!isLoaded)
        {
            button->SetBitmapFocus(wxNullBitmap);
        }
#endif
#else
        if (!isLoaded)
        {
            wxBitmap bitmap(nobitmap_xpm);
            button->SetBitmapFocus(filename.IsEmpty() ? wxNullBitmap : bitmap);
        }
#endif
        return wbOK;
    }
    else if (name == wxT("Bitmap (disabled)"))
    {
        bool isLoaded = false;
        wxString filename(prop->GetValue());
        if (!filename.IsEmpty())
        {
            wxBitmap bitmap;
            if (LoadBitmapOrResource(bitmap, filename) && !bitmap.IsNull())
            {
                isLoaded = true;
                button->SetBitmapDisabled(bitmap);
                button->Refresh();
            }
        }
#if wxCHECK_VERSION(2,9,0)
        // Unfortunately on Mac, we can't set a null bitmap.
#ifndef __WXMAC__
        if (!isLoaded)
        {
            button->SetBitmapDisabled(wxNullBitmap);
        }
#endif
#else
        if (!isLoaded)
        {
            wxBitmap bitmap(nobitmap_xpm);
            button->SetBitmapDisabled(filename.IsEmpty() ? wxNullBitmap : bitmap);
        }
#endif
        return wbOK;
    }
    else if (name == wxT("Bitmap (hover)"))
    {
#if wxCHECK_VERSION(2,8,0)
        bool isLoaded = false;
        wxString filename(prop->GetValue());
        if (!filename.IsEmpty())
        {
            wxBitmap bitmap;
            if (LoadBitmapOrResource(bitmap, filename) && !bitmap.IsNull())
            {
                isLoaded = true;
                button->SetBitmapHover(bitmap);
                button->Refresh();
            }
        }
#if wxCHECK_VERSION(2,9,0)
        // Unfortunately on Mac, we can't set a null bitmap.
#ifndef __WXMAC__
        if (!isLoaded)
        {
            button->SetBitmapHover(wxNullBitmap);
        }
#endif
#else
        if (!isLoaded)
        {
            wxBitmap bitmap(nobitmap_xpm);
            button->SetBitmapHover(filename.IsEmpty() ? wxNullBitmap : bitmap);
        }
#endif
#endif
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbBitmapButtonProxy::GenerateCPPCode(int codeStyle)
{
    wbDialogModuleClientData* clientData = GetClientData();

    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
    wxString bitmapFilenameSelected = GetPropertyString(wxT("Bitmap (selected)"));
    wxString bitmapFilenameFocused = GetPropertyString(wxT("Bitmap (focused)"));
    wxString bitmapFilenameDisabled = GetPropertyString(wxT("Bitmap (disabled)"));
    wxString bitmapFilenameHover = GetPropertyString(wxT("Bitmap (hover)"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    wxString bitmapAssignment = GenerateBitmapAssignment(bitmapFilename, this, true);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + bitmapAssignment + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") + styleList);

    if (!bitmapFilenameSelected.IsEmpty())
    {
        str << wxT("\twxBitmap ") << thisVariable << wxT("BitmapSel(") << GenerateBitmapAssignment(bitmapFilenameSelected, this, true) << wxT(");\n");
        str << wxT("\t") << thisVariable << wxT("->SetBitmapSelected(") << thisVariable << wxT("BitmapSel);\n");
    }
    if (!bitmapFilenameFocused.IsEmpty())
    {
        str << wxT("\twxBitmap ") << thisVariable << wxT("BitmapFocus(") << GenerateBitmapAssignment(bitmapFilenameFocused, this, true) << wxT(");\n");
        str << wxT("\t") << thisVariable << wxT("->SetBitmapFocus(") << thisVariable << wxT("BitmapFocus);\n");
    }
    if (!bitmapFilenameDisabled.IsEmpty())
    {
        str << wxT("\twxBitmap ") << thisVariable << wxT("BitmapDisabled(") << GenerateBitmapAssignment(bitmapFilenameDisabled, this, true) << wxT(");\n");
        str << wxT("\t") << thisVariable << wxT("->SetBitmapDisabled(") << thisVariable << wxT("BitmapDisabled);\n");
    }

    if (!bitmapFilenameHover.IsEmpty())
    {
        str << wxT("\twxBitmap ") << thisVariable << wxT("BitmapHover(") << GenerateBitmapAssignment(bitmapFilenameHover, this, true) << wxT(");\n");
        str << wxT("\t") << thisVariable << wxT("->SetBitmapHover(") << thisVariable << wxT("BitmapHover);\n");
    }

    if (GetPropertyBool(wxT("Default")))
        str << wxT("\t") << thisVariable << wxT("->SetDefault();\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);

    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Returns all the image filenames referenced by this object.
void wbBitmapButtonProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
#if 0
    bool useXRC = GetUseXRC();
    if (useXRC)
        return;
#endif

    wbWindowProxy::EnumerateImageFilenames(filenames, imageType);

    if (imageType & wbIMAGE_BITMAP)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
        wxString bitmapFilenameSel = GetPropertyString(wxT("Bitmap (selected)"));
        wxString bitmapFilenameFocus = GetPropertyString(wxT("Bitmap (focused)"));
        wxString bitmapFilenameDisabled = GetPropertyString(wxT("Bitmap (disabled)"));
        wxString bitmapFilenameHover = GetPropertyString(wxT("Bitmap (hover)"));
        wbAddNonDuplicateString(filenames, bitmapFilename);
        wbAddNonDuplicateString(filenames, bitmapFilenameSel);
        wbAddNonDuplicateString(filenames, bitmapFilenameFocus);
        wbAddNonDuplicateString(filenames, bitmapFilenameDisabled);
        wbAddNonDuplicateString(filenames, bitmapFilenameHover);
    }
}

/// Make an English description of the control or sizer.
wxString wbBitmapButtonProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString filename = GetPropertyString(wxT("Bitmap"));
    wxString idName = GetPropertyString(wxT("Id name"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This bitmap button") ;
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" has");

    if (width == -1)
        str << wxT(" default width,");
    else
        str << wxT(" width=") << width << wxT(",");
    if (height == -1)
        str << wxT(" default height,");
    else
        str << wxT(" height=") << height << wxT(",");

    str << wxT(" and the label will be");

    if (style & wxBU_RIGHT)
        str << wxT(" right-aligned");
    else if (style & wxBU_LEFT)
        str << wxT(" left-aligned");
    else
        str << wxT(" centred");
    if (style & wxBU_TOP)
        str << wxT(" and top-aligned");
    else if (style & wxBU_BOTTOM)
        str << wxT(" and bottom-aligned");
    str << wxT(".");
    if (style & wxBU_AUTODRAW)
        str << wxT(" The 3D look will be drawn automatically.");
    if (!filename.IsEmpty())
        str << wxT(" The image used for this button is ") << filename << wxT(".");
    else
        str << wxT(" There is no image assigned to this button.");

    wbConvertTextToHTML(str);
    return str;
}


IMPLEMENT_DYNAMIC_CLASS(wbCheckBoxProxy, wbControlProxy)

/// Creates the element.
bool wbCheckBoxProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxCheckBox(parent, GetSuitableId(inEditor), label, pt, sz, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbCheckBoxProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_CHECKBOX"), -1, wxT("wxCheckBox"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The checkbox label."),
        wxVariant(_("Checkbox"), wxT("Label")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial value."),
        wxVariant((bool) false, wxT("Initial value"))));

    AddHelpProperties();
    AddVariableProperties();
    AddVisualProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Aligns the checkbox to the right of the label."),
            wxVariant((bool) false, wxT("wxALIGN_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxALIGN_RIGHT));
        
        wbProperty* prop = GetProperties().AddProperty(
            new wbProperty(
            _("Creates the control as a two-state checkbox."),
            wxVariant((bool) false, wxT("wxCHK_2STATE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("state-count"), // exclusivity group name
            wxCHK_2STATE));
        prop->SetMinMaxVersion(wxT("2.5.0"), wxT(""));
        
        prop = GetProperties().AddProperty(
            new wbProperty(
            _("Creates the control as a three-state checkbox."),
            wxVariant((bool) false, wxT("wxCHK_3STATE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("state-count"), // exclusivity group name
            wxCHK_3STATE));
        prop->SetMinMaxVersion(wxT("2.5.0"), wxT(""));
        
        prop = GetProperties().AddProperty(
            new wbProperty(
            _("Allows the user to set the third state for a three-state checkbox."),
            wxVariant((bool) false, wxT("wxCHK_ALLOW_3RD_STATE_FOR_USER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCHK_ALLOW_3RD_STATE_FOR_USER));
        prop->SetMinMaxVersion(wxT("2.5.0"), wxT(""));
        
        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbCheckBoxProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Label"));
}

/// Called when the user has changed a property.
wbApplyValue wbCheckBoxProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxCheckBox* buttonCB = wxDynamicCast(m_window, wxCheckBox);
    wxToggleButton* buttonTB = wxDynamicCast(m_window, wxToggleButton);

    wxString name(prop->GetName());

    if (name == wxT("Label"))
    {
        if (buttonCB)
        {
            if (recreate && IsVisibleForPlatform())
                RecreateElement();
            else
                buttonCB->SetLabel(ExtractLabel(prop->GetValue()));
        }
        else if (buttonTB)
        {
            if (recreate && IsVisibleForPlatform())
                RecreateElement();
            else
                buttonTB->SetLabel(ExtractLabel(prop->GetValue()));
        }

        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        if (buttonCB)
            buttonCB->SetValue(prop->GetVariant().GetBool());
        else if (buttonTB)
            buttonTB->SetValue(prop->GetVariant().GetBool());
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbCheckBoxProxy::GenerateCPPCode(int codeStyle)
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
    bool initialValue = GetPropertyBool(wxT("Initial value"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(label) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << wxT("\t") << thisVariable << wxT("->SetValue(") ;
    if (initialValue)
        str << wxT("true");
    else
        str << wxT("false");
    str << wxT(");\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbCheckBoxProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;
    str << wxT("'") << label << wxT("'");
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" has");

    if (width == -1)
        str << wxT(" default width,");
    else
        str << wxT(" width=") << width << wxT(",");
    if (height == -1)
        str << wxT(" default height,");
    else
        str << wxT(" height=") << height << wxT(".");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbCheckBoxProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_CHECKBOX_CLICKED,
        wxT("wxEVT_COMMAND_CHECKBOX_CLICKED"),
        wxT("EVT_CHECKBOX( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Click"),
        _("This handler is called when the user clicks on the checkbox."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbToggleButtonProxy, wbCheckBoxProxy)

/// Creates the element.
bool wbToggleButtonProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxToggleButton(parent, GetSuitableId(inEditor), label, pt, sz, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbToggleButtonProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_TOGGLEBUTTON"), -1, wxT("wxToggleButton"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The toggle button label."),
        wxVariant(wxT("Toggle"), wxT("Label")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial value."),
        wxVariant((bool) false, wxT("Initial value"))));

    AddHelpProperties();
    AddVariableProperties();
    AddVisualProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Left-align the label."),
            wxVariant((bool) false, wxT("wxBU_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("button-alignment-horiz"), // exclusivity group name
            wxBU_LEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Right-align the label."),
            wxVariant((bool) false, wxT("wxBU_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("button-alignment-horiz"), // exclusivity group name
            wxBU_RIGHT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Top-align the label."),
            wxVariant((bool) false, wxT("wxBU_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("button-alignment-vert"), // exclusivity group name
            wxBU_TOP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Bottom-align the label."),
            wxVariant((bool) false, wxT("wxBU_BOTTOM")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("button-alignment-vert"), // exclusivity group name
            wxBU_BOTTOM));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Make the button fit exactly around the text."),
            wxVariant((bool) false, wxT("wxBU_EXACTFIT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxBU_EXACTFIT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a flat button, on Windows and GTK+."),
            wxVariant((bool) false, wxT("wxNO_BORDER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxNO_BORDER));
        
        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

/// Generate C++ code for this element.
wxString wbToggleButtonProxy::GenerateCPPCode(int codeStyle)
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
    bool initialValue = GetPropertyBool(wxT("Initial value"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(label) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << wxT("\t") << thisVariable << wxT("->SetValue(") ;
    if (initialValue)
        str << wxT("true");
    else
        str << wxT("false");
    str << wxT(");\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Enumerate all event handler information
void wbToggleButtonProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_TOGGLEBUTTON_CLICKED,
        wxT("wxEVT_COMMAND_CHECKBOX_CLICKED"),
        wxT("EVT_TOGGLEBUTTON( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Click"),
        _("This handler is called when the user clicks on the toggle button."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbChoiceProxy, wbControlProxy)

/// Creates the element.
bool wbChoiceProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxChoice(parent, GetSuitableId(inEditor), pt, sz, 0, NULL, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbChoiceProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_CHOICE"), -1, wxT("wxChoice"));

    GetProperties().AddProperty(
        new wbProperty(
        _("A list of strings, separated by the pipe (|) character."),
        wxVariant(wxT(""), wxT("Strings")),
        wxT("stringlist") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial selection."),
        wxVariant(wxT(""), wxT("Initial value"))));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));

        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbChoiceProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Strings"));
    properties.Add(wxT("Initial value"));
}

/// Called when the user has changed a property.
wbApplyValue wbChoiceProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxChoice* choice = (wxChoice*) m_window;
    wxString name(prop->GetName());
    if (name == wxT("Strings"))
    {
        wxArrayString strArray;
        SplitStrings(prop->GetValue(), strArray);
        size_t i;
        for (i = 0; i < strArray.GetCount(); i++)
            strArray[i] = ExtractLabel(strArray[i]);
        
        if (choice)
        {
            choice->Clear();
#ifdef __WXMSW__
            choice->Append(strArray);
#else
            size_t i, len = strArray.GetCount();
            for (i = 0; i < len; i++)
                choice->Append(strArray[i]);
#endif
            wxString initialValue = ExtractLabel(GetPropertyString(wxT("Initial value")));
            if (!initialValue.IsEmpty() && choice->FindString(initialValue) > -1)
                choice->SetStringSelection(initialValue);
        }

        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        wxString initialValue = ExtractLabel(prop->GetValue());
        if (choice && !initialValue.IsEmpty() && choice->FindString(initialValue) >= 0)
        {
            choice->SetStringSelection(initialValue);
        }
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbChoiceProxy::GenerateCPPCode(int codeStyle)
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

    wxString version = GetTargetVersion();

    wxString newWindowCode;

    if (wbVersionGt(wxT("2.5.0"), version) && !wbVersionAny(version))
    {
        newWindowCode = GenerateCPPNewWindow(thisVariable, className,
            parentVariable + wxString(wxT(", ")) +
            idName + wxString(wxT(", "))  +
            posStr + wxString(wxT(", ")) + szStr + wxString(wxT(", ")) +
            GetStringArrayVariable(thisVariable) + wxString(wxT(".Count(), ")) + GetStringArrayVariable(thisVariable) + wxString(wxT(".GetStringArray(), ")) + styleList,
            & propertiesUsed);
    }
    else
    {    
        newWindowCode = GenerateCPPNewWindow(thisVariable, className,
            parentVariable + wxString(wxT(", ")) +
            idName + wxString(wxT(", "))  +
            posStr + wxString(wxT(", ")) + szStr + wxString(wxT(", ")) +
            GetStringArrayVariable(thisVariable) + wxString(wxT(", ")) + styleList,
            & propertiesUsed);
    }

    if (propertiesUsed.Index(wxT("Strings")) == wxNOT_FOUND)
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

/// Make an English description of the control or sizer.
wxString wbChoiceProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;
    str << wxT("This wxChoice") ;
    
    if (!idName.IsEmpty())
        str << wxT(" (") << idName << wxT(")");
    str << wxT(" has");

    if (width == -1)
        str << wxT(" default width,");
    else
        str << wxT(" width=") << width << wxT(",");
    if (height == -1)
        str << wxT(" default height,");
    else
        str << wxT(" height=") << height << wxT(".");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbChoiceProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_CHOICE_SELECTED,
        wxT("wxEVT_COMMAND_CHOICE_SELECTED"),
        wxT("EVT_CHOICE( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Selected"),
        _("This handler is called when the user selects an item in the choice control."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbComboBoxProxy, wbChoiceProxy)

/// Creates the element.
bool wbComboBoxProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
#if defined(__WXMAC__) && wxCHECK_VERSION(2,9,0)
        style &= ~wxCB_SORT;
#endif
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxComboBox(parent, GetSuitableId(inEditor), wxT(""), pt, sz, 0, NULL, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbComboBoxProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_COMBOBOX"), -1, wxT("wxComboBox"));

    GetProperties().AddProperty(
        new wbProperty(
        _("A list of strings, separated by the pipe (|) character."),
        wxVariant(wxT(""), wxT("Strings")),
        wxT("stringlist") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial selection."),
        wxVariant(wxT(""), wxT("Initial value"))));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a combobox with a permanently displayed list. Windows only."),
            wxVariant((bool) false, wxT("wxCB_SIMPLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("combo-style"), // exclusivity group name
            wxCB_SIMPLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a combobox with a drop-down list."),
            wxVariant((bool) true, wxT("wxCB_DROPDOWN")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("combo-style"), // exclusivity group name
            wxCB_DROPDOWN));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Same as wxCB_DROPDOWN but only the strings specified as the combobox choices can be selected, it is impossible to select (even from a program) a string which is not in the choices list."),
            wxVariant((bool) false, wxT("wxCB_READONLY")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("combo-style"), // exclusivity group name
            wxCB_READONLY));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Sorts the entries in the list alphabetically."),
            wxVariant((bool) false, wxT("wxCB_SORT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCB_SORT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The control will generate the event wxEVT_COMMAND_TEXT_ENTER (otherwise pressing Enter key is either processed internally by the control or used for navigation between dialog controls). Windows only."),
            wxVariant((bool) false, wxT("wxTE_PROCESS_ENTER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_PROCESS_ENTER));
        
        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbComboBoxProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Strings"));
    properties.Add(wxT("Initial value"));
}


/// Called when the user has changed a property.
wbApplyValue wbComboBoxProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());

    wxComboBox* comboBox = (wxComboBox*) m_window;
    if (name == wxT("Strings"))
    {
        wxArrayString strArray;
        SplitStrings(prop->GetValue(), strArray);
        if (comboBox)
        {
            size_t j;
            for (j = 0; j < strArray.GetCount(); j++)
                strArray[j] = ExtractLabel(strArray[j]);

            comboBox->Clear();
#ifdef __WXMSW__
            comboBox->Append(strArray);
#else
            size_t i, len = strArray.GetCount();
            for (i = 0; i < len; i++)
                comboBox->Append(strArray[i]);
#endif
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
wxString wbComboBoxProxy::GenerateCPPCode(int codeStyle)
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

    wxString items = GetPropertyString(wxT("Strings"));
    wxString strArray = GenerateStringArray(GetStringArrayVariable(thisVariable), items);
    wxArrayString propertiesUsed;
    
    wxString newWindowCode = GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(initialValue) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        GetStringArrayVariable(thisVariable) + wxT(", ") + styleList,
        & propertiesUsed);

    if (propertiesUsed.Index(wxT("Strings")) == wxNOT_FOUND)
        str << strArray;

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
wxString wbComboBoxProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    // long idValue = GetPropertyLong(wxT("Id value"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This wxComboBox") ;
    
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

    if (style & wxCB_SIMPLE)
        str << wxT("Displays a list permanently.");
    if (style & wxCB_DROPDOWN)
        str << wxT("Displays a drop-down list.");
    if (style & wxCB_READONLY)
        str << _("The combobox is read-only.");
    if (style & wxCB_SORT)
        str << wxT("Strings will be sorted alphabetically.");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbComboBoxProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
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

IMPLEMENT_DYNAMIC_CLASS(wbRadioBoxProxy, wbControlProxy)

/// Creates the element.
bool wbRadioBoxProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        int dimCount = (int) GetPropertyLong(wxT("Major dimension count"));
        wxString items = GetPropertyString(wxT("Items"));
        wxArrayString itemsArray;
        SplitStrings(items, itemsArray);
        size_t i;
        for (i = 0; i < itemsArray.GetCount(); i++)
            itemsArray[i] = ExtractLabel(itemsArray[i]);

        wxString* itemsArray2 = wbGetStringArray(itemsArray);
        m_window = new wxRadioBox(parent, GetSuitableId(inEditor), label, pt, sz,
            itemsArray.GetCount(), itemsArray2, dimCount, style);
        delete[] itemsArray2;

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbRadioBoxProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_RADIOBOX"), -1, wxT("wxRadioBox"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The radiobox label."),
        wxVariant(wxT("Radiobox"), wxT("Label")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The number of rows or columns, depending on whether the style is wxRA_SPECIFY_ROWS or wxRA_SPECIFY_COLS."),
        wxVariant((long) 1, wxT("Major dimension count")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("A list of labels, separated by the pipe (|) character."),
        wxVariant(wxT("&One|&Two"), wxT("Items")),
        wxT("stringlist") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Zero-based index for the initial selection."),
        wxVariant((long) 0, wxT("Initial value")),
        wxT("") // editor
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies that the major dimension is rows."),
            wxVariant((bool) true, wxT("wxRA_SPECIFY_ROWS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("radiobox-style"), // exclusivity group name
            wxRA_SPECIFY_ROWS));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies that the major dimension is columns."),
            wxVariant((bool) false, wxT("wxRA_SPECIFY_COLS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("radiobox-style"), // exclusivity group name
            wxRA_SPECIFY_COLS));
        
        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbRadioBoxProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Label"));
    properties.Add(wxT("Items"));
//    properties.Add(wxT("Initial value"));
}

/// Called when the user has changed a property.
wbApplyValue wbRadioBoxProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxRadioBox* radioBox = (wxRadioBox*) m_window;

    wxString name(prop->GetName());

    if (name == wxT("Label"))
    {
        if (radioBox)
        {
            radioBox->wxControl::SetLabel(ExtractLabel(prop->GetValue()));
            radioBox->Refresh();
        }
        return wbOK;
    }
    else if (name == wxT("Major dimension count"))
    {
        if (recreate && IsVisibleForPlatform())
            GetPertinentProxy()->RecreateElementHierarchy();
        return wbOK;
    }
    else if (name == wxT("Items"))
    {
        if (recreate && IsVisibleForPlatform())
            GetPertinentProxy()->RecreateElementHierarchy();
        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        int sel = (int) prop->GetVariant().GetLong();
        if (sel >= 0)
        {
            if (sel < (int) radioBox->GetCount())
                radioBox->SetSelection(sel);
        }
        else
        {
            radioBox->SetSelection(0);
        }
        return wbOK;
    }
    return wbOK;
}

/// Generate C++ code for this element.
wxString wbRadioBoxProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString label = GetPropertyString(wxT("Label"));
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    int dimCount = (int) GetPropertyLong(wxT("Major dimension count"));
    int sel = (int) GetPropertyLong(wxT("Initial value"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    wxString items = GetPropertyString(wxT("Items"));

    wxString strArray = GenerateStringArray(GetStringArrayVariable(thisVariable), items);
    wxArrayString propertiesUsed;

    wxString dimCountStr = wxString::Format(wxT("%d"), dimCount);

    wxString newWindowCode = GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(label) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        GetStringArrayVariable(thisVariable) + wxT(", ") + dimCountStr + wxT(", ") + styleList,
        & propertiesUsed);

    if (propertiesUsed.Index(wxT("Items")) == wxNOT_FOUND)
        str << strArray;

    str << newWindowCode;

    if (sel >= 0)
        str << wxT("\t") << thisVariable << wxT("->SetSelection(") << sel << wxT(");\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbRadioBoxProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
    wxString idName = GetPropertyString(wxT("Id name"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
    long majorDim = GetProperties().CombineStyles(wxT("Major dimension count"), GetTargetVersion());

    wxString str;
    if (label.IsEmpty())
        str << wxT("This wxRadioBox");
    else
        str << wxT("'") << label << wxT("'");
    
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

    if (style & wxRA_SPECIFY_ROWS)
        str << wxT("Number of rows: ") << majorDim;
    else if (style & wxRA_SPECIFY_COLS)
        str << wxT("Number of columns: ") << majorDim;
    str << wxT(". ");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbRadioBoxProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_RADIOBOX_SELECTED,
        wxT("wxEVT_COMMAND_RADIOBOX_SELECTED"),
        wxT("EVT_RADIOBOX( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Selected"),
        _("This handler is called when the user selects an item in the radiobox."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbRadioBoxProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
    wbControlProxy::IntegrityCheck(errors);

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorUseRadioButtons))
    {
        wbIntegrityErrorInstance inst(wbIntegrityErrorUseRadioButtons, this);
        errors.Add(inst);
    }
}
#endif

IMPLEMENT_DYNAMIC_CLASS(wbRadioButtonProxy, wbControlProxy)

/// Creates the element.
bool wbRadioButtonProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxRadioButton(parent, GetSuitableId(inEditor), label, pt, sz, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbRadioButtonProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_RADIOBUTTON"), -1, wxT("wxRadioButton"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The radio button label."),
        wxVariant(wxT("Radiobutton"), wxT("Label")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial value."),
        wxVariant((bool) false, wxT("Initial value"))));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies the start of a group of radio buttons."),
            wxVariant((bool) false, wxT("wxRB_GROUP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("radiobutton-style"), // exclusivity group name
            wxRB_GROUP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("If your radio buttons are not consecutive siblings, they cannot form a group under Windows and you should use this style to indicate that each of them is handled individually."),
            wxVariant((bool) false, wxT("wxRB_SINGLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("radiobutton-style"), // exclusivity group name
            wxRB_SINGLE));
        
        AddBasicWindowProperties(wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbRadioButtonProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Label"));
}

/// Called when the user has changed a property.
wbApplyValue wbRadioButtonProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxRadioButton* button = (wxRadioButton*) m_window;

    wxString name(prop->GetName());

    if (name == wxT("Label"))
    {
        if (button)
        {
            if (recreate && IsVisibleForPlatform())
                RecreateElement();
            else
                button->SetLabel(ExtractLabel(prop->GetValue()));
        }
        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        if (button)
            button->SetValue(prop->GetVariant().GetBool());
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbRadioButtonProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString label = GetPropertyString(wxT("Label"));
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    bool initialValue = GetPropertyBool(wxT("Initial value"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(label) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << wxT("\t") << thisVariable << wxT("->SetValue(") ;
    if (initialValue)
        str << wxT("true");
    else
        str << wxT("false");
    str << wxT(");\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbRadioButtonProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
    wxString idName = GetPropertyString(wxT("Id name"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    if (label.IsEmpty())
        str << wxT("This wxRadioButton");
    else
        str << wxT("'") << label << wxT("'");
    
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

    if (style & wxRB_SINGLE)
        str << wxT(" It will be treated as an individual radio button.");
    if (style & wxRB_GROUP)
        str << wxT(" This radio button starts a group.");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbRadioButtonProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_RADIOBUTTON_SELECTED,
        wxT("wxEVT_COMMAND_RADIOBUTTON_SELECTED"),
        wxT("EVT_RADIOBUTTON( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Selected"),
        _("This handler is called when the user selects an item in the radio button."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbListBoxProxy, wbControlProxy)

/// Creates the element.
bool wbListBoxProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxListBox(parent, GetSuitableId(inEditor), pt, sz,
            0, NULL, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbListBoxProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_LISTBOX"), -1, wxT("wxListBox"));

    GetProperties().AddProperty(
        new wbProperty(
        _("An initial list of strings, separated by the pipe (|) character."),
        wxVariant(wxT(""), wxT("Strings")),
        wxT("stringlist") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial selection."),
        wxVariant(wxT(""), wxT("Initial value"))));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a single-selection listbox."),
            wxVariant((bool) true, wxT("wxLB_SINGLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbox-style"), // exclusivity group name
            wxLB_SINGLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a multiple-selection listbox."),
            wxVariant((bool) false, wxT("wxLB_MULTIPLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbox-style"), // exclusivity group name
            wxLB_MULTIPLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies an extended-selection listbox. The user can select multiple items using the SHIFT key and the mouse or special key combinations."),
            wxVariant((bool) false, wxT("wxLB_EXTENDED")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbox-style"), // exclusivity group name
            wxLB_EXTENDED));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Always show a vertical scrollbar."),
            wxVariant((bool) false, wxT("wxLB_ALWAYS_SB")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("vertical-scrollbar"), // exclusivity group name
            wxLB_ALWAYS_SB));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Only create a vertical scrollbar if needed."),
            wxVariant((bool) false, wxT("wxLB_NEEDED_SB")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("vertical-scrollbar"), // exclusivity group name
            wxLB_NEEDED_SB));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Create horizontal scrollbar if contents are too wide (Windows only)."),
            wxVariant((bool) false, wxT("wxLB_HSCROLL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLB_HSCROLL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The listbox contents are sorted in alphabetical order."),
            wxVariant((bool) false, wxT("wxLB_SORT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLB_SORT));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbListBoxProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Initial value"));
    properties.Add(wxT("Strings"));
}

/// Called when the user has changed a property.
wbApplyValue wbListBoxProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxListBox* listBox = (wxListBox*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Strings"))
    {
        wxArrayString strArray;
        SplitStrings(prop->GetValue(), strArray);
        size_t i;
        for (i = 0; i < strArray.GetCount(); i++)
            strArray[i] = ExtractLabel(strArray[i]);
        if (listBox)
        {
            listBox->Set(strArray);
            wxString initialValue = ExtractLabel(GetPropertyString(wxT("Initial value")));
            if (!initialValue.IsEmpty() && listBox->FindString(initialValue) > -1)
                listBox->SetStringSelection(initialValue);
        }

        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        wxString initialValue = ExtractLabel(prop->GetValue());
        if (listBox && !initialValue.IsEmpty() && listBox->FindString(initialValue) >= 0)
        {
            listBox->SetStringSelection(initialValue);
        }
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbListBoxProxy::GenerateCPPCode(int codeStyle)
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

    wxString items = GetPropertyString(wxT("Strings"));
    wxString strArray = GenerateStringArray(GetStringArrayVariable(thisVariable), items);
    wxArrayString propertiesUsed;

    wxString newWindowCode = GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        GetStringArrayVariable(thisVariable) + wxT(", ") + styleList,
        & propertiesUsed);

    if (propertiesUsed.Index(wxT("Strings")) == wxNOT_FOUND)
        str << strArray;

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

/// Make an English description of the control or sizer.
wxString wbListBoxProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This wxListBox") ;
    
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

    if (style & wxLB_SINGLE)
        str << wxT(" It's a single-selection listbox.");
    else if (style & wxLB_MULTIPLE)
        str << wxT(" It's a multiple-selection listbox.");
    if (style & wxLB_EXTENDED)
        str << wxT(" It's an extended-selection listbox.");
    if (style & wxLB_SORT)
        str << wxT(" Strings will be sorted alphabetically.");
    if (style & wxLB_ALWAYS_SB)
        str << wxT(" It will always show a vertical scrollbar.");
    if (style & wxLB_NEEDED_SB)
        str << wxT(" It will only show a vertical scrollbar when necessary.");
    if (style & wxHSCROLL)
        str << wxT(" It will show a horizontal scrollbar.");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbListBoxProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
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
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}


IMPLEMENT_DYNAMIC_CLASS(wbCheckListBoxProxy, wbControlProxy)

/// Creates the element.
bool wbCheckListBoxProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxCheckListBox(parent, GetSuitableId(inEditor), pt, sz, 0, NULL, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbCheckListBoxProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_CHECKLISTBOX"), -1, wxT("wxCheckListBox"));

    GetProperties().AddProperty(
        new wbProperty(
        _("An initial list of strings, separated by the pipe (|) character."),
        wxVariant(wxT(""), wxT("Strings")),
        wxT("stringlist") // editor
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a single-selection listbox."),
            wxVariant((bool) true, wxT("wxLB_SINGLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbox-style"), // exclusivity group name
            wxLB_SINGLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a multiple-selection listbox."),
            wxVariant((bool) false, wxT("wxLB_MULTIPLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbox-style"), // exclusivity group name
            wxLB_MULTIPLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies an extended-selection listbox. The user can select multiple items using the SHIFT key and the mouse or special key combinations."),
            wxVariant((bool) false, wxT("wxLB_EXTENDED")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("listbox-style"), // exclusivity group name
            wxLB_EXTENDED));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Always show a vertical scrollbar."),
            wxVariant((bool) false, wxT("wxLB_ALWAYS_SB")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("vertical-scrollbar"), // exclusivity group name
            wxLB_ALWAYS_SB));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Only create a vertical scrollbar if needed."),
            wxVariant((bool) false, wxT("wxLB_NEEDED_SB")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("vertical-scrollbar"), // exclusivity group name
            wxLB_NEEDED_SB));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Create horizontal scrollbar if contents are too wide (Windows only)."),
            wxVariant((bool) false, wxT("wxLB_HSCROLL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("vertical-scrollbar"), // exclusivity group name
            wxLB_HSCROLL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The listbox contents are sorted in alphabetical order."),
            wxVariant((bool) false, wxT("wxLB_SORT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxLB_SORT));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

/// Returns the names of all translatable properties in this proxy.
void wbCheckListBoxProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Initial value"));
    properties.Add(wxT("Strings"));
}

/// Called when the user has changed a property.
wbApplyValue wbCheckListBoxProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxCheckListBox* listBox = (wxCheckListBox*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Strings"))
    {
        wxArrayString strArray;
        SplitStrings(prop->GetValue(), strArray);
        if (listBox)
            listBox->Set(strArray);

        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbCheckListBoxProxy::GenerateCPPCode(int codeStyle)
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
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    wxString items = GetPropertyString(wxT("Strings"));
    wxString strArray = GenerateStringArray(GetStringArrayVariable(thisVariable), items);
    wxArrayString propertiesUsed;

    wxString newWindowCode = GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        GetStringArrayVariable(thisVariable) + wxT(", ") + styleList,
        & propertiesUsed);

    if (propertiesUsed.Index(wxT("Strings")) == wxNOT_FOUND)
        str << strArray;

    str << newWindowCode;

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbCheckListBoxProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;
    str << wxT("This wxCheckedListBox") ;
    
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

/// Enumerate all event handler information
void wbCheckListBoxProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_LISTBOX_DOUBLECLICKED,
        wxT("wxEVT_COMMAND_LISTBOX_DOUBLECLICKED"),
        wxT("EVT_LISTBOX_DCLICK( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DoubleClicked"),
        _("This handler is called when the user double-clicks an item in the checklistbox."));
    infos->AddInfo(
        wxEVT_COMMAND_LISTBOX_SELECTED,
        wxT("wxEVT_COMMAND_LISTBOX_SELECTED"),
        wxT("EVT_LISTBOX( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Selected"),
        _("This handler is called when the user selects an item in the checklistbox."));
    infos->AddInfo(
        wxEVT_COMMAND_CHECKLISTBOX_TOGGLED,
        wxT("wxEVT_COMMAND_CHECKLISTBOX_TOGGLED"),
        wxT("EVT_CHECKLISTBOX( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Toggled"),
        _("This handler is called when the user toggles the checkbox next to an item in the checklistbox."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}


IMPLEMENT_DYNAMIC_CLASS(wbTextCtrlProxy, wbControlProxy)

/// Creates the element.
bool wbTextCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        int maxLen = (int) GetPropertyLong(wxT("Max length"));
        m_window = new wxTextCtrl(parent, GetSuitableId(inEditor), wxT(""), pt, sz, style);
        if (maxLen > 0)
            ((wxTextCtrl*) m_window)->SetMaxLength(maxLen);

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbTextCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_TEXTCTRL"), -1, wxT("wxTextCtrl"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial text for the control."),
        wxVariant(wxT(""), wxT("Initial value")),
        wxT("multiline") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The maximum number of characters that can be entered in the control. Enter zero to allow as much text as the underlying control supports."),
        wxVariant((long) 0, wxT("Max length")),
        wxT("") // editor
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a multiline text control."),
            wxVariant((bool) true, wxT("wxTE_MULTILINE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("multiline"), // exclusivity group name
            wxTE_MULTILINE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The control will generate the message wxEVENT_TYPE_TEXT_ENTER_COMMAND (otherwise pressing <Enter> is either processed internally by the control or used for navigation between dialog controls)."),
            wxVariant((bool) false, wxT("wxTE_PROCESS_ENTER")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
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
            _("The text will be echoed as asterisks."),
            wxVariant((bool) false, wxT("wxTE_PASSWORD")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_PASSWORD));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The text will not be user-editable."),
            wxVariant((bool) false, wxT("wxTE_READONLY")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_READONLY));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Use rich text control under Win32, this allows to have more than 64Kb of text in the control even under Win9x. This style is ignored under other platforms."),
            wxVariant((bool) false, wxT("wxTE_RICH")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_RICH));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Use rich text control version 2.0 or 3.0 under Win32, this style is ignored under other platforms."),
            wxVariant((bool) false, wxT("wxTE_RICH2")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_RICH2));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Highlight the URLs and generate the wxTextUrlEvents when mouse events occur over them. This style is supported under Win32 only and requires wxTE_RICH."),
            wxVariant((bool) false, wxT("wxTE_AUTO_URL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_AUTO_URL));
        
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
            _("A horizontal scrollbar will be created, so that text will not be wrapped."),
            wxVariant((bool) false, wxT("wxHSCROLL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxHSCROLL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Wrap the lines too long to be shown entirely at any position (wxUniv and wxGTK only currently)."),
            wxVariant((bool) false, wxT("wxTE_CHARWRAP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_CHARWRAP));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Wrap the lines too long to be shown entirely at word boundaries only (wxUniv and wxGTK only currently)."),
            wxVariant((bool) false, wxT("wxTE_WORDWRAP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxTE_WORDWRAP));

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
}

/// Returns the names of all translatable properties in this proxy.
void wbTextCtrlProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Initial value"));
}

/// Called when the user has changed a property.
wbApplyValue wbTextCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxTextCtrl* textCtrl = (wxTextCtrl*) m_window;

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
wxString wbTextCtrlProxy::GenerateCPPCode(int codeStyle)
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
    int maxLen = (int) GetPropertyLong(wxT("Max length"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(defaultText, true) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    if (maxLen > 0)
    {
        str << wxT("\t") << thisVariable << wxT("->SetMaxLength(") << wxString::Format(wxT("%d"), maxLen) << wxT(");\n");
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
wxString wbTextCtrlProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString value = ExtractLabel(GetPropertyString(wxT("Initial value")));
    wxString idName = GetPropertyString(wxT("Id name"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This wxTextCtrl");
    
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

    if (style & wxTE_MULTILINE)
    {
        str << wxT(" It's a");
        if (style & wxTE_READONLY)
            str << wxT(" read-only");
        str << wxT(" multi-line control.");
    }
    else
    {
        str << wxT(" It's a");
        if (style & wxTE_READONLY)
            str << wxT(" read-only");
        str << wxT(" single-line control.");
    }

    if (style & wxTE_PASSWORD)
        str << wxT(" Text will be echoed as asterisks.");
        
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
void wbTextCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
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
        wxEVT_COMMAND_TEXT_MAXLEN,
        wxT("wxEVT_COMMAND_TEXT_MAXLEN"),
        wxT("EVT_TEXT_MAXLEN( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%MaxLen"),
        _("This handler is called when the user enters more text than previously set with SetMaxLength()."));
    infos->AddInfo(
        wxEVT_COMMAND_TEXT_URL,
        wxT("wxEVT_COMMAND_TEXT_URL"),
        wxT("EVT_TEXT_URL( %ID%, %FUNCTION% )"),
        wxT("wxTextUrlEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ClickUrl"),
        _("This handler is called when the user clicks on a URL in the text control (Windows only)."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbSliderProxy, wbControlProxy)

/// Creates the element.
bool wbSliderProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        long defaultPos = GetPropertyLong(wxT("Initial value"));
        long minValue = GetPropertyLong(wxT("Minimum value"));
        long maxValue = GetPropertyLong(wxT("Maximum value"));
        m_window = new wxSlider(parent, GetSuitableId(inEditor), defaultPos, minValue, maxValue, pt, sz, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbSliderProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_SLIDER"), -1, wxT("wxSlider"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The minimum slider position."),
        wxVariant((long) 0, wxT("Minimum value")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The maximum slider position."),
        wxVariant((long) 100, wxT("Maximum value")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial slider position."),
        wxVariant((long) 0, wxT("Initial value")),
        wxT("") // editor
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays the slider horizontally."),
            wxVariant((bool) true, wxT("wxSL_HORIZONTAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("slider-orientation"), // exclusivity group name
            wxSL_HORIZONTAL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays the slider vertically."),
            wxVariant((bool) false, wxT("wxSL_VERTICAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("slider-orientation"), // exclusivity group name
            wxSL_VERTICAL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays tick marks."),
            wxVariant((bool) false, wxT("wxSL_AUTOTICKS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSL_AUTOTICKS ));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays minimum, maximum and value labels. (NB: only displays the current value label under wxGTK)."),
            wxVariant((bool) false, wxT("wxSL_LABELS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSL_LABELS ));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays ticks on the left, if a vertical slider."),
            wxVariant((bool) false, wxT("wxSL_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("ticks-orientation"), // exclusivity group name
            wxSL_LEFT ));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays ticks on the right, if a vertical slider."),
            wxVariant((bool) false, wxT("wxSL_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("ticks-orientation"), // exclusivity group name
            wxSL_RIGHT ));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Displays ticks on the top, if a horizontal slider."),
            wxVariant((bool) false, wxT("wxSL_TOP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("ticks-orientation"), // exclusivity group name
            wxSL_TOP ));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Allows the user to select a range on the slider. Windows only."),
            wxVariant((bool) false, wxT("wxSL_SELRANGE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSL_SELRANGE));
        
#if wxCHECK_VERSION(2,5,4)
        GetProperties().AddProperty(
            new wbProperty(
            _("Inverses the mininum and maximum endpoints on the slider. Not compatible with wxSL_SELRANGE."),
            wxVariant((bool) false, wxT("wxSL_INVERSE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSL_INVERSE));
#endif
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}


/// Called when the user has changed a property.
wbApplyValue wbSliderProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxSlider* slider = (wxSlider*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Minimum value") || name == wxT("Maximum value"))
    {
        int minValue = (int) GetPropertyLong(wxT("Minimum value"));
        int maxValue = (int) GetPropertyLong(wxT("Maximum value"));
        if (slider)
            slider->SetRange(minValue, maxValue);
        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        if (slider)
            slider->SetValue((int) prop->GetVariant().GetLong());
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Apply width and height properties.
wbApplyValue wbSliderProxy::ApplySizeProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
    wxString name(prop->GetName());
    if (!m_window)
        return wbUNKNOWN;

    if (name != wxT("Width") && name != wxT("Height"))
        return wbControlProxy::ApplySizeProperty(prop, oldValue, recreate);

    wxSize sz = m_window->GetSize();
    wxSize bestSz = m_window->GetBestSize();
    long height = 0;
    long width = 0;

    if (name == wxT("Width"))
    {
        height = ConvertUnitX(GetPropertyLong(wxT("Height")));
        width = ConvertUnitY(prop->GetVariant().GetLong());
    }
    else if (name == wxT("Height"))
    {
        width = ConvertUnitX(GetPropertyLong(wxT("Width")));
        height = ConvertUnitY(prop->GetVariant().GetLong());
    }

    if (height == -1 && (style & wxSL_HORIZONTAL))
        height = sz.y;
    else if (height == -1)
        height = bestSz.y;
    
    if (width == -1 && (style & wxSL_VERTICAL))
        width = sz.x;
    else if (width == -1)
        width = bestSz.x;
    
    wbSizerProxy* parentSizer = wxDynamicCast(GetParent(), wbSizerProxy);
    if (parentSizer && parentSizer->GetSizer())
    {
        parentSizer->GetSizer()->SetItemMinSize(m_window, width, height);
    }
    else
    {
        m_window->SetSize(width, height);
    }
    return wbOK;
}

/// Generate C++ code for this element.
wxString wbSliderProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    long defaultValue = GetPropertyLong(wxT("Initial value"));
    long minValue = GetPropertyLong(wxT("Minimum value"));
    long maxValue = GetPropertyLong(wxT("Maximum value"));
    wxString minValueStr = wxString::Format(wxT("%ld"), minValue);
    wxString maxValueStr = wxString::Format(wxT("%ld"), maxValue);
    wxString initialValueStr = wxString::Format(wxT("%ld"), defaultValue);
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + initialValueStr + wxT(", ") + minValueStr + wxT(", ") + maxValueStr + wxT(", ") +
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
wxString wbSliderProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    // long idValue = GetPropertyLong(wxT("Id value"));
    long minValue = GetPropertyLong(wxT("Minimum value"));
    long maxValue = GetPropertyLong(wxT("Maximum value"));
    long defaultValue = GetPropertyLong(wxT("Initial value"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This");
    
    if (style & wxSL_VERTICAL)
        str << wxT(" vertical");
    else
        str << wxT(" horizontal");
    str << wxT(" wxSlider") ;
    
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

    str << wxT(" The range is ") << minValue << wxT(" to ") << maxValue << wxT(",");
    str << wxT(" and the initial value is ") << defaultValue << wxT(".");
    if (style & wxSL_AUTOTICKS)
        str << wxT(" Ticks will be drawn.");
    if (style & wxSL_LABELS)
        str << wxT(" Values will be drawn.");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbSliderProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_SLIDER_UPDATED,
        wxT("wxEVT_COMMAND_SLIDER_UPDATED"),
        wxT("EVT_SLIDER( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Updated"),
        _("This handler is called when the user changes the slider value."));
    infos->AddInfo(
        0, // No single equivalent command
        wxT("wxEVT_SCROLL_*"),
        wxT("EVT_COMMAND_SCROLL( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Scroll"),
        _("This handler is called when the user scrolls the slider."));
    infos->AddInfo(
        wxEVT_SCROLL_TOP,
        wxT("wxEVT_SCROLL_TOP"),
        wxT("EVT_COMMAND_SCROLL_TOP( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollTop"),
        _("This handler is called when the user scrolls to the top."));
    infos->AddInfo(
        wxEVT_SCROLL_BOTTOM,
        wxT("wxEVT_SCROLL_BOTTOM"),
        wxT("EVT_COMMAND_SCROLL_BOTTOM( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollBottom"),
        _("This handler is called when the user scrolls to the bottom."));
    infos->AddInfo(
        wxEVT_SCROLL_LINEUP,
        wxT("wxEVT_SCROLL_LINEUP"),
        wxT("EVT_COMMAND_SCROLL_LINEUP( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollLineUp"),
        _("This handler is called when the user scrolls up a line."));
    infos->AddInfo(
        wxEVT_SCROLL_LINEDOWN,
        wxT("wxEVT_SCROLL_LINEDOWN"),
        wxT("EVT_COMMAND_SCROLL_LINEDOWN( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollLineDown"),
        _("This handler is called when the user scrolls down a line."));
    infos->AddInfo(
        wxEVT_SCROLL_PAGEUP,
        wxT("wxEVT_SCROLL_PAGEUP"),
        wxT("EVT_COMMAND_SCROLL_PAGEUP( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollPageUp"),
        _("This handler is called when the user scrolls up a page."));
    infos->AddInfo(
        wxEVT_SCROLL_PAGEDOWN,
        wxT("wxEVT_SCROLL_PAGEDOWN"),
        wxT("EVT_COMMAND_SCROLL_PAGEDOWN( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollPageDown"),
        _("This handler is called when the user scrolls down a page."));
    infos->AddInfo(
        wxEVT_SCROLL_THUMBTRACK,
        wxT("wxEVT_SCROLL_THUMBTRACK"),
        wxT("EVT_COMMAND_SCROLL_THUMBTRACK( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollThumbtrack"),
        _("This handler is called when the user moves the thumb."));
    infos->AddInfo(
        wxEVT_SCROLL_THUMBRELEASE,
        wxT("wxEVT_SCROLL_THUMBRELEASE"),
        wxT("EVT_COMMAND_SCROLL_THUMBRELEASE( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollThumbRelease"),
        _("This handler is called when the user releases the thumb."));
    infos->AddInfo(
        wxEVT_SCROLL_CHANGED,
        wxT("wxEVT_SCROLL_CHANGED"),
        wxT("EVT_COMMAND_SCROLL_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollChanged"),
        _("This handler is called when the user stops scrolling."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}


IMPLEMENT_DYNAMIC_CLASS(wbGaugeProxy, wbControlProxy)

/// Creates the element.
bool wbGaugeProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        long range = GetPropertyLong(wxT("Range"));
        m_window = new wxGauge(parent, GetSuitableId(inEditor), range, pt, sz, style);
        // This is applied anyway
        // long initialValue = GetPropertyLong(wxT("Initial value"));
        // ((wxGauge*)m_window)->SetValue(initialValue);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbGaugeProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_GAUGE"), -1, wxT("wxGauge"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The gauge initial value."),
        wxVariant((long) 1, wxT("Initial value")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The gauge range, from zero to the specified value."),
        wxVariant((long) 100, wxT("Range")),
        wxT("") // editor
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a horizontal gauge."),
            wxVariant((bool) true, wxT("wxGA_HORIZONTAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("slider-orientation"), // exclusivity group name
            wxGA_HORIZONTAL ));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a vertical gauge."),
            wxVariant((bool) false, wxT("wxGA_VERTICAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("slider-orientation"), // exclusivity group name
            wxGA_VERTICAL ));
#if 0        
        GetProperties().AddProperty(
            new wbProperty(
            _("Under Windows 95, creates a horizontal progress bar."),
            wxVariant((bool) false, wxT("wxGA_PROGRESSBAR")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxGA_PROGRESSBAR ));
#endif        
        GetProperties().AddProperty(
            new wbProperty(
            _("Under Windows 95, creates smooth progress bar with one pixel wide update step."),
            wxVariant((bool) false, wxT("wxGA_SMOOTH")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxGA_SMOOTH  ));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}


/// Called when the user has changed a property.
wbApplyValue wbGaugeProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxGauge* gauge = (wxGauge*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Range"))
    {
        if (gauge)
            gauge->SetRange((int) prop->GetVariant().GetLong());
        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        if (gauge)
            gauge->SetValue((int) prop->GetVariant().GetLong());
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Apply width and height properties.
wbApplyValue wbGaugeProxy::ApplySizeProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
    wxString name(prop->GetName());
    if (!m_window)
        return wbOK;

    if (name != wxT("Width") && name != wxT("Height"))
        return wbControlProxy::ApplySizeProperty(prop, oldValue, recreate);

    wxSize sz = m_window->GetSize();
    wxSize bestSz = m_window->GetBestSize();
    long height = 0;
    long width = 0;

    if (name == wxT("Width"))
    {
        height = ConvertUnitX(GetPropertyLong(wxT("Height")));
        width = ConvertUnitY(prop->GetVariant().GetLong());
    }
    else if (name == wxT("Height"))
    {
        width = ConvertUnitX(GetPropertyLong(wxT("Width")));
        height = ConvertUnitY(prop->GetVariant().GetLong());
    }

    if (height == -1 && (style & wxGA_HORIZONTAL))
        height = sz.y;
    else if (height == -1)
        height = bestSz.y;
    
    if (width == -1 && (style & wxGA_VERTICAL))
        width = sz.x;
    else if (width == -1)
        width = bestSz.x;
    
    wbSizerProxy* parentSizer = wxDynamicCast(GetParent(), wbSizerProxy);
    if (parentSizer && parentSizer->GetSizer())
    {
        parentSizer->GetSizer()->SetItemMinSize(m_window, width, height);
    }
    else
    {
        m_window->SetSize(width, height);
    }
    return wbOK;
}

/// Generate C++ code for this element.
wxString wbGaugeProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    long range = GetPropertyLong(wxT("Range"));
    long pos = GetPropertyLong(wxT("Initial value"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + wbStringToInt(range) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << wxT("\t") << thisVariable << wxT("->SetValue(") << pos << wxT(");\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbGaugeProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    long range = GetPropertyLong(wxT("Range"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This");
    
    if (style & wxGA_VERTICAL)
        str << wxT(" vertical");
    else
        str << wxT(" horizontal");
    str << wxT(" wxGauge") ;
    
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

    str << wxT(" The range is 0 to ") << range << wxT(".");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbGaugeProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}


IMPLEMENT_DYNAMIC_CLASS(wbScrollBarProxy, wbControlProxy)

/// Creates the element.
bool wbScrollBarProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        long range = GetPropertyLong(wxT("Range"));
        long initialValue = GetPropertyLong(wxT("Initial value"));
        long thumbSize = GetPropertyLong(wxT("Thumb size"));
        long pageSize = GetPropertyLong(wxT("Page size"));
        wxScrollBar* scrollBar = new wxScrollBar(parent, GetSuitableId(inEditor), pt, sz, style);
        m_window = scrollBar;
        scrollBar->SetScrollbar(initialValue, thumbSize, range, pageSize);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbScrollBarProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_SCROLLBAR"), -1, wxT("wxScrollBar"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The scrollbar initial value."),
        wxVariant((long) 0, wxT("Initial value")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The range is the total number of units associated with the view represented by the scrollbar. For a table with 15 columns, the range would be 15."),
        wxVariant((long) 100, wxT("Range")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The thumb size is the number of units that are currently visible. For the table example, the window might be sized so that only 5 columns are currently visible, in which case the application would set the thumb size to 5. When the thumb size becomes the same as or greater than the range, the scrollbar will be automatically hidden on most platforms."),
        wxVariant((long) 1, wxT("Thumb size")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The page size is the number of units that the scrollbar should scroll by, when 'paging' through the data. This value is normally the same as the thumb size length, because it is natural to assume that the visible window size defines a page."),
        wxVariant((long) 1, wxT("Page size")),
        wxT("") // editor
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();
    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a horizontal scrollbar."),
            wxVariant((bool) true, wxT("wxSB_HORIZONTAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("slider-orientation"), // exclusivity group name
            wxGA_HORIZONTAL ));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a vertical scrollbar."),
            wxVariant((bool) false, wxT("wxSB_VERTICAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("slider-orientation"), // exclusivity group name
            wxGA_VERTICAL ));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}


/// Called when the user has changed a property.
wbApplyValue wbScrollBarProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxScrollBar* scrollBar = (wxScrollBar*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Range"))
    {
        if (scrollBar)
        {
            long range = prop->GetVariant().GetLong();
            long initialValue = GetPropertyLong(wxT("Initial value"));
            long thumbSize = GetPropertyLong(wxT("Thumb size"));
            long pageSize = GetPropertyLong(wxT("Page size"));
            scrollBar->SetScrollbar(initialValue, thumbSize, range, pageSize);
        }
        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        if (scrollBar)
        {
            long range = GetPropertyLong(wxT("Range"));
            long initialValue = prop->GetVariant().GetLong();
            long thumbSize = GetPropertyLong(wxT("Thumb size"));
            long pageSize = GetPropertyLong(wxT("Page size"));
            scrollBar->SetScrollbar(initialValue, thumbSize, range, pageSize);
        }
        return wbOK;
    }
    else if (name == wxT("Thumb size"))
    {
        if (scrollBar)
        {
            long range = GetPropertyLong(wxT("Range"));
            long initialValue = GetPropertyLong(wxT("Initial value"));
            long thumbSize = prop->GetVariant().GetLong();
            long pageSize = GetPropertyLong(wxT("Page size"));
            scrollBar->SetScrollbar(initialValue, thumbSize, range, pageSize);
        }
        return wbOK;
    }
    else if (name == wxT("Page size"))
    {
        if (scrollBar)
        {
            long range = GetPropertyLong(wxT("Range"));
            long initialValue = GetPropertyLong(wxT("Initial value"));
            long thumbSize = GetPropertyLong(wxT("Thumb size"));
            long pageSize = prop->GetVariant().GetLong();
            scrollBar->SetScrollbar(initialValue, thumbSize, range, pageSize);
        }
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Apply width and height properties.
wbApplyValue wbScrollBarProxy::ApplySizeProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
    wxString name(prop->GetName());
    if (!m_window)
        return wbUNKNOWN;

    if (name != wxT("Width") && name != wxT("Height"))
        return wbControlProxy::ApplySizeProperty(prop, oldValue, recreate);

    wxSize sz = m_window->GetSize();
    wxSize bestSz = m_window->GetBestSize();
    long height = 0;
    long width = 0;

    if (name == wxT("Width"))
    {
        height = ConvertUnitX(GetPropertyLong(wxT("Height")));
        width = ConvertUnitY(prop->GetVariant().GetLong());
    }
    else if (name == wxT("Height"))
    {
        width = ConvertUnitX(GetPropertyLong(wxT("Width")));
        height = ConvertUnitY(prop->GetVariant().GetLong());
    }

    if (height == -1 && (style & wxSB_HORIZONTAL))
        height = sz.y;
    else if (height == -1)
        height = bestSz.y;
    
    if (width == -1 && (style & wxSB_VERTICAL))
        width = sz.x;
    else if (width == -1)
        width = bestSz.x;
    
    wbSizerProxy* parentSizer = wxDynamicCast(GetParent(), wbSizerProxy);
    if (parentSizer && parentSizer->GetSizer())
    {
        parentSizer->GetSizer()->SetItemMinSize(m_window, width, height);
    }
    else
    {
        m_window->SetSize(width, height);
    }
    return wbOK;
}

/// Generate C++ code for this element.
wxString wbScrollBarProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    long range = GetPropertyLong(wxT("Range"));
    long thumbSize = GetPropertyLong(wxT("Thumb size"));
    long pageSize = GetPropertyLong(wxT("Page size"));
    long initialValue = GetPropertyLong(wxT("Initial value"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    // scrollBar->SetScrollbar(initialValue, thumbSize, range, pageSize);
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    str << wxT("\t") << thisVariable << wxT("->SetScrollbar(") << initialValue;
    str << wxT(", ") << thumbSize << wxT(", ") << range << wxT(", ") << pageSize << wxT(");\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbScrollBarProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    long range = GetPropertyLong(wxT("Range"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This");
    
    if (style & wxSB_VERTICAL)
        str << wxT(" vertical");
    else
        str << wxT(" horizontal");
    str << wxT(" wxScrollBar") ;
    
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

    str << wxT(" The range is 0 to ") << range << wxT(".");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbScrollBarProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_SCROLLBAR_UPDATED,
        wxT("wxEVT_COMMAND_SCROLLBAR_UPDATED"),
        wxT("EVT_SCROLLBAR( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Updated"),
        _("This handler is called when the user changes the scrollbar value."));
    infos->AddInfo(
        0, // No single equivalent command
        wxT("wxEVT_SCROLL_*"),
        wxT("EVT_COMMAND_SCROLL( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Scroll"),
        _("This handler is called when the user scrolls the scrollbar."));
    infos->AddInfo(
        wxEVT_SCROLL_TOP,
        wxT("wxEVT_SCROLL_TOP"),
        wxT("EVT_COMMAND_SCROLL_TOP( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollTop"),
        _("This handler is called when the user scrolls to the top."));
    infos->AddInfo(
        wxEVT_SCROLL_BOTTOM,
        wxT("wxEVT_SCROLL_BOTTOM"),
        wxT("EVT_COMMAND_SCROLL_BOTTOM( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollBottom"),
        _("This handler is called when the user scrolls to the bottom."));
    infos->AddInfo(
        wxEVT_SCROLL_LINEUP,
        wxT("wxEVT_SCROLL_LINEUP"),
        wxT("EVT_COMMAND_SCROLL_LINEUP( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollLineUp"),
        _("This handler is called when the user scrolls up a line."));
    infos->AddInfo(
        wxEVT_SCROLL_LINEDOWN,
        wxT("wxEVT_SCROLL_LINEDOWN"),
        wxT("EVT_COMMAND_SCROLL_LINEDOWN( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollLineDown"),
        _("This handler is called when the user scrolls down a line."));
    infos->AddInfo(
        wxEVT_SCROLL_PAGEUP,
        wxT("wxEVT_SCROLL_PAGEUP"),
        wxT("EVT_COMMAND_SCROLL_PAGEUP( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollPageUp"),
        _("This handler is called when the user scrolls up a page."));
    infos->AddInfo(
        wxEVT_SCROLL_PAGEDOWN,
        wxT("wxEVT_SCROLL_PAGEDOWN"),
        wxT("EVT_COMMAND_SCROLL_PAGEDOWN( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollPageDown"),
        _("This handler is called when the user scrolls down a page."));
    infos->AddInfo(
        wxEVT_SCROLL_THUMBTRACK,
        wxT("wxEVT_SCROLL_THUMBTRACK"),
        wxT("EVT_COMMAND_SCROLL_THUMBTRACK( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollThumbtrack"),
        _("This handler is called when the user moves the thumb."));
    infos->AddInfo(
        wxEVT_SCROLL_THUMBRELEASE,
        wxT("wxEVT_SCROLL_THUMBRELEASE"),
        wxT("EVT_COMMAND_SCROLL_THUMBRELEASE( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollThumbRelease"),
        _("This handler is called when the user releases the thumb."));
    infos->AddInfo(
        wxEVT_SCROLL_CHANGED,
        wxT("wxEVT_SCROLL_CHANGED"),
        wxT("EVT_COMMAND_SCROLL_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxScrollEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ScrollChanged"),
        _("This handler is called when the user stops scrolling."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbSpinCtrlProxy, wbControlProxy)

/// Creates the element.
bool wbSpinCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        long minValue = GetPropertyLong(wxT("Minimum value"));
        long maxValue = GetPropertyLong(wxT("Maximum value"));
        long initialValue = GetPropertyLong(wxT("Initial value"));
        if (initialValue < minValue || initialValue > maxValue)
            initialValue = minValue;

        wxString defaultText;
        defaultText.Printf(wxT("%ld"), initialValue);

#if wxCHECK_VERSION(2,9,0) && !wxCHECK_VERSION(2,9,6)
        // On 2.9, must pass empty string or get a premature event during construction:
        // http://trac.wxwidgets.org/ticket/13589
        defaultText = wxEmptyString;
#endif

        m_window = new wxSpinCtrl(parent, GetSuitableId(inEditor), defaultText, pt, sz, style,
            minValue, maxValue, initialValue);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbSpinCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_SPINCTRL"), -1, wxT("wxSpinCtrl"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The minimum allowed value."),
        wxVariant((long) 0, wxT("Minimum value")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The maximum allowed value."),
        wxVariant((long) 100, wxT("Maximum value")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial value."),
        wxVariant((long) 0, wxT("Initial value")),
        wxT("") // editor
        ));
/*
    GetProperties().AddProperty(
        new wbProperty(
        _("The default text value."),
        wxVariant((long) 0, wxT("Default text")),
        wxT("") // editor
        ));
*/
    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The user can use arrow keys."),
            wxVariant((bool) true, wxT("wxSP_ARROW_KEYS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSP_ARROW_KEYS  ));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The value wraps at the minimum and maximum."),
            wxVariant((bool) false, wxT("wxSP_WRAP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSP_WRAP ));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}


/// Called when the user has changed a property.
wbApplyValue wbSpinCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxSpinCtrl* spinCtrl = (wxSpinCtrl*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Maximum value") || name == wxT("Minimum value"))
    {
        int minValue = (int) GetPropertyLong(wxT("Minimum value"));
        int maxValue = (int) GetPropertyLong(wxT("Maximum value"));
        if (spinCtrl)
            spinCtrl->SetRange(minValue, maxValue);
        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        if (spinCtrl)
            spinCtrl->SetValue(prop->GetVariant().GetLong());
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbSpinCtrlProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    long minValue = GetPropertyLong(wxT("Minimum value"));
    long maxValue = GetPropertyLong(wxT("Maximum value"));
    long initialValue = GetPropertyLong(wxT("Initial value"));

    if (initialValue < minValue || initialValue > maxValue)
        initialValue = minValue;

    wxString minValueStr = wxString::Format(wxT("%ld"), minValue);
    wxString maxValueStr = wxString::Format(wxT("%ld"), maxValue);
    wxString initialValueStr = wxString::Format(wxT("%ld"), initialValue);
    wxString defaultText ; // = GetPropertyString(wxT("Default text"));
    defaultText.Printf(wxT("%ld"), initialValue);

    // On 2.9.0(?) to 2.9.5, must pass empty string or get a premature event during construction:
    // http://trac.wxwidgets.org/ticket/13589
    wxString version = GetTargetVersion();
    if (wbVersionGt(version, wxT("2.9.0")) && !wbVersionGt(version, wxT("2.9.5")))
        defaultText = wxEmptyString;

    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(defaultText, false, true /* no translation */) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList + wxT(", ") +
        minValueStr + wxT(", ") + maxValueStr + wxT(", ") + initialValueStr );

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbSpinCtrlProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    // long idValue = GetPropertyLong(wxT("Id value"));
    long minValue = GetPropertyLong(wxT("Minimum value"));
    long maxValue = GetPropertyLong(wxT("Maximum value"));
    long defaultValue = GetPropertyLong(wxT("Initial value"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This");
    
    if (style & wxSP_VERTICAL)
        str << wxT(" vertical");
    else
        str << wxT(" horizontal");
    str << wxT(" wxSpinCtrl") ;
    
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

    str << wxT(" The range is ") << minValue << wxT(" to ") << maxValue << wxT(",");
    str << wxT(" and the initial value is ") << defaultValue << wxT(".");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbSpinCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_SPINCTRL_UPDATED,
        wxT("wxEVT_COMMAND_SPINCTRL_UPDATED"),
        wxT("EVT_SPINCTRL( %ID%, %FUNCTION% )"),
        wxT("wxSpinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Updated"),
        _("This handler is called when the user changes the spin control value."));
    infos->AddInfo(
        wxEVT_SCROLL_LINEUP,
        wxT("wxEVT_SCROLL_LINEUP"),
        wxT("EVT_SPIN_UP( %ID%, %FUNCTION% )"),
        wxT("wxSpinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Up"),
        _("This handler is called when the user clicks the up arrow."));
    infos->AddInfo(
        wxEVT_SCROLL_LINEDOWN,
        wxT("wxEVT_SCROLL_LINEDOWN"),
        wxT("EVT_SPIN_DOWN( %ID%, %FUNCTION% )"),
        wxT("wxSpinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Down"),
        _("This handler is called when the user clicks the down arrow."));
    infos->AddInfo(
        wxEVT_COMMAND_TEXT_UPDATED,
        wxT("wxEVT_COMMAND_TEXT_UPDATED"),
        wxT("EVT_TEXT( %ID%, %FUNCTION% )"),
        wxT("wxCommandEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%TextUpdated"),
        _("This handler is called when the user types text in the text control."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}


IMPLEMENT_DYNAMIC_CLASS(wbSpinButtonProxy, wbControlProxy)

/// Creates the element.
bool wbSpinButtonProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxSpinButton(parent, GetSuitableId(inEditor), pt, sz, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbSpinButtonProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_SPINBUTTON"), -1, wxT("wxSpinButton"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The minimum allowed value."),
        wxVariant((long) 0, wxT("Minimum value")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The maximum allowed value."),
        wxVariant((long) 100, wxT("Maximum value")),
        wxT("") // editor
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The initial value."),
        wxVariant((long) 0, wxT("Initial value")),
        wxT("") // editor
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a horizontal spin button (note that this style is not supported in wxGTK)."),
            wxVariant((bool) false, wxT("wxSP_HORIZONTAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("window-orientation"), // exclusivity group name
            wxSP_HORIZONTAL  ));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Specifies a vertical spin button."),
            wxVariant((bool) true, wxT("wxSP_VERTICAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("window-orientation"), // exclusivity group name
            wxSP_VERTICAL ));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The user can use arrow keys."),
            wxVariant((bool) false, wxT("wxSP_ARROW_KEYS")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSP_ARROW_KEYS  ));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The value wraps at the minimum and maximum."),
            wxVariant((bool) false, wxT("wxSP_WRAP")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxSP_WRAP ));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}


/// Called when the user has changed a property.
wbApplyValue wbSpinButtonProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxSpinButton* button = (wxSpinButton*) m_window;
    wxString name(prop->GetName());
    if (name == wxT("Maximum value") || name == wxT("Minimum value"))
    {
        int minValue = (int) GetPropertyLong(wxT("Minimum value"));
        int maxValue = (int) GetPropertyLong(wxT("Maximum value"));
        if (button)
            button->SetRange(minValue, maxValue);
        return wbOK;
    }
    else if (name == wxT("Initial value"))
    {
        if (button)
            button->SetValue(prop->GetVariant().GetLong());
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbSpinButtonProxy::GenerateCPPCode(int codeStyle)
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
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    long minValue = GetPropertyLong(wxT("Minimum value"));
    long maxValue = GetPropertyLong(wxT("Maximum value"));
    long initialValue = GetPropertyLong(wxT("Initial value"));

    str << wxT("\t") << thisVariable << wxT("->SetRange(") << minValue << wxT(", ") << maxValue << wxT(");\n");
    str << wxT("\t") << thisVariable << wxT("->SetValue(") << initialValue << wxT(");\n");

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);
    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbSpinButtonProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    long minValue = GetPropertyLong(wxT("Minimum value"));
    long maxValue = GetPropertyLong(wxT("Maximum value"));
    long defaultValue = GetPropertyLong(wxT("Initial value"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This");
    
    if (style & wxSP_VERTICAL)
        str << wxT(" vertical");
    else
        str << wxT(" horizontal");
    str << wxT(" wxSpinButton") ;
    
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

    str << wxT(" The range is ") << minValue << wxT(" to ") << maxValue << wxT(",");
    str << wxT(" and the default is ") << defaultValue << wxT(".");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbSpinButtonProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_SPINCTRL_UPDATED,
        wxT("wxEVT_COMMAND_SPINCTRL_UPDATED"),
        wxT("EVT_SPIN( %ID%, %FUNCTION% )"),
        wxT("wxSpinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Updated"),
        _("This handler is called when the user changes the spin button value."));
    infos->AddInfo(
        wxEVT_SCROLL_LINEUP,
        wxT("wxEVT_SCROLL_LINEUP"),
        wxT("EVT_SPIN_UP( %ID%, %FUNCTION% )"),
        wxT("wxSpinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Up"),
        _("This handler is called when the user clicks the up arrow."));
    infos->AddInfo(
        wxEVT_SCROLL_LINEDOWN,
        wxT("wxEVT_SCROLL_LINEDOWN"),
        wxT("EVT_SPIN_DOWN( %ID%, %FUNCTION% )"),
        wxT("wxSpinEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%Down"),
        _("This handler is called when the user clicks the down arrow."));
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}


IMPLEMENT_DYNAMIC_CLASS(wbStaticTextProxy, wbControlProxy)

/// Creates the element.
bool wbStaticTextProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxStaticText(parent, GetSuitableId(inEditor), label, pt, sz, style);
        int w = (int) GetPropertyLong(wxT("Wrapping width"));
        if (w != -1)
        {
            w = ConvertUnit(wxSize(w, -1)).x;
            ((wxStaticText*)m_window)->Wrap(w);
        }

        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbStaticTextProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("wxID_STATIC"), wxID_STATIC, wxT("wxStaticText"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The text label."),
        wxVariant(wxT("Static text"), wxT("Label")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The wrapping width in pixels; specify -1 for no wrapping."),
        wxVariant((long) -1, wxT("Wrapping width"))
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Align the text to the left."),
            wxVariant((bool) false, wxT("wxALIGN_LEFT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("alignment"), // exclusivity group name
            wxALIGN_LEFT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Align the text to the right."),
            wxVariant((bool) false, wxT("wxALIGN_RIGHT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("alignment"), // exclusivity group name
            wxALIGN_RIGHT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Centre the text horizontally."),
            wxVariant((bool) false, wxT("wxALIGN_CENTRE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("alignment"), // exclusivity group name
            wxALIGN_CENTRE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("By default, the control will adjust its size to exactly fit to the size of the text when SetLabel is called. If this style flag is given, the control will not change its size (this style is especially useful with controls which also have wxALIGN_RIGHT or CENTER style because otherwise they won't make sense any longer after a call to SetLabel)."),
            wxVariant((bool) false, wxT("wxST_NO_AUTORESIZE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxST_NO_AUTORESIZE));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

    // Often need wxADJUST_RESIZE for static text or
    // the dialog doesn't compensate for text length.
    // GetProperties().SetProperty(wxT("wxADJUST_MINSIZE"), (bool) true);
}

/// Returns the names of all translatable properties in this proxy.
void wbStaticTextProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Label"));
}

/// Called when the user has changed a property.
wbApplyValue wbStaticTextProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxStaticText* staticText = (wxStaticText*) m_window;

    wxString name(prop->GetName());

    if (name == wxT("Label"))
    {
        if (staticText)
        {
            staticText->SetLabel(ExtractLabel(prop->GetValue()));
            int w = (int) GetPropertyLong(wxT("Wrapping width"));
            w = ConvertUnit(wxSize(w, -1)).x;
            staticText->Wrap(w);
        }
        return wbOK;
    }
    else if (name == wxT("Wrapping width"))
    {
        if (staticText)
        {
            int w = prop->GetVariant().GetLong();
            w = ConvertUnit(wxSize(w, -1)).x;
            // if (w != -1)
            {
                // Set the label to remove newlines inserted by last wrap
                staticText->SetLabel(ExtractLabel(GetPropertyString(wxT("Label"))));
                staticText->Wrap(w);
            }
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbStaticTextProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;

    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
    {
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();
    }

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

    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);

    int w = (int) GetPropertyLong(wxT("Wrapping width"));
    if (w != -1)
    {
        if (useDialogUnits && !topProxy->GetUseSizerPixelCompatibility())
            str << wxT("\t") << thisVariable << wxT("->Wrap(wxDLG_UNIT(") << parentVariable << wxT(", wxSize(") << w << wxT(", -1)).x);\n");
        else
            str << wxT("\t") << thisVariable << wxT("->Wrap(") << w << wxT(");\n");
    }

    str << GenerateHiding(thisVariable);
    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbStaticTextProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;
    str << wxT("This wxStaticText");
    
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

    if (style & wxALIGN_RIGHT)
        str << wxT(" The text will be right-aligned.");
    else if (style & wxALIGN_CENTRE)
        str << wxT(" The text will be centred.");
    else
        str << wxT(" The text will be left-aligned.");
    if (style & wxST_NO_AUTORESIZE)
        str << wxT(" The control will retain its original size whenever SetLabel is called.");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbStaticTextProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}


IMPLEMENT_DYNAMIC_CLASS(wbStaticBitmapProxy, wbControlProxy)

/// Creates the element.
bool wbStaticBitmapProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wxBitmap bitmap(nobitmap_xpm);
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxStaticBitmap(parent, GetSuitableId(inEditor), bitmap, pt, sz, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbStaticBitmapProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("wxID_STATIC"), wxID_STATIC, wxT("wxStaticBitmap"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The image file"),
        wxVariant(wxT(""), wxT("Bitmap")),
        wxT("image") // editor
        ));

    AddHelpProperties();
    AddVariableProperties();
    AddVisualProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();
}

/// Called when the user has changed a property.
wbApplyValue wbStaticBitmapProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxStaticBitmap* staticBitmap = (wxStaticBitmap*) m_window;

    wxString name(prop->GetName());
    if (name == wxT("Bitmap"))
    {
        if (staticBitmap)
        {
            bool isLoaded = false;
            wxString filename(prop->GetValue());
            if (!filename.IsEmpty())
            {
                wxBitmap bitmap;
                if (LoadBitmapOrResource(bitmap, filename))
                {
                    isLoaded = true;
                    staticBitmap->SetBitmap(bitmap);

                    // Only set the size from the bitmap if not initially loading or creating
                    if (recreate)
                    {
                        int width = bitmap.GetWidth();
                        int height = bitmap.GetHeight();
                        wbProperty* propWidth = GetProperties().FindProperty(wxT("Width"));
                        if (propWidth)
                        {
                            wxVariant oldValue = propWidth->GetVariant();
                            propWidth->GetVariant() = wxVariant((long) ConvertUnitX(width, wbTO_DIALOG), wxT("Width"));
                            ApplyProperty(propWidth, oldValue, false);
                        }
                        wbProperty* propHeight = GetProperties().FindProperty(wxT("Height"));
                        if (propHeight)
                        {
                            wxVariant oldValue = propHeight->GetVariant();
                            propHeight->GetVariant() = wxVariant((long) ConvertUnitY(height, wbTO_DIALOG), wxT("Height"));
                            ApplyProperty(propHeight, oldValue, false);
                        }
                    }
                    
                    staticBitmap->Refresh();
                }
            }
            if (!isLoaded)
            {
                wxBitmap bitmap(nobitmap_xpm);
                staticBitmap->SetBitmap(bitmap);
            }

        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbStaticBitmapProxy::GenerateCPPCode(int codeStyle)
{
    wbDialogModuleClientData* clientData = GetClientData();

    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString thisVariable = GetIdentifierOrMember();
    wxString styleList = GetProperties().CombineStylesString(wxT("window-style"), GetTargetVersion());
    if (styleList.IsEmpty())
        styleList = wxT("0");
    wxString szStr = MakeSize(parentVariable);
    wxString posStr = MakePosition(parentVariable);
    wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateBitmapAssignment(bitmapFilename, this, true) + wxT(", ") +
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

/// Returns all the image filenames referenced by this object.
void wbStaticBitmapProxy::EnumerateImageFilenames(wxArrayString& filenames, int imageType)
{
#if 0
    bool useXRC = GetUseXRC();
    if (useXRC)
        return;
#endif

    wbWindowProxy::EnumerateImageFilenames(filenames, imageType);

    if (imageType & wbIMAGE_BITMAP)
    {
        wxString bitmapFilename = GetPropertyString(wxT("Bitmap"));
        wbAddNonDuplicateString(filenames, bitmapFilename);
    }
}

/// Make an English description of the control or sizer.
wxString wbStaticBitmapProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString filename = GetPropertyString(wxT("Bitmap"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;
    str << wxT("This wxStaticBitmap") ;
    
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

    if (!filename.IsEmpty())
        str << wxT(" The image used for this control is ") << filename << wxT(".");
    else
        str << wxT(" There is no image assigned to this control.");

    wbConvertTextToHTML(str);
    return str;
}

/// Enumerate all event handler information
void wbStaticBitmapProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

IMPLEMENT_DYNAMIC_CLASS(wbStaticLineProxy, wbControlProxy)

/// Creates the element.
bool wbStaticLineProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxStaticLine(parent, GetSuitableId(inEditor), pt, sz, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbStaticLineProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("wxID_STATIC"), wxID_STATIC, wxT("wxStaticLine"));

    AddVisualProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a horizontal line."),
            wxVariant((bool) true, wxT("wxLI_HORIZONTAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("window-orientation"), // exclusivity group name
            wxLI_HORIZONTAL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a vertical line."),
            wxVariant((bool) false, wxT("wxLI_VERTICAL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT("window-orientation"), // exclusivity group name
            wxLI_VERTICAL));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE);
    }

    AddSizerItemProperties(parent);
}


/// Called when the user has changed a property.
wbApplyValue wbStaticLineProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    // wxStaticLine* staticLine = (wxStaticLine*) m_window;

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
wxString wbStaticLineProxy::GenerateCPPCode(int codeStyle)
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
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + posStr + wxT(", ") + szStr + wxT(", ") + styleList );

    str << GenerateHiding(thisVariable);
    str << GenerateCPPCodeHelpText(false);
    str << GenerateColourSetting(thisVariable);

    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbStaticLineProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
//    wxString label = GetPropertyString(wxT("Label"));
    wxString idName = GetPropertyString(wxT("Id name"));
    long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());

    wxString str;

    str << wxT("This");
    
    if (style & wxLI_VERTICAL)
        str << wxT(" vertical");
    else
        str << wxT(" horizontal");
    str << wxT(" wxStaticLine") ;
    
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


IMPLEMENT_DYNAMIC_CLASS(wbStaticBoxProxy, wbControlProxy)

/// Creates the element.
bool wbStaticBoxProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        m_window = new wxStaticBox(parent, GetSuitableId(inEditor), label, pt, sz, style);
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbStaticBoxProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("wxID_STATIC"), wxID_STATIC, wxT("wxStaticBox"));

    GetProperties().AddProperty(
        new wbProperty(
        _("The static box label."),
        wxVariant(wxT("Static box"), wxT("Label")),
        wxT("multiline")));

    AddVisualProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS|wxFULL_REPAINT_ON_RESIZE|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
}

/// Returns the names of all translatable properties in this proxy.
void wbStaticBoxProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    wbControlProxy::EnumerateTranslatableProperties(properties);
    properties.Add(wxT("Label"));
}

/// Called when the user has changed a property.
wbApplyValue wbStaticBoxProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbWindowProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxStaticBox* staticBox = (wxStaticBox*) m_window;

    wxString name(prop->GetName());

    if (name == wxT("Label"))
    {
        if (staticBox)
            staticBox->SetLabel(ExtractLabel(prop->GetValue()));
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbStaticBoxProxy::GenerateCPPCode(int codeStyle)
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
    wxString label = GetPropertyString(wxT("Label"));
    wxString className = GetPropertyString(wxT("Class"));
    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + GenerateQuotedString(label) + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") + styleList );

    if (codeStyle & wbCODE_SIZER) str << GenerateCPPCodeAddToParent();

    str << GenerateCPPCodeHelpText(false);
    str << GenerateHiding(thisVariable);
    str << GenerateColourSetting(thisVariable);

    // If a child of a toolbar, add to toolbar
    str << GenerateCPPCodeAddControl();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbStaticBoxProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxStaticBox");
    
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

void wbStaticBoxProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbStaticBoxProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
    wbControlProxy::IntegrityCheck(errors);

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorUseStaticBoxSizer))
    {
        wbIntegrityErrorInstance inst(wbIntegrityErrorUseStaticBoxSizer, this);
        errors.Add(inst);
    }
}
#endif
