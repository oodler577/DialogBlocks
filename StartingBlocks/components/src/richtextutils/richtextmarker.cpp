/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextmarker.cpp
// Purpose:     An invisible marker for implementing highlighting, for example
//              when speaking text.
// Author:      Julian Smart
// Modified by:
// Created:     2015-09-11
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtexthtml_properties.h"

#if wxUSE_RICHTEXT_ELEMENTS

#include "datautils/datautils.h"
#include "richtextutils/richtextmarker.h"

void wxRichTextMarkerInfo::Init()
{
}

void wxRichTextMarkerInfo::Copy(const wxRichTextMarkerInfo& info)
{
    m_markerType = info.m_markerType;
    m_markerName = info.m_markerName;
    m_attr = info.m_attr;
}

void wxRichTextMarkerInfo::TransferFrom(const wxRichTextProperties& properties)
{
    m_markerName = properties.GetPropertyString(wxT("MarkerName"));
    m_markerType = properties.GetPropertyString(wxT("MarkerType"));
    // TODO m_attr
}

void wxRichTextMarkerInfo::TransferTo(wxRichTextProperties& properties)
{
    properties.SetProperty(wxT("MarkerName"), m_markerName);
    properties.SetProperty(wxT("MarkerType"), m_markerType);
    // TODO m_attr
}

bool wxRichTextMarkerInfo::operator==(const wxRichTextMarkerInfo& info) const
{
    return (m_markerName == info.m_markerName &&
            m_markerType == info.m_markerType &&
            m_attr == info.m_attr);
}

IMPLEMENT_CLASS(wxRichTextMarkerTemplate, wxRichTextHTMLElementTemplate)

void wxRichTextMarkerTemplate::Copy(const wxRichTextMarkerTemplate& obj)
{
    wxRichTextHTMLElementTemplate::Copy(obj);
}

void wxRichTextMarkerTemplate::Init()
{
    AddProperty(wxT("MarkerName"), wxEmptyString, wxEmptyString);
    AddProperty(wxT("MarkerType"), wxEmptyString, wxEmptyString);
    AddProperty(wxT("MarkerAttr"), wxEmptyString, wxEmptyString);

    SetName(wxT("marker"));
    SetDisplayName(wxTRANSLATE("Marker"));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), wxT("marker"), wxNullBitmap);
#endif
}

bool wxRichTextMarkerTemplate::InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& range, wxRichTextSpecialObject& obj,
                                                  const wxRichTextAttr& attr)
{
    return wxRichTextHTMLElementTemplate::InsertImage(ctrl, range, obj, attr);
}

void wxRichTextMarkerTemplate::UpdateFieldLabels(wxRichTextSpecialObject& obj)
{
}

// Gets the defaults for a tag object as a static function.
wxRichTextAttr wxRichTextMarkerTemplate::GetStandardMarkerAttributes()
{
    wxRichTextAttr attr = GetStandardAttributes();
    attr.SetBackgroundColour(wxColour(253, 251, 204));
    return attr;
}

// Gets the default background colour for the field.
wxColour wxRichTextMarkerTemplate::GetDefaultColour() const
{
    return wxColour(253, 251, 204);
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextMarkerTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    return false;
}

// Returns @true if an editor can be shown for this type and object.
bool wxRichTextMarkerTemplate::CanEditProperties(wxRichTextObject* obj) const
{
    return false;
}

// Returns @true if a tooltip can be shown for this object.
bool wxRichTextMarkerTemplate::CanShowTooltip(wxRichTextObject* obj) const
{
    return false;
}

// Returns @true if we want to mark content between opening and closing tags.
bool wxRichTextMarkerTemplate::CanHighlightContent(wxRichTextObject* WXUNUSED(obj)) const
{
    // NB: obj may be NULL if querying general capabilities
    return true;
}

// Returns the extra attributes to add to content between opening and closing tags.
wxRichTextAttr wxRichTextMarkerTemplate::GetContentHighlightAttributes(wxRichTextObject* obj) const
{
    if (obj)
    {
        wxRichTextCompositeObject* c = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
        if (c)
        {
            wxRichTextObjectList::compatibility_iterator n = c->GetChildren().Find(obj);
            if (n)
                n = n->GetPrevious();
            while (n)
            {
                wxRichTextObject* previous = n->GetData();
                if (previous->GetProperties().HasProperty(wxT("object-name")) &&
                    previous->GetProperties().GetPropertyString(wxT("object-name")) == wxT("marker") &&
                    previous->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))
                {
                    return previous->GetAttributes();
                }
                n = n->GetPrevious();
            }
        }
    }
    return wxRichTextAttr();
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextMarkerTemplate::GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int WXUNUSED(flags)) const
{
    // Ignore the image object since it's just a placeholder.
    int parseBehaviour = Parse_NoBracketedContent|Parse_IgnoreObject;

    // If there's only one object, don't emit the empty paragraph.
    parseBehaviour |= Parse_NoParagraph|Parse_PhaseTwoOnly;

    return parseBehaviour;
}

#endif
    // wxUSE_RICHTEXT_ELEMENTS
#endif
    // wxHAVE_RICHTEXT2
