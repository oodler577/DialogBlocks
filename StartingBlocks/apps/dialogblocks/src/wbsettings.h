/////////////////////////////////////////////////////////////////////////////
// Name:        wbsettings.h
// Purpose:     DialogBlocks settings dialogs
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-20
// RCS-ID:      $Id: wbsettings.h,v 1.13 2007/10/30 07:04:54 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#ifndef _WBSETTINGS_H_
#define _WBSETTINGS_H_

#include "guide/pmprojman.h"
#include "guide/pmsymbols.h"
#include "guide/pmmodule.h"
#include "guide/pmsettings.h"
#include "symbols.h"

class wbDialogModuleClientData;
class wbDialogDocument;

/*!
 * Project settings page.
 */

class wbProjectSettingsPage: public pmSettingsPage
{
DECLARE_CLASS(wbProjectSettingsPage)
  public:
    wbProjectSettingsPage(wxWindow *parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    void CreateControls();

    void OnUpdateIfProjectPresent(wxUpdateUIEvent& event);
    void OnClearHistory(wxCommandEvent& event);
    void OnApplicationKind(wxCommandEvent& event);

    // Sets the application kind
    void SetApplicationKind(int i);

    wbDialogModuleClientData* GetProjectClientData();

    virtual bool TransferDataFromWindow();
    virtual bool TransferDataToWindow();

protected:
    bool            m_saveAsXML;
    bool            m_ignoreUpdates;
    wxComboBox*     m_applicationKindCtrl;

    DECLARE_EVENT_TABLE()
};

#define ID_PROJECT_USER_NAME          3003
#define ID_PROJECT_COPYRIGHT          3004
#define ID_PROJECT_STATIC             3005
#define ID_PROJECT_CLEAR_HISTORY      3006
#define ID_PROJECT_SAVE_AS_XML        3007
#define ID_PROJECT_SOURCE_ENCODING    3008
#define ID_PROJECT_PROJECT_ENCODING   3009
#define ID_PROJECT_XRC_ENCODING       3040
#define ID_PROJECT_TEXT_FILE_TYPE     3001
#define ID_PROJECT_INDENT_SIZE        3002
#define ID_PROJECT_USE_TABS           3028
#define ID_PROJECT_APP_KIND           3030

/*!
 * C++ code generations settings page.
 */

class wbCPPCodeGenerationSettingsPage: public pmSettingsPage
{
DECLARE_CLASS(wbCPPCodeGenerationSettingsPage)
  public:
    wbCPPCodeGenerationSettingsPage(wxWindow *parent, wxWindowID id = -1,
        const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
        long style = wxNO_BORDER|wxTAB_TRAVERSAL);

    void CreateControls();

    void OnUpdateIfProjectPresent(wxUpdateUIEvent& event);
    void OnUpdateIfDialogPresent(wxUpdateUIEvent& event);
    void OnUpdateIdPrefix(wxUpdateUIEvent& event);
    void OnUpdateUseIdPrefix(wxUpdateUIEvent& event);
    void OnUpdateIdSuffix(wxUpdateUIEvent& event);
    void OnUpdateUseIdSuffix(wxUpdateUIEvent& event);
    void OnUpdateReloadExternalSymbols(wxUpdateUIEvent& event);

    wbDialogModuleClientData* GetProjectClientData();
    wbDialogDocument* GetSelectedDialogDocument();

    virtual bool TransferDataFromWindow();

    void OnReassignIds(wxCommandEvent& event);
    void OnReassignIdsAndNames(wxCommandEvent& event);
    void OnReloadExternalSymbols(wxCommandEvent& event);
    void OnUseMemberVariableForIdName(wxCommandEvent& event);
    void OnCheckBoxModifyProject(wxCommandEvent& event);
protected:

    DECLARE_EVENT_TABLE()
};

#define ID_CODE_SETTINGS_TRANSLATE_STRINGS  3010
#define ID_CODE_SETTINGS_EXTRACT_STRINGS    3011
#define ID_CODE_SETTINGS_CONVERT_TO_XPM     3012
#define ID_CODE_SETTINGS_INLINE_IMAGES      3013
#define ID_CODE_SETTINGS_USE_HELP_TEXT_FOR_TOOLTIPS 3014
#define ID_CODE_SETTINGS_BASE_ID            3015
#define ID_CODE_SETTINGS_REASSIGN_IDS       3016
#define ID_CODE_SETTINGS_STATIC_PROJECT     3017
#define ID_CODE_SETTINGS_STATIC_DIALOG      3018
#define ID_CODE_SETTINGS_USE_TWO_STEP_CONSTRUCTION 3019
#define ID_CODE_SETTINGS_WX_VERSION         3020
#define ID_CODE_SETTINGS_USE_ID_PREFIX      3021
#define ID_CODE_SETTINGS_ID_PREFIX          3022
#define ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES 3023
#define ID_CODE_SETTINGS_EXTERNAL_SYMBOL_FILES_RELOAD 3024
#define ID_CODE_SETTINGS_REASSIGN_IDS_AND_NAMES 3025
#define ID_CODE_SETTINGS_ALWAYS_GENERATE_XRC 3026
#define ID_CODE_SETTINGS_USE_ENUMS          3027
#define ID_CODE_SETTINGS_USE_SIZER_PIXEL_COMPATIBILITY 3031
#define ID_CODE_SETTINGS_USE_MEMBER_VARIABLE_FOR_ID_NAME 3029
#define ID_CODE_SETTINGS_USE_ID_SUFFIX      3050
#define ID_CODE_SETTINGS_ID_SUFFIX          3051
#define ID_CODE_SETTINGS_MAKE_UNICODE_STRINGS 3052
#define ID_CODE_SETTINGS_USE_ID_NAME_FOR_NAME 3053
#define ID_CODE_SETTINGS_GENERATE_VIRTUAL_EVENTHANDLERS 3054
#define ID_CODE_SETTINGS_IMAGE_OPTION       3055

/*!
 * Accelerator configuration
 */

#if wbUSE_CONFIGURABLE_ACCELERATORS

class wxConfigBase;

class wbAccelerators: public wxObject
{
public:
    wbAccelerators() {}
    wbAccelerators(const wbAccelerators& accel) { Copy(accel); }

    /// Add initial accelerators
    void Init();

    void operator =(const wbAccelerators& accel) { Copy(accel); }

    void Copy(const wbAccelerators& accel) { m_names = accel.m_names; m_accels = accel.m_accels; }

    /// Load accels
    bool Load(const wxString& pathPrefix, wxConfigBase& config);
    bool Load(const wxString& pathPrefix, const wxString& filename);

    /// Save accels
    bool Save(const wxString& pathPrefix, wxConfigBase& config);
    bool Save(const wxString& pathPrefix, const wxString& filename);

    /// Add or set accel
    bool SetAccel(const wxString& name, const wxString& accel);

    /// Find accel
    bool GetAccel(const wxString& name, wxString& accel);

    /// Append accel to menu string, if name found
    wxString AppendAccel(const wxString& menuLabel, const wxString& name);

protected:

    wxArrayString   m_names;
    wxArrayString   m_accels;
};
#endif


#endif
  // _WBSETTINGS_H_

