/////////////////////////////////////////////////////////////////////////////
// Name:        wbtoolkit_iphone.cpp
// Purpose:     A class that knows how to create proxies for the iPhone
//              elements.
// Author:      Julian Smart
// Modified by:
// Created:     2009-08-09
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include "symbols.h"

#if wbUSE_IPHONE

#include "wbproxy.h"
#include "wbproxyapp.h"
#include "iphone_basiccontrols.h"
#include "iphone_containers.h"

#include "wbmodule.h"
#include "wbdocview.h"

#include "wbtoolkit_iphone.h"

#include "bitmaps/frame24x24.xpm"
#include "bitmaps/button24x24.xpm"
#include "bitmaps/bitmapbutton24x24.xpm"
#include "bitmaps/panel24x24.xpm"
#include "bitmaps/scrolledwindow24x24.xpm"

wbIPhoneToolkit::wbIPhoneToolkit()
{
    SetAppKind(wbiPhoneAppKind);
    SetDisplayName(_("iPhone Application"));
    SetDescription(_("Provides tools for Cocoa Touch applications."));
    SetDefaultWindowSize(wxSize(320, 480));
}

// Implement to provide the id of the app class to create for this toolkit/app kind.
int wbIPhoneToolkit::GetAppId()
{
    return wbID_NEW_IPHONE_APP;
}

// Called to create a proxy given an identifier. Return the proxy in newProxy,
// and return false only if not processed.
bool wbIPhoneToolkit::CreateProxy(wbElementDescriptions* descriptions, int id, wbDialogDocument* doc, wbProxy** newProxy)
{
    * newProxy = NULL;

    wbProxyTakeEditorValues takeValues;

    wbProxy* parent = NULL;
    if (doc)
        parent = doc->GetProxy();

    wbProxy* proxy = NULL;
    switch (id)
    {
    case wbID_NEW_BUTTON:
    case wbID_NEW_IPHONE_BUTTON:
        {
            proxy = new wbIPButtonProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_BITMAP_BUTTON:
    case wbID_NEW_IPHONE_BITMAP_BUTTON:
        {
            proxy = new wbIPBitmapButtonProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_FRAME:
    case wbID_NEW_IPHONE_FRAME:
        {
            // TODO: Set palette module name
            wbDialogModule* dialogModule = (wbDialogModule*) pmModule::FindModule(CLASSINFO(wbDialogModule));
            dialogModule->NewDialog(wbID_NEW_IPHONE_FRAME);
            return true;
            break;
        }
    case wbID_NEW_PANEL:
    case wbID_NEW_IPHONE_PANEL:
        {
            proxy = new wbIPPanelProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    case wbID_NEW_SCROLLED_WINDOW:
    case wbID_NEW_IPHONE_SCROLLED_WINDOW:
        {
            proxy = new wbIPScrolledWindowProxy;
            if (!InitProxy(proxy, parent))
                return false;
            break;
        }
    default:
        {
            wbToolkit* toolkit = descriptions->FindToolkitModule(wbStandardPaletteModule);
            if (toolkit)
                return toolkit->CreateProxy(descriptions, id, doc, newProxy);
            else
                return false;            
        }
    }
    if (proxy)
    {
        *newProxy = proxy;
        return true;
    }
    else
        return false;
}

// Implement to add elements to the descriptions object.
bool wbIPhoneToolkit::AddElements(wbElementDescriptions* elements)
{
    elements->AddElement(wbiPhonePaletteModule, wxT("Managed Windows"), wxT("wxIPFrame"),              wbID_NEW_IPHONE_FRAME).
        SetDescription(_("A frame is a top-level window.")).
        SetHowTo(wxTRANSLATE("How to work with wxFrame windows")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Title%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(frame24x24_xpm));

    elements->AddElement(wbiPhonePaletteModule, wxT("Buttons"), wxT("wxIPButton"), wbID_NEW_IPHONE_BUTTON).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays a text string, and can be pushed.")).
        SetAccelerator(wxT("Ctrl+Alt+B")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Label%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(button24x24_xpm));

    elements->AddElement(wbiPhonePaletteModule, wxT("Buttons"), wxT("wxIPBitmapButton"), wbID_NEW_IPHONE_BITMAP_BUTTON).
        SetCustomCtrlBase(true).
        SetDescription(_("Displays a bitmap, and can be pushed.")).
        SetAccelerator(wxT("Ctrl+Alt+P")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %Bitmap%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(bitmapbutton24x24_xpm));

    elements->AddElement(wbiPhonePaletteModule, wxT("Containers"), wxT("wxIPPanel"), wbID_NEW_IPHONE_PANEL).
        SetCustomCtrlBase(true).
        SetDescription(_("A window suitable for adding further controls. Normally you will have one top-level sizer, and add controls below that.")).
        SetAccelerator(wxT("Ctrl+Alt+Z")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(panel24x24_xpm));

    elements->AddElement(wbiPhonePaletteModule, wxT("Containers"), wxT("wxIPScrolledWindow"), wbID_NEW_IPHONE_SCROLLED_WINDOW).
        SetCustomCtrlBase(true).
        SetDescription(_("A window that implements scrolling behaviour.")).
        SetAccelerator(wxT("")).
        SetArgs(wxT("%PARENT%, %IDENTIFIER%, %POSITION%, %SIZE%, %STYLE%")).
        SetBitmap(wxBitmap(scrolledwindow24x24_xpm));

    return true;
}

// Implement to provide base classes for the New Dialog dialog.
wxArrayString wbIPhoneToolkit::GetBaseClassesForNewElement(wbElementDescriptions* elements, int id)
{
    wxArrayString baseClasses;
    baseClasses.Add(wxT("wxIPFrame"));

    return baseClasses;
}

#endif
    // wbUSE_IPHONE
