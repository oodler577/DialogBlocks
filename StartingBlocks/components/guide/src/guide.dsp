# Microsoft Developer Studio Project File - Name="guide" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=guide - Win32 Debug 29 Unicode
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "guide.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "guide.mak" CFG="guide - Win32 Debug 29 Unicode"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "guide - Win32 Release" (based on "Win32 (x86) Static Library")
!MESSAGE "guide - Win32 Debug" (based on "Win32 (x86) Static Library")
!MESSAGE "guide - Win32 Debug 28 Unicode AUI" (based on "Win32 (x86) Static Library")
!MESSAGE "guide - Win32 Release 28 Unicode AUI" (based on "Win32 (x86) Static Library")
!MESSAGE "guide - Win32 Debug 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "guide - Win32 Release 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "guide - Win32 Release 28" (based on "Win32 (x86) Static Library")
!MESSAGE "guide - Win32 Debug 28" (based on "Win32 (x86) Static Library")
!MESSAGE "guide - Win32 Debug 29 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "guide - Win32 Release 29 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "guide - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_WINDOWS" /YX /FD /c
# ADD CPP /nologo /MD /W3 /GX /O1 /Ob2 /I "$(WXWIN)/lib/msw" /I "$(WXWIN)/include" /I "../include" /I "../../aui/include" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\lib\Dev\guide.lib"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /W3 /GX /Z7 /Od /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /YX /FD /c
# ADD CPP /nologo /MDd /W3 /GX /Z7 /Od /I "$(WXWIN)/lib/mswd" /I "$(WXWIN)/include" /I "../include" /I "../../aui/include" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809 /i "$(WXWIN)\include"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo
# ADD LIB32 /nologo /out:"..\..\..\lib\Dev\guided.lib"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "guide___Win32_Debug_28_Unicode_AUI"
# PROP BASE Intermediate_Dir "guide___Win32_Debug_28_Unicode_AUI"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28UnicodeAUI"
# PROP Intermediate_Dir "Debug28UnicodeAUI"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN26)/lib/vc_lib/mswud" /I "$(WXWIN26)/include" /I "../include" /I "../.." /I "$(STARTINGBLOCKS)/components/aui/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\26\guideudaui.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\28\guideudaui.lib"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "guide___Win32_Release_28_Unicode_AUI"
# PROP BASE Intermediate_Dir "guide___Win32_Release_28_Unicode_AUI"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28UnicodeAUI"
# PROP Intermediate_Dir "Release28UnicodeAUI"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN26)/lib/vc_lib/mswu" /I "$(WXWIN26)/include" /I "../include" /I "../../aui/include" /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\26\guideu.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\28\guideuaui.lib"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "guide___Win32_Debug_28_Unicode"
# PROP BASE Intermediate_Dir "guide___Win32_Debug_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28Unicode"
# PROP Intermediate_Dir "Debug28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../include" /I "../.." /I "$(STARTINGBLOCKS)/components/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\28\guideudaui.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\28\guideud.lib"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "guide___Win32_Release_28_Unicode"
# PROP BASE Intermediate_Dir "guide___Win32_Release_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28Unicode"
# PROP Intermediate_Dir "Release28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../include" /I "$(STARTINGBLOCKS)/components/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\28\guideuaui.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\28\guideu.lib"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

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
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/msw" /I "$(WXWIN28)/include" /I "../include" /D pmUSE_AUI=1 /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\28\guideu.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\28\guide.lib"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "guide___Win32_Debug_28"
# PROP BASE Intermediate_Dir "guide___Win32_Debug_28"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28"
# PROP Intermediate_Dir "Debug28"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswd" /I "$(WXWIN28)/include" /I "../include" /I "../.." /I "$(STARTINGBLOCKS)\components\wxhttpengine\include\wx" /D pmUSE_AUI=1 /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /Yu"anthemionutilsprec.h" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\28\guideud.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\28\guided.lib"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "guide___Win32_Debug_29_Unicode"
# PROP BASE Intermediate_Dir "guide___Win32_Debug_29_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug29Unicode"
# PROP Intermediate_Dir "Debug29Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "../include" /I "../.." /I "$(WXWIN29)/lib/vc_lib/mswud" /I "$(WXWIN29)/include" /I "$(STARTINGBLOCKS)/components/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\28\guideud.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\29\guideud.lib"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "guide___Win32_Release_29_Unicode"
# PROP BASE Intermediate_Dir "guide___Win32_Release_29_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "guide___Win32_Release_29_Unicode"
# PROP Intermediate_Dir "guide___Win32_Release_29_Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN29)/lib/vc_lib/mswu" /I "$(WXWIN29)/include" /I "../include" /I "$(STARTINGBLOCKS)/components/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\..\..\lib\28\guideu.lib"
# ADD LIB32 /nologo /out:"..\..\..\lib\29\guideu.lib"

!ENDIF 

# Begin Target

# Name "guide - Win32 Release"
# Name "guide - Win32 Debug"
# Name "guide - Win32 Debug 28 Unicode AUI"
# Name "guide - Win32 Release 28 Unicode AUI"
# Name "guide - Win32 Debug 28 Unicode"
# Name "guide - Win32 Release 28 Unicode"
# Name "guide - Win32 Release 28"
# Name "guide - Win32 Debug 28"
# Name "guide - Win32 Debug 29 Unicode"
# Name "guide - Win32 Release 29 Unicode"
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

SOURCE=..\include\guide\pmshortcut.h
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

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmdialogs.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmdoctemplate.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmdocview.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmfolder.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmframe.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmhtmldoc.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmhtmlfolder.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmhtmlparser.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmimage.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmmodule.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmprint.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmproject.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmprojman.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yc"guide/pmpch.h"
# ADD CPP /Yc"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yc"guide/pmpch.h"
# ADD CPP /Yc"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yc"guide/pmpch.h"
# ADD CPP /Yc"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yc"guide/pmpch.h"
# ADD CPP /Yc"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yc"guide/pmpch.h"
# ADD CPP /Yc"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yc"guide/pmpch.h"
# ADD CPP /Yc"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yc"guide/pmpch.h"
# ADD CPP /Yc"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yc"guide/pmpch.h"
# ADD CPP /Yc"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmreportctrl.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmroot.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmsearch.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmsettings.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmshortcut.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmsplitwin.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmtabctrl.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmtextfolder.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmtextnote.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmtreectrl.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmurl.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmutils.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmwelcome.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmworkspace.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\pmxmlconfig.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\txtstrmex.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\valconfig.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\xpmwriter.cpp

!IF  "$(CFG)" == "guide - Win32 Release"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode AUI"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 28"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ELSEIF  "$(CFG)" == "guide - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"guide/pmpch.h"
# ADD CPP /Yu"guide/pmpch.h"

!ENDIF 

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
