/////////////////////////////////////////////////////////////////////////////
// Name:        shareware.cpp
// Purpose:     Shareware helper class
// Author:      Julian Smart
// Modified by:
// Created:     2003-04-23
// RCS-ID:      $Id: shareware.cpp,v 1.11 2007/12/21 08:40:49 anthemion Exp $
// Copyright:   (c) Julian Smart
// Licence:
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/timer.h"
#include "wx/choicdlg.h"
#include "wx/html/htmlwin.h"
#include "wx/ffile.h"
#include "wx/textfile.h"
#include "wx/tokenzr.h"

#include "shareware/md5.h"
#include "shareware/shareware.h"
#include "datautils/datautils.h"
#include "ctype.h"

/*!
 * wxShareware defines functionality for shareware administration.
 */

IMPLEMENT_CLASS(wxShareware, wxObject)
IMPLEMENT_CLASS(wxFeature, wxObject)
IMPLEMENT_CLASS(wxEdition, wxObject)

// Constructor.
wxShareware::wxShareware()
{
    m_nagInterval = wxSHAREWARE_DEFAULT_NAG_INTERVAL;
    m_nagThreshold = wxSHAREWARE_DEFAULT_NAG_THRESHOLD;
    m_timeLastNagged = wxGetLocalTime() - m_nagInterval;
    m_useCount = 0;
    m_registered = FALSE;
    m_preregistered = FALSE;
    m_expire = FALSE;
    m_level = 0;
}

// Destructor.
wxShareware::~wxShareware()
{
    Clear();
}

wxString wxShareware::GenRegistrationKeyOriginal(const wxString& name, const wxString& uniqueString)
{
    char str[512];
    wxCharBuffer nameBuf(name.mb_str());
    wxCharBuffer uniqueStrBuf(uniqueString.mb_str());
    const char* src = (const char*) nameBuf;
    char* dest = str;
    while (*src)
    {
        if (*src != ' ') *dest++ = tolower(*src);
        src++;
    }
    *dest = '\0';

    /* put any string you like here to make the key unique for your product */

    strcat(str, (const char*) uniqueStrBuf);

    wxString key;

	struct MD5Context md5c;
	unsigned char signature[16];
	MD5Init(&md5c);
	MD5Update(&md5c, (unsigned char*)str, strlen(str));
	MD5Final(signature, &md5c);
	for (int i = 0; i < 3; i++)
	{
		unsigned long value = 0;
		for (int j = 0; j < 4; j++)
		{
			value = (value << 8) + signature[4 * i + j];
		}
		if (i < 2)
		{
            wxString str;
            str.Printf(wxT("%08lX-"), value);
            key += str;
		}
		else
		{
            wxString str;
            str.Printf(wxT("%08lX"), value);
            key += str;
		}
	}
    return key;
}

wxString wxShareware::GenRegistrationKey(const wxString& name, const wxString& uniqueString, wxMBConv& conv)
{
    char str[512];

    wxCharBuffer nameBuf(name.mb_str(conv));
    wxCharBuffer uniqueStrBuf(uniqueString.mb_str());

    char* src = (char*) (const char*) nameBuf;

    if (!src)
        return wxEmptyString;

#if 0 // def __UNIX__
    char strSrc[512];
    if (& conv == & wxConvLibc)
    {
        size_t i;
        for (i = 0; i < name.Length(); i++)
            strSrc[i] = (char) name[i];
        strSrc[i] = 0;

        src = strSrc;
    }
#endif

    char* dest = str;
    while (*src)
    {
#if 0
        wxPrintf(wxT("%d\n"), (int) (unsigned char) *src);
#endif
        if (*src != ' ')
        {
            if (isascii(*src))
                *dest++ = tolower(*src);
            else
                *dest++ = *src;
        }
        src++;
    }
    *dest = '\0';

    /* put any string you like here to make the key unique for your product */

    strcat(str, (const char*) uniqueStrBuf);

    wxString key;

    struct MD5Context md5c;
    unsigned char signature[16];
    MD5Init(&md5c);
    MD5Update(&md5c, (unsigned char*)str, strlen(str));
    MD5Final(signature, &md5c);
    for (int i = 0; i < 3; i++)
    {
        unsigned long value = 0;
        for (int j = 0; j < 4; j++)
        {
            value = (value << 8) + signature[4 * i + j];
        }
        if (i < 2)
        {
            wxString str;
            str.Printf(wxT("%08lX-"), value);
            key += str;
        }
        else
        {
            wxString str;
            str.Printf(wxT("%08lX"), value);
            key += str;
        }
    }
    return key;
}

bool wxShareware::MatchKey(const wxString& appString, const wxString& userName, const wxString& key)
{
    if (key.IsEmpty())
        return FALSE;

#if 0
    wxPrintf(wxT("App string %s\n"), appString.c_str());
#endif

    // wxString genKeyOriginal = GenRegistrationKeyOriginal(userName, appString);

    wxString genKey = GenRegistrationKey(userName, appString, wxConvUTF8);

#if 0
    wxPrintf(wxT("UTF-8 key for %s: %s\n"), userName.c_str(), genKey.c_str());
#endif
    if (genKey.Lower() == key.Lower())
        return true;
    else
    {
        // genKey = GenRegistrationKey(userName, appString, wxConvLibc);
        genKey = GenRegistrationKey(userName, appString, wxConvISO8859_1);
#if 0
        wxPrintf(wxT("ASCII key for %s: %s\n"), userName.c_str(), genKey.c_str());
#endif
        if (genKey.Lower() == key.Lower())
            return true;
        else
            return false;
    }
}

// Show nag screen if appropriate
bool wxShareware::ShouldNag()
{
#ifdef __WXDEBUG__
    return FALSE;
#else
    if (IsRegistered())
        return FALSE;

    if (m_useCount< m_nagThreshold)
        return FALSE;

    if (wxGetLocalTime() < (m_timeLastNagged + m_nagInterval))
        return FALSE;

    m_timeLastNagged = wxGetLocalTime();

    return TRUE;
#endif
}

/// Read user name and key from file
bool wxShareware::ReadFromFile(const wxString& filename, wxString& userName, wxString& key)
{
    wxTextFile textFile;
    if (textFile.Open(filename))
    {
        if (textFile.GetLineCount() >= 1)
        {
            userName = textFile.GetLine(0);

            key = wxEmptyString;
            if (textFile.GetLineCount() >= 2)
                key = textFile.GetLine(1);

            if (key.IsEmpty())
            {
                // It may be a single line containing USERNAME,KEY
                wxString fullString = userName;
                wxArrayString separators;
                separators.Add(wxT("/"));
                separators.Add(wxT(","));
                separators.Add(wxT(":"));
                size_t i;
                for (i = 0; i < separators.GetCount(); i++)
                {
                    if (fullString.Find(separators[i]) != wxNOT_FOUND)
                    {
                        wxChar ch = separators[i][0];
                        userName = fullString.Before(ch);
                        key = fullString.After(ch);

                        userName.Trim(true);
                        userName.Trim(false);
                        key.Trim(true);
                        key.Trim(false);

                        break;
                    }
                }
            }

            if (!userName.IsEmpty() && !key.IsEmpty())
                return true;
            else
                return false;
        }
    }
    return false;
}

/// Try registering
bool wxShareware::Register(const wxString& appString, const wxString& userName, const wxString& regKey)
{
#if 0
    if (IsPreregistered() && !GetExpire())
    {
        m_registered = TRUE;
        m_userName = userName;
    }
    else
#endif
    if (GetExpire())
    {
        // Do expiration check
        wxDateTime now(wxDateTime::Now());
        if (now >= m_expiryDate)
            m_registered = MatchKey(appString, userName, regKey);
        else
            m_registered = TRUE;
    }
    else
        m_registered = MatchKey(appString, userName, regKey);

    if (m_registered)
        m_userName = userName;

    return m_registered;
}

/// Register, trying all editions. Go from highest to lowest so if the app string
/// is the same as the earlier edition, we find the latest edition.
bool wxShareware::Register(const wxString& userName, const wxString& key)
{
    wxObjectList::compatibility_iterator node = m_editions.GetLast();
    while (node)
    {
        wxEdition* e = (wxEdition*) node->GetData();

        if (!e->GetKeyString().IsEmpty())
        {
            if (e->IsOldEdition() && MatchKey(e->GetKeyString(), userName, key))
            {
                if (!e->GetUpgradeMessage().IsEmpty())
                {
                    wxLogError(e->GetUpgradeMessage());
                }
            }
            else if (Register(e->GetKeyString(), userName, key))
            {
                // We may not be ready to show this edition yet, so
                // make it look like a different edition has been registered.
                if (e->GetEquivalentEdition() != -1)
                    SetRegistrationLevel(e->GetEquivalentEdition());
                else
                    SetRegistrationLevel(e->GetId());
                return true;
            }
        }

        node = node->GetPrevious();
    }
    return false;
}

/// New features

wxFeature* wxShareware::AddFeature(int featureId, int editionId, const wxString& name, const wxString& description)
{
    wxFeature* f = new wxFeature(featureId, editionId, name, description);

    m_features.Append(f);
    return f;
}

wxEdition * wxShareware::AddEdition(int editionId, int baseEditionId, const wxString& name, const wxString& programName, const wxString& keyString, const wxString& description)
{
    wxEdition* e = new wxEdition(editionId, baseEditionId, name, programName, keyString, description);

    m_editions.Append(e);
    return e;
}

void wxShareware::Clear()
{
    m_features.DeleteContents(true);
    m_features.Clear();
    m_features.DeleteContents(false);

    m_editions.DeleteContents(true);
    m_editions.Clear();
    m_editions.DeleteContents(false);
}

/// Has the program expired?
bool wxShareware::HasExpired() const
{
    wxDateTime now = wxDateTime::Now();
    return GetExpire() && now >= GetExpiryDate();
}

wxFeature* wxShareware::GetFeature(int featureId) const
{
    wxObjectList::compatibility_iterator node = m_features.GetFirst();
    while (node)
    {
        wxFeature* f = (wxFeature*) node->GetData();
        if (f->GetId() == featureId)
            return f;
        node = node->GetNext();
    }
    return NULL;
}

wxFeature* wxShareware::FindFeatureByName(const wxString& name) const
{
    wxObjectList::compatibility_iterator node = m_features.GetFirst();
    while (node)
    {
        wxFeature* f = (wxFeature*) node->GetData();
        if (f->GetName() == name)
            return f;
        node = node->GetNext();
    }
    return NULL;
}

wxEdition* wxShareware::GetEdition(int editionId) const
{
    wxObjectList::compatibility_iterator node = m_editions.GetFirst();
    while (node)
    {
        wxEdition* e = (wxEdition*) node->GetData();
        if (e->GetId() == editionId)
            return e;
        node = node->GetNext();
    }
    return NULL;
}

bool wxShareware::IsFeatureAvailable(int featureId, int* reason, bool includingIfTest) const
{
    wxFeature* f = GetFeature(featureId);
    wxASSERT_MSG( f != NULL, wxString::Format(wxT("Could not find feature %d"), featureId));
    if (!f)
    {
        if (reason)
            *reason = wxFEATURE_AVAILABILITY_NEED_HIGHER;
        return false;
    }

    if (!f->IsEnabled())
    {
        if (reason)
            *reason = wxFEATURE_AVAILABILITY_DISABLED;
        return false;
    }

    if (includingIfTest && f->IsTestingFeature())
    {
        if (reason)
            *reason = wxFEATURE_AVAILABILITY_OK;
        return true;
    }

    // The edition the feature is available in
    int edition = f->GetEditionId();
    if (f->CanExpire())
    {
        wxDateTime now = wxDateTime::Now();
        if (now >= f->GetExpiry())
        {
            edition = f->GetRevertToEdition();
            if (edition == wxEDITION_BASE)
            {
                if (reason)
                    *reason = wxFEATURE_AVAILABILITY_EXPIRED;
                return false;
            }
        }
    }

    int currentLevel = GetRegistrationLevel();

    if (f->GetSupportedEditions().Index(currentLevel) != wxNOT_FOUND)
    {
        if (reason)
            *reason = wxFEATURE_AVAILABILITY_OK;
        return true;
    }

    if (f->GetExcludedEditions().Index(currentLevel) != wxNOT_FOUND)
    {
        if (reason)
            *reason = wxFEATURE_AVAILABILITY_NEED_HIGHER;
        return false;
    }

    // As a general rule, a feature available at this level should be available in all lower
    // levels.
    while (currentLevel != wxEDITION_BASE)
    {
        wxEdition* e = GetEdition(currentLevel);
        wxString name(f->GetName());
        wxASSERT_MSG( e != NULL, wxString::Format(wxT("Could not find edition for feature %s"), name.c_str()));

        if (e)
        {
            // TODO: do we also include the explicitly enumerated editions in
            // GetSupportedEditions/GetExcludedEditions? Let's see whether the
            // situation comes up.

            if (edition == currentLevel)
            {
                if (reason)
                    *reason = wxFEATURE_AVAILABILITY_OK;
                return true;
            }

            currentLevel = e->GetBaseEditionId();
        }
        else
            break;
    }

    if (reason)
        *reason = wxFEATURE_AVAILABILITY_NEED_HIGHER;
    return false;
}

/// If the feature is not available, notify the user why.
/// featureInfo gives extra information about why the feature isn't available
/// in this instance (e.g. max number of documents reached).
bool wxShareware::IsFeatureAvailableNotify(int featureId, const wxString& featureInfo, wxWindow* window) const
{
    int reason;
    if (!IsFeatureAvailable(featureId, & reason))
    {
        NotifyFeatureUnavailability(featureId, reason, featureInfo, window);
        return false;
    }
    else
        return true;
}

/// Notify the user why the feature is not available
bool wxShareware::NotifyFeatureUnavailability(int featureId, int WXUNUSED(reason), const wxString& featureInfo, wxWindow* window) const
{
    wxFeature* f = GetFeature(featureId);
    wxASSERT_MSG( f != NULL, wxString::Format(wxT("Could not find feature %d"), featureId));

    wxEdition* e = GetEdition(GetRegistrationLevel());
    wxASSERT_MSG( e != NULL, wxString::Format(wxT("Could not find edition")));

    wxString editionName;
    if (e)
        editionName = e->GetName();
    else
        editionName = _("this edition");

    wxString featureName;
    if (f)
        featureName = wxString(_("The feature \"")) << wxGetTranslation(f->GetName()) << wxT("\"");
    else
        featureName = _("This feature");

    wxString msg;
    msg.Printf(_("%s is not available in %s."), featureName.c_str(), editionName.c_str());
    msg << wxT("\n\n");

    if (!featureInfo.IsEmpty())
        msg << featureInfo << wxT("\n\n");

    if (f)
    {
        wxString neededEdition;
        wxEdition* e = GetEdition(f->GetEditionId());
        if (e)
        {
            msg << _("Please register ") << e->GetName() << wxT(" ") << _("or higher.");
        }
    }

    if (!window)
        window = wxTheApp->GetTopWindow();

    wxMessageBox(msg, _("Feature Unavailable"), wxOK|wxICON_INFORMATION, window);

    return true;
}

/// Is this feature enabled?
bool wxShareware::IsFeatureEnabled(int featureId) const
{
    wxFeature* f = GetFeature(featureId);
    if (f)
        return f->IsEnabled();
    else
        return false;
}

/// Are any features in try-out mode?
bool wxShareware::TestingFeatures() const
{
    wxObjectList::compatibility_iterator node = m_features.GetFirst();
    while (node)
    {
        wxFeature* f = (wxFeature*) node->GetData();
        if (f->IsTestingFeature())
            return true;
        node = node->GetNext();
    }
    return false;
}

/// Are there any features not covered by the current registration level?
bool wxShareware::HasNewFeaturesToBuy() const
{
    int count = 0;
    wxObjectList::compatibility_iterator node = m_features.GetFirst();
    while (node)
    {
        wxFeature* f = (wxFeature*) node->GetData();
        if (!IsFeatureAvailable(f->GetId(), NULL, false /* doesn't count if testing */))
            count ++;

        node = node->GetNext();
    }
    return (count > 0);
}

/// Select a particular edition and set it (for testing purposes)
bool wxShareware::SelectEdition(wxWindow* parent)
{
    wxArrayInt editions;
    wxArrayString names;

    int currentSel = -1;

    int i = 0;
    wxObjectList::compatibility_iterator node = m_editions.GetFirst();
    while (node)
    {
        wxEdition* e = (wxEdition*) node->GetData();
        editions.Add(e->GetId());
        names.Add(e->GetName());

        if (e->GetId() == GetRegistrationLevel())
            currentSel = i;

        i ++;

        node = node->GetNext();
    }

    wxSingleChoiceDialog dialog(parent, wxT("Select an edition"), wxT("Edition Selector"), names);
    dialog.SetSelection(currentSel);

    if (dialog.ShowModal() == wxID_OK)
    {
        int sel = dialog.GetSelection();
        if (sel == -1)
            return false;

        int edition = editions[sel];

        // Assume that if there is no key string associated with the edition,
        // then it's a demo, and therefore the program is unregistered.
        wxEdition* e = GetEdition(edition);
        if (e && e->GetKeyString().IsEmpty())
            SetRegistered(false);
        else
            SetRegistered(true);
        SetRegistrationLevel(edition);

        // The app should now reflect the current registered edition
        // in the UI, e.g. titlebar
        return true;
    }
    else
        return false;
}

/// Show an HTML dialog with the editions and features
bool wxShareware::Describe(wxWindow* parent)
{
    wxString editions(GetHtmlEditions());
    wxString features(GetHtmlFeatures());

    wxSize size(600, 500);
    wxDialog dialog(parent, wxID_ANY, wxT("Available Editions and Features"), wxDefaultPosition, size, wxDEFAULT_DIALOG_STYLE);

    wxBoxSizer* boxSizer = new wxBoxSizer(wxVERTICAL);
    dialog.SetSizer(boxSizer);

    wxHtmlWindow* htmlWindow = new wxHtmlWindow(& dialog, wxID_ANY);
    boxSizer->Add(htmlWindow, 1, wxALL|wxEXPAND, 5);

    wxString html;
    html << wxT("<html><body>\n");

    wxEdition* edition = GetEdition(GetRegistrationLevel());
    if (edition)
    {
        wxString editionName(edition->GetName());
        html << wxT("<b><font size=\"+1\" color=\"#AA0000\">") << wxT("Current edition: ") << DataUtilities::TextToHTML(editionName) << wxT("</font></b><p>\n");
    }

    html << wxT("<b><font size=\"+1\">Editions</font></b><hr><p>\n");

    html << editions;
    html << wxT("<p>");

    html << wxT("<b><font size=\"+1\">Features</font></b><hr><p>\n");

    html << features;
    html << wxT("<p>");

    html << wxT("</body></html>");

#ifdef __WXDEBUG__
    {
        wxFFile file(wxT("c:\\temp\\temp.html"), wxT("w"));
        file.Write(html);
    }
#endif

    htmlWindow->SetPage(html);

    dialog.ShowModal();

    return true;
}

/// Get HTML for editions
wxString wxShareware::GetHtmlEditions()
{
    wxString html;

    html << wxT("<dl>\n");

    wxObjectList::compatibility_iterator node = m_editions.GetFirst();
    while (node)
    {
        wxEdition* e = (wxEdition*) node->GetData();
        if (e->IsEnabled())
        {
            html << wxT("<dt><b>") << DataUtilities::TextToHTML(e->GetName()) << wxT("</b><br>\n");
            if (!e->GetDescription().IsEmpty())
                html << wxT("<dd>") << DataUtilities::TextToHTML(e->GetDescription()) << wxT("\n");
            html << wxT("<p>");
        }

        node = node->GetNext();
    }

    html << wxT("</dl>\n");

    return html;
}

/// Get HTML for features
wxString wxShareware::GetHtmlFeatures()
{
    wxString html;

    html << wxT("<dl>\n");

    wxObjectList::compatibility_iterator node = m_features.GetFirst();
    while (node)
    {
        wxFeature* f = (wxFeature*) node->GetData();
        wxEdition* edition = GetEdition(f->GetEditionId());

        html << wxT("<dt><b>") << DataUtilities::TextToHTML(wxGetTranslation(f->GetName())) << wxT("</b><br>\n");
        html << wxT("<dd>") << DataUtilities::TextToHTML(f->GetDescription());
        if (edition)
            html << wxT("(") << DataUtilities::TextToHTML(wxGetTranslation(edition->GetName())) << wxT(" ") << _("and above") << wxT(".)");
        html << wxT("<p>\n");

        node = node->GetNext();
    }

    html << wxT("</dl>\n");

    return html;
}

/// Get HTML for features listed according to each edition
wxString wxShareware::GetHtmlFeaturesByEdition()
{
    wxString html;

    wxObjectList::compatibility_iterator node = m_editions.GetFirst();
    while (node)
    {
        wxEdition* e = (wxEdition*) node->GetData();
        if (e->IsEnabled())
        {
            html << wxT("<b><font size=\"+1\" color=\"#0000AA\">") << DataUtilities::TextToHTML(e->GetName()) << wxT("</font></b><p>\n");
            if (!e->GetDescription().IsEmpty())
                html << DataUtilities::TextToHTML(e->GetDescription()) << wxT("<p>\n");

            // Find the features specific to this edition
            wxList features;

            wxObjectList::compatibility_iterator node2 = m_features.GetFirst();
            while (node2)
            {
                wxFeature* feature = (wxFeature*) node2->GetData();
                if (feature->IsEnabled() && feature->GetEditionId() == e->GetId())
                {
                    features.Append(feature);
                }

                node2 = node2->GetNext();
            }

            wxEdition* baseEdition = GetEdition(e->GetBaseEditionId());
            if (features.GetCount() > 0)
            {
                if (baseEdition)
                {
                    wxString baseEditionName = DataUtilities::TextToHTML(wxGetTranslation(baseEdition->GetName()));
                    html << wxString::Format(_("In addition to the features in %s, this edition supports the following:"), baseEditionName.c_str());
                }
                else
                    html << _("This edition has the following features:");
                html << wxT("<p>");

                html << wxT("<dl>\n");
                wxObjectList::compatibility_iterator node2 = features.GetFirst();
                while (node2)
                {
                    wxFeature* feature = (wxFeature*) node2->GetData();
                    html << wxT("<dt><b>") << DataUtilities::TextToHTML(wxGetTranslation(feature->GetName())) << wxT("</b>\n");
                    if (!feature->GetDescription().IsEmpty())
                        html << wxT("<dd>") << DataUtilities::TextToHTML(feature->GetDescription()) << wxT("\n");
                    else
                        html << wxT("<dd>&nbsp;\n");
                    html << wxT("<p>");

                    node2 = node2->GetNext();
                }

                html << wxT("</dl>\n");
            }
            else if (e->GetDescription().IsEmpty())
            {
                if (baseEdition)
                {
                    wxString baseEditionName = DataUtilities::TextToHTML(wxGetTranslation(baseEdition->GetName()));
                    html << wxString::Format(_("This is basically the same as %s."), baseEditionName.c_str());
                }
            }

            html << wxT("<p>");
        }

        node = node->GetNext();
    }
    return html;
}


/// Get current edition name
wxString wxShareware::GetCurrentEditionName() const
{
    wxEdition* edition = GetEdition(GetRegistrationLevel());
    if (edition)
    {
        return edition->GetName();
    }
    else
        return wxT("<Unknown edition>");
}

/// Get current edition program name (suitable for showing in a titlebar)
wxString wxShareware::GetCurrentEditionProgramName() const
{
    wxEdition* edition = GetEdition(GetRegistrationLevel());
    if (edition)
    {
        return edition->GetProgramName();
    }
    else
        return wxT("<Unknown edition>");
}

/*
 * wxSharewareKeyValidator implementation
 */

IMPLEMENT_DYNAMIC_CLASS(wxSharewareKeyValidator, wxValidator)

BEGIN_EVENT_TABLE(wxSharewareKeyValidator, wxValidator)
    EVT_CHAR(wxSharewareKeyValidator::OnChar)
END_EVENT_TABLE()

wxSharewareKeyValidator::wxSharewareKeyValidator(wxString *val, int groupCount, int digitsPerGroup)
{
    // m_validatorStyle = style;
    m_stringValue = val;
    m_groupCount = groupCount;
    m_digitsPerGroup = digitsPerGroup;
}

wxSharewareKeyValidator::wxSharewareKeyValidator(const wxSharewareKeyValidator& val)
    : wxValidator()
{
    Copy(val);
}

bool wxSharewareKeyValidator::Copy(const wxSharewareKeyValidator& val)
{
    wxValidator::Copy(val);

    // m_validatorStyle = val.m_validatorStyle;
    m_stringValue = val.m_stringValue;

    m_groupCount = val.m_groupCount;
    m_digitsPerGroup = val.m_digitsPerGroup;

    return true;
}

static bool wxIsAlpha(const wxString& val)
{
    int i;
    for ( i = 0; i < (int)val.length(); i++)
    {
        if (!wxIsalpha(val[i]))
            return false;
    }
    return true;
}

#if 0
static bool wxIsAlphaNumeric(const wxString& val)
{
    int i;
    for ( i = 0; i < (int)val.length(); i++)
    {
        if (!wxIsalnum(val[i]))
            return false;
    }
    return true;
}
#endif

// Called when the value in the window must be validated.
// This function can pop up an error message.
bool wxSharewareKeyValidator::Validate(wxWindow *parent)
{
    if( !CheckValidator() )
        return false;

    wxTextCtrl *control = wxDynamicCast(m_validatorWindow, wxTextCtrl);
    if (!control)
        return false;

    // If window is disabled, simply return
    if ( !control->IsEnabled() )
        return true;

    wxString val(control->GetValue());
    val = val.MakeUpper();

    // Empty key is OK
    if (val.IsEmpty())
        return true;

    // If there's a comma, it may be a combined user/key
    if (val.Find(wxT(',')) != wxNOT_FOUND)
        return true;

    bool ok = true;

    wxString errormsg;

    size_t i;
    for (i = 0; i < val.Length(); i++)
    {
        if (val[i] == wxT('O'))
        {
            ok = false;
            errormsg = _("The key should not contain the letter 'O'. Please use a zero instead.");
            break;
        }
        else if (val[i] == wxT(' '))
        {
            ok = false;
            errormsg = _("The key should not contain spaces.");
            break;
        }
        else if (!isascii(val[i]))
        {
            ok = false;
            errormsg = _("The key should only contain ASCII characters.");
            break;
        }
        else if (val[i] != wxT('-') && wxIsAlpha(val[i]) && val[i] > 'F')
        {
            ok = false;
            errormsg = wxString::Format(_("The letter '%c' is not valid for the key."), val[i]);
            break;
        }
    }

    if (ok)
    {
        int dashCount = 0;
        // Count number of dashes
        for (i = 0; i < val.Length(); i++)
        {
            if (val[i] == wxT('-'))
                dashCount ++;
        }

        if (dashCount != m_groupCount-1)
        {
            ok = false;
            errormsg = wxString::Format(_("The key should contain %d dashes."), (int) (m_groupCount-1));
        }
        else
        {
            // Count the digits per group
            wxStringTokenizer tkz(val, wxT("-"));
            while ( tkz.HasMoreTokens() )
            {
                wxString token = tkz.GetNextToken();
                
                if ((int) token.Length() != m_digitsPerGroup)
                {
                    ok = false;
                    errormsg = wxString::Format(_("Each key group should contain %d digits."), m_digitsPerGroup);
                    break;
                }
            }
        }
    }

    if ( !ok )
    {
        wxASSERT_MSG( !errormsg.empty(), _T("you forgot to set errormsg") );

        m_validatorWindow->SetFocus();

        wxMessageBox(errormsg, _("Key Format Problem"),
                     wxOK | wxICON_EXCLAMATION, parent);
    }

    return ok;
}

// Called to transfer data to the window
bool wxSharewareKeyValidator::TransferToWindow(void)
{
    if( !CheckValidator() )
        return false;

    if ( m_stringValue )
    {
        wxTextCtrl *control = wxDynamicCast(m_validatorWindow, wxTextCtrl);
        if (control)
            control->SetValue(* m_stringValue);
    }

    return true;
}

// Called to transfer data to the window
bool wxSharewareKeyValidator::TransferFromWindow(void)
{
    if( !CheckValidator() )
        return false;

    if ( m_stringValue )
    {
        wxTextCtrl *control = wxDynamicCast(m_validatorWindow, wxTextCtrl);
        if (control)
            *m_stringValue = control->GetValue();
    }

    return true;
}

void wxSharewareKeyValidator::OnChar(wxKeyEvent& event)
{
    if ( m_validatorWindow )
    {
        int keyCode = event.GetKeyCode();

        if (!(keyCode < WXK_SPACE || keyCode == WXK_DELETE || keyCode > WXK_START) &&
#ifdef __WXMAC__
            // Lets paste shortcut through
            keyCode != wxT('v') &&
#endif
            
            (
              (!wxIsalnum(keyCode) && keyCode != wxT('-')) ||
              keyCode == wxT('O') || keyCode == wxT('o') ||
              (keyCode != wxT('-') && wxIsalpha(keyCode) &&
                !(keyCode >= wxT('a') && keyCode <= wxT('f')) &&
                !(keyCode >= wxT('A') && keyCode <= wxT('F'))))
            )
        {
            if ( !wxValidator::IsSilent() )
                wxBell();

            // eat message
            return;
        }
    }

    event.Skip();
}
