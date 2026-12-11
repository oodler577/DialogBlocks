/////////////////////////////////////////////////////////////////////////////
// Name:        tts_cerevoice_common.cpp
// Purpose:     Common definitions for CereVoice.
// Author:      Julian Smart
// Modified by: 
// Created:     2015-08-20
// Copyright:   (c) Julian Smart
// Licence:     New BSD License
/////////////////////////////////////////////////////////////////////////////

#include "tts/tts_pch.h"

#include "wx/filename.h"
#include "wx/textfile.h"
#include "wx/txtstrm.h"
#include "wx/datstrm.h"
#include "wx/wfstream.h"
#include "wx/dir.h"
#include "wx/log.h"

#include "datautils/datautils.h"
#include "tts/tts_cerevoice_common.h"

#ifdef __WXMSW__
#include "wx/msw/registry.h"
#endif

#include "tts/tts_cerevoicepropertiesdialog.h"
#include "variantutils/variantutils.h"

void wxTTSCereVoiceVoiceData::Init()
{
    m_sampleRate = 0;
}

wxString wxTTSCereVoiceVoiceData::GetReadableProperties() const
{
    wxArrayString names, values;
    if (!m_name.IsEmpty())
    {
        names.Add(_("Name"));
        values.Add(m_name);
    }
    if (!m_gender.IsEmpty())
    {
        names.Add(_("Gender"));
        values.Add(m_gender);
    }
    if (!m_languageISO.IsEmpty())
    {
        names.Add(wxString(_("Language")) + wxT(" (ISO)"));
        values.Add(m_languageISO);
    }
    if (!m_countryISO.IsEmpty())
    {
        names.Add(wxString(_("Country")) + wxT(" (ISO)"));
        values.Add(m_countryISO);
    }
    if (!m_country.IsEmpty())
    {
        names.Add(_("Country"));
        values.Add(m_country);
    }
    if (!m_region.IsEmpty())
    {
        names.Add(_("Region"));
        values.Add(m_region);
    }
    if (m_sampleRate > 0)
    {
        names.Add(_("Sample rate"));
        values.Add(wxString::Format(wxT("%dHz")), m_sampleRate);
    }
    wxString str;
    size_t i;
    for (i = 0; i < names.GetCount(); i++)
    {
        str << names[i] << wxT(": ") << values[i];
        if (i < (names.GetCount()-1))
            str << wxT(", ");
    }
    return str;
}

// Read a licence file
bool wxTTSCereVoiceVoiceData::ReadLicence(const wxString& filename)
{
    m_licence = DoReadLicence(filename);
    return !m_licence.IsEmpty();
}

// Read a licence file
wxString wxTTSCereVoiceVoiceData::DoReadLicence(const wxString& filename)
{
    wxString str;
    wxTextFile textFile;
    if (textFile.Open(filename))
    {
        size_t i;
        for (i = 0; i < textFile.GetLineCount(); i++)
        {
            str << textFile.GetLine(i) << wxT("\n");
        }
    }
    return str;
}

wxTTSCereVoiceVoiceData* wxTTSCereVoiceGlobalData::FindVoice(const wxString& voiceName) const
{
    size_t i;
    for (i = 0; i < m_voices.GetCount(); i++)
    {
        wxTTSCereVoiceVoiceData* voiceData = m_voices[i];
        if (voiceData->m_name == voiceName)
            return voiceData;
    }
    return NULL;
}

void wxTTSCereVoiceGlobalData::ClearVoices()
{
    size_t i;
    for (i = 0; i < m_voices.GetCount(); i++)
    {
        wxTTSCereVoiceVoiceData* voiceData = m_voices[i];
        delete voiceData;
    }
    m_voices.Clear();
}

bool wxTTSCereVoiceGlobalData::LoadCereVoiceConfiguration(const wxString& filename)
{
    wxFileInputStream stream(filename);
    if (!stream.IsOk())
        return false;

    ClearVoices();

    wxDataInputStream dataStream(stream);

    wxDataStreamHelper helper(stream, dataStream);
    wxVariant var;
    int voiceCount = 0;
    while (helper.Read(var))
    {
        if (var.GetName() == wxT("voice-count"))
            voiceCount = var.GetInteger();

        var.MakeNull();
    }

    int i;
    for (i = 0; i < voiceCount; i++)
    {
        wxTTSCereVoiceVoiceData* data = new wxTTSCereVoiceVoiceData;

        while (helper.Read(var))
        {
            if (var.GetName() == wxT("voice-name"))
                data->m_name = var.GetString();
            else if (var.GetName() == wxT("voice-location"))
                data->m_location = var.GetString();
            else if (var.GetName() == wxT("voice-licence"))
                data->m_licence = var.GetString();
            else if (var.GetName() == wxT("voice-language-iso"))
                data->m_languageISO = var.GetString();
            else if (var.GetName() == wxT("voice-country-iso"))
                data->m_countryISO = var.GetString();
            else if (var.GetName() == wxT("voice-country"))
                data->m_country = var.GetString();
            else if (var.GetName() == wxT("voice-region"))
                data->m_region = var.GetString();
            else if (var.GetName() == wxT("voice-gender"))
                data->m_gender = var.GetString();
            else if (var.GetName() == wxT("voice-sample-rate"))
                data->m_sampleRate = var.GetInteger();

            var.MakeNull();
        }

        m_voices.Add(data);
    }

    return true;
}

bool wxTTSCereVoiceGlobalData::SaveCereVoiceConfiguration(const wxString& filename)
{
    wxFileOutputStream stream(filename);
    if (!stream.IsOk())
        return false;

    wxDataOutputStream dataStream(stream);

    wxDataStreamHelper helper(stream, dataStream);
    helper.Write((int) m_voices.GetCount(), wxT("voice-count"));
    helper.WriteEnd();

    size_t i;
    for (i = 0; i < m_voices.GetCount(); i++)
    {
        wxTTSCereVoiceVoiceData* data = m_voices[i];
        helper.Write(data->m_name, wxT("voice-name"));
        helper.Write(data->m_location, wxT("voice-location"));
        helper.Write(data->m_licence, wxT("voice-licence"));
        helper.Write(data->m_languageISO, wxT("voice-language-iso"));
        helper.Write(data->m_countryISO, wxT("voice-country-iso"));
        helper.Write(data->m_country, wxT("voice-country"));
        helper.Write(data->m_region, wxT("voice-region"));
        helper.Write(data->m_gender, wxT("voice-gender"));
        helper.Write(data->m_sampleRate, wxT("voice-sample-rate"));
        helper.WriteEnd();
    }

    return true;
}

bool wxTTSCereVoiceGlobalData::PopulateFromNativeVoices(wxTTSCereVoiceHandlerBase* handler)
{
#ifdef __WXMSW__
    wxString sapiTokens(wxT("HKEY_LOCAL_MACHINE\\Software\\Microsoft\\Speech\\Voices\\Tokens"));
    wxRegKey regKey(sapiTokens);
    if (!regKey.Exists())
        return false;

    if (!regKey.IsOpened())
        regKey.Open(wxRegKey::Read);

    size_t nSubKeys;
    wxString strTemp;
    regKey.GetKeyInfo(&nSubKeys,NULL,NULL,NULL);
    long idx;
    regKey.GetFirstKey(strTemp, idx);
    int i;
    for (i=0; i < (int) nSubKeys; i++)
    {
        if (strTemp.Find(wxT("CereVoice")) != wxNOT_FOUND)
        {
            wxString voiceKey = sapiTokens + wxT("\\") + strTemp + wxT("\\Attributes");
            wxRegKey regKey(voiceKey);
            if (regKey.Exists() && regKey.Open(wxRegKey::Read))
            {
                wxString voiceFile;
                if (regKey.QueryValue(wxT("VoiceFile"), voiceFile))
                {
                    wxString licenceFile = wxPathOnly(voiceFile) + wxT("\\license.lic");

                    if (wxFileExists(voiceFile) && wxFileExists(licenceFile))
                    {
                        wxTTSCereVoiceVoiceData* voice = new wxTTSCereVoiceVoiceData;
                        if (voice->ReadLicence(licenceFile))
                        {
                            voice->m_location = voiceFile;
                            if (handler->LoadDataTemporarily(voice))
                            {
                                m_voices.Add(voice);
                            }
                            else
                                delete voice;
                        }
                        else
                        {
                            delete voice;
                        }
                    }
                }
            }
        }

        regKey.GetNextKey(strTemp,idx);
    }
#endif
#ifdef __WXMAC__
/*
    elif sys.platform.startswith("darwin"):
        for d in glob.glob('/Library/Speech/Voices/CereVoice*'):
            voicedir =  os.path.join(d, 'Contents/Resources/voice')
            voicefile = os.path.join(voicedir, 'audio.voice')
            licensefile = os.path.join(voicedir, 'license.lic')
            if os.access(voicefile, os.R_OK):
                if os.access(licensefile, os.R_OK):
                    voicesandlicenses.append((os.path.realpath(voicefile), 
                                              os.path.realpath(licensefile)))
                else:
                    voicesandlicenses.append((os.path.realpath(voicefile), ''))

    return voicesandlicenses#endif
*/

    wxDir dir;
    wxString voiceRoot(wxT("/Library/Speech/Voices"));
    if (dir.Open(voiceRoot))
    {
        wxString filename;
        bool cont = dir.GetFirst(&filename, wxT("CereVoice*"), wxDIR_DIRS);
        while (cont)
        {
            wxString voiceDir = voiceRoot + wxFILE_SEP_PATH + filename + wxFILE_SEP_PATH + wxT("Contents/Resources/voice");
            wxString voiceFile = voiceDir + wxFILE_SEP_PATH + wxT("audio.voice");
            wxString licenceFile = voiceDir + wxFILE_SEP_PATH + wxT("license.lic");
            if (wxFileExists(voiceFile) && wxFileExists(licenceFile))
            {
                wxTTSCereVoiceVoiceData* voice = new wxTTSCereVoiceVoiceData;
                if (voice->ReadLicence(licenceFile))
                {
                    voice->m_location = voiceFile;
                    if (handler->LoadDataTemporarily(voice))
                    {
                        m_voices.Add(voice);
                    }
                    else
                        delete voice;
                }
                else
                {
                    delete voice;
                }
            }

            cont = dir.GetNext(&filename);
        }
    }
#endif
    return true;
}

/*
 * wxTTSCereVoiceHandlerBase implementation
 */

IMPLEMENT_CLASS(wxTTSCereVoiceHandlerBase, wxTTSExternalCommandHandler)

wxTTSCereVoiceGlobalData* wxTTSCereVoiceHandlerBase::sm_globalData = NULL;
wxString wxTTSCereVoiceHandlerBase::sm_configFilename;

wxTTSCereVoiceHandlerBase::wxTTSCereVoiceHandlerBase(const wxString& id, const wxString& displayName): wxTTSExternalCommandHandler(id, displayName)
{
    Init();
}

wxTTSCereVoiceHandlerBase::~wxTTSCereVoiceHandlerBase()
{
    sm_globalData->DecUsageCount();
    if (sm_globalData->GetUsageCount() == 0)
    {
        delete sm_globalData;
        sm_globalData = NULL;
    }
}

// Member initialisation
void wxTTSCereVoiceHandlerBase::Init()
{
    // Initialize generic properties
    if (!sm_globalData)
    {
        sm_globalData = new wxTTSCereVoiceGlobalData;

        if (!GetConfigFilename().IsEmpty() && wxFileExists(GetConfigFilename()))
        {
            sm_globalData->LoadCereVoiceConfiguration(GetConfigFilename());
        }
    }
    
    sm_globalData->IncUsageCount();

    SetSpeed(GetDefaultSpeed());
    SetVolume(GetDefaultVolume());
    SetPitch(GetDefaultPitch());
    SetVoiceVariant(wxT("None"));

    SetProperty(wxTTS_PROP_INPUT_FORMAT, wxTTS_PROP_INPUT_FORMAT_TEXT);
    SetProperty(wxTTS_PROP_NO_SUBSTITUTIONS, false);
    SetProperty(wxTTS_PROP_SIMPLIFY_PUNCTUATION, false);
    SetProperty(wxTTS_PROP_TEXT_ENCODING, wxString(wxT("utf-8")));
    SetProperty(wxTTS_PROP_ENGINE_WEBSITE, wxString(wxT("http://www.cereproc.com")));
    SetProperty(wxTTS_PROP_PRIORITY, 0);
}

// Convert 'native' (0-20) speed to "sig" tag speed (0.5 - 2.0)
float wxTTSCereVoiceHandlerBase::ConvertNativeToSigSpeed(int nativeValue) const
{
    return float(nativeValue)/float(GetDefaultSpeed());
}

// Convert 'native' (0-20) volume to "sig" tag volume (0 - 50)
int wxTTSCereVoiceHandlerBase::ConvertNativeToSigVolume(int nativeValue) const
{
    return int(0.5 + (float(nativeValue)/float(GetDefaultVolume())));
}

// Convert 'native' (0-20) pitch to "sig" tag pitch (multiplier)
float wxTTSCereVoiceHandlerBase::ConvertNativeToSigPitch(int nativeValue) const
{
    return int(0.5 + (float(nativeValue)/float(GetDefaultPitch()))/10.0);
}

// Emit any tags that are needed to implement global speed, volume, pitch etc.
// This can be used by code that writes SSML and other formats.
wxString wxTTSCereVoiceHandlerBase::EmitGlobalVoiceCharacteristicsTags(bool start) const
{
    wxString tags;

    wxString voice = GetTextToSpeechObject()->GetVoice();
    if (!voice.IsEmpty() && start)
        tags << wxT("<voice name=\"") << voice << wxT("\">");

    int speed = GetSpeed(wxTTS_NATIVE);
    bool defaultSpeed = (speed == GetDefaultSpeed());

    int pitch = GetPitch(wxTTS_NATIVE);
    bool defaultPitch = (pitch == GetDefaultPitch());

    int volume = GetVolume(wxTTS_NATIVE);
    bool defaultVolume = (pitch == GetDefaultVolume());

    if (start)
    {
        wxArrayString sigAttributes;
        if (!defaultSpeed)
        {
            float sigSpeed = ConvertNativeToSigSpeed(speed);
            wxString str = wxString::Format(wxT("rate=\"%.2f\""), sigSpeed);
            str.Replace(wxT(","), wxT("."));
            sigAttributes.Add(str);
        }
        if (!defaultPitch)
        {
            float sigPitch = ConvertNativeToSigPitch(pitch);
            wxString str = wxString::Format(wxT("f0=\"%.2f\""), sigPitch);
            str.Replace(wxT(","), wxT("."));
            sigAttributes.Add(str);
        }
        if (!defaultVolume)
        {
            int sigVolume = ConvertNativeToSigVolume(volume);
            wxString str = wxString::Format(wxT("amplitude=\"%d\""), sigVolume);
            sigAttributes.Add(str);
        }
        if (!defaultSpeed || !defaultPitch || !defaultVolume)
            tags << wxT("<sig ") << DataUtilities::ArrayToString(sigAttributes, wxT(" ")) << wxT(">");
    }
    else
    {
        if (!defaultSpeed || !defaultPitch || !defaultVolume)
            tags << wxT("</sig>");
    }

    if (!voice.IsEmpty() && !start)
    {
        tags << wxT("</voice>");
    }

    return tags;
}

// Get a list of the available vocal gestures, and their English descriptions.
wxArrayString wxTTSCereVoiceHandlerBase::GetAvailableVocalGestures(wxArrayString& descriptions) const
{
    wxArrayString gestures;

    gestures.Add(wxT("g0001_001")); descriptions.Add(wxT("tut"));
    gestures.Add(wxT("g0001_002")); descriptions.Add(wxT("tut tut"));
    gestures.Add(wxT("g0001_003")); descriptions.Add(wxT("cough"));
    gestures.Add(wxT("g0001_004")); descriptions.Add(wxT("cough"));
    gestures.Add(wxT("g0001_005")); descriptions.Add(wxT("cough"));
    gestures.Add(wxT("g0001_006")); descriptions.Add(wxT("clear throat"));
    gestures.Add(wxT("g0001_007")); descriptions.Add(wxT("breath in"));
    gestures.Add(wxT("g0001_008")); descriptions.Add(wxT("sharp intake of breath"));
    gestures.Add(wxT("g0001_009")); descriptions.Add(wxT("breath in through teeth"));
    gestures.Add(wxT("g0001_010")); descriptions.Add(wxT("sigh happy"));
    gestures.Add(wxT("g0001_011")); descriptions.Add(wxT("sigh sad"));
    gestures.Add(wxT("g0001_012")); descriptions.Add(wxT("hmm question"));
    gestures.Add(wxT("g0001_013")); descriptions.Add(wxT("hmm yes"));
    gestures.Add(wxT("g0001_014")); descriptions.Add(wxT("hmm thinking"));
    gestures.Add(wxT("g0001_015")); descriptions.Add(wxT("umm"));
    gestures.Add(wxT("g0001_016")); descriptions.Add(wxT("umm"));
    gestures.Add(wxT("g0001_017")); descriptions.Add(wxT("err"));
    gestures.Add(wxT("g0001_018")); descriptions.Add(wxT("err"));
    gestures.Add(wxT("g0001_019")); descriptions.Add(wxT("giggle"));
    gestures.Add(wxT("g0001_020")); descriptions.Add(wxT("giggle"));
    gestures.Add(wxT("g0001_021")); descriptions.Add(wxT("laugh"));
    gestures.Add(wxT("g0001_022")); descriptions.Add(wxT("laugh"));
    gestures.Add(wxT("g0001_023")); descriptions.Add(wxT("laugh"));
    gestures.Add(wxT("g0001_024")); descriptions.Add(wxT("laugh"));
    gestures.Add(wxT("g0001_025")); descriptions.Add(wxT("ah positive"));
    gestures.Add(wxT("g0001_026")); descriptions.Add(wxT("ah negative"));
    gestures.Add(wxT("g0001_027")); descriptions.Add(wxT("yeah question"));
    gestures.Add(wxT("g0001_028")); descriptions.Add(wxT("yeah positive"));
    gestures.Add(wxT("g0001_029")); descriptions.Add(wxT("yeah resigned"));
    gestures.Add(wxT("g0001_030")); descriptions.Add(wxT("sniff"));
    gestures.Add(wxT("g0001_031")); descriptions.Add(wxT("sniff"));
    gestures.Add(wxT("g0001_032")); descriptions.Add(wxT("argh"));
    gestures.Add(wxT("g0001_033")); descriptions.Add(wxT("argh"));
    gestures.Add(wxT("g0001_034")); descriptions.Add(wxT("ugh"));
    gestures.Add(wxT("g0001_035")); descriptions.Add(wxT("ocht"));
    gestures.Add(wxT("g0001_036")); descriptions.Add(wxT("yay"));
    gestures.Add(wxT("g0001_037")); descriptions.Add(wxT("oh positive"));
    gestures.Add(wxT("g0001_038")); descriptions.Add(wxT("oh negative"));
    gestures.Add(wxT("g0001_039")); descriptions.Add(wxT("sarcastic noise"));
    gestures.Add(wxT("g0001_040")); descriptions.Add(wxT("yawn"));
    gestures.Add(wxT("g0001_041")); descriptions.Add(wxT("yawn"));
    gestures.Add(wxT("g0001_042")); descriptions.Add(wxT("snore"));
    gestures.Add(wxT("g0001_043")); descriptions.Add(wxT("snore phew"));
    gestures.Add(wxT("g0001_044")); descriptions.Add(wxT("zzz"));
    gestures.Add(wxT("g0001_045")); descriptions.Add(wxT("raspberry"));
    gestures.Add(wxT("g0001_046")); descriptions.Add(wxT("raspberry"));
    gestures.Add(wxT("g0001_047")); descriptions.Add(wxT("brrr cold"));
    gestures.Add(wxT("g0001_048")); descriptions.Add(wxT("snort"));
    // No 49
    gestures.Add(wxT("g0001_050")); descriptions.Add(wxT("ha ha sarcastic"));
    gestures.Add(wxT("g0001_051")); descriptions.Add(wxT("doh"));
    gestures.Add(wxT("g0001_052")); descriptions.Add(wxT("gasp"));

    return gestures;
}

// Get a list of the available emotions
wxArrayString wxTTSCereVoiceHandlerBase::GetAvailableEmotions() const
{
    wxArrayString emotions;
    emotions.Add(wxT("happy"));
    emotions.Add(wxT("sad"));
    emotions.Add(wxT("calm"));
    emotions.Add(wxT("cross"));
    return emotions;
}

void wxTTSCereVoiceHandlerBase::EnsureDataLoaded()
{
}

// Get a list of the available voices
wxArrayString wxTTSCereVoiceHandlerBase::GetAvailableVoices() const
{
    wxArrayString arr;
    size_t i;
    for (i = 0; i < GetGlobalData()->GetVoices().GetCount(); i++)
    {
        arr.Add(GetGlobalData()->GetVoices()[i]->m_name);
    }

    return arr;
}

// Get a list of the available voice variants
wxArrayString wxTTSCereVoiceHandlerBase::GetAvailableVoiceVariants() const
{
    wxArrayString variants;
    return variants;
}

// Find a voice name by other attributes
wxString wxTTSCereVoiceHandlerBase::FindVoice(const wxString& gender, const wxString& age, const wxString& language, const wxString& accent) const
{
    if (gender.IsEmpty() && language.IsEmpty())
        return wxEmptyString;

    int bestScore = 0;
    wxString bestVoice;

    size_t i;
    for (i = 0; i < GetGlobalData()->GetVoices().GetCount(); i++)
    {
        wxTTSCereVoiceVoiceData* data = GetGlobalData()->GetVoices()[i];
        int score = 0;
        if (!gender.IsEmpty() && (gender == data->m_gender))
            score ++;
        if (!language.IsEmpty() && (language == data->m_languageISO))
            score ++;

        if (score > bestScore)
        {
            bestScore = score;
            bestVoice = data->m_name;
        }
    }

    return bestVoice;
}

// Get the default voice
wxString wxTTSCereVoiceHandlerBase::GetDefaultVoice() const
{
    wxArrayString arr = GetAvailableVoices();
    if (arr.GetCount() > 0)
        return arr[0];
    else
        return wxEmptyString;
}

// Get the default voice variant
wxString wxTTSCereVoiceHandlerBase::GetDefaultVoiceVariant() const
{
    return wxT("None");
}

// Edit properties, if indicated by the wxTTS_CAP_EDIT_PROPERTIES capability.
// The new properties are placed back in the info object or set in the speech engine.
bool wxTTSCereVoiceHandlerBase::EditProperties(wxWindow* parent, wxTTSSpeechSettingsInfo& info)
{
    if (IsSpeaking())
        Stop();

    if (IsSpeaking())
        return false;

    wxTTSCereVoicePropertiesDialog dialog;
    dialog.SetInfo(info);
    dialog.SetHandler(this);
    dialog.Create(wxGetTopLevelParent(parent));
    if (dialog.ShowModal() == wxID_OK)
    {
        info = dialog.GetInfo();
        return true;
    }
    return false;
}

// Clear the voices listed as having been loaded
void wxTTSCereVoiceHandlerBase::ClearVoices()
{
    m_loadedVoices.Clear();
}

// Record this voice as loaded
void wxTTSCereVoiceHandlerBase::AddVoiceLoaded(const wxString& name)
{
    if (!IsVoiceLoaded(name))
        m_loadedVoices.Add(name);
}
