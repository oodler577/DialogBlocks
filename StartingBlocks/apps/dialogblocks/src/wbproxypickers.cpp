/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxycontrolsadv.cpp
// Purpose:     Advanced control proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxypickers.cpp,v 1.8 2007/05/27 16:37:28 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "wx/datectrl.h"
#include "wx/dateevt.h"

#if wbUSE_FONTPICKER
#include "wx/fontpicker.h"
#endif

#if wbUSE_COLOURPICKER
#include "wx/clrpicker.h"
#endif

#if wbUSE_FILEPICKER || wbUSE_DIRPICKER
#include "wx/filepicker.h"
#endif

#include "wbutils.h"

#include "wbproxypickers.h"
#include "datautils/datautils.h"

IMPLEMENT_CLASS(wbPickerCtrlProxy, wbControlProxy)

/// Push event handler.
void wbPickerCtrlProxy::PushMouseHandler(bool inEditor)
{
    PushMouseHandlerChildren(inEditor);

    wbControlProxy::PushMouseHandler(inEditor);
}

/// Pop event handler.
void wbPickerCtrlProxy::PopMouseHandler()
{
    PopMouseHandlerChildren();

    wbControlProxy::PopMouseHandler();
}


/*
 * wxDatePickerCtrl
 */

IMPLEMENT_DYNAMIC_CLASS(wbDatePickerCtrlProxy, wbPickerCtrlProxy)

/// Creates the element.
bool wbDatePickerCtrlProxy::CreateElement(bool inEditor)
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
        wxString minDateStr = GetPropertyString(wxT("Earliest date"));
        wxString maxDateStr = GetPropertyString(wxT("Latest date"));
        wxDateTime defaultDate, minDate, maxDate;
        if (!defaultDate.ParseDate(defaultDateStr))
        {
            // defaultDate = wxDateTime::Now();
        }

        minDate.ParseDate(minDateStr);
        maxDate.ParseDate(maxDateStr);

        wxDatePickerCtrl* cal = new wxDatePickerCtrl(parent, GetSuitableId(inEditor), defaultDate, pt, sz, style);
        cal->SetRange(minDate, maxDate);

        m_window = cal;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbDatePickerCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_DATECTRL"), -1, wxT("wxDatePickerCtrl"));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the default date."),
        wxVariant(wxT(""), wxT("Default date")),
        wxT("date") // editor. TODO: make date type!
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the earliest date that can be selected, for example 2005-02-07. Leave blank to specify no earliest date."),
        wxVariant(wxT(""), wxT("Earliest date")),
        wxT("date") // editor. TODO: make date type!
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the latest date that can be selected, for example 2005-02-07. Leave blank to specify no latest date."),
        wxVariant(wxT(""), wxT("Latest date")),
        wxT("date") // editor. TODO: make date type!
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a control without the month calendar drop-down but with spin arrows to change individual date components. This style is not supported by the generic version."),
            wxVariant((bool) false, wxT("wxDP_SPIN")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDP_SPIN));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a control with a month calendar drop-down part from which the user can select a date."),
            wxVariant((bool) false, wxT("wxDP_DROPDOWN")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDP_DROPDOWN));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a control with the default style that is best supported for the current platform (currently wxDP_SPIN under Windows and wxDP_DROPDOWN elsewhere)."),
            wxVariant((bool) true, wxT("wxDP_DEFAULT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDP_DEFAULT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("With this style, the control allows the user to not enter any valid date at all. Without it - the default - the control always has some valid date."),
            wxVariant((bool) false, wxT("wxDP_ALLOWNONE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDP_ALLOWNONE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Forces display of the century in the default date format. Without this style the century may not be displayed, depending on the default date representation in the system."),
            wxVariant((bool) false, wxT("wxDP_SHOWCENTURY")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDP_SHOWCENTURY));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS/*|wxFULL_REPAINT_ON_RESIZE*/|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

//    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(200, wbTO_DIALOG), false);
//    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(150, wbTO_DIALOG), false);
    SetPropertyBool(wxT("wxSUNKEN_BORDER"), (bool) false, false);
}

/// Called when the user has changed a property.
wbApplyValue wbDatePickerCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPickerCtrlProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxDatePickerCtrl* cal = (wxDatePickerCtrl*) m_window;

    wxString name(prop->GetName());

    if (prop->GetName() == wxT("Default date"))
    {
        if (cal)
        {
            wxDateTime dateTime;
            if (!prop->GetVariant().GetString().IsEmpty())
            {
                if (dateTime.ParseDate(prop->GetVariant().GetString()))
                    cal->SetValue(dateTime);
            }
        }
        return wbOK;
    }
    else if (prop->GetName() == wxT("Earliest date") || prop->GetName() == wxT("Latest date"))
    {
        if (cal)
        {
            wxDateTime minDate, maxDate;
            cal->GetRange(& minDate, & maxDate);

            wxDateTime dateTime;
            if (!prop->GetVariant().GetString().IsEmpty())
            {
                if (dateTime.ParseDate(prop->GetVariant().GetString()))
                {
                    if (prop->GetName() == wxT("Earliest date"))
                        minDate = dateTime;
                    else
                        maxDate = dateTime;
                    cal->SetRange(minDate, maxDate);                    
                }
            }
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbDatePickerCtrlProxy::GenerateCPPCode(int codeStyle)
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
    wxString minDateStr = GetPropertyString(wxT("Earliest date"));
    wxString maxDateStr = GetPropertyString(wxT("Latest date"));
    wxDateTime dateTime, minDate, maxDate;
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
    minDate.ParseDate(minDateStr);
    maxDate.ParseDate(maxDateStr);

    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + dateTimeCode + wxT(", ") +
        posStr + wxT(", ") + szStr + wxT(", ") +
        styleList );

    if (minDate.IsValid() || maxDate.IsValid())
    {
        str << wxT("\twxDateTime minDate") << thisVariable;
        if (minDate.IsValid())
        {
            int year = minDate.GetYear();
            int month = (int) minDate.GetMonth();
            int day = minDate.GetDay();
            str << wxT("(") << day << wxT(", (wxDateTime::Month) ") << month << wxT(", ") << year << wxT(");\n");
        }
        else
            str << wxT(";\n");
        str << wxT("\twxDateTime maxDate") << thisVariable;
        if (maxDate.IsValid())
        {
            int year = maxDate.GetYear();
            int month = (int) maxDate.GetMonth();
            int day = maxDate.GetDay();
            str << wxT("(") << day << wxT(", (wxDateTime::Month) ") << month << wxT(", ") << year << wxT(");\n");
        }
        else
            str << wxT(";\n");
        str << wxT("\t") << thisVariable << wxT("->SetRange(minDate") << thisVariable << wxT(", maxDate") << thisVariable << wxT(");\n");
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
wxString wbDatePickerCtrlProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxDatePickerCtrl");
    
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

void wbDatePickerCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_DATE_CHANGED,
        wxT("wxEVT_DATE_CHANGED"),
        wxT("EVT_DATE_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxDateEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DateChanged"),
        _("This handler is called when the user changes the date selection."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

#if wbUSE_FONTPICKER

/*
 * wxFontPickerCtrl
 */

IMPLEMENT_DYNAMIC_CLASS(wbFontPickerCtrlProxy, wbPickerCtrlProxy)

/// Creates the element.
bool wbFontPickerCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxString defaultFontStr = GetPropertyString(wxT("Default font"));
        wxFont font;
        if (!defaultFontStr.IsEmpty())
            wbFontSpecToFont(defaultFontStr, font);

        wxFontPickerCtrl* fontPicker = new wxFontPickerCtrl(parent, GetSuitableId(inEditor), font, pt, sz, style);

        m_window = fontPicker;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbFontPickerCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_FONTCTRL"), -1, wxT("wxFontPickerCtrl"));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the default font."),
        wxVariant(wxT(""), wxT("Default font")),
        wxT("font")
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The default style, defined as: wxFNTP_FONTDESC_AS_LABEL|wxFNTP_USEFONT_FOR_LABEL."),
            wxVariant((bool) true, wxT("wxFNTP_DEFAULT_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFNTP_DEFAULT_STYLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a text control to the left of the picker button which is managed by the wxFontPickerCtrl and which can be used by the user to specify a font."),
            wxVariant((bool) false, wxT("wxFNTP_USE_TEXTCTRL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFNTP_USE_TEXTCTRL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Keeps the label of the button updated with the fontface name and the font size."),
            wxVariant((bool) true, wxT("wxFNTP_FONTDESC_AS_LABEL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFNTP_FONTDESC_AS_LABEL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Uses the currently selected font to draw the label of the button."),
            wxVariant((bool) true, wxT("wxFNTP_USEFONT_FOR_LABEL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFNTP_USEFONT_FOR_LABEL));

        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS/*|wxFULL_REPAINT_ON_RESIZE*/|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

    SetPropertyBool(wxT("wxSUNKEN_BORDER"), (bool) false, false);
}

/// Called when the user has changed a property.
wbApplyValue wbFontPickerCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPickerCtrlProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxFontPickerCtrl* fontPicker = (wxFontPickerCtrl*) m_window;

    wxString name(prop->GetName());

    if (prop->GetName() == wxT("Default font"))
    {
        if (fontPicker)
        {
            wxFont font;
            if (!prop->GetVariant().GetString().IsEmpty() && wbFontSpecToFont(prop->GetVariant().GetString(), font))
            {
                fontPicker->SetSelectedFont(font);
            }
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbFontPickerCtrlProxy::GenerateCPPCode(int codeStyle)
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
    wxString fontStr = GetPropertyString(wxT("Default font"));
    wxString fontCode(wxT("wxFont()"));
    if (!fontStr.IsEmpty())
        fontCode = wbFontSpecToCode(fontStr);

    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + fontCode + wxT(", ") +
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
wxString wbFontPickerCtrlProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxFontPickerCtrl");
    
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

void wbFontPickerCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_FONTPICKER_CHANGED,
        wxT("wxEVT_FONTPICKER_CHANGED"),
        wxT("EVT_FONTPICKER_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxFontPickerEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%FontPickerChanged"),
        _("This handler is called when the font selection has changed."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

#endif
    // wbUSE_FONTPICKER

#if wbUSE_COLOURPICKER

/*
 * wxColourPickerCtrl
 */

IMPLEMENT_DYNAMIC_CLASS(wbColourPickerCtrlProxy, wbPickerCtrlProxy)

/// Creates the element.
bool wbColourPickerCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxString defaultColourStr = GetPropertyString(wxT("Default colour"));
        wxColour colour = *wxBLACK;
        if (!defaultColourStr.IsEmpty())
        {
            colour = heHexStringToColour(defaultColourStr);
        }

        wxColourPickerCtrl* colourPicker = new wxColourPickerCtrl(parent, GetSuitableId(inEditor), colour, pt, sz, style);

        m_window = colourPicker;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbColourPickerCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_COLOURCTRL"), -1, wxT("wxColourPickerCtrl"));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the default colour."),
        wxVariant(wxT(""), wxT("Default colour")),
        wxT("colour")
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The default style (0)."),
            wxVariant((bool) true, wxT("wxCLRP_DEFAULT_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCLRP_DEFAULT_STYLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a text control to the left of the picker button which is managed by the wxColourPickerCtrl and which can be used by the user to specify a colour."),
            wxVariant((bool) false, wxT("wxCLRP_USE_TEXTCTRL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCLRP_USE_TEXTCTRL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Shows the colour in HTML form (AABBCC) as colour button label (instead of no label at all)."),
            wxVariant((bool) false, wxT("wxCLRP_SHOW_LABEL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxCLRP_SHOW_LABEL));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS/*|wxFULL_REPAINT_ON_RESIZE*/|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

    SetPropertyBool(wxT("wxSUNKEN_BORDER"), (bool) false, false);
}

/// Called when the user has changed a property.
wbApplyValue wbColourPickerCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPickerCtrlProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxColourPickerCtrl* colourPicker = (wxColourPickerCtrl*) m_window;

    wxString name(prop->GetName());

    if (prop->GetName() == wxT("Default colour"))
    {
        if (colourPicker)
        {
            wxColour colour;

            if (!prop->GetVariant().GetString().IsEmpty())
            {
                colour = heHexStringToColour(prop->GetVariant().GetString());
                if (colour.Ok())
                {
                    colourPicker->SetColour(colour);
                }
            }
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbColourPickerCtrlProxy::GenerateCPPCode(int codeStyle)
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
    wxString colourStr = GetPropertyString(wxT("Default colour"));
    wxColour colour;
    wxString colourCode(wxT("wxColour()"));
    if (!colourStr.IsEmpty())
    {
        colour = heHexStringToColour(colourStr);
        colourCode = wxString::Format(wxT("wxColour(%d, %d, %d)"), (int) colour.Red(), (int) colour.Green(), (int) colour.Blue());
    }

    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + colourCode + wxT(", ") +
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
wxString wbColourPickerCtrlProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxColourPickerCtrl");
    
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

void wbColourPickerCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_COLOURPICKER_CHANGED,
        wxT("wxEVT_COLOURPICKER_CHANGED"),
        wxT("EVT_COLOURPICKER_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxColourPickerEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%ColourPickerChanged"),
        _("This handler is called when the colour selection has changed."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

#endif
    // wbUSE_COLOURPICKER

#if wbUSE_FILEPICKER

/*
 * wxFilePickerCtrl
 */

IMPLEMENT_DYNAMIC_CLASS(wbFilePickerCtrlProxy, wbPickerCtrlProxy)

/// Creates the element.
bool wbFilePickerCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxString defaultFilenameStr = GetPropertyString(wxT("Default filename"));
        wxString messageStr = GetPropertyString(wxT("Message"));
        wxString wildcardStr = GetPropertyString(wxT("Wildcard"));

        wxFilePickerCtrl* filePicker = new wxFilePickerCtrl(parent, GetSuitableId(inEditor), defaultFilenameStr, messageStr, wildcardStr, pt, sz, style);

        m_window = filePicker;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbFilePickerCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_FILECTRL"), -1, wxT("wxFilePickerCtrl"));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the default filename."),
        wxVariant(wxT(""), wxT("Default filename")),
        wxT("filename")
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the message to show on the file selector."),
        wxVariant(wxT(""), wxT("Message")),
        wxT("")
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the wildcard for the selector."),
        wxVariant(wxT(""), wxT("Wildcard")),
        wxT("")
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The default style: includes wxFLP_OPEN, wxFLP_FILE_MUST_EXIST and, under wxMSW only, wxFLP_USE_TEXTCTRL."),
            wxVariant((bool) true, wxT("wxFLP_DEFAULT_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFLP_DEFAULT_STYLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a text control to the left of the picker button which is completely managed by the wxFilePickerCtrl and which can be used by the user to specify a path. The text control is automatically synchronized with button's value."),
            wxVariant((bool) false, wxT("wxFLP_USE_TEXTCTRL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFLP_USE_TEXTCTRL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a picker which allows the user to select a file to open."),
            wxVariant((bool) false, wxT("wxFLP_OPEN")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFLP_OPEN));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a picker which allows the user to select a file to save."),
            wxVariant((bool) false, wxT("wxFLP_SAVE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFLP_SAVE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Can be combined with wxFLP_SAVE only: ask confirmation to the user before selecting a file."),
            wxVariant((bool) false, wxT("wxFLP_OVERWRITE_PROMPT")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFLP_OVERWRITE_PROMPT));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Can be combined with wxFLP_OPEN only: the selected file must be an existing file."),
            wxVariant((bool) false, wxT("wxFLP_FILE_MUST_EXIST")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFLP_FILE_MUST_EXIST));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Change current working directory on each user file selection change."),
            wxVariant((bool) false, wxT("wxFLP_CHANGE_DIR")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxFLP_CHANGE_DIR));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS/*|wxFULL_REPAINT_ON_RESIZE*/|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

    SetPropertyBool(wxT("wxSUNKEN_BORDER"), (bool) false, false);
}

/// Called when the user has changed a property.
wbApplyValue wbFilePickerCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPickerCtrlProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxFilePickerCtrl* filePicker = (wxFilePickerCtrl*) m_window;

    wxString name(prop->GetName());

    if (prop->GetName() == wxT("Default filename"))
    {
        if (filePicker)
        {
            filePicker->SetPath(prop->GetVariant().GetString());
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbFilePickerCtrlProxy::GenerateCPPCode(int codeStyle)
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
    wxString filenameStr = GetPropertyString(wxT("Default filename"));
    wxString messageStr = GetPropertyString(wxT("Message"));
    wxString wildcardStr = GetPropertyString(wxT("Wildcard"));

    wxString args = GenerateQuotedString(filenameStr, false, true) + wxT(", ") +
                    GenerateQuotedString(messageStr, false) + wxT(", ") +
                    GenerateQuotedString(wildcardStr, false, true);

    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + args + wxT(", ") +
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
wxString wbFilePickerCtrlProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxFilePickerCtrl");
    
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

void wbFilePickerCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_FILEPICKER_CHANGED,
        wxT("wxEVT_FILEPICKER_CHANGED"),
        wxT("EVT_FILEPICKER_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxFileDirPickerEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%FilePickerChanged"),
        _("This handler is called when the file selection has changed."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

#endif
    // wbUSE_FILEPICKER

#if wbUSE_DIRPICKER

/*
 * wxFilePickerCtrl
 */

IMPLEMENT_DYNAMIC_CLASS(wbDirPickerCtrlProxy, wbPickerCtrlProxy)

/// Creates the element.
bool wbDirPickerCtrlProxy::CreateElement(bool inEditor)
{
    if (m_window)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        long style = GetProperties().CombineStyles(wxT("window-style"), GetTargetVersion());
        wxSize sz = GetSize();
        wxPoint pt = GetPosition();
        wxString defaultPathStr = GetPropertyString(wxT("Default path"));
        wxString messageStr = GetPropertyString(wxT("Message"));

        wxDirPickerCtrl* dirPicker = new wxDirPickerCtrl(parent, GetSuitableId(inEditor), defaultPathStr, messageStr, pt, sz, style);

        m_window = dirPicker;
        HideIfNecessary(inEditor, m_window);

        AddToParentSizer();
        PushMouseHandler(inEditor);
        ApplyProperties(false);
    }
    return (m_window != NULL);
}

/// Adds properties.
void wbDirPickerCtrlProxy::AddProperties(wbProxy* parent)
{
    AddEssentialWindowProperties(wxT("ID_DIRPICKERCTRL"), -1, wxT("wxDirPickerCtrl"));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the default path."),
        wxVariant(wxT(""), wxT("Default path")),
        wxT("filename")
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Specifies the message to show on the directory selector."),
        wxVariant(wxT(""), wxT("Message")),
        wxT("")
        ));

    AddHelpProperties();
    AddVisualProperties();
    AddVariableProperties();

    {
        stPropertyCategory category(wxTRANSLATE("Styles"));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("The default style: includes wxDIRP_DIR_MUST_EXIST and, under wxMSW only, wxDIRP_USE_TEXTCTRL."),
            wxVariant((bool) true, wxT("wxDIRP_DEFAULT_STYLE")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIRP_DEFAULT_STYLE));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a text control to the left of the picker button which is completely managed by the wxDirPickerCtrl and which can be used by the user to specify a path. The text control is automatically synchronized with button's value."),
            wxVariant((bool) false, wxT("wxDIRP_USE_TEXTCTRL")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIRP_USE_TEXTCTRL));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Creates a picker which permits the user to only select existing directories. wxGTK control always adds this flag internally as it does not support its absence."),
            wxVariant((bool) false, wxT("wxDIRP_DIR_MUST_EXIST")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIRP_DIR_MUST_EXIST));
        
        GetProperties().AddProperty(
            new wbProperty(
            _("Change current working directory on each user directory selection change."),
            wxVariant((bool) false, wxT("wxDIRP_CHANGE_DIR")),
            wxT(""), // editor
            wxT("window-style"), // group name
            wxT(""), // exclusivity group name
            wxDIRP_CHANGE_DIR));
        
        AddBasicWindowProperties(wxNO_BORDER|wxSIMPLE_BORDER|
            wxDOUBLE_BORDER|wxSUNKEN_BORDER|
            wxRAISED_BORDER|wxSTATIC_BORDER|wxBORDER_THEME|
            wxWANTS_CHARS/*|wxFULL_REPAINT_ON_RESIZE*/|wxCLIP_CHILDREN);
    }

    AddSizerItemProperties(parent);
    AddCustomArgumentsProperty();

    SetPropertyBool(wxT("wxSUNKEN_BORDER"), (bool) false, false);
}

/// Called when the user has changed a property.
wbApplyValue wbDirPickerCtrlProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbPickerCtrlProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxDirPickerCtrl* dirPicker = (wxDirPickerCtrl*) m_window;

    wxString name(prop->GetName());

    if (prop->GetName() == wxT("Default path"))
    {
        if (dirPicker)
        {
            dirPicker->SetPath(prop->GetVariant().GetString());
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbDirPickerCtrlProxy::GenerateCPPCode(int codeStyle)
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
    wxString filenameStr = GetPropertyString(wxT("Default path"));
    wxString messageStr = GetPropertyString(wxT("Message"));

    wxString args = GenerateQuotedString(filenameStr, false, true) + wxT(", ") +
                    GenerateQuotedString(messageStr, false);

    if (codeStyle & wbCODE_XRC)
        idName = MakeXRCId(idName);

    str << GenerateCPPNewWindow(thisVariable, className,
        parentVariable + wxT(", ") +
        idName + wxT(", ") + args + wxT(", ") +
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
wxString wbDirPickerCtrlProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;

    str << wxT("This wxDirPickerCtrl");
    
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

void wbDirPickerCtrlProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    infos->AddInfo(
        wxEVT_COMMAND_DIRPICKER_CHANGED,
        wxT("wxEVT_DIRPICKER_CHANGED"),
        wxT("EVT_DIRPICKER_CHANGED( %ID%, %FUNCTION% )"),
        wxT("wxFileDirPickerEvent"),
        wxT("\t// Before editing this code, remove the block markers.\n\tevent.Skip();\n"),
        wxT("On%IDNAME%DirPickerChanged"),
        _("This handler is called when the directory selection has changed."));

    EnumerateUpdateEventHandler(infos);
    EnumerateBasicEventHandlers(infos);
}

#endif
    // wbUSE_DIRPICKER
