/////////////////////////////////////////////////////////////////////////////
// Name:        propertystore.h
// Purpose:     A class for storing and editing general variant-based properties
// Author:      Julian Smart
// Modified by:
// Created:     2007-07-10
// RCS-ID:      $Id: propertystore.h,v 1.1 2007/07/10 02:25:15 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_PROPERTYSTORE_H_
#define _WB_PROPERTYSTORE_H_

#include "wx/fileconf.h"
#include "propertyeditor/propertyeditor.h"
// For pmVariantArray
#include "guide/pmdocview.h"

class wxGeneralPurposeStringHashMap;

/*!
 * Class for storing properties
 */

class wbPropertyStore: public wxObject
{
public:
    DECLARE_CLASS(wbPropertyStore)

    wbPropertyStore();
    wbPropertyStore(const wbPropertyStore& store) { Copy(store); }
    ~wbPropertyStore();

    /// Clear store
    void Clear();

    /// Init store
    void Init();

    /// Copy store
    void Copy(const wbPropertyStore& store);

    /// Assignment operator
    void operator= (const wbPropertyStore& store) { Copy(store); }

    /// Equality operator
    bool operator== (const wbPropertyStore& store) ;

    /// Add property
    bool AddProperty(wbProperty* property);

    /// Remove property
    bool RemoveProperty(const wxString& name);

    /// Set property
    bool SetProperty(const wxString& name, const wxString& value);
    bool SetProperty(const wxVariant& variant);

    /// Has property
    bool HasProperty(const wxString& name) const;

    /// Get string property
    wxString GetPropertyString(const wxString& name) const { return m_properties.FindPropertyValueString(name); }

    /// Get bool property
    bool GetPropertyBool(const wxString& name) const { return m_properties.FindPropertyValueBool(name); }

    /// Save properties
    bool Save(wxConfigBase& config);
    bool Save(const wxString& filename);

    /// Load properties
    bool Load(wxConfigBase& config, wxGeneralPurposeStringHashMap* oldToNewMapping = NULL);
    bool Load(const wxString& filename, wxGeneralPurposeStringHashMap* oldToNewMapping = NULL);

    /// Get count
    size_t GetCount() const { return m_properties.GetCount(); }

    /// Get variant for name
    wbProperty* GetProperty(const wxString& name) const ;

    /// Get properties
    wbProperties& GetProperties() { return m_properties; }
    const wbProperties& GetProperties() const { return m_properties; }
private:
    wbProperties  m_properties;
};

/*!
 * The data for the property editor.
 */

class wbPropertyStoreData: public wxPropertyEditorData
{
public:
    DECLARE_CLASS(wbPropertyStoreData)

    wbPropertyStoreData();
    ~wbPropertyStoreData();

/// Overrideables

    /// Apply the property.
    virtual bool ApplyProperty(wbProperty* property, const wxVariant& oldValue, bool refresh);

    /// Can we edit this property?
    virtual bool CanEditProperty(wbProperty* prop) ;

    /// The default property
    virtual wxString GetDefaultProperty() { return wxEmptyString; }

    /// Notification that the properties have been modified
    virtual void Modify() ;

/// New operations

    /// Transfer properties from document to this data
    void TransferFromStore(wbPropertyStore& store);

    /// Transfer properties from data to this document
    void TransferToStore(wbPropertyStore& store);

protected:
};

#endif
    // _WB_PROPERTYSTORE_H_

