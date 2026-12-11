# Microsoft Developer Studio Project File - Name="tts" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=tts - Win32 Debug 29 Unicode
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "tts.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "tts.mak" CFG="tts - Win32 Debug 29 Unicode"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "tts - Win32 Debug 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "tts - Win32 Release 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "tts - Win32 Debug 28 Enh Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "tts - Win32 Release 28 Enh Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "tts - Win32 Debug 29 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "tts - Win32 Release 29 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "tts - Win32 Debug 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "tts___Win32_Debug_28_Unicode"
# PROP BASE Intermediate_Dir "tts___Win32_Debug_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28Unicode"
# PROP Intermediate_Dir "Debug28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"tts/tts_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\28\ttsudaui.lib"
# ADD LIB32 /nologo /out:"..\..\lib\tts_wx28ud.lib"

!ELSEIF  "$(CFG)" == "tts - Win32 Release 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "tts___Win32_Release_28_Unicode"
# PROP BASE Intermediate_Dir "tts___Win32_Release_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28Unicode"
# PROP Intermediate_Dir "Release28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"tts/tts_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\28\ttsuaui.lib"
# ADD LIB32 /nologo /out:"..\..\lib\tts_wx28u.lib"

!ELSEIF  "$(CFG)" == "tts - Win32 Debug 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "tts___Win32_Debug_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "tts___Win32_Debug_28_Enh_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Win32Debug28EnhUnicode"
# PROP Intermediate_Dir "Win32Debug28EnhUnicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"tts/tts_pch.h" /FD /c
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28ENH)/lib/vc_lib/mswud" /I "$(WXWIN28ENH)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"tts/tts_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\tts_wx28ud.lib"
# ADD LIB32 /nologo /out:"..\..\lib\tts_wx28Enhud.lib"

!ELSEIF  "$(CFG)" == "tts - Win32 Release 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "tts___Win32_Release_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "tts___Win32_Release_28_Enh_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28EnhUnicode"
# PROP Intermediate_Dir "Release28EnhUnicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"tts/tts_pch.h" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28ENH)/lib/vc_lib/mswu" /I "$(WXWIN28ENH)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"tts/tts_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\tts_wx28u.lib"
# ADD LIB32 /nologo /out:"..\..\lib\tts_wx28Enhu.lib"

!ELSEIF  "$(CFG)" == "tts - Win32 Debug 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "tts___Win32_Debug_29_Unicode"
# PROP BASE Intermediate_Dir "tts___Win32_Debug_29_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug29Unicode"
# PROP Intermediate_Dir "Debug29Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"tts/tts_pch.h" /FD /c
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN29)/lib/vc_lib/mswud" /I "$(WXWIN29)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"tts/tts_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\tts_wx28ud.lib"
# ADD LIB32 /nologo /out:"..\..\lib\tts_wx29ud.lib"

!ELSEIF  "$(CFG)" == "tts - Win32 Release 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "tts___Win32_Release_29_Unicode"
# PROP BASE Intermediate_Dir "tts___Win32_Release_29_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release29Unicode"
# PROP Intermediate_Dir "Release29Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"tts/tts_pch.h" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN29)/lib/vc_lib/mswu" /I "$(WXWIN29)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"tts/tts_pch.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\lib\tts_wx28u.lib"
# ADD LIB32 /nologo /out:"..\..\lib\tts_wx29u.lib"

!ENDIF 

# Begin Target

# Name "tts - Win32 Debug 28 Unicode"
# Name "tts - Win32 Release 28 Unicode"
# Name "tts - Win32 Debug 28 Enh Unicode"
# Name "tts - Win32 Release 28 Enh Unicode"
# Name "tts - Win32 Debug 29 Unicode"
# Name "tts - Win32 Release 29 Unicode"
# Begin Group "Header files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\include\tts\mp3encoder.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_batchencoder.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_cepstral.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_custompronunciationdialog.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_espeak.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_htmlparser.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_mp3settingsdialog.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_mp3settingspanel.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_pch.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_process.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_property.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_sapi.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_speechsettingsdialog.h
# End Source File
# Begin Source File

SOURCE=..\..\include\tts\tts_speechsettingspanel.h
# End Source File
# End Group
# Begin Group "Source files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\mp3encoder.cpp
# End Source File
# Begin Source File

SOURCE=.\tts.cpp
# ADD CPP /Yc"tts/tts_pch.h"
# End Source File
# Begin Source File

SOURCE=.\tts_batchencoder.cpp
# End Source File
# Begin Source File

SOURCE=.\tts_cepstral.cpp
# End Source File
# Begin Source File

SOURCE=.\tts_custompronunciationdialog.cpp
# End Source File
# Begin Source File

SOURCE=.\tts_espeak.cpp
# End Source File
# Begin Source File

SOURCE=.\tts_htmlparser.cpp
# End Source File
# Begin Source File

SOURCE=.\tts_mp3settingsdialog.cpp
# End Source File
# Begin Source File

SOURCE=.\tts_mp3settingspanel.cpp
# End Source File
# Begin Source File

SOURCE=.\tts_process.cpp
# End Source File
# Begin Source File

SOURCE=.\tts_property.cpp
# End Source File
# Begin Source File

SOURCE=.\tts_sapi.cpp
# End Source File
# Begin Source File

SOURCE=.\tts_speechsettingsdialog.cpp
# End Source File
# Begin Source File

SOURCE=.\tts_speechsettingspanel.cpp
# End Source File
# End Group
# Begin Group "Docs"

# PROP Default_Filter ""
# End Group
# End Target
# End Project
