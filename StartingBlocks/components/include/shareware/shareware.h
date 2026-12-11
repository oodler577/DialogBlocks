/////////////////////////////////////////////////////////////////////////////
// Name:        shareware.h
// Purpose:     Shareware helper class
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-23
// RCS-ID:      $Id: shareware.h,v 1.6 2007/01/16 01:49:58 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WX_SHAREWARE_H_
#define _WX_SHAREWARE_H_

#include "wx/object.h"
#include "wx/datetime.h"
#include "wx/valtext.h"

// Number of times used until we start nagging
#define wxSHAREWARE_DEFAULT_NAG_THRESHOLD 20

// Time between nags in seconds
// 10 minutes by default
#define wxSHAREWARE_DEFAULT_NAG_INTERVAL (60 * 10)

// Base edition symbol
#define wxEDITION_BASE  -1

// Reasons for feature unavailability
#define wxFEATURE_AVAILABILITY_NEED_HIGHER  1
#define wxFEATURE_AVAILABILITY_EXPIRED      2
#define wxFEATURE_AVAILABILITY_DISABLED     3
#define wxFEATURE_AVAILABILITY_OK           10

/*!
 * wxFeature defines data about a feature
 */

class wxFeature: public wxObject
{
    DECLARE_CLASS(wxFeature)
public:

    wxFeature(int featureId, int editionId, const wxString& name, const wxString& description)
    {
        m_featureId = featureId; m_editionId = editionId; m_name = name;
        m_description = description; m_expires = false; m_revertToEdition = wxEDITION_BASE;
        m_enabled = true; m_testingFeature = false;
    }

    void SetId(int featureId) { m_featureId = featureId; }
    int GetId() const { return m_featureId; }

    void SetEditionId(int editionId) { m_editionId = editionId; }
    int GetEditionId() const { return m_editionId; }

    // A feature is by default enabled (so long as other criteria are met)
    // but we may wish to disable it, for example waiting to enable it after
    // a certain release. A disabled feature will return false from IsFeatureAvailable,
    // allowing code to not have to worry about whether the feature is not
    // available due to being in specific version, or whether it's simply not
    // yet enabled.
    void Enable(bool enabled) { m_enabled = enabled; }
    bool IsEnabled() const { return m_enabled; }

    // Can set a feature to be in testing mode, regardless of registration level,
    // to give user flexibility in trying out features.
    void SetTestingFeature(bool b) { m_testingFeature = b; }
    bool IsTestingFeature() const { return m_testingFeature; }

    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    void SetDescription(const wxString& descr) { m_description = descr; }
    const wxString& GetDescription() const { return m_description; }

    void AddSupportedEdition(int edition) { m_supportedEditions.Add(edition); }
    void AddExcludedEdition(int edition) { m_excludedEditions.Add(edition); }

    wxArrayInt& GetSupportedEditions() { return m_supportedEditions; }
    wxArrayInt& GetExcludedEditions() { return m_excludedEditions; }

    /// Set the expiry date when the feature reverts to a particular
    /// edition only (if wxEDITION_BASE, unavailable)
    void SetExpiry(const wxDateTime& date, int revertToEdition = wxEDITION_BASE) { m_expires = true; m_expiryDate = date; m_revertToEdition = revertToEdition; }
    bool CanExpire() const { return m_expires; }

    const wxDateTime& GetExpiry() const { return m_expiryDate; }
    int GetRevertToEdition() const { return m_revertToEdition; }

    int             m_featureId;
    int             m_editionId;
    wxString        m_name;
    wxString        m_description;
    wxArrayInt      m_supportedEditions;
    wxArrayInt      m_excludedEditions;
    wxDateTime      m_expiryDate; // this feature can expire
    bool            m_expires;
    bool            m_enabled;
    bool            m_testingFeature; // testing out a feature
    int             m_revertToEdition;
};

/*!
 * wxEdition defines data about an edition
 */

class wxEdition: public wxObject
{
    DECLARE_CLASS(wxEdition)
public:

    wxEdition(int editionId, int baseEditionId, const wxString& name, const wxString& programName, const wxString& keyString, const wxString& description)
    {
        m_editionId = editionId; m_baseEditionId = baseEditionId; m_name = name; m_programName = programName; m_keyString = keyString; m_description = description;
        m_enabled = true; m_equivalentEdition = -1;
        m_oldEdition = false;
    }

    void SetId(int editionId) { m_editionId = editionId; }
    int GetId() const { return m_editionId; }

    // An edition is by default enabled but we may wish to disable it, for example waiting to
    // enable it after a certain release. Disabling an edition merely removes it
    // from any visible description, but it remains active in terms of enabling
    // registration and finding applicable features.
    void Enable(bool enabled) { m_enabled = enabled; }
    bool IsEnabled() const { return m_enabled; }

    void SetBaseEditionId(int editionId) { m_baseEditionId = editionId; }
    int GetBaseEditionId() const { return m_baseEditionId; }

    // If an edition has an equivalent, it means that even though the registration
    // matched this edition, the equivalent edition should be used, because
    // (for example) the program is not ready to enable this edition, even though
    // when it is, users who have registered recently should automatically have
    // this edition and the extra features.
    void SetEquivalentEdition(int equivalentEdition) { m_equivalentEdition = equivalentEdition; }
    int GetEquivalentEdition() const { return m_equivalentEdition; }

    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    // Name that should be displayed for this program, e.g. DialogBlocks
    // Two editions may have different names, but the same program name, because
    // the single and bundle editions are different, but a single program
    // has the same features and should not refer to other components of the bundle.
    void SetProgramName(const wxString& name) { m_programName = name; }
    const wxString& GetProgramName() const { return m_programName; }

    void SetKeyString(const wxString& keyString) { m_keyString = keyString; }
    const wxString& GetKeyString() const { return m_keyString; }

    void SetDescription(const wxString& descr) { m_description = descr; }
    const wxString& GetDescription() const { return m_description; }

    bool IsOldEdition() const { return m_oldEdition; }
    void SetOldEdition(bool oldEdition) { m_oldEdition = oldEdition; }

    void SetUpgradeMessage(const wxString& msg) { m_upgradeMessage = msg; }
    const wxString& GetUpgradeMessage() const { return m_upgradeMessage; }

    int             m_editionId;
    int             m_baseEditionId;
    int             m_equivalentEdition;
    bool            m_enabled;
    bool            m_oldEdition;
    wxString        m_name;         // Name uniquely identifying the edition (e.g. DialogBlocks and HelpBlocks Bundle)
    wxString        m_programName;  // Name that can be displayed for _this_ program (e.g. DialogBlocks)
    wxString        m_upgradeMessage;
    wxString        m_keyString;
    wxString        m_description;
};


/*!
 * wxShareware defines functionality for shareware administration.
 */

class wxShareware: public wxObject
{
    DECLARE_CLASS(wxShareware)
public:

    // Constructor.
    wxShareware();

    // Destructor.
    ~wxShareware();

// Accessors

    /// Return the nag interval in seconds
    long GetNagInterval() const { return m_nagInterval; }

    /// Set the nag interval in seconds
    void SetNagInterval(long interval) { m_nagInterval = interval; }

    /// Return the nag threshold in number of times run
    long GetNagThreshold() const { return m_nagThreshold; }

    /// Set the nag interval in seconds
    void SetNagThreshold(int threshold) { m_nagThreshold = threshold; }

    /// Return the number of times used
    long GetUseCount() const { return m_useCount; }

    /// Set the number of times used
    void SetUseCount(int useCount) { m_useCount = useCount; }

    /// Return TRUE if is registered
    bool IsRegistered() const { return m_registered; }

    /// Set registered or not
    void SetRegistered(bool reg) { m_registered = reg; }

    /// Return TRUE if is registered
    bool IsPreregistered() const { return m_preregistered; }

    /// Set preregistered or not
    void SetPreregistered(bool prereg) { m_preregistered = prereg; }

    /// Set level of registration. 0 is unregistered.
    void SetRegistrationLevel(int level) { m_level = level; }

    /// Get level of registration
    int GetRegistrationLevel() const { return m_level ; }

    /// Can expire?
    bool GetExpire() const { return m_expire; }

    /// Expiry date?
    wxDateTime GetExpiryDate() const { return m_expiryDate; }

    /// Return TRUE if is registered
    void SetExpire(bool expire, const wxDateTime& date = wxDateTime())
    { m_expire = expire; m_expiryDate = date; }

    /// Set the user name (also set in Register)
    void SetUserName(const wxString& name) { m_userName = name; }

    /// Get the user name
    const wxString& GetUserName() const { return m_userName; }

// Operations

    /// Check if the key and user name match.
    bool MatchKey(const wxString& appString, const wxString& userName, const wxString& key);

    /// Old generation method
    wxString GenRegistrationKeyOriginal(const wxString& name, const wxString& uniqueString);

    /// Generate a registration key.
    wxString GenRegistrationKey(const wxString& name, const wxString& uniqueString, wxMBConv& conv);

    /// Try registering
    bool Register(const wxString& appString, const wxString& userName, const wxString& regKey);

    /// Should we nag?f
    bool ShouldNag();

    /// Read user name and key from file
    bool ReadFromFile(const wxString& filename, wxString& userName, wxString& key);

// New features

    wxList& GetFeatures() { return m_features; }
    wxList& GetEditions() { return m_editions; }

    wxFeature* AddFeature(int featureId, int editionId, const wxString& name, const wxString& description = wxEmptyString);
    wxEdition* AddEdition(int editionId, int baseEditionId, const wxString& name, const wxString& programName, const wxString& keyString, const wxString& description = wxEmptyString);

    wxFeature* GetFeature(int featureId) const;
    wxFeature* FindFeatureByName(const wxString& name) const;
    wxEdition* GetEdition(int editionId) const;

    void Clear();

    /// Is this feature available?
    bool IsFeatureAvailable(int featureId, int* reason = NULL, bool includingIfTest = true) const;

    /// Is this feature enabled?
    bool IsFeatureEnabled(int featureId) const;

    /// Are any features in try-out mode?
    bool TestingFeatures() const;

    /// Are there any features not covered by the current registration level?
    bool HasNewFeaturesToBuy() const;

    /// Has the program expired?
    bool HasExpired() const;

    /// If the feature is not available, notify the user why.
    /// featureInfo gives extra information about why the feature isn't available
    /// in this instance (e.g. max number of documents reached).
    bool IsFeatureAvailableNotify(int featureId, const wxString& featureInfo = wxEmptyString, wxWindow* window = NULL) const;

    /// Notify the user why the feature is not available
    bool NotifyFeatureUnavailability(int featureId, int reason, const wxString& featureInfo = wxEmptyString, wxWindow* window = NULL) const;

    /// Register, trying all editions
    bool Register(const wxString& userName, const wxString& key);

    /// Select a particular edition and set it (for testing purposes)
    bool SelectEdition(wxWindow* parent);

    /// Show an HTML dialog with the editions and features
    bool Describe(wxWindow* parent);

    /// Get HTML for editions
    wxString GetHtmlEditions();

    /// Get HTML for features
    wxString GetHtmlFeatures();

    /// Get HTML for features listed according to each edition
    wxString GetHtmlFeaturesByEdition();

    /// Get current edition name
    wxString GetCurrentEditionName() const;

    /// Get current edition program name (suitable for showing in a titlebar)
    wxString GetCurrentEditionProgramName() const;

protected:

    // Time in seconds when last nagged
    long                    m_timeLastNagged;

    // Nag interval
    long                    m_nagInterval;

    // Threshold for number of times used before nagging starts
    int                     m_nagThreshold;

    // Number of times used
    int                     m_useCount;

    // Is registered?
    bool                    m_registered;

    // What is the registration level?
    int                     m_level;

    // Can we expire this beta?
    bool                    m_expire;

    // Expiry date
    wxDateTime              m_expiryDate;

    // Pregistered
    bool                    m_preregistered;

/*
    // Registration key
    wxString                m_key;
*/

    // User name
    wxString                m_userName;

// New features

    wxList                  m_features;
    wxList                  m_editions;
};

#define wxFILTER_NONE           0x0000
#define wxFILTER_ASCII          0x0001
#define wxFILTER_ALPHA          0x0002
#define wxFILTER_ALPHANUMERIC   0x0004
#define wxFILTER_NUMERIC        0x0008
#define wxFILTER_INCLUDE_LIST   0x0010
#define wxFILTER_EXCLUDE_LIST   0x0020
#define wxFILTER_INCLUDE_CHAR_LIST 0x0040
#define wxFILTER_EXCLUDE_CHAR_LIST 0x0080

class wxSharewareKeyValidator: public wxValidator
{
DECLARE_DYNAMIC_CLASS(wxSharewareKeyValidator)
public:

    wxSharewareKeyValidator(wxString *val = 0, int groupCount = 3, int digitsPerGroup = 8);
    wxSharewareKeyValidator(const wxSharewareKeyValidator& val);

    virtual ~wxSharewareKeyValidator(){}

    // Make a clone of this validator (or return NULL) - currently necessary
    // if you're passing a reference to a validator.
    // Another possibility is to always pass a pointer to a new validator
    // (so the calling code can use a copy constructor of the relevant class).
    virtual wxObject *Clone() const { return new wxSharewareKeyValidator(*this); }
    bool Copy(const wxSharewareKeyValidator& val);

    // Called when the value in the window must be validated.
    // This function can pop up an error message.
    virtual bool Validate(wxWindow *parent);

    // Called to transfer data to the window
    virtual bool TransferToWindow();

    // Called to transfer data from the window
    virtual bool TransferFromWindow();

#if 0
    // ACCESSORS
    inline long GetStyle() const { return m_validatorStyle; }
    inline void SetStyle(long style) { m_validatorStyle = style; }
#endif

    // Filter keystrokes
    void OnChar(wxKeyEvent& event);

DECLARE_EVENT_TABLE()

protected:
    // long            m_validatorStyle;
    wxString *      m_stringValue;
    int             m_groupCount;
    int             m_digitsPerGroup;

    bool CheckValidator() const
    {
        wxCHECK_MSG( m_validatorWindow, false,
                     _T("No window associated with validator") );
        wxCHECK_MSG( m_validatorWindow->IsKindOf(CLASSINFO(wxTextCtrl)), false,
                     _T("wxSharewareKeyValidator is only for wxTextCtrl's") );

        return true;
    }

private:
// Cannot use
//  DECLARE_NO_COPY_CLASS(wxTextValidator)
// because copy constructor is explicitly declared above;
// but no copy assignment operator is defined, so declare
// it private to prevent the compiler from defining it:
    wxSharewareKeyValidator& operator=(const wxSharewareKeyValidator&);
};

#endif
 // _WX_SHAREWARE_H_

