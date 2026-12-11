/////////////////////////////////////////////////////////////////////////////
// Name:        wbproxysizers.cpp
// Purpose:     Dialog control proxy classes
// Author:      Julian Smart
// Modified by:
// Created:     2002-12-06
// RCS-ID:      $Id: wbproxysizers.cpp,v 1.33 2007/12/24 07:14:59 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "dbprec.h"

#include <wx/wfstream.h>
#include <wx/datstrm.h>
#include <wx/file.h>
#include <wx/variant.h>
#include <wx/tokenzr.h>
#include <wx/filename.h>
#include <wx/wfstream.h>

#include "guide/pmprojman.h"
#include "guide/pmproject.h"
#include "guide/pmcontain.h"
#include "guide/pmutils.h"
#include "guide/pmimage.h"

#include "symbols.h"

#include "datautils/datautils.h"

#include "wbdocview.h"
#include "wbpropeditor.h"
#include "wbproxy.h"
#if wbUSE_FRAME_EDITOR
#include "wbproxyframe.h"
#endif
#include "wbproxycontrols.h"
#include "wbproxycontrolsadv.h"
#include "wbutils.h"
#include "wbxrcexporter.h"
#include "wbmodule.h"
#include "sourcefile.h"
#include "eventeditor.h"
#include "dialogblocks.h"

#if wbUSE_GRID_BAG_SIZER
#include "wx/gbsizer.h"
#endif

wxPen gs_SizerPen;

static void CheckSizerPenInit()
{
    if (!gs_SizerPen.Ok())
        gs_SizerPen = wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT), 1, wxPENSTYLE_DOT);
}

/*
 * wbSizer
 */

IMPLEMENT_CLASS(wbSizerProxy, wbProxy)

wbSizerProxy::wbSizerProxy()
{
    m_sizer = NULL;
}

/// Does the deletion for this object.
void wbSizerProxy::DoDestroy(bool deleteWindows)
{
    if (m_document)
    {
        m_document->SetProxy(NULL);
        m_document = NULL;
    }

    if (deleteWindows && m_sizer)
    {
        delete m_sizer;
        m_sizer = NULL;
    }
    if (m_parent)
        m_parent->RemoveChild(this);
//    delete this;
}

/// Destroys the sizer
bool wbSizerProxy::DestroyElement()
{
    if (m_sizer)
    {
        wbSizerProxy* parentSizerProxy = wxDynamicCast(m_parent, wbSizerProxy);
        if (parentSizerProxy && parentSizerProxy->GetSizer())
        {
            // Deletes the sizer
            parentSizerProxy->GetSizer()->Remove(m_sizer);
            m_sizer = NULL;
        }
        else
        {
            wbWindowProxy* parentWindowProxy = wxDynamicCast(m_parent, wbWindowProxy);
            if (parentWindowProxy && parentWindowProxy->GetClientWindow())
            {
                wxWindow* containingWindow = m_sizer->GetContainingWindow();
                if (containingWindow)
                    containingWindow->SetSizer(NULL, false);
                else
                    parentWindowProxy->GetClientWindow()->SetSizer(NULL, false);
                delete m_sizer;
                m_sizer = NULL;
            }
        }
    }
    return true;
}

/// Get the rectangle (relative to the parent window)
/// for this element.
wxRect wbSizerProxy::GetRect()
{
    wxSizerItem* sizerItem = FindSizerItem();
    if (sizerItem)
    {
        if (!sizerItem->IsShown())
            return wxRect(-1, -1, -1, -1);

        wxPoint pos = sizerItem->GetPosition();
        wxSize sz = sizerItem->GetSize();
        return wxRect(pos, sz);
    }
    else if (m_sizer)
        return wxRect(m_sizer->GetPosition(), m_sizer->GetSize());    
    else
        return wxRect(-1, -1, -1, -1);
#if 0
    if (m_sizer)
    {
        wxPoint pos = m_sizer->GetPosition();
        wxSize sz = m_sizer->GetSize();
        return wxRect(pos, sz);
    }
    else
        return wxRect(0, 0, 0, 0);
#endif
}

/// Draw this element if there is no other visual representation.
bool wbSizerProxy::Draw(wxDC& dc, wxWindow* win)
{
#if wxCHECK_VERSION(2,8,0)
    if (m_sizer && m_sizer->GetContainingWindow() && !m_sizer->GetContainingWindow()->IsShown())
        return false;
#endif

    if (m_sizer)
    {
        CheckSizerPenInit();

        wxRect rect(GetRect());
        if (rect == wxRect(-1, -1, -1, -1))
            return false;

        if (rect.GetWidth() < 1)
            rect.SetWidth(1);
        if (rect.GetHeight() < 1)
            rect.SetHeight(1);

#if 0
        wxColour winColour = win->GetBackgroundColour();
        if (winColour == gs_SizerPen.GetColour())
        {
            if (winColour == *wxBLACK)
                dc.SetPen(wxPen(*wxWHITE, 1, wxDOT));
            else
                dc.SetPen(wxPen(*wxBLACK, 1, wxDOT));
        }
        else
#endif
        dc.SetPen(gs_SizerPen);

        dc.SetBrush(*wxTRANSPARENT_BRUSH);
        dc.DrawRectangle(rect);
    }
    return true;
}

/// Adds the sizer to the parent sizer.
void wbSizerProxy::AddToParentSizer()
{
#if wbUSE_GRID_BAG_SIZER
    wbGridBagSizerProxy* gridBagSizerParentProxy = wxDynamicCast(GetParent(), wbGridBagSizerProxy);
#endif

    wbSizerProxy* sizerParentProxy = wxDynamicCast(GetParent(), wbSizerProxy);
    wbWindowProxy* windowParentProxy = wxDynamicCast(GetParent(), wbWindowProxy);

#if wbUSE_GRID_BAG_SIZER
    if (gridBagSizerParentProxy)
    {
        wxGridBagSizer* gridBagSizer = (wxGridBagSizer*) gridBagSizerParentProxy->GetSizer();
        wxASSERT( gridBagSizer != NULL );
        if (gridBagSizer)
        {
            int flag = GetSizerStyle();
            int border = GetSizerBorder();

            wxGBPosition pos(GetPropertyLong(wxT("Grid y")), GetPropertyLong(wxT("Grid x")));
            wxGBSpan span(GetPropertyLong(wxT("Span y")), GetPropertyLong(wxT("Span x")));

            int index = FindSizerIndex();
            if (gridBagSizer->CheckForIntersection(pos, span))
            {
                wxLogError(wxString::Format(_("An item is already at that position (%d, %d)."), (int) pos.GetCol(), (int) pos.GetRow()));
            }
            else
            {
                if (index > -1 && index < (int) (sizerParentProxy->GetSizer()->GetChildren().GetCount()))
                {
                    wxGBSizerItem* item = new wxGBSizerItem(m_sizer, pos, span, flag, border, NULL);
                    gridBagSizerParentProxy->InsertItem(index, gridBagSizer, item);
                }
                else
                {
                    gridBagSizer->Add(m_sizer, pos, span, flag, border);

#ifdef __WXDEBUG__
                    int dummy = 0;
                    dummy ++;
#endif
                }
            }
        }
    }
    else
#endif
    if (sizerParentProxy)
    {
        wxASSERT(sizerParentProxy->GetSizer() != NULL);

        int option = GetSizerOption();
        int flag = GetSizerStyle();
        int border = GetSizerBorder();

        int index = FindSizerIndex();
#if 0
        int index = sizerParentProxy->GetChildren().IndexOf(this);
        if ((index < (int) (sizerParentProxy->GetChildren().GetCount() - 1)) &&
            ((int)sizerParentProxy->GetSizer()->GetChildren().GetCount() > index))
#endif
        if (index > -1 && index < (int) (sizerParentProxy->GetSizer()->GetChildren().GetCount()))
            sizerParentProxy->GetSizer()->Insert(index, m_sizer, option, flag, border);
        else
            sizerParentProxy->GetSizer()->Add(m_sizer, option, flag, border);
    }
    if (windowParentProxy)
    {
        wxASSERT(windowParentProxy->GetClientWindow() != NULL);

        if (windowParentProxy->GetClientWindow())
        {
            windowParentProxy->GetClientWindow()->SetSizer(m_sizer, false);
            windowParentProxy->GetClientWindow()->SetAutoLayout(true);
        }
    }
}

/// Finds the position of the sizer
int wbSizerProxy::FindSizerIndex()
{
    wbSizerProxy* parentSizer = wxDynamicCast(GetParent(), wbSizerProxy);
    if (parentSizer && parentSizer->GetSizer())
    {
        // Find the position -- but ignoring any items that are no longer
        // associated with actual sizers or windows.
        int index = 0;
        wxObjectList::compatibility_iterator node = parentSizer->GetChildren().GetFirst();
        while (node)
        {
            wbProxy* childProxy = (wbProxy*) node->GetData();
            wbWindowProxy* windowProxy = wxDynamicCast(childProxy, wbWindowProxy);
            wbSizerProxy* sizerProxy = wxDynamicCast(childProxy, wbSizerProxy);
            wbSpacerProxy* spacerProxy = wxDynamicCast(childProxy, wbSpacerProxy);
            if (windowProxy)
            {
                if (windowProxy->GetWindow() || (spacerProxy && spacerProxy->Ok()))
                    index ++;
            }
            if (sizerProxy && sizerProxy->GetSizer())
            {
                if (sizerProxy == this)
                {
                    node = NULL;
                    break;
                }
                else
                    index ++;
            }
            node = node->GetNext();
        }
        return index;
    }
    return wxNOT_FOUND;
}

/// Generate the code to add this to the parent sizer.
wxString wbSizerProxy::GenerateCPPCodeAddToParent(const wxString& identifier, bool useDummyNames)
{
    wxString str;

    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();

    wbSizerProxy* sizerParentProxy = wxDynamicCast(GetParent(), wbSizerProxy);
    wbGridBagSizerProxy* gridBagSizerParentProxy = wxDynamicCast(GetParent(), wbGridBagSizerProxy);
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

        if (useDialogUnits && topProxy && border != 0 && !topProxy->GetUseSizerPixelCompatibility())
            str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", wxSize(") << border << wxT(", -1)).x");
        else
            str << border;
        str << wxT(");\n");
    }
    else
    {
        wbWindowProxy* windowParentProxy = wxDynamicCast(GetParent(), wbWindowProxy);
        if (windowParentProxy)
        {
            wxString parentIdentifier;
            wxString thisIdentifier = GetIdentifierOrMember();

            // TODO: have a virtual function for the parent to indicate what the
            // actual code should be for accessing the parent window
#if wbUSE_COLLAPSIBLEPANE
            wbCollapsiblePaneProxy* paneProxy = wxDynamicCast(windowParentProxy, wbCollapsiblePaneProxy);
            if (paneProxy)
            {
                parentIdentifier = windowParentProxy->GetIdentifierOrMemberCheckIndependence() + wxT("->GetPane()");
            }
            else
#endif
            {
                 parentIdentifier = windowParentProxy->GetIdentifierOrMemberCheckIndependence();
            }

            if (useDummyNames)
            {
                parentIdentifier = wxT("parentWindow");
                thisIdentifier = wxT("item");
            }
            
            str << wxT("\t") << parentIdentifier << wxT("->SetSizer(") << thisIdentifier << wxT(");\n\n");
            //str << wxT("\t") << parentIdentifier << wxT("->SetAutoLayout(true);\n\n");
        }
    }
    return str;
}

#if wbUSE_INTEGRITY_CHECKER
/// Check for errors
void wbSizerProxy::IntegrityCheck(wbIntegrityErrorInstanceArray& errors)
{
    wbProxy::IntegrityCheck(errors);

    if (wxGetApp().GetIntegrityChecker().CheckFor(wbIntegrityErrorIdentifierClash))
    {
        if (GetChildren().GetCount() == 0)
        {
            wbIntegrityErrorInstance inst(wbIntegrityErrorEmptySizer, this, FindTopLevelProxy());
            errors.Add(inst);
        }
    }
}
#endif

// Returns the title to be shown in the project tree.
wxString wbSizerProxy::GetTreeTitle() const
{
    wxString name(m_treeTitle);
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        name << wxT(": ") << memberVariableName;
    return name;
}

IMPLEMENT_DYNAMIC_CLASS(wbBoxSizerProxy, wbSizerProxy)

/// Creates the window.
bool wbBoxSizerProxy::CreateElement(bool inEditor)
{
    if (m_sizer)
        return true;

    // Use this opportunity to remove redundant
    // properties
    if (GetParent() && (GetParent()->IsKindOf(CLASSINFO(wbDialogProxy))
#if wbUSE_FRAME_EDITOR
        || GetParent()->IsKindOf(CLASSINFO(wbFrameProxy))
#endif
        ))
    {
        GetProperties().DeleteProperty(wxT("AlignV"));
        GetProperties().DeleteProperty(wxT("AlignH"));
        GetProperties().DeleteProperty(wxT("Border"));
        GetProperties().DeleteProperty(wxT("Stretch factor"));
        GetProperties().DeleteProperty(wxT("wxLEFT"));
        GetProperties().DeleteProperty(wxT("wxRIGHT"));
        GetProperties().DeleteProperty(wxT("wxTOP"));
        GetProperties().DeleteProperty(wxT("wxBOTTOM"));
    }

    int orientation = wxVERTICAL;
    wxString strOrient = GetPropertyString(wxT("Orientation"));
    if (strOrient == wxT("Vertical"))
        orientation = wxVERTICAL;
    else
        orientation = wxHORIZONTAL;
    m_sizer = new wxBoxSizer(orientation);

    AddToParentSizer();

    ApplyProperties(false);

    return (m_sizer != NULL);
}

/// Generate C++ code for this element.
wxString wbBoxSizerProxy::GenerateCPPCode(int codeStyle)
{
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    wxString identifier = GetIdentifierOrMember();

    wxString str;

    wxString orientation = wxT("wxVERTICAL");
    wxString strOrient = GetPropertyString(wxT("Orientation"));

    str << wxT("\t");

    if (strOrient == wxT("Vertical"))
        orientation = wxT("wxVERTICAL");
    else
        orientation = wxT("wxHORIZONTAL");

    if (memberVariableName != identifier)
        str << wxT("wxBoxSizer* ");

    str << identifier << wxT(" = new wxBoxSizer(") << orientation << wxT(");\n");

#if 0
    if (!memberVariableName.IsEmpty())
        str << wxT("\t") << memberVariableName << wxT(" = ") << GetIdentifier() << wxT(";\n");
#endif

    str << GenerateCPPCodeAddToParent();

    return str;
}

/// Adds properties.
void wbBoxSizerProxy::AddProperties(wbProxy* parent)
{
    {
        stPropertyCategory category(wxTRANSLATE("Sizer"));
        
        wbProperty* prop = new wbProperty(
            wxT("Specifies sizer orientation."),
            wxVariant(wxT("Vertical"), wxT("Orientation")),
            wxT("choice") // editor
            );
        wxArrayString choices;
        choices.Add(wxT("Horizontal"));
        choices.Add(wxT("Vertical"));
        prop->SetChoices(choices);
        
        GetProperties().AddProperty(prop);
    }

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theSizer. Leave blank if you don't need a member variable for this sizer."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    if (GetParent() && GetParent()->IsKindOf(CLASSINFO(wbDialogProxy)))
    {
        // Don't add properties if it's the top-level sizer.
    }
    else
        AddSizerItemProperties(parent);

    AddPlatformProperties();
}

/// Returns the title to be shown in the project tree.
wxString wbBoxSizerProxy::GetTreeTitle() const
{
    wxString strOrient = GetPropertyString(wxT("Orientation"));
    wxString name;
    if (strOrient == wxT("Vertical"))
        name = wxT("wxBoxSizer V");
    else
        name = wxT("wxBoxSizer H");
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        name << wxT(": ") << memberVariableName;
    return name;
}

/// Allows children to be aligned in the given
/// direction
bool wbBoxSizerProxy::AllowChildOrientation(int orient)
{
    wxString strOrient = GetPropertyString(wxT("Orientation"));
    if (orient == wxHORIZONTAL)
    {
        if (strOrient == wxT("Vertical"))
            return true;
        else
            return false;
    }
    else if (orient == wxVERTICAL)
    {
        if (strOrient == wxT("Horizontal"))
            return true;
        else
            return false;
    }
    return false;
}

/// Called when the user has changed a property.
wbApplyValue wbBoxSizerProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbSizerProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());
    if (name == wxT("Orientation"))
    {
        wxString value(prop->GetValue());
        if (m_sizer)
        {
            if (value == wxT("Horizontal"))
                ((wxBoxSizer*)m_sizer)->SetOrientation(wxHORIZONTAL);
            else
                ((wxBoxSizer*)m_sizer)->SetOrientation(wxVERTICAL);
        }
        UpdateTreeItem();
/*
        if (GetDocument())
        {
            GetDocument()->SetName(GetTreeTitle());
            GetDocument()->UpdateTreeItem();
        }
*/
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbBoxSizerProxy::GetEnglishDescriptionElement()
{
    wxString strOrient = GetPropertyString(wxT("Orientation"));

    wxString str;

    str << wxT("This is a ");
    if (strOrient == wxT("Vertical"))
        str << wxT("vertical");
    else
        str << wxT("horizontal");
    str << wxT(" wxBoxSizer.");

    wbConvertTextToHTML(str);
    return str;
}


IMPLEMENT_DYNAMIC_CLASS(wbStaticBoxSizerProxy, wbBoxSizerProxy)

/// Creates the sizer.
bool wbStaticBoxSizerProxy::CreateElement(bool inEditor)
{
    if (m_sizer)
        return true;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        m_staticBox = new wxStaticBox(parent, -1, ExtractLabel(GetPropertyString(wxT("Label"))));
    }
    int orientation = wxVERTICAL;
    wxString strOrient = GetProperties().FindPropertyValueString(wxT("Orientation"));
    if (strOrient == wxT("Vertical"))
        orientation = wxVERTICAL;
    else
        orientation = wxHORIZONTAL;
    m_sizer = new wxStaticBoxSizer(m_staticBox, orientation);

    AddToParentSizer();

    if (inEditor)
    {
        if (m_staticBox && !m_staticBox->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)))
        {
            m_staticBox->PushEventHandler(new wbProxyEvtHandler(this));
        }
    }

    ApplyProperties(false);

    return (m_sizer != NULL);
}

/// Does the deletion for this object.
void wbStaticBoxSizerProxy::DoDestroy(bool deleteWindows)
{
    if (m_staticBox && deleteWindows)
    {
        if (m_staticBox &&
            (m_staticBox->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) ||
            m_staticBox->GetEventHandler()->IsKindOf(CLASSINFO(wbPrototypeEvtHandler))))
        {
            m_staticBox->PopEventHandler(true);
        }

        delete m_staticBox;
        m_staticBox = NULL;
    }
    wbSizerProxy::DoDestroy(deleteWindows);
}

/// Destroys the sizer.
bool wbStaticBoxSizerProxy::DestroyElement()
{
    if (m_staticBox)
    {
        if (m_staticBox &&
            (m_staticBox->GetEventHandler()->IsKindOf(CLASSINFO(wbProxyEvtHandler)) ||
            m_staticBox->GetEventHandler()->IsKindOf(CLASSINFO(wbPrototypeEvtHandler))))
        {
            m_staticBox->PopEventHandler(true);
        }

        delete m_staticBox;
        m_staticBox = NULL;
    }
    return wbSizerProxy::DestroyElement();
}

/// Returns the title to be shown in the project tree.
wxString wbStaticBoxSizerProxy::GetTreeTitle() const
{
    wxString name;
    wxString strOrient = GetPropertyString(wxT("Orientation"));
    if (strOrient == wxT("Vertical"))
        name = wxT("wxStaticBoxSizer V");
    else
        name = wxT("wxStaticBoxSizer H");

    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        name << wxT(": ") << memberVariableName;
    return name;
}

/// Adds properties.
void wbStaticBoxSizerProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The wxStaticBox identifier name."),
        wxVariant(wxT("wxID_ANY"), wxT("Id name"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The wxStaticBox identifier value."),
        wxVariant((long) -1, wxT("Id value"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The static box label."),
        wxVariant(wxT("Static"), wxT("Label")),
        wxT("multiline")));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name for the wxStaticBox control. Leave blank if you don't need a member variable for this control."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name for the wxStaticBoxSizer. Leave blank if you don't need a member variable for this sizer."),
        wxVariant(wxT(""), wxT("Sizer member variable name"))));

	GetProperties().AddProperty(
		new wbProperty(
        _("Specify the foreground colour of a window."),
        wxVariant(wxT(""), wxT("Foreground colour")),
        wxT("colour") // editor
		));

	GetProperties().AddProperty(
		new wbProperty(
        _("Specify the font properties of a window separated by commas: Point Size, Family, Style, Weight, Underlined, Facename. Clear this string to specify the default font; for each font property specify 'default' to base that property on the value of wxNORMAL_FONT. Double-click to show a font selector."),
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

    wbProperty* prop = new wbProperty(
        _("Specify whether child windows will be siblings of the box, or true children. If 'Use wxWidgets version', will use the wxWidgets version to decide; if 2.9.0 or later, the children will be true children."),
        wxVariant(wxT("Use wxWidgets version"), wxT("Parenting")),
        wxT("choice") // editor
		);
    wxArrayString choices;
    choices.Add(wxT("Use wxWidgets version"));
    choices.Add(wxT("Siblings"));
    choices.Add(wxT("True children"));
    prop->SetChoices(choices);

    GetProperties().AddProperty(prop);

    {
        stPropertyCategory category(wxTRANSLATE("Class"));

        AddProperty(
            _("The static box class name - you may have a custom class you wish to use."),
            wxVariant(wxT("wxStaticBox"), wxT("Static box class")));
    }

    {
        stPropertyCategory category(wxTRANSLATE("Sizer"));
        
        wbProperty* prop = new wbProperty(
            wxT("Specifies sizer orientation."),
            wxVariant(wxT("Vertical"), wxT("Orientation")),
            wxT("choice") // editor
            );
        wxArrayString choices;
        choices.Add(wxT("Horizontal"));
        choices.Add(wxT("Vertical"));
        prop->SetChoices(choices);
        
        GetProperties().AddProperty(prop);
    }

    if (GetParent() && GetParent()->IsKindOf(CLASSINFO(wbDialogProxy)))
    {
        // Don't add properties if it's the top-level sizer.
    }
    else
        AddSizerItemProperties(parent);

    AddPlatformProperties();
}

/// Returns the names of all translatable properties in this proxy.
void wbStaticBoxSizerProxy::EnumerateTranslatableProperties(wxArrayString& properties)
{
    properties.Add(wxT("Label"));
}

/// Called when the user has changed a property.
wbApplyValue wbStaticBoxSizerProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name(prop->GetName());

    if (name == wxT("Hidden"))
    {
        size_t i;
        for (i = 0; i < GetChildren().GetCount(); i++)
        {
            wbProxy* child = GetChild(i);
            if (prop->GetVariant().GetBool()) // only reset if this sizer is hidden
                child->SetPropertyBool(wxT("Hidden"), prop->GetVariant().GetBool(), false);
        }
    }

    if (wbBoxSizerProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (name == wxT("Label"))
    {
        wxString value(ExtractLabel(prop->GetValue()));
        if (m_staticBox)
            m_staticBox->SetLabel(value);
        return wbOK;
    }
	else if ( name == wxT("Foreground colour") )
	{
        wxString value = prop->GetValue();
        if (m_staticBox && !value.IsEmpty())
        {	
			wxColour color ;
			if ( value.Length() == 6)
			{
				unsigned long tmp ;
				if ( wxSscanf(value.c_str(), wxT("%lX"), &tmp) == 1 )
				{
					m_staticBox->SetForegroundColour(wxColour((unsigned char) ((tmp & 0xFF0000) >> 16) ,
									(unsigned char) ((tmp & 0x00FF00) >> 8),
									(unsigned char) ((tmp & 0x0000FF))));
				}
			}
        }
        else if (m_staticBox && recreate && IsVisibleForPlatform())
        {
            // If the colour is empty, recreate in order
            // to restore the default colour.
            RecreateElementHierarchy();
        }
		return wbOK;
	}
	else if ( name == wxT("Font") )
	{
        wxString value = prop->GetValue();
        if (m_staticBox && !value.IsEmpty())
        {	
			wxFont font;
            if (wbFontSpecToFont(value, font))
            {
                m_staticBox->SetFont(font);
			}
        }
        else if (value.IsEmpty() && m_staticBox && recreate && IsVisibleForPlatform())
        {
            RecreateElementHierarchy();
        }
		return wbOK;
	}
    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbStaticBoxSizerProxy::GenerateCPPCode(int codeStyle)
{
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    wxString sizerMemberVariableName = GetPropertyString(wxT("Sizer member variable name"));
 
    wxString str;

    wxString parentVariable = FindSuitableAncestorWindowVariable();
    wxString orientation = wxT("wxVERTICAL");
    wxString strOrient = GetPropertyString(wxT("Orientation"));
    if (strOrient == wxT("Vertical"))
        orientation = wxT("wxVERTICAL");
    else
        orientation = wxT("wxHORIZONTAL");
    wxString label = GetPropertyString(wxT("Label"));
    wxString idName = MakeScopedIdNameIfIndependent();
    if (idName.IsEmpty())
        idName = wxT("wxID_ANY");

    wxString staticBoxClassName = GetPropertyString(wxT("Static box class"));

    str << wxT("\t");

    wxString staticBoxItem(GetIdentifier() + wxT("Static"));
    if (!memberVariableName.IsEmpty())
        staticBoxItem = memberVariableName;
    else
        str << staticBoxClassName << wxT("* ");

    str << staticBoxItem << wxT(" = new ") << staticBoxClassName << wxT("(") << parentVariable << wxT(", ") << idName << wxT(", ");
    str << GenerateQuotedString(label) << wxT(");\n");

    str << wxT("\t");

    wxString sizerIdentifier = GetIdentifier();
    if (!sizerMemberVariableName.IsEmpty())
        sizerIdentifier = sizerMemberVariableName;
    else
        str << wxT("wxStaticBoxSizer* ");
    str << sizerIdentifier << wxT(" = new wxStaticBoxSizer(") << staticBoxItem << wxT(", ") << orientation << wxT(");\n");

    str << GenerateHiding(staticBoxItem);
    str << GenerateColourSetting(staticBoxItem);

    str << GenerateCPPCodeAddToParent();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbStaticBoxSizerProxy::GetEnglishDescriptionElement()
{
    wxString label = ExtractLabel(GetPropertyString(wxT("Label")));
    wxString idName = GetPropertyString(wxT("Id name"));
    wxString strOrient = GetPropertyString(wxT("Orientation"));

    wxString str;
    str << wxT("This is a ");
    if (strOrient == wxT("Vertical"))
        str << wxT("vertical");
    else
        str << wxT("horizontal");
    str << wxT(" wxStaticBoxSizer, ");
    str << wxT("with label '") << label << wxT("'.");

    wbConvertTextToHTML(str);
    return str;
}

void wbStaticBoxSizerProxy::EnumerateEventHandlers(wbEventHandlerInfos* infos)
{
    EnumerateUpdateEventHandler(infos);
}

/// Gets the C++ variable identifier, or member variable name if there one
wxString wbStaticBoxSizerProxy::GetIdentifierOrMember() const
{
    wxString sizerMemberVariableName = GetPropertyString(wxT("Sizer member variable name"));
    if (!sizerMemberVariableName.IsEmpty())
        return sizerMemberVariableName;
    else
        return m_identifier;
}

/// Gets the C++ variable identifier, or member variable name if there one
wxString wbStaticBoxSizerProxy::GetIdentifierOrMemberCheckIndependence() const
{
    wxString sizerMemberVariableName = GetPropertyString(wxT("Sizer member variable name"));
    if (!sizerMemberVariableName.IsEmpty() && !((wbProxy*) this)->IsIndependent())
        return sizerMemberVariableName;
    else
        return m_identifier;
}


IMPLEMENT_DYNAMIC_CLASS(wbGridSizerProxy, wbSizerProxy)

/// Creates the element.
bool wbGridSizerProxy::CreateElement(bool inEditor)
{
    if (m_sizer)
        return true;

    int nCols = (int) GetPropertyLong(_T("Columns"));
    int nRows = (int) GetPropertyLong(_T("Rows"));
    int colSpace = (int) GetPropertyLong(_T("ColumnSpacing"));
    int rowSpace = (int) GetPropertyLong(_T("RowSpacing"));

    m_sizer = new wxGridSizer(nRows, nCols, rowSpace, colSpace);

    AddToParentSizer();

    ApplyProperties(false);

    return (m_sizer != NULL);
}

/// Adds properties.
void wbGridSizerProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("The number of fixed columns. If zero it will be calculated from the number of children."),
        wxVariant((long)2, wxT("Columns"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The number of fixed rows. If zero it will be calculated from the number of children."),
        wxVariant((long) 0, wxT("Rows"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The space in pixels between columns."),
        wxVariant((long) 0, wxT("ColumnSpacing"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The space in pixels between rows."),
        wxVariant((long) 0, wxT("RowSpacing"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theSizer. Leave blank if you don't need a member variable for this sizer."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    AddPlatformProperties();
    AddSizerItemProperties(parent);
}


/// Called when the user has changed a property.
wbApplyValue wbGridSizerProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxGridSizer* gridSizer = (wxGridSizer*) m_sizer;

    wxString name(prop->GetName());
    if (name == wxT("Columns"))
    {
        long nCols = prop->GetVariant().GetLong();
        long nRows = GetPropertyLong(wxT("Rows"));
        if (nCols == 0 && nRows == 0)
        {
            wxMessageBox(_("Both Rows and Columns cannot be zero. Setting Columns to 1."),
                _("Applying Column Property"), wxOK|wxICON_EXCLAMATION);
            nCols = 1;
            prop->GetVariant() = (long) nCols;
        }
        if (gridSizer)
            gridSizer->SetCols((int) nCols);
        return wbOK;
    }
    else if (name == wxT("Rows"))
    {
        long nCols = GetPropertyLong(wxT("Columns"));
        long nRows = prop->GetVariant().GetLong();
        if (nCols == 0 && nRows == 0)
        {
            wxMessageBox(_("Both Rows and Columns cannot be zero. Setting Rows to 1."),
                _("Applying Rows Property"), wxOK|wxICON_EXCLAMATION);
            nRows = 1;
            prop->GetVariant() = (long) nRows;
        }
        if (gridSizer)
            gridSizer->SetRows((int) nRows);
        return wbOK;
    }
    else if (name == wxT("ColumnSpacing"))
    {
        if (gridSizer)
            gridSizer->SetHGap((int) prop->GetVariant().GetLong());
        return wbOK;
    }
    else if (name == wxT("RowSpacing"))
    {
        if (gridSizer)
            gridSizer->SetVGap((int) prop->GetVariant().GetLong());
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbGridSizerProxy::GenerateCPPCode(int codeStyle)
{
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    wxString identifier = GetIdentifierOrMember();
    wxString str;

    int noRows = GetPropertyLong(wxT("Rows"));
    int noCols = GetPropertyLong(wxT("Columns"));
    int vGap = GetPropertyLong(wxT("RowSpacing"));
    int hGap = GetPropertyLong(wxT("ColumnSpacing"));

    str << wxT("\t");
    if (identifier != memberVariableName)
        str << wxT("wxGridSizer* ");

    str << identifier << wxT(" = new wxGridSizer(");
    str << noRows << wxT(", ") << noCols << wxT(", ") << vGap << wxT(", ") << hGap << wxT(");\n");

    str << GenerateCPPCodeAddToParent();

    return str;
}

/// Make an English description of the control or sizer.
wxString wbGridSizerProxy::GetEnglishDescriptionElement()
{
    int nCols = (int) GetPropertyLong(_T("Columns"));
    int nRows = (int) GetPropertyLong(_T("Rows"));
    // int colSpace = (int) GetPropertyLong(_T("ColumnSpacing"));
    // int rowSpace = (int) GetPropertyLong(_T("RowSpacing"));

    wxString str;

    str << wxT("This is a wxGridSizer with ") << nRows << wxT(" rows ");
    str << wxT("and ") << nCols << wxT(" columns.");

    wbConvertTextToHTML(str);
    return str;
}

// Returns the title to be shown in the project tree.
wxString wbGridSizerProxy::GetTreeTitle() const
{
    wxString name(wxT("wxGridSizerProxy"));
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        name << wxT(": ") << memberVariableName;
    return name;
}

IMPLEMENT_DYNAMIC_CLASS(wbFlexGridSizerProxy, wbGridSizerProxy)

/// Creates the element.
bool wbFlexGridSizerProxy::CreateElement(bool inEditor)
{
    if (m_sizer)
        return true;

    int nCols = (int) GetPropertyLong(_T("Columns"));
    int nRows = (int) GetPropertyLong(_T("Rows"));
    int colSpace = (int) GetPropertyLong(_T("ColumnSpacing"));
    int rowSpace = (int) GetPropertyLong(_T("RowSpacing"));
    wxString growableCols = GetPropertyString(_T("GrowableColumns"));
    wxString growableRows = GetPropertyString(_T("GrowableRows"));

    m_sizer = new wxFlexGridSizer(nRows, nCols, rowSpace, colSpace);

    ApplyRowsOrCols(growableRows, true);
    ApplyRowsOrCols(growableCols, false);

    AddToParentSizer();

    ApplyProperties(false);

    return (m_sizer != NULL);
}

/// Adds properties.
void wbFlexGridSizerProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("Growable columns (0, 1, ...)."),
        wxVariant(_T(""), wxT("GrowableColumns"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Growable rows (0, 1, ...)."),
        wxVariant(_T(""), wxT("GrowableRows"))));

    wbGridSizerProxy::AddProperties(parent);
}


/// Called when the user has changed a property.
wbApplyValue wbFlexGridSizerProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    // wxFlexGridSizer* flexSizer = (wxFlexGridSizer*) m_sizer;

    if (wbGridSizerProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());

    if (name == wxT("GrowableColumns") || name == wxT("GrowableRows"))
    {
        // We can't remove the growable rows and columns
        // and reapply them (there's no function for that)
        // so we'll have to recreate the hierarchy.
        if (recreate && IsVisibleForPlatform())
            RecreateElementHierarchy();
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbFlexGridSizerProxy::GenerateCPPCode(int codeStyle)
{
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    wxString identifier = GetIdentifierOrMember();
    wxString str;

    int noRows = GetPropertyLong(wxT("Rows"));
    int noCols = GetPropertyLong(wxT("Columns"));
    int colSpace = (int) GetPropertyLong(_T("ColumnSpacing"));
    int rowSpace = (int) GetPropertyLong(_T("RowSpacing"));

    str << wxT("\t");

    if (memberVariableName != identifier)
        str << wxT("wxFlexGridSizer* ");

    str << identifier << wxT(" = new wxFlexGridSizer(");
    str << noRows << wxT(", ") << noCols << wxT(", ") << rowSpace << wxT(", ") << colSpace;
    str << wxT(");\n");

#if 0
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        str << wxT("\t") << memberVariableName << wxT(" = ") << GetIdentifier() << wxT(";\n");
#endif

    str << GenerateCPPCodeAddToParent();

    return str;
}

/// Generate C++ code that needs to be inserted after the child code
wxString wbFlexGridSizerProxy::GenerateCPPCodePost(int codeStyle)
{
    wxString str = wbSizerProxy::GenerateCPPCodePost(codeStyle);

    wxString growableCols = GetPropertyString(_T("GrowableColumns"));
    wxString growableRows = GetPropertyString(_T("GrowableRows"));
    wxString identifier = GetIdentifierOrMember();

    // Add growable rows or cols
    wxStringTokenizer tokenizerRows(growableRows, _T(","));
    while (tokenizerRows.HasMoreTokens())
    {
        wxString token = tokenizerRows.GetNextToken();
        int row = wxAtoi(token);
        str << wxT("\t") << identifier << wxT("->AddGrowableRow(") << row << wxT(");\n");
    }
    wxStringTokenizer tokenizerCols(growableCols, _T(","));
    while (tokenizerCols.HasMoreTokens())
    {
        wxString token = tokenizerCols.GetNextToken();
        int col = wxAtoi(token);
        str << wxT("\t") << identifier << wxT("->AddGrowableCol(") << col << wxT(");\n");
    }
    return str;
}

/// Parse the comma-delimited string of growable rows or columns
/// and add to the sizer.
void wbFlexGridSizerProxy::ApplyRowsOrCols(const wxString& growableSpec, bool growRows)
{
    wxFlexGridSizer* flexSizer = (wxFlexGridSizer*) m_sizer;
    if (!flexSizer)
        return;

    wxStringTokenizer tokenizer(growableSpec, _T(","));
    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();
        int rowOrCol = wxAtoi(token);
        if (growRows)
            flexSizer->AddGrowableRow(rowOrCol);
        else
            flexSizer->AddGrowableCol(rowOrCol);
    }
}

/// Make an English description of the control or sizer.
wxString wbFlexGridSizerProxy::GetEnglishDescriptionElement()
{
    int nCols = (int) GetPropertyLong(_T("Columns"));
    int nRows = (int) GetPropertyLong(_T("Rows"));
    // int colSpace = (int) GetPropertyLong(_T("ColumnSpacing"));
    // int rowSpace = (int) GetPropertyLong(_T("RowSpacing"));

    wxString str;

    str << wxT("This is a wxFlexGridSizer with ") << nRows << wxT(" rows ");
    str << wxT("and ") << nCols << wxT(" columns.");

    wbConvertTextToHTML(str);
    return str;
}

// Returns the title to be shown in the project tree.
wxString wbFlexGridSizerProxy::GetTreeTitle() const
{
    wxString name(wxT("wxFlexGridSizer"));
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        name << wxT(": ") << memberVariableName;
    return name;
}

#if wbUSE_GRID_BAG_SIZER
IMPLEMENT_DYNAMIC_CLASS(wbGridBagSizerProxy, wbFlexGridSizerProxy)

/// Creates the element.
bool wbGridBagSizerProxy::CreateElement(bool inEditor)
{
    if (m_sizer)
        return true;

    //int nCols = (int) GetPropertyLong(_T("Columns"));
    //int nRows = (int) GetPropertyLong(_T("Rows"));
    int colSpace = (int) GetPropertyLong(_T("ColumnSpacing"));
    int rowSpace = (int) GetPropertyLong(_T("RowSpacing"));
    wxString growableCols = GetPropertyString(_T("GrowableColumns"));
    wxString growableRows = GetPropertyString(_T("GrowableRows"));
    int emptyCellWidth = GetPropertyLong(_T("Empty cell width"));
    int emptyCellHeight = GetPropertyLong(_T("Empty cell height"));

    // TODO: shouldn't rowSpace, colSpace be converted?
    m_sizer = new wxGridBagSizer(/* nRows, nCols, */ rowSpace, colSpace);
    ((wxGridBagSizer*) m_sizer)->SetEmptyCellSize(ConvertUnitForSpacing(wxSize(emptyCellWidth, emptyCellHeight)));

    ApplyRowsOrCols(growableRows, true);
    ApplyRowsOrCols(growableCols, false);

    AddToParentSizer();

    ApplyProperties(false);

    return (m_sizer != NULL);
}

/// Adds properties.
void wbGridBagSizerProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("Growable columns (0, 1, ...)."),
        wxVariant(_T(""), wxT("GrowableColumns"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Growable rows (0, 1, ...)."),
        wxVariant(_T(""), wxT("GrowableRows"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The space in pixels between columns."),
        wxVariant((long) 0, wxT("ColumnSpacing"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The space in pixels between rows."),
        wxVariant((long) 0, wxT("RowSpacing"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The width of an empty cell in pixels."),
        wxVariant((long) 10, wxT("Empty cell width"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The height of an empty cell in pixels."),
        wxVariant((long) 20, wxT("Empty cell height"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theSizer. Leave blank if you don't need a member variable for this sizer."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    if (GetParent() && GetParent()->IsKindOf(CLASSINFO(wbDialogProxy)))
    {
        // Don't add properties if it's the top-level sizer.
    }
    else
        AddSizerItemProperties(parent);

    AddPlatformProperties();
}


/// Called when the user has changed a property.
wbApplyValue wbGridBagSizerProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (wbFlexGridSizerProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());

    if (name == wxT("GrowableColumns") || name == wxT("GrowableRows"))
    {
        // We can't remove the growable rows and columns
        // and reapply them (there's no function for that)
        // so we'll have to recreate the hierarchy.
        if (recreate && IsVisibleForPlatform())
            RecreateElementHierarchy();
        return wbOK;
    }
    else if (name == wxT("Empty cell width"))
    {
        if (m_sizer && recreate)
        {
            int emptyCellWidth = (int) prop->GetVariant().GetLong();
            int emptyCellHeight = (int) GetPropertyLong(_T("Empty cell height"));

            // Empty cell size can't be zero
            if (emptyCellWidth <= 0)
            {
                wxMessageBox(_("Cannot set empty cell dimension to zero or less."), _("Grid Bag Sizer"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());
                prop->GetVariant() = oldValue;
                return wbFAIL;
            }
            
            ((wxGridBagSizer*) m_sizer)->SetEmptyCellSize(ConvertUnitForSpacing(wxSize(emptyCellWidth, emptyCellHeight)));
        }
        return wbOK;
    }
    else if (name == wxT("Empty cell height"))
    {
        if (m_sizer && recreate)
        {
            int emptyCellHeight = (int) prop->GetVariant().GetLong();
            int emptyCellWidth = (int) GetPropertyLong(_T("Empty cell width"));

            // Empty cell size can't be zero
            if (emptyCellHeight <= 0)
            {
                wxMessageBox(_("Cannot set empty cell dimension to zero or less."), _("Grid Bag Sizer"), wxOK|wxICON_INFORMATION, pmGetProjectManager().GetCurrentFrame());
                prop->GetVariant() = oldValue;
                return wbFAIL;
            }
            
            ((wxGridBagSizer*) m_sizer)->SetEmptyCellSize(ConvertUnitForSpacing(wxSize(emptyCellWidth, emptyCellHeight)));
        }
        return wbOK;
    }

    return wbUNKNOWN;
}

/// Generate C++ code for this element.
wxString wbGridBagSizerProxy::GenerateCPPCode(int codeStyle)
{
    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();

    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    wxString identifier = GetIdentifierOrMember();
    wxString str;

    int colSpace = (int) GetPropertyLong(_T("ColumnSpacing"));
    int rowSpace = (int) GetPropertyLong(_T("RowSpacing"));

    str << wxT("\t");

    if (memberVariableName != identifier)
        str << wxT("wxGridBagSizer* ");

    str << identifier << wxT(" = new wxGridBagSizer(");
//    str << noRows << wxT(", ") << noCols << wxT(", ");
    str << rowSpace << wxT(", ") << colSpace;
    str << wxT(");\n");

#if 0
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        str << wxT("\t") << memberVariableName << wxT(" = ") << GetIdentifier() << wxT(";\n");
#endif

    int emptyCellWidth = GetPropertyLong(_T("Empty cell width"));
    int emptyCellHeight = GetPropertyLong(_T("Empty cell height"));
    str << wxT("\t") << identifier << wxT("->SetEmptyCellSize(");
    wxString parentVariable = FindSuitableAncestorWindowVariable();
    if (useDialogUnits && topProxy && !topProxy->GetUseSizerPixelCompatibility())
        str << wxT("wxDLG_UNIT(") << parentVariable /* topProxy->GetIdentifierOrMember() */ << wxT(", wxSize(") << emptyCellWidth << wxT(", ") << emptyCellHeight << wxT(")));\n");
    else
        str << wxT("wxSize(") << emptyCellWidth << wxT(", ") << emptyCellHeight << wxT("));\n");

    str << GenerateCPPCodeAddToParent();

    return str;
}

/// Parse the comma-delimited string of growable rows or columns
/// and add to the sizer.
#if 0
void wbGridBagSizerProxy::ApplyRowsOrCols(const wxString& growableSpec, bool growRows)
{
    wxFlexGridSizer* flexSizer = (wxFlexGridSizer*) m_sizer;
    if (!flexSizer)
        return;

    wxStringTokenizer tokenizer(growableSpec, _T(","));
    while (tokenizer.HasMoreTokens())
    {
        wxString token = tokenizer.GetNextToken();
        int rowOrCol = wxAtoi(token);
        if (growRows)
            flexSizer->AddGrowableRow(rowOrCol);
        else
            flexSizer->AddGrowableCol(rowOrCol);
    }
}
#endif

/// Allows a proxy class to take action after
/// addition of a child
void wbGridBagSizerProxy::OnAddChild(wbProxy* proxy)
{
    {
        stPropertyCategory category(wxTRANSLATE("Size"));
        
        if (!proxy->GetProperties().FindProperty(wxT("Grid x")))
        {
            proxy->GetProperties().AddProperty(
                new wbProperty(
                _("The column position in the parent grid sizer."),
                wxVariant((long) proxy->m_gridPosition.x, wxT("Grid x"))));
        }
        
        if (!proxy->GetProperties().FindProperty(wxT("Grid y")))
        {
            proxy->GetProperties().AddProperty(
                new wbProperty(
                _("The row position in the parent grid sizer."),
                wxVariant((long) proxy->m_gridPosition.y, wxT("Grid y"))));
        }
        
        if (!proxy->GetProperties().FindProperty(wxT("Span x")))
        {
            proxy->GetProperties().AddProperty(
                new wbProperty(
                _("The column span value for the parent grid sizer."),
                wxVariant((long) wxMax(1, proxy->m_gridSpan.x), wxT("Span x"))));
        }
        
        if (!proxy->GetProperties().FindProperty(wxT("Span y")))
        {
            proxy->GetProperties().AddProperty(
                new wbProperty(
                _("The row span value for the parent grid sizer."),
                wxVariant((long) wxMax(1, proxy->m_gridSpan.y), wxT("Span y"))));
        }
    }

    wxGridBagSizer* sizer = wxDynamicCast(m_sizer, wxGridBagSizer);
    if (sizer)
    {
        wxGBPosition pos(proxy->m_gridPosition.y, proxy->m_gridPosition.x);

        if (wbProxyTakeEditorValues::TakeEditorValues())
        {
            pos = wbProxyTakeEditorValues::GetCellPosition();
        }

        if (pos.GetRow() == -1 || pos.GetCol() == -1)
            pos = wxGBPosition(0, 0);

        // TODO: need a better way to do this, since it'll go off the
        // dialog easily
        while (sizer->FindItemAtPosition(pos))
        {
            pos.SetCol(pos.GetCol() + 1);
        }
        proxy->SetPropertyLong(wxT("Grid x"), pos.GetCol(), false);
        proxy->SetPropertyLong(wxT("Grid y"), pos.GetRow(), false);
    }
}

/// Allows a proxy class to take action after
/// removal of a child
void wbGridBagSizerProxy::OnRemoveChild(wbProxy* proxy, int flags)
{
    // Problem: we need to remember these! Maybe store them
    // in actual wbProxy variables, and restore them later.

    if ((flags & wbREMOVE_CHILD_HIDING) == 0)
    {
        proxy->m_gridPosition = wxPoint(proxy->GetPropertyLong(wxT("Grid x")), proxy->GetPropertyLong(wxT("Grid y")));
        proxy->m_gridSpan = wxSize(proxy->GetPropertyLong(wxT("Span x")), proxy->GetPropertyLong(wxT("Span y")));
        
        proxy->GetProperties().DeleteProperty(wxT("Grid x"));
        proxy->GetProperties().DeleteProperty(wxT("Grid y"));
        proxy->GetProperties().DeleteProperty(wxT("Span x"));
        proxy->GetProperties().DeleteProperty(wxT("Span y"));
    }
} 

/// Make an English description of the control or sizer.
wxString wbGridBagSizerProxy::GetEnglishDescriptionElement()
{
    // int colSpace = (int) GetPropertyLong(_T("ColumnSpacing"));
    // int rowSpace = (int) GetPropertyLong(_T("RowSpacing"));

    wxString str;
    // TODO
    str << wxT("This is a wxGridBagSizer.") ;
#if 0
    str << wxT("This is a wxGridBagSizer with ") << nRows << wxT(" rows ");
    str << wxT("and ") << nCols << wxT(" columns.");
#endif
    wbConvertTextToHTML(str);
    return str;
}

/// Get the max number of rows and cols, based on
/// the elements in the sizer.
wxSize wbGridBagSizerProxy::GetRowColCount()
{
    int rows = 0;
    int cols = 0;
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        wxPoint pos = wxPoint(childProxy->GetPropertyLong(wxT("Grid x")), childProxy->GetPropertyLong(wxT("Grid y")));

        // The size of a row or col is one greater than the largest coordinate
        pos.x ++;
        pos.y ++;

        if (pos.x > cols)
            cols = pos.x;
        if (pos.y > rows)
            rows = pos.y;        

        node = node->GetNext();
    }

    return wxSize(cols, rows);
}

/// Draw this element if there is no other visual representation.
bool wbGridBagSizerProxy::Draw(wxDC& dc, wxWindow* win)
{
    if (m_sizer)
    {
        return DrawCells(dc, win);
    }
    return true;
}

/// Draw the rows and columns dividers on the given DC.
/// TODO: maybe have a virtual function in wbProxy to
/// allow a proxy to draw its own background stuff.
bool wbGridBagSizerProxy::DrawCells(wxDC& dc, wxWindow* win)
{
    wxGridBagSizer* sizer = wxDynamicCast(m_sizer, wxGridBagSizer);
    if (!sizer)
        return false;

    wxSize rowsCols = GetRowColCount();
    if (rowsCols.x == 0 && rowsCols.y == 0)
        return false;

    // The real controls may not have been created and so this could
    // cause an assert if we try to access non-existent cells
    if (sizer->GetCols() < rowsCols.x || sizer->GetRows() < rowsCols.y)
        return false;

    wxPoint sizerPosition = sizer->GetPosition();
    wxSize sizerSize = sizer->GetSize();

    int rowSpacing = (int) GetPropertyLong(wxT("RowSpacing"));
    int colSpacing = (int) GetPropertyLong(wxT("ColumnSpacing"));

    int maxX = sizerPosition.x + sizerSize.x;
    int maxY = sizerPosition.y + sizerSize.y;
    int i;

    CheckSizerPenInit();

#if 0
    wxColour winColour = win->GetBackgroundColour();
    if (winColour == gs_SizerPen.GetColour())
    {
        if (winColour == *wxBLACK)
            dc.SetPen(wxPen(*wxWHITE, 1, wxDOT));
        else
            dc.SetPen(wxPen(*wxBLACK, 1, wxDOT));
    }
    else
#endif
        dc.SetPen(gs_SizerPen);

    // TODO: dialog units

    // A cell may have a span so how does that help us draw the boundary?
    // For now, look at first cell.
    // Draw vertical lines
    int x = 0;
    i = 0;
    for (i = 0; i < rowsCols.x; i++)
    {
        wxSize cellSize = sizer->GetCellSize(0, i);
        cellSize.x += colSpacing;

        dc.DrawLine(x + sizerPosition.x, sizerPosition.y, x + sizerPosition.x, maxY);

        x += cellSize.x;
    }

    // Draw the remaining lines for non-existant cells to allow user to
    // choose alternative positions
    wxSize emptyCellSize = sizer->GetEmptyCellSize();
    emptyCellSize.x += colSpacing;
    emptyCellSize.y += rowSpacing;

    if (emptyCellSize.x > 0)
    {
        while ((x + sizerPosition.x) < maxX)
        {
            dc.DrawLine(x + sizerPosition.x, sizerPosition.y, x + sizerPosition.x, maxY);
            x += emptyCellSize.x;
        }
    }

    // Draw last line
    dc.DrawLine(maxX, sizerPosition.y, maxX, maxY);

    // Draw horizontal lines
    int y = 0;
    i = 0;
    for (i = 0; i < rowsCols.y; i++)
    {
        wxSize cellSize = sizer->GetCellSize(i, 0);
        cellSize.y += rowSpacing;
        dc.DrawLine(sizerPosition.x, y + sizerPosition.y, maxX, y + sizerPosition.y);
        y += cellSize.y;
    }

    if (emptyCellSize.y > 0)
    {
        while ((y + sizerPosition.y) < maxY)
        {
            dc.DrawLine(sizerPosition.x, y + sizerPosition.y, maxX, y + sizerPosition.y);
            y += emptyCellSize.y;
        }
    }

    // Draw last line
    dc.DrawLine(sizerPosition.x, maxY, maxX, maxY);

    if (m_currentCellPos != wxGBPosition(-1, -1))
    {
        if (!IsValidCell(m_currentCellPos))
            m_currentCellPos = wxGBPosition(-1, -1);
    }

    DrawCell(dc, m_currentCellPos, win);

    return true;
}

// Find the cell position for the given x, y
wxGBPosition wbGridBagSizerProxy::GetCellForPosition(const wxPoint& pos, wxWindow* win)
{
    wxGBPosition gbPos(-1, -1);

    wxGridBagSizer* sizer = wxDynamicCast(m_sizer, wxGridBagSizer);
    if (!sizer)
        return gbPos;

    wxSize rowsCols = GetRowColCount();
    if (rowsCols.x == 0 || rowsCols.y == 0)
        return wxGBPosition(0, 0);

    wxPoint sizerPosition = sizer->GetPosition();
    wxSize sizerSize = sizer->GetSize();
    int rowSpacing = (int) GetPropertyLong(wxT("RowSpacing"));
    int colSpacing = (int) GetPropertyLong(wxT("ColumnSpacing"));

    int maxX = sizerPosition.x + sizerSize.x;
    int maxY = sizerPosition.y + sizerSize.y;

    int i;

    // TODO: dialog units

    // Look at horizontal position
    int x = 0;
    i = 0;
    for (i = 0; i < rowsCols.x; i++)
    {
        wxSize cellSize = sizer->GetCellSize(0, i);
        cellSize.x += colSpacing;

        x += cellSize.x;

        if (pos.x >= sizerPosition.x && pos.x < (x + sizerPosition.x))
        {
            gbPos.SetCol(i);
            break;
        }
    }

    wxSize emptyCellSize = sizer->GetEmptyCellSize();
    emptyCellSize.x += colSpacing;
    emptyCellSize.y += rowSpacing;

    if (gbPos.GetCol() == -1 && emptyCellSize.x > 0)
    {
        // Look at the remaining lines for non-existant cells
        while ((x + sizerPosition.x) < maxX)
        {
            x += emptyCellSize.x;
            if (pos.x >= sizerPosition.x && pos.x < (x + sizerPosition.x))
            {
                gbPos.SetCol(i);
                break;
            }
            i ++;
        }
    }

    // Find vertical cell position
    int y = 0;
    i = 0;
    for (i = 0; i < rowsCols.y; i++)
    {
        wxSize cellSize = sizer->GetCellSize(i, 0);
        cellSize.y += rowSpacing;

        y += cellSize.y;
        
        if (pos.y >= sizerPosition.y && pos.y < (y + sizerPosition.y))
        {
            gbPos.SetRow(i);
            break;
        }
    }
    if (gbPos.GetRow() == -1 && emptyCellSize.y > 0)
    {
        while ((y + sizerPosition.y) < maxY)
        {
            y += emptyCellSize.y;

            if (pos.y >= sizerPosition.y && pos.y < (y + sizerPosition.y))
            {
                gbPos.SetRow(i);
                break;
            }
            i ++;
        }
    }

    return gbPos;
}

// Return the item at this position, if any
wbProxy* wbGridBagSizerProxy::GetItemForCell(const wxGBPosition& pos)
{
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();

        int row = (int) childProxy->GetPropertyLong(wxT("Grid y"));
        int col = (int) childProxy->GetPropertyLong(wxT("Grid x"));

        if (row == pos.GetRow() && col == pos.GetCol())
            return childProxy;

        node = node->GetNext();
    }

#if 0
    // Stupid implementation! And doesn't work for spacers because there's
    // no window or sizer to test.

    wxGridBagSizer* sizer = wxDynamicCast(m_sizer, wxGridBagSizer);
    if (!sizer)
        return NULL;

    wxSize rowsCols = GetRowColCount();
    if (rowsCols.x == 0 && rowsCols.y == 0)
        return NULL;

    if (pos.GetCol() > rowsCols.x || pos.GetRow() > rowsCols.y)
        return NULL;

    // Return the sizer item for the given grid cell, or NULL if there is no
    // item at that position. (non-recursive)
    wxGBSizerItem* item = sizer->FindItemAtPosition(pos);

    if (!item)
        return NULL;

    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* childProxy = (wbProxy*) node->GetData();
        wbWindowProxy* childWindow = wxDynamicCast(childProxy, wbWindowProxy);
        wbSizerProxy* childSizer = wxDynamicCast(childProxy, wbSizerProxy);

        if (childWindow && childWindow->GetWindow() == item->GetWindow())
            return childProxy;

        if (childSizer && childSizer->GetSizer() == item->GetSizer())
            return childProxy;

        node = node->GetNext();
    }
#endif
    
    return NULL;
}

// Return the sizer item at this position, if any
wxGBSizerItem* wbGridBagSizerProxy::GetSizerItem(const wxGBPosition& pos)
{
    wxGridBagSizer* sizer = wxDynamicCast(m_sizer, wxGridBagSizer);
    if (!sizer)
        return NULL;

    wxSize rowsCols = GetRowColCount();
    if (rowsCols.x == 0 && rowsCols.y == 0)
        return NULL;

    if (pos.GetCol() >= rowsCols.x || pos.GetRow() >= rowsCols.y)
        return NULL;

    // Return the sizer item for the given grid cell, or NULL if there is no
    // item at that position. (non-recursive)
    wxGBSizerItem* item = sizer->FindItemAtPosition(pos);

    return item;
}

/// Draw or erase the given cell
bool wbGridBagSizerProxy::DrawCell(wxDC& dc, wxGBPosition& pos, wxWindow* win)
{
    if (m_currentCellPos == wxGBPosition(-1, -1))
        return false;

    wxRect rect = GetCellRect(m_currentCellPos, win);
    if (rect.GetWidth() > 0 && rect.GetHeight() > 0)
    {
        dc.SetPen(wxPen(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT)));
        dc.SetBrush(*wxTRANSPARENT_BRUSH);
        dc.DrawRectangle(rect);
    }

    return true;
}

/// Find the rectangle for the given cell
wxRect wbGridBagSizerProxy::GetCellRect(const wxGBPosition& pos, wxWindow* win)
{
    wxGridBagSizer* sizer = wxDynamicCast(m_sizer, wxGridBagSizer);
    if (!sizer)
        return wxRect();

    int rowSpacing = (int) GetPropertyLong(wxT("RowSpacing"));
    int colSpacing = (int) GetPropertyLong(wxT("ColumnSpacing"));

    wxSize rowsCols = GetRowColCount();
    if (rowsCols.x == 0 || rowsCols.y == 0)
        return wxRect();

    wxRect rect(-1, -1, -1, -1);

    wxPoint sizerPosition = sizer->GetPosition();
    wxSize sizerSize = sizer->GetSize();

    int i;

    // Look at horizontal position
    int x = 0;
    i = 0;
    for (i = 0; i < rowsCols.x; i++)
    {
        wxSize cellSize = sizer->GetCellSize(0, i);
        cellSize.x += colSpacing;

        if (i == pos.GetCol())
        {
            rect.x = x + sizerPosition.x;
            rect.width = cellSize.x;

            break;
        }

        x += cellSize.x;
    }

    wxSize emptyCellSize = sizer->GetEmptyCellSize();
    emptyCellSize.x += colSpacing;
    emptyCellSize.y += rowSpacing;

    // The remaining (non-existent) cell widths are all the same size
    if (rect.x == -1)
    {
        rect.x = x + sizerPosition.x + (pos.GetCol() - i)* emptyCellSize.x;
        rect.width = emptyCellSize.x;
    }

    // Find vertical cell position
    int y = 0;
    i = 0;
    for (i = 0; i < rowsCols.y; i++)
    {
        wxSize cellSize = sizer->GetCellSize(i, 0);
        cellSize.y += rowSpacing;

        if (i == pos.GetRow())
        {
            rect.y = y + sizerPosition.y;
            rect.height = cellSize.y;
            break;
        }

        y += cellSize.y;
    }
    // The remaining (non-existent) cell heights are all the same size
    if (rect.y == -1)
    {
        rect.y = y + sizerPosition.y + (pos.GetRow() - i)* emptyCellSize.y;
        rect.height = emptyCellSize.y;
    }

    rect.width ++; rect.height ++;

    return rect;
}



/// Set/get the current 'cursor' position
void wbGridBagSizerProxy::SetCurrentPosition(const wxGBPosition& pos, wxWindow* win, bool redraw)
{
    if (redraw && win)
    {
        if (m_currentCellPos != wxGBPosition(-1, -1))
        {
            // Check the current cell pos is valid before refreshing its area.
            // TODO: do we need to call CalcMin on sizer after deleting/adding stuff, to recalculate
            // grid size?
            if (IsValidCell(m_currentCellPos))
            {
                wxRect rect = GetCellRect(m_currentCellPos, win);
                if (rect.GetWidth() > 0 && rect.GetHeight() > 0)
                {
                    win->RefreshRect(rect);
                }
            }
        }
    }
    
    m_currentCellPos = pos;

    if (redraw && win)
    {
        wxRect rect = GetCellRect(m_currentCellPos, win);
        if (rect.GetWidth() > 0 && rect.GetHeight() > 0)
        {
            win->RefreshRect(rect);
        }
    }
}

bool wbGridBagSizerProxy::IsValidCell(const wxGBPosition& pos) const
{
    wxGridBagSizer* sizer = wxDynamicCast(m_sizer, wxGridBagSizer);
    return (sizer != NULL) && pos.GetRow() >= 0 && pos.GetCol() >= 0 && (pos.GetRow() < sizer->GetRows()) && (pos.GetCol() < sizer->GetCols()) ;
}

// Insert/delete a column or row
bool wbGridBagSizerProxy::InsertDeleteRowColumn(const wxGBPosition& pos, bool row, bool doDelete)
{
    // Problem: we're not set up to do multiple operations at once.
    return false;
}

/// Returns all the include files needed by this object.
void wbGridBagSizerProxy::EnumerateIncludeFilesH(wxArrayString& includes)
{
    if (includes.Index(wxT("wx/gbsizer.h")) == wxNOT_FOUND)
        includes.Add(wxT("wx/gbsizer.h"));
}

// Allocate all children with reasonable default positions so doesn't give an error,
// for example if replace their parent with this grid bag sizer.
void wbGridBagSizerProxy::AllocateChildPositions()
{
    int x = 0;
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbProxy* child = (wbProxy*) node->GetData();
        child->SetPropertyLong(wxT("Grid x"), x, false);
        child->SetPropertyLong(wxT("Grid y"), 0, false);

        x ++;
        node = node->GetNext();
    }
}

/// Insert an item (missing from wxGridBagSizer)
bool wbGridBagSizerProxy::InsertItem(int pos, wxGridBagSizer* sizer, wxGBSizerItem *item)
{
    wxCHECK_MSG( !sizer->CheckForIntersection(item), false,
                 wxT("An item is already at that position") );
    sizer->GetChildren().Insert(pos, item);
    item->SetGBSizer(sizer);
    if ( item->GetWindow() )
        item->GetWindow()->SetContainingSizer(sizer);

    return true;
}

// Returns the title to be shown in the project tree.
wxString wbGridBagSizerProxy::GetTreeTitle() const
{
    wxString name(wxT("wxGridBagSizer"));
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        name << wxT(": ") << memberVariableName;
    return name;
}

#endif

IMPLEMENT_DYNAMIC_CLASS(wbSpacerProxy, wbControlProxy)

/// Do initialisation after first creation of element
/// Override wbWindowProxy::Initialize since we don't
/// want to add Id to this item
void wbSpacerProxy::Initialize()
{
}


/// Creates the element.
bool wbSpacerProxy::CreateElement(bool inEditor)
{
    if (!m_created)
    {
        AddToParentSizer();
        ApplyProperties(false);
    }
    return true;
}

/// Finds the index of this spacer
int wbSpacerProxy::FindSizerIndex()
{
    wbSizerProxy* parentSizer = wxDynamicCast(GetParent(), wbSizerProxy);
    if (parentSizer && parentSizer->GetSizer())
    {
        // Find the position -- but ignoring any items that are no longer
        // associated with actual sizers or windows.
        int index = 0;
        wxObjectList::compatibility_iterator node = parentSizer->GetChildren().GetFirst();
        while (node)
        {
            wbProxy* childProxy = (wbProxy*) node->GetData();
            wbWindowProxy* windowProxy = wxDynamicCast(childProxy, wbWindowProxy);
            wbSizerProxy* sizerProxy = wxDynamicCast(childProxy, wbSizerProxy);
            wbSpacerProxy* spacerProxy = wxDynamicCast(childProxy, wbSpacerProxy);
            if (windowProxy)
            {
                if (windowProxy == this)
                {
                    node = NULL;
                    break;
                }
                else if (windowProxy->GetWindow() || (spacerProxy && spacerProxy->Ok()))
                    index ++;
            }
            if (sizerProxy && sizerProxy->GetSizer())
            {
                index ++;
            }
            node = node->GetNext();
        }
        return index;
    }
    return wxNOT_FOUND;
}

/// Destroys the element.
bool wbSpacerProxy::DestroyElement()
{
    wbSizerProxy* parentSizer = wxDynamicCast(GetParent(), wbSizerProxy);
    if (parentSizer && parentSizer->GetSizer() && m_created)
    {
        int index = FindSizerIndex();
        if (index != wxNOT_FOUND)
            parentSizer->GetSizer()->Remove(index);
    }
    m_created = false;
    return true;
}

/// Get the rectangle (relative to the parent window)
/// for this element.
wxRect wbSpacerProxy::GetRect()
{
    wxSizerItem* sizerItem = FindSizerItem();
    if (sizerItem && sizerItem->IsShown())
    {
        wxPoint pos = sizerItem->GetPosition();
        wxSize sz = sizerItem->GetSize();
        return wxRect(pos, sz);
    }
    else
        return wxRect(-1, -1, -1, -1);
}

/// Draw this element if there is no other visual representation.
bool wbSpacerProxy::Draw(wxDC& dc, wxWindow* win)
{
    if (m_created)
    {
        wxRect rect(GetRect());
        if (rect.GetWidth() > 0 && rect.GetHeight() > 0)
        {
            CheckSizerPenInit();

            wxBrush brush(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));

#if 0
            wxColour winColour = win->GetBackgroundColour();
            if (winColour == gs_SizerPen.GetColour())
            {
                if (winColour == *wxBLACK)
                    dc.SetPen(wxPen(*wxWHITE, 1, wxDOT));
                else
                    dc.SetPen(wxPen(*wxBLACK, 1, wxDOT));
            }
            else
#endif
                dc.SetPen(gs_SizerPen);

            dc.SetBrush(brush);
            dc.DrawRectangle(rect);
        }
    }
    return true;
}

/// Apply width and height properties.
wbApplyValue wbSpacerProxy::ApplySizeProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    wxString name(prop->GetName());

    if (name == wxT("Width"))
    {
        long width = ConvertUnitX(prop->GetVariant().GetLong());
        long height = ConvertUnitY(GetPropertyLong(wxT("Height")));
        wbSizerProxy* parentSizer = wxDynamicCast(GetParent(), wbSizerProxy);
        if (parentSizer && parentSizer->GetSizer())
        {
            int index = FindSizerIndex();
            if (index == wxNOT_FOUND || index >= (int) parentSizer->GetSizer()->GetChildren().GetCount())
                return wbOK;
            parentSizer->GetSizer()->SetItemMinSize(index, width, height);
        }
        return wbOK;
    }
    else if (name == wxT("Height"))
    {
        long height = ConvertUnitX(prop->GetVariant().GetLong());
        long width = ConvertUnitY(GetPropertyLong(wxT("Width")));
        wbSizerProxy* parentSizer = wxDynamicCast(GetParent(), wbSizerProxy);
        if (parentSizer && parentSizer->GetSizer())
        {
            int index = FindSizerIndex();
            if (index == wxNOT_FOUND || index >= (int) parentSizer->GetSizer()->GetChildren().GetCount())
                return wbOK;
            parentSizer->GetSizer()->SetItemMinSize(index, width, height);
        }
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Find the sizer item for this element.
wxSizerItem* wbSpacerProxy::FindSizerItem()
{
    if (!m_created)
        return NULL;

    wbSizerProxy* parentSizer = wxDynamicCast(GetParent(), wbSizerProxy);
    if (parentSizer && parentSizer->GetSizer())
    {
        int index = FindSizerIndex();
        if (index == wxNOT_FOUND || index >= (int) parentSizer->GetSizer()->GetChildren().GetCount())
            return NULL;
        if (parentSizer->GetSizer()->GetChildren().Item(index))
            return (wxSizerItem*) parentSizer->GetSizer()->GetChildren().Item(index)->GetData();
        else
            return NULL;
    }
    return NULL;
}

/// Adds properties.
void wbSpacerProxy::AddProperties(wbProxy* parent)
{
    AddSizerItemProperties(parent);
#if 1
    SetPropertyLong(wxT("Width"), (long) ConvertToDialogUnitsDefaultX(wbSPACER_SIZE), false);
    SetPropertyLong(wxT("Height"), (long) ConvertToDialogUnitsDefaultY(wbSPACER_SIZE), false);
#else
    SetPropertyLong(wxT("Width"), (long) ConvertUnitX(5, wbTO_DIALOG), false);
    SetPropertyLong(wxT("Height"), (long) ConvertUnitY(5, wbTO_DIALOG), false);
#endif

    AddPlatformProperties();
}


/// Called when the user has changed a property.
wbApplyValue wbSpacerProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    if (ApplySizeProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    return wbUNKNOWN;
}

/// Adds the sizer to the parent sizer.
void wbSpacerProxy::AddToParentSizer()
{
    wbSizerProxy* sizerParentProxy = wxDynamicCast(GetParent(), wbSizerProxy);

#if wbUSE_GRID_BAG_SIZER
    wbGridBagSizerProxy* gridBagSizerParentProxy = wxDynamicCast(GetParent(), wbGridBagSizerProxy);
    if (gridBagSizerParentProxy)
    {
        wxASSERT( gridBagSizerParentProxy->GetSizer() != NULL );

        int flag = GetSizerStyle();
        int border = GetSizerBorder();
        int width = (int) ConvertUnitX(GetPropertyLong(wxT("Width")));
        int height = (int) ConvertUnitY(GetPropertyLong(wxT("Height")));

        wxGBPosition pos(GetPropertyLong(wxT("Grid y")), GetPropertyLong(wxT("Grid x")));
        wxGBSpan span(GetPropertyLong(wxT("Span y")), GetPropertyLong(wxT("Span x")));
        int index = FindSizerIndex();
        if (index > -1 && index < (int) (sizerParentProxy->GetSizer()->GetChildren().GetCount()))
        {
            wxGBSizerItem* item = new wxGBSizerItem(width, height, pos, span, flag, border, NULL);
            gridBagSizerParentProxy->InsertItem(index, (wxGridBagSizer*) gridBagSizerParentProxy->GetSizer(), item);
            
            m_created = true;
        }
        else
        {
            ((wxGridBagSizer*) gridBagSizerParentProxy->GetSizer())->Add(width, height, pos, span, flag, border);
            m_created = true;
        }
    }
    else
#endif
    if (sizerParentProxy && !m_created)
    {
        wxASSERT(sizerParentProxy->GetSizer() != NULL);

        int option = GetSizerOption();
        int flag = GetSizerStyle();
        int border = GetSizerBorder();
        int width = (int) ConvertUnitXForSpacing(GetPropertyLong(wxT("Width")));
        int height = (int) ConvertUnitYForSpacing(GetPropertyLong(wxT("Height")));

        //int index = sizerParentProxy->GetChildren().IndexOf(this);
        int index = FindSizerIndex();
#if 0
        if ((index < (int) (sizerParentProxy->GetChildren().GetCount() - 1)) &&
            ((int)sizerParentProxy->GetSizer()->GetChildren().GetCount() > index))
#endif
        if (index > -1 && index < (int) (sizerParentProxy->GetSizer()->GetChildren().GetCount()))
            sizerParentProxy->GetSizer()->Insert(index, width, height, option, flag, border);
        else
            sizerParentProxy->GetSizer()->Add(width, height, option, flag, border);
        m_created = true;
    }
}

/// Generate C++ code for this element.
wxString wbSpacerProxy::GenerateCPPCode(int codeStyle)
{
    wxString str;
    str << GenerateCPPCodeAddToParent();

    return str;
}

/// Generate the code to add this to the parent sizer.
wxString wbSpacerProxy::GenerateCPPCodeAddToParent(const wxString& identifier, bool useDummyNames)
{
    wxString str;

    bool useDialogUnits = false;
    wbWindowProxy* topProxy = wxDynamicCast(FindTopLevelProxy(), wbWindowProxy);
    if (topProxy && topProxy->GetDocument())
        useDialogUnits = topProxy->GetDocument()->GetDialogUnits();

    wbSizerProxy* sizerParentProxy = wxDynamicCast(GetParent(), wbSizerProxy);
    wbGridBagSizerProxy* gridBagSizerParentProxy = wxDynamicCast(GetParent(), wbGridBagSizerProxy);
    if (sizerParentProxy)
    {
        int option = GetSizerOption();
        wxString flag = GetSizerStyleString();
        int border = GetSizerBorder(false /* don't convert from dialog units */);
        int width = GetPropertyLong(wxT("Width"));
        int height = GetPropertyLong(wxT("Height"));
        // No, don't convert twice
        //int width = (int) ConvertUnitX(GetPropertyLong(wxT("Width")));
        //int height = (int) ConvertUnitY(GetPropertyLong(wxT("Height")));
        if (width == -1)
            width = 0;
        if (height == -1)
            height = 0;

        wxString parentIdentifier = sizerParentProxy->GetIdentifierOrMember();
        if (useDummyNames)
        {
            parentIdentifier = wxT("parentSizer");
        }

        str << wxT("\t") << parentIdentifier << wxT("->Add(");
        // Don't test for compatibility because before we pre-converted so should still convert.
        wxString parentVariable = FindSuitableAncestorWindowVariable();
        if (useDialogUnits && topProxy)
            str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", wxSize(") << width << wxT(", -1)).x, wxDLG_UNIT(") << parentVariable << wxT(", wxSize(-1, ") << height << wxT(")).y, ");
        else
            str << width << wxT(", ") << height << wxT(", ");

        if (gridBagSizerParentProxy)
        {
            wxGBPosition pos(GetPropertyLong(wxT("Grid y")), GetPropertyLong(wxT("Grid x")));
            wxGBSpan span(GetPropertyLong(wxT("Span y")), GetPropertyLong(wxT("Span x")));
            str << wxT("wxGBPosition(") << pos.GetRow() << wxT(", ") << pos.GetCol() << wxT("), ");
            str << wxT("wxGBSpan(") << span.GetRowspan() << wxT(", ") << span.GetColspan() << wxT("), ");
        }
        else
        {
            str << option << wxT(", ");
        }
        
        str << flag << wxT(", ");

        if (useDialogUnits && topProxy && border != 0 && !topProxy->GetUseSizerPixelCompatibility())
            str << wxT("wxDLG_UNIT(") << parentVariable << wxT(", wxSize(") << border << wxT(", -1)).x");
        else
            str << border;
        str << wxT(");\n");
    }
    return str;
}

/// Make an English description of the control or sizer.
wxString wbSpacerProxy::GetEnglishDescriptionElement()
{
    long width = GetPropertyLong(wxT("Width"));
    long height = GetPropertyLong(wxT("Height"));
    wxString idName = GetPropertyString(wxT("Id name"));

    wxString str;
    str << wxT("This spacer has") ;
    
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

#if wbUSE_STDDIALOGBUTTONSIZER

IMPLEMENT_DYNAMIC_CLASS(wbStdDialogButtonSizerProxy, wbBoxSizerProxy)

// Helper function
wxButton* wbAddButton(wxList& list, wxButton* but)
{
    list.Append(but);
    return but;
}

/// Creates the window.
bool wbStdDialogButtonSizerProxy::CreateElement(bool inEditor)
{
    if (m_sizer)
        return true;

    // Use this opportunity to remove redundant
    // properties
    if (GetParent() && (GetParent()->IsKindOf(CLASSINFO(wbDialogProxy))
#if wbUSE_FRAME_EDITOR
        || GetParent()->IsKindOf(CLASSINFO(wbFrameProxy))
#endif
        ))
    {
        GetProperties().DeleteProperty(wxT("AlignV"));
        GetProperties().DeleteProperty(wxT("AlignH"));
        GetProperties().DeleteProperty(wxT("Border"));
        GetProperties().DeleteProperty(wxT("Stretch factor"));
        GetProperties().DeleteProperty(wxT("wxLEFT"));
        GetProperties().DeleteProperty(wxT("wxRIGHT"));
        GetProperties().DeleteProperty(wxT("wxTOP"));
        GetProperties().DeleteProperty(wxT("wxBOTTOM"));
    }
    bool createOK = GetPropertyBool(wxT("wxID_OK"));
    bool createCancel = GetPropertyBool(wxT("wxID_CANCEL"));
    bool createYes = GetPropertyBool(wxT("wxID_YES"));
    bool createNo = GetPropertyBool(wxT("wxID_NO"));
    bool createApply = GetPropertyBool(wxT("wxID_APPLY"));
    bool createHelp = GetPropertyBool(wxT("wxID_HELP"));
    bool createContextHelp = GetPropertyBool(wxT("wxID_CONTEXT_HELP"));
    bool createSave = GetPropertyBool(wxT("wxID_SAVE"));

    // TODO: how to handle default button? Need extra property for default button
    // with drop-down list of button names

    wxStdDialogButtonSizer* sizer = new wxStdDialogButtonSizer();
    m_sizer = sizer;

    wxWindow* parent = FindParentWindow();
    if (parent)
    {
        if (createOK)
            CreateButton(wxT("wxID_OK"), wxID_OK, true);
        else
            DeleteButton(wxT("wxID_OK"));

        if (createCancel)
            CreateButton(wxT("wxID_CANCEL"), wxID_CANCEL, true);
        else
            DeleteButton(wxT("wxID_CANCEL"));

        if (createYes)
            CreateButton(wxT("wxID_YES"), wxID_YES, true);
        else
            DeleteButton(wxT("wxID_YES"));

        if (createNo)
            CreateButton(wxT("wxID_NO"), wxID_NO, true);
        else
            DeleteButton(wxT("wxID_NO"));

        if (createApply)
            CreateButton(wxT("wxID_APPLY"), wxID_APPLY, true);
        else
            DeleteButton(wxT("wxID_APPLY"));

        if (createSave)
            CreateButton(wxT("wxID_SAVE"), wxID_SAVE, true);
        else
            DeleteButton(wxT("wxID_SAVE"));

        if (createHelp)
            CreateButton(wxT("wxID_HELP"), wxID_HELP, true);
        else
            DeleteButton(wxT("wxID_HELP"));

        if (createContextHelp)
            CreateButton(wxT("wxID_CONTEXT_HELP"), wxID_CONTEXT_HELP, true);
        else
            DeleteButton(wxT("wxID_CONTEXT_HELP"));

#if 0
        if (createOK)
            sizer->AddButton(wbAddButton(m_sizerButtons, new wxButton(parent, wxID_OK)));
        if (createCancel)
            sizer->AddButton(wbAddButton(m_sizerButtons, new wxButton(parent, wxID_CANCEL)));
        if (createYes)
            sizer->AddButton(wbAddButton(m_sizerButtons, new wxButton(parent, wxID_YES)));
        if (createNo)
            sizer->AddButton(wbAddButton(m_sizerButtons, new wxButton(parent, wxID_NO)));
        if (createApply)
            sizer->AddButton(wbAddButton(m_sizerButtons, new wxButton(parent, wxID_APPLY)));
        if (createSave)
            sizer->AddButton(wbAddButton(m_sizerButtons, new wxButton(parent, wxID_SAVE)));
        if (createHelp)
            sizer->AddButton(wbAddButton(m_sizerButtons, new wxButton(parent, wxID_HELP)));
        if (createContextHelp)
            sizer->AddButton(wbAddButton(m_sizerButtons, new wxButton(parent, wxID_CONTEXT_HELP)));
#endif
    }
    sizer->Realize();

    AddToParentSizer();

    ApplyProperties(false);

    return (m_sizer != NULL);
}

/// Destroys the sizer and its button children
bool wbStdDialogButtonSizerProxy::DestroyElement()
{
#if 0
    wxObjectList::compatibility_iterator node = m_sizerButtons.GetFirst();
    while (node)
    {
        wxButton* button = (wxButton*) node->GetData();
        delete button;
        node = node->GetNext();
    }
    m_sizerButtons.Clear();
#endif
    return wbBoxSizerProxy::DestroyElement();
}

// Helper: find button with given id name
wbButtonProxy* wbStdDialogButtonSizerProxy::FindButton(const wxString& idName)
{
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbButtonProxy* button = wxDynamicCast(node->GetData(), wbButtonProxy);
        if (button && button->GetPropertyString(wxT("Id name")) == idName)
            return button;

        node = node->GetNext();
    }
    return NULL;
}

// Helper: delete button with given id name
bool wbStdDialogButtonSizerProxy::DeleteButton(const wxString& idName)
{
    wbButtonProxy* button = FindButton(idName);
    if (button)
    {
        button->DestroyElement();

        if (button->GetDocument())
            button->GetDocument()->DeleteDocument(pmDELETE_DOC_FORCE);
        return true;
    }
    else
        return false;
}

// Helper: create button with given id name, if necessary
wbButtonProxy* wbStdDialogButtonSizerProxy::CreateButton(const wxString& idName, wxWindowID id, bool createButton)
{
    wbButtonProxy* button = FindButton(idName);
    if (!button)
    {
        button = new wbButtonProxy;
        button->CreateBasic(GetParent());
        
        button->SetPropertyString(wxT("Id name"), idName, false);
        button->SetPropertyLong(wxT("Id value"), id, false);

        AddChild(button);

        wxString label;
        if (id == wxID_CONTEXT_HELP)
            label = wxT("?");
        else
            label = wxGetStockLabel(id, true);

        button->SetPropertyString(wxT("Label"), label, false);
    }

    if (GetDocument() && !button->GetDocument())
    {
        wbDialogDocument* newDoc = GetDocument()->CreateChildDocument(button);
        
        // Indicate that the document can't be deleted/edited separately, apart
        // from certain properties.
        newDoc->SetLocked(true);
        newDoc->Attach(GetDocument(), NULL, GetDocument()->GetProject());

        // TODO: modify wbButtonProxy to not add to sizer on creation
        // TODO: make sure it doesn't regenerate id
        button->Initialize();
    }
        
    
    if (createButton)
    {
        button->CreateElement(true); // inEditor - what should it be?
        
        wxStdDialogButtonSizer* sizer = wxDynamicCast(m_sizer, wxStdDialogButtonSizer);
        if (sizer)
        {
            sizer->AddButton((wxButton*) button->GetWindow());
        }
    }
    
    return button;
}

/// Generate C++ code for this element.
wxString wbStdDialogButtonSizerProxy::GenerateCPPCode(int codeStyle)
{
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    wxString identifier = GetIdentifierOrMember();
    wxString parentVariable = FindSuitableAncestorWindowVariable();

    wxString str;

    str << wxT("\t");

    if (memberVariableName != identifier)
        str << wxT("wxStdDialogButtonSizer* ");

    str << identifier << wxT(" = new wxStdDialogButtonSizer;\n\n");

#if 0

    // Add buttons and call Realize()
    bool createOK = GetPropertyBool(wxT("wxID_OK"));
    bool createCancel = GetPropertyBool(wxT("wxID_CANCEL"));
    bool createYes = GetPropertyBool(wxT("wxID_YES"));
    bool createNo = GetPropertyBool(wxT("wxID_NO"));
    bool createApply = GetPropertyBool(wxT("wxID_APPLY"));
    bool createHelp = GetPropertyBool(wxT("wxID_HELP"));
    bool createContextHelp = GetPropertyBool(wxT("wxID_CONTEXT_HELP"));
    bool createSave = GetPropertyBool(wxT("wxID_SAVE"));

    if (createOK)
        str << wxT("\t") << identifier << wxT("->AddButton(new wxButton(") << parentVariable << wxT(", wxID_OK));\n");
    if (createCancel)
        str << wxT("\t") << identifier << wxT("->AddButton(new wxButton(") << parentVariable << wxT(", wxID_CANCEL));\n");
    if (createYes)
        str << wxT("\t") << identifier << wxT("->AddButton(new wxButton(") << parentVariable << wxT(", wxID_YES));\n");
    if (createNo)
        str << wxT("\t") << identifier << wxT("->AddButton(new wxButton(") << parentVariable << wxT(", wxID_NO));\n");
    if (createApply)
        str << wxT("\t") << identifier << wxT("->AddButton(new wxButton(") << parentVariable << wxT(", wxID_APPLY));\n");
    if (createSave)
        str << wxT("\t") << identifier << wxT("->AddButton(new wxButton(") << parentVariable << wxT(", wxID_SAVE));\n");
    if (createHelp)
        str << wxT("\t") << identifier << wxT("->AddButton(new wxButton(") << parentVariable << wxT(", wxID_HELP));\n");
    if (createContextHelp)
        str << wxT("\t") << identifier << wxT("->AddButton(new wxButton(") << parentVariable << wxT(", wxID_CONTEXT_HELP));\n");
#endif

    str << GenerateCPPCodeAddToParent();

    // Create child elements if we have any
    wxObjectList::compatibility_iterator node = GetChildren().GetFirst();
    while (node)
    {
        wbWindowProxy *child = wxDynamicCast(node->GetData(), wbWindowProxy);
        if (child)
        {
            str << child->GenerateCPPCodeRecursively(codeStyle);
            wbAddBlankLine(str);
        }
        node = node->GetNext();
    }
    str << wxT("\t") << identifier << wxT("->Realize();\n");

    return str;
}

/// Adds properties.
void wbStdDialogButtonSizerProxy::AddProperties(wbProxy* parent)
{
    GetProperties().AddProperty(
        new wbProperty(
        _("Check to add an OK button."),
        wxVariant((bool) true, wxT("wxID_OK")),
        wxT(""), // editor
        wxT(""), // group name
        wxT("affirmative") // exclusivity group name        
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to add a Cancel button."),
        wxVariant((bool) true, wxT("wxID_CANCEL"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to add a Yes button."),
        wxVariant((bool) false, wxT("wxID_YES")),
        wxT(""), // editor
        wxT(""), // group name
        wxT("affirmative") // exclusivity group name        
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to add a No button."),
        wxVariant((bool) false, wxT("wxID_NO"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to add a Help button."),
        wxVariant((bool) false, wxT("wxID_HELP")),
        wxT(""), // editor
        wxT(""), // group name
        wxT("help") // exclusivity group name        
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to add an Apply button."),
        wxVariant((bool) false, wxT("wxID_APPLY"))));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to add a Save button."),
        wxVariant((bool) false, wxT("wxID_SAVE")),
        wxT(""), // editor
        wxT(""), // group name
        wxT("affirmative") // exclusivity group name        
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("Check to add a context help button."),
        wxVariant((bool) false, wxT("wxID_CONTEXT_HELP")),
        wxT(""), // editor
        wxT(""), // group name
        wxT("help") // exclusivity group name        
        ));

    GetProperties().AddProperty(
        new wbProperty(
        _("The member variable name, such as m_theSizer. Leave blank if you don't need a member variable for this sizer."),
        wxVariant(wxT(""), wxT("Member variable name"))));

    if (GetParent() && GetParent()->IsKindOf(CLASSINFO(wbDialogProxy)))
    {
        // Don't add properties if it's the top-level sizer.
    }
    else
        AddSizerItemProperties(parent);

    AddPlatformProperties();
}

/// Returns the title to be shown in the project tree.
wxString wbStdDialogButtonSizerProxy::GetTreeTitle() const
{
    wxString name = wxT("wxStdDialogButtonSizer");
    wxString memberVariableName = GetPropertyString(wxT("Member variable name"));
    if (!memberVariableName.IsEmpty())
        name << wxT(": ") << memberVariableName;
    return name;
}

/// Allows children to be aligned in the given
/// direction
bool wbStdDialogButtonSizerProxy::AllowChildOrientation(int orient)
{
    return (orient == wxHORIZONTAL);
}

/// Called when the user has changed a property.
wbApplyValue wbStdDialogButtonSizerProxy::ApplyProperty(wbProperty* prop, const wxVariant& oldValue, bool recreate)
{
    if (wbSizerProxy::ApplyProperty(prop, oldValue, recreate) == wbOK)
        return wbOK;

    wxString name(prop->GetName());
    if (name == wxT("wxID_OK") ||
        name == wxT("wxID_CANCEL") ||
        name == wxT("wxID_YES") ||
        name == wxT("wxID_NO") ||
        name == wxT("wxID_APPLY") ||
        name == wxT("wxID_HELP") ||
        name == wxT("wxID_CONTEXT_HELP") ||
        name == wxT("wxID_SAVE"))
    {
        if (recreate)
            RecreateElementHierarchy();
        return wbOK;
    }
    return wbUNKNOWN;
}

/// Make an English description of the control or sizer.
wxString wbStdDialogButtonSizerProxy::GetEnglishDescriptionElement()
{
    // wxString strOrient = GetPropertyString(wxT("Orientation"));

    wxString str;

    str << wxT("This is a wxStdDialogButtonSizerProxy.");

    wbConvertTextToHTML(str);
    return str;
}

#endif
