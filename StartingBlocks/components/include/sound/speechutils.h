/////////////////////////////////////////////////////////////////////////////
// Name:        speechutils.h
// Purpose:     Speech utility functions and classes
// Author:      Julian Smart
// Modified by:
// Created:     2009-09-2
// RCS-ID:      $Id$
// Copyright:   (c) Julian Smart
// Licence:   	
/////////////////////////////////////////////////////////////////////////////

#ifndef _SPEECHUTILS_H_
#define _SPEECHUTILS_H_

#if wxCHECK_VERSION(2,9,0)
#define WXTEXTCTRLBASE wxTextEntryBase
#else
#define WXTEXTCTRLBASE wxTextCtrlBase
#endif

class wxTextToSpeech;
class wxTTSTransformer;
class wxTTSSpeechSettingsInfo;


/// Speaker class, simplifying common speaking functions
class wxSpeaker
{
public:
    wxSpeaker() {}

    /// Speak the selection, or from the current cursor position.
    static bool SpeakSelection(wxWindow* textCtrl);

    /// Speak a (possibly temporary) file
    static bool SpeakFile(const wxString& filename, bool isHtml = true, bool isTemp = true, wxWindow* parent = NULL);

    /// Set up speech object
    static bool DoSpeak(const wxString& filename, wxWindow* parent);

    ///  Stop speaking
    static bool Stop();

    /// Set the menu item text for speaking a selection
    static void SetMenuText(wxUpdateUIEvent& event);

    /// Returns the original file or temporary filename if there is a selection
    static wxString GetFilenameForFileOrFragment(const wxString& originalFilename, WXTEXTCTRLBASE* textCtrl);

    /// Add temporary file to be deleted later
    static void AddTemporaryFile(const wxString& filename) { sm_tempFilenames.Add(filename); }

    /// Delete temporary files
    static void DeleteTemporaryFiles();

    /// Set important objects, ids and labels
    static void Set(wxTextToSpeech* engine, wxTTSTransformer* transformer, wxTTSSpeechSettingsInfo* settings)
    {
        sm_engine = engine; sm_transformer = transformer; sm_settings = settings;
    }

    /// Set ids and labels to maintain
    static void SetMenuLabels(long speakDocumentId,
        const wxString& speakDocumentLabel,
        const wxString& stopSpeakingDocumentLabel,
        const wxString& speakSelectionLabel,
        const wxString& stopSpeakingSelectionLabel);

    /// Set 

    /// Temorary files to be deleted on exit
    static wxArrayString    sm_tempFilenames;

    static wxTextToSpeech*          sm_engine;
    static wxTTSTransformer*        sm_transformer;
    static wxTTSSpeechSettingsInfo* sm_settings;

    static wxString sm_speakDocumentLabel;
    static wxString sm_stopSpeakingDocumentLabel;
    static wxString sm_speakSelectionLabel;
    static wxString sm_stopSpeakingSelectionLabel;
    static long sm_speakDocumentId;
};

#endif
    // _SPEECHUTILS_H_
