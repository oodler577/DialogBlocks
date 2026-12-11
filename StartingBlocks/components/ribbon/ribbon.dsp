# Microsoft Developer Studio Project File - Name="ribbon" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 6.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Static Library" 0x0104

CFG=ribbon - Win32 Debug 28 Enh Unicode
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "ribbon.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "ribbon.mak" CFG="ribbon - Win32 Debug 28 Enh Unicode"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "ribbon - Win32 Debug 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "ribbon - Win32 Release 28 Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "ribbon - Win32 Release 28 Enh Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE "ribbon - Win32 Debug 28 Enh Unicode" (based on "Win32 (x86) Static Library")
!MESSAGE 

# Begin Project
# PROP AllowPerConfigDependencies 0
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
RSC=rc.exe

!IF  "$(CFG)" == "ribbon - Win32 Debug 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "ribbon___Win32_Debug_28_Unicode"
# PROP BASE Intermediate_Dir "ribbon___Win32_Debug_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug28Unicode"
# PROP Intermediate_Dir "Debug28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(WXWIN28ENH)/lib/vc_lib/mswud" /I "$(WXWIN28ENH)/include" /I "../../include" /I "../.." /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(STARTINGBLOCKS)/components/ribbon/include" /I "$(WXWIN28)/lib/vc_lib/mswud" /I "$(WXWIN28)/include" /I "../../include" /I "../.." /D wxUSE_RIBBON=1 /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\lib\28\ribbonudaui.lib"
# ADD LIB32 /nologo /out:"..\lib\ribbon_wx28ud.lib"

!ELSEIF  "$(CFG)" == "ribbon - Win32 Release 28 Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ribbon___Win32_Release_28_Unicode"
# PROP BASE Intermediate_Dir "ribbon___Win32_Release_28_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release28Unicode"
# PROP Intermediate_Dir "Release28Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /O1 /Ob2 /I "$(WXWIN28ENH)/lib/vc_lib/mswu" /I "$(WXWIN28ENH)/include" /I "../../include" /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(STARTINGBLOCKS)/components/ribbon/include" /I "$(WXWIN28)/lib/vc_lib/mswu" /I "$(WXWIN28)/include" /I "../../include" /D wxUSE_RIBBON=1 /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\lib\28\ribbonuaui.lib"
# ADD LIB32 /nologo /out:"..\lib\ribbon_wx28u.lib"

!ELSEIF  "$(CFG)" == "ribbon - Win32 Release 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "ribbon___Win32_Release_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "ribbon___Win32_Release_28_Enh_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "ribbon___Win32_Release_28_Enh_Unicode"
# PROP Intermediate_Dir "ribbon___Win32_Release_28_Enh_Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(WXWIN28ENH)/lib/vc_lib/mswu" /I "$(WXWIN28ENH)/include" /I "../../include" /D wxUSE_RIBBON=1 /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MD /W3 /GR /GX /Zi /O2 /Oy- /Ob2 /I "$(STARTINGBLOCKS)/components/ribbon/include" /I "$(WXWIN28ENH)/lib/vc_lib/mswu" /I "$(WXWIN28ENH)/include" /I "../../include" /D wxUSE_RIBBON=1 /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\lib\ribbon_wx28u.lib"
# ADD LIB32 /nologo /out:"..\lib\ribbon_wx28u_enh.lib"

!ELSEIF  "$(CFG)" == "ribbon - Win32 Debug 28 Enh Unicode"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "ribbon___Win32_Debug_28_Enh_Unicode"
# PROP BASE Intermediate_Dir "ribbon___Win32_Debug_28_Enh_Unicode"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "ribbon___Win32_Debug_28_Enh_Unicode"
# PROP Intermediate_Dir "ribbon___Win32_Debug_28_Enh_Unicode"
# PROP Target_Dir ""
LINK32=link.exe
# ADD BASE CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(STARTINGBLOCKS)/components/ribbon/include" /I "$(WXWIN28ENH)/lib/vc_lib/mswud" /I "$(WXWIN28ENH)/include" /I "../../include" /I "../.." /D wxUSE_RIBBON=1 /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT BASE CPP /YX /Yc /Yu
# ADD CPP /nologo /MDd /W3 /GR /GX /Z7 /Od /I "$(STARTINGBLOCKS)/components/ribbon/include" /I "$(WXWIN28ENH)/lib/vc_lib/mswud" /I "$(WXWIN28ENH)/include" /I "../../include" /I "../.." /D wxUSE_RIBBON=1 /D pmUSE_AUI=1 /D "_UNICODE" /D "WIN32" /D "_DEBUG" /D "_WINDOWS" /D "__WINDOWS__" /D "__WXMSW__" /D DEBUG=1 /D "__WXDEBUG__" /D "__WIN95__" /D "__WIN32__" /D WINVER=0x0400 /D "STRICT" /FD /c
# SUBTRACT CPP /YX /Yc /Yu
# ADD BASE RSC /l 0x809
# ADD RSC /l 0x809
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LIB32=link.exe -lib
# ADD BASE LIB32 /nologo /out:"..\lib\ribbon_wx28ud.lib"
# ADD LIB32 /nologo /out:"..\lib\ribbon_wx28ud_enh.lib"

!ENDIF 

# Begin Target

# Name "ribbon - Win32 Debug 28 Unicode"
# Name "ribbon - Win32 Release 28 Unicode"
# Name "ribbon - Win32 Release 28 Enh Unicode"
# Name "ribbon - Win32 Debug 28 Enh Unicode"
# Begin Group "Header files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\include\wx\ribbon\art.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\ribbon\art_internal.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\ribbon\bar.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\ribbon\buttonbar.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\ribbon\control.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\ribbon\gallery.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\ribbon\page.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\ribbon\panel.h
# End Source File
# Begin Source File

SOURCE=.\include\wx\ribbon\toolbar.h
# End Source File
# End Group
# Begin Group "Source files"

# PROP Default_Filter ""
# Begin Source File

SOURCE=.\src\ribbon\art_aui.cpp
# End Source File
# Begin Source File

SOURCE=.\src\ribbon\art_internal.cpp
# End Source File
# Begin Source File

SOURCE=.\src\ribbon\art_msw.cpp
# End Source File
# Begin Source File

SOURCE=.\src\ribbon\bar.cpp
# End Source File
# Begin Source File

SOURCE=.\src\ribbon\buttonbar.cpp
# End Source File
# Begin Source File

SOURCE=.\src\ribbon\control.cpp
# End Source File
# Begin Source File

SOURCE=.\src\ribbon\gallery.cpp
# End Source File
# Begin Source File

SOURCE=.\src\ribbon\page.cpp
# End Source File
# Begin Source File

SOURCE=.\src\ribbon\panel.cpp
# End Source File
# Begin Source File

SOURCE=.\src\ribbon\toolbar.cpp
# End Source File
# End Group
# Begin Group "Docs"

# PROP Default_Filter ""
# End Group
# End Target
# End Project
