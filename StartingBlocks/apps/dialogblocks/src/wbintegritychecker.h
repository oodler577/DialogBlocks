/////////////////////////////////////////////////////////////////////////////
// Name:        wbintegritychecker.h
// Purpose:     Checker for project problems
// Author:      Julian Smart
// Modified by:
// Created:     2007-06-01
// RCS-ID:      $Id: wbintegritychecker.h,v 1.6 2008/01/18 13:11:22 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WB_INTEGRITYCHECKER_H_
#define _WB_INTEGRITYCHECKER_H_

#include "symbols.h"

#include "wx/dynarray.h"

class wbProxy;
class wbConfigDataDocument;

/*! The possible errors to be checked
 */

enum wbIntegrityErrorId {
    wbIntegrityErrorUnknown,

    // Errors
    wbIntegrityErrorIdentifierClash,
    wbIntegrityErrorStandardIdentifierClash,
    wbIntegrityErrorIdentifierOutOfRange,
    wbIntegrityErrorBadChildCount,      // too many splitter window children, or not enough

    // Warnings

    wbIntegrityErrorMissingHelp,
    wbIntegrityErrorMissingTooltip,
    wbIntegrityErrorEmptySizer,
    wbIntegrityErrorObsoleteStyle,
    wbIntegrityErrorStyleNotApplicable, // e.g. wrong wxWidgets version
    wbIntegrityErrorInconsistentStyle,  // e.g. two clashing styles
    wbIntegrityErrorMisplacedSizer,
    wbIntegrityErrorMissingValidator,
    wbIntegrityErrorEmptyMenu,
    wbIntegrityErrorEmptyToolBar,
    wbIntegrityErrorMissingFilename,
    wbIntegrityErrorAuiLayoutInterference,

    //  Configuration warnings
    wbIntegrityErrorInconsistentConfiguration,

    // Suggestions
    wbIntegrityErrorMissingSizer,       // e.g. for frame
    wbIntegrityErrorUsePropertySheetDialog, // use property sheet dialog instead of notebook inside a dialog
    wbIntegrityErrorUseStaticBoxSizer,
    wbIntegrityErrorUseRadioButtons,

    wbIntegrityErrorLastError

};

/*! The error categories. They are defined as bits so they can be combined and passed to functions
 * which may need to be told which ones to use.
 */

enum wbIntegrityErrorCategory {
    wbIntegrityCategoryUnknown =    0x00,
    wbIntegrityCategoryCritical =   0x01,
    wbIntegrityCategoryWarning  =   0x02,
    wbIntegrityCategorySuggestion = 0x04
};

/*
 * wbIntegrityErrorDefinition definition
 */

class wbIntegrityErrorDefinition: public wxObject
{
public:
    wbIntegrityErrorDefinition(wbIntegrityErrorId id, wbIntegrityErrorCategory category, const wxString& name, const wxString& description, const wxString& topic = wxEmptyString, bool enabled = true)
    { Init(); m_errorId = id; m_category = category; m_name = name; m_description = description; m_enabled = enabled; }

    wbIntegrityErrorDefinition() { Init(); }
    ~wbIntegrityErrorDefinition() {}

    void Init();

    void SetErrorId(wbIntegrityErrorId id) { m_errorId = id; }
    wbIntegrityErrorId GetErrorId() const { return m_errorId; }

    void SetErrorCategory(wbIntegrityErrorCategory category) { m_category = category; }
    wbIntegrityErrorCategory GetErrorCategory() const { return m_category; }

    void SetName(const wxString& name) { m_name = name; }
    const wxString& GetName() const { return m_name; }

    void SetDescription(const wxString& descr) { m_description = descr; }
    const wxString& GetDescription() const { return m_description; }

    void SetTopic(const wxString& topic) { m_topic = topic; }
    const wxString& GetTopic() const { return m_topic; }

    void SetEnabled(bool enable) { m_enabled = enable; }
    bool GetEnabled() const { return m_enabled; }

protected:
    wbIntegrityErrorId          m_errorId;
    wbIntegrityErrorCategory    m_category;
    wxString                    m_name;         // short descriptive name
    wxString                    m_description;  // HTML with some keywords e.g. %IDENTIFIER%
    wxString                    m_topic;        // Topic in manual
    bool                        m_enabled;      // whether user wants these checks
};

/*
 * wbIntegrityErrorInstance definition. This holds the information
 * for a particular error instance in the project.
 */

class wbIntegrityErrorInstance: public wxObject
{
public:
    wbIntegrityErrorInstance() { Init(); }
    wbIntegrityErrorInstance(const wbIntegrityErrorInstance& inst) { Copy(inst); }

    wbIntegrityErrorInstance(wbIntegrityErrorId id, wbProxy* proxy, wbProxy* referencedProxy = NULL)
    { Init(); m_errorId = id; m_proxy = proxy; m_referencedProxy = referencedProxy; }

    wbIntegrityErrorInstance(wbIntegrityErrorId id, wbConfigDataDocument* doc)
    { Init(); m_errorId = id; m_configuration = doc; }

    ~wbIntegrityErrorInstance() {}

    void Copy(const wbIntegrityErrorInstance& inst);
    void operator= (const wbIntegrityErrorInstance& inst);
    bool operator== (const wbIntegrityErrorInstance& inst) const;

    void Init();

    void SetErrorId(wbIntegrityErrorId id) { m_errorId = id; }
    wbIntegrityErrorId GetErrorId() const { return m_errorId; }

    void SetExtraDescription(const wxString& descr) { m_extraDescription = descr; }
    const wxString& GetExtraDescription() const { return m_extraDescription; }

    void SetProxy(wbProxy* proxy) { m_proxy = proxy; }
    wbProxy* GetProxy() const { return m_proxy; }

    void SetReferencedProxy(wbProxy* proxy) { m_referencedProxy = proxy; }
    wbProxy* GetReferencedProxy() const { return m_referencedProxy; }

    void SetConfiguration(wbConfigDataDocument* doc) { m_configuration = doc; }
    wbConfigDataDocument* GetConfiguration() const { return m_configuration; }

    void Show(bool show) { m_show = show; }
    bool IsShown() const { return m_show; }

protected:
    wbIntegrityErrorId  m_errorId;
    wbProxy*            m_proxy;            // Proxy in question
    wbProxy*            m_referencedProxy;  // Top-level proxy
    wbConfigDataDocument* m_configuration;  // Build configuration
    wxString            m_extraDescription; // Optional extra HTML description
    bool                m_show;             // Show in list, or not
};

WX_DECLARE_OBJARRAY(wbIntegrityErrorInstance, wbIntegrityErrorInstanceArray);

/*
 * wbIntegrityChecker manages integrity checks
 */

// Options

#define wbINTEGRITY_CHECKER_CHECK_ERRORS            0x0001
#define wbINTEGRITY_CHECKER_CHECK_WARNINGS          0x0002
#define wbINTEGRITY_CHECKER_CHECK_SUGGESTIONS       0x0004

#define wbINTEGRITY_CHECKER_GLOBAL                  0x0008
#define wbINTEGRITY_CHECKER_THIS_ELEMENT            0x0010
#define wbINTEGRITY_CHECKER_AUTOCHECK               0x0020
#define wbINTEGRITY_CHECKER_CHECK_CONFIGURATIONS    0x0040

class wbIntegrityChecker: public wxObject
{
public:
    wbIntegrityChecker() { Init(); }
    ~wbIntegrityChecker() { Clear(); }

    void Init();

    void Clear();

    /// Add standard permutations to the given list
    void InitErrors();

    /// Get error definitions
    wxList& GetErrors() { return m_definitions; }

    /// Get number of error definitions
    size_t GetCount() const { return m_definitions.GetCount(); }

    /// Add error definition
    wbIntegrityErrorDefinition *AddErrorDefinition(wbIntegrityErrorDefinition *errDef);
    wbIntegrityErrorDefinition *AddErrorDefinition(wbIntegrityErrorId id, wbIntegrityErrorCategory category, const wxString& name, const wxString& description = wxEmptyString, const wxString& topic = wxEmptyString, bool enabled = true)
    {
        return AddErrorDefinition(new wbIntegrityErrorDefinition(id, category, name, description, topic, enabled));
    }

    /// Get error definition
    wbIntegrityErrorDefinition * GetErrorDefinition(size_t i) const { return (wbIntegrityErrorDefinition*) m_definitions.Item(i)->GetData(); }

    /// Find error definition
    wbIntegrityErrorDefinition * FindErrorDefinition(wbIntegrityErrorId errorId) const;

    /// Create fast index
    void CreateIndex();

    /// Should we check for this?
    bool CheckFor(wbIntegrityErrorId errorId) const;

    /// Load user settings
    bool LoadFile();
    bool LoadFile(const wxString& filename);

    /// Save user settings
    bool SaveFile();
    bool SaveFile(const wxString& filename);

    void SetOptions(int options) { m_options = options; }
    int GetOptions() const { return m_options; }

    /// Management of actual errors

    /// Get errors
    wbIntegrityErrorInstanceArray& GetCurrentErrors() { return m_currentErrors; }

    /// Remove any errors that contain the given element, so we don't have dangling pointers
    void RemoveErrorsContainingElement(wbProxy* proxy);

    /// Remove any errors that contain the given config
    void RemoveErrorsContainingConfiguration(wbConfigDataDocument* doc);

    /// Remove any errors that correspond to the error id
    void RemoveErrorsMatchingId(wbIntegrityErrorId id);

    /// Disable all styles for proxies associated with the errors matching the given error type
    bool DisableStyles(wbIntegrityErrorId id, const wxString& style);

    /// Clear all errors
    void ClearErrors();

    /// Do checking
    bool Check(wbProxy* proxy, wbIntegrityErrorInstanceArray& errors);
    bool Check();

    /// Check only if auto-check is on
    bool AutoCheck();

    bool CheckConfigurations(wbIntegrityErrorInstanceArray& errors);
    bool CheckGeneralIssues(wbIntegrityErrorInstanceArray& errors);

    /// Show the errors in the list control, or a blank message if we're simply clearing errors
    bool ShowErrors(bool blank = false);

    /// Show the description for this item, or clear it if -1
    void ShowErrorDescription(int item);

    /// Get the text to show in the list control
    wxString GetErrorItemText(const wbIntegrityErrorInstance& inst);

    /// Get the text to show in the description window
    wxString GetErrorDescriptionText(const wbIntegrityErrorInstance& inst);

    /// Go to item
    bool GoToItem(int item);

    /// Dialog root doc
    pmDocument* GetDialogRoot();

    /// Whether dirty (needs saving)
    void SetDirty(bool dirty) { m_dirty = dirty; }
    bool GetDirty() const { return m_dirty; }

// HELPER FUNCTIONS FOR ANALYSING STRUCTURE

    /// Get the windows in this dialog, optionally recursing deeper than the first one
    /// found.
    bool GetWindowsInElement(wbProxy* proxy, wxList& windows, bool lookInsideWindows = false);
    bool GetWindowsInElement1(wbProxy* proxy, wxList& windows, bool lookInsideWindows);

    /// Find a proxy by base class, optionally looking inside windows
    wbProxy* FindElementByBaseClass(wbProxy* proxy, const wxString& baseClassName, bool lookInsideWindows = false);
    wbProxy* FindElementByBaseClass1(wbProxy* proxy, const wxString& baseClassName, bool lookInsideWindows);

protected:
    wxList  m_definitions;
    int     m_options;
    bool    m_dirty;

    /// Current errors
    wbIntegrityErrorInstanceArray   m_currentErrors;

    /// Fast index by enum
    wbIntegrityErrorDefinition**    m_definitionIndex;
};

class wbSuppressIntegrityChecking
{
public:
    wbSuppressIntegrityChecking();
    ~wbSuppressIntegrityChecking();

    static void StartSuppressAutoCheck();
    static void EndSuppressAutoCheck();

    static int sm_oldAutoCheckValue;
};

#endif
    // _WB_INTEGRITYCHECKER_H_

