wxTextToSpeech - a set of text to speech classes for wxWidgets

Julian Smart, Anthemion Software Limited, February 2009

This is an overview of wxTextToSpeech. For detailed information
on programming with wxTextToSpeech, and setting up speech engines,
please see the file usage.txt.


1. What is wxTextToSpeech?

It's a set of classes that you can add to your wxWidgets projects
to make your applications talk, on Windows, Linux and Mac. These are
the main features:

- wxTextToSpeech class with simple API, basically:
  Speak, SpeakFile, IsSpeaking, Stop

- A number of handlers for Microsoft SAPI, eSpeak, Cepstral etc.

- Synchronous and (more usefully) asynchronous operation

- Optional output to WAV files

- MP3 encoding suppoted via a wxMP3Encoding class, using the free LAME
  encoder

- Batched generation and encoding supported using wxBatchTextToMP3Encoder
  class

- Simple pronunciation table for difficult words: use an alternate spelling
  or, if using eSpeak, a phonetic specification

- Demo showing most of the features

wxTextToSpeech doesn't yet support speech events.

SSML markup is supported by some engines (for example SAPI 5.3 under
Vista, but not XP). When invoked via the swift interface,
Cepstral supports SSML, but not when invoked via SAPI < 5.3.
Markup is not currently within the scope of this API but
the wxTTS_CAP_SSML symbol used with wxTextToSpeech::HasCapability
indicates whether the current engine supports SSML.


2. How is wxTextToSpeech licensed?

wxTextToSpeech is released under the New BSD License.


3. What speech systems are supported?

1. eSpeak, on all platforms. Invoked as a separate process, except when
   using eSpeak via SAPI.

2. Cepstral, on all platforms. Invoked as a separate process using the
   'swift' executable.

3. SAPI 5, on Windows. You need to install the SAPI 5 SDK from Microsoft's
   site if you wish to use this system.

Please help us by writing handlers for other speech systems, such as
kttsd or gnome-speech.


4. How do I use wxTextToSpeech and wxBatchTextToMP3Encoder?

Please see the separate file usage.txt.


5. How do I write a new speech engine handler for wxTextToSpeech?

Please see the separate file handlers.txt.


6. Why is kttsd not supported?

I haven't been able to get kttsd working with a fresh Kubuntu 8.10 install.
KMouth produces QObject error messages and not a lot else. Using dcop
and qdbus to invoke speech also failed, though festival --tts produced
some stuttering output under VMware. Documentation seems minimal
and the KDE speech API appears to be in flux.

Help on this will be very welcome.


7. Why are gnome-speech and Speech Dispatcher not supported?

I'm currently looking into these; gnome-speech's say (say-epos) command
seems lacking some basic functionality such as speaking a file.
Speech Dispatcher's spd-say function seems much better.

Do we need a new gnome-speech client that has the functionality we
need, or can we dynamically load the gnome-speech library, or
is there some other method we can use?

Compared with using an engine such as eSpeak or Cepstral directly,
the above speech systems seem a bit clunky and hard to set up.


8. Why is the Apple Speech Manager not supported?

Help on this would be appreciated - there's a stub implementation
in tts_maxosx.h/cpp.

Meanwhile, eSpeak is available for Mac.


9. To-Do List

- API documentation

- consider addition to wxCode SVN

- further handlers - in particular for Mac, KDE and GNOME

- additional transformations to address weaknesses in particular
  systems, such as dates in eSpeak

- consider implementing string rendering to WAV, in addition
  to the current rendering of text files to WAV
  (add WAV filename parameter to Speak method)

- Investigate a uniform approach to markup languages (e.g. SSML)
  used by the different engines. Look into Apple's Embedded Speech Commands.
  Consider a class to build XML/SSML file from text and markup commands,
  to smooth out differences in speech engine markup

- Improve conversion from HTML, including an option to speak some HTML
  elements (so far the parser can add numbers to ordered lists and
  speak heading numbers). Add more translations from entities to
  appopriate words or phrases.

- further properties for customizing parameters, in particular
  changing the language

- property editor so the user can edit all properties of the current
  engine (similar to Advanced tab in Windows device properties)

- better/uniform method of specifying pronunciation of words and phrases

- implement speech events. This will only work for certain speech engines,
  in particular those that don't use a simple piped process to speak text
  (we can only generate "started speaking" and "stopped speaking" events
  for these).

- general review of speech systems on various platforms, and
  improvement of wxTextToSpeech API

- Should probably convert pronunciation table to native lexicon where applicable.

- Use bookmarks to allow synchronisation of display and current spoken text,
  at least on SAPI.

- Implement Skip(); again, probably only on SAPI, currently.
