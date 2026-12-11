/////////////////////////////////////////////////////////////////////////////
// Name:        richtextutils/richtextmultipurposefield.cpp
// Purpose:     General field property for date, time, variable number etc.
// Author:      Julian Smart
// Modified by:
// Created:     2014-04-25
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#include "wx/arrimpl.cpp"
#include "wx/tokenzr.h"
#include "wx/hashmap.h"
#include "wx/module.h"
#include "wx/datstrm.h"
#include "language/encodings.h"

#ifdef wxHAVE_RICHTEXT2

#include "richtextutils/richtextmultipurposefield.h"
#include "richtextutils/richtextmultipurposefielddialog.h"
#include "richtextutils/richtexthtml_adv.h"
//#include "richtextutils/bitmaps/defaultinputimage.xpm"
#include "fileutils/fileutils.h"
#include "wx/richtext/richtextstyles.h"
#include "wx/richtext/richtextsizepage.h"
#include "wx/sstream.h"
#include "imageutils/imageblock.h"
#include "imageutils/imageutils.h"
#include "datautils/datautils.h"
#include "variantutils/variantutils.h"
#include "uiutils/progressnotifier.h"

#ifndef WX_PRECOMP
#endif

#include "wx/filename.h"
#include "wx/wfstream.h"
#include "wx/txtstrm.h"

#if wxUSE_FILESYSTEM
#include "wx/filesys.h"
#include "wx/fs_mem.h"
#endif

#if wxUSE_RICHTEXT_INPUT_TAGS
#include "richtextutils/richtexthtml_input.h"
#endif

IMPLEMENT_CLASS(wxRichTextMultiPurposeFieldTemplate, wxRichTextSpecialObjectTemplate)

void wxRichTextMultiPurposeFieldTemplate::Copy(const wxRichTextMultiPurposeFieldTemplate& obj)
{
    wxRichTextSpecialObjectTemplate::Copy(obj);
}

void wxRichTextMultiPurposeFieldTemplate::Init()
{
#if 0
    SetName(wxT("multipurposefield"));
    SetDisplayName(wxTRANSLATE("Field"));

#if wxUSE_RICHTEXT_FIELDS
    AddFieldType(GetName(), wxT("multipurposefield"), wxNullBitmap);
#endif
#endif
}

// Helper for inserting image and setting the URL, which may be all
// that some new object insertions require.
bool wxRichTextMultiPurposeFieldTemplate::InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& range, wxRichTextSpecialObject& obj,
                                                  const wxRichTextAttr& attr)
{
    return wxRichTextSpecialObjectTemplate::InsertImage(ctrl, range, obj, attr);
}

// Helper for creating a field/special object
wxRichTextObject* wxRichTextMultiPurposeFieldTemplate::CreateField(wxRichTextSpecialObject& obj, const wxRichTextAttr& attr)
{
    wxASSERT(obj.IsValid());

    if (!obj.IsValid())
        return NULL;

    wxRichTextField* field = new wxRichTextField(GetName());
    field->GetAttributes() = attr;
    obj.TransferTo(field->GetProperties());

    // We mustn't lose the FieldType property, which links the field with
    // the field type definition.
    wxASSERT(field->GetProperties().HasProperty(wxT("FieldType")));

    return field;
}

// Gets the defaults for a tag object as a static function.
wxRichTextAttr wxRichTextMultiPurposeFieldTemplate::GetStandardFieldAttributes()
{
    wxRichTextAttr attr = GetStandardAttributes();
    attr.SetBackgroundColour(wxColour(198, 198, 255));
    
    return attr;
}

// Gets the defaults for the field.
wxRichTextAttr wxRichTextMultiPurposeFieldTemplate::GetDefaultAttributes() const
{
    wxRichTextAttr attr(GetStandardFieldAttributes());
    attr.SetBackgroundColour(GetDefaultColour());
    return attr;
}

// Gets the default background colour for the field.
wxColour wxRichTextMultiPurposeFieldTemplate::GetDefaultColour() const
{
    return wxColour(198, 198, 255); // light blue
}

// Show an editor and apply any changes to the given object, possibly including deletion
bool wxRichTextMultiPurposeFieldTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxRichTextSpecialObject& obj, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    if (!obj.IsValid())
        return false;

    wxRichTextProperties properties = richTextObj->GetProperties();

    wxString fieldType = GetName(); // properties.GetPropertyString(wxT("MultiPurposeFieldType"));
    if (fieldType.IsEmpty())
        return false;

    wxRichTextProperties originalProperties = properties;

    BeforeFieldEdited(properties);

    int ret = 0;

    static bool s_lastShowAll = false;

    wxRichTextMultiPurposeFieldDialog dialog;
    dialog.SetTemplate(this);
    dialog.SetSelectedFieldType(fieldType);
    dialog.SetShowSelectedFieldTypeOnly(true);
    dialog.SetShowShowAllProperties(CanShowShowAllProperties());
    dialog.SetShowAllProperties(s_lastShowAll);
    dialog.SetObjectProperties(properties);
    dialog.Create(wxGetTopLevelParent(ctrl), wxID_ANY);
    ret = dialog.ShowModal();

    if (CanShowShowAllProperties())
        s_lastShowAll = dialog.GetShowAllProperties();

    if (ret == wxID_OK)
    {
        wxRichTextProperties newProperties = richTextObj->GetProperties();
        newProperties.MergeProperties(dialog.GetObjectProperties());
        if (!(newProperties == originalProperties))
        {
            wxRichTextObject* newObj = richTextObj->Clone();

            AfterFieldEdited(newProperties);

            newObj->GetProperties() = newProperties;

            wxRichTextAction* action = new wxRichTextAction(NULL, _("Change Object Properties"), wxRICHTEXT_CHANGE_OBJECT, & ctrl->GetBuffer(), richTextObj->GetParentContainer(), ctrl);
            action->SetOldAndNewObjects(richTextObj, newObj);
            action->SetPosition(richTextObj->GetRange().GetStart());
            action->SetRange(richTextObj->GetRange());
            ctrl->GetBuffer().SubmitAction(action);
        }
    }

    return true;
}

// Returns @true if an editor can be shown for this type and object.
bool wxRichTextMultiPurposeFieldTemplate::CanEditProperties(wxRichTextObject* obj) const
{
    return true;
}

// Determine the parsing behaviour dymamically, based on e.g. current format
int wxRichTextMultiPurposeFieldTemplate::GetParseBehaviour(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int WXUNUSED(flags)) const
{
    // Ignore the image object since it's just a placeholder.
    int parseBehaviour = Parse_NoBracketedContent|Parse_IgnoreObject;

    parseBehaviour |= Parse_PhaseTwoOnly;

    return parseBehaviour;
}

// Generate HTML at the start of the object
wxString wxRichTextMultiPurposeFieldTemplate::GenerateHTMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextHTMLAdvHandler* htmlHandler) const
{
    wxString html;
    return html;
}

// Generate HTML at the end of the object
wxString wxRichTextMultiPurposeFieldTemplate::GenerateHTMLEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Generate SSML at the start of the object
// Generate SSML at the start of the object
wxString wxRichTextMultiPurposeFieldTemplate::GenerateSSMLStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer, wxRichTextSSMLHandler* ssmlHandler) const
{
    // Default behaviour for fields
    wxString value = richObj->GetProperties().GetPropertyString(wxT("Field-Value"));
    DataUtilities::ConvertTextToHTML(value);
    return value;
}

// Generate text at the start of the object
wxString wxRichTextMultiPurposeFieldTemplate::GenerateTextStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags) const
{
    return richObj->GetProperties().GetPropertyString(wxT("Field-Value"));
}

wxString wxRichTextMultiPurposeFieldTemplate::GenerateODTStart(wxRichTextSpecialObject& obj, wxRichTextObject* richObj, int flags, wxRichTextBuffer* buffer) const
{
    wxString text;
    return text;
}

// Generate ODT at the end of the object
wxString wxRichTextMultiPurposeFieldTemplate::GenerateODTEnd(wxRichTextSpecialObject& obj, wxRichTextObject* WXUNUSED(richObj), int flags) const
{
    return wxEmptyString;
}

// Get bookmarks defined by this object, if any
bool wxRichTextMultiPurposeFieldTemplate::GetBookmarks(wxRichTextSpecialObject& obj, wxArrayString& bookmarks) const
{
    wxString bookmark = obj.GetProperties().FindPropertyValueString(wxT("Bookmark"));
    if (!bookmark.IsEmpty())
    {
        bookmarks.Add(bookmark);
        return true;
    }
    else
        return false;
}

wxString wxRichTextMultiPurposeFieldTemplate::GetPropertiesMenuLabel(wxRichTextObject* obj) const
{
    wxString tagName = GetDisplayName();
    if (!tagName.IsEmpty())
    {
        return wxString(wxT("&")) + tagName.Mid(0, 1).Upper() + tagName.Mid(1);
    }
    else
        return _("&Field");
}

// Gets the field types
bool wxRichTextMultiPurposeFieldTemplate::GetFieldTypes(wxArrayString& names)
{
    if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates())
    {
        size_t i;
        for (i = 0; i < wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetCount(); i++)
        {
            wxRichTextMultiPurposeFieldTemplate* templ = wxDynamicCast(& wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->GetObjectTemplate(i), wxRichTextMultiPurposeFieldTemplate);
            if (templ)
                names.Add(templ->GetName());
        }
    }

    return true;
}

// Gets the field type information
bool wxRichTextMultiPurposeFieldTemplate::GetFieldTypeInfo(const wxString& fieldType, wxString& displayName, wxString& descr)
{
    return false;
}

// Gets the properties for a given type, including any values already in the field
bool wxRichTextMultiPurposeFieldTemplate::GetFieldProperties(wxRichTextObject* obj, const wxString& name, wbProperties& properties,
        const wxRichTextProperties& existingProperties, int flags)
{
    return false;
}

// Applies the editor properties to the field object
bool wxRichTextMultiPurposeFieldTemplate::ApplyFieldProperties(wxRichTextProperties& objProperties, const wbProperties& properties)
{
    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        wbProperty* prop = properties.GetProperty(i);
        // Add prefix to provide some protection against clashes
        wxString fieldName = wxString(wxT("Field-")) + prop->GetName();
        wxVariant var(prop->GetVariant());
        var.SetName(fieldName);
        objProperties.SetProperty(var);
    }

    return true;
}

// Sets the values in 'properties' from values in the object
bool wxRichTextMultiPurposeFieldTemplate::SetPropertyValues(wxRichTextObject* obj, const wxString& name, const wbProperties& properties)
{
    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        wbProperty* prop = properties.GetProperty(i);
        // Add prefix to provide some protection against clashes
        wxString fieldName = wxString(wxT("Field-")) + prop->GetName();
        if (obj->GetProperties().HasProperty(fieldName))
        {
            wxVariant var(obj->GetProperties().GetProperty(fieldName));
            var.SetName(prop->GetName());
            prop->GetVariant() = var;
        }
    }

    return true;
}

// Updates the labels for the field, to change how it looks in the editor
bool wxRichTextMultiPurposeFieldTemplate::AfterFieldEdited(wxRichTextProperties& properties)
{
    wxString fieldType = GetName();
    if (fieldType.IsEmpty())
        return false;

    UpdateFieldValues(fieldType, properties);

    wxString name = fieldType;
    wxString displayName, descr;
    GetFieldTypeInfo(fieldType, displayName, descr);
    //if (!displayName.IsEmpty())
    //    name = displayName.Lower();
    
    properties.SetProperty(wxT("FieldObjectNameOverride"), fieldType);
#if 0
    wxString value;
    
    if (fieldType == wxT("date"))
    {
        value = properties.GetPropertyString(wxT("Field-Value"));
    }
    else if (fieldType == wxT("page-ref"))
    {
        value = properties.GetPropertyString(wxT("Field-Value"));
    }

    if (!value.IsEmpty())
        properties.SetProperty(wxT("FieldValueLabel"), value);
#endif
    return true;
}

// Updates the value and other dynamic aspects
bool wxRichTextMultiPurposeFieldTemplate::UpdateFieldValues(const wxString& fieldType, wxRichTextProperties& properties)
{
    if (fieldType == wxT("date"))
    {
        wxString actualDate = properties.GetPropertyString(wxT("Field-Date"));
        if (!actualDate.IsEmpty())
        {
            wxString format = properties.GetPropertyString(wxT("Field-Date format"));
            if (!format.IsEmpty())
            {
                int idx = format.Find(wxT("||"));
                if (idx != -1)
                {
                    format = format.Mid(idx+2);
                }

                format.Trim(true);
                format.Trim(false);

                wxDateTime date;
                date.ParseDate(actualDate);
                if (!date.IsValid())
                {
                    properties.SetProperty(wxT("Field-Value"), wxT("invalid Date field"));
                }
                else
                {
                    wxString value = wxRichTextDateFormatter::FormatDate(date, format);
                    properties.SetProperty(wxT("Field-Value"), value);
                }
            }
        }
    }

    return true;
}

// Prompts for and inserts a new field
wxRichTextField* wxRichTextMultiPurposeFieldTemplate::PromptForNewField(wxRichTextCtrl* ctrl, const wxString& caption, const wxString& fieldType)
{
    if (!fieldType.IsEmpty())
    {
        wxRichTextMultiPurposeFieldTemplate* templ = wxDynamicCast(wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(fieldType), wxRichTextMultiPurposeFieldTemplate);
        if (templ)
            return templ->DoPromptForNewField(ctrl, caption);
    }

    int ret = 0;

    wxRichTextMultiPurposeFieldDialog dialog;
    dialog.SetSelectedFieldType(fieldType);
    dialog.SetShowSelectedFieldTypeOnly(!fieldType.IsEmpty());
    dialog.Create(wxGetTopLevelParent(ctrl), wxID_ANY, caption);
    ret = dialog.ShowModal();

    if (ret == wxID_OK)
    {
        wxRichTextProperties properties = dialog.GetObjectProperties();
        properties.SetProperty(wxT("object-name"), dialog.GetSelectedFieldType());
        if (dialog.GetTemplate())
        {
            dialog.GetTemplate()->AfterFieldEdited(properties);

            wxRichTextField* field = ctrl->WriteField(dialog.GetTemplate()->GetName(), properties);

            // We mustn't lose the FieldType property, which links the field with
            // the field type definition.
            wxASSERT(field->GetProperties().HasProperty(wxT("FieldType")));

            return field;
        }
    }
    return NULL;
}

// Prompts for and inserts a new field, virtual function for a specific field type that can be overridden.
wxRichTextField* wxRichTextMultiPurposeFieldTemplate::DoPromptForNewField(wxRichTextCtrl* ctrl, const wxString& caption)
{
    wxRichTextProperties properties;

    // Possibly collect some properties from an initial prompt before the main field dialog.
    if (!ShowInitialNewFieldPrompt(ctrl, caption, properties))
        return NULL;
    
    BeforeFieldEdited(properties);

    wxRichTextMultiPurposeFieldDialog dialog;
    dialog.SetTemplate(this);
    dialog.SetObjectProperties(properties);
    dialog.SetShowShowAllProperties(CanShowShowAllProperties());
    dialog.SetShowAllProperties(!CanShowShowAllProperties());
    dialog.SetSelectedFieldType(GetName());
    dialog.SetShowSelectedFieldTypeOnly(true);
    dialog.Create(wxGetTopLevelParent(ctrl), wxID_ANY, caption);
    if (dialog.ShowModal() == wxID_OK)
    {
        properties = dialog.GetObjectProperties();
        properties.SetProperty(wxT("object-name"), dialog.GetSelectedFieldType());
        AfterFieldEdited(properties);

        wxRichTextField* field = ctrl->WriteField(GetName(), properties);

        // We mustn't lose the FieldType property, which links the field with
        // the field type definition.
        wxASSERT(field->GetProperties().HasProperty(wxT("FieldType")));

        return field;
    }
    return NULL;
}

// Edits a value using a custom editor, return false if there is no appropriate custom editor
bool wxRichTextMultiPurposeFieldTemplate::EditPropertyDetails(wxWindow* parentWindow, wbProperties& properties, wbProperty* prop, const wxVariant& oldValue, wxVariant& newValue)
{
    return false;
}

#endif
  // wxHAVE_RICHTEXT2
