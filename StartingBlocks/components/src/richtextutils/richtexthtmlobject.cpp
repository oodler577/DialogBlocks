/////////////////////////////////////////////////////////////////////////////
// Name:        richtexthtmlobject.cpp
// Purpose:     HTML object implementation for wxRTC.
// Author:      Julian Smart
// Modified by:
// Created:     2012-09-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/arrimpl.cpp"
#include "wx/richtext/richtextstyles.h"

#include "richtextutils/richtexthtmlobject.h"
#include "richtextutils/richtexthtmlpropertiesdialog.h"
#include "richtextutils/richtextutils.h"

#include "datautils/datautils.h"

#include "richtextutils/bitmaps/htmlobject16x16.xpm"

IMPLEMENT_CLASS(wxRichTextHTMLObjectTemplate, wxRichTextSpecialObjectTemplate)

bool wxRichTextHTMLObjectTemplate::sm_enableHTMLObjects = false;
wxString wxRichTextHTMLObjectTemplate::sm_currentConfigurationName;

void wxRichTextHTMLObjectTemplate::Copy(const wxRichTextHTMLObjectTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextHTMLObjectTemplate::Init()
{
    SetBitmap(wxBitmap(htmlobject16x16_xpm));

    // Leave descriptions untranslated for now since they don't actually get used yet.
    AddProperty(wxT("Code"), wxT(""), wxT("The HTML source code."));
    AddProperty(wxT("Configurations"), wxT(""), wxT("Optional comma-separated configuration names."));
    AddProperty(wxT("ForceParagraphTag"), wxT("no"), wxT("Whether to force a paragraph tag even if alone in a separate paragraph."));
    AddProperty(wxT("Version"), wxT("0"), wxT("The object version."));
    SetName(wxT("html-object"));
    SetDisplayName(wxTRANSLATE("HTML object"));
    SetDescription(_("An HTML source code object."));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), _("html"), GetBitmap());
#endif
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextHTMLObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!obj.IsValid())
        return false;
    wxRichTextHTMLInfo imageInfo(obj);

    wxRichTextHTMLPropertiesDialog dialog;
    if (ctrl)
        dialog.SetReadOnly(!ctrl->IsEditable());
    dialog.Create(wxGetTopLevelParent(ctrl));
    dialog.SetInfo(imageInfo);

    if (dialog.ShowModal() == wxID_OK)
    {
        wxRichTextSpecialObject obj2(obj);
        dialog.GetInfo().CopyTo(obj2);

        {
#ifdef wxHAVE_RICHTEXT2
            wxRichTextProperties properties;
            obj2.TransferTo(properties);
            ctrl->SetProperties(sel, properties, wxRICHTEXT_SETPROPERTIES_CHARACTERS_ONLY|wxRICHTEXT_SETPROPERTIES_WITH_UNDO);
#else
            wxString url2 = obj2.CreateURL();
            if (url2.IsEmpty())
                return false;
            
            // Assume that the range is correct
            wxRichTextAttr attr;
            attr.SetURL(url2);
            
            ctrl->SetStyleEx(sel, attr);
#endif
            return true;
        }
    }
    else
        return false;

    return true;
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextHTMLObjectTemplate::GetParseBehaviour(wxRichTextSpecialObject& WXUNUSED(obj), wxRichTextObject* WXUNUSED(richObj), int WXUNUSED(flags)) const
{
    // For an image, there is no bracketed text following the object.
    return Parse_NoBracketedContent|Parse_IgnoreObject;
}

// Generate HTML at the start of the object
wxString wxRichTextHTMLObjectTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer* WXUNUSED(buffer), wxRichTextHTMLAdvHandler* WXUNUSED(htmlHandler)) const
{
    wxString str;
    if (!GetHTMLObjectsEnabled())
        return str;

    wxRichTextHTMLInfo info(obj);

    if (info.AppliesToCurrentConfiguration())
        return info.GetCode();
    else
        return wxEmptyString;
}

/// Generate HTML at the end of the object
wxString wxRichTextHTMLObjectTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate SSML at the start of the object
wxString wxRichTextHTMLObjectTemplate::GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const
{
    wxString str;
    if (!GetHTMLObjectsEnabled())
        return str;

    wxRichTextHTMLInfo info(obj);

    if (info.AppliesToCurrentConfiguration())
        return info.GetCode();
    else
        return wxEmptyString;
}


/// Generate ODT at the start of the object
wxString wxRichTextHTMLObjectTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags, wxRichTextBuffer*, wxRichTextODTHandler* WXUNUSED(odtHandler)) const
{
    return wxEmptyString;
}

/// Generate ODT at the end of the object
wxString wxRichTextHTMLObjectTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

IMPLEMENT_CLASS(wxRichTextHTMLInfo, wxObject)

wxRichTextHTMLInfo::wxRichTextHTMLInfo(const wxRichTextSpecialObject& obj)
{
    m_version = wxAtoi(obj.GetProperty(wxT("Version")));
    wxString rawCode = obj.GetProperty(wxT("Code"));
    if (!rawCode.IsEmpty() && rawCode[0] == wxT('<'))
        m_code = rawCode;
    else
    {
        // Should be using 4 hex digits per character now
        if (m_version > 0)
            m_code = wxRichTextHexToString4(rawCode);
        else
            m_code = wxRichTextHexToString(rawCode);
    }
    m_configurations = obj.GetProperty(wxT("Configurations"));
    m_forceParagraphTag = obj.GetProperty(wxT("ForceParagraphTag")) == wxT("yes");
}

void wxRichTextHTMLInfo::CopyTo(wxRichTextSpecialObject& obj) const
{
    // If we're copying from original code, always bump the version to the current
    // one, and use the best hex encoding option - 4 digits per character.
    obj.SetProperty(wxT("Version"), wxString::Format(wxT("%d"), wxRICHTEXT_HTMLOBJECT_VERSION));
    obj.SetProperty(wxT("Code"), wxRichTextStringToHex4(m_code));
    obj.SetProperty(wxT("Configurations"), m_configurations);
    obj.SetProperty(wxT("ForceParagraphTag"), m_forceParagraphTag ? wxT("yes") : wxT("no"));
}

void wxRichTextHTMLInfo::Copy(const wxRichTextHTMLInfo& info)
{
    m_code = info.m_code;
    m_configurations = info.m_configurations;
    m_forceParagraphTag = info.m_forceParagraphTag;
    m_version = info.m_version;
}

void wxRichTextHTMLInfo::Init()
{
    m_forceParagraphTag = false;
    m_version = 0;
}

bool wxRichTextHTMLInfo::AppliesToCurrentConfiguration() const
{
    wxArrayString configs = DataUtilities::StringToArray(GetConfigurations(), wxT(","));
    if (configs.GetCount() == 0 || wxRichTextHTMLObjectTemplate::GetCurrentConfigurationName().IsEmpty() || configs.Index(wxRichTextHTMLObjectTemplate::GetCurrentConfigurationName()) != wxNOT_FOUND)
        return true;
    else
        return false;
}
