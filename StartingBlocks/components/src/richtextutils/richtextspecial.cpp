/////////////////////////////////////////////////////////////////////////////
// Name:        richtextspecial.cpp
// Purpose:     Special object implementation for wxRTC
// Author:      Julian Smart
// Modified by:
// Created:     2010-08-22
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/sstream.h"
#include "wx/arrimpl.cpp"
#include "wx/richtext/richtextstyles.h"
#include "wx/richtext/richtextxml.h"

#include "core/wxcompat.h"

#include "richtextutils/richtextutils.h"
#include "richtextutils/richtextspecial.h"
#ifdef wxHAVE_RICHTEXT2
#include "richtextutils/richtexthtml_properties.h"
#if wxUSE_RICHTEXT_INPUT_TAGS
#include "richtextutils/richtexthtml_input.h"
#endif
#endif
#include "fileutils/fileutils.h"
#include "richtextutils/richtextsymbolhighlight.h"

//WX_DEFINE_OBJARRAY(wxRichTextSpecialObjectTemplateArray)

IMPLEMENT_CLASS(wxRichTextSpecialObjectTemplate, wxObject)

bool wxRichTextSpecialObjectTemplate::m_enableTooltips = true;

void wxRichTextSpecialObjectTemplate::Copy(const wxRichTextSpecialObjectTemplate& obj)
{
    m_name = obj.m_name;
    m_displayName = obj.m_displayName;
    m_description = obj.m_description;
    m_properties = obj.m_properties;
    m_globalProperties = obj.m_globalProperties;
    m_bitmap = obj.m_bitmap;
    m_flags = obj.m_flags;
#if wxUSE_RICHTEXT_FIELDS
    m_fieldType = obj.m_fieldType;
#endif
    m_contentAttr = obj.m_contentAttr;
}

void wxRichTextSpecialObjectTemplate::Init()
{
    m_flags = 0;
    m_contentAttr.SetBackgroundColour(wxColour(wxT("#D9DAFF")));

#if wxUSE_RICHTEXT_FIELDS
    m_fieldType = NULL;
#endif
}

#if wxUSE_RICHTEXT_FIELDS
void wxRichTextSpecialObjectTemplate::AddFieldType(wxRichTextFieldTypeSpecialObject* fieldType)
{
    SetFieldType(fieldType);
    wxRichTextBuffer::AddFieldType(fieldType);
    fieldType->SetFieldAttributes(GetDefaultAttributes());
}

void wxRichTextSpecialObjectTemplate::AddFieldType(const wxString& objName, const wxString& fieldName, const wxBitmap& bitmap)
{
    wxRichTextFieldTypeSpecialObject* fieldType = new wxRichTextFieldTypeSpecialObject(objName, fieldName);
    fieldType->SetBitmap(bitmap);

    SetFieldType(fieldType);
    wxRichTextBuffer::AddFieldType(fieldType);
    fieldType->SetFieldAttributes(GetDefaultAttributes());
}

// Gets the defaults.
wxRichTextAttr wxRichTextSpecialObjectTemplate::GetDefaultAttributes() const
{
    wxRichTextAttr attr = wxRichTextSpecialObjectTemplate::GetStandardAttributes();
    attr.SetBackgroundColour(GetDefaultColour());
    return attr;    
}

// Gets the defaults for content referenced by the tag
wxRichTextAttr wxRichTextSpecialObjectTemplate::GetDefaultContentAttributes() const
{
    wxRichTextAttr attr;
    attr.SetBackgroundColour(wxColour(wxT("#D9DAFF")));
    return attr;
}

// Gets the defaults as a static function.
wxRichTextAttr wxRichTextSpecialObjectTemplate::GetStandardAttributes()
{
    wxRichTextAttr attr;
#ifdef __WXMAC__
    attr.SetFontPointSize(10);
#else
    attr.SetFontPointSize(8);
#endif
    attr.SetFontFamily(wxFONTFAMILY_SWISS);
    attr.SetFontStyle(wxFONTSTYLE_NORMAL);
    attr.SetFontWeight(wxFONTWEIGHT_NORMAL);
    attr.SetTextColour(*wxBLACK);
    attr.SetBackgroundColour(wxColour(220,220,255));
    
    // Give a valid border in order to give UI something to go on
    attr.GetTextBoxAttr().GetBorder().GetLeft().SetColour(wxColour(120,120,120));
    attr.GetTextBoxAttr().GetBorder().GetLeft().SetWidth(1, wxTEXT_ATTR_UNITS_PIXELS);
    attr.GetTextBoxAttr().GetBorder().GetLeft().SetStyle(wxTEXT_BOX_ATTR_BORDER_SOLID);
    attr.GetTextBoxAttr().GetBorder().GetTop() = attr.GetTextBoxAttr().GetBorder().GetLeft();
    attr.GetTextBoxAttr().GetBorder().GetRight() = attr.GetTextBoxAttr().GetBorder().GetLeft();
    attr.GetTextBoxAttr().GetBorder().GetBottom() = attr.GetTextBoxAttr().GetBorder().GetLeft();

    // Add padding for the highlight preview to work properly
    attr.GetTextBoxAttr().GetPadding().GetLeft().SetValue(2, wxTEXT_ATTR_UNITS_PIXELS);
    attr.GetTextBoxAttr().GetPadding().GetTop() = attr.GetTextBoxAttr().GetPadding().GetLeft();
    attr.GetTextBoxAttr().GetPadding().GetRight() = attr.GetTextBoxAttr().GetPadding().GetLeft();
    attr.GetTextBoxAttr().GetPadding().GetBottom() = attr.GetTextBoxAttr().GetPadding().GetLeft();

    return attr;    
}

// Gets the default background colour for the field.
wxColour wxRichTextSpecialObjectTemplate::GetDefaultColour() const
{
    return wxColour(225,252,255); // Cyan
}

#endif

wbProperty* wxRichTextSpecialObjectTemplate::AddProperty(const wxString& name, const wxString& value, const wxString& descr)
{
    wbProperty* prop = new wbProperty(descr, wxVariant(value, name));
    GetProperties().AddProperty(prop);
    return prop;
}

wbProperty* wxRichTextSpecialObjectTemplate::AddGlobalProperty(const wxString& name, const wxString& value)
{
    wbProperty* prop = new wbProperty(wxEmptyString, wxVariant(value, name));
    GetGlobalProperties().AddProperty(prop);
    return prop;
}

// Helper for inserting image and setting the URL, which may be all
// that some new object insertions require.
bool wxRichTextSpecialObjectTemplate::InsertImage(wxRichTextCtrl* ctrl, const wxRichTextRange& range, wxRichTextSpecialObject& obj,
                                                  const wxRichTextAttr& attr)
{
    wxASSERT(obj.IsValid());

    if (!obj.IsValid())
        return false;

    wxASSERT(range != wxRichTextRange(-1, -1));
    if (range == wxRichTextRange(-1, -1))
        return false;

#ifdef wxHAVE_RICHTEXT2

    wxRichTextProperties properties;
    obj.TransferTo(properties);

    // NO: it's a property again.
#if 0
    wxString id;
    if (properties.HasProperty(wxT("Id")))
    {
        id = properties.GetPropertyString(wxT("Id"));
        properties.Remove(wxT("Id"));
    }
#endif

    ctrl->SelectNone();
    ctrl->SetInsertionPoint(range.GetStart());

#if wxUSE_RICHTEXT_FIELDS
    wxRichTextField* field = ctrl->WriteField(GetName(), properties, attr);
    wxUnusedVar(field);
    //field->SetId(id);

    // We mustn't lose the FieldType property, which links the field with
    // the field type definition.
    wxASSERT(field->GetProperties().HasProperty(wxT("FieldType")));
#else
    wxASSERT(GetBitmap().IsOk());

    if (!GetBitmap().IsOk())
        return false;

    wxImage image = GetBitmap().ConvertToImage();
    ctrl->WriteImage(image);

    wxRichTextRange range2(range.GetStart(), range.GetStart()+1);
    ctrl->SetProperties(range2, properties, wxRICHTEXT_SETPROPERTIES_WITH_UNDO|wxRICHTEXT_SETPROPERTIES_CHARACTERS_ONLY);
#endif

    return true;
#else
    wxString url = obj.CreateURL();

    if (!url.IsEmpty())
    {
        wxRichTextAttr attr;
        attr.SetURL(url);

        ctrl->SelectNone();

        ctrl->SetInsertionPoint(range.GetStart());

        wxImage image = GetBitmap().ConvertToImage();
        ctrl->WriteImage(image);

        wxRichTextRange range2(range.GetStart(), range.GetStart()+1);
        ctrl->SetStyle(range2, attr);
        
        return true;
    }
    else
        return false;
#endif
}

// Helper for appending a special object to a paragraph.
wxRichTextObject* wxRichTextSpecialObjectTemplate::AppendImage(wxRichTextCompositeObject* richTextObject, wxRichTextSpecialObject& obj, const wxRichTextAttr& attr)
{
    UpdateFieldLabels(obj);
    wxRichTextObject* childObj = CreateField(obj, attr);
    if (childObj)
    {
        richTextObject->AppendChild(childObj);
        return childObj;
    }
    else
        return NULL;
}

// Insert the special object
bool wxRichTextSpecialObjectTemplate::InsertSpecialObject(wxRichTextCtrl* ctrl, const wxRichTextRange& sel, wxRichTextSpecialObject& obj)
{
    wxASSERT(obj.IsValid());

    if (!obj.IsValid())
        return false;

#if wxUSE_RICHTEXT_FIELDS
    // Make sure the field label(s) will reflect properties in the object.
    UpdateFieldLabels(obj);
#endif

    return InsertImage(ctrl, sel, obj);
}

// Helper for inserting a special object into a paragraph.
wxRichTextObject* wxRichTextSpecialObjectTemplate::InsertImage(wxRichTextCompositeObject* richTextObject, wxRichTextSpecialObject& obj, wxRichTextObject* inFrontOf, const wxRichTextAttr& attr)
{
    wxRichTextObject* childObj = CreateField(obj, attr);
    if (childObj)
    {
        richTextObject->InsertChild(childObj, inFrontOf);
        return childObj;
    }
    else
        return NULL;
}

// Helper for creating a field/special object
wxRichTextObject* wxRichTextSpecialObjectTemplate::CreateField(wxRichTextSpecialObject& obj, const wxRichTextAttr& attr)
{
    wxASSERT(obj.IsValid());

    if (!obj.IsValid())
        return NULL;

#ifdef wxHAVE_RICHTEXT2
#if wxUSE_RICHTEXT_FIELDS
    wxRichTextField* field = new wxRichTextField(GetName());
    field->GetAttributes() = attr;
    obj.TransferTo(field->GetProperties());

    // We mustn't lose the FieldType property, which links the field with
    // the field type definition.
    wxASSERT(field->GetProperties().HasProperty(wxT("FieldType")));

    return field;
#else
    wxASSERT(GetBitmap().IsOk());

    if (!GetBitmap().IsOk())
        return NULL;

    wxImage image = GetBitmap().ConvertToImage();
    wxRichTextImage* imageObject = new wxRichTextImage(image);
    imageObject->MakeBlock();
    obj.TransferTo(imageObject->GetProperties());
    return imageObject;
#endif

    return NULL;
#else
    wxString url = obj.CreateURL();

    if (!url.IsEmpty())
    {
        wxRichTextAttr attr;
        attr.SetURL(url);

        wxASSERT(GetBitmap().IsOk());

        if (!GetBitmap().IsOk())
            return NULL;

        wxImage image = GetBitmap().ConvertToImage();
        wxRichTextImage* imageObject = new wxRichTextImage(image);
        imageObject->GetAttributes() = attr;

        return imageObject;
    }
    else
        return NULL;
#endif
}

#ifdef wxHAVE_RICHTEXT2
// Replaces the object with a field, inserting it in the buffer.
wxRichTextField* wxRichTextSpecialObjectTemplate::ConvertToField(wxRichTextObject* obj)
{
    wxRichTextField* field = NULL;
    wxRichTextCompositeObject* parent = wxDynamicCast(obj->GetParent(), wxRichTextCompositeObject);
    if (parent)
    {
        wxRichTextSpecialObject specialObj(obj);
        if (specialObj.IsValid())
        {
            UpdateFieldLabels(specialObj);

            field = new wxRichTextField(GetName());
            specialObj.TransferTo(field->GetProperties());

            // We mustn't lose the FieldType property, which links the field with
            // the field type definition.
            wxASSERT(field->GetProperties().HasProperty(wxT("FieldType")));

            wxRichTextObjectList::compatibility_iterator node = parent->GetChildren().Find(obj);
            if (node)
            {
                node->SetData(NULL);
                delete obj;
                node->SetData(field);
                field->SetParent(parent);
            }
            else
            {
                // Can't really get here
                delete field;
                field = NULL;
            }
        }
    }

    return field;
}
#endif

bool wxRichTextSpecialObjectTemplate::ShowEditor(wxRichTextCtrl* ctrl, const wxString& url, const wxRichTextRange& sel, wxRichTextObject* richTextObj)
{
    wxRichTextSpecialObject obj(this);
    if (url.IsEmpty())
    {
        // Nothing
    }
    else if (wxRichTextSpecialObject::IsSpecialObject(url)) // empty or non-special if new object
        obj.Parse(url);
#ifndef wxHAVE_RICHTEXT2
    else if (!url.IsEmpty())
        obj.SetProperty(wxT("URL"), url);
#endif

    if (obj.IsValid())
    {
        if (url.IsEmpty())
            obj.SetNew(true);
        return ShowEditor(ctrl, obj, sel, richTextObj);
    }
    else
        return false;
}

// Fills in tooltip colours if not set
bool wxRichTextSpecialObjectTemplate::InstantiateTooltipColours(wxColour& bgColour, wxColour& fgColour) const
{
    if (bgColour.IsOk() && fgColour.IsOk())
    {
    }
    else if (!bgColour.IsOk() && !fgColour.IsOk())
    {
        bgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
        fgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);
    }
    else if (!bgColour.IsOk() && fgColour.IsOk())
    {
        if (fgColour == wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT))
            bgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW);
        else if (bgColour == *wxBLACK)
            bgColour = *wxWHITE;
        else
            bgColour = *wxBLACK;
    }
    else if (bgColour.IsOk() && !fgColour.IsOk())
    {
        if (bgColour == wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW))
            fgColour = wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOWTEXT);
        else if (bgColour != *wxBLACK)
            fgColour = *wxBLACK;
        else
            fgColour = *wxWHITE;
    }
    return true;
}

// Creates tooltip header
wxString wxRichTextSpecialObjectTemplate::CreateTooltipHTMLHeader(const wxColour& bgColour, const wxColour& fgColour) const
{
    wxColour bgColour2(bgColour), fgColour2(fgColour);
    InstantiateTooltipColours(bgColour2, fgColour2);
    
    wxString html;
    html << wxT("<html><head><meta charset=\"UTF-8\"></head><body");
    
    html << wxT(" bgcolor=\"") << bgColour.GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");
    html << wxT(" text=\"") << fgColour.GetAsString(wxC2S_HTML_SYNTAX) << wxT("\"");

    html << wxT("\">");

    return html;
}

IMPLEMENT_CLASS(wxRichTextSpecialObjectTemplates, wxObject)

wxRichTextSpecialObjectTemplates* wxRichTextSpecialObjectTemplates::sm_templates = NULL;

wxRichTextSpecialObjectTemplates::~wxRichTextSpecialObjectTemplates()
{
    Clear();
    if (sm_templates == this)
        sm_templates = NULL;
}

void wxRichTextSpecialObjectTemplates::Clear()
{
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        delete m_objectTemplates[i];
    }
    m_objectTemplates.Clear();
}

void wxRichTextSpecialObjectTemplates::Copy(const wxRichTextSpecialObjectTemplates& objs)
{
    Clear();
    size_t i;
    for (i = 0; i < objs.GetCount(); i++)
    {
        AddObjectTemplate(objs.m_objectTemplates[i]->Clone());
    }
}

void wxRichTextSpecialObjectTemplates::Init()
{
    if (!sm_templates)
        sm_templates = this;
}

wxRichTextSpecialObjectTemplate* wxRichTextSpecialObjectTemplates::FindObjectTemplate(const wxString& name) const
{
    if (m_templateHashMap.empty())
    {
        size_t i;
        for (i = 0; i < GetCount(); i++)
        {
            if (m_objectTemplates[i]->GetName() == name)
                return m_objectTemplates[i];
        }
    }
    else
    {
        wxRichTextSpecialObjectTemplatesHashMap::const_iterator it = m_templateHashMap.find(name);
        if (it != m_templateHashMap.end())
        {
            int idx = it->second;
            if (idx >= 0 && idx < (int) m_objectTemplates.GetCount())
                return m_objectTemplates[idx];
        }
    }
    return NULL;
}

// Create a hash map to speed up access
void wxRichTextSpecialObjectTemplates::CreateHashMap()
{
    m_templateHashMap.clear();
    size_t i;
    for (i = 0; i < GetCount(); i++)
    {
        m_templateHashMap[m_objectTemplates[i]->GetName()] = (int) i;
    }
}

// Generic object insertion
bool wxRichTextSpecialObjectTemplates::InsertObject(wxRichTextCtrl* richTextCtrl, const wxString& name)
{
    wxRichTextSpecialObjectTemplate* templ = FindObjectTemplate(name);
    if (templ)
    {
        wxString url;
        wxRichTextRange range;
        if (richTextCtrl->HasSelection())
            range = richTextCtrl->GetSelectionRange();
        else
            range = wxRichTextRange(richTextCtrl->GetInsertionPoint(), richTextCtrl->GetInsertionPoint());

        wxRichTextSpecialObject obj(templ);

        wxRichTextAttr attr;
        if (richTextCtrl->GetStyle(range.GetStart(), attr))
        {
            if (attr.HasURL() && attr.GetURL().Find(wxT("object:")) == 0)
            {
                obj.Parse(attr.GetURL());
                if (obj.GetName() == templ->GetName())
                {
                    url = attr.GetURL();
                }
            }
#ifndef wxHAVE_RICHTEXT2
            else if (attr.HasURL())
            {
                obj.SetProperty(wxT("URL"), attr.GetURL());
            }
#endif
        }
        
        return templ->ShowEditor(richTextCtrl, obj, range, NULL);
    }

    return false;
}

wxRichTextObjectTemplatePropertySetter::wxRichTextObjectTemplatePropertySetter(const wxString& objType, const wxString& propName, const wxString& propValue, bool reset)
{
    Create(objType, wxVariant(propValue, propName), reset);
}

wxRichTextObjectTemplatePropertySetter::wxRichTextObjectTemplatePropertySetter(const wxString& objType, const wxString& propName, bool propValue, bool reset)
{
    Create(objType, wxVariant(propValue, propName), reset);
}

bool wxRichTextObjectTemplatePropertySetter::Create(const wxString& objType, const wxVariant& propValue, bool reset)
{
    m_objType = objType;
    m_propName = propValue.GetName();
    m_reset = reset;

    wxRichTextSpecialObjectTemplates* templs = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates();
    wxASSERT(templs != NULL);
    if (templs)
    {
        wxRichTextSpecialObjectTemplate* templ = templs->FindObjectTemplate(objType);
        wxASSERT(templ != NULL);
        if (templ)
        {
            templ->GetGlobalProperties().SetProperty(propValue.GetName(), propValue);
        }
    }
    return true;
}

wxRichTextObjectTemplatePropertySetter::~wxRichTextObjectTemplatePropertySetter()
{
    if (m_reset)
    {
        wxRichTextSpecialObjectTemplates* templs = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates();
        wxASSERT(templs != NULL);
        if (templs)
        {
            wxRichTextSpecialObjectTemplate* templ = templs->FindObjectTemplate(m_objType);
            wxASSERT(templ != NULL);
            if (templ)
            {
                templ->GetGlobalProperties().DeleteProperty(m_propName);
            }
        }
    }
}

IMPLEMENT_CLASS(wxRichTextSpecialObject, wxObject)

WX_DEFINE_OBJARRAY(wxRichTextSpecialObjectArray)

void wxRichTextSpecialObject::Copy(const wxRichTextSpecialObject& obj)
{
    m_template = obj.m_template;
    m_url = obj.m_url;
    m_name = obj.m_name;
    m_displayName = obj.m_displayName;
    m_description = obj.m_description;
    m_properties = obj.m_properties;
    m_isValid = obj.m_isValid;
    m_processingStatus = obj.m_processingStatus;
    m_parseBehaviour = obj.m_parseBehaviour;
    m_isNew = obj.m_isNew;
}

void wxRichTextSpecialObject::Init()
{
    m_template = NULL;
    m_isValid = true;
    m_isNew = true;
    m_processingStatus = Status_Unknown;
    m_parseBehaviour = wxRichTextSpecialObjectTemplate::Parse_None;
}

// Is this object a special object?
bool wxRichTextSpecialObject::IsSpecialObject(wxRichTextObject* obj, const wxString& objectName)
{
    // In wxRTC2, we will need to mark the object as 'special' in some way,
    // e.g. "object-name" property.
    // Accelerate code which calls this function a lot with text objects.
    if (obj->GetClassInfo() == CLASSINFO(wxRichTextPlainText))
        return false;

#ifdef wxHAVE_RICHTEXT2
    if (obj->GetProperties().HasProperty(wxT("object-name")))
    {
        if (!objectName.IsEmpty())
            return (obj->GetProperties().GetPropertyString(wxT("object-name")) == objectName);
        else
            return true;
    }
#endif
    if (obj->GetAttributes().HasURL() && (obj->GetAttributes().GetURL().Find(wxT("object:")) == 0))
    {
        if (!objectName.IsEmpty())
        {
            wxRichTextSpecialObject object(obj);
            return (object.GetName() == objectName);
        }
        else
            return true;
    }
    else
        return false;
}

// Is this object a special object that stores a buffer of content?
bool wxRichTextSpecialObject::IsBufferObject(wxRichTextObject* obj)
{
    if (IsSpecialObject(obj))
    {
        wxRichTextSpecialObjectTemplates* templates = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates();
        if (templates)
        {
            wxString objName;
#ifdef wxHAVE_RICHTEXT2
            objName = obj->GetProperties().GetPropertyString(wxT("object-name"));
#else
            wxRichTextSpecialObject specialObj(obj);
            objName = specialObj.GetName();
#endif
            wxRichTextSpecialObjectTemplate* templ = templates->FindObjectTemplate(objName);
            if (templ)
                return templ->IsBufferObject(obj);
        }
    }
    return false;
}

// Is this URL a special object?
bool wxRichTextSpecialObject::IsSpecialObject(const wxString& url)
{
    return url.Find(wxT("object:")) == 0;
}

// Do these attribute define a special object?
bool wxRichTextSpecialObject::IsSpecialObject(const wxRichTextAttr& attr)
{
    return attr.HasURL() && attr.GetURL().Find(wxT("object:")) == 0;
}

#if !wxCHECK_VERSION(2,9,0)
bool wxRichTextSpecialObject::IsSpecialObject(const wxTextAttrEx& attr)
{
    return attr.HasURL() && attr.GetURL().Find(wxT("object:")) == 0;
}
#endif

// Parse the object's URL and set name, etc.
bool wxRichTextSpecialObject::Parse(const wxString& url)
{
    wxString str = url;
    if (str.IsEmpty())
        str = m_url;

    if (str.IsEmpty())
        return false;

    if (str.Find(wxT("object:")) == 0)
        str = str.Mid(wxString(wxT("object:")).Length());
    else
    {
        m_isValid = false;
        return false;
    }

    // Parse name1='value1';name2='value2'
    int len = str.Length();
    int pos = 0;
    while (pos < len)
    {
        while (str[pos] == wxT(' '))
            pos ++;

        if (pos == len)
            break;

        wxString name, value;
        while (pos < len &&
                (wxIsalnum(str[pos]) || str[pos] == wxT('-') || str[pos] == wxT('_')))
        {
            name += str[pos];
            pos ++;
        }
        
        if (name.IsEmpty())
        {
            m_isValid = false;
            return false;
        }

        while (pos < len && str[pos] == wxT(' '))
            pos ++;
        if (pos < len && str[pos] == wxT('='))
            pos ++;
        while (pos < len && str[pos] == wxT(' '))
            pos ++;
        if (pos < len && str[pos] == wxT('\''))
        {
            pos ++;

            while (pos < len)
            {
                // Test for escaped backslash
                if (pos < (len-1) && str[pos] == wxT('\\') && str[pos+1] == wxT('\\'))
                {
                    value += wxT('\\');
                    pos += 2;
                }
                // Test for escaped single quote
                else if (pos < (len-1) && str[pos] == wxT('\\') && str[pos+1] == wxT('\''))
                {
                    value += wxT('\'');
                    pos += 2;
                }
                else if (str[pos] == wxT('\''))
                {
                    pos ++;
                    break;
                }
                else
                {
                    value += str[pos];
                    pos ++;
                }
            }
        }
        if (pos < len && str[pos] == wxT(';'))
            pos ++;

        if (!name.IsEmpty())
        {
            m_properties.SetProperty(name, value);

            if (name == wxT("type"))
                m_name = value;
        }
    }

    m_isValid = true;
    m_isNew = false;

    return true;
}

bool wxRichTextSpecialObject::Parse(wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    if (obj->GetProperties().HasProperty(wxT("object-name")))
    {
        TransferFrom(obj->GetProperties());
        m_isNew = false;
        return true;
    }
#endif
    return Parse(obj->GetAttributes().GetURL());
}

// Apply display name, description, unset properties
bool wxRichTextSpecialObject::ApplyTemplate(wxRichTextSpecialObjectTemplate* templ)
{
    size_t i;
    for (i = 0; i < templ->GetProperties().GetCount(); i++)
    {
        wbProperty* prop = templ->GetProperties().GetProperty(i);
        wbProperty* currentProp = m_properties.FindProperty(prop->GetName());
        if (currentProp)
        {
            wxVariant var = currentProp->GetVariant();
            (*currentProp) = (*prop);
            currentProp->SetValue(var);
        }
        else
            m_properties.AddProperty(new wbProperty(*prop));
    }

    SetName(templ->GetName());
    SetDisplayName(templ->GetDisplayName());
    SetDescription(templ->GetDescription());

    m_template = templ;

    m_isValid = true;

    return true;
}

// Find and apply display name, description, unset properties
bool wxRichTextSpecialObject::FindAndApplyTemplate(wxRichTextSpecialObjectTemplates* templates, const wxString& name)
{
    wxString n(name);
    if (n.IsEmpty())
        n = m_name;
    if (n.IsEmpty())
        return false;
    m_name = name;

    if (!templates)
    {
        m_isValid = false;
        return false;
    }

    wxRichTextSpecialObjectTemplate* templ = templates->FindObjectTemplate(n);
    if (!templ)
    {
        m_isValid = false;
        return false;
    }

    return ApplyTemplate(templ);
}

// Create URL
wxString wxRichTextSpecialObject::CreateURL()
{
    wxString url;
    url += wxT("object:");

    if (!m_properties.FindProperty(wxT("type")) && !m_name.IsEmpty())
        m_properties.SetProperty(wxT("type"), m_name);

    size_t i;
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        wbProperty* prop = m_properties.GetProperty(i);
        wxString name = prop->GetName();
        wxString value = prop->GetValue();

        // Apply escaping
        value.Replace(wxT("\\"), wxT("\\\\"));
        value.Replace(wxT("'"), wxT("\\'"));
        // What about double quote?

        url += name;
        url += wxT("='");
        url += value;
        url += wxT("'");

        if (i < m_properties.GetCount()-1)
            url += wxT(";");
    }

    return url;
}

// Get the actual URL (e.g. page reference, http etc.)
// whether it's a special object or not
wxString wxRichTextSpecialObject::GetActualURL(const wxString& url)
{
    if (IsSpecialObject(url))
    {
        wxRichTextSpecialObject obj(url);
        wxString u = obj.GetProperty(wxT("URL"));
        return u;
    }
    else
        return url;
}

// Is this an xref object?
bool wxRichTextSpecialObject::IsXRef(wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextSpecialObjectTemplate* templ = NULL;
    if (IsSpecialObject(obj) && wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates() &&
             ((templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->
                                    FindObjectTemplate(obj->GetProperties().GetPropertyString(wxT("object-name"))))))
    {
        return templ->IsXRef(obj);
    }
#endif
    return false;
}

// Independent of property storage method.
wxString wxRichTextSpecialObject::GetActualURL(wxRichTextObject* obj)
{
#ifdef wxHAVE_RICHTEXT2
    wxRichTextSpecialObjectTemplate* templ = NULL;
    if (IsSpecialObject(obj) && wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates() &&
             ((templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->
                                    FindObjectTemplate(obj->GetProperties().GetPropertyString(wxT("object-name"))))))
    {
        if (templ->IsXRef(obj))
            return templ->GetXRef(obj);
    }

    if (obj->GetProperties().HasProperty(wxT("URL")))
        return obj->GetProperties().GetProperty(wxT("URL"));
    else
#endif
    if (obj->GetAttributes().HasURL())
    {
        if (IsSpecialObject(obj->GetAttributes().GetURL()))
        {
            wxRichTextSpecialObject o(obj->
                GetAttributes().GetURL());
            wxString u = o.GetProperty(wxT("URL"));
            return u;
        }
        else
            return obj->GetAttributes().GetURL();
    }
    else
        return wxEmptyString;
}

// Set the actual URL (e.g. page reference, http etc.)
// whether it's a special object or not. Returns the special or
// actual URL, depending on what was already there.
wxString wxRichTextSpecialObject::SetActualURL(const wxString& attrURL, const wxString& actualURL)
{
    if (IsSpecialObject(attrURL))
    {
        wxRichTextSpecialObject obj(attrURL);
        obj.SetProperty(wxT("URL"), actualURL);
        return obj.CreateURL();
    }
    else
        return actualURL;
}

// Sets the actual URL - wxRTC version indepenent.
bool wxRichTextSpecialObject::SetActualURL(wxRichTextObject* obj, const wxString& url)
{
    // This is independent of whether there is already a URL set, although
    // we do need a URL property to be defined in a field if we are expected
    // to put the URL there.
#ifdef wxHAVE_RICHTEXT2
    wxRichTextSpecialObjectTemplate* templ = NULL;
    if (IsSpecialObject(obj) && wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates() &&
             ((templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->
                                    FindObjectTemplate(obj->GetProperties().GetPropertyString(wxT("object-name"))))))
    {
        if (templ->IsXRef(obj))
        {
            templ->SetXRef(obj, url);
            return true;
        }
    }
    
    if (obj->GetProperties().HasProperty(wxT("URL")))
        obj->GetProperties().SetProperty(wxT("URL"), url);
    else
#endif
    if (obj->GetAttributes().HasURL() && IsSpecialObject(obj->GetAttributes().GetURL()))
    {
        obj->GetAttributes().SetURL(
            wxRichTextSpecialObject::SetActualURL(
            obj->GetAttributes().GetURL(), url));
    }
    else
        obj->GetAttributes().SetURL(url);

    return true;
}

// Gets a bookmark associated with this object, if any.
wxString wxRichTextSpecialObject::GetBookmark(wxRichTextObject* obj)
{
    // First check for Id
#ifdef wxHAVE_RICHTEXT2
    if (obj->GetProperties().HasProperty(wxT("Id")))
    {
        wxString bookmark = obj->GetProperties().GetProperty(wxT("Id"));
        if (!bookmark.IsEmpty())
        {
            return bookmark;
        }
    }
#endif

    wxString url = GetActualURL(obj);
    if (!url.IsEmpty())
    {
        wxRichTextURLParser urlParser(url);
        if (urlParser.HasBookmark())
        {
            return urlParser.GetBookmark();
        }
    }

    return wxEmptyString;
}

void wxRichTextSpecialObject::SetProperty(const wxString& name, long value)
{
    wxString val = wxString::Format(wxT("%ld"), value);
    SetProperty(name, val);
}

long wxRichTextSpecialObject::GetPropertyLong(const wxString& name) const
{
    wxString val = GetProperty(name);
    if (val.IsEmpty())
        return 0;
    else
        return wxAtoi(val);
}

#ifdef wxHAVE_RICHTEXT2
void wxRichTextSpecialObject::TransferTo(wxRichTextProperties& properties) const
{
    // I don't think we should clear the original properties. If we have a subset of properties
    // current set in the object, we don't want to mess with other properties.
    //properties.Clear();
    properties.SetProperty(wxT("object-name"), m_name);
    properties.SetProperty(wxT("FieldType"), m_name);
    size_t i;
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        properties.SetProperty(m_properties.GetNth(i)->GetVariant());
    }
}

void wxRichTextSpecialObject::TransferFrom(const wxRichTextProperties& properties)
{
    m_properties.Clear();
    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        if (properties[i].GetName() == wxT("object-name"))
            SetName(properties[i].GetString());
        else
            m_properties.SetProperty(properties[i].GetName(), properties[i]);
    }
}

// Clear properties by pattern, e.g. Field-*
void wxRichTextSpecialObject::ClearByPattern(const wxString& clearPattern, bool setToEmpty)
{
    if (!clearPattern.IsEmpty())
    {
        size_t i;
        for (i = 0; i < m_properties.GetCount(); i++)
        {
            if (m_properties.GetNth(i)->GetName().Matches(clearPattern))
            {
                if (setToEmpty)
                    m_properties.GetNth(i)->GetVariant() = wxEmptyString;
                else
                {
                    m_properties.DeleteProperty(i);
                    i --;
                }
            }
        }
    }
}

// Clear wxRichTextProperties by pattern, e.g. Field-*
void wxRichTextSpecialObject::ClearByPattern(const wxString& clearPattern, wxRichTextProperties& properties, bool setToEmpty)
{
    if (!clearPattern.IsEmpty())
    {
        size_t i;
        for (i = 0; i < properties.GetCount(); i++)
        {
            if (properties.GetProperties()[i].GetName().Matches(clearPattern))
            {
                if (setToEmpty)
                    properties.GetProperties()[i] = wxEmptyString;
                else
                {
                    properties.GetProperties().RemoveAt(i);
                    i --;
                }
            }
        }
    }
}

// Simple copy without clearing
void wxRichTextSpecialObject::CopyTo(wxRichTextProperties& properties) const
{
    size_t i;
    for (i = 0; i < m_properties.GetCount(); i++)
    {
        properties.SetProperty(m_properties.GetNth(i)->GetVariant());
    }
}

// Simple copy without clearing
void wxRichTextSpecialObject::CopyFrom(const wxRichTextProperties& properties)
{
    size_t i;
    for (i = 0; i < properties.GetCount(); i++)
    {
        if (properties[i].GetName() == wxT("object-name"))
        {
        }
        else
            m_properties.SetProperty(properties[i].GetName(), properties[i]);
    }
}

wxRichTextProperties wxRichTextSpecialObject::GetRichTextProperties() const
{
    wxRichTextProperties properties;
    TransferTo(properties);
    return properties;
}

bool wxRichTextSpecialObject::GetRichTextProperties(wxRichTextProperties& properties) const
{
    TransferTo(properties);
    return true;
}

#endif

// Clear old-style URL object, if any.
bool wxRichTextSpecialObject::ClearOldURL(wxRichTextObject* obj, bool preserveActualURL)
{
    wxString url = wxRichTextSpecialObject::GetActualURL(obj->GetAttributes().GetURL());
    if (url.IsEmpty() || !preserveActualURL)
    {
        obj->GetAttributes().SetURL(wxEmptyString);
        obj->GetAttributes().SetFlags(obj->GetAttributes().GetFlags() & ~wxTEXT_ATTR_URL);
    }
    else
        obj->GetAttributes().SetURL(url);
    return true;
}

// Apply the object properties to the object.
bool wxRichTextSpecialObject::Apply(wxRichTextObject* obj, bool preserveActualURL)
{
#ifdef wxHAVE_RICHTEXT2
    TransferTo(obj->GetProperties());

    // Remove old-style properties, if any
    if (obj->GetAttributes().HasURL() && wxRichTextSpecialObject::IsSpecialObject(obj->GetAttributes().GetURL()))
    {
        wxString url = wxRichTextSpecialObject::GetActualURL(obj->GetAttributes().GetURL());
        ClearOldURL(obj, preserveActualURL);
    }
#else
    wxUnusedVar(preserveActualURL);
    obj->GetAttributes().SetURL(CreateURL());
#endif

    return true;
}

// Apply the object properties to the object, with an optional actual URL, ignoring any existing URL
// in the object.
bool wxRichTextSpecialObject::Apply(wxRichTextObject* obj, const wxString& actualUrl)
{
#ifdef wxHAVE_RICHTEXT2
    TransferTo(obj->GetProperties());

    // Remove old-style properties, if any
    if (!actualUrl.IsEmpty())
    {
        obj->GetAttributes().SetURL(actualUrl);
    }
#else
    if (!actualUrl.IsEmpty())
        SetProperty(wxT("URL"), actualUrl);
    obj->GetAttributes().SetURL(CreateURL());
#endif

    return true;
}

void wxRichTextURLParser::Clear()
{
    m_containerUrl.Empty();
    m_url.Empty();
    m_bookmark.Empty();
    m_epubType.Empty();
    m_role.Empty();
    m_label.Empty();
    m_linkStyle.Empty();
    m_charStyle.Empty();
}

void wxRichTextURLParser::Copy(const wxRichTextURLParser& obj)
{
    m_containerUrl = obj.m_containerUrl;
    m_url = obj.m_url;
    m_bookmark = obj.m_bookmark;
    m_epubType = obj.m_epubType;
    m_role = obj.m_role;
    m_label = obj.m_label;
    m_linkStyle = obj.m_linkStyle;
    m_charStyle = obj.m_charStyle;
}

// Parse
bool wxRichTextURLParser::Parse(const wxString& containerUrl)
{
    Clear();

    if (containerUrl.IsEmpty())
        return false;

    m_containerUrl = containerUrl;

    // We need to be able to cope with URL containing ';'. So,
    // only interpret ; together with bookmark.
    
    // 2017-02-04:
    // for each field name, try to find fieldname:value.
    // If found, strip out this plus following ';' if any.
    // Do until none found. If left with ';' at end of string, strip.
    // Then the remainder of the string is the URL.

    // If we add more fields to a URL, add all separators to an array,
    // and break it into fields using these separators (e.g. "bookmark:").
    // For now we restrict outselves to e.g.
    // URL
    // URL;bookmark:BOOKMARK
    // URL;bookmark:BOOKMARK;epubtype:EPUBTYPE
    // bookmark:BOOKMARK;epubtype:EPUBTYPE

    wxArrayString fields;
    fields.Add(wxT("bookmark"));
    fields.Add(wxT("epubtype"));
    fields.Add(wxT("linkstyle"));
    fields.Add(wxT("charstyle"));
    fields.Add(wxT("doc"));
    fields.Add(wxT("role"));
    fields.Add(wxT("label"));
    
    // Future fields must begin with '*' to be recognised as a field.

    int recognisedCount = 0;
    wxString url;
    wxArrayString arr(DataUtilities::SplitString(containerUrl, wxT(";")));
    size_t i;
    for (i = 0; i < arr.GetCount(); i++)
    {
        const wxString& value(arr[i]);
        bool foundField = false;

        // Do we have a field here? If not, add to URL
        if (value.IsEmpty() || value.Find(wxT(':')) == wxNOT_FOUND)
        {
        }
        else
        {
            wxString lhs = value.BeforeFirst(wxT(':'));
            wxString rhs = value.AfterFirst(wxT(':'));

            if (fields.Index(lhs) != wxNOT_FOUND)
            {
                recognisedCount ++;
                foundField = true;

                if (lhs == wxT("doc"))
                {
                    url = value;
                }
                else
                {
                    if (lhs == wxT("bookmark"))
                        m_bookmark = rhs;
                    else if (lhs == wxT("epubtype"))
                        m_epubType = rhs;
                    else if (lhs == wxT("linkstyle"))
                        m_linkStyle = rhs;
                    else if (lhs == wxT("charstyle"))
                        m_charStyle = rhs;
                    else if (lhs == wxT("role"))
                        m_role = rhs;
                    else if (lhs == wxT("label"))
                        m_label = rhs;
                }
            }
            else if (lhs.Length() > 0 && lhs[0] == wxT('*'))
            {
                // Unknown parameter, skip
                foundField = true;
            }
            else if (recognisedCount > 0)
            {
                // If we have already recognised a field, such as bookmark, we're no longer
                // going to find pieces of URL, so we don't try to add it to the current value.
                foundField = true;
            }
        }

        if (!foundField)
        {
            if (!url.IsEmpty())
                url << wxT(";"); // the separator turns out to be within the URL
            url << value;
        }
    }

#if 0
    for (i = 0; i < arr.GetCount(); i++)
    {
        const wxString& value(arr[i]);

        // Do we have a field here? If not, add to URL
        if (value.IsEmpty())
        {
        }
        else
        {
            bool foundField = false;
            size_t j;
            for (j = 0; j < fields.GetCount(); j++)
            {
                if (value.Find(fields[j] + wxT(":")) != wxNOT_FOUND)
                {
                    wxString rhs(value.AfterFirst(wxT(':')));
                    if (fields[j] == wxT("bookmark"))
                        m_bookmark = rhs;
                    else if (fields[j] == wxT("epubtype"))
                        m_epubType = rhs;
                    else if (fields[j] == wxT("linkstyle"))
                        m_linkStyle = rhs;
                    else if (fields[j] == wxT("charstyle"))
                        m_charStyle = rhs;
                    else if (fields[j] == wxT("role"))
                        m_role = rhs;
                    else if (fields[j] == wxT("label"))
                        m_label = rhs;
                    foundField = true;
                    break;
                }
            }
            if (!foundField)
            {
                if (!url.IsEmpty())
                    url << wxT(";"); // the separator turns out to be within the URL
                url << value;
            }
        }
    }
#endif

    m_url = url;

    return IsValid();
}

// Create container URL
wxString wxRichTextURLParser::CreateContainerURL() const
{
    wxString container;

    container << m_url;
    if (!m_bookmark.IsEmpty())
    {
        if (!container.IsEmpty())
            container << wxT(";");
        container << wxT("bookmark:") << m_bookmark;
    }
    if (!m_epubType.IsEmpty())
    {
        if (!container.IsEmpty())
            container << wxT(";");
        container << wxT("epubtype:") << m_epubType;
    }
    if (!m_role.IsEmpty())
    {
        if (!container.IsEmpty())
            container << wxT(";");
        wxString role(m_role);
        // Remove characters that conflict with the storage syntax
        role.Replace(wxT(";"), wxEmptyString);
        role.Replace(wxT(":"), wxEmptyString);
        container << wxT("role:") << role;
    }
    if (!m_label.IsEmpty())
    {
        if (!container.IsEmpty())
            container << wxT(";");
        wxString label(m_label);
        // Remove characters that conflict with the storage syntax
        label.Replace(wxT(";"), wxEmptyString);
        label.Replace(wxT(":"), wxEmptyString);
        label.Replace(wxT("\n"), wxT(" "));
        container << wxT("label:") << label;
    }
    if (!m_linkStyle.IsEmpty())
    {
        if (!container.IsEmpty())
            container << wxT(";");
        container << wxT("linkstyle:") << m_linkStyle;
    }
    if (!m_charStyle.IsEmpty())
    {
        if (!container.IsEmpty())
            container << wxT(";");
        container << wxT("charstyle:") << m_charStyle;
    }

    return container;
}

#if 0
// Sets the combined URL/bookmark into attribute object, whether or not special object.
bool wxRichTextURLParser::Set(wxTextAttrEx& attr)
{
    wxString combinedUrl = CreateContainerURL();
    attr.SetURL(
        wxRichTextSpecialObject::SetActualURL(
            attr.GetURL(), combinedUrl));
    return true;
}
#endif

// Sets the combined URL/bookmark into object, whether or not special object.
bool wxRichTextURLParser::Set(wxRichTextObject* obj)
{
    wxString combinedUrl = CreateContainerURL();
#ifdef wxHAVE_RICHTEXT2
    if (obj->GetProperties().HasProperty(wxT("URL")))
        obj->GetProperties().SetProperty(wxT("URL"), combinedUrl);
    else
#endif
    {
        obj->GetAttributes().SetURL(
            wxRichTextSpecialObject::SetActualURL(
                obj->GetAttributes().GetURL(), combinedUrl));
    }
    return true;
}

void wxRichTextURLParser::SetBookmark(const wxString& bookmark)
{
    m_bookmark = GetBookmarkName(bookmark);
}

// Get just the bookmark name, stripping the "bookmark:" part if necessary
wxString wxRichTextURLParser::GetBookmarkName(const wxString& bookmarkSpec)
{
    int pos = bookmarkSpec.Find(wxT("bookmark:"));
    if (pos != wxNOT_FOUND)
        return bookmarkSpec.Mid(pos+9);
    else
        return bookmarkSpec;
}

bool wxRichTextURLParser::HasBookmark(wxRichTextObject* obj)
{
    wxString actualURL = wxRichTextSpecialObject::GetActualURL(obj);
    return (!actualURL.IsEmpty() && actualURL.Find(wxT("bookmark:")) != wxNOT_FOUND);
}

#if wxUSE_RICHTEXT_FIELDS

IMPLEMENT_CLASS(wxRichTextFieldTypeSpecialObject, wxRichTextFieldTypeStandard)

int wxRichTextFieldTypeSpecialObject::sm_displayMode = wxRichTextFieldTypeSpecialObject::DisplayMode_NameAndValue;
wxRichTextFieldAttributeProvider* wxRichTextFieldTypeSpecialObject::sm_fieldAttributeProvider = NULL;

wxRichTextFieldTypeSpecialObject::wxRichTextFieldTypeSpecialObject(const wxString& name, const wxString& label, int displayStyle):
        wxRichTextFieldTypeStandard(name, label, displayStyle)
{
    Init();
}

wxRichTextFieldTypeSpecialObject::wxRichTextFieldTypeSpecialObject(const wxString& name, const wxBitmap& bitmap, int displayStyle):
        wxRichTextFieldTypeStandard(name, bitmap, displayStyle)
{
    Init();
}

void wxRichTextFieldTypeSpecialObject::Init()
{
    m_fieldAttributes.SetFont(GetFont());
    m_fieldAttributes.SetTextColour(GetTextColour());
    m_fieldAttributes.SetBackgroundColour(GetBackgroundColour());
    m_fieldAttributes.GetTextBoxAttr().GetBorder().GetLeft().SetColour(*wxBLACK);
}

// Sets the field attributes from an attribute object
void wxRichTextFieldTypeSpecialObject::SetFieldAttributes(const wxRichTextAttr& attr)
{
    m_fieldAttributes = attr;
#if 0
    SetFont(wxFont(attr.GetFontSize(), attr.GetFontFamily(), attr.GetFontStyle(), attr.GetFontWeight()));
    SetTextColour(attr.GetTextColour());
    if (attr.GetTextBoxAttr().GetBorder().GetLeft().HasColour())
        SetBorderColour(attr.GetTextBoxAttr().GetBorder().GetLeft().GetColour());
    else
        SetBorderColour(attr.GetTextColour());
    SetBackgroundColour(attr.GetBackgroundColour());
#endif
}

// Get actual field attributes
wxRichTextAttr wxRichTextFieldTypeSpecialObject::GetActualFieldAttributes(wxRichTextField* obj, wxRichTextBuffer* buffer) const
{
    wxRichTextAttr attr;
    
    // Call back into application to get attributes
    if (GetFieldAttributeProvider())
    {
        wxRichTextAttr attr2 = GetFieldAttributeProvider()->GetAttributes(this, obj, buffer);
        if (!attr2.IsDefault())
            attr = attr2;
        else
            attr = m_fieldAttributes;
    }
    else
        attr = m_fieldAttributes;

    return attr;
}

void wxRichTextFieldTypeSpecialObject::SetFieldAttributeProvider(wxRichTextFieldAttributeProvider* provider)
{
    if (sm_fieldAttributeProvider)
        delete sm_fieldAttributeProvider;
    sm_fieldAttributeProvider = provider;
}

wxRichTextSpecialObjectTemplate* wxRichTextFieldTypeSpecialObject::GetTemplate() const
{
    if (wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates())
    {
        wxRichTextSpecialObjectTemplate* templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(GetName());
        return templ;
    }
    return NULL;
}

bool wxRichTextFieldTypeSpecialObject::CanEditProperties(wxRichTextField* obj) const
{
    wxRichTextSpecialObjectTemplate* templ = GetTemplate();
    if (templ)
        return templ->CanEditProperties(obj);
    else
        return false;
}

bool wxRichTextFieldTypeSpecialObject::EditProperties(wxRichTextField* obj, wxWindow* parent, wxRichTextBuffer* buffer)
{
    wxRichTextSpecialObjectTemplate* templ = GetTemplate();
    if (templ)
    {
        wxRichTextSpecialObject specialObj(obj);
        if (specialObj.IsValid())
        {
            wxRichTextRange range;
            if (obj->IsTopLevel())
                range = obj->GetOwnRange();
            else
                range = obj->GetRange();

            specialObj.ApplyTemplate(templ);
            return templ->ShowEditor(buffer->GetRichTextCtrl(), specialObj, range.FromInternal(), obj);
        }
    }
    return false;
}

wxString wxRichTextFieldTypeSpecialObject::GetPropertiesMenuLabel(wxRichTextField* obj) const
{
    wxRichTextSpecialObjectTemplate* templ = GetTemplate();
    if (templ)
        return templ->GetPropertiesMenuLabel(obj);
    else
        return wxEmptyString;
}

bool wxRichTextFieldTypeSpecialObject::Draw(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style)
{
    bool singleTagStyle = false; // Whether it should show as a single object rather open or close tag
    if (m_displayStyle == wxRICHTEXT_FIELD_STYLE_COMPOSITE)
        return false; // USe default composite drawing
    else // if (m_displayStyle == wxRICHTEXT_FIELD_STYLE_RECTANGLE || m_displayStyle == wxRICHTEXT_FIELD_STYLE_NOBORDER)
    {
        wxString objectType = obj->GetProperties().GetPropertyString(wxT("object-name"));
        wxString actualTag = obj->GetProperties().GetPropertyString(wxT("ActualTag"));

#if wxUSE_RICHTEXT_INPUT_TAGS
        if (/* objectType == wxT("element") && */ !actualTag.IsEmpty())
        {
            // Check it it's an input object such as a button, that draws itself via
            // a handler.
            wxRichTextHTMLInputObjectHandler* handler = wxRichTextHTMLInputObjectHandler::FindHandler(actualTag);
            if (handler)
                return handler->Draw(obj, dc, context, range, selection, rect, descent, style);

            wxRichTextHTMLTagDescription* descr = wxRichTextHTMLTagDescriptionRegistry::Get()->FindDescriptionByName(actualTag);
            if (descr)
                singleTagStyle = !descr->GetNeedsEndTag();
        }
#endif

        wxRichTextSpecialObjectTemplate* templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(objectType);        
        if (templ && !templ->IsVisible(obj))
            return true;

        if (templ && templ->GetDrawFieldAsText())
        {
            return DrawAsText(obj, dc, context, range, selection, rect, descent, style);
        }

        wxRichTextAttr attr(GetActualFieldAttributes(obj, context.m_buffer));

        int borderSize = 1;
        wxColour borderColour(*wxBLACK);
        wxColour backgroundColour(*wxWHITE);
        wxColour textColour(*wxBLACK);
        wxFont font(GetFont());
        if (attr.GetTextBoxAttr().GetBorder().GetLeft().HasColour())
            borderColour = attr.GetTextBoxAttr().GetBorder().GetLeft().GetColour();
        if (attr.HasBackgroundColour())
            backgroundColour = attr.GetBackgroundColour();
        if (attr.HasTextColour())
            textColour = attr.GetTextColour();
        if (attr.HasFont())
            font = attr.GetFont();

        wxPen borderPen(borderColour, 1, wxPENSTYLE_SOLID);
        wxBrush backgroundBrush(backgroundColour);

        if (selection.WithinSelection(obj->GetRange().GetStart(), obj))
        {
            wxColour highlightColour(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT));
            wxColour highlightTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT));

            borderPen = wxPen(highlightTextColour, 1, wxPENSTYLE_SOLID);
            textColour = highlightTextColour;
            backgroundBrush = wxBrush(highlightColour);

            dc.SetBrush(backgroundBrush);
            dc.SetPen(wxPen(highlightColour, 1, wxPENSTYLE_SOLID));
            dc.DrawRectangle(rect);
        }

        if (m_displayStyle != wxRICHTEXT_FIELD_STYLE_NO_BORDER)
            borderSize = 0;

        // objectRect is the area where the content is drawn, after margins around it have been taken into account
        wxRect objectRect = wxRect(wxPoint(rect.x + m_horizontalMargin, rect.y + wxMax(0, rect.height - descent - obj->GetCachedSize().y)),
            wxSize(obj->GetCachedSize().x - 2*m_horizontalMargin - borderSize, obj->GetCachedSize().y));

        // clientArea is where the text is actually written
        wxRect clientArea = objectRect;

        if (!singleTagStyle && ((m_displayStyle == wxRICHTEXT_FIELD_STYLE_START_TAG) || (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes"))))
        {
            int arrowLength = objectRect.height/2;
            clientArea.width -= (arrowLength - m_horizontalPadding);

            wxPoint pts[5];
            pts[0].x = objectRect.x; pts[0].y = objectRect.y;
            pts[1].x = objectRect.x + objectRect.width - arrowLength; pts[1].y = objectRect.y;
            pts[2].x = objectRect.x + objectRect.width; pts[2].y = objectRect.y + (objectRect.height/2);
            pts[3].x = objectRect.x + objectRect.width - arrowLength; pts[3].y = objectRect.y + objectRect.height;
            pts[4].x = objectRect.x; pts[4].y = objectRect.y + objectRect.height;
            dc.SetPen(borderPen);
            dc.SetBrush(backgroundBrush);
            dc.DrawPolygon(5, pts);
        }
        else if (!singleTagStyle && ((m_displayStyle == wxRICHTEXT_FIELD_STYLE_END_TAG) || (obj->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes"))))
        {
            int arrowLength = objectRect.height/2;
            clientArea.width -= (arrowLength - m_horizontalPadding);
            clientArea.x += (arrowLength - m_horizontalPadding);

            wxPoint pts[5];
            pts[0].x = objectRect.x + objectRect.width; pts[0].y = objectRect.y;
            pts[1].x = objectRect.x + arrowLength; pts[1].y = objectRect.y;
            pts[2].x = objectRect.x; pts[2].y = objectRect.y + (objectRect.height/2);
            pts[3].x = objectRect.x + arrowLength; pts[3].y = objectRect.y + objectRect.height;
            pts[4].x = objectRect.x + objectRect.width; pts[4].y = objectRect.y + objectRect.height;
            dc.SetPen(borderPen);
            dc.SetBrush(backgroundBrush);
            dc.DrawPolygon(5, pts);
        }
        else if ((singleTagStyle && (GetDisplayMode() != DisplayMode_Icon)) || (m_displayStyle == wxRICHTEXT_FIELD_STYLE_RECTANGLE))
        {
            dc.SetPen(borderPen);
            dc.SetBrush(backgroundBrush);
            dc.DrawRoundedRectangle(objectRect, 4.0);
        }

        if ((GetDisplayMode() == DisplayMode_Icon) && m_bitmap.IsOk())
        {
            int x = clientArea.x + (clientArea.width - m_bitmap.GetWidth())/2;
            int y = clientArea.y + m_verticalPadding;
            dc.DrawBitmap(m_bitmap, x, y, true);

            if (selection.WithinSelection(obj->GetRange().GetStart(), obj))
            {
                dc.SetBrush(*wxBLACK_BRUSH);
                dc.SetPen(*wxBLACK_PEN);
                dc.SetLogicalFunction(wxINVERT);
                dc.DrawRectangle(wxRect(x, y, m_bitmap.GetWidth(), m_bitmap.GetHeight()));
                dc.SetLogicalFunction(wxCOPY);
            }
        }
        else
        {
            wxString label = GetActualLabel(obj, context.m_buffer);

            int w, h, maxDescent;
            dc.SetFont(font);
            dc.GetTextExtent(label, & w, &h, & maxDescent);
            dc.SetTextForeground(textColour);
            dc.SetBackgroundMode(wxTRANSPARENT);

            int x = clientArea.x + (clientArea.width - w)/2;
            int y = clientArea.y + (clientArea.height - (h /* - maxDescent */))/2;
            dc.DrawText(label, x, y);
        }
    }

    return true;
}

bool wxRichTextFieldTypeSpecialObject::DrawAsText(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRichTextRange& range, const wxRichTextSelection& selection, const wxRect& rect, int descent, int style)
{
    wxRichTextParagraph* para = wxDynamicCast(obj->GetParent(), wxRichTextParagraph);
    wxASSERT (para != NULL);
    if (!para)
        return false;

    wxRichTextAttr textAttr(para ? para->GetCombinedAttributes(obj->GetAttributes(), false /* no box attributes */) : obj->GetAttributes());
    obj->AdjustAttributes(textAttr, context);

    // Let's make the assumption for now that for content in a paragraph, including
    // text, we never have a discontinuous selection. So we only deal with a
    // single range.
    wxRichTextRange selectionRange;
    if (selection.IsValid())
    {
        wxRichTextRangeArray selectionRanges = selection.GetSelectionForObject(obj);
        if (selectionRanges.GetCount() > 0)
            selectionRange = selectionRanges[0];
        else
            selectionRange = wxRICHTEXT_NO_SELECTION;
    }
    else
        selectionRange = wxRICHTEXT_NO_SELECTION;

    wxString text = GetActualLabel(obj, context.m_buffer);
    wxString str = text;

    // Replace line break characters with spaces
    wxString toRemove = wxRichTextLineBreakChar;
    str.Replace(toRemove, wxT(" "));
    if (textAttr.HasTextEffects() && (textAttr.GetTextEffects() & (wxTEXT_ATTR_EFFECT_CAPITALS|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS)))
        str.MakeUpper();

    wxString stringChunk = str;

    // Test for the optimized situations where all is selected, or none
    // is selected.

    wxFont textFont(obj->GetBuffer()->GetFontTable().FindFont(textAttr));
    dc.SetFont(textFont);
    int charHeight = dc.GetCharHeight();

    int x, y;
    if ( textFont.IsOk() )
    {
        if (textAttr.HasTextEffects() && (textAttr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SMALL_CAPITALS))
        {
#if !wxCHECK_VERSION(2,9,0)
            if (wxFontIsUsingSizeInPixels(textFont))
#else
            if (textFont.IsUsingSizeInPixels())
#endif
            {
#if !wxCHECK_VERSION(2,9,0)
                wxFontSetPixelSize(textFont, wxSize(0, (int) (wxFontGetPixelSize(textFont).y*0.75)));
#else
                textFont.SetPixelSize(wxSize(0, (int) (textFont.GetPixelSize().y*0.75)));
#endif
            }
            else
                textFont.SetPointSize((int) (textFont.GetPointSize()*0.75));
            dc.SetFont(textFont);
            charHeight = dc.GetCharHeight();
        }

        if ( textAttr.HasTextEffects() && (textAttr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPERSCRIPT) )
        {
#if !wxCHECK_VERSION(2,9,0)
            if (wxFontIsUsingSizeInPixels(textFont))
#else
            if (textFont.IsUsingSizeInPixels())
#endif
            {
#if !wxCHECK_VERSION(2,9,0)
                double size = static_cast<double> (wxFontGetPixelSize(textFont).y) / wxSCRIPT_MUL_FACTOR;
                wxFontSetPixelSize(textFont, wxSize(0, static_cast<int>(size)) );
#else
                double size = static_cast<double>(textFont.GetPixelSize().y) / wxSCRIPT_MUL_FACTOR;
                textFont.SetPixelSize(wxSize(0, static_cast<int>(size)));
#endif
                x = rect.x;
                y = rect.y;
            }
            else
            {
                double size = static_cast<double>(textFont.GetPointSize()) / wxSCRIPT_MUL_FACTOR;
                textFont.SetPointSize(static_cast<int>(size));
                x = rect.x;
                y = rect.y;
            }
            dc.SetFont(textFont);
        }
        else if ( textAttr.HasTextEffects() && (textAttr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUBSCRIPT) )
        {
#if !wxCHECK_VERSION(2,9,0)
            if (wxFontIsUsingSizeInPixels(textFont))
#else
            if (textFont.IsUsingSizeInPixels())
#endif
            {
#if !wxCHECK_VERSION(2,9,0)
                double size = static_cast<double>(wxFontGetPixelSize(textFont).y) / wxSCRIPT_MUL_FACTOR;
                wxFontSetPixelSize(textFont, wxSize(0, static_cast<int>(size)));
#else
                double size = static_cast<double>(textFont.GetPixelSize().y) / wxSCRIPT_MUL_FACTOR;
                textFont.SetPixelSize(wxSize(0, static_cast<int>(size)));
#endif
                x = rect.x;
                int sub_height = static_cast<int>(static_cast<double>(charHeight) / wxSCRIPT_MUL_FACTOR);
                y = rect.y + (rect.height - sub_height + (descent - obj->GetDescent()));
            }
            else
            {
                double size = static_cast<double>(textFont.GetPointSize()) / wxSCRIPT_MUL_FACTOR;
                textFont.SetPointSize(static_cast<int>(size));
                x = rect.x;
                int sub_height = static_cast<int>(static_cast<double>(charHeight) / wxSCRIPT_MUL_FACTOR);
                y = rect.y + (rect.height - sub_height + (descent - obj->GetDescent()));
            }
            dc.SetFont(textFont);
        }
        else
        {
            x = rect.x;
            y = rect.y + (rect.height - charHeight - (descent - obj->GetDescent()));
        }
    }
    else
    {
        x = rect.x;
        y = rect.y + (rect.height - charHeight - (descent - obj->GetDescent()));
    }

    // (a) All selected.
    if (selectionRange.GetStart() <= range.GetStart() && selectionRange.GetEnd() >= range.GetEnd())
    {
        DrawString(obj, dc, textAttr, rect, stringChunk, x, y, true);
    }
    // (b) None selected.
    else // if (selectionRange.GetEnd() < range.GetStart() || selectionRange.GetStart() > range.GetEnd())
    {
        // Draw all unselected
        DrawString(obj, dc, textAttr, rect, stringChunk, x, y, false);
    }

    return true;
}

bool wxRichTextFieldTypeSpecialObject::DrawString(wxRichTextObject* obj, wxDC& dc, const wxRichTextAttr& attr, const wxRect& rect,wxString& str, wxCoord& x, wxCoord& y, bool selected)
{
    wxCoord w, h;

    if (selected)
    {
        wxColour highlightColour(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHT));
        wxColour highlightTextColour(wxSystemSettings::GetColour(wxSYS_COLOUR_HIGHLIGHTTEXT));

        dc.SetBrush(wxBrush(highlightColour));
        dc.SetPen(wxPen(highlightColour));
        dc.SetTextForeground(highlightTextColour);
        dc.SetBackgroundMode(wxBRUSHSTYLE_TRANSPARENT);
    }
    else
    {
        dc.SetTextForeground(attr.GetTextColour());

        if (attr.HasFlag(wxTEXT_ATTR_BACKGROUND_COLOUR) && attr.GetBackgroundColour().IsOk())
        {
            dc.SetBackgroundMode(wxBRUSHSTYLE_SOLID);
            dc.SetTextBackground(attr.GetBackgroundColour());
        }
        else
            dc.SetBackgroundMode(wxBRUSHSTYLE_TRANSPARENT);
    }

    if (!str.IsEmpty())
    {
        dc.GetTextExtent(str, & w, & h);
        if (selected)
        {
            wxRect selRect(x, rect.y, w, rect.GetHeight());
            dc.DrawRectangle(selRect);
        }
        dc.DrawText(str, x, y);

        if (attr.HasTextEffects() && (attr.GetTextEffects() & wxTEXT_ATTR_EFFECT_STRIKETHROUGH))
        {
            wxPen oldPen = dc.GetPen();
            dc.SetPen(wxPen(attr.GetTextColour(), 1));
            dc.DrawLine(x, (int) (y+(h/2)+0.5), x+w, (int) (y+(h/2)+0.5));
            dc.SetPen(oldPen);
        }

        x += w;
    }

    return true;
}

bool wxRichTextFieldTypeSpecialObject::Layout(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRect& rect, const wxRect& parentRect, int style)
{
    if (m_displayStyle == wxRICHTEXT_FIELD_STYLE_COMPOSITE)
        return false; // USe default composite layout

    wxString objectType = obj->GetProperties().GetPropertyString(wxT("object-name"));
    
    wxRichTextSpecialObjectTemplate* templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(objectType);        
    if (templ && !templ->IsVisible(obj))
    {
        obj->SetCachedSize(wxSize(0,0));
        obj->SetMinSize(wxSize(0,0));
        obj->SetMaxSize(wxSize(0,0));
        return true;
    }

    if (templ && templ->GetDrawFieldAsText())
    {
        return LayoutAsText(obj, dc, context, rect, parentRect, style);
    }
    else
    {
        wxSize size = GetSize(obj, dc, context, style);
        obj->SetCachedSize(size);
        obj->SetMinSize(size);
        obj->SetMaxSize(size);
        return true;
    }
}

bool wxRichTextFieldTypeSpecialObject::LayoutAsText(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, const wxRect& WXUNUSED(rect), const wxRect& WXUNUSED(parentRect), int style)
{
    // Only lay out if we haven't already cached the size
    if (obj->GetCachedSize().x == -1)
    {
        int descent = 0;
        wxSize sz;
        GetRangeSizeAsText(obj, obj->GetRange(), sz, descent, dc, context, 0, wxPoint(0, 0));
        obj->SetCachedSize(sz);
        obj->SetDescent(descent);
    }

    obj->SetMaxSize(obj->GetCachedSize());
    // Eventually we want to have a reasonable estimate of minimum size.
    obj->SetMinSize(wxSize(0, 0));
    return true;
}

bool wxRichTextFieldTypeSpecialObject::GetRangeSize(wxRichTextField* obj, const wxRichTextRange& range, wxSize& size, int& descent, wxDC& dc, wxRichTextDrawingContext& context, int flags, const wxPoint& position, const wxSize& parentSize, wxArrayInt* partialExtents) const
{
    if (IsTopLevel(obj))
        return obj->wxRichTextParagraphLayoutBox::GetRangeSize(range, size, descent, dc, context, flags, position, parentSize);
    else
    {
        wxString objectType = obj->GetProperties().GetPropertyString(wxT("object-name"));
        
        wxRichTextSpecialObjectTemplate* templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(objectType);
        if (templ && !templ->IsVisible(obj))
        {
            size = wxSize(0,0);
            if (partialExtents)
            {
                if (partialExtents->GetCount() == 0)
                    partialExtents->Add(0);
                else
                    partialExtents->Add((*partialExtents)[partialExtents->GetCount()-1]);
            }
            return true;
        }

        if (templ && templ->GetDrawFieldAsText())
        {
            return GetRangeSizeAsText(obj, range, size, descent, dc, context, flags, position, parentSize, partialExtents);
        }
        else
        {
            wxSize sz = GetSize(obj, dc, context, 0);
            if (partialExtents)
            {
                int lastSize;
                if (partialExtents->GetCount() > 0)
                    lastSize = (*partialExtents)[partialExtents->GetCount()-1];
                else
                    lastSize = 0;
                partialExtents->Add(lastSize + sz.x);
            }
            size = sz;
            return true;
        }
    }
}

bool wxRichTextFieldTypeSpecialObject::GetRangeSizeAsText(wxRichTextField* obj, const wxRichTextRange& range, wxSize& size, int& descent, wxDC& dc, wxRichTextDrawingContext& context, int flags, const wxPoint& position, const wxSize& parentSize, wxArrayInt* partialExtents) const
{
    if (!range.IsWithin(obj->GetRange()))
        return false;

    wxRichTextParagraph* para = wxDynamicCast(obj->GetParent(), wxRichTextParagraph);
    wxASSERT (para != NULL);
    if (!para)
        return false;

    //int relativeX = position.x - obj->GetParent()->GetPosition().x;

    wxRichTextAttr textAttr(para ? para->GetCombinedAttributes(obj->GetAttributes()) : obj->GetAttributes());
    ((wxRichTextObject*) obj)->AdjustAttributes(textAttr, context);

    // Always assume unformatted text, since at this level we have no knowledge
    // of line breaks - and we don't need it, since we'll calculate size within
    // formatted text by doing it in chunks according to the line ranges

    bool bScript(false);
    wxFont font(obj->GetBuffer()->GetFontTable().FindFont(textAttr));
    if (font.IsOk())
    {
        if ( textAttr.HasTextEffects() && ( (textAttr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUPERSCRIPT)
            || (textAttr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SUBSCRIPT) ) )
        {
            wxFont textFont = font;
#if !wxCHECK_VERSION(2,9,0)
            if (wxFontIsUsingSizeInPixels(textFont))
#else
            if (textFont.IsUsingSizeInPixels())
#endif
            {
#if !wxCHECK_VERSION(2,9,0)
                double size = static_cast<double>(wxFontGetPixelSize(textFont).y) / wxSCRIPT_MUL_FACTOR;
                wxFontSetPixelSize(textFont, wxSize(0, static_cast<int>(size)));
#else
                double size = static_cast<double>(textFont.GetPixelSize().y) / wxSCRIPT_MUL_FACTOR;
                textFont.SetPixelSize(wxSize(0, static_cast<int>(size)));
#endif
            }
            else
            {
                double size = static_cast<double>(textFont.GetPointSize()) / wxSCRIPT_MUL_FACTOR;
                textFont.SetPointSize(static_cast<int>(size));
            }
            dc.SetFont(textFont);
            bScript = true;
        }
        else if (textAttr.HasTextEffects() && (textAttr.GetTextEffects() & wxTEXT_ATTR_EFFECT_SMALL_CAPITALS))
        {
            wxFont textFont = font;
#if !wxCHECK_VERSION(2,9,0)
            if (wxFontIsUsingSizeInPixels(textFont))
#else
            if (textFont.IsUsingSizeInPixels())
#endif
            {
#if !wxCHECK_VERSION(2,9,0)
                wxFontSetPixelSize(textFont, wxSize(0, (int) (wxFontGetPixelSize(textFont).y*0.75)));
#else
                textFont.SetPixelSize(wxSize(0, (int) (textFont.GetPixelSize().y*0.75)));
#endif
            }
            else
            {
                textFont.SetPointSize((int) (textFont.GetPointSize()*0.75));
            }

            dc.SetFont(textFont);
            bScript = true;
        }
        else
        {
            dc.SetFont(font);
        }
    }

    bool haveDescent = false;
    //int startPos = range.GetStart() - obj->GetRange().GetStart();
    //long len = range.GetLength();

    wxString str(GetActualLabel(obj, context.m_buffer));

    wxString toReplace = wxRichTextLineBreakChar;
    str.Replace(toReplace, wxT(" "));

    wxString stringChunk = str;

    if (textAttr.HasTextEffects() && (textAttr.GetTextEffects() & (wxTEXT_ATTR_EFFECT_CAPITALS|wxTEXT_ATTR_EFFECT_SMALL_CAPITALS)))
        stringChunk.MakeUpper();

    wxCoord w, h;
    int width = 0;
    if (!stringChunk.IsEmpty())
    {
        if (partialExtents)
        {
            int oldWidth;
            if (partialExtents->GetCount() > 0)
                oldWidth = (*partialExtents)[partialExtents->GetCount()-1];
            else
                oldWidth = 0;
#if 1
            dc.GetTextExtent(stringChunk, & w, & h, & descent);
            partialExtents->Add(oldWidth + w);
#else
            // Add these partial extents
            // NO, we treat the whole string as one extent
            wxArrayInt p;
            dc.GetPartialTextExtents(stringChunk, p);
            size_t j;
            for (j = 0; j < p.GetCount(); j++)
                partialExtents->Add(oldWidth + p[j]);
#endif
        }
        else
        {
            dc.GetTextExtent(stringChunk, & w, & h, & descent);
            width += w;
            haveDescent = true;
        }
    }

    if (partialExtents)
    {
        int charHeight = dc.GetCharHeight();
        if ((*partialExtents).GetCount() > 0)
            w = (*partialExtents)[partialExtents->GetCount()-1];
        else
            w = 0;
        size = wxSize(w, charHeight);
    }
    else
    {
        size = wxSize(width, dc.GetCharHeight());
    }

    if (!haveDescent)
        dc.GetTextExtent(wxT("X"), & w, & h, & descent);

    if ( bScript )
        dc.SetFont(font);

    return true;
}

wxSize wxRichTextFieldTypeSpecialObject::GetSize(wxRichTextField* obj, wxDC& dc, wxRichTextDrawingContext& context, int style) const
{
    wxString objectType = obj->GetProperties().GetPropertyString(wxT("object-name"));
    wxString actualTag = obj->GetProperties().GetPropertyString(wxT("ActualTag"));

#if wxUSE_RICHTEXT_INPUT_TAGS
    if (/* objectType == wxT("element") && */ !actualTag.IsEmpty())
    {
        // Check it it's an input object such as a button, that draws itself via
        // a handler.
        wxRichTextHTMLInputObjectHandler* handler = wxRichTextHTMLInputObjectHandler::FindHandler(actualTag);
        if (handler)
        {
            wxSize size = handler->GetSize(obj, dc, context, style);
            return size;
        }
    }
#endif

    wxRichTextSpecialObjectTemplate* templ = wxRichTextSpecialObjectTemplates::GetRichTextSpecialObjectTemplates()->FindObjectTemplate(objectType);
    if (templ && !templ->IsVisible(obj))
        return wxSize(0,0);

    int borderSize = 1;
    int w = 0, h = 0, maxDescent = 0;

    wxSize sz;
    if ((GetDisplayMode() == DisplayMode_Icon) && m_bitmap.IsOk())
    {
        w = m_bitmap.GetWidth();
        h = m_bitmap.GetHeight();

        sz = wxSize(w + m_horizontalMargin*2, h + m_verticalMargin*2);
    }
    else
    {
        wxString label = GetActualLabel(obj, context.m_buffer);
        wxRichTextAttr attr(GetActualFieldAttributes(obj, context.m_buffer));
        wxFont font(GetFont());
        if (attr.HasFont())
            font = attr.GetFont();

        dc.SetFont(font);
        dc.GetTextExtent(label, & w, &h, & maxDescent);

        sz = wxSize(w + m_horizontalPadding*2 + m_horizontalMargin*2, h + m_verticalPadding *2 + m_verticalMargin*2);
    }

    if (m_displayStyle != wxRICHTEXT_FIELD_STYLE_NO_BORDER)
    {
        sz.x += borderSize*2;
        sz.y += borderSize*2;
    }

    if ((m_displayStyle == wxRICHTEXT_FIELD_STYLE_START_TAG) || (obj->GetProperties().GetPropertyString(wxT("StartTag")) == wxT("yes")) ||
        (m_displayStyle == wxRICHTEXT_FIELD_STYLE_END_TAG) || (obj->GetProperties().GetPropertyString(wxT("EndTag")) == wxT("yes")))
    {
        // Add space for the arrow
        sz.x += (sz.y/2 - m_horizontalPadding);
    }

    return sz;
}

// Get the actual label to be displayed.
wxString wxRichTextFieldTypeSpecialObject::GetActualLabel(wxRichTextField* obj, wxRichTextBuffer* buffer) const
{
    int displayMode = GetDisplayMode();
    if ((displayMode == DisplayMode_Icon) && !m_bitmap.IsOk())
        displayMode = DisplayMode_NameAndValue;

    wxString label;

    if (GetFieldAttributeProvider())
    {
        label = GetFieldAttributeProvider()->GetLabel(this, obj, buffer);
    }

    if (label.IsEmpty())
    {
        wxString fieldName(m_label);
        if (!obj->GetProperties().GetPropertyString(wxT("FieldObjectNameOverride")).IsEmpty())
            fieldName = obj->GetProperties().GetPropertyString(wxT("FieldObjectNameOverride"));
        if (!m_customObjectLabel.IsEmpty())
            fieldName = m_customObjectLabel;

        wxString valueLabel = obj->GetProperties().GetPropertyString(wxT("FieldValueLabel"));

        if (displayMode == DisplayMode_Value)
        {
            if (!valueLabel.IsEmpty())
                label = valueLabel;
            else
                label = fieldName;
        }
        else if (displayMode == DisplayMode_Name)
        {
            label = fieldName;
        }
        else // DisplayMode_NameAndValue
        {
            if (fieldName.IsEmpty())
                label = wxT("??");
            else
                label = fieldName;

            if (!valueLabel.IsEmpty() && label != valueLabel)
                label << wxT(" | ") << valueLabel;
        }
    }

    if (label.IsEmpty())
        label = wxT("??");
    return label;
}

// Adds highlight definitions for all special objects/field types, and reset
// the field types to their default colours.
void wxRichTextFieldTypeSpecialObject::AddHighlightDefinitions(wxRichTextSymbolHighlightManager& highlights,
    wxRichTextSpecialObjectTemplates& objTemplates)
{
    size_t i;
    for (i = 0; i < objTemplates.GetCount(); i ++)
    {
        wxRichTextSpecialObjectTemplate& templ = objTemplates.GetObjectTemplate(i);
        if (templ.GetFieldType() && templ.CanEditHighlighting())
        {
            if (!highlights.Exists(templ.GetDisplayName()))
            {
                wxRichTextAttr attr = templ.GetDefaultAttributes();
                templ.GetFieldType()->SetFieldAttributes(attr);

                wxRichTextSymbolHighlightDefinition def(templ.GetDisplayName(), templ.GetFieldType()->GetLabel(), attr, wxEmptyString, true);
                def.SetEnabled(true);
                // Ensure we can't wrongly change virtual attributes for this object
                def.SetCanModifyVirtualAttributes(false);
                def.SetReplacementSymbol(templ.GetFieldType()->GetCustomObjectLabel());

                if (templ.CanHighlightContent(NULL))
                {
                    def.SetContentAttrEnabled(true);
                    def.SetContentAttr(templ.GetDefaultContentAttributes());
                }
                else
                    def.SetContentAttrEnabled(false);

                highlights.AddHighlightDefinition(def);
            }
        }
    }
}

// Updates the attributes for the field types from the edited highlight manager.
void wxRichTextFieldTypeSpecialObject::UpdateFromHighlightDefinitions(wxRichTextSymbolHighlightManager& highlights,
    wxRichTextSpecialObjectTemplates& objTemplates)
{
    size_t i;
    for (i = 0; i < objTemplates.GetCount(); i ++)
    {
        wxRichTextSpecialObjectTemplate& templ = objTemplates.GetObjectTemplate(i);
        if (templ.GetFieldType() && templ.CanEditHighlighting())
        {
            int idx = highlights.FindHighlightDefinition(templ.GetDisplayName());
            if (idx != wxNOT_FOUND)
            {
                wxRichTextSymbolHighlightDefinition* def = highlights.GetHighlightDefinition(idx);
                if (def)
                {
                    // Ensure we can't wrongly change virtual attributes for this object
                    def->SetCanModifyVirtualAttributes(false);
                    def->SetContentAttrEnabled(templ.CanHighlightContent(NULL));

                    int displayMode = GetDisplayMode();
                    if ((displayMode == DisplayMode_Icon) && !templ.GetFieldType()->GetBitmap().IsOk())
                        displayMode = DisplayMode_NameAndValue;

                    if (displayMode == DisplayMode_Icon)
                        templ.GetFieldType()->SetDisplayStyle(wxRICHTEXT_FIELD_STYLE_NO_BORDER);
                    else
                        templ.GetFieldType()->SetDisplayStyle(wxRICHTEXT_FIELD_STYLE_RECTANGLE);

                    templ.GetFieldType()->SetFieldAttributes(def->GetAttr());
                    templ.GetFieldType()->SetCustomObjectLabel(def->GetReplacementSymbol());

                    templ.SetContentAttr(def->GetContentAttr());
                }
            }
        }
    }
}

#endif
    // wxUSE_RICHTEXT_FIELDS

IMPLEMENT_CLASS(wxRichTextBufferObjectInfo, wxObject)

wxRichTextBufferObjectInfo::wxRichTextBufferObjectInfo(wxRichTextObject* obj, wxRichTextBuffer* buffer)
{
    wxRichTextSpecialObject specialObject(obj);
    CopyFrom(specialObject);
    if (buffer)
        CopyToBuffer(* buffer);
}

void wxRichTextBufferObjectInfo::Copy(const wxRichTextBufferObjectInfo& info)
{
    m_paragraphs.wxRichTextCompositeObject::Copy(info.m_paragraphs);
    m_version = info.m_version;
}

void wxRichTextBufferObjectInfo::Init()
{
    m_version = 0;
}

// Convert to hex
wxString wxRichTextBufferObjectInfo::ParagraphsToHexString() const
{
    wxRichTextBuffer buffer;
    buffer.wxRichTextCompositeObject::Copy(m_paragraphs);
    wxString str;

    if (wxRichTextSaveBufferToXMLString(buffer, str))
    {
        wxString hexStr = wxRichTextStringToHex4(str);
        return hexStr;
    }
    else
        return wxEmptyString;
}

// Convert from hex
bool wxRichTextBufferObjectInfo::HexStringToParagraphs(const wxString& hexStr)
{
    if (hexStr.IsEmpty())
        return false;

    wxString str;
    if (m_version > 0)
        str = wxRichTextHexToString4(hexStr);
    else
        str = wxRichTextHexToString(hexStr);

#if 0
    wxString tmpFile = FileUtilities::GetTempDirectory() + wxFILE_SEP_PATH + wxT("jutohlog.txt");
    FileUtilities::WriteText(tmpFile, str);
#endif

    wxStringInputStream inputStream(str);

    wxRichTextBuffer buffer;
    wxRichTextXMLHandler handler;
    if (handler.LoadFile(& buffer, inputStream))
    {
        m_paragraphs.DeleteChildren();
        m_paragraphs.Copy(buffer);
    }

    return true;
}

// Copy to buffer
bool wxRichTextBufferObjectInfo::CopyToBuffer(wxRichTextBuffer& buffer)
{
    buffer.wxRichTextCompositeObject::Copy(GetParagraphs());
    return true;
}

// Copy from buffer
bool wxRichTextBufferObjectInfo::CopyFromBuffer(wxRichTextBuffer& buffer)
{
    GetParagraphs().Copy(buffer);
    return true;
}

void wxRichTextBufferObjectInfo::CopyTo(wxRichTextSpecialObject& obj) const
{
    wxString content = ParagraphsToHexString();
    obj.SetProperty(wxT("Content"), content);
    obj.SetProperty(wxT("Version"), wxString::Format(wxT("%d"), wxRICHTEXT_FOOTNOTE_VERSION));
}

void wxRichTextBufferObjectInfo::CopyFrom(const wxRichTextSpecialObject& obj)
{
    wxString content = obj.GetProperty(wxT("Content"));
    SetVersion((int) obj.GetPropertyLong(wxT("Version")));
    m_paragraphs.Clear();
    HexStringToParagraphs(content);
}

bool wxRichTextBufferObjectInfo::operator ==(const wxRichTextBufferObjectInfo& info) const
{
    wxString content1 = ParagraphsToHexString();
    wxString content2 = info.ParagraphsToHexString();
    return (content1 == content2 && m_version == info.m_version);
}
