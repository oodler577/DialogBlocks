# Microsoft Developer Studio Project File - Name="guide_noaui" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=guide_noaui - Win32 Debug 28
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "guide_noaui.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "guide_noaui.mak" CFG="guide_noaui - Win32 Debug 28"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "guide_noaui - Win32 Release 26" (based on "Win32 (x86) Static Library")
!MESSAGE "guide_noaui - Win32 Debug 26" (based on "Win32 (x86) Static Library")
!MESSAGE "guide_noaui - Win32 Debug 26 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "guide_noaui - Win32 Release 26 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "guide_noaui - Win32 Debug 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "guide_noaui - Win32 Release 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "guide_noaui - Win32 Release 28" (based on "Win32 (x86) Static Library")
!MESSAGE "guide_noaui - Win32 Debug 28" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "guide_noaui - Win32 Release 26"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "guide___Win32_Release_26"
# PROP BASE Intermediate_Dir "guide___Win32_Release_26"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release26"
# PROP Intermediate_Dir "Release26"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GX /O1 /Ob2 /I "$(WXWIN253)/lib/vc_lib/msw" /I "$(WXWIN253)/lib/msw" /I "$(WXWIN253)/include" /I "../include" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN26)/lib/vc_lib/msw" /I "$(WXWIN26)/lib/msw" /I "$(WXWIN26)/include" /I "../include" /I "../../aui/include" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\253\guide_noaui.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\26\guide_noaui.lib"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Debug 26"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "guide___Win32_Debug_26"
# PROP BASE Intermediate_Dir "guide___Win32_Debug_26"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug26"
# PROP Intermediate_Dir "Debug26"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GX /Z7 /Od /I "$(WXWIN253)/lib/vc_lib/mswd" /I "$(WXWIN253)/lib/mswd" /I "$(WXWIN253)/include" /I "../include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN26)/lib/vc_lib/mswd" /I "$(WXWIN26)/lib/mswd" /I "$(WXWIN26)/include" /I "$(WXWIN26)/src/zlib" /I "../include" /I "../../aui/include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\253\guided.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\26\guided.lib"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Debug 26 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "guide___Win32_Debug_26_Unicode"
# PROP BASE Intermediate_Dir "guide___Win32_Debug_26_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "DebugUnicode"
# PROP Intermediate_Dir "Debug26Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GX /Z7 /Od /I "$(WXWIN26)/lib/vc_lib/mswd" /I "$(WXWIN26)/lib/mswd" /I "$(WXWIN26)/include" /I "../include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN26)/lib/vc_lib/mswud" /I "$(WXWIN26)/include" /I "../include" /I "../../aui/include" /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\26\guided.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\26\guideud.lib"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Release 26 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "guide___Win32_Release_26_Unicode"
# PROP BASE Intermediate_Dir "guide___Win32_Release_26_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release26Unicode"
# PROP Intermediate_Dir "Release26Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GX /O1 /Ob2 /I "$(WXWIN26)/lib/vc_lib/msw" /I "$(WXWIN26)/lib/msw" /I "$(WXWIN26)/include" /I "../include" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN26)/lib/vc_lib/mswu" /I "$(WXWIN26)/include" /I "../include" /I "../../aui/include" /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\26\guide_noaui.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\26\guideu.lib"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Debug 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "guide___Win32_Debug_28_Unicode"
# PROP BASE Intermediate_Dir "guide___Win32_Debug_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28UnicodeNoAUI"
# PROP Intermediate_Dir "Debug28UnicodeNoAUI"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../include" /I "../.." /D pmUSE_AUI=0 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\28\guideudaui.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\28NoAUI\guideud.lib"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Release 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "guide___Win32_Release_28_Unicode"
# PROP BASE Intermediate_Dir "guide___Win32_Release_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28UnicodeNoAUI"
# PROP Intermediate_Dir "Release28UnicodeNoAUI"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../include" /D pmUSE_AUI=0 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\28\guideuaui.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\28NoAUI\guideu.lib"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Release 28"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "guide___Win32_Release_28"
# PROP BASE Intermediate_Dir "guide___Win32_Release_28"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28"
# PROP Intermediate_Dir "Release28"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/msw" /I "$(WXWIN28)/include" /I "../include" /D pmUSE_AUI=0 /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\28\guideu.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\28NoAUI\guide.lib"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Debug 28"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "guide_noaui___Win32_Debug_28"
# PROP BASE Intermediate_Dir "guide_noaui___Win32_Debug_28"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28"
# PROP Intermediate_Dir "Debug28"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN26)/lib/vc_lib/mswd" /I "$(WXWIN26)/lib/mswd" /I "$(WXWIN26)/include" /I "$(WXWIN26)/src/zlib" /I "../include" /I "../../aui/include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswd" /I "$(WXWIN28)/lib/mswd" /I "$(WXWIN28)/include" /I "$(WXWIN28)/src/zlib" /I "../include" /I "../../aui/include" /D pmUSE_AUI=0 /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\26\guided.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\28NoAUI\guided.lib"

!ENDIF 

# Begin Target

# Name "guide_noaui - Win32 Release 26"
# Name "guide_noaui - Win32 Debug 26"
# Name "guide_noaui - Win32 Debug 26 Unicode"
# Name "guide_noaui - Win32 Release 26 Unicode"
# Name "guide_noaui - Win32 Debug 28 Unicode"
# Name "guide_noaui - Win32 Release 28 Unicode"
# Name "guide_noaui - Win32 Release 28"
# Name "guide_noaui - Win32 Debug 28"
# Begin Group "Header files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\include\guide\pmcontain.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmdialogs.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmdoctemplate.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmdocview.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmfolder.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmframe.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmhtmldoc.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmhtmlfolder.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmhtmlparser.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmimage.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmmodule.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmpch.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmprint.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmproject.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmprojman.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmreportctrl.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmroot.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmsearch.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmsettings.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmsplitwin.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmsymbols.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmtabctrl.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmtextfolder.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmtextnote.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmtreectrl.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmurl.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmutils.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmwelcome.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmworkspace.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\pmxmlconfig.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\txtstrmex.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\valconfig.h
# End Source File
# Begin Source File

SOURCE=..\include\guide\xpmwriter.h
# End Source File
# End Group
# Begin Group "Source files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\pmcontain.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmdialogs.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmdoctemplate.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmdocview.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmfolder.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmframe.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmhtmldoc.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmhtmlfolder.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmhtmlparser.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmimage.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmmodule.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmprint.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmproject.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmprojman.cpp
# ADD CPP /Yc"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmreportctrl.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmroot.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmsearch.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmsettings.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmsplitwin.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmtabctrl.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmtextfolder.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmtextnote.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmtreectrl.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmurl.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmutils.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmwelcome.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmworkspace.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\pmxmlconfig.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\txtstrmex.cpp

!IF  "$(CFG)" == "guide_noaui - Win32 Release 26"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Debug 26"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Debug 26 Unicode"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Release 26 Unicode"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Debug 28 Unicode"

# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Release 28 Unicode"

# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Release 28"

# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide_noaui - Win32 Debug 28"

# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\valconfig.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# Begin Source File

SOURCE=.\xpmwriter.cpp
# ADD CPP /Yu"guide/pmpch.h"
# End Source File
# End Group
# Begin Group "Docs"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\docs\notes.txt
# End Source File
# End Group
# End Target
# End Project
