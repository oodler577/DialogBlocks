/////////////////////////////////////////////////////////////////////////////
// Name:        speechutils.cpp
// Purpose:     Speech utility functions and classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-09-2
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#include "pch/pch.h"

#include "wx/ffile.h"
#include "wx/filename.h"
#include "tts/tts.h"

#include "sound/speechutils.h"

wxArrayString               wxSpeaker::sm_tempFilenames;
wxTextToSpeech*             wxSpeaker::sm_engine = NULL;
wxTTSTransformer*           wxSpeaker::sm_transformer = NULL;
wxTTSSpeechSettingsInfo*    wxSpeaker::sm_settings = NULL;

wxString wxSpeaker::sm_speakDocumentLabel;
wxString wxSpeaker::sm_stopSpeakingDocumentLabel;
wxString wxSpeaker::sm_speakSelectionLabel;
wxString wxSpeaker::sm_stopSpeakingSelectionLabel;
long wxSpeaker::sm_speakDocumentId = -1;

/// Speak the selection, or from the current cursor position.
bool wxSpeaker::SpeakSelection(wxWindow* textCtrl)
{
    if (sm_engine->IsSpeaking())
        sm_engine->Stop();

    // Get actual file - fragment of the file if we've selected text or cursor is
    // not at the start.
    WXTEXTCTRLBASE* base = dynamic_cast<WXTEXTCTRLBASE*>(textCtrl);
    if (!base)
        return false;

    wxString filename = GetFilenameForFileOrFragment(wxEmptyString, base);
    if (filename.IsEmpty())
        return false;

    sm_engine->SetProperty(wxTTS_PROP_INPUT_FORMAT, wxTTS_PROP_INPUT_FORMAT_TEXT);

    return DoSpeak(filename, textCtrl);
}

/// Speak a (possibly temporary) file
bool wxSpeaker::SpeakFile(const wxString& filename, bool isHtml, bool isTemp, wxWindow* parent)
{
    if (sm_engine->IsSpeaking())
        sm_engine->Stop();

    if (isHtml)
        sm_engine->SetProperty(wxTTS_PROP_INPUT_FORMAT, wxTTS_PROP_INPUT_FORMAT_HTML);
    else
        sm_engine->SetProperty(wxTTS_PROP_INPUT_FORMAT, wxTTS_PROP_INPUT_FORMAT_TEXT);

    if (wxFileExists(filename))
    {
        if (isTemp)
            AddTemporaryFile(filename);

        return DoSpeak(filename, parent);
    }
    else
        return false;
}

// Find suitable parent window - parent of focus window, otherwise parent of win, otherwise main window
static wxWindow* GetParentWindow(wxWindow* win)
{
    wxWindow* p = NULL;
    wxWindow* focusWin = wxWindow::FindFocus();
    if (focusWin)
        p = wxGetTopLevelParent(focusWin);
    if (!p && win)
        p = wxGetTopLevelParent(win);
    if (!p)
        p = wxTheApp->GetTopWindow();
    return p;
}

/// Set up speech object
bool wxSpeaker::DoSpeak(const wxString& filename, wxWindow* parent)
{
    parent = GetParentWindow(parent);

    if (!wxFileExists(filename))
    {
        wxMessageBox(wxString::Format(wxT("Sorry, the speech file %s was not found."), filename.c_str()), wxTheApp->GetAppName(), wxOK|wxICON_EXCLAMATION, parent);
        return false;
    }

    // check whether the current engine requires these
    if (sm_engine->HasCapability(wxTTS_CAP_PROGRAM_LOCATION) && sm_engine->GetProgramLocation().IsEmpty())
    {
        wxMessageBox(wxT("Please configure the program location in the Speech Preferences."), wxTheApp->GetAppName(), wxOK|wxICON_EXCLAMATION, parent);
        return false;
    }
    
    sm_engine->SetSpeed(sm_settings->m_speed, wxTTS_PERCENT);
    sm_engine->SetVolume(sm_settings->m_volume, wxTTS_PERCENT);
    sm_engine->SetPitch(sm_settings->m_pitch, wxTTS_PERCENT);
    sm_engine->SetTransformer(sm_transformer);
    
    sm_engine->SetProperty(wxTTS_PROP_INPUT_FORMAT, wxTTS_PROP_INPUT_FORMAT_TEXT);
    
    if (!sm_engine->SpeakFile(filename))
    {
        wxMessageBox(wxT("Sorry, failed to read this file."), wxTheApp->GetAppName(), wxOK|wxICON_EXCLAMATION, parent);
        return false;
    }

    return true;
}

///  Stop speaking
bool wxSpeaker::Stop()
{
    if (!sm_engine)
        return false;

    if (sm_engine->IsSpeaking())
        sm_engine->Stop();
    return true;
}


/// Set the menu item text
void wxSpeaker::SetMenuText(wxUpdateUIEvent& event)
{
    if (!sm_engine)
        return;

    if (sm_engine->IsSpeaking())
    {
        if (event.GetId() == sm_speakDocumentId)
            event.SetText(sm_stopSpeakingDocumentLabel);
        else
            event.SetText(sm_stopSpeakingSelectionLabel);
    }
    else
    {
        if (event.GetId() == sm_speakDocumentId)
            event.SetText(sm_speakDocumentLabel);
        else
            event.SetText(sm_speakSelectionLabel);
    }
}

/// Returns the original file or temporary filename if there is a selection
wxString wxSpeaker::GetFilenameForFileOrFragment(const wxString& originalFilename, WXTEXTCTRLBASE* textCtrl)
{
    wxString filename(originalFilename);

    wxString fragment;
    long from, to;
    textCtrl->GetSelection(& from, & to);
    if (from != to)
    {
        fragment = textCtrl->GetStringSelection();
    }
    else
    {
        long insertionPoint = textCtrl->GetInsertionPoint();
        if (insertionPoint > 0)
        {
            fragment = textCtrl->GetRange(insertionPoint, textCtrl->GetLastPosition());
        }
    }

    if (fragment.IsEmpty())
        fragment = textCtrl->GetValue();

    if (!fragment.IsEmpty())
    {
        wxString tempFilename = wxFileName::CreateTempFileName(wxT("speech"));
        AddTemporaryFile(tempFilename);
        wxFFile file;
        if (file.Open(tempFilename, wxT("w")))
        {
            file.Write(fragment);
            filename = tempFilename;
        }
    }

    return filename;
}

/// Delete temporary files
void wxSpeaker::DeleteTemporaryFiles()
{
    wxLogNull nullLog;
    size_t i;
    for (i = 0; i < sm_tempFilenames.GetCount(); i++)
    {
        if (wxFileExists(sm_tempFilenames[i]))
            wxRemoveFile(sm_tempFilenames[i]);
    }
    sm_tempFilenames.Clear();
}

// Set ids and labels to maintain
void wxSpeaker::SetMenuLabels(long speakDocumentId,
        const wxString& speakDocumentLabel,
        const wxString& stopSpeakingDocumentLabel,
        const wxString& speakSelectionLabel,
        const wxString& stopSpeakingSelectionLabel)
{
    sm_speakDocumentId = speakDocumentId;
    sm_speakDocumentLabel = speakDocumentLabel;
    sm_stopSpeakingDocumentLabel = stopSpeakingDocumentLabel;
    sm_speakSelectionLabel = speakSelectionLabel;
    sm_stopSpeakingSelectionLabel = stopSpeakingSelectionLabel;
}
