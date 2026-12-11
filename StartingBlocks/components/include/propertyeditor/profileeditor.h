/////////////////////////////////////////////////////////////////////////////
// Name:        propertyeditor/profileeditor.h
// Purpose:     A higher-level profile editor based on wxPropertyEditor.
// Author:      Julian Smart
// Modified by:
// Created:     2015-08-12
// Copyright:   (c) Julian Smart, Anthemion Software
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _PROFILEEDITOR_H_
#define _PROFILEEDITOR_H_

#include "wx/dynarray.h"
#include "propertyeditor/propertyeditor.h"

class wxProfileDocument;
class wxProfileDocuments;

/*!
  @class wxProfileData

  The profile data.
 */

class wxProfileData: public wxPropertyEditorData
{
public:
    DECLARE_CLASS(wxProfileData)

    wxProfileData();
    wxProfileData(const wxProfileData& data) { Copy(data); }
    ~wxProfileData();

/// Overrideables

    void operator= (const wxProfileData& data) { Copy(data); }

    void Copy(const wxProfileData& data);
    
    // TODO: all these should go through wxProfileDocuments so we can override them.

    /// Apply the property.
    virtual bool ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh);

    /// Called when the new value is about to be applied to the property. The data still has
    /// the old values.
    virtual bool ApplyingProperty(wbProperty* property, const wxVariant& oldValue, const wxVariant& newValue);

    /// Can we edit this property?
    virtual bool CanEditProperty(wbProperty* prop);

    /// The default property
    virtual wxString GetDefaultProperty();

    /// Notification that the properties have been modified
    virtual void Modify();

/// New operations

    wxProfileDocuments* GetProfiles() const { return m_profiles; }
    void SetProfiles(wxProfileDocuments* profiles) { m_profiles = profiles; }

protected:
    wxProfileDocuments* m_profiles;
};

/*!
  @class wxProfileDocument

  Defines one build profile, specifying how to apply styles, and so on.

  */

class wxProfileDocument: public wxObject
{
    DECLARE_CLASS(wxProfileDocument)
public:

    wxProfileDocument() { Init(); }
    wxProfileDocument(const wxString& name, const wxString& descr) { Init(); m_name = name; m_description = descr; }
    wxProfileDocument(const wxProfileDocument& profile) { Copy(profile); }
    ~wxProfileDocument();

    void Init();

    void Copy(const wxProfileDocument& profile);
    void operator=(const wxProfileDocument& profile) { Copy(profile); }
    bool operator==(const wxProfileDocument& profile) const;

    const wxString& GetName() const { return m_name; }
    void SetName(const wxString& name) { m_name = name; }

    const wxString& GetDescription() const { return m_description; }
    void SetDescription(const wxString& descr) { m_description = descr; }

    void SetData(const wxProfileData& data) { m_data = data; }
    wxProfileData& GetData() { return m_data; }
    const wxProfileData& GetData() const { return m_data; }

    /// Add an item
    wbProperty* Add(const wxString& descr, const wxVariant& var, const wxString& editor = wxEmptyString,
        const wxString& groupName = wxEmptyString, const wxString& exclusivityGroupName = wxEmptyString);
    wbProperty* Add(const wxString& descr, const wxVariant& var, const wxString& editor,
        const wxArrayString& choices);
    
    /// Accessors
    bool GetValueBool(const wxString& name) const;
    wxString GetValueString(const wxString& name) const;
    long GetValueLong(const wxString& name) const;

    void SetValue(const wxString& name, bool b);
    void SetValue(const wxString& name, const wxString& value);
    void SetValue(const wxString& name, long i);

    wbProperty* FindProperty(const wxString& name) const;

public:

    wxString            m_name;
    wxString            m_description;
    wxProfileData       m_data;
};

WX_DEFINE_ARRAY_PTR(wxProfileDocument*, wxProfileDocumentPtrArray);

WX_DECLARE_OBJARRAY(wxProfileDocument, wxProfileDocumentArray);

/*!
  @class wxProfileDocuments

  Defines a set of profiles.

  */

class wxProfileDocuments: public wxObject
{
    DECLARE_CLASS(wxProfileDocuments)
public:

    wxProfileDocuments() { Init(); }
    wxProfileDocuments(const wxProfileDocuments& profile) { Copy(profile); }
    ~wxProfileDocuments();

    void Init();

    void Clear();

    void Copy(const wxProfileDocuments& profiles);
    void operator=(const wxProfileDocuments& profiles) { Copy(profiles); }
    bool operator==(const wxProfileDocuments& profiles) const;

    /// Find a profile
    wxProfileDocument* FindProfile(const wxString& name) const;
    int FindProfileIndex(const wxString& name) const;

    /// Save profiles
    bool Save(wxOutputStream& stream);
    bool Save(const wxString& filename);

    /// Load profiles
    bool Load(wxInputStream& stream);
    bool Load(const wxString& filename);

    /// Get a profile
    wxProfileDocument* GetProfile(size_t i);
    wxProfileDocument* GetProfile(size_t i) const;

    /// Add a profile
    wxProfileDocument& Add(const wxProfileDocument& profile);

    /// Delete a profile
    bool Delete(size_t i);

    /// Get profile count
    size_t GetCount() const { return m_profiles.GetCount(); }

// Virtual functions to be overridden

    /// Add default profiles
    virtual bool AddDefaultProfile() { return false; }

    /// Apply the property.
    virtual bool ApplyProperty(wxProfileData& data, wbProperty* property, const wxVariant& oldValue, bool refresh) { return true; }

    /// Called when the new value is about to be applied to the property. The data still has
    /// the old values.
    virtual bool ApplyingProperty(wxProfileData& data, wbProperty* property, const wxVariant& oldValue, const wxVariant& newValue) { return true; }

    /// Can we edit this property?
    virtual bool CanEditProperty(wxProfileData& data, wbProperty* prop) { return true; }

    /// The default property
    virtual wxString GetDefaultProperty(wxProfileData& data) { return wxEmptyString; }

    /// Notification that the properties have been modified
    virtual void Modify(wxProfileData& data) {};

    /// Notification that a whole profile, or the profiles set, has been modified
    virtual void ModifyProfile(wxProfileDocument* doc) {};

    /// Updates choices for the profile, based on other current values. This is
    /// called 
    virtual bool UpdateOptions(wxProfileDocument* doc) { return true; }
    
    /// Override to add choices to properties after another property is edited.
    virtual bool ProvidePropertyChoices(wxProfileDocument* doc, const wxString& name, wxArrayString& choices) { return false; }
    
    /// Get available template variants, or none.
    virtual bool GetProfileVariantNames(wxArrayString& names) { return true; }

    /// Apply initial properties for this format.
    virtual bool ApplyInitialProfileProperties(wxProfileDocument* doc, const wxString& formatName) { return true; }
    
    /// Create initial properties.
    virtual bool CreateProfileProperties(wxProfileDocument* doc) { return true; }

// Accessors

    const wxProfileDocumentArray& GetProfiles() const { return m_profiles; }
    wxProfileDocumentArray& GetProfiles() { return m_profiles; }
    
    wxArrayString GetProfileNames() const;

protected:
    wxProfileDocumentArray   m_profiles;
};

#endif
    // _PROFILEEDITOR_H_
