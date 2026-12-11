# Microsoft Developer Studio Project File - Name="dialogblocks" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=dialogblocks - Win32 Debug 29 Unicode
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "dialogblocks.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "dialogblocks.mak" CFG="dialogblocks - Win32 Debug 29 Unicode"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "dialogblocks - Win32 Debug 28 Unicode" (based on "Win32 (x86) Application")
!MESSAGE "dialogblocks - Win32 Release 28 Unicode" (based on "Win32 (x86) Application")
!MESSAGE "dialogblocks - Win32 Release 28" (based on "Win32 (x86) Application")
!MESSAGE "dialogblocks - Win32 Debug 29 Unicode" (based on "Win32 (x86) Application")
!MESSAGE "dialogblocks - Win32 Release 29 Unicode" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "dialogblocks___Win32_Debug_28_Unicode"
# PROP BASE Intermediate_Dir "dialogblocks___Win32_Debug_28_Unicode"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28Unicode"
# PROP Intermediate_Dir "Debug28Unicode"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GR /GX /Zi /Od /I "$(WXWIN28)/include" /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)\contrib\include" /I "$(WXWIN28)\lib\mswd" /I "../../../components/utils/src" /I "../../../components/filebrowser/include" /I "../include" /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)/components/helpctrlex" /I "$(STARTINGBLOCKS)/components/contrib/include" /I "$(STARTINGBLOCKS)/components" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MDd /W3 /Gm /GR /GX /Zi /Od /I "$(WXWIN28)/include" /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)\contrib\include" /I "$(WXWIN28)\lib\mswd" /I "../../../components/utils/src" /I "../../../components/include" /I "../include" /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)/components/helpctrlex" /I "$(STARTINGBLOCKS)/components/contrib/include" /I "$(STARTINGBLOCKS)/components/include" /I "$(STARTINGBLOCKS)/components/utils/src" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "_DEBUG"
# ADD RSC /l 0x809 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 winmm.lib wxbase28ud.lib wxmsw28ud_core.lib wxmsw28ud_adv.lib wxmsw28ud_html.lib wxbase28ud_xml.lib wxmsw28ud_aui.lib wxjpegd.lib wxtiffd.lib wxpngd.lib wxzlibd.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib guideudaui.lib wxmsw28ud_stc.lib wxmsw28ud_xrc.lib wxexpatd.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN28)\lib" /libpath:"$(GUIDELIB)/../../lib/28" /libpath:"$(WXWIN28)\lib\vc_lib"
# SUBTRACT BASE LINK32 /map
# ADD LINK32 winmm.lib wxbase28ud.lib wxmsw28ud_core.lib wxmsw28ud_qa.lib wxmsw28ud_adv.lib wxmsw28ud_richtext.lib wxmsw28ud_html.lib wxbase28ud_xml.lib wxmsw28ud_aui.lib wxmsw28ud_media.lib wxjpegd.lib wxtiffd.lib wxpngd.lib wxzlibd.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib guideud.lib wxmsw28ud_stc.lib wxmsw28ud_xrc.lib wxexpatd.lib wxbase28ud_net.lib iptklib_wx28ud.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN28)\lib" /libpath:"$(GUIDELIB)/../../lib/28" /libpath:"../../../components/lib" /libpath:"$(WXWIN28)\lib\vc_lib"
# SUBTRACT LINK32 /map

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "dialogblocks___Win32_Release_28_Unicode"
# PROP BASE Intermediate_Dir "dialogblocks___Win32_Release_28_Unicode"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28Unicode"
# PROP Intermediate_Dir "Release28Unicode"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28)\include" /I "$(WXWIN28)\lib\vc_lib\mswu" /I "$(WXWIN28)\contrib\include" /I "../../../components/utils/src" /I "../../../components/filebrowser/include" /I "../include" /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)/components/helpctrlex" /I "$(STARTINGBLOCKS)/components/contrib/include" /D "_UNICODE" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WXMSW__" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)\include" /I "$(WXWIN28)\lib\vc_lib\mswu" /I "$(WXWIN28)\contrib\include" /I "../../../components/utils/src" /I "../../../components/include" /I "../include" /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)/components/helpctrlex" /I "$(STARTINGBLOCKS)/components/contrib/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WXMSW__" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "NDEBUG"
# ADD RSC /l 0x809 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 winmm.lib wxbase28u.lib wxmsw28u_core.lib wxmsw28u_adv.lib wxmsw28u_html.lib wxbase28u_xml.lib wxmsw28u_aui.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib guideuaui.lib wxmsw28u_stc.lib wxmsw28u_xrc.lib wxexpat.lib /nologo /subsystem:windows /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN28)\lib" /libpath:"$(GUIDELIB)/../../lib/28" /libpath:"$(WXWIN28)\lib\vc_lib"
# ADD LINK32 winmm.lib wxmsw28u_qa.lib wxbase28u.lib wxmsw28u_core.lib wxmsw28u_adv.lib wxmsw28u_richtext.lib wxmsw28u_html.lib wxbase28u_xml.lib wxmsw28u_aui.lib wxmsw28u_media.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib guideu.lib wxmsw28u_stc.lib wxmsw28u_xrc.lib wxexpat.lib wxbase28u_net.lib iptklib_wx28u.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN28)\lib" /libpath:"$(GUIDELIB)/../../lib/28" /libpath:"../../../components/lib" /libpath:"$(WXWIN28)\lib\vc_lib"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "dialogblocks___Win32_Release_28"
# PROP BASE Intermediate_Dir "dialogblocks___Win32_Release_28"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28"
# PROP Intermediate_Dir "Release28"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28)\include" /I "$(WXWIN28)\lib\vc_lib\mswu" /I "$(WXWIN28)\contrib\include" /I "../../../components/utils/src" /I "../../../components/filebrowser/include" /I "../include" /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)/components/helpctrlex" /I "$(STARTINGBLOCKS)/components/contrib/include" /D DEVELOPMENT_VERSION=1 /D pmUSE_AUI=1 /D "_UNICODE" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WXMSW__" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)\include" /I "$(WXWIN28)\lib\vc_lib\msw" /I "$(WXWIN28)\contrib\include" /I "../../../components/utils/src" /I "../../../components/filebrowser/include" /I "../include" /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)/components/helpctrlex" /I "$(STARTINGBLOCKS)/components/contrib/include" /D pmUSE_AUI=1 /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WXMSW__" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "NDEBUG"
# ADD RSC /l 0x809 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 winmm.lib wxbase28u.lib wxmsw28u_core.lib wxmsw28u_adv.lib wxmsw28u_richtext.lib wxmsw28u_html.lib wxbase28u_xml.lib wxmsw28u_aui.lib wxmsw28u_media.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib guideu.lib wxmsw28u_stc.lib wxmsw28u_xrc.lib wxexpat.lib /nologo /subsystem:windows /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN28)\lib" /libpath:"$(GUIDELIB)/../../lib/28" /libpath:"$(WXWIN28)\lib\vc_lib"
# ADD LINK32 winmm.lib wxmsw28_qa.lib wxbase28.lib wxmsw28_core.lib wxmsw28_adv.lib wxmsw28_richtext.lib wxmsw28_html.lib wxbase28_xml.lib wxmsw28_aui.lib wxmsw28_media.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib guide.lib wxmsw28_stc.lib wxmsw28_xrc.lib wxexpat.lib wxbase28_net.lib iptk lib_wx28.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN28)\lib" /libpath:"$(GUIDELIB)/../../lib/28" /libpath:"../../../components/lib" /libpath:"$(WXWIN28)\lib\vc_lib"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "dialogblocks___Win32_Debug_29_Unicode"
# PROP BASE Intermediate_Dir "dialogblocks___Win32_Debug_29_Unicode"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug29Unicode"
# PROP Intermediate_Dir "Debug29Unicode"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MDd /W3 /Gm /GR /GX /Zi /Od /I "$(WXWIN28)/include" /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)\contrib\include" /I "$(WXWIN28)\lib\mswd" /I "../../../components/utils/src" /I "../../../components/include" /I "../include" /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)/components/helpctrlex" /I "$(STARTINGBLOCKS)/components/contrib/include" /I "$(STARTINGBLOCKS)/components/include" /I "$(STARTINGBLOCKS)/components/utils/src" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MDd /W3 /Gm /GR /GX /Zi /Od /I "$(WXWIN29)\lib\mswd" /I "../../../components/utils/src" /I "../../../components/include" /I "../include" /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)/components/helpctrlex" /I "$(STARTINGBLOCKS)/components/include" /I "$(STARTINGBLOCKS)/components/utils/src" /I "$(WXWIN29)/lib/vc_lib/mswud" /I "$(WXWIN29)/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "_DEBUG"
# ADD RSC /l 0x809 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 winmm.lib wxbase28ud.lib wxmsw28ud_core.lib wxmsw28ud_qa.lib wxmsw28ud_adv.lib wxmsw28ud_richtext.lib wxmsw28ud_html.lib wxbase28ud_xml.lib wxmsw28ud_aui.lib wxmsw28ud_media.lib wxjpegd.lib wxtiffd.lib wxpngd.lib wxzlibd.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib guideud.lib wxmsw28ud_stc.lib wxmsw28ud_xrc.lib wxexpatd.lib wxbase28ud_net.lib iptklib_wx28ud.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN28)\lib" /libpath:"$(GUIDELIB)/../../lib/28" /libpath:"../../../components/lib" /libpath:"$(WXWIN28)\lib\vc_lib"
# SUBTRACT BASE LINK32 /map
# ADD LINK32 winmm.lib wxbase29ud.lib wxmsw29ud_core.lib wxmsw29ud_qa.lib wxmsw29ud_adv.lib wxmsw29ud_richtext.lib wxmsw29ud_html.lib wxbase29ud_xml.lib wxmsw29ud_aui.lib wxmsw29ud_media.lib wxjpegd.lib wxtiffd.lib wxpngd.lib wxzlibd.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib guideud.lib wxmsw29ud_stc.lib wxmsw29ud_xrc.lib wxexpatd.lib wxbase29ud_net.lib wxscintillad.lib wxmsw29ud_propgrid.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libcd.lib" /nodefaultlib:"libcid.lib" /nodefaultlib:"msvcrt.lib" /pdbtype:sept /libpath:"$(WXWIN29)\lib" /libpath:"$(GUIDELIB)/../../lib/29" /libpath:"../../../components/lib" /libpath:"$(WXWIN29)\lib\vc_lib"
# SUBTRACT LINK32 /map

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "dialogblocks___Win32_Release_29_Unicode"
# PROP BASE Intermediate_Dir "dialogblocks___Win32_Release_29_Unicode"
# PROP BASE Ignore_Export_Lib 0
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release29Unicode"
# PROP Intermediate_Dir "Release29Unicode"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28)\include" /I "$(WXWIN28)\lib\vc_lib\mswu" /I "$(WXWIN28)\contrib\include" /I "../../../components/utils/src" /I "../../../components/include" /I "../include" /I "$(GUIDELIB)/include" /I "$(STARTINGBLOCKS)/components/helpctrlex" /I "$(STARTINGBLOCKS)/components/contrib/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WXMSW__" /FD /c
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN29)\include" /I "$(WXWIN29)\lib\vc_lib\mswu" /I "$(WXWIN29)\contrib\include" /I "../../../components/utils/src" /I "../../../components/include" /I "../include" /I "$(GUIDELIB)/include" /D pmUSE_AUI=1 /D "_UNICODE" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /D "__WXMSW__" /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o "NUL" /win32
# ADD BASE RSC /l 0x809 /d "NDEBUG"
# ADD RSC /l 0x809 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 winmm.lib wxmsw28u_qa.lib wxbase28u.lib wxmsw28u_core.lib wxmsw28u_adv.lib wxmsw28u_richtext.lib wxmsw28u_html.lib wxbase28u_xml.lib wxmsw28u_aui.lib wxmsw28u_media.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib guideu.lib wxmsw28u_stc.lib wxmsw28u_xrc.lib wxexpat.lib wxbase28u_net.lib iptklib_wx28u.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN28)\lib" /libpath:"$(GUIDELIB)/../../lib/28" /libpath:"../../../components/lib" /libpath:"$(WXWIN28)\lib\vc_lib"
# ADD LINK32 winmm.lib wxmsw29u_qa.lib wxbase29u.lib wxmsw29u_core.lib wxmsw29u_adv.lib wxmsw29u_richtext.lib wxmsw29u_html.lib wxbase29u_xml.lib wxmsw29u_aui.lib wxmsw29u_media.lib wxjpeg.lib wxtiff.lib wxpng.lib wxzlib.lib kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib comctl32.lib rpcrt4.lib wsock32.lib wininet.lib guideu.lib wxmsw29u_stc.lib wxmsw29u_xrc.lib wxexpat.lib wxbase29u_net.lib wxscintilla.lib wxmsw29u_propgrid.lib /nologo /subsystem:windows /debug /machine:I386 /nodefaultlib:"libc.lib" /nodefaultlib:"libci.lib" /nodefaultlib:"msvcrtd.lib" /libpath:"$(WXWIN29)\lib" /libpath:"$(GUIDELIB)/../../lib/29" /libpath:"../../../components/lib" /libpath:"$(WXWIN29)\lib\vc_lib"

!ENDIF 

# Begin Target

# Name "dialogblocks - Win32 Debug 28 Unicode"
# Name "dialogblocks - Win32 Release 28 Unicode"
# Name "dialogblocks - Win32 Release 28"
# Name "dialogblocks - Win32 Debug 29 Unicode"
# Name "dialogblocks - Win32 Release 29 Unicode"
# Begin Group "Source files"

# PROP Default_Filter ""
# Begin Group "Standard proxy files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\wbproxy.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbproxy.h
# End Source File
# Begin Source File

SOURCE=.\wbproxyapp.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbproxyapp.h
# End Source File
# Begin Source File

SOURCE=.\wbproxyauitoolbar.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbproxyauitoolbar.h
# End Source File
# Begin Source File

SOURCE=.\wbproxybooks.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbproxybooks.h
# End Source File
# Begin Source File

SOURCE=.\wbproxycontrols.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbproxycontrols.h
# End Source File
# Begin Source File

SOURCE=.\wbproxycontrolsadv.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbproxycontrolsadv.h
# End Source File
# Begin Source File

SOURCE=.\wbproxyframe.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbproxyframe.h
# End Source File
# Begin Source File

SOURCE=.\wbproxypickers.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbproxypickers.h
# End Source File
# Begin Source File

SOURCE=.\wbproxysizers.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbproxytoolbar.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbproxytoolbar.h
# End Source File
# Begin Source File

SOURCE=.\wbproxywindows.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbproxywindowsaui.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbproxywindowsaui.h
# End Source File
# End Group
# Begin Group "Source editing files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\codeeditor.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\codeeditor.h
# End Source File
# Begin Source File

SOURCE=.\sourcefile.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\sourcefile.h
# End Source File
# Begin Source File

SOURCE=.\wbclassmanager.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbclassmanager.h
# End Source File
# Begin Source File

SOURCE=.\wbcodeeditorpropdlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbcodeeditorpropdlg.h
# End Source File
# Begin Source File

SOURCE=.\wbdataexchangeclassmanager.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbdataexchangeclassmanager.h
# End Source File
# Begin Source File

SOURCE=.\wbsourceeditor.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbsourceeditor.h
# End Source File
# End Group
# Begin Group "Registration files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\regdialog.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\regdialog.h
# End Source File
# Begin Source File

SOURCE=.\wbfeatures.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbfeatures.h
# End Source File
# End Group
# Begin Group "Utility files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\datedialog.cpp
# End Source File
# Begin Source File

SOURCE=.\datedialog.h
# End Source File
# Begin Source File

SOURCE=.\dbinstallation.cpp
# End Source File
# Begin Source File

SOURCE=.\dbinstallation.h
# End Source File
# Begin Source File

SOURCE=.\importimagedlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\importimagedlg.h
# End Source File
# Begin Source File

SOURCE=.\wbutils.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbutils.h
# End Source File
# End Group
# Begin Group "Settings files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\customcmddlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\customcmddlg.h
# End Source File
# Begin Source File

SOURCE=.\customcmdsettingspage.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\customcmdsettingspage.h
# End Source File
# Begin Source File

SOURCE=.\wbaddconfigdlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbaddconfigdlg.h
# End Source File
# Begin Source File

SOURCE=.\wbcompilerpathdlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbcompilerpathdlg.h
# End Source File
# Begin Source File

SOURCE=.\wbconfigpage.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbconfigpage.h
# End Source File
# Begin Source File

SOURCE=.\wbcustomcontroldlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbcustomcontroldlg.h
# End Source File
# Begin Source File

SOURCE=.\wbcustomcontrolpage.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbcustomcontrolpage.h
# End Source File
# Begin Source File

SOURCE=.\wbdefaultspage.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbdefaultspage.h
# End Source File
# Begin Source File

SOURCE=.\wbeditorsettingspage.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbeditorsettingspage.h
# End Source File
# Begin Source File

SOURCE=.\wbformattingsettings.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbformattingsettings.h
# End Source File
# Begin Source File

SOURCE=.\wbgeneralsettingspage.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbgeneralsettingspage.h
# End Source File
# Begin Source File

SOURCE=.\wbhelpsettingspage.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbhelpsettingspage.h
# End Source File
# Begin Source File

SOURCE=.\wbpathsettingspage.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbpathsettingspage.h
# End Source File
# Begin Source File

SOURCE=.\wbreassigndialog.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbreassigndialog.h
# End Source File
# Begin Source File

SOURCE=.\wbresourcesettingspage.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbresourcesettingspage.h
# End Source File
# Begin Source File

SOURCE=.\wbsettings.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbsettings.h
# End Source File
# Begin Source File

SOURCE=.\wbstandardconfigsdlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbstandardconfigsdlg.h
# End Source File
# Begin Source File

SOURCE=.\wbstylespage.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbstylespage.h
# End Source File
# Begin Source File

SOURCE=.\wbtemplatesettingspage.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbtemplatesettingspage.h
# End Source File
# Begin Source File

SOURCE=.\wbxrcsettingspage.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbxrcsettingspage.h
# End Source File
# End Group
# Begin Group "Property editor files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\wbpropeditor.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbpropeditor.h
# End Source File
# End Group
# Begin Group "Setup wizard files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\wbgettingstartedcompilerpage.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbgettingstartedcompilerpage.h
# End Source File
# Begin Source File

SOURCE=.\wbgettingstartedfinalpage.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbgettingstartedfinalpage.h
# End Source File
# Begin Source File

SOURCE=.\wbgettingstartedinitialpage.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbgettingstartedinitialpage.h
# End Source File
# Begin Source File

SOURCE=.\wbgettingstartedlocationspage.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbgettingstartedlocationspage.h
# End Source File
# Begin Source File

SOURCE=.\wbgettingstartedversionpage.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbgettingstartedversionpage.h
# End Source File
# Begin Source File

SOURCE=.\wbgettingstartedwizard.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbgettingstartedwizard.h
# End Source File
# End Group
# Begin Group "Element files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\wbelementctrl.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbelementctrl.h
# End Source File
# Begin Source File

SOURCE=.\wbelementderivationdlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbelementderivationdlg.h
# End Source File
# Begin Source File

SOURCE=.\wbelementdescriptiondlg.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbelementdescriptiondlg.h
# End Source File
# Begin Source File

SOURCE=.\wbelementdescriptions.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbelementdescriptions.h
# End Source File
# Begin Source File

SOURCE=.\wbelementselectionpanel.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbelementselectionpanel.h
# End Source File
# Begin Source File

SOURCE=.\wbelementselector.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbelementselector.h
# End Source File
# Begin Source File

SOURCE=.\wbtoolkit.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbtoolkit.h
# End Source File
# Begin Source File

SOURCE=.\wbtoolkit_iphone.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbtoolkit_iphone.h
# End Source File
# Begin Source File

SOURCE=.\wbtoolkit_standard.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbtoolkit_standard.h
# End Source File
# End Group
# Begin Group "Dialog files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\regeneratedialog.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\regeneratedialog.h
# End Source File
# Begin Source File

SOURCE=.\wbaddfunctiondialog.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbaddfunctiondialog.h
# End Source File
# Begin Source File

SOURCE=.\wbexpandvariablesdlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbexpandvariablesdlg.h
# End Source File
# Begin Source File

SOURCE=.\wbimportconfigdlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbimportconfigdlg.h
# End Source File
# Begin Source File

SOURCE=.\wbintegritycheckeroptionsdlg.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbintegritycheckeroptionsdlg.h
# End Source File
# Begin Source File

SOURCE=.\wbnewappdlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbnewappdlg.h
# End Source File
# Begin Source File

SOURCE=.\wbnewdialog.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbnewdialog.h
# End Source File
# Begin Source File

SOURCE=.\wbnewproject.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbnewproject.h
# End Source File
# Begin Source File

SOURCE=.\wbnewprojectwizard.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbnewprojectwizard.h
# End Source File
# Begin Source File

SOURCE=.\wbremovefunction.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbremovefunction.h
# End Source File
# Begin Source File

SOURCE=.\wbversionconflictdlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbversionconflictdlg.h
# End Source File
# Begin Source File

SOURCE=.\welcomedlg.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\welcomedlg.h
# End Source File
# End Group
# Begin Group "Emulator files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\wbframeemulator.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbframeemulator.h
# End Source File
# Begin Source File

SOURCE=.\wbpropsheetemulator.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbpropsheetemulator.h
# End Source File
# Begin Source File

SOURCE=.\wbwizard.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbwizard.h
# End Source File
# End Group
# Begin Group "Panel files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\eventeditor.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\eventeditor.h
# End Source File
# Begin Source File

SOURCE=.\variableeditor.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\variableeditor.h
# End Source File
# Begin Source File

SOURCE=.\wbdebugger.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbdebugger.h
# End Source File
# Begin Source File

SOURCE=.\wbintegritychecker.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbintegritychecker.h
# End Source File
# Begin Source File

SOURCE=.\wbintegritycheckerpanel.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbintegritycheckerpanel.h
# End Source File
# Begin Source File

SOURCE=.\wbsupportbrowser.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbsupportbrowser.h
# End Source File
# End Group
# Begin Group "XRC files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\wbrcimporter.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbrcimporter.h
# End Source File
# Begin Source File

SOURCE=.\wbxrcexporter.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbxrcexporter.h
# End Source File
# Begin Source File

SOURCE=.\wxrc.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wxrc.h
# End Source File
# End Group
# Begin Group "Task files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\wbdataexchangewizard.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\wbdataexchangewizard.h
# End Source File
# End Group
# Begin Group "iPhone proxy files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\iphone_app.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\iphone_app.h
# End Source File
# Begin Source File

SOURCE=.\iphone_basiccontrols.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\iphone_basiccontrols.h
# End Source File
# Begin Source File

SOURCE=.\iphone_containers.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\iphone_containers.h
# End Source File
# Begin Source File

SOURCE=.\iphone_frame.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\iphone_frame.h
# End Source File
# Begin Source File

SOURCE=.\iphone_frameemulator.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\iphone_frameemulator.h
# End Source File
# End Group
# Begin Group "Snippets"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\snippets.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\snippets.h
# End Source File
# Begin Source File

SOURCE=.\snippetsdialog.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\snippetsdialog.h
# End Source File
# End Group
# Begin Group "Shareware files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\shareware\md5.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\shareware\md5.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\shareware\shareware.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\shareware\shareware.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\dbprec.h
# End Source File
# Begin Source File

SOURCE=.\dialogblocks.cpp
# SUBTRACT BASE CPP /YX /Yc
# ADD CPP /Yc"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\dialogblocks.h
# End Source File
# Begin Source File

SOURCE=.\dialogblocks.rc

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# PROP BASE Intermediate_Dir "Debug253"
# PROP Intermediate_Dir "Debug28Unicode"
# ADD BASE RSC /l 0x809 /i "$(WXWIN26)\include"
# ADD RSC /l 0x809 /i "$(WXWIN28)\include"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# PROP BASE Intermediate_Dir "Release26"
# PROP Intermediate_Dir "Release28Unicode"
# ADD BASE RSC /l 0x809 /i "$(WXWIN26)\include"
# ADD RSC /l 0x809 /i "$(WXWIN28)\include"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

# PROP BASE Intermediate_Dir "Release26"
# PROP Intermediate_Dir "Release28"
# ADD BASE RSC /l 0x809 /i "$(WXWIN26)\include"
# ADD RSC /l 0x809 /i "$(WXWIN28)\include"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# PROP BASE Intermediate_Dir "Debug28Unicode"
# PROP Intermediate_Dir "Debug28Unicode"
# ADD BASE RSC /l 0x809 /i "$(WXWIN28)\include"
# ADD RSC /l 0x809 /i "$(WXWIN28)\include"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# PROP BASE Intermediate_Dir "Release28Unicode"
# PROP Intermediate_Dir "Release28Unicode"
# ADD BASE RSC /l 0x809 /i "$(WXWIN28)\include"
# ADD RSC /l 0x809 /i "$(WXWIN28)\include"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\propertystore.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"dbprec.h"
# ADD CPP /Yu"dbprec.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\propertystore.h
# End Source File
# Begin Source File

SOURCE=.\symbols.h
# End Source File
# Begin Source File

SOURCE=.\wbconfig.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbconfig.h
# End Source File
# Begin Source File

SOURCE=.\wbcustomcommand.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbcustomcommand.h
# End Source File
# Begin Source File

SOURCE=.\wbcustomcontrol.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbcustomcontrol.h
# End Source File
# Begin Source File

SOURCE=.\wbdocview.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbdocview.h
# End Source File
# Begin Source File

SOURCE=.\wbmodule.cpp
# ADD CPP /Yu"dbprec.h"
# End Source File
# Begin Source File

SOURCE=.\wbmodule.h
# End Source File
# End Group
# Begin Group "Docs"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\docs\bugreports.txt
# End Source File
# Begin Source File

SOURCE=..\..\..\docs\debugging.txt
# End Source File
# Begin Source File

SOURCE=..\docs\howtocompile.txt
# End Source File
# Begin Source File

SOURCE=..\docs\linux_distributions.txt
# End Source File
# Begin Source File

SOURCE=..\docs\log.txt
# End Source File
# Begin Source File

SOURCE=..\docs\notes.txt
# End Source File
# Begin Source File

SOURCE=..\..\..\docs\releases.txt
# End Source File
# Begin Source File

SOURCE=..\docs\suggestions.txt
# End Source File
# Begin Source File

SOURCE=..\docs\todo.txt
# End Source File
# Begin Source File

SOURCE=..\..\..\docs\wxchanges.txt
# End Source File
# End Group
# Begin Group "Resources"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\resources\about.htm
# End Source File
# Begin Source File

SOURCE=..\resources\dialogblockslogo.png
# End Source File
# Begin Source File

SOURCE=..\resources\folder.htm
# End Source File
# Begin Source File

SOURCE=..\resources\project.htm
# End Source File
# Begin Source File

SOURCE=..\resources\register.htm
# End Source File
# Begin Source File

SOURCE=..\resources\root.htm
# End Source File
# Begin Source File

SOURCE=..\resources\setupwizardnotes.htm
# End Source File
# Begin Source File

SOURCE=..\resources\Standard.snippets
# End Source File
# Begin Source File

SOURCE=..\resources\support.htm
# End Source File
# Begin Source File

SOURCE=..\resources\welcome.htm
# End Source File
# End Group
# Begin Group "Distribution"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\scripts\builddb
# End Source File
# Begin Source File

SOURCE=..\scripts\debian_control.in
# End Source File
# Begin Source File

SOURCE=..\scripts\debian_postinst.in
# End Source File
# Begin Source File

SOURCE=..\scripts\debian_prerm.in
# End Source File
# Begin Source File

SOURCE="..\scripts\DialogBlocks-Gentoo.ebuild"
# End Source File
# Begin Source File

SOURCE=".\dialogblocks-icons.r"
# End Source File
# Begin Source File

SOURCE=..\scripts\dialogblocks.applications
# End Source File
# Begin Source File

SOURCE=..\scripts\dialogblocks.desktop
# End Source File
# Begin Source File

SOURCE=.\dialogblocks.exe.manifest
# End Source File
# Begin Source File

SOURCE=..\scripts\dialogblocks.keys
# End Source File
# Begin Source File

SOURCE=..\scripts\dialogblocks.mime
# End Source File
# Begin Source File

SOURCE=.\dialogblocks.r
# End Source File
# Begin Source File

SOURCE=..\scripts\dialogblocks.spec
# End Source File
# Begin Source File

SOURCE=..\scripts\eeepc\dialogblocks_eeepc.xml
# End Source File
# Begin Source File

SOURCE=..\scripts\dialogblocks_mime.xml
# End Source File
# Begin Source File

SOURCE=..\scripts\distributions.inf
# End Source File
# Begin Source File

SOURCE=..\scripts\fixwxmakefile.sh
# End Source File
# Begin Source File

SOURCE=..\scripts\Info.plist
# End Source File
# Begin Source File

SOURCE=..\scripts\inno.txt
# End Source File
# Begin Source File

SOURCE=..\scripts\inno_bundle.txt
# End Source File
# Begin Source File

SOURCE=..\scripts\installdb
# End Source File
# Begin Source File

SOURCE=..\scripts\installdb_unicode
# End Source File
# Begin Source File

SOURCE=..\docs\license.txt
# End Source File
# Begin Source File

SOURCE=..\scripts\makedb
# End Source File
# Begin Source File

SOURCE=.\Makefile
# End Source File
# Begin Source File

SOURCE=..\scripts\makeinno.sh
# End Source File
# Begin Source File

SOURCE=..\scripts\makemacdist.sh
# End Source File
# Begin Source File

SOURCE=..\scripts\makesetup.sh
# End Source File
# Begin Source File

SOURCE=..\scripts\maketarball.sh
# End Source File
# Begin Source File

SOURCE="..\docs\readme-after.txt"
# End Source File
# Begin Source File

SOURCE="..\docs\readme-mac.txt"
# End Source File
# Begin Source File

SOURCE=..\docs\readme.txt
# End Source File
# Begin Source File

SOURCE=..\scripts\setup.var
# End Source File
# Begin Source File

SOURCE=..\scripts\setup_mac.var
# End Source File
# Begin Source File

SOURCE=..\scripts\setup_unix.var
# End Source File
# Begin Source File

SOURCE=..\scripts\source.rsp
# End Source File
# Begin Source File

SOURCE=..\scripts\source_translateable.rsp
# End Source File
# Begin Source File

SOURCE=..\scripts\version_inf.in
# End Source File
# Begin Source File

SOURCE="..\scripts\x-dialogblocks.desktop"
# End Source File
# End Group
# Begin Group "Web site"

# PROP Default_Filter ""
# Begin Group "packaging"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\website\writerscafepackaging\debian_control.in
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\debian_postinst.in
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\debian_prerm.in
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\Info.plist
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\inno.txt
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\installwc_unicode
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\makesetup.sh
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\maketarball.sh
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\setup.var
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\setup_mac.var
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\setup_unix.var
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\writerscafe.desktop
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\writerscafe.mime
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\writerscafe.spec
# End Source File
# Begin Source File

SOURCE=..\website\writerscafepackaging\writerscafe_mime.xml
# End Source File
# Begin Source File

SOURCE="..\website\writerscafepackaging\x-writerscafe.desktop"
# End Source File
# End Group
# Begin Source File

SOURCE=..\website\about.htm
# End Source File
# Begin Source File

SOURCE=..\website\aboutus.htm
# End Source File
# Begin Source File

SOURCE=..\website\buy.htm
# End Source File
# Begin Source File

SOURCE=..\website\changes.htm
# End Source File
# Begin Source File

SOURCE=..\website\css\dialogblocks.css
# End Source File
# Begin Source File

SOURCE=..\website\download.htm
# End Source File
# Begin Source File

SOURCE=..\website\download_old.htm
# End Source File
# Begin Source File

SOURCE=..\website\faq.htm
# End Source File
# Begin Source File

SOURCE=..\website\features.htm
# End Source File
# Begin Source File

SOURCE=..\website\gettingstarted.htm
# End Source File
# Begin Source File

SOURCE=..\website\imageblocks.htm
# End Source File
# Begin Source File

SOURCE=..\website\index.htm
# End Source File
# Begin Source File

SOURCE=..\website\links.htm
# End Source File
# Begin Source File

SOURCE=..\website\packaging.htm
# End Source File
# Begin Source File

SOURCE=..\website\screenshots.htm
# End Source File
# Begin Source File

SOURCE=..\website\support.htm
# End Source File
# Begin Source File

SOURCE=..\website\testimonials.htm
# End Source File
# Begin Source File

SOURCE=..\website\translations.htm
# End Source File
# End Group
# Begin Group "CD-ROM"

# PROP Default_Filter ""
# Begin Group "HelpBlocks"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\cdrom\helpblocks\about.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\aboutus.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\buy.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\download.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\faq.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\features.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\feedback.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\front.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\index.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\links.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\screenshots.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\support.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\title.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\helpblocks\toolbar.htm
# End Source File
# End Group
# Begin Source File

SOURCE=..\cdrom\about.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\aboutus.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\autorun.inf
# End Source File
# Begin Source File

SOURCE=..\cdrom\buy.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\download.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\faq.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\features.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\feedback.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\front.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\imageblocks.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\index.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\links.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\screenshots.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\support.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\title.htm
# End Source File
# Begin Source File

SOURCE=..\cdrom\toolbar.htm
# End Source File
# End Group
# Begin Group "Utilities"

# PROP Default_Filter ""
# Begin Group "UI Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\uiutils\checktreectrl.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\checktreectrl.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\uiutils\colourswatch.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\colourswatch.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\uiutils\externalcontrollerbook.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\externalcontrollerbook.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\uiutils\fontctrl.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\fontctrl.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\uiutils\htmlaboutdlg.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\htmlaboutdlg.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\uiutils\multiplechoicedlg.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\multiplechoicedlg.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\uiutils\scrollingdialog.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\scrollingdialog.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\uiutils\scrollingwizard.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\scrollingwizard.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\uiutils\switcherdlg.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\switcherdlg.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\uicustomization.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\uiutils\uitheme.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\uitheme.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\uiutils\uiutils.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\uiutils\uiutils.h
# End Source File
# End Group
# Begin Group "Toolbar Customisation"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\toolbarcust\toolbarcust.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\toolbarcust\toolbarcust.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\toolbarcust\toolbarcustdlg.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\toolbarcust\toolbarcustdlg.h
# End Source File
# End Group
# Begin Group "File browser"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\filebrowser\browseimage.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\filebrowser\browseimage.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\filebrowser\browser.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\filebrowser\browser.h
# End Source File
# End Group
# Begin Group "XML utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\xmlutils\xmlparser.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\xmlutils\xmlparser.h
# End Source File
# End Group
# Begin Group "Image Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\imageutils\imageblock.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\imageutils\imageblock.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\imageutils\imagxbm.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\imageutils\imagxbm.h
# End Source File
# End Group
# Begin Group "Web Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\web\IEHtmlWin.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\web\IEHtmlWin.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\web\webbrowser.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\web\webbrowser.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\web\wxactivex.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\web\wxactivex.h
# End Source File
# End Group
# Begin Group "Property Editor Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\propertyeditor\propertyeditor.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\propertyeditor\propertyeditor.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\propertyeditor\propgridextra.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\propertyeditor\propgridextra.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\propertyeditor\wbproperty.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\propertyeditor\wbproperty.h
# End Source File
# End Group
# Begin Group "Debugging Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\debugging\debugreport.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\debugging\debugreport.h
# End Source File
# End Group
# Begin Group "Update Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\update\downloadselectiondlg.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\update\downloadselectiondlg.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\update\installation.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\update\installation.h
# End Source File
# End Group
# Begin Group "Internet Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\internet\download.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\internet\download.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\internet\smapi.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\internet\smapi.h
# End Source File
# End Group
# Begin Group "Data Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\datautils\appresources.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\datautils\appresources.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\src\datautils\datautils.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\datautils\datautils.h
# End Source File
# End Group
# Begin Group "Language Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\language\encodings.cpp
# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\language\encodings.h
# End Source File
# End Group
# Begin Group "File Utilities"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\src\fileutils\fileutils.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# ADD BASE CPP /Yu"pch/pch.h"
# ADD CPP /Yu"pch/pch.h"

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\include\fileutils\fileutils.h
# End Source File
# End Group
# Begin Group "Property Grid"

# PROP Default_Filter ""
# Begin Source File

SOURCE=..\..\..\components\contrib\src\propgrid\advprops.cpp
# ADD CPP /Yu"wx/wxprec.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\include\wx\propgrid\advprops.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\src\propgrid\editors.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# SUBTRACT BASE CPP /YX /Yc /Yu
# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# SUBTRACT BASE CPP /YX /Yc /Yu
# SUBTRACT CPP /YX /Yc /Yu

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\include\wx\propgrid\editors.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\include\wx\propgrid\extras.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\src\propgrid\manager.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

# ADD BASE CPP /Yu"wx/wxprec.h"
# ADD CPP /Yu"wx/wxprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# SUBTRACT BASE CPP /YX /Yc /Yu
# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# SUBTRACT BASE CPP /YX /Yc /Yu
# SUBTRACT CPP /YX /Yc /Yu

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\include\wx\propgrid\manager.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\src\propgrid\odcombo.cpp
# ADD CPP /Yu"wx/wxprec.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\include\wx\propgrid\odcombo.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\include\wx\propgrid\pg_dox_mainpage.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\include\wx\propgrid\propdev.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\src\propgrid\propgrid.cpp

!IF  "$(CFG)" == "dialogblocks - Win32 Debug 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28 Unicode"

# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 28"

# ADD BASE CPP /Yu"wx/wxprec.h"
# ADD CPP /Yu"wx/wxprec.h"

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Debug 29 Unicode"

# SUBTRACT BASE CPP /YX /Yc /Yu
# SUBTRACT CPP /YX /Yc /Yu

!ELSEIF  "$(CFG)" == "dialogblocks - Win32 Release 29 Unicode"

# SUBTRACT BASE CPP /YX /Yc /Yu
# SUBTRACT CPP /YX /Yc /Yu

!ENDIF 

# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\include\wx\propgrid\propgrid.h
# End Source File
# Begin Source File

SOURCE=..\..\..\components\contrib\src\propgrid\props.cpp
# ADD CPP /Yu"wx/wxprec.h"
# End Source File
# End Group
# Begin Source File

SOURCE=..\..\..\components\utils\src\anthemionutils.cpp
# ADD CPP /Yu"anthemionutilsprec.h"
# End Source File
# Begin Source File

SOURCE=..\..\..\components\utils\src\anthemionutils.h
# End Source File
# End Group
# Begin Source File

SOURCE=.\wx\msw\blank.cur
# End Source File
# Begin Source File

SOURCE=.\wx\msw\bullseye.cur
# End Source File
# Begin Source File

SOURCE=.\wx\msw\cdrom.ico
# End Source File
# Begin Source File

SOURCE=.\wx\msw\computer.ico
# End Source File
# Begin Source File

SOURCE=.\wx\msw\cross.cur
# End Source File
# Begin Source File

SOURCE=.\bitmaps\dialogblocks.ico
# End Source File
# Begin Source File

SOURCE=.\wx\msw\drive.ico
# End Source File
# Begin Source File

SOURCE=.\wx\msw\file1.ico
# End Source File
# Begin Source File

SOURCE=.\wx\msw\floppy.ico
# End Source File
# Begin Source File

SOURCE=.\wx\msw\folder1.ico
# End Source File
# Begin Source File

SOURCE=.\wx\msw\folder2.ico
# End Source File
# Begin Source File

SOURCE=.\wx\msw\hand.cur
# End Source File
# Begin Source File

SOURCE=.\wx\msw\magnif1.cur
# End Source File
# Begin Source File

SOURCE=.\wx\msw\pbrush.cur
# End Source File
# Begin Source File

SOURCE=.\wx\msw\pencil.cur
# End Source File
# Begin Source File

SOURCE=.\wx\msw\pntleft.cur
# End Source File
# Begin Source File

SOURCE=.\wx\msw\pntright.cur
# End Source File
# Begin Source File

SOURCE=.\wx\msw\removble.ico
# End Source File
# Begin Source File

SOURCE=.\wx\msw\rightarr.cur
# End Source File
# Begin Source File

SOURCE=.\wx\msw\roller.cur
# End Source File
# Begin Source File

SOURCE=.\wx\msw\std.ico
# End Source File
# End Target
# End Project
